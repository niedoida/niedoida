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
        XCFunctionalData b97_2_xc_functional(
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
            const double c3 = -8. / 3.;
            const double c4 = std::pow(rhoa, c3);
            const double c5 = gammaaa * c4;
            const double c6 = 0.004 * c5 + 1;
            const double c7 = std::pow(c6, -1);
            const double c8 = 0.004 * c5 * c7;
            const double c9 = horner(c8, 0.827642, 0.04784, 1.76125);
            const double c10 = std::pow(rhob, c1);
            const double c11 = std::pow(rhob, c3);
            const double c12 = gammabb * c11;
            const double c13 = 0.004 * c12 + 1;
            const double c14 = std::pow(c13, -1);
            const double c15 = 0.004 * c12 * c14;
            const double c16 = horner(c15, 0.827642, 0.04784, 1.76125);
            const double c17 = 4. * Pi * rhoa;
            const double c18 = 3. / c17;
            const double c19 = 1. / 3.;
            const double c20 = std::pow(c18, c19);
            const double c21 = 0.20548 * c20 + 1;
            const double c22 = std::sqrt(c20);
            const double c23 = std::sqrt(c18);
            const double c24 = 2. / 3.;
            const double c25 = 0.03109 * ( 14.1189 * c22 + 6.1977 * c20 + 3.3662 * c23 + 0.62517 * std::pow(c18, c24)) ;
            const double c26 = 1. / c25;
            const double c27 = std::log1p(c26);
            const double c28 = 0.03109 * c21 * c27;
            const double c29 = rhoa * c28;
            const double c30 = 0.2 * c5 + 1;
            const double c31 = std::pow(c30, -1);
            const double c32 = 0.2 * c5 * c31;
            const double c33 = horner(c32, 0.585808, -0.691682, 0.394796);
            const double c34 = 4. * Pi * rhob;
            const double c35 = 3. / c34;
            const double c36 = std::pow(c35, c19);
            const double c37 = 0.20548 * c36 + 1;
            const double c38 = std::sqrt(c36);
            const double c39 = std::sqrt(c35);
            const double c40 = 0.03109 * ( 14.1189 * c38 + 6.1977 * c36 + 3.3662 * c39 + 0.62517 * std::pow(c35, c24)) ;
            const double c41 = 1. / c40;
            const double c42 = std::log1p(c41);
            const double c43 = 0.03109 * c37 * c42;
            const double c44 = rhob * c43;
            const double c45 = 0.2 * c12 + 1;
            const double c46 = std::pow(c45, -1);
            const double c47 = 0.2 * c12 * c46;
            const double c48 = horner(c47, 0.585808, -0.691682, 0.394796);
            const double c49 = rhoa + rhob;
            const double c50 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c51 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c52 = c50 * c51;
            const double c53 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c54 = std::pow(c53, 2);
            const double c55 = c54 + 1;
            const double c56 = c52 * c55;
            const double c57 = 4. * Pi * c49;
            const double c58 = 3. / c57;
            const double c59 = std::pow(c58, c19);
            const double c60 = 0.11125 * c59 + 1;
            const double c61 = std::sqrt(c59);
            const double c62 = std::sqrt(c58);
            const double c63 = std::pow(c58, c24);
            const double c64 = 0.033774 * ( 10.357 * c61 + 3.6231 * c59 + 0.88026 * c62 + 0.49671 * c63) ;
            const double c65 = 1. / c64;
            const double c66 = std::log1p(c65);
            const double c67 = c60 * c66;
            const double c68 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c69 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c70 = std::pow(c68, c1) + std::pow(c69, c1) - 2.;
            const double c71 = 0.033774 * c67 * c70;
            const double c72 = std::pow(2., c19) - 1.;
            const double c73 = 3.419842 * c72;
            const double c74 = 0.21370 * c59 + 1;
            const double c75 = 0.062182 * ( 7.5957 * c61 + 3.5876 * c59 + 1.6382 * c62 + 0.49294 * c63) ;
            const double c76 = 1. / c75;
            const double c77 = std::log1p(c76);
            const double c78 = 0.062182 * c74 * c77;
            const double c79 = std::pow(c53, 4);
            const double c80 = 0.20548 * c59 + 1;
            const double c81 = 0.03109 * ( 14.1189 * c61 + 6.1977 * c59 + 3.3662 * c62 + 0.62517 * c63) ;
            const double c82 = 1. / c81;
            const double c83 = std::log1p(c82);
            const double c84 = c78 - 0.03109 * c80 * c83;
            const double c85 = c84 * c70;
            const double c86 = 2. * c72;
            const double c87 = ( c56 * c71)  / c73 - c78 + ( c79 * c85)  / c86;
            const double c88 = c49 * c87 + c29 + c44;
            const double c89 = 0.006 * ( c5 + c12) ;
            const double c90 = c89 / 2 + 1;
            const double c91 = std::pow(c90, -1);
            const double c92 = ( c91 * c89)  / 2;
            const double c93 = horner(c92, 0.999849, 1.40626, -7.4406);
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c9 : 0.) + (rhob >= eps ? -0.9305257363491 * c10 * c16 : 0.) + (rhoa >= eps ?  - c29 * c33 : 0.) + (rhob >= eps ?  - c44 * c48 : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c93 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c94 = c1 - 1;
            const double c95 = c1 * std::pow(rhoa, c94);
            const double c96 = horner(c8, 0.04784, 3.5225);
            const double c97 = c3 - 1;
            const double c98 = c3 * std::pow(rhoa, c97);
            const double c99 = gammaaa * c98;
            const double c100 = std::pow(c6, -2);
            const double c101 = 0.004 * c99;
            const double c102 =  - c100 * c101;
            const double c103 = 0.004 * ( c7 * c99 + c5 * c102) ;
            const double c104 = c96 * c103;
            const double c105 = c19 - 1;
            const double c106 = c19 * std::pow(c18, c105);
            const double c107 = 4. * Pi;
            const double c108 = -3. * c107;
            const double c109 = std::pow(c17, 2);
            const double c110 = c108 / c109;
            const double c111 = c106 * c110;
            const double c112 = 0.20548 * c111;
            const double c113 = 2 * c22;
            const double c114 = c111 / c113;
            const double c115 = 2 * c23;
            const double c116 = c110 / c115;
            const double c117 = c24 - 1;
            const double c118 = c24 * std::pow(c18, c117);
            const double c119 = 0.03109 * ( 0.141189e2 * c114 + 6.1977 * c111 + 3.3662 * c116 + 0.62517 * c118 * c110) ;
            const double c120 =  - c119;
            const double c121 = std::pow(c25, 2);
            const double c122 = c120 / c121;
            const double c123 = c26 + 1;
            const double c124 = c122 / c123;
            const double c125 = 0.03109 * ( c27 * c112 + c21 * c124) ;
            const double c126 = c28 + rhoa * c125;
            const double c127 = horner(c32, -0.691682, 0.789592);
            const double c128 = std::pow(c30, -2);
            const double c129 = 0.2 * c99;
            const double c130 =  - c128 * c129;
            const double c131 = 0.2 * ( c31 * c99 + c5 * c130) ;
            const double c132 = c127 * c131;
            const double c133 = 2 * rhob;
            const double c134 = std::pow(c49, 2);
            const double c135 = c133 / c134;
            const double c136 = -2 * rhob;
            const double c137 = c136 / c134;
            const double c138 = c51 * c135 + c50 * c137;
            const double c139 = 2 * c53 * c135;
            const double c140 = c55 * c138 + c52 * c139;
            const double c141 = c19 * std::pow(c58, c105);
            const double c142 = std::pow(c57, 2);
            const double c143 = c108 / c142;
            const double c144 = c141 * c143;
            const double c145 = 0.11125 * c144;
            const double c146 = 2 * c61;
            const double c147 = c144 / c146;
            const double c148 = 2 * c62;
            const double c149 = c143 / c148;
            const double c150 = c24 * std::pow(c58, c117);
            const double c151 = c150 * c143;
            const double c152 = 0.033774 * ( 10.357 * c147 + 3.6231 * c144 + 0.88026 * c149 + 0.49671 * c151) ;
            const double c153 =  - c152;
            const double c154 = std::pow(c64, 2);
            const double c155 = c153 / c154;
            const double c156 = c65 + 1;
            const double c157 = c155 / c156;
            const double c158 = c66 * c145 + c60 * c157;
            const double c159 = c70 * c158;
            const double c160 = c1 * std::pow(c68, c94);
            const double c161 = 1.9999999999999998 * rhob;
            const double c162 = c161 / c134;
            const double c163 = c1 * std::pow(c69, c94);
            const double c164 = -1.9999999999999998 * rhob;
            const double c165 = c164 / c134;
            const double c166 = c160 * c162 + c163 * c165;
            const double c167 = 0.033774 * ( c159 + c67 * c166) ;
            const double c168 = 0.2137 * c144;
            const double c169 = 0.062182 * ( 7.5957 * c147 + 3.5876 * c144 + 1.6382 * c149 + 0.49294 * c151) ;
            const double c170 =  - c169;
            const double c171 = std::pow(c75, 2);
            const double c172 = c170 / c171;
            const double c173 = c76 + 1;
            const double c174 = c172 / c173;
            const double c175 = 0.062182 * ( c77 * c168 + c74 * c174) ;
            const double c176 = std::pow(c53, 3);
            const double c177 = 4 * c176 * c135;
            const double c178 = 0.20548 * c144;
            const double c179 = 0.03109 * ( 0.141189e2 * c147 + 6.1977 * c144 + 3.3662 * c149 + 0.62517 * c151) ;
            const double c180 =  - c179;
            const double c181 = std::pow(c81, 2);
            const double c182 = c180 / c181;
            const double c183 = c82 + 1;
            const double c184 = c182 / c183;
            const double c185 = c175 - 0.03109 * ( c83 * c178 + c80 * c184) ;
            const double c186 = c70 * c185;
            const double c187 = c186 + c84 * c166;
            const double c188 = ( c71 * c140 + c56 * c167)  / c73 - c175 + ( c85 * c177 + c79 * c187)  / c86;
            const double c189 = c87 + c49 * c188 + c126;
            const double c190 = horner(c92, 1.40626, -0.148812e2);
            const double c191 = std::pow(c90, -2);
            const double c192 = 0.006 * c99;
            const double c193 = c192 / 2;
            const double c194 =  - c191 * c193;
            const double c195 = ( c89 * c194 + c91 * c192)  / 2;
            const double c196 = c190 * c195;
            const double c197 = c1 * std::pow(rhob, c94);
            const double c198 = horner(c15, 0.04784, 3.5225);
            const double c199 = c3 * std::pow(rhob, c97);
            const double c200 = gammabb * c199;
            const double c201 = std::pow(c13, -2);
            const double c202 = 0.004 * c200;
            const double c203 =  - c201 * c202;
            const double c204 = 0.004 * ( c14 * c200 + c12 * c203) ;
            const double c205 = c198 * c204;
            const double c206 = c19 * std::pow(c35, c105);
            const double c207 = std::pow(c34, 2);
            const double c208 = c108 / c207;
            const double c209 = c206 * c208;
            const double c210 = 0.20548 * c209;
            const double c211 = 2 * c38;
            const double c212 = c209 / c211;
            const double c213 = 2 * c39;
            const double c214 = c208 / c213;
            const double c215 = c24 * std::pow(c35, c117);
            const double c216 = 0.03109 * ( 0.141189e2 * c212 + 6.1977 * c209 + 3.3662 * c214 + 0.62517 * c215 * c208) ;
            const double c217 =  - c216;
            const double c218 = std::pow(c40, 2);
            const double c219 = c217 / c218;
            const double c220 = c41 + 1;
            const double c221 = c219 / c220;
            const double c222 = 0.03109 * ( c42 * c210 + c37 * c221) ;
            const double c223 = c43 + rhob * c222;
            const double c224 = horner(c47, -0.691682, 0.789592);
            const double c225 = std::pow(c45, -2);
            const double c226 = 0.2 * c200;
            const double c227 =  - c225 * c226;
            const double c228 = 0.2 * ( c46 * c200 + c12 * c227) ;
            const double c229 = c224 * c228;
            const double c230 = -2 * rhoa;
            const double c231 = c230 / c134;
            const double c232 = 2 * rhoa;
            const double c233 = c232 / c134;
            const double c234 = c51 * c231 + c50 * c233;
            const double c235 = 2 * c53 * c231;
            const double c236 = c55 * c234 + c52 * c235;
            const double c237 = -1.9999999999999998 * rhoa;
            const double c238 = c237 / c134;
            const double c239 = 1.9999999999999998 * rhoa;
            const double c240 = c239 / c134;
            const double c241 = c160 * c238 + c163 * c240;
            const double c242 = 0.033774 * ( c159 + c67 * c241) ;
            const double c243 = 4 * c176 * c231;
            const double c244 = c186 + c84 * c241;
            const double c245 = ( c71 * c236 + c56 * c242)  / c73 - c175 + ( c85 * c243 + c79 * c244)  / c86;
            const double c246 = c87 + c49 * c245 + c223;
            const double c247 = 0.006 * c200;
            const double c248 = c247 / 2;
            const double c249 =  - c191 * c248;
            const double c250 = ( c89 * c249 + c91 * c247)  / 2;
            const double c251 = c190 * c250;
            const double c252 = 0.004 * c4;
            const double c253 =  - c100 * c252;
            const double c254 = 0.004 * ( c7 * c4 + c5 * c253) ;
            const double c255 = c96 * c254;
            const double c256 = 0.2 * c4;
            const double c257 =  - c128 * c256;
            const double c258 = 0.2 * ( c31 * c4 + c5 * c257) ;
            const double c259 = c127 * c258;
            const double c260 = 0.006 * c4;
            const double c261 = c260 / 2;
            const double c262 =  - c191 * c261;
            const double c263 = ( c89 * c262 + c91 * c260)  / 2;
            const double c264 = c190 * c263;
            const double c265 = 0.004 * c11;
            const double c266 =  - c201 * c265;
            const double c267 = 0.004 * ( c14 * c11 + c12 * c266) ;
            const double c268 = c198 * c267;
            const double c269 = 0.2 * c11;
            const double c270 =  - c225 * c269;
            const double c271 = 0.2 * ( c46 * c11 + c12 * c270) ;
            const double c272 = c224 * c271;
            const double c273 = 0.006 * c11;
            const double c274 = c273 / 2;
            const double c275 =  - c191 * c274;
            const double c276 = ( c89 * c275 + c91 * c273)  / 2;
            const double c277 = c190 * c276;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c9 * c95 + c2 * c104)  : 0.) + (rhoa >= eps ?  - ( c33 * c126 + c29 * c132)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c93 * c189 + c88 * c196 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c16 * c197 + c10 * c205)  : 0.) + (rhob >= eps ?  - ( c48 * c223 + c44 * c229)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c93 * c246 + c88 * c251 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c255 : 0.) + (rhoa >= eps ?  - c29 * c259 : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c264 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c10 * c268 : 0.) + (rhob >= eps ?  - c44 * c272 : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c277 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c278 = c94 - 1;
            const double c279 = c1 * c94 * std::pow(rhoa, c278);
            const double c280 = 3.5225 * c103;
            const double c281 = c97 - 1;
            const double c282 = c3 * c97 * std::pow(rhoa, c281);
            const double c283 = gammaaa * c282;
            const double c284 = std::pow(c6, -3);
            const double c285 = -2 * c284 * c101;
            const double c286 = 0.004 * c283;
            const double c287 =  - ( c101 * c285 + c100 * c286) ;
            const double c288 = 0.004 * ( c99 * c102 + c7 * c283 + c102 * c99 + c5 * c287) ;
            const double c289 = c103 * c280 + c96 * c288;
            const double c290 = c105 - 1;
            const double c291 = c105 * std::pow(c18, c290);
            const double c292 = c19 * c291 * c110;
            const double c293 = 2 * c17 * c107;
            const double c294 =  - c293 * c108;
            const double c295 = std::pow(c109, 2);
            const double c296 = c294 / c295;
            const double c297 = c110 * c292 + c106 * c296;
            const double c298 = 0.20548 * c297;
            const double c299 = 2 * c114;
            const double c300 = c299 * c111;
            const double c301 = std::pow(c113, 2);
            const double c302 = c297 / c113 - c300 / c301;
            const double c303 = 2 * c116;
            const double c304 = c303 * c110;
            const double c305 = std::pow(c115, 2);
            const double c306 = c296 / c115 - c304 / c305;
            const double c307 = c117 - 1;
            const double c308 = c117 * std::pow(c18, c307);
            const double c309 = c24 * c308 * c110;
            const double c310 = 0.03109 * ( 0.141189e2 * c302 + 6.1977 * c297 + 3.3662 * c306 + 0.62517 * ( c110 * c309 + c118 * c296) ) ;
            const double c311 =  - c310;
            const double c312 = 2 * c25 * c119;
            const double c313 = c312 * c120;
            const double c314 = std::pow(c121, 2);
            const double c315 = c311 / c121 - c313 / c314;
            const double c316 = std::pow(c122, 2);
            const double c317 = std::pow(c123, 2);
            const double c318 = c315 / c123 - c316 / c317;
            const double c319 = 0.03109 * ( c112 * c124 + c27 * c298 + c124 * c112 + c21 * c318) ;
            const double c320 = c125 + c125 + rhoa * c319;
            const double c321 = 0.789592 * c131;
            const double c322 = std::pow(c30, -3);
            const double c323 = -2 * c322 * c129;
            const double c324 = 0.2 * c283;
            const double c325 =  - ( c129 * c323 + c128 * c324) ;
            const double c326 = 0.2 * ( c99 * c130 + c31 * c283 + c130 * c99 + c5 * c325) ;
            const double c327 = c131 * c321 + c127 * c326;
            const double c328 = 2 * c49;
            const double c329 = c328 * c133;
            const double c330 =  - c329;
            const double c331 = std::pow(c134, 2);
            const double c332 = c330 / c331;
            const double c333 = c328 * c136;
            const double c334 =  - c333;
            const double c335 = c334 / c331;
            const double c336 = c135 * c137 + c51 * c332 + c137 * c135 + c50 * c335;
            const double c337 = 2 * ( std::pow(c135, 2) + c53 * c332) ;
            const double c338 = c138 * c139 + c55 * c336 + c139 * c138 + c52 * c337;
            const double c339 = c105 * std::pow(c58, c290);
            const double c340 = c19 * c339 * c143;
            const double c341 = 2 * c57 * c107;
            const double c342 =  - c341 * c108;
            const double c343 = std::pow(c142, 2);
            const double c344 = c342 / c343;
            const double c345 = c143 * c340 + c141 * c344;
            const double c346 = 0.11125 * c345;
            const double c347 = 2 * c147;
            const double c348 = c347 * c144;
            const double c349 = std::pow(c146, 2);
            const double c350 = c345 / c146 - c348 / c349;
            const double c351 = 2 * c149;
            const double c352 = c351 * c143;
            const double c353 = std::pow(c148, 2);
            const double c354 = c344 / c148 - c352 / c353;
            const double c355 = c117 * std::pow(c58, c307);
            const double c356 = c24 * c355 * c143;
            const double c357 = c143 * c356 + c150 * c344;
            const double c358 = 0.033774 * ( 10.357 * c350 + 3.6231 * c345 + 0.88026 * c354 + 0.49671 * c357) ;
            const double c359 =  - c358;
            const double c360 = 2 * c64 * c152;
            const double c361 = c360 * c153;
            const double c362 = std::pow(c154, 2);
            const double c363 = c359 / c154 - c361 / c362;
            const double c364 = std::pow(c155, 2);
            const double c365 = std::pow(c156, 2);
            const double c366 = c363 / c156 - c364 / c365;
            const double c367 = c145 * c157 + c66 * c346 + c157 * c145 + c60 * c366;
            const double c368 = c70 * c367;
            const double c369 = c166 * c158;
            const double c370 = c94 * std::pow(c68, c278);
            const double c371 = c1 * c370 * c162;
            const double c372 = c328 * c161;
            const double c373 =  - c372;
            const double c374 = c373 / c331;
            const double c375 = c94 * std::pow(c69, c278);
            const double c376 = c1 * c375 * c165;
            const double c377 = c328 * c164;
            const double c378 =  - c377;
            const double c379 = c378 / c331;
            const double c380 = c162 * c371 + c160 * c374 + c165 * c376 + c163 * c379;
            const double c381 = 0.033774 * ( c158 * c166 + c368 + c369 + c67 * c380) ;
            const double c382 = 0.2137 * c345;
            const double c383 = 0.062182 * ( 7.5957 * c350 + 3.5876 * c345 + 1.6382 * c354 + 0.49294 * c357) ;
            const double c384 =  - c383;
            const double c385 = 2 * c75 * c169;
            const double c386 = c385 * c170;
            const double c387 = std::pow(c171, 2);
            const double c388 = c384 / c171 - c386 / c387;
            const double c389 = std::pow(c172, 2);
            const double c390 = std::pow(c173, 2);
            const double c391 = c388 / c173 - c389 / c390;
            const double c392 = 0.062182 * ( c168 * c174 + c77 * c382 + c174 * c168 + c74 * c391) ;
            const double c393 = 3 * c54 * c135;
            const double c394 = 4 * ( c135 * c393 + c176 * c332) ;
            const double c395 = 0.20548 * c345;
            const double c396 = 0.03109 * ( 0.141189e2 * c350 + 6.1977 * c345 + 3.3662 * c354 + 0.62517 * c357) ;
            const double c397 =  - c396;
            const double c398 = 2 * c81 * c179;
            const double c399 = c398 * c180;
            const double c400 = std::pow(c181, 2);
            const double c401 = c397 / c181 - c399 / c400;
            const double c402 = std::pow(c182, 2);
            const double c403 = std::pow(c183, 2);
            const double c404 = c401 / c183 - c402 / c403;
            const double c405 = c392 - 0.03109 * ( c178 * c184 + c83 * c395 + c184 * c178 + c80 * c404) ;
            const double c406 = c70 * c405;
            const double c407 = c166 * c185;
            const double c408 = c185 * c166 + c406 + c407 + c84 * c380;
            const double c409 = ( c140 * c167 + c71 * c338 + c167 * c140 + c56 * c381)  / c73 - c392 + ( c177 * c187 + c85 * c394 + c187 * c177 + c79 * c408)  / c86;
            const double c410 = c188 + c188 + c49 * c409 + c320;
            const double c411 = -0.148812e2 * c195;
            const double c412 = std::pow(c90, -3);
            const double c413 = -2 * c412 * c193;
            const double c414 = 0.006 * c283;
            const double c415 = c414 / 2;
            const double c416 =  - ( c193 * c413 + c191 * c415) ;
            const double c417 = ( c194 * c192 + c89 * c416 + c192 * c194 + c91 * c414)  / 2;
            const double c418 = c195 * c411 + c190 * c417;
            const double c419 = 2 / c134;
            const double c420 = c419 - c329 / c331;
            const double c421 =  - ( c419 + c333 / c331) ;
            const double c422 = c135 * c233 + c51 * c420 + c137 * c231 + c50 * c421;
            const double c423 = 2 * ( c135 * c231 + c53 * c420) ;
            const double c424 = c138 * c235 + c55 * c422 + c139 * c234 + c52 * c423;
            const double c425 = c158 * c241 + c368;
            const double c426 = c1 * c370 * c238;
            const double c427 = 1.9999999999999998 / c134;
            const double c428 = c427 - c372 / c331;
            const double c429 = c1 * c375 * c240;
            const double c430 =  - ( c427 + c377 / c331) ;
            const double c431 = c162 * c426 + c160 * c428 + c165 * c429 + c163 * c430;
            const double c432 = 0.033774 * ( c425 + c369 + c67 * c431) ;
            const double c433 = 3 * c54 * c231;
            const double c434 = 4 * ( c135 * c433 + c176 * c420) ;
            const double c435 = c185 * c241 + c406;
            const double c436 = c435 + c407 + c84 * c431;
            const double c437 = ( c140 * c242 + c71 * c424 + c167 * c236 + c56 * c432)  / c73 - c392 + ( c177 * c244 + c85 * c434 + c187 * c243 + c79 * c436)  / c86;
            const double c438 = c245 + c188 + c49 * c437;
            const double c439 = -0.148812e2 * c250;
            const double c440 = -2 * c412 * c248;
            const double c441 =  - c193 * c440;
            const double c442 = ( c194 * c247 + c89 * c441 + c192 * c249)  / 2;
            const double c443 = c195 * c439 + c190 * c442;
            const double c444 = 3.5225 * c254;
            const double c445 = -2 * c284 * c252;
            const double c446 = 0.004 * c98;
            const double c447 =  - ( c101 * c445 + c100 * c446) ;
            const double c448 = 0.004 * ( c99 * c253 + c7 * c98 + c102 * c4 + c5 * c447) ;
            const double c449 = c103 * c444 + c96 * c448;
            const double c450 = 0.789592 * c258;
            const double c451 = -2 * c322 * c256;
            const double c452 = 0.2 * c98;
            const double c453 =  - ( c129 * c451 + c128 * c452) ;
            const double c454 = 0.2 * ( c99 * c257 + c31 * c98 + c130 * c4 + c5 * c453) ;
            const double c455 = c131 * c450 + c127 * c454;
            const double c456 = -0.148812e2 * c263;
            const double c457 = -2 * c412 * c261;
            const double c458 = 0.006 * c98;
            const double c459 = c458 / 2;
            const double c460 =  - ( c193 * c457 + c191 * c459) ;
            const double c461 = ( c194 * c260 + c89 * c460 + c192 * c262 + c91 * c458)  / 2;
            const double c462 = c195 * c456 + c190 * c461;
            const double c463 = -0.148812e2 * c276;
            const double c464 = -2 * c412 * c274;
            const double c465 =  - c193 * c464;
            const double c466 = ( c194 * c273 + c89 * c465 + c192 * c275)  / 2;
            const double c467 = c195 * c463 + c190 * c466;
            const double c468 = c1 * c94 * std::pow(rhob, c278);
            const double c469 = 3.5225 * c204;
            const double c470 = c3 * c97 * std::pow(rhob, c281);
            const double c471 = gammabb * c470;
            const double c472 = std::pow(c13, -3);
            const double c473 = -2 * c472 * c202;
            const double c474 = 0.004 * c471;
            const double c475 =  - ( c202 * c473 + c201 * c474) ;
            const double c476 = 0.004 * ( c200 * c203 + c14 * c471 + c203 * c200 + c12 * c475) ;
            const double c477 = c204 * c469 + c198 * c476;
            const double c478 = c105 * std::pow(c35, c290);
            const double c479 = c19 * c478 * c208;
            const double c480 = 2 * c34 * c107;
            const double c481 =  - c480 * c108;
            const double c482 = std::pow(c207, 2);
            const double c483 = c481 / c482;
            const double c484 = c208 * c479 + c206 * c483;
            const double c485 = 0.20548 * c484;
            const double c486 = 2 * c212;
            const double c487 = c486 * c209;
            const double c488 = std::pow(c211, 2);
            const double c489 = c484 / c211 - c487 / c488;
            const double c490 = 2 * c214;
            const double c491 = c490 * c208;
            const double c492 = std::pow(c213, 2);
            const double c493 = c483 / c213 - c491 / c492;
            const double c494 = c117 * std::pow(c35, c307);
            const double c495 = c24 * c494 * c208;
            const double c496 = 0.03109 * ( 0.141189e2 * c489 + 6.1977 * c484 + 3.3662 * c493 + 0.62517 * ( c208 * c495 + c215 * c483) ) ;
            const double c497 =  - c496;
            const double c498 = 2 * c40 * c216;
            const double c499 = c498 * c217;
            const double c500 = std::pow(c218, 2);
            const double c501 = c497 / c218 - c499 / c500;
            const double c502 = std::pow(c219, 2);
            const double c503 = std::pow(c220, 2);
            const double c504 = c501 / c220 - c502 / c503;
            const double c505 = 0.03109 * ( c210 * c221 + c42 * c485 + c221 * c210 + c37 * c504) ;
            const double c506 = c222 + c222 + rhob * c505;
            const double c507 = 0.789592 * c228;
            const double c508 = std::pow(c45, -3);
            const double c509 = -2 * c508 * c226;
            const double c510 = 0.2 * c471;
            const double c511 =  - ( c226 * c509 + c225 * c510) ;
            const double c512 = 0.2 * ( c200 * c227 + c46 * c471 + c227 * c200 + c12 * c511) ;
            const double c513 = c228 * c507 + c224 * c512;
            const double c514 =  - c328 * c230;
            const double c515 = c514 / c331;
            const double c516 =  - c328 * c232;
            const double c517 = c516 / c331;
            const double c518 = c231 * c233 + c51 * c515 + c233 * c231 + c50 * c517;
            const double c519 = 2 * ( std::pow(c231, 2) + c53 * c515) ;
            const double c520 = c234 * c235 + c55 * c518 + c235 * c234 + c52 * c519;
            const double c521 =  - c328 * c237;
            const double c522 = c521 / c331;
            const double c523 =  - c328 * c239;
            const double c524 = c523 / c331;
            const double c525 = c238 * c426 + c160 * c522 + c240 * c429 + c163 * c524;
            const double c526 = 0.033774 * ( c425 + c241 * c158 + c67 * c525) ;
            const double c527 = 4 * ( c231 * c433 + c176 * c515) ;
            const double c528 = c435 + c241 * c185 + c84 * c525;
            const double c529 = ( c236 * c242 + c71 * c520 + c242 * c236 + c56 * c526)  / c73 - c392 + ( c243 * c244 + c85 * c527 + c244 * c243 + c79 * c528)  / c86;
            const double c530 = c245 + c245 + c49 * c529 + c506;
            const double c531 = 0.006 * c471;
            const double c532 = c531 / 2;
            const double c533 =  - ( c248 * c440 + c191 * c532) ;
            const double c534 = ( c249 * c247 + c89 * c533 + c247 * c249 + c91 * c531)  / 2;
            const double c535 = c250 * c439 + c190 * c534;
            const double c536 =  - c248 * c457;
            const double c537 = ( c249 * c260 + c89 * c536 + c247 * c262)  / 2;
            const double c538 = c250 * c456 + c190 * c537;
            const double c539 = 3.5225 * c267;
            const double c540 = -2 * c472 * c265;
            const double c541 = 0.004 * c199;
            const double c542 =  - ( c202 * c540 + c201 * c541) ;
            const double c543 = 0.004 * ( c200 * c266 + c14 * c199 + c203 * c11 + c12 * c542) ;
            const double c544 = c204 * c539 + c198 * c543;
            const double c545 = 0.789592 * c271;
            const double c546 = -2 * c508 * c269;
            const double c547 = 0.2 * c199;
            const double c548 =  - ( c226 * c546 + c225 * c547) ;
            const double c549 = 0.2 * ( c200 * c270 + c46 * c199 + c227 * c11 + c12 * c548) ;
            const double c550 = c228 * c545 + c224 * c549;
            const double c551 = 0.006 * c199;
            const double c552 = c551 / 2;
            const double c553 =  - ( c248 * c464 + c191 * c552) ;
            const double c554 = ( c249 * c273 + c89 * c553 + c247 * c275 + c91 * c551)  / 2;
            const double c555 = c250 * c463 + c190 * c554;
            const double c556 =  - c252 * c445;
            const double c557 = 0.004 * ( c4 * c253 + c253 * c4 + c5 * c556) ;
            const double c558 = c254 * c444 + c96 * c557;
            const double c559 =  - c256 * c451;
            const double c560 = 0.2 * ( c4 * c257 + c257 * c4 + c5 * c559) ;
            const double c561 = c258 * c450 + c127 * c560;
            const double c562 =  - c261 * c457;
            const double c563 = ( c262 * c260 + c89 * c562 + c260 * c262)  / 2;
            const double c564 = c263 * c456 + c190 * c563;
            const double c565 =  - c261 * c464;
            const double c566 = ( c262 * c273 + c89 * c565 + c260 * c275)  / 2;
            const double c567 = c263 * c463 + c190 * c566;
            const double c568 =  - c265 * c540;
            const double c569 = 0.004 * ( c11 * c266 + c266 * c11 + c12 * c568) ;
            const double c570 = c267 * c539 + c198 * c569;
            const double c571 =  - c269 * c546;
            const double c572 = 0.2 * ( c11 * c270 + c270 * c11 + c12 * c571) ;
            const double c573 = c271 * c545 + c224 * c572;
            const double c574 =  - c274 * c464;
            const double c575 = ( c275 * c273 + c89 * c574 + c273 * c275)  / 2;
            const double c576 = c276 * c463 + c190 * c575;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c95 * c104 + c9 * c279 + c104 * c95 + c2 * c289)  : 0.) + (rhoa >= eps ?  - ( c126 * c132 + c33 * c320 + c132 * c126 + c29 * c327)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c189 * c196 + c93 * c410 + c196 * c189 + c88 * c418 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c189 * c251 + c93 * c438 + c196 * c246 + c88 * c443 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c95 * c255 + c2 * c449)  : 0.) + (rhoa >= eps ?  - ( c126 * c259 + c29 * c455)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c189 * c264 + c88 * c462 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c189 * c277 + c88 * c467 : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c197 * c205 + c16 * c468 + c205 * c197 + c10 * c477)  : 0.) + (rhob >= eps ?  - ( c223 * c229 + c48 * c506 + c229 * c223 + c44 * c513)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c246 * c251 + c93 * c530 + c251 * c246 + c88 * c535 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c246 * c264 + c88 * c538 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c197 * c268 + c10 * c544)  : 0.) + (rhob >= eps ?  - ( c223 * c272 + c44 * c550)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c246 * c277 + c88 * c555 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * c558 : 0.) + (rhoa >= eps ?  - c29 * c561 : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c564 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c88 * c567 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c10 * c570 : 0.) + (rhob >= eps ?  - c44 * c573 : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c576 : 0.) : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c577 = c104 * c279;
            const double c578 = c95 * c289;
            const double c579 = c278 - 1;
            const double c580 = c102 * c283;
            const double c581 = c99 * c287;
            const double c582 = c281 - 1;
            const double c583 = gammaaa * c3 * c97 * c281 * std::pow(rhoa, c582);
            const double c584 = std::pow(c6, -4);
            const double c585 = c132 * c320;
            const double c586 = c126 * c327;
            const double c587 = c124 * c298;
            const double c588 = c112 * c318;
            const double c589 = c290 - 1;
            const double c590 =  - c108 * 2 * std::pow(c107, 2);
            const double c591 = c590 / c295 - ( 2 * c109 * c293 * c294)  / std::pow(c295, 2);
            const double c592 = c292 * c296 + c110 * c19 * ( c110 * c105 * c290 * std::pow(c18, c589) * c110 + c291 * c296)  + c296 * c292 + c106 * c591;
            const double c593 = c299 * c297;
            const double c594 = c303 * c296;
            const double c595 = c307 - 1;
            const double c596 = c312 * c311;
            const double c597 = c122 * c315;
            const double c598 = c319 + c319 + c319 + rhoa * 0.03109 * ( c587 + c588 + c298 * c124 + c27 * 0.20548 * c592 + c588 + c587 + c318 * c112 + c21 * ( ( (  - 0.03109 * ( 0.141189e2 * ( c592 / c113 - c593 / c301 - ( ( c111 * 2 * c302 + c593)  / c301 - ( 2 * c113 * c299 * c300)  / std::pow(c301, 2)) )  + 6.1977 * c592 + 3.3662 * ( c591 / c115 - c594 / c305 - ( ( c110 * 2 * c306 + c594)  / c305 - ( 2 * c115 * c303 * c304)  / std::pow(c305, 2)) )  + 0.62517 * ( c309 * c296 + c110 * c24 * ( c110 * c117 * c307 * std::pow(c18, c595) * c110 + c308 * c296)  + c296 * c309 + c118 * c591) ) )  / c121 - c596 / c314 - ( ( c120 * 2 * ( std::pow(c119, 2) + c25 * c310)  + c596)  / c314 - ( 2 * c121 * c312 * c313)  / std::pow(c314, 2)) )  / c123 - c597 / c317 - ( ( 2 * c597)  / c317 - ( 2 * c123 * c122 * c316)  / std::pow(c317, 2)) ) ) ;
            const double c599 = c130 * c283;
            const double c600 = c99 * c325;
            const double c601 = std::pow(c30, -4);
            const double c602 = c196 * c410;
            const double c603 = c189 * c418;
            const double c604 = c167 * c338;
            const double c605 = c140 * c381;
            const double c606 = c139 * c336;
            const double c607 = c138 * c337;
            const double c608 = c137 * c332;
            const double c609 = c135 * c335;
            const double c610 = 2 * c133;
            const double c611 = 2 * c134 * c328;
            const double c612 = std::pow(c331, 2);
            const double c613 = ( c611 * c330)  / c612;
            const double c614 = (  - c610)  / c331 - c613;
            const double c615 = 2 * c136;
            const double c616 = ( c611 * c334)  / c612;
            const double c617 = c166 * c367;
            const double c618 = c158 * c380;
            const double c619 = c157 * c346;
            const double c620 = c145 * c366;
            const double c621 = c590 / c343 - ( 2 * c142 * c341 * c342)  / std::pow(c343, 2);
            const double c622 = c340 * c344 + c143 * c19 * ( c143 * c105 * c290 * std::pow(c58, c589) * c143 + c339 * c344)  + c344 * c340 + c141 * c621;
            const double c623 = c347 * c345;
            const double c624 = c622 / c146 - c623 / c349 - ( ( c144 * 2 * c350 + c623)  / c349 - ( 2 * c146 * c347 * c348)  / std::pow(c349, 2)) ;
            const double c625 = c351 * c344;
            const double c626 = c621 / c148 - c625 / c353 - ( ( c143 * 2 * c354 + c625)  / c353 - ( 2 * c148 * c351 * c352)  / std::pow(c353, 2)) ;
            const double c627 = c356 * c344 + c143 * c24 * ( c143 * c117 * c307 * std::pow(c58, c595) * c143 + c355 * c344)  + c344 * c356 + c150 * c621;
            const double c628 = c360 * c359;
            const double c629 = c155 * c363;
            const double c630 = c70 * ( c619 + c620 + c346 * c157 + c66 * 0.11125 * c622 + c620 + c619 + c366 * c145 + c60 * ( ( (  - 0.033774 * ( 10.357 * c624 + 3.6231 * c622 + 0.88026 * c626 + 0.49671 * c627) )  / c154 - c628 / c362 - ( ( c153 * 2 * ( std::pow(c152, 2) + c64 * c358)  + c628)  / c362 - ( 2 * c154 * c360 * c361)  / std::pow(c362, 2)) )  / c156 - c629 / c365 - ( ( 2 * c629)  / c365 - ( 2 * c156 * c155 * c364)  / std::pow(c365, 2)) ) ) ;
            const double c631 = c380 * c158;
            const double c632 = c278 * std::pow(c68, c579);
            const double c633 = 2 * c161;
            const double c634 = ( c611 * c373)  / c612;
            const double c635 = c278 * std::pow(c69, c579);
            const double c636 = 2 * c164;
            const double c637 = ( c611 * c378)  / c612;
            const double c638 = c371 * c374 + c162 * c1 * ( c162 * c94 * c632 * c162 + c370 * c374)  + c374 * c371 + c160 * ( (  - c633)  / c331 - c634)  + c376 * c379 + c165 * c1 * ( c165 * c94 * c635 * c165 + c375 * c379)  + c379 * c376 + c163 * ( (  - c636)  / c331 - c637) ;
            const double c639 = c174 * c382;
            const double c640 = c168 * c391;
            const double c641 = c385 * c384;
            const double c642 = c172 * c388;
            const double c643 = 0.062182 * ( c639 + c640 + c382 * c174 + c77 * 0.2137 * c622 + c640 + c639 + c391 * c168 + c74 * ( ( (  - 0.062182 * ( 7.5957 * c624 + 3.5876 * c622 + 1.6382 * c626 + 0.49294 * c627) )  / c171 - c641 / c387 - ( ( c170 * 2 * ( std::pow(c169, 2) + c75 * c383)  + c641)  / c387 - ( 2 * c171 * c385 * c386)  / std::pow(c387, 2)) )  / c173 - c642 / c390 - ( ( 2 * c642)  / c390 - ( 2 * c173 * c172 * c389)  / std::pow(c390, 2)) ) ) ;
            const double c644 = c187 * c394;
            const double c645 = c177 * c408;
            const double c646 = c166 * c405;
            const double c647 = c185 * c380;
            const double c648 = c184 * c395;
            const double c649 = c178 * c404;
            const double c650 = c398 * c397;
            const double c651 = c182 * c401;
            const double c652 = c70 * ( c643 - 0.03109 * ( c648 + c649 + c395 * c184 + c83 * 0.20548 * c622 + c649 + c648 + c404 * c178 + c80 * ( ( (  - 0.03109 * ( 0.141189e2 * c624 + 6.1977 * c622 + 3.3662 * c626 + 0.62517 * c627) )  / c181 - c650 / c400 - ( ( c180 * 2 * ( std::pow(c179, 2) + c81 * c396)  + c650)  / c400 - ( 2 * c181 * c398 * c399)  / std::pow(c400, 2)) )  / c183 - c651 / c403 - ( ( 2 * c651)  / c403 - ( 2 * c183 * c182 * c402)  / std::pow(c403, 2)) ) ) ) ;
            const double c653 = c380 * c185;
            const double c654 = c192 * c416;
            const double c655 = c194 * c414;
            const double c656 = std::pow(c90, -4);
            const double c657 = 0.006 * c583;
            const double c658 = c196 * c438;
            const double c659 = c189 * c443;
            const double c660 = c167 * c424;
            const double c661 = c140 * c432;
            const double c662 = c139 * c422;
            const double c663 = c138 * c423;
            const double c664 = c137 * c420;
            const double c665 = c135 * c421;
            const double c666 = 2 * c328;
            const double c667 = c610 + c666;
            const double c668 = (  - c667)  / c331 - c613;
            const double c669 = c615 - c666;
            const double c670 = c158 * c431;
            const double c671 = c367 * c241 + c630;
            const double c672 = c670 + c617;
            const double c673 = c94 * c632 * c238;
            const double c674 = 1.9999999999999998 * c328;
            const double c675 = c633 + c674;
            const double c676 = c94 * c635 * c240;
            const double c677 = c636 - c674;
            const double c678 = c371 * c428 + c162 * c1 * ( c162 * c673 + c370 * c428)  + c374 * c426 + c160 * ( (  - c675)  / c331 - c634)  + c376 * c430 + c165 * c1 * ( c165 * c676 + c375 * c430)  + c379 * c429 + c163 * ( (  - c677)  / c331 - c637) ;
            const double c679 = c187 * c434;
            const double c680 = c177 * c436;
            const double c681 = c185 * c431;
            const double c682 = c405 * c241 + c652;
            const double c683 = c681 + c646;
            const double c684 = c192 * c441;
            const double c685 = -3 * c656 * c248;
            const double c686 = c95 * c449;
            const double c687 = c102 * c98;
            const double c688 = c99 * c447;
            const double c689 = -3 * c584 * c252;
            const double c690 = c126 * c455;
            const double c691 = c130 * c98;
            const double c692 = c99 * c453;
            const double c693 = -3 * c601 * c256;
            const double c694 = c189 * c462;
            const double c695 = c192 * c460;
            const double c696 = c194 * c458;
            const double c697 = -3 * c656 * c261;
            const double c698 = 0.006 * c282;
            const double c699 = c189 * c467;
            const double c700 = c192 * c465;
            const double c701 = -3 * c656 * c274;
            const double c702 = ( -2 * c328)  / c331;
            const double c703 = c702 - ( c667 / c331 - ( c611 * c329)  / c612) ;
            const double c704 = c241 * c367;
            const double c705 = c158 * c525;
            const double c706 = c704 + c705 + c671;
            const double c707 = c1 * ( c238 * c673 + c370 * c522) ;
            const double c708 = ( -1.9999999999999998 * c328)  / c331;
            const double c709 = c1 * ( c240 * c676 + c375 * c524) ;
            const double c710 = c426 * c428 + c162 * c707 + c428 * c426 + c160 * ( c708 - ( c675 / c331 - ( c611 * c372)  / c612) )  + c429 * c430 + c165 * c709 + c430 * c429 + c163 * (  - ( c708 + c677 / c331 - ( c611 * c377)  / c612) ) ;
            const double c711 = 3 * ( c231 * c235 + c54 * c515) ;
            const double c712 = c241 * c405;
            const double c713 = c185 * c525;
            const double c714 = c712 + c713 + c682;
            const double c715 = -0.148812e2 * c534;
            const double c716 = -2 * ( c248 * c685 + c412 * c532) ;
            const double c717 = -0.148812e2 * c537;
            const double c718 = -2 * c248 * c697;
            const double c719 = -0.148812e2 * c554;
            const double c720 = -2 * ( c248 * c701 + c412 * c552) ;
            const double c721 = 3.5225 * c557;
            const double c722 = -2 * c252 * c689;
            const double c723 = 0.789592 * c560;
            const double c724 = -2 * c256 * c693;
            const double c725 = -0.148812e2 * c563;
            const double c726 = -2 * c261 * c697;
            const double c727 = -0.148812e2 * c566;
            const double c728 = -2 * c261 * c701;
            const double c729 = -0.148812e2 * c575;
            const double c730 = -2 * c274 * c701;
            const double c731 = c205 * c468;
            const double c732 = c197 * c477;
            const double c733 = c203 * c471;
            const double c734 = c200 * c475;
            const double c735 = gammabb * c3 * c97 * c281 * std::pow(rhob, c582);
            const double c736 = std::pow(c13, -4);
            const double c737 = c229 * c506;
            const double c738 = c223 * c513;
            const double c739 = c221 * c485;
            const double c740 = c210 * c504;
            const double c741 = c590 / c482 - ( 2 * c207 * c480 * c481)  / std::pow(c482, 2);
            const double c742 = c479 * c483 + c208 * c19 * ( c208 * c105 * c290 * std::pow(c35, c589) * c208 + c478 * c483)  + c483 * c479 + c206 * c741;
            const double c743 = c486 * c484;
            const double c744 = c490 * c483;
            const double c745 = c498 * c497;
            const double c746 = c219 * c501;
            const double c747 = c505 + c505 + c505 + rhob * 0.03109 * ( c739 + c740 + c485 * c221 + c42 * 0.20548 * c742 + c740 + c739 + c504 * c210 + c37 * ( ( (  - 0.03109 * ( 0.141189e2 * ( c742 / c211 - c743 / c488 - ( ( c209 * 2 * c489 + c743)  / c488 - ( 2 * c211 * c486 * c487)  / std::pow(c488, 2)) )  + 6.1977 * c742 + 3.3662 * ( c741 / c213 - c744 / c492 - ( ( c208 * 2 * c493 + c744)  / c492 - ( 2 * c213 * c490 * c491)  / std::pow(c492, 2)) )  + 0.62517 * ( c495 * c483 + c208 * c24 * ( c208 * c117 * c307 * std::pow(c35, c595) * c208 + c494 * c483)  + c483 * c495 + c215 * c741) ) )  / c218 - c745 / c500 - ( ( c217 * 2 * ( std::pow(c216, 2) + c40 * c496)  + c745)  / c500 - ( 2 * c218 * c498 * c499)  / std::pow(c500, 2)) )  / c220 - c746 / c503 - ( ( 2 * c746)  / c503 - ( 2 * c220 * c219 * c502)  / std::pow(c503, 2)) ) ) ;
            const double c748 = c227 * c471;
            const double c749 = c200 * c511;
            const double c750 = std::pow(c45, -4);
            const double c751 = c251 * c530;
            const double c752 = c246 * c535;
            const double c753 = c242 * c520;
            const double c754 = c236 * c526;
            const double c755 = c235 * c518;
            const double c756 = c234 * c519;
            const double c757 = c233 * c515;
            const double c758 = c231 * c517;
            const double c759 = (  - 2 * c230)  / c331 - ( c611 * c514)  / c612;
            const double c760 = c426 * c522 + c238 * c707 + c522 * c426 + c160 * ( (  - 2 * c237)  / c331 - ( c611 * c521)  / c612)  + c429 * c524 + c240 * c709 + c524 * c429 + c163 * ( (  - 2 * c239)  / c331 - ( c611 * c523)  / c612) ;
            const double c761 = c244 * c527;
            const double c762 = c243 * c528;
            const double c763 = c247 * c533;
            const double c764 = c249 * c531;
            const double c765 = 0.006 * c735;
            const double c766 = c246 * c538;
            const double c767 = c247 * c536;
            const double c768 = c197 * c544;
            const double c769 = c203 * c199;
            const double c770 = c200 * c542;
            const double c771 = -3 * c736 * c265;
            const double c772 = c223 * c550;
            const double c773 = c227 * c199;
            const double c774 = c200 * c548;
            const double c775 = -3 * c750 * c269;
            const double c776 = c246 * c555;
            const double c777 = c247 * c553;
            const double c778 = c249 * c551;
            const double c779 = 0.006 * c470;
            const double c780 = 3.5225 * c569;
            const double c781 = -2 * c265 * c771;
            const double c782 = 0.789592 * c572;
            const double c783 = -2 * c269 * c775;
            const double c784 = c4 * c556;
            const double c785 = c4 * c559;
            const double c786 = c260 * c562;
            const double c787 = c260 * c565;
            const double c788 = c11 * c568;
            const double c789 = c11 * c571;
            const double c790 = c273 * c574;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.9305257363491 * ( c577 + c578 + c279 * c104 + c9 * c1 * c94 * c278 * std::pow(rhoa, c579) + c578 + c577 + c289 * c95 + c2 * ( c280 * c288 + c103 * 3.5225 * c288 + c288 * c280 + c96 * 0.004 * ( c580 + c581 + c283 * c102 + c7 * c583 + c581 + c580 + c287 * c99 + c5 * (  - ( c285 * c286 + c101 * -2 * ( c101 * -3 * c584 * c101 + c284 * c286)  + c286 * c285 + c100 * 0.004 * c583) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c585 + c586 + c320 * c132 + c33 * c598 + c586 + c585 + c327 * c126 + c29 * ( c321 * c326 + c131 * 0.789592 * c326 + c326 * c321 + c127 * 0.2 * ( c599 + c600 + c283 * c130 + c31 * c583 + c600 + c599 + c325 * c99 + c5 * (  - ( c323 * c324 + c129 * -2 * ( c129 * -3 * c601 * c129 + c322 * c324)  + c324 * c323 + c128 * 0.2 * c583) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c602 + c603 + c410 * c196 + c93 * ( c409 + c409 + c409 + c49 * ( ( c604 + c605 + c338 * c167 + c71 * ( c606 + c607 + c336 * c139 + c55 * ( c608 + c609 + c332 * c137 + c51 * c614 + c609 + c608 + c335 * c135 + c50 * ( (  - c615)  / c331 - c616) )  + c607 + c606 + c337 * c138 + c52 * 2 * ( 2 * c135 * c332 + c332 * c135 + c53 * c614) )  + c605 + c604 + c381 * c140 + c56 * 0.033774 * ( c617 + c618 + c367 * c166 + c630 + c618 + c617 + c631 + c67 * c638) )  / c73 - c643 + ( c644 + c645 + c394 * c187 + c85 * 4 * ( c393 * c332 + c135 * 3 * ( c135 * c139 + c54 * c332)  + c332 * c393 + c176 * c614)  + c645 + c644 + c408 * c177 + c79 * ( c646 + c647 + c405 * c166 + c652 + c647 + c646 + c653 + c84 * c638) )  / c86)  + c598)  + c603 + c602 + c418 * c189 + c88 * ( c411 * c417 + c195 * -0.148812e2 * c417 + c417 * c411 + c190 * ( c654 + c655 + c416 * c192 + c89 * (  - ( c413 * c415 + c193 * -2 * ( c193 * -3 * c656 * c193 + c412 * c415)  + c415 * c413 + c191 * c657 / 2) )  + c655 + c654 + c414 * c194 + c91 * c657)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = (rhoa >= eps ? (rhob >= eps ? c658 + c659 + c410 * c251 + c93 * ( c437 + c437 + c409 + c49 * ( ( c660 + c661 + c338 * c242 + c71 * ( c662 + c663 + c336 * c235 + c55 * ( c664 + c665 + c332 * c233 + c51 * c668 + c665 + c664 + c335 * c231 + c50 * ( (  - c669)  / c331 - c616) )  + c663 + c662 + c337 * c234 + c52 * 2 * ( 2 * c135 * c420 + c332 * c231 + c53 * c668) )  + c661 + c660 + c381 * c236 + c56 * 0.033774 * ( c617 + c670 + c671 + c672 + c631 + c67 * c678) )  / c73 - c643 + ( c679 + c680 + c394 * c244 + c85 * 4 * ( c393 * c420 + c135 * 3 * ( c135 * c235 + c54 * c420)  + c332 * c433 + c176 * c668)  + c680 + c679 + c408 * c243 + c79 * ( c646 + c681 + c682 + c683 + c653 + c84 * c678) )  / c86) )  + c659 + c658 + c418 * c246 + c88 * ( c411 * c442 + c195 * -0.148812e2 * c442 + c417 * c439 + c190 * ( c684 + c416 * c247 + c89 * (  - ( c193 * -2 * c193 * c685 + c415 * c440) )  + c684 + c414 * c249)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.9305257363491 * ( c686 + c279 * c255 + c686 + c2 * ( c280 * c448 + c103 * 3.5225 * c448 + c288 * c444 + c96 * 0.004 * ( c687 + c688 + c283 * c253 + c7 * c282 + c688 + c687 + c287 * c4 + c5 * (  - ( c285 * c446 + c101 * -2 * ( c101 * c689 + c284 * c446)  + c286 * c445 + c100 * 0.004 * c282) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c690 + c320 * c259 + c690 + c29 * ( c321 * c454 + c131 * 0.789592 * c454 + c326 * c450 + c127 * 0.2 * ( c691 + c692 + c283 * c257 + c31 * c282 + c692 + c691 + c325 * c4 + c5 * (  - ( c323 * c452 + c129 * -2 * ( c129 * c693 + c322 * c452)  + c324 * c451 + c128 * 0.2 * c282) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c694 + c410 * c264 + c694 + c88 * ( c411 * c461 + c195 * -0.148812e2 * c461 + c417 * c456 + c190 * ( c695 + c696 + c416 * c260 + c89 * (  - ( c413 * c459 + c193 * -2 * ( c193 * c697 + c412 * c459)  + c415 * c457 + c191 * c698 / 2) )  + c696 + c695 + c414 * c262 + c91 * c698)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = (rhoa >= eps ? (rhob >= eps ? c699 + c410 * c277 + c699 + c88 * ( c411 * c466 + c195 * -0.148812e2 * c466 + c417 * c463 + c190 * ( c700 + c416 * c273 + c89 * (  - ( c193 * -2 * c193 * c701 + c415 * c464) )  + c700 + c414 * c275)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = (rhoa >= eps ? (rhob >= eps ? c251 * c438 + c189 * c535 + c438 * c251 + c93 * ( c529 + c437 + c437 + c49 * ( ( c242 * c424 + c140 * c526 + c424 * c242 + c71 * ( c235 * c422 + c138 * c519 + c422 * c235 + c55 * ( c233 * c420 + c135 * c517 + c420 * c233 + c51 * c703 + c231 * c421 + c137 * c515 + c421 * c231 + c50 * (  - ( c702 + c669 / c331 - ( c611 * c333)  / c612) ) )  + c234 * c423 + c139 * c518 + c423 * c234 + c52 * 2 * ( c231 * c420 + c135 * c515 + c420 * c231 + c53 * c703) )  + c236 * c432 + c167 * c520 + c432 * c236 + c56 * 0.033774 * ( c706 + c672 + c431 * c158 + c67 * c710) )  / c73 - c643 + ( c244 * c434 + c177 * c528 + c434 * c244 + c85 * 4 * ( c433 * c420 + c135 * c711 + c420 * c433 + c176 * c703)  + c243 * c436 + c187 * c527 + c436 * c243 + c79 * ( c714 + c683 + c431 * c185 + c84 * c710) )  / c86) )  + c246 * c443 + c196 * c530 + c443 * c246 + c88 * ( c439 * c442 + c195 * c715 + c442 * c439 + c190 * ( c247 * c441 + c194 * c531 + c441 * c247 + c89 * (  - c193 * c716)  + c192 * c533)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = (rhoa >= eps ? (rhob >= eps ? c189 * c538 + c438 * c264 + c246 * c462 + c88 * ( c439 * c461 + c195 * c717 + c442 * c456 + c190 * ( c247 * c460 + c441 * c260 + c89 * (  - ( c440 * c459 + c193 * c718) )  + c249 * c458 + c192 * c536)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = (rhoa >= eps ? (rhob >= eps ? c189 * c555 + c438 * c277 + c246 * c467 + c88 * ( c439 * c466 + c195 * c719 + c442 * c463 + c190 * ( c247 * c465 + c194 * c551 + c441 * c273 + c89 * (  - c193 * c720)  + c192 * c553)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.9305257363491 * ( c95 * c558 + c2 * ( c444 * c448 + c103 * c721 + c448 * c444 + c96 * 0.004 * ( c253 * c98 + c99 * c556 + c98 * c253 + c4 * c447 + c447 * c4 + c5 * (  - ( c445 * c446 + c101 * c722 + c446 * c445) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c126 * c561 + c29 * ( c450 * c454 + c131 * c723 + c454 * c450 + c127 * 0.2 * ( c257 * c98 + c99 * c559 + c98 * c257 + c4 * c453 + c453 * c4 + c5 * (  - ( c451 * c452 + c129 * c724 + c452 * c451) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c189 * c564 + c88 * ( c456 * c461 + c195 * c725 + c461 * c456 + c190 * ( c260 * c460 + c460 * c260 + c89 * (  - ( c457 * c459 + c193 * c726 + c459 * c457) )  + c262 * c458 + c192 * c562 + c458 * c262)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = (rhoa >= eps ? (rhob >= eps ? c189 * c567 + c88 * ( c456 * c466 + c195 * c727 + c461 * c463 + c190 * ( c260 * c465 + c460 * c273 + c89 * (  - ( c193 * c728 + c459 * c464) )  + c192 * c565 + c458 * c275)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = (rhoa >= eps ? (rhob >= eps ? c189 * c576 + c88 * ( c463 * c466 + c195 * c729 + c466 * c463 + c190 * ( c273 * c465 + c465 * c273 + c89 * (  - c193 * c730)  + c192 * c574)  / 2)  : 0.) : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.9305257363491 * ( c731 + c732 + c468 * c205 + c16 * c1 * c94 * c278 * std::pow(rhob, c579) + c732 + c731 + c477 * c197 + c10 * ( c469 * c476 + c204 * 3.5225 * c476 + c476 * c469 + c198 * 0.004 * ( c733 + c734 + c471 * c203 + c14 * c735 + c734 + c733 + c475 * c200 + c12 * (  - ( c473 * c474 + c202 * -2 * ( c202 * -3 * c736 * c202 + c472 * c474)  + c474 * c473 + c201 * 0.004 * c735) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c737 + c738 + c506 * c229 + c48 * c747 + c738 + c737 + c513 * c223 + c44 * ( c507 * c512 + c228 * 0.789592 * c512 + c512 * c507 + c224 * 0.2 * ( c748 + c749 + c471 * c227 + c46 * c735 + c749 + c748 + c511 * c200 + c12 * (  - ( c509 * c510 + c226 * -2 * ( c226 * -3 * c750 * c226 + c508 * c510)  + c510 * c509 + c225 * 0.2 * c735) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c751 + c752 + c530 * c251 + c93 * ( c529 + c529 + c529 + c49 * ( ( c753 + c754 + c520 * c242 + c71 * ( c755 + c756 + c518 * c235 + c55 * ( c757 + c758 + c515 * c233 + c51 * c759 + c758 + c757 + c517 * c231 + c50 * ( (  - 2 * c232)  / c331 - ( c611 * c516)  / c612) )  + c756 + c755 + c519 * c234 + c52 * 2 * ( 2 * c231 * c515 + c515 * c231 + c53 * c759) )  + c754 + c753 + c526 * c236 + c56 * 0.033774 * ( c706 + c705 + c704 + c525 * c158 + c67 * c760) )  / c73 - c643 + ( c761 + c762 + c527 * c244 + c85 * 4 * ( c433 * c515 + c231 * c711 + c515 * c433 + c176 * c759)  + c762 + c761 + c528 * c243 + c79 * ( c714 + c713 + c712 + c525 * c185 + c84 * c760) )  / c86)  + c747)  + c752 + c751 + c535 * c246 + c88 * ( c439 * c534 + c250 * c715 + c534 * c439 + c190 * ( c763 + c764 + c533 * c247 + c89 * (  - ( c440 * c532 + c248 * c716 + c532 * c440 + c191 * c765 / 2) )  + c764 + c763 + c531 * c249 + c91 * c765)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = (rhoa >= eps ? (rhob >= eps ? c766 + c530 * c264 + c766 + c88 * ( c439 * c537 + c250 * c717 + c534 * c456 + c190 * ( c767 + c533 * c260 + c89 * (  - ( c248 * c718 + c532 * c457) )  + c767 + c531 * c262)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.9305257363491 * ( c768 + c468 * c268 + c768 + c10 * ( c469 * c543 + c204 * 3.5225 * c543 + c476 * c539 + c198 * 0.004 * ( c769 + c770 + c471 * c266 + c14 * c470 + c770 + c769 + c475 * c11 + c12 * (  - ( c473 * c541 + c202 * -2 * ( c202 * c771 + c472 * c541)  + c474 * c540 + c201 * 0.004 * c470) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c772 + c506 * c272 + c772 + c44 * ( c507 * c549 + c228 * 0.789592 * c549 + c512 * c545 + c224 * 0.2 * ( c773 + c774 + c471 * c270 + c46 * c470 + c774 + c773 + c511 * c11 + c12 * (  - ( c509 * c547 + c226 * -2 * ( c226 * c775 + c508 * c547)  + c510 * c546 + c225 * 0.2 * c470) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c776 + c530 * c277 + c776 + c88 * ( c439 * c554 + c250 * c719 + c534 * c463 + c190 * ( c777 + c778 + c533 * c273 + c89 * (  - ( c440 * c552 + c248 * c720 + c532 * c464 + c191 * c779 / 2) )  + c778 + c777 + c531 * c275 + c91 * c779)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = (rhoa >= eps ? (rhob >= eps ? c246 * c564 + c88 * ( c456 * c537 + c250 * c725 + c537 * c456 + c190 * ( c260 * c536 + c536 * c260 + c89 * (  - c248 * c726)  + c247 * c562)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = (rhoa >= eps ? (rhob >= eps ? c246 * c567 + c88 * ( c456 * c554 + c250 * c727 + c537 * c463 + c190 * ( c260 * c553 + c536 * c273 + c89 * (  - ( c457 * c552 + c248 * c728) )  + c262 * c551 + c247 * c565)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.9305257363491 * ( c197 * c570 + c10 * ( c539 * c543 + c204 * c780 + c543 * c539 + c198 * 0.004 * ( c266 * c199 + c200 * c568 + c199 * c266 + c11 * c542 + c542 * c11 + c12 * (  - ( c540 * c541 + c202 * c781 + c541 * c540) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c223 * c573 + c44 * ( c545 * c549 + c228 * c782 + c549 * c545 + c224 * 0.2 * ( c270 * c199 + c200 * c571 + c199 * c270 + c11 * c548 + c548 * c11 + c12 * (  - ( c546 * c547 + c226 * c783 + c547 * c546) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c246 * c576 + c88 * ( c463 * c554 + c250 * c729 + c554 * c463 + c190 * ( c273 * c553 + c553 * c273 + c89 * (  - ( c464 * c552 + c248 * c730 + c552 * c464) )  + c275 * c551 + c247 * c574 + c551 * c275)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( c444 * c557 + c254 * c721 + c557 * c444 + c96 * 0.004 * ( c784 + c784 + c556 * c4 + c5 * (  - c252 * c722) ) )  : 0.) + (rhoa >= eps ?  - c29 * ( c450 * c560 + c258 * c723 + c560 * c450 + c127 * 0.2 * ( c785 + c785 + c559 * c4 + c5 * (  - c256 * c724) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * ( c456 * c563 + c263 * c725 + c563 * c456 + c190 * ( c786 + c562 * c260 + c89 * (  - c261 * c726)  + c786)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = (rhoa >= eps ? (rhob >= eps ? c88 * ( c456 * c566 + c263 * c727 + c563 * c463 + c190 * ( c787 + c562 * c273 + c89 * (  - c261 * c728)  + c787)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = (rhoa >= eps ? (rhob >= eps ? c88 * ( c463 * c566 + c263 * c729 + c566 * c463 + c190 * ( c273 * c565 + c565 * c273 + c89 * (  - c261 * c730)  + c260 * c574)  / 2)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.9305257363491 * c10 * ( c539 * c569 + c267 * c780 + c569 * c539 + c198 * 0.004 * ( c788 + c788 + c568 * c11 + c12 * (  - c265 * c781) ) )  : 0.) + (rhob >= eps ?  - c44 * ( c545 * c572 + c271 * c782 + c572 * c545 + c224 * 0.2 * ( c789 + c789 + c571 * c11 + c12 * (  - c269 * c783) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * ( c463 * c575 + c276 * c729 + c575 * c463 + c190 * ( c790 + c574 * c273 + c89 * (  - c274 * c730)  + c790)  / 2)  : 0.) : 0.);


            return result;
        }
    }
}

