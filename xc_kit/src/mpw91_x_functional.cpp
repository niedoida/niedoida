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
        XCFunctionalData mpw91_x_functional(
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

            const double c1 = std::pow(6. / Pi, 0.33333333333333333333);
            const double c2 = std::pow(rhoa, 1.33333333333333333333);
            const double c3 = std::pow(rhob, 1.33333333333333333333);
            const double c4 = std::sqrt(gammaaa);
            const double c5 = c4 / c2;
            const double c6 = std::pow(c5, 2);
            const double c7 = 0.00426 - 5. * std::pow(36. * Pi, -1.66666666666666666666);
            const double c8 = c7 * c6;
            const double c9 = std::exp( - 1.6455 * c6);
            const double c10 = std::pow(c5, 3.72);
            const double c11 = 0.00426 * c6 - c8 * c9 - 0.000001 * c10;
            const double c12 = std::asinh(c5);
            const double c13 = 0.02556 * c4;
            const double c14 = c12 * c13;
            const double c15 = std::pow(4. * Pi, 0.33333333333333333333);
            const double c16 = std::pow(3., 1.33333333333333333333);
            const double c17 = c14 / c2 + ( 0.2e-5 * c10 * c15)  / c16 + 1.;
            const double c18 = std::pow(c17, -1);
            const double c19 = c11 * c18;
            const double c20 = std::sqrt(gammabb);
            const double c21 = c20 / c3;
            const double c22 = std::pow(c21, 2);
            const double c23 = c7 * c22;
            const double c24 = std::exp( - 1.6455 * c22);
            const double c25 = std::pow(c21, 3.72);
            const double c26 = 0.00426 * c22 - c23 * c24 - 0.000001 * c25;
            const double c27 = std::asinh(c21);
            const double c28 = 0.02556 * c20;
            const double c29 = c27 * c28;
            const double c30 = c29 / c3 + ( 0.2e-5 * c25 * c15)  / c16 + 1.;
            const double c31 = std::pow(c30, -1);
            const double c32 = c26 * c31;
            result.e =  - ( 0.75 * c1 * ( c2 + c3)  + (rhoa >= eps ? c2 * c19 : 0.) + (rhob >= eps ? c3 * c32 : 0.)) ;


            if (n < 1)
                return result;

            // First derivatives

            const double c33 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c34 =  - c33 * c4;
            const double c35 = std::pow(c2, 2);
            const double c36 = c34 / c35;
            const double c37 = 2. * c5 * c36;
            const double c38 = c7 * c37;
            const double c39 =  - 1.6455 * c37;
            const double c40 = c9 * c39;
            const double c41 = std::pow(c5, 2.72);
            const double c42 = 3.72 * c41 * c36;
            const double c43 = 0.00426 * c37 - ( c9 * c38 + c8 * c40)  - 0.1e-5 * c42;
            const double c44 = std::pow(c17, -2);
            const double c45 = std::sqrt(c6 + 1.);
            const double c46 = c36 / c45;
            const double c47 = c13 * c46;
            const double c48 = c33 * c14;
            const double c49 = c47 / c2 - c48 / c35 + ( 0.2e-5 * c15 * c42)  / c16;
            const double c50 =  - c44 * c49;
            const double c51 = c18 * c43 + c11 * c50;
            const double c52 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c53 =  - c52 * c20;
            const double c54 = std::pow(c3, 2);
            const double c55 = c53 / c54;
            const double c56 = 2. * c21 * c55;
            const double c57 = c7 * c56;
            const double c58 =  - 1.6455 * c56;
            const double c59 = c24 * c58;
            const double c60 = std::pow(c21, 2.72);
            const double c61 = 3.72 * c60 * c55;
            const double c62 = 0.00426 * c56 - ( c24 * c57 + c23 * c59)  - 0.1e-5 * c61;
            const double c63 = std::pow(c30, -2);
            const double c64 = std::sqrt(c22 + 1.);
            const double c65 = c55 / c64;
            const double c66 = c28 * c65;
            const double c67 = c52 * c29;
            const double c68 = c66 / c3 - c67 / c54 + ( 0.2e-5 * c15 * c61)  / c16;
            const double c69 =  - c63 * c68;
            const double c70 = c31 * c62 + c26 * c69;
            const double c71 = 2. * c4;
            const double c72 = 1. / c71;
            const double c73 = c72 / c2;
            const double c74 = 2. * c5 * c73;
            const double c75 = c7 * c74;
            const double c76 =  - 1.6455 * c74;
            const double c77 = c9 * c76;
            const double c78 = 3.72 * c41 * c73;
            const double c79 = 0.00426 * c74 - ( c9 * c75 + c8 * c77)  - 0.1e-5 * c78;
            const double c80 = c73 / c45;
            const double c81 = 0.02556 * c72;
            const double c82 = c13 * c80 + c12 * c81;
            const double c83 = c82 / c2 + ( 0.2e-5 * c15 * c78)  / c16;
            const double c84 =  - c44 * c83;
            const double c85 = c18 * c79 + c11 * c84;
            const double c86 = 2. * c20;
            const double c87 = 1. / c86;
            const double c88 = c87 / c3;
            const double c89 = 2. * c21 * c88;
            const double c90 = c7 * c89;
            const double c91 =  - 1.6455 * c89;
            const double c92 = c24 * c91;
            const double c93 = 3.72 * c60 * c88;
            const double c94 = 0.00426 * c89 - ( c24 * c90 + c23 * c92)  - 0.1e-5 * c93;
            const double c95 = c88 / c64;
            const double c96 = 0.02556 * c87;
            const double c97 = c28 * c95 + c27 * c96;
            const double c98 = c97 / c3 + ( 0.2e-5 * c15 * c93)  / c16;
            const double c99 =  - c63 * c98;
            const double c100 = c31 * c94 + c26 * c99;
            if (rhoa >= eps)
                result.de_dra =  - ( 0.75 * c1 * c33 + (rhoa >= eps ? c19 * c33 + c2 * c51 : 0.)) ;
            if (rhob >= eps)
                result.de_drb =  - ( 0.75 * c1 * c52 + (rhob >= eps ? c32 * c52 + c3 * c70 : 0.)) ;
            if (gammaaa >= eps_gamma)
                result.de_dgaa =  - (rhoa >= eps ? c2 * c85 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb =  - (rhob >= eps ? c3 * c100 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c101 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c102 =  - c4 * c101;
            const double c103 = 2. * c2 * c33;
            const double c104 = c103 * c34;
            const double c105 = std::pow(c35, 2);
            const double c106 = c102 / c35 - c104 / c105;
            const double c107 = 2. * ( std::pow(c36, 2) + c5 * c106) ;
            const double c108 = c7 * c107;
            const double c109 =  - 1.6455 * c107;
            const double c110 = c39 * c40 + c9 * c109;
            const double c111 = std::pow(c5, 1.72);
            const double c112 = 2.72 * c111 * c36;
            const double c113 = 3.72 * ( c36 * c112 + c41 * c106) ;
            const double c114 = 0.00426 * c107 - ( c38 * c40 + c9 * c108 + c40 * c38 + c8 * c110)  - 0.1e-5 * c113;
            const double c115 = std::pow(c17, -3);
            const double c116 = -2. * c115 * c49;
            const double c117 = 2. * c45;
            const double c118 = c37 / c117;
            const double c119 = c118 * c36;
            const double c120 = std::pow(c45, 2);
            const double c121 = c106 / c45 - c119 / c120;
            const double c122 = c13 * c121;
            const double c123 = c33 * c47;
            const double c124 = c14 * c101 + c123;
            const double c125 = c103 * c48;
            const double c126 = c122 / c2 - c123 / c35 - ( c124 / c35 - c125 / c105)  + ( 0.2e-5 * c15 * c113)  / c16;
            const double c127 =  - ( c49 * c116 + c44 * c126) ;
            const double c128 = c43 * c50 + c18 * c114 + c50 * c43 + c11 * c127;
            const double c129 =  - c33 * c72;
            const double c130 = c129 / c35;
            const double c131 = 2. * ( c36 * c73 + c5 * c130) ;
            const double c132 = c7 * c131;
            const double c133 =  - 1.6455 * c131;
            const double c134 = c39 * c77 + c9 * c133;
            const double c135 = 2.72 * c111 * c73;
            const double c136 = 3.72 * ( c36 * c135 + c41 * c130) ;
            const double c137 = 0.00426 * c131 - ( c38 * c77 + c9 * c132 + c40 * c75 + c8 * c134)  - 0.1e-5 * c136;
            const double c138 = -2. * c115 * c83;
            const double c139 = c74 / c117;
            const double c140 = c139 * c36;
            const double c141 = c130 / c45 - c140 / c120;
            const double c142 = c46 * c81 + c13 * c141;
            const double c143 = c33 * c82;
            const double c144 = c142 / c2 - c143 / c35 + ( 0.2e-5 * c15 * c136)  / c16;
            const double c145 =  - ( c49 * c138 + c44 * c144) ;
            const double c146 = c43 * c84 + c18 * c137 + c50 * c79 + c11 * c145;
            const double c147 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c148 =  - c20 * c147;
            const double c149 = 2. * c3 * c52;
            const double c150 = c149 * c53;
            const double c151 = std::pow(c54, 2);
            const double c152 = c148 / c54 - c150 / c151;
            const double c153 = 2. * ( std::pow(c55, 2) + c21 * c152) ;
            const double c154 = c7 * c153;
            const double c155 =  - 1.6455 * c153;
            const double c156 = c58 * c59 + c24 * c155;
            const double c157 = std::pow(c21, 1.72);
            const double c158 = 2.72 * c157 * c55;
            const double c159 = 3.72 * ( c55 * c158 + c60 * c152) ;
            const double c160 = 0.00426 * c153 - ( c57 * c59 + c24 * c154 + c59 * c57 + c23 * c156)  - 0.1e-5 * c159;
            const double c161 = std::pow(c30, -3);
            const double c162 = -2. * c161 * c68;
            const double c163 = 2. * c64;
            const double c164 = c56 / c163;
            const double c165 = c164 * c55;
            const double c166 = std::pow(c64, 2);
            const double c167 = c152 / c64 - c165 / c166;
            const double c168 = c28 * c167;
            const double c169 = c52 * c66;
            const double c170 = c29 * c147 + c169;
            const double c171 = c149 * c67;
            const double c172 = c168 / c3 - c169 / c54 - ( c170 / c54 - c171 / c151)  + ( 0.2e-5 * c15 * c159)  / c16;
            const double c173 =  - ( c68 * c162 + c63 * c172) ;
            const double c174 = c62 * c69 + c31 * c160 + c69 * c62 + c26 * c173;
            const double c175 =  - c52 * c87;
            const double c176 = c175 / c54;
            const double c177 = 2. * ( c55 * c88 + c21 * c176) ;
            const double c178 = c7 * c177;
            const double c179 =  - 1.6455 * c177;
            const double c180 = c58 * c92 + c24 * c179;
            const double c181 = 2.72 * c157 * c88;
            const double c182 = 3.72 * ( c55 * c181 + c60 * c176) ;
            const double c183 = 0.00426 * c177 - ( c57 * c92 + c24 * c178 + c59 * c90 + c23 * c180)  - 0.1e-5 * c182;
            const double c184 = -2. * c161 * c98;
            const double c185 = c89 / c163;
            const double c186 = c185 * c55;
            const double c187 = c176 / c64 - c186 / c166;
            const double c188 = c65 * c96 + c28 * c187;
            const double c189 = c52 * c97;
            const double c190 = c188 / c3 - c189 / c54 + ( 0.2e-5 * c15 * c182)  / c16;
            const double c191 =  - ( c68 * c184 + c63 * c190) ;
            const double c192 = c62 * c99 + c31 * c183 + c69 * c94 + c26 * c191;
            const double c193 = 2. * c72;
            const double c194 =  - c193;
            const double c195 = std::pow(c71, 2);
            const double c196 = c194 / c195;
            const double c197 = c196 / c2;
            const double c198 = 2. * ( std::pow(c73, 2) + c5 * c197) ;
            const double c199 = c7 * c198;
            const double c200 =  - 1.6455 * c198;
            const double c201 = c76 * c77 + c9 * c200;
            const double c202 = 3.72 * ( c73 * c135 + c41 * c197) ;
            const double c203 = 0.00426 * c198 - ( c75 * c77 + c9 * c199 + c77 * c75 + c8 * c201)  - 0.1e-5 * c202;
            const double c204 = c139 * c73;
            const double c205 = c197 / c45 - c204 / c120;
            const double c206 = 0.02556 * c196;
            const double c207 = c80 * c81 + c13 * c205 + c81 * c80 + c12 * c206;
            const double c208 = c207 / c2 + ( 0.2e-5 * c15 * c202)  / c16;
            const double c209 =  - ( c83 * c138 + c44 * c208) ;
            const double c210 = c79 * c84 + c18 * c203 + c84 * c79 + c11 * c209;
            const double c211 = 2. * c87;
            const double c212 =  - c211;
            const double c213 = std::pow(c86, 2);
            const double c214 = c212 / c213;
            const double c215 = c214 / c3;
            const double c216 = 2. * ( std::pow(c88, 2) + c21 * c215) ;
            const double c217 = c7 * c216;
            const double c218 =  - 1.6455 * c216;
            const double c219 = c91 * c92 + c24 * c218;
            const double c220 = 3.72 * ( c88 * c181 + c60 * c215) ;
            const double c221 = 0.00426 * c216 - ( c90 * c92 + c24 * c217 + c92 * c90 + c23 * c219)  - 0.1e-5 * c220;
            const double c222 = c185 * c88;
            const double c223 = c215 / c64 - c222 / c166;
            const double c224 = 0.02556 * c214;
            const double c225 = c95 * c96 + c28 * c223 + c96 * c95 + c27 * c224;
            const double c226 = c225 / c3 + ( 0.2e-5 * c15 * c220)  / c16;
            const double c227 =  - ( c98 * c184 + c63 * c226) ;
            const double c228 = c94 * c99 + c31 * c221 + c99 * c94 + c26 * c227;
            if (rhoa >= eps)
                result.d2e_drara =  - ( 0.75 * c1 * c101 + (rhoa >= eps ? c33 * c51 + c19 * c101 + c51 * c33 + c2 * c128 : 0.)) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa =  - (rhoa >= eps ? c33 * c85 + c2 * c146 : 0.);
            if (rhob >= eps)
                result.d2e_drbrb =  - ( 0.75 * c1 * c147 + (rhob >= eps ? c52 * c70 + c32 * c147 + c70 * c52 + c3 * c174 : 0.)) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb =  - (rhob >= eps ? c52 * c100 + c3 * c192 : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa =  - (rhoa >= eps ? c2 * c210 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb =  - (rhob >= eps ? c3 * c228 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c229 = 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666);
            const double c230 = c51 * c101;
            const double c231 = c33 * c128;
            const double c232 = c50 * c114;
            const double c233 = c43 * c127;
            const double c234 = c103 * c102;
            const double c235 = 2. * ( std::pow(c33, 2) + c2 * c101) ;
            const double c236 = 2. * c35 * c103;
            const double c237 = std::pow(c105, 2);
            const double c238 = (  - c4 * c229)  / c35 - c234 / c105 - ( ( c34 * c235 + c234)  / c105 - ( c236 * c104)  / c237) ;
            const double c239 = 2. * ( 2. * c36 * c106 + c106 * c36 + c5 * c238) ;
            const double c240 = c40 * c108;
            const double c241 = c38 * c110;
            const double c242 = std::pow(c5, 0.72);
            const double c243 = 3.72 * ( c112 * c106 + c36 * 2.72 * ( c36 * 1.72 * c242 * c36 + c111 * c106)  + c106 * c112 + c41 * c238) ;
            const double c244 = std::pow(c17, -4);
            const double c245 = c118 * c106;
            const double c246 = std::pow(c117, 2);
            const double c247 = std::pow(c120, 2);
            const double c248 = c33 * c122;
            const double c249 = c47 * c101 + c248;
            const double c250 = c103 * c124;
            const double c251 = c33 * c146;
            const double c252 = c50 * c137;
            const double c253 = c43 * c145;
            const double c254 = (  - c101 * c72)  / c35 - ( c103 * c129)  / c105;
            const double c255 = 2. * ( 2. * c36 * c130 + c106 * c73 + c5 * c254) ;
            const double c256 = c40 * c132;
            const double c257 = c38 * c134;
            const double c258 = 1.72 * c242 * c73;
            const double c259 = 3.72 * ( c112 * c130 + c36 * 2.72 * ( c36 * c258 + c111 * c130)  + c106 * c135 + c41 * c254) ;
            const double c260 = -3. * c244 * c83;
            const double c261 = 2. * c139;
            const double c262 = 2. * c45 * c139;
            const double c263 = c33 * c142;
            const double c264 = (  - c33 * c196)  / c35;
            const double c265 = 2. * ( c73 * c130 + c36 * c197 + c130 * c73 + c5 * c264) ;
            const double c266 = 2.72 * ( c73 * c258 + c111 * c197) ;
            const double c267 = 3.72 * ( c135 * c130 + c36 * c266 + c130 * c135 + c41 * c264) ;
            const double c268 = -2. * ( c83 * c260 + c115 * c208) ;
            const double c269 = c139 * c130;
            const double c270 = c198 / c117 - ( c261 * c74)  / c246;
            const double c271 = 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666);
            const double c272 = c70 * c147;
            const double c273 = c52 * c174;
            const double c274 = c69 * c160;
            const double c275 = c62 * c173;
            const double c276 = c149 * c148;
            const double c277 = 2. * ( std::pow(c52, 2) + c3 * c147) ;
            const double c278 = 2. * c54 * c149;
            const double c279 = std::pow(c151, 2);
            const double c280 = (  - c20 * c271)  / c54 - c276 / c151 - ( ( c53 * c277 + c276)  / c151 - ( c278 * c150)  / c279) ;
            const double c281 = 2. * ( 2. * c55 * c152 + c152 * c55 + c21 * c280) ;
            const double c282 = c59 * c154;
            const double c283 = c57 * c156;
            const double c284 = std::pow(c21, 0.72);
            const double c285 = 3.72 * ( c158 * c152 + c55 * 2.72 * ( c55 * 1.72 * c284 * c55 + c157 * c152)  + c152 * c158 + c60 * c280) ;
            const double c286 = std::pow(c30, -4);
            const double c287 = c164 * c152;
            const double c288 = std::pow(c163, 2);
            const double c289 = std::pow(c166, 2);
            const double c290 = c52 * c168;
            const double c291 = c66 * c147 + c290;
            const double c292 = c149 * c170;
            const double c293 = c52 * c192;
            const double c294 = c69 * c183;
            const double c295 = c62 * c191;
            const double c296 = (  - c147 * c87)  / c54 - ( c149 * c175)  / c151;
            const double c297 = 2. * ( 2. * c55 * c176 + c152 * c88 + c21 * c296) ;
            const double c298 = c59 * c178;
            const double c299 = c57 * c180;
            const double c300 = 1.72 * c284 * c88;
            const double c301 = 3.72 * ( c158 * c176 + c55 * 2.72 * ( c55 * c300 + c157 * c176)  + c152 * c181 + c60 * c296) ;
            const double c302 = -3. * c286 * c98;
            const double c303 = 2. * c185;
            const double c304 = 2. * c64 * c185;
            const double c305 = c52 * c188;
            const double c306 = (  - c52 * c214)  / c54;
            const double c307 = 2. * ( c88 * c176 + c55 * c215 + c176 * c88 + c21 * c306) ;
            const double c308 = 2.72 * ( c88 * c300 + c157 * c215) ;
            const double c309 = 3.72 * ( c181 * c176 + c55 * c308 + c176 * c181 + c60 * c306) ;
            const double c310 = -2. * ( c98 * c302 + c161 * c226) ;
            const double c311 = c185 * c176;
            const double c312 = c216 / c163 - ( c303 * c89)  / c288;
            const double c313 = c84 * c203;
            const double c314 = c79 * c209;
            const double c315 = (  - 2. * c196)  / c195 - ( 2. * c71 * c193 * c194)  / std::pow(c195, 2);
            const double c316 = c315 / c2;
            const double c317 = 2. * ( 2. * c73 * c197 + c197 * c73 + c5 * c316) ;
            const double c318 = c77 * c199;
            const double c319 = c75 * c201;
            const double c320 = 3.72 * ( c135 * c197 + c73 * c266 + c197 * c135 + c41 * c316) ;
            const double c321 = c81 * c205;
            const double c322 = c80 * c206;
            const double c323 = c139 * c197;
            const double c324 = c99 * c221;
            const double c325 = c94 * c227;
            const double c326 = (  - 2. * c214)  / c213 - ( 2. * c86 * c211 * c212)  / std::pow(c213, 2);
            const double c327 = c326 / c3;
            const double c328 = 2. * ( 2. * c88 * c215 + c215 * c88 + c21 * c327) ;
            const double c329 = c92 * c217;
            const double c330 = c90 * c219;
            const double c331 = 3.72 * ( c181 * c215 + c88 * c308 + c215 * c181 + c60 * c327) ;
            const double c332 = c96 * c223;
            const double c333 = c95 * c224;
            const double c334 = c185 * c215;
            if (rhoa >= eps)
                result.d3e_drarara =  - ( 0.75 * c1 * c229 + (rhoa >= eps ? c230 + c231 + c101 * c51 + c19 * c229 + c231 + c230 + c128 * c33 + c2 * ( c232 + c233 + c114 * c50 + c18 * ( 0.00426 * c239 - ( c240 + c241 + c108 * c40 + c9 * c7 * c239 + c241 + c240 + c110 * c38 + c8 * ( c40 * c109 + c39 * c110 + c109 * c40 + c9 * (  - 1.6455 * c239) ) )  - 0.1e-5 * c243)  + c233 + c232 + c127 * c43 + c11 * (  - ( c116 * c126 + c49 * -2. * ( c49 * -3. * c244 * c49 + c115 * c126)  + c126 * c116 + c44 * ( ( c13 * ( c238 / c45 - c245 / c120 - ( ( c36 * ( c107 / c117 - ( 2. * c118 * c37)  / c246)  + c245)  / c120 - ( 2. * c45 * c118 * c119)  / c247) ) )  / c2 - c248 / c35 - ( c249 / c35 - ( c103 * c123)  / c105)  - ( ( c101 * c47 + c14 * c229 + c249)  / c35 - c250 / c105 - ( ( c48 * c235 + c250)  / c105 - ( c236 * c125)  / c237) )  + ( 0.2e-5 * c15 * c243)  / c16) ) ) )  : 0.)) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa =  - (rhoa >= eps ? c251 + c101 * c85 + c251 + c2 * ( c252 + c253 + c114 * c84 + c18 * ( 0.00426 * c255 - ( c256 + c257 + c108 * c77 + c9 * c7 * c255 + c257 + c256 + c110 * c75 + c8 * ( c40 * c133 + c39 * c134 + c109 * c77 + c9 * (  - 1.6455 * c255) ) )  - 0.1e-5 * c259)  + c253 + c252 + c127 * c79 + c11 * (  - ( c116 * c144 + c49 * -2. * ( c49 * c260 + c115 * c144)  + c126 * c138 + c44 * ( ( c121 * c81 + c13 * ( c254 / c45 - ( c139 * c106)  / c120 - ( ( c36 * ( c131 / c117 - ( c261 * c37)  / c246)  + c118 * c130)  / c120 - ( c262 * c119)  / c247) ) )  / c2 - c263 / c35 - ( ( c101 * c82 + c263)  / c35 - ( c103 * c143)  / c105)  + ( 0.2e-5 * c15 * c259)  / c16) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa =  - (rhoa >= eps ? c33 * c210 + c2 * ( c84 * c137 + c43 * c209 + c137 * c84 + c18 * ( 0.00426 * c265 - ( c77 * c132 + c38 * c201 + c132 * c77 + c9 * c7 * c265 + c75 * c134 + c40 * c199 + c134 * c75 + c8 * ( c77 * c133 + c39 * c201 + c133 * c77 + c9 * (  - 1.6455 * c265) ) )  - 0.1e-5 * c267)  + c79 * c145 + c50 * c203 + c145 * c79 + c11 * (  - ( c138 * c144 + c49 * c268 + c144 * c138 + c44 * ( ( c81 * c141 + c46 * c206 + c141 * c81 + c13 * ( c264 / c45 - c269 / c120 - ( ( c36 * c270 + c269)  / c120 - ( c262 * c140)  / c247) ) )  / c2 - ( c33 * c207)  / c35 + ( 0.2e-5 * c15 * c267)  / c16) ) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb =  - ( 0.75 * c1 * c271 + (rhob >= eps ? c272 + c273 + c147 * c70 + c32 * c271 + c273 + c272 + c174 * c52 + c3 * ( c274 + c275 + c160 * c69 + c31 * ( 0.00426 * c281 - ( c282 + c283 + c154 * c59 + c24 * c7 * c281 + c283 + c282 + c156 * c57 + c23 * ( c59 * c155 + c58 * c156 + c155 * c59 + c24 * (  - 1.6455 * c281) ) )  - 0.1e-5 * c285)  + c275 + c274 + c173 * c62 + c26 * (  - ( c162 * c172 + c68 * -2. * ( c68 * -3. * c286 * c68 + c161 * c172)  + c172 * c162 + c63 * ( ( c28 * ( c280 / c64 - c287 / c166 - ( ( c55 * ( c153 / c163 - ( 2. * c164 * c56)  / c288)  + c287)  / c166 - ( 2. * c64 * c164 * c165)  / c289) ) )  / c3 - c290 / c54 - ( c291 / c54 - ( c149 * c169)  / c151)  - ( ( c147 * c66 + c29 * c271 + c291)  / c54 - c292 / c151 - ( ( c67 * c277 + c292)  / c151 - ( c278 * c171)  / c279) )  + ( 0.2e-5 * c15 * c285)  / c16) ) ) )  : 0.)) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb =  - (rhob >= eps ? c293 + c147 * c100 + c293 + c3 * ( c294 + c295 + c160 * c99 + c31 * ( 0.00426 * c297 - ( c298 + c299 + c154 * c92 + c24 * c7 * c297 + c299 + c298 + c156 * c90 + c23 * ( c59 * c179 + c58 * c180 + c155 * c92 + c24 * (  - 1.6455 * c297) ) )  - 0.1e-5 * c301)  + c295 + c294 + c173 * c94 + c26 * (  - ( c162 * c190 + c68 * -2. * ( c68 * c302 + c161 * c190)  + c172 * c184 + c63 * ( ( c167 * c96 + c28 * ( c296 / c64 - ( c185 * c152)  / c166 - ( ( c55 * ( c177 / c163 - ( c303 * c56)  / c288)  + c164 * c176)  / c166 - ( c304 * c165)  / c289) ) )  / c3 - c305 / c54 - ( ( c147 * c97 + c305)  / c54 - ( c149 * c189)  / c151)  + ( 0.2e-5 * c15 * c301)  / c16) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb =  - (rhob >= eps ? c52 * c228 + c3 * ( c99 * c183 + c62 * c227 + c183 * c99 + c31 * ( 0.00426 * c307 - ( c92 * c178 + c57 * c219 + c178 * c92 + c24 * c7 * c307 + c90 * c180 + c59 * c217 + c180 * c90 + c23 * ( c92 * c179 + c58 * c219 + c179 * c92 + c24 * (  - 1.6455 * c307) ) )  - 0.1e-5 * c309)  + c94 * c191 + c69 * c221 + c191 * c94 + c26 * (  - ( c184 * c190 + c68 * c310 + c190 * c184 + c63 * ( ( c96 * c187 + c65 * c224 + c187 * c96 + c28 * ( c306 / c64 - c311 / c166 - ( ( c55 * c312 + c311)  / c166 - ( c304 * c186)  / c289) ) )  / c3 - ( c52 * c225)  / c54 + ( 0.2e-5 * c15 * c309)  / c16) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa =  - (rhoa >= eps ? c2 * ( c313 + c314 + c203 * c84 + c18 * ( 0.00426 * c317 - ( c318 + c319 + c199 * c77 + c9 * c7 * c317 + c319 + c318 + c201 * c75 + c8 * ( c77 * c200 + c76 * c201 + c200 * c77 + c9 * (  - 1.6455 * c317) ) )  - 0.1e-5 * c320)  + c314 + c313 + c209 * c79 + c11 * (  - ( c138 * c208 + c83 * c268 + c208 * c138 + c44 * ( ( c321 + c322 + c205 * c81 + c13 * ( c316 / c45 - c323 / c120 - ( ( c73 * c270 + c323)  / c120 - ( c262 * c204)  / c247) )  + c322 + c321 + c206 * c80 + c12 * 0.02556 * c315)  / c2 + ( 0.2e-5 * c15 * c320)  / c16) ) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb =  - (rhob >= eps ? c3 * ( c324 + c325 + c221 * c99 + c31 * ( 0.00426 * c328 - ( c329 + c330 + c217 * c92 + c24 * c7 * c328 + c330 + c329 + c219 * c90 + c23 * ( c92 * c218 + c91 * c219 + c218 * c92 + c24 * (  - 1.6455 * c328) ) )  - 0.1e-5 * c331)  + c325 + c324 + c227 * c94 + c26 * (  - ( c184 * c226 + c98 * c310 + c226 * c184 + c63 * ( ( c332 + c333 + c223 * c96 + c28 * ( c327 / c64 - c334 / c166 - ( ( c88 * c312 + c334)  / c166 - ( c304 * c222)  / c289) )  + c333 + c332 + c224 * c95 + c27 * 0.02556 * c326)  / c3 + ( 0.2e-5 * c15 * c331)  / c16) ) ) )  : 0.);


            return result;
        }
    }
}

