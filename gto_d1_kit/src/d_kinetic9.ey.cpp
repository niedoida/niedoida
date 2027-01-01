/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_21(double ae,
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
    const double c7 = be * c6;
    const double c8 = 2. * c1;
    const double c9 = (-2. * be * c2) / c8;
    const double c10 = std::pow(c1, 2);
    const double c11 = c9 - (-2. * c5 * c3) / c10;
    const double c12 = ae * c11;
    const double c13 = (-(4. * c7) / c1) / c8 - (2. * c12 * c3) / c1;
    const double c14 = ae * c13;
    const double c15 = 2. * c12;
    const double c16 = (-6. * be * c15) / c8 - (2. * c14 * c3) / c1;
    const double c17 = (2. * c14 - 6. * be * c13) / c8 - (c16 * c3) / c1;
    const double c18 = ae * xAB;
    const double c19 = (c6 / c1 - (-2. * be * c4) / c1) / c8 - (c11 * c3) / c1;
    const double c20 = c2 / c8;
    const double c21 = (c2 * std::pow(c3, 2)) / c10 + c20;
    const double c22 = 2. * ae * c21;
    const double c23 = (c19 * c18) / c1 + (2. * c11 + c22) / c8;
    const double c24 = std::pow(ae, 2);
    const double c25 = be * yAB;
    const double c26 = 2. * c1;
    const double c27 = 1. / c26;
    const double c28 = ae - 2. * c24 * (std::pow(c25 / c1, 2) + c27);
    const double c29 = c28 * c2;
    const double c30 = be * zAB;
    const double c31 = (ae - 2. * c24 * (std::pow(c30 / c1, 2) + c27)) * c2;
    const double c32 = ae * yAB;
    const double c33 = c2 * c32;
    const double c34 = (c29 * c32) / c1 + (ae * 2. * be * c33) / c10;
    const double c35 = ae * zAB;
    const double c36 = c2 * c35;
    const double c37 = (c31 * c35) / c1 + (ae * 2. * be * c36) / c10;
    const double c38 = (2. * c14 * c18) / c1 + (6. * ae * c15) / c8;
    const double c39 = (c2 * std::pow(c25, 2)) / c10 + c20;
    const double c40 = (2. * ae * c2) / c8;
    const double c41 = (c18 * c6) / c10 + c40;
    const double c42 = c29 / c26;
    const double c43 = c2 * c25;
    const double c44 = ae * c43;
    const double c45 = -2. * c44;
    const double c46 = be * c45;
    const double c47 = c46 / c10 - (c29 * c25) / c1;
    const double c48 = 2. * ae * c39;
    const double c49 = c42 - (c47 * c25) / c1 + ((c48 - c2) * be) / c1;
    const double c50 = 2. * c10;
    const double c51 = (c39 * c32) / c1 + (-2. * c43) / c50;
    const double c52 = c49 * c32 + c47 + 2. * be * c51 * ae;
    const double c53 = (c2 * std::pow(c30, 2)) / c10 + c20;
    const double c54 = c31 / c26;
    const double c55 = c2 * c30;
    const double c56 = ae * c55;
    const double c57 = -2. * c56;
    const double c58 = be * c57;
    const double c59 = c58 / c10 - (c31 * c30) / c1;
    const double c60 = 2. * ae * c53;
    const double c61 = c54 - (c59 * c30) / c1 + ((c60 - c2) * be) / c1;
    const double c62 = (c53 * c35) / c1 + (-2. * c55) / c50;
    const double c63 = c61 * c35 + c59 + 2. * be * c62 * ae;
    const double c64 = (c16 * c18) / c1 + (8. * c14) / c8;
    const double c65 = (c11 * c18) / c1 + (-4. * c5) / c50;
    const double c66 = c20 - (c32 * c43) / c10;
    const double c67 = (c47 * c32) / c1 + c42 + (2. * be * c66 * ae) / c1;
    const double c68 = c20 - (c35 * c55) / c10;
    const double c69 = (c59 * c35) / c1 + c54 + (2. * be * c68 * ae) / c1;
    const double gx200100 =
        (-0.5 *
         ((c17 * c18) / c1 +
          (2. * c16 +
           6. * ae * ((c15 - 4. * be * c11) / c8 - (c13 * c3) / c1)) /
              c8) *
         Pi) /
            c1 +
        c23 * c29 * c2 + c23 * c2 * c31;
    const double gx200010 =
        (c2 * -0.5 * c17 * c33) / c1 + c19 * c34 * c2 + (c31 * c19 * c33) / c1;
    const double gx200001 =
        (-0.5 * c17 * c2 * c36 + c19 * c29 * c36) / c1 + c19 * c2 * c37;
    const double gx020100 =
        -0.5 * c38 * c39 * c2 + c41 * c49 * c2 + c41 * c39 * c31;
    const double gx020010 =
        (c2 * -2. * c5 * c52) / c10 - c14 * c51 * c2 + (c31 * c51 * c6) / c1;
    const double gx020001 =
        (c49 * c6 * c36) / c10 - (c14 * c39 * c36) / c1 + (c37 * c39 * c6) / c1;
    const double gx002100 =
        -0.5 * c38 * c2 * c53 + c41 * c29 * c53 + c41 * c2 * c61;
    const double gx002010 = (c53 * c34 * c6) / c1 - (c53 * c14 * c33) / c1 +
                            (c61 * -2. * c5 * c33) / c10;
    const double gx002001 =
        (c62 * c29 * c6) / c1 - c14 * c2 * c62 + (c2 * c6 * c63) / c10;
    const double gx110100 =
        (c2 * 0.5 * c64 * c43) / c1 + c65 * c47 * c2 - (c31 * c65 * c43) / c1;
    const double gx110010 =
        -0.5 * c16 * c66 * c2 + c11 * c67 * c2 + c11 * c66 * c31;
    const double gx110001 = (0.5 * c16 * c43 * c36) / c10 +
                            (c11 * c47 * c36) / c1 - (c37 * c11 * c43) / c1;
    const double gx101100 =
        (0.5 * c64 * c2 * c55) / c1 - (c65 * c29 * c55) / c1 + c65 * c2 * c59;
    const double gx101010 =
        (c59 * c11 * c33) / c1 -
        ((c11 * c34 * c55) / c1 + (-0.5 * c16 * c33 * c55) / c10);
    const double gx101001 =
        -0.5 * c16 * c2 * c68 + c11 * c29 * c68 + c11 * c2 * c69;
    const double gx011100 = -((c59 * c41 * c43) / c1 + (c41 * c47 * c55) / c1 +
                              (0.5 * c38 * c43 * c55) / c10);
    const double gx011010 =
        (c14 * c66 * c55) / c1 - (c67 * c6 * c55) / c10 + (c59 * c66 * c6) / c1;
    const double gx011001 =
        (c68 * c14 * c43 + c68 * c47 * c6) / c1 - (c69 * -2. * c5 * c43) / c10;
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
    const double c70 = ae - 2. * c24 * (std::pow(c3 / c1, 2) + c27);
    const double c71 = c70 * c2;
    const double c72 = c71 / c26;
    const double c73 = c7 / c10 - (c71 * c3) / c1;
    const double c74 = c72 - (c73 * c3) / c1 + ((c22 - c2) * be) / c1;
    const double c75 = (c21 * c18) / c1 + (-2. * c4) / c50;
    const double c76 = c74 * c18 + c73 + 2. * be * c75 * ae;
    const double c77 = c9 - (-2. * c44 * c25) / c10;
    const double c78 = ae * c77;
    const double c79 = (-(4. * c46) / c1) / c8 - (2. * c78 * c25) / c1;
    const double c80 = ae * c79;
    const double c81 = (c32 * c45) / c10 + c40;
    const double c82 = 2. * c78;
    const double c83 = (2. * c80 * c32) / c1 + (6. * ae * c82) / c8;
    const double c84 = -0.5 * c83;
    const double c85 = c2 * c18;
    const double c86 = (c71 * c18) / c1 + (ae * 2. * be * c85) / c10;
    const double c87 =
        (c45 / c1 - (-2. * be * c43) / c1) / c8 - (c77 * c25) / c1;
    const double c88 = (-6. * be * c82) / c8 - (2. * c80 * c25) / c1;
    const double c89 = (2. * c80 - 6. * be * c79) / c8 - (c88 * c25) / c1;
    const double c90 = (c87 * c32) / c1 + (2. * c77 + c48) / c8;
    const double c91 = c20 - (c18 * c4) / c10;
    const double c92 = (c73 * c18) / c1 + c72 + (2. * be * c91 * ae) / c1;
    const double c93 = -0.5 * c88;
    const double c94 = (c77 * c32) / c1 + (-4. * c44) / c50;
    const double c95 = (c88 * c32) / c1 + (8. * c80) / c8;
    const double gy200100 =
        (c2 * c76 * c45) / c10 - c75 * c80 * c2 + (c31 * c75 * c45) / c1;
    const double gy200010 = c74 * c81 * c2 + c21 * c84 * c2 + c21 * c81 * c31;
    const double gy200001 = (c74 * c45 * c36) / c10 - (c21 * c80 * c36) / c1 +
                            (c37 * c21 * c45) / c1;
    const double gy020100 =
        c86 * c87 * c2 + (c2 * -0.5 * c89 * c85) / c1 + (c31 * c87 * c85) / c1;
    const double gy020010 =
        c71 * c90 * c2 +
        (-0.5 *
         ((c89 * c32) / c1 +
          (2. * c88 +
           6. * ae * ((c82 - 4. * be * c77) / c8 - (c79 * c25) / c1)) /
              c8) *
         Pi) /
            c1 +
        c2 * c90 * c31;
    const double gy020001 =
        (c71 * c87 * c36 + c2 * -0.5 * c89 * c36) / c1 + c2 * c87 * c37;
    const double gy002100 = (c53 * c86 * c45) / c1 - (c53 * c80 * c85) / c1 +
                            (c61 * c85 * c45) / c10;
    const double gy002010 = c71 * c81 * c53 + c2 * c84 * c53 + c2 * c81 * c61;
    const double gy002001 =
        (c62 * c71 * c45) / c1 - c2 * c80 * c62 + (c2 * c45 * c63) / c10;
    const double gy110100 = c92 * c77 * c2 + c91 * c93 * c2 + c91 * c77 * c31;
    const double gy110010 =
        c73 * c94 * c2 - (c2 * -0.5 * c95 * c4) / c1 - (c31 * c94 * c4) / c1;
    const double gy110001 = (c73 * c77 * c36) / c1 -
                            (c36 * -0.5 * c88 * c4) / c10 -
                            (c37 * c77 * c4) / c1;
    const double gy101100 = (c91 * c80 * c55) / c1 - (c92 * c45 * c55) / c10 +
                            (c59 * c91 * c45) / c1;
    const double gy101010 = (-0.5 * c83 * c4 * c55) / c10 -
                            (c73 * c81 * c55) / c1 - (c59 * c81 * c4) / c1;
    const double gy101001 =
        (c68 * c73 * c45 + c68 * c80 * c4) / c1 - (c69 * -2. * c44 * c4) / c10;
    const double gy011100 = (-(-0.5 * c88 * c85 * c55) / c1) / c1 -
                            (c86 * c77 * c55) / c1 + (c59 * c77 * c85) / c1;
    const double gy011010 =
        c2 * c94 * c59 - (c2 * -0.5 * c95 * c55 + c71 * c94 * c55) / c1;
    const double gy011001 = c71 * c77 * c68 + c2 * c93 * c68 + c2 * c77 * c69;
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
    const double c96 = c9 - (-2. * c56 * c30) / c10;
    const double c97 = ae * c96;
    const double c98 = (-(4. * c58) / c1) / c8 - (2. * c97 * c30) / c1;
    const double c99 = ae * c98;
    const double c100 = (c35 * c57) / c10 + c40;
    const double c101 = 2. * c97;
    const double c102 = (2. * c99 * c35) / c1 + (6. * ae * c101) / c8;
    const double c103 = -0.5 * c102;
    const double c104 =
        (c57 / c1 - (-2. * be * c55) / c1) / c8 - (c96 * c30) / c1;
    const double c105 = (-6. * be * c101) / c8 - (2. * c99 * c30) / c1;
    const double c106 = (2. * c99 - 6. * be * c98) / c8 - (c105 * c30) / c1;
    const double c107 = (c104 * c35) / c1 + (2. * c96 + c60) / c8;
    const double c108 = -0.5 * c105;
    const double c109 = (c96 * c35) / c1 + (-4. * c56) / c50;
    const double c110 = (c105 * c35) / c1 + (8. * c99) / c8;
    const double gz200100 =
        (c2 * c76 * c57) / c10 + (c75 * c29 * c57) / c1 - c75 * c2 * c99;
    const double gz200010 = (c74 * c33 * c57) / c10 + (c21 * c34 * c57) / c1 -
                            (c99 * c21 * c33) / c1;
    const double gz200001 =
        c74 * c2 * c100 + c21 * c29 * c100 + c21 * c2 * c103;
    const double gz020100 = (c86 * c39 * c57) / c1 + (c49 * c85 * c57) / c10 -
                            (c99 * c39 * c85) / c1;
    const double gz020010 =
        (c71 * c51 * c57) / c1 + (c2 * c52 * c57) / c10 - c2 * c51 * c99;
    const double gz020001 =
        c71 * c39 * c100 + c2 * c49 * c100 + c2 * c39 * c103;
    const double gz002100 = c86 * c2 * c104 + (c104 * c29 * c85) / c1 +
                            (-0.5 * c106 * c18 * Pi) / c10;
    const double gz002010 = (c104 * c71 * c33) / c1 + c2 * c34 * c104 +
                            (-0.5 * c106 * c32 * Pi) / c10;
    const double gz002001 =
        (c107 * c70 * Pi + c107 * c28 * Pi -
         0.5 *
             ((c106 * c35) / c1 +
              (2. * c105 +
               6. * ae * ((c101 - 4. * be * c96) / c8 - (c98 * c30) / c1)) /
                  c8) *
             Pi) /
        c1;
    const double gz110100 = (c91 * c47 * c57) / c1 -
                            (-2. * c56 * c92 * c43) / c10 +
                            (c99 * c91 * c43) / c1;
    const double gz110010 = (c73 * c66 * c57) / c1 -
                            (-2. * c56 * c67 * c4) / c10 +
                            (c99 * c66 * c4) / c1;
    const double gz110001 = (-0.5 * c102 * c4 * c43) / c10 -
                            (c100 * c47 * c4 + c100 * c73 * c43) / c1;
    const double gz101100 = c92 * c2 * c96 + c91 * c29 * c96 + c91 * c2 * c108;
    const double gz101010 = (c96 * c73 * c33) / c1 - (c96 * c34 * c4) / c1 +
                            (0.5 * c105 * c33 * c4) / c10;
    const double gz101001 = c73 * c2 * c109 - (c109 * c29 * c4) / c1 -
                            (-0.5 * c110 * c3 * Pi) / c10;
    const double gz011100 = (c96 * c47 * c85) / c1 - (c96 * c86 * c43) / c1 +
                            (0.5 * c105 * c85 * c43) / c10;
    const double gz011010 = c71 * c66 * c96 + c2 * c67 * c96 + c2 * c66 * c108;
    const double gz011001 = c2 * c47 * c109 - (c109 * c71 * c43) / c1 -
                            (-0.5 * c110 * c25 * Pi) / c10;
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
