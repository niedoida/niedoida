/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_30(double ae,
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
    const double c10 = c2 / c3;
    const double c11 = (c2 * std::pow(c5, 2)) / c8 + c10;
    const double c12 = -2. * c7;
    const double c13 = (c12 / c1 - (-2. * be * c6) / c1) / c3 - (c9 * c5) / c1;
    const double c14 = be * yAB;
    const double c15 = c2 * c14;
    const double c16 = 2. * c8;
    const double c17 = (c2 * std::pow(c14, 2)) / c8 + c10;
    const double c18 = (-2. * c15) / c16 - (c17 * c14) / c1;
    const double c19 = be * zAB;
    const double c20 = c2 * c19;
    const double c21 = (c2 * std::pow(c19, 2)) / c8 + c10;
    const double c22 = (-2. * c20) / c16 - (c21 * c19) / c1;
    const double gx300000 =
        (((2. * c9 - 2. * be * c11) / c3 - (c13 * c5) / c1) * Pi) / c1;
    const double gx030000 = (c2 * c18 * c12) / c1;
    const double gx003000 = (c22 * c2 * c12) / c1;
    const double gx210000 = -(c2 * c13 * c15) / c1;
    const double gx201000 = -(c13 * c2 * c20) / c1;
    const double gx021000 = (-(c17 * c12 * c20) / c1) / c1;
    const double gx120000 = c9 * c17 * c2;
    const double gx102000 = c9 * c2 * c21;
    const double gx012000 = (-(c21 * -2. * c7 * c15) / c1) / c1;
    const double gx111000 = (c9 * c15 * c20) / c8;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx210000 - std::sqrt(0.625) * gx030000);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gx111000;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gx012000 -
              (std::sqrt(0.375) * gx210000 + std::sqrt(0.375) * gx030000));
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gx003000 - 1.5 * gx201000 - 1.5 * gx021000);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gx102000 -
              (std::sqrt(0.375) * gx120000 + std::sqrt(0.375) * gx300000));
    gx[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.75) * gx201000 - std::sqrt(3.75) * gx021000);
    gx[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.625) * gx300000 - std::sqrt(5.625) * gx120000);
    const double c23 = (-2. * c6) / c16 - (c11 * c5) / c1;
    const double c24 = ae * c15;
    const double c25 = -2. * c24;
    const double c26 = c4 - (-2. * c24 * c14) / c8;
    const double c27 =
        (c25 / c1 - (-2. * be * c15) / c1) / c3 - (c26 * c14) / c1;
    const double gy300000 = (c2 * c23 * c25) / c1;
    const double gy030000 =
        (((2. * c26 - 2. * be * c17) / c3 - (c27 * c14) / c1) * Pi) / c1;
    const double gy003000 = (c22 * c2 * c25) / c1;
    const double gy210000 = c11 * c26 * c2;
    const double gy201000 = (-(c11 * c25 * c20) / c1) / c1;
    const double gy021000 = -(c2 * c27 * c20) / c1;
    const double gy120000 = -(c2 * c27 * c6) / c1;
    const double gy102000 = (-(c21 * -2. * c24 * c6) / c1) / c1;
    const double gy012000 = c2 * c26 * c21;
    const double gy111000 = (c26 * c6 * c20) / c8;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy210000 - std::sqrt(0.625) * gy030000);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gy111000;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gy012000 -
              (std::sqrt(0.375) * gy210000 + std::sqrt(0.375) * gy030000));
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gy003000 - 1.5 * gy201000 - 1.5 * gy021000);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gy102000 -
              (std::sqrt(0.375) * gy120000 + std::sqrt(0.375) * gy300000));
    gy[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.75) * gy201000 - std::sqrt(3.75) * gy021000);
    gy[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.625) * gy300000 - std::sqrt(5.625) * gy120000);
    const double c28 = ae * c20;
    const double c29 = -2. * c28;
    const double c30 = c4 - (-2. * c28 * c19) / c8;
    const double c31 =
        (c29 / c1 - (-2. * be * c20) / c1) / c3 - (c30 * c19) / c1;
    const double gz300000 = (c23 * c2 * c29) / c1;
    const double gz030000 = (c2 * c18 * c29) / c1;
    const double gz003000 =
        (((2. * c30 - 2. * be * c21) / c3 - (c31 * c19) / c1) * Pi) / c1;
    const double gz210000 = (-(-2. * c28 * c11 * c15) / c1) / c1;
    const double gz201000 = c11 * c2 * c30;
    const double gz021000 = c2 * c17 * c30;
    const double gz120000 = (-(-2. * c28 * c17 * c6) / c1) / c1;
    const double gz102000 = -(c31 * c5 * Pi) / c8;
    const double gz012000 = -(c31 * c14 * Pi) / c8;
    const double gz111000 = (c30 * c6 * c15) / c8;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz210000 - std::sqrt(0.625) * gz030000);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gz111000;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gz012000 -
              (std::sqrt(0.375) * gz210000 + std::sqrt(0.375) * gz030000));
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gz003000 - 1.5 * gz201000 - 1.5 * gz021000);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gz102000 -
              (std::sqrt(0.375) * gz120000 + std::sqrt(0.375) * gz300000));
    gz[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.75) * gz201000 - std::sqrt(3.75) * gz021000);
    gz[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.625) * gz300000 - std::sqrt(5.625) * gz120000);
}
