/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_21(double ae,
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
    const double c11 = (c6 / c1 - (-2. * be * c4) / c1) / c7 - (c10 * c3) / c1;
    const double c12 = ae * xAB;
    const double c13 = c2 / c7;
    const double c14 = (c2 * std::pow(c3, 2)) / c9 + c13;
    const double c15 = ae * yAB;
    const double c16 = c2 * c15;
    const double c17 = ae * zAB;
    const double c18 = c2 * c17;
    const double c19 = (2. * ae * c2) / c7;
    const double c20 = (c12 * c6) / c9 + c19;
    const double c21 = be * yAB;
    const double c22 = (c2 * std::pow(c21, 2)) / c9 + c13;
    const double c23 = c2 * c21;
    const double c24 = 2. * c9;
    const double c25 = (c22 * c15) / c1 + (-2. * c23) / c24;
    const double c26 = be * zAB;
    const double c27 = (c2 * std::pow(c26, 2)) / c9 + c13;
    const double c28 = c2 * c26;
    const double c29 = (c27 * c17) / c1 + (-2. * c28) / c24;
    const double c30 = (c10 * c12) / c1 + (-4. * c5) / c24;
    const double c31 = c13 - (c15 * c23) / c9;
    const double c32 = c13 - (c17 * c28) / c9;
    const double gx200100 =
        (((c11 * c12) / c1 + (2. * c10 + 2. * ae * c14) / c7) * Pi) / c1;
    const double gx200010 = (c2 * c11 * c16) / c1;
    const double gx200001 = (c11 * c2 * c18) / c1;
    const double gx020100 = c20 * c22 * c2;
    const double gx020010 = (c2 * c25 * c6) / c1;
    const double gx020001 = (c22 * c6 * c18) / c9;
    const double gx002100 = c20 * c2 * c27;
    const double gx002010 = (c27 * -2. * c5 * c16) / c9;
    const double gx002001 = (c29 * c2 * c6) / c1;
    const double gx110100 = -(c2 * c30 * c23) / c1;
    const double gx110010 = c10 * c31 * c2;
    const double gx110001 = (-(c18 * c10 * c23) / c1) / c1;
    const double gx101100 = -(c30 * c2 * c28) / c1;
    const double gx101010 = (-(c10 * c16 * c28) / c1) / c1;
    const double gx101001 = c10 * c2 * c32;
    const double gx011100 = (c20 * c23 * c28) / c9;
    const double gx011010 = (-(c31 * c6 * c28) / c1) / c1;
    const double gx011001 = (-(c32 * -2. * c5 * c23) / c1) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx110100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx110010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gx110001;
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx011100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx011010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gx011001;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gx200100 - 0.5 * gx020100 + gx002100);
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (-0.5 * gx200010 - 0.5 * gx020010 + gx002010);
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx200001 - 0.5 * gx020001 + gx002001);
    gx[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx101100;
    gx[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx101010;
    gx[(Ai + 3) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gx101001;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gx200100 - std::sqrt(0.75) * gx020100);
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(0.75) * gx200010 - std::sqrt(0.75) * gx020010);
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gx200001 - std::sqrt(0.75) * gx020001);
    const double c33 = (c14 * c12) / c1 + (-2. * c4) / c24;
    const double c34 = ae * c23;
    const double c35 = -2. * c34;
    const double c36 = (c15 * c35) / c9 + c19;
    const double c37 = c8 - (-2. * c34 * c21) / c9;
    const double c38 =
        (c35 / c1 - (-2. * be * c23) / c1) / c7 - (c37 * c21) / c1;
    const double c39 = c2 * c12;
    const double c40 = c13 - (c12 * c4) / c9;
    const double c41 = (c37 * c15) / c1 + (-4. * c34) / c24;
    const double gy200100 = (c2 * c33 * c35) / c1;
    const double gy200010 = c14 * c36 * c2;
    const double gy200001 = (c14 * c35 * c18) / c9;
    const double gy020100 = (c2 * c38 * c39) / c1;
    const double gy020010 =
        (((c38 * c15) / c1 + (2. * c37 + 2. * ae * c22) / c7) * Pi) / c1;
    const double gy020001 = (c2 * c38 * c18) / c1;
    const double gy002100 = (c27 * c39 * c35) / c9;
    const double gy002010 = c2 * c36 * c27;
    const double gy002001 = (c29 * c2 * c35) / c1;
    const double gy110100 = c40 * c37 * c2;
    const double gy110010 = -(c2 * c41 * c4) / c1;
    const double gy110001 = (-(c18 * c37 * c4) / c1) / c1;
    const double gy101100 = (-(c40 * c35 * c28) / c1) / c1;
    const double gy101010 = (c36 * c4 * c28) / c9;
    const double gy101001 = (-(c32 * -2. * c34 * c4) / c1) / c1;
    const double gy011100 = (-(c37 * c39 * c28) / c1) / c1;
    const double gy011010 = -(c2 * c41 * c28) / c1;
    const double gy011001 = c2 * c37 * c32;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy110100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy110010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gy110001;
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy011100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy011010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gy011001;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gy200100 - 0.5 * gy020100 + gy002100);
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (-0.5 * gy200010 - 0.5 * gy020010 + gy002010);
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy200001 - 0.5 * gy020001 + gy002001);
    gy[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy101100;
    gy[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy101010;
    gy[(Ai + 3) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gy101001;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gy200100 - std::sqrt(0.75) * gy020100);
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(0.75) * gy200010 - std::sqrt(0.75) * gy020010);
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gy200001 - std::sqrt(0.75) * gy020001);
    const double c42 = ae * c28;
    const double c43 = -2. * c42;
    const double c44 = (c17 * c43) / c9 + c19;
    const double c45 = c8 - (-2. * c42 * c26) / c9;
    const double c46 =
        (c43 / c1 - (-2. * be * c28) / c1) / c7 - (c45 * c26) / c1;
    const double c47 = (c45 * c17) / c1 + (-4. * c42) / c24;
    const double gz200100 = (c33 * c2 * c43) / c1;
    const double gz200010 = (c14 * c16 * c43) / c9;
    const double gz200001 = c14 * c2 * c44;
    const double gz020100 = (c22 * c39 * c43) / c9;
    const double gz020010 = (c2 * c25 * c43) / c1;
    const double gz020001 = c2 * c22 * c44;
    const double gz002100 = (c46 * c12 * Pi) / c9;
    const double gz002010 = (c46 * c15 * Pi) / c9;
    const double gz002001 =
        (((c46 * c17) / c1 + (2. * c45 + 2. * ae * c27) / c7) * Pi) / c1;
    const double gz110100 = (-(-2. * c42 * c40 * c23) / c1) / c1;
    const double gz110010 = (-(-2. * c42 * c31 * c4) / c1) / c1;
    const double gz110001 = (c44 * c4 * c23) / c9;
    const double gz101100 = c40 * c2 * c45;
    const double gz101010 = (-(c45 * c16 * c4) / c1) / c1;
    const double gz101001 = -(c47 * c3 * Pi) / c9;
    const double gz011100 = (-(c45 * c39 * c23) / c1) / c1;
    const double gz011010 = c2 * c31 * c45;
    const double gz011001 = -(c47 * c21 * Pi) / c9;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz110100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz110010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gz110001;
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz011100;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz011010;
    gz[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gz011001;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gz200100 - 0.5 * gz020100 + gz002100);
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (-0.5 * gz200010 - 0.5 * gz020010 + gz002010);
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz200001 - 0.5 * gz020001 + gz002001);
    gz[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz101100;
    gz[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz101010;
    gz[(Ai + 3) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gz101001;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gz200100 - std::sqrt(0.75) * gz020100);
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(0.75) * gz200010 - std::sqrt(0.75) * gz020010);
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gz200001 - std::sqrt(0.75) * gz020001);
}
