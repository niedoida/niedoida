/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_IS_FINITE_HPP
#define NIEDOIDA_MISC_KIT_IS_FINITE_HPP

namespace niedoida {
    namespace misc {
        /**
         * @brief Whether x is neither infinite nor not a number.
         *
         * For the code built with -ffast-math, where the compiler may take
         * std::isfinite and Eigen's allFinite to be true, and a comparison
         * with a number that is none, like nan < 1e-8, can be true as well.
         * Not inline: Clang also removes a test of the exponent's bits.
         */
        bool is_finite(double x);
    }
}

#endif
