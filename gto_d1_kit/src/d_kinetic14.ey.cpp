/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_32(double ae,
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
    const double c17 = 2. * c16;
    const double c18 = (c11 - 4. * be * c9) / c3 - (c14 * c5) / c1;
    const double c19 = 2. * c15;
    const double c20 = (c19 - 6. * be * c14) / c3 - (c16 * c5) / c1;
    const double c21 = (c17 - 6. * be * c18) / c3 - (c20 * c5) / c1;
    const double c22 = ae * xAB;
    const double c23 = 2. * c14;
    const double c24 = (c12 / c1 - (-2. * be * c6) / c1) / c3 - (c9 * c5) / c1;
    const double c25 = (c23 - 4. * be * c24) / c3 - (c18 * c5) / c1;
    const double c26 = (c21 * c22) / c1 + (3. * c20 + 6. * ae * c25) / c3;
    const double c27 = (c20 * c22) / c1 + (c17 + 6. * ae * c18) / c3;
    const double c28 = 2. * c9;
    const double c29 = c2 / c3;
    const double c30 = (c2 * std::pow(c5, 2)) / c8 + c29;
    const double c31 = (c28 - 2. * be * c30) / c3 - (c24 * c5) / c1;
    const double c32 = 2. * c8;
    const double c33 = (-2. * c6) / c32;
    const double c34 = c33 - (c30 * c5) / c1;
    const double c35 = 2. * ae * c34;
    const double c36 = (c31 * c22) / c1 + (3. * c24 + c35) / c3;
    const double c37 = 2. * ae * c30;
    const double c38 = (c24 * c22) / c1 + (c28 + c37) / c3;
    const double c39 = (c34 * c22) / c1 + (3. * c30) / c3;
    const double c40 = (c36 * c22) / c1 + (3. * c38 + c31 + 2. * ae * c39) / c3;
    const double c41 = std::pow(ae, 2);
    const double c42 = be * yAB;
    const double c43 = 2. * c1;
    const double c44 = 1. / c43;
    const double c45 = ae - 2. * c41 * (std::pow(c42 / c1, 2) + c44);
    const double c46 = c45 * c2;
    const double c47 = be * zAB;
    const double c48 = (ae - 2. * c41 * (std::pow(c47 / c1, 2) + c44)) * c2;
    const double c49 = ae * yAB;
    const double c50 = (c2 * std::pow(c49, 2)) / c8 + c29;
    const double c51 = c2 * c49;
    const double c52 = (c46 * c49) / c1 + (ae * 2. * be * c51) / c8;
    const double c53 = c46 / c43;
    const double c54 =
        (c52 * c49) / c1 + c53 + ((2. * be * c50 - c2) * ae) / c1;
    const double c55 = ae * zAB;
    const double c56 = (c2 * std::pow(c55, 2)) / c8 + c29;
    const double c57 = c2 * c55;
    const double c58 = (c48 * c55) / c1 + (ae * 2. * be * c57) / c8;
    const double c59 = c48 / c43;
    const double c60 =
        (c58 * c55) / c1 + c59 + ((2. * be * c56 - c2) * ae) / c1;
    const double c61 = (2. * c15 * c22) / c1 + (6. * ae * c11) / c3;
    const double c62 =
        (c61 * c22) / c1 +
        (c19 + 6. * ae * ((2. * c10 * c22) / c1 + (4. * ae * c12) / c32)) / c3;
    const double c63 = c2 * c42;
    const double c64 = (-2. * c63) / c32;
    const double c65 = (c2 * std::pow(c42, 2)) / c8 + c29;
    const double c66 = c64 - (c65 * c42) / c1;
    const double c67 = (2. * ae * c2) / c3;
    const double c68 = (c22 * c12) / c8 + c67;
    const double c69 = c2 * c22;
    const double c70 = (c68 * c22) / c1 + (c12 + 2. * ae * c69) / c32;
    const double c71 = ae * c63;
    const double c72 = -2. * c71;
    const double c73 = be * c72;
    const double c74 = c73 / c8 - (c46 * c42) / c1;
    const double c75 = 2. * ae * c65;
    const double c76 = c53 - (c74 * c42) / c1 + ((c75 - c2) * be) / c1;
    const double c77 = 2. * ae * c66;
    const double c78 =
        c74 / c1 - (c76 * c42) / c1 + ((c77 - (-2. * c63) / c1) * be) / c1;
    const double c79 = (c66 * c49) / c1 + (3. * c65) / c3;
    const double c80 =
        (c78 * c49) / c1 + (3. * c76) / c43 + (2. * be * c79 * ae) / c1;
    const double c81 = (c65 * c49) / c1 + c64;
    const double c82 = c76 * c49 + c74 + 2. * be * c81 * ae;
    const double c83 = (c79 * c49) / c1 + (3. * c81 + c66) / c3;
    const double c84 = (c80 * c49) / c1 + ((3. * c82) / c1 + c78) / c43 +
                       ((2. * be * c83 - c66) * ae) / c1;
    const double c85 = c2 * c47;
    const double c86 = (-2. * c85) / c32;
    const double c87 = (c2 * std::pow(c47, 2)) / c8 + c29;
    const double c88 = c86 - (c87 * c47) / c1;
    const double c89 = ae * c85;
    const double c90 = -2. * c89;
    const double c91 = be * c90;
    const double c92 = c91 / c8 - (c48 * c47) / c1;
    const double c93 = 2. * ae * c87;
    const double c94 = c59 - (c92 * c47) / c1 + ((c93 - c2) * be) / c1;
    const double c95 = 2. * ae * c88;
    const double c96 =
        c92 / c1 - (c94 * c47) / c1 + ((c95 - (-2. * c85) / c1) * be) / c1;
    const double c97 = (c88 * c55) / c1 + (3. * c87) / c3;
    const double c98 = (c87 * c55) / c1 + c86;
    const double c99 = (c97 * c55) / c1 + (3. * c98 + c88) / c3;
    const double c100 =
        (c96 * c55) / c1 + (3. * c94) / c43 + (2. * be * c97 * ae) / c1;
    const double c101 = c94 * c55 + c92 + 2. * be * c98 * ae;
    const double c102 = (c100 * c55) / c1 + ((3. * c101) / c1 + c96) / c43 +
                        ((2. * be * c99 - c88) * ae) / c1;
    const double c103 = (c16 * c22) / c1 + (8. * c15) / c3;
    const double c104 =
        (c27 * c22) / c1 +
        (2. * c103 + c20 +
         6. * ae * ((c18 * c22) / c1 + (c23 + 4. * ae * c24) / c3)) /
            c3;
    const double c105 = (c9 * c22) / c1 + (-4. * c7) / c32;
    const double c106 = (c30 * c22) / c1 + c33;
    const double c107 =
        (c38 * c22) / c1 + (2. * c105 + c24 + 2. * ae * c106) / c3;
    const double c108 = c29 - (c49 * c63) / c8;
    const double c109 = c63 / c1;
    const double c110 = (c108 * c49) / c1 + (c51 / c1 - c109) / c3;
    const double c111 = (c74 * c49) / c1 + c53 + (2. * be * c108 * ae) / c1;
    const double c112 = (c111 * c49) / c1 + (c52 + c74) / c43 +
                        ((2. * be * c110 + c109) * ae) / c1;
    const double c113 = c29 - (c55 * c85) / c8;
    const double c114 = c85 / c1;
    const double c115 = (c113 * c55) / c1 + (c57 / c1 - c114) / c3;
    const double c116 = (c92 * c55) / c1 + c59 + (2. * be * c113 * ae) / c1;
    const double c117 = (c116 * c55) / c1 + (c58 + c92) / c43 +
                        ((2. * be * c115 + c114) * ae) / c1;
    const double c118 = (c81 * c49) / c1 + (2. * c108 + c65) / c3;
    const double c119 = (c49 * c82) / c8 + (2. * c111 + c76) / c43 +
                        ((2. * be * c118 - c65) * ae) / c1;
    const double c120 =
        (c103 * c22) / c1 +
        (c61 + c16 + 6. * ae * ((c14 * c22) / c1 + (6. * c10) / c3)) / c3;
    const double c121 = c29 - (c22 * c6) / c8;
    const double c122 = (c105 * c22) / c1 + (c68 + c9 + 2. * ae * c121) / c3;
    const double c123 = (c98 * c55) / c1 + (2. * c113 + c87) / c3;
    const double c124 = (c55 * c101) / c8 + (2. * c116 + c94) / c43 +
                        ((2. * be * c123 - c87) * ae) / c1;
    const double gx300200 =
        (-0.5 *
         ((c26 * c22) / c1 +
          (3. * c27 + c21 +
           6. * ae * ((c25 * c22) / c1 + (3. * c18 + 4. * ae * c31) / c3)) /
              c3) *
         Pi) /
            c1 +
        c40 * c46 * c2 + c40 * c2 * c48;
    const double gx300020 =
        -0.5 * c21 * c50 * c2 + c31 * c54 * c2 + c31 * c50 * c48;
    const double gx300002 =
        -0.5 * c21 * c2 * c56 + c31 * c46 * c56 + c31 * c2 * c60;
    const double gx300110 =
        (c2 * -0.5 * c26 * c51) / c1 + c36 * c52 * c2 + (c48 * c36 * c51) / c1;
    const double gx300101 =
        (-0.5 * c26 * c2 * c57 + c36 * c46 * c57) / c1 + c36 * c2 * c58;
    const double gx300011 = (-0.5 * c21 * c51 * c57) / c8 +
                            (c31 * c52 * c57) / c1 + (c58 * c31 * c51) / c1;
    const double gx030200 =
        -0.5 * c62 * c66 * c2 + c70 * c78 * c2 + c70 * c66 * c48;
    const double gx030020 =
        (c2 * c84 * c12) / c1 - c15 * c83 * c2 + (c48 * c83 * c12) / c1;
    const double gx030002 =
        (c56 * c78 * c12) / c1 - c15 * c66 * c56 + (c60 * c66 * c12) / c1;
    const double gx030110 =
        -0.5 * c61 * c79 * c2 + c68 * c80 * c2 + c68 * c79 * c48;
    const double gx030101 =
        (-0.5 * c61 * c66 * c57 + c68 * c78 * c57) / c1 + c68 * c66 * c58;
    const double gx030011 = (c80 * c12 * c57) / c8 - (c15 * c79 * c57) / c1 +
                            (c58 * c79 * c12) / c1;
    const double gx003200 =
        -0.5 * c62 * c2 * c88 + c70 * c46 * c88 + c70 * c2 * c96;
    const double gx003020 =
        (c88 * c54 * c12) / c1 - c15 * c50 * c88 + (c96 * c50 * c12) / c1;
    const double gx003002 =
        (c99 * c46 * c12) / c1 - c15 * c2 * c99 + (c102 * c2 * c12) / c1;
    const double gx003110 = (c88 * -0.5 * c61 * c51) / c1 + c68 * c52 * c88 +
                            (c96 * c68 * c51) / c1;
    const double gx003101 =
        -0.5 * c61 * c2 * c97 + c68 * c46 * c97 + c68 * c2 * c100;
    const double gx003011 = (c97 * c52 * c12) / c1 - (c97 * c15 * c51) / c1 +
                            (c100 * -2. * c7 * c51) / c8;
    const double gx210200 = (c2 * 0.5 * c104 * c63) / c1 + c107 * c74 * c2 -
                            (c48 * c107 * c63) / c1;
    const double gx210020 =
        -0.5 * c20 * c110 * c2 + c24 * c112 * c2 + c24 * c110 * c48;
    const double gx210002 =
        (c56 * 0.5 * c20 * c63) / c1 + c24 * c74 * c56 - (c60 * c24 * c63) / c1;
    const double gx210110 =
        -0.5 * c27 * c108 * c2 + c38 * c111 * c2 + c38 * c108 * c48;
    const double gx210101 = (0.5 * c27 * c63 * c57) / c8 +
                            (c38 * c74 * c57) / c1 - (c58 * c38 * c63) / c1;
    const double gx210011 =
        (-0.5 * c20 * c108 * c57 + c24 * c111 * c57) / c1 + c24 * c108 * c58;
    const double gx201200 = (0.5 * c104 * c2 * c85) / c1 -
                            (c107 * c46 * c85) / c1 + c107 * c2 * c92;
    const double gx201020 =
        (0.5 * c20 * c50 * c85) / c1 - (c24 * c54 * c85) / c1 + c24 * c50 * c92;
    const double gx201002 =
        -0.5 * c20 * c2 * c115 + c24 * c46 * c115 + c24 * c2 * c117;
    const double gx201110 =
        (c92 * c38 * c51) / c1 -
        ((c38 * c52 * c85) / c1 + (-0.5 * c27 * c51 * c85) / c8);
    const double gx201101 =
        -0.5 * c27 * c2 * c113 + c38 * c46 * c113 + c38 * c2 * c116;
    const double gx201011 = (c113 * -0.5 * c20 * c51) / c1 + c24 * c52 * c113 +
                            (c116 * c24 * c51) / c1;
    const double gx021200 =
        (0.5 * c62 * c65 * c85) / c1 - (c70 * c76 * c85) / c1 + c70 * c65 * c92;
    const double gx021020 = (c15 * c118 * c85) / c1 - (c119 * c12 * c85) / c8 +
                            (c92 * c118 * c12) / c1;
    const double gx021002 =
        (c115 * c76 * c12) / c1 - c15 * c65 * c115 + (c117 * c65 * c12) / c1;
    const double gx021110 =
        (0.5 * c61 * c81 * c85) / c1 - (c68 * c82 * c85) / c8 + c68 * c81 * c92;
    const double gx021101 =
        -0.5 * c61 * c65 * c113 + c68 * c76 * c113 + c68 * c65 * c116;
    const double gx021011 = (c113 * -2. * c7 * c82) / c8 - c15 * c81 * c113 +
                            (c116 * c81 * c12) / c1;
    const double gx120200 =
        -0.5 * c120 * c65 * c2 + c122 * c76 * c2 + c122 * c65 * c48;
    const double gx120020 =
        -0.5 * c16 * c118 * c2 + c9 * c119 * c2 + c9 * c118 * c48;
    const double gx120002 =
        -0.5 * c16 * c65 * c56 + c9 * c76 * c56 + c9 * c65 * c60;
    const double gx120110 =
        -0.5 * c103 * c81 * c2 + (c2 * c105 * c82) / c1 + c105 * c81 * c48;
    const double gx120101 =
        (-0.5 * c103 * c65 * c57 + c105 * c76 * c57) / c1 + c105 * c65 * c58;
    const double gx120011 =
        (-0.5 * c16 * c81 * c57) / c1 + (c9 * c82 * c57) / c8 + c9 * c81 * c58;
    const double gx102200 =
        -0.5 * c120 * c2 * c87 + c122 * c46 * c87 + c122 * c2 * c94;
    const double gx102020 =
        -0.5 * c16 * c50 * c87 + c9 * c54 * c87 + c9 * c50 * c94;
    const double gx102002 =
        -0.5 * c16 * c2 * c123 + c9 * c46 * c123 + c9 * c2 * c124;
    const double gx102110 = (c87 * -0.5 * c103 * c51) / c1 + c105 * c52 * c87 +
                            (c94 * c105 * c51) / c1;
    const double gx102101 =
        -0.5 * c103 * c2 * c98 + c105 * c46 * c98 + (c105 * c2 * c101) / c1;
    const double gx102011 =
        (c98 * -0.5 * c16 * c51) / c1 + c9 * c52 * c98 + (c9 * c51 * c101) / c8;
    const double gx012200 =
        (c87 * 0.5 * c62 * c63) / c1 + c70 * c74 * c87 - (c94 * c70 * c63) / c1;
    const double gx012020 =
        (c87 * c112 * c12) / c1 - c15 * c110 * c87 + (c94 * c110 * c12) / c1;
    const double gx012002 = (c123 * c15 * c63 + c123 * c74 * c12) / c1 -
                            (c124 * -2. * c7 * c63) / c8;
    const double gx012110 =
        -0.5 * c61 * c108 * c87 + c68 * c111 * c87 + c68 * c108 * c94;
    const double gx012101 = (c98 * 0.5 * c61 * c63) / c1 + c68 * c74 * c98 -
                            (c101 * c68 * c63) / c8;
    const double gx012011 =
        (c98 * c111 * c12) / c1 - c15 * c108 * c98 + (c108 * c12 * c101) / c8;
    const double gx111200 =
        -((c92 * c122 * c63) / c1 + (c122 * c74 * c85) / c1 +
          (0.5 * c120 * c63 * c85) / c8);
    const double gx111020 = (0.5 * c16 * c110 * c85) / c1 -
                            (c9 * c112 * c85) / c1 + c9 * c110 * c92;
    const double gx111002 = (c115 * 0.5 * c16 * c63) / c1 + c9 * c74 * c115 -
                            (c117 * c9 * c63) / c1;
    const double gx111110 = (0.5 * c103 * c108 * c85) / c1 -
                            (c105 * c111 * c85) / c1 + c105 * c108 * c92;
    const double gx111101 = (c113 * 0.5 * c103 * c63) / c1 + c105 * c74 * c113 -
                            (c116 * c105 * c63) / c1;
    const double gx111011 =
        -0.5 * c16 * c108 * c113 + c9 * c111 * c113 + c9 * c108 * c116;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gx210110 - std::sqrt(1.875) * gx030110);
    gx[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(16.875) * gx210011 - std::sqrt(1.875) * gx030011);
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.15625) * gx030200 + std::sqrt(0.15625) * gx030020 -
              std::sqrt(0.625) * gx030002 - std::sqrt(1.40625) * gx210200 -
              std::sqrt(1.40625) * gx210020 + std::sqrt(5.625) * gx210002);
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(16.875) * gx210101 - std::sqrt(1.875) * gx030101);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gx030020 - std::sqrt(0.46875) * gx030200 +
              std::sqrt(4.21875) * gx210200 - std::sqrt(4.21875) * gx210020);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(45.) * gx111110;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gx111011;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(15.0) * gx111002 -
              (std::sqrt(3.75) * gx111020 + std::sqrt(3.75) * gx111200));
    gx[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(45.) * gx111101;
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(11.25) * gx111200 - std::sqrt(11.25) * gx111020);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gx012110 -
              (std::sqrt(1.125) * gx210110 + std::sqrt(1.125) * gx030110));
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gx012011 -
              (std::sqrt(1.125) * gx210011 + std::sqrt(1.125) * gx030011));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gx030200 + std::sqrt(0.09375) * gx030020 -
              std::sqrt(0.375) * gx030002 + std::sqrt(0.09375) * gx210200 +
              std::sqrt(0.09375) * gx210020 - std::sqrt(0.375) * gx210002 -
              std::sqrt(1.5) * gx012200 - std::sqrt(1.5) * gx012020 +
              std::sqrt(6.0) * gx012002);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gx012101 -
              (std::sqrt(1.125) * gx210101 + std::sqrt(1.125) * gx030101));
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gx030020 - std::sqrt(0.28125) * gx030200 -
              std::sqrt(0.28125) * gx210200 + std::sqrt(0.28125) * gx210020 +
              std::sqrt(4.5) * gx012200 - std::sqrt(4.5) * gx012020);
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gx003110 - std::sqrt(6.75) * gx201110 -
              std::sqrt(6.75) * gx021110);
    gx[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gx003011 - std::sqrt(6.75) * gx201011 -
              std::sqrt(6.75) * gx021011);
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx003200 - 0.5 * gx003020 + gx003002 + 0.75 * gx201200 +
              0.75 * gx201020 - 1.5 * gx201002 + 0.75 * gx021200 +
              0.75 * gx021020 - 1.5 * gx021002);
    gx[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx003101 - std::sqrt(6.75) * gx201101 -
              std::sqrt(6.75) * gx021101);
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gx003200 - std::sqrt(0.75) * gx003020 -
              std::sqrt(1.6875) * gx201200 + std::sqrt(1.6875) * gx201020 -
              std::sqrt(1.6875) * gx021200 + std::sqrt(1.6875) * gx021020);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gx102110 -
              (std::sqrt(1.125) * gx120110 + std::sqrt(1.125) * gx300110));
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gx102011 -
              (std::sqrt(1.125) * gx120011 + std::sqrt(1.125) * gx300011));
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gx300200 + std::sqrt(0.09375) * gx300020 -
              std::sqrt(0.375) * gx300002 + std::sqrt(0.09375) * gx120200 +
              std::sqrt(0.09375) * gx120020 - std::sqrt(0.375) * gx120002 -
              std::sqrt(1.5) * gx102200 - std::sqrt(1.5) * gx102020 +
              std::sqrt(6.0) * gx102002);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gx102101 -
              (std::sqrt(1.125) * gx120101 + std::sqrt(1.125) * gx300101));
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gx300020 - std::sqrt(0.28125) * gx300200 -
              std::sqrt(0.28125) * gx120200 + std::sqrt(0.28125) * gx120020 +
              std::sqrt(4.5) * gx102200 - std::sqrt(4.5) * gx102020);
    gx[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(11.25) * gx201110 - std::sqrt(11.25) * gx021110);
    gx[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gx201011 - std::sqrt(11.25) * gx021011);
    gx[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.75) * gx201002 -
              (std::sqrt(0.9375) * gx201020 + std::sqrt(0.9375) * gx201200) +
              std::sqrt(0.9375) * gx021200 + std::sqrt(0.9375) * gx021020 -
              std::sqrt(3.75) * gx021002);
    gx[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(11.25) * gx201101 - std::sqrt(11.25) * gx021101);
    gx[(Ai + 5) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.8125) * gx201200 - std::sqrt(2.8125) * gx201020 -
              std::sqrt(2.8125) * gx021200 + std::sqrt(2.8125) * gx021020);
    gx[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(1.875) * gx300110 - std::sqrt(16.875) * gx120110);
    gx[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(1.875) * gx300011 - std::sqrt(16.875) * gx120011);
    gx[(Ai + 6) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.625) * gx300002 -
              (std::sqrt(0.15625) * gx300020 + std::sqrt(0.15625) * gx300200) +
              std::sqrt(1.40625) * gx120200 + std::sqrt(1.40625) * gx120020 -
              std::sqrt(5.625) * gx120002);
    gx[(Ai + 6) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(1.875) * gx300101 - std::sqrt(16.875) * gx120101);
    gx[(Ai + 6) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gx300200 - std::sqrt(0.46875) * gx300020 -
              std::sqrt(4.21875) * gx120200 + std::sqrt(4.21875) * gx120020);
    const double c125 = ae - 2. * c41 * (std::pow(c5 / c1, 2) + c44);
    const double c126 = c125 * c2;
    const double c127 = c13 / c8 - (c126 * c5) / c1;
    const double c128 = c126 / c43;
    const double c129 = c128 - (c127 * c5) / c1 + ((c37 - c2) * be) / c1;
    const double c130 =
        c127 / c1 - (c129 * c5) / c1 + ((c35 - (-2. * c6) / c1) * be) / c1;
    const double c131 =
        (c130 * c22) / c1 + (3. * c129) / c43 + (2. * be * c39 * ae) / c1;
    const double c132 = c129 * c22 + c127 + 2. * be * c106 * ae;
    const double c133 = (c39 * c22) / c1 + (3. * c106 + c34) / c3;
    const double c134 = (c131 * c22) / c1 + ((3. * c132) / c1 + c130) / c43 +
                        ((2. * be * c133 - c34) * ae) / c1;
    const double c135 = c4 - (-2. * c71 * c42) / c8;
    const double c136 = ae * c135;
    const double c137 = (-(4. * c73) / c1) / c3 - (2. * c136 * c42) / c1;
    const double c138 = ae * c137;
    const double c139 = (c49 * c72) / c8 + c67;
    const double c140 = (c139 * c49) / c1 + (c72 + 2. * ae * c51) / c32;
    const double c141 = 2. * c136;
    const double c142 = (2. * c138 * c49) / c1 + (6. * ae * c141) / c3;
    const double c143 = 2. * c138;
    const double c144 =
        (c142 * c49) / c1 +
        (c143 + 6. * ae * ((2. * c136 * c49) / c1 + (4. * ae * c72) / c32)) /
            c3;
    const double c145 = -0.5 * c144;
    const double c146 = -0.5 * c142;
    const double c147 = (c126 * c22) / c1 + (ae * 2. * be * c69) / c8;
    const double c148 = (c2 * std::pow(c22, 2)) / c8 + c29;
    const double c149 =
        (c147 * c22) / c1 + c128 + ((2. * be * c148 - c2) * ae) / c1;
    const double c150 = 2. * c135;
    const double c151 =
        (c72 / c1 - (-2. * be * c63) / c1) / c3 - (c135 * c42) / c1;
    const double c152 = (c150 - 2. * be * c65) / c3 - (c151 * c42) / c1;
    const double c153 = (-6. * be * c141) / c3 - (2. * c138 * c42) / c1;
    const double c154 = 2. * c153;
    const double c155 = (c141 - 4. * be * c135) / c3 - (c137 * c42) / c1;
    const double c156 = (c143 - 6. * be * c137) / c3 - (c153 * c42) / c1;
    const double c157 = (c154 - 6. * be * c155) / c3 - (c156 * c42) / c1;
    const double c158 = -0.5 * c157;
    const double c159 = (c152 * c49) / c1 + (3. * c151 + c77) / c3;
    const double c160 = (c151 * c49) / c1 + (c150 + c75) / c3;
    const double c161 =
        (c159 * c49) / c1 + (3. * c160 + c152 + 2. * ae * c79) / c3;
    const double c162 = 2. * c137;
    const double c163 = (c162 - 4. * be * c151) / c3 - (c155 * c42) / c1;
    const double c164 = (c157 * c49) / c1 + (3. * c156 + 6. * ae * c163) / c3;
    const double c165 = (c156 * c49) / c1 + (c154 + 6. * ae * c155) / c3;
    const double c166 = (c127 * c22) / c1 + c128 + (2. * be * c121 * ae) / c1;
    const double c167 = (c106 * c22) / c1 + (2. * c121 + c30) / c3;
    const double c168 = (c22 * c132) / c8 + (2. * c166 + c129) / c43 +
                        ((2. * be * c167 - c30) * ae) / c1;
    const double c169 = -0.5 * c153;
    const double c170 = (c135 * c49) / c1 + (-4. * c71) / c32;
    const double c171 = (c170 * c49) / c1 + (c139 + c135 + 2. * ae * c108) / c3;
    const double c172 = (c153 * c49) / c1 + (8. * c138) / c3;
    const double c173 =
        (c172 * c49) / c1 +
        (c142 + c153 + 6. * ae * ((c137 * c49) / c1 + (6. * c136) / c3)) / c3;
    const double c174 = -0.5 * c173;
    const double c175 = -0.5 * c172;
    const double c176 = -0.5 * c156;
    const double c177 =
        (c160 * c49) / c1 + (2. * c170 + c151 + 2. * ae * c81) / c3;
    const double c178 =
        (c165 * c49) / c1 +
        (2. * c172 + c156 +
         6. * ae * ((c155 * c49) / c1 + (c162 + 4. * ae * c151) / c3)) /
            c3;
    const double c179 = -0.5 * c165;
    const double c180 = c6 / c1;
    const double c181 = (c121 * c22) / c1 + (c69 / c1 - c180) / c3;
    const double c182 = (c166 * c22) / c1 + (c147 + c127) / c43 +
                        ((2. * be * c181 + c180) * ae) / c1;
    const double gy300200 =
        (c2 * c134 * c72) / c1 - c133 * c138 * c2 + (c48 * c133 * c72) / c1;
    const double gy300020 =
        c130 * c140 * c2 + c34 * c145 * c2 + c34 * c140 * c48;
    const double gy300002 =
        (c56 * c130 * c72) / c1 - c34 * c138 * c56 + (c60 * c34 * c72) / c1;
    const double gy300110 =
        c131 * c139 * c2 + c39 * c146 * c2 + c39 * c139 * c48;
    const double gy300101 = (c131 * c72 * c57) / c8 - (c39 * c138 * c57) / c1 +
                            (c58 * c39 * c72) / c1;
    const double gy300011 =
        (c130 * c139 * c57 + c34 * c146 * c57) / c1 + c34 * c139 * c58;
    const double gy030200 =
        c149 * c152 * c2 + c148 * c158 * c2 + c148 * c152 * c48;
    const double gy030020 =
        c126 * c161 * c2 +
        (-0.5 *
         ((c164 * c49) / c1 +
          (3. * c165 + c157 +
           6. * ae * ((c163 * c49) / c1 + (3. * c155 + 4. * ae * c152) / c3)) /
              c3) *
         Pi) /
            c1 +
        c2 * c161 * c48;
    const double gy030002 =
        c126 * c152 * c56 + c2 * c158 * c56 + c2 * c152 * c60;
    const double gy030110 = c147 * c159 * c2 + (c2 * -0.5 * c164 * c69) / c1 +
                            (c48 * c159 * c69) / c1;
    const double gy030101 = (c147 * c152 * c57) / c1 +
                            (-0.5 * c157 * c69 * c57) / c8 +
                            (c58 * c152 * c69) / c1;
    const double gy030011 =
        (c126 * c159 * c57 + c2 * -0.5 * c164 * c57) / c1 + c2 * c159 * c58;
    const double gy003200 =
        (c88 * c149 * c72) / c1 - c148 * c138 * c88 + (c96 * c148 * c72) / c1;
    const double gy003020 =
        c126 * c140 * c88 + c2 * c145 * c88 + c2 * c140 * c96;
    const double gy003002 =
        (c99 * c126 * c72) / c1 - c2 * c138 * c99 + (c102 * c2 * c72) / c1;
    const double gy003110 = c147 * c139 * c88 + (c88 * -0.5 * c142 * c69) / c1 +
                            (c96 * c139 * c69) / c1;
    const double gy003101 = (c97 * c147 * c72) / c1 - (c97 * c138 * c69) / c1 +
                            (c100 * c69 * c72) / c8;
    const double gy003011 =
        c126 * c139 * c97 + c2 * c146 * c97 + c2 * c139 * c100;
    const double gy210200 =
        c168 * c135 * c2 + c167 * c169 * c2 + c167 * c135 * c48;
    const double gy210020 =
        c129 * c171 * c2 + c30 * c174 * c2 + c30 * c171 * c48;
    const double gy210002 =
        c129 * c135 * c56 + c30 * c169 * c56 + c30 * c135 * c60;
    const double gy210110 =
        (c2 * c170 * c132) / c1 + c106 * c175 * c2 + c106 * c170 * c48;
    const double gy210101 =
        (c135 * c132 * c57) / c8 + (c106 * c169 * c57) / c1 + c106 * c135 * c58;
    const double gy210011 =
        (c129 * c170 * c57 + c30 * c175 * c57) / c1 + c30 * c170 * c58;
    const double gy201200 = (c167 * c138 * c85) / c1 - (c168 * c72 * c85) / c8 +
                            (c92 * c167 * c72) / c1;
    const double gy201020 =
        c30 * c140 * c92 - (c30 * c145 * c85 + c129 * c140 * c85) / c1;
    const double gy201002 =
        (c115 * c129 * c72) / c1 - c30 * c138 * c115 + (c117 * c30 * c72) / c1;
    const double gy201110 = c106 * c139 * c92 - ((c106 * c146 * c85) / c1 +
                                                 (c139 * c132 * c85) / c8);
    const double gy201101 = (c113 * c132 * c72) / c8 - c106 * c138 * c113 +
                            (c116 * c106 * c72) / c1;
    const double gy201011 =
        c129 * c139 * c113 + c30 * c146 * c113 + c30 * c139 * c116;
    const double gy021200 =
        c148 * c151 * c92 - (c148 * c176 * c85 + c149 * c151 * c85) / c1;
    const double gy021020 =
        c2 * c177 * c92 - (c2 * -0.5 * c178 * c85 + c126 * c177 * c85) / c1;
    const double gy021002 =
        c126 * c151 * c115 + c2 * c176 * c115 + c2 * c151 * c117;
    const double gy021110 = (-(-0.5 * c165 * c69 * c85) / c1) / c1 -
                            (c147 * c160 * c85) / c1 + (c92 * c160 * c69) / c1;
    const double gy021101 = c147 * c151 * c113 +
                            (c113 * -0.5 * c156 * c69) / c1 +
                            (c116 * c151 * c69) / c1;
    const double gy021011 =
        c126 * c160 * c113 + c2 * c179 * c113 + c2 * c160 * c116;
    const double gy120200 =
        c182 * c151 * c2 + c181 * c176 * c2 + c181 * c151 * c48;
    const double gy120020 = c127 * c177 * c2 - (c2 * -0.5 * c178 * c6) / c1 -
                            (c48 * c177 * c6) / c1;
    const double gy120002 = c127 * c151 * c56 - (c56 * -0.5 * c156 * c6) / c1 -
                            (c60 * c151 * c6) / c1;
    const double gy120110 =
        c166 * c160 * c2 + c121 * c179 * c2 + c121 * c160 * c48;
    const double gy120101 =
        (c166 * c151 * c57 + c121 * c176 * c57) / c1 + c121 * c151 * c58;
    const double gy120011 = (c127 * c160 * c57) / c1 -
                            (c57 * -0.5 * c165 * c6) / c8 -
                            (c58 * c160 * c6) / c1;
    const double gy102200 =
        (c87 * c182 * c72) / c1 - c181 * c138 * c87 + (c94 * c181 * c72) / c1;
    const double gy102020 = c127 * c140 * c87 - (c87 * -0.5 * c144 * c6) / c1 -
                            (c94 * c140 * c6) / c1;
    const double gy102002 = (c123 * c127 * c72 + c123 * c138 * c6) / c1 -
                            (c124 * -2. * c71 * c6) / c8;
    const double gy102110 =
        c166 * c139 * c87 + c121 * c146 * c87 + c121 * c139 * c94;
    const double gy102101 =
        (c98 * c166 * c72) / c1 - c121 * c138 * c98 + (c121 * c72 * c101) / c8;
    const double gy102011 = c127 * c139 * c98 - (c98 * -0.5 * c142 * c6) / c1 -
                            (c101 * c139 * c6) / c8;
    const double gy012200 =
        c149 * c135 * c87 + c148 * c169 * c87 + c148 * c135 * c94;
    const double gy012020 =
        c126 * c171 * c87 + c2 * c174 * c87 + c2 * c171 * c94;
    const double gy012002 =
        c126 * c135 * c123 + c2 * c169 * c123 + c2 * c135 * c124;
    const double gy012110 = c147 * c170 * c87 + (c87 * -0.5 * c172 * c69) / c1 +
                            (c94 * c170 * c69) / c1;
    const double gy012101 = c147 * c135 * c98 + (c98 * -0.5 * c153 * c69) / c1 +
                            (c135 * c69 * c101) / c8;
    const double gy012011 =
        c126 * c170 * c98 + c2 * c175 * c98 + (c2 * c170 * c101) / c1;
    const double gy111200 =
        c181 * c135 * c92 - (c181 * c169 * c85 + c182 * c135 * c85) / c1;
    const double gy111020 = (-0.5 * c173 * c6 * c85) / c8 -
                            (c127 * c171 * c85) / c1 - (c92 * c171 * c6) / c1;
    const double gy111002 = c127 * c135 * c115 -
                            (c115 * -0.5 * c153 * c6) / c1 -
                            (c117 * c135 * c6) / c1;
    const double gy111110 =
        c121 * c170 * c92 - (c121 * c175 * c85 + c166 * c170 * c85) / c1;
    const double gy111101 =
        c166 * c135 * c113 + c121 * c169 * c113 + c121 * c135 * c116;
    const double gy111011 = c127 * c170 * c113 -
                            (c113 * -0.5 * c172 * c6) / c1 -
                            (c116 * c170 * c6) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gy210110 - std::sqrt(1.875) * gy030110);
    gy[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(16.875) * gy210011 - std::sqrt(1.875) * gy030011);
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.15625) * gy030200 + std::sqrt(0.15625) * gy030020 -
              std::sqrt(0.625) * gy030002 - std::sqrt(1.40625) * gy210200 -
              std::sqrt(1.40625) * gy210020 + std::sqrt(5.625) * gy210002);
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(16.875) * gy210101 - std::sqrt(1.875) * gy030101);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gy030020 - std::sqrt(0.46875) * gy030200 +
              std::sqrt(4.21875) * gy210200 - std::sqrt(4.21875) * gy210020);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(45.) * gy111110;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gy111011;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(15.0) * gy111002 -
              (std::sqrt(3.75) * gy111020 + std::sqrt(3.75) * gy111200));
    gy[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(45.) * gy111101;
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(11.25) * gy111200 - std::sqrt(11.25) * gy111020);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gy012110 -
              (std::sqrt(1.125) * gy210110 + std::sqrt(1.125) * gy030110));
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gy012011 -
              (std::sqrt(1.125) * gy210011 + std::sqrt(1.125) * gy030011));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gy030200 + std::sqrt(0.09375) * gy030020 -
              std::sqrt(0.375) * gy030002 + std::sqrt(0.09375) * gy210200 +
              std::sqrt(0.09375) * gy210020 - std::sqrt(0.375) * gy210002 -
              std::sqrt(1.5) * gy012200 - std::sqrt(1.5) * gy012020 +
              std::sqrt(6.0) * gy012002);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gy012101 -
              (std::sqrt(1.125) * gy210101 + std::sqrt(1.125) * gy030101));
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gy030020 - std::sqrt(0.28125) * gy030200 -
              std::sqrt(0.28125) * gy210200 + std::sqrt(0.28125) * gy210020 +
              std::sqrt(4.5) * gy012200 - std::sqrt(4.5) * gy012020);
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gy003110 - std::sqrt(6.75) * gy201110 -
              std::sqrt(6.75) * gy021110);
    gy[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gy003011 - std::sqrt(6.75) * gy201011 -
              std::sqrt(6.75) * gy021011);
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy003200 - 0.5 * gy003020 + gy003002 + 0.75 * gy201200 +
              0.75 * gy201020 - 1.5 * gy201002 + 0.75 * gy021200 +
              0.75 * gy021020 - 1.5 * gy021002);
    gy[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy003101 - std::sqrt(6.75) * gy201101 -
              std::sqrt(6.75) * gy021101);
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gy003200 - std::sqrt(0.75) * gy003020 -
              std::sqrt(1.6875) * gy201200 + std::sqrt(1.6875) * gy201020 -
              std::sqrt(1.6875) * gy021200 + std::sqrt(1.6875) * gy021020);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gy102110 -
              (std::sqrt(1.125) * gy120110 + std::sqrt(1.125) * gy300110));
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gy102011 -
              (std::sqrt(1.125) * gy120011 + std::sqrt(1.125) * gy300011));
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gy300200 + std::sqrt(0.09375) * gy300020 -
              std::sqrt(0.375) * gy300002 + std::sqrt(0.09375) * gy120200 +
              std::sqrt(0.09375) * gy120020 - std::sqrt(0.375) * gy120002 -
              std::sqrt(1.5) * gy102200 - std::sqrt(1.5) * gy102020 +
              std::sqrt(6.0) * gy102002);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gy102101 -
              (std::sqrt(1.125) * gy120101 + std::sqrt(1.125) * gy300101));
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gy300020 - std::sqrt(0.28125) * gy300200 -
              std::sqrt(0.28125) * gy120200 + std::sqrt(0.28125) * gy120020 +
              std::sqrt(4.5) * gy102200 - std::sqrt(4.5) * gy102020);
    gy[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(11.25) * gy201110 - std::sqrt(11.25) * gy021110);
    gy[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gy201011 - std::sqrt(11.25) * gy021011);
    gy[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.75) * gy201002 -
              (std::sqrt(0.9375) * gy201020 + std::sqrt(0.9375) * gy201200) +
              std::sqrt(0.9375) * gy021200 + std::sqrt(0.9375) * gy021020 -
              std::sqrt(3.75) * gy021002);
    gy[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(11.25) * gy201101 - std::sqrt(11.25) * gy021101);
    gy[(Ai + 5) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.8125) * gy201200 - std::sqrt(2.8125) * gy201020 -
              std::sqrt(2.8125) * gy021200 + std::sqrt(2.8125) * gy021020);
    gy[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(1.875) * gy300110 - std::sqrt(16.875) * gy120110);
    gy[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(1.875) * gy300011 - std::sqrt(16.875) * gy120011);
    gy[(Ai + 6) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.625) * gy300002 -
              (std::sqrt(0.15625) * gy300020 + std::sqrt(0.15625) * gy300200) +
              std::sqrt(1.40625) * gy120200 + std::sqrt(1.40625) * gy120020 -
              std::sqrt(5.625) * gy120002);
    gy[(Ai + 6) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(1.875) * gy300101 - std::sqrt(16.875) * gy120101);
    gy[(Ai + 6) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gy300200 - std::sqrt(0.46875) * gy300020 -
              std::sqrt(4.21875) * gy120200 + std::sqrt(4.21875) * gy120020);
    const double c183 = c4 - (-2. * c89 * c47) / c8;
    const double c184 = ae * c183;
    const double c185 = (-(4. * c91) / c1) / c3 - (2. * c184 * c47) / c1;
    const double c186 = ae * c185;
    const double c187 = (c55 * c90) / c8 + c67;
    const double c188 = (c187 * c55) / c1 + (c90 + 2. * ae * c57) / c32;
    const double c189 = 2. * c184;
    const double c190 = (2. * c186 * c55) / c1 + (6. * ae * c189) / c3;
    const double c191 = 2. * c186;
    const double c192 =
        (c190 * c55) / c1 +
        (c191 + 6. * ae * ((2. * c184 * c55) / c1 + (4. * ae * c90) / c32)) /
            c3;
    const double c193 = -0.5 * c192;
    const double c194 = -0.5 * c190;
    const double c195 = 2. * c183;
    const double c196 =
        (c90 / c1 - (-2. * be * c85) / c1) / c3 - (c183 * c47) / c1;
    const double c197 = (c195 - 2. * be * c87) / c3 - (c196 * c47) / c1;
    const double c198 = (-6. * be * c189) / c3 - (2. * c186 * c47) / c1;
    const double c199 = 2. * c198;
    const double c200 = (c189 - 4. * be * c183) / c3 - (c185 * c47) / c1;
    const double c201 = (c191 - 6. * be * c185) / c3 - (c198 * c47) / c1;
    const double c202 = (c199 - 6. * be * c200) / c3 - (c201 * c47) / c1;
    const double c203 = -0.5 * c202;
    const double c204 = (c197 * c55) / c1 + (3. * c196 + c95) / c3;
    const double c205 = (c196 * c55) / c1 + (c195 + c93) / c3;
    const double c206 =
        (c204 * c55) / c1 + (3. * c205 + c197 + 2. * ae * c97) / c3;
    const double c207 = 2. * c185;
    const double c208 = (c207 - 4. * be * c196) / c3 - (c200 * c47) / c1;
    const double c209 = (c202 * c55) / c1 + (3. * c201 + 6. * ae * c208) / c3;
    const double c210 = (c201 * c55) / c1 + (c199 + 6. * ae * c200) / c3;
    const double c211 = -0.5 * c198;
    const double c212 = (c183 * c55) / c1 + (-4. * c89) / c32;
    const double c213 = (c212 * c55) / c1 + (c187 + c183 + 2. * ae * c113) / c3;
    const double c214 = (c198 * c55) / c1 + (8. * c186) / c3;
    const double c215 =
        (c214 * c55) / c1 +
        (c190 + c198 + 6. * ae * ((c185 * c55) / c1 + (6. * c184) / c3)) / c3;
    const double c216 = -0.5 * c215;
    const double c217 = -0.5 * c214;
    const double c218 = -0.5 * c201;
    const double c219 =
        (c205 * c55) / c1 + (2. * c212 + c196 + 2. * ae * c98) / c3;
    const double c220 =
        (c210 * c55) / c1 +
        (2. * c214 + c201 +
         6. * ae * ((c200 * c55) / c1 + (c207 + 4. * ae * c196) / c3)) /
            c3;
    const double c221 = -0.5 * c210;
    const double gz300200 =
        (c134 * c2 * c90 + c133 * c46 * c90) / c1 - c133 * c2 * c186;
    const double gz300020 =
        (c130 * c50 * c90 + c34 * c54 * c90) / c1 - c34 * c50 * c186;
    const double gz300002 =
        c130 * c2 * c188 + c34 * c46 * c188 + c34 * c2 * c193;
    const double gz300110 = (c131 * c51 * c90) / c8 + (c39 * c52 * c90) / c1 -
                            (c186 * c39 * c51) / c1;
    const double gz300101 =
        c131 * c2 * c187 + c39 * c46 * c187 + c39 * c2 * c194;
    const double gz300011 = (c187 * c130 * c51) / c1 + c34 * c52 * c187 +
                            (-0.5 * c190 * c34 * c51) / c1;
    const double gz030200 =
        (c149 * c66 * c90 + c148 * c78 * c90) / c1 - c148 * c66 * c186;
    const double gz030020 =
        (c126 * c83 * c90 + c2 * c84 * c90) / c1 - c2 * c83 * c186;
    const double gz030002 =
        c126 * c66 * c188 + c2 * c78 * c188 + c2 * c66 * c193;
    const double gz030110 = (c147 * c79 * c90) / c1 + (c80 * c69 * c90) / c8 -
                            (c186 * c79 * c69) / c1;
    const double gz030101 = c147 * c66 * c187 + (c187 * c78 * c69) / c1 +
                            (-0.5 * c190 * c66 * c69) / c1;
    const double gz030011 =
        c126 * c79 * c187 + c2 * c80 * c187 + c2 * c79 * c194;
    const double gz003200 =
        c149 * c2 * c197 + c148 * c46 * c197 + c148 * c2 * c203;
    const double gz003020 =
        c126 * c50 * c197 + c2 * c54 * c197 + c2 * c50 * c203;
    const double gz003002 =
        (c206 * c125 * Pi + c206 * c45 * Pi -
         0.5 *
             ((c209 * c55) / c1 +
              (3. * c210 + c202 +
               6. * ae *
                   ((c208 * c55) / c1 + (3. * c200 + 4. * ae * c197) / c3)) /
                  c3) *
             Pi) /
        c1;
    const double gz003110 = (c197 * c147 * c51 + c197 * c52 * c69) / c1 +
                            (-0.5 * c202 * c69 * c51) / c8;
    const double gz003101 = c147 * c2 * c204 + (c204 * c46 * c69) / c1 +
                            (-0.5 * c209 * c22 * Pi) / c8;
    const double gz003011 = (c204 * c126 * c51) / c1 + c2 * c52 * c204 +
                            (-0.5 * c209 * c49 * Pi) / c8;
    const double gz210200 = (c167 * c74 * c90) / c1 -
                            (-2. * c89 * c168 * c63) / c8 +
                            (c186 * c167 * c63) / c1;
    const double gz210020 =
        (c129 * c110 * c90 + c30 * c112 * c90) / c1 - c30 * c110 * c186;
    const double gz210002 = c30 * c74 * c188 - (c188 * c129 * c63) / c1 -
                            (-0.5 * c192 * c30 * c63) / c1;
    const double gz210110 = (c108 * c132 * c90) / c8 +
                            (c106 * c111 * c90) / c1 - c106 * c108 * c186;
    const double gz210101 = c106 * c74 * c187 - (c187 * c132 * c63) / c8 -
                            (-0.5 * c190 * c106 * c63) / c1;
    const double gz210011 =
        c129 * c108 * c187 + c30 * c111 * c187 + c30 * c108 * c194;
    const double gz201200 =
        c168 * c2 * c183 + c167 * c46 * c183 + c167 * c2 * c211;
    const double gz201020 =
        c129 * c50 * c183 + c30 * c54 * c183 + c30 * c50 * c211;
    const double gz201002 =
        c129 * c2 * c213 + c30 * c46 * c213 + c30 * c2 * c216;
    const double gz201110 = (c183 * c132 * c51) / c8 + c106 * c52 * c183 +
                            (-0.5 * c198 * c106 * c51) / c1;
    const double gz201101 =
        (c212 * c2 * c132) / c1 + c106 * c46 * c212 + c106 * c2 * c217;
    const double gz201011 = (c212 * c129 * c51) / c1 + c30 * c52 * c212 +
                            (-0.5 * c214 * c30 * c51) / c1;
    const double gz021200 =
        c149 * c65 * c183 + c148 * c76 * c183 + c148 * c65 * c211;
    const double gz021020 =
        c126 * c118 * c183 + c2 * c119 * c183 + c2 * c118 * c211;
    const double gz021002 =
        c126 * c65 * c213 + c2 * c76 * c213 + c2 * c65 * c216;
    const double gz021110 = c147 * c81 * c183 + (c183 * c69 * c82) / c8 +
                            (-0.5 * c198 * c81 * c69) / c1;
    const double gz021101 = c147 * c65 * c212 + (c212 * c76 * c69) / c1 +
                            (-0.5 * c214 * c65 * c69) / c1;
    const double gz021011 =
        c126 * c81 * c212 + (c212 * c2 * c82) / c1 + c2 * c81 * c217;
    const double gz120200 =
        (c182 * c65 * c90 + c181 * c76 * c90) / c1 - c181 * c65 * c186;
    const double gz120020 = (c127 * c118 * c90) / c1 -
                            (-2. * c89 * c119 * c6) / c8 +
                            (c186 * c118 * c6) / c1;
    const double gz120002 = c127 * c65 * c188 - (c188 * c76 * c6) / c1 -
                            (-0.5 * c192 * c65 * c6) / c1;
    const double gz120110 =
        (c166 * c81 * c90) / c1 + (c121 * c82 * c90) / c8 - c121 * c81 * c186;
    const double gz120101 =
        c166 * c65 * c187 + c121 * c76 * c187 + c121 * c65 * c194;
    const double gz120011 = c127 * c81 * c187 - (c187 * c82 * c6) / c8 -
                            (-0.5 * c190 * c81 * c6) / c1;
    const double gz102200 =
        c182 * c2 * c196 + c181 * c46 * c196 + c181 * c2 * c218;
    const double gz102020 = c127 * c50 * c196 - (c196 * c54 * c6) / c1 -
                            (-0.5 * c201 * c50 * c6) / c1;
    const double gz102002 = c127 * c2 * c219 - (c219 * c46 * c6) / c1 -
                            (-0.5 * c220 * c5 * Pi) / c8;
    const double gz102110 = (c196 * c166 * c51) / c1 + c121 * c52 * c196 +
                            (-0.5 * c201 * c121 * c51) / c1;
    const double gz102101 =
        c166 * c2 * c205 + c121 * c46 * c205 + c121 * c2 * c221;
    const double gz102011 = (c205 * c127 * c51) / c1 - (c205 * c52 * c6) / c1 +
                            (0.5 * c210 * c51 * c6) / c8;
    const double gz012200 = c148 * c74 * c196 - (c196 * c149 * c63) / c1 -
                            (-0.5 * c201 * c148 * c63) / c1;
    const double gz012020 =
        c126 * c110 * c196 + c2 * c112 * c196 + c2 * c110 * c218;
    const double gz012002 = c2 * c74 * c219 - (c219 * c126 * c63) / c1 -
                            (-0.5 * c220 * c42 * Pi) / c8;
    const double gz012110 = c147 * c108 * c196 + (c196 * c111 * c69) / c1 +
                            (-0.5 * c201 * c108 * c69) / c1;
    const double gz012101 = (c205 * c74 * c69) / c1 - (c205 * c147 * c63) / c1 +
                            (0.5 * c210 * c69 * c63) / c8;
    const double gz012011 =
        c126 * c108 * c205 + c2 * c111 * c205 + c2 * c108 * c221;
    const double gz111200 = c181 * c74 * c183 - (c183 * c182 * c63) / c1 -
                            (-0.5 * c198 * c181 * c63) / c1;
    const double gz111020 = c127 * c110 * c183 - (c183 * c112 * c6) / c1 -
                            (-0.5 * c198 * c110 * c6) / c1;
    const double gz111002 = (-0.5 * c215 * c6 * c63) / c8 -
                            (c213 * c74 * c6 + c213 * c127 * c63) / c1;
    const double gz111110 =
        c166 * c108 * c183 + c121 * c111 * c183 + c121 * c108 * c211;
    const double gz111101 = c121 * c74 * c212 - (c212 * c166 * c63) / c1 -
                            (-0.5 * c214 * c121 * c63) / c1;
    const double gz111011 = c127 * c108 * c212 - (c212 * c111 * c6) / c1 -
                            (-0.5 * c214 * c108 * c6) / c1;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gz210110 - std::sqrt(1.875) * gz030110);
    gz[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(16.875) * gz210011 - std::sqrt(1.875) * gz030011);
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.15625) * gz030200 + std::sqrt(0.15625) * gz030020 -
              std::sqrt(0.625) * gz030002 - std::sqrt(1.40625) * gz210200 -
              std::sqrt(1.40625) * gz210020 + std::sqrt(5.625) * gz210002);
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(16.875) * gz210101 - std::sqrt(1.875) * gz030101);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gz030020 - std::sqrt(0.46875) * gz030200 +
              std::sqrt(4.21875) * gz210200 - std::sqrt(4.21875) * gz210020);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(45.) * gz111110;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gz111011;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(15.0) * gz111002 -
              (std::sqrt(3.75) * gz111020 + std::sqrt(3.75) * gz111200));
    gz[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(45.) * gz111101;
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(11.25) * gz111200 - std::sqrt(11.25) * gz111020);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gz012110 -
              (std::sqrt(1.125) * gz210110 + std::sqrt(1.125) * gz030110));
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gz012011 -
              (std::sqrt(1.125) * gz210011 + std::sqrt(1.125) * gz030011));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gz030200 + std::sqrt(0.09375) * gz030020 -
              std::sqrt(0.375) * gz030002 + std::sqrt(0.09375) * gz210200 +
              std::sqrt(0.09375) * gz210020 - std::sqrt(0.375) * gz210002 -
              std::sqrt(1.5) * gz012200 - std::sqrt(1.5) * gz012020 +
              std::sqrt(6.0) * gz012002);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gz012101 -
              (std::sqrt(1.125) * gz210101 + std::sqrt(1.125) * gz030101));
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gz030020 - std::sqrt(0.28125) * gz030200 -
              std::sqrt(0.28125) * gz210200 + std::sqrt(0.28125) * gz210020 +
              std::sqrt(4.5) * gz012200 - std::sqrt(4.5) * gz012020);
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gz003110 - std::sqrt(6.75) * gz201110 -
              std::sqrt(6.75) * gz021110);
    gz[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gz003011 - std::sqrt(6.75) * gz201011 -
              std::sqrt(6.75) * gz021011);
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz003200 - 0.5 * gz003020 + gz003002 + 0.75 * gz201200 +
              0.75 * gz201020 - 1.5 * gz201002 + 0.75 * gz021200 +
              0.75 * gz021020 - 1.5 * gz021002);
    gz[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz003101 - std::sqrt(6.75) * gz201101 -
              std::sqrt(6.75) * gz021101);
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gz003200 - std::sqrt(0.75) * gz003020 -
              std::sqrt(1.6875) * gz201200 + std::sqrt(1.6875) * gz201020 -
              std::sqrt(1.6875) * gz021200 + std::sqrt(1.6875) * gz021020);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gz102110 -
              (std::sqrt(1.125) * gz120110 + std::sqrt(1.125) * gz300110));
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gz102011 -
              (std::sqrt(1.125) * gz120011 + std::sqrt(1.125) * gz300011));
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gz300200 + std::sqrt(0.09375) * gz300020 -
              std::sqrt(0.375) * gz300002 + std::sqrt(0.09375) * gz120200 +
              std::sqrt(0.09375) * gz120020 - std::sqrt(0.375) * gz120002 -
              std::sqrt(1.5) * gz102200 - std::sqrt(1.5) * gz102020 +
              std::sqrt(6.0) * gz102002);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gz102101 -
              (std::sqrt(1.125) * gz120101 + std::sqrt(1.125) * gz300101));
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gz300020 - std::sqrt(0.28125) * gz300200 -
              std::sqrt(0.28125) * gz120200 + std::sqrt(0.28125) * gz120020 +
              std::sqrt(4.5) * gz102200 - std::sqrt(4.5) * gz102020);
    gz[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(11.25) * gz201110 - std::sqrt(11.25) * gz021110);
    gz[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gz201011 - std::sqrt(11.25) * gz021011);
    gz[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.75) * gz201002 -
              (std::sqrt(0.9375) * gz201020 + std::sqrt(0.9375) * gz201200) +
              std::sqrt(0.9375) * gz021200 + std::sqrt(0.9375) * gz021020 -
              std::sqrt(3.75) * gz021002);
    gz[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(11.25) * gz201101 - std::sqrt(11.25) * gz021101);
    gz[(Ai + 5) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.8125) * gz201200 - std::sqrt(2.8125) * gz201020 -
              std::sqrt(2.8125) * gz021200 + std::sqrt(2.8125) * gz021020);
    gz[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(1.875) * gz300110 - std::sqrt(16.875) * gz120110);
    gz[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(1.875) * gz300011 - std::sqrt(16.875) * gz120011);
    gz[(Ai + 6) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.625) * gz300002 -
              (std::sqrt(0.15625) * gz300020 + std::sqrt(0.15625) * gz300200) +
              std::sqrt(1.40625) * gz120200 + std::sqrt(1.40625) * gz120020 -
              std::sqrt(5.625) * gz120002);
    gz[(Ai + 6) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(1.875) * gz300101 - std::sqrt(16.875) * gz120101);
    gz[(Ai + 6) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gz300200 - std::sqrt(0.46875) * gz300020 -
              std::sqrt(4.21875) * gz120200 + std::sqrt(4.21875) * gz120020);
}
