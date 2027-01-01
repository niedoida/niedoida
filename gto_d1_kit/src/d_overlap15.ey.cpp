/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_33(double ae,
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
    const double c20 = (c15 * c16) / c1 + (3. * c14 + 2. * ae * c19) / c3;
    const double c21 = (c14 * c16) / c1 + (c10 + 2. * ae * c12) / c3;
    const double c22 = (c19 * c16) / c1 + (3. * c12) / c3;
    const double c23 = (c20 * c16) / c1 + (3. * c21 + c15 + 2. * ae * c22) / c3;
    const double c24 = (c9 * c16) / c1 + (-4. * c7) / c17;
    const double c25 = 2. * c24;
    const double c26 = (c12 * c16) / c1 + c18;
    const double c27 = (c21 * c16) / c1 + (c25 + c14 + 2. * ae * c26) / c3;
    const double c28 = (c22 * c16) / c1 + (3. * c26 + c19) / c3;
    const double c29 = ae * yAB;
    const double c30 = (c2 * std::pow(c29, 2)) / c8 + c11;
    const double c31 = c2 * c29;
    const double c32 = (c30 * c29) / c1 + (2. * c31) / c17;
    const double c33 = ae * zAB;
    const double c34 = (c2 * std::pow(c33, 2)) / c8 + c11;
    const double c35 = c2 * c33;
    const double c36 = (c34 * c33) / c1 + (2. * c35) / c17;
    const double c37 = (2. * ae * c2) / c3;
    const double c38 = (c16 * c13) / c8 + c37;
    const double c39 = c2 * c16;
    const double c40 = (c38 * c16) / c1 + (c13 + 2. * ae * c39) / c17;
    const double c41 = (c2 * std::pow(c16, 2)) / c8 + c11;
    const double c42 = (c40 * c16) / c1 + (2. * c38 + 2. * ae * c41) / c3;
    const double c43 = be * yAB;
    const double c44 = c2 * c43;
    const double c45 = (-2. * c44) / c17;
    const double c46 = (c2 * std::pow(c43, 2)) / c8 + c11;
    const double c47 = c45 - (c46 * c43) / c1;
    const double c48 = (c47 * c29) / c1 + (3. * c46) / c3;
    const double c49 = (c46 * c29) / c1 + c45;
    const double c50 = (c48 * c29) / c1 + (3. * c49 + c47) / c3;
    const double c51 = c11 - (c29 * c44) / c8;
    const double c52 = 2. * c51;
    const double c53 = (c49 * c29) / c1 + (c52 + c46) / c3;
    const double c54 = (c50 * c29) / c1 + (3. * c53 + 2. * c48) / c3;
    const double c55 = be * zAB;
    const double c56 = c2 * c55;
    const double c57 = (-2. * c56) / c17;
    const double c58 = (c2 * std::pow(c55, 2)) / c8 + c11;
    const double c59 = c57 - (c58 * c55) / c1;
    const double c60 = (c59 * c33) / c1 + (3. * c58) / c3;
    const double c61 = (c58 * c33) / c1 + c57;
    const double c62 = (c60 * c33) / c1 + (3. * c61 + c59) / c3;
    const double c63 = c11 - (c33 * c56) / c8;
    const double c64 = 2. * c63;
    const double c65 = (c61 * c33) / c1 + (c64 + c58) / c3;
    const double c66 = (c62 * c33) / c1 + (3. * c65 + 2. * c60) / c3;
    const double c67 = c11 - (c16 * c6) / c8;
    const double c68 = (c24 * c16) / c1 + (c38 + c9 + 2. * ae * c67) / c3;
    const double c69 = 2. * c67;
    const double c70 = (c26 * c16) / c1 + (c69 + c12) / c3;
    const double c71 =
        (c27 * c16) / c1 + (2. * c68 + 2. * c21 + 2. * ae * c70) / c3;
    const double c72 = (c51 * c29) / c1 + (c31 / c1 - c44 / c1) / c3;
    const double c73 = (c72 * c29) / c1 + (c30 + c52) / c3;
    const double c74 = (c63 * c33) / c1 + (c35 / c1 - c56 / c1) / c3;
    const double c75 = (c74 * c33) / c1 + (c34 + c64) / c3;
    const double c76 = (c53 * c29) / c1 + (2. * c72 + 2. * c49) / c3;
    const double c77 = (c67 * c16) / c1 + (c39 / c1 - c6 / c1) / c3;
    const double c78 = (c68 * c16) / c1 + (c40 + c25 + 2. * ae * c77) / c3;
    const double c79 = (c65 * c33) / c1 + (2. * c74 + 2. * c61) / c3;
    const double gx300300 =
        (((c23 * c16) / c1 + (3. * c27 + 2. * c20 + 2. * ae * c28) / c3) * Pi) /
        c1;
    const double gx300030 = c15 * c32 * c2;
    const double gx300003 = c15 * c2 * c36;
    const double gx300210 = (c2 * c23 * c31) / c1;
    const double gx300201 = (c23 * c2 * c35) / c1;
    const double gx300021 = (c15 * c30 * c35) / c1;
    const double gx300120 = c20 * c30 * c2;
    const double gx300102 = c20 * c2 * c34;
    const double gx300012 = (c34 * c15 * c31) / c1;
    const double gx300111 = (c20 * c31 * c35) / c8;
    const double gx030300 = c42 * c47 * c2;
    const double gx030030 = (c2 * c54 * c13) / c1;
    const double gx030003 = (c36 * c47 * c13) / c1;
    const double gx030210 = c40 * c48 * c2;
    const double gx030201 = (c40 * c47 * c35) / c1;
    const double gx030021 = (c50 * c13 * c35) / c8;
    const double gx030120 = c38 * c50 * c2;
    const double gx030102 = c38 * c47 * c34;
    const double gx030012 = (c34 * c48 * c13) / c1;
    const double gx030111 = (c38 * c48 * c35) / c1;
    const double gx003300 = c42 * c2 * c59;
    const double gx003030 = (c59 * c32 * c13) / c1;
    const double gx003003 = (c66 * c2 * c13) / c1;
    const double gx003210 = (c59 * c40 * c31) / c1;
    const double gx003201 = c40 * c2 * c60;
    const double gx003021 = (c60 * c30 * c13) / c1;
    const double gx003120 = c38 * c30 * c59;
    const double gx003102 = c38 * c2 * c62;
    const double gx003012 = (c62 * -2. * c7 * c31) / c8;
    const double gx003111 = (c60 * c38 * c31) / c1;
    const double gx210300 = -(c2 * c71 * c44) / c1;
    const double gx210030 = c14 * c73 * c2;
    const double gx210003 = -(c36 * c14 * c44) / c1;
    const double gx210210 = c27 * c51 * c2;
    const double gx210201 = (-(c35 * c27 * c44) / c1) / c1;
    const double gx210021 = (c14 * c72 * c35) / c1;
    const double gx210120 = c21 * c72 * c2;
    const double gx210102 = -(c34 * c21 * c44) / c1;
    const double gx210012 = c14 * c51 * c34;
    const double gx210111 = (c21 * c51 * c35) / c1;
    const double gx201300 = -(c71 * c2 * c56) / c1;
    const double gx201030 = -(c14 * c32 * c56) / c1;
    const double gx201003 = c14 * c2 * c75;
    const double gx201210 = (-(c27 * c31 * c56) / c1) / c1;
    const double gx201201 = c27 * c2 * c63;
    const double gx201021 = c14 * c30 * c63;
    const double gx201120 = -(c21 * c30 * c56) / c1;
    const double gx201102 = c21 * c2 * c74;
    const double gx201012 = (c74 * c14 * c31) / c1;
    const double gx201111 = (c63 * c21 * c31) / c1;
    const double gx021300 = -(c42 * c46 * c56) / c1;
    const double gx021030 = (-(c76 * c13 * c56) / c1) / c1;
    const double gx021003 = (c75 * c46 * c13) / c1;
    const double gx021210 = -(c40 * c49 * c56) / c1;
    const double gx021201 = c40 * c46 * c63;
    const double gx021021 = (c63 * c53 * c13) / c1;
    const double gx021120 = -(c38 * c53 * c56) / c1;
    const double gx021102 = c38 * c46 * c74;
    const double gx021012 = (c74 * c49 * c13) / c1;
    const double gx021111 = c38 * c49 * c63;
    const double gx120300 = c78 * c46 * c2;
    const double gx120030 = c9 * c76 * c2;
    const double gx120003 = c9 * c46 * c36;
    const double gx120210 = c68 * c49 * c2;
    const double gx120201 = (c68 * c46 * c35) / c1;
    const double gx120021 = (c9 * c53 * c35) / c1;
    const double gx120120 = c24 * c53 * c2;
    const double gx120102 = c24 * c46 * c34;
    const double gx120012 = c9 * c49 * c34;
    const double gx120111 = (c24 * c49 * c35) / c1;
    const double gx102300 = c78 * c2 * c58;
    const double gx102030 = c9 * c32 * c58;
    const double gx102003 = c9 * c2 * c79;
    const double gx102210 = (c58 * c68 * c31) / c1;
    const double gx102201 = c68 * c2 * c61;
    const double gx102021 = c9 * c30 * c61;
    const double gx102120 = c24 * c30 * c58;
    const double gx102102 = c24 * c2 * c65;
    const double gx102012 = (c65 * c9 * c31) / c1;
    const double gx102111 = (c61 * c24 * c31) / c1;
    const double gx012300 = -(c58 * c42 * c44) / c1;
    const double gx012030 = (c58 * c73 * c13) / c1;
    const double gx012003 = (-(c79 * -2. * c7 * c44) / c1) / c1;
    const double gx012210 = c40 * c51 * c58;
    const double gx012201 = -(c61 * c40 * c44) / c1;
    const double gx012021 = (c61 * c72 * c13) / c1;
    const double gx012120 = c38 * c72 * c58;
    const double gx012102 = -(c65 * c38 * c44) / c1;
    const double gx012012 = (c65 * c51 * c13) / c1;
    const double gx012111 = c38 * c51 * c61;
    const double gx111300 = (c78 * c44 * c56) / c8;
    const double gx111030 = -(c9 * c73 * c56) / c1;
    const double gx111003 = -(c75 * c9 * c44) / c1;
    const double gx111210 = -(c68 * c51 * c56) / c1;
    const double gx111201 = -(c63 * c68 * c44) / c1;
    const double gx111021 = c9 * c72 * c63;
    const double gx111120 = -(c24 * c72 * c56) / c1;
    const double gx111102 = -(c74 * c24 * c44) / c1;
    const double gx111012 = c9 * c51 * c74;
    const double gx111111 = c24 * c51 * c63;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.390625) * gx030030 - std::sqrt(3.515625) * gx030210 -
              std::sqrt(3.515625) * gx210030 + std::sqrt(31.640625) * gx210210);
    gx[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(84.375) * gx210111 - std::sqrt(9.375) * gx030111);
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.234375) * gx030030 + std::sqrt(0.234375) * gx030210 -
              std::sqrt(3.75) * gx030012 - std::sqrt(2.109375) * gx210030 -
              std::sqrt(2.109375) * gx210210 + std::sqrt(33.75) * gx210012);
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(1.40625) * gx030201 - std::sqrt(0.625) * gx030003 +
              std::sqrt(1.40625) * gx030021 + std::sqrt(5.625) * gx210003 -
              std::sqrt(12.65625) * gx210201 - std::sqrt(12.65625) * gx210021);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.234375) * gx030300 + std::sqrt(0.234375) * gx030120 -
              std::sqrt(3.75) * gx030102 - std::sqrt(2.109375) * gx210300 -
              std::sqrt(2.109375) * gx210120 + std::sqrt(33.75) * gx210102);
    gx[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(2.34375) * gx030021 - std::sqrt(2.34375) * gx030201 +
              std::sqrt(21.09375) * gx210201 - std::sqrt(21.09375) * gx210021);
    gx[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(3.515625) * gx030120 - std::sqrt(0.390625) * gx030300 +
              std::sqrt(3.515625) * gx210300 - std::sqrt(31.640625) * gx210120);
    gx[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(84.375) * gx111210 - std::sqrt(9.375) * gx111030);
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(225.) * gx111111;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(90.) * gx111012 -
              (std::sqrt(5.625) * gx111210 + std::sqrt(5.625) * gx111030));
    gx[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(15.0) * gx111003 - std::sqrt(33.75) * gx111201 -
              std::sqrt(33.75) * gx111021);
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(90.) * gx111102 -
              (std::sqrt(5.625) * gx111120 + std::sqrt(5.625) * gx111300));
    gx[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(56.25) * gx111201 - std::sqrt(56.25) * gx111021);
    gx[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(9.375) * gx111300 - std::sqrt(84.375) * gx111120);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.234375) * gx030030 - std::sqrt(2.109375) * gx030210 +
              std::sqrt(0.234375) * gx210030 - std::sqrt(2.109375) * gx210210 -
              std::sqrt(3.75) * gx012030 + std::sqrt(33.75) * gx012210);
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gx012111 -
              (std::sqrt(5.625) * gx210111 + std::sqrt(5.625) * gx030111));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.140625) * gx030030 + std::sqrt(0.140625) * gx030210 -
              std::sqrt(2.25) * gx030012 + std::sqrt(0.140625) * gx210030 +
              std::sqrt(0.140625) * gx210210 - std::sqrt(2.25) * gx210012 -
              std::sqrt(2.25) * gx012030 - std::sqrt(2.25) * gx012210 +
              std::sqrt(36.) * gx012012);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.84375) * gx030201 - std::sqrt(0.375) * gx030003 +
              std::sqrt(0.84375) * gx030021 - std::sqrt(0.375) * gx210003 +
              std::sqrt(0.84375) * gx210201 + std::sqrt(0.84375) * gx210021 +
              std::sqrt(6.0) * gx012003 - std::sqrt(13.5) * gx012201 -
              std::sqrt(13.5) * gx012021);
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.140625) * gx030300 + std::sqrt(0.140625) * gx030120 -
              std::sqrt(2.25) * gx030102 + std::sqrt(0.140625) * gx210300 +
              std::sqrt(0.140625) * gx210120 - std::sqrt(2.25) * gx210102 -
              std::sqrt(2.25) * gx012300 - std::sqrt(2.25) * gx012120 +
              std::sqrt(36.) * gx012102);
    gx[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(1.40625) * gx030021 - std::sqrt(1.40625) * gx030201 -
              std::sqrt(1.40625) * gx210201 + std::sqrt(1.40625) * gx210021 +
              std::sqrt(22.5) * gx012201 - std::sqrt(22.5) * gx012021);
    gx[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(2.109375) * gx030120 - std::sqrt(0.234375) * gx030300 -
              std::sqrt(0.234375) * gx210300 + std::sqrt(2.109375) * gx210120 +
              std::sqrt(3.75) * gx012300 - std::sqrt(33.75) * gx012120);
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx003210 - std::sqrt(0.625) * gx003030 +
              std::sqrt(1.40625) * gx201030 - std::sqrt(12.65625) * gx201210 +
              std::sqrt(1.40625) * gx021030 - std::sqrt(12.65625) * gx021210);
    gx[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gx003111 - std::sqrt(33.75) * gx201111 -
              std::sqrt(33.75) * gx021111);
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx003012 -
              (std::sqrt(0.375) * gx003210 + std::sqrt(0.375) * gx003030) +
              std::sqrt(0.84375) * gx201030 + std::sqrt(0.84375) * gx201210 -
              std::sqrt(13.5) * gx201012 + std::sqrt(0.84375) * gx021030 +
              std::sqrt(0.84375) * gx021210 - std::sqrt(13.5) * gx021012);
    gx[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (gx003003 - 1.5 * gx003201 - 1.5 * gx003021 - 1.5 * gx201003 +
              2.25 * gx201201 + 2.25 * gx201021 - 1.5 * gx021003 +
              2.25 * gx021201 + 2.25 * gx021021);
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx003102 -
              (std::sqrt(0.375) * gx003120 + std::sqrt(0.375) * gx003300) +
              std::sqrt(0.84375) * gx201300 + std::sqrt(0.84375) * gx201120 -
              std::sqrt(13.5) * gx201102 + std::sqrt(0.84375) * gx021300 +
              std::sqrt(0.84375) * gx021120 - std::sqrt(13.5) * gx021102);
    gx[(Ai + 3) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gx003201 - std::sqrt(3.75) * gx003021 -
              std::sqrt(8.4375) * gx201201 + std::sqrt(8.4375) * gx201021 -
              std::sqrt(8.4375) * gx021201 + std::sqrt(8.4375) * gx021021);
    gx[(Ai + 3) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gx003300 - std::sqrt(5.625) * gx003120 -
              std::sqrt(1.40625) * gx201300 + std::sqrt(12.65625) * gx201120 -
              std::sqrt(1.40625) * gx021300 + std::sqrt(12.65625) * gx021120);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.234375) * gx300030 - std::sqrt(2.109375) * gx300210 +
              std::sqrt(0.234375) * gx120030 - std::sqrt(2.109375) * gx120210 -
              std::sqrt(3.75) * gx102030 + std::sqrt(33.75) * gx102210);
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gx102111 -
              (std::sqrt(5.625) * gx120111 + std::sqrt(5.625) * gx300111));
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.140625) * gx300030 + std::sqrt(0.140625) * gx300210 -
              std::sqrt(2.25) * gx300012 + std::sqrt(0.140625) * gx120030 +
              std::sqrt(0.140625) * gx120210 - std::sqrt(2.25) * gx120012 -
              std::sqrt(2.25) * gx102030 - std::sqrt(2.25) * gx102210 +
              std::sqrt(36.) * gx102012);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.84375) * gx300201 - std::sqrt(0.375) * gx300003 +
              std::sqrt(0.84375) * gx300021 - std::sqrt(0.375) * gx120003 +
              std::sqrt(0.84375) * gx120201 + std::sqrt(0.84375) * gx120021 +
              std::sqrt(6.0) * gx102003 - std::sqrt(13.5) * gx102201 -
              std::sqrt(13.5) * gx102021);
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.140625) * gx300300 + std::sqrt(0.140625) * gx300120 -
              std::sqrt(2.25) * gx300102 + std::sqrt(0.140625) * gx120300 +
              std::sqrt(0.140625) * gx120120 - std::sqrt(2.25) * gx120102 -
              std::sqrt(2.25) * gx102300 - std::sqrt(2.25) * gx102120 +
              std::sqrt(36.) * gx102102);
    gx[(Ai + 4) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(1.40625) * gx300021 - std::sqrt(1.40625) * gx300201 -
              std::sqrt(1.40625) * gx120201 + std::sqrt(1.40625) * gx120021 +
              std::sqrt(22.5) * gx102201 - std::sqrt(22.5) * gx102021);
    gx[(Ai + 4) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(2.109375) * gx300120 - std::sqrt(0.234375) * gx300300 -
              std::sqrt(0.234375) * gx120300 + std::sqrt(2.109375) * gx120120 +
              std::sqrt(3.75) * gx102300 - std::sqrt(33.75) * gx102120);
    gx[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(21.09375) * gx201210 - std::sqrt(2.34375) * gx201030 +
              std::sqrt(2.34375) * gx021030 - std::sqrt(21.09375) * gx021210);
    gx[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(56.25) * gx201111 - std::sqrt(56.25) * gx021111);
    gx[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(22.5) * gx201012 -
              (std::sqrt(1.40625) * gx201210 + std::sqrt(1.40625) * gx201030) +
              std::sqrt(1.40625) * gx021030 + std::sqrt(1.40625) * gx021210 -
              std::sqrt(22.5) * gx021012);
    gx[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.75) * gx201003 - std::sqrt(8.4375) * gx201201 -
              std::sqrt(8.4375) * gx201021 - std::sqrt(3.75) * gx021003 +
              std::sqrt(8.4375) * gx021201 + std::sqrt(8.4375) * gx021021);
    gx[(Ai + 5) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(22.5) * gx201102 -
              (std::sqrt(1.40625) * gx201120 + std::sqrt(1.40625) * gx201300) +
              std::sqrt(1.40625) * gx021300 + std::sqrt(1.40625) * gx021120 -
              std::sqrt(22.5) * gx021102);
    gx[(Ai + 5) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(14.0625) * gx201201 - std::sqrt(14.0625) * gx201021 -
              std::sqrt(14.0625) * gx021201 + std::sqrt(14.0625) * gx021021);
    gx[(Ai + 5) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(2.34375) * gx201300 - std::sqrt(21.09375) * gx201120 -
              std::sqrt(2.34375) * gx021300 + std::sqrt(21.09375) * gx021120);
    gx[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.515625) * gx300210 - std::sqrt(0.390625) * gx300030 +
              std::sqrt(3.515625) * gx120030 - std::sqrt(31.640625) * gx120210);
    gx[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(9.375) * gx300111 - std::sqrt(84.375) * gx120111);
    gx[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(3.75) * gx300012 -
         (std::sqrt(0.234375) * gx300210 + std::sqrt(0.234375) * gx300030) +
         std::sqrt(2.109375) * gx120030 + std::sqrt(2.109375) * gx120210 -
         std::sqrt(33.75) * gx120012);
    gx[(Ai + 6) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.625) * gx300003 - std::sqrt(1.40625) * gx300201 -
              std::sqrt(1.40625) * gx300021 - std::sqrt(5.625) * gx120003 +
              std::sqrt(12.65625) * gx120201 + std::sqrt(12.65625) * gx120021);
    gx[(Ai + 6) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(3.75) * gx300102 -
         (std::sqrt(0.234375) * gx300120 + std::sqrt(0.234375) * gx300300) +
         std::sqrt(2.109375) * gx120300 + std::sqrt(2.109375) * gx120120 -
         std::sqrt(33.75) * gx120102);
    gx[(Ai + 6) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(2.34375) * gx300201 - std::sqrt(2.34375) * gx300021 -
              std::sqrt(21.09375) * gx120201 + std::sqrt(21.09375) * gx120021);
    gx[(Ai + 6) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.390625) * gx300300 - std::sqrt(3.515625) * gx300120 -
              std::sqrt(3.515625) * gx120300 + std::sqrt(31.640625) * gx120120);
    const double c80 = (c28 * c16) / c1 + (3. * c70 + 2. * c22) / c3;
    const double c81 = ae * c44;
    const double c82 = -2. * c81;
    const double c83 = (c29 * c82) / c8 + c37;
    const double c84 = (c83 * c29) / c1 + (c82 + 2. * ae * c31) / c17;
    const double c85 = (c84 * c29) / c1 + (2. * c83 + 2. * ae * c30) / c3;
    const double c86 = (c41 * c16) / c1 + (2. * c39) / c17;
    const double c87 = c4 - (-2. * c81 * c43) / c8;
    const double c88 = 2. * c87;
    const double c89 =
        (c82 / c1 - (-2. * be * c44) / c1) / c3 - (c87 * c43) / c1;
    const double c90 = (c88 - 2. * be * c46) / c3 - (c89 * c43) / c1;
    const double c91 = (c90 * c29) / c1 + (3. * c89 + 2. * ae * c47) / c3;
    const double c92 = (c89 * c29) / c1 + (c88 + 2. * ae * c46) / c3;
    const double c93 = (c91 * c29) / c1 + (3. * c92 + c90 + 2. * ae * c48) / c3;
    const double c94 = (c87 * c29) / c1 + (-4. * c81) / c17;
    const double c95 = 2. * c94;
    const double c96 = (c92 * c29) / c1 + (c95 + c89 + 2. * ae * c49) / c3;
    const double c97 = (c70 * c16) / c1 + (2. * c77 + 2. * c26) / c3;
    const double c98 = (c94 * c29) / c1 + (c83 + c87 + 2. * ae * c51) / c3;
    const double c99 = (c98 * c29) / c1 + (c84 + c95 + 2. * ae * c72) / c3;
    const double c100 =
        (c96 * c29) / c1 + (2. * c98 + 2. * c92 + 2. * ae * c53) / c3;
    const double c101 = (c77 * c16) / c1 + (c41 + c69) / c3;
    const double gy300300 = (c2 * c80 * c82) / c1;
    const double gy300030 = c19 * c85 * c2;
    const double gy300003 = (c36 * c19 * c82) / c1;
    const double gy300210 = c28 * c83 * c2;
    const double gy300201 = (c28 * c82 * c35) / c8;
    const double gy300021 = (c19 * c84 * c35) / c1;
    const double gy300120 = c22 * c84 * c2;
    const double gy300102 = (c34 * c22 * c82) / c1;
    const double gy300012 = c19 * c83 * c34;
    const double gy300111 = (c22 * c83 * c35) / c1;
    const double gy030300 = c86 * c90 * c2;
    const double gy030030 =
        (((c93 * c29) / c1 + (3. * c96 + 2. * c91 + 2. * ae * c50) / c3) * Pi) /
        c1;
    const double gy030003 = c2 * c90 * c36;
    const double gy030210 = c41 * c91 * c2;
    const double gy030201 = (c41 * c90 * c35) / c1;
    const double gy030021 = (c2 * c93 * c35) / c1;
    const double gy030120 = (c2 * c93 * c39) / c1;
    const double gy030102 = (c34 * c90 * c39) / c1;
    const double gy030012 = c2 * c91 * c34;
    const double gy030111 = (c91 * c39 * c35) / c8;
    const double gy003300 = (c59 * c86 * c82) / c1;
    const double gy003030 = c2 * c85 * c59;
    const double gy003003 = (c66 * c2 * c82) / c1;
    const double gy003210 = c41 * c83 * c59;
    const double gy003201 = (c60 * c41 * c82) / c1;
    const double gy003021 = c2 * c84 * c60;
    const double gy003120 = (c59 * c84 * c39) / c1;
    const double gy003102 = (c62 * c39 * c82) / c8;
    const double gy003012 = c2 * c83 * c62;
    const double gy003111 = (c60 * c83 * c39) / c1;
    const double gy210300 = c97 * c87 * c2;
    const double gy210030 = c12 * c99 * c2;
    const double gy210003 = c12 * c87 * c36;
    const double gy210210 = c70 * c94 * c2;
    const double gy210201 = (c70 * c87 * c35) / c1;
    const double gy210021 = (c12 * c98 * c35) / c1;
    const double gy210120 = c26 * c98 * c2;
    const double gy210102 = c26 * c87 * c34;
    const double gy210012 = c12 * c94 * c34;
    const double gy210111 = (c26 * c94 * c35) / c1;
    const double gy201300 = (-(c97 * c82 * c56) / c1) / c1;
    const double gy201030 = -(c12 * c85 * c56) / c1;
    const double gy201003 = (c75 * c12 * c82) / c1;
    const double gy201210 = -(c70 * c83 * c56) / c1;
    const double gy201201 = (c63 * c70 * c82) / c1;
    const double gy201021 = c12 * c84 * c63;
    const double gy201120 = -(c26 * c84 * c56) / c1;
    const double gy201102 = (c74 * c26 * c82) / c1;
    const double gy201012 = c12 * c83 * c74;
    const double gy201111 = c26 * c83 * c63;
    const double gy021300 = -(c86 * c89 * c56) / c1;
    const double gy021030 = -(c2 * c100 * c56) / c1;
    const double gy021003 = c2 * c89 * c75;
    const double gy021210 = -(c41 * c92 * c56) / c1;
    const double gy021201 = c41 * c89 * c63;
    const double gy021021 = c2 * c96 * c63;
    const double gy021120 = (-(c96 * c39 * c56) / c1) / c1;
    const double gy021102 = (c74 * c89 * c39) / c1;
    const double gy021012 = c2 * c92 * c74;
    const double gy021111 = (c63 * c92 * c39) / c1;
    const double gy120300 = c101 * c89 * c2;
    const double gy120030 = -(c2 * c100 * c6) / c1;
    const double gy120003 = -(c36 * c89 * c6) / c1;
    const double gy120210 = c77 * c92 * c2;
    const double gy120201 = (c77 * c89 * c35) / c1;
    const double gy120021 = (-(c35 * c96 * c6) / c1) / c1;
    const double gy120120 = c67 * c96 * c2;
    const double gy120102 = c67 * c89 * c34;
    const double gy120012 = -(c34 * c92 * c6) / c1;
    const double gy120111 = (c67 * c92 * c35) / c1;
    const double gy102300 = (c58 * c101 * c82) / c1;
    const double gy102030 = -(c58 * c85 * c6) / c1;
    const double gy102003 = (-(c79 * -2. * c81 * c6) / c1) / c1;
    const double gy102210 = c77 * c83 * c58;
    const double gy102201 = (c61 * c77 * c82) / c1;
    const double gy102021 = -(c61 * c84 * c6) / c1;
    const double gy102120 = c67 * c84 * c58;
    const double gy102102 = (c65 * c67 * c82) / c1;
    const double gy102012 = -(c65 * c83 * c6) / c1;
    const double gy102111 = c67 * c83 * c61;
    const double gy012300 = c86 * c87 * c58;
    const double gy012030 = c2 * c99 * c58;
    const double gy012003 = c2 * c87 * c79;
    const double gy012210 = c41 * c94 * c58;
    const double gy012201 = c41 * c87 * c61;
    const double gy012021 = c2 * c98 * c61;
    const double gy012120 = (c58 * c98 * c39) / c1;
    const double gy012102 = (c65 * c87 * c39) / c1;
    const double gy012012 = c2 * c94 * c65;
    const double gy012111 = (c61 * c94 * c39) / c1;
    const double gy111300 = -(c101 * c87 * c56) / c1;
    const double gy111030 = (c99 * c6 * c56) / c8;
    const double gy111003 = -(c75 * c87 * c6) / c1;
    const double gy111210 = -(c77 * c94 * c56) / c1;
    const double gy111201 = c77 * c87 * c63;
    const double gy111021 = -(c63 * c98 * c6) / c1;
    const double gy111120 = -(c67 * c98 * c56) / c1;
    const double gy111102 = c67 * c87 * c74;
    const double gy111012 = -(c74 * c94 * c6) / c1;
    const double gy111111 = c67 * c94 * c63;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.390625) * gy030030 - std::sqrt(3.515625) * gy030210 -
              std::sqrt(3.515625) * gy210030 + std::sqrt(31.640625) * gy210210);
    gy[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(84.375) * gy210111 - std::sqrt(9.375) * gy030111);
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.234375) * gy030030 + std::sqrt(0.234375) * gy030210 -
              std::sqrt(3.75) * gy030012 - std::sqrt(2.109375) * gy210030 -
              std::sqrt(2.109375) * gy210210 + std::sqrt(33.75) * gy210012);
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(1.40625) * gy030201 - std::sqrt(0.625) * gy030003 +
              std::sqrt(1.40625) * gy030021 + std::sqrt(5.625) * gy210003 -
              std::sqrt(12.65625) * gy210201 - std::sqrt(12.65625) * gy210021);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.234375) * gy030300 + std::sqrt(0.234375) * gy030120 -
              std::sqrt(3.75) * gy030102 - std::sqrt(2.109375) * gy210300 -
              std::sqrt(2.109375) * gy210120 + std::sqrt(33.75) * gy210102);
    gy[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(2.34375) * gy030021 - std::sqrt(2.34375) * gy030201 +
              std::sqrt(21.09375) * gy210201 - std::sqrt(21.09375) * gy210021);
    gy[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(3.515625) * gy030120 - std::sqrt(0.390625) * gy030300 +
              std::sqrt(3.515625) * gy210300 - std::sqrt(31.640625) * gy210120);
    gy[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(84.375) * gy111210 - std::sqrt(9.375) * gy111030);
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(225.) * gy111111;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(90.) * gy111012 -
              (std::sqrt(5.625) * gy111210 + std::sqrt(5.625) * gy111030));
    gy[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(15.0) * gy111003 - std::sqrt(33.75) * gy111201 -
              std::sqrt(33.75) * gy111021);
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(90.) * gy111102 -
              (std::sqrt(5.625) * gy111120 + std::sqrt(5.625) * gy111300));
    gy[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(56.25) * gy111201 - std::sqrt(56.25) * gy111021);
    gy[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(9.375) * gy111300 - std::sqrt(84.375) * gy111120);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.234375) * gy030030 - std::sqrt(2.109375) * gy030210 +
              std::sqrt(0.234375) * gy210030 - std::sqrt(2.109375) * gy210210 -
              std::sqrt(3.75) * gy012030 + std::sqrt(33.75) * gy012210);
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gy012111 -
              (std::sqrt(5.625) * gy210111 + std::sqrt(5.625) * gy030111));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.140625) * gy030030 + std::sqrt(0.140625) * gy030210 -
              std::sqrt(2.25) * gy030012 + std::sqrt(0.140625) * gy210030 +
              std::sqrt(0.140625) * gy210210 - std::sqrt(2.25) * gy210012 -
              std::sqrt(2.25) * gy012030 - std::sqrt(2.25) * gy012210 +
              std::sqrt(36.) * gy012012);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.84375) * gy030201 - std::sqrt(0.375) * gy030003 +
              std::sqrt(0.84375) * gy030021 - std::sqrt(0.375) * gy210003 +
              std::sqrt(0.84375) * gy210201 + std::sqrt(0.84375) * gy210021 +
              std::sqrt(6.0) * gy012003 - std::sqrt(13.5) * gy012201 -
              std::sqrt(13.5) * gy012021);
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.140625) * gy030300 + std::sqrt(0.140625) * gy030120 -
              std::sqrt(2.25) * gy030102 + std::sqrt(0.140625) * gy210300 +
              std::sqrt(0.140625) * gy210120 - std::sqrt(2.25) * gy210102 -
              std::sqrt(2.25) * gy012300 - std::sqrt(2.25) * gy012120 +
              std::sqrt(36.) * gy012102);
    gy[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(1.40625) * gy030021 - std::sqrt(1.40625) * gy030201 -
              std::sqrt(1.40625) * gy210201 + std::sqrt(1.40625) * gy210021 +
              std::sqrt(22.5) * gy012201 - std::sqrt(22.5) * gy012021);
    gy[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(2.109375) * gy030120 - std::sqrt(0.234375) * gy030300 -
              std::sqrt(0.234375) * gy210300 + std::sqrt(2.109375) * gy210120 +
              std::sqrt(3.75) * gy012300 - std::sqrt(33.75) * gy012120);
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy003210 - std::sqrt(0.625) * gy003030 +
              std::sqrt(1.40625) * gy201030 - std::sqrt(12.65625) * gy201210 +
              std::sqrt(1.40625) * gy021030 - std::sqrt(12.65625) * gy021210);
    gy[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gy003111 - std::sqrt(33.75) * gy201111 -
              std::sqrt(33.75) * gy021111);
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy003012 -
              (std::sqrt(0.375) * gy003210 + std::sqrt(0.375) * gy003030) +
              std::sqrt(0.84375) * gy201030 + std::sqrt(0.84375) * gy201210 -
              std::sqrt(13.5) * gy201012 + std::sqrt(0.84375) * gy021030 +
              std::sqrt(0.84375) * gy021210 - std::sqrt(13.5) * gy021012);
    gy[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (gy003003 - 1.5 * gy003201 - 1.5 * gy003021 - 1.5 * gy201003 +
              2.25 * gy201201 + 2.25 * gy201021 - 1.5 * gy021003 +
              2.25 * gy021201 + 2.25 * gy021021);
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy003102 -
              (std::sqrt(0.375) * gy003120 + std::sqrt(0.375) * gy003300) +
              std::sqrt(0.84375) * gy201300 + std::sqrt(0.84375) * gy201120 -
              std::sqrt(13.5) * gy201102 + std::sqrt(0.84375) * gy021300 +
              std::sqrt(0.84375) * gy021120 - std::sqrt(13.5) * gy021102);
    gy[(Ai + 3) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gy003201 - std::sqrt(3.75) * gy003021 -
              std::sqrt(8.4375) * gy201201 + std::sqrt(8.4375) * gy201021 -
              std::sqrt(8.4375) * gy021201 + std::sqrt(8.4375) * gy021021);
    gy[(Ai + 3) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gy003300 - std::sqrt(5.625) * gy003120 -
              std::sqrt(1.40625) * gy201300 + std::sqrt(12.65625) * gy201120 -
              std::sqrt(1.40625) * gy021300 + std::sqrt(12.65625) * gy021120);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.234375) * gy300030 - std::sqrt(2.109375) * gy300210 +
              std::sqrt(0.234375) * gy120030 - std::sqrt(2.109375) * gy120210 -
              std::sqrt(3.75) * gy102030 + std::sqrt(33.75) * gy102210);
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gy102111 -
              (std::sqrt(5.625) * gy120111 + std::sqrt(5.625) * gy300111));
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.140625) * gy300030 + std::sqrt(0.140625) * gy300210 -
              std::sqrt(2.25) * gy300012 + std::sqrt(0.140625) * gy120030 +
              std::sqrt(0.140625) * gy120210 - std::sqrt(2.25) * gy120012 -
              std::sqrt(2.25) * gy102030 - std::sqrt(2.25) * gy102210 +
              std::sqrt(36.) * gy102012);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.84375) * gy300201 - std::sqrt(0.375) * gy300003 +
              std::sqrt(0.84375) * gy300021 - std::sqrt(0.375) * gy120003 +
              std::sqrt(0.84375) * gy120201 + std::sqrt(0.84375) * gy120021 +
              std::sqrt(6.0) * gy102003 - std::sqrt(13.5) * gy102201 -
              std::sqrt(13.5) * gy102021);
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.140625) * gy300300 + std::sqrt(0.140625) * gy300120 -
              std::sqrt(2.25) * gy300102 + std::sqrt(0.140625) * gy120300 +
              std::sqrt(0.140625) * gy120120 - std::sqrt(2.25) * gy120102 -
              std::sqrt(2.25) * gy102300 - std::sqrt(2.25) * gy102120 +
              std::sqrt(36.) * gy102102);
    gy[(Ai + 4) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(1.40625) * gy300021 - std::sqrt(1.40625) * gy300201 -
              std::sqrt(1.40625) * gy120201 + std::sqrt(1.40625) * gy120021 +
              std::sqrt(22.5) * gy102201 - std::sqrt(22.5) * gy102021);
    gy[(Ai + 4) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(2.109375) * gy300120 - std::sqrt(0.234375) * gy300300 -
              std::sqrt(0.234375) * gy120300 + std::sqrt(2.109375) * gy120120 +
              std::sqrt(3.75) * gy102300 - std::sqrt(33.75) * gy102120);
    gy[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(21.09375) * gy201210 - std::sqrt(2.34375) * gy201030 +
              std::sqrt(2.34375) * gy021030 - std::sqrt(21.09375) * gy021210);
    gy[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(56.25) * gy201111 - std::sqrt(56.25) * gy021111);
    gy[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(22.5) * gy201012 -
              (std::sqrt(1.40625) * gy201210 + std::sqrt(1.40625) * gy201030) +
              std::sqrt(1.40625) * gy021030 + std::sqrt(1.40625) * gy021210 -
              std::sqrt(22.5) * gy021012);
    gy[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.75) * gy201003 - std::sqrt(8.4375) * gy201201 -
              std::sqrt(8.4375) * gy201021 - std::sqrt(3.75) * gy021003 +
              std::sqrt(8.4375) * gy021201 + std::sqrt(8.4375) * gy021021);
    gy[(Ai + 5) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(22.5) * gy201102 -
              (std::sqrt(1.40625) * gy201120 + std::sqrt(1.40625) * gy201300) +
              std::sqrt(1.40625) * gy021300 + std::sqrt(1.40625) * gy021120 -
              std::sqrt(22.5) * gy021102);
    gy[(Ai + 5) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(14.0625) * gy201201 - std::sqrt(14.0625) * gy201021 -
              std::sqrt(14.0625) * gy021201 + std::sqrt(14.0625) * gy021021);
    gy[(Ai + 5) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(2.34375) * gy201300 - std::sqrt(21.09375) * gy201120 -
              std::sqrt(2.34375) * gy021300 + std::sqrt(21.09375) * gy021120);
    gy[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.515625) * gy300210 - std::sqrt(0.390625) * gy300030 +
              std::sqrt(3.515625) * gy120030 - std::sqrt(31.640625) * gy120210);
    gy[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(9.375) * gy300111 - std::sqrt(84.375) * gy120111);
    gy[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(3.75) * gy300012 -
         (std::sqrt(0.234375) * gy300210 + std::sqrt(0.234375) * gy300030) +
         std::sqrt(2.109375) * gy120030 + std::sqrt(2.109375) * gy120210 -
         std::sqrt(33.75) * gy120012);
    gy[(Ai + 6) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.625) * gy300003 - std::sqrt(1.40625) * gy300201 -
              std::sqrt(1.40625) * gy300021 - std::sqrt(5.625) * gy120003 +
              std::sqrt(12.65625) * gy120201 + std::sqrt(12.65625) * gy120021);
    gy[(Ai + 6) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(3.75) * gy300102 -
         (std::sqrt(0.234375) * gy300120 + std::sqrt(0.234375) * gy300300) +
         std::sqrt(2.109375) * gy120300 + std::sqrt(2.109375) * gy120120 -
         std::sqrt(33.75) * gy120102);
    gy[(Ai + 6) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(2.34375) * gy300201 - std::sqrt(2.34375) * gy300021 -
              std::sqrt(21.09375) * gy120201 + std::sqrt(21.09375) * gy120021);
    gy[(Ai + 6) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.390625) * gy300300 - std::sqrt(3.515625) * gy300120 -
              std::sqrt(3.515625) * gy120300 + std::sqrt(31.640625) * gy120120);
    const double c102 = ae * c56;
    const double c103 = -2. * c102;
    const double c104 = (c33 * c103) / c8 + c37;
    const double c105 = (c104 * c33) / c1 + (c103 + 2. * ae * c35) / c17;
    const double c106 = (c105 * c33) / c1 + (2. * c104 + 2. * ae * c34) / c3;
    const double c107 = c4 - (-2. * c102 * c55) / c8;
    const double c108 = 2. * c107;
    const double c109 =
        (c103 / c1 - (-2. * be * c56) / c1) / c3 - (c107 * c55) / c1;
    const double c110 = (c108 - 2. * be * c58) / c3 - (c109 * c55) / c1;
    const double c111 = (c110 * c33) / c1 + (3. * c109 + 2. * ae * c59) / c3;
    const double c112 = (c109 * c33) / c1 + (c108 + 2. * ae * c58) / c3;
    const double c113 =
        (c111 * c33) / c1 + (3. * c112 + c110 + 2. * ae * c60) / c3;
    const double c114 = (c107 * c33) / c1 + (-4. * c102) / c17;
    const double c115 = 2. * c114;
    const double c116 = (c112 * c33) / c1 + (c115 + c109 + 2. * ae * c61) / c3;
    const double c117 = (c114 * c33) / c1 + (c104 + c107 + 2. * ae * c63) / c3;
    const double c118 = (c117 * c33) / c1 + (c105 + c115 + 2. * ae * c74) / c3;
    const double c119 =
        (c116 * c33) / c1 + (2. * c117 + 2. * c112 + 2. * ae * c65) / c3;
    const double gz300300 = (c80 * c2 * c103) / c1;
    const double gz300030 = (c19 * c32 * c103) / c1;
    const double gz300003 = c19 * c2 * c106;
    const double gz300210 = (c28 * c31 * c103) / c8;
    const double gz300201 = c28 * c2 * c104;
    const double gz300021 = c19 * c30 * c104;
    const double gz300120 = (c22 * c30 * c103) / c1;
    const double gz300102 = c22 * c2 * c105;
    const double gz300012 = (c105 * c19 * c31) / c1;
    const double gz300111 = (c104 * c22 * c31) / c1;
    const double gz030300 = (c86 * c47 * c103) / c1;
    const double gz030030 = (c2 * c54 * c103) / c1;
    const double gz030003 = c2 * c47 * c106;
    const double gz030210 = (c41 * c48 * c103) / c1;
    const double gz030201 = c41 * c47 * c104;
    const double gz030021 = c2 * c50 * c104;
    const double gz030120 = (c50 * c39 * c103) / c8;
    const double gz030102 = (c105 * c47 * c39) / c1;
    const double gz030012 = c2 * c48 * c105;
    const double gz030111 = (c104 * c48 * c39) / c1;
    const double gz003300 = c86 * c2 * c110;
    const double gz003030 = c2 * c32 * c110;
    const double gz003003 =
        (((c113 * c33) / c1 + (3. * c116 + 2. * c111 + 2. * ae * c62) / c3) *
         Pi) /
        c1;
    const double gz003210 = (c110 * c41 * c31) / c1;
    const double gz003201 = c41 * c2 * c111;
    const double gz003021 = c2 * c30 * c111;
    const double gz003120 = (c110 * c30 * c39) / c1;
    const double gz003102 = (c113 * c16 * Pi) / c8;
    const double gz003012 = (c113 * c29 * Pi) / c8;
    const double gz003111 = (c111 * c39 * c31) / c8;
    const double gz210300 = (-(-2. * c102 * c97 * c44) / c1) / c1;
    const double gz210030 = (c12 * c73 * c103) / c1;
    const double gz210003 = -(c106 * c12 * c44) / c1;
    const double gz210210 = (c70 * c51 * c103) / c1;
    const double gz210201 = -(c104 * c70 * c44) / c1;
    const double gz210021 = c12 * c72 * c104;
    const double gz210120 = (c26 * c72 * c103) / c1;
    const double gz210102 = -(c105 * c26 * c44) / c1;
    const double gz210012 = c12 * c51 * c105;
    const double gz210111 = c26 * c51 * c104;
    const double gz201300 = c97 * c2 * c107;
    const double gz201030 = c12 * c32 * c107;
    const double gz201003 = c12 * c2 * c118;
    const double gz201210 = (c107 * c70 * c31) / c1;
    const double gz201201 = c70 * c2 * c114;
    const double gz201021 = c12 * c30 * c114;
    const double gz201120 = c26 * c30 * c107;
    const double gz201102 = c26 * c2 * c117;
    const double gz201012 = (c117 * c12 * c31) / c1;
    const double gz201111 = (c114 * c26 * c31) / c1;
    const double gz021300 = c86 * c46 * c107;
    const double gz021030 = c2 * c76 * c107;
    const double gz021003 = c2 * c46 * c118;
    const double gz021210 = c41 * c49 * c107;
    const double gz021201 = c41 * c46 * c114;
    const double gz021021 = c2 * c53 * c114;
    const double gz021120 = (c107 * c53 * c39) / c1;
    const double gz021102 = (c117 * c46 * c39) / c1;
    const double gz021012 = c2 * c49 * c117;
    const double gz021111 = (c114 * c49 * c39) / c1;
    const double gz120300 = (c101 * c46 * c103) / c1;
    const double gz120030 = (-(-2. * c102 * c76 * c6) / c1) / c1;
    const double gz120003 = -(c106 * c46 * c6) / c1;
    const double gz120210 = (c77 * c49 * c103) / c1;
    const double gz120201 = c77 * c46 * c104;
    const double gz120021 = -(c104 * c53 * c6) / c1;
    const double gz120120 = (c67 * c53 * c103) / c1;
    const double gz120102 = c67 * c46 * c105;
    const double gz120012 = -(c105 * c49 * c6) / c1;
    const double gz120111 = c67 * c49 * c104;
    const double gz102300 = c101 * c2 * c109;
    const double gz102030 = -(c109 * c32 * c6) / c1;
    const double gz102003 = -(c119 * c5 * Pi) / c8;
    const double gz102210 = (c109 * c77 * c31) / c1;
    const double gz102201 = c77 * c2 * c112;
    const double gz102021 = -(c112 * c30 * c6) / c1;
    const double gz102120 = c67 * c30 * c109;
    const double gz102102 = c67 * c2 * c116;
    const double gz102012 = (-(c116 * c31 * c6) / c1) / c1;
    const double gz102111 = (c112 * c67 * c31) / c1;
    const double gz012300 = -(c109 * c86 * c44) / c1;
    const double gz012030 = c2 * c73 * c109;
    const double gz012003 = -(c119 * c43 * Pi) / c8;
    const double gz012210 = c41 * c51 * c109;
    const double gz012201 = -(c112 * c41 * c44) / c1;
    const double gz012021 = c2 * c72 * c112;
    const double gz012120 = (c109 * c72 * c39) / c1;
    const double gz012102 = (-(c116 * c39 * c44) / c1) / c1;
    const double gz012012 = c2 * c51 * c116;
    const double gz012111 = (c112 * c51 * c39) / c1;
    const double gz111300 = -(c107 * c101 * c44) / c1;
    const double gz111030 = -(c107 * c73 * c6) / c1;
    const double gz111003 = (c118 * c6 * c44) / c8;
    const double gz111210 = c77 * c51 * c107;
    const double gz111201 = -(c114 * c77 * c44) / c1;
    const double gz111021 = -(c114 * c72 * c6) / c1;
    const double gz111120 = c67 * c72 * c107;
    const double gz111102 = -(c117 * c67 * c44) / c1;
    const double gz111012 = -(c117 * c51 * c6) / c1;
    const double gz111111 = c67 * c51 * c114;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.390625) * gz030030 - std::sqrt(3.515625) * gz030210 -
              std::sqrt(3.515625) * gz210030 + std::sqrt(31.640625) * gz210210);
    gz[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(84.375) * gz210111 - std::sqrt(9.375) * gz030111);
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.234375) * gz030030 + std::sqrt(0.234375) * gz030210 -
              std::sqrt(3.75) * gz030012 - std::sqrt(2.109375) * gz210030 -
              std::sqrt(2.109375) * gz210210 + std::sqrt(33.75) * gz210012);
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(1.40625) * gz030201 - std::sqrt(0.625) * gz030003 +
              std::sqrt(1.40625) * gz030021 + std::sqrt(5.625) * gz210003 -
              std::sqrt(12.65625) * gz210201 - std::sqrt(12.65625) * gz210021);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.234375) * gz030300 + std::sqrt(0.234375) * gz030120 -
              std::sqrt(3.75) * gz030102 - std::sqrt(2.109375) * gz210300 -
              std::sqrt(2.109375) * gz210120 + std::sqrt(33.75) * gz210102);
    gz[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(2.34375) * gz030021 - std::sqrt(2.34375) * gz030201 +
              std::sqrt(21.09375) * gz210201 - std::sqrt(21.09375) * gz210021);
    gz[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(3.515625) * gz030120 - std::sqrt(0.390625) * gz030300 +
              std::sqrt(3.515625) * gz210300 - std::sqrt(31.640625) * gz210120);
    gz[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(84.375) * gz111210 - std::sqrt(9.375) * gz111030);
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(225.) * gz111111;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(90.) * gz111012 -
              (std::sqrt(5.625) * gz111210 + std::sqrt(5.625) * gz111030));
    gz[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(15.0) * gz111003 - std::sqrt(33.75) * gz111201 -
              std::sqrt(33.75) * gz111021);
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(90.) * gz111102 -
              (std::sqrt(5.625) * gz111120 + std::sqrt(5.625) * gz111300));
    gz[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(56.25) * gz111201 - std::sqrt(56.25) * gz111021);
    gz[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(9.375) * gz111300 - std::sqrt(84.375) * gz111120);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.234375) * gz030030 - std::sqrt(2.109375) * gz030210 +
              std::sqrt(0.234375) * gz210030 - std::sqrt(2.109375) * gz210210 -
              std::sqrt(3.75) * gz012030 + std::sqrt(33.75) * gz012210);
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gz012111 -
              (std::sqrt(5.625) * gz210111 + std::sqrt(5.625) * gz030111));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.140625) * gz030030 + std::sqrt(0.140625) * gz030210 -
              std::sqrt(2.25) * gz030012 + std::sqrt(0.140625) * gz210030 +
              std::sqrt(0.140625) * gz210210 - std::sqrt(2.25) * gz210012 -
              std::sqrt(2.25) * gz012030 - std::sqrt(2.25) * gz012210 +
              std::sqrt(36.) * gz012012);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.84375) * gz030201 - std::sqrt(0.375) * gz030003 +
              std::sqrt(0.84375) * gz030021 - std::sqrt(0.375) * gz210003 +
              std::sqrt(0.84375) * gz210201 + std::sqrt(0.84375) * gz210021 +
              std::sqrt(6.0) * gz012003 - std::sqrt(13.5) * gz012201 -
              std::sqrt(13.5) * gz012021);
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.140625) * gz030300 + std::sqrt(0.140625) * gz030120 -
              std::sqrt(2.25) * gz030102 + std::sqrt(0.140625) * gz210300 +
              std::sqrt(0.140625) * gz210120 - std::sqrt(2.25) * gz210102 -
              std::sqrt(2.25) * gz012300 - std::sqrt(2.25) * gz012120 +
              std::sqrt(36.) * gz012102);
    gz[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(1.40625) * gz030021 - std::sqrt(1.40625) * gz030201 -
              std::sqrt(1.40625) * gz210201 + std::sqrt(1.40625) * gz210021 +
              std::sqrt(22.5) * gz012201 - std::sqrt(22.5) * gz012021);
    gz[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(2.109375) * gz030120 - std::sqrt(0.234375) * gz030300 -
              std::sqrt(0.234375) * gz210300 + std::sqrt(2.109375) * gz210120 +
              std::sqrt(3.75) * gz012300 - std::sqrt(33.75) * gz012120);
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz003210 - std::sqrt(0.625) * gz003030 +
              std::sqrt(1.40625) * gz201030 - std::sqrt(12.65625) * gz201210 +
              std::sqrt(1.40625) * gz021030 - std::sqrt(12.65625) * gz021210);
    gz[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gz003111 - std::sqrt(33.75) * gz201111 -
              std::sqrt(33.75) * gz021111);
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz003012 -
              (std::sqrt(0.375) * gz003210 + std::sqrt(0.375) * gz003030) +
              std::sqrt(0.84375) * gz201030 + std::sqrt(0.84375) * gz201210 -
              std::sqrt(13.5) * gz201012 + std::sqrt(0.84375) * gz021030 +
              std::sqrt(0.84375) * gz021210 - std::sqrt(13.5) * gz021012);
    gz[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (gz003003 - 1.5 * gz003201 - 1.5 * gz003021 - 1.5 * gz201003 +
              2.25 * gz201201 + 2.25 * gz201021 - 1.5 * gz021003 +
              2.25 * gz021201 + 2.25 * gz021021);
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz003102 -
              (std::sqrt(0.375) * gz003120 + std::sqrt(0.375) * gz003300) +
              std::sqrt(0.84375) * gz201300 + std::sqrt(0.84375) * gz201120 -
              std::sqrt(13.5) * gz201102 + std::sqrt(0.84375) * gz021300 +
              std::sqrt(0.84375) * gz021120 - std::sqrt(13.5) * gz021102);
    gz[(Ai + 3) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gz003201 - std::sqrt(3.75) * gz003021 -
              std::sqrt(8.4375) * gz201201 + std::sqrt(8.4375) * gz201021 -
              std::sqrt(8.4375) * gz021201 + std::sqrt(8.4375) * gz021021);
    gz[(Ai + 3) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gz003300 - std::sqrt(5.625) * gz003120 -
              std::sqrt(1.40625) * gz201300 + std::sqrt(12.65625) * gz201120 -
              std::sqrt(1.40625) * gz021300 + std::sqrt(12.65625) * gz021120);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.234375) * gz300030 - std::sqrt(2.109375) * gz300210 +
              std::sqrt(0.234375) * gz120030 - std::sqrt(2.109375) * gz120210 -
              std::sqrt(3.75) * gz102030 + std::sqrt(33.75) * gz102210);
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gz102111 -
              (std::sqrt(5.625) * gz120111 + std::sqrt(5.625) * gz300111));
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.140625) * gz300030 + std::sqrt(0.140625) * gz300210 -
              std::sqrt(2.25) * gz300012 + std::sqrt(0.140625) * gz120030 +
              std::sqrt(0.140625) * gz120210 - std::sqrt(2.25) * gz120012 -
              std::sqrt(2.25) * gz102030 - std::sqrt(2.25) * gz102210 +
              std::sqrt(36.) * gz102012);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.84375) * gz300201 - std::sqrt(0.375) * gz300003 +
              std::sqrt(0.84375) * gz300021 - std::sqrt(0.375) * gz120003 +
              std::sqrt(0.84375) * gz120201 + std::sqrt(0.84375) * gz120021 +
              std::sqrt(6.0) * gz102003 - std::sqrt(13.5) * gz102201 -
              std::sqrt(13.5) * gz102021);
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.140625) * gz300300 + std::sqrt(0.140625) * gz300120 -
              std::sqrt(2.25) * gz300102 + std::sqrt(0.140625) * gz120300 +
              std::sqrt(0.140625) * gz120120 - std::sqrt(2.25) * gz120102 -
              std::sqrt(2.25) * gz102300 - std::sqrt(2.25) * gz102120 +
              std::sqrt(36.) * gz102102);
    gz[(Ai + 4) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(1.40625) * gz300021 - std::sqrt(1.40625) * gz300201 -
              std::sqrt(1.40625) * gz120201 + std::sqrt(1.40625) * gz120021 +
              std::sqrt(22.5) * gz102201 - std::sqrt(22.5) * gz102021);
    gz[(Ai + 4) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(2.109375) * gz300120 - std::sqrt(0.234375) * gz300300 -
              std::sqrt(0.234375) * gz120300 + std::sqrt(2.109375) * gz120120 +
              std::sqrt(3.75) * gz102300 - std::sqrt(33.75) * gz102120);
    gz[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(21.09375) * gz201210 - std::sqrt(2.34375) * gz201030 +
              std::sqrt(2.34375) * gz021030 - std::sqrt(21.09375) * gz021210);
    gz[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(56.25) * gz201111 - std::sqrt(56.25) * gz021111);
    gz[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(22.5) * gz201012 -
              (std::sqrt(1.40625) * gz201210 + std::sqrt(1.40625) * gz201030) +
              std::sqrt(1.40625) * gz021030 + std::sqrt(1.40625) * gz021210 -
              std::sqrt(22.5) * gz021012);
    gz[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.75) * gz201003 - std::sqrt(8.4375) * gz201201 -
              std::sqrt(8.4375) * gz201021 - std::sqrt(3.75) * gz021003 +
              std::sqrt(8.4375) * gz021201 + std::sqrt(8.4375) * gz021021);
    gz[(Ai + 5) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(22.5) * gz201102 -
              (std::sqrt(1.40625) * gz201120 + std::sqrt(1.40625) * gz201300) +
              std::sqrt(1.40625) * gz021300 + std::sqrt(1.40625) * gz021120 -
              std::sqrt(22.5) * gz021102);
    gz[(Ai + 5) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(14.0625) * gz201201 - std::sqrt(14.0625) * gz201021 -
              std::sqrt(14.0625) * gz021201 + std::sqrt(14.0625) * gz021021);
    gz[(Ai + 5) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(2.34375) * gz201300 - std::sqrt(21.09375) * gz201120 -
              std::sqrt(2.34375) * gz021300 + std::sqrt(21.09375) * gz021120);
    gz[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.515625) * gz300210 - std::sqrt(0.390625) * gz300030 +
              std::sqrt(3.515625) * gz120030 - std::sqrt(31.640625) * gz120210);
    gz[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(9.375) * gz300111 - std::sqrt(84.375) * gz120111);
    gz[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(3.75) * gz300012 -
         (std::sqrt(0.234375) * gz300210 + std::sqrt(0.234375) * gz300030) +
         std::sqrt(2.109375) * gz120030 + std::sqrt(2.109375) * gz120210 -
         std::sqrt(33.75) * gz120012);
    gz[(Ai + 6) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.625) * gz300003 - std::sqrt(1.40625) * gz300201 -
              std::sqrt(1.40625) * gz300021 - std::sqrt(5.625) * gz120003 +
              std::sqrt(12.65625) * gz120201 + std::sqrt(12.65625) * gz120021);
    gz[(Ai + 6) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(3.75) * gz300102 -
         (std::sqrt(0.234375) * gz300120 + std::sqrt(0.234375) * gz300300) +
         std::sqrt(2.109375) * gz120300 + std::sqrt(2.109375) * gz120120 -
         std::sqrt(33.75) * gz120102);
    gz[(Ai + 6) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(2.34375) * gz300201 - std::sqrt(2.34375) * gz300021 -
              std::sqrt(21.09375) * gz120201 + std::sqrt(21.09375) * gz120021);
    gz[(Ai + 6) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.390625) * gz300300 - std::sqrt(3.515625) * gz300120 -
              std::sqrt(3.515625) * gz120300 + std::sqrt(31.640625) * gz120120);
}
