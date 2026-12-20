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
            const double c48 = std::pow(Pi, 2);
            const double c49 = 3. * c48 * c1;
            const double c50 = std::sqrt(std::pow(c49, c11) / Pi);
            const double c51 = 2. * c50 * c45;
            const double c52 = ( c1 * c51)  / 2.;
            const double c53 = std::pow(c52, -2);
            const double c54 = gammaaa + 2 * gammaab + gammabb;
            const double c55 = 0.06672455060314922 * c53 * c54;
            const double c56 = 0.3109069086965489e-1 * c47;
            const double c57 =  - c43 / c56;
            const double c58 = 0.1243627634786195 * std::expm1(c57);
            const double c59 = c55 / c58;
            const double c60 = 0.3109069086965489e-1 * ( c59 + std::pow(c59, 2) + 1) ;
            const double c61 = std::pow(c60, -1);
            const double c62 = c59 + 1;
            const double c63 = c62 * c55;
            const double c64 = ( c61 * c63)  / 4.;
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
            const double c134 = std::pow(c60, -2);
            const double c135 = std::pow(c52, -3);
            const double c136 = 3. * c48;
            const double c137 = ( c11 * std::pow(c49, c75) * c136)  / Pi;
            const double c138 = 2 * c50;
            const double c139 = c137 / c138;
            const double c140 = c45 * c139;
            const double c141 = 2. * ( c140 + c50 * c131) ;
            const double c142 = ( c51 + c1 * c141)  / 2.;
            const double c143 = -2 * c135 * c142;
            const double c144 = 0.0667245506031492 * c54 * c143;
            const double c145 = std::exp(c57);
            const double c146 = 0.3109069086965489e-1 * c133;
            const double c147 = c146 * c43;
            const double c148 = std::pow(c56, 2);
            const double c149 =  - ( c126 / c56 - c147 / c148) ;
            const double c150 = c145 * c149;
            const double c151 = 0.1243627634786195 * c150;
            const double c152 = c151 * c55;
            const double c153 = std::pow(c58, 2);
            const double c154 = c144 / c58 - c152 / c153;
            const double c155 = 0.3109069086965489e-1 * ( c154 + 2 * c59 * c154) ;
            const double c156 =  - c134 * c155;
            const double c157 = c55 * c154 + c62 * c144;
            const double c158 = ( c63 * c156 + c61 * c157)  / 4.;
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
            const double c181 = 2. * ( c140 + c50 * c178) ;
            const double c182 = ( c51 + c1 * c181)  / 2.;
            const double c183 = -2 * c135 * c182;
            const double c184 = 0.0667245506031492 * c54 * c183;
            const double c185 = 0.3109069086965489e-1 * c180;
            const double c186 = c185 * c43;
            const double c187 =  - ( c177 / c56 - c186 / c148) ;
            const double c188 = c145 * c187;
            const double c189 = 0.1243627634786195 * c188;
            const double c190 = c189 * c55;
            const double c191 = c184 / c58 - c190 / c153;
            const double c192 = 0.3109069086965489e-1 * ( c191 + 2 * c59 * c191) ;
            const double c193 =  - c134 * c192;
            const double c194 = c55 * c191 + c62 * c184;
            const double c195 = ( c63 * c193 + c61 * c194)  / 4.;
            const double c196 = c195 / c159;
            const double c197 = c177 + 0.3109069086965489e-1 * ( c65 * c180 + c47 * c196) ;
            const double c198 = 0.0667245506031492 * c53;
            const double c199 = c198 / c58;
            const double c200 = 0.3109069086965489e-1 * ( c199 + 2 * c59 * c199) ;
            const double c201 =  - c134 * c200;
            const double c202 = c55 * c199 + c62 * c198;
            const double c203 = ( c63 * c201 + c61 * c202)  / 4.;
            const double c204 = c203 / c159;
            const double c205 = 0.3109069086965489e-1 * c47 * c204;
            const double c206 = c1 * c205;
            const double c207 = 0.0667245506031492 * 2 * c53;
            const double c208 = c207 / c58;
            const double c209 = 0.3109069086965489e-1 * ( c208 + 2 * c59 * c208) ;
            const double c210 =  - c134 * c209;
            const double c211 = c55 * c208 + c62 * c207;
            const double c212 = ( c63 * c210 + c61 * c211)  / 4.;
            const double c213 = c212 / c159;
            const double c214 = 0.3109069086965489e-1 * c47 * c213;
            if (rhoa >= eps)
                result.de_dra = c66 + c1 * c161;
            if (rhob >= eps)
                result.de_drb = c66 + c1 * c197;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c206;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c214;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c206;


            if (n < 2)
                return result;

            // Second derivatives

            const double c215 = 2 * c1;
            const double c216 = c215 * c67;
            const double c217 =  - c216;
            const double c218 = std::pow(c68, 2);
            const double c219 = c217 / c218;
            const double c220 = c215 * c70;
            const double c221 =  - c220;
            const double c222 = c221 / c218;
            const double c223 = c69 * c71 + c3 * c219 + c71 * c69 + c2 * c222;
            const double c224 = 2 * ( std::pow(c69, 2) + c5 * c219) ;
            const double c225 = c72 * c73 + c7 * c223 + c73 * c72 + c4 * c224;
            const double c226 = c75 - 1;
            const double c227 = c75 * std::pow(c10, c226);
            const double c228 = c11 * c227 * c79;
            const double c229 = 2 * c9 * Pi;
            const double c230 =  - c229 * c77;
            const double c231 = std::pow(c78, 2);
            const double c232 = c230 / c231;
            const double c233 = c79 * c228 + c76 * c232;
            const double c234 = ( 0.11125 * c233)  / 4.;
            const double c235 = c233 / 4.;
            const double c236 = 2 * c84;
            const double c237 = c236 * c82;
            const double c238 = std::pow(c83, 2);
            const double c239 = c235 / c83 - c237 / c238;
            const double c240 = c85 - 1;
            const double c241 = c85 * std::pow(c14, c240);
            const double c242 = c16 * c241 * c82;
            const double c243 = c82 * c242 + c86 * c235;
            const double c244 = 2 * ( std::pow(c82, 2) + c14 * c235) ;
            const double c245 = 0.0337738 * ( 10.357 * c239 + ( 3.6231 * c233)  / 4. + 0.88026 * c243 + 0.49671 * c244) ;
            const double c246 =  - c245;
            const double c247 = 2 * c19 * c89;
            const double c248 = c247 * c90;
            const double c249 = std::pow(c91, 2);
            const double c250 = c246 / c91 - c248 / c249;
            const double c251 = std::pow(c92, 2);
            const double c252 = std::pow(c93, 2);
            const double c253 = c250 / c93 - c251 / c252;
            const double c254 = c81 * c94 + c21 * c234 + c94 * c81 + c13 * c253;
            const double c255 = c26 * c254;
            const double c256 = c104 * c95;
            const double c257 = c97 - 1;
            const double c258 = c97 * std::pow(c23, c257);
            const double c259 = c24 * c258 * c100;
            const double c260 = c215 * c99;
            const double c261 =  - c260;
            const double c262 = c261 / c218;
            const double c263 = c97 * std::pow(c25, c257);
            const double c264 = c24 * c263 * c103;
            const double c265 = c215 * c102;
            const double c266 =  - c265;
            const double c267 = c266 / c218;
            const double c268 = c100 * c259 + c98 * c262 + c103 * c264 + c101 * c267;
            const double c269 = 0.0337738 * ( c95 * c104 + c255 + c256 + c22 * c268) ;
            const double c270 = ( 0.2137 * c233)  / 4.;
            const double c271 = 0.0621814 * ( 7.5957 * c239 + ( 3.5876 * c233)  / 4. + 1.6382 * c243 + 0.49294 * c244) ;
            const double c272 =  - c271;
            const double c273 = 2 * c31 * c107;
            const double c274 = c273 * c108;
            const double c275 = std::pow(c109, 2);
            const double c276 = c272 / c109 - c274 / c275;
            const double c277 = std::pow(c110, 2);
            const double c278 = std::pow(c111, 2);
            const double c279 = c276 / c111 - c277 / c278;
            const double c280 = 0.0621814 * ( c106 * c112 + c33 * c270 + c112 * c106 + c30 * c279) ;
            const double c281 = 3 * c6 * c69;
            const double c282 = 4 * ( c69 * c281 + c114 * c219) ;
            const double c283 = ( 0.20548 * c233)  / 4.;
            const double c284 = 0.0310907 * ( 0.141189e2 * c239 + ( 6.1977 * c233)  / 4. + 3.3662 * c243 + 0.62517 * c244) ;
            const double c285 =  - c284;
            const double c286 = 2 * c37 * c117;
            const double c287 = c286 * c118;
            const double c288 = std::pow(c119, 2);
            const double c289 = c285 / c119 - c287 / c288;
            const double c290 = std::pow(c120, 2);
            const double c291 = std::pow(c121, 2);
            const double c292 = c289 / c121 - c290 / c291;
            const double c293 = c280 - 0.0310907 * ( c116 * c122 + c39 * c283 + c122 * c116 + c36 * c292) ;
            const double c294 = c26 * c293;
            const double c295 = c104 * c123;
            const double c296 = c123 * c104 + c294 + c295 + c40 * c268;
            const double c297 = ( c74 * c105 + c27 * c225 + c105 * c74 + c8 * c269)  / c29 - c280 + ( c115 * c125 + c41 * c282 + c125 * c115 + c35 * c296)  / c42;
            const double c298 = 2 * c46 * c132;
            const double c299 = c128 - 1;
            const double c300 = c128 * std::pow(c23, c299);
            const double c301 = c44 * c300 * c100;
            const double c302 = c128 * std::pow(c25, c299);
            const double c303 = c44 * c302 * c103;
            const double c304 = c100 * c301 + c129 * c262 + c103 * c303 + c130 * c267;
            const double c305 = c304 / 2.;
            const double c306 = 3 * ( c132 * c298 + c127 * c305) ;
            const double c307 = std::pow(c60, -3);
            const double c308 = -2 * c307 * c155;
            const double c309 = std::pow(c52, -4);
            const double c310 = -3 * c309 * c142;
            const double c311 = ( c136 * c11 * c75 * std::pow(c49, c226) * c136)  / Pi;
            const double c312 = 2 * c139;
            const double c313 = c312 * c137;
            const double c314 = std::pow(c138, 2);
            const double c315 = c311 / c138 - c313 / c314;
            const double c316 = c45 * c315;
            const double c317 = c131 * c139;
            const double c318 = 2. * ( c139 * c131 + c316 + c317 + c50 * c304) ;
            const double c319 = ( c141 + c141 + c1 * c318)  / 2.;
            const double c320 = -2 * ( c142 * c310 + c135 * c319) ;
            const double c321 = 0.0667245506031492 * c54 * c320;
            const double c322 = c151 * c144;
            const double c323 = c146 * c126;
            const double c324 = 0.3109069086965489e-1 * c306;
            const double c325 = c43 * c324 + c323;
            const double c326 = 2 * c56 * c146;
            const double c327 = c326 * c147;
            const double c328 = std::pow(c148, 2);
            const double c329 =  - ( c297 / c56 - c323 / c148 - ( c325 / c148 - c327 / c328) ) ;
            const double c330 = c149 * c150 + c145 * c329;
            const double c331 = 0.1243627634786195 * c330;
            const double c332 = c55 * c331 + c322;
            const double c333 = 2 * c58 * c151;
            const double c334 = c333 * c152;
            const double c335 = std::pow(c153, 2);
            const double c336 = c321 / c58 - c322 / c153 - ( c332 / c153 - c334 / c335) ;
            const double c337 = 0.3109069086965489e-1 * ( c336 + 2 * ( std::pow(c154, 2) + c59 * c336) ) ;
            const double c338 =  - ( c155 * c308 + c134 * c337) ;
            const double c339 = c154 * c144 + c55 * c336 + c144 * c154 + c62 * c321;
            const double c340 = ( c156 * c157 + c63 * c338 + c157 * c156 + c61 * c339)  / 4.;
            const double c341 = std::pow(c158, 2);
            const double c342 = std::pow(c159, 2);
            const double c343 = c340 / c159 - c341 / c342;
            const double c344 = c297 + 0.3109069086965489e-1 * ( c133 * c160 + c65 * c306 + c160 * c133 + c47 * c343) ;
            const double c345 = 2 / c68;
            const double c346 = c345 - c216 / c218;
            const double c347 =  - ( c345 + c220 / c218) ;
            const double c348 = c69 * c165 + c3 * c346 + c71 * c163 + c2 * c347;
            const double c349 = 2 * ( c69 * c163 + c5 * c346) ;
            const double c350 = c72 * c167 + c7 * c348 + c73 * c166 + c4 * c349;
            const double c351 = c95 * c173 + c255;
            const double c352 = c24 * c258 * c170;
            const double c353 = 1.9999999999999998 / c68;
            const double c354 = c353 - c260 / c218;
            const double c355 = c24 * c263 * c172;
            const double c356 =  - ( c353 + c265 / c218) ;
            const double c357 = c100 * c352 + c98 * c354 + c103 * c355 + c101 * c356;
            const double c358 = 0.0337738 * ( c351 + c256 + c22 * c357) ;
            const double c359 = 3 * c6 * c163;
            const double c360 = 4 * ( c69 * c359 + c114 * c346) ;
            const double c361 = c123 * c173 + c294;
            const double c362 = c361 + c295 + c40 * c357;
            const double c363 = ( c74 * c174 + c27 * c350 + c105 * c168 + c8 * c358)  / c29 - c280 + ( c115 * c176 + c41 * c360 + c125 * c175 + c35 * c362)  / c42;
            const double c364 = 2 * c46 * c179;
            const double c365 = c44 * c300 * c170;
            const double c366 = c44 * c302 * c172;
            const double c367 = c100 * c365 + c129 * c354 + c103 * c366 + c130 * c356;
            const double c368 = c367 / 2.;
            const double c369 = 3 * ( c132 * c364 + c127 * c368) ;
            const double c370 = -2 * c307 * c192;
            const double c371 = -3 * c309 * c182;
            const double c372 = c139 * c178 + c316;
            const double c373 = 2. * ( c372 + c317 + c50 * c367) ;
            const double c374 = ( c181 + c141 + c1 * c373)  / 2.;
            const double c375 = -2 * ( c142 * c371 + c135 * c374) ;
            const double c376 = 0.0667245506031492 * c54 * c375;
            const double c377 = c189 * c144;
            const double c378 = c185 * c126;
            const double c379 = 0.3109069086965489e-1 * c369;
            const double c380 = c43 * c379 + c146 * c177;
            const double c381 = 2 * c56 * c185;
            const double c382 = c381 * c147;
            const double c383 =  - ( c363 / c56 - c378 / c148 - ( c380 / c148 - c382 / c328) ) ;
            const double c384 = c149 * c188 + c145 * c383;
            const double c385 = 0.1243627634786195 * c384;
            const double c386 = c55 * c385 + c151 * c184;
            const double c387 = 2 * c58 * c189;
            const double c388 = c387 * c152;
            const double c389 = c376 / c58 - c377 / c153 - ( c386 / c153 - c388 / c335) ;
            const double c390 = 0.3109069086965489e-1 * ( c389 + 2 * ( c154 * c191 + c59 * c389) ) ;
            const double c391 =  - ( c155 * c370 + c134 * c390) ;
            const double c392 = c154 * c184 + c55 * c389 + c144 * c191 + c62 * c376;
            const double c393 = ( c156 * c194 + c63 * c391 + c157 * c193 + c61 * c392)  / 4.;
            const double c394 = c195 * c158;
            const double c395 = c393 / c159 - c394 / c342;
            const double c396 = c363 + 0.3109069086965489e-1 * ( c133 * c196 + c65 * c369 + c160 * c180 + c47 * c395) ;
            const double c397 = -2 * c307 * c200;
            const double c398 = 0.0667245506031492 * c143;
            const double c399 = c151 * c198;
            const double c400 = c398 / c58 - c399 / c153;
            const double c401 = 0.3109069086965489e-1 * ( c400 + 2 * ( c154 * c199 + c59 * c400) ) ;
            const double c402 =  - ( c155 * c397 + c134 * c401) ;
            const double c403 = c154 * c198 + c55 * c400 + c144 * c199 + c62 * c398;
            const double c404 = ( c156 * c202 + c63 * c402 + c157 * c201 + c61 * c403)  / 4.;
            const double c405 = c203 * c158;
            const double c406 = c404 / c159 - c405 / c342;
            const double c407 = 0.3109069086965489e-1 * ( c133 * c204 + c47 * c406) ;
            const double c408 = c205 + c1 * c407;
            const double c409 = -2 * c307 * c209;
            const double c410 = 0.0667245506031492 * 2 * c143;
            const double c411 = c151 * c207;
            const double c412 = c410 / c58 - c411 / c153;
            const double c413 = 0.3109069086965489e-1 * ( c412 + 2 * ( c154 * c208 + c59 * c412) ) ;
            const double c414 =  - ( c155 * c409 + c134 * c413) ;
            const double c415 = c154 * c207 + c55 * c412 + c144 * c208 + c62 * c410;
            const double c416 = ( c156 * c211 + c63 * c414 + c157 * c210 + c61 * c415)  / 4.;
            const double c417 = c212 * c158;
            const double c418 = c416 / c159 - c417 / c342;
            const double c419 = 0.3109069086965489e-1 * ( c133 * c213 + c47 * c418) ;
            const double c420 =  - c215 * c162;
            const double c421 = c420 / c218;
            const double c422 =  - c215 * c164;
            const double c423 = c422 / c218;
            const double c424 = c163 * c165 + c3 * c421 + c165 * c163 + c2 * c423;
            const double c425 = 2 * ( std::pow(c163, 2) + c5 * c421) ;
            const double c426 = c166 * c167 + c7 * c424 + c167 * c166 + c4 * c425;
            const double c427 =  - c215 * c169;
            const double c428 = c427 / c218;
            const double c429 =  - c215 * c171;
            const double c430 = c429 / c218;
            const double c431 = c170 * c352 + c98 * c428 + c172 * c355 + c101 * c430;
            const double c432 = 0.0337738 * ( c351 + c173 * c95 + c22 * c431) ;
            const double c433 = 4 * ( c163 * c359 + c114 * c421) ;
            const double c434 = c361 + c173 * c123 + c40 * c431;
            const double c435 = ( c168 * c174 + c27 * c426 + c174 * c168 + c8 * c432)  / c29 - c280 + ( c175 * c176 + c41 * c433 + c176 * c175 + c35 * c434)  / c42;
            const double c436 = c170 * c365 + c129 * c428 + c172 * c366 + c130 * c430;
            const double c437 = c436 / 2.;
            const double c438 = 3 * ( c179 * c364 + c127 * c437) ;
            const double c439 = 2. * ( c372 + c178 * c139 + c50 * c436) ;
            const double c440 = ( c181 + c181 + c1 * c439)  / 2.;
            const double c441 = -2 * ( c182 * c371 + c135 * c440) ;
            const double c442 = 0.0667245506031492 * c54 * c441;
            const double c443 = c189 * c184;
            const double c444 = c185 * c177;
            const double c445 = 0.3109069086965489e-1 * c438;
            const double c446 = c43 * c445 + c444;
            const double c447 = c381 * c186;
            const double c448 =  - ( c435 / c56 - c444 / c148 - ( c446 / c148 - c447 / c328) ) ;
            const double c449 = c187 * c188 + c145 * c448;
            const double c450 = 0.1243627634786195 * c449;
            const double c451 = c55 * c450 + c443;
            const double c452 = c387 * c190;
            const double c453 = c442 / c58 - c443 / c153 - ( c451 / c153 - c452 / c335) ;
            const double c454 = 0.3109069086965489e-1 * ( c453 + 2 * ( std::pow(c191, 2) + c59 * c453) ) ;
            const double c455 =  - ( c192 * c370 + c134 * c454) ;
            const double c456 = c191 * c184 + c55 * c453 + c184 * c191 + c62 * c442;
            const double c457 = ( c193 * c194 + c63 * c455 + c194 * c193 + c61 * c456)  / 4.;
            const double c458 = std::pow(c195, 2);
            const double c459 = c457 / c159 - c458 / c342;
            const double c460 = c435 + 0.3109069086965489e-1 * ( c180 * c196 + c65 * c438 + c196 * c180 + c47 * c459) ;
            const double c461 = 0.0667245506031492 * c183;
            const double c462 = c189 * c198;
            const double c463 = c461 / c58 - c462 / c153;
            const double c464 = 0.3109069086965489e-1 * ( c463 + 2 * ( c191 * c199 + c59 * c463) ) ;
            const double c465 =  - ( c192 * c397 + c134 * c464) ;
            const double c466 = c191 * c198 + c55 * c463 + c184 * c199 + c62 * c461;
            const double c467 = ( c193 * c202 + c63 * c465 + c194 * c201 + c61 * c466)  / 4.;
            const double c468 = c203 * c195;
            const double c469 = c467 / c159 - c468 / c342;
            const double c470 = 0.3109069086965489e-1 * ( c180 * c204 + c47 * c469) ;
            const double c471 = c205 + c1 * c470;
            const double c472 = 0.0667245506031492 * 2 * c183;
            const double c473 = c189 * c207;
            const double c474 = c472 / c58 - c473 / c153;
            const double c475 = 0.3109069086965489e-1 * ( c474 + 2 * ( c191 * c208 + c59 * c474) ) ;
            const double c476 =  - ( c192 * c409 + c134 * c475) ;
            const double c477 = c191 * c207 + c55 * c474 + c184 * c208 + c62 * c472;
            const double c478 = ( c193 * c211 + c63 * c476 + c194 * c210 + c61 * c477)  / 4.;
            const double c479 = c212 * c195;
            const double c480 = c478 / c159 - c479 / c342;
            const double c481 = 0.3109069086965489e-1 * ( c180 * c213 + c47 * c480) ;
            const double c482 = 0.3109069086965489e-1 * 2 * std::pow(c199, 2);
            const double c483 =  - ( c200 * c397 + c134 * c482) ;
            const double c484 = c199 * c198 + c198 * c199;
            const double c485 = ( c201 * c202 + c63 * c483 + c202 * c201 + c61 * c484)  / 4.;
            const double c486 = std::pow(c203, 2);
            const double c487 = c485 / c159 - c486 / c342;
            const double c488 = 0.3109069086965489e-1 * c47 * c487;
            const double c489 = c1 * c488;
            const double c490 = 0.3109069086965489e-1 * 2 * c199 * c208;
            const double c491 =  - ( c200 * c409 + c134 * c490) ;
            const double c492 = c199 * c207 + c198 * c208;
            const double c493 = ( c201 * c211 + c63 * c491 + c202 * c210 + c61 * c492)  / 4.;
            const double c494 = c212 * c203;
            const double c495 = c493 / c159 - c494 / c342;
            const double c496 = 0.3109069086965489e-1 * c47 * c495;
            const double c497 = 0.3109069086965489e-1 * 2 * std::pow(c208, 2);
            const double c498 =  - ( c209 * c409 + c134 * c497) ;
            const double c499 = c208 * c207 + c207 * c208;
            const double c500 = ( c210 * c211 + c63 * c498 + c211 * c210 + c61 * c499)  / 4.;
            const double c501 = std::pow(c212, 2);
            const double c502 = c500 / c159 - c501 / c342;
            const double c503 = 0.3109069086965489e-1 * c47 * c502;
            const double c504 = 0.3109069086965489e-1 * 2 * c208 * c199;
            const double c505 =  - ( c209 * c397 + c134 * c504) ;
            const double c506 = c208 * c198 + c207 * c199;
            const double c507 = ( c210 * c202 + c63 * c505 + c211 * c201 + c61 * c506)  / 4.;
            const double c508 = c203 * c212;
            const double c509 = c507 / c159 - c508 / c342;
            const double c510 = 0.3109069086965489e-1 * c47 * c509;
            if (rhoa >= eps)
                result.d2e_drara = c161 + c161 + c1 * c344;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c197 + c161 + c1 * c396;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c408;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c214 + c1 * c419;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c408;
            if (rhob >= eps)
                result.d2e_drbrb = c197 + c197 + c1 * c460;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c471;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c214 + c1 * c481;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c471;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c489;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * c496;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c489;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * c503;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * c510;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c489;


            if (n < 3)
                return result;

            // Third derivatives

            const double c511 = c105 * c225;
            const double c512 = c74 * c269;
            const double c513 = c73 * c223;
            const double c514 = c72 * c224;
            const double c515 = c71 * c219;
            const double c516 = c69 * c222;
            const double c517 = 2 * c67;
            const double c518 = 2 * c68 * c215;
            const double c519 = std::pow(c218, 2);
            const double c520 = ( c518 * c217)  / c519;
            const double c521 = (  - c517)  / c218 - c520;
            const double c522 = 2 * c70;
            const double c523 = ( c518 * c221)  / c519;
            const double c524 = c104 * c254;
            const double c525 = c95 * c268;
            const double c526 = c94 * c234;
            const double c527 = c81 * c253;
            const double c528 = c226 - 1;
            const double c529 = c228 * c232 + c79 * c11 * ( c79 * c75 * c226 * std::pow(c10, c528) * c79 + c227 * c232)  + c232 * c228 + c76 * ( (  - c77 * 2 * c48)  / c231 - ( 2 * c78 * c229 * c230)  / std::pow(c231, 2)) ;
            const double c530 = c529 / 4.;
            const double c531 = c236 * c235;
            const double c532 = c530 / c83 - c531 / c238 - ( ( c82 * 2 * c239 + c531)  / c238 - ( 2 * c83 * c236 * c237)  / std::pow(c238, 2)) ;
            const double c533 = c242 * c235 + c82 * c16 * ( c82 * c85 * c240 * std::pow(c14, c240 - 1) * c82 + c241 * c235)  + c235 * c242 + c86 * c530;
            const double c534 = 2 * ( 2 * c82 * c235 + c235 * c82 + c14 * c530) ;
            const double c535 = c247 * c246;
            const double c536 = c92 * c250;
            const double c537 = c26 * ( c526 + c527 + c234 * c94 + c21 * ( 0.11125 * c529)  / 4. + c527 + c526 + c253 * c81 + c13 * ( ( (  - 0.0337738 * ( 10.357 * c532 + ( 3.6231 * c529)  / 4. + 0.88026 * c533 + 0.49671 * c534) )  / c91 - c535 / c249 - ( ( c90 * 2 * ( std::pow(c89, 2) + c19 * c245)  + c535)  / c249 - ( 2 * c91 * c247 * c248)  / std::pow(c249, 2)) )  / c93 - c536 / c252 - ( ( 2 * c536)  / c252 - ( 2 * c93 * c92 * c251)  / std::pow(c252, 2)) ) ) ;
            const double c538 = c268 * c95;
            const double c539 = c257 - 1;
            const double c540 = c257 * std::pow(c23, c539);
            const double c541 = 2 * c99;
            const double c542 = ( c518 * c261)  / c519;
            const double c543 = (  - c541)  / c218 - c542;
            const double c544 = c257 * std::pow(c25, c539);
            const double c545 = 2 * c102;
            const double c546 = ( c518 * c266)  / c519;
            const double c547 = (  - c545)  / c218 - c546;
            const double c548 = c259 * c262 + c100 * c24 * ( c100 * c97 * c540 * c100 + c258 * c262)  + c262 * c259 + c98 * c543 + c264 * c267 + c103 * c24 * ( c103 * c97 * c544 * c103 + c263 * c267)  + c267 * c264 + c101 * c547;
            const double c549 = c112 * c270;
            const double c550 = c106 * c279;
            const double c551 = c273 * c272;
            const double c552 = c110 * c276;
            const double c553 = 0.0621814 * ( c549 + c550 + c270 * c112 + c33 * ( 0.2137 * c529)  / 4. + c550 + c549 + c279 * c106 + c30 * ( ( (  - 0.0621814 * ( 7.5957 * c532 + ( 3.5876 * c529)  / 4. + 1.6382 * c533 + 0.49294 * c534) )  / c109 - c551 / c275 - ( ( c108 * 2 * ( std::pow(c107, 2) + c31 * c271)  + c551)  / c275 - ( 2 * c109 * c273 * c274)  / std::pow(c275, 2)) )  / c111 - c552 / c278 - ( ( 2 * c552)  / c278 - ( 2 * c111 * c110 * c277)  / std::pow(c278, 2)) ) ) ;
            const double c554 = c125 * c282;
            const double c555 = c115 * c296;
            const double c556 = c104 * c293;
            const double c557 = c123 * c268;
            const double c558 = c122 * c283;
            const double c559 = c116 * c292;
            const double c560 = c286 * c285;
            const double c561 = c120 * c289;
            const double c562 = c26 * ( c553 - 0.0310907 * ( c558 + c559 + c283 * c122 + c39 * ( 0.20548 * c529)  / 4. + c559 + c558 + c292 * c116 + c36 * ( ( (  - 0.0310907 * ( 0.141189e2 * c532 + ( 6.1977 * c529)  / 4. + 3.3662 * c533 + 0.62517 * c534) )  / c119 - c560 / c288 - ( ( c118 * 2 * ( std::pow(c117, 2) + c37 * c284)  + c560)  / c288 - ( 2 * c119 * c286 * c287)  / std::pow(c288, 2)) )  / c121 - c561 / c291 - ( ( 2 * c561)  / c291 - ( 2 * c121 * c120 * c290)  / std::pow(c291, 2)) ) ) ) ;
            const double c563 = c268 * c123;
            const double c564 = ( c511 + c512 + c225 * c105 + c27 * ( c513 + c514 + c223 * c73 + c7 * ( c515 + c516 + c219 * c71 + c3 * c521 + c516 + c515 + c222 * c69 + c2 * ( (  - c522)  / c218 - c523) )  + c514 + c513 + c224 * c72 + c4 * 2 * ( 2 * c69 * c219 + c219 * c69 + c5 * c521) )  + c512 + c511 + c269 * c74 + c8 * 0.0337738 * ( c524 + c525 + c254 * c104 + c537 + c525 + c524 + c538 + c22 * c548) )  / c29 - c553 + ( c554 + c555 + c282 * c125 + c41 * 4 * ( c281 * c219 + c69 * 3 * ( c69 * c73 + c6 * c219)  + c219 * c281 + c114 * c521)  + c555 + c554 + c296 * c115 + c35 * ( c556 + c557 + c293 * c104 + c562 + c557 + c556 + c563 + c40 * c548) )  / c42;
            const double c565 = c160 * c306;
            const double c566 = c133 * c343;
            const double c567 = c299 - 1;
            const double c568 = c299 * std::pow(c23, c567);
            const double c569 = c299 * std::pow(c25, c567);
            const double c570 = c301 * c262 + c100 * c44 * ( c100 * c128 * c568 * c100 + c300 * c262)  + c262 * c301 + c129 * c543 + c303 * c267 + c103 * c44 * ( c103 * c128 * c569 * c103 + c302 * c267)  + c267 * c303 + c130 * c547;
            const double c571 = 3 * ( c298 * c305 + c132 * 2 * ( std::pow(c132, 2) + c46 * c305)  + c305 * c298 + c127 * c570 / 2.) ;
            const double c572 = c157 * c338;
            const double c573 = c156 * c339;
            const double c574 = std::pow(c60, -4);
            const double c575 = std::pow(c52, -5);
            const double c576 = c131 * c315;
            const double c577 = c139 * c304;
            const double c578 = c312 * c311;
            const double c579 = c45 * ( ( c136 * c11 * c136 * c75 * c226 * std::pow(c49, c528) * c136)  / Pi / c138 - c578 / c314 - ( ( c137 * 2 * c315 + c578)  / c314 - ( 2 * c138 * c312 * c313)  / std::pow(c314, 2)) ) ;
            const double c580 = c304 * c139;
            const double c581 = 0.0667245506031492 * c54 * -2 * ( c310 * c319 + c142 * -3 * ( c142 * -4 * c575 * c142 + c309 * c319)  + c319 * c310 + c135 * ( c318 + c318 + c318 + c1 * 2. * ( c576 + c577 + c315 * c131 + c579 + c577 + c576 + c580 + c50 * c570) )  / 2.) ;
            const double c582 = c151 * c321;
            const double c583 = c144 * c331 + c582;
            const double c584 = c146 * c297;
            const double c585 = c126 * c324 + c584;
            const double c586 = c326 * c325;
            const double c587 = std::pow(c328, 2);
            const double c588 = c333 * c332;
            const double c589 = std::pow(c335, 2);
            const double c590 = c581 / c58 - c582 / c153 - ( c583 / c153 - ( c333 * c322)  / c335)  - ( ( c331 * c144 + c55 * 0.1243627634786195 * ( c150 * c329 + c149 * c330 + c329 * c150 + c145 * (  - ( c564 / c56 - c584 / c148 - ( c585 / c148 - ( c326 * c323)  / c328)  - ( ( c324 * c126 + c43 * 0.3109069086965489e-1 * c571 + c585)  / c148 - c586 / c328 - ( ( c147 * 2 * ( std::pow(c146, 2) + c56 * c324)  + c586)  / c328 - ( 2 * c148 * c326 * c327)  / c587) ) ) ) )  + c583)  / c153 - c588 / c335 - ( ( c152 * 2 * ( std::pow(c151, 2) + c58 * c331)  + c588)  / c335 - ( 2 * c153 * c333 * c334)  / c589) ) ;
            const double c591 = c144 * c336;
            const double c592 = c154 * c321;
            const double c593 = c158 * c340;
            const double c594 = std::pow(c342, 2);
            const double c595 = c105 * c350;
            const double c596 = c74 * c358;
            const double c597 = c73 * c348;
            const double c598 = c72 * c349;
            const double c599 = c71 * c346;
            const double c600 = c69 * c347;
            const double c601 = 2 * c215;
            const double c602 = c517 + c601;
            const double c603 = (  - c602)  / c218 - c520;
            const double c604 = c522 - c601;
            const double c605 = c95 * c357;
            const double c606 = c254 * c173 + c537;
            const double c607 = c605 + c524;
            const double c608 = c97 * c540 * c170;
            const double c609 = 1.9999999999999998 * c215;
            const double c610 = c541 + c609;
            const double c611 = (  - c610)  / c218 - c542;
            const double c612 = c97 * c544 * c172;
            const double c613 = c545 - c609;
            const double c614 = (  - c613)  / c218 - c546;
            const double c615 = c259 * c354 + c100 * c24 * ( c100 * c608 + c258 * c354)  + c262 * c352 + c98 * c611 + c264 * c356 + c103 * c24 * ( c103 * c612 + c263 * c356)  + c267 * c355 + c101 * c614;
            const double c616 = c125 * c360;
            const double c617 = c115 * c362;
            const double c618 = c123 * c357;
            const double c619 = c293 * c173 + c562;
            const double c620 = c618 + c556;
            const double c621 = ( c595 + c596 + c225 * c174 + c27 * ( c597 + c598 + c223 * c167 + c7 * ( c599 + c600 + c219 * c165 + c3 * c603 + c600 + c599 + c222 * c163 + c2 * ( (  - c604)  / c218 - c523) )  + c598 + c597 + c224 * c166 + c4 * 2 * ( 2 * c69 * c346 + c219 * c163 + c5 * c603) )  + c596 + c595 + c269 * c168 + c8 * 0.0337738 * ( c524 + c605 + c606 + c607 + c538 + c22 * c615) )  / c29 - c553 + ( c616 + c617 + c282 * c176 + c41 * 4 * ( c281 * c346 + c69 * 3 * ( c69 * c167 + c6 * c346)  + c219 * c359 + c114 * c603)  + c617 + c616 + c296 * c175 + c35 * ( c556 + c618 + c619 + c620 + c563 + c40 * c615) )  / c42;
            const double c622 = c160 * c369;
            const double c623 = c133 * c395;
            const double c624 = c128 * c568 * c170;
            const double c625 = c128 * c569 * c172;
            const double c626 = c301 * c354 + c100 * c44 * ( c100 * c624 + c300 * c354)  + c262 * c365 + c129 * c611 + c303 * c356 + c103 * c44 * ( c103 * c625 + c302 * c356)  + c267 * c366 + c130 * c614;
            const double c627 = 3 * ( c298 * c368 + c132 * 2 * ( c132 * c179 + c46 * c368)  + c305 * c364 + c127 * c626 / 2.) ;
            const double c628 = c157 * c391;
            const double c629 = c156 * c392;
            const double c630 = -3 * c574 * c192;
            const double c631 = -4 * c575 * c182;
            const double c632 = c139 * c367;
            const double c633 = c315 * c178 + c579;
            const double c634 = c632 + c576;
            const double c635 = 0.0667245506031492 * c54 * -2 * ( c310 * c374 + c142 * -3 * ( c142 * c631 + c309 * c374)  + c319 * c371 + c135 * ( c373 + c373 + c318 + c1 * 2. * ( c576 + c632 + c633 + c634 + c580 + c50 * c626) )  / 2.) ;
            const double c636 = c144 * c385 + c151 * c376;
            const double c637 = c126 * c379 + c146 * c363;
            const double c638 = 2 * c148 * c381;
            const double c639 = 2 * c153 * c387;
            const double c640 = c635 / c58 - ( c189 * c321)  / c153 - ( c636 / c153 - ( c387 * c322)  / c335)  - ( ( c331 * c184 + c55 * 0.1243627634786195 * ( c150 * c383 + c149 * c384 + c329 * c188 + c145 * (  - ( c621 / c56 - ( c185 * c297)  / c148 - ( c637 / c148 - ( c381 * c323)  / c328)  - ( ( c324 * c177 + c43 * 0.3109069086965489e-1 * c627 + c637)  / c148 - ( c381 * c325)  / c328 - ( ( c147 * 2 * ( c146 * c185 + c56 * c379)  + c326 * c380)  / c328 - ( c638 * c327)  / c587) ) ) ) )  + c636)  / c153 - ( c387 * c332)  / c335 - ( ( c152 * 2 * ( c151 * c189 + c58 * c385)  + c333 * c386)  / c335 - ( c639 * c334)  / c589) ) ;
            const double c641 = c144 * c389;
            const double c642 = c154 * c376;
            const double c643 = 2 * c159 * c195;
            const double c644 = c133 * c406;
            const double c645 = c157 * c402;
            const double c646 = c156 * c403;
            const double c647 = -3 * c574 * c200;
            const double c648 = 0.0667245506031492 * c320;
            const double c649 = c151 * c398;
            const double c650 = c648 / c58 - c649 / c153 - ( ( c331 * c198 + c649)  / c153 - ( c333 * c399)  / c335) ;
            const double c651 = c144 * c400;
            const double c652 = c154 * c398;
            const double c653 = 2 * c159 * c203;
            const double c654 = c407 + c407 + c1 * 0.3109069086965489e-1 * ( c644 + c306 * c204 + c644 + c47 * ( ( c645 + c646 + c338 * c202 + c63 * (  - ( c308 * c401 + c155 * -2 * ( c155 * c647 + c307 * c401)  + c337 * c397 + c134 * 0.3109069086965489e-1 * ( c650 + 2 * ( 2 * c154 * c400 + c336 * c199 + c59 * c650) ) ) )  + c646 + c645 + c339 * c201 + c61 * ( c651 + c652 + c336 * c198 + c55 * c650 + c652 + c651 + c321 * c199 + c62 * c648) )  / 4. / c159 - ( c203 * c340)  / c342 - ( ( 2 * c158 * c404)  / c342 - ( c653 * c341)  / c594) ) ) ;
            const double c655 = c133 * c418;
            const double c656 = c157 * c414;
            const double c657 = c156 * c415;
            const double c658 = -3 * c574 * c209;
            const double c659 = 0.0667245506031492 * 2 * c320;
            const double c660 = c151 * c410;
            const double c661 = c659 / c58 - c660 / c153 - ( ( c331 * c207 + c660)  / c153 - ( c333 * c411)  / c335) ;
            const double c662 = c144 * c412;
            const double c663 = c154 * c410;
            const double c664 = 2 * c159 * c212;
            const double c665 = ( -2 * c215)  / c218;
            const double c666 = c665 - ( c602 / c218 - ( c518 * c216)  / c519) ;
            const double c667 = c173 * c254;
            const double c668 = c95 * c431;
            const double c669 = c667 + c668 + c606;
            const double c670 = c24 * ( c170 * c608 + c258 * c428) ;
            const double c671 = ( -1.9999999999999998 * c215)  / c218;
            const double c672 = c671 - ( c610 / c218 - ( c518 * c260)  / c519) ;
            const double c673 = c24 * ( c172 * c612 + c263 * c430) ;
            const double c674 =  - ( c671 + c613 / c218 - ( c518 * c265)  / c519) ;
            const double c675 = c352 * c354 + c100 * c670 + c354 * c352 + c98 * c672 + c355 * c356 + c103 * c673 + c356 * c355 + c101 * c674;
            const double c676 = 3 * ( c163 * c167 + c6 * c421) ;
            const double c677 = c173 * c293;
            const double c678 = c123 * c431;
            const double c679 = c677 + c678 + c619;
            const double c680 = ( c174 * c350 + c74 * c432 + c350 * c174 + c27 * ( c167 * c348 + c72 * c425 + c348 * c167 + c7 * ( c165 * c346 + c69 * c423 + c346 * c165 + c3 * c666 + c163 * c347 + c71 * c421 + c347 * c163 + c2 * (  - ( c665 + c604 / c218 - ( c518 * c220)  / c519) ) )  + c166 * c349 + c73 * c424 + c349 * c166 + c4 * 2 * ( c163 * c346 + c69 * c421 + c346 * c163 + c5 * c666) )  + c168 * c358 + c105 * c426 + c358 * c168 + c8 * 0.0337738 * ( c669 + c607 + c357 * c95 + c22 * c675) )  / c29 - c553 + ( c176 * c360 + c115 * c434 + c360 * c176 + c41 * 4 * ( c359 * c346 + c69 * c676 + c346 * c359 + c114 * c666)  + c175 * c362 + c125 * c433 + c362 * c175 + c35 * ( c679 + c620 + c357 * c123 + c40 * c675) )  / c42;
            const double c681 = 2 * ( std::pow(c179, 2) + c46 * c437) ;
            const double c682 = c44 * ( c170 * c624 + c300 * c428) ;
            const double c683 = c44 * ( c172 * c625 + c302 * c430) ;
            const double c684 = c365 * c354 + c100 * c682 + c354 * c365 + c129 * c672 + c366 * c356 + c103 * c683 + c356 * c366 + c130 * c674;
            const double c685 = 3 * ( c364 * c368 + c132 * c681 + c368 * c364 + c127 * c684 / 2.) ;
            const double c686 = -2 * ( c192 * c630 + c307 * c454) ;
            const double c687 = -3 * ( c182 * c631 + c309 * c440) ;
            const double c688 = c178 * c315;
            const double c689 = c139 * c436;
            const double c690 = c688 + c689 + c633;
            const double c691 = 0.0667245506031492 * c54 * -2 * ( c371 * c374 + c142 * c687 + c374 * c371 + c135 * ( c439 + c373 + c373 + c1 * 2. * ( c690 + c634 + c367 * c139 + c50 * c684) )  / 2.) ;
            const double c692 = c189 * c376;
            const double c693 = c185 * c363;
            const double c694 = c381 * c380;
            const double c695 = 2 * ( std::pow(c185, 2) + c56 * c445) ;
            const double c696 = c387 * c386;
            const double c697 = 2 * ( std::pow(c189, 2) + c58 * c450) ;
            const double c698 = c691 / c58 - c692 / c153 - ( ( c144 * c450 + c692)  / c153 - ( c387 * c377)  / c335)  - ( ( c385 * c184 + c55 * 0.1243627634786195 * ( c188 * c383 + c149 * c449 + c383 * c188 + c145 * (  - ( c680 / c56 - c693 / c148 - ( ( c126 * c445 + c693)  / c148 - ( c381 * c378)  / c328)  - ( ( c379 * c177 + c43 * 0.3109069086965489e-1 * c685 + c177 * c379 + c146 * c435)  / c148 - c694 / c328 - ( ( c147 * c695 + c694)  / c328 - ( c638 * c382)  / c587) ) ) ) )  + c184 * c385 + c151 * c442)  / c153 - c696 / c335 - ( ( c152 * c697 + c696)  / c335 - ( c639 * c388)  / c589) ) ;
            const double c699 = c195 * c393;
            const double c700 = -2 * ( c192 * c647 + c307 * c464) ;
            const double c701 = 0.0667245506031492 * c375;
            const double c702 = c701 / c58 - ( c189 * c398)  / c153 - ( ( c385 * c198 + c151 * c461)  / c153 - ( c387 * c399)  / c335) ;
            const double c703 = c470 + c407 + c1 * 0.3109069086965489e-1 * ( c133 * c469 + c369 * c204 + c180 * c406 + c47 * ( ( c194 * c402 + c156 * c466 + c391 * c202 + c63 * (  - ( c370 * c401 + c155 * c700 + c390 * c397 + c134 * 0.3109069086965489e-1 * ( c702 + 2 * ( c191 * c400 + c154 * c463 + c389 * c199 + c59 * c702) ) ) )  + c193 * c403 + c157 * c465 + c392 * c201 + c61 * ( c184 * c400 + c154 * c461 + c389 * c198 + c55 * c702 + c191 * c398 + c144 * c463 + c376 * c199 + c62 * c701) )  / 4. / c159 - ( c203 * c393)  / c342 - ( ( c158 * c467 + c195 * c404)  / c342 - ( c653 * c394)  / c594) ) ) ;
            const double c704 = -2 * ( c192 * c658 + c307 * c475) ;
            const double c705 = 0.0667245506031492 * 2 * c375;
            const double c706 = c705 / c58 - ( c189 * c410)  / c153 - ( ( c385 * c207 + c151 * c472)  / c153 - ( c387 * c411)  / c335) ;
            const double c707 = -2 * ( c200 * c647 + c307 * c482) ;
            const double c708 = c203 * c404;
            const double c709 = c488 + c1 * 0.3109069086965489e-1 * ( c133 * c487 + c47 * ( ( c202 * c402 + c156 * c484 + c402 * c202 + c63 * (  - ( c397 * c401 + c155 * c707 + c401 * c397 + c134 * 0.3109069086965489e-1 * 2 * ( c199 * c400 + c400 * c199) ) )  + c201 * c403 + c157 * c483 + c403 * c201 + c61 * ( c198 * c400 + c400 * c198 + c199 * c398 + c398 * c199) )  / 4. / c159 - c708 / c342 - ( ( c158 * c485 + c708)  / c342 - ( c653 * c405)  / c594) ) ) ;
            const double c710 = -2 * ( c200 * c658 + c307 * c490) ;
            const double c711 = c212 * c404;
            const double c712 = c203 * c416;
            const double c713 = -2 * ( c209 * c658 + c307 * c497) ;
            const double c714 = c212 * c416;
            const double c715 = -2 * ( c209 * c647 + c307 * c504) ;
            const double c716 = c174 * c426;
            const double c717 = c168 * c432;
            const double c718 = c167 * c424;
            const double c719 = c166 * c425;
            const double c720 = c165 * c421;
            const double c721 = c163 * c423;
            const double c722 = (  - 2 * c162)  / c218 - ( c518 * c420)  / c519;
            const double c723 = (  - 2 * c169)  / c218 - ( c518 * c427)  / c519;
            const double c724 = (  - 2 * c171)  / c218 - ( c518 * c429)  / c519;
            const double c725 = c352 * c428 + c170 * c670 + c428 * c352 + c98 * c723 + c355 * c430 + c172 * c673 + c430 * c355 + c101 * c724;
            const double c726 = c176 * c433;
            const double c727 = c175 * c434;
            const double c728 = ( c716 + c717 + c426 * c174 + c27 * ( c718 + c719 + c424 * c167 + c7 * ( c720 + c721 + c421 * c165 + c3 * c722 + c721 + c720 + c423 * c163 + c2 * ( (  - 2 * c164)  / c218 - ( c518 * c422)  / c519) )  + c719 + c718 + c425 * c166 + c4 * 2 * ( 2 * c163 * c421 + c421 * c163 + c5 * c722) )  + c717 + c716 + c432 * c168 + c8 * 0.0337738 * ( c669 + c668 + c667 + c431 * c95 + c22 * c725) )  / c29 - c553 + ( c726 + c727 + c433 * c176 + c41 * 4 * ( c359 * c421 + c163 * c676 + c421 * c359 + c114 * c722)  + c727 + c726 + c434 * c175 + c35 * ( c679 + c678 + c677 + c431 * c123 + c40 * c725) )  / c42;
            const double c729 = c196 * c438;
            const double c730 = c180 * c459;
            const double c731 = c365 * c428 + c170 * c682 + c428 * c365 + c129 * c723 + c366 * c430 + c172 * c683 + c430 * c366 + c130 * c724;
            const double c732 = 3 * ( c364 * c437 + c179 * c681 + c437 * c364 + c127 * c731 / 2.) ;
            const double c733 = c194 * c455;
            const double c734 = c193 * c456;
            const double c735 = 0.0667245506031492 * c54 * -2 * ( c371 * c440 + c182 * c687 + c440 * c371 + c135 * ( c439 + c439 + c439 + c1 * 2. * ( c690 + c689 + c688 + c436 * c139 + c50 * c731) )  / 2.) ;
            const double c736 = c189 * c442;
            const double c737 = c184 * c450 + c736;
            const double c738 = c185 * c435;
            const double c739 = c177 * c445 + c738;
            const double c740 = c381 * c446;
            const double c741 = c387 * c451;
            const double c742 = c735 / c58 - c736 / c153 - ( c737 / c153 - ( c387 * c443)  / c335)  - ( ( c450 * c184 + c55 * 0.1243627634786195 * ( c188 * c448 + c187 * c449 + c448 * c188 + c145 * (  - ( c728 / c56 - c738 / c148 - ( c739 / c148 - ( c381 * c444)  / c328)  - ( ( c445 * c177 + c43 * 0.3109069086965489e-1 * c732 + c739)  / c148 - c740 / c328 - ( ( c186 * c695 + c740)  / c328 - ( c638 * c447)  / c587) ) ) ) )  + c737)  / c153 - c741 / c335 - ( ( c190 * c697 + c741)  / c335 - ( c639 * c452)  / c589) ) ;
            const double c743 = c184 * c453;
            const double c744 = c191 * c442;
            const double c745 = c195 * c457;
            const double c746 = c180 * c469;
            const double c747 = c194 * c465;
            const double c748 = c193 * c466;
            const double c749 = 0.0667245506031492 * c441;
            const double c750 = c189 * c461;
            const double c751 = c749 / c58 - c750 / c153 - ( ( c450 * c198 + c750)  / c153 - ( c387 * c462)  / c335) ;
            const double c752 = c184 * c463;
            const double c753 = c191 * c461;
            const double c754 = c470 + c470 + c1 * 0.3109069086965489e-1 * ( c746 + c438 * c204 + c746 + c47 * ( ( c747 + c748 + c455 * c202 + c63 * (  - ( c370 * c464 + c192 * c700 + c454 * c397 + c134 * 0.3109069086965489e-1 * ( c751 + 2 * ( 2 * c191 * c463 + c453 * c199 + c59 * c751) ) ) )  + c748 + c747 + c456 * c201 + c61 * ( c752 + c753 + c453 * c198 + c55 * c751 + c753 + c752 + c442 * c199 + c62 * c749) )  / 4. / c159 - ( c203 * c457)  / c342 - ( ( 2 * c195 * c467)  / c342 - ( c653 * c458)  / c594) ) ) ;
            const double c755 = c180 * c480;
            const double c756 = c194 * c476;
            const double c757 = c193 * c477;
            const double c758 = 0.0667245506031492 * 2 * c441;
            const double c759 = c189 * c472;
            const double c760 = c758 / c58 - c759 / c153 - ( ( c450 * c207 + c759)  / c153 - ( c387 * c473)  / c335) ;
            const double c761 = c184 * c474;
            const double c762 = c191 * c472;
            const double c763 = c203 * c467;
            const double c764 = c488 + c1 * 0.3109069086965489e-1 * ( c180 * c487 + c47 * ( ( c202 * c465 + c193 * c484 + c465 * c202 + c63 * (  - ( c397 * c464 + c192 * c707 + c464 * c397 + c134 * 0.3109069086965489e-1 * 2 * ( c199 * c463 + c463 * c199) ) )  + c201 * c466 + c194 * c483 + c466 * c201 + c61 * ( c198 * c463 + c463 * c198 + c199 * c461 + c461 * c199) )  / 4. / c159 - c763 / c342 - ( ( c195 * c485 + c763)  / c342 - ( c653 * c468)  / c594) ) ) ;
            const double c765 = c212 * c467;
            const double c766 = c203 * c478;
            const double c767 = c212 * c478;
            const double c768 = c202 * c483;
            const double c769 = c201 * c484;
            const double c770 = c203 * c485;
            const double c771 = c1 * 0.3109069086965489e-1 * c47 * ( ( c768 + c769 + c483 * c202 + c63 * (  - ( c397 * c482 + c200 * c707 + c482 * c397) )  + c769 + c768 + c484 * c201)  / 4. / c159 - c770 / c342 - ( ( 2 * c770)  / c342 - ( c653 * c486)  / c594) ) ;
            const double c772 = c202 * c491;
            const double c773 = c201 * c492;
            const double c774 = c212 * c485;
            const double c775 = c203 * c493;
            const double c776 = c212 * c493;
            const double c777 = c203 * c500;
            const double c778 = c211 * c483;
            const double c779 = c201 * c506;
            const double c780 = c210 * c484;
            const double c781 = c202 * c505;
            const double c782 = c203 * c507;
            const double c783 = c211 * c498;
            const double c784 = c210 * c499;
            const double c785 = c212 * c500;
            const double c786 = c211 * c505;
            const double c787 = c210 * c506;
            if (rhoa >= eps)
                result.d3e_drarara = c344 + c344 + c344 + c1 * ( c564 + 0.3109069086965489e-1 * ( c565 + c566 + c306 * c160 + c65 * c571 + c566 + c565 + c343 * c133 + c47 * ( ( c572 + c573 + c338 * c157 + c63 * (  - ( c308 * c337 + c155 * -2 * ( c155 * -3 * c574 * c155 + c307 * c337)  + c337 * c308 + c134 * 0.3109069086965489e-1 * ( c590 + 2 * ( 2 * c154 * c336 + c336 * c154 + c59 * c590) ) ) )  + c573 + c572 + c339 * c156 + c61 * ( c591 + c592 + c336 * c144 + c55 * c590 + c592 + c591 + c321 * c154 + c62 * c581) )  / 4. / c159 - c593 / c342 - ( ( 2 * c593)  / c342 - ( 2 * c159 * c158 * c341)  / c594) ) ) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c396 + c396 + c344 + c1 * ( c621 + 0.3109069086965489e-1 * ( c622 + c623 + c306 * c196 + c65 * c627 + c623 + c622 + c343 * c180 + c47 * ( ( c628 + c629 + c338 * c194 + c63 * (  - ( c308 * c390 + c155 * -2 * ( c155 * c630 + c307 * c390)  + c337 * c370 + c134 * 0.3109069086965489e-1 * ( c640 + 2 * ( 2 * c154 * c389 + c336 * c191 + c59 * c640) ) ) )  + c629 + c628 + c339 * c193 + c61 * ( c641 + c642 + c336 * c184 + c55 * c640 + c642 + c641 + c321 * c191 + c62 * c635) )  / 4. / c159 - ( c195 * c340)  / c342 - ( ( 2 * c158 * c393)  / c342 - ( c643 * c341)  / c594) ) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = c654;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_draragab = c419 + c419 + c1 * 0.3109069086965489e-1 * ( c655 + c306 * c213 + c655 + c47 * ( ( c656 + c657 + c338 * c211 + c63 * (  - ( c308 * c413 + c155 * -2 * ( c155 * c658 + c307 * c413)  + c337 * c409 + c134 * 0.3109069086965489e-1 * ( c661 + 2 * ( 2 * c154 * c412 + c336 * c208 + c59 * c661) ) ) )  + c657 + c656 + c339 * c210 + c61 * ( c662 + c663 + c336 * c207 + c55 * c661 + c663 + c662 + c321 * c208 + c62 * c659) )  / 4. / c159 - ( c212 * c340)  / c342 - ( ( 2 * c158 * c416)  / c342 - ( c664 * c341)  / c594) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = c654;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c460 + c396 + c396 + c1 * ( c680 + 0.3109069086965489e-1 * ( c196 * c369 + c133 * c459 + c369 * c196 + c65 * c685 + c180 * c395 + c160 * c438 + c395 * c180 + c47 * ( ( c194 * c391 + c156 * c456 + c391 * c194 + c63 * (  - ( c370 * c390 + c155 * c686 + c390 * c370 + c134 * 0.3109069086965489e-1 * ( c698 + 2 * ( c191 * c389 + c154 * c453 + c389 * c191 + c59 * c698) ) ) )  + c193 * c392 + c157 * c455 + c392 * c193 + c61 * ( c184 * c389 + c154 * c442 + c389 * c184 + c55 * c698 + c191 * c376 + c144 * c453 + c376 * c191 + c62 * c691) )  / 4. / c159 - c699 / c342 - ( ( c158 * c457 + c699)  / c342 - ( c643 * c394)  / c594) ) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = c703;
            if (rhoa >= eps && rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drarbgab = c481 + c419 + c1 * 0.3109069086965489e-1 * ( c133 * c480 + c369 * c213 + c180 * c418 + c47 * ( ( c194 * c414 + c156 * c477 + c391 * c211 + c63 * (  - ( c370 * c413 + c155 * c704 + c390 * c409 + c134 * 0.3109069086965489e-1 * ( c706 + 2 * ( c191 * c412 + c154 * c474 + c389 * c208 + c59 * c706) ) ) )  + c193 * c415 + c157 * c476 + c392 * c210 + c61 * ( c184 * c412 + c154 * c472 + c389 * c207 + c55 * c706 + c191 * c410 + c144 * c474 + c376 * c208 + c62 * c705) )  / 4. / c159 - ( c212 * c393)  / c342 - ( ( c158 * c478 + c195 * c416)  / c342 - ( c664 * c394)  / c594) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = c703;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = c709;
            if (rhoa >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragaagab = c496 + c1 * 0.3109069086965489e-1 * ( c133 * c495 + c47 * ( ( c202 * c414 + c156 * c492 + c402 * c211 + c63 * (  - ( c397 * c413 + c155 * c710 + c401 * c409 + c134 * 0.3109069086965489e-1 * 2 * ( c199 * c412 + c400 * c208) ) )  + c201 * c415 + c157 * c491 + c403 * c210 + c61 * ( c198 * c412 + c400 * c207 + c199 * c410 + c398 * c208) )  / 4. / c159 - c711 / c342 - ( ( c158 * c493 + c712)  / c342 - ( c664 * c405)  / c594) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = c709;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragabgab = c503 + c1 * 0.3109069086965489e-1 * ( c133 * c502 + c47 * ( ( c211 * c414 + c156 * c499 + c414 * c211 + c63 * (  - ( c409 * c413 + c155 * c713 + c413 * c409 + c134 * 0.3109069086965489e-1 * 2 * ( c208 * c412 + c412 * c208) ) )  + c210 * c415 + c157 * c498 + c415 * c210 + c61 * ( c207 * c412 + c412 * c207 + c208 * c410 + c410 * c208) )  / 4. / c159 - c714 / c342 - ( ( c158 * c500 + c714)  / c342 - ( c664 * c417)  / c594) ) ) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragabgbb = c510 + c1 * 0.3109069086965489e-1 * ( c133 * c509 + c47 * ( ( c211 * c402 + c156 * c506 + c414 * c202 + c63 * (  - ( c409 * c401 + c155 * c715 + c413 * c397 + c134 * 0.3109069086965489e-1 * 2 * ( c208 * c400 + c412 * c199) ) )  + c210 * c403 + c157 * c505 + c415 * c201 + c61 * ( c207 * c400 + c412 * c198 + c208 * c398 + c410 * c199) )  / 4. / c159 - c712 / c342 - ( ( c158 * c507 + c711)  / c342 - ( c653 * c417)  / c594) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = c709;
            if (rhob >= eps)
                result.d3e_drbrbrb = c460 + c460 + c460 + c1 * ( c728 + 0.3109069086965489e-1 * ( c729 + c730 + c438 * c196 + c65 * c732 + c730 + c729 + c459 * c180 + c47 * ( ( c733 + c734 + c455 * c194 + c63 * (  - ( c370 * c454 + c192 * c686 + c454 * c370 + c134 * 0.3109069086965489e-1 * ( c742 + 2 * ( 2 * c191 * c453 + c453 * c191 + c59 * c742) ) ) )  + c734 + c733 + c456 * c193 + c61 * ( c743 + c744 + c453 * c184 + c55 * c742 + c744 + c743 + c442 * c191 + c62 * c735) )  / 4. / c159 - c745 / c342 - ( ( 2 * c745)  / c342 - ( c643 * c458)  / c594) ) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = c754;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbrbgab = c481 + c481 + c1 * 0.3109069086965489e-1 * ( c755 + c438 * c213 + c755 + c47 * ( ( c756 + c757 + c455 * c211 + c63 * (  - ( c370 * c475 + c192 * c704 + c454 * c409 + c134 * 0.3109069086965489e-1 * ( c760 + 2 * ( 2 * c191 * c474 + c453 * c208 + c59 * c760) ) ) )  + c757 + c756 + c456 * c210 + c61 * ( c761 + c762 + c453 * c207 + c55 * c760 + c762 + c761 + c442 * c208 + c62 * c758) )  / 4. / c159 - ( c212 * c457)  / c342 - ( ( 2 * c195 * c478)  / c342 - ( c664 * c458)  / c594) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = c754;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = c764;
            if (rhob >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgaagab = c496 + c1 * 0.3109069086965489e-1 * ( c180 * c495 + c47 * ( ( c202 * c476 + c193 * c492 + c465 * c211 + c63 * (  - ( c397 * c475 + c192 * c710 + c464 * c409 + c134 * 0.3109069086965489e-1 * 2 * ( c199 * c474 + c463 * c208) ) )  + c201 * c477 + c194 * c491 + c466 * c210 + c61 * ( c198 * c474 + c463 * c207 + c199 * c472 + c461 * c208) )  / 4. / c159 - c765 / c342 - ( ( c195 * c493 + c766)  / c342 - ( c664 * c468)  / c594) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = c764;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgabgab = c503 + c1 * 0.3109069086965489e-1 * ( c180 * c502 + c47 * ( ( c211 * c476 + c193 * c499 + c476 * c211 + c63 * (  - ( c409 * c475 + c192 * c713 + c475 * c409 + c134 * 0.3109069086965489e-1 * 2 * ( c208 * c474 + c474 * c208) ) )  + c210 * c477 + c194 * c498 + c477 * c210 + c61 * ( c207 * c474 + c474 * c207 + c208 * c472 + c472 * c208) )  / 4. / c159 - c767 / c342 - ( ( c195 * c500 + c767)  / c342 - ( c664 * c479)  / c594) ) ) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgabgbb = c510 + c1 * 0.3109069086965489e-1 * ( c180 * c509 + c47 * ( ( c211 * c465 + c193 * c506 + c476 * c202 + c63 * (  - ( c409 * c464 + c192 * c715 + c475 * c397 + c134 * 0.3109069086965489e-1 * 2 * ( c208 * c463 + c474 * c199) ) )  + c210 * c466 + c194 * c505 + c477 * c201 + c61 * ( c207 * c463 + c474 * c198 + c208 * c461 + c472 * c199) )  / 4. / c159 - c766 / c342 - ( ( c195 * c507 + c765)  / c342 - ( c653 * c479)  / c594) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = c764;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = c771;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagaagab = c1 * 0.3109069086965489e-1 * c47 * ( ( c772 + c773 + c483 * c211 + c63 * (  - ( c397 * c490 + c200 * c710 + c482 * c409) )  + c773 + c772 + c484 * c210)  / 4. / c159 - c774 / c342 - ( ( 2 * c775)  / c342 - ( c664 * c486)  / c594) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = c771;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagabgab = c1 * 0.3109069086965489e-1 * c47 * ( ( c211 * c491 + c201 * c499 + c491 * c211 + c63 * (  - ( c409 * c490 + c200 * c713 + c490 * c409) )  + c210 * c492 + c202 * c498 + c492 * c210)  / 4. / c159 - c776 / c342 - ( ( c777 + c776)  / c342 - ( c664 * c494)  / c594) ) ;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagabgbb = c1 * 0.3109069086965489e-1 * c47 * ( ( c778 + c779 + c491 * c202 + c63 * (  - ( c409 * c482 + c200 * c715 + c490 * c397) )  + c780 + c781 + c492 * c201)  / 4. / c159 - c775 / c342 - ( ( c782 + c774)  / c342 - ( c653 * c494)  / c594) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = c771;
            if (std::abs(gammaab) >= eps_gamma)
                result.d3e_dgabgabgab = c1 * 0.3109069086965489e-1 * c47 * ( ( c783 + c784 + c498 * c211 + c63 * (  - ( c409 * c497 + c209 * c713 + c497 * c409) )  + c784 + c783 + c499 * c210)  / 4. / c159 - c785 / c342 - ( ( 2 * c785)  / c342 - ( c664 * c501)  / c594) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgabgbb = c1 * 0.3109069086965489e-1 * c47 * ( ( c786 + c787 + c498 * c202 + c63 * (  - ( c409 * c504 + c209 * c715 + c497 * c397) )  + c787 + c786 + c499 * c201)  / 4. / c159 - c777 / c342 - ( ( 2 * c212 * c507)  / c342 - ( c653 * c501)  / c594) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgbbgbb = c1 * 0.3109069086965489e-1 * c47 * ( ( c781 + c780 + c505 * c202 + c63 * (  - ( c397 * c504 + c209 * c707 + c504 * c397) )  + c779 + c778 + c506 * c201)  / 4. / c159 - c782 / c342 - ( ( c774 + c782)  / c342 - ( c653 * c508)  / c594) ) ;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = c771;


            return result;
        }
    }
}

