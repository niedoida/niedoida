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
        XCFunctionalData p86_c_functional(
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

            const double c1 = rhoa + rhob;
            const double c2 = 4. * Pi * c1;
            const double c3 = 3. / c2;
            const double c4 = 1. / 3.;
            const double c5 = std::pow(c3, c4);
            const double c6 = std::sqrt(c5);
            const double c7 = 1.0529 * c6 + 0.3334 * c5 + 1;
            const double c8 = std::log(c5);
            const double c9 = c5 * c8;
            const double c10 = (c5 >= 1 ? -0.1423 / c7 : 0.0311 * c8 + 0.0020 * c9 - 0.048 - 0.0116 * c5);
            const double c11 = 1.3981 * c6 + 0.2611 * c5 + 1;
            const double c12 = (c5 >= 1 ? -0.0843 / c11 : 0.01555 * c8 + 0.0007 * c9 - 0.0269 - 0.0048 * c5) - c10;
            const double c13 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c14 = 4. / 3.;
            const double c15 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c16 = std::pow(c13, c14) + std::pow(c15, c14) - 2.;
            const double c17 = 2. * ( std::pow(2., c4) - 1.) ;
            const double c18 = c10 + ( c12 * c16)  / c17;
            const double c19 = gammaaa + 2 * gammaab + gammabb;
            const double c20 = -4. / 3.;
            const double c21 = std::pow(c1, c20);
            const double c22 = c19 * c21;
            const double c23 = 2. / 3.;
            const double c24 = std::pow(c3, c23);
            const double c25 = 0.023266 * c5 + 7.389e-6 * c24 + 0.002568;
            const double c26 = 8.723 * c5 + 0.472 * c24 + 0.22167 / c2 + 1;
            const double c27 = std::pow(c26, -1);
            const double c28 = c25 * c27 + 0.001667;
            const double c29 = c22 * c28;
            const double c30 = std::sqrt(c19);
            const double c31 = -7. / 6.;
            const double c32 = std::pow(c1, c31);
            const double c33 = 0.00081290825 * c30 * c32;
            const double c34 = std::exp( - (c19 >= eps_gamma ? c33 / c28 : 0.));
            const double c35 = c29 * c34;
            const double c36 = 5. / 3.;
            const double c37 = std::sqrt(( std::pow(c13, c36) + std::pow(c15, c36))  / 2.);
            result.e = c1 * c18 + c35 / c37;


            if (n < 1)
                return result;

            // First derivatives

            const double c38 = c4 - 1;
            const double c39 = c4 * std::pow(c3, c38);
            const double c40 = 4. * Pi;
            const double c41 = -3. * c40;
            const double c42 = std::pow(c2, 2);
            const double c43 = c41 / c42;
            const double c44 = c39 * c43;
            const double c45 = 2 * c6;
            const double c46 = c44 / c45;
            const double c47 = 1.0529 * c46 + 0.3334 * c44;
            const double c48 = 0.1423 * c47;
            const double c49 = std::pow(c7, 2);
            const double c50 = c44 / c5;
            const double c51 = c8 * c44 + c5 * c50;
            const double c52 = (c5 >= 1 ? c48 / c49 : 0.0311 * c50 + 0.002 * c51 - 0.0116 * c44);
            const double c53 = 1.3981 * c46 + 0.2611 * c44;
            const double c54 = 0.0843 * c53;
            const double c55 = std::pow(c11, 2);
            const double c56 = (c5 >= 1 ? c54 / c55 : 0.01555 * c50 + 0.0007 * c51 - 0.0048 * c44) - c52;
            const double c57 = c16 * c56;
            const double c58 = c14 - 1;
            const double c59 = c14 * std::pow(c13, c58);
            const double c60 = 1.9999999999999998 * rhob;
            const double c61 = std::pow(c1, 2);
            const double c62 = c60 / c61;
            const double c63 = c14 * std::pow(c15, c58);
            const double c64 = -1.9999999999999998 * rhob;
            const double c65 = c64 / c61;
            const double c66 = c59 * c62 + c63 * c65;
            const double c67 = c52 + ( c57 + c12 * c66)  / c17;
            const double c68 = c20 - 1;
            const double c69 = c20 * std::pow(c1, c68);
            const double c70 = c19 * c69;
            const double c71 = c23 - 1;
            const double c72 = c23 * std::pow(c3, c71);
            const double c73 = c72 * c43;
            const double c74 = 0.023266 * c44 + 0.7389e-5 * c73;
            const double c75 = std::pow(c26, -2);
            const double c76 = -0.22167 * c40;
            const double c77 = 8.723 * c44 + 0.472 * c73 + c76 / c42;
            const double c78 =  - c75 * c77;
            const double c79 = c27 * c74 + c25 * c78;
            const double c80 = c28 * c70 + c22 * c79;
            const double c81 = c31 - 1;
            const double c82 = c31 * std::pow(c1, c81);
            const double c83 = 0.00081290825 * c30 * c82;
            const double c84 = c79 * c33;
            const double c85 = std::pow(c28, 2);
            const double c86 =  - (c19 >= eps_gamma ? c83 / c28 - c84 / c85 : 0.);
            const double c87 = c34 * c86;
            const double c88 = c34 * c80 + c29 * c87;
            const double c89 = c88 / c37;
            const double c90 = c36 - 1;
            const double c91 = c36 * std::pow(c13, c90);
            const double c92 = c36 * std::pow(c15, c90);
            const double c93 = ( c91 * c62 + c92 * c65)  / 2.;
            const double c94 = 2 * c37;
            const double c95 = c93 / c94;
            const double c96 = c95 * c35;
            const double c97 = std::pow(c37, 2);
            const double c98 = -1.9999999999999998 * rhoa;
            const double c99 = c98 / c61;
            const double c100 = 1.9999999999999998 * rhoa;
            const double c101 = c100 / c61;
            const double c102 = c59 * c99 + c63 * c101;
            const double c103 = c52 + ( c57 + c12 * c102)  / c17;
            const double c104 = ( c91 * c99 + c92 * c101)  / 2.;
            const double c105 = c104 / c94;
            const double c106 = c105 * c35;
            const double c107 = c28 * c21;
            const double c108 = 2 * c30;
            const double c109 = 1 / c108;
            const double c110 = 0.00081290825 * c32 * c109;
            const double c111 =  - (c19 >= eps_gamma ? c110 / c28 : 0.);
            const double c112 = c34 * c111;
            const double c113 = c34 * c107 + c29 * c112;
            const double c114 = c113 / c37;
            const double c115 = 2 * c21;
            const double c116 = c28 * c115;
            const double c117 = 1 / c30;
            const double c118 = 0.00081290825 * c32 * c117;
            const double c119 =  - (c19 >= eps_gamma ? c118 / c28 : 0.);
            const double c120 = c34 * c119;
            const double c121 = c34 * c116 + c29 * c120;
            if (rhoa >= eps)
                result.de_dra = c18 + c1 * c67 + c89 - c96 / c97;
            if (rhob >= eps)
                result.de_drb = c18 + c1 * c103 + c89 - c106 / c97;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c114;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c121 / c37;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c114;


            if (n < 2)
                return result;

            // Second derivatives

            const double c122 = c38 - 1;
            const double c123 = c38 * std::pow(c3, c122);
            const double c124 = c4 * c123 * c43;
            const double c125 = 2 * c2 * c40;
            const double c126 =  - c125 * c41;
            const double c127 = std::pow(c42, 2);
            const double c128 = c126 / c127;
            const double c129 = c43 * c124 + c39 * c128;
            const double c130 = 2 * c46;
            const double c131 = c130 * c44;
            const double c132 = std::pow(c45, 2);
            const double c133 = c129 / c45 - c131 / c132;
            const double c134 = 1.0529 * c133 + 0.3334 * c129;
            const double c135 = 0.1423 * c134;
            const double c136 = 2 * c7 * c47;
            const double c137 = c136 * c48;
            const double c138 = std::pow(c49, 2);
            const double c139 = std::pow(c44, 2);
            const double c140 = std::pow(c5, 2);
            const double c141 = c129 / c5 - c139 / c140;
            const double c142 = c44 * c50 + c8 * c129 + c50 * c44 + c5 * c141;
            const double c143 = (c5 >= 1 ? c135 / c49 - c137 / c138 : 0.0311 * c141 + 0.002 * c142 - 0.0116 * c129);
            const double c144 = 1.3981 * c133 + 0.2611 * c129;
            const double c145 = 0.0843 * c144;
            const double c146 = 2 * c11 * c53;
            const double c147 = c146 * c54;
            const double c148 = std::pow(c55, 2);
            const double c149 = (c5 >= 1 ? c145 / c55 - c147 / c148 : 0.01555 * c141 + 0.0007 * c142 - 0.0048 * c129) - c143;
            const double c150 = c16 * c149;
            const double c151 = c66 * c56;
            const double c152 = c58 - 1;
            const double c153 = c58 * std::pow(c13, c152);
            const double c154 = c14 * c153 * c62;
            const double c155 = 2 * c1;
            const double c156 = c155 * c60;
            const double c157 =  - c156;
            const double c158 = std::pow(c61, 2);
            const double c159 = c157 / c158;
            const double c160 = c58 * std::pow(c15, c152);
            const double c161 = c14 * c160 * c65;
            const double c162 = c155 * c64;
            const double c163 =  - c162;
            const double c164 = c163 / c158;
            const double c165 = c62 * c154 + c59 * c159 + c65 * c161 + c63 * c164;
            const double c166 = c143 + ( c56 * c66 + c150 + c151 + c12 * c165)  / c17;
            const double c167 = c68 - 1;
            const double c168 = c20 * c68 * std::pow(c1, c167);
            const double c169 = c19 * c168;
            const double c170 = c71 - 1;
            const double c171 = c71 * std::pow(c3, c170);
            const double c172 = c23 * c171 * c43;
            const double c173 = c43 * c172 + c72 * c128;
            const double c174 = 0.023266 * c129 + 0.7389e-5 * c173;
            const double c175 = std::pow(c26, -3);
            const double c176 = -2 * c175 * c77;
            const double c177 =  - c125 * c76;
            const double c178 = 8.723 * c129 + 0.472 * c173 + c177 / c127;
            const double c179 =  - ( c77 * c176 + c75 * c178) ;
            const double c180 = c74 * c78 + c27 * c174 + c78 * c74 + c25 * c179;
            const double c181 = c70 * c79 + c28 * c169 + c79 * c70 + c22 * c180;
            const double c182 = c81 - 1;
            const double c183 = c31 * c81 * std::pow(c1, c182);
            const double c184 = 0.00081290825 * c30 * c183;
            const double c185 = c79 * c83;
            const double c186 = c33 * c180 + c185;
            const double c187 = 2 * c28 * c79;
            const double c188 = c187 * c84;
            const double c189 = std::pow(c85, 2);
            const double c190 =  - (c19 >= eps_gamma ? c184 / c28 - c185 / c85 - ( c186 / c85 - c188 / c189)  : 0.);
            const double c191 = c86 * c87 + c34 * c190;
            const double c192 = c80 * c87 + c34 * c181 + c87 * c80 + c29 * c191;
            const double c193 = c192 / c37;
            const double c194 = c95 * c88;
            const double c195 = c90 - 1;
            const double c196 = c90 * std::pow(c13, c195);
            const double c197 = c36 * c196 * c62;
            const double c198 = c90 * std::pow(c15, c195);
            const double c199 = c36 * c198 * c65;
            const double c200 = ( c62 * c197 + c91 * c159 + c65 * c199 + c92 * c164)  / 2.;
            const double c201 = 2 * c95;
            const double c202 = c201 * c93;
            const double c203 = std::pow(c94, 2);
            const double c204 = c200 / c94 - c202 / c203;
            const double c205 = c35 * c204 + c194;
            const double c206 = 2 * c37 * c95;
            const double c207 = c206 * c96;
            const double c208 = std::pow(c97, 2);
            const double c209 = c56 * c102 + c150;
            const double c210 = c14 * c153 * c99;
            const double c211 = 1.9999999999999998 / c61;
            const double c212 = c211 - c156 / c158;
            const double c213 = c14 * c160 * c101;
            const double c214 =  - ( c211 + c162 / c158) ;
            const double c215 = c62 * c210 + c59 * c212 + c65 * c213 + c63 * c214;
            const double c216 = c143 + ( c209 + c151 + c12 * c215)  / c17;
            const double c217 = c105 * c88;
            const double c218 = c193 - c217 / c97;
            const double c219 = c36 * c196 * c99;
            const double c220 = c36 * c198 * c101;
            const double c221 = ( c62 * c219 + c91 * c212 + c65 * c220 + c92 * c214)  / 2.;
            const double c222 = 2 * c105;
            const double c223 = c222 * c93;
            const double c224 = c221 / c94 - c223 / c203;
            const double c225 = c35 * c224 + c194;
            const double c226 = 2 * c37 * c105;
            const double c227 = c226 * c96;
            const double c228 = c28 * c69 + c79 * c21;
            const double c229 = 0.00081290825 * c82 * c109;
            const double c230 = c79 * c110;
            const double c231 =  - (c19 >= eps_gamma ? c229 / c28 - c230 / c85 : 0.);
            const double c232 = c86 * c112 + c34 * c231;
            const double c233 = c80 * c112 + c34 * c228 + c87 * c107 + c29 * c232;
            const double c234 = c233 / c37;
            const double c235 = c95 * c113;
            const double c236 = c234 - c235 / c97;
            const double c237 = 2 * c69;
            const double c238 = c28 * c237 + c79 * c115;
            const double c239 = 0.00081290825 * c82 * c117;
            const double c240 = c79 * c118;
            const double c241 =  - (c19 >= eps_gamma ? c239 / c28 - c240 / c85 : 0.);
            const double c242 = c86 * c120 + c34 * c241;
            const double c243 = c80 * c120 + c34 * c238 + c87 * c116 + c29 * c242;
            const double c244 = c243 / c37;
            const double c245 = c95 * c121;
            const double c246 =  - c155 * c98;
            const double c247 = c246 / c158;
            const double c248 =  - c155 * c100;
            const double c249 = c248 / c158;
            const double c250 = c99 * c210 + c59 * c247 + c101 * c213 + c63 * c249;
            const double c251 = c143 + ( c209 + c102 * c56 + c12 * c250)  / c17;
            const double c252 = ( c99 * c219 + c91 * c247 + c101 * c220 + c92 * c249)  / 2.;
            const double c253 = c222 * c104;
            const double c254 = c252 / c94 - c253 / c203;
            const double c255 = c35 * c254 + c217;
            const double c256 = c226 * c106;
            const double c257 = c105 * c113;
            const double c258 = c234 - c257 / c97;
            const double c259 = c105 * c121;
            const double c260 = 2 * c109;
            const double c261 =  - c260;
            const double c262 = std::pow(c108, 2);
            const double c263 = c261 / c262;
            const double c264 = 0.00081290825 * c32 * c263;
            const double c265 =  - (c19 >= eps_gamma ? c264 / c28 : 0.);
            const double c266 = c111 * c112 + c34 * c265;
            const double c267 = c107 * c112 + c112 * c107 + c29 * c266;
            const double c268 = c267 / c37;
            const double c269 = 2 * c117;
            const double c270 =  - c269;
            const double c271 = c270 / c262;
            const double c272 = 0.00081290825 * c32 * c271;
            const double c273 =  - (c19 >= eps_gamma ? c272 / c28 : 0.);
            const double c274 = c111 * c120 + c34 * c273;
            const double c275 = c107 * c120 + c112 * c116 + c29 * c274;
            const double c276 =  - c117;
            const double c277 = std::pow(c30, 2);
            const double c278 = c276 / c277;
            const double c279 = 0.00081290825 * c32 * c278;
            const double c280 =  - (c19 >= eps_gamma ? c279 / c28 : 0.);
            const double c281 = c119 * c120 + c34 * c280;
            const double c282 = c116 * c120 + c120 * c116 + c29 * c281;
            const double c283 =  - c109;
            const double c284 = c283 / c277;
            const double c285 = 0.00081290825 * c32 * c284;
            const double c286 =  - (c19 >= eps_gamma ? c285 / c28 : 0.);
            const double c287 = c119 * c112 + c34 * c286;
            const double c288 = c116 * c112 + c120 * c107 + c29 * c287;
            if (rhoa >= eps)
                result.d2e_drara = c67 + c67 + c1 * c166 + c193 - c194 / c97 - ( c205 / c97 - c207 / c208) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c103 + c67 + c1 * c216 + c218 - ( c225 / c97 - c227 / c208) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c236;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c244 - c245 / c97;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c236;
            if (rhob >= eps)
                result.d2e_drbrb = c103 + c103 + c1 * c251 + c218 - ( c255 / c97 - c256 / c208) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c258;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c244 - c259 / c97;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c258;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c268;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c275 / c37;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c268;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c282 / c37;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c288 / c37;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c268;


            if (n < 3)
                return result;

            // Third derivatives

            const double c289 = 2 * std::pow(c40, 2);
            const double c290 = 2 * c42 * c125;
            const double c291 = std::pow(c127, 2);
            const double c292 = (  - c41 * c289)  / c127 - ( c290 * c126)  / c291;
            const double c293 = c124 * c128 + c43 * c4 * ( c43 * c38 * c122 * std::pow(c3, c122 - 1) * c43 + c123 * c128)  + c128 * c124 + c39 * c292;
            const double c294 = c130 * c129;
            const double c295 = c293 / c45 - c294 / c132 - ( ( c44 * 2 * c133 + c294)  / c132 - ( 2 * c45 * c130 * c131)  / std::pow(c132, 2)) ;
            const double c296 = c136 * c135;
            const double c297 = c44 * c129;
            const double c298 = c293 / c5 - c297 / c140 - ( ( 2 * c297)  / c140 - ( 2 * c5 * c44 * c139)  / std::pow(c140, 2)) ;
            const double c299 = c50 * c129;
            const double c300 = c44 * c141;
            const double c301 = c299 + c300 + c129 * c50 + c8 * c293 + c300 + c299 + c141 * c44 + c5 * c298;
            const double c302 = (c5 >= 1 ? ( 0.1423 * ( 1.0529 * c295 + 0.3334 * c293) )  / c49 - c296 / c138 - ( ( c48 * 2 * ( std::pow(c47, 2) + c7 * c134)  + c296)  / c138 - ( 2 * c49 * c136 * c137)  / std::pow(c138, 2))  : 0.0311 * c298 + 0.002 * c301 - 0.0116 * c293);
            const double c303 = c66 * c149;
            const double c304 = c56 * c165;
            const double c305 = c146 * c145;
            const double c306 = c16 * ( (c5 >= 1 ? ( 0.0843 * ( 1.3981 * c295 + 0.2611 * c293) )  / c55 - c305 / c148 - ( ( c54 * 2 * ( std::pow(c53, 2) + c11 * c144)  + c305)  / c148 - ( 2 * c55 * c146 * c147)  / std::pow(c148, 2))  : 0.01555 * c298 + 0.0007 * c301 - 0.0048 * c293) - c302) ;
            const double c307 = c165 * c56;
            const double c308 = c152 - 1;
            const double c309 = c152 * std::pow(c13, c308);
            const double c310 = 2 * c60;
            const double c311 = 2 * c61 * c155;
            const double c312 = std::pow(c158, 2);
            const double c313 = ( c311 * c157)  / c312;
            const double c314 = (  - c310)  / c158 - c313;
            const double c315 = c152 * std::pow(c15, c308);
            const double c316 = 2 * c64;
            const double c317 = ( c311 * c163)  / c312;
            const double c318 = (  - c316)  / c158 - c317;
            const double c319 = c87 * c181;
            const double c320 = c80 * c191;
            const double c321 = c79 * c169;
            const double c322 = c70 * c180;
            const double c323 = c78 * c174;
            const double c324 = c74 * c179;
            const double c325 = c172 * c128 + c43 * c23 * ( c43 * c71 * c170 * std::pow(c3, c170 - 1) * c43 + c171 * c128)  + c128 * c172 + c72 * c292;
            const double c326 = c323 + c324 + c174 * c78 + c27 * ( 0.023266 * c293 + 0.7389e-5 * c325)  + c324 + c323 + c179 * c74 + c25 * (  - ( c176 * c178 + c77 * -2 * ( c77 * -3 * std::pow(c26, -4) * c77 + c175 * c178)  + c178 * c176 + c75 * ( 8.723 * c293 + 0.472 * c325 + (  - c76 * c289)  / c127 - ( c290 * c177)  / c291) ) ) ;
            const double c327 = c79 * c184;
            const double c328 = c83 * c180 + c327;
            const double c329 = c187 * c186;
            const double c330 = ( c319 + c320 + c181 * c87 + c34 * ( c321 + c322 + c169 * c79 + c28 * c19 * c20 * c68 * c167 * std::pow(c1, c167 - 1) + c322 + c321 + c180 * c70 + c22 * c326)  + c320 + c319 + c191 * c80 + c29 * ( c87 * c190 + c86 * c191 + c190 * c87 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c30 * c31 * c81 * c182 * std::pow(c1, c182 - 1))  / c28 - c327 / c85 - ( c328 / c85 - ( c187 * c185)  / c189)  - ( ( c180 * c83 + c33 * c326 + c328)  / c85 - c329 / c189 - ( ( c84 * 2 * ( std::pow(c79, 2) + c28 * c180)  + c329)  / c189 - ( 2 * c85 * c187 * c188)  / std::pow(c189, 2)) )  : 0.)) ) )  / c37;
            const double c331 = c95 * c192;
            const double c332 = c88 * c204 + c331;
            const double c333 = c204 * c88;
            const double c334 = c195 - 1;
            const double c335 = c195 * std::pow(c13, c334);
            const double c336 = c195 * std::pow(c15, c334);
            const double c337 = c201 * c200;
            const double c338 = std::pow(c203, 2);
            const double c339 = c206 * c205;
            const double c340 = std::pow(c208, 2);
            const double c341 = c56 * c215;
            const double c342 = c149 * c102 + c306;
            const double c343 = c341 + c303;
            const double c344 = c58 * c309 * c99;
            const double c345 = 1.9999999999999998 * c155;
            const double c346 = c310 + c345;
            const double c347 = (  - c346)  / c158 - c313;
            const double c348 = c58 * c315 * c101;
            const double c349 = c316 - c345;
            const double c350 = (  - c349)  / c158 - c317;
            const double c351 = c105 * c192;
            const double c352 = c330 - c351 / c97;
            const double c353 = c88 * c224 + c331;
            const double c354 = c90 * c335 * c99;
            const double c355 = c90 * c336 * c101;
            const double c356 = 2 * c94 * c222;
            const double c357 = 2 * c97 * c226;
            const double c358 = c87 * c228;
            const double c359 = c80 * c232;
            const double c360 = c79 * c69;
            const double c361 = c79 * c229;
            const double c362 = ( c358 + c359 + c181 * c112 + c34 * ( c360 + c28 * c168 + c360 + c180 * c21)  + c359 + c358 + c191 * c107 + c29 * ( c87 * c231 + c86 * c232 + c190 * c112 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c183 * c109)  / c28 - c361 / c85 - ( ( c180 * c110 + c361)  / c85 - ( c187 * c230)  / c189)  : 0.)) ) )  / c37;
            const double c363 = c95 * c233;
            const double c364 = c362 - c363 / c97 - ( ( c204 * c113 + c363)  / c97 - ( c206 * c235)  / c208) ;
            const double c365 = c87 * c238;
            const double c366 = c80 * c242;
            const double c367 = c79 * c237;
            const double c368 = c79 * c239;
            const double c369 = ( c365 + c366 + c181 * c120 + c34 * ( c367 + c28 * 2 * c168 + c367 + c180 * c115)  + c366 + c365 + c191 * c116 + c29 * ( c87 * c241 + c86 * c242 + c190 * c120 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c183 * c117)  / c28 - c368 / c85 - ( ( c180 * c118 + c368)  / c85 - ( c187 * c240)  / c189)  : 0.)) ) )  / c37;
            const double c370 = c95 * c243;
            const double c371 = c102 * c149;
            const double c372 = c56 * c250;
            const double c373 = c371 + c372 + c342;
            const double c374 = c14 * ( c99 * c344 + c153 * c247) ;
            const double c375 = ( -1.9999999999999998 * c155)  / c158;
            const double c376 = c375 - ( c346 / c158 - ( c311 * c156)  / c312) ;
            const double c377 = c14 * ( c101 * c348 + c160 * c249) ;
            const double c378 =  - ( c375 + c349 / c158 - ( c311 * c162)  / c312) ;
            const double c379 = c88 * c254 + c351;
            const double c380 = c352 - ( c379 / c97 - ( c226 * c217)  / c208) ;
            const double c381 = c36 * ( c99 * c354 + c196 * c247) ;
            const double c382 = c36 * ( c101 * c355 + c198 * c249) ;
            const double c383 = c222 * c221;
            const double c384 = 2 * c254;
            const double c385 = c226 * c225;
            const double c386 = 2 * ( std::pow(c105, 2) + c37 * c254) ;
            const double c387 = c105 * c233;
            const double c388 = c362 - c387 / c97;
            const double c389 = c388 - ( ( c224 * c113 + c363)  / c97 - ( c226 * c235)  / c208) ;
            const double c390 = c105 * c243;
            const double c391 = c369 - c390 / c97;
            const double c392 = ( c112 * c228 + c80 * c266 + c228 * c112 + c107 * c232 + c232 * c107 + c29 * ( c112 * c231 + c86 * c266 + c231 * c112 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c82 * c263)  / c28 - ( c79 * c264)  / c85 : 0.)) ) )  / c37;
            const double c393 = c392 - ( c95 * c267)  / c97;
            const double c394 = ( c112 * c238 + c80 * c274 + c228 * c120 + c107 * c242 + c232 * c116 + c29 * ( c112 * c241 + c86 * c274 + c231 * c120 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c82 * c271)  / c28 - ( c79 * c272)  / c85 : 0.)) ) )  / c37;
            const double c395 = ( c120 * c238 + c80 * c281 + c238 * c120 + c116 * c242 + c242 * c116 + c29 * ( c120 * c241 + c86 * c281 + c241 * c120 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c82 * c278)  / c28 - ( c79 * c279)  / c85 : 0.)) ) )  / c37;
            const double c396 = ( c120 * c228 + c80 * c287 + c238 * c112 + c116 * c232 + c242 * c107 + c29 * ( c120 * c231 + c86 * c287 + c241 * c112 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c82 * c284)  / c28 - ( c79 * c285)  / c85 : 0.)) ) )  / c37;
            const double c397 = (  - 2 * c98)  / c158 - ( c311 * c246)  / c312;
            const double c398 = (  - 2 * c100)  / c158 - ( c311 * c248)  / c312;
            const double c399 = c222 * c252;
            const double c400 = c226 * c255;
            const double c401 = c388 - ( ( c254 * c113 + c387)  / c97 - ( c226 * c257)  / c208) ;
            const double c402 = c392 - ( c105 * c267)  / c97;
            const double c403 = c107 * c266;
            const double c404 = 2 * c108 * c260;
            const double c405 = std::pow(c262, 2);
            const double c406 = ( c403 + c403 + c266 * c107 + c29 * ( c112 * c265 + c111 * c266 + c265 * c112 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c32 * ( (  - 2 * c263)  / c262 - ( c404 * c261)  / c405) )  / c28 : 0.)) ) )  / c37;
            const double c407 = c107 * c274;
            const double c408 = 2 * c108 * c269;
            const double c409 = c107 * c287;
            const double c410 = c116 * c266;
            const double c411 = c116 * c281;
            const double c412 = std::pow(c277, 2);
            const double c413 = c116 * c287;
            const double c414 = 2 * c30 * c109;
            if (rhoa >= eps)
                result.d3e_drarara = c166 + c166 + c166 + c1 * ( c302 + ( c303 + c304 + c149 * c66 + c306 + c304 + c303 + c307 + c12 * ( c154 * c159 + c62 * c14 * ( c62 * c58 * c309 * c62 + c153 * c159)  + c159 * c154 + c59 * c314 + c161 * c164 + c65 * c14 * ( c65 * c58 * c315 * c65 + c160 * c164)  + c164 * c161 + c63 * c318) )  / c17)  + c330 - c331 / c97 - ( c332 / c97 - ( c206 * c194)  / c208)  - ( ( c333 + c35 * ( ( c197 * c159 + c62 * c36 * ( c62 * c90 * c335 * c62 + c196 * c159)  + c159 * c197 + c91 * c314 + c199 * c164 + c65 * c36 * ( c65 * c90 * c336 * c65 + c198 * c164)  + c164 * c199 + c92 * c318)  / 2. / c94 - c337 / c203 - ( ( c93 * 2 * c204 + c337)  / c203 - ( 2 * c94 * c201 * c202)  / c338) )  + c332)  / c97 - c339 / c208 - ( ( c96 * 2 * ( std::pow(c95, 2) + c37 * c204)  + c339)  / c208 - ( 2 * c97 * c206 * c207)  / c340) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c216 + c216 + c166 + c1 * ( c302 + ( c303 + c341 + c342 + c343 + c307 + c12 * ( c154 * c212 + c62 * c14 * ( c62 * c344 + c153 * c212)  + c159 * c210 + c59 * c347 + c161 * c214 + c65 * c14 * ( c65 * c348 + c160 * c214)  + c164 * c213 + c63 * c350) )  / c17)  + c352 - ( c353 / c97 - ( c226 * c194)  / c208)  - ( ( c333 + c35 * ( ( c197 * c212 + c62 * c36 * ( c62 * c354 + c196 * c212)  + c159 * c219 + c91 * c347 + c199 * c214 + c65 * c36 * ( c65 * c355 + c198 * c214)  + c164 * c220 + c92 * c350)  / 2. / c94 - ( c222 * c200)  / c203 - ( ( c93 * 2 * c224 + c201 * c221)  / c203 - ( c356 * c202)  / c338) )  + c353)  / c97 - ( c226 * c205)  / c208 - ( ( c96 * 2 * ( c95 * c105 + c37 * c224)  + c206 * c225)  / c208 - ( c357 * c207)  / c340) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = c364;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_draragab = c369 - c370 / c97 - ( ( c204 * c121 + c370)  / c97 - ( c206 * c245)  / c208) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = c364;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c251 + c216 + c216 + c1 * ( c302 + ( c373 + c343 + c215 * c56 + c12 * ( c210 * c212 + c62 * c374 + c212 * c210 + c59 * c376 + c213 * c214 + c65 * c377 + c214 * c213 + c63 * c378) )  / c17)  + c380 - ( ( c224 * c88 + c35 * ( ( c219 * c212 + c62 * c381 + c212 * c219 + c91 * c376 + c220 * c214 + c65 * c382 + c214 * c220 + c92 * c378)  / 2. / c94 - c383 / c203 - ( ( c93 * c384 + c383)  / c203 - ( c356 * c223)  / c338) )  + c353)  / c97 - c385 / c208 - ( ( c96 * c386 + c385)  / c208 - ( c357 * c227)  / c340) ) ;
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = c389;
            if (rhoa >= eps && rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drarbgab = c391 - ( ( c224 * c121 + c370)  / c97 - ( c226 * c245)  / c208) ;
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = c389;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = c393;
            if (rhoa >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragaagab = c394 - ( c95 * c275)  / c97;
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = c393;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragabgab = c395 - ( c95 * c282)  / c97;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragabgbb = c396 - ( c95 * c288)  / c97;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = c393;
            if (rhob >= eps)
                result.d3e_drbrbrb = c251 + c251 + c251 + c1 * ( c302 + ( c373 + c372 + c371 + c250 * c56 + c12 * ( c210 * c247 + c99 * c374 + c247 * c210 + c59 * c397 + c213 * c249 + c101 * c377 + c249 * c213 + c63 * c398) )  / c17)  + c380 - ( ( c254 * c88 + c35 * ( ( c219 * c247 + c99 * c381 + c247 * c219 + c91 * c397 + c220 * c249 + c101 * c382 + c249 * c220 + c92 * c398)  / 2. / c94 - c399 / c203 - ( ( c104 * c384 + c399)  / c203 - ( c356 * c253)  / c338) )  + c379)  / c97 - c400 / c208 - ( ( c106 * c386 + c400)  / c208 - ( c357 * c256)  / c340) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = c401;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbrbgab = c391 - ( ( c254 * c121 + c390)  / c97 - ( c226 * c259)  / c208) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = c401;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = c402;
            if (rhob >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgaagab = c394 - ( c105 * c275)  / c97;
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = c402;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgabgab = c395 - ( c105 * c282)  / c97;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgabgbb = c396 - ( c105 * c288)  / c97;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = c402;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = c406;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagaagab = ( c407 + c407 + c266 * c116 + c29 * ( c112 * c273 + c111 * c274 + c265 * c120 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c32 * ( (  - 2 * c271)  / c262 - ( c408 * c261)  / c405) )  / c28 : 0.)) ) )  / c37;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = c406;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagabgab = ( c107 * c281 + c116 * c274 + c274 * c116 + c29 * ( c120 * c273 + c111 * c281 + c273 * c120 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c32 * ( (  - 2 * c278)  / c262 - ( c408 * c270)  / c405) )  / c28 : 0.)) ) )  / c37;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagabgbb = ( c409 + c410 + c274 * c107 + c29 * ( c120 * c265 + c111 * c287 + c273 * c112 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c32 * ( (  - 2 * c284)  / c262 - ( c404 * c270)  / c405) )  / c28 : 0.)) ) )  / c37;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = c406;
            if (std::abs(gammaab) >= eps_gamma)
                result.d3e_dgabgabgab = ( c411 + c411 + c281 * c116 + c29 * ( c120 * c280 + c119 * c281 + c280 * c120 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c32 * ( (  - c278)  / c277 - ( 2 * c30 * c117 * c276)  / c412) )  / c28 : 0.)) ) )  / c37;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgabgbb = ( c413 + c413 + c281 * c107 + c29 * ( c120 * c286 + c119 * c287 + c280 * c112 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c32 * ( (  - c284)  / c277 - ( c414 * c276)  / c412) )  / c28 : 0.)) ) )  / c37;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgbbgbb = ( c410 + c409 + c287 * c107 + c29 * ( c112 * c286 + c119 * c266 + c286 * c112 + c34 * (  - (c19 >= eps_gamma ? ( 0.00081290825 * c32 * ( (  - c263)  / c277 - ( c414 * c283)  / c412) )  / c28 : 0.)) ) )  / c37;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = c406;


            return result;
        }
    }
}

