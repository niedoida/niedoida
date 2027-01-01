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
        XCFunctionalData wb97x_d3_xc_functional(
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

            const double c1 = std::pow(rhoa, 1.33333333333333333333);
            const double c2 = std::pow(rhoa, 0.33333333333333333333);
            const double c3 = 3.89777708972075395896 * c2;
            const double c4 = 0.125 * std::pow(c3, -1);
            const double c5 = attenuation(0, c4);
            const double c6 = c1 * c5;
            const double c7 = std::pow(rhoa, -2.66666666666666666666);
            const double c8 = gammaaa * c7;
            const double c9 = 0.004 * c8 + 1.;
            const double c10 = std::pow(c9, -1);
            const double c11 = 0.004 * c8 * c10;
            const double c12 = horner(c11, 0.804272, 0.698900, 0.508940, -3.744903, 10.060790);
            const double c13 = std::pow(rhob, 1.33333333333333333333);
            const double c14 = std::pow(rhob, 0.33333333333333333333);
            const double c15 = 3.89777708972075395896 * c14;
            const double c16 = 0.125 * std::pow(c15, -1);
            const double c17 = attenuation(0, c16);
            const double c18 = c13 * c17;
            const double c19 = std::pow(rhob, -2.66666666666666666666);
            const double c20 = gammabb * c19;
            const double c21 = 0.004 * c20 + 1.;
            const double c22 = std::pow(c21, -1);
            const double c23 = 0.004 * c20 * c22;
            const double c24 = horner(c23, 0.804272, 0.698900, 0.508940, -3.744903, 10.060790);
            const double c25 = 4. * Pi * rhoa;
            const double c26 = 3. / c25;
            const double c27 = std::pow(c26, 0.33333333333333333333);
            const double c28 = 0.20548 * c27 + 1.;
            const double c29 = std::sqrt(c27);
            const double c30 = 0.03109 * ( 14.1189 * c29 + 6.1977 * c27 + 3.3662 * c27 * c29 + 0.62517 * std::pow(c26, 0.66666666666666666666)) ;
            const double c31 = 1. / c30;
            const double c32 = std::log1p(c31);
            const double c33 = 0.03109 * c28 * c32;
            const double c34 = rhoa * c33;
            const double c35 = 0.2 * c8 + 1.;
            const double c36 = std::pow(c35, -1);
            const double c37 = 0.2 * c8 * c36;
            const double c38 = horner(c37, 1.000000, -4.868902, 21.295726, -36.020866, 19.177018);
            const double c39 = 4. * Pi * rhob;
            const double c40 = 3. / c39;
            const double c41 = std::pow(c40, 0.33333333333333333333);
            const double c42 = 0.20548 * c41 + 1.;
            const double c43 = std::sqrt(c41);
            const double c44 = 0.03109 * ( 14.1189 * c43 + 6.1977 * c41 + 3.3662 * c41 * c43 + 0.62517 * std::pow(c40, 0.66666666666666666666)) ;
            const double c45 = 1. / c44;
            const double c46 = std::log1p(c45);
            const double c47 = 0.03109 * c42 * c46;
            const double c48 = rhob * c47;
            const double c49 = 0.2 * c20 + 1.;
            const double c50 = std::pow(c49, -1);
            const double c51 = 0.2 * c20 * c50;
            const double c52 = horner(c51, 1.000000, -4.868902, 21.295726, -36.020866, 19.177018);
            const double c53 = rhoa + rhob;
            const double c54 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c55 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c56 = c54 * c55;
            const double c57 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c58 = std::pow(c57, 2);
            const double c59 = c58 + 1.;
            const double c60 = c56 * c59;
            const double c61 = 4. * Pi * c53;
            const double c62 = 3. / c61;
            const double c63 = std::pow(c62, 0.33333333333333333333);
            const double c64 = 0.11125 * c63 + 1.;
            const double c65 = std::sqrt(c63);
            const double c66 = c63 * c65;
            const double c67 = std::pow(c62, 0.66666666666666666666);
            const double c68 = 0.033774 * ( 10.357 * c65 + 3.6231 * c63 + 0.88026 * c66 + 0.49671 * c67) ;
            const double c69 = 1. / c68;
            const double c70 = std::log1p(c69);
            const double c71 = c64 * c70;
            const double c72 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c73 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c74 = 0.5 * ( std::pow(c72, 1.33333333333333333333) + std::pow(c73, 1.33333333333333333333) - 2.) ;
            const double c75 = 0.033774 * c71 * c74;
            const double c76 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c77 = 1.709921 * c76;
            const double c78 = 0.21370 * c63 + 1.;
            const double c79 = 0.062182 * ( 7.5957 * c65 + 3.5876 * c63 + 1.6382 * c66 + 0.49294 * c67) ;
            const double c80 = 1. / c79;
            const double c81 = std::log1p(c80);
            const double c82 = 0.062182 * c78 * c81;
            const double c83 = std::pow(c57, 4);
            const double c84 = 0.20548 * c63 + 1.;
            const double c85 = 0.03109 * ( 14.1189 * c65 + 6.1977 * c63 + 3.3662 * c66 + 0.62517 * c67) ;
            const double c86 = 1. / c85;
            const double c87 = std::log1p(c86);
            const double c88 = c82 - 0.03109 * c84 * c87;
            const double c89 = c88 * c74;
            const double c90 = ( c60 * c75)  / c77 - c82 + ( c83 * c89)  / c76;
            const double c91 = c53 * c90 + c34 + c48;
            const double c92 = 0.006 * ( c8 + c20) ;
            const double c93 = c92 / 2. + 1.;
            const double c94 = std::pow(c93, -1);
            const double c95 = ( c94 * c92)  / 2.;
            const double c96 = horner(c95, 1.000000, 2.433266, -15.446008, 17.644390, -8.879494);
            result.e = (rhoa >= eps ? -0.930525736349100025 * c6 * c12 : 0.) + (rhob >= eps ? -0.930525736349100025 * c18 * c24 : 0.) + (rhoa >= eps ?  - c34 * c38 : 0.) + (rhob >= eps ?  - c48 * c52 : 0.) + (rhoa >= eps ? (rhob >= eps ? c91 * c96 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c97 = 1.33333333333333333333 * c2;
            const double c98 = attenuation(1, c4);
            const double c99 = std::pow(c3, -2);
            const double c100 = 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c101 = 3.89777708972075395896 * c100;
            const double c102 = 0.125 * (  - c99 * c101) ;
            const double c103 = c98 * c102;
            const double c104 = c5 * c97 + c1 * c103;
            const double c105 = horner(c11, 0.6989, 1.01788, -11.234709, 40.24316);
            const double c106 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c107 = gammaaa * c106;
            const double c108 = std::pow(c9, -2);
            const double c109 = 0.004 * c107;
            const double c110 =  - c108 * c109;
            const double c111 = 0.004 * ( c10 * c107 + c8 * c110) ;
            const double c112 = c105 * c111;
            const double c113 = std::pow(c26, -0.66666666666666666666);
            const double c114 = 4. * Pi;
            const double c115 = -3. * c114;
            const double c116 = std::pow(c25, 2);
            const double c117 = c115 / c116;
            const double c118 = 0.33333333333333333333 * c113 * c117;
            const double c119 = 0.20548 * c118;
            const double c120 = 2. * c29;
            const double c121 = c118 / c120;
            const double c122 = std::pow(c26, -0.33333333333333333333);
            const double c123 = 0.03109 * ( 14.1189 * c121 + 6.1977 * c118 + 3.3662 * ( c29 * c118 + c27 * c121)  + 0.62517 * 0.66666666666666666666 * c122 * c117) ;
            const double c124 =  - c123;
            const double c125 = std::pow(c30, 2);
            const double c126 = c124 / c125;
            const double c127 = c31 + 1.;
            const double c128 = c126 / c127;
            const double c129 = 0.03109 * ( c32 * c119 + c28 * c128) ;
            const double c130 = c33 + rhoa * c129;
            const double c131 = horner(c37, -4.868902, 42.591452, -108.062598, 76.708072);
            const double c132 = std::pow(c35, -2);
            const double c133 = 0.2 * c107;
            const double c134 =  - c132 * c133;
            const double c135 = 0.2 * ( c36 * c107 + c8 * c134) ;
            const double c136 = c131 * c135;
            const double c137 = 2. * rhob;
            const double c138 = std::pow(c53, 2);
            const double c139 = c137 / c138;
            const double c140 = -2. * rhob;
            const double c141 = c140 / c138;
            const double c142 = c55 * c139 + c54 * c141;
            const double c143 = 2. * c57 * c139;
            const double c144 = c59 * c142 + c56 * c143;
            const double c145 = std::pow(c62, -0.66666666666666666666);
            const double c146 = std::pow(c61, 2);
            const double c147 = c115 / c146;
            const double c148 = 0.33333333333333333333 * c145 * c147;
            const double c149 = 0.11125 * c148;
            const double c150 = 2. * c65;
            const double c151 = c148 / c150;
            const double c152 = c65 * c148 + c63 * c151;
            const double c153 = std::pow(c62, -0.33333333333333333333);
            const double c154 = 0.66666666666666666666 * c153 * c147;
            const double c155 = 0.033774 * ( 10.357 * c151 + 3.6231 * c148 + 0.88026 * c152 + 0.49671 * c154) ;
            const double c156 =  - c155;
            const double c157 = std::pow(c68, 2);
            const double c158 = c156 / c157;
            const double c159 = c69 + 1.;
            const double c160 = c158 / c159;
            const double c161 = c70 * c149 + c64 * c160;
            const double c162 = c74 * c161;
            const double c163 = std::pow(c72, 0.33333333333333333333);
            const double c164 = 1.9999999999999998 * rhob;
            const double c165 = c164 / c138;
            const double c166 = std::pow(c73, 0.33333333333333333333);
            const double c167 = -1.9999999999999998 * rhob;
            const double c168 = c167 / c138;
            const double c169 = 0.5 * ( 1.33333333333333333333 * c163 * c165 + 1.33333333333333333333 * c166 * c168) ;
            const double c170 = 0.033774 * ( c162 + c71 * c169) ;
            const double c171 = 0.2137 * c148;
            const double c172 = 0.062182 * ( 7.5957 * c151 + 3.5876 * c148 + 1.6382 * c152 + 0.49294 * c154) ;
            const double c173 =  - c172;
            const double c174 = std::pow(c79, 2);
            const double c175 = c173 / c174;
            const double c176 = c80 + 1.;
            const double c177 = c175 / c176;
            const double c178 = 0.062182 * ( c81 * c171 + c78 * c177) ;
            const double c179 = std::pow(c57, 3);
            const double c180 = 4. * c179 * c139;
            const double c181 = 0.20548 * c148;
            const double c182 = 0.03109 * ( 14.1189 * c151 + 6.1977 * c148 + 3.3662 * c152 + 0.62517 * c154) ;
            const double c183 =  - c182;
            const double c184 = std::pow(c85, 2);
            const double c185 = c183 / c184;
            const double c186 = c86 + 1.;
            const double c187 = c185 / c186;
            const double c188 = c178 - 0.03109 * ( c87 * c181 + c84 * c187) ;
            const double c189 = c74 * c188;
            const double c190 = c189 + c88 * c169;
            const double c191 = ( c75 * c144 + c60 * c170)  / c77 - c178 + ( c89 * c180 + c83 * c190)  / c76;
            const double c192 = c90 + c53 * c191 + c130;
            const double c193 = horner(c95, 2.433266, -30.892016, 52.93317, -35.517976);
            const double c194 = std::pow(c93, -2);
            const double c195 = 0.006 * c107;
            const double c196 = c195 / 2.;
            const double c197 =  - c194 * c196;
            const double c198 = ( c92 * c197 + c94 * c195)  / 2.;
            const double c199 = c193 * c198;
            const double c200 = 1.33333333333333333333 * c14;
            const double c201 = attenuation(1, c16);
            const double c202 = std::pow(c15, -2);
            const double c203 = 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c204 = 3.89777708972075395896 * c203;
            const double c205 = 0.125 * (  - c202 * c204) ;
            const double c206 = c201 * c205;
            const double c207 = c17 * c200 + c13 * c206;
            const double c208 = horner(c23, 0.6989, 1.01788, -11.234709, 40.24316);
            const double c209 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c210 = gammabb * c209;
            const double c211 = std::pow(c21, -2);
            const double c212 = 0.004 * c210;
            const double c213 =  - c211 * c212;
            const double c214 = 0.004 * ( c22 * c210 + c20 * c213) ;
            const double c215 = c208 * c214;
            const double c216 = std::pow(c40, -0.66666666666666666666);
            const double c217 = std::pow(c39, 2);
            const double c218 = c115 / c217;
            const double c219 = 0.33333333333333333333 * c216 * c218;
            const double c220 = 0.20548 * c219;
            const double c221 = 2. * c43;
            const double c222 = c219 / c221;
            const double c223 = std::pow(c40, -0.33333333333333333333);
            const double c224 = 0.03109 * ( 14.1189 * c222 + 6.1977 * c219 + 3.3662 * ( c43 * c219 + c41 * c222)  + 0.62517 * 0.66666666666666666666 * c223 * c218) ;
            const double c225 =  - c224;
            const double c226 = std::pow(c44, 2);
            const double c227 = c225 / c226;
            const double c228 = c45 + 1.;
            const double c229 = c227 / c228;
            const double c230 = 0.03109 * ( c46 * c220 + c42 * c229) ;
            const double c231 = c47 + rhob * c230;
            const double c232 = horner(c51, -4.868902, 42.591452, -108.062598, 76.708072);
            const double c233 = std::pow(c49, -2);
            const double c234 = 0.2 * c210;
            const double c235 =  - c233 * c234;
            const double c236 = 0.2 * ( c50 * c210 + c20 * c235) ;
            const double c237 = c232 * c236;
            const double c238 = -2. * rhoa;
            const double c239 = c238 / c138;
            const double c240 = 2. * rhoa;
            const double c241 = c240 / c138;
            const double c242 = c55 * c239 + c54 * c241;
            const double c243 = 2. * c57 * c239;
            const double c244 = c59 * c242 + c56 * c243;
            const double c245 = -1.9999999999999998 * rhoa;
            const double c246 = c245 / c138;
            const double c247 = 1.9999999999999998 * rhoa;
            const double c248 = c247 / c138;
            const double c249 = 0.5 * ( 1.33333333333333333333 * c163 * c246 + 1.33333333333333333333 * c166 * c248) ;
            const double c250 = 0.033774 * ( c162 + c71 * c249) ;
            const double c251 = 4. * c179 * c239;
            const double c252 = c189 + c88 * c249;
            const double c253 = ( c75 * c244 + c60 * c250)  / c77 - c178 + ( c89 * c251 + c83 * c252)  / c76;
            const double c254 = c90 + c53 * c253 + c231;
            const double c255 = 0.006 * c210;
            const double c256 = c255 / 2.;
            const double c257 =  - c194 * c256;
            const double c258 = ( c92 * c257 + c94 * c255)  / 2.;
            const double c259 = c193 * c258;
            const double c260 = 0.004 * c7;
            const double c261 =  - c108 * c260;
            const double c262 = 0.004 * ( c10 * c7 + c8 * c261) ;
            const double c263 = c105 * c262;
            const double c264 = 0.2 * c7;
            const double c265 =  - c132 * c264;
            const double c266 = 0.2 * ( c36 * c7 + c8 * c265) ;
            const double c267 = c131 * c266;
            const double c268 = 0.006 * c7;
            const double c269 = c268 / 2.;
            const double c270 =  - c194 * c269;
            const double c271 = ( c92 * c270 + c94 * c268)  / 2.;
            const double c272 = c193 * c271;
            const double c273 = 0.004 * c19;
            const double c274 =  - c211 * c273;
            const double c275 = 0.004 * ( c22 * c19 + c20 * c274) ;
            const double c276 = c208 * c275;
            const double c277 = 0.2 * c19;
            const double c278 =  - c233 * c277;
            const double c279 = 0.2 * ( c50 * c19 + c20 * c278) ;
            const double c280 = c232 * c279;
            const double c281 = 0.006 * c19;
            const double c282 = c281 / 2.;
            const double c283 =  - c194 * c282;
            const double c284 = ( c92 * c283 + c94 * c281)  / 2.;
            const double c285 = c193 * c284;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c12 * c104 + c6 * c112)  : 0.) + (rhoa >= eps ?  - ( c38 * c130 + c34 * c136)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c96 * c192 + c91 * c199 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c24 * c207 + c18 * c215)  : 0.) + (rhob >= eps ?  - ( c52 * c231 + c48 * c237)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c96 * c254 + c91 * c259 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c6 * c263 : 0.) + (rhoa >= eps ?  - c34 * c267 : 0.) + (rhoa >= eps ? (rhob >= eps ? c91 * c272 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c18 * c276 : 0.) + (rhob >= eps ?  - c48 * c280 : 0.) + (rhoa >= eps ? (rhob >= eps ? c91 * c285 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c286 = 1.33333333333333333333 * c100;
            const double c287 = attenuation(2, c4);
            const double c288 = c287 * c102;
            const double c289 = std::pow(c3, -3);
            const double c290 = -2. * c289 * c101;
            const double c291 = 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666);
            const double c292 = 3.89777708972075395896 * c291;
            const double c293 = 0.125 * (  - ( c101 * c290 + c99 * c292) ) ;
            const double c294 = c102 * c288 + c98 * c293;
            const double c295 = c97 * c103 + c5 * c286 + c103 * c97 + c1 * c294;
            const double c296 = horner(c11, 1.01788, -22.469418, 120.72948);
            const double c297 = c296 * c111;
            const double c298 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c299 = gammaaa * c298;
            const double c300 = std::pow(c9, -3);
            const double c301 = -2. * c300 * c109;
            const double c302 = 0.004 * c299;
            const double c303 =  - ( c109 * c301 + c108 * c302) ;
            const double c304 = 0.004 * ( c107 * c110 + c10 * c299 + c110 * c107 + c8 * c303) ;
            const double c305 = c111 * c297 + c105 * c304;
            const double c306 = std::pow(c26, -1.66666666666666666666);
            const double c307 = -0.66666666666666666666 * c306 * c117;
            const double c308 = 2. * c25 * c114;
            const double c309 =  - c308 * c115;
            const double c310 = std::pow(c116, 2);
            const double c311 = c309 / c310;
            const double c312 = 0.33333333333333333333 * ( c117 * c307 + c113 * c311) ;
            const double c313 = 0.20548 * c312;
            const double c314 = 2. * c121;
            const double c315 = c314 * c118;
            const double c316 = std::pow(c120, 2);
            const double c317 = c312 / c120 - c315 / c316;
            const double c318 = std::pow(c26, -1.33333333333333333333);
            const double c319 = -0.33333333333333333333 * c318 * c117;
            const double c320 = 0.03109 * ( 14.1189 * c317 + 6.1977 * c312 + 3.3662 * ( c118 * c121 + c29 * c312 + c121 * c118 + c27 * c317)  + 0.62517 * 0.66666666666666666666 * ( c117 * c319 + c122 * c311) ) ;
            const double c321 =  - c320;
            const double c322 = 2. * c30 * c123;
            const double c323 = c322 * c124;
            const double c324 = std::pow(c125, 2);
            const double c325 = c321 / c125 - c323 / c324;
            const double c326 = std::pow(c126, 2);
            const double c327 = std::pow(c127, 2);
            const double c328 = c325 / c127 - c326 / c327;
            const double c329 = 0.03109 * ( c119 * c128 + c32 * c313 + c128 * c119 + c28 * c328) ;
            const double c330 = c129 + c129 + rhoa * c329;
            const double c331 = horner(c37, 42.591452, -216.125196, 230.124216);
            const double c332 = c331 * c135;
            const double c333 = std::pow(c35, -3);
            const double c334 = -2. * c333 * c133;
            const double c335 = 0.2 * c299;
            const double c336 =  - ( c133 * c334 + c132 * c335) ;
            const double c337 = 0.2 * ( c107 * c134 + c36 * c299 + c134 * c107 + c8 * c336) ;
            const double c338 = c135 * c332 + c131 * c337;
            const double c339 = 2. * c53;
            const double c340 = c339 * c137;
            const double c341 =  - c340;
            const double c342 = std::pow(c138, 2);
            const double c343 = c341 / c342;
            const double c344 = c339 * c140;
            const double c345 =  - c344;
            const double c346 = c345 / c342;
            const double c347 = c139 * c141 + c55 * c343 + c141 * c139 + c54 * c346;
            const double c348 = 2. * ( std::pow(c139, 2) + c57 * c343) ;
            const double c349 = c142 * c143 + c59 * c347 + c143 * c142 + c56 * c348;
            const double c350 = std::pow(c62, -1.66666666666666666666);
            const double c351 = -0.66666666666666666666 * c350 * c147;
            const double c352 = 2. * c61 * c114;
            const double c353 =  - c352 * c115;
            const double c354 = std::pow(c146, 2);
            const double c355 = c353 / c354;
            const double c356 = 0.33333333333333333333 * ( c147 * c351 + c145 * c355) ;
            const double c357 = 0.11125 * c356;
            const double c358 = 2. * c151;
            const double c359 = c358 * c148;
            const double c360 = std::pow(c150, 2);
            const double c361 = c356 / c150 - c359 / c360;
            const double c362 = c148 * c151 + c65 * c356 + c151 * c148 + c63 * c361;
            const double c363 = std::pow(c62, -1.33333333333333333333);
            const double c364 = -0.33333333333333333333 * c363 * c147;
            const double c365 = 0.66666666666666666666 * ( c147 * c364 + c153 * c355) ;
            const double c366 = 0.033774 * ( 10.357 * c361 + 3.6231 * c356 + 0.88026 * c362 + 0.49671 * c365) ;
            const double c367 =  - c366;
            const double c368 = 2. * c68 * c155;
            const double c369 = c368 * c156;
            const double c370 = std::pow(c157, 2);
            const double c371 = c367 / c157 - c369 / c370;
            const double c372 = std::pow(c158, 2);
            const double c373 = std::pow(c159, 2);
            const double c374 = c371 / c159 - c372 / c373;
            const double c375 = c149 * c160 + c70 * c357 + c160 * c149 + c64 * c374;
            const double c376 = c74 * c375;
            const double c377 = c169 * c161;
            const double c378 = std::pow(c72, -0.66666666666666666666);
            const double c379 = 0.33333333333333333333 * c378 * c165;
            const double c380 = c339 * c164;
            const double c381 =  - c380;
            const double c382 = c381 / c342;
            const double c383 = std::pow(c73, -0.66666666666666666666);
            const double c384 = 0.33333333333333333333 * c383 * c168;
            const double c385 = c339 * c167;
            const double c386 =  - c385;
            const double c387 = c386 / c342;
            const double c388 = 0.5 * ( 1.33333333333333333333 * ( c165 * c379 + c163 * c382)  + 1.33333333333333333333 * ( c168 * c384 + c166 * c387) ) ;
            const double c389 = 0.033774 * ( c161 * c169 + c376 + c377 + c71 * c388) ;
            const double c390 = 0.2137 * c356;
            const double c391 = 0.062182 * ( 7.5957 * c361 + 3.5876 * c356 + 1.6382 * c362 + 0.49294 * c365) ;
            const double c392 =  - c391;
            const double c393 = 2. * c79 * c172;
            const double c394 = c393 * c173;
            const double c395 = std::pow(c174, 2);
            const double c396 = c392 / c174 - c394 / c395;
            const double c397 = std::pow(c175, 2);
            const double c398 = std::pow(c176, 2);
            const double c399 = c396 / c176 - c397 / c398;
            const double c400 = 0.062182 * ( c171 * c177 + c81 * c390 + c177 * c171 + c78 * c399) ;
            const double c401 = 3. * c58 * c139;
            const double c402 = 4. * ( c139 * c401 + c179 * c343) ;
            const double c403 = 0.20548 * c356;
            const double c404 = 0.03109 * ( 14.1189 * c361 + 6.1977 * c356 + 3.3662 * c362 + 0.62517 * c365) ;
            const double c405 =  - c404;
            const double c406 = 2. * c85 * c182;
            const double c407 = c406 * c183;
            const double c408 = std::pow(c184, 2);
            const double c409 = c405 / c184 - c407 / c408;
            const double c410 = std::pow(c185, 2);
            const double c411 = std::pow(c186, 2);
            const double c412 = c409 / c186 - c410 / c411;
            const double c413 = c400 - 0.03109 * ( c181 * c187 + c87 * c403 + c187 * c181 + c84 * c412) ;
            const double c414 = c74 * c413;
            const double c415 = c169 * c188;
            const double c416 = c188 * c169 + c414 + c415 + c88 * c388;
            const double c417 = ( c144 * c170 + c75 * c349 + c170 * c144 + c60 * c389)  / c77 - c400 + ( c180 * c190 + c89 * c402 + c190 * c180 + c83 * c416)  / c76;
            const double c418 = c191 + c191 + c53 * c417 + c330;
            const double c419 = horner(c95, -30.892016, 105.86634, -106.553928);
            const double c420 = c419 * c198;
            const double c421 = std::pow(c93, -3);
            const double c422 = -2. * c421 * c196;
            const double c423 = 0.006 * c299;
            const double c424 = c423 / 2.;
            const double c425 =  - ( c196 * c422 + c194 * c424) ;
            const double c426 = ( c197 * c195 + c92 * c425 + c195 * c197 + c94 * c423)  / 2.;
            const double c427 = c198 * c420 + c193 * c426;
            const double c428 = 2. / c138;
            const double c429 = c428 - c340 / c342;
            const double c430 =  - ( c428 + c344 / c342) ;
            const double c431 = c139 * c241 + c55 * c429 + c141 * c239 + c54 * c430;
            const double c432 = 2. * ( c139 * c239 + c57 * c429) ;
            const double c433 = c142 * c243 + c59 * c431 + c143 * c242 + c56 * c432;
            const double c434 = c161 * c249 + c376;
            const double c435 = 0.33333333333333333333 * c378 * c246;
            const double c436 = 1.9999999999999998 / c138;
            const double c437 = c436 - c380 / c342;
            const double c438 = 0.33333333333333333333 * c383 * c248;
            const double c439 =  - ( c436 + c385 / c342) ;
            const double c440 = 0.5 * ( 1.33333333333333333333 * ( c165 * c435 + c163 * c437)  + 1.33333333333333333333 * ( c168 * c438 + c166 * c439) ) ;
            const double c441 = 0.033774 * ( c434 + c377 + c71 * c440) ;
            const double c442 = 3. * c58 * c239;
            const double c443 = 4. * ( c139 * c442 + c179 * c429) ;
            const double c444 = c188 * c249 + c414;
            const double c445 = c444 + c415 + c88 * c440;
            const double c446 = ( c144 * c250 + c75 * c433 + c170 * c244 + c60 * c441)  / c77 - c400 + ( c180 * c252 + c89 * c443 + c190 * c251 + c83 * c445)  / c76;
            const double c447 = c253 + c191 + c53 * c446;
            const double c448 = c419 * c258;
            const double c449 = -2. * c421 * c256;
            const double c450 =  - c196 * c449;
            const double c451 = ( c197 * c255 + c92 * c450 + c195 * c257)  / 2.;
            const double c452 = c198 * c448 + c193 * c451;
            const double c453 = c296 * c262;
            const double c454 = -2. * c300 * c260;
            const double c455 = 0.004 * c106;
            const double c456 =  - ( c109 * c454 + c108 * c455) ;
            const double c457 = 0.004 * ( c107 * c261 + c10 * c106 + c110 * c7 + c8 * c456) ;
            const double c458 = c111 * c453 + c105 * c457;
            const double c459 = c331 * c266;
            const double c460 = -2. * c333 * c264;
            const double c461 = 0.2 * c106;
            const double c462 =  - ( c133 * c460 + c132 * c461) ;
            const double c463 = 0.2 * ( c107 * c265 + c36 * c106 + c134 * c7 + c8 * c462) ;
            const double c464 = c135 * c459 + c131 * c463;
            const double c465 = c419 * c271;
            const double c466 = -2. * c421 * c269;
            const double c467 = 0.006 * c106;
            const double c468 = c467 / 2.;
            const double c469 =  - ( c196 * c466 + c194 * c468) ;
            const double c470 = ( c197 * c268 + c92 * c469 + c195 * c270 + c94 * c467)  / 2.;
            const double c471 = c198 * c465 + c193 * c470;
            const double c472 = c419 * c284;
            const double c473 = -2. * c421 * c282;
            const double c474 =  - c196 * c473;
            const double c475 = ( c197 * c281 + c92 * c474 + c195 * c283)  / 2.;
            const double c476 = c198 * c472 + c193 * c475;
            const double c477 = 1.33333333333333333333 * c203;
            const double c478 = attenuation(2, c16);
            const double c479 = c478 * c205;
            const double c480 = std::pow(c15, -3);
            const double c481 = -2. * c480 * c204;
            const double c482 = 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666);
            const double c483 = 3.89777708972075395896 * c482;
            const double c484 = 0.125 * (  - ( c204 * c481 + c202 * c483) ) ;
            const double c485 = c205 * c479 + c201 * c484;
            const double c486 = c200 * c206 + c17 * c477 + c206 * c200 + c13 * c485;
            const double c487 = horner(c23, 1.01788, -22.469418, 120.72948);
            const double c488 = c487 * c214;
            const double c489 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c490 = gammabb * c489;
            const double c491 = std::pow(c21, -3);
            const double c492 = -2. * c491 * c212;
            const double c493 = 0.004 * c490;
            const double c494 =  - ( c212 * c492 + c211 * c493) ;
            const double c495 = 0.004 * ( c210 * c213 + c22 * c490 + c213 * c210 + c20 * c494) ;
            const double c496 = c214 * c488 + c208 * c495;
            const double c497 = std::pow(c40, -1.66666666666666666666);
            const double c498 = -0.66666666666666666666 * c497 * c218;
            const double c499 = 2. * c39 * c114;
            const double c500 =  - c499 * c115;
            const double c501 = std::pow(c217, 2);
            const double c502 = c500 / c501;
            const double c503 = 0.33333333333333333333 * ( c218 * c498 + c216 * c502) ;
            const double c504 = 0.20548 * c503;
            const double c505 = 2. * c222;
            const double c506 = c505 * c219;
            const double c507 = std::pow(c221, 2);
            const double c508 = c503 / c221 - c506 / c507;
            const double c509 = std::pow(c40, -1.33333333333333333333);
            const double c510 = -0.33333333333333333333 * c509 * c218;
            const double c511 = 0.03109 * ( 14.1189 * c508 + 6.1977 * c503 + 3.3662 * ( c219 * c222 + c43 * c503 + c222 * c219 + c41 * c508)  + 0.62517 * 0.66666666666666666666 * ( c218 * c510 + c223 * c502) ) ;
            const double c512 =  - c511;
            const double c513 = 2. * c44 * c224;
            const double c514 = c513 * c225;
            const double c515 = std::pow(c226, 2);
            const double c516 = c512 / c226 - c514 / c515;
            const double c517 = std::pow(c227, 2);
            const double c518 = std::pow(c228, 2);
            const double c519 = c516 / c228 - c517 / c518;
            const double c520 = 0.03109 * ( c220 * c229 + c46 * c504 + c229 * c220 + c42 * c519) ;
            const double c521 = c230 + c230 + rhob * c520;
            const double c522 = horner(c51, 42.591452, -216.125196, 230.124216);
            const double c523 = c522 * c236;
            const double c524 = std::pow(c49, -3);
            const double c525 = -2. * c524 * c234;
            const double c526 = 0.2 * c490;
            const double c527 =  - ( c234 * c525 + c233 * c526) ;
            const double c528 = 0.2 * ( c210 * c235 + c50 * c490 + c235 * c210 + c20 * c527) ;
            const double c529 = c236 * c523 + c232 * c528;
            const double c530 =  - c339 * c238;
            const double c531 = c530 / c342;
            const double c532 =  - c339 * c240;
            const double c533 = c532 / c342;
            const double c534 = c239 * c241 + c55 * c531 + c241 * c239 + c54 * c533;
            const double c535 = 2. * ( std::pow(c239, 2) + c57 * c531) ;
            const double c536 = c242 * c243 + c59 * c534 + c243 * c242 + c56 * c535;
            const double c537 =  - c339 * c245;
            const double c538 = c537 / c342;
            const double c539 =  - c339 * c247;
            const double c540 = c539 / c342;
            const double c541 = 0.5 * ( 1.33333333333333333333 * ( c246 * c435 + c163 * c538)  + 1.33333333333333333333 * ( c248 * c438 + c166 * c540) ) ;
            const double c542 = 0.033774 * ( c434 + c249 * c161 + c71 * c541) ;
            const double c543 = 4. * ( c239 * c442 + c179 * c531) ;
            const double c544 = c444 + c249 * c188 + c88 * c541;
            const double c545 = ( c244 * c250 + c75 * c536 + c250 * c244 + c60 * c542)  / c77 - c400 + ( c251 * c252 + c89 * c543 + c252 * c251 + c83 * c544)  / c76;
            const double c546 = c253 + c253 + c53 * c545 + c521;
            const double c547 = 0.006 * c490;
            const double c548 = c547 / 2.;
            const double c549 =  - ( c256 * c449 + c194 * c548) ;
            const double c550 = ( c257 * c255 + c92 * c549 + c255 * c257 + c94 * c547)  / 2.;
            const double c551 = c258 * c448 + c193 * c550;
            const double c552 =  - c256 * c466;
            const double c553 = ( c257 * c268 + c92 * c552 + c255 * c270)  / 2.;
            const double c554 = c258 * c465 + c193 * c553;
            const double c555 = c487 * c275;
            const double c556 = -2. * c491 * c273;
            const double c557 = 0.004 * c209;
            const double c558 =  - ( c212 * c556 + c211 * c557) ;
            const double c559 = 0.004 * ( c210 * c274 + c22 * c209 + c213 * c19 + c20 * c558) ;
            const double c560 = c214 * c555 + c208 * c559;
            const double c561 = c522 * c279;
            const double c562 = -2. * c524 * c277;
            const double c563 = 0.2 * c209;
            const double c564 =  - ( c234 * c562 + c233 * c563) ;
            const double c565 = 0.2 * ( c210 * c278 + c50 * c209 + c235 * c19 + c20 * c564) ;
            const double c566 = c236 * c561 + c232 * c565;
            const double c567 = 0.006 * c209;
            const double c568 = c567 / 2.;
            const double c569 =  - ( c256 * c473 + c194 * c568) ;
            const double c570 = ( c257 * c281 + c92 * c569 + c255 * c283 + c94 * c567)  / 2.;
            const double c571 = c258 * c472 + c193 * c570;
            const double c572 =  - c260 * c454;
            const double c573 = 0.004 * ( c7 * c261 + c261 * c7 + c8 * c572) ;
            const double c574 = c262 * c453 + c105 * c573;
            const double c575 =  - c264 * c460;
            const double c576 = 0.2 * ( c7 * c265 + c265 * c7 + c8 * c575) ;
            const double c577 = c266 * c459 + c131 * c576;
            const double c578 =  - c269 * c466;
            const double c579 = ( c270 * c268 + c92 * c578 + c268 * c270)  / 2.;
            const double c580 = c271 * c465 + c193 * c579;
            const double c581 =  - c269 * c473;
            const double c582 = ( c270 * c281 + c92 * c581 + c268 * c283)  / 2.;
            const double c583 = c271 * c472 + c193 * c582;
            const double c584 =  - c273 * c556;
            const double c585 = 0.004 * ( c19 * c274 + c274 * c19 + c20 * c584) ;
            const double c586 = c275 * c555 + c208 * c585;
            const double c587 =  - c277 * c562;
            const double c588 = 0.2 * ( c19 * c278 + c278 * c19 + c20 * c587) ;
            const double c589 = c279 * c561 + c232 * c588;
            const double c590 =  - c282 * c473;
            const double c591 = ( c283 * c281 + c92 * c590 + c281 * c283)  / 2.;
            const double c592 = c284 * c472 + c193 * c591;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c104 * c112 + c12 * c295 + c112 * c104 + c6 * c305)  : 0.) + (rhoa >= eps ?  - ( c130 * c136 + c38 * c330 + c136 * c130 + c34 * c338)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c192 * c199 + c96 * c418 + c199 * c192 + c91 * c427 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c192 * c259 + c96 * c447 + c199 * c254 + c91 * c452 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c104 * c263 + c6 * c458)  : 0.) + (rhoa >= eps ?  - ( c130 * c267 + c34 * c464)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c192 * c272 + c91 * c471 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c192 * c285 + c91 * c476 : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c207 * c215 + c24 * c486 + c215 * c207 + c18 * c496)  : 0.) + (rhob >= eps ?  - ( c231 * c237 + c52 * c521 + c237 * c231 + c48 * c529)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c254 * c259 + c96 * c546 + c259 * c254 + c91 * c551 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c254 * c272 + c91 * c554 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c207 * c276 + c18 * c560)  : 0.) + (rhob >= eps ?  - ( c231 * c280 + c48 * c566)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c254 * c285 + c91 * c571 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c6 * c574 : 0.) + (rhoa >= eps ?  - c34 * c577 : 0.) + (rhoa >= eps ? (rhob >= eps ? c91 * c580 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c91 * c583 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c18 * c586 : 0.) + (rhob >= eps ?  - c48 * c589 : 0.) + (rhoa >= eps ? (rhob >= eps ? c91 * c592 : 0.) : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c593 = c112 * c295;
            const double c594 = c104 * c305;
            const double c595 = c103 * c286;
            const double c596 = c97 * c294;
            const double c597 = horner(c11, -22.469418, 241.45896);
            const double c598 = c110 * c299;
            const double c599 = c107 * c303;
            const double c600 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666);
            const double c601 = std::pow(c9, -4);
            const double c602 = c136 * c330;
            const double c603 = c130 * c338;
            const double c604 = c128 * c313;
            const double c605 = c119 * c328;
            const double c606 =  - c115 * 2. * std::pow(c114, 2);
            const double c607 = c606 / c310 - ( 2. * c116 * c308 * c309)  / std::pow(c310, 2);
            const double c608 = 0.33333333333333333333 * ( c307 * c311 + c117 * -0.66666666666666666666 * ( c117 * -1.66666666666666666666 * std::pow(c26, -2.66666666666666666666) * c117 + c306 * c311)  + c311 * c307 + c113 * c607) ;
            const double c609 = c314 * c312;
            const double c610 = c608 / c120 - c609 / c316 - ( ( c118 * 2. * c317 + c609)  / c316 - ( 2. * c120 * c314 * c315)  / std::pow(c316, 2)) ;
            const double c611 = c121 * c312;
            const double c612 = c118 * c317;
            const double c613 = c322 * c321;
            const double c614 = c126 * c325;
            const double c615 = c329 + c329 + c329 + rhoa * 0.03109 * ( c604 + c605 + c313 * c128 + c32 * 0.20548 * c608 + c605 + c604 + c328 * c119 + c28 * ( ( (  - 0.03109 * ( 14.1189 * c610 + 6.1977 * c608 + 3.3662 * ( c611 + c612 + c312 * c121 + c29 * c608 + c612 + c611 + c317 * c118 + c27 * c610)  + 0.62517 * 0.66666666666666666666 * ( c319 * c311 + c117 * -0.33333333333333333333 * ( c117 * -1.33333333333333333333 * std::pow(c26, -2.33333333333333333333) * c117 + c318 * c311)  + c311 * c319 + c122 * c607) ) )  / c125 - c613 / c324 - ( ( c124 * 2. * ( std::pow(c123, 2) + c30 * c320)  + c613)  / c324 - ( 2. * c125 * c322 * c323)  / std::pow(c324, 2)) )  / c127 - c614 / c327 - ( ( 2. * c614)  / c327 - ( 2. * c127 * c126 * c326)  / std::pow(c327, 2)) ) ) ;
            const double c616 = horner(c37, -216.125196, 460.248432);
            const double c617 = c134 * c299;
            const double c618 = c107 * c336;
            const double c619 = std::pow(c35, -4);
            const double c620 = c199 * c418;
            const double c621 = c192 * c427;
            const double c622 = c170 * c349;
            const double c623 = c144 * c389;
            const double c624 = c143 * c347;
            const double c625 = c142 * c348;
            const double c626 = c141 * c343;
            const double c627 = c139 * c346;
            const double c628 = 2. * c137;
            const double c629 = 2. * c138 * c339;
            const double c630 = std::pow(c342, 2);
            const double c631 = ( c629 * c341)  / c630;
            const double c632 = (  - c628)  / c342 - c631;
            const double c633 = 2. * c140;
            const double c634 = ( c629 * c345)  / c630;
            const double c635 = c169 * c375;
            const double c636 = c161 * c388;
            const double c637 = c160 * c357;
            const double c638 = c149 * c374;
            const double c639 = c606 / c354 - ( 2. * c146 * c352 * c353)  / std::pow(c354, 2);
            const double c640 = 0.33333333333333333333 * ( c351 * c355 + c147 * -0.66666666666666666666 * ( c147 * -1.66666666666666666666 * std::pow(c62, -2.66666666666666666666) * c147 + c350 * c355)  + c355 * c351 + c145 * c639) ;
            const double c641 = c358 * c356;
            const double c642 = c640 / c150 - c641 / c360 - ( ( c148 * 2. * c361 + c641)  / c360 - ( 2. * c150 * c358 * c359)  / std::pow(c360, 2)) ;
            const double c643 = c151 * c356;
            const double c644 = c148 * c361;
            const double c645 = c643 + c644 + c356 * c151 + c65 * c640 + c644 + c643 + c361 * c148 + c63 * c642;
            const double c646 = 0.66666666666666666666 * ( c364 * c355 + c147 * -0.33333333333333333333 * ( c147 * -1.33333333333333333333 * std::pow(c62, -2.33333333333333333333) * c147 + c363 * c355)  + c355 * c364 + c153 * c639) ;
            const double c647 = c368 * c367;
            const double c648 = c158 * c371;
            const double c649 = c74 * ( c637 + c638 + c357 * c160 + c70 * 0.11125 * c640 + c638 + c637 + c374 * c149 + c64 * ( ( (  - 0.033774 * ( 10.357 * c642 + 3.6231 * c640 + 0.88026 * c645 + 0.49671 * c646) )  / c157 - c647 / c370 - ( ( c156 * 2. * ( std::pow(c155, 2) + c68 * c366)  + c647)  / c370 - ( 2. * c157 * c368 * c369)  / std::pow(c370, 2)) )  / c159 - c648 / c373 - ( ( 2. * c648)  / c373 - ( 2. * c159 * c158 * c372)  / std::pow(c373, 2)) ) ) ;
            const double c650 = c388 * c161;
            const double c651 = std::pow(c72, -1.66666666666666666666);
            const double c652 = 2. * c164;
            const double c653 = ( c629 * c381)  / c630;
            const double c654 = std::pow(c73, -1.66666666666666666666);
            const double c655 = 2. * c167;
            const double c656 = ( c629 * c386)  / c630;
            const double c657 = 0.5 * ( 1.33333333333333333333 * ( c379 * c382 + c165 * 0.33333333333333333333 * ( c165 * -0.66666666666666666666 * c651 * c165 + c378 * c382)  + c382 * c379 + c163 * ( (  - c652)  / c342 - c653) )  + 1.33333333333333333333 * ( c384 * c387 + c168 * 0.33333333333333333333 * ( c168 * -0.66666666666666666666 * c654 * c168 + c383 * c387)  + c387 * c384 + c166 * ( (  - c655)  / c342 - c656) ) ) ;
            const double c658 = c177 * c390;
            const double c659 = c171 * c399;
            const double c660 = c393 * c392;
            const double c661 = c175 * c396;
            const double c662 = 0.062182 * ( c658 + c659 + c390 * c177 + c81 * 0.2137 * c640 + c659 + c658 + c399 * c171 + c78 * ( ( (  - 0.062182 * ( 7.5957 * c642 + 3.5876 * c640 + 1.6382 * c645 + 0.49294 * c646) )  / c174 - c660 / c395 - ( ( c173 * 2. * ( std::pow(c172, 2) + c79 * c391)  + c660)  / c395 - ( 2. * c174 * c393 * c394)  / std::pow(c395, 2)) )  / c176 - c661 / c398 - ( ( 2. * c661)  / c398 - ( 2. * c176 * c175 * c397)  / std::pow(c398, 2)) ) ) ;
            const double c663 = c190 * c402;
            const double c664 = c180 * c416;
            const double c665 = c169 * c413;
            const double c666 = c188 * c388;
            const double c667 = c187 * c403;
            const double c668 = c181 * c412;
            const double c669 = c406 * c405;
            const double c670 = c185 * c409;
            const double c671 = c74 * ( c662 - 0.03109 * ( c667 + c668 + c403 * c187 + c87 * 0.20548 * c640 + c668 + c667 + c412 * c181 + c84 * ( ( (  - 0.03109 * ( 14.1189 * c642 + 6.1977 * c640 + 3.3662 * c645 + 0.62517 * c646) )  / c184 - c669 / c408 - ( ( c183 * 2. * ( std::pow(c182, 2) + c85 * c404)  + c669)  / c408 - ( 2. * c184 * c406 * c407)  / std::pow(c408, 2)) )  / c186 - c670 / c411 - ( ( 2. * c670)  / c411 - ( 2. * c186 * c185 * c410)  / std::pow(c411, 2)) ) ) ) ;
            const double c672 = c388 * c188;
            const double c673 = horner(c95, 105.86634, -213.107856);
            const double c674 = c195 * c425;
            const double c675 = c197 * c423;
            const double c676 = std::pow(c93, -4);
            const double c677 = 0.006 * c600;
            const double c678 = c199 * c447;
            const double c679 = c192 * c452;
            const double c680 = c170 * c433;
            const double c681 = c144 * c441;
            const double c682 = c143 * c431;
            const double c683 = c142 * c432;
            const double c684 = c141 * c429;
            const double c685 = c139 * c430;
            const double c686 = 2. * c339;
            const double c687 = c628 + c686;
            const double c688 = (  - c687)  / c342 - c631;
            const double c689 = c633 - c686;
            const double c690 = c161 * c440;
            const double c691 = c375 * c249 + c649;
            const double c692 = c690 + c635;
            const double c693 = -0.66666666666666666666 * c651 * c246;
            const double c694 = 1.9999999999999998 * c339;
            const double c695 = c652 + c694;
            const double c696 = -0.66666666666666666666 * c654 * c248;
            const double c697 = c655 - c694;
            const double c698 = 0.5 * ( 1.33333333333333333333 * ( c379 * c437 + c165 * 0.33333333333333333333 * ( c165 * c693 + c378 * c437)  + c382 * c435 + c163 * ( (  - c695)  / c342 - c653) )  + 1.33333333333333333333 * ( c384 * c439 + c168 * 0.33333333333333333333 * ( c168 * c696 + c383 * c439)  + c387 * c438 + c166 * ( (  - c697)  / c342 - c656) ) ) ;
            const double c699 = c190 * c443;
            const double c700 = c180 * c445;
            const double c701 = c188 * c440;
            const double c702 = c413 * c249 + c671;
            const double c703 = c701 + c665;
            const double c704 = c673 * c258;
            const double c705 = c195 * c450;
            const double c706 = -3. * c676 * c256;
            const double c707 = c104 * c458;
            const double c708 = c597 * c262;
            const double c709 = c110 * c106;
            const double c710 = c107 * c456;
            const double c711 = -3. * c601 * c260;
            const double c712 = c130 * c464;
            const double c713 = c616 * c266;
            const double c714 = c134 * c106;
            const double c715 = c107 * c462;
            const double c716 = -3. * c619 * c264;
            const double c717 = c192 * c471;
            const double c718 = c673 * c271;
            const double c719 = c195 * c469;
            const double c720 = c197 * c467;
            const double c721 = -3. * c676 * c269;
            const double c722 = 0.006 * c298;
            const double c723 = c192 * c476;
            const double c724 = c673 * c284;
            const double c725 = c195 * c474;
            const double c726 = -3. * c676 * c282;
            const double c727 = ( -2. * c339)  / c342;
            const double c728 = c727 - ( c687 / c342 - ( c629 * c340)  / c630) ;
            const double c729 = c249 * c375;
            const double c730 = c161 * c541;
            const double c731 = c729 + c730 + c691;
            const double c732 = 0.33333333333333333333 * ( c246 * c693 + c378 * c538) ;
            const double c733 = ( -1.9999999999999998 * c339)  / c342;
            const double c734 = 0.33333333333333333333 * ( c248 * c696 + c383 * c540) ;
            const double c735 = 0.5 * ( 1.33333333333333333333 * ( c435 * c437 + c165 * c732 + c437 * c435 + c163 * ( c733 - ( c695 / c342 - ( c629 * c380)  / c630) ) )  + 1.33333333333333333333 * ( c438 * c439 + c168 * c734 + c439 * c438 + c166 * (  - ( c733 + c697 / c342 - ( c629 * c385)  / c630) ) ) ) ;
            const double c736 = 3. * ( c239 * c243 + c58 * c531) ;
            const double c737 = c249 * c413;
            const double c738 = c188 * c541;
            const double c739 = c737 + c738 + c702;
            const double c740 = c258 * c704 + c419 * c550;
            const double c741 = -2. * ( c256 * c706 + c421 * c548) ;
            const double c742 = c258 * c718 + c419 * c553;
            const double c743 = -2. * c256 * c721;
            const double c744 = c258 * c724 + c419 * c570;
            const double c745 = -2. * ( c256 * c726 + c421 * c568) ;
            const double c746 = c262 * c708 + c296 * c573;
            const double c747 = -2. * c260 * c711;
            const double c748 = c266 * c713 + c331 * c576;
            const double c749 = -2. * c264 * c716;
            const double c750 = c271 * c718 + c419 * c579;
            const double c751 = -2. * c269 * c721;
            const double c752 = c271 * c724 + c419 * c582;
            const double c753 = -2. * c269 * c726;
            const double c754 = c284 * c724 + c419 * c591;
            const double c755 = -2. * c282 * c726;
            const double c756 = c215 * c486;
            const double c757 = c207 * c496;
            const double c758 = c206 * c477;
            const double c759 = c200 * c485;
            const double c760 = horner(c23, -22.469418, 241.45896);
            const double c761 = c213 * c490;
            const double c762 = c210 * c494;
            const double c763 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666);
            const double c764 = std::pow(c21, -4);
            const double c765 = c237 * c521;
            const double c766 = c231 * c529;
            const double c767 = c229 * c504;
            const double c768 = c220 * c519;
            const double c769 = c606 / c501 - ( 2. * c217 * c499 * c500)  / std::pow(c501, 2);
            const double c770 = 0.33333333333333333333 * ( c498 * c502 + c218 * -0.66666666666666666666 * ( c218 * -1.66666666666666666666 * std::pow(c40, -2.66666666666666666666) * c218 + c497 * c502)  + c502 * c498 + c216 * c769) ;
            const double c771 = c505 * c503;
            const double c772 = c770 / c221 - c771 / c507 - ( ( c219 * 2. * c508 + c771)  / c507 - ( 2. * c221 * c505 * c506)  / std::pow(c507, 2)) ;
            const double c773 = c222 * c503;
            const double c774 = c219 * c508;
            const double c775 = c513 * c512;
            const double c776 = c227 * c516;
            const double c777 = c520 + c520 + c520 + rhob * 0.03109 * ( c767 + c768 + c504 * c229 + c46 * 0.20548 * c770 + c768 + c767 + c519 * c220 + c42 * ( ( (  - 0.03109 * ( 14.1189 * c772 + 6.1977 * c770 + 3.3662 * ( c773 + c774 + c503 * c222 + c43 * c770 + c774 + c773 + c508 * c219 + c41 * c772)  + 0.62517 * 0.66666666666666666666 * ( c510 * c502 + c218 * -0.33333333333333333333 * ( c218 * -1.33333333333333333333 * std::pow(c40, -2.33333333333333333333) * c218 + c509 * c502)  + c502 * c510 + c223 * c769) ) )  / c226 - c775 / c515 - ( ( c225 * 2. * ( std::pow(c224, 2) + c44 * c511)  + c775)  / c515 - ( 2. * c226 * c513 * c514)  / std::pow(c515, 2)) )  / c228 - c776 / c518 - ( ( 2. * c776)  / c518 - ( 2. * c228 * c227 * c517)  / std::pow(c518, 2)) ) ) ;
            const double c778 = horner(c51, -216.125196, 460.248432);
            const double c779 = c235 * c490;
            const double c780 = c210 * c527;
            const double c781 = std::pow(c49, -4);
            const double c782 = c259 * c546;
            const double c783 = c254 * c551;
            const double c784 = c250 * c536;
            const double c785 = c244 * c542;
            const double c786 = c243 * c534;
            const double c787 = c242 * c535;
            const double c788 = c241 * c531;
            const double c789 = c239 * c533;
            const double c790 = (  - 2. * c238)  / c342 - ( c629 * c530)  / c630;
            const double c791 = 0.5 * ( 1.33333333333333333333 * ( c435 * c538 + c246 * c732 + c538 * c435 + c163 * ( (  - 2. * c245)  / c342 - ( c629 * c537)  / c630) )  + 1.33333333333333333333 * ( c438 * c540 + c248 * c734 + c540 * c438 + c166 * ( (  - 2. * c247)  / c342 - ( c629 * c539)  / c630) ) ) ;
            const double c792 = c252 * c543;
            const double c793 = c251 * c544;
            const double c794 = c255 * c549;
            const double c795 = c257 * c547;
            const double c796 = 0.006 * c763;
            const double c797 = c254 * c554;
            const double c798 = c255 * c552;
            const double c799 = c207 * c560;
            const double c800 = c760 * c275;
            const double c801 = c213 * c209;
            const double c802 = c210 * c558;
            const double c803 = -3. * c764 * c273;
            const double c804 = c231 * c566;
            const double c805 = c778 * c279;
            const double c806 = c235 * c209;
            const double c807 = c210 * c564;
            const double c808 = -3. * c781 * c277;
            const double c809 = c254 * c571;
            const double c810 = c255 * c569;
            const double c811 = c257 * c567;
            const double c812 = 0.006 * c489;
            const double c813 = c275 * c800 + c487 * c585;
            const double c814 = -2. * c273 * c803;
            const double c815 = c279 * c805 + c522 * c588;
            const double c816 = -2. * c277 * c808;
            const double c817 = c7 * c572;
            const double c818 = c7 * c575;
            const double c819 = c268 * c578;
            const double c820 = c268 * c581;
            const double c821 = c19 * c584;
            const double c822 = c19 * c587;
            const double c823 = c281 * c590;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.930525736349100025 * ( c593 + c594 + c295 * c112 + c12 * ( c595 + c596 + c286 * c103 + c5 * 1.33333333333333333333 * c291 + c596 + c595 + c294 * c97 + c1 * ( c288 * c293 + c102 * ( c102 * attenuation(3, c4) * c102 + c287 * c293)  + c293 * c288 + c98 * 0.125 * (  - ( c290 * c292 + c101 * -2. * ( c101 * -3. * std::pow(c3, -4) * c101 + c289 * c292)  + c292 * c290 + c99 * 3.89777708972075395896 * 0.33333333333333333333 * -0.66666666666666666666 * -1.66666666666666666666 * c7) ) ) )  + c594 + c593 + c305 * c104 + c6 * ( c297 * c304 + c111 * ( c111 * c597 * c111 + c296 * c304)  + c304 * c297 + c105 * 0.004 * ( c598 + c599 + c299 * c110 + c10 * c600 + c599 + c598 + c303 * c107 + c8 * (  - ( c301 * c302 + c109 * -2. * ( c109 * -3. * c601 * c109 + c300 * c302)  + c302 * c301 + c108 * 0.004 * c600) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c602 + c603 + c330 * c136 + c38 * c615 + c603 + c602 + c338 * c130 + c34 * ( c332 * c337 + c135 * ( c135 * c616 * c135 + c331 * c337)  + c337 * c332 + c131 * 0.2 * ( c617 + c618 + c299 * c134 + c36 * c600 + c618 + c617 + c336 * c107 + c8 * (  - ( c334 * c335 + c133 * -2. * ( c133 * -3. * c619 * c133 + c333 * c335)  + c335 * c334 + c132 * 0.2 * c600) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c620 + c621 + c418 * c199 + c96 * ( c417 + c417 + c417 + c53 * ( ( c622 + c623 + c349 * c170 + c75 * ( c624 + c625 + c347 * c143 + c59 * ( c626 + c627 + c343 * c141 + c55 * c632 + c627 + c626 + c346 * c139 + c54 * ( (  - c633)  / c342 - c634) )  + c625 + c624 + c348 * c142 + c56 * 2. * ( 2. * c139 * c343 + c343 * c139 + c57 * c632) )  + c623 + c622 + c389 * c144 + c60 * 0.033774 * ( c635 + c636 + c375 * c169 + c649 + c636 + c635 + c650 + c71 * c657) )  / c77 - c662 + ( c663 + c664 + c402 * c190 + c89 * 4. * ( c401 * c343 + c139 * 3. * ( c139 * c143 + c58 * c343)  + c343 * c401 + c179 * c632)  + c664 + c663 + c416 * c180 + c83 * ( c665 + c666 + c413 * c169 + c671 + c666 + c665 + c672 + c88 * c657) )  / c76)  + c615)  + c621 + c620 + c427 * c192 + c91 * ( c420 * c426 + c198 * ( c198 * c673 * c198 + c419 * c426)  + c426 * c420 + c193 * ( c674 + c675 + c425 * c195 + c92 * (  - ( c422 * c424 + c196 * -2. * ( c196 * -3. * c676 * c196 + c421 * c424)  + c424 * c422 + c194 * c677 / 2.) )  + c675 + c674 + c423 * c197 + c94 * c677)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = (rhoa >= eps ? (rhob >= eps ? c678 + c679 + c418 * c259 + c96 * ( c446 + c446 + c417 + c53 * ( ( c680 + c681 + c349 * c250 + c75 * ( c682 + c683 + c347 * c243 + c59 * ( c684 + c685 + c343 * c241 + c55 * c688 + c685 + c684 + c346 * c239 + c54 * ( (  - c689)  / c342 - c634) )  + c683 + c682 + c348 * c242 + c56 * 2. * ( 2. * c139 * c429 + c343 * c239 + c57 * c688) )  + c681 + c680 + c389 * c244 + c60 * 0.033774 * ( c635 + c690 + c691 + c692 + c650 + c71 * c698) )  / c77 - c662 + ( c699 + c700 + c402 * c252 + c89 * 4. * ( c401 * c429 + c139 * 3. * ( c139 * c243 + c58 * c429)  + c343 * c442 + c179 * c688)  + c700 + c699 + c416 * c251 + c83 * ( c665 + c701 + c702 + c703 + c672 + c88 * c698) )  / c76) )  + c679 + c678 + c427 * c254 + c91 * ( c420 * c451 + c198 * ( c198 * c704 + c419 * c451)  + c426 * c448 + c193 * ( c705 + c425 * c255 + c92 * (  - ( c196 * -2. * c196 * c706 + c424 * c449) )  + c705 + c423 * c257)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.930525736349100025 * ( c707 + c295 * c263 + c707 + c6 * ( c297 * c457 + c111 * ( c111 * c708 + c296 * c457)  + c304 * c453 + c105 * 0.004 * ( c709 + c710 + c299 * c261 + c10 * c298 + c710 + c709 + c303 * c7 + c8 * (  - ( c301 * c455 + c109 * -2. * ( c109 * c711 + c300 * c455)  + c302 * c454 + c108 * 0.004 * c298) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c712 + c330 * c267 + c712 + c34 * ( c332 * c463 + c135 * ( c135 * c713 + c331 * c463)  + c337 * c459 + c131 * 0.2 * ( c714 + c715 + c299 * c265 + c36 * c298 + c715 + c714 + c336 * c7 + c8 * (  - ( c334 * c461 + c133 * -2. * ( c133 * c716 + c333 * c461)  + c335 * c460 + c132 * 0.2 * c298) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c717 + c418 * c272 + c717 + c91 * ( c420 * c470 + c198 * ( c198 * c718 + c419 * c470)  + c426 * c465 + c193 * ( c719 + c720 + c425 * c268 + c92 * (  - ( c422 * c468 + c196 * -2. * ( c196 * c721 + c421 * c468)  + c424 * c466 + c194 * c722 / 2.) )  + c720 + c719 + c423 * c270 + c94 * c722)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = (rhoa >= eps ? (rhob >= eps ? c723 + c418 * c285 + c723 + c91 * ( c420 * c475 + c198 * ( c198 * c724 + c419 * c475)  + c426 * c472 + c193 * ( c725 + c425 * c281 + c92 * (  - ( c196 * -2. * c196 * c726 + c424 * c473) )  + c725 + c423 * c283)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = (rhoa >= eps ? (rhob >= eps ? c259 * c447 + c192 * c551 + c447 * c259 + c96 * ( c545 + c446 + c446 + c53 * ( ( c250 * c433 + c144 * c542 + c433 * c250 + c75 * ( c243 * c431 + c142 * c535 + c431 * c243 + c59 * ( c241 * c429 + c139 * c533 + c429 * c241 + c55 * c728 + c239 * c430 + c141 * c531 + c430 * c239 + c54 * (  - ( c727 + c689 / c342 - ( c629 * c344)  / c630) ) )  + c242 * c432 + c143 * c534 + c432 * c242 + c56 * 2. * ( c239 * c429 + c139 * c531 + c429 * c239 + c57 * c728) )  + c244 * c441 + c170 * c536 + c441 * c244 + c60 * 0.033774 * ( c731 + c692 + c440 * c161 + c71 * c735) )  / c77 - c662 + ( c252 * c443 + c180 * c544 + c443 * c252 + c89 * 4. * ( c442 * c429 + c139 * c736 + c429 * c442 + c179 * c728)  + c251 * c445 + c190 * c543 + c445 * c251 + c83 * ( c739 + c703 + c440 * c188 + c88 * c735) )  / c76) )  + c254 * c452 + c199 * c546 + c452 * c254 + c91 * ( c448 * c451 + c198 * c740 + c451 * c448 + c193 * ( c255 * c450 + c197 * c547 + c450 * c255 + c92 * (  - c196 * c741)  + c195 * c549)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = (rhoa >= eps ? (rhob >= eps ? c192 * c554 + c447 * c272 + c254 * c471 + c91 * ( c448 * c470 + c198 * c742 + c451 * c465 + c193 * ( c255 * c469 + c450 * c268 + c92 * (  - ( c449 * c468 + c196 * c743) )  + c257 * c467 + c195 * c552)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = (rhoa >= eps ? (rhob >= eps ? c192 * c571 + c447 * c285 + c254 * c476 + c91 * ( c448 * c475 + c198 * c744 + c451 * c472 + c193 * ( c255 * c474 + c197 * c567 + c450 * c281 + c92 * (  - c196 * c745)  + c195 * c569)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.930525736349100025 * ( c104 * c574 + c6 * ( c453 * c457 + c111 * c746 + c457 * c453 + c105 * 0.004 * ( c261 * c106 + c107 * c572 + c106 * c261 + c7 * c456 + c456 * c7 + c8 * (  - ( c454 * c455 + c109 * c747 + c455 * c454) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c130 * c577 + c34 * ( c459 * c463 + c135 * c748 + c463 * c459 + c131 * 0.2 * ( c265 * c106 + c107 * c575 + c106 * c265 + c7 * c462 + c462 * c7 + c8 * (  - ( c460 * c461 + c133 * c749 + c461 * c460) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c192 * c580 + c91 * ( c465 * c470 + c198 * c750 + c470 * c465 + c193 * ( c268 * c469 + c469 * c268 + c92 * (  - ( c466 * c468 + c196 * c751 + c468 * c466) )  + c270 * c467 + c195 * c578 + c467 * c270)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = (rhoa >= eps ? (rhob >= eps ? c192 * c583 + c91 * ( c465 * c475 + c198 * c752 + c470 * c472 + c193 * ( c268 * c474 + c469 * c281 + c92 * (  - ( c196 * c753 + c468 * c473) )  + c195 * c581 + c467 * c283)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = (rhoa >= eps ? (rhob >= eps ? c192 * c592 + c91 * ( c472 * c475 + c198 * c754 + c475 * c472 + c193 * ( c281 * c474 + c474 * c281 + c92 * (  - c196 * c755)  + c195 * c590)  / 2.)  : 0.) : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.930525736349100025 * ( c756 + c757 + c486 * c215 + c24 * ( c758 + c759 + c477 * c206 + c17 * 1.33333333333333333333 * c482 + c759 + c758 + c485 * c200 + c13 * ( c479 * c484 + c205 * ( c205 * attenuation(3, c16) * c205 + c478 * c484)  + c484 * c479 + c201 * 0.125 * (  - ( c481 * c483 + c204 * -2. * ( c204 * -3. * std::pow(c15, -4) * c204 + c480 * c483)  + c483 * c481 + c202 * 3.89777708972075395896 * 0.33333333333333333333 * -0.66666666666666666666 * -1.66666666666666666666 * c19) ) ) )  + c757 + c756 + c496 * c207 + c18 * ( c488 * c495 + c214 * ( c214 * c760 * c214 + c487 * c495)  + c495 * c488 + c208 * 0.004 * ( c761 + c762 + c490 * c213 + c22 * c763 + c762 + c761 + c494 * c210 + c20 * (  - ( c492 * c493 + c212 * -2. * ( c212 * -3. * c764 * c212 + c491 * c493)  + c493 * c492 + c211 * 0.004 * c763) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c765 + c766 + c521 * c237 + c52 * c777 + c766 + c765 + c529 * c231 + c48 * ( c523 * c528 + c236 * ( c236 * c778 * c236 + c522 * c528)  + c528 * c523 + c232 * 0.2 * ( c779 + c780 + c490 * c235 + c50 * c763 + c780 + c779 + c527 * c210 + c20 * (  - ( c525 * c526 + c234 * -2. * ( c234 * -3. * c781 * c234 + c524 * c526)  + c526 * c525 + c233 * 0.2 * c763) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c782 + c783 + c546 * c259 + c96 * ( c545 + c545 + c545 + c53 * ( ( c784 + c785 + c536 * c250 + c75 * ( c786 + c787 + c534 * c243 + c59 * ( c788 + c789 + c531 * c241 + c55 * c790 + c789 + c788 + c533 * c239 + c54 * ( (  - 2. * c240)  / c342 - ( c629 * c532)  / c630) )  + c787 + c786 + c535 * c242 + c56 * 2. * ( 2. * c239 * c531 + c531 * c239 + c57 * c790) )  + c785 + c784 + c542 * c244 + c60 * 0.033774 * ( c731 + c730 + c729 + c541 * c161 + c71 * c791) )  / c77 - c662 + ( c792 + c793 + c543 * c252 + c89 * 4. * ( c442 * c531 + c239 * c736 + c531 * c442 + c179 * c790)  + c793 + c792 + c544 * c251 + c83 * ( c739 + c738 + c737 + c541 * c188 + c88 * c791) )  / c76)  + c777)  + c783 + c782 + c551 * c254 + c91 * ( c448 * c550 + c258 * c740 + c550 * c448 + c193 * ( c794 + c795 + c549 * c255 + c92 * (  - ( c449 * c548 + c256 * c741 + c548 * c449 + c194 * c796 / 2.) )  + c795 + c794 + c547 * c257 + c94 * c796)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = (rhoa >= eps ? (rhob >= eps ? c797 + c546 * c272 + c797 + c91 * ( c448 * c553 + c258 * c742 + c550 * c465 + c193 * ( c798 + c549 * c268 + c92 * (  - ( c256 * c743 + c548 * c466) )  + c798 + c547 * c270)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.930525736349100025 * ( c799 + c486 * c276 + c799 + c18 * ( c488 * c559 + c214 * ( c214 * c800 + c487 * c559)  + c495 * c555 + c208 * 0.004 * ( c801 + c802 + c490 * c274 + c22 * c489 + c802 + c801 + c494 * c19 + c20 * (  - ( c492 * c557 + c212 * -2. * ( c212 * c803 + c491 * c557)  + c493 * c556 + c211 * 0.004 * c489) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c804 + c521 * c280 + c804 + c48 * ( c523 * c565 + c236 * ( c236 * c805 + c522 * c565)  + c528 * c561 + c232 * 0.2 * ( c806 + c807 + c490 * c278 + c50 * c489 + c807 + c806 + c527 * c19 + c20 * (  - ( c525 * c563 + c234 * -2. * ( c234 * c808 + c524 * c563)  + c526 * c562 + c233 * 0.2 * c489) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c809 + c546 * c285 + c809 + c91 * ( c448 * c570 + c258 * c744 + c550 * c472 + c193 * ( c810 + c811 + c549 * c281 + c92 * (  - ( c449 * c568 + c256 * c745 + c548 * c473 + c194 * c812 / 2.) )  + c811 + c810 + c547 * c283 + c94 * c812)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = (rhoa >= eps ? (rhob >= eps ? c254 * c580 + c91 * ( c465 * c553 + c258 * c750 + c553 * c465 + c193 * ( c268 * c552 + c552 * c268 + c92 * (  - c256 * c751)  + c255 * c578)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = (rhoa >= eps ? (rhob >= eps ? c254 * c583 + c91 * ( c465 * c570 + c258 * c752 + c553 * c472 + c193 * ( c268 * c569 + c552 * c281 + c92 * (  - ( c466 * c568 + c256 * c753) )  + c270 * c567 + c255 * c581)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.930525736349100025 * ( c207 * c586 + c18 * ( c555 * c559 + c214 * c813 + c559 * c555 + c208 * 0.004 * ( c274 * c209 + c210 * c584 + c209 * c274 + c19 * c558 + c558 * c19 + c20 * (  - ( c556 * c557 + c212 * c814 + c557 * c556) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c231 * c589 + c48 * ( c561 * c565 + c236 * c815 + c565 * c561 + c232 * 0.2 * ( c278 * c209 + c210 * c587 + c209 * c278 + c19 * c564 + c564 * c19 + c20 * (  - ( c562 * c563 + c234 * c816 + c563 * c562) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c254 * c592 + c91 * ( c472 * c570 + c258 * c754 + c570 * c472 + c193 * ( c281 * c569 + c569 * c281 + c92 * (  - ( c473 * c568 + c256 * c755 + c568 * c473) )  + c283 * c567 + c255 * c590 + c567 * c283)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.930525736349100025 * c6 * ( c453 * c573 + c262 * c746 + c573 * c453 + c105 * 0.004 * ( c817 + c817 + c572 * c7 + c8 * (  - c260 * c747) ) )  : 0.) + (rhoa >= eps ?  - c34 * ( c459 * c576 + c266 * c748 + c576 * c459 + c131 * 0.2 * ( c818 + c818 + c575 * c7 + c8 * (  - c264 * c749) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c91 * ( c465 * c579 + c271 * c750 + c579 * c465 + c193 * ( c819 + c578 * c268 + c92 * (  - c269 * c751)  + c819)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = (rhoa >= eps ? (rhob >= eps ? c91 * ( c465 * c582 + c271 * c752 + c579 * c472 + c193 * ( c820 + c578 * c281 + c92 * (  - c269 * c753)  + c820)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = (rhoa >= eps ? (rhob >= eps ? c91 * ( c472 * c582 + c271 * c754 + c582 * c472 + c193 * ( c281 * c581 + c581 * c281 + c92 * (  - c269 * c755)  + c268 * c590)  / 2.)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.930525736349100025 * c18 * ( c555 * c585 + c275 * c813 + c585 * c555 + c208 * 0.004 * ( c821 + c821 + c584 * c19 + c20 * (  - c273 * c814) ) )  : 0.) + (rhob >= eps ?  - c48 * ( c561 * c588 + c279 * c815 + c588 * c561 + c232 * 0.2 * ( c822 + c822 + c587 * c19 + c20 * (  - c277 * c816) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c91 * ( c472 * c591 + c284 * c754 + c591 * c472 + c193 * ( c823 + c590 * c281 + c92 * (  - c282 * c755)  + c823)  / 2.)  : 0.) : 0.);


            return result;
        }
    }
}

