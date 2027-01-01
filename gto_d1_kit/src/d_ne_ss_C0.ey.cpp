/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_00_3(double ae,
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
    const double c3 =
        Pi * std::exp(-((std::pow(xA - xB, 2) + std::pow(yA - yB, 2) +
                         std::pow(zA - zB, 2)) *
                        ae * be) /
                      c2);
    const double gx000000 = c1 * 4. * c3 * ((ae * xA + be * xB) / c2 - xC);
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx000000;
    const double gy000000 = c1 * 4. * c3 * ((ae * yA + be * yB) / c2 - yC);
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy000000;
    const double gz000000 = c1 * 4. * c3 * ((ae * zA + be * zB) / c2 - zC);
    gz[(Ai + 0) * matrix_size + Bi + 0] += gz000000;
}
