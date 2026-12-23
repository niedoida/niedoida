/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_TWO_ELECTRON_OPERATOR_HPP
#define NIEDOIDA_CORE_KIT_TWO_ELECTRON_OPERATOR_HPP

#include <cassert>
#include <cmath>

#include "misc_kit/special_functions.hpp"

namespace niedoida {
    namespace core {
        /**
         * @brief The interaction (coulomb + erf erf(omega r)) / r of two
         * electrons.
         *
         * It is the electron repulsion 1 / r by default, and the operator
         * of the exact exchange of hybrid functionals: coulomb / r for
         * the global ones, coulomb being the fraction of the exact
         * exchange (a number converts to such an operator), and with
         * erf != 0 for the range-separated ones, whose fraction of the
         * exact exchange is coulomb at the short range and coulomb + erf
         * at the long one.
         *
         * The exact exchange built from the integrals of
         * integral_operator() has to be multiplied by factor().  The
         * integrals of a range-separated operator are computed with its
         * coefficients in them, so that one set of integrals does for the
         * short and the long range.
         *
         * For coulomb >= 0 and coulomb + erf >= 0 the operator is positive
         * definite and nowhere greater than max(coulomb, coulomb + erf) / r,
         * also in the momentum space, so that with these coefficients not
         * above 1, as in all functionals, the Schwarz estimates of the
         * electron repulsion integrals bound its integrals, too.
         */
        struct TwoElectronOperator {
            double coulomb = 1;
            double erf = 0;
            double omega = 0;

            constexpr TwoElectronOperator() = default;

            constexpr TwoElectronOperator(double coulomb) : coulomb(coulomb) {}

            constexpr TwoElectronOperator(double coulomb,
                                          double erf,
                                          double omega) :
                coulomb(coulomb),
                erf(erf),
                omega(omega)
            {
                assert(erf == 0 || omega > 0);
            }

            /// erf(omega r) / r
            static constexpr TwoElectronOperator long_range(double omega)
            {
                return {0, 1, omega};
            }

            /// erfc(omega r) / r
            static constexpr TwoElectronOperator short_range(double omega)
            {
                return {1, -1, omega};
            }

            constexpr bool range_separated() const { return erf != 0; }

            constexpr bool zero() const { return coulomb == 0 && erf == 0; }

            /// The operator whose integrals are computed: 1 / r unless the
            /// operator is range-separated.
            constexpr TwoElectronOperator integral_operator() const
            {
                return range_separated() ? *this : TwoElectronOperator();
            }

            /// The operator divided by integral_operator().
            constexpr double factor() const
            {
                return range_separated() ? 1 : coulomb;
            }

            /**
             * @brief The integrals (ss|ss)^(m), m = 0, ..., n, of the
             * operator from which the recursions start.
             *
             * For 1 / r these are prefactor F_m(x), x = rho |P - Q|^2, F_m
             * being the Boys function and rho = p q / (p + q).  For
             * erf(omega r) / r they are prefactor s^(m + 1/2) F_m(s x), s =
             * omega^2 / (omega^2 + rho).  The recursions, also those of the
             * derivatives, are linear in these integrals and do not depend
             * on the operator otherwise.
             */
            void boys(unsigned n,
                      double rho,
                      double x,
                      double prefactor,
                      double* A) const
            {
                if (!range_separated()) {
                    misc::fast_boys.generalized_boys(
                        n, x, coulomb * prefactor, A);
                    return;
                }

                constexpr unsigned max_n = 20; // as misc::fast_boys
                assert(n <= max_n);
                double B[max_n + 1];
                const double omega2 = omega * omega;
                const double s = omega2 / (omega2 + rho);
                misc::fast_boys.generalized_boys(
                    n, s * x, erf * std::sqrt(s) * prefactor, B);
                misc::fast_boys.generalized_boys(n, x, coulomb * prefactor, A);
                double s_m = 1;
                for (unsigned m = 0; m <= n; ++m) {
                    A[m] += s_m * B[m];
                    s_m *= s;
                }
            }

            friend constexpr bool operator==(const TwoElectronOperator&,
                                             const TwoElectronOperator&) =
                default;
        };
    }
}

#endif
