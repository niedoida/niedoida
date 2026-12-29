/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated file, do not modify
#include "xc_functional_math.hpp"

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated, do not modify
namespace niedoida {
    namespace xc {
        XCFunctionalData pw91_x_functional(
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

            const double c1 = std::sqrt(4. * gammaaa);
            const double c2 = 3.8978 * c1;
            const double c3 = std::pow(Pi, 2);
            const double c4 = 2. * rhoa;
            const double c5 = 3. * c3 * c4;
            const double c6 = std::pow(c5, 0.33333333333333333333);
            const double c7 = c6 * c4;
            const double c8 = c2 / c7;
            const double c9 = std::asinh(c8);
            const double c10 = 0.098225 * c1;
            const double c11 = c9 * c10;
            const double c12 = c11 / c7;
            const double c13 = 0.5 * c1;
            const double c14 = c13 / c7;
            const double c15 = std::pow(c14, 2);
            const double c16 = std::exp( - 100. * c15);
            const double c17 = 0.2743 - 0.1508 * c16;
            const double c18 = c12 + c17 * c15 + 1.;
            const double c19 = c12 + 0.004 * std::pow(c14, 4) + 1.;
            const double c20 = std::pow(c19, -1);
            const double c21 = c18 * c20;
            const double c22 = 0.75 * c6;
            const double c23 = rhoa * c22;
            const double c24 = std::sqrt(4. * gammabb);
            const double c25 = 3.8978 * c24;
            const double c26 = 2. * rhob;
            const double c27 = 3. * c3 * c26;
            const double c28 = std::pow(c27, 0.33333333333333333333);
            const double c29 = c28 * c26;
            const double c30 = c25 / c29;
            const double c31 = std::asinh(c30);
            const double c32 = 0.098225 * c24;
            const double c33 = c31 * c32;
            const double c34 = c33 / c29;
            const double c35 = 0.5 * c24;
            const double c36 = c35 / c29;
            const double c37 = std::pow(c36, 2);
            const double c38 = std::exp( - 100. * c37);
            const double c39 = 0.2743 - 0.1508 * c38;
            const double c40 = c34 + c39 * c37 + 1.;
            const double c41 = c34 + 0.004 * std::pow(c36, 4) + 1.;
            const double c42 = std::pow(c41, -1);
            const double c43 = c40 * c42;
            const double c44 = 0.75 * c28;
            const double c45 = rhob * c44;
            result.e = (rhoa >= eps ?  - ( c21 * c23)  / Pi : 0.) + (rhob >= eps ?  - ( c43 * c45)  / Pi : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c46 = 3. * 2. * c3;
            const double c47 = 0.33333333333333333333 * std::pow(c5, -0.66666666666666666666) * c46;
            const double c48 = c4 * c47 + 2. * c6;
            const double c49 =  - c48 * c2;
            const double c50 = std::pow(c7, 2);
            const double c51 = c49 / c50;
            const double c52 = std::sqrt(std::pow(c8, 2) + 1.);
            const double c53 = c51 / c52;
            const double c54 = c10 * c53;
            const double c55 = c48 * c11;
            const double c56 = c54 / c7 - c55 / c50;
            const double c57 =  - c48 * c13;
            const double c58 = c57 / c50;
            const double c59 = 2. * c14 * c58;
            const double c60 =  - 100. * c59;
            const double c61 = c16 * c60;
            const double c62 =  - 0.1508 * c61;
            const double c63 = c56 + c15 * c62 + c17 * c59;
            const double c64 = std::pow(c19, -2);
            const double c65 = std::pow(c14, 3);
            const double c66 = c56 + 0.004 * 4. * c65 * c58;
            const double c67 =  - c64 * c66;
            const double c68 = c20 * c63 + c18 * c67;
            const double c69 = 0.75 * c47;
            const double c70 = c22 + rhoa * c69;
            const double c71 = 0.33333333333333333333 * std::pow(c27, -0.66666666666666666666) * c46;
            const double c72 = c26 * c71 + 2. * c28;
            const double c73 =  - c72 * c25;
            const double c74 = std::pow(c29, 2);
            const double c75 = c73 / c74;
            const double c76 = std::sqrt(std::pow(c30, 2) + 1.);
            const double c77 = c75 / c76;
            const double c78 = c32 * c77;
            const double c79 = c72 * c33;
            const double c80 = c78 / c29 - c79 / c74;
            const double c81 =  - c72 * c35;
            const double c82 = c81 / c74;
            const double c83 = 2. * c36 * c82;
            const double c84 =  - 100. * c83;
            const double c85 = c38 * c84;
            const double c86 =  - 0.1508 * c85;
            const double c87 = c80 + c37 * c86 + c39 * c83;
            const double c88 = std::pow(c41, -2);
            const double c89 = std::pow(c36, 3);
            const double c90 = c80 + 0.004 * 4. * c89 * c82;
            const double c91 =  - c88 * c90;
            const double c92 = c42 * c87 + c40 * c91;
            const double c93 = 0.75 * c71;
            const double c94 = c44 + rhob * c93;
            const double c95 = 2. / c1;
            const double c96 = 3.8978 * c95;
            const double c97 = c96 / c7;
            const double c98 = c97 / c52;
            const double c99 = 0.098225 * c95;
            const double c100 = c10 * c98 + c9 * c99;
            const double c101 = c100 / c7;
            const double c102 = 0.5 * c95;
            const double c103 = c102 / c7;
            const double c104 = 2. * c14 * c103;
            const double c105 =  - 100. * c104;
            const double c106 = c16 * c105;
            const double c107 =  - 0.1508 * c106;
            const double c108 = c101 + c15 * c107 + c17 * c104;
            const double c109 = c101 + 0.004 * 4. * c65 * c103;
            const double c110 =  - c64 * c109;
            const double c111 = c20 * c108 + c18 * c110;
            const double c112 = 2. / c24;
            const double c113 = 3.8978 * c112;
            const double c114 = c113 / c29;
            const double c115 = c114 / c76;
            const double c116 = 0.098225 * c112;
            const double c117 = c32 * c115 + c31 * c116;
            const double c118 = c117 / c29;
            const double c119 = 0.5 * c112;
            const double c120 = c119 / c29;
            const double c121 = 2. * c36 * c120;
            const double c122 =  - 100. * c121;
            const double c123 = c38 * c122;
            const double c124 =  - 0.1508 * c123;
            const double c125 = c118 + c37 * c124 + c39 * c121;
            const double c126 = c118 + 0.004 * 4. * c89 * c120;
            const double c127 =  - c88 * c126;
            const double c128 = c42 * c125 + c40 * c127;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c23 * c68 + c21 * c70)  / Pi : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c45 * c92 + c43 * c94)  / Pi : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c23 * c111)  / Pi : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c45 * c128)  / Pi : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c129 = 2. * c47;
            const double c130 = 0.33333333333333333333 * c46 * -0.66666666666666666666 * std::pow(c5, -1.66666666666666666666) * c46;
            const double c131 = c129 + c4 * c130 + c129;
            const double c132 =  - c2 * c131;
            const double c133 = 2. * c7 * c48;
            const double c134 = c133 * c49;
            const double c135 = std::pow(c50, 2);
            const double c136 = c132 / c50 - c134 / c135;
            const double c137 = 2. * c8 * c51;
            const double c138 = 2. * c52;
            const double c139 = c137 / c138;
            const double c140 = c139 * c51;
            const double c141 = std::pow(c52, 2);
            const double c142 = c136 / c52 - c140 / c141;
            const double c143 = c10 * c142;
            const double c144 = c48 * c54;
            const double c145 = c11 * c131 + c144;
            const double c146 = c133 * c55;
            const double c147 = c143 / c7 - c144 / c50 - ( c145 / c50 - c146 / c135) ;
            const double c148 =  - c13 * c131;
            const double c149 = c133 * c57;
            const double c150 = c148 / c50 - c149 / c135;
            const double c151 = 2. * ( std::pow(c58, 2) + c14 * c150) ;
            const double c152 =  - 100. * c151;
            const double c153 = c60 * c61 + c16 * c152;
            const double c154 =  - 0.1508 * c153;
            const double c155 = c147 + c62 * c59 + c15 * c154 + c59 * c62 + c17 * c151;
            const double c156 = std::pow(c19, -3);
            const double c157 = -2. * c156 * c66;
            const double c158 = 3. * c15 * c58;
            const double c159 = c147 + 0.004 * 4. * ( c58 * c158 + c65 * c150) ;
            const double c160 =  - ( c66 * c157 + c64 * c159) ;
            const double c161 = c63 * c67 + c20 * c155 + c67 * c63 + c18 * c160;
            const double c162 = 0.75 * c130;
            const double c163 = c69 + c69 + rhoa * c162;
            const double c164 =  - c48 * c96;
            const double c165 = c164 / c50;
            const double c166 = 2. * c8 * c97;
            const double c167 = c166 / c138;
            const double c168 = c167 * c51;
            const double c169 = c165 / c52 - c168 / c141;
            const double c170 = c53 * c99 + c10 * c169;
            const double c171 = c48 * c100;
            const double c172 = c170 / c7 - c171 / c50;
            const double c173 =  - c48 * c102;
            const double c174 = c173 / c50;
            const double c175 = 2. * ( c58 * c103 + c14 * c174) ;
            const double c176 =  - 100. * c175;
            const double c177 = c60 * c106 + c16 * c176;
            const double c178 =  - 0.1508 * c177;
            const double c179 = c172 + c62 * c104 + c15 * c178 + c59 * c107 + c17 * c175;
            const double c180 = -2. * c156 * c109;
            const double c181 = 3. * c15 * c103;
            const double c182 = c172 + 0.004 * 4. * ( c58 * c181 + c65 * c174) ;
            const double c183 =  - ( c66 * c180 + c64 * c182) ;
            const double c184 = c63 * c110 + c20 * c179 + c67 * c108 + c18 * c183;
            const double c185 = 2. * c71;
            const double c186 = 0.33333333333333333333 * c46 * -0.66666666666666666666 * std::pow(c27, -1.66666666666666666666) * c46;
            const double c187 = c185 + c26 * c186 + c185;
            const double c188 =  - c25 * c187;
            const double c189 = 2. * c29 * c72;
            const double c190 = c189 * c73;
            const double c191 = std::pow(c74, 2);
            const double c192 = c188 / c74 - c190 / c191;
            const double c193 = 2. * c30 * c75;
            const double c194 = 2. * c76;
            const double c195 = c193 / c194;
            const double c196 = c195 * c75;
            const double c197 = std::pow(c76, 2);
            const double c198 = c192 / c76 - c196 / c197;
            const double c199 = c32 * c198;
            const double c200 = c72 * c78;
            const double c201 = c33 * c187 + c200;
            const double c202 = c189 * c79;
            const double c203 = c199 / c29 - c200 / c74 - ( c201 / c74 - c202 / c191) ;
            const double c204 =  - c35 * c187;
            const double c205 = c189 * c81;
            const double c206 = c204 / c74 - c205 / c191;
            const double c207 = 2. * ( std::pow(c82, 2) + c36 * c206) ;
            const double c208 =  - 100. * c207;
            const double c209 = c84 * c85 + c38 * c208;
            const double c210 =  - 0.1508 * c209;
            const double c211 = c203 + c86 * c83 + c37 * c210 + c83 * c86 + c39 * c207;
            const double c212 = std::pow(c41, -3);
            const double c213 = -2. * c212 * c90;
            const double c214 = 3. * c37 * c82;
            const double c215 = c203 + 0.004 * 4. * ( c82 * c214 + c89 * c206) ;
            const double c216 =  - ( c90 * c213 + c88 * c215) ;
            const double c217 = c87 * c91 + c42 * c211 + c91 * c87 + c40 * c216;
            const double c218 = 0.75 * c186;
            const double c219 = c93 + c93 + rhob * c218;
            const double c220 =  - c72 * c113;
            const double c221 = c220 / c74;
            const double c222 = 2. * c30 * c114;
            const double c223 = c222 / c194;
            const double c224 = c223 * c75;
            const double c225 = c221 / c76 - c224 / c197;
            const double c226 = c77 * c116 + c32 * c225;
            const double c227 = c72 * c117;
            const double c228 = c226 / c29 - c227 / c74;
            const double c229 =  - c72 * c119;
            const double c230 = c229 / c74;
            const double c231 = 2. * ( c82 * c120 + c36 * c230) ;
            const double c232 =  - 100. * c231;
            const double c233 = c84 * c123 + c38 * c232;
            const double c234 =  - 0.1508 * c233;
            const double c235 = c228 + c86 * c121 + c37 * c234 + c83 * c124 + c39 * c231;
            const double c236 = -2. * c212 * c126;
            const double c237 = 3. * c37 * c120;
            const double c238 = c228 + 0.004 * 4. * ( c82 * c237 + c89 * c230) ;
            const double c239 =  - ( c90 * c236 + c88 * c238) ;
            const double c240 = c87 * c127 + c42 * c235 + c91 * c125 + c40 * c239;
            const double c241 = -2. * c95;
            const double c242 = std::pow(c1, 2);
            const double c243 = c241 / c242;
            const double c244 = 3.8978 * c243;
            const double c245 = c244 / c7;
            const double c246 = c167 * c97;
            const double c247 = c245 / c52 - c246 / c141;
            const double c248 = 0.098225 * c243;
            const double c249 = c98 * c99 + c10 * c247 + c99 * c98 + c9 * c248;
            const double c250 = c249 / c7;
            const double c251 = 0.5 * c243;
            const double c252 = c251 / c7;
            const double c253 = 2. * ( std::pow(c103, 2) + c14 * c252) ;
            const double c254 =  - 100. * c253;
            const double c255 = c105 * c106 + c16 * c254;
            const double c256 =  - 0.1508 * c255;
            const double c257 = c250 + c107 * c104 + c15 * c256 + c104 * c107 + c17 * c253;
            const double c258 = c250 + 0.004 * 4. * ( c103 * c181 + c65 * c252) ;
            const double c259 =  - ( c109 * c180 + c64 * c258) ;
            const double c260 = c108 * c110 + c20 * c257 + c110 * c108 + c18 * c259;
            const double c261 = -2. * c112;
            const double c262 = std::pow(c24, 2);
            const double c263 = c261 / c262;
            const double c264 = 3.8978 * c263;
            const double c265 = c264 / c29;
            const double c266 = c223 * c114;
            const double c267 = c265 / c76 - c266 / c197;
            const double c268 = 0.098225 * c263;
            const double c269 = c115 * c116 + c32 * c267 + c116 * c115 + c31 * c268;
            const double c270 = c269 / c29;
            const double c271 = 0.5 * c263;
            const double c272 = c271 / c29;
            const double c273 = 2. * ( std::pow(c120, 2) + c36 * c272) ;
            const double c274 =  - 100. * c273;
            const double c275 = c122 * c123 + c38 * c274;
            const double c276 =  - 0.1508 * c275;
            const double c277 = c270 + c124 * c121 + c37 * c276 + c121 * c124 + c39 * c273;
            const double c278 = c270 + 0.004 * 4. * ( c120 * c237 + c89 * c272) ;
            const double c279 =  - ( c126 * c236 + c88 * c278) ;
            const double c280 = c125 * c127 + c42 * c277 + c127 * c125 + c40 * c279;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c68 * c70 + c23 * c161 + c70 * c68 + c21 * c163)  / Pi : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c23 * c184 + c70 * c111)  / Pi : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c92 * c94 + c45 * c217 + c94 * c92 + c43 * c219)  / Pi : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c45 * c240 + c94 * c128)  / Pi : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c23 * c260)  / Pi : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c45 * c280)  / Pi : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c281 = c70 * c161;
            const double c282 = c68 * c163;
            const double c283 = c67 * c155;
            const double c284 = c63 * c160;
            const double c285 = 2. * c130;
            const double c286 = 0.33333333333333333333 * c46 * -0.66666666666666666666 * c46 * -1.66666666666666666666 * std::pow(c5, -2.66666666666666666666) * c46;
            const double c287 = c285 + c285 + c4 * c286 + c285;
            const double c288 = c133 * c132;
            const double c289 = 2. * ( std::pow(c48, 2) + c7 * c131) ;
            const double c290 = 2. * c50 * c133;
            const double c291 = std::pow(c135, 2);
            const double c292 = c139 * c136;
            const double c293 = std::pow(c138, 2);
            const double c294 = std::pow(c141, 2);
            const double c295 = c48 * c143;
            const double c296 = c54 * c131 + c295;
            const double c297 = c133 * c145;
            const double c298 = ( c10 * ( ( (  - c2 * c287)  / c50 - c288 / c135 - ( ( c49 * c289 + c288)  / c135 - ( c290 * c134)  / c291) )  / c52 - c292 / c141 - ( ( c51 * ( ( 2. * ( std::pow(c51, 2) + c8 * c136) )  / c138 - ( 2. * c139 * c137)  / c293)  + c292)  / c141 - ( 2. * c52 * c139 * c140)  / c294) ) )  / c7 - c295 / c50 - ( c296 / c50 - ( c133 * c144)  / c135)  - ( ( c131 * c54 + c11 * c287 + c296)  / c50 - c297 / c135 - ( ( c55 * c289 + c297)  / c135 - ( c290 * c146)  / c291) ) ;
            const double c299 = c59 * c154;
            const double c300 = c62 * c151;
            const double c301 = c133 * c148;
            const double c302 = (  - c13 * c287)  / c50 - c301 / c135 - ( ( c57 * c289 + c301)  / c135 - ( c290 * c149)  / c291) ;
            const double c303 = 2. * ( 2. * c58 * c150 + c150 * c58 + c14 * c302) ;
            const double c304 = std::pow(c19, -4);
            const double c305 = c70 * c184;
            const double c306 = c67 * c179;
            const double c307 = c63 * c183;
            const double c308 = 2. * c167;
            const double c309 = 2. * c52 * c167;
            const double c310 = c48 * c170;
            const double c311 = ( c142 * c99 + c10 * ( ( (  - c131 * c96)  / c50 - ( c133 * c164)  / c135)  / c52 - ( c167 * c136)  / c141 - ( ( c51 * ( ( 2. * ( c51 * c97 + c8 * c165) )  / c138 - ( c308 * c137)  / c293)  + c139 * c165)  / c141 - ( c309 * c140)  / c294) ) )  / c7 - c310 / c50 - ( ( c131 * c100 + c310)  / c50 - ( c133 * c171)  / c135) ;
            const double c312 = c59 * c178;
            const double c313 = c62 * c175;
            const double c314 = (  - c131 * c102)  / c50 - ( c133 * c173)  / c135;
            const double c315 = 2. * ( 2. * c58 * c174 + c150 * c103 + c14 * c314) ;
            const double c316 = -3. * c304 * c109;
            const double c317 = c167 * c165;
            const double c318 = ( 2. * ( std::pow(c97, 2) + c8 * c245) )  / c138 - ( c308 * c166)  / c293;
            const double c319 = ( c99 * c169 + c53 * c248 + c169 * c99 + c10 * ( (  - c48 * c244)  / c50 / c52 - c317 / c141 - ( ( c51 * c318 + c317)  / c141 - ( c309 * c168)  / c294) ) )  / c7 - ( c48 * c249)  / c50;
            const double c320 = (  - c48 * c251)  / c50;
            const double c321 = 2. * ( c103 * c174 + c58 * c252 + c174 * c103 + c14 * c320) ;
            const double c322 = -2. * ( c109 * c316 + c156 * c258) ;
            const double c323 = 3. * ( c103 * c104 + c15 * c252) ;
            const double c324 = c94 * c217;
            const double c325 = c92 * c219;
            const double c326 = c91 * c211;
            const double c327 = c87 * c216;
            const double c328 = 2. * c186;
            const double c329 = 0.33333333333333333333 * c46 * -0.66666666666666666666 * c46 * -1.66666666666666666666 * std::pow(c27, -2.66666666666666666666) * c46;
            const double c330 = c328 + c328 + c26 * c329 + c328;
            const double c331 = c189 * c188;
            const double c332 = 2. * ( std::pow(c72, 2) + c29 * c187) ;
            const double c333 = 2. * c74 * c189;
            const double c334 = std::pow(c191, 2);
            const double c335 = c195 * c192;
            const double c336 = std::pow(c194, 2);
            const double c337 = std::pow(c197, 2);
            const double c338 = c72 * c199;
            const double c339 = c78 * c187 + c338;
            const double c340 = c189 * c201;
            const double c341 = ( c32 * ( ( (  - c25 * c330)  / c74 - c331 / c191 - ( ( c73 * c332 + c331)  / c191 - ( c333 * c190)  / c334) )  / c76 - c335 / c197 - ( ( c75 * ( ( 2. * ( std::pow(c75, 2) + c30 * c192) )  / c194 - ( 2. * c195 * c193)  / c336)  + c335)  / c197 - ( 2. * c76 * c195 * c196)  / c337) ) )  / c29 - c338 / c74 - ( c339 / c74 - ( c189 * c200)  / c191)  - ( ( c187 * c78 + c33 * c330 + c339)  / c74 - c340 / c191 - ( ( c79 * c332 + c340)  / c191 - ( c333 * c202)  / c334) ) ;
            const double c342 = c83 * c210;
            const double c343 = c86 * c207;
            const double c344 = c189 * c204;
            const double c345 = (  - c35 * c330)  / c74 - c344 / c191 - ( ( c81 * c332 + c344)  / c191 - ( c333 * c205)  / c334) ;
            const double c346 = 2. * ( 2. * c82 * c206 + c206 * c82 + c36 * c345) ;
            const double c347 = std::pow(c41, -4);
            const double c348 = c94 * c240;
            const double c349 = c91 * c235;
            const double c350 = c87 * c239;
            const double c351 = 2. * c223;
            const double c352 = 2. * c76 * c223;
            const double c353 = c72 * c226;
            const double c354 = ( c198 * c116 + c32 * ( ( (  - c187 * c113)  / c74 - ( c189 * c220)  / c191)  / c76 - ( c223 * c192)  / c197 - ( ( c75 * ( ( 2. * ( c75 * c114 + c30 * c221) )  / c194 - ( c351 * c193)  / c336)  + c195 * c221)  / c197 - ( c352 * c196)  / c337) ) )  / c29 - c353 / c74 - ( ( c187 * c117 + c353)  / c74 - ( c189 * c227)  / c191) ;
            const double c355 = c83 * c234;
            const double c356 = c86 * c231;
            const double c357 = (  - c187 * c119)  / c74 - ( c189 * c229)  / c191;
            const double c358 = 2. * ( 2. * c82 * c230 + c206 * c120 + c36 * c357) ;
            const double c359 = -3. * c347 * c126;
            const double c360 = c223 * c221;
            const double c361 = ( 2. * ( std::pow(c114, 2) + c30 * c265) )  / c194 - ( c351 * c222)  / c336;
            const double c362 = ( c116 * c225 + c77 * c268 + c225 * c116 + c32 * ( (  - c72 * c264)  / c74 / c76 - c360 / c197 - ( ( c75 * c361 + c360)  / c197 - ( c352 * c224)  / c337) ) )  / c29 - ( c72 * c269)  / c74;
            const double c363 = (  - c72 * c271)  / c74;
            const double c364 = 2. * ( c120 * c230 + c82 * c272 + c230 * c120 + c36 * c363) ;
            const double c365 = -2. * ( c126 * c359 + c212 * c278) ;
            const double c366 = 3. * ( c120 * c121 + c37 * c272) ;
            const double c367 = c110 * c257;
            const double c368 = c108 * c259;
            const double c369 = c99 * c247;
            const double c370 = c98 * c248;
            const double c371 = ( -2. * c243)  / c242 - ( 2. * c1 * c95 * c241)  / std::pow(c242, 2);
            const double c372 = c167 * c245;
            const double c373 = ( c369 + c370 + c247 * c99 + c10 * ( ( 3.8978 * c371)  / c7 / c52 - c372 / c141 - ( ( c97 * c318 + c372)  / c141 - ( c309 * c246)  / c294) )  + c370 + c369 + c248 * c98 + c9 * 0.098225 * c371)  / c7;
            const double c374 = c104 * c256;
            const double c375 = c107 * c253;
            const double c376 = ( 0.5 * c371)  / c7;
            const double c377 = 2. * ( 2. * c103 * c252 + c252 * c103 + c14 * c376) ;
            const double c378 = c127 * c277;
            const double c379 = c125 * c279;
            const double c380 = c116 * c267;
            const double c381 = c115 * c268;
            const double c382 = ( -2. * c263)  / c262 - ( 2. * c24 * c112 * c261)  / std::pow(c262, 2);
            const double c383 = c223 * c265;
            const double c384 = ( c380 + c381 + c267 * c116 + c32 * ( ( 3.8978 * c382)  / c29 / c76 - c383 / c197 - ( ( c114 * c361 + c383)  / c197 - ( c352 * c266)  / c337) )  + c381 + c380 + c268 * c115 + c31 * 0.098225 * c382)  / c29;
            const double c385 = c121 * c276;
            const double c386 = c124 * c273;
            const double c387 = ( 0.5 * c382)  / c29;
            const double c388 = 2. * ( 2. * c120 * c272 + c272 * c120 + c36 * c387) ;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c281 + c282 + c161 * c70 + c23 * ( c283 + c284 + c155 * c67 + c20 * ( c298 + c299 + c300 + c154 * c59 + c15 * (  - 0.1508 * ( c61 * c152 + c60 * c153 + c152 * c61 + c16 * (  - 100. * c303) ) )  + c300 + c299 + c151 * c62 + c17 * c303)  + c284 + c283 + c160 * c63 + c18 * (  - ( c157 * c159 + c66 * -2. * ( c66 * -3. * c304 * c66 + c156 * c159)  + c159 * c157 + c64 * ( c298 + 0.004 * 4. * ( c158 * c150 + c58 * 3. * ( c58 * c59 + c15 * c150)  + c150 * c158 + c65 * c302) ) ) ) )  + c282 + c281 + c163 * c68 + c21 * ( c162 + c162 + c162 + rhoa * 0.75 * c286) )  / Pi : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c305 + c23 * ( c306 + c307 + c155 * c110 + c20 * ( c311 + c312 + c313 + c154 * c104 + c15 * (  - 0.1508 * ( c61 * c176 + c60 * c177 + c152 * c106 + c16 * (  - 100. * c315) ) )  + c313 + c312 + c151 * c107 + c17 * c315)  + c307 + c306 + c160 * c108 + c18 * (  - ( c157 * c182 + c66 * -2. * ( c66 * c316 + c156 * c182)  + c159 * c180 + c64 * ( c311 + 0.004 * 4. * ( c158 * c174 + c58 * 3. * ( c58 * c104 + c15 * c174)  + c150 * c181 + c65 * c314) ) ) ) )  + c305 + c163 * c111)  / Pi : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c23 * ( c110 * c179 + c63 * c259 + c179 * c110 + c20 * ( c319 + c104 * c178 + c62 * c253 + c178 * c104 + c15 * (  - 0.1508 * ( c106 * c176 + c60 * c255 + c176 * c106 + c16 * (  - 100. * c321) ) )  + c107 * c175 + c59 * c256 + c175 * c107 + c17 * c321)  + c108 * c183 + c67 * c257 + c183 * c108 + c18 * (  - ( c180 * c182 + c66 * c322 + c182 * c180 + c64 * ( c319 + 0.004 * 4. * ( c181 * c174 + c58 * c323 + c174 * c181 + c65 * c320) ) ) ) )  + c70 * c260)  / Pi : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c324 + c325 + c217 * c94 + c45 * ( c326 + c327 + c211 * c91 + c42 * ( c341 + c342 + c343 + c210 * c83 + c37 * (  - 0.1508 * ( c85 * c208 + c84 * c209 + c208 * c85 + c38 * (  - 100. * c346) ) )  + c343 + c342 + c207 * c86 + c39 * c346)  + c327 + c326 + c216 * c87 + c40 * (  - ( c213 * c215 + c90 * -2. * ( c90 * -3. * c347 * c90 + c212 * c215)  + c215 * c213 + c88 * ( c341 + 0.004 * 4. * ( c214 * c206 + c82 * 3. * ( c82 * c83 + c37 * c206)  + c206 * c214 + c89 * c345) ) ) ) )  + c325 + c324 + c219 * c92 + c43 * ( c218 + c218 + c218 + rhob * 0.75 * c329) )  / Pi : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c348 + c45 * ( c349 + c350 + c211 * c127 + c42 * ( c354 + c355 + c356 + c210 * c121 + c37 * (  - 0.1508 * ( c85 * c232 + c84 * c233 + c208 * c123 + c38 * (  - 100. * c358) ) )  + c356 + c355 + c207 * c124 + c39 * c358)  + c350 + c349 + c216 * c125 + c40 * (  - ( c213 * c238 + c90 * -2. * ( c90 * c359 + c212 * c238)  + c215 * c236 + c88 * ( c354 + 0.004 * 4. * ( c214 * c230 + c82 * 3. * ( c82 * c121 + c37 * c230)  + c206 * c237 + c89 * c357) ) ) ) )  + c348 + c219 * c128)  / Pi : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c45 * ( c127 * c235 + c87 * c279 + c235 * c127 + c42 * ( c362 + c121 * c234 + c86 * c273 + c234 * c121 + c37 * (  - 0.1508 * ( c123 * c232 + c84 * c275 + c232 * c123 + c38 * (  - 100. * c364) ) )  + c124 * c231 + c83 * c276 + c231 * c124 + c39 * c364)  + c125 * c239 + c91 * c277 + c239 * c125 + c40 * (  - ( c236 * c238 + c90 * c365 + c238 * c236 + c88 * ( c362 + 0.004 * 4. * ( c237 * c230 + c82 * c366 + c230 * c237 + c89 * c363) ) ) ) )  + c94 * c280)  / Pi : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - ( c23 * ( c367 + c368 + c257 * c110 + c20 * ( c373 + c374 + c375 + c256 * c104 + c15 * (  - 0.1508 * ( c106 * c254 + c105 * c255 + c254 * c106 + c16 * (  - 100. * c377) ) )  + c375 + c374 + c253 * c107 + c17 * c377)  + c368 + c367 + c259 * c108 + c18 * (  - ( c180 * c258 + c109 * c322 + c258 * c180 + c64 * ( c373 + 0.004 * 4. * ( c181 * c252 + c103 * c323 + c252 * c181 + c65 * c376) ) ) ) ) )  / Pi : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - ( c45 * ( c378 + c379 + c277 * c127 + c42 * ( c384 + c385 + c386 + c276 * c121 + c37 * (  - 0.1508 * ( c123 * c274 + c122 * c275 + c274 * c123 + c38 * (  - 100. * c388) ) )  + c386 + c385 + c273 * c124 + c39 * c388)  + c379 + c378 + c279 * c125 + c40 * (  - ( c236 * c278 + c126 * c365 + c278 * c236 + c88 * ( c384 + 0.004 * 4. * ( c237 * c272 + c120 * c366 + c272 * c237 + c89 * c387) ) ) ) ) )  / Pi : 0.);


            return result;
        }
    }
}

