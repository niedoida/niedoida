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
        XCFunctionalData revm06_c_functional(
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

            const double c1 = Pi * rhoa;
            const double c2 = 48. / c1;
            const double c3 = 1. / 3.;
            const double c4 = std::pow(c2, c3);
            const double c5 = ( 0.20548 * c4)  / 4. + 1;
            const double c6 = c4 / 4.;
            const double c7 = std::sqrt(c6);
            const double c8 = 3. / 2.;
            const double c9 = 0.0310907 * ( 14.1189 * c7 + ( 6.1977 * c4)  / 4. + 3.3662 * std::pow(c6, c8) + 0.62517 * std::pow(c6, 2)) ;
            const double c10 = 1. / c9;
            const double c11 = std::log1p(c10);
            const double c12 = 0.0310907 * c5 * c11;
            const double c13 = rhoa * c12;
            const double c14 = -8. / 3.;
            const double c15 = std::pow(rhoa, c14);
            const double c16 = gammaaa * c15;
            const double c17 = -5. / 3.;
            const double c18 = std::pow(rhoa, c17);
            const double c19 = taua * c18;
            const double c20 = 8 * c19;
            const double c21 = 1 - c16 / c20;
            const double c22 = c13 * c21;
            const double c23 = 0.06 * c16 + 1;
            const double c24 = std::pow(c23, -1);
            const double c25 = 0.06 * c16 * c24;
            const double c26 = c19 - 4.5577998723455969;
            const double c27 = 2 * c26;
            const double c28 = 0.00515088 * ( c16 + c27)  + 1;
            const double c29 = -0.0001832187007 * c16 + 0.1696874486 * c26;
            const double c30 = std::pow(c28, -2);
            const double c31 = std::pow(c27, 2);
            const double c32 = std::pow(c28, -3);
            const double c33 = horner(c25, 0.9017224575, 0.2079991827, -1.823747562, -1.384430429, -0.4423253381) + -0.14670959 * std::pow(c28, -1) + c29 * c30 + 0.0002280677172 * c31 * c32;
            const double c34 = Pi * rhob;
            const double c35 = 48. / c34;
            const double c36 = std::pow(c35, c3);
            const double c37 = ( 0.20548 * c36)  / 4. + 1;
            const double c38 = c36 / 4.;
            const double c39 = std::sqrt(c38);
            const double c40 = 0.0310907 * ( 14.1189 * c39 + ( 6.1977 * c36)  / 4. + 3.3662 * std::pow(c38, c8) + 0.62517 * std::pow(c38, 2)) ;
            const double c41 = 1. / c40;
            const double c42 = std::log1p(c41);
            const double c43 = 0.0310907 * c37 * c42;
            const double c44 = rhob * c43;
            const double c45 = std::pow(rhob, c14);
            const double c46 = gammabb * c45;
            const double c47 = std::pow(rhob, c17);
            const double c48 = taub * c47;
            const double c49 = 8 * c48;
            const double c50 = 1 - c46 / c49;
            const double c51 = c44 * c50;
            const double c52 = 0.06 * c46 + 1;
            const double c53 = std::pow(c52, -1);
            const double c54 = 0.06 * c46 * c53;
            const double c55 = c48 - 4.5577998723455969;
            const double c56 = 2 * c55;
            const double c57 = 0.00515088 * ( c46 + c56)  + 1;
            const double c58 = -0.0001832187007 * c46 + 0.1696874486 * c55;
            const double c59 = std::pow(c57, -2);
            const double c60 = std::pow(c56, 2);
            const double c61 = std::pow(c57, -3);
            const double c62 = horner(c54, 0.9017224575, 0.2079991827, -1.823747562, -1.384430429, -0.4423253381) + -0.14670959 * std::pow(c57, -1) + c58 * c59 + 0.0002280677172 * c60 * c61;
            const double c63 = rhoa + rhob;
            const double c64 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c65 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c66 = c64 * c65;
            const double c67 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c68 = std::pow(c67, 2);
            const double c69 = c68 + 1;
            const double c70 = c66 * c69;
            const double c71 = Pi * c63;
            const double c72 = 48. / c71;
            const double c73 = std::pow(c72, c3);
            const double c74 = ( 0.11125 * c73)  / 4. + 1;
            const double c75 = c73 / 4.;
            const double c76 = std::sqrt(c75);
            const double c77 = std::pow(c75, c8);
            const double c78 = std::pow(c75, 2);
            const double c79 = 0.0337738 * ( 10.357 * c76 + ( 3.6231 * c73)  / 4. + 0.88026 * c77 + 0.49671 * c78) ;
            const double c80 = 1. / c79;
            const double c81 = std::log1p(c80);
            const double c82 = c74 * c81;
            const double c83 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c84 = 4. / 3.;
            const double c85 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c86 = std::pow(c83, c84) + std::pow(c85, c84) - 2.;
            const double c87 = 0.0337738 * c82 * c86;
            const double c88 = std::pow(2., c3) - 1.;
            const double c89 = 3.4198418683227306 * c88;
            const double c90 = ( 0.21370 * c73)  / 4. + 1;
            const double c91 = 0.0621814 * ( 7.5957 * c76 + ( 3.5876 * c73)  / 4. + 1.6382 * c77 + 0.49294 * c78) ;
            const double c92 = 1. / c91;
            const double c93 = std::log1p(c92);
            const double c94 = 0.0621814 * c90 * c93;
            const double c95 = std::pow(c67, 4);
            const double c96 = ( 0.20548 * c73)  / 4. + 1;
            const double c97 = 0.0310907 * ( 14.1189 * c76 + ( 6.1977 * c73)  / 4. + 3.3662 * c77 + 0.62517 * c78) ;
            const double c98 = 1. / c97;
            const double c99 = std::log1p(c98);
            const double c100 = c94 - 0.0310907 * c96 * c99;
            const double c101 = c100 * c86;
            const double c102 = 2. * c88;
            const double c103 = ( c70 * c87)  / c89 - c94 + ( c95 * c101)  / c102;
            const double c104 = c63 * c103 + c13 + c44;
            const double c105 = c16 + c46;
            const double c106 = 0.0031 * c105 + 1;
            const double c107 = std::pow(c106, -1);
            const double c108 = 0.0031 * c105 * c107;
            const double c109 = c19 + c48 - 9.1155997446911939;
            const double c110 = 2 * c109;
            const double c111 = 0.00304966 * ( c105 + c110)  + 1;
            const double c112 = 0.003790156384 * c105 - 0.0552497195 * c109;
            const double c113 = std::pow(c111, -2);
            const double c114 = std::pow(c110, 2);
            const double c115 = std::pow(c111, -3);
            const double c116 = horner(c108, 1.222401598, 0.6613907336, -1.884581043, -2.780360568, -3.068579344) + -0.339066672 * std::pow(c111, -1) + c112 * c113 + 0.0004076285162 * c114 * c115;
            result.e = (rhoa >= eps ?  - c22 * c33 : 0.) + (rhob >= eps ?  - c51 * c62 : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * c116 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c117 = c3 - 1;
            const double c118 = c3 * std::pow(c2, c117);
            const double c119 = -48. * Pi;
            const double c120 = std::pow(c1, 2);
            const double c121 = c119 / c120;
            const double c122 = c118 * c121;
            const double c123 = ( 0.20548 * c122)  / 4.;
            const double c124 = c122 / 4.;
            const double c125 = 2 * c7;
            const double c126 = c124 / c125;
            const double c127 = c8 - 1;
            const double c128 = c8 * std::pow(c6, c127);
            const double c129 = 0.0310907 * ( 0.141189e2 * c126 + ( 6.1977 * c122)  / 4. + 3.3662 * c128 * c124 + 0.62517 * 2 * c6 * c124) ;
            const double c130 =  - c129;
            const double c131 = std::pow(c9, 2);
            const double c132 = c130 / c131;
            const double c133 = c10 + 1;
            const double c134 = c132 / c133;
            const double c135 = 0.0310907 * ( c11 * c123 + c5 * c134) ;
            const double c136 = c12 + rhoa * c135;
            const double c137 = c14 - 1;
            const double c138 = c14 * std::pow(rhoa, c137);
            const double c139 = gammaaa * c138;
            const double c140 = c17 - 1;
            const double c141 = c17 * std::pow(rhoa, c140);
            const double c142 = taua * c141;
            const double c143 = 8 * c142;
            const double c144 = c143 * c16;
            const double c145 = std::pow(c20, 2);
            const double c146 =  - ( c139 / c20 - c144 / c145) ;
            const double c147 = c21 * c136 + c13 * c146;
            const double c148 = horner(c25, 0.2079991827, -3.647495124, -4.153291287, -1.7693013524);
            const double c149 = std::pow(c23, -2);
            const double c150 = 0.06 * c139;
            const double c151 =  - c149 * c150;
            const double c152 = 0.06 * ( c24 * c139 + c16 * c151) ;
            const double c153 = 2 * c142;
            const double c154 = c139 + c153;
            const double c155 = 0.00515088 * c154;
            const double c156 = -0.0001832187007 * c139 + 0.1696874486 * c142;
            const double c157 = -2 * c32 * c155;
            const double c158 = 2 * c27 * c153;
            const double c159 = std::pow(c28, -4);
            const double c160 = -3 * c159 * c155;
            const double c161 = c148 * c152 + -0.14670959 * (  - c30 * c155)  + c30 * c156 + c29 * c157 + 0.0002280677172 * ( c32 * c158 + c31 * c160) ;
            const double c162 = 2 * rhob;
            const double c163 = std::pow(c63, 2);
            const double c164 = c162 / c163;
            const double c165 = -2 * rhob;
            const double c166 = c165 / c163;
            const double c167 = c65 * c164 + c64 * c166;
            const double c168 = 2 * c67 * c164;
            const double c169 = c69 * c167 + c66 * c168;
            const double c170 = c3 * std::pow(c72, c117);
            const double c171 = std::pow(c71, 2);
            const double c172 = c119 / c171;
            const double c173 = c170 * c172;
            const double c174 = ( 0.11125 * c173)  / 4.;
            const double c175 = c173 / 4.;
            const double c176 = 2 * c76;
            const double c177 = c175 / c176;
            const double c178 = c8 * std::pow(c75, c127);
            const double c179 = c178 * c175;
            const double c180 = 2 * c75 * c175;
            const double c181 = 0.0337738 * ( 10.357 * c177 + ( 3.6231 * c173)  / 4. + 0.88026 * c179 + 0.49671 * c180) ;
            const double c182 =  - c181;
            const double c183 = std::pow(c79, 2);
            const double c184 = c182 / c183;
            const double c185 = c80 + 1;
            const double c186 = c184 / c185;
            const double c187 = c81 * c174 + c74 * c186;
            const double c188 = c86 * c187;
            const double c189 = c84 - 1;
            const double c190 = c84 * std::pow(c83, c189);
            const double c191 = 1.9999999999999998 * rhob;
            const double c192 = c191 / c163;
            const double c193 = c84 * std::pow(c85, c189);
            const double c194 = -1.9999999999999998 * rhob;
            const double c195 = c194 / c163;
            const double c196 = c190 * c192 + c193 * c195;
            const double c197 = 0.0337738 * ( c188 + c82 * c196) ;
            const double c198 = ( 0.2137 * c173)  / 4.;
            const double c199 = 0.0621814 * ( 7.5957 * c177 + ( 3.5876 * c173)  / 4. + 1.6382 * c179 + 0.49294 * c180) ;
            const double c200 =  - c199;
            const double c201 = std::pow(c91, 2);
            const double c202 = c200 / c201;
            const double c203 = c92 + 1;
            const double c204 = c202 / c203;
            const double c205 = 0.0621814 * ( c93 * c198 + c90 * c204) ;
            const double c206 = std::pow(c67, 3);
            const double c207 = 4 * c206 * c164;
            const double c208 = ( 0.20548 * c173)  / 4.;
            const double c209 = 0.0310907 * ( 0.141189e2 * c177 + ( 6.1977 * c173)  / 4. + 3.3662 * c179 + 0.62517 * c180) ;
            const double c210 =  - c209;
            const double c211 = std::pow(c97, 2);
            const double c212 = c210 / c211;
            const double c213 = c98 + 1;
            const double c214 = c212 / c213;
            const double c215 = c205 - 0.0310907 * ( c99 * c208 + c96 * c214) ;
            const double c216 = c86 * c215;
            const double c217 = c216 + c100 * c196;
            const double c218 = ( c87 * c169 + c70 * c197)  / c89 - c205 + ( c101 * c207 + c95 * c217)  / c102;
            const double c219 = c103 + c63 * c218 + c136;
            const double c220 = horner(c108, 0.6613907336, -3.769162086, -8.341081704, -0.12274317376e2);
            const double c221 = std::pow(c106, -2);
            const double c222 = 0.0031 * c139;
            const double c223 =  - c221 * c222;
            const double c224 = 0.0031 * ( c107 * c139 + c105 * c223) ;
            const double c225 = 0.00304966 * c154;
            const double c226 = 0.003790156384 * c139 - 0.0552497195 * c142;
            const double c227 = -2 * c115 * c225;
            const double c228 = 2 * c110 * c153;
            const double c229 = std::pow(c111, -4);
            const double c230 = -3 * c229 * c225;
            const double c231 = c220 * c224 + -0.339066672 * (  - c113 * c225)  + c113 * c226 + c112 * c227 + 0.0004076285162 * ( c115 * c228 + c114 * c230) ;
            const double c232 = c3 * std::pow(c35, c117);
            const double c233 = std::pow(c34, 2);
            const double c234 = c119 / c233;
            const double c235 = c232 * c234;
            const double c236 = ( 0.20548 * c235)  / 4.;
            const double c237 = c235 / 4.;
            const double c238 = 2 * c39;
            const double c239 = c237 / c238;
            const double c240 = c8 * std::pow(c38, c127);
            const double c241 = 0.0310907 * ( 0.141189e2 * c239 + ( 6.1977 * c235)  / 4. + 3.3662 * c240 * c237 + 0.62517 * 2 * c38 * c237) ;
            const double c242 =  - c241;
            const double c243 = std::pow(c40, 2);
            const double c244 = c242 / c243;
            const double c245 = c41 + 1;
            const double c246 = c244 / c245;
            const double c247 = 0.0310907 * ( c42 * c236 + c37 * c246) ;
            const double c248 = c43 + rhob * c247;
            const double c249 = c14 * std::pow(rhob, c137);
            const double c250 = gammabb * c249;
            const double c251 = c17 * std::pow(rhob, c140);
            const double c252 = taub * c251;
            const double c253 = 8 * c252;
            const double c254 = c253 * c46;
            const double c255 = std::pow(c49, 2);
            const double c256 =  - ( c250 / c49 - c254 / c255) ;
            const double c257 = c50 * c248 + c44 * c256;
            const double c258 = horner(c54, 0.2079991827, -3.647495124, -4.153291287, -1.7693013524);
            const double c259 = std::pow(c52, -2);
            const double c260 = 0.06 * c250;
            const double c261 =  - c259 * c260;
            const double c262 = 0.06 * ( c53 * c250 + c46 * c261) ;
            const double c263 = 2 * c252;
            const double c264 = c250 + c263;
            const double c265 = 0.00515088 * c264;
            const double c266 = -0.0001832187007 * c250 + 0.1696874486 * c252;
            const double c267 = -2 * c61 * c265;
            const double c268 = 2 * c56 * c263;
            const double c269 = std::pow(c57, -4);
            const double c270 = -3 * c269 * c265;
            const double c271 = c258 * c262 + -0.14670959 * (  - c59 * c265)  + c59 * c266 + c58 * c267 + 0.0002280677172 * ( c61 * c268 + c60 * c270) ;
            const double c272 = -2 * rhoa;
            const double c273 = c272 / c163;
            const double c274 = 2 * rhoa;
            const double c275 = c274 / c163;
            const double c276 = c65 * c273 + c64 * c275;
            const double c277 = 2 * c67 * c273;
            const double c278 = c69 * c276 + c66 * c277;
            const double c279 = -1.9999999999999998 * rhoa;
            const double c280 = c279 / c163;
            const double c281 = 1.9999999999999998 * rhoa;
            const double c282 = c281 / c163;
            const double c283 = c190 * c280 + c193 * c282;
            const double c284 = 0.0337738 * ( c188 + c82 * c283) ;
            const double c285 = 4 * c206 * c273;
            const double c286 = c216 + c100 * c283;
            const double c287 = ( c87 * c278 + c70 * c284)  / c89 - c205 + ( c101 * c285 + c95 * c286)  / c102;
            const double c288 = c103 + c63 * c287 + c248;
            const double c289 = 0.0031 * c250;
            const double c290 =  - c221 * c289;
            const double c291 = 0.0031 * ( c107 * c250 + c105 * c290) ;
            const double c292 = 0.00304966 * c264;
            const double c293 = 0.003790156384 * c250 - 0.0552497195 * c252;
            const double c294 = -2 * c115 * c292;
            const double c295 = 2 * c110 * c263;
            const double c296 = -3 * c229 * c292;
            const double c297 = c220 * c291 + -0.339066672 * (  - c113 * c292)  + c113 * c293 + c112 * c294 + 0.0004076285162 * ( c115 * c295 + c114 * c296) ;
            const double c298 =  - c15 / c20;
            const double c299 = c13 * c298;
            const double c300 = 0.06 * c15;
            const double c301 =  - c149 * c300;
            const double c302 = 0.06 * ( c24 * c15 + c16 * c301) ;
            const double c303 = 0.00515088 * c15;
            const double c304 = -0.0001832187007 * c15;
            const double c305 = -2 * c32 * c303;
            const double c306 = -3 * c159 * c303;
            const double c307 = c148 * c302 + -0.14670959 * (  - c30 * c303)  + c30 * c304 + c29 * c305 + 0.0002280677172 * c31 * c306;
            const double c308 = 0.0031 * c15;
            const double c309 =  - c221 * c308;
            const double c310 = 0.0031 * ( c107 * c15 + c105 * c309) ;
            const double c311 = 0.00304966 * c15;
            const double c312 = 0.003790156384 * c15;
            const double c313 = -2 * c115 * c311;
            const double c314 = -3 * c229 * c311;
            const double c315 = c220 * c310 + -0.339066672 * (  - c113 * c311)  + c113 * c312 + c112 * c313 + 0.0004076285162 * c114 * c314;
            const double c316 =  - c45 / c49;
            const double c317 = c44 * c316;
            const double c318 = 0.06 * c45;
            const double c319 =  - c259 * c318;
            const double c320 = 0.06 * ( c53 * c45 + c46 * c319) ;
            const double c321 = 0.00515088 * c45;
            const double c322 = -0.0001832187007 * c45;
            const double c323 = -2 * c61 * c321;
            const double c324 = -3 * c269 * c321;
            const double c325 = c258 * c320 + -0.14670959 * (  - c59 * c321)  + c59 * c322 + c58 * c323 + 0.0002280677172 * c60 * c324;
            const double c326 = 0.0031 * c45;
            const double c327 =  - c221 * c326;
            const double c328 = 0.0031 * ( c107 * c45 + c105 * c327) ;
            const double c329 = 0.00304966 * c45;
            const double c330 = 0.003790156384 * c45;
            const double c331 = -2 * c115 * c329;
            const double c332 = -3 * c229 * c329;
            const double c333 = c220 * c328 + -0.339066672 * (  - c113 * c329)  + c113 * c330 + c112 * c331 + 0.0004076285162 * c114 * c332;
            const double c334 = 8 * c18;
            const double c335 =  - c334 * c16;
            const double c336 =  - c335 / c145;
            const double c337 = c13 * c336;
            const double c338 = 2 * c18;
            const double c339 = 0.00515088 * c338;
            const double c340 = 0.1696874486 * c18;
            const double c341 = -2 * c32 * c339;
            const double c342 = 2 * c27 * c338;
            const double c343 = -3 * c159 * c339;
            const double c344 = -0.14670959 * (  - c30 * c339)  + c30 * c340 + c29 * c341 + 0.0002280677172 * ( c32 * c342 + c31 * c343) ;
            const double c345 = 0.00304966 * c338;
            const double c346 =  - 0.0552497195 * c18;
            const double c347 = -2 * c115 * c345;
            const double c348 = 2 * c110 * c338;
            const double c349 = -3 * c229 * c345;
            const double c350 = -0.339066672 * (  - c113 * c345)  + c113 * c346 + c112 * c347 + 0.0004076285162 * ( c115 * c348 + c114 * c349) ;
            const double c351 = 8 * c47;
            const double c352 =  - c351 * c46;
            const double c353 =  - c352 / c255;
            const double c354 = c44 * c353;
            const double c355 = 2 * c47;
            const double c356 = 0.00515088 * c355;
            const double c357 = 0.1696874486 * c47;
            const double c358 = -2 * c61 * c356;
            const double c359 = 2 * c56 * c355;
            const double c360 = -3 * c269 * c356;
            const double c361 = -0.14670959 * (  - c59 * c356)  + c59 * c357 + c58 * c358 + 0.0002280677172 * ( c61 * c359 + c60 * c360) ;
            const double c362 = 0.00304966 * c355;
            const double c363 =  - 0.0552497195 * c47;
            const double c364 = -2 * c115 * c362;
            const double c365 = 2 * c110 * c355;
            const double c366 = -3 * c229 * c362;
            const double c367 = -0.339066672 * (  - c113 * c362)  + c113 * c363 + c112 * c364 + 0.0004076285162 * ( c115 * c365 + c114 * c366) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c33 * c147 + c22 * c161)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c116 * c219 + c104 * c231 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c62 * c257 + c51 * c271)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c116 * c288 + c104 * c297 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c33 * c299 + c22 * c307)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * c315 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c62 * c317 + c51 * c325)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * c333 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ?  - ( c33 * c337 + c22 * c344)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * c350 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ?  - ( c62 * c354 + c51 * c361)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * c367 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c368 = c117 - 1;
            const double c369 = c121 * c3 * c117 * std::pow(c2, c368) * c121 + c118 * (  - 2 * c1 * Pi * c119)  / std::pow(c120, 2);
            const double c370 = c369 / 4.;
            const double c371 = c127 - 1;
            const double c372 = c135 + c135 + rhoa * 0.0310907 * ( c123 * c134 + c11 * ( 0.20548 * c369)  / 4. + c134 * c123 + c5 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c370 / c125 - ( 2 * c126 * c124)  / std::pow(c125, 2))  + ( 6.1977 * c369)  / 4. + 3.3662 * ( c124 * c8 * c127 * std::pow(c6, c371) * c124 + c128 * c370)  + 0.62517 * 2 * ( std::pow(c124, 2) + c6 * c370) ) )  / c131 - ( 2 * c9 * c129 * c130)  / std::pow(c131, 2))  / c133 - std::pow(c132, 2) / std::pow(c133, 2)) ) ;
            const double c373 = c137 - 1;
            const double c374 = gammaaa * c14 * c137 * std::pow(rhoa, c373);
            const double c375 = c143 * c139;
            const double c376 = c140 - 1;
            const double c377 = taua * c17 * c140 * std::pow(rhoa, c376);
            const double c378 = std::pow(c145, 2);
            const double c379 = horner(c25, -3.647495124, -8.306582574, -5.3079040572);
            const double c380 = std::pow(c23, -3);
            const double c381 = 2 * c377;
            const double c382 = c374 + c381;
            const double c383 = 0.00515088 * c382;
            const double c384 = std::pow(c153, 2);
            const double c385 = std::pow(c28, -5);
            const double c386 = 2 * c63;
            const double c387 = c386 * c162;
            const double c388 = std::pow(c163, 2);
            const double c389 = (  - c387)  / c388;
            const double c390 = c386 * c165;
            const double c391 = c172 * c3 * c117 * std::pow(c72, c368) * c172 + c170 * (  - 2 * c71 * Pi * c119)  / std::pow(c171, 2);
            const double c392 = c391 / 4.;
            const double c393 = c392 / c176 - ( 2 * c177 * c175)  / std::pow(c176, 2);
            const double c394 = c175 * c8 * c127 * std::pow(c75, c371) * c175 + c178 * c392;
            const double c395 = 2 * ( std::pow(c175, 2) + c75 * c392) ;
            const double c396 = c86 * ( c174 * c186 + c81 * ( 0.11125 * c391)  / 4. + c186 * c174 + c74 * ( ( (  - 0.0337738 * ( 10.357 * c393 + ( 3.6231 * c391)  / 4. + 0.88026 * c394 + 0.49671 * c395) )  / c183 - ( 2 * c79 * c181 * c182)  / std::pow(c183, 2))  / c185 - std::pow(c184, 2) / std::pow(c185, 2)) ) ;
            const double c397 = c196 * c187;
            const double c398 = c189 - 1;
            const double c399 = c189 * std::pow(c83, c398);
            const double c400 = c386 * c191;
            const double c401 = c189 * std::pow(c85, c398);
            const double c402 = c386 * c194;
            const double c403 = c192 * c84 * c399 * c192 + c190 * (  - c400)  / c388 + c195 * c84 * c401 * c195 + c193 * (  - c402)  / c388;
            const double c404 = 0.0621814 * ( c198 * c204 + c93 * ( 0.2137 * c391)  / 4. + c204 * c198 + c90 * ( ( (  - 0.0621814 * ( 7.5957 * c393 + ( 3.5876 * c391)  / 4. + 1.6382 * c394 + 0.49294 * c395) )  / c201 - ( 2 * c91 * c199 * c200)  / std::pow(c201, 2))  / c203 - std::pow(c202, 2) / std::pow(c203, 2)) ) ;
            const double c405 = c86 * ( c404 - 0.0310907 * ( c208 * c214 + c99 * ( 0.20548 * c391)  / 4. + c214 * c208 + c96 * ( ( (  - 0.0310907 * ( 0.141189e2 * c393 + ( 6.1977 * c391)  / 4. + 3.3662 * c394 + 0.62517 * c395) )  / c211 - ( 2 * c97 * c209 * c210)  / std::pow(c211, 2))  / c213 - std::pow(c212, 2) / std::pow(c213, 2)) ) ) ;
            const double c406 = c196 * c215;
            const double c407 = horner(c108, -3.769162086, -0.16682163408e2, -0.36822952128e2);
            const double c408 = std::pow(c106, -3);
            const double c409 = 0.00304966 * c382;
            const double c410 = std::pow(c111, -5);
            const double c411 = 2 / c163;
            const double c412 = c411 - c387 / c388;
            const double c413 = c187 * c283 + c396;
            const double c414 = c84 * c399 * c280;
            const double c415 = 1.9999999999999998 / c163;
            const double c416 = c84 * c401 * c282;
            const double c417 = c192 * c414 + c190 * ( c415 - c400 / c388)  + c195 * c416 + c193 * (  - ( c415 + c402 / c388) ) ;
            const double c418 = 3 * c68 * c273;
            const double c419 = c215 * c283 + c405;
            const double c420 = c407 * c291;
            const double c421 = -2 * c408 * c289;
            const double c422 = -4 * c410 * c292;
            const double c423 = c379 * c302;
            const double c424 = -2 * c380 * c300;
            const double c425 = 0.00515088 * c138;
            const double c426 = -4 * c385 * c303;
            const double c427 = c407 * c310;
            const double c428 = -2 * c408 * c308;
            const double c429 = 0.00304966 * c138;
            const double c430 = -4 * c410 * c311;
            const double c431 = c407 * c328;
            const double c432 = -2 * c408 * c326;
            const double c433 = -4 * c410 * c329;
            const double c434 = 2 * c20 * c334;
            const double c435 = 2 * c141;
            const double c436 = 0.00515088 * c435;
            const double c437 = c153 * c338;
            const double c438 = -4 * c385 * c339;
            const double c439 = 0.00304966 * c435;
            const double c440 = -4 * c410 * c345;
            const double c441 = -4 * c410 * c362;
            const double c442 = c234 * c3 * c117 * std::pow(c35, c368) * c234 + c232 * (  - 2 * c34 * Pi * c119)  / std::pow(c233, 2);
            const double c443 = c442 / 4.;
            const double c444 = c247 + c247 + rhob * 0.0310907 * ( c236 * c246 + c42 * ( 0.20548 * c442)  / 4. + c246 * c236 + c37 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c443 / c238 - ( 2 * c239 * c237)  / std::pow(c238, 2))  + ( 6.1977 * c442)  / 4. + 3.3662 * ( c237 * c8 * c127 * std::pow(c38, c371) * c237 + c240 * c443)  + 0.62517 * 2 * ( std::pow(c237, 2) + c38 * c443) ) )  / c243 - ( 2 * c40 * c241 * c242)  / std::pow(c243, 2))  / c245 - std::pow(c244, 2) / std::pow(c245, 2)) ) ;
            const double c445 = gammabb * c14 * c137 * std::pow(rhob, c373);
            const double c446 = c253 * c250;
            const double c447 = taub * c17 * c140 * std::pow(rhob, c376);
            const double c448 = std::pow(c255, 2);
            const double c449 = horner(c54, -3.647495124, -8.306582574, -5.3079040572);
            const double c450 = std::pow(c52, -3);
            const double c451 = 2 * c447;
            const double c452 = c445 + c451;
            const double c453 = 0.00515088 * c452;
            const double c454 = std::pow(c263, 2);
            const double c455 = std::pow(c57, -5);
            const double c456 = (  - c386 * c272)  / c388;
            const double c457 = c280 * c414 + c190 * (  - c386 * c279)  / c388 + c282 * c416 + c193 * (  - c386 * c281)  / c388;
            const double c458 = 0.00304966 * c452;
            const double c459 = c449 * c320;
            const double c460 = -2 * c450 * c318;
            const double c461 = 0.00515088 * c249;
            const double c462 = -4 * c455 * c321;
            const double c463 = 0.00304966 * c249;
            const double c464 = 2 * c49 * c351;
            const double c465 = 2 * c251;
            const double c466 = 0.00515088 * c465;
            const double c467 = c263 * c355;
            const double c468 = -4 * c455 * c356;
            const double c469 = 0.00304966 * c465;
            const double c470 = 2 * std::pow(c338, 2);
            const double c471 = 2 * std::pow(c355, 2);
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c147 * c161 + c33 * ( c136 * c146 + c21 * c372 + c146 * c136 + c13 * (  - ( c374 / c20 - c375 / c145 - ( ( c16 * 8 * c377 + c375)  / c145 - ( 2 * c20 * c143 * c144)  / c378) ) ) )  + c161 * c147 + c22 * ( c152 * c379 * c152 + c148 * 0.06 * ( c139 * c151 + c24 * c374 + c151 * c139 + c16 * (  - ( c150 * -2 * c380 * c150 + c149 * 0.06 * c374) ) )  + -0.14670959 * (  - ( c155 * c157 + c30 * c383) )  + c156 * c157 + c30 * ( -0.0001832187007 * c374 + 0.1696874486 * c377)  + c157 * c156 + c29 * -2 * ( c155 * c160 + c32 * c383)  + 0.0002280677172 * ( c158 * c160 + c32 * 2 * ( c384 + c27 * c381)  + c160 * c158 + c31 * -3 * ( c155 * -4 * c385 * c155 + c159 * c383) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c219 * c231 + c116 * ( c218 + c218 + c63 * ( ( c169 * c197 + c87 * ( c167 * c168 + c69 * ( c164 * c166 + c65 * c389 + c166 * c164 + c64 * (  - c390)  / c388)  + c168 * c167 + c66 * 2 * ( std::pow(c164, 2) + c67 * c389) )  + c197 * c169 + c70 * 0.0337738 * ( c187 * c196 + c396 + c397 + c82 * c403) )  / c89 - c404 + ( c207 * c217 + c101 * 4 * ( c164 * 3 * c68 * c164 + c206 * c389)  + c217 * c207 + c95 * ( c215 * c196 + c405 + c406 + c100 * c403) )  / c102)  + c372)  + c231 * c219 + c104 * ( c224 * c407 * c224 + c220 * 0.0031 * ( c139 * c223 + c107 * c374 + c223 * c139 + c105 * (  - ( c222 * -2 * c408 * c222 + c221 * 0.0031 * c374) ) )  + -0.339066672 * (  - ( c225 * c227 + c113 * c409) )  + c226 * c227 + c113 * ( 0.003790156384 * c374 - 0.0552497195 * c377)  + c227 * c226 + c112 * -2 * ( c225 * c230 + c115 * c409)  + 0.0004076285162 * ( c228 * c230 + c115 * 2 * ( c384 + c110 * c381)  + c230 * c228 + c114 * -3 * ( c225 * -4 * c410 * c225 + c229 * c409) ) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c219 * c297 + c116 * ( c287 + c218 + c63 * ( ( c169 * c284 + c87 * ( c167 * c277 + c69 * ( c164 * c275 + c65 * c412 + c166 * c273 + c64 * (  - ( c411 + c390 / c388) ) )  + c168 * c276 + c66 * 2 * ( c164 * c273 + c67 * c412) )  + c197 * c278 + c70 * 0.0337738 * ( c413 + c397 + c82 * c417) )  / c89 - c404 + ( c207 * c286 + c101 * 4 * ( c164 * c418 + c206 * c412)  + c217 * c285 + c95 * ( c419 + c406 + c100 * c417) )  / c102) )  + c231 * c288 + c104 * ( c224 * c420 + c220 * 0.0031 * ( c139 * c290 + c223 * c250 + c105 * (  - c222 * c421) )  + -0.339066672 * (  - c225 * c294)  + c226 * c294 + c227 * c293 + c112 * -2 * c225 * c296 + 0.0004076285162 * ( c228 * c296 + c115 * 2 * c153 * c263 + c230 * c295 + c114 * -3 * c225 * c422) )  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c147 * c307 + c33 * ( c136 * c298 + c13 * (  - ( c138 / c20 - ( c143 * c15)  / c145) ) )  + c161 * c299 + c22 * ( c152 * c423 + c148 * 0.06 * ( c139 * c301 + c24 * c138 + c151 * c15 + c16 * (  - ( c150 * c424 + c149 * 0.06 * c138) ) )  + -0.14670959 * (  - ( c155 * c305 + c30 * c425) )  + c156 * c305 + c30 * -0.0001832187007 * c138 + c157 * c304 + c29 * -2 * ( c155 * c306 + c32 * c425)  + 0.0002280677172 * ( c158 * c306 + c31 * -3 * ( c155 * c426 + c159 * c425) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c219 * c315 + c104 * ( c224 * c427 + c220 * 0.0031 * ( c139 * c309 + c107 * c138 + c223 * c15 + c105 * (  - ( c222 * c428 + c221 * 0.0031 * c138) ) )  + -0.339066672 * (  - ( c225 * c313 + c113 * c429) )  + c226 * c313 + c113 * 0.003790156384 * c138 + c227 * c312 + c112 * -2 * ( c225 * c314 + c115 * c429)  + 0.0004076285162 * ( c228 * c314 + c114 * -3 * ( c225 * c430 + c229 * c429) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c219 * c333 + c104 * ( c224 * c431 + c220 * 0.0031 * ( c139 * c327 + c223 * c45 + c105 * (  - c222 * c432) )  + -0.339066672 * (  - c225 * c331)  + c226 * c331 + c227 * c330 + c112 * -2 * c225 * c332 + 0.0004076285162 * ( c228 * c332 + c114 * -3 * c225 * c433) )  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ?  - ( c147 * c344 + c33 * ( c136 * c336 + c13 * (  - ( (  - c334 * c139)  / c145 - ( ( c16 * 8 * c141)  / c145 - ( c434 * c144)  / c378) ) ) )  + c161 * c337 + c22 * ( -0.14670959 * (  - ( c155 * c341 + c30 * c436) )  + c156 * c341 + c30 * 0.1696874486 * c141 + c157 * c340 + c29 * -2 * ( c155 * c343 + c32 * c436)  + 0.0002280677172 * ( c158 * c343 + c32 * 2 * ( c437 + c27 * c435)  + c160 * c342 + c31 * -3 * ( c155 * c438 + c159 * c436) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c219 * c350 + c104 * ( -0.339066672 * (  - ( c225 * c347 + c113 * c439) )  + c226 * c347 + c113 * (  - 0.0552497195 * c141)  + c227 * c346 + c112 * -2 * ( c225 * c349 + c115 * c439)  + 0.0004076285162 * ( c228 * c349 + c115 * 2 * ( c437 + c110 * c435)  + c230 * c348 + c114 * -3 * ( c225 * c440 + c229 * c439) ) )  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c219 * c367 + c104 * ( -0.339066672 * (  - c225 * c364)  + c226 * c364 + c227 * c363 + c112 * -2 * c225 * c366 + 0.0004076285162 * ( c228 * c366 + c115 * 2 * c153 * c355 + c230 * c365 + c114 * -3 * c225 * c441) )  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c257 * c271 + c62 * ( c248 * c256 + c50 * c444 + c256 * c248 + c44 * (  - ( c445 / c49 - c446 / c255 - ( ( c46 * 8 * c447 + c446)  / c255 - ( 2 * c49 * c253 * c254)  / c448) ) ) )  + c271 * c257 + c51 * ( c262 * c449 * c262 + c258 * 0.06 * ( c250 * c261 + c53 * c445 + c261 * c250 + c46 * (  - ( c260 * -2 * c450 * c260 + c259 * 0.06 * c445) ) )  + -0.14670959 * (  - ( c265 * c267 + c59 * c453) )  + c266 * c267 + c59 * ( -0.0001832187007 * c445 + 0.1696874486 * c447)  + c267 * c266 + c58 * -2 * ( c265 * c270 + c61 * c453)  + 0.0002280677172 * ( c268 * c270 + c61 * 2 * ( c454 + c56 * c451)  + c270 * c268 + c60 * -3 * ( c265 * -4 * c455 * c265 + c269 * c453) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c288 * c297 + c116 * ( c287 + c287 + c63 * ( ( c278 * c284 + c87 * ( c276 * c277 + c69 * ( c273 * c275 + c65 * c456 + c275 * c273 + c64 * (  - c386 * c274)  / c388)  + c277 * c276 + c66 * 2 * ( std::pow(c273, 2) + c67 * c456) )  + c284 * c278 + c70 * 0.0337738 * ( c413 + c283 * c187 + c82 * c457) )  / c89 - c404 + ( c285 * c286 + c101 * 4 * ( c273 * c418 + c206 * c456)  + c286 * c285 + c95 * ( c419 + c283 * c215 + c100 * c457) )  / c102)  + c444)  + c297 * c288 + c104 * ( c291 * c420 + c220 * 0.0031 * ( c250 * c290 + c107 * c445 + c290 * c250 + c105 * (  - ( c289 * c421 + c221 * 0.0031 * c445) ) )  + -0.339066672 * (  - ( c292 * c294 + c113 * c458) )  + c293 * c294 + c113 * ( 0.003790156384 * c445 - 0.0552497195 * c447)  + c294 * c293 + c112 * -2 * ( c292 * c296 + c115 * c458)  + 0.0004076285162 * ( c295 * c296 + c115 * 2 * ( c454 + c110 * c451)  + c296 * c295 + c114 * -3 * ( c292 * c422 + c229 * c458) ) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c288 * c315 + c104 * ( c291 * c427 + c220 * 0.0031 * ( c250 * c309 + c290 * c15 + c105 * (  - c289 * c428) )  + -0.339066672 * (  - c292 * c313)  + c293 * c313 + c294 * c312 + c112 * -2 * c292 * c314 + 0.0004076285162 * ( c295 * c314 + c114 * -3 * c292 * c430) )  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c257 * c325 + c62 * ( c248 * c316 + c44 * (  - ( c249 / c49 - ( c253 * c45)  / c255) ) )  + c271 * c317 + c51 * ( c262 * c459 + c258 * 0.06 * ( c250 * c319 + c53 * c249 + c261 * c45 + c46 * (  - ( c260 * c460 + c259 * 0.06 * c249) ) )  + -0.14670959 * (  - ( c265 * c323 + c59 * c461) )  + c266 * c323 + c59 * -0.0001832187007 * c249 + c267 * c322 + c58 * -2 * ( c265 * c324 + c61 * c461)  + 0.0002280677172 * ( c268 * c324 + c60 * -3 * ( c265 * c462 + c269 * c461) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c288 * c333 + c104 * ( c291 * c431 + c220 * 0.0031 * ( c250 * c327 + c107 * c249 + c290 * c45 + c105 * (  - ( c289 * c432 + c221 * 0.0031 * c249) ) )  + -0.339066672 * (  - ( c292 * c331 + c113 * c463) )  + c293 * c331 + c113 * 0.003790156384 * c249 + c294 * c330 + c112 * -2 * ( c292 * c332 + c115 * c463)  + 0.0004076285162 * ( c295 * c332 + c114 * -3 * ( c292 * c433 + c229 * c463) ) )  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c288 * c350 + c104 * ( -0.339066672 * (  - c292 * c347)  + c293 * c347 + c294 * c346 + c112 * -2 * c292 * c349 + 0.0004076285162 * ( c295 * c349 + c115 * 2 * c263 * c338 + c296 * c348 + c114 * -3 * c292 * c440) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ?  - ( c257 * c361 + c62 * ( c248 * c353 + c44 * (  - ( (  - c351 * c250)  / c255 - ( ( c46 * 8 * c251)  / c255 - ( c464 * c254)  / c448) ) ) )  + c271 * c354 + c51 * ( -0.14670959 * (  - ( c265 * c358 + c59 * c466) )  + c266 * c358 + c59 * 0.1696874486 * c251 + c267 * c357 + c58 * -2 * ( c265 * c360 + c61 * c466)  + 0.0002280677172 * ( c268 * c360 + c61 * 2 * ( c467 + c56 * c465)  + c270 * c359 + c60 * -3 * ( c265 * c468 + c269 * c466) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c288 * c367 + c104 * ( -0.339066672 * (  - ( c292 * c364 + c113 * c469) )  + c293 * c364 + c113 * (  - 0.0552497195 * c251)  + c294 * c363 + c112 * -2 * ( c292 * c366 + c115 * c469)  + 0.0004076285162 * ( c295 * c366 + c115 * 2 * ( c467 + c110 * c465)  + c296 * c365 + c114 * -3 * ( c292 * c441 + c229 * c469) ) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c299 * c307 + c307 * c299 + c22 * ( c302 * c423 + c148 * 0.06 * ( c15 * c301 + c301 * c15 + c16 * (  - c300 * c424) )  + -0.14670959 * (  - c303 * c305)  + c304 * c305 + c305 * c304 + c29 * -2 * c303 * c306 + 0.0002280677172 * c31 * -3 * c303 * c426) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( c310 * c427 + c220 * 0.0031 * ( c15 * c309 + c309 * c15 + c105 * (  - c308 * c428) )  + -0.339066672 * (  - c311 * c313)  + c312 * c313 + c313 * c312 + c112 * -2 * c311 * c314 + 0.0004076285162 * c114 * -3 * c311 * c430)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c104 * ( c310 * c431 + c220 * 0.0031 * ( c15 * c327 + c309 * c45 + c105 * (  - c308 * c432) )  + -0.339066672 * (  - c311 * c331)  + c312 * c331 + c313 * c330 + c112 * -2 * c311 * c332 + 0.0004076285162 * c114 * -3 * c311 * c433)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ?  - ( c299 * c344 + c33 * c13 * (  - (  - c334 * c15)  / c145)  + c307 * c337 + c22 * ( -0.14670959 * (  - c303 * c341)  + c304 * c341 + c305 * c340 + c29 * -2 * c303 * c343 + 0.0002280677172 * ( c306 * c342 + c31 * -3 * c303 * c438) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.339066672 * (  - c311 * c347)  + c312 * c347 + c313 * c346 + c112 * -2 * c311 * c349 + 0.0004076285162 * ( c314 * c348 + c114 * -3 * c311 * c440) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.339066672 * (  - c311 * c364)  + c312 * c364 + c313 * c363 + c112 * -2 * c311 * c366 + 0.0004076285162 * ( c314 * c365 + c114 * -3 * c311 * c441) )  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c317 * c325 + c325 * c317 + c51 * ( c320 * c459 + c258 * 0.06 * ( c45 * c319 + c319 * c45 + c46 * (  - c318 * c460) )  + -0.14670959 * (  - c321 * c323)  + c322 * c323 + c323 * c322 + c58 * -2 * c321 * c324 + 0.0002280677172 * c60 * -3 * c321 * c462) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( c328 * c431 + c220 * 0.0031 * ( c45 * c327 + c327 * c45 + c105 * (  - c326 * c432) )  + -0.339066672 * (  - c329 * c331)  + c330 * c331 + c331 * c330 + c112 * -2 * c329 * c332 + 0.0004076285162 * c114 * -3 * c329 * c433)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.339066672 * (  - c329 * c347)  + c330 * c347 + c331 * c346 + c112 * -2 * c329 * c349 + 0.0004076285162 * ( c332 * c348 + c114 * -3 * c329 * c440) )  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ?  - ( c317 * c361 + c62 * c44 * (  - (  - c351 * c45)  / c255)  + c325 * c354 + c51 * ( -0.14670959 * (  - c321 * c358)  + c322 * c358 + c323 * c357 + c58 * -2 * c321 * c360 + 0.0002280677172 * ( c324 * c359 + c60 * -3 * c321 * c468) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.339066672 * (  - c329 * c364)  + c330 * c364 + c331 * c363 + c112 * -2 * c329 * c366 + 0.0004076285162 * ( c332 * c365 + c114 * -3 * c329 * c441) )  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ?  - ( c337 * c344 + c33 * c13 * (  - (  - c434 * c335)  / c378)  + c344 * c337 + c22 * ( -0.14670959 * (  - c339 * c341)  + c340 * c341 + c341 * c340 + c29 * -2 * c339 * c343 + 0.0002280677172 * ( c342 * c343 + c32 * c470 + c343 * c342 + c31 * -3 * c339 * c438) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.339066672 * (  - c345 * c347)  + c346 * c347 + c347 * c346 + c112 * -2 * c345 * c349 + 0.0004076285162 * ( c348 * c349 + c115 * c470 + c349 * c348 + c114 * -3 * c345 * c440) )  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.339066672 * (  - c345 * c364)  + c346 * c364 + c347 * c363 + c112 * -2 * c345 * c366 + 0.0004076285162 * ( c348 * c366 + c115 * 2 * c338 * c355 + c349 * c365 + c114 * -3 * c345 * c441) )  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ?  - ( c354 * c361 + c62 * c44 * (  - (  - c464 * c352)  / c448)  + c361 * c354 + c51 * ( -0.14670959 * (  - c356 * c358)  + c357 * c358 + c358 * c357 + c58 * -2 * c356 * c360 + 0.0002280677172 * ( c359 * c360 + c61 * c471 + c360 * c359 + c60 * -3 * c356 * c468) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.339066672 * (  - c362 * c364)  + c363 * c364 + c364 * c363 + c112 * -2 * c362 * c366 + 0.0004076285162 * ( c365 * c366 + c115 * c471 + c366 * c365 + c114 * -3 * c362 * c441) )  : 0.) : 0.);


            return result;
        }
    }
}

