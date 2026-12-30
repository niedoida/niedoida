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
        XCFunctionalData becke88_sr033_x_functional(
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
            const double c2 = 1.5 * std::pow(3. / ( 4. * Pi) , 0.33333333333333333333);
            const double c3 = std::sqrt(gammaaa);
            const double c4 = c3 / c1;
            const double c5 = std::pow(c4, 2);
            const double c6 = 0.0042 * c5;
            const double c7 = std::asinh(c4);
            const double c8 = 0.0252 * c3;
            const double c9 = c7 * c8;
            const double c10 = c9 / c1 + 1.;
            const double c11 = c2 + c6 / c10;
            const double c12 = c1 * c11;
            const double c13 = std::sqrt(c11);
            const double c14 = std::pow(rhoa, -0.33333333333333333333);
            const double c15 = 0.043883650844157594573 * c13 * c14;
            const double c16 = attenuation(0, c15);
            const double c17 = std::pow(rhob, 1.33333333333333333333);
            const double c18 = std::sqrt(gammabb);
            const double c19 = c18 / c17;
            const double c20 = std::pow(c19, 2);
            const double c21 = 0.0042 * c20;
            const double c22 = std::asinh(c19);
            const double c23 = 0.0252 * c18;
            const double c24 = c22 * c23;
            const double c25 = c24 / c17 + 1.;
            const double c26 = c2 + c21 / c25;
            const double c27 = c17 * c26;
            const double c28 = std::sqrt(c26);
            const double c29 = std::pow(rhob, -0.33333333333333333333);
            const double c30 = 0.043883650844157594573 * c28 * c29;
            const double c31 = attenuation(0, c30);
            result.e = (rhoa >= eps ?  - c12 * c16 : 0.) + (rhob >= eps ?  - c27 * c31 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c32 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c33 =  - c32 * c3;
            const double c34 = std::pow(c1, 2);
            const double c35 = c33 / c34;
            const double c36 = 2. * c4 * c35;
            const double c37 = 0.0042 * c36;
            const double c38 = std::sqrt(c5 + 1.);
            const double c39 = c35 / c38;
            const double c40 = c8 * c39;
            const double c41 = c32 * c9;
            const double c42 = c40 / c1 - c41 / c34;
            const double c43 = c42 * c6;
            const double c44 = std::pow(c10, 2);
            const double c45 = c37 / c10 - c43 / c44;
            const double c46 = c11 * c32 + c1 * c45;
            const double c47 = attenuation(1, c15);
            const double c48 = 2. * c13;
            const double c49 = c45 / c48;
            const double c50 = -0.33333333333333333333 * std::pow(rhoa, -1.33333333333333333333);
            const double c51 = 0.043883650844157594573 * ( c14 * c49 + c13 * c50) ;
            const double c52 = c47 * c51;
            const double c53 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c54 =  - c53 * c18;
            const double c55 = std::pow(c17, 2);
            const double c56 = c54 / c55;
            const double c57 = 2. * c19 * c56;
            const double c58 = 0.0042 * c57;
            const double c59 = std::sqrt(c20 + 1.);
            const double c60 = c56 / c59;
            const double c61 = c23 * c60;
            const double c62 = c53 * c24;
            const double c63 = c61 / c17 - c62 / c55;
            const double c64 = c63 * c21;
            const double c65 = std::pow(c25, 2);
            const double c66 = c58 / c25 - c64 / c65;
            const double c67 = c26 * c53 + c17 * c66;
            const double c68 = attenuation(1, c30);
            const double c69 = 2. * c28;
            const double c70 = c66 / c69;
            const double c71 = -0.33333333333333333333 * std::pow(rhob, -1.33333333333333333333);
            const double c72 = 0.043883650844157594573 * ( c29 * c70 + c28 * c71) ;
            const double c73 = c68 * c72;
            const double c74 = 2. * c3;
            const double c75 = 1. / c74;
            const double c76 = c75 / c1;
            const double c77 = 2. * c4 * c76;
            const double c78 = 0.0042 * c77;
            const double c79 = c76 / c38;
            const double c80 = 0.0252 * c75;
            const double c81 = c8 * c79 + c7 * c80;
            const double c82 = c81 / c1;
            const double c83 = c82 * c6;
            const double c84 = c78 / c10 - c83 / c44;
            const double c85 = c1 * c84;
            const double c86 = c84 / c48;
            const double c87 = 0.043883650844157594573 * c14 * c86;
            const double c88 = c47 * c87;
            const double c89 = 2. * c18;
            const double c90 = 1. / c89;
            const double c91 = c90 / c17;
            const double c92 = 2. * c19 * c91;
            const double c93 = 0.0042 * c92;
            const double c94 = c91 / c59;
            const double c95 = 0.0252 * c90;
            const double c96 = c23 * c94 + c22 * c95;
            const double c97 = c96 / c17;
            const double c98 = c97 * c21;
            const double c99 = c93 / c25 - c98 / c65;
            const double c100 = c17 * c99;
            const double c101 = c99 / c69;
            const double c102 = 0.043883650844157594573 * c29 * c101;
            const double c103 = c68 * c102;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c16 * c46 + c12 * c52)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c31 * c67 + c27 * c73)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c16 * c85 + c12 * c88)  : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c31 * c100 + c27 * c103)  : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c104 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c105 =  - c3 * c104;
            const double c106 = 2. * c1 * c32;
            const double c107 = c106 * c33;
            const double c108 = std::pow(c34, 2);
            const double c109 = c105 / c34 - c107 / c108;
            const double c110 = 2. * ( std::pow(c35, 2) + c4 * c109) ;
            const double c111 = 0.0042 * c110;
            const double c112 = c42 * c37;
            const double c113 = 2. * c38;
            const double c114 = c36 / c113;
            const double c115 = c114 * c35;
            const double c116 = std::pow(c38, 2);
            const double c117 = c109 / c38 - c115 / c116;
            const double c118 = c8 * c117;
            const double c119 = c32 * c40;
            const double c120 = c9 * c104 + c119;
            const double c121 = c106 * c41;
            const double c122 = c118 / c1 - c119 / c34 - ( c120 / c34 - c121 / c108) ;
            const double c123 = c6 * c122 + c112;
            const double c124 = 2. * c10 * c42;
            const double c125 = c124 * c43;
            const double c126 = std::pow(c44, 2);
            const double c127 = c111 / c10 - c112 / c44 - ( c123 / c44 - c125 / c126) ;
            const double c128 = c32 * c45 + c11 * c104 + c45 * c32 + c1 * c127;
            const double c129 = attenuation(2, c15);
            const double c130 = c129 * c51;
            const double c131 = 2. * c49;
            const double c132 = c131 * c45;
            const double c133 = std::pow(c48, 2);
            const double c134 = c127 / c48 - c132 / c133;
            const double c135 = -0.33333333333333333333 * -1.33333333333333333333 * std::pow(rhoa, -2.33333333333333333333);
            const double c136 = 0.043883650844157594573 * ( c49 * c50 + c14 * c134 + c50 * c49 + c13 * c135) ;
            const double c137 = c51 * c130 + c47 * c136;
            const double c138 =  - c32 * c75;
            const double c139 = c138 / c34;
            const double c140 = 2. * ( c35 * c76 + c4 * c139) ;
            const double c141 = 0.0042 * c140;
            const double c142 = c82 * c37;
            const double c143 = c77 / c113;
            const double c144 = c143 * c35;
            const double c145 = c139 / c38 - c144 / c116;
            const double c146 = c39 * c80 + c8 * c145;
            const double c147 = c32 * c81;
            const double c148 = c146 / c1 - c147 / c34;
            const double c149 = c6 * c148 + c42 * c78;
            const double c150 = 2. * c10 * c82;
            const double c151 = c150 * c43;
            const double c152 = c141 / c10 - c142 / c44 - ( c149 / c44 - c151 / c126) ;
            const double c153 = c32 * c84 + c1 * c152;
            const double c154 = c129 * c87;
            const double c155 = 2. * c86;
            const double c156 = c155 * c45;
            const double c157 = c152 / c48 - c156 / c133;
            const double c158 = 0.043883650844157594573 * ( c14 * c157 + c50 * c86) ;
            const double c159 = c51 * c154 + c47 * c158;
            const double c160 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c161 =  - c18 * c160;
            const double c162 = 2. * c17 * c53;
            const double c163 = c162 * c54;
            const double c164 = std::pow(c55, 2);
            const double c165 = c161 / c55 - c163 / c164;
            const double c166 = 2. * ( std::pow(c56, 2) + c19 * c165) ;
            const double c167 = 0.0042 * c166;
            const double c168 = c63 * c58;
            const double c169 = 2. * c59;
            const double c170 = c57 / c169;
            const double c171 = c170 * c56;
            const double c172 = std::pow(c59, 2);
            const double c173 = c165 / c59 - c171 / c172;
            const double c174 = c23 * c173;
            const double c175 = c53 * c61;
            const double c176 = c24 * c160 + c175;
            const double c177 = c162 * c62;
            const double c178 = c174 / c17 - c175 / c55 - ( c176 / c55 - c177 / c164) ;
            const double c179 = c21 * c178 + c168;
            const double c180 = 2. * c25 * c63;
            const double c181 = c180 * c64;
            const double c182 = std::pow(c65, 2);
            const double c183 = c167 / c25 - c168 / c65 - ( c179 / c65 - c181 / c182) ;
            const double c184 = c53 * c66 + c26 * c160 + c66 * c53 + c17 * c183;
            const double c185 = attenuation(2, c30);
            const double c186 = c185 * c72;
            const double c187 = 2. * c70;
            const double c188 = c187 * c66;
            const double c189 = std::pow(c69, 2);
            const double c190 = c183 / c69 - c188 / c189;
            const double c191 = -0.33333333333333333333 * -1.33333333333333333333 * std::pow(rhob, -2.33333333333333333333);
            const double c192 = 0.043883650844157594573 * ( c70 * c71 + c29 * c190 + c71 * c70 + c28 * c191) ;
            const double c193 = c72 * c186 + c68 * c192;
            const double c194 =  - c53 * c90;
            const double c195 = c194 / c55;
            const double c196 = 2. * ( c56 * c91 + c19 * c195) ;
            const double c197 = 0.0042 * c196;
            const double c198 = c97 * c58;
            const double c199 = c92 / c169;
            const double c200 = c199 * c56;
            const double c201 = c195 / c59 - c200 / c172;
            const double c202 = c60 * c95 + c23 * c201;
            const double c203 = c53 * c96;
            const double c204 = c202 / c17 - c203 / c55;
            const double c205 = c21 * c204 + c63 * c93;
            const double c206 = 2. * c25 * c97;
            const double c207 = c206 * c64;
            const double c208 = c197 / c25 - c198 / c65 - ( c205 / c65 - c207 / c182) ;
            const double c209 = c53 * c99 + c17 * c208;
            const double c210 = c185 * c102;
            const double c211 = 2. * c101;
            const double c212 = c211 * c66;
            const double c213 = c208 / c69 - c212 / c189;
            const double c214 = 0.043883650844157594573 * ( c29 * c213 + c71 * c101) ;
            const double c215 = c72 * c210 + c68 * c214;
            const double c216 = 2. * c75;
            const double c217 =  - c216;
            const double c218 = std::pow(c74, 2);
            const double c219 = c217 / c218;
            const double c220 = c219 / c1;
            const double c221 = 2. * ( std::pow(c76, 2) + c4 * c220) ;
            const double c222 = 0.0042 * c221;
            const double c223 = c82 * c78;
            const double c224 = c143 * c76;
            const double c225 = c220 / c38 - c224 / c116;
            const double c226 = 0.0252 * c219;
            const double c227 = c79 * c80 + c8 * c225 + c80 * c79 + c7 * c226;
            const double c228 = c227 / c1;
            const double c229 = c6 * c228 + c223;
            const double c230 = c150 * c83;
            const double c231 = c222 / c10 - c223 / c44 - ( c229 / c44 - c230 / c126) ;
            const double c232 = c1 * c231;
            const double c233 = c155 * c84;
            const double c234 = c231 / c48 - c233 / c133;
            const double c235 = 0.043883650844157594573 * c14 * c234;
            const double c236 = c87 * c154 + c47 * c235;
            const double c237 = 2. * c90;
            const double c238 =  - c237;
            const double c239 = std::pow(c89, 2);
            const double c240 = c238 / c239;
            const double c241 = c240 / c17;
            const double c242 = 2. * ( std::pow(c91, 2) + c19 * c241) ;
            const double c243 = 0.0042 * c242;
            const double c244 = c97 * c93;
            const double c245 = c199 * c91;
            const double c246 = c241 / c59 - c245 / c172;
            const double c247 = 0.0252 * c240;
            const double c248 = c94 * c95 + c23 * c246 + c95 * c94 + c22 * c247;
            const double c249 = c248 / c17;
            const double c250 = c21 * c249 + c244;
            const double c251 = c206 * c98;
            const double c252 = c243 / c25 - c244 / c65 - ( c250 / c65 - c251 / c182) ;
            const double c253 = c17 * c252;
            const double c254 = c211 * c99;
            const double c255 = c252 / c69 - c254 / c189;
            const double c256 = 0.043883650844157594573 * c29 * c255;
            const double c257 = c102 * c210 + c68 * c256;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c46 * c52 + c16 * c128 + c52 * c46 + c12 * c137)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c46 * c88 + c16 * c153 + c52 * c85 + c12 * c159)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c67 * c73 + c31 * c184 + c73 * c67 + c27 * c193)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c67 * c103 + c31 * c209 + c73 * c100 + c27 * c215)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c85 * c88 + c16 * c232 + c88 * c85 + c12 * c236)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c100 * c103 + c31 * c253 + c103 * c100 + c27 * c257)  : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c258 = c52 * c128;
            const double c259 = c46 * c137;
            const double c260 = c45 * c104;
            const double c261 = c32 * c127;
            const double c262 = 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666);
            const double c263 = c106 * c105;
            const double c264 = 2. * ( std::pow(c32, 2) + c1 * c104) ;
            const double c265 = 2. * c34 * c106;
            const double c266 = std::pow(c108, 2);
            const double c267 = (  - c3 * c262)  / c34 - c263 / c108 - ( ( c33 * c264 + c263)  / c108 - ( c265 * c107)  / c266) ;
            const double c268 = c42 * c111;
            const double c269 = c37 * c122 + c268;
            const double c270 = c114 * c109;
            const double c271 = std::pow(c113, 2);
            const double c272 = std::pow(c116, 2);
            const double c273 = c32 * c118;
            const double c274 = c40 * c104 + c273;
            const double c275 = c106 * c120;
            const double c276 = c124 * c123;
            const double c277 = std::pow(c126, 2);
            const double c278 = ( 0.0042 * 2. * ( 2. * c35 * c109 + c109 * c35 + c4 * c267) )  / c10 - c268 / c44 - ( c269 / c44 - ( c124 * c112)  / c126)  - ( ( c122 * c37 + c6 * ( ( c8 * ( c267 / c38 - c270 / c116 - ( ( c35 * ( c110 / c113 - ( 2. * c114 * c36)  / c271)  + c270)  / c116 - ( 2. * c38 * c114 * c115)  / c272) ) )  / c1 - c273 / c34 - ( c274 / c34 - ( c106 * c119)  / c108)  - ( ( c104 * c40 + c9 * c262 + c274)  / c34 - c275 / c108 - ( ( c41 * c264 + c275)  / c108 - ( c265 * c121)  / c266) ) )  + c269)  / c44 - c276 / c126 - ( ( c43 * 2. * ( std::pow(c42, 2) + c10 * c122)  + c276)  / c126 - ( 2. * c44 * c124 * c125)  / c277) ) ;
            const double c279 = attenuation(3, c15);
            const double c280 = c50 * c134;
            const double c281 = c49 * c135;
            const double c282 = c131 * c127;
            const double c283 = std::pow(c133, 2);
            const double c284 = c52 * c153;
            const double c285 = c46 * c159;
            const double c286 = c32 * c152;
            const double c287 = (  - c104 * c75)  / c34 - ( c106 * c138)  / c108;
            const double c288 = c37 * c148 + c42 * c141;
            const double c289 = 2. * c143;
            const double c290 = 2. * c38 * c143;
            const double c291 = c32 * c146;
            const double c292 = 2. * c44 * c150;
            const double c293 = ( 0.0042 * 2. * ( 2. * c35 * c139 + c109 * c76 + c4 * c287) )  / c10 - ( c82 * c111)  / c44 - ( c288 / c44 - ( c150 * c112)  / c126)  - ( ( c122 * c78 + c6 * ( ( c117 * c80 + c8 * ( c287 / c38 - ( c143 * c109)  / c116 - ( ( c35 * ( c140 / c113 - ( c289 * c36)  / c271)  + c114 * c139)  / c116 - ( c290 * c115)  / c272) ) )  / c1 - c291 / c34 - ( ( c104 * c81 + c291)  / c34 - ( c106 * c147)  / c108) )  + c288)  / c44 - ( c150 * c123)  / c126 - ( ( c43 * 2. * ( c42 * c82 + c10 * c148)  + c124 * c149)  / c126 - ( c292 * c125)  / c277) ) ;
            const double c294 = c279 * c87;
            const double c295 = c50 * c157;
            const double c296 = 2. * c48 * c155;
            const double c297 = (  - c32 * c219)  / c34;
            const double c298 = c82 * c141;
            const double c299 = c143 * c139;
            const double c300 = c221 / c113 - ( c289 * c77)  / c271;
            const double c301 = c150 * c149;
            const double c302 = 2. * ( std::pow(c82, 2) + c10 * c228) ;
            const double c303 = ( 0.0042 * 2. * ( c76 * c139 + c35 * c220 + c139 * c76 + c4 * c297) )  / c10 - c298 / c44 - ( ( c37 * c228 + c298)  / c44 - ( c150 * c142)  / c126)  - ( ( c148 * c78 + c6 * ( ( c80 * c145 + c39 * c226 + c145 * c80 + c8 * ( c297 / c38 - c299 / c116 - ( ( c35 * c300 + c299)  / c116 - ( c290 * c144)  / c272) ) )  / c1 - ( c32 * c227)  / c34)  + c78 * c148 + c42 * c222)  / c44 - c301 / c126 - ( ( c43 * c302 + c301)  / c126 - ( c292 * c151)  / c277) ) ;
            const double c304 = c87 * c294 + c129 * c235;
            const double c305 = c155 * c152;
            const double c306 = 2. * c234;
            const double c307 = c73 * c184;
            const double c308 = c67 * c193;
            const double c309 = c66 * c160;
            const double c310 = c53 * c183;
            const double c311 = 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666);
            const double c312 = c162 * c161;
            const double c313 = 2. * ( std::pow(c53, 2) + c17 * c160) ;
            const double c314 = 2. * c55 * c162;
            const double c315 = std::pow(c164, 2);
            const double c316 = (  - c18 * c311)  / c55 - c312 / c164 - ( ( c54 * c313 + c312)  / c164 - ( c314 * c163)  / c315) ;
            const double c317 = c63 * c167;
            const double c318 = c58 * c178 + c317;
            const double c319 = c170 * c165;
            const double c320 = std::pow(c169, 2);
            const double c321 = std::pow(c172, 2);
            const double c322 = c53 * c174;
            const double c323 = c61 * c160 + c322;
            const double c324 = c162 * c176;
            const double c325 = c180 * c179;
            const double c326 = std::pow(c182, 2);
            const double c327 = ( 0.0042 * 2. * ( 2. * c56 * c165 + c165 * c56 + c19 * c316) )  / c25 - c317 / c65 - ( c318 / c65 - ( c180 * c168)  / c182)  - ( ( c178 * c58 + c21 * ( ( c23 * ( c316 / c59 - c319 / c172 - ( ( c56 * ( c166 / c169 - ( 2. * c170 * c57)  / c320)  + c319)  / c172 - ( 2. * c59 * c170 * c171)  / c321) ) )  / c17 - c322 / c55 - ( c323 / c55 - ( c162 * c175)  / c164)  - ( ( c160 * c61 + c24 * c311 + c323)  / c55 - c324 / c164 - ( ( c62 * c313 + c324)  / c164 - ( c314 * c177)  / c315) ) )  + c318)  / c65 - c325 / c182 - ( ( c64 * 2. * ( std::pow(c63, 2) + c25 * c178)  + c325)  / c182 - ( 2. * c65 * c180 * c181)  / c326) ) ;
            const double c328 = attenuation(3, c30);
            const double c329 = c71 * c190;
            const double c330 = c70 * c191;
            const double c331 = c187 * c183;
            const double c332 = std::pow(c189, 2);
            const double c333 = c73 * c209;
            const double c334 = c67 * c215;
            const double c335 = c53 * c208;
            const double c336 = (  - c160 * c90)  / c55 - ( c162 * c194)  / c164;
            const double c337 = c58 * c204 + c63 * c197;
            const double c338 = 2. * c199;
            const double c339 = 2. * c59 * c199;
            const double c340 = c53 * c202;
            const double c341 = 2. * c65 * c206;
            const double c342 = ( 0.0042 * 2. * ( 2. * c56 * c195 + c165 * c91 + c19 * c336) )  / c25 - ( c97 * c167)  / c65 - ( c337 / c65 - ( c206 * c168)  / c182)  - ( ( c178 * c93 + c21 * ( ( c173 * c95 + c23 * ( c336 / c59 - ( c199 * c165)  / c172 - ( ( c56 * ( c196 / c169 - ( c338 * c57)  / c320)  + c170 * c195)  / c172 - ( c339 * c171)  / c321) ) )  / c17 - c340 / c55 - ( ( c160 * c96 + c340)  / c55 - ( c162 * c203)  / c164) )  + c337)  / c65 - ( c206 * c179)  / c182 - ( ( c64 * 2. * ( c63 * c97 + c25 * c204)  + c180 * c205)  / c182 - ( c341 * c181)  / c326) ) ;
            const double c343 = c328 * c102;
            const double c344 = c71 * c213;
            const double c345 = 2. * c69 * c211;
            const double c346 = (  - c53 * c240)  / c55;
            const double c347 = c97 * c197;
            const double c348 = c199 * c195;
            const double c349 = c242 / c169 - ( c338 * c92)  / c320;
            const double c350 = c206 * c205;
            const double c351 = 2. * ( std::pow(c97, 2) + c25 * c249) ;
            const double c352 = ( 0.0042 * 2. * ( c91 * c195 + c56 * c241 + c195 * c91 + c19 * c346) )  / c25 - c347 / c65 - ( ( c58 * c249 + c347)  / c65 - ( c206 * c198)  / c182)  - ( ( c204 * c93 + c21 * ( ( c95 * c201 + c60 * c247 + c201 * c95 + c23 * ( c346 / c59 - c348 / c172 - ( ( c56 * c349 + c348)  / c172 - ( c339 * c200)  / c321) ) )  / c17 - ( c53 * c248)  / c55)  + c93 * c204 + c63 * c243)  / c65 - c350 / c182 - ( ( c64 * c351 + c350)  / c182 - ( c341 * c207)  / c326) ) ;
            const double c353 = c102 * c343 + c185 * c256;
            const double c354 = c211 * c208;
            const double c355 = 2. * c255;
            const double c356 = c88 * c232;
            const double c357 = c85 * c236;
            const double c358 = (  - 2. * c219)  / c218 - ( 2. * c74 * c216 * c217)  / std::pow(c218, 2);
            const double c359 = c358 / c1;
            const double c360 = c82 * c222;
            const double c361 = c78 * c228 + c360;
            const double c362 = c80 * c225;
            const double c363 = c79 * c226;
            const double c364 = c143 * c220;
            const double c365 = c150 * c229;
            const double c366 = ( 0.0042 * 2. * ( 2. * c76 * c220 + c220 * c76 + c4 * c359) )  / c10 - c360 / c44 - ( c361 / c44 - ( c150 * c223)  / c126)  - ( ( c228 * c78 + c6 * ( c362 + c363 + c225 * c80 + c8 * ( c359 / c38 - c364 / c116 - ( ( c76 * c300 + c364)  / c116 - ( c290 * c224)  / c272) )  + c363 + c362 + c226 * c79 + c7 * 0.0252 * c358)  / c1 + c361)  / c44 - c365 / c126 - ( ( c83 * c302 + c365)  / c126 - ( c292 * c230)  / c277) ) ;
            const double c367 = c155 * c231;
            const double c368 = c103 * c253;
            const double c369 = c100 * c257;
            const double c370 = (  - 2. * c240)  / c239 - ( 2. * c89 * c237 * c238)  / std::pow(c239, 2);
            const double c371 = c370 / c17;
            const double c372 = c97 * c243;
            const double c373 = c93 * c249 + c372;
            const double c374 = c95 * c246;
            const double c375 = c94 * c247;
            const double c376 = c199 * c241;
            const double c377 = c206 * c250;
            const double c378 = ( 0.0042 * 2. * ( 2. * c91 * c241 + c241 * c91 + c19 * c371) )  / c25 - c372 / c65 - ( c373 / c65 - ( c206 * c244)  / c182)  - ( ( c249 * c93 + c21 * ( c374 + c375 + c246 * c95 + c23 * ( c371 / c59 - c376 / c172 - ( ( c91 * c349 + c376)  / c172 - ( c339 * c245)  / c321) )  + c375 + c374 + c247 * c94 + c22 * 0.0252 * c370)  / c17 + c373)  / c65 - c377 / c182 - ( ( c98 * c351 + c377)  / c182 - ( c341 * c251)  / c326) ) ;
            const double c379 = c211 * c252;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c258 + c259 + c128 * c52 + c16 * ( c260 + c261 + c104 * c45 + c11 * c262 + c261 + c260 + c127 * c32 + c1 * c278)  + c259 + c258 + c137 * c46 + c12 * ( c130 * c136 + c51 * ( c51 * c279 * c51 + c129 * c136)  + c136 * c130 + c47 * 0.043883650844157594573 * ( c280 + c281 + c134 * c50 + c14 * ( c278 / c48 - c282 / c133 - ( ( c45 * 2. * c134 + c282)  / c133 - ( 2. * c48 * c131 * c132)  / c283) )  + c281 + c280 + c135 * c49 + c13 * -0.33333333333333333333 * -1.33333333333333333333 * -2.33333333333333333333 * std::pow(rhoa, -3.33333333333333333333)) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c284 + c285 + c128 * c88 + c16 * ( c286 + c104 * c84 + c286 + c1 * c293)  + c285 + c284 + c137 * c85 + c12 * ( c130 * c158 + c51 * ( c51 * c294 + c129 * c158)  + c136 * c154 + c47 * 0.043883650844157594573 * ( c295 + c14 * ( c293 / c48 - ( c155 * c127)  / c133 - ( ( c45 * 2. * c157 + c131 * c152)  / c133 - ( c296 * c132)  / c283) )  + c295 + c135 * c86) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c88 * c153 + c46 * c236 + c153 * c88 + c16 * ( c32 * c231 + c1 * c303)  + c85 * c159 + c52 * c232 + c159 * c85 + c12 * ( c154 * c158 + c51 * c304 + c158 * c154 + c47 * 0.043883650844157594573 * ( c14 * ( c303 / c48 - c305 / c133 - ( ( c45 * c306 + c305)  / c133 - ( c296 * c156)  / c283) )  + c50 * c234) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c307 + c308 + c184 * c73 + c31 * ( c309 + c310 + c160 * c66 + c26 * c311 + c310 + c309 + c183 * c53 + c17 * c327)  + c308 + c307 + c193 * c67 + c27 * ( c186 * c192 + c72 * ( c72 * c328 * c72 + c185 * c192)  + c192 * c186 + c68 * 0.043883650844157594573 * ( c329 + c330 + c190 * c71 + c29 * ( c327 / c69 - c331 / c189 - ( ( c66 * 2. * c190 + c331)  / c189 - ( 2. * c69 * c187 * c188)  / c332) )  + c330 + c329 + c191 * c70 + c28 * -0.33333333333333333333 * -1.33333333333333333333 * -2.33333333333333333333 * std::pow(rhob, -3.33333333333333333333)) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c333 + c334 + c184 * c103 + c31 * ( c335 + c160 * c99 + c335 + c17 * c342)  + c334 + c333 + c193 * c100 + c27 * ( c186 * c214 + c72 * ( c72 * c343 + c185 * c214)  + c192 * c210 + c68 * 0.043883650844157594573 * ( c344 + c29 * ( c342 / c69 - ( c211 * c183)  / c189 - ( ( c66 * 2. * c213 + c187 * c208)  / c189 - ( c345 * c188)  / c332) )  + c344 + c191 * c101) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c103 * c209 + c67 * c257 + c209 * c103 + c31 * ( c53 * c252 + c17 * c352)  + c100 * c215 + c73 * c253 + c215 * c100 + c27 * ( c210 * c214 + c72 * c353 + c214 * c210 + c68 * 0.043883650844157594573 * ( c29 * ( c352 / c69 - c354 / c189 - ( ( c66 * c355 + c354)  / c189 - ( c345 * c212)  / c332) )  + c71 * c255) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - ( c356 + c357 + c232 * c88 + c16 * c1 * c366 + c357 + c356 + c236 * c85 + c12 * ( c154 * c235 + c87 * c304 + c235 * c154 + c47 * 0.043883650844157594573 * c14 * ( c366 / c48 - c367 / c133 - ( ( c84 * c306 + c367)  / c133 - ( c296 * c233)  / c283) ) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - ( c368 + c369 + c253 * c103 + c31 * c17 * c378 + c369 + c368 + c257 * c100 + c27 * ( c210 * c256 + c102 * c353 + c256 * c210 + c68 * 0.043883650844157594573 * c29 * ( c378 / c69 - c379 / c189 - ( ( c99 * c355 + c379)  / c189 - ( c345 * c254)  / c332) ) ) )  : 0.);


            return result;
        }
    }
}

