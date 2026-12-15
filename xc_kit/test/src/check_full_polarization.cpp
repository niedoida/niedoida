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

#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <random>
#include <string>

#include "xc_kit/xc_functionals.hpp"

using namespace niedoida::xc;

namespace {
    using Functional =
        std::function<XCFunctionalData(double, double, double, double, double, unsigned)>;

    bool is_finite(double x)
    {
        std::uint64_t u;
        std::memcpy(&u, &x, sizeof(u));
        return ((u >> 52) & 0x7ff) != 0x7ff;
    }

    // XCFunctionalData holds doubles only
    static_assert(sizeof(XCFunctionalData) % sizeof(double) == 0);

    bool all_finite(const XCFunctionalData& d)
    {
        const std::size_t n = sizeof(XCFunctionalData) / sizeof(double);
        double v[sizeof(XCFunctionalData) / sizeof(double)];
        std::memcpy(v, &d, sizeof(d));
        for (std::size_t i = 0; i < n; ++i)
            if (!is_finite(v[i]))
                return false;
        return true;
    }

    void check(const std::string& name, const Functional& f)
    {
        BOOST_TEST_CONTEXT(name)
        {
            // whether an expression rounds badly at zeta = 1 depends on
            // the exact density (with -ffast-math about 5 % of densities
            // gave NaN), so sweep many of them
            std::mt19937 rng(11);
            std::uniform_real_distribution<double> log_rho(-8.0, 2.0), red_grad(0.0, 30.0);
            int failures = 0;
            for (int i = 0; i < 500; ++i) {
                const double rho = std::pow(10.0, log_rho(rng));
                const double gamma = std::pow(red_grad(rng) * std::pow(rho, 4. / 3.), 2);
                if (!all_finite(f(rho, 0, gamma, 0, 0, 3)) || !all_finite(f(0, rho, 0, 0, gamma, 3)))
                    ++failures;
            }
            BOOST_CHECK_EQUAL(failures, 0);
        }

        BOOST_TEST_CONTEXT(name)
        for (double rho : {1e-6, 1.55e-3, 0.1, 10.0})
            for (double s : {0.0, 0.5, 3.0}) {
                // gamma from the reduced gradient of the occupied spin
                const double gamma = std::pow(s * std::pow(rho, 4. / 3.), 2);
                BOOST_TEST_CONTEXT("rho = " << rho << ", gamma = " << gamma)
                {
                    const XCFunctionalData a = f(rho, 0, gamma, 0, 0, 3);
                    const XCFunctionalData b = f(0, rho, 0, 0, gamma, 3);
                    BOOST_CHECK(all_finite(a));
                    BOOST_CHECK(all_finite(b));

                    // the spin interpolation approaches the limit like
                    // (rho_minor / rho)^(2/3)
                    const double delta = 1e-14 * rho;
                    const XCFunctionalData a1 = f(rho, delta, gamma, 0, 0, 1);
                    const XCFunctionalData b1 = f(delta, rho, 0, 0, gamma, 1);
                    const double scale = std::abs(a1.de_dra) + 1e-5;
                    BOOST_CHECK_SMALL(a.de_dra - a1.de_dra, 1e-4 * scale);
                    BOOST_CHECK_SMALL(b.de_drb - b1.de_drb, 1e-4 * scale);
                    BOOST_CHECK_SMALL(a.de_dgaa - a1.de_dgaa,
                                      1e-4 * (std::abs(a1.de_dgaa) + 1e-5));
                }
            }
    }

    Functional lda(XCFunctionalData (*f)(double, double, unsigned))
    {
        return [f](double ra, double rb, double, double, double, unsigned n) {
            return f(ra, rb, n);
        };
    }

    Functional gga(XCFunctionalData (*f)(double, double, double, double, double, unsigned))
    {
        return [f](double ra, double rb, double gaa, double gab, double gbb, unsigned n) {
            return f(ra, rb, gaa, gab, gbb, n);
        };
    }
}

BOOST_AUTO_TEST_SUITE(full_polarization)

BOOST_AUTO_TEST_CASE(lda_functionals)
{
    check("slater", lda(slater_x_functional));
    check("vwn", lda(vwn_c_functional));
    check("vwn_rpa", lda(vwn_rpa_c_functional));
    check("vwn3", lda(vwn3_c_functional));
    check("pw92", lda(pw92_c_functional));
    check("svwn", lda(svwn_xc_functional));
}

BOOST_AUTO_TEST_CASE(gga_functionals)
{
    check("becke88", gga(becke88_x_functional));
    check("becke3", gga(becke3_x_functional));
    check("pw91_x", gga(pw91_x_functional));
    check("mpw91_x", gga(mpw91_x_functional));
    check("pbe_x", gga(pbe_x_functional));
    check("revpbe_x", gga(revpbe_x_functional));
    check("lyp", gga(lyp_c_functional));
    check("pbe_c", gga(pbe_c_functional));
    check("pw91_c", gga(pw91_c_functional));
}

BOOST_AUTO_TEST_CASE(composite_functionals)
{
    check("blyp", gga(blyp_xc_functional));
    check("b3lyp", gga(b3lyp_xc_functional));
    check("pw91", gga(pw91_xc_functional));
    check("pbe", gga(pbe_xc_functional));
    check("pbe0", gga(pbe0_xc_functional));
    check("mpw91", gga(mpw91_xc_functional));
    check("b3pw91", gga(b3pw91_xc_functional));
}

BOOST_AUTO_TEST_SUITE_END()
