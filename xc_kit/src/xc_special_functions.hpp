/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_XC_SPECIAL_FUNCTIONS_HPP
#define NIEDOIDA_XC_KIT_XC_SPECIAL_FUNCTIONS_HPP

// The functions of short-range exchange, which the formulas of
// functionals/short_range.ys leave to C++.  All arguments are nonnegative.

namespace niedoida {
    namespace xc {
        // The n-th derivative, n <= 3, of the factor by which the
        // attenuation of 1 / r to erfc(omega r) / r reduces the exchange
        // energy of the uniform electron gas, for a = omega / (2 k_F):
        //
        //   F(a) = 1 - 8/3 a (sqrt(pi) erf(1 / (2 a))
        //                     + (2 a - 4 a^3) exp(-1 / (4 a^2))
        //                     - 3 a + 4 a^3)
        double attenuation(unsigned n, double a);

        // exp(x^2) erfc(x)
        double erfcx(double x);

        // The integrals over y, from 0 to infinity, of
        //
        //   y^(i-1) (exp(-(D + a) y^2) - exp(-a y^2) / (1 + b y^2)),
        //
        // for D and b = 4 A / 9 of the omega-PBEh exchange hole.  The
        // derivative with respect to a is minus the integral for i + 2.
        double wpbeh_moment(unsigned i, double a);
    }
}

#endif
