/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The first, second and third derivatives of the built-in functionals
// against central differences of the energy density and of the first and
// second derivatives.  Besides ordinary densities, the points include the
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

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <string>
#include <vector>

#include "xc_kit/xc_functionals.hpp"

using namespace niedoida::xc;

namespace {
    // variables: 0 rhoa, 1 rhob, 2 gammaaa, 3 gammaab, 4 gammabb
    using Point = std::array<double, 5>;
    using Functional = std::function<XCFunctionalData(const Point&, unsigned)>;

    struct Derivative {
        std::vector<int> vars; // sorted
        double XCFunctionalData::*member;
    };

    const std::vector<Derivative> first = {
        {{0}, &XCFunctionalData::de_dra},
        {{1}, &XCFunctionalData::de_drb},
        {{2}, &XCFunctionalData::de_dgaa},
        {{3}, &XCFunctionalData::de_dgab},
        {{4}, &XCFunctionalData::de_dgbb},
    };

    const std::vector<Derivative> second = {
        {{0, 0}, &XCFunctionalData::d2e_drara},
        {{0, 1}, &XCFunctionalData::d2e_drarb},
        {{0, 2}, &XCFunctionalData::d2e_dragaa},
        {{0, 3}, &XCFunctionalData::d2e_dragab},
        {{0, 4}, &XCFunctionalData::d2e_dragbb},
        {{1, 1}, &XCFunctionalData::d2e_drbrb},
        {{1, 2}, &XCFunctionalData::d2e_drbgaa},
        {{1, 3}, &XCFunctionalData::d2e_drbgab},
        {{1, 4}, &XCFunctionalData::d2e_drbgbb},
        {{2, 2}, &XCFunctionalData::d2e_dgaagaa},
        {{2, 3}, &XCFunctionalData::d2e_dgaagab},
        {{2, 4}, &XCFunctionalData::d2e_dgaagbb},
        {{3, 3}, &XCFunctionalData::d2e_dgabgab},
        {{3, 4}, &XCFunctionalData::d2e_dgbbgab},
        {{4, 4}, &XCFunctionalData::d2e_dgbbgbb},
    };

    const std::vector<Derivative> third = {
        {{0, 0, 0}, &XCFunctionalData::d3e_drarara},
        {{0, 0, 1}, &XCFunctionalData::d3e_drararb},
        {{0, 0, 2}, &XCFunctionalData::d3e_draragaa},
        {{0, 0, 3}, &XCFunctionalData::d3e_draragab},
        {{0, 0, 4}, &XCFunctionalData::d3e_draragbb},
        {{0, 1, 1}, &XCFunctionalData::d3e_drarbrb},
        {{0, 1, 2}, &XCFunctionalData::d3e_drarbgaa},
        {{0, 1, 3}, &XCFunctionalData::d3e_drarbgab},
        {{0, 1, 4}, &XCFunctionalData::d3e_drarbgbb},
        {{0, 2, 2}, &XCFunctionalData::d3e_dragaagaa},
        {{0, 2, 3}, &XCFunctionalData::d3e_dragaagab},
        {{0, 2, 4}, &XCFunctionalData::d3e_dragaagbb},
        {{0, 3, 3}, &XCFunctionalData::d3e_dragabgab},
        {{0, 3, 4}, &XCFunctionalData::d3e_dragabgbb},
        {{0, 4, 4}, &XCFunctionalData::d3e_dragbbgbb},
        {{1, 1, 1}, &XCFunctionalData::d3e_drbrbrb},
        {{1, 1, 2}, &XCFunctionalData::d3e_drbrbgaa},
        {{1, 1, 3}, &XCFunctionalData::d3e_drbrbgab},
        {{1, 1, 4}, &XCFunctionalData::d3e_drbrbgbb},
        {{1, 2, 2}, &XCFunctionalData::d3e_drbgaagaa},
        {{1, 2, 3}, &XCFunctionalData::d3e_drbgaagab},
        {{1, 2, 4}, &XCFunctionalData::d3e_drbgaagbb},
        {{1, 3, 3}, &XCFunctionalData::d3e_drbgabgab},
        {{1, 3, 4}, &XCFunctionalData::d3e_drbgabgbb},
        {{1, 4, 4}, &XCFunctionalData::d3e_drbgbbgbb},
        {{2, 2, 2}, &XCFunctionalData::d3e_dgaagaagaa},
        {{2, 2, 3}, &XCFunctionalData::d3e_dgaagaagab},
        {{2, 2, 4}, &XCFunctionalData::d3e_dgaagaagbb},
        {{2, 3, 3}, &XCFunctionalData::d3e_dgaagabgab},
        {{2, 3, 4}, &XCFunctionalData::d3e_dgaagabgbb},
        {{2, 4, 4}, &XCFunctionalData::d3e_dgaagbbgbb},
        {{3, 3, 3}, &XCFunctionalData::d3e_dgabgabgab},
        {{3, 3, 4}, &XCFunctionalData::d3e_dgabgabgbb},
        {{3, 4, 4}, &XCFunctionalData::d3e_dgabgbbgbb},
        {{4, 4, 4}, &XCFunctionalData::d3e_dgbbgbbgbb},
    };

