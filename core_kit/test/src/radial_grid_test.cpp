/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The radial quadratures of the atomic grids and the mappings of (0, 1) onto
// (0, inf) behind them, on functions with known radial integrals.

#include <boost/test/unit_test.hpp>

#include "grid_kit/radial_grids.hpp"
#include "grid_kit/radial_mapping.hpp"
#include "misc_kit/quadratures.hpp"

#include <cmath>
#include <memory>
#include <numbers>
#include <string>
#include <tuple>
#include <vector>

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    // relative error of int_0^inf r^2 exp(-a r^2) dr = sqrt(pi) / (4 a^3/2)
    double gaussian_error(const misc::Quadrature& q, double a)
    {
        double sum = 0;
        for (const auto& [r, w] : q)
            sum += w * r * r * std::exp(-a * r * r);
        const double exact =
            std::sqrt(std::numbers::pi) / (4 * a * std::sqrt(a));
        return std::abs(sum / exact - 1);
    }

    // relative error of int_0^inf r^2 exp(-z r) dr = 2 / z^3
    double slater_error(const misc::Quadrature& q, double z)
    {
        double sum = 0;
        for (const auto& [r, w] : q)
            sum += w * r * r * std::exp(-z * r);
        return std::abs(sum * z * z * z / 2 - 1);
    }

    // The largest relative errors allowed with max_no_radial_points of 75,
    // the default, and of 300.  The integrals of a density that decays as
    // slowly as exp(-0.3 r) are the hardest for the Koester mapping, and
    // those of the tightest Gaussians for the logm mapping of H.
    struct Case {
        double exponent;
        double tolerance_75;
        double tolerance_300;
    };

    void check_integrals(const std::string& name,
                         const misc::Quadrature& q75,
                         const misc::Quadrature& q300,
                         const std::vector<Case>& gaussians,
                         const std::vector<Case>& slaters)
    {
        BOOST_TEST_CONTEXT(name)
        {
            for (const Case& c : gaussians)
                BOOST_TEST_CONTEXT("exp(-" << c.exponent << " r^2)")
                {
                    BOOST_CHECK_SMALL(gaussian_error(q75, c.exponent),
                                      c.tolerance_75);
                    BOOST_CHECK_SMALL(gaussian_error(q300, c.exponent),
                                      c.tolerance_300);
                }
            for (const Case& c : slaters)
                BOOST_TEST_CONTEXT("exp(-" << c.exponent << " r)")
                {
                    BOOST_CHECK_SMALL(slater_error(q75, c.exponent),
                                      c.tolerance_75);
                    BOOST_CHECK_SMALL(slater_error(q300, c.exponent),
                                      c.tolerance_300);
                }
        }
    }

    void test_logm_radial_integrals()
    {
        // H: 0.8 of the points; He and Be: the logarithmic form of the
        // mapping; Ar: 1.1 of the points
        for (unsigned z : {1u, 2u, 4u, 6u, 8u, 18u})
            check_integrals("logm, Z = " + std::to_string(z),
                            grid::logm_radial_grid(
                                misc::gauss_chebyshev_0_quadrature, 75, z),
                            grid::logm_radial_grid(
                                misc::gauss_chebyshev_0_quadrature, 300, z),
                            {{0.01, 1e-6, 1e-12},
                             {0.1, 1e-12, 1e-12},
                             {1, 1e-12, 1e-12},
                             {1e2, 1e-9, 1e-12},
                             {1e4, 1e-3, 1e-12},
                             {1e6, 2e-1, 1e-9}},
                            {{0.3, 1e-3, 1e-7},
                             {0.6, 1e-9, 1e-12},
                             {2, 1e-12, 1e-12},
                             {20, 1e-11, 1e-12},
                             {80, 1e-9, 1e-12},
                             {200, 1e-8, 1e-12}});
    }

    void test_koester_radial_integrals()
    {
        check_integrals(
            "koester",
            grid::koester_radial_grid(misc::gauss_chebyshev_0_quadrature, 75),
            grid::koester_radial_grid(misc::gauss_chebyshev_0_quadrature, 300),
            {{0.01, 1e-3, 1e-6},
             {0.1, 1e-12, 1e-12},
             {1, 1e-12, 1e-12},
             {1e2, 1e-12, 1e-12},
             {1e4, 1e-5, 1e-12},
             {1e6, 1e-2, 1e-12}},
            {{0.3, 1e-2, 1e-3},
             {0.6, 1e-5, 1e-7},
             {2, 1e-12, 1e-12},
             {20, 1e-12, 1e-12},
             {80, 1e-12, 1e-12},
             {200, 1e-12, 1e-12}});
    }

    void test_treutler_radial_integrals()
    {
        // The last of 75 shells is at 14 bohr for H, 15 for O, 20 for Fe and
        // 31 for Li, which have the xi 0.8, 0.9, 1.2 and 1.8.  Functions
        // that reach further are integrated badly, as with the Koester
        // mapping: their tail beyond the last shell is missing, and it moves
        // out slowly as the number of shells grows.
        const std::vector<Case> gaussians{{0.1, 1e-7, 1e-12},
                                          {1, 1e-12, 1e-12},
                                          {1e2, 1e-12, 1e-12},
                                          {1e4, 1e-5, 1e-12},
                                          {1e6, 1e-1, 1e-11}};
        const std::vector<Case> slaters{{2, 1e-10, 1e-12},
                                        {20, 1e-11, 1e-12},
                                        {80, 1e-10, 1e-12},
                                        {200, 1e-8, 1e-12}};
        // the slowly decaying functions
        const std::vector<
            std::tuple<unsigned, std::vector<Case>, std::vector<Case>>>
            cases{{1, {{0.01, 0.2, 0.05}}, {{0.3, 0.2, 0.1}, {0.6, 5e-3, 5e-4}}},
                  {3, {{0.01, 5e-5, 5e-8}}, {{0.3, 5e-3, 1e-4}, {0.6, 1e-7, 5e-10}}},
                  {8, {{0.01, 0.1, 0.05}}, {{0.3, 0.2, 0.05}, {0.6, 5e-3, 1e-4}}},
                  {26, {{0.01, 0.01, 5e-5}}, {{0.3, 0.05, 0.01}, {0.6, 5e-5, 5e-7}}}};
        for (const auto& [z, diffuse_gaussians, diffuse_slaters] : cases) {
            const misc::Quadrature q75 = grid::treutler_radial_grid(
                misc::gauss_chebyshev_0_quadrature, 75, z);
            const misc::Quadrature q300 = grid::treutler_radial_grid(
                misc::gauss_chebyshev_0_quadrature, 300, z);
            const std::string name = "treutler, Z = " + std::to_string(z);
            check_integrals(name, q75, q300, gaussians, slaters);
            check_integrals(
                name, q75, q300, diffuse_gaussians, diffuse_slaters);
        }
    }

    // the radii and weights of treutler_ahlrichs() of PySCF (pyscf/dft/
    // radi.py, version 2.15), which takes xi from the same table
    void test_treutler_radial_grid_is_that_of_pyscf()
    {
        const std::vector<std::pair<unsigned, double>> xi{{1, 0.8},
                                                          {2, 0.9},
                                                          {3, 1.8},
                                                          {6, 1.1},
                                                          {8, 0.9},
                                                          {11, 1.4},
                                                          {14, 1.2},
                                                          {17, 1.0},
                                                          {19, 1.5},
                                                          {21, 1.3},
                                                          {26, 1.2},
                                                          {29, 1.1},
                                                          {32, 1.0},
                                                          {35, 0.9},
                                                          {37, 2.0},
                                                          {41, 1.35},
                                                          {47, 1.5},
                                                          {54, 1.15},
                                                          {55, 2.5},
                                                          {57, 2.5},
                                                          {58, 1.5},
                                                          {80, 1.5}};
        for (const std::size_t n : {20, 75, 300})
            for (const auto& [z, xi_z] : xi) {
                const misc::Quadrature g = grid::treutler_radial_grid(
                    misc::gauss_chebyshev_0_quadrature, n, z);
                BOOST_REQUIRE_EQUAL(g.size(), n);

                const double step = std::numbers::pi / (n + 1);
                const double ln2 = xi_z / std::log(2.0);
                BOOST_TEST_CONTEXT("Z = " << z << ", " << n << " shells")
                for (std::size_t i = 0; i < n; ++i) {
                    const double x = std::cos((i + 1) * step);
                    const double r =
                        -ln2 * std::pow(1 + x, 0.6) * std::log((1 - x) / 2);
                    const double dr =
                        step * std::sin((i + 1) * step) * ln2 *
                        std::pow(1 + x, 0.6) *
                        (-0.6 / (1 + x) * std::log((1 - x) / 2) + 1 / (1 - x));
                    BOOST_CHECK_CLOSE(g[i].first, r, 1e-7);
                    BOOST_CHECK_CLOSE(g[i].second, dr, 1e-7);
                }
            }
    }

    // derivative() is that of radius(), and radius() goes from the nucleus
    // to infinity
    void test_radial_mapping_derivatives()
    {
        std::vector<
            std::pair<std::string, std::shared_ptr<grid::RadialMapping>>>
            mappings{{"koester", std::make_shared<grid::KoesterMapping>()}};
        for (unsigned z = 1; z <= 18; ++z)
            mappings.emplace_back("logm, Z = " + std::to_string(z),
                                  std::make_shared<grid::LogmMapping>(z));
        for (unsigned z = 1; z <= 60; ++z)
            mappings.emplace_back("treutler, Z = " + std::to_string(z),
                                  std::make_shared<grid::TreutlerMapping>(z));

        for (const auto& [name, m] : mappings)
            BOOST_TEST_CONTEXT(name)
            {
                for (int i = 1; i < 50; ++i) {
                    const double x = i / 50.0;
                    const double h = 1e-4 * std::min(x, 1 - x);
                    const double d =
                        std::abs(m->radius(x + h) - m->radius(x - h)) / (2 * h);
                    BOOST_CHECK_CLOSE(m->derivative(x), d, 1e-4);
                }
                const double r0 = m->radius(1e-6);
                const double r1 = m->radius(1 - 1e-6);
                BOOST_CHECK(std::min(r0, r1) >= 0);
                BOOST_CHECK_SMALL(std::min(r0, r1), 1e-3);
                BOOST_CHECK(std::max(r0, r1) > 20);
            }
    }

    // The shells by the row of the periodic table
    void test_no_radial_shells()
    {
        const std::vector<std::vector<unsigned>> rows{{1, 2},
                                                      {3, 10},
                                                      {11, 18},
                                                      {19, 26, 36},
                                                      {37, 47, 54},
                                                      {55, 80, 118}};
        const std::vector<std::size_t> n{75, 75, 82, 93, 105, 112};
        for (std::size_t i = 0; i < rows.size(); ++i)
            for (const unsigned z : rows[i])
                BOOST_TEST_CONTEXT("Z = " << z)
                BOOST_CHECK_EQUAL(grid::no_radial_shells(z, 75), n[i]);
        BOOST_CHECK_EQUAL(grid::no_radial_shells(8, 1), 1u);
    }

    // full_rho0_adaptive takes the logm mapping from LogmMapping for the
    // numbers of shells it tries, and its largest radial grid, like the other
    // types of grid, from logm_radial_grid, which drops the first of n + 1
    // points
    void test_logm_mapping_is_that_of_the_radial_grid()
    {
        for (unsigned z = 1; z <= 20; ++z) {
            const misc::Quadrature g = grid::logm_radial_grid(
                misc::gauss_chebyshev_0_quadrature, 75, z);
            const misc::Quadrature q =
                misc::gauss_chebyshev_0_quadrature(0, 1, g.size() + 1);
            const grid::LogmMapping m(z);
            BOOST_TEST_CONTEXT("Z = " << z)
            for (std::size_t i = 0; i < g.size(); ++i) {
                const auto& [x, w] = q[i + 1];
                BOOST_CHECK_CLOSE(g[i].first, m.radius(x), 1e-10);
                BOOST_CHECK_CLOSE(g[i].second, w * m.derivative(x), 1e-10);
            }
        }
    }
}

test_suite* test_radial_grid_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("radial_grid");

    ts->add(BOOST_TEST_CASE(&test_logm_radial_integrals));
    ts->add(BOOST_TEST_CASE(&test_koester_radial_integrals));
    ts->add(BOOST_TEST_CASE(&test_treutler_radial_integrals));
    ts->add(BOOST_TEST_CASE(&test_treutler_radial_grid_is_that_of_pyscf));
    ts->add(BOOST_TEST_CASE(&test_radial_mapping_derivatives));
    ts->add(BOOST_TEST_CASE(&test_no_radial_shells));
    ts->add(BOOST_TEST_CASE(&test_logm_mapping_is_that_of_the_radial_grid));

    return ts;
}
