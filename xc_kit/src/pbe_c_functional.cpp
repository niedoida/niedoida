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
            const double c2 = rhoa - rhob;
            const double c3 = c2 / c1;
            const double c4 = std::pow(c3, 4);
            const double c5 = 1 - c4;
            const double c6 = Pi * c1;
            const double c7 = 48. / c6;
            const double c8 = 1. / 3.;
            const double c9 = std::pow(c7, c8);
            const double c10 = ( 0.11125 * c9)  / 4. + 1;
            const double c11 = c9 / 4.;
            const double c12 = std::sqrt(c11);
            const double c13 = 3. / 2.;
            const double c14 = std::pow(c11, c13);
            const double c15 = std::pow(c11, 2);
            const double c16 = 0.0337738 * ( 10.357 * c12 + ( 3.6231 * c9)  / 4. + 0.88026 * c14 + 0.49671 * c15) ;
            const double c17 = 1. / c16 + 1;
            const double c18 = std::log(c17);
            const double c19 = c10 * c18;
            const double c20 = 0.9999999999999999 * c2;
            const double c21 = c20 / c1;
            const double c22 = c21 + 1.;
            const double c23 = 4. / 3.;
            const double c24 = 1. - c21;
            const double c25 = std::pow(c22, c23) + std::pow(c24, c23) - 2.;
            const double c26 = 0.0337738 * c19 * c25;
            const double c27 = std::pow(2., c8) - 1.;
            const double c28 = 3.4198418683227306 * c27;
            const double c29 = ( 0.21370 * c9)  / 4. + 1;
            const double c30 = 0.0621814 * ( 7.5957 * c12 + ( 3.5876 * c9)  / 4. + 1.6382 * c14 + 0.49294 * c15) ;
            const double c31 = 1. / c30 + 1;
            const double c32 = std::log(c31);
            const double c33 = 0.0621814 * c29 * c32;
            const double c34 = ( 0.20548 * c9)  / 4. + 1;
            const double c35 = 0.0310907 * ( 14.1189 * c12 + ( 6.1977 * c9)  / 4. + 3.3662 * c14 + 0.62517 * c15) ;
            const double c36 = 1. / c35 + 1;
            const double c37 = std::log(c36);
            const double c38 = c33 - 0.0310907 * c34 * c37;
            const double c39 = c38 * c25;
            const double c40 = 2. * c27;
            const double c41 = ( c5 * c26)  / c28 - c33 + ( c4 * c39)  / c40;
            const double c42 = c21 + 1;
            const double c43 = 2. / 3.;
            const double c44 = std::pow(c42, c43) + std::pow(c24, c43);
            const double c45 = c44 / 2.;
            const double c46 = std::pow(c45, 3);
            const double c47 = 0.06672455060314922 * ( gammaaa + 2 * gammaab + gammabb) ;
            const double c48 = std::pow(Pi, 2);
            const double c49 = 3. * c48 * c1;
            const double c50 = std::sqrt(std::pow(c49, c8) / Pi);
            const double c51 = 2. * c50 * c44;
            const double c52 = ( c1 * c51)  / 2. + 1e-16;
            const double c53 = std::pow(c52, 2);
            const double c54 = 0.3109069086965489e-1 * c46;
            const double c55 = std::exp( - c41 / c54);
            const double c56 = 0.3109069086965489e-1 * ( c55 - 1) ;
            const double c57 = 4. * c53 * c56;
            const double c58 = c47 / c57;
            const double c59 = c58 + 1;
            const double c60 = c59 * c47;
            const double c61 = 0.3109069086965489e-1 * ( c58 + std::pow(c58, 2) + 1) ;
            const double c62 = 4. * c53 * c61;
            const double c63 = c60 / c62 + 1;
            const double c64 = std::log(c63);
            const double c65 = c41 + 0.3109069086965489e-1 * c46 * c64;
            result.e = c1 * c65;


            if (n < 1)
                return result;

            // First derivatives

            const double c66 = std::pow(c3, 3);
            const double c67 = 1 / c1;
            const double c68 = std::pow(c1, 2);
            const double c69 = c2 / c68;
            const double c70 = c67 - c69;
            const double c71 = 4 * c66 * c70;
            const double c72 =  - c71;
            const double c73 = c8 - 1;
            const double c74 = c8 * std::pow(c7, c73);
            const double c75 = -48. * Pi;
            const double c76 = std::pow(c6, 2);
            const double c77 = c75 / c76;
            const double c78 = c74 * c77;
            const double c79 = ( 0.11125 * c78)  / 4.;
            const double c80 = c78 / 4.;
            const double c81 = 2 * c12;
            const double c82 = c80 / c81;
            const double c83 = c13 - 1;
            const double c84 = c13 * std::pow(c11, c83);
            const double c85 = c84 * c80;
            const double c86 = 2 * c11 * c80;
            const double c87 = 0.0337738 * ( 10.357 * c82 + ( 3.6231 * c78)  / 4. + 0.88026 * c85 + 0.49671 * c86) ;
            const double c88 =  - c87;
            const double c89 = std::pow(c16, 2);
            const double c90 = c88 / c89;
            const double c91 = c90 / c17;
            const double c92 = c18 * c79 + c10 * c91;
            const double c93 = c25 * c92;
            const double c94 = c23 - 1;
            const double c95 = c23 * std::pow(c22, c94);
            const double c96 = 0.9999999999999999 / c1;
            const double c97 = c20 / c68;
            const double c98 = c96 - c97;
            const double c99 = c23 * std::pow(c24, c94);
            const double c100 =  - c98;
            const double c101 = c95 * c98 + c99 * c100;
            const double c102 = 0.0337738 * ( c93 + c19 * c101) ;
            const double c103 = ( 0.2137 * c78)  / 4.;
            const double c104 = 0.0621814 * ( 7.5957 * c82 + ( 3.5876 * c78)  / 4. + 1.6382 * c85 + 0.49294 * c86) ;
            const double c105 =  - c104;
            const double c106 = std::pow(c30, 2);
            const double c107 = c105 / c106;
            const double c108 = c107 / c31;
            const double c109 = 0.0621814 * ( c32 * c103 + c29 * c108) ;
            const double c110 = ( 0.20548 * c78)  / 4.;
            const double c111 = 0.0310907 * ( 0.141189e2 * c82 + ( 6.1977 * c78)  / 4. + 3.3662 * c85 + 0.62517 * c86) ;
            const double c112 =  - c111;
            const double c113 = std::pow(c35, 2);
            const double c114 = c112 / c113;
            const double c115 = c114 / c36;
            const double c116 = c109 - 0.0310907 * ( c37 * c110 + c34 * c115) ;
            const double c117 = c25 * c116;
            const double c118 = c117 + c38 * c101;
            const double c119 = ( c26 * c72 + c5 * c102)  / c28 - c109 + ( c39 * c71 + c4 * c118)  / c40;
            const double c120 = std::pow(c45, 2);
            const double c121 = c43 - 1;
            const double c122 = c43 * std::pow(c42, c121);
            const double c123 = c43 * std::pow(c24, c121);
            const double c124 = c122 * c98 + c123 * c100;
            const double c125 = c124 / 2.;
            const double c126 = 3 * c120 * c125;
            const double c127 = 3. * c48;
            const double c128 = ( c8 * std::pow(c49, c73) * c127)  / Pi;
            const double c129 = 2 * c50;
            const double c130 = c128 / c129;
            const double c131 = c44 * c130;
            const double c132 = 2. * ( c131 + c50 * c124) ;
            const double c133 = ( c51 + c1 * c132)  / 2.;
            const double c134 = 2 * c52 * c133;
            const double c135 = 0.3109069086965489e-1 * c126;
            const double c136 = c135 * c41;
            const double c137 = std::pow(c54, 2);
            const double c138 =  - ( c119 / c54 - c136 / c137) ;
            const double c139 = c55 * c138;
            const double c140 = 0.3109069086965489e-1 * c139;
            const double c141 = 4. * ( c56 * c134 + c53 * c140) ;
            const double c142 =  - c141 * c47;
            const double c143 = std::pow(c57, 2);
            const double c144 = c142 / c143;
            const double c145 = c47 * c144;
            const double c146 = 0.3109069086965489e-1 * ( c144 + 2 * c58 * c144) ;
            const double c147 = 4. * ( c61 * c134 + c53 * c146) ;
            const double c148 = c147 * c60;
            const double c149 = std::pow(c62, 2);
            const double c150 = c145 / c62 - c148 / c149;
            const double c151 = c150 / c63;
            const double c152 = c119 + 0.3109069086965489e-1 * ( c64 * c126 + c46 * c151) ;
            const double c153 =  - ( c67 + c69) ;
            const double c154 = 4 * c66 * c153;
            const double c155 =  - c154;
            const double c156 =  - ( c96 + c97) ;
            const double c157 =  - c156;
            const double c158 = c95 * c156 + c99 * c157;
            const double c159 = 0.0337738 * ( c93 + c19 * c158) ;
            const double c160 = c117 + c38 * c158;
            const double c161 = ( c26 * c155 + c5 * c159)  / c28 - c109 + ( c39 * c154 + c4 * c160)  / c40;
            const double c162 = c122 * c156 + c123 * c157;
            const double c163 = c162 / 2.;
            const double c164 = 3 * c120 * c163;
            const double c165 = 2. * ( c131 + c50 * c162) ;
            const double c166 = ( c51 + c1 * c165)  / 2.;
            const double c167 = 2 * c52 * c166;
            const double c168 = 0.3109069086965489e-1 * c164;
            const double c169 = c168 * c41;
            const double c170 =  - ( c161 / c54 - c169 / c137) ;
            const double c171 = c55 * c170;
            const double c172 = 0.3109069086965489e-1 * c171;
            const double c173 = 4. * ( c56 * c167 + c53 * c172) ;
            const double c174 =  - c173 * c47;
            const double c175 = c174 / c143;
            const double c176 = c47 * c175;
            const double c177 = 0.3109069086965489e-1 * ( c175 + 2 * c58 * c175) ;
            const double c178 = 4. * ( c61 * c167 + c53 * c177) ;
            const double c179 = c178 * c60;
            const double c180 = c176 / c62 - c179 / c149;
            const double c181 = c180 / c63;
            const double c182 = c161 + 0.3109069086965489e-1 * ( c64 * c164 + c46 * c181) ;
            const double c183 = 0.0667245506031492 / c57;
            const double c184 = c47 * c183 + 0.0667245506031492 * c59;
            const double c185 = 0.3109069086965489e-1 * ( c183 + 2 * c58 * c183) ;
            const double c186 = 4. * c53 * c185;
            const double c187 = c186 * c60;
            const double c188 = c184 / c62 - c187 / c149;
            const double c189 = c188 / c63;
            const double c190 = 0.3109069086965489e-1 * c46 * c189;
            const double c191 = c1 * c190;
            const double c192 = 0.1334491012062984 / c57;
            const double c193 = c47 * c192 + 0.1334491012062984 * c59;
            const double c194 = 0.3109069086965489e-1 * ( c192 + 2 * c58 * c192) ;
            const double c195 = 4. * c53 * c194;
            const double c196 = c195 * c60;
            const double c197 = c193 / c62 - c196 / c149;
            const double c198 = c197 / c63;
            const double c199 = 0.3109069086965489e-1 * c46 * c198;
            if (rhoa >= eps)
                result.de_dra = c65 + c1 * c152;
            if (rhob >= eps)
                result.de_drb = c65 + c1 * c182;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c191;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c199;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c191;


            if (n < 2)
                return result;

            // Second derivatives

            const double c200 = std::pow(c3, 2);
            const double c201 = 3 * c200 * c70;
            const double c202 = -1 / c68;
            const double c203 = 1 / c68;
            const double c204 = 2 * c1;
            const double c205 = c204 * c2;
            const double c206 = std::pow(c68, 2);
            const double c207 = c205 / c206;
            const double c208 = c202 - ( c203 - c207) ;
            const double c209 = 4 * ( c70 * c201 + c66 * c208) ;
            const double c210 =  - c209;
            const double c211 = c73 - 1;
            const double c212 = c73 * std::pow(c7, c211);
            const double c213 = c8 * c212 * c77;
            const double c214 = 2 * c6 * Pi;
            const double c215 =  - c214 * c75;
            const double c216 = std::pow(c76, 2);
            const double c217 = c215 / c216;
            const double c218 = c77 * c213 + c74 * c217;
            const double c219 = ( 0.11125 * c218)  / 4.;
            const double c220 = c218 / 4.;
            const double c221 = 2 * c82;
            const double c222 = c221 * c80;
            const double c223 = std::pow(c81, 2);
            const double c224 = c220 / c81 - c222 / c223;
            const double c225 = c83 - 1;
            const double c226 = c83 * std::pow(c11, c225);
            const double c227 = c13 * c226 * c80;
            const double c228 = c80 * c227 + c84 * c220;
            const double c229 = 2 * ( std::pow(c80, 2) + c11 * c220) ;
            const double c230 = 0.0337738 * ( 10.357 * c224 + ( 3.6231 * c218)  / 4. + 0.88026 * c228 + 0.49671 * c229) ;
            const double c231 =  - c230;
            const double c232 = 2 * c16 * c87;
            const double c233 = c232 * c88;
            const double c234 = std::pow(c89, 2);
            const double c235 = c231 / c89 - c233 / c234;
            const double c236 = std::pow(c90, 2);
            const double c237 = std::pow(c17, 2);
            const double c238 = c235 / c17 - c236 / c237;
            const double c239 = c79 * c91 + c18 * c219 + c91 * c79 + c10 * c238;
            const double c240 = c25 * c239;
            const double c241 = c101 * c92;
            const double c242 = c94 - 1;
            const double c243 = c94 * std::pow(c22, c242);
            const double c244 = c23 * c243 * c98;
            const double c245 = -0.9999999999999999 / c68;
            const double c246 = 0.9999999999999999 / c68;
            const double c247 = c204 * c20;
            const double c248 = c247 / c206;
            const double c249 = c245 - ( c246 - c248) ;
            const double c250 = c94 * std::pow(c24, c242);
            const double c251 = c23 * c250 * c100;
            const double c252 =  - c249;
            const double c253 = c98 * c244 + c95 * c249 + c100 * c251 + c99 * c252;
            const double c254 = 0.0337738 * ( c92 * c101 + c240 + c241 + c19 * c253) ;
            const double c255 = ( 0.2137 * c218)  / 4.;
            const double c256 = 0.0621814 * ( 7.5957 * c224 + ( 3.5876 * c218)  / 4. + 1.6382 * c228 + 0.49294 * c229) ;
            const double c257 =  - c256;
            const double c258 = 2 * c30 * c104;
            const double c259 = c258 * c105;
            const double c260 = std::pow(c106, 2);
            const double c261 = c257 / c106 - c259 / c260;
            const double c262 = std::pow(c107, 2);
            const double c263 = std::pow(c31, 2);
            const double c264 = c261 / c31 - c262 / c263;
            const double c265 = 0.0621814 * ( c103 * c108 + c32 * c255 + c108 * c103 + c29 * c264) ;
            const double c266 = ( 0.20548 * c218)  / 4.;
            const double c267 = 0.0310907 * ( 0.141189e2 * c224 + ( 6.1977 * c218)  / 4. + 3.3662 * c228 + 0.62517 * c229) ;
            const double c268 =  - c267;
            const double c269 = 2 * c35 * c111;
            const double c270 = c269 * c112;
            const double c271 = std::pow(c113, 2);
            const double c272 = c268 / c113 - c270 / c271;
            const double c273 = std::pow(c114, 2);
            const double c274 = std::pow(c36, 2);
            const double c275 = c272 / c36 - c273 / c274;
            const double c276 = c265 - 0.0310907 * ( c110 * c115 + c37 * c266 + c115 * c110 + c34 * c275) ;
            const double c277 = c25 * c276;
            const double c278 = c101 * c116;
            const double c279 = c116 * c101 + c277 + c278 + c38 * c253;
            const double c280 = ( c72 * c102 + c26 * c210 + c102 * c72 + c5 * c254)  / c28 - c265 + ( c71 * c118 + c39 * c209 + c118 * c71 + c4 * c279)  / c40;
            const double c281 = 2 * c45 * c125;
            const double c282 = c121 - 1;
            const double c283 = c121 * std::pow(c42, c282);
            const double c284 = c43 * c283 * c98;
            const double c285 = c121 * std::pow(c24, c282);
            const double c286 = c43 * c285 * c100;
            const double c287 = c98 * c284 + c122 * c249 + c100 * c286 + c123 * c252;
            const double c288 = c287 / 2.;
            const double c289 = 3 * ( c125 * c281 + c120 * c288) ;
            const double c290 = ( c127 * c8 * c73 * std::pow(c49, c211) * c127)  / Pi;
            const double c291 = 2 * c130;
            const double c292 = c291 * c128;
            const double c293 = std::pow(c129, 2);
            const double c294 = c290 / c129 - c292 / c293;
            const double c295 = c44 * c294;
            const double c296 = c124 * c130;
            const double c297 = 2. * ( c130 * c124 + c295 + c296 + c50 * c287) ;
            const double c298 = ( c132 + c132 + c1 * c297)  / 2.;
            const double c299 = 2 * ( std::pow(c133, 2) + c52 * c298) ;
            const double c300 = c135 * c119;
            const double c301 = 0.3109069086965489e-1 * c289;
            const double c302 = c41 * c301 + c300;
            const double c303 = 2 * c54 * c135;
            const double c304 = c303 * c136;
            const double c305 = std::pow(c137, 2);
            const double c306 =  - ( c280 / c54 - c300 / c137 - ( c302 / c137 - c304 / c305) ) ;
            const double c307 = c138 * c139 + c55 * c306;
            const double c308 = 0.3109069086965489e-1 * c307;
            const double c309 = 4. * ( c134 * c140 + c56 * c299 + c140 * c134 + c53 * c308) ;
            const double c310 =  - c47 * c309;
            const double c311 = 2 * c57 * c141;
            const double c312 = c311 * c142;
            const double c313 = std::pow(c143, 2);
            const double c314 = c310 / c143 - c312 / c313;
            const double c315 = c47 * c314;
            const double c316 = c147 * c145;
            const double c317 = 0.3109069086965489e-1 * ( c314 + 2 * ( std::pow(c144, 2) + c58 * c314) ) ;
            const double c318 = 4. * ( c134 * c146 + c61 * c299 + c146 * c134 + c53 * c317) ;
            const double c319 = c60 * c318 + c316;
            const double c320 = 2 * c62 * c147;
            const double c321 = c320 * c148;
            const double c322 = std::pow(c149, 2);
            const double c323 = c315 / c62 - c316 / c149 - ( c319 / c149 - c321 / c322) ;
            const double c324 = std::pow(c150, 2);
            const double c325 = std::pow(c63, 2);
            const double c326 = c323 / c63 - c324 / c325;
            const double c327 = c280 + 0.3109069086965489e-1 * ( c126 * c151 + c64 * c289 + c151 * c126 + c46 * c326) ;
            const double c328 = 3 * c200 * c153;
            const double c329 =  - ( c203 + c207) ;
            const double c330 = c202 - c329;
            const double c331 = 4 * ( c70 * c328 + c66 * c330) ;
            const double c332 =  - c331;
            const double c333 = c92 * c158 + c240;
            const double c334 = c23 * c243 * c156;
            const double c335 =  - ( c246 + c248) ;
            const double c336 = c245 - c335;
            const double c337 = c23 * c250 * c157;
            const double c338 =  - c336;
            const double c339 = c98 * c334 + c95 * c336 + c100 * c337 + c99 * c338;
            const double c340 = 0.0337738 * ( c333 + c241 + c19 * c339) ;
            const double c341 = c116 * c158 + c277;
            const double c342 = c341 + c278 + c38 * c339;
            const double c343 = ( c72 * c159 + c26 * c332 + c102 * c155 + c5 * c340)  / c28 - c265 + ( c71 * c160 + c39 * c331 + c118 * c154 + c4 * c342)  / c40;
            const double c344 = 2 * c45 * c163;
            const double c345 = c43 * c283 * c156;
            const double c346 = c43 * c285 * c157;
            const double c347 = c98 * c345 + c122 * c336 + c100 * c346 + c123 * c338;
            const double c348 = c347 / 2.;
            const double c349 = 3 * ( c125 * c344 + c120 * c348) ;
            const double c350 = c130 * c162 + c295;
            const double c351 = 2. * ( c350 + c296 + c50 * c347) ;
            const double c352 = ( c165 + c132 + c1 * c351)  / 2.;
            const double c353 = 2 * ( c133 * c166 + c52 * c352) ;
            const double c354 = c168 * c119;
            const double c355 = 0.3109069086965489e-1 * c349;
            const double c356 = c41 * c355 + c135 * c161;
            const double c357 = 2 * c54 * c168;
            const double c358 = c357 * c136;
            const double c359 =  - ( c343 / c54 - c354 / c137 - ( c356 / c137 - c358 / c305) ) ;
            const double c360 = c138 * c171 + c55 * c359;
            const double c361 = 0.3109069086965489e-1 * c360;
            const double c362 = 4. * ( c134 * c172 + c56 * c353 + c140 * c167 + c53 * c361) ;
            const double c363 =  - c47 * c362;
            const double c364 = 2 * c57 * c173;
            const double c365 = c364 * c142;
            const double c366 = c363 / c143 - c365 / c313;
            const double c367 = c47 * c366;
            const double c368 = c178 * c145;
            const double c369 = 0.3109069086965489e-1 * ( c366 + 2 * ( c144 * c175 + c58 * c366) ) ;
            const double c370 = 4. * ( c134 * c177 + c61 * c353 + c146 * c167 + c53 * c369) ;
            const double c371 = c60 * c370 + c147 * c176;
            const double c372 = 2 * c62 * c178;
            const double c373 = c372 * c148;
            const double c374 = c367 / c62 - c368 / c149 - ( c371 / c149 - c373 / c322) ;
            const double c375 = c180 * c150;
            const double c376 = c374 / c63 - c375 / c325;
            const double c377 = c343 + 0.3109069086965489e-1 * ( c126 * c181 + c64 * c349 + c151 * c164 + c46 * c376) ;
            const double c378 =  - 0.0667245506031492 * c141;
            const double c379 = c378 / c143;
            const double c380 = 0.0667245506031492 * c144 + c47 * c379;
            const double c381 = c186 * c145;
            const double c382 = 0.3109069086965489e-1 * ( c379 + 2 * ( c144 * c183 + c58 * c379) ) ;
            const double c383 = 4. * ( c134 * c185 + c53 * c382) ;
            const double c384 = c60 * c383 + c147 * c184;
            const double c385 = 2 * c62 * c186;
            const double c386 = c385 * c148;
            const double c387 = c380 / c62 - c381 / c149 - ( c384 / c149 - c386 / c322) ;
            const double c388 = c188 * c150;
            const double c389 = c387 / c63 - c388 / c325;
            const double c390 = 0.3109069086965489e-1 * ( c126 * c189 + c46 * c389) ;
            const double c391 = c190 + c1 * c390;
            const double c392 =  - 0.1334491012062984 * c141;
            const double c393 = c392 / c143;
            const double c394 = 0.1334491012062984 * c144 + c47 * c393;
            const double c395 = c195 * c145;
            const double c396 = 0.3109069086965489e-1 * ( c393 + 2 * ( c144 * c192 + c58 * c393) ) ;
            const double c397 = 4. * ( c134 * c194 + c53 * c396) ;
            const double c398 = c60 * c397 + c147 * c193;
            const double c399 = 2 * c62 * c195;
            const double c400 = c399 * c148;
            const double c401 = c394 / c62 - c395 / c149 - ( c398 / c149 - c400 / c322) ;
            const double c402 = c197 * c150;
            const double c403 = c401 / c63 - c402 / c325;
            const double c404 = 0.3109069086965489e-1 * ( c126 * c198 + c46 * c403) ;
            const double c405 =  - ( c202 + c329) ;
            const double c406 = 4 * ( c153 * c328 + c66 * c405) ;
            const double c407 =  - c406;
            const double c408 =  - ( c245 + c335) ;
            const double c409 =  - c408;
            const double c410 = c156 * c334 + c95 * c408 + c157 * c337 + c99 * c409;
            const double c411 = 0.0337738 * ( c333 + c158 * c92 + c19 * c410) ;
            const double c412 = c341 + c158 * c116 + c38 * c410;
            const double c413 = ( c155 * c159 + c26 * c407 + c159 * c155 + c5 * c411)  / c28 - c265 + ( c154 * c160 + c39 * c406 + c160 * c154 + c4 * c412)  / c40;
            const double c414 = c156 * c345 + c122 * c408 + c157 * c346 + c123 * c409;
            const double c415 = c414 / 2.;
            const double c416 = 3 * ( c163 * c344 + c120 * c415) ;
            const double c417 = 2. * ( c350 + c162 * c130 + c50 * c414) ;
            const double c418 = ( c165 + c165 + c1 * c417)  / 2.;
            const double c419 = 2 * ( std::pow(c166, 2) + c52 * c418) ;
            const double c420 = c168 * c161;
            const double c421 = 0.3109069086965489e-1 * c416;
            const double c422 = c41 * c421 + c420;
            const double c423 = c357 * c169;
            const double c424 =  - ( c413 / c54 - c420 / c137 - ( c422 / c137 - c423 / c305) ) ;
            const double c425 = c170 * c171 + c55 * c424;
            const double c426 = 0.3109069086965489e-1 * c425;
            const double c427 = 4. * ( c167 * c172 + c56 * c419 + c172 * c167 + c53 * c426) ;
            const double c428 =  - c47 * c427;
            const double c429 = c364 * c174;
            const double c430 = c428 / c143 - c429 / c313;
            const double c431 = c47 * c430;
            const double c432 = c178 * c176;
            const double c433 = 0.3109069086965489e-1 * ( c430 + 2 * ( std::pow(c175, 2) + c58 * c430) ) ;
            const double c434 = 4. * ( c167 * c177 + c61 * c419 + c177 * c167 + c53 * c433) ;
            const double c435 = c60 * c434 + c432;
            const double c436 = c372 * c179;
            const double c437 = c431 / c62 - c432 / c149 - ( c435 / c149 - c436 / c322) ;
            const double c438 = std::pow(c180, 2);
            const double c439 = c437 / c63 - c438 / c325;
            const double c440 = c413 + 0.3109069086965489e-1 * ( c164 * c181 + c64 * c416 + c181 * c164 + c46 * c439) ;
            const double c441 =  - 0.0667245506031492 * c173;
            const double c442 = c441 / c143;
            const double c443 = 0.0667245506031492 * c175 + c47 * c442;
            const double c444 = c186 * c176;
            const double c445 = 0.3109069086965489e-1 * ( c442 + 2 * ( c175 * c183 + c58 * c442) ) ;
            const double c446 = 4. * ( c167 * c185 + c53 * c445) ;
            const double c447 = c60 * c446 + c178 * c184;
            const double c448 = c385 * c179;
            const double c449 = c443 / c62 - c444 / c149 - ( c447 / c149 - c448 / c322) ;
            const double c450 = c188 * c180;
            const double c451 = c449 / c63 - c450 / c325;
            const double c452 = 0.3109069086965489e-1 * ( c164 * c189 + c46 * c451) ;
            const double c453 = c190 + c1 * c452;
            const double c454 =  - 0.1334491012062984 * c173;
            const double c455 = c454 / c143;
            const double c456 = 0.1334491012062984 * c175 + c47 * c455;
            const double c457 = c195 * c176;
            const double c458 = 0.3109069086965489e-1 * ( c455 + 2 * ( c175 * c192 + c58 * c455) ) ;
            const double c459 = 4. * ( c167 * c194 + c53 * c458) ;
            const double c460 = c60 * c459 + c178 * c193;
            const double c461 = c399 * c179;
            const double c462 = c456 / c62 - c457 / c149 - ( c460 / c149 - c461 / c322) ;
            const double c463 = c197 * c180;
            const double c464 = c462 / c63 - c463 / c325;
            const double c465 = 0.3109069086965489e-1 * ( c164 * c198 + c46 * c464) ;
            const double c466 = 2 * 0.0667245506031492 * c183;
            const double c467 = c186 * c184;
            const double c468 = 0.3109069086965489e-1 * 2 * std::pow(c183, 2);
            const double c469 = 4. * c53 * c468;
            const double c470 = c60 * c469 + c467;
            const double c471 = c385 * c187;
            const double c472 = c466 / c62 - c467 / c149 - ( c470 / c149 - c471 / c322) ;
            const double c473 = std::pow(c188, 2);
            const double c474 = c472 / c63 - c473 / c325;
            const double c475 = 0.3109069086965489e-1 * c46 * c474;
            const double c476 = c1 * c475;
            const double c477 = 0.1334491012062984 * c183;
            const double c478 = 0.0667245506031492 * c192;
            const double c479 = c477 + c478;
            const double c480 = c195 * c184;
            const double c481 = 0.3109069086965489e-1 * 2 * c183 * c192;
            const double c482 = 4. * c53 * c481;
            const double c483 = c186 * c193;
            const double c484 = c60 * c482 + c483;
            const double c485 = c399 * c187;
            const double c486 = c479 / c62 - c480 / c149 - ( c484 / c149 - c485 / c322) ;
            const double c487 = c197 * c188;
            const double c488 = c486 / c63 - c487 / c325;
            const double c489 = 0.3109069086965489e-1 * c46 * c488;
            const double c490 = 2 * 0.1334491012062984 * c192;
            const double c491 = c195 * c193;
            const double c492 = 0.3109069086965489e-1 * 2 * std::pow(c192, 2);
            const double c493 = 4. * c53 * c492;
            const double c494 = c60 * c493 + c491;
            const double c495 = c399 * c196;
            const double c496 = c490 / c62 - c491 / c149 - ( c494 / c149 - c495 / c322) ;
            const double c497 = std::pow(c197, 2);
            const double c498 = c496 / c63 - c497 / c325;
            const double c499 = 0.3109069086965489e-1 * c46 * c498;
            const double c500 = c478 + c477;
            const double c501 = 0.3109069086965489e-1 * 2 * c192 * c183;
            const double c502 = 4. * c53 * c501;
            const double c503 = c60 * c502 + c480;
            const double c504 = c385 * c196;
            const double c505 = c500 / c62 - c483 / c149 - ( c503 / c149 - c504 / c322) ;
            const double c506 = c188 * c197;
            const double c507 = c505 / c63 - c506 / c325;
            const double c508 = 0.3109069086965489e-1 * c46 * c507;
            if (rhoa >= eps)
                result.d2e_drara = c152 + c152 + c1 * c327;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c182 + c152 + c1 * c377;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c391;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c199 + c1 * c404;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c391;
            if (rhob >= eps)
                result.d2e_drbrb = c182 + c182 + c1 * c440;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c453;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c199 + c1 * c465;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c453;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c476;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * c489;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c476;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * c499;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * c508;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c476;


            if (n < 3)
                return result;

            // Third derivatives

            const double c509 = c102 * c210;
            const double c510 = c72 * c254;
            const double c511 = c204 / c206;
            const double c512 = (  - c204)  / c206;
            const double c513 = 2 * c2;
            const double c514 = 2 * c68 * c204;
            const double c515 = std::pow(c206, 2);
            const double c516 = ( c514 * c205)  / c515;
            const double c517 = 4 * ( c201 * c208 + c70 * 3 * ( c70 * 2 * c3 * c70 + c200 * c208)  + c208 * c201 + c66 * ( c511 - ( c512 - ( ( c513 + c204)  / c206 - c516) ) ) ) ;
            const double c518 = c101 * c239;
            const double c519 = c92 * c253;
            const double c520 = c91 * c219;
            const double c521 = c79 * c238;
            const double c522 = c211 - 1;
            const double c523 = c213 * c217 + c77 * c8 * ( c77 * c73 * c211 * std::pow(c7, c522) * c77 + c212 * c217)  + c217 * c213 + c74 * ( (  - c75 * 2 * c48)  / c216 - ( 2 * c76 * c214 * c215)  / std::pow(c216, 2)) ;
            const double c524 = c523 / 4.;
            const double c525 = c221 * c220;
            const double c526 = c524 / c81 - c525 / c223 - ( ( c80 * 2 * c224 + c525)  / c223 - ( 2 * c81 * c221 * c222)  / std::pow(c223, 2)) ;
            const double c527 = c227 * c220 + c80 * c13 * ( c80 * c83 * c225 * std::pow(c11, c225 - 1) * c80 + c226 * c220)  + c220 * c227 + c84 * c524;
            const double c528 = 2 * ( 2 * c80 * c220 + c220 * c80 + c11 * c524) ;
            const double c529 = c232 * c231;
            const double c530 = c90 * c235;
            const double c531 = c25 * ( c520 + c521 + c219 * c91 + c18 * ( 0.11125 * c523)  / 4. + c521 + c520 + c238 * c79 + c10 * ( ( (  - 0.0337738 * ( 10.357 * c526 + ( 3.6231 * c523)  / 4. + 0.88026 * c527 + 0.49671 * c528) )  / c89 - c529 / c234 - ( ( c88 * 2 * ( std::pow(c87, 2) + c16 * c230)  + c529)  / c234 - ( 2 * c89 * c232 * c233)  / std::pow(c234, 2)) )  / c17 - c530 / c237 - ( ( 2 * c530)  / c237 - ( 2 * c17 * c90 * c236)  / std::pow(c237, 2)) ) ) ;
            const double c532 = c253 * c92;
            const double c533 = c242 - 1;
            const double c534 = c242 * std::pow(c22, c533);
            const double c535 = 0.9999999999999999 * c204;
            const double c536 = c535 / c206;
            const double c537 = ( -0.9999999999999999 * c204)  / c206;
            const double c538 = 2 * c20;
            const double c539 = ( c514 * c247)  / c515;
            const double c540 = c536 - ( c537 - ( ( c538 + c535)  / c206 - c539) ) ;
            const double c541 = c242 * std::pow(c24, c533);
            const double c542 =  - c540;
            const double c543 = c244 * c249 + c98 * c23 * ( c98 * c94 * c534 * c98 + c243 * c249)  + c249 * c244 + c95 * c540 + c251 * c252 + c100 * c23 * ( c100 * c94 * c541 * c100 + c250 * c252)  + c252 * c251 + c99 * c542;
            const double c544 = c108 * c255;
            const double c545 = c103 * c264;
            const double c546 = c258 * c257;
            const double c547 = c107 * c261;
            const double c548 = 0.0621814 * ( c544 + c545 + c255 * c108 + c32 * ( 0.2137 * c523)  / 4. + c545 + c544 + c264 * c103 + c29 * ( ( (  - 0.0621814 * ( 7.5957 * c526 + ( 3.5876 * c523)  / 4. + 1.6382 * c527 + 0.49294 * c528) )  / c106 - c546 / c260 - ( ( c105 * 2 * ( std::pow(c104, 2) + c30 * c256)  + c546)  / c260 - ( 2 * c106 * c258 * c259)  / std::pow(c260, 2)) )  / c31 - c547 / c263 - ( ( 2 * c547)  / c263 - ( 2 * c31 * c107 * c262)  / std::pow(c263, 2)) ) ) ;
            const double c549 = c118 * c209;
            const double c550 = c71 * c279;
            const double c551 = c101 * c276;
            const double c552 = c116 * c253;
            const double c553 = c115 * c266;
            const double c554 = c110 * c275;
            const double c555 = c269 * c268;
            const double c556 = c114 * c272;
            const double c557 = c25 * ( c548 - 0.0310907 * ( c553 + c554 + c266 * c115 + c37 * ( 0.20548 * c523)  / 4. + c554 + c553 + c275 * c110 + c34 * ( ( (  - 0.0310907 * ( 0.141189e2 * c526 + ( 6.1977 * c523)  / 4. + 3.3662 * c527 + 0.62517 * c528) )  / c113 - c555 / c271 - ( ( c112 * 2 * ( std::pow(c111, 2) + c35 * c267)  + c555)  / c271 - ( 2 * c113 * c269 * c270)  / std::pow(c271, 2)) )  / c36 - c556 / c274 - ( ( 2 * c556)  / c274 - ( 2 * c36 * c114 * c273)  / std::pow(c274, 2)) ) ) ) ;
            const double c558 = c253 * c116;
            const double c559 = ( c509 + c510 + c210 * c102 + c26 * (  - c517)  + c510 + c509 + c254 * c72 + c5 * 0.0337738 * ( c518 + c519 + c239 * c101 + c531 + c519 + c518 + c532 + c19 * c543) )  / c28 - c548 + ( c549 + c550 + c209 * c118 + c39 * c517 + c550 + c549 + c279 * c71 + c4 * ( c551 + c552 + c276 * c101 + c557 + c552 + c551 + c558 + c38 * c543) )  / c40;
            const double c560 = c151 * c289;
            const double c561 = c126 * c326;
            const double c562 = c282 - 1;
            const double c563 = c282 * std::pow(c42, c562);
            const double c564 = c282 * std::pow(c24, c562);
            const double c565 = c284 * c249 + c98 * c43 * ( c98 * c121 * c563 * c98 + c283 * c249)  + c249 * c284 + c122 * c540 + c286 * c252 + c100 * c43 * ( c100 * c121 * c564 * c100 + c285 * c252)  + c252 * c286 + c123 * c542;
            const double c566 = 3 * ( c281 * c288 + c125 * 2 * ( std::pow(c125, 2) + c45 * c288)  + c288 * c281 + c120 * c565 / 2.) ;
            const double c567 = c140 * c299;
            const double c568 = c134 * c308;
            const double c569 = c124 * c294;
            const double c570 = c130 * c287;
            const double c571 = c291 * c290;
            const double c572 = c44 * ( ( c127 * c8 * c127 * c73 * c211 * std::pow(c49, c522) * c127)  / Pi / c129 - c571 / c293 - ( ( c128 * 2 * c294 + c571)  / c293 - ( 2 * c129 * c291 * c292)  / std::pow(c293, 2)) ) ;
            const double c573 = c287 * c130;
            const double c574 = 2 * ( 2 * c133 * c298 + c298 * c133 + c52 * ( c297 + c297 + c297 + c1 * 2. * ( c569 + c570 + c294 * c124 + c572 + c570 + c569 + c573 + c50 * c565) )  / 2.) ;
            const double c575 = c135 * c280;
            const double c576 = c119 * c301 + c575;
            const double c577 = c303 * c302;
            const double c578 = std::pow(c305, 2);
            const double c579 = c311 * c310;
            const double c580 = std::pow(c313, 2);
            const double c581 = (  - c47 * 4. * ( c567 + c568 + c299 * c140 + c56 * c574 + c568 + c567 + c308 * c134 + c53 * 0.3109069086965489e-1 * ( c139 * c306 + c138 * c307 + c306 * c139 + c55 * (  - ( c559 / c54 - c575 / c137 - ( c576 / c137 - ( c303 * c300)  / c305)  - ( ( c301 * c119 + c41 * 0.3109069086965489e-1 * c566 + c576)  / c137 - c577 / c305 - ( ( c136 * 2 * ( std::pow(c135, 2) + c54 * c301)  + c577)  / c305 - ( 2 * c137 * c303 * c304)  / c578) ) ) ) ) ) )  / c143 - c579 / c313 - ( ( c142 * 2 * ( std::pow(c141, 2) + c57 * c309)  + c579)  / c313 - ( 2 * c143 * c311 * c312)  / c580) ;
            const double c582 = c147 * c315;
            const double c583 = c145 * c318 + c582;
            const double c584 = c146 * c299;
            const double c585 = c134 * c317;
            const double c586 = c320 * c319;
            const double c587 = std::pow(c322, 2);
            const double c588 = c150 * c323;
            const double c589 = std::pow(c325, 2);
            const double c590 = c102 * c332;
            const double c591 = c72 * c340;
            const double c592 = 2 * c3 * c153;
            const double c593 = ( c513 - c204)  / c206 - c516;
            const double c594 = 4 * ( c201 * c330 + c70 * 3 * ( c70 * c592 + c200 * c330)  + c208 * c328 + c66 * ( c511 - ( c512 - c593) ) ) ;
            const double c595 = c92 * c339;
            const double c596 = c239 * c158 + c531;
            const double c597 = c595 + c518;
            const double c598 = c94 * c534 * c156;
            const double c599 = ( c538 - c535)  / c206 - c539;
            const double c600 = c536 - ( c537 - c599) ;
            const double c601 = c94 * c541 * c157;
            const double c602 =  - c600;
            const double c603 = c244 * c336 + c98 * c23 * ( c98 * c598 + c243 * c336)  + c249 * c334 + c95 * c600 + c251 * c338 + c100 * c23 * ( c100 * c601 + c250 * c338)  + c252 * c337 + c99 * c602;
            const double c604 = c118 * c331;
            const double c605 = c71 * c342;
            const double c606 = c116 * c339;
            const double c607 = c276 * c158 + c557;
            const double c608 = c606 + c551;
            const double c609 = ( c590 + c591 + c210 * c159 + c26 * (  - c594)  + c591 + c590 + c254 * c155 + c5 * 0.0337738 * ( c518 + c595 + c596 + c597 + c532 + c19 * c603) )  / c28 - c548 + ( c604 + c605 + c209 * c160 + c39 * c594 + c605 + c604 + c279 * c154 + c4 * ( c551 + c606 + c607 + c608 + c558 + c38 * c603) )  / c40;
            const double c610 = c151 * c349;
            const double c611 = c126 * c376;
            const double c612 = c121 * c563 * c156;
            const double c613 = c121 * c564 * c157;
            const double c614 = c284 * c336 + c98 * c43 * ( c98 * c612 + c283 * c336)  + c249 * c345 + c122 * c600 + c286 * c338 + c100 * c43 * ( c100 * c613 + c285 * c338)  + c252 * c346 + c123 * c602;
            const double c615 = 3 * ( c281 * c348 + c125 * 2 * ( c125 * c163 + c45 * c348)  + c288 * c344 + c120 * c614 / 2.) ;
            const double c616 = c140 * c353;
            const double c617 = c134 * c361;
            const double c618 = c130 * c347;
            const double c619 = c294 * c162 + c572;
            const double c620 = c618 + c569;
            const double c621 = 2 * ( 2 * c133 * c352 + c298 * c166 + c52 * ( c351 + c351 + c297 + c1 * 2. * ( c569 + c618 + c619 + c620 + c573 + c50 * c614) )  / 2.) ;
            const double c622 = c119 * c355 + c135 * c343;
            const double c623 = 2 * c137 * c357;
            const double c624 = 2 * c143 * c364;
            const double c625 = (  - c47 * 4. * ( c616 + c617 + c299 * c172 + c56 * c621 + c617 + c616 + c308 * c167 + c53 * 0.3109069086965489e-1 * ( c139 * c359 + c138 * c360 + c306 * c171 + c55 * (  - ( c609 / c54 - ( c168 * c280)  / c137 - ( c622 / c137 - ( c357 * c300)  / c305)  - ( ( c301 * c161 + c41 * 0.3109069086965489e-1 * c615 + c622)  / c137 - ( c357 * c302)  / c305 - ( ( c136 * 2 * ( c135 * c168 + c54 * c355)  + c303 * c356)  / c305 - ( c623 * c304)  / c578) ) ) ) ) ) )  / c143 - ( c364 * c310)  / c313 - ( ( c142 * 2 * ( c141 * c173 + c57 * c362)  + c311 * c363)  / c313 - ( c624 * c312)  / c580) ;
            const double c626 = c145 * c370 + c147 * c367;
            const double c627 = c146 * c353;
            const double c628 = c134 * c369;
            const double c629 = 2 * c149 * c372;
            const double c630 = 2 * c63 * c180;
            const double c631 = c126 * c389;
            const double c632 = (  - 0.0667245506031492 * c309)  / c143 - ( c311 * c378)  / c313;
            const double c633 = c145 * c383 + c147 * c380;
            const double c634 = c134 * c382;
            const double c635 = 2 * c149 * c385;
            const double c636 = 2 * c63 * c188;
            const double c637 = c390 + c390 + c1 * 0.3109069086965489e-1 * ( c631 + c289 * c189 + c631 + c46 * ( ( ( 0.0667245506031492 * c314 + c47 * c632)  / c62 - ( c186 * c315)  / c149 - ( c633 / c149 - ( c385 * c316)  / c322)  - ( ( c318 * c184 + c60 * 4. * ( c634 + c299 * c185 + c634 + c53 * 0.3109069086965489e-1 * ( c632 + 2 * ( 2 * c144 * c379 + c314 * c183 + c58 * c632) ) )  + c633)  / c149 - ( c385 * c319)  / c322 - ( ( c148 * 2 * ( c147 * c186 + c62 * c383)  + c320 * c384)  / c322 - ( c635 * c321)  / c587) ) )  / c63 - ( c188 * c323)  / c325 - ( ( 2 * c150 * c387)  / c325 - ( c636 * c324)  / c589) ) ) ;
            const double c638 = c126 * c403;
            const double c639 = (  - 0.1334491012062984 * c309)  / c143 - ( c311 * c392)  / c313;
            const double c640 = c145 * c397 + c147 * c394;
            const double c641 = c134 * c396;
            const double c642 = 2 * c149 * c399;
            const double c643 = 2 * c63 * c197;
            const double c644 = 3 * ( c153 * c592 + c200 * c405) ;
            const double c645 =  - ( c512 + c593) ;
            const double c646 = 4 * ( c328 * c330 + c70 * c644 + c330 * c328 + c66 * ( c511 - c645) ) ;
            const double c647 = c158 * c239;
            const double c648 = c92 * c410;
            const double c649 = c647 + c648 + c596;
            const double c650 = c23 * ( c156 * c598 + c243 * c408) ;
            const double c651 =  - ( c537 + c599) ;
            const double c652 = c536 - c651;
            const double c653 = c23 * ( c157 * c601 + c250 * c409) ;
            const double c654 =  - c652;
            const double c655 = c334 * c336 + c98 * c650 + c336 * c334 + c95 * c652 + c337 * c338 + c100 * c653 + c338 * c337 + c99 * c654;
            const double c656 = c158 * c276;
            const double c657 = c116 * c410;
            const double c658 = c656 + c657 + c607;
            const double c659 = ( c159 * c332 + c72 * c411 + c332 * c159 + c26 * (  - c646)  + c155 * c340 + c102 * c407 + c340 * c155 + c5 * 0.0337738 * ( c649 + c597 + c339 * c92 + c19 * c655) )  / c28 - c548 + ( c160 * c331 + c71 * c412 + c331 * c160 + c39 * c646 + c154 * c342 + c118 * c406 + c342 * c154 + c4 * ( c658 + c608 + c339 * c116 + c38 * c655) )  / c40;
            const double c660 = 2 * ( std::pow(c163, 2) + c45 * c415) ;
            const double c661 = c43 * ( c156 * c612 + c283 * c408) ;
            const double c662 = c43 * ( c157 * c613 + c285 * c409) ;
            const double c663 = c345 * c336 + c98 * c661 + c336 * c345 + c122 * c652 + c346 * c338 + c100 * c662 + c338 * c346 + c123 * c654;
            const double c664 = 3 * ( c344 * c348 + c125 * c660 + c348 * c344 + c120 * c663 / 2.) ;
            const double c665 = c162 * c294;
            const double c666 = c130 * c414;
            const double c667 = c665 + c666 + c619;
            const double c668 = 2 * ( c166 * c352 + c133 * c418 + c352 * c166 + c52 * ( c417 + c351 + c351 + c1 * 2. * ( c667 + c620 + c347 * c130 + c50 * c663) )  / 2.) ;
            const double c669 = c168 * c343;
            const double c670 = c357 * c356;
            const double c671 = 2 * ( std::pow(c168, 2) + c54 * c421) ;
            const double c672 = c364 * c363;
            const double c673 = 2 * ( std::pow(c173, 2) + c57 * c427) ;
            const double c674 = (  - c47 * 4. * ( c172 * c353 + c134 * c426 + c353 * c172 + c56 * c668 + c167 * c361 + c140 * c419 + c361 * c167 + c53 * 0.3109069086965489e-1 * ( c171 * c359 + c138 * c425 + c359 * c171 + c55 * (  - ( c659 / c54 - c669 / c137 - ( ( c119 * c421 + c669)  / c137 - ( c357 * c354)  / c305)  - ( ( c355 * c161 + c41 * 0.3109069086965489e-1 * c664 + c161 * c355 + c135 * c413)  / c137 - c670 / c305 - ( ( c136 * c671 + c670)  / c305 - ( c623 * c358)  / c578) ) ) ) ) ) )  / c143 - c672 / c313 - ( ( c142 * c673 + c672)  / c313 - ( c624 * c365)  / c580) ;
            const double c675 = c178 * c367;
            const double c676 = c372 * c371;
            const double c677 = 2 * ( std::pow(c178, 2) + c62 * c434) ;
            const double c678 = c180 * c374;
            const double c679 = (  - 0.0667245506031492 * c362)  / c143 - ( c364 * c378)  / c313;
            const double c680 = 2 * ( c178 * c186 + c62 * c446) ;
            const double c681 = c452 + c390 + c1 * 0.3109069086965489e-1 * ( c126 * c451 + c349 * c189 + c164 * c389 + c46 * ( ( ( 0.0667245506031492 * c366 + c47 * c679)  / c62 - ( c186 * c367)  / c149 - ( ( c145 * c446 + c178 * c380)  / c149 - ( c385 * c368)  / c322)  - ( ( c370 * c184 + c60 * 4. * ( c134 * c445 + c353 * c185 + c167 * c382 + c53 * 0.3109069086965489e-1 * ( c679 + 2 * ( c175 * c379 + c144 * c442 + c366 * c183 + c58 * c679) ) )  + c176 * c383 + c147 * c443)  / c149 - ( c385 * c371)  / c322 - ( ( c148 * c680 + c372 * c384)  / c322 - ( c635 * c373)  / c587) ) )  / c63 - ( c188 * c374)  / c325 - ( ( c150 * c449 + c180 * c387)  / c325 - ( c636 * c375)  / c589) ) ) ;
            const double c682 = (  - 0.1334491012062984 * c362)  / c143 - ( c364 * c392)  / c313;
            const double c683 = 2 * ( c178 * c195 + c62 * c459) ;
            const double c684 = c186 * c380;
            const double c685 = c385 * c384;
            const double c686 = 2 * ( std::pow(c186, 2) + c62 * c469) ;
            const double c687 = c188 * c387;
            const double c688 = c475 + c1 * 0.3109069086965489e-1 * ( c126 * c474 + c46 * ( ( ( 2 * 0.0667245506031492 * c379)  / c62 - c684 / c149 - ( ( c145 * c469 + c684)  / c149 - ( c385 * c381)  / c322)  - ( ( c383 * c184 + c60 * 4. * ( c134 * c468 + c53 * 0.3109069086965489e-1 * 2 * ( c183 * c379 + c379 * c183) )  + c184 * c383 + c147 * c466)  / c149 - c685 / c322 - ( ( c148 * c686 + c685)  / c322 - ( c635 * c386)  / c587) ) )  / c63 - c687 / c325 - ( ( c150 * c472 + c687)  / c325 - ( c636 * c388)  / c589) ) ) ;
            const double c689 = 0.0667245506031492 * c393;
            const double c690 = 0.1334491012062984 * c379;
            const double c691 = c195 * c380;
            const double c692 = c186 * c394;
            const double c693 = c399 * c384;
            const double c694 = 2 * ( c186 * c195 + c62 * c482) ;
            const double c695 = c385 * c398;
            const double c696 = c197 * c387;
            const double c697 = c188 * c401;
            const double c698 = c195 * c394;
            const double c699 = c399 * c398;
            const double c700 = 2 * ( std::pow(c195, 2) + c62 * c493) ;
            const double c701 = c197 * c401;
            const double c702 = 2 * ( c195 * c186 + c62 * c502) ;
            const double c703 = c159 * c407;
            const double c704 = c155 * c411;
            const double c705 = 4 * ( c328 * c405 + c153 * c644 + c405 * c328 + c66 * (  - ( c511 + c645) ) ) ;
            const double c706 =  - ( c536 + c651) ;
            const double c707 =  - c706;
            const double c708 = c334 * c408 + c156 * c650 + c408 * c334 + c95 * c706 + c337 * c409 + c157 * c653 + c409 * c337 + c99 * c707;
            const double c709 = c160 * c406;
            const double c710 = c154 * c412;
            const double c711 = ( c703 + c704 + c407 * c159 + c26 * (  - c705)  + c704 + c703 + c411 * c155 + c5 * 0.0337738 * ( c649 + c648 + c647 + c410 * c92 + c19 * c708) )  / c28 - c548 + ( c709 + c710 + c406 * c160 + c39 * c705 + c710 + c709 + c412 * c154 + c4 * ( c658 + c657 + c656 + c410 * c116 + c38 * c708) )  / c40;
            const double c712 = c181 * c416;
            const double c713 = c164 * c439;
            const double c714 = c345 * c408 + c156 * c661 + c408 * c345 + c122 * c706 + c346 * c409 + c157 * c662 + c409 * c346 + c123 * c707;
            const double c715 = 3 * ( c344 * c415 + c163 * c660 + c415 * c344 + c120 * c714 / 2.) ;
            const double c716 = c172 * c419;
            const double c717 = c167 * c426;
            const double c718 = 2 * ( 2 * c166 * c418 + c418 * c166 + c52 * ( c417 + c417 + c417 + c1 * 2. * ( c667 + c666 + c665 + c414 * c130 + c50 * c714) )  / 2.) ;
            const double c719 = c168 * c413;
            const double c720 = c161 * c421 + c719;
            const double c721 = c357 * c422;
            const double c722 = c364 * c428;
            const double c723 = (  - c47 * 4. * ( c716 + c717 + c419 * c172 + c56 * c718 + c717 + c716 + c426 * c167 + c53 * 0.3109069086965489e-1 * ( c171 * c424 + c170 * c425 + c424 * c171 + c55 * (  - ( c711 / c54 - c719 / c137 - ( c720 / c137 - ( c357 * c420)  / c305)  - ( ( c421 * c161 + c41 * 0.3109069086965489e-1 * c715 + c720)  / c137 - c721 / c305 - ( ( c169 * c671 + c721)  / c305 - ( c623 * c423)  / c578) ) ) ) ) ) )  / c143 - c722 / c313 - ( ( c174 * c673 + c722)  / c313 - ( c624 * c429)  / c580) ;
            const double c724 = c178 * c431;
            const double c725 = c176 * c434 + c724;
            const double c726 = c177 * c419;
            const double c727 = c167 * c433;
            const double c728 = c372 * c435;
            const double c729 = c180 * c437;
            const double c730 = c164 * c451;
            const double c731 = (  - 0.0667245506031492 * c427)  / c143 - ( c364 * c441)  / c313;
            const double c732 = c176 * c446 + c178 * c443;
            const double c733 = c167 * c445;
            const double c734 = c452 + c452 + c1 * 0.3109069086965489e-1 * ( c730 + c416 * c189 + c730 + c46 * ( ( ( 0.0667245506031492 * c430 + c47 * c731)  / c62 - ( c186 * c431)  / c149 - ( c732 / c149 - ( c385 * c432)  / c322)  - ( ( c434 * c184 + c60 * 4. * ( c733 + c419 * c185 + c733 + c53 * 0.3109069086965489e-1 * ( c731 + 2 * ( 2 * c175 * c442 + c430 * c183 + c58 * c731) ) )  + c732)  / c149 - ( c385 * c435)  / c322 - ( ( c179 * c680 + c372 * c447)  / c322 - ( c635 * c436)  / c587) ) )  / c63 - ( c188 * c437)  / c325 - ( ( 2 * c180 * c449)  / c325 - ( c636 * c438)  / c589) ) ) ;
            const double c735 = c164 * c464;
            const double c736 = (  - 0.1334491012062984 * c427)  / c143 - ( c364 * c454)  / c313;
            const double c737 = c176 * c459 + c178 * c456;
            const double c738 = c167 * c458;
            const double c739 = c186 * c443;
            const double c740 = c385 * c447;
            const double c741 = c188 * c449;
            const double c742 = c475 + c1 * 0.3109069086965489e-1 * ( c164 * c474 + c46 * ( ( ( 2 * 0.0667245506031492 * c442)  / c62 - c739 / c149 - ( ( c176 * c469 + c739)  / c149 - ( c385 * c444)  / c322)  - ( ( c446 * c184 + c60 * 4. * ( c167 * c468 + c53 * 0.3109069086965489e-1 * 2 * ( c183 * c442 + c442 * c183) )  + c184 * c446 + c178 * c466)  / c149 - c740 / c322 - ( ( c179 * c686 + c740)  / c322 - ( c635 * c448)  / c587) ) )  / c63 - c741 / c325 - ( ( c180 * c472 + c741)  / c325 - ( c636 * c450)  / c589) ) ) ;
            const double c743 = 0.0667245506031492 * c455;
            const double c744 = 0.1334491012062984 * c442;
            const double c745 = c195 * c443;
            const double c746 = c186 * c456;
            const double c747 = c399 * c447;
            const double c748 = c385 * c460;
            const double c749 = c197 * c449;
            const double c750 = c188 * c462;
            const double c751 = c195 * c456;
            const double c752 = c399 * c460;
            const double c753 = c197 * c462;
            const double c754 = c186 * c466;
            const double c755 = c184 * c469 + c754;
            const double c756 = c385 * c470;
            const double c757 = c188 * c472;
            const double c758 = c1 * 0.3109069086965489e-1 * c46 * ( ( (  - c754)  / c149 - ( c755 / c149 - ( c385 * c467)  / c322)  - ( ( c469 * c184 + c755)  / c149 - c756 / c322 - ( ( c187 * c686 + c756)  / c322 - ( c635 * c471)  / c587) ) )  / c63 - c757 / c325 - ( ( 2 * c757)  / c325 - ( c636 * c473)  / c589) ) ;
            const double c759 = c195 * c466;
            const double c760 = c186 * c479;
            const double c761 = c184 * c482 + c760;
            const double c762 = c399 * c470;
            const double c763 = c385 * c484;
            const double c764 = c197 * c472;
            const double c765 = c188 * c486;
            const double c766 = c195 * c479;
            const double c767 = c186 * c490;
            const double c768 = c399 * c484;
            const double c769 = c197 * c486;
            const double c770 = c188 * c496;
            const double c771 = c184 * c502 + c759;
            const double c772 = c186 * c500;
            const double c773 = c193 * c469 + c772;
            const double c774 = c188 * c505;
            const double c775 = c195 * c490;
            const double c776 = c193 * c493 + c775;
            const double c777 = c399 * c494;
            const double c778 = c197 * c496;
            const double c779 = c193 * c502 + c195 * c500;
            const double c780 = c385 * c503;
            if (rhoa >= eps)
                result.d3e_drarara = c327 + c327 + c327 + c1 * ( c559 + 0.3109069086965489e-1 * ( c560 + c561 + c289 * c151 + c64 * c566 + c561 + c560 + c326 * c126 + c46 * ( ( ( c47 * c581)  / c62 - c582 / c149 - ( c583 / c149 - ( c320 * c316)  / c322)  - ( ( c318 * c145 + c60 * 4. * ( c584 + c585 + c299 * c146 + c61 * c574 + c585 + c584 + c317 * c134 + c53 * 0.3109069086965489e-1 * ( c581 + 2 * ( 2 * c144 * c314 + c314 * c144 + c58 * c581) ) )  + c583)  / c149 - c586 / c322 - ( ( c148 * 2 * ( std::pow(c147, 2) + c62 * c318)  + c586)  / c322 - ( 2 * c149 * c320 * c321)  / c587) ) )  / c63 - c588 / c325 - ( ( 2 * c588)  / c325 - ( 2 * c63 * c150 * c324)  / c589) ) ) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c377 + c377 + c327 + c1 * ( c609 + 0.3109069086965489e-1 * ( c610 + c611 + c289 * c181 + c64 * c615 + c611 + c610 + c326 * c164 + c46 * ( ( ( c47 * c625)  / c62 - ( c178 * c315)  / c149 - ( c626 / c149 - ( c372 * c316)  / c322)  - ( ( c318 * c176 + c60 * 4. * ( c627 + c628 + c299 * c177 + c61 * c621 + c628 + c627 + c317 * c167 + c53 * 0.3109069086965489e-1 * ( c625 + 2 * ( 2 * c144 * c366 + c314 * c175 + c58 * c625) ) )  + c626)  / c149 - ( c372 * c319)  / c322 - ( ( c148 * 2 * ( c147 * c178 + c62 * c370)  + c320 * c371)  / c322 - ( c629 * c321)  / c587) ) )  / c63 - ( c180 * c323)  / c325 - ( ( 2 * c150 * c374)  / c325 - ( c630 * c324)  / c589) ) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = c637;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_draragab = c404 + c404 + c1 * 0.3109069086965489e-1 * ( c638 + c289 * c198 + c638 + c46 * ( ( ( 0.1334491012062984 * c314 + c47 * c639)  / c62 - ( c195 * c315)  / c149 - ( c640 / c149 - ( c399 * c316)  / c322)  - ( ( c318 * c193 + c60 * 4. * ( c641 + c299 * c194 + c641 + c53 * 0.3109069086965489e-1 * ( c639 + 2 * ( 2 * c144 * c393 + c314 * c192 + c58 * c639) ) )  + c640)  / c149 - ( c399 * c319)  / c322 - ( ( c148 * 2 * ( c147 * c195 + c62 * c397)  + c320 * c398)  / c322 - ( c642 * c321)  / c587) ) )  / c63 - ( c197 * c323)  / c325 - ( ( 2 * c150 * c401)  / c325 - ( c643 * c324)  / c589) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = c637;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c440 + c377 + c377 + c1 * ( c659 + 0.3109069086965489e-1 * ( c181 * c349 + c126 * c439 + c349 * c181 + c64 * c664 + c164 * c376 + c151 * c416 + c376 * c164 + c46 * ( ( ( c47 * c674)  / c62 - c675 / c149 - ( ( c145 * c434 + c675)  / c149 - ( c372 * c368)  / c322)  - ( ( c370 * c176 + c60 * 4. * ( c177 * c353 + c134 * c433 + c353 * c177 + c61 * c668 + c167 * c369 + c146 * c419 + c369 * c167 + c53 * 0.3109069086965489e-1 * ( c674 + 2 * ( c175 * c366 + c144 * c430 + c366 * c175 + c58 * c674) ) )  + c176 * c370 + c147 * c431)  / c149 - c676 / c322 - ( ( c148 * c677 + c676)  / c322 - ( c629 * c373)  / c587) ) )  / c63 - c678 / c325 - ( ( c150 * c437 + c678)  / c325 - ( c630 * c375)  / c589) ) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = c681;
            if (rhoa >= eps && rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drarbgab = c465 + c404 + c1 * 0.3109069086965489e-1 * ( c126 * c464 + c349 * c198 + c164 * c403 + c46 * ( ( ( 0.1334491012062984 * c366 + c47 * c682)  / c62 - ( c195 * c367)  / c149 - ( ( c145 * c459 + c178 * c394)  / c149 - ( c399 * c368)  / c322)  - ( ( c370 * c193 + c60 * 4. * ( c134 * c458 + c353 * c194 + c167 * c396 + c53 * 0.3109069086965489e-1 * ( c682 + 2 * ( c175 * c393 + c144 * c455 + c366 * c192 + c58 * c682) ) )  + c176 * c397 + c147 * c456)  / c149 - ( c399 * c371)  / c322 - ( ( c148 * c683 + c372 * c398)  / c322 - ( c642 * c373)  / c587) ) )  / c63 - ( c197 * c374)  / c325 - ( ( c150 * c462 + c180 * c401)  / c325 - ( c643 * c375)  / c589) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = c681;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = c688;
            if (rhoa >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragaagab = c489 + c1 * 0.3109069086965489e-1 * ( c126 * c488 + c46 * ( ( ( c689 + c690)  / c62 - c691 / c149 - ( ( c145 * c482 + c692)  / c149 - ( c399 * c381)  / c322)  - ( ( c383 * c193 + c60 * 4. * ( c134 * c481 + c53 * 0.3109069086965489e-1 * 2 * ( c183 * c393 + c379 * c192) )  + c184 * c397 + c147 * c479)  / c149 - c693 / c322 - ( ( c148 * c694 + c695)  / c322 - ( c642 * c386)  / c587) ) )  / c63 - c696 / c325 - ( ( c150 * c486 + c697)  / c325 - ( c643 * c388)  / c589) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = c688;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragabgab = c499 + c1 * 0.3109069086965489e-1 * ( c126 * c498 + c46 * ( ( ( 2 * 0.1334491012062984 * c393)  / c62 - c698 / c149 - ( ( c145 * c493 + c698)  / c149 - ( c399 * c395)  / c322)  - ( ( c397 * c193 + c60 * 4. * ( c134 * c492 + c53 * 0.3109069086965489e-1 * 2 * ( c192 * c393 + c393 * c192) )  + c193 * c397 + c147 * c490)  / c149 - c699 / c322 - ( ( c148 * c700 + c699)  / c322 - ( c642 * c400)  / c587) ) )  / c63 - c701 / c325 - ( ( c150 * c496 + c701)  / c325 - ( c643 * c402)  / c589) ) ) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragabgbb = c508 + c1 * 0.3109069086965489e-1 * ( c126 * c507 + c46 * ( ( ( c690 + c689)  / c62 - c692 / c149 - ( ( c145 * c502 + c691)  / c149 - ( c385 * c395)  / c322)  - ( ( c397 * c184 + c60 * 4. * ( c134 * c501 + c53 * 0.3109069086965489e-1 * 2 * ( c192 * c379 + c393 * c183) )  + c193 * c383 + c147 * c500)  / c149 - c695 / c322 - ( ( c148 * c702 + c693)  / c322 - ( c635 * c400)  / c587) ) )  / c63 - c697 / c325 - ( ( c150 * c505 + c696)  / c325 - ( c636 * c402)  / c589) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = c688;
            if (rhob >= eps)
                result.d3e_drbrbrb = c440 + c440 + c440 + c1 * ( c711 + 0.3109069086965489e-1 * ( c712 + c713 + c416 * c181 + c64 * c715 + c713 + c712 + c439 * c164 + c46 * ( ( ( c47 * c723)  / c62 - c724 / c149 - ( c725 / c149 - ( c372 * c432)  / c322)  - ( ( c434 * c176 + c60 * 4. * ( c726 + c727 + c419 * c177 + c61 * c718 + c727 + c726 + c433 * c167 + c53 * 0.3109069086965489e-1 * ( c723 + 2 * ( 2 * c175 * c430 + c430 * c175 + c58 * c723) ) )  + c725)  / c149 - c728 / c322 - ( ( c179 * c677 + c728)  / c322 - ( c629 * c436)  / c587) ) )  / c63 - c729 / c325 - ( ( 2 * c729)  / c325 - ( c630 * c438)  / c589) ) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = c734;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbrbgab = c465 + c465 + c1 * 0.3109069086965489e-1 * ( c735 + c416 * c198 + c735 + c46 * ( ( ( 0.1334491012062984 * c430 + c47 * c736)  / c62 - ( c195 * c431)  / c149 - ( c737 / c149 - ( c399 * c432)  / c322)  - ( ( c434 * c193 + c60 * 4. * ( c738 + c419 * c194 + c738 + c53 * 0.3109069086965489e-1 * ( c736 + 2 * ( 2 * c175 * c455 + c430 * c192 + c58 * c736) ) )  + c737)  / c149 - ( c399 * c435)  / c322 - ( ( c179 * c683 + c372 * c460)  / c322 - ( c642 * c436)  / c587) ) )  / c63 - ( c197 * c437)  / c325 - ( ( 2 * c180 * c462)  / c325 - ( c643 * c438)  / c589) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = c734;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = c742;
            if (rhob >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgaagab = c489 + c1 * 0.3109069086965489e-1 * ( c164 * c488 + c46 * ( ( ( c743 + c744)  / c62 - c745 / c149 - ( ( c176 * c482 + c746)  / c149 - ( c399 * c444)  / c322)  - ( ( c446 * c193 + c60 * 4. * ( c167 * c481 + c53 * 0.3109069086965489e-1 * 2 * ( c183 * c455 + c442 * c192) )  + c184 * c459 + c178 * c479)  / c149 - c747 / c322 - ( ( c179 * c694 + c748)  / c322 - ( c642 * c448)  / c587) ) )  / c63 - c749 / c325 - ( ( c180 * c486 + c750)  / c325 - ( c643 * c450)  / c589) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = c742;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgabgab = c499 + c1 * 0.3109069086965489e-1 * ( c164 * c498 + c46 * ( ( ( 2 * 0.1334491012062984 * c455)  / c62 - c751 / c149 - ( ( c176 * c493 + c751)  / c149 - ( c399 * c457)  / c322)  - ( ( c459 * c193 + c60 * 4. * ( c167 * c492 + c53 * 0.3109069086965489e-1 * 2 * ( c192 * c455 + c455 * c192) )  + c193 * c459 + c178 * c490)  / c149 - c752 / c322 - ( ( c179 * c700 + c752)  / c322 - ( c642 * c461)  / c587) ) )  / c63 - c753 / c325 - ( ( c180 * c496 + c753)  / c325 - ( c643 * c463)  / c589) ) ) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgabgbb = c508 + c1 * 0.3109069086965489e-1 * ( c164 * c507 + c46 * ( ( ( c744 + c743)  / c62 - c746 / c149 - ( ( c176 * c502 + c745)  / c149 - ( c385 * c457)  / c322)  - ( ( c459 * c184 + c60 * 4. * ( c167 * c501 + c53 * 0.3109069086965489e-1 * 2 * ( c192 * c442 + c455 * c183) )  + c193 * c446 + c178 * c500)  / c149 - c748 / c322 - ( ( c179 * c702 + c747)  / c322 - ( c635 * c461)  / c587) ) )  / c63 - c750 / c325 - ( ( c180 * c505 + c749)  / c325 - ( c636 * c463)  / c589) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = c742;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = c758;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagaagab = c1 * 0.3109069086965489e-1 * c46 * ( ( (  - c759)  / c149 - ( c761 / c149 - ( c399 * c467)  / c322)  - ( ( c469 * c193 + c761)  / c149 - c762 / c322 - ( ( c187 * c694 + c763)  / c322 - ( c642 * c471)  / c587) ) )  / c63 - c764 / c325 - ( ( 2 * c765)  / c325 - ( c643 * c473)  / c589) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = c758;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagabgab = c1 * 0.3109069086965489e-1 * c46 * ( ( (  - c766)  / c149 - ( ( c184 * c493 + c766)  / c149 - ( c399 * c480)  / c322)  - ( ( c482 * c193 + c193 * c482 + c767)  / c149 - c768 / c322 - ( ( c187 * c700 + c768)  / c322 - ( c642 * c485)  / c587) ) )  / c63 - c769 / c325 - ( ( c770 + c769)  / c325 - ( c643 * c487)  / c589) ) ;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagabgbb = c1 * 0.3109069086965489e-1 * c46 * ( ( (  - c760)  / c149 - ( c771 / c149 - ( c385 * c480)  / c322)  - ( ( c482 * c184 + c773)  / c149 - c763 / c322 - ( ( c187 * c702 + c762)  / c322 - ( c635 * c485)  / c587) ) )  / c63 - c765 / c325 - ( ( c774 + c764)  / c325 - ( c636 * c487)  / c589) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = c758;
            if (std::abs(gammaab) >= eps_gamma)
                result.d3e_dgabgabgab = c1 * 0.3109069086965489e-1 * c46 * ( ( (  - c775)  / c149 - ( c776 / c149 - ( c399 * c491)  / c322)  - ( ( c493 * c193 + c776)  / c149 - c777 / c322 - ( ( c196 * c700 + c777)  / c322 - ( c642 * c495)  / c587) ) )  / c63 - c778 / c325 - ( ( 2 * c778)  / c325 - ( c643 * c497)  / c589) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgabgbb = c1 * 0.3109069086965489e-1 * c46 * ( ( (  - c767)  / c149 - ( c779 / c149 - ( c385 * c491)  / c322)  - ( ( c493 * c184 + c779)  / c149 - ( c385 * c494)  / c322 - ( ( c196 * c702 + c399 * c503)  / c322 - ( c635 * c495)  / c587) ) )  / c63 - c770 / c325 - ( ( 2 * c197 * c505)  / c325 - ( c636 * c497)  / c589) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgbbgbb = c1 * 0.3109069086965489e-1 * c46 * ( ( (  - c772)  / c149 - ( c773 / c149 - ( c385 * c483)  / c322)  - ( ( c502 * c184 + c771)  / c149 - c780 / c322 - ( ( c196 * c686 + c780)  / c322 - ( c635 * c504)  / c587) ) )  / c63 - c774 / c325 - ( ( c764 + c774)  / c325 - ( c636 * c506)  / c589) ) ;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = c758;


            return result;
        }
    }
}

