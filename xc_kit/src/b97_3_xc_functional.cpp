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
        XCFunctionalData b97_3_xc_functional(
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
            const double c9 = horner(c8, 0.7334648, 0.292527, 3.338789, -10.51158, 10.60907);
            const double c10 = std::pow(rhob, c1);
            const double c11 = std::pow(rhob, c3);
            const double c12 = gammabb * c11;
            const double c13 = 0.004 * c12 + 1;
            const double c14 = std::pow(c13, -1);
            const double c15 = 0.004 * c12 * c14;
            const double c16 = horner(c15, 0.7334648, 0.292527, 3.338789, -10.51158, 10.60907);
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
            const double c33 = horner(c32, 0.5623649, -1.32298, 6.359191, -7.464002, 1.827082);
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
            const double c48 = horner(c47, 0.5623649, -1.32298, 6.359191, -7.464002, 1.827082);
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
            const double c93 = horner(c92, 1.13383, -2.811967, 7.431302, -1.969342, -0.1174423e2);
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c9 : 0.) + (rhob >= eps ? -0.9305257363491 * c10 * c16 : 0.) + (rhoa >= eps ?  - c29 * c33 : 0.) + (rhob >= eps ?  - c44 * c48 : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c93 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c94 = c1 - 1;
            const double c95 = c1 * std::pow(rhoa, c94);
            const double c96 = horner(c8, 0.292527, 6.677578, -0.3153474e2, 0.4243628e2);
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
            const double c127 = horner(c32, -1.32298, 0.12718382e2, -0.22392006e2, 7.308328);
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
            const double c190 = horner(c92, -2.811967, 0.14862604e2, -5.908026, -0.4697692e2);
            const double c191 = std::pow(c90, -2);
            const double c192 = 0.006 * c99;
            const double c193 = c192 / 2;
            const double c194 =  - c191 * c193;
            const double c195 = ( c89 * c194 + c91 * c192)  / 2;
            const double c196 = c190 * c195;
            const double c197 = c1 * std::pow(rhob, c94);
            const double c198 = horner(c15, 0.292527, 6.677578, -0.3153474e2, 0.4243628e2);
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
            const double c224 = horner(c47, -1.32298, 0.12718382e2, -0.22392006e2, 7.308328);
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
            const double c280 = horner(c8, 6.677578, -0.6306948e2, 0.12730884e3);
            const double c281 = c280 * c103;
            const double c282 = c97 - 1;
            const double c283 = c3 * c97 * std::pow(rhoa, c282);
            const double c284 = gammaaa * c283;
            const double c285 = std::pow(c6, -3);
            const double c286 = -2 * c285 * c101;
            const double c287 = 0.004 * c284;
            const double c288 =  - ( c101 * c286 + c100 * c287) ;
            const double c289 = 0.004 * ( c99 * c102 + c7 * c284 + c102 * c99 + c5 * c288) ;
            const double c290 = c103 * c281 + c96 * c289;
            const double c291 = c105 - 1;
            const double c292 = c105 * std::pow(c18, c291);
            const double c293 = c19 * c292 * c110;
            const double c294 = 2 * c17 * c107;
            const double c295 =  - c294 * c108;
            const double c296 = std::pow(c109, 2);
            const double c297 = c295 / c296;
            const double c298 = c110 * c293 + c106 * c297;
            const double c299 = 0.20548 * c298;
            const double c300 = 2 * c114;
            const double c301 = c300 * c111;
            const double c302 = std::pow(c113, 2);
            const double c303 = c298 / c113 - c301 / c302;
            const double c304 = 2 * c116;
            const double c305 = c304 * c110;
            const double c306 = std::pow(c115, 2);
            const double c307 = c297 / c115 - c305 / c306;
            const double c308 = c117 - 1;
            const double c309 = c117 * std::pow(c18, c308);
            const double c310 = c24 * c309 * c110;
            const double c311 = 0.03109 * ( 0.141189e2 * c303 + 6.1977 * c298 + 3.3662 * c307 + 0.62517 * ( c110 * c310 + c118 * c297) ) ;
            const double c312 =  - c311;
            const double c313 = 2 * c25 * c119;
            const double c314 = c313 * c120;
            const double c315 = std::pow(c121, 2);
            const double c316 = c312 / c121 - c314 / c315;
            const double c317 = std::pow(c122, 2);
            const double c318 = std::pow(c123, 2);
            const double c319 = c316 / c123 - c317 / c318;
            const double c320 = 0.03109 * ( c112 * c124 + c27 * c299 + c124 * c112 + c21 * c319) ;
            const double c321 = c125 + c125 + rhoa * c320;
            const double c322 = horner(c32, 0.12718382e2, -0.44784012e2, 0.21924984e2);
            const double c323 = c322 * c131;
            const double c324 = std::pow(c30, -3);
            const double c325 = -2 * c324 * c129;
            const double c326 = 0.2 * c284;
            const double c327 =  - ( c129 * c325 + c128 * c326) ;
            const double c328 = 0.2 * ( c99 * c130 + c31 * c284 + c130 * c99 + c5 * c327) ;
            const double c329 = c131 * c323 + c127 * c328;
            const double c330 = 2 * c49;
            const double c331 = c330 * c133;
            const double c332 =  - c331;
            const double c333 = std::pow(c134, 2);
            const double c334 = c332 / c333;
            const double c335 = c330 * c136;
            const double c336 =  - c335;
            const double c337 = c336 / c333;
            const double c338 = c135 * c137 + c51 * c334 + c137 * c135 + c50 * c337;
            const double c339 = 2 * ( std::pow(c135, 2) + c53 * c334) ;
            const double c340 = c138 * c139 + c55 * c338 + c139 * c138 + c52 * c339;
            const double c341 = c105 * std::pow(c58, c291);
            const double c342 = c19 * c341 * c143;
            const double c343 = 2 * c57 * c107;
            const double c344 =  - c343 * c108;
            const double c345 = std::pow(c142, 2);
            const double c346 = c344 / c345;
            const double c347 = c143 * c342 + c141 * c346;
            const double c348 = 0.11125 * c347;
            const double c349 = 2 * c147;
            const double c350 = c349 * c144;
            const double c351 = std::pow(c146, 2);
            const double c352 = c347 / c146 - c350 / c351;
            const double c353 = 2 * c149;
            const double c354 = c353 * c143;
            const double c355 = std::pow(c148, 2);
            const double c356 = c346 / c148 - c354 / c355;
            const double c357 = c117 * std::pow(c58, c308);
            const double c358 = c24 * c357 * c143;
            const double c359 = c143 * c358 + c150 * c346;
            const double c360 = 0.033774 * ( 10.357 * c352 + 3.6231 * c347 + 0.88026 * c356 + 0.49671 * c359) ;
            const double c361 =  - c360;
            const double c362 = 2 * c64 * c152;
            const double c363 = c362 * c153;
            const double c364 = std::pow(c154, 2);
            const double c365 = c361 / c154 - c363 / c364;
            const double c366 = std::pow(c155, 2);
            const double c367 = std::pow(c156, 2);
            const double c368 = c365 / c156 - c366 / c367;
            const double c369 = c145 * c157 + c66 * c348 + c157 * c145 + c60 * c368;
            const double c370 = c70 * c369;
            const double c371 = c166 * c158;
            const double c372 = c94 * std::pow(c68, c278);
            const double c373 = c1 * c372 * c162;
            const double c374 = c330 * c161;
            const double c375 =  - c374;
            const double c376 = c375 / c333;
            const double c377 = c94 * std::pow(c69, c278);
            const double c378 = c1 * c377 * c165;
            const double c379 = c330 * c164;
            const double c380 =  - c379;
            const double c381 = c380 / c333;
            const double c382 = c162 * c373 + c160 * c376 + c165 * c378 + c163 * c381;
            const double c383 = 0.033774 * ( c158 * c166 + c370 + c371 + c67 * c382) ;
            const double c384 = 0.2137 * c347;
            const double c385 = 0.062182 * ( 7.5957 * c352 + 3.5876 * c347 + 1.6382 * c356 + 0.49294 * c359) ;
            const double c386 =  - c385;
            const double c387 = 2 * c75 * c169;
            const double c388 = c387 * c170;
            const double c389 = std::pow(c171, 2);
            const double c390 = c386 / c171 - c388 / c389;
            const double c391 = std::pow(c172, 2);
            const double c392 = std::pow(c173, 2);
            const double c393 = c390 / c173 - c391 / c392;
            const double c394 = 0.062182 * ( c168 * c174 + c77 * c384 + c174 * c168 + c74 * c393) ;
            const double c395 = 3 * c54 * c135;
            const double c396 = 4 * ( c135 * c395 + c176 * c334) ;
            const double c397 = 0.20548 * c347;
            const double c398 = 0.03109 * ( 0.141189e2 * c352 + 6.1977 * c347 + 3.3662 * c356 + 0.62517 * c359) ;
            const double c399 =  - c398;
            const double c400 = 2 * c81 * c179;
            const double c401 = c400 * c180;
            const double c402 = std::pow(c181, 2);
            const double c403 = c399 / c181 - c401 / c402;
            const double c404 = std::pow(c182, 2);
            const double c405 = std::pow(c183, 2);
            const double c406 = c403 / c183 - c404 / c405;
            const double c407 = c394 - 0.03109 * ( c178 * c184 + c83 * c397 + c184 * c178 + c80 * c406) ;
            const double c408 = c70 * c407;
            const double c409 = c166 * c185;
            const double c410 = c185 * c166 + c408 + c409 + c84 * c382;
            const double c411 = ( c140 * c167 + c71 * c340 + c167 * c140 + c56 * c383)  / c73 - c394 + ( c177 * c187 + c85 * c396 + c187 * c177 + c79 * c410)  / c86;
            const double c412 = c188 + c188 + c49 * c411 + c321;
            const double c413 = horner(c92, 0.14862604e2, -0.11816052e2, -0.14093076e3);
            const double c414 = c413 * c195;
            const double c415 = std::pow(c90, -3);
            const double c416 = -2 * c415 * c193;
            const double c417 = 0.006 * c284;
            const double c418 = c417 / 2;
            const double c419 =  - ( c193 * c416 + c191 * c418) ;
            const double c420 = ( c194 * c192 + c89 * c419 + c192 * c194 + c91 * c417)  / 2;
            const double c421 = c195 * c414 + c190 * c420;
            const double c422 = 2 / c134;
            const double c423 = c422 - c331 / c333;
            const double c424 =  - ( c422 + c335 / c333) ;
            const double c425 = c135 * c233 + c51 * c423 + c137 * c231 + c50 * c424;
            const double c426 = 2 * ( c135 * c231 + c53 * c423) ;
            const double c427 = c138 * c235 + c55 * c425 + c139 * c234 + c52 * c426;
            const double c428 = c158 * c241 + c370;
            const double c429 = c1 * c372 * c238;
            const double c430 = 1.9999999999999998 / c134;
            const double c431 = c430 - c374 / c333;
            const double c432 = c1 * c377 * c240;
            const double c433 =  - ( c430 + c379 / c333) ;
            const double c434 = c162 * c429 + c160 * c431 + c165 * c432 + c163 * c433;
            const double c435 = 0.033774 * ( c428 + c371 + c67 * c434) ;
            const double c436 = 3 * c54 * c231;
            const double c437 = 4 * ( c135 * c436 + c176 * c423) ;
            const double c438 = c185 * c241 + c408;
            const double c439 = c438 + c409 + c84 * c434;
            const double c440 = ( c140 * c242 + c71 * c427 + c167 * c236 + c56 * c435)  / c73 - c394 + ( c177 * c244 + c85 * c437 + c187 * c243 + c79 * c439)  / c86;
            const double c441 = c245 + c188 + c49 * c440;
            const double c442 = c413 * c250;
            const double c443 = -2 * c415 * c248;
            const double c444 =  - c193 * c443;
            const double c445 = ( c194 * c247 + c89 * c444 + c192 * c249)  / 2;
            const double c446 = c195 * c442 + c190 * c445;
            const double c447 = c280 * c254;
            const double c448 = -2 * c285 * c252;
            const double c449 = 0.004 * c98;
            const double c450 =  - ( c101 * c448 + c100 * c449) ;
            const double c451 = 0.004 * ( c99 * c253 + c7 * c98 + c102 * c4 + c5 * c450) ;
            const double c452 = c103 * c447 + c96 * c451;
            const double c453 = c322 * c258;
            const double c454 = -2 * c324 * c256;
            const double c455 = 0.2 * c98;
            const double c456 =  - ( c129 * c454 + c128 * c455) ;
            const double c457 = 0.2 * ( c99 * c257 + c31 * c98 + c130 * c4 + c5 * c456) ;
            const double c458 = c131 * c453 + c127 * c457;
            const double c459 = c413 * c263;
            const double c460 = -2 * c415 * c261;
            const double c461 = 0.006 * c98;
            const double c462 = c461 / 2;
            const double c463 =  - ( c193 * c460 + c191 * c462) ;
            const double c464 = ( c194 * c260 + c89 * c463 + c192 * c262 + c91 * c461)  / 2;
            const double c465 = c195 * c459 + c190 * c464;
            const double c466 = c413 * c276;
            const double c467 = -2 * c415 * c274;
            const double c468 =  - c193 * c467;
            const double c469 = ( c194 * c273 + c89 * c468 + c192 * c275)  / 2;
            const double c470 = c195 * c466 + c190 * c469;
            const double c471 = c1 * c94 * std::pow(rhob, c278);
            const double c472 = horner(c15, 6.677578, -0.6306948e2, 0.12730884e3);
            const double c473 = c472 * c204;
            const double c474 = c3 * c97 * std::pow(rhob, c282);
            const double c475 = gammabb * c474;
            const double c476 = std::pow(c13, -3);
            const double c477 = -2 * c476 * c202;
            const double c478 = 0.004 * c475;
            const double c479 =  - ( c202 * c477 + c201 * c478) ;
            const double c480 = 0.004 * ( c200 * c203 + c14 * c475 + c203 * c200 + c12 * c479) ;
            const double c481 = c204 * c473 + c198 * c480;
            const double c482 = c105 * std::pow(c35, c291);
            const double c483 = c19 * c482 * c208;
            const double c484 = 2 * c34 * c107;
            const double c485 =  - c484 * c108;
            const double c486 = std::pow(c207, 2);
            const double c487 = c485 / c486;
            const double c488 = c208 * c483 + c206 * c487;
            const double c489 = 0.20548 * c488;
            const double c490 = 2 * c212;
            const double c491 = c490 * c209;
            const double c492 = std::pow(c211, 2);
            const double c493 = c488 / c211 - c491 / c492;
            const double c494 = 2 * c214;
            const double c495 = c494 * c208;
            const double c496 = std::pow(c213, 2);
            const double c497 = c487 / c213 - c495 / c496;
            const double c498 = c117 * std::pow(c35, c308);
            const double c499 = c24 * c498 * c208;
            const double c500 = 0.03109 * ( 0.141189e2 * c493 + 6.1977 * c488 + 3.3662 * c497 + 0.62517 * ( c208 * c499 + c215 * c487) ) ;
            const double c501 =  - c500;
            const double c502 = 2 * c40 * c216;
            const double c503 = c502 * c217;
            const double c504 = std::pow(c218, 2);
            const double c505 = c501 / c218 - c503 / c504;
            const double c506 = std::pow(c219, 2);
            const double c507 = std::pow(c220, 2);
            const double c508 = c505 / c220 - c506 / c507;
            const double c509 = 0.03109 * ( c210 * c221 + c42 * c489 + c221 * c210 + c37 * c508) ;
            const double c510 = c222 + c222 + rhob * c509;
            const double c511 = horner(c47, 0.12718382e2, -0.44784012e2, 0.21924984e2);
            const double c512 = c511 * c228;
            const double c513 = std::pow(c45, -3);
            const double c514 = -2 * c513 * c226;
            const double c515 = 0.2 * c475;
            const double c516 =  - ( c226 * c514 + c225 * c515) ;
            const double c517 = 0.2 * ( c200 * c227 + c46 * c475 + c227 * c200 + c12 * c516) ;
            const double c518 = c228 * c512 + c224 * c517;
            const double c519 =  - c330 * c230;
            const double c520 = c519 / c333;
            const double c521 =  - c330 * c232;
            const double c522 = c521 / c333;
            const double c523 = c231 * c233 + c51 * c520 + c233 * c231 + c50 * c522;
            const double c524 = 2 * ( std::pow(c231, 2) + c53 * c520) ;
            const double c525 = c234 * c235 + c55 * c523 + c235 * c234 + c52 * c524;
            const double c526 =  - c330 * c237;
            const double c527 = c526 / c333;
            const double c528 =  - c330 * c239;
            const double c529 = c528 / c333;
            const double c530 = c238 * c429 + c160 * c527 + c240 * c432 + c163 * c529;
            const double c531 = 0.033774 * ( c428 + c241 * c158 + c67 * c530) ;
            const double c532 = 4 * ( c231 * c436 + c176 * c520) ;
            const double c533 = c438 + c241 * c185 + c84 * c530;
            const double c534 = ( c236 * c242 + c71 * c525 + c242 * c236 + c56 * c531)  / c73 - c394 + ( c243 * c244 + c85 * c532 + c244 * c243 + c79 * c533)  / c86;
            const double c535 = c245 + c245 + c49 * c534 + c510;
            const double c536 = 0.006 * c475;
            const double c537 = c536 / 2;
            const double c538 =  - ( c248 * c443 + c191 * c537) ;
            const double c539 = ( c249 * c247 + c89 * c538 + c247 * c249 + c91 * c536)  / 2;
            const double c540 = c250 * c442 + c190 * c539;
            const double c541 =  - c248 * c460;
            const double c542 = ( c249 * c260 + c89 * c541 + c247 * c262)  / 2;
            const double c543 = c250 * c459 + c190 * c542;
            const double c544 = c472 * c267;
            const double c545 = -2 * c476 * c265;
            const double c546 = 0.004 * c199;
            const double c547 =  - ( c202 * c545 + c201 * c546) ;
            const double c548 = 0.004 * ( c200 * c266 + c14 * c199 + c203 * c11 + c12 * c547) ;
            const double c549 = c204 * c544 + c198 * c548;
            const double c550 = c511 * c271;
            const double c551 = -2 * c513 * c269;
            const double c552 = 0.2 * c199;
            const double c553 =  - ( c226 * c551 + c225 * c552) ;
            const double c554 = 0.2 * ( c200 * c270 + c46 * c199 + c227 * c11 + c12 * c553) ;
            const double c555 = c228 * c550 + c224 * c554;
            const double c556 = 0.006 * c199;
            const double c557 = c556 / 2;
            const double c558 =  - ( c248 * c467 + c191 * c557) ;
            const double c559 = ( c249 * c273 + c89 * c558 + c247 * c275 + c91 * c556)  / 2;
            const double c560 = c250 * c466 + c190 * c559;
            const double c561 =  - c252 * c448;
            const double c562 = 0.004 * ( c4 * c253 + c253 * c4 + c5 * c561) ;
            const double c563 = c254 * c447 + c96 * c562;
            const double c564 =  - c256 * c454;
            const double c565 = 0.2 * ( c4 * c257 + c257 * c4 + c5 * c564) ;
            const double c566 = c258 * c453 + c127 * c565;
            const double c567 =  - c261 * c460;
            const double c568 = ( c262 * c260 + c89 * c567 + c260 * c262)  / 2;
            const double c569 = c263 * c459 + c190 * c568;
            const double c570 =  - c261 * c467;
            const double c571 = ( c262 * c273 + c89 * c570 + c260 * c275)  / 2;
            const double c572 = c263 * c466 + c190 * c571;
            const double c573 =  - c265 * c545;
            const double c574 = 0.004 * ( c11 * c266 + c266 * c11 + c12 * c573) ;
            const double c575 = c267 * c544 + c198 * c574;
            const double c576 =  - c269 * c551;
            const double c577 = 0.2 * ( c11 * c270 + c270 * c11 + c12 * c576) ;
            const double c578 = c271 * c550 + c224 * c577;
            const double c579 =  - c274 * c467;
            const double c580 = ( c275 * c273 + c89 * c579 + c273 * c275)  / 2;
            const double c581 = c276 * c466 + c190 * c580;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c95 * c104 + c9 * c279 + c104 * c95 + c2 * c290)  : 0.) + (rhoa >= eps ?  - ( c126 * c132 + c33 * c321 + c132 * c126 + c29 * c329)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c189 * c196 + c93 * c412 + c196 * c189 + c88 * c421 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c189 * c251 + c93 * c441 + c196 * c246 + c88 * c446 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c95 * c255 + c2 * c452)  : 0.) + (rhoa >= eps ?  - ( c126 * c259 + c29 * c458)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c189 * c264 + c88 * c465 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c189 * c277 + c88 * c470 : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c197 * c205 + c16 * c471 + c205 * c197 + c10 * c481)  : 0.) + (rhob >= eps ?  - ( c223 * c229 + c48 * c510 + c229 * c223 + c44 * c518)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c246 * c251 + c93 * c535 + c251 * c246 + c88 * c540 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c246 * c264 + c88 * c543 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c197 * c268 + c10 * c549)  : 0.) + (rhob >= eps ?  - ( c223 * c272 + c44 * c555)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c246 * c277 + c88 * c560 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * c563 : 0.) + (rhoa >= eps ?  - c29 * c566 : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c569 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c88 * c572 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c10 * c575 : 0.) + (rhob >= eps ?  - c44 * c578 : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c581 : 0.) : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c582 = c104 * c279;
            const double c583 = c95 * c290;
            const double c584 = c278 - 1;
            const double c585 = horner(c8, -0.6306948e2, 0.25461768e3);
            const double c586 = c102 * c284;
            const double c587 = c99 * c288;
            const double c588 = c282 - 1;
            const double c589 = gammaaa * c3 * c97 * c282 * std::pow(rhoa, c588);
            const double c590 = std::pow(c6, -4);
            const double c591 = c132 * c321;
            const double c592 = c126 * c329;
            const double c593 = c124 * c299;
            const double c594 = c112 * c319;
            const double c595 = c291 - 1;
            const double c596 =  - c108 * 2 * std::pow(c107, 2);
            const double c597 = c596 / c296 - ( 2 * c109 * c294 * c295)  / std::pow(c296, 2);
            const double c598 = c293 * c297 + c110 * c19 * ( c110 * c105 * c291 * std::pow(c18, c595) * c110 + c292 * c297)  + c297 * c293 + c106 * c597;
            const double c599 = c300 * c298;
            const double c600 = c304 * c297;
            const double c601 = c308 - 1;
            const double c602 = c313 * c312;
            const double c603 = c122 * c316;
            const double c604 = c320 + c320 + c320 + rhoa * 0.03109 * ( c593 + c594 + c299 * c124 + c27 * 0.20548 * c598 + c594 + c593 + c319 * c112 + c21 * ( ( (  - 0.03109 * ( 0.141189e2 * ( c598 / c113 - c599 / c302 - ( ( c111 * 2 * c303 + c599)  / c302 - ( 2 * c113 * c300 * c301)  / std::pow(c302, 2)) )  + 6.1977 * c598 + 3.3662 * ( c597 / c115 - c600 / c306 - ( ( c110 * 2 * c307 + c600)  / c306 - ( 2 * c115 * c304 * c305)  / std::pow(c306, 2)) )  + 0.62517 * ( c310 * c297 + c110 * c24 * ( c110 * c117 * c308 * std::pow(c18, c601) * c110 + c309 * c297)  + c297 * c310 + c118 * c597) ) )  / c121 - c602 / c315 - ( ( c120 * 2 * ( std::pow(c119, 2) + c25 * c311)  + c602)  / c315 - ( 2 * c121 * c313 * c314)  / std::pow(c315, 2)) )  / c123 - c603 / c318 - ( ( 2 * c603)  / c318 - ( 2 * c123 * c122 * c317)  / std::pow(c318, 2)) ) ) ;
            const double c605 = horner(c32, -0.44784012e2, 0.43849968e2);
            const double c606 = c130 * c284;
            const double c607 = c99 * c327;
            const double c608 = std::pow(c30, -4);
            const double c609 = c196 * c412;
            const double c610 = c189 * c421;
            const double c611 = c167 * c340;
            const double c612 = c140 * c383;
            const double c613 = c139 * c338;
            const double c614 = c138 * c339;
            const double c615 = c137 * c334;
            const double c616 = c135 * c337;
            const double c617 = 2 * c133;
            const double c618 = 2 * c134 * c330;
            const double c619 = std::pow(c333, 2);
            const double c620 = ( c618 * c332)  / c619;
            const double c621 = (  - c617)  / c333 - c620;
            const double c622 = 2 * c136;
            const double c623 = ( c618 * c336)  / c619;
            const double c624 = c166 * c369;
            const double c625 = c158 * c382;
            const double c626 = c157 * c348;
            const double c627 = c145 * c368;
            const double c628 = c596 / c345 - ( 2 * c142 * c343 * c344)  / std::pow(c345, 2);
            const double c629 = c342 * c346 + c143 * c19 * ( c143 * c105 * c291 * std::pow(c58, c595) * c143 + c341 * c346)  + c346 * c342 + c141 * c628;
            const double c630 = c349 * c347;
            const double c631 = c629 / c146 - c630 / c351 - ( ( c144 * 2 * c352 + c630)  / c351 - ( 2 * c146 * c349 * c350)  / std::pow(c351, 2)) ;
            const double c632 = c353 * c346;
            const double c633 = c628 / c148 - c632 / c355 - ( ( c143 * 2 * c356 + c632)  / c355 - ( 2 * c148 * c353 * c354)  / std::pow(c355, 2)) ;
            const double c634 = c358 * c346 + c143 * c24 * ( c143 * c117 * c308 * std::pow(c58, c601) * c143 + c357 * c346)  + c346 * c358 + c150 * c628;
            const double c635 = c362 * c361;
            const double c636 = c155 * c365;
            const double c637 = c70 * ( c626 + c627 + c348 * c157 + c66 * 0.11125 * c629 + c627 + c626 + c368 * c145 + c60 * ( ( (  - 0.033774 * ( 10.357 * c631 + 3.6231 * c629 + 0.88026 * c633 + 0.49671 * c634) )  / c154 - c635 / c364 - ( ( c153 * 2 * ( std::pow(c152, 2) + c64 * c360)  + c635)  / c364 - ( 2 * c154 * c362 * c363)  / std::pow(c364, 2)) )  / c156 - c636 / c367 - ( ( 2 * c636)  / c367 - ( 2 * c156 * c155 * c366)  / std::pow(c367, 2)) ) ) ;
            const double c638 = c382 * c158;
            const double c639 = c278 * std::pow(c68, c584);
            const double c640 = 2 * c161;
            const double c641 = ( c618 * c375)  / c619;
            const double c642 = c278 * std::pow(c69, c584);
            const double c643 = 2 * c164;
            const double c644 = ( c618 * c380)  / c619;
            const double c645 = c373 * c376 + c162 * c1 * ( c162 * c94 * c639 * c162 + c372 * c376)  + c376 * c373 + c160 * ( (  - c640)  / c333 - c641)  + c378 * c381 + c165 * c1 * ( c165 * c94 * c642 * c165 + c377 * c381)  + c381 * c378 + c163 * ( (  - c643)  / c333 - c644) ;
            const double c646 = c174 * c384;
            const double c647 = c168 * c393;
            const double c648 = c387 * c386;
            const double c649 = c172 * c390;
            const double c650 = 0.062182 * ( c646 + c647 + c384 * c174 + c77 * 0.2137 * c629 + c647 + c646 + c393 * c168 + c74 * ( ( (  - 0.062182 * ( 7.5957 * c631 + 3.5876 * c629 + 1.6382 * c633 + 0.49294 * c634) )  / c171 - c648 / c389 - ( ( c170 * 2 * ( std::pow(c169, 2) + c75 * c385)  + c648)  / c389 - ( 2 * c171 * c387 * c388)  / std::pow(c389, 2)) )  / c173 - c649 / c392 - ( ( 2 * c649)  / c392 - ( 2 * c173 * c172 * c391)  / std::pow(c392, 2)) ) ) ;
            const double c651 = c187 * c396;
            const double c652 = c177 * c410;
            const double c653 = c166 * c407;
            const double c654 = c185 * c382;
            const double c655 = c184 * c397;
            const double c656 = c178 * c406;
            const double c657 = c400 * c399;
            const double c658 = c182 * c403;
            const double c659 = c70 * ( c650 - 0.03109 * ( c655 + c656 + c397 * c184 + c83 * 0.20548 * c629 + c656 + c655 + c406 * c178 + c80 * ( ( (  - 0.03109 * ( 0.141189e2 * c631 + 6.1977 * c629 + 3.3662 * c633 + 0.62517 * c634) )  / c181 - c657 / c402 - ( ( c180 * 2 * ( std::pow(c179, 2) + c81 * c398)  + c657)  / c402 - ( 2 * c181 * c400 * c401)  / std::pow(c402, 2)) )  / c183 - c658 / c405 - ( ( 2 * c658)  / c405 - ( 2 * c183 * c182 * c404)  / std::pow(c405, 2)) ) ) ) ;
            const double c660 = c382 * c185;
            const double c661 = horner(c92, -0.11816052e2, -0.28186152e3);
            const double c662 = c192 * c419;
            const double c663 = c194 * c417;
            const double c664 = std::pow(c90, -4);
            const double c665 = 0.006 * c589;
            const double c666 = c196 * c441;
            const double c667 = c189 * c446;
            const double c668 = c167 * c427;
            const double c669 = c140 * c435;
            const double c670 = c139 * c425;
            const double c671 = c138 * c426;
            const double c672 = c137 * c423;
            const double c673 = c135 * c424;
            const double c674 = 2 * c330;
            const double c675 = c617 + c674;
            const double c676 = (  - c675)  / c333 - c620;
            const double c677 = c622 - c674;
            const double c678 = c158 * c434;
            const double c679 = c369 * c241 + c637;
            const double c680 = c678 + c624;
            const double c681 = c94 * c639 * c238;
            const double c682 = 1.9999999999999998 * c330;
            const double c683 = c640 + c682;
            const double c684 = c94 * c642 * c240;
            const double c685 = c643 - c682;
            const double c686 = c373 * c431 + c162 * c1 * ( c162 * c681 + c372 * c431)  + c376 * c429 + c160 * ( (  - c683)  / c333 - c641)  + c378 * c433 + c165 * c1 * ( c165 * c684 + c377 * c433)  + c381 * c432 + c163 * ( (  - c685)  / c333 - c644) ;
            const double c687 = c187 * c437;
            const double c688 = c177 * c439;
            const double c689 = c185 * c434;
            const double c690 = c407 * c241 + c659;
            const double c691 = c689 + c653;
            const double c692 = c661 * c250;
            const double c693 = c192 * c444;
            const double c694 = -3 * c664 * c248;
            const double c695 = c95 * c452;
            const double c696 = c585 * c254;
            const double c697 = c102 * c98;
            const double c698 = c99 * c450;
            const double c699 = -3 * c590 * c252;
            const double c700 = c126 * c458;
            const double c701 = c605 * c258;
            const double c702 = c130 * c98;
            const double c703 = c99 * c456;
            const double c704 = -3 * c608 * c256;
            const double c705 = c189 * c465;
            const double c706 = c661 * c263;
            const double c707 = c192 * c463;
            const double c708 = c194 * c461;
            const double c709 = -3 * c664 * c261;
            const double c710 = 0.006 * c283;
            const double c711 = c189 * c470;
            const double c712 = c661 * c276;
            const double c713 = c192 * c468;
            const double c714 = -3 * c664 * c274;
            const double c715 = ( -2 * c330)  / c333;
            const double c716 = c715 - ( c675 / c333 - ( c618 * c331)  / c619) ;
            const double c717 = c241 * c369;
            const double c718 = c158 * c530;
            const double c719 = c717 + c718 + c679;
            const double c720 = c1 * ( c238 * c681 + c372 * c527) ;
            const double c721 = ( -1.9999999999999998 * c330)  / c333;
            const double c722 = c1 * ( c240 * c684 + c377 * c529) ;
            const double c723 = c429 * c431 + c162 * c720 + c431 * c429 + c160 * ( c721 - ( c683 / c333 - ( c618 * c374)  / c619) )  + c432 * c433 + c165 * c722 + c433 * c432 + c163 * (  - ( c721 + c685 / c333 - ( c618 * c379)  / c619) ) ;
            const double c724 = 3 * ( c231 * c235 + c54 * c520) ;
            const double c725 = c241 * c407;
            const double c726 = c185 * c530;
            const double c727 = c725 + c726 + c690;
            const double c728 = c250 * c692 + c413 * c539;
            const double c729 = -2 * ( c248 * c694 + c415 * c537) ;
            const double c730 = c250 * c706 + c413 * c542;
            const double c731 = -2 * c248 * c709;
            const double c732 = c250 * c712 + c413 * c559;
            const double c733 = -2 * ( c248 * c714 + c415 * c557) ;
            const double c734 = c254 * c696 + c280 * c562;
            const double c735 = -2 * c252 * c699;
            const double c736 = c258 * c701 + c322 * c565;
            const double c737 = -2 * c256 * c704;
            const double c738 = c263 * c706 + c413 * c568;
            const double c739 = -2 * c261 * c709;
            const double c740 = c263 * c712 + c413 * c571;
            const double c741 = -2 * c261 * c714;
            const double c742 = c276 * c712 + c413 * c580;
            const double c743 = -2 * c274 * c714;
            const double c744 = c205 * c471;
            const double c745 = c197 * c481;
            const double c746 = horner(c15, -0.6306948e2, 0.25461768e3);
            const double c747 = c203 * c475;
            const double c748 = c200 * c479;
            const double c749 = gammabb * c3 * c97 * c282 * std::pow(rhob, c588);
            const double c750 = std::pow(c13, -4);
            const double c751 = c229 * c510;
            const double c752 = c223 * c518;
            const double c753 = c221 * c489;
            const double c754 = c210 * c508;
            const double c755 = c596 / c486 - ( 2 * c207 * c484 * c485)  / std::pow(c486, 2);
            const double c756 = c483 * c487 + c208 * c19 * ( c208 * c105 * c291 * std::pow(c35, c595) * c208 + c482 * c487)  + c487 * c483 + c206 * c755;
            const double c757 = c490 * c488;
            const double c758 = c494 * c487;
            const double c759 = c502 * c501;
            const double c760 = c219 * c505;
            const double c761 = c509 + c509 + c509 + rhob * 0.03109 * ( c753 + c754 + c489 * c221 + c42 * 0.20548 * c756 + c754 + c753 + c508 * c210 + c37 * ( ( (  - 0.03109 * ( 0.141189e2 * ( c756 / c211 - c757 / c492 - ( ( c209 * 2 * c493 + c757)  / c492 - ( 2 * c211 * c490 * c491)  / std::pow(c492, 2)) )  + 6.1977 * c756 + 3.3662 * ( c755 / c213 - c758 / c496 - ( ( c208 * 2 * c497 + c758)  / c496 - ( 2 * c213 * c494 * c495)  / std::pow(c496, 2)) )  + 0.62517 * ( c499 * c487 + c208 * c24 * ( c208 * c117 * c308 * std::pow(c35, c601) * c208 + c498 * c487)  + c487 * c499 + c215 * c755) ) )  / c218 - c759 / c504 - ( ( c217 * 2 * ( std::pow(c216, 2) + c40 * c500)  + c759)  / c504 - ( 2 * c218 * c502 * c503)  / std::pow(c504, 2)) )  / c220 - c760 / c507 - ( ( 2 * c760)  / c507 - ( 2 * c220 * c219 * c506)  / std::pow(c507, 2)) ) ) ;
            const double c762 = horner(c47, -0.44784012e2, 0.43849968e2);
            const double c763 = c227 * c475;
            const double c764 = c200 * c516;
            const double c765 = std::pow(c45, -4);
            const double c766 = c251 * c535;
            const double c767 = c246 * c540;
            const double c768 = c242 * c525;
            const double c769 = c236 * c531;
            const double c770 = c235 * c523;
            const double c771 = c234 * c524;
            const double c772 = c233 * c520;
            const double c773 = c231 * c522;
            const double c774 = (  - 2 * c230)  / c333 - ( c618 * c519)  / c619;
            const double c775 = c429 * c527 + c238 * c720 + c527 * c429 + c160 * ( (  - 2 * c237)  / c333 - ( c618 * c526)  / c619)  + c432 * c529 + c240 * c722 + c529 * c432 + c163 * ( (  - 2 * c239)  / c333 - ( c618 * c528)  / c619) ;
            const double c776 = c244 * c532;
            const double c777 = c243 * c533;
            const double c778 = c247 * c538;
            const double c779 = c249 * c536;
            const double c780 = 0.006 * c749;
            const double c781 = c246 * c543;
            const double c782 = c247 * c541;
            const double c783 = c197 * c549;
            const double c784 = c746 * c267;
            const double c785 = c203 * c199;
            const double c786 = c200 * c547;
            const double c787 = -3 * c750 * c265;
            const double c788 = c223 * c555;
            const double c789 = c762 * c271;
            const double c790 = c227 * c199;
            const double c791 = c200 * c553;
            const double c792 = -3 * c765 * c269;
            const double c793 = c246 * c560;
            const double c794 = c247 * c558;
            const double c795 = c249 * c556;
            const double c796 = 0.006 * c474;
            const double c797 = c267 * c784 + c472 * c574;
            const double c798 = -2 * c265 * c787;
            const double c799 = c271 * c789 + c511 * c577;
            const double c800 = -2 * c269 * c792;
            const double c801 = c4 * c561;
            const double c802 = c4 * c564;
            const double c803 = c260 * c567;
            const double c804 = c260 * c570;
            const double c805 = c11 * c573;
            const double c806 = c11 * c576;
            const double c807 = c273 * c579;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.9305257363491 * ( c582 + c583 + c279 * c104 + c9 * c1 * c94 * c278 * std::pow(rhoa, c584) + c583 + c582 + c290 * c95 + c2 * ( c281 * c289 + c103 * ( c103 * c585 * c103 + c280 * c289)  + c289 * c281 + c96 * 0.004 * ( c586 + c587 + c284 * c102 + c7 * c589 + c587 + c586 + c288 * c99 + c5 * (  - ( c286 * c287 + c101 * -2 * ( c101 * -3 * c590 * c101 + c285 * c287)  + c287 * c286 + c100 * 0.004 * c589) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c591 + c592 + c321 * c132 + c33 * c604 + c592 + c591 + c329 * c126 + c29 * ( c323 * c328 + c131 * ( c131 * c605 * c131 + c322 * c328)  + c328 * c323 + c127 * 0.2 * ( c606 + c607 + c284 * c130 + c31 * c589 + c607 + c606 + c327 * c99 + c5 * (  - ( c325 * c326 + c129 * -2 * ( c129 * -3 * c608 * c129 + c324 * c326)  + c326 * c325 + c128 * 0.2 * c589) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c609 + c610 + c412 * c196 + c93 * ( c411 + c411 + c411 + c49 * ( ( c611 + c612 + c340 * c167 + c71 * ( c613 + c614 + c338 * c139 + c55 * ( c615 + c616 + c334 * c137 + c51 * c621 + c616 + c615 + c337 * c135 + c50 * ( (  - c622)  / c333 - c623) )  + c614 + c613 + c339 * c138 + c52 * 2 * ( 2 * c135 * c334 + c334 * c135 + c53 * c621) )  + c612 + c611 + c383 * c140 + c56 * 0.033774 * ( c624 + c625 + c369 * c166 + c637 + c625 + c624 + c638 + c67 * c645) )  / c73 - c650 + ( c651 + c652 + c396 * c187 + c85 * 4 * ( c395 * c334 + c135 * 3 * ( c135 * c139 + c54 * c334)  + c334 * c395 + c176 * c621)  + c652 + c651 + c410 * c177 + c79 * ( c653 + c654 + c407 * c166 + c659 + c654 + c653 + c660 + c84 * c645) )  / c86)  + c604)  + c610 + c609 + c421 * c189 + c88 * ( c414 * c420 + c195 * ( c195 * c661 * c195 + c413 * c420)  + c420 * c414 + c190 * ( c662 + c663 + c419 * c192 + c89 * (  - ( c416 * c418 + c193 * -2 * ( c193 * -3 * c664 * c193 + c415 * c418)  + c418 * c416 + c191 * c665 / 2) )  + c663 + c662 + c417 * c194 + c91 * c665)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = (rhoa >= eps ? (rhob >= eps ? c666 + c667 + c412 * c251 + c93 * ( c440 + c440 + c411 + c49 * ( ( c668 + c669 + c340 * c242 + c71 * ( c670 + c671 + c338 * c235 + c55 * ( c672 + c673 + c334 * c233 + c51 * c676 + c673 + c672 + c337 * c231 + c50 * ( (  - c677)  / c333 - c623) )  + c671 + c670 + c339 * c234 + c52 * 2 * ( 2 * c135 * c423 + c334 * c231 + c53 * c676) )  + c669 + c668 + c383 * c236 + c56 * 0.033774 * ( c624 + c678 + c679 + c680 + c638 + c67 * c686) )  / c73 - c650 + ( c687 + c688 + c396 * c244 + c85 * 4 * ( c395 * c423 + c135 * 3 * ( c135 * c235 + c54 * c423)  + c334 * c436 + c176 * c676)  + c688 + c687 + c410 * c243 + c79 * ( c653 + c689 + c690 + c691 + c660 + c84 * c686) )  / c86) )  + c667 + c666 + c421 * c246 + c88 * ( c414 * c445 + c195 * ( c195 * c692 + c413 * c445)  + c420 * c442 + c190 * ( c693 + c419 * c247 + c89 * (  - ( c193 * -2 * c193 * c694 + c418 * c443) )  + c693 + c417 * c249)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.9305257363491 * ( c695 + c279 * c255 + c695 + c2 * ( c281 * c451 + c103 * ( c103 * c696 + c280 * c451)  + c289 * c447 + c96 * 0.004 * ( c697 + c698 + c284 * c253 + c7 * c283 + c698 + c697 + c288 * c4 + c5 * (  - ( c286 * c449 + c101 * -2 * ( c101 * c699 + c285 * c449)  + c287 * c448 + c100 * 0.004 * c283) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c700 + c321 * c259 + c700 + c29 * ( c323 * c457 + c131 * ( c131 * c701 + c322 * c457)  + c328 * c453 + c127 * 0.2 * ( c702 + c703 + c284 * c257 + c31 * c283 + c703 + c702 + c327 * c4 + c5 * (  - ( c325 * c455 + c129 * -2 * ( c129 * c704 + c324 * c455)  + c326 * c454 + c128 * 0.2 * c283) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c705 + c412 * c264 + c705 + c88 * ( c414 * c464 + c195 * ( c195 * c706 + c413 * c464)  + c420 * c459 + c190 * ( c707 + c708 + c419 * c260 + c89 * (  - ( c416 * c462 + c193 * -2 * ( c193 * c709 + c415 * c462)  + c418 * c460 + c191 * c710 / 2) )  + c708 + c707 + c417 * c262 + c91 * c710)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = (rhoa >= eps ? (rhob >= eps ? c711 + c412 * c277 + c711 + c88 * ( c414 * c469 + c195 * ( c195 * c712 + c413 * c469)  + c420 * c466 + c190 * ( c713 + c419 * c273 + c89 * (  - ( c193 * -2 * c193 * c714 + c418 * c467) )  + c713 + c417 * c275)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = (rhoa >= eps ? (rhob >= eps ? c251 * c441 + c189 * c540 + c441 * c251 + c93 * ( c534 + c440 + c440 + c49 * ( ( c242 * c427 + c140 * c531 + c427 * c242 + c71 * ( c235 * c425 + c138 * c524 + c425 * c235 + c55 * ( c233 * c423 + c135 * c522 + c423 * c233 + c51 * c716 + c231 * c424 + c137 * c520 + c424 * c231 + c50 * (  - ( c715 + c677 / c333 - ( c618 * c335)  / c619) ) )  + c234 * c426 + c139 * c523 + c426 * c234 + c52 * 2 * ( c231 * c423 + c135 * c520 + c423 * c231 + c53 * c716) )  + c236 * c435 + c167 * c525 + c435 * c236 + c56 * 0.033774 * ( c719 + c680 + c434 * c158 + c67 * c723) )  / c73 - c650 + ( c244 * c437 + c177 * c533 + c437 * c244 + c85 * 4 * ( c436 * c423 + c135 * c724 + c423 * c436 + c176 * c716)  + c243 * c439 + c187 * c532 + c439 * c243 + c79 * ( c727 + c691 + c434 * c185 + c84 * c723) )  / c86) )  + c246 * c446 + c196 * c535 + c446 * c246 + c88 * ( c442 * c445 + c195 * c728 + c445 * c442 + c190 * ( c247 * c444 + c194 * c536 + c444 * c247 + c89 * (  - c193 * c729)  + c192 * c538)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = (rhoa >= eps ? (rhob >= eps ? c189 * c543 + c441 * c264 + c246 * c465 + c88 * ( c442 * c464 + c195 * c730 + c445 * c459 + c190 * ( c247 * c463 + c444 * c260 + c89 * (  - ( c443 * c462 + c193 * c731) )  + c249 * c461 + c192 * c541)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = (rhoa >= eps ? (rhob >= eps ? c189 * c560 + c441 * c277 + c246 * c470 + c88 * ( c442 * c469 + c195 * c732 + c445 * c466 + c190 * ( c247 * c468 + c194 * c556 + c444 * c273 + c89 * (  - c193 * c733)  + c192 * c558)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.9305257363491 * ( c95 * c563 + c2 * ( c447 * c451 + c103 * c734 + c451 * c447 + c96 * 0.004 * ( c253 * c98 + c99 * c561 + c98 * c253 + c4 * c450 + c450 * c4 + c5 * (  - ( c448 * c449 + c101 * c735 + c449 * c448) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c126 * c566 + c29 * ( c453 * c457 + c131 * c736 + c457 * c453 + c127 * 0.2 * ( c257 * c98 + c99 * c564 + c98 * c257 + c4 * c456 + c456 * c4 + c5 * (  - ( c454 * c455 + c129 * c737 + c455 * c454) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c189 * c569 + c88 * ( c459 * c464 + c195 * c738 + c464 * c459 + c190 * ( c260 * c463 + c463 * c260 + c89 * (  - ( c460 * c462 + c193 * c739 + c462 * c460) )  + c262 * c461 + c192 * c567 + c461 * c262)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = (rhoa >= eps ? (rhob >= eps ? c189 * c572 + c88 * ( c459 * c469 + c195 * c740 + c464 * c466 + c190 * ( c260 * c468 + c463 * c273 + c89 * (  - ( c193 * c741 + c462 * c467) )  + c192 * c570 + c461 * c275)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = (rhoa >= eps ? (rhob >= eps ? c189 * c581 + c88 * ( c466 * c469 + c195 * c742 + c469 * c466 + c190 * ( c273 * c468 + c468 * c273 + c89 * (  - c193 * c743)  + c192 * c579)  / 2)  : 0.) : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.9305257363491 * ( c744 + c745 + c471 * c205 + c16 * c1 * c94 * c278 * std::pow(rhob, c584) + c745 + c744 + c481 * c197 + c10 * ( c473 * c480 + c204 * ( c204 * c746 * c204 + c472 * c480)  + c480 * c473 + c198 * 0.004 * ( c747 + c748 + c475 * c203 + c14 * c749 + c748 + c747 + c479 * c200 + c12 * (  - ( c477 * c478 + c202 * -2 * ( c202 * -3 * c750 * c202 + c476 * c478)  + c478 * c477 + c201 * 0.004 * c749) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c751 + c752 + c510 * c229 + c48 * c761 + c752 + c751 + c518 * c223 + c44 * ( c512 * c517 + c228 * ( c228 * c762 * c228 + c511 * c517)  + c517 * c512 + c224 * 0.2 * ( c763 + c764 + c475 * c227 + c46 * c749 + c764 + c763 + c516 * c200 + c12 * (  - ( c514 * c515 + c226 * -2 * ( c226 * -3 * c765 * c226 + c513 * c515)  + c515 * c514 + c225 * 0.2 * c749) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c766 + c767 + c535 * c251 + c93 * ( c534 + c534 + c534 + c49 * ( ( c768 + c769 + c525 * c242 + c71 * ( c770 + c771 + c523 * c235 + c55 * ( c772 + c773 + c520 * c233 + c51 * c774 + c773 + c772 + c522 * c231 + c50 * ( (  - 2 * c232)  / c333 - ( c618 * c521)  / c619) )  + c771 + c770 + c524 * c234 + c52 * 2 * ( 2 * c231 * c520 + c520 * c231 + c53 * c774) )  + c769 + c768 + c531 * c236 + c56 * 0.033774 * ( c719 + c718 + c717 + c530 * c158 + c67 * c775) )  / c73 - c650 + ( c776 + c777 + c532 * c244 + c85 * 4 * ( c436 * c520 + c231 * c724 + c520 * c436 + c176 * c774)  + c777 + c776 + c533 * c243 + c79 * ( c727 + c726 + c725 + c530 * c185 + c84 * c775) )  / c86)  + c761)  + c767 + c766 + c540 * c246 + c88 * ( c442 * c539 + c250 * c728 + c539 * c442 + c190 * ( c778 + c779 + c538 * c247 + c89 * (  - ( c443 * c537 + c248 * c729 + c537 * c443 + c191 * c780 / 2) )  + c779 + c778 + c536 * c249 + c91 * c780)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = (rhoa >= eps ? (rhob >= eps ? c781 + c535 * c264 + c781 + c88 * ( c442 * c542 + c250 * c730 + c539 * c459 + c190 * ( c782 + c538 * c260 + c89 * (  - ( c248 * c731 + c537 * c460) )  + c782 + c536 * c262)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.9305257363491 * ( c783 + c471 * c268 + c783 + c10 * ( c473 * c548 + c204 * ( c204 * c784 + c472 * c548)  + c480 * c544 + c198 * 0.004 * ( c785 + c786 + c475 * c266 + c14 * c474 + c786 + c785 + c479 * c11 + c12 * (  - ( c477 * c546 + c202 * -2 * ( c202 * c787 + c476 * c546)  + c478 * c545 + c201 * 0.004 * c474) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c788 + c510 * c272 + c788 + c44 * ( c512 * c554 + c228 * ( c228 * c789 + c511 * c554)  + c517 * c550 + c224 * 0.2 * ( c790 + c791 + c475 * c270 + c46 * c474 + c791 + c790 + c516 * c11 + c12 * (  - ( c514 * c552 + c226 * -2 * ( c226 * c792 + c513 * c552)  + c515 * c551 + c225 * 0.2 * c474) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c793 + c535 * c277 + c793 + c88 * ( c442 * c559 + c250 * c732 + c539 * c466 + c190 * ( c794 + c795 + c538 * c273 + c89 * (  - ( c443 * c557 + c248 * c733 + c537 * c467 + c191 * c796 / 2) )  + c795 + c794 + c536 * c275 + c91 * c796)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = (rhoa >= eps ? (rhob >= eps ? c246 * c569 + c88 * ( c459 * c542 + c250 * c738 + c542 * c459 + c190 * ( c260 * c541 + c541 * c260 + c89 * (  - c248 * c739)  + c247 * c567)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = (rhoa >= eps ? (rhob >= eps ? c246 * c572 + c88 * ( c459 * c559 + c250 * c740 + c542 * c466 + c190 * ( c260 * c558 + c541 * c273 + c89 * (  - ( c460 * c557 + c248 * c741) )  + c262 * c556 + c247 * c570)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.9305257363491 * ( c197 * c575 + c10 * ( c544 * c548 + c204 * c797 + c548 * c544 + c198 * 0.004 * ( c266 * c199 + c200 * c573 + c199 * c266 + c11 * c547 + c547 * c11 + c12 * (  - ( c545 * c546 + c202 * c798 + c546 * c545) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c223 * c578 + c44 * ( c550 * c554 + c228 * c799 + c554 * c550 + c224 * 0.2 * ( c270 * c199 + c200 * c576 + c199 * c270 + c11 * c553 + c553 * c11 + c12 * (  - ( c551 * c552 + c226 * c800 + c552 * c551) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c246 * c581 + c88 * ( c466 * c559 + c250 * c742 + c559 * c466 + c190 * ( c273 * c558 + c558 * c273 + c89 * (  - ( c467 * c557 + c248 * c743 + c557 * c467) )  + c275 * c556 + c247 * c579 + c556 * c275)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( c447 * c562 + c254 * c734 + c562 * c447 + c96 * 0.004 * ( c801 + c801 + c561 * c4 + c5 * (  - c252 * c735) ) )  : 0.) + (rhoa >= eps ?  - c29 * ( c453 * c565 + c258 * c736 + c565 * c453 + c127 * 0.2 * ( c802 + c802 + c564 * c4 + c5 * (  - c256 * c737) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * ( c459 * c568 + c263 * c738 + c568 * c459 + c190 * ( c803 + c567 * c260 + c89 * (  - c261 * c739)  + c803)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = (rhoa >= eps ? (rhob >= eps ? c88 * ( c459 * c571 + c263 * c740 + c568 * c466 + c190 * ( c804 + c567 * c273 + c89 * (  - c261 * c741)  + c804)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = (rhoa >= eps ? (rhob >= eps ? c88 * ( c466 * c571 + c263 * c742 + c571 * c466 + c190 * ( c273 * c570 + c570 * c273 + c89 * (  - c261 * c743)  + c260 * c579)  / 2)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.9305257363491 * c10 * ( c544 * c574 + c267 * c797 + c574 * c544 + c198 * 0.004 * ( c805 + c805 + c573 * c11 + c12 * (  - c265 * c798) ) )  : 0.) + (rhob >= eps ?  - c44 * ( c550 * c577 + c271 * c799 + c577 * c550 + c224 * 0.2 * ( c806 + c806 + c576 * c11 + c12 * (  - c269 * c800) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * ( c466 * c580 + c276 * c742 + c580 * c466 + c190 * ( c807 + c579 * c273 + c89 * (  - c274 * c743)  + c807)  / 2)  : 0.) : 0.);


            return result;
        }
    }
}