    struct NamedFunctional {
        std::string name;
        bool gga;
        Functional f;
    };

    NamedFunctional lda(std::string name, LocalXCFunctional f)
    {
        return {name, false, [f](const Point& x, unsigned n) {
                    return f(x[0], x[1], n);
                }};
    }

    NamedFunctional gga(std::string name, GGAXCFunctional f)
    {
        return {name, true, [f](const Point& x, unsigned n) {
                    return f(x[0], x[1], x[2], x[3], x[4], n);
                }};
    }

    const std::vector<NamedFunctional> functionals = {
        lda("slater_x", slater_x_functional),
        lda("vwn_c", vwn_c_functional),
        lda("vwn3_c", vwn3_c_functional),
        lda("vwn_rpa_c", vwn_rpa_c_functional),
        lda("pw92_c", pw92_c_functional),
        gga("becke88_x", becke88_x_functional),
        gga("pw91_x", pw91_x_functional),
        gga("mpw91_x", mpw91_x_functional),
        gga("pbe_x", pbe_x_functional),
        gga("revpbe_x", revpbe_x_functional),
        gga("lyp_c", lyp_c_functional),
        gga("pbe_c", pbe_c_functional),
        gga("pw91_c", pw91_c_functional),
    };

    // physical points, |gammaab| <= sqrt(gammaaa * gammabb); the fourth
    // has grad rho_a = -grad rho_b, so the total gamma is zero; the last
    // three are in the tail of a density, the first two of them with
    // gammaaa and gammabb below eps (the second one closed-shell).  Much
    // further out the energy densities of the correlation functionals are
    // sums of terms that nearly cancel, too inexact to be differentiated
    // numerically.
    const std::vector<Point> points = {
        {0.3, 0.18, 0.05, 0.01, 0.02},
        {0.05, 0.03, 1e-4, -2e-5, 5e-5},
        {2.0, 1.5, 3.0, 1.0, 2.0},
        {0.3, 0.18, 0.02, -0.02, 0.02},
        {2e-8, 1e-8, 4e-17, 1e-17, 1e-17},
        {5e-9, 5e-9, 3e-18, 3e-18, 3e-18},
        {3e-6, 1e-6, 2e-13, -1e-13, 1e-13},
    };

    // grad rho_a = -grad rho_b: gammaaa = gammabb = -gammaab and the total
    // gamma vanishes, at ordinary densities, with rhoa = rhob (where also
    // grad rho = 0) and in the tail; in the last one rounding has made the
    // total gamma slightly negative, -4e-17
    const std::vector<Point> cancelling = {
        {0.3, 0.18, 0.02, -0.02, 0.02},
        {0.05, 0.05, 1e-4, -1e-4, 1e-4},
        {2.0, 1.5, 1.0, -1.0, 1.0},
        {2e-8, 1e-8, 4e-17, -4e-17, 4e-17},
        {0.3, 0.18, 0.02, -0.02 * (1 + 1e-15), 0.02},
    };

