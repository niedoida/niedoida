/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_23(double ae,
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
    const double c15 = 2. * c14;
    const double c16 = 2. * c12;
    const double c17 = (-6. * be * c16) / c8 - (2. * c14 * c3) / c1;
    const double c18 = (c15 - 6. * be * c13) / c8 - (c17 * c3) / c1;
    const double c19 = ae * xAB;
    const double c20 = (c16 - 4. * be * c11) / c8 - (c13 * c3) / c1;
    const double c21 = (c18 * c19) / c1 + (2. * c17 + 6. * ae * c20) / c8;
    const double c22 = (c17 * c19) / c1 + (8. * c14) / c8;
    const double c23 = 2. * c22;
    const double c24 = (c6 / c1 - (-2. * be * c4) / c1) / c8 - (c11 * c3) / c1;
    const double c25 = (c20 * c19) / c1 + (2. * c13 + 4. * ae * c24) / c8;
    const double c26 = (c21 * c19) / c1 + (c23 + c18 + 6. * ae * c25) / c8;
    const double c27 = (2. * c14 * c19) / c1 + (6. * ae * c16) / c8;
    const double c28 = (c13 * c19) / c1 + (6. * c12) / c8;
    const double c29 = (c22 * c19) / c1 + (c27 + c17 + 6. * ae * c28) / c8;
    const double c30 = c2 / c8;
    const double c31 = (c2 * std::pow(c3, 2)) / c10 + c30;
    const double c32 = 2. * ae * c31;
    const double c33 = (c24 * c19) / c1 + (2. * c11 + c32) / c8;
    const double c34 = 2. * c10;
    const double c35 = (c11 * c19) / c1 + (-4. * c5) / c34;
    const double c36 = 2. * c35;
    const double c37 = (c31 * c19) / c1 + (-2. * c4) / c34;
    const double c38 = (c33 * c19) / c1 + (c36 + c24 + 2. * ae * c37) / c8;
    const double c39 = (2. * ae * c2) / c8;
    const double c40 = (c19 * c6) / c10 + c39;
    const double c41 = c30 - (c19 * c4) / c10;
    const double c42 = (c35 * c19) / c1 + (c40 + c11 + 2. * ae * c41) / c8;
    const double c43 = 2. * c41;
    const double c44 = (c37 * c19) / c1 + (c43 + c31) / c8;
    const double c45 =
        (c38 * c19) / c1 + (2. * c42 + 2. * c33 + 2. * ae * c44) / c8;
    const double c46 = std::pow(ae, 2);
    const double c47 = be * yAB;
    const double c48 = 2. * c1;
    const double c49 = 1. / c48;
    const double c50 = ae - 2. * c46 * (std::pow(c47 / c1, 2) + c49);
    const double c51 = c50 * c2;
    const double c52 = be * zAB;
    const double c53 = (ae - 2. * c46 * (std::pow(c52 / c1, 2) + c49)) * c2;
    const double c54 = ae * yAB;
    const double c55 = (c2 * std::pow(c54, 2)) / c10 + c30;
    const double c56 = c2 * c54;
    const double c57 = (c55 * c54) / c1 + (2. * c56) / c34;
    const double c58 = (c51 * c54) / c1 + (ae * 2. * be * c56) / c10;
    const double c59 = c51 / c48;
    const double c60 =
        (c58 * c54) / c1 + c59 + ((2. * be * c55 - c2) * ae) / c1;
    const double c61 = c60 * c54 + c58 + (2. * be * c57 - (2. * c56) / c1) * ae;
    const double c62 = ae * zAB;
    const double c63 = (c2 * std::pow(c62, 2)) / c10 + c30;
    const double c64 = c2 * c62;
    const double c65 = (c63 * c62) / c1 + (2. * c64) / c34;
    const double c66 = (c53 * c62) / c1 + (ae * 2. * be * c64) / c10;
    const double c67 = c53 / c48;
    const double c68 =
        (c66 * c62) / c1 + c67 + ((2. * be * c63 - c2) * ae) / c1;
    const double c69 = c68 * c62 + c66 + (2. * be * c65 - (2. * c64) / c1) * ae;
    const double c70 = (2. * c12 * c19) / c1 + (4. * ae * c6) / c34;
    const double c71 = (c27 * c19) / c1 + (c15 + 6. * ae * c70) / c8;
    const double c72 =
        (c71 * c19) / c1 +
        (2. * c27 + 6. * ae * ((c70 * c19) / c1 + (c16 + 4. * ae * c40) / c8)) /
            c8;
    const double c73 = (c2 * std::pow(c47, 2)) / c10 + c30;
    const double c74 = c2 * c19;
    const double c75 = (c40 * c19) / c1 + (c6 + 2. * ae * c74) / c34;
    const double c76 = (c2 * std::pow(c19, 2)) / c10 + c30;
    const double c77 = (c75 * c19) / c1 + (2. * c40 + 2. * ae * c76) / c8;
    const double c78 = c2 * c47;
    const double c79 = ae * c78;
    const double c80 = -2. * c79;
    const double c81 = be * c80;
    const double c82 = c81 / c10 - (c51 * c47) / c1;
    const double c83 = 2. * ae * c73;
    const double c84 = c59 - (c82 * c47) / c1 + ((c83 - c2) * be) / c1;
    const double c85 = (c73 * c54) / c1 + (-2. * c78) / c34;
    const double c86 = c84 * c54 + c82 + 2. * be * c85 * ae;
    const double c87 = c30 - (c54 * c78) / c10;
    const double c88 = (c82 * c54) / c1 + c59 + (2. * be * c87 * ae) / c1;
    const double c89 = 2. * c88;
    const double c90 = 2. * c87;
    const double c91 = (c85 * c54) / c1 + (c90 + c73) / c8;
    const double c92 = (c54 * c86) / c10 + (c89 + c84) / c48 +
                       ((2. * be * c91 - c73) * ae) / c1;
    const double c93 = c78 / c1;
    const double c94 = (c87 * c54) / c1 + (c56 / c1 - c93) / c8;
    const double c95 = (c88 * c54) / c1 + (c58 + c82) / c48 +
                       ((2. * be * c94 + c93) * ae) / c1;
    const double c96 = 2. * c85;
    const double c97 = (c91 * c54) / c1 + (2. * c94 + c96) / c8;
    const double c98 = (c92 * c54) / c1 + (2. * c95 + (2. * c86) / c1) / c48 +
                       ((2. * be * c97 - c96) * ae) / c1;
    const double c99 = (c2 * std::pow(c52, 2)) / c10 + c30;
    const double c100 = c2 * c52;
    const double c101 = ae * c100;
    const double c102 = -2. * c101;
    const double c103 = be * c102;
    const double c104 = c103 / c10 - (c53 * c52) / c1;
    const double c105 = 2. * ae * c99;
    const double c106 = c67 - (c104 * c52) / c1 + ((c105 - c2) * be) / c1;
    const double c107 = (c99 * c62) / c1 + (-2. * c100) / c34;
    const double c108 = c30 - (c62 * c100) / c10;
    const double c109 = 2. * c108;
    const double c110 = (c107 * c62) / c1 + (c109 + c99) / c8;
    const double c111 = c100 / c1;
    const double c112 = (c108 * c62) / c1 + (c64 / c1 - c111) / c8;
    const double c113 = 2. * c107;
    const double c114 = (c110 * c62) / c1 + (2. * c112 + c113) / c8;
    const double c115 = c106 * c62 + c104 + 2. * be * c107 * ae;
    const double c116 = (c104 * c62) / c1 + c67 + (2. * be * c108 * ae) / c1;
    const double c117 = 2. * c116;
    const double c118 = (c62 * c115) / c10 + (c117 + c106) / c48 +
                        ((2. * be * c110 - c99) * ae) / c1;
    const double c119 = (c116 * c62) / c1 + (c66 + c104) / c48 +
                        ((2. * be * c112 + c111) * ae) / c1;
    const double c120 = (c118 * c62) / c1 +
                        (2. * c119 + (2. * c115) / c1) / c48 +
                        ((2. * be * c114 - c113) * ae) / c1;
    const double c121 =
        (c29 * c19) / c1 +
        (c71 + c23 +
         6. * ae * ((c28 * c19) / c1 + (c70 + c13 + 4. * ae * c35) / c8)) /
            c8;
    const double c122 = c4 / c1;
    const double c123 = (c41 * c19) / c1 + (c74 / c1 - c122) / c8;
    const double c124 = (c42 * c19) / c1 + (c75 + c36 + 2. * ae * c123) / c8;
    const double c125 = (c94 * c54) / c1 + (c55 + c90) / c8;
    const double c126 = (c95 * c54) / c1 + (c60 + c89) / c48 +
                        ((2. * be * c125 - c90) * ae) / c1;
    const double c127 = (c112 * c62) / c1 + (c63 + c109) / c8;
    const double c128 = (c119 * c62) / c1 + (c68 + c117) / c48 +
                        ((2. * be * c127 - c109) * ae) / c1;
    const double gx200300 =
        (-0.5 *
         ((c26 * c19) / c1 +
          (2. * c29 + 2. * c21 +
           6. * ae *
               ((c25 * c19) / c1 + (2. * c28 + c20 + 4. * ae * c33) / c8)) /
              c8) *
         Pi) /
            c1 +
        c45 * c51 * c2 + c45 * c2 * c53;
    const double gx200030 =
        -0.5 * c18 * c57 * c2 + (c2 * c24 * c61) / c1 + c24 * c57 * c53;
    const double gx200003 =
        -0.5 * c18 * c2 * c65 + c24 * c51 * c65 + (c24 * c2 * c69) / c1;
    const double gx200210 =
        (c2 * -0.5 * c26 * c56) / c1 + c38 * c58 * c2 + (c53 * c38 * c56) / c1;
    const double gx200201 =
        (-0.5 * c26 * c2 * c64 + c38 * c51 * c64) / c1 + c38 * c2 * c66;
    const double gx200021 =
        (-0.5 * c18 * c55 * c64 + c24 * c60 * c64) / c1 + c24 * c55 * c66;
    const double gx200120 =
        -0.5 * c21 * c55 * c2 + c33 * c60 * c2 + c33 * c55 * c53;
    const double gx200102 =
        -0.5 * c21 * c2 * c63 + c33 * c51 * c63 + c33 * c2 * c68;
    const double gx200012 = (c63 * -0.5 * c18 * c56) / c1 + c24 * c58 * c63 +
                            (c68 * c24 * c56) / c1;
    const double gx200111 = (-0.5 * c21 * c56 * c64) / c10 +
                            (c33 * c58 * c64) / c1 + (c66 * c33 * c56) / c1;
    const double gx020300 =
        -0.5 * c72 * c73 * c2 + c77 * c84 * c2 + c77 * c73 * c53;
    const double gx020030 =
        (c2 * c98 * c6) / c1 - c14 * c97 * c2 + (c53 * c97 * c6) / c1;
    const double gx020003 =
        (c65 * c84 * c6) / c1 - c14 * c73 * c65 + (c73 * c6 * c69) / c10;
    const double gx020210 =
        -0.5 * c71 * c85 * c2 + (c2 * c75 * c86) / c1 + c75 * c85 * c53;
    const double gx020201 =
        (-0.5 * c71 * c73 * c64 + c75 * c84 * c64) / c1 + c75 * c73 * c66;
    const double gx020021 =
        (c92 * c6 * c64) / c10 - (c14 * c91 * c64) / c1 + (c66 * c91 * c6) / c1;
    const double gx020120 =
        -0.5 * c27 * c91 * c2 + c40 * c92 * c2 + c40 * c91 * c53;
    const double gx020102 =
        -0.5 * c27 * c73 * c63 + c40 * c84 * c63 + c40 * c73 * c68;
    const double gx020012 =
        (c63 * -2. * c5 * c86) / c10 - c14 * c85 * c63 + (c68 * c85 * c6) / c1;
    const double gx020111 = (-0.5 * c27 * c85 * c64) / c1 +
                            (c40 * c86 * c64) / c10 + c40 * c85 * c66;
    const double gx002300 =
        -0.5 * c72 * c2 * c99 + c77 * c51 * c99 + c77 * c2 * c106;
    const double gx002030 =
        (c99 * -2. * c5 * c61) / c10 - c14 * c57 * c99 + (c106 * c57 * c6) / c1;
    const double gx002003 =
        (c114 * c51 * c6) / c1 - c14 * c2 * c114 + (c120 * c2 * c6) / c1;
    const double gx002210 = (c99 * -0.5 * c71 * c56) / c1 + c75 * c58 * c99 +
                            (c106 * c75 * c56) / c1;
    const double gx002201 =
        -0.5 * c71 * c2 * c107 + c75 * c51 * c107 + (c75 * c2 * c115) / c1;
    const double gx002021 =
        (c107 * c60 * c6) / c1 - c14 * c55 * c107 + (c55 * c6 * c115) / c10;
    const double gx002120 =
        -0.5 * c27 * c55 * c99 + c40 * c60 * c99 + c40 * c55 * c106;
    const double gx002102 =
        -0.5 * c27 * c2 * c110 + c40 * c51 * c110 + c40 * c2 * c118;
    const double gx002012 = (c110 * c58 * c6) / c1 - (c110 * c14 * c56) / c1 +
                            (c118 * -2. * c5 * c56) / c10;
    const double gx002111 = (c107 * -0.5 * c27 * c56) / c1 + c40 * c58 * c107 +
                            (c40 * c56 * c115) / c10;
    const double gx110300 = (c2 * 0.5 * c121 * c78) / c1 + c124 * c82 * c2 -
                            (c53 * c124 * c78) / c1;
    const double gx110030 =
        -0.5 * c17 * c125 * c2 + c11 * c126 * c2 + c11 * c125 * c53;
    const double gx110003 = (c65 * 0.5 * c17 * c78) / c1 + c11 * c82 * c65 -
                            (c69 * c11 * c78) / c10;
    const double gx110210 =
        -0.5 * c29 * c87 * c2 + c42 * c88 * c2 + c42 * c87 * c53;
    const double gx110201 = (0.5 * c29 * c78 * c64) / c10 +
                            (c42 * c82 * c64) / c1 - (c66 * c42 * c78) / c1;
    const double gx110021 =
        (-0.5 * c17 * c94 * c64 + c11 * c95 * c64) / c1 + c11 * c94 * c66;
    const double gx110120 =
        -0.5 * c22 * c94 * c2 + c35 * c95 * c2 + c35 * c94 * c53;
    const double gx110102 =
        (c63 * 0.5 * c22 * c78) / c1 + c35 * c82 * c63 - (c68 * c35 * c78) / c1;
    const double gx110012 =
        -0.5 * c17 * c87 * c63 + c11 * c88 * c63 + c11 * c87 * c68;
    const double gx110111 =
        (-0.5 * c22 * c87 * c64 + c35 * c88 * c64) / c1 + c35 * c87 * c66;
    const double gx101300 = (0.5 * c121 * c2 * c100) / c1 -
                            (c124 * c51 * c100) / c1 + c124 * c2 * c104;
    const double gx101030 = (0.5 * c17 * c57 * c100) / c1 -
                            (c11 * c61 * c100) / c10 + c11 * c57 * c104;
    const double gx101003 =
        -0.5 * c17 * c2 * c127 + c11 * c51 * c127 + c11 * c2 * c128;
    const double gx101210 =
        (c104 * c42 * c56) / c1 -
        ((c42 * c58 * c100) / c1 + (-0.5 * c29 * c56 * c100) / c10);
    const double gx101201 =
        -0.5 * c29 * c2 * c108 + c42 * c51 * c108 + c42 * c2 * c116;
    const double gx101021 =
        -0.5 * c17 * c55 * c108 + c11 * c60 * c108 + c11 * c55 * c116;
    const double gx101120 = (0.5 * c22 * c55 * c100) / c1 -
                            (c35 * c60 * c100) / c1 + c35 * c55 * c104;
    const double gx101102 =
        -0.5 * c22 * c2 * c112 + c35 * c51 * c112 + c35 * c2 * c119;
    const double gx101012 = (c112 * -0.5 * c17 * c56) / c1 + c11 * c58 * c112 +
                            (c119 * c11 * c56) / c1;
    const double gx101111 = (c108 * -0.5 * c22 * c56) / c1 + c35 * c58 * c108 +
                            (c116 * c35 * c56) / c1;
    const double gx011300 =
        -((c104 * c77 * c78) / c1 + (c77 * c82 * c100) / c1 +
          (0.5 * c72 * c78 * c100) / c10);
    const double gx011030 = (c14 * c125 * c100) / c1 -
                            (c126 * c6 * c100) / c10 + (c104 * c125 * c6) / c1;
    const double gx011003 = (c127 * c14 * c78 + c127 * c82 * c6) / c1 -
                            (c128 * -2. * c5 * c78) / c10;
    const double gx011210 = (0.5 * c71 * c87 * c100) / c1 -
                            (c75 * c88 * c100) / c1 + c75 * c87 * c104;
    const double gx011201 = (c108 * 0.5 * c71 * c78) / c1 + c75 * c82 * c108 -
                            (c116 * c75 * c78) / c1;
    const double gx011021 =
        (c108 * c95 * c6) / c1 - c14 * c94 * c108 + (c116 * c94 * c6) / c1;
    const double gx011120 = (0.5 * c27 * c94 * c100) / c1 -
                            (c40 * c95 * c100) / c1 + c40 * c94 * c104;
    const double gx011102 = (c112 * 0.5 * c27 * c78) / c1 + c40 * c82 * c112 -
                            (c119 * c40 * c78) / c1;
    const double gx011012 =
        (c112 * c88 * c6) / c1 - c14 * c87 * c112 + (c119 * c87 * c6) / c1;
    const double gx011111 =
        -0.5 * c27 * c87 * c108 + c40 * c88 * c108 + c40 * c87 * c116;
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
    const double c129 = ae - 2. * c46 * (std::pow(c3 / c1, 2) + c49);
    const double c130 = c129 * c2;
    const double c131 = c130 / c48;
    const double c132 = c7 / c10 - (c130 * c3) / c1;
    const double c133 = c131 - (c132 * c3) / c1 + ((c32 - c2) * be) / c1;
    const double c134 = c133 * c19 + c132 + 2. * be * c37 * ae;
    const double c135 = (c132 * c19) / c1 + c131 + (2. * be * c41 * ae) / c1;
    const double c136 = 2. * c135;
    const double c137 = (c19 * c134) / c10 + (c136 + c133) / c48 +
                        ((2. * be * c44 - c31) * ae) / c1;
    const double c138 = (c130 * c19) / c1 + (ae * 2. * be * c74) / c10;
    const double c139 = (c135 * c19) / c1 + (c138 + c132) / c48 +
                        ((2. * be * c123 + c122) * ae) / c1;
    const double c140 = 2. * c37;
    const double c141 = (c44 * c19) / c1 + (2. * c123 + c140) / c8;
    const double c142 = (c137 * c19) / c1 +
                        (2. * c139 + (2. * c134) / c1) / c48 +
                        ((2. * be * c141 - c140) * ae) / c1;
    const double c143 = c9 - (-2. * c79 * c47) / c10;
    const double c144 = ae * c143;
    const double c145 = (-(4. * c81) / c1) / c8 - (2. * c144 * c47) / c1;
    const double c146 = ae * c145;
    const double c147 = (c54 * c80) / c10 + c39;
    const double c148 = (c147 * c54) / c1 + (c80 + 2. * ae * c56) / c34;
    const double c149 = (c148 * c54) / c1 + (2. * c147 + 2. * ae * c55) / c8;
    const double c150 = 2. * c144;
    const double c151 = (2. * c146 * c54) / c1 + (6. * ae * c150) / c8;
    const double c152 = 2. * c146;
    const double c153 = (2. * c144 * c54) / c1 + (4. * ae * c80) / c34;
    const double c154 = (c151 * c54) / c1 + (c152 + 6. * ae * c153) / c8;
    const double c155 =
        (c154 * c54) / c1 +
        (2. * c151 +
         6. * ae * ((c153 * c54) / c1 + (c150 + 4. * ae * c147) / c8)) /
            c8;
    const double c156 = -0.5 * c155;
    const double c157 = -0.5 * c151;
    const double c158 = -0.5 * c154;
    const double c159 =
        (c80 / c1 - (-2. * be * c78) / c1) / c8 - (c143 * c47) / c1;
    const double c160 =
        (c138 * c19) / c1 + c131 + ((2. * be * c76 - c2) * ae) / c1;
    const double c161 = (c76 * c19) / c1 + (2. * c74) / c34;
    const double c162 =
        c160 * c19 + c138 + (2. * be * c161 - (2. * c74) / c1) * ae;
    const double c163 = (-6. * be * c150) / c8 - (2. * c146 * c47) / c1;
    const double c164 = (c152 - 6. * be * c145) / c8 - (c163 * c47) / c1;
    const double c165 = -0.5 * c164;
    const double c166 = (c159 * c54) / c1 + (2. * c143 + c83) / c8;
    const double c167 = (c143 * c54) / c1 + (-4. * c79) / c34;
    const double c168 = 2. * c167;
    const double c169 = (c166 * c54) / c1 + (c168 + c159 + 2. * ae * c85) / c8;
    const double c170 = (c167 * c54) / c1 + (c147 + c143 + 2. * ae * c87) / c8;
    const double c171 =
        (c169 * c54) / c1 + (2. * c170 + 2. * c166 + 2. * ae * c91) / c8;
    const double c172 = (c150 - 4. * be * c143) / c8 - (c145 * c47) / c1;
    const double c173 = (c164 * c54) / c1 + (2. * c163 + 6. * ae * c172) / c8;
    const double c174 = (c163 * c54) / c1 + (8. * c146) / c8;
    const double c175 = 2. * c174;
    const double c176 = (c172 * c54) / c1 + (2. * c145 + 4. * ae * c159) / c8;
    const double c177 = (c173 * c54) / c1 + (c175 + c164 + 6. * ae * c176) / c8;
    const double c178 = (c145 * c54) / c1 + (6. * c144) / c8;
    const double c179 = (c174 * c54) / c1 + (c151 + c163 + 6. * ae * c178) / c8;
    const double c180 = -0.5 * c173;
    const double c181 = (c123 * c19) / c1 + (c76 + c43) / c8;
    const double c182 = (c139 * c19) / c1 + (c160 + c136) / c48 +
                        ((2. * be * c181 - c43) * ae) / c1;
    const double c183 = -0.5 * c163;
    const double c184 = (c170 * c54) / c1 + (c148 + c168 + 2. * ae * c94) / c8;
    const double c185 =
        (c179 * c54) / c1 +
        (c154 + c175 +
         6. * ae * ((c178 * c54) / c1 + (c153 + c145 + 4. * ae * c167) / c8)) /
            c8;
    const double c186 = -0.5 * c174;
    const double c187 = -0.5 * c179;
    const double gy200300 =
        (c2 * c142 * c80) / c1 - c141 * c146 * c2 + (c53 * c141 * c80) / c1;
    const double gy200030 =
        c133 * c149 * c2 + c31 * c156 * c2 + c31 * c149 * c53;
    const double gy200003 =
        (c65 * c133 * c80) / c1 - c31 * c146 * c65 + (c31 * c80 * c69) / c10;
    const double gy200210 =
        c137 * c147 * c2 + c44 * c157 * c2 + c44 * c147 * c53;
    const double gy200201 = (c137 * c80 * c64) / c10 - (c44 * c146 * c64) / c1 +
                            (c66 * c44 * c80) / c1;
    const double gy200021 =
        (c133 * c148 * c64 + c31 * c158 * c64) / c1 + c31 * c148 * c66;
    const double gy200120 =
        (c2 * c148 * c134) / c1 + c37 * c158 * c2 + c37 * c148 * c53;
    const double gy200102 =
        (c63 * c134 * c80) / c10 - c37 * c146 * c63 + (c68 * c37 * c80) / c1;
    const double gy200012 =
        c133 * c147 * c63 + c31 * c157 * c63 + c31 * c147 * c68;
    const double gy200111 =
        (c147 * c134 * c64) / c10 + (c37 * c157 * c64) / c1 + c37 * c147 * c66;
    const double gy020300 =
        (c2 * c159 * c162) / c1 + c161 * c165 * c2 + c161 * c159 * c53;
    const double gy020030 =
        c130 * c171 * c2 +
        (-0.5 *
         ((c177 * c54) / c1 +
          (2. * c179 + 2. * c173 +
           6. * ae *
               ((c176 * c54) / c1 + (2. * c178 + c172 + 4. * ae * c166) / c8)) /
              c8) *
         Pi) /
            c1 +
        c2 * c171 * c53;
    const double gy020003 =
        c130 * c159 * c65 + c2 * c165 * c65 + (c2 * c159 * c69) / c1;
    const double gy020210 =
        c160 * c166 * c2 + c76 * c180 * c2 + c76 * c166 * c53;
    const double gy020201 =
        (c160 * c159 * c64 + c76 * c165 * c64) / c1 + c76 * c159 * c66;
    const double gy020021 =
        (c130 * c169 * c64 + c2 * -0.5 * c177 * c64) / c1 + c2 * c169 * c66;
    const double gy020120 = c138 * c169 * c2 + (c2 * -0.5 * c177 * c74) / c1 +
                            (c53 * c169 * c74) / c1;
    const double gy020102 = c138 * c159 * c63 + (c63 * -0.5 * c164 * c74) / c1 +
                            (c68 * c159 * c74) / c1;
    const double gy020012 =
        c130 * c166 * c63 + c2 * c180 * c63 + c2 * c166 * c68;
    const double gy020111 = (c138 * c166 * c64) / c1 +
                            (-0.5 * c173 * c74 * c64) / c10 +
                            (c66 * c166 * c74) / c1;
    const double gy002300 =
        (c99 * c162 * c80) / c10 - c161 * c146 * c99 + (c106 * c161 * c80) / c1;
    const double gy002030 =
        c130 * c149 * c99 + c2 * c156 * c99 + c2 * c149 * c106;
    const double gy002003 =
        (c114 * c130 * c80) / c1 - c2 * c146 * c114 + (c120 * c2 * c80) / c1;
    const double gy002210 =
        c160 * c147 * c99 + c76 * c157 * c99 + c76 * c147 * c106;
    const double gy002201 =
        (c107 * c160 * c80) / c1 - c76 * c146 * c107 + (c76 * c80 * c115) / c10;
    const double gy002021 =
        c130 * c148 * c107 + c2 * c158 * c107 + (c2 * c148 * c115) / c1;
    const double gy002120 = c138 * c148 * c99 + (c99 * -0.5 * c154 * c74) / c1 +
                            (c106 * c148 * c74) / c1;
    const double gy002102 = (c110 * c138 * c80) / c1 -
                            (c110 * c146 * c74) / c1 + (c118 * c74 * c80) / c10;
    const double gy002012 =
        c130 * c147 * c110 + c2 * c157 * c110 + c2 * c147 * c118;
    const double gy002111 = c138 * c147 * c107 +
                            (c107 * -0.5 * c151 * c74) / c1 +
                            (c147 * c74 * c115) / c10;
    const double gy110300 =
        c182 * c143 * c2 + c181 * c183 * c2 + c181 * c143 * c53;
    const double gy110030 = c132 * c184 * c2 - (c2 * -0.5 * c185 * c4) / c1 -
                            (c53 * c184 * c4) / c1;
    const double gy110003 = c132 * c143 * c65 - (c65 * -0.5 * c163 * c4) / c1 -
                            (c69 * c143 * c4) / c10;
    const double gy110210 =
        c139 * c167 * c2 + c123 * c186 * c2 + c123 * c167 * c53;
    const double gy110201 =
        (c139 * c143 * c64 + c123 * c183 * c64) / c1 + c123 * c143 * c66;
    const double gy110021 = (c132 * c170 * c64) / c1 -
                            (c64 * -0.5 * c179 * c4) / c10 -
                            (c66 * c170 * c4) / c1;
    const double gy110120 =
        c135 * c170 * c2 + c41 * c187 * c2 + c41 * c170 * c53;
    const double gy110102 =
        c135 * c143 * c63 + c41 * c183 * c63 + c41 * c143 * c68;
    const double gy110012 = c132 * c167 * c63 - (c63 * -0.5 * c174 * c4) / c1 -
                            (c68 * c167 * c4) / c1;
    const double gy110111 =
        (c135 * c167 * c64 + c41 * c186 * c64) / c1 + c41 * c167 * c66;
    const double gy101300 = (c181 * c146 * c100) / c1 -
                            (c182 * c80 * c100) / c10 +
                            (c104 * c181 * c80) / c1;
    const double gy101030 = (-0.5 * c155 * c4 * c100) / c10 -
                            (c132 * c149 * c100) / c1 - (c104 * c149 * c4) / c1;
    const double gy101003 = (c127 * c132 * c80 + c127 * c146 * c4) / c1 -
                            (c128 * -2. * c79 * c4) / c10;
    const double gy101210 =
        c123 * c147 * c104 - (c123 * c157 * c100 + c139 * c147 * c100) / c1;
    const double gy101201 = (c108 * c139 * c80) / c1 - c123 * c146 * c108 +
                            (c116 * c123 * c80) / c1;
    const double gy101021 = c132 * c148 * c108 -
                            (c108 * -0.5 * c154 * c4) / c1 -
                            (c116 * c148 * c4) / c1;
    const double gy101120 =
        c41 * c148 * c104 - (c41 * c158 * c100 + c135 * c148 * c100) / c1;
    const double gy101102 =
        (c112 * c135 * c80) / c1 - c41 * c146 * c112 + (c119 * c41 * c80) / c1;
    const double gy101012 = c132 * c147 * c112 -
                            (c112 * -0.5 * c151 * c4) / c1 -
                            (c119 * c147 * c4) / c1;
    const double gy101111 =
        c135 * c147 * c108 + c41 * c157 * c108 + c41 * c147 * c116;
    const double gy011300 = c161 * c143 * c104 - ((c161 * c183 * c100) / c1 +
                                                  (c143 * c162 * c100) / c10);
    const double gy011030 =
        c2 * c184 * c104 - (c2 * -0.5 * c185 * c100 + c130 * c184 * c100) / c1;
    const double gy011003 =
        c130 * c143 * c127 + c2 * c183 * c127 + c2 * c143 * c128;
    const double gy011210 =
        c76 * c167 * c104 - (c76 * c186 * c100 + c160 * c167 * c100) / c1;
    const double gy011201 =
        c160 * c143 * c108 + c76 * c183 * c108 + c76 * c143 * c116;
    const double gy011021 =
        c130 * c170 * c108 + c2 * c187 * c108 + c2 * c170 * c116;
    const double gy011120 = (-(-0.5 * c179 * c74 * c100) / c1) / c1 -
                            (c138 * c170 * c100) / c1 +
                            (c104 * c170 * c74) / c1;
    const double gy011102 = c138 * c143 * c112 +
                            (c112 * -0.5 * c163 * c74) / c1 +
                            (c119 * c143 * c74) / c1;
    const double gy011012 =
        c130 * c167 * c112 + c2 * c186 * c112 + c2 * c167 * c119;
    const double gy011111 = c138 * c167 * c108 +
                            (c108 * -0.5 * c174 * c74) / c1 +
                            (c116 * c167 * c74) / c1;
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
    const double c188 = c9 - (-2. * c101 * c52) / c10;
    const double c189 = ae * c188;
    const double c190 = (-(4. * c103) / c1) / c8 - (2. * c189 * c52) / c1;
    const double c191 = ae * c190;
    const double c192 = (c62 * c102) / c10 + c39;
    const double c193 = (c192 * c62) / c1 + (c102 + 2. * ae * c64) / c34;
    const double c194 = (c193 * c62) / c1 + (2. * c192 + 2. * ae * c63) / c8;
    const double c195 = 2. * c189;
    const double c196 = (2. * c191 * c62) / c1 + (6. * ae * c195) / c8;
    const double c197 = 2. * c191;
    const double c198 = (2. * c189 * c62) / c1 + (4. * ae * c102) / c34;
    const double c199 = (c196 * c62) / c1 + (c197 + 6. * ae * c198) / c8;
    const double c200 =
        (c199 * c62) / c1 +
        (2. * c196 +
         6. * ae * ((c198 * c62) / c1 + (c195 + 4. * ae * c192) / c8)) /
            c8;
    const double c201 = -0.5 * c200;
    const double c202 = -0.5 * c196;
    const double c203 = -0.5 * c199;
    const double c204 =
        (c102 / c1 - (-2. * be * c100) / c1) / c8 - (c188 * c52) / c1;
    const double c205 = (-6. * be * c195) / c8 - (2. * c191 * c52) / c1;
    const double c206 = (c197 - 6. * be * c190) / c8 - (c205 * c52) / c1;
    const double c207 = -0.5 * c206;
    const double c208 = (c204 * c62) / c1 + (2. * c188 + c105) / c8;
    const double c209 = (c188 * c62) / c1 + (-4. * c101) / c34;
    const double c210 = 2. * c209;
    const double c211 = (c208 * c62) / c1 + (c210 + c204 + 2. * ae * c107) / c8;
    const double c212 = (c209 * c62) / c1 + (c192 + c188 + 2. * ae * c108) / c8;
    const double c213 =
        (c211 * c62) / c1 + (2. * c212 + 2. * c208 + 2. * ae * c110) / c8;
    const double c214 = (c195 - 4. * be * c188) / c8 - (c190 * c52) / c1;
    const double c215 = (c206 * c62) / c1 + (2. * c205 + 6. * ae * c214) / c8;
    const double c216 = (c205 * c62) / c1 + (8. * c191) / c8;
    const double c217 = 2. * c216;
    const double c218 = (c214 * c62) / c1 + (2. * c190 + 4. * ae * c204) / c8;
    const double c219 = (c215 * c62) / c1 + (c217 + c206 + 6. * ae * c218) / c8;
    const double c220 = (c190 * c62) / c1 + (6. * c189) / c8;
    const double c221 = (c216 * c62) / c1 + (c196 + c205 + 6. * ae * c220) / c8;
    const double c222 = -0.5 * c215;
    const double c223 = -0.5 * c205;
    const double c224 = (c212 * c62) / c1 + (c193 + c210 + 2. * ae * c112) / c8;
    const double c225 =
        (c221 * c62) / c1 +
        (c199 + c217 +
         6. * ae * ((c220 * c62) / c1 + (c198 + c190 + 4. * ae * c209) / c8)) /
            c8;
    const double c226 = -0.5 * c216;
    const double c227 = -0.5 * c221;
    const double gz200300 =
        (c142 * c2 * c102 + c141 * c51 * c102) / c1 - c141 * c2 * c191;
    const double gz200030 =
        (c133 * c57 * c102) / c1 + (c31 * c61 * c102) / c10 - c31 * c57 * c191;
    const double gz200003 =
        c133 * c2 * c194 + c31 * c51 * c194 + c31 * c2 * c201;
    const double gz200210 = (c137 * c56 * c102) / c10 +
                            (c44 * c58 * c102) / c1 - (c191 * c44 * c56) / c1;
    const double gz200201 =
        c137 * c2 * c192 + c44 * c51 * c192 + c44 * c2 * c202;
    const double gz200021 =
        c133 * c55 * c192 + c31 * c60 * c192 + c31 * c55 * c202;
    const double gz200120 =
        (c55 * c134 * c102) / c10 + (c37 * c60 * c102) / c1 - c37 * c55 * c191;
    const double gz200102 =
        (c193 * c2 * c134) / c1 + c37 * c51 * c193 + c37 * c2 * c203;
    const double gz200012 = (c193 * c133 * c56) / c1 + c31 * c58 * c193 +
                            (-0.5 * c199 * c31 * c56) / c1;
    const double gz200111 = (c192 * c134 * c56) / c10 + c37 * c58 * c192 +
                            (-0.5 * c196 * c37 * c56) / c1;
    const double gz020300 = (c73 * c162 * c102) / c10 +
                            (c161 * c84 * c102) / c1 - c161 * c73 * c191;
    const double gz020030 =
        (c130 * c97 * c102 + c2 * c98 * c102) / c1 - c2 * c97 * c191;
    const double gz020003 =
        c130 * c73 * c194 + c2 * c84 * c194 + c2 * c73 * c201;
    const double gz020210 =
        (c160 * c85 * c102) / c1 + (c76 * c86 * c102) / c10 - c76 * c85 * c191;
    const double gz020201 =
        c160 * c73 * c192 + c76 * c84 * c192 + c76 * c73 * c202;
    const double gz020021 =
        c130 * c91 * c192 + c2 * c92 * c192 + c2 * c91 * c202;
    const double gz020120 = (c138 * c91 * c102) / c1 +
                            (c92 * c74 * c102) / c10 - (c191 * c91 * c74) / c1;
    const double gz020102 = c138 * c73 * c193 + (c193 * c84 * c74) / c1 +
                            (-0.5 * c199 * c73 * c74) / c1;
    const double gz020012 =
        c130 * c85 * c193 + (c193 * c2 * c86) / c1 + c2 * c85 * c203;
    const double gz020111 = c138 * c85 * c192 + (c192 * c74 * c86) / c10 +
                            (-0.5 * c196 * c85 * c74) / c1;
    const double gz002300 =
        (c204 * c2 * c162) / c1 + c161 * c51 * c204 + c161 * c2 * c207;
    const double gz002030 =
        c130 * c57 * c204 + (c204 * c2 * c61) / c1 + c2 * c57 * c207;
    const double gz002003 =
        (c213 * c129 * Pi + c213 * c50 * Pi -
         0.5 *
             ((c219 * c62) / c1 +
              (2. * c221 + 2. * c215 +
               6. * ae *
                   ((c218 * c62) / c1 +
                    (2. * c220 + c214 + 4. * ae * c208) / c8)) /
                  c8) *
             Pi) /
        c1;
    const double gz002210 = (c204 * c160 * c56) / c1 + c76 * c58 * c204 +
                            (-0.5 * c206 * c76 * c56) / c1;
    const double gz002201 =
        c160 * c2 * c208 + c76 * c51 * c208 + c76 * c2 * c222;
    const double gz002021 =
        c130 * c55 * c208 + c2 * c60 * c208 + c2 * c55 * c222;
    const double gz002120 = c138 * c55 * c204 + (c204 * c60 * c74) / c1 +
                            (-0.5 * c206 * c55 * c74) / c1;
    const double gz002102 = c138 * c2 * c211 + (c211 * c51 * c74) / c1 +
                            (-0.5 * c219 * c19 * Pi) / c10;
    const double gz002012 = (c211 * c130 * c56) / c1 + c2 * c58 * c211 +
                            (-0.5 * c219 * c54 * Pi) / c10;
    const double gz002111 = (c208 * c138 * c56 + c208 * c58 * c74) / c1 +
                            (-0.5 * c215 * c74 * c56) / c10;
    const double gz110300 = (c181 * c82 * c102) / c1 -
                            (-2. * c101 * c182 * c78) / c10 +
                            (c191 * c181 * c78) / c1;
    const double gz110030 = (c132 * c125 * c102) / c1 -
                            (-2. * c101 * c126 * c4) / c10 +
                            (c191 * c125 * c4) / c1;
    const double gz110003 = (-0.5 * c200 * c4 * c78) / c10 -
                            (c194 * c82 * c4 + c194 * c132 * c78) / c1;
    const double gz110210 =
        (c139 * c87 * c102 + c123 * c88 * c102) / c1 - c123 * c87 * c191;
    const double gz110201 = c123 * c82 * c192 - (c192 * c139 * c78) / c1 -
                            (-0.5 * c196 * c123 * c78) / c1;
    const double gz110021 = c132 * c94 * c192 - (c192 * c95 * c4) / c1 -
                            (-0.5 * c196 * c94 * c4) / c1;
    const double gz110120 =
        (c135 * c94 * c102 + c41 * c95 * c102) / c1 - c41 * c94 * c191;
    const double gz110102 = c41 * c82 * c193 - (c193 * c135 * c78) / c1 -
                            (-0.5 * c199 * c41 * c78) / c1;
    const double gz110012 = c132 * c87 * c193 - (c193 * c88 * c4) / c1 -
                            (-0.5 * c199 * c87 * c4) / c1;
    const double gz110111 =
        c135 * c87 * c192 + c41 * c88 * c192 + c41 * c87 * c202;
    const double gz101300 =
        c182 * c2 * c188 + c181 * c51 * c188 + c181 * c2 * c223;
    const double gz101030 = c132 * c57 * c188 - (c188 * c61 * c4) / c10 -
                            (-0.5 * c205 * c57 * c4) / c1;
    const double gz101003 = c132 * c2 * c224 - (c224 * c51 * c4) / c1 -
                            (-0.5 * c225 * c3 * Pi) / c10;
    const double gz101210 = (c188 * c139 * c56) / c1 + c123 * c58 * c188 +
                            (-0.5 * c205 * c123 * c56) / c1;
    const double gz101201 =
        c139 * c2 * c209 + c123 * c51 * c209 + c123 * c2 * c226;
    const double gz101021 = c132 * c55 * c209 - (c209 * c60 * c4) / c1 -
                            (-0.5 * c216 * c55 * c4) / c1;
    const double gz101120 =
        c135 * c55 * c188 + c41 * c60 * c188 + c41 * c55 * c223;
    const double gz101102 =
        c135 * c2 * c212 + c41 * c51 * c212 + c41 * c2 * c227;
    const double gz101012 = (c212 * c132 * c56) / c1 - (c212 * c58 * c4) / c1 +
                            (0.5 * c221 * c56 * c4) / c10;
    const double gz101111 = (c209 * c135 * c56) / c1 + c41 * c58 * c209 +
                            (-0.5 * c216 * c41 * c56) / c1;
    const double gz011300 = c161 * c82 * c188 - (c188 * c162 * c78) / c10 -
                            (-0.5 * c205 * c161 * c78) / c1;
    const double gz011030 =
        c130 * c125 * c188 + c2 * c126 * c188 + c2 * c125 * c223;
    const double gz011003 = c2 * c82 * c224 - (c224 * c130 * c78) / c1 -
                            (-0.5 * c225 * c47 * Pi) / c10;
    const double gz011210 =
        c160 * c87 * c188 + c76 * c88 * c188 + c76 * c87 * c223;
    const double gz011201 = c76 * c82 * c209 - (c209 * c160 * c78) / c1 -
                            (-0.5 * c216 * c76 * c78) / c1;
    const double gz011021 =
        c130 * c94 * c209 + c2 * c95 * c209 + c2 * c94 * c226;
    const double gz011120 = c138 * c94 * c188 + (c188 * c95 * c74) / c1 +
                            (-0.5 * c205 * c94 * c74) / c1;
    const double gz011102 = (c212 * c82 * c74) / c1 - (c212 * c138 * c78) / c1 +
                            (0.5 * c221 * c74 * c78) / c10;
    const double gz011012 =
        c130 * c87 * c212 + c2 * c88 * c212 + c2 * c87 * c227;
    const double gz011111 = c138 * c87 * c209 + (c209 * c88 * c74) / c1 +
                            (-0.5 * c216 * c87 * c74) / c1;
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
