/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The density matrix and the fitting coefficients are contracted first,
// into Hermite Gaussians (McMurchie and Davidson, J. Comput. Phys. 26, 218
// (1978)): the products of the primitives of a pair of shells become one
// charge distribution for each pair of exponents,
//
//   sum_tuv h_tuv (d/dP_x)^t (d/dP_y)^u (d/dP_z)^v exp(-p |r - P|^2),
//
// and so does each primitive of an auxiliary shell.  What is left is the
// repulsion of such distributions, whose derivatives are Hermite integrals
// again (Ahmadi and Almlof, Chem. Phys. Lett. 246, 364 (1995); White and
// Head-Gordon, J. Chem. Phys. 104, 2620 (1996)).

#include "core_kit/fitted_coulomb_gradient.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

#include <boost/mpi/communicator.hpp>

#include "core_kit/parallel_shell_quartets.hpp"
#include "core_kit/schwartz_estimator.hpp"
#include "misc_kit/special_functions.hpp"
#include "misc_kit/threadpool.hpp"

namespace {
    using namespace niedoida;
    using Eigen::Index;

    // the highest order of the Boys function of misc::fast_boys
    constexpr unsigned max_order = 20;

    // products of primitives with a factor exp(-a b / (a + b) |AB|^2)
    // below 1e-20 are left out
    constexpr double max_exponent = 46;

    // pairs of shells with a Schwarz estimate below this are left out
    constexpr double pair_threshold = 1e-10;

    // Three non-negative numbers t, u, v: the powers of x, y, z in a
    // Cartesian Gaussian or the orders of a Hermite one.  They are numbered
    // by increasing t + u + v, so that those up to an order come first
    // among those up to any higher one.
    using Triple = std::array<unsigned, 3>;

    // the number of triples with t + u + v up to order
    constexpr std::size_t no_triples(unsigned order)
    {
        return std::size_t(order + 1) * (order + 2) * (order + 3) / 6;
    }

    constexpr std::size_t triple_index(unsigned t, unsigned u, unsigned v)
    {
        const unsigned n = t + u + v;
        return std::size_t(n) * (n + 1) * (n + 2) / 6 +
               std::size_t(u + v) * (u + v + 1) / 2 + v;
    }

    const std::vector<Triple>& triples()
    {
        static const std::vector<Triple> all = [] {
            std::vector<Triple> r;
            for (unsigned n = 0; n <= max_order; ++n)
                for (unsigned uv = 0; uv <= n; ++uv)
                    for (unsigned v = 0; v <= uv; ++v)
                        r.push_back({n - uv, uv - v, v});
            return r;
        }();
        return all;
    }

    bool is_odd(const Triple& t) { return (t[0] + t[1] + t[2]) % 2 != 0; }

    // the Cartesian functions of a shell, i.e. the triples of order l
    constexpr std::size_t no_cartesians(unsigned l)
    {
        return std::size_t(l + 1) * (l + 2) / 2;
    }

    const Triple* cartesians(unsigned l)
    {
        return &triples()[no_triples(l) - no_cartesians(l)];
    }

