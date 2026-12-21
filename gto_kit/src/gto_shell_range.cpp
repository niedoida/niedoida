/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/gto_utils.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <exception>
#include <numbers>
#include <stdexcept>

namespace niedoida {
    namespace gto {
        double gto_shell_range(const core::Shell& s, double threshold)
        {
            assert(threshold > 0);

            //  for safety, one, most diffuse, primitive component is treated
            //  only
            threshold /= s.primitive_exps().size();

            const double min_alpha = *std::min_element(
                s.primitive_exps().begin(), s.primitive_exps().end());
            const unsigned max_l =
                *std::max_element(s.l().begin(), s.l().end());

            // |phi| <= C r^l e^(-alpha r^2) for the normalized Cartesian
            // Gaussians x^a y^b z^c e^(-alpha r^2), a + b + c = l, whose
            // normalization constants are at most
            // (2 alpha / pi)^(3/4) (4 alpha)^(l/2), the value for s and p
            // shells and for xy-type d; the normalized solid harmonics stay
            // below it too.  (The constant was 2 / sqrt(pi) too small for s
            // and 1.3 times for p shells.)
            const double max_C =
                std::pow(2 * min_alpha / std::numbers::pi, 0.75) *
                std::pow(4 * min_alpha, max_l / 2.0);

            // r^l <= e^(l r): the larger root of
            // l r - alpha r^2 + ln(C / t) = 0 bounds the range from above
            const double c = std::log(max_C / threshold);
            const double delta = max_l * max_l + 4 * min_alpha * c;

            // below the threshold everywhere
            if (delta < 0)
                return 0;

            double r = (max_l + std::sqrt(delta)) / (2 * min_alpha);

            if (max_l == 0)
                return r;

            // f(r) = l ln r - alpha r^2 + ln(C / t) is concave and, beyond
            // its maximum at r_max, decreasing: Newton steps from the bound
            // approach its larger root from above, so the range stays an
            // upper bound.  The bound overestimates it 1.3 to 2.8 times
            // for p to f shells at 1e-10.
            const double r_max = std::sqrt(max_l / (2 * min_alpha));
            const auto f = [&](double x) {
                return max_l * std::log(x) - min_alpha * x * x + c;
            };
            if (f(r_max) <= 0)
                return 0;

            for (int i = 0; i < 4; ++i) {
                const double df = max_l / r - 2 * min_alpha * r;
                r = std::max(r - f(r) / df, r_max);
            }

            return r;
        }
    }
}
