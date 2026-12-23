/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// At full spin polarization (rho_b = 0 or rho_a = 0, e.g. in a hydrogen
// atom) every value and derivative must be finite, and the derivatives with
// respect to the occupied spin must be the limits of those at small
// polarization.  The spin interpolation keeps terms like (1 - zeta)^(-1/3)
// finite there only with IEEE arithmetic (xc_kit is built without
// -ffast-math), so these tests test that too; they are compiled with
// -ffast-math themselves, hence the bit-pattern test for NaN and Inf.

#include <boost/test/unit_test.hpp>

#include "functional_test_utils.hpp"

#include <cmath>
#include <random>

using namespace niedoida::xc;
using namespace xc_test;

namespace {
    // the point with all electrons of the spin alpha, or of the spin beta
    XCVariables polarized(bool alpha, double rho, double gamma, double excess)
    {
        return alpha ? point(rho, 0, gamma, 0, 0, excess, 0)
                     : point(0, rho, 0, 0, gamma, 0, excess);
    }

    // gamma from the reduced gradient of the spin density
    double gamma(double reduced_gradient, double rho)
    {
        return std::pow(reduced_gradient * std::pow(rho, 4. / 3.), 2);
    }
}

BOOST_AUTO_TEST_SUITE(full_polarization)

BOOST_AUTO_TEST_CASE(finite)
{
    for (const NamedXCFunctional& f : xc_functionals()) {
        const unsigned n = highest_order(f.functional);

        // whether an expression rounds badly at zeta = 1 depends on the exact
        // density (with -ffast-math about 5 % of densities gave NaN), so
        // sweep many of them
        std::mt19937 rng(11);
        std::uniform_real_distribution<double> log_rho(-8.0, 2.0),
            red_grad(0.0, 30.0), excess(0.0, 15.0);

        for (int i = 0; i < 500; ++i) {
            const double rho = std::pow(10.0, log_rho(rng));
            const double g = gamma(red_grad(rng), rho);
            // every tenth a single orbital, the least kinetic energy density
            const double t = i % 10 ? excess(rng) : 0;

            for (const bool alpha : {true, false}) {
                const XCVariables x = polarized(alpha, rho, g, t);
                BOOST_TEST_INFO(f.name << " at " << x);
                BOOST_TEST(not_finite(f.functional(x, n), n) == "");
            }
        }
    }
}

BOOST_AUTO_TEST_CASE(limit)
{
    for (const NamedXCFunctional& f : xc_functionals())
        for (const double rho : {1e-6, 1.55e-3, 0.1, 10.0})
            for (const double s : {0.0, 0.5, 3.0})
                for (const bool alpha : {true, false}) {
                    const XCVariables x =
                        polarized(alpha, rho, gamma(s, rho), 3.0);

                    // the spin interpolation approaches the limit like
                    // (rho_minor / rho)^(2/3)
                    XCVariables y = x;
                    (alpha ? y.rhob : y.rhoa) = 1e-14 * rho;

                    const XCFunctionalData a = f.functional(x, 1);
                    const XCFunctionalData b = f.functional(y, 1);

                    for (const auto [name, d] :
                         {std::pair("rho",
                                    alpha ? &XCFunctionalData::de_dra
                                          : &XCFunctionalData::de_drb),
                          std::pair("gamma",
                                    alpha ? &XCFunctionalData::de_dgaa
                                          : &XCFunctionalData::de_dgbb),
                          std::pair("tau",
                                    alpha ? &XCFunctionalData::de_dta
                                          : &XCFunctionalData::de_dtb)}) {
                        BOOST_TEST_INFO(f.name << ", derivative in " << name
                                               << " at " << x << ": " << a.*d
                                               << ", " << b.*d
                                               << " with a little of the "
                                                  "other spin");
                        BOOST_TEST(std::abs(a.*d - b.*d) <=
                                   1e-4 * (std::abs(b.*d) + 1e-5));
                    }
                }
}

BOOST_AUTO_TEST_SUITE_END()

// Everywhere else too, far beyond the densities, the gradients and the kinetic
// energy densities of molecules.
BOOST_AUTO_TEST_SUITE(any_polarization)

BOOST_AUTO_TEST_CASE(finite)
{
    for (const NamedXCFunctional& f : xc_functionals()) {
        const unsigned n = highest_order(f.functional);

        std::mt19937 rng(17);
        std::uniform_real_distribution<double> log_rho(-14.0, 4.0),
            log_ratio(-14.0, 0.0), log_red_grad(-6.0, 2.0), cosine(-1.0, 1.0),
            log_excess(-6.0, 3.0);

        for (int i = 0; i < 3000; ++i) {
            const double rho = std::pow(10.0, log_rho(rng));
            // every tenth a closed shell
            const double ratio = i % 10 ? std::pow(10.0, log_ratio(rng)) : 1;
            const double rhoa = i % 2 ? rho : ratio * rho;
            const double rhob = i % 2 ? ratio * rho : rho;
            const double gaa = gamma(std::pow(10.0, log_red_grad(rng)), rhoa);
            const double gbb =
                i % 10 ? gamma(std::pow(10.0, log_red_grad(rng)), rhob) : gaa;
            const double gab =
                std::sqrt(gaa * gbb) * (i % 10 ? cosine(rng) : 1);
            const double ta = std::pow(10.0, log_excess(rng));
            const double tb = i % 10 ? std::pow(10.0, log_excess(rng)) : ta;

            XCVariables x = point(rhoa, rhob, gaa, gab, gbb, ta, tb);

            // every seventh a little below the least kinetic energy density,
            // as rounding leaves it for one orbital
            if (i % 7 == 0) {
                x.taua = gaa / (8 * rhoa) * (1 - 1e-12);
                x.taub = gbb / (8 * rhob) * (1 - 1e-12);
            }

            BOOST_TEST_INFO(f.name << " at " << x);
            BOOST_TEST(not_finite(f.functional(x, n), n) == "");
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()
