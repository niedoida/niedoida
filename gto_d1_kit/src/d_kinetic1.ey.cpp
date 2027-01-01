/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_01(double ae,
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
    const double c3 = be * xAB;
    const double c4 = ae * c2 * c3;
    const double c5 = -2. * c4;
    const double c6 = 2. * c1;
    const double c7 = (-2. * be * c2) / c6;
    const double c8 = std::pow(c1, 2);
    const double c9 = ae * (c7 - (-2. * c4 * c3) / c8);
    const double c10 = ae * ((-(4. * be * c5) / c1) / c6 - (2. * c9 * c3) / c1);
    const double c11 = ae * xAB;
    const double c12 = (2. * ae * c2) / c6;
    const double c13 = (c11 * c5) / c8 + c12;
    const double c14 = std::pow(ae, 2);
    const double c15 = be * yAB;
    const double c16 = 1. / (2. * c1);
    const double c17 = ae - 2. * c14 * (std::pow(c15 / c1, 2) + c16);
    const double c18 = c17 * c2;
    const double c19 = be * zAB;
    const double c20 = (ae - 2. * c14 * (std::pow(c19 / c1, 2) + c16)) * c2;
    const double c21 = ae * yAB;
    const double c22 = c2 * c21;
    const double c23 = (c18 * c21) / c1 + (ae * 2. * be * c22) / c8;
    const double c24 = ae * zAB;
    const double c25 = c2 * c24;
    const double c26 = (c20 * c24) / c1 + (ae * 2. * be * c25) / c8;
    const double gx000100 =
        (-0.5 * ((2. * c10 * c11) / c1 + (6. * ae * 2. * c9) / c6) * Pi) / c1 +
        c13 * c18 * c2 + c13 * c2 * c20;
    const double gx000010 = (c2 * c23 * c5) / c1 - (c2 * c10 * c22) / c1 +
                            (c20 * -2. * c4 * c22) / c8;
    const double gx000001 =
        (c18 * c5 * c25) / c8 - (c10 * c2 * c25) / c1 + (c26 * c2 * c5) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * gx000100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * gx000010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += cc * gx000001;
    const double c27 = ae - 2. * c14 * (std::pow(c3 / c1, 2) + c16);
    const double c28 = c27 * c2;
    const double c29 = c2 * c11;
    const double c30 = (c28 * c11) / c1 + (ae * 2. * be * c29) / c8;
    const double c31 = ae * c2 * c15;
    const double c32 = -2. * c31;
    const double c33 = ae * (c7 - (-2. * c31 * c15) / c8);
    const double c34 =
        ae * ((-(4. * be * c32) / c1) / c6 - (2. * c33 * c15) / c1);
    const double c35 = (c21 * c32) / c8 + c12;
    const double gy000100 =
        (c2 * c30 * c32) / c1 - (c2 * c34 * c29) / c1 + (c20 * c29 * c32) / c8;
    const double gy000010 =
        c28 * c35 * c2 +
        (-0.5 * ((2. * c34 * c21) / c1 + (6. * ae * 2. * c33) / c6) * Pi) / c1 +
        c2 * c35 * c20;
    const double gy000001 =
        (c28 * c32 * c25) / c8 - (c2 * c34 * c25) / c1 + (c26 * c2 * c32) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * gy000100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * gy000010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += cc * gy000001;
    const double c36 = ae * c2 * c19;
    const double c37 = -2. * c36;
    const double c38 = ae * (c7 - (-2. * c36 * c19) / c8);
    const double c39 =
        ae * ((-(4. * be * c37) / c1) / c6 - (2. * c38 * c19) / c1);
    const double c40 = (c24 * c37) / c8 + c12;
    const double gz000100 =
        (c30 * c2 * c37) / c1 + (c18 * c29 * c37) / c8 - (c39 * c11 * Pi) / c8;
    const double gz000010 =
        (c28 * c22 * c37) / c8 + (c2 * c23 * c37) / c1 - (c39 * c21 * Pi) / c8;
    const double gz000001 =
        (c40 * c27 * Pi + c40 * c17 * Pi -
         0.5 * ((2. * c39 * c24) / c1 + (6. * ae * 2. * c38) / c6) * Pi) /
        c1;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * gz000100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * gz000010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += cc * gz000001;
}
