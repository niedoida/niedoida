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
            const double c48 = 0.06672455060314922 * ( gammaaa + 2 * gammaab + gammabb) ;
            const double c49 = std::pow(Pi, 2);
            const double c50 = 3. * c49 * c1;
            const double c51 = std::sqrt(std::pow(c50, c11) / Pi);
            const double c52 = 2. * c51 * c45;
            const double c53 = ( c1 * c52)  / 2. + 1e-16;
            const double c54 = std::pow(c53, 2);
            const double c55 = 0.3109069086965489e-1 * c47;
            const double c56 =  - c43 / c55;
            const double c57 = 0.3109069086965489e-1 * std::expm1(c56);
            const double c58 = 4. * c54 * c57;
            const double c59 = c48 / c58;
            const double c60 = c59 + 1;
            const double c61 = c60 * c48;
            const double c62 = 0.3109069086965489e-1 * ( c59 + std::pow(c59, 2) + 1) ;
            const double c63 = 4. * c54 * c62;
            const double c64 = c61 / c63;
            const double c65 = std::log1p(c64);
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
            const double c93 = c20 + 1;
            const double c94 = c92 / c93;
            const double c95 = c21 * c81 + c13 * c94;
            const double c96 = c26 * c95;
            const double c97 = c24 - 1;
            const double c98 = c24 * std::pow(c23, c97);
            const double c99 = 1.9999999999999998 * rhob;
            const double c100 = c99 / c68;
            const double c101 = c24 * std::pow(c25, c97);
            const double c102 = -1.9999999999999998 * rhob;
            const double c103 = c102 / c68;
            const double c104 = c98 * c100 + c101 * c103;
            const double c105 = 0.0337738 * ( c96 + c22 * c104) ;
            const double c106 = ( 0.2137 * c80)  / 4.;
            const double c107 = 0.0621814 * ( 7.5957 * c84 + ( 3.5876 * c80)  / 4. + 1.6382 * c87 + 0.49294 * c88) ;
            const double c108 =  - c107;
            const double c109 = std::pow(c31, 2);
            const double c110 = c108 / c109;
            const double c111 = c32 + 1;
            const double c112 = c110 / c111;
            const double c113 = 0.0621814 * ( c33 * c106 + c30 * c112) ;
            const double c114 = std::pow(c5, 3);
            const double c115 = 4 * c114 * c69;
            const double c116 = ( 0.20548 * c80)  / 4.;
            const double c117 = 0.0310907 * ( 0.141189e2 * c84 + ( 6.1977 * c80)  / 4. + 3.3662 * c87 + 0.62517 * c88) ;
            const double c118 =  - c117;
            const double c119 = std::pow(c37, 2);
            const double c120 = c118 / c119;
            const double c121 = c38 + 1;
            const double c122 = c120 / c121;
            const double c123 = c113 - 0.0310907 * ( c39 * c116 + c36 * c122) ;
            const double c124 = c26 * c123;
            const double c125 = c124 + c40 * c104;
            const double c126 = ( c27 * c74 + c8 * c105)  / c29 - c113 + ( c41 * c115 + c35 * c125)  / c42;
            const double c127 = std::pow(c46, 2);
            const double c128 = c44 - 1;
            const double c129 = c44 * std::pow(c23, c128);
            const double c130 = c44 * std::pow(c25, c128);
            const double c131 = c129 * c100 + c130 * c103;
            const double c132 = c131 / 2.;
            const double c133 = 3 * c127 * c132;
            const double c134 = 3. * c49;
            const double c135 = ( c11 * std::pow(c50, c75) * c134)  / Pi;
            const double c136 = 2 * c51;
            const double c137 = c135 / c136;
            const double c138 = c45 * c137;
            const double c139 = 2. * ( c138 + c51 * c131) ;
            const double c140 = ( c52 + c1 * c139)  / 2.;
            const double c141 = 2 * c53 * c140;
            const double c142 = std::exp(c56);
            const double c143 = 0.3109069086965489e-1 * c133;
            const double c144 = c143 * c43;
            const double c145 = std::pow(c55, 2);
            const double c146 =  - ( c126 / c55 - c144 / c145) ;
            const double c147 = c142 * c146;
            const double c148 = 0.3109069086965489e-1 * c147;
            const double c149 = 4. * ( c57 * c141 + c54 * c148) ;
            const double c150 =  - c149 * c48;
            const double c151 = std::pow(c58, 2);
            const double c152 = c150 / c151;
            const double c153 = c48 * c152;
            const double c154 = 0.3109069086965489e-1 * ( c152 + 2 * c59 * c152) ;
            const double c155 = 4. * ( c62 * c141 + c54 * c154) ;
            const double c156 = c155 * c61;
            const double c157 = std::pow(c63, 2);
            const double c158 = c153 / c63 - c156 / c157;
            const double c159 = c64 + 1;
            const double c160 = c158 / c159;
            const double c161 = c126 + 0.3109069086965489e-1 * ( c65 * c133 + c47 * c160) ;
            const double c162 = -2 * rhoa;
            const double c163 = c162 / c68;
            const double c164 = 2 * rhoa;
            const double c165 = c164 / c68;
            const double c166 = c3 * c163 + c2 * c165;
            const double c167 = 2 * c5 * c163;
            const double c168 = c7 * c166 + c4 * c167;
            const double c169 = -1.9999999999999998 * rhoa;
            const double c170 = c169 / c68;
            const double c171 = 1.9999999999999998 * rhoa;
            const double c172 = c171 / c68;
            const double c173 = c98 * c170 + c101 * c172;
            const double c174 = 0.0337738 * ( c96 + c22 * c173) ;
            const double c175 = 4 * c114 * c163;
            const double c176 = c124 + c40 * c173;
            const double c177 = ( c27 * c168 + c8 * c174)  / c29 - c113 + ( c41 * c175 + c35 * c176)  / c42;
            const double c178 = c129 * c170 + c130 * c172;
            const double c179 = c178 / 2.;
            const double c180 = 3 * c127 * c179;
            const double c181 = 2. * ( c138 + c51 * c178) ;
            const double c182 = ( c52 + c1 * c181)  / 2.;
            const double c183 = 2 * c53 * c182;
            const double c184 = 0.3109069086965489e-1 * c180;
            const double c185 = c184 * c43;
            const double c186 =  - ( c177 / c55 - c185 / c145) ;
            const double c187 = c142 * c186;
            const double c188 = 0.3109069086965489e-1 * c187;
            const double c189 = 4. * ( c57 * c183 + c54 * c188) ;
            const double c190 =  - c189 * c48;
            const double c191 = c190 / c151;
            const double c192 = c48 * c191;
            const double c193 = 0.3109069086965489e-1 * ( c191 + 2 * c59 * c191) ;
            const double c194 = 4. * ( c62 * c183 + c54 * c193) ;
            const double c195 = c194 * c61;
            const double c196 = c192 / c63 - c195 / c157;
            const double c197 = c196 / c159;
            const double c198 = c177 + 0.3109069086965489e-1 * ( c65 * c180 + c47 * c197) ;
            const double c199 = 0.0667245506031492 / c58;
            const double c200 = c48 * c199 + 0.0667245506031492 * c60;
            const double c201 = 0.3109069086965489e-1 * ( c199 + 2 * c59 * c199) ;
            const double c202 = 4. * c54 * c201;
            const double c203 = c202 * c61;
            const double c204 = c200 / c63 - c203 / c157;
            const double c205 = c204 / c159;
            const double c206 = 0.3109069086965489e-1 * c47 * c205;
            const double c207 = c1 * c206;
            const double c208 = 0.1334491012062984 / c58;
            const double c209 = c48 * c208 + 0.1334491012062984 * c60;
            const double c210 = 0.3109069086965489e-1 * ( c208 + 2 * c59 * c208) ;
            const double c211 = 4. * c54 * c210;
            const double c212 = c211 * c61;
            const double c213 = c209 / c63 - c212 / c157;
            const double c214 = c213 / c159;
            const double c215 = 0.3109069086965489e-1 * c47 * c214;
            if (rhoa >= eps)
                result.de_dra = c66 + c1 * c161;
            if (rhob >= eps)
                result.de_drb = c66 + c1 * c198;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c207;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c215;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c207;


            if (n < 2)
                return result;

            // Second derivatives

            const double c216 = 2 * c1;
            const double c217 = c216 * c67;
            const double c218 =  - c217;
            const double c219 = std::pow(c68, 2);
            const double c220 = c218 / c219;
            const double c221 = c216 * c70;
            const double c222 =  - c221;
            const double c223 = c222 / c219;
            const double c224 = c69 * c71 + c3 * c220 + c71 * c69 + c2 * c223;
            const double c225 = 2 * ( std::pow(c69, 2) + c5 * c220) ;
            const double c226 = c72 * c73 + c7 * c224 + c73 * c72 + c4 * c225;
            const double c227 = c75 - 1;
            const double c228 = c75 * std::pow(c10, c227);
            const double c229 = c11 * c228 * c79;
            const double c230 = 2 * c9 * Pi;
            const double c231 =  - c230 * c77;
            const double c232 = std::pow(c78, 2);
            const double c233 = c231 / c232;
            const double c234 = c79 * c229 + c76 * c233;
            const double c235 = ( 0.11125 * c234)  / 4.;
            const double c236 = c234 / 4.;
            const double c237 = 2 * c84;
            const double c238 = c237 * c82;
            const double c239 = std::pow(c83, 2);
            const double c240 = c236 / c83 - c238 / c239;
            const double c241 = c85 - 1;
            const double c242 = c85 * std::pow(c14, c241);
            const double c243 = c16 * c242 * c82;
            const double c244 = c82 * c243 + c86 * c236;
            const double c245 = 2 * ( std::pow(c82, 2) + c14 * c236) ;
            const double c246 = 0.0337738 * ( 10.357 * c240 + ( 3.6231 * c234)  / 4. + 0.88026 * c244 + 0.49671 * c245) ;
            const double c247 =  - c246;
            const double c248 = 2 * c19 * c89;
            const double c249 = c248 * c90;
            const double c250 = std::pow(c91, 2);
            const double c251 = c247 / c91 - c249 / c250;
            const double c252 = std::pow(c92, 2);
            const double c253 = std::pow(c93, 2);
            const double c254 = c251 / c93 - c252 / c253;
            const double c255 = c81 * c94 + c21 * c235 + c94 * c81 + c13 * c254;
            const double c256 = c26 * c255;
            const double c257 = c104 * c95;
            const double c258 = c97 - 1;
            const double c259 = c97 * std::pow(c23, c258);
            const double c260 = c24 * c259 * c100;
            const double c261 = c216 * c99;
            const double c262 =  - c261;
            const double c263 = c262 / c219;
            const double c264 = c97 * std::pow(c25, c258);
            const double c265 = c24 * c264 * c103;
            const double c266 = c216 * c102;
            const double c267 =  - c266;
            const double c268 = c267 / c219;
            const double c269 = c100 * c260 + c98 * c263 + c103 * c265 + c101 * c268;
            const double c270 = 0.0337738 * ( c95 * c104 + c256 + c257 + c22 * c269) ;
            const double c271 = ( 0.2137 * c234)  / 4.;
            const double c272 = 0.0621814 * ( 7.5957 * c240 + ( 3.5876 * c234)  / 4. + 1.6382 * c244 + 0.49294 * c245) ;
            const double c273 =  - c272;
            const double c274 = 2 * c31 * c107;
            const double c275 = c274 * c108;
            const double c276 = std::pow(c109, 2);
            const double c277 = c273 / c109 - c275 / c276;
            const double c278 = std::pow(c110, 2);
            const double c279 = std::pow(c111, 2);
            const double c280 = c277 / c111 - c278 / c279;
            const double c281 = 0.0621814 * ( c106 * c112 + c33 * c271 + c112 * c106 + c30 * c280) ;
            const double c282 = 3 * c6 * c69;
            const double c283 = 4 * ( c69 * c282 + c114 * c220) ;
            const double c284 = ( 0.20548 * c234)  / 4.;
            const double c285 = 0.0310907 * ( 0.141189e2 * c240 + ( 6.1977 * c234)  / 4. + 3.3662 * c244 + 0.62517 * c245) ;
            const double c286 =  - c285;
            const double c287 = 2 * c37 * c117;
            const double c288 = c287 * c118;
            const double c289 = std::pow(c119, 2);
            const double c290 = c286 / c119 - c288 / c289;
            const double c291 = std::pow(c120, 2);
            const double c292 = std::pow(c121, 2);
            const double c293 = c290 / c121 - c291 / c292;
            const double c294 = c281 - 0.0310907 * ( c116 * c122 + c39 * c284 + c122 * c116 + c36 * c293) ;
            const double c295 = c26 * c294;
            const double c296 = c104 * c123;
            const double c297 = c123 * c104 + c295 + c296 + c40 * c269;
            const double c298 = ( c74 * c105 + c27 * c226 + c105 * c74 + c8 * c270)  / c29 - c281 + ( c115 * c125 + c41 * c283 + c125 * c115 + c35 * c297)  / c42;
            const double c299 = 2 * c46 * c132;
            const double c300 = c128 - 1;
            const double c301 = c128 * std::pow(c23, c300);
            const double c302 = c44 * c301 * c100;
            const double c303 = c128 * std::pow(c25, c300);
            const double c304 = c44 * c303 * c103;
            const double c305 = c100 * c302 + c129 * c263 + c103 * c304 + c130 * c268;
            const double c306 = c305 / 2.;
            const double c307 = 3 * ( c132 * c299 + c127 * c306) ;
            const double c308 = ( c134 * c11 * c75 * std::pow(c50, c227) * c134)  / Pi;
            const double c309 = 2 * c137;
            const double c310 = c309 * c135;
            const double c311 = std::pow(c136, 2);
            const double c312 = c308 / c136 - c310 / c311;
            const double c313 = c45 * c312;
            const double c314 = c131 * c137;
            const double c315 = 2. * ( c137 * c131 + c313 + c314 + c51 * c305) ;
            const double c316 = ( c139 + c139 + c1 * c315)  / 2.;
            const double c317 = 2 * ( std::pow(c140, 2) + c53 * c316) ;
            const double c318 = c143 * c126;
            const double c319 = 0.3109069086965489e-1 * c307;
            const double c320 = c43 * c319 + c318;
            const double c321 = 2 * c55 * c143;
            const double c322 = c321 * c144;
            const double c323 = std::pow(c145, 2);
            const double c324 =  - ( c298 / c55 - c318 / c145 - ( c320 / c145 - c322 / c323) ) ;
            const double c325 = c146 * c147 + c142 * c324;
            const double c326 = 0.3109069086965489e-1 * c325;
            const double c327 = 4. * ( c141 * c148 + c57 * c317 + c148 * c141 + c54 * c326) ;
            const double c328 =  - c48 * c327;
            const double c329 = 2 * c58 * c149;
            const double c330 = c329 * c150;
            const double c331 = std::pow(c151, 2);
            const double c332 = c328 / c151 - c330 / c331;
            const double c333 = c48 * c332;
            const double c334 = c155 * c153;
            const double c335 = 0.3109069086965489e-1 * ( c332 + 2 * ( std::pow(c152, 2) + c59 * c332) ) ;
            const double c336 = 4. * ( c141 * c154 + c62 * c317 + c154 * c141 + c54 * c335) ;
            const double c337 = c61 * c336 + c334;
            const double c338 = 2 * c63 * c155;
            const double c339 = c338 * c156;
            const double c340 = std::pow(c157, 2);
            const double c341 = c333 / c63 - c334 / c157 - ( c337 / c157 - c339 / c340) ;
            const double c342 = std::pow(c158, 2);
            const double c343 = std::pow(c159, 2);
            const double c344 = c341 / c159 - c342 / c343;
            const double c345 = c298 + 0.3109069086965489e-1 * ( c133 * c160 + c65 * c307 + c160 * c133 + c47 * c344) ;
            const double c346 = 2 / c68;
            const double c347 = c346 - c217 / c219;
            const double c348 =  - ( c346 + c221 / c219) ;
            const double c349 = c69 * c165 + c3 * c347 + c71 * c163 + c2 * c348;
            const double c350 = 2 * ( c69 * c163 + c5 * c347) ;
            const double c351 = c72 * c167 + c7 * c349 + c73 * c166 + c4 * c350;
            const double c352 = c95 * c173 + c256;
            const double c353 = c24 * c259 * c170;
            const double c354 = 1.9999999999999998 / c68;
            const double c355 = c354 - c261 / c219;
            const double c356 = c24 * c264 * c172;
            const double c357 =  - ( c354 + c266 / c219) ;
            const double c358 = c100 * c353 + c98 * c355 + c103 * c356 + c101 * c357;
            const double c359 = 0.0337738 * ( c352 + c257 + c22 * c358) ;
            const double c360 = 3 * c6 * c163;
            const double c361 = 4 * ( c69 * c360 + c114 * c347) ;
            const double c362 = c123 * c173 + c295;
            const double c363 = c362 + c296 + c40 * c358;
            const double c364 = ( c74 * c174 + c27 * c351 + c105 * c168 + c8 * c359)  / c29 - c281 + ( c115 * c176 + c41 * c361 + c125 * c175 + c35 * c363)  / c42;
            const double c365 = 2 * c46 * c179;
            const double c366 = c44 * c301 * c170;
            const double c367 = c44 * c303 * c172;
            const double c368 = c100 * c366 + c129 * c355 + c103 * c367 + c130 * c357;
            const double c369 = c368 / 2.;
            const double c370 = 3 * ( c132 * c365 + c127 * c369) ;
            const double c371 = c137 * c178 + c313;
            const double c372 = 2. * ( c371 + c314 + c51 * c368) ;
            const double c373 = ( c181 + c139 + c1 * c372)  / 2.;
            const double c374 = 2 * ( c140 * c182 + c53 * c373) ;
            const double c375 = c184 * c126;
            const double c376 = 0.3109069086965489e-1 * c370;
            const double c377 = c43 * c376 + c143 * c177;
            const double c378 = 2 * c55 * c184;
            const double c379 = c378 * c144;
            const double c380 =  - ( c364 / c55 - c375 / c145 - ( c377 / c145 - c379 / c323) ) ;
            const double c381 = c146 * c187 + c142 * c380;
            const double c382 = 0.3109069086965489e-1 * c381;
            const double c383 = 4. * ( c141 * c188 + c57 * c374 + c148 * c183 + c54 * c382) ;
            const double c384 =  - c48 * c383;
            const double c385 = 2 * c58 * c189;
            const double c386 = c385 * c150;
            const double c387 = c384 / c151 - c386 / c331;
            const double c388 = c48 * c387;
            const double c389 = c194 * c153;
            const double c390 = 0.3109069086965489e-1 * ( c387 + 2 * ( c152 * c191 + c59 * c387) ) ;
            const double c391 = 4. * ( c141 * c193 + c62 * c374 + c154 * c183 + c54 * c390) ;
            const double c392 = c61 * c391 + c155 * c192;
            const double c393 = 2 * c63 * c194;
            const double c394 = c393 * c156;
            const double c395 = c388 / c63 - c389 / c157 - ( c392 / c157 - c394 / c340) ;
            const double c396 = c196 * c158;
            const double c397 = c395 / c159 - c396 / c343;
            const double c398 = c364 + 0.3109069086965489e-1 * ( c133 * c197 + c65 * c370 + c160 * c180 + c47 * c397) ;
            const double c399 =  - 0.0667245506031492 * c149;
            const double c400 = c399 / c151;
            const double c401 = 0.0667245506031492 * c152 + c48 * c400;
            const double c402 = c202 * c153;
            const double c403 = 0.3109069086965489e-1 * ( c400 + 2 * ( c152 * c199 + c59 * c400) ) ;
            const double c404 = 4. * ( c141 * c201 + c54 * c403) ;
            const double c405 = c61 * c404 + c155 * c200;
            const double c406 = 2 * c63 * c202;
            const double c407 = c406 * c156;
            const double c408 = c401 / c63 - c402 / c157 - ( c405 / c157 - c407 / c340) ;
            const double c409 = c204 * c158;
            const double c410 = c408 / c159 - c409 / c343;
            const double c411 = 0.3109069086965489e-1 * ( c133 * c205 + c47 * c410) ;
            const double c412 = c206 + c1 * c411;
            const double c413 =  - 0.1334491012062984 * c149;
            const double c414 = c413 / c151;
            const double c415 = 0.1334491012062984 * c152 + c48 * c414;
            const double c416 = c211 * c153;
            const double c417 = 0.3109069086965489e-1 * ( c414 + 2 * ( c152 * c208 + c59 * c414) ) ;
            const double c418 = 4. * ( c141 * c210 + c54 * c417) ;
            const double c419 = c61 * c418 + c155 * c209;
            const double c420 = 2 * c63 * c211;
            const double c421 = c420 * c156;
            const double c422 = c415 / c63 - c416 / c157 - ( c419 / c157 - c421 / c340) ;
            const double c423 = c213 * c158;
            const double c424 = c422 / c159 - c423 / c343;
            const double c425 = 0.3109069086965489e-1 * ( c133 * c214 + c47 * c424) ;
            const double c426 =  - c216 * c162;
            const double c427 = c426 / c219;
            const double c428 =  - c216 * c164;
            const double c429 = c428 / c219;
            const double c430 = c163 * c165 + c3 * c427 + c165 * c163 + c2 * c429;
            const double c431 = 2 * ( std::pow(c163, 2) + c5 * c427) ;
            const double c432 = c166 * c167 + c7 * c430 + c167 * c166 + c4 * c431;
            const double c433 =  - c216 * c169;
            const double c434 = c433 / c219;
            const double c435 =  - c216 * c171;
            const double c436 = c435 / c219;
            const double c437 = c170 * c353 + c98 * c434 + c172 * c356 + c101 * c436;
            const double c438 = 0.0337738 * ( c352 + c173 * c95 + c22 * c437) ;
            const double c439 = 4 * ( c163 * c360 + c114 * c427) ;
            const double c440 = c362 + c173 * c123 + c40 * c437;
            const double c441 = ( c168 * c174 + c27 * c432 + c174 * c168 + c8 * c438)  / c29 - c281 + ( c175 * c176 + c41 * c439 + c176 * c175 + c35 * c440)  / c42;
            const double c442 = c170 * c366 + c129 * c434 + c172 * c367 + c130 * c436;
            const double c443 = c442 / 2.;
            const double c444 = 3 * ( c179 * c365 + c127 * c443) ;
            const double c445 = 2. * ( c371 + c178 * c137 + c51 * c442) ;
            const double c446 = ( c181 + c181 + c1 * c445)  / 2.;
            const double c447 = 2 * ( std::pow(c182, 2) + c53 * c446) ;
            const double c448 = c184 * c177;
            const double c449 = 0.3109069086965489e-1 * c444;
            const double c450 = c43 * c449 + c448;
            const double c451 = c378 * c185;
            const double c452 =  - ( c441 / c55 - c448 / c145 - ( c450 / c145 - c451 / c323) ) ;
            const double c453 = c186 * c187 + c142 * c452;
            const double c454 = 0.3109069086965489e-1 * c453;
            const double c455 = 4. * ( c183 * c188 + c57 * c447 + c188 * c183 + c54 * c454) ;
            const double c456 =  - c48 * c455;
            const double c457 = c385 * c190;
            const double c458 = c456 / c151 - c457 / c331;
            const double c459 = c48 * c458;
            const double c460 = c194 * c192;
            const double c461 = 0.3109069086965489e-1 * ( c458 + 2 * ( std::pow(c191, 2) + c59 * c458) ) ;
            const double c462 = 4. * ( c183 * c193 + c62 * c447 + c193 * c183 + c54 * c461) ;
            const double c463 = c61 * c462 + c460;
            const double c464 = c393 * c195;
            const double c465 = c459 / c63 - c460 / c157 - ( c463 / c157 - c464 / c340) ;
            const double c466 = std::pow(c196, 2);
            const double c467 = c465 / c159 - c466 / c343;
            const double c468 = c441 + 0.3109069086965489e-1 * ( c180 * c197 + c65 * c444 + c197 * c180 + c47 * c467) ;
            const double c469 =  - 0.0667245506031492 * c189;
            const double c470 = c469 / c151;
            const double c471 = 0.0667245506031492 * c191 + c48 * c470;
            const double c472 = c202 * c192;
            const double c473 = 0.3109069086965489e-1 * ( c470 + 2 * ( c191 * c199 + c59 * c470) ) ;
            const double c474 = 4. * ( c183 * c201 + c54 * c473) ;
            const double c475 = c61 * c474 + c194 * c200;
            const double c476 = c406 * c195;
            const double c477 = c471 / c63 - c472 / c157 - ( c475 / c157 - c476 / c340) ;
            const double c478 = c204 * c196;
            const double c479 = c477 / c159 - c478 / c343;
            const double c480 = 0.3109069086965489e-1 * ( c180 * c205 + c47 * c479) ;
            const double c481 = c206 + c1 * c480;
            const double c482 =  - 0.1334491012062984 * c189;
            const double c483 = c482 / c151;
            const double c484 = 0.1334491012062984 * c191 + c48 * c483;
            const double c485 = c211 * c192;
            const double c486 = 0.3109069086965489e-1 * ( c483 + 2 * ( c191 * c208 + c59 * c483) ) ;
            const double c487 = 4. * ( c183 * c210 + c54 * c486) ;
            const double c488 = c61 * c487 + c194 * c209;
            const double c489 = c420 * c195;
            const double c490 = c484 / c63 - c485 / c157 - ( c488 / c157 - c489 / c340) ;
            const double c491 = c213 * c196;
            const double c492 = c490 / c159 - c491 / c343;
            const double c493 = 0.3109069086965489e-1 * ( c180 * c214 + c47 * c492) ;
            const double c494 = 2 * 0.0667245506031492 * c199;
            const double c495 = c202 * c200;
            const double c496 = 0.3109069086965489e-1 * 2 * std::pow(c199, 2);
            const double c497 = 4. * c54 * c496;
            const double c498 = c61 * c497 + c495;
            const double c499 = c406 * c203;
            const double c500 = c494 / c63 - c495 / c157 - ( c498 / c157 - c499 / c340) ;
            const double c501 = std::pow(c204, 2);
            const double c502 = c500 / c159 - c501 / c343;
            const double c503 = 0.3109069086965489e-1 * c47 * c502;
            const double c504 = c1 * c503;
            const double c505 = 0.1334491012062984 * c199;
            const double c506 = 0.0667245506031492 * c208;
            const double c507 = c505 + c506;
            const double c508 = c211 * c200;
            const double c509 = 0.3109069086965489e-1 * 2 * c199 * c208;
            const double c510 = 4. * c54 * c509;
            const double c511 = c202 * c209;
            const double c512 = c61 * c510 + c511;
            const double c513 = c420 * c203;
            const double c514 = c507 / c63 - c508 / c157 - ( c512 / c157 - c513 / c340) ;
            const double c515 = c213 * c204;
            const double c516 = c514 / c159 - c515 / c343;
            const double c517 = 0.3109069086965489e-1 * c47 * c516;
            const double c518 = 2 * 0.1334491012062984 * c208;
            const double c519 = c211 * c209;
            const double c520 = 0.3109069086965489e-1 * 2 * std::pow(c208, 2);
            const double c521 = 4. * c54 * c520;
            const double c522 = c61 * c521 + c519;
            const double c523 = c420 * c212;
            const double c524 = c518 / c63 - c519 / c157 - ( c522 / c157 - c523 / c340) ;
            const double c525 = std::pow(c213, 2);
            const double c526 = c524 / c159 - c525 / c343;
            const double c527 = 0.3109069086965489e-1 * c47 * c526;
            const double c528 = c506 + c505;
            const double c529 = 0.3109069086965489e-1 * 2 * c208 * c199;
            const double c530 = 4. * c54 * c529;
            const double c531 = c61 * c530 + c508;
            const double c532 = c406 * c212;
            const double c533 = c528 / c63 - c511 / c157 - ( c531 / c157 - c532 / c340) ;
            const double c534 = c204 * c213;
            const double c535 = c533 / c159 - c534 / c343;
            const double c536 = 0.3109069086965489e-1 * c47 * c535;
            if (rhoa >= eps)
                result.d2e_drara = c161 + c161 + c1 * c345;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c198 + c161 + c1 * c398;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c412;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c215 + c1 * c425;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c412;
            if (rhob >= eps)
                result.d2e_drbrb = c198 + c198 + c1 * c468;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c481;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c215 + c1 * c493;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c481;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c504;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * c517;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c504;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * c527;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * c536;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c504;


            if (n < 3)
                return result;

            // Third derivatives

            const double c537 = c105 * c226;
            const double c538 = c74 * c270;
            const double c539 = c73 * c224;
            const double c540 = c72 * c225;
            const double c541 = c71 * c220;
            const double c542 = c69 * c223;
            const double c543 = 2 * c67;
            const double c544 = 2 * c68 * c216;
            const double c545 = std::pow(c219, 2);
            const double c546 = ( c544 * c218)  / c545;
            const double c547 = (  - c543)  / c219 - c546;
            const double c548 = 2 * c70;
            const double c549 = ( c544 * c222)  / c545;
            const double c550 = c104 * c255;
            const double c551 = c95 * c269;
            const double c552 = c94 * c235;
            const double c553 = c81 * c254;
            const double c554 = c227 - 1;
            const double c555 = c229 * c233 + c79 * c11 * ( c79 * c75 * c227 * std::pow(c10, c554) * c79 + c228 * c233)  + c233 * c229 + c76 * ( (  - c77 * 2 * c49)  / c232 - ( 2 * c78 * c230 * c231)  / std::pow(c232, 2)) ;
            const double c556 = c555 / 4.;
            const double c557 = c237 * c236;
            const double c558 = c556 / c83 - c557 / c239 - ( ( c82 * 2 * c240 + c557)  / c239 - ( 2 * c83 * c237 * c238)  / std::pow(c239, 2)) ;
            const double c559 = c243 * c236 + c82 * c16 * ( c82 * c85 * c241 * std::pow(c14, c241 - 1) * c82 + c242 * c236)  + c236 * c243 + c86 * c556;
            const double c560 = 2 * ( 2 * c82 * c236 + c236 * c82 + c14 * c556) ;
            const double c561 = c248 * c247;
            const double c562 = c92 * c251;
            const double c563 = c26 * ( c552 + c553 + c235 * c94 + c21 * ( 0.11125 * c555)  / 4. + c553 + c552 + c254 * c81 + c13 * ( ( (  - 0.0337738 * ( 10.357 * c558 + ( 3.6231 * c555)  / 4. + 0.88026 * c559 + 0.49671 * c560) )  / c91 - c561 / c250 - ( ( c90 * 2 * ( std::pow(c89, 2) + c19 * c246)  + c561)  / c250 - ( 2 * c91 * c248 * c249)  / std::pow(c250, 2)) )  / c93 - c562 / c253 - ( ( 2 * c562)  / c253 - ( 2 * c93 * c92 * c252)  / std::pow(c253, 2)) ) ) ;
            const double c564 = c269 * c95;
            const double c565 = c258 - 1;
            const double c566 = c258 * std::pow(c23, c565);
            const double c567 = 2 * c99;
            const double c568 = ( c544 * c262)  / c545;
            const double c569 = (  - c567)  / c219 - c568;
            const double c570 = c258 * std::pow(c25, c565);
            const double c571 = 2 * c102;
            const double c572 = ( c544 * c267)  / c545;
            const double c573 = (  - c571)  / c219 - c572;
            const double c574 = c260 * c263 + c100 * c24 * ( c100 * c97 * c566 * c100 + c259 * c263)  + c263 * c260 + c98 * c569 + c265 * c268 + c103 * c24 * ( c103 * c97 * c570 * c103 + c264 * c268)  + c268 * c265 + c101 * c573;
            const double c575 = c112 * c271;
            const double c576 = c106 * c280;
            const double c577 = c274 * c273;
            const double c578 = c110 * c277;
            const double c579 = 0.0621814 * ( c575 + c576 + c271 * c112 + c33 * ( 0.2137 * c555)  / 4. + c576 + c575 + c280 * c106 + c30 * ( ( (  - 0.0621814 * ( 7.5957 * c558 + ( 3.5876 * c555)  / 4. + 1.6382 * c559 + 0.49294 * c560) )  / c109 - c577 / c276 - ( ( c108 * 2 * ( std::pow(c107, 2) + c31 * c272)  + c577)  / c276 - ( 2 * c109 * c274 * c275)  / std::pow(c276, 2)) )  / c111 - c578 / c279 - ( ( 2 * c578)  / c279 - ( 2 * c111 * c110 * c278)  / std::pow(c279, 2)) ) ) ;
            const double c580 = c125 * c283;
            const double c581 = c115 * c297;
            const double c582 = c104 * c294;
            const double c583 = c123 * c269;
            const double c584 = c122 * c284;
            const double c585 = c116 * c293;
            const double c586 = c287 * c286;
            const double c587 = c120 * c290;
            const double c588 = c26 * ( c579 - 0.0310907 * ( c584 + c585 + c284 * c122 + c39 * ( 0.20548 * c555)  / 4. + c585 + c584 + c293 * c116 + c36 * ( ( (  - 0.0310907 * ( 0.141189e2 * c558 + ( 6.1977 * c555)  / 4. + 3.3662 * c559 + 0.62517 * c560) )  / c119 - c586 / c289 - ( ( c118 * 2 * ( std::pow(c117, 2) + c37 * c285)  + c586)  / c289 - ( 2 * c119 * c287 * c288)  / std::pow(c289, 2)) )  / c121 - c587 / c292 - ( ( 2 * c587)  / c292 - ( 2 * c121 * c120 * c291)  / std::pow(c292, 2)) ) ) ) ;
            const double c589 = c269 * c123;
            const double c590 = ( c537 + c538 + c226 * c105 + c27 * ( c539 + c540 + c224 * c73 + c7 * ( c541 + c542 + c220 * c71 + c3 * c547 + c542 + c541 + c223 * c69 + c2 * ( (  - c548)  / c219 - c549) )  + c540 + c539 + c225 * c72 + c4 * 2 * ( 2 * c69 * c220 + c220 * c69 + c5 * c547) )  + c538 + c537 + c270 * c74 + c8 * 0.0337738 * ( c550 + c551 + c255 * c104 + c563 + c551 + c550 + c564 + c22 * c574) )  / c29 - c579 + ( c580 + c581 + c283 * c125 + c41 * 4 * ( c282 * c220 + c69 * 3 * ( c69 * c73 + c6 * c220)  + c220 * c282 + c114 * c547)  + c581 + c580 + c297 * c115 + c35 * ( c582 + c583 + c294 * c104 + c588 + c583 + c582 + c589 + c40 * c574) )  / c42;
            const double c591 = c160 * c307;
            const double c592 = c133 * c344;
            const double c593 = c300 - 1;
            const double c594 = c300 * std::pow(c23, c593);
            const double c595 = c300 * std::pow(c25, c593);
            const double c596 = c302 * c263 + c100 * c44 * ( c100 * c128 * c594 * c100 + c301 * c263)  + c263 * c302 + c129 * c569 + c304 * c268 + c103 * c44 * ( c103 * c128 * c595 * c103 + c303 * c268)  + c268 * c304 + c130 * c573;
            const double c597 = 3 * ( c299 * c306 + c132 * 2 * ( std::pow(c132, 2) + c46 * c306)  + c306 * c299 + c127 * c596 / 2.) ;
            const double c598 = c148 * c317;
            const double c599 = c141 * c326;
            const double c600 = c131 * c312;
            const double c601 = c137 * c305;
            const double c602 = c309 * c308;
            const double c603 = c45 * ( ( c134 * c11 * c134 * c75 * c227 * std::pow(c50, c554) * c134)  / Pi / c136 - c602 / c311 - ( ( c135 * 2 * c312 + c602)  / c311 - ( 2 * c136 * c309 * c310)  / std::pow(c311, 2)) ) ;
            const double c604 = c305 * c137;
            const double c605 = 2 * ( 2 * c140 * c316 + c316 * c140 + c53 * ( c315 + c315 + c315 + c1 * 2. * ( c600 + c601 + c312 * c131 + c603 + c601 + c600 + c604 + c51 * c596) )  / 2.) ;
            const double c606 = c143 * c298;
            const double c607 = c126 * c319 + c606;
            const double c608 = c321 * c320;
            const double c609 = std::pow(c323, 2);
            const double c610 = c329 * c328;
            const double c611 = std::pow(c331, 2);
            const double c612 = (  - c48 * 4. * ( c598 + c599 + c317 * c148 + c57 * c605 + c599 + c598 + c326 * c141 + c54 * 0.3109069086965489e-1 * ( c147 * c324 + c146 * c325 + c324 * c147 + c142 * (  - ( c590 / c55 - c606 / c145 - ( c607 / c145 - ( c321 * c318)  / c323)  - ( ( c319 * c126 + c43 * 0.3109069086965489e-1 * c597 + c607)  / c145 - c608 / c323 - ( ( c144 * 2 * ( std::pow(c143, 2) + c55 * c319)  + c608)  / c323 - ( 2 * c145 * c321 * c322)  / c609) ) ) ) ) ) )  / c151 - c610 / c331 - ( ( c150 * 2 * ( std::pow(c149, 2) + c58 * c327)  + c610)  / c331 - ( 2 * c151 * c329 * c330)  / c611) ;
            const double c613 = c155 * c333;
            const double c614 = c153 * c336 + c613;
            const double c615 = c154 * c317;
            const double c616 = c141 * c335;
            const double c617 = c338 * c337;
            const double c618 = std::pow(c340, 2);
            const double c619 = c158 * c341;
            const double c620 = std::pow(c343, 2);
            const double c621 = c105 * c351;
            const double c622 = c74 * c359;
            const double c623 = c73 * c349;
            const double c624 = c72 * c350;
            const double c625 = c71 * c347;
            const double c626 = c69 * c348;
            const double c627 = 2 * c216;
            const double c628 = c543 + c627;
            const double c629 = (  - c628)  / c219 - c546;
            const double c630 = c548 - c627;
            const double c631 = c95 * c358;
            const double c632 = c255 * c173 + c563;
            const double c633 = c631 + c550;
            const double c634 = c97 * c566 * c170;
            const double c635 = 1.9999999999999998 * c216;
            const double c636 = c567 + c635;
            const double c637 = (  - c636)  / c219 - c568;
            const double c638 = c97 * c570 * c172;
            const double c639 = c571 - c635;
            const double c640 = (  - c639)  / c219 - c572;
            const double c641 = c260 * c355 + c100 * c24 * ( c100 * c634 + c259 * c355)  + c263 * c353 + c98 * c637 + c265 * c357 + c103 * c24 * ( c103 * c638 + c264 * c357)  + c268 * c356 + c101 * c640;
            const double c642 = c125 * c361;
            const double c643 = c115 * c363;
            const double c644 = c123 * c358;
            const double c645 = c294 * c173 + c588;
            const double c646 = c644 + c582;
            const double c647 = ( c621 + c622 + c226 * c174 + c27 * ( c623 + c624 + c224 * c167 + c7 * ( c625 + c626 + c220 * c165 + c3 * c629 + c626 + c625 + c223 * c163 + c2 * ( (  - c630)  / c219 - c549) )  + c624 + c623 + c225 * c166 + c4 * 2 * ( 2 * c69 * c347 + c220 * c163 + c5 * c629) )  + c622 + c621 + c270 * c168 + c8 * 0.0337738 * ( c550 + c631 + c632 + c633 + c564 + c22 * c641) )  / c29 - c579 + ( c642 + c643 + c283 * c176 + c41 * 4 * ( c282 * c347 + c69 * 3 * ( c69 * c167 + c6 * c347)  + c220 * c360 + c114 * c629)  + c643 + c642 + c297 * c175 + c35 * ( c582 + c644 + c645 + c646 + c589 + c40 * c641) )  / c42;
            const double c648 = c160 * c370;
            const double c649 = c133 * c397;
            const double c650 = c128 * c594 * c170;
            const double c651 = c128 * c595 * c172;
            const double c652 = c302 * c355 + c100 * c44 * ( c100 * c650 + c301 * c355)  + c263 * c366 + c129 * c637 + c304 * c357 + c103 * c44 * ( c103 * c651 + c303 * c357)  + c268 * c367 + c130 * c640;
            const double c653 = 3 * ( c299 * c369 + c132 * 2 * ( c132 * c179 + c46 * c369)  + c306 * c365 + c127 * c652 / 2.) ;
            const double c654 = c148 * c374;
            const double c655 = c141 * c382;
            const double c656 = c137 * c368;
            const double c657 = c312 * c178 + c603;
            const double c658 = c656 + c600;
            const double c659 = 2 * ( 2 * c140 * c373 + c316 * c182 + c53 * ( c372 + c372 + c315 + c1 * 2. * ( c600 + c656 + c657 + c658 + c604 + c51 * c652) )  / 2.) ;
            const double c660 = c126 * c376 + c143 * c364;
            const double c661 = 2 * c145 * c378;
            const double c662 = 2 * c151 * c385;
            const double c663 = (  - c48 * 4. * ( c654 + c655 + c317 * c188 + c57 * c659 + c655 + c654 + c326 * c183 + c54 * 0.3109069086965489e-1 * ( c147 * c380 + c146 * c381 + c324 * c187 + c142 * (  - ( c647 / c55 - ( c184 * c298)  / c145 - ( c660 / c145 - ( c378 * c318)  / c323)  - ( ( c319 * c177 + c43 * 0.3109069086965489e-1 * c653 + c660)  / c145 - ( c378 * c320)  / c323 - ( ( c144 * 2 * ( c143 * c184 + c55 * c376)  + c321 * c377)  / c323 - ( c661 * c322)  / c609) ) ) ) ) ) )  / c151 - ( c385 * c328)  / c331 - ( ( c150 * 2 * ( c149 * c189 + c58 * c383)  + c329 * c384)  / c331 - ( c662 * c330)  / c611) ;
            const double c664 = c153 * c391 + c155 * c388;
            const double c665 = c154 * c374;
            const double c666 = c141 * c390;
            const double c667 = 2 * c157 * c393;
            const double c668 = 2 * c159 * c196;
            const double c669 = c133 * c410;
            const double c670 = (  - 0.0667245506031492 * c327)  / c151 - ( c329 * c399)  / c331;
            const double c671 = c153 * c404 + c155 * c401;
            const double c672 = c141 * c403;
            const double c673 = 2 * c157 * c406;
            const double c674 = 2 * c159 * c204;
            const double c675 = c411 + c411 + c1 * 0.3109069086965489e-1 * ( c669 + c307 * c205 + c669 + c47 * ( ( ( 0.0667245506031492 * c332 + c48 * c670)  / c63 - ( c202 * c333)  / c157 - ( c671 / c157 - ( c406 * c334)  / c340)  - ( ( c336 * c200 + c61 * 4. * ( c672 + c317 * c201 + c672 + c54 * 0.3109069086965489e-1 * ( c670 + 2 * ( 2 * c152 * c400 + c332 * c199 + c59 * c670) ) )  + c671)  / c157 - ( c406 * c337)  / c340 - ( ( c156 * 2 * ( c155 * c202 + c63 * c404)  + c338 * c405)  / c340 - ( c673 * c339)  / c618) ) )  / c159 - ( c204 * c341)  / c343 - ( ( 2 * c158 * c408)  / c343 - ( c674 * c342)  / c620) ) ) ;
            const double c676 = c133 * c424;
            const double c677 = (  - 0.1334491012062984 * c327)  / c151 - ( c329 * c413)  / c331;
            const double c678 = c153 * c418 + c155 * c415;
            const double c679 = c141 * c417;
            const double c680 = 2 * c157 * c420;
            const double c681 = 2 * c159 * c213;
            const double c682 = ( -2 * c216)  / c219;
            const double c683 = c682 - ( c628 / c219 - ( c544 * c217)  / c545) ;
            const double c684 = c173 * c255;
            const double c685 = c95 * c437;
            const double c686 = c684 + c685 + c632;
            const double c687 = c24 * ( c170 * c634 + c259 * c434) ;
            const double c688 = ( -1.9999999999999998 * c216)  / c219;
            const double c689 = c688 - ( c636 / c219 - ( c544 * c261)  / c545) ;
            const double c690 = c24 * ( c172 * c638 + c264 * c436) ;
            const double c691 =  - ( c688 + c639 / c219 - ( c544 * c266)  / c545) ;
            const double c692 = c353 * c355 + c100 * c687 + c355 * c353 + c98 * c689 + c356 * c357 + c103 * c690 + c357 * c356 + c101 * c691;
            const double c693 = 3 * ( c163 * c167 + c6 * c427) ;
            const double c694 = c173 * c294;
            const double c695 = c123 * c437;
            const double c696 = c694 + c695 + c645;
            const double c697 = ( c174 * c351 + c74 * c438 + c351 * c174 + c27 * ( c167 * c349 + c72 * c431 + c349 * c167 + c7 * ( c165 * c347 + c69 * c429 + c347 * c165 + c3 * c683 + c163 * c348 + c71 * c427 + c348 * c163 + c2 * (  - ( c682 + c630 / c219 - ( c544 * c221)  / c545) ) )  + c166 * c350 + c73 * c430 + c350 * c166 + c4 * 2 * ( c163 * c347 + c69 * c427 + c347 * c163 + c5 * c683) )  + c168 * c359 + c105 * c432 + c359 * c168 + c8 * 0.0337738 * ( c686 + c633 + c358 * c95 + c22 * c692) )  / c29 - c579 + ( c176 * c361 + c115 * c440 + c361 * c176 + c41 * 4 * ( c360 * c347 + c69 * c693 + c347 * c360 + c114 * c683)  + c175 * c363 + c125 * c439 + c363 * c175 + c35 * ( c696 + c646 + c358 * c123 + c40 * c692) )  / c42;
            const double c698 = 2 * ( std::pow(c179, 2) + c46 * c443) ;
            const double c699 = c44 * ( c170 * c650 + c301 * c434) ;
            const double c700 = c44 * ( c172 * c651 + c303 * c436) ;
            const double c701 = c366 * c355 + c100 * c699 + c355 * c366 + c129 * c689 + c367 * c357 + c103 * c700 + c357 * c367 + c130 * c691;
            const double c702 = 3 * ( c365 * c369 + c132 * c698 + c369 * c365 + c127 * c701 / 2.) ;
            const double c703 = c178 * c312;
            const double c704 = c137 * c442;
            const double c705 = c703 + c704 + c657;
            const double c706 = 2 * ( c182 * c373 + c140 * c446 + c373 * c182 + c53 * ( c445 + c372 + c372 + c1 * 2. * ( c705 + c658 + c368 * c137 + c51 * c701) )  / 2.) ;
            const double c707 = c184 * c364;
            const double c708 = c378 * c377;
            const double c709 = 2 * ( std::pow(c184, 2) + c55 * c449) ;
            const double c710 = c385 * c384;
            const double c711 = 2 * ( std::pow(c189, 2) + c58 * c455) ;
            const double c712 = (  - c48 * 4. * ( c188 * c374 + c141 * c454 + c374 * c188 + c57 * c706 + c183 * c382 + c148 * c447 + c382 * c183 + c54 * 0.3109069086965489e-1 * ( c187 * c380 + c146 * c453 + c380 * c187 + c142 * (  - ( c697 / c55 - c707 / c145 - ( ( c126 * c449 + c707)  / c145 - ( c378 * c375)  / c323)  - ( ( c376 * c177 + c43 * 0.3109069086965489e-1 * c702 + c177 * c376 + c143 * c441)  / c145 - c708 / c323 - ( ( c144 * c709 + c708)  / c323 - ( c661 * c379)  / c609) ) ) ) ) ) )  / c151 - c710 / c331 - ( ( c150 * c711 + c710)  / c331 - ( c662 * c386)  / c611) ;
            const double c713 = c194 * c388;
            const double c714 = c393 * c392;
            const double c715 = 2 * ( std::pow(c194, 2) + c63 * c462) ;
            const double c716 = c196 * c395;
            const double c717 = (  - 0.0667245506031492 * c383)  / c151 - ( c385 * c399)  / c331;
            const double c718 = 2 * ( c194 * c202 + c63 * c474) ;
            const double c719 = c480 + c411 + c1 * 0.3109069086965489e-1 * ( c133 * c479 + c370 * c205 + c180 * c410 + c47 * ( ( ( 0.0667245506031492 * c387 + c48 * c717)  / c63 - ( c202 * c388)  / c157 - ( ( c153 * c474 + c194 * c401)  / c157 - ( c406 * c389)  / c340)  - ( ( c391 * c200 + c61 * 4. * ( c141 * c473 + c374 * c201 + c183 * c403 + c54 * 0.3109069086965489e-1 * ( c717 + 2 * ( c191 * c400 + c152 * c470 + c387 * c199 + c59 * c717) ) )  + c192 * c404 + c155 * c471)  / c157 - ( c406 * c392)  / c340 - ( ( c156 * c718 + c393 * c405)  / c340 - ( c673 * c394)  / c618) ) )  / c159 - ( c204 * c395)  / c343 - ( ( c158 * c477 + c196 * c408)  / c343 - ( c674 * c396)  / c620) ) ) ;
            const double c720 = (  - 0.1334491012062984 * c383)  / c151 - ( c385 * c413)  / c331;
            const double c721 = 2 * ( c194 * c211 + c63 * c487) ;
            const double c722 = c202 * c401;
            const double c723 = c406 * c405;
            const double c724 = 2 * ( std::pow(c202, 2) + c63 * c497) ;
            const double c725 = c204 * c408;
            const double c726 = c503 + c1 * 0.3109069086965489e-1 * ( c133 * c502 + c47 * ( ( ( 2 * 0.0667245506031492 * c400)  / c63 - c722 / c157 - ( ( c153 * c497 + c722)  / c157 - ( c406 * c402)  / c340)  - ( ( c404 * c200 + c61 * 4. * ( c141 * c496 + c54 * 0.3109069086965489e-1 * 2 * ( c199 * c400 + c400 * c199) )  + c200 * c404 + c155 * c494)  / c157 - c723 / c340 - ( ( c156 * c724 + c723)  / c340 - ( c673 * c407)  / c618) ) )  / c159 - c725 / c343 - ( ( c158 * c500 + c725)  / c343 - ( c674 * c409)  / c620) ) ) ;
            const double c727 = 0.0667245506031492 * c414;
            const double c728 = 0.1334491012062984 * c400;
            const double c729 = c211 * c401;
            const double c730 = c202 * c415;
            const double c731 = c420 * c405;
            const double c732 = 2 * ( c202 * c211 + c63 * c510) ;
            const double c733 = c406 * c419;
            const double c734 = c213 * c408;
            const double c735 = c204 * c422;
            const double c736 = c211 * c415;
            const double c737 = c420 * c419;
            const double c738 = 2 * ( std::pow(c211, 2) + c63 * c521) ;
            const double c739 = c213 * c422;
            const double c740 = 2 * ( c211 * c202 + c63 * c530) ;
            const double c741 = c174 * c432;
            const double c742 = c168 * c438;
            const double c743 = c167 * c430;
            const double c744 = c166 * c431;
            const double c745 = c165 * c427;
            const double c746 = c163 * c429;
            const double c747 = (  - 2 * c162)  / c219 - ( c544 * c426)  / c545;
            const double c748 = (  - 2 * c169)  / c219 - ( c544 * c433)  / c545;
            const double c749 = (  - 2 * c171)  / c219 - ( c544 * c435)  / c545;
            const double c750 = c353 * c434 + c170 * c687 + c434 * c353 + c98 * c748 + c356 * c436 + c172 * c690 + c436 * c356 + c101 * c749;
            const double c751 = c176 * c439;
            const double c752 = c175 * c440;
            const double c753 = ( c741 + c742 + c432 * c174 + c27 * ( c743 + c744 + c430 * c167 + c7 * ( c745 + c746 + c427 * c165 + c3 * c747 + c746 + c745 + c429 * c163 + c2 * ( (  - 2 * c164)  / c219 - ( c544 * c428)  / c545) )  + c744 + c743 + c431 * c166 + c4 * 2 * ( 2 * c163 * c427 + c427 * c163 + c5 * c747) )  + c742 + c741 + c438 * c168 + c8 * 0.0337738 * ( c686 + c685 + c684 + c437 * c95 + c22 * c750) )  / c29 - c579 + ( c751 + c752 + c439 * c176 + c41 * 4 * ( c360 * c427 + c163 * c693 + c427 * c360 + c114 * c747)  + c752 + c751 + c440 * c175 + c35 * ( c696 + c695 + c694 + c437 * c123 + c40 * c750) )  / c42;
            const double c754 = c197 * c444;
            const double c755 = c180 * c467;
            const double c756 = c366 * c434 + c170 * c699 + c434 * c366 + c129 * c748 + c367 * c436 + c172 * c700 + c436 * c367 + c130 * c749;
            const double c757 = 3 * ( c365 * c443 + c179 * c698 + c443 * c365 + c127 * c756 / 2.) ;
            const double c758 = c188 * c447;
            const double c759 = c183 * c454;
            const double c760 = 2 * ( 2 * c182 * c446 + c446 * c182 + c53 * ( c445 + c445 + c445 + c1 * 2. * ( c705 + c704 + c703 + c442 * c137 + c51 * c756) )  / 2.) ;
            const double c761 = c184 * c441;
            const double c762 = c177 * c449 + c761;
            const double c763 = c378 * c450;
            const double c764 = c385 * c456;
            const double c765 = (  - c48 * 4. * ( c758 + c759 + c447 * c188 + c57 * c760 + c759 + c758 + c454 * c183 + c54 * 0.3109069086965489e-1 * ( c187 * c452 + c186 * c453 + c452 * c187 + c142 * (  - ( c753 / c55 - c761 / c145 - ( c762 / c145 - ( c378 * c448)  / c323)  - ( ( c449 * c177 + c43 * 0.3109069086965489e-1 * c757 + c762)  / c145 - c763 / c323 - ( ( c185 * c709 + c763)  / c323 - ( c661 * c451)  / c609) ) ) ) ) ) )  / c151 - c764 / c331 - ( ( c190 * c711 + c764)  / c331 - ( c662 * c457)  / c611) ;
            const double c766 = c194 * c459;
            const double c767 = c192 * c462 + c766;
            const double c768 = c193 * c447;
            const double c769 = c183 * c461;
            const double c770 = c393 * c463;
            const double c771 = c196 * c465;
            const double c772 = c180 * c479;
            const double c773 = (  - 0.0667245506031492 * c455)  / c151 - ( c385 * c469)  / c331;
            const double c774 = c192 * c474 + c194 * c471;
            const double c775 = c183 * c473;
            const double c776 = c480 + c480 + c1 * 0.3109069086965489e-1 * ( c772 + c444 * c205 + c772 + c47 * ( ( ( 0.0667245506031492 * c458 + c48 * c773)  / c63 - ( c202 * c459)  / c157 - ( c774 / c157 - ( c406 * c460)  / c340)  - ( ( c462 * c200 + c61 * 4. * ( c775 + c447 * c201 + c775 + c54 * 0.3109069086965489e-1 * ( c773 + 2 * ( 2 * c191 * c470 + c458 * c199 + c59 * c773) ) )  + c774)  / c157 - ( c406 * c463)  / c340 - ( ( c195 * c718 + c393 * c475)  / c340 - ( c673 * c464)  / c618) ) )  / c159 - ( c204 * c465)  / c343 - ( ( 2 * c196 * c477)  / c343 - ( c674 * c466)  / c620) ) ) ;
            const double c777 = c180 * c492;
            const double c778 = (  - 0.1334491012062984 * c455)  / c151 - ( c385 * c482)  / c331;
            const double c779 = c192 * c487 + c194 * c484;
            const double c780 = c183 * c486;
            const double c781 = c202 * c471;
            const double c782 = c406 * c475;
            const double c783 = c204 * c477;
            const double c784 = c503 + c1 * 0.3109069086965489e-1 * ( c180 * c502 + c47 * ( ( ( 2 * 0.0667245506031492 * c470)  / c63 - c781 / c157 - ( ( c192 * c497 + c781)  / c157 - ( c406 * c472)  / c340)  - ( ( c474 * c200 + c61 * 4. * ( c183 * c496 + c54 * 0.3109069086965489e-1 * 2 * ( c199 * c470 + c470 * c199) )  + c200 * c474 + c194 * c494)  / c157 - c782 / c340 - ( ( c195 * c724 + c782)  / c340 - ( c673 * c476)  / c618) ) )  / c159 - c783 / c343 - ( ( c196 * c500 + c783)  / c343 - ( c674 * c478)  / c620) ) ) ;
            const double c785 = 0.0667245506031492 * c483;
            const double c786 = 0.1334491012062984 * c470;
            const double c787 = c211 * c471;
            const double c788 = c202 * c484;
            const double c789 = c420 * c475;
            const double c790 = c406 * c488;
            const double c791 = c213 * c477;
            const double c792 = c204 * c490;
            const double c793 = c211 * c484;
            const double c794 = c420 * c488;
            const double c795 = c213 * c490;
            const double c796 = c202 * c494;
            const double c797 = c200 * c497 + c796;
            const double c798 = c406 * c498;
            const double c799 = c204 * c500;
            const double c800 = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c796)  / c157 - ( c797 / c157 - ( c406 * c495)  / c340)  - ( ( c497 * c200 + c797)  / c157 - c798 / c340 - ( ( c203 * c724 + c798)  / c340 - ( c673 * c499)  / c618) ) )  / c159 - c799 / c343 - ( ( 2 * c799)  / c343 - ( c674 * c501)  / c620) ) ;
            const double c801 = c211 * c494;
            const double c802 = c202 * c507;
            const double c803 = c200 * c510 + c802;
            const double c804 = c420 * c498;
            const double c805 = c406 * c512;
            const double c806 = c213 * c500;
            const double c807 = c204 * c514;
            const double c808 = c211 * c507;
            const double c809 = c202 * c518;
            const double c810 = c420 * c512;
            const double c811 = c213 * c514;
            const double c812 = c204 * c524;
            const double c813 = c200 * c530 + c801;
            const double c814 = c202 * c528;
            const double c815 = c209 * c497 + c814;
            const double c816 = c204 * c533;
            const double c817 = c211 * c518;
            const double c818 = c209 * c521 + c817;
            const double c819 = c420 * c522;
            const double c820 = c213 * c524;
            const double c821 = c209 * c530 + c211 * c528;
            const double c822 = c406 * c531;
            if (rhoa >= eps)
                result.d3e_drarara = c345 + c345 + c345 + c1 * ( c590 + 0.3109069086965489e-1 * ( c591 + c592 + c307 * c160 + c65 * c597 + c592 + c591 + c344 * c133 + c47 * ( ( ( c48 * c612)  / c63 - c613 / c157 - ( c614 / c157 - ( c338 * c334)  / c340)  - ( ( c336 * c153 + c61 * 4. * ( c615 + c616 + c317 * c154 + c62 * c605 + c616 + c615 + c335 * c141 + c54 * 0.3109069086965489e-1 * ( c612 + 2 * ( 2 * c152 * c332 + c332 * c152 + c59 * c612) ) )  + c614)  / c157 - c617 / c340 - ( ( c156 * 2 * ( std::pow(c155, 2) + c63 * c336)  + c617)  / c340 - ( 2 * c157 * c338 * c339)  / c618) ) )  / c159 - c619 / c343 - ( ( 2 * c619)  / c343 - ( 2 * c159 * c158 * c342)  / c620) ) ) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c398 + c398 + c345 + c1 * ( c647 + 0.3109069086965489e-1 * ( c648 + c649 + c307 * c197 + c65 * c653 + c649 + c648 + c344 * c180 + c47 * ( ( ( c48 * c663)  / c63 - ( c194 * c333)  / c157 - ( c664 / c157 - ( c393 * c334)  / c340)  - ( ( c336 * c192 + c61 * 4. * ( c665 + c666 + c317 * c193 + c62 * c659 + c666 + c665 + c335 * c183 + c54 * 0.3109069086965489e-1 * ( c663 + 2 * ( 2 * c152 * c387 + c332 * c191 + c59 * c663) ) )  + c664)  / c157 - ( c393 * c337)  / c340 - ( ( c156 * 2 * ( c155 * c194 + c63 * c391)  + c338 * c392)  / c340 - ( c667 * c339)  / c618) ) )  / c159 - ( c196 * c341)  / c343 - ( ( 2 * c158 * c395)  / c343 - ( c668 * c342)  / c620) ) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = c675;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_draragab = c425 + c425 + c1 * 0.3109069086965489e-1 * ( c676 + c307 * c214 + c676 + c47 * ( ( ( 0.1334491012062984 * c332 + c48 * c677)  / c63 - ( c211 * c333)  / c157 - ( c678 / c157 - ( c420 * c334)  / c340)  - ( ( c336 * c209 + c61 * 4. * ( c679 + c317 * c210 + c679 + c54 * 0.3109069086965489e-1 * ( c677 + 2 * ( 2 * c152 * c414 + c332 * c208 + c59 * c677) ) )  + c678)  / c157 - ( c420 * c337)  / c340 - ( ( c156 * 2 * ( c155 * c211 + c63 * c418)  + c338 * c419)  / c340 - ( c680 * c339)  / c618) ) )  / c159 - ( c213 * c341)  / c343 - ( ( 2 * c158 * c422)  / c343 - ( c681 * c342)  / c620) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = c675;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c468 + c398 + c398 + c1 * ( c697 + 0.3109069086965489e-1 * ( c197 * c370 + c133 * c467 + c370 * c197 + c65 * c702 + c180 * c397 + c160 * c444 + c397 * c180 + c47 * ( ( ( c48 * c712)  / c63 - c713 / c157 - ( ( c153 * c462 + c713)  / c157 - ( c393 * c389)  / c340)  - ( ( c391 * c192 + c61 * 4. * ( c193 * c374 + c141 * c461 + c374 * c193 + c62 * c706 + c183 * c390 + c154 * c447 + c390 * c183 + c54 * 0.3109069086965489e-1 * ( c712 + 2 * ( c191 * c387 + c152 * c458 + c387 * c191 + c59 * c712) ) )  + c192 * c391 + c155 * c459)  / c157 - c714 / c340 - ( ( c156 * c715 + c714)  / c340 - ( c667 * c394)  / c618) ) )  / c159 - c716 / c343 - ( ( c158 * c465 + c716)  / c343 - ( c668 * c396)  / c620) ) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = c719;
            if (rhoa >= eps && rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drarbgab = c493 + c425 + c1 * 0.3109069086965489e-1 * ( c133 * c492 + c370 * c214 + c180 * c424 + c47 * ( ( ( 0.1334491012062984 * c387 + c48 * c720)  / c63 - ( c211 * c388)  / c157 - ( ( c153 * c487 + c194 * c415)  / c157 - ( c420 * c389)  / c340)  - ( ( c391 * c209 + c61 * 4. * ( c141 * c486 + c374 * c210 + c183 * c417 + c54 * 0.3109069086965489e-1 * ( c720 + 2 * ( c191 * c414 + c152 * c483 + c387 * c208 + c59 * c720) ) )  + c192 * c418 + c155 * c484)  / c157 - ( c420 * c392)  / c340 - ( ( c156 * c721 + c393 * c419)  / c340 - ( c680 * c394)  / c618) ) )  / c159 - ( c213 * c395)  / c343 - ( ( c158 * c490 + c196 * c422)  / c343 - ( c681 * c396)  / c620) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = c719;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = c726;
            if (rhoa >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragaagab = c517 + c1 * 0.3109069086965489e-1 * ( c133 * c516 + c47 * ( ( ( c727 + c728)  / c63 - c729 / c157 - ( ( c153 * c510 + c730)  / c157 - ( c420 * c402)  / c340)  - ( ( c404 * c209 + c61 * 4. * ( c141 * c509 + c54 * 0.3109069086965489e-1 * 2 * ( c199 * c414 + c400 * c208) )  + c200 * c418 + c155 * c507)  / c157 - c731 / c340 - ( ( c156 * c732 + c733)  / c340 - ( c680 * c407)  / c618) ) )  / c159 - c734 / c343 - ( ( c158 * c514 + c735)  / c343 - ( c681 * c409)  / c620) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = c726;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragabgab = c527 + c1 * 0.3109069086965489e-1 * ( c133 * c526 + c47 * ( ( ( 2 * 0.1334491012062984 * c414)  / c63 - c736 / c157 - ( ( c153 * c521 + c736)  / c157 - ( c420 * c416)  / c340)  - ( ( c418 * c209 + c61 * 4. * ( c141 * c520 + c54 * 0.3109069086965489e-1 * 2 * ( c208 * c414 + c414 * c208) )  + c209 * c418 + c155 * c518)  / c157 - c737 / c340 - ( ( c156 * c738 + c737)  / c340 - ( c680 * c421)  / c618) ) )  / c159 - c739 / c343 - ( ( c158 * c524 + c739)  / c343 - ( c681 * c423)  / c620) ) ) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragabgbb = c536 + c1 * 0.3109069086965489e-1 * ( c133 * c535 + c47 * ( ( ( c728 + c727)  / c63 - c730 / c157 - ( ( c153 * c530 + c729)  / c157 - ( c406 * c416)  / c340)  - ( ( c418 * c200 + c61 * 4. * ( c141 * c529 + c54 * 0.3109069086965489e-1 * 2 * ( c208 * c400 + c414 * c199) )  + c209 * c404 + c155 * c528)  / c157 - c733 / c340 - ( ( c156 * c740 + c731)  / c340 - ( c673 * c421)  / c618) ) )  / c159 - c735 / c343 - ( ( c158 * c533 + c734)  / c343 - ( c674 * c423)  / c620) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = c726;
            if (rhob >= eps)
                result.d3e_drbrbrb = c468 + c468 + c468 + c1 * ( c753 + 0.3109069086965489e-1 * ( c754 + c755 + c444 * c197 + c65 * c757 + c755 + c754 + c467 * c180 + c47 * ( ( ( c48 * c765)  / c63 - c766 / c157 - ( c767 / c157 - ( c393 * c460)  / c340)  - ( ( c462 * c192 + c61 * 4. * ( c768 + c769 + c447 * c193 + c62 * c760 + c769 + c768 + c461 * c183 + c54 * 0.3109069086965489e-1 * ( c765 + 2 * ( 2 * c191 * c458 + c458 * c191 + c59 * c765) ) )  + c767)  / c157 - c770 / c340 - ( ( c195 * c715 + c770)  / c340 - ( c667 * c464)  / c618) ) )  / c159 - c771 / c343 - ( ( 2 * c771)  / c343 - ( c668 * c466)  / c620) ) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = c776;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbrbgab = c493 + c493 + c1 * 0.3109069086965489e-1 * ( c777 + c444 * c214 + c777 + c47 * ( ( ( 0.1334491012062984 * c458 + c48 * c778)  / c63 - ( c211 * c459)  / c157 - ( c779 / c157 - ( c420 * c460)  / c340)  - ( ( c462 * c209 + c61 * 4. * ( c780 + c447 * c210 + c780 + c54 * 0.3109069086965489e-1 * ( c778 + 2 * ( 2 * c191 * c483 + c458 * c208 + c59 * c778) ) )  + c779)  / c157 - ( c420 * c463)  / c340 - ( ( c195 * c721 + c393 * c488)  / c340 - ( c680 * c464)  / c618) ) )  / c159 - ( c213 * c465)  / c343 - ( ( 2 * c196 * c490)  / c343 - ( c681 * c466)  / c620) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = c776;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = c784;
            if (rhob >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgaagab = c517 + c1 * 0.3109069086965489e-1 * ( c180 * c516 + c47 * ( ( ( c785 + c786)  / c63 - c787 / c157 - ( ( c192 * c510 + c788)  / c157 - ( c420 * c472)  / c340)  - ( ( c474 * c209 + c61 * 4. * ( c183 * c509 + c54 * 0.3109069086965489e-1 * 2 * ( c199 * c483 + c470 * c208) )  + c200 * c487 + c194 * c507)  / c157 - c789 / c340 - ( ( c195 * c732 + c790)  / c340 - ( c680 * c476)  / c618) ) )  / c159 - c791 / c343 - ( ( c196 * c514 + c792)  / c343 - ( c681 * c478)  / c620) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = c784;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgabgab = c527 + c1 * 0.3109069086965489e-1 * ( c180 * c526 + c47 * ( ( ( 2 * 0.1334491012062984 * c483)  / c63 - c793 / c157 - ( ( c192 * c521 + c793)  / c157 - ( c420 * c485)  / c340)  - ( ( c487 * c209 + c61 * 4. * ( c183 * c520 + c54 * 0.3109069086965489e-1 * 2 * ( c208 * c483 + c483 * c208) )  + c209 * c487 + c194 * c518)  / c157 - c794 / c340 - ( ( c195 * c738 + c794)  / c340 - ( c680 * c489)  / c618) ) )  / c159 - c795 / c343 - ( ( c196 * c524 + c795)  / c343 - ( c681 * c491)  / c620) ) ) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgabgbb = c536 + c1 * 0.3109069086965489e-1 * ( c180 * c535 + c47 * ( ( ( c786 + c785)  / c63 - c788 / c157 - ( ( c192 * c530 + c787)  / c157 - ( c406 * c485)  / c340)  - ( ( c487 * c200 + c61 * 4. * ( c183 * c529 + c54 * 0.3109069086965489e-1 * 2 * ( c208 * c470 + c483 * c199) )  + c209 * c474 + c194 * c528)  / c157 - c790 / c340 - ( ( c195 * c740 + c789)  / c340 - ( c673 * c489)  / c618) ) )  / c159 - c792 / c343 - ( ( c196 * c533 + c791)  / c343 - ( c674 * c491)  / c620) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = c784;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = c800;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagaagab = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c801)  / c157 - ( c803 / c157 - ( c420 * c495)  / c340)  - ( ( c497 * c209 + c803)  / c157 - c804 / c340 - ( ( c203 * c732 + c805)  / c340 - ( c680 * c499)  / c618) ) )  / c159 - c806 / c343 - ( ( 2 * c807)  / c343 - ( c681 * c501)  / c620) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = c800;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagabgab = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c808)  / c157 - ( ( c200 * c521 + c808)  / c157 - ( c420 * c508)  / c340)  - ( ( c510 * c209 + c209 * c510 + c809)  / c157 - c810 / c340 - ( ( c203 * c738 + c810)  / c340 - ( c680 * c513)  / c618) ) )  / c159 - c811 / c343 - ( ( c812 + c811)  / c343 - ( c681 * c515)  / c620) ) ;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagabgbb = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c802)  / c157 - ( c813 / c157 - ( c406 * c508)  / c340)  - ( ( c510 * c200 + c815)  / c157 - c805 / c340 - ( ( c203 * c740 + c804)  / c340 - ( c673 * c513)  / c618) ) )  / c159 - c807 / c343 - ( ( c816 + c806)  / c343 - ( c674 * c515)  / c620) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = c800;
            if (std::abs(gammaab) >= eps_gamma)
                result.d3e_dgabgabgab = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c817)  / c157 - ( c818 / c157 - ( c420 * c519)  / c340)  - ( ( c521 * c209 + c818)  / c157 - c819 / c340 - ( ( c212 * c738 + c819)  / c340 - ( c680 * c523)  / c618) ) )  / c159 - c820 / c343 - ( ( 2 * c820)  / c343 - ( c681 * c525)  / c620) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgabgbb = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c809)  / c157 - ( c821 / c157 - ( c406 * c519)  / c340)  - ( ( c521 * c200 + c821)  / c157 - ( c406 * c522)  / c340 - ( ( c212 * c740 + c420 * c531)  / c340 - ( c673 * c523)  / c618) ) )  / c159 - c812 / c343 - ( ( 2 * c213 * c533)  / c343 - ( c674 * c525)  / c620) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgbbgbb = c1 * 0.3109069086965489e-1 * c47 * ( ( (  - c814)  / c157 - ( c815 / c157 - ( c406 * c511)  / c340)  - ( ( c530 * c200 + c813)  / c157 - c822 / c340 - ( ( c212 * c724 + c822)  / c340 - ( c673 * c532)  / c618) ) )  / c159 - c816 / c343 - ( ( c806 + c816)  / c343 - ( c674 * c534)  / c620) ) ;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = c800;


            return result;
        }
    }
}

