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

            const double c1 = std::sqrt(4 * gammabb);
            const double c2 = 7.7956 * c1;
            const double c3 = std::pow(Pi, 2);
            const double c4 = 2 * rhob;
            const double c5 = 3. * c3 * c4;
            const double c6 = 1. / 3.;
            const double c7 = std::pow(c5, c6);
            const double c8 = 2. * ( c7 * c4 + 1e-16) ;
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
            const double c19 = 3. * c7;
            const double c20 = rhob * c19;
            const double c21 = 4. * Pi;
            const double c22 =  - ( c18 * c20)  / c21;
            const double c23 = c13 + 0.004 * std::pow(c14, 4) + 1;
            const double c24 = std::sqrt(4 * gammaaa);
            const double c25 = 7.7956 * c24;
            const double c26 = 2 * rhoa;
            const double c27 = 3. * c3 * c26;
            const double c28 = std::pow(c27, c6);
            const double c29 = 2. * ( c28 * c26 + 1e-16) ;
            const double c30 = c25 / c29;
            const double c31 = std::asinh(c30);
            const double c32 = 0.19645 * c24;
            const double c33 = c31 * c32;
            const double c34 = c33 / c29;
            const double c35 = c24 / c29;
            const double c36 = std::pow(c35, 2);
            const double c37 = std::exp( - 100 * c36);
            const double c38 = 0.2743 - 0.1508 * c37;
            const double c39 = c34 + c38 * c36 + 1;
            const double c40 = 3. * c28;
            const double c41 = rhoa * c40;
            const double c42 = c39 * c41;
            const double c43 = 4. * Pi * ( c34 + 0.004 * std::pow(c35, 4) + 1) ;
            result.e = c22 / c23 - c42 / c43;


            if (n < 1)
                return result;

            // First derivatives

            const double c44 = c6 - 1;
            const double c45 = 3. * 2 * c3;
            const double c46 = c6 * std::pow(c27, c44) * c45;
            const double c47 = 2. * ( c26 * c46 + 2 * c28) ;
            const double c48 =  - c47 * c25;
            const double c49 = std::pow(c29, 2);
            const double c50 = c48 / c49;
            const double c51 = std::sqrt(std::pow(c30, 2) + 1);
            const double c52 = c50 / c51;
            const double c53 = c32 * c52;
            const double c54 = c47 * c33;
            const double c55 = c53 / c29 - c54 / c49;
            const double c56 =  - c47 * c24;
            const double c57 = c56 / c49;
            const double c58 = 2 * c35 * c57;
            const double c59 =  - 100 * c58;
            const double c60 = c37 * c59;
            const double c61 =  - 0.1508 * c60;
            const double c62 = c55 + c36 * c61 + c38 * c58;
            const double c63 = 3. * c46;
            const double c64 = c40 + rhoa * c63;
            const double c65 = c41 * c62 + c39 * c64;
            const double c66 = std::pow(c35, 3);
            const double c67 = 4. * Pi * ( c55 + 0.004 * 4 * c66 * c57) ;
            const double c68 = c67 * c42;
            const double c69 = std::pow(c43, 2);
            const double c70 = c6 * std::pow(c5, c44) * c45;
            const double c71 = 2. * ( c4 * c70 + 2 * c7) ;
            const double c72 =  - c71 * c2;
            const double c73 = std::pow(c8, 2);
            const double c74 = c72 / c73;
            const double c75 = std::sqrt(std::pow(c9, 2) + 1);
            const double c76 = c74 / c75;
            const double c77 = c11 * c76;
            const double c78 = c71 * c12;
            const double c79 = c77 / c8 - c78 / c73;
            const double c80 =  - c71 * c1;
            const double c81 = c80 / c73;
            const double c82 = 2 * c14 * c81;
            const double c83 =  - 100 * c82;
            const double c84 = c16 * c83;
            const double c85 =  - 0.1508 * c84;
            const double c86 = c79 + c15 * c85 + c17 * c82;
            const double c87 = 3. * c70;
            const double c88 = c19 + rhob * c87;
            const double c89 =  - ( c20 * c86 + c18 * c88)  / c21;
            const double c90 = std::pow(c14, 3);
            const double c91 = c79 + 0.004 * 4 * c90 * c81;
            const double c92 = c91 * c22;
            const double c93 = std::pow(c23, 2);
            const double c94 = 2 / c24;
            const double c95 = 7.7956 * c94;
            const double c96 = c95 / c29;
            const double c97 = c96 / c51;
            const double c98 = 0.19645 * c94;
            const double c99 = c32 * c97 + c31 * c98;
            const double c100 = c99 / c29;
            const double c101 = c94 / c29;
            const double c102 = 2 * c35 * c101;
            const double c103 =  - 100 * c102;
            const double c104 = c37 * c103;
            const double c105 =  - 0.1508 * c104;
            const double c106 = c100 + c36 * c105 + c38 * c102;
            const double c107 = c41 * c106;
            const double c108 = 4. * Pi * ( c100 + 0.004 * 4 * c66 * c101) ;
            const double c109 = c108 * c42;
            const double c110 = 2 / c1;
            const double c111 = 7.7956 * c110;
            const double c112 = c111 / c8;
            const double c113 = c112 / c75;
            const double c114 = 0.19645 * c110;
            const double c115 = c11 * c113 + c10 * c114;
            const double c116 = c115 / c8;
            const double c117 = c110 / c8;
            const double c118 = 2 * c14 * c117;
            const double c119 =  - 100 * c118;
            const double c120 = c16 * c119;
            const double c121 =  - 0.1508 * c120;
            const double c122 = c116 + c15 * c121 + c17 * c118;
            const double c123 =  - ( c20 * c122)  / c21;
            const double c124 = c116 + 0.004 * 4 * c90 * c117;
            const double c125 = c124 * c22;
            if (rhoa >= eps)
                result.de_dra =  - ( c65 / c43 - c68 / c69) ;
            if (rhob >= eps)
                result.de_drb = c89 / c23 - c92 / c93;
            if (gammaaa >= eps_gamma)
                result.de_dgaa =  - ( c107 / c43 - c109 / c69) ;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c123 / c23 - c125 / c93;


            if (n < 2)
                return result;

            // Second derivatives

            const double c126 = 2 * c46;
            const double c127 = c44 - 1;
            const double c128 = c45 * c6 * c44 * std::pow(c27, c127) * c45;
            const double c129 = 2. * ( c126 + c26 * c128 + c126) ;
            const double c130 =  - c25 * c129;
            const double c131 = 2 * c29 * c47;
            const double c132 = c131 * c48;
            const double c133 = std::pow(c49, 2);
            const double c134 = c130 / c49 - c132 / c133;
            const double c135 = 2 * c30 * c50;
            const double c136 = 2 * c51;
            const double c137 = c135 / c136;
            const double c138 = c137 * c50;
            const double c139 = std::pow(c51, 2);
            const double c140 = c134 / c51 - c138 / c139;
            const double c141 = c32 * c140;
            const double c142 = c47 * c53;
            const double c143 = c33 * c129 + c142;
            const double c144 = c131 * c54;
            const double c145 = c141 / c29 - c142 / c49 - ( c143 / c49 - c144 / c133) ;
            const double c146 =  - c24 * c129;
            const double c147 = c131 * c56;
            const double c148 = c146 / c49 - c147 / c133;
            const double c149 = 2 * ( std::pow(c57, 2) + c35 * c148) ;
            const double c150 =  - 100 * c149;
            const double c151 = c59 * c60 + c37 * c150;
            const double c152 =  - 0.1508 * c151;
            const double c153 = c145 + c61 * c58 + c36 * c152 + c58 * c61 + c38 * c149;
            const double c154 = 3. * c128;
            const double c155 = c63 + c63 + rhoa * c154;
            const double c156 = c62 * c64 + c41 * c153 + c64 * c62 + c39 * c155;
            const double c157 = c67 * c65;
            const double c158 = 3 * c36 * c57;
            const double c159 = 4. * Pi * ( c145 + 0.004 * 4 * ( c57 * c158 + c66 * c148) ) ;
            const double c160 = c42 * c159 + c157;
            const double c161 = 2 * c43 * c67;
            const double c162 = c161 * c68;
            const double c163 = std::pow(c69, 2);
            const double c164 =  - c47 * c95;
            const double c165 = c164 / c49;
            const double c166 = 2 * c30 * c96;
            const double c167 = c166 / c136;
            const double c168 = c167 * c50;
            const double c169 = c165 / c51 - c168 / c139;
            const double c170 = c52 * c98 + c32 * c169;
            const double c171 = c47 * c99;
            const double c172 = c170 / c29 - c171 / c49;
            const double c173 =  - c47 * c94;
            const double c174 = c173 / c49;
            const double c175 = 2 * ( c57 * c101 + c35 * c174) ;
            const double c176 =  - 100 * c175;
            const double c177 = c59 * c104 + c37 * c176;
            const double c178 =  - 0.1508 * c177;
            const double c179 = c172 + c61 * c102 + c36 * c178 + c58 * c105 + c38 * c175;
            const double c180 = c41 * c179 + c64 * c106;
            const double c181 = c108 * c65;
            const double c182 = 3 * c36 * c101;
            const double c183 = 4. * Pi * ( c172 + 0.004 * 4 * ( c57 * c182 + c66 * c174) ) ;
            const double c184 = c42 * c183 + c67 * c107;
            const double c185 = 2 * c43 * c108;
            const double c186 = c185 * c68;
            const double c187 = 2 * c70;
            const double c188 = c45 * c6 * c44 * std::pow(c5, c127) * c45;
            const double c189 = 2. * ( c187 + c4 * c188 + c187) ;
            const double c190 =  - c2 * c189;
            const double c191 = 2 * c8 * c71;
            const double c192 = c191 * c72;
            const double c193 = std::pow(c73, 2);
            const double c194 = c190 / c73 - c192 / c193;
            const double c195 = 2 * c9 * c74;
            const double c196 = 2 * c75;
            const double c197 = c195 / c196;
            const double c198 = c197 * c74;
            const double c199 = std::pow(c75, 2);
            const double c200 = c194 / c75 - c198 / c199;
            const double c201 = c11 * c200;
            const double c202 = c71 * c77;
            const double c203 = c12 * c189 + c202;
            const double c204 = c191 * c78;
            const double c205 = c201 / c8 - c202 / c73 - ( c203 / c73 - c204 / c193) ;
            const double c206 =  - c1 * c189;
            const double c207 = c191 * c80;
            const double c208 = c206 / c73 - c207 / c193;
            const double c209 = 2 * ( std::pow(c81, 2) + c14 * c208) ;
            const double c210 =  - 100 * c209;
            const double c211 = c83 * c84 + c16 * c210;
            const double c212 =  - 0.1508 * c211;
            const double c213 = c205 + c85 * c82 + c15 * c212 + c82 * c85 + c17 * c209;
            const double c214 = 3. * c188;
            const double c215 = c87 + c87 + rhob * c214;
            const double c216 =  - ( c86 * c88 + c20 * c213 + c88 * c86 + c18 * c215)  / c21;
            const double c217 = c91 * c89;
            const double c218 = 3 * c15 * c81;
            const double c219 = c205 + 0.004 * 4 * ( c81 * c218 + c90 * c208) ;
            const double c220 = c22 * c219 + c217;
            const double c221 = 2 * c23 * c91;
            const double c222 = c221 * c92;
            const double c223 = std::pow(c93, 2);
            const double c224 =  - c71 * c111;
            const double c225 = c224 / c73;
            const double c226 = 2 * c9 * c112;
            const double c227 = c226 / c196;
            const double c228 = c227 * c74;
            const double c229 = c225 / c75 - c228 / c199;
            const double c230 = c76 * c114 + c11 * c229;
            const double c231 = c71 * c115;
            const double c232 = c230 / c8 - c231 / c73;
            const double c233 =  - c71 * c110;
            const double c234 = c233 / c73;
            const double c235 = 2 * ( c81 * c117 + c14 * c234) ;
            const double c236 =  - 100 * c235;
            const double c237 = c83 * c120 + c16 * c236;
            const double c238 =  - 0.1508 * c237;
            const double c239 = c232 + c85 * c118 + c15 * c238 + c82 * c121 + c17 * c235;
            const double c240 =  - ( c20 * c239 + c88 * c122)  / c21;
            const double c241 = c124 * c89;
            const double c242 = 3 * c15 * c117;
            const double c243 = c232 + 0.004 * 4 * ( c81 * c242 + c90 * c234) ;
            const double c244 = c22 * c243 + c91 * c123;
            const double c245 = 2 * c23 * c124;
            const double c246 = c245 * c92;
            const double c247 = -2 * c94;
            const double c248 = std::pow(c24, 2);
            const double c249 = c247 / c248;
            const double c250 = 7.7956 * c249;
            const double c251 = c250 / c29;
            const double c252 = c167 * c96;
            const double c253 = c251 / c51 - c252 / c139;
            const double c254 = 0.19645 * c249;
            const double c255 = c97 * c98 + c32 * c253 + c98 * c97 + c31 * c254;
            const double c256 = c255 / c29;
            const double c257 = c249 / c29;
            const double c258 = 2 * ( std::pow(c101, 2) + c35 * c257) ;
            const double c259 =  - 100 * c258;
            const double c260 = c103 * c104 + c37 * c259;
            const double c261 =  - 0.1508 * c260;
            const double c262 = c256 + c105 * c102 + c36 * c261 + c102 * c105 + c38 * c258;
            const double c263 = c41 * c262;
            const double c264 = c108 * c107;
            const double c265 = 4. * Pi * ( c256 + 0.004 * 4 * ( c101 * c182 + c66 * c257) ) ;
            const double c266 = c42 * c265 + c264;
            const double c267 = c185 * c109;
            const double c268 = -2 * c110;
            const double c269 = std::pow(c1, 2);
            const double c270 = c268 / c269;
            const double c271 = 7.7956 * c270;
            const double c272 = c271 / c8;
            const double c273 = c227 * c112;
            const double c274 = c272 / c75 - c273 / c199;
            const double c275 = 0.19645 * c270;
            const double c276 = c113 * c114 + c11 * c274 + c114 * c113 + c10 * c275;
            const double c277 = c276 / c8;
            const double c278 = c270 / c8;
            const double c279 = 2 * ( std::pow(c117, 2) + c14 * c278) ;
            const double c280 =  - 100 * c279;
            const double c281 = c119 * c120 + c16 * c280;
            const double c282 =  - 0.1508 * c281;
            const double c283 = c277 + c121 * c118 + c15 * c282 + c118 * c121 + c17 * c279;
            const double c284 =  - ( c20 * c283)  / c21;
            const double c285 = c124 * c123;
            const double c286 = c277 + 0.004 * 4 * ( c117 * c242 + c90 * c278) ;
            const double c287 = c22 * c286 + c285;
            const double c288 = c245 * c125;
            if (rhoa >= eps)
                result.d2e_drara =  - ( c156 / c43 - c157 / c69 - ( c160 / c69 - c162 / c163) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa =  - ( c180 / c43 - c181 / c69 - ( c184 / c69 - c186 / c163) ) ;
            if (rhob >= eps)
                result.d2e_drbrb = c216 / c23 - c217 / c93 - ( c220 / c93 - c222 / c223) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c240 / c23 - c241 / c93 - ( c244 / c93 - c246 / c223) ;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa =  - ( c263 / c43 - c264 / c69 - ( c266 / c69 - c267 / c163) ) ;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c284 / c23 - c285 / c93 - ( c287 / c93 - c288 / c223) ;


            if (n < 3)
                return result;

            // Third derivatives

            const double c289 = c64 * c153;
            const double c290 = c62 * c155;
            const double c291 = 2 * c128;
            const double c292 = c127 - 1;
            const double c293 = c45 * c6 * c45 * c44 * c127 * std::pow(c27, c292) * c45;
            const double c294 = 2. * ( c291 + c291 + c26 * c293 + c291) ;
            const double c295 = c131 * c130;
            const double c296 = 2 * ( std::pow(c47, 2) + c29 * c129) ;
            const double c297 = 2 * c49 * c131;
            const double c298 = std::pow(c133, 2);
            const double c299 = c137 * c134;
            const double c300 = std::pow(c136, 2);
            const double c301 = std::pow(c139, 2);
            const double c302 = c47 * c141;
            const double c303 = c53 * c129 + c302;
            const double c304 = c131 * c143;
            const double c305 = ( c32 * ( ( (  - c25 * c294)  / c49 - c295 / c133 - ( ( c48 * c296 + c295)  / c133 - ( c297 * c132)  / c298) )  / c51 - c299 / c139 - ( ( c50 * ( ( 2 * ( std::pow(c50, 2) + c30 * c134) )  / c136 - ( 2 * c137 * c135)  / c300)  + c299)  / c139 - ( 2 * c51 * c137 * c138)  / c301) ) )  / c29 - c302 / c49 - ( c303 / c49 - ( c131 * c142)  / c133)  - ( ( c129 * c53 + c33 * c294 + c303)  / c49 - c304 / c133 - ( ( c54 * c296 + c304)  / c133 - ( c297 * c144)  / c298) ) ;
            const double c306 = c58 * c152;
            const double c307 = c61 * c149;
            const double c308 = c131 * c146;
            const double c309 = (  - c24 * c294)  / c49 - c308 / c133 - ( ( c56 * c296 + c308)  / c133 - ( c297 * c147)  / c298) ;
            const double c310 = 2 * ( 2 * c57 * c148 + c148 * c57 + c35 * c309) ;
            const double c311 = c67 * c156;
            const double c312 = c65 * c159 + c311;
            const double c313 = c161 * c160;
            const double c314 = std::pow(c163, 2);
            const double c315 = c64 * c179;
            const double c316 = 2 * c167;
            const double c317 = 2 * c51 * c167;
            const double c318 = c47 * c170;
            const double c319 = ( c140 * c98 + c32 * ( ( (  - c129 * c95)  / c49 - ( c131 * c164)  / c133)  / c51 - ( c167 * c134)  / c139 - ( ( c50 * ( ( 2 * ( c50 * c96 + c30 * c165) )  / c136 - ( c316 * c135)  / c300)  + c137 * c165)  / c139 - ( c317 * c138)  / c301) ) )  / c29 - c318 / c49 - ( ( c129 * c99 + c318)  / c49 - ( c131 * c171)  / c133) ;
            const double c320 = c58 * c178;
            const double c321 = c61 * c175;
            const double c322 = (  - c129 * c94)  / c49 - ( c131 * c173)  / c133;
            const double c323 = 2 * ( 2 * c57 * c174 + c148 * c101 + c35 * c322) ;
            const double c324 = c65 * c183 + c67 * c180;
            const double c325 = 2 * c69 * c185;
            const double c326 = c167 * c165;
            const double c327 = ( 2 * ( std::pow(c96, 2) + c30 * c251) )  / c136 - ( c316 * c166)  / c300;
            const double c328 = ( c98 * c169 + c52 * c254 + c169 * c98 + c32 * ( (  - c47 * c250)  / c49 / c51 - c326 / c139 - ( ( c50 * c327 + c326)  / c139 - ( c317 * c168)  / c301) ) )  / c29 - ( c47 * c255)  / c49;
            const double c329 = (  - c47 * c249)  / c49;
            const double c330 = 2 * ( c101 * c174 + c57 * c257 + c174 * c101 + c35 * c329) ;
            const double c331 = c108 * c180;
            const double c332 = 3 * ( c101 * c102 + c36 * c257) ;
            const double c333 = c185 * c184;
            const double c334 = 2 * ( std::pow(c108, 2) + c43 * c265) ;
            const double c335 = c88 * c213;
            const double c336 = c86 * c215;
            const double c337 = 2 * c188;
            const double c338 = c45 * c6 * c45 * c44 * c127 * std::pow(c5, c292) * c45;
            const double c339 = 2. * ( c337 + c337 + c4 * c338 + c337) ;
            const double c340 = c191 * c190;
            const double c341 = 2 * ( std::pow(c71, 2) + c8 * c189) ;
            const double c342 = 2 * c73 * c191;
            const double c343 = std::pow(c193, 2);
            const double c344 = c197 * c194;
            const double c345 = std::pow(c196, 2);
            const double c346 = std::pow(c199, 2);
            const double c347 = c71 * c201;
            const double c348 = c77 * c189 + c347;
            const double c349 = c191 * c203;
            const double c350 = ( c11 * ( ( (  - c2 * c339)  / c73 - c340 / c193 - ( ( c72 * c341 + c340)  / c193 - ( c342 * c192)  / c343) )  / c75 - c344 / c199 - ( ( c74 * ( ( 2 * ( std::pow(c74, 2) + c9 * c194) )  / c196 - ( 2 * c197 * c195)  / c345)  + c344)  / c199 - ( 2 * c75 * c197 * c198)  / c346) ) )  / c8 - c347 / c73 - ( c348 / c73 - ( c191 * c202)  / c193)  - ( ( c189 * c77 + c12 * c339 + c348)  / c73 - c349 / c193 - ( ( c78 * c341 + c349)  / c193 - ( c342 * c204)  / c343) ) ;
            const double c351 = c82 * c212;
            const double c352 = c85 * c209;
            const double c353 = c191 * c206;
            const double c354 = (  - c1 * c339)  / c73 - c353 / c193 - ( ( c80 * c341 + c353)  / c193 - ( c342 * c207)  / c343) ;
            const double c355 = 2 * ( 2 * c81 * c208 + c208 * c81 + c14 * c354) ;
            const double c356 = c91 * c216;
            const double c357 = c89 * c219 + c356;
            const double c358 = c221 * c220;
            const double c359 = std::pow(c223, 2);
            const double c360 = c88 * c239;
            const double c361 = 2 * c227;
            const double c362 = 2 * c75 * c227;
            const double c363 = c71 * c230;
            const double c364 = ( c200 * c114 + c11 * ( ( (  - c189 * c111)  / c73 - ( c191 * c224)  / c193)  / c75 - ( c227 * c194)  / c199 - ( ( c74 * ( ( 2 * ( c74 * c112 + c9 * c225) )  / c196 - ( c361 * c195)  / c345)  + c197 * c225)  / c199 - ( c362 * c198)  / c346) ) )  / c8 - c363 / c73 - ( ( c189 * c115 + c363)  / c73 - ( c191 * c231)  / c193) ;
            const double c365 = c82 * c238;
            const double c366 = c85 * c235;
            const double c367 = (  - c189 * c110)  / c73 - ( c191 * c233)  / c193;
            const double c368 = 2 * ( 2 * c81 * c234 + c208 * c117 + c14 * c367) ;
            const double c369 = c89 * c243 + c91 * c240;
            const double c370 = 2 * c93 * c245;
            const double c371 = c227 * c225;
            const double c372 = ( 2 * ( std::pow(c112, 2) + c9 * c272) )  / c196 - ( c361 * c226)  / c345;
            const double c373 = ( c114 * c229 + c76 * c275 + c229 * c114 + c11 * ( (  - c71 * c271)  / c73 / c75 - c371 / c199 - ( ( c74 * c372 + c371)  / c199 - ( c362 * c228)  / c346) ) )  / c8 - ( c71 * c276)  / c73;
            const double c374 = (  - c71 * c270)  / c73;
            const double c375 = 2 * ( c117 * c234 + c81 * c278 + c234 * c117 + c14 * c374) ;
            const double c376 = c124 * c240;
            const double c377 = 3 * ( c117 * c118 + c15 * c278) ;
            const double c378 = c245 * c244;
            const double c379 = 2 * ( std::pow(c124, 2) + c23 * c286) ;
            const double c380 = c98 * c253;
            const double c381 = c97 * c254;
            const double c382 = ( -2 * c249)  / c248 - ( 2 * c24 * c94 * c247)  / std::pow(c248, 2);
            const double c383 = c167 * c251;
            const double c384 = ( c380 + c381 + c253 * c98 + c32 * ( ( 7.7956 * c382)  / c29 / c51 - c383 / c139 - ( ( c96 * c327 + c383)  / c139 - ( c317 * c252)  / c301) )  + c381 + c380 + c254 * c97 + c31 * 0.19645 * c382)  / c29;
            const double c385 = c102 * c261;
            const double c386 = c105 * c258;
            const double c387 = c382 / c29;
            const double c388 = 2 * ( 2 * c101 * c257 + c257 * c101 + c35 * c387) ;
            const double c389 = c108 * c263;
            const double c390 = c107 * c265 + c389;
            const double c391 = c185 * c266;
            const double c392 = c114 * c274;
            const double c393 = c113 * c275;
            const double c394 = ( -2 * c270)  / c269 - ( 2 * c1 * c110 * c268)  / std::pow(c269, 2);
            const double c395 = c227 * c272;
            const double c396 = ( c392 + c393 + c274 * c114 + c11 * ( ( 7.7956 * c394)  / c8 / c75 - c395 / c199 - ( ( c112 * c372 + c395)  / c199 - ( c362 * c273)  / c346) )  + c393 + c392 + c275 * c113 + c10 * 0.19645 * c394)  / c8;
            const double c397 = c118 * c282;
            const double c398 = c121 * c279;
            const double c399 = c394 / c8;
            const double c400 = 2 * ( 2 * c117 * c278 + c278 * c117 + c14 * c399) ;
            const double c401 = c124 * c284;
            const double c402 = c123 * c286 + c401;
            const double c403 = c245 * c287;
            if (rhoa >= eps)
                result.d3e_drarara =  - ( ( c289 + c290 + c153 * c64 + c41 * ( c305 + c306 + c307 + c152 * c58 + c36 * (  - 0.1508 * ( c60 * c150 + c59 * c151 + c150 * c60 + c37 * (  - 100 * c310) ) )  + c307 + c306 + c149 * c61 + c38 * c310)  + c290 + c289 + c155 * c62 + c39 * ( c154 + c154 + c154 + rhoa * 3. * c293) )  / c43 - c311 / c69 - ( c312 / c69 - ( c161 * c157)  / c163)  - ( ( c159 * c65 + c42 * 4. * Pi * ( c305 + 0.004 * 4 * ( c158 * c148 + c57 * 3 * ( c57 * c58 + c36 * c148)  + c148 * c158 + c66 * c309) )  + c312)  / c69 - c313 / c163 - ( ( c68 * 2 * ( std::pow(c67, 2) + c43 * c159)  + c313)  / c163 - ( 2 * c69 * c161 * c162)  / c314) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa =  - ( ( c315 + c41 * ( c319 + c320 + c321 + c152 * c102 + c36 * (  - 0.1508 * ( c60 * c176 + c59 * c177 + c150 * c104 + c37 * (  - 100 * c323) ) )  + c321 + c320 + c149 * c105 + c38 * c323)  + c315 + c155 * c106)  / c43 - ( c108 * c156)  / c69 - ( c324 / c69 - ( c185 * c157)  / c163)  - ( ( c159 * c107 + c42 * 4. * Pi * ( c319 + 0.004 * 4 * ( c158 * c174 + c57 * 3 * ( c57 * c102 + c36 * c174)  + c148 * c182 + c66 * c322) )  + c324)  / c69 - ( c185 * c160)  / c163 - ( ( c68 * 2 * ( c67 * c108 + c43 * c183)  + c161 * c184)  / c163 - ( c325 * c162)  / c314) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa =  - ( ( c41 * ( c328 + c102 * c178 + c61 * c258 + c178 * c102 + c36 * (  - 0.1508 * ( c104 * c176 + c59 * c260 + c176 * c104 + c37 * (  - 100 * c330) ) )  + c105 * c175 + c58 * c261 + c175 * c105 + c38 * c330)  + c64 * c262)  / c43 - c331 / c69 - ( ( c65 * c265 + c331)  / c69 - ( c185 * c181)  / c163)  - ( ( c183 * c107 + c42 * 4. * Pi * ( c328 + 0.004 * 4 * ( c182 * c174 + c57 * c332 + c174 * c182 + c66 * c329) )  + c107 * c183 + c67 * c263)  / c69 - c333 / c163 - ( ( c68 * c334 + c333)  / c163 - ( c325 * c186)  / c314) ) ) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = (  - ( c335 + c336 + c213 * c88 + c20 * ( c350 + c351 + c352 + c212 * c82 + c15 * (  - 0.1508 * ( c84 * c210 + c83 * c211 + c210 * c84 + c16 * (  - 100 * c355) ) )  + c352 + c351 + c209 * c85 + c17 * c355)  + c336 + c335 + c215 * c86 + c18 * ( c214 + c214 + c214 + rhob * 3. * c338) )  / c21)  / c23 - c356 / c93 - ( c357 / c93 - ( c221 * c217)  / c223)  - ( ( c219 * c89 + c22 * ( c350 + 0.004 * 4 * ( c218 * c208 + c81 * 3 * ( c81 * c82 + c15 * c208)  + c208 * c218 + c90 * c354) )  + c357)  / c93 - c358 / c223 - ( ( c92 * 2 * ( std::pow(c91, 2) + c23 * c219)  + c358)  / c223 - ( 2 * c93 * c221 * c222)  / c359) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (  - ( c360 + c20 * ( c364 + c365 + c366 + c212 * c118 + c15 * (  - 0.1508 * ( c84 * c236 + c83 * c237 + c210 * c120 + c16 * (  - 100 * c368) ) )  + c366 + c365 + c209 * c121 + c17 * c368)  + c360 + c215 * c122)  / c21)  / c23 - ( c124 * c216)  / c93 - ( c369 / c93 - ( c245 * c217)  / c223)  - ( ( c219 * c123 + c22 * ( c364 + 0.004 * 4 * ( c218 * c234 + c81 * 3 * ( c81 * c118 + c15 * c234)  + c208 * c242 + c90 * c367) )  + c369)  / c93 - ( c245 * c220)  / c223 - ( ( c92 * 2 * ( c91 * c124 + c23 * c243)  + c221 * c244)  / c223 - ( c370 * c222)  / c359) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (  - ( c20 * ( c373 + c118 * c238 + c85 * c279 + c238 * c118 + c15 * (  - 0.1508 * ( c120 * c236 + c83 * c281 + c236 * c120 + c16 * (  - 100 * c375) ) )  + c121 * c235 + c82 * c282 + c235 * c121 + c17 * c375)  + c88 * c283)  / c21)  / c23 - c376 / c93 - ( ( c89 * c286 + c376)  / c93 - ( c245 * c241)  / c223)  - ( ( c243 * c123 + c22 * ( c373 + 0.004 * 4 * ( c242 * c234 + c81 * c377 + c234 * c242 + c90 * c374) )  + c123 * c243 + c91 * c284)  / c93 - c378 / c223 - ( ( c92 * c379 + c378)  / c223 - ( c370 * c246)  / c359) ) ;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa =  - ( ( c41 * ( c384 + c385 + c386 + c261 * c102 + c36 * (  - 0.1508 * ( c104 * c259 + c103 * c260 + c259 * c104 + c37 * (  - 100 * c388) ) )  + c386 + c385 + c258 * c105 + c38 * c388) )  / c43 - c389 / c69 - ( c390 / c69 - ( c185 * c264)  / c163)  - ( ( c265 * c107 + c42 * 4. * Pi * ( c384 + 0.004 * 4 * ( c182 * c257 + c101 * c332 + c257 * c182 + c66 * c387) )  + c390)  / c69 - c391 / c163 - ( ( c109 * c334 + c391)  / c163 - ( c325 * c267)  / c314) ) ) ;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (  - ( c20 * ( c396 + c397 + c398 + c282 * c118 + c15 * (  - 0.1508 * ( c120 * c280 + c119 * c281 + c280 * c120 + c16 * (  - 100 * c400) ) )  + c398 + c397 + c279 * c121 + c17 * c400) )  / c21)  / c23 - c401 / c93 - ( c402 / c93 - ( c245 * c285)  / c223)  - ( ( c286 * c123 + c22 * ( c396 + 0.004 * 4 * ( c242 * c278 + c117 * c377 + c278 * c242 + c90 * c399) )  + c402)  / c93 - c403 / c223 - ( ( c125 * c379 + c403)  / c223 - ( c370 * c288)  / c359) ) ;


            return result;
        }
    }
}

