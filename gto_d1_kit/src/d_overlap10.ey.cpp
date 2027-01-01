/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_22(double ae,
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
    const double c18 = (c14 * c12) / c1 + (-2. * c4) / c16;
    const double c19 = ae * yAB;
    const double c20 = (c2 * std::pow(c19, 2)) / c9 + c13;
    const double c21 = ae * zAB;
    const double c22 = (c2 * std::pow(c21, 2)) / c9 + c13;
    const double c23 = c2 * c19;
    const double c24 = c2 * c21;
    const double c25 = (2. * ae * c2) / c7;
    const double c26 = (c12 * c6) / c9 + c25;
    const double c27 = c2 * c12;
    const double c28 = (c26 * c12) / c1 + (c6 + 2. * ae * c27) / c16;
    const double c29 = be * yAB;
    const double c30 = (c2 * std::pow(c29, 2)) / c9 + c13;
    const double c31 = c2 * c29;
    const double c32 = (c30 * c19) / c1 + (-2. * c31) / c16;
    const double c33 = c13 - (c19 * c31) / c9;
    const double c34 = (c32 * c19) / c1 + (2. * c33 + c30) / c7;
    const double c35 = be * zAB;
    const double c36 = (c2 * std::pow(c35, 2)) / c9 + c13;
    const double c37 = c2 * c35;
    const double c38 = (c36 * c21) / c1 + (-2. * c37) / c16;
    const double c39 = c13 - (c21 * c37) / c9;
    const double c40 = (c38 * c21) / c1 + (2. * c39 + c36) / c7;
    const double c41 = c13 - (c12 * c4) / c9;
    const double c42 = (c17 * c12) / c1 + (c26 + c10 + 2. * ae * c41) / c7;
    const double c43 = (c33 * c19) / c1 + (c23 / c1 - c31 / c1) / c7;
    const double c44 = (c39 * c21) / c1 + (c24 / c1 - c37 / c1) / c7;
    const double gx200200 =
        (((c15 * c12) / c1 + (2. * c17 + c11 + 2. * ae * c18) / c7) * Pi) / c1;
    const double gx200020 = c11 * c20 * c2;
    const double gx200002 = c11 * c2 * c22;
    const double gx200110 = (c2 * c15 * c23) / c1;
    const double gx200101 = (c15 * c2 * c24) / c1;
    const double gx200011 = (c11 * c23 * c24) / c9;
    const double gx020200 = c28 * c30 * c2;
    const double gx020020 = (c2 * c34 * c6) / c1;
    const double gx020002 = (c22 * c30 * c6) / c1;
    const double gx020110 = c26 * c32 * c2;
    const double gx020101 = (c26 * c30 * c24) / c1;
    const double gx020011 = (c32 * c6 * c24) / c9;
    const double gx002200 = c28 * c2 * c36;
    const double gx002020 = (c36 * c20 * c6) / c1;
    const double gx002002 = (c40 * c2 * c6) / c1;
    const double gx002110 = (c36 * c26 * c23) / c1;
    const double gx002101 = c26 * c2 * c38;
    const double gx002011 = (c38 * -2. * c5 * c23) / c9;
    const double gx110200 = -(c2 * c42 * c31) / c1;
    const double gx110020 = c10 * c43 * c2;
    const double gx110002 = -(c22 * c10 * c31) / c1;
    const double gx110110 = c17 * c33 * c2;
    const double gx110101 = (-(c24 * c17 * c31) / c1) / c1;
    const double gx110011 = (c10 * c33 * c24) / c1;
    const double gx101200 = -(c42 * c2 * c37) / c1;
    const double gx101020 = -(c10 * c20 * c37) / c1;
    const double gx101002 = c10 * c2 * c44;
    const double gx101110 = (-(c17 * c23 * c37) / c1) / c1;
    const double gx101101 = c17 * c2 * c39;
    const double gx101011 = (c39 * c10 * c23) / c1;
    const double gx011200 = (c28 * c31 * c37) / c9;
    const double gx011020 = (-(c43 * c6 * c37) / c1) / c1;
    const double gx011002 = (-(c44 * -2. * c5 * c31) / c1) / c1;
    const double gx011110 = -(c26 * c33 * c37) / c1;
    const double gx011101 = -(c39 * c26 * c31) / c1;
    const double gx011011 = (c39 * c33 * c6) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gx110110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gx110011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gx110002 -
              (std::sqrt(0.75) * gx110020 + std::sqrt(0.75) * gx110200));
    gx[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gx110101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gx110200 - std::sqrt(2.25) * gx110020);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gx011110;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gx011011;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gx011002 -
              (std::sqrt(0.75) * gx011020 + std::sqrt(0.75) * gx011200));
    gx[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gx011101;
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gx011200 - std::sqrt(2.25) * gx011020);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gx002110 -
              (std::sqrt(0.75) * gx020110 + std::sqrt(0.75) * gx200110));
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gx002011 -
              (std::sqrt(0.75) * gx020011 + std::sqrt(0.75) * gx200011));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (0.25 * gx200200 + 0.25 * gx200020 - 0.5 * gx200002 +
              0.25 * gx020200 + 0.25 * gx020020 - 0.5 * gx020002 -
              0.5 * gx002200 - 0.5 * gx002020 + gx002002);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx002101 -
              (std::sqrt(0.75) * gx020101 + std::sqrt(0.75) * gx200101));
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.1875) * gx200020 - std::sqrt(0.1875) * gx200200 -
              std::sqrt(0.1875) * gx020200 + std::sqrt(0.1875) * gx020020 +
              std::sqrt(0.75) * gx002200 - std::sqrt(0.75) * gx002020);
    gx[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gx101110;
    gx[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gx101011;
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gx101002 -
              (std::sqrt(0.75) * gx101020 + std::sqrt(0.75) * gx101200));
    gx[(Ai + 3) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gx101101;
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gx101200 - std::sqrt(2.25) * gx101020);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(2.25) * gx200110 - std::sqrt(2.25) * gx020110);
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(2.25) * gx200011 - std::sqrt(2.25) * gx020011);
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gx200002 -
              (std::sqrt(0.1875) * gx200020 + std::sqrt(0.1875) * gx200200) +
              std::sqrt(0.1875) * gx020200 + std::sqrt(0.1875) * gx020020 -
              std::sqrt(0.75) * gx020002);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(2.25) * gx200101 - std::sqrt(2.25) * gx020101);
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.5625) * gx200200 - std::sqrt(0.5625) * gx200020 -
              std::sqrt(0.5625) * gx020200 + std::sqrt(0.5625) * gx020020);
    const double c45 = (c18 * c12) / c1 + (2. * c41 + c14) / c7;
    const double c46 = ae * c31;
    const double c47 = -2. * c46;
    const double c48 = (c19 * c47) / c9 + c25;
    const double c49 = (c48 * c19) / c1 + (c47 + 2. * ae * c23) / c16;
    const double c50 = (c2 * std::pow(c12, 2)) / c9 + c13;
    const double c51 = c8 - (-2. * c46 * c29) / c9;
    const double c52 =
        (c47 / c1 - (-2. * be * c31) / c1) / c7 - (c51 * c29) / c1;
    const double c53 = (c52 * c19) / c1 + (2. * c51 + 2. * ae * c30) / c7;
    const double c54 = (c51 * c19) / c1 + (-4. * c46) / c16;
    const double c55 = (c41 * c12) / c1 + (c27 / c1 - c4 / c1) / c7;
    const double c56 = (c54 * c19) / c1 + (c48 + c51 + 2. * ae * c33) / c7;
    const double gy200200 = (c2 * c45 * c47) / c1;
    const double gy200020 = c14 * c49 * c2;
    const double gy200002 = (c22 * c14 * c47) / c1;
    const double gy200110 = c18 * c48 * c2;
    const double gy200101 = (c18 * c47 * c24) / c9;
    const double gy200011 = (c14 * c48 * c24) / c1;
    const double gy020200 = c50 * c52 * c2;
    const double gy020020 =
        (((c53 * c19) / c1 + (2. * c54 + c52 + 2. * ae * c32) / c7) * Pi) / c1;
    const double gy020002 = c2 * c52 * c22;
    const double gy020110 = (c2 * c53 * c27) / c1;
    const double gy020101 = (c52 * c27 * c24) / c9;
    const double gy020011 = (c2 * c53 * c24) / c1;
    const double gy002200 = (c36 * c50 * c47) / c1;
    const double gy002020 = c2 * c49 * c36;
    const double gy002002 = (c40 * c2 * c47) / c1;
    const double gy002110 = (c36 * c48 * c27) / c1;
    const double gy002101 = (c38 * c27 * c47) / c9;
    const double gy002011 = c2 * c48 * c38;
    const double gy110200 = c55 * c51 * c2;
    const double gy110020 = -(c2 * c56 * c4) / c1;
    const double gy110002 = -(c22 * c51 * c4) / c1;
    const double gy110110 = c41 * c54 * c2;
    const double gy110101 = (c41 * c51 * c24) / c1;
    const double gy110011 = (-(c24 * c54 * c4) / c1) / c1;
    const double gy101200 = (-(c55 * c47 * c37) / c1) / c1;
    const double gy101020 = (c49 * c4 * c37) / c9;
    const double gy101002 = (-(c44 * -2. * c46 * c4) / c1) / c1;
    const double gy101110 = -(c41 * c48 * c37) / c1;
    const double gy101101 = (c39 * c41 * c47) / c1;
    const double gy101011 = -(c39 * c48 * c4) / c1;
    const double gy011200 = -(c50 * c51 * c37) / c1;
    const double gy011020 = -(c2 * c56 * c37) / c1;
    const double gy011002 = c2 * c51 * c44;
    const double gy011110 = (-(c54 * c27 * c37) / c1) / c1;
    const double gy011101 = (c39 * c51 * c27) / c1;
    const double gy011011 = c2 * c54 * c39;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gy110110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gy110011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gy110002 -
              (std::sqrt(0.75) * gy110020 + std::sqrt(0.75) * gy110200));
    gy[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gy110101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gy110200 - std::sqrt(2.25) * gy110020);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gy011110;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gy011011;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gy011002 -
              (std::sqrt(0.75) * gy011020 + std::sqrt(0.75) * gy011200));
    gy[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gy011101;
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gy011200 - std::sqrt(2.25) * gy011020);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gy002110 -
              (std::sqrt(0.75) * gy020110 + std::sqrt(0.75) * gy200110));
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gy002011 -
              (std::sqrt(0.75) * gy020011 + std::sqrt(0.75) * gy200011));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (0.25 * gy200200 + 0.25 * gy200020 - 0.5 * gy200002 +
              0.25 * gy020200 + 0.25 * gy020020 - 0.5 * gy020002 -
              0.5 * gy002200 - 0.5 * gy002020 + gy002002);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy002101 -
              (std::sqrt(0.75) * gy020101 + std::sqrt(0.75) * gy200101));
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.1875) * gy200020 - std::sqrt(0.1875) * gy200200 -
              std::sqrt(0.1875) * gy020200 + std::sqrt(0.1875) * gy020020 +
              std::sqrt(0.75) * gy002200 - std::sqrt(0.75) * gy002020);
    gy[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gy101110;
    gy[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gy101011;
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gy101002 -
              (std::sqrt(0.75) * gy101020 + std::sqrt(0.75) * gy101200));
    gy[(Ai + 3) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gy101101;
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gy101200 - std::sqrt(2.25) * gy101020);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(2.25) * gy200110 - std::sqrt(2.25) * gy020110);
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(2.25) * gy200011 - std::sqrt(2.25) * gy020011);
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gy200002 -
              (std::sqrt(0.1875) * gy200020 + std::sqrt(0.1875) * gy200200) +
              std::sqrt(0.1875) * gy020200 + std::sqrt(0.1875) * gy020020 -
              std::sqrt(0.75) * gy020002);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(2.25) * gy200101 - std::sqrt(2.25) * gy020101);
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.5625) * gy200200 - std::sqrt(0.5625) * gy200020 -
              std::sqrt(0.5625) * gy020200 + std::sqrt(0.5625) * gy020020);
    const double c57 = ae * c37;
    const double c58 = -2. * c57;
    const double c59 = (c21 * c58) / c9 + c25;
    const double c60 = (c59 * c21) / c1 + (c58 + 2. * ae * c24) / c16;
    const double c61 = c8 - (-2. * c57 * c35) / c9;
    const double c62 =
        (c58 / c1 - (-2. * be * c37) / c1) / c7 - (c61 * c35) / c1;
    const double c63 = (c62 * c21) / c1 + (2. * c61 + 2. * ae * c36) / c7;
    const double c64 = (c61 * c21) / c1 + (-4. * c57) / c16;
    const double c65 = (c64 * c21) / c1 + (c59 + c61 + 2. * ae * c39) / c7;
    const double gz200200 = (c45 * c2 * c58) / c1;
    const double gz200020 = (c14 * c20 * c58) / c1;
    const double gz200002 = c14 * c2 * c60;
    const double gz200110 = (c18 * c23 * c58) / c9;
    const double gz200101 = c18 * c2 * c59;
    const double gz200011 = (c59 * c14 * c23) / c1;
    const double gz020200 = (c50 * c30 * c58) / c1;
    const double gz020020 = (c2 * c34 * c58) / c1;
    const double gz020002 = c2 * c30 * c60;
    const double gz020110 = (c32 * c27 * c58) / c9;
    const double gz020101 = (c59 * c30 * c27) / c1;
    const double gz020011 = c2 * c32 * c59;
    const double gz002200 = c50 * c2 * c62;
    const double gz002020 = c2 * c20 * c62;
    const double gz002002 =
        (((c63 * c21) / c1 + (2. * c64 + c62 + 2. * ae * c38) / c7) * Pi) / c1;
    const double gz002110 = (c62 * c27 * c23) / c9;
    const double gz002101 = (c63 * c12 * Pi) / c9;
    const double gz002011 = (c63 * c19 * Pi) / c9;
    const double gz110200 = (-(-2. * c57 * c55 * c31) / c1) / c1;
    const double gz110020 = (-(-2. * c57 * c43 * c4) / c1) / c1;
    const double gz110002 = (c60 * c4 * c31) / c9;
    const double gz110110 = (c41 * c33 * c58) / c1;
    const double gz110101 = -(c59 * c41 * c31) / c1;
    const double gz110011 = -(c59 * c33 * c4) / c1;
    const double gz101200 = c55 * c2 * c61;
    const double gz101020 = -(c61 * c20 * c4) / c1;
    const double gz101002 = -(c65 * c3 * Pi) / c9;
    const double gz101110 = (c61 * c41 * c23) / c1;
    const double gz101101 = c41 * c2 * c64;
    const double gz101011 = (-(c64 * c23 * c4) / c1) / c1;
    const double gz011200 = -(c61 * c50 * c31) / c1;
    const double gz011020 = c2 * c43 * c61;
    const double gz011002 = -(c65 * c29 * Pi) / c9;
    const double gz011110 = (c61 * c33 * c27) / c1;
    const double gz011101 = (-(c64 * c27 * c31) / c1) / c1;
    const double gz011011 = c2 * c33 * c64;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gz110110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gz110011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gz110002 -
              (std::sqrt(0.75) * gz110020 + std::sqrt(0.75) * gz110200));
    gz[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gz110101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gz110200 - std::sqrt(2.25) * gz110020);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gz011110;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gz011011;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gz011002 -
              (std::sqrt(0.75) * gz011020 + std::sqrt(0.75) * gz011200));
    gz[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gz011101;
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gz011200 - std::sqrt(2.25) * gz011020);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gz002110 -
              (std::sqrt(0.75) * gz020110 + std::sqrt(0.75) * gz200110));
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gz002011 -
              (std::sqrt(0.75) * gz020011 + std::sqrt(0.75) * gz200011));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (0.25 * gz200200 + 0.25 * gz200020 - 0.5 * gz200002 +
              0.25 * gz020200 + 0.25 * gz020020 - 0.5 * gz020002 -
              0.5 * gz002200 - 0.5 * gz002020 + gz002002);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz002101 -
              (std::sqrt(0.75) * gz020101 + std::sqrt(0.75) * gz200101));
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.1875) * gz200020 - std::sqrt(0.1875) * gz200200 -
              std::sqrt(0.1875) * gz020200 + std::sqrt(0.1875) * gz020020 +
              std::sqrt(0.75) * gz002200 - std::sqrt(0.75) * gz002020);
    gz[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gz101110;
    gz[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gz101011;
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gz101002 -
              (std::sqrt(0.75) * gz101020 + std::sqrt(0.75) * gz101200));
    gz[(Ai + 3) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gz101101;
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gz101200 - std::sqrt(2.25) * gz101020);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(2.25) * gz200110 - std::sqrt(2.25) * gz020110);
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(2.25) * gz200011 - std::sqrt(2.25) * gz020011);
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gz200002 -
              (std::sqrt(0.1875) * gz200020 + std::sqrt(0.1875) * gz200200) +
              std::sqrt(0.1875) * gz020200 + std::sqrt(0.1875) * gz020020 -
              std::sqrt(0.75) * gz020002);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(2.25) * gz200101 - std::sqrt(2.25) * gz020101);
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.5625) * gz200200 - std::sqrt(0.5625) * gz200020 -
              std::sqrt(0.5625) * gz020200 + std::sqrt(0.5625) * gz020020);
}
