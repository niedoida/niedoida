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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = ( 3. * std::pow(3. / ( 4. * Pi) , 1. / 3.))  / 2.;
            const double c4 = std::sqrt(gammaaa);
            const double c5 = c4 / c2;
            const double c6 = std::pow(c5, 2);
            const double c7 = 0.0042 * c6;
            const double c8 = std::asinh(c5);
            const double c9 = 0.0252 * c4;
            const double c10 = c8 * c9;
            const double c11 = c10 / c2 + 1.;
            const double c12 = c3 + c7 / c11;
            const double c13 = c2 * c12;
            const double c14 = std::sqrt(c12);
            const double c15 = -1. / 3.;
            const double c16 = std::pow(rhoa, c15);
            const double c17 = 0.4388365084415759e-1 * c14 * c16;
            const double c18 = attenuation(0, c17);
            const double c19 = std::pow(rhob, c1);
            const double c20 = std::sqrt(gammabb);
            const double c21 = c20 / c19;
            const double c22 = std::pow(c21, 2);
            const double c23 = 0.0042 * c22;
            const double c24 = std::asinh(c21);
            const double c25 = 0.0252 * c20;
            const double c26 = c24 * c25;
            const double c27 = c26 / c19 + 1.;
            const double c28 = c3 + c23 / c27;
            const double c29 = c19 * c28;
            const double c30 = std::sqrt(c28);
            const double c31 = std::pow(rhob, c15);
            const double c32 = 0.4388365084415759e-1 * c30 * c31;
            const double c33 = attenuation(0, c32);
            result.e = (rhoa >= eps ?  - c13 * c18 : 0.) + (rhob >= eps ?  - c29 * c33 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c34 = c1 - 1;
            const double c35 = c1 * std::pow(rhoa, c34);
            const double c36 =  - c35 * c4;
            const double c37 = std::pow(c2, 2);
            const double c38 = c36 / c37;
            const double c39 = 2 * c5 * c38;
            const double c40 = 0.0042 * c39;
            const double c41 = std::sqrt(c6 + 1);
            const double c42 = c38 / c41;
            const double c43 = c9 * c42;
            const double c44 = c35 * c10;
            const double c45 = c43 / c2 - c44 / c37;
            const double c46 = c45 * c7;
            const double c47 = std::pow(c11, 2);
            const double c48 = c40 / c11 - c46 / c47;
            const double c49 = c12 * c35 + c2 * c48;
            const double c50 = attenuation(1, c17);
            const double c51 = 2 * c14;
            const double c52 = c48 / c51;
            const double c53 = c15 - 1;
            const double c54 = c15 * std::pow(rhoa, c53);
            const double c55 = 0.4388365084415759e-1 * ( c16 * c52 + c14 * c54) ;
            const double c56 = c50 * c55;
            const double c57 = c1 * std::pow(rhob, c34);
            const double c58 =  - c57 * c20;
            const double c59 = std::pow(c19, 2);
            const double c60 = c58 / c59;
            const double c61 = 2 * c21 * c60;
            const double c62 = 0.0042 * c61;
            const double c63 = std::sqrt(c22 + 1);
            const double c64 = c60 / c63;
            const double c65 = c25 * c64;
            const double c66 = c57 * c26;
            const double c67 = c65 / c19 - c66 / c59;
            const double c68 = c67 * c23;
            const double c69 = std::pow(c27, 2);
            const double c70 = c62 / c27 - c68 / c69;
            const double c71 = c28 * c57 + c19 * c70;
            const double c72 = attenuation(1, c32);
            const double c73 = 2 * c30;
            const double c74 = c70 / c73;
            const double c75 = c15 * std::pow(rhob, c53);
            const double c76 = 0.4388365084415759e-1 * ( c31 * c74 + c30 * c75) ;
            const double c77 = c72 * c76;
            const double c78 = 2 * c4;
            const double c79 = 1 / c78;
            const double c80 = c79 / c2;
            const double c81 = 2 * c5 * c80;
            const double c82 = 0.0042 * c81;
            const double c83 = c80 / c41;
            const double c84 = 0.0252 * c79;
            const double c85 = c9 * c83 + c8 * c84;
            const double c86 = c85 / c2;
            const double c87 = c86 * c7;
            const double c88 = c82 / c11 - c87 / c47;
            const double c89 = c2 * c88;
            const double c90 = c88 / c51;
            const double c91 = 0.4388365084415759e-1 * c16 * c90;
            const double c92 = c50 * c91;
            const double c93 = 2 * c20;
            const double c94 = 1 / c93;
            const double c95 = c94 / c19;
            const double c96 = 2 * c21 * c95;
            const double c97 = 0.0042 * c96;
            const double c98 = c95 / c63;
            const double c99 = 0.0252 * c94;
            const double c100 = c25 * c98 + c24 * c99;
            const double c101 = c100 / c19;
            const double c102 = c101 * c23;
            const double c103 = c97 / c27 - c102 / c69;
            const double c104 = c19 * c103;
            const double c105 = c103 / c73;
            const double c106 = 0.4388365084415759e-1 * c31 * c105;
            const double c107 = c72 * c106;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c18 * c49 + c13 * c56)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c33 * c71 + c29 * c77)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c18 * c89 + c13 * c92)  : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c33 * c104 + c29 * c107)  : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c108 = c34 - 1;
            const double c109 = c1 * c34 * std::pow(rhoa, c108);
            const double c110 =  - c4 * c109;
            const double c111 = 2 * c2 * c35;
            const double c112 = c111 * c36;
            const double c113 = std::pow(c37, 2);
            const double c114 = c110 / c37 - c112 / c113;
            const double c115 = 2 * ( std::pow(c38, 2) + c5 * c114) ;
            const double c116 = 0.0042 * c115;
            const double c117 = c45 * c40;
            const double c118 = 2 * c41;
            const double c119 = c39 / c118;
            const double c120 = c119 * c38;
            const double c121 = std::pow(c41, 2);
            const double c122 = c114 / c41 - c120 / c121;
            const double c123 = c9 * c122;
            const double c124 = c35 * c43;
            const double c125 = c10 * c109 + c124;
            const double c126 = c111 * c44;
            const double c127 = c123 / c2 - c124 / c37 - ( c125 / c37 - c126 / c113) ;
            const double c128 = c7 * c127 + c117;
            const double c129 = 2 * c11 * c45;
            const double c130 = c129 * c46;
            const double c131 = std::pow(c47, 2);
            const double c132 = c116 / c11 - c117 / c47 - ( c128 / c47 - c130 / c131) ;
            const double c133 = c35 * c48 + c12 * c109 + c48 * c35 + c2 * c132;
            const double c134 = attenuation(2, c17);
            const double c135 = c134 * c55;
            const double c136 = 2 * c52;
            const double c137 = c136 * c48;
            const double c138 = std::pow(c51, 2);
            const double c139 = c132 / c51 - c137 / c138;
            const double c140 = c53 - 1;
            const double c141 = c15 * c53 * std::pow(rhoa, c140);
            const double c142 = 0.4388365084415759e-1 * ( c52 * c54 + c16 * c139 + c54 * c52 + c14 * c141) ;
            const double c143 = c55 * c135 + c50 * c142;
            const double c144 =  - c35 * c79;
            const double c145 = c144 / c37;
            const double c146 = 2 * ( c38 * c80 + c5 * c145) ;
            const double c147 = 0.0042 * c146;
            const double c148 = c86 * c40;
            const double c149 = c81 / c118;
            const double c150 = c149 * c38;
            const double c151 = c145 / c41 - c150 / c121;
            const double c152 = c42 * c84 + c9 * c151;
            const double c153 = c35 * c85;
            const double c154 = c152 / c2 - c153 / c37;
            const double c155 = c7 * c154 + c45 * c82;
            const double c156 = 2 * c11 * c86;
            const double c157 = c156 * c46;
            const double c158 = c147 / c11 - c148 / c47 - ( c155 / c47 - c157 / c131) ;
            const double c159 = c35 * c88 + c2 * c158;
            const double c160 = c134 * c91;
            const double c161 = 2 * c90;
            const double c162 = c161 * c48;
            const double c163 = c158 / c51 - c162 / c138;
            const double c164 = 0.4388365084415759e-1 * ( c16 * c163 + c54 * c90) ;
            const double c165 = c55 * c160 + c50 * c164;
            const double c166 = c1 * c34 * std::pow(rhob, c108);
            const double c167 =  - c20 * c166;
            const double c168 = 2 * c19 * c57;
            const double c169 = c168 * c58;
            const double c170 = std::pow(c59, 2);
            const double c171 = c167 / c59 - c169 / c170;
            const double c172 = 2 * ( std::pow(c60, 2) + c21 * c171) ;
            const double c173 = 0.0042 * c172;
            const double c174 = c67 * c62;
            const double c175 = 2 * c63;
            const double c176 = c61 / c175;
            const double c177 = c176 * c60;
            const double c178 = std::pow(c63, 2);
            const double c179 = c171 / c63 - c177 / c178;
            const double c180 = c25 * c179;
            const double c181 = c57 * c65;
            const double c182 = c26 * c166 + c181;
            const double c183 = c168 * c66;
            const double c184 = c180 / c19 - c181 / c59 - ( c182 / c59 - c183 / c170) ;
            const double c185 = c23 * c184 + c174;
            const double c186 = 2 * c27 * c67;
            const double c187 = c186 * c68;
            const double c188 = std::pow(c69, 2);
            const double c189 = c173 / c27 - c174 / c69 - ( c185 / c69 - c187 / c188) ;
            const double c190 = c57 * c70 + c28 * c166 + c70 * c57 + c19 * c189;
            const double c191 = attenuation(2, c32);
            const double c192 = c191 * c76;
            const double c193 = 2 * c74;
            const double c194 = c193 * c70;
            const double c195 = std::pow(c73, 2);
            const double c196 = c189 / c73 - c194 / c195;
            const double c197 = c15 * c53 * std::pow(rhob, c140);
            const double c198 = 0.4388365084415759e-1 * ( c74 * c75 + c31 * c196 + c75 * c74 + c30 * c197) ;
            const double c199 = c76 * c192 + c72 * c198;
            const double c200 =  - c57 * c94;
            const double c201 = c200 / c59;
            const double c202 = 2 * ( c60 * c95 + c21 * c201) ;
            const double c203 = 0.0042 * c202;
            const double c204 = c101 * c62;
            const double c205 = c96 / c175;
            const double c206 = c205 * c60;
            const double c207 = c201 / c63 - c206 / c178;
            const double c208 = c64 * c99 + c25 * c207;
            const double c209 = c57 * c100;
            const double c210 = c208 / c19 - c209 / c59;
            const double c211 = c23 * c210 + c67 * c97;
            const double c212 = 2 * c27 * c101;
            const double c213 = c212 * c68;
            const double c214 = c203 / c27 - c204 / c69 - ( c211 / c69 - c213 / c188) ;
            const double c215 = c57 * c103 + c19 * c214;
            const double c216 = c191 * c106;
            const double c217 = 2 * c105;
            const double c218 = c217 * c70;
            const double c219 = c214 / c73 - c218 / c195;
            const double c220 = 0.4388365084415759e-1 * ( c31 * c219 + c75 * c105) ;
            const double c221 = c76 * c216 + c72 * c220;
            const double c222 = 2 * c79;
            const double c223 =  - c222;
            const double c224 = std::pow(c78, 2);
            const double c225 = c223 / c224;
            const double c226 = c225 / c2;
            const double c227 = 2 * ( std::pow(c80, 2) + c5 * c226) ;
            const double c228 = 0.0042 * c227;
            const double c229 = c86 * c82;
            const double c230 = c149 * c80;
            const double c231 = c226 / c41 - c230 / c121;
            const double c232 = 0.0252 * c225;
            const double c233 = c83 * c84 + c9 * c231 + c84 * c83 + c8 * c232;
            const double c234 = c233 / c2;
            const double c235 = c7 * c234 + c229;
            const double c236 = c156 * c87;
            const double c237 = c228 / c11 - c229 / c47 - ( c235 / c47 - c236 / c131) ;
            const double c238 = c2 * c237;
            const double c239 = c161 * c88;
            const double c240 = c237 / c51 - c239 / c138;
            const double c241 = 0.4388365084415759e-1 * c16 * c240;
            const double c242 = c91 * c160 + c50 * c241;
            const double c243 = 2 * c94;
            const double c244 =  - c243;
            const double c245 = std::pow(c93, 2);
            const double c246 = c244 / c245;
            const double c247 = c246 / c19;
            const double c248 = 2 * ( std::pow(c95, 2) + c21 * c247) ;
            const double c249 = 0.0042 * c248;
            const double c250 = c101 * c97;
            const double c251 = c205 * c95;
            const double c252 = c247 / c63 - c251 / c178;
            const double c253 = 0.0252 * c246;
            const double c254 = c98 * c99 + c25 * c252 + c99 * c98 + c24 * c253;
            const double c255 = c254 / c19;
            const double c256 = c23 * c255 + c250;
            const double c257 = c212 * c102;
            const double c258 = c249 / c27 - c250 / c69 - ( c256 / c69 - c257 / c188) ;
            const double c259 = c19 * c258;
            const double c260 = c217 * c103;
            const double c261 = c258 / c73 - c260 / c195;
            const double c262 = 0.4388365084415759e-1 * c31 * c261;
            const double c263 = c106 * c216 + c72 * c262;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c49 * c56 + c18 * c133 + c56 * c49 + c13 * c143)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c49 * c92 + c18 * c159 + c56 * c89 + c13 * c165)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c71 * c77 + c33 * c190 + c77 * c71 + c29 * c199)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c71 * c107 + c33 * c215 + c77 * c104 + c29 * c221)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c89 * c92 + c18 * c238 + c92 * c89 + c13 * c242)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c104 * c107 + c33 * c259 + c107 * c104 + c29 * c263)  : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c264 = c56 * c133;
            const double c265 = c49 * c143;
            const double c266 = c48 * c109;
            const double c267 = c35 * c132;
            const double c268 = c108 - 1;
            const double c269 = c1 * c34 * c108 * std::pow(rhoa, c268);
            const double c270 = c111 * c110;
            const double c271 = 2 * ( std::pow(c35, 2) + c2 * c109) ;
            const double c272 = 2 * c37 * c111;
            const double c273 = std::pow(c113, 2);
            const double c274 = (  - c4 * c269)  / c37 - c270 / c113 - ( ( c36 * c271 + c270)  / c113 - ( c272 * c112)  / c273) ;
            const double c275 = c45 * c116;
            const double c276 = c40 * c127 + c275;
            const double c277 = c119 * c114;
            const double c278 = std::pow(c118, 2);
            const double c279 = std::pow(c121, 2);
            const double c280 = c35 * c123;
            const double c281 = c43 * c109 + c280;
            const double c282 = c111 * c125;
            const double c283 = c129 * c128;
            const double c284 = std::pow(c131, 2);
            const double c285 = ( 0.0042 * 2 * ( 2 * c38 * c114 + c114 * c38 + c5 * c274) )  / c11 - c275 / c47 - ( c276 / c47 - ( c129 * c117)  / c131)  - ( ( c127 * c40 + c7 * ( ( c9 * ( c274 / c41 - c277 / c121 - ( ( c38 * ( c115 / c118 - ( 2 * c119 * c39)  / c278)  + c277)  / c121 - ( 2 * c41 * c119 * c120)  / c279) ) )  / c2 - c280 / c37 - ( c281 / c37 - ( c111 * c124)  / c113)  - ( ( c109 * c43 + c10 * c269 + c281)  / c37 - c282 / c113 - ( ( c44 * c271 + c282)  / c113 - ( c272 * c126)  / c273) ) )  + c276)  / c47 - c283 / c131 - ( ( c46 * 2 * ( std::pow(c45, 2) + c11 * c127)  + c283)  / c131 - ( 2 * c47 * c129 * c130)  / c284) ) ;
            const double c286 = attenuation(3, c17);
            const double c287 = c54 * c139;
            const double c288 = c52 * c141;
            const double c289 = c136 * c132;
            const double c290 = std::pow(c138, 2);
            const double c291 = c140 - 1;
            const double c292 = c56 * c159;
            const double c293 = c49 * c165;
            const double c294 = c35 * c158;
            const double c295 = (  - c109 * c79)  / c37 - ( c111 * c144)  / c113;
            const double c296 = c40 * c154 + c45 * c147;
            const double c297 = 2 * c149;
            const double c298 = 2 * c41 * c149;
            const double c299 = c35 * c152;
            const double c300 = 2 * c47 * c156;
            const double c301 = ( 0.0042 * 2 * ( 2 * c38 * c145 + c114 * c80 + c5 * c295) )  / c11 - ( c86 * c116)  / c47 - ( c296 / c47 - ( c156 * c117)  / c131)  - ( ( c127 * c82 + c7 * ( ( c122 * c84 + c9 * ( c295 / c41 - ( c149 * c114)  / c121 - ( ( c38 * ( c146 / c118 - ( c297 * c39)  / c278)  + c119 * c145)  / c121 - ( c298 * c120)  / c279) ) )  / c2 - c299 / c37 - ( ( c109 * c85 + c299)  / c37 - ( c111 * c153)  / c113) )  + c296)  / c47 - ( c156 * c128)  / c131 - ( ( c46 * 2 * ( c45 * c86 + c11 * c154)  + c129 * c155)  / c131 - ( c300 * c130)  / c284) ) ;
            const double c302 = c286 * c91;
            const double c303 = c54 * c163;
            const double c304 = 2 * c51 * c161;
            const double c305 = (  - c35 * c225)  / c37;
            const double c306 = c86 * c147;
            const double c307 = c149 * c145;
            const double c308 = c227 / c118 - ( c297 * c81)  / c278;
            const double c309 = c156 * c155;
            const double c310 = 2 * ( std::pow(c86, 2) + c11 * c234) ;
            const double c311 = ( 0.0042 * 2 * ( c80 * c145 + c38 * c226 + c145 * c80 + c5 * c305) )  / c11 - c306 / c47 - ( ( c40 * c234 + c306)  / c47 - ( c156 * c148)  / c131)  - ( ( c154 * c82 + c7 * ( ( c84 * c151 + c42 * c232 + c151 * c84 + c9 * ( c305 / c41 - c307 / c121 - ( ( c38 * c308 + c307)  / c121 - ( c298 * c150)  / c279) ) )  / c2 - ( c35 * c233)  / c37)  + c82 * c154 + c45 * c228)  / c47 - c309 / c131 - ( ( c46 * c310 + c309)  / c131 - ( c300 * c157)  / c284) ) ;
            const double c312 = c91 * c302 + c134 * c241;
            const double c313 = c161 * c158;
            const double c314 = 2 * c240;
            const double c315 = c77 * c190;
            const double c316 = c71 * c199;
            const double c317 = c70 * c166;
            const double c318 = c57 * c189;
            const double c319 = c1 * c34 * c108 * std::pow(rhob, c268);
            const double c320 = c168 * c167;
            const double c321 = 2 * ( std::pow(c57, 2) + c19 * c166) ;
            const double c322 = 2 * c59 * c168;
            const double c323 = std::pow(c170, 2);
            const double c324 = (  - c20 * c319)  / c59 - c320 / c170 - ( ( c58 * c321 + c320)  / c170 - ( c322 * c169)  / c323) ;
            const double c325 = c67 * c173;
            const double c326 = c62 * c184 + c325;
            const double c327 = c176 * c171;
            const double c328 = std::pow(c175, 2);
            const double c329 = std::pow(c178, 2);
            const double c330 = c57 * c180;
            const double c331 = c65 * c166 + c330;
            const double c332 = c168 * c182;
            const double c333 = c186 * c185;
            const double c334 = std::pow(c188, 2);
            const double c335 = ( 0.0042 * 2 * ( 2 * c60 * c171 + c171 * c60 + c21 * c324) )  / c27 - c325 / c69 - ( c326 / c69 - ( c186 * c174)  / c188)  - ( ( c184 * c62 + c23 * ( ( c25 * ( c324 / c63 - c327 / c178 - ( ( c60 * ( c172 / c175 - ( 2 * c176 * c61)  / c328)  + c327)  / c178 - ( 2 * c63 * c176 * c177)  / c329) ) )  / c19 - c330 / c59 - ( c331 / c59 - ( c168 * c181)  / c170)  - ( ( c166 * c65 + c26 * c319 + c331)  / c59 - c332 / c170 - ( ( c66 * c321 + c332)  / c170 - ( c322 * c183)  / c323) ) )  + c326)  / c69 - c333 / c188 - ( ( c68 * 2 * ( std::pow(c67, 2) + c27 * c184)  + c333)  / c188 - ( 2 * c69 * c186 * c187)  / c334) ) ;
            const double c336 = attenuation(3, c32);
            const double c337 = c75 * c196;
            const double c338 = c74 * c197;
            const double c339 = c193 * c189;
            const double c340 = std::pow(c195, 2);
            const double c341 = c77 * c215;
            const double c342 = c71 * c221;
            const double c343 = c57 * c214;
            const double c344 = (  - c166 * c94)  / c59 - ( c168 * c200)  / c170;
            const double c345 = c62 * c210 + c67 * c203;
            const double c346 = 2 * c205;
            const double c347 = 2 * c63 * c205;
            const double c348 = c57 * c208;
            const double c349 = 2 * c69 * c212;
            const double c350 = ( 0.0042 * 2 * ( 2 * c60 * c201 + c171 * c95 + c21 * c344) )  / c27 - ( c101 * c173)  / c69 - ( c345 / c69 - ( c212 * c174)  / c188)  - ( ( c184 * c97 + c23 * ( ( c179 * c99 + c25 * ( c344 / c63 - ( c205 * c171)  / c178 - ( ( c60 * ( c202 / c175 - ( c346 * c61)  / c328)  + c176 * c201)  / c178 - ( c347 * c177)  / c329) ) )  / c19 - c348 / c59 - ( ( c166 * c100 + c348)  / c59 - ( c168 * c209)  / c170) )  + c345)  / c69 - ( c212 * c185)  / c188 - ( ( c68 * 2 * ( c67 * c101 + c27 * c210)  + c186 * c211)  / c188 - ( c349 * c187)  / c334) ) ;
            const double c351 = c336 * c106;
            const double c352 = c75 * c219;
            const double c353 = 2 * c73 * c217;
            const double c354 = (  - c57 * c246)  / c59;
            const double c355 = c101 * c203;
            const double c356 = c205 * c201;
            const double c357 = c248 / c175 - ( c346 * c96)  / c328;
            const double c358 = c212 * c211;
            const double c359 = 2 * ( std::pow(c101, 2) + c27 * c255) ;
            const double c360 = ( 0.0042 * 2 * ( c95 * c201 + c60 * c247 + c201 * c95 + c21 * c354) )  / c27 - c355 / c69 - ( ( c62 * c255 + c355)  / c69 - ( c212 * c204)  / c188)  - ( ( c210 * c97 + c23 * ( ( c99 * c207 + c64 * c253 + c207 * c99 + c25 * ( c354 / c63 - c356 / c178 - ( ( c60 * c357 + c356)  / c178 - ( c347 * c206)  / c329) ) )  / c19 - ( c57 * c254)  / c59)  + c97 * c210 + c67 * c249)  / c69 - c358 / c188 - ( ( c68 * c359 + c358)  / c188 - ( c349 * c213)  / c334) ) ;
            const double c361 = c106 * c351 + c191 * c262;
            const double c362 = c217 * c214;
            const double c363 = 2 * c261;
            const double c364 = c92 * c238;
            const double c365 = c89 * c242;
            const double c366 = (  - 2 * c225)  / c224 - ( 2 * c78 * c222 * c223)  / std::pow(c224, 2);
            const double c367 = c366 / c2;
            const double c368 = c86 * c228;
            const double c369 = c82 * c234 + c368;
            const double c370 = c84 * c231;
            const double c371 = c83 * c232;
            const double c372 = c149 * c226;
            const double c373 = c156 * c235;
            const double c374 = ( 0.0042 * 2 * ( 2 * c80 * c226 + c226 * c80 + c5 * c367) )  / c11 - c368 / c47 - ( c369 / c47 - ( c156 * c229)  / c131)  - ( ( c234 * c82 + c7 * ( c370 + c371 + c231 * c84 + c9 * ( c367 / c41 - c372 / c121 - ( ( c80 * c308 + c372)  / c121 - ( c298 * c230)  / c279) )  + c371 + c370 + c232 * c83 + c8 * 0.0252 * c366)  / c2 + c369)  / c47 - c373 / c131 - ( ( c87 * c310 + c373)  / c131 - ( c300 * c236)  / c284) ) ;
            const double c375 = c161 * c237;
            const double c376 = c107 * c259;
            const double c377 = c104 * c263;
            const double c378 = (  - 2 * c246)  / c245 - ( 2 * c93 * c243 * c244)  / std::pow(c245, 2);
            const double c379 = c378 / c19;
            const double c380 = c101 * c249;
            const double c381 = c97 * c255 + c380;
            const double c382 = c99 * c252;
            const double c383 = c98 * c253;
            const double c384 = c205 * c247;
            const double c385 = c212 * c256;
            const double c386 = ( 0.0042 * 2 * ( 2 * c95 * c247 + c247 * c95 + c21 * c379) )  / c27 - c380 / c69 - ( c381 / c69 - ( c212 * c250)  / c188)  - ( ( c255 * c97 + c23 * ( c382 + c383 + c252 * c99 + c25 * ( c379 / c63 - c384 / c178 - ( ( c95 * c357 + c384)  / c178 - ( c347 * c251)  / c329) )  + c383 + c382 + c253 * c98 + c24 * 0.0252 * c378)  / c19 + c381)  / c69 - c385 / c188 - ( ( c102 * c359 + c385)  / c188 - ( c349 * c257)  / c334) ) ;
            const double c387 = c217 * c258;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c264 + c265 + c133 * c56 + c18 * ( c266 + c267 + c109 * c48 + c12 * c269 + c267 + c266 + c132 * c35 + c2 * c285)  + c265 + c264 + c143 * c49 + c13 * ( c135 * c142 + c55 * ( c55 * c286 * c55 + c134 * c142)  + c142 * c135 + c50 * 0.4388365084415759e-1 * ( c287 + c288 + c139 * c54 + c16 * ( c285 / c51 - c289 / c138 - ( ( c48 * 2 * c139 + c289)  / c138 - ( 2 * c51 * c136 * c137)  / c290) )  + c288 + c287 + c141 * c52 + c14 * c15 * c53 * c140 * std::pow(rhoa, c291)) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c292 + c293 + c133 * c92 + c18 * ( c294 + c109 * c88 + c294 + c2 * c301)  + c293 + c292 + c143 * c89 + c13 * ( c135 * c164 + c55 * ( c55 * c302 + c134 * c164)  + c142 * c160 + c50 * 0.4388365084415759e-1 * ( c303 + c16 * ( c301 / c51 - ( c161 * c132)  / c138 - ( ( c48 * 2 * c163 + c136 * c158)  / c138 - ( c304 * c137)  / c290) )  + c303 + c141 * c90) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c92 * c159 + c49 * c242 + c159 * c92 + c18 * ( c35 * c237 + c2 * c311)  + c89 * c165 + c56 * c238 + c165 * c89 + c13 * ( c160 * c164 + c55 * c312 + c164 * c160 + c50 * 0.4388365084415759e-1 * ( c16 * ( c311 / c51 - c313 / c138 - ( ( c48 * c314 + c313)  / c138 - ( c304 * c162)  / c290) )  + c54 * c240) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c315 + c316 + c190 * c77 + c33 * ( c317 + c318 + c166 * c70 + c28 * c319 + c318 + c317 + c189 * c57 + c19 * c335)  + c316 + c315 + c199 * c71 + c29 * ( c192 * c198 + c76 * ( c76 * c336 * c76 + c191 * c198)  + c198 * c192 + c72 * 0.4388365084415759e-1 * ( c337 + c338 + c196 * c75 + c31 * ( c335 / c73 - c339 / c195 - ( ( c70 * 2 * c196 + c339)  / c195 - ( 2 * c73 * c193 * c194)  / c340) )  + c338 + c337 + c197 * c74 + c30 * c15 * c53 * c140 * std::pow(rhob, c291)) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c341 + c342 + c190 * c107 + c33 * ( c343 + c166 * c103 + c343 + c19 * c350)  + c342 + c341 + c199 * c104 + c29 * ( c192 * c220 + c76 * ( c76 * c351 + c191 * c220)  + c198 * c216 + c72 * 0.4388365084415759e-1 * ( c352 + c31 * ( c350 / c73 - ( c217 * c189)  / c195 - ( ( c70 * 2 * c219 + c193 * c214)  / c195 - ( c353 * c194)  / c340) )  + c352 + c197 * c105) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c107 * c215 + c71 * c263 + c215 * c107 + c33 * ( c57 * c258 + c19 * c360)  + c104 * c221 + c77 * c259 + c221 * c104 + c29 * ( c216 * c220 + c76 * c361 + c220 * c216 + c72 * 0.4388365084415759e-1 * ( c31 * ( c360 / c73 - c362 / c195 - ( ( c70 * c363 + c362)  / c195 - ( c353 * c218)  / c340) )  + c75 * c261) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - ( c364 + c365 + c238 * c92 + c18 * c2 * c374 + c365 + c364 + c242 * c89 + c13 * ( c160 * c241 + c91 * c312 + c241 * c160 + c50 * 0.4388365084415759e-1 * c16 * ( c374 / c51 - c375 / c138 - ( ( c88 * c314 + c375)  / c138 - ( c304 * c239)  / c290) ) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - ( c376 + c377 + c259 * c107 + c33 * c19 * c386 + c377 + c376 + c263 * c104 + c29 * ( c216 * c262 + c106 * c361 + c262 * c216 + c72 * 0.4388365084415759e-1 * c31 * ( c386 / c73 - c387 / c195 - ( ( c103 * c363 + c387)  / c195 - ( c353 * c260)  / c340) ) ) )  : 0.);


            return result;
        }
    }
}

