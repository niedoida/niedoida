/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_20(double ae,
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
    const double c4 = c2 * c3;
    const double c5 = ae * c4;
    const double c6 = -2. * c5;
    const double c7 = be * c6;
    const double c8 = 2. * c1;
    const double c9 = (-2. * be * c2) / c8;
    const double c10 = std::pow(c1, 2);
    const double c11 = c9 - (-2. * c5 * c3) / c10;
    const double c12 = ae * c11;
    const double c13 = (-(4. * c7) / c1) / c8 - (2. * c12 * c3) / c1;
    const double c14 = ae * c13;
    const double c15 = (-6. * be * 2. * c12) / c8 - (2. * c14 * c3) / c1;
    const double c16 = (c6 / c1 - (-2. * be * c4) / c1) / c8 - (c11 * c3) / c1;
    const double c17 = std::pow(ae, 2);
    const double c18 = be * yAB;
    const double c19 = 2. * c1;
    const double c20 = 1. / c19;
    const double c21 = ae - 2. * c17 * (std::pow(c18 / c1, 2) + c20);
    const double c22 = c21 * c2;
    const double c23 = be * zAB;
    const double c24 = (ae - 2. * c17 * (std::pow(c23 / c1, 2) + c20)) * c2;
    const double c25 = c2 * c18;
    const double c26 = ae * c25;
    const double c27 = -2. * c26;
    const double c28 = be * c27;
    const double c29 = c28 / c10 - (c22 * c18) / c1;
    const double c30 = c2 / c8;
    const double c31 = (c2 * std::pow(c18, 2)) / c10 + c30;
    const double c32 =
        c22 / c19 - (c29 * c18) / c1 + ((2. * ae * c31 - c2) * be) / c1;
    const double c33 = (c2 * std::pow(c23, 2)) / c10 + c30;
    const double c34 = c2 * c23;
    const double c35 = ae * c34;
    const double c36 = -2. * c35;
    const double c37 = be * c36;
    const double c38 = c37 / c10 - (c24 * c23) / c1;
    const double c39 =
        c24 / c19 - (c38 * c23) / c1 + ((2. * ae * c33 - c2) * be) / c1;
    const double gx200000 =
        (-0.5 * ((2. * c14 - 6. * be * c13) / c8 - (c15 * c3) / c1) * Pi) / c1 +
        c16 * c22 * c2 + c16 * c2 * c24;
    const double gx020000 =
        (c2 * c32 * c6) / c1 - c14 * c31 * c2 + (c24 * c31 * c6) / c1;
    const double gx002000 =
        (c33 * c22 * c6) / c1 - c14 * c2 * c33 + (c39 * c2 * c6) / c1;
    const double gx110000 =
        (c2 * 0.5 * c15 * c25) / c1 + c11 * c29 * c2 - (c24 * c11 * c25) / c1;
    const double gx101000 =
        (0.5 * c15 * c2 * c34) / c1 - (c11 * c22 * c34) / c1 + c11 * c2 * c38;
    const double gx011000 = (-(c29 * c6 * c34) / c1) / c1 -
                            (c14 * c25 * c34) / c10 -
                            (c38 * -2. * c5 * c25) / c10;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx110000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx011000;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gx200000 - 0.5 * gx020000 + gx002000);
    gx[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx101000;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gx200000 - std::sqrt(0.75) * gx020000);
    const double c40 = ae - 2. * c17 * (std::pow(c3 / c1, 2) + c20);
    const double c41 = c40 * c2;
    const double c42 = c7 / c10 - (c41 * c3) / c1;
    const double c43 = (c2 * std::pow(c3, 2)) / c10 + c30;
    const double c44 =
        c41 / c19 - (c42 * c3) / c1 + ((2. * ae * c43 - c2) * be) / c1;
    const double c45 = c9 - (-2. * c26 * c18) / c10;
    const double c46 = ae * c45;
    const double c47 = (-(4. * c28) / c1) / c8 - (2. * c46 * c18) / c1;
    const double c48 = ae * c47;
    const double c49 =
        (c27 / c1 - (-2. * be * c25) / c1) / c8 - (c45 * c18) / c1;
    const double c50 = (-6. * be * 2. * c46) / c8 - (2. * c48 * c18) / c1;
    const double gy200000 =
        (c2 * c44 * c27) / c1 - c43 * c48 * c2 + (c24 * c43 * c27) / c1;
    const double gy020000 =
        c41 * c49 * c2 +
        (-0.5 * ((2. * c48 - 6. * be * c47) / c8 - (c50 * c18) / c1) * Pi) /
            c1 +
        c2 * c49 * c24;
    const double gy002000 =
        (c33 * c41 * c27) / c1 - c2 * c48 * c33 + (c39 * c2 * c27) / c1;
    const double gy110000 =
        c42 * c45 * c2 - (c2 * -0.5 * c50 * c4) / c1 - (c24 * c45 * c4) / c1;
    const double gy101000 = (-(c48 * c4 * c34) / c1) / c1 -
                            (c42 * c27 * c34) / c10 -
                            (c38 * -2. * c26 * c4) / c10;
    const double gy011000 =
        c2 * c45 * c38 - (c2 * -0.5 * c50 * c34 + c41 * c45 * c34) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy110000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy011000;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gy200000 - 0.5 * gy020000 + gy002000);
    gy[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy101000;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gy200000 - std::sqrt(0.75) * gy020000);
    const double c51 = c9 - (-2. * c35 * c23) / c10;
    const double c52 = ae * c51;
    const double c53 = (-(4. * c37) / c1) / c8 - (2. * c52 * c23) / c1;
    const double c54 = ae * c53;
    const double c55 =
        (c36 / c1 - (-2. * be * c34) / c1) / c8 - (c51 * c23) / c1;
    const double c56 = (-6. * be * 2. * c52) / c8 - (2. * c54 * c23) / c1;
    const double gz200000 =
        (c44 * c2 * c36 + c43 * c22 * c36) / c1 - c43 * c2 * c54;
    const double gz020000 =
        (c41 * c31 * c36 + c2 * c32 * c36) / c1 - c2 * c31 * c54;
    const double gz002000 =
        (c55 * c40 * Pi + c55 * c21 * Pi -
         0.5 * ((2. * c54 - 6. * be * c53) / c8 - (c56 * c23) / c1) * Pi) /
        c1;
    const double gz110000 = (-(-2. * c35 * c29 * c4) / c1) / c1 -
                            (-2. * c35 * c42 * c25) / c10 -
                            (c54 * c4 * c25) / c10;
    const double gz101000 =
        c42 * c2 * c51 - (c51 * c22 * c4) / c1 - (-0.5 * c56 * c3 * Pi) / c10;
    const double gz011000 =
        c2 * c29 * c51 - (c51 * c41 * c25) / c1 - (-0.5 * c56 * c18 * Pi) / c10;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz110000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz011000;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gz200000 - 0.5 * gz020000 + gz002000);
    gz[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz101000;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gz200000 - std::sqrt(0.75) * gz020000);
}
