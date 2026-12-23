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
        XCFunctionalData wb97x_v_xc_functional(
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
            const double c3 = 1. / 3.;
            const double c4 = 3.8977770897207539 * std::pow(rhoa, c3);
            const double c5 = 0.15 * std::pow(c4, -1);
            const double c6 = attenuation(0, c5);
            const double c7 = c2 * c6;
            const double c8 = -8. / 3.;
            const double c9 = std::pow(rhoa, c8);
            const double c10 = gammaaa * c9;
            const double c11 = 0.004 * c10 + 1;
            const double c12 = std::pow(c11, -1);
            const double c13 = 0.004 * c10 * c12;
            const double c14 = horner(c13, 0.833, 0.603, 1.194);
            const double c15 = std::pow(rhob, c1);
            const double c16 = 3.8977770897207539 * std::pow(rhob, c3);
            const double c17 = 0.15 * std::pow(c16, -1);
            const double c18 = attenuation(0, c17);
            const double c19 = c15 * c18;
            const double c20 = std::pow(rhob, c8);
            const double c21 = gammabb * c20;
            const double c22 = 0.004 * c21 + 1;
            const double c23 = std::pow(c22, -1);
            const double c24 = 0.004 * c21 * c23;
            const double c25 = horner(c24, 0.833, 0.603, 1.194);
            const double c26 = 4. * Pi * rhoa;
            const double c27 = 3. / c26;
            const double c28 = std::pow(c27, c3);
            const double c29 = 0.20548 * c28 + 1;
            const double c30 = std::sqrt(c28);
            const double c31 = std::sqrt(c27);
            const double c32 = 2. / 3.;
            const double c33 = 0.03109 * ( 14.1189 * c30 + 6.1977 * c28 + 3.3662 * c31 + 0.62517 * std::pow(c27, c32)) ;
            const double c34 = 1. / c33;
            const double c35 = std::log1p(c34);
            const double c36 = 0.03109 * c29 * c35;
            const double c37 = rhoa * c36;
            const double c38 = 0.2 * c10 + 1;
            const double c39 = std::pow(c38, -1);
            const double c40 = horner(0.2 * c10 * c39, 0.556, -0.257);
            const double c41 = 4. * Pi * rhob;
            const double c42 = 3. / c41;
            const double c43 = std::pow(c42, c3);
            const double c44 = 0.20548 * c43 + 1;
            const double c45 = std::sqrt(c43);
            const double c46 = std::sqrt(c42);
            const double c47 = 0.03109 * ( 14.1189 * c45 + 6.1977 * c43 + 3.3662 * c46 + 0.62517 * std::pow(c42, c32)) ;
            const double c48 = 1. / c47;
            const double c49 = std::log1p(c48);
            const double c50 = 0.03109 * c44 * c49;
            const double c51 = rhob * c50;
            const double c52 = 0.2 * c21 + 1;
            const double c53 = std::pow(c52, -1);
            const double c54 = horner(0.2 * c21 * c53, 0.556, -0.257);
            const double c55 = rhoa + rhob;
            const double c56 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c57 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c58 = c56 * c57;
            const double c59 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c60 = std::pow(c59, 2);
            const double c61 = c60 + 1;
            const double c62 = c58 * c61;
            const double c63 = 4. * Pi * c55;
            const double c64 = 3. / c63;
            const double c65 = std::pow(c64, c3);
            const double c66 = 0.11125 * c65 + 1;
            const double c67 = std::sqrt(c65);
            const double c68 = std::sqrt(c64);
            const double c69 = std::pow(c64, c32);
            const double c70 = 0.033774 * ( 10.357 * c67 + 3.6231 * c65 + 0.88026 * c68 + 0.49671 * c69) ;
            const double c71 = 1. / c70;
            const double c72 = std::log1p(c71);
            const double c73 = c66 * c72;
            const double c74 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c75 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c76 = std::pow(c74, c1) + std::pow(c75, c1) - 2.;
            const double c77 = 0.033774 * c73 * c76;
            const double c78 = std::pow(2., c3) - 1.;
            const double c79 = 3.419842 * c78;
            const double c80 = 0.21370 * c65 + 1;
            const double c81 = 0.062182 * ( 7.5957 * c67 + 3.5876 * c65 + 1.6382 * c68 + 0.49294 * c69) ;
            const double c82 = 1. / c81;
            const double c83 = std::log1p(c82);
            const double c84 = 0.062182 * c80 * c83;
            const double c85 = std::pow(c59, 4);
            const double c86 = 0.20548 * c65 + 1;
            const double c87 = 0.03109 * ( 14.1189 * c67 + 6.1977 * c65 + 3.3662 * c68 + 0.62517 * c69) ;
            const double c88 = 1. / c87;
            const double c89 = std::log1p(c88);
            const double c90 = c84 - 0.03109 * c86 * c89;
            const double c91 = c90 * c76;
            const double c92 = 2. * c78;
            const double c93 = ( c62 * c77)  / c79 - c84 + ( c85 * c91)  / c92;
            const double c94 = c55 * c93 + c37 + c51;
            const double c95 = 0.006 * ( c10 + c21) ;
            const double c96 = c95 / 2 + 1;
            const double c97 = std::pow(c96, -1);
            const double c98 = horner(( c97 * c95)  / 2, 1.219, -1.85);
            result.e = (rhoa >= eps ? -0.9305257363491 * c7 * c14 : 0.) + (rhob >= eps ? -0.9305257363491 * c19 * c25 : 0.) + (rhoa >= eps ?  - c37 * c40 : 0.) + (rhob >= eps ?  - c51 * c54 : 0.) + (rhoa >= eps ? (rhob >= eps ? c94 * c98 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c99 = c1 - 1;
            const double c100 = c1 * std::pow(rhoa, c99);
            const double c101 = attenuation(1, c5);
            const double c102 = std::pow(c4, -2);
            const double c103 = c3 - 1;
            const double c104 = 3.8977770897207539 * c3 * std::pow(rhoa, c103);
            const double c105 = 0.15 * (  - c102 * c104) ;
            const double c106 = c101 * c105;
            const double c107 = c6 * c100 + c2 * c106;
            const double c108 = horner(c13, 0.603, 2.388);
            const double c109 = c8 - 1;
            const double c110 = c8 * std::pow(rhoa, c109);
            const double c111 = gammaaa * c110;
            const double c112 = std::pow(c11, -2);
            const double c113 = 0.004 * c111;
            const double c114 =  - c112 * c113;
            const double c115 = 0.004 * ( c12 * c111 + c10 * c114) ;
            const double c116 = c108 * c115;
            const double c117 = c3 * std::pow(c27, c103);
            const double c118 = 4. * Pi;
            const double c119 = -3. * c118;
            const double c120 = std::pow(c26, 2);
            const double c121 = c119 / c120;
            const double c122 = c117 * c121;
            const double c123 = 0.20548 * c122;
            const double c124 = 2 * c30;
            const double c125 = c122 / c124;
            const double c126 = 2 * c31;
            const double c127 = c121 / c126;
            const double c128 = c32 - 1;
            const double c129 = c32 * std::pow(c27, c128);
            const double c130 = 0.03109 * ( 0.141189e2 * c125 + 6.1977 * c122 + 3.3662 * c127 + 0.62517 * c129 * c121) ;
            const double c131 =  - c130;
            const double c132 = std::pow(c33, 2);
            const double c133 = c131 / c132;
            const double c134 = c34 + 1;
            const double c135 = c133 / c134;
            const double c136 = 0.03109 * ( c35 * c123 + c29 * c135) ;
            const double c137 = c36 + rhoa * c136;
            const double c138 = std::pow(c38, -2);
            const double c139 = 0.2 * c111;
            const double c140 =  - c138 * c139;
            const double c141 = -0.257 * 0.2 * ( c39 * c111 + c10 * c140) ;
            const double c142 = 2 * rhob;
            const double c143 = std::pow(c55, 2);
            const double c144 = c142 / c143;
            const double c145 = -2 * rhob;
            const double c146 = c145 / c143;
            const double c147 = c57 * c144 + c56 * c146;
            const double c148 = 2 * c59 * c144;
            const double c149 = c61 * c147 + c58 * c148;
            const double c150 = c3 * std::pow(c64, c103);
            const double c151 = std::pow(c63, 2);
            const double c152 = c119 / c151;
            const double c153 = c150 * c152;
            const double c154 = 0.11125 * c153;
            const double c155 = 2 * c67;
            const double c156 = c153 / c155;
            const double c157 = 2 * c68;
            const double c158 = c152 / c157;
            const double c159 = c32 * std::pow(c64, c128);
            const double c160 = c159 * c152;
            const double c161 = 0.033774 * ( 10.357 * c156 + 3.6231 * c153 + 0.88026 * c158 + 0.49671 * c160) ;
            const double c162 =  - c161;
            const double c163 = std::pow(c70, 2);
            const double c164 = c162 / c163;
            const double c165 = c71 + 1;
            const double c166 = c164 / c165;
            const double c167 = c72 * c154 + c66 * c166;
            const double c168 = c76 * c167;
            const double c169 = c1 * std::pow(c74, c99);
            const double c170 = 1.9999999999999998 * rhob;
            const double c171 = c170 / c143;
            const double c172 = c1 * std::pow(c75, c99);
            const double c173 = -1.9999999999999998 * rhob;
            const double c174 = c173 / c143;
            const double c175 = c169 * c171 + c172 * c174;
            const double c176 = 0.033774 * ( c168 + c73 * c175) ;
            const double c177 = 0.2137 * c153;
            const double c178 = 0.062182 * ( 7.5957 * c156 + 3.5876 * c153 + 1.6382 * c158 + 0.49294 * c160) ;
            const double c179 =  - c178;
            const double c180 = std::pow(c81, 2);
            const double c181 = c179 / c180;
            const double c182 = c82 + 1;
            const double c183 = c181 / c182;
            const double c184 = 0.062182 * ( c83 * c177 + c80 * c183) ;
            const double c185 = std::pow(c59, 3);
            const double c186 = 4 * c185 * c144;
            const double c187 = 0.20548 * c153;
            const double c188 = 0.03109 * ( 0.141189e2 * c156 + 6.1977 * c153 + 3.3662 * c158 + 0.62517 * c160) ;
            const double c189 =  - c188;
            const double c190 = std::pow(c87, 2);
            const double c191 = c189 / c190;
            const double c192 = c88 + 1;
            const double c193 = c191 / c192;
            const double c194 = c184 - 0.03109 * ( c89 * c187 + c86 * c193) ;
            const double c195 = c76 * c194;
            const double c196 = c195 + c90 * c175;
            const double c197 = ( c77 * c149 + c62 * c176)  / c79 - c184 + ( c91 * c186 + c85 * c196)  / c92;
            const double c198 = c93 + c55 * c197 + c137;
            const double c199 = std::pow(c96, -2);
            const double c200 = 0.006 * c111;
            const double c201 = c200 / 2;
            const double c202 =  - c199 * c201;
            const double c203 = -1.85 * ( c95 * c202 + c97 * c200)  / 2;
            const double c204 = c1 * std::pow(rhob, c99);
            const double c205 = attenuation(1, c17);
            const double c206 = std::pow(c16, -2);
            const double c207 = 3.8977770897207539 * c3 * std::pow(rhob, c103);
            const double c208 = 0.15 * (  - c206 * c207) ;
            const double c209 = c205 * c208;
            const double c210 = c18 * c204 + c15 * c209;
            const double c211 = horner(c24, 0.603, 2.388);
            const double c212 = c8 * std::pow(rhob, c109);
            const double c213 = gammabb * c212;
            const double c214 = std::pow(c22, -2);
            const double c215 = 0.004 * c213;
            const double c216 =  - c214 * c215;
            const double c217 = 0.004 * ( c23 * c213 + c21 * c216) ;
            const double c218 = c211 * c217;
            const double c219 = c3 * std::pow(c42, c103);
            const double c220 = std::pow(c41, 2);
            const double c221 = c119 / c220;
            const double c222 = c219 * c221;
            const double c223 = 0.20548 * c222;
            const double c224 = 2 * c45;
            const double c225 = c222 / c224;
            const double c226 = 2 * c46;
            const double c227 = c221 / c226;
            const double c228 = c32 * std::pow(c42, c128);
            const double c229 = 0.03109 * ( 0.141189e2 * c225 + 6.1977 * c222 + 3.3662 * c227 + 0.62517 * c228 * c221) ;
            const double c230 =  - c229;
            const double c231 = std::pow(c47, 2);
            const double c232 = c230 / c231;
            const double c233 = c48 + 1;
            const double c234 = c232 / c233;
            const double c235 = 0.03109 * ( c49 * c223 + c44 * c234) ;
            const double c236 = c50 + rhob * c235;
            const double c237 = std::pow(c52, -2);
            const double c238 = 0.2 * c213;
            const double c239 =  - c237 * c238;
            const double c240 = -0.257 * 0.2 * ( c53 * c213 + c21 * c239) ;
            const double c241 = -2 * rhoa;
            const double c242 = c241 / c143;
            const double c243 = 2 * rhoa;
            const double c244 = c243 / c143;
            const double c245 = c57 * c242 + c56 * c244;
            const double c246 = 2 * c59 * c242;
            const double c247 = c61 * c245 + c58 * c246;
            const double c248 = -1.9999999999999998 * rhoa;
            const double c249 = c248 / c143;
            const double c250 = 1.9999999999999998 * rhoa;
            const double c251 = c250 / c143;
            const double c252 = c169 * c249 + c172 * c251;
            const double c253 = 0.033774 * ( c168 + c73 * c252) ;
            const double c254 = 4 * c185 * c242;
            const double c255 = c195 + c90 * c252;
            const double c256 = ( c77 * c247 + c62 * c253)  / c79 - c184 + ( c91 * c254 + c85 * c255)  / c92;
            const double c257 = c93 + c55 * c256 + c236;
            const double c258 = 0.006 * c213;
            const double c259 = c258 / 2;
            const double c260 =  - c199 * c259;
            const double c261 = -1.85 * ( c95 * c260 + c97 * c258)  / 2;
            const double c262 = 0.004 * c9;
            const double c263 =  - c112 * c262;
            const double c264 = 0.004 * ( c12 * c9 + c10 * c263) ;
            const double c265 = c108 * c264;
            const double c266 = 0.2 * c9;
            const double c267 =  - c138 * c266;
            const double c268 = -0.257 * 0.2 * ( c39 * c9 + c10 * c267) ;
            const double c269 = 0.006 * c9;
            const double c270 = c269 / 2;
            const double c271 =  - c199 * c270;
            const double c272 = -1.85 * ( c95 * c271 + c97 * c269)  / 2;
            const double c273 = 0.004 * c20;
            const double c274 =  - c214 * c273;
            const double c275 = 0.004 * ( c23 * c20 + c21 * c274) ;
            const double c276 = c211 * c275;
            const double c277 = 0.2 * c20;
            const double c278 =  - c237 * c277;
            const double c279 = -0.257 * 0.2 * ( c53 * c20 + c21 * c278) ;
            const double c280 = 0.006 * c20;
            const double c281 = c280 / 2;
            const double c282 =  - c199 * c281;
            const double c283 = -1.85 * ( c95 * c282 + c97 * c280)  / 2;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c14 * c107 + c7 * c116)  : 0.) + (rhoa >= eps ?  - ( c40 * c137 + c37 * c141)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c198 + c94 * c203 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c25 * c210 + c19 * c218)  : 0.) + (rhob >= eps ?  - ( c54 * c236 + c51 * c240)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c257 + c94 * c261 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c7 * c265 : 0.) + (rhoa >= eps ?  - c37 * c268 : 0.) + (rhoa >= eps ? (rhob >= eps ? c94 * c272 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c19 * c276 : 0.) + (rhob >= eps ?  - c51 * c279 : 0.) + (rhoa >= eps ? (rhob >= eps ? c94 * c283 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c284 = c99 - 1;
            const double c285 = c1 * c99 * std::pow(rhoa, c284);
            const double c286 = attenuation(2, c5);
            const double c287 = c286 * c105;
            const double c288 = std::pow(c4, -3);
            const double c289 = -2 * c288 * c104;
            const double c290 = c103 - 1;
            const double c291 = 3.8977770897207539 * c3 * c103 * std::pow(rhoa, c290);
            const double c292 = 0.15 * (  - ( c104 * c289 + c102 * c291) ) ;
            const double c293 = c105 * c287 + c101 * c292;
            const double c294 = c100 * c106 + c6 * c285 + c106 * c100 + c2 * c293;
            const double c295 = 2.388 * c115;
            const double c296 = c109 - 1;
            const double c297 = c8 * c109 * std::pow(rhoa, c296);
            const double c298 = gammaaa * c297;
            const double c299 = std::pow(c11, -3);
            const double c300 = -2 * c299 * c113;
            const double c301 = 0.004 * c298;
            const double c302 =  - ( c113 * c300 + c112 * c301) ;
            const double c303 = 0.004 * ( c111 * c114 + c12 * c298 + c114 * c111 + c10 * c302) ;
            const double c304 = c115 * c295 + c108 * c303;
            const double c305 = c103 * std::pow(c27, c290);
            const double c306 = c3 * c305 * c121;
            const double c307 = 2 * c26 * c118;
            const double c308 =  - c307 * c119;
            const double c309 = std::pow(c120, 2);
            const double c310 = c308 / c309;
            const double c311 = c121 * c306 + c117 * c310;
            const double c312 = 0.20548 * c311;
            const double c313 = 2 * c125;
            const double c314 = c313 * c122;
            const double c315 = std::pow(c124, 2);
            const double c316 = c311 / c124 - c314 / c315;
            const double c317 = 2 * c127;
            const double c318 = c317 * c121;
            const double c319 = std::pow(c126, 2);
            const double c320 = c310 / c126 - c318 / c319;
            const double c321 = c128 - 1;
            const double c322 = c128 * std::pow(c27, c321);
            const double c323 = c32 * c322 * c121;
            const double c324 = 0.03109 * ( 0.141189e2 * c316 + 6.1977 * c311 + 3.3662 * c320 + 0.62517 * ( c121 * c323 + c129 * c310) ) ;
            const double c325 =  - c324;
            const double c326 = 2 * c33 * c130;
            const double c327 = c326 * c131;
            const double c328 = std::pow(c132, 2);
            const double c329 = c325 / c132 - c327 / c328;
            const double c330 = std::pow(c133, 2);
            const double c331 = std::pow(c134, 2);
            const double c332 = c329 / c134 - c330 / c331;
            const double c333 = 0.03109 * ( c123 * c135 + c35 * c312 + c135 * c123 + c29 * c332) ;
            const double c334 = c136 + c136 + rhoa * c333;
            const double c335 = std::pow(c38, -3);
            const double c336 = -2 * c335 * c139;
            const double c337 = 0.2 * c298;
            const double c338 =  - ( c139 * c336 + c138 * c337) ;
            const double c339 = -0.257 * 0.2 * ( c111 * c140 + c39 * c298 + c140 * c111 + c10 * c338) ;
            const double c340 = 2 * c55;
            const double c341 = c340 * c142;
            const double c342 =  - c341;
            const double c343 = std::pow(c143, 2);
            const double c344 = c342 / c343;
            const double c345 = c340 * c145;
            const double c346 =  - c345;
            const double c347 = c346 / c343;
            const double c348 = c144 * c146 + c57 * c344 + c146 * c144 + c56 * c347;
            const double c349 = 2 * ( std::pow(c144, 2) + c59 * c344) ;
            const double c350 = c147 * c148 + c61 * c348 + c148 * c147 + c58 * c349;
            const double c351 = c103 * std::pow(c64, c290);
            const double c352 = c3 * c351 * c152;
            const double c353 = 2 * c63 * c118;
            const double c354 =  - c353 * c119;
            const double c355 = std::pow(c151, 2);
            const double c356 = c354 / c355;
            const double c357 = c152 * c352 + c150 * c356;
            const double c358 = 0.11125 * c357;
            const double c359 = 2 * c156;
            const double c360 = c359 * c153;
            const double c361 = std::pow(c155, 2);
            const double c362 = c357 / c155 - c360 / c361;
            const double c363 = 2 * c158;
            const double c364 = c363 * c152;
            const double c365 = std::pow(c157, 2);
            const double c366 = c356 / c157 - c364 / c365;
            const double c367 = c128 * std::pow(c64, c321);
            const double c368 = c32 * c367 * c152;
            const double c369 = c152 * c368 + c159 * c356;
            const double c370 = 0.033774 * ( 10.357 * c362 + 3.6231 * c357 + 0.88026 * c366 + 0.49671 * c369) ;
            const double c371 =  - c370;
            const double c372 = 2 * c70 * c161;
            const double c373 = c372 * c162;
            const double c374 = std::pow(c163, 2);
            const double c375 = c371 / c163 - c373 / c374;
            const double c376 = std::pow(c164, 2);
            const double c377 = std::pow(c165, 2);
            const double c378 = c375 / c165 - c376 / c377;
            const double c379 = c154 * c166 + c72 * c358 + c166 * c154 + c66 * c378;
            const double c380 = c76 * c379;
            const double c381 = c175 * c167;
            const double c382 = c99 * std::pow(c74, c284);
            const double c383 = c1 * c382 * c171;
            const double c384 = c340 * c170;
            const double c385 =  - c384;
            const double c386 = c385 / c343;
            const double c387 = c99 * std::pow(c75, c284);
            const double c388 = c1 * c387 * c174;
            const double c389 = c340 * c173;
            const double c390 =  - c389;
            const double c391 = c390 / c343;
            const double c392 = c171 * c383 + c169 * c386 + c174 * c388 + c172 * c391;
            const double c393 = 0.033774 * ( c167 * c175 + c380 + c381 + c73 * c392) ;
            const double c394 = 0.2137 * c357;
            const double c395 = 0.062182 * ( 7.5957 * c362 + 3.5876 * c357 + 1.6382 * c366 + 0.49294 * c369) ;
            const double c396 =  - c395;
            const double c397 = 2 * c81 * c178;
            const double c398 = c397 * c179;
            const double c399 = std::pow(c180, 2);
            const double c400 = c396 / c180 - c398 / c399;
            const double c401 = std::pow(c181, 2);
            const double c402 = std::pow(c182, 2);
            const double c403 = c400 / c182 - c401 / c402;
            const double c404 = 0.062182 * ( c177 * c183 + c83 * c394 + c183 * c177 + c80 * c403) ;
            const double c405 = 3 * c60 * c144;
            const double c406 = 4 * ( c144 * c405 + c185 * c344) ;
            const double c407 = 0.20548 * c357;
            const double c408 = 0.03109 * ( 0.141189e2 * c362 + 6.1977 * c357 + 3.3662 * c366 + 0.62517 * c369) ;
            const double c409 =  - c408;
            const double c410 = 2 * c87 * c188;
            const double c411 = c410 * c189;
            const double c412 = std::pow(c190, 2);
            const double c413 = c409 / c190 - c411 / c412;
            const double c414 = std::pow(c191, 2);
            const double c415 = std::pow(c192, 2);
            const double c416 = c413 / c192 - c414 / c415;
            const double c417 = c404 - 0.03109 * ( c187 * c193 + c89 * c407 + c193 * c187 + c86 * c416) ;
            const double c418 = c76 * c417;
            const double c419 = c175 * c194;
            const double c420 = c194 * c175 + c418 + c419 + c90 * c392;
            const double c421 = ( c149 * c176 + c77 * c350 + c176 * c149 + c62 * c393)  / c79 - c404 + ( c186 * c196 + c91 * c406 + c196 * c186 + c85 * c420)  / c92;
            const double c422 = c197 + c197 + c55 * c421 + c334;
            const double c423 = std::pow(c96, -3);
            const double c424 = -2 * c423 * c201;
            const double c425 = 0.006 * c298;
            const double c426 = c425 / 2;
            const double c427 =  - ( c201 * c424 + c199 * c426) ;
            const double c428 = -1.85 * ( c202 * c200 + c95 * c427 + c200 * c202 + c97 * c425)  / 2;
            const double c429 = 2 / c143;
            const double c430 = c429 - c341 / c343;
            const double c431 =  - ( c429 + c345 / c343) ;
            const double c432 = c144 * c244 + c57 * c430 + c146 * c242 + c56 * c431;
            const double c433 = 2 * ( c144 * c242 + c59 * c430) ;
            const double c434 = c147 * c246 + c61 * c432 + c148 * c245 + c58 * c433;
            const double c435 = c167 * c252 + c380;
            const double c436 = c1 * c382 * c249;
            const double c437 = 1.9999999999999998 / c143;
            const double c438 = c437 - c384 / c343;
            const double c439 = c1 * c387 * c251;
            const double c440 =  - ( c437 + c389 / c343) ;
            const double c441 = c171 * c436 + c169 * c438 + c174 * c439 + c172 * c440;
            const double c442 = 0.033774 * ( c435 + c381 + c73 * c441) ;
            const double c443 = 3 * c60 * c242;
            const double c444 = 4 * ( c144 * c443 + c185 * c430) ;
            const double c445 = c194 * c252 + c418;
            const double c446 = c445 + c419 + c90 * c441;
            const double c447 = ( c149 * c253 + c77 * c434 + c176 * c247 + c62 * c442)  / c79 - c404 + ( c186 * c255 + c91 * c444 + c196 * c254 + c85 * c446)  / c92;
            const double c448 = c256 + c197 + c55 * c447;
            const double c449 = -2 * c423 * c259;
            const double c450 =  - c201 * c449;
            const double c451 = -1.85 * ( c202 * c258 + c95 * c450 + c200 * c260)  / 2;
            const double c452 = 2.388 * c264;
            const double c453 = -2 * c299 * c262;
            const double c454 = 0.004 * c110;
            const double c455 =  - ( c113 * c453 + c112 * c454) ;
            const double c456 = 0.004 * ( c111 * c263 + c12 * c110 + c114 * c9 + c10 * c455) ;
            const double c457 = c115 * c452 + c108 * c456;
            const double c458 = -2 * c335 * c266;
            const double c459 = 0.2 * c110;
            const double c460 =  - ( c139 * c458 + c138 * c459) ;
            const double c461 = -0.257 * 0.2 * ( c111 * c267 + c39 * c110 + c140 * c9 + c10 * c460) ;
            const double c462 = -2 * c423 * c270;
            const double c463 = 0.006 * c110;
            const double c464 = c463 / 2;
            const double c465 =  - ( c201 * c462 + c199 * c464) ;
            const double c466 = -1.85 * ( c202 * c269 + c95 * c465 + c200 * c271 + c97 * c463)  / 2;
            const double c467 = -2 * c423 * c281;
            const double c468 =  - c201 * c467;
            const double c469 = -1.85 * ( c202 * c280 + c95 * c468 + c200 * c282)  / 2;
            const double c470 = c1 * c99 * std::pow(rhob, c284);
            const double c471 = attenuation(2, c17);
            const double c472 = c471 * c208;
            const double c473 = std::pow(c16, -3);
            const double c474 = -2 * c473 * c207;
            const double c475 = 3.8977770897207539 * c3 * c103 * std::pow(rhob, c290);
            const double c476 = 0.15 * (  - ( c207 * c474 + c206 * c475) ) ;
            const double c477 = c208 * c472 + c205 * c476;
            const double c478 = c204 * c209 + c18 * c470 + c209 * c204 + c15 * c477;
            const double c479 = 2.388 * c217;
            const double c480 = c8 * c109 * std::pow(rhob, c296);
            const double c481 = gammabb * c480;
            const double c482 = std::pow(c22, -3);
            const double c483 = -2 * c482 * c215;
            const double c484 = 0.004 * c481;
            const double c485 =  - ( c215 * c483 + c214 * c484) ;
            const double c486 = 0.004 * ( c213 * c216 + c23 * c481 + c216 * c213 + c21 * c485) ;
            const double c487 = c217 * c479 + c211 * c486;
            const double c488 = c103 * std::pow(c42, c290);
            const double c489 = c3 * c488 * c221;
            const double c490 = 2 * c41 * c118;
            const double c491 =  - c490 * c119;
            const double c492 = std::pow(c220, 2);
            const double c493 = c491 / c492;
            const double c494 = c221 * c489 + c219 * c493;
            const double c495 = 0.20548 * c494;
            const double c496 = 2 * c225;
            const double c497 = c496 * c222;
            const double c498 = std::pow(c224, 2);
            const double c499 = c494 / c224 - c497 / c498;
            const double c500 = 2 * c227;
            const double c501 = c500 * c221;
            const double c502 = std::pow(c226, 2);
            const double c503 = c493 / c226 - c501 / c502;
            const double c504 = c128 * std::pow(c42, c321);
            const double c505 = c32 * c504 * c221;
            const double c506 = 0.03109 * ( 0.141189e2 * c499 + 6.1977 * c494 + 3.3662 * c503 + 0.62517 * ( c221 * c505 + c228 * c493) ) ;
            const double c507 =  - c506;
            const double c508 = 2 * c47 * c229;
            const double c509 = c508 * c230;
            const double c510 = std::pow(c231, 2);
            const double c511 = c507 / c231 - c509 / c510;
            const double c512 = std::pow(c232, 2);
            const double c513 = std::pow(c233, 2);
            const double c514 = c511 / c233 - c512 / c513;
            const double c515 = 0.03109 * ( c223 * c234 + c49 * c495 + c234 * c223 + c44 * c514) ;
            const double c516 = c235 + c235 + rhob * c515;
            const double c517 = std::pow(c52, -3);
            const double c518 = -2 * c517 * c238;
            const double c519 = 0.2 * c481;
            const double c520 =  - ( c238 * c518 + c237 * c519) ;
            const double c521 = -0.257 * 0.2 * ( c213 * c239 + c53 * c481 + c239 * c213 + c21 * c520) ;
            const double c522 =  - c340 * c241;
            const double c523 = c522 / c343;
            const double c524 =  - c340 * c243;
            const double c525 = c524 / c343;
            const double c526 = c242 * c244 + c57 * c523 + c244 * c242 + c56 * c525;
            const double c527 = 2 * ( std::pow(c242, 2) + c59 * c523) ;
            const double c528 = c245 * c246 + c61 * c526 + c246 * c245 + c58 * c527;
            const double c529 =  - c340 * c248;
            const double c530 = c529 / c343;
            const double c531 =  - c340 * c250;
            const double c532 = c531 / c343;
            const double c533 = c249 * c436 + c169 * c530 + c251 * c439 + c172 * c532;
            const double c534 = 0.033774 * ( c435 + c252 * c167 + c73 * c533) ;
            const double c535 = 4 * ( c242 * c443 + c185 * c523) ;
            const double c536 = c445 + c252 * c194 + c90 * c533;
            const double c537 = ( c247 * c253 + c77 * c528 + c253 * c247 + c62 * c534)  / c79 - c404 + ( c254 * c255 + c91 * c535 + c255 * c254 + c85 * c536)  / c92;
            const double c538 = c256 + c256 + c55 * c537 + c516;
            const double c539 = 0.006 * c481;
            const double c540 = c539 / 2;
            const double c541 =  - ( c259 * c449 + c199 * c540) ;
            const double c542 = -1.85 * ( c260 * c258 + c95 * c541 + c258 * c260 + c97 * c539)  / 2;
            const double c543 =  - c259 * c462;
            const double c544 = -1.85 * ( c260 * c269 + c95 * c543 + c258 * c271)  / 2;
            const double c545 = 2.388 * c275;
            const double c546 = -2 * c482 * c273;
            const double c547 = 0.004 * c212;
            const double c548 =  - ( c215 * c546 + c214 * c547) ;
            const double c549 = 0.004 * ( c213 * c274 + c23 * c212 + c216 * c20 + c21 * c548) ;
            const double c550 = c217 * c545 + c211 * c549;
            const double c551 = -2 * c517 * c277;
            const double c552 = 0.2 * c212;
            const double c553 =  - ( c238 * c551 + c237 * c552) ;
            const double c554 = -0.257 * 0.2 * ( c213 * c278 + c53 * c212 + c239 * c20 + c21 * c553) ;
            const double c555 = 0.006 * c212;
            const double c556 = c555 / 2;
            const double c557 =  - ( c259 * c467 + c199 * c556) ;
            const double c558 = -1.85 * ( c260 * c280 + c95 * c557 + c258 * c282 + c97 * c555)  / 2;
            const double c559 =  - c262 * c453;
            const double c560 = 0.004 * ( c9 * c263 + c263 * c9 + c10 * c559) ;
            const double c561 = c264 * c452 + c108 * c560;
            const double c562 =  - c266 * c458;
            const double c563 = -0.257 * 0.2 * ( c9 * c267 + c267 * c9 + c10 * c562) ;
            const double c564 =  - c270 * c462;
            const double c565 = -1.85 * ( c271 * c269 + c95 * c564 + c269 * c271)  / 2;
            const double c566 =  - c270 * c467;
            const double c567 = -1.85 * ( c271 * c280 + c95 * c566 + c269 * c282)  / 2;
            const double c568 =  - c273 * c546;
            const double c569 = 0.004 * ( c20 * c274 + c274 * c20 + c21 * c568) ;
            const double c570 = c275 * c545 + c211 * c569;
            const double c571 =  - c277 * c551;
            const double c572 = -0.257 * 0.2 * ( c20 * c278 + c278 * c20 + c21 * c571) ;
            const double c573 =  - c281 * c467;
            const double c574 = -1.85 * ( c282 * c280 + c95 * c573 + c280 * c282)  / 2;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c107 * c116 + c14 * c294 + c116 * c107 + c7 * c304)  : 0.) + (rhoa >= eps ?  - ( c137 * c141 + c40 * c334 + c141 * c137 + c37 * c339)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c198 * c203 + c98 * c422 + c203 * c198 + c94 * c428 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c198 * c261 + c98 * c448 + c203 * c257 + c94 * c451 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c107 * c265 + c7 * c457)  : 0.) + (rhoa >= eps ?  - ( c137 * c268 + c37 * c461)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c198 * c272 + c94 * c466 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c198 * c283 + c94 * c469 : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c210 * c218 + c25 * c478 + c218 * c210 + c19 * c487)  : 0.) + (rhob >= eps ?  - ( c236 * c240 + c54 * c516 + c240 * c236 + c51 * c521)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c257 * c261 + c98 * c538 + c261 * c257 + c94 * c542 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c257 * c272 + c94 * c544 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c210 * c276 + c19 * c550)  : 0.) + (rhob >= eps ?  - ( c236 * c279 + c51 * c554)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c257 * c283 + c94 * c558 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c7 * c561 : 0.) + (rhoa >= eps ?  - c37 * c563 : 0.) + (rhoa >= eps ? (rhob >= eps ? c94 * c565 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c94 * c567 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c19 * c570 : 0.) + (rhob >= eps ?  - c51 * c572 : 0.) + (rhoa >= eps ? (rhob >= eps ? c94 * c574 : 0.) : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c575 = c116 * c294;
            const double c576 = c107 * c304;
            const double c577 = c106 * c285;
            const double c578 = c100 * c293;
            const double c579 = c284 - 1;
            const double c580 = c290 - 1;
            const double c581 = c114 * c298;
            const double c582 = c111 * c302;
            const double c583 = c296 - 1;
            const double c584 = gammaaa * c8 * c109 * c296 * std::pow(rhoa, c583);
            const double c585 = std::pow(c11, -4);
            const double c586 = c141 * c334;
            const double c587 = c137 * c339;
            const double c588 = c135 * c312;
            const double c589 = c123 * c332;
            const double c590 =  - c119 * 2 * std::pow(c118, 2);
            const double c591 = c590 / c309 - ( 2 * c120 * c307 * c308)  / std::pow(c309, 2);
            const double c592 = c306 * c310 + c121 * c3 * ( c121 * c103 * c290 * std::pow(c27, c580) * c121 + c305 * c310)  + c310 * c306 + c117 * c591;
            const double c593 = c313 * c311;
            const double c594 = c317 * c310;
            const double c595 = c321 - 1;
            const double c596 = c326 * c325;
            const double c597 = c133 * c329;
            const double c598 = c333 + c333 + c333 + rhoa * 0.03109 * ( c588 + c589 + c312 * c135 + c35 * 0.20548 * c592 + c589 + c588 + c332 * c123 + c29 * ( ( (  - 0.03109 * ( 0.141189e2 * ( c592 / c124 - c593 / c315 - ( ( c122 * 2 * c316 + c593)  / c315 - ( 2 * c124 * c313 * c314)  / std::pow(c315, 2)) )  + 6.1977 * c592 + 3.3662 * ( c591 / c126 - c594 / c319 - ( ( c121 * 2 * c320 + c594)  / c319 - ( 2 * c126 * c317 * c318)  / std::pow(c319, 2)) )  + 0.62517 * ( c323 * c310 + c121 * c32 * ( c121 * c128 * c321 * std::pow(c27, c595) * c121 + c322 * c310)  + c310 * c323 + c129 * c591) ) )  / c132 - c596 / c328 - ( ( c131 * 2 * ( std::pow(c130, 2) + c33 * c324)  + c596)  / c328 - ( 2 * c132 * c326 * c327)  / std::pow(c328, 2)) )  / c134 - c597 / c331 - ( ( 2 * c597)  / c331 - ( 2 * c134 * c133 * c330)  / std::pow(c331, 2)) ) ) ;
            const double c599 = c140 * c298;
            const double c600 = c111 * c338;
            const double c601 = std::pow(c38, -4);
            const double c602 = c203 * c422;
            const double c603 = c198 * c428;
            const double c604 = c176 * c350;
            const double c605 = c149 * c393;
            const double c606 = c148 * c348;
            const double c607 = c147 * c349;
            const double c608 = c146 * c344;
            const double c609 = c144 * c347;
            const double c610 = 2 * c142;
            const double c611 = 2 * c143 * c340;
            const double c612 = std::pow(c343, 2);
            const double c613 = ( c611 * c342)  / c612;
            const double c614 = (  - c610)  / c343 - c613;
            const double c615 = 2 * c145;
            const double c616 = ( c611 * c346)  / c612;
            const double c617 = c175 * c379;
            const double c618 = c167 * c392;
            const double c619 = c166 * c358;
            const double c620 = c154 * c378;
            const double c621 = c590 / c355 - ( 2 * c151 * c353 * c354)  / std::pow(c355, 2);
            const double c622 = c352 * c356 + c152 * c3 * ( c152 * c103 * c290 * std::pow(c64, c580) * c152 + c351 * c356)  + c356 * c352 + c150 * c621;
            const double c623 = c359 * c357;
            const double c624 = c622 / c155 - c623 / c361 - ( ( c153 * 2 * c362 + c623)  / c361 - ( 2 * c155 * c359 * c360)  / std::pow(c361, 2)) ;
            const double c625 = c363 * c356;
            const double c626 = c621 / c157 - c625 / c365 - ( ( c152 * 2 * c366 + c625)  / c365 - ( 2 * c157 * c363 * c364)  / std::pow(c365, 2)) ;
            const double c627 = c368 * c356 + c152 * c32 * ( c152 * c128 * c321 * std::pow(c64, c595) * c152 + c367 * c356)  + c356 * c368 + c159 * c621;
            const double c628 = c372 * c371;
            const double c629 = c164 * c375;
            const double c630 = c76 * ( c619 + c620 + c358 * c166 + c72 * 0.11125 * c622 + c620 + c619 + c378 * c154 + c66 * ( ( (  - 0.033774 * ( 10.357 * c624 + 3.6231 * c622 + 0.88026 * c626 + 0.49671 * c627) )  / c163 - c628 / c374 - ( ( c162 * 2 * ( std::pow(c161, 2) + c70 * c370)  + c628)  / c374 - ( 2 * c163 * c372 * c373)  / std::pow(c374, 2)) )  / c165 - c629 / c377 - ( ( 2 * c629)  / c377 - ( 2 * c165 * c164 * c376)  / std::pow(c377, 2)) ) ) ;
            const double c631 = c392 * c167;
            const double c632 = c284 * std::pow(c74, c579);
            const double c633 = 2 * c170;
            const double c634 = ( c611 * c385)  / c612;
            const double c635 = c284 * std::pow(c75, c579);
            const double c636 = 2 * c173;
            const double c637 = ( c611 * c390)  / c612;
            const double c638 = c383 * c386 + c171 * c1 * ( c171 * c99 * c632 * c171 + c382 * c386)  + c386 * c383 + c169 * ( (  - c633)  / c343 - c634)  + c388 * c391 + c174 * c1 * ( c174 * c99 * c635 * c174 + c387 * c391)  + c391 * c388 + c172 * ( (  - c636)  / c343 - c637) ;
            const double c639 = c183 * c394;
            const double c640 = c177 * c403;
            const double c641 = c397 * c396;
            const double c642 = c181 * c400;
            const double c643 = 0.062182 * ( c639 + c640 + c394 * c183 + c83 * 0.2137 * c622 + c640 + c639 + c403 * c177 + c80 * ( ( (  - 0.062182 * ( 7.5957 * c624 + 3.5876 * c622 + 1.6382 * c626 + 0.49294 * c627) )  / c180 - c641 / c399 - ( ( c179 * 2 * ( std::pow(c178, 2) + c81 * c395)  + c641)  / c399 - ( 2 * c180 * c397 * c398)  / std::pow(c399, 2)) )  / c182 - c642 / c402 - ( ( 2 * c642)  / c402 - ( 2 * c182 * c181 * c401)  / std::pow(c402, 2)) ) ) ;
            const double c644 = c196 * c406;
            const double c645 = c186 * c420;
            const double c646 = c175 * c417;
            const double c647 = c194 * c392;
            const double c648 = c193 * c407;
            const double c649 = c187 * c416;
            const double c650 = c410 * c409;
            const double c651 = c191 * c413;
            const double c652 = c76 * ( c643 - 0.03109 * ( c648 + c649 + c407 * c193 + c89 * 0.20548 * c622 + c649 + c648 + c416 * c187 + c86 * ( ( (  - 0.03109 * ( 0.141189e2 * c624 + 6.1977 * c622 + 3.3662 * c626 + 0.62517 * c627) )  / c190 - c650 / c412 - ( ( c189 * 2 * ( std::pow(c188, 2) + c87 * c408)  + c650)  / c412 - ( 2 * c190 * c410 * c411)  / std::pow(c412, 2)) )  / c192 - c651 / c415 - ( ( 2 * c651)  / c415 - ( 2 * c192 * c191 * c414)  / std::pow(c415, 2)) ) ) ) ;
            const double c653 = c392 * c194;
            const double c654 = c200 * c427;
            const double c655 = c202 * c425;
            const double c656 = std::pow(c96, -4);
            const double c657 = 0.006 * c584;
            const double c658 = c203 * c448;
            const double c659 = c198 * c451;
            const double c660 = c176 * c434;
            const double c661 = c149 * c442;
            const double c662 = c148 * c432;
            const double c663 = c147 * c433;
            const double c664 = c146 * c430;
            const double c665 = c144 * c431;
            const double c666 = 2 * c340;
            const double c667 = c610 + c666;
            const double c668 = (  - c667)  / c343 - c613;
            const double c669 = c615 - c666;
            const double c670 = c167 * c441;
            const double c671 = c379 * c252 + c630;
            const double c672 = c670 + c617;
            const double c673 = c99 * c632 * c249;
            const double c674 = 1.9999999999999998 * c340;
            const double c675 = c633 + c674;
            const double c676 = c99 * c635 * c251;
            const double c677 = c636 - c674;
            const double c678 = c383 * c438 + c171 * c1 * ( c171 * c673 + c382 * c438)  + c386 * c436 + c169 * ( (  - c675)  / c343 - c634)  + c388 * c440 + c174 * c1 * ( c174 * c676 + c387 * c440)  + c391 * c439 + c172 * ( (  - c677)  / c343 - c637) ;
            const double c679 = c196 * c444;
            const double c680 = c186 * c446;
            const double c681 = c194 * c441;
            const double c682 = c417 * c252 + c652;
            const double c683 = c681 + c646;
            const double c684 = c200 * c450;
            const double c685 = -3 * c656 * c259;
            const double c686 = c107 * c457;
            const double c687 = c114 * c110;
            const double c688 = c111 * c455;
            const double c689 = -3 * c585 * c262;
            const double c690 = c137 * c461;
            const double c691 = c140 * c110;
            const double c692 = c111 * c460;
            const double c693 = -3 * c601 * c266;
            const double c694 = c198 * c466;
            const double c695 = c200 * c465;
            const double c696 = c202 * c463;
            const double c697 = -3 * c656 * c270;
            const double c698 = 0.006 * c297;
            const double c699 = c198 * c469;
            const double c700 = c200 * c468;
            const double c701 = -3 * c656 * c281;
            const double c702 = ( -2 * c340)  / c343;
            const double c703 = c702 - ( c667 / c343 - ( c611 * c341)  / c612) ;
            const double c704 = c252 * c379;
            const double c705 = c167 * c533;
            const double c706 = c704 + c705 + c671;
            const double c707 = c1 * ( c249 * c673 + c382 * c530) ;
            const double c708 = ( -1.9999999999999998 * c340)  / c343;
            const double c709 = c1 * ( c251 * c676 + c387 * c532) ;
            const double c710 = c436 * c438 + c171 * c707 + c438 * c436 + c169 * ( c708 - ( c675 / c343 - ( c611 * c384)  / c612) )  + c439 * c440 + c174 * c709 + c440 * c439 + c172 * (  - ( c708 + c677 / c343 - ( c611 * c389)  / c612) ) ;
            const double c711 = 3 * ( c242 * c246 + c60 * c523) ;
            const double c712 = c252 * c417;
            const double c713 = c194 * c533;
            const double c714 = c712 + c713 + c682;
            const double c715 = -2 * ( c259 * c685 + c423 * c540) ;
            const double c716 = -2 * c259 * c697;
            const double c717 = -2 * ( c259 * c701 + c423 * c556) ;
            const double c718 = 2.388 * c560;
            const double c719 = -2 * c262 * c689;
            const double c720 = -2 * c266 * c693;
            const double c721 = -2 * c270 * c697;
            const double c722 = -2 * c270 * c701;
            const double c723 = -2 * c281 * c701;
            const double c724 = c218 * c478;
            const double c725 = c210 * c487;
            const double c726 = c209 * c470;
            const double c727 = c204 * c477;
            const double c728 = c216 * c481;
            const double c729 = c213 * c485;
            const double c730 = gammabb * c8 * c109 * c296 * std::pow(rhob, c583);
            const double c731 = std::pow(c22, -4);
            const double c732 = c240 * c516;
            const double c733 = c236 * c521;
            const double c734 = c234 * c495;
            const double c735 = c223 * c514;
            const double c736 = c590 / c492 - ( 2 * c220 * c490 * c491)  / std::pow(c492, 2);
            const double c737 = c489 * c493 + c221 * c3 * ( c221 * c103 * c290 * std::pow(c42, c580) * c221 + c488 * c493)  + c493 * c489 + c219 * c736;
            const double c738 = c496 * c494;
            const double c739 = c500 * c493;
            const double c740 = c508 * c507;
            const double c741 = c232 * c511;
            const double c742 = c515 + c515 + c515 + rhob * 0.03109 * ( c734 + c735 + c495 * c234 + c49 * 0.20548 * c737 + c735 + c734 + c514 * c223 + c44 * ( ( (  - 0.03109 * ( 0.141189e2 * ( c737 / c224 - c738 / c498 - ( ( c222 * 2 * c499 + c738)  / c498 - ( 2 * c224 * c496 * c497)  / std::pow(c498, 2)) )  + 6.1977 * c737 + 3.3662 * ( c736 / c226 - c739 / c502 - ( ( c221 * 2 * c503 + c739)  / c502 - ( 2 * c226 * c500 * c501)  / std::pow(c502, 2)) )  + 0.62517 * ( c505 * c493 + c221 * c32 * ( c221 * c128 * c321 * std::pow(c42, c595) * c221 + c504 * c493)  + c493 * c505 + c228 * c736) ) )  / c231 - c740 / c510 - ( ( c230 * 2 * ( std::pow(c229, 2) + c47 * c506)  + c740)  / c510 - ( 2 * c231 * c508 * c509)  / std::pow(c510, 2)) )  / c233 - c741 / c513 - ( ( 2 * c741)  / c513 - ( 2 * c233 * c232 * c512)  / std::pow(c513, 2)) ) ) ;
            const double c743 = c239 * c481;
            const double c744 = c213 * c520;
            const double c745 = std::pow(c52, -4);
            const double c746 = c261 * c538;
            const double c747 = c257 * c542;
            const double c748 = c253 * c528;
            const double c749 = c247 * c534;
            const double c750 = c246 * c526;
            const double c751 = c245 * c527;
            const double c752 = c244 * c523;
            const double c753 = c242 * c525;
            const double c754 = (  - 2 * c241)  / c343 - ( c611 * c522)  / c612;
            const double c755 = c436 * c530 + c249 * c707 + c530 * c436 + c169 * ( (  - 2 * c248)  / c343 - ( c611 * c529)  / c612)  + c439 * c532 + c251 * c709 + c532 * c439 + c172 * ( (  - 2 * c250)  / c343 - ( c611 * c531)  / c612) ;
            const double c756 = c255 * c535;
            const double c757 = c254 * c536;
            const double c758 = c258 * c541;
            const double c759 = c260 * c539;
            const double c760 = 0.006 * c730;
            const double c761 = c257 * c544;
            const double c762 = c258 * c543;
            const double c763 = c210 * c550;
            const double c764 = c216 * c212;
            const double c765 = c213 * c548;
            const double c766 = -3 * c731 * c273;
            const double c767 = c236 * c554;
            const double c768 = c239 * c212;
            const double c769 = c213 * c553;
            const double c770 = -3 * c745 * c277;
            const double c771 = c257 * c558;
            const double c772 = c258 * c557;
            const double c773 = c260 * c555;
            const double c774 = 0.006 * c480;
            const double c775 = 2.388 * c569;
            const double c776 = -2 * c273 * c766;
            const double c777 = -2 * c277 * c770;
            const double c778 = c9 * c559;
            const double c779 = c9 * c562;
            const double c780 = c269 * c564;
            const double c781 = c269 * c566;
            const double c782 = c20 * c568;
            const double c783 = c20 * c571;
            const double c784 = c280 * c573;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.9305257363491 * ( c575 + c576 + c294 * c116 + c14 * ( c577 + c578 + c285 * c106 + c6 * c1 * c99 * c284 * std::pow(rhoa, c579) + c578 + c577 + c293 * c100 + c2 * ( c287 * c292 + c105 * ( c105 * attenuation(3, c5) * c105 + c286 * c292)  + c292 * c287 + c101 * 0.15 * (  - ( c289 * c291 + c104 * -2 * ( c104 * -3 * std::pow(c4, -4) * c104 + c288 * c291)  + c291 * c289 + c102 * 3.8977770897207539 * c3 * c103 * c290 * std::pow(rhoa, c580)) ) ) )  + c576 + c575 + c304 * c107 + c7 * ( c295 * c303 + c115 * 2.388 * c303 + c303 * c295 + c108 * 0.004 * ( c581 + c582 + c298 * c114 + c12 * c584 + c582 + c581 + c302 * c111 + c10 * (  - ( c300 * c301 + c113 * -2 * ( c113 * -3 * c585 * c113 + c299 * c301)  + c301 * c300 + c112 * 0.004 * c584) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c586 + c587 + c334 * c141 + c40 * c598 + c587 + c586 + c339 * c137 + c37 * -0.257 * 0.2 * ( c599 + c600 + c298 * c140 + c39 * c584 + c600 + c599 + c338 * c111 + c10 * (  - ( c336 * c337 + c139 * -2 * ( c139 * -3 * c601 * c139 + c335 * c337)  + c337 * c336 + c138 * 0.2 * c584) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c602 + c603 + c422 * c203 + c98 * ( c421 + c421 + c421 + c55 * ( ( c604 + c605 + c350 * c176 + c77 * ( c606 + c607 + c348 * c148 + c61 * ( c608 + c609 + c344 * c146 + c57 * c614 + c609 + c608 + c347 * c144 + c56 * ( (  - c615)  / c343 - c616) )  + c607 + c606 + c349 * c147 + c58 * 2 * ( 2 * c144 * c344 + c344 * c144 + c59 * c614) )  + c605 + c604 + c393 * c149 + c62 * 0.033774 * ( c617 + c618 + c379 * c175 + c630 + c618 + c617 + c631 + c73 * c638) )  / c79 - c643 + ( c644 + c645 + c406 * c196 + c91 * 4 * ( c405 * c344 + c144 * 3 * ( c144 * c148 + c60 * c344)  + c344 * c405 + c185 * c614)  + c645 + c644 + c420 * c186 + c85 * ( c646 + c647 + c417 * c175 + c652 + c647 + c646 + c653 + c90 * c638) )  / c92)  + c598)  + c603 + c602 + c428 * c198 + c94 * -1.85 * ( c654 + c655 + c427 * c200 + c95 * (  - ( c424 * c426 + c201 * -2 * ( c201 * -3 * c656 * c201 + c423 * c426)  + c426 * c424 + c199 * c657 / 2) )  + c655 + c654 + c425 * c202 + c97 * c657)  / 2 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = (rhoa >= eps ? (rhob >= eps ? c658 + c659 + c422 * c261 + c98 * ( c447 + c447 + c421 + c55 * ( ( c660 + c661 + c350 * c253 + c77 * ( c662 + c663 + c348 * c246 + c61 * ( c664 + c665 + c344 * c244 + c57 * c668 + c665 + c664 + c347 * c242 + c56 * ( (  - c669)  / c343 - c616) )  + c663 + c662 + c349 * c245 + c58 * 2 * ( 2 * c144 * c430 + c344 * c242 + c59 * c668) )  + c661 + c660 + c393 * c247 + c62 * 0.033774 * ( c617 + c670 + c671 + c672 + c631 + c73 * c678) )  / c79 - c643 + ( c679 + c680 + c406 * c255 + c91 * 4 * ( c405 * c430 + c144 * 3 * ( c144 * c246 + c60 * c430)  + c344 * c443 + c185 * c668)  + c680 + c679 + c420 * c254 + c85 * ( c646 + c681 + c682 + c683 + c653 + c90 * c678) )  / c92) )  + c659 + c658 + c428 * c257 + c94 * -1.85 * ( c684 + c427 * c258 + c95 * (  - ( c201 * -2 * c201 * c685 + c426 * c449) )  + c684 + c425 * c260)  / 2 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.9305257363491 * ( c686 + c294 * c265 + c686 + c7 * ( c295 * c456 + c115 * 2.388 * c456 + c303 * c452 + c108 * 0.004 * ( c687 + c688 + c298 * c263 + c12 * c297 + c688 + c687 + c302 * c9 + c10 * (  - ( c300 * c454 + c113 * -2 * ( c113 * c689 + c299 * c454)  + c301 * c453 + c112 * 0.004 * c297) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c690 + c334 * c268 + c690 + c37 * -0.257 * 0.2 * ( c691 + c692 + c298 * c267 + c39 * c297 + c692 + c691 + c338 * c9 + c10 * (  - ( c336 * c459 + c139 * -2 * ( c139 * c693 + c335 * c459)  + c337 * c458 + c138 * 0.2 * c297) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c694 + c422 * c272 + c694 + c94 * -1.85 * ( c695 + c696 + c427 * c269 + c95 * (  - ( c424 * c464 + c201 * -2 * ( c201 * c697 + c423 * c464)  + c426 * c462 + c199 * c698 / 2) )  + c696 + c695 + c425 * c271 + c97 * c698)  / 2 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = (rhoa >= eps ? (rhob >= eps ? c699 + c422 * c283 + c699 + c94 * -1.85 * ( c700 + c427 * c280 + c95 * (  - ( c201 * -2 * c201 * c701 + c426 * c467) )  + c700 + c425 * c282)  / 2 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = (rhoa >= eps ? (rhob >= eps ? c261 * c448 + c198 * c542 + c448 * c261 + c98 * ( c537 + c447 + c447 + c55 * ( ( c253 * c434 + c149 * c534 + c434 * c253 + c77 * ( c246 * c432 + c147 * c527 + c432 * c246 + c61 * ( c244 * c430 + c144 * c525 + c430 * c244 + c57 * c703 + c242 * c431 + c146 * c523 + c431 * c242 + c56 * (  - ( c702 + c669 / c343 - ( c611 * c345)  / c612) ) )  + c245 * c433 + c148 * c526 + c433 * c245 + c58 * 2 * ( c242 * c430 + c144 * c523 + c430 * c242 + c59 * c703) )  + c247 * c442 + c176 * c528 + c442 * c247 + c62 * 0.033774 * ( c706 + c672 + c441 * c167 + c73 * c710) )  / c79 - c643 + ( c255 * c444 + c186 * c536 + c444 * c255 + c91 * 4 * ( c443 * c430 + c144 * c711 + c430 * c443 + c185 * c703)  + c254 * c446 + c196 * c535 + c446 * c254 + c85 * ( c714 + c683 + c441 * c194 + c90 * c710) )  / c92) )  + c257 * c451 + c203 * c538 + c451 * c257 + c94 * -1.85 * ( c258 * c450 + c202 * c539 + c450 * c258 + c95 * (  - c201 * c715)  + c200 * c541)  / 2 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = (rhoa >= eps ? (rhob >= eps ? c198 * c544 + c448 * c272 + c257 * c466 + c94 * -1.85 * ( c258 * c465 + c450 * c269 + c95 * (  - ( c449 * c464 + c201 * c716) )  + c260 * c463 + c200 * c543)  / 2 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = (rhoa >= eps ? (rhob >= eps ? c198 * c558 + c448 * c283 + c257 * c469 + c94 * -1.85 * ( c258 * c468 + c202 * c555 + c450 * c280 + c95 * (  - c201 * c717)  + c200 * c557)  / 2 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.9305257363491 * ( c107 * c561 + c7 * ( c452 * c456 + c115 * c718 + c456 * c452 + c108 * 0.004 * ( c263 * c110 + c111 * c559 + c110 * c263 + c9 * c455 + c455 * c9 + c10 * (  - ( c453 * c454 + c113 * c719 + c454 * c453) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c137 * c563 + c37 * -0.257 * 0.2 * ( c267 * c110 + c111 * c562 + c110 * c267 + c9 * c460 + c460 * c9 + c10 * (  - ( c458 * c459 + c139 * c720 + c459 * c458) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c198 * c565 + c94 * -1.85 * ( c269 * c465 + c465 * c269 + c95 * (  - ( c462 * c464 + c201 * c721 + c464 * c462) )  + c271 * c463 + c200 * c564 + c463 * c271)  / 2 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = (rhoa >= eps ? (rhob >= eps ? c198 * c567 + c94 * -1.85 * ( c269 * c468 + c465 * c280 + c95 * (  - ( c201 * c722 + c464 * c467) )  + c200 * c566 + c463 * c282)  / 2 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = (rhoa >= eps ? (rhob >= eps ? c198 * c574 + c94 * -1.85 * ( c280 * c468 + c468 * c280 + c95 * (  - c201 * c723)  + c200 * c573)  / 2 : 0.) : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.9305257363491 * ( c724 + c725 + c478 * c218 + c25 * ( c726 + c727 + c470 * c209 + c18 * c1 * c99 * c284 * std::pow(rhob, c579) + c727 + c726 + c477 * c204 + c15 * ( c472 * c476 + c208 * ( c208 * attenuation(3, c17) * c208 + c471 * c476)  + c476 * c472 + c205 * 0.15 * (  - ( c474 * c475 + c207 * -2 * ( c207 * -3 * std::pow(c16, -4) * c207 + c473 * c475)  + c475 * c474 + c206 * 3.8977770897207539 * c3 * c103 * c290 * std::pow(rhob, c580)) ) ) )  + c725 + c724 + c487 * c210 + c19 * ( c479 * c486 + c217 * 2.388 * c486 + c486 * c479 + c211 * 0.004 * ( c728 + c729 + c481 * c216 + c23 * c730 + c729 + c728 + c485 * c213 + c21 * (  - ( c483 * c484 + c215 * -2 * ( c215 * -3 * c731 * c215 + c482 * c484)  + c484 * c483 + c214 * 0.004 * c730) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c732 + c733 + c516 * c240 + c54 * c742 + c733 + c732 + c521 * c236 + c51 * -0.257 * 0.2 * ( c743 + c744 + c481 * c239 + c53 * c730 + c744 + c743 + c520 * c213 + c21 * (  - ( c518 * c519 + c238 * -2 * ( c238 * -3 * c745 * c238 + c517 * c519)  + c519 * c518 + c237 * 0.2 * c730) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c746 + c747 + c538 * c261 + c98 * ( c537 + c537 + c537 + c55 * ( ( c748 + c749 + c528 * c253 + c77 * ( c750 + c751 + c526 * c246 + c61 * ( c752 + c753 + c523 * c244 + c57 * c754 + c753 + c752 + c525 * c242 + c56 * ( (  - 2 * c243)  / c343 - ( c611 * c524)  / c612) )  + c751 + c750 + c527 * c245 + c58 * 2 * ( 2 * c242 * c523 + c523 * c242 + c59 * c754) )  + c749 + c748 + c534 * c247 + c62 * 0.033774 * ( c706 + c705 + c704 + c533 * c167 + c73 * c755) )  / c79 - c643 + ( c756 + c757 + c535 * c255 + c91 * 4 * ( c443 * c523 + c242 * c711 + c523 * c443 + c185 * c754)  + c757 + c756 + c536 * c254 + c85 * ( c714 + c713 + c712 + c533 * c194 + c90 * c755) )  / c92)  + c742)  + c747 + c746 + c542 * c257 + c94 * -1.85 * ( c758 + c759 + c541 * c258 + c95 * (  - ( c449 * c540 + c259 * c715 + c540 * c449 + c199 * c760 / 2) )  + c759 + c758 + c539 * c260 + c97 * c760)  / 2 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = (rhoa >= eps ? (rhob >= eps ? c761 + c538 * c272 + c761 + c94 * -1.85 * ( c762 + c541 * c269 + c95 * (  - ( c259 * c716 + c540 * c462) )  + c762 + c539 * c271)  / 2 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.9305257363491 * ( c763 + c478 * c276 + c763 + c19 * ( c479 * c549 + c217 * 2.388 * c549 + c486 * c545 + c211 * 0.004 * ( c764 + c765 + c481 * c274 + c23 * c480 + c765 + c764 + c485 * c20 + c21 * (  - ( c483 * c547 + c215 * -2 * ( c215 * c766 + c482 * c547)  + c484 * c546 + c214 * 0.004 * c480) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c767 + c516 * c279 + c767 + c51 * -0.257 * 0.2 * ( c768 + c769 + c481 * c278 + c53 * c480 + c769 + c768 + c520 * c20 + c21 * (  - ( c518 * c552 + c238 * -2 * ( c238 * c770 + c517 * c552)  + c519 * c551 + c237 * 0.2 * c480) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c771 + c538 * c283 + c771 + c94 * -1.85 * ( c772 + c773 + c541 * c280 + c95 * (  - ( c449 * c556 + c259 * c717 + c540 * c467 + c199 * c774 / 2) )  + c773 + c772 + c539 * c282 + c97 * c774)  / 2 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = (rhoa >= eps ? (rhob >= eps ? c257 * c565 + c94 * -1.85 * ( c269 * c543 + c543 * c269 + c95 * (  - c259 * c721)  + c258 * c564)  / 2 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = (rhoa >= eps ? (rhob >= eps ? c257 * c567 + c94 * -1.85 * ( c269 * c557 + c543 * c280 + c95 * (  - ( c462 * c556 + c259 * c722) )  + c271 * c555 + c258 * c566)  / 2 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.9305257363491 * ( c210 * c570 + c19 * ( c545 * c549 + c217 * c775 + c549 * c545 + c211 * 0.004 * ( c274 * c212 + c213 * c568 + c212 * c274 + c20 * c548 + c548 * c20 + c21 * (  - ( c546 * c547 + c215 * c776 + c547 * c546) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c236 * c572 + c51 * -0.257 * 0.2 * ( c278 * c212 + c213 * c571 + c212 * c278 + c20 * c553 + c553 * c20 + c21 * (  - ( c551 * c552 + c238 * c777 + c552 * c551) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c257 * c574 + c94 * -1.85 * ( c280 * c557 + c557 * c280 + c95 * (  - ( c467 * c556 + c259 * c723 + c556 * c467) )  + c282 * c555 + c258 * c573 + c555 * c282)  / 2 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.9305257363491 * c7 * ( c452 * c560 + c264 * c718 + c560 * c452 + c108 * 0.004 * ( c778 + c778 + c559 * c9 + c10 * (  - c262 * c719) ) )  : 0.) + (rhoa >= eps ?  - c37 * -0.257 * 0.2 * ( c779 + c779 + c562 * c9 + c10 * (  - c266 * c720) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c94 * -1.85 * ( c780 + c564 * c269 + c95 * (  - c270 * c721)  + c780)  / 2 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = (rhoa >= eps ? (rhob >= eps ? c94 * -1.85 * ( c781 + c564 * c280 + c95 * (  - c270 * c722)  + c781)  / 2 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = (rhoa >= eps ? (rhob >= eps ? c94 * -1.85 * ( c280 * c566 + c566 * c280 + c95 * (  - c270 * c723)  + c269 * c573)  / 2 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.9305257363491 * c19 * ( c545 * c569 + c275 * c775 + c569 * c545 + c211 * 0.004 * ( c782 + c782 + c568 * c20 + c21 * (  - c273 * c776) ) )  : 0.) + (rhob >= eps ?  - c51 * -0.257 * 0.2 * ( c783 + c783 + c571 * c20 + c21 * (  - c277 * c777) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c94 * -1.85 * ( c784 + c573 * c280 + c95 * (  - c281 * c723)  + c784)  / 2 : 0.) : 0.);


            return result;
        }
    }
}

