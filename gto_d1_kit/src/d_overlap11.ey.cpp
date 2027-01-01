/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_23(double ae,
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
    const double c15 = (c11 * c12) / c1 + (2. * c10 + 2. * ae * c14) / c7;
    const double c16 = 2. * c9;
    const double c17 = (c10 * c12) / c1 + (-4. * c5) / c16;
    const double c18 = 2. * c17;
    const double c19 = (c14 * c12) / c1 + (-2. * c4) / c16;
    const double c20 = (c15 * c12) / c1 + (c18 + c11 + 2. * ae * c19) / c7;
    const double c21 = (2. * ae * c2) / c7;
    const double c22 = (c12 * c6) / c9 + c21;
    const double c23 = c13 - (c12 * c4) / c9;
    const double c24 = (c17 * c12) / c1 + (c22 + c10 + 2. * ae * c23) / c7;
    const double c25 = 2. * c23;
    const double c26 = (c19 * c12) / c1 + (c25 + c14) / c7;
    const double c27 = ae * yAB;
    const double c28 = (c2 * std::pow(c27, 2)) / c9 + c13;
    const double c29 = c2 * c27;
    const double c30 = (c28 * c27) / c1 + (2. * c29) / c16;
    const double c31 = ae * zAB;
    const double c32 = (c2 * std::pow(c31, 2)) / c9 + c13;
    const double c33 = c2 * c31;
    const double c34 = (c32 * c31) / c1 + (2. * c33) / c16;
    const double c35 = c2 * c12;
    const double c36 = (c22 * c12) / c1 + (c6 + 2. * ae * c35) / c16;
    const double c37 = (c2 * std::pow(c12, 2)) / c9 + c13;
    const double c38 = (c36 * c12) / c1 + (2. * c22 + 2. * ae * c37) / c7;
    const double c39 = be * yAB;
    const double c40 = (c2 * std::pow(c39, 2)) / c9 + c13;
    const double c41 = c2 * c39;
    const double c42 = (c40 * c27) / c1 + (-2. * c41) / c16;
    const double c43 = c13 - (c27 * c41) / c9;
    const double c44 = 2. * c43;
    const double c45 = (c42 * c27) / c1 + (c44 + c40) / c7;
    const double c46 = (c43 * c27) / c1 + (c29 / c1 - c41 / c1) / c7;
    const double c47 = (c45 * c27) / c1 + (2. * c46 + 2. * c42) / c7;
    const double c48 = be * zAB;
    const double c49 = (c2 * std::pow(c48, 2)) / c9 + c13;
    const double c50 = c2 * c48;
    const double c51 = (c49 * c31) / c1 + (-2. * c50) / c16;
    const double c52 = c13 - (c31 * c50) / c9;
    const double c53 = 2. * c52;
    const double c54 = (c51 * c31) / c1 + (c53 + c49) / c7;
    const double c55 = (c52 * c31) / c1 + (c33 / c1 - c50 / c1) / c7;
    const double c56 = (c54 * c31) / c1 + (2. * c55 + 2. * c51) / c7;
    const double c57 = (c23 * c12) / c1 + (c35 / c1 - c4 / c1) / c7;
    const double c58 = (c24 * c12) / c1 + (c36 + c18 + 2. * ae * c57) / c7;
    const double c59 = (c46 * c27) / c1 + (c28 + c44) / c7;
    const double c60 = (c55 * c31) / c1 + (c32 + c53) / c7;
    const double gx200300 =
        (((c20 * c12) / c1 + (2. * c24 + 2. * c15 + 2. * ae * c26) / c7) * Pi) /
        c1;
    const double gx200030 = c11 * c30 * c2;
    const double gx200003 = c11 * c2 * c34;
    const double gx200210 = (c2 * c20 * c29) / c1;
    const double gx200201 = (c20 * c2 * c33) / c1;
    const double gx200021 = (c11 * c28 * c33) / c1;
    const double gx200120 = c15 * c28 * c2;
    const double gx200102 = c15 * c2 * c32;
    const double gx200012 = (c32 * c11 * c29) / c1;
    const double gx200111 = (c15 * c29 * c33) / c9;
    const double gx020300 = c38 * c40 * c2;
    const double gx020030 = (c2 * c47 * c6) / c1;
    const double gx020003 = (c34 * c40 * c6) / c1;
    const double gx020210 = c36 * c42 * c2;
    const double gx020201 = (c36 * c40 * c33) / c1;
    const double gx020021 = (c45 * c6 * c33) / c9;
    const double gx020120 = c22 * c45 * c2;
    const double gx020102 = c22 * c40 * c32;
    const double gx020012 = (c32 * c42 * c6) / c1;
    const double gx020111 = (c22 * c42 * c33) / c1;
    const double gx002300 = c38 * c2 * c49;
    const double gx002030 = (c49 * c30 * c6) / c1;
    const double gx002003 = (c56 * c2 * c6) / c1;
    const double gx002210 = (c49 * c36 * c29) / c1;
    const double gx002201 = c36 * c2 * c51;
    const double gx002021 = (c51 * c28 * c6) / c1;
    const double gx002120 = c22 * c28 * c49;
    const double gx002102 = c22 * c2 * c54;
    const double gx002012 = (c54 * -2. * c5 * c29) / c9;
    const double gx002111 = (c51 * c22 * c29) / c1;
    const double gx110300 = -(c2 * c58 * c41) / c1;
    const double gx110030 = c10 * c59 * c2;
    const double gx110003 = -(c34 * c10 * c41) / c1;
    const double gx110210 = c24 * c43 * c2;
    const double gx110201 = (-(c33 * c24 * c41) / c1) / c1;
    const double gx110021 = (c10 * c46 * c33) / c1;
    const double gx110120 = c17 * c46 * c2;
    const double gx110102 = -(c32 * c17 * c41) / c1;
    const double gx110012 = c10 * c43 * c32;
    const double gx110111 = (c17 * c43 * c33) / c1;
    const double gx101300 = -(c58 * c2 * c50) / c1;
    const double gx101030 = -(c10 * c30 * c50) / c1;
    const double gx101003 = c10 * c2 * c60;
    const double gx101210 = (-(c24 * c29 * c50) / c1) / c1;
    const double gx101201 = c24 * c2 * c52;
    const double gx101021 = c10 * c28 * c52;
    const double gx101120 = -(c17 * c28 * c50) / c1;
    const double gx101102 = c17 * c2 * c55;
    const double gx101012 = (c55 * c10 * c29) / c1;
    const double gx101111 = (c52 * c17 * c29) / c1;
    const double gx011300 = (c38 * c41 * c50) / c9;
    const double gx011030 = (-(c59 * c6 * c50) / c1) / c1;
    const double gx011003 = (-(c60 * -2. * c5 * c41) / c1) / c1;
    const double gx011210 = -(c36 * c43 * c50) / c1;
    const double gx011201 = -(c52 * c36 * c41) / c1;
    const double gx011021 = (c52 * c46 * c6) / c1;
    const double gx011120 = -(c22 * c46 * c50) / c1;
    const double gx011102 = -(c55 * c22 * c41) / c1;
    const double gx011012 = (c55 * c43 * c6) / c1;
    const double gx011111 = c22 * c43 * c52;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gx110210 - std::sqrt(1.875) * gx110030);
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gx110111;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gx110012 -
              (std::sqrt(1.125) * gx110210 + std::sqrt(1.125) * gx110030));
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx110003 - std::sqrt(6.75) * gx110201 -
              std::sqrt(6.75) * gx110021);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gx110102 -
              (std::sqrt(1.125) * gx110120 + std::sqrt(1.125) * gx110300));
    gx[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(11.25) * gx110201 - std::sqrt(11.25) * gx110021);
    gx[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.875) * gx110300 - std::sqrt(16.875) * gx110120);
    gx[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gx011210 - std::sqrt(1.875) * gx011030);
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gx011111;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gx011012 -
              (std::sqrt(1.125) * gx011210 + std::sqrt(1.125) * gx011030));
    gx[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx011003 - std::sqrt(6.75) * gx011201 -
              std::sqrt(6.75) * gx011021);
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gx011102 -
              (std::sqrt(1.125) * gx011120 + std::sqrt(1.125) * gx011300));
    gx[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(11.25) * gx011201 - std::sqrt(11.25) * gx011021);
    gx[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.875) * gx011300 - std::sqrt(16.875) * gx011120);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.15625) * gx200030 - std::sqrt(1.40625) * gx200210 +
              std::sqrt(0.15625) * gx020030 - std::sqrt(1.40625) * gx020210 -
              std::sqrt(0.625) * gx002030 + std::sqrt(5.625) * gx002210);
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gx002111 -
              (std::sqrt(3.75) * gx020111 + std::sqrt(3.75) * gx200111));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gx200030 + std::sqrt(0.09375) * gx200210 -
              std::sqrt(1.5) * gx200012 + std::sqrt(0.09375) * gx020030 +
              std::sqrt(0.09375) * gx020210 - std::sqrt(1.5) * gx020012 -
              std::sqrt(0.375) * gx002030 - std::sqrt(0.375) * gx002210 +
              std::sqrt(6.0) * gx002012);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (-0.5 * gx200003 + 0.75 * gx200201 + 0.75 * gx200021 -
              0.5 * gx020003 + 0.75 * gx020201 + 0.75 * gx020021 + gx002003 -
              1.5 * gx002201 - 1.5 * gx002021);
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.09375) * gx200300 + std::sqrt(0.09375) * gx200120 -
              std::sqrt(1.5) * gx200102 + std::sqrt(0.09375) * gx020300 +
              std::sqrt(0.09375) * gx020120 - std::sqrt(1.5) * gx020102 -
              std::sqrt(0.375) * gx002300 - std::sqrt(0.375) * gx002120 +
              std::sqrt(6.0) * gx002102);
    gx[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(0.9375) * gx200021 - std::sqrt(0.9375) * gx200201 -
              std::sqrt(0.9375) * gx020201 + std::sqrt(0.9375) * gx020021 +
              std::sqrt(3.75) * gx002201 - std::sqrt(3.75) * gx002021);
    gx[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.40625) * gx200120 - std::sqrt(0.15625) * gx200300 -
              std::sqrt(0.15625) * gx020300 + std::sqrt(1.40625) * gx020120 +
              std::sqrt(0.625) * gx002300 - std::sqrt(5.625) * gx002120);
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gx101210 - std::sqrt(1.875) * gx101030);
    gx[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gx101111;
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gx101012 -
              (std::sqrt(1.125) * gx101210 + std::sqrt(1.125) * gx101030));
    gx[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx101003 - std::sqrt(6.75) * gx101201 -
              std::sqrt(6.75) * gx101021);
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gx101102 -
              (std::sqrt(1.125) * gx101120 + std::sqrt(1.125) * gx101300));
    gx[(Ai + 3) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(11.25) * gx101201 - std::sqrt(11.25) * gx101021);
    gx[(Ai + 3) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.875) * gx101300 - std::sqrt(16.875) * gx101120);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(4.21875) * gx200210 - std::sqrt(0.46875) * gx200030 +
              std::sqrt(0.46875) * gx020030 - std::sqrt(4.21875) * gx020210);
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gx200111 - std::sqrt(11.25) * gx020111);
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(4.5) * gx200012 -
              (std::sqrt(0.28125) * gx200210 + std::sqrt(0.28125) * gx200030) +
              std::sqrt(0.28125) * gx020030 + std::sqrt(0.28125) * gx020210 -
              std::sqrt(4.5) * gx020012);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.75) * gx200003 - std::sqrt(1.6875) * gx200201 -
              std::sqrt(1.6875) * gx200021 - std::sqrt(0.75) * gx020003 +
              std::sqrt(1.6875) * gx020201 + std::sqrt(1.6875) * gx020021);
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(4.5) * gx200102 -
              (std::sqrt(0.28125) * gx200120 + std::sqrt(0.28125) * gx200300) +
              std::sqrt(0.28125) * gx020300 + std::sqrt(0.28125) * gx020120 -
              std::sqrt(4.5) * gx020102);
    gx[(Ai + 4) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(2.8125) * gx200201 - std::sqrt(2.8125) * gx200021 -
              std::sqrt(2.8125) * gx020201 + std::sqrt(2.8125) * gx020021);
    gx[(Ai + 4) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.46875) * gx200300 - std::sqrt(4.21875) * gx200120 -
              std::sqrt(0.46875) * gx020300 + std::sqrt(4.21875) * gx020120);
    const double c61 = (c26 * c12) / c1 + (2. * c57 + 2. * c19) / c7;
    const double c62 = ae * c41;
    const double c63 = -2. * c62;
    const double c64 = (c27 * c63) / c9 + c21;
    const double c65 = (c64 * c27) / c1 + (c63 + 2. * ae * c29) / c16;
    const double c66 = (c65 * c27) / c1 + (2. * c64 + 2. * ae * c28) / c7;
    const double c67 = (c37 * c12) / c1 + (2. * c35) / c16;
    const double c68 = c8 - (-2. * c62 * c39) / c9;
    const double c69 =
        (c63 / c1 - (-2. * be * c41) / c1) / c7 - (c68 * c39) / c1;
    const double c70 = (c69 * c27) / c1 + (2. * c68 + 2. * ae * c40) / c7;
    const double c71 = (c68 * c27) / c1 + (-4. * c62) / c16;
    const double c72 = 2. * c71;
    const double c73 = (c70 * c27) / c1 + (c72 + c69 + 2. * ae * c42) / c7;
    const double c74 = (c71 * c27) / c1 + (c64 + c68 + 2. * ae * c43) / c7;
    const double c75 = (c57 * c12) / c1 + (c37 + c25) / c7;
    const double c76 = (c74 * c27) / c1 + (c65 + c72 + 2. * ae * c46) / c7;
    const double gy200300 = (c2 * c61 * c63) / c1;
    const double gy200030 = c14 * c66 * c2;
    const double gy200003 = (c34 * c14 * c63) / c1;
    const double gy200210 = c26 * c64 * c2;
    const double gy200201 = (c26 * c63 * c33) / c9;
    const double gy200021 = (c14 * c65 * c33) / c1;
    const double gy200120 = c19 * c65 * c2;
    const double gy200102 = (c32 * c19 * c63) / c1;
    const double gy200012 = c14 * c64 * c32;
    const double gy200111 = (c19 * c64 * c33) / c1;
    const double gy020300 = c67 * c69 * c2;
    const double gy020030 =
        (((c73 * c27) / c1 + (2. * c74 + 2. * c70 + 2. * ae * c45) / c7) * Pi) /
        c1;
    const double gy020003 = c2 * c69 * c34;
    const double gy020210 = c37 * c70 * c2;
    const double gy020201 = (c37 * c69 * c33) / c1;
    const double gy020021 = (c2 * c73 * c33) / c1;
    const double gy020120 = (c2 * c73 * c35) / c1;
    const double gy020102 = (c32 * c69 * c35) / c1;
    const double gy020012 = c2 * c70 * c32;
    const double gy020111 = (c70 * c35 * c33) / c9;
    const double gy002300 = (c49 * c67 * c63) / c1;
    const double gy002030 = c2 * c66 * c49;
    const double gy002003 = (c56 * c2 * c63) / c1;
    const double gy002210 = c37 * c64 * c49;
    const double gy002201 = (c51 * c37 * c63) / c1;
    const double gy002021 = c2 * c65 * c51;
    const double gy002120 = (c49 * c65 * c35) / c1;
    const double gy002102 = (c54 * c35 * c63) / c9;
    const double gy002012 = c2 * c64 * c54;
    const double gy002111 = (c51 * c64 * c35) / c1;
    const double gy110300 = c75 * c68 * c2;
    const double gy110030 = -(c2 * c76 * c4) / c1;
    const double gy110003 = -(c34 * c68 * c4) / c1;
    const double gy110210 = c57 * c71 * c2;
    const double gy110201 = (c57 * c68 * c33) / c1;
    const double gy110021 = (-(c33 * c74 * c4) / c1) / c1;
    const double gy110120 = c23 * c74 * c2;
    const double gy110102 = c23 * c68 * c32;
    const double gy110012 = -(c32 * c71 * c4) / c1;
    const double gy110111 = (c23 * c71 * c33) / c1;
    const double gy101300 = (-(c75 * c63 * c50) / c1) / c1;
    const double gy101030 = (c66 * c4 * c50) / c9;
    const double gy101003 = (-(c60 * -2. * c62 * c4) / c1) / c1;
    const double gy101210 = -(c57 * c64 * c50) / c1;
    const double gy101201 = (c52 * c57 * c63) / c1;
    const double gy101021 = -(c52 * c65 * c4) / c1;
    const double gy101120 = -(c23 * c65 * c50) / c1;
    const double gy101102 = (c55 * c23 * c63) / c1;
    const double gy101012 = -(c55 * c64 * c4) / c1;
    const double gy101111 = c23 * c64 * c52;
    const double gy011300 = -(c67 * c68 * c50) / c1;
    const double gy011030 = -(c2 * c76 * c50) / c1;
    const double gy011003 = c2 * c68 * c60;
    const double gy011210 = -(c37 * c71 * c50) / c1;
    const double gy011201 = c37 * c68 * c52;
    const double gy011021 = c2 * c74 * c52;
    const double gy011120 = (-(c74 * c35 * c50) / c1) / c1;
    const double gy011102 = (c55 * c68 * c35) / c1;
    const double gy011012 = c2 * c71 * c55;
    const double gy011111 = (c52 * c71 * c35) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gy110210 - std::sqrt(1.875) * gy110030);
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gy110111;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gy110012 -
              (std::sqrt(1.125) * gy110210 + std::sqrt(1.125) * gy110030));
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy110003 - std::sqrt(6.75) * gy110201 -
              std::sqrt(6.75) * gy110021);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gy110102 -
              (std::sqrt(1.125) * gy110120 + std::sqrt(1.125) * gy110300));
    gy[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(11.25) * gy110201 - std::sqrt(11.25) * gy110021);
    gy[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.875) * gy110300 - std::sqrt(16.875) * gy110120);
    gy[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gy011210 - std::sqrt(1.875) * gy011030);
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gy011111;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gy011012 -
              (std::sqrt(1.125) * gy011210 + std::sqrt(1.125) * gy011030));
    gy[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy011003 - std::sqrt(6.75) * gy011201 -
              std::sqrt(6.75) * gy011021);
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gy011102 -
              (std::sqrt(1.125) * gy011120 + std::sqrt(1.125) * gy011300));
    gy[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(11.25) * gy011201 - std::sqrt(11.25) * gy011021);
    gy[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.875) * gy011300 - std::sqrt(16.875) * gy011120);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.15625) * gy200030 - std::sqrt(1.40625) * gy200210 +
              std::sqrt(0.15625) * gy020030 - std::sqrt(1.40625) * gy020210 -
              std::sqrt(0.625) * gy002030 + std::sqrt(5.625) * gy002210);
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gy002111 -
              (std::sqrt(3.75) * gy020111 + std::sqrt(3.75) * gy200111));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gy200030 + std::sqrt(0.09375) * gy200210 -
              std::sqrt(1.5) * gy200012 + std::sqrt(0.09375) * gy020030 +
              std::sqrt(0.09375) * gy020210 - std::sqrt(1.5) * gy020012 -
              std::sqrt(0.375) * gy002030 - std::sqrt(0.375) * gy002210 +
              std::sqrt(6.0) * gy002012);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (-0.5 * gy200003 + 0.75 * gy200201 + 0.75 * gy200021 -
              0.5 * gy020003 + 0.75 * gy020201 + 0.75 * gy020021 + gy002003 -
              1.5 * gy002201 - 1.5 * gy002021);
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.09375) * gy200300 + std::sqrt(0.09375) * gy200120 -
              std::sqrt(1.5) * gy200102 + std::sqrt(0.09375) * gy020300 +
              std::sqrt(0.09375) * gy020120 - std::sqrt(1.5) * gy020102 -
              std::sqrt(0.375) * gy002300 - std::sqrt(0.375) * gy002120 +
              std::sqrt(6.0) * gy002102);
    gy[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(0.9375) * gy200021 - std::sqrt(0.9375) * gy200201 -
              std::sqrt(0.9375) * gy020201 + std::sqrt(0.9375) * gy020021 +
              std::sqrt(3.75) * gy002201 - std::sqrt(3.75) * gy002021);
    gy[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.40625) * gy200120 - std::sqrt(0.15625) * gy200300 -
              std::sqrt(0.15625) * gy020300 + std::sqrt(1.40625) * gy020120 +
              std::sqrt(0.625) * gy002300 - std::sqrt(5.625) * gy002120);
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gy101210 - std::sqrt(1.875) * gy101030);
    gy[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gy101111;
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gy101012 -
              (std::sqrt(1.125) * gy101210 + std::sqrt(1.125) * gy101030));
    gy[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy101003 - std::sqrt(6.75) * gy101201 -
              std::sqrt(6.75) * gy101021);
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gy101102 -
              (std::sqrt(1.125) * gy101120 + std::sqrt(1.125) * gy101300));
    gy[(Ai + 3) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(11.25) * gy101201 - std::sqrt(11.25) * gy101021);
    gy[(Ai + 3) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.875) * gy101300 - std::sqrt(16.875) * gy101120);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(4.21875) * gy200210 - std::sqrt(0.46875) * gy200030 +
              std::sqrt(0.46875) * gy020030 - std::sqrt(4.21875) * gy020210);
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gy200111 - std::sqrt(11.25) * gy020111);
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(4.5) * gy200012 -
              (std::sqrt(0.28125) * gy200210 + std::sqrt(0.28125) * gy200030) +
              std::sqrt(0.28125) * gy020030 + std::sqrt(0.28125) * gy020210 -
              std::sqrt(4.5) * gy020012);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.75) * gy200003 - std::sqrt(1.6875) * gy200201 -
              std::sqrt(1.6875) * gy200021 - std::sqrt(0.75) * gy020003 +
              std::sqrt(1.6875) * gy020201 + std::sqrt(1.6875) * gy020021);
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(4.5) * gy200102 -
              (std::sqrt(0.28125) * gy200120 + std::sqrt(0.28125) * gy200300) +
              std::sqrt(0.28125) * gy020300 + std::sqrt(0.28125) * gy020120 -
              std::sqrt(4.5) * gy020102);
    gy[(Ai + 4) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(2.8125) * gy200201 - std::sqrt(2.8125) * gy200021 -
              std::sqrt(2.8125) * gy020201 + std::sqrt(2.8125) * gy020021);
    gy[(Ai + 4) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.46875) * gy200300 - std::sqrt(4.21875) * gy200120 -
              std::sqrt(0.46875) * gy020300 + std::sqrt(4.21875) * gy020120);
    const double c77 = ae * c50;
    const double c78 = -2. * c77;
    const double c79 = (c31 * c78) / c9 + c21;
    const double c80 = (c79 * c31) / c1 + (c78 + 2. * ae * c33) / c16;
    const double c81 = (c80 * c31) / c1 + (2. * c79 + 2. * ae * c32) / c7;
    const double c82 = c8 - (-2. * c77 * c48) / c9;
    const double c83 =
        (c78 / c1 - (-2. * be * c50) / c1) / c7 - (c82 * c48) / c1;
    const double c84 = (c83 * c31) / c1 + (2. * c82 + 2. * ae * c49) / c7;
    const double c85 = (c82 * c31) / c1 + (-4. * c77) / c16;
    const double c86 = 2. * c85;
    const double c87 = (c84 * c31) / c1 + (c86 + c83 + 2. * ae * c51) / c7;
    const double c88 = (c85 * c31) / c1 + (c79 + c82 + 2. * ae * c52) / c7;
    const double c89 = (c88 * c31) / c1 + (c80 + c86 + 2. * ae * c55) / c7;
    const double gz200300 = (c61 * c2 * c78) / c1;
    const double gz200030 = (c14 * c30 * c78) / c1;
    const double gz200003 = c14 * c2 * c81;
    const double gz200210 = (c26 * c29 * c78) / c9;
    const double gz200201 = c26 * c2 * c79;
    const double gz200021 = c14 * c28 * c79;
    const double gz200120 = (c19 * c28 * c78) / c1;
    const double gz200102 = c19 * c2 * c80;
    const double gz200012 = (c80 * c14 * c29) / c1;
    const double gz200111 = (c79 * c19 * c29) / c1;
    const double gz020300 = (c67 * c40 * c78) / c1;
    const double gz020030 = (c2 * c47 * c78) / c1;
    const double gz020003 = c2 * c40 * c81;
    const double gz020210 = (c37 * c42 * c78) / c1;
    const double gz020201 = c37 * c40 * c79;
    const double gz020021 = c2 * c45 * c79;
    const double gz020120 = (c45 * c35 * c78) / c9;
    const double gz020102 = (c80 * c40 * c35) / c1;
    const double gz020012 = c2 * c42 * c80;
    const double gz020111 = (c79 * c42 * c35) / c1;
    const double gz002300 = c67 * c2 * c83;
    const double gz002030 = c2 * c30 * c83;
    const double gz002003 =
        (((c87 * c31) / c1 + (2. * c88 + 2. * c84 + 2. * ae * c54) / c7) * Pi) /
        c1;
    const double gz002210 = (c83 * c37 * c29) / c1;
    const double gz002201 = c37 * c2 * c84;
    const double gz002021 = c2 * c28 * c84;
    const double gz002120 = (c83 * c28 * c35) / c1;
    const double gz002102 = (c87 * c12 * Pi) / c9;
    const double gz002012 = (c87 * c27 * Pi) / c9;
    const double gz002111 = (c84 * c35 * c29) / c9;
    const double gz110300 = (-(-2. * c77 * c75 * c41) / c1) / c1;
    const double gz110030 = (-(-2. * c77 * c59 * c4) / c1) / c1;
    const double gz110003 = (c81 * c4 * c41) / c9;
    const double gz110210 = (c57 * c43 * c78) / c1;
    const double gz110201 = -(c79 * c57 * c41) / c1;
    const double gz110021 = -(c79 * c46 * c4) / c1;
    const double gz110120 = (c23 * c46 * c78) / c1;
    const double gz110102 = -(c80 * c23 * c41) / c1;
    const double gz110012 = -(c80 * c43 * c4) / c1;
    const double gz110111 = c23 * c43 * c79;
    const double gz101300 = c75 * c2 * c82;
    const double gz101030 = -(c82 * c30 * c4) / c1;
    const double gz101003 = -(c89 * c3 * Pi) / c9;
    const double gz101210 = (c82 * c57 * c29) / c1;
    const double gz101201 = c57 * c2 * c85;
    const double gz101021 = -(c85 * c28 * c4) / c1;
    const double gz101120 = c23 * c28 * c82;
    const double gz101102 = c23 * c2 * c88;
    const double gz101012 = (-(c88 * c29 * c4) / c1) / c1;
    const double gz101111 = (c85 * c23 * c29) / c1;
    const double gz011300 = -(c82 * c67 * c41) / c1;
    const double gz011030 = c2 * c59 * c82;
    const double gz011003 = -(c89 * c39 * Pi) / c9;
    const double gz011210 = c37 * c43 * c82;
    const double gz011201 = -(c85 * c37 * c41) / c1;
    const double gz011021 = c2 * c46 * c85;
    const double gz011120 = (c82 * c46 * c35) / c1;
    const double gz011102 = (-(c88 * c35 * c41) / c1) / c1;
    const double gz011012 = c2 * c43 * c88;
    const double gz011111 = (c85 * c43 * c35) / c1;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gz110210 - std::sqrt(1.875) * gz110030);
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gz110111;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gz110012 -
              (std::sqrt(1.125) * gz110210 + std::sqrt(1.125) * gz110030));
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz110003 - std::sqrt(6.75) * gz110201 -
              std::sqrt(6.75) * gz110021);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gz110102 -
              (std::sqrt(1.125) * gz110120 + std::sqrt(1.125) * gz110300));
    gz[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(11.25) * gz110201 - std::sqrt(11.25) * gz110021);
    gz[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.875) * gz110300 - std::sqrt(16.875) * gz110120);
    gz[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gz011210 - std::sqrt(1.875) * gz011030);
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gz011111;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gz011012 -
              (std::sqrt(1.125) * gz011210 + std::sqrt(1.125) * gz011030));
    gz[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz011003 - std::sqrt(6.75) * gz011201 -
              std::sqrt(6.75) * gz011021);
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gz011102 -
              (std::sqrt(1.125) * gz011120 + std::sqrt(1.125) * gz011300));
    gz[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(11.25) * gz011201 - std::sqrt(11.25) * gz011021);
    gz[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.875) * gz011300 - std::sqrt(16.875) * gz011120);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.15625) * gz200030 - std::sqrt(1.40625) * gz200210 +
              std::sqrt(0.15625) * gz020030 - std::sqrt(1.40625) * gz020210 -
              std::sqrt(0.625) * gz002030 + std::sqrt(5.625) * gz002210);
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gz002111 -
              (std::sqrt(3.75) * gz020111 + std::sqrt(3.75) * gz200111));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gz200030 + std::sqrt(0.09375) * gz200210 -
              std::sqrt(1.5) * gz200012 + std::sqrt(0.09375) * gz020030 +
              std::sqrt(0.09375) * gz020210 - std::sqrt(1.5) * gz020012 -
              std::sqrt(0.375) * gz002030 - std::sqrt(0.375) * gz002210 +
              std::sqrt(6.0) * gz002012);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (-0.5 * gz200003 + 0.75 * gz200201 + 0.75 * gz200021 -
              0.5 * gz020003 + 0.75 * gz020201 + 0.75 * gz020021 + gz002003 -
              1.5 * gz002201 - 1.5 * gz002021);
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.09375) * gz200300 + std::sqrt(0.09375) * gz200120 -
              std::sqrt(1.5) * gz200102 + std::sqrt(0.09375) * gz020300 +
              std::sqrt(0.09375) * gz020120 - std::sqrt(1.5) * gz020102 -
              std::sqrt(0.375) * gz002300 - std::sqrt(0.375) * gz002120 +
              std::sqrt(6.0) * gz002102);
    gz[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(0.9375) * gz200021 - std::sqrt(0.9375) * gz200201 -
              std::sqrt(0.9375) * gz020201 + std::sqrt(0.9375) * gz020021 +
              std::sqrt(3.75) * gz002201 - std::sqrt(3.75) * gz002021);
    gz[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.40625) * gz200120 - std::sqrt(0.15625) * gz200300 -
              std::sqrt(0.15625) * gz020300 + std::sqrt(1.40625) * gz020120 +
              std::sqrt(0.625) * gz002300 - std::sqrt(5.625) * gz002120);
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gz101210 - std::sqrt(1.875) * gz101030);
    gz[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gz101111;
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gz101012 -
              (std::sqrt(1.125) * gz101210 + std::sqrt(1.125) * gz101030));
    gz[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz101003 - std::sqrt(6.75) * gz101201 -
              std::sqrt(6.75) * gz101021);
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gz101102 -
              (std::sqrt(1.125) * gz101120 + std::sqrt(1.125) * gz101300));
    gz[(Ai + 3) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(11.25) * gz101201 - std::sqrt(11.25) * gz101021);
    gz[(Ai + 3) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(1.875) * gz101300 - std::sqrt(16.875) * gz101120);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(4.21875) * gz200210 - std::sqrt(0.46875) * gz200030 +
              std::sqrt(0.46875) * gz020030 - std::sqrt(4.21875) * gz020210);
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gz200111 - std::sqrt(11.25) * gz020111);
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(4.5) * gz200012 -
              (std::sqrt(0.28125) * gz200210 + std::sqrt(0.28125) * gz200030) +
              std::sqrt(0.28125) * gz020030 + std::sqrt(0.28125) * gz020210 -
              std::sqrt(4.5) * gz020012);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.75) * gz200003 - std::sqrt(1.6875) * gz200201 -
              std::sqrt(1.6875) * gz200021 - std::sqrt(0.75) * gz020003 +
              std::sqrt(1.6875) * gz020201 + std::sqrt(1.6875) * gz020021);
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(4.5) * gz200102 -
              (std::sqrt(0.28125) * gz200120 + std::sqrt(0.28125) * gz200300) +
              std::sqrt(0.28125) * gz020300 + std::sqrt(0.28125) * gz020120 -
              std::sqrt(4.5) * gz020102);
    gz[(Ai + 4) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(2.8125) * gz200201 - std::sqrt(2.8125) * gz200021 -
              std::sqrt(2.8125) * gz020201 + std::sqrt(2.8125) * gz020021);
    gz[(Ai + 4) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.46875) * gz200300 - std::sqrt(4.21875) * gz200120 -
              std::sqrt(0.46875) * gz020300 + std::sqrt(4.21875) * gz020120);
}
