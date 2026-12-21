/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef GTO_D2_KIT_ERI_HESSIAN_HPP
#define GTO_D2_KIT_ERI_HESSIAN_HPP

#include <array>
#include <cstddef>
#include <vector>

namespace niedoida {
    namespace gto_d2 {

        /// The highest angular momentum eri_hessian supports.
        inline constexpr unsigned eri_hessian_max_l = 2;

        /// A contracted shell; the contraction coefficients multiply
        /// unnormalized primitives (they include the normalization).
        struct Shell {
            unsigned l;
            const double* center;
            std::size_t no_primitives;
            const double* exps;
            const double* coeffs;
        };

        /// Blocks of the Hessian: the pairs of centers a <= b.
        inline constexpr unsigned eri_hessian_no_blocks = 10;

        /// Index of the block of centers a <= b (A = 0, ..., D = 3) in the
        /// order AA, AB, AC, AD, BB, BC, BD, CC, CD, DD.
        constexpr unsigned eri_hessian_block(unsigned a, unsigned b)
        {
            return a * (7 - a) / 2 + b;
        }

        /// The products of the functions of two shells, expanded in Hermite
        /// Gaussians.  It is expensive to set up in comparison with the
        /// quartets of low angular momentum, so it pays off to keep a pair for
        /// all the quartets it occurs in.
        class ShellPair {
        public:
            /// Refers to nothing in a and b after the construction.
            ShellPair(const Shell& a, const Shell& b);

            struct Primitive {
                double p;     // the sum of the exponents
                double ratio; // the exponent of the first function / p
                std::array<double, 3> center;
            };

            unsigned l1() const { return _l1; }
            unsigned l2() const { return _l2; }
            std::size_t no_functions() const
            {
                return (2 * _l1 + 1) * (2 * _l2 + 1);
            }

            /// Without the pairs of primitives with no overlap.
            const std::vector<Primitive>& primitives() const
            {
                return _primitives;
            }
            /// Coefficients of the i-th pair of primitives, see eri_hessian.cpp.
            const double* coefficients(std::size_t i) const
            {
                return _coefficients.data() + i * _stride;
            }

        private:
            unsigned _l1;
            unsigned _l2;
            std::size_t _stride;
            std::vector<Primitive> _primitives;
            std::vector<double> _coefficients;
        };

        /**
         * @brief Second derivatives of the integrals (AB|CD) over a quartet of
         * contracted shells with respect to the positions of all the centers.
         *
         * Adds to h[(9 * block + 3 * k + l) * N + e] the derivative
         * d^2 / (dR_a,k dR_b,l) of the e-th integral, where block =
         * eri_hessian_block(a, b), k and l are 0, 1, 2 for x, y, z, N is the
         * number of integrals in the quartet and the integrals are in the
         * row-major order.  The remaining blocks are the transposes:
         * d^2 / (dR_b,l dR_a,k).
         *
         * The functions of a p shell are x, y, z, those of a d shell xy, yz,
         * z^2, xz, x^2 - y^2 (solid harmonics, m = -2, ..., 2).
         */
        void eri_hessian(const ShellPair& ab, const ShellPair& cd, double* h);

        inline void eri_hessian(const Shell& a,
                                const Shell& b,
                                const Shell& c,
                                const Shell& d,
                                double* h)
        {
            eri_hessian(ShellPair(a, b), ShellPair(c, d), h);
        }
    }
}

#endif