    // The real solid harmonics of order l (rows) in cartesians(l)
    // (columns), with the normalization, the signs and the order of gto_kit:
    // m = -l, ..., l, but x, y, z for l = 1.  Helgaker, Jorgensen, Olsen,
    // Molecular Electronic-Structure Theory, eqs. 6.4.47-50.
    Eigen::MatrixXd make_solid_harmonics(int l)
    {
        const auto factorial = [](int n) { return std::tgamma(n + 1.0); };
        const auto binomial = [&](int n, int k) {
            return factorial(n) / (factorial(k) * factorial(n - k));
        };

        const std::size_t first = no_triples(l) - no_cartesians(l);
        Eigen::MatrixXd c = Eigen::MatrixXd::Zero(2 * l + 1, no_cartesians(l));

        for (int m = -l; m <= l; ++m) {
            const int am = std::abs(m);
            const int odd = m < 0 ? 1 : 0;
            const double norm =
                std::sqrt((m == 0 ? 1 : 2) * factorial(l + am) *
                          factorial(l - am)) /
                (std::pow(2.0, am) * factorial(l));
            const int row = l != 1 ? m + l : (m == 1 ? 0 : (m == -1 ? 1 : 2));

            for (int t = 0; 2 * t <= l - am; ++t)
                for (int u = 0; u <= t; ++u)
                    for (int w = odd; w <= am; w += 2) {
                        const double sign = (t + (w - odd) / 2) % 2 ? -1 : 1;
                        const std::size_t i =
                            triple_index(2 * t + am - 2 * u - w,
                                         2 * u + w,
                                         l - 2 * t - am);
                        c(row, i - first) += norm * sign * std::pow(0.25, t) *
                                             binomial(l, t) *
                                             binomial(l - t, am + t) *
                                             binomial(t, u) * binomial(am, w);
                    }
        }
        return c;
    }

    const Eigen::MatrixXd& solid_harmonics(unsigned l)
    {
        static const std::vector<Eigen::MatrixXd> all = [] {
            std::vector<Eigen::MatrixXd> r;
            for (unsigned k = 0; k <= max_order / 2; ++k)
                r.push_back(make_solid_harmonics(k));
            return r;
        }();
        return all[l];
    }

    // a shell with the normalization of the primitives in the coefficients
    struct GaussianShell {
        std::size_t atom;
        Eigen::Vector3d r;
        std::vector<unsigned> l;
        unsigned max_l;
        Eigen::VectorXd exps;
        Eigen::MatrixXd coeffs; // l.size() x exps.size()
        std::size_t first, size; // its functions in the basis set
    };

    std::vector<GaussianShell> make_shells(const core::System& system,
                                           const core::BasisSet& basis_set)
    {
        std::vector<GaussianShell> shells;
        std::size_t first = 0;
        for (std::size_t a = 0; a < system.atoms.size(); ++a)
            for (const core::Shell* s :
                 basis_set.atomic_basis_sets()[a]->valence_shells()) {
                GaussianShell shell{a,
                                    system.atoms[a]->coords,
                                    s->l(),
                                    s->l_max(),
                                    s->primitive_exps(),
                                    s->contraction_coeffs(),
                                    first,
                                    s->real_size()};
                for (std::size_t i = 0; i < shell.l.size(); ++i) {
                    const unsigned l = shell.l[i];
                    for (Index k = 0; k < shell.exps.size(); ++k)
                        shell.coeffs(i, k) *=
                            std::sqrt(2 / std::tgamma(1.5 + l) * (2 * l + 1) /
                                      (4 * M_PI)) *
                            std::pow(2 * shell.exps[k], 0.75 + l / 2.0);
                }
                first += shell.size;
                shells.push_back(std::move(shell));
            }
        return shells;
    }

    unsigned max_l(const std::vector<GaussianShell>& shells)
    {
        unsigned l = 0;
        for (const GaussianShell& s : shells)
            l = std::max(l, s.max_l);
        return l;
    }

    // One direction of the product of two primitives, without its factor
    // exp(-a b / (a + b) |AB|^2):
    // x_A^i x_B^j exp(-p x_P^2) = sum_t E(i, j)[t] (d/dP)^t exp(-p x_P^2).
    class HermiteExpansion {
    public:
        // i up to li, j up to lj; PA = P - A, PB = P - B
        void set(unsigned li, unsigned lj, double p, double PA, double PB)
        {
            resize(li, lj + 1, li + lj + 2);
            const double f = 1 / (2 * p);
            row(0, 0)[0] = 1;
            for (unsigned i = 0; i <= li; ++i) {
                if (i > 0)
                    raise(row(i - 1, 0), i - 1, f, PA, row(i, 0));
                for (unsigned j = 1; j <= lj; ++j)
                    raise(row(i, j - 1), i + j - 1, f, PB, row(i, j));
            }
        }

