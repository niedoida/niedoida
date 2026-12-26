/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "cc_triples.hpp"

#include <algorithm>
#include <array>
#include <new>
#include <vector>

#include "cc_distribution.hpp"
#include "io_kit/log.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            namespace {
                // An occupied orbital: number INDEX of those of its irrep
                struct Occupied {
                    std::size_t irrep, index;
                };

                std::vector<Occupied> list_occupied(const Range& occ)
                {
                    std::vector<Occupied> x;
                    for (std::size_t g = 0; g < occ.no_irreps(); ++g)
                        for (std::size_t i = 0; i < occ.size(g); ++i)
                            x.push_back({g, i});
                    return x;
                }

                // the range of orbital I of irrep G only
                Range
                one_orbital(std::size_t no_irreps, std::size_t g, std::size_t i)
                {
                    std::vector<std::size_t> size(no_irreps, 0);
                    std::vector<std::size_t> first(no_irreps, 0);
                    size[g] = 1;
                    first[g] = i;
                    return Range(std::move(size), std::move(first));
                }

                // [z|m,b,c] = X[b,m,c,z]
                Tensor by_last_occupied(const Tensor& x)
                {
                    Tensor y(
                        Layout({x.range(3), x.range(1), x.range(0), x.range(2)},
                               1),
                        UNINITIALIZED);
                    permute_add(1, x, "bmcz", y, "zmbc", 0);
                    return y;
                }

                // W[p,q,r] += T[p,q,r], T without gaps and W with these
                // strides
                void add_block(const double* T,
                               const std::array<std::size_t, 3>& n,
                               double* W,
                               const std::array<std::size_t, 3>& s)
                {
                    if (s[2] == 1) {
                        for (std::size_t p = 0; p < n[0]; ++p)
                            for (std::size_t q = 0; q < n[1]; ++q) {
                                const double* t = T + (p * n[1] + q) * n[2];
                                double* w = W + p * s[0] + q * s[1];
                                for (std::size_t r = 0; r < n[2]; ++r)
                                    w[r] += t[r];
                            }
                    } else if (s[1] == 1) {
                        // in blocks, so that the rows of W stay in the cache
                        const std::size_t B = 16;
                        for (std::size_t p = 0; p < n[0]; ++p)
                            for (std::size_t r0 = 0; r0 < n[2]; r0 += B)
                                for (std::size_t q = 0; q < n[1]; ++q) {
                                    const double* t = T + (p * n[1] + q) * n[2];
                                    double* w = W + p * s[0] + q;
                                    for (std::size_t r = r0;
                                         r < std::min(n[2], r0 + B);
                                         ++r)
                                        w[r * s[2]] += t[r];
                                }
                    } else {
                        const std::size_t n12 = n[1] * n[2];
                        for (std::size_t q = 0; q < n[1]; ++q)
                            for (std::size_t r = 0; r < n[2]; ++r) {
                                const double* t = T + q * n[2] + r;
                                double* w = W + q * s[1] + r * s[2];
                                for (std::size_t p = 0; p < n[0]; ++p)
                                    w[p] += t[p * n12];
                            }
                    }
                }
            }

            Triples::Triples(const boost::mpi::communicator& comm,
                             const Orbitals& orbitals,
                             const std::vector<Level>& levels,
                             MOIntegrals& ints) :
                m_comm(comm),
                m_triples(distinct_triples(levels)),
                m_occ(orbitals.occupied),
                m_virt(orbitals.virtuals),
                m_e_occ(orbitals.e_occupied),
                m_e_virt(orbitals.e_virtual)
            {
                const std::size_t no = m_occ.total();
                io::Logger& log = io::Log::instance();
                log.write(io::Logger::NORMAL,
                          "no_triples",
                          no * (no + 1) * (no + 2) / 6);
                log.write(io::Logger::NORMAL,
                          "no_distinct_triples",
                          m_triples.size());

                const std::size_t no_irreps = m_occ.no_irreps();
                bool enough_memory = true;
                try {
                    m_ovvv = Tensor(Layout({m_occ, m_virt, m_virt, m_virt}, 1),
                                    UNINITIALIZED);
                    m_oovo = Tensor(Layout({m_occ, m_occ, m_virt, m_occ}, 2),
                                    UNINITIALIZED);
                    m_oovv = by_last_occupied(ints.vovo);
                } catch (const std::bad_alloc&) {
                    enough_memory = false;
                }
                require_in_all(comm,
                               enough_memory,
                               "coupled cluster: not enough memory for (T)");

                permute_add(1, ints.ovoo, "xaym", m_oovo, "xyam", 0);
                if (comm.size() == 1)
                    permute_add(1, ints.vovv, "bxad", m_ovvv, "xabd", 0);
                else
                    // one x at a time
                    for (const Occupied& x : list_occupied(m_occ)) {
                        const Range r =
                            one_orbital(no_irreps, x.irrep, x.index);
                        Tensor mine({ints.my_virtuals, r, m_virt, m_virt},
                                    UNINITIALIZED);
                        Tensor all({m_virt, r, m_virt, m_virt}, UNINITIALIZED);
                        permute_add(1, ints.vovv, "bxad", mine, "bxad", 0);
                        gather_rows(comm, ints.shares, mine, all);
                        permute_add(1, all, "bxad", m_ovvv, "xabd", 0);
                    }
                ints.vovv = Tensor();
            }

            // What a thread needs to compute the terms of the triples.
            //
            // For each triple i >= j >= k,
            // W_ijk^abc = P [ sum_d (ia|bd) t_kj^cd - sum_m (ia|jm) t_mk^bc ],
            // P the sum over the permutations of the pairs (ia), (jb), (kc),
            // V = W + (jb|kc) t_i^a + (ia|kc) t_j^b + (ia|jb) t_k^c, and
            // E(T) = sum_ijk sum_abc (4 W_abc + W_bca + W_cab)
            //                        (V_abc - V_cba) / (3 D_ijk^abc).
            // The other orderings of i, j and k have the permutations of
            // W_ijk and V_ijk, so that for a triple and a set {a, b, c} the
            // sum over all orderings of both is
            //     [6 sum_p W_p V_p + 2 (W+ V+ + W- V-) - 4 (W+ V- + W- V+)]
            //     / D,
            // where p are the six permutations of abc and W+ (W-) is the sum
            // of W over the even (odd) ones.
            class Triples::Worker {
            public:
                Worker(const Triples& triples,
                       const Tensor& t1, // [i|a]
                       const Tensor& t2) // [z|m,b,c] = t_mz^bc
                    :
                    m(triples),
                    m_t1(t1),
                    m_t2(t2),
                    m_no_irreps(m.m_occ.no_irreps())
                {
                    std::size_t max_v = 0, max_size = 0;
                    for (std::size_t g = 0; g < m_no_irreps; ++g)
                        max_v = std::max(max_v, m.m_virt.size(g));
                    for (std::size_t h = 0; h < m_no_irreps; ++h) {
                        m_layouts.emplace_back(
                            std::vector<Range>{one_orbital(m_no_irreps, h, 0),
                                               m.m_virt,
                                               m.m_virt,
                                               m.m_virt},
                            1);
                        max_size = std::max(max_size, m_layouts[h].size());
                    }
                    m_W.resize(max_size);
                    // see add_T()
                    m_T.resize(std::max(MAX_T, MIN_SLICES * max_v * max_v));
                    m_zeros.assign(std::max(max_v, m.m_virt.total()), 0.0);
                }

                // the terms of all orderings of the triple
                double
                energy(const Occupied& i, const Occupied& j, const Occupied& k)
                {
                    const std::size_t h = i.irrep ^ j.irrep ^ k.irrep;
                    m_layout = &m_layouts[h];
                    std::fill(m_W.begin(), m_W.begin() + m_layout->size(), 0.0);
                    // W[a,b,c] = T_ijk[a,b,c] + T_ikj[a,c,b] + T_jik[b,a,c]
                    //          + T_jki[b,c,a] + T_kij[c,a,b] + T_kji[c,b,a]
                    add_T(i, j, k, {0, 1, 2});
                    add_T(i, k, j, {0, 2, 1});
                    add_T(j, i, k, {1, 0, 2});
                    add_T(j, k, i, {1, 2, 0});
                    add_T(k, i, j, {2, 0, 1});
                    add_T(k, j, i, {2, 1, 0});

                    double e = 0;
                    for (std::size_t ga = 0; ga < m_no_irreps; ++ga)
                        for (std::size_t gb = 0; gb <= ga; ++gb) {
                            const std::size_t gc = h ^ ga ^ gb;
                            if (gc <= gb)
                                e += add_energy(i, j, k, ga, gb, gc);
                        }
                    return e;
                }

            private:
                // T is made for some of its first indices at a time, at least
                // MIN_SLICES, which stay in the cache until they are added to
                // W: up to about MAX_T elements
                static constexpr std::size_t MAX_T = std::size_t(1) << 17;
                static constexpr std::size_t MIN_SLICES = 4;
                // the blocks of a, b and c in which the energy is summed up
                static constexpr std::size_t B = 16;

                // the elements of X = [z|m,b,c] for one z and m, with b and c
                // of these irreps
                struct Matrix {
                    const double* data;
                    std::size_t stride; // from one b to the next
                    const double* row(std::size_t b) const
                    {
                        return data + b * stride;
                    }
                };
                Matrix matrix(const Tensor& x,
                              const Occupied& z,
                              const Occupied& m,
                              std::size_t gb,
                              std::size_t gc) const
                {
                    if ((z.irrep ^ m.irrep ^ gb ^ gc) != 0)
                        return {m_zeros.data(), 0};
                    const Layout::Block b =
                        x.layout().block(z.irrep, m.irrep, gb, gc);
                    return {x.matrix(b.matrix) + b.offset +
                                z.index * b.strides[0] + m.index * b.strides[1],
                            b.strides[2]};
                }

                // W += T_xyz, whose indices are number AT[0], AT[1] and AT[2]
                // of W, where
                // T_xyz[p,q,r] = sum_d (xp|qd) t_zy^rd - sum_m (xp|ym) t_mz^qr
                void add_T(const Occupied& x,
                           const Occupied& y,
                           const Occupied& z,
                           const std::array<std::size_t, 3>& at)
                {
                    for (std::size_t gp = 0; gp < m_no_irreps; ++gp)
                        for (std::size_t gq = 0; gq < m_no_irreps; ++gq)
                            add_T(x, y, z, at, gp, gq);
                }

                void add_T(const Occupied& x,
                           const Occupied& y,
                           const Occupied& z,
                           const std::array<std::size_t, 3>& at,
                           std::size_t gp,
                           std::size_t gq)
                {
                    const std::size_t h = x.irrep ^ y.irrep ^ z.irrep;
                    const std::size_t gr = h ^ gp ^ gq;
                    const std::size_t np = m.m_virt.size(gp);
                    const std::size_t nq = m.m_virt.size(gq);
                    const std::size_t nr = m.m_virt.size(gr);
                    if (np == 0 || nq == 0 || nr == 0)
                        return;

                    const std::size_t gd = x.irrep ^ gp ^ gq;
                    const std::size_t nd = m.m_virt.size(gd);
                    const Layout::Block v =
                        m.m_ovvv.layout().block(x.irrep, gp, gq, gd);
                    const double* pqd = m.m_ovvv.matrix(v.matrix) + v.offset +
                                        x.index * v.strides[0];
                    const Matrix dr = matrix(m_t2, z, y, gd, gr);

                    const std::size_t gm = x.irrep ^ y.irrep ^ gp;
                    const std::size_t nm = m.m_occ.size(gm);
                    const Layout::Block o =
                        m.m_oovo.layout().block(x.irrep, y.irrep, gp, gm);
                    const double* pm = m.m_oovo.matrix(o.matrix) + o.offset +
                                       x.index * o.strides[0] +
                                       y.index * o.strides[1];
                    const Layout::Block t =
                        m_t2.layout().block(z.irrep, gm, gq, gr);
                    const double* mqr = m_t2.matrix(t.matrix) + t.offset +
                                        z.index * t.strides[0];

                    std::size_t irreps[4] = {h};
                    irreps[1 + at[0]] = gp;
                    irreps[1 + at[1]] = gq;
                    irreps[1 + at[2]] = gr;
                    const Layout::Block w = m_layout->block(irreps);
                    const std::array<std::size_t, 3> strides = {
                        w.strides[1 + at[0]],
                        w.strides[1 + at[1]],
                        w.strides[1 + at[2]]};

                    const std::size_t no_slices =
                        std::max(MIN_SLICES, MAX_T / (nq * nr));
                    const std::size_t no_parts =
                        (np + no_slices - 1) / no_slices;
                    for (std::size_t part = 0; part < no_parts; ++part) {
                        const std::size_t p0 = np * part / no_parts;
                        const std::size_t n = np * (part + 1) / no_parts - p0;
                        double beta = 0;
                        if (nd > 0) {
                            gemm(false,
                                 false,
                                 n * nq,
                                 nr,
                                 nd,
                                 1,
                                 pqd + p0 * nq * nd,
                                 nd,
                                 dr.data,
                                 dr.stride,
                                 beta,
                                 m_T.data(),
                                 nr,
                                 false);
                            beta = 1;
                        }
                        if (nm > 0) {
                            gemm(false,
                                 false,
                                 n,
                                 nq * nr,
                                 nm,
                                 -1,
                                 pm + p0 * o.strides[2],
                                 o.strides[2],
                                 mqr,
                                 t.strides[1],
                                 beta,
                                 m_T.data(),
                                 nq * nr,
                                 false);
                            beta = 1;
                        }
                        if (beta != 0)
                            add_block(m_T.data(),
                                      {n, nq, nr},
                                      m_W.data() + w.offset + p0 * strides[0],
                                      strides);
                    }
                }

                // the terms with a, b and c of these irreps, ga >= gb >= gc,
                // where a >= b >= c if they are the same
                double add_energy(const Occupied& i,
                                  const Occupied& j,
                                  const Occupied& k,
                                  std::size_t ga,
                                  std::size_t gb,
                                  std::size_t gc) const
                {
                    const Range& virt = m.m_virt;
                    const std::size_t na = virt.size(ga);
                    const std::size_t nb = virt.size(gb);
                    const std::size_t nc = virt.size(gc);
                    if (na == 0 || nb == 0 || nc == 0)
                        return 0;

                    // the permutations of W, as functions of a, b and c
                    struct Permutation {
                        const double* data;
                        std::size_t sa, sb, sc;
                    };
                    const std::size_t h = ga ^ gb ^ gc;
                    const auto permutation =
                        [&](std::size_t x, std::size_t y, std::size_t z) {
                            // number x of the indices of W is a, y is b, z is c
                            std::size_t irreps[4] = {h};
                            irreps[x] = ga;
                            irreps[y] = gb;
                            irreps[z] = gc;
                            const Layout::Block w = m_layout->block(irreps);
                            return Permutation{m_W.data() + w.offset,
                                               w.strides[x],
                                               w.strides[y],
                                               w.strides[z]};
                        };
                    const Permutation p[6] = {permutation(1, 2, 3),  // abc
                                              permutation(3, 1, 2),  // bca
                                              permutation(2, 3, 1),  // cab
                                              permutation(1, 3, 2),  // acb
                                              permutation(2, 1, 3),  // bac
                                              permutation(3, 2, 1)}; // cba

                    // t_i and so on for the virtual orbitals of irrep g
                    const auto t1 = [&](const Occupied& x, std::size_t g) {
                        if (x.irrep != g)
                            return m_zeros.data();
                        const Layout::Block b = m_t1.layout().block(g, g);
                        return m_t1.matrix(b.matrix) + b.offset +
                               x.index * b.strides[0];
                    };
                    const double *ti_a = t1(i, ga), *ti_b = t1(i, gb),
                                 *ti_c = t1(i, gc);
                    const double *tj_a = t1(j, ga), *tj_b = t1(j, gb),
                                 *tj_c = t1(j, gc);
                    const double *tk_a = t1(k, ga), *tk_b = t1(k, gb),
                                 *tk_c = t1(k, gc);

                    // jb_kc[b,c] = (jb|kc) and so on
                    const Tensor& g = m.m_oovv;
                    const Matrix jb_kc = matrix(g, k, j, gb, gc);
                    const Matrix jc_kb = matrix(g, j, k, gb, gc);
                    const Matrix ib_kc = matrix(g, k, i, gb, gc);
                    const Matrix ic_kb = matrix(g, i, k, gb, gc);
                    const Matrix ib_jc = matrix(g, j, i, gb, gc);
                    const Matrix ic_jb = matrix(g, i, j, gb, gc);
                    const Matrix ja_kc = matrix(g, k, j, ga, gc);
                    const Matrix jc_ka = matrix(g, j, k, ga, gc);
                    const Matrix ia_kc = matrix(g, k, i, ga, gc);
                    const Matrix ic_ka = matrix(g, i, k, ga, gc);
                    const Matrix ia_jc = matrix(g, j, i, ga, gc);
                    const Matrix ic_ja = matrix(g, i, j, ga, gc);
                    const Matrix ja_kb = matrix(g, k, j, ga, gb);
                    const Matrix jb_ka = matrix(g, j, k, ga, gb);
                    const Matrix ia_kb = matrix(g, k, i, ga, gb);
                    const Matrix ib_ka = matrix(g, i, k, ga, gb);
                    const Matrix ia_jb = matrix(g, j, i, ga, gb);
                    const Matrix ib_ja = matrix(g, i, j, ga, gb);

                    const double* e_a = m.m_e_virt.data() + virt.offset(ga);
                    const double* e_b = m.m_e_virt.data() + virt.offset(gb);
                    const double* e_c = m.m_e_virt.data() + virt.offset(gc);
                    const auto e_occ = [&](const Occupied& x) {
                        return m.m_e_occ(m.m_occ.offset(x.irrep) + x.index);
                    };
                    const double e_ijk = e_occ(i) + e_occ(j) + e_occ(k);

                    // the terms with c = c0, ..., c0 + n - 1
                    const auto add = [&](std::size_t a,
                                         std::size_t b,
                                         std::size_t c0,
                                         std::size_t n) {
                        double w[6][B], x[B];
                        for (std::size_t s = 0; s < 6; ++s) {
                            const double* from = p[s].data + a * p[s].sa +
                                                 b * p[s].sb + c0 * p[s].sc;
                            const std::size_t stride = p[s].sc;
                            if (stride == 1)
                                for (std::size_t c = 0; c < n; ++c)
                                    w[s][c] = from[c];
                            else
                                for (std::size_t c = 0; c < n; ++c)
                                    w[s][c] = from[c * stride];
                        }

                        const double *jbkc = jb_kc.row(b) + c0,
                                     *jckb = jc_kb.row(b) + c0,
                                     *ibkc = ib_kc.row(b) + c0,
                                     *ickb = ic_kb.row(b) + c0,
                                     *ibjc = ib_jc.row(b) + c0,
                                     *icjb = ic_jb.row(b) + c0,
                                     *jakc = ja_kc.row(a) + c0,
                                     *jcka = jc_ka.row(a) + c0,
                                     *iakc = ia_kc.row(a) + c0,
                                     *icka = ic_ka.row(a) + c0,
                                     *iajc = ia_jc.row(a) + c0,
                                     *icja = ic_ja.row(a) + c0;
                        const double jakb = ja_kb.row(a)[b],
                                     jbka = jb_ka.row(a)[b],
                                     iakb = ia_kb.row(a)[b],
                                     ibka = ib_ka.row(a)[b],
                                     iajb = ia_jb.row(a)[b],
                                     ibja = ib_ja.row(a)[b];
                        const double tia = ti_a[a], tib = ti_b[b];
                        const double tja = tj_a[a], tjb = tj_b[b];
                        const double tka = tk_a[a], tkb = tk_b[b];
                        const double *tic = ti_c + c0, *tjc = tj_c + c0,
                                     *tkc = tk_c + c0, *ec = e_c + c0;
                        const double d_ab = e_ijk - e_a[a] - e_b[b];

                        for (std::size_t c = 0; c < n; ++c) {
                            const double v0 = w[0][c] + jbkc[c] * tia +
                                              iakc[c] * tjb + iajb * tkc[c];
                            const double v1 = w[1][c] + jcka[c] * tib +
                                              ibka * tjc[c] + ibjc[c] * tka;
                            const double v2 = w[2][c] + jakb * tic[c] +
                                              ickb[c] * tja + icja[c] * tkb;
                            const double v3 = w[3][c] + jckb[c] * tia +
                                              iakb * tjc[c] + iajc[c] * tkb;
                            const double v4 = w[4][c] + jakc[c] * tib +
                                              ibkc[c] * tja + ibja * tkc[c];
                            const double v5 = w[5][c] + jbka * tic[c] +
                                              icka[c] * tjb + icjb[c] * tka;
                            const double wv = w[0][c] * v0 + w[1][c] * v1 +
                                              w[2][c] * v2 + w[3][c] * v3 +
                                              w[4][c] * v4 + w[5][c] * v5;
                            const double w_even = w[0][c] + w[1][c] + w[2][c];
                            const double w_odd = w[3][c] + w[4][c] + w[5][c];
                            const double v_even = v0 + v1 + v2;
                            const double v_odd = v3 + v4 + v5;
                            x[c] = (6 * wv +
                                    2 * (w_even * v_even + w_odd * v_odd) -
                                    4 * (w_even * v_odd + w_odd * v_even)) /
                                   (d_ab - ec[c]);
                        }
                        // some of the permutations are the same if some of
                        // a, b and c are
                        const bool same_ab = ga == gb && a == b;
                        const bool same_bc = gb == gc && b == c0 + n - 1;
                        if (same_bc)
                            x[n - 1] *= same_ab ? 1.0 / 3 : 0.5;
                        double sum = 0;
                        for (std::size_t c = 0; c < n; ++c)
                            sum += x[c];
                        return same_ab ? 0.5 * sum : sum;
                    };

                    double e = 0;
                    for (std::size_t a0 = 0; a0 < na; a0 += B)
                        for (std::size_t b0 = 0; b0 < nb; b0 += B)
                            for (std::size_t c0 = 0; c0 < nc; c0 += B)
                                for (std::size_t a = a0;
                                     a < std::min(na, a0 + B);
                                     ++a) {
                                    const std::size_t b1 =
                                        std::min(ga == gb ? a + 1 : nb, b0 + B);
                                    for (std::size_t b = b0; b < b1; ++b) {
                                        const std::size_t c1 = std::min(
                                            gb == gc ? b + 1 : nc, c0 + B);
                                        if (c0 < c1)
                                            e += add(a, b, c0, c1 - c0);
                                    }
                                }
                    return e;
                }

                const Triples& m;
                const Tensor& m_t1;
                const Tensor& m_t2;
                const std::size_t m_no_irreps;

                // W is a tensor [x|a,b,c] with one x, of the irrep the
                // product of those of a, b and c has to be
                std::vector<Layout> m_layouts; // by this irrep
                const Layout* m_layout = nullptr;
                std::vector<double, UninitializedAllocator<double>> m_W, m_T;
                std::vector<double> m_zeros;
            };

            double Triples::energy(const Tensor& t1, const Tensor& t2) const
            {
                Tensor t1_ov(Layout({m_occ, m_virt}, 1), UNINITIALIZED);
                permute_add(1, t1, "ai", t1_ov, "ia", 0);
                const Tensor t2_oovv = by_last_occupied(t2);

                // the triples are dealt out to the processes and, in each,
                // to the threads
                const std::vector<Occupied> occ = list_occupied(m_occ);
                std::vector<OccupiedTriple> triples;
                for (std::size_t n = m_comm.rank(); n < m_triples.size();
                     n += m_comm.size())
                    triples.push_back(m_triples[n]);

                TaskCounter tasks(triples.size());
                std::vector<double> energies(no_threads(), 0.0);
                parallel_workers(energies.size(), [&](std::size_t thread) {
                    Worker worker(*this, t1_ov, t2_oovv);
                    double e = 0;
                    for (std::size_t t; tasks.take(t);) {
                        const auto& [i, j, k, weight] = triples[t];
                        // the worker adds up six orderings of i, j and k
                        e += weight / 6 *
                             worker.energy(occ[i], occ[j], occ[k]);
                    }
                    energies[thread] = e;
                });

                double e = 0;
                for (const double x : energies)
                    e += x;
                return sum_over_processes(m_comm, e);
            }
        }
    }
}
