/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_01_1(double ae,
                       double be,
                       double xA,
                       double yA,
                       double zA,
                       double xB,
                       double yB,
                       double zB,
                       double xC,
                       double yC,
                       double zC,
                       const double* bs,
                       double* const gx,
                       double* const gy,
                       double* const gz,
                       std::size_t matrix_size,
                       std::size_t Ai,
                       std::size_t Bi)
{
    const double c1 = bs[0];
    const double c2 = xA - xB;
    const double c3 = yA - yB;
    const double c4 = zA - zB;
    const double c5 = ae * be;
    const double c6 = ae + be;
    const double c7 = std::exp(
        -((std::pow(c2, 2) + std::pow(c3, 2) + std::pow(c4, 2)) * c5) / c6);
    const double c8 = c7 * 2. * Pi;
    const double c9 = ((c1 * c8) / c6 * ae) / c6;
    const double c10 = (ae * xA + be * xB) / c6;
    const double c11 = c10 - xB;
    const double c12 = c2 * c5;
    const double c13 = bs[1];
    const double c14 = c10 - xC;
    const double c15 = ae * c14;
    const double c16 = c7 * 4. * Pi;
    const double c17 = -(((c1 * c12) / c6 + c13 * c15) * c16) / c6;
    const double c18 = ((c13 * c8) / c6 * ae) / c6;
    const double c19 = bs[2];
    const double c20 = -(((c13 * c12) / c6 + c19 * c15) * c16) / c6;
    const double c21 = (ae * yA + be * yB) / c6;
    const double c22 = c21 - yB;
    const double c23 = c21 - yC;
    const double c24 = (ae * zA + be * zB) / c6;
    const double c25 = c24 - zB;
    const double c26 = c24 - zC;
    const double gx000100 = c9 + c11 * c17 - c18 - c14 * c20;
    const double gx000010 = c22 * c17 - c23 * c20;
    const double gx000001 = c25 * c17 - c26 * c20;
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx000100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += gx000010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += gx000001;
    const double c27 = c3 * c5;
    const double c28 = ae * c23;
    const double c29 = -(((c1 * c27) / c6 + c13 * c28) * c16) / c6;
    const double c30 = -(((c13 * c27) / c6 + c19 * c28) * c16) / c6;
    const double gy000100 = c11 * c29 - c14 * c30;
    const double gy000010 = c9 + c22 * c29 - c18 - c23 * c30;
    const double gy000001 = c25 * c29 - c26 * c30;
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy000100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += gy000010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += gy000001;
    const double c31 = c4 * c5;
    const double c32 = ae * c26;
    const double c33 = -(((c1 * c31) / c6 + c13 * c32) * c16) / c6;
    const double c34 = -(((c13 * c31) / c6 + c19 * c32) * c16) / c6;
    const double gz000100 = c11 * c33 - c14 * c34;
    const double gz000010 = c22 * c33 - c23 * c34;
    const double gz000001 = c9 + c25 * c33 - c18 - c26 * c34;
    gz[(Ai + 0) * matrix_size + Bi + 0] += gz000100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += gz000010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += gz000001;
}
