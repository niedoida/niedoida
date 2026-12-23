/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_FUNCTIONAL_TEST_UTILS_HPP
#define NIEDOIDA_XC_KIT_FUNCTIONAL_TEST_UTILS_HPP

#include "xc_kit/xc_functionals.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

// What the tests of all functionals of xc_functionals.def share.
namespace xc_test {
    using niedoida::xc::XCFunctional;
    using niedoida::xc::XCFunctionalData;
    using niedoida::xc::XCVariables;

    enum Variable { RHOA, RHOB, GAMMAAA, GAMMAAB, GAMMABB, TAUA, TAUB };

    struct VariableInfo {
        const char* name;
        double XCVariables::*member;
    };

    inline const std::array<VariableInfo, 7> variables = {{
        {"rhoa", &XCVariables::rhoa},
        {"rhob", &XCVariables::rhob},
        {"gammaaa", &XCVariables::gammaaa},
        {"gammaab", &XCVariables::gammaab},
        {"gammabb", &XCVariables::gammabb},
        {"taua", &XCVariables::taua},
        {"taub", &XCVariables::taub},
    }};

    struct Derivative {
        const char* name;
        std::vector<Variable> variables; // in increasing order
        double XCFunctionalData::*member;
    };

    // the derivatives of the order n; that of the order 0 is e
    inline const std::vector<Derivative>& derivatives(unsigned n)
    {
        static const std::array<std::vector<Derivative>, 4> d = {{
            {{"e", {}, &XCFunctionalData::e}},
            {
#define XC_DERIVATIVE_1(member, u) {#member, {u}, &XCFunctionalData::member},
#include "xc_kit/xc_derivatives.def"
            },
            {
#define XC_DERIVATIVE_2(member, u, v)                                          \
    {#member, {u, v}, &XCFunctionalData::member},
#include "xc_kit/xc_derivatives.def"
            },
            {
#define XC_DERIVATIVE_3(member, u, v, w)                                       \
    {#member, {u, v, w}, &XCFunctionalData::member},
#include "xc_kit/xc_derivatives.def"
            },
        }};
        return d[n];
    }

    inline bool depends_on(const XCFunctional& f, Variable v)
    {
        return v <= RHOB || (v <= GAMMABB ? f.needs_gradient() : f.needs_tau());
    }

    // whether the derivative is one with respect to variables of f
    inline bool applies_to(const Derivative& d, const XCFunctional& f)
    {
        return std::all_of(d.variables.begin(),
                           d.variables.end(),
                           [&](Variable v) { return depends_on(f, v); });
    }

    // The highest order of the derivatives of f that there are: libxc has no
    // third ones of omega-PBEh, and may have been built without them.
    inline unsigned highest_order(const XCFunctional& f)
    {
        for (unsigned n = f.max_order(); n > 0; --n)
            try {
                f({0.3, 0.3, 0.05, 0.03, 0.05, 1, 1}, n);
                return n;
            } catch (const std::runtime_error&) {
            }
        return 0;
    }

    // The tests are built with -ffast-math, under which the compiler may take
    // std::isfinite to be true: look at the exponent bits instead.
    inline bool is_finite(double x)
    {
        const std::uint64_t exponent = 0x7ff0000000000000;
        return (std::bit_cast<std::uint64_t>(x) & exponent) != exponent;
    }

    // the name of the first derivative up to the order n that is infinite or
    // not a number, "" if all are finite
    inline std::string not_finite(const XCFunctionalData& d, unsigned n)
    {
        for (unsigned i = 0; i <= n; ++i)
            for (const Derivative& x : derivatives(i))
                if (!is_finite(d.*(x.member)))
                    return x.name;
        return "";
    }

    // A point given by the densities, the gammas and, for the kinetic energy
    // densities, their excess over the least possible value gamma / (8 rho)
    // in units of rho^(5/3).  (That of the homogeneous electron gas is
    // 4.56 rho^(5/3) for the density of one spin.)
    inline XCVariables point(double rhoa,
                             double rhob,
                             double gammaaa,
                             double gammaab,
                             double gammabb,
                             double excess_a,
                             double excess_b)
    {
        const auto tau = [](double rho, double gamma, double excess) {
            return rho > 0 ? gamma / (8 * rho) +
                                 excess * std::pow(rho, 5. / 3)
                           : 0;
        };
        return {rhoa,
                rhob,
                gammaaa,
                gammaab,
                gammabb,
                tau(rhoa, gammaaa, excess_a),
                tau(rhob, gammabb, excess_b)};
    }
}

namespace niedoida::xc {
    inline std::ostream& operator<<(std::ostream& os, const XCVariables& x)
    {
        os.precision(17);
        for (const xc_test::VariableInfo& v : xc_test::variables)
            os << (&v == &xc_test::variables[0] ? "" : ", ") << v.name << " = "
               << x.*(v.member);
        return os;
    }
}

#endif
