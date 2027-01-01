/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_00_1(double ae,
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
    const double c3 = ae * be;
    const double c4 = ae + be;
    const double c5 = bs[1];
    const double c6 = yA - yB;
    const double c7 = zA - zB;
    const double c8 =
        std::exp(-((std::pow(c2, 2) + std::pow(c6, 2) + std::pow(c7, 2)) * c3) /
                 c4) *
        4. * Pi;
    const double gx000000 =
        -(((c1 * c2 * c3) / c4 + c5 * ae * ((ae * xA + be * xB) / c4 - xC)) *
          c8) /
        c4;
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx000000;
    const double gy000000 =
        -(((c1 * c6 * c3) / c4 + c5 * ae * ((ae * yA + be * yB) / c4 - yC)) *
          c8) /
        c4;
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy000000;
    const double gz000000 =
        -(((c1 * c7 * c3) / c4 + c5 * ae * ((ae * zA + be * zB) / c4 - zC)) *
          c8) /
        c4;
    gz[(Ai + 0) * matrix_size + Bi + 0] += gz000000;
}
