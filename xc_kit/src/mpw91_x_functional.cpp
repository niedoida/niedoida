/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated file, do not modify
#include "xc_kit/xc_functionals.hpp"

#include <cmath>
#include <limits>

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated, do not modify
namespace niedoida {
    namespace xc {
        XCFunctionalData mpw91_x_functional(
            double rhoa, double rhob,
            double gammaaa, double gammaab, double gammabb,
            unsigned n)
        {
            const double eps = std::numeric_limits<double>::epsilon();
            // gamma_aa, gamma_ab and gamma_bb are products of two density
            // gradients, so they count as zero below eps^2, where the
            // gradients are below eps, as the densities are in the guards
            // by eps.  Far from the nuclei gamma drops below eps while the
            // derivatives with respect to it stay large (those of B88 grow
            // like 1/|grad rho|): guarding them by eps left the potential
            // short of the derivative of the energy.
            const double eps_gamma = eps * eps;
            const double Pi = 3.1415926535897932384626433832795028842;

            XCFunctionalData result;

            if (rhoa + rhob < 2 * eps)
                return result;

            // The derivatives share their subexpressions, so the variables
            // of each order serve the higher orders too.  They are computed
            // whatever the guards on the derivatives: those keep only the
            // derivatives with respect to a density below eps, or a gamma
            // below eps_gamma, zero, and the variables only they need may
            // come out infinite or NaN, unused.

            // Value of the functional itself

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = std::pow(rhob, c1);
            const double c4 = 1. / 3.;
            const double c5 = 3. * std::pow(6. / Pi, c4);
            const double c6 = std::sqrt(gammaaa);
            const double c7 = rhoa + 1e-16;
            const double c8 = std::pow(c7, c1);
            const double c9 = c6 / c8;
            const double c10 = std::pow(c9, 2);
            const double c11 = 0.00426 - 5. * std::pow(36. * Pi, -5. / 3.);
            const double c12 = c11 * c10;
            const double c13 = std::exp( - 1.6455 * c10);
            const double c14 = std::pow(c9, 3.72);
            const double c15 = 0.00426 * c10 - c12 * c13 - 0.000001 * c14;
            const double c16 = c2 * c15;
            const double c17 = std::asinh(c9);
            const double c18 = 0.02556 * c6;
            const double c19 = c17 * c18;
            const double c20 = std::pow(4 * Pi, c4);
            const double c21 = std::pow(3., c1);
            const double c22 = c19 / c8 + ( 0.000002 * c14 * c20)  / c21 + 1;
            const double c23 = std::sqrt(gammabb);
            const double c24 = rhob + 1e-16;
            const double c25 = std::pow(c24, c1);
            const double c26 = c23 / c25;
            const double c27 = std::pow(c26, 2);
            const double c28 = c11 * c27;
            const double c29 = std::exp( - 1.6455 * c27);
            const double c30 = std::pow(c26, 3.72);
            const double c31 = 0.00426 * c27 - c28 * c29 - 0.000001 * c30;
            const double c32 = c3 * c31;
            const double c33 = std::asinh(c26);
            const double c34 = 0.02556 * c23;
            const double c35 = c33 * c34;
            const double c36 = c35 / c25 + ( 0.000002 * c30 * c20)  / c21 + 1;
            result.e =  - ( ( ( c2 + c3)  * c5)  / 4. + c16 / c22 + c32 / c36) ;


            if (n < 1)
                return result;

            // First derivatives

            const double c37 = c1 - 1;
            const double c38 = c1 * std::pow(rhoa, c37);
            const double c39 = c1 * std::pow(c7, c37);
            const double c40 =  - c39 * c6;
            const double c41 = std::pow(c8, 2);
            const double c42 = c40 / c41;
            const double c43 = 2 * c9 * c42;
            const double c44 = c11 * c43;
            const double c45 =  - 1.6455 * c43;
            const double c46 = c13 * c45;
            const double c47 = std::pow(c9, 2.72);
            const double c48 = 3.72 * c47 * c42;
            const double c49 = 0.00426 * c43 - ( c13 * c44 + c12 * c46)  - 0.000001 * c48;
            const double c50 = c15 * c38 + c2 * c49;
            const double c51 = std::sqrt(c10 + 1);
            const double c52 = c42 / c51;
            const double c53 = c18 * c52;
            const double c54 = c39 * c19;
            const double c55 = c53 / c8 - c54 / c41 + ( 0.000002 * c20 * c48)  / c21;
            const double c56 = c55 * c16;
            const double c57 = std::pow(c22, 2);
            const double c58 = c1 * std::pow(rhob, c37);
            const double c59 = c1 * std::pow(c24, c37);
            const double c60 =  - c59 * c23;
            const double c61 = std::pow(c25, 2);
            const double c62 = c60 / c61;
            const double c63 = 2 * c26 * c62;
            const double c64 = c11 * c63;
            const double c65 =  - 1.6455 * c63;
            const double c66 = c29 * c65;
            const double c67 = std::pow(c26, 2.72);
            const double c68 = 3.72 * c67 * c62;
            const double c69 = 0.00426 * c63 - ( c29 * c64 + c28 * c66)  - 0.000001 * c68;
            const double c70 = c31 * c58 + c3 * c69;
            const double c71 = std::sqrt(c27 + 1);
            const double c72 = c62 / c71;
            const double c73 = c34 * c72;
            const double c74 = c59 * c35;
            const double c75 = c73 / c25 - c74 / c61 + ( 0.000002 * c20 * c68)  / c21;
            const double c76 = c75 * c32;
            const double c77 = std::pow(c36, 2);
            const double c78 = 2 * c6;
            const double c79 = 1 / c78;
            const double c80 = c79 / c8;
            const double c81 = 2 * c9 * c80;
            const double c82 = c11 * c81;
            const double c83 =  - 1.6455 * c81;
            const double c84 = c13 * c83;
            const double c85 = 3.72 * c47 * c80;
            const double c86 = 0.00426 * c81 - ( c13 * c82 + c12 * c84)  - 0.000001 * c85;
            const double c87 = c2 * c86;
            const double c88 = c80 / c51;
            const double c89 = 0.02556 * c79;
            const double c90 = c18 * c88 + c17 * c89;
            const double c91 = c90 / c8 + ( 0.000002 * c20 * c85)  / c21;
            const double c92 = c91 * c16;
            const double c93 = 2 * c23;
            const double c94 = 1 / c93;
            const double c95 = c94 / c25;
            const double c96 = 2 * c26 * c95;
            const double c97 = c11 * c96;
            const double c98 =  - 1.6455 * c96;
            const double c99 = c29 * c98;
            const double c100 = 3.72 * c67 * c95;
            const double c101 = 0.00426 * c96 - ( c29 * c97 + c28 * c99)  - 0.000001 * c100;
            const double c102 = c3 * c101;
            const double c103 = c95 / c71;
            const double c104 = 0.02556 * c94;
            const double c105 = c34 * c103 + c33 * c104;
            const double c106 = c105 / c25 + ( 0.000002 * c20 * c100)  / c21;
            const double c107 = c106 * c32;
            if (rhoa >= eps)
                result.de_dra =  - ( ( c5 * c38)  / 4. + c50 / c22 - c56 / c57) ;
            if (rhob >= eps)
                result.de_drb =  - ( ( c5 * c58)  / 4. + c70 / c36 - c76 / c77) ;
            if (gammaaa >= eps_gamma)
                result.de_dgaa =  - ( c87 / c22 - c92 / c57) ;
            if (gammabb >= eps_gamma)
                result.de_dgbb =  - ( c102 / c36 - c107 / c77) ;


            if (n < 2)
                return result;

            // Second derivatives

            const double c108 = c37 - 1;
            const double c109 = c1 * c37 * std::pow(rhoa, c108);
            const double c110 = c1 * c37 * std::pow(c7, c108);
            const double c111 =  - c6 * c110;
            const double c112 = 2 * c8 * c39;
            const double c113 = c112 * c40;
            const double c114 = std::pow(c41, 2);
            const double c115 = c111 / c41 - c113 / c114;
            const double c116 = 2 * ( std::pow(c42, 2) + c9 * c115) ;
            const double c117 = c11 * c116;
            const double c118 =  - 1.6455 * c116;
            const double c119 = c45 * c46 + c13 * c118;
            const double c120 = std::pow(c9, 1.72);
            const double c121 = 2.72 * c120 * c42;
            const double c122 = 3.72 * ( c42 * c121 + c47 * c115) ;
            const double c123 = 0.00426 * c116 - ( c44 * c46 + c13 * c117 + c46 * c44 + c12 * c119)  - 0.000001 * c122;
            const double c124 = c38 * c49 + c15 * c109 + c49 * c38 + c2 * c123;
            const double c125 = c55 * c50;
            const double c126 = 2 * c51;
            const double c127 = c43 / c126;
            const double c128 = c127 * c42;
            const double c129 = std::pow(c51, 2);
            const double c130 = c115 / c51 - c128 / c129;
            const double c131 = c18 * c130;
            const double c132 = c39 * c53;
            const double c133 = c19 * c110 + c132;
            const double c134 = c112 * c54;
            const double c135 = c131 / c8 - c132 / c41 - ( c133 / c41 - c134 / c114)  + ( 0.000002 * c20 * c122)  / c21;
            const double c136 = c16 * c135 + c125;
            const double c137 = 2 * c22 * c55;
            const double c138 = c137 * c56;
            const double c139 = std::pow(c57, 2);
            const double c140 =  - c39 * c79;
            const double c141 = c140 / c41;
            const double c142 = 2 * ( c42 * c80 + c9 * c141) ;
            const double c143 = c11 * c142;
            const double c144 =  - 1.6455 * c142;
            const double c145 = c45 * c84 + c13 * c144;
            const double c146 = 2.72 * c120 * c80;
            const double c147 = 3.72 * ( c42 * c146 + c47 * c141) ;
            const double c148 = 0.00426 * c142 - ( c44 * c84 + c13 * c143 + c46 * c82 + c12 * c145)  - 0.000001 * c147;
            const double c149 = c38 * c86 + c2 * c148;
            const double c150 = c91 * c50;
            const double c151 = c81 / c126;
            const double c152 = c151 * c42;
            const double c153 = c141 / c51 - c152 / c129;
            const double c154 = c52 * c89 + c18 * c153;
            const double c155 = c39 * c90;
            const double c156 = c154 / c8 - c155 / c41 + ( 0.000002 * c20 * c147)  / c21;
            const double c157 = c16 * c156 + c55 * c87;
            const double c158 = 2 * c22 * c91;
            const double c159 = c158 * c56;
            const double c160 = c1 * c37 * std::pow(rhob, c108);
            const double c161 = c1 * c37 * std::pow(c24, c108);
            const double c162 =  - c23 * c161;
            const double c163 = 2 * c25 * c59;
            const double c164 = c163 * c60;
            const double c165 = std::pow(c61, 2);
            const double c166 = c162 / c61 - c164 / c165;
            const double c167 = 2 * ( std::pow(c62, 2) + c26 * c166) ;
            const double c168 = c11 * c167;
            const double c169 =  - 1.6455 * c167;
            const double c170 = c65 * c66 + c29 * c169;
            const double c171 = std::pow(c26, 1.72);
            const double c172 = 2.72 * c171 * c62;
            const double c173 = 3.72 * ( c62 * c172 + c67 * c166) ;
            const double c174 = 0.00426 * c167 - ( c64 * c66 + c29 * c168 + c66 * c64 + c28 * c170)  - 0.000001 * c173;
            const double c175 = c58 * c69 + c31 * c160 + c69 * c58 + c3 * c174;
            const double c176 = c75 * c70;
            const double c177 = 2 * c71;
            const double c178 = c63 / c177;
            const double c179 = c178 * c62;
            const double c180 = std::pow(c71, 2);
            const double c181 = c166 / c71 - c179 / c180;
            const double c182 = c34 * c181;
            const double c183 = c59 * c73;
            const double c184 = c35 * c161 + c183;
            const double c185 = c163 * c74;
            const double c186 = c182 / c25 - c183 / c61 - ( c184 / c61 - c185 / c165)  + ( 0.000002 * c20 * c173)  / c21;
            const double c187 = c32 * c186 + c176;
            const double c188 = 2 * c36 * c75;
            const double c189 = c188 * c76;
            const double c190 = std::pow(c77, 2);
            const double c191 =  - c59 * c94;
            const double c192 = c191 / c61;
            const double c193 = 2 * ( c62 * c95 + c26 * c192) ;
            const double c194 = c11 * c193;
            const double c195 =  - 1.6455 * c193;
            const double c196 = c65 * c99 + c29 * c195;
            const double c197 = 2.72 * c171 * c95;
            const double c198 = 3.72 * ( c62 * c197 + c67 * c192) ;
            const double c199 = 0.00426 * c193 - ( c64 * c99 + c29 * c194 + c66 * c97 + c28 * c196)  - 0.000001 * c198;
            const double c200 = c58 * c101 + c3 * c199;
            const double c201 = c106 * c70;
            const double c202 = c96 / c177;
            const double c203 = c202 * c62;
            const double c204 = c192 / c71 - c203 / c180;
            const double c205 = c72 * c104 + c34 * c204;
            const double c206 = c59 * c105;
            const double c207 = c205 / c25 - c206 / c61 + ( 0.000002 * c20 * c198)  / c21;
            const double c208 = c32 * c207 + c75 * c102;
            const double c209 = 2 * c36 * c106;
            const double c210 = c209 * c76;
            const double c211 = 2 * c79;
            const double c212 =  - c211;
            const double c213 = std::pow(c78, 2);
            const double c214 = c212 / c213;
            const double c215 = c214 / c8;
            const double c216 = 2 * ( std::pow(c80, 2) + c9 * c215) ;
            const double c217 = c11 * c216;
            const double c218 =  - 1.6455 * c216;
            const double c219 = c83 * c84 + c13 * c218;
            const double c220 = 3.72 * ( c80 * c146 + c47 * c215) ;
            const double c221 = 0.00426 * c216 - ( c82 * c84 + c13 * c217 + c84 * c82 + c12 * c219)  - 0.000001 * c220;
            const double c222 = c2 * c221;
            const double c223 = c91 * c87;
            const double c224 = c151 * c80;
            const double c225 = c215 / c51 - c224 / c129;
            const double c226 = 0.02556 * c214;
            const double c227 = c88 * c89 + c18 * c225 + c89 * c88 + c17 * c226;
            const double c228 = c227 / c8 + ( 0.000002 * c20 * c220)  / c21;
            const double c229 = c16 * c228 + c223;
            const double c230 = c158 * c92;
            const double c231 = 2 * c94;
            const double c232 =  - c231;
            const double c233 = std::pow(c93, 2);
            const double c234 = c232 / c233;
            const double c235 = c234 / c25;
            const double c236 = 2 * ( std::pow(c95, 2) + c26 * c235) ;
            const double c237 = c11 * c236;
            const double c238 =  - 1.6455 * c236;
            const double c239 = c98 * c99 + c29 * c238;
            const double c240 = 3.72 * ( c95 * c197 + c67 * c235) ;
            const double c241 = 0.00426 * c236 - ( c97 * c99 + c29 * c237 + c99 * c97 + c28 * c239)  - 0.000001 * c240;
            const double c242 = c3 * c241;
            const double c243 = c106 * c102;
            const double c244 = c202 * c95;
            const double c245 = c235 / c71 - c244 / c180;
            const double c246 = 0.02556 * c234;
            const double c247 = c103 * c104 + c34 * c245 + c104 * c103 + c33 * c246;
            const double c248 = c247 / c25 + ( 0.000002 * c20 * c240)  / c21;
            const double c249 = c32 * c248 + c243;
            const double c250 = c209 * c107;
            if (rhoa >= eps)
                result.d2e_drara =  - ( ( c5 * c109)  / 4. + c124 / c22 - c125 / c57 - ( c136 / c57 - c138 / c139) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa =  - ( c149 / c22 - c150 / c57 - ( c157 / c57 - c159 / c139) ) ;
            if (rhob >= eps)
                result.d2e_drbrb =  - ( ( c5 * c160)  / 4. + c175 / c36 - c176 / c77 - ( c187 / c77 - c189 / c190) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb =  - ( c200 / c36 - c201 / c77 - ( c208 / c77 - c210 / c190) ) ;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa =  - ( c222 / c22 - c223 / c57 - ( c229 / c57 - c230 / c139) ) ;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb =  - ( c242 / c36 - c243 / c77 - ( c249 / c77 - c250 / c190) ) ;


            if (n < 3)
                return result;

            // Third derivatives

            const double c251 = c108 - 1;
            const double c252 = c1 * c37 * c108 * std::pow(rhoa, c251);
            const double c253 = c49 * c109;
            const double c254 = c38 * c123;
            const double c255 = c1 * c37 * c108 * std::pow(c7, c251);
            const double c256 = c112 * c111;
            const double c257 = 2 * ( std::pow(c39, 2) + c8 * c110) ;
            const double c258 = 2 * c41 * c112;
            const double c259 = std::pow(c114, 2);
            const double c260 = (  - c6 * c255)  / c41 - c256 / c114 - ( ( c40 * c257 + c256)  / c114 - ( c258 * c113)  / c259) ;
            const double c261 = 2 * ( 2 * c42 * c115 + c115 * c42 + c9 * c260) ;
            const double c262 = c46 * c117;
            const double c263 = c44 * c119;
            const double c264 = std::pow(c9, 0.72);
            const double c265 = 3.72 * ( c121 * c115 + c42 * 2.72 * ( c42 * 1.72 * c264 * c42 + c120 * c115)  + c115 * c121 + c47 * c260) ;
            const double c266 = c55 * c124;
            const double c267 = c50 * c135 + c266;
            const double c268 = c127 * c115;
            const double c269 = std::pow(c126, 2);
            const double c270 = std::pow(c129, 2);
            const double c271 = c39 * c131;
            const double c272 = c53 * c110 + c271;
            const double c273 = c112 * c133;
            const double c274 = c137 * c136;
            const double c275 = std::pow(c139, 2);
            const double c276 = c38 * c148;
            const double c277 = (  - c110 * c79)  / c41 - ( c112 * c140)  / c114;
            const double c278 = 2 * ( 2 * c42 * c141 + c115 * c80 + c9 * c277) ;
            const double c279 = c46 * c143;
            const double c280 = c44 * c145;
            const double c281 = 1.72 * c264 * c80;
            const double c282 = 3.72 * ( c121 * c141 + c42 * 2.72 * ( c42 * c281 + c120 * c141)  + c115 * c146 + c47 * c277) ;
            const double c283 = c50 * c156 + c55 * c149;
            const double c284 = 2 * c151;
            const double c285 = 2 * c51 * c151;
            const double c286 = c39 * c154;
            const double c287 = 2 * c57 * c158;
            const double c288 = (  - c39 * c214)  / c41;
            const double c289 = 2 * ( c80 * c141 + c42 * c215 + c141 * c80 + c9 * c288) ;
            const double c290 = 2.72 * ( c80 * c281 + c120 * c215) ;
            const double c291 = 3.72 * ( c146 * c141 + c42 * c290 + c141 * c146 + c47 * c288) ;
            const double c292 = c91 * c149;
            const double c293 = c151 * c141;
            const double c294 = c216 / c126 - ( c284 * c81)  / c269;
            const double c295 = c158 * c157;
            const double c296 = 2 * ( std::pow(c91, 2) + c22 * c228) ;
            const double c297 = c1 * c37 * c108 * std::pow(rhob, c251);
            const double c298 = c69 * c160;
            const double c299 = c58 * c174;
            const double c300 = c1 * c37 * c108 * std::pow(c24, c251);
            const double c301 = c163 * c162;
            const double c302 = 2 * ( std::pow(c59, 2) + c25 * c161) ;
            const double c303 = 2 * c61 * c163;
            const double c304 = std::pow(c165, 2);
            const double c305 = (  - c23 * c300)  / c61 - c301 / c165 - ( ( c60 * c302 + c301)  / c165 - ( c303 * c164)  / c304) ;
            const double c306 = 2 * ( 2 * c62 * c166 + c166 * c62 + c26 * c305) ;
            const double c307 = c66 * c168;
            const double c308 = c64 * c170;
            const double c309 = std::pow(c26, 0.72);
            const double c310 = 3.72 * ( c172 * c166 + c62 * 2.72 * ( c62 * 1.72 * c309 * c62 + c171 * c166)  + c166 * c172 + c67 * c305) ;
            const double c311 = c75 * c175;
            const double c312 = c70 * c186 + c311;
            const double c313 = c178 * c166;
            const double c314 = std::pow(c177, 2);
            const double c315 = std::pow(c180, 2);
            const double c316 = c59 * c182;
            const double c317 = c73 * c161 + c316;
            const double c318 = c163 * c184;
            const double c319 = c188 * c187;
            const double c320 = std::pow(c190, 2);
            const double c321 = c58 * c199;
            const double c322 = (  - c161 * c94)  / c61 - ( c163 * c191)  / c165;
            const double c323 = 2 * ( 2 * c62 * c192 + c166 * c95 + c26 * c322) ;
            const double c324 = c66 * c194;
            const double c325 = c64 * c196;
            const double c326 = 1.72 * c309 * c95;
            const double c327 = 3.72 * ( c172 * c192 + c62 * 2.72 * ( c62 * c326 + c171 * c192)  + c166 * c197 + c67 * c322) ;
            const double c328 = c70 * c207 + c75 * c200;
            const double c329 = 2 * c202;
            const double c330 = 2 * c71 * c202;
            const double c331 = c59 * c205;
            const double c332 = 2 * c77 * c209;
            const double c333 = (  - c59 * c234)  / c61;
            const double c334 = 2 * ( c95 * c192 + c62 * c235 + c192 * c95 + c26 * c333) ;
            const double c335 = 2.72 * ( c95 * c326 + c171 * c235) ;
            const double c336 = 3.72 * ( c197 * c192 + c62 * c335 + c192 * c197 + c67 * c333) ;
            const double c337 = c106 * c200;
            const double c338 = c202 * c192;
            const double c339 = c236 / c177 - ( c329 * c96)  / c314;
            const double c340 = c209 * c208;
            const double c341 = 2 * ( std::pow(c106, 2) + c36 * c248) ;
            const double c342 = (  - 2 * c214)  / c213 - ( 2 * c78 * c211 * c212)  / std::pow(c213, 2);
            const double c343 = c342 / c8;
            const double c344 = 2 * ( 2 * c80 * c215 + c215 * c80 + c9 * c343) ;
            const double c345 = c84 * c217;
            const double c346 = c82 * c219;
            const double c347 = 3.72 * ( c146 * c215 + c80 * c290 + c215 * c146 + c47 * c343) ;
            const double c348 = c91 * c222;
            const double c349 = c87 * c228 + c348;
            const double c350 = c89 * c225;
            const double c351 = c88 * c226;
            const double c352 = c151 * c215;
            const double c353 = c158 * c229;
            const double c354 = (  - 2 * c234)  / c233 - ( 2 * c93 * c231 * c232)  / std::pow(c233, 2);
            const double c355 = c354 / c25;
            const double c356 = 2 * ( 2 * c95 * c235 + c235 * c95 + c26 * c355) ;
            const double c357 = c99 * c237;
            const double c358 = c97 * c239;
            const double c359 = 3.72 * ( c197 * c235 + c95 * c335 + c235 * c197 + c67 * c355) ;
            const double c360 = c106 * c242;
            const double c361 = c102 * c248 + c360;
            const double c362 = c104 * c245;
            const double c363 = c103 * c246;
            const double c364 = c202 * c235;
            const double c365 = c209 * c249;
            if (rhoa >= eps)
                result.d3e_drarara =  - ( ( c5 * c252)  / 4. + ( c253 + c254 + c109 * c49 + c15 * c252 + c254 + c253 + c123 * c38 + c2 * ( 0.00426 * c261 - ( c262 + c263 + c117 * c46 + c13 * c11 * c261 + c263 + c262 + c119 * c44 + c12 * ( c46 * c118 + c45 * c119 + c118 * c46 + c13 * (  - 1.6455 * c261) ) )  - 0.000001 * c265) )  / c22 - c266 / c57 - ( c267 / c57 - ( c137 * c125)  / c139)  - ( ( c135 * c50 + c16 * ( ( c18 * ( c260 / c51 - c268 / c129 - ( ( c42 * ( c116 / c126 - ( 2 * c127 * c43)  / c269)  + c268)  / c129 - ( 2 * c51 * c127 * c128)  / c270) ) )  / c8 - c271 / c41 - ( c272 / c41 - ( c112 * c132)  / c114)  - ( ( c110 * c53 + c19 * c255 + c272)  / c41 - c273 / c114 - ( ( c54 * c257 + c273)  / c114 - ( c258 * c134)  / c259) )  + ( 0.000002 * c20 * c265)  / c21)  + c267)  / c57 - c274 / c139 - ( ( c56 * 2 * ( std::pow(c55, 2) + c22 * c135)  + c274)  / c139 - ( 2 * c57 * c137 * c138)  / c275) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa =  - ( ( c276 + c109 * c86 + c276 + c2 * ( 0.00426 * c278 - ( c279 + c280 + c117 * c84 + c13 * c11 * c278 + c280 + c279 + c119 * c82 + c12 * ( c46 * c144 + c45 * c145 + c118 * c84 + c13 * (  - 1.6455 * c278) ) )  - 0.000001 * c282) )  / c22 - ( c91 * c124)  / c57 - ( c283 / c57 - ( c158 * c125)  / c139)  - ( ( c135 * c87 + c16 * ( ( c130 * c89 + c18 * ( c277 / c51 - ( c151 * c115)  / c129 - ( ( c42 * ( c142 / c126 - ( c284 * c43)  / c269)  + c127 * c141)  / c129 - ( c285 * c128)  / c270) ) )  / c8 - c286 / c41 - ( ( c110 * c90 + c286)  / c41 - ( c112 * c155)  / c114)  + ( 0.000002 * c20 * c282)  / c21)  + c283)  / c57 - ( c158 * c136)  / c139 - ( ( c56 * 2 * ( c55 * c91 + c22 * c156)  + c137 * c157)  / c139 - ( c287 * c138)  / c275) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa =  - ( ( c38 * c221 + c2 * ( 0.00426 * c289 - ( c84 * c143 + c44 * c219 + c143 * c84 + c13 * c11 * c289 + c82 * c145 + c46 * c217 + c145 * c82 + c12 * ( c84 * c144 + c45 * c219 + c144 * c84 + c13 * (  - 1.6455 * c289) ) )  - 0.000001 * c291) )  / c22 - c292 / c57 - ( ( c50 * c228 + c292)  / c57 - ( c158 * c150)  / c139)  - ( ( c156 * c87 + c16 * ( ( c89 * c153 + c52 * c226 + c153 * c89 + c18 * ( c288 / c51 - c293 / c129 - ( ( c42 * c294 + c293)  / c129 - ( c285 * c152)  / c270) ) )  / c8 - ( c39 * c227)  / c41 + ( 0.000002 * c20 * c291)  / c21)  + c87 * c156 + c55 * c222)  / c57 - c295 / c139 - ( ( c56 * c296 + c295)  / c139 - ( c287 * c159)  / c275) ) ) ;
            if (rhob >= eps)
                result.d3e_drbrbrb =  - ( ( c5 * c297)  / 4. + ( c298 + c299 + c160 * c69 + c31 * c297 + c299 + c298 + c174 * c58 + c3 * ( 0.00426 * c306 - ( c307 + c308 + c168 * c66 + c29 * c11 * c306 + c308 + c307 + c170 * c64 + c28 * ( c66 * c169 + c65 * c170 + c169 * c66 + c29 * (  - 1.6455 * c306) ) )  - 0.000001 * c310) )  / c36 - c311 / c77 - ( c312 / c77 - ( c188 * c176)  / c190)  - ( ( c186 * c70 + c32 * ( ( c34 * ( c305 / c71 - c313 / c180 - ( ( c62 * ( c167 / c177 - ( 2 * c178 * c63)  / c314)  + c313)  / c180 - ( 2 * c71 * c178 * c179)  / c315) ) )  / c25 - c316 / c61 - ( c317 / c61 - ( c163 * c183)  / c165)  - ( ( c161 * c73 + c35 * c300 + c317)  / c61 - c318 / c165 - ( ( c74 * c302 + c318)  / c165 - ( c303 * c185)  / c304) )  + ( 0.000002 * c20 * c310)  / c21)  + c312)  / c77 - c319 / c190 - ( ( c76 * 2 * ( std::pow(c75, 2) + c36 * c186)  + c319)  / c190 - ( 2 * c77 * c188 * c189)  / c320) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb =  - ( ( c321 + c160 * c101 + c321 + c3 * ( 0.00426 * c323 - ( c324 + c325 + c168 * c99 + c29 * c11 * c323 + c325 + c324 + c170 * c97 + c28 * ( c66 * c195 + c65 * c196 + c169 * c99 + c29 * (  - 1.6455 * c323) ) )  - 0.000001 * c327) )  / c36 - ( c106 * c175)  / c77 - ( c328 / c77 - ( c209 * c176)  / c190)  - ( ( c186 * c102 + c32 * ( ( c181 * c104 + c34 * ( c322 / c71 - ( c202 * c166)  / c180 - ( ( c62 * ( c193 / c177 - ( c329 * c63)  / c314)  + c178 * c192)  / c180 - ( c330 * c179)  / c315) ) )  / c25 - c331 / c61 - ( ( c161 * c105 + c331)  / c61 - ( c163 * c206)  / c165)  + ( 0.000002 * c20 * c327)  / c21)  + c328)  / c77 - ( c209 * c187)  / c190 - ( ( c76 * 2 * ( c75 * c106 + c36 * c207)  + c188 * c208)  / c190 - ( c332 * c189)  / c320) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb =  - ( ( c58 * c241 + c3 * ( 0.00426 * c334 - ( c99 * c194 + c64 * c239 + c194 * c99 + c29 * c11 * c334 + c97 * c196 + c66 * c237 + c196 * c97 + c28 * ( c99 * c195 + c65 * c239 + c195 * c99 + c29 * (  - 1.6455 * c334) ) )  - 0.000001 * c336) )  / c36 - c337 / c77 - ( ( c70 * c248 + c337)  / c77 - ( c209 * c201)  / c190)  - ( ( c207 * c102 + c32 * ( ( c104 * c204 + c72 * c246 + c204 * c104 + c34 * ( c333 / c71 - c338 / c180 - ( ( c62 * c339 + c338)  / c180 - ( c330 * c203)  / c315) ) )  / c25 - ( c59 * c247)  / c61 + ( 0.000002 * c20 * c336)  / c21)  + c102 * c207 + c75 * c242)  / c77 - c340 / c190 - ( ( c76 * c341 + c340)  / c190 - ( c332 * c210)  / c320) ) ) ;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa =  - ( ( c2 * ( 0.00426 * c344 - ( c345 + c346 + c217 * c84 + c13 * c11 * c344 + c346 + c345 + c219 * c82 + c12 * ( c84 * c218 + c83 * c219 + c218 * c84 + c13 * (  - 1.6455 * c344) ) )  - 0.000001 * c347) )  / c22 - c348 / c57 - ( c349 / c57 - ( c158 * c223)  / c139)  - ( ( c228 * c87 + c16 * ( ( c350 + c351 + c225 * c89 + c18 * ( c343 / c51 - c352 / c129 - ( ( c80 * c294 + c352)  / c129 - ( c285 * c224)  / c270) )  + c351 + c350 + c226 * c88 + c17 * 0.02556 * c342)  / c8 + ( 0.000002 * c20 * c347)  / c21)  + c349)  / c57 - c353 / c139 - ( ( c92 * c296 + c353)  / c139 - ( c287 * c230)  / c275) ) ) ;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb =  - ( ( c3 * ( 0.00426 * c356 - ( c357 + c358 + c237 * c99 + c29 * c11 * c356 + c358 + c357 + c239 * c97 + c28 * ( c99 * c238 + c98 * c239 + c238 * c99 + c29 * (  - 1.6455 * c356) ) )  - 0.000001 * c359) )  / c36 - c360 / c77 - ( c361 / c77 - ( c209 * c243)  / c190)  - ( ( c248 * c102 + c32 * ( ( c362 + c363 + c245 * c104 + c34 * ( c355 / c71 - c364 / c180 - ( ( c95 * c339 + c364)  / c180 - ( c330 * c244)  / c315) )  + c363 + c362 + c246 * c103 + c33 * 0.02556 * c354)  / c25 + ( 0.000002 * c20 * c359)  / c21)  + c361)  / c77 - c365 / c190 - ( ( c107 * c341 + c365)  / c190 - ( c332 * c250)  / c320) ) ) ;


            return result;
        }
    }
}


 