        // The expansion of the derivatives with respect to A of what e
        // expands, for i up to li, one less than that of e; a is the
        // exponent on A: 2 a E(i + 1, j) - i E(i - 1, j).
        void set_derivative(const HermiteExpansion& e,
                            unsigned li,
                            unsigned lj,
                            double a)
        {
            resize(li, e.m_nj, e.m_nt);
            for (unsigned i = 0; i <= li; ++i)
                for (unsigned j = 0; j <= lj; ++j) {
                    double* const to = row(i, j);
                    const double* const up = e(i + 1, j);
                    for (unsigned t = 0; t <= i + j + 1; ++t)
                        to[t] = 2 * a * up[t];
                    if (i > 0) {
                        const double* const down = e(i - 1, j);
                        for (unsigned t = 0; t < i + j; ++t)
                            to[t] -= i * down[t];
                    }
                }
        }

        const double* operator()(unsigned i, unsigned j) const
        {
            return &m_e[(i * m_nj + j) * m_nt];
        }

    private:
        void resize(unsigned li, std::size_t nj, std::size_t nt)
        {
            m_nj = nj;
            m_nt = nt;
            m_e.assign((li + 1) * nj * nt, 0);
        }

        double* row(unsigned i, unsigned j)
        {
            return &m_e[(i * m_nj + j) * m_nt];
        }

        // from, with t up to n, times x_A or x_B, X being that centre
        static void raise(const double* from,
                          unsigned n,
                          double f,
                          double PX,
                          double* to)
        {
            for (unsigned t = 0; t <= n; ++t) {
                to[t + 1] += f * from[t];
                to[t] += PX * from[t];
                if (t > 0)
                    to[t - 1] += t * from[t];
            }
        }

        std::vector<double> m_e;
        std::size_t m_nj = 0;
        std::size_t m_nt = 0;
    };

    // adds c times the product of the expansions of x, y and z, with t, u
    // and v up to n[0], n[1] and n[2], to the coefficients h of the triples
    void add_product(double c,
                     const std::array<const double*, 3>& e,
                     const Triple& n,
                     std::vector<double>& h)
    {
        for (unsigned t = 0; t <= n[0]; ++t)
            for (unsigned u = 0; u <= n[1]; ++u) {
                const double c_xy = c * e[0][t] * e[1][u];
                for (unsigned v = 0; v <= n[2]; ++v)
                    h[triple_index(t, u, v)] += c_xy * e[2][v];
            }
    }

    // sum_tuv h_tuv (-d/dP_x)^t (-d/dP_y)^u (-d/dP_z)^v exp(-p |r - P|^2),
    // t + u + v up to l: with these signs h can be contracted with the
    // derivatives with respect to the centre of the other distribution.
    struct AuxiliaryCharge {
        std::size_t atom;
        Eigen::Vector3d P;
        double p;
        unsigned l;
        std::vector<double> h;
    };

    // the charge distribution with the coefficients d, by primitives
    std::vector<AuxiliaryCharge>
    make_auxiliary_charges(const std::vector<GaussianShell>& shells,
                           const Eigen::VectorXd& d)
    {
        std::vector<AuxiliaryCharge> charges;
        HermiteExpansion e;
        for (const GaussianShell& s : shells)
            for (Index k = 0; k < s.exps.size(); ++k) {
                AuxiliaryCharge q{s.atom, s.r, s.exps[k], s.max_l, {}};
                q.h.assign(no_triples(q.l), 0);
                e.set(q.l, 0, q.p, 0, 0);

                std::size_t first = s.first;
                for (std::size_t i = 0; i < s.l.size(); ++i) {
                    const unsigned l = s.l[i];
                    const Eigen::VectorXd c = s.coeffs(i, k) *
                                              solid_harmonics(l).transpose() *
                                              d.segment(first, 2 * l + 1);
                    const Triple* const xyz = cartesians(l);
                    for (Index m = 0; m < c.size(); ++m)
                        add_product(c[m],
                                    {e(xyz[m][0], 0),
                                     e(xyz[m][1], 0),
                                     e(xyz[m][2], 0)},
                                    xyz[m],
                                    q.h);
                    first += 2 * l + 1;
                }

                for (std::size_t m = 0; m < q.h.size(); ++m)
                    if (is_odd(triples()[m]))
                        q.h[m] = -q.h[m];

                charges.push_back(std::move(q));
            }
        return charges;
    }

