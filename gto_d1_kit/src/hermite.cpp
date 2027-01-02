/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/hermite.hpp"

#include <cmath>
#include <cstdlib>

namespace niedoida::gto_d1 {
    namespace {
        // Helgaker, Jorgensen, Olsen, Molecular Electronic-Structure
        // Theory, eqs. 6.4.47-50
        Eigen::MatrixXd make_solid_harmonics(int l)
        {
            const auto factorial = [](int n) { return std::tgamma(n + 1.0); };
            const auto binomial = [&](int n, int k) {
                return factorial(n) / (factorial(k) * factorial(n - k));
            };

            const std::size_t first = no_triples(l) - no_cartesians(l);
            Eigen::MatrixXd c = Eigen::MatrixXd::Zero(2 * l + 1, no_cartesians(l));

            for (int m = -l; m <= l; ++m) {
                const int am = std::abs(m);
                const int odd = m < 0 ? 1 : 0;
                const double norm =
                    std::sqrt((m == 0 ? 1 : 2) * factorial(l + am) *
                              factorial(l - am)) /
                    (std::pow(2.0, am) * factorial(l));
                const int row = l != 1 ? m + l : (m == 1 ? 0 : (m == -1 ? 1 : 2));

                for (int t = 0; 2 * t <= l - am; ++t)
                    for (int u = 0; u <= t; ++u)
                        for (int w = odd; w <= am; w += 2) {
                            const double sign = (t + (w - odd) / 2) % 2 ? -1 : 1;
                            const std::size_t i =
                                triple_index(2 * t + am - 2 * u - w,
                                             2 * u + w,
                                             l - 2 * t - am);
                            c(row, i - first) += norm * sign * std::pow(0.25, t) *
                                                 binomial(l, t) *
                                                 binomial(l - t, am + t) *
                                                 binomial(t, u) * binomial(am, w);
                        }
            }
            return c;
        }
    }

    const std::vector<Triple>& triples()
    {
        static const std::vector<Triple> all = [] {
            std::vector<Triple> r;
            for (unsigned n = 0; n <= hermite_max_order; ++n)
                for (unsigned uv = 0; uv <= n; ++uv)
                    for (unsigned v = 0; v <= uv; ++v)
                        r.push_back({n - uv, uv - v, v});
            return r;
        }();
        return all;
    }

    const Eigen::MatrixXd& solid_harmonics(unsigned l)
    {
        static const std::vector<Eigen::MatrixXd> all = [] {
            std::vector<Eigen::MatrixXd> r;
            for (unsigned k = 0; k <= hermite_max_order / 2; ++k)
                r.push_back(make_solid_harmonics(k));
            return r;
        }();
        return all[l];
    }
}