    // xc_kit is built with -ffast-math, under which the compiler may take
    // std::isfinite to be true: look at the exponent bits instead
    bool is_finite(double x)
    {
        const std::uint64_t exponent = 0x7ff0000000000000;
        return (std::bit_cast<std::uint64_t>(x) & exponent) != exponent;
    }

    std::string variables(const std::vector<int>& vars)
    {
        static const char* const names[] = {"rhoa", "rhob", "gammaaa",
                                            "gammaab", "gammabb"};
        std::string s;
        for (const int v : vars)
            s += std::string(s.empty() ? "" : " ") + names[v];
        return s;
    }

    double value(const XCFunctionalData& d,
                 const std::vector<Derivative>& lower,
                 const std::vector<int>& vars)
    {
        if (vars.empty())
            return d.e;
        for (const Derivative& l : lower)
            if (l.vars == vars)
                return d.*(l.member);
        BOOST_FAIL("no such derivative");
        return 0;
    }

    void check_order(const NamedFunctional& f,
                     const std::vector<Derivative>& derivatives,
                     const std::vector<Derivative>& lower,
                     unsigned n)
    {
        const double eps = std::numeric_limits<double>::epsilon();

        for (const Point& x : points) {
            const XCFunctionalData d = f.f(x, n);
            for (const Derivative& der : derivatives) {
                const bool depends_on_gamma =
                    std::any_of(der.vars.begin(), der.vars.end(), [](int v) {
                        return v > 1;
                    });
                if (!f.gga && depends_on_gamma)
                    continue;

                // differentiate the lower-order derivative obtained by
                // dropping the last variable with respect to that variable
                const int v = der.vars.back();
                const std::vector<int> rest(der.vars.begin(),
                                            der.vars.end() - 1);

                const double h = 1e-3 * std::abs(x[v]);
                auto at = [&](double step) {
                    Point y = x;
                    y[v] += step;
                    return value(f.f(y, n - 1), lower, rest);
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
                BOOST_TEST_INFO(f.name
                                << ", derivative in " << variables(der.vars)
                                << " at rhoa = " << x[0] << ", rhob = "
                                << x[1] << ", gammaaa = " << x[2]
                                << ", gammaab = " << x[3]
                                << ", gammabb = " << x[4] << ": analytic "
                                << analytic << ", finite difference " << fd);
                BOOST_TEST((is_finite(analytic) && is_finite(fd) &&
                            std::abs(analytic - fd) <= tolerance));
            }
        }
    }
}

BOOST_AUTO_TEST_SUITE(derivatives)

BOOST_AUTO_TEST_CASE(agree_with_finite_differences)
{
    for (const NamedFunctional& f : functionals) {
        check_order(f, first, {}, 1);
        check_order(f, second, first, 2);
        check_order(f, third, second, 3);
    }
}

BOOST_AUTO_TEST_CASE(finite_where_spin_gradients_cancel)
{
    for (const NamedFunctional& f : functionals) {
        for (const Point& x : cancelling) {
            const XCFunctionalData d = f.f(x, 3);
            BOOST_TEST_INFO(f.name << ", energy at rhoa = " << x[0]
                                   << ", rhob = " << x[1]
                                   << ", gammaaa = " << x[2]);
            BOOST_TEST(is_finite(d.e));
            for (const auto* derivatives : {&first, &second, &third})
                for (const Derivative& der : *derivatives) {
                    BOOST_TEST_INFO(f.name << ", derivative in "
                                           << variables(der.vars)
                                           << " at rhoa = " << x[0]
                                           << ", rhob = " << x[1]
                                           << ", gammaaa = " << x[2] << ": "
                                           << d.*(der.member));
                    BOOST_TEST(is_finite(d.*(der.member)));
                }
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()
