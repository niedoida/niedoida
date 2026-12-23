/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "xc_special_functions.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <numbers>

namespace niedoida {
    namespace xc {
        namespace {
            const double sqrt_pi = 1 / std::numbers::inv_sqrtpi;

            // The attenuation and its derivatives in powers of
            // b = 1 / (4 a^2), for b <= 1.  The closed forms are sums of
            // terms that grow with a and cancel.
            double attenuation_series(unsigned n, double a)
            {
                const double b = 1 / (4 * a * a);

                double sum = 0;
                // (-1)^k b^(k-1) / ((k + 1) k!)
                double t = b / 6;
                for (unsigned k = 2; k < 22; ++k) {
                    const auto coefficient = [](unsigned n, double k) {
                        switch (n) {
                        case 0:
                            return 1 / (2 * k - 1);
                        case 1:
                            return (k - 1) / (2 * k - 1);
                        case 2:
                            return k - 1;
                        default:
                            return k * (k - 1);
                        }
                    };
                    sum += coefficient(n, k) * t;
                    t *= -b / (k + 2);
                }

                switch (n) {
                case 0:
                    return 2 * sum;
                case 1:
                    return -4 / a * sum;
                case 2:
                    return 4 / (a * a) * sum;
                default:
                    return -8 / (a * a * a) * sum;
                }
            }

            // exp(q) E1(q) + log(q), for q < 2
            double e1_scaled_plus_log(double q)
            {
                double ein = 0;
                double t = -1;
                for (unsigned k = 1; k < 30; ++k) {
                    t *= -q / k;
                    ein += t / k;
                }
                return std::exp(q) * (ein - std::numbers::egamma) -
                       std::expm1(q) * std::log(q);
            }

            // the number of the moments of the omega-PBEh exchange hole: up
            // to the 8-th in the energy, up to the 14-th in its third
            // derivatives
            const unsigned no_moments = 15;

            // The integrals S_i over u, from 0 to infinity, of
            // u^(i/2-1) exp(-q u) / (1 + u), that is
            // Gamma(i/2) exp(q) Gamma(1 - i/2, q), for 0 < i <= n.
            // They fulfil S_i + S_(i+2) = g_i, where g_i, which is returned
            // too, is Gamma(i/2) q^(-i/2).
            const unsigned n = no_moments + 1;
            void stieltjes(double q, double* s, double* g)
            {
                g[1] = sqrt_pi / std::sqrt(q);
                g[2] = 1 / q;
                for (unsigned i = 3; i <= n; ++i)
                    g[i] = g[i - 2] * (i / 2. - 1) / q;

                // Legendre's continued fraction
                const auto fraction = [q](unsigned i, double g) {
                    const double nu = i / 2.;
                    const unsigned depth = 10 + 80 / q;
                    double d = q + nu + 2 * depth;
                    for (unsigned k = depth; k > 0; --k)
                        d = q + nu + 2 * (k - 1) - k * (nu + k - 1) / d;
                    return g * q / d;
                };

                // The recursion is stable downwards where i < 2 q, and
                // upwards elsewhere.
                if (q >= 4) {
                    s[n] = fraction(n, g[n]);
                    s[n - 1] = fraction(n - 1, g[n - 1]);
                    for (unsigned i = n - 2; i > 0; --i)
                        s[i] = g[i] - s[i + 2];
                } else {
                    s[1] = std::numbers::pi * erfcx(std::sqrt(q));
                    s[2] = q < 2 ? e1_scaled_plus_log(q) - std::log(q)
                                 : fraction(2, g[2]);
                    for (unsigned i = 3; i <= n; ++i)
                        s[i] = g[i - 2] - s[i - 2];
                }
            }

            // the integrals of wpbeh_moment for a > 0
            void wpbeh_moments(double a, double* m)
            {
                const double D = 0.57786348;
                const double b = 4 * 1.0161144 / 9;

                const double q = a / b;
                double s[n + 1], g[n + 1];
                stieltjes(q, s, g);

                m[0] = a < D ? (e1_scaled_plus_log(q) + std::log(b / (D + a))) / 2
                             : (s[2] - std::log1p(D / a)) / 2;

                // The two integrals are b^(-i/2) g_i r^i / 2 and
                // b^(-i/2) S_i / 2.  Only what does not cancel in their
                // difference is formed: for a large both approach
                // b^(-i/2) g_i / 2.
                const double r = std::sqrt(a / (D + a));
                const double r_minus_1 = -D / (D + a) / (1 + r);
                const double b_1 = 1 / std::sqrt(b);
                double r_i = 1, r_i_minus_1 = 0, b_i = 0.5;
                for (unsigned i = 1; i < no_moments; ++i) {
                    r_i_minus_1 = r * r_i_minus_1 + r_minus_1;
                    r_i *= r;
                    b_i *= b_1;
                    m[i] = b_i * (a < D ? g[i] * r_i - s[i]
                                        : g[i] * r_i_minus_1 + s[i + 2]);
                }
            }
        }

        double attenuation(unsigned n, double a)
        {
            assert(n <= 3);

            if (a >= 0.5)
                return attenuation_series(n, a);

            const double a2 = a * a;
            const double e = a > 0 ? std::exp(-1 / (4 * a2)) : 0;
            const double f = a > 0 ? sqrt_pi * std::erf(1 / (2 * a)) : sqrt_pi;

            switch (n) {
            case 0:
                return 1 - 8. / 3 * a *
                               (f + 2 * a * (1 - 2 * a2) * e - 3 * a +
                                4 * a * a2);
            case 1:
                return -8. / 3 *
                       (f + 2 * a * (1 - 8 * a2) * e - 6 * a + 16 * a * a2);
            case 2:
                return 16 * ((1 + 8 * a2) * e + 1 - 8 * a2);
            default:
                // exp(-1 / (4 a^2)) / a^3 is 0 for a = 0
                return e > 0 ? 16 * ((16 * a + 4 / a + 1 / (2 * a * a2)) * e -
                                     16 * a)
                             : -256 * a;
            }
        }

        double erfcx(double x)
        {
            if (x < 8)
                return std::exp(x * x) * std::erfc(x);

            // the asymptotic series
            double sum = 1;
            double t = 1;
            for (unsigned k = 1; k < 20; ++k) {
                t *= -(2. * k - 1) / (2 * x * x);
                sum += t;
            }
            return sum / (sqrt_pi * x);
        }

        double wpbeh_moment(unsigned i, double a)
        {
            assert(i < no_moments);

            // Infinite, or not a number, where the density of the spin is 0.
            // The generated code does not use the result then.
            if (!(a < 1e100))
                return 0;

            // The integrals for i >= 2 are infinite for a = 0, where they
            // are multiplied by 0.  Only omega = 0 has such arguments, and
            // the moments up to the 6-th, which this keeps finite.
            a = std::max(a, 1e-100);

            // The generated code asks for the moments of the same argument
            // one by one, and all of them take little longer than one.
            static thread_local double last_a = -1;
            static thread_local double m[no_moments];
            if (a != last_a) {
                wpbeh_moments(a, m);
                last_a = a;
            }
            return m[i];
        }
    }
}
