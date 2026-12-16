/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks misc::fast_boys, which the OS1 integral engines use, against
// the Boys function summed in long double.  The tabulated range used to
// be accurate only to 1e-13 (n = 0) .. 3e-12 (n = 10) relative, and
// beyond x = 50 the exp(-x) terms were dropped, which cost up to 1e-8
// relative for n = 16 (g functions) and 8e-7 for n = 20.

#define BOOST_TEST_MODULE boys
#include <boost/test/included/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <vector>

#include "misc_kit/special_functions.hpp"

namespace {
    namespace misc = niedoida::misc;

    // F_n(x) = exp(-x) sum_i (2x)^i / ((2n + 1) (2n + 3) ... (2n + 2i + 1)),
    // all terms positive
    long double reference_boys(unsigned n, long double x)
    {
        long double term = 1.0L / (2 * n + 1);
        long double sum = term;
        for (unsigned i = 1; term > 1e-22L * sum; ++i) {
            term *= 2 * x / (2 * n + 2 * i + 1);
            sum += term;
        }
        return std::exp(-x) * sum;
    }

    constexpr unsigned max_n = 20;
    constexpr double tolerance = 2e-14;
}

BOOST_AUTO_TEST_CASE(generalized_boys_relative_accuracy)
{
    const double prefactor = 0.75;
    std::vector<double> f(max_n + 1);
    for (unsigned n = 0; n <= max_n; ++n) {
        double worst = 0, worst_x = 0;
        unsigned worst_k = 0;
        // covers both sides of the switch to the asymptotic form at x = 50
        for (double x = 0; x < 120; x += 0.0137) {
            misc::fast_boys.generalized_boys(n, x, prefactor, f.data());
            for (unsigned k = 0; k <= n; ++k) {
                const long double ref = prefactor * reference_boys(k, x);
                const double d =
                    static_cast<double>(std::abs((f[k] - ref) / ref));
                if (d > worst) {
                    worst = d;
                    worst_x = x;
                    worst_k = k;
                }
            }
        }
        BOOST_TEST_MESSAGE("n = " << n << ": max relative error " << worst
                                  << " (F_" << worst_k << " at x = " << worst_x
                                  << ")");
        BOOST_CHECK_MESSAGE(worst < tolerance,
                            "n = " << n << ": relative error " << worst
                                   << " for F_" << worst_k
                                   << " at x = " << worst_x);
    }
}

BOOST_AUTO_TEST_CASE(single_order_relative_accuracy)
{
    double worst = 0;
    for (unsigned n = 0; n <= max_n; ++n)
        for (double x = 0; x < 120; x += 0.0291) {
            const long double ref = reference_boys(n, x);
            worst = std::max(worst,
                             static_cast<double>(std::abs(
                                 (misc::fast_boys(n, x) - ref) / ref)));
        }
    BOOST_TEST_MESSAGE("operator (): max relative error " << worst);
    BOOST_CHECK_MESSAGE(worst < tolerance,
                        "operator (): relative error " << worst);
}
