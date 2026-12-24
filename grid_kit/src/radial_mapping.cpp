/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/radial_mapping.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <numbers>

namespace {
    // xi of TreutlerMapping by atomic number, from 1.  Those of H to Kr are
    // the optimized ones of the paper; the rest are not in it, and are those
    // of Psi4 and PySCF.
    constexpr double treutler_xi[] = {
        0.8, 0.9,                                              // H, He
        1.8, 1.4, 1.3, 1.1, 0.9, 0.9, 0.9, 0.9,                // Li-Ne
        1.4, 1.3, 1.3, 1.2, 1.1, 1.0, 1.0, 1.0,                // Na-Ar
        1.5, 1.4,                                              // K, Ca
        1.3, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.1, 1.1, 1.1,      // Sc-Zn
        1.1, 1.0, 0.9, 0.9, 0.9, 0.9,                          // Ga-Kr
        2.0, 1.7,                                              // Rb, Sr
        1.5, 1.5, 1.35, 1.35, 1.25, 1.2, 1.25, 1.3, 1.5, 1.5,  // Y-Cd
        1.3, 1.2, 1.2, 1.15, 1.15, 1.15,                       // In-Xe
        2.5, 2.2, 2.5};                                        // Cs-La
    constexpr double treutler_xi_heavy = 1.5; // the elements after La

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

        TreutlerMapping::TreutlerMapping(unsigned atomic_number)
        {
            const bool in_table =
                atomic_number >= 1 && atomic_number <= std::size(treutler_xi);
            const double xi =
                in_table ? treutler_xi[atomic_number - 1] : treutler_xi_heavy;
            _scale = xi / std::numbers::ln2;
        }

        double TreutlerMapping::radius(double x) const
        {
            // 1 + u = 2 x, and ln(2 / (1 - u)) = -ln(1 - x)
            return -_scale * std::pow(2 * x, 0.6) * std::log1p(-x);
        }

        double TreutlerMapping::derivative(double x) const
        {
            return _scale * std::pow(2 * x, 0.6) *
                   (1 / (1 - x) - 0.6 * std::log1p(-x) / x);
        }
    }
}
