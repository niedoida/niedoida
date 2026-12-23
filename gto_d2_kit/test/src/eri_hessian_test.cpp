/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks eri_hessian against finite differences of the first derivatives from
// gto_d1_kit, for every combination of s, p and d shells on four centers.

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

#include "gto_d1_kit/gto_d1_kit.hpp"
#include "gto_d2_kit/eri_hessian.hpp"
#include "misc_kit/special_functions.hpp"

using namespace niedoida;

namespace {
    using Centers = std::array<std::array<double, 3>, 4>;

    constexpr std::size_t no_primitives = 2;
    const double exps[4][no_primitives] = {
        {1.1, 0.3}, {1.7, 0.6}, {0.9, 0.4}, {1.3, 0.5}};
    const double coeffs[4][no_primitives] = {
        {0.4, 0.7}, {0.8, -0.3}, {0.5, 0.6}, {0.9, 0.2}};
    const Centers centers = {{{1.1, 2.3, 1.6},
                              {0.1, 0.3, 0.6},
                              {1.4, 1.7, -0.2},
                              {-0.3, 0.9, 1.2}}};

    using Quartet = std::array<unsigned, 4>;

    std::size_t no_integrals(const Quartet& l)
    {
        return (2 * l[0] + 1) * (2 * l[1] + 1) * (2 * l[2] + 1) *
               (2 * l[3] + 1);
    }

    // derivatives with respect to all the centers: [3 * center + axis][integral]
    std::vector<double> gradient(const Quartet& l, const Centers& r)
    {
        const std::size_t size = no_integrals(l);
        const unsigned no_boys = l[0] + l[1] + l[2] + l[3] + 1;
        std::vector<double> g(12 * size);
        for (std::size_t n = 0; n < 16; ++n) {
            double e[4];
            double c = 1;
            for (unsigned a = 0; a < 4; ++a) {
                e[a] = exps[a][n >> a & 1];
                c *= coeffs[a][n >> a & 1];
            }
            const double p = e[0] + e[1];
            const double q = e[2] + e[3];
            double r2 = 0;
            for (unsigned k = 0; k < 3; ++k) {
                const double d = (e[0] * r[0][k] + e[1] * r[1][k]) / p -
                                 (e[2] * r[2][k] + e[3] * r[3][k]) / q;
                r2 += d * d;
            }
            std::vector<double> bs(no_boys + 1);
            misc::fast_boys.generalized_boys(
                no_boys, p * q / (p + q) * r2, c, bs.data());
            for (unsigned a = 0; a < 4; ++a)
                gto_two_electrons_gradient(a,
                                           l[0], l[1], l[2], l[3],
                                           e[0], r[0][0], r[0][1], r[0][2],
                                           e[1], r[1][0], r[1][1], r[1][2],
                                           e[2], r[2][0], r[2][1], r[2][2],
                                           e[3], r[3][0], r[3][1], r[3][2],
                                           bs.data(),
                                           &g[(3 * a + 0) * size],
                                           &g[(3 * a + 1) * size],
                                           &g[(3 * a + 2) * size]);
        }
        return g;
    }

    std::vector<double> hessian(const Quartet& l, const Centers& r)
    {
        std::vector<double> h(9 * gto_d2::eri_hessian_no_blocks *
                              no_integrals(l));
        std::array<gto_d2::Shell, 4> s;
        for (unsigned a = 0; a < 4; ++a)
            s[a] = {l[a], r[a].data(), no_primitives, exps[a], coeffs[a]};
        gto_d2::eri_hessian(s[0], s[1], s[2], s[3], h.data());
        return h;
    }

    void check(const Quartet& l, const Centers& r0)
    {
        const std::size_t size = no_integrals(l);
        const std::vector<double> h = hessian(l, r0);

        double max = 0;
        for (const double x : h)
            max = std::max(max, std::abs(x));

        // error of the five-point formula: step^4
        const double step = 2e-3;
        double max_error = 0;
        for (unsigned a = 0; a < 4; ++a)
            for (unsigned k = 0; k < 3; ++k) {
                std::vector<double> fd(12 * size);
                const double weights[4][2] = {
                    {-2, 1.0 / 12}, {-1, -2.0 / 3}, {1, 2.0 / 3}, {2, -1.0 / 12}};
                for (const auto& [shift, weight] : weights) {
                    Centers r = r0;
                    r[a][k] += shift * step;
                    const std::vector<double> g = gradient(l, r);
                    for (std::size_t i = 0; i < fd.size(); ++i)
                        fd[i] += weight / step * g[i];
                }
                for (unsigned b = a; b < 4; ++b)
                    for (unsigned m = 0; m < 3; ++m) {
                        const std::size_t component =
                            9 * gto_d2::eri_hessian_block(a, b) + 3 * k + m;
                        for (std::size_t i = 0; i < size; ++i)
                            max_error = std::max(
                                max_error,
                                std::abs(h[component * size + i] -
                                         fd[(3 * b + m) * size + i]));
                    }
            }
        BOOST_TEST_INFO("(" << l[0] << l[1] << "|" << l[2] << l[3] << ")");
        BOOST_CHECK_SMALL(max_error / max, 1e-8);
    }
}

BOOST_AUTO_TEST_SUITE(gto_d2_kit_eri_hessian_test)

BOOST_AUTO_TEST_CASE(eri_hessian_all_quartets)
{
    for (unsigned a = 0; a <= 2; ++a)
        for (unsigned b = 0; b <= 2; ++b)
            for (unsigned c = 0; c <= 2; ++c)
                for (unsigned d = 0; d <= 2; ++d)
                    check({a, b, c, d}, centers);
}

// centers on one atom, all centers on a line
BOOST_AUTO_TEST_CASE(eri_hessian_special_positions)
{
    Centers r = centers;
    r[1] = r[0];
    check({2, 1, 1, 0}, r);
    r[3] = r[2];
    check({2, 2, 1, 1}, r);
    r[2] = r[3] = r[0];
    check({1, 2, 2, 1}, r);
    for (unsigned a = 0; a < 4; ++a)
        r[a] = {0, 0, 0.7 * a};
    check({2, 1, 2, 1}, r);
}

// the function adds to its output
BOOST_AUTO_TEST_CASE(eri_hessian_accumulates)
{
    const Quartet l = {1, 0, 1, 1};
    std::vector<double> h = hessian(l, centers);
    const std::vector<double> once = h;
    std::array<gto_d2::Shell, 4> s;
    for (unsigned a = 0; a < 4; ++a)
        s[a] = {l[a], centers[a].data(), no_primitives, exps[a], coeffs[a]};
    gto_d2::eri_hessian(s[0], s[1], s[2], s[3], h.data());
    for (std::size_t i = 0; i < h.size(); ++i)
        BOOST_CHECK_SMALL(h[i] - 2 * once[i], 1e-12);
}

BOOST_AUTO_TEST_SUITE_END()
