/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef GTO_D1_KIT_ERI_GRADIENT_GENERAL_HPP
#define GTO_D1_KIT_ERI_GRADIENT_GENERAL_HPP

#include <array>
#include <cstddef>
#include <vector>

#include "gto_d1_kit/hermite.hpp"
#include "shell_pair_expansion.hpp"

namespace niedoida::gto_d1 {
    // The derivatives that EriGradient gives, with the same functions, for
    // shells of any angular momentum up to general_max_l: loops over the
    // McMurchie-Davidson scheme instead of generated code.  EriGradient
    // uses it for the classes that have no generated kernels.
    //
    // The ket is transformed to spherical functions and summed over its
    // primitives first, so the bra is transformed once for each pair of its
    // primitives, as long as add() is called with the exponents of the ket
    // running faster.
    class GeneralEriGradient {
    public:
        void start(unsigned la, unsigned lb, unsigned lc, unsigned ld,
                   const double* A, const double* B, const double* C, const double* D);
        void add(double ae, double be, double ce, double de, const double* bs);
        void get(double* g);

    private:
        // The expansions of the pairs of primitives of two shells.  They are
        // kept for the next quartet, which often has one of the pairs.
        struct Pairs {
            unsigned l1 = 0, l2 = 0;
            std::array<double, 6> centres{};
            std::vector<PairExpansion> pairs;
            std::size_t no_pairs = 0;
            std::size_t next = 0;

            void start(unsigned l1, unsigned l2, const double* r1, const double* r2);
            std::size_t find(double e1, double e2, bool ket, PairExpander& expander);
        };

        // adds the sums over the primitives of the ket, with the current
        // pair of primitives of the bra, to the derivatives
        void finish_bra();

        PairExpander m_expander;
        Pairs m_bra, m_ket;
        std::size_t m_current; // the pair of primitives of the bra, or none
        HermiteIntegrals m_integrals;
        const PairPattern* m_bra_pattern;
        const PairPattern* m_ket_pattern;
        unsigned m_l_ab, m_l_cd;
        // the numbers of products of spherical functions, and of Hermite
        // Gaussians up to the orders l_ab, l_ab + 1 and l_cd
        std::size_t m_n_ab, m_n_cd, m_h_ab, m_h_ab1, m_h_cd;
        std::vector<std::size_t> m_offsets_ab, m_offsets_cd;
        std::vector<double> m_r, m_row, m_x, m_xc, m_y, m_z, m_xt, m_g;
    };
}

#endif
