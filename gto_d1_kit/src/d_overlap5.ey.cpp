/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_11(double ae,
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
    const double c12 = ae * yAB;
    const double c13 = c2 * c12;
    const double c14 = ae * zAB;
    const double c15 = c2 * c14;
    const double c16 = -2. * c7;
    const double c17 = (2. * ae * c2) / c3;
    const double c18 = (c10 * c16) / c8 + c17;
    const double c19 = be * yAB;
    const double c20 = c2 * c19;
    const double c21 = c2 / c3;
    const double c22 = c21 - (c12 * c20) / c8;
    const double c23 = be * zAB;
    const double c24 = c2 * c23;
    const double c25 = c21 - (c14 * c24) / c8;
    const double gx100100 = (((c9 * c10) / c1 + (-4. * c7) / c11) * Pi) / c1;
    const double gx100010 = (c2 * c9 * c13) / c1;
    const double gx100001 = (c9 * c2 * c15) / c1;
    const double gx010100 = -(c2 * c18 * c20) / c1;
    const double gx010010 = (c2 * c22 * c16) / c1;
    const double gx010001 = (-(c15 * -2. * c7 * c20) / c1) / c8;
    const double gx001100 = -(c18 * c2 * c24) / c1;
    const double gx001010 = (-(-2. * c7 * c13 * c24) / c1) / c8;
    const double gx001001 = (c25 * c2 * c16) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * gx100100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * gx100010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += cc * gx100001;
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * gx010100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * gx010010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += cc * gx010001;
    gx[(Ai + 2) * matrix_size + Bi + 0] += cc * gx001100;
    gx[(Ai + 2) * matrix_size + Bi + 1] += cc * gx001010;
    gx[(Ai + 2) * matrix_size + Bi + 2] += cc * gx001001;
    const double c26 = c21 - (c10 * c6) / c8;
    const double c27 = ae * c20;
    const double c28 = -2. * c27;
    const double c29 = (c12 * c28) / c8 + c17;
    const double c30 = c4 - (-2. * c27 * c19) / c8;
    const double c31 = c2 * c10;
    const double gy100100 = (c2 * c26 * c28) / c1;
    const double gy100010 = -(c2 * c29 * c6) / c1;
    const double gy100001 = (-(c15 * -2. * c27 * c6) / c1) / c8;
    const double gy010100 = (c2 * c30 * c31) / c1;
    const double gy010010 = (((c30 * c12) / c1 + (-4. * c27) / c11) * Pi) / c1;
    const double gy010001 = (c2 * c30 * c15) / c1;
    const double gy001100 = (-(c31 * c28 * c24) / c1) / c8;
    const double gy001010 = -(c2 * c29 * c24) / c1;
    const double gy001001 = (c25 * c2 * c28) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * gy100100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * gy100010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += cc * gy100001;
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * gy010100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * gy010010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += cc * gy010001;
    gy[(Ai + 2) * matrix_size + Bi + 0] += cc * gy001100;
    gy[(Ai + 2) * matrix_size + Bi + 1] += cc * gy001010;
    gy[(Ai + 2) * matrix_size + Bi + 2] += cc * gy001001;
    const double c32 = ae * c24;
    const double c33 = -2. * c32;
    const double c34 = (c14 * c33) / c8 + c17;
    const double c35 = c4 - (-2. * c32 * c23) / c8;
    const double gz100100 = (c26 * c2 * c33) / c1;
    const double gz100010 = (-(-2. * c32 * c13 * c6) / c1) / c8;
    const double gz100001 = -(c34 * c5 * Pi) / c8;
    const double gz010100 = (-(-2. * c32 * c31 * c20) / c1) / c8;
    const double gz010010 = (c2 * c22 * c33) / c1;
    const double gz010001 = -(c34 * c19 * Pi) / c8;
    const double gz001100 = (c35 * c10 * Pi) / c8;
    const double gz001010 = (c35 * c12 * Pi) / c8;
    const double gz001001 = (((c35 * c14) / c1 + (-4. * c32) / c11) * Pi) / c1;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * gz100100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * gz100010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += cc * gz100001;
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * gz010100;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * gz010010;
    gz[(Ai + 1) * matrix_size + Bi + 2] += cc * gz010001;
    gz[(Ai + 2) * matrix_size + Bi + 0] += cc * gz001100;
    gz[(Ai + 2) * matrix_size + Bi + 1] += cc * gz001010;
    gz[(Ai + 2) * matrix_size + Bi + 2] += cc * gz001001;
}
