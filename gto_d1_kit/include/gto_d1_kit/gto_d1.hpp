/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef GTO_D1_HPP
#define GTO_D1_HPP

#include <cstdlib>

void vne_gradient_20_2(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_21_1(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_21_2(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_01_3(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_11_3(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_10_2(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_10_1(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_00(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_01(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_02(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_03(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_10(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_11(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_12(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_13(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_20(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_21(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_22(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_23(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_30(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_31(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_32(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void kinetic_gradient_33(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_00_1(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_22_2(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_22_1(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_11_1(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_10_3(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_20_3(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_02_3(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_22_3(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_00_2(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_12_2(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_00_3(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_12_3(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_01_1(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_02_2(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_21_3(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_01_2(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_11_2(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_12_1(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_20_1(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_00(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_01(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_02(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_03(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_10(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_11(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_12(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_13(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_20(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_21(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_22(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_23(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_30(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_31(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_32(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void overlap_gradient_33(
    double ae, double be, double cc,
    double xAB, double yAB, double zAB,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

void vne_gradient_02_1(
    double ae, double be,
    double xA, double yA, double zA,
    double xB, double yB, double zB,
    double xC, double yC, double zC,
    const double* bs,
    double* const gx,
    double* const gy,
    double* const gz,
    std::size_t matrix_size, 
    std::size_t Ai, std::size_t Bi);

#endif
