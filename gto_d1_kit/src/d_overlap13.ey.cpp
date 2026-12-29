/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_31(double ae,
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
    const double c10 = 2. * c9;
    const double c11 = c2 / c3;
    const double c12 = (c2 * std::pow(c5, 2)) / c8 + c11;
    const double c13 = -2. * c7;
    const double c14 = (c13 / c1 - (-2. * be * c6) / c1) / c3 - (c9 * c5) / c1;
    const double c15 = (c10 - 2. * be * c12) / c3 - (c14 * c5) / c1;
    const double c16 = ae * xAB;
    const double c17 = 2. * c8;
    const double c18 = (-2. * c6) / c17;
    const double c19 = c18 - (c12 * c5) / c1;
    const double c20 = ae * yAB;
    const double c21 = c2 * c20;
    const double c22 = ae * zAB;
    const double c23 = c2 * c22;
    const double c24 = (2. * ae * c2) / c3;
    const double c25 = (c16 * c13) / c8 + c24;
    const double c26 = be * yAB;
    const double c27 = c2 * c26;
    const double c28 = (-2. * c27) / c17;
    const double c29 = (c2 * std::pow(c26, 2)) / c8 + c11;
    const double c30 = c28 - (c29 * c26) / c1;
    const double c31 = (c30 * c20) / c1 + (3. * c29) / c3;
    const double c32 = be * zAB;
    const double c33 = c2 * c32;
    const double c34 = (-2. * c33) / c17;
    const double c35 = (c2 * std::pow(c32, 2)) / c8 + c11;
    const double c36 = c34 - (c35 * c32) / c1;
    const double c37 = (c36 * c22) / c1 + (3. * c35) / c3;
    const double c38 = (c14 * c16) / c1 + (c10 + 2. * ae * c12) / c3;
    const double c39 = c11 - (c20 * c27) / c8;
    const double c40 = c11 - (c22 * c33) / c8;
    const double c41 = (c29 * c20) / c1 + c28;
    const double c42 = (c9 * c16) / c1 + (-4. * c7) / c17;
    const double c43 = (c35 * c22) / c1 + c34;
    const double gx300100 =
        (((c15 * c16) / c1 + (3. * c14 + 2. * ae * c19) / c3) * Pi) / c1;
    const double gx300010 = (c2 * c15 * c21) / c1;
    const double gx300001 = (c15 * c2 * c23) / c1;
    const double gx030100 = c25 * c30 * c2;
    const double gx030010 = (c2 * c31 * c13) / c1;
    const double gx030001 = (c30 * c13 * c23) / c8;
    const double gx003100 = c25 * c2 * c36;
    const double gx003010 = (c36 * -2. * c7 * c21) / c8;
    const double gx003001 = (c37 * c2 * c13) / c1;
    const double gx210100 = -(c2 * c38 * c27) / c1;
    const double gx210010 = c14 * c39 * c2;
    const double gx210001 = (-(c23 * c14 * c27) / c1) / c1;
    const double gx201100 = -(c38 * c2 * c33) / c1;
    const double gx201010 = (-(c14 * c21 * c33) / c1) / c1;
    const double gx201001 = c14 * c2 * c40;
    const double gx021100 = -(c25 * c29 * c33) / c1;
    const double gx021010 = (-(c41 * c13 * c33) / c1) / c1;
    const double gx021001 = (c40 * c29 * c13) / c1;
    const double gx120100 = c42 * c29 * c2;
    const double gx120010 = c9 * c41 * c2;
    const double gx120001 = (c9 * c29 * c23) / c1;
    const double gx102100 = c42 * c2 * c35;
    const double gx102010 = (c35 * c9 * c21) / c1;
    const double gx102001 = c9 * c2 * c43;
    const double gx012100 = -(c35 * c25 * c27) / c1;
    const double gx012010 = (c35 * c39 * c13) / c1;
    const double gx012001 = (-(c43 * -2. * c7 * c27) / c1) / c1;
    const double gx111100 = (c42 * c27 * c33) / c8;
    const double gx111010 = -(c9 * c39 * c33) / c1;
    const double gx111001 = -(c40 * c9 * c27) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx210100 - std::sqrt(0.625) * gx030100);
    gx[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(5.625) * gx210010 - std::sqrt(0.625) * gx030010);
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(5.625) * gx210001 - std::sqrt(0.625) * gx030001);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gx111100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx111010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(15.0) * gx111001;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gx012100 -
              (std::sqrt(0.375) * gx210100 + std::sqrt(0.375) * gx030100));
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gx012010 -
              (std::sqrt(0.375) * gx210010 + std::sqrt(0.375) * gx030010));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx012001 -
              (std::sqrt(0.375) * gx210001 + std::sqrt(0.375) * gx030001));
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gx003100 - 1.5 * gx201100 - 1.5 * gx021100);
    gx[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (gx003010 - 1.5 * gx201010 - 1.5 * gx021010);
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (gx003001 - 1.5 * gx201001 - 1.5 * gx021001);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gx102100 -
              (std::sqrt(0.375) * gx120100 + std::sqrt(0.375) * gx300100));
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gx102010 -
              (std::sqrt(0.375) * gx120010 + std::sqrt(0.375) * gx300010));
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx102001 -
              (std::sqrt(0.375) * gx120001 + std::sqrt(0.375) * gx300001));
    gx[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.75) * gx201100 - std::sqrt(3.75) * gx021100);
    gx[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.75) * gx201010 - std::sqrt(3.75) * gx021010);
    gx[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.75) * gx201001 - std::sqrt(3.75) * gx021001);
    gx[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.625) * gx300100 - std::sqrt(5.625) * gx120100);
    gx[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(0.625) * gx300010 - std::sqrt(5.625) * gx120010);
    gx[(Ai + 6) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.625) * gx300001 - std::sqrt(5.625) * gx120001);
    const double c44 = (c19 * c16) / c1 + (3. * c12) / c3;
    const double c45 = ae * c27;
    const double c46 = -2. * c45;
    const double c47 = (c20 * c46) / c8 + c24;
    const double c48 = c4 - (-2. * c45 * c26) / c8;
    const double c49 = 2. * c48;
    const double c50 =
        (c46 / c1 - (-2. * be * c27) / c1) / c3 - (c48 * c26) / c1;
    const double c51 = (c49 - 2. * be * c29) / c3 - (c50 * c26) / c1;
    const double c52 = c2 * c16;
    const double c53 = (c12 * c16) / c1 + c18;
    const double c54 = (c48 * c20) / c1 + (-4. * c45) / c17;
    const double c55 = (c50 * c20) / c1 + (c49 + 2. * ae * c29) / c3;
    const double c56 = c11 - (c16 * c6) / c8;
    const double gy300100 = (c2 * c44 * c46) / c1;
    const double gy300010 = c19 * c47 * c2;
    const double gy300001 = (c19 * c46 * c23) / c8;
    const double gy030100 = (c2 * c51 * c52) / c1;
    const double gy030010 =
        (((c51 * c20) / c1 + (3. * c50 + 2. * ae * c30) / c3) * Pi) / c1;
    const double gy030001 = (c2 * c51 * c23) / c1;
    const double gy003100 = (c36 * c52 * c46) / c8;
    const double gy003010 = c2 * c47 * c36;
    const double gy003001 = (c37 * c2 * c46) / c1;
    const double gy210100 = c53 * c48 * c2;
    const double gy210010 = c12 * c54 * c2;
    const double gy210001 = (c12 * c48 * c23) / c1;
    const double gy201100 = (-(c53 * c46 * c33) / c1) / c1;
    const double gy201010 = -(c12 * c47 * c33) / c1;
    const double gy201001 = (c40 * c12 * c46) / c1;
    const double gy021100 = (-(c50 * c52 * c33) / c1) / c1;
    const double gy021010 = -(c2 * c55 * c33) / c1;
    const double gy021001 = c2 * c50 * c40;
    const double gy120100 = c56 * c50 * c2;
    const double gy120010 = -(c2 * c55 * c6) / c1;
    const double gy120001 = (-(c23 * c50 * c6) / c1) / c1;
    const double gy102100 = (c35 * c56 * c46) / c1;
    const double gy102010 = -(c35 * c47 * c6) / c1;
    const double gy102001 = (-(c43 * -2. * c45 * c6) / c1) / c1;
    const double gy012100 = (c35 * c48 * c52) / c1;
    const double gy012010 = c2 * c54 * c35;
    const double gy012001 = c2 * c48 * c43;
    const double gy111100 = -(c56 * c48 * c33) / c1;
    const double gy111010 = (c54 * c6 * c33) / c8;
    const double gy111001 = -(c40 * c48 * c6) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy210100 - std::sqrt(0.625) * gy030100);
    gy[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(5.625) * gy210010 - std::sqrt(0.625) * gy030010);
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(5.625) * gy210001 - std::sqrt(0.625) * gy030001);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gy111100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy111010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(15.0) * gy111001;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gy012100 -
              (std::sqrt(0.375) * gy210100 + std::sqrt(0.375) * gy030100));
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gy012010 -
              (std::sqrt(0.375) * gy210010 + std::sqrt(0.375) * gy030010));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy012001 -
              (std::sqrt(0.375) * gy210001 + std::sqrt(0.375) * gy030001));
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gy003100 - 1.5 * gy201100 - 1.5 * gy021100);
    gy[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (gy003010 - 1.5 * gy201010 - 1.5 * gy021010);
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (gy003001 - 1.5 * gy201001 - 1.5 * gy021001);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gy102100 -
              (std::sqrt(0.375) * gy120100 + std::sqrt(0.375) * gy300100));
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gy102010 -
              (std::sqrt(0.375) * gy120010 + std::sqrt(0.375) * gy300010));
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy102001 -
              (std::sqrt(0.375) * gy120001 + std::sqrt(0.375) * gy300001));
    gy[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.75) * gy201100 - std::sqrt(3.75) * gy021100);
    gy[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.75) * gy201010 - std::sqrt(3.75) * gy021010);
    gy[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.75) * gy201001 - std::sqrt(3.75) * gy021001);
    gy[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.625) * gy300100 - std::sqrt(5.625) * gy120100);
    gy[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(0.625) * gy300010 - std::sqrt(5.625) * gy120010);
    gy[(Ai + 6) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.625) * gy300001 - std::sqrt(5.625) * gy120001);
    const double c57 = ae * c33;
    const double c58 = -2. * c57;
    const double c59 = (c22 * c58) / c8 + c24;
    const double c60 = c4 - (-2. * c57 * c32) / c8;
    const double c61 = 2. * c60;
    const double c62 =
        (c58 / c1 - (-2. * be * c33) / c1) / c3 - (c60 * c32) / c1;
    const double c63 = (c61 - 2. * be * c35) / c3 - (c62 * c32) / c1;
    const double c64 = (c60 * c22) / c1 + (-4. * c57) / c17;
    const double c65 = (c62 * c22) / c1 + (c61 + 2. * ae * c35) / c3;
    const double gz300100 = (c44 * c2 * c58) / c1;
    const double gz300010 = (c19 * c21 * c58) / c8;
    const double gz300001 = c19 * c2 * c59;
    const double gz030100 = (c30 * c52 * c58) / c8;
    const double gz030010 = (c2 * c31 * c58) / c1;
    const double gz030001 = c2 * c30 * c59;
    const double gz003100 = (c63 * c16 * Pi) / c8;
    const double gz003010 = (c63 * c20 * Pi) / c8;
    const double gz003001 =
        (((c63 * c22) / c1 + (3. * c62 + 2. * ae * c36) / c3) * Pi) / c1;
    const double gz210100 = (-(-2. * c57 * c53 * c27) / c1) / c1;
    const double gz210010 = (c12 * c39 * c58) / c1;
    const double gz210001 = -(c59 * c12 * c27) / c1;
    const double gz201100 = c53 * c2 * c60;
    const double gz201010 = (c60 * c12 * c21) / c1;
    const double gz201001 = c12 * c2 * c64;
    const double gz021100 = (c60 * c29 * c52) / c1;
    const double gz021010 = c2 * c41 * c60;
    const double gz021001 = c2 * c29 * c64;
    const double gz120100 = (c56 * c29 * c58) / c1;
    const double gz120010 = (-(-2. * c57 * c41 * c6) / c1) / c1;
    const double gz120001 = -(c59 * c29 * c6) / c1;
    const double gz102100 = c56 * c2 * c62;
    const double gz102010 = (-(c62 * c21 * c6) / c1) / c1;
    const double gz102001 = -(c65 * c5 * Pi) / c8;
    const double gz012100 = (-(c62 * c52 * c27) / c1) / c1;
    const double gz012010 = c2 * c39 * c62;
    const double gz012001 = -(c65 * c26 * Pi) / c8;
    const double gz111100 = -(c60 * c56 * c27) / c1;
    const double gz111010 = -(c60 * c39 * c6) / c1;
    const double gz111001 = (c64 * c6 * c27) / c8;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz210100 - std::sqrt(0.625) * gz030100);
    gz[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(5.625) * gz210010 - std::sqrt(0.625) * gz030010);
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(5.625) * gz210001 - std::sqrt(0.625) * gz030001);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gz111100;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz111010;
    gz[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(15.0) * gz111001;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gz012100 -
              (std::sqrt(0.375) * gz210100 + std::sqrt(0.375) * gz030100));
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gz012010 -
              (std::sqrt(0.375) * gz210010 + std::sqrt(0.375) * gz030010));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz012001 -
              (std::sqrt(0.375) * gz210001 + std::sqrt(0.375) * gz030001));
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gz003100 - 1.5 * gz201100 - 1.5 * gz021100);
    gz[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (gz003010 - 1.5 * gz201010 - 1.5 * gz021010);
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (gz003001 - 1.5 * gz201001 - 1.5 * gz021001);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gz102100 -
              (std::sqrt(0.375) * gz120100 + std::sqrt(0.375) * gz300100));
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gz102010 -
              (std::sqrt(0.375) * gz120010 + std::sqrt(0.375) * gz300010));
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz102001 -
              (std::sqrt(0.375) * gz120001 + std::sqrt(0.375) * gz300001));
    gz[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.75) * gz201100 - std::sqrt(3.75) * gz021100);
    gz[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.75) * gz201010 - std::sqrt(3.75) * gz021010);
    gz[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.75) * gz201001 - std::sqrt(3.75) * gz021001);
    gz[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.625) * gz300100 - std::sqrt(5.625) * gz120100);
    gz[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(0.625) * gz300010 - std::sqrt(5.625) * gz120010);
    gz[(Ai + 6) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.625) * gz300001 - std::sqrt(5.625) * gz120001);
}
