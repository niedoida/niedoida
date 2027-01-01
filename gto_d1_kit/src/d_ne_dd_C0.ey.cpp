/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_22_3(double ae,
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
    const double c1 = ae + be;
    const double c2 = (ae * xA + be * xB) / c1;
    const double c3 = c2 - xB;
    const double c4 = bs[1];
    const double c5 = xA - xB;
    const double c6 = yA - yB;
    const double c7 = zA - zB;
    const double c8 = std::exp(
        -((std::pow(c5, 2) + std::pow(c6, 2) + std::pow(c7, 2)) * ae * be) /
        c1);
    const double c9 = Pi * c8;
    const double c10 = c2 - xC;
    const double c11 = 4. * c9 * c10;
    const double c12 = c4 * c11;
    const double c13 = c8 * 2. * Pi;
    const double c14 = (c4 * c13) / c1;
    const double c15 = bs[2];
    const double c16 = c15 * c11;
    const double c17 = c3 * c12 + c14 - c10 * c16;
    const double c18 = 2. * c1;
    const double c19 = c12 / c18;
    const double c20 = be * c5;
    const double c21 = (c15 * c13) / c1;
    const double c22 = -((c14 * c20) / c1 + c10 * c21);
    const double c23 = c22 + c5 * c14;
    const double c24 = bs[3];
    const double c25 = c24 * c11;
    const double c26 = c3 * c16 + c21 - c10 * c25;
    const double c27 = c16 / c18;
    const double c28 = c3 * c17 + c19 + c23 - c10 * c26 - c27;
    const double c29 = 2. * c1;
    const double c30 = (c14 - c21) / c29;
    const double c31 = (c24 * c13) / c1;
    const double c32 = -((c21 * c20) / c1 + c10 * c31);
    const double c33 = c30 - ((c22 * c20) / c1 + c10 * c32);
    const double c34 = c33 + c5 * c22;
    const double c35 = c34 + c5 * c23;
    const double c36 = c32 + c5 * c21;
    const double c37 = bs[4];
    const double c38 = c37 * c11;
    const double c39 = c3 * c25 + c31 - c10 * c38;
    const double c40 = c25 / c18;
    const double c41 = c3 * c26 + c27 + c36 - c10 * c39 - c40;
    const double c42 = c26 / c1;
    const double c43 = c3 * c28 + c17 / c1 + c35 - c10 * c41 - c42;
    const double c44 = (c21 - c31) / c29;
    const double c45 = (c37 * c13) / c1;
    const double c46 = -((c31 * c20) / c1 + c10 * c45);
    const double c47 = c44 - ((c32 * c20) / c1 + c10 * c46);
    const double c48 = c47 + c5 * c32 + c5 * c36;
    const double c49 = c46 + c5 * c31;
    const double c50 = bs[5];
    const double c51 = c50 * c11;
    const double c52 = c38 / c18;
    const double c53 = (ae * yA + be * yB) / c1;
    const double c54 = c53 - yB;
    const double c55 = c53 - yC;
    const double c56 = c54 * c12 - c55 * c16;
    const double c57 = c54 * c16 - c55 * c25;
    const double c58 = c54 * c56 + c19 - c55 * c57 - c27;
    const double c59 = be * c6;
    const double c60 = -((c14 * c59) / c1 + c55 * c21);
    const double c61 = -((c21 * c59) / c1 + c55 * c31);
    const double c62 = c30 - ((c60 * c59) / c1 + c55 * c61);
    const double c63 = c62 + c6 * c60;
    const double c64 = c60 + c6 * c14;
    const double c65 = c63 + c6 * c64;
    const double c66 = c54 * c25 - c55 * c38;
    const double c67 = c54 * c57 + c27 - c55 * c66 - c40;
    const double c68 = c3 * c58 + c65 - c10 * c67;
    const double c69 = (c23 - c36) / c29;
    const double c70 = -((c23 * c59) / c1 + c55 * c36);
    const double c71 = -((c36 * c59) / c1 + c55 * c49);
    const double c72 = c70 + c6 * c23;
    const double c73 = -((c31 * c59) / c1 + c55 * c45);
    const double c74 = c44 - ((c61 * c59) / c1 + c55 * c73);
    const double c75 = c61 + c6 * c21;
    const double c76 = c74 + c6 * c61 + c6 * c75;
    const double c77 = c54 * c38 - c55 * c51;
    const double c78 = c54 * c66 + c40 - c55 * c77 - c52;
    const double c79 = c3 * c68 + c58 / c18 + c69 -
                       ((c70 * c59) / c1 + c55 * c71) + c6 * c70 + c6 * c72 -
                       c10 * (c3 * c67 + c76 - c10 * c78) - c67 / c18;
    const double c80 = (ae * zA + be * zB) / c1;
    const double c81 = c80 - zB;
    const double c82 = c80 - zC;
    const double c83 = c81 * c12 - c82 * c16;
    const double c84 = c81 * c16 - c82 * c25;
    const double c85 = c81 * c83 + c19 - c82 * c84 - c27;
    const double c86 = be * c7;
    const double c87 = -((c14 * c86) / c1 + c82 * c21);
    const double c88 = -((c21 * c86) / c1 + c82 * c31);
    const double c89 = c30 - ((c87 * c86) / c1 + c82 * c88);
    const double c90 = c89 + c7 * c87;
    const double c91 = c87 + c7 * c14;
    const double c92 = c90 + c7 * c91;
    const double c93 = c81 * c25 - c82 * c38;
    const double c94 = c81 * c84 + c27 - c82 * c93 - c40;
    const double c95 = c3 * c85 + c92 - c10 * c94;
    const double c96 = c85 / c18;
    const double c97 = -((c23 * c86) / c1 + c82 * c36);
    const double c98 = -((c36 * c86) / c1 + c82 * c49);
    const double c99 = c97 + c7 * c23;
    const double c100 = -((c31 * c86) / c1 + c82 * c45);
    const double c101 = c44 - ((c88 * c86) / c1 + c82 * c100);
    const double c102 = c88 + c7 * c21;
    const double c103 = c101 + c7 * c88 + c7 * c102;
    const double c104 = c81 * c38 - c82 * c51;
    const double c105 = c81 * c93 + c40 - c82 * c104 - c52;
    const double c106 = c94 / c18;
    const double c107 = c3 * c95 + c96 + c69 - ((c97 * c86) / c1 + c82 * c98) +
                        c7 * c97 + c7 * c99 -
                        c10 * (c3 * c94 + c103 - c10 * c105) - c106;
    const double c108 = c3 * c56 + c64 - c10 * c57;
    const double c109 = c3 * c57 + c75 - c10 * c66;
    const double c110 = c57 / c18;
    const double c111 = c3 * c108 + c56 / c18 + c72 - c10 * c109 - c110;
    const double c112 = c71 + c6 * c36;
    const double c113 = c73 + c6 * c31;
    const double c114 =
        c3 * c111 + c108 / c1 + -((c35 * c59) / c1 + c55 * c48) + c6 * c35 -
        c10 * (c3 * c109 + c110 + c112 - c10 * (c3 * c66 + c113 - c10 * c77) -
               c66 / c18) -
        c109 / c1;
    const double c115 = c3 * c83 + c91 - c10 * c84;
    const double c116 = c83 / c18;
    const double c117 = c3 * c84 + c102 - c10 * c93;
    const double c118 = c84 / c18;
    const double c119 = c3 * c115 + c116 + c99 - c10 * c117 - c118;
    const double c120 = c100 + c7 * c31;
    const double c121 = c93 / c18;
    const double c122 = c3 * c119 + c115 / c1 +
                        -((c35 * c86) / c1 + c82 * c48) + c7 * c35 -
                        c10 * (c3 * c117 + c118 + c98 + c7 * c36 -
                               c10 * (c3 * c93 + c120 - c10 * c104) - c121) -
                        c117 / c1;
    const double c123 = c54 * c83 - c55 * c84;
    const double c124 = -((c64 * c86) / c1 + c82 * c75);
    const double c125 = c124 + c7 * c64;
    const double c126 = c54 * c84 - c55 * c93;
    const double c127 = c3 * c123 + c125 - c10 * c126;
    const double c128 = -((c75 * c86) / c1 + c82 * c113);
    const double c129 = c128 + c7 * c75;
    const double c130 = c54 * c93 - c55 * c104;
    const double c131 = c3 * c127 + c123 / c18 +
                        -((c72 * c86) / c1 + c82 * c112) + c7 * c72 -
                        c10 * (c3 * c126 + c129 - c10 * c130) - c126 / c18;
    const double c132 = c79 - c6 * c111;
    const double c133 = c111 - c6 * c28;
    const double c134 = c57 / c1;
    const double c135 = c54 * c58 + c56 / c1 - c55 * c67 - c134;
    const double c136 = c54 * c67 + c134 - c55 * c78 - c66 / c1;
    const double c137 = c135 - c6 * c58;
    const double c138 = c54 * c85 - c55 * c94;
    const double c139 = c54 * c94 - c55 * c105;
    const double c140 = c54 * c138 + c96 - c55 * c139 - c106;
    const double c141 = c138 - c6 * c85;
    const double c142 = (2. * (c60 - c61)) / c29 -
                        ((c62 * c59) / c1 + c55 * c74) + c6 * c62 + c6 * c63 +
                        c6 * c65;
    const double c143 = c3 * c135 + c142 - c10 * c136 - c6 * c68;
    const double c144 = c68 - c6 * c108;
    const double c145 = c54 * c123 + c116 - c55 * c126 - c118;
    const double c146 = -((c65 * c86) / c1 + c82 * c76) + c7 * c65;
    const double c147 = c54 * c126 + c118 - c55 * c130 - c121;
    const double c148 = c3 * c145 + c146 - c10 * c147;
    const double c149 = c148 - c6 * c127;
    const double c150 = c127 - c6 * c115;
    const double c151 = c54 * c145 + c123 / c1 - c55 * c147 - c126 / c1;
    const double c152 = c145 - c6 * c123;
    const double c153 = c107 - c7 * c119;
    const double c154 = c119 - c7 * c28;
    const double c155 = c140 - c7 * c145;
    const double c156 = c145 - c7 * c58;
    const double c157 = c84 / c1;
    const double c158 = c81 * c85 + c83 / c1 - c82 * c94 - c157;
    const double c159 = c81 * c94 + c157 - c82 * c105 - c93 / c1;
    const double c160 = c158 - c7 * c85;
    const double c161 = (c64 - c75) / c29 - ((c124 * c86) / c1 + c82 * c128) +
                        c7 * c124 + c7 * c125;
    const double c162 = c3 * c138 + c161 - c10 * c139;
    const double c163 = c162 - c7 * c127;
    const double c164 = c127 - c7 * c108;
    const double c165 = (2. * (c87 - c88)) / c29 -
                        ((c89 * c86) / c1 + c82 * c101) + c7 * c89 + c7 * c90 +
                        c7 * c92;
    const double c166 = c3 * c158 + c165 - c10 * c159 - c7 * c95;
    const double c167 = c95 - c7 * c115;
    const double c168 = c54 * c158 - c55 * c159 - c7 * c138;
    const double c169 = c138 - c7 * c123;
    const double c170 = c148 - c7 * c68;
    const double c171 = c131 - c7 * c111;
    const double gx200200 =
        c3 * c43 + (3. * c28) / c18 + (2. * (c22 - c32)) / c29 -
        ((c33 * c20) / c1 + c10 * c47) + c5 * c33 + c5 * c34 + c5 * c35 -
        c10 * (c3 * c41 + c42 + c48 -
               c10 * (c3 * c39 + c40 + c49 -
                      c10 * (c3 * c38 + c45 - c10 * c51) - c52) -
               c39 / c1) -
        (3. * c41) / c18 - c5 * c43 - c5 * (c43 - c5 * c28);
    const double gx200020 = c79 - c5 * c68 - c5 * (c68 - c5 * c58);
    const double gx200002 = c107 - c5 * c95 - c5 * (c95 - c5 * c85);
    const double gx200110 = c114 - c5 * c111 - c5 * (c111 - c5 * c108);
    const double gx200101 = c122 - c5 * c119 - c5 * (c119 - c5 * c115);
    const double gx200011 = c131 - c5 * c127 - c5 * (c127 - c5 * c123);
    const double gx020200 = c132 - c6 * c133;
    const double gx020020 = c54 * c135 + (3. * c58) / c18 - c55 * c136 -
                            (3. * c67) / c18 - c6 * c135 - c6 * c137;
    const double gx020002 = c140 - c6 * c138 - c6 * c141;
    const double gx020110 = c143 - c6 * c144;
    const double gx020101 = c149 - c6 * c150;
    const double gx020011 = c151 - c6 * c145 - c6 * c152;
    const double gx002200 = c153 - c7 * c154;
    const double gx002020 = c155 - c7 * c156;
    const double gx002002 = c81 * c158 + (3. * c85) / c18 - c82 * c159 -
                            (3. * c94) / c18 - c7 * c158 - c7 * c160;
    const double gx002110 = c163 - c7 * c164;
    const double gx002101 = c166 - c7 * c167;
    const double gx002011 = c168 - c7 * c169;
    const double gx110200 = c114 - c6 * c43 - c5 * c133;
    const double gx110020 = c143 - c5 * c137;
    const double gx110002 = c162 - c6 * c95 - c5 * c141;
    const double gx110110 = c132 - c5 * c144;
    const double gx110101 = c131 - c6 * c119 - c5 * c150;
    const double gx110011 = c149 - c5 * c152;
    const double gx101200 = c122 - c7 * c43 - c5 * c154;
    const double gx101020 = c170 - c5 * c156;
    const double gx101002 = c166 - c5 * c160;
    const double gx101110 = c171 - c5 * c164;
    const double gx101101 = c153 - c5 * c167;
    const double gx101011 = c163 - c5 * c169;
    const double gx011200 = c171 - c6 * c154;
    const double gx011020 = c151 - c7 * c135 - c6 * c156;
    const double gx011002 = c168 - c6 * c160;
    const double gx011110 = c170 - c6 * c164;
    const double gx011101 = c163 - c6 * c167;
    const double gx011011 = c155 - c6 * c169;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(9.) * gx110110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(9.) * gx110011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        std::sqrt(3.0) * gx110002 -
        (std::sqrt(0.75) * gx110020 + std::sqrt(0.75) * gx110200);
    gx[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(9.) * gx110101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(2.25) * gx110200 - std::sqrt(2.25) * gx110020;
    gx[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(9.) * gx011110;
    gx[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(9.) * gx011011;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        std::sqrt(3.0) * gx011002 -
        (std::sqrt(0.75) * gx011020 + std::sqrt(0.75) * gx011200);
    gx[(Ai + 1) * matrix_size + Bi + 3] += std::sqrt(9.) * gx011101;
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        std::sqrt(2.25) * gx011200 - std::sqrt(2.25) * gx011020;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        std::sqrt(3.0) * gx002110 -
        (std::sqrt(0.75) * gx020110 + std::sqrt(0.75) * gx200110);
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        std::sqrt(3.0) * gx002011 -
        (std::sqrt(0.75) * gx020011 + std::sqrt(0.75) * gx200011);
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        0.25 * gx200200 + 0.25 * gx200020 - 0.5 * gx200002 + 0.25 * gx020200 +
        0.25 * gx020020 - 0.5 * gx020002 - 0.5 * gx002200 - 0.5 * gx002020 +
        gx002002;
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        std::sqrt(3.0) * gx002101 -
        (std::sqrt(0.75) * gx020101 + std::sqrt(0.75) * gx200101);
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        std::sqrt(0.1875) * gx200020 - std::sqrt(0.1875) * gx200200 -
        std::sqrt(0.1875) * gx020200 + std::sqrt(0.1875) * gx020020 +
        std::sqrt(0.75) * gx002200 - std::sqrt(0.75) * gx002020;
    gx[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(9.) * gx101110;
    gx[(Ai + 3) * matrix_size + Bi + 1] += std::sqrt(9.) * gx101011;
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        std::sqrt(3.0) * gx101002 -
        (std::sqrt(0.75) * gx101020 + std::sqrt(0.75) * gx101200);
    gx[(Ai + 3) * matrix_size + Bi + 3] += std::sqrt(9.) * gx101101;
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        std::sqrt(2.25) * gx101200 - std::sqrt(2.25) * gx101020;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(2.25) * gx200110 - std::sqrt(2.25) * gx020110;
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        std::sqrt(2.25) * gx200011 - std::sqrt(2.25) * gx020011;
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        std::sqrt(0.75) * gx200002 -
        (std::sqrt(0.1875) * gx200020 + std::sqrt(0.1875) * gx200200) +
        std::sqrt(0.1875) * gx020200 + std::sqrt(0.1875) * gx020020 -
        std::sqrt(0.75) * gx020002;
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        std::sqrt(2.25) * gx200101 - std::sqrt(2.25) * gx020101;
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        std::sqrt(0.5625) * gx200200 - std::sqrt(0.5625) * gx200020 -
        std::sqrt(0.5625) * gx020200 + std::sqrt(0.5625) * gx020020;
    const double c172 = 4. * c9 * c55;
    const double c173 = c4 * c172;
    const double c174 = c15 * c172;
    const double c175 = c3 * c173 - c10 * c174;
    const double c176 = c173 / c18;
    const double c177 = c24 * c172;
    const double c178 = c3 * c174 - c10 * c177;
    const double c179 = c174 / c18;
    const double c180 = c3 * c175 + c176 - c10 * c178 - c179;
    const double c181 = c37 * c172;
    const double c182 = c3 * c177 - c10 * c181;
    const double c183 = c177 / c18;
    const double c184 = c3 * c178 + c179 - c10 * c182 - c183;
    const double c185 = c178 / c1;
    const double c186 = c3 * c180 + c175 / c1 - c10 * c184 - c185;
    const double c187 = c50 * c172;
    const double c188 = c181 / c18;
    const double c189 = c54 * c173 + c14 - c55 * c174;
    const double c190 = c54 * c174 + c21 - c55 * c177;
    const double c191 = c54 * c189 + c176 + c64 - c55 * c190 - c179;
    const double c192 = c54 * c177 + c31 - c55 * c181;
    const double c193 = c54 * c190 + c179 + c75 - c55 * c192 - c183;
    const double c194 = c3 * c191 - c10 * c193;
    const double c195 = c54 * c181 + c45 - c55 * c187;
    const double c196 = c54 * c192 + c183 + c113 - c55 * c195 - c188;
    const double c197 =
        c3 * c194 + c191 / c18 - c10 * (c3 * c193 - c10 * c196) - c193 / c18;
    const double c198 = c81 * c173 - c82 * c174;
    const double c199 = c81 * c174 - c82 * c177;
    const double c200 = c81 * c198 + c176 - c82 * c199 - c179;
    const double c201 = c81 * c177 - c82 * c181;
    const double c202 = c81 * c199 + c179 - c82 * c201 - c183;
    const double c203 = c3 * c200 - c10 * c202;
    const double c204 = c200 / c18;
    const double c205 = c81 * c181 - c82 * c187;
    const double c206 = c81 * c201 + c183 - c82 * c205 - c188;
    const double c207 = c202 / c18;
    const double c208 =
        c3 * c203 + c204 - c10 * (c3 * c202 - c10 * c206) - c207;
    const double c209 = c3 * c189 - c10 * c190;
    const double c210 = c3 * c190 - c10 * c192;
    const double c211 = c190 / c18;
    const double c212 = c3 * c209 + c189 / c18 - c10 * c210 - c211;
    const double c213 =
        c3 * c212 + c209 / c1 -
        c10 * (c3 * c210 + c211 - c10 * (c3 * c192 - c10 * c195) - c192 / c18) -
        c210 / c1;
    const double c214 = c3 * c198 - c10 * c199;
    const double c215 = c198 / c18;
    const double c216 = c3 * c199 - c10 * c201;
    const double c217 = c199 / c18;
    const double c218 = c3 * c214 + c215 - c10 * c216 - c217;
    const double c219 = c201 / c18;
    const double c220 =
        c3 * c218 + c214 / c1 -
        c10 * (c3 * c216 + c217 - c10 * (c3 * c201 - c10 * c205) - c219) -
        c216 / c1;
    const double c221 = c54 * c198 + c91 - c55 * c199;
    const double c222 = c54 * c199 + c102 - c55 * c201;
    const double c223 = c3 * c221 - c10 * c222;
    const double c224 = c54 * c201 + c120 - c55 * c205;
    const double c225 =
        c3 * c223 + c221 / c18 - c10 * (c3 * c222 - c10 * c224) - c222 / c18;
    const double c226 = c197 - c6 * c212;
    const double c227 = c212 - c6 * c180;
    const double c228 = c190 / c1;
    const double c229 = c54 * c191 + c189 / c1 + c65 - c55 * c193 - c228;
    const double c230 = c54 * c193 + c228 + c76 - c55 * c196 - c192 / c1;
    const double c231 = c229 - c6 * c191;
    const double c232 = c54 * c200 + c92 - c55 * c202;
    const double c233 = c54 * c202 + c103 - c55 * c206;
    const double c234 = c54 * c232 + c204 + c161 - c55 * c233 - c207;
    const double c235 = c232 - c6 * c200;
    const double c236 = c3 * c229 - c10 * c230 - c6 * c194;
    const double c237 = c194 - c6 * c209;
    const double c238 = c54 * c221 + c215 + c125 - c55 * c222 - c217;
    const double c239 = c54 * c222 + c217 + c129 - c55 * c224 - c219;
    const double c240 = c3 * c238 - c10 * c239;
    const double c241 = c240 - c6 * c223;
    const double c242 = c223 - c6 * c214;
    const double c243 = c54 * c238 + c221 / c1 + c146 - c55 * c239 - c222 / c1;
    const double c244 = c238 - c6 * c221;
    const double c245 = c208 - c7 * c218;
    const double c246 = c218 - c7 * c180;
    const double c247 = c234 - c7 * c238;
    const double c248 = c238 - c7 * c191;
    const double c249 = c199 / c1;
    const double c250 = c81 * c200 + c198 / c1 - c82 * c202 - c249;
    const double c251 = c81 * c202 + c249 - c82 * c206 - c201 / c1;
    const double c252 = c250 - c7 * c200;
    const double c253 = c3 * c232 - c10 * c233;
    const double c254 = c253 - c7 * c223;
    const double c255 = c223 - c7 * c209;
    const double c256 = c3 * c250 - c10 * c251 - c7 * c203;
    const double c257 = c203 - c7 * c214;
    const double c258 = c54 * c250 + c165 - c55 * c251 - c7 * c232;
    const double c259 = c232 - c7 * c221;
    const double c260 = c240 - c7 * c194;
    const double c261 = c225 - c7 * c212;
    const double gy200200 =
        c3 * c186 + (3. * c180) / c18 -
        c10 *
            (c3 * c184 + c185 -
             c10 * (c3 * c182 + c183 - c10 * (c3 * c181 - c10 * c187) - c188) -
             c182 / c1) -
        (3. * c184) / c18 - c5 * c186 - c5 * (c186 - c5 * c180);
    const double gy200020 = c197 - c5 * c194 - c5 * (c194 - c5 * c191);
    const double gy200002 = c208 - c5 * c203 - c5 * (c203 - c5 * c200);
    const double gy200110 = c213 - c5 * c212 - c5 * (c212 - c5 * c209);
    const double gy200101 = c220 - c5 * c218 - c5 * (c218 - c5 * c214);
    const double gy200011 = c225 - c5 * c223 - c5 * (c223 - c5 * c221);
    const double gy020200 = c226 - c6 * c227;
    const double gy020020 = c54 * c229 + (3. * c191) / c18 + c142 - c55 * c230 -
                            (3. * c193) / c18 - c6 * c229 - c6 * c231;
    const double gy020002 = c234 - c6 * c232 - c6 * c235;
    const double gy020110 = c236 - c6 * c237;
    const double gy020101 = c241 - c6 * c242;
    const double gy020011 = c243 - c6 * c238 - c6 * c244;
    const double gy002200 = c245 - c7 * c246;
    const double gy002020 = c247 - c7 * c248;
    const double gy002002 = c81 * c250 + (3. * c200) / c18 - c82 * c251 -
                            (3. * c202) / c18 - c7 * c250 - c7 * c252;
    const double gy002110 = c254 - c7 * c255;
    const double gy002101 = c256 - c7 * c257;
    const double gy002011 = c258 - c7 * c259;
    const double gy110200 = c213 - c6 * c186 - c5 * c227;
    const double gy110020 = c236 - c5 * c231;
    const double gy110002 = c253 - c6 * c203 - c5 * c235;
    const double gy110110 = c226 - c5 * c237;
    const double gy110101 = c225 - c6 * c218 - c5 * c242;
    const double gy110011 = c241 - c5 * c244;
    const double gy101200 = c220 - c7 * c186 - c5 * c246;
    const double gy101020 = c260 - c5 * c248;
    const double gy101002 = c256 - c5 * c252;
    const double gy101110 = c261 - c5 * c255;
    const double gy101101 = c245 - c5 * c257;
    const double gy101011 = c254 - c5 * c259;
    const double gy011200 = c261 - c6 * c246;
    const double gy011020 = c243 - c7 * c229 - c6 * c248;
    const double gy011002 = c258 - c6 * c252;
    const double gy011110 = c260 - c6 * c255;
    const double gy011101 = c254 - c6 * c257;
    const double gy011011 = c247 - c6 * c259;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(9.) * gy110110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(9.) * gy110011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        std::sqrt(3.0) * gy110002 -
        (std::sqrt(0.75) * gy110020 + std::sqrt(0.75) * gy110200);
    gy[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(9.) * gy110101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(2.25) * gy110200 - std::sqrt(2.25) * gy110020;
    gy[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(9.) * gy011110;
    gy[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(9.) * gy011011;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        std::sqrt(3.0) * gy011002 -
        (std::sqrt(0.75) * gy011020 + std::sqrt(0.75) * gy011200);
    gy[(Ai + 1) * matrix_size + Bi + 3] += std::sqrt(9.) * gy011101;
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        std::sqrt(2.25) * gy011200 - std::sqrt(2.25) * gy011020;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        std::sqrt(3.0) * gy002110 -
        (std::sqrt(0.75) * gy020110 + std::sqrt(0.75) * gy200110);
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        std::sqrt(3.0) * gy002011 -
        (std::sqrt(0.75) * gy020011 + std::sqrt(0.75) * gy200011);
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        0.25 * gy200200 + 0.25 * gy200020 - 0.5 * gy200002 + 0.25 * gy020200 +
        0.25 * gy020020 - 0.5 * gy020002 - 0.5 * gy002200 - 0.5 * gy002020 +
        gy002002;
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        std::sqrt(3.0) * gy002101 -
        (std::sqrt(0.75) * gy020101 + std::sqrt(0.75) * gy200101);
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        std::sqrt(0.1875) * gy200020 - std::sqrt(0.1875) * gy200200 -
        std::sqrt(0.1875) * gy020200 + std::sqrt(0.1875) * gy020020 +
        std::sqrt(0.75) * gy002200 - std::sqrt(0.75) * gy002020;
    gy[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(9.) * gy101110;
    gy[(Ai + 3) * matrix_size + Bi + 1] += std::sqrt(9.) * gy101011;
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        std::sqrt(3.0) * gy101002 -
        (std::sqrt(0.75) * gy101020 + std::sqrt(0.75) * gy101200);
    gy[(Ai + 3) * matrix_size + Bi + 3] += std::sqrt(9.) * gy101101;
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        std::sqrt(2.25) * gy101200 - std::sqrt(2.25) * gy101020;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(2.25) * gy200110 - std::sqrt(2.25) * gy020110;
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        std::sqrt(2.25) * gy200011 - std::sqrt(2.25) * gy020011;
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        std::sqrt(0.75) * gy200002 -
        (std::sqrt(0.1875) * gy200020 + std::sqrt(0.1875) * gy200200) +
        std::sqrt(0.1875) * gy020200 + std::sqrt(0.1875) * gy020020 -
        std::sqrt(0.75) * gy020002;
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        std::sqrt(2.25) * gy200101 - std::sqrt(2.25) * gy020101;
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        std::sqrt(0.5625) * gy200200 - std::sqrt(0.5625) * gy200020 -
        std::sqrt(0.5625) * gy020200 + std::sqrt(0.5625) * gy020020;
    const double c262 = 4. * c9 * c82;
    const double c263 = c4 * c262;
    const double c264 = c15 * c262;
    const double c265 = c3 * c263 - c10 * c264;
    const double c266 = c263 / c18;
    const double c267 = c24 * c262;
    const double c268 = c3 * c264 - c10 * c267;
    const double c269 = c264 / c18;
    const double c270 = c3 * c265 + c266 - c10 * c268 - c269;
    const double c271 = c37 * c262;
    const double c272 = c3 * c267 - c10 * c271;
    const double c273 = c267 / c18;
    const double c274 = c3 * c268 + c269 - c10 * c272 - c273;
    const double c275 = c268 / c1;
    const double c276 = c3 * c270 + c265 / c1 - c10 * c274 - c275;
    const double c277 = c50 * c262;
    const double c278 = c271 / c18;
    const double c279 = c54 * c263 - c55 * c264;
    const double c280 = c54 * c264 - c55 * c267;
    const double c281 = c54 * c279 + c266 - c55 * c280 - c269;
    const double c282 = c54 * c267 - c55 * c271;
    const double c283 = c54 * c280 + c269 - c55 * c282 - c273;
    const double c284 = c3 * c281 - c10 * c283;
    const double c285 = c54 * c271 - c55 * c277;
    const double c286 = c54 * c282 + c273 - c55 * c285 - c278;
    const double c287 =
        c3 * c284 + c281 / c18 - c10 * (c3 * c283 - c10 * c286) - c283 / c18;
    const double c288 = c81 * c263 + c14 - c82 * c264;
    const double c289 = c81 * c264 + c21 - c82 * c267;
    const double c290 = c81 * c288 + c266 + c91 - c82 * c289 - c269;
    const double c291 = c81 * c267 + c31 - c82 * c271;
    const double c292 = c81 * c289 + c269 + c102 - c82 * c291 - c273;
    const double c293 = c3 * c290 - c10 * c292;
    const double c294 = c290 / c18;
    const double c295 = c81 * c271 + c45 - c82 * c277;
    const double c296 = c81 * c291 + c273 + c120 - c82 * c295 - c278;
    const double c297 = c292 / c18;
    const double c298 =
        c3 * c293 + c294 - c10 * (c3 * c292 - c10 * c296) - c297;
    const double c299 = c3 * c279 - c10 * c280;
    const double c300 = c3 * c280 - c10 * c282;
    const double c301 = c280 / c18;
    const double c302 = c3 * c299 + c279 / c18 - c10 * c300 - c301;
    const double c303 =
        c3 * c302 + c299 / c1 -
        c10 * (c3 * c300 + c301 - c10 * (c3 * c282 - c10 * c285) - c282 / c18) -
        c300 / c1;
    const double c304 = c3 * c288 - c10 * c289;
    const double c305 = c288 / c18;
    const double c306 = c3 * c289 - c10 * c291;
    const double c307 = c289 / c18;
    const double c308 = c3 * c304 + c305 - c10 * c306 - c307;
    const double c309 = c291 / c18;
    const double c310 =
        c3 * c308 + c304 / c1 -
        c10 * (c3 * c306 + c307 - c10 * (c3 * c291 - c10 * c295) - c309) -
        c306 / c1;
    const double c311 = c54 * c288 - c55 * c289;
    const double c312 = c54 * c289 - c55 * c291;
    const double c313 = c3 * c311 - c10 * c312;
    const double c314 = c54 * c291 - c55 * c295;
    const double c315 =
        c3 * c313 + c311 / c18 - c10 * (c3 * c312 - c10 * c314) - c312 / c18;
    const double c316 = c287 - c6 * c302;
    const double c317 = c302 - c6 * c270;
    const double c318 = c280 / c1;
    const double c319 = c54 * c281 + c279 / c1 - c55 * c283 - c318;
    const double c320 = c54 * c283 + c318 - c55 * c286 - c282 / c1;
    const double c321 = c319 - c6 * c281;
    const double c322 = c54 * c290 - c55 * c292;
    const double c323 = c54 * c292 - c55 * c296;
    const double c324 = c54 * c322 + c294 - c55 * c323 - c297;
    const double c325 = c322 - c6 * c290;
    const double c326 = c3 * c319 - c10 * c320 - c6 * c284;
    const double c327 = c284 - c6 * c299;
    const double c328 = c54 * c311 + c305 - c55 * c312 - c307;
    const double c329 = c54 * c312 + c307 - c55 * c314 - c309;
    const double c330 = c3 * c328 - c10 * c329;
    const double c331 = c330 - c6 * c313;
    const double c332 = c313 - c6 * c304;
    const double c333 = c54 * c328 + c311 / c1 - c55 * c329 - c312 / c1;
    const double c334 = c328 - c6 * c311;
    const double c335 = c298 - c7 * c308;
    const double c336 = c308 - c7 * c270;
    const double c337 = c324 - c7 * c328;
    const double c338 = c328 - c7 * c281;
    const double c339 = c289 / c1;
    const double c340 = c81 * c290 + c288 / c1 + c92 - c82 * c292 - c339;
    const double c341 = c81 * c292 + c339 + c103 - c82 * c296 - c291 / c1;
    const double c342 = c340 - c7 * c290;
    const double c343 = c3 * c322 - c10 * c323;
    const double c344 = c343 - c7 * c313;
    const double c345 = c313 - c7 * c299;
    const double c346 = c3 * c340 - c10 * c341 - c7 * c293;
    const double c347 = c293 - c7 * c304;
    const double c348 = c54 * c340 - c55 * c341 - c7 * c322;
    const double c349 = c322 - c7 * c311;
    const double c350 = c330 - c7 * c284;
    const double c351 = c315 - c7 * c302;
    const double gz200200 =
        c3 * c276 + (3. * c270) / c18 -
        c10 *
            (c3 * c274 + c275 -
             c10 * (c3 * c272 + c273 - c10 * (c3 * c271 - c10 * c277) - c278) -
             c272 / c1) -
        (3. * c274) / c18 - c5 * c276 - c5 * (c276 - c5 * c270);
    const double gz200020 = c287 - c5 * c284 - c5 * (c284 - c5 * c281);
    const double gz200002 = c298 - c5 * c293 - c5 * (c293 - c5 * c290);
    const double gz200110 = c303 - c5 * c302 - c5 * (c302 - c5 * c299);
    const double gz200101 = c310 - c5 * c308 - c5 * (c308 - c5 * c304);
    const double gz200011 = c315 - c5 * c313 - c5 * (c313 - c5 * c311);
    const double gz020200 = c316 - c6 * c317;
    const double gz020020 = c54 * c319 + (3. * c281) / c18 - c55 * c320 -
                            (3. * c283) / c18 - c6 * c319 - c6 * c321;
    const double gz020002 = c324 - c6 * c322 - c6 * c325;
    const double gz020110 = c326 - c6 * c327;
    const double gz020101 = c331 - c6 * c332;
    const double gz020011 = c333 - c6 * c328 - c6 * c334;
    const double gz002200 = c335 - c7 * c336;
    const double gz002020 = c337 - c7 * c338;
    const double gz002002 = c81 * c340 + (3. * c290) / c18 + c165 - c82 * c341 -
                            (3. * c292) / c18 - c7 * c340 - c7 * c342;
    const double gz002110 = c344 - c7 * c345;
    const double gz002101 = c346 - c7 * c347;
    const double gz002011 = c348 - c7 * c349;
    const double gz110200 = c303 - c6 * c276 - c5 * c317;
    const double gz110020 = c326 - c5 * c321;
    const double gz110002 = c343 - c6 * c293 - c5 * c325;
    const double gz110110 = c316 - c5 * c327;
    const double gz110101 = c315 - c6 * c308 - c5 * c332;
    const double gz110011 = c331 - c5 * c334;
    const double gz101200 = c310 - c7 * c276 - c5 * c336;
    const double gz101020 = c350 - c5 * c338;
    const double gz101002 = c346 - c5 * c342;
    const double gz101110 = c351 - c5 * c345;
    const double gz101101 = c335 - c5 * c347;
    const double gz101011 = c344 - c5 * c349;
    const double gz011200 = c351 - c6 * c336;
    const double gz011020 = c333 - c7 * c319 - c6 * c338;
    const double gz011002 = c348 - c6 * c342;
    const double gz011110 = c350 - c6 * c345;
    const double gz011101 = c344 - c6 * c347;
    const double gz011011 = c337 - c6 * c349;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(9.) * gz110110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(9.) * gz110011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        std::sqrt(3.0) * gz110002 -
        (std::sqrt(0.75) * gz110020 + std::sqrt(0.75) * gz110200);
    gz[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(9.) * gz110101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(2.25) * gz110200 - std::sqrt(2.25) * gz110020;
    gz[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(9.) * gz011110;
    gz[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(9.) * gz011011;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        std::sqrt(3.0) * gz011002 -
        (std::sqrt(0.75) * gz011020 + std::sqrt(0.75) * gz011200);
    gz[(Ai + 1) * matrix_size + Bi + 3] += std::sqrt(9.) * gz011101;
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        std::sqrt(2.25) * gz011200 - std::sqrt(2.25) * gz011020;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        std::sqrt(3.0) * gz002110 -
        (std::sqrt(0.75) * gz020110 + std::sqrt(0.75) * gz200110);
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        std::sqrt(3.0) * gz002011 -
        (std::sqrt(0.75) * gz020011 + std::sqrt(0.75) * gz200011);
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        0.25 * gz200200 + 0.25 * gz200020 - 0.5 * gz200002 + 0.25 * gz020200 +
        0.25 * gz020020 - 0.5 * gz020002 - 0.5 * gz002200 - 0.5 * gz002020 +
        gz002002;
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        std::sqrt(3.0) * gz002101 -
        (std::sqrt(0.75) * gz020101 + std::sqrt(0.75) * gz200101);
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        std::sqrt(0.1875) * gz200020 - std::sqrt(0.1875) * gz200200 -
        std::sqrt(0.1875) * gz020200 + std::sqrt(0.1875) * gz020020 +
        std::sqrt(0.75) * gz002200 - std::sqrt(0.75) * gz002020;
    gz[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(9.) * gz101110;
    gz[(Ai + 3) * matrix_size + Bi + 1] += std::sqrt(9.) * gz101011;
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        std::sqrt(3.0) * gz101002 -
        (std::sqrt(0.75) * gz101020 + std::sqrt(0.75) * gz101200);
    gz[(Ai + 3) * matrix_size + Bi + 3] += std::sqrt(9.) * gz101101;
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        std::sqrt(2.25) * gz101200 - std::sqrt(2.25) * gz101020;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(2.25) * gz200110 - std::sqrt(2.25) * gz020110;
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        std::sqrt(2.25) * gz200011 - std::sqrt(2.25) * gz020011;
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        std::sqrt(0.75) * gz200002 -
        (std::sqrt(0.1875) * gz200020 + std::sqrt(0.1875) * gz200200) +
        std::sqrt(0.1875) * gz020200 + std::sqrt(0.1875) * gz020020 -
        std::sqrt(0.75) * gz020002;
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        std::sqrt(2.25) * gz200101 - std::sqrt(2.25) * gz020101;
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        std::sqrt(0.5625) * gz200200 - std::sqrt(0.5625) * gz200020 -
        std::sqrt(0.5625) * gz020200 + std::sqrt(0.5625) * gz020020;
}
