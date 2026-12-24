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
                BOOST_CHECK(std::max(r0, r1) > 30);
            }
    }

    // full_rho0_adaptive takes the logm mapping from LogmMapping, the other
    // grids from logm_radial_grid, which drops the first of n + 1 points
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
    ts->add(BOOST_TEST_CASE(&test_radial_mapping_derivatives));
    ts->add(BOOST_TEST_CASE(&test_logm_mapping_is_that_of_the_radial_grid));

    return ts;
}
