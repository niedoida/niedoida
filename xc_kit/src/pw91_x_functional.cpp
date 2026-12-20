/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated file, do not modify
#include "xc_kit/xc_functionals.hpp"

#include <cmath>
#include <limits>

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated, do not modify
namespace niedoida {
    namespace xc {
        XCFunctionalData pw91_x_functional(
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

            const double c1 = std::sqrt(4 * gammaaa);
            const double c2 = 7.7956 * c1;
            const double c3 = std::pow(Pi, 2);
            const double c4 = 2 * rhoa;
            const double c5 = 3. * c3 * c4;
            const double c6 = 1. / 3.;
            const double c7 = std::pow(c5, c6);
            const double c8 = 2. * c7 * c4;
            const double c9 = c2 / c8;
            const double c10 = std::asinh(c9);
            const double c11 = 0.19645 * c1;
            const double c12 = c10 * c11;
            const double c13 = c12 / c8;
            const double c14 = c1 / c8;
            const double c15 = std::pow(c14, 2);
            const double c16 = std::exp( - 100 * c15);
            const double c17 = 0.2743 - 0.1508 * c16;
            const double c18 = c13 + c17 * c15 + 1;
            const double c19 = c13 + 0.004 * std::pow(c14, 4) + 1;
            const double c20 = std::pow(c19, -1);
            const double c21 = c18 * c20;
            const double c22 = 3. * c7;
            const double c23 = rhoa * c22;
            const double c24 = 4. * Pi;
            const double c25 = std::sqrt(4 * gammabb);
            const double c26 = 7.7956 * c25;
            const double c27 = 2 * rhob;
            const double c28 = 3. * c3 * c27;
            const double c29 = std::pow(c28, c6);
            const double c30 = 2. * c29 * c27;
            const double c31 = c26 / c30;
            const double c32 = std::asinh(c31);
            const double c33 = 0.19645 * c25;
            const double c34 = c32 * c33;
            const double c35 = c34 / c30;
            const double c36 = c25 / c30;
            const double c37 = std::pow(c36, 2);
            const double c38 = std::exp( - 100 * c37);
            const double c39 = 0.2743 - 0.1508 * c38;
            const double c40 = c35 + c39 * c37 + 1;
            const double c41 = c35 + 0.004 * std::pow(c36, 4) + 1;
            const double c42 = std::pow(c41, -1);
            const double c43 = c40 * c42;
            const double c44 = 3. * c29;
            const double c45 = rhob * c44;
            result.e = (rhoa >= eps ?  - ( c21 * c23)  / c24 : 0.) + (rhob >= eps ?  - ( c43 * c45)  / c24 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c46 = c6 - 1;
            const double c47 = 3. * 2 * c3;
            const double c48 = c6 * std::pow(c5, c46) * c47;
            const double c49 = 2. * ( c4 * c48 + 2 * c7) ;
            const double c50 =  - c49 * c2;
            const double c51 = std::pow(c8, 2);
            const double c52 = c50 / c51;
            const double c53 = std::sqrt(std::pow(c9, 2) + 1);
            const double c54 = c52 / c53;
            const double c55 = c11 * c54;
            const double c56 = c49 * c12;
            const double c57 = c55 / c8 - c56 / c51;
            const double c58 =  - c49 * c1;
            const double c59 = c58 / c51;
            const double c60 = 2 * c14 * c59;
            const double c61 =  - 100 * c60;
            const double c62 = c16 * c61;
            const double c63 =  - 0.1508 * c62;
            const double c64 = c57 + c15 * c63 + c17 * c60;
            const double c65 = std::pow(c19, -2);
            const double c66 = std::pow(c14, 3);
            const double c67 = c57 + 0.004 * 4 * c66 * c59;
            const double c68 =  - c65 * c67;
            const double c69 = c20 * c64 + c18 * c68;
            const double c70 = 3. * c48;
            const double c71 = c22 + rhoa * c70;
            const double c72 = c6 * std::pow(c28, c46) * c47;
            const double c73 = 2. * ( c27 * c72 + 2 * c29) ;
            const double c74 =  - c73 * c26;
            const double c75 = std::pow(c30, 2);
            const double c76 = c74 / c75;
            const double c77 = std::sqrt(std::pow(c31, 2) + 1);
            const double c78 = c76 / c77;
            const double c79 = c33 * c78;
            const double c80 = c73 * c34;
            const double c81 = c79 / c30 - c80 / c75;
            const double c82 =  - c73 * c25;
            const double c83 = c82 / c75;
            const double c84 = 2 * c36 * c83;
            const double c85 =  - 100 * c84;
            const double c86 = c38 * c85;
            const double c87 =  - 0.1508 * c86;
            const double c88 = c81 + c37 * c87 + c39 * c84;
            const double c89 = std::pow(c41, -2);
            const double c90 = std::pow(c36, 3);
            const double c91 = c81 + 0.004 * 4 * c90 * c83;
            const double c92 =  - c89 * c91;
            const double c93 = c42 * c88 + c40 * c92;
            const double c94 = 3. * c72;
            const double c95 = c44 + rhob * c94;
            const double c96 = 2 / c1;
            const double c97 = 7.7956 * c96;
            const double c98 = c97 / c8;
            const double c99 = c98 / c53;
            const double c100 = 0.19645 * c96;
            const double c101 = c11 * c99 + c10 * c100;
            const double c102 = c101 / c8;
            const double c103 = c96 / c8;
            const double c104 = 2 * c14 * c103;
            const double c105 =  - 100 * c104;
            const double c106 = c16 * c105;
            const double c107 =  - 0.1508 * c106;
            const double c108 = c102 + c15 * c107 + c17 * c104;
            const double c109 = c102 + 0.004 * 4 * c66 * c103;
            const double c110 =  - c65 * c109;
            const double c111 = c20 * c108 + c18 * c110;
            const double c112 = 2 / c25;
            const double c113 = 7.7956 * c112;
            const double c114 = c113 / c30;
            const double c115 = c114 / c77;
            const double c116 = 0.19645 * c112;
            const double c117 = c33 * c115 + c32 * c116;
            const double c118 = c117 / c30;
            const double c119 = c112 / c30;
            const double c120 = 2 * c36 * c119;
            const double c121 =  - 100 * c120;
            const double c122 = c38 * c121;
            const double c123 =  - 0.1508 * c122;
            const double c124 = c118 + c37 * c123 + c39 * c120;
            const double c125 = c118 + 0.004 * 4 * c90 * c119;
            const double c126 =  - c89 * c125;
            const double c127 = c42 * c124 + c40 * c126;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c23 * c69 + c21 * c71)  / c24 : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c45 * c93 + c43 * c95)  / c24 : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c23 * c111)  / c24 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c45 * c127)  / c24 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c128 = 2 * c48;
            const double c129 = c46 - 1;
            const double c130 = c47 * c6 * c46 * std::pow(c5, c129) * c47;
            const double c131 = 2. * ( c128 + c4 * c130 + c128) ;
            const double c132 =  - c2 * c131;
            const double c133 = 2 * c8 * c49;
            const double c134 = c133 * c50;
            const double c135 = std::pow(c51, 2);
            const double c136 = c132 / c51 - c134 / c135;
            const double c137 = 2 * c9 * c52;
            const double c138 = 2 * c53;
            const double c139 = c137 / c138;
            const double c140 = c139 * c52;
            const double c141 = std::pow(c53, 2);
            const double c142 = c136 / c53 - c140 / c141;
            const double c143 = c11 * c142;
            const double c144 = c49 * c55;
            const double c145 = c12 * c131 + c144;
            const double c146 = c133 * c56;
            const double c147 = c143 / c8 - c144 / c51 - ( c145 / c51 - c146 / c135) ;
            const double c148 =  - c1 * c131;
            const double c149 = c133 * c58;
            const double c150 = c148 / c51 - c149 / c135;
            const double c151 = 2 * ( std::pow(c59, 2) + c14 * c150) ;
            const double c152 =  - 100 * c151;
            const double c153 = c61 * c62 + c16 * c152;
            const double c154 =  - 0.1508 * c153;
            const double c155 = c147 + c63 * c60 + c15 * c154 + c60 * c63 + c17 * c151;
            const double c156 = std::pow(c19, -3);
            const double c157 = -2 * c156 * c67;
            const double c158 = 3 * c15 * c59;
            const double c159 = c147 + 0.004 * 4 * ( c59 * c158 + c66 * c150) ;
            const double c160 =  - ( c67 * c157 + c65 * c159) ;
            const double c161 = c64 * c68 + c20 * c155 + c68 * c64 + c18 * c160;
            const double c162 = 3. * c130;
            const double c163 = c70 + c70 + rhoa * c162;
            const double c164 =  - c49 * c97;
            const double c165 = c164 / c51;
            const double c166 = 2 * c9 * c98;
            const double c167 = c166 / c138;
            const double c168 = c167 * c52;
            const double c169 = c165 / c53 - c168 / c141;
            const double c170 = c54 * c100 + c11 * c169;
            const double c171 = c49 * c101;
            const double c172 = c170 / c8 - c171 / c51;
            const double c173 =  - c49 * c96;
            const double c174 = c173 / c51;
            const double c175 = 2 * ( c59 * c103 + c14 * c174) ;
            const double c176 =  - 100 * c175;
            const double c177 = c61 * c106 + c16 * c176;
            const double c178 =  - 0.1508 * c177;
            const double c179 = c172 + c63 * c104 + c15 * c178 + c60 * c107 + c17 * c175;
            const double c180 = -2 * c156 * c109;
            const double c181 = 3 * c15 * c103;
            const double c182 = c172 + 0.004 * 4 * ( c59 * c181 + c66 * c174) ;
            const double c183 =  - ( c67 * c180 + c65 * c182) ;
            const double c184 = c64 * c110 + c20 * c179 + c68 * c108 + c18 * c183;
            const double c185 = 2 * c72;
            const double c186 = c47 * c6 * c46 * std::pow(c28, c129) * c47;
            const double c187 = 2. * ( c185 + c27 * c186 + c185) ;
            const double c188 =  - c26 * c187;
            const double c189 = 2 * c30 * c73;
            const double c190 = c189 * c74;
            const double c191 = std::pow(c75, 2);
            const double c192 = c188 / c75 - c190 / c191;
            const double c193 = 2 * c31 * c76;
            const double c194 = 2 * c77;
            const double c195 = c193 / c194;
            const double c196 = c195 * c76;
            const double c197 = std::pow(c77, 2);
            const double c198 = c192 / c77 - c196 / c197;
            const double c199 = c33 * c198;
            const double c200 = c73 * c79;
            const double c201 = c34 * c187 + c200;
            const double c202 = c189 * c80;
            const double c203 = c199 / c30 - c200 / c75 - ( c201 / c75 - c202 / c191) ;
            const double c204 =  - c25 * c187;
            const double c205 = c189 * c82;
            const double c206 = c204 / c75 - c205 / c191;
            const double c207 = 2 * ( std::pow(c83, 2) + c36 * c206) ;
            const double c208 =  - 100 * c207;
            const double c209 = c85 * c86 + c38 * c208;
            const double c210 =  - 0.1508 * c209;
            const double c211 = c203 + c87 * c84 + c37 * c210 + c84 * c87 + c39 * c207;
            const double c212 = std::pow(c41, -3);
            const double c213 = -2 * c212 * c91;
            const double c214 = 3 * c37 * c83;
            const double c215 = c203 + 0.004 * 4 * ( c83 * c214 + c90 * c206) ;
            const double c216 =  - ( c91 * c213 + c89 * c215) ;
            const double c217 = c88 * c92 + c42 * c211 + c92 * c88 + c40 * c216;
            const double c218 = 3. * c186;
            const double c219 = c94 + c94 + rhob * c218;
            const double c220 =  - c73 * c113;
            const double c221 = c220 / c75;
            const double c222 = 2 * c31 * c114;
            const double c223 = c222 / c194;
            const double c224 = c223 * c76;
            const double c225 = c221 / c77 - c224 / c197;
            const double c226 = c78 * c116 + c33 * c225;
            const double c227 = c73 * c117;
            const double c228 = c226 / c30 - c227 / c75;
            const double c229 =  - c73 * c112;
            const double c230 = c229 / c75;
            const double c231 = 2 * ( c83 * c119 + c36 * c230) ;
            const double c232 =  - 100 * c231;
            const double c233 = c85 * c122 + c38 * c232;
            const double c234 =  - 0.1508 * c233;
            const double c235 = c228 + c87 * c120 + c37 * c234 + c84 * c123 + c39 * c231;
            const double c236 = -2 * c212 * c125;
            const double c237 = 3 * c37 * c119;
            const double c238 = c228 + 0.004 * 4 * ( c83 * c237 + c90 * c230) ;
            const double c239 =  - ( c91 * c236 + c89 * c238) ;
            const double c240 = c88 * c126 + c42 * c235 + c92 * c124 + c40 * c239;
            const double c241 = -2 * c96;
            const double c242 = std::pow(c1, 2);
            const double c243 = c241 / c242;
            const double c244 = 7.7956 * c243;
            const double c245 = c244 / c8;
            const double c246 = c167 * c98;
            const double c247 = c245 / c53 - c246 / c141;
            const double c248 = 0.19645 * c243;
            const double c249 = c99 * c100 + c11 * c247 + c100 * c99 + c10 * c248;
            const double c250 = c249 / c8;
            const double c251 = c243 / c8;
            const double c252 = 2 * ( std::pow(c103, 2) + c14 * c251) ;
            const double c253 =  - 100 * c252;
            const double c254 = c105 * c106 + c16 * c253;
            const double c255 =  - 0.1508 * c254;
            const double c256 = c250 + c107 * c104 + c15 * c255 + c104 * c107 + c17 * c252;
            const double c257 = c250 + 0.004 * 4 * ( c103 * c181 + c66 * c251) ;
            const double c258 =  - ( c109 * c180 + c65 * c257) ;
            const double c259 = c108 * c110 + c20 * c256 + c110 * c108 + c18 * c258;
            const double c260 = -2 * c112;
            const double c261 = std::pow(c25, 2);
            const double c262 = c260 / c261;
            const double c263 = 7.7956 * c262;
            const double c264 = c263 / c30;
            const double c265 = c223 * c114;
            const double c266 = c264 / c77 - c265 / c197;
            const double c267 = 0.19645 * c262;
            const double c268 = c115 * c116 + c33 * c266 + c116 * c115 + c32 * c267;
            const double c269 = c268 / c30;
            const double c270 = c262 / c30;
            const double c271 = 2 * ( std::pow(c119, 2) + c36 * c270) ;
            const double c272 =  - 100 * c271;
            const double c273 = c121 * c122 + c38 * c272;
            const double c274 =  - 0.1508 * c273;
            const double c275 = c269 + c123 * c120 + c37 * c274 + c120 * c123 + c39 * c271;
            const double c276 = c269 + 0.004 * 4 * ( c119 * c237 + c90 * c270) ;
            const double c277 =  - ( c125 * c236 + c89 * c276) ;
            const double c278 = c124 * c126 + c42 * c275 + c126 * c124 + c40 * c277;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c69 * c71 + c23 * c161 + c71 * c69 + c21 * c163)  / c24 : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c23 * c184 + c71 * c111)  / c24 : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c93 * c95 + c45 * c217 + c95 * c93 + c43 * c219)  / c24 : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c45 * c240 + c95 * c127)  / c24 : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c23 * c259)  / c24 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c45 * c278)  / c24 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c279 = c71 * c161;
            const double c280 = c69 * c163;
            const double c281 = c68 * c155;
            const double c282 = c64 * c160;
            const double c283 = 2 * c130;
            const double c284 = c129 - 1;
            const double c285 = c47 * c6 * c47 * c46 * c129 * std::pow(c5, c284) * c47;
            const double c286 = 2. * ( c283 + c283 + c4 * c285 + c283) ;
            const double c287 = c133 * c132;
            const double c288 = 2 * ( std::pow(c49, 2) + c8 * c131) ;
            const double c289 = 2 * c51 * c133;
            const double c290 = std::pow(c135, 2);
            const double c291 = c139 * c136;
            const double c292 = std::pow(c138, 2);
            const double c293 = std::pow(c141, 2);
            const double c294 = c49 * c143;
            const double c295 = c55 * c131 + c294;
            const double c296 = c133 * c145;
            const double c297 = ( c11 * ( ( (  - c2 * c286)  / c51 - c287 / c135 - ( ( c50 * c288 + c287)  / c135 - ( c289 * c134)  / c290) )  / c53 - c291 / c141 - ( ( c52 * ( ( 2 * ( std::pow(c52, 2) + c9 * c136) )  / c138 - ( 2 * c139 * c137)  / c292)  + c291)  / c141 - ( 2 * c53 * c139 * c140)  / c293) ) )  / c8 - c294 / c51 - ( c295 / c51 - ( c133 * c144)  / c135)  - ( ( c131 * c55 + c12 * c286 + c295)  / c51 - c296 / c135 - ( ( c56 * c288 + c296)  / c135 - ( c289 * c146)  / c290) ) ;
            const double c298 = c60 * c154;
            const double c299 = c63 * c151;
            const double c300 = c133 * c148;
            const double c301 = (  - c1 * c286)  / c51 - c300 / c135 - ( ( c58 * c288 + c300)  / c135 - ( c289 * c149)  / c290) ;
            const double c302 = 2 * ( 2 * c59 * c150 + c150 * c59 + c14 * c301) ;
            const double c303 = std::pow(c19, -4);
            const double c304 = c71 * c184;
            const double c305 = c68 * c179;
            const double c306 = c64 * c183;
            const double c307 = 2 * c167;
            const double c308 = 2 * c53 * c167;
            const double c309 = c49 * c170;
            const double c310 = ( c142 * c100 + c11 * ( ( (  - c131 * c97)  / c51 - ( c133 * c164)  / c135)  / c53 - ( c167 * c136)  / c141 - ( ( c52 * ( ( 2 * ( c52 * c98 + c9 * c165) )  / c138 - ( c307 * c137)  / c292)  + c139 * c165)  / c141 - ( c308 * c140)  / c293) ) )  / c8 - c309 / c51 - ( ( c131 * c101 + c309)  / c51 - ( c133 * c171)  / c135) ;
            const double c311 = c60 * c178;
            const double c312 = c63 * c175;
            const double c313 = (  - c131 * c96)  / c51 - ( c133 * c173)  / c135;
            const double c314 = 2 * ( 2 * c59 * c174 + c150 * c103 + c14 * c313) ;
            const double c315 = -3 * c303 * c109;
            const double c316 = c167 * c165;
            const double c317 = ( 2 * ( std::pow(c98, 2) + c9 * c245) )  / c138 - ( c307 * c166)  / c292;
            const double c318 = ( c100 * c169 + c54 * c248 + c169 * c100 + c11 * ( (  - c49 * c244)  / c51 / c53 - c316 / c141 - ( ( c52 * c317 + c316)  / c141 - ( c308 * c168)  / c293) ) )  / c8 - ( c49 * c249)  / c51;
            const double c319 = (  - c49 * c243)  / c51;
            const double c320 = 2 * ( c103 * c174 + c59 * c251 + c174 * c103 + c14 * c319) ;
            const double c321 = -2 * ( c109 * c315 + c156 * c257) ;
            const double c322 = 3 * ( c103 * c104 + c15 * c251) ;
            const double c323 = c95 * c217;
            const double c324 = c93 * c219;
            const double c325 = c92 * c211;
            const double c326 = c88 * c216;
            const double c327 = 2 * c186;
            const double c328 = c47 * c6 * c47 * c46 * c129 * std::pow(c28, c284) * c47;
            const double c329 = 2. * ( c327 + c327 + c27 * c328 + c327) ;
            const double c330 = c189 * c188;
            const double c331 = 2 * ( std::pow(c73, 2) + c30 * c187) ;
            const double c332 = 2 * c75 * c189;
            const double c333 = std::pow(c191, 2);
            const double c334 = c195 * c192;
            const double c335 = std::pow(c194, 2);
            const double c336 = std::pow(c197, 2);
            const double c337 = c73 * c199;
            const double c338 = c79 * c187 + c337;
            const double c339 = c189 * c201;
            const double c340 = ( c33 * ( ( (  - c26 * c329)  / c75 - c330 / c191 - ( ( c74 * c331 + c330)  / c191 - ( c332 * c190)  / c333) )  / c77 - c334 / c197 - ( ( c76 * ( ( 2 * ( std::pow(c76, 2) + c31 * c192) )  / c194 - ( 2 * c195 * c193)  / c335)  + c334)  / c197 - ( 2 * c77 * c195 * c196)  / c336) ) )  / c30 - c337 / c75 - ( c338 / c75 - ( c189 * c200)  / c191)  - ( ( c187 * c79 + c34 * c329 + c338)  / c75 - c339 / c191 - ( ( c80 * c331 + c339)  / c191 - ( c332 * c202)  / c333) ) ;
            const double c341 = c84 * c210;
            const double c342 = c87 * c207;
            const double c343 = c189 * c204;
            const double c344 = (  - c25 * c329)  / c75 - c343 / c191 - ( ( c82 * c331 + c343)  / c191 - ( c332 * c205)  / c333) ;
            const double c345 = 2 * ( 2 * c83 * c206 + c206 * c83 + c36 * c344) ;
            const double c346 = std::pow(c41, -4);
            const double c347 = c95 * c240;
            const double c348 = c92 * c235;
            const double c349 = c88 * c239;
            const double c350 = 2 * c223;
            const double c351 = 2 * c77 * c223;
            const double c352 = c73 * c226;
            const double c353 = ( c198 * c116 + c33 * ( ( (  - c187 * c113)  / c75 - ( c189 * c220)  / c191)  / c77 - ( c223 * c192)  / c197 - ( ( c76 * ( ( 2 * ( c76 * c114 + c31 * c221) )  / c194 - ( c350 * c193)  / c335)  + c195 * c221)  / c197 - ( c351 * c196)  / c336) ) )  / c30 - c352 / c75 - ( ( c187 * c117 + c352)  / c75 - ( c189 * c227)  / c191) ;
            const double c354 = c84 * c234;
            const double c355 = c87 * c231;
            const double c356 = (  - c187 * c112)  / c75 - ( c189 * c229)  / c191;
            const double c357 = 2 * ( 2 * c83 * c230 + c206 * c119 + c36 * c356) ;
            const double c358 = -3 * c346 * c125;
            const double c359 = c223 * c221;
            const double c360 = ( 2 * ( std::pow(c114, 2) + c31 * c264) )  / c194 - ( c350 * c222)  / c335;
            const double c361 = ( c116 * c225 + c78 * c267 + c225 * c116 + c33 * ( (  - c73 * c263)  / c75 / c77 - c359 / c197 - ( ( c76 * c360 + c359)  / c197 - ( c351 * c224)  / c336) ) )  / c30 - ( c73 * c268)  / c75;
            const double c362 = (  - c73 * c262)  / c75;
            const double c363 = 2 * ( c119 * c230 + c83 * c270 + c230 * c119 + c36 * c362) ;
            const double c364 = -2 * ( c125 * c358 + c212 * c276) ;
            const double c365 = 3 * ( c119 * c120 + c37 * c270) ;
            const double c366 = c110 * c256;
            const double c367 = c108 * c258;
            const double c368 = c100 * c247;
            const double c369 = c99 * c248;
            const double c370 = ( -2 * c243)  / c242 - ( 2 * c1 * c96 * c241)  / std::pow(c242, 2);
            const double c371 = c167 * c245;
            const double c372 = ( c368 + c369 + c247 * c100 + c11 * ( ( 7.7956 * c370)  / c8 / c53 - c371 / c141 - ( ( c98 * c317 + c371)  / c141 - ( c308 * c246)  / c293) )  + c369 + c368 + c248 * c99 + c10 * 0.19645 * c370)  / c8;
            const double c373 = c104 * c255;
            const double c374 = c107 * c252;
            const double c375 = c370 / c8;
            const double c376 = 2 * ( 2 * c103 * c251 + c251 * c103 + c14 * c375) ;
            const double c377 = c126 * c275;
            const double c378 = c124 * c277;
            const double c379 = c116 * c266;
            const double c380 = c115 * c267;
            const double c381 = ( -2 * c262)  / c261 - ( 2 * c25 * c112 * c260)  / std::pow(c261, 2);
            const double c382 = c223 * c264;
            const double c383 = ( c379 + c380 + c266 * c116 + c33 * ( ( 7.7956 * c381)  / c30 / c77 - c382 / c197 - ( ( c114 * c360 + c382)  / c197 - ( c351 * c265)  / c336) )  + c380 + c379 + c267 * c115 + c32 * 0.19645 * c381)  / c30;
            const double c384 = c120 * c274;
            const double c385 = c123 * c271;
            const double c386 = c381 / c30;
            const double c387 = 2 * ( 2 * c119 * c270 + c270 * c119 + c36 * c386) ;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c279 + c280 + c161 * c71 + c23 * ( c281 + c282 + c155 * c68 + c20 * ( c297 + c298 + c299 + c154 * c60 + c15 * (  - 0.1508 * ( c62 * c152 + c61 * c153 + c152 * c62 + c16 * (  - 100 * c302) ) )  + c299 + c298 + c151 * c63 + c17 * c302)  + c282 + c281 + c160 * c64 + c18 * (  - ( c157 * c159 + c67 * -2 * ( c67 * -3 * c303 * c67 + c156 * c159)  + c159 * c157 + c65 * ( c297 + 0.004 * 4 * ( c158 * c150 + c59 * 3 * ( c59 * c60 + c15 * c150)  + c150 * c158 + c66 * c301) ) ) ) )  + c280 + c279 + c163 * c69 + c21 * ( c162 + c162 + c162 + rhoa * 3. * c285) )  / c24 : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c304 + c23 * ( c305 + c306 + c155 * c110 + c20 * ( c310 + c311 + c312 + c154 * c104 + c15 * (  - 0.1508 * ( c62 * c176 + c61 * c177 + c152 * c106 + c16 * (  - 100 * c314) ) )  + c312 + c311 + c151 * c107 + c17 * c314)  + c306 + c305 + c160 * c108 + c18 * (  - ( c157 * c182 + c67 * -2 * ( c67 * c315 + c156 * c182)  + c159 * c180 + c65 * ( c310 + 0.004 * 4 * ( c158 * c174 + c59 * 3 * ( c59 * c104 + c15 * c174)  + c150 * c181 + c66 * c313) ) ) ) )  + c304 + c163 * c111)  / c24 : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c23 * ( c110 * c179 + c64 * c258 + c179 * c110 + c20 * ( c318 + c104 * c178 + c63 * c252 + c178 * c104 + c15 * (  - 0.1508 * ( c106 * c176 + c61 * c254 + c176 * c106 + c16 * (  - 100 * c320) ) )  + c107 * c175 + c60 * c255 + c175 * c107 + c17 * c320)  + c108 * c183 + c68 * c256 + c183 * c108 + c18 * (  - ( c180 * c182 + c67 * c321 + c182 * c180 + c65 * ( c318 + 0.004 * 4 * ( c181 * c174 + c59 * c322 + c174 * c181 + c66 * c319) ) ) ) )  + c71 * c259)  / c24 : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c323 + c324 + c217 * c95 + c45 * ( c325 + c326 + c211 * c92 + c42 * ( c340 + c341 + c342 + c210 * c84 + c37 * (  - 0.1508 * ( c86 * c208 + c85 * c209 + c208 * c86 + c38 * (  - 100 * c345) ) )  + c342 + c341 + c207 * c87 + c39 * c345)  + c326 + c325 + c216 * c88 + c40 * (  - ( c213 * c215 + c91 * -2 * ( c91 * -3 * c346 * c91 + c212 * c215)  + c215 * c213 + c89 * ( c340 + 0.004 * 4 * ( c214 * c206 + c83 * 3 * ( c83 * c84 + c37 * c206)  + c206 * c214 + c90 * c344) ) ) ) )  + c324 + c323 + c219 * c93 + c43 * ( c218 + c218 + c218 + rhob * 3. * c328) )  / c24 : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c347 + c45 * ( c348 + c349 + c211 * c126 + c42 * ( c353 + c354 + c355 + c210 * c120 + c37 * (  - 0.1508 * ( c86 * c232 + c85 * c233 + c208 * c122 + c38 * (  - 100 * c357) ) )  + c355 + c354 + c207 * c123 + c39 * c357)  + c349 + c348 + c216 * c124 + c40 * (  - ( c213 * c238 + c91 * -2 * ( c91 * c358 + c212 * c238)  + c215 * c236 + c89 * ( c353 + 0.004 * 4 * ( c214 * c230 + c83 * 3 * ( c83 * c120 + c37 * c230)  + c206 * c237 + c90 * c356) ) ) ) )  + c347 + c219 * c127)  / c24 : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c45 * ( c126 * c235 + c88 * c277 + c235 * c126 + c42 * ( c361 + c120 * c234 + c87 * c271 + c234 * c120 + c37 * (  - 0.1508 * ( c122 * c232 + c85 * c273 + c232 * c122 + c38 * (  - 100 * c363) ) )  + c123 * c231 + c84 * c274 + c231 * c123 + c39 * c363)  + c124 * c239 + c92 * c275 + c239 * c124 + c40 * (  - ( c236 * c238 + c91 * c364 + c238 * c236 + c89 * ( c361 + 0.004 * 4 * ( c237 * c230 + c83 * c365 + c230 * c237 + c90 * c362) ) ) ) )  + c95 * c278)  / c24 : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - ( c23 * ( c366 + c367 + c256 * c110 + c20 * ( c372 + c373 + c374 + c255 * c104 + c15 * (  - 0.1508 * ( c106 * c253 + c105 * c254 + c253 * c106 + c16 * (  - 100 * c376) ) )  + c374 + c373 + c252 * c107 + c17 * c376)  + c367 + c366 + c258 * c108 + c18 * (  - ( c180 * c257 + c109 * c321 + c257 * c180 + c65 * ( c372 + 0.004 * 4 * ( c181 * c251 + c103 * c322 + c251 * c181 + c66 * c375) ) ) ) ) )  / c24 : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - ( c45 * ( c377 + c378 + c275 * c126 + c42 * ( c383 + c384 + c385 + c274 * c120 + c37 * (  - 0.1508 * ( c122 * c272 + c121 * c273 + c272 * c122 + c38 * (  - 100 * c387) ) )  + c385 + c384 + c271 * c123 + c39 * c387)  + c378 + c377 + c277 * c124 + c40 * (  - ( c236 * c276 + c125 * c364 + c276 * c236 + c89 * ( c383 + 0.004 * 4 * ( c237 * c270 + c119 * c365 + c270 * c237 + c90 * c386) ) ) ) ) )  / c24 : 0.);


            return result;
        }
    }
}

