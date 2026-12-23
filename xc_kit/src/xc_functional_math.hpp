/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_XC_FUNCTIONAL_MATH_HPP
#define NIEDOIDA_XC_KIT_XC_FUNCTIONAL_MATH_HPP

// What the generated code of the functionals uses.

#include "xc_kit/xc_functionals.hpp"
#include "xc_special_functions.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace niedoida {
    namespace xc {
        // c0 + x (c1 + x (c2 + ...))
        inline double horner(double, double c0)
        {
            return c0;
        }

        template <typename... C>
        inline double horner(double x, double c0, C... c)
        {
            return c0 + x * horner(x, c...);
        }
    }
}

#endif
