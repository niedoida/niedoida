/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_00(double ae,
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
    const double c3 = std::pow(ae, 2);
    const double c4 = be * yAB;
    const double c5 = 1. / (2. * c1);
    const double c6 = ae - 2. * c3 * (std::pow(c4 / c1, 2) + c5);
    const double c7 = be * xAB;
    const double c8 = ae * c2 * c7;
    const double c9 = -2. * c8;
    const double c10 = 2. * c1;
    const double c11 = (-2. * be * c2) / c10;
    const double c12 = std::pow(c1, 2);
    const double c13 = be * zAB;
    const double c14 = (ae - 2. * c3 * (std::pow(c13 / c1, 2) + c5)) * c2;
    const double gx000000 =
        (c2 * c6 * c2 * c9) / c1 -
        (ae *
         ((-(4. * be * c9) / c1) / c10 -
          (2. * ae * (c11 - (-2. * c8 * c7) / c12) * c7) / c1) *
         Pi) /
            c1 +
        (c14 * c2 * c9) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * gx000000;
    const double c15 = ae - 2. * c3 * (std::pow(c7 / c1, 2) + c5);
    const double c16 = ae * c2 * c4;
    const double c17 = -2. * c16;
    const double gy000000 =
        (c2 * c15 * c2 * c17) / c1 -
        (ae *
         ((-(4. * be * c17) / c1) / c10 -
          (2. * ae * (c11 - (-2. * c16 * c4) / c12) * c4) / c1) *
         Pi) /
            c1 +
        (c14 * c2 * c17) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * gy000000;
    const double c18 = ae * c2 * c13;
    const double c19 = -2. * c18;
    const double gz000000 =
        (c15 * Pi * c19 + c6 * Pi * c19) / c12 -
        (ae *
         ((-(4. * be * c19) / c1) / c10 -
          (2. * ae * (c11 - (-2. * c18 * c13) / c12) * c13) / c1) *
         Pi) /
            c1;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * gz000000;
}
