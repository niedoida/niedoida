/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_22_2(double ae,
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
    const double c2 = be / c1 - 1.;
    const double c3 = bs[0];
    const double c4 = xA - xB;
    const double c5 = yA - yB;
    const double c6 = zA - zB;
    const double c7 = ae * be;
    const double c8 = std::exp(
        -((std::pow(c4, 2) + std::pow(c5, 2) + std::pow(c6, 2)) * c7) / c1);
    const double c9 = c8 * 2. * Pi;
    const double c10 = (c3 * c9) / c1;
    const double c11 = be * c4;
    const double c12 = (ae * xA + be * xB) / c1;
    const double c13 = c12 - xC;
    const double c14 = bs[1];
    const double c15 = (c14 * c9) / c1;
    const double c16 = -((c10 * c11) / c1 + c13 * c15);
    const double c17 = bs[2];
    const double c18 = (c17 * c9) / c1;
    const double c19 = -((c15 * c11) / c1 + c13 * c18);
    const double c20 = c16 - c19;
    const double c21 = 2. * c1;
    const double c22 = (c10 - c15) / c21;
    const double c23 = c22 - ((c16 * c11) / c1 + c13 * c19);
    const double c24 = (c15 - c18) / c21;
    const double c25 = bs[3];
    const double c26 = (c25 * c9) / c1;
    const double c27 = -((c18 * c11) / c1 + c13 * c26);
    const double c28 = c24 - ((c19 * c11) / c1 + c13 * c27);
    const double c29 = c23 + c4 * c16;
    const double c30 =
        (2. * c20) / c21 - ((c23 * c11) / c1 + c13 * c28) + c4 * c23 + c4 * c29;
    const double c31 = c16 + c4 * c10;
    const double c32 = c29 + c4 * c31;
    const double c33 = c30 + c4 * c32;
    const double c34 = c12 - xB;
    const double c35 = c2 * c10;
    const double c36 = be * c13;
    const double c37 = c4 * c7;
    const double c38 = c8 * 4. * Pi;
    const double c39 = -((c14 * c36 - (c3 * c37) / c1) * c38) / c1;
    const double c40 = (c15 * be) / c1;
    const double c41 = -((c17 * c36 - (c14 * c37) / c1) * c38) / c1;
    const double c42 = c35 + c34 * c39 - c40 - c13 * c41;
    const double c43 = 2. * c1;
    const double c44 = c39 / c43;
    const double c45 = c19 + c4 * c15;
    const double c46 = c2 * c15;
    const double c47 = (c18 * be) / c1;
    const double c48 = -((c25 * c36 - (c17 * c37) / c1) * c38) / c1;
    const double c49 = c46 + c34 * c41 - c47 - c13 * c48;
    const double c50 = c41 / c43;
    const double c51 =
        c2 * c31 + c34 * c42 + c44 - (c45 * be) / c1 - c13 * c49 - c50;
    const double c52 = c28 + c4 * c19;
    const double c53 = c52 + c4 * c45;
    const double c54 = c27 + c4 * c18;
    const double c55 = c2 * c18;
    const double c56 = (c26 * be) / c1;
    const double c57 = bs[4];
    const double c58 = -((c57 * c36 - (c25 * c37) / c1) * c38) / c1;
    const double c59 = c55 + c34 * c48 - c56 - c13 * c58;
    const double c60 = c48 / c43;
    const double c61 =
        c2 * c45 + c34 * c49 + c50 - (c54 * be) / c1 - c13 * c59 - c60;
    const double c62 = c49 / c1;
    const double c63 =
        c2 * c32 + c34 * c51 + c42 / c1 - (c53 * be) / c1 - c13 * c61 - c62;
    const double c64 = (c18 - c26) / c21;
    const double c65 = (c57 * c9) / c1;
    const double c66 = -((c26 * c11) / c1 + c13 * c65);
    const double c67 = c64 - ((c27 * c11) / c1 + c13 * c66);
    const double c68 = c67 + c4 * c27 + c4 * c54;
    const double c69 = c66 + c4 * c26;
    const double c70 = c2 * c26;
    const double c71 = (c65 * be) / c1;
    const double c72 = bs[5];
    const double c73 = -((c72 * c36 - (c57 * c37) / c1) * c38) / c1;
    const double c74 = c58 / c43;
    const double c75 = (c31 - c45) / c21;
    const double c76 = be * c5;
    const double c77 = (ae * yA + be * yB) / c1;
    const double c78 = c77 - yC;
    const double c79 = -((c31 * c76) / c1 + c78 * c45);
    const double c80 = -((c45 * c76) / c1 + c78 * c54);
    const double c81 = c75 - ((c79 * c76) / c1 + c78 * c80) + c5 * c79;
    const double c82 = c79 + c5 * c31;
    const double c83 = c81 + c5 * c82;
    const double c84 = -((c10 * c76) / c1 + c78 * c15);
    const double c85 = -((c15 * c76) / c1 + c78 * c18);
    const double c86 = c22 - ((c84 * c76) / c1 + c78 * c85);
    const double c87 = c86 + c5 * c84;
    const double c88 = c84 + c5 * c10;
    const double c89 = c87 + c5 * c88;
    const double c90 = c2 * c89;
    const double c91 = c77 - yB;
    const double c92 = c91 * c39 - c78 * c41;
    const double c93 = c91 * c41 - c78 * c48;
    const double c94 = c91 * c92 + c44 - c78 * c93 - c50;
    const double c95 = -((c18 * c76) / c1 + c78 * c26);
    const double c96 = c24 - ((c85 * c76) / c1 + c78 * c95);
    const double c97 = c96 + c5 * c85;
    const double c98 = c85 + c5 * c15;
    const double c99 = c97 + c5 * c98;
    const double c100 = (c99 * be) / c1;
    const double c101 = c91 * c48 - c78 * c58;
    const double c102 = c91 * c93 + c50 - c78 * c101 - c60;
    const double c103 = c90 + c34 * c94 - c100 - c13 * c102;
    const double c104 = (c45 - c54) / c21;
    const double c105 = -((c54 * c76) / c1 + c78 * c69);
    const double c106 = c80 + c5 * c45;
    const double c107 = c2 * c99;
    const double c108 = -((c26 * c76) / c1 + c78 * c65);
    const double c109 = c64 - ((c95 * c76) / c1 + c78 * c108);
    const double c110 = c95 + c5 * c18;
    const double c111 = c109 + c5 * c95 + c5 * c110;
    const double c112 = (c111 * be) / c1;
    const double c113 = c91 * c58 - c78 * c73;
    const double c114 = c91 * c101 + c60 - c78 * c113 - c74;
    const double c115 =
        c2 * c83 + c34 * c103 + c94 / c43 -
        ((c104 - ((c80 * c76) / c1 + c78 * c105) + c5 * c80 + c5 * c106) * be) /
            c1 -
        c13 * (c107 + c34 * c102 - c112 - c13 * c114) - c102 / c43;
    const double c116 = c20 / c21;
    const double c117 = -((c16 * c76) / c1 + c78 * c19);
    const double c118 = -((c19 * c76) / c1 + c78 * c27);
    const double c119 = c117 + c5 * c16;
    const double c120 = be * c6;
    const double c121 = (ae * zA + be * zB) / c1;
    const double c122 = c121 - zC;
    const double c123 = -((c31 * c120) / c1 + c122 * c45);
    const double c124 = -((c45 * c120) / c1 + c122 * c54);
    const double c125 = c75 - ((c123 * c120) / c1 + c122 * c124) + c6 * c123;
    const double c126 = c123 + c6 * c31;
    const double c127 = c125 + c6 * c126;
    const double c128 = -((c10 * c120) / c1 + c122 * c15);
    const double c129 = -((c15 * c120) / c1 + c122 * c18);
    const double c130 = c22 - ((c128 * c120) / c1 + c122 * c129);
    const double c131 = c130 + c6 * c128;
    const double c132 = c128 + c6 * c10;
    const double c133 = c131 + c6 * c132;
    const double c134 = c2 * c133;
    const double c135 = c121 - zB;
    const double c136 = c135 * c39 - c122 * c41;
    const double c137 = c135 * c41 - c122 * c48;
    const double c138 = c135 * c136 + c44 - c122 * c137 - c50;
    const double c139 = -((c18 * c120) / c1 + c122 * c26);
    const double c140 = c24 - ((c129 * c120) / c1 + c122 * c139);
    const double c141 = c140 + c6 * c129;
    const double c142 = c129 + c6 * c15;
    const double c143 = c141 + c6 * c142;
    const double c144 = (c143 * be) / c1;
    const double c145 = c135 * c48 - c122 * c58;
    const double c146 = c135 * c137 + c50 - c122 * c145 - c60;
    const double c147 = c134 + c34 * c138 - c144 - c13 * c146;
    const double c148 = c138 / c43;
    const double c149 = -((c54 * c120) / c1 + c122 * c69);
    const double c150 = c124 + c6 * c45;
    const double c151 = c2 * c143;
    const double c152 = -((c26 * c120) / c1 + c122 * c65);
    const double c153 = c64 - ((c139 * c120) / c1 + c122 * c152);
    const double c154 = c139 + c6 * c18;
    const double c155 = ((c153 + c6 * c139 + c6 * c154) * be) / c1;
    const double c156 = c135 * c58 - c122 * c73;
    const double c157 = c135 * c145 + c60 - c122 * c156 - c74;
    const double c158 = c146 / c43;
    const double c159 =
        c2 * c127 + c34 * c147 + c148 -
        ((c104 - ((c124 * c120) / c1 + c122 * c149) + c6 * c124 + c6 * c150) *
         be) /
            c1 -
        c13 * (c151 + c34 * c146 - c155 - c13 * c157) - c158;
    const double c160 = -((c16 * c120) / c1 + c122 * c19);
    const double c161 = -((c32 * c76) / c1 + c78 * c53);
    const double c162 = c161 + c5 * c32;
    const double c163 = c2 * c88;
    const double c164 = (c98 * be) / c1;
    const double c165 = c163 + c34 * c92 - c164 - c13 * c93;
    const double c166 = c2 * c98;
    const double c167 = (c110 * be) / c1;
    const double c168 = c166 + c34 * c93 - c167 - c13 * c101;
    const double c169 = c93 / c43;
    const double c170 = c2 * c82 + c34 * c165 + c92 / c43 - (c106 * be) / c1 -
                        c13 * c168 - c169;
    const double c171 = c105 + c5 * c54;
    const double c172 = c2 * c110;
    const double c173 = c108 + c5 * c26;
    const double c174 = (c173 * be) / c1;
    const double c175 =
        c2 * c162 + c34 * c170 + c165 / c1 -
        ((-((c53 * c76) / c1 + c78 * c68) + c5 * c53) * be) / c1 -
        c13 * (c2 * c106 + c34 * c168 + c169 - (c171 * be) / c1 -
               c13 * (c172 + c34 * c101 - c174 - c13 * c113) - c101 / c43) -
        c168 / c1;
    const double c176 = -((c32 * c120) / c1 + c122 * c53);
    const double c177 = c176 + c6 * c32;
    const double c178 = c2 * c132;
    const double c179 = (c142 * be) / c1;
    const double c180 = c178 + c34 * c136 - c179 - c13 * c137;
    const double c181 = c136 / c43;
    const double c182 = c2 * c142;
    const double c183 = (c154 * be) / c1;
    const double c184 = c182 + c34 * c137 - c183 - c13 * c145;
    const double c185 = c137 / c43;
    const double c186 =
        c2 * c126 + c34 * c180 + c181 - (c150 * be) / c1 - c13 * c184 - c185;
    const double c187 = c2 * c154;
    const double c188 = ((c152 + c6 * c26) * be) / c1;
    const double c189 = c145 / c43;
    const double c190 =
        c2 * c177 + c34 * c186 + c180 / c1 -
        ((-((c53 * c120) / c1 + c122 * c68) + c6 * c53) * be) / c1 -
        c13 * (c2 * c150 + c34 * c184 + c185 - ((c149 + c6 * c54) * be) / c1 -
               c13 * (c187 + c34 * c145 - c188 - c13 * c156) - c189) -
        c184 / c1;
    const double c191 = -((c82 * c120) / c1 + c122 * c106);
    const double c192 = c191 + c6 * c82;
    const double c193 = -((c88 * c120) / c1 + c122 * c98);
    const double c194 = c193 + c6 * c88;
    const double c195 = c2 * c194;
    const double c196 = c91 * c136 - c78 * c137;
    const double c197 = -((c98 * c120) / c1 + c122 * c110);
    const double c198 = c197 + c6 * c98;
    const double c199 = (c198 * be) / c1;
    const double c200 = c91 * c137 - c78 * c145;
    const double c201 = c195 + c34 * c196 - c199 - c13 * c200;
    const double c202 = c2 * c198;
    const double c203 = -((c110 * c120) / c1 + c122 * c173);
    const double c204 = ((c203 + c6 * c110) * be) / c1;
    const double c205 = c91 * c145 - c78 * c156;
    const double c206 =
        c2 * c192 + c34 * c201 + c196 / c43 -
        ((-((c106 * c120) / c1 + c122 * c171) + c6 * c106) * be) / c1 -
        c13 * (c202 + c34 * c200 - c204 - c13 * c205) - c200 / c43;
    const double c207 = c115 - c5 * c170;
    const double c208 = c170 - c5 * c51;
    const double c209 = c93 / c1;
    const double c210 = c91 * c94 + c92 / c1 - c78 * c102 - c209;
    const double c211 = c91 * c102 + c209 - c78 * c114 - c101 / c1;
    const double c212 = c210 - c5 * c94;
    const double c213 = c91 * c138 - c78 * c146;
    const double c214 = c91 * c146 - c78 * c157;
    const double c215 = c91 * c213 + c148 - c78 * c214 - c158;
    const double c216 = c213 - c5 * c138;
    const double c217 = c84 - c85;
    const double c218 = (2. * c217) / c21 - ((c86 * c76) / c1 + c78 * c96) +
                        c5 * c86 + c5 * c87;
    const double c219 = c218 + c5 * c89;
    const double c220 = c2 * c219;
    const double c221 =
        (((2. * (c85 - c95)) / c21 - ((c96 * c76) / c1 + c78 * c109) +
          c5 * c96 + c5 * c97 + c5 * c99) *
         be) /
        c1;
    const double c222 = c220 + c34 * c210 - c221 - c13 * c211 - c5 * c103;
    const double c223 = c103 - c5 * c165;
    const double c224 = -((c89 * c120) / c1 + c122 * c99);
    const double c225 = c224 + c6 * c89;
    const double c226 = c2 * c225;
    const double c227 = c91 * c196 + c181 - c78 * c200 - c185;
    const double c228 =
        ((-((c99 * c120) / c1 + c122 * c111) + c6 * c99) * be) / c1;
    const double c229 = c91 * c200 + c185 - c78 * c205 - c189;
    const double c230 = c226 + c34 * c227 - c228 - c13 * c229;
    const double c231 = c230 - c5 * c201;
    const double c232 = c201 - c5 * c180;
    const double c233 = c91 * c227 + c196 / c1 - c78 * c229 - c200 / c1;
    const double c234 = c227 - c5 * c196;
    const double c235 = c159 - c6 * c186;
    const double c236 = c186 - c6 * c51;
    const double c237 = c215 - c6 * c227;
    const double c238 = c227 - c6 * c94;
    const double c239 = c137 / c1;
    const double c240 = c135 * c138 + c136 / c1 - c122 * c146 - c239;
    const double c241 = c135 * c146 + c239 - c122 * c157 - c145 / c1;
    const double c242 = c240 - c6 * c138;
    const double c243 =
        (c88 - c98) / c21 - ((c193 * c120) / c1 + c122 * c197) + c6 * c193;
    const double c244 = c243 + c6 * c194;
    const double c245 = c2 * c244;
    const double c246 =
        (((c98 - c110) / c21 - ((c197 * c120) / c1 + c122 * c203) + c6 * c197 +
          c6 * c198) *
         be) /
        c1;
    const double c247 = c245 + c34 * c213 - c246 - c13 * c214;
    const double c248 = c247 - c6 * c201;
    const double c249 = c201 - c6 * c165;
    const double c250 = (2. * (c128 - c129)) / c21 -
                        ((c130 * c120) / c1 + c122 * c140) + c6 * c130 +
                        c6 * c131;
    const double c251 = c250 + c6 * c133;
    const double c252 = c2 * c251;
    const double c253 =
        (((2. * (c129 - c139)) / c21 - ((c140 * c120) / c1 + c122 * c153) +
          c6 * c140 + c6 * c141 + c6 * c143) *
         be) /
        c1;
    const double c254 = c252 + c34 * c240 - c253 - c13 * c241 - c6 * c147;
    const double c255 = c147 - c6 * c180;
    const double c256 = c91 * c240 - c78 * c241 - c6 * c213;
    const double c257 = c213 - c6 * c196;
    const double c258 = -((c84 * c120) / c1 + c122 * c85);
    const double c259 =
        c217 / c21 -
        ((c258 * c120) / c1 + c122 * (-((c85 * c120) / c1 + c122 * c95))) +
        c6 * c258 + c6 * (c258 + c6 * c84);
    const double c260 = -((c79 * c120) / c1 + c122 * c80) + c6 * c79;
    const double c261 = -((c87 * c120) / c1 + c122 * c97) + c6 * c87;
    const double c262 = c230 - c6 * c103;
    const double c263 = c206 - c6 * c170;
    const double gx200200 =
        c2 * c33 + c34 * c63 + (3. * c51) / c43 -
        (((2. * (c19 - c27)) / c21 - ((c28 * c11) / c1 + c13 * c67) + c4 * c28 +
          c4 * c52 + c4 * c53) *
         be) /
            c1 -
        c13 * (c2 * c53 + c34 * c61 + c62 - (c68 * be) / c1 -
               c13 * (c2 * c54 + c34 * c59 + c60 - (c69 * be) / c1 -
                      c13 * (c70 + c34 * c58 - c71 - c13 * c73) - c74) -
               c59 / c1) -
        (3. * c61) / c43 + c33 - c4 * c63 + c30 - c4 * (c63 + c32 - c4 * c51);
    const double gx200020 = c115 + c83 - c4 * c103 + c116 -
                            ((c117 * c76) / c1 + c78 * c118) + c5 * c117 +
                            c5 * c119 - c4 * (c103 + c89 - c4 * c94);
    const double gx200002 =
        c159 + c127 - c4 * c147 + c116 -
        ((c160 * c120) / c1 + c122 * (-((c19 * c120) / c1 + c122 * c27))) +
        c6 * c160 + c6 * (c160 + c6 * c16) - c4 * (c147 + c133 - c4 * c138);
    const double gx200110 = c175 + c162 - c4 * c170 +
                            -((c29 * c76) / c1 + c78 * c52) + c5 * c29 -
                            c4 * (c170 + c82 - c4 * c165);
    const double gx200101 = c190 + c177 - c4 * c186 +
                            -((c29 * c120) / c1 + c122 * c52) + c6 * c29 -
                            c4 * (c186 + c126 - c4 * c180);
    const double gx200011 = c206 + c192 - c4 * c201 +
                            -((c119 * c120) / c1 + c122 * (c118 + c5 * c19)) +
                            c6 * c119 - c4 * (c201 + c194 - c4 * c196);
    const double gx020200 = c207 - c5 * c208;
    const double gx020020 = c91 * c210 + (3. * c94) / c43 - c78 * c211 -
                            (3. * c102) / c43 - c5 * c210 - c5 * c212;
    const double gx020002 = c215 - c5 * c213 - c5 * c216;
    const double gx020110 = c222 - c5 * c223;
    const double gx020101 = c231 - c5 * c232;
    const double gx020011 = c233 - c5 * c227 - c5 * c234;
    const double gx002200 = c235 - c6 * c236;
    const double gx002020 = c237 - c6 * c238;
    const double gx002002 = c135 * c240 + (3. * c138) / c43 - c122 * c241 -
                            (3. * c146) / c43 - c6 * c240 - c6 * c242;
    const double gx002110 = c248 - c6 * c249;
    const double gx002101 = c254 - c6 * c255;
    const double gx002011 = c256 - c6 * c257;
    const double gx110200 = c175 - c5 * c63 + c161 - c4 * c208;
    const double gx110020 = c222 + c218 - c4 * c212;
    const double gx110002 = c247 - c5 * c147 + c259 - c4 * c216;
    const double gx110110 = c207 + c81 - c4 * c223;
    const double gx110101 = c206 - c5 * c186 + c260 - c4 * c232;
    const double gx110011 = c231 + c261 - c4 * c234;
    const double gx101200 = c190 - c6 * c63 + c176 - c4 * c236;
    const double gx101020 = c262 + c224 - c4 * c238;
    const double gx101002 = c254 + c250 - c4 * c242;
    const double gx101110 = c263 + c191 - c4 * c249;
    const double gx101101 = c235 + c125 - c4 * c255;
    const double gx101011 = c248 + c243 - c4 * c257;
    const double gx011200 = c263 - c5 * c236;
    const double gx011020 = c233 - c6 * c210 - c5 * c238;
    const double gx011002 = c256 - c5 * c242;
    const double gx011110 = c262 - c5 * c249;
    const double gx011101 = c248 - c5 * c255;
    const double gx011011 = c237 - c5 * c257;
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
    const double c264 = be * c78;
    const double c265 = c5 * c7;
    const double c266 = -((c14 * c264 - (c3 * c265) / c1) * c38) / c1;
    const double c267 = -((c17 * c264 - (c14 * c265) / c1) * c38) / c1;
    const double c268 = c34 * c266 - c13 * c267;
    const double c269 = c266 / c43;
    const double c270 = -((c25 * c264 - (c17 * c265) / c1) * c38) / c1;
    const double c271 = c34 * c267 - c13 * c270;
    const double c272 = c267 / c43;
    const double c273 = c34 * c268 + c269 - c13 * c271 - c272;
    const double c274 = -((c57 * c264 - (c25 * c265) / c1) * c38) / c1;
    const double c275 = c34 * c270 - c13 * c274;
    const double c276 = c270 / c43;
    const double c277 = c34 * c271 + c272 - c13 * c275 - c276;
    const double c278 = c271 / c1;
    const double c279 = c34 * c273 + c268 / c1 - c13 * c277 - c278;
    const double c280 = -((c72 * c264 - (c57 * c265) / c1) * c38) / c1;
    const double c281 = c274 / c43;
    const double c282 = c35 + c91 * c266 - c40 - c78 * c267;
    const double c283 = c46 + c91 * c267 - c47 - c78 * c270;
    const double c284 = c163 + c91 * c282 + c269 - c164 - c78 * c283 - c272;
    const double c285 = c55 + c91 * c270 - c56 - c78 * c274;
    const double c286 = c166 + c91 * c283 + c272 - c167 - c78 * c285 - c276;
    const double c287 = c34 * c284 - c13 * c286;
    const double c288 = c70 + c91 * c274 - c71 - c78 * c280;
    const double c289 = c172 + c91 * c285 + c276 - c174 - c78 * c288 - c281;
    const double c290 =
        c34 * c287 + c284 / c43 - c13 * (c34 * c286 - c13 * c289) - c286 / c43;
    const double c291 = c135 * c266 - c122 * c267;
    const double c292 = c135 * c267 - c122 * c270;
    const double c293 = c135 * c291 + c269 - c122 * c292 - c272;
    const double c294 = c135 * c270 - c122 * c274;
    const double c295 = c135 * c292 + c272 - c122 * c294 - c276;
    const double c296 = c34 * c293 - c13 * c295;
    const double c297 = c293 / c43;
    const double c298 = c135 * c274 - c122 * c280;
    const double c299 = c135 * c294 + c276 - c122 * c298 - c281;
    const double c300 = c295 / c43;
    const double c301 =
        c34 * c296 + c297 - c13 * (c34 * c295 - c13 * c299) - c300;
    const double c302 = c34 * c282 - c13 * c283;
    const double c303 = c34 * c283 - c13 * c285;
    const double c304 = c283 / c43;
    const double c305 = c34 * c302 + c282 / c43 - c13 * c303 - c304;
    const double c306 = c34 * c305 + c302 / c1 -
                        c13 * (c34 * c303 + c304 -
                               c13 * (c34 * c285 - c13 * c288) - c285 / c43) -
                        c303 / c1;
    const double c307 = c34 * c291 - c13 * c292;
    const double c308 = c291 / c43;
    const double c309 = c34 * c292 - c13 * c294;
    const double c310 = c292 / c43;
    const double c311 = c34 * c307 + c308 - c13 * c309 - c310;
    const double c312 = c294 / c43;
    const double c313 =
        c34 * c311 + c307 / c1 -
        c13 * (c34 * c309 + c310 - c13 * (c34 * c294 - c13 * c298) - c312) -
        c309 / c1;
    const double c314 = c178 + c91 * c291 - c179 - c78 * c292;
    const double c315 = c182 + c91 * c292 - c183 - c78 * c294;
    const double c316 = c34 * c314 - c13 * c315;
    const double c317 = c187 + c91 * c294 - c188 - c78 * c298;
    const double c318 =
        c34 * c316 + c314 / c43 - c13 * (c34 * c315 - c13 * c317) - c315 / c43;
    const double c319 = c290 + c162 - c5 * c305;
    const double c320 = c305 + c32 - c5 * c273;
    const double c321 = c283 / c1;
    const double c322 = c90 + c91 * c284 + c282 / c1 - c100 - c78 * c286 - c321;
    const double c323 =
        c107 + c91 * c286 + c321 - c112 - c78 * c289 - c285 / c1;
    const double c324 = c322 + c89 - c5 * c284;
    const double c325 = c134 + c91 * c293 - c144 - c78 * c295;
    const double c326 = c151 + c91 * c295 - c155 - c78 * c299;
    const double c327 = c245 + c91 * c325 + c297 - c246 - c78 * c326 - c300;
    const double c328 = c325 + c133 - c5 * c293;
    const double c329 = c34 * c322 - c13 * c323 + c83 - c5 * c287;
    const double c330 = c287 + c82 - c5 * c302;
    const double c331 = c195 + c91 * c314 + c308 - c199 - c78 * c315 - c310;
    const double c332 = c202 + c91 * c315 + c310 - c204 - c78 * c317 - c312;
    const double c333 = c34 * c331 - c13 * c332;
    const double c334 = c333 + c192 - c5 * c316;
    const double c335 = c316 + c126 - c5 * c307;
    const double c336 =
        c226 + c91 * c331 + c314 / c1 - c228 - c78 * c332 - c315 / c1;
    const double c337 = c331 + c194 - c5 * c314;
    const double c338 = c301 - c6 * c311;
    const double c339 = c311 - c6 * c273;
    const double c340 = c327 - c6 * c331;
    const double c341 = c331 - c6 * c284;
    const double c342 = c292 / c1;
    const double c343 = c135 * c293 + c291 / c1 - c122 * c295 - c342;
    const double c344 = c135 * c295 + c342 - c122 * c299 - c294 / c1;
    const double c345 = c343 - c6 * c293;
    const double c346 = c34 * c325 - c13 * c326;
    const double c347 = c346 - c6 * c316;
    const double c348 = c316 - c6 * c302;
    const double c349 = c34 * c343 - c13 * c344 - c6 * c296;
    const double c350 = c296 - c6 * c307;
    const double c351 = c252 + c91 * c343 - c253 - c78 * c344 - c6 * c325;
    const double c352 = c325 - c6 * c314;
    const double c353 = c333 - c6 * c287;
    const double c354 = c318 - c6 * c305;
    const double gy200200 =
        c34 * c279 + (3. * c273) / c43 -
        c13 * (c34 * c277 + c278 -
               c13 * (c34 * c275 + c276 - c13 * (c34 * c274 - c13 * c280) -
                      c281) -
               c275 / c1) -
        (3. * c277) / c43 - c4 * c279 - c4 * (c279 - c4 * c273);
    const double gy200020 = c290 - c4 * c287 - c4 * (c287 - c4 * c284);
    const double gy200002 = c301 - c4 * c296 - c4 * (c296 - c4 * c293);
    const double gy200110 = c306 - c4 * c305 - c4 * (c305 - c4 * c302);
    const double gy200101 = c313 - c4 * c311 - c4 * (c311 - c4 * c307);
    const double gy200011 = c318 - c4 * c316 - c4 * (c316 - c4 * c314);
    const double gy020200 = c319 + c161 - c5 * c320;
    const double gy020020 = c220 + c91 * c322 + (3. * c284) / c43 - c221 -
                            c78 * c323 - (3. * c286) / c43 + c219 - c5 * c322 +
                            c218 - c5 * c324;
    const double gy020002 = c327 + c244 - c5 * c325 + c259 - c5 * c328;
    const double gy020110 = c329 + c81 - c5 * c330;
    const double gy020101 = c334 + c260 - c5 * c335;
    const double gy020011 = c336 + c225 - c5 * c331 + c261 - c5 * c337;
    const double gy002200 = c338 - c6 * c339;
    const double gy002020 = c340 - c6 * c341;
    const double gy002002 = c135 * c343 + (3. * c293) / c43 - c122 * c344 -
                            (3. * c295) / c43 - c6 * c343 - c6 * c345;
    const double gy002110 = c347 - c6 * c348;
    const double gy002101 = c349 - c6 * c350;
    const double gy002011 = c351 - c6 * c352;
    const double gy110200 = c306 + c33 - c5 * c279 - c4 * c320;
    const double gy110020 = c329 - c4 * c324;
    const double gy110002 = c346 + c127 - c5 * c296 - c4 * c328;
    const double gy110110 = c319 - c4 * c330;
    const double gy110101 = c318 + c177 - c5 * c311 - c4 * c335;
    const double gy110011 = c334 - c4 * c337;
    const double gy101200 = c313 - c6 * c279 - c4 * c339;
    const double gy101020 = c353 - c4 * c341;
    const double gy101002 = c349 - c4 * c345;
    const double gy101110 = c354 - c4 * c348;
    const double gy101101 = c338 - c4 * c350;
    const double gy101011 = c347 - c4 * c352;
    const double gy011200 = c354 + c176 - c5 * c339;
    const double gy011020 = c336 - c6 * c322 + c224 - c5 * c341;
    const double gy011002 = c351 + c250 - c5 * c345;
    const double gy011110 = c353 + c191 - c5 * c348;
    const double gy011101 = c347 + c125 - c5 * c350;
    const double gy011011 = c340 + c243 - c5 * c352;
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
    const double c355 = be * c122;
    const double c356 = c6 * c7;
    const double c357 = -((c14 * c355 - (c3 * c356) / c1) * c38) / c1;
    const double c358 = -((c17 * c355 - (c14 * c356) / c1) * c38) / c1;
    const double c359 = c34 * c357 - c13 * c358;
    const double c360 = c357 / c43;
    const double c361 = -((c25 * c355 - (c17 * c356) / c1) * c38) / c1;
    const double c362 = c34 * c358 - c13 * c361;
    const double c363 = c358 / c43;
    const double c364 = c34 * c359 + c360 - c13 * c362 - c363;
    const double c365 = -((c57 * c355 - (c25 * c356) / c1) * c38) / c1;
    const double c366 = c34 * c361 - c13 * c365;
    const double c367 = c361 / c43;
    const double c368 = c34 * c362 + c363 - c13 * c366 - c367;
    const double c369 = c362 / c1;
    const double c370 = c34 * c364 + c359 / c1 - c13 * c368 - c369;
    const double c371 = -((c72 * c355 - (c57 * c356) / c1) * c38) / c1;
    const double c372 = c365 / c43;
    const double c373 = c91 * c357 - c78 * c358;
    const double c374 = c91 * c358 - c78 * c361;
    const double c375 = c91 * c373 + c360 - c78 * c374 - c363;
    const double c376 = c91 * c361 - c78 * c365;
    const double c377 = c91 * c374 + c363 - c78 * c376 - c367;
    const double c378 = c34 * c375 - c13 * c377;
    const double c379 = c91 * c365 - c78 * c371;
    const double c380 = c91 * c376 + c367 - c78 * c379 - c372;
    const double c381 =
        c34 * c378 + c375 / c43 - c13 * (c34 * c377 - c13 * c380) - c377 / c43;
    const double c382 = c35 + c135 * c357 - c40 - c122 * c358;
    const double c383 = c46 + c135 * c358 - c47 - c122 * c361;
    const double c384 = c178 + c135 * c382 + c360 - c179 - c122 * c383 - c363;
    const double c385 = c55 + c135 * c361 - c56 - c122 * c365;
    const double c386 = c182 + c135 * c383 + c363 - c183 - c122 * c385 - c367;
    const double c387 = c34 * c384 - c13 * c386;
    const double c388 = c384 / c43;
    const double c389 = c70 + c135 * c365 - c71 - c122 * c371;
    const double c390 = c187 + c135 * c385 + c367 - c188 - c122 * c389 - c372;
    const double c391 = c386 / c43;
    const double c392 =
        c34 * c387 + c388 - c13 * (c34 * c386 - c13 * c390) - c391;
    const double c393 = c34 * c373 - c13 * c374;
    const double c394 = c34 * c374 - c13 * c376;
    const double c395 = c374 / c43;
    const double c396 = c34 * c393 + c373 / c43 - c13 * c394 - c395;
    const double c397 = c34 * c396 + c393 / c1 -
                        c13 * (c34 * c394 + c395 -
                               c13 * (c34 * c376 - c13 * c379) - c376 / c43) -
                        c394 / c1;
    const double c398 = c34 * c382 - c13 * c383;
    const double c399 = c382 / c43;
    const double c400 = c34 * c383 - c13 * c385;
    const double c401 = c383 / c43;
    const double c402 = c34 * c398 + c399 - c13 * c400 - c401;
    const double c403 = c385 / c43;
    const double c404 =
        c34 * c402 + c398 / c1 -
        c13 * (c34 * c400 + c401 - c13 * (c34 * c385 - c13 * c389) - c403) -
        c400 / c1;
    const double c405 = c91 * c382 - c78 * c383;
    const double c406 = c91 * c383 - c78 * c385;
    const double c407 = c34 * c405 - c13 * c406;
    const double c408 = c91 * c385 - c78 * c389;
    const double c409 =
        c34 * c407 + c405 / c43 - c13 * (c34 * c406 - c13 * c408) - c406 / c43;
    const double c410 = c381 - c5 * c396;
    const double c411 = c396 - c5 * c364;
    const double c412 = c374 / c1;
    const double c413 = c91 * c375 + c373 / c1 - c78 * c377 - c412;
    const double c414 = c91 * c377 + c412 - c78 * c380 - c376 / c1;
    const double c415 = c413 - c5 * c375;
    const double c416 = c91 * c384 - c78 * c386;
    const double c417 = c91 * c386 - c78 * c390;
    const double c418 = c91 * c416 + c388 - c78 * c417 - c391;
    const double c419 = c416 - c5 * c384;
    const double c420 = c34 * c413 - c13 * c414 - c5 * c378;
    const double c421 = c378 - c5 * c393;
    const double c422 = c91 * c405 + c399 - c78 * c406 - c401;
    const double c423 = c91 * c406 + c401 - c78 * c408 - c403;
    const double c424 = c34 * c422 - c13 * c423;
    const double c425 = c424 - c5 * c407;
    const double c426 = c407 - c5 * c398;
    const double c427 = c91 * c422 + c405 / c1 - c78 * c423 - c406 / c1;
    const double c428 = c422 - c5 * c405;
    const double c429 = c392 + c177 - c6 * c402;
    const double c430 = c402 + c32 - c6 * c364;
    const double c431 = c418 + c225 - c6 * c422;
    const double c432 = c422 + c89 - c6 * c375;
    const double c433 = c383 / c1;
    const double c434 =
        c134 + c135 * c384 + c382 / c1 - c144 - c122 * c386 - c433;
    const double c435 =
        c151 + c135 * c386 + c433 - c155 - c122 * c390 - c385 / c1;
    const double c436 = c434 + c133 - c6 * c384;
    const double c437 = c34 * c416 - c13 * c417;
    const double c438 = c437 + c192 - c6 * c407;
    const double c439 = c407 + c82 - c6 * c393;
    const double c440 = c34 * c434 - c13 * c435 + c127 - c6 * c387;
    const double c441 = c387 + c126 - c6 * c398;
    const double c442 = c91 * c434 - c78 * c435 + c244 - c6 * c416;
    const double c443 = c416 + c194 - c6 * c405;
    const double c444 = c424 + c83 - c6 * c378;
    const double c445 = c409 + c162 - c6 * c396;
    const double gz200200 =
        c34 * c370 + (3. * c364) / c43 -
        c13 * (c34 * c368 + c369 -
               c13 * (c34 * c366 + c367 - c13 * (c34 * c365 - c13 * c371) -
                      c372) -
               c366 / c1) -
        (3. * c368) / c43 - c4 * c370 - c4 * (c370 - c4 * c364);
    const double gz200020 = c381 - c4 * c378 - c4 * (c378 - c4 * c375);
    const double gz200002 = c392 - c4 * c387 - c4 * (c387 - c4 * c384);
    const double gz200110 = c397 - c4 * c396 - c4 * (c396 - c4 * c393);
    const double gz200101 = c404 - c4 * c402 - c4 * (c402 - c4 * c398);
    const double gz200011 = c409 - c4 * c407 - c4 * (c407 - c4 * c405);
    const double gz020200 = c410 - c5 * c411;
    const double gz020020 = c91 * c413 + (3. * c375) / c43 - c78 * c414 -
                            (3. * c377) / c43 - c5 * c413 - c5 * c415;
    const double gz020002 = c418 - c5 * c416 - c5 * c419;
    const double gz020110 = c420 - c5 * c421;
    const double gz020101 = c425 - c5 * c426;
    const double gz020011 = c427 - c5 * c422 - c5 * c428;
    const double gz002200 = c429 + c176 - c6 * c430;
    const double gz002020 = c431 + c224 - c6 * c432;
    const double gz002002 = c252 + c135 * c434 + (3. * c384) / c43 - c253 -
                            c122 * c435 - (3. * c386) / c43 + c251 - c6 * c434 +
                            c250 - c6 * c436;
    const double gz002110 = c438 + c191 - c6 * c439;
    const double gz002101 = c440 + c125 - c6 * c441;
    const double gz002011 = c442 + c243 - c6 * c443;
    const double gz110200 = c397 - c5 * c370 - c4 * c411;
    const double gz110020 = c420 - c4 * c415;
    const double gz110002 = c437 - c5 * c387 - c4 * c419;
    const double gz110110 = c410 - c4 * c421;
    const double gz110101 = c409 - c5 * c402 - c4 * c426;
    const double gz110011 = c425 - c4 * c428;
    const double gz101200 = c404 + c33 - c6 * c370 - c4 * c430;
    const double gz101020 = c444 - c4 * c432;
    const double gz101002 = c440 - c4 * c436;
    const double gz101110 = c445 - c4 * c439;
    const double gz101101 = c429 - c4 * c441;
    const double gz101011 = c438 - c4 * c443;
    const double gz011200 = c445 - c5 * c430;
    const double gz011020 = c427 + c219 - c6 * c413 - c5 * c432;
    const double gz011002 = c442 - c5 * c436;
    const double gz011110 = c444 - c5 * c439;
    const double gz011101 = c438 - c5 * c441;
    const double gz011011 = c431 - c5 * c443;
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
