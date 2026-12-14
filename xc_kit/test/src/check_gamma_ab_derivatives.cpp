/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// gamma_ab = grad rho_a . grad rho_b is negative where the gradients of the
// spin densities point in opposite directions; the derivatives with respect
// to it must not vanish there.  Checked against central differences of the
// energy density for the correlation functionals depending on gamma_ab.

#include <boost/test/unit_test.hpp>

#include <functional>

#include "xc_kit/xc_functionals.hpp"

using namespace niedoida::xc;

namespace {
    using Functional = std::function<XCFunctionalData(double, double, double, double, double)>;

    void check_de_dgab(const Functional& f)
    {
        const double rhoa = 0.3, rhob = 2.0, gaa = 0.1, gbb = 3.0;
        const double h = 1e-6;
        for (double gab : {-0.5, -0.02, -1e-4, 1e-4, 0.02, 0.5}) {
            const double fd = (f(rhoa, rhob, gaa, gab + h, gbb).e -
                               f(rhoa, rhob, gaa, gab - h, gbb).e) /
                              (2 * h);
            BOOST_TEST_CONTEXT("gamma_ab = " << gab)
            BOOST_CHECK_CLOSE(f(rhoa, rhob, gaa, gab, gbb).de_dgab, fd, 1e-4);
        }
    }
}

BOOST_AUTO_TEST_SUITE(gamma_ab_derivatives)

BOOST_AUTO_TEST_CASE(lyp)
{
    check_de_dgab([](double ra, double rb, double gaa, double gab, double gbb) {
        return lyp_c_functional(ra, rb, gaa, gab, gbb, 1);
    });
}

BOOST_AUTO_TEST_CASE(pbe_c)
{
    check_de_dgab([](double ra, double rb, double gaa, double gab, double gbb) {
        return pbe_c_functional(ra, rb, gaa, gab, gbb, 1);
    });
}

BOOST_AUTO_TEST_CASE(pw91_c)
{
    check_de_dgab([](double ra, double rb, double gaa, double gab, double gbb) {
        return pw91_c_functional(ra, rb, gaa, gab, gbb, 1);
    });
}

BOOST_AUTO_TEST_SUITE_END()
