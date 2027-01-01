/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_20(double ae,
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
    const double c7 = 2. * c1;
    const double c8 = (-2. * be * c2) / c7;
    const double c9 = std::pow(c1, 2);
    const double c10 = c8 - (-2. * c5 * c3) / c9;
    const double c11 = be * yAB;
    const double c12 = c2 / c7;
    const double c13 = (c2 * std::pow(c11, 2)) / c9 + c12;
    const double c14 = be * zAB;
    const double c15 = (c2 * std::pow(c14, 2)) / c9 + c12;
    const double c16 = c2 * c11;
    const double c17 = c2 * c14;
    const double c18 = std::pow(c1, 3);
    const double gx200000 =
        (((c6 / c1 - (-2. * be * c4) / c1) / c7 - (c10 * c3) / c1) * Pi) / c1;
    const double gx020000 = (c2 * c13 * c6) / c1;
    const double gx002000 = (c15 * c2 * c6) / c1;
    const double gx110000 = -(c2 * c10 * c16) / c1;
    const double gx101000 = -(c10 * c2 * c17) / c1;
    const double gx011000 = (c17 * -2. * c5 * c16) / c18;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx110000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx011000;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gx200000 - 0.5 * gx020000 + gx002000);
    gx[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx101000;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gx200000 - std::sqrt(0.75) * gx020000);
    const double c19 = (c2 * std::pow(c3, 2)) / c9 + c12;
    const double c20 = ae * c16;
    const double c21 = -2. * c20;
    const double c22 = c8 - (-2. * c20 * c11) / c9;
    const double gy200000 = (c2 * c19 * c21) / c1;
    const double gy020000 =
        (((c21 / c1 - (-2. * be * c16) / c1) / c7 - (c22 * c11) / c1) * Pi) /
        c1;
    const double gy002000 = (c15 * c2 * c21) / c1;
    const double gy110000 = -(c2 * c22 * c4) / c1;
    const double gy101000 = (c17 * -2. * c20 * c4) / c18;
    const double gy011000 = -(c2 * c22 * c17) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy110000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy011000;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gy200000 - 0.5 * gy020000 + gy002000);
    gy[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy101000;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gy200000 - std::sqrt(0.75) * gy020000);
    const double c23 = ae * c17;
    const double c24 = -2. * c23;
    const double c25 = c8 - (-2. * c23 * c14) / c9;
    const double gz200000 = (c19 * c2 * c24) / c1;
    const double gz020000 = (c2 * c13 * c24) / c1;
    const double gz002000 =
        (((c24 / c1 - (-2. * be * c17) / c1) / c7 - (c25 * c14) / c1) * Pi) /
        c1;
    const double gz110000 = (c4 * c16 * c24) / c18;
    const double gz101000 = -(c25 * c3 * Pi) / c9;
    const double gz011000 = -(c25 * c11 * Pi) / c9;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz110000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz011000;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gz200000 - 0.5 * gz020000 + gz002000);
    gz[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz101000;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gz200000 - std::sqrt(0.75) * gz020000);
}
