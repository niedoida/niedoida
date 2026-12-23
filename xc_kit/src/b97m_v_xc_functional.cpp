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
        XCFunctionalData b97m_v_xc_functional(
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
            const double c3 = -8. / 3.;
            const double c4 = std::pow(rhoa, c3);
            const double c5 = gammaaa * c4;
            const double c6 = 0.004 * c5 + 1;
            const double c7 = std::pow(c6, -1);
            const double c8 = c5 * c7;
            const double c9 = 0.004 * c8;
            const double c10 = -5. / 3.;
            const double c11 = std::pow(rhoa, c10);
            const double c12 = taua * c11;
            const double c13 = 4.5577998723455969 - c12;
            const double c14 = c12 + 4.5577998723455969;
            const double c15 = std::pow(c14, -1);
            const double c16 = c13 * c15;
            const double c17 = 0.005232 * c8 + 1.901 * std::pow(c9, 2) + 0.416 * c16 + 3.070 * c16 * c9 + 1.;
            const double c18 = std::pow(rhob, c1);
            const double c19 = std::pow(rhob, c3);
            const double c20 = gammabb * c19;
            const double c21 = 0.004 * c20 + 1;
            const double c22 = std::pow(c21, -1);
            const double c23 = c20 * c22;
            const double c24 = 0.004 * c23;
            const double c25 = std::pow(rhob, c10);
            const double c26 = taub * c25;
            const double c27 = 4.5577998723455969 - c26;
            const double c28 = c26 + 4.5577998723455969;
            const double c29 = std::pow(c28, -1);
            const double c30 = c27 * c29;
            const double c31 = 0.005232 * c23 + 1.901 * std::pow(c24, 2) + 0.416 * c30 + 3.070 * c30 * c24 + 1.;
            const double c32 = Pi * rhoa;
            const double c33 = 48. / c32;
            const double c34 = 1. / 3.;
            const double c35 = std::pow(c33, c34);
            const double c36 = ( 0.20548 * c35)  / 4. + 1;
            const double c37 = c35 / 4.;
            const double c38 = std::sqrt(c37);
            const double c39 = 3. / 2.;
            const double c40 = 0.0310907 * ( 14.1189 * c38 + ( 6.1977 * c35)  / 4. + 3.3662 * std::pow(c37, c39) + 0.62517 * std::pow(c37, 2)) ;
            const double c41 = 1. / c40;
            const double c42 = std::log1p(c41);
            const double c43 = 0.0310907 * c36 * c42;
            const double c44 = rhoa * c43;
            const double c45 = 0.2 * c5 + 1;
            const double c46 = std::pow(c45, -1);
            const double c47 = 0.2 * c5 * c46;
            const double c48 = std::pow(c47, 2);
            const double c49 = std::pow(c16, 3);
            const double c50 = std::pow(c16, 4);
            const double c51 = 1. - 1.855 * c48 - 5.668 * c16 - 20.497 * c49 * c48 - 20.364 * c50 * c48;
            const double c52 = Pi * rhob;
            const double c53 = 48. / c52;
            const double c54 = std::pow(c53, c34);
            const double c55 = ( 0.20548 * c54)  / 4. + 1;
            const double c56 = c54 / 4.;
            const double c57 = std::sqrt(c56);
            const double c58 = 0.0310907 * ( 14.1189 * c57 + ( 6.1977 * c54)  / 4. + 3.3662 * std::pow(c56, c39) + 0.62517 * std::pow(c56, 2)) ;
            const double c59 = 1. / c58;
            const double c60 = std::log1p(c59);
            const double c61 = 0.0310907 * c55 * c60;
            const double c62 = rhob * c61;
            const double c63 = 0.2 * c20 + 1;
            const double c64 = std::pow(c63, -1);
            const double c65 = 0.2 * c20 * c64;
            const double c66 = std::pow(c65, 2);
            const double c67 = std::pow(c30, 3);
            const double c68 = std::pow(c30, 4);
            const double c69 = 1. - 1.855 * c66 - 5.668 * c30 - 20.497 * c67 * c66 - 20.364 * c68 * c66;
            const double c70 = rhoa + rhob;
            const double c71 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c72 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c73 = c71 * c72;
            const double c74 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c75 = std::pow(c74, 2);
            const double c76 = c75 + 1;
            const double c77 = c73 * c76;
            const double c78 = Pi * c70;
            const double c79 = 48. / c78;
            const double c80 = std::pow(c79, c34);
            const double c81 = ( 0.11125 * c80)  / 4. + 1;
            const double c82 = c80 / 4.;
            const double c83 = std::sqrt(c82);
            const double c84 = std::pow(c82, c39);
            const double c85 = std::pow(c82, 2);
            const double c86 = 0.0337738 * ( 10.357 * c83 + ( 3.6231 * c80)  / 4. + 0.88026 * c84 + 0.49671 * c85) ;
            const double c87 = 1. / c86;
            const double c88 = std::log1p(c87);
            const double c89 = c81 * c88;
            const double c90 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c91 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c92 = std::pow(c90, c1) + std::pow(c91, c1) - 2.;
            const double c93 = 0.0337738 * c89 * c92;
            const double c94 = std::pow(2., c34) - 1.;
            const double c95 = 3.4198418683227306 * c94;
            const double c96 = ( 0.21370 * c80)  / 4. + 1;
            const double c97 = 0.0621814 * ( 7.5957 * c83 + ( 3.5876 * c80)  / 4. + 1.6382 * c84 + 0.49294 * c85) ;
            const double c98 = 1. / c97;
            const double c99 = std::log1p(c98);
            const double c100 = 0.0621814 * c96 * c99;
            const double c101 = std::pow(c74, 4);
            const double c102 = ( 0.20548 * c80)  / 4. + 1;
            const double c103 = 0.0310907 * ( 14.1189 * c83 + ( 6.1977 * c80)  / 4. + 3.3662 * c84 + 0.62517 * c85) ;
            const double c104 = 1. / c103;
            const double c105 = std::log1p(c104);
            const double c106 = c100 - 0.0310907 * c102 * c105;
            const double c107 = c106 * c92;
            const double c108 = 2. * c94;
            const double c109 = ( c77 * c93)  / c95 - c100 + ( c101 * c107)  / c108;
            const double c110 = c70 * c109 + c44 + c62;
            const double c111 = 0.006 * ( c5 + c20) ;
            const double c112 = c111 / 2 + 1;
            const double c113 = std::pow(c112, -1);
            const double c114 = c113 * c111;
            const double c115 = c114 / 2;
            const double c116 = 4.5577998723455969 * ( c12 + c26) ;
            const double c117 = 2 * c12 * c26;
            const double c118 = c116 - c117;
            const double c119 = c116 + c117;
            const double c120 = std::pow(c119, -1);
            const double c121 = c118 * c120;
            const double c122 = std::pow(c121, 3);
            const double c123 = std::pow(c115, 2);
            const double c124 = ( 1.573 * c114)  / 2 - 6.298 * std::pow(c115, 3) + 2.535 * c121 - 6.427 * c122 * c123 + 1.;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c17 : 0.) + (rhob >= eps ? -0.9305257363491 * c18 * c31 : 0.) + (rhoa >= eps ?  - c44 * c51 : 0.) + (rhob >= eps ?  - c62 * c69 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c124 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c125 = c1 - 1;
            const double c126 = c1 * std::pow(rhoa, c125);
            const double c127 = c3 - 1;
            const double c128 = c3 * std::pow(rhoa, c127);
            const double c129 = gammaaa * c128;
            const double c130 = std::pow(c6, -2);
            const double c131 = 0.004 * c129;
            const double c132 =  - c130 * c131;
            const double c133 = c7 * c129 + c5 * c132;
            const double c134 = 0.004 * c133;
            const double c135 = c10 - 1;
            const double c136 = c10 * std::pow(rhoa, c135);
            const double c137 = taua * c136;
            const double c138 =  - c137;
            const double c139 = std::pow(c14, -2);
            const double c140 =  - c139 * c137;
            const double c141 = c15 * c138 + c13 * c140;
            const double c142 = 0.005232 * c133 + 1.901 * 2 * c9 * c134 + 0.416 * c141 + 3.07 * ( c9 * c141 + c16 * c134) ;
            const double c143 = c34 - 1;
            const double c144 = c34 * std::pow(c33, c143);
            const double c145 = -48. * Pi;
            const double c146 = std::pow(c32, 2);
            const double c147 = c145 / c146;
            const double c148 = c144 * c147;
            const double c149 = ( 0.20548 * c148)  / 4.;
            const double c150 = c148 / 4.;
            const double c151 = 2 * c38;
            const double c152 = c150 / c151;
            const double c153 = c39 - 1;
            const double c154 = c39 * std::pow(c37, c153);
            const double c155 = 0.0310907 * ( 0.141189e2 * c152 + ( 6.1977 * c148)  / 4. + 3.3662 * c154 * c150 + 0.62517 * 2 * c37 * c150) ;
            const double c156 =  - c155;
            const double c157 = std::pow(c40, 2);
            const double c158 = c156 / c157;
            const double c159 = c41 + 1;
            const double c160 = c158 / c159;
            const double c161 = 0.0310907 * ( c42 * c149 + c36 * c160) ;
            const double c162 = c43 + rhoa * c161;
            const double c163 = std::pow(c45, -2);
            const double c164 = 0.2 * c129;
            const double c165 =  - c163 * c164;
            const double c166 = 0.2 * ( c46 * c129 + c5 * c165) ;
            const double c167 = 2 * c47 * c166;
            const double c168 = std::pow(c16, 2);
            const double c169 = 3 * c168 * c141;
            const double c170 = 4 * c49 * c141;
            const double c171 =  - 1.855 * c167 - 5.668 * c141 - 0.20497e2 * ( c48 * c169 + c49 * c167)  - 0.20364e2 * ( c48 * c170 + c50 * c167) ;
            const double c172 = 2 * rhob;
            const double c173 = std::pow(c70, 2);
            const double c174 = c172 / c173;
            const double c175 = -2 * rhob;
            const double c176 = c175 / c173;
            const double c177 = c72 * c174 + c71 * c176;
            const double c178 = 2 * c74 * c174;
            const double c179 = c76 * c177 + c73 * c178;
            const double c180 = c34 * std::pow(c79, c143);
            const double c181 = std::pow(c78, 2);
            const double c182 = c145 / c181;
            const double c183 = c180 * c182;
            const double c184 = ( 0.11125 * c183)  / 4.;
            const double c185 = c183 / 4.;
            const double c186 = 2 * c83;
            const double c187 = c185 / c186;
            const double c188 = c39 * std::pow(c82, c153);
            const double c189 = c188 * c185;
            const double c190 = 2 * c82 * c185;
            const double c191 = 0.0337738 * ( 10.357 * c187 + ( 3.6231 * c183)  / 4. + 0.88026 * c189 + 0.49671 * c190) ;
            const double c192 =  - c191;
            const double c193 = std::pow(c86, 2);
            const double c194 = c192 / c193;
            const double c195 = c87 + 1;
            const double c196 = c194 / c195;
            const double c197 = c88 * c184 + c81 * c196;
            const double c198 = c92 * c197;
            const double c199 = c1 * std::pow(c90, c125);
            const double c200 = 1.9999999999999998 * rhob;
            const double c201 = c200 / c173;
            const double c202 = c1 * std::pow(c91, c125);
            const double c203 = -1.9999999999999998 * rhob;
            const double c204 = c203 / c173;
            const double c205 = c199 * c201 + c202 * c204;
            const double c206 = 0.0337738 * ( c198 + c89 * c205) ;
            const double c207 = ( 0.2137 * c183)  / 4.;
            const double c208 = 0.0621814 * ( 7.5957 * c187 + ( 3.5876 * c183)  / 4. + 1.6382 * c189 + 0.49294 * c190) ;
            const double c209 =  - c208;
            const double c210 = std::pow(c97, 2);
            const double c211 = c209 / c210;
            const double c212 = c98 + 1;
            const double c213 = c211 / c212;
            const double c214 = 0.0621814 * ( c99 * c207 + c96 * c213) ;
            const double c215 = std::pow(c74, 3);
            const double c216 = 4 * c215 * c174;
            const double c217 = ( 0.20548 * c183)  / 4.;
            const double c218 = 0.0310907 * ( 0.141189e2 * c187 + ( 6.1977 * c183)  / 4. + 3.3662 * c189 + 0.62517 * c190) ;
            const double c219 =  - c218;
            const double c220 = std::pow(c103, 2);
            const double c221 = c219 / c220;
            const double c222 = c104 + 1;
            const double c223 = c221 / c222;
            const double c224 = c214 - 0.0310907 * ( c105 * c217 + c102 * c223) ;
            const double c225 = c92 * c224;
            const double c226 = c225 + c106 * c205;
            const double c227 = ( c93 * c179 + c77 * c206)  / c95 - c214 + ( c107 * c216 + c101 * c226)  / c108;
            const double c228 = c109 + c70 * c227 + c162;
            const double c229 = std::pow(c112, -2);
            const double c230 = 0.006 * c129;
            const double c231 = c230 / 2;
            const double c232 =  - c229 * c231;
            const double c233 = c111 * c232 + c113 * c230;
            const double c234 = c233 / 2;
            const double c235 = 4.5577998723455969 * c137;
            const double c236 = 2 * c26 * c137;
            const double c237 = c235 - c236;
            const double c238 = std::pow(c119, -2);
            const double c239 = c235 + c236;
            const double c240 =  - c238 * c239;
            const double c241 = c120 * c237 + c118 * c240;
            const double c242 = std::pow(c121, 2);
            const double c243 = 3 * c242 * c241;
            const double c244 = 2 * c115 * c234;
            const double c245 = ( 1.573 * c233)  / 2 - 6.298 * 3 * c123 * c234 + 2.535 * c241 - 6.427 * ( c123 * c243 + c122 * c244) ;
            const double c246 = c1 * std::pow(rhob, c125);
            const double c247 = c3 * std::pow(rhob, c127);
            const double c248 = gammabb * c247;
            const double c249 = std::pow(c21, -2);
            const double c250 = 0.004 * c248;
            const double c251 =  - c249 * c250;
            const double c252 = c22 * c248 + c20 * c251;
            const double c253 = 0.004 * c252;
            const double c254 = c10 * std::pow(rhob, c135);
            const double c255 = taub * c254;
            const double c256 =  - c255;
            const double c257 = std::pow(c28, -2);
            const double c258 =  - c257 * c255;
            const double c259 = c29 * c256 + c27 * c258;
            const double c260 = 0.005232 * c252 + 1.901 * 2 * c24 * c253 + 0.416 * c259 + 3.07 * ( c24 * c259 + c30 * c253) ;
            const double c261 = c34 * std::pow(c53, c143);
            const double c262 = std::pow(c52, 2);
            const double c263 = c145 / c262;
            const double c264 = c261 * c263;
            const double c265 = ( 0.20548 * c264)  / 4.;
            const double c266 = c264 / 4.;
            const double c267 = 2 * c57;
            const double c268 = c266 / c267;
            const double c269 = c39 * std::pow(c56, c153);
            const double c270 = 0.0310907 * ( 0.141189e2 * c268 + ( 6.1977 * c264)  / 4. + 3.3662 * c269 * c266 + 0.62517 * 2 * c56 * c266) ;
            const double c271 =  - c270;
            const double c272 = std::pow(c58, 2);
            const double c273 = c271 / c272;
            const double c274 = c59 + 1;
            const double c275 = c273 / c274;
            const double c276 = 0.0310907 * ( c60 * c265 + c55 * c275) ;
            const double c277 = c61 + rhob * c276;
            const double c278 = std::pow(c63, -2);
            const double c279 = 0.2 * c248;
            const double c280 =  - c278 * c279;
            const double c281 = 0.2 * ( c64 * c248 + c20 * c280) ;
            const double c282 = 2 * c65 * c281;
            const double c283 = std::pow(c30, 2);
            const double c284 = 3 * c283 * c259;
            const double c285 = 4 * c67 * c259;
            const double c286 =  - 1.855 * c282 - 5.668 * c259 - 0.20497e2 * ( c66 * c284 + c67 * c282)  - 0.20364e2 * ( c66 * c285 + c68 * c282) ;
            const double c287 = -2 * rhoa;
            const double c288 = c287 / c173;
            const double c289 = 2 * rhoa;
            const double c290 = c289 / c173;
            const double c291 = c72 * c288 + c71 * c290;
            const double c292 = 2 * c74 * c288;
            const double c293 = c76 * c291 + c73 * c292;
            const double c294 = -1.9999999999999998 * rhoa;
            const double c295 = c294 / c173;
            const double c296 = 1.9999999999999998 * rhoa;
            const double c297 = c296 / c173;
            const double c298 = c199 * c295 + c202 * c297;
            const double c299 = 0.0337738 * ( c198 + c89 * c298) ;
            const double c300 = 4 * c215 * c288;
            const double c301 = c225 + c106 * c298;
            const double c302 = ( c93 * c293 + c77 * c299)  / c95 - c214 + ( c107 * c300 + c101 * c301)  / c108;
            const double c303 = c109 + c70 * c302 + c277;
            const double c304 = 0.006 * c248;
            const double c305 = c304 / 2;
            const double c306 =  - c229 * c305;
            const double c307 = c111 * c306 + c113 * c304;
            const double c308 = c307 / 2;
            const double c309 = 4.5577998723455969 * c255;
            const double c310 = 2 * c12 * c255;
            const double c311 = c309 - c310;
            const double c312 = c309 + c310;
            const double c313 =  - c238 * c312;
            const double c314 = c120 * c311 + c118 * c313;
            const double c315 = 3 * c242 * c314;
            const double c316 = 2 * c115 * c308;
            const double c317 = ( 1.573 * c307)  / 2 - 6.298 * 3 * c123 * c308 + 2.535 * c314 - 6.427 * ( c123 * c315 + c122 * c316) ;
            const double c318 = 0.004 * c4;
            const double c319 =  - c130 * c318;
            const double c320 = c7 * c4 + c5 * c319;
            const double c321 = 0.004 * c320;
            const double c322 = 0.005232 * c320 + 1.901 * 2 * c9 * c321 + 3.07 * c16 * c321;
            const double c323 = 0.2 * c4;
            const double c324 =  - c163 * c323;
            const double c325 = 0.2 * ( c46 * c4 + c5 * c324) ;
            const double c326 = 2 * c47 * c325;
            const double c327 =  - 1.855 * c326 - 0.20497e2 * c49 * c326 - 0.20364e2 * c50 * c326;
            const double c328 = 0.006 * c4;
            const double c329 = c328 / 2;
            const double c330 =  - c229 * c329;
            const double c331 = c111 * c330 + c113 * c328;
            const double c332 = c331 / 2;
            const double c333 = 2 * c115 * c332;
            const double c334 = ( 1.573 * c331)  / 2 - 6.298 * 3 * c123 * c332 - 6.427 * c122 * c333;
            const double c335 = 0.004 * c19;
            const double c336 =  - c249 * c335;
            const double c337 = c22 * c19 + c20 * c336;
            const double c338 = 0.004 * c337;
            const double c339 = 0.005232 * c337 + 1.901 * 2 * c24 * c338 + 3.07 * c30 * c338;
            const double c340 = 0.2 * c19;
            const double c341 =  - c278 * c340;
            const double c342 = 0.2 * ( c64 * c19 + c20 * c341) ;
            const double c343 = 2 * c65 * c342;
            const double c344 =  - 1.855 * c343 - 0.20497e2 * c67 * c343 - 0.20364e2 * c68 * c343;
            const double c345 = 0.006 * c19;
            const double c346 = c345 / 2;
            const double c347 =  - c229 * c346;
            const double c348 = c111 * c347 + c113 * c345;
            const double c349 = c348 / 2;
            const double c350 = 2 * c115 * c349;
            const double c351 = ( 1.573 * c348)  / 2 - 6.298 * 3 * c123 * c349 - 6.427 * c122 * c350;
            const double c352 =  - c11;
            const double c353 =  - c139 * c11;
            const double c354 = c15 * c352 + c13 * c353;
            const double c355 = 0.416 * c354 + 3.07 * c9 * c354;
            const double c356 = 3 * c168 * c354;
            const double c357 = 4 * c49 * c354;
            const double c358 =  - 5.668 * c354 - 0.20497e2 * c48 * c356 - 0.20364e2 * c48 * c357;
            const double c359 = 4.5577998723455969 * c11;
            const double c360 = 2 * c26 * c11;
            const double c361 = c359 - c360;
            const double c362 = c359 + c360;
            const double c363 =  - c238 * c362;
            const double c364 = c120 * c361 + c118 * c363;
            const double c365 = 3 * c242 * c364;
            const double c366 = 2.535 * c364 - 6.427 * c123 * c365;
            const double c367 =  - c25;
            const double c368 =  - c257 * c25;
            const double c369 = c29 * c367 + c27 * c368;
            const double c370 = 0.416 * c369 + 3.07 * c24 * c369;
            const double c371 = 3 * c283 * c369;
            const double c372 = 4 * c67 * c369;
            const double c373 =  - 5.668 * c369 - 0.20497e2 * c66 * c371 - 0.20364e2 * c66 * c372;
            const double c374 = 4.5577998723455969 * c25;
            const double c375 = 2 * c12 * c25;
            const double c376 = c374 - c375;
            const double c377 = c374 + c375;
            const double c378 =  - c238 * c377;
            const double c379 = c120 * c376 + c118 * c378;
            const double c380 = 3 * c242 * c379;
            const double c381 = 2.535 * c379 - 6.427 * c123 * c380;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c17 * c126 + c2 * c142)  : 0.) + (rhoa >= eps ?  - ( c51 * c162 + c44 * c171)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c124 * c228 + c110 * c245 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c31 * c246 + c18 * c260)  : 0.) + (rhob >= eps ?  - ( c69 * c277 + c62 * c286)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c124 * c303 + c110 * c317 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c322 : 0.) + (rhoa >= eps ?  - c44 * c327 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c334 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c18 * c339 : 0.) + (rhob >= eps ?  - c62 * c344 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c351 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c355 : 0.) + (rhoa >= eps ?  - c44 * c358 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c366 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c18 * c370 : 0.) + (rhob >= eps ?  - c62 * c373 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c381 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c382 = c125 - 1;
            const double c383 = c127 - 1;
            const double c384 = gammaaa * c3 * c127 * std::pow(rhoa, c383);
            const double c385 = std::pow(c6, -3);
            const double c386 = c129 * c132 + c7 * c384 + c132 * c129 + c5 * (  - ( c131 * -2 * c385 * c131 + c130 * 0.004 * c384) ) ;
            const double c387 = 0.004 * c386;
            const double c388 = c135 - 1;
            const double c389 = taua * c10 * c135 * std::pow(rhoa, c388);
            const double c390 = std::pow(c14, -3);
            const double c391 = c138 * c140 + c15 * (  - c389)  + c140 * c138 + c13 * (  - ( c137 * -2 * c390 * c137 + c139 * c389) ) ;
            const double c392 = c143 - 1;
            const double c393 = c147 * c34 * c143 * std::pow(c33, c392) * c147 + c144 * (  - 2 * c32 * Pi * c145)  / std::pow(c146, 2);
            const double c394 = c393 / 4.;
            const double c395 = c153 - 1;
            const double c396 = c161 + c161 + rhoa * 0.0310907 * ( c149 * c160 + c42 * ( 0.20548 * c393)  / 4. + c160 * c149 + c36 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c394 / c151 - ( 2 * c152 * c150)  / std::pow(c151, 2))  + ( 6.1977 * c393)  / 4. + 3.3662 * ( c150 * c39 * c153 * std::pow(c37, c395) * c150 + c154 * c394)  + 0.62517 * 2 * ( std::pow(c150, 2) + c37 * c394) ) )  / c157 - ( 2 * c40 * c155 * c156)  / std::pow(c157, 2))  / c159 - std::pow(c158, 2) / std::pow(c159, 2)) ) ;
            const double c397 = std::pow(c45, -3);
            const double c398 = 2 * ( std::pow(c166, 2) + c47 * 0.2 * ( c129 * c165 + c46 * c384 + c165 * c129 + c5 * (  - ( c164 * -2 * c397 * c164 + c163 * 0.2 * c384) ) ) ) ;
            const double c399 = 2 * c70;
            const double c400 = c399 * c172;
            const double c401 = std::pow(c173, 2);
            const double c402 = (  - c400)  / c401;
            const double c403 = c399 * c175;
            const double c404 = c182 * c34 * c143 * std::pow(c79, c392) * c182 + c180 * (  - 2 * c78 * Pi * c145)  / std::pow(c181, 2);
            const double c405 = c404 / 4.;
            const double c406 = c405 / c186 - ( 2 * c187 * c185)  / std::pow(c186, 2);
            const double c407 = c185 * c39 * c153 * std::pow(c82, c395) * c185 + c188 * c405;
            const double c408 = 2 * ( std::pow(c185, 2) + c82 * c405) ;
            const double c409 = c92 * ( c184 * c196 + c88 * ( 0.11125 * c404)  / 4. + c196 * c184 + c81 * ( ( (  - 0.0337738 * ( 10.357 * c406 + ( 3.6231 * c404)  / 4. + 0.88026 * c407 + 0.49671 * c408) )  / c193 - ( 2 * c86 * c191 * c192)  / std::pow(c193, 2))  / c195 - std::pow(c194, 2) / std::pow(c195, 2)) ) ;
            const double c410 = c205 * c197;
            const double c411 = c125 * std::pow(c90, c382);
            const double c412 = c399 * c200;
            const double c413 = c125 * std::pow(c91, c382);
            const double c414 = c399 * c203;
            const double c415 = c201 * c1 * c411 * c201 + c199 * (  - c412)  / c401 + c204 * c1 * c413 * c204 + c202 * (  - c414)  / c401;
            const double c416 = 0.0621814 * ( c207 * c213 + c99 * ( 0.2137 * c404)  / 4. + c213 * c207 + c96 * ( ( (  - 0.0621814 * ( 7.5957 * c406 + ( 3.5876 * c404)  / 4. + 1.6382 * c407 + 0.49294 * c408) )  / c210 - ( 2 * c97 * c208 * c209)  / std::pow(c210, 2))  / c212 - std::pow(c211, 2) / std::pow(c212, 2)) ) ;
            const double c417 = c92 * ( c416 - 0.0310907 * ( c217 * c223 + c105 * ( 0.20548 * c404)  / 4. + c223 * c217 + c102 * ( ( (  - 0.0310907 * ( 0.141189e2 * c406 + ( 6.1977 * c404)  / 4. + 3.3662 * c407 + 0.62517 * c408) )  / c220 - ( 2 * c103 * c218 * c219)  / std::pow(c220, 2))  / c222 - std::pow(c221, 2) / std::pow(c222, 2)) ) ) ;
            const double c418 = c205 * c224;
            const double c419 = std::pow(c112, -3);
            const double c420 = 0.006 * c384;
            const double c421 = c232 * c230 + c111 * (  - ( c231 * -2 * c419 * c231 + c229 * c420 / 2) )  + c230 * c232 + c113 * c420;
            const double c422 = c421 / 2;
            const double c423 = 4.5577998723455969 * c389;
            const double c424 = 2 * c26 * c389;
            const double c425 = std::pow(c119, -3);
            const double c426 = c237 * c240 + c120 * ( c423 - c424)  + c240 * c237 + c118 * (  - ( c239 * -2 * c425 * c239 + c238 * ( c423 + c424) ) ) ;
            const double c427 = 2 / c173;
            const double c428 = c427 - c400 / c401;
            const double c429 = c197 * c298 + c409;
            const double c430 = c1 * c411 * c295;
            const double c431 = 1.9999999999999998 / c173;
            const double c432 = c1 * c413 * c297;
            const double c433 = c201 * c430 + c199 * ( c431 - c412 / c401)  + c204 * c432 + c202 * (  - ( c431 + c414 / c401) ) ;
            const double c434 = 3 * c75 * c288;
            const double c435 = c224 * c298 + c417;
            const double c436 = -2 * c419 * c305;
            const double c437 = c232 * c304 + c111 * (  - c231 * c436)  + c230 * c306;
            const double c438 = c437 / 2;
            const double c439 = 2 * c137 * c255;
            const double c440 = -2 * c425 * c312;
            const double c441 = c237 * c313 + c120 * (  - c439)  + c240 * c311 + c118 * (  - ( c239 * c440 + c238 * c439) ) ;
            const double c442 = 2 * c121 * c314;
            const double c443 = -2 * c385 * c318;
            const double c444 = c129 * c319 + c7 * c128 + c132 * c4 + c5 * (  - ( c131 * c443 + c130 * 0.004 * c128) ) ;
            const double c445 = 0.004 * c444;
            const double c446 = -2 * c397 * c323;
            const double c447 = 2 * ( c166 * c325 + c47 * 0.2 * ( c129 * c324 + c46 * c128 + c165 * c4 + c5 * (  - ( c164 * c446 + c163 * 0.2 * c128) ) ) ) ;
            const double c448 = -2 * c419 * c329;
            const double c449 = 0.006 * c128;
            const double c450 = c232 * c328 + c111 * (  - ( c231 * c448 + c229 * c449 / 2) )  + c230 * c330 + c113 * c449;
            const double c451 = c450 / 2;
            const double c452 = -2 * c419 * c346;
            const double c453 = c232 * c345 + c111 * (  - c231 * c452)  + c230 * c347;
            const double c454 = c453 / 2;
            const double c455 = -2 * c390 * c11;
            const double c456 = c138 * c353 + c15 * (  - c136)  + c140 * c352 + c13 * (  - ( c137 * c455 + c139 * c136) ) ;
            const double c457 = 2 * c16 * c354;
            const double c458 = 4.5577998723455969 * c136;
            const double c459 = 2 * c26 * c136;
            const double c460 = -2 * c425 * c362;
            const double c461 = c237 * c363 + c120 * ( c458 - c459)  + c240 * c361 + c118 * (  - ( c239 * c460 + c238 * ( c458 + c459) ) ) ;
            const double c462 = 2 * c121 * c364;
            const double c463 = 2 * c137 * c25;
            const double c464 = -2 * c425 * c377;
            const double c465 = c237 * c378 + c120 * (  - c463)  + c240 * c376 + c118 * (  - ( c239 * c464 + c238 * c463) ) ;
            const double c466 = 2 * c121 * c379;
            const double c467 = gammabb * c3 * c127 * std::pow(rhob, c383);
            const double c468 = std::pow(c21, -3);
            const double c469 = c248 * c251 + c22 * c467 + c251 * c248 + c20 * (  - ( c250 * -2 * c468 * c250 + c249 * 0.004 * c467) ) ;
            const double c470 = 0.004 * c469;
            const double c471 = taub * c10 * c135 * std::pow(rhob, c388);
            const double c472 = std::pow(c28, -3);
            const double c473 = c256 * c258 + c29 * (  - c471)  + c258 * c256 + c27 * (  - ( c255 * -2 * c472 * c255 + c257 * c471) ) ;
            const double c474 = c263 * c34 * c143 * std::pow(c53, c392) * c263 + c261 * (  - 2 * c52 * Pi * c145)  / std::pow(c262, 2);
            const double c475 = c474 / 4.;
            const double c476 = c276 + c276 + rhob * 0.0310907 * ( c265 * c275 + c60 * ( 0.20548 * c474)  / 4. + c275 * c265 + c55 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c475 / c267 - ( 2 * c268 * c266)  / std::pow(c267, 2))  + ( 6.1977 * c474)  / 4. + 3.3662 * ( c266 * c39 * c153 * std::pow(c56, c395) * c266 + c269 * c475)  + 0.62517 * 2 * ( std::pow(c266, 2) + c56 * c475) ) )  / c272 - ( 2 * c58 * c270 * c271)  / std::pow(c272, 2))  / c274 - std::pow(c273, 2) / std::pow(c274, 2)) ) ;
            const double c477 = std::pow(c63, -3);
            const double c478 = 2 * ( std::pow(c281, 2) + c65 * 0.2 * ( c248 * c280 + c64 * c467 + c280 * c248 + c20 * (  - ( c279 * -2 * c477 * c279 + c278 * 0.2 * c467) ) ) ) ;
            const double c479 = (  - c399 * c287)  / c401;
            const double c480 = c295 * c430 + c199 * (  - c399 * c294)  / c401 + c297 * c432 + c202 * (  - c399 * c296)  / c401;
            const double c481 = 0.006 * c467;
            const double c482 = c306 * c304 + c111 * (  - ( c305 * c436 + c229 * c481 / 2) )  + c304 * c306 + c113 * c481;
            const double c483 = c482 / 2;
            const double c484 = 4.5577998723455969 * c471;
            const double c485 = 2 * c12 * c471;
            const double c486 = c311 * c313 + c120 * ( c484 - c485)  + c313 * c311 + c118 * (  - ( c312 * c440 + c238 * ( c484 + c485) ) ) ;
            const double c487 = c306 * c328 + c111 * (  - c305 * c448)  + c304 * c330;
            const double c488 = c487 / 2;
            const double c489 = -2 * c468 * c335;
            const double c490 = c248 * c336 + c22 * c247 + c251 * c19 + c20 * (  - ( c250 * c489 + c249 * 0.004 * c247) ) ;
            const double c491 = 0.004 * c490;
            const double c492 = -2 * c477 * c340;
            const double c493 = 2 * ( c281 * c342 + c65 * 0.2 * ( c248 * c341 + c64 * c247 + c280 * c19 + c20 * (  - ( c279 * c492 + c278 * 0.2 * c247) ) ) ) ;
            const double c494 = 0.006 * c247;
            const double c495 = c306 * c345 + c111 * (  - ( c305 * c452 + c229 * c494 / 2) )  + c304 * c347 + c113 * c494;
            const double c496 = c495 / 2;
            const double c497 = 2 * c255 * c11;
            const double c498 = c311 * c363 + c120 * (  - c497)  + c313 * c361 + c118 * (  - ( c312 * c460 + c238 * c497) ) ;
            const double c499 = -2 * c472 * c25;
            const double c500 = c256 * c368 + c29 * (  - c254)  + c258 * c367 + c27 * (  - ( c255 * c499 + c257 * c254) ) ;
            const double c501 = 2 * c30 * c369;
            const double c502 = 4.5577998723455969 * c254;
            const double c503 = 2 * c12 * c254;
            const double c504 = c311 * c378 + c120 * ( c502 - c503)  + c313 * c376 + c118 * (  - ( c312 * c464 + c238 * ( c502 + c503) ) ) ;
            const double c505 = c4 * c319 + c319 * c4 + c5 * (  - c318 * c443) ;
            const double c506 = 0.004 * c505;
            const double c507 = 2 * ( std::pow(c325, 2) + c47 * 0.2 * ( c4 * c324 + c324 * c4 + c5 * (  - c323 * c446) ) ) ;
            const double c508 = c330 * c328 + c111 * (  - c329 * c448)  + c328 * c330;
            const double c509 = c508 / 2;
            const double c510 = c330 * c345 + c111 * (  - c329 * c452)  + c328 * c347;
            const double c511 = c510 / 2;
            const double c512 = c19 * c336 + c336 * c19 + c20 * (  - c335 * c489) ;
            const double c513 = 0.004 * c512;
            const double c514 = 2 * ( std::pow(c342, 2) + c65 * 0.2 * ( c19 * c341 + c341 * c19 + c20 * (  - c340 * c492) ) ) ;
            const double c515 = c347 * c345 + c111 * (  - c346 * c452)  + c345 * c347;
            const double c516 = c515 / 2;
            const double c517 = c352 * c353 + c353 * c352 + c13 * (  - c11 * c455) ;
            const double c518 = c361 * c363 + c363 * c361 + c118 * (  - c362 * c460) ;
            const double c519 = 2 * c11 * c25;
            const double c520 = c361 * c378 + c120 * (  - c519)  + c363 * c376 + c118 * (  - ( c362 * c464 + c238 * c519) ) ;
            const double c521 = c367 * c368 + c368 * c367 + c27 * (  - c25 * c499) ;
            const double c522 = c376 * c378 + c378 * c376 + c118 * (  - c377 * c464) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c126 * c142 + c17 * c1 * c125 * std::pow(rhoa, c382) + c142 * c126 + c2 * ( 0.005232 * c386 + 1.901 * 2 * ( std::pow(c134, 2) + c9 * c387)  + 0.416 * c391 + 3.07 * ( c141 * c134 + c9 * c391 + c134 * c141 + c16 * c387) ) )  : 0.) + (rhoa >= eps ?  - ( c162 * c171 + c51 * c396 + c171 * c162 + c44 * (  - 1.855 * c398 - 5.668 * c391 - 0.20497e2 * ( c169 * c167 + c48 * 3 * ( c141 * 2 * c16 * c141 + c168 * c391)  + c167 * c169 + c49 * c398)  - 0.20364e2 * ( c170 * c167 + c48 * 4 * ( c141 * c169 + c49 * c391)  + c167 * c170 + c50 * c398) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c228 * c245 + c124 * ( c227 + c227 + c70 * ( ( c179 * c206 + c93 * ( c177 * c178 + c76 * ( c174 * c176 + c72 * c402 + c176 * c174 + c71 * (  - c403)  / c401)  + c178 * c177 + c73 * 2 * ( std::pow(c174, 2) + c74 * c402) )  + c206 * c179 + c77 * 0.0337738 * ( c197 * c205 + c409 + c410 + c89 * c415) )  / c95 - c416 + ( c216 * c226 + c107 * 4 * ( c174 * 3 * c75 * c174 + c215 * c402)  + c226 * c216 + c101 * ( c224 * c205 + c417 + c418 + c106 * c415) )  / c108)  + c396)  + c245 * c228 + c110 * ( ( 1.573 * c421)  / 2 - 6.298 * 3 * ( c234 * c244 + c123 * c422)  + 2.535 * c426 - 6.427 * ( c243 * c244 + c123 * 3 * ( c241 * 2 * c121 * c241 + c242 * c426)  + c244 * c243 + c122 * 2 * ( std::pow(c234, 2) + c115 * c422) ) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c228 * c317 + c124 * ( c302 + c227 + c70 * ( ( c179 * c299 + c93 * ( c177 * c292 + c76 * ( c174 * c290 + c72 * c428 + c176 * c288 + c71 * (  - ( c427 + c403 / c401) ) )  + c178 * c291 + c73 * 2 * ( c174 * c288 + c74 * c428) )  + c206 * c293 + c77 * 0.0337738 * ( c429 + c410 + c89 * c433) )  / c95 - c416 + ( c216 * c301 + c107 * 4 * ( c174 * c434 + c215 * c428)  + c226 * c300 + c101 * ( c435 + c418 + c106 * c433) )  / c108) )  + c245 * c303 + c110 * ( ( 1.573 * c437)  / 2 - 6.298 * 3 * ( c234 * c316 + c123 * c438)  + 2.535 * c441 - 6.427 * ( c243 * c316 + c123 * 3 * ( c241 * c442 + c242 * c441)  + c244 * c315 + c122 * 2 * ( c234 * c308 + c115 * c438) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c126 * c322 + c2 * ( 0.005232 * c444 + 1.901 * 2 * ( c134 * c321 + c9 * c445)  + 3.07 * ( c141 * c321 + c16 * c445) ) )  : 0.) + (rhoa >= eps ?  - ( c162 * c327 + c44 * (  - 1.855 * c447 - 0.20497e2 * ( c169 * c326 + c49 * c447)  - 0.20364e2 * ( c170 * c326 + c50 * c447) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c228 * c334 + c110 * ( ( 1.573 * c450)  / 2 - 6.298 * 3 * ( c234 * c333 + c123 * c451)  - 6.427 * ( c243 * c333 + c122 * 2 * ( c234 * c332 + c115 * c451) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c228 * c351 + c110 * ( ( 1.573 * c453)  / 2 - 6.298 * 3 * ( c234 * c350 + c123 * c454)  - 6.427 * ( c243 * c350 + c122 * 2 * ( c234 * c349 + c115 * c454) ) )  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c126 * c355 + c2 * ( 0.416 * c456 + 3.07 * ( c9 * c456 + c134 * c354) ) )  : 0.) + (rhoa >= eps ?  - ( c162 * c358 + c44 * (  - 5.668 * c456 - 0.20497e2 * ( c48 * 3 * ( c141 * c457 + c168 * c456)  + c167 * c356)  - 0.20364e2 * ( c48 * 4 * ( c141 * c356 + c49 * c456)  + c167 * c357) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c228 * c366 + c110 * ( 2.535 * c461 - 6.427 * ( c123 * 3 * ( c241 * c462 + c242 * c461)  + c244 * c365) )  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c228 * c381 + c110 * ( 2.535 * c465 - 6.427 * ( c123 * 3 * ( c241 * c466 + c242 * c465)  + c244 * c380) )  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c246 * c260 + c31 * c1 * c125 * std::pow(rhob, c382) + c260 * c246 + c18 * ( 0.005232 * c469 + 1.901 * 2 * ( std::pow(c253, 2) + c24 * c470)  + 0.416 * c473 + 3.07 * ( c259 * c253 + c24 * c473 + c253 * c259 + c30 * c470) ) )  : 0.) + (rhob >= eps ?  - ( c277 * c286 + c69 * c476 + c286 * c277 + c62 * (  - 1.855 * c478 - 5.668 * c473 - 0.20497e2 * ( c284 * c282 + c66 * 3 * ( c259 * 2 * c30 * c259 + c283 * c473)  + c282 * c284 + c67 * c478)  - 0.20364e2 * ( c285 * c282 + c66 * 4 * ( c259 * c284 + c67 * c473)  + c282 * c285 + c68 * c478) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c303 * c317 + c124 * ( c302 + c302 + c70 * ( ( c293 * c299 + c93 * ( c291 * c292 + c76 * ( c288 * c290 + c72 * c479 + c290 * c288 + c71 * (  - c399 * c289)  / c401)  + c292 * c291 + c73 * 2 * ( std::pow(c288, 2) + c74 * c479) )  + c299 * c293 + c77 * 0.0337738 * ( c429 + c298 * c197 + c89 * c480) )  / c95 - c416 + ( c300 * c301 + c107 * 4 * ( c288 * c434 + c215 * c479)  + c301 * c300 + c101 * ( c435 + c298 * c224 + c106 * c480) )  / c108)  + c476)  + c317 * c303 + c110 * ( ( 1.573 * c482)  / 2 - 6.298 * 3 * ( c308 * c316 + c123 * c483)  + 2.535 * c486 - 6.427 * ( c315 * c316 + c123 * 3 * ( c314 * c442 + c242 * c486)  + c316 * c315 + c122 * 2 * ( std::pow(c308, 2) + c115 * c483) ) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c303 * c334 + c110 * ( ( 1.573 * c487)  / 2 - 6.298 * 3 * ( c308 * c333 + c123 * c488)  - 6.427 * ( c315 * c333 + c122 * 2 * ( c308 * c332 + c115 * c488) ) )  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c246 * c339 + c18 * ( 0.005232 * c490 + 1.901 * 2 * ( c253 * c338 + c24 * c491)  + 3.07 * ( c259 * c338 + c30 * c491) ) )  : 0.) + (rhob >= eps ?  - ( c277 * c344 + c62 * (  - 1.855 * c493 - 0.20497e2 * ( c284 * c343 + c67 * c493)  - 0.20364e2 * ( c285 * c343 + c68 * c493) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c303 * c351 + c110 * ( ( 1.573 * c495)  / 2 - 6.298 * 3 * ( c308 * c350 + c123 * c496)  - 6.427 * ( c315 * c350 + c122 * 2 * ( c308 * c349 + c115 * c496) ) )  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c303 * c366 + c110 * ( 2.535 * c498 - 6.427 * ( c123 * 3 * ( c314 * c462 + c242 * c498)  + c316 * c365) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c246 * c370 + c18 * ( 0.416 * c500 + 3.07 * ( c24 * c500 + c253 * c369) ) )  : 0.) + (rhob >= eps ?  - ( c277 * c373 + c62 * (  - 5.668 * c500 - 0.20497e2 * ( c66 * 3 * ( c259 * c501 + c283 * c500)  + c282 * c371)  - 0.20364e2 * ( c66 * 4 * ( c259 * c371 + c67 * c500)  + c282 * c372) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c303 * c381 + c110 * ( 2.535 * c504 - 6.427 * ( c123 * 3 * ( c314 * c466 + c242 * c504)  + c316 * c380) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( 0.005232 * c505 + 1.901 * 2 * ( std::pow(c321, 2) + c9 * c506)  + 3.07 * c16 * c506)  : 0.) + (rhoa >= eps ?  - c44 * (  - 1.855 * c507 - 0.20497e2 * c49 * c507 - 0.20364e2 * c50 * c507)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( ( 1.573 * c508)  / 2 - 6.298 * 3 * ( c332 * c333 + c123 * c509)  - 6.427 * c122 * 2 * ( std::pow(c332, 2) + c115 * c509) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c110 * ( ( 1.573 * c510)  / 2 - 6.298 * 3 * ( c332 * c350 + c123 * c511)  - 6.427 * c122 * 2 * ( c332 * c349 + c115 * c511) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * 3.07 * c321 * c354 : 0.) + (rhoa >= eps ?  - c44 * (  - 0.20497e2 * c326 * c356 - 0.20364e2 * c326 * c357)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * (  - 6.427 * c333 * c365)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c110 * (  - 6.427 * c333 * c380)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c18 * ( 0.005232 * c512 + 1.901 * 2 * ( std::pow(c338, 2) + c24 * c513)  + 3.07 * c30 * c513)  : 0.) + (rhob >= eps ?  - c62 * (  - 1.855 * c514 - 0.20497e2 * c67 * c514 - 0.20364e2 * c68 * c514)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( ( 1.573 * c515)  / 2 - 6.298 * 3 * ( c349 * c350 + c123 * c516)  - 6.427 * c122 * 2 * ( std::pow(c349, 2) + c115 * c516) )  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c110 * (  - 6.427 * c350 * c365)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c18 * 3.07 * c338 * c369 : 0.) + (rhob >= eps ?  - c62 * (  - 0.20497e2 * c343 * c371 - 0.20364e2 * c343 * c372)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * (  - 6.427 * c350 * c380)  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * ( 0.416 * c517 + 3.07 * c9 * c517)  : 0.) + (rhoa >= eps ?  - c44 * (  - 5.668 * c517 - 0.20497e2 * c48 * 3 * ( c354 * c457 + c168 * c517)  - 0.20364e2 * c48 * 4 * ( c354 * c356 + c49 * c517) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( 2.535 * c518 - 6.427 * c123 * 3 * ( c364 * c462 + c242 * c518) )  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c110 * ( 2.535 * c520 - 6.427 * c123 * 3 * ( c364 * c466 + c242 * c520) )  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c18 * ( 0.416 * c521 + 3.07 * c24 * c521)  : 0.) + (rhob >= eps ?  - c62 * (  - 5.668 * c521 - 0.20497e2 * c66 * 3 * ( c369 * c501 + c283 * c521)  - 0.20364e2 * c66 * 4 * ( c369 * c371 + c67 * c521) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( 2.535 * c522 - 6.427 * c123 * 3 * ( c379 * c466 + c242 * c522) )  : 0.) : 0.);


            return result;
        }
    }
}

