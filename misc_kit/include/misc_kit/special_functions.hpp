/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_SPECIAL_FUNCTIONS_HPP
#define NIEDOIDA_MISC_KIT_SPECIAL_FUNCTIONS_HPP

#include <numbers>
#include <cassert>
#include <cmath>
#include <memory>

#include <boost/multi_array.hpp>

namespace niedoida {
    namespace misc {
        /**
         * @defgroup special_functions Special functions
         *
         * @brief Commonly used special functions.
         * 
         * @ingroup misc
         * @{
         */

        /**
         * @brief Boys function, reference implementation.
         * 
         */
        double boys(int n, double x);

        /**
         * @brief Boys function, optimized implementation
         *
         * For x up to the limit, F_n(x) comes from the Taylor series about
         * the nearest grid point z, F_n(x) = sum_k F_{n+k}(z) (z - x)^k / k!
         * with |z - x| <= step / 2, and lower orders from the downward
         * recursion; beyond the limit, from the asymptotic F_0 and the
         * upward recursion.  For n <= 20 the relative error stays below
         * 3e-15 (gto_kit_boys_test).
         */
        class FastBoys {
        public:
            FastBoys(unsigned maxn = 20, double step = 0.01, double limit = 50); //up to h quartets

            double operator ()(const unsigned n, const double x) const;
            void generalized_boys(const unsigned n, const double x, 
                                  const double prefactor, double* A) const; 

        private:
            // number of Taylor terms; with step 0.01 the truncation error
            // is (0.005)^6 / 6! = 2e-17 relative
            static constexpr unsigned _no_terms = 6;

            unsigned _maxn;
            double _step;
            double _limit;
            double _inverse_step;
            unsigned _stride;
            // F_n(z_j), n < maxn + _no_terms, at _f[j * _stride + n]
            std::unique_ptr<double[]> _f;
            // exp(-z_j)
            std::unique_ptr<double[]> _exp;
            // 1 / (2k + 1), k = 0, ..., maxn
            std::unique_ptr<double[]> _inverse_odd;

            // F_n(x) and exp(-x), x <= _limit
            double tabulated(unsigned n, double x, double& exp_x) const;
        };

        inline double FastBoys::tabulated(const unsigned n,
                                          const double x,
                                          double& exp_x) const
        {
            assert(n <= _maxn);
            assert(x <= _limit);
            const unsigned j = static_cast<unsigned>(x * _inverse_step + 0.5);
            const double dx = j * _step - x;
            const double* NIEDOIDA_RESTRICT f = _f.get() + j * _stride + n;
            // sum_k f[k] dx^k / k! and exp(dx), Horner style
            static_assert(_no_terms == 6);
            double fn = f[5];
            fn = f[4] + dx * (1.0 / 5) * fn;
            fn = f[3] + dx * (1.0 / 4) * fn;
            fn = f[2] + dx * (1.0 / 3) * fn;
            fn = f[1] + dx * (1.0 / 2) * fn;
            fn = f[0] + dx * fn;
            double e = 1 + dx * (1.0 / 6);
            e = 1 + dx * (1.0 / 5) * e;
            e = 1 + dx * (1.0 / 4) * e;
            e = 1 + dx * (1.0 / 3) * e;
            e = 1 + dx * (1.0 / 2) * e;
            e = 1 + dx * e;
            exp_x = _exp[j] * e;
            return fn;
        }

        inline
        double FastBoys::operator ()(const unsigned n, const double x) const
        {
            using std::numbers::pi;

            if (x <= _limit) {
                double exp_x;
                return tabulated(n, x, exp_x);
            }
            double f = 0.5 * std::sqrt(pi / x);
            const double one_over_two_x = 1 / (2 * x);
            const double exp_x = std::exp(-x);
            for (unsigned m = 0; m < n; ++m)
                f = ((2 * m + 1) * f - exp_x) * one_over_two_x;
            return f;
        }

        /* optimized implementation of generalized Boys function returning 
           prefactor * F_k(x), where k = 0,...,n using  memory pointed by A
        */
        inline
        void FastBoys::generalized_boys(const unsigned n, const double x, 
                                        const double prefactor, double* NIEDOIDA_RESTRICT A) const
        {
            using std::numbers::pi;

            if (x <= _limit) {
                double exp_x;
                A[n] = prefactor * tabulated(n, x, exp_x);
                const double prf_exp_x = prefactor * exp_x;
                const double two_x = x + x;
                for (unsigned k = n; k-- > 0;)
                    A[k] = (two_x * A[k + 1] + prf_exp_x) * _inverse_odd[k];
            } else {
                // upward recursion is stable for x > n; the exp(-x) terms
                // matter for n >~ 10 at x = 50
                A[0] = 0.5 * prefactor * std::sqrt(pi / x);
                const double prf_exp_x = prefactor * std::exp(-x);
                const double inv_2x = 1 / (2 * x);
                for (unsigned m = 0; m < n; ++m)
                    A[m + 1] = ((2 * m + 1) * A[m] - prf_exp_x) * inv_2x;
            }
        }

        extern FastBoys fast_boys;

        /**
         * @brief Lambert W function.
         *
         * Returns W(-1, x) for negative arguments, W(x) for positive ones.
         *
         * Implementation for positive arguments is sketchy, and works only
         * for certain ranges.
         *
         * @todo Find an approximation for x in (0.4; 3.0)
         * 
         * @test check_lambert_W()
         *
         */
        double lambert_W(double x);

        /**
         * @}
         */
    }
}

#endif
