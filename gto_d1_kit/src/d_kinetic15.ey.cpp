/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_33(double ae,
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
    const double c32 = (c25 * c22) / c1 + (3. * c18 + 4. * ae * c31) / c3;
    const double c33 = (c26 * c22) / c1 + (3. * c27 + c21 + 6. * ae * c32) / c3;
    const double c34 = (c16 * c22) / c1 + (8. * c15) / c3;
    const double c35 = 2. * c34;
    const double c36 = (c18 * c22) / c1 + (c23 + 4. * ae * c24) / c3;
    const double c37 = (c27 * c22) / c1 + (c35 + c20 + 6. * ae * c36) / c3;
    const double c38 = 2. * c8;
    const double c39 = (-2. * c6) / c38;
    const double c40 = c39 - (c30 * c5) / c1;
    const double c41 = 2. * ae * c40;
    const double c42 = (c31 * c22) / c1 + (3. * c24 + c41) / c3;
    const double c43 = 2. * ae * c30;
    const double c44 = (c24 * c22) / c1 + (c28 + c43) / c3;
    const double c45 = (c40 * c22) / c1 + (3. * c30) / c3;
    const double c46 = (c42 * c22) / c1 + (3. * c44 + c31 + 2. * ae * c45) / c3;
    const double c47 = (c9 * c22) / c1 + (-4. * c7) / c38;
    const double c48 = 2. * c47;
    const double c49 = (c30 * c22) / c1 + c39;
    const double c50 = (c44 * c22) / c1 + (c48 + c24 + 2. * ae * c49) / c3;
    const double c51 = (c45 * c22) / c1 + (3. * c49 + c40) / c3;
    const double c52 =
        (c46 * c22) / c1 + (3. * c50 + 2. * c42 + 2. * ae * c51) / c3;
    const double c53 = std::pow(ae, 2);
    const double c54 = be * yAB;
    const double c55 = 2. * c1;
    const double c56 = 1. / c55;
    const double c57 = ae - 2. * c53 * (std::pow(c54 / c1, 2) + c56);
    const double c58 = c57 * c2;
    const double c59 = be * zAB;
    const double c60 = (ae - 2. * c53 * (std::pow(c59 / c1, 2) + c56)) * c2;
    const double c61 = ae * yAB;
    const double c62 = (c2 * std::pow(c61, 2)) / c8 + c29;
    const double c63 = c2 * c61;
    const double c64 = (c62 * c61) / c1 + (2. * c63) / c38;
    const double c65 = (c58 * c61) / c1 + (ae * 2. * be * c63) / c8;
    const double c66 = c58 / c55;
    const double c67 =
        (c65 * c61) / c1 + c66 + ((2. * be * c62 - c2) * ae) / c1;
    const double c68 = c67 * c61 + c65 + (2. * be * c64 - (2. * c63) / c1) * ae;
    const double c69 = ae * zAB;
    const double c70 = (c2 * std::pow(c69, 2)) / c8 + c29;
    const double c71 = c2 * c69;
    const double c72 = (c70 * c69) / c1 + (2. * c71) / c38;
    const double c73 = (c60 * c69) / c1 + (ae * 2. * be * c71) / c8;
    const double c74 = c60 / c55;
    const double c75 =
        (c73 * c69) / c1 + c74 + ((2. * be * c70 - c2) * ae) / c1;
    const double c76 = c75 * c69 + c73 + (2. * be * c72 - (2. * c71) / c1) * ae;
    const double c77 = (2. * c15 * c22) / c1 + (6. * ae * c11) / c3;
    const double c78 = (2. * c10 * c22) / c1 + (4. * ae * c12) / c38;
    const double c79 = (c77 * c22) / c1 + (c19 + 6. * ae * c78) / c3;
    const double c80 = (2. * ae * c2) / c3;
    const double c81 = (c22 * c12) / c8 + c80;
    const double c82 =
        (c79 * c22) / c1 +
        (2. * c77 + 6. * ae * ((c78 * c22) / c1 + (c11 + 4. * ae * c81) / c3)) /
            c3;
    const double c83 = c2 * c54;
    const double c84 = (-2. * c83) / c38;
    const double c85 = (c2 * std::pow(c54, 2)) / c8 + c29;
    const double c86 = c84 - (c85 * c54) / c1;
    const double c87 = c2 * c22;
    const double c88 = (c81 * c22) / c1 + (c12 + 2. * ae * c87) / c38;
    const double c89 = (c2 * std::pow(c22, 2)) / c8 + c29;
    const double c90 = (c88 * c22) / c1 + (2. * c81 + 2. * ae * c89) / c3;
    const double c91 = ae * c83;
    const double c92 = -2. * c91;
    const double c93 = be * c92;
    const double c94 = c93 / c8 - (c58 * c54) / c1;
    const double c95 = 2. * ae * c85;
    const double c96 = c66 - (c94 * c54) / c1 + ((c95 - c2) * be) / c1;
    const double c97 = 2. * ae * c86;
    const double c98 =
        c94 / c1 - (c96 * c54) / c1 + ((c97 - (-2. * c83) / c1) * be) / c1;
    const double c99 = (c86 * c61) / c1 + (3. * c85) / c3;
    const double c100 =
        (c98 * c61) / c1 + (3. * c96) / c55 + (2. * be * c99 * ae) / c1;
    const double c101 = (c85 * c61) / c1 + c84;
    const double c102 = c96 * c61 + c94 + 2. * be * c101 * ae;
    const double c103 = (c99 * c61) / c1 + (3. * c101 + c86) / c3;
    const double c104 = (c100 * c61) / c1 + ((3. * c102) / c1 + c98) / c55 +
                        ((2. * be * c103 - c86) * ae) / c1;
    const double c105 = c29 - (c61 * c83) / c8;
    const double c106 = (c94 * c61) / c1 + c66 + (2. * be * c105 * ae) / c1;
    const double c107 = 2. * c106;
    const double c108 = 2. * c105;
    const double c109 = (c101 * c61) / c1 + (c108 + c85) / c3;
    const double c110 = (c61 * c102) / c8 + (c107 + c96) / c55 +
                        ((2. * be * c109 - c85) * ae) / c1;
    const double c111 = 2. * c99;
    const double c112 = (c103 * c61) / c1 + (3. * c109 + c111) / c3;
    const double c113 = (c104 * c61) / c1 + (3. * c110 + 2. * c100) / c55 +
                        ((2. * be * c112 - c111) * ae) / c1;
    const double c114 = c2 * c59;
    const double c115 = (-2. * c114) / c38;
    const double c116 = (c2 * std::pow(c59, 2)) / c8 + c29;
    const double c117 = c115 - (c116 * c59) / c1;
    const double c118 = ae * c114;
    const double c119 = -2. * c118;
    const double c120 = be * c119;
    const double c121 = c120 / c8 - (c60 * c59) / c1;
    const double c122 = 2. * ae * c116;
    const double c123 = c74 - (c121 * c59) / c1 + ((c122 - c2) * be) / c1;
    const double c124 = 2. * ae * c117;
    const double c125 =
        c121 / c1 - (c123 * c59) / c1 + ((c124 - (-2. * c114) / c1) * be) / c1;
    const double c126 = (c117 * c69) / c1 + (3. * c116) / c3;
    const double c127 = (c116 * c69) / c1 + c115;
    const double c128 = (c126 * c69) / c1 + (3. * c127 + c117) / c3;
    const double c129 = c29 - (c69 * c114) / c8;
    const double c130 = 2. * c129;
    const double c131 = (c127 * c69) / c1 + (c130 + c116) / c3;
    const double c132 = 2. * c126;
    const double c133 = (c128 * c69) / c1 + (3. * c131 + c132) / c3;
    const double c134 =
        (c125 * c69) / c1 + (3. * c123) / c55 + (2. * be * c126 * ae) / c1;
    const double c135 = c123 * c69 + c121 + 2. * be * c127 * ae;
    const double c136 = (c134 * c69) / c1 + ((3. * c135) / c1 + c125) / c55 +
                        ((2. * be * c128 - c117) * ae) / c1;
    const double c137 = (c121 * c69) / c1 + c74 + (2. * be * c129 * ae) / c1;
    const double c138 = 2. * c137;
    const double c139 = (c69 * c135) / c8 + (c138 + c123) / c55 +
                        ((2. * be * c131 - c116) * ae) / c1;
    const double c140 = (c136 * c69) / c1 + (3. * c139 + 2. * c134) / c55 +
                        ((2. * be * c133 - c132) * ae) / c1;
    const double c141 = (c14 * c22) / c1 + (6. * c10) / c3;
    const double c142 = (c34 * c22) / c1 + (c77 + c16 + 6. * ae * c141) / c3;
    const double c143 =
        (c37 * c22) / c1 +
        (2. * c142 + 2. * c27 +
         6. * ae *
             ((c36 * c22) / c1 + (2. * c141 + c18 + 4. * ae * c44) / c3)) /
            c3;
    const double c144 = c29 - (c22 * c6) / c8;
    const double c145 = (c47 * c22) / c1 + (c81 + c9 + 2. * ae * c144) / c3;
    const double c146 = 2. * c144;
    const double c147 = (c49 * c22) / c1 + (c146 + c30) / c3;
    const double c148 =
        (c50 * c22) / c1 + (2. * c145 + 2. * c44 + 2. * ae * c147) / c3;
    const double c149 = c83 / c1;
    const double c150 = (c105 * c61) / c1 + (c63 / c1 - c149) / c3;
    const double c151 = (c150 * c61) / c1 + (c62 + c108) / c3;
    const double c152 = (c106 * c61) / c1 + (c65 + c94) / c55 +
                        ((2. * be * c150 + c149) * ae) / c1;
    const double c153 = (c152 * c61) / c1 + (c67 + c107) / c55 +
                        ((2. * be * c151 - c108) * ae) / c1;
    const double c154 = c114 / c1;
    const double c155 = (c129 * c69) / c1 + (c71 / c1 - c154) / c3;
    const double c156 = (c155 * c69) / c1 + (c70 + c130) / c3;
    const double c157 = (c137 * c69) / c1 + (c73 + c121) / c55 +
                        ((2. * be * c155 + c154) * ae) / c1;
    const double c158 = (c157 * c69) / c1 + (c75 + c138) / c55 +
                        ((2. * be * c156 - c130) * ae) / c1;
    const double c159 = 2. * c101;
    const double c160 = (c109 * c61) / c1 + (2. * c150 + c159) / c3;
    const double c161 = (c110 * c61) / c1 +
                        (2. * c152 + (2. * c102) / c1) / c55 +
                        ((2. * be * c160 - c159) * ae) / c1;
    const double c162 =
        (c142 * c22) / c1 +
        (c79 + c35 +
         6. * ae * ((c141 * c22) / c1 + (c78 + c14 + 4. * ae * c47) / c3)) /
            c3;
    const double c163 = c6 / c1;
    const double c164 = (c144 * c22) / c1 + (c87 / c1 - c163) / c3;
    const double c165 = (c145 * c22) / c1 + (c88 + c48 + 2. * ae * c164) / c3;
    const double c166 = 2. * c127;
    const double c167 = (c131 * c69) / c1 + (2. * c155 + c166) / c3;
    const double c168 = (c139 * c69) / c1 +
                        (2. * c157 + (2. * c135) / c1) / c55 +
                        ((2. * be * c167 - c166) * ae) / c1;
    const double gx300300 =
        (-0.5 *
         ((c33 * c22) / c1 +
          (3. * c37 + 2. * c26 +
           6. * ae *
               ((c32 * c22) / c1 + (3. * c36 + c25 + 4. * ae * c42) / c3)) /
              c3) *
         Pi) /
            c1 +
        c52 * c58 * c2 + c52 * c2 * c60;
    const double gx300030 =
        -0.5 * c21 * c64 * c2 + (c2 * c31 * c68) / c1 + c31 * c64 * c60;
    const double gx300003 =
        -0.5 * c21 * c2 * c72 + c31 * c58 * c72 + (c31 * c2 * c76) / c1;
    const double gx300210 =
        (c2 * -0.5 * c33 * c63) / c1 + c46 * c65 * c2 + (c60 * c46 * c63) / c1;
    const double gx300201 =
        (-0.5 * c33 * c2 * c71 + c46 * c58 * c71) / c1 + c46 * c2 * c73;
    const double gx300021 =
        (-0.5 * c21 * c62 * c71 + c31 * c67 * c71) / c1 + c31 * c62 * c73;
    const double gx300120 =
        -0.5 * c26 * c62 * c2 + c42 * c67 * c2 + c42 * c62 * c60;
    const double gx300102 =
        -0.5 * c26 * c2 * c70 + c42 * c58 * c70 + c42 * c2 * c75;
    const double gx300012 = (c70 * -0.5 * c21 * c63) / c1 + c31 * c65 * c70 +
                            (c75 * c31 * c63) / c1;
    const double gx300111 = (-0.5 * c26 * c63 * c71) / c8 +
                            (c42 * c65 * c71) / c1 + (c73 * c42 * c63) / c1;
    const double gx030300 =
        -0.5 * c82 * c86 * c2 + c90 * c98 * c2 + c90 * c86 * c60;
    const double gx030030 =
        (c2 * c113 * c12) / c1 - c15 * c112 * c2 + (c60 * c112 * c12) / c1;
    const double gx030003 =
        (c72 * c98 * c12) / c1 - c15 * c86 * c72 + (c86 * c12 * c76) / c8;
    const double gx030210 =
        -0.5 * c79 * c99 * c2 + c88 * c100 * c2 + c88 * c99 * c60;
    const double gx030201 =
        (-0.5 * c79 * c86 * c71 + c88 * c98 * c71) / c1 + c88 * c86 * c73;
    const double gx030021 = (c104 * c12 * c71) / c8 - (c15 * c103 * c71) / c1 +
                            (c73 * c103 * c12) / c1;
    const double gx030120 =
        -0.5 * c77 * c103 * c2 + c81 * c104 * c2 + c81 * c103 * c60;
    const double gx030102 =
        -0.5 * c77 * c86 * c70 + c81 * c98 * c70 + c81 * c86 * c75;
    const double gx030012 =
        (c70 * c100 * c12) / c1 - c15 * c99 * c70 + (c75 * c99 * c12) / c1;
    const double gx030111 =
        (-0.5 * c77 * c99 * c71 + c81 * c100 * c71) / c1 + c81 * c99 * c73;
    const double gx003300 =
        -0.5 * c82 * c2 * c117 + c90 * c58 * c117 + c90 * c2 * c125;
    const double gx003030 = (c117 * -2. * c7 * c68) / c8 - c15 * c64 * c117 +
                            (c125 * c64 * c12) / c1;
    const double gx003003 =
        (c133 * c58 * c12) / c1 - c15 * c2 * c133 + (c140 * c2 * c12) / c1;
    const double gx003210 = (c117 * -0.5 * c79 * c63) / c1 + c88 * c65 * c117 +
                            (c125 * c88 * c63) / c1;
    const double gx003201 =
        -0.5 * c79 * c2 * c126 + c88 * c58 * c126 + c88 * c2 * c134;
    const double gx003021 =
        (c126 * c67 * c12) / c1 - c15 * c62 * c126 + (c134 * c62 * c12) / c1;
    const double gx003120 =
        -0.5 * c77 * c62 * c117 + c81 * c67 * c117 + c81 * c62 * c125;
    const double gx003102 =
        -0.5 * c77 * c2 * c128 + c81 * c58 * c128 + c81 * c2 * c136;
    const double gx003012 = (c128 * c65 * c12) / c1 - (c128 * c15 * c63) / c1 +
                            (c136 * -2. * c7 * c63) / c8;
    const double gx003111 = (c126 * -0.5 * c77 * c63) / c1 + c81 * c65 * c126 +
                            (c134 * c81 * c63) / c1;
    const double gx210300 = (c2 * 0.5 * c143 * c83) / c1 + c148 * c94 * c2 -
                            (c60 * c148 * c83) / c1;
    const double gx210030 =
        -0.5 * c20 * c151 * c2 + c24 * c153 * c2 + c24 * c151 * c60;
    const double gx210003 =
        (c72 * 0.5 * c20 * c83) / c1 + c24 * c94 * c72 - (c76 * c24 * c83) / c8;
    const double gx210210 =
        -0.5 * c37 * c105 * c2 + c50 * c106 * c2 + c50 * c105 * c60;
    const double gx210201 = (0.5 * c37 * c83 * c71) / c8 +
                            (c50 * c94 * c71) / c1 - (c73 * c50 * c83) / c1;
    const double gx210021 =
        (-0.5 * c20 * c150 * c71 + c24 * c152 * c71) / c1 + c24 * c150 * c73;
    const double gx210120 =
        -0.5 * c27 * c150 * c2 + c44 * c152 * c2 + c44 * c150 * c60;
    const double gx210102 =
        (c70 * 0.5 * c27 * c83) / c1 + c44 * c94 * c70 - (c75 * c44 * c83) / c1;
    const double gx210012 =
        -0.5 * c20 * c105 * c70 + c24 * c106 * c70 + c24 * c105 * c75;
    const double gx210111 =
        (-0.5 * c27 * c105 * c71 + c44 * c106 * c71) / c1 + c44 * c105 * c73;
    const double gx201300 = (0.5 * c143 * c2 * c114) / c1 -
                            (c148 * c58 * c114) / c1 + c148 * c2 * c121;
    const double gx201030 = (0.5 * c20 * c64 * c114) / c1 -
                            (c24 * c68 * c114) / c8 + c24 * c64 * c121;
    const double gx201003 =
        -0.5 * c20 * c2 * c156 + c24 * c58 * c156 + c24 * c2 * c158;
    const double gx201210 =
        (c121 * c50 * c63) / c1 -
        ((c50 * c65 * c114) / c1 + (-0.5 * c37 * c63 * c114) / c8);
    const double gx201201 =
        -0.5 * c37 * c2 * c129 + c50 * c58 * c129 + c50 * c2 * c137;
    const double gx201021 =
        -0.5 * c20 * c62 * c129 + c24 * c67 * c129 + c24 * c62 * c137;
    const double gx201120 = (0.5 * c27 * c62 * c114) / c1 -
                            (c44 * c67 * c114) / c1 + c44 * c62 * c121;
    const double gx201102 =
        -0.5 * c27 * c2 * c155 + c44 * c58 * c155 + c44 * c2 * c157;
    const double gx201012 = (c155 * -0.5 * c20 * c63) / c1 + c24 * c65 * c155 +
                            (c157 * c24 * c63) / c1;
    const double gx201111 = (c129 * -0.5 * c27 * c63) / c1 + c44 * c65 * c129 +
                            (c137 * c44 * c63) / c1;
    const double gx021300 = (0.5 * c82 * c85 * c114) / c1 -
                            (c90 * c96 * c114) / c1 + c90 * c85 * c121;
    const double gx021030 = (c15 * c160 * c114) / c1 -
                            (c161 * c12 * c114) / c8 + (c121 * c160 * c12) / c1;
    const double gx021003 =
        (c156 * c96 * c12) / c1 - c15 * c85 * c156 + (c158 * c85 * c12) / c1;
    const double gx021210 = (0.5 * c79 * c101 * c114) / c1 -
                            (c88 * c102 * c114) / c8 + c88 * c101 * c121;
    const double gx021201 =
        -0.5 * c79 * c85 * c129 + c88 * c96 * c129 + c88 * c85 * c137;
    const double gx021021 =
        (c129 * c110 * c12) / c1 - c15 * c109 * c129 + (c137 * c109 * c12) / c1;
    const double gx021120 = (0.5 * c77 * c109 * c114) / c1 -
                            (c81 * c110 * c114) / c1 + c81 * c109 * c121;
    const double gx021102 =
        -0.5 * c77 * c85 * c155 + c81 * c96 * c155 + c81 * c85 * c157;
    const double gx021012 = (c155 * -2. * c7 * c102) / c8 - c15 * c101 * c155 +
                            (c157 * c101 * c12) / c1;
    const double gx021111 =
        -0.5 * c77 * c101 * c129 + (c129 * c81 * c102) / c1 + c81 * c101 * c137;
    const double gx120300 =
        -0.5 * c162 * c85 * c2 + c165 * c96 * c2 + c165 * c85 * c60;
    const double gx120030 =
        -0.5 * c16 * c160 * c2 + c9 * c161 * c2 + c9 * c160 * c60;
    const double gx120003 =
        -0.5 * c16 * c85 * c72 + c9 * c96 * c72 + (c9 * c85 * c76) / c1;
    const double gx120210 =
        -0.5 * c142 * c101 * c2 + (c2 * c145 * c102) / c1 + c145 * c101 * c60;
    const double gx120201 =
        (-0.5 * c142 * c85 * c71 + c145 * c96 * c71) / c1 + c145 * c85 * c73;
    const double gx120021 =
        (-0.5 * c16 * c109 * c71 + c9 * c110 * c71) / c1 + c9 * c109 * c73;
    const double gx120120 =
        -0.5 * c34 * c109 * c2 + c47 * c110 * c2 + c47 * c109 * c60;
    const double gx120102 =
        -0.5 * c34 * c85 * c70 + c47 * c96 * c70 + c47 * c85 * c75;
    const double gx120012 =
        -0.5 * c16 * c101 * c70 + (c70 * c9 * c102) / c1 + c9 * c101 * c75;
    const double gx120111 = (-0.5 * c34 * c101 * c71) / c1 +
                            (c47 * c102 * c71) / c8 + c47 * c101 * c73;
    const double gx102300 =
        -0.5 * c162 * c2 * c116 + c165 * c58 * c116 + c165 * c2 * c123;
    const double gx102030 =
        -0.5 * c16 * c64 * c116 + (c116 * c9 * c68) / c1 + c9 * c64 * c123;
    const double gx102003 =
        -0.5 * c16 * c2 * c167 + c9 * c58 * c167 + c9 * c2 * c168;
    const double gx102210 = (c116 * -0.5 * c142 * c63) / c1 +
                            c145 * c65 * c116 + (c123 * c145 * c63) / c1;
    const double gx102201 =
        -0.5 * c142 * c2 * c127 + c145 * c58 * c127 + (c145 * c2 * c135) / c1;
    const double gx102021 =
        -0.5 * c16 * c62 * c127 + c9 * c67 * c127 + (c9 * c62 * c135) / c1;
    const double gx102120 =
        -0.5 * c34 * c62 * c116 + c47 * c67 * c116 + c47 * c62 * c123;
    const double gx102102 =
        -0.5 * c34 * c2 * c131 + c47 * c58 * c131 + c47 * c2 * c139;
    const double gx102012 = (c131 * -0.5 * c16 * c63) / c1 + c9 * c65 * c131 +
                            (c139 * c9 * c63) / c1;
    const double gx102111 = (c127 * -0.5 * c34 * c63) / c1 + c47 * c65 * c127 +
                            (c47 * c63 * c135) / c8;
    const double gx012300 = (c116 * 0.5 * c82 * c83) / c1 + c90 * c94 * c116 -
                            (c123 * c90 * c83) / c1;
    const double gx012030 =
        (c116 * c153 * c12) / c1 - c15 * c151 * c116 + (c123 * c151 * c12) / c1;
    const double gx012003 = (c167 * c15 * c83 + c167 * c94 * c12) / c1 -
                            (c168 * -2. * c7 * c83) / c8;
    const double gx012210 =
        -0.5 * c79 * c105 * c116 + c88 * c106 * c116 + c88 * c105 * c123;
    const double gx012201 = (c127 * 0.5 * c79 * c83) / c1 + c88 * c94 * c127 -
                            (c135 * c88 * c83) / c8;
    const double gx012021 =
        (c127 * c152 * c12) / c1 - c15 * c150 * c127 + (c150 * c12 * c135) / c8;
    const double gx012120 =
        -0.5 * c77 * c150 * c116 + c81 * c152 * c116 + c81 * c150 * c123;
    const double gx012102 = (c131 * 0.5 * c77 * c83) / c1 + c81 * c94 * c131 -
                            (c139 * c81 * c83) / c1;
    const double gx012012 =
        (c131 * c106 * c12) / c1 - c15 * c105 * c131 + (c139 * c105 * c12) / c1;
    const double gx012111 =
        -0.5 * c77 * c105 * c127 + c81 * c106 * c127 + (c81 * c105 * c135) / c1;
    const double gx111300 =
        -((c121 * c165 * c83) / c1 + (c165 * c94 * c114) / c1 +
          (0.5 * c162 * c83 * c114) / c8);
    const double gx111030 = (0.5 * c16 * c151 * c114) / c1 -
                            (c9 * c153 * c114) / c1 + c9 * c151 * c121;
    const double gx111003 = (c156 * 0.5 * c16 * c83) / c1 + c9 * c94 * c156 -
                            (c158 * c9 * c83) / c1;
    const double gx111210 = (0.5 * c142 * c105 * c114) / c1 -
                            (c145 * c106 * c114) / c1 + c145 * c105 * c121;
    const double gx111201 = (c129 * 0.5 * c142 * c83) / c1 + c145 * c94 * c129 -
                            (c137 * c145 * c83) / c1;
    const double gx111021 =
        -0.5 * c16 * c150 * c129 + c9 * c152 * c129 + c9 * c150 * c137;
    const double gx111120 = (0.5 * c34 * c150 * c114) / c1 -
                            (c47 * c152 * c114) / c1 + c47 * c150 * c121;
    const double gx111102 = (c155 * 0.5 * c34 * c83) / c1 + c47 * c94 * c155 -
                            (c157 * c47 * c83) / c1;
    const double gx111012 =
        -0.5 * c16 * c105 * c155 + c9 * c106 * c155 + c9 * c105 * c157;
    const double gx111111 =
        -0.5 * c34 * c105 * c129 + c47 * c106 * c129 + c47 * c105 * c137;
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
    const double c169 = ae - 2. * c53 * (std::pow(c5 / c1, 2) + c56);
    const double c170 = c169 * c2;
    const double c171 = c13 / c8 - (c170 * c5) / c1;
    const double c172 = c170 / c55;
    const double c173 = c172 - (c171 * c5) / c1 + ((c43 - c2) * be) / c1;
    const double c174 =
        c171 / c1 - (c173 * c5) / c1 + ((c41 - (-2. * c6) / c1) * be) / c1;
    const double c175 =
        (c174 * c22) / c1 + (3. * c173) / c55 + (2. * be * c45 * ae) / c1;
    const double c176 = c173 * c22 + c171 + 2. * be * c49 * ae;
    const double c177 = (c175 * c22) / c1 + ((3. * c176) / c1 + c174) / c55 +
                        ((2. * be * c51 - c40) * ae) / c1;
    const double c178 = (c171 * c22) / c1 + c172 + (2. * be * c144 * ae) / c1;
    const double c179 = 2. * c178;
    const double c180 = (c22 * c176) / c8 + (c179 + c173) / c55 +
                        ((2. * be * c147 - c30) * ae) / c1;
    const double c181 = 2. * c45;
    const double c182 = (c51 * c22) / c1 + (3. * c147 + c181) / c3;
    const double c183 = (c177 * c22) / c1 + (3. * c180 + 2. * c175) / c55 +
                        ((2. * be * c182 - c181) * ae) / c1;
    const double c184 = c4 - (-2. * c91 * c54) / c8;
    const double c185 = ae * c184;
    const double c186 = (-(4. * c93) / c1) / c3 - (2. * c185 * c54) / c1;
    const double c187 = ae * c186;
    const double c188 = (c61 * c92) / c8 + c80;
    const double c189 = (c188 * c61) / c1 + (c92 + 2. * ae * c63) / c38;
    const double c190 = (c189 * c61) / c1 + (2. * c188 + 2. * ae * c62) / c3;
    const double c191 = 2. * c185;
    const double c192 = (2. * c187 * c61) / c1 + (6. * ae * c191) / c3;
    const double c193 = 2. * c187;
    const double c194 = (2. * c185 * c61) / c1 + (4. * ae * c92) / c38;
    const double c195 = (c192 * c61) / c1 + (c193 + 6. * ae * c194) / c3;
    const double c196 =
        (c195 * c61) / c1 +
        (2. * c192 +
         6. * ae * ((c194 * c61) / c1 + (c191 + 4. * ae * c188) / c3)) /
            c3;
    const double c197 = -0.5 * c196;
    const double c198 = -0.5 * c192;
    const double c199 = -0.5 * c195;
    const double c200 = 2. * c184;
    const double c201 =
        (c92 / c1 - (-2. * be * c83) / c1) / c3 - (c184 * c54) / c1;
    const double c202 = (c200 - 2. * be * c85) / c3 - (c201 * c54) / c1;
    const double c203 = (c170 * c22) / c1 + (ae * 2. * be * c87) / c8;
    const double c204 =
        (c203 * c22) / c1 + c172 + ((2. * be * c89 - c2) * ae) / c1;
    const double c205 = (c89 * c22) / c1 + (2. * c87) / c38;
    const double c206 =
        c204 * c22 + c203 + (2. * be * c205 - (2. * c87) / c1) * ae;
    const double c207 = (-6. * be * c191) / c3 - (2. * c187 * c54) / c1;
    const double c208 = 2. * c207;
    const double c209 = (c191 - 4. * be * c184) / c3 - (c186 * c54) / c1;
    const double c210 = (c193 - 6. * be * c186) / c3 - (c207 * c54) / c1;
    const double c211 = (c208 - 6. * be * c209) / c3 - (c210 * c54) / c1;
    const double c212 = -0.5 * c211;
    const double c213 = (c202 * c61) / c1 + (3. * c201 + c97) / c3;
    const double c214 = (c201 * c61) / c1 + (c200 + c95) / c3;
    const double c215 =
        (c213 * c61) / c1 + (3. * c214 + c202 + 2. * ae * c99) / c3;
    const double c216 = (c184 * c61) / c1 + (-4. * c91) / c38;
    const double c217 = 2. * c216;
    const double c218 = (c214 * c61) / c1 + (c217 + c201 + 2. * ae * c101) / c3;
    const double c219 =
        (c215 * c61) / c1 + (3. * c218 + 2. * c213 + 2. * ae * c103) / c3;
    const double c220 = 2. * c186;
    const double c221 = (c220 - 4. * be * c201) / c3 - (c209 * c54) / c1;
    const double c222 = (c211 * c61) / c1 + (3. * c210 + 6. * ae * c221) / c3;
    const double c223 = (c210 * c61) / c1 + (c208 + 6. * ae * c209) / c3;
    const double c224 = (c221 * c61) / c1 + (3. * c209 + 4. * ae * c202) / c3;
    const double c225 =
        (c222 * c61) / c1 + (3. * c223 + c211 + 6. * ae * c224) / c3;
    const double c226 = (c207 * c61) / c1 + (8. * c187) / c3;
    const double c227 = 2. * c226;
    const double c228 = (c209 * c61) / c1 + (c220 + 4. * ae * c201) / c3;
    const double c229 = (c223 * c61) / c1 + (c227 + c210 + 6. * ae * c228) / c3;
    const double c230 = -0.5 * c222;
    const double c231 = (c178 * c22) / c1 + (c203 + c171) / c55 +
                        ((2. * be * c164 + c163) * ae) / c1;
    const double c232 = 2. * c49;
    const double c233 = (c147 * c22) / c1 + (2. * c164 + c232) / c3;
    const double c234 = (c180 * c22) / c1 +
                        (2. * c231 + (2. * c176) / c1) / c55 +
                        ((2. * be * c233 - c232) * ae) / c1;
    const double c235 = -0.5 * c207;
    const double c236 = (c216 * c61) / c1 + (c188 + c184 + 2. * ae * c105) / c3;
    const double c237 = (c236 * c61) / c1 + (c189 + c217 + 2. * ae * c150) / c3;
    const double c238 = (c186 * c61) / c1 + (6. * c185) / c3;
    const double c239 = (c226 * c61) / c1 + (c192 + c207 + 6. * ae * c238) / c3;
    const double c240 =
        (c239 * c61) / c1 +
        (c195 + c227 +
         6. * ae * ((c238 * c61) / c1 + (c194 + c186 + 4. * ae * c216) / c3)) /
            c3;
    const double c241 = -0.5 * c240;
    const double c242 = -0.5 * c226;
    const double c243 = -0.5 * c239;
    const double c244 = -0.5 * c210;
    const double c245 =
        (c218 * c61) / c1 + (2. * c236 + 2. * c214 + 2. * ae * c109) / c3;
    const double c246 =
        (c229 * c61) / c1 +
        (2. * c239 + 2. * c223 +
         6. * ae *
             ((c228 * c61) / c1 + (2. * c238 + c209 + 4. * ae * c214) / c3)) /
            c3;
    const double c247 = -0.5 * c223;
    const double c248 = -0.5 * c229;
    const double c249 = (c164 * c22) / c1 + (c89 + c146) / c3;
    const double c250 = (c231 * c22) / c1 + (c204 + c179) / c55 +
                        ((2. * be * c249 - c146) * ae) / c1;
    const double gy300300 =
        (c2 * c183 * c92) / c1 - c182 * c187 * c2 + (c60 * c182 * c92) / c1;
    const double gy300030 =
        c174 * c190 * c2 + c40 * c197 * c2 + c40 * c190 * c60;
    const double gy300003 =
        (c72 * c174 * c92) / c1 - c40 * c187 * c72 + (c40 * c92 * c76) / c8;
    const double gy300210 =
        c177 * c188 * c2 + c51 * c198 * c2 + c51 * c188 * c60;
    const double gy300201 = (c177 * c92 * c71) / c8 - (c51 * c187 * c71) / c1 +
                            (c73 * c51 * c92) / c1;
    const double gy300021 =
        (c174 * c189 * c71 + c40 * c199 * c71) / c1 + c40 * c189 * c73;
    const double gy300120 =
        c175 * c189 * c2 + c45 * c199 * c2 + c45 * c189 * c60;
    const double gy300102 =
        (c70 * c175 * c92) / c1 - c45 * c187 * c70 + (c75 * c45 * c92) / c1;
    const double gy300012 =
        c174 * c188 * c70 + c40 * c198 * c70 + c40 * c188 * c75;
    const double gy300111 =
        (c175 * c188 * c71 + c45 * c198 * c71) / c1 + c45 * c188 * c73;
    const double gy030300 =
        (c2 * c202 * c206) / c1 + c205 * c212 * c2 + c205 * c202 * c60;
    const double gy030030 =
        c170 * c219 * c2 +
        (-0.5 *
         ((c225 * c61) / c1 +
          (3. * c229 + 2. * c222 +
           6. * ae *
               ((c224 * c61) / c1 + (3. * c228 + c221 + 4. * ae * c213) / c3)) /
              c3) *
         Pi) /
            c1 +
        c2 * c219 * c60;
    const double gy030003 =
        c170 * c202 * c72 + c2 * c212 * c72 + (c2 * c202 * c76) / c1;
    const double gy030210 =
        c204 * c213 * c2 + c89 * c230 * c2 + c89 * c213 * c60;
    const double gy030201 =
        (c204 * c202 * c71 + c89 * c212 * c71) / c1 + c89 * c202 * c73;
    const double gy030021 =
        (c170 * c215 * c71 + c2 * -0.5 * c225 * c71) / c1 + c2 * c215 * c73;
    const double gy030120 = c203 * c215 * c2 + (c2 * -0.5 * c225 * c87) / c1 +
                            (c60 * c215 * c87) / c1;
    const double gy030102 = c203 * c202 * c70 + (c70 * -0.5 * c211 * c87) / c1 +
                            (c75 * c202 * c87) / c1;
    const double gy030012 =
        c170 * c213 * c70 + c2 * c230 * c70 + c2 * c213 * c75;
    const double gy030111 = (c203 * c213 * c71) / c1 +
                            (-0.5 * c222 * c87 * c71) / c8 +
                            (c73 * c213 * c87) / c1;
    const double gy003300 = (c117 * c206 * c92) / c8 - c205 * c187 * c117 +
                            (c125 * c205 * c92) / c1;
    const double gy003030 =
        c170 * c190 * c117 + c2 * c197 * c117 + c2 * c190 * c125;
    const double gy003003 =
        (c133 * c170 * c92) / c1 - c2 * c187 * c133 + (c140 * c2 * c92) / c1;
    const double gy003210 =
        c204 * c188 * c117 + c89 * c198 * c117 + c89 * c188 * c125;
    const double gy003201 =
        (c126 * c204 * c92) / c1 - c89 * c187 * c126 + (c134 * c89 * c92) / c1;
    const double gy003021 =
        c170 * c189 * c126 + c2 * c199 * c126 + c2 * c189 * c134;
    const double gy003120 = c203 * c189 * c117 +
                            (c117 * -0.5 * c195 * c87) / c1 +
                            (c125 * c189 * c87) / c1;
    const double gy003102 = (c128 * c203 * c92) / c1 -
                            (c128 * c187 * c87) / c1 + (c136 * c87 * c92) / c8;
    const double gy003012 =
        c170 * c188 * c128 + c2 * c198 * c128 + c2 * c188 * c136;
    const double gy003111 = c203 * c188 * c126 +
                            (c126 * -0.5 * c192 * c87) / c1 +
                            (c134 * c188 * c87) / c1;
    const double gy210300 =
        c234 * c184 * c2 + c233 * c235 * c2 + c233 * c184 * c60;
    const double gy210030 =
        c173 * c237 * c2 + c30 * c241 * c2 + c30 * c237 * c60;
    const double gy210003 =
        c173 * c184 * c72 + c30 * c235 * c72 + (c30 * c184 * c76) / c1;
    const double gy210210 =
        c180 * c216 * c2 + c147 * c242 * c2 + c147 * c216 * c60;
    const double gy210201 =
        (c180 * c184 * c71 + c147 * c235 * c71) / c1 + c147 * c184 * c73;
    const double gy210021 =
        (c173 * c236 * c71 + c30 * c243 * c71) / c1 + c30 * c236 * c73;
    const double gy210120 =
        (c2 * c236 * c176) / c1 + c49 * c243 * c2 + c49 * c236 * c60;
    const double gy210102 =
        (c70 * c184 * c176) / c1 + c49 * c235 * c70 + c49 * c184 * c75;
    const double gy210012 =
        c173 * c216 * c70 + c30 * c242 * c70 + c30 * c216 * c75;
    const double gy210111 =
        (c216 * c176 * c71) / c8 + (c49 * c242 * c71) / c1 + c49 * c216 * c73;
    const double gy201300 = (c233 * c187 * c114) / c1 -
                            (c234 * c92 * c114) / c8 + (c121 * c233 * c92) / c1;
    const double gy201030 =
        c30 * c190 * c121 - (c30 * c197 * c114 + c173 * c190 * c114) / c1;
    const double gy201003 =
        (c156 * c173 * c92) / c1 - c30 * c187 * c156 + (c158 * c30 * c92) / c1;
    const double gy201210 =
        c147 * c188 * c121 - (c147 * c198 * c114 + c180 * c188 * c114) / c1;
    const double gy201201 = (c129 * c180 * c92) / c1 - c147 * c187 * c129 +
                            (c137 * c147 * c92) / c1;
    const double gy201021 =
        c173 * c189 * c129 + c30 * c199 * c129 + c30 * c189 * c137;
    const double gy201120 = c49 * c189 * c121 - ((c49 * c199 * c114) / c1 +
                                                 (c189 * c176 * c114) / c8);
    const double gy201102 =
        (c155 * c176 * c92) / c8 - c49 * c187 * c155 + (c157 * c49 * c92) / c1;
    const double gy201012 =
        c173 * c188 * c155 + c30 * c198 * c155 + c30 * c188 * c157;
    const double gy201111 =
        (c129 * c188 * c176) / c1 + c49 * c198 * c129 + c49 * c188 * c137;
    const double gy021300 = c205 * c201 * c121 - ((c205 * c244 * c114) / c1 +
                                                  (c201 * c206 * c114) / c8);
    const double gy021030 =
        c2 * c245 * c121 - (c2 * -0.5 * c246 * c114 + c170 * c245 * c114) / c1;
    const double gy021003 =
        c170 * c201 * c156 + c2 * c244 * c156 + c2 * c201 * c158;
    const double gy021210 =
        c89 * c214 * c121 - (c89 * c247 * c114 + c204 * c214 * c114) / c1;
    const double gy021201 =
        c204 * c201 * c129 + c89 * c244 * c129 + c89 * c201 * c137;
    const double gy021021 =
        c170 * c218 * c129 + c2 * c248 * c129 + c2 * c218 * c137;
    const double gy021120 = (-(-0.5 * c229 * c87 * c114) / c1) / c1 -
                            (c203 * c218 * c114) / c1 +
                            (c121 * c218 * c87) / c1;
    const double gy021102 = c203 * c201 * c155 +
                            (c155 * -0.5 * c210 * c87) / c1 +
                            (c157 * c201 * c87) / c1;
    const double gy021012 =
        c170 * c214 * c155 + c2 * c247 * c155 + c2 * c214 * c157;
    const double gy021111 = c203 * c214 * c129 +
                            (c129 * -0.5 * c223 * c87) / c1 +
                            (c137 * c214 * c87) / c1;
    const double gy120300 =
        c250 * c201 * c2 + c249 * c244 * c2 + c249 * c201 * c60;
    const double gy120030 = c171 * c245 * c2 - (c2 * -0.5 * c246 * c6) / c1 -
                            (c60 * c245 * c6) / c1;
    const double gy120003 = c171 * c201 * c72 - (c72 * -0.5 * c210 * c6) / c1 -
                            (c76 * c201 * c6) / c8;
    const double gy120210 =
        c231 * c214 * c2 + c164 * c247 * c2 + c164 * c214 * c60;
    const double gy120201 =
        (c231 * c201 * c71 + c164 * c244 * c71) / c1 + c164 * c201 * c73;
    const double gy120021 = (c171 * c218 * c71) / c1 -
                            (c71 * -0.5 * c229 * c6) / c8 -
                            (c73 * c218 * c6) / c1;
    const double gy120120 =
        c178 * c218 * c2 + c144 * c248 * c2 + c144 * c218 * c60;
    const double gy120102 =
        c178 * c201 * c70 + c144 * c244 * c70 + c144 * c201 * c75;
    const double gy120012 = c171 * c214 * c70 - (c70 * -0.5 * c223 * c6) / c1 -
                            (c75 * c214 * c6) / c1;
    const double gy120111 =
        (c178 * c214 * c71 + c144 * c247 * c71) / c1 + c144 * c214 * c73;
    const double gy102300 = (c116 * c250 * c92) / c1 - c249 * c187 * c116 +
                            (c123 * c249 * c92) / c1;
    const double gy102030 = c171 * c190 * c116 -
                            (c116 * -0.5 * c196 * c6) / c1 -
                            (c123 * c190 * c6) / c1;
    const double gy102003 = (c167 * c171 * c92 + c167 * c187 * c6) / c1 -
                            (c168 * -2. * c91 * c6) / c8;
    const double gy102210 =
        c231 * c188 * c116 + c164 * c198 * c116 + c164 * c188 * c123;
    const double gy102201 = (c127 * c231 * c92) / c1 - c164 * c187 * c127 +
                            (c164 * c92 * c135) / c8;
    const double gy102021 = c171 * c189 * c127 -
                            (c127 * -0.5 * c195 * c6) / c1 -
                            (c135 * c189 * c6) / c8;
    const double gy102120 =
        c178 * c189 * c116 + c144 * c199 * c116 + c144 * c189 * c123;
    const double gy102102 = (c131 * c178 * c92) / c1 - c144 * c187 * c131 +
                            (c139 * c144 * c92) / c1;
    const double gy102012 = c171 * c188 * c131 -
                            (c131 * -0.5 * c192 * c6) / c1 -
                            (c139 * c188 * c6) / c1;
    const double gy102111 =
        c178 * c188 * c127 + c144 * c198 * c127 + (c144 * c188 * c135) / c1;
    const double gy012300 =
        (c116 * c184 * c206) / c1 + c205 * c235 * c116 + c205 * c184 * c123;
    const double gy012030 =
        c170 * c237 * c116 + c2 * c241 * c116 + c2 * c237 * c123;
    const double gy012003 =
        c170 * c184 * c167 + c2 * c235 * c167 + c2 * c184 * c168;
    const double gy012210 =
        c204 * c216 * c116 + c89 * c242 * c116 + c89 * c216 * c123;
    const double gy012201 =
        c204 * c184 * c127 + c89 * c235 * c127 + (c89 * c184 * c135) / c1;
    const double gy012021 =
        c170 * c236 * c127 + c2 * c243 * c127 + (c2 * c236 * c135) / c1;
    const double gy012120 = c203 * c236 * c116 +
                            (c116 * -0.5 * c239 * c87) / c1 +
                            (c123 * c236 * c87) / c1;
    const double gy012102 = c203 * c184 * c131 +
                            (c131 * -0.5 * c207 * c87) / c1 +
                            (c139 * c184 * c87) / c1;
    const double gy012012 =
        c170 * c216 * c131 + c2 * c242 * c131 + c2 * c216 * c139;
    const double gy012111 = c203 * c216 * c127 +
                            (c127 * -0.5 * c226 * c87) / c1 +
                            (c216 * c87 * c135) / c8;
    const double gy111300 =
        c249 * c184 * c121 - (c249 * c235 * c114 + c250 * c184 * c114) / c1;
    const double gy111030 = (-0.5 * c240 * c6 * c114) / c8 -
                            (c171 * c237 * c114) / c1 - (c121 * c237 * c6) / c1;
    const double gy111003 = c171 * c184 * c156 -
                            (c156 * -0.5 * c207 * c6) / c1 -
                            (c158 * c184 * c6) / c1;
    const double gy111210 =
        c164 * c216 * c121 - (c164 * c242 * c114 + c231 * c216 * c114) / c1;
    const double gy111201 =
        c231 * c184 * c129 + c164 * c235 * c129 + c164 * c184 * c137;
    const double gy111021 = c171 * c236 * c129 -
                            (c129 * -0.5 * c239 * c6) / c1 -
                            (c137 * c236 * c6) / c1;
    const double gy111120 =
        c144 * c236 * c121 - (c144 * c243 * c114 + c178 * c236 * c114) / c1;
    const double gy111102 =
        c178 * c184 * c155 + c144 * c235 * c155 + c144 * c184 * c157;
    const double gy111012 = c171 * c216 * c155 -
                            (c155 * -0.5 * c226 * c6) / c1 -
                            (c157 * c216 * c6) / c1;
    const double gy111111 =
        c178 * c216 * c129 + c144 * c242 * c129 + c144 * c216 * c137;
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
    const double c251 = c4 - (-2. * c118 * c59) / c8;
    const double c252 = ae * c251;
    const double c253 = (-(4. * c120) / c1) / c3 - (2. * c252 * c59) / c1;
    const double c254 = ae * c253;
    const double c255 = (c69 * c119) / c8 + c80;
    const double c256 = (c255 * c69) / c1 + (c119 + 2. * ae * c71) / c38;
    const double c257 = (c256 * c69) / c1 + (2. * c255 + 2. * ae * c70) / c3;
    const double c258 = 2. * c252;
    const double c259 = (2. * c254 * c69) / c1 + (6. * ae * c258) / c3;
    const double c260 = 2. * c254;
    const double c261 = (2. * c252 * c69) / c1 + (4. * ae * c119) / c38;
    const double c262 = (c259 * c69) / c1 + (c260 + 6. * ae * c261) / c3;
    const double c263 =
        (c262 * c69) / c1 +
        (2. * c259 +
         6. * ae * ((c261 * c69) / c1 + (c258 + 4. * ae * c255) / c3)) /
            c3;
    const double c264 = -0.5 * c263;
    const double c265 = -0.5 * c259;
    const double c266 = -0.5 * c262;
    const double c267 = 2. * c251;
    const double c268 =
        (c119 / c1 - (-2. * be * c114) / c1) / c3 - (c251 * c59) / c1;
    const double c269 = (c267 - 2. * be * c116) / c3 - (c268 * c59) / c1;
    const double c270 = (-6. * be * c258) / c3 - (2. * c254 * c59) / c1;
    const double c271 = 2. * c270;
    const double c272 = (c258 - 4. * be * c251) / c3 - (c253 * c59) / c1;
    const double c273 = (c260 - 6. * be * c253) / c3 - (c270 * c59) / c1;
    const double c274 = (c271 - 6. * be * c272) / c3 - (c273 * c59) / c1;
    const double c275 = -0.5 * c274;
    const double c276 = (c269 * c69) / c1 + (3. * c268 + c124) / c3;
    const double c277 = (c268 * c69) / c1 + (c267 + c122) / c3;
    const double c278 =
        (c276 * c69) / c1 + (3. * c277 + c269 + 2. * ae * c126) / c3;
    const double c279 = (c251 * c69) / c1 + (-4. * c118) / c38;
    const double c280 = 2. * c279;
    const double c281 = (c277 * c69) / c1 + (c280 + c268 + 2. * ae * c127) / c3;
    const double c282 =
        (c278 * c69) / c1 + (3. * c281 + 2. * c276 + 2. * ae * c128) / c3;
    const double c283 = 2. * c253;
    const double c284 = (c283 - 4. * be * c268) / c3 - (c272 * c59) / c1;
    const double c285 = (c274 * c69) / c1 + (3. * c273 + 6. * ae * c284) / c3;
    const double c286 = (c273 * c69) / c1 + (c271 + 6. * ae * c272) / c3;
    const double c287 = (c284 * c69) / c1 + (3. * c272 + 4. * ae * c269) / c3;
    const double c288 =
        (c285 * c69) / c1 + (3. * c286 + c274 + 6. * ae * c287) / c3;
    const double c289 = (c270 * c69) / c1 + (8. * c254) / c3;
    const double c290 = 2. * c289;
    const double c291 = (c272 * c69) / c1 + (c283 + 4. * ae * c268) / c3;
    const double c292 = (c286 * c69) / c1 + (c290 + c273 + 6. * ae * c291) / c3;
    const double c293 = -0.5 * c285;
    const double c294 = -0.5 * c270;
    const double c295 = (c279 * c69) / c1 + (c255 + c251 + 2. * ae * c129) / c3;
    const double c296 = (c295 * c69) / c1 + (c256 + c280 + 2. * ae * c155) / c3;
    const double c297 = (c253 * c69) / c1 + (6. * c252) / c3;
    const double c298 = (c289 * c69) / c1 + (c259 + c270 + 6. * ae * c297) / c3;
    const double c299 =
        (c298 * c69) / c1 +
        (c262 + c290 +
         6. * ae * ((c297 * c69) / c1 + (c261 + c253 + 4. * ae * c279) / c3)) /
            c3;
    const double c300 = -0.5 * c299;
    const double c301 = -0.5 * c289;
    const double c302 = -0.5 * c298;
    const double c303 = -0.5 * c273;
    const double c304 =
        (c281 * c69) / c1 + (2. * c295 + 2. * c277 + 2. * ae * c131) / c3;
    const double c305 =
        (c292 * c69) / c1 +
        (2. * c298 + 2. * c286 +
         6. * ae *
             ((c291 * c69) / c1 + (2. * c297 + c272 + 4. * ae * c277) / c3)) /
            c3;
    const double c306 = -0.5 * c286;
    const double c307 = -0.5 * c292;
    const double gz300300 =
        (c183 * c2 * c119 + c182 * c58 * c119) / c1 - c182 * c2 * c254;
    const double gz300030 =
        (c174 * c64 * c119) / c1 + (c40 * c68 * c119) / c8 - c40 * c64 * c254;
    const double gz300003 =
        c174 * c2 * c257 + c40 * c58 * c257 + c40 * c2 * c264;
    const double gz300210 = (c177 * c63 * c119) / c8 + (c51 * c65 * c119) / c1 -
                            (c254 * c51 * c63) / c1;
    const double gz300201 =
        c177 * c2 * c255 + c51 * c58 * c255 + c51 * c2 * c265;
    const double gz300021 =
        c174 * c62 * c255 + c40 * c67 * c255 + c40 * c62 * c265;
    const double gz300120 =
        (c175 * c62 * c119 + c45 * c67 * c119) / c1 - c45 * c62 * c254;
    const double gz300102 =
        c175 * c2 * c256 + c45 * c58 * c256 + c45 * c2 * c266;
    const double gz300012 = (c256 * c174 * c63) / c1 + c40 * c65 * c256 +
                            (-0.5 * c262 * c40 * c63) / c1;
    const double gz300111 = (c255 * c175 * c63) / c1 + c45 * c65 * c255 +
                            (-0.5 * c259 * c45 * c63) / c1;
    const double gz030300 =
        (c86 * c206 * c119) / c8 + (c205 * c98 * c119) / c1 - c205 * c86 * c254;
    const double gz030030 =
        (c170 * c112 * c119 + c2 * c113 * c119) / c1 - c2 * c112 * c254;
    const double gz030003 =
        c170 * c86 * c257 + c2 * c98 * c257 + c2 * c86 * c264;
    const double gz030210 =
        (c204 * c99 * c119 + c89 * c100 * c119) / c1 - c89 * c99 * c254;
    const double gz030201 =
        c204 * c86 * c255 + c89 * c98 * c255 + c89 * c86 * c265;
    const double gz030021 =
        c170 * c103 * c255 + c2 * c104 * c255 + c2 * c103 * c265;
    const double gz030120 = (c203 * c103 * c119) / c1 +
                            (c104 * c87 * c119) / c8 - (c254 * c103 * c87) / c1;
    const double gz030102 = c203 * c86 * c256 + (c256 * c98 * c87) / c1 +
                            (-0.5 * c262 * c86 * c87) / c1;
    const double gz030012 =
        c170 * c99 * c256 + c2 * c100 * c256 + c2 * c99 * c266;
    const double gz030111 = c203 * c99 * c255 + (c255 * c100 * c87) / c1 +
                            (-0.5 * c259 * c99 * c87) / c1;
    const double gz003300 =
        (c269 * c2 * c206) / c1 + c205 * c58 * c269 + c205 * c2 * c275;
    const double gz003030 =
        c170 * c64 * c269 + (c269 * c2 * c68) / c1 + c2 * c64 * c275;
    const double gz003003 =
        (c282 * c169 * Pi + c282 * c57 * Pi -
         0.5 *
             ((c288 * c69) / c1 +
              (3. * c292 + 2. * c285 +
               6. * ae *
                   ((c287 * c69) / c1 +
                    (3. * c291 + c284 + 4. * ae * c276) / c3)) /
                  c3) *
             Pi) /
        c1;
    const double gz003210 = (c269 * c204 * c63) / c1 + c89 * c65 * c269 +
                            (-0.5 * c274 * c89 * c63) / c1;
    const double gz003201 =
        c204 * c2 * c276 + c89 * c58 * c276 + c89 * c2 * c293;
    const double gz003021 =
        c170 * c62 * c276 + c2 * c67 * c276 + c2 * c62 * c293;
    const double gz003120 = c203 * c62 * c269 + (c269 * c67 * c87) / c1 +
                            (-0.5 * c274 * c62 * c87) / c1;
    const double gz003102 = c203 * c2 * c278 + (c278 * c58 * c87) / c1 +
                            (-0.5 * c288 * c22 * Pi) / c8;
    const double gz003012 = (c278 * c170 * c63) / c1 + c2 * c65 * c278 +
                            (-0.5 * c288 * c61 * Pi) / c8;
    const double gz003111 = (c276 * c203 * c63 + c276 * c65 * c87) / c1 +
                            (-0.5 * c285 * c87 * c63) / c8;
    const double gz210300 = (c233 * c94 * c119) / c1 -
                            (-2. * c118 * c234 * c83) / c8 +
                            (c254 * c233 * c83) / c1;
    const double gz210030 =
        (c173 * c151 * c119 + c30 * c153 * c119) / c1 - c30 * c151 * c254;
    const double gz210003 = c30 * c94 * c257 - (c257 * c173 * c83) / c1 -
                            (-0.5 * c263 * c30 * c83) / c1;
    const double gz210210 =
        (c180 * c105 * c119 + c147 * c106 * c119) / c1 - c147 * c105 * c254;
    const double gz210201 = c147 * c94 * c255 - (c255 * c180 * c83) / c1 -
                            (-0.5 * c259 * c147 * c83) / c1;
    const double gz210021 =
        c173 * c150 * c255 + c30 * c152 * c255 + c30 * c150 * c265;
    const double gz210120 = (c150 * c176 * c119) / c8 +
                            (c49 * c152 * c119) / c1 - c49 * c150 * c254;
    const double gz210102 = c49 * c94 * c256 - (c256 * c176 * c83) / c8 -
                            (-0.5 * c262 * c49 * c83) / c1;
    const double gz210012 =
        c173 * c105 * c256 + c30 * c106 * c256 + c30 * c105 * c266;
    const double gz210111 =
        (c255 * c105 * c176) / c1 + c49 * c106 * c255 + c49 * c105 * c265;
    const double gz201300 =
        c234 * c2 * c251 + c233 * c58 * c251 + c233 * c2 * c294;
    const double gz201030 =
        c173 * c64 * c251 + (c251 * c30 * c68) / c1 + c30 * c64 * c294;
    const double gz201003 =
        c173 * c2 * c296 + c30 * c58 * c296 + c30 * c2 * c300;
    const double gz201210 = (c251 * c180 * c63) / c1 + c147 * c65 * c251 +
                            (-0.5 * c270 * c147 * c63) / c1;
    const double gz201201 =
        c180 * c2 * c279 + c147 * c58 * c279 + c147 * c2 * c301;
    const double gz201021 =
        c173 * c62 * c279 + c30 * c67 * c279 + c30 * c62 * c301;
    const double gz201120 =
        (c251 * c62 * c176) / c1 + c49 * c67 * c251 + c49 * c62 * c294;
    const double gz201102 =
        (c295 * c2 * c176) / c1 + c49 * c58 * c295 + c49 * c2 * c302;
    const double gz201012 = (c295 * c173 * c63) / c1 + c30 * c65 * c295 +
                            (-0.5 * c298 * c30 * c63) / c1;
    const double gz201111 = (c279 * c176 * c63) / c8 + c49 * c65 * c279 +
                            (-0.5 * c289 * c49 * c63) / c1;
    const double gz021300 =
        (c251 * c85 * c206) / c1 + c205 * c96 * c251 + c205 * c85 * c294;
    const double gz021030 =
        c170 * c160 * c251 + c2 * c161 * c251 + c2 * c160 * c294;
    const double gz021003 =
        c170 * c85 * c296 + c2 * c96 * c296 + c2 * c85 * c300;
    const double gz021210 =
        c204 * c101 * c251 + (c251 * c89 * c102) / c1 + c89 * c101 * c294;
    const double gz021201 =
        c204 * c85 * c279 + c89 * c96 * c279 + c89 * c85 * c301;
    const double gz021021 =
        c170 * c109 * c279 + c2 * c110 * c279 + c2 * c109 * c301;
    const double gz021120 = c203 * c109 * c251 + (c251 * c110 * c87) / c1 +
                            (-0.5 * c270 * c109 * c87) / c1;
    const double gz021102 = c203 * c85 * c295 + (c295 * c96 * c87) / c1 +
                            (-0.5 * c298 * c85 * c87) / c1;
    const double gz021012 =
        c170 * c101 * c295 + (c295 * c2 * c102) / c1 + c2 * c101 * c302;
    const double gz021111 = c203 * c101 * c279 + (c279 * c87 * c102) / c8 +
                            (-0.5 * c289 * c101 * c87) / c1;
    const double gz120300 =
        (c250 * c85 * c119 + c249 * c96 * c119) / c1 - c249 * c85 * c254;
    const double gz120030 = (c171 * c160 * c119) / c1 -
                            (-2. * c118 * c161 * c6) / c8 +
                            (c254 * c160 * c6) / c1;
    const double gz120003 = c171 * c85 * c257 - (c257 * c96 * c6) / c1 -
                            (-0.5 * c263 * c85 * c6) / c1;
    const double gz120210 = (c231 * c101 * c119) / c1 +
                            (c164 * c102 * c119) / c8 - c164 * c101 * c254;
    const double gz120201 =
        c231 * c85 * c255 + c164 * c96 * c255 + c164 * c85 * c265;
    const double gz120021 = c171 * c109 * c255 - (c255 * c110 * c6) / c1 -
                            (-0.5 * c259 * c109 * c6) / c1;
    const double gz120120 =
        (c178 * c109 * c119 + c144 * c110 * c119) / c1 - c144 * c109 * c254;
    const double gz120102 =
        c178 * c85 * c256 + c144 * c96 * c256 + c144 * c85 * c266;
    const double gz120012 = c171 * c101 * c256 - (c256 * c102 * c6) / c8 -
                            (-0.5 * c262 * c101 * c6) / c1;
    const double gz120111 =
        c178 * c101 * c255 + (c255 * c144 * c102) / c1 + c144 * c101 * c265;
    const double gz102300 =
        c250 * c2 * c268 + c249 * c58 * c268 + c249 * c2 * c303;
    const double gz102030 = c171 * c64 * c268 - (c268 * c68 * c6) / c8 -
                            (-0.5 * c273 * c64 * c6) / c1;
    const double gz102003 = c171 * c2 * c304 - (c304 * c58 * c6) / c1 -
                            (-0.5 * c305 * c5 * Pi) / c8;
    const double gz102210 = (c268 * c231 * c63) / c1 + c164 * c65 * c268 +
                            (-0.5 * c273 * c164 * c63) / c1;
    const double gz102201 =
        c231 * c2 * c277 + c164 * c58 * c277 + c164 * c2 * c306;
    const double gz102021 = c171 * c62 * c277 - (c277 * c67 * c6) / c1 -
                            (-0.5 * c286 * c62 * c6) / c1;
    const double gz102120 =
        c178 * c62 * c268 + c144 * c67 * c268 + c144 * c62 * c303;
    const double gz102102 =
        c178 * c2 * c281 + c144 * c58 * c281 + c144 * c2 * c307;
    const double gz102012 = (c281 * c171 * c63) / c1 - (c281 * c65 * c6) / c1 +
                            (0.5 * c292 * c63 * c6) / c8;
    const double gz102111 = (c277 * c178 * c63) / c1 + c144 * c65 * c277 +
                            (-0.5 * c286 * c144 * c63) / c1;
    const double gz012300 = c205 * c94 * c268 - (c268 * c206 * c83) / c8 -
                            (-0.5 * c273 * c205 * c83) / c1;
    const double gz012030 =
        c170 * c151 * c268 + c2 * c153 * c268 + c2 * c151 * c303;
    const double gz012003 = c2 * c94 * c304 - (c304 * c170 * c83) / c1 -
                            (-0.5 * c305 * c54 * Pi) / c8;
    const double gz012210 =
        c204 * c105 * c268 + c89 * c106 * c268 + c89 * c105 * c303;
    const double gz012201 = c89 * c94 * c277 - (c277 * c204 * c83) / c1 -
                            (-0.5 * c286 * c89 * c83) / c1;
    const double gz012021 =
        c170 * c150 * c277 + c2 * c152 * c277 + c2 * c150 * c306;
    const double gz012120 = c203 * c150 * c268 + (c268 * c152 * c87) / c1 +
                            (-0.5 * c273 * c150 * c87) / c1;
    const double gz012102 = (c281 * c94 * c87) / c1 - (c281 * c203 * c83) / c1 +
                            (0.5 * c292 * c87 * c83) / c8;
    const double gz012012 =
        c170 * c105 * c281 + c2 * c106 * c281 + c2 * c105 * c307;
    const double gz012111 = c203 * c105 * c277 + (c277 * c106 * c87) / c1 +
                            (-0.5 * c286 * c105 * c87) / c1;
    const double gz111300 = c249 * c94 * c251 - (c251 * c250 * c83) / c1 -
                            (-0.5 * c270 * c249 * c83) / c1;
    const double gz111030 = c171 * c151 * c251 - (c251 * c153 * c6) / c1 -
                            (-0.5 * c270 * c151 * c6) / c1;
    const double gz111003 = (-0.5 * c299 * c6 * c83) / c8 -
                            (c296 * c94 * c6 + c296 * c171 * c83) / c1;
    const double gz111210 =
        c231 * c105 * c251 + c164 * c106 * c251 + c164 * c105 * c294;
    const double gz111201 = c164 * c94 * c279 - (c279 * c231 * c83) / c1 -
                            (-0.5 * c289 * c164 * c83) / c1;
    const double gz111021 = c171 * c150 * c279 - (c279 * c152 * c6) / c1 -
                            (-0.5 * c289 * c150 * c6) / c1;
    const double gz111120 =
        c178 * c150 * c251 + c144 * c152 * c251 + c144 * c150 * c294;
    const double gz111102 = c144 * c94 * c295 - (c295 * c178 * c83) / c1 -
                            (-0.5 * c298 * c144 * c83) / c1;
    const double gz111012 = c171 * c105 * c295 - (c295 * c106 * c6) / c1 -
                            (-0.5 * c298 * c105 * c6) / c1;
    const double gz111111 =
        c178 * c105 * c279 + c144 * c106 * c279 + c144 * c105 * c301;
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
