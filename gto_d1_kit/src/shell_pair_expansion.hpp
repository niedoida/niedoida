/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef GTO_D1_KIT_SHELL_PAIR_EXPANSION_HPP
#define GTO_D1_KIT_SHELL_PAIR_EXPANSION_HPP

#include <cstddef>
#include <vector>

#include "gto_d1_kit/hermite.hpp"

// The products of the functions of two shells in Hermite Gaussians, for the
// integrals with f and higher functions.  In the variables P = (a A + b B) /
// p, p = a + b, and R = A - B the derivatives are
//
//     d/dA = (a / p) d/dP + d/dR,    d/dB = (b / p) d/dP - d/dR,
//
// where d/dP raises the order of the Hermite Gaussians by one and d/dR acts
// only on the coefficients.
namespace niedoida::gto_d1 {
    // the highest angular momentum of the shells
    inline constexpr unsigned general_max_l = 4;

    // The Hermite Gaussians in the products of each spherical function of
    // shell a with each of shell b, in the order ma * (2 lb + 1) + mb: those
    // of product f are index[first[f]] to index[first[f + 1] - 1], numbered
    // as the triples.
    struct PairPattern {
        std::vector<unsigned> first;
        std::vector<unsigned> index;

        std::size_t size() const { return index.size(); }
    };

    const PairPattern& pair_pattern(unsigned la, unsigned lb);

    // the coefficients of a pair of primitives
    struct PairExpansion {
        double a, b;
        // the coefficients of the products, pattern.size() of them, and
        // their derivatives with respect to R_x, R_y and R_z, all with the
        // factor exp(-a b / p |AB|^2)
        std::vector<double> c;
    };

    class PairExpander {
    public:
        // ket: with the factor (-1)^(t + u + v), for the derivatives with
        // respect to the centre of the other pair
        void calc(unsigned la, unsigned lb, const double* A, const double* B,
                  double a, double b, bool ket, PairExpansion& out);

    private:
        HermiteExpansion m_e[3], m_d[3];
        std::vector<double> m_sum;
    };

    // out[j] += sum_i c[i] rows[index[i] * stride + j], i < m, j < n
    inline void add_combination(const double* c,
                                const unsigned* index,
                                std::size_t m,
                                const double* rows,
                                std::size_t stride,
                                std::size_t n,
                                double* __restrict out)
    {
        std::size_t i = 0;
        for (; i + 4 <= m; i += 4) {
            const double c0 = c[i], c1 = c[i + 1], c2 = c[i + 2], c3 = c[i + 3];
            const double* const r0 = rows + index[i] * stride;
            const double* const r1 = rows + index[i + 1] * stride;
            const double* const r2 = rows + index[i + 2] * stride;
            const double* const r3 = rows + index[i + 3] * stride;
            for (std::size_t j = 0; j < n; ++j)
                out[j] += c0 * r0[j] + c1 * r1[j] + c2 * r2[j] + c3 * r3[j];
        }
        for (; i < m; ++i) {
            const double c0 = c[i];
            const double* const r0 = rows + index[i] * stride;
            for (std::size_t j = 0; j < n; ++j)
                out[j] += c0 * r0[j];
        }
    }
}

#endif