    class Repulsion {
    public:
        // Writes to v the repulsion of q and of
        // (d/dP_x)^t (d/dP_y)^u (d/dP_z)^v exp(-p |r - P|^2)
        // for all the triples up to order l.
        void calc(double p,
                  const Eigen::Vector3d& P,
                  unsigned l,
                  const AuxiliaryCharge& q,
                  double* v)
        {
            static const double two_pi_5_2 = 2 * std::pow(M_PI, 2.5);

            const unsigned n = l + q.l;
            assert(n <= max_order);

            const Eigen::Vector3d R = P - q.P;
            const double alpha = p * q.p / (p + q.p);
            misc::fast_boys.generalized_boys(
                n,
                alpha * R.squaredNorm(),
                two_pi_5_2 / (p * q.p * std::sqrt(p + q.p)),
                m_boys);

            // r(t, u, v), the derivatives of the repulsion of two s
            // functions, from the integrals with higher orders k of the Boys
            // function; each step raises t + u + v by one
            const std::size_t s1 = n + 1;
            const std::size_t s2 = s1 * s1;
            if (m_r.size() < 2 * s1 * s2)
                m_r.resize(2 * s1 * s2);
            double* r = m_r.data();
            double* last = r + s1 * s2;
            double f = std::pow(-2 * alpha, int(n));
            for (int k = int(n); k >= 0; --k, f /= -2 * alpha) {
                std::swap(r, last);
                r[0] = f * m_boys[k];
                const unsigned order = n - unsigned(k);
                for (unsigned c = 1; c <= order; ++c)
                    r[c] = R[2] * last[c - 1] +
                           (c > 1 ? (c - 1) * last[c - 2] : 0);
                for (unsigned b = 1; b <= order; ++b)
                    for (unsigned c = 0; b + c <= order; ++c) {
                        const std::size_t i = b * s1 + c;
                        r[i] = R[1] * last[i - s1] +
                               (b > 1 ? (b - 1) * last[i - 2 * s1] : 0);
                    }
                for (unsigned a = 1; a <= order; ++a)
                    for (unsigned b = 0; a + b <= order; ++b)
                        for (unsigned c = 0; a + b + c <= order; ++c) {
                            const std::size_t i = a * s2 + b * s1 + c;
                            r[i] = R[0] * last[i - s2] +
                                   (a > 1 ? (a - 1) * last[i - 2 * s2] : 0);
                        }
            }

            const std::size_t nq = q.h.size();
            const auto offset = [&](const Triple& t) {
                return t[0] * s2 + t[1] * s1 + t[2];
            };
            m_offsets.resize(nq);
            for (std::size_t m = 0; m < nq; ++m)
                m_offsets[m] = offset(triples()[m]);

            for (std::size_t i = 0; i < no_triples(l); ++i) {
                const double* const ri = r + offset(triples()[i]);
                double sum = 0;
                for (std::size_t m = 0; m < nq; ++m)
                    sum += q.h[m] * ri[m_offsets[m]];
                v[i] = sum;
            }
        }

    private:
        double m_boys[max_order + 1] = {};
        std::vector<double> m_r;
        std::vector<std::size_t> m_offsets;
    };

