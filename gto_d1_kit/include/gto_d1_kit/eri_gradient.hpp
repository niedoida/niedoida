/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef GTO_D1_KIT_ERI_GRADIENT_HPP
#define GTO_D1_KIT_ERI_GRADIENT_HPP

#include <cstddef>
#include <memory>
#include <vector>

namespace niedoida::gto_d1 {
    class GeneralEriGradient;

    // The first derivatives of the electron-repulsion integrals (ab|cd)
    // over a contracted quartet of shells of spherical Gaussians, with
    // respect to the coordinates of the four centres:
    //
    //   EriGradient eri;
    //   eri.start(la, lb, lc, ld, A, B, C, D);
    //   for each primitive quartet: eri.add(ae, be, ce, de, bs);
    //   eri.get(g);
    //
    // bs[m] = c F_m(T) for m = 0 to la + lb + lc + ld + 1, where c is the
    // product of the four contraction coefficients (including the
    // normalisation of the primitives) and F_m(T) the Boys function at
    // T = rho |PQ|^2; the factor 2 pi^(5/2) / (p q sqrt(p + q))
    // exp(-mu_AB |AB|^2 - mu_CD |CD|^2) is applied here.
    //
    // g[(centre * 3 + direction) * size() + index], where centre is 0 to 3
    // for A to D, direction 0 to 2 for x to z, and index = ((ma * nb + mb)
    // * nc + mc) * nd + md, with n = 2 l + 1 functions per shell, m = 0 to
    // 2 l for the functions -l to l, as in gto_kit.
    //
    // The derivatives with respect to the four centres add up to zero.  An
    // object holds the sums of the quartet it was started with; it may be
    // started again for another quartet.
    class EriGradient {
    public:
        // the highest angular momentum of the shells
        static constexpr unsigned max_l = 4;

        EriGradient();
        ~EriGradient();

        // A to D are read until get(); throws std::invalid_argument for
        // angular momenta above max_l
        void start(unsigned la, unsigned lb, unsigned lc, unsigned ld,
                   const double* A, const double* B, const double* C, const double* D);

        // adds a primitive quartet
        void add(double ae, double be, double ce, double de, const double* bs);

        // writes the derivatives into g (12 size() elements)
        void get(double* g);

        // the number of functions of the quartet, the product of the 2 l + 1
        std::size_t size() const { return m_n; }

    private:
        // the canonical class (see eri_gradient.cpp), or null for the shells
        // above d, which have no generated kernels: m_general does them
        const void* m_class;
        std::unique_ptr<GeneralEriGradient> m_general;
        unsigned m_perm[4];    // canonical centre k is centre m_perm[k]
        const double* m_r[4];  // the centres in the canonical order
        std::size_t m_n;
        std::vector<double> m_w[4], m_gc, m_a, m_b, m_gs;
    };
}

#endif
