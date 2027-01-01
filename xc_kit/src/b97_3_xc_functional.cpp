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
        XCFunctionalData b97_3_xc_functional(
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
            const double c7 = horner(c6, 0.7334648, 0.292527, 3.338789, -10.51158, 10.60907);
            const double c8 = std::pow(rhob, 1.33333333333333333333);
            const double c9 = std::pow(rhob, -2.66666666666666666666);
            const double c10 = gammabb * c9;
            const double c11 = 0.004 * c10 + 1.;
            const double c12 = std::pow(c11, -1);
            const double c13 = 0.004 * c10 * c12;
            const double c14 = horner(c13, 0.7334648, 0.292527, 3.338789, -10.51158, 10.60907);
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
            const double c28 = horner(c27, 0.5623649, -1.32298, 6.359191, -7.464002, 1.827082);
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
            const double c42 = horner(c41, 0.5623649, -1.32298, 6.359191, -7.464002, 1.827082);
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
            const double c86 = horner(c85, 1.13383, -2.811967, 7.431302, -1.969342, -11.74423);
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c7 : 0.) + (rhob >= eps ? -0.930525736349100025 * c8 * c14 : 0.) + (rhoa >= eps ?  - c24 * c28 : 0.) + (rhob >= eps ?  - c38 * c42 : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * c86 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c87 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c88 = horner(c6, 0.292527, 6.677578, -31.53474, 42.43628);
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
            const double c114 = horner(c27, -1.32298, 12.718382, -22.392006, 7.308328);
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
            const double c176 = horner(c85, -2.811967, 14.862604, -5.908026, -46.97692);
            const double c177 = std::pow(c83, -2);
            const double c178 = 0.006 * c90;
            const double c179 = c178 / 2.;
            const double c180 =  - c177 * c179;
            const double c181 = ( c82 * c180 + c84 * c178)  / 2.;
            const double c182 = c176 * c181;
            const double c183 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c184 = horner(c13, 0.292527, 6.677578, -31.53474, 42.43628);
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
            const double c208 = horner(c41, -1.32298, 12.718382, -22.392006, 7.308328);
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
            const double c263 = horner(c6, 6.677578, -63.06948, 127.30884);
            const double c264 = c263 * c94;
            const double c265 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c266 = gammaaa * c265;
            const double c267 = std::pow(c4, -3);
            const double c268 = -2. * c267 * c92;
            const double c269 = 0.004 * c266;
            const double c270 =  - ( c92 * c268 + c91 * c269) ;
            const double c271 = 0.004 * ( c90 * c93 + c5 * c266 + c93 * c90 + c3 * c270) ;
            const double c272 = c94 * c264 + c88 * c271;
            const double c273 = std::pow(c16, -1.66666666666666666666);
            const double c274 = -0.66666666666666666666 * c273 * c100;
            const double c275 = 2. * c15 * c97;
            const double c276 =  - c275 * c98;
            const double c277 = std::pow(c99, 2);
            const double c278 = c276 / c277;
            const double c279 = 0.33333333333333333333 * ( c100 * c274 + c96 * c278) ;
            const double c280 = 0.20548 * c279;
            const double c281 = 2. * c104;
            const double c282 = c281 * c101;
            const double c283 = std::pow(c103, 2);
            const double c284 = c279 / c103 - c282 / c283;
            const double c285 = std::pow(c16, -1.33333333333333333333);
            const double c286 = -0.33333333333333333333 * c285 * c100;
            const double c287 = 0.03109 * ( 14.1189 * c284 + 6.1977 * c279 + 3.3662 * ( c101 * c104 + c19 * c279 + c104 * c101 + c17 * c284)  + 0.62517 * 0.66666666666666666666 * ( c100 * c286 + c105 * c278) ) ;
            const double c288 =  - c287;
            const double c289 = 2. * c20 * c106;
            const double c290 = c289 * c107;
            const double c291 = std::pow(c108, 2);
            const double c292 = c288 / c108 - c290 / c291;
            const double c293 = std::pow(c109, 2);
            const double c294 = std::pow(c110, 2);
            const double c295 = c292 / c110 - c293 / c294;
            const double c296 = 0.03109 * ( c102 * c111 + c22 * c280 + c111 * c102 + c18 * c295) ;
            const double c297 = c112 + c112 + rhoa * c296;
            const double c298 = horner(c27, 12.718382, -44.784012, 21.924984);
            const double c299 = c298 * c118;
            const double c300 = std::pow(c25, -3);
            const double c301 = -2. * c300 * c116;
            const double c302 = 0.2 * c266;
            const double c303 =  - ( c116 * c301 + c115 * c302) ;
            const double c304 = 0.2 * ( c90 * c117 + c26 * c266 + c117 * c90 + c3 * c303) ;
            const double c305 = c118 * c299 + c114 * c304;
            const double c306 = 2. * c43;
            const double c307 = c306 * c120;
            const double c308 =  - c307;
            const double c309 = std::pow(c121, 2);
            const double c310 = c308 / c309;
            const double c311 = c306 * c123;
            const double c312 =  - c311;
            const double c313 = c312 / c309;
            const double c314 = c122 * c124 + c45 * c310 + c124 * c122 + c44 * c313;
            const double c315 = 2. * ( std::pow(c122, 2) + c47 * c310) ;
            const double c316 = c125 * c126 + c49 * c314 + c126 * c125 + c46 * c315;
            const double c317 = std::pow(c52, -1.66666666666666666666);
            const double c318 = -0.66666666666666666666 * c317 * c130;
            const double c319 = 2. * c51 * c97;
            const double c320 =  - c319 * c98;
            const double c321 = std::pow(c129, 2);
            const double c322 = c320 / c321;
            const double c323 = 0.33333333333333333333 * ( c130 * c318 + c128 * c322) ;
            const double c324 = 0.11125 * c323;
            const double c325 = 2. * c134;
            const double c326 = c325 * c131;
            const double c327 = std::pow(c133, 2);
            const double c328 = c323 / c133 - c326 / c327;
            const double c329 = c131 * c134 + c55 * c323 + c134 * c131 + c53 * c328;
            const double c330 = std::pow(c52, -1.33333333333333333333);
            const double c331 = -0.33333333333333333333 * c330 * c130;
            const double c332 = 0.66666666666666666666 * ( c130 * c331 + c136 * c322) ;
            const double c333 = 0.033774 * ( 10.357 * c328 + 3.6231 * c323 + 0.88026 * c329 + 0.49671 * c332) ;
            const double c334 =  - c333;
            const double c335 = 2. * c58 * c138;
            const double c336 = c335 * c139;
            const double c337 = std::pow(c140, 2);
            const double c338 = c334 / c140 - c336 / c337;
            const double c339 = std::pow(c141, 2);
            const double c340 = std::pow(c142, 2);
            const double c341 = c338 / c142 - c339 / c340;
            const double c342 = c132 * c143 + c60 * c324 + c143 * c132 + c54 * c341;
            const double c343 = c64 * c342;
            const double c344 = c152 * c144;
            const double c345 = std::pow(c62, -0.66666666666666666666);
            const double c346 = 0.33333333333333333333 * c345 * c148;
            const double c347 = c306 * c147;
            const double c348 =  - c347;
            const double c349 = c348 / c309;
            const double c350 = std::pow(c63, -0.66666666666666666666);
            const double c351 = 0.33333333333333333333 * c350 * c151;
            const double c352 = c306 * c150;
            const double c353 =  - c352;
            const double c354 = c353 / c309;
            const double c355 = 0.5 * ( 1.33333333333333333333 * ( c148 * c346 + c146 * c349)  + 1.33333333333333333333 * ( c151 * c351 + c149 * c354) ) ;
            const double c356 = 0.033774 * ( c144 * c152 + c343 + c344 + c61 * c355) ;
            const double c357 = 0.2137 * c323;
            const double c358 = 0.062182 * ( 7.5957 * c328 + 3.5876 * c323 + 1.6382 * c329 + 0.49294 * c332) ;
            const double c359 =  - c358;
            const double c360 = 2. * c69 * c155;
            const double c361 = c360 * c156;
            const double c362 = std::pow(c157, 2);
            const double c363 = c359 / c157 - c361 / c362;
            const double c364 = std::pow(c158, 2);
            const double c365 = std::pow(c159, 2);
            const double c366 = c363 / c159 - c364 / c365;
            const double c367 = 0.062182 * ( c154 * c160 + c71 * c357 + c160 * c154 + c68 * c366) ;
            const double c368 = 3. * c48 * c122;
            const double c369 = 4. * ( c122 * c368 + c162 * c310) ;
            const double c370 = 0.20548 * c323;
            const double c371 = 0.03109 * ( 14.1189 * c328 + 6.1977 * c323 + 3.3662 * c329 + 0.62517 * c332) ;
            const double c372 =  - c371;
            const double c373 = 2. * c75 * c165;
            const double c374 = c373 * c166;
            const double c375 = std::pow(c167, 2);
            const double c376 = c372 / c167 - c374 / c375;
            const double c377 = std::pow(c168, 2);
            const double c378 = std::pow(c169, 2);
            const double c379 = c376 / c169 - c377 / c378;
            const double c380 = c367 - 0.03109 * ( c164 * c170 + c77 * c370 + c170 * c164 + c74 * c379) ;
            const double c381 = c64 * c380;
            const double c382 = c152 * c171;
            const double c383 = c171 * c152 + c381 + c382 + c78 * c355;
            const double c384 = ( c127 * c153 + c65 * c316 + c153 * c127 + c50 * c356)  / c67 - c367 + ( c163 * c173 + c79 * c369 + c173 * c163 + c73 * c383)  / c66;
            const double c385 = c174 + c174 + c43 * c384 + c297;
            const double c386 = horner(c85, 14.862604, -11.816052, -140.93076);
            const double c387 = c386 * c181;
            const double c388 = std::pow(c83, -3);
            const double c389 = -2. * c388 * c179;
            const double c390 = 0.006 * c266;
            const double c391 = c390 / 2.;
            const double c392 =  - ( c179 * c389 + c177 * c391) ;
            const double c393 = ( c180 * c178 + c82 * c392 + c178 * c180 + c84 * c390)  / 2.;
            const double c394 = c181 * c387 + c176 * c393;
            const double c395 = 2. / c121;
            const double c396 = c395 - c307 / c309;
            const double c397 =  - ( c395 + c311 / c309) ;
            const double c398 = c122 * c217 + c45 * c396 + c124 * c215 + c44 * c397;
            const double c399 = 2. * ( c122 * c215 + c47 * c396) ;
            const double c400 = c125 * c219 + c49 * c398 + c126 * c218 + c46 * c399;
            const double c401 = c144 * c225 + c343;
            const double c402 = 0.33333333333333333333 * c345 * c222;
            const double c403 = 1.9999999999999998 / c121;
            const double c404 = c403 - c347 / c309;
            const double c405 = 0.33333333333333333333 * c350 * c224;
            const double c406 =  - ( c403 + c352 / c309) ;
            const double c407 = 0.5 * ( 1.33333333333333333333 * ( c148 * c402 + c146 * c404)  + 1.33333333333333333333 * ( c151 * c405 + c149 * c406) ) ;
            const double c408 = 0.033774 * ( c401 + c344 + c61 * c407) ;
            const double c409 = 3. * c48 * c215;
            const double c410 = 4. * ( c122 * c409 + c162 * c396) ;
            const double c411 = c171 * c225 + c381;
            const double c412 = c411 + c382 + c78 * c407;
            const double c413 = ( c127 * c226 + c65 * c400 + c153 * c220 + c50 * c408)  / c67 - c367 + ( c163 * c228 + c79 * c410 + c173 * c227 + c73 * c412)  / c66;
            const double c414 = c229 + c174 + c43 * c413;
            const double c415 = c386 * c234;
            const double c416 = -2. * c388 * c232;
            const double c417 =  - c179 * c416;
            const double c418 = ( c180 * c231 + c82 * c417 + c178 * c233)  / 2.;
            const double c419 = c181 * c415 + c176 * c418;
            const double c420 = c263 * c238;
            const double c421 = -2. * c267 * c236;
            const double c422 = 0.004 * c89;
            const double c423 =  - ( c92 * c421 + c91 * c422) ;
            const double c424 = 0.004 * ( c90 * c237 + c5 * c89 + c93 * c2 + c3 * c423) ;
            const double c425 = c94 * c420 + c88 * c424;
            const double c426 = c298 * c242;
            const double c427 = -2. * c300 * c240;
            const double c428 = 0.2 * c89;
            const double c429 =  - ( c116 * c427 + c115 * c428) ;
            const double c430 = 0.2 * ( c90 * c241 + c26 * c89 + c117 * c2 + c3 * c429) ;
            const double c431 = c118 * c426 + c114 * c430;
            const double c432 = c386 * c247;
            const double c433 = -2. * c388 * c245;
            const double c434 = 0.006 * c89;
            const double c435 = c434 / 2.;
            const double c436 =  - ( c179 * c433 + c177 * c435) ;
            const double c437 = ( c180 * c244 + c82 * c436 + c178 * c246 + c84 * c434)  / 2.;
            const double c438 = c181 * c432 + c176 * c437;
            const double c439 = c386 * c260;
            const double c440 = -2. * c388 * c258;
            const double c441 =  - c179 * c440;
            const double c442 = ( c180 * c257 + c82 * c441 + c178 * c259)  / 2.;
            const double c443 = c181 * c439 + c176 * c442;
            const double c444 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c445 = horner(c13, 6.677578, -63.06948, 127.30884);
            const double c446 = c445 * c190;
            const double c447 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c448 = gammabb * c447;
            const double c449 = std::pow(c11, -3);
            const double c450 = -2. * c449 * c188;
            const double c451 = 0.004 * c448;
            const double c452 =  - ( c188 * c450 + c187 * c451) ;
            const double c453 = 0.004 * ( c186 * c189 + c12 * c448 + c189 * c186 + c10 * c452) ;
            const double c454 = c190 * c446 + c184 * c453;
            const double c455 = std::pow(c30, -1.66666666666666666666);
            const double c456 = -0.66666666666666666666 * c455 * c194;
            const double c457 = 2. * c29 * c97;
            const double c458 =  - c457 * c98;
            const double c459 = std::pow(c193, 2);
            const double c460 = c458 / c459;
            const double c461 = 0.33333333333333333333 * ( c194 * c456 + c192 * c460) ;
            const double c462 = 0.20548 * c461;
            const double c463 = 2. * c198;
            const double c464 = c463 * c195;
            const double c465 = std::pow(c197, 2);
            const double c466 = c461 / c197 - c464 / c465;
            const double c467 = std::pow(c30, -1.33333333333333333333);
            const double c468 = -0.33333333333333333333 * c467 * c194;
            const double c469 = 0.03109 * ( 14.1189 * c466 + 6.1977 * c461 + 3.3662 * ( c195 * c198 + c33 * c461 + c198 * c195 + c31 * c466)  + 0.62517 * 0.66666666666666666666 * ( c194 * c468 + c199 * c460) ) ;
            const double c470 =  - c469;
            const double c471 = 2. * c34 * c200;
            const double c472 = c471 * c201;
            const double c473 = std::pow(c202, 2);
            const double c474 = c470 / c202 - c472 / c473;
            const double c475 = std::pow(c203, 2);
            const double c476 = std::pow(c204, 2);
            const double c477 = c474 / c204 - c475 / c476;
            const double c478 = 0.03109 * ( c196 * c205 + c36 * c462 + c205 * c196 + c32 * c477) ;
            const double c479 = c206 + c206 + rhob * c478;
            const double c480 = horner(c41, 12.718382, -44.784012, 21.924984);
            const double c481 = c480 * c212;
            const double c482 = std::pow(c39, -3);
            const double c483 = -2. * c482 * c210;
            const double c484 = 0.2 * c448;
            const double c485 =  - ( c210 * c483 + c209 * c484) ;
            const double c486 = 0.2 * ( c186 * c211 + c40 * c448 + c211 * c186 + c10 * c485) ;
            const double c487 = c212 * c481 + c208 * c486;
            const double c488 =  - c306 * c214;
            const double c489 = c488 / c309;
            const double c490 =  - c306 * c216;
            const double c491 = c490 / c309;
            const double c492 = c215 * c217 + c45 * c489 + c217 * c215 + c44 * c491;
            const double c493 = 2. * ( std::pow(c215, 2) + c47 * c489) ;
            const double c494 = c218 * c219 + c49 * c492 + c219 * c218 + c46 * c493;
            const double c495 =  - c306 * c221;
            const double c496 = c495 / c309;
            const double c497 =  - c306 * c223;
            const double c498 = c497 / c309;
            const double c499 = 0.5 * ( 1.33333333333333333333 * ( c222 * c402 + c146 * c496)  + 1.33333333333333333333 * ( c224 * c405 + c149 * c498) ) ;
            const double c500 = 0.033774 * ( c401 + c225 * c144 + c61 * c499) ;
            const double c501 = 4. * ( c215 * c409 + c162 * c489) ;
            const double c502 = c411 + c225 * c171 + c78 * c499;
            const double c503 = ( c220 * c226 + c65 * c494 + c226 * c220 + c50 * c500)  / c67 - c367 + ( c227 * c228 + c79 * c501 + c228 * c227 + c73 * c502)  / c66;
            const double c504 = c229 + c229 + c43 * c503 + c479;
            const double c505 = 0.006 * c448;
            const double c506 = c505 / 2.;
            const double c507 =  - ( c232 * c416 + c177 * c506) ;
            const double c508 = ( c233 * c231 + c82 * c507 + c231 * c233 + c84 * c505)  / 2.;
            const double c509 = c234 * c415 + c176 * c508;
            const double c510 =  - c232 * c433;
            const double c511 = ( c233 * c244 + c82 * c510 + c231 * c246)  / 2.;
            const double c512 = c234 * c432 + c176 * c511;
            const double c513 = c445 * c251;
            const double c514 = -2. * c449 * c249;
            const double c515 = 0.004 * c185;
            const double c516 =  - ( c188 * c514 + c187 * c515) ;
            const double c517 = 0.004 * ( c186 * c250 + c12 * c185 + c189 * c9 + c10 * c516) ;
            const double c518 = c190 * c513 + c184 * c517;
            const double c519 = c480 * c255;
            const double c520 = -2. * c482 * c253;
            const double c521 = 0.2 * c185;
            const double c522 =  - ( c210 * c520 + c209 * c521) ;
            const double c523 = 0.2 * ( c186 * c254 + c40 * c185 + c211 * c9 + c10 * c522) ;
            const double c524 = c212 * c519 + c208 * c523;
            const double c525 = 0.006 * c185;
            const double c526 = c525 / 2.;
            const double c527 =  - ( c232 * c440 + c177 * c526) ;
            const double c528 = ( c233 * c257 + c82 * c527 + c231 * c259 + c84 * c525)  / 2.;
            const double c529 = c234 * c439 + c176 * c528;
            const double c530 =  - c236 * c421;
            const double c531 = 0.004 * ( c2 * c237 + c237 * c2 + c3 * c530) ;
            const double c532 = c238 * c420 + c88 * c531;
            const double c533 =  - c240 * c427;
            const double c534 = 0.2 * ( c2 * c241 + c241 * c2 + c3 * c533) ;
            const double c535 = c242 * c426 + c114 * c534;
            const double c536 =  - c245 * c433;
            const double c537 = ( c246 * c244 + c82 * c536 + c244 * c246)  / 2.;
            const double c538 = c247 * c432 + c176 * c537;
            const double c539 =  - c245 * c440;
            const double c540 = ( c246 * c257 + c82 * c539 + c244 * c259)  / 2.;
            const double c541 = c247 * c439 + c176 * c540;
            const double c542 =  - c249 * c514;
            const double c543 = 0.004 * ( c9 * c250 + c250 * c9 + c10 * c542) ;
            const double c544 = c251 * c513 + c184 * c543;
            const double c545 =  - c253 * c520;
            const double c546 = 0.2 * ( c9 * c254 + c254 * c9 + c10 * c545) ;
            const double c547 = c255 * c519 + c208 * c546;
            const double c548 =  - c258 * c440;
            const double c549 = ( c259 * c257 + c82 * c548 + c257 * c259)  / 2.;
            const double c550 = c260 * c439 + c176 * c549;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c87 * c95 + c7 * c262 + c95 * c87 + c1 * c272)  : 0.) + (rhoa >= eps ?  - ( c113 * c119 + c28 * c297 + c119 * c113 + c24 * c305)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c175 * c182 + c86 * c385 + c182 * c175 + c81 * c394 : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c175 * c235 + c86 * c414 + c182 * c230 + c81 * c419 : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c87 * c239 + c1 * c425)  : 0.) + (rhoa >= eps ?  - ( c113 * c243 + c24 * c431)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c175 * c248 + c81 * c438 : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c175 * c261 + c81 * c443 : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c183 * c191 + c14 * c444 + c191 * c183 + c8 * c454)  : 0.) + (rhob >= eps ?  - ( c207 * c213 + c42 * c479 + c213 * c207 + c38 * c487)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c230 * c235 + c86 * c504 + c235 * c230 + c81 * c509 : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c230 * c248 + c81 * c512 : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c183 * c252 + c8 * c518)  : 0.) + (rhob >= eps ?  - ( c207 * c256 + c38 * c524)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c230 * c261 + c81 * c529 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c532 : 0.) + (rhoa >= eps ?  - c24 * c535 : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * c538 : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c81 * c541 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c8 * c544 : 0.) + (rhob >= eps ?  - c38 * c547 : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * c550 : 0.) : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c551 = c95 * c262;
            const double c552 = c87 * c272;
            const double c553 = horner(c6, -63.06948, 254.61768);
            const double c554 = c93 * c266;
            const double c555 = c90 * c270;
            const double c556 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666);
            const double c557 = std::pow(c4, -4);
            const double c558 = c119 * c297;
            const double c559 = c113 * c305;
            const double c560 = c111 * c280;
            const double c561 = c102 * c295;
            const double c562 =  - c98 * 2. * std::pow(c97, 2);
            const double c563 = c562 / c277 - ( 2. * c99 * c275 * c276)  / std::pow(c277, 2);
            const double c564 = 0.33333333333333333333 * ( c274 * c278 + c100 * -0.66666666666666666666 * ( c100 * -1.66666666666666666666 * std::pow(c16, -2.66666666666666666666) * c100 + c273 * c278)  + c278 * c274 + c96 * c563) ;
            const double c565 = c281 * c279;
            const double c566 = c564 / c103 - c565 / c283 - ( ( c101 * 2. * c284 + c565)  / c283 - ( 2. * c103 * c281 * c282)  / std::pow(c283, 2)) ;
            const double c567 = c104 * c279;
            const double c568 = c101 * c284;
            const double c569 = c289 * c288;
            const double c570 = c109 * c292;
            const double c571 = c296 + c296 + c296 + rhoa * 0.03109 * ( c560 + c561 + c280 * c111 + c22 * 0.20548 * c564 + c561 + c560 + c295 * c102 + c18 * ( ( (  - 0.03109 * ( 14.1189 * c566 + 6.1977 * c564 + 3.3662 * ( c567 + c568 + c279 * c104 + c19 * c564 + c568 + c567 + c284 * c101 + c17 * c566)  + 0.62517 * 0.66666666666666666666 * ( c286 * c278 + c100 * -0.33333333333333333333 * ( c100 * -1.33333333333333333333 * std::pow(c16, -2.33333333333333333333) * c100 + c285 * c278)  + c278 * c286 + c105 * c563) ) )  / c108 - c569 / c291 - ( ( c107 * 2. * ( std::pow(c106, 2) + c20 * c287)  + c569)  / c291 - ( 2. * c108 * c289 * c290)  / std::pow(c291, 2)) )  / c110 - c570 / c294 - ( ( 2. * c570)  / c294 - ( 2. * c110 * c109 * c293)  / std::pow(c294, 2)) ) ) ;
            const double c572 = horner(c27, -44.784012, 43.849968);
            const double c573 = c117 * c266;
            const double c574 = c90 * c303;
            const double c575 = std::pow(c25, -4);
            const double c576 = c182 * c385;
            const double c577 = c175 * c394;
            const double c578 = c153 * c316;
            const double c579 = c127 * c356;
            const double c580 = c126 * c314;
            const double c581 = c125 * c315;
            const double c582 = c124 * c310;
            const double c583 = c122 * c313;
            const double c584 = 2. * c120;
            const double c585 = 2. * c121 * c306;
            const double c586 = std::pow(c309, 2);
            const double c587 = ( c585 * c308)  / c586;
            const double c588 = (  - c584)  / c309 - c587;
            const double c589 = 2. * c123;
            const double c590 = ( c585 * c312)  / c586;
            const double c591 = c152 * c342;
            const double c592 = c144 * c355;
            const double c593 = c143 * c324;
            const double c594 = c132 * c341;
            const double c595 = c562 / c321 - ( 2. * c129 * c319 * c320)  / std::pow(c321, 2);
            const double c596 = 0.33333333333333333333 * ( c318 * c322 + c130 * -0.66666666666666666666 * ( c130 * -1.66666666666666666666 * std::pow(c52, -2.66666666666666666666) * c130 + c317 * c322)  + c322 * c318 + c128 * c595) ;
            const double c597 = c325 * c323;
            const double c598 = c596 / c133 - c597 / c327 - ( ( c131 * 2. * c328 + c597)  / c327 - ( 2. * c133 * c325 * c326)  / std::pow(c327, 2)) ;
            const double c599 = c134 * c323;
            const double c600 = c131 * c328;
            const double c601 = c599 + c600 + c323 * c134 + c55 * c596 + c600 + c599 + c328 * c131 + c53 * c598;
            const double c602 = 0.66666666666666666666 * ( c331 * c322 + c130 * -0.33333333333333333333 * ( c130 * -1.33333333333333333333 * std::pow(c52, -2.33333333333333333333) * c130 + c330 * c322)  + c322 * c331 + c136 * c595) ;
            const double c603 = c335 * c334;
            const double c604 = c141 * c338;
            const double c605 = c64 * ( c593 + c594 + c324 * c143 + c60 * 0.11125 * c596 + c594 + c593 + c341 * c132 + c54 * ( ( (  - 0.033774 * ( 10.357 * c598 + 3.6231 * c596 + 0.88026 * c601 + 0.49671 * c602) )  / c140 - c603 / c337 - ( ( c139 * 2. * ( std::pow(c138, 2) + c58 * c333)  + c603)  / c337 - ( 2. * c140 * c335 * c336)  / std::pow(c337, 2)) )  / c142 - c604 / c340 - ( ( 2. * c604)  / c340 - ( 2. * c142 * c141 * c339)  / std::pow(c340, 2)) ) ) ;
            const double c606 = c355 * c144;
            const double c607 = std::pow(c62, -1.66666666666666666666);
            const double c608 = 2. * c147;
            const double c609 = ( c585 * c348)  / c586;
            const double c610 = std::pow(c63, -1.66666666666666666666);
            const double c611 = 2. * c150;
            const double c612 = ( c585 * c353)  / c586;
            const double c613 = 0.5 * ( 1.33333333333333333333 * ( c346 * c349 + c148 * 0.33333333333333333333 * ( c148 * -0.66666666666666666666 * c607 * c148 + c345 * c349)  + c349 * c346 + c146 * ( (  - c608)  / c309 - c609) )  + 1.33333333333333333333 * ( c351 * c354 + c151 * 0.33333333333333333333 * ( c151 * -0.66666666666666666666 * c610 * c151 + c350 * c354)  + c354 * c351 + c149 * ( (  - c611)  / c309 - c612) ) ) ;
            const double c614 = c160 * c357;
            const double c615 = c154 * c366;
            const double c616 = c360 * c359;
            const double c617 = c158 * c363;
            const double c618 = 0.062182 * ( c614 + c615 + c357 * c160 + c71 * 0.2137 * c596 + c615 + c614 + c366 * c154 + c68 * ( ( (  - 0.062182 * ( 7.5957 * c598 + 3.5876 * c596 + 1.6382 * c601 + 0.49294 * c602) )  / c157 - c616 / c362 - ( ( c156 * 2. * ( std::pow(c155, 2) + c69 * c358)  + c616)  / c362 - ( 2. * c157 * c360 * c361)  / std::pow(c362, 2)) )  / c159 - c617 / c365 - ( ( 2. * c617)  / c365 - ( 2. * c159 * c158 * c364)  / std::pow(c365, 2)) ) ) ;
            const double c619 = c173 * c369;
            const double c620 = c163 * c383;
            const double c621 = c152 * c380;
            const double c622 = c171 * c355;
            const double c623 = c170 * c370;
            const double c624 = c164 * c379;
            const double c625 = c373 * c372;
            const double c626 = c168 * c376;
            const double c627 = c64 * ( c618 - 0.03109 * ( c623 + c624 + c370 * c170 + c77 * 0.20548 * c596 + c624 + c623 + c379 * c164 + c74 * ( ( (  - 0.03109 * ( 14.1189 * c598 + 6.1977 * c596 + 3.3662 * c601 + 0.62517 * c602) )  / c167 - c625 / c375 - ( ( c166 * 2. * ( std::pow(c165, 2) + c75 * c371)  + c625)  / c375 - ( 2. * c167 * c373 * c374)  / std::pow(c375, 2)) )  / c169 - c626 / c378 - ( ( 2. * c626)  / c378 - ( 2. * c169 * c168 * c377)  / std::pow(c378, 2)) ) ) ) ;
            const double c628 = c355 * c171;
            const double c629 = horner(c85, -11.816052, -281.86152);
            const double c630 = c178 * c392;
            const double c631 = c180 * c390;
            const double c632 = std::pow(c83, -4);
            const double c633 = 0.006 * c556;
            const double c634 = c182 * c414;
            const double c635 = c175 * c419;
            const double c636 = c153 * c400;
            const double c637 = c127 * c408;
            const double c638 = c126 * c398;
            const double c639 = c125 * c399;
            const double c640 = c124 * c396;
            const double c641 = c122 * c397;
            const double c642 = 2. * c306;
            const double c643 = c584 + c642;
            const double c644 = (  - c643)  / c309 - c587;
            const double c645 = c589 - c642;
            const double c646 = c144 * c407;
            const double c647 = c342 * c225 + c605;
            const double c648 = c646 + c591;
            const double c649 = -0.66666666666666666666 * c607 * c222;
            const double c650 = 1.9999999999999998 * c306;
            const double c651 = c608 + c650;
            const double c652 = -0.66666666666666666666 * c610 * c224;
            const double c653 = c611 - c650;
            const double c654 = 0.5 * ( 1.33333333333333333333 * ( c346 * c404 + c148 * 0.33333333333333333333 * ( c148 * c649 + c345 * c404)  + c349 * c402 + c146 * ( (  - c651)  / c309 - c609) )  + 1.33333333333333333333 * ( c351 * c406 + c151 * 0.33333333333333333333 * ( c151 * c652 + c350 * c406)  + c354 * c405 + c149 * ( (  - c653)  / c309 - c612) ) ) ;
            const double c655 = c173 * c410;
            const double c656 = c163 * c412;
            const double c657 = c171 * c407;
            const double c658 = c380 * c225 + c627;
            const double c659 = c657 + c621;
            const double c660 = c629 * c234;
            const double c661 = c178 * c417;
            const double c662 = -3. * c632 * c232;
            const double c663 = c87 * c425;
            const double c664 = c553 * c238;
            const double c665 = c93 * c89;
            const double c666 = c90 * c423;
            const double c667 = -3. * c557 * c236;
            const double c668 = c113 * c431;
            const double c669 = c572 * c242;
            const double c670 = c117 * c89;
            const double c671 = c90 * c429;
            const double c672 = -3. * c575 * c240;
            const double c673 = c175 * c438;
            const double c674 = c629 * c247;
            const double c675 = c178 * c436;
            const double c676 = c180 * c434;
            const double c677 = -3. * c632 * c245;
            const double c678 = 0.006 * c265;
            const double c679 = c175 * c443;
            const double c680 = c629 * c260;
            const double c681 = c178 * c441;
            const double c682 = -3. * c632 * c258;
            const double c683 = ( -2. * c306)  / c309;
            const double c684 = c683 - ( c643 / c309 - ( c585 * c307)  / c586) ;
            const double c685 = c225 * c342;
            const double c686 = c144 * c499;
            const double c687 = c685 + c686 + c647;
            const double c688 = 0.33333333333333333333 * ( c222 * c649 + c345 * c496) ;
            const double c689 = ( -1.9999999999999998 * c306)  / c309;
            const double c690 = 0.33333333333333333333 * ( c224 * c652 + c350 * c498) ;
            const double c691 = 0.5 * ( 1.33333333333333333333 * ( c402 * c404 + c148 * c688 + c404 * c402 + c146 * ( c689 - ( c651 / c309 - ( c585 * c347)  / c586) ) )  + 1.33333333333333333333 * ( c405 * c406 + c151 * c690 + c406 * c405 + c149 * (  - ( c689 + c653 / c309 - ( c585 * c352)  / c586) ) ) ) ;
            const double c692 = 3. * ( c215 * c219 + c48 * c489) ;
            const double c693 = c225 * c380;
            const double c694 = c171 * c499;
            const double c695 = c693 + c694 + c658;
            const double c696 = c234 * c660 + c386 * c508;
            const double c697 = -2. * ( c232 * c662 + c388 * c506) ;
            const double c698 = c234 * c674 + c386 * c511;
            const double c699 = -2. * c232 * c677;
            const double c700 = c234 * c680 + c386 * c528;
            const double c701 = -2. * ( c232 * c682 + c388 * c526) ;
            const double c702 = c238 * c664 + c263 * c531;
            const double c703 = -2. * c236 * c667;
            const double c704 = c242 * c669 + c298 * c534;
            const double c705 = -2. * c240 * c672;
            const double c706 = c247 * c674 + c386 * c537;
            const double c707 = -2. * c245 * c677;
            const double c708 = c247 * c680 + c386 * c540;
            const double c709 = -2. * c245 * c682;
            const double c710 = c260 * c680 + c386 * c549;
            const double c711 = -2. * c258 * c682;
            const double c712 = c191 * c444;
            const double c713 = c183 * c454;
            const double c714 = horner(c13, -63.06948, 254.61768);
            const double c715 = c189 * c448;
            const double c716 = c186 * c452;
            const double c717 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666);
            const double c718 = std::pow(c11, -4);
            const double c719 = c213 * c479;
            const double c720 = c207 * c487;
            const double c721 = c205 * c462;
            const double c722 = c196 * c477;
            const double c723 = c562 / c459 - ( 2. * c193 * c457 * c458)  / std::pow(c459, 2);
            const double c724 = 0.33333333333333333333 * ( c456 * c460 + c194 * -0.66666666666666666666 * ( c194 * -1.66666666666666666666 * std::pow(c30, -2.66666666666666666666) * c194 + c455 * c460)  + c460 * c456 + c192 * c723) ;
            const double c725 = c463 * c461;
            const double c726 = c724 / c197 - c725 / c465 - ( ( c195 * 2. * c466 + c725)  / c465 - ( 2. * c197 * c463 * c464)  / std::pow(c465, 2)) ;
            const double c727 = c198 * c461;
            const double c728 = c195 * c466;
            const double c729 = c471 * c470;
            const double c730 = c203 * c474;
            const double c731 = c478 + c478 + c478 + rhob * 0.03109 * ( c721 + c722 + c462 * c205 + c36 * 0.20548 * c724 + c722 + c721 + c477 * c196 + c32 * ( ( (  - 0.03109 * ( 14.1189 * c726 + 6.1977 * c724 + 3.3662 * ( c727 + c728 + c461 * c198 + c33 * c724 + c728 + c727 + c466 * c195 + c31 * c726)  + 0.62517 * 0.66666666666666666666 * ( c468 * c460 + c194 * -0.33333333333333333333 * ( c194 * -1.33333333333333333333 * std::pow(c30, -2.33333333333333333333) * c194 + c467 * c460)  + c460 * c468 + c199 * c723) ) )  / c202 - c729 / c473 - ( ( c201 * 2. * ( std::pow(c200, 2) + c34 * c469)  + c729)  / c473 - ( 2. * c202 * c471 * c472)  / std::pow(c473, 2)) )  / c204 - c730 / c476 - ( ( 2. * c730)  / c476 - ( 2. * c204 * c203 * c475)  / std::pow(c476, 2)) ) ) ;
            const double c732 = horner(c41, -44.784012, 43.849968);
            const double c733 = c211 * c448;
            const double c734 = c186 * c485;
            const double c735 = std::pow(c39, -4);
            const double c736 = c235 * c504;
            const double c737 = c230 * c509;
            const double c738 = c226 * c494;
            const double c739 = c220 * c500;
            const double c740 = c219 * c492;
            const double c741 = c218 * c493;
            const double c742 = c217 * c489;
            const double c743 = c215 * c491;
            const double c744 = (  - 2. * c214)  / c309 - ( c585 * c488)  / c586;
            const double c745 = 0.5 * ( 1.33333333333333333333 * ( c402 * c496 + c222 * c688 + c496 * c402 + c146 * ( (  - 2. * c221)  / c309 - ( c585 * c495)  / c586) )  + 1.33333333333333333333 * ( c405 * c498 + c224 * c690 + c498 * c405 + c149 * ( (  - 2. * c223)  / c309 - ( c585 * c497)  / c586) ) ) ;
            const double c746 = c228 * c501;
            const double c747 = c227 * c502;
            const double c748 = c231 * c507;
            const double c749 = c233 * c505;
            const double c750 = 0.006 * c717;
            const double c751 = c230 * c512;
            const double c752 = c231 * c510;
            const double c753 = c183 * c518;
            const double c754 = c714 * c251;
            const double c755 = c189 * c185;
            const double c756 = c186 * c516;
            const double c757 = -3. * c718 * c249;
            const double c758 = c207 * c524;
            const double c759 = c732 * c255;
            const double c760 = c211 * c185;
            const double c761 = c186 * c522;
            const double c762 = -3. * c735 * c253;
            const double c763 = c230 * c529;
            const double c764 = c231 * c527;
            const double c765 = c233 * c525;
            const double c766 = 0.006 * c447;
            const double c767 = c251 * c754 + c445 * c543;
            const double c768 = -2. * c249 * c757;
            const double c769 = c255 * c759 + c480 * c546;
            const double c770 = -2. * c253 * c762;
            const double c771 = c2 * c530;
            const double c772 = c2 * c533;
            const double c773 = c244 * c536;
            const double c774 = c244 * c539;
            const double c775 = c9 * c542;
            const double c776 = c9 * c545;
            const double c777 = c257 * c548;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.930525736349100025 * ( c551 + c552 + c262 * c95 + c7 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666) + c552 + c551 + c272 * c87 + c1 * ( c264 * c271 + c94 * ( c94 * c553 * c94 + c263 * c271)  + c271 * c264 + c88 * 0.004 * ( c554 + c555 + c266 * c93 + c5 * c556 + c555 + c554 + c270 * c90 + c3 * (  - ( c268 * c269 + c92 * -2. * ( c92 * -3. * c557 * c92 + c267 * c269)  + c269 * c268 + c91 * 0.004 * c556) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c558 + c559 + c297 * c119 + c28 * c571 + c559 + c558 + c305 * c113 + c24 * ( c299 * c304 + c118 * ( c118 * c572 * c118 + c298 * c304)  + c304 * c299 + c114 * 0.2 * ( c573 + c574 + c266 * c117 + c26 * c556 + c574 + c573 + c303 * c90 + c3 * (  - ( c301 * c302 + c116 * -2. * ( c116 * -3. * c575 * c116 + c300 * c302)  + c302 * c301 + c115 * 0.2 * c556) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c576 + c577 + c385 * c182 + c86 * ( c384 + c384 + c384 + c43 * ( ( c578 + c579 + c316 * c153 + c65 * ( c580 + c581 + c314 * c126 + c49 * ( c582 + c583 + c310 * c124 + c45 * c588 + c583 + c582 + c313 * c122 + c44 * ( (  - c589)  / c309 - c590) )  + c581 + c580 + c315 * c125 + c46 * 2. * ( 2. * c122 * c310 + c310 * c122 + c47 * c588) )  + c579 + c578 + c356 * c127 + c50 * 0.033774 * ( c591 + c592 + c342 * c152 + c605 + c592 + c591 + c606 + c61 * c613) )  / c67 - c618 + ( c619 + c620 + c369 * c173 + c79 * 4. * ( c368 * c310 + c122 * 3. * ( c122 * c126 + c48 * c310)  + c310 * c368 + c162 * c588)  + c620 + c619 + c383 * c163 + c73 * ( c621 + c622 + c380 * c152 + c627 + c622 + c621 + c628 + c78 * c613) )  / c66)  + c571)  + c577 + c576 + c394 * c175 + c81 * ( c387 * c393 + c181 * ( c181 * c629 * c181 + c386 * c393)  + c393 * c387 + c176 * ( c630 + c631 + c392 * c178 + c82 * (  - ( c389 * c391 + c179 * -2. * ( c179 * -3. * c632 * c179 + c388 * c391)  + c391 * c389 + c177 * c633 / 2.) )  + c631 + c630 + c390 * c180 + c84 * c633)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = (rhoa >= eps ? (rhob >= eps ? c634 + c635 + c385 * c235 + c86 * ( c413 + c413 + c384 + c43 * ( ( c636 + c637 + c316 * c226 + c65 * ( c638 + c639 + c314 * c219 + c49 * ( c640 + c641 + c310 * c217 + c45 * c644 + c641 + c640 + c313 * c215 + c44 * ( (  - c645)  / c309 - c590) )  + c639 + c638 + c315 * c218 + c46 * 2. * ( 2. * c122 * c396 + c310 * c215 + c47 * c644) )  + c637 + c636 + c356 * c220 + c50 * 0.033774 * ( c591 + c646 + c647 + c648 + c606 + c61 * c654) )  / c67 - c618 + ( c655 + c656 + c369 * c228 + c79 * 4. * ( c368 * c396 + c122 * 3. * ( c122 * c219 + c48 * c396)  + c310 * c409 + c162 * c644)  + c656 + c655 + c383 * c227 + c73 * ( c621 + c657 + c658 + c659 + c628 + c78 * c654) )  / c66) )  + c635 + c634 + c394 * c230 + c81 * ( c387 * c418 + c181 * ( c181 * c660 + c386 * c418)  + c393 * c415 + c176 * ( c661 + c392 * c231 + c82 * (  - ( c179 * -2. * c179 * c662 + c391 * c416) )  + c661 + c390 * c233)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.930525736349100025 * ( c663 + c262 * c239 + c663 + c1 * ( c264 * c424 + c94 * ( c94 * c664 + c263 * c424)  + c271 * c420 + c88 * 0.004 * ( c665 + c666 + c266 * c237 + c5 * c265 + c666 + c665 + c270 * c2 + c3 * (  - ( c268 * c422 + c92 * -2. * ( c92 * c667 + c267 * c422)  + c269 * c421 + c91 * 0.004 * c265) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c668 + c297 * c243 + c668 + c24 * ( c299 * c430 + c118 * ( c118 * c669 + c298 * c430)  + c304 * c426 + c114 * 0.2 * ( c670 + c671 + c266 * c241 + c26 * c265 + c671 + c670 + c303 * c2 + c3 * (  - ( c301 * c428 + c116 * -2. * ( c116 * c672 + c300 * c428)  + c302 * c427 + c115 * 0.2 * c265) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c673 + c385 * c248 + c673 + c81 * ( c387 * c437 + c181 * ( c181 * c674 + c386 * c437)  + c393 * c432 + c176 * ( c675 + c676 + c392 * c244 + c82 * (  - ( c389 * c435 + c179 * -2. * ( c179 * c677 + c388 * c435)  + c391 * c433 + c177 * c678 / 2.) )  + c676 + c675 + c390 * c246 + c84 * c678)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = (rhoa >= eps ? (rhob >= eps ? c679 + c385 * c261 + c679 + c81 * ( c387 * c442 + c181 * ( c181 * c680 + c386 * c442)  + c393 * c439 + c176 * ( c681 + c392 * c257 + c82 * (  - ( c179 * -2. * c179 * c682 + c391 * c440) )  + c681 + c390 * c259)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = (rhoa >= eps ? (rhob >= eps ? c235 * c414 + c175 * c509 + c414 * c235 + c86 * ( c503 + c413 + c413 + c43 * ( ( c226 * c400 + c127 * c500 + c400 * c226 + c65 * ( c219 * c398 + c125 * c493 + c398 * c219 + c49 * ( c217 * c396 + c122 * c491 + c396 * c217 + c45 * c684 + c215 * c397 + c124 * c489 + c397 * c215 + c44 * (  - ( c683 + c645 / c309 - ( c585 * c311)  / c586) ) )  + c218 * c399 + c126 * c492 + c399 * c218 + c46 * 2. * ( c215 * c396 + c122 * c489 + c396 * c215 + c47 * c684) )  + c220 * c408 + c153 * c494 + c408 * c220 + c50 * 0.033774 * ( c687 + c648 + c407 * c144 + c61 * c691) )  / c67 - c618 + ( c228 * c410 + c163 * c502 + c410 * c228 + c79 * 4. * ( c409 * c396 + c122 * c692 + c396 * c409 + c162 * c684)  + c227 * c412 + c173 * c501 + c412 * c227 + c73 * ( c695 + c659 + c407 * c171 + c78 * c691) )  / c66) )  + c230 * c419 + c182 * c504 + c419 * c230 + c81 * ( c415 * c418 + c181 * c696 + c418 * c415 + c176 * ( c231 * c417 + c180 * c505 + c417 * c231 + c82 * (  - c179 * c697)  + c178 * c507)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = (rhoa >= eps ? (rhob >= eps ? c175 * c512 + c414 * c248 + c230 * c438 + c81 * ( c415 * c437 + c181 * c698 + c418 * c432 + c176 * ( c231 * c436 + c417 * c244 + c82 * (  - ( c416 * c435 + c179 * c699) )  + c233 * c434 + c178 * c510)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = (rhoa >= eps ? (rhob >= eps ? c175 * c529 + c414 * c261 + c230 * c443 + c81 * ( c415 * c442 + c181 * c700 + c418 * c439 + c176 * ( c231 * c441 + c180 * c525 + c417 * c257 + c82 * (  - c179 * c701)  + c178 * c527)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.930525736349100025 * ( c87 * c532 + c1 * ( c420 * c424 + c94 * c702 + c424 * c420 + c88 * 0.004 * ( c237 * c89 + c90 * c530 + c89 * c237 + c2 * c423 + c423 * c2 + c3 * (  - ( c421 * c422 + c92 * c703 + c422 * c421) ) ) ) )  : 0.) + (rhoa >= eps ?  - ( c113 * c535 + c24 * ( c426 * c430 + c118 * c704 + c430 * c426 + c114 * 0.2 * ( c241 * c89 + c90 * c533 + c89 * c241 + c2 * c429 + c429 * c2 + c3 * (  - ( c427 * c428 + c116 * c705 + c428 * c427) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c175 * c538 + c81 * ( c432 * c437 + c181 * c706 + c437 * c432 + c176 * ( c244 * c436 + c436 * c244 + c82 * (  - ( c433 * c435 + c179 * c707 + c435 * c433) )  + c246 * c434 + c178 * c536 + c434 * c246)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = (rhoa >= eps ? (rhob >= eps ? c175 * c541 + c81 * ( c432 * c442 + c181 * c708 + c437 * c439 + c176 * ( c244 * c441 + c436 * c257 + c82 * (  - ( c179 * c709 + c435 * c440) )  + c178 * c539 + c434 * c259)  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = (rhoa >= eps ? (rhob >= eps ? c175 * c550 + c81 * ( c439 * c442 + c181 * c710 + c442 * c439 + c176 * ( c257 * c441 + c441 * c257 + c82 * (  - c179 * c711)  + c178 * c548)  / 2.)  : 0.) : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.930525736349100025 * ( c712 + c713 + c444 * c191 + c14 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666) + c713 + c712 + c454 * c183 + c8 * ( c446 * c453 + c190 * ( c190 * c714 * c190 + c445 * c453)  + c453 * c446 + c184 * 0.004 * ( c715 + c716 + c448 * c189 + c12 * c717 + c716 + c715 + c452 * c186 + c10 * (  - ( c450 * c451 + c188 * -2. * ( c188 * -3. * c718 * c188 + c449 * c451)  + c451 * c450 + c187 * 0.004 * c717) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c719 + c720 + c479 * c213 + c42 * c731 + c720 + c719 + c487 * c207 + c38 * ( c481 * c486 + c212 * ( c212 * c732 * c212 + c480 * c486)  + c486 * c481 + c208 * 0.2 * ( c733 + c734 + c448 * c211 + c40 * c717 + c734 + c733 + c485 * c186 + c10 * (  - ( c483 * c484 + c210 * -2. * ( c210 * -3. * c735 * c210 + c482 * c484)  + c484 * c483 + c209 * 0.2 * c717) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c736 + c737 + c504 * c235 + c86 * ( c503 + c503 + c503 + c43 * ( ( c738 + c739 + c494 * c226 + c65 * ( c740 + c741 + c492 * c219 + c49 * ( c742 + c743 + c489 * c217 + c45 * c744 + c743 + c742 + c491 * c215 + c44 * ( (  - 2. * c216)  / c309 - ( c585 * c490)  / c586) )  + c741 + c740 + c493 * c218 + c46 * 2. * ( 2. * c215 * c489 + c489 * c215 + c47 * c744) )  + c739 + c738 + c500 * c220 + c50 * 0.033774 * ( c687 + c686 + c685 + c499 * c144 + c61 * c745) )  / c67 - c618 + ( c746 + c747 + c501 * c228 + c79 * 4. * ( c409 * c489 + c215 * c692 + c489 * c409 + c162 * c744)  + c747 + c746 + c502 * c227 + c73 * ( c695 + c694 + c693 + c499 * c171 + c78 * c745) )  / c66)  + c731)  + c737 + c736 + c509 * c230 + c81 * ( c415 * c508 + c234 * c696 + c508 * c415 + c176 * ( c748 + c749 + c507 * c231 + c82 * (  - ( c416 * c506 + c232 * c697 + c506 * c416 + c177 * c750 / 2.) )  + c749 + c748 + c505 * c233 + c84 * c750)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = (rhoa >= eps ? (rhob >= eps ? c751 + c504 * c248 + c751 + c81 * ( c415 * c511 + c234 * c698 + c508 * c432 + c176 * ( c752 + c507 * c244 + c82 * (  - ( c232 * c699 + c506 * c433) )  + c752 + c505 * c246)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.930525736349100025 * ( c753 + c444 * c252 + c753 + c8 * ( c446 * c517 + c190 * ( c190 * c754 + c445 * c517)  + c453 * c513 + c184 * 0.004 * ( c755 + c756 + c448 * c250 + c12 * c447 + c756 + c755 + c452 * c9 + c10 * (  - ( c450 * c515 + c188 * -2. * ( c188 * c757 + c449 * c515)  + c451 * c514 + c187 * 0.004 * c447) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c758 + c479 * c256 + c758 + c38 * ( c481 * c523 + c212 * ( c212 * c759 + c480 * c523)  + c486 * c519 + c208 * 0.2 * ( c760 + c761 + c448 * c254 + c40 * c447 + c761 + c760 + c485 * c9 + c10 * (  - ( c483 * c521 + c210 * -2. * ( c210 * c762 + c482 * c521)  + c484 * c520 + c209 * 0.2 * c447) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c763 + c504 * c261 + c763 + c81 * ( c415 * c528 + c234 * c700 + c508 * c439 + c176 * ( c764 + c765 + c507 * c257 + c82 * (  - ( c416 * c526 + c232 * c701 + c506 * c440 + c177 * c766 / 2.) )  + c765 + c764 + c505 * c259 + c84 * c766)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = (rhoa >= eps ? (rhob >= eps ? c230 * c538 + c81 * ( c432 * c511 + c234 * c706 + c511 * c432 + c176 * ( c244 * c510 + c510 * c244 + c82 * (  - c232 * c707)  + c231 * c536)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = (rhoa >= eps ? (rhob >= eps ? c230 * c541 + c81 * ( c432 * c528 + c234 * c708 + c511 * c439 + c176 * ( c244 * c527 + c510 * c257 + c82 * (  - ( c433 * c526 + c232 * c709) )  + c246 * c525 + c231 * c539)  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.930525736349100025 * ( c183 * c544 + c8 * ( c513 * c517 + c190 * c767 + c517 * c513 + c184 * 0.004 * ( c250 * c185 + c186 * c542 + c185 * c250 + c9 * c516 + c516 * c9 + c10 * (  - ( c514 * c515 + c188 * c768 + c515 * c514) ) ) ) )  : 0.) + (rhob >= eps ?  - ( c207 * c547 + c38 * ( c519 * c523 + c212 * c769 + c523 * c519 + c208 * 0.2 * ( c254 * c185 + c186 * c545 + c185 * c254 + c9 * c522 + c522 * c9 + c10 * (  - ( c520 * c521 + c210 * c770 + c521 * c520) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c230 * c550 + c81 * ( c439 * c528 + c234 * c710 + c528 * c439 + c176 * ( c257 * c527 + c527 * c257 + c82 * (  - ( c440 * c526 + c232 * c711 + c526 * c440) )  + c259 * c525 + c231 * c548 + c525 * c259)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c420 * c531 + c238 * c702 + c531 * c420 + c88 * 0.004 * ( c771 + c771 + c530 * c2 + c3 * (  - c236 * c703) ) )  : 0.) + (rhoa >= eps ?  - c24 * ( c426 * c534 + c242 * c704 + c534 * c426 + c114 * 0.2 * ( c772 + c772 + c533 * c2 + c3 * (  - c240 * c705) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * ( c432 * c537 + c247 * c706 + c537 * c432 + c176 * ( c773 + c536 * c244 + c82 * (  - c245 * c707)  + c773)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = (rhoa >= eps ? (rhob >= eps ? c81 * ( c432 * c540 + c247 * c708 + c537 * c439 + c176 * ( c774 + c536 * c257 + c82 * (  - c245 * c709)  + c774)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = (rhoa >= eps ? (rhob >= eps ? c81 * ( c439 * c540 + c247 * c710 + c540 * c439 + c176 * ( c257 * c539 + c539 * c257 + c82 * (  - c245 * c711)  + c244 * c548)  / 2.)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.930525736349100025 * c8 * ( c513 * c543 + c251 * c767 + c543 * c513 + c184 * 0.004 * ( c775 + c775 + c542 * c9 + c10 * (  - c249 * c768) ) )  : 0.) + (rhob >= eps ?  - c38 * ( c519 * c546 + c255 * c769 + c546 * c519 + c208 * 0.2 * ( c776 + c776 + c545 * c9 + c10 * (  - c253 * c770) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c81 * ( c439 * c549 + c260 * c710 + c549 * c439 + c176 * ( c777 + c548 * c257 + c82 * (  - c258 * c711)  + c777)  / 2.)  : 0.) : 0.);


            return result;
        }
    }
}

