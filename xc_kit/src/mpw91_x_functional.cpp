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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = std::pow(rhob, c1);
            const double c4 = 1. / 3.;
            const double c5 = 3. * std::pow(6. / Pi, c4);
            const double c6 = std::sqrt(gammaaa);
            const double c7 = c6 / c2;
            const double c8 = std::pow(c7, 2);
            const double c9 = 0.00426 - 5. * std::pow(36. * Pi, -5. / 3.);
            const double c10 = c9 * c8;
            const double c11 = std::exp( - 1.6455 * c8);
            const double c12 = std::pow(c7, 3.72);
            const double c13 = 0.00426 * c8 - c10 * c11 - 0.000001 * c12;
            const double c14 = std::asinh(c7);
            const double c15 = 0.02556 * c6;
            const double c16 = c14 * c15;
            const double c17 = std::pow(4 * Pi, c4);
            const double c18 = std::pow(3., c1);
            const double c19 = c16 / c2 + ( 0.000002 * c12 * c17)  / c18 + 1;
            const double c20 = std::pow(c19, -1);
            const double c21 = c13 * c20;
            const double c22 = std::sqrt(gammabb);
            const double c23 = c22 / c3;
            const double c24 = std::pow(c23, 2);
            const double c25 = c9 * c24;
            const double c26 = std::exp( - 1.6455 * c24);
            const double c27 = std::pow(c23, 3.72);
            const double c28 = 0.00426 * c24 - c25 * c26 - 0.000001 * c27;
            const double c29 = std::asinh(c23);
            const double c30 = 0.02556 * c22;
            const double c31 = c29 * c30;
            const double c32 = c31 / c3 + ( 0.000002 * c27 * c17)  / c18 + 1;
            const double c33 = std::pow(c32, -1);
            const double c34 = c28 * c33;
            result.e =  - ( ( ( c2 + c3)  * c5)  / 4. + (rhoa >= eps ? c2 * c21 : 0.) + (rhob >= eps ? c3 * c34 : 0.)) ;


            if (n < 1)
                return result;

            // First derivatives

            const double c35 = c1 - 1;
            const double c36 = c1 * std::pow(rhoa, c35);
            const double c37 =  - c36 * c6;
            const double c38 = std::pow(c2, 2);
            const double c39 = c37 / c38;
            const double c40 = 2 * c7 * c39;
            const double c41 = c9 * c40;
            const double c42 =  - 1.6455 * c40;
            const double c43 = c11 * c42;
            const double c44 = std::pow(c7, 2.72);
            const double c45 = 3.72 * c44 * c39;
            const double c46 = 0.00426 * c40 - ( c11 * c41 + c10 * c43)  - 0.000001 * c45;
            const double c47 = std::pow(c19, -2);
            const double c48 = std::sqrt(c8 + 1);
            const double c49 = c39 / c48;
            const double c50 = c15 * c49;
            const double c51 = c36 * c16;
            const double c52 = c50 / c2 - c51 / c38 + ( 0.000002 * c17 * c45)  / c18;
            const double c53 =  - c47 * c52;
            const double c54 = c20 * c46 + c13 * c53;
            const double c55 = c1 * std::pow(rhob, c35);
            const double c56 =  - c55 * c22;
            const double c57 = std::pow(c3, 2);
            const double c58 = c56 / c57;
            const double c59 = 2 * c23 * c58;
            const double c60 = c9 * c59;
            const double c61 =  - 1.6455 * c59;
            const double c62 = c26 * c61;
            const double c63 = std::pow(c23, 2.72);
            const double c64 = 3.72 * c63 * c58;
            const double c65 = 0.00426 * c59 - ( c26 * c60 + c25 * c62)  - 0.000001 * c64;
            const double c66 = std::pow(c32, -2);
            const double c67 = std::sqrt(c24 + 1);
            const double c68 = c58 / c67;
            const double c69 = c30 * c68;
            const double c70 = c55 * c31;
            const double c71 = c69 / c3 - c70 / c57 + ( 0.000002 * c17 * c64)  / c18;
            const double c72 =  - c66 * c71;
            const double c73 = c33 * c65 + c28 * c72;
            const double c74 = 2 * c6;
            const double c75 = 1 / c74;
            const double c76 = c75 / c2;
            const double c77 = 2 * c7 * c76;
            const double c78 = c9 * c77;
            const double c79 =  - 1.6455 * c77;
            const double c80 = c11 * c79;
            const double c81 = 3.72 * c44 * c76;
            const double c82 = 0.00426 * c77 - ( c11 * c78 + c10 * c80)  - 0.000001 * c81;
            const double c83 = c76 / c48;
            const double c84 = 0.02556 * c75;
            const double c85 = c15 * c83 + c14 * c84;
            const double c86 = c85 / c2 + ( 0.000002 * c17 * c81)  / c18;
            const double c87 =  - c47 * c86;
            const double c88 = c20 * c82 + c13 * c87;
            const double c89 = 2 * c22;
            const double c90 = 1 / c89;
            const double c91 = c90 / c3;
            const double c92 = 2 * c23 * c91;
            const double c93 = c9 * c92;
            const double c94 =  - 1.6455 * c92;
            const double c95 = c26 * c94;
            const double c96 = 3.72 * c63 * c91;
            const double c97 = 0.00426 * c92 - ( c26 * c93 + c25 * c95)  - 0.000001 * c96;
            const double c98 = c91 / c67;
            const double c99 = 0.02556 * c90;
            const double c100 = c30 * c98 + c29 * c99;
            const double c101 = c100 / c3 + ( 0.000002 * c17 * c96)  / c18;
            const double c102 =  - c66 * c101;
            const double c103 = c33 * c97 + c28 * c102;
            if (rhoa >= eps)
                result.de_dra =  - ( ( c5 * c36)  / 4. + (rhoa >= eps ? c21 * c36 + c2 * c54 : 0.)) ;
            if (rhob >= eps)
                result.de_drb =  - ( ( c5 * c55)  / 4. + (rhob >= eps ? c34 * c55 + c3 * c73 : 0.)) ;
            if (gammaaa >= eps_gamma)
                result.de_dgaa =  - (rhoa >= eps ? c2 * c88 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb =  - (rhob >= eps ? c3 * c103 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c104 = c35 - 1;
            const double c105 = c1 * c35 * std::pow(rhoa, c104);
            const double c106 =  - c6 * c105;
            const double c107 = 2 * c2 * c36;
            const double c108 = c107 * c37;
            const double c109 = std::pow(c38, 2);
            const double c110 = c106 / c38 - c108 / c109;
            const double c111 = 2 * ( std::pow(c39, 2) + c7 * c110) ;
            const double c112 = c9 * c111;
            const double c113 =  - 1.6455 * c111;
            const double c114 = c42 * c43 + c11 * c113;
            const double c115 = std::pow(c7, 1.72);
            const double c116 = 2.72 * c115 * c39;
            const double c117 = 3.72 * ( c39 * c116 + c44 * c110) ;
            const double c118 = 0.00426 * c111 - ( c41 * c43 + c11 * c112 + c43 * c41 + c10 * c114)  - 0.000001 * c117;
            const double c119 = std::pow(c19, -3);
            const double c120 = -2 * c119 * c52;
            const double c121 = 2 * c48;
            const double c122 = c40 / c121;
            const double c123 = c122 * c39;
            const double c124 = std::pow(c48, 2);
            const double c125 = c110 / c48 - c123 / c124;
            const double c126 = c15 * c125;
            const double c127 = c36 * c50;
            const double c128 = c16 * c105 + c127;
            const double c129 = c107 * c51;
            const double c130 = c126 / c2 - c127 / c38 - ( c128 / c38 - c129 / c109)  + ( 0.000002 * c17 * c117)  / c18;
            const double c131 =  - ( c52 * c120 + c47 * c130) ;
            const double c132 = c46 * c53 + c20 * c118 + c53 * c46 + c13 * c131;
            const double c133 =  - c36 * c75;
            const double c134 = c133 / c38;
            const double c135 = 2 * ( c39 * c76 + c7 * c134) ;
            const double c136 = c9 * c135;
            const double c137 =  - 1.6455 * c135;
            const double c138 = c42 * c80 + c11 * c137;
            const double c139 = 2.72 * c115 * c76;
            const double c140 = 3.72 * ( c39 * c139 + c44 * c134) ;
            const double c141 = 0.00426 * c135 - ( c41 * c80 + c11 * c136 + c43 * c78 + c10 * c138)  - 0.000001 * c140;
            const double c142 = -2 * c119 * c86;
            const double c143 = c77 / c121;
            const double c144 = c143 * c39;
            const double c145 = c134 / c48 - c144 / c124;
            const double c146 = c49 * c84 + c15 * c145;
            const double c147 = c36 * c85;
            const double c148 = c146 / c2 - c147 / c38 + ( 0.000002 * c17 * c140)  / c18;
            const double c149 =  - ( c52 * c142 + c47 * c148) ;
            const double c150 = c46 * c87 + c20 * c141 + c53 * c82 + c13 * c149;
            const double c151 = c1 * c35 * std::pow(rhob, c104);
            const double c152 =  - c22 * c151;
            const double c153 = 2 * c3 * c55;
            const double c154 = c153 * c56;
            const double c155 = std::pow(c57, 2);
            const double c156 = c152 / c57 - c154 / c155;
            const double c157 = 2 * ( std::pow(c58, 2) + c23 * c156) ;
            const double c158 = c9 * c157;
            const double c159 =  - 1.6455 * c157;
            const double c160 = c61 * c62 + c26 * c159;
            const double c161 = std::pow(c23, 1.72);
            const double c162 = 2.72 * c161 * c58;
            const double c163 = 3.72 * ( c58 * c162 + c63 * c156) ;
            const double c164 = 0.00426 * c157 - ( c60 * c62 + c26 * c158 + c62 * c60 + c25 * c160)  - 0.000001 * c163;
            const double c165 = std::pow(c32, -3);
            const double c166 = -2 * c165 * c71;
            const double c167 = 2 * c67;
            const double c168 = c59 / c167;
            const double c169 = c168 * c58;
            const double c170 = std::pow(c67, 2);
            const double c171 = c156 / c67 - c169 / c170;
            const double c172 = c30 * c171;
            const double c173 = c55 * c69;
            const double c174 = c31 * c151 + c173;
            const double c175 = c153 * c70;
            const double c176 = c172 / c3 - c173 / c57 - ( c174 / c57 - c175 / c155)  + ( 0.000002 * c17 * c163)  / c18;
            const double c177 =  - ( c71 * c166 + c66 * c176) ;
            const double c178 = c65 * c72 + c33 * c164 + c72 * c65 + c28 * c177;
            const double c179 =  - c55 * c90;
            const double c180 = c179 / c57;
            const double c181 = 2 * ( c58 * c91 + c23 * c180) ;
            const double c182 = c9 * c181;
            const double c183 =  - 1.6455 * c181;
            const double c184 = c61 * c95 + c26 * c183;
            const double c185 = 2.72 * c161 * c91;
            const double c186 = 3.72 * ( c58 * c185 + c63 * c180) ;
            const double c187 = 0.00426 * c181 - ( c60 * c95 + c26 * c182 + c62 * c93 + c25 * c184)  - 0.000001 * c186;
            const double c188 = -2 * c165 * c101;
            const double c189 = c92 / c167;
            const double c190 = c189 * c58;
            const double c191 = c180 / c67 - c190 / c170;
            const double c192 = c68 * c99 + c30 * c191;
            const double c193 = c55 * c100;
            const double c194 = c192 / c3 - c193 / c57 + ( 0.000002 * c17 * c186)  / c18;
            const double c195 =  - ( c71 * c188 + c66 * c194) ;
            const double c196 = c65 * c102 + c33 * c187 + c72 * c97 + c28 * c195;
            const double c197 = 2 * c75;
            const double c198 =  - c197;
            const double c199 = std::pow(c74, 2);
            const double c200 = c198 / c199;
            const double c201 = c200 / c2;
            const double c202 = 2 * ( std::pow(c76, 2) + c7 * c201) ;
            const double c203 = c9 * c202;
            const double c204 =  - 1.6455 * c202;
            const double c205 = c79 * c80 + c11 * c204;
            const double c206 = 3.72 * ( c76 * c139 + c44 * c201) ;
            const double c207 = 0.00426 * c202 - ( c78 * c80 + c11 * c203 + c80 * c78 + c10 * c205)  - 0.000001 * c206;
            const double c208 = c143 * c76;
            const double c209 = c201 / c48 - c208 / c124;
            const double c210 = 0.02556 * c200;
            const double c211 = c83 * c84 + c15 * c209 + c84 * c83 + c14 * c210;
            const double c212 = c211 / c2 + ( 0.000002 * c17 * c206)  / c18;
            const double c213 =  - ( c86 * c142 + c47 * c212) ;
            const double c214 = c82 * c87 + c20 * c207 + c87 * c82 + c13 * c213;
            const double c215 = 2 * c90;
            const double c216 =  - c215;
            const double c217 = std::pow(c89, 2);
            const double c218 = c216 / c217;
            const double c219 = c218 / c3;
            const double c220 = 2 * ( std::pow(c91, 2) + c23 * c219) ;
            const double c221 = c9 * c220;
            const double c222 =  - 1.6455 * c220;
            const double c223 = c94 * c95 + c26 * c222;
            const double c224 = 3.72 * ( c91 * c185 + c63 * c219) ;
            const double c225 = 0.00426 * c220 - ( c93 * c95 + c26 * c221 + c95 * c93 + c25 * c223)  - 0.000001 * c224;
            const double c226 = c189 * c91;
            const double c227 = c219 / c67 - c226 / c170;
            const double c228 = 0.02556 * c218;
            const double c229 = c98 * c99 + c30 * c227 + c99 * c98 + c29 * c228;
            const double c230 = c229 / c3 + ( 0.000002 * c17 * c224)  / c18;
            const double c231 =  - ( c101 * c188 + c66 * c230) ;
            const double c232 = c97 * c102 + c33 * c225 + c102 * c97 + c28 * c231;
            if (rhoa >= eps)
                result.d2e_drara =  - ( ( c5 * c105)  / 4. + (rhoa >= eps ? c36 * c54 + c21 * c105 + c54 * c36 + c2 * c132 : 0.)) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa =  - (rhoa >= eps ? c36 * c88 + c2 * c150 : 0.);
            if (rhob >= eps)
                result.d2e_drbrb =  - ( ( c5 * c151)  / 4. + (rhob >= eps ? c55 * c73 + c34 * c151 + c73 * c55 + c3 * c178 : 0.)) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb =  - (rhob >= eps ? c55 * c103 + c3 * c196 : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa =  - (rhoa >= eps ? c2 * c214 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb =  - (rhob >= eps ? c3 * c232 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c233 = c104 - 1;
            const double c234 = c1 * c35 * c104 * std::pow(rhoa, c233);
            const double c235 = c54 * c105;
            const double c236 = c36 * c132;
            const double c237 = c53 * c118;
            const double c238 = c46 * c131;
            const double c239 = c107 * c106;
            const double c240 = 2 * ( std::pow(c36, 2) + c2 * c105) ;
            const double c241 = 2 * c38 * c107;
            const double c242 = std::pow(c109, 2);
            const double c243 = (  - c6 * c234)  / c38 - c239 / c109 - ( ( c37 * c240 + c239)  / c109 - ( c241 * c108)  / c242) ;
            const double c244 = 2 * ( 2 * c39 * c110 + c110 * c39 + c7 * c243) ;
            const double c245 = c43 * c112;
            const double c246 = c41 * c114;
            const double c247 = std::pow(c7, 0.72);
            const double c248 = 3.72 * ( c116 * c110 + c39 * 2.72 * ( c39 * 1.72 * c247 * c39 + c115 * c110)  + c110 * c116 + c44 * c243) ;
            const double c249 = std::pow(c19, -4);
            const double c250 = c122 * c110;
            const double c251 = std::pow(c121, 2);
            const double c252 = std::pow(c124, 2);
            const double c253 = c36 * c126;
            const double c254 = c50 * c105 + c253;
            const double c255 = c107 * c128;
            const double c256 = c36 * c150;
            const double c257 = c53 * c141;
            const double c258 = c46 * c149;
            const double c259 = (  - c105 * c75)  / c38 - ( c107 * c133)  / c109;
            const double c260 = 2 * ( 2 * c39 * c134 + c110 * c76 + c7 * c259) ;
            const double c261 = c43 * c136;
            const double c262 = c41 * c138;
            const double c263 = 1.72 * c247 * c76;
            const double c264 = 3.72 * ( c116 * c134 + c39 * 2.72 * ( c39 * c263 + c115 * c134)  + c110 * c139 + c44 * c259) ;
            const double c265 = -3 * c249 * c86;
            const double c266 = 2 * c143;
            const double c267 = 2 * c48 * c143;
            const double c268 = c36 * c146;
            const double c269 = (  - c36 * c200)  / c38;
            const double c270 = 2 * ( c76 * c134 + c39 * c201 + c134 * c76 + c7 * c269) ;
            const double c271 = 2.72 * ( c76 * c263 + c115 * c201) ;
            const double c272 = 3.72 * ( c139 * c134 + c39 * c271 + c134 * c139 + c44 * c269) ;
            const double c273 = -2 * ( c86 * c265 + c119 * c212) ;
            const double c274 = c143 * c134;
            const double c275 = c202 / c121 - ( c266 * c77)  / c251;
            const double c276 = c1 * c35 * c104 * std::pow(rhob, c233);
            const double c277 = c73 * c151;
            const double c278 = c55 * c178;
            const double c279 = c72 * c164;
            const double c280 = c65 * c177;
            const double c281 = c153 * c152;
            const double c282 = 2 * ( std::pow(c55, 2) + c3 * c151) ;
            const double c283 = 2 * c57 * c153;
            const double c284 = std::pow(c155, 2);
            const double c285 = (  - c22 * c276)  / c57 - c281 / c155 - ( ( c56 * c282 + c281)  / c155 - ( c283 * c154)  / c284) ;
            const double c286 = 2 * ( 2 * c58 * c156 + c156 * c58 + c23 * c285) ;
            const double c287 = c62 * c158;
            const double c288 = c60 * c160;
            const double c289 = std::pow(c23, 0.72);
            const double c290 = 3.72 * ( c162 * c156 + c58 * 2.72 * ( c58 * 1.72 * c289 * c58 + c161 * c156)  + c156 * c162 + c63 * c285) ;
            const double c291 = std::pow(c32, -4);
            const double c292 = c168 * c156;
            const double c293 = std::pow(c167, 2);
            const double c294 = std::pow(c170, 2);
            const double c295 = c55 * c172;
            const double c296 = c69 * c151 + c295;
            const double c297 = c153 * c174;
            const double c298 = c55 * c196;
            const double c299 = c72 * c187;
            const double c300 = c65 * c195;
            const double c301 = (  - c151 * c90)  / c57 - ( c153 * c179)  / c155;
            const double c302 = 2 * ( 2 * c58 * c180 + c156 * c91 + c23 * c301) ;
            const double c303 = c62 * c182;
            const double c304 = c60 * c184;
            const double c305 = 1.72 * c289 * c91;
            const double c306 = 3.72 * ( c162 * c180 + c58 * 2.72 * ( c58 * c305 + c161 * c180)  + c156 * c185 + c63 * c301) ;
            const double c307 = -3 * c291 * c101;
            const double c308 = 2 * c189;
            const double c309 = 2 * c67 * c189;
            const double c310 = c55 * c192;
            const double c311 = (  - c55 * c218)  / c57;
            const double c312 = 2 * ( c91 * c180 + c58 * c219 + c180 * c91 + c23 * c311) ;
            const double c313 = 2.72 * ( c91 * c305 + c161 * c219) ;
            const double c314 = 3.72 * ( c185 * c180 + c58 * c313 + c180 * c185 + c63 * c311) ;
            const double c315 = -2 * ( c101 * c307 + c165 * c230) ;
            const double c316 = c189 * c180;
            const double c317 = c220 / c167 - ( c308 * c92)  / c293;
            const double c318 = c87 * c207;
            const double c319 = c82 * c213;
            const double c320 = (  - 2 * c200)  / c199 - ( 2 * c74 * c197 * c198)  / std::pow(c199, 2);
            const double c321 = c320 / c2;
            const double c322 = 2 * ( 2 * c76 * c201 + c201 * c76 + c7 * c321) ;
            const double c323 = c80 * c203;
            const double c324 = c78 * c205;
            const double c325 = 3.72 * ( c139 * c201 + c76 * c271 + c201 * c139 + c44 * c321) ;
            const double c326 = c84 * c209;
            const double c327 = c83 * c210;
            const double c328 = c143 * c201;
            const double c329 = c102 * c225;
            const double c330 = c97 * c231;
            const double c331 = (  - 2 * c218)  / c217 - ( 2 * c89 * c215 * c216)  / std::pow(c217, 2);
            const double c332 = c331 / c3;
            const double c333 = 2 * ( 2 * c91 * c219 + c219 * c91 + c23 * c332) ;
            const double c334 = c95 * c221;
            const double c335 = c93 * c223;
            const double c336 = 3.72 * ( c185 * c219 + c91 * c313 + c219 * c185 + c63 * c332) ;
            const double c337 = c99 * c227;
            const double c338 = c98 * c228;
            const double c339 = c189 * c219;
            if (rhoa >= eps)
                result.d3e_drarara =  - ( ( c5 * c234)  / 4. + (rhoa >= eps ? c235 + c236 + c105 * c54 + c21 * c234 + c236 + c235 + c132 * c36 + c2 * ( c237 + c238 + c118 * c53 + c20 * ( 0.00426 * c244 - ( c245 + c246 + c112 * c43 + c11 * c9 * c244 + c246 + c245 + c114 * c41 + c10 * ( c43 * c113 + c42 * c114 + c113 * c43 + c11 * (  - 1.6455 * c244) ) )  - 0.000001 * c248)  + c238 + c237 + c131 * c46 + c13 * (  - ( c120 * c130 + c52 * -2 * ( c52 * -3 * c249 * c52 + c119 * c130)  + c130 * c120 + c47 * ( ( c15 * ( c243 / c48 - c250 / c124 - ( ( c39 * ( c111 / c121 - ( 2 * c122 * c40)  / c251)  + c250)  / c124 - ( 2 * c48 * c122 * c123)  / c252) ) )  / c2 - c253 / c38 - ( c254 / c38 - ( c107 * c127)  / c109)  - ( ( c105 * c50 + c16 * c234 + c254)  / c38 - c255 / c109 - ( ( c51 * c240 + c255)  / c109 - ( c241 * c129)  / c242) )  + ( 0.000002 * c17 * c248)  / c18) ) ) )  : 0.)) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa =  - (rhoa >= eps ? c256 + c105 * c88 + c256 + c2 * ( c257 + c258 + c118 * c87 + c20 * ( 0.00426 * c260 - ( c261 + c262 + c112 * c80 + c11 * c9 * c260 + c262 + c261 + c114 * c78 + c10 * ( c43 * c137 + c42 * c138 + c113 * c80 + c11 * (  - 1.6455 * c260) ) )  - 0.000001 * c264)  + c258 + c257 + c131 * c82 + c13 * (  - ( c120 * c148 + c52 * -2 * ( c52 * c265 + c119 * c148)  + c130 * c142 + c47 * ( ( c125 * c84 + c15 * ( c259 / c48 - ( c143 * c110)  / c124 - ( ( c39 * ( c135 / c121 - ( c266 * c40)  / c251)  + c122 * c134)  / c124 - ( c267 * c123)  / c252) ) )  / c2 - c268 / c38 - ( ( c105 * c85 + c268)  / c38 - ( c107 * c147)  / c109)  + ( 0.000002 * c17 * c264)  / c18) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa =  - (rhoa >= eps ? c36 * c214 + c2 * ( c87 * c141 + c46 * c213 + c141 * c87 + c20 * ( 0.00426 * c270 - ( c80 * c136 + c41 * c205 + c136 * c80 + c11 * c9 * c270 + c78 * c138 + c43 * c203 + c138 * c78 + c10 * ( c80 * c137 + c42 * c205 + c137 * c80 + c11 * (  - 1.6455 * c270) ) )  - 0.000001 * c272)  + c82 * c149 + c53 * c207 + c149 * c82 + c13 * (  - ( c142 * c148 + c52 * c273 + c148 * c142 + c47 * ( ( c84 * c145 + c49 * c210 + c145 * c84 + c15 * ( c269 / c48 - c274 / c124 - ( ( c39 * c275 + c274)  / c124 - ( c267 * c144)  / c252) ) )  / c2 - ( c36 * c211)  / c38 + ( 0.000002 * c17 * c272)  / c18) ) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb =  - ( ( c5 * c276)  / 4. + (rhob >= eps ? c277 + c278 + c151 * c73 + c34 * c276 + c278 + c277 + c178 * c55 + c3 * ( c279 + c280 + c164 * c72 + c33 * ( 0.00426 * c286 - ( c287 + c288 + c158 * c62 + c26 * c9 * c286 + c288 + c287 + c160 * c60 + c25 * ( c62 * c159 + c61 * c160 + c159 * c62 + c26 * (  - 1.6455 * c286) ) )  - 0.000001 * c290)  + c280 + c279 + c177 * c65 + c28 * (  - ( c166 * c176 + c71 * -2 * ( c71 * -3 * c291 * c71 + c165 * c176)  + c176 * c166 + c66 * ( ( c30 * ( c285 / c67 - c292 / c170 - ( ( c58 * ( c157 / c167 - ( 2 * c168 * c59)  / c293)  + c292)  / c170 - ( 2 * c67 * c168 * c169)  / c294) ) )  / c3 - c295 / c57 - ( c296 / c57 - ( c153 * c173)  / c155)  - ( ( c151 * c69 + c31 * c276 + c296)  / c57 - c297 / c155 - ( ( c70 * c282 + c297)  / c155 - ( c283 * c175)  / c284) )  + ( 0.000002 * c17 * c290)  / c18) ) ) )  : 0.)) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb =  - (rhob >= eps ? c298 + c151 * c103 + c298 + c3 * ( c299 + c300 + c164 * c102 + c33 * ( 0.00426 * c302 - ( c303 + c304 + c158 * c95 + c26 * c9 * c302 + c304 + c303 + c160 * c93 + c25 * ( c62 * c183 + c61 * c184 + c159 * c95 + c26 * (  - 1.6455 * c302) ) )  - 0.000001 * c306)  + c300 + c299 + c177 * c97 + c28 * (  - ( c166 * c194 + c71 * -2 * ( c71 * c307 + c165 * c194)  + c176 * c188 + c66 * ( ( c171 * c99 + c30 * ( c301 / c67 - ( c189 * c156)  / c170 - ( ( c58 * ( c181 / c167 - ( c308 * c59)  / c293)  + c168 * c180)  / c170 - ( c309 * c169)  / c294) ) )  / c3 - c310 / c57 - ( ( c151 * c100 + c310)  / c57 - ( c153 * c193)  / c155)  + ( 0.000002 * c17 * c306)  / c18) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb =  - (rhob >= eps ? c55 * c232 + c3 * ( c102 * c187 + c65 * c231 + c187 * c102 + c33 * ( 0.00426 * c312 - ( c95 * c182 + c60 * c223 + c182 * c95 + c26 * c9 * c312 + c93 * c184 + c62 * c221 + c184 * c93 + c25 * ( c95 * c183 + c61 * c223 + c183 * c95 + c26 * (  - 1.6455 * c312) ) )  - 0.000001 * c314)  + c97 * c195 + c72 * c225 + c195 * c97 + c28 * (  - ( c188 * c194 + c71 * c315 + c194 * c188 + c66 * ( ( c99 * c191 + c68 * c228 + c191 * c99 + c30 * ( c311 / c67 - c316 / c170 - ( ( c58 * c317 + c316)  / c170 - ( c309 * c190)  / c294) ) )  / c3 - ( c55 * c229)  / c57 + ( 0.000002 * c17 * c314)  / c18) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa =  - (rhoa >= eps ? c2 * ( c318 + c319 + c207 * c87 + c20 * ( 0.00426 * c322 - ( c323 + c324 + c203 * c80 + c11 * c9 * c322 + c324 + c323 + c205 * c78 + c10 * ( c80 * c204 + c79 * c205 + c204 * c80 + c11 * (  - 1.6455 * c322) ) )  - 0.000001 * c325)  + c319 + c318 + c213 * c82 + c13 * (  - ( c142 * c212 + c86 * c273 + c212 * c142 + c47 * ( ( c326 + c327 + c209 * c84 + c15 * ( c321 / c48 - c328 / c124 - ( ( c76 * c275 + c328)  / c124 - ( c267 * c208)  / c252) )  + c327 + c326 + c210 * c83 + c14 * 0.02556 * c320)  / c2 + ( 0.000002 * c17 * c325)  / c18) ) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb =  - (rhob >= eps ? c3 * ( c329 + c330 + c225 * c102 + c33 * ( 0.00426 * c333 - ( c334 + c335 + c221 * c95 + c26 * c9 * c333 + c335 + c334 + c223 * c93 + c25 * ( c95 * c222 + c94 * c223 + c222 * c95 + c26 * (  - 1.6455 * c333) ) )  - 0.000001 * c336)  + c330 + c329 + c231 * c97 + c28 * (  - ( c188 * c230 + c101 * c315 + c230 * c188 + c66 * ( ( c337 + c338 + c227 * c99 + c30 * ( c332 / c67 - c339 / c170 - ( ( c91 * c317 + c339)  / c170 - ( c309 * c226)  / c294) )  + c338 + c337 + c228 * c98 + c29 * 0.02556 * c331)  / c3 + ( 0.000002 * c17 * c336)  / c18) ) ) )  : 0.);


            return result;
        }
    }
}


 
