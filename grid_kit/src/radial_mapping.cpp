/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/radial_mapping.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace {
    // the angle t of KoesterMapping
    double chebyshev_angle(double x)
    {
        return std::acos(std::clamp(2 * x - 1, -1.0, 1.0));
    }

    // 1 - u of KoesterMapping
    double one_minus_u(double t)
    {
        const double s = std::sin(t);
        return (t - s * std::cos(t) * (1 + 2.0 / 3.0 * s * s)) /
               std::numbers::pi;
    }
}

namespace niedoida {
    namespace grid {
        // alpha and m are those of logm_radial_grid
        LogmMapping::LogmMapping(unsigned atomic_number)
        {
            _hyperbolic = false;

            switch (atomic_number) {
            case 1: // H
                _alpha = 5.0;
                _m = 1.7;
                _hyperbolic = true;
                break;
            case 2: // He
                _alpha = 3.0;
                _m = 1.9;
                break;
            case 3: // Li
                _alpha = 3.1;
                _m = 2.0;
                break;
            case 4: // Be
                _alpha = 3.0;
                _m = 2.2;
                break;
            case 5: // B
                _alpha = 5.0;
                _m = 2.4;
                _hyperbolic = true;
                break;
            case 6: // C
                _alpha = 6.0;
                _m = 2.4;
                _hyperbolic = true;
                break;
            case 7: // N
                _alpha = 4.0;
                _m = 2.6;
                _hyperbolic = true;
                break;
            case 8: // O
                _alpha = 5.0;
                _m = 2.7;
                _hyperbolic = true;
                break;
            case 9: // F
                _alpha = 6.0;
                _m = 2.8;
                _hyperbolic = true;
                break;
            case 10: // Ne
                _alpha = 5.0;
                _m = 2.9;
                _hyperbolic = true;
                break;
            default: // others - unoptimized
                _alpha = 5.0;
                _m = 2.9;
                _hyperbolic = true;
            }
        }

        double LogmMapping::radius(double x) const
        {
            if (_hyperbolic)
                return _alpha * std::pow(std::atanh(x), _m);
            else
                return _alpha * std::pow((-std::log(x)), _m);
        }

        double LogmMapping::derivative(double x) const
        {
            if (_hyperbolic)
                return _alpha * _m * std::pow(std::atanh(x), _m - 1.0) /
                       (1 - x * x);
            else
                return _alpha * _m * std::pow((-std::log(x)), _m - 1.0) / x;
        }

        double KoesterMapping::radius(double x) const
        {
            // near the nucleus 1 - u goes to 1, and u(t) = 1 - u(pi - t)
            // keeps the digits of r
            const double t = chebyshev_angle(x);
            const double v = one_minus_u(t);
            const double ln_v =
                v < 0.5 ? std::log(v)
                        : std::log1p(-one_minus_u(std::numbers::pi - t));
            return -ln_v / std::numbers::ln2;
        }

        double KoesterMapping::derivative(double x) const
        {
            // -du/dt = 8 / (3 pi) sin^4 t and -dx/dt = sin t / 2
            const double t = chebyshev_angle(x);
            const double s = std::sin(t);
            return 16 / (3 * std::numbers::pi) * s * s * s /
                   (std::numbers::ln2 * one_minus_u(t));
        }
    }
}
