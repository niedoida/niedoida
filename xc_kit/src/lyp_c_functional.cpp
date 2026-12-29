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
        XCFunctionalData lyp_c_functional(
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

            const double c1 = rhoa * rhob;
            const double c2 = 0.19672 * c1;
            const double c3 = rhoa + rhob;
            const double c4 = std::pow(c3, 0.33333333333333333333);
            const double c5 = 0.349 / c4 + 1.;
            const double c6 = c3 * c5;
            const double c7 = std::pow(rhoa, 2.66666666666666666666) + std::pow(rhob, 2.66666666666666666666);
            const double c8 = std::pow(2, 3.66666666666666666666) * std::pow(3. * std::pow(Pi, 2), 0.66666666666666666666);
            const double c9 = std::pow(c3, -3.66666666666666666666);
            const double c10 = std::exp(-0.2533 / c4);
            const double c11 = c9 * c10;
            const double c12 = 0.001947528 * c8 * c11;
            const double c13 = rhoa * c12;
            const double c14 = rhob * c13;
            const double c15 = c7 * c14;
            const double c16 = c4 * c5;
            const double c17 = 0.2533 / c4 + 0.349 / c16;
            const double c18 = 1. - 3. * c17;
            const double c19 = c17 - 11.;
            const double c20 = c19 * rhoa;
            const double c21 = c18 - c20 / c3;
            const double c22 = 0.11111111111111111111 * c1 * c21 - std::pow(rhob, 2);
            const double c23 = 0.00649176 * c11;
            const double c24 = c22 * c23;
            const double c25 = gammaaa * c24;
            const double c26 = 47. - 7. * c17;
            const double c27 = std::pow(c3, 2);
            const double c28 = 0.11111111111111111111 * c1 * c26 - 1.33333333333333333333 * c27;
            const double c29 = c28 * c23;
            const double c30 = gammaab * c29;
            const double c31 = c19 * rhob;
            const double c32 = c18 - c31 / c3;
            const double c33 = 0.11111111111111111111 * c1 * c32 - std::pow(rhoa, 2);
            const double c34 = c33 * c23;
            const double c35 = gammabb * c34;
            result.e =  - ( c2 / c6 + c15 / c5 + c25 / c5 + c30 / c5 + c35 / c5) ;


            if (n < 1)
                return result;

            // First derivatives

            const double c36 = 0.19672 * rhob;
            const double c37 = 0.33333333333333333333 * std::pow(c3, -0.66666666666666666666);
            const double c38 = -0.349 * c37;
            const double c39 = std::pow(c4, 2);
            const double c40 = c38 / c39;
            const double c41 = c5 + c3 * c40;
            const double c42 = c41 * c2;
            const double c43 = std::pow(c6, 2);
            const double c44 = c42 / c43;
            const double c45 = 2.66666666666666666666 * std::pow(rhoa, 1.66666666666666666666);
            const double c46 = -3.66666666666666666666 * std::pow(c3, -4.66666666666666666666);
            const double c47 = 0.2533 * c37;
            const double c48 = c47 / c39;
            const double c49 = c10 * c48;
            const double c50 = c10 * c46 + c9 * c49;
            const double c51 = 0.001947528 * c8 * c50;
            const double c52 = rhoa * c51;
            const double c53 = c12 + c52;
            const double c54 = rhob * c53;
            const double c55 = c14 * c45 + c7 * c54;
            const double c56 = c40 * c15;
            const double c57 = std::pow(c5, 2);
            const double c58 = c56 / c57;
            const double c59 = -0.2533 * c37;
            const double c60 = c5 * c37 + c4 * c40;
            const double c61 = -0.349 * c60;
            const double c62 = std::pow(c16, 2);
            const double c63 = c59 / c39 + c61 / c62;
            const double c64 =  - 3. * c63;
            const double c65 = rhoa * c63;
            const double c66 = c65 + c19;
            const double c67 = c20 / c27;
            const double c68 = c64 - ( c66 / c3 - c67) ;
            const double c69 = 0.11111111111111111111 * ( c21 * rhob + c1 * c68) ;
            const double c70 = 0.00649176 * c50;
            const double c71 = c22 * c70;
            const double c72 = c23 * c69 + c71;
            const double c73 = gammaaa * c72;
            const double c74 = c40 * c25;
            const double c75 = c74 / c57;
            const double c76 =  - 7. * c63;
            const double c77 = c1 * c76;
            const double c78 = 2. * c3;
            const double c79 = 1.33333333333333333333 * c78;
            const double c80 = 0.11111111111111111111 * ( c26 * rhob + c77)  - c79;
            const double c81 = c28 * c70;
            const double c82 = c23 * c80 + c81;
            const double c83 = gammaab * c82;
            const double c84 = c40 * c30;
            const double c85 = c84 / c57;
            const double c86 = rhob * c63;
            const double c87 = c31 / c27;
            const double c88 = c64 - ( c86 / c3 - c87) ;
            const double c89 = 0.11111111111111111111 * ( c32 * rhob + c1 * c88)  - 2. * rhoa;
            const double c90 = c33 * c70;
            const double c91 = c23 * c89 + c90;
            const double c92 = gammabb * c91;
            const double c93 = c40 * c35;
            const double c94 = c93 / c57;
            const double c95 = 0.19672 * rhoa;
            const double c96 = 2.66666666666666666666 * std::pow(rhob, 1.66666666666666666666);
            const double c97 = c13 + rhob * c52;
            const double c98 = c14 * c96 + c7 * c97;
            const double c99 = c64 - ( c65 / c3 - c67) ;
            const double c100 = 0.11111111111111111111 * ( c21 * rhoa + c1 * c99)  - 2. * rhob;
            const double c101 = c23 * c100 + c71;
            const double c102 = gammaaa * c101;
            const double c103 = 0.11111111111111111111 * ( c26 * rhoa + c77)  - c79;
            const double c104 = c23 * c103 + c81;
            const double c105 = gammaab * c104;
            const double c106 = c86 + c19;
            const double c107 = c64 - ( c106 / c3 - c87) ;
            const double c108 = 0.11111111111111111111 * ( c32 * rhoa + c1 * c107) ;
            const double c109 = c23 * c108 + c90;
            const double c110 = gammabb * c109;
            if (rhoa >= eps)
                result.de_dra =  - ( c36 / c6 - c44 + c55 / c5 - c58 + c73 / c5 - c75 + c83 / c5 - c85 + c92 / c5 - c94) ;
            if (rhob >= eps)
                result.de_drb =  - ( c95 / c6 - c44 + c98 / c5 - c58 + c102 / c5 - c75 + c105 / c5 - c85 + c110 / c5 - c94) ;
            if (gammaaa >= eps_gamma)
                result.de_dgaa =  - c24 / c5;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab =  - c29 / c5;
            if (gammabb >= eps_gamma)
                result.de_dgbb =  - c34 / c5;


            if (n < 2)
                return result;

            // Second derivatives

            const double c111 = c41 * c36;
            const double c112 =  - c111;
            const double c113 = 0.33333333333333333333 * -0.66666666666666666666 * std::pow(c3, -1.66666666666666666666);
            const double c114 = -0.349 * c113;
            const double c115 = 2. * c4 * c37;
            const double c116 = c115 * c38;
            const double c117 = std::pow(c39, 2);
            const double c118 = c114 / c39 - c116 / c117;
            const double c119 = c40 + c40 + c3 * c118;
            const double c120 = c2 * c119;
            const double c121 = c120 + c111;
            const double c122 = 2. * c6 * c41;
            const double c123 = c122 * c42;
            const double c124 = std::pow(c43, 2);
            const double c125 = c123 / c124;
            const double c126 = 2.66666666666666666666 * 1.66666666666666666666 * std::pow(rhoa, 0.66666666666666666666);
            const double c127 = -3.66666666666666666666 * -4.66666666666666666666 * std::pow(c3, -5.66666666666666666666);
            const double c128 = 0.2533 * c113;
            const double c129 = c115 * c47;
            const double c130 = c128 / c39 - c129 / c117;
            const double c131 = c48 * c49 + c10 * c130;
            const double c132 = c46 * c49 + c10 * c127 + c49 * c46 + c9 * c131;
            const double c133 = 0.001947528 * c8 * c132;
            const double c134 = rhoa * c133;
            const double c135 = c51 + c134;
            const double c136 = c51 + c135;
            const double c137 = rhob * c136;
            const double c138 = c45 * c54 + c14 * c126 + c54 * c45 + c7 * c137;
            const double c139 = c40 * c55;
            const double c140 = c139 / c57;
            const double c141 = c15 * c118;
            const double c142 = c141 + c139;
            const double c143 = 2. * c5 * c40;
            const double c144 = c143 * c56;
            const double c145 = std::pow(c57, 2);
            const double c146 = c144 / c145;
            const double c147 = c69 * c70;
            const double c148 = -0.2533 * c113;
            const double c149 = c115 * c59;
            const double c150 = c37 * c40 + c5 * c113 + c40 * c37 + c4 * c118;
            const double c151 = -0.349 * c150;
            const double c152 = 2. * c16 * c60;
            const double c153 = c152 * c61;
            const double c154 = std::pow(c62, 2);
            const double c155 = c148 / c39 - c149 / c117 + c151 / c62 - c153 / c154;
            const double c156 =  - 3. * c155;
            const double c157 = rhoa * c155;
            const double c158 = c63 + c157 + c63;
            const double c159 = c66 / c27;
            const double c160 = c78 * c20;
            const double c161 = std::pow(c27, 2);
            const double c162 = c160 / c161;
            const double c163 = c156 - ( c158 / c3 - c159 - ( c159 - c162) ) ;
            const double c164 = 0.11111111111111111111 * ( rhob * c68 + c68 * rhob + c1 * c163) ;
            const double c165 = 0.00649176 * c132;
            const double c166 = c22 * c165;
            const double c167 = c147 + c23 * c164 + c70 * c69 + c166;
            const double c168 = gammaaa * c167;
            const double c169 = c40 * c73;
            const double c170 = c169 / c57;
            const double c171 = c25 * c118;
            const double c172 = c171 + c169;
            const double c173 = c143 * c74;
            const double c174 = c173 / c145;
            const double c175 = c80 * c70;
            const double c176 = rhob * c76;
            const double c177 =  - 7. * c155;
            const double c178 = c1 * c177;
            const double c179 = 0.11111111111111111111 * ( c176 + c76 * rhob + c178)  - 2.66666666666666666666;
            const double c180 = c28 * c165;
            const double c181 = c175 + c23 * c179 + c70 * c80 + c180;
            const double c182 = gammaab * c181;
            const double c183 = c40 * c83;
            const double c184 = c183 / c57;
            const double c185 = c30 * c118;
            const double c186 = c185 + c183;
            const double c187 = c143 * c84;
            const double c188 = c187 / c145;
            const double c189 = c89 * c70;
            const double c190 = rhob * c155;
            const double c191 = c86 / c27;
            const double c192 = c78 * c31;
            const double c193 = c192 / c161;
            const double c194 = c156 - ( c190 / c3 - c191 - ( c191 - c193) ) ;
            const double c195 = 0.11111111111111111111 * ( rhob * c88 + c88 * rhob + c1 * c194)  - 2.;
            const double c196 = c33 * c165;
            const double c197 = c189 + c23 * c195 + c70 * c89 + c196;
            const double c198 = gammabb * c197;
            const double c199 = c40 * c92;
            const double c200 = c199 / c57;
            const double c201 = c35 * c118;
            const double c202 = c201 + c199;
            const double c203 = c143 * c93;
            const double c204 = c203 / c145;
            const double c205 = c41 * c95;
            const double c206 = c120 + c205;
            const double c207 = c206 / c43 - c125;
            const double c208 = c53 + rhob * c135;
            const double c209 = c45 * c97 + c54 * c96 + c7 * c208;
            const double c210 = c40 * c98;
            const double c211 = c141 + c210;
            const double c212 = c211 / c57 - c146;
            const double c213 = c157 + c63;
            const double c214 = c65 / c27;
            const double c215 = c214 - c162;
            const double c216 = c156 - ( c213 / c3 - c159 - c215) ;
            const double c217 = 0.11111111111111111111 * ( rhob * c99 + c21 + c68 * rhoa + c1 * c216) ;
            const double c218 = c70 * c100 + c166;
            const double c219 = c147 + c23 * c217 + c218;
            const double c220 = gammaaa * c219;
            const double c221 = c40 * c102;
            const double c222 = c171 + c221;
            const double c223 = c222 / c57 - c174;
            const double c224 = c76 * rhoa + c178;
            const double c225 = 0.11111111111111111111 * ( c176 + c26 + c224)  - 2.66666666666666666666;
            const double c226 = c70 * c103 + c180;
            const double c227 = c175 + c23 * c225 + c226;
            const double c228 = gammaab * c227;
            const double c229 = c40 * c105;
            const double c230 = c185 + c229;
            const double c231 = c230 / c57 - c188;
            const double c232 = c63 + c190;
            const double c233 = c106 / c27;
            const double c234 = c233 - c193;
            const double c235 = c156 - ( c232 / c3 - c191 - c234) ;
            const double c236 = 0.11111111111111111111 * ( rhob * c107 + c32 + c88 * rhoa + c1 * c235) ;
            const double c237 = c70 * c108 + c196;
            const double c238 = c189 + c23 * c236 + c237;
            const double c239 = gammabb * c238;
            const double c240 = c40 * c110;
            const double c241 = c201 + c240;
            const double c242 = c241 / c57 - c204;
            const double c243 = c40 * c24;
            const double c244 = c243 / c57;
            const double c245 = c40 * c29;
            const double c246 = c245 / c57;
            const double c247 = c40 * c34;
            const double c248 = c247 / c57;
            const double c249 =  - c205;
            const double c250 = 2.66666666666666666666 * 1.66666666666666666666 * std::pow(rhob, 0.66666666666666666666);
            const double c251 = c52 + c52 + rhob * c134;
            const double c252 = c96 * c97 + c14 * c250 + c97 * c96 + c7 * c251;
            const double c253 = c156 - ( c157 / c3 - c214 - c215) ;
            const double c254 = 0.11111111111111111111 * ( rhoa * c99 + c99 * rhoa + c1 * c253)  - 2.;
            const double c255 = c100 * c70 + c23 * c254 + c218;
            const double c256 = gammaaa * c255;
            const double c257 = 0.11111111111111111111 * ( rhoa * c76 + c224)  - 2.66666666666666666666;
            const double c258 = c103 * c70 + c23 * c257 + c226;
            const double c259 = gammaab * c258;
            const double c260 = c232 + c63;
            const double c261 = c156 - ( c260 / c3 - c233 - c234) ;
            const double c262 = 0.11111111111111111111 * ( rhoa * c107 + c107 * rhoa + c1 * c261) ;
            const double c263 = c108 * c70 + c23 * c262 + c237;
            const double c264 = gammabb * c263;
            if (rhoa >= eps)
                result.d2e_drara =  - ( c112 / c43 - ( c121 / c43 - c125)  + c138 / c5 - c140 - ( c142 / c57 - c146)  + c168 / c5 - c170 - ( c172 / c57 - c174)  + c182 / c5 - c184 - ( c186 / c57 - c188)  + c198 / c5 - c200 - ( c202 / c57 - c204) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb =  - ( 0.19672 / c6 - c111 / c43 - c207 + c209 / c5 - c140 - c212 + c220 / c5 - c170 - c223 + c228 / c5 - c184 - c231 + c239 / c5 - c200 - c242) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa =  - ( c72 / c5 - c244) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab =  - ( c82 / c5 - c246) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb =  - ( c91 / c5 - c248) ;
            if (rhob >= eps)
                result.d2e_drbrb =  - ( c249 / c43 - c207 + c252 / c5 - c210 / c57 - c212 + c256 / c5 - c221 / c57 - c223 + c259 / c5 - c229 / c57 - c231 + c264 / c5 - c240 / c57 - c242) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa =  - ( c101 / c5 - c244) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab =  - ( c104 / c5 - c246) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb =  - ( c109 / c5 - c248) ;


            if (n < 3)
                return result;

            // Third derivatives

            const double c265 = c36 * c119;
            const double c266 = ( c122 * c112)  / c124;
            const double c267 = 0.33333333333333333333 * -0.66666666666666666666 * -1.66666666666666666666 * std::pow(c3, -2.66666666666666666666);
            const double c268 = c115 * c114;
            const double c269 = 2. * ( std::pow(c37, 2) + c4 * c113) ;
            const double c270 = 2. * c39 * c115;
            const double c271 = std::pow(c117, 2);
            const double c272 = ( -0.349 * c267)  / c39 - c268 / c117 - ( ( c38 * c269 + c268)  / c117 - ( c270 * c116)  / c271) ;
            const double c273 = c2 * ( c118 + c118 + c118 + c3 * c272) ;
            const double c274 = c122 * c121;
            const double c275 = c274 / c124;
            const double c276 = c42 * 2. * ( std::pow(c41, 2) + c6 * c119) ;
            const double c277 = ( 2. * c43 * c122 * c123)  / std::pow(c124, 2);
            const double c278 = c54 * c126;
            const double c279 = c45 * c137;
            const double c280 = c49 * c127;
            const double c281 = c46 * c131;
            const double c282 = c115 * c128;
            const double c283 = c280 + c281 + c127 * c49 + c10 * -3.66666666666666666666 * -4.66666666666666666666 * -5.66666666666666666666 * std::pow(c3, -6.66666666666666666666) + c281 + c280 + c131 * c46 + c9 * ( c49 * c130 + c48 * c131 + c130 * c49 + c10 * ( ( 0.2533 * c267)  / c39 - c282 / c117 - ( ( c47 * c269 + c282)  / c117 - ( c270 * c129)  / c271) ) ) ;
            const double c284 = rhoa * 0.001947528 * c8 * c283;
            const double c285 = c133 + c284;
            const double c286 = c133 + c285;
            const double c287 = c40 * c138;
            const double c288 = c287 / c57;
            const double c289 = c55 * c118;
            const double c290 = c289 + c287;
            const double c291 = ( c143 * c139)  / c145;
            const double c292 = c15 * c272;
            const double c293 = c143 * c142;
            const double c294 = c293 / c145;
            const double c295 = 2. * ( std::pow(c40, 2) + c5 * c118) ;
            const double c296 = c56 * c295;
            const double c297 = 2. * c57 * c143;
            const double c298 = std::pow(c145, 2);
            const double c299 = ( c297 * c144)  / c298;
            const double c300 = c70 * c164;
            const double c301 = c69 * c165;
            const double c302 = c164 * c70;
            const double c303 = rhob * c163;
            const double c304 = c115 * c148;
            const double c305 = c40 * c113;
            const double c306 = c37 * c118;
            const double c307 = c152 * c151;
            const double c308 = ( -0.2533 * c267)  / c39 - c304 / c117 - ( ( c59 * c269 + c304)  / c117 - ( c270 * c149)  / c271)  + ( -0.349 * ( c305 + c306 + c113 * c40 + c5 * c267 + c306 + c305 + c118 * c37 + c4 * c272) )  / c62 - c307 / c154 - ( ( c61 * 2. * ( std::pow(c60, 2) + c16 * c150)  + c307)  / c154 - ( 2. * c62 * c152 * c153)  / std::pow(c154, 2)) ;
            const double c309 =  - 3. * c308;
            const double c310 = rhoa * c308;
            const double c311 = c155 + c310;
            const double c312 = c158 / c27;
            const double c313 = c78 * c66;
            const double c314 = c313 / c161;
            const double c315 = c312 - c314;
            const double c316 = 2. * c20;
            const double c317 = 2. * c27 * c78;
            const double c318 = std::pow(c161, 2);
            const double c319 = ( c317 * c160)  / c318;
            const double c320 = 0.00649176 * c283;
            const double c321 = c22 * c320;
            const double c322 = c40 * c168;
            const double c323 = c322 / c57;
            const double c324 = c73 * c118;
            const double c325 = c324 + c322;
            const double c326 = ( c143 * c169)  / c145;
            const double c327 = c25 * c272;
            const double c328 = c143 * c172;
            const double c329 = c328 / c145;
            const double c330 = c74 * c295;
            const double c331 = ( c297 * c173)  / c298;
            const double c332 = c70 * c179;
            const double c333 = c80 * c165;
            const double c334 = c179 * c70;
            const double c335 = rhob * c177;
            const double c336 = c1 * (  - 7. * c308) ;
            const double c337 = c28 * c320;
            const double c338 = c40 * c182;
            const double c339 = c338 / c57;
            const double c340 = c83 * c118;
            const double c341 = c340 + c338;
            const double c342 = ( c143 * c183)  / c145;
            const double c343 = c30 * c272;
            const double c344 = c143 * c186;
            const double c345 = c344 / c145;
            const double c346 = c84 * c295;
            const double c347 = ( c297 * c187)  / c298;
            const double c348 = c70 * c195;
            const double c349 = c89 * c165;
            const double c350 = c195 * c70;
            const double c351 = rhob * c194;
            const double c352 = rhob * c308;
            const double c353 = c190 / c27;
            const double c354 = c78 * c86;
            const double c355 = c354 / c161;
            const double c356 = c353 - c355;
            const double c357 = 2. * c31;
            const double c358 = ( c317 * c192)  / c318;
            const double c359 = c33 * c320;
            const double c360 = c40 * c198;
            const double c361 = c360 / c57;
            const double c362 = c92 * c118;
            const double c363 = c362 + c360;
            const double c364 = ( c143 * c199)  / c145;
            const double c365 = c35 * c272;
            const double c366 = c143 * c202;
            const double c367 = c366 / c145;
            const double c368 = c93 * c295;
            const double c369 = ( c297 * c203)  / c298;
            const double c370 = c265 + 0.19672 * c41;
            const double c371 = c119 * c95 + c273;
            const double c372 = c122 * c206;
            const double c373 = ( c276 + c372)  / c124 - c277;
            const double c374 = c45 * c208;
            const double c375 = c40 * c209;
            const double c376 = c289 + c375;
            const double c377 = c376 / c57 - c291;
            const double c378 = c118 * c98 + c292;
            const double c379 = c143 * c211;
            const double c380 = ( c296 + c379)  / c145 - c299;
            const double c381 = c70 * c217;
            const double c382 = c381 + c301;
            const double c383 = rhob * c216;
            const double c384 = c213 / c27;
            const double c385 = c384 - c314;
            const double c386 = c78 * c65;
            const double c387 = ( c316 + c386)  / c161 - c319;
            const double c388 = c165 * c100 + c321;
            const double c389 = c40 * c220;
            const double c390 = c324 + c389;
            const double c391 = c390 / c57 - c326;
            const double c392 = c118 * c102 + c327;
            const double c393 = c143 * c222;
            const double c394 = ( c330 + c393)  / c145 - c331;
            const double c395 = c70 * c225;
            const double c396 = c395 + c333;
            const double c397 = c76 + c335;
            const double c398 = c177 * rhoa + c336;
            const double c399 = c165 * c103 + c337;
            const double c400 = c40 * c228;
            const double c401 = c340 + c400;
            const double c402 = c401 / c57 - c342;
            const double c403 = c118 * c105 + c343;
            const double c404 = c143 * c230;
            const double c405 = ( c346 + c404)  / c145 - c347;
            const double c406 = c70 * c236;
            const double c407 = c406 + c349;
            const double c408 = rhob * c235;
            const double c409 = c155 + c352;
            const double c410 = c232 / c27;
            const double c411 = c410 - c355;
            const double c412 = c78 * c106;
            const double c413 = ( c357 + c412)  / c161 - c358;
            const double c414 = c165 * c108 + c359;
            const double c415 = c40 * c239;
            const double c416 = c362 + c415;
            const double c417 = c416 / c57 - c364;
            const double c418 = c118 * c110 + c365;
            const double c419 = c143 * c241;
            const double c420 = ( c368 + c419)  / c145 - c369;
            const double c421 = c40 * c72;
            const double c422 = c421 / c57;
            const double c423 = c118 * c24;
            const double c424 = ( c143 * c243)  / c145;
            const double c425 = c40 * c82;
            const double c426 = c425 / c57;
            const double c427 = c118 * c29;
            const double c428 = ( c143 * c245)  / c145;
            const double c429 = c40 * c91;
            const double c430 = c429 / c57;
            const double c431 = c118 * c34;
            const double c432 = ( c143 * c247)  / c145;
            const double c433 = c95 * c119;
            const double c434 = ( c371 + c433)  / c43 - c372 / c124 - c373;
            const double c435 = c40 * c252;
            const double c436 = c98 * c118 + c435;
            const double c437 = ( c378 + c436)  / c57 - c379 / c145 - c380;
            const double c438 = c157 / c27;
            const double c439 = c438 - c386 / c161;
            const double c440 = c439 - c387;
            const double c441 = c100 * c165;
            const double c442 = c70 * c254;
            const double c443 = c441 + c442 + c388;
            const double c444 = c40 * c256;
            const double c445 = c102 * c118 + c444;
            const double c446 = ( c392 + c445)  / c57 - c393 / c145 - c394;
            const double c447 = rhoa * c177;
            const double c448 = c447 + c398;
            const double c449 = c103 * c165;
            const double c450 = c70 * c257;
            const double c451 = c449 + c450 + c399;
            const double c452 = c40 * c259;
            const double c453 = c105 * c118 + c452;
            const double c454 = ( c403 + c453)  / c57 - c404 / c145 - c405;
            const double c455 = c155 + c409;
            const double c456 = c260 / c27;
            const double c457 = c456 - c412 / c161;
            const double c458 = c457 - c413;
            const double c459 = c108 * c165;
            const double c460 = c70 * c262;
            const double c461 = c459 + c460 + c414;
            const double c462 = c40 * c264;
            const double c463 = c110 * c118 + c462;
            const double c464 = ( c418 + c463)  / c57 - c419 / c145 - c420;
            const double c465 = c40 * c101;
            const double c466 = ( c423 + c465)  / c57 - c424;
            const double c467 = c40 * c104;
            const double c468 = ( c427 + c467)  / c57 - c428;
            const double c469 = c40 * c109;
            const double c470 = ( c431 + c469)  / c57 - c432;
            const double c471 = c97 * c250;
            const double c472 = c96 * c251;
            const double c473 = rhoa * c253;
            const double c474 = rhoa * c261;
            if (rhoa >= eps)
                result.d3e_drarara =  - ( (  - c265)  / c43 - c266 - ( ( c119 * c36 + c273 + c265)  / c43 - c275 - ( ( c276 + c274)  / c124 - c277) )  + ( c278 + c279 + c126 * c54 + c14 * 2.66666666666666666666 * 1.66666666666666666666 * 0.66666666666666666666 * std::pow(rhoa, -0.33333333333333333333) + c279 + c278 + c137 * c45 + c7 * rhob * ( c133 + c286) )  / c5 - c288 - ( c290 / c57 - c291)  - ( ( c118 * c55 + c292 + c290)  / c57 - c294 - ( ( c296 + c293)  / c145 - c299) )  + ( gammaaa * ( c300 + c301 + c302 + c23 * 0.11111111111111111111 * ( c303 + c303 + c163 * rhob + c1 * ( c309 - ( ( c155 + c311 + c155)  / c3 - c312 - c315 - ( c315 - ( ( c316 + c313)  / c161 - c319) ) ) ) )  + c301 + c300 + c165 * c69 + c321) )  / c5 - c323 - ( c325 / c57 - c326)  - ( ( c118 * c73 + c327 + c325)  / c57 - c329 - ( ( c330 + c328)  / c145 - c331) )  + ( gammaab * ( c332 + c333 + c334 + c23 * 0.11111111111111111111 * ( c335 + c335 + c177 * rhob + c336)  + c333 + c332 + c165 * c80 + c337) )  / c5 - c339 - ( c341 / c57 - c342)  - ( ( c118 * c83 + c343 + c341)  / c57 - c345 - ( ( c346 + c344)  / c145 - c347) )  + ( gammabb * ( c348 + c349 + c350 + c23 * 0.11111111111111111111 * ( c351 + c351 + c194 * rhob + c1 * ( c309 - ( c352 / c3 - c353 - c356 - ( c356 - ( ( c357 + c354)  / c161 - c358) ) ) ) )  + c349 + c348 + c165 * c89 + c359) )  / c5 - c361 - ( c363 / c57 - c364)  - ( ( c118 * c92 + c365 + c363)  / c57 - c367 - ( ( c368 + c366)  / c145 - c369) ) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb =  - ( (  - c370)  / c43 - c266 - ( ( c371 + c370)  / c43 - c275 - c373)  + ( c374 + c126 * c97 + c374 + c137 * c96 + c7 * ( c136 + rhob * c286) )  / c5 - c288 - c377 - ( ( c378 + c376)  / c57 - c294 - c380)  + ( gammaaa * ( c382 + c302 + c23 * 0.11111111111111111111 * ( c68 + c383 + c383 + c68 + c163 * rhoa + c1 * ( c309 - ( ( c311 + c155)  / c3 - c312 - c385 - ( c385 - c387) ) ) )  + c301 + c381 + c388) )  / c5 - c323 - c391 - ( ( c392 + c390)  / c57 - c329 - c394)  + ( gammaab * ( c396 + c334 + c23 * 0.11111111111111111111 * ( c397 + c335 + c76 + c398)  + c333 + c395 + c399) )  / c5 - c339 - c402 - ( ( c403 + c401)  / c57 - c345 - c405)  + ( gammabb * ( c407 + c350 + c23 * 0.11111111111111111111 * ( c88 + c408 + c408 + c88 + c194 * rhoa + c1 * ( c309 - ( c409 / c3 - c353 - c411 - ( c411 - c413) ) ) )  + c349 + c406 + c414) )  / c5 - c361 - c417 - ( ( c418 + c416)  / c57 - c367 - c420) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa =  - ( c167 / c5 - c422 - ( ( c423 + c421)  / c57 - c424) ) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_draragab =  - ( c181 / c5 - c426 - ( ( c427 + c425)  / c57 - c428) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb =  - ( c197 / c5 - c430 - ( ( c431 + c429)  / c57 - c432) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb =  - ( ( -0.19672 * c41)  / c43 - ( c370 / c43 - ( c122 * c111)  / c124)  - c434 + ( c45 * c251 + c96 * c208 + c54 * c250 + c208 * c96 + c7 * ( c135 + c135 + rhob * c285) )  / c5 - c375 / c57 - c377 - c437 + ( gammaaa * ( c382 + c217 * c70 + c23 * 0.11111111111111111111 * ( c99 + rhob * c253 + c99 + rhoa * c216 + c216 * rhoa + c1 * ( c309 - ( ( c310 + c155)  / c3 - c384 - c385 - c440) ) )  + c443) )  / c5 - c389 / c57 - c391 - c446 + ( gammaab * ( c396 + c225 * c70 + c23 * 0.11111111111111111111 * ( c397 + c76 + c448)  + c451) )  / c5 - c400 / c57 - c402 - c454 + ( gammabb * ( c407 + c236 * c70 + c23 * 0.11111111111111111111 * ( c107 + rhob * c261 + c107 + rhoa * c235 + c235 * rhoa + c1 * ( c309 - ( c455 / c3 - c410 - c411 - c458) ) )  + c461) )  / c5 - c415 / c57 - c417 - c464) ;
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa =  - ( c219 / c5 - c422 - c466) ;
            if (rhoa >= eps && rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drarbgab =  - ( c227 / c5 - c426 - c468) ;
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb =  - ( c238 / c5 - c430 - c470) ;
            if (rhob >= eps)
                result.d3e_drbrbrb =  - ( (  - c433)  / c43 - ( c122 * c249)  / c124 - c434 + ( c471 + c472 + c250 * c97 + c14 * 2.66666666666666666666 * 1.66666666666666666666 * 0.66666666666666666666 * std::pow(rhob, -0.33333333333333333333) + c472 + c471 + c251 * c96 + c7 * ( c134 + c134 + c134 + rhob * c284) )  / c5 - c435 / c57 - ( c436 / c57 - ( c143 * c210)  / c145)  - c437 + ( gammaaa * ( c442 + c441 + c254 * c70 + c23 * 0.11111111111111111111 * ( c473 + c473 + c253 * rhoa + c1 * ( c309 - ( c310 / c3 - c438 - c439 - c440) ) )  + c443) )  / c5 - c444 / c57 - ( c445 / c57 - ( c143 * c221)  / c145)  - c446 + ( gammaab * ( c450 + c449 + c257 * c70 + c23 * 0.11111111111111111111 * ( c447 + c448)  + c451) )  / c5 - c452 / c57 - ( c453 / c57 - ( c143 * c229)  / c145)  - c454 + ( gammabb * ( c460 + c459 + c262 * c70 + c23 * 0.11111111111111111111 * ( c474 + c474 + c261 * rhoa + c1 * ( c309 - ( ( c455 + c155)  / c3 - c456 - c457 - c458) ) )  + c461) )  / c5 - c462 / c57 - ( c463 / c57 - ( c143 * c240)  / c145)  - c464) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa =  - ( c255 / c5 - c465 / c57 - c466) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbrbgab =  - ( c258 / c5 - c467 / c57 - c468) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb =  - ( c263 / c5 - c469 / c57 - c470) ;


            return result;
        }
    }
}

