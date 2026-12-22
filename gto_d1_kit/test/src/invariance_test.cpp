/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The integrals depend only on the differences of the centres, so their
// derivatives with respect to all the centres sum to zero.  The
// nuclear-attraction integrals have a kernel for each centre, so this
// checks each kernel against the others: a kernel that is wrong for one
// centre fails it.  The electron-repulsion kernels compute three centres
// and the fourth from them (an old kernel for one centre,
// eri_gradient_2120_4, was wrong by as much as the derivatives
// themselves); for them this checks that the derivatives reach the right
// centres for every order of the shells.

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "gto_d1_kit/gto_d1_kit.hpp"

BOOST_AUTO_TEST_SUITE(gto_d1_kit_invariance_test)

namespace {
    // F_m(T), m = 0 .. n - 1, from the series for the highest m and the
    // downward recursion
    std::vector<double> boys(unsigned n, double T)
    {
        std::vector<double> F(n);
        const unsigned m = n - 1;
        double term = 1.0 / (2 * m + 1);
        double sum = term;
        for (unsigned k = 1; term > 1e-17 * sum; ++k) {
            term *= 2 * T / (2 * m + 2 * k + 1);
            sum += term;
        }
        F[m] = std::exp(-T) * sum;
        for (unsigned i = m; i > 0; --i)
            F[i - 1] = (2 * T * F[i] + std::exp(-T)) / (2 * i - 1);
        return F;
    }

    const double R[4][3] = {{0.1, -0.3, 0.6},
                            {1.2, 0.4, -0.5},
                            {-0.7, 1.1, 0.2},
                            {0.5, -0.9, -0.8}};
    const double e[4] = {1.1, 0.7, 1.3, 0.45};

    // the largest component of the sum of the derivatives over the centres,
    // relative to the largest derivative
    double check(const std::vector<double> (&all)[3],
                 const std::vector<double> (&sum)[3])
    {
        double max_g = 0;
        double max_sum = 0;
        for (unsigned k = 0; k < 3; ++k) {
            for (double g : all[k])
                max_g = std::max(max_g, std::abs(g));
            for (double s : sum[k])
                max_sum = std::max(max_sum, std::abs(s));
        }
        BOOST_REQUIRE_GT(max_g, 0);
        return max_sum / max_g;
    }
}

BOOST_AUTO_TEST_CASE(eri_sum_over_centres)
{
    const double p = e[0] + e[1];
    const double q = e[2] + e[3];
    double PQ2 = 0;
    for (unsigned k = 0; k < 3; ++k) {
        const double P = (e[0] * R[0][k] + e[1] * R[1][k]) / p;
        const double Q = (e[2] * R[2][k] + e[3] * R[3][k]) / q;
        PQ2 += (P - Q) * (P - Q);
    }
    const std::vector<double> bs = boys(10, p * q / (p + q) * PQ2);

    for (unsigned Al = 0; Al <= 2; ++Al)
        for (unsigned Bl = 0; Bl <= 2; ++Bl)
            for (unsigned Cl = 0; Cl <= 2; ++Cl)
                for (unsigned Dl = 0; Dl <= 2; ++Dl) {
                    const std::size_t n =
                        (2 * Al + 1) * (2 * Bl + 1) * (2 * Cl + 1) * (2 * Dl + 1);
                    std::vector<double> sum[3], all[3];
                    for (unsigned k = 0; k < 3; ++k)
                        sum[k].assign(n, 0);
                    for (std::size_t atom = 0; atom < 4; ++atom) {
                        std::vector<double> g[3];
                        for (unsigned k = 0; k < 3; ++k)
                            g[k].assign(n, 0);
                        gto_two_electrons_gradient(
                            atom, Al, Bl, Cl, Dl,
                            e[0], R[0][0], R[0][1], R[0][2],
                            e[1], R[1][0], R[1][1], R[1][2],
                            e[2], R[2][0], R[2][1], R[2][2],
                            e[3], R[3][0], R[3][1], R[3][2],
                            bs.data(), g[0].data(), g[1].data(), g[2].data());
                        for (unsigned k = 0; k < 3; ++k) {
                            all[k].insert(all[k].end(), g[k].begin(), g[k].end());
                            for (std::size_t i = 0; i < n; ++i)
                                sum[k][i] += g[k][i];
                        }
                    }
                    const char* l = "spd";
                    BOOST_TEST_CONTEXT("(" << l[Al] << l[Bl] << "|" << l[Cl] << l[Dl] << ")")
                    {
                        BOOST_CHECK_SMALL(check(all, sum), 1e-10);
                    }
                }
}

BOOST_AUTO_TEST_CASE(ne_sum_over_centres)
{
    const double p = e[0] + e[1];
    double PC2 = 0;
    for (unsigned k = 0; k < 3; ++k) {
        const double P = (e[0] * R[0][k] + e[1] * R[1][k]) / p;
        PC2 += (P - R[2][k]) * (P - R[2][k]);
    }
    const std::vector<double> bs = boys(6, p * PC2);

    for (unsigned Al = 0; Al <= 2; ++Al)
        for (unsigned Bl = 0; Bl <= 2; ++Bl) {
            const std::size_t n = (2 * Al + 1) * (2 * Bl + 1);
            std::vector<double> sum[3], all[3];
            for (unsigned k = 0; k < 3; ++k)
                sum[k].assign(n, 0);
            for (std::size_t atom = 0; atom < 3; ++atom) {
                std::vector<double> g[3];
                for (unsigned k = 0; k < 3; ++k)
                    g[k].assign(n, 0);
                gto_vne_gradient(atom, Al, Bl, e[0], e[1],
                                 R[0][0], R[0][1], R[0][2],
                                 R[1][0], R[1][1], R[1][2],
                                 R[2][0], R[2][1], R[2][2],
                                 bs.data(), g[0].data(), g[1].data(), g[2].data(),
                                 2 * Bl + 1, 0, 0);
                for (unsigned k = 0; k < 3; ++k) {
                    all[k].insert(all[k].end(), g[k].begin(), g[k].end());
                    for (std::size_t i = 0; i < n; ++i)
                        sum[k][i] += g[k][i];
                }
            }
            const char* l = "spd";
            BOOST_TEST_CONTEXT("<" << l[Al] << "|" << l[Bl] << ">")
            {
                BOOST_CHECK_SMALL(check(all, sum), 1e-10);
            }
        }
}

BOOST_AUTO_TEST_SUITE_END()
