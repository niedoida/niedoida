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
            const double c13 = c12 + 4.5577998723455969;
            const double c14 = 9.1155997446911939 * std::pow(c13, -1) - 1;
            const double c15 = 0.005232 * c8 + 1.901 * std::pow(c9, 2) + 0.416 * c14 + 3.070 * c14 * c9 + 1.;
            const double c16 = std::pow(rhob, c1);
            const double c17 = std::pow(rhob, c3);
            const double c18 = gammabb * c17;
            const double c19 = 0.004 * c18 + 1;
            const double c20 = std::pow(c19, -1);
            const double c21 = c18 * c20;
            const double c22 = 0.004 * c21;
            const double c23 = std::pow(rhob, c10);
            const double c24 = taub * c23;
            const double c25 = c24 + 4.5577998723455969;
            const double c26 = 9.1155997446911939 * std::pow(c25, -1) - 1;
            const double c27 = 0.005232 * c21 + 1.901 * std::pow(c22, 2) + 0.416 * c26 + 3.070 * c26 * c22 + 1.;
            const double c28 = Pi * rhoa;
            const double c29 = 48. / c28;
            const double c30 = 1. / 3.;
            const double c31 = std::pow(c29, c30);
            const double c32 = ( 0.20548 * c31)  / 4. + 1;
            const double c33 = c31 / 4.;
            const double c34 = std::sqrt(c33);
            const double c35 = 3. / 2.;
            const double c36 = 0.0310907 * ( 14.1189 * c34 + ( 6.1977 * c31)  / 4. + 3.3662 * std::pow(c33, c35) + 0.62517 * std::pow(c33, 2)) ;
            const double c37 = 1. / c36;
            const double c38 = std::log1p(c37);
            const double c39 = 0.0310907 * c32 * c38;
            const double c40 = rhoa * c39;
            const double c41 = 0.2 * c5 + 1;
            const double c42 = std::pow(c41, -1);
            const double c43 = 0.2 * c5 * c42;
            const double c44 = std::pow(c43, 2);
            const double c45 = std::pow(c14, 3);
            const double c46 = std::pow(c14, 4);
            const double c47 = 1. - 1.855 * c44 - 5.668 * c14 - 20.497 * c45 * c44 - 20.364 * c46 * c44;
            const double c48 = Pi * rhob;
            const double c49 = 48. / c48;
            const double c50 = std::pow(c49, c30);
            const double c51 = ( 0.20548 * c50)  / 4. + 1;
            const double c52 = c50 / 4.;
            const double c53 = std::sqrt(c52);
            const double c54 = 0.0310907 * ( 14.1189 * c53 + ( 6.1977 * c50)  / 4. + 3.3662 * std::pow(c52, c35) + 0.62517 * std::pow(c52, 2)) ;
            const double c55 = 1. / c54;
            const double c56 = std::log1p(c55);
            const double c57 = 0.0310907 * c51 * c56;
            const double c58 = rhob * c57;
            const double c59 = 0.2 * c18 + 1;
            const double c60 = std::pow(c59, -1);
            const double c61 = 0.2 * c18 * c60;
            const double c62 = std::pow(c61, 2);
            const double c63 = std::pow(c26, 3);
            const double c64 = std::pow(c26, 4);
            const double c65 = 1. - 1.855 * c62 - 5.668 * c26 - 20.497 * c63 * c62 - 20.364 * c64 * c62;
            const double c66 = rhoa + rhob;
            const double c67 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c68 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c69 = c67 * c68;
            const double c70 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c71 = std::pow(c70, 2);
            const double c72 = c71 + 1;
            const double c73 = c69 * c72;
            const double c74 = Pi * c66;
            const double c75 = 48. / c74;
            const double c76 = std::pow(c75, c30);
            const double c77 = ( 0.11125 * c76)  / 4. + 1;
            const double c78 = c76 / 4.;
            const double c79 = std::sqrt(c78);
            const double c80 = std::pow(c78, c35);
            const double c81 = std::pow(c78, 2);
            const double c82 = 0.0337738 * ( 10.357 * c79 + ( 3.6231 * c76)  / 4. + 0.88026 * c80 + 0.49671 * c81) ;
            const double c83 = 1. / c82;
            const double c84 = std::log1p(c83);
            const double c85 = c77 * c84;
            const double c86 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c87 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c88 = std::pow(c86, c1) + std::pow(c87, c1) - 2.;
            const double c89 = 0.0337738 * c85 * c88;
            const double c90 = std::pow(2., c30) - 1.;
            const double c91 = 3.4198418683227306 * c90;
            const double c92 = ( 0.21370 * c76)  / 4. + 1;
            const double c93 = 0.0621814 * ( 7.5957 * c79 + ( 3.5876 * c76)  / 4. + 1.6382 * c80 + 0.49294 * c81) ;
            const double c94 = 1. / c93;
            const double c95 = std::log1p(c94);
            const double c96 = 0.0621814 * c92 * c95;
            const double c97 = std::pow(c70, 4);
            const double c98 = ( 0.20548 * c76)  / 4. + 1;
            const double c99 = 0.0310907 * ( 14.1189 * c79 + ( 6.1977 * c76)  / 4. + 3.3662 * c80 + 0.62517 * c81) ;
            const double c100 = 1. / c99;
            const double c101 = std::log1p(c100);
            const double c102 = c96 - 0.0310907 * c98 * c101;
            const double c103 = c102 * c88;
            const double c104 = 2. * c90;
            const double c105 = ( c73 * c89)  / c91 - c96 + ( c97 * c103)  / c104;
            const double c106 = c66 * c105 + c40 + c58;
            const double c107 = 0.006 * ( c5 + c18) ;
            const double c108 = c107 / 2 + 1;
            const double c109 = std::pow(c108, -1);
            const double c110 = c109 * c107;
            const double c111 = c110 / 2;
            const double c112 = ( 4.5577998723455969 * ( c12 + c24)  - 2 * c12 * c24)  * std::pow(4.5577998723455969 * ( c12 + c24)  + 2 * c12 * c24, -1);
            const double c113 = std::pow(c112, 3);
            const double c114 = std::pow(c111, 2);
            const double c115 = ( 1.573 * c110)  / 2 - 6.298 * std::pow(c111, 3) + 2.535 * c112 - 6.427 * c113 * c114 + 1.;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c15 : 0.) + (rhob >= eps ? -0.9305257363491 * c16 * c27 : 0.) + (rhoa >= eps ?  - c40 * c47 : 0.) + (rhob >= eps ?  - c58 * c65 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c115 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c116 = c1 - 1;
            const double c117 = c1 * std::pow(rhoa, c116);
            const double c118 = c3 - 1;
            const double c119 = c3 * std::pow(rhoa, c118);
            const double c120 = gammaaa * c119;
            const double c121 = std::pow(c6, -2);
            const double c122 = 0.004 * c120;
            const double c123 =  - c121 * c122;
            const double c124 = c7 * c120 + c5 * c123;
            const double c125 = 0.004 * c124;
            const double c126 = std::pow(c13, -2);
            const double c127 = c10 - 1;
            const double c128 = c10 * std::pow(rhoa, c127);
            const double c129 = taua * c128;
            const double c130 = 9.1155997446911939 * (  - c126 * c129) ;
            const double c131 = 0.005232 * c124 + 1.901 * 2 * c9 * c125 + 0.416 * c130 + 3.07 * ( c9 * c130 + c14 * c125) ;
            const double c132 = c30 - 1;
            const double c133 = c30 * std::pow(c29, c132);
            const double c134 = -48. * Pi;
            const double c135 = std::pow(c28, 2);
            const double c136 = c134 / c135;
            const double c137 = c133 * c136;
            const double c138 = ( 0.20548 * c137)  / 4.;
            const double c139 = c137 / 4.;
            const double c140 = 2 * c34;
            const double c141 = c139 / c140;
            const double c142 = c35 - 1;
            const double c143 = c35 * std::pow(c33, c142);
            const double c144 = 0.0310907 * ( 0.141189e2 * c141 + ( 6.1977 * c137)  / 4. + 3.3662 * c143 * c139 + 0.62517 * 2 * c33 * c139) ;
            const double c145 =  - c144;
            const double c146 = std::pow(c36, 2);
            const double c147 = c145 / c146;
            const double c148 = c37 + 1;
            const double c149 = c147 / c148;
            const double c150 = 0.0310907 * ( c38 * c138 + c32 * c149) ;
            const double c151 = c39 + rhoa * c150;
            const double c152 = std::pow(c41, -2);
            const double c153 = 0.2 * c120;
            const double c154 =  - c152 * c153;
            const double c155 = 0.2 * ( c42 * c120 + c5 * c154) ;
            const double c156 = 2 * c43 * c155;
            const double c157 = std::pow(c14, 2);
            const double c158 = 3 * c157 * c130;
            const double c159 = 4 * c45 * c130;
            const double c160 =  - 1.855 * c156 - 5.668 * c130 - 0.20497e2 * ( c44 * c158 + c45 * c156)  - 0.20364e2 * ( c44 * c159 + c46 * c156) ;
            const double c161 = 2 * rhob;
            const double c162 = std::pow(c66, 2);
            const double c163 = c161 / c162;
            const double c164 = -2 * rhob;
            const double c165 = c164 / c162;
            const double c166 = c68 * c163 + c67 * c165;
            const double c167 = 2 * c70 * c163;
            const double c168 = c72 * c166 + c69 * c167;
            const double c169 = c30 * std::pow(c75, c132);
            const double c170 = std::pow(c74, 2);
            const double c171 = c134 / c170;
            const double c172 = c169 * c171;
            const double c173 = ( 0.11125 * c172)  / 4.;
            const double c174 = c172 / 4.;
            const double c175 = 2 * c79;
            const double c176 = c174 / c175;
            const double c177 = c35 * std::pow(c78, c142);
            const double c178 = c177 * c174;
            const double c179 = 2 * c78 * c174;
            const double c180 = 0.0337738 * ( 10.357 * c176 + ( 3.6231 * c172)  / 4. + 0.88026 * c178 + 0.49671 * c179) ;
            const double c181 =  - c180;
            const double c182 = std::pow(c82, 2);
            const double c183 = c181 / c182;
            const double c184 = c83 + 1;
            const double c185 = c183 / c184;
            const double c186 = c84 * c173 + c77 * c185;
            const double c187 = c88 * c186;
            const double c188 = c1 * std::pow(c86, c116);
            const double c189 = 1.9999999999999998 * rhob;
            const double c190 = c189 / c162;
            const double c191 = c1 * std::pow(c87, c116);
            const double c192 = -1.9999999999999998 * rhob;
            const double c193 = c192 / c162;
            const double c194 = c188 * c190 + c191 * c193;
            const double c195 = 0.0337738 * ( c187 + c85 * c194) ;
            const double c196 = ( 0.2137 * c172)  / 4.;
            const double c197 = 0.0621814 * ( 7.5957 * c176 + ( 3.5876 * c172)  / 4. + 1.6382 * c178 + 0.49294 * c179) ;
            const double c198 =  - c197;
            const double c199 = std::pow(c93, 2);
            const double c200 = c198 / c199;
            const double c201 = c94 + 1;
            const double c202 = c200 / c201;
            const double c203 = 0.0621814 * ( c95 * c196 + c92 * c202) ;
            const double c204 = std::pow(c70, 3);
            const double c205 = 4 * c204 * c163;
            const double c206 = ( 0.20548 * c172)  / 4.;
            const double c207 = 0.0310907 * ( 0.141189e2 * c176 + ( 6.1977 * c172)  / 4. + 3.3662 * c178 + 0.62517 * c179) ;
            const double c208 =  - c207;
            const double c209 = std::pow(c99, 2);
            const double c210 = c208 / c209;
            const double c211 = c100 + 1;
            const double c212 = c210 / c211;
            const double c213 = c203 - 0.0310907 * ( c101 * c206 + c98 * c212) ;
            const double c214 = c88 * c213;
            const double c215 = c214 + c102 * c194;
            const double c216 = ( c89 * c168 + c73 * c195)  / c91 - c203 + ( c103 * c205 + c97 * c215)  / c104;
            const double c217 = c105 + c66 * c216 + c151;
            const double c218 = std::pow(c108, -2);
            const double c219 = 0.006 * c120;
            const double c220 = c219 / 2;
            const double c221 =  - c218 * c220;
            const double c222 = c107 * c221 + c109 * c219;
            const double c223 = c222 / 2;
            const double c224 = c24 * std::pow(4.5577998723455969 * ( c12 + c24)  + 2 * c12 * c24, -1);
            const double c225 = std::pow(c224, 2);
            const double c226 =  - 18.2311994893823879 * c225 * c129;
            const double c227 = std::pow(c112, 2);
            const double c228 = 3 * c227 * c226;
            const double c229 = 2 * c111 * c223;
            const double c230 = ( 1.573 * c222)  / 2 - 6.298 * 3 * c114 * c223 + 2.535 * c226 - 6.427 * ( c114 * c228 + c113 * c229) ;
            const double c231 = c1 * std::pow(rhob, c116);
            const double c232 = c3 * std::pow(rhob, c118);
            const double c233 = gammabb * c232;
            const double c234 = std::pow(c19, -2);
            const double c235 = 0.004 * c233;
            const double c236 =  - c234 * c235;
            const double c237 = c20 * c233 + c18 * c236;
            const double c238 = 0.004 * c237;
            const double c239 = std::pow(c25, -2);
            const double c240 = c10 * std::pow(rhob, c127);
            const double c241 = taub * c240;
            const double c242 = 9.1155997446911939 * (  - c239 * c241) ;
            const double c243 = 0.005232 * c237 + 1.901 * 2 * c22 * c238 + 0.416 * c242 + 3.07 * ( c22 * c242 + c26 * c238) ;
            const double c244 = c30 * std::pow(c49, c132);
            const double c245 = std::pow(c48, 2);
            const double c246 = c134 / c245;
            const double c247 = c244 * c246;
            const double c248 = ( 0.20548 * c247)  / 4.;
            const double c249 = c247 / 4.;
            const double c250 = 2 * c53;
            const double c251 = c249 / c250;
            const double c252 = c35 * std::pow(c52, c142);
            const double c253 = 0.0310907 * ( 0.141189e2 * c251 + ( 6.1977 * c247)  / 4. + 3.3662 * c252 * c249 + 0.62517 * 2 * c52 * c249) ;
            const double c254 =  - c253;
            const double c255 = std::pow(c54, 2);
            const double c256 = c254 / c255;
            const double c257 = c55 + 1;
            const double c258 = c256 / c257;
            const double c259 = 0.0310907 * ( c56 * c248 + c51 * c258) ;
            const double c260 = c57 + rhob * c259;
            const double c261 = std::pow(c59, -2);
            const double c262 = 0.2 * c233;
            const double c263 =  - c261 * c262;
            const double c264 = 0.2 * ( c60 * c233 + c18 * c263) ;
            const double c265 = 2 * c61 * c264;
            const double c266 = std::pow(c26, 2);
            const double c267 = 3 * c266 * c242;
            const double c268 = 4 * c63 * c242;
            const double c269 =  - 1.855 * c265 - 5.668 * c242 - 0.20497e2 * ( c62 * c267 + c63 * c265)  - 0.20364e2 * ( c62 * c268 + c64 * c265) ;
            const double c270 = -2 * rhoa;
            const double c271 = c270 / c162;
            const double c272 = 2 * rhoa;
            const double c273 = c272 / c162;
            const double c274 = c68 * c271 + c67 * c273;
            const double c275 = 2 * c70 * c271;
            const double c276 = c72 * c274 + c69 * c275;
            const double c277 = -1.9999999999999998 * rhoa;
            const double c278 = c277 / c162;
            const double c279 = 1.9999999999999998 * rhoa;
            const double c280 = c279 / c162;
            const double c281 = c188 * c278 + c191 * c280;
            const double c282 = 0.0337738 * ( c187 + c85 * c281) ;
            const double c283 = 4 * c204 * c271;
            const double c284 = c214 + c102 * c281;
            const double c285 = ( c89 * c276 + c73 * c282)  / c91 - c203 + ( c103 * c283 + c97 * c284)  / c104;
            const double c286 = c105 + c66 * c285 + c260;
            const double c287 = 0.006 * c233;
            const double c288 = c287 / 2;
            const double c289 =  - c218 * c288;
            const double c290 = c107 * c289 + c109 * c287;
            const double c291 = c290 / 2;
            const double c292 = c12 * std::pow(4.5577998723455969 * ( c24 + c12)  + 2 * c24 * c12, -1);
            const double c293 = std::pow(c292, 2);
            const double c294 =  - 18.2311994893823879 * c293 * c241;
            const double c295 = 3 * c227 * c294;
            const double c296 = 2 * c111 * c291;
            const double c297 = ( 1.573 * c290)  / 2 - 6.298 * 3 * c114 * c291 + 2.535 * c294 - 6.427 * ( c114 * c295 + c113 * c296) ;
            const double c298 = 0.004 * c4;
            const double c299 =  - c121 * c298;
            const double c300 = c7 * c4 + c5 * c299;
            const double c301 = 0.004 * c300;
            const double c302 = 0.005232 * c300 + 1.901 * 2 * c9 * c301 + 3.07 * c14 * c301;
            const double c303 = 0.2 * c4;
            const double c304 =  - c152 * c303;
            const double c305 = 0.2 * ( c42 * c4 + c5 * c304) ;
            const double c306 = 2 * c43 * c305;
            const double c307 =  - 1.855 * c306 - 0.20497e2 * c45 * c306 - 0.20364e2 * c46 * c306;
            const double c308 = 0.006 * c4;
            const double c309 = c308 / 2;
            const double c310 =  - c218 * c309;
            const double c311 = c107 * c310 + c109 * c308;
            const double c312 = c311 / 2;
            const double c313 = 2 * c111 * c312;
            const double c314 = ( 1.573 * c311)  / 2 - 6.298 * 3 * c114 * c312 - 6.427 * c113 * c313;
            const double c315 = 0.004 * c17;
            const double c316 =  - c234 * c315;
            const double c317 = c20 * c17 + c18 * c316;
            const double c318 = 0.004 * c317;
            const double c319 = 0.005232 * c317 + 1.901 * 2 * c22 * c318 + 3.07 * c26 * c318;
            const double c320 = 0.2 * c17;
            const double c321 =  - c261 * c320;
            const double c322 = 0.2 * ( c60 * c17 + c18 * c321) ;
            const double c323 = 2 * c61 * c322;
            const double c324 =  - 1.855 * c323 - 0.20497e2 * c63 * c323 - 0.20364e2 * c64 * c323;
            const double c325 = 0.006 * c17;
            const double c326 = c325 / 2;
            const double c327 =  - c218 * c326;
            const double c328 = c107 * c327 + c109 * c325;
            const double c329 = c328 / 2;
            const double c330 = 2 * c111 * c329;
            const double c331 = ( 1.573 * c328)  / 2 - 6.298 * 3 * c114 * c329 - 6.427 * c113 * c330;
            const double c332 = 9.1155997446911939 * (  - c126 * c11) ;
            const double c333 = 0.416 * c332 + 3.07 * c9 * c332;
            const double c334 = 3 * c157 * c332;
            const double c335 = 4 * c45 * c332;
            const double c336 =  - 5.668 * c332 - 0.20497e2 * c44 * c334 - 0.20364e2 * c44 * c335;
            const double c337 =  - 18.2311994893823879 * c225 * c11;
            const double c338 = 3 * c227 * c337;
            const double c339 = 2.535 * c337 - 6.427 * c114 * c338;
            const double c340 = 9.1155997446911939 * (  - c239 * c23) ;
            const double c341 = 0.416 * c340 + 3.07 * c22 * c340;
            const double c342 = 3 * c266 * c340;
            const double c343 = 4 * c63 * c340;
            const double c344 =  - 5.668 * c340 - 0.20497e2 * c62 * c342 - 0.20364e2 * c62 * c343;
            const double c345 =  - 18.2311994893823879 * c293 * c23;
            const double c346 = 3 * c227 * c345;
            const double c347 = 2.535 * c345 - 6.427 * c114 * c346;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c15 * c117 + c2 * c131)  : 0.) + (rhoa >= eps ?  - ( c47 * c151 + c40 * c160)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c115 * c217 + c106 * c230 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c27 * c231 + c16 * c243)  : 0.) + (rhob >= eps ?  - ( c65 * c260 + c58 * c269)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c115 * c286 + c106 * c297 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c302 : 0.) + (rhoa >= eps ?  - c40 * c307 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c314 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c16 * c319 : 0.) + (rhob >= eps ?  - c58 * c324 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c331 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c333 : 0.) + (rhoa >= eps ?  - c40 * c336 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c339 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c16 * c341 : 0.) + (rhob >= eps ?  - c58 * c344 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c347 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c348 = c116 - 1;
            const double c349 = c118 - 1;
            const double c350 = gammaaa * c3 * c118 * std::pow(rhoa, c349);
            const double c351 = std::pow(c6, -3);
            const double c352 = c120 * c123 + c7 * c350 + c123 * c120 + c5 * (  - ( c122 * -2 * c351 * c122 + c121 * 0.004 * c350) ) ;
            const double c353 = 0.004 * c352;
            const double c354 = std::pow(c13, -3);
            const double c355 = c127 - 1;
            const double c356 = taua * c10 * c127 * std::pow(rhoa, c355);
            const double c357 = 9.1155997446911939 * (  - ( c129 * -2 * c354 * c129 + c126 * c356) ) ;
            const double c358 = c132 - 1;
            const double c359 = c136 * c30 * c132 * std::pow(c29, c358) * c136 + c133 * (  - 2 * c28 * Pi * c134)  / std::pow(c135, 2);
            const double c360 = c359 / 4.;
            const double c361 = c142 - 1;
            const double c362 = c150 + c150 + rhoa * 0.0310907 * ( c138 * c149 + c38 * ( 0.20548 * c359)  / 4. + c149 * c138 + c32 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c360 / c140 - ( 2 * c141 * c139)  / std::pow(c140, 2))  + ( 6.1977 * c359)  / 4. + 3.3662 * ( c139 * c35 * c142 * std::pow(c33, c361) * c139 + c143 * c360)  + 0.62517 * 2 * ( std::pow(c139, 2) + c33 * c360) ) )  / c146 - ( 2 * c36 * c144 * c145)  / std::pow(c146, 2))  / c148 - std::pow(c147, 2) / std::pow(c148, 2)) ) ;
            const double c363 = std::pow(c41, -3);
            const double c364 = 2 * ( std::pow(c155, 2) + c43 * 0.2 * ( c120 * c154 + c42 * c350 + c154 * c120 + c5 * (  - ( c153 * -2 * c363 * c153 + c152 * 0.2 * c350) ) ) ) ;
            const double c365 = 2 * c66;
            const double c366 = c365 * c161;
            const double c367 = std::pow(c162, 2);
            const double c368 = (  - c366)  / c367;
            const double c369 = c365 * c164;
            const double c370 = c171 * c30 * c132 * std::pow(c75, c358) * c171 + c169 * (  - 2 * c74 * Pi * c134)  / std::pow(c170, 2);
            const double c371 = c370 / 4.;
            const double c372 = c371 / c175 - ( 2 * c176 * c174)  / std::pow(c175, 2);
            const double c373 = c174 * c35 * c142 * std::pow(c78, c361) * c174 + c177 * c371;
            const double c374 = 2 * ( std::pow(c174, 2) + c78 * c371) ;
            const double c375 = c88 * ( c173 * c185 + c84 * ( 0.11125 * c370)  / 4. + c185 * c173 + c77 * ( ( (  - 0.0337738 * ( 10.357 * c372 + ( 3.6231 * c370)  / 4. + 0.88026 * c373 + 0.49671 * c374) )  / c182 - ( 2 * c82 * c180 * c181)  / std::pow(c182, 2))  / c184 - std::pow(c183, 2) / std::pow(c184, 2)) ) ;
            const double c376 = c194 * c186;
            const double c377 = c116 * std::pow(c86, c348);
            const double c378 = c365 * c189;
            const double c379 = c116 * std::pow(c87, c348);
            const double c380 = c365 * c192;
            const double c381 = c190 * c1 * c377 * c190 + c188 * (  - c378)  / c367 + c193 * c1 * c379 * c193 + c191 * (  - c380)  / c367;
            const double c382 = 0.0621814 * ( c196 * c202 + c95 * ( 0.2137 * c370)  / 4. + c202 * c196 + c92 * ( ( (  - 0.0621814 * ( 7.5957 * c372 + ( 3.5876 * c370)  / 4. + 1.6382 * c373 + 0.49294 * c374) )  / c199 - ( 2 * c93 * c197 * c198)  / std::pow(c199, 2))  / c201 - std::pow(c200, 2) / std::pow(c201, 2)) ) ;
            const double c383 = c88 * ( c382 - 0.0310907 * ( c206 * c212 + c101 * ( 0.20548 * c370)  / 4. + c212 * c206 + c98 * ( ( (  - 0.0310907 * ( 0.141189e2 * c372 + ( 6.1977 * c370)  / 4. + 3.3662 * c373 + 0.62517 * c374) )  / c209 - ( 2 * c99 * c207 * c208)  / std::pow(c209, 2))  / c211 - std::pow(c210, 2) / std::pow(c211, 2)) ) ) ;
            const double c384 = c194 * c213;
            const double c385 = std::pow(c108, -3);
            const double c386 = 0.006 * c350;
            const double c387 = c221 * c219 + c107 * (  - ( c220 * -2 * c385 * c220 + c218 * c386 / 2) )  + c219 * c221 + c109 * c386;
            const double c388 = c387 / 2;
            const double c389 = std::pow(4.5577998723455969 * ( c12 + c24)  + 2 * c12 * c24, -2);
            const double c390 = ( 0. - c24 * ( 2 * c24 + 4.5577998723455969) )  * c389;
            const double c391 =  - 18.2311994893823879 * ( c129 * 2 * c224 * c390 * c129 + c225 * c356) ;
            const double c392 = 2 / c162;
            const double c393 = c392 - c366 / c367;
            const double c394 = c186 * c281 + c375;
            const double c395 = c1 * c377 * c278;
            const double c396 = 1.9999999999999998 / c162;
            const double c397 = c1 * c379 * c280;
            const double c398 = c190 * c395 + c188 * ( c396 - c378 / c367)  + c193 * c397 + c191 * (  - ( c396 + c380 / c367) ) ;
            const double c399 = 3 * c71 * c271;
            const double c400 = c213 * c281 + c383;
            const double c401 = -2 * c385 * c288;
            const double c402 = c221 * c287 + c107 * (  - c220 * c401)  + c219 * c289;
            const double c403 = c402 / 2;
            const double c404 = c12 * c389;
            const double c405 =  - 18.2311994893823879 * c129 * 2 * c224 * 4.5577998723455969 * c404 * c241;
            const double c406 = 2 * c112 * c294;
            const double c407 = -2 * c351 * c298;
            const double c408 = c120 * c299 + c7 * c119 + c123 * c4 + c5 * (  - ( c122 * c407 + c121 * 0.004 * c119) ) ;
            const double c409 = 0.004 * c408;
            const double c410 = -2 * c363 * c303;
            const double c411 = 2 * ( c155 * c305 + c43 * 0.2 * ( c120 * c304 + c42 * c119 + c154 * c4 + c5 * (  - ( c153 * c410 + c152 * 0.2 * c119) ) ) ) ;
            const double c412 = -2 * c385 * c309;
            const double c413 = 0.006 * c119;
            const double c414 = c221 * c308 + c107 * (  - ( c220 * c412 + c218 * c413 / 2) )  + c219 * c310 + c109 * c413;
            const double c415 = c414 / 2;
            const double c416 = -2 * c385 * c326;
            const double c417 = c221 * c325 + c107 * (  - c220 * c416)  + c219 * c327;
            const double c418 = c417 / 2;
            const double c419 = -2 * c354 * c11;
            const double c420 = 9.1155997446911939 * (  - ( c129 * c419 + c126 * c128) ) ;
            const double c421 = 2 * c14 * c332;
            const double c422 = 2 * c224 * c390 * c11;
            const double c423 =  - 18.2311994893823879 * ( c129 * c422 + c225 * c128) ;
            const double c424 = 2 * c112 * c337;
            const double c425 = 2 * c224 * 4.5577998723455969 * c404 * c23;
            const double c426 =  - 18.2311994893823879 * c129 * c425;
            const double c427 = 2 * c112 * c345;
            const double c428 = gammabb * c3 * c118 * std::pow(rhob, c349);
            const double c429 = std::pow(c19, -3);
            const double c430 = c233 * c236 + c20 * c428 + c236 * c233 + c18 * (  - ( c235 * -2 * c429 * c235 + c234 * 0.004 * c428) ) ;
            const double c431 = 0.004 * c430;
            const double c432 = std::pow(c25, -3);
            const double c433 = taub * c10 * c127 * std::pow(rhob, c355);
            const double c434 = 9.1155997446911939 * (  - ( c241 * -2 * c432 * c241 + c239 * c433) ) ;
            const double c435 = c246 * c30 * c132 * std::pow(c49, c358) * c246 + c244 * (  - 2 * c48 * Pi * c134)  / std::pow(c245, 2);
            const double c436 = c435 / 4.;
            const double c437 = c259 + c259 + rhob * 0.0310907 * ( c248 * c258 + c56 * ( 0.20548 * c435)  / 4. + c258 * c248 + c51 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c436 / c250 - ( 2 * c251 * c249)  / std::pow(c250, 2))  + ( 6.1977 * c435)  / 4. + 3.3662 * ( c249 * c35 * c142 * std::pow(c52, c361) * c249 + c252 * c436)  + 0.62517 * 2 * ( std::pow(c249, 2) + c52 * c436) ) )  / c255 - ( 2 * c54 * c253 * c254)  / std::pow(c255, 2))  / c257 - std::pow(c256, 2) / std::pow(c257, 2)) ) ;
            const double c438 = std::pow(c59, -3);
            const double c439 = 2 * ( std::pow(c264, 2) + c61 * 0.2 * ( c233 * c263 + c60 * c428 + c263 * c233 + c18 * (  - ( c262 * -2 * c438 * c262 + c261 * 0.2 * c428) ) ) ) ;
            const double c440 = (  - c365 * c270)  / c367;
            const double c441 = c278 * c395 + c188 * (  - c365 * c277)  / c367 + c280 * c397 + c191 * (  - c365 * c279)  / c367;
            const double c442 = 0.006 * c428;
            const double c443 = c289 * c287 + c107 * (  - ( c288 * c401 + c218 * c442 / 2) )  + c287 * c289 + c109 * c442;
            const double c444 = c443 / 2;
            const double c445 = std::pow(4.5577998723455969 * ( c24 + c12)  + 2 * c24 * c12, -2);
            const double c446 = ( 0. - c12 * ( 2 * c12 + 4.5577998723455969) )  * c445;
            const double c447 =  - 18.2311994893823879 * ( c241 * 2 * c292 * c446 * c241 + c293 * c433) ;
            const double c448 = c289 * c308 + c107 * (  - c288 * c412)  + c287 * c310;
            const double c449 = c448 / 2;
            const double c450 = -2 * c429 * c315;
            const double c451 = c233 * c316 + c20 * c232 + c236 * c17 + c18 * (  - ( c235 * c450 + c234 * 0.004 * c232) ) ;
            const double c452 = 0.004 * c451;
            const double c453 = -2 * c438 * c320;
            const double c454 = 2 * ( c264 * c322 + c61 * 0.2 * ( c233 * c321 + c60 * c232 + c263 * c17 + c18 * (  - ( c262 * c453 + c261 * 0.2 * c232) ) ) ) ;
            const double c455 = 0.006 * c232;
            const double c456 = c289 * c325 + c107 * (  - ( c288 * c416 + c218 * c455 / 2) )  + c287 * c327 + c109 * c455;
            const double c457 = c456 / 2;
            const double c458 =  - 18.2311994893823879 * c241 * 2 * c292 * 4.5577998723455969 * c24 * c445 * c11;
            const double c459 = -2 * c432 * c23;
            const double c460 = 9.1155997446911939 * (  - ( c241 * c459 + c239 * c240) ) ;
            const double c461 = 2 * c26 * c340;
            const double c462 = 2 * c292 * c446 * c23;
            const double c463 =  - 18.2311994893823879 * ( c241 * c462 + c293 * c240) ;
            const double c464 = c4 * c299 + c299 * c4 + c5 * (  - c298 * c407) ;
            const double c465 = 0.004 * c464;
            const double c466 = 2 * ( std::pow(c305, 2) + c43 * 0.2 * ( c4 * c304 + c304 * c4 + c5 * (  - c303 * c410) ) ) ;
            const double c467 = c310 * c308 + c107 * (  - c309 * c412)  + c308 * c310;
            const double c468 = c467 / 2;
            const double c469 = c310 * c325 + c107 * (  - c309 * c416)  + c308 * c327;
            const double c470 = c469 / 2;
            const double c471 = c17 * c316 + c316 * c17 + c18 * (  - c315 * c450) ;
            const double c472 = 0.004 * c471;
            const double c473 = 2 * ( std::pow(c322, 2) + c61 * 0.2 * ( c17 * c321 + c321 * c17 + c18 * (  - c320 * c453) ) ) ;
            const double c474 = c327 * c325 + c107 * (  - c326 * c416)  + c325 * c327;
            const double c475 = c474 / 2;
            const double c476 = 9.1155997446911939 * (  - c11 * c419) ;
            const double c477 =  - 18.2311994893823879 * c11 * c422;
            const double c478 =  - 18.2311994893823879 * c11 * c425;
            const double c479 = 9.1155997446911939 * (  - c23 * c459) ;
            const double c480 =  - 18.2311994893823879 * c23 * c462;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c117 * c131 + c15 * c1 * c116 * std::pow(rhoa, c348) + c131 * c117 + c2 * ( 0.005232 * c352 + 1.901 * 2 * ( std::pow(c125, 2) + c9 * c353)  + 0.416 * c357 + 3.07 * ( c130 * c125 + c9 * c357 + c125 * c130 + c14 * c353) ) )  : 0.) + (rhoa >= eps ?  - ( c151 * c160 + c47 * c362 + c160 * c151 + c40 * (  - 1.855 * c364 - 5.668 * c357 - 0.20497e2 * ( c158 * c156 + c44 * 3 * ( c130 * 2 * c14 * c130 + c157 * c357)  + c156 * c158 + c45 * c364)  - 0.20364e2 * ( c159 * c156 + c44 * 4 * ( c130 * c158 + c45 * c357)  + c156 * c159 + c46 * c364) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c217 * c230 + c115 * ( c216 + c216 + c66 * ( ( c168 * c195 + c89 * ( c166 * c167 + c72 * ( c163 * c165 + c68 * c368 + c165 * c163 + c67 * (  - c369)  / c367)  + c167 * c166 + c69 * 2 * ( std::pow(c163, 2) + c70 * c368) )  + c195 * c168 + c73 * 0.0337738 * ( c186 * c194 + c375 + c376 + c85 * c381) )  / c91 - c382 + ( c205 * c215 + c103 * 4 * ( c163 * 3 * c71 * c163 + c204 * c368)  + c215 * c205 + c97 * ( c213 * c194 + c383 + c384 + c102 * c381) )  / c104)  + c362)  + c230 * c217 + c106 * ( ( 1.573 * c387)  / 2 - 6.298 * 3 * ( c223 * c229 + c114 * c388)  + 2.535 * c391 - 6.427 * ( c228 * c229 + c114 * 3 * ( c226 * 2 * c112 * c226 + c227 * c391)  + c229 * c228 + c113 * 2 * ( std::pow(c223, 2) + c111 * c388) ) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c217 * c297 + c115 * ( c285 + c216 + c66 * ( ( c168 * c282 + c89 * ( c166 * c275 + c72 * ( c163 * c273 + c68 * c393 + c165 * c271 + c67 * (  - ( c392 + c369 / c367) ) )  + c167 * c274 + c69 * 2 * ( c163 * c271 + c70 * c393) )  + c195 * c276 + c73 * 0.0337738 * ( c394 + c376 + c85 * c398) )  / c91 - c382 + ( c205 * c284 + c103 * 4 * ( c163 * c399 + c204 * c393)  + c215 * c283 + c97 * ( c400 + c384 + c102 * c398) )  / c104) )  + c230 * c286 + c106 * ( ( 1.573 * c402)  / 2 - 6.298 * 3 * ( c223 * c296 + c114 * c403)  + 2.535 * c405 - 6.427 * ( c228 * c296 + c114 * 3 * ( c226 * c406 + c227 * c405)  + c229 * c295 + c113 * 2 * ( c223 * c291 + c111 * c403) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c117 * c302 + c2 * ( 0.005232 * c408 + 1.901 * 2 * ( c125 * c301 + c9 * c409)  + 3.07 * ( c130 * c301 + c14 * c409) ) )  : 0.) + (rhoa >= eps ?  - ( c151 * c307 + c40 * (  - 1.855 * c411 - 0.20497e2 * ( c158 * c306 + c45 * c411)  - 0.20364e2 * ( c159 * c306 + c46 * c411) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c217 * c314 + c106 * ( ( 1.573 * c414)  / 2 - 6.298 * 3 * ( c223 * c313 + c114 * c415)  - 6.427 * ( c228 * c313 + c113 * 2 * ( c223 * c312 + c111 * c415) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c217 * c331 + c106 * ( ( 1.573 * c417)  / 2 - 6.298 * 3 * ( c223 * c330 + c114 * c418)  - 6.427 * ( c228 * c330 + c113 * 2 * ( c223 * c329 + c111 * c418) ) )  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c117 * c333 + c2 * ( 0.416 * c420 + 3.07 * ( c9 * c420 + c125 * c332) ) )  : 0.) + (rhoa >= eps ?  - ( c151 * c336 + c40 * (  - 5.668 * c420 - 0.20497e2 * ( c44 * 3 * ( c130 * c421 + c157 * c420)  + c156 * c334)  - 0.20364e2 * ( c44 * 4 * ( c130 * c334 + c45 * c420)  + c156 * c335) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c217 * c339 + c106 * ( 2.535 * c423 - 6.427 * ( c114 * 3 * ( c226 * c424 + c227 * c423)  + c229 * c338) )  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c217 * c347 + c106 * ( 2.535 * c426 - 6.427 * ( c114 * 3 * ( c226 * c427 + c227 * c426)  + c229 * c346) )  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c231 * c243 + c27 * c1 * c116 * std::pow(rhob, c348) + c243 * c231 + c16 * ( 0.005232 * c430 + 1.901 * 2 * ( std::pow(c238, 2) + c22 * c431)  + 0.416 * c434 + 3.07 * ( c242 * c238 + c22 * c434 + c238 * c242 + c26 * c431) ) )  : 0.) + (rhob >= eps ?  - ( c260 * c269 + c65 * c437 + c269 * c260 + c58 * (  - 1.855 * c439 - 5.668 * c434 - 0.20497e2 * ( c267 * c265 + c62 * 3 * ( c242 * 2 * c26 * c242 + c266 * c434)  + c265 * c267 + c63 * c439)  - 0.20364e2 * ( c268 * c265 + c62 * 4 * ( c242 * c267 + c63 * c434)  + c265 * c268 + c64 * c439) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c286 * c297 + c115 * ( c285 + c285 + c66 * ( ( c276 * c282 + c89 * ( c274 * c275 + c72 * ( c271 * c273 + c68 * c440 + c273 * c271 + c67 * (  - c365 * c272)  / c367)  + c275 * c274 + c69 * 2 * ( std::pow(c271, 2) + c70 * c440) )  + c282 * c276 + c73 * 0.0337738 * ( c394 + c281 * c186 + c85 * c441) )  / c91 - c382 + ( c283 * c284 + c103 * 4 * ( c271 * c399 + c204 * c440)  + c284 * c283 + c97 * ( c400 + c281 * c213 + c102 * c441) )  / c104)  + c437)  + c297 * c286 + c106 * ( ( 1.573 * c443)  / 2 - 6.298 * 3 * ( c291 * c296 + c114 * c444)  + 2.535 * c447 - 6.427 * ( c295 * c296 + c114 * 3 * ( c294 * c406 + c227 * c447)  + c296 * c295 + c113 * 2 * ( std::pow(c291, 2) + c111 * c444) ) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c286 * c314 + c106 * ( ( 1.573 * c448)  / 2 - 6.298 * 3 * ( c291 * c313 + c114 * c449)  - 6.427 * ( c295 * c313 + c113 * 2 * ( c291 * c312 + c111 * c449) ) )  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c231 * c319 + c16 * ( 0.005232 * c451 + 1.901 * 2 * ( c238 * c318 + c22 * c452)  + 3.07 * ( c242 * c318 + c26 * c452) ) )  : 0.) + (rhob >= eps ?  - ( c260 * c324 + c58 * (  - 1.855 * c454 - 0.20497e2 * ( c267 * c323 + c63 * c454)  - 0.20364e2 * ( c268 * c323 + c64 * c454) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c286 * c331 + c106 * ( ( 1.573 * c456)  / 2 - 6.298 * 3 * ( c291 * c330 + c114 * c457)  - 6.427 * ( c295 * c330 + c113 * 2 * ( c291 * c329 + c111 * c457) ) )  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c286 * c339 + c106 * ( 2.535 * c458 - 6.427 * ( c114 * 3 * ( c294 * c424 + c227 * c458)  + c296 * c338) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c231 * c341 + c16 * ( 0.416 * c460 + 3.07 * ( c22 * c460 + c238 * c340) ) )  : 0.) + (rhob >= eps ?  - ( c260 * c344 + c58 * (  - 5.668 * c460 - 0.20497e2 * ( c62 * 3 * ( c242 * c461 + c266 * c460)  + c265 * c342)  - 0.20364e2 * ( c62 * 4 * ( c242 * c342 + c63 * c460)  + c265 * c343) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c286 * c347 + c106 * ( 2.535 * c463 - 6.427 * ( c114 * 3 * ( c294 * c427 + c227 * c463)  + c296 * c346) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( 0.005232 * c464 + 1.901 * 2 * ( std::pow(c301, 2) + c9 * c465)  + 3.07 * c14 * c465)  : 0.) + (rhoa >= eps ?  - c40 * (  - 1.855 * c466 - 0.20497e2 * c45 * c466 - 0.20364e2 * c46 * c466)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( ( 1.573 * c467)  / 2 - 6.298 * 3 * ( c312 * c313 + c114 * c468)  - 6.427 * c113 * 2 * ( std::pow(c312, 2) + c111 * c468) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c106 * ( ( 1.573 * c469)  / 2 - 6.298 * 3 * ( c312 * c330 + c114 * c470)  - 6.427 * c113 * 2 * ( c312 * c329 + c111 * c470) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * 3.07 * c301 * c332 : 0.) + (rhoa >= eps ?  - c40 * (  - 0.20497e2 * c306 * c334 - 0.20364e2 * c306 * c335)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * (  - 6.427 * c313 * c338)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c106 * (  - 6.427 * c313 * c346)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c16 * ( 0.005232 * c471 + 1.901 * 2 * ( std::pow(c318, 2) + c22 * c472)  + 3.07 * c26 * c472)  : 0.) + (rhob >= eps ?  - c58 * (  - 1.855 * c473 - 0.20497e2 * c63 * c473 - 0.20364e2 * c64 * c473)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( ( 1.573 * c474)  / 2 - 6.298 * 3 * ( c329 * c330 + c114 * c475)  - 6.427 * c113 * 2 * ( std::pow(c329, 2) + c111 * c475) )  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c106 * (  - 6.427 * c330 * c338)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c16 * 3.07 * c318 * c340 : 0.) + (rhob >= eps ?  - c58 * (  - 0.20497e2 * c323 * c342 - 0.20364e2 * c323 * c343)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * (  - 6.427 * c330 * c346)  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * ( 0.416 * c476 + 3.07 * c9 * c476)  : 0.) + (rhoa >= eps ?  - c40 * (  - 5.668 * c476 - 0.20497e2 * c44 * 3 * ( c332 * c421 + c157 * c476)  - 0.20364e2 * c44 * 4 * ( c332 * c334 + c45 * c476) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( 2.535 * c477 - 6.427 * c114 * 3 * ( c337 * c424 + c227 * c477) )  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c106 * ( 2.535 * c478 - 6.427 * c114 * 3 * ( c337 * c427 + c227 * c478) )  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c16 * ( 0.416 * c479 + 3.07 * c22 * c479)  : 0.) + (rhob >= eps ?  - c58 * (  - 5.668 * c479 - 0.20497e2 * c62 * 3 * ( c340 * c461 + c266 * c479)  - 0.20364e2 * c62 * 4 * ( c340 * c342 + c63 * c479) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( 2.535 * c480 - 6.427 * c114 * 3 * ( c345 * c427 + c227 * c480) )  : 0.) : 0.);


            return result;
        }
    }
}