    // The gradient with respect to P of the repulsion of the distribution
    // sum_tuv h_tuv (d/dP_x)^t (d/dP_y)^u (d/dP_z)^v exp(-p |r - P|^2), t +
    // u + v up to l, and the one for which v was calculated, up to order l +
    // 1.
    Eigen::Vector3d
    gradient(const std::vector<double>& h, unsigned l, const double* v)
    {
        Eigen::Vector3d g = Eigen::Vector3d::Zero();
        for (std::size_t i = 0; i < no_triples(l); ++i) {
            const Triple& t = triples()[i];
            g[0] += h[i] * v[triple_index(t[0] + 1, t[1], t[2])];
            g[1] += h[i] * v[triple_index(t[0], t[1] + 1, t[2])];
            g[2] += h[i] * v[triple_index(t[0], t[1], t[2] + 1)];
        }
        return g;
    }

    // the sum of one thread, with its scratch space
    class Task {
    public:
        Task(const std::vector<GaussianShell>& shells,
             const std::vector<AuxiliaryCharge>& charges,
             const Eigen::MatrixXd& P,
             const std::vector<char>& is_wanted) :
            g(Eigen::MatrixXd::Zero(is_wanted.size(), 3)),
            m_shells(shells),
            m_charges(charges),
            m_P(P),
            m_is_wanted(is_wanted)
        {
        }

        // adds the derivatives of sum_C d_C (C|ij) P_ij with i in shell r
        // and j in shell s, or the other way round
        void add_pair(std::size_t r, std::size_t s)
        {
            const GaussianShell& A = m_shells[r];
            const GaussianShell& B = m_shells[s];
            const unsigned l = A.max_l + B.max_l;
            const std::size_t nv = no_triples(l + 1);
            const double AB2 = (A.r - B.r).squaredNorm();

            set_cartesian_density(A, B, r == s ? 1 : 2);

            for (Index ka = 0; ka < A.exps.size(); ++ka)
                for (Index kb = 0; kb < B.exps.size(); ++kb) {
                    const double a = A.exps[ka];
                    const double b = B.exps[kb];
                    const double p = a + b;
                    const double exponent = a * b / p * AB2;
                    if (exponent > max_exponent)
                        continue;

                    const Eigen::Vector3d P = (a * A.r + b * B.r) / p;
                    for (int x = 0; x < 3; ++x) {
                        m_e[x].set(A.max_l + 1,
                                   B.max_l,
                                   p,
                                   P[x] - A.r[x],
                                   P[x] - B.r[x]);
                        m_de[x].set_derivative(m_e[x], A.max_l, B.max_l, a);
                    }
                    set_charge(A, ka, B, kb, std::exp(-exponent));

                    m_sum_v.assign(nv, 0);
                    m_v.resize(nv);
                    Eigen::Vector3d gP = Eigen::Vector3d::Zero();
                    for (const AuxiliaryCharge& q : m_charges) {
                        if (is_skipped(A.atom, B.atom, q.atom))
                            continue;
                        m_repulsion.calc(p, P, l + 1, q, m_v.data());
                        for (std::size_t i = 0; i < nv; ++i)
                            m_sum_v[i] += m_v[i];
                        // to move q is to move A and B the other way
                        const Eigen::Vector3d gq =
                            gradient(m_h, l, m_v.data());
                        gP += gq;
                        g.row(q.atom) -= gq.transpose();
                    }

                    for (int x = 0; x < 3; ++x) {
                        double gA = 0;
                        for (std::size_t i = 0; i < nv; ++i)
                            gA += m_dh[x][i] * m_sum_v[i];
                        g(A.atom, x) += gA;
                        g(B.atom, x) += gP[x] - gA;
                    }
                }
        }

