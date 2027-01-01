/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_21_1(double ae,
                       double be,
                       double xA,
                       double yA,
                       double zA,
                       double xB,
                       double yB,
                       double zB,
                       double xC,
                       double yC,
                       double zC,
                       const double* bs,
                       double* const gx,
                       double* const gy,
                       double* const gz,
                       std::size_t matrix_size,
                       std::size_t Ai,
                       std::size_t Bi)
{
    const double c1 = bs[0];
    const double c2 = xA - xB;
    const double c3 = yA - yB;
    const double c4 = zA - zB;
    const double c5 = ae * be;
    const double c6 = ae + be;
    const double c7 = std::exp(
        -((std::pow(c2, 2) + std::pow(c3, 2) + std::pow(c4, 2)) * c5) / c6);
    const double c8 = c7 * 2. * Pi;
    const double c9 = (c1 * c8) / c6;
    const double c10 = bs[1];
    const double c11 = (c10 * c8) / c6;
    const double c12 = 2. * c6;
    const double c13 = (c9 - c11) / c12;
    const double c14 = be * c2;
    const double c15 = (ae * xA + be * xB) / c6;
    const double c16 = c15 - xC;
    const double c17 = -((c9 * c14) / c6 + c16 * c11);
    const double c18 = bs[2];
    const double c19 = (c18 * c8) / c6;
    const double c20 = -((c11 * c14) / c6 + c16 * c19);
    const double c21 = c13 - ((c17 * c14) / c6 + c16 * c20) + c2 * c17;
    const double c22 = c17 + c2 * c9;
    const double c23 = c21 + c2 * c22;
    const double c24 = c15 - xB;
    const double c25 = (c9 * ae) / c6;
    const double c26 = c2 * c5;
    const double c27 = ae * c16;
    const double c28 = c7 * 4. * Pi;
    const double c29 = -(((c1 * c26) / c6 + c10 * c27) * c28) / c6;
    const double c30 = (c11 * ae) / c6;
    const double c31 = -(((c10 * c26) / c6 + c18 * c27) * c28) / c6;
    const double c32 = c25 + c24 * c29 - c30 - c16 * c31;
    const double c33 = 2. * c6;
    const double c34 = c29 / c33;
    const double c35 = c20 + c2 * c11;
    const double c36 = (c35 * ae) / c6;
    const double c37 = (c19 * ae) / c6;
    const double c38 = bs[3];
    const double c39 = -(((c18 * c26) / c6 + c38 * c27) * c28) / c6;
    const double c40 = c30 + c24 * c31 - c37 - c16 * c39;
    const double c41 = c31 / c33;
    const double c42 =
        (c22 * ae) / c6 + c24 * c32 + c34 - c36 - c16 * c40 - c41;
    const double c43 = (c11 - c19) / c12;
    const double c44 = (c38 * c8) / c6;
    const double c45 = -((c19 * c14) / c6 + c16 * c44);
    const double c46 = c45 + c2 * c19;
    const double c47 = (c44 * ae) / c6;
    const double c48 = bs[4];
    const double c49 = -(((c38 * c26) / c6 + c48 * c27) * c28) / c6;
    const double c50 = c39 / c33;
    const double c51 = be * c3;
    const double c52 = (ae * yA + be * yB) / c6;
    const double c53 = c52 - yC;
    const double c54 = -((c22 * c51) / c6 + c53 * c35);
    const double c55 = c54 + c3 * c22;
    const double c56 = -((c9 * c51) / c6 + c53 * c11);
    const double c57 = c56 + c3 * c9;
    const double c58 = (c57 * ae) / c6;
    const double c59 = c52 - yB;
    const double c60 = c59 * c29 - c53 * c31;
    const double c61 = -((c11 * c51) / c6 + c53 * c19);
    const double c62 = c61 + c3 * c11;
    const double c63 = (c62 * ae) / c6;
    const double c64 = c59 * c31 - c53 * c39;
    const double c65 = c58 + c24 * c60 - c63 - c16 * c64;
    const double c66 = -((c19 * c51) / c6 + c53 * c44);
    const double c67 = c66 + c3 * c19;
    const double c68 = (c67 * ae) / c6;
    const double c69 = c59 * c39 - c53 * c49;
    const double c70 =
        (c55 * ae) / c6 + c24 * c65 + c60 / c33 -
        ((-((c35 * c51) / c6 + c53 * c46) + c3 * c35) * ae) / c6 -
        c16 * (c63 + c24 * c64 - c68 - c16 * c69) - c64 / c33;
    const double c71 = be * c4;
    const double c72 = (ae * zA + be * zB) / c6;
    const double c73 = c72 - zC;
    const double c74 = -((c22 * c71) / c6 + c73 * c35);
    const double c75 = c74 + c4 * c22;
    const double c76 = -((c9 * c71) / c6 + c73 * c11);
    const double c77 = c76 + c4 * c9;
    const double c78 = (c77 * ae) / c6;
    const double c79 = c72 - zB;
    const double c80 = c79 * c29 - c73 * c31;
    const double c81 = -((c11 * c71) / c6 + c73 * c19);
    const double c82 = c81 + c4 * c11;
    const double c83 = (c82 * ae) / c6;
    const double c84 = c79 * c31 - c73 * c39;
    const double c85 = c78 + c24 * c80 - c83 - c16 * c84;
    const double c86 = c80 / c33;
    const double c87 = -((c19 * c71) / c6 + c73 * c44);
    const double c88 = ((c87 + c4 * c19) * ae) / c6;
    const double c89 = c79 * c39 - c73 * c49;
    const double c90 = c84 / c33;
    const double c91 =
        (c75 * ae) / c6 + c24 * c85 + c86 -
        ((-((c35 * c71) / c6 + c73 * c46) + c4 * c35) * ae) / c6 -
        c16 * (c83 + c24 * c84 - c88 - c16 * c89) - c90;
    const double c92 = c13 - ((c56 * c51) / c6 + c53 * c61) + c3 * c56;
    const double c93 = c92 + c3 * c57;
    const double c94 = (c93 * ae) / c6;
    const double c95 = c59 * c60 + c34 - c53 * c64 - c41;
    const double c96 =
        ((c43 - ((c61 * c51) / c6 + c53 * c66) + c3 * c61 + c3 * c62) * ae) /
        c6;
    const double c97 = c59 * c64 + c41 - c53 * c69 - c50;
    const double c98 = c94 + c24 * c95 - c96 - c16 * c97 - c3 * c65;
    const double c99 = c65 - c3 * c32;
    const double c100 = c95 - c3 * c60;
    const double c101 = c59 * c80 - c53 * c84;
    const double c102 = c59 * c84 - c53 * c89;
    const double c103 = c59 * c101 + c86 - c53 * c102 - c90;
    const double c104 = c101 - c3 * c80;
    const double c105 = c13 - ((c76 * c71) / c6 + c73 * c81) + c4 * c76;
    const double c106 = c105 + c4 * c77;
    const double c107 = (c106 * ae) / c6;
    const double c108 = c79 * c80 + c34 - c73 * c84 - c41;
    const double c109 =
        ((c43 - ((c81 * c71) / c6 + c73 * c87) + c4 * c81 + c4 * c82) * ae) /
        c6;
    const double c110 = c79 * c84 + c41 - c73 * c89 - c50;
    const double c111 = c107 + c24 * c108 - c109 - c16 * c110 - c4 * c85;
    const double c112 = c85 - c4 * c32;
    const double c113 = c59 * c108 - c53 * c110 - c4 * c101;
    const double c114 = c101 - c4 * c60;
    const double c115 = c108 - c4 * c80;
    const double c116 = -((c57 * c71) / c6 + c73 * c62);
    const double c117 = c116 + c4 * c57;
    const double c118 = (c117 * ae) / c6;
    const double c119 =
        ((-((c62 * c71) / c6 + c73 * c67) + c4 * c62) * ae) / c6;
    const double c120 = c118 + c24 * c101 - c119 - c16 * c102;
    const double c121 = -((c56 * c71) / c6 + c73 * c61) + c4 * c56;
    const double c122 = c120 - c4 * c65;
    const double gx200100 =
        (c23 * ae) / c6 + c24 * c42 + c32 / c6 -
        ((c43 - ((c20 * c14) / c6 + c16 * c45) + c2 * c20 + c2 * c35) * ae) /
            c6 -
        c16 * (c36 + c24 * c40 + c41 - (c46 * ae) / c6 -
               c16 * (c37 + c24 * c39 - c47 - c16 * c49) - c50) -
        c40 / c6 - c23 - c2 * c42 - c21 - c2 * (c42 - c22 - c2 * c32);
    const double gx200010 = c70 - c55 - c2 * c65 -
                            (-((c17 * c51) / c6 + c53 * c20) + c3 * c17) -
                            c2 * (c65 - c57 - c2 * c60);
    const double gx200001 = c91 - c75 - c2 * c85 -
                            (-((c17 * c71) / c6 + c73 * c20) + c4 * c17) -
                            c2 * (c85 - c77 - c2 * c80);
    const double gx020100 = c98 - c3 * c99;
    const double gx020010 =
        c59 * c95 + c60 / c6 - c53 * c97 - c64 / c6 - c3 * c95 - c3 * c100;
    const double gx020001 = c103 - c3 * c101 - c3 * c104;
    const double gx002100 = c111 - c4 * c112;
    const double gx002010 = c113 - c4 * c114;
    const double gx002001 =
        c79 * c108 + c80 / c6 - c73 * c110 - c84 / c6 - c4 * c108 - c4 * c115;
    const double gx110100 = c70 - c3 * c42 - c54 - c2 * c99;
    const double gx110010 = c98 - c92 - c2 * c100;
    const double gx110001 = c120 - c3 * c85 - c121 - c2 * c104;
    const double gx101100 = c91 - c4 * c42 - c74 - c2 * c112;
    const double gx101010 = c122 - c116 - c2 * c114;
    const double gx101001 = c111 - c105 - c2 * c115;
    const double gx011100 = c122 - c3 * c112;
    const double gx011010 = c103 - c4 * c95 - c3 * c114;
    const double gx011001 = c113 - c3 * c115;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx110100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx110010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += std::sqrt(3.0) * gx110001;
    gx[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx011100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx011010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += std::sqrt(3.0) * gx011001;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gx200100 - 0.5 * gx020100 + gx002100;
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        -0.5 * gx200010 - 0.5 * gx020010 + gx002010;
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        -0.5 * gx200001 - 0.5 * gx020001 + gx002001;
    gx[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx101100;
    gx[(Ai + 3) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx101010;
    gx[(Ai + 3) * matrix_size + Bi + 2] += std::sqrt(3.0) * gx101001;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gx200100 - std::sqrt(0.75) * gx020100;
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        std::sqrt(0.75) * gx200010 - std::sqrt(0.75) * gx020010;
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        std::sqrt(0.75) * gx200001 - std::sqrt(0.75) * gx020001;
    const double c123 = c3 * c5;
    const double c124 = ae * c53;
    const double c125 = -(((c1 * c123) / c6 + c10 * c124) * c28) / c6;
    const double c126 = -(((c10 * c123) / c6 + c18 * c124) * c28) / c6;
    const double c127 = c24 * c125 - c16 * c126;
    const double c128 = c125 / c33;
    const double c129 = -(((c18 * c123) / c6 + c38 * c124) * c28) / c6;
    const double c130 = c24 * c126 - c16 * c129;
    const double c131 = c126 / c33;
    const double c132 = c24 * c127 + c128 - c16 * c130 - c131;
    const double c133 = -(((c38 * c123) / c6 + c48 * c124) * c28) / c6;
    const double c134 = c129 / c33;
    const double c135 = c25 + c59 * c125 - c30 - c53 * c126;
    const double c136 = c30 + c59 * c126 - c37 - c53 * c129;
    const double c137 = c24 * c135 - c16 * c136;
    const double c138 = c37 + c59 * c129 - c47 - c53 * c133;
    const double c139 =
        c24 * c137 + c135 / c33 - c16 * (c24 * c136 - c16 * c138) - c136 / c33;
    const double c140 = c79 * c125 - c73 * c126;
    const double c141 = c79 * c126 - c73 * c129;
    const double c142 = c24 * c140 - c16 * c141;
    const double c143 = c140 / c33;
    const double c144 = c79 * c129 - c73 * c133;
    const double c145 = c141 / c33;
    const double c146 =
        c24 * c142 + c143 - c16 * (c24 * c141 - c16 * c144) - c145;
    const double c147 = c58 + c59 * c135 + c128 - c63 - c53 * c136 - c131;
    const double c148 = c63 + c59 * c136 + c131 - c68 - c53 * c138 - c134;
    const double c149 = c24 * c147 - c16 * c148 - c55 - c3 * c137;
    const double c150 = c137 - c22 - c3 * c127;
    const double c151 = c147 - c57 - c3 * c135;
    const double c152 = c78 + c59 * c140 - c83 - c53 * c141;
    const double c153 = c83 + c59 * c141 - c88 - c53 * c144;
    const double c154 = c118 + c59 * c152 + c143 - c119 - c53 * c153 - c145;
    const double c155 = c152 - c77 - c3 * c140;
    const double c156 = c79 * c140 + c128 - c73 * c141 - c131;
    const double c157 = c79 * c141 + c131 - c73 * c144 - c134;
    const double c158 = c24 * c156 - c16 * c157 - c4 * c142;
    const double c159 = c142 - c4 * c127;
    const double c160 = c107 + c59 * c156 - c109 - c53 * c157 - c4 * c152;
    const double c161 = c152 - c4 * c135;
    const double c162 = c156 - c4 * c140;
    const double c163 = c24 * c152 - c16 * c153;
    const double c164 = c163 - c4 * c137;
    const double gy200100 =
        c24 * c132 + c127 / c6 -
        c16 * (c24 * c130 + c131 - c16 * (c24 * c129 - c16 * c133) - c134) -
        c130 / c6 - c2 * c132 - c2 * (c132 - c2 * c127);
    const double gy200010 = c139 - c2 * c137 - c2 * (c137 - c2 * c135);
    const double gy200001 = c146 - c2 * c142 - c2 * (c142 - c2 * c140);
    const double gy020100 = c149 - c54 - c3 * c150;
    const double gy020010 = c94 + c59 * c147 + c135 / c6 - c96 - c53 * c148 -
                            c136 / c6 - c93 - c3 * c147 - c92 - c3 * c151;
    const double gy020001 = c154 - c117 - c3 * c152 - c121 - c3 * c155;
    const double gy002100 = c158 - c4 * c159;
    const double gy002010 = c160 - c4 * c161;
    const double gy002001 =
        c79 * c156 + c140 / c6 - c73 * c157 - c141 / c6 - c4 * c156 - c4 * c162;
    const double gy110100 = c139 - c23 - c3 * c132 - c2 * c150;
    const double gy110010 = c149 - c2 * c151;
    const double gy110001 = c163 - c75 - c3 * c142 - c2 * c155;
    const double gy101100 = c146 - c4 * c132 - c2 * c159;
    const double gy101010 = c164 - c2 * c161;
    const double gy101001 = c158 - c2 * c162;
    const double gy011100 = c164 - c74 - c3 * c159;
    const double gy011010 = c154 - c4 * c147 - c116 - c3 * c161;
    const double gy011001 = c160 - c105 - c3 * c162;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy110100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy110010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += std::sqrt(3.0) * gy110001;
    gy[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy011100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy011010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += std::sqrt(3.0) * gy011001;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gy200100 - 0.5 * gy020100 + gy002100;
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        -0.5 * gy200010 - 0.5 * gy020010 + gy002010;
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        -0.5 * gy200001 - 0.5 * gy020001 + gy002001;
    gy[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy101100;
    gy[(Ai + 3) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy101010;
    gy[(Ai + 3) * matrix_size + Bi + 2] += std::sqrt(3.0) * gy101001;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gy200100 - std::sqrt(0.75) * gy020100;
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        std::sqrt(0.75) * gy200010 - std::sqrt(0.75) * gy020010;
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        std::sqrt(0.75) * gy200001 - std::sqrt(0.75) * gy020001;
    const double c165 = c4 * c5;
    const double c166 = ae * c73;
    const double c167 = -(((c1 * c165) / c6 + c10 * c166) * c28) / c6;
    const double c168 = -(((c10 * c165) / c6 + c18 * c166) * c28) / c6;
    const double c169 = c24 * c167 - c16 * c168;
    const double c170 = c167 / c33;
    const double c171 = -(((c18 * c165) / c6 + c38 * c166) * c28) / c6;
    const double c172 = c24 * c168 - c16 * c171;
    const double c173 = c168 / c33;
    const double c174 = c24 * c169 + c170 - c16 * c172 - c173;
    const double c175 = -(((c38 * c165) / c6 + c48 * c166) * c28) / c6;
    const double c176 = c171 / c33;
    const double c177 = c59 * c167 - c53 * c168;
    const double c178 = c59 * c168 - c53 * c171;
    const double c179 = c24 * c177 - c16 * c178;
    const double c180 = c59 * c171 - c53 * c175;
    const double c181 =
        c24 * c179 + c177 / c33 - c16 * (c24 * c178 - c16 * c180) - c178 / c33;
    const double c182 = c25 + c79 * c167 - c30 - c73 * c168;
    const double c183 = c30 + c79 * c168 - c37 - c73 * c171;
    const double c184 = c24 * c182 - c16 * c183;
    const double c185 = c182 / c33;
    const double c186 = c37 + c79 * c171 - c47 - c73 * c175;
    const double c187 = c183 / c33;
    const double c188 =
        c24 * c184 + c185 - c16 * (c24 * c183 - c16 * c186) - c187;
    const double c189 = c59 * c177 + c170 - c53 * c178 - c173;
    const double c190 = c59 * c178 + c173 - c53 * c180 - c176;
    const double c191 = c24 * c189 - c16 * c190 - c3 * c179;
    const double c192 = c179 - c3 * c169;
    const double c193 = c189 - c3 * c177;
    const double c194 = c59 * c182 - c53 * c183;
    const double c195 = c59 * c183 - c53 * c186;
    const double c196 = c59 * c194 + c185 - c53 * c195 - c187;
    const double c197 = c194 - c3 * c182;
    const double c198 = c78 + c79 * c182 + c170 - c83 - c73 * c183 - c173;
    const double c199 = c83 + c79 * c183 + c173 - c88 - c73 * c186 - c176;
    const double c200 = c24 * c198 - c16 * c199 - c75 - c4 * c184;
    const double c201 = c184 - c22 - c4 * c169;
    const double c202 = c59 * c198 - c53 * c199 - c117 - c4 * c194;
    const double c203 = c194 - c57 - c4 * c177;
    const double c204 = c198 - c77 - c4 * c182;
    const double c205 = c24 * c194 - c16 * c195;
    const double c206 = c205 - c55 - c4 * c179;
    const double gz200100 =
        c24 * c174 + c169 / c6 -
        c16 * (c24 * c172 + c173 - c16 * (c24 * c171 - c16 * c175) - c176) -
        c172 / c6 - c2 * c174 - c2 * (c174 - c2 * c169);
    const double gz200010 = c181 - c2 * c179 - c2 * (c179 - c2 * c177);
    const double gz200001 = c188 - c2 * c184 - c2 * (c184 - c2 * c182);
    const double gz020100 = c191 - c3 * c192;
    const double gz020010 =
        c59 * c189 + c177 / c6 - c53 * c190 - c178 / c6 - c3 * c189 - c3 * c193;
    const double gz020001 = c196 - c3 * c194 - c3 * c197;
    const double gz002100 = c200 - c74 - c4 * c201;
    const double gz002010 = c202 - c116 - c4 * c203;
    const double gz002001 = c107 + c79 * c198 + c182 / c6 - c109 - c73 * c199 -
                            c183 / c6 - c106 - c4 * c198 - c105 - c4 * c204;
    const double gz110100 = c181 - c3 * c174 - c2 * c192;
    const double gz110010 = c191 - c2 * c193;
    const double gz110001 = c205 - c3 * c184 - c2 * c197;
    const double gz101100 = c188 - c23 - c4 * c174 - c2 * c201;
    const double gz101010 = c206 - c2 * c203;
    const double gz101001 = c200 - c2 * c204;
    const double gz011100 = c206 - c3 * c201;
    const double gz011010 = c196 - c93 - c4 * c189 - c3 * c203;
    const double gz011001 = c202 - c3 * c204;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz110100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz110010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += std::sqrt(3.0) * gz110001;
    gz[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz011100;
    gz[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz011010;
    gz[(Ai + 1) * matrix_size + Bi + 2] += std::sqrt(3.0) * gz011001;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gz200100 - 0.5 * gz020100 + gz002100;
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        -0.5 * gz200010 - 0.5 * gz020010 + gz002010;
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        -0.5 * gz200001 - 0.5 * gz020001 + gz002001;
    gz[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz101100;
    gz[(Ai + 3) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz101010;
    gz[(Ai + 3) * matrix_size + Bi + 2] += std::sqrt(3.0) * gz101001;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gz200100 - std::sqrt(0.75) * gz020100;
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        std::sqrt(0.75) * gz200010 - std::sqrt(0.75) * gz020010;
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        std::sqrt(0.75) * gz200001 - std::sqrt(0.75) * gz020001;
}
