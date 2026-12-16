/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/special_functions.hpp"

#include <cmath>
#include <vector>

#include <boost/math/special_functions/gamma.hpp>

namespace niedoida {
    namespace misc {
        /* Boost-based reference Boys */
        double boys(int n, double x)
        {
            // FIXME:
            if (x < 1e-20)
                x = 1e-20;
            const double n5 = n + 0.5;

            return 0.5 * std::pow(x, -n5) * std::tgamma(n5) *
                   boost::math::gamma_p(n5, x);
        }

        FastBoys::FastBoys(unsigned maxn, double step, double limit) :
            _maxn(maxn),
            _step(step),
            _limit(limit),
            _inverse_step(1 / step),
            _stride(maxn + _no_terms)
        {
            // grid points z_j = j * step, j = 0, ..., nx; x <= limit rounds
            // to j <= limit / step + 1/2
            const unsigned nx = static_cast<unsigned>(limit / step + 0.5) + 1;
            _f.reset(new double[(nx + 1) * _stride]);
            _exp.reset(new double[nx + 1]);
            _inverse_odd.reset(new double[maxn + 1]);
            for (unsigned k = 0; k <= maxn; ++k)
                _inverse_odd[k] = 1.0 / (2 * k + 1);

            // F_N(z) = exp(-z) sum_i (2z)^i / ((2N + 1) (2N + 3) ... (2N + 2i +
            // 1)) for the highest order N, the rest by downward recursion; both
            // add only positive terms (in long double where it is wider)
            const unsigned top = _stride - 1;
            std::vector<long double> f(_stride);
            for (unsigned j = 0; j <= nx; ++j) {
                const long double z = j * step;
                const long double exp_z = std::exp(-z);
                long double term = 1.0L / (2 * top + 1);
                long double sum = term;
                for (unsigned i = 1; term > 1e-22L * sum; ++i) {
                    term *= 2 * z / (2 * top + 2 * i + 1);
                    sum += term;
                }
                f[top] = exp_z * sum;
                for (unsigned n = top; n-- > 0;)
                    f[n] = (2 * z * f[n + 1] + exp_z) / (2 * n + 1);
                for (unsigned n = 0; n <= top; ++n)
                    _f[j * _stride + n] = static_cast<double>(f[n]);
                _exp[j] = static_cast<double>(exp_z);
            }
        }

        FastBoys fast_boys;
    }
}