        // adds the derivatives of -1/2 sum_CD d_C (C|D) d_D with C in
        // charge i and D in one of those before it, or the other way round
        void add_auxiliary(std::size_t i)
        {
            const AuxiliaryCharge& c = m_charges[i];

            m_h = c.h;
            for (std::size_t m = 0; m < m_h.size(); ++m)
                if (is_odd(triples()[m]))
                    m_h[m] = -m_h[m];

            m_v.resize(no_triples(c.l + 1));
            for (std::size_t j = 0; j < i; ++j) {
                const AuxiliaryCharge& d = m_charges[j];
                if (is_skipped(c.atom, c.atom, d.atom))
                    continue;
                m_repulsion.calc(c.p, c.P, c.l + 1, d, m_v.data());
                const Eigen::Vector3d gc = gradient(m_h, c.l, m_v.data());
                g.row(c.atom) -= gc.transpose();
                g.row(d.atom) += gc.transpose();
            }
        }

        // of all the atoms, but right only for those wanted
        Eigen::MatrixXd g;

    private:
        // the derivatives are zero with all the centres on one atom
        bool is_skipped(std::size_t a, std::size_t b, std::size_t c) const
        {
            return (a == b && b == c) ||
                   !(m_is_wanted[a] || m_is_wanted[b] || m_is_wanted[c]);
        }

        // sets m_density to f times the density matrix between Cartesian
        // functions, for each pair of subshells
        void set_cartesian_density(const GaussianShell& A,
                                   const GaussianShell& B,
                                   double f)
        {
            m_density.clear();
            std::size_t first_a = A.first;
            for (const unsigned la : A.l) {
                std::size_t first_b = B.first;
                for (const unsigned lb : B.l) {
                    m_density.emplace_back(
                        f * solid_harmonics(la).transpose() *
                        m_P.block(first_a, first_b, 2 * la + 1, 2 * lb + 1) *
                        solid_harmonics(lb));
                    first_b += 2 * lb + 1;
                }
                first_a += 2 * la + 1;
            }
        }

        // Sets m_h to the charge distribution of the primitives ka and kb,
        // whose Gaussian product factor is f, and m_dh to its derivatives
        // with respect to x, y and z of A.
        void set_charge(const GaussianShell& A,
                        Index ka,
                        const GaussianShell& B,
                        Index kb,
                        double f)
        {
            const unsigned l = A.max_l + B.max_l;
            m_h.assign(no_triples(l), 0);
            for (std::vector<double>& h : m_dh)
                h.assign(no_triples(l + 1), 0);

            for (std::size_t ia = 0; ia < A.l.size(); ++ia)
                for (std::size_t ib = 0; ib < B.l.size(); ++ib) {
                    const Eigen::MatrixXd& D = m_density[ia * B.l.size() + ib];
                    const Triple* const xyz_a = cartesians(A.l[ia]);
                    const Triple* const xyz_b = cartesians(B.l[ib]);
                    const double c = f * A.coeffs(ia, ka) * B.coeffs(ib, kb);

                    for (Index i = 0; i < D.rows(); ++i)
                        for (Index j = 0; j < D.cols(); ++j) {
                            const Triple& a = xyz_a[i];
                            const Triple& b = xyz_b[j];
                            std::array<const double*, 3> e;
                            Triple n;
                            for (int x = 0; x < 3; ++x) {
                                e[x] = m_e[x](a[x], b[x]);
                                n[x] = a[x] + b[x];
                            }
                            add_product(c * D(i, j), e, n, m_h);

                            for (int x = 0; x < 3; ++x) {
                                std::array<const double*, 3> de = e;
                                Triple dn = n;
                                de[x] = m_de[x](a[x], b[x]);
                                dn[x] += 1;
                                add_product(c * D(i, j), de, dn, m_dh[x]);
                            }
                        }
                }
        }

        const std::vector<GaussianShell>& m_shells;
        const std::vector<AuxiliaryCharge>& m_charges;
        const Eigen::MatrixXd& m_P;
        const std::vector<char>& m_is_wanted;

