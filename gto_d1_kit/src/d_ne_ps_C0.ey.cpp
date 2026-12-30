/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_10_3(double ae,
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
    const double c2 = (ae * xA + be * xB) / c1;
    const double c3 = c2 - xB;
    const double c4 = bs[1];
    const double c5 = xA - xB;
    const double c6 = yA - yB;
    const double c7 = zA - zB;
    const double c8 = std::exp(
        -((std::pow(c5, 2) + std::pow(c6, 2) + std::pow(c7, 2)) * ae * be) /
        c1);
    const double c9 = Pi * c8;
    const double c10 = c2 - xC;
    const double c11 = 4. * c9 * c10;
    const double c12 = c4 * c11;
    const double c13 = (c4 * c8 * 2. * Pi) / c1;
    const double c14 = bs[2];
    const double c15 = c14 * c11;
    const double c16 = (ae * yA + be * yB) / c1;
    const double c17 = c16 - yB;
    const double c18 = c16 - yC;
    const double c19 = (ae * zA + be * zB) / c1;
    const double c20 = c19 - zB;
    const double c21 = c19 - zC;
    const double gx100000 = c3 * c12 + c13 - c10 * c15 - c5 * c12;
    const double gx010000 = c17 * c12 - c18 * c15 - c6 * c12;
    const double gx001000 = c20 * c12 - c21 * c15 - c7 * c12;
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx100000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += gx010000;
    gx[(Ai + 2) * matrix_size + Bi + 0] += gx001000;
    const double c22 = 4. * c9 * c18;
    const double c23 = c4 * c22;
    const double c24 = c14 * c22;
    const double gy100000 = c3 * c23 - c10 * c24 - c5 * c23;
    const double gy010000 = c17 * c23 + c13 - c18 * c24 - c6 * c23;
    const double gy001000 = c20 * c23 - c21 * c24 - c7 * c23;
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy100000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += gy010000;
    gy[(Ai + 2) * matrix_size + Bi + 0] += gy001000;
    const double c25 = 4. * c9 * c21;
    const double c26 = c4 * c25;
    const double c27 = c14 * c25;
    const double gz100000 = c3 * c26 - c10 * c27 - c5 * c26;
    const double gz010000 = c17 * c26 - c18 * c27 - c6 * c26;
    const double gz001000 = c20 * c26 + c13 - c21 * c27 - c7 * c26;
    gz[(Ai + 0) * matrix_size + Bi + 0] += gz100000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += gz010000;
    gz[(Ai + 2) * matrix_size + Bi + 0] += gz001000;
}
