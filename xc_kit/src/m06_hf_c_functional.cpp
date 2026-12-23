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
        XCFunctionalData m06_hf_c_functional(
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
            const double c29 = -0.234583 * c16 + 0.4736346 * c26;
            const double c30 = std::pow(c28, -2);
            const double c31 = -0.000991389 * std::pow(c16, 2) - 0.01146165 * c16 * c27;
            const double c32 = std::pow(c28, -3);
            const double c33 = horner(c25, 0.1023254, -2.453783, 29.1318, -0.3494358e2, 23.15955) + 0.8976746 * std::pow(c28, -1) + c29 * c30 + c31 * c32;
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
            const double c58 = -0.234583 * c46 + 0.4736346 * c55;
            const double c59 = std::pow(c57, -2);
            const double c60 = -0.000991389 * std::pow(c46, 2) - 0.01146165 * c46 * c56;
            const double c61 = std::pow(c57, -3);
            const double c62 = horner(c54, 0.1023254, -2.453783, 29.1318, -0.3494358e2, 23.15955) + 0.8976746 * std::pow(c57, -1) + c58 * c59 + c60 * c61;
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
            const double c112 = -0.1534002 * c105 - 0.18043042 * c109;
            const double c113 = std::pow(c111, -2);
            const double c114 = -0.001292037 * std::pow(c105, 2) - 0.0002352983 * c105 * c110;
            const double c115 = std::pow(c111, -3);
            const double c116 = horner(c108, 1.674634, 57.32017, 59.55416, -0.2311007e3, 125.5199) + -0.6746338 * std::pow(c111, -1) + c112 * c113 + c114 * c115;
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
            const double c148 = horner(c25, -2.453783, 0.582636e2, -0.10483074e3, 0.926382e2);
            const double c149 = std::pow(c23, -2);
            const double c150 = 0.06 * c139;
            const double c151 =  - c149 * c150;
            const double c152 = 0.06 * ( c24 * c139 + c16 * c151) ;
            const double c153 = 2 * c142;
            const double c154 = c139 + c153;
            const double c155 = 0.00515088 * c154;
            const double c156 = -0.234583 * c139 + 0.4736346 * c142;
            const double c157 = -2 * c32 * c155;
            const double c158 = -0.000991389 * 2 * c16 * c139 - 0.01146165 * ( c27 * c139 + c16 * c153) ;
            const double c159 = std::pow(c28, -4);
            const double c160 = -3 * c159 * c155;
            const double c161 = c148 * c152 + 0.8976746 * (  - c30 * c155)  + c30 * c156 + c29 * c157 + c32 * c158 + c31 * c160;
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
            const double c220 = horner(c108, 0.5732017e2, 0.11910832e3, -0.6933021e3, 0.5020796e3);
            const double c221 = std::pow(c106, -2);
            const double c222 = 0.0031 * c139;
            const double c223 =  - c221 * c222;
            const double c224 = 0.0031 * ( c107 * c139 + c105 * c223) ;
            const double c225 = 0.00304966 * c154;
            const double c226 = -0.1534002 * c139 - 0.18043042 * c142;
            const double c227 = -2 * c115 * c225;
            const double c228 = -0.001292037 * 2 * c105 * c139 - 0.0002352983 * ( c110 * c139 + c105 * c153) ;
            const double c229 = std::pow(c111, -4);
            const double c230 = -3 * c229 * c225;
            const double c231 = c220 * c224 + -0.6746338 * (  - c113 * c225)  + c113 * c226 + c112 * c227 + c115 * c228 + c114 * c230;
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
            const double c258 = horner(c54, -2.453783, 0.582636e2, -0.10483074e3, 0.926382e2);
            const double c259 = std::pow(c52, -2);
            const double c260 = 0.06 * c250;
            const double c261 =  - c259 * c260;
            const double c262 = 0.06 * ( c53 * c250 + c46 * c261) ;
            const double c263 = 2 * c252;
            const double c264 = c250 + c263;
            const double c265 = 0.00515088 * c264;
            const double c266 = -0.234583 * c250 + 0.4736346 * c252;
            const double c267 = -2 * c61 * c265;
            const double c268 = -0.000991389 * 2 * c46 * c250 - 0.01146165 * ( c56 * c250 + c46 * c263) ;
            const double c269 = std::pow(c57, -4);
            const double c270 = -3 * c269 * c265;
            const double c271 = c258 * c262 + 0.8976746 * (  - c59 * c265)  + c59 * c266 + c58 * c267 + c61 * c268 + c60 * c270;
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
            const double c293 = -0.1534002 * c250 - 0.18043042 * c252;
            const double c294 = -2 * c115 * c292;
            const double c295 = -0.001292037 * 2 * c105 * c250 - 0.0002352983 * ( c110 * c250 + c105 * c263) ;
            const double c296 = -3 * c229 * c292;
            const double c297 = c220 * c291 + -0.6746338 * (  - c113 * c292)  + c113 * c293 + c112 * c294 + c115 * c295 + c114 * c296;
            const double c298 =  - c15 / c20;
            const double c299 = c13 * c298;
            const double c300 = 0.06 * c15;
            const double c301 =  - c149 * c300;
            const double c302 = 0.06 * ( c24 * c15 + c16 * c301) ;
            const double c303 = 0.00515088 * c15;
            const double c304 = -0.234583 * c15;
            const double c305 = -2 * c32 * c303;
            const double c306 = -0.000991389 * 2 * c16 * c15 - 0.01146165 * c27 * c15;
            const double c307 = -3 * c159 * c303;
            const double c308 = c148 * c302 + 0.8976746 * (  - c30 * c303)  + c30 * c304 + c29 * c305 + c32 * c306 + c31 * c307;
            const double c309 = 0.0031 * c15;
            const double c310 =  - c221 * c309;
            const double c311 = 0.0031 * ( c107 * c15 + c105 * c310) ;
            const double c312 = 0.00304966 * c15;
            const double c313 = -0.1534002 * c15;
            const double c314 = -2 * c115 * c312;
            const double c315 = -0.001292037 * 2 * c105 * c15 - 0.0002352983 * c110 * c15;
            const double c316 = -3 * c229 * c312;
            const double c317 = c220 * c311 + -0.6746338 * (  - c113 * c312)  + c113 * c313 + c112 * c314 + c115 * c315 + c114 * c316;
            const double c318 =  - c45 / c49;
            const double c319 = c44 * c318;
            const double c320 = 0.06 * c45;
            const double c321 =  - c259 * c320;
            const double c322 = 0.06 * ( c53 * c45 + c46 * c321) ;
            const double c323 = 0.00515088 * c45;
            const double c324 = -0.234583 * c45;
            const double c325 = -2 * c61 * c323;
            const double c326 = -0.000991389 * 2 * c46 * c45 - 0.01146165 * c56 * c45;
            const double c327 = -3 * c269 * c323;
            const double c328 = c258 * c322 + 0.8976746 * (  - c59 * c323)  + c59 * c324 + c58 * c325 + c61 * c326 + c60 * c327;
            const double c329 = 0.0031 * c45;
            const double c330 =  - c221 * c329;
            const double c331 = 0.0031 * ( c107 * c45 + c105 * c330) ;
            const double c332 = 0.00304966 * c45;
            const double c333 = -0.1534002 * c45;
            const double c334 = -2 * c115 * c332;
            const double c335 = -0.001292037 * 2 * c105 * c45 - 0.0002352983 * c110 * c45;
            const double c336 = -3 * c229 * c332;
            const double c337 = c220 * c331 + -0.6746338 * (  - c113 * c332)  + c113 * c333 + c112 * c334 + c115 * c335 + c114 * c336;
            const double c338 = 8 * c18;
            const double c339 =  - c338 * c16;
            const double c340 =  - c339 / c145;
            const double c341 = c13 * c340;
            const double c342 = 2 * c18;
            const double c343 = 0.00515088 * c342;
            const double c344 = 0.4736346 * c18;
            const double c345 = -2 * c32 * c343;
            const double c346 =  - 0.01146165 * c16 * c342;
            const double c347 = -3 * c159 * c343;
            const double c348 = 0.8976746 * (  - c30 * c343)  + c30 * c344 + c29 * c345 + c32 * c346 + c31 * c347;
            const double c349 = 0.00304966 * c342;
            const double c350 =  - 0.18043042 * c18;
            const double c351 = -2 * c115 * c349;
            const double c352 =  - 0.0002352983 * c105 * c342;
            const double c353 = -3 * c229 * c349;
            const double c354 = -0.6746338 * (  - c113 * c349)  + c113 * c350 + c112 * c351 + c115 * c352 + c114 * c353;
            const double c355 = 8 * c47;
            const double c356 =  - c355 * c46;
            const double c357 =  - c356 / c255;
            const double c358 = c44 * c357;
            const double c359 = 2 * c47;
            const double c360 = 0.00515088 * c359;
            const double c361 = 0.4736346 * c47;
            const double c362 = -2 * c61 * c360;
            const double c363 =  - 0.01146165 * c46 * c359;
            const double c364 = -3 * c269 * c360;
            const double c365 = 0.8976746 * (  - c59 * c360)  + c59 * c361 + c58 * c362 + c61 * c363 + c60 * c364;
            const double c366 = 0.00304966 * c359;
            const double c367 =  - 0.18043042 * c47;
            const double c368 = -2 * c115 * c366;
            const double c369 =  - 0.0002352983 * c105 * c359;
            const double c370 = -3 * c229 * c366;
            const double c371 = -0.6746338 * (  - c113 * c366)  + c113 * c367 + c112 * c368 + c115 * c369 + c114 * c370;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c33 * c147 + c22 * c161)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c116 * c219 + c104 * c231 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c62 * c257 + c51 * c271)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c116 * c288 + c104 * c297 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c33 * c299 + c22 * c308)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * c317 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c62 * c319 + c51 * c328)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * c337 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ?  - ( c33 * c341 + c22 * c348)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * c354 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ?  - ( c62 * c358 + c51 * c365)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * c371 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c372 = c117 - 1;
            const double c373 = c121 * c3 * c117 * std::pow(c2, c372) * c121 + c118 * (  - 2 * c1 * Pi * c119)  / std::pow(c120, 2);
            const double c374 = c373 / 4.;
            const double c375 = c127 - 1;
            const double c376 = c135 + c135 + rhoa * 0.0310907 * ( c123 * c134 + c11 * ( 0.20548 * c373)  / 4. + c134 * c123 + c5 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c374 / c125 - ( 2 * c126 * c124)  / std::pow(c125, 2))  + ( 6.1977 * c373)  / 4. + 3.3662 * ( c124 * c8 * c127 * std::pow(c6, c375) * c124 + c128 * c374)  + 0.62517 * 2 * ( std::pow(c124, 2) + c6 * c374) ) )  / c131 - ( 2 * c9 * c129 * c130)  / std::pow(c131, 2))  / c133 - std::pow(c132, 2) / std::pow(c133, 2)) ) ;
            const double c377 = c137 - 1;
            const double c378 = gammaaa * c14 * c137 * std::pow(rhoa, c377);
            const double c379 = c143 * c139;
            const double c380 = c140 - 1;
            const double c381 = taua * c17 * c140 * std::pow(rhoa, c380);
            const double c382 = std::pow(c145, 2);
            const double c383 = horner(c25, 0.582636e2, -0.20966148e3, 0.2779146e3);
            const double c384 = std::pow(c23, -3);
            const double c385 = 2 * c381;
            const double c386 = c378 + c385;
            const double c387 = 0.00515088 * c386;
            const double c388 = std::pow(c139, 2);
            const double c389 = c139 * c153;
            const double c390 = c153 * c139;
            const double c391 = std::pow(c28, -5);
            const double c392 = 2 * c63;
            const double c393 = c392 * c162;
            const double c394 = std::pow(c163, 2);
            const double c395 = (  - c393)  / c394;
            const double c396 = c392 * c165;
            const double c397 = c172 * c3 * c117 * std::pow(c72, c372) * c172 + c170 * (  - 2 * c71 * Pi * c119)  / std::pow(c171, 2);
            const double c398 = c397 / 4.;
            const double c399 = c398 / c176 - ( 2 * c177 * c175)  / std::pow(c176, 2);
            const double c400 = c175 * c8 * c127 * std::pow(c75, c375) * c175 + c178 * c398;
            const double c401 = 2 * ( std::pow(c175, 2) + c75 * c398) ;
            const double c402 = c86 * ( c174 * c186 + c81 * ( 0.11125 * c397)  / 4. + c186 * c174 + c74 * ( ( (  - 0.0337738 * ( 10.357 * c399 + ( 3.6231 * c397)  / 4. + 0.88026 * c400 + 0.49671 * c401) )  / c183 - ( 2 * c79 * c181 * c182)  / std::pow(c183, 2))  / c185 - std::pow(c184, 2) / std::pow(c185, 2)) ) ;
            const double c403 = c196 * c187;
            const double c404 = c189 - 1;
            const double c405 = c189 * std::pow(c83, c404);
            const double c406 = c392 * c191;
            const double c407 = c189 * std::pow(c85, c404);
            const double c408 = c392 * c194;
            const double c409 = c192 * c84 * c405 * c192 + c190 * (  - c406)  / c394 + c195 * c84 * c407 * c195 + c193 * (  - c408)  / c394;
            const double c410 = 0.0621814 * ( c198 * c204 + c93 * ( 0.2137 * c397)  / 4. + c204 * c198 + c90 * ( ( (  - 0.0621814 * ( 7.5957 * c399 + ( 3.5876 * c397)  / 4. + 1.6382 * c400 + 0.49294 * c401) )  / c201 - ( 2 * c91 * c199 * c200)  / std::pow(c201, 2))  / c203 - std::pow(c202, 2) / std::pow(c203, 2)) ) ;
            const double c411 = c86 * ( c410 - 0.0310907 * ( c208 * c214 + c99 * ( 0.20548 * c397)  / 4. + c214 * c208 + c96 * ( ( (  - 0.0310907 * ( 0.141189e2 * c399 + ( 6.1977 * c397)  / 4. + 3.3662 * c400 + 0.62517 * c401) )  / c211 - ( 2 * c97 * c209 * c210)  / std::pow(c211, 2))  / c213 - std::pow(c212, 2) / std::pow(c213, 2)) ) ) ;
            const double c412 = c196 * c215;
            const double c413 = horner(c108, 0.11910832e3, -0.13866042e4, 0.15062388e4);
            const double c414 = std::pow(c106, -3);
            const double c415 = 0.00304966 * c386;
            const double c416 = std::pow(c111, -5);
            const double c417 = 2 / c163;
            const double c418 = c417 - c393 / c394;
            const double c419 = c187 * c283 + c402;
            const double c420 = c84 * c405 * c280;
            const double c421 = 1.9999999999999998 / c163;
            const double c422 = c84 * c407 * c282;
            const double c423 = c192 * c420 + c190 * ( c421 - c406 / c394)  + c195 * c422 + c193 * (  - ( c421 + c408 / c394) ) ;
            const double c424 = 3 * c68 * c273;
            const double c425 = c215 * c283 + c411;
            const double c426 = c413 * c291;
            const double c427 = -2 * c414 * c289;
            const double c428 = -4 * c416 * c292;
            const double c429 = c383 * c302;
            const double c430 = -2 * c384 * c300;
            const double c431 = 0.00515088 * c138;
            const double c432 = c139 * c15;
            const double c433 = c153 * c15;
            const double c434 = -4 * c391 * c303;
            const double c435 = c413 * c311;
            const double c436 = -2 * c414 * c309;
            const double c437 = 0.00304966 * c138;
            const double c438 = -4 * c416 * c312;
            const double c439 = c413 * c331;
            const double c440 = -2 * c414 * c329;
            const double c441 = -4 * c416 * c332;
            const double c442 = 2 * c20 * c338;
            const double c443 = 2 * c141;
            const double c444 = 0.00515088 * c443;
            const double c445 = c139 * c342;
            const double c446 = -4 * c391 * c343;
            const double c447 = 0.00304966 * c443;
            const double c448 = -4 * c416 * c349;
            const double c449 = -4 * c416 * c366;
            const double c450 = c234 * c3 * c117 * std::pow(c35, c372) * c234 + c232 * (  - 2 * c34 * Pi * c119)  / std::pow(c233, 2);
            const double c451 = c450 / 4.;
            const double c452 = c247 + c247 + rhob * 0.0310907 * ( c236 * c246 + c42 * ( 0.20548 * c450)  / 4. + c246 * c236 + c37 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c451 / c238 - ( 2 * c239 * c237)  / std::pow(c238, 2))  + ( 6.1977 * c450)  / 4. + 3.3662 * ( c237 * c8 * c127 * std::pow(c38, c375) * c237 + c240 * c451)  + 0.62517 * 2 * ( std::pow(c237, 2) + c38 * c451) ) )  / c243 - ( 2 * c40 * c241 * c242)  / std::pow(c243, 2))  / c245 - std::pow(c244, 2) / std::pow(c245, 2)) ) ;
            const double c453 = gammabb * c14 * c137 * std::pow(rhob, c377);
            const double c454 = c253 * c250;
            const double c455 = taub * c17 * c140 * std::pow(rhob, c380);
            const double c456 = std::pow(c255, 2);
            const double c457 = horner(c54, 0.582636e2, -0.20966148e3, 0.2779146e3);
            const double c458 = std::pow(c52, -3);
            const double c459 = 2 * c455;
            const double c460 = c453 + c459;
            const double c461 = 0.00515088 * c460;
            const double c462 = std::pow(c250, 2);
            const double c463 = c250 * c263;
            const double c464 = c263 * c250;
            const double c465 = std::pow(c57, -5);
            const double c466 = (  - c392 * c272)  / c394;
            const double c467 = c280 * c420 + c190 * (  - c392 * c279)  / c394 + c282 * c422 + c193 * (  - c392 * c281)  / c394;
            const double c468 = 0.00304966 * c460;
            const double c469 = c457 * c322;
            const double c470 = -2 * c458 * c320;
            const double c471 = 0.00515088 * c249;
            const double c472 = c250 * c45;
            const double c473 = c263 * c45;
            const double c474 = -4 * c465 * c323;
            const double c475 = 0.00304966 * c249;
            const double c476 = 2 * c49 * c355;
            const double c477 = 2 * c251;
            const double c478 = 0.00515088 * c477;
            const double c479 = c250 * c359;
            const double c480 = -4 * c465 * c360;
            const double c481 = 0.00304966 * c477;
            const double c482 = 2 * std::pow(c15, 2);
            const double c483 = c15 * c342;
            const double c484 = 2 * std::pow(c45, 2);
            const double c485 = c45 * c359;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c147 * c161 + c33 * ( c136 * c146 + c21 * c376 + c146 * c136 + c13 * (  - ( c378 / c20 - c379 / c145 - ( ( c16 * 8 * c381 + c379)  / c145 - ( 2 * c20 * c143 * c144)  / c382) ) ) )  + c161 * c147 + c22 * ( c152 * c383 * c152 + c148 * 0.06 * ( c139 * c151 + c24 * c378 + c151 * c139 + c16 * (  - ( c150 * -2 * c384 * c150 + c149 * 0.06 * c378) ) )  + 0.8976746 * (  - ( c155 * c157 + c30 * c387) )  + c156 * c157 + c30 * ( -0.234583 * c378 + 0.4736346 * c381)  + c157 * c156 + c29 * -2 * ( c155 * c160 + c32 * c387)  + c158 * c160 + c32 * ( -0.000991389 * 2 * ( c388 + c16 * c378)  - 0.01146165 * ( c389 + c27 * c378 + c390 + c16 * c385) )  + c160 * c158 + c31 * -3 * ( c155 * -4 * c391 * c155 + c159 * c387) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c219 * c231 + c116 * ( c218 + c218 + c63 * ( ( c169 * c197 + c87 * ( c167 * c168 + c69 * ( c164 * c166 + c65 * c395 + c166 * c164 + c64 * (  - c396)  / c394)  + c168 * c167 + c66 * 2 * ( std::pow(c164, 2) + c67 * c395) )  + c197 * c169 + c70 * 0.0337738 * ( c187 * c196 + c402 + c403 + c82 * c409) )  / c89 - c410 + ( c207 * c217 + c101 * 4 * ( c164 * 3 * c68 * c164 + c206 * c395)  + c217 * c207 + c95 * ( c215 * c196 + c411 + c412 + c100 * c409) )  / c102)  + c376)  + c231 * c219 + c104 * ( c224 * c413 * c224 + c220 * 0.0031 * ( c139 * c223 + c107 * c378 + c223 * c139 + c105 * (  - ( c222 * -2 * c414 * c222 + c221 * 0.0031 * c378) ) )  + -0.6746338 * (  - ( c225 * c227 + c113 * c415) )  + c226 * c227 + c113 * ( -0.1534002 * c378 - 0.18043042 * c381)  + c227 * c226 + c112 * -2 * ( c225 * c230 + c115 * c415)  + c228 * c230 + c115 * ( -0.001292037 * 2 * ( c388 + c105 * c378)  - 0.0002352983 * ( c389 + c110 * c378 + c390 + c105 * c385) )  + c230 * c228 + c114 * -3 * ( c225 * -4 * c416 * c225 + c229 * c415) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c219 * c297 + c116 * ( c287 + c218 + c63 * ( ( c169 * c284 + c87 * ( c167 * c277 + c69 * ( c164 * c275 + c65 * c418 + c166 * c273 + c64 * (  - ( c417 + c396 / c394) ) )  + c168 * c276 + c66 * 2 * ( c164 * c273 + c67 * c418) )  + c197 * c278 + c70 * 0.0337738 * ( c419 + c403 + c82 * c423) )  / c89 - c410 + ( c207 * c286 + c101 * 4 * ( c164 * c424 + c206 * c418)  + c217 * c285 + c95 * ( c425 + c412 + c100 * c423) )  / c102) )  + c231 * c288 + c104 * ( c224 * c426 + c220 * 0.0031 * ( c139 * c290 + c223 * c250 + c105 * (  - c222 * c427) )  + -0.6746338 * (  - c225 * c294)  + c226 * c294 + c227 * c293 + c112 * -2 * c225 * c296 + c228 * c296 + c115 * ( -0.001292037 * 2 * c139 * c250 - 0.0002352983 * ( c139 * c263 + c153 * c250) )  + c230 * c295 + c114 * -3 * c225 * c428)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c147 * c308 + c33 * ( c136 * c298 + c13 * (  - ( c138 / c20 - ( c143 * c15)  / c145) ) )  + c161 * c299 + c22 * ( c152 * c429 + c148 * 0.06 * ( c139 * c301 + c24 * c138 + c151 * c15 + c16 * (  - ( c150 * c430 + c149 * 0.06 * c138) ) )  + 0.8976746 * (  - ( c155 * c305 + c30 * c431) )  + c156 * c305 + c30 * -0.234583 * c138 + c157 * c304 + c29 * -2 * ( c155 * c307 + c32 * c431)  + c158 * c307 + c32 * ( -0.000991389 * 2 * ( c432 + c16 * c138)  - 0.01146165 * ( c27 * c138 + c433) )  + c160 * c306 + c31 * -3 * ( c155 * c434 + c159 * c431) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c219 * c317 + c104 * ( c224 * c435 + c220 * 0.0031 * ( c139 * c310 + c107 * c138 + c223 * c15 + c105 * (  - ( c222 * c436 + c221 * 0.0031 * c138) ) )  + -0.6746338 * (  - ( c225 * c314 + c113 * c437) )  + c226 * c314 + c113 * -0.1534002 * c138 + c227 * c313 + c112 * -2 * ( c225 * c316 + c115 * c437)  + c228 * c316 + c115 * ( -0.001292037 * 2 * ( c432 + c105 * c138)  - 0.0002352983 * ( c110 * c138 + c433) )  + c230 * c315 + c114 * -3 * ( c225 * c438 + c229 * c437) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c219 * c337 + c104 * ( c224 * c439 + c220 * 0.0031 * ( c139 * c330 + c223 * c45 + c105 * (  - c222 * c440) )  + -0.6746338 * (  - c225 * c334)  + c226 * c334 + c227 * c333 + c112 * -2 * c225 * c336 + c228 * c336 + c115 * ( -0.001292037 * 2 * c139 * c45 - 0.0002352983 * c153 * c45)  + c230 * c335 + c114 * -3 * c225 * c441)  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ?  - ( c147 * c348 + c33 * ( c136 * c340 + c13 * (  - ( (  - c338 * c139)  / c145 - ( ( c16 * 8 * c141)  / c145 - ( c442 * c144)  / c382) ) ) )  + c161 * c341 + c22 * ( 0.8976746 * (  - ( c155 * c345 + c30 * c444) )  + c156 * c345 + c30 * 0.4736346 * c141 + c157 * c344 + c29 * -2 * ( c155 * c347 + c32 * c444)  + c158 * c347 + c32 * (  - 0.01146165 * ( c445 + c16 * c443) )  + c160 * c346 + c31 * -3 * ( c155 * c446 + c159 * c444) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c219 * c354 + c104 * ( -0.6746338 * (  - ( c225 * c351 + c113 * c447) )  + c226 * c351 + c113 * (  - 0.18043042 * c141)  + c227 * c350 + c112 * -2 * ( c225 * c353 + c115 * c447)  + c228 * c353 + c115 * (  - 0.0002352983 * ( c445 + c105 * c443) )  + c230 * c352 + c114 * -3 * ( c225 * c448 + c229 * c447) )  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c219 * c371 + c104 * ( -0.6746338 * (  - c225 * c368)  + c226 * c368 + c227 * c367 + c112 * -2 * c225 * c370 + c228 * c370 + c115 * (  - 0.0002352983 * c139 * c359)  + c230 * c369 + c114 * -3 * c225 * c449)  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c257 * c271 + c62 * ( c248 * c256 + c50 * c452 + c256 * c248 + c44 * (  - ( c453 / c49 - c454 / c255 - ( ( c46 * 8 * c455 + c454)  / c255 - ( 2 * c49 * c253 * c254)  / c456) ) ) )  + c271 * c257 + c51 * ( c262 * c457 * c262 + c258 * 0.06 * ( c250 * c261 + c53 * c453 + c261 * c250 + c46 * (  - ( c260 * -2 * c458 * c260 + c259 * 0.06 * c453) ) )  + 0.8976746 * (  - ( c265 * c267 + c59 * c461) )  + c266 * c267 + c59 * ( -0.234583 * c453 + 0.4736346 * c455)  + c267 * c266 + c58 * -2 * ( c265 * c270 + c61 * c461)  + c268 * c270 + c61 * ( -0.000991389 * 2 * ( c462 + c46 * c453)  - 0.01146165 * ( c463 + c56 * c453 + c464 + c46 * c459) )  + c270 * c268 + c60 * -3 * ( c265 * -4 * c465 * c265 + c269 * c461) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c288 * c297 + c116 * ( c287 + c287 + c63 * ( ( c278 * c284 + c87 * ( c276 * c277 + c69 * ( c273 * c275 + c65 * c466 + c275 * c273 + c64 * (  - c392 * c274)  / c394)  + c277 * c276 + c66 * 2 * ( std::pow(c273, 2) + c67 * c466) )  + c284 * c278 + c70 * 0.0337738 * ( c419 + c283 * c187 + c82 * c467) )  / c89 - c410 + ( c285 * c286 + c101 * 4 * ( c273 * c424 + c206 * c466)  + c286 * c285 + c95 * ( c425 + c283 * c215 + c100 * c467) )  / c102)  + c452)  + c297 * c288 + c104 * ( c291 * c426 + c220 * 0.0031 * ( c250 * c290 + c107 * c453 + c290 * c250 + c105 * (  - ( c289 * c427 + c221 * 0.0031 * c453) ) )  + -0.6746338 * (  - ( c292 * c294 + c113 * c468) )  + c293 * c294 + c113 * ( -0.1534002 * c453 - 0.18043042 * c455)  + c294 * c293 + c112 * -2 * ( c292 * c296 + c115 * c468)  + c295 * c296 + c115 * ( -0.001292037 * 2 * ( c462 + c105 * c453)  - 0.0002352983 * ( c463 + c110 * c453 + c464 + c105 * c459) )  + c296 * c295 + c114 * -3 * ( c292 * c428 + c229 * c468) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c288 * c317 + c104 * ( c291 * c435 + c220 * 0.0031 * ( c250 * c310 + c290 * c15 + c105 * (  - c289 * c436) )  + -0.6746338 * (  - c292 * c314)  + c293 * c314 + c294 * c313 + c112 * -2 * c292 * c316 + c295 * c316 + c115 * ( -0.001292037 * 2 * c250 * c15 - 0.0002352983 * c263 * c15)  + c296 * c315 + c114 * -3 * c292 * c438)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c257 * c328 + c62 * ( c248 * c318 + c44 * (  - ( c249 / c49 - ( c253 * c45)  / c255) ) )  + c271 * c319 + c51 * ( c262 * c469 + c258 * 0.06 * ( c250 * c321 + c53 * c249 + c261 * c45 + c46 * (  - ( c260 * c470 + c259 * 0.06 * c249) ) )  + 0.8976746 * (  - ( c265 * c325 + c59 * c471) )  + c266 * c325 + c59 * -0.234583 * c249 + c267 * c324 + c58 * -2 * ( c265 * c327 + c61 * c471)  + c268 * c327 + c61 * ( -0.000991389 * 2 * ( c472 + c46 * c249)  - 0.01146165 * ( c56 * c249 + c473) )  + c270 * c326 + c60 * -3 * ( c265 * c474 + c269 * c471) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c288 * c337 + c104 * ( c291 * c439 + c220 * 0.0031 * ( c250 * c330 + c107 * c249 + c290 * c45 + c105 * (  - ( c289 * c440 + c221 * 0.0031 * c249) ) )  + -0.6746338 * (  - ( c292 * c334 + c113 * c475) )  + c293 * c334 + c113 * -0.1534002 * c249 + c294 * c333 + c112 * -2 * ( c292 * c336 + c115 * c475)  + c295 * c336 + c115 * ( -0.001292037 * 2 * ( c472 + c105 * c249)  - 0.0002352983 * ( c110 * c249 + c473) )  + c296 * c335 + c114 * -3 * ( c292 * c441 + c229 * c475) )  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c288 * c354 + c104 * ( -0.6746338 * (  - c292 * c351)  + c293 * c351 + c294 * c350 + c112 * -2 * c292 * c353 + c295 * c353 + c115 * (  - 0.0002352983 * c250 * c342)  + c296 * c352 + c114 * -3 * c292 * c448)  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ?  - ( c257 * c365 + c62 * ( c248 * c357 + c44 * (  - ( (  - c355 * c250)  / c255 - ( ( c46 * 8 * c251)  / c255 - ( c476 * c254)  / c456) ) ) )  + c271 * c358 + c51 * ( 0.8976746 * (  - ( c265 * c362 + c59 * c478) )  + c266 * c362 + c59 * 0.4736346 * c251 + c267 * c361 + c58 * -2 * ( c265 * c364 + c61 * c478)  + c268 * c364 + c61 * (  - 0.01146165 * ( c479 + c46 * c477) )  + c270 * c363 + c60 * -3 * ( c265 * c480 + c269 * c478) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c288 * c371 + c104 * ( -0.6746338 * (  - ( c292 * c368 + c113 * c481) )  + c293 * c368 + c113 * (  - 0.18043042 * c251)  + c294 * c367 + c112 * -2 * ( c292 * c370 + c115 * c481)  + c295 * c370 + c115 * (  - 0.0002352983 * ( c479 + c105 * c477) )  + c296 * c369 + c114 * -3 * ( c292 * c449 + c229 * c481) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c299 * c308 + c308 * c299 + c22 * ( c302 * c429 + c148 * 0.06 * ( c15 * c301 + c301 * c15 + c16 * (  - c300 * c430) )  + 0.8976746 * (  - c303 * c305)  + c304 * c305 + c305 * c304 + c29 * -2 * c303 * c307 + c306 * c307 + c32 * -0.000991389 * c482 + c307 * c306 + c31 * -3 * c303 * c434) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( c311 * c435 + c220 * 0.0031 * ( c15 * c310 + c310 * c15 + c105 * (  - c309 * c436) )  + -0.6746338 * (  - c312 * c314)  + c313 * c314 + c314 * c313 + c112 * -2 * c312 * c316 + c315 * c316 + c115 * -0.001292037 * c482 + c316 * c315 + c114 * -3 * c312 * c438)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c104 * ( c311 * c439 + c220 * 0.0031 * ( c15 * c330 + c310 * c45 + c105 * (  - c309 * c440) )  + -0.6746338 * (  - c312 * c334)  + c313 * c334 + c314 * c333 + c112 * -2 * c312 * c336 + c315 * c336 + c115 * -0.001292037 * 2 * c15 * c45 + c316 * c335 + c114 * -3 * c312 * c441)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ?  - ( c299 * c348 + c33 * c13 * (  - (  - c338 * c15)  / c145)  + c308 * c341 + c22 * ( 0.8976746 * (  - c303 * c345)  + c304 * c345 + c305 * c344 + c29 * -2 * c303 * c347 + c306 * c347 + c32 * (  - 0.01146165 * c483)  + c307 * c346 + c31 * -3 * c303 * c446) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.6746338 * (  - c312 * c351)  + c313 * c351 + c314 * c350 + c112 * -2 * c312 * c353 + c315 * c353 + c115 * (  - 0.0002352983 * c483)  + c316 * c352 + c114 * -3 * c312 * c448)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.6746338 * (  - c312 * c368)  + c313 * c368 + c314 * c367 + c112 * -2 * c312 * c370 + c315 * c370 + c115 * (  - 0.0002352983 * c15 * c359)  + c316 * c369 + c114 * -3 * c312 * c449)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c319 * c328 + c328 * c319 + c51 * ( c322 * c469 + c258 * 0.06 * ( c45 * c321 + c321 * c45 + c46 * (  - c320 * c470) )  + 0.8976746 * (  - c323 * c325)  + c324 * c325 + c325 * c324 + c58 * -2 * c323 * c327 + c326 * c327 + c61 * -0.000991389 * c484 + c327 * c326 + c60 * -3 * c323 * c474) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( c331 * c439 + c220 * 0.0031 * ( c45 * c330 + c330 * c45 + c105 * (  - c329 * c440) )  + -0.6746338 * (  - c332 * c334)  + c333 * c334 + c334 * c333 + c112 * -2 * c332 * c336 + c335 * c336 + c115 * -0.001292037 * c484 + c336 * c335 + c114 * -3 * c332 * c441)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.6746338 * (  - c332 * c351)  + c333 * c351 + c334 * c350 + c112 * -2 * c332 * c353 + c335 * c353 + c115 * (  - 0.0002352983 * c45 * c342)  + c336 * c352 + c114 * -3 * c332 * c448)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ?  - ( c319 * c365 + c62 * c44 * (  - (  - c355 * c45)  / c255)  + c328 * c358 + c51 * ( 0.8976746 * (  - c323 * c362)  + c324 * c362 + c325 * c361 + c58 * -2 * c323 * c364 + c326 * c364 + c61 * (  - 0.01146165 * c485)  + c327 * c363 + c60 * -3 * c323 * c480) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.6746338 * (  - c332 * c368)  + c333 * c368 + c334 * c367 + c112 * -2 * c332 * c370 + c335 * c370 + c115 * (  - 0.0002352983 * c485)  + c336 * c369 + c114 * -3 * c332 * c449)  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ?  - ( c341 * c348 + c33 * c13 * (  - (  - c442 * c339)  / c382)  + c348 * c341 + c22 * ( 0.8976746 * (  - c343 * c345)  + c344 * c345 + c345 * c344 + c29 * -2 * c343 * c347 + c346 * c347 + c347 * c346 + c31 * -3 * c343 * c446) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.6746338 * (  - c349 * c351)  + c350 * c351 + c351 * c350 + c112 * -2 * c349 * c353 + c352 * c353 + c353 * c352 + c114 * -3 * c349 * c448)  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.6746338 * (  - c349 * c368)  + c350 * c368 + c351 * c367 + c112 * -2 * c349 * c370 + c352 * c370 + c353 * c369 + c114 * -3 * c349 * c449)  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ?  - ( c358 * c365 + c62 * c44 * (  - (  - c476 * c356)  / c456)  + c365 * c358 + c51 * ( 0.8976746 * (  - c360 * c362)  + c361 * c362 + c362 * c361 + c58 * -2 * c360 * c364 + c363 * c364 + c364 * c363 + c60 * -3 * c360 * c480) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c104 * ( -0.6746338 * (  - c366 * c368)  + c367 * c368 + c368 * c367 + c112 * -2 * c366 * c370 + c369 * c370 + c370 * c369 + c114 * -3 * c366 * c449)  : 0.) : 0.);


            return result;
        }
    }
}