        Repulsion m_repulsion;
        std::vector<Eigen::MatrixXd> m_density;
        HermiteExpansion m_e[3];
        HermiteExpansion m_de[3];
        std::vector<double> m_h;
        std::vector<double> m_dh[3];
        std::vector<double> m_v;
        std::vector<double> m_sum_v;
    };
}

namespace niedoida {
    namespace core {
        Eigen::MatrixXd
        fitted_coulomb_gradient(std::shared_ptr<const System> system,
                                const Eigen::MatrixXd& P,
                                const Eigen::VectorXd& d,
                                const double charge_bound,
                                const std::vector<unsigned>& atoms)
        {
            const std::vector<GaussianShell> shells =
                make_shells(*system, system->basis_set);
            const std::vector<GaussianShell> aux_shells =
                make_shells(*system, *system->aux_basis_set);

            // see Repulsion::calc and its calls
            if (std::max(2 * max_l(shells), max_l(aux_shells)) + 1 +
                    max_l(aux_shells) >
                max_order)
                throw std::invalid_argument(
                    "the gradient of density fitting is not available for "
                    "shells of such high angular momenta");

            const std::vector<AuxiliaryCharge> charges =
                make_auxiliary_charges(aux_shells, d);

            std::vector<char> is_wanted(system->atoms.size(), false);
            for (const unsigned a : atoms)
                is_wanted[a] = true;

            // The pairs of shells, then the auxiliary charges.  The
            // processes deal them out by their numbers, before the estimates
            // below: those depend on the density matrix, which may differ
            // between the processes by rounding.
            const std::size_t no_shells = shells.size();
            const std::size_t no_pairs = no_shells * (no_shells + 1) / 2;
            const std::size_t no_items = no_pairs + charges.size();

            const boost::mpi::communicator comm;
            const std::size_t rank = comm.rank();
            const std::size_t no_ranks = comm.size();

            std::vector<std::pair<unsigned, unsigned>> pairs;
            pairs.reserve(no_pairs);
            for (unsigned s = 0; s < no_shells; ++s)
                for (unsigned r = 0; r <= s; ++r)
                    pairs.emplace_back(r, s);

            const SchwartzEstimator& schwartz =
                *system->basis_set.schwartz_estimator;

            const auto is_negligible = [&](unsigned r, unsigned s) {
                const double max_P = P.block(shells[r].first,
                                             shells[s].first,
                                             shells[r].size,
                                             shells[s].size)
                                         .cwiseAbs()
                                         .maxCoeff();
                return 2 * max_P * charge_bound *
                           std::sqrt(schwartz.max_integral({{r, s, r, s}})) <
                       pair_threshold;
            };

            std::vector<Task> tasks(no_shell_quartet_tasks(),
                                    Task(shells, charges, P, is_wanted));
            std::atomic<std::size_t> no_taken = 0;

            const auto run = [&](Task& task) {
                for (;;) {
                    const std::size_t i = no_taken++ * no_ranks + rank;
                    if (i >= no_items)
                        return;
                    if (i >= no_pairs)
                        task.add_auxiliary(i - no_pairs);
                    else if (!is_negligible(pairs[i].first, pairs[i].second))
                        task.add_pair(pairs[i].first, pairs[i].second);
                }
            };

            if (tasks.size() == 1)
                run(tasks.front());
            else {
                misc::ThreadPool& pool = misc::GlobalThreadPool::instance();
                for (Task& task : tasks)
                    pool.schedule([&run, &task]() { run(task); });
                pool.wait();
            }

            std::vector<Eigen::MatrixXd> of_tasks;
            for (const Task& task : tasks)
                of_tasks.push_back(task.g);
            const Eigen::MatrixXd g = sum_shares(comm, of_tasks);

            Eigen::MatrixXd of_atoms(atoms.size(), 3);
            for (std::size_t i = 0; i < atoms.size(); ++i)
                of_atoms.row(i) = g.row(atoms[i]);
            return of_atoms;
        }
    }
}
