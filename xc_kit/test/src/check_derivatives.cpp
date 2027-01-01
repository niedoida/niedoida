/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The derivatives of the built-in functionals, up to the highest order each
// of them provides (the third, for meta-GGA the second), against central differences of the energy density and of the derivatives of the
// next lower order.  Besides ordinary densities, the points include the
// tail of a molecular density, where rho is about 1e-8 and gamma is below
// machine epsilon.  There the derivatives with respect to gamma are large
// (those of B88 grow like 1/|grad rho|), and the GGA functionals used to
// set them to zero wherever gamma < eps, which left the XC potential of
// B88 about 2e-7 relative short of the derivative of the XC energy.
//
// The GGA skeleton used to leave d3e_dragabgbb at zero, which made the
// third derivatives of PBE and PW91 correlation wrong everywhere, and
// these two returned NaN for the derivatives with respect to the spin
// gammas where grad rho_a = -grad rho_b, so that the total gamma is zero
// while the spin gammas are not.

#include <boost/test/unit_test.hpp>

#include "functional_test_utils.hpp"

#include <array>
#include <cmath>
#include <limits>
#include <vector>

using namespace niedoida::xc;
using namespace xc_test;

namespace {
    // physical points, |gammaab| <= sqrt(gammaaa * gammabb); the fourth
    // has grad rho_a = -grad rho_b, so the total gamma is zero; the last
    // three are in the tail of a density, the first two of them with
    // gammaaa and gammabb below eps (the second one closed-shell).  Much
    // further out the energy densities of the correlation functionals are
    // sums of terms that nearly cancel, too inexact to be differentiated
    // numerically.
    const std::vector<XCVariables> points = {
        point(0.3, 0.18, 0.05, 0.01, 0.02, 3.1, 6.2),
        point(0.05, 0.03, 1e-4, -2e-5, 5e-5, 0.9, 1.7),
        point(2.0, 1.5, 3.0, 1.0, 2.0, 7.0, 3.6),
        point(0.3, 0.18, 0.02, -0.02, 0.02, 5.2, 4.1),
        point(2e-8, 1e-8, 4e-17, 1e-17, 1e-17, 2.0, 9.0),
        point(5e-9, 5e-9, 3e-18, 3e-18, 3e-18, 1.0, 1.0),
        point(3e-6, 1e-6, 2e-13, -1e-13, 1e-13, 12.0, 6.5),
    };

    // grad rho_a = -grad rho_b: gammaaa = gammabb = -gammaab and the total
    // gamma vanishes, at ordinary densities, with rhoa = rhob (where also
    // grad rho = 0) and in the tail; in the last one rounding has made the
    // total gamma slightly negative, -4e-17
    const std::vector<XCVariables> cancelling = {
        point(0.3, 0.18, 0.02, -0.02, 0.02, 4.0, 4.0),
        point(0.05, 0.05, 1e-4, -1e-4, 1e-4, 2.0, 2.0),
        point(2.0, 1.5, 1.0, -1.0, 1.0, 5.0, 3.0),
        point(2e-8, 1e-8, 4e-17, -4e-17, 4e-17, 0.5, 0.5),
        point(0.3, 0.18, 0.02, -0.02 * (1 + 1e-15), 0.02, 4.0, 4.0),
    };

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
        const double eps = std::numeric_limits<double>::epsilon();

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

                const double h = 1e-3 * std::abs(x.*v);
                auto at = [&](double step) {
                    XCVariables y = x;
                    y.*v += step;
                    return value(f.functional(y, n - 1), n - 1, rest);
                };
                const std::array<double, 6> g = {at(h),      at(-h),
                                                 at(2 * h),  at(-2 * h),
                                                 at(4 * h),  at(-4 * h)};
                const double fd =
                    (8 * (g[0] - g[1]) - (g[2] - g[3])) / (12 * h);
                const double fd_2h =
                    (8 * (g[2] - g[3]) - (g[4] - g[5])) / (24 * h);

                // relative, plus the error of the finite difference itself,
                // estimated from that with twice the step, plus its rounding
                // error, which stays above derivatives too small to change
                // the differentiated quantity at all (as the gamma
                // derivatives of LYP far from the nuclei, where it decays as
                // exp(-c rho^(-1/3)))
                double size = 0;
                for (const double gk : g)
                    size = std::max(size, std::abs(gk));
                const double analytic = d.*(der.member);
                const double tolerance =
                    1e-8 * std::max(std::abs(fd), std::abs(analytic)) +
                    10 * std::abs(fd - fd_2h) + 100 * eps * size / h;
                BOOST_TEST_INFO(f.name << ", " << der.name << " at " << x
                                       << ": analytic " << analytic
                                       << ", finite difference " << fd
                                       << ", tolerance " << tolerance);
                BOOST_TEST((std::isfinite(analytic) && std::isfinite(fd) &&
                            std::abs(analytic - fd) <= tolerance));
            }
        }
    }
}

BOOST_AUTO_TEST_SUITE(derivatives_test_suite)

BOOST_AUTO_TEST_CASE(agree_with_finite_differences)
{
    for (const NamedXCFunctional& f : xc_functionals())
        for (unsigned n = 1; n <= f.functional.max_order(); ++n)
            check_order(f, n);
}

// In the tail tau / rho^(5/3) is large, about 5000 here, and the derivatives of
// w of the B97M functionals, taken by the quotient rule, were differences of
// terms that nearly cancel: d2e_dtatb had relative errors of 1e-10 and more,
// which the finite differences notice only when the rounding is unfavourable.
// The reference values were computed in quadruple precision.
BOOST_AUTO_TEST_CASE(tau_derivatives_of_b97m_in_the_tail)
{
    const double rho = 5e-9, gamma = 3e-18, tau = 7.5e-11;
    const double percent = 1e-10; // 1e-12 relative

    const XCFunctionalData b97m_v =
        b97m_v_xc_functional(rho, rho, gamma, gamma, gamma, tau, tau, 2);
    BOOST_CHECK_CLOSE(b97m_v.de_dta, 0.00074038722535634881400, percent);
    BOOST_CHECK_CLOSE(b97m_v.d2e_dtata, -19506817.601161558793, percent);
    BOOST_CHECK_CLOSE(b97m_v.d2e_dtatb, -42127.265301001587109, percent);

    const XCFunctionalData wb97m_v =
        wb97m_v_xc_functional(rho, rho, gamma, gamma, gamma, tau, tau, 2);
    BOOST_CHECK_CLOSE(wb97m_v.de_dta, -0.0033597970973291842070, percent);
    BOOST_CHECK_CLOSE(wb97m_v.d2e_dtata, 89285734.916861244269, percent);
    BOOST_CHECK_CLOSE(wb97m_v.d2e_dtatb, -193217.91868620354512, percent);
}

BOOST_AUTO_TEST_CASE(finite_where_spin_gradients_cancel)
{
    for (const NamedXCFunctional& f : xc_functionals())
        for (const XCVariables& x : cancelling) {
            const unsigned n = f.functional.max_order();
            BOOST_TEST_INFO(f.name << " at " << x);
            BOOST_TEST(not_finite(f.functional(x, n), n) == "");
        }
}

BOOST_AUTO_TEST_SUITE_END()
