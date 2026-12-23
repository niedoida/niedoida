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
        XCFunctionalData r2scan_c_functional(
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
            const double c63 = 0.06672455060314922 * c54 * c62;
            const double c64 = 0.1778 * c53 + 1;
            const double c65 = 0.3109069086965489e-1 * c50;
            const double c66 = 4. * c64 * c65;
            const double c67 = -8. / 3.;
            const double c68 = std::pow(c1, c67);
            const double c69 = c61 * c68;
            const double c70 = 0.2612117298523359e-1 * c69;
            const double c71 = std::exp( - 58.880459747221543 * std::pow(c70, 2));
            const double c72 = 1 - ( 0.6141934409015852 * c26)  / c42;
            const double c73 = c72 * c8;
            const double c74 = c35 + std::pow(c5, 8) + 1;
            const double c75 = c73 * c74;
            const double c76 = std::sqrt(c53);
            const double c77 = 2 * c76;
            const double c78 = -0.0285764 * ( 0.0889 / c77 + 0.125541) ;
            const double c79 =  - c75 * c78;
            const double c80 = 0.0889 * c76 + 0.125541 * c53 + 1;
            const double c81 = std::pow(c80, 2);
            const double c82 = std::sqrt(c52);
            const double c83 = std::pow(c52, c44);
            const double c84 = 0.0337738 * ( 10.357 * c76 + 3.6231 * c53 + 0.88026 * c82 + 0.49671 * c83) ;
            const double c85 = 1. / c84;
            const double c86 = 0.11125 * c53 + 1;
            const double c87 = 0.0337738 * ( 10.357 / c77 + ( 2.64078 * c76)  / 2. + 0.99342 * c53 + 3.6231) ;
            const double c88 = c86 * c87;
            const double c89 = std::pow(c84, 2);
            const double c90 = c85 + 1;
            const double c91 = c89 * c90;
            const double c92 = 0.11125 * std::log1p(c85) - c88 / c91;
            const double c93 = 0.0337738 * c92 * c26;
            const double c94 = 0.0621814 * ( 7.5957 * c76 + 3.5876 * c53 + 1.6382 * c82 + 0.49294 * c83) ;
            const double c95 = 1. / c94;
            const double c96 = 0.21370 * c53 + 1;
            const double c97 = 0.0621814 * ( 7.5957 / c77 + ( 4.9146 * c76)  / 2. + 0.98588 * c53 + 3.5876) ;
            const double c98 = c96 * c97;
            const double c99 = std::pow(c94, 2);
            const double c100 = c95 + 1;
            const double c101 = c99 * c100;
            const double c102 = 0.0621814 * ( 0.2137 * std::log1p(c95) - c98 / c101) ;
            const double c103 = 0.0310907 * ( 14.1189 * c76 + 6.1977 * c53 + 3.3662 * c82 + 0.62517 * c83) ;
            const double c104 = 1. / c103;
            const double c105 = 0.20548 * c53 + 1;
            const double c106 = 0.0310907 * ( 0.141189e2 / c77 + ( 10.0986 * c76)  / 2. + 1.25034 * c53 + 6.1977) ;
            const double c107 = c105 * c106;
            const double c108 = std::pow(c103, 2);
            const double c109 = c104 + 1;
            const double c110 = c108 * c109;
            const double c111 = c102 - 0.0310907 * ( 0.20548 * std::log1p(c104) - c107 / c110) ;
            const double c112 = c111 * c26;
            const double c113 = c79 / c81 - ( ( c8 * c93)  / c29 - c102 + ( c35 * c112)  / c42) ;
            const double c114 = -0.0285764 * c75;
            const double c115 = -0.5269646920660948e-1 * ( 20 * c53 * c113 - 0.045 * ( c114 / c80 - c43) ) ;
            const double c116 = 0.2612117298523359e-1 * c69 * c115;
            const double c117 = c71 * c116;
            const double c118 = 5. / 3.;
            const double c119 = std::pow(c23, c118) + std::pow(c25, c118);
            const double c120 = 0.3109069086965489e-1 * c47 * c119;
            const double c121 = c50 * c120;
            const double c122 = 4 * ( c63 / c66 - c117 / c121) ;
            const double c123 =  - std::log1p(c122) / 4.;
            const double c124 = std::expm1(c123);
            const double c125 =  - c50 * c124;
            const double c126 = std::log1p(c125);
            const double c127 = c43 + 0.3109069086965489e-1 * c47 * c126;
            const double c128 = 8 * c1;
            const double c129 = taua + taub - c61 / c128;
            const double c130 = std::pow(c1, c118);
            const double c131 = 0.001 * c61;
            const double c132 = ( 2.8712340001881921 * c130 * c119)  / 2. + c131 / c128;
            const double c133 = std::pow(c132, -1);
            const double c134 = c129 * c133;
            const double c135 = 0.64 * c134;
            const double c136 = 1 - c134;
            const double c137 = std::exp( - c135 / c136);
            const double c138 = std::exp(1.5 / c136);
            const double c139 = (0 >= c134 ? c137 : (2.5 >= c134 ? horner(c134, 1., -0.64, -0.4352, -1.535685604548788751, 3.06156025217470934, -1.915710236205970866, 0.516884468372196746, -0.51848879792146469e-1) :  - 0.7 * c138));
            const double c140 = 0.0285764 * c80;
            const double c141 = 0.0285764 / c140;
            const double c142 = std::expm1(c141);
            const double c143 = 0.1337674177213004e-1 * c69;
            const double c144 =  - std::log1p(c143) / 4.;
            const double c145 = std::expm1(c144);
            const double c146 =  - c142 * c145;
            const double c147 = 0.0285764 * std::log1p(c146) - 0.0285764 / c80;
            const double c148 = c147 * c75 - c127;
            const double c149 = c127 + c139 * c148;
            result.e = c1 * c149;


            if (n < 1)
                return result;

            // First derivatives

            const double c150 = 2 * rhob;
            const double c151 = std::pow(c1, 2);
            const double c152 = c150 / c151;
            const double c153 = -2 * rhob;
            const double c154 = c153 / c151;
            const double c155 = c3 * c152 + c2 * c154;
            const double c156 = 2 * c5 * c152;
            const double c157 = c7 * c155 + c4 * c156;
            const double c158 = c11 - 1;
            const double c159 = c11 * std::pow(c10, c158);
            const double c160 = -48. * Pi;
            const double c161 = std::pow(c9, 2);
            const double c162 = c160 / c161;
            const double c163 = c159 * c162;
            const double c164 = ( 0.11125 * c163)  / 4.;
            const double c165 = c163 / 4.;
            const double c166 = 2 * c15;
            const double c167 = c165 / c166;
            const double c168 = c16 - 1;
            const double c169 = c16 * std::pow(c14, c168);
            const double c170 = c169 * c165;
            const double c171 = 2 * c14 * c165;
            const double c172 = 0.0337738 * ( 10.357 * c167 + ( 3.6231 * c163)  / 4. + 0.88026 * c170 + 0.49671 * c171) ;
            const double c173 =  - c172;
            const double c174 = std::pow(c19, 2);
            const double c175 = c173 / c174;
            const double c176 = c20 + 1;
            const double c177 = c175 / c176;
            const double c178 = c21 * c164 + c13 * c177;
            const double c179 = c26 * c178;
            const double c180 = c24 - 1;
            const double c181 = c24 * std::pow(c23, c180);
            const double c182 = 1.9999999999999998 * rhob;
            const double c183 = c182 / c151;
            const double c184 = c24 * std::pow(c25, c180);
            const double c185 = -1.9999999999999998 * rhob;
            const double c186 = c185 / c151;
            const double c187 = c181 * c183 + c184 * c186;
            const double c188 = 0.0337738 * ( c179 + c22 * c187) ;
            const double c189 = ( 0.2137 * c163)  / 4.;
            const double c190 = 0.0621814 * ( 7.5957 * c167 + ( 3.5876 * c163)  / 4. + 1.6382 * c170 + 0.49294 * c171) ;
            const double c191 =  - c190;
            const double c192 = std::pow(c31, 2);
            const double c193 = c191 / c192;
            const double c194 = c32 + 1;
            const double c195 = c193 / c194;
            const double c196 = 0.0621814 * ( c33 * c189 + c30 * c195) ;
            const double c197 = std::pow(c5, 3);
            const double c198 = 4 * c197 * c152;
            const double c199 = ( 0.20548 * c163)  / 4.;
            const double c200 = 0.0310907 * ( 0.141189e2 * c167 + ( 6.1977 * c163)  / 4. + 3.3662 * c170 + 0.62517 * c171) ;
            const double c201 =  - c200;
            const double c202 = std::pow(c37, 2);
            const double c203 = c201 / c202;
            const double c204 = c38 + 1;
            const double c205 = c203 / c204;
            const double c206 = c196 - 0.0310907 * ( c39 * c199 + c36 * c205) ;
            const double c207 = c26 * c206;
            const double c208 = c207 + c40 * c187;
            const double c209 = ( c27 * c157 + c8 * c188)  / c29 - c196 + ( c41 * c198 + c35 * c208)  / c42;
            const double c210 = std::pow(c46, 2);
            const double c211 = c44 - 1;
            const double c212 = c44 * std::pow(c23, c211);
            const double c213 = c44 * std::pow(c25, c211);
            const double c214 = c212 * c183 + c213 * c186;
            const double c215 = c214 / 2.;
            const double c216 = 3 * c210 * c215;
            const double c217 = std::exp(c49);
            const double c218 = 0.3109069086965489e-1 * c216;
            const double c219 = c218 * c43;
            const double c220 = std::pow(c48, 2);
            const double c221 =  - ( c209 / c48 - c219 / c220) ;
            const double c222 = c217 * c221;
            const double c223 = std::exp(c123);
            const double c224 = c11 * std::pow(c52, c158);
            const double c225 = 4. * Pi;
            const double c226 = -3. * c225;
            const double c227 = std::pow(c51, 2);
            const double c228 = c226 / c227;
            const double c229 = c224 * c228;
            const double c230 = 0.1 * c229;
            const double c231 = c62 * c230;
            const double c232 = std::pow(c59, -3);
            const double c233 = 3. * c55;
            const double c234 = ( c11 * std::pow(c56, c158) * c233)  / Pi;
            const double c235 = 2 * c57;
            const double c236 = c234 / c235;
            const double c237 = c45 * c236;
            const double c238 = 2. * ( c237 + c57 * c214) ;
            const double c239 = ( c58 + c1 * c238)  / 2.;
            const double c240 = -2 * c232 * c239;
            const double c241 = c61 * c240;
            const double c242 = 0.0667245506031492 * ( c231 + c54 * c241) ;
            const double c243 = 0.1778 * c229;
            const double c244 = c65 * c243;
            const double c245 = 0.3109069086965489e-1 * c222;
            const double c246 = 4. * ( c244 + c64 * c245) ;
            const double c247 = c246 * c63;
            const double c248 = std::pow(c66, 2);
            const double c249 = c67 - 1;
            const double c250 = c67 * std::pow(c1, c249);
            const double c251 = c61 * c250;
            const double c252 = 0.2612117298523359e-1 * c251;
            const double c253 =  - 58.880459747221543 * 2 * c70 * c252;
            const double c254 = c71 * c253;
            const double c255 = c116 * c254;
            const double c256 = c115 * c251;
            const double c257 = c113 * c229;
            const double c258 =  - ( 0.6141934409015852 * c187)  / c42;
            const double c259 = c8 * c258 + c72 * c157;
            const double c260 = std::pow(c5, 7);
            const double c261 = c198 + 8 * c260 * c152;
            const double c262 = c74 * c259 + c73 * c261;
            const double c263 = c229 / c77;
            const double c264 = 2 * c263;
            const double c265 = -0.0889 * c264;
            const double c266 = std::pow(c77, 2);
            const double c267 = -0.0285764 * c265 / c266;
            const double c268 = c75 * c267;
            const double c269 =  - ( c78 * c262 + c268) ;
            const double c270 = 0.0889 * c263 + 0.125541 * c229;
            const double c271 = 2 * c80 * c270;
            const double c272 = c271 * c79;
            const double c273 = std::pow(c81, 2);
            const double c274 = c272 / c273;
            const double c275 = 2 * c82;
            const double c276 = c228 / c275;
            const double c277 = c44 * std::pow(c52, c211);
            const double c278 = c277 * c228;
            const double c279 = 0.0337738 * ( 10.357 * c263 + 3.6231 * c229 + 0.88026 * c276 + 0.49671 * c278) ;
            const double c280 =  - c279;
            const double c281 = c280 / c89;
            const double c282 = 0.11125 * c229;
            const double c283 = -10.357 * c264;
            const double c284 = 0.0337738 * ( c283 / c266 + ( 2.64078 * c263)  / 2. + 0.99342 * c229) ;
            const double c285 = c87 * c282 + c86 * c284;
            const double c286 = 2 * c84 * c279;
            const double c287 = c90 * c286 + c89 * c281;
            const double c288 = c287 * c88;
            const double c289 = std::pow(c91, 2);
            const double c290 = 0.11125 * c281 / c90 - ( c285 / c91 - c288 / c289) ;
            const double c291 = c26 * c290;
            const double c292 = 0.0337738 * ( c291 + c92 * c187) ;
            const double c293 = 0.0621814 * ( 7.5957 * c263 + 3.5876 * c229 + 1.6382 * c276 + 0.49294 * c278) ;
            const double c294 =  - c293;
            const double c295 = c294 / c99;
            const double c296 = 0.2137 * c229;
            const double c297 = -7.5957 * c264;
            const double c298 = 0.0621814 * ( c297 / c266 + ( 4.9146 * c263)  / 2. + 0.98588 * c229) ;
            const double c299 = c97 * c296 + c96 * c298;
            const double c300 = 2 * c94 * c293;
            const double c301 = c100 * c300 + c99 * c295;
            const double c302 = c301 * c98;
            const double c303 = std::pow(c101, 2);
            const double c304 = 0.0621814 * ( 0.2137 * c295 / c100 - ( c299 / c101 - c302 / c303) ) ;
            const double c305 = 0.0310907 * ( 0.141189e2 * c263 + 6.1977 * c229 + 3.3662 * c276 + 0.62517 * c278) ;
            const double c306 =  - c305;
            const double c307 = c306 / c108;
            const double c308 = 0.20548 * c229;
            const double c309 = -0.141189e2 * c264;
            const double c310 = 0.0310907 * ( c309 / c266 + ( 10.0986 * c263)  / 2. + 1.25034 * c229) ;
            const double c311 = c106 * c308 + c105 * c310;
            const double c312 = 2 * c103 * c305;
            const double c313 = c109 * c312 + c108 * c307;
            const double c314 = c313 * c107;
            const double c315 = std::pow(c110, 2);
            const double c316 = c304 - 0.0310907 * ( 0.20548 * c307 / c109 - ( c311 / c110 - c314 / c315) ) ;
            const double c317 = c26 * c316;
            const double c318 = c317 + c111 * c187;
            const double c319 = c269 / c81 - c274 - ( ( c93 * c157 + c8 * c292)  / c29 - c304 + ( c112 * c198 + c35 * c318)  / c42) ;
            const double c320 = -0.0285764 * c262;
            const double c321 = c270 * c114;
            const double c322 = c321 / c81;
            const double c323 = -0.5269646920660948e-1 * ( 20 * ( c257 + c53 * c319)  - 0.045 * ( c320 / c80 - c322 - c209) ) ;
            const double c324 = 0.2612117298523359e-1 * ( c256 + c69 * c323) ;
            const double c325 = c255 + c71 * c324;
            const double c326 = c118 - 1;
            const double c327 = c118 * std::pow(c23, c326);
            const double c328 = c118 * std::pow(c25, c326);
            const double c329 = c327 * c183 + c328 * c186;
            const double c330 = 0.3109069086965489e-1 * ( c119 * c216 + c47 * c329) ;
            const double c331 = c120 * c222 + c50 * c330;
            const double c332 = c331 * c117;
            const double c333 = std::pow(c121, 2);
            const double c334 = 4 * ( c242 / c66 - c247 / c248 - ( c325 / c121 - c332 / c333) ) ;
            const double c335 = c122 + 1;
            const double c336 =  - c334 / c335 / 4.;
            const double c337 = c223 * c336;
            const double c338 =  - ( c124 * c222 + c50 * c337) ;
            const double c339 = c125 + 1;
            const double c340 = c338 / c339;
            const double c341 = c209 + 0.3109069086965489e-1 * ( c126 * c216 + c47 * c340) ;
            const double c342 = -8 * c61;
            const double c343 = std::pow(c128, 2);
            const double c344 =  - c342 / c343;
            const double c345 = c133 * c344;
            const double c346 = std::pow(c132, -2);
            const double c347 = c118 * std::pow(c1, c326);
            const double c348 = c119 * c347;
            const double c349 = -8 * c131;
            const double c350 = c349 / c343;
            const double c351 = ( 2.8712340001881921 * ( c348 + c130 * c329) )  / 2. + c350;
            const double c352 =  - c346 * c351;
            const double c353 = c345 + c129 * c352;
            const double c354 = 0.64 * c353;
            const double c355 =  - c353;
            const double c356 = c355 * c135;
            const double c357 = std::pow(c136, 2);
            const double c358 =  - ( c354 / c136 - c356 / c357) ;
            const double c359 = c137 * c358;
            const double c360 = horner(c134, -0.64, -0.8704, -4.6070568136463662, 12.2462410086988373, -9.5785511810298543, 3.1013068102331804, -0.3629421585450252);
            const double c361 = -1.5 * c355;
            const double c362 = c361 / c357;
            const double c363 = c138 * c362;
            const double c364 = (0 >= c134 ? c359 : (2.5 >= c134 ? c360 * c353 :  - 0.7 * c363));
            const double c365 = std::exp(c141);
            const double c366 = 0.0285764 * c270;
            const double c367 = -0.0285764 * c366;
            const double c368 = std::pow(c140, 2);
            const double c369 = c367 / c368;
            const double c370 = c365 * c369;
            const double c371 = std::exp(c144);
            const double c372 = 0.1337674177213004e-1 * c251;
            const double c373 = c143 + 1;
            const double c374 =  - c372 / c373 / 4.;
            const double c375 = c371 * c374;
            const double c376 =  - ( c145 * c370 + c142 * c375) ;
            const double c377 = c146 + 1;
            const double c378 = -0.0285764 * c270;
            const double c379 = 0.0285764 * c376 / c377 - c378 / c81;
            const double c380 = c75 * c379;
            const double c381 = c380 + c147 * c262 - c341;
            const double c382 = c341 + c148 * c364 + c139 * c381;
            const double c383 = -2 * rhoa;
            const double c384 = c383 / c151;
            const double c385 = 2 * rhoa;
            const double c386 = c385 / c151;
            const double c387 = c3 * c384 + c2 * c386;
            const double c388 = 2 * c5 * c384;
            const double c389 = c7 * c387 + c4 * c388;
            const double c390 = -1.9999999999999998 * rhoa;
            const double c391 = c390 / c151;
            const double c392 = 1.9999999999999998 * rhoa;
            const double c393 = c392 / c151;
            const double c394 = c181 * c391 + c184 * c393;
            const double c395 = 0.0337738 * ( c179 + c22 * c394) ;
            const double c396 = 4 * c197 * c384;
            const double c397 = c207 + c40 * c394;
            const double c398 = ( c27 * c389 + c8 * c395)  / c29 - c196 + ( c41 * c396 + c35 * c397)  / c42;
            const double c399 = c212 * c391 + c213 * c393;
            const double c400 = c399 / 2.;
            const double c401 = 3 * c210 * c400;
            const double c402 = 0.3109069086965489e-1 * c401;
            const double c403 = c402 * c43;
            const double c404 =  - ( c398 / c48 - c403 / c220) ;
            const double c405 = c217 * c404;
            const double c406 = 2. * ( c237 + c57 * c399) ;
            const double c407 = ( c58 + c1 * c406)  / 2.;
            const double c408 = -2 * c232 * c407;
            const double c409 = c61 * c408;
            const double c410 = 0.0667245506031492 * ( c231 + c54 * c409) ;
            const double c411 = 0.3109069086965489e-1 * c405;
            const double c412 = 4. * ( c244 + c64 * c411) ;
            const double c413 = c412 * c63;
            const double c414 =  - ( 0.6141934409015852 * c394)  / c42;
            const double c415 = c8 * c414 + c72 * c389;
            const double c416 = c396 + 8 * c260 * c384;
            const double c417 = c74 * c415 + c73 * c416;
            const double c418 =  - ( c78 * c417 + c268) ;
            const double c419 = 0.0337738 * ( c291 + c92 * c394) ;
            const double c420 = c317 + c111 * c394;
            const double c421 = c418 / c81 - c274 - ( ( c93 * c389 + c8 * c419)  / c29 - c304 + ( c112 * c396 + c35 * c420)  / c42) ;
            const double c422 = -0.0285764 * c417;
            const double c423 = -0.5269646920660948e-1 * ( 20 * ( c257 + c53 * c421)  - 0.045 * ( c422 / c80 - c322 - c398) ) ;
            const double c424 = 0.2612117298523359e-1 * ( c256 + c69 * c423) ;
            const double c425 = c255 + c71 * c424;
            const double c426 = c327 * c391 + c328 * c393;
            const double c427 = 0.3109069086965489e-1 * ( c119 * c401 + c47 * c426) ;
            const double c428 = c120 * c405 + c50 * c427;
            const double c429 = c428 * c117;
            const double c430 = 4 * ( c410 / c66 - c413 / c248 - ( c425 / c121 - c429 / c333) ) ;
            const double c431 =  - c430 / c335 / 4.;
            const double c432 = c223 * c431;
            const double c433 =  - ( c124 * c405 + c50 * c432) ;
            const double c434 = c433 / c339;
            const double c435 = c398 + 0.3109069086965489e-1 * ( c126 * c401 + c47 * c434) ;
            const double c436 = ( 2.8712340001881921 * ( c348 + c130 * c426) )  / 2. + c350;
            const double c437 =  - c346 * c436;
            const double c438 = c345 + c129 * c437;
            const double c439 = 0.64 * c438;
            const double c440 =  - c438;
            const double c441 = c440 * c135;
            const double c442 =  - ( c439 / c136 - c441 / c357) ;
            const double c443 = c137 * c442;
            const double c444 = -1.5 * c440;
            const double c445 = c444 / c357;
            const double c446 = c138 * c445;
            const double c447 = (0 >= c134 ? c443 : (2.5 >= c134 ? c360 * c438 :  - 0.7 * c446));
            const double c448 = c380 + c147 * c417 - c435;
            const double c449 = c435 + c148 * c447 + c139 * c448;
            const double c450 = 0.0667245506031492 * c54 * c60;
            const double c451 = 0.2612117298523359e-1 * c68;
            const double c452 =  - 58.880459747221543 * 2 * c70 * c451;
            const double c453 = c71 * c452;
            const double c454 = 0.2612117298523359e-1 * c115 * c68;
            const double c455 = c116 * c453 + c71 * c454;
            const double c456 = 4 * ( c450 / c66 - c455 / c121) ;
            const double c457 =  - c456 / c335 / 4.;
            const double c458 = c223 * c457;
            const double c459 =  - c50 * c458;
            const double c460 = c459 / c339;
            const double c461 = 0.3109069086965489e-1 * c47 * c460;
            const double c462 =  - 1 / c128;
            const double c463 = 0.001 / c128;
            const double c464 =  - c346 * c463;
            const double c465 = c133 * c462 + c129 * c464;
            const double c466 = 0.64 * c465;
            const double c467 =  - c465;
            const double c468 = c467 * c135;
            const double c469 =  - ( c466 / c136 - c468 / c357) ;
            const double c470 = c137 * c469;
            const double c471 = -1.5 * c467;
            const double c472 = c471 / c357;
            const double c473 = c138 * c472;
            const double c474 = (0 >= c134 ? c470 : (2.5 >= c134 ? c360 * c465 :  - 0.7 * c473));
            const double c475 = 0.1337674177213004e-1 * c68;
            const double c476 =  - c475 / c373 / 4.;
            const double c477 = c371 * c476;
            const double c478 =  - c142 * c477;
            const double c479 = 0.0285764 * c478 / c377;
            const double c480 = c75 * c479 - c461;
            const double c481 = c461 + c148 * c474 + c139 * c480;
            const double c482 = c1 * c481;
            const double c483 = 2 * c60;
            const double c484 = 0.0667245506031492 * c54 * c483;
            const double c485 = 2 * c68;
            const double c486 = 0.2612117298523359e-1 * c485;
            const double c487 =  - 58.880459747221543 * 2 * c70 * c486;
            const double c488 = c71 * c487;
            const double c489 = 0.2612117298523359e-1 * c115 * c485;
            const double c490 = c116 * c488 + c71 * c489;
            const double c491 = 4 * ( c484 / c66 - c490 / c121) ;
            const double c492 =  - c491 / c335 / 4.;
            const double c493 = c223 * c492;
            const double c494 =  - c50 * c493;
            const double c495 = c494 / c339;
            const double c496 = 0.3109069086965489e-1 * c47 * c495;
            const double c497 =  - 2 / c128;
            const double c498 = 0.002 / c128;
            const double c499 =  - c346 * c498;
            const double c500 = c133 * c497 + c129 * c499;
            const double c501 = 0.64 * c500;
            const double c502 =  - c500;
            const double c503 = c502 * c135;
            const double c504 =  - ( c501 / c136 - c503 / c357) ;
            const double c505 = c137 * c504;
            const double c506 = -1.5 * c502;
            const double c507 = c506 / c357;
            const double c508 = c138 * c507;
            const double c509 = (0 >= c134 ? c505 : (2.5 >= c134 ? c360 * c500 :  - 0.7 * c508));
            const double c510 = 0.1337674177213004e-1 * c485;
            const double c511 =  - c510 / c373 / 4.;
            const double c512 = c371 * c511;
            const double c513 =  - c142 * c512;
            const double c514 = 0.0285764 * c513 / c377;
            const double c515 = c75 * c514 - c496;
            const double c516 = c496 + c148 * c509 + c139 * c515;
            const double c517 = 0.64 * c133;
            const double c518 =  - c133;
            const double c519 = c518 * c135;
            const double c520 =  - ( c517 / c136 - c519 / c357) ;
            const double c521 = c137 * c520;
            const double c522 = -1.5 * c518;
            const double c523 = c522 / c357;
            const double c524 = c138 * c523;
            const double c525 = (0 >= c134 ? c521 : (2.5 >= c134 ? c360 * c133 :  - 0.7 * c524));
            const double c526 = c148 * c525;
            const double c527 = c1 * c526;
            if (rhoa >= eps)
                result.de_dra = c149 + c1 * c382;
            if (rhob >= eps)
                result.de_drb = c149 + c1 * c449;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c482;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c516;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c482;
            if (tau_a)
                result.de_dta = c527;
            if (tau_b)
                result.de_dtb = c527;


            if (n < 2)
                return result;

            // Second derivatives

            const double c528 = 2 * c1;
            const double c529 = c528 * c150;
            const double c530 = std::pow(c151, 2);
            const double c531 = (  - c529)  / c530;
            const double c532 = c528 * c153;
            const double c533 = c155 * c156 + c7 * ( c152 * c154 + c3 * c531 + c154 * c152 + c2 * (  - c532)  / c530)  + c156 * c155 + c4 * 2 * ( std::pow(c152, 2) + c5 * c531) ;
            const double c534 = c158 - 1;
            const double c535 = c162 * c11 * c158 * std::pow(c10, c534) * c162 + c159 * (  - 2 * c9 * Pi * c160)  / std::pow(c161, 2);
            const double c536 = c535 / 4.;
            const double c537 = c536 / c166 - ( 2 * c167 * c165)  / std::pow(c166, 2);
            const double c538 = c165 * c16 * c168 * std::pow(c14, c168 - 1) * c165 + c169 * c536;
            const double c539 = 2 * ( std::pow(c165, 2) + c14 * c536) ;
            const double c540 = c26 * ( c164 * c177 + c21 * ( 0.11125 * c535)  / 4. + c177 * c164 + c13 * ( ( (  - 0.0337738 * ( 10.357 * c537 + ( 3.6231 * c535)  / 4. + 0.88026 * c538 + 0.49671 * c539) )  / c174 - ( 2 * c19 * c172 * c173)  / std::pow(c174, 2))  / c176 - std::pow(c175, 2) / std::pow(c176, 2)) ) ;
            const double c541 = c187 * c178;
            const double c542 = c180 - 1;
            const double c543 = c180 * std::pow(c23, c542);
            const double c544 = c528 * c182;
            const double c545 = (  - c544)  / c530;
            const double c546 = c180 * std::pow(c25, c542);
            const double c547 = c528 * c185;
            const double c548 = (  - c547)  / c530;
            const double c549 = c183 * c24 * c543 * c183 + c181 * c545 + c186 * c24 * c546 * c186 + c184 * c548;
            const double c550 = 0.0621814 * ( c189 * c195 + c33 * ( 0.2137 * c535)  / 4. + c195 * c189 + c30 * ( ( (  - 0.0621814 * ( 7.5957 * c537 + ( 3.5876 * c535)  / 4. + 1.6382 * c538 + 0.49294 * c539) )  / c192 - ( 2 * c31 * c190 * c191)  / std::pow(c192, 2))  / c194 - std::pow(c193, 2) / std::pow(c194, 2)) ) ;
            const double c551 = 4 * ( c152 * 3 * c6 * c152 + c197 * c531) ;
            const double c552 = c26 * ( c550 - 0.0310907 * ( c199 * c205 + c39 * ( 0.20548 * c535)  / 4. + c205 * c199 + c36 * ( ( (  - 0.0310907 * ( 0.141189e2 * c537 + ( 6.1977 * c535)  / 4. + 3.3662 * c538 + 0.62517 * c539) )  / c202 - ( 2 * c37 * c200 * c201)  / std::pow(c202, 2))  / c204 - std::pow(c203, 2) / std::pow(c204, 2)) ) ) ;
            const double c553 = c187 * c206;
            const double c554 = ( c157 * c188 + c27 * c533 + c188 * c157 + c8 * 0.0337738 * ( c178 * c187 + c540 + c541 + c22 * c549) )  / c29 - c550 + ( c198 * c208 + c41 * c551 + c208 * c198 + c35 * ( c206 * c187 + c552 + c553 + c40 * c549) )  / c42;
            const double c555 = c211 - 1;
            const double c556 = c211 * std::pow(c23, c555);
            const double c557 = c211 * std::pow(c25, c555);
            const double c558 = c183 * c44 * c556 * c183 + c212 * c545 + c186 * c44 * c557 * c186 + c213 * c548;
            const double c559 = 3 * ( c215 * 2 * c46 * c215 + c210 * c558 / 2.) ;
            const double c560 = c218 * c209;
            const double c561 = std::pow(c220, 2);
            const double c562 = c221 * c222 + c217 * (  - ( c554 / c48 - c560 / c220 - ( ( c43 * 0.3109069086965489e-1 * c559 + c560)  / c220 - ( 2 * c48 * c218 * c219)  / c561) ) ) ;
            const double c563 = (  - 2 * c51 * c225 * c226)  / std::pow(c227, 2);
            const double c564 = c228 * c11 * c158 * std::pow(c52, c534) * c228 + c224 * c563;
            const double c565 = c62 * 0.1 * c564;
            const double c566 = c241 * c230;
            const double c567 = std::pow(c59, -4);
            const double c568 = c45 * ( ( c233 * c11 * c158 * std::pow(c56, c534) * c233)  / Pi / c235 - ( 2 * c236 * c234)  / std::pow(c235, 2)) ;
            const double c569 = c214 * c236;
            const double c570 = c246 * c242;
            const double c571 = c65 * 0.1778 * c564;
            const double c572 = c245 * c243;
            const double c573 = std::pow(c248, 2);
            const double c574 = c61 * c67 * c249 * std::pow(c1, c249 - 1);
            const double c575 = c116 * ( c253 * c254 + c71 * (  - 58.880459747221543 * 2 * ( std::pow(c252, 2) + c70 * 0.2612117298523359e-1 * c574) ) ) ;
            const double c576 = c324 * c254;
            const double c577 = c115 * c574;
            const double c578 = c323 * c251;
            const double c579 = c113 * c564;
            const double c580 = c319 * c229;
            const double c581 = c262 * c267;
            const double c582 = std::pow(c5, 6);
            const double c583 = c259 * c261 + c74 * ( c258 * c157 + c8 * (  - ( 0.6141934409015852 * c549)  / c42)  + c157 * c258 + c72 * c533)  + c261 * c259 + c73 * ( c551 + 8 * ( c152 * 7 * c582 * c152 + c260 * c531) ) ;
            const double c584 = c564 / c77 - ( c264 * c229)  / c266;
            const double c585 = 2 * c584;
            const double c586 = 2 * c77 * c264;
            const double c587 = std::pow(c266, 2);
            const double c588 = c75 * -0.0285764 * ( ( -0.0889 * c585)  / c266 - ( c586 * c265)  / c587) ;
            const double c589 = c271 * c269;
            const double c590 = c589 / c273;
            const double c591 = 0.0889 * c584 + 0.125541 * c564;
            const double c592 = c79 * 2 * ( std::pow(c270, 2) + c80 * c591) ;
            const double c593 = ( 2 * c81 * c271 * c272)  / std::pow(c273, 2);
            const double c594 = c563 / c275 - ( 2 * c276 * c228)  / std::pow(c275, 2);
            const double c595 = c228 * c44 * c211 * std::pow(c52, c555) * c228 + c277 * c563;
            const double c596 = 0.0337738 * ( 10.357 * c584 + 3.6231 * c564 + 0.88026 * c594 + 0.49671 * c595) ;
            const double c597 = (  - c596)  / c89 - ( c286 * c280)  / std::pow(c89, 2);
            const double c598 = c287 * c285;
            const double c599 = c26 * ( 0.11125 * ( c597 / c90 - std::pow(c281, 2) / std::pow(c90, 2))  - ( ( c282 * c284 + c87 * 0.11125 * c564 + c284 * c282 + c86 * 0.0337738 * ( ( -10.357 * c585)  / c266 - ( c586 * c283)  / c587 + ( 2.64078 * c584)  / 2. + 0.99342 * c564) )  / c91 - c598 / c289 - ( ( c88 * ( c286 * c281 + c90 * 2 * ( std::pow(c279, 2) + c84 * c596)  + c281 * c286 + c89 * c597)  + c598)  / c289 - ( 2 * c91 * c287 * c288)  / std::pow(c289, 2)) ) ) ;
            const double c600 = c187 * c290;
            const double c601 = 0.0621814 * ( 7.5957 * c584 + 3.5876 * c564 + 1.6382 * c594 + 0.49294 * c595) ;
            const double c602 = (  - c601)  / c99 - ( c300 * c294)  / std::pow(c99, 2);
            const double c603 = c301 * c299;
            const double c604 = 0.0621814 * ( 0.2137 * ( c602 / c100 - std::pow(c295, 2) / std::pow(c100, 2))  - ( ( c296 * c298 + c97 * 0.2137 * c564 + c298 * c296 + c96 * 0.0621814 * ( ( -7.5957 * c585)  / c266 - ( c586 * c297)  / c587 + ( 4.9146 * c584)  / 2. + 0.98588 * c564) )  / c101 - c603 / c303 - ( ( c98 * ( c300 * c295 + c100 * 2 * ( std::pow(c293, 2) + c94 * c601)  + c295 * c300 + c99 * c602)  + c603)  / c303 - ( 2 * c101 * c301 * c302)  / std::pow(c303, 2)) ) ) ;
            const double c605 = 0.0310907 * ( 0.141189e2 * c584 + 6.1977 * c564 + 3.3662 * c594 + 0.62517 * c595) ;
            const double c606 = (  - c605)  / c108 - ( c312 * c306)  / std::pow(c108, 2);
            const double c607 = c313 * c311;
            const double c608 = c26 * ( c604 - 0.0310907 * ( 0.20548 * ( c606 / c109 - std::pow(c307, 2) / std::pow(c109, 2))  - ( ( c308 * c310 + c106 * 0.20548 * c564 + c310 * c308 + c105 * 0.0310907 * ( ( -0.141189e2 * c585)  / c266 - ( c586 * c309)  / c587 + ( 10.0986 * c584)  / 2. + 1.25034 * c564) )  / c110 - c607 / c315 - ( ( c107 * ( c312 * c307 + c109 * 2 * ( std::pow(c305, 2) + c103 * c605)  + c307 * c312 + c108 * c606)  + c607)  / c315 - ( 2 * c110 * c313 * c314)  / std::pow(c315, 2)) ) ) ) ;
            const double c609 = c187 * c316;
            const double c610 = c270 * c320;
            const double c611 = c610 / c81;
            const double c612 = c114 * c591;
            const double c613 = ( c271 * c321)  / c273;
            const double c614 = c331 * c325;
            const double c615 = c326 - 1;
            const double c616 = c326 * std::pow(c23, c615);
            const double c617 = c326 * std::pow(c25, c615);
            const double c618 = c183 * c118 * c616 * c183 + c327 * c545 + c186 * c118 * c617 * c186 + c328 * c548;
            const double c619 = std::pow(c333, 2);
            const double c620 = std::pow(c335, 2);
            const double c621 = std::pow(c339, 2);
            const double c622 = c554 + 0.3109069086965489e-1 * ( c216 * c340 + c126 * c559 + c340 * c216 + c47 * ( (  - ( c222 * c337 + c124 * c562 + c337 * c222 + c50 * ( c336 * c337 + c223 * (  - ( ( 4 * ( ( 0.0667245506031492 * ( c230 * c241 + c565 + c566 + c54 * c61 * -2 * ( c239 * -3 * c567 * c239 + c232 * ( c238 + c238 + c1 * 2. * ( c236 * c214 + c568 + c569 + c57 * c558) )  / 2.) ) )  / c66 - c570 / c248 - ( ( c63 * 4. * ( c243 * c245 + c571 + c572 + c64 * 0.3109069086965489e-1 * c562)  + c570)  / c248 - ( 2 * c66 * c246 * c247)  / c573)  - ( ( c254 * c324 + c575 + c576 + c71 * 0.2612117298523359e-1 * ( c251 * c323 + c577 + c578 + c69 * -0.5269646920660948e-1 * ( 20 * ( c229 * c319 + c579 + c580 + c53 * ( (  - ( c581 + c78 * c583 + c267 * c262 + c588) )  / c81 - c590 - ( ( c592 + c589)  / c273 - c593)  - ( ( c157 * c292 + c93 * c533 + c292 * c157 + c8 * 0.0337738 * ( c290 * c187 + c599 + c600 + c92 * c549) )  / c29 - c604 + ( c198 * c318 + c112 * c551 + c318 * c198 + c35 * ( c316 * c187 + c608 + c609 + c111 * c549) )  / c42) ) )  - 0.045 * ( ( -0.0285764 * c583)  / c80 - c611 - ( ( c612 + c610)  / c81 - c613)  - c554) ) ) )  / c121 - c614 / c333 - ( ( c117 * ( c222 * c330 + c120 * c562 + c330 * c222 + c50 * 0.3109069086965489e-1 * ( c216 * c329 + c119 * c559 + c329 * c216 + c47 * c618) )  + c614)  / c333 - ( 2 * c121 * c331 * c332)  / c619) ) ) )  / c335 - std::pow(c334, 2) / c620)  / 4.) ) ) )  / c339 - std::pow(c338, 2) / c621) ) ;
            const double c623 = 16 * c128;
            const double c624 = std::pow(c343, 2);
            const double c625 = c133 * (  - (  - c623 * c342)  / c624) ;
            const double c626 = c352 * c344;
            const double c627 = std::pow(c132, -3);
            const double c628 = c119 * c118 * c326 * std::pow(c1, c615);
            const double c629 = c329 * c347;
            const double c630 = (  - c623 * c349)  / c624;
            const double c631 = c344 * c352 + c625 + c626 + c129 * (  - ( c351 * -2 * c627 * c351 + c346 * ( ( 2.8712340001881921 * ( c347 * c329 + c628 + c629 + c130 * c618) )  / 2. + c630) ) ) ;
            const double c632 = c355 * c354;
            const double c633 =  - c631;
            const double c634 = 2 * c136 * c355;
            const double c635 = std::pow(c357, 2);
            const double c636 = horner(c134, -0.8704, -9.2141136272927325, 36.738723026096512, -38.3142047241194173, 15.5065340511659023, -2.1776529512701517);
            const double c637 = std::pow(c373, 2);
            const double c638 = std::pow(c377, 2);
            const double c639 = c75 * ( 0.0285764 * ( (  - ( c370 * c375 + c145 * ( c369 * c370 + c365 * ( ( -0.0285764 * 0.0285764 * c591)  / c368 - ( 2 * c140 * c366 * c367)  / std::pow(c368, 2)) )  + c375 * c370 + c142 * ( c374 * c375 + c371 * (  - ( ( 0.1337674177213004e-1 * c574)  / c373 - std::pow(c372, 2) / c637)  / 4.) ) ) )  / c377 - std::pow(c376, 2) / c638)  - ( ( -0.0285764 * c591)  / c81 - ( c271 * c378)  / c273) ) ;
            const double c640 = c262 * c379;
            const double c641 = 2 / c151;
            const double c642 = c641 - c529 / c530;
            const double c643 = c155 * c388 + c7 * ( c152 * c386 + c3 * c642 + c154 * c384 + c2 * (  - ( c641 + c532 / c530) ) )  + c156 * c387 + c4 * 2 * ( c152 * c384 + c5 * c642) ;
            const double c644 = c178 * c394 + c540;
            const double c645 = c24 * c543 * c391;
            const double c646 = 1.9999999999999998 / c151;
            const double c647 = c646 - c544 / c530;
            const double c648 = c24 * c546 * c393;
            const double c649 =  - ( c646 + c547 / c530) ;
            const double c650 = c183 * c645 + c181 * c647 + c186 * c648 + c184 * c649;
            const double c651 = 3 * c6 * c384;
            const double c652 = 4 * ( c152 * c651 + c197 * c642) ;
            const double c653 = c206 * c394 + c552;
            const double c654 = ( c157 * c395 + c27 * c643 + c188 * c389 + c8 * 0.0337738 * ( c644 + c541 + c22 * c650) )  / c29 - c550 + ( c198 * c397 + c41 * c652 + c208 * c396 + c35 * ( c653 + c553 + c40 * c650) )  / c42;
            const double c655 = 2 * c46 * c400;
            const double c656 = c44 * c556 * c391;
            const double c657 = c44 * c557 * c393;
            const double c658 = c183 * c656 + c212 * c647 + c186 * c657 + c213 * c649;
            const double c659 = 3 * ( c215 * c655 + c210 * c658 / 2.) ;
            const double c660 = 2 * c48 * c402;
            const double c661 = c221 * c405 + c217 * (  - ( c654 / c48 - ( c402 * c209)  / c220 - ( ( c43 * 0.3109069086965489e-1 * c659 + c218 * c398)  / c220 - ( c660 * c219)  / c561) ) ) ;
            const double c662 = c230 * c409 + c565;
            const double c663 = -3 * c567 * c407;
            const double c664 = c236 * c399 + c568;
            const double c665 = c243 * c411 + c571;
            const double c666 = 2 * c66 * c412;
            const double c667 = c254 * c424 + c575;
            const double c668 = c251 * c423 + c577;
            const double c669 = c229 * c421 + c579;
            const double c670 = 7 * c582 * c384;
            const double c671 = c259 * c416 + c74 * ( c258 * c389 + c8 * (  - ( 0.6141934409015852 * c650)  / c42)  + c157 * c414 + c72 * c643)  + c261 * c415 + c73 * ( c652 + 8 * ( c152 * c670 + c260 * c642) ) ;
            const double c672 = c267 * c417 + c588;
            const double c673 = c271 * c418;
            const double c674 = ( c592 + c673)  / c273 - c593;
            const double c675 = c290 * c394 + c599;
            const double c676 = c316 * c394 + c608;
            const double c677 = c270 * c422;
            const double c678 = ( c612 + c677)  / c81 - c613;
            const double c679 = c118 * c616 * c391;
            const double c680 = c118 * c617 * c393;
            const double c681 = c183 * c679 + c327 * c647 + c186 * c680 + c328 * c649;
            const double c682 = 2 * c121 * c428;
            const double c683 = c654 + 0.3109069086965489e-1 * ( c216 * c434 + c126 * c659 + c340 * c401 + c47 * ( (  - ( c222 * c432 + c124 * c661 + c337 * c405 + c50 * ( c336 * c432 + c223 * (  - ( ( 4 * ( ( 0.0667245506031492 * ( c662 + c566 + c54 * c61 * -2 * ( c239 * c663 + c232 * ( c406 + c238 + c1 * 2. * ( c664 + c569 + c57 * c658) )  / 2.) ) )  / c66 - ( c412 * c242)  / c248 - ( ( c63 * 4. * ( c665 + c572 + c64 * 0.3109069086965489e-1 * c661)  + c246 * c410)  / c248 - ( c666 * c247)  / c573)  - ( ( c667 + c576 + c71 * 0.2612117298523359e-1 * ( c668 + c578 + c69 * -0.5269646920660948e-1 * ( 20 * ( c669 + c580 + c53 * ( (  - ( c581 + c78 * c671 + c672) )  / c81 - c590 - c674 - ( ( c157 * c419 + c93 * c643 + c292 * c389 + c8 * 0.0337738 * ( c675 + c600 + c92 * c650) )  / c29 - c604 + ( c198 * c420 + c112 * c652 + c318 * c396 + c35 * ( c676 + c609 + c111 * c650) )  / c42) ) )  - 0.045 * ( ( -0.0285764 * c671)  / c80 - c611 - c678 - c654) ) ) )  / c121 - ( c428 * c325)  / c333 - ( ( c117 * ( c222 * c427 + c120 * c661 + c330 * c405 + c50 * 0.3109069086965489e-1 * ( c216 * c426 + c119 * c659 + c329 * c401 + c47 * c681) )  + c331 * c425)  / c333 - ( c682 * c332)  / c619) ) ) )  / c335 - ( c430 * c334)  / c620)  / 4.) ) ) )  / c339 - ( c433 * c338)  / c621) ) ;
            const double c684 = c344 * c437 + c625;
            const double c685 = -2 * c627 * c436;
            const double c686 = c347 * c426 + c628;
            const double c687 = c684 + c626 + c129 * (  - ( c351 * c685 + c346 * ( ( 2.8712340001881921 * ( c686 + c629 + c130 * c681) )  / 2. + c630) ) ) ;
            const double c688 =  - c687;
            const double c689 = 2 * c136 * c440;
            const double c690 = c636 * c438;
            const double c691 = c379 * c417 + c639;
            const double c692 = c230 * c60;
            const double c693 = c254 * c454 + c116 * ( c253 * c453 + c71 * (  - 58.880459747221543 * 2 * ( c252 * c451 + c70 * 0.2612117298523359e-1 * c250) ) ) ;
            const double c694 = c115 * c250;
            const double c695 = 0.3109069086965489e-1 * ( c216 * c460 + c47 * ( (  - ( c222 * c458 + c50 * ( c336 * c458 + c223 * (  - ( ( 4 * ( ( 0.0667245506031492 * ( c692 + c54 * c240) )  / c66 - ( c246 * c450)  / c248 - ( ( c693 + c324 * c453 + c71 * 0.2612117298523359e-1 * ( c694 + c323 * c68) )  / c121 - ( c331 * c455)  / c333) ) )  / c335 - ( c456 * c334)  / c620)  / 4.) ) ) )  / c339 - ( c459 * c338)  / c621) ) ;
            const double c696 = c344 * c464 + c133 * (  - -8 / c343) ;
            const double c697 = -2 * c627 * c463;
            const double c698 = c346 * -0.008 / c343;
            const double c699 = c696 + c352 * c462 + c129 * (  - ( c351 * c697 + c698) ) ;
            const double c700 =  - c699;
            const double c701 = 2 * c136 * c467;
            const double c702 = c636 * c465;
            const double c703 = c75 * 0.0285764 * ( (  - ( c370 * c477 + c142 * ( c374 * c477 + c371 * (  - ( ( 0.1337674177213004e-1 * c250)  / c373 - ( c475 * c372)  / c637)  / 4.) ) ) )  / c377 - ( c478 * c376)  / c638) ;
            const double c704 = c481 + c1 * ( c695 + c364 * c480 + c148 * (0 >= c134 ? c358 * c470 + c137 * (  - ( ( 0.64 * c699)  / c136 - ( c467 * c354)  / c357 - ( ( c135 * c700 + c355 * c466)  / c357 - ( c701 * c356)  / c635) ) )  : (2.5 >= c134 ? c353 * c702 + c360 * c699 :  - 0.7 * ( c362 * c473 + c138 * ( ( -1.5 * c700)  / c357 - ( c701 * c361)  / c635) ) )) + c381 * c474 + c139 * ( c703 + c262 * c479 - c695) ) ;
            const double c705 = c230 * c483;
            const double c706 = 2 * c250;
            const double c707 = c254 * c489 + c116 * ( c253 * c488 + c71 * (  - 58.880459747221543 * 2 * ( c252 * c486 + c70 * 0.2612117298523359e-1 * c706) ) ) ;
            const double c708 = c115 * c706;
            const double c709 = 0.3109069086965489e-1 * ( c216 * c495 + c47 * ( (  - ( c222 * c493 + c50 * ( c336 * c493 + c223 * (  - ( ( 4 * ( ( 0.0667245506031492 * ( c705 + c54 * 2 * c240) )  / c66 - ( c246 * c484)  / c248 - ( ( c707 + c324 * c488 + c71 * 0.2612117298523359e-1 * ( c708 + c323 * c485) )  / c121 - ( c331 * c490)  / c333) ) )  / c335 - ( c491 * c334)  / c620)  / 4.) ) ) )  / c339 - ( c494 * c338)  / c621) ) ;
            const double c710 = c344 * c499 + c133 * (  - -16 / c343) ;
            const double c711 = -2 * c627 * c498;
            const double c712 = c346 * -0.016 / c343;
            const double c713 = c710 + c352 * c497 + c129 * (  - ( c351 * c711 + c712) ) ;
            const double c714 =  - c713;
            const double c715 = 2 * c136 * c502;
            const double c716 = c636 * c500;
            const double c717 = c75 * 0.0285764 * ( (  - ( c370 * c512 + c142 * ( c374 * c512 + c371 * (  - ( ( 0.1337674177213004e-1 * c706)  / c373 - ( c510 * c372)  / c637)  / 4.) ) ) )  / c377 - ( c513 * c376)  / c638) ;
            const double c718 =  - c352;
            const double c719 = 2 * c136 * c518;
            const double c720 = c636 * c133;
            const double c721 = c526 + c1 * ( c148 * (0 >= c134 ? c358 * c521 + c137 * (  - ( ( 0.64 * c352)  / c136 - ( c518 * c354)  / c357 - ( ( c135 * c718 + c355 * c517)  / c357 - ( c719 * c356)  / c635) ) )  : (2.5 >= c134 ? c353 * c720 + c360 * c352 :  - 0.7 * ( c362 * c524 + c138 * ( ( -1.5 * c718)  / c357 - ( c719 * c361)  / c635) ) )) + c381 * c525) ;
            const double c722 = (  - c528 * c383)  / c530;
            const double c723 = c387 * c388 + c7 * ( c384 * c386 + c3 * c722 + c386 * c384 + c2 * (  - c528 * c385)  / c530)  + c388 * c387 + c4 * 2 * ( std::pow(c384, 2) + c5 * c722) ;
            const double c724 = (  - c528 * c390)  / c530;
            const double c725 = (  - c528 * c392)  / c530;
            const double c726 = c391 * c645 + c181 * c724 + c393 * c648 + c184 * c725;
            const double c727 = 4 * ( c384 * c651 + c197 * c722) ;
            const double c728 = ( c389 * c395 + c27 * c723 + c395 * c389 + c8 * 0.0337738 * ( c644 + c394 * c178 + c22 * c726) )  / c29 - c550 + ( c396 * c397 + c41 * c727 + c397 * c396 + c35 * ( c653 + c394 * c206 + c40 * c726) )  / c42;
            const double c729 = c391 * c656 + c212 * c724 + c393 * c657 + c213 * c725;
            const double c730 = 3 * ( c400 * c655 + c210 * c729 / 2.) ;
            const double c731 = c402 * c398;
            const double c732 = c404 * c405 + c217 * (  - ( c728 / c48 - c731 / c220 - ( ( c43 * 0.3109069086965489e-1 * c730 + c731)  / c220 - ( c660 * c403)  / c561) ) ) ;
            const double c733 = c412 * c410;
            const double c734 = c415 * c416 + c74 * ( c414 * c389 + c8 * (  - ( 0.6141934409015852 * c726)  / c42)  + c389 * c414 + c72 * c723)  + c416 * c415 + c73 * ( c727 + 8 * ( c384 * c670 + c260 * c722) ) ;
            const double c735 = c428 * c425;
            const double c736 = c391 * c679 + c327 * c724 + c393 * c680 + c328 * c725;
            const double c737 = c728 + 0.3109069086965489e-1 * ( c401 * c434 + c126 * c730 + c434 * c401 + c47 * ( (  - ( c405 * c432 + c124 * c732 + c432 * c405 + c50 * ( c431 * c432 + c223 * (  - ( ( 4 * ( ( 0.0667245506031492 * ( c662 + c409 * c230 + c54 * c61 * -2 * ( c407 * c663 + c232 * ( c406 + c406 + c1 * 2. * ( c664 + c399 * c236 + c57 * c729) )  / 2.) ) )  / c66 - c733 / c248 - ( ( c63 * 4. * ( c665 + c411 * c243 + c64 * 0.3109069086965489e-1 * c732)  + c733)  / c248 - ( c666 * c413)  / c573)  - ( ( c667 + c424 * c254 + c71 * 0.2612117298523359e-1 * ( c668 + c423 * c251 + c69 * -0.5269646920660948e-1 * ( 20 * ( c669 + c421 * c229 + c53 * ( (  - ( c417 * c267 + c78 * c734 + c672) )  / c81 - c673 / c273 - c674 - ( ( c389 * c419 + c93 * c723 + c419 * c389 + c8 * 0.0337738 * ( c675 + c394 * c290 + c92 * c726) )  / c29 - c604 + ( c396 * c420 + c112 * c727 + c420 * c396 + c35 * ( c676 + c394 * c316 + c111 * c726) )  / c42) ) )  - 0.045 * ( ( -0.0285764 * c734)  / c80 - c677 / c81 - c678 - c728) ) ) )  / c121 - c735 / c333 - ( ( c117 * ( c405 * c427 + c120 * c732 + c427 * c405 + c50 * 0.3109069086965489e-1 * ( c401 * c426 + c119 * c730 + c426 * c401 + c47 * c736) )  + c735)  / c333 - ( c682 * c429)  / c619) ) ) )  / c335 - std::pow(c430, 2) / c620)  / 4.) ) ) )  / c339 - std::pow(c433, 2) / c621) ) ;
            const double c738 = c684 + c437 * c344 + c129 * (  - ( c436 * c685 + c346 * ( ( 2.8712340001881921 * ( c686 + c426 * c347 + c130 * c736) )  / 2. + c630) ) ) ;
            const double c739 = c440 * c439;
            const double c740 =  - c738;
            const double c741 = 0.3109069086965489e-1 * ( c401 * c460 + c47 * ( (  - ( c405 * c458 + c50 * ( c431 * c458 + c223 * (  - ( ( 4 * ( ( 0.0667245506031492 * ( c692 + c54 * c408) )  / c66 - ( c412 * c450)  / c248 - ( ( c693 + c424 * c453 + c71 * 0.2612117298523359e-1 * ( c694 + c423 * c68) )  / c121 - ( c428 * c455)  / c333) ) )  / c335 - ( c456 * c430)  / c620)  / 4.) ) ) )  / c339 - ( c459 * c433)  / c621) ) ;
            const double c742 = c696 + c437 * c462 + c129 * (  - ( c436 * c697 + c698) ) ;
            const double c743 =  - c742;
            const double c744 = c481 + c1 * ( c741 + c447 * c480 + c148 * (0 >= c134 ? c442 * c470 + c137 * (  - ( ( 0.64 * c742)  / c136 - ( c467 * c439)  / c357 - ( ( c135 * c743 + c440 * c466)  / c357 - ( c701 * c441)  / c635) ) )  : (2.5 >= c134 ? c438 * c702 + c360 * c742 :  - 0.7 * ( c445 * c473 + c138 * ( ( -1.5 * c743)  / c357 - ( c701 * c444)  / c635) ) )) + c448 * c474 + c139 * ( c703 + c417 * c479 - c741) ) ;
            const double c745 = 0.3109069086965489e-1 * ( c401 * c495 + c47 * ( (  - ( c405 * c493 + c50 * ( c431 * c493 + c223 * (  - ( ( 4 * ( ( 0.0667245506031492 * ( c705 + c54 * 2 * c408) )  / c66 - ( c412 * c484)  / c248 - ( ( c707 + c424 * c488 + c71 * 0.2612117298523359e-1 * ( c708 + c423 * c485) )  / c121 - ( c428 * c490)  / c333) ) )  / c335 - ( c491 * c430)  / c620)  / 4.) ) ) )  / c339 - ( c494 * c433)  / c621) ) ;
            const double c746 = c710 + c437 * c497 + c129 * (  - ( c436 * c711 + c712) ) ;
            const double c747 =  - c746;
            const double c748 =  - c437;
            const double c749 = c526 + c1 * ( c148 * (0 >= c134 ? c442 * c521 + c137 * (  - ( ( 0.64 * c437)  / c136 - ( c518 * c439)  / c357 - ( ( c135 * c748 + c440 * c517)  / c357 - ( c719 * c441)  / c635) ) )  : (2.5 >= c134 ? c438 * c720 + c360 * c437 :  - 0.7 * ( c445 * c524 + c138 * ( ( -1.5 * c748)  / c357 - ( c719 * c444)  / c635) ) )) + c448 * c525) ;
            const double c750 = 0.3109069086965489e-1 * c47 * ( (  - c50 * ( c457 * c458 + c223 * (  - ( ( 4 * (  - ( c453 * c454 + c116 * ( c452 * c453 + c71 * (  - 58.880459747221543 * 2 * std::pow(c451, 2)) )  + c454 * c453)  / c121) )  / c335 - std::pow(c456, 2) / c620)  / 4.) ) )  / c339 - std::pow(c459, 2) / c621) ;
            const double c751 = c462 * c464 + c464 * c462 + c129 * (  - c463 * c697) ;
            const double c752 = c467 * c466;
            const double c753 =  - c751;
            const double c754 = c1 * ( c750 + c474 * c480 + c148 * (0 >= c134 ? c469 * c470 + c137 * (  - ( ( 0.64 * c751)  / c136 - c752 / c357 - ( ( c135 * c753 + c752)  / c357 - ( c701 * c468)  / c635) ) )  : (2.5 >= c134 ? c465 * c702 + c360 * c751 :  - 0.7 * ( c472 * c473 + c138 * ( ( -1.5 * c753)  / c357 - ( c701 * c471)  / c635) ) )) + c480 * c474 + c139 * ( c75 * 0.0285764 * ( (  - c142 * ( c476 * c477 + c371 * (  - (  - std::pow(c475, 2))  / c637 / 4.) ) )  / c377 - std::pow(c478, 2) / c638)  - c750) ) ;
            const double c755 = 0.3109069086965489e-1 * c47 * ( (  - c50 * ( c457 * c493 + c223 * (  - ( ( 4 * (  - ( c453 * c489 + c116 * ( c452 * c488 + c71 * (  - 58.880459747221543 * 2 * c451 * c486) )  + c454 * c488)  / c121) )  / c335 - ( c491 * c456)  / c620)  / 4.) ) )  / c339 - ( c494 * c459)  / c621) ;
            const double c756 = c462 * c499 + c464 * c497 + c129 * (  - c463 * c711) ;
            const double c757 = c502 * c466;
            const double c758 =  - c756;
            const double c759 = c467 * c501;
            const double c760 =  - c464;
            const double c761 = c1 * ( c148 * (0 >= c134 ? c469 * c521 + c137 * (  - ( ( 0.64 * c464)  / c136 - ( c518 * c466)  / c357 - ( ( c135 * c760 + c467 * c517)  / c357 - ( c719 * c468)  / c635) ) )  : (2.5 >= c134 ? c465 * c720 + c360 * c464 :  - 0.7 * ( c472 * c524 + c138 * ( ( -1.5 * c760)  / c357 - ( c719 * c471)  / c635) ) )) + c480 * c525) ;
            const double c762 = 0.3109069086965489e-1 * c47 * ( (  - c50 * ( c492 * c493 + c223 * (  - ( ( 4 * (  - ( c488 * c489 + c116 * ( c487 * c488 + c71 * (  - 58.880459747221543 * 2 * std::pow(c486, 2)) )  + c489 * c488)  / c121) )  / c335 - std::pow(c491, 2) / c620)  / 4.) ) )  / c339 - std::pow(c494, 2) / c621) ;
            const double c763 = c497 * c499 + c499 * c497 + c129 * (  - c498 * c711) ;
            const double c764 = c502 * c501;
            const double c765 =  - c763;
            const double c766 = 0.3109069086965489e-1 * c47 * ( (  - c50 * ( c492 * c458 + c223 * (  - ( ( 4 * (  - ( c488 * c454 + c116 * ( c487 * c453 + c71 * (  - 58.880459747221543 * 2 * c486 * c451) )  + c489 * c453)  / c121) )  / c335 - ( c456 * c491)  / c620)  / 4.) ) )  / c339 - ( c459 * c494)  / c621) ;
            const double c767 = c497 * c464 + c499 * c462 + c129 * (  - c498 * c697) ;
            const double c768 =  - c767;
            const double c769 =  - c499;
            const double c770 = c1 * ( c148 * (0 >= c134 ? c504 * c521 + c137 * (  - ( ( 0.64 * c499)  / c136 - ( c518 * c501)  / c357 - ( ( c135 * c769 + c502 * c517)  / c357 - ( c719 * c503)  / c635) ) )  : (2.5 >= c134 ? c500 * c720 + c360 * c499 :  - 0.7 * ( c507 * c524 + c138 * ( ( -1.5 * c769)  / c357 - ( c719 * c506)  / c635) ) )) + c515 * c525) ;
            const double c771 = c518 * c517;
            const double c772 = c1 * c148 * (0 >= c134 ? c520 * c521 + c137 * (  - ( (  - c771)  / c357 - ( c771 / c357 - ( c719 * c519)  / c635) ) )  : (2.5 >= c134 ? c133 * c720 :  - 0.7 * ( c523 * c524 + c138 * (  - c719 * c522)  / c635) ));
            if (rhoa >= eps)
                result.d2e_drara = c382 + c382 + c1 * ( c622 + c364 * c381 + c148 * (0 >= c134 ? c358 * c359 + c137 * (  - ( ( 0.64 * c631)  / c136 - c632 / c357 - ( ( c135 * c633 + c632)  / c357 - ( c634 * c356)  / c635) ) )  : (2.5 >= c134 ? c353 * c636 * c353 + c360 * c631 :  - 0.7 * ( c362 * c363 + c138 * ( ( -1.5 * c633)  / c357 - ( c634 * c361)  / c635) ) )) + c381 * c364 + c139 * ( c379 * c262 + c639 + c640 + c147 * c583 - c622) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c449 + c382 + c1 * ( c683 + c364 * c448 + c148 * (0 >= c134 ? c358 * c443 + c137 * (  - ( ( 0.64 * c687)  / c136 - ( c440 * c354)  / c357 - ( ( c135 * c688 + c355 * c439)  / c357 - ( c689 * c356)  / c635) ) )  : (2.5 >= c134 ? c353 * c690 + c360 * c687 :  - 0.7 * ( c362 * c446 + c138 * ( ( -1.5 * c688)  / c357 - ( c689 * c361)  / c635) ) )) + c381 * c447 + c139 * ( c691 + c640 + c147 * c671 - c683) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c704;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c516 + c1 * ( c709 + c364 * c515 + c148 * (0 >= c134 ? c358 * c505 + c137 * (  - ( ( 0.64 * c713)  / c136 - ( c502 * c354)  / c357 - ( ( c135 * c714 + c355 * c501)  / c357 - ( c715 * c356)  / c635) ) )  : (2.5 >= c134 ? c353 * c716 + c360 * c713 :  - 0.7 * ( c362 * c508 + c138 * ( ( -1.5 * c714)  / c357 - ( c715 * c361)  / c635) ) )) + c381 * c509 + c139 * ( c717 + c262 * c514 - c709) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c704;
            if (rhoa >= eps && tau_a)
                result.d2e_drata = c721;
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = c721;
            if (rhob >= eps)
                result.d2e_drbrb = c449 + c449 + c1 * ( c737 + c447 * c448 + c148 * (0 >= c134 ? c442 * c443 + c137 * (  - ( ( 0.64 * c738)  / c136 - c739 / c357 - ( ( c135 * c740 + c739)  / c357 - ( c689 * c441)  / c635) ) )  : (2.5 >= c134 ? c438 * c690 + c360 * c738 :  - 0.7 * ( c445 * c446 + c138 * ( ( -1.5 * c740)  / c357 - ( c689 * c444)  / c635) ) )) + c448 * c447 + c139 * ( c691 + c417 * c379 + c147 * c734 - c737) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c744;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c516 + c1 * ( c745 + c447 * c515 + c148 * (0 >= c134 ? c442 * c505 + c137 * (  - ( ( 0.64 * c746)  / c136 - ( c502 * c439)  / c357 - ( ( c135 * c747 + c440 * c501)  / c357 - ( c715 * c441)  / c635) ) )  : (2.5 >= c134 ? c438 * c716 + c360 * c746 :  - 0.7 * ( c445 * c508 + c138 * ( ( -1.5 * c747)  / c357 - ( c715 * c444)  / c635) ) )) + c448 * c509 + c139 * ( c717 + c417 * c514 - c745) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c744;
            if (rhob >= eps && tau_a)
                result.d2e_drbta = c749;
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = c749;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c754;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * ( c755 + c474 * c515 + c148 * (0 >= c134 ? c469 * c505 + c137 * (  - ( ( 0.64 * c756)  / c136 - c757 / c357 - ( ( c135 * c758 + c759)  / c357 - ( c715 * c468)  / c635) ) )  : (2.5 >= c134 ? c465 * c716 + c360 * c756 :  - 0.7 * ( c472 * c508 + c138 * ( ( -1.5 * c758)  / c357 - ( c715 * c471)  / c635) ) )) + c480 * c509 + c139 * ( c75 * 0.0285764 * ( (  - c142 * ( c476 * c512 + c371 * (  - (  - c510 * c475)  / c637 / 4.) ) )  / c377 - ( c513 * c478)  / c638)  - c755) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c754;
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = c761;
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = c761;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * ( c762 + c509 * c515 + c148 * (0 >= c134 ? c504 * c505 + c137 * (  - ( ( 0.64 * c763)  / c136 - c764 / c357 - ( ( c135 * c765 + c764)  / c357 - ( c715 * c503)  / c635) ) )  : (2.5 >= c134 ? c500 * c716 + c360 * c763 :  - 0.7 * ( c507 * c508 + c138 * ( ( -1.5 * c765)  / c357 - ( c715 * c506)  / c635) ) )) + c515 * c509 + c139 * ( c75 * 0.0285764 * ( (  - c142 * ( c511 * c512 + c371 * (  - (  - std::pow(c510, 2))  / c637 / 4.) ) )  / c377 - std::pow(c513, 2) / c638)  - c762) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * ( c766 + c509 * c480 + c148 * (0 >= c134 ? c504 * c470 + c137 * (  - ( ( 0.64 * c767)  / c136 - c759 / c357 - ( ( c135 * c768 + c757)  / c357 - ( c701 * c503)  / c635) ) )  : (2.5 >= c134 ? c500 * c702 + c360 * c767 :  - 0.7 * ( c507 * c473 + c138 * ( ( -1.5 * c768)  / c357 - ( c701 * c506)  / c635) ) )) + c515 * c474 + c139 * ( c75 * 0.0285764 * ( (  - c142 * ( c511 * c477 + c371 * (  - (  - c475 * c510)  / c637 / 4.) ) )  / c377 - ( c478 * c513)  / c638)  - c766) ) ;
            if (std::abs(gammaab) >= eps_gamma && tau_a)
                result.d2e_dgabta = c770;
            if (std::abs(gammaab) >= eps_gamma && tau_b)
                result.d2e_dgabtb = c770;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c754;
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = c761;
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = c761;
            if (tau_a)
                result.d2e_dtata = c772;
            if (tau_a && tau_b)
                result.d2e_dtatb = c772;
            if (tau_b)
                result.d2e_dtbtb = c772;


            return result;
        }
    }
}

