/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef GTO_D1_KIT_ERI_GRADIENT_KERNELS_HPP
#define GTO_D1_KIT_ERI_GRADIENT_KERNELS_HPP

// The generated kernels for the derivatives of the electron-repulsion
// integrals (src/eri_gradient, see generator/eri_gradient.ys), for
// eri_gradient.cpp.

#include <cstddef>

namespace niedoida::gto_d1::eri_gradient_kernels {
    // For a primitive quartet of exponents ae, be, ce, de on the centres
    // A, B, C, D: adds the integrals [e0|f0] to the sums w0 to w3.  bs[m]
    // = c F_m(T), m = 0 to la + lb + lc + ld + 1.
    using PrimFunction = void(double ae, const double* A, double be, const double* B,
                              double ce, const double* C, double de, const double* D,
                              const double* bs, double* w0, double* w1, double* w2, double* w3);

    // From the sums of a contracted quartet: the Cartesian derivatives with
    // respect to three of the centres, gc[(k * 3 + i) * n + index] for the
    // k-th of them (in the order A, B, C, D), direction i and the Cartesian
    // functions in the order of gto_kit (n of them, the last centre's
    // fastest).  Returns the centre (0 to 3) left out, whose derivatives
    // are minus the sum of the others.
    using ContFunction = unsigned(const double* A, const double* B, const double* C, const double* D,
                                  const double* w0, const double* w1, const double* w2, const double* w3,
                                  double* gc);

    // a canonical class: la >= lb, lc >= ld and (la, lb) not before
    // (lc, ld) in the order (0, 0), (1, 0), (1, 1), (2, 0), ...
    struct Class {
        unsigned l[4];
        PrimFunction* prim;
        ContFunction* cont;
        unsigned sizes[4]; // of the sums w0 to w3
    };

    extern const Class classes[];
    extern const std::size_t no_classes;

    // Whether to build [e0|f0] with the vertical recurrence on the ket
    // pair and the transfer to the bra (rather than the other way round),
    // for l_12 and l_34 units of angular momentum on the pairs.  The same
    // choice as gto_kit's OS1 engine makes (transfer_from_ket in
    // gto_kit/os1_integral_engine.hpp), which gto_d1_kit cannot use:
    // gto_kit depends on core_kit, which depends on gto_d1_kit.
    inline bool transfer_from_ket(const unsigned l_12, const unsigned l_34,
                                  const double bra_scale_2, const double ket_scale_2)
    {
        // 1e4^(1 / n), n <= 10 as l_12 + l_34 <= 20
        static constexpr double accepted[] = {
            0, 1e4, 1e2, 21.54, 10, 6.310, 4.642, 3.728, 3.162, 2.783, 2.512};
        if (l_34 == 0)
            return false;
        if (l_12 == 0)
            return true;
        if (l_12 > l_34)
            return bra_scale_2 > accepted[l_34] * ket_scale_2;
        if (l_12 < l_34)
            return !(ket_scale_2 > accepted[l_12] * bra_scale_2);
        return bra_scale_2 > ket_scale_2;
    }
}

#endif
