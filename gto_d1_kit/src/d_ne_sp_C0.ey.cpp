/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_01_3(double ae,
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
    const double c5 = std::exp(
        -((std::pow(xA - xB, 2) + std::pow(yA - yB, 2) + std::pow(zA - zB, 2)) *
          ae * be) /
        c1);
    const double c6 = Pi * c5;
    const double c7 = c2 - xC;
    const double c8 = 4. * c6 * c7;
    const double c9 = c4 * c8;
    const double c10 = (c4 * c5 * 2. * Pi) / c1;
    const double c11 = bs[2];
    const double c12 = c11 * c8;
    const double c13 = (ae * yA + be * yB) / c1;
    const double c14 = c13 - yB;
    const double c15 = c13 - yC;
    const double c16 = (ae * zA + be * zB) / c1;
    const double c17 = c16 - zB;
    const double c18 = c16 - zC;
    const double gx000100 = c3 * c9 + c10 - c7 * c12;
    const double gx000010 = c14 * c9 - c15 * c12;
    const double gx000001 = c17 * c9 - c18 * c12;
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx000100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += gx000010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += gx000001;
    const double c19 = 4. * c6 * c15;
    const double c20 = c4 * c19;
    const double c21 = c11 * c19;
    const double gy000100 = c3 * c20 - c7 * c21;
    const double gy000010 = c14 * c20 + c10 - c15 * c21;
    const double gy000001 = c17 * c20 - c18 * c21;
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy000100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += gy000010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += gy000001;
    const double c22 = 4. * c6 * c18;
    const double c23 = c4 * c22;
    const double c24 = c11 * c22;
    const double gz000100 = c3 * c23 - c7 * c24;
    const double gz000010 = c14 * c23 - c15 * c24;
    const double gz000001 = c17 * c23 + c10 - c18 * c24;
    gz[(Ai + 0) * matrix_size + Bi + 0] += gz000100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += gz000010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += gz000001;
}
