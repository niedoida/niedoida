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
        XCFunctionalData scan_c_functional(
            double rhoa, double rhob,
            double gammaaa, double gammaab, double gammabb,
            double taua, double taub,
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
            // tau vanishes where the density does and, for a single
            // orbital, where its gradient does.  The functionals divide by
            // it, but have a limit there.
            const double eps_tau = 1e-20;
            const double Pi = 3.1415926535897932384626433832795028842;

            XCFunctionalData result;

            if (rhoa + rhob < 2 * eps)
                return result;

            const bool tau_a = taua >= eps_tau;
            const bool tau_b = taub >= eps_tau;
            taua = std::max(taua, eps_tau);
            taub = std::max(taub, eps_tau);

            // The derivatives share their subexpressions, so the variables
            // of each order serve the higher orders too.  They are computed
            // whatever the guards on the derivatives: those keep only the
            // derivatives with respect to a density below eps, a gamma below
            // eps_gamma, or a tau below eps_tau, zero, and the variables only they need may
            // come out infinite or NaN, unused.

            // Value of the functional itself

            const double c1 = rhoa + rhob;
            const double c2 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c3 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c4 = c2 * c3;
            const double c5 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c6 = std::pow(c5, 2);
            const double c7 = c6 + 1;
            const double c8 = c4 * c7;
            const double c9 = Pi * c1;
            const double c10 = 48. / c9;
            const double c11 = 1. / 3.;
            const double c12 = std::pow(c10, c11);
            const double c13 = ( 0.11125 * c12)  / 4. + 1;
            const double c14 = c12 / 4.;
            const double c15 = std::sqrt(c14);
            const double c16 = 3. / 2.;
            const double c17 = std::pow(c14, c16);
            const double c18 = std::pow(c14, 2);
            const double c19 = 0.0337738 * ( 10.357 * c15 + ( 3.6231 * c12)  / 4. + 0.88026 * c17 + 0.49671 * c18) ;
            const double c20 = 1. / c19;
            const double c21 = std::log1p(c20);
            const double c22 = c13 * c21;
            const double c23 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c24 = 4. / 3.;
            const double c25 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c26 = std::pow(c23, c24) + std::pow(c25, c24) - 2.;
            const double c27 = 0.0337738 * c22 * c26;
            const double c28 = std::pow(2., c11) - 1.;
            const double c29 = 3.4198418683227306 * c28;
            const double c30 = ( 0.21370 * c12)  / 4. + 1;
            const double c31 = 0.0621814 * ( 7.5957 * c15 + ( 3.5876 * c12)  / 4. + 1.6382 * c17 + 0.49294 * c18) ;
            const double c32 = 1. / c31;
            const double c33 = std::log1p(c32);
            const double c34 = 0.0621814 * c30 * c33;
            const double c35 = std::pow(c5, 4);
            const double c36 = ( 0.20548 * c12)  / 4. + 1;
            const double c37 = 0.0310907 * ( 14.1189 * c15 + ( 6.1977 * c12)  / 4. + 3.3662 * c17 + 0.62517 * c18) ;
            const double c38 = 1. / c37;
            const double c39 = std::log1p(c38);
            const double c40 = c34 - 0.0310907 * c36 * c39;
            const double c41 = c40 * c26;
            const double c42 = 2. * c28;
            const double c43 = ( c8 * c27)  / c29 - c34 + ( c35 * c41)  / c42;
            const double c44 = 2. / 3.;
            const double c45 = std::pow(c23, c44) + std::pow(c25, c44);
            const double c46 = c45 / 2.;
            const double c47 = std::pow(c46, 3);
            const double c48 = 0.3109069086965489e-1 * c47;
            const double c49 =  - c43 / c48;
            const double c50 = std::expm1(c49);
            const double c51 = 4. * c9;
            const double c52 = 3. / c51;
            const double c53 = std::pow(c52, c11);
            const double c54 = 0.1 * c53 + 1;
            const double c55 = std::pow(Pi, 2);
            const double c56 = 3. * c55 * c1;
            const double c57 = std::sqrt(std::pow(c56, c11) / Pi);
            const double c58 = 2. * c57 * c45;
            const double c59 = ( c1 * c58)  / 2.;
            const double c60 = std::pow(c59, -2);
            const double c61 = gammaaa + 2 * gammaab + gammabb;
            const double c62 = c60 * c61;
            const double c63 = 0.2668982024125968 * c54 * c62;
            const double c64 = 0.1778 * c53 + 1;
            const double c65 = 0.3109069086965489e-1 * c50;
            const double c66 = 4. * c64 * c65;
            const double c67 = c63 / c66;
            const double c68 =  - std::log1p(c67) / 4.;
            const double c69 = std::expm1(c68);
            const double c70 =  - c50 * c69;
            const double c71 = std::log1p(c70);
            const double c72 = c43 + 0.3109069086965489e-1 * c47 * c71;
            const double c73 = 8 * c1;
            const double c74 = taua + taub - c61 / c73;
            const double c75 = 2. * c74;
            const double c76 = 5. / 3.;
            const double c77 = std::pow(c1, c76);
            const double c78 = std::pow(c23, c76) + std::pow(c25, c76);
            const double c79 = c77 * c78;
            const double c80 = 2.8712340001881921 * c79;
            const double c81 = c75 / c80;
            const double c82 = 1 - c81;
            const double c83 = std::exp(1.5 / c82);
            const double c84 = 1.28 * c74;
            const double c85 = 2.8712340001881921 * c79 * c82;
            const double c86 = std::exp( - c84 / c85);
            const double c87 = (c81 >= 1.01 ?  - 0.7 * c83 : (0.99 >= c81 ? c86 : 0.));
            const double c88 = std::sqrt(c53);
            const double c89 = 0.0889 * c88 + 0.125541 * c53 + 1;
            const double c90 = 0.0285764 * c89;
            const double c91 = 0.0285764 / c90;
            const double c92 = std::expm1(c91);
            const double c93 = -8. / 3.;
            const double c94 = std::pow(c1, c93);
            const double c95 = 0.1337674177213004e-1 * c61 * c94;
            const double c96 =  - std::log1p(c95) / 4.;
            const double c97 = std::expm1(c96);
            const double c98 =  - c92 * c97;
            const double c99 = 0.0285764 * std::log1p(c98) - 0.0285764 / c89;
            const double c100 = 1 - ( 0.6141934409015852 * c26)  / c42;
            const double c101 = c100 * c8;
            const double c102 = c35 + std::pow(c5, 8) + 1;
            const double c103 = c101 * c102;
            const double c104 = c99 * c103 - c72;
            const double c105 = c72 + c87 * c104;
            result.e = c1 * c105;


            if (n < 1)
                return result;

            // First derivatives

            const double c106 = 2 * rhob;
            const double c107 = std::pow(c1, 2);
            const double c108 = c106 / c107;
            const double c109 = -2 * rhob;
            const double c110 = c109 / c107;
            const double c111 = c3 * c108 + c2 * c110;
            const double c112 = 2 * c5 * c108;
            const double c113 = c7 * c111 + c4 * c112;
            const double c114 = c11 - 1;
            const double c115 = c11 * std::pow(c10, c114);
            const double c116 = -48. * Pi;
            const double c117 = std::pow(c9, 2);
            const double c118 = c116 / c117;
            const double c119 = c115 * c118;
            const double c120 = ( 0.11125 * c119)  / 4.;
            const double c121 = c119 / 4.;
            const double c122 = 2 * c15;
            const double c123 = c121 / c122;
            const double c124 = c16 - 1;
            const double c125 = c16 * std::pow(c14, c124);
            const double c126 = c125 * c121;
            const double c127 = 2 * c14 * c121;
            const double c128 = 0.0337738 * ( 10.357 * c123 + ( 3.6231 * c119)  / 4. + 0.88026 * c126 + 0.49671 * c127) ;
            const double c129 =  - c128;
            const double c130 = std::pow(c19, 2);
            const double c131 = c129 / c130;
            const double c132 = c20 + 1;
            const double c133 = c131 / c132;
            const double c134 = c21 * c120 + c13 * c133;
            const double c135 = c26 * c134;
            const double c136 = c24 - 1;
            const double c137 = c24 * std::pow(c23, c136);
            const double c138 = 1.9999999999999998 * rhob;
            const double c139 = c138 / c107;
            const double c140 = c24 * std::pow(c25, c136);
            const double c141 = -1.9999999999999998 * rhob;
            const double c142 = c141 / c107;
            const double c143 = c137 * c139 + c140 * c142;
            const double c144 = 0.0337738 * ( c135 + c22 * c143) ;
            const double c145 = ( 0.2137 * c119)  / 4.;
            const double c146 = 0.0621814 * ( 7.5957 * c123 + ( 3.5876 * c119)  / 4. + 1.6382 * c126 + 0.49294 * c127) ;
            const double c147 =  - c146;
            const double c148 = std::pow(c31, 2);
            const double c149 = c147 / c148;
            const double c150 = c32 + 1;
            const double c151 = c149 / c150;
            const double c152 = 0.0621814 * ( c33 * c145 + c30 * c151) ;
            const double c153 = std::pow(c5, 3);
            const double c154 = 4 * c153 * c108;
            const double c155 = ( 0.20548 * c119)  / 4.;
            const double c156 = 0.0310907 * ( 0.141189e2 * c123 + ( 6.1977 * c119)  / 4. + 3.3662 * c126 + 0.62517 * c127) ;
            const double c157 =  - c156;
            const double c158 = std::pow(c37, 2);
            const double c159 = c157 / c158;
            const double c160 = c38 + 1;
            const double c161 = c159 / c160;
            const double c162 = c152 - 0.0310907 * ( c39 * c155 + c36 * c161) ;
            const double c163 = c26 * c162;
            const double c164 = c163 + c40 * c143;
            const double c165 = ( c27 * c113 + c8 * c144)  / c29 - c152 + ( c41 * c154 + c35 * c164)  / c42;
            const double c166 = std::pow(c46, 2);
            const double c167 = c44 - 1;
            const double c168 = c44 * std::pow(c23, c167);
            const double c169 = c44 * std::pow(c25, c167);
            const double c170 = c168 * c139 + c169 * c142;
            const double c171 = c170 / 2.;
            const double c172 = 3 * c166 * c171;
            const double c173 = std::exp(c49);
            const double c174 = 0.3109069086965489e-1 * c172;
            const double c175 = c174 * c43;
            const double c176 = std::pow(c48, 2);
            const double c177 =  - ( c165 / c48 - c175 / c176) ;
            const double c178 = c173 * c177;
            const double c179 = std::exp(c68);
            const double c180 = c11 * std::pow(c52, c114);
            const double c181 = 4. * Pi;
            const double c182 = -3. * c181;
            const double c183 = std::pow(c51, 2);
            const double c184 = c182 / c183;
            const double c185 = c180 * c184;
            const double c186 = 0.1 * c185;
            const double c187 = c62 * c186;
            const double c188 = std::pow(c59, -3);
            const double c189 = 3. * c55;
            const double c190 = ( c11 * std::pow(c56, c114) * c189)  / Pi;
            const double c191 = 2 * c57;
            const double c192 = c190 / c191;
            const double c193 = c45 * c192;
            const double c194 = 2. * ( c193 + c57 * c170) ;
            const double c195 = ( c58 + c1 * c194)  / 2.;
            const double c196 = -2 * c188 * c195;
            const double c197 = c61 * c196;
            const double c198 = 0.2668982024125968 * ( c187 + c54 * c197) ;
            const double c199 = 0.1778 * c185;
            const double c200 = c65 * c199;
            const double c201 = 0.3109069086965489e-1 * c178;
            const double c202 = 4. * ( c200 + c64 * c201) ;
            const double c203 = c202 * c63;
            const double c204 = std::pow(c66, 2);
            const double c205 = c198 / c66 - c203 / c204;
            const double c206 = c67 + 1;
            const double c207 =  - c205 / c206 / 4.;
            const double c208 = c179 * c207;
            const double c209 =  - ( c69 * c178 + c50 * c208) ;
            const double c210 = c70 + 1;
            const double c211 = c209 / c210;
            const double c212 = c165 + 0.3109069086965489e-1 * ( c71 * c172 + c47 * c211) ;
            const double c213 = -8 * c61;
            const double c214 = std::pow(c73, 2);
            const double c215 =  - c213 / c214;
            const double c216 = 2. * c215;
            const double c217 = c216 / c80;
            const double c218 = c76 - 1;
            const double c219 = c76 * std::pow(c1, c218);
            const double c220 = c78 * c219;
            const double c221 = c76 * std::pow(c23, c218);
            const double c222 = c76 * std::pow(c25, c218);
            const double c223 = c221 * c139 + c222 * c142;
            const double c224 = c220 + c77 * c223;
            const double c225 = 2.8712340001881921 * c224;
            const double c226 = c225 * c75;
            const double c227 = std::pow(c80, 2);
            const double c228 =  - ( c217 - c226 / c227) ;
            const double c229 = -1.5 * c228;
            const double c230 = std::pow(c82, 2);
            const double c231 = c229 / c230;
            const double c232 = c83 * c231;
            const double c233 = 1.28 * c215;
            const double c234 = c233 / c85;
            const double c235 = 2.8712340001881921 * ( c82 * c224 + c79 * c228) ;
            const double c236 = c235 * c84;
            const double c237 = std::pow(c85, 2);
            const double c238 =  - ( c234 - c236 / c237) ;
            const double c239 = c86 * c238;
            const double c240 = (c81 >= 1.01 ?  - 0.7 * c232 : (0.99 >= c81 ? c239 : 0.));
            const double c241 = std::exp(c91);
            const double c242 = 2 * c88;
            const double c243 = c185 / c242;
            const double c244 = 0.0889 * c243 + 0.125541 * c185;
            const double c245 = 0.0285764 * c244;
            const double c246 = -0.0285764 * c245;
            const double c247 = std::pow(c90, 2);
            const double c248 = c246 / c247;
            const double c249 = c241 * c248;
            const double c250 = std::exp(c96);
            const double c251 = c93 - 1;
            const double c252 = c93 * std::pow(c1, c251);
            const double c253 = 0.1337674177213004e-1 * c61 * c252;
            const double c254 = c95 + 1;
            const double c255 =  - c253 / c254 / 4.;
            const double c256 = c250 * c255;
            const double c257 =  - ( c97 * c249 + c92 * c256) ;
            const double c258 = c98 + 1;
            const double c259 = -0.0285764 * c244;
            const double c260 = std::pow(c89, 2);
            const double c261 = 0.0285764 * c257 / c258 - c259 / c260;
            const double c262 = c103 * c261;
            const double c263 =  - ( 0.6141934409015852 * c143)  / c42;
            const double c264 = c8 * c263 + c100 * c113;
            const double c265 = std::pow(c5, 7);
            const double c266 = c154 + 8 * c265 * c108;
            const double c267 = c102 * c264 + c101 * c266;
            const double c268 = c262 + c99 * c267 - c212;
            const double c269 = c212 + c104 * c240 + c87 * c268;
            const double c270 = -2 * rhoa;
            const double c271 = c270 / c107;
            const double c272 = 2 * rhoa;
            const double c273 = c272 / c107;
            const double c274 = c3 * c271 + c2 * c273;
            const double c275 = 2 * c5 * c271;
            const double c276 = c7 * c274 + c4 * c275;
            const double c277 = -1.9999999999999998 * rhoa;
            const double c278 = c277 / c107;
            const double c279 = 1.9999999999999998 * rhoa;
            const double c280 = c279 / c107;
            const double c281 = c137 * c278 + c140 * c280;
            const double c282 = 0.0337738 * ( c135 + c22 * c281) ;
            const double c283 = 4 * c153 * c271;
            const double c284 = c163 + c40 * c281;
            const double c285 = ( c27 * c276 + c8 * c282)  / c29 - c152 + ( c41 * c283 + c35 * c284)  / c42;
            const double c286 = c168 * c278 + c169 * c280;
            const double c287 = c286 / 2.;
            const double c288 = 3 * c166 * c287;
            const double c289 = 0.3109069086965489e-1 * c288;
            const double c290 = c289 * c43;
            const double c291 =  - ( c285 / c48 - c290 / c176) ;
            const double c292 = c173 * c291;
            const double c293 = 2. * ( c193 + c57 * c286) ;
            const double c294 = ( c58 + c1 * c293)  / 2.;
            const double c295 = -2 * c188 * c294;
            const double c296 = c61 * c295;
            const double c297 = 0.2668982024125968 * ( c187 + c54 * c296) ;
            const double c298 = 0.3109069086965489e-1 * c292;
            const double c299 = 4. * ( c200 + c64 * c298) ;
            const double c300 = c299 * c63;
            const double c301 = c297 / c66 - c300 / c204;
            const double c302 =  - c301 / c206 / 4.;
            const double c303 = c179 * c302;
            const double c304 =  - ( c69 * c292 + c50 * c303) ;
            const double c305 = c304 / c210;
            const double c306 = c285 + 0.3109069086965489e-1 * ( c71 * c288 + c47 * c305) ;
            const double c307 = c221 * c278 + c222 * c280;
            const double c308 = c220 + c77 * c307;
            const double c309 = 2.8712340001881921 * c308;
            const double c310 = c309 * c75;
            const double c311 =  - ( c217 - c310 / c227) ;
            const double c312 = -1.5 * c311;
            const double c313 = c312 / c230;
            const double c314 = c83 * c313;
            const double c315 = 2.8712340001881921 * ( c82 * c308 + c79 * c311) ;
            const double c316 = c315 * c84;
            const double c317 =  - ( c234 - c316 / c237) ;
            const double c318 = c86 * c317;
            const double c319 = (c81 >= 1.01 ?  - 0.7 * c314 : (0.99 >= c81 ? c318 : 0.));
            const double c320 =  - ( 0.6141934409015852 * c281)  / c42;
            const double c321 = c8 * c320 + c100 * c276;
            const double c322 = c283 + 8 * c265 * c271;
            const double c323 = c102 * c321 + c101 * c322;
            const double c324 = c262 + c99 * c323 - c306;
            const double c325 = c306 + c104 * c319 + c87 * c324;
            const double c326 = 0.2668982024125968 * c54 * c60;
            const double c327 = c326 / c66;
            const double c328 =  - c327 / c206 / 4.;
            const double c329 = c179 * c328;
            const double c330 =  - c50 * c329;
            const double c331 = c330 / c210;
            const double c332 = 0.3109069086965489e-1 * c47 * c331;
            const double c333 =  - 1 / c73;
            const double c334 = 2. * c333;
            const double c335 =  - c334 / c80;
            const double c336 = -1.5 * c335;
            const double c337 = c336 / c230;
            const double c338 = c83 * c337;
            const double c339 = 1.28 * c333;
            const double c340 = 2.8712340001881921 * c79 * c335;
            const double c341 = c340 * c84;
            const double c342 =  - ( c339 / c85 - c341 / c237) ;
            const double c343 = c86 * c342;
            const double c344 = (c81 >= 1.01 ?  - 0.7 * c338 : (0.99 >= c81 ? c343 : 0.));
            const double c345 = 0.1337674177213004e-1 * c94;
            const double c346 =  - c345 / c254 / 4.;
            const double c347 = c250 * c346;
            const double c348 =  - c92 * c347;
            const double c349 = 0.0285764 * c348 / c258;
            const double c350 = c103 * c349 - c332;
            const double c351 = c332 + c104 * c344 + c87 * c350;
            const double c352 = c1 * c351;
            const double c353 = 2 * c60;
            const double c354 = 0.2668982024125968 * c54 * c353;
            const double c355 = c354 / c66;
            const double c356 =  - c355 / c206 / 4.;
            const double c357 = c179 * c356;
            const double c358 =  - c50 * c357;
            const double c359 = c358 / c210;
            const double c360 = 0.3109069086965489e-1 * c47 * c359;
            const double c361 =  - 2 / c73;
            const double c362 = 2. * c361;
            const double c363 =  - c362 / c80;
            const double c364 = -1.5 * c363;
            const double c365 = c364 / c230;
            const double c366 = c83 * c365;
            const double c367 = 1.28 * c361;
            const double c368 = 2.8712340001881921 * c79 * c363;
            const double c369 = c368 * c84;
            const double c370 =  - ( c367 / c85 - c369 / c237) ;
            const double c371 = c86 * c370;
            const double c372 = (c81 >= 1.01 ?  - 0.7 * c366 : (0.99 >= c81 ? c371 : 0.));
            const double c373 = 0.1337674177213004e-1 * 2 * c94;
            const double c374 =  - c373 / c254 / 4.;
            const double c375 = c250 * c374;
            const double c376 =  - c92 * c375;
            const double c377 = 0.0285764 * c376 / c258;
            const double c378 = c103 * c377 - c360;
            const double c379 = c360 + c104 * c372 + c87 * c378;
            const double c380 =  - 2. / c80;
            const double c381 = -1.5 * c380;
            const double c382 = c381 / c230;
            const double c383 = c83 * c382;
            const double c384 = 2.8712340001881921 * c79 * c380;
            const double c385 = c384 * c84;
            const double c386 =  - ( 1.28 / c85 - c385 / c237) ;
            const double c387 = c86 * c386;
            const double c388 = (c81 >= 1.01 ?  - 0.7 * c383 : (0.99 >= c81 ? c387 : 0.));
            const double c389 = c104 * c388;
            const double c390 = c1 * c389;
            if (rhoa >= eps)
                result.de_dra = c105 + c1 * c269;
            if (rhob >= eps)
                result.de_drb = c105 + c1 * c325;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c352;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c379;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c352;
            if (tau_a)
                result.de_dta = c390;
            if (tau_b)
                result.de_dtb = c390;


            if (n < 2)
                return result;

            // Second derivatives

            const double c391 = 2 * c1;
            const double c392 = c391 * c106;
            const double c393 = std::pow(c107, 2);
            const double c394 = (  - c392)  / c393;
            const double c395 = c391 * c109;
            const double c396 = c111 * c112 + c7 * ( c108 * c110 + c3 * c394 + c110 * c108 + c2 * (  - c395)  / c393)  + c112 * c111 + c4 * 2 * ( std::pow(c108, 2) + c5 * c394) ;
            const double c397 = c114 - 1;
            const double c398 = c118 * c11 * c114 * std::pow(c10, c397) * c118 + c115 * (  - 2 * c9 * Pi * c116)  / std::pow(c117, 2);
            const double c399 = c398 / 4.;
            const double c400 = c399 / c122 - ( 2 * c123 * c121)  / std::pow(c122, 2);
            const double c401 = c121 * c16 * c124 * std::pow(c14, c124 - 1) * c121 + c125 * c399;
            const double c402 = 2 * ( std::pow(c121, 2) + c14 * c399) ;
            const double c403 = c26 * ( c120 * c133 + c21 * ( 0.11125 * c398)  / 4. + c133 * c120 + c13 * ( ( (  - 0.0337738 * ( 10.357 * c400 + ( 3.6231 * c398)  / 4. + 0.88026 * c401 + 0.49671 * c402) )  / c130 - ( 2 * c19 * c128 * c129)  / std::pow(c130, 2))  / c132 - std::pow(c131, 2) / std::pow(c132, 2)) ) ;
            const double c404 = c143 * c134;
            const double c405 = c136 - 1;
            const double c406 = c136 * std::pow(c23, c405);
            const double c407 = c391 * c138;
            const double c408 = (  - c407)  / c393;
            const double c409 = c136 * std::pow(c25, c405);
            const double c410 = c391 * c141;
            const double c411 = (  - c410)  / c393;
            const double c412 = c139 * c24 * c406 * c139 + c137 * c408 + c142 * c24 * c409 * c142 + c140 * c411;
            const double c413 = 0.0621814 * ( c145 * c151 + c33 * ( 0.2137 * c398)  / 4. + c151 * c145 + c30 * ( ( (  - 0.0621814 * ( 7.5957 * c400 + ( 3.5876 * c398)  / 4. + 1.6382 * c401 + 0.49294 * c402) )  / c148 - ( 2 * c31 * c146 * c147)  / std::pow(c148, 2))  / c150 - std::pow(c149, 2) / std::pow(c150, 2)) ) ;
            const double c414 = 4 * ( c108 * 3 * c6 * c108 + c153 * c394) ;
            const double c415 = c26 * ( c413 - 0.0310907 * ( c155 * c161 + c39 * ( 0.20548 * c398)  / 4. + c161 * c155 + c36 * ( ( (  - 0.0310907 * ( 0.141189e2 * c400 + ( 6.1977 * c398)  / 4. + 3.3662 * c401 + 0.62517 * c402) )  / c158 - ( 2 * c37 * c156 * c157)  / std::pow(c158, 2))  / c160 - std::pow(c159, 2) / std::pow(c160, 2)) ) ) ;
            const double c416 = c143 * c162;
            const double c417 = ( c113 * c144 + c27 * c396 + c144 * c113 + c8 * 0.0337738 * ( c134 * c143 + c403 + c404 + c22 * c412) )  / c29 - c413 + ( c154 * c164 + c41 * c414 + c164 * c154 + c35 * ( c162 * c143 + c415 + c416 + c40 * c412) )  / c42;
            const double c418 = c167 - 1;
            const double c419 = c167 * std::pow(c23, c418);
            const double c420 = c167 * std::pow(c25, c418);
            const double c421 = c139 * c44 * c419 * c139 + c168 * c408 + c142 * c44 * c420 * c142 + c169 * c411;
            const double c422 = 3 * ( c171 * 2 * c46 * c171 + c166 * c421 / 2.) ;
            const double c423 = c174 * c165;
            const double c424 = std::pow(c176, 2);
            const double c425 = c177 * c178 + c173 * (  - ( c417 / c48 - c423 / c176 - ( ( c43 * 0.3109069086965489e-1 * c422 + c423)  / c176 - ( 2 * c48 * c174 * c175)  / c424) ) ) ;
            const double c426 = c184 * c11 * c114 * std::pow(c52, c397) * c184 + c180 * (  - 2 * c51 * c181 * c182)  / std::pow(c183, 2);
            const double c427 = c62 * 0.1 * c426;
            const double c428 = c197 * c186;
            const double c429 = std::pow(c59, -4);
            const double c430 = c45 * ( ( c189 * c11 * c114 * std::pow(c56, c397) * c189)  / Pi / c191 - ( 2 * c192 * c190)  / std::pow(c191, 2)) ;
            const double c431 = c170 * c192;
            const double c432 = c202 * c198;
            const double c433 = c65 * 0.1778 * c426;
            const double c434 = c201 * c199;
            const double c435 = std::pow(c204, 2);
            const double c436 = std::pow(c206, 2);
            const double c437 = std::pow(c210, 2);
            const double c438 = c417 + 0.3109069086965489e-1 * ( c172 * c211 + c71 * c422 + c211 * c172 + c47 * ( (  - ( c178 * c208 + c69 * c425 + c208 * c178 + c50 * ( c207 * c208 + c179 * (  - ( ( ( 0.2668982024125968 * ( c186 * c197 + c427 + c428 + c54 * c61 * -2 * ( c195 * -3 * c429 * c195 + c188 * ( c194 + c194 + c1 * 2. * ( c192 * c170 + c430 + c431 + c57 * c421) )  / 2.) ) )  / c66 - c432 / c204 - ( ( c63 * 4. * ( c199 * c201 + c433 + c434 + c64 * 0.3109069086965489e-1 * c425)  + c432)  / c204 - ( 2 * c66 * c202 * c203)  / c435) )  / c206 - std::pow(c205, 2) / c436)  / 4.) ) ) )  / c210 - std::pow(c209, 2) / c437) ) ;
            const double c439 =  - (  - 16 * c73 * c213)  / std::pow(c214, 2);
            const double c440 = ( 2. * c439)  / c80;
            const double c441 = c225 * c216;
            const double c442 = c218 - 1;
            const double c443 = c78 * c76 * c218 * std::pow(c1, c442);
            const double c444 = c223 * c219;
            const double c445 = c218 * std::pow(c23, c442);
            const double c446 = c218 * std::pow(c25, c442);
            const double c447 = c219 * c223 + c443 + c444 + c77 * ( c139 * c76 * c445 * c139 + c221 * c408 + c142 * c76 * c446 * c142 + c222 * c411) ;
            const double c448 = std::pow(c227, 2);
            const double c449 =  - ( c440 - c441 / c227 - ( ( c75 * 2.8712340001881921 * c447 + c441)  / c227 - ( 2 * c80 * c225 * c226)  / c448) ) ;
            const double c450 = std::pow(c230, 2);
            const double c451 = ( 1.28 * c439)  / c85;
            const double c452 = c235 * c233;
            const double c453 = std::pow(c237, 2);
            const double c454 = 0.0889 * ( c426 / c242 - ( 2 * c243 * c185)  / std::pow(c242, 2))  + 0.125541 * c426;
            const double c455 = std::pow(c254, 2);
            const double c456 = std::pow(c258, 2);
            const double c457 = c103 * ( 0.0285764 * ( (  - ( c249 * c256 + c97 * ( c248 * c249 + c241 * ( ( -0.0285764 * 0.0285764 * c454)  / c247 - ( 2 * c90 * c245 * c246)  / std::pow(c247, 2)) )  + c256 * c249 + c92 * ( c255 * c256 + c250 * (  - ( ( 0.1337674177213004e-1 * c61 * c93 * c251 * std::pow(c1, c251 - 1))  / c254 - std::pow(c253, 2) / c455)  / 4.) ) ) )  / c258 - std::pow(c257, 2) / c456)  - ( ( -0.0285764 * c454)  / c260 - ( 2 * c89 * c244 * c259)  / std::pow(c260, 2)) ) ;
            const double c458 = c267 * c261;
            const double c459 = std::pow(c5, 6);
            const double c460 = 2 / c107;
            const double c461 = c460 - c392 / c393;
            const double c462 = c111 * c275 + c7 * ( c108 * c273 + c3 * c461 + c110 * c271 + c2 * (  - ( c460 + c395 / c393) ) )  + c112 * c274 + c4 * 2 * ( c108 * c271 + c5 * c461) ;
            const double c463 = c134 * c281 + c403;
            const double c464 = c24 * c406 * c278;
            const double c465 = 1.9999999999999998 / c107;
            const double c466 = c465 - c407 / c393;
            const double c467 = c24 * c409 * c280;
            const double c468 =  - ( c465 + c410 / c393) ;
            const double c469 = c139 * c464 + c137 * c466 + c142 * c467 + c140 * c468;
            const double c470 = 3 * c6 * c271;
            const double c471 = 4 * ( c108 * c470 + c153 * c461) ;
            const double c472 = c162 * c281 + c415;
            const double c473 = ( c113 * c282 + c27 * c462 + c144 * c276 + c8 * 0.0337738 * ( c463 + c404 + c22 * c469) )  / c29 - c413 + ( c154 * c284 + c41 * c471 + c164 * c283 + c35 * ( c472 + c416 + c40 * c469) )  / c42;
            const double c474 = 2 * c46 * c287;
            const double c475 = c44 * c419 * c278;
            const double c476 = c44 * c420 * c280;
            const double c477 = c139 * c475 + c168 * c466 + c142 * c476 + c169 * c468;
            const double c478 = 3 * ( c171 * c474 + c166 * c477 / 2.) ;
            const double c479 = 2 * c48 * c289;
            const double c480 = c177 * c292 + c173 * (  - ( c473 / c48 - ( c289 * c165)  / c176 - ( ( c43 * 0.3109069086965489e-1 * c478 + c174 * c285)  / c176 - ( c479 * c175)  / c424) ) ) ;
            const double c481 = c186 * c296 + c427;
            const double c482 = -3 * c429 * c294;
            const double c483 = c192 * c286 + c430;
            const double c484 = c199 * c298 + c433;
            const double c485 = 2 * c66 * c299;
            const double c486 = c473 + 0.3109069086965489e-1 * ( c172 * c305 + c71 * c478 + c211 * c288 + c47 * ( (  - ( c178 * c303 + c69 * c480 + c208 * c292 + c50 * ( c207 * c303 + c179 * (  - ( ( ( 0.2668982024125968 * ( c481 + c428 + c54 * c61 * -2 * ( c195 * c482 + c188 * ( c293 + c194 + c1 * 2. * ( c483 + c431 + c57 * c477) )  / 2.) ) )  / c66 - ( c299 * c198)  / c204 - ( ( c63 * 4. * ( c484 + c434 + c64 * 0.3109069086965489e-1 * c480)  + c202 * c297)  / c204 - ( c485 * c203)  / c435) )  / c206 - ( c301 * c205)  / c436)  / 4.) ) ) )  / c210 - ( c304 * c209)  / c437) ) ;
            const double c487 = c309 * c216;
            const double c488 = c440 - c487 / c227;
            const double c489 = c219 * c307 + c443;
            const double c490 = c76 * c445 * c278;
            const double c491 = c76 * c446 * c280;
            const double c492 = c489 + c444 + c77 * ( c139 * c490 + c221 * c466 + c142 * c491 + c222 * c468) ;
            const double c493 = 2 * c80 * c309;
            const double c494 =  - ( c488 - ( ( c75 * 2.8712340001881921 * c492 + c441)  / c227 - ( c493 * c226)  / c448) ) ;
            const double c495 = 2 * c82 * c311;
            const double c496 = c315 * c233;
            const double c497 = c451 - c496 / c237;
            const double c498 = 2 * c85 * c315;
            const double c499 = c261 * c323 + c457;
            const double c500 = 7 * c459 * c271;
            const double c501 = c186 * c60;
            const double c502 = 0.3109069086965489e-1 * ( c172 * c331 + c47 * ( (  - ( c178 * c329 + c50 * ( c207 * c329 + c179 * (  - ( ( ( 0.2668982024125968 * ( c501 + c54 * c196) )  / c66 - ( c202 * c326)  / c204)  / c206 - ( c327 * c205)  / c436)  / 4.) ) ) )  / c210 - ( c330 * c209)  / c437) ) ;
            const double c503 =  - -8 / c214;
            const double c504 = ( 2. * c503)  / c80;
            const double c505 =  - ( c504 - ( c225 * c334)  / c227) ;
            const double c506 = 2 * c82 * c335;
            const double c507 = ( 1.28 * c503)  / c85 - ( c340 * c233)  / c237;
            const double c508 = 2 * c85 * c340;
            const double c509 = c103 * 0.0285764 * ( (  - ( c249 * c347 + c92 * ( c255 * c347 + c250 * (  - ( ( 0.1337674177213004e-1 * c252)  / c254 - ( c345 * c253)  / c455)  / 4.) ) ) )  / c258 - ( c348 * c257)  / c456) ;
            const double c510 = c351 + c1 * ( c502 + c240 * c350 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c231 * c338 + c83 * ( ( -1.5 * c505)  / c230 - ( c506 * c229)  / c450) )  : (0.99 >= c81 ? c238 * c343 + c86 * (  - ( c507 - ( ( c84 * 2.8712340001881921 * ( c224 * c335 + c79 * c505)  + c235 * c339)  / c237 - ( c508 * c236)  / c453) ) )  : 0.)) + c268 * c344 + c87 * ( c509 + c267 * c349 - c502) ) ;
            const double c511 = c186 * c353;
            const double c512 = 0.3109069086965489e-1 * ( c172 * c359 + c47 * ( (  - ( c178 * c357 + c50 * ( c207 * c357 + c179 * (  - ( ( ( 0.2668982024125968 * ( c511 + c54 * 2 * c196) )  / c66 - ( c202 * c354)  / c204)  / c206 - ( c355 * c205)  / c436)  / 4.) ) ) )  / c210 - ( c358 * c209)  / c437) ) ;
            const double c513 =  - -16 / c214;
            const double c514 = ( 2. * c513)  / c80;
            const double c515 =  - ( c514 - ( c225 * c362)  / c227) ;
            const double c516 = 2 * c82 * c363;
            const double c517 = ( 1.28 * c513)  / c85 - ( c368 * c233)  / c237;
            const double c518 = 2 * c85 * c368;
            const double c519 = c103 * 0.0285764 * ( (  - ( c249 * c375 + c92 * ( c255 * c375 + c250 * (  - ( ( 0.1337674177213004e-1 * 2 * c252)  / c254 - ( c373 * c253)  / c455)  / 4.) ) ) )  / c258 - ( c376 * c257)  / c456) ;
            const double c520 =  - (  - ( 2. * c225)  / c227) ;
            const double c521 = 2 * c82 * c380;
            const double c522 = (  - c384 * c233)  / c237;
            const double c523 = 2 * c85 * c384;
            const double c524 = c389 + c1 * ( c104 * (c81 >= 1.01 ?  - 0.7 * ( c231 * c383 + c83 * ( ( -1.5 * c520)  / c230 - ( c521 * c229)  / c450) )  : (0.99 >= c81 ? c238 * c387 + c86 * (  - ( c522 - ( ( c84 * 2.8712340001881921 * ( c224 * c380 + c79 * c520)  + 1.28 * c235)  / c237 - ( c523 * c236)  / c453) ) )  : 0.)) + c268 * c388) ;
            const double c525 = (  - c391 * c270)  / c393;
            const double c526 = c274 * c275 + c7 * ( c271 * c273 + c3 * c525 + c273 * c271 + c2 * (  - c391 * c272)  / c393)  + c275 * c274 + c4 * 2 * ( std::pow(c271, 2) + c5 * c525) ;
            const double c527 = (  - c391 * c277)  / c393;
            const double c528 = (  - c391 * c279)  / c393;
            const double c529 = c278 * c464 + c137 * c527 + c280 * c467 + c140 * c528;
            const double c530 = 4 * ( c271 * c470 + c153 * c525) ;
            const double c531 = ( c276 * c282 + c27 * c526 + c282 * c276 + c8 * 0.0337738 * ( c463 + c281 * c134 + c22 * c529) )  / c29 - c413 + ( c283 * c284 + c41 * c530 + c284 * c283 + c35 * ( c472 + c281 * c162 + c40 * c529) )  / c42;
            const double c532 = c278 * c475 + c168 * c527 + c280 * c476 + c169 * c528;
            const double c533 = 3 * ( c287 * c474 + c166 * c532 / 2.) ;
            const double c534 = c289 * c285;
            const double c535 = c291 * c292 + c173 * (  - ( c531 / c48 - c534 / c176 - ( ( c43 * 0.3109069086965489e-1 * c533 + c534)  / c176 - ( c479 * c290)  / c424) ) ) ;
            const double c536 = c299 * c297;
            const double c537 = c531 + 0.3109069086965489e-1 * ( c288 * c305 + c71 * c533 + c305 * c288 + c47 * ( (  - ( c292 * c303 + c69 * c535 + c303 * c292 + c50 * ( c302 * c303 + c179 * (  - ( ( ( 0.2668982024125968 * ( c481 + c296 * c186 + c54 * c61 * -2 * ( c294 * c482 + c188 * ( c293 + c293 + c1 * 2. * ( c483 + c286 * c192 + c57 * c532) )  / 2.) ) )  / c66 - c536 / c204 - ( ( c63 * 4. * ( c484 + c298 * c199 + c64 * 0.3109069086965489e-1 * c535)  + c536)  / c204 - ( c485 * c300)  / c435) )  / c206 - std::pow(c301, 2) / c436)  / 4.) ) ) )  / c210 - std::pow(c304, 2) / c437) ) ;
            const double c538 = c489 + c307 * c219 + c77 * ( c278 * c490 + c221 * c527 + c280 * c491 + c222 * c528) ;
            const double c539 =  - ( c488 - ( ( c75 * 2.8712340001881921 * c538 + c487)  / c227 - ( c493 * c310)  / c448) ) ;
            const double c540 = 0.3109069086965489e-1 * ( c288 * c331 + c47 * ( (  - ( c292 * c329 + c50 * ( c302 * c329 + c179 * (  - ( ( ( 0.2668982024125968 * ( c501 + c54 * c295) )  / c66 - ( c299 * c326)  / c204)  / c206 - ( c327 * c301)  / c436)  / 4.) ) ) )  / c210 - ( c330 * c304)  / c437) ) ;
            const double c541 =  - ( c504 - ( c309 * c334)  / c227) ;
            const double c542 = c351 + c1 * ( c540 + c319 * c350 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c313 * c338 + c83 * ( ( -1.5 * c541)  / c230 - ( c506 * c312)  / c450) )  : (0.99 >= c81 ? c317 * c343 + c86 * (  - ( c507 - ( ( c84 * 2.8712340001881921 * ( c308 * c335 + c79 * c541)  + c315 * c339)  / c237 - ( c508 * c316)  / c453) ) )  : 0.)) + c324 * c344 + c87 * ( c509 + c323 * c349 - c540) ) ;
            const double c543 = 0.3109069086965489e-1 * ( c288 * c359 + c47 * ( (  - ( c292 * c357 + c50 * ( c302 * c357 + c179 * (  - ( ( ( 0.2668982024125968 * ( c511 + c54 * 2 * c295) )  / c66 - ( c299 * c354)  / c204)  / c206 - ( c355 * c301)  / c436)  / 4.) ) ) )  / c210 - ( c358 * c304)  / c437) ) ;
            const double c544 =  - ( c514 - ( c309 * c362)  / c227) ;
            const double c545 =  - (  - ( 2. * c309)  / c227) ;
            const double c546 = c389 + c1 * ( c104 * (c81 >= 1.01 ?  - 0.7 * ( c313 * c383 + c83 * ( ( -1.5 * c545)  / c230 - ( c521 * c312)  / c450) )  : (0.99 >= c81 ? c317 * c387 + c86 * (  - ( c522 - ( ( c84 * 2.8712340001881921 * ( c308 * c380 + c79 * c545)  + 1.28 * c315)  / c237 - ( c523 * c316)  / c453) ) )  : 0.)) + c324 * c388) ;
            const double c547 = 0.3109069086965489e-1 * c47 * ( (  - c50 * ( c328 * c329 + c179 * (  - (  - std::pow(c327, 2))  / c436 / 4.) ) )  / c210 - std::pow(c330, 2) / c437) ;
            const double c548 = c340 * c339;
            const double c549 = c1 * ( c547 + c344 * c350 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c337 * c338 + c83 * (  - c506 * c336)  / c450)  : (0.99 >= c81 ? c342 * c343 + c86 * (  - ( (  - c548)  / c237 - ( c548 / c237 - ( c508 * c341)  / c453) ) )  : 0.)) + c350 * c344 + c87 * ( c103 * 0.0285764 * ( (  - c92 * ( c346 * c347 + c250 * (  - (  - std::pow(c345, 2))  / c455 / 4.) ) )  / c258 - std::pow(c348, 2) / c456)  - c547) ) ;
            const double c550 = 0.3109069086965489e-1 * c47 * ( (  - c50 * ( c328 * c357 + c179 * (  - (  - c355 * c327)  / c436 / 4.) ) )  / c210 - ( c358 * c330)  / c437) ;
            const double c551 = c368 * c339;
            const double c552 = c340 * c367;
            const double c553 = c1 * ( c104 * (c81 >= 1.01 ?  - 0.7 * ( c337 * c383 + c83 * (  - c521 * c336)  / c450)  : (0.99 >= c81 ? c342 * c387 + c86 * (  - ( (  - c384 * c339)  / c237 - ( ( 1.28 * c340)  / c237 - ( c523 * c341)  / c453) ) )  : 0.)) + c350 * c388) ;
            const double c554 = 0.3109069086965489e-1 * c47 * ( (  - c50 * ( c356 * c357 + c179 * (  - (  - std::pow(c355, 2))  / c436 / 4.) ) )  / c210 - std::pow(c358, 2) / c437) ;
            const double c555 = c368 * c367;
            const double c556 = 0.3109069086965489e-1 * c47 * ( (  - c50 * ( c356 * c329 + c179 * (  - (  - c327 * c355)  / c436 / 4.) ) )  / c210 - ( c330 * c358)  / c437) ;
            const double c557 = c1 * ( c104 * (c81 >= 1.01 ?  - 0.7 * ( c365 * c383 + c83 * (  - c521 * c364)  / c450)  : (0.99 >= c81 ? c370 * c387 + c86 * (  - ( (  - c384 * c367)  / c237 - ( ( 1.28 * c368)  / c237 - ( c523 * c369)  / c453) ) )  : 0.)) + c378 * c388) ;
            const double c558 = c1 * c104 * (c81 >= 1.01 ?  - 0.7 * ( c382 * c383 + c83 * (  - c521 * c381)  / c450)  : (0.99 >= c81 ? c386 * c387 + c86 * (  - ( ( -1.28 * c384)  / c237 - ( ( 1.28 * c384)  / c237 - ( c523 * c385)  / c453) ) )  : 0.));
            if (rhoa >= eps)
                result.d2e_drara = c269 + c269 + c1 * ( c438 + c240 * c268 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c231 * c232 + c83 * ( ( -1.5 * c449)  / c230 - ( 2 * c82 * c228 * c229)  / c450) )  : (0.99 >= c81 ? c238 * c239 + c86 * (  - ( c451 - c452 / c237 - ( ( c84 * 2.8712340001881921 * ( c224 * c228 + c82 * c447 + c228 * c224 + c79 * c449)  + c452)  / c237 - ( 2 * c85 * c235 * c236)  / c453) ) )  : 0.)) + c268 * c240 + c87 * ( c261 * c267 + c457 + c458 + c99 * ( c264 * c266 + c102 * ( c263 * c113 + c8 * (  - ( 0.6141934409015852 * c412)  / c42)  + c113 * c263 + c100 * c396)  + c266 * c264 + c101 * ( c414 + 8 * ( c108 * 7 * c459 * c108 + c265 * c394) ) )  - c438) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c325 + c269 + c1 * ( c486 + c240 * c324 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c231 * c314 + c83 * ( ( -1.5 * c494)  / c230 - ( c495 * c229)  / c450) )  : (0.99 >= c81 ? c238 * c318 + c86 * (  - ( c497 - ( ( c84 * 2.8712340001881921 * ( c224 * c311 + c82 * c492 + c228 * c308 + c79 * c494)  + c452)  / c237 - ( c498 * c236)  / c453) ) )  : 0.)) + c268 * c319 + c87 * ( c499 + c458 + c99 * ( c264 * c322 + c102 * ( c263 * c276 + c8 * (  - ( 0.6141934409015852 * c469)  / c42)  + c113 * c320 + c100 * c462)  + c266 * c321 + c101 * ( c471 + 8 * ( c108 * c500 + c265 * c461) ) )  - c486) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c510;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c379 + c1 * ( c512 + c240 * c378 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c231 * c366 + c83 * ( ( -1.5 * c515)  / c230 - ( c516 * c229)  / c450) )  : (0.99 >= c81 ? c238 * c371 + c86 * (  - ( c517 - ( ( c84 * 2.8712340001881921 * ( c224 * c363 + c79 * c515)  + c235 * c367)  / c237 - ( c518 * c236)  / c453) ) )  : 0.)) + c268 * c372 + c87 * ( c519 + c267 * c377 - c512) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c510;
            if (rhoa >= eps && tau_a)
                result.d2e_drata = c524;
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = c524;
            if (rhob >= eps)
                result.d2e_drbrb = c325 + c325 + c1 * ( c537 + c319 * c324 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c313 * c314 + c83 * ( ( -1.5 * c539)  / c230 - ( c495 * c312)  / c450) )  : (0.99 >= c81 ? c317 * c318 + c86 * (  - ( c497 - ( ( c84 * 2.8712340001881921 * ( c308 * c311 + c82 * c538 + c311 * c308 + c79 * c539)  + c496)  / c237 - ( c498 * c316)  / c453) ) )  : 0.)) + c324 * c319 + c87 * ( c499 + c323 * c261 + c99 * ( c321 * c322 + c102 * ( c320 * c276 + c8 * (  - ( 0.6141934409015852 * c529)  / c42)  + c276 * c320 + c100 * c526)  + c322 * c321 + c101 * ( c530 + 8 * ( c271 * c500 + c265 * c525) ) )  - c537) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c542;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c379 + c1 * ( c543 + c319 * c378 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c313 * c366 + c83 * ( ( -1.5 * c544)  / c230 - ( c516 * c312)  / c450) )  : (0.99 >= c81 ? c317 * c371 + c86 * (  - ( c517 - ( ( c84 * 2.8712340001881921 * ( c308 * c363 + c79 * c544)  + c315 * c367)  / c237 - ( c518 * c316)  / c453) ) )  : 0.)) + c324 * c372 + c87 * ( c519 + c323 * c377 - c543) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c542;
            if (rhob >= eps && tau_a)
                result.d2e_drbta = c546;
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = c546;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c549;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * ( c550 + c344 * c378 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c337 * c366 + c83 * (  - c516 * c336)  / c450)  : (0.99 >= c81 ? c342 * c371 + c86 * (  - ( (  - c551)  / c237 - ( c552 / c237 - ( c518 * c341)  / c453) ) )  : 0.)) + c350 * c372 + c87 * ( c103 * 0.0285764 * ( (  - c92 * ( c346 * c375 + c250 * (  - (  - c373 * c345)  / c455 / 4.) ) )  / c258 - ( c376 * c348)  / c456)  - c550) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c549;
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = c553;
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = c553;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * ( c554 + c372 * c378 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c365 * c366 + c83 * (  - c516 * c364)  / c450)  : (0.99 >= c81 ? c370 * c371 + c86 * (  - ( (  - c555)  / c237 - ( c555 / c237 - ( c518 * c369)  / c453) ) )  : 0.)) + c378 * c372 + c87 * ( c103 * 0.0285764 * ( (  - c92 * ( c374 * c375 + c250 * (  - (  - std::pow(c373, 2))  / c455 / 4.) ) )  / c258 - std::pow(c376, 2) / c456)  - c554) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * ( c556 + c372 * c350 + c104 * (c81 >= 1.01 ?  - 0.7 * ( c365 * c338 + c83 * (  - c506 * c364)  / c450)  : (0.99 >= c81 ? c370 * c343 + c86 * (  - ( (  - c552)  / c237 - ( c551 / c237 - ( c508 * c369)  / c453) ) )  : 0.)) + c378 * c344 + c87 * ( c103 * 0.0285764 * ( (  - c92 * ( c374 * c347 + c250 * (  - (  - c345 * c373)  / c455 / 4.) ) )  / c258 - ( c348 * c376)  / c456)  - c556) ) ;
            if (std::abs(gammaab) >= eps_gamma && tau_a)
                result.d2e_dgabta = c557;
            if (std::abs(gammaab) >= eps_gamma && tau_b)
                result.d2e_dgabtb = c557;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c549;
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = c553;
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = c553;
            if (tau_a)
                result.d2e_dtata = c558;
            if (tau_a && tau_b)
                result.d2e_dtatb = c558;
            if (tau_b)
                result.d2e_dtbtb = c558;


            return result;
        }
    }
}

