/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_31(double ae,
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
    const double c19 = (2. * c15 - 6. * be * c14) / c3 - (c16 * c5) / c1;
    const double c20 = (c17 - 6. * be * c18) / c3 - (c19 * c5) / c1;
    const double c21 = ae * xAB;
    const double c22 = (c12 / c1 - (-2. * be * c6) / c1) / c3 - (c9 * c5) / c1;
    const double c23 = 2. * c9;
    const double c24 = c2 / c3;
    const double c25 = (c2 * std::pow(c5, 2)) / c8 + c24;
    const double c26 = (c23 - 2. * be * c25) / c3 - (c22 * c5) / c1;
    const double c27 = 2. * c8;
    const double c28 = (-2. * c6) / c27;
    const double c29 = c28 - (c25 * c5) / c1;
    const double c30 = 2. * ae * c29;
    const double c31 = (c26 * c21) / c1 + (3. * c22 + c30) / c3;
    const double c32 = std::pow(ae, 2);
    const double c33 = be * yAB;
    const double c34 = 2. * c1;
    const double c35 = 1. / c34;
    const double c36 = ae - 2. * c32 * (std::pow(c33 / c1, 2) + c35);
    const double c37 = c36 * c2;
    const double c38 = be * zAB;
    const double c39 = (ae - 2. * c32 * (std::pow(c38 / c1, 2) + c35)) * c2;
    const double c40 = ae * yAB;
    const double c41 = c2 * c40;
    const double c42 = (c37 * c40) / c1 + (ae * 2. * be * c41) / c8;
    const double c43 = ae * zAB;
    const double c44 = c2 * c43;
    const double c45 = (c39 * c43) / c1 + (ae * 2. * be * c44) / c8;
    const double c46 = (2. * c15 * c21) / c1 + (6. * ae * c11) / c3;
    const double c47 = c2 * c33;
    const double c48 = (-2. * c47) / c27;
    const double c49 = (c2 * std::pow(c33, 2)) / c8 + c24;
    const double c50 = c48 - (c49 * c33) / c1;
    const double c51 = (2. * ae * c2) / c3;
    const double c52 = (c21 * c12) / c8 + c51;
    const double c53 = ae * c47;
    const double c54 = -2. * c53;
    const double c55 = be * c54;
    const double c56 = c55 / c8 - (c37 * c33) / c1;
    const double c57 = c37 / c34;
    const double c58 = 2. * ae * c49;
    const double c59 = c57 - (c56 * c33) / c1 + ((c58 - c2) * be) / c1;
    const double c60 = 2. * ae * c50;
    const double c61 =
        c56 / c1 - (c59 * c33) / c1 + ((c60 - (-2. * c47) / c1) * be) / c1;
    const double c62 = (c50 * c40) / c1 + (3. * c49) / c3;
    const double c63 =
        (c61 * c40) / c1 + (3. * c59) / c34 + (2. * be * c62 * ae) / c1;
    const double c64 = c2 * c38;
    const double c65 = (-2. * c64) / c27;
    const double c66 = (c2 * std::pow(c38, 2)) / c8 + c24;
    const double c67 = c65 - (c66 * c38) / c1;
    const double c68 = ae * c64;
    const double c69 = -2. * c68;
    const double c70 = be * c69;
    const double c71 = c70 / c8 - (c39 * c38) / c1;
    const double c72 = c39 / c34;
    const double c73 = 2. * ae * c66;
    const double c74 = c72 - (c71 * c38) / c1 + ((c73 - c2) * be) / c1;
    const double c75 = 2. * ae * c67;
    const double c76 =
        c71 / c1 - (c74 * c38) / c1 + ((c75 - (-2. * c64) / c1) * be) / c1;
    const double c77 = (c67 * c43) / c1 + (3. * c66) / c3;
    const double c78 =
        (c76 * c43) / c1 + (3. * c74) / c34 + (2. * be * c77 * ae) / c1;
    const double c79 = (c19 * c21) / c1 + (c17 + 6. * ae * c18) / c3;
    const double c80 = 2. * ae * c25;
    const double c81 = (c22 * c21) / c1 + (c23 + c80) / c3;
    const double c82 = c24 - (c40 * c47) / c8;
    const double c83 = (c56 * c40) / c1 + c57 + (2. * be * c82 * ae) / c1;
    const double c84 = c24 - (c43 * c64) / c8;
    const double c85 = (c71 * c43) / c1 + c72 + (2. * be * c84 * ae) / c1;
    const double c86 = (c49 * c40) / c1 + c48;
    const double c87 = c59 * c40 + c56 + 2. * be * c86 * ae;
    const double c88 = std::pow(c1, 3);
    const double c89 = (c16 * c21) / c1 + (8. * c15) / c3;
    const double c90 = (c9 * c21) / c1 + (-4. * c7) / c27;
    const double c91 = (c66 * c43) / c1 + c65;
    const double c92 = c74 * c43 + c71 + 2. * be * c91 * ae;
    const double gx300100 =
        (-0.5 *
         ((c20 * c21) / c1 +
          (3. * c19 +
           6. * ae * ((2. * c14 - 4. * be * c22) / c3 - (c18 * c5) / c1)) /
              c3) *
         Pi) /
            c1 +
        c31 * c37 * c2 + c31 * c2 * c39;
    const double gx300010 =
        (c2 * -0.5 * c20 * c41) / c1 + c26 * c42 * c2 + (c39 * c26 * c41) / c1;
    const double gx300001 =
        (-0.5 * c20 * c2 * c44 + c26 * c37 * c44) / c1 + c26 * c2 * c45;
    const double gx030100 =
        -0.5 * c46 * c50 * c2 + c52 * c61 * c2 + c52 * c50 * c39;
    const double gx030010 =
        (c2 * c63 * c12) / c1 - c15 * c62 * c2 + (c39 * c62 * c12) / c1;
    const double gx030001 = (c61 * c12 * c44) / c8 - (c15 * c50 * c44) / c1 +
                            (c45 * c50 * c12) / c1;
    const double gx003100 =
        -0.5 * c46 * c2 * c67 + c52 * c37 * c67 + c52 * c2 * c76;
    const double gx003010 = (c67 * c42 * c12) / c1 - (c67 * c15 * c41) / c1 +
                            (c76 * -2. * c7 * c41) / c8;
    const double gx003001 =
        (c77 * c37 * c12) / c1 - c15 * c2 * c77 + (c78 * c2 * c12) / c1;
    const double gx210100 =
        (c2 * 0.5 * c79 * c47) / c1 + c81 * c56 * c2 - (c39 * c81 * c47) / c1;
    const double gx210010 =
        -0.5 * c19 * c82 * c2 + c22 * c83 * c2 + c22 * c82 * c39;
    const double gx210001 = (0.5 * c19 * c47 * c44) / c8 +
                            (c22 * c56 * c44) / c1 - (c45 * c22 * c47) / c1;
    const double gx201100 =
        (0.5 * c79 * c2 * c64) / c1 - (c81 * c37 * c64) / c1 + c81 * c2 * c71;
    const double gx201010 =
        (c71 * c22 * c41) / c1 -
        ((c22 * c42 * c64) / c1 + (-0.5 * c19 * c41 * c64) / c8);
    const double gx201001 =
        -0.5 * c19 * c2 * c84 + c22 * c37 * c84 + c22 * c2 * c85;
    const double gx021100 =
        (0.5 * c46 * c49 * c64) / c1 - (c52 * c59 * c64) / c1 + c52 * c49 * c71;
    const double gx021010 = (c15 * c86 * c64) / c1 -
                            (-2. * c7 * c87 * c64) / c88 +
                            (c71 * c86 * c12) / c1;
    const double gx021001 =
        (c84 * c59 * c12) / c1 - c15 * c49 * c84 + (c85 * c49 * c12) / c1;
    const double gx120100 =
        -0.5 * c89 * c49 * c2 + c90 * c59 * c2 + c90 * c49 * c39;
    const double gx120010 =
        -0.5 * c16 * c86 * c2 + (c2 * c9 * c87) / c1 + c9 * c86 * c39;
    const double gx120001 =
        (-0.5 * c16 * c49 * c44 + c9 * c59 * c44) / c1 + c9 * c49 * c45;
    const double gx102100 =
        -0.5 * c89 * c2 * c66 + c90 * c37 * c66 + c90 * c2 * c74;
    const double gx102010 =
        (c66 * -0.5 * c16 * c41) / c1 + c9 * c42 * c66 + (c74 * c9 * c41) / c1;
    const double gx102001 =
        -0.5 * c16 * c2 * c91 + c9 * c37 * c91 + (c9 * c2 * c92) / c1;
    const double gx012100 =
        (c66 * 0.5 * c46 * c47) / c1 + c52 * c56 * c66 - (c74 * c52 * c47) / c1;
    const double gx012010 =
        (c66 * c83 * c12) / c1 - c15 * c82 * c66 + (c74 * c82 * c12) / c1;
    const double gx012001 =
        (c91 * c15 * c47 + c91 * c56 * c12) / c1 - (c92 * -2. * c7 * c47) / c88;
    const double gx111100 = -((c71 * c90 * c47) / c1 + (c90 * c56 * c64) / c1 +
                              (0.5 * c89 * c47 * c64) / c8);
    const double gx111010 =
        (0.5 * c16 * c82 * c64) / c1 - (c9 * c83 * c64) / c1 + c9 * c82 * c71;
    const double gx111001 =
        (c84 * 0.5 * c16 * c47) / c1 + c9 * c56 * c84 - (c85 * c9 * c47) / c1;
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
    const double c93 = ae - 2. * c32 * (std::pow(c5 / c1, 2) + c35);
    const double c94 = c93 * c2;
    const double c95 = c13 / c8 - (c94 * c5) / c1;
    const double c96 = c94 / c34;
    const double c97 = c96 - (c95 * c5) / c1 + ((c80 - c2) * be) / c1;
    const double c98 =
        c95 / c1 - (c97 * c5) / c1 + ((c30 - (-2. * c6) / c1) * be) / c1;
    const double c99 = (c29 * c21) / c1 + (3. * c25) / c3;
    const double c100 =
        (c98 * c21) / c1 + (3. * c97) / c34 + (2. * be * c99 * ae) / c1;
    const double c101 = c4 - (-2. * c53 * c33) / c8;
    const double c102 = ae * c101;
    const double c103 = (-(4. * c55) / c1) / c3 - (2. * c102 * c33) / c1;
    const double c104 = ae * c103;
    const double c105 = (c40 * c54) / c8 + c51;
    const double c106 = 2. * c102;
    const double c107 = (2. * c104 * c40) / c1 + (6. * ae * c106) / c3;
    const double c108 = -0.5 * c107;
    const double c109 = c2 * c21;
    const double c110 = (c94 * c21) / c1 + (ae * 2. * be * c109) / c8;
    const double c111 = 2. * c101;
    const double c112 =
        (c54 / c1 - (-2. * be * c47) / c1) / c3 - (c101 * c33) / c1;
    const double c113 = (c111 - 2. * be * c49) / c3 - (c112 * c33) / c1;
    const double c114 = (-6. * be * c106) / c3 - (2. * c104 * c33) / c1;
    const double c115 = 2. * c114;
    const double c116 = (c106 - 4. * be * c101) / c3 - (c103 * c33) / c1;
    const double c117 = (2. * c104 - 6. * be * c103) / c3 - (c114 * c33) / c1;
    const double c118 = (c115 - 6. * be * c116) / c3 - (c117 * c33) / c1;
    const double c119 = (c113 * c40) / c1 + (3. * c112 + c60) / c3;
    const double c120 = (c25 * c21) / c1 + c28;
    const double c121 = c97 * c21 + c95 + 2. * be * c120 * ae;
    const double c122 = -0.5 * c114;
    const double c123 = (c101 * c40) / c1 + (-4. * c53) / c27;
    const double c124 = (c114 * c40) / c1 + (8. * c104) / c3;
    const double c125 = -0.5 * c124;
    const double c126 = (c112 * c40) / c1 + (c111 + c58) / c3;
    const double c127 = (c117 * c40) / c1 + (c115 + 6. * ae * c116) / c3;
    const double c128 = -0.5 * c117;
    const double c129 = c24 - (c21 * c6) / c8;
    const double c130 = (c95 * c21) / c1 + c96 + (2. * be * c129 * ae) / c1;
    const double gy300100 =
        (c2 * c100 * c54) / c1 - c99 * c104 * c2 + (c39 * c99 * c54) / c1;
    const double gy300010 =
        c98 * c105 * c2 + c29 * c108 * c2 + c29 * c105 * c39;
    const double gy300001 = (c98 * c54 * c44) / c8 - (c29 * c104 * c44) / c1 +
                            (c45 * c29 * c54) / c1;
    const double gy030100 = c110 * c113 * c2 + (c2 * -0.5 * c118 * c109) / c1 +
                            (c39 * c113 * c109) / c1;
    const double gy030010 =
        c94 * c119 * c2 +
        (-0.5 *
         ((c118 * c40) / c1 +
          (3. * c117 +
           6. * ae * ((2. * c103 - 4. * be * c112) / c3 - (c116 * c33) / c1)) /
              c3) *
         Pi) /
            c1 +
        c2 * c119 * c39;
    const double gy030001 =
        (c94 * c113 * c44 + c2 * -0.5 * c118 * c44) / c1 + c2 * c113 * c45;
    const double gy003100 = (c67 * c110 * c54) / c1 - (c67 * c104 * c109) / c1 +
                            (c76 * c109 * c54) / c8;
    const double gy003010 =
        c94 * c105 * c67 + c2 * c108 * c67 + c2 * c105 * c76;
    const double gy003001 =
        (c77 * c94 * c54) / c1 - c2 * c104 * c77 + (c78 * c2 * c54) / c1;
    const double gy210100 =
        (c2 * c101 * c121) / c1 + c120 * c122 * c2 + c120 * c101 * c39;
    const double gy210010 =
        c97 * c123 * c2 + c25 * c125 * c2 + c25 * c123 * c39;
    const double gy210001 =
        (c97 * c101 * c44 + c25 * c122 * c44) / c1 + c25 * c101 * c45;
    const double gy201100 = (c120 * c104 * c64) / c1 -
                            (c121 * c54 * c64) / c88 + (c71 * c120 * c54) / c1;
    const double gy201010 =
        c25 * c105 * c71 - (c25 * c108 * c64 + c97 * c105 * c64) / c1;
    const double gy201001 =
        (c84 * c97 * c54) / c1 - c25 * c104 * c84 + (c85 * c25 * c54) / c1;
    const double gy021100 = (-(-0.5 * c117 * c109 * c64) / c1) / c1 -
                            (c110 * c112 * c64) / c1 + (c71 * c112 * c109) / c1;
    const double gy021010 =
        c2 * c126 * c71 - (c2 * -0.5 * c127 * c64 + c94 * c126 * c64) / c1;
    const double gy021001 =
        c94 * c112 * c84 + c2 * c128 * c84 + c2 * c112 * c85;
    const double gy120100 =
        c130 * c112 * c2 + c129 * c128 * c2 + c129 * c112 * c39;
    const double gy120010 =
        c95 * c126 * c2 - (c2 * -0.5 * c127 * c6) / c1 - (c39 * c126 * c6) / c1;
    const double gy120001 = (c95 * c112 * c44) / c1 -
                            (c44 * -0.5 * c117 * c6) / c8 -
                            (c45 * c112 * c6) / c1;
    const double gy102100 =
        (c66 * c130 * c54) / c1 - c129 * c104 * c66 + (c74 * c129 * c54) / c1;
    const double gy102010 = c95 * c105 * c66 - (c66 * -0.5 * c107 * c6) / c1 -
                            (c74 * c105 * c6) / c1;
    const double gy102001 =
        (c91 * c95 * c54 + c91 * c104 * c6) / c1 - (c92 * -2. * c53 * c6) / c88;
    const double gy012100 = c110 * c101 * c66 +
                            (c66 * -0.5 * c114 * c109) / c1 +
                            (c74 * c101 * c109) / c1;
    const double gy012010 =
        c94 * c123 * c66 + c2 * c125 * c66 + c2 * c123 * c74;
    const double gy012001 =
        c94 * c101 * c91 + c2 * c122 * c91 + (c2 * c101 * c92) / c1;
    const double gy111100 =
        c129 * c101 * c71 - (c129 * c122 * c64 + c130 * c101 * c64) / c1;
    const double gy111010 = (-0.5 * c124 * c6 * c64) / c8 -
                            (c95 * c123 * c64) / c1 - (c71 * c123 * c6) / c1;
    const double gy111001 = c95 * c101 * c84 - (c84 * -0.5 * c114 * c6) / c1 -
                            (c85 * c101 * c6) / c1;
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
    const double c131 = c4 - (-2. * c68 * c38) / c8;
    const double c132 = ae * c131;
    const double c133 = (-(4. * c70) / c1) / c3 - (2. * c132 * c38) / c1;
    const double c134 = ae * c133;
    const double c135 = (c43 * c69) / c8 + c51;
    const double c136 = 2. * c132;
    const double c137 = (2. * c134 * c43) / c1 + (6. * ae * c136) / c3;
    const double c138 = -0.5 * c137;
    const double c139 = 2. * c131;
    const double c140 =
        (c69 / c1 - (-2. * be * c64) / c1) / c3 - (c131 * c38) / c1;
    const double c141 = (c139 - 2. * be * c66) / c3 - (c140 * c38) / c1;
    const double c142 = (-6. * be * c136) / c3 - (2. * c134 * c38) / c1;
    const double c143 = 2. * c142;
    const double c144 = (c136 - 4. * be * c131) / c3 - (c133 * c38) / c1;
    const double c145 = (2. * c134 - 6. * be * c133) / c3 - (c142 * c38) / c1;
    const double c146 = (c143 - 6. * be * c144) / c3 - (c145 * c38) / c1;
    const double c147 = (c141 * c43) / c1 + (3. * c140 + c75) / c3;
    const double c148 = -0.5 * c142;
    const double c149 = (c131 * c43) / c1 + (-4. * c68) / c27;
    const double c150 = (c142 * c43) / c1 + (8. * c134) / c3;
    const double c151 = -0.5 * c150;
    const double c152 = -0.5 * c145;
    const double c153 = (c140 * c43) / c1 + (c139 + c73) / c3;
    const double c154 = (c145 * c43) / c1 + (c143 + 6. * ae * c144) / c3;
    const double gz300100 =
        (c100 * c2 * c69 + c99 * c37 * c69) / c1 - c99 * c2 * c134;
    const double gz300010 = (c98 * c41 * c69) / c8 + (c29 * c42 * c69) / c1 -
                            (c134 * c29 * c41) / c1;
    const double gz300001 =
        c98 * c2 * c135 + c29 * c37 * c135 + c29 * c2 * c138;
    const double gz030100 = (c110 * c50 * c69) / c1 + (c61 * c109 * c69) / c8 -
                            (c134 * c50 * c109) / c1;
    const double gz030010 =
        (c94 * c62 * c69 + c2 * c63 * c69) / c1 - c2 * c62 * c134;
    const double gz030001 =
        c94 * c50 * c135 + c2 * c61 * c135 + c2 * c50 * c138;
    const double gz003100 = c110 * c2 * c141 + (c141 * c37 * c109) / c1 +
                            (-0.5 * c146 * c21 * Pi) / c8;
    const double gz003010 = (c141 * c94 * c41) / c1 + c2 * c42 * c141 +
                            (-0.5 * c146 * c40 * Pi) / c8;
    const double gz003001 =
        (c147 * c93 * Pi + c147 * c36 * Pi -
         0.5 *
             ((c146 * c43) / c1 +
              (3. * c145 +
               6. * ae *
                   ((2. * c133 - 4. * be * c140) / c3 - (c144 * c38) / c1)) /
                  c3) *
             Pi) /
        c1;
    const double gz210100 = (c120 * c56 * c69) / c1 -
                            (-2. * c68 * c121 * c47) / c88 +
                            (c134 * c120 * c47) / c1;
    const double gz210010 =
        (c97 * c82 * c69 + c25 * c83 * c69) / c1 - c25 * c82 * c134;
    const double gz210001 = c25 * c56 * c135 - (c135 * c97 * c47) / c1 -
                            (-0.5 * c137 * c25 * c47) / c1;
    const double gz201100 =
        (c131 * c2 * c121) / c1 + c120 * c37 * c131 + c120 * c2 * c148;
    const double gz201010 = (c131 * c97 * c41) / c1 + c25 * c42 * c131 +
                            (-0.5 * c142 * c25 * c41) / c1;
    const double gz201001 =
        c97 * c2 * c149 + c25 * c37 * c149 + c25 * c2 * c151;
    const double gz021100 = c110 * c49 * c131 + (c131 * c59 * c109) / c1 +
                            (-0.5 * c142 * c49 * c109) / c1;
    const double gz021010 =
        c94 * c86 * c131 + (c131 * c2 * c87) / c1 + c2 * c86 * c148;
    const double gz021001 =
        c94 * c49 * c149 + c2 * c59 * c149 + c2 * c49 * c151;
    const double gz120100 =
        (c130 * c49 * c69 + c129 * c59 * c69) / c1 - c129 * c49 * c134;
    const double gz120010 = (c95 * c86 * c69) / c1 -
                            (-2. * c68 * c87 * c6) / c88 +
                            (c134 * c86 * c6) / c1;
    const double gz120001 = c95 * c49 * c135 - (c135 * c59 * c6) / c1 -
                            (-0.5 * c137 * c49 * c6) / c1;
    const double gz102100 =
        c130 * c2 * c140 + c129 * c37 * c140 + c129 * c2 * c152;
    const double gz102010 = (c140 * c95 * c41) / c1 - (c140 * c42 * c6) / c1 +
                            (0.5 * c145 * c41 * c6) / c8;
    const double gz102001 =
        c95 * c2 * c153 - (c153 * c37 * c6) / c1 - (-0.5 * c154 * c5 * Pi) / c8;
    const double gz012100 = (c140 * c56 * c109) / c1 -
                            (c140 * c110 * c47) / c1 +
                            (0.5 * c145 * c109 * c47) / c8;
    const double gz012010 =
        c94 * c82 * c140 + c2 * c83 * c140 + c2 * c82 * c152;
    const double gz012001 = c2 * c56 * c153 - (c153 * c94 * c47) / c1 -
                            (-0.5 * c154 * c33 * Pi) / c8;
    const double gz111100 = c129 * c56 * c131 - (c131 * c130 * c47) / c1 -
                            (-0.5 * c142 * c129 * c47) / c1;
    const double gz111010 = c95 * c82 * c131 - (c131 * c83 * c6) / c1 -
                            (-0.5 * c142 * c82 * c6) / c1;
    const double gz111001 = (-0.5 * c150 * c6 * c47) / c8 -
                            (c149 * c56 * c6 + c149 * c95 * c47) / c1;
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
