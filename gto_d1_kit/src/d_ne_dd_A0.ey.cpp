/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_22_1(double ae,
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
    const double c10 = be * c2;
    const double c11 = (ae * xA + be * xB) / c6;
    const double c12 = c11 - xC;
    const double c13 = bs[1];
    const double c14 = (c13 * c8) / c6;
    const double c15 = -((c9 * c10) / c6 + c12 * c14);
    const double c16 = bs[2];
    const double c17 = (c16 * c8) / c6;
    const double c18 = -((c14 * c10) / c6 + c12 * c17);
    const double c19 = c15 - c18;
    const double c20 = 2. * c6;
    const double c21 = (c9 - c14) / c20;
    const double c22 = c21 - ((c15 * c10) / c6 + c12 * c18);
    const double c23 = (c14 - c17) / c20;
    const double c24 = bs[3];
    const double c25 = (c24 * c8) / c6;
    const double c26 = -((c17 * c10) / c6 + c12 * c25);
    const double c27 = c23 - ((c18 * c10) / c6 + c12 * c26);
    const double c28 = c22 + c2 * c15;
    const double c29 =
        (2. * c19) / c20 - ((c22 * c10) / c6 + c12 * c27) + c2 * c22 + c2 * c28;
    const double c30 = c15 + c2 * c9;
    const double c31 = c28 + c2 * c30;
    const double c32 = c29 + c2 * c31;
    const double c33 = c11 - xB;
    const double c34 = (c9 * ae) / c6;
    const double c35 = c2 * c5;
    const double c36 = ae * c12;
    const double c37 = c7 * 4. * Pi;
    const double c38 = -(((c1 * c35) / c6 + c13 * c36) * c37) / c6;
    const double c39 = (c14 * ae) / c6;
    const double c40 = -(((c13 * c35) / c6 + c16 * c36) * c37) / c6;
    const double c41 = c34 + c33 * c38 - c39 - c12 * c40;
    const double c42 = 2. * c6;
    const double c43 = c38 / c42;
    const double c44 = c18 + c2 * c14;
    const double c45 = (c44 * ae) / c6;
    const double c46 = (c17 * ae) / c6;
    const double c47 = -(((c16 * c35) / c6 + c24 * c36) * c37) / c6;
    const double c48 = c39 + c33 * c40 - c46 - c12 * c47;
    const double c49 = c40 / c42;
    const double c50 =
        (c30 * ae) / c6 + c33 * c41 + c43 - c45 - c12 * c48 - c49;
    const double c51 = c27 + c2 * c18;
    const double c52 = c51 + c2 * c44;
    const double c53 = (c52 * ae) / c6;
    const double c54 = c26 + c2 * c17;
    const double c55 = (c54 * ae) / c6;
    const double c56 = (c25 * ae) / c6;
    const double c57 = bs[4];
    const double c58 = -(((c24 * c35) / c6 + c57 * c36) * c37) / c6;
    const double c59 = c46 + c33 * c47 - c56 - c12 * c58;
    const double c60 = c47 / c42;
    const double c61 = c45 + c33 * c48 + c49 - c55 - c12 * c59 - c60;
    const double c62 = c48 / c6;
    const double c63 =
        (c31 * ae) / c6 + c33 * c50 + c41 / c6 - c53 - c12 * c61 - c62;
    const double c64 = (c17 - c25) / c20;
    const double c65 = (c57 * c8) / c6;
    const double c66 = -((c25 * c10) / c6 + c12 * c65);
    const double c67 = c64 - ((c26 * c10) / c6 + c12 * c66);
    const double c68 = c67 + c2 * c26 + c2 * c54;
    const double c69 = c66 + c2 * c25;
    const double c70 = (c65 * ae) / c6;
    const double c71 = bs[5];
    const double c72 = -(((c57 * c35) / c6 + c71 * c36) * c37) / c6;
    const double c73 = c58 / c42;
    const double c74 = (c30 - c44) / c20;
    const double c75 = be * c3;
    const double c76 = (ae * yA + be * yB) / c6;
    const double c77 = c76 - yC;
    const double c78 = -((c30 * c75) / c6 + c77 * c44);
    const double c79 = -((c44 * c75) / c6 + c77 * c54);
    const double c80 = c74 - ((c78 * c75) / c6 + c77 * c79) + c3 * c78;
    const double c81 = c78 + c3 * c30;
    const double c82 = c80 + c3 * c81;
    const double c83 = -((c9 * c75) / c6 + c77 * c14);
    const double c84 = -((c14 * c75) / c6 + c77 * c17);
    const double c85 = c21 - ((c83 * c75) / c6 + c77 * c84);
    const double c86 = c85 + c3 * c83;
    const double c87 = c83 + c3 * c9;
    const double c88 = c86 + c3 * c87;
    const double c89 = (c88 * ae) / c6;
    const double c90 = c76 - yB;
    const double c91 = c90 * c38 - c77 * c40;
    const double c92 = c90 * c40 - c77 * c47;
    const double c93 = c90 * c91 + c43 - c77 * c92 - c49;
    const double c94 = -((c17 * c75) / c6 + c77 * c25);
    const double c95 = c23 - ((c84 * c75) / c6 + c77 * c94);
    const double c96 = c95 + c3 * c84;
    const double c97 = c84 + c3 * c14;
    const double c98 = c96 + c3 * c97;
    const double c99 = (c98 * ae) / c6;
    const double c100 = c90 * c47 - c77 * c58;
    const double c101 = c90 * c92 + c49 - c77 * c100 - c60;
    const double c102 = c89 + c33 * c93 - c99 - c12 * c101;
    const double c103 = (c44 - c54) / c20;
    const double c104 = -((c54 * c75) / c6 + c77 * c69);
    const double c105 = c79 + c3 * c44;
    const double c106 = -((c25 * c75) / c6 + c77 * c65);
    const double c107 = c64 - ((c94 * c75) / c6 + c77 * c106);
    const double c108 = c94 + c3 * c17;
    const double c109 = c107 + c3 * c94 + c3 * c108;
    const double c110 = (c109 * ae) / c6;
    const double c111 = c90 * c58 - c77 * c72;
    const double c112 = c90 * c100 + c60 - c77 * c111 - c73;
    const double c113 =
        (c82 * ae) / c6 + c33 * c102 + c93 / c42 -
        ((c103 - ((c79 * c75) / c6 + c77 * c104) + c3 * c79 + c3 * c105) * ae) /
            c6 -
        c12 * (c99 + c33 * c101 - c110 - c12 * c112) - c101 / c42;
    const double c114 = c19 / c20;
    const double c115 = -((c15 * c75) / c6 + c77 * c18);
    const double c116 = -((c18 * c75) / c6 + c77 * c26);
    const double c117 = c115 + c3 * c15;
    const double c118 = be * c4;
    const double c119 = (ae * zA + be * zB) / c6;
    const double c120 = c119 - zC;
    const double c121 = -((c30 * c118) / c6 + c120 * c44);
    const double c122 = -((c44 * c118) / c6 + c120 * c54);
    const double c123 = c74 - ((c121 * c118) / c6 + c120 * c122) + c4 * c121;
    const double c124 = c121 + c4 * c30;
    const double c125 = c123 + c4 * c124;
    const double c126 = -((c9 * c118) / c6 + c120 * c14);
    const double c127 = -((c14 * c118) / c6 + c120 * c17);
    const double c128 = c21 - ((c126 * c118) / c6 + c120 * c127);
    const double c129 = c128 + c4 * c126;
    const double c130 = c126 + c4 * c9;
    const double c131 = c129 + c4 * c130;
    const double c132 = (c131 * ae) / c6;
    const double c133 = c119 - zB;
    const double c134 = c133 * c38 - c120 * c40;
    const double c135 = c133 * c40 - c120 * c47;
    const double c136 = c133 * c134 + c43 - c120 * c135 - c49;
    const double c137 = -((c17 * c118) / c6 + c120 * c25);
    const double c138 = c23 - ((c127 * c118) / c6 + c120 * c137);
    const double c139 = c138 + c4 * c127;
    const double c140 = c127 + c4 * c14;
    const double c141 = c139 + c4 * c140;
    const double c142 = (c141 * ae) / c6;
    const double c143 = c133 * c47 - c120 * c58;
    const double c144 = c133 * c135 + c49 - c120 * c143 - c60;
    const double c145 = c132 + c33 * c136 - c142 - c12 * c144;
    const double c146 = c136 / c42;
    const double c147 = -((c54 * c118) / c6 + c120 * c69);
    const double c148 = c122 + c4 * c44;
    const double c149 = -((c25 * c118) / c6 + c120 * c65);
    const double c150 = c64 - ((c137 * c118) / c6 + c120 * c149);
    const double c151 = c137 + c4 * c17;
    const double c152 = ((c150 + c4 * c137 + c4 * c151) * ae) / c6;
    const double c153 = c133 * c58 - c120 * c72;
    const double c154 = c133 * c143 + c60 - c120 * c153 - c73;
    const double c155 = c144 / c42;
    const double c156 =
        (c125 * ae) / c6 + c33 * c145 + c146 -
        ((c103 - ((c122 * c118) / c6 + c120 * c147) + c4 * c122 + c4 * c148) *
         ae) /
            c6 -
        c12 * (c142 + c33 * c144 - c152 - c12 * c154) - c155;
    const double c157 = -((c15 * c118) / c6 + c120 * c18);
    const double c158 = -((c31 * c75) / c6 + c77 * c52);
    const double c159 = c158 + c3 * c31;
    const double c160 = (c87 * ae) / c6;
    const double c161 = (c97 * ae) / c6;
    const double c162 = c160 + c33 * c91 - c161 - c12 * c92;
    const double c163 = (c105 * ae) / c6;
    const double c164 = (c108 * ae) / c6;
    const double c165 = c161 + c33 * c92 - c164 - c12 * c100;
    const double c166 = c92 / c42;
    const double c167 =
        (c81 * ae) / c6 + c33 * c162 + c91 / c42 - c163 - c12 * c165 - c166;
    const double c168 = c104 + c3 * c54;
    const double c169 = c106 + c3 * c25;
    const double c170 = (c169 * ae) / c6;
    const double c171 =
        (c159 * ae) / c6 + c33 * c167 + c162 / c6 -
        ((-((c52 * c75) / c6 + c77 * c68) + c3 * c52) * ae) / c6 -
        c12 * (c163 + c33 * c165 + c166 - (c168 * ae) / c6 -
               c12 * (c164 + c33 * c100 - c170 - c12 * c111) - c100 / c42) -
        c165 / c6;
    const double c172 = -((c31 * c118) / c6 + c120 * c52);
    const double c173 = c172 + c4 * c31;
    const double c174 = (c130 * ae) / c6;
    const double c175 = (c140 * ae) / c6;
    const double c176 = c174 + c33 * c134 - c175 - c12 * c135;
    const double c177 = c134 / c42;
    const double c178 = (c148 * ae) / c6;
    const double c179 = (c151 * ae) / c6;
    const double c180 = c175 + c33 * c135 - c179 - c12 * c143;
    const double c181 = c135 / c42;
    const double c182 =
        (c124 * ae) / c6 + c33 * c176 + c177 - c178 - c12 * c180 - c181;
    const double c183 = ((c149 + c4 * c25) * ae) / c6;
    const double c184 = c143 / c42;
    const double c185 =
        (c173 * ae) / c6 + c33 * c182 + c176 / c6 -
        ((-((c52 * c118) / c6 + c120 * c68) + c4 * c52) * ae) / c6 -
        c12 * (c178 + c33 * c180 + c181 - ((c147 + c4 * c54) * ae) / c6 -
               c12 * (c179 + c33 * c143 - c183 - c12 * c153) - c184) -
        c180 / c6;
    const double c186 = -((c81 * c118) / c6 + c120 * c105);
    const double c187 = c186 + c4 * c81;
    const double c188 = -((c87 * c118) / c6 + c120 * c97);
    const double c189 = c188 + c4 * c87;
    const double c190 = (c189 * ae) / c6;
    const double c191 = c90 * c134 - c77 * c135;
    const double c192 = -((c97 * c118) / c6 + c120 * c108);
    const double c193 = c192 + c4 * c97;
    const double c194 = (c193 * ae) / c6;
    const double c195 = c90 * c135 - c77 * c143;
    const double c196 = c190 + c33 * c191 - c194 - c12 * c195;
    const double c197 = -((c108 * c118) / c6 + c120 * c169);
    const double c198 = ((c197 + c4 * c108) * ae) / c6;
    const double c199 = c90 * c143 - c77 * c153;
    const double c200 =
        (c187 * ae) / c6 + c33 * c196 + c191 / c42 -
        ((-((c105 * c118) / c6 + c120 * c168) + c4 * c105) * ae) / c6 -
        c12 * (c194 + c33 * c195 - c198 - c12 * c199) - c195 / c42;
    const double c201 = c113 - c3 * c167;
    const double c202 = c167 - c3 * c50;
    const double c203 = c92 / c6;
    const double c204 = c90 * c93 + c91 / c6 - c77 * c101 - c203;
    const double c205 = c90 * c101 + c203 - c77 * c112 - c100 / c6;
    const double c206 = c204 - c3 * c93;
    const double c207 = c90 * c136 - c77 * c144;
    const double c208 = c90 * c144 - c77 * c154;
    const double c209 = c90 * c207 + c146 - c77 * c208 - c155;
    const double c210 = c207 - c3 * c136;
    const double c211 = c83 - c84;
    const double c212 = (2. * c211) / c20 - ((c85 * c75) / c6 + c77 * c95) +
                        c3 * c85 + c3 * c86;
    const double c213 = c212 + c3 * c88;
    const double c214 = (c213 * ae) / c6;
    const double c215 =
        (((2. * (c84 - c94)) / c20 - ((c95 * c75) / c6 + c77 * c107) +
          c3 * c95 + c3 * c96 + c3 * c98) *
         ae) /
        c6;
    const double c216 = c214 + c33 * c204 - c215 - c12 * c205 - c3 * c102;
    const double c217 = c102 - c3 * c162;
    const double c218 = -((c88 * c118) / c6 + c120 * c98);
    const double c219 = c218 + c4 * c88;
    const double c220 = (c219 * ae) / c6;
    const double c221 = c90 * c191 + c177 - c77 * c195 - c181;
    const double c222 =
        ((-((c98 * c118) / c6 + c120 * c109) + c4 * c98) * ae) / c6;
    const double c223 = c90 * c195 + c181 - c77 * c199 - c184;
    const double c224 = c220 + c33 * c221 - c222 - c12 * c223;
    const double c225 = c224 - c3 * c196;
    const double c226 = c196 - c3 * c176;
    const double c227 = c90 * c221 + c191 / c6 - c77 * c223 - c195 / c6;
    const double c228 = c221 - c3 * c191;
    const double c229 = c156 - c4 * c182;
    const double c230 = c182 - c4 * c50;
    const double c231 = c209 - c4 * c221;
    const double c232 = c221 - c4 * c93;
    const double c233 = c135 / c6;
    const double c234 = c133 * c136 + c134 / c6 - c120 * c144 - c233;
    const double c235 = c133 * c144 + c233 - c120 * c154 - c143 / c6;
    const double c236 = c234 - c4 * c136;
    const double c237 =
        (c87 - c97) / c20 - ((c188 * c118) / c6 + c120 * c192) + c4 * c188;
    const double c238 = c237 + c4 * c189;
    const double c239 = (c238 * ae) / c6;
    const double c240 =
        (((c97 - c108) / c20 - ((c192 * c118) / c6 + c120 * c197) + c4 * c192 +
          c4 * c193) *
         ae) /
        c6;
    const double c241 = c239 + c33 * c207 - c240 - c12 * c208;
    const double c242 = c241 - c4 * c196;
    const double c243 = c196 - c4 * c162;
    const double c244 = (2. * (c126 - c127)) / c20 -
                        ((c128 * c118) / c6 + c120 * c138) + c4 * c128 +
                        c4 * c129;
    const double c245 = c244 + c4 * c131;
    const double c246 = (c245 * ae) / c6;
    const double c247 =
        (((2. * (c127 - c137)) / c20 - ((c138 * c118) / c6 + c120 * c150) +
          c4 * c138 + c4 * c139 + c4 * c141) *
         ae) /
        c6;
    const double c248 = c246 + c33 * c234 - c247 - c12 * c235 - c4 * c145;
    const double c249 = c145 - c4 * c176;
    const double c250 = c90 * c234 - c77 * c235 - c4 * c207;
    const double c251 = c207 - c4 * c191;
    const double c252 = -((c83 * c118) / c6 + c120 * c84);
    const double c253 =
        c211 / c20 -
        ((c252 * c118) / c6 + c120 * (-((c84 * c118) / c6 + c120 * c94))) +
        c4 * c252 + c4 * (c252 + c4 * c83);
    const double c254 = -((c78 * c118) / c6 + c120 * c79) + c4 * c78;
    const double c255 = -((c86 * c118) / c6 + c120 * c96) + c4 * c86;
    const double c256 = c224 - c4 * c102;
    const double c257 = c200 - c4 * c167;
    const double gx200200 =
        (c32 * ae) / c6 + c33 * c63 + (3. * c50) / c42 -
        (((2. * (c18 - c26)) / c20 - ((c27 * c10) / c6 + c12 * c67) + c2 * c27 +
          c2 * c51 + c2 * c52) *
         ae) /
            c6 -
        c12 * (c53 + c33 * c61 + c62 - (c68 * ae) / c6 -
               c12 * (c55 + c33 * c59 + c60 - (c69 * ae) / c6 -
                      c12 * (c56 + c33 * c58 - c70 - c12 * c72) - c73) -
               c59 / c6) -
        (3. * c61) / c42 - c32 - c2 * c63 - c29 - c2 * (c63 - c31 - c2 * c50);
    const double gx200020 =
        c113 - c82 - c2 * c102 -
        (c114 - ((c115 * c75) / c6 + c77 * c116) + c3 * c115 + c3 * c117) -
        c2 * (c102 - c88 - c2 * c93);
    const double gx200002 =
        c156 - c125 - c2 * c145 -
        (c114 -
         ((c157 * c118) / c6 + c120 * (-((c18 * c118) / c6 + c120 * c26))) +
         c4 * c157 + c4 * (c157 + c4 * c15)) -
        c2 * (c145 - c131 - c2 * c136);
    const double gx200110 = c171 - c159 - c2 * c167 -
                            (-((c28 * c75) / c6 + c77 * c51) + c3 * c28) -
                            c2 * (c167 - c81 - c2 * c162);
    const double gx200101 = c185 - c173 - c2 * c182 -
                            (-((c28 * c118) / c6 + c120 * c51) + c4 * c28) -
                            c2 * (c182 - c124 - c2 * c176);
    const double gx200011 =
        c200 - c187 - c2 * c196 -
        (-((c117 * c118) / c6 + c120 * (c116 + c3 * c18)) + c4 * c117) -
        c2 * (c196 - c189 - c2 * c191);
    const double gx020200 = c201 - c3 * c202;
    const double gx020020 = c90 * c204 + (3. * c93) / c42 - c77 * c205 -
                            (3. * c101) / c42 - c3 * c204 - c3 * c206;
    const double gx020002 = c209 - c3 * c207 - c3 * c210;
    const double gx020110 = c216 - c3 * c217;
    const double gx020101 = c225 - c3 * c226;
    const double gx020011 = c227 - c3 * c221 - c3 * c228;
    const double gx002200 = c229 - c4 * c230;
    const double gx002020 = c231 - c4 * c232;
    const double gx002002 = c133 * c234 + (3. * c136) / c42 - c120 * c235 -
                            (3. * c144) / c42 - c4 * c234 - c4 * c236;
    const double gx002110 = c242 - c4 * c243;
    const double gx002101 = c248 - c4 * c249;
    const double gx002011 = c250 - c4 * c251;
    const double gx110200 = c171 - c3 * c63 - c158 - c2 * c202;
    const double gx110020 = c216 - c212 - c2 * c206;
    const double gx110002 = c241 - c3 * c145 - c253 - c2 * c210;
    const double gx110110 = c201 - c80 - c2 * c217;
    const double gx110101 = c200 - c3 * c182 - c254 - c2 * c226;
    const double gx110011 = c225 - c255 - c2 * c228;
    const double gx101200 = c185 - c4 * c63 - c172 - c2 * c230;
    const double gx101020 = c256 - c218 - c2 * c232;
    const double gx101002 = c248 - c244 - c2 * c236;
    const double gx101110 = c257 - c186 - c2 * c243;
    const double gx101101 = c229 - c123 - c2 * c249;
    const double gx101011 = c242 - c237 - c2 * c251;
    const double gx011200 = c257 - c3 * c230;
    const double gx011020 = c227 - c4 * c204 - c3 * c232;
    const double gx011002 = c250 - c3 * c236;
    const double gx011110 = c256 - c3 * c243;
    const double gx011101 = c242 - c3 * c249;
    const double gx011011 = c231 - c3 * c251;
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
    const double c258 = c3 * c5;
    const double c259 = ae * c77;
    const double c260 = -(((c1 * c258) / c6 + c13 * c259) * c37) / c6;
    const double c261 = -(((c13 * c258) / c6 + c16 * c259) * c37) / c6;
    const double c262 = c33 * c260 - c12 * c261;
    const double c263 = c260 / c42;
    const double c264 = -(((c16 * c258) / c6 + c24 * c259) * c37) / c6;
    const double c265 = c33 * c261 - c12 * c264;
    const double c266 = c261 / c42;
    const double c267 = c33 * c262 + c263 - c12 * c265 - c266;
    const double c268 = -(((c24 * c258) / c6 + c57 * c259) * c37) / c6;
    const double c269 = c33 * c264 - c12 * c268;
    const double c270 = c264 / c42;
    const double c271 = c33 * c265 + c266 - c12 * c269 - c270;
    const double c272 = c265 / c6;
    const double c273 = c33 * c267 + c262 / c6 - c12 * c271 - c272;
    const double c274 = -(((c57 * c258) / c6 + c71 * c259) * c37) / c6;
    const double c275 = c268 / c42;
    const double c276 = c34 + c90 * c260 - c39 - c77 * c261;
    const double c277 = c39 + c90 * c261 - c46 - c77 * c264;
    const double c278 = c160 + c90 * c276 + c263 - c161 - c77 * c277 - c266;
    const double c279 = c46 + c90 * c264 - c56 - c77 * c268;
    const double c280 = c161 + c90 * c277 + c266 - c164 - c77 * c279 - c270;
    const double c281 = c33 * c278 - c12 * c280;
    const double c282 = c56 + c90 * c268 - c70 - c77 * c274;
    const double c283 = c164 + c90 * c279 + c270 - c170 - c77 * c282 - c275;
    const double c284 =
        c33 * c281 + c278 / c42 - c12 * (c33 * c280 - c12 * c283) - c280 / c42;
    const double c285 = c133 * c260 - c120 * c261;
    const double c286 = c133 * c261 - c120 * c264;
    const double c287 = c133 * c285 + c263 - c120 * c286 - c266;
    const double c288 = c133 * c264 - c120 * c268;
    const double c289 = c133 * c286 + c266 - c120 * c288 - c270;
    const double c290 = c33 * c287 - c12 * c289;
    const double c291 = c287 / c42;
    const double c292 = c133 * c268 - c120 * c274;
    const double c293 = c133 * c288 + c270 - c120 * c292 - c275;
    const double c294 = c289 / c42;
    const double c295 =
        c33 * c290 + c291 - c12 * (c33 * c289 - c12 * c293) - c294;
    const double c296 = c33 * c276 - c12 * c277;
    const double c297 = c33 * c277 - c12 * c279;
    const double c298 = c277 / c42;
    const double c299 = c33 * c296 + c276 / c42 - c12 * c297 - c298;
    const double c300 = c33 * c299 + c296 / c6 -
                        c12 * (c33 * c297 + c298 -
                               c12 * (c33 * c279 - c12 * c282) - c279 / c42) -
                        c297 / c6;
    const double c301 = c33 * c285 - c12 * c286;
    const double c302 = c285 / c42;
    const double c303 = c33 * c286 - c12 * c288;
    const double c304 = c286 / c42;
    const double c305 = c33 * c301 + c302 - c12 * c303 - c304;
    const double c306 = c288 / c42;
    const double c307 =
        c33 * c305 + c301 / c6 -
        c12 * (c33 * c303 + c304 - c12 * (c33 * c288 - c12 * c292) - c306) -
        c303 / c6;
    const double c308 = c174 + c90 * c285 - c175 - c77 * c286;
    const double c309 = c175 + c90 * c286 - c179 - c77 * c288;
    const double c310 = c33 * c308 - c12 * c309;
    const double c311 = c179 + c90 * c288 - c183 - c77 * c292;
    const double c312 =
        c33 * c310 + c308 / c42 - c12 * (c33 * c309 - c12 * c311) - c309 / c42;
    const double c313 = c284 - c159 - c3 * c299;
    const double c314 = c299 - c31 - c3 * c267;
    const double c315 = c277 / c6;
    const double c316 = c89 + c90 * c278 + c276 / c6 - c99 - c77 * c280 - c315;
    const double c317 = c99 + c90 * c280 + c315 - c110 - c77 * c283 - c279 / c6;
    const double c318 = c316 - c88 - c3 * c278;
    const double c319 = c132 + c90 * c287 - c142 - c77 * c289;
    const double c320 = c142 + c90 * c289 - c152 - c77 * c293;
    const double c321 = c239 + c90 * c319 + c291 - c240 - c77 * c320 - c294;
    const double c322 = c319 - c131 - c3 * c287;
    const double c323 = c33 * c316 - c12 * c317 - c82 - c3 * c281;
    const double c324 = c281 - c81 - c3 * c296;
    const double c325 = c190 + c90 * c308 + c302 - c194 - c77 * c309 - c304;
    const double c326 = c194 + c90 * c309 + c304 - c198 - c77 * c311 - c306;
    const double c327 = c33 * c325 - c12 * c326;
    const double c328 = c327 - c187 - c3 * c310;
    const double c329 = c310 - c124 - c3 * c301;
    const double c330 =
        c220 + c90 * c325 + c308 / c6 - c222 - c77 * c326 - c309 / c6;
    const double c331 = c325 - c189 - c3 * c308;
    const double c332 = c295 - c4 * c305;
    const double c333 = c305 - c4 * c267;
    const double c334 = c321 - c4 * c325;
    const double c335 = c325 - c4 * c278;
    const double c336 = c286 / c6;
    const double c337 = c133 * c287 + c285 / c6 - c120 * c289 - c336;
    const double c338 = c133 * c289 + c336 - c120 * c293 - c288 / c6;
    const double c339 = c337 - c4 * c287;
    const double c340 = c33 * c319 - c12 * c320;
    const double c341 = c340 - c4 * c310;
    const double c342 = c310 - c4 * c296;
    const double c343 = c33 * c337 - c12 * c338 - c4 * c290;
    const double c344 = c290 - c4 * c301;
    const double c345 = c246 + c90 * c337 - c247 - c77 * c338 - c4 * c319;
    const double c346 = c319 - c4 * c308;
    const double c347 = c327 - c4 * c281;
    const double c348 = c312 - c4 * c299;
    const double gy200200 =
        c33 * c273 + (3. * c267) / c42 -
        c12 * (c33 * c271 + c272 -
               c12 * (c33 * c269 + c270 - c12 * (c33 * c268 - c12 * c274) -
                      c275) -
               c269 / c6) -
        (3. * c271) / c42 - c2 * c273 - c2 * (c273 - c2 * c267);
    const double gy200020 = c284 - c2 * c281 - c2 * (c281 - c2 * c278);
    const double gy200002 = c295 - c2 * c290 - c2 * (c290 - c2 * c287);
    const double gy200110 = c300 - c2 * c299 - c2 * (c299 - c2 * c296);
    const double gy200101 = c307 - c2 * c305 - c2 * (c305 - c2 * c301);
    const double gy200011 = c312 - c2 * c310 - c2 * (c310 - c2 * c308);
    const double gy020200 = c313 - c158 - c3 * c314;
    const double gy020020 = c214 + c90 * c316 + (3. * c278) / c42 - c215 -
                            c77 * c317 - (3. * c280) / c42 - c213 - c3 * c316 -
                            c212 - c3 * c318;
    const double gy020002 = c321 - c238 - c3 * c319 - c253 - c3 * c322;
    const double gy020110 = c323 - c80 - c3 * c324;
    const double gy020101 = c328 - c254 - c3 * c329;
    const double gy020011 = c330 - c219 - c3 * c325 - c255 - c3 * c331;
    const double gy002200 = c332 - c4 * c333;
    const double gy002020 = c334 - c4 * c335;
    const double gy002002 = c133 * c337 + (3. * c287) / c42 - c120 * c338 -
                            (3. * c289) / c42 - c4 * c337 - c4 * c339;
    const double gy002110 = c341 - c4 * c342;
    const double gy002101 = c343 - c4 * c344;
    const double gy002011 = c345 - c4 * c346;
    const double gy110200 = c300 - c32 - c3 * c273 - c2 * c314;
    const double gy110020 = c323 - c2 * c318;
    const double gy110002 = c340 - c125 - c3 * c290 - c2 * c322;
    const double gy110110 = c313 - c2 * c324;
    const double gy110101 = c312 - c173 - c3 * c305 - c2 * c329;
    const double gy110011 = c328 - c2 * c331;
    const double gy101200 = c307 - c4 * c273 - c2 * c333;
    const double gy101020 = c347 - c2 * c335;
    const double gy101002 = c343 - c2 * c339;
    const double gy101110 = c348 - c2 * c342;
    const double gy101101 = c332 - c2 * c344;
    const double gy101011 = c341 - c2 * c346;
    const double gy011200 = c348 - c172 - c3 * c333;
    const double gy011020 = c330 - c4 * c316 - c218 - c3 * c335;
    const double gy011002 = c345 - c244 - c3 * c339;
    const double gy011110 = c347 - c186 - c3 * c342;
    const double gy011101 = c341 - c123 - c3 * c344;
    const double gy011011 = c334 - c237 - c3 * c346;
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
    const double c349 = c4 * c5;
    const double c350 = ae * c120;
    const double c351 = -(((c1 * c349) / c6 + c13 * c350) * c37) / c6;
    const double c352 = -(((c13 * c349) / c6 + c16 * c350) * c37) / c6;
    const double c353 = c33 * c351 - c12 * c352;
    const double c354 = c351 / c42;
    const double c355 = -(((c16 * c349) / c6 + c24 * c350) * c37) / c6;
    const double c356 = c33 * c352 - c12 * c355;
    const double c357 = c352 / c42;
    const double c358 = c33 * c353 + c354 - c12 * c356 - c357;
    const double c359 = -(((c24 * c349) / c6 + c57 * c350) * c37) / c6;
    const double c360 = c33 * c355 - c12 * c359;
    const double c361 = c355 / c42;
    const double c362 = c33 * c356 + c357 - c12 * c360 - c361;
    const double c363 = c356 / c6;
    const double c364 = c33 * c358 + c353 / c6 - c12 * c362 - c363;
    const double c365 = -(((c57 * c349) / c6 + c71 * c350) * c37) / c6;
    const double c366 = c359 / c42;
    const double c367 = c90 * c351 - c77 * c352;
    const double c368 = c90 * c352 - c77 * c355;
    const double c369 = c90 * c367 + c354 - c77 * c368 - c357;
    const double c370 = c90 * c355 - c77 * c359;
    const double c371 = c90 * c368 + c357 - c77 * c370 - c361;
    const double c372 = c33 * c369 - c12 * c371;
    const double c373 = c90 * c359 - c77 * c365;
    const double c374 = c90 * c370 + c361 - c77 * c373 - c366;
    const double c375 =
        c33 * c372 + c369 / c42 - c12 * (c33 * c371 - c12 * c374) - c371 / c42;
    const double c376 = c34 + c133 * c351 - c39 - c120 * c352;
    const double c377 = c39 + c133 * c352 - c46 - c120 * c355;
    const double c378 = c174 + c133 * c376 + c354 - c175 - c120 * c377 - c357;
    const double c379 = c46 + c133 * c355 - c56 - c120 * c359;
    const double c380 = c175 + c133 * c377 + c357 - c179 - c120 * c379 - c361;
    const double c381 = c33 * c378 - c12 * c380;
    const double c382 = c378 / c42;
    const double c383 = c56 + c133 * c359 - c70 - c120 * c365;
    const double c384 = c179 + c133 * c379 + c361 - c183 - c120 * c383 - c366;
    const double c385 = c380 / c42;
    const double c386 =
        c33 * c381 + c382 - c12 * (c33 * c380 - c12 * c384) - c385;
    const double c387 = c33 * c367 - c12 * c368;
    const double c388 = c33 * c368 - c12 * c370;
    const double c389 = c368 / c42;
    const double c390 = c33 * c387 + c367 / c42 - c12 * c388 - c389;
    const double c391 = c33 * c390 + c387 / c6 -
                        c12 * (c33 * c388 + c389 -
                               c12 * (c33 * c370 - c12 * c373) - c370 / c42) -
                        c388 / c6;
    const double c392 = c33 * c376 - c12 * c377;
    const double c393 = c376 / c42;
    const double c394 = c33 * c377 - c12 * c379;
    const double c395 = c377 / c42;
    const double c396 = c33 * c392 + c393 - c12 * c394 - c395;
    const double c397 = c379 / c42;
    const double c398 =
        c33 * c396 + c392 / c6 -
        c12 * (c33 * c394 + c395 - c12 * (c33 * c379 - c12 * c383) - c397) -
        c394 / c6;
    const double c399 = c90 * c376 - c77 * c377;
    const double c400 = c90 * c377 - c77 * c379;
    const double c401 = c33 * c399 - c12 * c400;
    const double c402 = c90 * c379 - c77 * c383;
    const double c403 =
        c33 * c401 + c399 / c42 - c12 * (c33 * c400 - c12 * c402) - c400 / c42;
    const double c404 = c375 - c3 * c390;
    const double c405 = c390 - c3 * c358;
    const double c406 = c368 / c6;
    const double c407 = c90 * c369 + c367 / c6 - c77 * c371 - c406;
    const double c408 = c90 * c371 + c406 - c77 * c374 - c370 / c6;
    const double c409 = c407 - c3 * c369;
    const double c410 = c90 * c378 - c77 * c380;
    const double c411 = c90 * c380 - c77 * c384;
    const double c412 = c90 * c410 + c382 - c77 * c411 - c385;
    const double c413 = c410 - c3 * c378;
    const double c414 = c33 * c407 - c12 * c408 - c3 * c372;
    const double c415 = c372 - c3 * c387;
    const double c416 = c90 * c399 + c393 - c77 * c400 - c395;
    const double c417 = c90 * c400 + c395 - c77 * c402 - c397;
    const double c418 = c33 * c416 - c12 * c417;
    const double c419 = c418 - c3 * c401;
    const double c420 = c401 - c3 * c392;
    const double c421 = c90 * c416 + c399 / c6 - c77 * c417 - c400 / c6;
    const double c422 = c416 - c3 * c399;
    const double c423 = c386 - c173 - c4 * c396;
    const double c424 = c396 - c31 - c4 * c358;
    const double c425 = c412 - c219 - c4 * c416;
    const double c426 = c416 - c88 - c4 * c369;
    const double c427 = c377 / c6;
    const double c428 =
        c132 + c133 * c378 + c376 / c6 - c142 - c120 * c380 - c427;
    const double c429 =
        c142 + c133 * c380 + c427 - c152 - c120 * c384 - c379 / c6;
    const double c430 = c428 - c131 - c4 * c378;
    const double c431 = c33 * c410 - c12 * c411;
    const double c432 = c431 - c187 - c4 * c401;
    const double c433 = c401 - c81 - c4 * c387;
    const double c434 = c33 * c428 - c12 * c429 - c125 - c4 * c381;
    const double c435 = c381 - c124 - c4 * c392;
    const double c436 = c90 * c428 - c77 * c429 - c238 - c4 * c410;
    const double c437 = c410 - c189 - c4 * c399;
    const double c438 = c418 - c82 - c4 * c372;
    const double c439 = c403 - c159 - c4 * c390;
    const double gz200200 =
        c33 * c364 + (3. * c358) / c42 -
        c12 * (c33 * c362 + c363 -
               c12 * (c33 * c360 + c361 - c12 * (c33 * c359 - c12 * c365) -
                      c366) -
               c360 / c6) -
        (3. * c362) / c42 - c2 * c364 - c2 * (c364 - c2 * c358);
    const double gz200020 = c375 - c2 * c372 - c2 * (c372 - c2 * c369);
    const double gz200002 = c386 - c2 * c381 - c2 * (c381 - c2 * c378);
    const double gz200110 = c391 - c2 * c390 - c2 * (c390 - c2 * c387);
    const double gz200101 = c398 - c2 * c396 - c2 * (c396 - c2 * c392);
    const double gz200011 = c403 - c2 * c401 - c2 * (c401 - c2 * c399);
    const double gz020200 = c404 - c3 * c405;
    const double gz020020 = c90 * c407 + (3. * c369) / c42 - c77 * c408 -
                            (3. * c371) / c42 - c3 * c407 - c3 * c409;
    const double gz020002 = c412 - c3 * c410 - c3 * c413;
    const double gz020110 = c414 - c3 * c415;
    const double gz020101 = c419 - c3 * c420;
    const double gz020011 = c421 - c3 * c416 - c3 * c422;
    const double gz002200 = c423 - c172 - c4 * c424;
    const double gz002020 = c425 - c218 - c4 * c426;
    const double gz002002 = c246 + c133 * c428 + (3. * c378) / c42 - c247 -
                            c120 * c429 - (3. * c380) / c42 - c245 - c4 * c428 -
                            c244 - c4 * c430;
    const double gz002110 = c432 - c186 - c4 * c433;
    const double gz002101 = c434 - c123 - c4 * c435;
    const double gz002011 = c436 - c237 - c4 * c437;
    const double gz110200 = c391 - c3 * c364 - c2 * c405;
    const double gz110020 = c414 - c2 * c409;
    const double gz110002 = c431 - c3 * c381 - c2 * c413;
    const double gz110110 = c404 - c2 * c415;
    const double gz110101 = c403 - c3 * c396 - c2 * c420;
    const double gz110011 = c419 - c2 * c422;
    const double gz101200 = c398 - c32 - c4 * c364 - c2 * c424;
    const double gz101020 = c438 - c2 * c426;
    const double gz101002 = c434 - c2 * c430;
    const double gz101110 = c439 - c2 * c433;
    const double gz101101 = c423 - c2 * c435;
    const double gz101011 = c432 - c2 * c437;
    const double gz011200 = c439 - c3 * c424;
    const double gz011020 = c421 - c213 - c4 * c407 - c3 * c426;
    const double gz011002 = c436 - c3 * c430;
    const double gz011110 = c438 - c3 * c433;
    const double gz011101 = c432 - c3 * c435;
    const double gz011011 = c425 - c3 * c437;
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
