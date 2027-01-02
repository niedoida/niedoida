/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef GTO_D1_KIT_HERMITE_HPP
#define GTO_D1_KIT_HERMITE_HPP

#include <array>
#include <cstddef>
#include <utility>
#include <vector>

#include <Eigen/Core>

// Hermite Gaussians (McMurchie and Davidson, J. Comput. Phys. 26, 218
// (1978)), for integrals over shells of any angular momentum and their
// derivatives.
namespace niedoida::gto_d1 {
    // the highest order of the Hermite Gaussians and of their integrals
    inline constexpr unsigned hermite_max_order = 20;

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

    // all of them, up to hermite_max_order
    const std::vector<Triple>& triples();

    inline bool is_odd(const Triple& t)
    {
        return (t[0] + t[1] + t[2]) % 2 != 0;
    }

    // the Cartesian functions of a shell, i.e. the triples of order l
    constexpr std::size_t no_cartesians(unsigned l)
    {
        return std::size_t(l + 1) * (l + 2) / 2;
    }

    inline const Triple* cartesians(unsigned l)
    {
        return &triples()[no_triples(l) - no_cartesians(l)];
    }

    // The real solid harmonics of order l (rows) in cartesians(l)
    // (columns), with the normalization, the signs and the order of gto_kit:
    // m = -l, ..., l, but x, y, z for l = 1; l up to hermite_max_order / 2.
    const Eigen::MatrixXd& solid_harmonics(unsigned l);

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
    inline void add_product(double c,
                            const std::array<const double*, 3>& e,
                            const Triple& n,
                            double* h)
    {
        for (unsigned t = 0; t <= n[0]; ++t)
            for (unsigned u = 0; u <= n[1]; ++u) {
                const double c_xy = c * e[0][t] * e[1][u];
                for (unsigned v = 0; v <= n[2]; ++v)
                    h[triple_index(t, u, v)] += c_xy * e[2][v];
            }
    }

    // The integrals
    // (d/dR_x)^t (d/dR_y)^u (d/dR_z)^v F_0(alpha |R|^2), t + u + v up to n.
    class HermiteIntegrals {
    public:
        // boys[m] = F_m(alpha |R|^2), m up to n, or these times a factor,
        // which the integrals then have, too
        void calc(unsigned n, double alpha, const double* R, const double* boys)
        {
            // from the integrals with higher orders k of the Boys function;
            // each step raises t + u + v by one
            const std::size_t s1 = n + 1;
            const std::size_t s2 = s1 * s1;
            m_s1 = s1;
            m_s2 = s2;
            if (m_r.size() < 2 * s1 * s2)
                m_r.resize(2 * s1 * s2);
            double* r = m_r.data();
            double* last = r + s1 * s2;
            double f = 1;
            for (unsigned k = 0; k < n; ++k)
                f *= -2 * alpha;
            for (int k = int(n); k >= 0; --k, f /= -2 * alpha) {
                std::swap(r, last);
                r[0] = f * boys[k];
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
            m_result = r;
        }

        // that of the triple t is data()[offset(t)], and the offset of the
        // sum of two triples is the sum of their offsets
        const double* data() const { return m_result; }

        std::size_t offset(const Triple& t) const
        {
            return t[0] * m_s2 + t[1] * m_s1 + t[2];
        }

    private:
        std::vector<double> m_r;
        const double* m_result = nullptr;
        std::size_t m_s1 = 0;
        std::size_t m_s2 = 0;
    };
}

#endif
