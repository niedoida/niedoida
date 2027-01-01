/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_10_2(double ae,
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
    const double c1 = ae + be;
    const double c2 = bs[0];
    const double c3 = xA - xB;
    const double c4 = yA - yB;
    const double c5 = zA - zB;
    const double c6 = ae * be;
    const double c7 = std::exp(
        -((std::pow(c3, 2) + std::pow(c4, 2) + std::pow(c5, 2)) * c6) / c1);
    const double c8 = c7 * 2. * Pi;
    const double c9 = (c2 * c8) / c1;
    const double c10 = (be / c1 - 1.) * c9;
    const double c11 = (ae * xA + be * xB) / c1;
    const double c12 = c11 - xB;
    const double c13 = bs[1];
    const double c14 = c11 - xC;
    const double c15 = be * c14;
    const double c16 = c3 * c6;
    const double c17 = c7 * 4. * Pi;
    const double c18 = -((c13 * c15 - (c2 * c16) / c1) * c17) / c1;
    const double c19 = ((c13 * c8) / c1 * be) / c1;
    const double c20 = bs[2];
    const double c21 = -((c20 * c15 - (c13 * c16) / c1) * c17) / c1;
    const double c22 = (ae * yA + be * yB) / c1;
    const double c23 = c22 - yB;
    const double c24 = c22 - yC;
    const double c25 = (ae * zA + be * zB) / c1;
    const double c26 = c25 - zB;
    const double c27 = c25 - zC;
    const double gx100000 = c10 + c12 * c18 - c19 - c14 * c21 + c9 - c3 * c18;
    const double gx010000 = c23 * c18 - c24 * c21 - c4 * c18;
    const double gx001000 = c26 * c18 - c27 * c21 - c5 * c18;
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx100000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += gx010000;
    gx[(Ai + 2) * matrix_size + Bi + 0] += gx001000;
    const double c28 = be * c24;
    const double c29 = c4 * c6;
    const double c30 = -((c13 * c28 - (c2 * c29) / c1) * c17) / c1;
    const double c31 = -((c20 * c28 - (c13 * c29) / c1) * c17) / c1;
    const double gy100000 = c12 * c30 - c14 * c31 - c3 * c30;
    const double gy010000 = c10 + c23 * c30 - c19 - c24 * c31 + c9 - c4 * c30;
    const double gy001000 = c26 * c30 - c27 * c31 - c5 * c30;
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy100000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += gy010000;
    gy[(Ai + 2) * matrix_size + Bi + 0] += gy001000;
    const double c32 = be * c27;
    const double c33 = c5 * c6;
    const double c34 = -((c13 * c32 - (c2 * c33) / c1) * c17) / c1;
    const double c35 = -((c20 * c32 - (c13 * c33) / c1) * c17) / c1;
    const double gz100000 = c12 * c34 - c14 * c35 - c3 * c34;
    const double gz010000 = c23 * c34 - c24 * c35 - c4 * c34;
    const double gz001000 = c10 + c26 * c34 - c19 - c27 * c35 + c9 - c5 * c34;
    gz[(Ai + 0) * matrix_size + Bi + 0] += gz100000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += gz010000;
    gz[(Ai + 2) * matrix_size + Bi + 0] += gz001000;
}
