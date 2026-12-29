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
        XCFunctionalData b97_1_xc_functional(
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
            const double c2 = std::pow(rhoa, -2.66666666666666666666);
            const double c3 = gammaaa * c2;
            const double c4 = 0.004 * c3 + 1.;
            const double c5 = std::pow(c4, -1);
            const double c6 = 0.004 * c3 * c5;
            const double c7 = horner(c6, 0.789518, 0.573805, 0.660975);
            const double c8 = std::pow(rhob, 1.33333333333333333333);
            const double c9 = std::pow(rhob, -2.66666666666666666666);
            const double c10 = gammabb * c9;
            const double c11 = 0.004 * c10 + 1.;
            const double c12 = std::pow(c11, -1);
            const double c13 = 0.004 * c10 * c12;
            const double c14 = horner(c13, 0.789518, 0.573805, 0.660975);
            const double c15 = 4. * Pi * rhoa;
            const double c16 = 3. / c15;
            const double c17 = std::pow(c16, 0.33333333333333333333);
            const double c18 = 0.20548 * c17 + 1.;
            const double c19 = std::sqrt(c17);
            const double c20 = 0.03109 * ( 14.1189 * c19 + 6.1977 * c17 + 3.3662 * c17 * c19 + 0.62517 * std::pow(c16, 0.66666666666666666666)) ;
            const double c21 = 1. / c20;
            const double c22 = std::log1p(c21);
            const double c23 = 0.03109 * c18 * c22;
            const double c24 = rhoa * c23;
            const double c25 = 0.2 * c3 + 1.;
            const double c26 = std::pow(c25, -1);
            const double c27 = 0.2 * c3 * c26;
            const double c28 = horner(c27, 0.0820011, 2.71681, -2.87103);
            const double c29 = 4. * Pi * rhob;
            const double c30 = 3. / c29;
            const double c31 = std::pow(c30, 0.33333333333333333333);
            const double c32 = 0.20548 * c31 + 1.;
            const double c33 = std::sqrt(c31);
            const double c34 = 0.03109 * ( 14.1189 * c33 + 6.1977 * c31 + 3.3662 * c31 * c33 + 0.62517 * std::pow(c30, 0.66666666666666666666)) ;
            const double c35 = 1. / c34;
            const double c36 = std::log1p(c35);
            const double c37 = 0.03109 * c32 * c36;
            const double c38 = rhob * c37;
            const double c39 = 0.2 * c10 + 1.;
            const double c40 = std::pow(c39, -1);
            const double c41 = 0.2 * c10 * c40;
            const double c42 = horner(c41, 0.0820011, 2.71681, -2.87103);
            const double c43 = rhoa + rhob;
            const double c44 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c45 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c46 = c44 * c45;
            const double c47 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c48 = std::pow(c47, 2);
            const double c49 = c48 + 1.;
            const double c50 = c46 * c49;
            const double c51 = 4. * Pi * c43;
            const double c52 = 3. / c51;
            const double c53 = std::pow(c52, 0.33333333333333333333);
            const double c54 = 0.11125 * c53 + 1.;
            const double c55 = std::sqrt(c53);
            const double c56 = c53 * c55;
            const double c57 = std::pow(c52, 0.66666666666666666666);
            const double c58 = 0.033774 * ( 10.357 * c55 + 3.6231 * c53 + 0.88026 * c56 + 0.49671 * c57) ;
            const double c59 = 1. / c58;
            const double c60 = std::log1p(c59);
            const double c61 = c54 * c60;
            const double c62 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c63 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c64 = 0.5 * ( std::pow(c62, 1.33333333333333333333) + std::pow(c63, 1.33333333333333333333) - 2.) ;
            const double c65 = 0.033774 * c61 * c64;
            const double c66 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c67 = 1.709921 * c66;
            const double c68 = 0.21370 * c53 + 1.;
            const double c69 = 0.062182 * ( 7.5957 * c55 + 3.5876 * c53 + 1.6382 * c56 + 0.49294 * c57) ;
            const double c70 = 1. / c69;
            const double c71 = std::log1p(c70);
            const double c72 = 0.062182 * c68 * c71;
            const double c73 = std::pow(c47, 4);
            const double c74 = 0.20548 * c53 + 1.;
            const double c75 = 0.03109 * ( 14.1189 * c55 + 6.1977 * c53 + 3.3662 * c56 + 0.62517 * c57) ;
            const double c76 = 1. / c75;
            const double c77 = std::log1p(c76);
            const double c78 = c72 - 0.03109 * c74 * c77;
            const double c79 = c78 * c64;
            const double c80 = ( c50 * c65)  / c67 - c72 + ( c73 * c79)  / c66;
            const double c81 = c43 * c80 + c24 + c38;
            const double c82 = 0.006 * ( c3 + c10) ;
            const double c83 = c82 / 2. + 1.;
            const double c84 = std::pow(c83, -1);
            const double c85 = ( c84 * c82)  / 2.;
            const double c86 = horner(c85, 0.955689, 0.788552, -5.47869);
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c7 : 0.) + (rhob >= eps ? -0.930525736349100025 * c8 * c14 : 0.) + (rhoa >= eps ?  - c24 * c28 : 0.) + (rhob >= eps ?  - c38 * c42 : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * c86 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c87 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c88 = horner(c6, 0.573805, 1.32195);
            const double c89 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c90 = gammaaa * c89;
            const double c91 = std::pow(c4, -2);
            const double c92 = 0.004 * c90;
            const double c93 =  - c91 * c92;
            const double c94 = 0.004 * ( c5 * c90 + c3 * c93) ;
            const double c95 = c88 * c94;
            const double c96 = std::pow(c16, -0.66666666666666666666);
            const double c97 = 4. * Pi;
            const double c98 = -3. * c97;
            const double c99 = std::pow(c15, 2);
            const double c100 = c98 / c99;
            const double c101 = 0.33333333333333333333 * c96 * c100;
            const double c102 = 0.20548 * c101;
            const double c103 = 2. * c19;
            const double c104 = c101 / c103;
            const double c105 = std::pow(c16, -0.33333333333333333333);
            const double c106 = 0.03109 * ( 14.1189 * c104 + 6.1977 * c101 + 3.3662 * ( c19 * c101 + c17 * c104)  + 0.62517 * 0.66666666666666666666 * c105 * c100) ;
            const double c107 =  - c106;
            const double c108 = std::pow(c20, 2);
            const double c109 = c107 / c108;
            const double c110 = c21 + 1.;
            const double c111 = c109 / c110;
            const double c112 = 0.03109 * ( c22 * c102 + c18 * c111) ;
            const double c113 = c23 + rhoa * c112;
            const double c114 = horner(c27, 2.71681, -5.74206);
            const double c115 = std::pow(c25, -2);
            const double c116 = 0.2 * c90;
            const double c117 =  - c115 * c116;
            const double c118 = 0.2 * ( c26 * c90 + c3 * c117) ;
            const double c119 = c114 * c118;
            const double c120 = 2. * rhob;
            const double c121 = std::pow(c43, 2);
            const double c122 = c120 / c121;
            const double c123 = -2. * rhob;
            const double c124 = c123 / c121;
            const double c125 = c45 * c122 + c44 * c124;
            const double c126 = 2. * c47 * c122;
            const double c127 = c49 * c125 + c46 * c126;
            const double c128 = std::pow(c52, -0.66666666666666666666);
            const double c129 = std::pow(c51, 2);
            const double c130 = c98 / c129;
            const double c131 = 0.33333333333333333333 * c128 * c130;
            const double c132 = 0.11125 * c131;
            const double c133 = 2. * c55;
            const double c134 = c131 / c133;
            const double c135 = c55 * c131 + c53 * c134;
            const double c136 = std::pow(c52, -0.33333333333333333333);
            const double c137 = 0.66666666666666666666 * c136 * c130;
            const double c138 = 0.033774 * ( 10.357 * c134 + 3.6231 * c131 + 0.88026 * c135 + 0.49671 * c137) ;
            const double c139 =  - c138;
            const double c140 = std::pow(c58, 2);
            const double c141 = c139 / c140;
            const double c142 = c59 + 1.;
            const double c143 = c141 / c142;
            const double c144 = c60 * c132 + c54 * c143;
            const double c145 = c64 * c144;
            const double c146 = std::pow(c62, 0.33333333333333333333);
            const double c147 = 1.9999999999999998 * rhob;
            const double c148 = c147 / c121;
            const double c149 = std::pow(c63, 0.33333333333333333333);
            const double c150 = -1.9999999999999998 * rhob;
            const double c151 = c150 / c121;
            const double c152 = 0.5 * ( 1.33333333333333333333 * c146 * c148 + 1.33333333333333333333 * c149 * c151) ;
            const double c153 = 0.033774 * ( c145 + c61 * c152) ;
            const double c154 = 0.2137 * c131;
            const double c155 = 0.062182 * ( 7.5957 * c134 + 3.5876 * c131 + 1.6382 * c135 + 0.49294 * c137) ;
            const double c156 =  - c155;
            const double c157 = std::pow(c69, 2);
            const double c158 = c156 / c157;
            const double c159 = c70 + 1.;
            const double c160 = c158 / c159;
            const double c161 = 0.062182 * ( c71 * c154 + c68 * c160) ;
            const double c162 = std::pow(c47, 3);
            const double c163 = 4. * c162 * c122;
            const double c164 = 0.20548 * c131;
            const double c165 = 0.03109 * ( 14.1189 * c134 + 6.1977 * c131 + 3.3662 * c135 + 0.62517 * c137) ;
            const double c166 =  - c165;
            const double c167 = std::pow(c75, 2);
            const double c168 = c166 / c167;
            const double c169 = c76 + 1.;
            const double c170 = c168 / c169;
            const double c171 = c161 - 0.03109 * ( c77 * c164 + c74 * c170) ;
            const double c172 = c64 * c171;
            const double c173 = c172 + c78 * c152;
            const double c174 = ( c65 * c127 + c50 * c153)  / c67 - c161 + ( c79 * c163 + c73 * c173)  / c66;
            const double c175 = c80 + c43 * c174 + c113;
            const double c176 = horner(c85, 0.788552, -10.95738);
            const double c177 = std::pow(c83, -2);
            const double c178 = 0.006 * c90;
            const double c179 = c178 / 2.;
            const double c180 =  - c177 * c179;
            const double c181 = ( c82 * c180 + c84 * c178)  / 2.;
            const double c182 = c176 * c181;
            const double c183 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c184 = horner(c13, 0.573805, 1.32195);
            const double c185 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c186 = gammabb * c185;
            const double c187 = std::pow(c11, -2);
            const double c188 = 0.004 * c186;
            const double c189 =  - c187 * c188;
            const double c190 = 0.004 * ( c12 * c186 + c10 * c189) ;
            const double c191 = c184 * c190;
            const double c192 = std::pow(c30, -0.66666666666666666666);
            const double c193 = std::pow(c29, 2);
            const double c194 = c98 / c193;
            const double c195 = 0.33333333333333333333 * c192 * c194;
            const double c196 = 0.20548 * c195;
            const double c197 = 2. * c33;
            const double c198 = c195 / c197;
            const double c199 = std::pow(c30, -0.33333333333333333333);
            const double c200 = 0.03109 * ( 14.1189 * c198 + 6.1977 * c195 + 3.3662 * ( c33 * c195 + c31 * c198)  + 0.62517 * 0.66666666666666666666 * c199 * c194) ;
            const double c201 =  - c200;
            const double c202 = std::pow(c34, 2);
            const double c203 = c201 / c202;
            const double c204 = c35 + 1.;
            const double c205 = c203 / c204;
            const double c206 = 0.03109 * ( c36 * c196 + c32 * c205) ;
            const double c207 = c37 + rhob * c206;
            const double c208 = horner(c41, 2.71681, -5.74206);
            const double c209 = std::pow(c39, -2);
            const double c210 = 0.2 * c186;
            const double c211 =  - c209 * c210;
            const double c212 = 0.2 * ( c40 * c186 + c10 * c211) ;
            const double c213 = c208 * c212;
            const double c214 = -2. * rhoa;
            const double c215 = c214 / c121;
            const double c216 = 2. * rhoa;
            const double c217 = c216 / c121;
            const double c218 = c45 * c215 + c44 * c217;
            const double c219 = 2. * c47 * c215;
            const double c220 = c49 * c218 + c46 * c219;
            const double c221 = -1.9999999999999998 * rhoa;
            const double c222 = c221 / c121;
            const double c223 = 1.9999999999999998 * rhoa;
            const double c224 = c223 / c121;
            const double c225 = 0.5 * ( 1.33333333333333333333 * c146 * c222 + 1.33333333333333333333 * c149 * c224) ;
            const double c226 = 0.033774 * ( c145 + c61 * c225) ;
            const double c227 = 4. * c162 * c215;
            const double c228 = c172 + c78 * c225;
            const double c229 = ( c65 * c220 + c50 * c226)  / c67 - c161 + ( c79 * c227 + c73 * c228)  / c66;
            const double c230 = c80 + c43 * c229 + c207;
            const double c231 = 0.006 * c186;
            const double c232 = c231 / 2.;
            const double c233 =  - c177 * c232;
            const double c234 = ( c82 * c233 + c84 * c231)  / 2.;
            const double c235 = c176 * c234;
            const double c236 = 0.004 * c2;
            const double c237 =  - c91 * c236;
            const double c238 = 0.004 * ( c5 * c2 + c3 * c237) ;
            const double c239 = c88 * c238;
            const double c240 = 0.2 * c2;
            const double c241 =  - c115 * c240;
            const double c242 = 0.2 * ( c26 * c2 + c3 * c241) ;
            const double c243 = c114 * c242;
            const double c244 = 0.006 * c2;
            const double c245 = c244 / 2.;
            const double c246 =  - c177 * c245;
            const double c247 = ( c82 * c246 + c84 * c244)  / 2.;
            const double c248 = c176 * c247;
            const double c249 = 0.004 * c9;
            const double c250 =  - c187 * c249;
            const double c251 = 0.004 * ( c12 * c9 + c10 * c250) ;
            const double c252 = c184 * c251;
            const double c253 = 0.2 * c9;
            const double c254 =  - c209 * c253;
            const double c255 = 0.2 * ( c40 * c9 + c10 * c254) ;
            const double c256 = c208 * c255;
            const double c257 = 0.006 * c9;
            const double c258 = c257 / 2.;
            const double c259 =  - c177 * c258;
            const double c260 = ( c82 * c259 + c84 * c257)  / 2.;
            const double c261 = c176 * c260;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c7 * c87 + c1 * c95)  : 0.) + (rhoa >= eps ?  - ( c28 * c113 + c24 * c119)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c86 * c175 + c81 * c182 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c14 * c183 + c8 * c191)  : 0.) + (rhob >= eps ?  - ( c42 * c207 + c38 * c213)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c86 * c230 + c81 * c235 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c239 : 0.) + (rhoa >= eps ?  - c24 * c243 : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * c248 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c8 * c252 : 0.) + (rhob >= eps ?  - c38 * c256 : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * c261 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c262 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c263 = 1.32195 * c94;
            const double c264 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c265 = gammaaa * c264;
            const double c266 = std::pow(c4, -3);
            const double c267 = -2. * c266 * c92;
            const double c268 = 0.004 * c265;
            const double c269 =  - ( c92 * c267 + c91 * c268) ;
            const double c270 = 0.004 * ( c90 * c93 + c5 * c265 + c93 * c90 + c3 * c269) ;
            const double c271 = c94 * c263 + c88 * c270;
            const double c272 = std::pow(c16, -1.66666666666666666666);
            const double c273 = -0.66666666666666666666 * c272 * c100;
            const double c274 = 2. * c15 * c97;
            const double c275 =  - c274 * c98;
            const double c276 = std::pow(c99, 2);
            const double c277 = c275 / c276;
            const double c278 = 0.33333333333333333333 * ( c100 * c273 + c96 * c277) ;
            const double c279 = 0.20548 * c278;
            const double c280 = 2. * c104;
            const double c281 = c280 * c101;
            const double c282 = std::pow(c103, 2);
            const double c283 = c278 / c103 - c281 / c282;
            const double c284 = std::pow(c16, -1.33333333333333333333);
            const double c285 = -0.33333333333333333333 * c284 * c100;
            const double c286 = 0.03109 * ( 14.1189 * c283 + 6.1977 * c278 + 3.3662 * ( c101 * c104 + c19 * c278 + c104 * c101 + c17 * c283)  + 0.62517 * 0.66666666666666666666 * ( c100 * c285 + c105 * c277) ) ;
            const double c287 =  - c286;
            const double c288 = 2. * c20 * c106;
            const double c289 = c288 * c107;
            const double c290 = std::pow(c108, 2);
            const double c291 = c287 / c108 - c289 / c290;
            const double c292 = std::pow(c109, 2);
            const double c293 = std::pow(c110, 2);
            const double c294 = c291 / c110 - c292 / c293;
            const double c295 = 0.03109 * ( c102 * c111 + c22 * c279 + c111 * c102 + c18 * c294) ;
            const double c296 = c112 + c112 + rhoa * c295;
            const double c297 = -5.74206 * c118;
            const double c298 = std::pow(c25, -3);
            const double c299 = -2. * c298 * c116;
            const double c300 = 0.2 * c265;
            const double c301 =  - ( c116 * c299 + c115 * c300) ;
            const double c302 = 0.2 * ( c90 * c117 + c26 * c265 + c117 * c90 + c3 * c301) ;
            const double c303 = c118 * c297 + c114 * c302;
            const double c304 = 2. * c43;
            const double c305 = c304 * c120;
            const double c306 =  - c305;
            const double c307 = std::pow(c121, 2);
            const double c308 = c306 / c307;
            const double c309 = c304 * c123;
            const double c310 =  - c309;
            const double c311 = c310 / c307;
            const double c312 = c122 * c124 + c45 * c308 + c124 * c122 + c44 * c311;
            const double c313 = 2. * ( std::pow(c122, 2) + c47 * c308) ;
            const double c314 = c125 * c126 + c49 * c312 + c126 * c125 + c46 * c313;
            const double c315 = std::pow(c52, -1.66666666666666666666);
            const double c316 = -0.66666666666666666666 * c315 * c130;
            const double c317 = 2. * c51 * c97;
            const double c318 =  - c317 * c98;
            const double c319 = std::pow(c129, 2);
            const double c320 = c318 / c319;
            const double c321 = 0.33333333333333333333 * ( c130 * c316 + c128 * c320) ;
            const double c322 = 0.11125 * c321;
            const double c323 = 2. * c134;
            const double c324 = c323 * c131;
            const double c325 = std::pow(c133, 2);
            const double c326 = c321 / c133 - c324 / c325;
            const double c327 = c131 * c134 + c55 * c321 + c134 * c131 + c53 * c326;
            const double c328 = std::pow(c52, -1.33333333333333333333);
            const double c329 = -0.33333333333333333333 * c328 * c130;
            const double c330 = 0.66666666666666666666 * ( c130 * c329 + c136 * c320) ;
            const double c331 = 0.033774 * ( 10.357 * c326 + 3.6231 * c321 + 0.88026 * c327 + 0.49671 * c330) ;
            const double c332 =  - c331;
            const double c333 = 2. * c58 * c138;
            const double c334 = c333 * c139;
            const double c335 = std::pow(c140, 2);
            const double c336 = c332 / c140 - c334 / c335;
            const double c337 = std::pow(c141, 2);
            const double c338 = std::pow(c142, 2);
            const double c339 = c336 / c142 - c337 / c338;
            const double c340 = c132 * c143 + c60 * c322 + c143 * c132 + c54 * c339;
            const double c341 = c64 * c340;
            const double c342 = c152 * c144;
            const double c343 = std::pow(c62, -0.66666666666666666666);
            const double c344 = 0.33333333333333333333 * c343 * c148;
            const double c345 = c304 * c147;
            const double c346 =  - c345;
            const double c347 = c346 / c307;
            const double c348 = std::pow(c63, -0.66666666666666666666);
            const double c349 = 0.33333333333333333333 * c348 * c151;
            const double c350 = c304 * c150;
            const double c351 =  - c350;
            const double c352 = c351 / c307;
            const double c353 = 0.5 * ( 1.33333333333333333333 * ( c148 * c344 + c146 * c347)  + 1.33333333333333333333 * ( c151 * c349 + c149 * c352) ) ;
            const double c354 = 0.033774 * ( c144 * c152 + c341 + c342 + c61 * c353) ;
            const double c355 = 0.2137 * c321;
            const double c356 = 0.062182 * ( 7.5957 * c326 + 3.5876 * c321 + 1.6382 * c327 + 0.49294 * c330) ;
            const double c357 =  - c356;
            const double c358 = 2. * c69 * c155;
            const double c359 = c358 * c156;
            const double c360 = std::pow(c157, 2);
            const double c361 = c357 / c157 - c359 / c360;
            const double c362 = std::pow(c158, 2);
            const double c363 = std::pow(c159, 2);
            const double c364 = c361 / c159 - c362 / c363;
            const double c365 = 0.062182 * ( c154 * c160 + c71 * c355 + c160 * c154 + c68 * c364) ;
            const double c366 = 3. * c48 * c122;
            const double c367 = 4. * ( c122 * c366 + c162 * c308) ;
            const double c368 = 0.20548 * c321;
            const double c369 = 0.03109 * ( 14.1189 * c326 + 6.1977 * c321 + 3.3662 * c327 + 0.62517 * c330) ;
            const double c370 =  - c369;
            const double c371 = 2. * c75 * c165;
            const double c372 = c371 * c166;
            const double c373 = std::pow(c167, 2);
            const double c374 = c370 / c167 - c372 / c373;
            const double c375 = std::pow(c168, 2);
            const double c376 = std::pow(c169, 2);
            const double c377 = c374 / c169 - c375 / c376;
            const double c378 = c365 - 0.03109 * ( c164 * c170 + c77 * c368 + c170 * c164 + c74 * c377) ;
            const double c379 = c64 * c378;
            const double c380 = c152 * c171;
            const double c381 = c171 * c152 + c379 + c380 + c78 * c353;
            const double c382 = ( c127 * c153 + c65 * c314 + c153 * c127 + c50 * c354)  / c67 - c365 + ( c163 * c173 + c79 * c367 + c173 * c163 + c73 * c381)  / c66;
            const double c383 = c174 + c174 + c43 * c382 + c296;
            const double c384 = -10.95738 * c181;
            const double c385 = std::pow(c83, -3);
            const double c386 = -2. * c385 * c179;
            const double c387 = 0.006 * c265;
            const double c388 = c387 / 2.;
            const double c389 =  - ( c179 * c386 + c177 * c388) ;
            const double c390 = ( c180 * c178 + c82 * c389 + c178 * c180 + c84 * c387)  / 2.;
            const double c391 = c181 * c384 + c176 * c390;
            const double c392 = 2. / c121;
            const double c393 = c392 - c305 / c307;
            const double c394 =  - ( c392 + c309 / c307) ;
            const double c395 = c122 * c217 + c45 * c393 + c124 * c215 + c44 * c394;
            const double c396 = 2. * ( c122 * c215 + c47 * c393) ;
            const double c397 = c125 * c219 + c49 * c395 + c126 * c218 + c46 * c396;
            const double c398 = c144 * c225 + c341;
            const double c399 = 0.33333333333333333333 * c343 * c222;
            const double c400 = 1.9999999999999998 / c121;
            const double c401 = c400 - c345 / c307;
            const double c402 = 0.33333333333333333333 * c348 * c224;
            const double c403 =  - ( c400 + c350 / c307) ;
            const double c404 = 0.5 * ( 1.33333333333333333333 * ( c148 * c399 + c146 * c401)  + 1.33333333333333333333 * ( c151 * c402 + c149 * c403) ) ;
            const double c405 = 0.033774 * ( c398 + c342 + c61 * c404) ;
            const double c406 = 3. * c48 * c215;
            const double c407 = 4. * ( c122 * c406 + c162 * c393) ;
            const double c408 = c171 * c225 + c379;
            const double c409 = c408 + c380 + c78 * c404;
            const double c410 = ( c127 * c226 + c65 * c397 + c153 * c220 + c50 * c405)  / c67 - c365 + ( c163 * c228 + c79 * c407 + c173 * c227 + c73 * c409)  / c66;
            const double c411 = c229 + c174 + c43 * c410;
            const double c412 = -10.95738 * c234;
            const double c413 = -2. * c385 * c232;
            const double c414 =  - c179 * c413;
            const double c415 = ( c180 * c231 + c82 * c414 + c178 * c233)  / 2.;
            const double c416 = c181 * c412 + c176 * c415;
            const double c417 = 1.32195 * c238;
            const double c418 = -2. * c266 * c236;
            const double c419 = 0.004 * c89;
            const double c420 =  - ( c92 * c418 + c91 * c419) ;
            const double c421 = 0.004 * ( c90 * c237 + c5 * c89 + c93 * c2 + c3 * c420) ;
            const double c422 = c94 * c417 + c88 * c421;
            const double c423 = -5.74206 * c242;
            const double c424 = -2. * c298 * c240;
            const double c425 = 0.2 * c89;
            const double c426 =  - ( c116 * c424 + c115 * c425) ;
            const double c427 = 0.2 * ( c90 * c241 + c26 * c89 + c117 * c2 + c3 * c426) ;
            const double c428 = c118 * c423 + c114 * c427;
            const double c429 = -10.95738 * c247;
            const double c430 = -2. * c385 * c245;
            const double c431 = 0.006 * c89;
            const double c432 = c431 / 2.;
            const double c433 =  - ( c179 * c430 + c177 * c432) ;
            const double c434 = ( c180 * c244 + c82 * c433 + c178 * c246 + c84 * c431)  / 2.;
            const double c435 = c181 * c429 + c176 * c434;
            const double c436 = -10.95738 * c260;
            const double c437 = -2. * c385 * c258;
            const double c438 =  - c179 * c437;
            const double c439 = ( c180 * c257 + c82 * c438 + c178 * c259)  / 2.;
            const double c440 = c181 * c436 + c176 * c439;
            const double c441 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c442 = 1.32195 * c190;
            const double c443 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c444 = gammabb * c443;
            const double c445 = std::pow(c11, -3);
            const double c446 = -2. * c445 * c188;
            const double c447 = 0.004 * c444;
            const double c448 =  - ( c188 * c446 + c187 * c447) ;
            const double c449 = 0.004 * ( c186 * c189 + c12 * c444 + c189 * c186 + c10 * c448) ;
            const double c450 = c190 * c442 + c184 * c449;
            const double c451 = std::pow(c30, -1.66666666666666666666);
            const double c452 = -0.66666666666666666666 * c451 * c194;
            const double c453 = 2. * c29 * c97;
            const double c454 =  - c453 * c98;
            const double c455 = std::pow(c193, 2);
            const double c456 = c454 / c455;
            const double c457 = 0.33333333333333333333 * ( c194 * c452 + c192 * c456) ;
            const double c458 = 0.20548 * c457;
            const double c459 = 2. * c198;
            const double c460 = c459 * c195;
            const double c461 = std::pow(c197, 2);
            const double c462 = c457 / c197 - c460 / c461;
            const double c463 = std::pow(c30, -1.33333333333333333333);
            const double c464 = -0.33333333333333333333 * c463 * c194;
            const double c465 = 0.03109 * ( 14.1189 * c462 + 6.1977 * c457 + 3.3662 * ( c195 * c198 + c33 * c457 + c198 * c195 + c31 * c462)  + 0.62517 * 0.66666666666666666666 * ( c194 * c464 + c199 * c456) ) ;
            const double c466 =  - c465;
            const double c467 = 2. * c34 * c200;
            const double c468 = c467 * c201;
            const double c469 = std::pow(c202, 2);
            const double c470 = c466 / c202 - c468 / c469;
            const double c471 = std::pow(c203, 2);
            const double c472 = std::pow(c204, 2);
            const double c473 = c470 / c204 - c471 / c472;
            const double c474 = 0.03109 * ( c196 * c205 + c36 * c458 + c205 * c196 + c32 * c473) ;
            const double c475 = c206 + c206 + rhob * c474;
            const double c476 = -5.74206 * c212;
            const double c477 = std::pow(c39, -3);
            const double c478 = -2. * c477 * c210;
            const double c479 = 0.2 * c444;
            const double c480 =  - ( c210 * c478 + c209 * c479) ;
            const double c481 = 0.2 * ( c186 * c211 + c40 * c444 + c211 * c186 + c10 * c480) ;
            const double c482 = c212 * c476 + c208 * c481;
            const double c483 =  - c304 * c214;
            const double c484 = c483 / c307;
            const double c485 =  - c304 * c216;
            const double c486 = c485 / c307;
            const double c487 = c215 * c217 + c45 * c484 + c217 * c215 + c44 * c486;
            const double c488 = 2. * ( std::pow(c215, 2) + c47 * c484) ;
            const double c489 = c218 * c219 + c49 * c487 + c219 * c218 + c46 * c488;
            const double c490 =  - c304 * c221;
            const double c491 = c490 / c307;
            const double c492 =  - c304 * c223;
            const double c493 = c492 / c307;
            const double c494 = 0.5 * ( 1.33333333333333333333 * ( c222 * c399 + c146 * c491)  + 1.33333333333333333333 * ( c224 * c402 + c149 * c493) ) ;
            const double c495 = 0.033774 * ( c398 + c225 * c144 + c61 * c494) ;
            const double c496 = 4. * ( c215 * c406 + c162 * c484) ;
            const double c497 = c408 + c225 * c171 + c78 * c494;
            const double c498 = ( c220 * c226 + c65 * c489 + c226 * c220 + c50 * c495)  / c67 - c365 + ( c227 * c228 + c79 * c496 + c228 * c227 + c73 * c497)  / c66;
            const double c499 = c229 + c229 + c43 * c498 + c475;
            const double c500 = 0.006 * c444;
            const double c501 = c500 / 2.;
            const double c502 =  - ( c232 * c413 + c177 * c501) ;
            const double c503 = ( c233 * c231 + c82 * c502 + c231 * c233 + c84 * c500)  / 2.;
            const double c504 = c234 * c412 + c176 * c503;
            const double c505 =  - c232 * c430;
            const double c506 = ( c233 * c244 + c82 * c505 + c231 * c246)  / 2.;
            const double c507 = c234 * c429 + c176 * c506;
            const double c508 = 1.32195 * c251;
            const double c509 = -2. * c445 * c249;
            const double c510 = 0.004 * c185;
            const double c511 =  - ( c188 * c509 + c187 * c510) ;
            const double c512 = 0.004 * ( c186 * c250 + c12 * c185 + c189 * c9 + c10 * c511) ;
            const double c513 = c190 * c508 + c184 * c512;
            const double c514 = -5.74206 * c255;
            const double c515 = -2. * c477 * c253;
            const double c516 = 0.2 * c185;
            const double c517 =  - ( c210 * c515 + c209 * c516) ;
            const double c518 = 0.2 * ( c186 * c254 + c40 * c185 + c211 * c9 + c10 * c517) ;
            const double c519 = c212 * c514 + c208 * c518;
            const double c520 = 0.006 * c185;
            const double c521 = c520 / 2.;
            const double c522 =  - ( c232 * c437 + c177 * c521) ;
            const double c523 = ( c233 * c257 + c82 * c522 + c231 * c259 + c84 * c520)  / 2.;
            const double c524 = c234 * c436 + c176 * c523;
            const double c525 =  - c236 * c418;
            const double c526 = 0.004 * ( c2 * c237 + c237 * c2 + c3 * c525) ;
            const double c527 = c238 * c417 + c88 * c526;
            const double c528 =  - c240 * c424;
            const double c529 = 0.2 * ( c2 * c241 + c241 * c2 + c3 * c528) ;
            const double c530 = c242 * c423 + c114 * c529;
            const double c531 =  - c245 * c430;
            const double c532 = ( c246 * c244 + c82 * c531 + c244 * c246)  / 2.;
            const double c533 = c247 * c429 + c176 * c532;
            const double c534 =  - c245 * c437;
            const double c535 = ( c246 * c257 + c82 * c534 + c244 * c259)  / 2.;
            const double c536 = c247 * c436 + c176 * c535;
            const double c537 =  - c249 * c509;
            const double c538 = 0.004 * ( c9 * c250 + c250 * c9 + c10 * c537) ;
            const double c539 = c251 * c508 + c184 * c538;
            const double c540 =  - c253 * c515;
            const double c541 = 0.2 * ( c9 * c254 + c254 * c9 + c10 * c540) ;
            const double c542 = c255 * c514 + c208 * c541;
            const double c543 =  - c258 * c437;
            const double c544 = ( c259 * c257 + c82 * c543 + c257 * c259)  / 2.;
            const double c545 = c260 * c436 + c176 * c544;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c87 * c95 + c7 * c262 + c95 * c87 + c1 * c271)  : 0.) + (rhoa >= eps ?  - ( c113 * c119 + c28 * c296 + c119 * c113 + c24 * c303)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c175 * c182 + c86 * c383 + c182 * c175 + c81 * c391 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c175 * c235 + c86 * c411 + c182 * c230 + c81 * c416 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c87 * c239 + c1 * c422)  : 0.) + (rhoa >= eps ?  - ( c113 * c243 + c24 * c428)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c175 * c248 + c81 * c435 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c175 * c261 + c81 * c440 : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c183 * c191 + c14 * c441 + c191 * c183 + c8 * c450)  : 0.) + (rhob >= eps ?  - ( c207 * c213 + c42 * c475 + c213 * c207 + c38 * c482)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c230 * c235 + c86 * c499 + c235 * c230 + c81 * c504 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c230 * c248 + c81 * c507 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c183 * c252 + c8 * c513)  : 0.) + (rhob >= eps ?  - ( c207 * c256 + c38 * c519)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c230 * c261 + c81 * c524 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c527 : 0.) + (rhoa >= eps ?  - c24 * c530 : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * c533 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c81 * c536 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c8 * c539 : 0.) + (rhob >= eps ?  - c38 * c542 : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * c545 : 0.) : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c546 = c95 * c262;
            const double c547 = c87 * c271;
            const double c548 = c93 * c265;
            const double c549 = c90 * c269;
            const double c550 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666);
            const double c551 = std::pow(c4, -4);
            const double c552 = c119 * c296;
            const double c553 = c113 * c303;
            const double c554 = c111 * c279;
            const double c555 = c102 * c294;
            const double c556 =  - c98 * 2. * std::pow(c97, 2);
            const double c557 = c556 / c276 - ( 2. * c99 * c274 * c275)  / std::pow(c276, 2);
            const double c558 = 0.33333333333333333333 * ( c273 * c277 + c100 * -0.66666666666666666666 * ( c100 * -1.66666666666666666666 * std::pow(c16, -2.66666666666666666666) * c100 + c272 * c277)  + c277 * c273 + c96 * c557) ;
            const double c559 = c280 * c278;
            const double c560 = c558 / c103 - c559 / c282 - ( ( c101 * 2. * c283 + c559)  / c282 - ( 2. * c103 * c280 * c281)  / std::pow(c282, 2)) ;
            const double c561 = c104 * c278;
            const double c562 = c101 * c283;
            const double c563 = c288 * c287;
            const double c564 = c109 * c291;
            const double c565 = c295 + c295 + c295 + rhoa * 0.03109 * ( c554 + c555 + c279 * c111 + c22 * 0.20548 * c558 + c555 + c554 + c294 * c102 + c18 * ( ( (  - 0.03109 * ( 14.1189 * c560 + 6.1977 * c558 + 3.3662 * ( c561 + c562 + c278 * c104 + c19 * c558 + c562 + c561 + c283 * c101 + c17 * c560)  + 0.62517 * 0.66666666666666666666 * ( c285 * c277 + c100 * -0.33333333333333333333 * ( c100 * -1.33333333333333333333 * std::pow(c16, -2.33333333333333333333) * c100 + c284 * c277)  + c277 * c285 + c105 * c557) ) )  / c108 - c563 / c290 - ( ( c107 * 2. * ( std::pow(c106, 2) + c20 * c286)  + c563)  / c290 - ( 2. * c108 * c288 * c289)  / std::pow(c290, 2)) )  / c110 - c564 / c293 - ( ( 2. * c564)  / c293 - ( 2. * c110 * c109 * c292)  / std::pow(c293, 2)) ) ) ;
            const double c566 = c117 * c265;
            const double c567 = c90 * c301;
            const double c568 = std::pow(c25, -4);
            const double c569 = c182 * c383;
            const double c570 = c175 * c391;
            const double c571 = c153 * c314;
            const double c572 = c127 * c354;
            const double c573 = c126 * c312;
            const double c574 = c125 * c313;
            const double c575 = c124 * c308;
            const double c576 = c122 * c311;
            const double c577 = 2. * c120;
            const double c578 = 2. * c121 * c304;
            const double c579 = std::pow(c307, 2);
            const double c580 = ( c578 * c306)  / c579;
            const double c581 = (  - c577)  / c307 - c580;
            const double c582 = 2. * c123;
            const double c583 = ( c578 * c310)  / c579;
            const double c584 = c152 * c340;
            const double c585 = c144 * c353;
            const double c586 = c143 * c322;
            const double c587 = c132 * c339;
            const double c588 = c556 / c319 - ( 2. * c129 * c317 * c318)  / std::pow(c319, 2);
            const double c589 = 0.33333333333333333333 * ( c316 * c320 + c130 * -0.66666666666666666666 * ( c130 * -1.66666666666666666666 * std::pow(c52, -2.66666666666666666666) * c130 + c315 * c320)  + c320 * c316 + c128 * c588) ;
            const double c590 = c323 * c321;
            const double c591 = c589 / c133 - c590 / c325 - ( ( c131 * 2. * c326 + c590)  / c325 - ( 2. * c133 * c323 * c324)  / std::pow(c325, 2)) ;
            const double c592 = c134 * c321;
            const double c593 = c131 * c326;
            const double c594 = c592 + c593 + c321 * c134 + c55 * c589 + c593 + c592 + c326 * c131 + c53 * c591;
            const double c595 = 0.66666666666666666666 * ( c329 * c320 + c130 * -0.33333333333333333333 * ( c130 * -1.33333333333333333333 * std::pow(c52, -2.33333333333333333333) * c130 + c328 * c320)  + c320 * c329 + c136 * c588) ;
            const double c596 = c333 * c332;
            const double c597 = c141 * c336;
            const double c598 = c64 * ( c586 + c587 + c322 * c143 + c60 * 0.11125 * c589 + c587 + c586 + c339 * c132 + c54 * ( ( (  - 0.033774 * ( 10.357 * c591 + 3.6231 * c589 + 0.88026 * c594 + 0.49671 * c595) )  / c140 - c596 / c335 - ( ( c139 * 2. * ( std::pow(c138, 2) + c58 * c331)  + c596)  / c335 - ( 2. * c140 * c333 * c334)  / std::pow(c335, 2)) )  / c142 - c597 / c338 - ( ( 2. * c597)  / c338 - ( 2. * c142 * c141 * c337)  / std::pow(c338, 2)) ) ) ;
            const double c599 = c353 * c144;
            const double c600 = std::pow(c62, -1.66666666666666666666);
            const double c601 = 2. * c147;
            const double c602 = ( c578 * c346)  / c579;
            const double c603 = std::pow(c63, -1.66666666666666666666);
            const double c604 = 2. * c150;
            const double c605 = ( c578 * c351)  / c579;
            const double c606 = 0.5 * ( 1.33333333333333333333 * ( c344 * c347 + c148 * 0.33333333333333333333 * ( c148 * -0.66666666666666666666 * c600 * c148 + c343 * c347)  + c347 * c344 + c146 * ( (  - c601)  / c307 - c602) )  + 1.33333333333333333333 * ( c349 * c352 + c151 * 0.33333333333333333333 * ( c151 * -0.66666666666666666666 * c603 * c151 + c348 * c352)  + c352 * c349 + c149 * ( (  - c604)  / c307 - c605) ) ) ;
            const double c607 = c160 * c355;
            const double c608 = c154 * c364;
            const double c609 = c358 * c357;
            const double c610 = c158 * c361;
            const double c611 = 0.062182 * ( c607 + c608 + c355 * c160 + c71 * 0.2137 * c589 + c608 + c607 + c364 * c154 + c68 * ( ( (  - 0.062182 * ( 7.5957 * c591 + 3.5876 * c589 + 1.6382 * c594 + 0.49294 * c595) )  / c157 - c609 / c360 - ( ( c156 * 2. * ( std::pow(c155, 2) + c69 * c356)  + c609)  / c360 - ( 2. * c157 * c358 * c359)  / std::pow(c360, 2)) )  / c159 - c610 / c363 - ( ( 2. * c610)  / c363 - ( 2. * c159 * c158 * c362)  / std::pow(c363, 2)) ) ) ;
            const double c612 = c173 * c367;
            const double c613 = c163 * c381;
            const double c614 = c152 * c378;
            const double c615 = c171 * c353;
            const double c616 = c170 * c368;
            const double c617 = c164 * c377;
            const double c618 = c371 * c370;
            const double c619 = c168 * c374;
            const double c620 = c64 * ( c611 - 0.03109 * ( c616 + c617 + c368 * c170 + c77 * 0.20548 * c589 + c617 + c616 + c377 * c164 + c74 * ( ( (  - 0.03109 * ( 14.1189 * c591 + 6.1977 * c589 + 3.3662 * c594 + 0.62517 * c595) )  / c167 - c618 / c373 - ( ( c166 * 2. * ( std::pow(c165, 2) + c75 * c369)  + c618)  / c373 - ( 2. * c167 * c371 * c372)  / std::pow(c373, 2)) )  / c169 - c619 / c376 - ( ( 2. * c619)  / c376 - ( 2. * c169 * c168 * c375)  / std::pow(c376, 2)) ) ) ) ;
            const double c621 = c353 * c171;
            const double c622 = c178 * c389;
            const double c623 = c180 * c387;
            const double c624 = std::pow(c83, -4);
            const double c625 = 0.006 * c550;
            const double c626 = c182 * c411;
            const double c627 = c175 * c416;
            const double c628 = c153 * c397;
            const double c629 = c127 * c405;
            const double c630 = c126 * c395;
            const double c631 = c125 * c396;
            const double c632 = c124 * c393;
            const double c633 = c122 * c394;
            const double c634 = 2. * c304;
            const double c635 = c577 + c634;
            const double c636 = (  - c635)  / c307 - c580;
            const double c637 = c582 - c634;
            const double c638 = c144 * c404;
            const double c639 = c340 * c225 + c598;
            const double c640 = c638 + c584;
            const double c641 = -0.66666666666666666666 * c600 * c222;
            const double c642 = 1.9999999999999998 * c304;
            const double c643 = c601 + c642;
            const double c644 = -0.66666666666666666666 * c603 * c224;
            const double c645 = c604 - c642;
            const double c646 = 0.5 * ( 1.33333333333333333333 * ( c344 * c401 + c148 * 0.33333333333333333333 * ( c148 * c641 + c343 * c401)  + c347 * c399 + c146 * ( (  - c643)  / c307 - c602) )  + 1.33333333333333333333 * ( c349 * c403 + c151 * 0.33333333333333333333 * ( c151 * c644 + c348 * c403)  + c352 * c402 + c149 * ( (  - c645)  / c307 - c605) ) ) ;
            const double c647 = c173 * c407;
            const double c648 = c163 * c409;
            const double c649 = c171 * c404;
            const double c650 = c378 * c225 + c620;
            const double c651 = c649 + c614;
            const double c652 = c178 * c414;
            const double c653 = -3. * c624 * c232;
            const double c654 = c87 * c422;
            const double c655 = c93 * c89;
            const double c656 = c90 * c420;
            const double c657 = -3. * c551 * c236;
            const double c658 = c113 * c428;
            const double c659 = c117 * c89;
            const double c660 = c90 * c426;
            const double c661 = -3. * c568 * c240;
            const double c662 = c175 * c435;
            const double c663 = c178 * c433;
            const double c664 = c180 * c431;
            const double c665 = -3. * c624 * c245;
            const double c666 = 0.006 * c264;
            const double c667 = c175 * c440;
            const double c668 = c178 * c438;
            const double c669 = -3. * c624 * c258;
            const double c670 = ( -2. * c304)  / c307;
            const double c671 = c670 - ( c635 / c307 - ( c578 * c305)  / c579) ;
            const double c672 = c225 * c340;
            const double c673 = c144 * c494;
            const double c674 = c672 + c673 + c639;
            const double c675 = 0.33333333333333333333 * ( c222 * c641 + c343 * c491) ;
            const double c676 = ( -1.9999999999999998 * c304)  / c307;
            const double c677 = 0.33333333333333333333 * ( c224 * c644 + c348 * c493) ;
            const double c678 = 0.5 * ( 1.33333333333333333333 * ( c399 * c401 + c148 * c675 + c401 * c399 + c146 * ( c676 - ( c643 / c307 - ( c578 * c345)  / c579) ) )  + 1.33333333333333333333 * ( c402 * c403 + c151 * c677 + c403 * c402 + c149 * (  - ( c676 + c645 / c307 - ( c578 * c350)  / c579) ) ) ) ;
            const double c679 = 3. * ( c215 * c219 + c48 * c484) ;
            const double c680 = c225 * c378;
            const double c681 = c171 * c494;
            const double c682 = c680 + c681 + c650;
            const double c683 = -10.95738 * c503;
            const double c684 = -2. * ( c232 * c653 + c385 * c501) ;
            const double c685 = -10.95738 * c506;
            const double c686 = -2. * c232 * c665;
            const double c687 = -10.95738 * c523;
            const double c688 = -2. * ( c232 * c669 + c385 * c521) ;
            const double c689 = 1.32195 * c526;
            const double c690 = -2. * c236 * c657;
            const double c691 = -5.74206 * c529;
            const double c692 = -2. * c240 * c661;
            const double c693 = -10.95738 * c532;
            const double c694 = -2. * c245 * c665;
            const double c695 = -10.95738 * c535;
            const double c696 = -2. * c245 * c669;
            const double c697 = -10.95738 * c544;
            const double c698 = -2. * c258 * c669;
            const double c699 = c191 * c441;
            const double c700 = c183 * c450;
            const double c701 = c189 * c444;
            const double c702 = c186 * c448;
            const double c703 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666);
            const double c704 = std::pow(c11, -4);
            const double c705 = c213 * c475;
            const double c706 = c207 * c482;
            const double c707 = c205 * c458;
            const double c708 = c196 * c473;
            const double c709 = c556 / c455 - ( 2. * c193 * c453 * c454)  / std::pow(c455, 2);
            const double c710 = 0.33333333333333333333 * ( c452 * c456 + c194 * -0.66666666666666666666 * ( c194 * -1.66666666666666666666 * std::pow(c30, -2.66666666666666666666) * c194 + c451 * c456)  + c456 * c452 + c192 * c709) ;
            const double c711 = c459 * c457;
            const double c712 = c710 / c197 - c711 / c461 - ( ( c195 * 2. * c462 + c711)  / c461 - ( 2. * c197 * c459 * c460)  / std::pow(c461, 2)) ;
            const double c713 = c198 * c457;
            const double c714 = c195 * c462;
            const double c715 = c467 * c466;
            const double c716 = c203 * c470;
            const double c717 = c474 + c474 + c474 + rhob * 0.03109 * ( c707 + c708 + c458 * c205 + c36 * 0.20548 * c710 + c708 + c707 + c473 * c196 + c32 * ( ( (  - 0.03109 * ( 14.1189 * c712 + 6.1977 * c710 + 3.3662 * ( c713 + c714 + c457 * c198 + c33 * c710 + c714 + c713 + c462 * c195 + c31 * c712)  + 0.62517 * 0.66666666666666666666 * ( c464 * c456 + c194 * -0.33333333333333333333 * ( c194 * -1.33333333333333333333 * std::pow(c30, -2.33333333333333333333) * c194 + c463 * c456)  + c456 * c464 + c199 * c709) ) )  / c202 - c715 / c469 - ( ( c201 * 2. * ( std::pow(c200, 2) + c34 * c465)  + c715)  / c469 - ( 2. * c202 * c467 * c468)  / std::pow(c469, 2)) )  / c204 - c716 / c472 - ( ( 2. * c716)  / c472 - ( 2. * c204 * c203 * c471)  / std::pow(c472, 2)) ) ) ;
            const double c718 = c211 * c444;
            const double c719 = c186 * c480;
            const double c720 = std::pow(c39, -4);
            const double c721 = c235 * c499;
            const double c722 = c230 * c504;
            const double c723 = c226 * c489;
            const double c724 = c220 * c495;
            const double c725 = c219 * c487;
            const double c726 = c218 * c488;
            const double c727 = c217 * c484;
            const double c728 = c215 * c486;
            const double c729 = (  - 2. * c214)  / c307 - ( c578 * c483)  / c579;
            const double c730 = 0.5 * ( 1.33333333333333333333 * ( c399 * c491 + c222 * c675 + c491 * c399 + c146 * ( (  - 2. * c221)  / c307 - ( c578 * c490)  / c579) )  + 1.33333333333333333333 * ( c402 * c493 + c224 * c677 + c493 * c402 + c149 * ( (  - 2. * c223)  / c307 - ( c578 * c492)  / c579) ) ) ;
            const double c731 = c228 * c496;
            const double c732 = c227 * c497;
            const double c733 = c231 * c502;
            const double c734 = c233 * c500;
            const double c735 = 0.006 * c703;
            const double c736 = c230 * c507;
            const double c737 = c231 * c505;
            const double c738 = c183 * c513;
            const double c739 = c189 * c185;
            const double c740 = c186 * c511;
            const double c741 = -3. * c704 * c249;
            const double c742 = c207 * c519;
            const double c743 = c211 * c185;
            const double c744 = c186 * c517;
            const double c745 = -3. * c720 * c253;
            const double c746 = c230 * c524;
            const double c747 = c231 * c522;
            const double c748 = c233 * c520;
            const double c749 = 0.006 * c443;
            const double c750 = 1.32195 * c538;
            const double c751 = -2. * c249 * c741;
            const double c752 = -5.74206 * c541;
            const double c753 = -2. * c253 * c745;
            const double c754 = c2 * c525;
            const double c755 = c2 * c528;
            const double c756 = c244 * c531;
            const double c757 = c244 * c534;
            const double c758 = c9 * c537;
            const double c759 = c9 * c540;
            const double c760 = c257 * c543;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.930525736349100025 * ( c546 + c547 + c262 * c95 + c7 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666) + c547 + c546 + c271 * c87 + c1 * ( c263 * c270 + c94 * 1.32195 * c270 + c270 * c263 + c88 * 0.004 * ( c548 + c549 + c265 * c93 + c5 * c550 + c549 + c548 + c269 * c90 + c3 * (  - ( c267 * c268 + c92 * -2. * ( c92 * -3. * c551 * c92 + c266 * c268)  + c268 * c267 + c91 * 0.004 * c550) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c552 + c553 + c296 * c119 + c28 * c565 + c553 + c552 + c303 * c113 + c24 * ( c297 * c302 + c118 * -5.74206 * c302 + c302 * c297 + c114 * 0.2 * ( c566 + c567 + c265 * c117 + c26 * c550 + c567 + c566 + c301 * c90 + c3 * (  - ( c299 * c300 + c116 * -2. * ( c116 * -3. * c568 * c116 + c298 * c300)  + c300 * c299 + c115 * 0.2 * c550) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c569 + c570 + c383 * c182 + c86 * ( c382 + c382 + c382 + c43 * ( ( c571 + c572 + c314 * c153 + c65 * ( c573 + c574 + c312 * c126 + c49 * ( c575 + c576 + c308 * c124 + c45 * c581 + c576 + c575 + c311 * c122 + c44 * ( (  - c582)  / c307 - c583) )  + c574 + c573 + c313 * c125 + c46 * 2. * ( 2. * c122 * c308 + c308 * c122 + c47 * c581) )  + c572 + c571 + c354 * c127 + c50 * 0.033774 * ( c584 + c585 + c340 * c152 + c598 + c585 + c584 + c599 + c61 * c606) )  / c67 - c611 + ( c612 + c613 + c367 * c173 + c79 * 4. * ( c366 * c308 + c122 * 3. * ( c122 * c126 + c48 * c308)  + c308 * c366 + c162 * c581)  + c613 + c612 + c381 * c163 + c73 * ( c614 + c615 + c378 * c152 + c620 + c615 + c614 + c621 + c78 * c606) )  / c66)  + c565)  + c570 + c569 + c391 * c175 + c81 * ( c384 * c390 + c181 * -10.95738 * c390 + c390 * c384 + c176 * ( c622 + c623 + c389 * c178 + c82 * (  - ( c386 * c388 + c179 * -2. * ( c179 * -3. * c624 * c179 + c385 * c388)  + c388 * c386 + c177 * c625 / 2.) )  + c623 + c622 + c387 * c180 + c84 * c625)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = (rhoa >= eps ? (rhob >= eps ? c626 + c627 + c383 * c235 + c86 * ( c410 + c410 + c382 + c43 * ( ( c628 + c629 + c314 * c226 + c65 * ( c630 + c631 + c312 * c219 + c49 * ( c632 + c633 + c308 * c217 + c45 * c636 + c633 + c632 + c311 * c215 + c44 * ( (  - c637)  / c307 - c583) )  + c631 + c630 + c313 * c218 + c46 * 2. * ( 2. * c122 * c393 + c308 * c215 + c47 * c636) )  + c629 + c628 + c354 * c220 + c50 * 0.033774 * ( c584 + c638 + c639 + c640 + c599 + c61 * c646) )  / c67 - c611 + ( c647 + c648 + c367 * c228 + c79 * 4. * ( c366 * c393 + c122 * 3. * ( c122 * c219 + c48 * c393)  + c308 * c406 + c162 * c636)  + c648 + c647 + c381 * c227 + c73 * ( c614 + c649 + c650 + c651 + c621 + c78 * c646) )  / c66) )  + c627 + c626 + c391 * c230 + c81 * ( c384 * c415 + c181 * -10.95738 * c415 + c390 * c412 + c176 * ( c652 + c389 * c231 + c82 * (  - ( c179 * -2. * c179 * c653 + c388 * c413) )  + c652 + c387 * c233)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.930525736349100025 * ( c654 + c262 * c239 + c654 + c1 * ( c263 * c421 + c94 * 1.32195 * c421 + c270 * c417 + c88 * 0.004 * ( c655 + c656 + c265 * c237 + c5 * c264 + c656 + c655 + c269 * c2 + c3 * (  - ( c267 * c419 + c92 * -2. * ( c92 * c657 + c266 * c419)  + c268 * c418 + c91 * 0.004 * c264) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c658 + c296 * c243 + c658 + c24 * ( c297 * c427 + c118 * -5.74206 * c427 + c302 * c423 + c114 * 0.2 * ( c659 + c660 + c265 * c241 + c26 * c264 + c660 + c659 + c301 * c2 + c3 * (  - ( c299 * c425 + c116 * -2. * ( c116 * c661 + c298 * c425)  + c300 * c424 + c115 * 0.2 * c264) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c662 + c383 * c248 + c662 + c81 * ( c384 * c434 + c181 * -10.95738 * c434 + c390 * c429 + c176 * ( c663 + c664 + c389 * c244 + c82 * (  - ( c386 * c432 + c179 * -2. * ( c179 * c665 + c385 * c432)  + c388 * c430 + c177 * c666 / 2.) )  + c664 + c663 + c387 * c246 + c84 * c666)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = (rhoa >= eps ? (rhob >= eps ? c667 + c383 * c261 + c667 + c81 * ( c384 * c439 + c181 * -10.95738 * c439 + c390 * c436 + c176 * ( c668 + c389 * c257 + c82 * (  - ( c179 * -2. * c179 * c669 + c388 * c437) )  + c668 + c387 * c259)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = (rhoa >= eps ? (rhob >= eps ? c235 * c411 + c175 * c504 + c411 * c235 + c86 * ( c498 + c410 + c410 + c43 * ( ( c226 * c397 + c127 * c495 + c397 * c226 + c65 * ( c219 * c395 + c125 * c488 + c395 * c219 + c49 * ( c217 * c393 + c122 * c486 + c393 * c217 + c45 * c671 + c215 * c394 + c124 * c484 + c394 * c215 + c44 * (  - ( c670 + c637 / c307 - ( c578 * c309)  / c579) ) )  + c218 * c396 + c126 * c487 + c396 * c218 + c46 * 2. * ( c215 * c393 + c122 * c484 + c393 * c215 + c47 * c671) )  + c220 * c405 + c153 * c489 + c405 * c220 + c50 * 0.033774 * ( c674 + c640 + c404 * c144 + c61 * c678) )  / c67 - c611 + ( c228 * c407 + c163 * c497 + c407 * c228 + c79 * 4. * ( c406 * c393 + c122 * c679 + c393 * c406 + c162 * c671)  + c227 * c409 + c173 * c496 + c409 * c227 + c73 * ( c682 + c651 + c404 * c171 + c78 * c678) )  / c66) )  + c230 * c416 + c182 * c499 + c416 * c230 + c81 * ( c412 * c415 + c181 * c683 + c415 * c412 + c176 * ( c231 * c414 + c180 * c500 + c414 * c231 + c82 * (  - c179 * c684)  + c178 * c502)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = (rhoa >= eps ? (rhob >= eps ? c175 * c507 + c411 * c248 + c230 * c435 + c81 * ( c412 * c434 + c181 * c685 + c415 * c429 + c176 * ( c231 * c433 + c414 * c244 + c82 * (  - ( c413 * c432 + c179 * c686) )  + c233 * c431 + c178 * c505)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = (rhoa >= eps ? (rhob >= eps ? c175 * c524 + c411 * c261 + c230 * c440 + c81 * ( c412 * c439 + c181 * c687 + c415 * c436 + c176 * ( c231 * c438 + c180 * c520 + c414 * c257 + c82 * (  - c179 * c688)  + c178 * c522)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.930525736349100025 * ( c87 * c527 + c1 * ( c417 * c421 + c94 * c689 + c421 * c417 + c88 * 0.004 * ( c237 * c89 + c90 * c525 + c89 * c237 + c2 * c420 + c420 * c2 + c3 * (  - ( c418 * c419 + c92 * c690 + c419 * c418) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c113 * c530 + c24 * ( c423 * c427 + c118 * c691 + c427 * c423 + c114 * 0.2 * ( c241 * c89 + c90 * c528 + c89 * c241 + c2 * c426 + c426 * c2 + c3 * (  - ( c424 * c425 + c116 * c692 + c425 * c424) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c175 * c533 + c81 * ( c429 * c434 + c181 * c693 + c434 * c429 + c176 * ( c244 * c433 + c433 * c244 + c82 * (  - ( c430 * c432 + c179 * c694 + c432 * c430) )  + c246 * c431 + c178 * c531 + c431 * c246)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = (rhoa >= eps ? (rhob >= eps ? c175 * c536 + c81 * ( c429 * c439 + c181 * c695 + c434 * c436 + c176 * ( c244 * c438 + c433 * c257 + c82 * (  - ( c179 * c696 + c432 * c437) )  + c178 * c534 + c431 * c259)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = (rhoa >= eps ? (rhob >= eps ? c175 * c545 + c81 * ( c436 * c439 + c181 * c697 + c439 * c436 + c176 * ( c257 * c438 + c438 * c257 + c82 * (  - c179 * c698)  + c178 * c543)  / 2.)  : 0.) : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.930525736349100025 * ( c699 + c700 + c441 * c191 + c14 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666) + c700 + c699 + c450 * c183 + c8 * ( c442 * c449 + c190 * 1.32195 * c449 + c449 * c442 + c184 * 0.004 * ( c701 + c702 + c444 * c189 + c12 * c703 + c702 + c701 + c448 * c186 + c10 * (  - ( c446 * c447 + c188 * -2. * ( c188 * -3. * c704 * c188 + c445 * c447)  + c447 * c446 + c187 * 0.004 * c703) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c705 + c706 + c475 * c213 + c42 * c717 + c706 + c705 + c482 * c207 + c38 * ( c476 * c481 + c212 * -5.74206 * c481 + c481 * c476 + c208 * 0.2 * ( c718 + c719 + c444 * c211 + c40 * c703 + c719 + c718 + c480 * c186 + c10 * (  - ( c478 * c479 + c210 * -2. * ( c210 * -3. * c720 * c210 + c477 * c479)  + c479 * c478 + c209 * 0.2 * c703) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c721 + c722 + c499 * c235 + c86 * ( c498 + c498 + c498 + c43 * ( ( c723 + c724 + c489 * c226 + c65 * ( c725 + c726 + c487 * c219 + c49 * ( c727 + c728 + c484 * c217 + c45 * c729 + c728 + c727 + c486 * c215 + c44 * ( (  - 2. * c216)  / c307 - ( c578 * c485)  / c579) )  + c726 + c725 + c488 * c218 + c46 * 2. * ( 2. * c215 * c484 + c484 * c215 + c47 * c729) )  + c724 + c723 + c495 * c220 + c50 * 0.033774 * ( c674 + c673 + c672 + c494 * c144 + c61 * c730) )  / c67 - c611 + ( c731 + c732 + c496 * c228 + c79 * 4. * ( c406 * c484 + c215 * c679 + c484 * c406 + c162 * c729)  + c732 + c731 + c497 * c227 + c73 * ( c682 + c681 + c680 + c494 * c171 + c78 * c730) )  / c66)  + c717)  + c722 + c721 + c504 * c230 + c81 * ( c412 * c503 + c234 * c683 + c503 * c412 + c176 * ( c733 + c734 + c502 * c231 + c82 * (  - ( c413 * c501 + c232 * c684 + c501 * c413 + c177 * c735 / 2.) )  + c734 + c733 + c500 * c233 + c84 * c735)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = (rhoa >= eps ? (rhob >= eps ? c736 + c499 * c248 + c736 + c81 * ( c412 * c506 + c234 * c685 + c503 * c429 + c176 * ( c737 + c502 * c244 + c82 * (  - ( c232 * c686 + c501 * c430) )  + c737 + c500 * c246)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.930525736349100025 * ( c738 + c441 * c252 + c738 + c8 * ( c442 * c512 + c190 * 1.32195 * c512 + c449 * c508 + c184 * 0.004 * ( c739 + c740 + c444 * c250 + c12 * c443 + c740 + c739 + c448 * c9 + c10 * (  - ( c446 * c510 + c188 * -2. * ( c188 * c741 + c445 * c510)  + c447 * c509 + c187 * 0.004 * c443) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c742 + c475 * c256 + c742 + c38 * ( c476 * c518 + c212 * -5.74206 * c518 + c481 * c514 + c208 * 0.2 * ( c743 + c744 + c444 * c254 + c40 * c443 + c744 + c743 + c480 * c9 + c10 * (  - ( c478 * c516 + c210 * -2. * ( c210 * c745 + c477 * c516)  + c479 * c515 + c209 * 0.2 * c443) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c746 + c499 * c261 + c746 + c81 * ( c412 * c523 + c234 * c687 + c503 * c436 + c176 * ( c747 + c748 + c502 * c257 + c82 * (  - ( c413 * c521 + c232 * c688 + c501 * c437 + c177 * c749 / 2.) )  + c748 + c747 + c500 * c259 + c84 * c749)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = (rhoa >= eps ? (rhob >= eps ? c230 * c533 + c81 * ( c429 * c506 + c234 * c693 + c506 * c429 + c176 * ( c244 * c505 + c505 * c244 + c82 * (  - c232 * c694)  + c231 * c531)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = (rhoa >= eps ? (rhob >= eps ? c230 * c536 + c81 * ( c429 * c523 + c234 * c695 + c506 * c436 + c176 * ( c244 * c522 + c505 * c257 + c82 * (  - ( c430 * c521 + c232 * c696) )  + c246 * c520 + c231 * c534)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.930525736349100025 * ( c183 * c539 + c8 * ( c508 * c512 + c190 * c750 + c512 * c508 + c184 * 0.004 * ( c250 * c185 + c186 * c537 + c185 * c250 + c9 * c511 + c511 * c9 + c10 * (  - ( c509 * c510 + c188 * c751 + c510 * c509) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c207 * c542 + c38 * ( c514 * c518 + c212 * c752 + c518 * c514 + c208 * 0.2 * ( c254 * c185 + c186 * c540 + c185 * c254 + c9 * c517 + c517 * c9 + c10 * (  - ( c515 * c516 + c210 * c753 + c516 * c515) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c230 * c545 + c81 * ( c436 * c523 + c234 * c697 + c523 * c436 + c176 * ( c257 * c522 + c522 * c257 + c82 * (  - ( c437 * c521 + c232 * c698 + c521 * c437) )  + c259 * c520 + c231 * c543 + c520 * c259)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c417 * c526 + c238 * c689 + c526 * c417 + c88 * 0.004 * ( c754 + c754 + c525 * c2 + c3 * (  - c236 * c690) ) )  : 0.) + (rhoa >= eps ?  - c24 * ( c423 * c529 + c242 * c691 + c529 * c423 + c114 * 0.2 * ( c755 + c755 + c528 * c2 + c3 * (  - c240 * c692) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * ( c429 * c532 + c247 * c693 + c532 * c429 + c176 * ( c756 + c531 * c244 + c82 * (  - c245 * c694)  + c756)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = (rhoa >= eps ? (rhob >= eps ? c81 * ( c429 * c535 + c247 * c695 + c532 * c436 + c176 * ( c757 + c531 * c257 + c82 * (  - c245 * c696)  + c757)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = (rhoa >= eps ? (rhob >= eps ? c81 * ( c436 * c535 + c247 * c697 + c535 * c436 + c176 * ( c257 * c534 + c534 * c257 + c82 * (  - c245 * c698)  + c244 * c543)  / 2.)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.930525736349100025 * c8 * ( c508 * c538 + c251 * c750 + c538 * c508 + c184 * 0.004 * ( c758 + c758 + c537 * c9 + c10 * (  - c249 * c751) ) )  : 0.) + (rhob >= eps ?  - c38 * ( c514 * c541 + c255 * c752 + c541 * c514 + c208 * 0.2 * ( c759 + c759 + c540 * c9 + c10 * (  - c253 * c753) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * ( c436 * c544 + c260 * c697 + c544 * c436 + c176 * ( c760 + c543 * c257 + c82 * (  - c258 * c698)  + c760)  / 2.)  : 0.) : 0.);


            return result;
        }
    }
}

