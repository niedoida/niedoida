/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_00(double ae,
                         double be,
                         double cc,
                         double xAB,
                         double yAB,
                         double zAB,
                         double* const gx,
                         double* const gy,
                         double* const gz,
                         std::size_t matrix_size,
                         std::size_t Ai,
                         std::size_t Bi)
{
    const double c1 = ae + be;
    const double c2 = std::sqrt(Pi / c1);
    const double c3 = std::pow(c1, 2);
    const double gx000000 = (-2. * ae * c2 * be * xAB * Pi) / c3;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * gx000000;
    const double gy000000 = (-2. * ae * c2 * be * yAB * Pi) / c3;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * gy000000;
    const double gz000000 = (Pi * -2. * ae * c2 * be * zAB) / c3;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * gz000000;
}
