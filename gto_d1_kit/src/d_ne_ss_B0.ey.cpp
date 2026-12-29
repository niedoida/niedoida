/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_00_2(double ae,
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
    const double c1 = bs[1];
    const double c2 = ae + be;
    const double c3 = bs[0];
    const double c4 = xA - xB;
    const double c5 = ae * be;
    const double c6 = yA - yB;
    const double c7 = zA - zB;
    const double c8 =
        std::exp(-((std::pow(c4, 2) + std::pow(c6, 2) + std::pow(c7, 2)) * c5) /
                 c2) *
        4. * Pi;
    const double gx000000 =
        -((c1 * be * ((ae * xA + be * xB) / c2 - xC) - (c3 * c4 * c5) / c2) *
          c8) /
        c2;
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx000000;
    const double gy000000 =
        -((c1 * be * ((ae * yA + be * yB) / c2 - yC) - (c3 * c6 * c5) / c2) *
          c8) /
        c2;
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy000000;
    const double gz000000 =
        -((c1 * be * ((ae * zA + be * zB) / c2 - zC) - (c3 * c7 * c5) / c2) *
          c8) /
        c2;
    gz[(Ai + 0) * matrix_size + Bi + 0] += gz000000;
}
