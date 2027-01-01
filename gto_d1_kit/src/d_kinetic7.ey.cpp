/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_13(double ae,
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
    const double c20 = (c14 * c17) / c1 + (6. * c10) / c3;
    const double c21 = (c18 * c17) / c1 + (c19 + c16 + 6. * ae * c20) / c3;
    const double c22 = 2. * c8;
    const double c23 = (2. * c10 * c17) / c1 + (4. * ae * c12) / c22;
    const double c24 = (c19 * c17) / c1 + (2. * c15 + 6. * ae * c23) / c3;
    const double c25 = (c9 * c17) / c1 + (-4. * c7) / c22;
    const double c26 = (2. * ae * c2) / c3;
    const double c27 = (c17 * c12) / c8 + c26;
    const double c28 = c2 / c3;
    const double c29 = c28 - (c17 * c6) / c8;
    const double c30 = (c25 * c17) / c1 + (c27 + c9 + 2. * ae * c29) / c3;
    const double c31 = c2 * c17;
    const double c32 = (c27 * c17) / c1 + (c12 + 2. * ae * c31) / c22;
    const double c33 = c6 / c1;
    const double c34 = (c29 * c17) / c1 + (c31 / c1 - c33) / c3;
    const double c35 = (c30 * c17) / c1 + (c32 + 2. * c25 + 2. * ae * c34) / c3;
    const double c36 = std::pow(ae, 2);
    const double c37 = be * yAB;
    const double c38 = 2. * c1;
    const double c39 = 1. / c38;
    const double c40 = ae - 2. * c36 * (std::pow(c37 / c1, 2) + c39);
    const double c41 = c40 * c2;
    const double c42 = be * zAB;
    const double c43 = (ae - 2. * c36 * (std::pow(c42 / c1, 2) + c39)) * c2;
    const double c44 = ae * yAB;
    const double c45 = (c2 * std::pow(c44, 2)) / c8 + c28;
    const double c46 = c2 * c44;
    const double c47 = (c45 * c44) / c1 + (2. * c46) / c22;
    const double c48 = (c41 * c44) / c1 + (ae * 2. * be * c46) / c8;
    const double c49 = c41 / c38;
    const double c50 =
        (c48 * c44) / c1 + c49 + ((2. * be * c45 - c2) * ae) / c1;
    const double c51 = c50 * c44 + c48 + (2. * be * c47 - (2. * c46) / c1) * ae;
    const double c52 = ae * zAB;
    const double c53 = (c2 * std::pow(c52, 2)) / c8 + c28;
    const double c54 = c2 * c52;
    const double c55 = (c53 * c52) / c1 + (2. * c54) / c22;
    const double c56 = (c43 * c52) / c1 + (ae * 2. * be * c54) / c8;
    const double c57 = c43 / c38;
    const double c58 =
        (c56 * c52) / c1 + c57 + ((2. * be * c53 - c2) * ae) / c1;
    const double c59 = c58 * c52 + c56 + (2. * be * c55 - (2. * c54) / c1) * ae;
    const double c60 =
        (c24 * c17) / c1 +
        (2. * c19 + 6. * ae * ((c23 * c17) / c1 + (c11 + 4. * ae * c27) / c3)) /
            c3;
    const double c61 = c2 * c37;
    const double c62 = (c2 * std::pow(c17, 2)) / c8 + c28;
    const double c63 = (c32 * c17) / c1 + (2. * c27 + 2. * ae * c62) / c3;
    const double c64 = ae * c61;
    const double c65 = -2. * c64;
    const double c66 = be * c65;
    const double c67 = c66 / c8 - (c41 * c37) / c1;
    const double c68 = c28 - (c44 * c61) / c8;
    const double c69 = (c67 * c44) / c1 + c49 + (2. * be * c68 * ae) / c1;
    const double c70 = c61 / c1;
    const double c71 = (c68 * c44) / c1 + (c46 / c1 - c70) / c3;
    const double c72 = (c69 * c44) / c1 + (c48 + c67) / c38 +
                       ((2. * be * c71 + c70) * ae) / c1;
    const double c73 = 2. * c68;
    const double c74 = (c71 * c44) / c1 + (c45 + c73) / c3;
    const double c75 = (c72 * c44) / c1 + (c50 + 2. * c69) / c38 +
                       ((2. * be * c74 - c73) * ae) / c1;
    const double c76 = std::pow(c1, 3);
    const double c77 = c2 * c42;
    const double c78 = ae * c77;
    const double c79 = -2. * c78;
    const double c80 = be * c79;
    const double c81 = c80 / c8 - (c43 * c42) / c1;
    const double c82 = c28 - (c52 * c77) / c8;
    const double c83 = c77 / c1;
    const double c84 = (c82 * c52) / c1 + (c54 / c1 - c83) / c3;
    const double c85 = 2. * c82;
    const double c86 = (c84 * c52) / c1 + (c53 + c85) / c3;
    const double c87 = (c81 * c52) / c1 + c57 + (2. * be * c82 * ae) / c1;
    const double c88 = (c87 * c52) / c1 + (c56 + c81) / c38 +
                       ((2. * be * c84 + c83) * ae) / c1;
    const double c89 = (c88 * c52) / c1 + (c58 + 2. * c87) / c38 +
                       ((2. * be * c86 - c85) * ae) / c1;
    const double gx100300 =
        (-0.5 *
         ((c21 * c17) / c1 +
          (c24 + 2. * c18 +
           6. * ae * ((c20 * c17) / c1 + (c23 + c14 + 4. * ae * c25) / c3)) /
              c3) *
         Pi) /
            c1 +
        c35 * c41 * c2 + c35 * c2 * c43;
    const double gx100030 =
        -0.5 * c16 * c47 * c2 + (c2 * c9 * c51) / c1 + c9 * c47 * c43;
    const double gx100003 =
        -0.5 * c16 * c2 * c55 + c9 * c41 * c55 + (c9 * c2 * c59) / c1;
    const double gx100210 =
        (c2 * -0.5 * c21 * c46) / c1 + c30 * c48 * c2 + (c43 * c30 * c46) / c1;
    const double gx100201 =
        (-0.5 * c21 * c2 * c54 + c30 * c41 * c54) / c1 + c30 * c2 * c56;
    const double gx100021 =
        (-0.5 * c16 * c45 * c54 + c9 * c50 * c54) / c1 + c9 * c45 * c56;
    const double gx100120 =
        -0.5 * c18 * c45 * c2 + c25 * c50 * c2 + c25 * c45 * c43;
    const double gx100102 =
        -0.5 * c18 * c2 * c53 + c25 * c41 * c53 + c25 * c2 * c58;
    const double gx100012 =
        (c53 * -0.5 * c16 * c46) / c1 + c9 * c48 * c53 + (c58 * c9 * c46) / c1;
    const double gx100111 = (-0.5 * c18 * c46 * c54) / c8 +
                            (c25 * c48 * c54) / c1 + (c56 * c25 * c46) / c1;
    const double gx010300 =
        (c2 * 0.5 * c60 * c61) / c1 + c63 * c67 * c2 - (c43 * c63 * c61) / c1;
    const double gx010030 =
        (c2 * c75 * c12) / c1 - c15 * c74 * c2 + (c43 * c74 * c12) / c1;
    const double gx010003 =
        (c55 * c15 * c61 + c55 * c67 * c12) / c1 - (c59 * -2. * c7 * c61) / c76;
    const double gx010210 =
        -0.5 * c24 * c68 * c2 + c32 * c69 * c2 + c32 * c68 * c43;
    const double gx010201 = (0.5 * c24 * c61 * c54) / c8 +
                            (c32 * c67 * c54) / c1 - (c56 * c32 * c61) / c1;
    const double gx010021 = (c72 * c12 * c54) / c8 - (c15 * c71 * c54) / c1 +
                            (c56 * c71 * c12) / c1;
    const double gx010120 =
        -0.5 * c19 * c71 * c2 + c27 * c72 * c2 + c27 * c71 * c43;
    const double gx010102 =
        (c53 * 0.5 * c19 * c61) / c1 + c27 * c67 * c53 - (c58 * c27 * c61) / c1;
    const double gx010012 =
        (c53 * c69 * c12) / c1 - c15 * c68 * c53 + (c58 * c68 * c12) / c1;
    const double gx010111 =
        (-0.5 * c19 * c68 * c54 + c27 * c69 * c54) / c1 + c27 * c68 * c56;
    const double gx001300 =
        (0.5 * c60 * c2 * c77) / c1 - (c63 * c41 * c77) / c1 + c63 * c2 * c81;
    const double gx001030 = (c15 * c47 * c77) / c1 -
                            (-2. * c7 * c51 * c77) / c76 +
                            (c81 * c47 * c12) / c1;
    const double gx001003 =
        (c86 * c41 * c12) / c1 - c15 * c2 * c86 + (c89 * c2 * c12) / c1;
    const double gx001210 =
        (c81 * c32 * c46) / c1 -
        ((c32 * c48 * c77) / c1 + (-0.5 * c24 * c46 * c77) / c8);
    const double gx001201 =
        -0.5 * c24 * c2 * c82 + c32 * c41 * c82 + c32 * c2 * c87;
    const double gx001021 =
        (c82 * c50 * c12) / c1 - c15 * c45 * c82 + (c87 * c45 * c12) / c1;
    const double gx001120 =
        (0.5 * c19 * c45 * c77) / c1 - (c27 * c50 * c77) / c1 + c27 * c45 * c81;
    const double gx001102 =
        -0.5 * c19 * c2 * c84 + c27 * c41 * c84 + c27 * c2 * c88;
    const double gx001012 = (c84 * c48 * c12) / c1 - (c84 * c15 * c46) / c1 +
                            (c88 * -2. * c7 * c46) / c8;
    const double gx001111 = (c82 * -0.5 * c19 * c46) / c1 + c27 * c48 * c82 +
                            (c87 * c27 * c46) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx100210 - std::sqrt(0.625) * gx100030);
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx100111;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx100012 -
              (std::sqrt(0.375) * gx100210 + std::sqrt(0.375) * gx100030));
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gx100003 - 1.5 * gx100201 - 1.5 * gx100021);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx100102 -
              (std::sqrt(0.375) * gx100120 + std::sqrt(0.375) * gx100300));
    gx[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gx100201 - std::sqrt(3.75) * gx100021);
    gx[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gx100300 - std::sqrt(5.625) * gx100120);
    gx[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx010210 - std::sqrt(0.625) * gx010030);
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx010111;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx010012 -
              (std::sqrt(0.375) * gx010210 + std::sqrt(0.375) * gx010030));
    gx[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (gx010003 - 1.5 * gx010201 - 1.5 * gx010021);
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx010102 -
              (std::sqrt(0.375) * gx010120 + std::sqrt(0.375) * gx010300));
    gx[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gx010201 - std::sqrt(3.75) * gx010021);
    gx[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gx010300 - std::sqrt(5.625) * gx010120);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx001210 - std::sqrt(0.625) * gx001030);
    gx[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx001111;
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx001012 -
              (std::sqrt(0.375) * gx001210 + std::sqrt(0.375) * gx001030));
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (gx001003 - 1.5 * gx001201 - 1.5 * gx001021);
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx001102 -
              (std::sqrt(0.375) * gx001120 + std::sqrt(0.375) * gx001300));
    gx[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gx001201 - std::sqrt(3.75) * gx001021);
    gx[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gx001300 - std::sqrt(5.625) * gx001120);
    const double c90 = ae - 2. * c36 * (std::pow(c5 / c1, 2) + c39);
    const double c91 = c90 * c2;
    const double c92 = c13 / c8 - (c91 * c5) / c1;
    const double c93 = c91 / c38;
    const double c94 = (c92 * c17) / c1 + c93 + (2. * be * c29 * ae) / c1;
    const double c95 = (c91 * c17) / c1 + (ae * 2. * be * c31) / c8;
    const double c96 = (c94 * c17) / c1 + (c95 + c92) / c38 +
                       ((2. * be * c34 + c33) * ae) / c1;
    const double c97 =
        (c95 * c17) / c1 + c93 + ((2. * be * c62 - c2) * ae) / c1;
    const double c98 = 2. * c29;
    const double c99 = (c34 * c17) / c1 + (c62 + c98) / c3;
    const double c100 = (c96 * c17) / c1 + (c97 + 2. * c94) / c38 +
                        ((2. * be * c99 - c98) * ae) / c1;
    const double c101 = c4 - (-2. * c64 * c37) / c8;
    const double c102 = ae * c101;
    const double c103 = (-(4. * c66) / c1) / c3 - (2. * c102 * c37) / c1;
    const double c104 = ae * c103;
    const double c105 = (c44 * c65) / c8 + c26;
    const double c106 = (c105 * c44) / c1 + (c65 + 2. * ae * c46) / c22;
    const double c107 = (c106 * c44) / c1 + (2. * c105 + 2. * ae * c45) / c3;
    const double c108 = 2. * c102;
    const double c109 = (2. * c104 * c44) / c1 + (6. * ae * c108) / c3;
    const double c110 = (2. * c102 * c44) / c1 + (4. * ae * c65) / c22;
    const double c111 = (c109 * c44) / c1 + (2. * c104 + 6. * ae * c110) / c3;
    const double c112 =
        (c111 * c44) / c1 +
        (2. * c109 +
         6. * ae * ((c110 * c44) / c1 + (c108 + 4. * ae * c105) / c3)) /
            c3;
    const double c113 = -0.5 * c109;
    const double c114 = -0.5 * c111;
    const double c115 = (c62 * c17) / c1 + (2. * c31) / c22;
    const double c116 =
        c97 * c17 + c95 + (2. * be * c115 - (2. * c31) / c1) * ae;
    const double c117 = (-6. * be * c108) / c3 - (2. * c104 * c37) / c1;
    const double c118 = -0.5 * c117;
    const double c119 = (c101 * c44) / c1 + (-4. * c64) / c22;
    const double c120 = (c119 * c44) / c1 + (c105 + c101 + 2. * ae * c68) / c3;
    const double c121 =
        (c120 * c44) / c1 + (c106 + 2. * c119 + 2. * ae * c71) / c3;
    const double c122 = (c117 * c44) / c1 + (8. * c104) / c3;
    const double c123 = (c103 * c44) / c1 + (6. * c102) / c3;
    const double c124 = (c122 * c44) / c1 + (c109 + c117 + 6. * ae * c123) / c3;
    const double c125 = -0.5 * c122;
    const double gy100300 =
        (c2 * c100 * c65) / c1 - c99 * c104 * c2 + (c43 * c99 * c65) / c1;
    const double gy100030 =
        c92 * c107 * c2 - (c2 * -0.5 * c112 * c6) / c1 - (c43 * c107 * c6) / c1;
    const double gy100003 =
        (c55 * c92 * c65 + c55 * c104 * c6) / c1 - (c59 * -2. * c64 * c6) / c76;
    const double gy100210 =
        c96 * c105 * c2 + c34 * c113 * c2 + c34 * c105 * c43;
    const double gy100201 = (c96 * c65 * c54) / c8 - (c34 * c104 * c54) / c1 +
                            (c56 * c34 * c65) / c1;
    const double gy100021 = (c92 * c106 * c54) / c1 -
                            (c54 * -0.5 * c111 * c6) / c8 -
                            (c56 * c106 * c6) / c1;
    const double gy100120 =
        c94 * c106 * c2 + c29 * c114 * c2 + c29 * c106 * c43;
    const double gy100102 =
        (c53 * c94 * c65) / c1 - c29 * c104 * c53 + (c58 * c29 * c65) / c1;
    const double gy100012 = c92 * c105 * c53 - (c53 * -0.5 * c109 * c6) / c1 -
                            (c58 * c105 * c6) / c1;
    const double gy100111 =
        (c94 * c105 * c54 + c29 * c113 * c54) / c1 + c29 * c105 * c56;
    const double gy010300 =
        (c2 * c101 * c116) / c1 + c115 * c118 * c2 + c115 * c101 * c43;
    const double gy010030 =
        c91 * c121 * c2 +
        (-0.5 *
         ((c124 * c44) / c1 +
          (c111 + 2. * c122 +
           6. * ae *
               ((c123 * c44) / c1 + (c110 + c103 + 4. * ae * c119) / c3)) /
              c3) *
         Pi) /
            c1 +
        c2 * c121 * c43;
    const double gy010003 =
        c91 * c101 * c55 + c2 * c118 * c55 + (c2 * c101 * c59) / c1;
    const double gy010210 =
        c97 * c119 * c2 + c62 * c125 * c2 + c62 * c119 * c43;
    const double gy010201 =
        (c97 * c101 * c54 + c62 * c118 * c54) / c1 + c62 * c101 * c56;
    const double gy010021 =
        (c91 * c120 * c54 + c2 * -0.5 * c124 * c54) / c1 + c2 * c120 * c56;
    const double gy010120 = c95 * c120 * c2 + (c2 * -0.5 * c124 * c31) / c1 +
                            (c43 * c120 * c31) / c1;
    const double gy010102 = c95 * c101 * c53 + (c53 * -0.5 * c117 * c31) / c1 +
                            (c58 * c101 * c31) / c1;
    const double gy010012 =
        c91 * c119 * c53 + c2 * c125 * c53 + c2 * c119 * c58;
    const double gy010111 = (c95 * c119 * c54) / c1 +
                            (-0.5 * c122 * c31 * c54) / c8 +
                            (c56 * c119 * c31) / c1;
    const double gy001300 = (c115 * c104 * c77) / c1 -
                            (c116 * c65 * c77) / c76 + (c81 * c115 * c65) / c1;
    const double gy001030 =
        c2 * c107 * c81 - (c2 * -0.5 * c112 * c77 + c91 * c107 * c77) / c1;
    const double gy001003 =
        (c86 * c91 * c65) / c1 - c2 * c104 * c86 + (c89 * c2 * c65) / c1;
    const double gy001210 =
        c62 * c105 * c81 - (c62 * c113 * c77 + c97 * c105 * c77) / c1;
    const double gy001201 =
        (c82 * c97 * c65) / c1 - c62 * c104 * c82 + (c87 * c62 * c65) / c1;
    const double gy001021 =
        c91 * c106 * c82 + c2 * c114 * c82 + c2 * c106 * c87;
    const double gy001120 = (-(-0.5 * c111 * c31 * c77) / c1) / c1 -
                            (c95 * c106 * c77) / c1 + (c81 * c106 * c31) / c1;
    const double gy001102 = (c84 * c95 * c65) / c1 - (c84 * c104 * c31) / c1 +
                            (c88 * c31 * c65) / c8;
    const double gy001012 =
        c91 * c105 * c84 + c2 * c113 * c84 + c2 * c105 * c88;
    const double gy001111 = c95 * c105 * c82 + (c82 * -0.5 * c109 * c31) / c1 +
                            (c87 * c105 * c31) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy100210 - std::sqrt(0.625) * gy100030);
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy100111;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy100012 -
              (std::sqrt(0.375) * gy100210 + std::sqrt(0.375) * gy100030));
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gy100003 - 1.5 * gy100201 - 1.5 * gy100021);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy100102 -
              (std::sqrt(0.375) * gy100120 + std::sqrt(0.375) * gy100300));
    gy[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gy100201 - std::sqrt(3.75) * gy100021);
    gy[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gy100300 - std::sqrt(5.625) * gy100120);
    gy[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy010210 - std::sqrt(0.625) * gy010030);
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy010111;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy010012 -
              (std::sqrt(0.375) * gy010210 + std::sqrt(0.375) * gy010030));
    gy[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (gy010003 - 1.5 * gy010201 - 1.5 * gy010021);
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy010102 -
              (std::sqrt(0.375) * gy010120 + std::sqrt(0.375) * gy010300));
    gy[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gy010201 - std::sqrt(3.75) * gy010021);
    gy[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gy010300 - std::sqrt(5.625) * gy010120);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy001210 - std::sqrt(0.625) * gy001030);
    gy[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy001111;
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy001012 -
              (std::sqrt(0.375) * gy001210 + std::sqrt(0.375) * gy001030));
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (gy001003 - 1.5 * gy001201 - 1.5 * gy001021);
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy001102 -
              (std::sqrt(0.375) * gy001120 + std::sqrt(0.375) * gy001300));
    gy[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gy001201 - std::sqrt(3.75) * gy001021);
    gy[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gy001300 - std::sqrt(5.625) * gy001120);
    const double c126 = c4 - (-2. * c78 * c42) / c8;
    const double c127 = ae * c126;
    const double c128 = (-(4. * c80) / c1) / c3 - (2. * c127 * c42) / c1;
    const double c129 = ae * c128;
    const double c130 = (c52 * c79) / c8 + c26;
    const double c131 = (c130 * c52) / c1 + (c79 + 2. * ae * c54) / c22;
    const double c132 = (c131 * c52) / c1 + (2. * c130 + 2. * ae * c53) / c3;
    const double c133 = 2. * c127;
    const double c134 = (2. * c129 * c52) / c1 + (6. * ae * c133) / c3;
    const double c135 = (2. * c127 * c52) / c1 + (4. * ae * c79) / c22;
    const double c136 = (c134 * c52) / c1 + (2. * c129 + 6. * ae * c135) / c3;
    const double c137 =
        (c136 * c52) / c1 +
        (2. * c134 +
         6. * ae * ((c135 * c52) / c1 + (c133 + 4. * ae * c130) / c3)) /
            c3;
    const double c138 = -0.5 * c134;
    const double c139 = -0.5 * c136;
    const double c140 = (-6. * be * c133) / c3 - (2. * c129 * c42) / c1;
    const double c141 = -0.5 * c140;
    const double c142 = (c126 * c52) / c1 + (-4. * c78) / c22;
    const double c143 = (c142 * c52) / c1 + (c130 + c126 + 2. * ae * c82) / c3;
    const double c144 =
        (c143 * c52) / c1 + (c131 + 2. * c142 + 2. * ae * c84) / c3;
    const double c145 = (c140 * c52) / c1 + (8. * c129) / c3;
    const double c146 = (c128 * c52) / c1 + (6. * c127) / c3;
    const double c147 = (c145 * c52) / c1 + (c134 + c140 + 6. * ae * c146) / c3;
    const double c148 = -0.5 * c145;
    const double gz100300 =
        (c100 * c2 * c79 + c99 * c41 * c79) / c1 - c99 * c2 * c129;
    const double gz100030 = (c92 * c47 * c79) / c1 -
                            (-2. * c78 * c51 * c6) / c76 +
                            (c129 * c47 * c6) / c1;
    const double gz100003 =
        c92 * c2 * c132 - (c132 * c41 * c6) / c1 - (-0.5 * c137 * c5 * Pi) / c8;
    const double gz100210 = (c96 * c46 * c79) / c8 + (c34 * c48 * c79) / c1 -
                            (c129 * c34 * c46) / c1;
    const double gz100201 =
        c96 * c2 * c130 + c34 * c41 * c130 + c34 * c2 * c138;
    const double gz100021 = c92 * c45 * c130 - (c130 * c50 * c6) / c1 -
                            (-0.5 * c134 * c45 * c6) / c1;
    const double gz100120 =
        (c94 * c45 * c79 + c29 * c50 * c79) / c1 - c29 * c45 * c129;
    const double gz100102 =
        c94 * c2 * c131 + c29 * c41 * c131 + c29 * c2 * c139;
    const double gz100012 = (c131 * c92 * c46) / c1 - (c131 * c48 * c6) / c1 +
                            (0.5 * c136 * c46 * c6) / c8;
    const double gz100111 = (c130 * c94 * c46) / c1 + c29 * c48 * c130 +
                            (-0.5 * c134 * c29 * c46) / c1;
    const double gz010300 = (c115 * c67 * c79) / c1 -
                            (-2. * c78 * c116 * c61) / c76 +
                            (c129 * c115 * c61) / c1;
    const double gz010030 =
        (c91 * c74 * c79 + c2 * c75 * c79) / c1 - c2 * c74 * c129;
    const double gz010003 = c2 * c67 * c132 - (c132 * c91 * c61) / c1 -
                            (-0.5 * c137 * c37 * Pi) / c8;
    const double gz010210 =
        (c97 * c68 * c79 + c62 * c69 * c79) / c1 - c62 * c68 * c129;
    const double gz010201 = c62 * c67 * c130 - (c130 * c97 * c61) / c1 -
                            (-0.5 * c134 * c62 * c61) / c1;
    const double gz010021 =
        c91 * c71 * c130 + c2 * c72 * c130 + c2 * c71 * c138;
    const double gz010120 = (c95 * c71 * c79) / c1 + (c72 * c31 * c79) / c8 -
                            (c129 * c71 * c31) / c1;
    const double gz010102 = (c131 * c67 * c31) / c1 - (c131 * c95 * c61) / c1 +
                            (0.5 * c136 * c31 * c61) / c8;
    const double gz010012 =
        c91 * c68 * c131 + c2 * c69 * c131 + c2 * c68 * c139;
    const double gz010111 = c95 * c68 * c130 + (c130 * c69 * c31) / c1 +
                            (-0.5 * c134 * c68 * c31) / c1;
    const double gz001300 =
        (c126 * c2 * c116) / c1 + c115 * c41 * c126 + c115 * c2 * c141;
    const double gz001030 =
        c91 * c47 * c126 + (c126 * c2 * c51) / c1 + c2 * c47 * c141;
    const double gz001003 =
        (c144 * c90 * Pi + c144 * c40 * Pi -
         0.5 *
             ((c147 * c52) / c1 +
              (c136 + 2. * c145 +
               6. * ae *
                   ((c146 * c52) / c1 + (c135 + c128 + 4. * ae * c142) / c3)) /
                  c3) *
             Pi) /
        c1;
    const double gz001210 = (c126 * c97 * c46) / c1 + c62 * c48 * c126 +
                            (-0.5 * c140 * c62 * c46) / c1;
    const double gz001201 =
        c97 * c2 * c142 + c62 * c41 * c142 + c62 * c2 * c148;
    const double gz001021 =
        c91 * c45 * c142 + c2 * c50 * c142 + c2 * c45 * c148;
    const double gz001120 = c95 * c45 * c126 + (c126 * c50 * c31) / c1 +
                            (-0.5 * c140 * c45 * c31) / c1;
    const double gz001102 = c95 * c2 * c143 + (c143 * c41 * c31) / c1 +
                            (-0.5 * c147 * c17 * Pi) / c8;
    const double gz001012 = (c143 * c91 * c46) / c1 + c2 * c48 * c143 +
                            (-0.5 * c147 * c44 * Pi) / c8;
    const double gz001111 = (c142 * c95 * c46 + c142 * c48 * c31) / c1 +
                            (-0.5 * c145 * c31 * c46) / c8;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz100210 - std::sqrt(0.625) * gz100030);
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz100111;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz100012 -
              (std::sqrt(0.375) * gz100210 + std::sqrt(0.375) * gz100030));
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gz100003 - 1.5 * gz100201 - 1.5 * gz100021);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz100102 -
              (std::sqrt(0.375) * gz100120 + std::sqrt(0.375) * gz100300));
    gz[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gz100201 - std::sqrt(3.75) * gz100021);
    gz[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gz100300 - std::sqrt(5.625) * gz100120);
    gz[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz010210 - std::sqrt(0.625) * gz010030);
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz010111;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz010012 -
              (std::sqrt(0.375) * gz010210 + std::sqrt(0.375) * gz010030));
    gz[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (gz010003 - 1.5 * gz010201 - 1.5 * gz010021);
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz010102 -
              (std::sqrt(0.375) * gz010120 + std::sqrt(0.375) * gz010300));
    gz[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gz010201 - std::sqrt(3.75) * gz010021);
    gz[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gz010300 - std::sqrt(5.625) * gz010120);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz001210 - std::sqrt(0.625) * gz001030);
    gz[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz001111;
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz001012 -
              (std::sqrt(0.375) * gz001210 + std::sqrt(0.375) * gz001030));
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (gz001003 - 1.5 * gz001201 - 1.5 * gz001021);
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz001102 -
              (std::sqrt(0.375) * gz001120 + std::sqrt(0.375) * gz001300));
    gz[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gz001201 - std::sqrt(3.75) * gz001021);
    gz[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gz001300 - std::sqrt(5.625) * gz001120);
}
