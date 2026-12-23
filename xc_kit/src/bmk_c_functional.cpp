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
        XCFunctionalData bmk_c_functional(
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

            const double c1 = 4. * Pi * rhoa;
            const double c2 = 3. / c1;
            const double c3 = 1. / 3.;
            const double c4 = std::pow(c2, c3);
            const double c5 = 0.20548 * c4 + 1;
            const double c6 = std::sqrt(c4);
            const double c7 = std::sqrt(c2);
            const double c8 = 2. / 3.;
            const double c9 = 0.03109 * ( 14.1189 * c6 + 6.1977 * c4 + 3.3662 * c7 + 0.62517 * std::pow(c2, c8)) ;
            const double c10 = 1. / c9;
            const double c11 = std::log1p(c10);
            const double c12 = 0.03109 * c5 * c11;
            const double c13 = rhoa * c12;
            const double c14 = -8. / 3.;
            const double c15 = std::pow(rhoa, c14);
            const double c16 = gammaaa * c15;
            const double c17 = 0.2 * c16 + 1;
            const double c18 = std::pow(c17, -1);
            const double c19 = 0.2 * c16 * c18;
            const double c20 = horner(c19, -2.19098, 23.8939, -0.443303e2, 22.5982);
            const double c21 = 4. * Pi * rhob;
            const double c22 = 3. / c21;
            const double c23 = std::pow(c22, c3);
            const double c24 = 0.20548 * c23 + 1;
            const double c25 = std::sqrt(c23);
            const double c26 = std::sqrt(c22);
            const double c27 = 0.03109 * ( 14.1189 * c25 + 6.1977 * c23 + 3.3662 * c26 + 0.62517 * std::pow(c22, c8)) ;
            const double c28 = 1. / c27;
            const double c29 = std::log1p(c28);
            const double c30 = 0.03109 * c24 * c29;
            const double c31 = rhob * c30;
            const double c32 = std::pow(rhob, c14);
            const double c33 = gammabb * c32;
            const double c34 = 0.2 * c33 + 1;
            const double c35 = std::pow(c34, -1);
            const double c36 = 0.2 * c33 * c35;
            const double c37 = horner(c36, -2.19098, 23.8939, -0.443303e2, 22.5982);
            const double c38 = rhoa + rhob;
            const double c39 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c40 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c41 = c39 * c40;
            const double c42 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c43 = std::pow(c42, 2);
            const double c44 = c43 + 1;
            const double c45 = c41 * c44;
            const double c46 = 4. * Pi * c38;
            const double c47 = 3. / c46;
            const double c48 = std::pow(c47, c3);
            const double c49 = 0.11125 * c48 + 1;
            const double c50 = std::sqrt(c48);
            const double c51 = std::sqrt(c47);
            const double c52 = std::pow(c47, c8);
            const double c53 = 0.033774 * ( 10.357 * c50 + 3.6231 * c48 + 0.88026 * c51 + 0.49671 * c52) ;
            const double c54 = 1. / c53;
            const double c55 = std::log1p(c54);
            const double c56 = c49 * c55;
            const double c57 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c58 = 4. / 3.;
            const double c59 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c60 = std::pow(c57, c58) + std::pow(c59, c58) - 2.;
            const double c61 = 0.033774 * c56 * c60;
            const double c62 = std::pow(2., c3) - 1.;
            const double c63 = 3.419842 * c62;
            const double c64 = 0.21370 * c48 + 1;
            const double c65 = 0.062182 * ( 7.5957 * c50 + 3.5876 * c48 + 1.6382 * c51 + 0.49294 * c52) ;
            const double c66 = 1. / c65;
            const double c67 = std::log1p(c66);
            const double c68 = 0.062182 * c64 * c67;
            const double c69 = std::pow(c42, 4);
            const double c70 = 0.20548 * c48 + 1;
            const double c71 = 0.03109 * ( 14.1189 * c50 + 6.1977 * c48 + 3.3662 * c51 + 0.62517 * c52) ;
            const double c72 = 1. / c71;
            const double c73 = std::log1p(c72);
            const double c74 = c68 - 0.03109 * c70 * c73;
            const double c75 = c74 * c60;
            const double c76 = 2. * c62;
            const double c77 = ( c45 * c61)  / c63 - c68 + ( c69 * c75)  / c76;
            const double c78 = c38 * c77 + c13 + c31;
            const double c79 = 0.006 * ( c16 + c33) ;
            const double c80 = c79 / 2 + 1;
            const double c81 = std::pow(c80, -1);
            const double c82 = ( c81 * c79)  / 2;
            const double c83 = horner(c82, 1.22334, -3.4631, 10.0731, -0.111974e2);
            result.e = (rhoa >= eps ?  - c13 * c20 : 0.) + (rhob >= eps ?  - c31 * c37 : 0.) + (rhoa >= eps ? (rhob >= eps ? c78 * c83 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c84 = c3 - 1;
            const double c85 = c3 * std::pow(c2, c84);
            const double c86 = 4. * Pi;
            const double c87 = -3. * c86;
            const double c88 = std::pow(c1, 2);
            const double c89 = c87 / c88;
            const double c90 = c85 * c89;
            const double c91 = 0.20548 * c90;
            const double c92 = 2 * c6;
            const double c93 = c90 / c92;
            const double c94 = 2 * c7;
            const double c95 = c89 / c94;
            const double c96 = c8 - 1;
            const double c97 = c8 * std::pow(c2, c96);
            const double c98 = 0.03109 * ( 0.141189e2 * c93 + 6.1977 * c90 + 3.3662 * c95 + 0.62517 * c97 * c89) ;
            const double c99 =  - c98;
            const double c100 = std::pow(c9, 2);
            const double c101 = c99 / c100;
            const double c102 = c10 + 1;
            const double c103 = c101 / c102;
            const double c104 = 0.03109 * ( c11 * c91 + c5 * c103) ;
            const double c105 = c12 + rhoa * c104;
            const double c106 = horner(c19, 0.238939e2, -0.886606e2, 0.677946e2);
            const double c107 = c14 - 1;
            const double c108 = c14 * std::pow(rhoa, c107);
            const double c109 = gammaaa * c108;
            const double c110 = std::pow(c17, -2);
            const double c111 = 0.2 * c109;
            const double c112 =  - c110 * c111;
            const double c113 = 0.2 * ( c18 * c109 + c16 * c112) ;
            const double c114 = c106 * c113;
            const double c115 = 2 * rhob;
            const double c116 = std::pow(c38, 2);
            const double c117 = c115 / c116;
            const double c118 = -2 * rhob;
            const double c119 = c118 / c116;
            const double c120 = c40 * c117 + c39 * c119;
            const double c121 = 2 * c42 * c117;
            const double c122 = c44 * c120 + c41 * c121;
            const double c123 = c3 * std::pow(c47, c84);
            const double c124 = std::pow(c46, 2);
            const double c125 = c87 / c124;
            const double c126 = c123 * c125;
            const double c127 = 0.11125 * c126;
            const double c128 = 2 * c50;
            const double c129 = c126 / c128;
            const double c130 = 2 * c51;
            const double c131 = c125 / c130;
            const double c132 = c8 * std::pow(c47, c96);
            const double c133 = c132 * c125;
            const double c134 = 0.033774 * ( 10.357 * c129 + 3.6231 * c126 + 0.88026 * c131 + 0.49671 * c133) ;
            const double c135 =  - c134;
            const double c136 = std::pow(c53, 2);
            const double c137 = c135 / c136;
            const double c138 = c54 + 1;
            const double c139 = c137 / c138;
            const double c140 = c55 * c127 + c49 * c139;
            const double c141 = c60 * c140;
            const double c142 = c58 - 1;
            const double c143 = c58 * std::pow(c57, c142);
            const double c144 = 1.9999999999999998 * rhob;
            const double c145 = c144 / c116;
            const double c146 = c58 * std::pow(c59, c142);
            const double c147 = -1.9999999999999998 * rhob;
            const double c148 = c147 / c116;
            const double c149 = c143 * c145 + c146 * c148;
            const double c150 = 0.033774 * ( c141 + c56 * c149) ;
            const double c151 = 0.2137 * c126;
            const double c152 = 0.062182 * ( 7.5957 * c129 + 3.5876 * c126 + 1.6382 * c131 + 0.49294 * c133) ;
            const double c153 =  - c152;
            const double c154 = std::pow(c65, 2);
            const double c155 = c153 / c154;
            const double c156 = c66 + 1;
            const double c157 = c155 / c156;
            const double c158 = 0.062182 * ( c67 * c151 + c64 * c157) ;
            const double c159 = std::pow(c42, 3);
            const double c160 = 4 * c159 * c117;
            const double c161 = 0.20548 * c126;
            const double c162 = 0.03109 * ( 0.141189e2 * c129 + 6.1977 * c126 + 3.3662 * c131 + 0.62517 * c133) ;
            const double c163 =  - c162;
            const double c164 = std::pow(c71, 2);
            const double c165 = c163 / c164;
            const double c166 = c72 + 1;
            const double c167 = c165 / c166;
            const double c168 = c158 - 0.03109 * ( c73 * c161 + c70 * c167) ;
            const double c169 = c60 * c168;
            const double c170 = c169 + c74 * c149;
            const double c171 = ( c61 * c122 + c45 * c150)  / c63 - c158 + ( c75 * c160 + c69 * c170)  / c76;
            const double c172 = c77 + c38 * c171 + c105;
            const double c173 = horner(c82, -3.4631, 0.201462e2, -0.335922e2);
            const double c174 = std::pow(c80, -2);
            const double c175 = 0.006 * c109;
            const double c176 = c175 / 2;
            const double c177 =  - c174 * c176;
            const double c178 = ( c79 * c177 + c81 * c175)  / 2;
            const double c179 = c173 * c178;
            const double c180 = c3 * std::pow(c22, c84);
            const double c181 = std::pow(c21, 2);
            const double c182 = c87 / c181;
            const double c183 = c180 * c182;
            const double c184 = 0.20548 * c183;
            const double c185 = 2 * c25;
            const double c186 = c183 / c185;
            const double c187 = 2 * c26;
            const double c188 = c182 / c187;
            const double c189 = c8 * std::pow(c22, c96);
            const double c190 = 0.03109 * ( 0.141189e2 * c186 + 6.1977 * c183 + 3.3662 * c188 + 0.62517 * c189 * c182) ;
            const double c191 =  - c190;
            const double c192 = std::pow(c27, 2);
            const double c193 = c191 / c192;
            const double c194 = c28 + 1;
            const double c195 = c193 / c194;
            const double c196 = 0.03109 * ( c29 * c184 + c24 * c195) ;
            const double c197 = c30 + rhob * c196;
            const double c198 = horner(c36, 0.238939e2, -0.886606e2, 0.677946e2);
            const double c199 = c14 * std::pow(rhob, c107);
            const double c200 = gammabb * c199;
            const double c201 = std::pow(c34, -2);
            const double c202 = 0.2 * c200;
            const double c203 =  - c201 * c202;
            const double c204 = 0.2 * ( c35 * c200 + c33 * c203) ;
            const double c205 = c198 * c204;
            const double c206 = -2 * rhoa;
            const double c207 = c206 / c116;
            const double c208 = 2 * rhoa;
            const double c209 = c208 / c116;
            const double c210 = c40 * c207 + c39 * c209;
            const double c211 = 2 * c42 * c207;
            const double c212 = c44 * c210 + c41 * c211;
            const double c213 = -1.9999999999999998 * rhoa;
            const double c214 = c213 / c116;
            const double c215 = 1.9999999999999998 * rhoa;
            const double c216 = c215 / c116;
            const double c217 = c143 * c214 + c146 * c216;
            const double c218 = 0.033774 * ( c141 + c56 * c217) ;
            const double c219 = 4 * c159 * c207;
            const double c220 = c169 + c74 * c217;
            const double c221 = ( c61 * c212 + c45 * c218)  / c63 - c158 + ( c75 * c219 + c69 * c220)  / c76;
            const double c222 = c77 + c38 * c221 + c197;
            const double c223 = 0.006 * c200;
            const double c224 = c223 / 2;
            const double c225 =  - c174 * c224;
            const double c226 = ( c79 * c225 + c81 * c223)  / 2;
            const double c227 = c173 * c226;
            const double c228 = 0.2 * c15;
            const double c229 =  - c110 * c228;
            const double c230 = 0.2 * ( c18 * c15 + c16 * c229) ;
            const double c231 = c106 * c230;
            const double c232 = 0.006 * c15;
            const double c233 = c232 / 2;
            const double c234 =  - c174 * c233;
            const double c235 = ( c79 * c234 + c81 * c232)  / 2;
            const double c236 = c173 * c235;
            const double c237 = 0.2 * c32;
            const double c238 =  - c201 * c237;
            const double c239 = 0.2 * ( c35 * c32 + c33 * c238) ;
            const double c240 = c198 * c239;
            const double c241 = 0.006 * c32;
            const double c242 = c241 / 2;
            const double c243 =  - c174 * c242;
            const double c244 = ( c79 * c243 + c81 * c241)  / 2;
            const double c245 = c173 * c244;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c20 * c105 + c13 * c114)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c83 * c172 + c78 * c179 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c37 * c197 + c31 * c205)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c83 * c222 + c78 * c227 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - c13 * c231 : 0.) + (rhoa >= eps ? (rhob >= eps ? c78 * c236 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - c31 * c240 : 0.) + (rhoa >= eps ? (rhob >= eps ? c78 * c245 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c246 = c84 - 1;
            const double c247 = c84 * std::pow(c2, c246);
            const double c248 = c3 * c247 * c89;
            const double c249 = 2 * c1 * c86;
            const double c250 =  - c249 * c87;
            const double c251 = std::pow(c88, 2);
            const double c252 = c250 / c251;
            const double c253 = c89 * c248 + c85 * c252;
            const double c254 = 0.20548 * c253;
            const double c255 = 2 * c93;
            const double c256 = c255 * c90;
            const double c257 = std::pow(c92, 2);
            const double c258 = c253 / c92 - c256 / c257;
            const double c259 = 2 * c95;
            const double c260 = c259 * c89;
            const double c261 = std::pow(c94, 2);
            const double c262 = c252 / c94 - c260 / c261;
            const double c263 = c96 - 1;
            const double c264 = c96 * std::pow(c2, c263);
            const double c265 = c8 * c264 * c89;
            const double c266 = 0.03109 * ( 0.141189e2 * c258 + 6.1977 * c253 + 3.3662 * c262 + 0.62517 * ( c89 * c265 + c97 * c252) ) ;
            const double c267 =  - c266;
            const double c268 = 2 * c9 * c98;
            const double c269 = c268 * c99;
            const double c270 = std::pow(c100, 2);
            const double c271 = c267 / c100 - c269 / c270;
            const double c272 = std::pow(c101, 2);
            const double c273 = std::pow(c102, 2);
            const double c274 = c271 / c102 - c272 / c273;
            const double c275 = 0.03109 * ( c91 * c103 + c11 * c254 + c103 * c91 + c5 * c274) ;
            const double c276 = c104 + c104 + rhoa * c275;
            const double c277 = horner(c19, -0.886606e2, 0.1355892e3);
            const double c278 = c277 * c113;
            const double c279 = c107 - 1;
            const double c280 = c14 * c107 * std::pow(rhoa, c279);
            const double c281 = gammaaa * c280;
            const double c282 = std::pow(c17, -3);
            const double c283 = -2 * c282 * c111;
            const double c284 = 0.2 * c281;
            const double c285 =  - ( c111 * c283 + c110 * c284) ;
            const double c286 = 0.2 * ( c109 * c112 + c18 * c281 + c112 * c109 + c16 * c285) ;
            const double c287 = c113 * c278 + c106 * c286;
            const double c288 = 2 * c38;
            const double c289 = c288 * c115;
            const double c290 =  - c289;
            const double c291 = std::pow(c116, 2);
            const double c292 = c290 / c291;
            const double c293 = c288 * c118;
            const double c294 =  - c293;
            const double c295 = c294 / c291;
            const double c296 = c117 * c119 + c40 * c292 + c119 * c117 + c39 * c295;
            const double c297 = 2 * ( std::pow(c117, 2) + c42 * c292) ;
            const double c298 = c120 * c121 + c44 * c296 + c121 * c120 + c41 * c297;
            const double c299 = c84 * std::pow(c47, c246);
            const double c300 = c3 * c299 * c125;
            const double c301 = 2 * c46 * c86;
            const double c302 =  - c301 * c87;
            const double c303 = std::pow(c124, 2);
            const double c304 = c302 / c303;
            const double c305 = c125 * c300 + c123 * c304;
            const double c306 = 0.11125 * c305;
            const double c307 = 2 * c129;
            const double c308 = c307 * c126;
            const double c309 = std::pow(c128, 2);
            const double c310 = c305 / c128 - c308 / c309;
            const double c311 = 2 * c131;
            const double c312 = c311 * c125;
            const double c313 = std::pow(c130, 2);
            const double c314 = c304 / c130 - c312 / c313;
            const double c315 = c96 * std::pow(c47, c263);
            const double c316 = c8 * c315 * c125;
            const double c317 = c125 * c316 + c132 * c304;
            const double c318 = 0.033774 * ( 10.357 * c310 + 3.6231 * c305 + 0.88026 * c314 + 0.49671 * c317) ;
            const double c319 =  - c318;
            const double c320 = 2 * c53 * c134;
            const double c321 = c320 * c135;
            const double c322 = std::pow(c136, 2);
            const double c323 = c319 / c136 - c321 / c322;
            const double c324 = std::pow(c137, 2);
            const double c325 = std::pow(c138, 2);
            const double c326 = c323 / c138 - c324 / c325;
            const double c327 = c127 * c139 + c55 * c306 + c139 * c127 + c49 * c326;
            const double c328 = c60 * c327;
            const double c329 = c149 * c140;
            const double c330 = c142 - 1;
            const double c331 = c142 * std::pow(c57, c330);
            const double c332 = c58 * c331 * c145;
            const double c333 = c288 * c144;
            const double c334 =  - c333;
            const double c335 = c334 / c291;
            const double c336 = c142 * std::pow(c59, c330);
            const double c337 = c58 * c336 * c148;
            const double c338 = c288 * c147;
            const double c339 =  - c338;
            const double c340 = c339 / c291;
            const double c341 = c145 * c332 + c143 * c335 + c148 * c337 + c146 * c340;
            const double c342 = 0.033774 * ( c140 * c149 + c328 + c329 + c56 * c341) ;
            const double c343 = 0.2137 * c305;
            const double c344 = 0.062182 * ( 7.5957 * c310 + 3.5876 * c305 + 1.6382 * c314 + 0.49294 * c317) ;
            const double c345 =  - c344;
            const double c346 = 2 * c65 * c152;
            const double c347 = c346 * c153;
            const double c348 = std::pow(c154, 2);
            const double c349 = c345 / c154 - c347 / c348;
            const double c350 = std::pow(c155, 2);
            const double c351 = std::pow(c156, 2);
            const double c352 = c349 / c156 - c350 / c351;
            const double c353 = 0.062182 * ( c151 * c157 + c67 * c343 + c157 * c151 + c64 * c352) ;
            const double c354 = 3 * c43 * c117;
            const double c355 = 4 * ( c117 * c354 + c159 * c292) ;
            const double c356 = 0.20548 * c305;
            const double c357 = 0.03109 * ( 0.141189e2 * c310 + 6.1977 * c305 + 3.3662 * c314 + 0.62517 * c317) ;
            const double c358 =  - c357;
            const double c359 = 2 * c71 * c162;
            const double c360 = c359 * c163;
            const double c361 = std::pow(c164, 2);
            const double c362 = c358 / c164 - c360 / c361;
            const double c363 = std::pow(c165, 2);
            const double c364 = std::pow(c166, 2);
            const double c365 = c362 / c166 - c363 / c364;
            const double c366 = c353 - 0.03109 * ( c161 * c167 + c73 * c356 + c167 * c161 + c70 * c365) ;
            const double c367 = c60 * c366;
            const double c368 = c149 * c168;
            const double c369 = c168 * c149 + c367 + c368 + c74 * c341;
            const double c370 = ( c122 * c150 + c61 * c298 + c150 * c122 + c45 * c342)  / c63 - c353 + ( c160 * c170 + c75 * c355 + c170 * c160 + c69 * c369)  / c76;
            const double c371 = c171 + c171 + c38 * c370 + c276;
            const double c372 = horner(c82, 0.201462e2, -0.671844e2);
            const double c373 = c372 * c178;
            const double c374 = std::pow(c80, -3);
            const double c375 = -2 * c374 * c176;
            const double c376 = 0.006 * c281;
            const double c377 = c376 / 2;
            const double c378 =  - ( c176 * c375 + c174 * c377) ;
            const double c379 = ( c177 * c175 + c79 * c378 + c175 * c177 + c81 * c376)  / 2;
            const double c380 = c178 * c373 + c173 * c379;
            const double c381 = 2 / c116;
            const double c382 = c381 - c289 / c291;
            const double c383 =  - ( c381 + c293 / c291) ;
            const double c384 = c117 * c209 + c40 * c382 + c119 * c207 + c39 * c383;
            const double c385 = 2 * ( c117 * c207 + c42 * c382) ;
            const double c386 = c120 * c211 + c44 * c384 + c121 * c210 + c41 * c385;
            const double c387 = c140 * c217 + c328;
            const double c388 = c58 * c331 * c214;
            const double c389 = 1.9999999999999998 / c116;
            const double c390 = c389 - c333 / c291;
            const double c391 = c58 * c336 * c216;
            const double c392 =  - ( c389 + c338 / c291) ;
            const double c393 = c145 * c388 + c143 * c390 + c148 * c391 + c146 * c392;
            const double c394 = 0.033774 * ( c387 + c329 + c56 * c393) ;
            const double c395 = 3 * c43 * c207;
            const double c396 = 4 * ( c117 * c395 + c159 * c382) ;
            const double c397 = c168 * c217 + c367;
            const double c398 = c397 + c368 + c74 * c393;
            const double c399 = ( c122 * c218 + c61 * c386 + c150 * c212 + c45 * c394)  / c63 - c353 + ( c160 * c220 + c75 * c396 + c170 * c219 + c69 * c398)  / c76;
            const double c400 = c221 + c171 + c38 * c399;
            const double c401 = c372 * c226;
            const double c402 = -2 * c374 * c224;
            const double c403 =  - c176 * c402;
            const double c404 = ( c177 * c223 + c79 * c403 + c175 * c225)  / 2;
            const double c405 = c178 * c401 + c173 * c404;
            const double c406 = c277 * c230;
            const double c407 = -2 * c282 * c228;
            const double c408 = 0.2 * c108;
            const double c409 =  - ( c111 * c407 + c110 * c408) ;
            const double c410 = 0.2 * ( c109 * c229 + c18 * c108 + c112 * c15 + c16 * c409) ;
            const double c411 = c113 * c406 + c106 * c410;
            const double c412 = c372 * c235;
            const double c413 = -2 * c374 * c233;
            const double c414 = 0.006 * c108;
            const double c415 = c414 / 2;
            const double c416 =  - ( c176 * c413 + c174 * c415) ;
            const double c417 = ( c177 * c232 + c79 * c416 + c175 * c234 + c81 * c414)  / 2;
            const double c418 = c178 * c412 + c173 * c417;
            const double c419 = c372 * c244;
            const double c420 = -2 * c374 * c242;
            const double c421 =  - c176 * c420;
            const double c422 = ( c177 * c241 + c79 * c421 + c175 * c243)  / 2;
            const double c423 = c178 * c419 + c173 * c422;
            const double c424 = c84 * std::pow(c22, c246);
            const double c425 = c3 * c424 * c182;
            const double c426 = 2 * c21 * c86;
            const double c427 =  - c426 * c87;
            const double c428 = std::pow(c181, 2);
            const double c429 = c427 / c428;
            const double c430 = c182 * c425 + c180 * c429;
            const double c431 = 0.20548 * c430;
            const double c432 = 2 * c186;
            const double c433 = c432 * c183;
            const double c434 = std::pow(c185, 2);
            const double c435 = c430 / c185 - c433 / c434;
            const double c436 = 2 * c188;
            const double c437 = c436 * c182;
            const double c438 = std::pow(c187, 2);
            const double c439 = c429 / c187 - c437 / c438;
            const double c440 = c96 * std::pow(c22, c263);
            const double c441 = c8 * c440 * c182;
            const double c442 = 0.03109 * ( 0.141189e2 * c435 + 6.1977 * c430 + 3.3662 * c439 + 0.62517 * ( c182 * c441 + c189 * c429) ) ;
            const double c443 =  - c442;
            const double c444 = 2 * c27 * c190;
            const double c445 = c444 * c191;
            const double c446 = std::pow(c192, 2);
            const double c447 = c443 / c192 - c445 / c446;
            const double c448 = std::pow(c193, 2);
            const double c449 = std::pow(c194, 2);
            const double c450 = c447 / c194 - c448 / c449;
            const double c451 = 0.03109 * ( c184 * c195 + c29 * c431 + c195 * c184 + c24 * c450) ;
            const double c452 = c196 + c196 + rhob * c451;
            const double c453 = horner(c36, -0.886606e2, 0.1355892e3);
            const double c454 = c453 * c204;
            const double c455 = c14 * c107 * std::pow(rhob, c279);
            const double c456 = gammabb * c455;
            const double c457 = std::pow(c34, -3);
            const double c458 = -2 * c457 * c202;
            const double c459 = 0.2 * c456;
            const double c460 =  - ( c202 * c458 + c201 * c459) ;
            const double c461 = 0.2 * ( c200 * c203 + c35 * c456 + c203 * c200 + c33 * c460) ;
            const double c462 = c204 * c454 + c198 * c461;
            const double c463 =  - c288 * c206;
            const double c464 = c463 / c291;
            const double c465 =  - c288 * c208;
            const double c466 = c465 / c291;
            const double c467 = c207 * c209 + c40 * c464 + c209 * c207 + c39 * c466;
            const double c468 = 2 * ( std::pow(c207, 2) + c42 * c464) ;
            const double c469 = c210 * c211 + c44 * c467 + c211 * c210 + c41 * c468;
            const double c470 =  - c288 * c213;
            const double c471 = c470 / c291;
            const double c472 =  - c288 * c215;
            const double c473 = c472 / c291;
            const double c474 = c214 * c388 + c143 * c471 + c216 * c391 + c146 * c473;
            const double c475 = 0.033774 * ( c387 + c217 * c140 + c56 * c474) ;
            const double c476 = 4 * ( c207 * c395 + c159 * c464) ;
            const double c477 = c397 + c217 * c168 + c74 * c474;
            const double c478 = ( c212 * c218 + c61 * c469 + c218 * c212 + c45 * c475)  / c63 - c353 + ( c219 * c220 + c75 * c476 + c220 * c219 + c69 * c477)  / c76;
            const double c479 = c221 + c221 + c38 * c478 + c452;
            const double c480 = 0.006 * c456;
            const double c481 = c480 / 2;
            const double c482 =  - ( c224 * c402 + c174 * c481) ;
            const double c483 = ( c225 * c223 + c79 * c482 + c223 * c225 + c81 * c480)  / 2;
            const double c484 = c226 * c401 + c173 * c483;
            const double c485 =  - c224 * c413;
            const double c486 = ( c225 * c232 + c79 * c485 + c223 * c234)  / 2;
            const double c487 = c226 * c412 + c173 * c486;
            const double c488 = c453 * c239;
            const double c489 = -2 * c457 * c237;
            const double c490 = 0.2 * c199;
            const double c491 =  - ( c202 * c489 + c201 * c490) ;
            const double c492 = 0.2 * ( c200 * c238 + c35 * c199 + c203 * c32 + c33 * c491) ;
            const double c493 = c204 * c488 + c198 * c492;
            const double c494 = 0.006 * c199;
            const double c495 = c494 / 2;
            const double c496 =  - ( c224 * c420 + c174 * c495) ;
            const double c497 = ( c225 * c241 + c79 * c496 + c223 * c243 + c81 * c494)  / 2;
            const double c498 = c226 * c419 + c173 * c497;
            const double c499 =  - c228 * c407;
            const double c500 = 0.2 * ( c15 * c229 + c229 * c15 + c16 * c499) ;
            const double c501 = c230 * c406 + c106 * c500;
            const double c502 =  - c233 * c413;
            const double c503 = ( c234 * c232 + c79 * c502 + c232 * c234)  / 2;
            const double c504 = c235 * c412 + c173 * c503;
            const double c505 =  - c233 * c420;
            const double c506 = ( c234 * c241 + c79 * c505 + c232 * c243)  / 2;
            const double c507 = c235 * c419 + c173 * c506;
            const double c508 =  - c237 * c489;
            const double c509 = 0.2 * ( c32 * c238 + c238 * c32 + c33 * c508) ;
            const double c510 = c239 * c488 + c198 * c509;
            const double c511 =  - c242 * c420;
            const double c512 = ( c243 * c241 + c79 * c511 + c241 * c243)  / 2;
            const double c513 = c244 * c419 + c173 * c512;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c105 * c114 + c20 * c276 + c114 * c105 + c13 * c287)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c172 * c179 + c83 * c371 + c179 * c172 + c78 * c380 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c172 * c227 + c83 * c400 + c179 * c222 + c78 * c405 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c105 * c231 + c13 * c411)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c172 * c236 + c78 * c418 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c172 * c245 + c78 * c423 : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c197 * c205 + c37 * c452 + c205 * c197 + c31 * c462)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c222 * c227 + c83 * c479 + c227 * c222 + c78 * c484 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c222 * c236 + c78 * c487 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c197 * c240 + c31 * c493)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c222 * c245 + c78 * c498 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - c13 * c501 : 0.) + (rhoa >= eps ? (rhob >= eps ? c78 * c504 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c78 * c507 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - c31 * c510 : 0.) + (rhoa >= eps ? (rhob >= eps ? c78 * c513 : 0.) : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c514 = c114 * c276;
            const double c515 = c105 * c287;
            const double c516 = c103 * c254;
            const double c517 = c91 * c274;
            const double c518 = c246 - 1;
            const double c519 =  - c87 * 2 * std::pow(c86, 2);
            const double c520 = c519 / c251 - ( 2 * c88 * c249 * c250)  / std::pow(c251, 2);
            const double c521 = c248 * c252 + c89 * c3 * ( c89 * c84 * c246 * std::pow(c2, c518) * c89 + c247 * c252)  + c252 * c248 + c85 * c520;
            const double c522 = c255 * c253;
            const double c523 = c259 * c252;
            const double c524 = c263 - 1;
            const double c525 = c268 * c267;
            const double c526 = c101 * c271;
            const double c527 = c275 + c275 + c275 + rhoa * 0.03109 * ( c516 + c517 + c254 * c103 + c11 * 0.20548 * c521 + c517 + c516 + c274 * c91 + c5 * ( ( (  - 0.03109 * ( 0.141189e2 * ( c521 / c92 - c522 / c257 - ( ( c90 * 2 * c258 + c522)  / c257 - ( 2 * c92 * c255 * c256)  / std::pow(c257, 2)) )  + 6.1977 * c521 + 3.3662 * ( c520 / c94 - c523 / c261 - ( ( c89 * 2 * c262 + c523)  / c261 - ( 2 * c94 * c259 * c260)  / std::pow(c261, 2)) )  + 0.62517 * ( c265 * c252 + c89 * c8 * ( c89 * c96 * c263 * std::pow(c2, c524) * c89 + c264 * c252)  + c252 * c265 + c97 * c520) ) )  / c100 - c525 / c270 - ( ( c99 * 2 * ( std::pow(c98, 2) + c9 * c266)  + c525)  / c270 - ( 2 * c100 * c268 * c269)  / std::pow(c270, 2)) )  / c102 - c526 / c273 - ( ( 2 * c526)  / c273 - ( 2 * c102 * c101 * c272)  / std::pow(c273, 2)) ) ) ;
            const double c528 = c112 * c281;
            const double c529 = c109 * c285;
            const double c530 = c279 - 1;
            const double c531 = gammaaa * c14 * c107 * c279 * std::pow(rhoa, c530);
            const double c532 = std::pow(c17, -4);
            const double c533 = c179 * c371;
            const double c534 = c172 * c380;
            const double c535 = c150 * c298;
            const double c536 = c122 * c342;
            const double c537 = c121 * c296;
            const double c538 = c120 * c297;
            const double c539 = c119 * c292;
            const double c540 = c117 * c295;
            const double c541 = 2 * c115;
            const double c542 = 2 * c116 * c288;
            const double c543 = std::pow(c291, 2);
            const double c544 = ( c542 * c290)  / c543;
            const double c545 = (  - c541)  / c291 - c544;
            const double c546 = 2 * c118;
            const double c547 = ( c542 * c294)  / c543;
            const double c548 = c149 * c327;
            const double c549 = c140 * c341;
            const double c550 = c139 * c306;
            const double c551 = c127 * c326;
            const double c552 = c519 / c303 - ( 2 * c124 * c301 * c302)  / std::pow(c303, 2);
            const double c553 = c300 * c304 + c125 * c3 * ( c125 * c84 * c246 * std::pow(c47, c518) * c125 + c299 * c304)  + c304 * c300 + c123 * c552;
            const double c554 = c307 * c305;
            const double c555 = c553 / c128 - c554 / c309 - ( ( c126 * 2 * c310 + c554)  / c309 - ( 2 * c128 * c307 * c308)  / std::pow(c309, 2)) ;
            const double c556 = c311 * c304;
            const double c557 = c552 / c130 - c556 / c313 - ( ( c125 * 2 * c314 + c556)  / c313 - ( 2 * c130 * c311 * c312)  / std::pow(c313, 2)) ;
            const double c558 = c316 * c304 + c125 * c8 * ( c125 * c96 * c263 * std::pow(c47, c524) * c125 + c315 * c304)  + c304 * c316 + c132 * c552;
            const double c559 = c320 * c319;
            const double c560 = c137 * c323;
            const double c561 = c60 * ( c550 + c551 + c306 * c139 + c55 * 0.11125 * c553 + c551 + c550 + c326 * c127 + c49 * ( ( (  - 0.033774 * ( 10.357 * c555 + 3.6231 * c553 + 0.88026 * c557 + 0.49671 * c558) )  / c136 - c559 / c322 - ( ( c135 * 2 * ( std::pow(c134, 2) + c53 * c318)  + c559)  / c322 - ( 2 * c136 * c320 * c321)  / std::pow(c322, 2)) )  / c138 - c560 / c325 - ( ( 2 * c560)  / c325 - ( 2 * c138 * c137 * c324)  / std::pow(c325, 2)) ) ) ;
            const double c562 = c341 * c140;
            const double c563 = c330 - 1;
            const double c564 = c330 * std::pow(c57, c563);
            const double c565 = 2 * c144;
            const double c566 = ( c542 * c334)  / c543;
            const double c567 = c330 * std::pow(c59, c563);
            const double c568 = 2 * c147;
            const double c569 = ( c542 * c339)  / c543;
            const double c570 = c332 * c335 + c145 * c58 * ( c145 * c142 * c564 * c145 + c331 * c335)  + c335 * c332 + c143 * ( (  - c565)  / c291 - c566)  + c337 * c340 + c148 * c58 * ( c148 * c142 * c567 * c148 + c336 * c340)  + c340 * c337 + c146 * ( (  - c568)  / c291 - c569) ;
            const double c571 = c157 * c343;
            const double c572 = c151 * c352;
            const double c573 = c346 * c345;
            const double c574 = c155 * c349;
            const double c575 = 0.062182 * ( c571 + c572 + c343 * c157 + c67 * 0.2137 * c553 + c572 + c571 + c352 * c151 + c64 * ( ( (  - 0.062182 * ( 7.5957 * c555 + 3.5876 * c553 + 1.6382 * c557 + 0.49294 * c558) )  / c154 - c573 / c348 - ( ( c153 * 2 * ( std::pow(c152, 2) + c65 * c344)  + c573)  / c348 - ( 2 * c154 * c346 * c347)  / std::pow(c348, 2)) )  / c156 - c574 / c351 - ( ( 2 * c574)  / c351 - ( 2 * c156 * c155 * c350)  / std::pow(c351, 2)) ) ) ;
            const double c576 = c170 * c355;
            const double c577 = c160 * c369;
            const double c578 = c149 * c366;
            const double c579 = c168 * c341;
            const double c580 = c167 * c356;
            const double c581 = c161 * c365;
            const double c582 = c359 * c358;
            const double c583 = c165 * c362;
            const double c584 = c60 * ( c575 - 0.03109 * ( c580 + c581 + c356 * c167 + c73 * 0.20548 * c553 + c581 + c580 + c365 * c161 + c70 * ( ( (  - 0.03109 * ( 0.141189e2 * c555 + 6.1977 * c553 + 3.3662 * c557 + 0.62517 * c558) )  / c164 - c582 / c361 - ( ( c163 * 2 * ( std::pow(c162, 2) + c71 * c357)  + c582)  / c361 - ( 2 * c164 * c359 * c360)  / std::pow(c361, 2)) )  / c166 - c583 / c364 - ( ( 2 * c583)  / c364 - ( 2 * c166 * c165 * c363)  / std::pow(c364, 2)) ) ) ) ;
            const double c585 = c341 * c168;
            const double c586 = c175 * c378;
            const double c587 = c177 * c376;
            const double c588 = std::pow(c80, -4);
            const double c589 = 0.006 * c531;
            const double c590 = c179 * c400;
            const double c591 = c172 * c405;
            const double c592 = c150 * c386;
            const double c593 = c122 * c394;
            const double c594 = c121 * c384;
            const double c595 = c120 * c385;
            const double c596 = c119 * c382;
            const double c597 = c117 * c383;
            const double c598 = 2 * c288;
            const double c599 = c541 + c598;
            const double c600 = (  - c599)  / c291 - c544;
            const double c601 = c546 - c598;
            const double c602 = c140 * c393;
            const double c603 = c327 * c217 + c561;
            const double c604 = c602 + c548;
            const double c605 = c142 * c564 * c214;
            const double c606 = 1.9999999999999998 * c288;
            const double c607 = c565 + c606;
            const double c608 = c142 * c567 * c216;
            const double c609 = c568 - c606;
            const double c610 = c332 * c390 + c145 * c58 * ( c145 * c605 + c331 * c390)  + c335 * c388 + c143 * ( (  - c607)  / c291 - c566)  + c337 * c392 + c148 * c58 * ( c148 * c608 + c336 * c392)  + c340 * c391 + c146 * ( (  - c609)  / c291 - c569) ;
            const double c611 = c170 * c396;
            const double c612 = c160 * c398;
            const double c613 = c168 * c393;
            const double c614 = c366 * c217 + c584;
            const double c615 = c613 + c578;
            const double c616 = -0.671844e2 * c226;
            const double c617 = c175 * c403;
            const double c618 = -3 * c588 * c224;
            const double c619 = c105 * c411;
            const double c620 = 0.1355892e3 * c230;
            const double c621 = c112 * c108;
            const double c622 = c109 * c409;
            const double c623 = -3 * c532 * c228;
            const double c624 = c172 * c418;
            const double c625 = -0.671844e2 * c235;
            const double c626 = c175 * c416;
            const double c627 = c177 * c414;
            const double c628 = -3 * c588 * c233;
            const double c629 = 0.006 * c280;
            const double c630 = c172 * c423;
            const double c631 = -0.671844e2 * c244;
            const double c632 = c175 * c421;
            const double c633 = -3 * c588 * c242;
            const double c634 = ( -2 * c288)  / c291;
            const double c635 = c634 - ( c599 / c291 - ( c542 * c289)  / c543) ;
            const double c636 = c217 * c327;
            const double c637 = c140 * c474;
            const double c638 = c636 + c637 + c603;
            const double c639 = c58 * ( c214 * c605 + c331 * c471) ;
            const double c640 = ( -1.9999999999999998 * c288)  / c291;
            const double c641 = c58 * ( c216 * c608 + c336 * c473) ;
            const double c642 = c388 * c390 + c145 * c639 + c390 * c388 + c143 * ( c640 - ( c607 / c291 - ( c542 * c333)  / c543) )  + c391 * c392 + c148 * c641 + c392 * c391 + c146 * (  - ( c640 + c609 / c291 - ( c542 * c338)  / c543) ) ;
            const double c643 = 3 * ( c207 * c211 + c43 * c464) ;
            const double c644 = c217 * c366;
            const double c645 = c168 * c474;
            const double c646 = c644 + c645 + c614;
            const double c647 = c226 * c616 + c372 * c483;
            const double c648 = -2 * ( c224 * c618 + c374 * c481) ;
            const double c649 = c226 * c625 + c372 * c486;
            const double c650 = -2 * c224 * c628;
            const double c651 = c226 * c631 + c372 * c497;
            const double c652 = -2 * ( c224 * c633 + c374 * c495) ;
            const double c653 = c230 * c620 + c277 * c500;
            const double c654 = -2 * c228 * c623;
            const double c655 = c235 * c625 + c372 * c503;
            const double c656 = -2 * c233 * c628;
            const double c657 = c235 * c631 + c372 * c506;
            const double c658 = -2 * c233 * c633;
            const double c659 = c244 * c631 + c372 * c512;
            const double c660 = -2 * c242 * c633;
            const double c661 = c205 * c452;
            const double c662 = c197 * c462;
            const double c663 = c195 * c431;
            const double c664 = c184 * c450;
            const double c665 = c519 / c428 - ( 2 * c181 * c426 * c427)  / std::pow(c428, 2);
            const double c666 = c425 * c429 + c182 * c3 * ( c182 * c84 * c246 * std::pow(c22, c518) * c182 + c424 * c429)  + c429 * c425 + c180 * c665;
            const double c667 = c432 * c430;
            const double c668 = c436 * c429;
            const double c669 = c444 * c443;
            const double c670 = c193 * c447;
            const double c671 = c451 + c451 + c451 + rhob * 0.03109 * ( c663 + c664 + c431 * c195 + c29 * 0.20548 * c666 + c664 + c663 + c450 * c184 + c24 * ( ( (  - 0.03109 * ( 0.141189e2 * ( c666 / c185 - c667 / c434 - ( ( c183 * 2 * c435 + c667)  / c434 - ( 2 * c185 * c432 * c433)  / std::pow(c434, 2)) )  + 6.1977 * c666 + 3.3662 * ( c665 / c187 - c668 / c438 - ( ( c182 * 2 * c439 + c668)  / c438 - ( 2 * c187 * c436 * c437)  / std::pow(c438, 2)) )  + 0.62517 * ( c441 * c429 + c182 * c8 * ( c182 * c96 * c263 * std::pow(c22, c524) * c182 + c440 * c429)  + c429 * c441 + c189 * c665) ) )  / c192 - c669 / c446 - ( ( c191 * 2 * ( std::pow(c190, 2) + c27 * c442)  + c669)  / c446 - ( 2 * c192 * c444 * c445)  / std::pow(c446, 2)) )  / c194 - c670 / c449 - ( ( 2 * c670)  / c449 - ( 2 * c194 * c193 * c448)  / std::pow(c449, 2)) ) ) ;
            const double c672 = c203 * c456;
            const double c673 = c200 * c460;
            const double c674 = gammabb * c14 * c107 * c279 * std::pow(rhob, c530);
            const double c675 = std::pow(c34, -4);
            const double c676 = c227 * c479;
            const double c677 = c222 * c484;
            const double c678 = c218 * c469;
            const double c679 = c212 * c475;
            const double c680 = c211 * c467;
            const double c681 = c210 * c468;
            const double c682 = c209 * c464;
            const double c683 = c207 * c466;
            const double c684 = (  - 2 * c206)  / c291 - ( c542 * c463)  / c543;
            const double c685 = c388 * c471 + c214 * c639 + c471 * c388 + c143 * ( (  - 2 * c213)  / c291 - ( c542 * c470)  / c543)  + c391 * c473 + c216 * c641 + c473 * c391 + c146 * ( (  - 2 * c215)  / c291 - ( c542 * c472)  / c543) ;
            const double c686 = c220 * c476;
            const double c687 = c219 * c477;
            const double c688 = c223 * c482;
            const double c689 = c225 * c480;
            const double c690 = 0.006 * c674;
            const double c691 = c222 * c487;
            const double c692 = c223 * c485;
            const double c693 = c197 * c493;
            const double c694 = 0.1355892e3 * c239;
            const double c695 = c203 * c199;
            const double c696 = c200 * c491;
            const double c697 = -3 * c675 * c237;
            const double c698 = c222 * c498;
            const double c699 = c223 * c496;
            const double c700 = c225 * c494;
            const double c701 = 0.006 * c455;
            const double c702 = c239 * c694 + c453 * c509;
            const double c703 = -2 * c237 * c697;
            const double c704 = c15 * c499;
            const double c705 = c232 * c502;
            const double c706 = c232 * c505;
            const double c707 = c32 * c508;
            const double c708 = c241 * c511;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c514 + c515 + c276 * c114 + c20 * c527 + c515 + c514 + c287 * c105 + c13 * ( c278 * c286 + c113 * ( c113 * 0.1355892e3 * c113 + c277 * c286)  + c286 * c278 + c106 * 0.2 * ( c528 + c529 + c281 * c112 + c18 * c531 + c529 + c528 + c285 * c109 + c16 * (  - ( c283 * c284 + c111 * -2 * ( c111 * -3 * c532 * c111 + c282 * c284)  + c284 * c283 + c110 * 0.2 * c531) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c533 + c534 + c371 * c179 + c83 * ( c370 + c370 + c370 + c38 * ( ( c535 + c536 + c298 * c150 + c61 * ( c537 + c538 + c296 * c121 + c44 * ( c539 + c540 + c292 * c119 + c40 * c545 + c540 + c539 + c295 * c117 + c39 * ( (  - c546)  / c291 - c547) )  + c538 + c537 + c297 * c120 + c41 * 2 * ( 2 * c117 * c292 + c292 * c117 + c42 * c545) )  + c536 + c535 + c342 * c122 + c45 * 0.033774 * ( c548 + c549 + c327 * c149 + c561 + c549 + c548 + c562 + c56 * c570) )  / c63 - c575 + ( c576 + c577 + c355 * c170 + c75 * 4 * ( c354 * c292 + c117 * 3 * ( c117 * c121 + c43 * c292)  + c292 * c354 + c159 * c545)  + c577 + c576 + c369 * c160 + c69 * ( c578 + c579 + c366 * c149 + c584 + c579 + c578 + c585 + c74 * c570) )  / c76)  + c527)  + c534 + c533 + c380 * c172 + c78 * ( c373 * c379 + c178 * ( c178 * -0.671844e2 * c178 + c372 * c379)  + c379 * c373 + c173 * ( c586 + c587 + c378 * c175 + c79 * (  - ( c375 * c377 + c176 * -2 * ( c176 * -3 * c588 * c176 + c374 * c377)  + c377 * c375 + c174 * c589 / 2) )  + c587 + c586 + c376 * c177 + c81 * c589)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = (rhoa >= eps ? (rhob >= eps ? c590 + c591 + c371 * c227 + c83 * ( c399 + c399 + c370 + c38 * ( ( c592 + c593 + c298 * c218 + c61 * ( c594 + c595 + c296 * c211 + c44 * ( c596 + c597 + c292 * c209 + c40 * c600 + c597 + c596 + c295 * c207 + c39 * ( (  - c601)  / c291 - c547) )  + c595 + c594 + c297 * c210 + c41 * 2 * ( 2 * c117 * c382 + c292 * c207 + c42 * c600) )  + c593 + c592 + c342 * c212 + c45 * 0.033774 * ( c548 + c602 + c603 + c604 + c562 + c56 * c610) )  / c63 - c575 + ( c611 + c612 + c355 * c220 + c75 * 4 * ( c354 * c382 + c117 * 3 * ( c117 * c211 + c43 * c382)  + c292 * c395 + c159 * c600)  + c612 + c611 + c369 * c219 + c69 * ( c578 + c613 + c614 + c615 + c585 + c74 * c610) )  / c76) )  + c591 + c590 + c380 * c222 + c78 * ( c373 * c404 + c178 * ( c178 * c616 + c372 * c404)  + c379 * c401 + c173 * ( c617 + c378 * c223 + c79 * (  - ( c176 * -2 * c176 * c618 + c377 * c402) )  + c617 + c376 * c225)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c619 + c276 * c231 + c619 + c13 * ( c278 * c410 + c113 * ( c113 * c620 + c277 * c410)  + c286 * c406 + c106 * 0.2 * ( c621 + c622 + c281 * c229 + c18 * c280 + c622 + c621 + c285 * c15 + c16 * (  - ( c283 * c408 + c111 * -2 * ( c111 * c623 + c282 * c408)  + c284 * c407 + c110 * 0.2 * c280) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c624 + c371 * c236 + c624 + c78 * ( c373 * c417 + c178 * ( c178 * c625 + c372 * c417)  + c379 * c412 + c173 * ( c626 + c627 + c378 * c232 + c79 * (  - ( c375 * c415 + c176 * -2 * ( c176 * c628 + c374 * c415)  + c377 * c413 + c174 * c629 / 2) )  + c627 + c626 + c376 * c234 + c81 * c629)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = (rhoa >= eps ? (rhob >= eps ? c630 + c371 * c245 + c630 + c78 * ( c373 * c422 + c178 * ( c178 * c631 + c372 * c422)  + c379 * c419 + c173 * ( c632 + c378 * c241 + c79 * (  - ( c176 * -2 * c176 * c633 + c377 * c420) )  + c632 + c376 * c243)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = (rhoa >= eps ? (rhob >= eps ? c227 * c400 + c172 * c484 + c400 * c227 + c83 * ( c478 + c399 + c399 + c38 * ( ( c218 * c386 + c122 * c475 + c386 * c218 + c61 * ( c211 * c384 + c120 * c468 + c384 * c211 + c44 * ( c209 * c382 + c117 * c466 + c382 * c209 + c40 * c635 + c207 * c383 + c119 * c464 + c383 * c207 + c39 * (  - ( c634 + c601 / c291 - ( c542 * c293)  / c543) ) )  + c210 * c385 + c121 * c467 + c385 * c210 + c41 * 2 * ( c207 * c382 + c117 * c464 + c382 * c207 + c42 * c635) )  + c212 * c394 + c150 * c469 + c394 * c212 + c45 * 0.033774 * ( c638 + c604 + c393 * c140 + c56 * c642) )  / c63 - c575 + ( c220 * c396 + c160 * c477 + c396 * c220 + c75 * 4 * ( c395 * c382 + c117 * c643 + c382 * c395 + c159 * c635)  + c219 * c398 + c170 * c476 + c398 * c219 + c69 * ( c646 + c615 + c393 * c168 + c74 * c642) )  / c76) )  + c222 * c405 + c179 * c479 + c405 * c222 + c78 * ( c401 * c404 + c178 * c647 + c404 * c401 + c173 * ( c223 * c403 + c177 * c480 + c403 * c223 + c79 * (  - c176 * c648)  + c175 * c482)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = (rhoa >= eps ? (rhob >= eps ? c172 * c487 + c400 * c236 + c222 * c418 + c78 * ( c401 * c417 + c178 * c649 + c404 * c412 + c173 * ( c223 * c416 + c403 * c232 + c79 * (  - ( c402 * c415 + c176 * c650) )  + c225 * c414 + c175 * c485)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = (rhoa >= eps ? (rhob >= eps ? c172 * c498 + c400 * c245 + c222 * c423 + c78 * ( c401 * c422 + c178 * c651 + c404 * c419 + c173 * ( c223 * c421 + c177 * c494 + c403 * c241 + c79 * (  - c176 * c652)  + c175 * c496)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c105 * c501 + c13 * ( c406 * c410 + c113 * c653 + c410 * c406 + c106 * 0.2 * ( c229 * c108 + c109 * c499 + c108 * c229 + c15 * c409 + c409 * c15 + c16 * (  - ( c407 * c408 + c111 * c654 + c408 * c407) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c172 * c504 + c78 * ( c412 * c417 + c178 * c655 + c417 * c412 + c173 * ( c232 * c416 + c416 * c232 + c79 * (  - ( c413 * c415 + c176 * c656 + c415 * c413) )  + c234 * c414 + c175 * c502 + c414 * c234)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = (rhoa >= eps ? (rhob >= eps ? c172 * c507 + c78 * ( c412 * c422 + c178 * c657 + c417 * c419 + c173 * ( c232 * c421 + c416 * c241 + c79 * (  - ( c176 * c658 + c415 * c420) )  + c175 * c505 + c414 * c243)  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = (rhoa >= eps ? (rhob >= eps ? c172 * c513 + c78 * ( c419 * c422 + c178 * c659 + c422 * c419 + c173 * ( c241 * c421 + c421 * c241 + c79 * (  - c176 * c660)  + c175 * c511)  / 2)  : 0.) : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c661 + c662 + c452 * c205 + c37 * c671 + c662 + c661 + c462 * c197 + c31 * ( c454 * c461 + c204 * ( c204 * 0.1355892e3 * c204 + c453 * c461)  + c461 * c454 + c198 * 0.2 * ( c672 + c673 + c456 * c203 + c35 * c674 + c673 + c672 + c460 * c200 + c33 * (  - ( c458 * c459 + c202 * -2 * ( c202 * -3 * c675 * c202 + c457 * c459)  + c459 * c458 + c201 * 0.2 * c674) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c676 + c677 + c479 * c227 + c83 * ( c478 + c478 + c478 + c38 * ( ( c678 + c679 + c469 * c218 + c61 * ( c680 + c681 + c467 * c211 + c44 * ( c682 + c683 + c464 * c209 + c40 * c684 + c683 + c682 + c466 * c207 + c39 * ( (  - 2 * c208)  / c291 - ( c542 * c465)  / c543) )  + c681 + c680 + c468 * c210 + c41 * 2 * ( 2 * c207 * c464 + c464 * c207 + c42 * c684) )  + c679 + c678 + c475 * c212 + c45 * 0.033774 * ( c638 + c637 + c636 + c474 * c140 + c56 * c685) )  / c63 - c575 + ( c686 + c687 + c476 * c220 + c75 * 4 * ( c395 * c464 + c207 * c643 + c464 * c395 + c159 * c684)  + c687 + c686 + c477 * c219 + c69 * ( c646 + c645 + c644 + c474 * c168 + c74 * c685) )  / c76)  + c671)  + c677 + c676 + c484 * c222 + c78 * ( c401 * c483 + c226 * c647 + c483 * c401 + c173 * ( c688 + c689 + c482 * c223 + c79 * (  - ( c402 * c481 + c224 * c648 + c481 * c402 + c174 * c690 / 2) )  + c689 + c688 + c480 * c225 + c81 * c690)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = (rhoa >= eps ? (rhob >= eps ? c691 + c479 * c236 + c691 + c78 * ( c401 * c486 + c226 * c649 + c483 * c412 + c173 * ( c692 + c482 * c232 + c79 * (  - ( c224 * c650 + c481 * c413) )  + c692 + c480 * c234)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c693 + c452 * c240 + c693 + c31 * ( c454 * c492 + c204 * ( c204 * c694 + c453 * c492)  + c461 * c488 + c198 * 0.2 * ( c695 + c696 + c456 * c238 + c35 * c455 + c696 + c695 + c460 * c32 + c33 * (  - ( c458 * c490 + c202 * -2 * ( c202 * c697 + c457 * c490)  + c459 * c489 + c201 * 0.2 * c455) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c698 + c479 * c245 + c698 + c78 * ( c401 * c497 + c226 * c651 + c483 * c419 + c173 * ( c699 + c700 + c482 * c241 + c79 * (  - ( c402 * c495 + c224 * c652 + c481 * c420 + c174 * c701 / 2) )  + c700 + c699 + c480 * c243 + c81 * c701)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = (rhoa >= eps ? (rhob >= eps ? c222 * c504 + c78 * ( c412 * c486 + c226 * c655 + c486 * c412 + c173 * ( c232 * c485 + c485 * c232 + c79 * (  - c224 * c656)  + c223 * c502)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = (rhoa >= eps ? (rhob >= eps ? c222 * c507 + c78 * ( c412 * c497 + c226 * c657 + c486 * c419 + c173 * ( c232 * c496 + c485 * c241 + c79 * (  - ( c413 * c495 + c224 * c658) )  + c234 * c494 + c223 * c505)  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c197 * c510 + c31 * ( c488 * c492 + c204 * c702 + c492 * c488 + c198 * 0.2 * ( c238 * c199 + c200 * c508 + c199 * c238 + c32 * c491 + c491 * c32 + c33 * (  - ( c489 * c490 + c202 * c703 + c490 * c489) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c222 * c513 + c78 * ( c419 * c497 + c226 * c659 + c497 * c419 + c173 * ( c241 * c496 + c496 * c241 + c79 * (  - ( c420 * c495 + c224 * c660 + c495 * c420) )  + c243 * c494 + c223 * c511 + c494 * c243)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - c13 * ( c406 * c500 + c230 * c653 + c500 * c406 + c106 * 0.2 * ( c704 + c704 + c499 * c15 + c16 * (  - c228 * c654) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c78 * ( c412 * c503 + c235 * c655 + c503 * c412 + c173 * ( c705 + c502 * c232 + c79 * (  - c233 * c656)  + c705)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = (rhoa >= eps ? (rhob >= eps ? c78 * ( c412 * c506 + c235 * c657 + c503 * c419 + c173 * ( c706 + c502 * c241 + c79 * (  - c233 * c658)  + c706)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = (rhoa >= eps ? (rhob >= eps ? c78 * ( c419 * c506 + c235 * c659 + c506 * c419 + c173 * ( c241 * c505 + c505 * c241 + c79 * (  - c233 * c660)  + c232 * c511)  / 2)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - c31 * ( c488 * c509 + c239 * c702 + c509 * c488 + c198 * 0.2 * ( c707 + c707 + c508 * c32 + c33 * (  - c237 * c703) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c78 * ( c419 * c512 + c244 * c659 + c512 * c419 + c173 * ( c708 + c511 * c241 + c79 * (  - c242 * c660)  + c708)  / 2)  : 0.) : 0.);


            return result;
        }
    }
}

