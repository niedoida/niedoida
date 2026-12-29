/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_10(double ae,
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
    const double c3 = 2. * c1;
    const double c4 = (-2. * be * c2) / c3;
    const double c5 = be * xAB;
    const double c6 = c2 * c5;
    const double c7 = ae * c6;
    const double c8 = std::pow(c1, 2);
    const double c9 = c4 - (-2. * c7 * c5) / c8;
    const double c10 = ae * c9;
    const double c11 = -2. * c7;
    const double c12 = be * c11;
    const double c13 = ae * ((-(4. * c12) / c1) / c3 - (2. * c10 * c5) / c1);
    const double c14 = std::pow(ae, 2);
    const double c15 = be * yAB;
    const double c16 = 1. / (2. * c1);
    const double c17 = ae - 2. * c14 * (std::pow(c15 / c1, 2) + c16);
    const double c18 = c17 * c2;
    const double c19 = be * zAB;
    const double c20 = (ae - 2. * c14 * (std::pow(c19 / c1, 2) + c16)) * c2;
    const double c21 = c2 * c15;
    const double c22 = ae * c21;
    const double c23 = -2. * c22;
    const double c24 = be * c23;
    const double c25 = c24 / c8 - (c18 * c15) / c1;
    const double c26 = c2 * c19;
    const double c27 = ae * c26;
    const double c28 = -2. * c27;
    const double c29 = be * c28;
    const double c30 = c29 / c8 - (c20 * c19) / c1;
    const double gx100000 =
        (-0.5 * ((-6. * be * 2. * c10) / c3 - (2. * c13 * c5) / c1) * Pi) / c1 +
        c9 * c18 * c2 + c9 * c2 * c20;
    const double gx010000 =
        (c2 * c13 * c21 + c2 * c25 * c11) / c1 - (c20 * -2. * c7 * c21) / c8;
    const double gx001000 =
        (c13 * c2 * c26) / c1 - (c18 * c11 * c26) / c8 + (c30 * c2 * c11) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * gx100000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * gx010000;
    gx[(Ai + 2) * matrix_size + Bi + 0] += cc * gx001000;
    const double c31 = ae - 2. * c14 * (std::pow(c5 / c1, 2) + c16);
    const double c32 = c31 * c2;
    const double c33 = c12 / c8 - (c32 * c5) / c1;
    const double c34 = c4 - (-2. * c22 * c15) / c8;
    const double c35 = ae * c34;
    const double c36 = ae * ((-(4. * c24) / c1) / c3 - (2. * c35 * c15) / c1);
    const double gy100000 =
        (c2 * c33 * c23 + c2 * c36 * c6) / c1 - (c20 * -2. * c22 * c6) / c8;
    const double gy010000 =
        c32 * c34 * c2 +
        (-0.5 * ((-6. * be * 2. * c35) / c3 - (2. * c36 * c15) / c1) * Pi) /
            c1 +
        c2 * c34 * c20;
    const double gy001000 =
        (c2 * c36 * c26) / c1 - (c32 * c23 * c26) / c8 + (c30 * c2 * c23) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * gy100000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * gy010000;
    gy[(Ai + 2) * matrix_size + Bi + 0] += cc * gy001000;
    const double c37 = c4 - (-2. * c27 * c19) / c8;
    const double c38 = ae * c37;
    const double c39 = ae * ((-(4. * c29) / c1) / c3 - (2. * c38 * c19) / c1);
    const double gz100000 = (c33 * c2 * c28) / c1 -
                            (-2. * c27 * c18 * c6) / c8 + (c39 * c5 * Pi) / c8;
    const double gz010000 = (c2 * c25 * c28) / c1 -
                            (-2. * c27 * c32 * c21) / c8 +
                            (c39 * c15 * Pi) / c8;
    const double gz001000 =
        (c37 * c31 * Pi + c37 * c17 * Pi -
         0.5 * ((-6. * be * 2. * c38) / c3 - (2. * c39 * c19) / c1) * Pi) /
        c1;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * gz100000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * gz010000;
    gz[(Ai + 2) * matrix_size + Bi + 0] += cc * gz001000;
}
