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
        XCFunctionalData wb97x_v_xc_functional(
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
            const double c4 = 0.15 * std::pow(c3, -1);
            const double c5 = attenuation(0, c4);
            const double c6 = c1 * c5;
            const double c7 = std::pow(rhoa, -2.66666666666666666666);
            const double c8 = gammaaa * c7;
            const double c9 = 0.004 * c8 + 1.;
            const double c10 = std::pow(c9, -1);
            const double c11 = 0.004 * c8 * c10;
            const double c12 = horner(c11, 0.833, 0.603, 1.194);
            const double c13 = std::pow(rhob, 1.33333333333333333333);
            const double c14 = std::pow(rhob, 0.33333333333333333333);
            const double c15 = 3.89777708972075395896 * c14;
            const double c16 = 0.15 * std::pow(c15, -1);
            const double c17 = attenuation(0, c16);
            const double c18 = c13 * c17;
            const double c19 = std::pow(rhob, -2.66666666666666666666);
            const double c20 = gammabb * c19;
            const double c21 = 0.004 * c20 + 1.;
            const double c22 = std::pow(c21, -1);
            const double c23 = 0.004 * c20 * c22;
            const double c24 = horner(c23, 0.833, 0.603, 1.194);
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
            const double c37 = horner(0.2 * c8 * c36, 0.556, -0.257);
            const double c38 = 4. * Pi * rhob;
            const double c39 = 3. / c38;
            const double c40 = std::pow(c39, 0.33333333333333333333);
            const double c41 = 0.20548 * c40 + 1.;
            const double c42 = std::sqrt(c40);
            const double c43 = 0.03109 * ( 14.1189 * c42 + 6.1977 * c40 + 3.3662 * c40 * c42 + 0.62517 * std::pow(c39, 0.66666666666666666666)) ;
            const double c44 = 1. / c43;
            const double c45 = std::log1p(c44);
            const double c46 = 0.03109 * c41 * c45;
            const double c47 = rhob * c46;
            const double c48 = 0.2 * c20 + 1.;
            const double c49 = std::pow(c48, -1);
            const double c50 = horner(0.2 * c20 * c49, 0.556, -0.257);
            const double c51 = rhoa + rhob;
            const double c52 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c53 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c54 = c52 * c53;
            const double c55 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c56 = std::pow(c55, 2);
            const double c57 = c56 + 1.;
            const double c58 = c54 * c57;
            const double c59 = 4. * Pi * c51;
            const double c60 = 3. / c59;
            const double c61 = std::pow(c60, 0.33333333333333333333);
            const double c62 = 0.11125 * c61 + 1.;
            const double c63 = std::sqrt(c61);
            const double c64 = c61 * c63;
            const double c65 = std::pow(c60, 0.66666666666666666666);
            const double c66 = 0.033774 * ( 10.357 * c63 + 3.6231 * c61 + 0.88026 * c64 + 0.49671 * c65) ;
            const double c67 = 1. / c66;
            const double c68 = std::log1p(c67);
            const double c69 = c62 * c68;
            const double c70 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c71 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c72 = 0.5 * ( std::pow(c70, 1.33333333333333333333) + std::pow(c71, 1.33333333333333333333) - 2.) ;
            const double c73 = 0.033774 * c69 * c72;
            const double c74 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c75 = 1.709921 * c74;
            const double c76 = 0.21370 * c61 + 1.;
            const double c77 = 0.062182 * ( 7.5957 * c63 + 3.5876 * c61 + 1.6382 * c64 + 0.49294 * c65) ;
            const double c78 = 1. / c77;
            const double c79 = std::log1p(c78);
            const double c80 = 0.062182 * c76 * c79;
            const double c81 = std::pow(c55, 4);
            const double c82 = 0.20548 * c61 + 1.;
            const double c83 = 0.03109 * ( 14.1189 * c63 + 6.1977 * c61 + 3.3662 * c64 + 0.62517 * c65) ;
            const double c84 = 1. / c83;
            const double c85 = std::log1p(c84);
            const double c86 = c80 - 0.03109 * c82 * c85;
            const double c87 = c86 * c72;
            const double c88 = ( c58 * c73)  / c75 - c80 + ( c81 * c87)  / c74;
            const double c89 = c51 * c88 + c34 + c47;
            const double c90 = 0.006 * ( c8 + c20) ;
            const double c91 = c90 / 2. + 1.;
            const double c92 = std::pow(c91, -1);
            const double c93 = horner(( c92 * c90)  / 2., 1.219, -1.85);
            result.e = (rhoa >= eps ? -0.930525736349100025 * c6 * c12 : 0.) + (rhob >= eps ? -0.930525736349100025 * c18 * c24 : 0.) + (rhoa >= eps ?  - c34 * c37 : 0.) + (rhob >= eps ?  - c47 * c50 : 0.) + (rhoa >= eps ? (rhob >= eps ? c89 * c93 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c94 = 1.33333333333333333333 * c2;
            const double c95 = attenuation(1, c4);
            const double c96 = std::pow(c3, -2);
            const double c97 = 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c98 = 3.89777708972075395896 * c97;
            const double c99 = 0.15 * (  - c96 * c98) ;
            const double c100 = c95 * c99;
            const double c101 = c5 * c94 + c1 * c100;
            const double c102 = horner(c11, 0.603, 2.388);
            const double c103 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c104 = gammaaa * c103;
            const double c105 = std::pow(c9, -2);
            const double c106 = 0.004 * c104;
            const double c107 =  - c105 * c106;
            const double c108 = 0.004 * ( c10 * c104 + c8 * c107) ;
            const double c109 = c102 * c108;
            const double c110 = std::pow(c26, -0.66666666666666666666);
            const double c111 = 4. * Pi;
            const double c112 = -3. * c111;
            const double c113 = std::pow(c25, 2);
            const double c114 = c112 / c113;
            const double c115 = 0.33333333333333333333 * c110 * c114;
            const double c116 = 0.20548 * c115;
            const double c117 = 2. * c29;
            const double c118 = c115 / c117;
            const double c119 = std::pow(c26, -0.33333333333333333333);
            const double c120 = 0.03109 * ( 14.1189 * c118 + 6.1977 * c115 + 3.3662 * ( c29 * c115 + c27 * c118)  + 0.62517 * 0.66666666666666666666 * c119 * c114) ;
            const double c121 =  - c120;
            const double c122 = std::pow(c30, 2);
            const double c123 = c121 / c122;
            const double c124 = c31 + 1.;
            const double c125 = c123 / c124;
            const double c126 = 0.03109 * ( c32 * c116 + c28 * c125) ;
            const double c127 = c33 + rhoa * c126;
            const double c128 = std::pow(c35, -2);
            const double c129 = 0.2 * c104;
            const double c130 =  - c128 * c129;
            const double c131 = -0.257 * 0.2 * ( c36 * c104 + c8 * c130) ;
            const double c132 = 2. * rhob;
            const double c133 = std::pow(c51, 2);
            const double c134 = c132 / c133;
            const double c135 = -2. * rhob;
            const double c136 = c135 / c133;
            const double c137 = c53 * c134 + c52 * c136;
            const double c138 = 2. * c55 * c134;
            const double c139 = c57 * c137 + c54 * c138;
            const double c140 = std::pow(c60, -0.66666666666666666666);
            const double c141 = std::pow(c59, 2);
            const double c142 = c112 / c141;
            const double c143 = 0.33333333333333333333 * c140 * c142;
            const double c144 = 0.11125 * c143;
            const double c145 = 2. * c63;
            const double c146 = c143 / c145;
            const double c147 = c63 * c143 + c61 * c146;
            const double c148 = std::pow(c60, -0.33333333333333333333);
            const double c149 = 0.66666666666666666666 * c148 * c142;
            const double c150 = 0.033774 * ( 10.357 * c146 + 3.6231 * c143 + 0.88026 * c147 + 0.49671 * c149) ;
            const double c151 =  - c150;
            const double c152 = std::pow(c66, 2);
            const double c153 = c151 / c152;
            const double c154 = c67 + 1.;
            const double c155 = c153 / c154;
            const double c156 = c68 * c144 + c62 * c155;
            const double c157 = c72 * c156;
            const double c158 = std::pow(c70, 0.33333333333333333333);
            const double c159 = 1.9999999999999998 * rhob;
            const double c160 = c159 / c133;
            const double c161 = std::pow(c71, 0.33333333333333333333);
            const double c162 = -1.9999999999999998 * rhob;
            const double c163 = c162 / c133;
            const double c164 = 0.5 * ( 1.33333333333333333333 * c158 * c160 + 1.33333333333333333333 * c161 * c163) ;
            const double c165 = 0.033774 * ( c157 + c69 * c164) ;
            const double c166 = 0.2137 * c143;
            const double c167 = 0.062182 * ( 7.5957 * c146 + 3.5876 * c143 + 1.6382 * c147 + 0.49294 * c149) ;
            const double c168 =  - c167;
            const double c169 = std::pow(c77, 2);
            const double c170 = c168 / c169;
            const double c171 = c78 + 1.;
            const double c172 = c170 / c171;
            const double c173 = 0.062182 * ( c79 * c166 + c76 * c172) ;
            const double c174 = std::pow(c55, 3);
            const double c175 = 4. * c174 * c134;
            const double c176 = 0.20548 * c143;
            const double c177 = 0.03109 * ( 14.1189 * c146 + 6.1977 * c143 + 3.3662 * c147 + 0.62517 * c149) ;
            const double c178 =  - c177;
            const double c179 = std::pow(c83, 2);
            const double c180 = c178 / c179;
            const double c181 = c84 + 1.;
            const double c182 = c180 / c181;
            const double c183 = c173 - 0.03109 * ( c85 * c176 + c82 * c182) ;
            const double c184 = c72 * c183;
            const double c185 = c184 + c86 * c164;
            const double c186 = ( c73 * c139 + c58 * c165)  / c75 - c173 + ( c87 * c175 + c81 * c185)  / c74;
            const double c187 = c88 + c51 * c186 + c127;
            const double c188 = std::pow(c91, -2);
            const double c189 = 0.006 * c104;
            const double c190 = c189 / 2.;
            const double c191 =  - c188 * c190;
            const double c192 = -1.85 * ( c90 * c191 + c92 * c189)  / 2.;
            const double c193 = 1.33333333333333333333 * c14;
            const double c194 = attenuation(1, c16);
            const double c195 = std::pow(c15, -2);
            const double c196 = 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c197 = 3.89777708972075395896 * c196;
            const double c198 = 0.15 * (  - c195 * c197) ;
            const double c199 = c194 * c198;
            const double c200 = c17 * c193 + c13 * c199;
            const double c201 = horner(c23, 0.603, 2.388);
            const double c202 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c203 = gammabb * c202;
            const double c204 = std::pow(c21, -2);
            const double c205 = 0.004 * c203;
            const double c206 =  - c204 * c205;
            const double c207 = 0.004 * ( c22 * c203 + c20 * c206) ;
            const double c208 = c201 * c207;
            const double c209 = std::pow(c39, -0.66666666666666666666);
            const double c210 = std::pow(c38, 2);
            const double c211 = c112 / c210;
            const double c212 = 0.33333333333333333333 * c209 * c211;
            const double c213 = 0.20548 * c212;
            const double c214 = 2. * c42;
            const double c215 = c212 / c214;
            const double c216 = std::pow(c39, -0.33333333333333333333);
            const double c217 = 0.03109 * ( 14.1189 * c215 + 6.1977 * c212 + 3.3662 * ( c42 * c212 + c40 * c215)  + 0.62517 * 0.66666666666666666666 * c216 * c211) ;
            const double c218 =  - c217;
            const double c219 = std::pow(c43, 2);
            const double c220 = c218 / c219;
            const double c221 = c44 + 1.;
            const double c222 = c220 / c221;
            const double c223 = 0.03109 * ( c45 * c213 + c41 * c222) ;
            const double c224 = c46 + rhob * c223;
            const double c225 = std::pow(c48, -2);
            const double c226 = 0.2 * c203;
            const double c227 =  - c225 * c226;
            const double c228 = -0.257 * 0.2 * ( c49 * c203 + c20 * c227) ;
            const double c229 = -2. * rhoa;
            const double c230 = c229 / c133;
            const double c231 = 2. * rhoa;
            const double c232 = c231 / c133;
            const double c233 = c53 * c230 + c52 * c232;
            const double c234 = 2. * c55 * c230;
            const double c235 = c57 * c233 + c54 * c234;
            const double c236 = -1.9999999999999998 * rhoa;
            const double c237 = c236 / c133;
            const double c238 = 1.9999999999999998 * rhoa;
            const double c239 = c238 / c133;
            const double c240 = 0.5 * ( 1.33333333333333333333 * c158 * c237 + 1.33333333333333333333 * c161 * c239) ;
            const double c241 = 0.033774 * ( c157 + c69 * c240) ;
            const double c242 = 4. * c174 * c230;
            const double c243 = c184 + c86 * c240;
            const double c244 = ( c73 * c235 + c58 * c241)  / c75 - c173 + ( c87 * c242 + c81 * c243)  / c74;
            const double c245 = c88 + c51 * c244 + c224;
            const double c246 = 0.006 * c203;
            const double c247 = c246 / 2.;
            const double c248 =  - c188 * c247;
            const double c249 = -1.85 * ( c90 * c248 + c92 * c246)  / 2.;
            const double c250 = 0.004 * c7;
            const double c251 =  - c105 * c250;
            const double c252 = 0.004 * ( c10 * c7 + c8 * c251) ;
            const double c253 = c102 * c252;
            const double c254 = 0.2 * c7;
            const double c255 =  - c128 * c254;
            const double c256 = -0.257 * 0.2 * ( c36 * c7 + c8 * c255) ;
            const double c257 = 0.006 * c7;
            const double c258 = c257 / 2.;
            const double c259 =  - c188 * c258;
            const double c260 = -1.85 * ( c90 * c259 + c92 * c257)  / 2.;
            const double c261 = 0.004 * c19;
            const double c262 =  - c204 * c261;
            const double c263 = 0.004 * ( c22 * c19 + c20 * c262) ;
            const double c264 = c201 * c263;
            const double c265 = 0.2 * c19;
            const double c266 =  - c225 * c265;
            const double c267 = -0.257 * 0.2 * ( c49 * c19 + c20 * c266) ;
            const double c268 = 0.006 * c19;
            const double c269 = c268 / 2.;
            const double c270 =  - c188 * c269;
            const double c271 = -1.85 * ( c90 * c270 + c92 * c268)  / 2.;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c12 * c101 + c6 * c109)  : 0.) + (rhoa >= eps ?  - ( c37 * c127 + c34 * c131)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c93 * c187 + c89 * c192 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c24 * c200 + c18 * c208)  : 0.) + (rhob >= eps ?  - ( c50 * c224 + c47 * c228)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c93 * c245 + c89 * c249 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c6 * c253 : 0.) + (rhoa >= eps ?  - c34 * c256 : 0.) + (rhoa >= eps ? (rhob >= eps ? c89 * c260 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c18 * c264 : 0.) + (rhob >= eps ?  - c47 * c267 : 0.) + (rhoa >= eps ? (rhob >= eps ? c89 * c271 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c272 = 1.33333333333333333333 * c97;
            const double c273 = attenuation(2, c4);
            const double c274 = c273 * c99;
            const double c275 = std::pow(c3, -3);
            const double c276 = -2. * c275 * c98;
            const double c277 = 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666);
            const double c278 = 3.89777708972075395896 * c277;
            const double c279 = 0.15 * (  - ( c98 * c276 + c96 * c278) ) ;
            const double c280 = c99 * c274 + c95 * c279;
            const double c281 = c94 * c100 + c5 * c272 + c100 * c94 + c1 * c280;
            const double c282 = 2.388 * c108;
            const double c283 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c284 = gammaaa * c283;
            const double c285 = std::pow(c9, -3);
            const double c286 = -2. * c285 * c106;
            const double c287 = 0.004 * c284;
            const double c288 =  - ( c106 * c286 + c105 * c287) ;
            const double c289 = 0.004 * ( c104 * c107 + c10 * c284 + c107 * c104 + c8 * c288) ;
            const double c290 = c108 * c282 + c102 * c289;
            const double c291 = std::pow(c26, -1.66666666666666666666);
            const double c292 = -0.66666666666666666666 * c291 * c114;
            const double c293 = 2. * c25 * c111;
            const double c294 =  - c293 * c112;
            const double c295 = std::pow(c113, 2);
            const double c296 = c294 / c295;
            const double c297 = 0.33333333333333333333 * ( c114 * c292 + c110 * c296) ;
            const double c298 = 0.20548 * c297;
            const double c299 = 2. * c118;
            const double c300 = c299 * c115;
            const double c301 = std::pow(c117, 2);
            const double c302 = c297 / c117 - c300 / c301;
            const double c303 = std::pow(c26, -1.33333333333333333333);
            const double c304 = -0.33333333333333333333 * c303 * c114;
            const double c305 = 0.03109 * ( 14.1189 * c302 + 6.1977 * c297 + 3.3662 * ( c115 * c118 + c29 * c297 + c118 * c115 + c27 * c302)  + 0.62517 * 0.66666666666666666666 * ( c114 * c304 + c119 * c296) ) ;
            const double c306 =  - c305;
            const double c307 = 2. * c30 * c120;
            const double c308 = c307 * c121;
            const double c309 = std::pow(c122, 2);
            const double c310 = c306 / c122 - c308 / c309;
            const double c311 = std::pow(c123, 2);
            const double c312 = std::pow(c124, 2);
            const double c313 = c310 / c124 - c311 / c312;
            const double c314 = 0.03109 * ( c116 * c125 + c32 * c298 + c125 * c116 + c28 * c313) ;
            const double c315 = c126 + c126 + rhoa * c314;
            const double c316 = std::pow(c35, -3);
            const double c317 = -2. * c316 * c129;
            const double c318 = 0.2 * c284;
            const double c319 =  - ( c129 * c317 + c128 * c318) ;
            const double c320 = -0.257 * 0.2 * ( c104 * c130 + c36 * c284 + c130 * c104 + c8 * c319) ;
            const double c321 = 2. * c51;
            const double c322 = c321 * c132;
            const double c323 =  - c322;
            const double c324 = std::pow(c133, 2);
            const double c325 = c323 / c324;
            const double c326 = c321 * c135;
            const double c327 =  - c326;
            const double c328 = c327 / c324;
            const double c329 = c134 * c136 + c53 * c325 + c136 * c134 + c52 * c328;
            const double c330 = 2. * ( std::pow(c134, 2) + c55 * c325) ;
            const double c331 = c137 * c138 + c57 * c329 + c138 * c137 + c54 * c330;
            const double c332 = std::pow(c60, -1.66666666666666666666);
            const double c333 = -0.66666666666666666666 * c332 * c142;
            const double c334 = 2. * c59 * c111;
            const double c335 =  - c334 * c112;
            const double c336 = std::pow(c141, 2);
            const double c337 = c335 / c336;
            const double c338 = 0.33333333333333333333 * ( c142 * c333 + c140 * c337) ;
            const double c339 = 0.11125 * c338;
            const double c340 = 2. * c146;
            const double c341 = c340 * c143;
            const double c342 = std::pow(c145, 2);
            const double c343 = c338 / c145 - c341 / c342;
            const double c344 = c143 * c146 + c63 * c338 + c146 * c143 + c61 * c343;
            const double c345 = std::pow(c60, -1.33333333333333333333);
            const double c346 = -0.33333333333333333333 * c345 * c142;
            const double c347 = 0.66666666666666666666 * ( c142 * c346 + c148 * c337) ;
            const double c348 = 0.033774 * ( 10.357 * c343 + 3.6231 * c338 + 0.88026 * c344 + 0.49671 * c347) ;
            const double c349 =  - c348;
            const double c350 = 2. * c66 * c150;
            const double c351 = c350 * c151;
            const double c352 = std::pow(c152, 2);
            const double c353 = c349 / c152 - c351 / c352;
            const double c354 = std::pow(c153, 2);
            const double c355 = std::pow(c154, 2);
            const double c356 = c353 / c154 - c354 / c355;
            const double c357 = c144 * c155 + c68 * c339 + c155 * c144 + c62 * c356;
            const double c358 = c72 * c357;
            const double c359 = c164 * c156;
            const double c360 = std::pow(c70, -0.66666666666666666666);
            const double c361 = 0.33333333333333333333 * c360 * c160;
            const double c362 = c321 * c159;
            const double c363 =  - c362;
            const double c364 = c363 / c324;
            const double c365 = std::pow(c71, -0.66666666666666666666);
            const double c366 = 0.33333333333333333333 * c365 * c163;
            const double c367 = c321 * c162;
            const double c368 =  - c367;
            const double c369 = c368 / c324;
            const double c370 = 0.5 * ( 1.33333333333333333333 * ( c160 * c361 + c158 * c364)  + 1.33333333333333333333 * ( c163 * c366 + c161 * c369) ) ;
            const double c371 = 0.033774 * ( c156 * c164 + c358 + c359 + c69 * c370) ;
            const double c372 = 0.2137 * c338;
            const double c373 = 0.062182 * ( 7.5957 * c343 + 3.5876 * c338 + 1.6382 * c344 + 0.49294 * c347) ;
            const double c374 =  - c373;
            const double c375 = 2. * c77 * c167;
            const double c376 = c375 * c168;
            const double c377 = std::pow(c169, 2);
            const double c378 = c374 / c169 - c376 / c377;
            const double c379 = std::pow(c170, 2);
            const double c380 = std::pow(c171, 2);
            const double c381 = c378 / c171 - c379 / c380;
            const double c382 = 0.062182 * ( c166 * c172 + c79 * c372 + c172 * c166 + c76 * c381) ;
            const double c383 = 3. * c56 * c134;
            const double c384 = 4. * ( c134 * c383 + c174 * c325) ;
            const double c385 = 0.20548 * c338;
            const double c386 = 0.03109 * ( 14.1189 * c343 + 6.1977 * c338 + 3.3662 * c344 + 0.62517 * c347) ;
            const double c387 =  - c386;
            const double c388 = 2. * c83 * c177;
            const double c389 = c388 * c178;
            const double c390 = std::pow(c179, 2);
            const double c391 = c387 / c179 - c389 / c390;
            const double c392 = std::pow(c180, 2);
            const double c393 = std::pow(c181, 2);
            const double c394 = c391 / c181 - c392 / c393;
            const double c395 = c382 - 0.03109 * ( c176 * c182 + c85 * c385 + c182 * c176 + c82 * c394) ;
            const double c396 = c72 * c395;
            const double c397 = c164 * c183;
            const double c398 = c183 * c164 + c396 + c397 + c86 * c370;
            const double c399 = ( c139 * c165 + c73 * c331 + c165 * c139 + c58 * c371)  / c75 - c382 + ( c175 * c185 + c87 * c384 + c185 * c175 + c81 * c398)  / c74;
            const double c400 = c186 + c186 + c51 * c399 + c315;
            const double c401 = std::pow(c91, -3);
            const double c402 = -2. * c401 * c190;
            const double c403 = 0.006 * c284;
            const double c404 = c403 / 2.;
            const double c405 =  - ( c190 * c402 + c188 * c404) ;
            const double c406 = -1.85 * ( c191 * c189 + c90 * c405 + c189 * c191 + c92 * c403)  / 2.;
            const double c407 = 2. / c133;
            const double c408 = c407 - c322 / c324;
            const double c409 =  - ( c407 + c326 / c324) ;
            const double c410 = c134 * c232 + c53 * c408 + c136 * c230 + c52 * c409;
            const double c411 = 2. * ( c134 * c230 + c55 * c408) ;
            const double c412 = c137 * c234 + c57 * c410 + c138 * c233 + c54 * c411;
            const double c413 = c156 * c240 + c358;
            const double c414 = 0.33333333333333333333 * c360 * c237;
            const double c415 = 1.9999999999999998 / c133;
            const double c416 = c415 - c362 / c324;
            const double c417 = 0.33333333333333333333 * c365 * c239;
            const double c418 =  - ( c415 + c367 / c324) ;
            const double c419 = 0.5 * ( 1.33333333333333333333 * ( c160 * c414 + c158 * c416)  + 1.33333333333333333333 * ( c163 * c417 + c161 * c418) ) ;
            const double c420 = 0.033774 * ( c413 + c359 + c69 * c419) ;
            const double c421 = 3. * c56 * c230;
            const double c422 = 4. * ( c134 * c421 + c174 * c408) ;
            const double c423 = c183 * c240 + c396;
            const double c424 = c423 + c397 + c86 * c419;
            const double c425 = ( c139 * c241 + c73 * c412 + c165 * c235 + c58 * c420)  / c75 - c382 + ( c175 * c243 + c87 * c422 + c185 * c242 + c81 * c424)  / c74;
            const double c426 = c244 + c186 + c51 * c425;
            const double c427 = -2. * c401 * c247;
            const double c428 =  - c190 * c427;
            const double c429 = -1.85 * ( c191 * c246 + c90 * c428 + c189 * c248)  / 2.;
            const double c430 = 2.388 * c252;
            const double c431 = -2. * c285 * c250;
            const double c432 = 0.004 * c103;
            const double c433 =  - ( c106 * c431 + c105 * c432) ;
            const double c434 = 0.004 * ( c104 * c251 + c10 * c103 + c107 * c7 + c8 * c433) ;
            const double c435 = c108 * c430 + c102 * c434;
            const double c436 = -2. * c316 * c254;
            const double c437 = 0.2 * c103;
            const double c438 =  - ( c129 * c436 + c128 * c437) ;
            const double c439 = -0.257 * 0.2 * ( c104 * c255 + c36 * c103 + c130 * c7 + c8 * c438) ;
            const double c440 = -2. * c401 * c258;
            const double c441 = 0.006 * c103;
            const double c442 = c441 / 2.;
            const double c443 =  - ( c190 * c440 + c188 * c442) ;
            const double c444 = -1.85 * ( c191 * c257 + c90 * c443 + c189 * c259 + c92 * c441)  / 2.;
            const double c445 = -2. * c401 * c269;
            const double c446 =  - c190 * c445;
            const double c447 = -1.85 * ( c191 * c268 + c90 * c446 + c189 * c270)  / 2.;
            const double c448 = 1.33333333333333333333 * c196;
            const double c449 = attenuation(2, c16);
            const double c450 = c449 * c198;
            const double c451 = std::pow(c15, -3);
            const double c452 = -2. * c451 * c197;
            const double c453 = 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666);
            const double c454 = 3.89777708972075395896 * c453;
            const double c455 = 0.15 * (  - ( c197 * c452 + c195 * c454) ) ;
            const double c456 = c198 * c450 + c194 * c455;
            const double c457 = c193 * c199 + c17 * c448 + c199 * c193 + c13 * c456;
            const double c458 = 2.388 * c207;
            const double c459 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c460 = gammabb * c459;
            const double c461 = std::pow(c21, -3);
            const double c462 = -2. * c461 * c205;
            const double c463 = 0.004 * c460;
            const double c464 =  - ( c205 * c462 + c204 * c463) ;
            const double c465 = 0.004 * ( c203 * c206 + c22 * c460 + c206 * c203 + c20 * c464) ;
            const double c466 = c207 * c458 + c201 * c465;
            const double c467 = std::pow(c39, -1.66666666666666666666);
            const double c468 = -0.66666666666666666666 * c467 * c211;
            const double c469 = 2. * c38 * c111;
            const double c470 =  - c469 * c112;
            const double c471 = std::pow(c210, 2);
            const double c472 = c470 / c471;
            const double c473 = 0.33333333333333333333 * ( c211 * c468 + c209 * c472) ;
            const double c474 = 0.20548 * c473;
            const double c475 = 2. * c215;
            const double c476 = c475 * c212;
            const double c477 = std::pow(c214, 2);
            const double c478 = c473 / c214 - c476 / c477;
            const double c479 = std::pow(c39, -1.33333333333333333333);
            const double c480 = -0.33333333333333333333 * c479 * c211;
            const double c481 = 0.03109 * ( 14.1189 * c478 + 6.1977 * c473 + 3.3662 * ( c212 * c215 + c42 * c473 + c215 * c212 + c40 * c478)  + 0.62517 * 0.66666666666666666666 * ( c211 * c480 + c216 * c472) ) ;
            const double c482 =  - c481;
            const double c483 = 2. * c43 * c217;
            const double c484 = c483 * c218;
            const double c485 = std::pow(c219, 2);
            const double c486 = c482 / c219 - c484 / c485;
            const double c487 = std::pow(c220, 2);
            const double c488 = std::pow(c221, 2);
            const double c489 = c486 / c221 - c487 / c488;
            const double c490 = 0.03109 * ( c213 * c222 + c45 * c474 + c222 * c213 + c41 * c489) ;
            const double c491 = c223 + c223 + rhob * c490;
            const double c492 = std::pow(c48, -3);
            const double c493 = -2. * c492 * c226;
            const double c494 = 0.2 * c460;
            const double c495 =  - ( c226 * c493 + c225 * c494) ;
            const double c496 = -0.257 * 0.2 * ( c203 * c227 + c49 * c460 + c227 * c203 + c20 * c495) ;
            const double c497 =  - c321 * c229;
            const double c498 = c497 / c324;
            const double c499 =  - c321 * c231;
            const double c500 = c499 / c324;
            const double c501 = c230 * c232 + c53 * c498 + c232 * c230 + c52 * c500;
            const double c502 = 2. * ( std::pow(c230, 2) + c55 * c498) ;
            const double c503 = c233 * c234 + c57 * c501 + c234 * c233 + c54 * c502;
            const double c504 =  - c321 * c236;
            const double c505 = c504 / c324;
            const double c506 =  - c321 * c238;
            const double c507 = c506 / c324;
            const double c508 = 0.5 * ( 1.33333333333333333333 * ( c237 * c414 + c158 * c505)  + 1.33333333333333333333 * ( c239 * c417 + c161 * c507) ) ;
            const double c509 = 0.033774 * ( c413 + c240 * c156 + c69 * c508) ;
            const double c510 = 4. * ( c230 * c421 + c174 * c498) ;
            const double c511 = c423 + c240 * c183 + c86 * c508;
            const double c512 = ( c235 * c241 + c73 * c503 + c241 * c235 + c58 * c509)  / c75 - c382 + ( c242 * c243 + c87 * c510 + c243 * c242 + c81 * c511)  / c74;
            const double c513 = c244 + c244 + c51 * c512 + c491;
            const double c514 = 0.006 * c460;
            const double c515 = c514 / 2.;
            const double c516 =  - ( c247 * c427 + c188 * c515) ;
            const double c517 = -1.85 * ( c248 * c246 + c90 * c516 + c246 * c248 + c92 * c514)  / 2.;
            const double c518 =  - c247 * c440;
            const double c519 = -1.85 * ( c248 * c257 + c90 * c518 + c246 * c259)  / 2.;
            const double c520 = 2.388 * c263;
            const double c521 = -2. * c461 * c261;
            const double c522 = 0.004 * c202;
            const double c523 =  - ( c205 * c521 + c204 * c522) ;
            const double c524 = 0.004 * ( c203 * c262 + c22 * c202 + c206 * c19 + c20 * c523) ;
            const double c525 = c207 * c520 + c201 * c524;
            const double c526 = -2. * c492 * c265;
            const double c527 = 0.2 * c202;
            const double c528 =  - ( c226 * c526 + c225 * c527) ;
            const double c529 = -0.257 * 0.2 * ( c203 * c266 + c49 * c202 + c227 * c19 + c20 * c528) ;
            const double c530 = 0.006 * c202;
            const double c531 = c530 / 2.;
            const double c532 =  - ( c247 * c445 + c188 * c531) ;
            const double c533 = -1.85 * ( c248 * c268 + c90 * c532 + c246 * c270 + c92 * c530)  / 2.;
            const double c534 =  - c250 * c431;
            const double c535 = 0.004 * ( c7 * c251 + c251 * c7 + c8 * c534) ;
            const double c536 = c252 * c430 + c102 * c535;
            const double c537 =  - c254 * c436;
            const double c538 = -0.257 * 0.2 * ( c7 * c255 + c255 * c7 + c8 * c537) ;
            const double c539 =  - c258 * c440;
            const double c540 = -1.85 * ( c259 * c257 + c90 * c539 + c257 * c259)  / 2.;
            const double c541 =  - c258 * c445;
            const double c542 = -1.85 * ( c259 * c268 + c90 * c541 + c257 * c270)  / 2.;
            const double c543 =  - c261 * c521;
            const double c544 = 0.004 * ( c19 * c262 + c262 * c19 + c20 * c543) ;
            const double c545 = c263 * c520 + c201 * c544;
            const double c546 =  - c265 * c526;
            const double c547 = -0.257 * 0.2 * ( c19 * c266 + c266 * c19 + c20 * c546) ;
            const double c548 =  - c269 * c445;
            const double c549 = -1.85 * ( c270 * c268 + c90 * c548 + c268 * c270)  / 2.;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c101 * c109 + c12 * c281 + c109 * c101 + c6 * c290)  : 0.) + (rhoa >= eps ?  - ( c127 * c131 + c37 * c315 + c131 * c127 + c34 * c320)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c187 * c192 + c93 * c400 + c192 * c187 + c89 * c406 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c187 * c249 + c93 * c426 + c192 * c245 + c89 * c429 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c101 * c253 + c6 * c435)  : 0.) + (rhoa >= eps ?  - ( c127 * c256 + c34 * c439)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c187 * c260 + c89 * c444 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c187 * c271 + c89 * c447 : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c200 * c208 + c24 * c457 + c208 * c200 + c18 * c466)  : 0.) + (rhob >= eps ?  - ( c224 * c228 + c50 * c491 + c228 * c224 + c47 * c496)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c245 * c249 + c93 * c513 + c249 * c245 + c89 * c517 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c245 * c260 + c89 * c519 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c200 * c264 + c18 * c525)  : 0.) + (rhob >= eps ?  - ( c224 * c267 + c47 * c529)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c245 * c271 + c89 * c533 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c6 * c536 : 0.) + (rhoa >= eps ?  - c34 * c538 : 0.) + (rhoa >= eps ? (rhob >= eps ? c89 * c540 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c89 * c542 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c18 * c545 : 0.) + (rhob >= eps ?  - c47 * c547 : 0.) + (rhoa >= eps ? (rhob >= eps ? c89 * c549 : 0.) : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c550 = c109 * c281;
            const double c551 = c101 * c290;
            const double c552 = c100 * c272;
            const double c553 = c94 * c280;
            const double c554 = c107 * c284;
            const double c555 = c104 * c288;
            const double c556 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666);
            const double c557 = std::pow(c9, -4);
            const double c558 = c131 * c315;
            const double c559 = c127 * c320;
            const double c560 = c125 * c298;
            const double c561 = c116 * c313;
            const double c562 =  - c112 * 2. * std::pow(c111, 2);
            const double c563 = c562 / c295 - ( 2. * c113 * c293 * c294)  / std::pow(c295, 2);
            const double c564 = 0.33333333333333333333 * ( c292 * c296 + c114 * -0.66666666666666666666 * ( c114 * -1.66666666666666666666 * std::pow(c26, -2.66666666666666666666) * c114 + c291 * c296)  + c296 * c292 + c110 * c563) ;
            const double c565 = c299 * c297;
            const double c566 = c564 / c117 - c565 / c301 - ( ( c115 * 2. * c302 + c565)  / c301 - ( 2. * c117 * c299 * c300)  / std::pow(c301, 2)) ;
            const double c567 = c118 * c297;
            const double c568 = c115 * c302;
            const double c569 = c307 * c306;
            const double c570 = c123 * c310;
            const double c571 = c314 + c314 + c314 + rhoa * 0.03109 * ( c560 + c561 + c298 * c125 + c32 * 0.20548 * c564 + c561 + c560 + c313 * c116 + c28 * ( ( (  - 0.03109 * ( 14.1189 * c566 + 6.1977 * c564 + 3.3662 * ( c567 + c568 + c297 * c118 + c29 * c564 + c568 + c567 + c302 * c115 + c27 * c566)  + 0.62517 * 0.66666666666666666666 * ( c304 * c296 + c114 * -0.33333333333333333333 * ( c114 * -1.33333333333333333333 * std::pow(c26, -2.33333333333333333333) * c114 + c303 * c296)  + c296 * c304 + c119 * c563) ) )  / c122 - c569 / c309 - ( ( c121 * 2. * ( std::pow(c120, 2) + c30 * c305)  + c569)  / c309 - ( 2. * c122 * c307 * c308)  / std::pow(c309, 2)) )  / c124 - c570 / c312 - ( ( 2. * c570)  / c312 - ( 2. * c124 * c123 * c311)  / std::pow(c312, 2)) ) ) ;
            const double c572 = c130 * c284;
            const double c573 = c104 * c319;
            const double c574 = std::pow(c35, -4);
            const double c575 = c192 * c400;
            const double c576 = c187 * c406;
            const double c577 = c165 * c331;
            const double c578 = c139 * c371;
            const double c579 = c138 * c329;
            const double c580 = c137 * c330;
            const double c581 = c136 * c325;
            const double c582 = c134 * c328;
            const double c583 = 2. * c132;
            const double c584 = 2. * c133 * c321;
            const double c585 = std::pow(c324, 2);
            const double c586 = ( c584 * c323)  / c585;
            const double c587 = (  - c583)  / c324 - c586;
            const double c588 = 2. * c135;
            const double c589 = ( c584 * c327)  / c585;
            const double c590 = c164 * c357;
            const double c591 = c156 * c370;
            const double c592 = c155 * c339;
            const double c593 = c144 * c356;
            const double c594 = c562 / c336 - ( 2. * c141 * c334 * c335)  / std::pow(c336, 2);
            const double c595 = 0.33333333333333333333 * ( c333 * c337 + c142 * -0.66666666666666666666 * ( c142 * -1.66666666666666666666 * std::pow(c60, -2.66666666666666666666) * c142 + c332 * c337)  + c337 * c333 + c140 * c594) ;
            const double c596 = c340 * c338;
            const double c597 = c595 / c145 - c596 / c342 - ( ( c143 * 2. * c343 + c596)  / c342 - ( 2. * c145 * c340 * c341)  / std::pow(c342, 2)) ;
            const double c598 = c146 * c338;
            const double c599 = c143 * c343;
            const double c600 = c598 + c599 + c338 * c146 + c63 * c595 + c599 + c598 + c343 * c143 + c61 * c597;
            const double c601 = 0.66666666666666666666 * ( c346 * c337 + c142 * -0.33333333333333333333 * ( c142 * -1.33333333333333333333 * std::pow(c60, -2.33333333333333333333) * c142 + c345 * c337)  + c337 * c346 + c148 * c594) ;
            const double c602 = c350 * c349;
            const double c603 = c153 * c353;
            const double c604 = c72 * ( c592 + c593 + c339 * c155 + c68 * 0.11125 * c595 + c593 + c592 + c356 * c144 + c62 * ( ( (  - 0.033774 * ( 10.357 * c597 + 3.6231 * c595 + 0.88026 * c600 + 0.49671 * c601) )  / c152 - c602 / c352 - ( ( c151 * 2. * ( std::pow(c150, 2) + c66 * c348)  + c602)  / c352 - ( 2. * c152 * c350 * c351)  / std::pow(c352, 2)) )  / c154 - c603 / c355 - ( ( 2. * c603)  / c355 - ( 2. * c154 * c153 * c354)  / std::pow(c355, 2)) ) ) ;
            const double c605 = c370 * c156;
            const double c606 = std::pow(c70, -1.66666666666666666666);
            const double c607 = 2. * c159;
            const double c608 = ( c584 * c363)  / c585;
            const double c609 = std::pow(c71, -1.66666666666666666666);
            const double c610 = 2. * c162;
            const double c611 = ( c584 * c368)  / c585;
            const double c612 = 0.5 * ( 1.33333333333333333333 * ( c361 * c364 + c160 * 0.33333333333333333333 * ( c160 * -0.66666666666666666666 * c606 * c160 + c360 * c364)  + c364 * c361 + c158 * ( (  - c607)  / c324 - c608) )  + 1.33333333333333333333 * ( c366 * c369 + c163 * 0.33333333333333333333 * ( c163 * -0.66666666666666666666 * c609 * c163 + c365 * c369)  + c369 * c366 + c161 * ( (  - c610)  / c324 - c611) ) ) ;
            const double c613 = c172 * c372;
            const double c614 = c166 * c381;
            const double c615 = c375 * c374;
            const double c616 = c170 * c378;
            const double c617 = 0.062182 * ( c613 + c614 + c372 * c172 + c79 * 0.2137 * c595 + c614 + c613 + c381 * c166 + c76 * ( ( (  - 0.062182 * ( 7.5957 * c597 + 3.5876 * c595 + 1.6382 * c600 + 0.49294 * c601) )  / c169 - c615 / c377 - ( ( c168 * 2. * ( std::pow(c167, 2) + c77 * c373)  + c615)  / c377 - ( 2. * c169 * c375 * c376)  / std::pow(c377, 2)) )  / c171 - c616 / c380 - ( ( 2. * c616)  / c380 - ( 2. * c171 * c170 * c379)  / std::pow(c380, 2)) ) ) ;
            const double c618 = c185 * c384;
            const double c619 = c175 * c398;
            const double c620 = c164 * c395;
            const double c621 = c183 * c370;
            const double c622 = c182 * c385;
            const double c623 = c176 * c394;
            const double c624 = c388 * c387;
            const double c625 = c180 * c391;
            const double c626 = c72 * ( c617 - 0.03109 * ( c622 + c623 + c385 * c182 + c85 * 0.20548 * c595 + c623 + c622 + c394 * c176 + c82 * ( ( (  - 0.03109 * ( 14.1189 * c597 + 6.1977 * c595 + 3.3662 * c600 + 0.62517 * c601) )  / c179 - c624 / c390 - ( ( c178 * 2. * ( std::pow(c177, 2) + c83 * c386)  + c624)  / c390 - ( 2. * c179 * c388 * c389)  / std::pow(c390, 2)) )  / c181 - c625 / c393 - ( ( 2. * c625)  / c393 - ( 2. * c181 * c180 * c392)  / std::pow(c393, 2)) ) ) ) ;
            const double c627 = c370 * c183;
            const double c628 = c189 * c405;
            const double c629 = c191 * c403;
            const double c630 = std::pow(c91, -4);
            const double c631 = 0.006 * c556;
            const double c632 = c192 * c426;
            const double c633 = c187 * c429;
            const double c634 = c165 * c412;
            const double c635 = c139 * c420;
            const double c636 = c138 * c410;
            const double c637 = c137 * c411;
            const double c638 = c136 * c408;
            const double c639 = c134 * c409;
            const double c640 = 2. * c321;
            const double c641 = c583 + c640;
            const double c642 = (  - c641)  / c324 - c586;
            const double c643 = c588 - c640;
            const double c644 = c156 * c419;
            const double c645 = c357 * c240 + c604;
            const double c646 = c644 + c590;
            const double c647 = -0.66666666666666666666 * c606 * c237;
            const double c648 = 1.9999999999999998 * c321;
            const double c649 = c607 + c648;
            const double c650 = -0.66666666666666666666 * c609 * c239;
            const double c651 = c610 - c648;
            const double c652 = 0.5 * ( 1.33333333333333333333 * ( c361 * c416 + c160 * 0.33333333333333333333 * ( c160 * c647 + c360 * c416)  + c364 * c414 + c158 * ( (  - c649)  / c324 - c608) )  + 1.33333333333333333333 * ( c366 * c418 + c163 * 0.33333333333333333333 * ( c163 * c650 + c365 * c418)  + c369 * c417 + c161 * ( (  - c651)  / c324 - c611) ) ) ;
            const double c653 = c185 * c422;
            const double c654 = c175 * c424;
            const double c655 = c183 * c419;
            const double c656 = c395 * c240 + c626;
            const double c657 = c655 + c620;
            const double c658 = c189 * c428;
            const double c659 = -3. * c630 * c247;
            const double c660 = c101 * c435;
            const double c661 = c107 * c103;
            const double c662 = c104 * c433;
            const double c663 = -3. * c557 * c250;
            const double c664 = c127 * c439;
            const double c665 = c130 * c103;
            const double c666 = c104 * c438;
            const double c667 = -3. * c574 * c254;
            const double c668 = c187 * c444;
            const double c669 = c189 * c443;
            const double c670 = c191 * c441;
            const double c671 = -3. * c630 * c258;
            const double c672 = 0.006 * c283;
            const double c673 = c187 * c447;
            const double c674 = c189 * c446;
            const double c675 = -3. * c630 * c269;
            const double c676 = ( -2. * c321)  / c324;
            const double c677 = c676 - ( c641 / c324 - ( c584 * c322)  / c585) ;
            const double c678 = c240 * c357;
            const double c679 = c156 * c508;
            const double c680 = c678 + c679 + c645;
            const double c681 = 0.33333333333333333333 * ( c237 * c647 + c360 * c505) ;
            const double c682 = ( -1.9999999999999998 * c321)  / c324;
            const double c683 = 0.33333333333333333333 * ( c239 * c650 + c365 * c507) ;
            const double c684 = 0.5 * ( 1.33333333333333333333 * ( c414 * c416 + c160 * c681 + c416 * c414 + c158 * ( c682 - ( c649 / c324 - ( c584 * c362)  / c585) ) )  + 1.33333333333333333333 * ( c417 * c418 + c163 * c683 + c418 * c417 + c161 * (  - ( c682 + c651 / c324 - ( c584 * c367)  / c585) ) ) ) ;
            const double c685 = 3. * ( c230 * c234 + c56 * c498) ;
            const double c686 = c240 * c395;
            const double c687 = c183 * c508;
            const double c688 = c686 + c687 + c656;
            const double c689 = -2. * ( c247 * c659 + c401 * c515) ;
            const double c690 = -2. * c247 * c671;
            const double c691 = -2. * ( c247 * c675 + c401 * c531) ;
            const double c692 = 2.388 * c535;
            const double c693 = -2. * c250 * c663;
            const double c694 = -2. * c254 * c667;
            const double c695 = -2. * c258 * c671;
            const double c696 = -2. * c258 * c675;
            const double c697 = -2. * c269 * c675;
            const double c698 = c208 * c457;
            const double c699 = c200 * c466;
            const double c700 = c199 * c448;
            const double c701 = c193 * c456;
            const double c702 = c206 * c460;
            const double c703 = c203 * c464;
            const double c704 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666);
            const double c705 = std::pow(c21, -4);
            const double c706 = c228 * c491;
            const double c707 = c224 * c496;
            const double c708 = c222 * c474;
            const double c709 = c213 * c489;
            const double c710 = c562 / c471 - ( 2. * c210 * c469 * c470)  / std::pow(c471, 2);
            const double c711 = 0.33333333333333333333 * ( c468 * c472 + c211 * -0.66666666666666666666 * ( c211 * -1.66666666666666666666 * std::pow(c39, -2.66666666666666666666) * c211 + c467 * c472)  + c472 * c468 + c209 * c710) ;
            const double c712 = c475 * c473;
            const double c713 = c711 / c214 - c712 / c477 - ( ( c212 * 2. * c478 + c712)  / c477 - ( 2. * c214 * c475 * c476)  / std::pow(c477, 2)) ;
            const double c714 = c215 * c473;
            const double c715 = c212 * c478;
            const double c716 = c483 * c482;
            const double c717 = c220 * c486;
            const double c718 = c490 + c490 + c490 + rhob * 0.03109 * ( c708 + c709 + c474 * c222 + c45 * 0.20548 * c711 + c709 + c708 + c489 * c213 + c41 * ( ( (  - 0.03109 * ( 14.1189 * c713 + 6.1977 * c711 + 3.3662 * ( c714 + c715 + c473 * c215 + c42 * c711 + c715 + c714 + c478 * c212 + c40 * c713)  + 0.62517 * 0.66666666666666666666 * ( c480 * c472 + c211 * -0.33333333333333333333 * ( c211 * -1.33333333333333333333 * std::pow(c39, -2.33333333333333333333) * c211 + c479 * c472)  + c472 * c480 + c216 * c710) ) )  / c219 - c716 / c485 - ( ( c218 * 2. * ( std::pow(c217, 2) + c43 * c481)  + c716)  / c485 - ( 2. * c219 * c483 * c484)  / std::pow(c485, 2)) )  / c221 - c717 / c488 - ( ( 2. * c717)  / c488 - ( 2. * c221 * c220 * c487)  / std::pow(c488, 2)) ) ) ;
            const double c719 = c227 * c460;
            const double c720 = c203 * c495;
            const double c721 = std::pow(c48, -4);
            const double c722 = c249 * c513;
            const double c723 = c245 * c517;
            const double c724 = c241 * c503;
            const double c725 = c235 * c509;
            const double c726 = c234 * c501;
            const double c727 = c233 * c502;
            const double c728 = c232 * c498;
            const double c729 = c230 * c500;
            const double c730 = (  - 2. * c229)  / c324 - ( c584 * c497)  / c585;
            const double c731 = 0.5 * ( 1.33333333333333333333 * ( c414 * c505 + c237 * c681 + c505 * c414 + c158 * ( (  - 2. * c236)  / c324 - ( c584 * c504)  / c585) )  + 1.33333333333333333333 * ( c417 * c507 + c239 * c683 + c507 * c417 + c161 * ( (  - 2. * c238)  / c324 - ( c584 * c506)  / c585) ) ) ;
            const double c732 = c243 * c510;
            const double c733 = c242 * c511;
            const double c734 = c246 * c516;
            const double c735 = c248 * c514;
            const double c736 = 0.006 * c704;
            const double c737 = c245 * c519;
            const double c738 = c246 * c518;
            const double c739 = c200 * c525;
            const double c740 = c206 * c202;
            const double c741 = c203 * c523;
            const double c742 = -3. * c705 * c261;
            const double c743 = c224 * c529;
            const double c744 = c227 * c202;
            const double c745 = c203 * c528;
            const double c746 = -3. * c721 * c265;
            const double c747 = c245 * c533;
            const double c748 = c246 * c532;
            const double c749 = c248 * c530;
            const double c750 = 0.006 * c459;
            const double c751 = 2.388 * c544;
            const double c752 = -2. * c261 * c742;
            const double c753 = -2. * c265 * c746;
            const double c754 = c7 * c534;
            const double c755 = c7 * c537;
            const double c756 = c257 * c539;
            const double c757 = c257 * c541;
            const double c758 = c19 * c543;
            const double c759 = c19 * c546;
            const double c760 = c268 * c548;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.930525736349100025 * ( c550 + c551 + c281 * c109 + c12 * ( c552 + c553 + c272 * c100 + c5 * 1.33333333333333333333 * c277 + c553 + c552 + c280 * c94 + c1 * ( c274 * c279 + c99 * ( c99 * attenuation(3, c4) * c99 + c273 * c279)  + c279 * c274 + c95 * 0.15 * (  - ( c276 * c278 + c98 * -2. * ( c98 * -3. * std::pow(c3, -4) * c98 + c275 * c278)  + c278 * c276 + c96 * 3.89777708972075395896 * 0.33333333333333333333 * -0.66666666666666666666 * -1.66666666666666666666 * c7) ) ) )  + c551 + c550 + c290 * c101 + c6 * ( c282 * c289 + c108 * 2.388 * c289 + c289 * c282 + c102 * 0.004 * ( c554 + c555 + c284 * c107 + c10 * c556 + c555 + c554 + c288 * c104 + c8 * (  - ( c286 * c287 + c106 * -2. * ( c106 * -3. * c557 * c106 + c285 * c287)  + c287 * c286 + c105 * 0.004 * c556) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c558 + c559 + c315 * c131 + c37 * c571 + c559 + c558 + c320 * c127 + c34 * -0.257 * 0.2 * ( c572 + c573 + c284 * c130 + c36 * c556 + c573 + c572 + c319 * c104 + c8 * (  - ( c317 * c318 + c129 * -2. * ( c129 * -3. * c574 * c129 + c316 * c318)  + c318 * c317 + c128 * 0.2 * c556) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c575 + c576 + c400 * c192 + c93 * ( c399 + c399 + c399 + c51 * ( ( c577 + c578 + c331 * c165 + c73 * ( c579 + c580 + c329 * c138 + c57 * ( c581 + c582 + c325 * c136 + c53 * c587 + c582 + c581 + c328 * c134 + c52 * ( (  - c588)  / c324 - c589) )  + c580 + c579 + c330 * c137 + c54 * 2. * ( 2. * c134 * c325 + c325 * c134 + c55 * c587) )  + c578 + c577 + c371 * c139 + c58 * 0.033774 * ( c590 + c591 + c357 * c164 + c604 + c591 + c590 + c605 + c69 * c612) )  / c75 - c617 + ( c618 + c619 + c384 * c185 + c87 * 4. * ( c383 * c325 + c134 * 3. * ( c134 * c138 + c56 * c325)  + c325 * c383 + c174 * c587)  + c619 + c618 + c398 * c175 + c81 * ( c620 + c621 + c395 * c164 + c626 + c621 + c620 + c627 + c86 * c612) )  / c74)  + c571)  + c576 + c575 + c406 * c187 + c89 * -1.85 * ( c628 + c629 + c405 * c189 + c90 * (  - ( c402 * c404 + c190 * -2. * ( c190 * -3. * c630 * c190 + c401 * c404)  + c404 * c402 + c188 * c631 / 2.) )  + c629 + c628 + c403 * c191 + c92 * c631)  / 2. : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = (rhoa >= eps ? (rhob >= eps ? c632 + c633 + c400 * c249 + c93 * ( c425 + c425 + c399 + c51 * ( ( c634 + c635 + c331 * c241 + c73 * ( c636 + c637 + c329 * c234 + c57 * ( c638 + c639 + c325 * c232 + c53 * c642 + c639 + c638 + c328 * c230 + c52 * ( (  - c643)  / c324 - c589) )  + c637 + c636 + c330 * c233 + c54 * 2. * ( 2. * c134 * c408 + c325 * c230 + c55 * c642) )  + c635 + c634 + c371 * c235 + c58 * 0.033774 * ( c590 + c644 + c645 + c646 + c605 + c69 * c652) )  / c75 - c617 + ( c653 + c654 + c384 * c243 + c87 * 4. * ( c383 * c408 + c134 * 3. * ( c134 * c234 + c56 * c408)  + c325 * c421 + c174 * c642)  + c654 + c653 + c398 * c242 + c81 * ( c620 + c655 + c656 + c657 + c627 + c86 * c652) )  / c74) )  + c633 + c632 + c406 * c245 + c89 * -1.85 * ( c658 + c405 * c246 + c90 * (  - ( c190 * -2. * c190 * c659 + c404 * c427) )  + c658 + c403 * c248)  / 2. : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.930525736349100025 * ( c660 + c281 * c253 + c660 + c6 * ( c282 * c434 + c108 * 2.388 * c434 + c289 * c430 + c102 * 0.004 * ( c661 + c662 + c284 * c251 + c10 * c283 + c662 + c661 + c288 * c7 + c8 * (  - ( c286 * c432 + c106 * -2. * ( c106 * c663 + c285 * c432)  + c287 * c431 + c105 * 0.004 * c283) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c664 + c315 * c256 + c664 + c34 * -0.257 * 0.2 * ( c665 + c666 + c284 * c255 + c36 * c283 + c666 + c665 + c319 * c7 + c8 * (  - ( c317 * c437 + c129 * -2. * ( c129 * c667 + c316 * c437)  + c318 * c436 + c128 * 0.2 * c283) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c668 + c400 * c260 + c668 + c89 * -1.85 * ( c669 + c670 + c405 * c257 + c90 * (  - ( c402 * c442 + c190 * -2. * ( c190 * c671 + c401 * c442)  + c404 * c440 + c188 * c672 / 2.) )  + c670 + c669 + c403 * c259 + c92 * c672)  / 2. : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = (rhoa >= eps ? (rhob >= eps ? c673 + c400 * c271 + c673 + c89 * -1.85 * ( c674 + c405 * c268 + c90 * (  - ( c190 * -2. * c190 * c675 + c404 * c445) )  + c674 + c403 * c270)  / 2. : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = (rhoa >= eps ? (rhob >= eps ? c249 * c426 + c187 * c517 + c426 * c249 + c93 * ( c512 + c425 + c425 + c51 * ( ( c241 * c412 + c139 * c509 + c412 * c241 + c73 * ( c234 * c410 + c137 * c502 + c410 * c234 + c57 * ( c232 * c408 + c134 * c500 + c408 * c232 + c53 * c677 + c230 * c409 + c136 * c498 + c409 * c230 + c52 * (  - ( c676 + c643 / c324 - ( c584 * c326)  / c585) ) )  + c233 * c411 + c138 * c501 + c411 * c233 + c54 * 2. * ( c230 * c408 + c134 * c498 + c408 * c230 + c55 * c677) )  + c235 * c420 + c165 * c503 + c420 * c235 + c58 * 0.033774 * ( c680 + c646 + c419 * c156 + c69 * c684) )  / c75 - c617 + ( c243 * c422 + c175 * c511 + c422 * c243 + c87 * 4. * ( c421 * c408 + c134 * c685 + c408 * c421 + c174 * c677)  + c242 * c424 + c185 * c510 + c424 * c242 + c81 * ( c688 + c657 + c419 * c183 + c86 * c684) )  / c74) )  + c245 * c429 + c192 * c513 + c429 * c245 + c89 * -1.85 * ( c246 * c428 + c191 * c514 + c428 * c246 + c90 * (  - c190 * c689)  + c189 * c516)  / 2. : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = (rhoa >= eps ? (rhob >= eps ? c187 * c519 + c426 * c260 + c245 * c444 + c89 * -1.85 * ( c246 * c443 + c428 * c257 + c90 * (  - ( c427 * c442 + c190 * c690) )  + c248 * c441 + c189 * c518)  / 2. : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = (rhoa >= eps ? (rhob >= eps ? c187 * c533 + c426 * c271 + c245 * c447 + c89 * -1.85 * ( c246 * c446 + c191 * c530 + c428 * c268 + c90 * (  - c190 * c691)  + c189 * c532)  / 2. : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.930525736349100025 * ( c101 * c536 + c6 * ( c430 * c434 + c108 * c692 + c434 * c430 + c102 * 0.004 * ( c251 * c103 + c104 * c534 + c103 * c251 + c7 * c433 + c433 * c7 + c8 * (  - ( c431 * c432 + c106 * c693 + c432 * c431) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c127 * c538 + c34 * -0.257 * 0.2 * ( c255 * c103 + c104 * c537 + c103 * c255 + c7 * c438 + c438 * c7 + c8 * (  - ( c436 * c437 + c129 * c694 + c437 * c436) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c187 * c540 + c89 * -1.85 * ( c257 * c443 + c443 * c257 + c90 * (  - ( c440 * c442 + c190 * c695 + c442 * c440) )  + c259 * c441 + c189 * c539 + c441 * c259)  / 2. : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = (rhoa >= eps ? (rhob >= eps ? c187 * c542 + c89 * -1.85 * ( c257 * c446 + c443 * c268 + c90 * (  - ( c190 * c696 + c442 * c445) )  + c189 * c541 + c441 * c270)  / 2. : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = (rhoa >= eps ? (rhob >= eps ? c187 * c549 + c89 * -1.85 * ( c268 * c446 + c446 * c268 + c90 * (  - c190 * c697)  + c189 * c548)  / 2. : 0.) : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.930525736349100025 * ( c698 + c699 + c457 * c208 + c24 * ( c700 + c701 + c448 * c199 + c17 * 1.33333333333333333333 * c453 + c701 + c700 + c456 * c193 + c13 * ( c450 * c455 + c198 * ( c198 * attenuation(3, c16) * c198 + c449 * c455)  + c455 * c450 + c194 * 0.15 * (  - ( c452 * c454 + c197 * -2. * ( c197 * -3. * std::pow(c15, -4) * c197 + c451 * c454)  + c454 * c452 + c195 * 3.89777708972075395896 * 0.33333333333333333333 * -0.66666666666666666666 * -1.66666666666666666666 * c19) ) ) )  + c699 + c698 + c466 * c200 + c18 * ( c458 * c465 + c207 * 2.388 * c465 + c465 * c458 + c201 * 0.004 * ( c702 + c703 + c460 * c206 + c22 * c704 + c703 + c702 + c464 * c203 + c20 * (  - ( c462 * c463 + c205 * -2. * ( c205 * -3. * c705 * c205 + c461 * c463)  + c463 * c462 + c204 * 0.004 * c704) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c706 + c707 + c491 * c228 + c50 * c718 + c707 + c706 + c496 * c224 + c47 * -0.257 * 0.2 * ( c719 + c720 + c460 * c227 + c49 * c704 + c720 + c719 + c495 * c203 + c20 * (  - ( c493 * c494 + c226 * -2. * ( c226 * -3. * c721 * c226 + c492 * c494)  + c494 * c493 + c225 * 0.2 * c704) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c722 + c723 + c513 * c249 + c93 * ( c512 + c512 + c512 + c51 * ( ( c724 + c725 + c503 * c241 + c73 * ( c726 + c727 + c501 * c234 + c57 * ( c728 + c729 + c498 * c232 + c53 * c730 + c729 + c728 + c500 * c230 + c52 * ( (  - 2. * c231)  / c324 - ( c584 * c499)  / c585) )  + c727 + c726 + c502 * c233 + c54 * 2. * ( 2. * c230 * c498 + c498 * c230 + c55 * c730) )  + c725 + c724 + c509 * c235 + c58 * 0.033774 * ( c680 + c679 + c678 + c508 * c156 + c69 * c731) )  / c75 - c617 + ( c732 + c733 + c510 * c243 + c87 * 4. * ( c421 * c498 + c230 * c685 + c498 * c421 + c174 * c730)  + c733 + c732 + c511 * c242 + c81 * ( c688 + c687 + c686 + c508 * c183 + c86 * c731) )  / c74)  + c718)  + c723 + c722 + c517 * c245 + c89 * -1.85 * ( c734 + c735 + c516 * c246 + c90 * (  - ( c427 * c515 + c247 * c689 + c515 * c427 + c188 * c736 / 2.) )  + c735 + c734 + c514 * c248 + c92 * c736)  / 2. : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = (rhoa >= eps ? (rhob >= eps ? c737 + c513 * c260 + c737 + c89 * -1.85 * ( c738 + c516 * c257 + c90 * (  - ( c247 * c690 + c515 * c440) )  + c738 + c514 * c259)  / 2. : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.930525736349100025 * ( c739 + c457 * c264 + c739 + c18 * ( c458 * c524 + c207 * 2.388 * c524 + c465 * c520 + c201 * 0.004 * ( c740 + c741 + c460 * c262 + c22 * c459 + c741 + c740 + c464 * c19 + c20 * (  - ( c462 * c522 + c205 * -2. * ( c205 * c742 + c461 * c522)  + c463 * c521 + c204 * 0.004 * c459) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c743 + c491 * c267 + c743 + c47 * -0.257 * 0.2 * ( c744 + c745 + c460 * c266 + c49 * c459 + c745 + c744 + c495 * c19 + c20 * (  - ( c493 * c527 + c226 * -2. * ( c226 * c746 + c492 * c527)  + c494 * c526 + c225 * 0.2 * c459) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c747 + c513 * c271 + c747 + c89 * -1.85 * ( c748 + c749 + c516 * c268 + c90 * (  - ( c427 * c531 + c247 * c691 + c515 * c445 + c188 * c750 / 2.) )  + c749 + c748 + c514 * c270 + c92 * c750)  / 2. : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = (rhoa >= eps ? (rhob >= eps ? c245 * c540 + c89 * -1.85 * ( c257 * c518 + c518 * c257 + c90 * (  - c247 * c695)  + c246 * c539)  / 2. : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = (rhoa >= eps ? (rhob >= eps ? c245 * c542 + c89 * -1.85 * ( c257 * c532 + c518 * c268 + c90 * (  - ( c440 * c531 + c247 * c696) )  + c259 * c530 + c246 * c541)  / 2. : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.930525736349100025 * ( c200 * c545 + c18 * ( c520 * c524 + c207 * c751 + c524 * c520 + c201 * 0.004 * ( c262 * c202 + c203 * c543 + c202 * c262 + c19 * c523 + c523 * c19 + c20 * (  - ( c521 * c522 + c205 * c752 + c522 * c521) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c224 * c547 + c47 * -0.257 * 0.2 * ( c266 * c202 + c203 * c546 + c202 * c266 + c19 * c528 + c528 * c19 + c20 * (  - ( c526 * c527 + c226 * c753 + c527 * c526) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c245 * c549 + c89 * -1.85 * ( c268 * c532 + c532 * c268 + c90 * (  - ( c445 * c531 + c247 * c697 + c531 * c445) )  + c270 * c530 + c246 * c548 + c530 * c270)  / 2. : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.930525736349100025 * c6 * ( c430 * c535 + c252 * c692 + c535 * c430 + c102 * 0.004 * ( c754 + c754 + c534 * c7 + c8 * (  - c250 * c693) ) )  : 0.) + (rhoa >= eps ?  - c34 * -0.257 * 0.2 * ( c755 + c755 + c537 * c7 + c8 * (  - c254 * c694) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c89 * -1.85 * ( c756 + c539 * c257 + c90 * (  - c258 * c695)  + c756)  / 2. : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = (rhoa >= eps ? (rhob >= eps ? c89 * -1.85 * ( c757 + c539 * c268 + c90 * (  - c258 * c696)  + c757)  / 2. : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = (rhoa >= eps ? (rhob >= eps ? c89 * -1.85 * ( c268 * c541 + c541 * c268 + c90 * (  - c258 * c697)  + c257 * c548)  / 2. : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.930525736349100025 * c18 * ( c520 * c544 + c263 * c751 + c544 * c520 + c201 * 0.004 * ( c758 + c758 + c543 * c19 + c20 * (  - c261 * c752) ) )  : 0.) + (rhob >= eps ?  - c47 * -0.257 * 0.2 * ( c759 + c759 + c546 * c19 + c20 * (  - c265 * c753) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c89 * -1.85 * ( c760 + c548 * c268 + c90 * (  - c269 * c697)  + c760)  / 2. : 0.) : 0.);


            return result;
        }
    }
}

