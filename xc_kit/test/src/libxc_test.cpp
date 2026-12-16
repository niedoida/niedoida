/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Built with NIEDOIDA_USE_LIBXC.  Checks the libxc-backed functionals of
// xc_functionals.hpp: every derivative of order k must agree with the
// central finite difference of the derivatives of order k - 1, which
// catches a derivative stored in the wrong XCFunctionalData member; known
// values of the functionals (from the built-in implementation and the
// literature reference data in this directory) catch a wrong functional;
// and derivatives with respect to a spin channel without density must be
// zero, as the built-in functionals have them.

#define BOOST_TEST_MODULE xc_kit_libxc_test
#include <boost/test/unit_test.hpp>

#include "xc_kit/xc_functionals.hpp"
#include "xc_kit/xc_library.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <string>
#include <tuple>
#include <vector>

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
        lda("svwn_xc", svwn_xc_functional),
        gga("becke88_x", becke88_x_functional),
        gga("pw91_x", pw91_x_functional),
        gga("mpw91_x", mpw91_x_functional),
        gga("pbe_x", pbe_x_functional),
        gga("revpbe_x", revpbe_x_functional),
        gga("lyp_c", lyp_c_functional),
        gga("pbe_c", pbe_c_functional),
        gga("pw91_c", pw91_c_functional),
        gga("b3lyp_xc", b3lyp_xc_functional),
    };

    // Physical points: |gammaab| <= sqrt(gammaaa * gammabb).
    const std::vector<Point> points = {
        {0.3, 0.3, 0.05, 0.03, 0.05},
        {0.3, 0.18, 0.05, 0.01, 0.02},
        {0.05, 0.03, 1e-4, -2e-5, 5e-5},
        {2.0, 1.5, 3.0, 1.0, 2.0},
        {20.0, 12.0, 40.0, 25.0, 30.0},
    };

    // Whether the order-n derivatives are available (libxc may have been
    // built without third derivatives).
    bool available(const NamedFunctional& f, unsigned n)
    {
        try {
            f.f(points[0], n);
            return true;
        } catch (const std::runtime_error&) {
            return false;
        }
    }

    double value(const XCFunctionalData& d,
                 const std::vector<Derivative>& lower,
                 std::vector<int> vars)
    {
        std::sort(vars.begin(), vars.end());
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
                std::vector<int> rest(der.vars.begin(), der.vars.end() - 1);

                const double h = 1e-4 * std::max(std::abs(x[v]), 1e-3);
                Point xp = x, xm = x, xp2 = x, xm2 = x;
                xp[v] += h;
                xm[v] -= h;
                xp2[v] += 2 * h;
                xm2[v] -= 2 * h;
                const double fd = (8 * (value(f.f(xp, n - 1), lower, rest) -
                                        value(f.f(xm, n - 1), lower, rest)) -
                                   (value(f.f(xp2, n - 1), lower, rest) -
                                    value(f.f(xm2, n - 1), lower, rest))) /
                                  (12 * h);

                const double analytic = d.*(der.member);
                // relative, with an absolute floor for derivatives that
                // vanish (e.g. exchange with respect to gammaab)
                const double tolerance =
                    1e-5 * std::max(std::abs(fd), std::abs(analytic)) + 1e-8;
                BOOST_TEST_INFO(f.name
                                << " order " << n << " vars " << der.vars.size()
                                << " at rhoa = " << x[0] << ", rhob = " << x[1]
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
    for (const NamedFunctional& f : functionals) {
        check_order(f, first, {}, 1);
        check_order(f, second, first, 2);
        if (available(f, 3))
            check_order(f, third, second, 3);
        else
            BOOST_TEST_MESSAGE(f.name << ": libxc has no third derivatives");
    }
}

// Energy densities of the built-in implementation, which these functionals
// reproduce to about 1e-15.  mpw91_x is checked separately, with a looser
// tolerance: libxc writes its exponential term as exp(-100 s^2), the
// built-in functional as Adamo and Barone's exp(-1.6455 x^2), which is
// exp(-99.997 s^2), so for reduced gradients s below about 0.4 the two
// differ by up to about 1.5e-8 (1.4e-8 at the point used here).
BOOST_AUTO_TEST_CASE(known_values)
{
    const std::vector<std::tuple<const char*, double, double>> cases = {
        {"slater_x_functional",
         slater_x_functional(0.3, 0.18, 0).e,
         -2.814484669636680e-01},
        {"vwn_c_functional",
         vwn_c_functional(0.3, 0.18, 0).e,
         -3.081956529676708e-02},
        {"vwn3_c_functional",
         vwn3_c_functional(0.3, 0.18, 0).e,
         -4.017618791826204e-02},
        {"pw92_c_functional",
         pw92_c_functional(0.3, 0.18, 0).e,
         -3.065844347461203e-02},
        {"becke88_x_functional",
         becke88_x_functional(0.3, 0.18, 0.05, 0.01, 0.02, 0).e,
         -2.832616485151529e-01},
        {"pw91_x_functional",
         pw91_x_functional(0.3, 0.18, 0.05, 0.01, 0.02, 0).e,
         -2.831701595574370e-01},
        {"pbe_x_functional",
         pbe_x_functional(0.3, 0.18, 0.05, 0.01, 0.02, 0).e,
         -2.829364153966307e-01},
        {"revpbe_x_functional",
         revpbe_x_functional(0.3, 0.18, 0.05, 0.01, 0.02, 0).e,
         -2.829400606868024e-01},
        {"lyp_c_functional",
         lyp_c_functional(0.3, 0.18, 0.05, 0.01, 0.02, 0).e,
         -1.999709528398266e-02},
        {"pbe_c_functional",
         pbe_c_functional(0.3, 0.18, 0.05, 0.01, 0.02, 0).e,
         -2.968464017438819e-02},
        {"pw91_c_functional",
         pw91_c_functional(0.3, 0.18, 0.05, 0.01, 0.02, 0).e,
         -2.966073919481377e-02},
        {"b3lyp_xc_functional",
         b3lyp_xc_functional(0.3, 0.18, 0.05, 0.01, 0.02, 0).e,
         -2.502953871724993e-01},
    };

    for (const auto& [name, computed, expected] : cases) {
        BOOST_TEST_INFO(name);
        BOOST_TEST(std::abs(computed - expected) <= 1e-12 * std::abs(expected));
    }

    const double mpw91_x =
        mpw91_x_functional(0.3, 0.18, 0.05, 0.01, 0.02, 0).e;
    const double mpw91_x_expected = -2.831928893524804e-01;
    BOOST_TEST_INFO("mpw91_x_functional");
    BOOST_TEST(std::abs(mpw91_x - mpw91_x_expected) <=
               1e-7 * std::abs(mpw91_x_expected));
}

// The built-in functionals treat a spin channel without density as absent.
BOOST_AUTO_TEST_CASE(empty_spin_channel)
{
    for (const NamedFunctional& f : functionals) {
        const XCFunctionalData d = f.f({0.3, 0, 0.05, 0, 0}, 2);
        BOOST_TEST_INFO(f.name);
        BOOST_TEST(d.e != 0);
        BOOST_TEST(d.de_dra != 0);
        BOOST_TEST(d.de_drb == 0);
        BOOST_TEST(d.de_dgab == 0);
        BOOST_TEST(d.de_dgbb == 0);
        BOOST_TEST(d.d2e_drarb == 0);
        BOOST_TEST(d.d2e_drbrb == 0);
        BOOST_TEST(d.d2e_dgbbgbb == 0);

        const XCFunctionalData z = f.f({0, 0, 0, 0, 0}, 2);
        BOOST_TEST(z.e == 0);
        BOOST_TEST(z.de_dra == 0);
        BOOST_TEST(z.d2e_drara == 0);
    }
}
