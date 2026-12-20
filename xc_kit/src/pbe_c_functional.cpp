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
        XCFunctionalData pbe_c_functional(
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
            const double c20 = 1. / c19 + 1;
            const double c21 = std::log(c20);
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
            const double c32 = 1. / c31 + 1;
            const double c33 = std::log(c32);
            const double c34 = 0.0621814 * c30 * c33;
            const double c35 = std::pow(c5, 4);
            const double c36 = ( 0.20548 * c12)  / 4. + 1;
            const double c37 = 0.0310907 * ( 14.1189 * c15 + ( 6.1977 * c12)  / 4. + 3.3662 * c17 + 0.62517 * c18) ;
            const double c38 = 1. / c37 + 1;
            const double c39 = std::log(c38);
            const double c40 = c34 - 0.0310907 * c36 * c39;
            const double c41 = c40 * c26;
            const double c42 = 2. * c28;
            const double c43 = ( c8 * c27)  / c29 - c34 + ( c35 * c41)  / c42;
            const double c44 = 2. / 3.;
            const double c45 = std::pow(c23, c44) + std::pow(c25, c44);
            const double c46 = c45 / 2.;
            const double c47 = std::pow(c46, 3);
            const double c48 = 0.06672455060314922 * ( gammaaa + 2 * gammaab + gammabb) ;
            const double c49 = std::pow(Pi, 2);
            const double c50 = 3. * c49 * c1;
            const double c51 = std::sqrt(std::pow(c50, c11) / Pi);
            const double c52 = 2. * c51 * c45;
            const double c53 = ( c1 * c52)  / 2. + 1e-16;
            const double c54 = std::pow(c53, 2);
            const double c55 = 0.3109069086965489e-1 * c47;
            const double c56 = std::exp( - c43 / c55);
            const double c57 = 0.3109069086965489e-1 * ( c56 - 1) ;
            const double c58 = 4. * c54 * c57;
            const double c59 = c48 / c58;
            const double c60 = c59 + 1;
            const double c61 = c60 * c48;
            const double c62 = 0.3109069086965489e-1 * ( c59 + std::pow(c59, 2) + 1) ;
            const double c63 = 4. * c54 * c62;
            const double c64 = c61 / c63 + 1;
            const double c65 = std::log(c64);
            const double c66 = c43 + 0.3109069086965489e-1 * c47 * c65;
            result.e = c1 * c66;


            if (n < 1)
                return result;

            // First derivatives

            const double c67 = 2 * rhob;
            const double c68 = std::pow(c1, 2);
            const double c69 = c67 / c68;
            const double c70 = -2 * rhob;
            const double c71 = c70 / c68;
            const double c72 = c3 * c69 + c2 * c71;
            const double c73 = 2 * c5 * c69;
            const double c74 = c7 * c72 + c4 * c73;
            const double c75 = c11 - 1;
            const double c76 = c11 * std::pow(c10, c75);
            const double c77 = -48. * Pi;
            const double c78 = std::pow(c9, 2);
            const double c79 = c77 / c78;
            const double c80 = c76 * c79;
            const double c81 = ( 0.11125 * c80)  / 4.;
            const double c82 = c80 / 4.;
            const double c83 = 2 * c15;
            const double c84 = c82 / c83;
            const double c85 = c16 - 1;
            const double c86 = c16 * std::pow(c14, c85);
            const double c87 = c86 * c82;
            const double c88 = 2 * c14 * c82;
            const double c89 = 0.0337738 * ( 10.357 * c84 + ( 3.6231 * c80)  / 4. + 0.88026 * c87 + 0.49671 * c88) ;
            const double c90 =  - c89;
            const double c91 = std::pow(c19, 2);
            const double c92 = c90 / c91;
            const double c93 = c92 / c20;
            const double c94 = c21 * c81 + c13 * c93;
            const double c95 = c26 * c94;
            const double c96 = c24 - 1;
            const double c97 = c24 * std::pow(c23, c96);
            const double c98 = 1.9999999999999998 * rhob;
            const double c99 = c98 / c68;
            const double c100 = c24 * std::pow(c25, c96);
            const double c101 = -1.9999999999999998 * rhob;
            const double c102 = c101 / c68;
            const double c103 = c97 * c99 + c100 * c102;
            const double c104 = 0.0337738 * ( c95 + c22 * c103) ;
            const double c105 = ( 0.2137 * c80)  / 4.;
            const double c106 = 0.0621814 * ( 7.5957 * c84 + ( 3.5876 * c80)  / 4. + 1.6382 * c87 + 0.49294 * c88) ;
            const double c107 =  - c106;
            const double c108 = std::pow(c31, 2);
            const double c109 = c107 / c108;
            const double c110 = c109 / c32;
            const double c111 = 0.0621814 * ( c33 * c105 + c30 * c110) ;
            const double c112 = std::pow(c5, 3);
            const double c113 = 4 * c112 * c69;
            const double c114 = ( 0.20548 * c80)  / 4.;
            const double c115 = 0.0310907 * ( 0.141189e2 * c84 + ( 6.1977 * c80)  / 4. + 3.3662 * c87 + 0.62517 * c88) ;
            const double c116 =  - c115;
            const double c117 = std::pow(c37, 2);
            const double c118 = c116 / c117;
            const double c119 = c118 / c38;
            const double c120 = c111 - 0.0310907 * ( c39 * c114 + c36 * c119) ;
            const double c121 = c26 * c120;
            const double c122 = c121 + c40 * c103;
            const double c123 = ( c27 * c74 + c8 * c104)  / c29 - c111 + ( c41 * c113 + c35 * c122)  / c42;
            const double c124 = std::pow(c46, 2);
            const double c125 = c44 - 1;
            const double c126 = c44 * std::pow(c23, c125);
            const double c127 = c44 * std::pow(c25, c125);
            const double c128 = c126 * c99 + c127 * c102;
            const double c129 = c128 / 2.;
            const double c130 = 3 * c124 * c129;
            const double c131 = 3. * c49;
            const double c132 = ( c11 * std::pow(c50, c75) * c131)  / Pi;
            const double c133 = 2 * c51;
            const double c134 = c132 / c133;
            const double c135 = c45 * c134;
            const double c136 = 2. * ( c135 + c51 * c128) ;
            const double c137 = ( c52 + c1 * c136)  / 2.;
            const double c138 = 2 * c53 * c137;
            const double c139 = 0.3109069086965489e-1 * c130;
            const double c140 = c139 * c43;
            const double c141 = std::pow(c55, 2);
            const double c142 =  - ( c123 / c55 - c140 / c141) ;
            const double c143 = c56 * c142;
            const double c144 = 0.3109069086965489e-1 * c143;
            const double c145 = 4. * ( c57 * c138 + c54 * c144) ;
            const double c146 =  - c145 * c48;
            const double c147 = std::pow(c58, 2);
            const double c148 = c146 / c147;
            const double c149 = c48 * c148;
            const double c150 = 0.3109069086965489e-1 * ( c148 + 2 * c59 * c148) ;
            const double c151 = 4. * ( c62 * c138 + c54 * c150) ;
            const double c152 = c151 * c61;
            const double c153 = std::pow(c63, 2);
            const double c154 = c149 / c63 - c152 / c153;
            const double c155 = c154 / c64;
            const double c156 = c123 + 0.3109069086965489e-1 * ( c65 * c130 + c47 * c155) ;
            const double c157 = -2 * rhoa;
            const double c158 = c157 / c68;
            const double c159 = 2 * rhoa;
            const double c160 = c159 / c68;
            const double c161 = c3 * c158 + c2 * c160;
            const double c162 = 2 * c5 * c158;
            const double c163 = c7 * c161 + c4 * c162;
            const double c164 = -1.9999999999999998 * rhoa;
            const double c165 = c164 / c68;
            const double c166 = 1.9999999999999998 * rhoa;
            const double c167 = c166 / c68;
            const double c168 = c97 * c165 + c100 * c167;
            const double c169 = 0.0337738 * ( c95 + c22 * c168) ;
            const double c170 = 4 * c112 * c158;
            const double c171 = c121 + c40 * c168;
            const double c172 = ( c27 * c163 + c8 * c169)  / c29 - c111 + ( c41 * c170 + c35 * c171)  / c42;
            const double c173 = c126 * c165 + c127 * c167;
            const double c174 = c173 / 2.;
            const double c175 = 3 * c124 * c174;
            const double c176 = 2. * ( c135 + c51 * c173) ;
            const double c177 = ( c52 + c1 * c176)  / 2.;
            const double c178 = 2 * c53 * c177;
            const double c179 = 0.3109069086965489e-1 * c175;
            const double c180 = c179 * c43;
            const double c181 =  - ( c172 / c55 - c180 / c141) ;
            const double c182 = c56 * c181;
            const double c183 = 0.3109069086965489e-1 * c182;
            const double c184 = 4. * ( c57 * c178 + c54 * c183) ;
            const double c185 =  - c184 * c48;
            const double c186 = c185 / c147;
            const double c187 = c48 * c186;
            const double c188 = 0.3109069086965489e-1 * ( c186 + 2 * c59 * c186) ;
            const double c189 = 4. * ( c62 * c178 + c54 * c188) ;
            const double c190 = c189 * c61;
            const double c191 = c187 / c63 - c190 / c153;
            const double c192 = c191 / c64;
            const double c193 = c172 + 0.3109069086965489e-1 * ( c65 * c175 + c47 * c192) ;
            const double c194 = 0.0667245506031492 / c58;
            const double c195 = c48 * c194 + 0.0667245506031492 * c60;
            const double c196 = 0.3109069086965489e-1 * ( c194 + 2 * c59 * c194) ;
            const double c197 = 4. * c54 * c196;
            const double c198 = c197 * c61;
            const double c199 = c195 / c63 - c198 / c153;
            const double c200 = c199 / c64;
            const double c201 = 0.3109069086965489e-1 * c47 * c200;
            const double c202 = c1 * c201;
            const double c203 = 0.1334491012062984 / c58;
            const double c204 = c48 * c203 + 0.1334491012062984 * c60;
            const double c205 = 0.3109069086965489e-1 * ( c203 + 2 * c59 * c203) ;
            const double c206 = 4. * c54 * c205;
            const double c207 = c206 * c61;
            const double c208 = c204 / c63 - c207 / c153;
            const double c209 = c208 / c64;
            const double c210 = 0.3109069086965489e-1 * c47 * c209;
            if (rhoa >= eps)
                result.de_dra = c66 + c1 * c156;
            if (rhob >= eps)
                result.de_drb = c66 + c1 * c193;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c202;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c210;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c202;


            if (n < 2)
                return result;

            // Second derivatives

            const double c211 = 2 * c1;
            const double c212 = c211 * c67;
            const double c213 =  - c212;
            const double c214 = std::pow(c68, 2);
            const double c215 = c213 / c214;
            const double c216 = c211 * c70;
            const double c217 =  - c216;
            const double c218 = c217 / c214;
            const double c219 = c69 * c71 + c3 * c215 + c71 * c69 + c2 * c218;
            const double c220 = 2 * ( std::pow(c69, 2) + c5 * c215) ;
            const double c221 = c72 * c73 + c7 * c219 + c73 * c72 + c4 * c220;
            const double c222 = c75 - 1;
            const double c223 = c75 * std::pow(c10, c222);
            const double c224 = c11 * c223 * c79;
            const double c225 = 2 * c9 * Pi;
            const double c226 =  - c225 * c77;
            const double c227 = std::pow(c78, 2);
            const double c228 = c226 / c227;
            const double c229 = c79 * c224 + c76 * c228;
            const double c230 = ( 0.11125 * c229)  / 4.;
            const double c231 = c229 / 4.;
            const double c232 = 2 * c84;
            const double c233 = c232 * c82;
            const double c234 = std::pow(c83, 2);
            const double c235 = c231 / c83 - c233 / c234;
            const double c236 = c85 - 1;
            const double c237 = c85 * std::pow(c14, c236);
            const double c238 = c16 * c237 * c82;
            const double c239 = c82 * c238 + c86 * c231;
            const double c240 = 2 * ( std::pow(c82, 2) + c14 * c231) ;
            const double c241 = 0.0337738 * ( 10.357 * c235 + ( 3.6231 * c229)  / 4. + 0.88026 * c239 + 0.49671 * c240) ;
            const double c242 =  - c241;
            const double c243 = 2 * c19 * c89;
            const double c244 = c243 * c90;
            const double c245 = std::pow(c91, 2);
            const double c246 = c242 / c91 - c244 / c245;
            const double c247 = std::pow(c92, 2);
            const double c248 = std::pow(c20, 2);
            const double c249 = c246 / c20 - c247 / c248;
            const double c250 = c81 * c93 + c21 * c230 + c93 * c81 + c13 * c249;
            const double c251 = c26 * c250;
            const double c252 = c103 * c94;
            const double c253 = c96 - 1;
            const double c254 = c96 * std::pow(c23, c253);
            const double c255 = c24 * c254 * c99;
            const double c256 = c211 * c98;
            const double c257 =  - c256;
            const double c258 = c257 / c214;
            const double c259 = c96 * std::pow(c25, c253);
            const double c260 = c24 * c259 * c102;
            const double c261 = c211 * c101;
            const double c262 =  - c261;
            const double c263 = c262 / c214;
            const double c264 = c99 * c255 + c97 * c258 + c102 * c260 + c100 * c263;
            const double c265 = 0.0337738 * ( c94 * c103 + c251 + c252 + c22 * c264) ;
            const double c266 = ( 0.2137 * c229)  / 4.;
            const double c267 = 0.0621814 * ( 7.5957 * c235 + ( 3.5876 * c229)  / 4. + 1.6382 * c239 + 0.49294 * c240) ;
            const double c268 =  - c267;
            const double c269 = 2 * c31 * c106;
            const double c270 = c269 * c107;
            const double c271 = std::pow(c108, 2);
            const double c272 = c268 / c108 - c270 / c271;
            const double c273 = std::pow(c109, 2);
            const double c274 = std::pow(c32, 2);
            const double c275 = c272 / c32 - c273 / c274;
            const double c276 = 0.0621814 * ( c105 * c110 + c33 * c266 + c110 * c105 + c30 * c275) ;
            const double c277 = 3 * c6 * c69;
            const double c278 = 4 * ( c69 * c277 + c112 * c215) ;
            const double c279 = ( 0.20548 * c229)  / 4.;
            const double c280 = 0.0310907 * ( 0.141189e2 * c235 + ( 6.1977 * c229)  / 4. + 3.3662 * c239 + 0.62517 * c240) ;
            const double c281 =  - c280;
            const double c282 = 2 * c37 * c115;
            const double c283 = c282 * c116;
            const double c284 = std::pow(c117, 2);
            const double c285 = c281 / c117 - c283 / c284;
            const double c286 = std::pow(c118, 2);
            const double c287 = std::pow(c38, 2);
            const double c288 = c285 / c38 - c286 / c287;
            const double c289 = c276 - 0.0310907 * ( c114 * c119 + c39 * c279 + c119 * c114 + c36 * c288) ;
            const double c290 = c26 * c289;
            const double c291 = c103 * c120;
            const double c292 = c120 * c103 + c290 + c291 + c40 * c264;
            const double c293 = ( c74 * c104 + c27 * c221 + c104 * c74 + c8 * c265)  / c29 - c276 + ( c113 * c122 + c41 * c278 + c122 * c113 + c35 * c292)  / c42;
            const double c294 = 2 * c46 * c129;
            const double c295 = c125 - 1;
            const double c296 = c125 * std::pow(c23, c295);
            const double c297 = c44 * c296 * c99;
            const double c298 = c125 * std::pow(c25, c295);
            const double c299 = c44 * c298 * c102;
            const double c300 = c99 * c297 + c126 * c258 + c102 * c299 + c127 * c263;
            const double c301 = c300 / 2.;
            const double c302 = 3 * ( c129 * c294 + c124 * c301) ;
            const double c303 = ( c131 * c11 * c75 * std::pow(c50, c222) * c131)  / Pi;
            const double c304 = 2 * c134;
            const double c305 = c304 * c132;
            const double c306 = std::pow(c133, 2);
            const double c307 = c303 / c133 - c305 / c306;
            const double c308 = c45 * c307;
            const double c309 = c128 * c134;
            const double c310 = 2. * ( c134 * c128 + c308 + c309 + c51 * c300) ;
            const double c311 = ( c136 + c136 + c1 * c310)  / 2.;
            const double c312 = 2 * ( std::pow(c137, 2) + c53 * c311) ;
            const double c313 = c139 * c123;
            const double c314 = 0.3109069086965489e-1 * c302;
            const double c315 = c43 * c314 + c313;
            const double c316 = 2 * c55 * c139;
            const double c317 = c316 * c140;
            const double c318 = std::pow(c141, 2);
            const double c319 =  - ( c293 / c55 - c313 / c141 - ( c315 / c141 - c317 / c318) ) ;
            const double c320 = c142 * c143 + c56 * c319;
            const double c321 = 0.3109069086965489e-1 * c320;
            const double c322 = 4. * ( c138 * c144 + c57 * c312 + c144 * c138 + c54 * c321) ;
            const double c323 =  - c48 * c322;
            const double c324 = 2 * c58 * c145;
            const double c325 = c324 * c146;
            const double c326 = std::pow(c147, 2);
            const double c327 = c323 / c147 - c325 / c326;
            const double c328 = c48 * c327;
            const double c329 = c151 * c149;
            const double c330 = 0.3109069086965489e-1 * ( c327 + 2 * ( std::pow(c148, 2) + c59 * c327) ) ;
            const double c331 = 4. * ( c138 * c150 + c62 * c312 + c150 * c138 + c54 * c330) ;
            const double c332 = c61 * c331 + c329;
            const double c333 = 2 * c63 * c151;
            const double c334 = c333 * c152;
            const double c335 = std::pow(c153, 2);
            const double c336 = c328 / c63 - c329 / c153 - ( c332 / c153 - c334 / c335) ;
            const double c337 = std::pow(c154, 2);
            const double c338 = std::pow(c64, 2);
            const double c339 = c336 / c64 - c337 / c338;
            const double c340 = c293 + 0.3109069086965489e-1 * ( c130 * c155 + c65 * c302 + c155 * c130 + c47 * c339) ;
            const double c341 = 2 / c68;
            const double c342 = c341 - c212 / c214;
            const double c343 =  - ( c341 + c216 / c214) ;
            const double c344 = c69 * c160 + c3 * c342 + c71 * c158 + c2 * c343;
            const double c345 = 2 * ( c69 * c158 + c5 * c342) ;
            const double c346 = c72 * c162 + c7 * c344 + c73 * c161 + c4 * c345;
            const double c347 = c94 * c168 + c251;
            const double c348 = c24 * c254 * c165;
            const double c349 = 1.9999999999999998 / c68;
            const double c350 = c349 - c256 / c214;
            const double c351 = c24 * c259 * c167;
            const double c352 =  - ( c349 + c261 / c214) ;
            const double c353 = c99 * c348 + c97 * c350 + c102 * c351 + c100 * c352;
            const double c354 = 0.0337738 * ( c347 + c252 + c22 * c353) ;
            const double c355 = 3 * c6 * c158;
            const double c356 = 4 * ( c69 * c355 + c112 * c342) ;
            const double c357 = c120 * c168 + c290;
            const double c358 = c357 + c291 + c40 * c353;
            const double c359 = ( c74 * c169 + c27 * c346 + c104 * c163 + c8 * c354)  / c29 - c276 + ( c113 * c171 + c41 * c356 + c122 * c170 + c35 * c358)  / c42;
            const double c360 = 2 * c46 * c174;
            const double c361 = c44 * c296 * c165;
            const double c362 = c44 * c298 * c167;
            const double c363 = c99 * c361 + c126 * c350 + c102 * c362 + c127 * c352;
            const double c364 = c363 / 2.;
            const double c365 = 3 * ( c129 * c360 + c124 * c364) ;
            const double c366 = c134 * c173 + c308;
            const double c367 = 2. * ( c366 + c309 + c51 * c363) ;
            const double c368 = ( c176 + c136 + c1 * c367)  / 2.;
            const double c369 = 2 * ( c137 * c177 + c53 * c368) ;
            const double c370 = c179 * c123;
            const double c371 = 0.3109069086965489e-1 * c365;
            const double c372 = c43 * c371 + c139 * c172;
            const double c373 = 2 * c55 * c179;
            const double c374 = c373 * c140;
            const double c375 =  - ( c359 / c55 - c370 / c141 - ( c372 / c141 - c374 / c318) ) ;
            const double c376 = c142 * c182 + c56 * c375;
            const double c377 = 0.3109069086965489e-1 * c376;
            const double c378 = 4. * ( c138 * c183 + c57 * c369 + c144 * c178 + c54 * c377) ;
            const double c379 =  - c48 * c378;
            const double c380 = 2 * c58 * c184;
            const double c381 = c380 * c146;
            const double c382 = c379 / c147 - c381 / c326;
            const double c383 = c48 * c382;
            const double c384 = c189 * c149;
            const double c385 = 0.3109069086965489e-1 * ( c382 + 2 * ( c148 * c186 + c59 * c382) ) ;
            const double c386 = 4. * ( c138 * c188 + c62 * c369 + c150 * c178 + c54 * c385) ;
            const double c387 = c61 * c386 + c151 * c187;
            const double c388 = 2 * c63 * c189;
            const double c389 = c388 * c152;
            const double c390 = c383 / c63 - c384 / c153 - ( c387 / c153 - c389 / c335) ;
            const double c391 = c191 * c154;
            const double c392 = c390 / c64 - c391 / c338;
            const double c393 = c359 + 0.3109069086965489e-1 * ( c130 * c192 + c65 * c365 + c155 * c175 + c47 * c392) ;
            const double c394 =  - 0.0667245506031492 * c145;
            const double c395 = c394 / c147;
            const double c396 = 0.0667245506031492 * c148 + c48 * c395;
            const double c397 = c197 * c149;
            const double c398 = 0.3109069086965489e-1 * ( c395 + 2 * ( c148 * c194 + c59 * c395) ) ;
            const double c399 = 4. * ( c138 * c196 + c54 * c398) ;
            const double c400 = c61 * c399 + c151 * c195;
            const double c401 = 2 * c63 * c197;
            const double c402 = c401 * c152;
            const double c403 = c396 / c63 - c397 / c153 - ( c400 / c153 - c402 / c335) ;
            const double c404 = c199 * c154;
            const double c405 = c403 / c64 - c404 / c338;
            const double c406 = 0.3109069086965489e-1 * ( c130 * c200 + c47 * c405) ;
            const double c407 = c201 + c1 * c406;
            const double c408 =  - 0.1334491012062984 * c145;
            const double c409 = c408 / c147;
            const double c410 = 0.1334491012062984 * c148 + c48 * c409;
            const double c411 = c206 * c149;
            const double c412 = 0.3109069086965489e-1 * ( c409 + 2 * ( c148 * c203 + c59 * c409) ) ;
            const double c413 = 4. * ( c138 * c205 + c54 * c412) ;
            const double c414 = c61 * c413 + c151 * c204;
            const double c415 = 2 * c63 * c206;
            const double c416 = c415 * c152;
            const double c417 = c410 / c63 - c411 / c153 - ( c414 / c153 - c416 / c335) ;
            const double c418 = c208 * c154;
            const double c419 = c417 / c64 - c418 / c338;
            const double c420 = 0.3109069086965489e-1 * ( c130 * c209 + c47 * c419) ;
            const double c421 =  - c211 * c157;
            const double c422 = c421 / c214;
            const double c423 =  - c211 * c159;
            const double c424 = c423 / c214;
            const double c425 = c158 * c160 + c3 * c422 + c160 * c158 + c2 * c424;
            const double c426 = 2 * ( std::pow(c158, 2) + c5 * c422) ;
            const double c427 = c161 * c162 + c7 * c425 + c162 * c161 + c4 * c426;
            const double c428 =  - c211 * c164;
            const double c429 = c428 / c214;
            const double c430 =  - c211 * c166;
            const double c431 = c430 / c214;
            const double c432 = c165 * c348 + c97 * c429 + c167 * c351 + c100 * c431;
            const double c433 = 0.0337738 * ( c347 + c168 * c94 + c22 * c432) ;
            const double c434 = 4 * ( c158 * c355 + c112 * c422) ;
            const double c435 = c357 + c168 * c120 + c40 * c432;
            const double c436 = ( c163 * c169 + c27 * c427 + c169 * c163 + c8 * c433)  / c29 - c276 + ( c170 * c171 + c41 * c434 + c171 * c170 + c35 * c435)  / c42;
            const double c437 = c165 * c361 + c126 * c429 + c167 * c362 + c127 * c431;
            const double c438 = c437 / 2.;
            const double c439 = 3 * ( c174 * c360 + c124 * c438) ;
            const double c440 = 2. * ( c366 + c173 * c134 + c51 * c437) ;
            const double c441 = ( c176 + c176 + c1 * c440)  / 2.;
            const double c442 = 2 * ( std::pow(c177, 2) + c53 * c441) ;
            const double c443 = c179 * c172;
            const double c444 = 0.3109069086965489e-1 * c439;
            const double c445 = c43 * c444 + c443;
            const double c446 = c373 * c180;
            const double c447 =  - ( c436 / c55 - c443 / c141 - ( c445 / c141 - c446 / c318) ) ;
            const double c448 = c181 * c182 + c56 * c447;
            const double c449 = 0.3109069086965489e-1 * c448;
            const double c450 = 4. * ( c178 * c183 + c57 * c442 + c183 * c178 + c54 * c449) ;
            const double c451 =  - c48 * c450;
            const double c452 = c380 * c185;
            const double c453 = c451 / c147 - c452 / c326;
            const double c454 = c48 * c453;
            const double c455 = c189 * c187;
            const double c456 = 0.3109069086965489e-1 * ( c453 + 2 * ( std::pow(c186, 2) + c59 * c453) ) ;
            const double c457 = 4. * ( c178 * c188 + c62 * c442 + c188 * c178 + c54 * c456) ;
            const double c458 = c61 * c457 + c455;
            const double c459 = c388 * c190;
            const double c460 = c454 / c63 - c455 / c153 - ( c458 / c153 - c459 / c335) ;
            const double c461 = std::pow(c191, 2);
            const double c462 = c460 / c64 - c461 / c338;
            const double c463 = c436 + 0.3109069086965489e-1 * ( c175 * c192 + c65 * c439 + c192 * c175 + c47 * c462) ;
            const double c464 =  - 0.0667245506031492 * c184;
            const double c465 = c464 / c147;
            const double c466 = 0.0667245506031492 * c186 + c48 * c465;
            const double c467 = c197 * c187;
            const double c468 = 0.3109069086965489e-1 * ( c465 + 2 * ( c186 * c194 + c59 * c465) ) ;
            const double c469 = 4. * ( c178 * c196 + c54 * c468) ;
            const double c470 = c61 * c469 + c189 * c195;
            const double c471 = c401 * c190;
            const double c472 = c466 / c63 - c467 / c153 - ( c470 / c153 - c471 / c335) ;
            const double c473 = c199 * c191;
            const double c474 = c472 / c64 - c473 / c338;
            const double c475 = 0.3109069086965489e-1 * ( c175 * c200 + c47 * c474) ;
            const double c476 = c201 + c1 * c475;
            const double c477 =  - 0.1334491012062984 * c184;
            const double c478 = c477 / c147;
            const double c479 = 0.1334491012062984 * c186 + c48 * c478;
            const double c480 = c206 * c187;
            const double c481 = 0.3109069086965489e-1 * ( c478 + 2 * ( c186 * c203 + c59 * c478) ) ;
            const double c482 = 4. * ( c178 * c205 + c54 * c481) ;
            const double c483 = c61 * c482 + c189 * c204;
            const double c484 = c415 * c190;
            const double c485 = c479 / c63 - c480 / c153 - ( c483 / c153 - c484 / c335) ;
            const double c486 = c208 * c191;
            const double c487 = c485 / c64 - c486 / c338;
            const double c488 = 0.3109069086965489e-1 * ( c175 * c209 + c47 * c487) ;
            const double c489 = 2 * 0.0667245506031492 * c194;
            const double c490 = c197 * c195;
            const double c491 = 0.3109069086965489e-1 * 2 * std::pow(c194, 2);
            const double c492 = 4. * c54 * c491;
            const double c493 = c61 * c492 + c490;
            const double c494 = c401 * c198;
            const double c495 = c489 / c63 - c490 / c153 - ( c493 / c153 - c494 / c335) ;
            const double c496 = std::pow(c199, 2);
            const double c497 = c495 / c64 - c496 / c338;
            const double c498 = 0.3109069086965489e-1 * c47 * c497;
            const double c499 = c1 * c498;
            const double c500 = 0.1334491012062984 * c194;
            const double c501 = 0.0667245506031492 * c203;
            const double c502 = c500 + c501;
            const double c503 = c206 * c195;
            const double c504 = 0.3109069086965489e-1 * 2 * c194 * c203;
            const double c505 = 4. * c54 * c504;
            const double c506 = c197 * c204;
            const double c507 = c61 * c505 + c506;
            const double c508 = c415 * c198;
            const double c509 = c502 / c63 - c503 / c153 - ( c507 / c153 - c508 / c335) ;
            const double c510 = c208 * c199;
            const double c511 = c509 / c64 - c510 / c338;
            const double c512 = 0.3109069086965489e-1 * c47 * c511;
            const double c513 = 2 * 0.1334491012062984 * c203;
            const double c514 = c206 * c204;
            const double c515 = 0.3109069086965489e-1 * 2 * std::pow(c203, 2);
            const double c516 = 4. * c54 * c515;
            const double c517 = c61 * c516 + c514;
            const double c518 = c415 * c207;
            const double c519 = c513 / c63 - c514 / c153 - ( c517 / c153 - c518 / c335) ;
            const double c520 = std::pow(c208, 2);
            const double c521 = c519 / c64 - c520 / c338;
            const double c522 = 0.3109069086965489e-1 * c47 * c521;
            const double c523 = c501 + c500;
            const double c524 = 0.3109069086965489e-1 * 2 * c203 * c194;
            const double c525 = 4. * c54 * c524;
            const double c526 = c61 * c525 + c503;
            const double c527 = c401 * c207;
            const double c528 = c523 / c63 - c506 / c153 - ( c526 / c153 - c527 / c335) ;
            const double c529 = c199 * c208;
            const double c530 = c528 / c64 - c529 / c338;
            const double c531 = 0.3109069086965489e-1 * c47 * c530;
            if (rhoa >= eps)
                result.d2e_drara = c156 + c156 + c1 * c340;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c193 + c156 + c1 * c393;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c407;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c210 + c1 * c420;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c407;
            if (rhob >= eps)
                result.d2e_drbrb = c193 + c193 + c1 * c463;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c476;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c210 + c1 * c488;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c476;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c499;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * c512;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c499;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * c522;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * c531;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c499;


            if (n < 3)
                return result;

            // Third derivatives

            const double c532 = c104 * c221;
            const double c533 = c74 * c265;
            const double c534 = c73 * c219;
            const double c535 = c72 * c220;
            const double c536 = c71 * c215;
            const double c537 = c69 * c218;
            const double c538 = 2 * c67;
            const double c539 = 2 * c68 * c211;
            const double c540 = std::pow(c214, 2);
            const double c541 = ( c539 * c213)  / c540;
            const double c542 = (  - c538)  / c214 - c541;
            const double c543 = 2 * c70;
            const double c544 = ( c539 * c217)  / c540;
            const double c545 = c103 * c250;
            const double c546 = c94 * c264;
            const double c547 = c93 * c230;
            const double c548 = c81 * c249;
            const double c549 = c222 - 1;
            const double c550 = c224 * c228 + c79 * c11 * ( c79 * c75 * c222 * std::pow(c10, c549) * c79 + c223 * c228)  + c228 * c224 + c76 * ( (  - c77 * 2 * c49)  / c227 - ( 2 * c78 * c225 * c226)  / std::pow(c227, 2)) ;
            const double c551 = c550 / 4.;
            const double c552 = c232 * c231;
            const double c553 = c551 / c83 - c552 / c234 - ( ( c82 * 2 * c235 + c552)  / c234 - ( 2 * c83 * c232 * c233)  / std::pow(c234, 2)) ;
            const double c554 = c238 * c231 + c82 * c16 * ( c82 * c85 * c236 * std::pow(c14, c236 - 1) * c82 + c237 * c231)  + c231 * c238 + c86 * c551;
            const double c555 = 2 * ( 2 * c82 * c231 + c231 * c82 + c14 * c551) ;
            const double c556 = c243 * c242;
            const double c557 = c92 * c246;
            const double c558 = c26 * ( c547 + c548 + c230 * c93 + c21 * ( 0.11125 * c550)  / 4. + c548 + c547 + c249 * c81 + c13 * ( ( (  - 0.0337738 * ( 10.357 * c553 + ( 3.6231 * c550)  / 4. + 0.88026 * c554 + 0.49671 * c555) )  / c91 - c556 / c245 - ( ( c90 * 2 * ( std::pow(c89, 2) + c19 * c241)  + c556)  / c245 - ( 2 * c91 * c243 * c244)  / std::pow(c245, 2)) )  / c20 - c557 / c248 - ( ( 2 * c557)  / c248 - ( 2 * c20 * c92 * c247)  / std::pow(c248, 2)) ) ) ;
            const double c559 = c264 * c94;
            const double c560 = c253 - 1;
            const double c561 = c253 * std::pow(c23, c560);
            const double c562 = 2 * c98;
            const double c563 = ( c539 * c257)  / c540;
            const double c564 = (  - c562)  / c214 - c563;
            const double c565 = c253 * std::pow(c25, c560);
            const double c566 = 2 * c101;
            const double c567 = ( c539 * c262)  / c540;
            const double c568 = (  - c566)  / c214 - c567;
            const double c569 = c255 * c258 + c99 * c24 * ( c99 * c96 * c561 * c99 + c254 * c258)  + c258 * c255 + c97 * c564 + c260 * c263 + c102 * c24 * ( c102 * c96 * c565 * c102 + c259 * c263)  + c263 * c260 + c100 * c568;
            const double c570 = c110 * c266;
            const double c571 = c105 * c275;
            const double c572 = c269 * c268;
            const double c573 = c109 * c272;
            const double c574 = 0.0621814 * ( c570 + c571 + c266 * c110 + c33 * ( 0.2137 * c550)  / 4. + c571 + c570 + c275 * c105 + c30 * ( ( (  - 0.0621814 * ( 7.5957 * c553 + ( 3.5876 * c550)  / 4. + 1.6382 * c554 + 0.49294 * c555) )  / c108 - c572 / c271 - ( ( c107 * 2 * ( std::pow(c106, 2) + c31 * c267)  + c572)  / c271 - ( 2 * c108 * c269 * c270)  / std::pow(c271, 2)) )  / c32 - c573 / c274 - ( ( 2 * c573)  / c274 - ( 2 * c32 * c109 * c273)  / std::pow(c274, 2)) ) ) ;
            const double c575 = c122 * c278;
            const double c576 = c113 * c292;
            const double c577 = c103 * c289;
            const double c578 = c120 * c264;
            const double c579 = c119 * c279;
            const double c580 = c114 * c288;
            const double c581 = c282 * c281;
            const double c582 = c118 * c285;
            const double c583 = c26 * ( c574 - 0.0310907 * ( c579 + c580 + c279 * c119 + c39 * ( 0.20548 * c550)  / 4. + c580 + c579 + c288 * c114 + c36 * ( ( (  - 0.0310907 * ( 0.141189e2 * c553 + ( 6.1977 * c550)  / 4. + 3.3662 * c554 + 0.62517 * c555) )  / c117 - c581 / c284 - ( ( c116 * 2 * ( std::pow(c115, 2) + c37 * c280)  + c581)  / c284 - ( 2 * c117 * c282 * c283)  / std::pow(c284, 2)) )  / c38 - c582 / c287 - ( ( 2 * c582)  / c287 - ( 2 * c38 * c118 * c286)  / std::pow(c287, 2)) ) ) ) ;
            const double c584 = c264 * c120;
            const double c585 = ( c532 + c533 + c221 * c104 + c27 * ( c534 + c535 + c219 * c73 + c7 * ( c536 + c537 + c215 * c71 + c3 * c542 + c537 + c536 + c218 * c69 + c2 * ( (  - c543)  / c214 - c544) )  + c535 + c534 + c220 * c72 + c4 * 2 * ( 2 * c69 * c215 + c215 * c69 + c5 * c542) )  + c533 + c532 + c265 * c74 + c8 * 0.0337738 * ( c545 + c546 + c250 * c103 + c558 + c546 + c545 + c559 + c22 * c569) )  / c29 - c574 + ( c575 + c576 + c278 * c122 + c41 * 4 * ( c277 * c215 + c69 * 3 * ( c69 * c73 + c6 * c215)  + c215 * c277 + c112 * c542)  + c576 + c575 + c292 * c113 + c35 * ( c577 + c578 + c289 * c103 + c583 + c578 + c577 + c584 + c40 * c569) )  / c42;
            const double c586 = c155 * c302;
            const double c587 = c130 * c339;
            const double c588 = c295 - 1;
            const double c589 = c295 * std::pow(c23, c588);
            const double c590 = c295 * std::pow(c25, c588);
            const double c591 = c297 * c258 + c99 * c44 * ( c99 * c125 * c589 * c99 + c296 * c258)  + c258 * c297 + c126 * c564 + c299 * c263 + c102 * c44 * ( c102 * c125 * c590 * c102 + c298 * c263)  + c263 * c299 + c127 * c568;
            const double c592 = 3 * ( c294 * c301 + c129 * 2 * ( std::pow(c129, 2) + c46 * c301)  + c301 * c294 + c124 * c591 / 2.) ;
            const double c593 = c144 * c312;
            const double c594 = c138 * c321;
            const double c595 = c128 * c307;
            const double c596 = c134 * c300;
            const double c597 = c304 * c303;
            const double c598 = c45 * ( ( c131 * c11 * c131 * c75 * c222 * std::pow(c50, c549) * c131)  / Pi / c133 - c597 / c306 - ( ( c132 * 2 * c307 + c597)  / c306 - ( 2 * c133 * c304 * c305)  / std::pow(c306, 2)) ) ;
            const double c599 = c300 * c134;
            const double c600 = 2 * ( 2 * c137 * c311 + c311 * c137 + c53 * ( c310 + c310 + c310 + c1 * 2. * ( c595 + c596 + c307 * c128 + c598 + c596 + c595 + c599 + c51 * c591) )  / 2.) ;
            const double c601 = c139 * c293;
            const double c602 = c123 * c314 + c601;
            const double c603 = c316 * c315;
            const double c604 = std::pow(c318, 2);
            const double c605 = c324 * c323;
            const double c606 = std::pow(c326, 2);
            const double c607 = (  - c48 * 4. * ( c593 + c594 + c312 * c144 + c57 * c600 + c594 + c593 + c321 * c138 + c54 * 0.3109069086965489e-1 * ( c143 * c319 + c142 * c320 + c319 * c143 + c56 * (  - ( c585 / c55 - c601 / c141 - ( c602 / c141 - ( c316 * c313)  / c318)  - ( ( c314 * c123 + c43 * 0.3109069086965489e-1 * c592 + c602)  / c141 - c603 / c318 - ( ( c140 * 2 * ( std::pow(c139, 2) + c55 * c314)  + c603)  / c318 - ( 2 * c141 * c316 * c317)  / c604) ) ) ) ) ) )  / c147 - c605 / c326 - ( ( c146 * 2 * ( std::pow(c145, 2) + c58 * c322)  + c605)  / c326 - ( 2 * c147 * c324 * c325)  / c606) ;
            const double c608 = c151 * c328;
            const double c609 = c149 * c331 + c608;
            const double c610 = c150 * c312;
            const double c611 = c138 * c330;
            const double c612 = c333 * c332;
            const double c613 = std::pow(c335, 2);
            const double c614 = c154 * c336;
            const double c615 = std::pow(c338, 2);
            const double c616 = c104 * c346;
            const double c617 = c74 * c354;
            const double c618 = c73 * c344;
            const double c619 = c72 * c345;
            const double c620 = c71 * c342;
            const double c621 = c69 * c343;
            const double c622 = 2 * c211;
            const double c623 = c538 + c622;
            const double c624 = (  - c623)  / c214 - c541;
            const double c625 = c543 - c622;
            const double c626 = c94 * c353;
            const double c627 = c250 * c168 + c558;
            const double c628 = c626 + c545;
            const double c629 = c96 * c561 * c165;
            const double c630 = 1.9999999999999998 * c211;
            const double c631 = c562 + c630;
            const double c632 = (  - c631)  / c214 - c563;
            const double c633 = c96 * c565 * c167;
            const double c634 = c566 - c630;
            const double c635 = (  - c634)  / c214 - c567;
            const double c636 = c255 * c350 + c99 * c24 * ( c99 * c629 + c254 * c350)  + c258 * c348 + c97 * c632 + c260 * c352 + c102 * c24 * ( c102 * c633 + c259 * c352)  + c263 * c351 + c100 * c635;
            const double c637 = c122 * c356;
            const double c638 = c113 * c358;
            const double c639 = c120 * c353;
            const double c640 = c289 * c168 + c583;
            const double c641 = c639 + c577;
            const double c642 = ( c616 + c617 + c221 * c169 + c27 * ( c618 + c619 + c219 * c162 + c7 * ( c620 + c621 + c215 * c160 + c3 * c624 + c621 + c620 + c218 * c158 + c2 * ( (  - c625)  / c214 - c544) )  + c619 + c618 + c220 * c161 + c4 * 2 * ( 2 * c69 * c342 + c215 * c158 + c5 * c624) )  + c617 + c616 + c265 * c163 + c8 * 0.0337738 * ( c545 + c626 + c627 + c628 + c559 + c22 * c636) )  / c29 - c574 + ( c637 + c638 + c278 * c171 + c41 * 4 * ( c277 * c342 + c69 * 3 * ( c69 * c162 + c6 * c342)  + c215 * c355 + c112 * c624)  + c638 + c637 + c292 * c170 + c35 * ( c577 + c639 + c640 + c641 + c584 + c40 * c636) )  / c42;
            const double c643 = c155 * c365;
            const double c644 = c130 * c392;
            const double c645 = c125 * c589 * c165;
            const double c646 = c125 * c590 * c167;
            const double c647 = c297 * c350 + c99 * c44 * ( c99 * c645 + c296 * c350)  + c258 * c361 + c126 * c632 + c299 * c352 + c102 * c44 * ( c102 * c646 + c298 * c352)  + c263 * c362 + c127 * c635;
            const double c648 = 3 * ( c294 * c364 + c129 * 2 * ( c129 * c174 + c46 * c364)  + c301 * c360 + c124 * c647 / 2.) ;
            const double c649 = c144 * c369;
            const double c650 = c138 * c377;
            const double c651 = c134 * c363;
            const double c652 = c307 * c173 + c598;
            const double c653 = c651 + c595;
            const double c654 = 2 * ( 2 * c137 * c368 + c311 * c177 + c53 * ( c367 + c367 + c310 + c1 * 2. * ( c595 + c651 + c652 + c653 + c599 + c51 * c647) )  / 2.) ;
            const double c655 = c123 * c371 + c139 * c359;
            const double c656 = 2 * c141 * c373;
            const double c657 = 2 * c147 * c380;
            const double c658 = (  - c48 * 4. * ( c649 + c650 + c312 * c183 + c57 * c654 + c650 + c649 + c321 * c178 + c54 * 0.3109069086965489e-1 * ( c143 * c375 + c142 * c376 + c319 * c182 + c56 * (  - ( c642 / c55 - ( c179 * c293)  / c141 - ( c655 / c141 - ( c373 * c313)  / c318)  - ( ( c314 * c172 + c43 * 0.3109069086965489e-1 * c648 + c655)  / c141 - ( c373 * c315)  / c318 - ( ( c140 * 2 * ( c139 * c179 + c55 * c371)  + c316 * c372)  / c318 - ( c656 * c317)  / c604) ) ) ) ) ) )  / c147 - ( c380 * c323)  / c326 - ( ( c146 * 2 * ( c145 * c184 + c58 * c378)  + c324 * c379)  / c326 - ( c657 * c325)  / c606) ;
            const double c659 = c149 * c386 + c151 * c383;
            const double c660 = c150 * c369;
            const double c661 = c138 * c385;
            const double c662 = 2 * c153 * c388;
            const double c663 = 2 * c64 * c191;
            const double c664 = c130 * c405;
            const double c665 = (  - 0.0667245506031492 * c322)  / c147 - ( c324 * c394)  / c326;
            const double c666 = c149 * c399 + c151 * c396;
            const double c667 = c138 * c398;
            const double c668 = 2 * c153 * c401;
            const double c669 = 2 * c64 * c199;
            const double c670 = c406 + c406 + c1 * 0.3109069086965489e-1 * ( c664 + c302 * c200 + c664 + c47 * ( ( ( 0.0667245506031492 * c327 + c48 * c665)  / c63 - ( c197 * c328)  / c153 - ( c666 / c153 - ( c401 * c329)  / c335)  - ( ( c331 * c195 + c61 * 4. * ( c667 + c312 * c196 + c667 + c54 * 0.3109069086965489e-1 * ( c665 + 2 * ( 2 * c148 * c395 + c327 * c194 + c59 * c665) ) )  + c666)  / c153 - ( c401 * c332)  / c335 - ( ( c152 * 2 * ( c151 * c197 + c63 * c399)  + c333 * c400)  / c335 - ( c668 * c334)  / c613) ) )  / c64 - ( c199 * c336)  / c338 - ( ( 2 * c154 * c403)  / c338 - ( c669 * c337)  / c615) ) ) ;
            const double c671 = c130 * c419;
            const double c672 = (  - 0.1334491012062984 * c322)  / c147 - ( c324 * c408)  / c326;
            const double c673 = c149 * c413 + c151 * c410;
            const double c674 = c138 * c412;
            const double c675 = 2 * c153 * c415;
            const double c676 = 2 * c64 * c208;
            const double c677 = ( -2 * c211)  / c214;
            const double c678 = c677 - ( c623 / c214 - ( c539 * c212)  / c540) ;
            const double c679 = c168 * c250;
            const double c680 = c94 * c432;
            const double c681 = c679 + c680 + c627;
            const double c682 = c24 * ( c165 * c629 + c254 * c429) ;
            const double c683 = ( -1.9999999999999998 * c211)  / c214;
            const double c684 = c683 - ( c631 / c214 - ( c539 * c256)  / c540) ;
            const double c685 = c24 * ( c167 * c633 + c259 * c431) ;
            const double c686 =  - ( c683 + c634 / c214 - ( c539 * c261)  / c540) ;
            const double c687 = c348 * c350 + c99 * c682 + c350 * c348 + c97 * c684 + c351 * c352 + c102 * c685 + c352 * c351 + c100 * c686;
            const double c688 = 3 * ( c158 * c162 + c6 * c422) ;
            const double c689 = c168 * c289;
            const double c690 = c120 * c432;
            const double c691 = c689 + c690 + c640;
            const double c692 = ( c169 * c346 + c74 * c433 + c346 * c169 + c27 * ( c162 * c344 + c72 * c426 + c344 * c162 + c7 * ( c160 * c342 + c69 * c424 + c342 * c160 + c3 * c678 + c158 * c343 + c71 * c422 + c343 * c158 + c2 * (  - ( c677 + c625 / c214 - ( c539 * c216)  / c540) ) )  + c161 * c345 + c73 * c425 + c345 * c161 + c4 * 2 * ( c158 * c342 + c69 * c422 + c342 * c158 + c5 * c678) )  + c163 * c354 + c104 * c427 + c354 * c163 + c8 * 0.0337738 * ( c681 + c628 + c353 * c94 + c22 * c687) )  / c29 - c574 + ( c171 * c356 + c113 * c435 + c356 * c171 + c41 * 4 * ( c355 * c342 + c69 * c688 + c342 * c355 + c112 * c678)  + c170 * c358 + c122 * c434 + c358 * c170 + c35 * ( c691 + c641 + c353 * c120 + c40 * c687) )  / c42;
            const double c693 = 2 * ( std::pow(c174, 2) + c46 * c438) ;
            const double c694 = c44 * ( c165 * c645 + c296 * c429) ;
            const double c695 = c44 * ( c167 * c646 + c298 * c431) ;
            const double c696 = c361 * c350 + c99 * c694 + c350 * c361 + c126 * c684 + c362 * c352 + c102 * c695 + c352 * c362 + c127 * c686;
            const double c697 = 3 * ( c360 * c364 + c129 * c693 + c364 * c360 + c124 * c696 / 2.) ;
            const double c698 = c173 * c307;
            const double c699 = c134 * c437;
            const double c700 = c698 + c699 + c652;
            const double c701 = 2 * ( c177 * c368 + c137 * c441 + c368 * c177 + c53 * ( c440 + c367 + c367 + c1 * 2. * ( c700 + c653 + c363 * c134 + c51 * c696) )  / 2.) ;
            const double c702 = c179 * c359;
            const double c703 = c373 * c372;
            const double c704 = 2 * ( std::pow(c179, 2) + c55 * c444) ;
            const double c705 = c380 * c379;
            const double c706 = 2 * ( std::pow(c184, 2) + c58 * c450) ;
            const double c707 = (  - c48 * 4. * ( c183 * c369 + c138 * c449 + c369 * c183 + c57 * c701 + c178 * c377 + c144 * c442 + c377 * c178 + c54 * 0.3109069086965489e-1 * ( c182 * c375 + c142 * c448 + c375 * c182 + c56 * (  - ( c692 / c55 - c702 / c141 - ( ( c123 * c444 + c702)  / c141 - ( c373 * c370)  / c318)  - ( ( c371 * c172 + c43 * 0.3109069086965489e-1 * c697 + c172 * c371 + c139 * c436)  / c141 - c703 / c318 - ( ( c140 * c704 + c703)  / c318 - ( c656 * c374)  / c604) ) ) ) ) ) )  / c147 - c705 / c326 - ( ( c146 * c706 + c705)  / c326 - ( c657 * c381)  / c606) ;
            const double c708 = c189 * c383;
            const double c709 = c388 * c387;
            const double c710 = 2 * ( std::pow(c189, 2) + c63 * c457) ;
            const double c711 = c191 * c390;
            const double c712 = (  - 0.0667245506031492 * c378)  / c147 - ( c380 * c394)  / c326;
            const double c713 = 2 * ( c189 * c197 + c63 * c469) ;
            const double c714 = c475 + c406 + c1 * 0.3109069086965489e-1 * ( c130 * c474 + c365 * c200 + c175 * c405 + c47 * ( ( ( 0.0667245506031492 * c382 + c48 * c712)  / c63 - ( c197 * c383)  / c153 - ( ( c149 * c469 + c189 * c396)  / c153 - ( c401 * c384)  / c335)  - ( ( c386 * c195 + c61 * 4. * ( c138 * c468 + c369 * c196 + c178 * c398 + c54 * 0.3109069086965489e-1 * ( c712 + 2 * ( c186 * c395 + c148 * c465 + c382 * c194 + c59 * c712) ) )  + c187 * c399 + c151 * c466)  / c153 - ( c401 * c387)  / c335 - ( ( c152 * c713 + c388 * c400)  / c335 - ( c668 * c389)  / c613) ) )  / c64 - ( c199 * c390)  / c338 - ( ( c154 * c472 + c191 * c403)  / c338 - ( c669 * c391)  / c615) ) ) ;
            const double c715 = (  - 0.1334491012062984 * c378)  / c147 - ( c380 * c408)  / c326;
            const double c716 = 2 * ( c189 * c206 + c63 * c482) ;
            const double c717 = c197 * c396;
            const double c718 = c401 * c400;
            const double c719 = 2 * ( std::pow(c197, 2) + c63 * c492) ;
            const double c720 = c199 * c403;
            const double c721 = c498 + c1 * 0.3109069086965489e-1 * ( c130 * c497 + c47 * ( ( ( 2 * 0.0667245506031492 * c395)  / c63 - c717 / c153 - ( ( c149 * c492 + c717)  / c153 - ( c401 * c397)  / c335)  - ( ( c399 * c195 + c61 * 4. * ( c138 * c491 + c54 * 0.3109069086965489e-1 * 2 * ( c194 * c395 + c395 * c194) )  + c195 * c399 + c151 * c489)  / c153 - c718 / c335 - ( ( c152 * c719 + c718)  / c335 - ( c668 * c402)  / c613) ) )  / c64 - c720 / c338 - ( ( c154 * c495 + c720)  / c338 - ( c669 * c404)  / c615) ) ) ;
            const double c722 = 0.0667245506031492 * c409;
            const double c723 = 0.1334491012062984 * c395;
            const double c724 = c206 * c396;
            const double c725 = c197 * c410;
            const double c726 = c415 * c400;
            const double c727 = 2 * ( c197 * c206 + c63 * c505) ;
            const double c728 = c401 * c414;
            const double c729 = c208 * c403;
            const double c730 = c199 * c417;
            const double c731 = c206 * c410;
            const double c732 = c415 * c414;
            const double c733 = 2 * ( std::pow(c206, 2) + c63 * c516) ;
            const double c734 = c208 * c417;
            const double c735 = 2 * ( c206 * c197 + c63 * c525) ;
            const double c736 = c169 * c427;
            const double c737 = c163 * c433;
            const double c738 = c162 * c425;
            const double c739 = c161 * c426;
            const double c740 = c160 * c422;
            const double c741 = c158 * c424;
            const double c742 = (  - 2 * c157)  / c214 - ( c539 * c421)  / c540;
            const double c743 = (  - 2 * c164)  / c214 - ( c539 * c428)  / c540;
            const double c744 = (  - 2 * c166)  / c214 - ( c539 * c430)  / c540;
            const double c745 = c348 * c429 + c165 * c682 + c429 * c348 + c97 * c743 + c351 * c431 + c167 * c685 + c431 * c351 + c100 * c744;
            const double c746 = c171 * c434;
            const double c747 = c170 * c435;
            const double c748 = ( c736 + c737 + c427 * c169 + c27 * ( c738 + c739 + c425 * c162 + c7 * ( c740 + c741 + c422 * c160 + c3 * c742 + c741 + c740 + c424 * c158 + c2 * ( (  - 2 * c159)  / c214 - ( c539 * c423)  / c540) )  + c739 + c738 + c426 * c161 + c4 * 2 * ( 2 * c158 * c422 + c422 * c158 + c5 * c742) )  + c737 + c736 + c433 * c163 + c8 * 0.0337738 * ( c681 + c680 + c679 + c432 * c94 + c22 * c745) )  / c29 - c574 + ( c746 + c747 + c434 * c171 + c41 * 4 * ( c355 * c422 + c158 * c688 + c422 * c355 + c112 * c742)  + c747 + c746 + c435 * c170 + c35 * ( c691 + c690 + c689 + c432 * c120 + c40 * c745) )  / c42;
            const double c749 = c192 * c439;
            const double c750 = c175 * c462;
            const double c751 = c361 * c429 + c165 * c694 + c429 * c361 + c126 * c743 + c362 * c431 + c167 * c695 + c431 * c362 + c127 * c744;
            const double c752 = 3 * ( c360 * c438 + c174 * c693 + c438 * c360 + c124 * c751 / 2.) ;
            const double c753 = c183 * c442;
            const double c754 = c178 * c449;
            const double c755 = 2 * ( 2 * c177 * c441 + c441 * c177 + c53 * ( c440 + c440 + c440 + c1 * 2. * ( c700 + c699 + c698 + c437 * c134 + c51 * c751) )  / 2.) ;
            const double c756 = c179 * c436;
            const double c757 = c172 * c444 + c756;
            const double c758 = c373 * c445;
            const double c759 = c380 * c451;
            const double c760 = (  - c48 * 4. * ( c753 + c754 + c442 * c183 + c57 * c755 + c754 + c753 + c449 * c178 + c54 * 0.3109069086965489e-1 * ( c182 * c447 + c181 * c448 + c447 * c182 + c56 * (  - ( c748 / c55 - c756 / c141 - ( c757 / c141 - ( c373 * c443)  / c318)  - ( ( c444 * c172 + c43 * 0.3109069086965489e-1 * c752 + c757)  / c141 - c758 / c318 - ( ( c180 * c704 + c758)  / c318 - ( c656 * c446)  / c604) ) ) ) ) ) )  / c147 - c759 / c326 - ( ( c185 * c706 + c759)  / c326 - ( c657 * c452)  / c606) ;
            const double c761 = c189 * c454;
            const double c762 = c187 * c457 + c761;
            const double c763 = c188 * c442;
            const double c764 = c178 * c456;
            const double c765 = c388 * c458;
            const double c766 = c191 * c460;
            const double c767 = c175 * c474;
            const double c768 = (  - 0.0667245506031492 * c450)  / c147 - ( c380 * c464)  / c326;
            const double c769 = c187 * c469 + c189 * c466;
            const double c770 = c178 * c468;
            const double c771 = c475 + c475 + c1 * 0.3109069086965489e-1 * ( c767 + c439 * c200 + c767 + c47 * ( ( ( 0.0667245506031492 * c453 + c48 * c768)  / c63 - ( c197 * c454)  / c153 - ( c769 / c153 - ( c401 * c455)  / c335)  - ( ( c457 * c195 + c61 * 4. * ( c770 + c442 * c196 + c770 + c54 * 0.3109069086965489e-1 * ( c768 + 2 * ( 2 * c186 * c465 + c453 * c194 + c59 * c768) ) )  + c769)  / c153 - ( c401 * c458)  / c335 - ( ( c190 * c713 + c388 * c470)  / c335 - ( c668 * c459)  / c613) ) )  / c64 - ( c199 * c460)  / c338 - ( ( 2 * c191 * c472)  / c338 - ( c669 * c461)  / c615) ) ) ;
            const double c772 = c175 * c487;
            const double c773 = (  - 0.1334491012062984 * c450)  / c147 - ( c380 * c477)  / c326;
            const double c774 = c187 * c482 + c189 * c479;
            const double c775 = c178 * c481;
            const double c776 = c197 * c466;
            const double c777 = c401 * c470;
            const double c778 = c199 * c472;
            const double c779 = c498 + c1 * 0.3109069086965489e-1 * ( c175 * c497 + c47 * ( ( ( 2 * 0.0667245506031492 * c465)  / c63 - c776 / c153 - ( ( c187 * c492 + c776)  / c153 - ( c401 * c467)  / c335)  - ( ( c469 * c195 + c61 * 4. * ( c178 * c491 + c54 * 0.3109069086965489e-1 * 2 * ( c194 * c465 + c465 * c194) )  + c195 * c469 + c189 * c489)  / c153 - c777 / c335 - ( ( c190 * c719 + c777)  / c335 - ( c668 * c471)  / c613) ) )  / c64 - c778 / c338 - ( ( c191 * c495 + c778)  / c338 - ( c669 * c473)  / c615) ) ) ;
            const double c780 = 0.0667245506031492 * c478;
            const double c781 = 0.1334491012062984 * c465;
            const double c782 = c206 * c466;
            const double c783 = c197 * c479;
            const double c784 = c415 * c470;
            const double c785 = c401 * c483;
            const double c786 = c208 * c472;
            const double c787 = c199 * c485;
            const double c788 = c206 * c479;
            const double c789 = c415 * c483;
            const double c790 = c208 * c485;
            const double c791 = c197 * c489;
            const double c792 = c195 * c492 + c791;
            const double c793 = c401 * c493;
            const double c794 = c199 * c495;
            const double c795 = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c791)  / c153 - ( c792 / c153 - ( c401 * c490)  / c335)  - ( ( c492 * c195 + c792)  / c153 - c793 / c335 - ( ( c198 * c719 + c793)  / c335 - ( c668 * c494)  / c613) ) )  / c64 - c794 / c338 - ( ( 2 * c794)  / c338 - ( c669 * c496)  / c615) ) ;
            const double c796 = c206 * c489;
            const double c797 = c197 * c502;
            const double c798 = c195 * c505 + c797;
            const double c799 = c415 * c493;
            const double c800 = c401 * c507;
            const double c801 = c208 * c495;
            const double c802 = c199 * c509;
            const double c803 = c206 * c502;
            const double c804 = c197 * c513;
            const double c805 = c415 * c507;
            const double c806 = c208 * c509;
            const double c807 = c199 * c519;
            const double c808 = c195 * c525 + c796;
            const double c809 = c197 * c523;
            const double c810 = c204 * c492 + c809;
            const double c811 = c199 * c528;
            const double c812 = c206 * c513;
            const double c813 = c204 * c516 + c812;
            const double c814 = c415 * c517;
            const double c815 = c208 * c519;
            const double c816 = c204 * c525 + c206 * c523;
            const double c817 = c401 * c526;
            if (rhoa >= eps)
                result.d3e_drarara = c340 + c340 + c340 + c1 * ( c585 + 0.3109069086965489e-1 * ( c586 + c587 + c302 * c155 + c65 * c592 + c587 + c586 + c339 * c130 + c47 * ( ( ( c48 * c607)  / c63 - c608 / c153 - ( c609 / c153 - ( c333 * c329)  / c335)  - ( ( c331 * c149 + c61 * 4. * ( c610 + c611 + c312 * c150 + c62 * c600 + c611 + c610 + c330 * c138 + c54 * 0.3109069086965489e-1 * ( c607 + 2 * ( 2 * c148 * c327 + c327 * c148 + c59 * c607) ) )  + c609)  / c153 - c612 / c335 - ( ( c152 * 2 * ( std::pow(c151, 2) + c63 * c331)  + c612)  / c335 - ( 2 * c153 * c333 * c334)  / c613) ) )  / c64 - c614 / c338 - ( ( 2 * c614)  / c338 - ( 2 * c64 * c154 * c337)  / c615) ) ) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c393 + c393 + c340 + c1 * ( c642 + 0.3109069086965489e-1 * ( c643 + c644 + c302 * c192 + c65 * c648 + c644 + c643 + c339 * c175 + c47 * ( ( ( c48 * c658)  / c63 - ( c189 * c328)  / c153 - ( c659 / c153 - ( c388 * c329)  / c335)  - ( ( c331 * c187 + c61 * 4. * ( c660 + c661 + c312 * c188 + c62 * c654 + c661 + c660 + c330 * c178 + c54 * 0.3109069086965489e-1 * ( c658 + 2 * ( 2 * c148 * c382 + c327 * c186 + c59 * c658) ) )  + c659)  / c153 - ( c388 * c332)  / c335 - ( ( c152 * 2 * ( c151 * c189 + c63 * c386)  + c333 * c387)  / c335 - ( c662 * c334)  / c613) ) )  / c64 - ( c191 * c336)  / c338 - ( ( 2 * c154 * c390)  / c338 - ( c663 * c337)  / c615) ) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = c670;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_draragab = c420 + c420 + c1 * 0.3109069086965489e-1 * ( c671 + c302 * c209 + c671 + c47 * ( ( ( 0.1334491012062984 * c327 + c48 * c672)  / c63 - ( c206 * c328)  / c153 - ( c673 / c153 - ( c415 * c329)  / c335)  - ( ( c331 * c204 + c61 * 4. * ( c674 + c312 * c205 + c674 + c54 * 0.3109069086965489e-1 * ( c672 + 2 * ( 2 * c148 * c409 + c327 * c203 + c59 * c672) ) )  + c673)  / c153 - ( c415 * c332)  / c335 - ( ( c152 * 2 * ( c151 * c206 + c63 * c413)  + c333 * c414)  / c335 - ( c675 * c334)  / c613) ) )  / c64 - ( c208 * c336)  / c338 - ( ( 2 * c154 * c417)  / c338 - ( c676 * c337)  / c615) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = c670;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c463 + c393 + c393 + c1 * ( c692 + 0.3109069086965489e-1 * ( c192 * c365 + c130 * c462 + c365 * c192 + c65 * c697 + c175 * c392 + c155 * c439 + c392 * c175 + c47 * ( ( ( c48 * c707)  / c63 - c708 / c153 - ( ( c149 * c457 + c708)  / c153 - ( c388 * c384)  / c335)  - ( ( c386 * c187 + c61 * 4. * ( c188 * c369 + c138 * c456 + c369 * c188 + c62 * c701 + c178 * c385 + c150 * c442 + c385 * c178 + c54 * 0.3109069086965489e-1 * ( c707 + 2 * ( c186 * c382 + c148 * c453 + c382 * c186 + c59 * c707) ) )  + c187 * c386 + c151 * c454)  / c153 - c709 / c335 - ( ( c152 * c710 + c709)  / c335 - ( c662 * c389)  / c613) ) )  / c64 - c711 / c338 - ( ( c154 * c460 + c711)  / c338 - ( c663 * c391)  / c615) ) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = c714;
            if (rhoa >= eps && rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drarbgab = c488 + c420 + c1 * 0.3109069086965489e-1 * ( c130 * c487 + c365 * c209 + c175 * c419 + c47 * ( ( ( 0.1334491012062984 * c382 + c48 * c715)  / c63 - ( c206 * c383)  / c153 - ( ( c149 * c482 + c189 * c410)  / c153 - ( c415 * c384)  / c335)  - ( ( c386 * c204 + c61 * 4. * ( c138 * c481 + c369 * c205 + c178 * c412 + c54 * 0.3109069086965489e-1 * ( c715 + 2 * ( c186 * c409 + c148 * c478 + c382 * c203 + c59 * c715) ) )  + c187 * c413 + c151 * c479)  / c153 - ( c415 * c387)  / c335 - ( ( c152 * c716 + c388 * c414)  / c335 - ( c675 * c389)  / c613) ) )  / c64 - ( c208 * c390)  / c338 - ( ( c154 * c485 + c191 * c417)  / c338 - ( c676 * c391)  / c615) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = c714;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = c721;
            if (rhoa >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragaagab = c512 + c1 * 0.3109069086965489e-1 * ( c130 * c511 + c47 * ( ( ( c722 + c723)  / c63 - c724 / c153 - ( ( c149 * c505 + c725)  / c153 - ( c415 * c397)  / c335)  - ( ( c399 * c204 + c61 * 4. * ( c138 * c504 + c54 * 0.3109069086965489e-1 * 2 * ( c194 * c409 + c395 * c203) )  + c195 * c413 + c151 * c502)  / c153 - c726 / c335 - ( ( c152 * c727 + c728)  / c335 - ( c675 * c402)  / c613) ) )  / c64 - c729 / c338 - ( ( c154 * c509 + c730)  / c338 - ( c676 * c404)  / c615) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = c721;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragabgab = c522 + c1 * 0.3109069086965489e-1 * ( c130 * c521 + c47 * ( ( ( 2 * 0.1334491012062984 * c409)  / c63 - c731 / c153 - ( ( c149 * c516 + c731)  / c153 - ( c415 * c411)  / c335)  - ( ( c413 * c204 + c61 * 4. * ( c138 * c515 + c54 * 0.3109069086965489e-1 * 2 * ( c203 * c409 + c409 * c203) )  + c204 * c413 + c151 * c513)  / c153 - c732 / c335 - ( ( c152 * c733 + c732)  / c335 - ( c675 * c416)  / c613) ) )  / c64 - c734 / c338 - ( ( c154 * c519 + c734)  / c338 - ( c676 * c418)  / c615) ) ) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragabgbb = c531 + c1 * 0.3109069086965489e-1 * ( c130 * c530 + c47 * ( ( ( c723 + c722)  / c63 - c725 / c153 - ( ( c149 * c525 + c724)  / c153 - ( c401 * c411)  / c335)  - ( ( c413 * c195 + c61 * 4. * ( c138 * c524 + c54 * 0.3109069086965489e-1 * 2 * ( c203 * c395 + c409 * c194) )  + c204 * c399 + c151 * c523)  / c153 - c728 / c335 - ( ( c152 * c735 + c726)  / c335 - ( c668 * c416)  / c613) ) )  / c64 - c730 / c338 - ( ( c154 * c528 + c729)  / c338 - ( c669 * c418)  / c615) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = c721;
            if (rhob >= eps)
                result.d3e_drbrbrb = c463 + c463 + c463 + c1 * ( c748 + 0.3109069086965489e-1 * ( c749 + c750 + c439 * c192 + c65 * c752 + c750 + c749 + c462 * c175 + c47 * ( ( ( c48 * c760)  / c63 - c761 / c153 - ( c762 / c153 - ( c388 * c455)  / c335)  - ( ( c457 * c187 + c61 * 4. * ( c763 + c764 + c442 * c188 + c62 * c755 + c764 + c763 + c456 * c178 + c54 * 0.3109069086965489e-1 * ( c760 + 2 * ( 2 * c186 * c453 + c453 * c186 + c59 * c760) ) )  + c762)  / c153 - c765 / c335 - ( ( c190 * c710 + c765)  / c335 - ( c662 * c459)  / c613) ) )  / c64 - c766 / c338 - ( ( 2 * c766)  / c338 - ( c663 * c461)  / c615) ) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = c771;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbrbgab = c488 + c488 + c1 * 0.3109069086965489e-1 * ( c772 + c439 * c209 + c772 + c47 * ( ( ( 0.1334491012062984 * c453 + c48 * c773)  / c63 - ( c206 * c454)  / c153 - ( c774 / c153 - ( c415 * c455)  / c335)  - ( ( c457 * c204 + c61 * 4. * ( c775 + c442 * c205 + c775 + c54 * 0.3109069086965489e-1 * ( c773 + 2 * ( 2 * c186 * c478 + c453 * c203 + c59 * c773) ) )  + c774)  / c153 - ( c415 * c458)  / c335 - ( ( c190 * c716 + c388 * c483)  / c335 - ( c675 * c459)  / c613) ) )  / c64 - ( c208 * c460)  / c338 - ( ( 2 * c191 * c485)  / c338 - ( c676 * c461)  / c615) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = c771;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = c779;
            if (rhob >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgaagab = c512 + c1 * 0.3109069086965489e-1 * ( c175 * c511 + c47 * ( ( ( c780 + c781)  / c63 - c782 / c153 - ( ( c187 * c505 + c783)  / c153 - ( c415 * c467)  / c335)  - ( ( c469 * c204 + c61 * 4. * ( c178 * c504 + c54 * 0.3109069086965489e-1 * 2 * ( c194 * c478 + c465 * c203) )  + c195 * c482 + c189 * c502)  / c153 - c784 / c335 - ( ( c190 * c727 + c785)  / c335 - ( c675 * c471)  / c613) ) )  / c64 - c786 / c338 - ( ( c191 * c509 + c787)  / c338 - ( c676 * c473)  / c615) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = c779;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgabgab = c522 + c1 * 0.3109069086965489e-1 * ( c175 * c521 + c47 * ( ( ( 2 * 0.1334491012062984 * c478)  / c63 - c788 / c153 - ( ( c187 * c516 + c788)  / c153 - ( c415 * c480)  / c335)  - ( ( c482 * c204 + c61 * 4. * ( c178 * c515 + c54 * 0.3109069086965489e-1 * 2 * ( c203 * c478 + c478 * c203) )  + c204 * c482 + c189 * c513)  / c153 - c789 / c335 - ( ( c190 * c733 + c789)  / c335 - ( c675 * c484)  / c613) ) )  / c64 - c790 / c338 - ( ( c191 * c519 + c790)  / c338 - ( c676 * c486)  / c615) ) ) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgabgbb = c531 + c1 * 0.3109069086965489e-1 * ( c175 * c530 + c47 * ( ( ( c781 + c780)  / c63 - c783 / c153 - ( ( c187 * c525 + c782)  / c153 - ( c401 * c480)  / c335)  - ( ( c482 * c195 + c61 * 4. * ( c178 * c524 + c54 * 0.3109069086965489e-1 * 2 * ( c203 * c465 + c478 * c194) )  + c204 * c469 + c189 * c523)  / c153 - c785 / c335 - ( ( c190 * c735 + c784)  / c335 - ( c668 * c484)  / c613) ) )  / c64 - c787 / c338 - ( ( c191 * c528 + c786)  / c338 - ( c669 * c486)  / c615) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = c779;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = c795;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagaagab = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c796)  / c153 - ( c798 / c153 - ( c415 * c490)  / c335)  - ( ( c492 * c204 + c798)  / c153 - c799 / c335 - ( ( c198 * c727 + c800)  / c335 - ( c675 * c494)  / c613) ) )  / c64 - c801 / c338 - ( ( 2 * c802)  / c338 - ( c676 * c496)  / c615) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = c795;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagabgab = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c803)  / c153 - ( ( c195 * c516 + c803)  / c153 - ( c415 * c503)  / c335)  - ( ( c505 * c204 + c204 * c505 + c804)  / c153 - c805 / c335 - ( ( c198 * c733 + c805)  / c335 - ( c675 * c508)  / c613) ) )  / c64 - c806 / c338 - ( ( c807 + c806)  / c338 - ( c676 * c510)  / c615) ) ;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagabgbb = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c797)  / c153 - ( c808 / c153 - ( c401 * c503)  / c335)  - ( ( c505 * c195 + c810)  / c153 - c800 / c335 - ( ( c198 * c735 + c799)  / c335 - ( c668 * c508)  / c613) ) )  / c64 - c802 / c338 - ( ( c811 + c801)  / c338 - ( c669 * c510)  / c615) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = c795;
            if (std::abs(gammaab) >= eps_gamma)
                result.d3e_dgabgabgab = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c812)  / c153 - ( c813 / c153 - ( c415 * c514)  / c335)  - ( ( c516 * c204 + c813)  / c153 - c814 / c335 - ( ( c207 * c733 + c814)  / c335 - ( c675 * c518)  / c613) ) )  / c64 - c815 / c338 - ( ( 2 * c815)  / c338 - ( c676 * c520)  / c615) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgabgbb = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c804)  / c153 - ( c816 / c153 - ( c401 * c514)  / c335)  - ( ( c516 * c195 + c816)  / c153 - ( c401 * c517)  / c335 - ( ( c207 * c735 + c415 * c526)  / c335 - ( c668 * c518)  / c613) ) )  / c64 - c807 / c338 - ( ( 2 * c208 * c528)  / c338 - ( c669 * c520)  / c615) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgbbgbb = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c809)  / c153 - ( c810 / c153 - ( c401 * c506)  / c335)  - ( ( c525 * c195 + c808)  / c153 - c817 / c335 - ( ( c207 * c719 + c817)  / c335 - ( c668 * c527)  / c613) ) )  / c64 - c811 / c338 - ( ( c801 + c811)  / c338 - ( c669 * c529)  / c615) ) ;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = c795;


            return result;
        }
    }
}

