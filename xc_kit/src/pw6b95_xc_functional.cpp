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
        XCFunctionalData pw6b95_xc_functional(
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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = std::pow(rhob, c1);
            const double c4 = 1. / 3.;
            const double c5 = 3. * std::pow(6. / Pi, c4);
            const double c6 = std::sqrt(gammaaa);
            const double c7 = c6 / c2;
            const double c8 = std::pow(c7, 2);
            const double c9 = -5. / 3.;
            const double c10 = 0.00538 - 5. * std::pow(36. * Pi, c9);
            const double c11 = c10 * c8;
            const double c12 = std::exp( - 1.7382 * c8);
            const double c13 = std::pow(c7, 3.8901);
            const double c14 = 0.00538 * c8 - c11 * c12 - 0.000001 * c13;
            const double c15 = std::asinh(c7);
            const double c16 = 0.03228 * c6;
            const double c17 = c15 * c16;
            const double c18 = std::pow(4 * Pi, c4);
            const double c19 = std::pow(3., c1);
            const double c20 = c17 / c2 + ( 0.000002 * c13 * c18)  / c19 + 1;
            const double c21 = std::pow(c20, -1);
            const double c22 = c14 * c21;
            const double c23 = std::sqrt(gammabb);
            const double c24 = c23 / c3;
            const double c25 = std::pow(c24, 2);
            const double c26 = c10 * c25;
            const double c27 = std::exp( - 1.7382 * c25);
            const double c28 = std::pow(c24, 3.8901);
            const double c29 = 0.00538 * c25 - c26 * c27 - 0.000001 * c28;
            const double c30 = std::asinh(c24);
            const double c31 = 0.03228 * c23;
            const double c32 = c30 * c31;
            const double c33 = c32 / c3 + ( 0.000002 * c28 * c18)  / c19 + 1;
            const double c34 = std::pow(c33, -1);
            const double c35 = c29 * c34;
            const double c36 = -8. / 3.;
            const double c37 = std::pow(rhoa, c36);
            const double c38 = gammaaa * c37;
            const double c39 = 0.03668 * c38 + 1;
            const double c40 = std::pow(c39, -2);
            const double c41 = Pi * rhoa;
            const double c42 = 48. / c41;
            const double c43 = std::pow(c42, c4);
            const double c44 = ( 0.20548 * c43)  / 4. + 1;
            const double c45 = c43 / 4.;
            const double c46 = std::sqrt(c45);
            const double c47 = 3. / 2.;
            const double c48 = 0.0310907 * ( 14.1189 * c46 + ( 6.1977 * c43)  / 4. + 3.3662 * std::pow(c45, c47) + 0.62517 * std::pow(c45, 2)) ;
            const double c49 = 1. / c48;
            const double c50 = std::log1p(c49);
            const double c51 = 0.0310907 * c44 * c50;
            const double c52 = rhoa * c51;
            const double c53 = std::pow(rhoa, c9);
            const double c54 = taua * c53 - c38 / 8;
            const double c55 = c52 * c54;
            const double c56 = std::pow(rhob, c36);
            const double c57 = gammabb * c56;
            const double c58 = 0.03668 * c57 + 1;
            const double c59 = std::pow(c58, -2);
            const double c60 = Pi * rhob;
            const double c61 = 48. / c60;
            const double c62 = std::pow(c61, c4);
            const double c63 = ( 0.20548 * c62)  / 4. + 1;
            const double c64 = c62 / 4.;
            const double c65 = std::sqrt(c64);
            const double c66 = 0.0310907 * ( 14.1189 * c65 + ( 6.1977 * c62)  / 4. + 3.3662 * std::pow(c64, c47) + 0.62517 * std::pow(c64, 2)) ;
            const double c67 = 1. / c66;
            const double c68 = std::log1p(c67);
            const double c69 = 0.0310907 * c63 * c68;
            const double c70 = rhob * c69;
            const double c71 = std::pow(rhob, c9);
            const double c72 = taub * c71 - c57 / 8;
            const double c73 = c70 * c72;
            const double c74 = rhoa + rhob;
            const double c75 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c76 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c77 = c75 * c76;
            const double c78 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c79 = std::pow(c78, 2);
            const double c80 = c79 + 1;
            const double c81 = c77 * c80;
            const double c82 = Pi * c74;
            const double c83 = 48. / c82;
            const double c84 = std::pow(c83, c4);
            const double c85 = ( 0.11125 * c84)  / 4. + 1;
            const double c86 = c84 / 4.;
            const double c87 = std::sqrt(c86);
            const double c88 = std::pow(c86, c47);
            const double c89 = std::pow(c86, 2);
            const double c90 = 0.0337738 * ( 10.357 * c87 + ( 3.6231 * c84)  / 4. + 0.88026 * c88 + 0.49671 * c89) ;
            const double c91 = 1. / c90;
            const double c92 = std::log1p(c91);
            const double c93 = c85 * c92;
            const double c94 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c95 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c96 = std::pow(c94, c1) + std::pow(c95, c1) - 2.;
            const double c97 = 0.0337738 * c93 * c96;
            const double c98 = std::pow(2., c4) - 1.;
            const double c99 = 3.4198418683227306 * c98;
            const double c100 = ( 0.21370 * c84)  / 4. + 1;
            const double c101 = 0.0621814 * ( 7.5957 * c87 + ( 3.5876 * c84)  / 4. + 1.6382 * c88 + 0.49294 * c89) ;
            const double c102 = 1. / c101;
            const double c103 = std::log1p(c102);
            const double c104 = 0.0621814 * c100 * c103;
            const double c105 = std::pow(c78, 4);
            const double c106 = ( 0.20548 * c84)  / 4. + 1;
            const double c107 = 0.0310907 * ( 14.1189 * c87 + ( 6.1977 * c84)  / 4. + 3.3662 * c88 + 0.62517 * c89) ;
            const double c108 = 1. / c107;
            const double c109 = std::log1p(c108);
            const double c110 = c104 - 0.0310907 * c106 * c109;
            const double c111 = c110 * c96;
            const double c112 = 2. * c98;
            const double c113 = ( c81 * c97)  / c99 - c104 + ( c105 * c111)  / c112;
            const double c114 = c74 * c113 + c52 + c70;
            const double c115 = 0.00262 * ( c38 + c57)  + 1;
            const double c116 = std::pow(c115, -1);
            result.e = -0.72 * ( ( ( c2 + c3)  * c5)  / 4. + (rhoa >= eps ? c2 * c22 : 0.) + (rhob >= eps ? c3 * c35 : 0.))  + (rhoa >= eps ? (  - c40 * c55)  / 4.5577998723455969 : 0.) + (rhob >= eps ? (  - c59 * c73)  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c116 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c117 = c1 - 1;
            const double c118 = c1 * std::pow(rhoa, c117);
            const double c119 =  - c118 * c6;
            const double c120 = std::pow(c2, 2);
            const double c121 = c119 / c120;
            const double c122 = 2 * c7 * c121;
            const double c123 = c10 * c122;
            const double c124 =  - 1.7382 * c122;
            const double c125 = c12 * c124;
            const double c126 = std::pow(c7, 2.8901);
            const double c127 = 3.8901 * c126 * c121;
            const double c128 = 0.00538 * c122 - ( c12 * c123 + c11 * c125)  - 0.000001 * c127;
            const double c129 = std::pow(c20, -2);
            const double c130 = std::sqrt(c8 + 1);
            const double c131 = c121 / c130;
            const double c132 = c16 * c131;
            const double c133 = c118 * c17;
            const double c134 = c132 / c2 - c133 / c120 + ( 0.000002 * c18 * c127)  / c19;
            const double c135 =  - c129 * c134;
            const double c136 = c21 * c128 + c14 * c135;
            const double c137 = std::pow(c39, -3);
            const double c138 = c36 - 1;
            const double c139 = c36 * std::pow(rhoa, c138);
            const double c140 = gammaaa * c139;
            const double c141 = 0.03668 * c140;
            const double c142 = -2 * c137 * c141;
            const double c143 = c4 - 1;
            const double c144 = c4 * std::pow(c42, c143);
            const double c145 = -48. * Pi;
            const double c146 = std::pow(c41, 2);
            const double c147 = c145 / c146;
            const double c148 = c144 * c147;
            const double c149 = ( 0.20548 * c148)  / 4.;
            const double c150 = c148 / 4.;
            const double c151 = 2 * c46;
            const double c152 = c150 / c151;
            const double c153 = c47 - 1;
            const double c154 = c47 * std::pow(c45, c153);
            const double c155 = 0.0310907 * ( 0.141189e2 * c152 + ( 6.1977 * c148)  / 4. + 3.3662 * c154 * c150 + 0.62517 * 2 * c45 * c150) ;
            const double c156 =  - c155;
            const double c157 = std::pow(c48, 2);
            const double c158 = c156 / c157;
            const double c159 = c49 + 1;
            const double c160 = c158 / c159;
            const double c161 = 0.0310907 * ( c50 * c149 + c44 * c160) ;
            const double c162 = c51 + rhoa * c161;
            const double c163 = c9 - 1;
            const double c164 = c9 * std::pow(rhoa, c163);
            const double c165 = taua * c164 - c140 / 8;
            const double c166 = c54 * c162 + c52 * c165;
            const double c167 = 2 * rhob;
            const double c168 = std::pow(c74, 2);
            const double c169 = c167 / c168;
            const double c170 = -2 * rhob;
            const double c171 = c170 / c168;
            const double c172 = c76 * c169 + c75 * c171;
            const double c173 = 2 * c78 * c169;
            const double c174 = c80 * c172 + c77 * c173;
            const double c175 = c4 * std::pow(c83, c143);
            const double c176 = std::pow(c82, 2);
            const double c177 = c145 / c176;
            const double c178 = c175 * c177;
            const double c179 = ( 0.11125 * c178)  / 4.;
            const double c180 = c178 / 4.;
            const double c181 = 2 * c87;
            const double c182 = c180 / c181;
            const double c183 = c47 * std::pow(c86, c153);
            const double c184 = c183 * c180;
            const double c185 = 2 * c86 * c180;
            const double c186 = 0.0337738 * ( 10.357 * c182 + ( 3.6231 * c178)  / 4. + 0.88026 * c184 + 0.49671 * c185) ;
            const double c187 =  - c186;
            const double c188 = std::pow(c90, 2);
            const double c189 = c187 / c188;
            const double c190 = c91 + 1;
            const double c191 = c189 / c190;
            const double c192 = c92 * c179 + c85 * c191;
            const double c193 = c96 * c192;
            const double c194 = c1 * std::pow(c94, c117);
            const double c195 = 1.9999999999999998 * rhob;
            const double c196 = c195 / c168;
            const double c197 = c1 * std::pow(c95, c117);
            const double c198 = -1.9999999999999998 * rhob;
            const double c199 = c198 / c168;
            const double c200 = c194 * c196 + c197 * c199;
            const double c201 = 0.0337738 * ( c193 + c93 * c200) ;
            const double c202 = ( 0.2137 * c178)  / 4.;
            const double c203 = 0.0621814 * ( 7.5957 * c182 + ( 3.5876 * c178)  / 4. + 1.6382 * c184 + 0.49294 * c185) ;
            const double c204 =  - c203;
            const double c205 = std::pow(c101, 2);
            const double c206 = c204 / c205;
            const double c207 = c102 + 1;
            const double c208 = c206 / c207;
            const double c209 = 0.0621814 * ( c103 * c202 + c100 * c208) ;
            const double c210 = std::pow(c78, 3);
            const double c211 = 4 * c210 * c169;
            const double c212 = ( 0.20548 * c178)  / 4.;
            const double c213 = 0.0310907 * ( 0.141189e2 * c182 + ( 6.1977 * c178)  / 4. + 3.3662 * c184 + 0.62517 * c185) ;
            const double c214 =  - c213;
            const double c215 = std::pow(c107, 2);
            const double c216 = c214 / c215;
            const double c217 = c108 + 1;
            const double c218 = c216 / c217;
            const double c219 = c209 - 0.0310907 * ( c109 * c212 + c106 * c218) ;
            const double c220 = c96 * c219;
            const double c221 = c220 + c110 * c200;
            const double c222 = ( c97 * c174 + c81 * c201)  / c99 - c209 + ( c111 * c211 + c105 * c221)  / c112;
            const double c223 = c113 + c74 * c222 + c162;
            const double c224 = std::pow(c115, -2);
            const double c225 = 0.00262 * c140;
            const double c226 =  - c224 * c225;
            const double c227 = c1 * std::pow(rhob, c117);
            const double c228 =  - c227 * c23;
            const double c229 = std::pow(c3, 2);
            const double c230 = c228 / c229;
            const double c231 = 2 * c24 * c230;
            const double c232 = c10 * c231;
            const double c233 =  - 1.7382 * c231;
            const double c234 = c27 * c233;
            const double c235 = std::pow(c24, 2.8901);
            const double c236 = 3.8901 * c235 * c230;
            const double c237 = 0.00538 * c231 - ( c27 * c232 + c26 * c234)  - 0.000001 * c236;
            const double c238 = std::pow(c33, -2);
            const double c239 = std::sqrt(c25 + 1);
            const double c240 = c230 / c239;
            const double c241 = c31 * c240;
            const double c242 = c227 * c32;
            const double c243 = c241 / c3 - c242 / c229 + ( 0.000002 * c18 * c236)  / c19;
            const double c244 =  - c238 * c243;
            const double c245 = c34 * c237 + c29 * c244;
            const double c246 = std::pow(c58, -3);
            const double c247 = c36 * std::pow(rhob, c138);
            const double c248 = gammabb * c247;
            const double c249 = 0.03668 * c248;
            const double c250 = -2 * c246 * c249;
            const double c251 = c4 * std::pow(c61, c143);
            const double c252 = std::pow(c60, 2);
            const double c253 = c145 / c252;
            const double c254 = c251 * c253;
            const double c255 = ( 0.20548 * c254)  / 4.;
            const double c256 = c254 / 4.;
            const double c257 = 2 * c65;
            const double c258 = c256 / c257;
            const double c259 = c47 * std::pow(c64, c153);
            const double c260 = 0.0310907 * ( 0.141189e2 * c258 + ( 6.1977 * c254)  / 4. + 3.3662 * c259 * c256 + 0.62517 * 2 * c64 * c256) ;
            const double c261 =  - c260;
            const double c262 = std::pow(c66, 2);
            const double c263 = c261 / c262;
            const double c264 = c67 + 1;
            const double c265 = c263 / c264;
            const double c266 = 0.0310907 * ( c68 * c255 + c63 * c265) ;
            const double c267 = c69 + rhob * c266;
            const double c268 = c9 * std::pow(rhob, c163);
            const double c269 = taub * c268 - c248 / 8;
            const double c270 = c72 * c267 + c70 * c269;
            const double c271 = -2 * rhoa;
            const double c272 = c271 / c168;
            const double c273 = 2 * rhoa;
            const double c274 = c273 / c168;
            const double c275 = c76 * c272 + c75 * c274;
            const double c276 = 2 * c78 * c272;
            const double c277 = c80 * c275 + c77 * c276;
            const double c278 = -1.9999999999999998 * rhoa;
            const double c279 = c278 / c168;
            const double c280 = 1.9999999999999998 * rhoa;
            const double c281 = c280 / c168;
            const double c282 = c194 * c279 + c197 * c281;
            const double c283 = 0.0337738 * ( c193 + c93 * c282) ;
            const double c284 = 4 * c210 * c272;
            const double c285 = c220 + c110 * c282;
            const double c286 = ( c97 * c277 + c81 * c283)  / c99 - c209 + ( c111 * c284 + c105 * c285)  / c112;
            const double c287 = c113 + c74 * c286 + c267;
            const double c288 = 0.00262 * c248;
            const double c289 =  - c224 * c288;
            const double c290 = 2 * c6;
            const double c291 = 1 / c290;
            const double c292 = c291 / c2;
            const double c293 = 2 * c7 * c292;
            const double c294 = c10 * c293;
            const double c295 =  - 1.7382 * c293;
            const double c296 = c12 * c295;
            const double c297 = 3.8901 * c126 * c292;
            const double c298 = 0.00538 * c293 - ( c12 * c294 + c11 * c296)  - 0.000001 * c297;
            const double c299 = c292 / c130;
            const double c300 = 0.03228 * c291;
            const double c301 = c16 * c299 + c15 * c300;
            const double c302 = c301 / c2 + ( 0.000002 * c18 * c297)  / c19;
            const double c303 =  - c129 * c302;
            const double c304 = c21 * c298 + c14 * c303;
            const double c305 = 0.03668 * c37;
            const double c306 = -2 * c137 * c305;
            const double c307 =  - c37 / 8;
            const double c308 = c52 * c307;
            const double c309 = 0.00262 * c37;
            const double c310 =  - c224 * c309;
            const double c311 = 2 * c23;
            const double c312 = 1 / c311;
            const double c313 = c312 / c3;
            const double c314 = 2 * c24 * c313;
            const double c315 = c10 * c314;
            const double c316 =  - 1.7382 * c314;
            const double c317 = c27 * c316;
            const double c318 = 3.8901 * c235 * c313;
            const double c319 = 0.00538 * c314 - ( c27 * c315 + c26 * c317)  - 0.000001 * c318;
            const double c320 = c313 / c239;
            const double c321 = 0.03228 * c312;
            const double c322 = c31 * c320 + c30 * c321;
            const double c323 = c322 / c3 + ( 0.000002 * c18 * c318)  / c19;
            const double c324 =  - c238 * c323;
            const double c325 = c34 * c319 + c29 * c324;
            const double c326 = 0.03668 * c56;
            const double c327 = -2 * c246 * c326;
            const double c328 =  - c56 / 8;
            const double c329 = c70 * c328;
            const double c330 = 0.00262 * c56;
            const double c331 =  - c224 * c330;
            const double c332 = c52 * c53;
            const double c333 = c70 * c71;
            if (rhoa >= eps)
                result.de_dra = -0.72 * ( ( c5 * c118)  / 4. + (rhoa >= eps ? c22 * c118 + c2 * c136 : 0.))  + (rhoa >= eps ? (  - ( c55 * c142 + c40 * c166) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c116 * c223 + c114 * c226 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = -0.72 * ( ( c5 * c227)  / 4. + (rhob >= eps ? c35 * c227 + c3 * c245 : 0.))  + (rhob >= eps ? (  - ( c73 * c250 + c59 * c270) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c116 * c287 + c114 * c289 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = -0.72 * (rhoa >= eps ? c2 * c304 : 0.) + (rhoa >= eps ? (  - ( c55 * c306 + c40 * c308) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c310 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = -0.72 * (rhob >= eps ? c3 * c325 : 0.) + (rhob >= eps ? (  - ( c73 * c327 + c59 * c329) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c331 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? (  - c40 * c332)  / 4.5577998723455969 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? (  - c59 * c333)  / 4.5577998723455969 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c334 = c117 - 1;
            const double c335 = c1 * c117 * std::pow(rhoa, c334);
            const double c336 = 2 * c2 * c118;
            const double c337 = std::pow(c120, 2);
            const double c338 = (  - c6 * c335)  / c120 - ( c336 * c119)  / c337;
            const double c339 = 2 * ( std::pow(c121, 2) + c7 * c338) ;
            const double c340 = std::pow(c7, 1.8901);
            const double c341 = 3.8901 * ( c121 * 2.8901 * c340 * c121 + c126 * c338) ;
            const double c342 = std::pow(c20, -3);
            const double c343 = 2 * c130;
            const double c344 = std::pow(c130, 2);
            const double c345 = c118 * c132;
            const double c346 = std::pow(c39, -4);
            const double c347 = c138 - 1;
            const double c348 = gammaaa * c36 * c138 * std::pow(rhoa, c347);
            const double c349 = c143 - 1;
            const double c350 = c147 * c4 * c143 * std::pow(c42, c349) * c147 + c144 * (  - 2 * c41 * Pi * c145)  / std::pow(c146, 2);
            const double c351 = c350 / 4.;
            const double c352 = c153 - 1;
            const double c353 = c161 + c161 + rhoa * 0.0310907 * ( c149 * c160 + c50 * ( 0.20548 * c350)  / 4. + c160 * c149 + c44 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c351 / c151 - ( 2 * c152 * c150)  / std::pow(c151, 2))  + ( 6.1977 * c350)  / 4. + 3.3662 * ( c150 * c47 * c153 * std::pow(c45, c352) * c150 + c154 * c351)  + 0.62517 * 2 * ( std::pow(c150, 2) + c45 * c351) ) )  / c157 - ( 2 * c48 * c155 * c156)  / std::pow(c157, 2))  / c159 - std::pow(c158, 2) / std::pow(c159, 2)) ) ;
            const double c354 = c163 - 1;
            const double c355 = 2 * c74;
            const double c356 = c355 * c167;
            const double c357 = std::pow(c168, 2);
            const double c358 = (  - c356)  / c357;
            const double c359 = c355 * c170;
            const double c360 = c177 * c4 * c143 * std::pow(c83, c349) * c177 + c175 * (  - 2 * c82 * Pi * c145)  / std::pow(c176, 2);
            const double c361 = c360 / 4.;
            const double c362 = c361 / c181 - ( 2 * c182 * c180)  / std::pow(c181, 2);
            const double c363 = c180 * c47 * c153 * std::pow(c86, c352) * c180 + c183 * c361;
            const double c364 = 2 * ( std::pow(c180, 2) + c86 * c361) ;
            const double c365 = c96 * ( c179 * c191 + c92 * ( 0.11125 * c360)  / 4. + c191 * c179 + c85 * ( ( (  - 0.0337738 * ( 10.357 * c362 + ( 3.6231 * c360)  / 4. + 0.88026 * c363 + 0.49671 * c364) )  / c188 - ( 2 * c90 * c186 * c187)  / std::pow(c188, 2))  / c190 - std::pow(c189, 2) / std::pow(c190, 2)) ) ;
            const double c366 = c200 * c192;
            const double c367 = c117 * std::pow(c94, c334);
            const double c368 = c355 * c195;
            const double c369 = c117 * std::pow(c95, c334);
            const double c370 = c355 * c198;
            const double c371 = c196 * c1 * c367 * c196 + c194 * (  - c368)  / c357 + c199 * c1 * c369 * c199 + c197 * (  - c370)  / c357;
            const double c372 = 0.0621814 * ( c202 * c208 + c103 * ( 0.2137 * c360)  / 4. + c208 * c202 + c100 * ( ( (  - 0.0621814 * ( 7.5957 * c362 + ( 3.5876 * c360)  / 4. + 1.6382 * c363 + 0.49294 * c364) )  / c205 - ( 2 * c101 * c203 * c204)  / std::pow(c205, 2))  / c207 - std::pow(c206, 2) / std::pow(c207, 2)) ) ;
            const double c373 = c96 * ( c372 - 0.0310907 * ( c212 * c218 + c109 * ( 0.20548 * c360)  / 4. + c218 * c212 + c106 * ( ( (  - 0.0310907 * ( 0.141189e2 * c362 + ( 6.1977 * c360)  / 4. + 3.3662 * c363 + 0.62517 * c364) )  / c215 - ( 2 * c107 * c213 * c214)  / std::pow(c215, 2))  / c217 - std::pow(c216, 2) / std::pow(c217, 2)) ) ) ;
            const double c374 = c200 * c219;
            const double c375 = std::pow(c115, -3);
            const double c376 = 2 / c168;
            const double c377 = c376 - c356 / c357;
            const double c378 = c192 * c282 + c365;
            const double c379 = c1 * c367 * c279;
            const double c380 = 1.9999999999999998 / c168;
            const double c381 = c1 * c369 * c281;
            const double c382 = c196 * c379 + c194 * ( c380 - c368 / c357)  + c199 * c381 + c197 * (  - ( c380 + c370 / c357) ) ;
            const double c383 = 3 * c79 * c272;
            const double c384 = c219 * c282 + c373;
            const double c385 = -2 * c375 * c288;
            const double c386 = (  - c118 * c291)  / c120;
            const double c387 = 2 * ( c121 * c292 + c7 * c386) ;
            const double c388 = 2.8901 * c340 * c292;
            const double c389 = 3.8901 * ( c121 * c388 + c126 * c386) ;
            const double c390 = -2 * c342 * c302;
            const double c391 = c293 / c343;
            const double c392 = -3 * c346 * c305;
            const double c393 = -2 * c375 * c309;
            const double c394 = -2 * c375 * c330;
            const double c395 = c1 * c117 * std::pow(rhob, c334);
            const double c396 = 2 * c3 * c227;
            const double c397 = std::pow(c229, 2);
            const double c398 = (  - c23 * c395)  / c229 - ( c396 * c228)  / c397;
            const double c399 = 2 * ( std::pow(c230, 2) + c24 * c398) ;
            const double c400 = std::pow(c24, 1.8901);
            const double c401 = 3.8901 * ( c230 * 2.8901 * c400 * c230 + c235 * c398) ;
            const double c402 = std::pow(c33, -3);
            const double c403 = 2 * c239;
            const double c404 = std::pow(c239, 2);
            const double c405 = c227 * c241;
            const double c406 = std::pow(c58, -4);
            const double c407 = gammabb * c36 * c138 * std::pow(rhob, c347);
            const double c408 = c253 * c4 * c143 * std::pow(c61, c349) * c253 + c251 * (  - 2 * c60 * Pi * c145)  / std::pow(c252, 2);
            const double c409 = c408 / 4.;
            const double c410 = c266 + c266 + rhob * 0.0310907 * ( c255 * c265 + c68 * ( 0.20548 * c408)  / 4. + c265 * c255 + c63 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c409 / c257 - ( 2 * c258 * c256)  / std::pow(c257, 2))  + ( 6.1977 * c408)  / 4. + 3.3662 * ( c256 * c47 * c153 * std::pow(c64, c352) * c256 + c259 * c409)  + 0.62517 * 2 * ( std::pow(c256, 2) + c64 * c409) ) )  / c262 - ( 2 * c66 * c260 * c261)  / std::pow(c262, 2))  / c264 - std::pow(c263, 2) / std::pow(c264, 2)) ) ;
            const double c411 = (  - c355 * c271)  / c357;
            const double c412 = c279 * c379 + c194 * (  - c355 * c278)  / c357 + c281 * c381 + c197 * (  - c355 * c280)  / c357;
            const double c413 = (  - c227 * c312)  / c229;
            const double c414 = 2 * ( c230 * c313 + c24 * c413) ;
            const double c415 = 2.8901 * c400 * c313;
            const double c416 = 3.8901 * ( c230 * c415 + c235 * c413) ;
            const double c417 = -2 * c402 * c323;
            const double c418 = c314 / c403;
            const double c419 = -3 * c406 * c326;
            const double c420 = (  - 2 * c291)  / std::pow(c290, 2);
            const double c421 = c420 / c2;
            const double c422 = 2 * ( std::pow(c292, 2) + c7 * c421) ;
            const double c423 = 3.8901 * ( c292 * c388 + c126 * c421) ;
            const double c424 = (  - 2 * c312)  / std::pow(c311, 2);
            const double c425 = c424 / c3;
            const double c426 = 2 * ( std::pow(c313, 2) + c24 * c425) ;
            const double c427 = 3.8901 * ( c313 * c415 + c235 * c425) ;
            if (rhoa >= eps)
                result.d2e_drara = -0.72 * ( ( c5 * c335)  / 4. + (rhoa >= eps ? c118 * c136 + c22 * c335 + c136 * c118 + c2 * ( c128 * c135 + c21 * ( 0.00538 * c339 - ( c123 * c125 + c12 * c10 * c339 + c125 * c123 + c11 * ( c124 * c125 + c12 * (  - 1.7382 * c339) ) )  - 0.000001 * c341)  + c135 * c128 + c14 * (  - ( c134 * -2 * c342 * c134 + c129 * ( ( c16 * ( c338 / c130 - ( c122 / c343 * c121)  / c344) )  / c2 - c345 / c120 - ( ( c17 * c335 + c345)  / c120 - ( c336 * c133)  / c337)  + ( 0.000002 * c18 * c341)  / c19) ) ) )  : 0.))  + (rhoa >= eps ? (  - ( c142 * c166 + c55 * -2 * ( c141 * -3 * c346 * c141 + c137 * 0.03668 * c348)  + c166 * c142 + c40 * ( c162 * c165 + c54 * c353 + c165 * c162 + c52 * ( taua * c9 * c163 * std::pow(rhoa, c354) - c348 / 8) ) ) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c223 * c226 + c116 * ( c222 + c222 + c74 * ( ( c174 * c201 + c97 * ( c172 * c173 + c80 * ( c169 * c171 + c76 * c358 + c171 * c169 + c75 * (  - c359)  / c357)  + c173 * c172 + c77 * 2 * ( std::pow(c169, 2) + c78 * c358) )  + c201 * c174 + c81 * 0.0337738 * ( c192 * c200 + c365 + c366 + c93 * c371) )  / c99 - c372 + ( c211 * c221 + c111 * 4 * ( c169 * 3 * c79 * c169 + c210 * c358)  + c221 * c211 + c105 * ( c219 * c200 + c373 + c374 + c110 * c371) )  / c112)  + c353)  + c226 * c223 + c114 * (  - ( c225 * -2 * c375 * c225 + c224 * 0.00262 * c348) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c223 * c289 + c116 * ( c286 + c222 + c74 * ( ( c174 * c283 + c97 * ( c172 * c276 + c80 * ( c169 * c274 + c76 * c377 + c171 * c272 + c75 * (  - ( c376 + c359 / c357) ) )  + c173 * c275 + c77 * 2 * ( c169 * c272 + c78 * c377) )  + c201 * c277 + c81 * 0.0337738 * ( c378 + c366 + c93 * c382) )  / c99 - c372 + ( c211 * c285 + c111 * 4 * ( c169 * c383 + c210 * c377)  + c221 * c284 + c105 * ( c384 + c374 + c110 * c382) )  / c112) )  + c226 * c287 + c114 * (  - c225 * c385)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = -0.72 * (rhoa >= eps ? c118 * c304 + c2 * ( c128 * c303 + c21 * ( 0.00538 * c387 - ( c123 * c296 + c12 * c10 * c387 + c125 * c294 + c11 * ( c124 * c296 + c12 * (  - 1.7382 * c387) ) )  - 0.000001 * c389)  + c135 * c298 + c14 * (  - ( c134 * c390 + c129 * ( ( c131 * c300 + c16 * ( c386 / c130 - ( c391 * c121)  / c344) )  / c2 - ( c118 * c301)  / c120 + ( 0.000002 * c18 * c389)  / c19) ) ) )  : 0.) + (rhoa >= eps ? (  - ( c142 * c308 + c55 * -2 * ( c141 * c392 + c137 * 0.03668 * c139)  + c166 * c306 + c40 * ( c162 * c307 + c52 * (  - c139 / 8) ) ) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c223 * c310 + c114 * (  - ( c225 * c393 + c224 * 0.00262 * c139) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c223 * c331 + c114 * (  - c225 * c394)  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? (  - ( c142 * c332 + c40 * ( c162 * c53 + c52 * c164) ) )  / 4.5577998723455969 : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = -0.72 * ( ( c5 * c395)  / 4. + (rhob >= eps ? c227 * c245 + c35 * c395 + c245 * c227 + c3 * ( c237 * c244 + c34 * ( 0.00538 * c399 - ( c232 * c234 + c27 * c10 * c399 + c234 * c232 + c26 * ( c233 * c234 + c27 * (  - 1.7382 * c399) ) )  - 0.000001 * c401)  + c244 * c237 + c29 * (  - ( c243 * -2 * c402 * c243 + c238 * ( ( c31 * ( c398 / c239 - ( c231 / c403 * c230)  / c404) )  / c3 - c405 / c229 - ( ( c32 * c395 + c405)  / c229 - ( c396 * c242)  / c397)  + ( 0.000002 * c18 * c401)  / c19) ) ) )  : 0.))  + (rhob >= eps ? (  - ( c250 * c270 + c73 * -2 * ( c249 * -3 * c406 * c249 + c246 * 0.03668 * c407)  + c270 * c250 + c59 * ( c267 * c269 + c72 * c410 + c269 * c267 + c70 * ( taub * c9 * c163 * std::pow(rhob, c354) - c407 / 8) ) ) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c287 * c289 + c116 * ( c286 + c286 + c74 * ( ( c277 * c283 + c97 * ( c275 * c276 + c80 * ( c272 * c274 + c76 * c411 + c274 * c272 + c75 * (  - c355 * c273)  / c357)  + c276 * c275 + c77 * 2 * ( std::pow(c272, 2) + c78 * c411) )  + c283 * c277 + c81 * 0.0337738 * ( c378 + c282 * c192 + c93 * c412) )  / c99 - c372 + ( c284 * c285 + c111 * 4 * ( c272 * c383 + c210 * c411)  + c285 * c284 + c105 * ( c384 + c282 * c219 + c110 * c412) )  / c112)  + c410)  + c289 * c287 + c114 * (  - ( c288 * c385 + c224 * 0.00262 * c407) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c287 * c310 + c114 * (  - c288 * c393)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = -0.72 * (rhob >= eps ? c227 * c325 + c3 * ( c237 * c324 + c34 * ( 0.00538 * c414 - ( c232 * c317 + c27 * c10 * c414 + c234 * c315 + c26 * ( c233 * c317 + c27 * (  - 1.7382 * c414) ) )  - 0.000001 * c416)  + c244 * c319 + c29 * (  - ( c243 * c417 + c238 * ( ( c240 * c321 + c31 * ( c413 / c239 - ( c418 * c230)  / c404) )  / c3 - ( c227 * c322)  / c229 + ( 0.000002 * c18 * c416)  / c19) ) ) )  : 0.) + (rhob >= eps ? (  - ( c250 * c329 + c73 * -2 * ( c249 * c419 + c246 * 0.03668 * c247)  + c270 * c327 + c59 * ( c267 * c328 + c70 * (  - c247 / 8) ) ) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c287 * c331 + c114 * (  - ( c288 * c394 + c224 * 0.00262 * c247) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? (  - ( c250 * c333 + c59 * ( c267 * c71 + c70 * c268) ) )  / 4.5577998723455969 : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = -0.72 * (rhoa >= eps ? c2 * ( c298 * c303 + c21 * ( 0.00538 * c422 - ( c294 * c296 + c12 * c10 * c422 + c296 * c294 + c11 * ( c295 * c296 + c12 * (  - 1.7382 * c422) ) )  - 0.000001 * c423)  + c303 * c298 + c14 * (  - ( c302 * c390 + c129 * ( ( c299 * c300 + c16 * ( c421 / c130 - ( c391 * c292)  / c344)  + c300 * c299 + c15 * 0.03228 * c420)  / c2 + ( 0.000002 * c18 * c423)  / c19) ) ) )  : 0.) + (rhoa >= eps ? (  - ( c306 * c308 + c55 * -2 * c305 * c392 + c308 * c306) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * (  - c309 * c393)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c114 * (  - c309 * c394)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? (  - c306 * c332)  / 4.5577998723455969 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = -0.72 * (rhob >= eps ? c3 * ( c319 * c324 + c34 * ( 0.00538 * c426 - ( c315 * c317 + c27 * c10 * c426 + c317 * c315 + c26 * ( c316 * c317 + c27 * (  - 1.7382 * c426) ) )  - 0.000001 * c427)  + c324 * c319 + c29 * (  - ( c323 * c417 + c238 * ( ( c320 * c321 + c31 * ( c425 / c239 - ( c418 * c313)  / c404)  + c321 * c320 + c30 * 0.03228 * c424)  / c3 + ( 0.000002 * c18 * c427)  / c19) ) ) )  : 0.) + (rhob >= eps ? (  - ( c327 * c329 + c73 * -2 * c326 * c419 + c329 * c327) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * (  - c330 * c394)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? (  - c327 * c333)  / 4.5577998723455969 : 0.);


            return result;
        }
    }
}

