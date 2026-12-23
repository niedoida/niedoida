/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Built with NIEDOIDA_USE_LIBXC.  Checks the libxc-backed functionals of
// xc_functionals.hpp: every derivative of order k must agree with the
// central finite difference of the derivatives of order k - 1, which
// catches a derivative stored in the wrong XCFunctionalData member; and
// derivatives with respect to a spin channel without density must be zero,
// as the built-in functionals have them.  check_reference.cpp has the values.

#define BOOST_TEST_MODULE xc_kit_libxc_test
#include <boost/test/unit_test.hpp>

#include "functional_test_utils.hpp"
#include "xc_kit/xc_library.hpp"

#include <stdexcept>

using namespace niedoida::xc;
using namespace xc_test;

namespace {
    // Physical points: |gammaab| <= sqrt(gammaaa * gammabb).
    const std::vector<XCVariables> points = {
        point(0.3, 0.3, 0.05, 0.03, 0.05, 3.0, 3.0),
        point(0.3, 0.18, 0.05, 0.01, 0.02, 3.1, 6.2),
        point(0.05, 0.03, 1e-4, -2e-5, 5e-5, 0.9, 1.7),
        point(2.0, 1.5, 3.0, 1.0, 2.0, 7.0, 3.6),
        point(20.0, 12.0, 40.0, 25.0, 30.0, 4.0, 5.0),
    };

    // Whether the order-n derivatives are available (libxc may have been
    // built without third derivatives).
    bool available(const NamedXCFunctional& f, unsigned n)
    {
        try {
            f.functional(points[0], n);
            return true;
        } catch (const std::runtime_error&) {
            return false;
        }
    }

    double value(const XCFunctionalData& d,
                 unsigned order,
                 const std::vector<Variable>& vars)
    {
        for (const Derivative& l : derivatives(order))
            if (l.variables == vars)
                return d.*(l.member);
        BOOST_FAIL("no such derivative");
        return 0;
    }

    void check_order(const NamedXCFunctional& f, unsigned n)
    {
        for (const XCVariables& x : points) {
            const XCFunctionalData d = f.functional(x, n);
            for (const Derivative& der : derivatives(n)) {
                if (!applies_to(der, f.functional))
                    continue;

                // differentiate the lower-order derivative obtained by
                // dropping the last variable with respect to that variable
                const auto v = variables[der.variables.back()].member;
                const std::vector<Variable> rest(der.variables.begin(),
                                                 der.variables.end() - 1);

                const double h = 1e-4 * std::max(std::abs(x.*v), 1e-3);
                auto at = [&](double step) {
                    XCVariables y = x;
                    y.*v += step;
                    return value(f.functional(y, n - 1), n - 1, rest);
                };
                const double fd =
                    (8 * (at(h) - at(-h)) - (at(2 * h) - at(-2 * h))) /
                    (12 * h);

                const double analytic = d.*(der.member);
                // relative, with an absolute floor for derivatives that
                // vanish (e.g. exchange with respect to gammaab)
                const double tolerance =
                    1e-5 * std::max(std::abs(fd), std::abs(analytic)) + 1e-8;
                BOOST_TEST_INFO(f.name << ", " << der.name << " at " << x
                                       << ": analytic " << analytic
                                       << ", finite difference " << fd);
                BOOST_TEST(std::abs(analytic - fd) <= tolerance);
            }
        }
    }
}

BOOST_AUTO_TEST_CASE(library_name)
{
    BOOST_TEST_MESSAGE("xc functionals: " << xc_library_name());
    BOOST_TEST(std::string(xc_library_name()).starts_with("libxc "));
}

BOOST_AUTO_TEST_CASE(derivatives_agree_with_finite_differences)
{
    for (const NamedXCFunctional& f : xc_functionals())
        for (unsigned n = 1; n <= f.functional.max_order(); ++n)
            if (available(f, n))
                check_order(f, n);
            else
                BOOST_TEST_MESSAGE(f.name << ": libxc has no derivatives of the"
                                          << " order " << n);
}

// The built-in functionals treat a spin channel without density as absent.
BOOST_AUTO_TEST_CASE(empty_spin_channel)
{
    for (const NamedXCFunctional& f : xc_functionals()) {
        const XCFunctionalData d =
            f.functional(point(0.3, 0, 0.05, 0, 0, 3, 0), 2);
        BOOST_TEST_INFO(f.name);
        BOOST_TEST(d.e != 0);
        BOOST_TEST(d.de_dra != 0);
        BOOST_TEST(d.de_drb == 0);
        BOOST_TEST(d.de_dgab == 0);
        BOOST_TEST(d.de_dgbb == 0);
        BOOST_TEST(d.d2e_drarb == 0);
        BOOST_TEST(d.d2e_drbrb == 0);
        BOOST_TEST(d.d2e_dgbbgbb == 0);

        const XCFunctionalData z = f.functional({}, 2);
        BOOST_TEST(z.e == 0);
        BOOST_TEST(z.de_dra == 0);
        BOOST_TEST(z.d2e_drara == 0);
    }
}
