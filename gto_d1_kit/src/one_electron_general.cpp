/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "one_electron_general.hpp"

#include <cmath>
#include <stdexcept>

#include "gto_d1_kit/hermite.hpp"
#include "shell_pair_expansion.hpp"

namespace niedoida::gto_d1 {
    namespace {
        void check(unsigned la, unsigned lb)
        {
            if (la > general_max_l || lb > general_max_l)
                throw std::invalid_argument(
                    "gto_d1_kit: angular momentum above its limit");
        }

        // one direction of the integrals over Cartesian functions, by the
        // powers on A and B
        struct Direction {
            double v[general_max_l + 1][general_max_l + 1];  // the integral
            double dA[general_max_l + 1][general_max_l + 1]; // its derivative
        };

        // The overlap and kinetic-energy (if t is not null) integrals of
        // one direction, without the factor exp(-a b / p AB^2).
        void calc_direction(unsigned la, unsigned lb, double a, double b, double AB,
                            Direction& s, Direction* t)
        {
            const double p = a + b;
            thread_local HermiteExpansion e;
            e.set(la + 1, lb + 2, p, -b / p * AB, a / p * AB);
            const double f = std::sqrt(M_PI / p);
            const auto overlap = [&](unsigned i, unsigned j) { return f * e(i, j)[0]; };
            const auto kinetic = [&](unsigned i, unsigned j) {
                return b * (2 * j + 1) * overlap(i, j) - 2 * b * b * overlap(i, j + 2) -
                       (j > 1 ? 0.5 * j * (j - 1) * overlap(i, j - 2) : 0);
            };
            const auto set = [&](const auto& integral, Direction& d) {
                for (unsigned i = 0; i <= la; ++i)
                    for (unsigned j = 0; j <= lb; ++j) {
                        d.v[i][j] = integral(i, j);
                        d.dA[i][j] = 2 * a * integral(i + 1, j) -
                                     (i > 0 ? i * integral(i - 1, j) : 0);
                    }
            };
            set(overlap, s);
            if (t != nullptr)
                set(kinetic, *t);
        }

        // adds c times the derivatives with respect to x, y and z of A of
        // the integrals over spherical functions, integral(x, a, b) being
        // those over the Cartesian functions a and b
        template <class F>
        void add_spherical(unsigned la, unsigned lb, double c, const F& integral,
                           double* const (&g)[3], std::size_t matrix_size,
                           std::size_t Ai, std::size_t Bi)
        {
            const Eigen::MatrixXd& sa = solid_harmonics(la);
            const Eigen::MatrixXd& sb = solid_harmonics(lb);
            for (std::size_t i = 0; i < no_cartesians(la); ++i)
                for (std::size_t j = 0; j < no_cartesians(lb); ++j)
                    for (int x = 0; x < 3; ++x) {
                        const double v = c * integral(x, cartesians(la)[i], cartesians(lb)[j]);
                        for (Eigen::Index ma = 0; ma < sa.rows(); ++ma) {
                            if (sa(ma, i) == 0)
                                continue;
                            double* const row = g[x] + (Ai + ma) * matrix_size + Bi;
                            for (Eigen::Index mb = 0; mb < sb.rows(); ++mb)
                                row[mb] += sa(ma, i) * sb(mb, j) * v;
                        }
                    }
        }
    }

    void general_overlap_gradient(unsigned la, unsigned lb,
                                  double ae, double be, double cc,
                                  double xAB, double yAB, double zAB,
                                  double* gx, double* gy, double* gz,
                                  std::size_t matrix_size, std::size_t Ai, std::size_t Bi)
    {
        check(la, lb);
        const double AB[3] = {xAB, yAB, zAB};
        Direction s[3];
        for (int x = 0; x < 3; ++x)
            calc_direction(la, lb, ae, be, AB[x], s[x], nullptr);

        const auto integral = [&](int x, const Triple& a, const Triple& b) {
            double v = 1;
            for (int y = 0; y < 3; ++y)
                v *= (y == x ? s[y].dA : s[y].v)[a[y]][b[y]];
            return v;
        };
        add_spherical(la, lb, cc, integral, {gx, gy, gz}, matrix_size, Ai, Bi);
    }

    void general_kinetic_gradient(unsigned la, unsigned lb,
                                  double ae, double be, double cc,
                                  double xAB, double yAB, double zAB,
                                  double* gx, double* gy, double* gz,
                                  std::size_t matrix_size, std::size_t Ai, std::size_t Bi)
    {
        check(la, lb);
        const double AB[3] = {xAB, yAB, zAB};
        Direction s[3], t[3];
        for (int x = 0; x < 3; ++x)
            calc_direction(la, lb, ae, be, AB[x], s[x], &t[x]);

        // the sum of the second derivatives in the directions z
        const auto integral = [&](int x, const Triple& a, const Triple& b) {
            double sum = 0;
            for (int z = 0; z < 3; ++z) {
                double v = 1;
                for (int y = 0; y < 3; ++y) {
                    const Direction& d = y == z ? t[y] : s[y];
                    v *= (y == x ? d.dA : d.v)[a[y]][b[y]];
                }
                sum += v;
            }
            return sum;
        };
        add_spherical(la, lb, cc, integral, {gx, gy, gz}, matrix_size, Ai, Bi);
    }

    void general_vne_gradient(unsigned centre, unsigned la, unsigned lb,
                              double ae, double be,
                              const double* A, const double* B, const double* C,
                              const double* bs,
                              double* gx, double* gy, double* gz,
                              std::size_t matrix_size, std::size_t Ai, std::size_t Bi)
    {
        check(la, lb);
        thread_local PairExpander expander;
        thread_local PairExpansion e;
        thread_local HermiteIntegrals integrals;

        expander.calc(la, lb, A, B, ae, be, false, e);
        const double p = ae + be;
        double PC[3];
        for (int x = 0; x < 3; ++x)
            PC[x] = (ae * A[x] + be * B[x]) / p - C[x];
        integrals.calc(la + lb + 1, p, PC, bs);

        // The derivatives with respect to A, B and C are w_P d/dP + w_R
        // d/dR, those with respect to C minus the sum of the other two.
        const double w_P[3] = {ae / p, be / p, -1};
        const double w_R[3] = {1, -1, 0};
        const double f = 2 * M_PI / p;

        const PairPattern& pattern = pair_pattern(la, lb);
        const std::size_t size = pattern.size();
        double* const g[3] = {gx, gy, gz};
        const double* const r = integrals.data();
        for (std::size_t ma = 0, k = 0; ma < 2 * la + 1; ++ma)
            for (std::size_t mb = 0; mb < 2 * lb + 1; ++mb, ++k)
                for (int x = 0; x < 3; ++x) {
                    Triple up = {0, 0, 0};
                    up[x] = 1;
                    const std::size_t step = integrals.offset(up);
                    double d_P = 0;
                    double d_R = 0;
                    for (unsigned i = pattern.first[k]; i < pattern.first[k + 1]; ++i) {
                        const double* const ri = r + integrals.offset(triples()[pattern.index[i]]);
                        d_P += e.c[i] * ri[step];
                        d_R += e.c[(x + 1) * size + i] * ri[0];
                    }
                    g[x][(Ai + ma) * matrix_size + Bi + mb] +=
                        f * (w_P[centre] * d_P + w_R[centre] * d_R);
                }
    }
}
