/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_12(double ae,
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
    const double c17 = ae * xAB;
    const double c18 = (c16 * c17) / c1 + (8. * c15) / c3;
    const double c19 = (2. * c15 * c17) / c1 + (6. * ae * c11) / c3;
    const double c20 = 2. * c8;
    const double c21 = (c9 * c17) / c1 + (-4. * c7) / c20;
    const double c22 = (2. * ae * c2) / c3;
    const double c23 = (c17 * c12) / c8 + c22;
    const double c24 = c2 / c3;
    const double c25 = c24 - (c17 * c6) / c8;
    const double c26 = (c21 * c17) / c1 + (c23 + c9 + 2. * ae * c25) / c3;
    const double c27 = std::pow(ae, 2);
    const double c28 = be * yAB;
    const double c29 = 2. * c1;
    const double c30 = 1. / c29;
    const double c31 = ae - 2. * c27 * (std::pow(c28 / c1, 2) + c30);
    const double c32 = c31 * c2;
    const double c33 = be * zAB;
    const double c34 = (ae - 2. * c27 * (std::pow(c33 / c1, 2) + c30)) * c2;
    const double c35 = ae * yAB;
    const double c36 = (c2 * std::pow(c35, 2)) / c8 + c24;
    const double c37 = c2 * c35;
    const double c38 = (c32 * c35) / c1 + (ae * 2. * be * c37) / c8;
    const double c39 = c32 / c29;
    const double c40 =
        (c38 * c35) / c1 + c39 + ((2. * be * c36 - c2) * ae) / c1;
    const double c41 = ae * zAB;
    const double c42 = (c2 * std::pow(c41, 2)) / c8 + c24;
    const double c43 = c2 * c41;
    const double c44 = (c34 * c41) / c1 + (ae * 2. * be * c43) / c8;
    const double c45 = c34 / c29;
    const double c46 =
        (c44 * c41) / c1 + c45 + ((2. * be * c42 - c2) * ae) / c1;
    const double c47 =
        (c19 * c17) / c1 +
        (2. * c15 + 6. * ae * ((2. * c10 * c17) / c1 + (4. * ae * c12) / c20)) /
            c3;
    const double c48 = c2 * c28;
    const double c49 = c2 * c17;
    const double c50 = (c23 * c17) / c1 + (c12 + 2. * ae * c49) / c20;
    const double c51 = ae * c48;
    const double c52 = -2. * c51;
    const double c53 = be * c52;
    const double c54 = c53 / c8 - (c32 * c28) / c1;
    const double c55 = c24 - (c35 * c48) / c8;
    const double c56 = (c54 * c35) / c1 + c39 + (2. * be * c55 * ae) / c1;
    const double c57 = c48 / c1;
    const double c58 = (c55 * c35) / c1 + (c37 / c1 - c57) / c3;
    const double c59 = (c56 * c35) / c1 + (c38 + c54) / c29 +
                       ((2. * be * c58 + c57) * ae) / c1;
    const double c60 = c2 * c33;
    const double c61 = ae * c60;
    const double c62 = -2. * c61;
    const double c63 = be * c62;
    const double c64 = c63 / c8 - (c34 * c33) / c1;
    const double c65 = c24 - (c41 * c60) / c8;
    const double c66 = c60 / c1;
    const double c67 = (c65 * c41) / c1 + (c43 / c1 - c66) / c3;
    const double c68 = (c64 * c41) / c1 + c45 + (2. * be * c65 * ae) / c1;
    const double c69 = (c68 * c41) / c1 + (c44 + c64) / c29 +
                       ((2. * be * c67 + c66) * ae) / c1;
    const double gx100200 =
        (-0.5 *
         ((c18 * c17) / c1 +
          (c19 + c16 + 6. * ae * ((c14 * c17) / c1 + (6. * c10) / c3)) / c3) *
         Pi) /
            c1 +
        c26 * c32 * c2 + c26 * c2 * c34;
    const double gx100020 =
        -0.5 * c16 * c36 * c2 + c9 * c40 * c2 + c9 * c36 * c34;
    const double gx100002 =
        -0.5 * c16 * c2 * c42 + c9 * c32 * c42 + c9 * c2 * c46;
    const double gx100110 =
        (c2 * -0.5 * c18 * c37) / c1 + c21 * c38 * c2 + (c34 * c21 * c37) / c1;
    const double gx100101 =
        (-0.5 * c18 * c2 * c43 + c21 * c32 * c43) / c1 + c21 * c2 * c44;
    const double gx100011 = (-0.5 * c16 * c37 * c43) / c8 +
                            (c9 * c38 * c43) / c1 + (c44 * c9 * c37) / c1;
    const double gx010200 =
        (c2 * 0.5 * c47 * c48) / c1 + c50 * c54 * c2 - (c34 * c50 * c48) / c1;
    const double gx010020 =
        (c2 * c59 * c12) / c1 - c15 * c58 * c2 + (c34 * c58 * c12) / c1;
    const double gx010002 =
        (c42 * c15 * c48 + c42 * c54 * c12) / c1 - (c46 * -2. * c7 * c48) / c8;
    const double gx010110 =
        -0.5 * c19 * c55 * c2 + c23 * c56 * c2 + c23 * c55 * c34;
    const double gx010101 = (0.5 * c19 * c48 * c43) / c8 +
                            (c23 * c54 * c43) / c1 - (c44 * c23 * c48) / c1;
    const double gx010011 = (c56 * c12 * c43) / c8 - (c15 * c55 * c43) / c1 +
                            (c44 * c55 * c12) / c1;
    const double gx001200 =
        (0.5 * c47 * c2 * c60) / c1 - (c50 * c32 * c60) / c1 + c50 * c2 * c64;
    const double gx001020 = (c15 * c36 * c60) / c1 - (c40 * c12 * c60) / c8 +
                            (c64 * c36 * c12) / c1;
    const double gx001002 =
        (c67 * c32 * c12) / c1 - c15 * c2 * c67 + (c69 * c2 * c12) / c1;
    const double gx001110 =
        (c64 * c23 * c37) / c1 -
        ((c23 * c38 * c60) / c1 + (-0.5 * c19 * c37 * c60) / c8);
    const double gx001101 =
        -0.5 * c19 * c2 * c65 + c23 * c32 * c65 + c23 * c2 * c68;
    const double gx001011 = (c65 * c38 * c12) / c1 - (c65 * c15 * c37) / c1 +
                            (c68 * -2. * c7 * c37) / c8;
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
    const double c70 = ae - 2. * c27 * (std::pow(c5 / c1, 2) + c30);
    const double c71 = c70 * c2;
    const double c72 = c13 / c8 - (c71 * c5) / c1;
    const double c73 = c71 / c29;
    const double c74 = (c72 * c17) / c1 + c73 + (2. * be * c25 * ae) / c1;
    const double c75 = (c71 * c17) / c1 + (ae * 2. * be * c49) / c8;
    const double c76 = c6 / c1;
    const double c77 = (c25 * c17) / c1 + (c49 / c1 - c76) / c3;
    const double c78 = (c74 * c17) / c1 + (c75 + c72) / c29 +
                       ((2. * be * c77 + c76) * ae) / c1;
    const double c79 = c4 - (-2. * c51 * c28) / c8;
    const double c80 = ae * c79;
    const double c81 = (-(4. * c53) / c1) / c3 - (2. * c80 * c28) / c1;
    const double c82 = ae * c81;
    const double c83 = (c35 * c52) / c8 + c22;
    const double c84 = (c83 * c35) / c1 + (c52 + 2. * ae * c37) / c20;
    const double c85 = 2. * c80;
    const double c86 = (2. * c82 * c35) / c1 + (6. * ae * c85) / c3;
    const double c87 =
        (c86 * c35) / c1 +
        (2. * c82 + 6. * ae * ((2. * c80 * c35) / c1 + (4. * ae * c52) / c20)) /
            c3;
    const double c88 = -0.5 * c86;
    const double c89 = (c2 * std::pow(c17, 2)) / c8 + c24;
    const double c90 =
        (c75 * c17) / c1 + c73 + ((2. * be * c89 - c2) * ae) / c1;
    const double c91 = (-6. * be * c85) / c3 - (2. * c82 * c28) / c1;
    const double c92 = -0.5 * c91;
    const double c93 = (c79 * c35) / c1 + (-4. * c51) / c20;
    const double c94 = (c93 * c35) / c1 + (c83 + c79 + 2. * ae * c55) / c3;
    const double c95 = (c91 * c35) / c1 + (8. * c82) / c3;
    const double gy100200 =
        (c2 * c78 * c52) / c1 - c77 * c82 * c2 + (c34 * c77 * c52) / c1;
    const double gy100020 =
        c72 * c84 * c2 - (c2 * -0.5 * c87 * c6) / c1 - (c34 * c84 * c6) / c1;
    const double gy100002 =
        (c42 * c72 * c52 + c42 * c82 * c6) / c1 - (c46 * -2. * c51 * c6) / c8;
    const double gy100110 = c74 * c83 * c2 + c25 * c88 * c2 + c25 * c83 * c34;
    const double gy100101 = (c74 * c52 * c43) / c8 - (c25 * c82 * c43) / c1 +
                            (c44 * c25 * c52) / c1;
    const double gy100011 = (c72 * c83 * c43) / c1 -
                            (c43 * -0.5 * c86 * c6) / c8 -
                            (c44 * c83 * c6) / c1;
    const double gy010200 = c90 * c79 * c2 + c89 * c92 * c2 + c89 * c79 * c34;
    const double gy010020 =
        c71 * c94 * c2 +
        (-0.5 *
         ((c95 * c35) / c1 +
          (c86 + c91 + 6. * ae * ((c81 * c35) / c1 + (6. * c80) / c3)) / c3) *
         Pi) /
            c1 +
        c2 * c94 * c34;
    const double gy010002 = c71 * c79 * c42 + c2 * c92 * c42 + c2 * c79 * c46;
    const double gy010110 =
        c75 * c93 * c2 + (c2 * -0.5 * c95 * c49) / c1 + (c34 * c93 * c49) / c1;
    const double gy010101 = (c75 * c79 * c43) / c1 +
                            (-0.5 * c91 * c49 * c43) / c8 +
                            (c44 * c79 * c49) / c1;
    const double gy010011 =
        (c71 * c93 * c43 + c2 * -0.5 * c95 * c43) / c1 + c2 * c93 * c44;
    const double gy001200 = (c89 * c82 * c60) / c1 - (c90 * c52 * c60) / c8 +
                            (c64 * c89 * c52) / c1;
    const double gy001020 =
        c2 * c84 * c64 - (c2 * -0.5 * c87 * c60 + c71 * c84 * c60) / c1;
    const double gy001002 =
        (c67 * c71 * c52) / c1 - c2 * c82 * c67 + (c69 * c2 * c52) / c1;
    const double gy001110 = (-(-0.5 * c86 * c49 * c60) / c1) / c1 -
                            (c75 * c83 * c60) / c1 + (c64 * c83 * c49) / c1;
    const double gy001101 = (c65 * c75 * c52) / c1 - (c65 * c82 * c49) / c1 +
                            (c68 * c49 * c52) / c8;
    const double gy001011 = c71 * c83 * c65 + c2 * c88 * c65 + c2 * c83 * c68;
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
    const double c96 = c4 - (-2. * c61 * c33) / c8;
    const double c97 = ae * c96;
    const double c98 = (-(4. * c63) / c1) / c3 - (2. * c97 * c33) / c1;
    const double c99 = ae * c98;
    const double c100 = (c41 * c62) / c8 + c22;
    const double c101 = (c100 * c41) / c1 + (c62 + 2. * ae * c43) / c20;
    const double c102 = 2. * c97;
    const double c103 = (2. * c99 * c41) / c1 + (6. * ae * c102) / c3;
    const double c104 =
        (c103 * c41) / c1 +
        (2. * c99 + 6. * ae * ((2. * c97 * c41) / c1 + (4. * ae * c62) / c20)) /
            c3;
    const double c105 = -0.5 * c103;
    const double c106 = (-6. * be * c102) / c3 - (2. * c99 * c33) / c1;
    const double c107 = -0.5 * c106;
    const double c108 = (c96 * c41) / c1 + (-4. * c61) / c20;
    const double c109 = (c108 * c41) / c1 + (c100 + c96 + 2. * ae * c65) / c3;
    const double c110 = (c106 * c41) / c1 + (8. * c99) / c3;
    const double gz100200 =
        (c78 * c2 * c62 + c77 * c32 * c62) / c1 - c77 * c2 * c99;
    const double gz100020 = (c72 * c36 * c62) / c1 -
                            (-2. * c61 * c40 * c6) / c8 + (c99 * c36 * c6) / c1;
    const double gz100002 =
        c72 * c2 * c101 - (c101 * c32 * c6) / c1 - (-0.5 * c104 * c5 * Pi) / c8;
    const double gz100110 = (c74 * c37 * c62) / c8 + (c25 * c38 * c62) / c1 -
                            (c99 * c25 * c37) / c1;
    const double gz100101 =
        c74 * c2 * c100 + c25 * c32 * c100 + c25 * c2 * c105;
    const double gz100011 = (c100 * c72 * c37) / c1 - (c100 * c38 * c6) / c1 +
                            (0.5 * c103 * c37 * c6) / c8;
    const double gz010200 = (c89 * c54 * c62) / c1 -
                            (-2. * c61 * c90 * c48) / c8 +
                            (c99 * c89 * c48) / c1;
    const double gz010020 =
        (c71 * c58 * c62 + c2 * c59 * c62) / c1 - c2 * c58 * c99;
    const double gz010002 = c2 * c54 * c101 - (c101 * c71 * c48) / c1 -
                            (-0.5 * c104 * c28 * Pi) / c8;
    const double gz010110 = (c75 * c55 * c62) / c1 + (c56 * c49 * c62) / c8 -
                            (c99 * c55 * c49) / c1;
    const double gz010101 = (c100 * c54 * c49) / c1 - (c100 * c75 * c48) / c1 +
                            (0.5 * c103 * c49 * c48) / c8;
    const double gz010011 =
        c71 * c55 * c100 + c2 * c56 * c100 + c2 * c55 * c105;
    const double gz001200 = c90 * c2 * c96 + c89 * c32 * c96 + c89 * c2 * c107;
    const double gz001020 = c71 * c36 * c96 + c2 * c40 * c96 + c2 * c36 * c107;
    const double gz001002 =
        (c109 * c70 * Pi + c109 * c31 * Pi -
         0.5 *
             ((c110 * c41) / c1 +
              (c103 + c106 + 6. * ae * ((c98 * c41) / c1 + (6. * c97) / c3)) /
                  c3) *
             Pi) /
        c1;
    const double gz001110 = (c96 * c75 * c37 + c96 * c38 * c49) / c1 +
                            (-0.5 * c106 * c49 * c37) / c8;
    const double gz001101 = c75 * c2 * c108 + (c108 * c32 * c49) / c1 +
                            (-0.5 * c110 * c17 * Pi) / c8;
    const double gz001011 = (c108 * c71 * c37) / c1 + c2 * c38 * c108 +
                            (-0.5 * c110 * c35 * Pi) / c8;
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
