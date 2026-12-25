/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "cc_integrals.hpp"

#include <algorithm>
#include <array>
#include <new>
#include <utility>
#include <vector>

#include <Eigen/Sparse>
#include <boost/mpi/collectives.hpp>

#include "core_kit/ao_group_action.hpp"
#include "core_kit/basis_set.hpp"
#include "core_kit/basis_set_info.hpp"
#include "core_kit/integral_engine.hpp"
#include "core_kit/schwartz_estimator.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            namespace {
                typedef std::pair<unsigned, unsigned> IndexPair;

                // the largest buffer for the exchange of half-transformed
                // integrals, in doubles
                constexpr std::size_t MAX_EXCHANGE_SIZE = std::size_t(1) << 23;

                std::size_t pair_index(std::size_t p, std::size_t q)
                {
                    return p * (p + 1) / 2 + q;
                }

                // The shell pairs P >= Q, one of each set related by
                // symmetry, and the number of pairs in the set
                struct ShellPair {
                    unsigned P, Q;
                    unsigned orbit_size;
                };

                std::vector<ShellPair>
                distinct_shell_pairs(std::size_t no_shells,
                                     const core::SymmetryData* symmetry)
                {
                    std::vector<ShellPair> pairs;
                    std::vector<std::size_t> images;
                    for (unsigned P = 0; P < no_shells; ++P)
                        for (unsigned Q = 0; Q <= P; ++Q) {
                            const std::size_t PQ = pair_index(P, Q);
                            images.assign(1, PQ);
                            if (symmetry) {
                                const core::AOGroupAction& H =
                                    symmetry->subgroup();
                                for (std::size_t h = 0; h < H.order(); ++h) {
                                    const std::size_t R = H.shell_image(h, P);
                                    const std::size_t S = H.shell_image(h, Q);
                                    images.push_back(pair_index(
                                        std::max(R, S), std::min(R, S)));
                                }
                                std::sort(images.begin(), images.end());
                                images.erase(
                                    std::unique(images.begin(), images.end()),
                                    images.end());
                            }
                            if (images.front() == PQ)
                                pairs.push_back(
                                    {P, Q, unsigned(images.size())});
                        }
                    return pairs;
                }

                // The shell pairs whose integrals (PQ|..) each process
                // computes.  The pairs are sorted by the time they take,
                // roughly, and dealt out in turn, there and back.
                std::vector<std::vector<ShellPair>>
                share_shell_pairs(const core::BasisSet& basis_set,
                                  std::vector<ShellPair> pairs,
                                  std::size_t no_processes)
                {
                    std::vector<double> weights;
                    for (const core::AtomicBasisSet* abs :
                         basis_set.atomic_basis_sets())
                        for (const core::Shell* shell : abs->valence_shells())
                            weights.push_back(double(shell->real_size()) *
                                              shell->primitive_exps().size());

                    std::stable_sort(
                        pairs.begin(),
                        pairs.end(),
                        [&](const ShellPair& x, const ShellPair& y) {
                            return weights[x.P] * weights[x.Q] >
                                   weights[y.P] * weights[y.Q];
                        });

                    std::vector<std::vector<ShellPair>> shares(no_processes);
                    for (std::size_t i = 0; i < pairs.size(); ++i) {
                        const std::size_t r = i % (2 * no_processes);
                        shares[std::min(r, 2 * no_processes - 1 - r)].push_back(
                            pairs[i]);
                    }
                    return shares;
                }

                // The AO pairs p >= q of the shell pairs, in their order,
                // and the numbers of pairs each stands for
                struct AOPair {
                    unsigned p, q;
                    unsigned orbit_size;
                };

                std::vector<AOPair>
                ao_pairs(const core::BasisSetInfo& bsi,
                         const std::vector<ShellPair>& shell_pairs)
                {
                    std::vector<AOPair> pairs;
                    for (const auto& [P, Q, size] : shell_pairs) {
                        const unsigned p0 = bsi.m_first_contraction_in_shell[P];
                        const unsigned q0 = bsi.m_first_contraction_in_shell[Q];
                        for (unsigned p = p0; p < p0 + bsi.m_shell_sizes[P];
                             ++p)
                            for (unsigned q = q0; q < q0 + bsi.m_shell_sizes[Q];
                                 ++q)
                                if (q <= p)
                                    pairs.push_back({p, q, size});
                    }
                    return pairs;
                }

                // A molecular orbital: number INDEX of the occupied or
                // virtual ones of its irrep
                struct MO {
                    std::size_t irrep, index;
                    bool occupied;
                };

                // The MOs by irrep, the occupied ones of an irrep first
                std::vector<MO> list_mos(const Range& occ, const Range& virt)
                {
                    std::vector<MO> mos;
                    for (std::size_t g = 0; g < occ.no_irreps(); ++g) {
                        for (std::size_t i = 0; i < occ.size(g); ++i)
                            mos.push_back({g, i, true});
                        for (std::size_t a = 0; a < virt.size(g); ++a)
                            mos.push_back({g, a, false});
                    }
                    return mos;
                }

                bool in_share(const MO& mo, const Range& share)
                {
                    return !mo.occupied && mo.index >= share.first(mo.irrep) &&
                           mo.index < share.end(mo.irrep);
                }

                // The pairs of MOs t >= u for which process r needs the
                // integrals (..|tu): those with a virtual orbital of its
                // share, and its part of the occupied pairs.
                std::vector<IndexPair>
                mo_pairs(const std::vector<MO>& mos,
                         const std::vector<Range>& shares,
                         std::size_t r)
                {
                    std::vector<IndexPair> pairs;
                    for (std::size_t t = 0; t < mos.size(); ++t)
                        for (std::size_t u = 0; u <= t; ++u)
                            if (mos[t].occupied && mos[u].occupied
                                    ? pair_index(t, u) % shares.size() == r
                                    : in_share(mos[t], shares[r]) ||
                                          in_share(mos[u], shares[r]))
                                pairs.emplace_back(t, u);
                    return pairs;
                }

                // Writes (vw|ac), a and c virtual, a of the share of this
                // process, into the rows a of the blocks; concurrent calls
                // for different (a, c) write disjoint elements.  Y[g](v,w)
                // has v of irrep g and w of the irrep that goes with it, both
                // numbered from the first occupied orbital.
                void scatter_virtual(const std::vector<Eigen::MatrixXd>& Y,
                                     const MO& a,
                                     const MO& c,
                                     const Range& occ,
                                     const Range& virt,
                                     MOIntegrals& ints)
                {
                    const std::size_t h = a.irrep ^ c.irrep;
                    const Range& mine = ints.my_virtuals;
                    const std::size_t row = a.index - mine.first(a.irrep);

                    for (std::size_t gk = 0; gk < Y.size(); ++gk) {
                        const std::size_t gi = gk ^ h, gd = gk ^ h;
                        {
                            const auto b = ints.vvoo.layout().block(
                                a.irrep, gi, c.irrep, gk);
                            double* x = ints.vvoo.matrix(b.matrix) + b.offset +
                                        row * b.strides[0] +
                                        c.index * b.strides[2];
                            for (std::size_t i = 0; i < occ.size(gi); ++i)
                                for (std::size_t k = 0; k < occ.size(gk); ++k)
                                    x[i * b.strides[1] + k * b.strides[3]] =
                                        Y[gk](k, i);
                        }
                        {
                            const auto b = ints.vovv.layout().block(
                                a.irrep, gk, gd, c.irrep);
                            double* x = ints.vovv.matrix(b.matrix) + b.offset +
                                        row * b.strides[0] +
                                        c.index * b.strides[3];
                            const std::size_t d0 = occ.size(gd);
                            for (std::size_t k = 0; k < occ.size(gk); ++k)
                                for (std::size_t d = 0; d < virt.size(gd); ++d)
                                    x[k * b.strides[1] + d * b.strides[2]] =
                                        Y[gd](d0 + d, k);
                        }
                    }

                    // the blocks of the pairs ab, by the irrep of b
                    std::array<Layout::Block, 8> blocks;
                    for (std::size_t gb = 0; gb < Y.size(); ++gb)
                        blocks[gb] = ints.vvvv.layout().block(
                            a.irrep ^ gb, c.irrep, gb ^ h);
                    const std::size_t n = mine.offset(a.irrep) + row;
                    for (const Pairs::Pair* p = ints.pairs.begin(n);
                         p != ints.pairs.end(n);
                         ++p) {
                        const std::size_t gd = p->irrep_b ^ h;
                        const Layout::Block& b = blocks[p->irrep_b];
                        if (b.dims[2] == 0)
                            continue;
                        const double* y =
                            &Y[gd](occ.size(gd), occ.size(p->irrep_b) + p->b);
                        std::copy(y,
                                  y + b.dims[2],
                                  ints.vvvv.matrix(b.matrix) + b.offset +
                                      p->row * b.strides[0] +
                                      c.index * b.strides[1]);
                    }
                }

                // Writes (vw|tu) into the blocks, for one of the mo_pairs()
                // of this process.  VOVO has the rows of its share.
                void scatter(const std::vector<Eigen::MatrixXd>& Y,
                             MO t,
                             MO u,
                             const Range& occ,
                             const Range& virt,
                             MOIntegrals& ints,
                             Tensor& vovo)
                {
                    const std::size_t h = t.irrep ^ u.irrep;
                    if (t.occupied && !u.occupied)
                        std::swap(t, u);
                    if (!t.occupied && !u.occupied) {
                        if (in_share(t, ints.my_virtuals))
                            scatter_virtual(Y, t, u, occ, virt, ints);
                        if ((t.irrep != u.irrep || t.index != u.index) &&
                            in_share(u, ints.my_virtuals))
                            scatter_virtual(Y, u, t, occ, virt, ints);
                        return;
                    }

                    for (std::size_t gk = 0; gk < Y.size(); ++gk) {
                        const std::size_t gi = gk ^ h;
                        const auto write_ki = [&](Tensor& x,
                                                  const Layout::Block& b,
                                                  std::size_t offset,
                                                  std::size_t stride_k,
                                                  std::size_t stride_i) {
                            double* to = x.matrix(b.matrix) + b.offset + offset;
                            for (std::size_t k = 0; k < occ.size(gk); ++k)
                                for (std::size_t i = 0; i < occ.size(gi); ++i)
                                    to[k * stride_k + i * stride_i] =
                                        Y[gk](k, i);
                        };
                        if (t.occupied) {
                            for (const auto& [l, j] :
                                 {std::pair(t, u), std::pair(u, t)}) {
                                const auto b = ints.oooo.layout().block(
                                    gk, gi, l.irrep, j.irrep);
                                write_ki(ints.oooo,
                                         b,
                                         l.index * b.strides[2] +
                                             j.index * b.strides[3],
                                         b.strides[0],
                                         b.strides[1]);
                            }
                            continue;
                        }
                        {
                            const auto b = ints.ovoo.layout().block(
                                u.irrep, t.irrep, gk, gi);
                            write_ki(ints.ovoo,
                                     b,
                                     u.index * b.strides[0] +
                                         t.index * b.strides[1],
                                     b.strides[2],
                                     b.strides[3]);
                        }
                        const std::size_t gb = gk, gj = gi;
                        const auto b =
                            vovo.layout().block(t.irrep, u.irrep, gb, gj);
                        double* x =
                            vovo.matrix(b.matrix) + b.offset +
                            (t.index - ints.my_virtuals.first(t.irrep)) *
                                b.strides[0] +
                            u.index * b.strides[1];
                        for (std::size_t v = 0; v < virt.size(gb); ++v)
                            for (std::size_t j = 0; j < occ.size(gj); ++j)
                                x[v * b.strides[2] + j * b.strides[3]] =
                                    Y[gb](occ.size(gb) + v, j);
                    }
                }

                // The symmetry orbitals (SOs) of each irrep, or the AOs
                // without symmetry.  Every AO is part of at most one SO of an
                // irrep.
                class SymmetryOrbitals {
                public:
                    SymmetryOrbitals(const Orbitals& orbitals, std::size_t n) :
                        m_no_aos(n)
                    {
                        const std::size_t no_irreps = orbitals.no_irreps();
                        m_parts.resize(n);
                        m_offsets.assign(no_irreps + 1, 0);
                        for (std::size_t g = 0; g < no_irreps; ++g) {
                            if (!orbitals.symmetry) {
                                for (std::size_t p = 0; p < n; ++p)
                                    m_parts[p].push_back({g, p, 1});
                                m_offsets[g + 1] = n;
                                continue;
                            }
                            const Eigen::SparseMatrix<double>& U =
                                orbitals.symmetry->so_basis(orbitals.irreps[g]);
                            for (Eigen::Index s = 0; s < U.outerSize(); ++s)
                                for (Eigen::SparseMatrix<double>::InnerIterator
                                         it(U, s);
                                     it;
                                     ++it)
                                    m_parts[it.row()].push_back(
                                        {g, std::size_t(s), it.value()});
                            m_offsets[g + 1] = m_offsets[g] + U.cols();
                        }
                    }

                    // the SO that AO p is a part of, and its coefficient
                    struct Part {
                        std::size_t irrep, so;
                        double c;
                    };
                    const std::vector<Part>& parts(std::size_t p) const
                    {
                        return m_parts[p];
                    }

                    std::size_t no_irreps() const
                    {
                        return m_offsets.size() - 1;
                    }
                    std::size_t offset(std::size_t g) const
                    {
                        return m_offsets[g];
                    }
                    std::size_t size(std::size_t g) const
                    {
                        return m_offsets[g + 1] - m_offsets[g];
                    }

                    // Y = X U, U the matrix of all SOs
                    void transform(const Eigen::Ref<const Eigen::MatrixXd>& X,
                                   Eigen::MatrixXd& Y) const
                    {
                        Y.setZero(X.rows(), m_offsets.back());
                        for (std::size_t p = 0; p < m_no_aos; ++p)
                            for (const Part& x : m_parts[p])
                                Y.col(m_offsets[x.irrep] + x.so) +=
                                    x.c * X.col(p);
                    }

                private:
                    std::size_t m_no_aos;
                    std::vector<std::vector<Part>> m_parts; // of each AO
                    std::vector<std::size_t> m_offsets;
                };

                // The matrices G[p,q] = G[q,p] of irrep h, given by one
                // element of each set related by symmetry, in the SOs: for
                // each irrep g >= g ^ h the block with rows of irrep g and
                // columns of irrep g ^ h, one after another, each
                // column-major.
                class SOProjection {
                public:
                    SOProjection(const SymmetryOrbitals& sos,
                                 const std::vector<AOPair>& pairs,
                                 std::size_t h) :
                        m_offsets(offsets(sos, h)), m_first(1, 0)
                    {
                        const auto add = [&](std::size_t p,
                                             std::size_t q,
                                             double weight) {
                            for (const SymmetryOrbitals::Part& x : sos.parts(p))
                                for (const SymmetryOrbitals::Part& y :
                                     sos.parts(q))
                                    if ((x.irrep ^ y.irrep) == h &&
                                        x.irrep >= y.irrep)
                                        m_terms.push_back(
                                            {m_offsets[x.irrep] +
                                                 y.so * sos.size(x.irrep) +
                                                 x.so,
                                             weight * x.c * y.c});
                        };
                        for (const AOPair& pq : pairs) {
                            add(pq.p, pq.q, pq.orbit_size);
                            if (pq.p != pq.q)
                                add(pq.q, pq.p, pq.orbit_size);
                            m_first.push_back(m_terms.size());
                        }
                    }

                    // where the block with rows of each irrep begins, and
                    // the size of all
                    static std::vector<std::size_t>
                    offsets(const SymmetryOrbitals& sos, std::size_t h)
                    {
                        std::vector<std::size_t> o(1, 0);
                        for (std::size_t g = 0; g < sos.no_irreps(); ++g)
                            o.push_back(o.back() +
                                        (g >= (g ^ h)
                                             ? sos.size(g) * sos.size(g ^ h)
                                             : 0));
                        return o;
                    }

                    // adds the matrix with the elements VALUES of the pairs
                    void add(const double* values, double* G) const
                    {
                        for (std::size_t x = 0; x + 1 < m_first.size(); ++x)
                            for (std::size_t i = m_first[x]; i < m_first[x + 1];
                                 ++i)
                                G[m_terms[i].offset] +=
                                    m_terms[i].c * values[x];
                    }

                private:
                    struct Term {
                        std::size_t offset;
                        double c;
                    };
                    std::vector<std::size_t> m_offsets;
                    std::vector<std::size_t> m_first; // term of each pair
                    std::vector<Term> m_terms;
                };
            }

            Orbitals make_orbitals(const boost::mpi::communicator& comm,
                                   const core::System& system,
                                   const Eigen::VectorXd& e,
                                   const Eigen::MatrixXd& C,
                                   std::size_t no_occ)
            {
                const std::size_t m = C.cols();
                Orbitals orbitals;

                // the irreps of the orbitals for the symmetry data, and the
                // number g here of each irrep, such that that of a product
                // is g ^ h: each irrep that is not a product of the previous
                // ones gets a bit of its own
                const core::SymmetryData* symmetry = system.scf_symmetry.get();
                std::vector<std::size_t> mo_irreps(m, 0);
                std::size_t no_irreps = 1;
                if (symmetry) {
                    std::vector<std::size_t> x = symmetry->orbital_irreps(C);
                    if (x.size() != m)
                        symmetry = nullptr;
                    else
                        mo_irreps = std::move(x);
                }
                bool use_symmetry = symmetry;
                boost::mpi::broadcast(comm, use_symmetry, 0);
                if (use_symmetry) {
                    require_in_all(comm,
                                   symmetry,
                                   "coupled cluster: the processes have "
                                   "different symmetry data");
                    boost::mpi::broadcast(comm, mo_irreps.data(), int(m), 0);
                    no_irreps = symmetry->no_irreps();
                    orbitals.symmetry = symmetry;
                    orbitals.irreps.assign(1, 0);
                    for (std::size_t x = 1; x < no_irreps; ++x)
                        if (std::find(orbitals.irreps.begin(),
                                      orbitals.irreps.end(),
                                      x) == orbitals.irreps.end()) {
                            const std::size_t n = orbitals.irreps.size();
                            for (std::size_t g = 0; g < n; ++g)
                                orbitals.irreps.push_back(
                                    symmetry->irrep_product(orbitals.irreps[g],
                                                            x));
                        }
                    for (std::size_t& x : mo_irreps)
                        x = std::find(orbitals.irreps.begin(),
                                      orbitals.irreps.end(),
                                      x) -
                            orbitals.irreps.begin();
                } else {
                    std::fill(mo_irreps.begin(), mo_irreps.end(), 0);
                    orbitals.irreps.assign(1, 0);
                }

                std::vector<std::size_t> occ(no_irreps, 0), virt(no_irreps, 0);
                std::vector<std::size_t> order; // the MOs by irrep
                for (std::size_t g = 0; g < no_irreps; ++g) {
                    const std::size_t first = order.size();
                    for (std::size_t t = 0; t < m; ++t)
                        if (mo_irreps[t] == g) {
                            order.push_back(t);
                            ++(t < no_occ ? occ : virt)[g];
                        }
                    Eigen::MatrixXd C_g(C.rows(), order.size() - first);
                    for (std::size_t t = first; t < order.size(); ++t)
                        C_g.col(t - first) = C.col(order[t]);
                    if (use_symmetry)
                        C_g = (symmetry->so_basis(orbitals.irreps[g])
                                   .transpose() *
                               C_g)
                                  .eval();
                    orbitals.C.push_back(std::move(C_g));
                }
                orbitals.occupied = Range(std::move(occ));
                orbitals.virtuals = Range(std::move(virt));

                orbitals.e_occupied.resize(no_occ);
                orbitals.e_virtual.resize(m - no_occ);
                std::size_t i = 0, a = 0;
                for (const std::size_t t : order)
                    if (t < no_occ)
                        orbitals.e_occupied(i++) = e(t);
                    else
                        orbitals.e_virtual(a++) = e(t);
                return orbitals;
            }

            double integral_transformation_memory(const core::System& system,
                                                  const Orbitals& orbitals,
                                                  std::size_t no_processes)
            {
                const core::BasisSetInfo bsi(system.basis_set);
                const double no_ao_pairs =
                    ao_pairs(bsi,
                             distinct_shell_pairs(bsi.m_no_shells,
                                                  orbitals.symmetry))
                        .size();
                const Range& o = orbitals.occupied;
                const Range& v = orbitals.virtuals;
                const double m = o.total() + v.total();
                const auto size = [](const Range& p,
                                     const Range& q,
                                     const Range& r,
                                     const Range& s) {
                    return double(Layout({p, q, r, s}, 2).size());
                };
                double vvvv = 0; // [ab,c,d] for the unordered pairs ab
                const Pairs pairs(v, v);
                for (std::size_t h = 0; h < v.no_irreps(); ++h)
                    vvvv += double(pairs.range().size(h)) *
                            double(Layout({v, v, v, v}, 2).cols(h));
                const double distributed = no_ao_pairs * m * (m + 1) / 2 +
                                           size(v, o, v, o) + size(v, o, v, v) +
                                           vvvv;
                const double replicated =
                    size(o, o, o, o) + size(o, v, o, o) + size(v, o, v, o);
                return 8 * (distributed / no_processes + replicated);
            }

            MOIntegrals transform_integrals(
                const boost::mpi::communicator& comm,
                std::shared_ptr<const core::System> system,
                const core::TwoElectronIntegralEngineFactory& factory,
                const Orbitals& orbitals,
                double threshold)
            {
                const core::BasisSetInfo bsi(system->basis_set);
                const core::SchwartzEstimator& schwartz =
                    *system->basis_set.schwartz_estimator;
                const Range& occ = orbitals.occupied;
                const Range& virt = orbitals.virtuals;
                const std::size_t no_irreps = orbitals.no_irreps();
                const std::size_t n = bsi.m_no_contractions;
                const std::size_t m = occ.total() + virt.total();
                const SymmetryOrbitals sos(orbitals, n);
                // the first MO of each irrep, in the order of list_mos()
                std::vector<std::size_t> first_mo;
                for (std::size_t g = 0; g < no_irreps; ++g)
                    first_mo.push_back(occ.offset(g) + virt.offset(g));
                const std::size_t no_shells = bsi.m_no_shells;
                const std::size_t max_shell_size = bsi.m_max_shell_size;
                const std::size_t no_processes = comm.size();
                const std::size_t rank = comm.rank();

                // the AO pairs pq, by the process that has the (pq|..)
                const std::vector<std::vector<ShellPair>> all_shell_pairs =
                    share_shell_pairs(
                        system->basis_set,
                        distinct_shell_pairs(no_shells, orbitals.symmetry),
                        no_processes);
                std::vector<std::vector<AOPair>> all_ao_pairs;
                for (const auto& pairs : all_shell_pairs)
                    all_ao_pairs.push_back(ao_pairs(bsi, pairs));

                const std::vector<ShellPair>& shell_pairs =
                    all_shell_pairs[rank];
                const std::size_t no_ao_pairs = all_ao_pairs[rank].size();

                MOIntegrals ints;
                ints.shares = share_orbitals(virt, no_processes);
                ints.my_virtuals = ints.shares[rank];
                ints.pairs = Pairs(virt, ints.my_virtuals);
                // [pq,tu] = (pq|tu) for the AO pairs pq of this process and
                // the MOs t >= u, numbered irrep by irrep
                const std::size_t no_mo_pairs = m * (m + 1) / 2;
                std::vector<double, UninitializedAllocator<double>> H;
                Tensor vovo; // the rows of ints.vovo of this process
                bool enough_memory = true;
                try {
                    const Range& mine = ints.my_virtuals;
                    H.resize(no_ao_pairs * no_mo_pairs);
                    ints.oooo = Tensor({occ, occ, occ, occ});
                    ints.ovoo = Tensor({occ, virt, occ, occ});
                    vovo = Tensor({mine, occ, virt, occ}, UNINITIALIZED);
                    ints.vvoo = Tensor({mine, occ, virt, occ}, UNINITIALIZED);
                    ints.vovv = Tensor({mine, occ, virt, virt}, UNINITIALIZED);
                    ints.vvvv =
                        Tensor({ints.pairs.range(), virt, virt}, UNINITIALIZED);
                } catch (const std::bad_alloc&) {
                    enough_memory = false;
                }
                require_in_all(comm,
                               enough_memory,
                               "coupled cluster: not enough memory for the MO "
                               "integrals");

                // first half: for each AO pair pq, the (pq|rs) over all rs
                // transformed to (pq|tu)
                {
                    std::vector<std::size_t> first_row; // of the shell pairs
                    std::size_t no_rows = 0;
                    for (const auto& [P, Q, size] : shell_pairs) {
                        first_row.push_back(no_rows);
                        const std::size_t nP = bsi.m_shell_sizes[P];
                        no_rows += P == Q ? nP * (nP + 1) / 2
                                          : nP * bsi.m_shell_sizes[Q];
                    }

                    std::vector<
                        std::unique_ptr<core::TwoElectronIntegralEngine>>
                        engines;
                    for (std::size_t t = 0; t < no_threads(); ++t)
                        engines.push_back(factory.make(system));

                    TaskCounter tasks(shell_pairs.size());

                    auto work = [&](core::TwoElectronIntegralEngine& engine) {
                        const std::size_t no_requests = std::max<std::size_t>(
                            1, engine.preferred_no_requests());
                        std::vector<core::Request> requests;
                        requests.reserve(no_requests);
                        std::vector<double> buffer(
                            no_requests * max_shell_size * max_shell_size *
                            max_shell_size * max_shell_size);
                        std::vector<double> X(max_shell_size * max_shell_size *
                                              n * n);
                        Eigen::MatrixXd Z, Z_t, x_so, Y(m, m);

                        // Y = C^T x C for a symmetric x, the upper half
                        const auto transform =
                            [&](const Eigen::Ref<const Eigen::MatrixXd>& x) {
                                if (orbitals.symmetry) {
                                    sos.transform(x, Z);
                                    Z_t = Z.transpose();
                                    sos.transform(Z_t, x_so);
                                } else
                                    x_so = x;
                                for (std::size_t g = 0; g < no_irreps; ++g) {
                                    const Eigen::MatrixXd& C_g = orbitals.C[g];
                                    for (std::size_t f = 0; f <= g; ++f) {
                                        const Eigen::MatrixXd& C_f =
                                            orbitals.C[f];
                                        if (C_g.size() == 0 || C_f.size() == 0)
                                            continue;
                                        Z.noalias() = x_so.block(sos.offset(f),
                                                                 sos.offset(g),
                                                                 sos.size(f),
                                                                 sos.size(g)) *
                                                      C_g;
                                        Y.block(first_mo[f],
                                                first_mo[g],
                                                C_f.cols(),
                                                C_g.cols())
                                            .noalias() = C_f.transpose() * Z;
                                    }
                                }
                            };

                        for (std::size_t i; tasks.take(i);) {
                            const std::size_t P = shell_pairs[i].P;
                            const std::size_t Q = shell_pairs[i].Q;
                            const std::size_t nP = bsi.m_shell_sizes[P];
                            const std::size_t nQ = bsi.m_shell_sizes[Q];
                            const std::size_t p0 =
                                bsi.m_first_contraction_in_shell[P];
                            const std::size_t q0 =
                                bsi.m_first_contraction_in_shell[Q];
                            std::fill(
                                X.begin(), X.begin() + nP * nQ * n * n, 0.0);

                            auto flush = [&]() {
                                if (requests.empty())
                                    return;
                                engine.calc(requests);
                                for (const core::Request& r : requests) {
                                    const std::size_t R = r.shells[2];
                                    const std::size_t S = r.shells[3];
                                    const std::size_t r0 =
                                        bsi.m_first_contraction_in_shell[R];
                                    const std::size_t s0 =
                                        bsi.m_first_contraction_in_shell[S];
                                    const std::size_t nR = bsi.m_shell_sizes[R];
                                    const std::size_t nS = bsi.m_shell_sizes[S];
                                    const double* g = r.results;
                                    for (std::size_t p = 0; p < nP; ++p)
                                        for (std::size_t q = 0; q < nQ; ++q) {
                                            double* x =
                                                X.data() + (p * nQ + q) * n * n;
                                            for (std::size_t r = r0;
                                                 r < r0 + nR;
                                                 ++r)
                                                for (std::size_t s = s0;
                                                     s < s0 + nS;
                                                     ++s) {
                                                    const double v = *g++;
                                                    x[r * n + s] = v;
                                                    x[s * n + r] = v;
                                                }
                                        }
                                }
                                requests.clear();
                            };

                            double* b = buffer.data();
                            for (std::size_t R = 0; R < no_shells; ++R)
                                for (std::size_t S = 0; S <= R; ++S) {
                                    const core::ShellQuartetIndex sqi = {
                                        {unsigned(P),
                                         unsigned(Q),
                                         unsigned(R),
                                         unsigned(S)}};
                                    if (schwartz.max_integral(sqi) < threshold)
                                        continue;
                                    requests.push_back({sqi, false, b});
                                    b += nP * nQ * bsi.m_shell_sizes[R] *
                                         bsi.m_shell_sizes[S];
                                    if (requests.size() == no_requests) {
                                        flush();
                                        b = buffer.data();
                                    }
                                }
                            flush();

                            std::size_t row = first_row[i];
                            for (std::size_t p = 0; p < nP; ++p)
                                for (std::size_t q = 0; q < nQ; ++q) {
                                    if (q0 + q > p0 + p)
                                        continue;
                                    const Eigen::Map<const Eigen::MatrixXd> x(
                                        X.data() + (p * nQ + q) * n * n, n, n);
                                    transform(x);
                                    double* h = H.data() + no_mo_pairs * row++;
                                    for (std::size_t t = 0; t < m; ++t)
                                        h = std::copy(
                                            &Y(0, t), &Y(0, t) + t + 1, h);
                                }
                        }
                    };

                    parallel_workers(engines.size(),
                                     [&](std::size_t t) { work(*engines[t]); });
                }

                // second half: (vw|tu) from the (pq|tu) of each MO pair tu,
                // for the tu each process needs.  The (pq|tu) come from the
                // processes that have the pq, for a batch of the tu at a
                // time.
                const std::vector<MO> mos = list_mos(occ, virt);
                std::vector<std::vector<IndexPair>> all_mo_pairs;
                std::size_t max_no_mo_pairs = 0;
                for (std::size_t r = 0; r < no_processes; ++r) {
                    all_mo_pairs.push_back(mo_pairs(mos, ints.shares, r));
                    max_no_mo_pairs =
                        std::max(max_no_mo_pairs, all_mo_pairs[r].size());
                }
                std::size_t all_no_ao_pairs = 0;
                for (const auto& pairs : all_ao_pairs)
                    all_no_ao_pairs += pairs.size();
                const std::size_t batch_size = std::max<std::size_t>(
                    64,
                    MAX_EXCHANGE_SIZE /
                        std::max<std::size_t>(1, all_no_ao_pairs));

                // the (pq|tu) of each process in the SOs, by the irrep of tu
                std::vector<std::vector<SOProjection>> projections(no_irreps);
                parallel_tasks(no_irreps, [&](std::size_t h) {
                    for (const auto& pairs : all_ao_pairs)
                        projections[h].emplace_back(sos, pairs, h);
                });

                std::vector<double, UninitializedAllocator<double>> send, recv;
                for (std::size_t first = 0; first < max_no_mo_pairs;
                     first += batch_size) {
                    // the MO pairs first, ..., last(r) - 1 of process r
                    const auto last = [&](std::size_t r) {
                        return std::min(all_mo_pairs[r].size(),
                                        first + batch_size);
                    };
                    const auto no_pairs = [&](std::size_t r) {
                        return std::max(last(r), first) - first;
                    };

                    std::vector<int> send_counts, send_offsets;
                    std::vector<int> recv_counts, recv_offsets;
                    std::size_t send_size = 0, recv_size = 0;
                    for (std::size_t r = 0; r < no_processes; ++r) {
                        send_offsets.push_back(int(send_size));
                        send_counts.push_back(int(no_pairs(r) * no_ao_pairs));
                        send_size += no_pairs(r) * no_ao_pairs;
                        recv_offsets.push_back(int(recv_size));
                        recv_counts.push_back(
                            int(no_pairs(rank) * all_ao_pairs[r].size()));
                        recv_size += no_pairs(rank) * all_ao_pairs[r].size();
                    }
                    send.resize(send_size);
                    recv.resize(recv_size);

                    // to each process [tu][pq], for some rows pq of H at a
                    // time
                    const std::size_t block = 64;
                    parallel_tasks(
                        (no_ao_pairs + block - 1) / block,
                        [&](std::size_t task) {
                            const std::size_t begin = task * block;
                            const std::size_t end =
                                std::min(no_ao_pairs, begin + block);
                            for (std::size_t r = 0; r < no_processes; ++r)
                                for (std::size_t x = first; x < last(r); ++x) {
                                    const auto& [t, u] = all_mo_pairs[r][x];
                                    const double* h =
                                        H.data() + pair_index(t, u);
                                    double* to = send.data() + send_offsets[r] +
                                                 (x - first) * no_ao_pairs;
                                    for (std::size_t pq = begin; pq < end; ++pq)
                                        to[pq] = h[pq * no_mo_pairs];
                                }
                        });

                    if (no_processes == 1)
                        std::swap(send, recv);
                    else
                        MPI_Alltoallv(send.data(),
                                      send_counts.data(),
                                      send_offsets.data(),
                                      MPI_DOUBLE,
                                      recv.data(),
                                      recv_counts.data(),
                                      recv_offsets.data(),
                                      MPI_DOUBLE,
                                      comm);

                    TaskCounter tasks(no_pairs(rank));
                    parallel_workers(no_threads(), [&](std::size_t) {
                        std::vector<double> G;
                        Eigen::MatrixXd Z;
                        std::vector<Eigen::MatrixXd> Y(no_irreps);
                        for (std::size_t x; tasks.take(x);) {
                            const auto& [t, u] = all_mo_pairs[rank][first + x];
                            const std::size_t h = mos[t].irrep ^ mos[u].irrep;
                            const std::vector<std::size_t> offsets =
                                SOProjection::offsets(sos, h);
                            G.assign(offsets.back(), 0.0);
                            for (std::size_t r = 0; r < no_processes; ++r)
                                projections[h][r].add(
                                    recv.data() + recv_offsets[r] +
                                        x * all_ao_pairs[r].size(),
                                    G.data());

                            // Y[f] = C_f^T G C_g, with g = f ^ h
                            for (std::size_t f = 0; f < no_irreps; ++f) {
                                const std::size_t g = f ^ h;
                                if (f < g)
                                    continue;
                                const Eigen::MatrixXd& C_f = orbitals.C[f];
                                const Eigen::MatrixXd& C_g = orbitals.C[g];
                                const Eigen::Map<const Eigen::MatrixXd> G_fg(
                                    G.data() + offsets[f],
                                    sos.size(f),
                                    sos.size(g));
                                if (C_f.size() == 0 || C_g.size() == 0) {
                                    Y[f].setZero(C_f.cols(), C_g.cols());
                                } else {
                                    Z.noalias() = G_fg * C_g;
                                    Y[f].noalias() = C_f.transpose() * Z;
                                }
                                if (f != g)
                                    Y[g] = Y[f].transpose();
                            }
                            scatter(Y, mos[t], mos[u], occ, virt, ints, vovo);
                        }
                    });
                }
                H = {};

                sum_over_processes(comm, ints.oooo);
                sum_over_processes(comm, ints.ovoo);
                bool enough = true;
                try {
                    if (no_processes > 1)
                        ints.vovo =
                            Tensor({virt, occ, virt, occ}, UNINITIALIZED);
                } catch (const std::bad_alloc&) {
                    enough = false;
                }
                require_in_all(comm,
                               enough,
                               "coupled cluster: not enough memory for the MO "
                               "integrals");
                if (no_processes > 1)
                    gather_rows(comm, ints.shares, vovo, ints.vovo);
                else
                    ints.vovo = std::move(vovo);

                return ints;
            }
        }
    }
}
