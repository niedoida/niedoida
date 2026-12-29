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
        XCFunctionalData bmk_c_functional(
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

            const double c1 = 4. * Pi * rhoa;
            const double c2 = 3. / c1;
            const double c3 = std::pow(c2, 0.33333333333333333333);
            const double c4 = 0.20548 * c3 + 1.;
            const double c5 = std::sqrt(c3);
            const double c6 = 0.03109 * ( 14.1189 * c5 + 6.1977 * c3 + 3.3662 * c3 * c5 + 0.62517 * std::pow(c2, 0.66666666666666666666)) ;
            const double c7 = 1. / c6;
            const double c8 = std::log1p(c7);
            const double c9 = 0.03109 * c4 * c8;
            const double c10 = rhoa * c9;
            const double c11 = std::pow(rhoa, -2.66666666666666666666);
            const double c12 = gammaaa * c11;
            const double c13 = 0.2 * c12 + 1.;
            const double c14 = std::pow(c13, -1);
            const double c15 = 0.2 * c12 * c14;
            const double c16 = horner(c15, -2.19098, 23.8939, -44.3303, 22.5982);
            const double c17 = 4. * Pi * rhob;
            const double c18 = 3. / c17;
            const double c19 = std::pow(c18, 0.33333333333333333333);
            const double c20 = 0.20548 * c19 + 1.;
            const double c21 = std::sqrt(c19);
            const double c22 = 0.03109 * ( 14.1189 * c21 + 6.1977 * c19 + 3.3662 * c19 * c21 + 0.62517 * std::pow(c18, 0.66666666666666666666)) ;
            const double c23 = 1. / c22;
            const double c24 = std::log1p(c23);
            const double c25 = 0.03109 * c20 * c24;
            const double c26 = rhob * c25;
            const double c27 = std::pow(rhob, -2.66666666666666666666);
            const double c28 = gammabb * c27;
            const double c29 = 0.2 * c28 + 1.;
            const double c30 = std::pow(c29, -1);
            const double c31 = 0.2 * c28 * c30;
            const double c32 = horner(c31, -2.19098, 23.8939, -44.3303, 22.5982);
            const double c33 = rhoa + rhob;
            const double c34 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c35 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c36 = c34 * c35;
            const double c37 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c38 = std::pow(c37, 2);
            const double c39 = c38 + 1.;
            const double c40 = c36 * c39;
            const double c41 = 4. * Pi * c33;
            const double c42 = 3. / c41;
            const double c43 = std::pow(c42, 0.33333333333333333333);
            const double c44 = 0.11125 * c43 + 1.;
            const double c45 = std::sqrt(c43);
            const double c46 = c43 * c45;
            const double c47 = std::pow(c42, 0.66666666666666666666);
            const double c48 = 0.033774 * ( 10.357 * c45 + 3.6231 * c43 + 0.88026 * c46 + 0.49671 * c47) ;
            const double c49 = 1. / c48;
            const double c50 = std::log1p(c49);
            const double c51 = c44 * c50;
            const double c52 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c53 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c54 = 0.5 * ( std::pow(c52, 1.33333333333333333333) + std::pow(c53, 1.33333333333333333333) - 2.) ;
            const double c55 = 0.033774 * c51 * c54;
            const double c56 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c57 = 1.709921 * c56;
            const double c58 = 0.21370 * c43 + 1.;
            const double c59 = 0.062182 * ( 7.5957 * c45 + 3.5876 * c43 + 1.6382 * c46 + 0.49294 * c47) ;
            const double c60 = 1. / c59;
            const double c61 = std::log1p(c60);
            const double c62 = 0.062182 * c58 * c61;
            const double c63 = std::pow(c37, 4);
            const double c64 = 0.20548 * c43 + 1.;
            const double c65 = 0.03109 * ( 14.1189 * c45 + 6.1977 * c43 + 3.3662 * c46 + 0.62517 * c47) ;
            const double c66 = 1. / c65;
            const double c67 = std::log1p(c66);
            const double c68 = c62 - 0.03109 * c64 * c67;
            const double c69 = c68 * c54;
            const double c70 = ( c40 * c55)  / c57 - c62 + ( c63 * c69)  / c56;
            const double c71 = c33 * c70 + c10 + c26;
            const double c72 = 0.006 * ( c12 + c28) ;
            const double c73 = c72 / 2. + 1.;
            const double c74 = std::pow(c73, -1);
            const double c75 = ( c74 * c72)  / 2.;
            const double c76 = horner(c75, 1.22334, -3.4631, 10.0731, -11.1974);
            result.e = (rhoa >= eps ?  - c10 * c16 : 0.) + (rhob >= eps ?  - c26 * c32 : 0.) + (rhoa >= eps ? (rhob >= eps ? c71 * c76 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c77 = std::pow(c2, -0.66666666666666666666);
            const double c78 = 4. * Pi;
            const double c79 = -3. * c78;
            const double c80 = std::pow(c1, 2);
            const double c81 = c79 / c80;
            const double c82 = 0.33333333333333333333 * c77 * c81;
            const double c83 = 0.20548 * c82;
            const double c84 = 2. * c5;
            const double c85 = c82 / c84;
            const double c86 = std::pow(c2, -0.33333333333333333333);
            const double c87 = 0.03109 * ( 14.1189 * c85 + 6.1977 * c82 + 3.3662 * ( c5 * c82 + c3 * c85)  + 0.62517 * 0.66666666666666666666 * c86 * c81) ;
            const double c88 =  - c87;
            const double c89 = std::pow(c6, 2);
            const double c90 = c88 / c89;
            const double c91 = c7 + 1.;
            const double c92 = c90 / c91;
            const double c93 = 0.03109 * ( c8 * c83 + c4 * c92) ;
            const double c94 = c9 + rhoa * c93;
            const double c95 = horner(c15, 23.8939, -88.6606, 67.7946);
            const double c96 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c97 = gammaaa * c96;
            const double c98 = std::pow(c13, -2);
            const double c99 = 0.2 * c97;
            const double c100 =  - c98 * c99;
            const double c101 = 0.2 * ( c14 * c97 + c12 * c100) ;
            const double c102 = c95 * c101;
            const double c103 = 2. * rhob;
            const double c104 = std::pow(c33, 2);
            const double c105 = c103 / c104;
            const double c106 = -2. * rhob;
            const double c107 = c106 / c104;
            const double c108 = c35 * c105 + c34 * c107;
            const double c109 = 2. * c37 * c105;
            const double c110 = c39 * c108 + c36 * c109;
            const double c111 = std::pow(c42, -0.66666666666666666666);
            const double c112 = std::pow(c41, 2);
            const double c113 = c79 / c112;
            const double c114 = 0.33333333333333333333 * c111 * c113;
            const double c115 = 0.11125 * c114;
            const double c116 = 2. * c45;
            const double c117 = c114 / c116;
            const double c118 = c45 * c114 + c43 * c117;
            const double c119 = std::pow(c42, -0.33333333333333333333);
            const double c120 = 0.66666666666666666666 * c119 * c113;
            const double c121 = 0.033774 * ( 10.357 * c117 + 3.6231 * c114 + 0.88026 * c118 + 0.49671 * c120) ;
            const double c122 =  - c121;
            const double c123 = std::pow(c48, 2);
            const double c124 = c122 / c123;
            const double c125 = c49 + 1.;
            const double c126 = c124 / c125;
            const double c127 = c50 * c115 + c44 * c126;
            const double c128 = c54 * c127;
            const double c129 = std::pow(c52, 0.33333333333333333333);
            const double c130 = 1.9999999999999998 * rhob;
            const double c131 = c130 / c104;
            const double c132 = std::pow(c53, 0.33333333333333333333);
            const double c133 = -1.9999999999999998 * rhob;
            const double c134 = c133 / c104;
            const double c135 = 0.5 * ( 1.33333333333333333333 * c129 * c131 + 1.33333333333333333333 * c132 * c134) ;
            const double c136 = 0.033774 * ( c128 + c51 * c135) ;
            const double c137 = 0.2137 * c114;
            const double c138 = 0.062182 * ( 7.5957 * c117 + 3.5876 * c114 + 1.6382 * c118 + 0.49294 * c120) ;
            const double c139 =  - c138;
            const double c140 = std::pow(c59, 2);
            const double c141 = c139 / c140;
            const double c142 = c60 + 1.;
            const double c143 = c141 / c142;
            const double c144 = 0.062182 * ( c61 * c137 + c58 * c143) ;
            const double c145 = std::pow(c37, 3);
            const double c146 = 4. * c145 * c105;
            const double c147 = 0.20548 * c114;
            const double c148 = 0.03109 * ( 14.1189 * c117 + 6.1977 * c114 + 3.3662 * c118 + 0.62517 * c120) ;
            const double c149 =  - c148;
            const double c150 = std::pow(c65, 2);
            const double c151 = c149 / c150;
            const double c152 = c66 + 1.;
            const double c153 = c151 / c152;
            const double c154 = c144 - 0.03109 * ( c67 * c147 + c64 * c153) ;
            const double c155 = c54 * c154;
            const double c156 = c155 + c68 * c135;
            const double c157 = ( c55 * c110 + c40 * c136)  / c57 - c144 + ( c69 * c146 + c63 * c156)  / c56;
            const double c158 = c70 + c33 * c157 + c94;
            const double c159 = horner(c75, -3.4631, 20.1462, -33.5922);
            const double c160 = std::pow(c73, -2);
            const double c161 = 0.006 * c97;
            const double c162 = c161 / 2.;
            const double c163 =  - c160 * c162;
            const double c164 = ( c72 * c163 + c74 * c161)  / 2.;
            const double c165 = c159 * c164;
            const double c166 = std::pow(c18, -0.66666666666666666666);
            const double c167 = std::pow(c17, 2);
            const double c168 = c79 / c167;
            const double c169 = 0.33333333333333333333 * c166 * c168;
            const double c170 = 0.20548 * c169;
            const double c171 = 2. * c21;
            const double c172 = c169 / c171;
            const double c173 = std::pow(c18, -0.33333333333333333333);
            const double c174 = 0.03109 * ( 14.1189 * c172 + 6.1977 * c169 + 3.3662 * ( c21 * c169 + c19 * c172)  + 0.62517 * 0.66666666666666666666 * c173 * c168) ;
            const double c175 =  - c174;
            const double c176 = std::pow(c22, 2);
            const double c177 = c175 / c176;
            const double c178 = c23 + 1.;
            const double c179 = c177 / c178;
            const double c180 = 0.03109 * ( c24 * c170 + c20 * c179) ;
            const double c181 = c25 + rhob * c180;
            const double c182 = horner(c31, 23.8939, -88.6606, 67.7946);
            const double c183 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c184 = gammabb * c183;
            const double c185 = std::pow(c29, -2);
            const double c186 = 0.2 * c184;
            const double c187 =  - c185 * c186;
            const double c188 = 0.2 * ( c30 * c184 + c28 * c187) ;
            const double c189 = c182 * c188;
            const double c190 = -2. * rhoa;
            const double c191 = c190 / c104;
            const double c192 = 2. * rhoa;
            const double c193 = c192 / c104;
            const double c194 = c35 * c191 + c34 * c193;
            const double c195 = 2. * c37 * c191;
            const double c196 = c39 * c194 + c36 * c195;
            const double c197 = -1.9999999999999998 * rhoa;
            const double c198 = c197 / c104;
            const double c199 = 1.9999999999999998 * rhoa;
            const double c200 = c199 / c104;
            const double c201 = 0.5 * ( 1.33333333333333333333 * c129 * c198 + 1.33333333333333333333 * c132 * c200) ;
            const double c202 = 0.033774 * ( c128 + c51 * c201) ;
            const double c203 = 4. * c145 * c191;
            const double c204 = c155 + c68 * c201;
            const double c205 = ( c55 * c196 + c40 * c202)  / c57 - c144 + ( c69 * c203 + c63 * c204)  / c56;
            const double c206 = c70 + c33 * c205 + c181;
            const double c207 = 0.006 * c184;
            const double c208 = c207 / 2.;
            const double c209 =  - c160 * c208;
            const double c210 = ( c72 * c209 + c74 * c207)  / 2.;
            const double c211 = c159 * c210;
            const double c212 = 0.2 * c11;
            const double c213 =  - c98 * c212;
            const double c214 = 0.2 * ( c14 * c11 + c12 * c213) ;
            const double c215 = c95 * c214;
            const double c216 = 0.006 * c11;
            const double c217 = c216 / 2.;
            const double c218 =  - c160 * c217;
            const double c219 = ( c72 * c218 + c74 * c216)  / 2.;
            const double c220 = c159 * c219;
            const double c221 = 0.2 * c27;
            const double c222 =  - c185 * c221;
            const double c223 = 0.2 * ( c30 * c27 + c28 * c222) ;
            const double c224 = c182 * c223;
            const double c225 = 0.006 * c27;
            const double c226 = c225 / 2.;
            const double c227 =  - c160 * c226;
            const double c228 = ( c72 * c227 + c74 * c225)  / 2.;
            const double c229 = c159 * c228;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c16 * c94 + c10 * c102)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c76 * c158 + c71 * c165 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c32 * c181 + c26 * c189)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c76 * c206 + c71 * c211 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - c10 * c215 : 0.) + (rhoa >= eps ? (rhob >= eps ? c71 * c220 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - c26 * c224 : 0.) + (rhoa >= eps ? (rhob >= eps ? c71 * c229 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c230 = std::pow(c2, -1.66666666666666666666);
            const double c231 = -0.66666666666666666666 * c230 * c81;
            const double c232 = 2. * c1 * c78;
            const double c233 =  - c232 * c79;
            const double c234 = std::pow(c80, 2);
            const double c235 = c233 / c234;
            const double c236 = 0.33333333333333333333 * ( c81 * c231 + c77 * c235) ;
            const double c237 = 0.20548 * c236;
            const double c238 = 2. * c85;
            const double c239 = c238 * c82;
            const double c240 = std::pow(c84, 2);
            const double c241 = c236 / c84 - c239 / c240;
            const double c242 = std::pow(c2, -1.33333333333333333333);
            const double c243 = -0.33333333333333333333 * c242 * c81;
            const double c244 = 0.03109 * ( 14.1189 * c241 + 6.1977 * c236 + 3.3662 * ( c82 * c85 + c5 * c236 + c85 * c82 + c3 * c241)  + 0.62517 * 0.66666666666666666666 * ( c81 * c243 + c86 * c235) ) ;
            const double c245 =  - c244;
            const double c246 = 2. * c6 * c87;
            const double c247 = c246 * c88;
            const double c248 = std::pow(c89, 2);
            const double c249 = c245 / c89 - c247 / c248;
            const double c250 = std::pow(c90, 2);
            const double c251 = std::pow(c91, 2);
            const double c252 = c249 / c91 - c250 / c251;
            const double c253 = 0.03109 * ( c83 * c92 + c8 * c237 + c92 * c83 + c4 * c252) ;
            const double c254 = c93 + c93 + rhoa * c253;
            const double c255 = horner(c15, -88.6606, 135.5892);
            const double c256 = c255 * c101;
            const double c257 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c258 = gammaaa * c257;
            const double c259 = std::pow(c13, -3);
            const double c260 = -2. * c259 * c99;
            const double c261 = 0.2 * c258;
            const double c262 =  - ( c99 * c260 + c98 * c261) ;
            const double c263 = 0.2 * ( c97 * c100 + c14 * c258 + c100 * c97 + c12 * c262) ;
            const double c264 = c101 * c256 + c95 * c263;
            const double c265 = 2. * c33;
            const double c266 = c265 * c103;
            const double c267 =  - c266;
            const double c268 = std::pow(c104, 2);
            const double c269 = c267 / c268;
            const double c270 = c265 * c106;
            const double c271 =  - c270;
            const double c272 = c271 / c268;
            const double c273 = c105 * c107 + c35 * c269 + c107 * c105 + c34 * c272;
            const double c274 = 2. * ( std::pow(c105, 2) + c37 * c269) ;
            const double c275 = c108 * c109 + c39 * c273 + c109 * c108 + c36 * c274;
            const double c276 = std::pow(c42, -1.66666666666666666666);
            const double c277 = -0.66666666666666666666 * c276 * c113;
            const double c278 = 2. * c41 * c78;
            const double c279 =  - c278 * c79;
            const double c280 = std::pow(c112, 2);
            const double c281 = c279 / c280;
            const double c282 = 0.33333333333333333333 * ( c113 * c277 + c111 * c281) ;
            const double c283 = 0.11125 * c282;
            const double c284 = 2. * c117;
            const double c285 = c284 * c114;
            const double c286 = std::pow(c116, 2);
            const double c287 = c282 / c116 - c285 / c286;
            const double c288 = c114 * c117 + c45 * c282 + c117 * c114 + c43 * c287;
            const double c289 = std::pow(c42, -1.33333333333333333333);
            const double c290 = -0.33333333333333333333 * c289 * c113;
            const double c291 = 0.66666666666666666666 * ( c113 * c290 + c119 * c281) ;
            const double c292 = 0.033774 * ( 10.357 * c287 + 3.6231 * c282 + 0.88026 * c288 + 0.49671 * c291) ;
            const double c293 =  - c292;
            const double c294 = 2. * c48 * c121;
            const double c295 = c294 * c122;
            const double c296 = std::pow(c123, 2);
            const double c297 = c293 / c123 - c295 / c296;
            const double c298 = std::pow(c124, 2);
            const double c299 = std::pow(c125, 2);
            const double c300 = c297 / c125 - c298 / c299;
            const double c301 = c115 * c126 + c50 * c283 + c126 * c115 + c44 * c300;
            const double c302 = c54 * c301;
            const double c303 = c135 * c127;
            const double c304 = std::pow(c52, -0.66666666666666666666);
            const double c305 = 0.33333333333333333333 * c304 * c131;
            const double c306 = c265 * c130;
            const double c307 =  - c306;
            const double c308 = c307 / c268;
            const double c309 = std::pow(c53, -0.66666666666666666666);
            const double c310 = 0.33333333333333333333 * c309 * c134;
            const double c311 = c265 * c133;
            const double c312 =  - c311;
            const double c313 = c312 / c268;
            const double c314 = 0.5 * ( 1.33333333333333333333 * ( c131 * c305 + c129 * c308)  + 1.33333333333333333333 * ( c134 * c310 + c132 * c313) ) ;
            const double c315 = 0.033774 * ( c127 * c135 + c302 + c303 + c51 * c314) ;
            const double c316 = 0.2137 * c282;
            const double c317 = 0.062182 * ( 7.5957 * c287 + 3.5876 * c282 + 1.6382 * c288 + 0.49294 * c291) ;
            const double c318 =  - c317;
            const double c319 = 2. * c59 * c138;
            const double c320 = c319 * c139;
            const double c321 = std::pow(c140, 2);
            const double c322 = c318 / c140 - c320 / c321;
            const double c323 = std::pow(c141, 2);
            const double c324 = std::pow(c142, 2);
            const double c325 = c322 / c142 - c323 / c324;
            const double c326 = 0.062182 * ( c137 * c143 + c61 * c316 + c143 * c137 + c58 * c325) ;
            const double c327 = 3. * c38 * c105;
            const double c328 = 4. * ( c105 * c327 + c145 * c269) ;
            const double c329 = 0.20548 * c282;
            const double c330 = 0.03109 * ( 14.1189 * c287 + 6.1977 * c282 + 3.3662 * c288 + 0.62517 * c291) ;
            const double c331 =  - c330;
            const double c332 = 2. * c65 * c148;
            const double c333 = c332 * c149;
            const double c334 = std::pow(c150, 2);
            const double c335 = c331 / c150 - c333 / c334;
            const double c336 = std::pow(c151, 2);
            const double c337 = std::pow(c152, 2);
            const double c338 = c335 / c152 - c336 / c337;
            const double c339 = c326 - 0.03109 * ( c147 * c153 + c67 * c329 + c153 * c147 + c64 * c338) ;
            const double c340 = c54 * c339;
            const double c341 = c135 * c154;
            const double c342 = c154 * c135 + c340 + c341 + c68 * c314;
            const double c343 = ( c110 * c136 + c55 * c275 + c136 * c110 + c40 * c315)  / c57 - c326 + ( c146 * c156 + c69 * c328 + c156 * c146 + c63 * c342)  / c56;
            const double c344 = c157 + c157 + c33 * c343 + c254;
            const double c345 = horner(c75, 20.1462, -67.1844);
            const double c346 = c345 * c164;
            const double c347 = std::pow(c73, -3);
            const double c348 = -2. * c347 * c162;
            const double c349 = 0.006 * c258;
            const double c350 = c349 / 2.;
            const double c351 =  - ( c162 * c348 + c160 * c350) ;
            const double c352 = ( c163 * c161 + c72 * c351 + c161 * c163 + c74 * c349)  / 2.;
            const double c353 = c164 * c346 + c159 * c352;
            const double c354 = 2. / c104;
            const double c355 = c354 - c266 / c268;
            const double c356 =  - ( c354 + c270 / c268) ;
            const double c357 = c105 * c193 + c35 * c355 + c107 * c191 + c34 * c356;
            const double c358 = 2. * ( c105 * c191 + c37 * c355) ;
            const double c359 = c108 * c195 + c39 * c357 + c109 * c194 + c36 * c358;
            const double c360 = c127 * c201 + c302;
            const double c361 = 0.33333333333333333333 * c304 * c198;
            const double c362 = 1.9999999999999998 / c104;
            const double c363 = c362 - c306 / c268;
            const double c364 = 0.33333333333333333333 * c309 * c200;
            const double c365 =  - ( c362 + c311 / c268) ;
            const double c366 = 0.5 * ( 1.33333333333333333333 * ( c131 * c361 + c129 * c363)  + 1.33333333333333333333 * ( c134 * c364 + c132 * c365) ) ;
            const double c367 = 0.033774 * ( c360 + c303 + c51 * c366) ;
            const double c368 = 3. * c38 * c191;
            const double c369 = 4. * ( c105 * c368 + c145 * c355) ;
            const double c370 = c154 * c201 + c340;
            const double c371 = c370 + c341 + c68 * c366;
            const double c372 = ( c110 * c202 + c55 * c359 + c136 * c196 + c40 * c367)  / c57 - c326 + ( c146 * c204 + c69 * c369 + c156 * c203 + c63 * c371)  / c56;
            const double c373 = c205 + c157 + c33 * c372;
            const double c374 = c345 * c210;
            const double c375 = -2. * c347 * c208;
            const double c376 =  - c162 * c375;
            const double c377 = ( c163 * c207 + c72 * c376 + c161 * c209)  / 2.;
            const double c378 = c164 * c374 + c159 * c377;
            const double c379 = c255 * c214;
            const double c380 = -2. * c259 * c212;
            const double c381 = 0.2 * c96;
            const double c382 =  - ( c99 * c380 + c98 * c381) ;
            const double c383 = 0.2 * ( c97 * c213 + c14 * c96 + c100 * c11 + c12 * c382) ;
            const double c384 = c101 * c379 + c95 * c383;
            const double c385 = c345 * c219;
            const double c386 = -2. * c347 * c217;
            const double c387 = 0.006 * c96;
            const double c388 = c387 / 2.;
            const double c389 =  - ( c162 * c386 + c160 * c388) ;
            const double c390 = ( c163 * c216 + c72 * c389 + c161 * c218 + c74 * c387)  / 2.;
            const double c391 = c164 * c385 + c159 * c390;
            const double c392 = c345 * c228;
            const double c393 = -2. * c347 * c226;
            const double c394 =  - c162 * c393;
            const double c395 = ( c163 * c225 + c72 * c394 + c161 * c227)  / 2.;
            const double c396 = c164 * c392 + c159 * c395;
            const double c397 = std::pow(c18, -1.66666666666666666666);
            const double c398 = -0.66666666666666666666 * c397 * c168;
            const double c399 = 2. * c17 * c78;
            const double c400 =  - c399 * c79;
            const double c401 = std::pow(c167, 2);
            const double c402 = c400 / c401;
            const double c403 = 0.33333333333333333333 * ( c168 * c398 + c166 * c402) ;
            const double c404 = 0.20548 * c403;
            const double c405 = 2. * c172;
            const double c406 = c405 * c169;
            const double c407 = std::pow(c171, 2);
            const double c408 = c403 / c171 - c406 / c407;
            const double c409 = std::pow(c18, -1.33333333333333333333);
            const double c410 = -0.33333333333333333333 * c409 * c168;
            const double c411 = 0.03109 * ( 14.1189 * c408 + 6.1977 * c403 + 3.3662 * ( c169 * c172 + c21 * c403 + c172 * c169 + c19 * c408)  + 0.62517 * 0.66666666666666666666 * ( c168 * c410 + c173 * c402) ) ;
            const double c412 =  - c411;
            const double c413 = 2. * c22 * c174;
            const double c414 = c413 * c175;
            const double c415 = std::pow(c176, 2);
            const double c416 = c412 / c176 - c414 / c415;
            const double c417 = std::pow(c177, 2);
            const double c418 = std::pow(c178, 2);
            const double c419 = c416 / c178 - c417 / c418;
            const double c420 = 0.03109 * ( c170 * c179 + c24 * c404 + c179 * c170 + c20 * c419) ;
            const double c421 = c180 + c180 + rhob * c420;
            const double c422 = horner(c31, -88.6606, 135.5892);
            const double c423 = c422 * c188;
            const double c424 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c425 = gammabb * c424;
            const double c426 = std::pow(c29, -3);
            const double c427 = -2. * c426 * c186;
            const double c428 = 0.2 * c425;
            const double c429 =  - ( c186 * c427 + c185 * c428) ;
            const double c430 = 0.2 * ( c184 * c187 + c30 * c425 + c187 * c184 + c28 * c429) ;
            const double c431 = c188 * c423 + c182 * c430;
            const double c432 =  - c265 * c190;
            const double c433 = c432 / c268;
            const double c434 =  - c265 * c192;
            const double c435 = c434 / c268;
            const double c436 = c191 * c193 + c35 * c433 + c193 * c191 + c34 * c435;
            const double c437 = 2. * ( std::pow(c191, 2) + c37 * c433) ;
            const double c438 = c194 * c195 + c39 * c436 + c195 * c194 + c36 * c437;
            const double c439 =  - c265 * c197;
            const double c440 = c439 / c268;
            const double c441 =  - c265 * c199;
            const double c442 = c441 / c268;
            const double c443 = 0.5 * ( 1.33333333333333333333 * ( c198 * c361 + c129 * c440)  + 1.33333333333333333333 * ( c200 * c364 + c132 * c442) ) ;
            const double c444 = 0.033774 * ( c360 + c201 * c127 + c51 * c443) ;
            const double c445 = 4. * ( c191 * c368 + c145 * c433) ;
            const double c446 = c370 + c201 * c154 + c68 * c443;
            const double c447 = ( c196 * c202 + c55 * c438 + c202 * c196 + c40 * c444)  / c57 - c326 + ( c203 * c204 + c69 * c445 + c204 * c203 + c63 * c446)  / c56;
            const double c448 = c205 + c205 + c33 * c447 + c421;
            const double c449 = 0.006 * c425;
            const double c450 = c449 / 2.;
            const double c451 =  - ( c208 * c375 + c160 * c450) ;
            const double c452 = ( c209 * c207 + c72 * c451 + c207 * c209 + c74 * c449)  / 2.;
            const double c453 = c210 * c374 + c159 * c452;
            const double c454 =  - c208 * c386;
            const double c455 = ( c209 * c216 + c72 * c454 + c207 * c218)  / 2.;
            const double c456 = c210 * c385 + c159 * c455;
            const double c457 = c422 * c223;
            const double c458 = -2. * c426 * c221;
            const double c459 = 0.2 * c183;
            const double c460 =  - ( c186 * c458 + c185 * c459) ;
            const double c461 = 0.2 * ( c184 * c222 + c30 * c183 + c187 * c27 + c28 * c460) ;
            const double c462 = c188 * c457 + c182 * c461;
            const double c463 = 0.006 * c183;
            const double c464 = c463 / 2.;
            const double c465 =  - ( c208 * c393 + c160 * c464) ;
            const double c466 = ( c209 * c225 + c72 * c465 + c207 * c227 + c74 * c463)  / 2.;
            const double c467 = c210 * c392 + c159 * c466;
            const double c468 =  - c212 * c380;
            const double c469 = 0.2 * ( c11 * c213 + c213 * c11 + c12 * c468) ;
            const double c470 = c214 * c379 + c95 * c469;
            const double c471 =  - c217 * c386;
            const double c472 = ( c218 * c216 + c72 * c471 + c216 * c218)  / 2.;
            const double c473 = c219 * c385 + c159 * c472;
            const double c474 =  - c217 * c393;
            const double c475 = ( c218 * c225 + c72 * c474 + c216 * c227)  / 2.;
            const double c476 = c219 * c392 + c159 * c475;
            const double c477 =  - c221 * c458;
            const double c478 = 0.2 * ( c27 * c222 + c222 * c27 + c28 * c477) ;
            const double c479 = c223 * c457 + c182 * c478;
            const double c480 =  - c226 * c393;
            const double c481 = ( c227 * c225 + c72 * c480 + c225 * c227)  / 2.;
            const double c482 = c228 * c392 + c159 * c481;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c94 * c102 + c16 * c254 + c102 * c94 + c10 * c264)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c158 * c165 + c76 * c344 + c165 * c158 + c71 * c353 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c158 * c211 + c76 * c373 + c165 * c206 + c71 * c378 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c94 * c215 + c10 * c384)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c158 * c220 + c71 * c391 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c158 * c229 + c71 * c396 : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c181 * c189 + c32 * c421 + c189 * c181 + c26 * c431)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c206 * c211 + c76 * c448 + c211 * c206 + c71 * c453 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c206 * c220 + c71 * c456 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c181 * c224 + c26 * c462)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c206 * c229 + c71 * c467 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - c10 * c470 : 0.) + (rhoa >= eps ? (rhob >= eps ? c71 * c473 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c71 * c476 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - c26 * c479 : 0.) + (rhoa >= eps ? (rhob >= eps ? c71 * c482 : 0.) : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c483 = c102 * c254;
            const double c484 = c94 * c264;
            const double c485 = c92 * c237;
            const double c486 = c83 * c252;
            const double c487 =  - c79 * 2. * std::pow(c78, 2);
            const double c488 = c487 / c234 - ( 2. * c80 * c232 * c233)  / std::pow(c234, 2);
            const double c489 = 0.33333333333333333333 * ( c231 * c235 + c81 * -0.66666666666666666666 * ( c81 * -1.66666666666666666666 * std::pow(c2, -2.66666666666666666666) * c81 + c230 * c235)  + c235 * c231 + c77 * c488) ;
            const double c490 = c238 * c236;
            const double c491 = c489 / c84 - c490 / c240 - ( ( c82 * 2. * c241 + c490)  / c240 - ( 2. * c84 * c238 * c239)  / std::pow(c240, 2)) ;
            const double c492 = c85 * c236;
            const double c493 = c82 * c241;
            const double c494 = c246 * c245;
            const double c495 = c90 * c249;
            const double c496 = c253 + c253 + c253 + rhoa * 0.03109 * ( c485 + c486 + c237 * c92 + c8 * 0.20548 * c489 + c486 + c485 + c252 * c83 + c4 * ( ( (  - 0.03109 * ( 14.1189 * c491 + 6.1977 * c489 + 3.3662 * ( c492 + c493 + c236 * c85 + c5 * c489 + c493 + c492 + c241 * c82 + c3 * c491)  + 0.62517 * 0.66666666666666666666 * ( c243 * c235 + c81 * -0.33333333333333333333 * ( c81 * -1.33333333333333333333 * std::pow(c2, -2.33333333333333333333) * c81 + c242 * c235)  + c235 * c243 + c86 * c488) ) )  / c89 - c494 / c248 - ( ( c88 * 2. * ( std::pow(c87, 2) + c6 * c244)  + c494)  / c248 - ( 2. * c89 * c246 * c247)  / std::pow(c248, 2)) )  / c91 - c495 / c251 - ( ( 2. * c495)  / c251 - ( 2. * c91 * c90 * c250)  / std::pow(c251, 2)) ) ) ;
            const double c497 = c100 * c258;
            const double c498 = c97 * c262;
            const double c499 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666);
            const double c500 = std::pow(c13, -4);
            const double c501 = c165 * c344;
            const double c502 = c158 * c353;
            const double c503 = c136 * c275;
            const double c504 = c110 * c315;
            const double c505 = c109 * c273;
            const double c506 = c108 * c274;
            const double c507 = c107 * c269;
            const double c508 = c105 * c272;
            const double c509 = 2. * c103;
            const double c510 = 2. * c104 * c265;
            const double c511 = std::pow(c268, 2);
            const double c512 = ( c510 * c267)  / c511;
            const double c513 = (  - c509)  / c268 - c512;
            const double c514 = 2. * c106;
            const double c515 = ( c510 * c271)  / c511;
            const double c516 = c135 * c301;
            const double c517 = c127 * c314;
            const double c518 = c126 * c283;
            const double c519 = c115 * c300;
            const double c520 = c487 / c280 - ( 2. * c112 * c278 * c279)  / std::pow(c280, 2);
            const double c521 = 0.33333333333333333333 * ( c277 * c281 + c113 * -0.66666666666666666666 * ( c113 * -1.66666666666666666666 * std::pow(c42, -2.66666666666666666666) * c113 + c276 * c281)  + c281 * c277 + c111 * c520) ;
            const double c522 = c284 * c282;
            const double c523 = c521 / c116 - c522 / c286 - ( ( c114 * 2. * c287 + c522)  / c286 - ( 2. * c116 * c284 * c285)  / std::pow(c286, 2)) ;
            const double c524 = c117 * c282;
            const double c525 = c114 * c287;
            const double c526 = c524 + c525 + c282 * c117 + c45 * c521 + c525 + c524 + c287 * c114 + c43 * c523;
            const double c527 = 0.66666666666666666666 * ( c290 * c281 + c113 * -0.33333333333333333333 * ( c113 * -1.33333333333333333333 * std::pow(c42, -2.33333333333333333333) * c113 + c289 * c281)  + c281 * c290 + c119 * c520) ;
            const double c528 = c294 * c293;
            const double c529 = c124 * c297;
            const double c530 = c54 * ( c518 + c519 + c283 * c126 + c50 * 0.11125 * c521 + c519 + c518 + c300 * c115 + c44 * ( ( (  - 0.033774 * ( 10.357 * c523 + 3.6231 * c521 + 0.88026 * c526 + 0.49671 * c527) )  / c123 - c528 / c296 - ( ( c122 * 2. * ( std::pow(c121, 2) + c48 * c292)  + c528)  / c296 - ( 2. * c123 * c294 * c295)  / std::pow(c296, 2)) )  / c125 - c529 / c299 - ( ( 2. * c529)  / c299 - ( 2. * c125 * c124 * c298)  / std::pow(c299, 2)) ) ) ;
            const double c531 = c314 * c127;
            const double c532 = std::pow(c52, -1.66666666666666666666);
            const double c533 = 2. * c130;
            const double c534 = ( c510 * c307)  / c511;
            const double c535 = std::pow(c53, -1.66666666666666666666);
            const double c536 = 2. * c133;
            const double c537 = ( c510 * c312)  / c511;
            const double c538 = 0.5 * ( 1.33333333333333333333 * ( c305 * c308 + c131 * 0.33333333333333333333 * ( c131 * -0.66666666666666666666 * c532 * c131 + c304 * c308)  + c308 * c305 + c129 * ( (  - c533)  / c268 - c534) )  + 1.33333333333333333333 * ( c310 * c313 + c134 * 0.33333333333333333333 * ( c134 * -0.66666666666666666666 * c535 * c134 + c309 * c313)  + c313 * c310 + c132 * ( (  - c536)  / c268 - c537) ) ) ;
            const double c539 = c143 * c316;
            const double c540 = c137 * c325;
            const double c541 = c319 * c318;
            const double c542 = c141 * c322;
            const double c543 = 0.062182 * ( c539 + c540 + c316 * c143 + c61 * 0.2137 * c521 + c540 + c539 + c325 * c137 + c58 * ( ( (  - 0.062182 * ( 7.5957 * c523 + 3.5876 * c521 + 1.6382 * c526 + 0.49294 * c527) )  / c140 - c541 / c321 - ( ( c139 * 2. * ( std::pow(c138, 2) + c59 * c317)  + c541)  / c321 - ( 2. * c140 * c319 * c320)  / std::pow(c321, 2)) )  / c142 - c542 / c324 - ( ( 2. * c542)  / c324 - ( 2. * c142 * c141 * c323)  / std::pow(c324, 2)) ) ) ;
            const double c544 = c156 * c328;
            const double c545 = c146 * c342;
            const double c546 = c135 * c339;
            const double c547 = c154 * c314;
            const double c548 = c153 * c329;
            const double c549 = c147 * c338;
            const double c550 = c332 * c331;
            const double c551 = c151 * c335;
            const double c552 = c54 * ( c543 - 0.03109 * ( c548 + c549 + c329 * c153 + c67 * 0.20548 * c521 + c549 + c548 + c338 * c147 + c64 * ( ( (  - 0.03109 * ( 14.1189 * c523 + 6.1977 * c521 + 3.3662 * c526 + 0.62517 * c527) )  / c150 - c550 / c334 - ( ( c149 * 2. * ( std::pow(c148, 2) + c65 * c330)  + c550)  / c334 - ( 2. * c150 * c332 * c333)  / std::pow(c334, 2)) )  / c152 - c551 / c337 - ( ( 2. * c551)  / c337 - ( 2. * c152 * c151 * c336)  / std::pow(c337, 2)) ) ) ) ;
            const double c553 = c314 * c154;
            const double c554 = c161 * c351;
            const double c555 = c163 * c349;
            const double c556 = std::pow(c73, -4);
            const double c557 = 0.006 * c499;
            const double c558 = c165 * c373;
            const double c559 = c158 * c378;
            const double c560 = c136 * c359;
            const double c561 = c110 * c367;
            const double c562 = c109 * c357;
            const double c563 = c108 * c358;
            const double c564 = c107 * c355;
            const double c565 = c105 * c356;
            const double c566 = 2. * c265;
            const double c567 = c509 + c566;
            const double c568 = (  - c567)  / c268 - c512;
            const double c569 = c514 - c566;
            const double c570 = c127 * c366;
            const double c571 = c301 * c201 + c530;
            const double c572 = c570 + c516;
            const double c573 = -0.66666666666666666666 * c532 * c198;
            const double c574 = 1.9999999999999998 * c265;
            const double c575 = c533 + c574;
            const double c576 = -0.66666666666666666666 * c535 * c200;
            const double c577 = c536 - c574;
            const double c578 = 0.5 * ( 1.33333333333333333333 * ( c305 * c363 + c131 * 0.33333333333333333333 * ( c131 * c573 + c304 * c363)  + c308 * c361 + c129 * ( (  - c575)  / c268 - c534) )  + 1.33333333333333333333 * ( c310 * c365 + c134 * 0.33333333333333333333 * ( c134 * c576 + c309 * c365)  + c313 * c364 + c132 * ( (  - c577)  / c268 - c537) ) ) ;
            const double c579 = c156 * c369;
            const double c580 = c146 * c371;
            const double c581 = c154 * c366;
            const double c582 = c339 * c201 + c552;
            const double c583 = c581 + c546;
            const double c584 = -67.1844 * c210;
            const double c585 = c161 * c376;
            const double c586 = -3. * c556 * c208;
            const double c587 = c94 * c384;
            const double c588 = 135.5892 * c214;
            const double c589 = c100 * c96;
            const double c590 = c97 * c382;
            const double c591 = -3. * c500 * c212;
            const double c592 = c158 * c391;
            const double c593 = -67.1844 * c219;
            const double c594 = c161 * c389;
            const double c595 = c163 * c387;
            const double c596 = -3. * c556 * c217;
            const double c597 = 0.006 * c257;
            const double c598 = c158 * c396;
            const double c599 = -67.1844 * c228;
            const double c600 = c161 * c394;
            const double c601 = -3. * c556 * c226;
            const double c602 = ( -2. * c265)  / c268;
            const double c603 = c602 - ( c567 / c268 - ( c510 * c266)  / c511) ;
            const double c604 = c201 * c301;
            const double c605 = c127 * c443;
            const double c606 = c604 + c605 + c571;
            const double c607 = 0.33333333333333333333 * ( c198 * c573 + c304 * c440) ;
            const double c608 = ( -1.9999999999999998 * c265)  / c268;
            const double c609 = 0.33333333333333333333 * ( c200 * c576 + c309 * c442) ;
            const double c610 = 0.5 * ( 1.33333333333333333333 * ( c361 * c363 + c131 * c607 + c363 * c361 + c129 * ( c608 - ( c575 / c268 - ( c510 * c306)  / c511) ) )  + 1.33333333333333333333 * ( c364 * c365 + c134 * c609 + c365 * c364 + c132 * (  - ( c608 + c577 / c268 - ( c510 * c311)  / c511) ) ) ) ;
            const double c611 = 3. * ( c191 * c195 + c38 * c433) ;
            const double c612 = c201 * c339;
            const double c613 = c154 * c443;
            const double c614 = c612 + c613 + c582;
            const double c615 = c210 * c584 + c345 * c452;
            const double c616 = -2. * ( c208 * c586 + c347 * c450) ;
            const double c617 = c210 * c593 + c345 * c455;
            const double c618 = -2. * c208 * c596;
            const double c619 = c210 * c599 + c345 * c466;
            const double c620 = -2. * ( c208 * c601 + c347 * c464) ;
            const double c621 = c214 * c588 + c255 * c469;
            const double c622 = -2. * c212 * c591;
            const double c623 = c219 * c593 + c345 * c472;
            const double c624 = -2. * c217 * c596;
            const double c625 = c219 * c599 + c345 * c475;
            const double c626 = -2. * c217 * c601;
            const double c627 = c228 * c599 + c345 * c481;
            const double c628 = -2. * c226 * c601;
            const double c629 = c189 * c421;
            const double c630 = c181 * c431;
            const double c631 = c179 * c404;
            const double c632 = c170 * c419;
            const double c633 = c487 / c401 - ( 2. * c167 * c399 * c400)  / std::pow(c401, 2);
            const double c634 = 0.33333333333333333333 * ( c398 * c402 + c168 * -0.66666666666666666666 * ( c168 * -1.66666666666666666666 * std::pow(c18, -2.66666666666666666666) * c168 + c397 * c402)  + c402 * c398 + c166 * c633) ;
            const double c635 = c405 * c403;
            const double c636 = c634 / c171 - c635 / c407 - ( ( c169 * 2. * c408 + c635)  / c407 - ( 2. * c171 * c405 * c406)  / std::pow(c407, 2)) ;
            const double c637 = c172 * c403;
            const double c638 = c169 * c408;
            const double c639 = c413 * c412;
            const double c640 = c177 * c416;
            const double c641 = c420 + c420 + c420 + rhob * 0.03109 * ( c631 + c632 + c404 * c179 + c24 * 0.20548 * c634 + c632 + c631 + c419 * c170 + c20 * ( ( (  - 0.03109 * ( 14.1189 * c636 + 6.1977 * c634 + 3.3662 * ( c637 + c638 + c403 * c172 + c21 * c634 + c638 + c637 + c408 * c169 + c19 * c636)  + 0.62517 * 0.66666666666666666666 * ( c410 * c402 + c168 * -0.33333333333333333333 * ( c168 * -1.33333333333333333333 * std::pow(c18, -2.33333333333333333333) * c168 + c409 * c402)  + c402 * c410 + c173 * c633) ) )  / c176 - c639 / c415 - ( ( c175 * 2. * ( std::pow(c174, 2) + c22 * c411)  + c639)  / c415 - ( 2. * c176 * c413 * c414)  / std::pow(c415, 2)) )  / c178 - c640 / c418 - ( ( 2. * c640)  / c418 - ( 2. * c178 * c177 * c417)  / std::pow(c418, 2)) ) ) ;
            const double c642 = c187 * c425;
            const double c643 = c184 * c429;
            const double c644 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666);
            const double c645 = std::pow(c29, -4);
            const double c646 = c211 * c448;
            const double c647 = c206 * c453;
            const double c648 = c202 * c438;
            const double c649 = c196 * c444;
            const double c650 = c195 * c436;
            const double c651 = c194 * c437;
            const double c652 = c193 * c433;
            const double c653 = c191 * c435;
            const double c654 = (  - 2. * c190)  / c268 - ( c510 * c432)  / c511;
            const double c655 = 0.5 * ( 1.33333333333333333333 * ( c361 * c440 + c198 * c607 + c440 * c361 + c129 * ( (  - 2. * c197)  / c268 - ( c510 * c439)  / c511) )  + 1.33333333333333333333 * ( c364 * c442 + c200 * c609 + c442 * c364 + c132 * ( (  - 2. * c199)  / c268 - ( c510 * c441)  / c511) ) ) ;
            const double c656 = c204 * c445;
            const double c657 = c203 * c446;
            const double c658 = c207 * c451;
            const double c659 = c209 * c449;
            const double c660 = 0.006 * c644;
            const double c661 = c206 * c456;
            const double c662 = c207 * c454;
            const double c663 = c181 * c462;
            const double c664 = 135.5892 * c223;
            const double c665 = c187 * c183;
            const double c666 = c184 * c460;
            const double c667 = -3. * c645 * c221;
            const double c668 = c206 * c467;
            const double c669 = c207 * c465;
            const double c670 = c209 * c463;
            const double c671 = 0.006 * c424;
            const double c672 = c223 * c664 + c422 * c478;
            const double c673 = -2. * c221 * c667;
            const double c674 = c11 * c468;
            const double c675 = c216 * c471;
            const double c676 = c216 * c474;
            const double c677 = c27 * c477;
            const double c678 = c225 * c480;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c483 + c484 + c254 * c102 + c16 * c496 + c484 + c483 + c264 * c94 + c10 * ( c256 * c263 + c101 * ( c101 * 135.5892 * c101 + c255 * c263)  + c263 * c256 + c95 * 0.2 * ( c497 + c498 + c258 * c100 + c14 * c499 + c498 + c497 + c262 * c97 + c12 * (  - ( c260 * c261 + c99 * -2. * ( c99 * -3. * c500 * c99 + c259 * c261)  + c261 * c260 + c98 * 0.2 * c499) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c501 + c502 + c344 * c165 + c76 * ( c343 + c343 + c343 + c33 * ( ( c503 + c504 + c275 * c136 + c55 * ( c505 + c506 + c273 * c109 + c39 * ( c507 + c508 + c269 * c107 + c35 * c513 + c508 + c507 + c272 * c105 + c34 * ( (  - c514)  / c268 - c515) )  + c506 + c505 + c274 * c108 + c36 * 2. * ( 2. * c105 * c269 + c269 * c105 + c37 * c513) )  + c504 + c503 + c315 * c110 + c40 * 0.033774 * ( c516 + c517 + c301 * c135 + c530 + c517 + c516 + c531 + c51 * c538) )  / c57 - c543 + ( c544 + c545 + c328 * c156 + c69 * 4. * ( c327 * c269 + c105 * 3. * ( c105 * c109 + c38 * c269)  + c269 * c327 + c145 * c513)  + c545 + c544 + c342 * c146 + c63 * ( c546 + c547 + c339 * c135 + c552 + c547 + c546 + c553 + c68 * c538) )  / c56)  + c496)  + c502 + c501 + c353 * c158 + c71 * ( c346 * c352 + c164 * ( c164 * -67.1844 * c164 + c345 * c352)  + c352 * c346 + c159 * ( c554 + c555 + c351 * c161 + c72 * (  - ( c348 * c350 + c162 * -2. * ( c162 * -3. * c556 * c162 + c347 * c350)  + c350 * c348 + c160 * c557 / 2.) )  + c555 + c554 + c349 * c163 + c74 * c557)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = (rhoa >= eps ? (rhob >= eps ? c558 + c559 + c344 * c211 + c76 * ( c372 + c372 + c343 + c33 * ( ( c560 + c561 + c275 * c202 + c55 * ( c562 + c563 + c273 * c195 + c39 * ( c564 + c565 + c269 * c193 + c35 * c568 + c565 + c564 + c272 * c191 + c34 * ( (  - c569)  / c268 - c515) )  + c563 + c562 + c274 * c194 + c36 * 2. * ( 2. * c105 * c355 + c269 * c191 + c37 * c568) )  + c561 + c560 + c315 * c196 + c40 * 0.033774 * ( c516 + c570 + c571 + c572 + c531 + c51 * c578) )  / c57 - c543 + ( c579 + c580 + c328 * c204 + c69 * 4. * ( c327 * c355 + c105 * 3. * ( c105 * c195 + c38 * c355)  + c269 * c368 + c145 * c568)  + c580 + c579 + c342 * c203 + c63 * ( c546 + c581 + c582 + c583 + c553 + c68 * c578) )  / c56) )  + c559 + c558 + c353 * c206 + c71 * ( c346 * c377 + c164 * ( c164 * c584 + c345 * c377)  + c352 * c374 + c159 * ( c585 + c351 * c207 + c72 * (  - ( c162 * -2. * c162 * c586 + c350 * c375) )  + c585 + c349 * c209)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c587 + c254 * c215 + c587 + c10 * ( c256 * c383 + c101 * ( c101 * c588 + c255 * c383)  + c263 * c379 + c95 * 0.2 * ( c589 + c590 + c258 * c213 + c14 * c257 + c590 + c589 + c262 * c11 + c12 * (  - ( c260 * c381 + c99 * -2. * ( c99 * c591 + c259 * c381)  + c261 * c380 + c98 * 0.2 * c257) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c592 + c344 * c220 + c592 + c71 * ( c346 * c390 + c164 * ( c164 * c593 + c345 * c390)  + c352 * c385 + c159 * ( c594 + c595 + c351 * c216 + c72 * (  - ( c348 * c388 + c162 * -2. * ( c162 * c596 + c347 * c388)  + c350 * c386 + c160 * c597 / 2.) )  + c595 + c594 + c349 * c218 + c74 * c597)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = (rhoa >= eps ? (rhob >= eps ? c598 + c344 * c229 + c598 + c71 * ( c346 * c395 + c164 * ( c164 * c599 + c345 * c395)  + c352 * c392 + c159 * ( c600 + c351 * c225 + c72 * (  - ( c162 * -2. * c162 * c601 + c350 * c393) )  + c600 + c349 * c227)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = (rhoa >= eps ? (rhob >= eps ? c211 * c373 + c158 * c453 + c373 * c211 + c76 * ( c447 + c372 + c372 + c33 * ( ( c202 * c359 + c110 * c444 + c359 * c202 + c55 * ( c195 * c357 + c108 * c437 + c357 * c195 + c39 * ( c193 * c355 + c105 * c435 + c355 * c193 + c35 * c603 + c191 * c356 + c107 * c433 + c356 * c191 + c34 * (  - ( c602 + c569 / c268 - ( c510 * c270)  / c511) ) )  + c194 * c358 + c109 * c436 + c358 * c194 + c36 * 2. * ( c191 * c355 + c105 * c433 + c355 * c191 + c37 * c603) )  + c196 * c367 + c136 * c438 + c367 * c196 + c40 * 0.033774 * ( c606 + c572 + c366 * c127 + c51 * c610) )  / c57 - c543 + ( c204 * c369 + c146 * c446 + c369 * c204 + c69 * 4. * ( c368 * c355 + c105 * c611 + c355 * c368 + c145 * c603)  + c203 * c371 + c156 * c445 + c371 * c203 + c63 * ( c614 + c583 + c366 * c154 + c68 * c610) )  / c56) )  + c206 * c378 + c165 * c448 + c378 * c206 + c71 * ( c374 * c377 + c164 * c615 + c377 * c374 + c159 * ( c207 * c376 + c163 * c449 + c376 * c207 + c72 * (  - c162 * c616)  + c161 * c451)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = (rhoa >= eps ? (rhob >= eps ? c158 * c456 + c373 * c220 + c206 * c391 + c71 * ( c374 * c390 + c164 * c617 + c377 * c385 + c159 * ( c207 * c389 + c376 * c216 + c72 * (  - ( c375 * c388 + c162 * c618) )  + c209 * c387 + c161 * c454)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = (rhoa >= eps ? (rhob >= eps ? c158 * c467 + c373 * c229 + c206 * c396 + c71 * ( c374 * c395 + c164 * c619 + c377 * c392 + c159 * ( c207 * c394 + c163 * c463 + c376 * c225 + c72 * (  - c162 * c620)  + c161 * c465)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c94 * c470 + c10 * ( c379 * c383 + c101 * c621 + c383 * c379 + c95 * 0.2 * ( c213 * c96 + c97 * c468 + c96 * c213 + c11 * c382 + c382 * c11 + c12 * (  - ( c380 * c381 + c99 * c622 + c381 * c380) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c158 * c473 + c71 * ( c385 * c390 + c164 * c623 + c390 * c385 + c159 * ( c216 * c389 + c389 * c216 + c72 * (  - ( c386 * c388 + c162 * c624 + c388 * c386) )  + c218 * c387 + c161 * c471 + c387 * c218)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = (rhoa >= eps ? (rhob >= eps ? c158 * c476 + c71 * ( c385 * c395 + c164 * c625 + c390 * c392 + c159 * ( c216 * c394 + c389 * c225 + c72 * (  - ( c162 * c626 + c388 * c393) )  + c161 * c474 + c387 * c227)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = (rhoa >= eps ? (rhob >= eps ? c158 * c482 + c71 * ( c392 * c395 + c164 * c627 + c395 * c392 + c159 * ( c225 * c394 + c394 * c225 + c72 * (  - c162 * c628)  + c161 * c480)  / 2.)  : 0.) : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c629 + c630 + c421 * c189 + c32 * c641 + c630 + c629 + c431 * c181 + c26 * ( c423 * c430 + c188 * ( c188 * 135.5892 * c188 + c422 * c430)  + c430 * c423 + c182 * 0.2 * ( c642 + c643 + c425 * c187 + c30 * c644 + c643 + c642 + c429 * c184 + c28 * (  - ( c427 * c428 + c186 * -2. * ( c186 * -3. * c645 * c186 + c426 * c428)  + c428 * c427 + c185 * 0.2 * c644) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c646 + c647 + c448 * c211 + c76 * ( c447 + c447 + c447 + c33 * ( ( c648 + c649 + c438 * c202 + c55 * ( c650 + c651 + c436 * c195 + c39 * ( c652 + c653 + c433 * c193 + c35 * c654 + c653 + c652 + c435 * c191 + c34 * ( (  - 2. * c192)  / c268 - ( c510 * c434)  / c511) )  + c651 + c650 + c437 * c194 + c36 * 2. * ( 2. * c191 * c433 + c433 * c191 + c37 * c654) )  + c649 + c648 + c444 * c196 + c40 * 0.033774 * ( c606 + c605 + c604 + c443 * c127 + c51 * c655) )  / c57 - c543 + ( c656 + c657 + c445 * c204 + c69 * 4. * ( c368 * c433 + c191 * c611 + c433 * c368 + c145 * c654)  + c657 + c656 + c446 * c203 + c63 * ( c614 + c613 + c612 + c443 * c154 + c68 * c655) )  / c56)  + c641)  + c647 + c646 + c453 * c206 + c71 * ( c374 * c452 + c210 * c615 + c452 * c374 + c159 * ( c658 + c659 + c451 * c207 + c72 * (  - ( c375 * c450 + c208 * c616 + c450 * c375 + c160 * c660 / 2.) )  + c659 + c658 + c449 * c209 + c74 * c660)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = (rhoa >= eps ? (rhob >= eps ? c661 + c448 * c220 + c661 + c71 * ( c374 * c455 + c210 * c617 + c452 * c385 + c159 * ( c662 + c451 * c216 + c72 * (  - ( c208 * c618 + c450 * c386) )  + c662 + c449 * c218)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c663 + c421 * c224 + c663 + c26 * ( c423 * c461 + c188 * ( c188 * c664 + c422 * c461)  + c430 * c457 + c182 * 0.2 * ( c665 + c666 + c425 * c222 + c30 * c424 + c666 + c665 + c429 * c27 + c28 * (  - ( c427 * c459 + c186 * -2. * ( c186 * c667 + c426 * c459)  + c428 * c458 + c185 * 0.2 * c424) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c668 + c448 * c229 + c668 + c71 * ( c374 * c466 + c210 * c619 + c452 * c392 + c159 * ( c669 + c670 + c451 * c225 + c72 * (  - ( c375 * c464 + c208 * c620 + c450 * c393 + c160 * c671 / 2.) )  + c670 + c669 + c449 * c227 + c74 * c671)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = (rhoa >= eps ? (rhob >= eps ? c206 * c473 + c71 * ( c385 * c455 + c210 * c623 + c455 * c385 + c159 * ( c216 * c454 + c454 * c216 + c72 * (  - c208 * c624)  + c207 * c471)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = (rhoa >= eps ? (rhob >= eps ? c206 * c476 + c71 * ( c385 * c466 + c210 * c625 + c455 * c392 + c159 * ( c216 * c465 + c454 * c225 + c72 * (  - ( c386 * c464 + c208 * c626) )  + c218 * c463 + c207 * c474)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c181 * c479 + c26 * ( c457 * c461 + c188 * c672 + c461 * c457 + c182 * 0.2 * ( c222 * c183 + c184 * c477 + c183 * c222 + c27 * c460 + c460 * c27 + c28 * (  - ( c458 * c459 + c186 * c673 + c459 * c458) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c206 * c482 + c71 * ( c392 * c466 + c210 * c627 + c466 * c392 + c159 * ( c225 * c465 + c465 * c225 + c72 * (  - ( c393 * c464 + c208 * c628 + c464 * c393) )  + c227 * c463 + c207 * c480 + c463 * c227)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - c10 * ( c379 * c469 + c214 * c621 + c469 * c379 + c95 * 0.2 * ( c674 + c674 + c468 * c11 + c12 * (  - c212 * c622) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c71 * ( c385 * c472 + c219 * c623 + c472 * c385 + c159 * ( c675 + c471 * c216 + c72 * (  - c217 * c624)  + c675)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = (rhoa >= eps ? (rhob >= eps ? c71 * ( c385 * c475 + c219 * c625 + c472 * c392 + c159 * ( c676 + c471 * c225 + c72 * (  - c217 * c626)  + c676)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = (rhoa >= eps ? (rhob >= eps ? c71 * ( c392 * c475 + c219 * c627 + c475 * c392 + c159 * ( c225 * c474 + c474 * c225 + c72 * (  - c217 * c628)  + c216 * c480)  / 2.)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - c26 * ( c457 * c478 + c223 * c672 + c478 * c457 + c182 * 0.2 * ( c677 + c677 + c477 * c27 + c28 * (  - c221 * c673) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c71 * ( c392 * c481 + c228 * c627 + c481 * c392 + c159 * ( c678 + c480 * c225 + c72 * (  - c226 * c628)  + c678)  / 2.)  : 0.) : 0.);


            return result;
        }
    }
}

