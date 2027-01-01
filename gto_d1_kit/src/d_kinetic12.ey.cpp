/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_30(double ae,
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
    const double c11 = 2. * c10;
    const double c12 = -2. * c7;
    const double c13 = be * c12;
    const double c14 = (-(4. * c13) / c1) / c3 - (2. * c10 * c5) / c1;
    const double c15 = ae * c14;
    const double c16 = (-6. * be * c11) / c3 - (2. * c15 * c5) / c1;
    const double c17 = (2. * c15 - 6. * be * c14) / c3 - (c16 * c5) / c1;
    const double c18 = c2 / c3;
    const double c19 = (c2 * std::pow(c5, 2)) / c8 + c18;
    const double c20 = (c12 / c1 - (-2. * be * c6) / c1) / c3 - (c9 * c5) / c1;
    const double c21 = (2. * c9 - 2. * be * c19) / c3 - (c20 * c5) / c1;
    const double c22 = std::pow(ae, 2);
    const double c23 = be * yAB;
    const double c24 = 2. * c1;
    const double c25 = 1. / c24;
    const double c26 = ae - 2. * c22 * (std::pow(c23 / c1, 2) + c25);
    const double c27 = c26 * c2;
    const double c28 = be * zAB;
    const double c29 = (ae - 2. * c22 * (std::pow(c28 / c1, 2) + c25)) * c2;
    const double c30 = c2 * c23;
    const double c31 = ae * c30;
    const double c32 = -2. * c31;
    const double c33 = be * c32;
    const double c34 = c33 / c8 - (c27 * c23) / c1;
    const double c35 = (c2 * std::pow(c23, 2)) / c8 + c18;
    const double c36 =
        c27 / c24 - (c34 * c23) / c1 + ((2. * ae * c35 - c2) * be) / c1;
    const double c37 = 2. * c8;
    const double c38 = (-2. * c30) / c37 - (c35 * c23) / c1;
    const double c39 = c34 / c1 - (c36 * c23) / c1 +
                       ((2. * ae * c38 - (-2. * c30) / c1) * be) / c1;
    const double c40 = c2 * c28;
    const double c41 = (c2 * std::pow(c28, 2)) / c8 + c18;
    const double c42 = (-2. * c40) / c37 - (c41 * c28) / c1;
    const double c43 = ae * c40;
    const double c44 = -2. * c43;
    const double c45 = be * c44;
    const double c46 = c45 / c8 - (c29 * c28) / c1;
    const double c47 =
        c29 / c24 - (c46 * c28) / c1 + ((2. * ae * c41 - c2) * be) / c1;
    const double c48 = c46 / c1 - (c47 * c28) / c1 +
                       ((2. * ae * c42 - (-2. * c40) / c1) * be) / c1;
    const double gx300000 =
        (-0.5 *
         ((2. * c16 - 6. * be * ((c11 - 4. * be * c9) / c3 - (c14 * c5) / c1)) /
              c3 -
          (c17 * c5) / c1) *
         Pi) /
            c1 +
        c21 * c27 * c2 + c21 * c2 * c29;
    const double gx030000 =
        (c2 * c39 * c12) / c1 - c15 * c38 * c2 + (c29 * c38 * c12) / c1;
    const double gx003000 =
        (c42 * c27 * c12) / c1 - c15 * c2 * c42 + (c48 * c2 * c12) / c1;
    const double gx210000 =
        (c2 * 0.5 * c17 * c30) / c1 + c20 * c34 * c2 - (c29 * c20 * c30) / c1;
    const double gx201000 =
        (0.5 * c17 * c2 * c40) / c1 - (c20 * c27 * c40) / c1 + c20 * c2 * c46;
    const double gx021000 = (c15 * c35 * c40) / c1 - (c36 * c12 * c40) / c8 +
                            (c46 * c35 * c12) / c1;
    const double gx120000 =
        -0.5 * c16 * c35 * c2 + c9 * c36 * c2 + c9 * c35 * c29;
    const double gx102000 =
        -0.5 * c16 * c2 * c41 + c9 * c27 * c41 + c9 * c2 * c47;
    const double gx012000 =
        (c41 * c15 * c30 + c41 * c34 * c12) / c1 - (c47 * -2. * c7 * c30) / c8;
    const double gx111000 = -((c46 * c9 * c30) / c1 + (c9 * c34 * c40) / c1 +
                              (0.5 * c16 * c30 * c40) / c8);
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
    const double c49 = ae - 2. * c22 * (std::pow(c5 / c1, 2) + c25);
    const double c50 = c49 * c2;
    const double c51 = c13 / c8 - (c50 * c5) / c1;
    const double c52 =
        c50 / c24 - (c51 * c5) / c1 + ((2. * ae * c19 - c2) * be) / c1;
    const double c53 = (-2. * c6) / c37 - (c19 * c5) / c1;
    const double c54 = c51 / c1 - (c52 * c5) / c1 +
                       ((2. * ae * c53 - (-2. * c6) / c1) * be) / c1;
    const double c55 = c4 - (-2. * c31 * c23) / c8;
    const double c56 = ae * c55;
    const double c57 = (-(4. * c33) / c1) / c3 - (2. * c56 * c23) / c1;
    const double c58 = ae * c57;
    const double c59 =
        (c32 / c1 - (-2. * be * c30) / c1) / c3 - (c55 * c23) / c1;
    const double c60 = (2. * c55 - 2. * be * c35) / c3 - (c59 * c23) / c1;
    const double c61 = 2. * c56;
    const double c62 = (-6. * be * c61) / c3 - (2. * c58 * c23) / c1;
    const double c63 = (2. * c58 - 6. * be * c57) / c3 - (c62 * c23) / c1;
    const double c64 = -0.5 * c62;
    const double gy300000 =
        (c2 * c54 * c32) / c1 - c53 * c58 * c2 + (c29 * c53 * c32) / c1;
    const double gy030000 =
        c50 * c60 * c2 +
        (-0.5 *
         ((2. * c62 -
           6. * be * ((c61 - 4. * be * c55) / c3 - (c57 * c23) / c1)) /
              c3 -
          (c63 * c23) / c1) *
         Pi) /
            c1 +
        c2 * c60 * c29;
    const double gy003000 =
        (c42 * c50 * c32) / c1 - c2 * c58 * c42 + (c48 * c2 * c32) / c1;
    const double gy210000 = c52 * c55 * c2 + c19 * c64 * c2 + c19 * c55 * c29;
    const double gy201000 = (c19 * c58 * c40) / c1 - (c52 * c32 * c40) / c8 +
                            (c46 * c19 * c32) / c1;
    const double gy021000 =
        c2 * c59 * c46 - (c2 * -0.5 * c63 * c40 + c50 * c59 * c40) / c1;
    const double gy120000 =
        c51 * c59 * c2 - (c2 * -0.5 * c63 * c6) / c1 - (c29 * c59 * c6) / c1;
    const double gy102000 =
        (c41 * c51 * c32 + c41 * c58 * c6) / c1 - (c47 * -2. * c31 * c6) / c8;
    const double gy012000 = c50 * c55 * c41 + c2 * c64 * c41 + c2 * c55 * c47;
    const double gy111000 = (-0.5 * c62 * c6 * c40) / c8 -
                            (c51 * c55 * c40) / c1 - (c46 * c55 * c6) / c1;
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
    const double c65 = c4 - (-2. * c43 * c28) / c8;
    const double c66 = ae * c65;
    const double c67 = (-(4. * c45) / c1) / c3 - (2. * c66 * c28) / c1;
    const double c68 = ae * c67;
    const double c69 =
        (c44 / c1 - (-2. * be * c40) / c1) / c3 - (c65 * c28) / c1;
    const double c70 = (2. * c65 - 2. * be * c41) / c3 - (c69 * c28) / c1;
    const double c71 = 2. * c66;
    const double c72 = (-6. * be * c71) / c3 - (2. * c68 * c28) / c1;
    const double c73 = (2. * c68 - 6. * be * c67) / c3 - (c72 * c28) / c1;
    const double c74 = -0.5 * c72;
    const double gz300000 =
        (c54 * c2 * c44 + c53 * c27 * c44) / c1 - c53 * c2 * c68;
    const double gz030000 =
        (c50 * c38 * c44 + c2 * c39 * c44) / c1 - c2 * c38 * c68;
    const double gz003000 =
        (c70 * c49 * Pi + c70 * c26 * Pi -
         0.5 *
             ((2. * c72 -
               6. * be * ((c71 - 4. * be * c65) / c3 - (c67 * c28) / c1)) /
                  c3 -
              (c73 * c28) / c1) *
             Pi) /
        c1;
    const double gz210000 = (c19 * c34 * c44) / c1 -
                            (-2. * c43 * c52 * c30) / c8 +
                            (c68 * c19 * c30) / c1;
    const double gz201000 = c52 * c2 * c65 + c19 * c27 * c65 + c19 * c2 * c74;
    const double gz021000 = c50 * c35 * c65 + c2 * c36 * c65 + c2 * c35 * c74;
    const double gz120000 = (c51 * c35 * c44) / c1 -
                            (-2. * c43 * c36 * c6) / c8 + (c68 * c35 * c6) / c1;
    const double gz102000 =
        c51 * c2 * c69 - (c69 * c27 * c6) / c1 - (-0.5 * c73 * c5 * Pi) / c8;
    const double gz012000 =
        c2 * c34 * c69 - (c69 * c50 * c30) / c1 - (-0.5 * c73 * c23 * Pi) / c8;
    const double gz111000 =
        (-0.5 * c72 * c6 * c30) / c8 - (c65 * c34 * c6 + c65 * c51 * c30) / c1;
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
