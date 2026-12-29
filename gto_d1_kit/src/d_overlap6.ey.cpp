/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_12(double ae,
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
    const double c10 = ae * xAB;
    const double c11 = 2. * c8;
    const double c12 = (c9 * c10) / c1 + (-4. * c7) / c11;
    const double c13 = -2. * c7;
    const double c14 = (2. * ae * c2) / c3;
    const double c15 = (c10 * c13) / c8 + c14;
    const double c16 = c2 / c3;
    const double c17 = c16 - (c10 * c6) / c8;
    const double c18 = ae * yAB;
    const double c19 = (c2 * std::pow(c18, 2)) / c8 + c16;
    const double c20 = ae * zAB;
    const double c21 = (c2 * std::pow(c20, 2)) / c8 + c16;
    const double c22 = c2 * c18;
    const double c23 = c2 * c20;
    const double c24 = c2 * c10;
    const double c25 = (c15 * c10) / c1 + (c13 + 2. * ae * c24) / c11;
    const double c26 = be * yAB;
    const double c27 = c2 * c26;
    const double c28 = c16 - (c18 * c27) / c8;
    const double c29 = (c28 * c18) / c1 + (c22 / c1 - c27 / c1) / c3;
    const double c30 = be * zAB;
    const double c31 = c2 * c30;
    const double c32 = c16 - (c20 * c31) / c8;
    const double c33 = (c32 * c20) / c1 + (c23 / c1 - c31 / c1) / c3;
    const double gx100200 =
        (((c12 * c10) / c1 + (c15 + c9 + 2. * ae * c17) / c3) * Pi) / c1;
    const double gx100020 = c9 * c19 * c2;
    const double gx100002 = c9 * c2 * c21;
    const double gx100110 = (c2 * c12 * c22) / c1;
    const double gx100101 = (c12 * c2 * c23) / c1;
    const double gx100011 = (c9 * c22 * c23) / c8;
    const double gx010200 = -(c2 * c25 * c27) / c1;
    const double gx010020 = (c2 * c29 * c13) / c1;
    const double gx010002 = (-(c21 * -2. * c7 * c27) / c1) / c1;
    const double gx010110 = c15 * c28 * c2;
    const double gx010101 = (-(c23 * c15 * c27) / c1) / c1;
    const double gx010011 = (c28 * c13 * c23) / c8;
    const double gx001200 = -(c25 * c2 * c31) / c1;
    const double gx001020 = (-(c19 * c13 * c31) / c1) / c1;
    const double gx001002 = (c33 * c2 * c13) / c1;
    const double gx001110 = (-(c15 * c22 * c31) / c1) / c1;
    const double gx001101 = c15 * c2 * c32;
    const double gx001011 = (c32 * -2. * c7 * c22) / c8;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx100110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx100011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx100200 - 0.5 * gx100020 + gx100002);
    gx[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gx100101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gx100200 - std::sqrt(0.75) * gx100020);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx010110;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx010011;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx010200 - 0.5 * gx010020 + gx010002);
    gx[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gx010101;
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gx010200 - std::sqrt(0.75) * gx010020);
    gx[(Ai + 2) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx001110;
    gx[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx001011;
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx001200 - 0.5 * gx001020 + gx001002);
    gx[(Ai + 2) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gx001101;
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gx001200 - std::sqrt(0.75) * gx001020);
    const double c34 = (c17 * c10) / c1 + (c24 / c1 - c6 / c1) / c3;
    const double c35 = ae * c27;
    const double c36 = -2. * c35;
    const double c37 = (c18 * c36) / c8 + c14;
    const double c38 = (c37 * c18) / c1 + (c36 + 2. * ae * c22) / c11;
    const double c39 = (c2 * std::pow(c10, 2)) / c8 + c16;
    const double c40 = c4 - (-2. * c35 * c26) / c8;
    const double c41 = (c40 * c18) / c1 + (-4. * c35) / c11;
    const double gy100200 = (c2 * c34 * c36) / c1;
    const double gy100020 = -(c2 * c38 * c6) / c1;
    const double gy100002 = (-(c21 * -2. * c35 * c6) / c1) / c1;
    const double gy100110 = c17 * c37 * c2;
    const double gy100101 = (c17 * c36 * c23) / c8;
    const double gy100011 = (-(c23 * c37 * c6) / c1) / c1;
    const double gy010200 = c39 * c40 * c2;
    const double gy010020 =
        (((c41 * c18) / c1 + (c37 + c40 + 2. * ae * c28) / c3) * Pi) / c1;
    const double gy010002 = c2 * c40 * c21;
    const double gy010110 = (c2 * c41 * c24) / c1;
    const double gy010101 = (c40 * c24 * c23) / c8;
    const double gy010011 = (c2 * c41 * c23) / c1;
    const double gy001200 = (-(c39 * c36 * c31) / c1) / c1;
    const double gy001020 = -(c2 * c38 * c31) / c1;
    const double gy001002 = (c33 * c2 * c36) / c1;
    const double gy001110 = (-(c37 * c24 * c31) / c1) / c1;
    const double gy001101 = (c32 * c24 * c36) / c8;
    const double gy001011 = c2 * c37 * c32;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy100110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy100011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy100200 - 0.5 * gy100020 + gy100002);
    gy[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gy100101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gy100200 - std::sqrt(0.75) * gy100020);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy010110;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy010011;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy010200 - 0.5 * gy010020 + gy010002);
    gy[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gy010101;
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gy010200 - std::sqrt(0.75) * gy010020);
    gy[(Ai + 2) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy001110;
    gy[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy001011;
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy001200 - 0.5 * gy001020 + gy001002);
    gy[(Ai + 2) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gy001101;
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gy001200 - std::sqrt(0.75) * gy001020);
    const double c42 = ae * c31;
    const double c43 = -2. * c42;
    const double c44 = (c20 * c43) / c8 + c14;
    const double c45 = (c44 * c20) / c1 + (c43 + 2. * ae * c23) / c11;
    const double c46 = c4 - (-2. * c42 * c30) / c8;
    const double c47 = (c46 * c20) / c1 + (-4. * c42) / c11;
    const double gz100200 = (c34 * c2 * c43) / c1;
    const double gz100020 = (-(-2. * c42 * c19 * c6) / c1) / c1;
    const double gz100002 = -(c45 * c5 * Pi) / c8;
    const double gz100110 = (c17 * c22 * c43) / c8;
    const double gz100101 = c17 * c2 * c44;
    const double gz100011 = (-(c44 * c22 * c6) / c1) / c1;
    const double gz010200 = (-(-2. * c42 * c39 * c27) / c1) / c1;
    const double gz010020 = (c2 * c29 * c43) / c1;
    const double gz010002 = -(c45 * c26 * Pi) / c8;
    const double gz010110 = (c28 * c24 * c43) / c8;
    const double gz010101 = (-(c44 * c24 * c27) / c1) / c1;
    const double gz010011 = c2 * c28 * c44;
    const double gz001200 = c39 * c2 * c46;
    const double gz001020 = c2 * c19 * c46;
    const double gz001002 =
        (((c47 * c20) / c1 + (c44 + c46 + 2. * ae * c32) / c3) * Pi) / c1;
    const double gz001110 = (c46 * c24 * c22) / c8;
    const double gz001101 = (c47 * c10 * Pi) / c8;
    const double gz001011 = (c47 * c18 * Pi) / c8;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz100110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz100011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz100200 - 0.5 * gz100020 + gz100002);
    gz[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gz100101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gz100200 - std::sqrt(0.75) * gz100020);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz010110;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz010011;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz010200 - 0.5 * gz010020 + gz010002);
    gz[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gz010101;
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gz010200 - std::sqrt(0.75) * gz010020);
    gz[(Ai + 2) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz001110;
    gz[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz001011;
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz001200 - 0.5 * gz001020 + gz001002);
    gz[(Ai + 2) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gz001101;
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gz001200 - std::sqrt(0.75) * gz001020);
}
