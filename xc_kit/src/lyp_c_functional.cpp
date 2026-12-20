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

            const double c1 = 0.19672 * rhoa * rhob;
            const double c2 = rhoa + rhob;
            const double c3 = 1. / 3.;
            const double c4 = std::pow(c2, c3);
            const double c5 = 0.349 / c4 + 1;
            const double c6 = c2 * c5;
            const double c7 = 8. / 3.;
            const double c8 = std::pow(rhoa, c7) + std::pow(rhob, c7);
            const double c9 = std::pow(3 * std::pow(Pi, 2), 2. / 3.) * 3. * std::pow(2, 11. / 3.);
            const double c10 = -11. / 3.;
            const double c11 = std::pow(c2, c10);
            const double c12 = std::exp(-0.2533 / c4);
            const double c13 = c11 * c12;
            const double c14 = 0.00649176 * c9 * c13;
            const double c15 = rhoa * c14;
            const double c16 = rhob * c15;
            const double c17 = c8 * c16;
            const double c18 = 10. * c5;
            const double c19 = c4 * c5;
            const double c20 = 0.2533 / c4 + 0.349 / c19;
            const double c21 = 1 - 3 * c20;
            const double c22 = c20 - 11;
            const double c23 = c22 * rhoa;
            const double c24 = c21 - c23 / c2;
            const double c25 = rhob * rhoa;
            const double c26 = ( c24 * c25)  / 9. - std::pow(rhob, 2);
            const double c27 = 0.00649176 * c13;
            const double c28 = c26 * c27;
            const double c29 = gammaaa * c28;
            const double c30 = 47 - 7 * c20;
            const double c31 = std::pow(c2, 2);
            const double c32 = ( c30 * c25)  / 9. - ( 4. * c31)  / 3.;
            const double c33 = c32 * c27;
            const double c34 = gammaab * c33;
            const double c35 = c22 * rhob;
            const double c36 = c21 - c35 / c2;
            const double c37 = ( c36 * c25)  / 9. - std::pow(rhoa, 2);
            const double c38 = c37 * c27;
            const double c39 = gammabb * c38;
            result.e =  - ( c1 / c6 + c17 / c18 + c29 / c5 + c34 / c5 + c39 / c5) ;


            if (n < 1)
                return result;

            // First derivatives

            const double c40 = 0.19672 * rhob;
            const double c41 = c3 - 1;
            const double c42 = c3 * std::pow(c2, c41);
            const double c43 = -0.349 * c42;
            const double c44 = std::pow(c4, 2);
            const double c45 = c43 / c44;
            const double c46 = c5 + c2 * c45;
            const double c47 = c46 * c1;
            const double c48 = std::pow(c6, 2);
            const double c49 = c47 / c48;
            const double c50 = c7 - 1;
            const double c51 = c7 * std::pow(rhoa, c50);
            const double c52 = c10 - 1;
            const double c53 = c10 * std::pow(c2, c52);
            const double c54 = 0.2533 * c42;
            const double c55 = c54 / c44;
            const double c56 = c12 * c55;
            const double c57 = c12 * c53 + c11 * c56;
            const double c58 = 0.00649176 * c9 * c57;
            const double c59 = rhoa * c58;
            const double c60 = c14 + c59;
            const double c61 = rhob * c60;
            const double c62 = c16 * c51 + c8 * c61;
            const double c63 = 10. * c45;
            const double c64 = c63 * c17;
            const double c65 = std::pow(c18, 2);
            const double c66 = c64 / c65;
            const double c67 = -0.2533 * c42;
            const double c68 = c5 * c42 + c4 * c45;
            const double c69 = -0.349 * c68;
            const double c70 = std::pow(c19, 2);
            const double c71 = c67 / c44 + c69 / c70;
            const double c72 =  - 3 * c71;
            const double c73 = rhoa * c71;
            const double c74 = c73 + c22;
            const double c75 = c23 / c31;
            const double c76 = c72 - ( c74 / c2 - c75) ;
            const double c77 = ( c25 * c76 + c24 * rhob)  / 9.;
            const double c78 = 0.00649176 * c57;
            const double c79 = c26 * c78;
            const double c80 = c27 * c77 + c79;
            const double c81 = gammaaa * c80;
            const double c82 = c45 * c29;
            const double c83 = std::pow(c5, 2);
            const double c84 = c82 / c83;
            const double c85 =  - 7 * c71;
            const double c86 = c25 * c85;
            const double c87 = 2 * c2;
            const double c88 = ( 4. * c87)  / 3.;
            const double c89 = ( c86 + c30 * rhob)  / 9. - c88;
            const double c90 = c32 * c78;
            const double c91 = c27 * c89 + c90;
            const double c92 = gammaab * c91;
            const double c93 = c45 * c34;
            const double c94 = c93 / c83;
            const double c95 = rhob * c71;
            const double c96 = c35 / c31;
            const double c97 = c72 - ( c95 / c2 - c96) ;
            const double c98 = ( c25 * c97 + c36 * rhob)  / 9. - 2 * rhoa;
            const double c99 = c37 * c78;
            const double c100 = c27 * c98 + c99;
            const double c101 = gammabb * c100;
            const double c102 = c45 * c39;
            const double c103 = c102 / c83;
            const double c104 = 0.19672 * rhoa;
            const double c105 = c7 * std::pow(rhob, c50);
            const double c106 = c15 + rhob * c59;
            const double c107 = c16 * c105 + c8 * c106;
            const double c108 = c72 - ( c73 / c2 - c75) ;
            const double c109 = ( c25 * c108 + c24 * rhoa)  / 9. - 2 * rhob;
            const double c110 = c27 * c109 + c79;
            const double c111 = gammaaa * c110;
            const double c112 = ( c86 + c30 * rhoa)  / 9. - c88;
            const double c113 = c27 * c112 + c90;
            const double c114 = gammaab * c113;
            const double c115 = c95 + c22;
            const double c116 = c72 - ( c115 / c2 - c96) ;
            const double c117 = ( c25 * c116 + c36 * rhoa)  / 9.;
            const double c118 = c27 * c117 + c99;
            const double c119 = gammabb * c118;
            if (rhoa >= eps)
                result.de_dra =  - ( c40 / c6 - c49 + c62 / c18 - c66 + c81 / c5 - c84 + c92 / c5 - c94 + c101 / c5 - c103) ;
            if (rhob >= eps)
                result.de_drb =  - ( c104 / c6 - c49 + c107 / c18 - c66 + c111 / c5 - c84 + c114 / c5 - c94 + c119 / c5 - c103) ;
            if (gammaaa >= eps_gamma)
                result.de_dgaa =  - c28 / c5;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab =  - c33 / c5;
            if (gammabb >= eps_gamma)
                result.de_dgbb =  - c38 / c5;


            if (n < 2)
                return result;

            // Second derivatives

            const double c120 = c46 * c40;
            const double c121 =  - c120;
            const double c122 = c41 - 1;
            const double c123 = c3 * c41 * std::pow(c2, c122);
            const double c124 = -0.349 * c123;
            const double c125 = 2 * c4 * c42;
            const double c126 = c125 * c43;
            const double c127 = std::pow(c44, 2);
            const double c128 = c124 / c44 - c126 / c127;
            const double c129 = c45 + c45 + c2 * c128;
            const double c130 = c1 * c129;
            const double c131 = c130 + c120;
            const double c132 = 2 * c6 * c46;
            const double c133 = c132 * c47;
            const double c134 = std::pow(c48, 2);
            const double c135 = c133 / c134;
            const double c136 = c50 - 1;
            const double c137 = c7 * c50 * std::pow(rhoa, c136);
            const double c138 = c52 - 1;
            const double c139 = c10 * c52 * std::pow(c2, c138);
            const double c140 = 0.2533 * c123;
            const double c141 = c125 * c54;
            const double c142 = c140 / c44 - c141 / c127;
            const double c143 = c55 * c56 + c12 * c142;
            const double c144 = c53 * c56 + c12 * c139 + c56 * c53 + c11 * c143;
            const double c145 = 0.00649176 * c9 * c144;
            const double c146 = rhoa * c145;
            const double c147 = c58 + c146;
            const double c148 = c58 + c147;
            const double c149 = rhob * c148;
            const double c150 = c51 * c61 + c16 * c137 + c61 * c51 + c8 * c149;
            const double c151 = c63 * c62;
            const double c152 = c151 / c65;
            const double c153 = 10. * c128;
            const double c154 = c17 * c153;
            const double c155 = c154 + c151;
            const double c156 = 2 * c18 * c63;
            const double c157 = c156 * c64;
            const double c158 = std::pow(c65, 2);
            const double c159 = c157 / c158;
            const double c160 = c77 * c78;
            const double c161 = -0.2533 * c123;
            const double c162 = c125 * c67;
            const double c163 = c42 * c45 + c5 * c123 + c45 * c42 + c4 * c128;
            const double c164 = -0.349 * c163;
            const double c165 = 2 * c19 * c68;
            const double c166 = c165 * c69;
            const double c167 = std::pow(c70, 2);
            const double c168 = c161 / c44 - c162 / c127 + c164 / c70 - c166 / c167;
            const double c169 =  - 3 * c168;
            const double c170 = rhoa * c168;
            const double c171 = c71 + c170 + c71;
            const double c172 = c74 / c31;
            const double c173 = c87 * c23;
            const double c174 = std::pow(c31, 2);
            const double c175 = c173 / c174;
            const double c176 = c169 - ( c171 / c2 - c172 - ( c172 - c175) ) ;
            const double c177 = ( c76 * rhob + c25 * c176 + rhob * c76)  / 9.;
            const double c178 = 0.00649176 * c144;
            const double c179 = c26 * c178;
            const double c180 = c160 + c27 * c177 + c78 * c77 + c179;
            const double c181 = gammaaa * c180;
            const double c182 = c45 * c81;
            const double c183 = c182 / c83;
            const double c184 = c29 * c128;
            const double c185 = c184 + c182;
            const double c186 = 2 * c5 * c45;
            const double c187 = c186 * c82;
            const double c188 = std::pow(c83, 2);
            const double c189 = c187 / c188;
            const double c190 = c89 * c78;
            const double c191 =  - 7 * c168;
            const double c192 = c25 * c191;
            const double c193 = rhob * c85;
            const double c194 = ( c85 * rhob + c192 + c193)  / 9. - c7;
            const double c195 = c32 * c178;
            const double c196 = c190 + c27 * c194 + c78 * c89 + c195;
            const double c197 = gammaab * c196;
            const double c198 = c45 * c92;
            const double c199 = c198 / c83;
            const double c200 = c34 * c128;
            const double c201 = c200 + c198;
            const double c202 = c186 * c93;
            const double c203 = c202 / c188;
            const double c204 = c98 * c78;
            const double c205 = rhob * c168;
            const double c206 = c95 / c31;
            const double c207 = c87 * c35;
            const double c208 = c207 / c174;
            const double c209 = c169 - ( c205 / c2 - c206 - ( c206 - c208) ) ;
            const double c210 = ( c97 * rhob + c25 * c209 + rhob * c97)  / 9. - 2;
            const double c211 = c37 * c178;
            const double c212 = c204 + c27 * c210 + c78 * c98 + c211;
            const double c213 = gammabb * c212;
            const double c214 = c45 * c101;
            const double c215 = c214 / c83;
            const double c216 = c39 * c128;
            const double c217 = c216 + c214;
            const double c218 = c186 * c102;
            const double c219 = c218 / c188;
            const double c220 = c46 * c104;
            const double c221 = c130 + c220;
            const double c222 = c221 / c48 - c135;
            const double c223 = c60 + rhob * c147;
            const double c224 = c51 * c106 + c61 * c105 + c8 * c223;
            const double c225 = c63 * c107;
            const double c226 = c154 + c225;
            const double c227 = c226 / c65 - c159;
            const double c228 = c170 + c71;
            const double c229 = c73 / c31;
            const double c230 = c229 - c175;
            const double c231 = c169 - ( c228 / c2 - c172 - c230) ;
            const double c232 = ( c76 * rhoa + c25 * c231 + rhob * c108 + c24)  / 9.;
            const double c233 = c78 * c109 + c179;
            const double c234 = c160 + c27 * c232 + c233;
            const double c235 = gammaaa * c234;
            const double c236 = c45 * c111;
            const double c237 = c184 + c236;
            const double c238 = c237 / c83 - c189;
            const double c239 = c85 * rhoa + c192;
            const double c240 = ( c239 + c193 + c30)  / 9. - c7;
            const double c241 = c78 * c112 + c195;
            const double c242 = c190 + c27 * c240 + c241;
            const double c243 = gammaab * c242;
            const double c244 = c45 * c114;
            const double c245 = c200 + c244;
            const double c246 = c245 / c83 - c203;
            const double c247 = c71 + c205;
            const double c248 = c115 / c31;
            const double c249 = c248 - c208;
            const double c250 = c169 - ( c247 / c2 - c206 - c249) ;
            const double c251 = ( c97 * rhoa + c25 * c250 + rhob * c116 + c36)  / 9.;
            const double c252 = c78 * c117 + c211;
            const double c253 = c204 + c27 * c251 + c252;
            const double c254 = gammabb * c253;
            const double c255 = c45 * c119;
            const double c256 = c216 + c255;
            const double c257 = c256 / c83 - c219;
            const double c258 = c45 * c28;
            const double c259 = c258 / c83;
            const double c260 = c45 * c33;
            const double c261 = c260 / c83;
            const double c262 = c45 * c38;
            const double c263 = c262 / c83;
            const double c264 =  - c220;
            const double c265 = c7 * c50 * std::pow(rhob, c136);
            const double c266 = c59 + c59 + rhob * c146;
            const double c267 = c105 * c106 + c16 * c265 + c106 * c105 + c8 * c266;
            const double c268 = c169 - ( c170 / c2 - c229 - c230) ;
            const double c269 = ( c108 * rhoa + c25 * c268 + rhoa * c108)  / 9. - 2;
            const double c270 = c109 * c78 + c27 * c269 + c233;
            const double c271 = gammaaa * c270;
            const double c272 = ( c239 + rhoa * c85)  / 9. - c7;
            const double c273 = c112 * c78 + c27 * c272 + c241;
            const double c274 = gammaab * c273;
            const double c275 = c247 + c71;
            const double c276 = c169 - ( c275 / c2 - c248 - c249) ;
            const double c277 = ( c116 * rhoa + c25 * c276 + rhoa * c116)  / 9.;
            const double c278 = c117 * c78 + c27 * c277 + c252;
            const double c279 = gammabb * c278;
            if (rhoa >= eps)
                result.d2e_drara =  - ( c121 / c48 - ( c131 / c48 - c135)  + c150 / c18 - c152 - ( c155 / c65 - c159)  + c181 / c5 - c183 - ( c185 / c83 - c189)  + c197 / c5 - c199 - ( c201 / c83 - c203)  + c213 / c5 - c215 - ( c217 / c83 - c219) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb =  - ( 0.19672 / c6 - c120 / c48 - c222 + c224 / c18 - c152 - c227 + c235 / c5 - c183 - c238 + c243 / c5 - c199 - c246 + c254 / c5 - c215 - c257) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa =  - ( c80 / c5 - c259) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab =  - ( c91 / c5 - c261) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb =  - ( c100 / c5 - c263) ;
            if (rhob >= eps)
                result.d2e_drbrb =  - ( c264 / c48 - c222 + c267 / c18 - c225 / c65 - c227 + c271 / c5 - c236 / c83 - c238 + c274 / c5 - c244 / c83 - c246 + c279 / c5 - c255 / c83 - c257) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa =  - ( c110 / c5 - c259) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab =  - ( c113 / c5 - c261) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb =  - ( c118 / c5 - c263) ;


            if (n < 3)
                return result;

            // Third derivatives

            const double c280 = c40 * c129;
            const double c281 = ( c132 * c121)  / c134;
            const double c282 = c3 * c41 * c122 * std::pow(c2, c122 - 1);
            const double c283 = c125 * c124;
            const double c284 = 2 * ( std::pow(c42, 2) + c4 * c123) ;
            const double c285 = 2 * c44 * c125;
            const double c286 = std::pow(c127, 2);
            const double c287 = ( -0.349 * c282)  / c44 - c283 / c127 - ( ( c43 * c284 + c283)  / c127 - ( c285 * c126)  / c286) ;
            const double c288 = c1 * ( c128 + c128 + c128 + c2 * c287) ;
            const double c289 = c132 * c131;
            const double c290 = c289 / c134;
            const double c291 = c47 * 2 * ( std::pow(c46, 2) + c6 * c129) ;
            const double c292 = ( 2 * c48 * c132 * c133)  / std::pow(c134, 2);
            const double c293 = c61 * c137;
            const double c294 = c51 * c149;
            const double c295 = c136 - 1;
            const double c296 = c56 * c139;
            const double c297 = c53 * c143;
            const double c298 = c125 * c140;
            const double c299 = c296 + c297 + c139 * c56 + c12 * c10 * c52 * c138 * std::pow(c2, c138 - 1) + c297 + c296 + c143 * c53 + c11 * ( c56 * c142 + c55 * c143 + c142 * c56 + c12 * ( ( 0.2533 * c282)  / c44 - c298 / c127 - ( ( c54 * c284 + c298)  / c127 - ( c285 * c141)  / c286) ) ) ;
            const double c300 = rhoa * 0.00649176 * c9 * c299;
            const double c301 = c145 + c300;
            const double c302 = c145 + c301;
            const double c303 = c63 * c150;
            const double c304 = c303 / c65;
            const double c305 = c62 * c153;
            const double c306 = c305 + c303;
            const double c307 = ( c156 * c151)  / c158;
            const double c308 = c17 * 10. * c287;
            const double c309 = c156 * c155;
            const double c310 = c309 / c158;
            const double c311 = c64 * 2 * ( std::pow(c63, 2) + c18 * c153) ;
            const double c312 = ( 2 * c65 * c156 * c157)  / std::pow(c158, 2);
            const double c313 = c78 * c177;
            const double c314 = c77 * c178;
            const double c315 = c177 * c78;
            const double c316 = rhob * c176;
            const double c317 = c125 * c161;
            const double c318 = c45 * c123;
            const double c319 = c42 * c128;
            const double c320 = c165 * c164;
            const double c321 = ( -0.2533 * c282)  / c44 - c317 / c127 - ( ( c67 * c284 + c317)  / c127 - ( c285 * c162)  / c286)  + ( -0.349 * ( c318 + c319 + c123 * c45 + c5 * c282 + c319 + c318 + c128 * c42 + c4 * c287) )  / c70 - c320 / c167 - ( ( c69 * 2 * ( std::pow(c68, 2) + c19 * c163)  + c320)  / c167 - ( 2 * c70 * c165 * c166)  / std::pow(c167, 2)) ;
            const double c322 =  - 3 * c321;
            const double c323 = rhoa * c321;
            const double c324 = c168 + c323;
            const double c325 = c171 / c31;
            const double c326 = c87 * c74;
            const double c327 = c326 / c174;
            const double c328 = c325 - c327;
            const double c329 = 2 * c23;
            const double c330 = 2 * c31 * c87;
            const double c331 = std::pow(c174, 2);
            const double c332 = ( c330 * c173)  / c331;
            const double c333 = 0.00649176 * c299;
            const double c334 = c26 * c333;
            const double c335 = c45 * c181;
            const double c336 = c335 / c83;
            const double c337 = c81 * c128;
            const double c338 = c337 + c335;
            const double c339 = ( c186 * c182)  / c188;
            const double c340 = c29 * c287;
            const double c341 = c186 * c185;
            const double c342 = c341 / c188;
            const double c343 = 2 * ( std::pow(c45, 2) + c5 * c128) ;
            const double c344 = c82 * c343;
            const double c345 = 2 * c83 * c186;
            const double c346 = std::pow(c188, 2);
            const double c347 = ( c345 * c187)  / c346;
            const double c348 = c78 * c194;
            const double c349 = c89 * c178;
            const double c350 = c194 * c78;
            const double c351 = rhob * c191;
            const double c352 = c25 * (  - 7 * c321) ;
            const double c353 = c32 * c333;
            const double c354 = c45 * c197;
            const double c355 = c354 / c83;
            const double c356 = c92 * c128;
            const double c357 = c356 + c354;
            const double c358 = ( c186 * c198)  / c188;
            const double c359 = c34 * c287;
            const double c360 = c186 * c201;
            const double c361 = c360 / c188;
            const double c362 = c93 * c343;
            const double c363 = ( c345 * c202)  / c346;
            const double c364 = c78 * c210;
            const double c365 = c98 * c178;
            const double c366 = c210 * c78;
            const double c367 = rhob * c209;
            const double c368 = rhob * c321;
            const double c369 = c205 / c31;
            const double c370 = c87 * c95;
            const double c371 = c370 / c174;
            const double c372 = c369 - c371;
            const double c373 = 2 * c35;
            const double c374 = ( c330 * c207)  / c331;
            const double c375 = c37 * c333;
            const double c376 = c45 * c213;
            const double c377 = c376 / c83;
            const double c378 = c101 * c128;
            const double c379 = c378 + c376;
            const double c380 = ( c186 * c214)  / c188;
            const double c381 = c39 * c287;
            const double c382 = c186 * c217;
            const double c383 = c382 / c188;
            const double c384 = c102 * c343;
            const double c385 = ( c345 * c218)  / c346;
            const double c386 = c280 + 0.19672 * c46;
            const double c387 = c129 * c104 + c288;
            const double c388 = c132 * c221;
            const double c389 = ( c291 + c388)  / c134 - c292;
            const double c390 = c51 * c223;
            const double c391 = c63 * c224;
            const double c392 = c305 + c391;
            const double c393 = c392 / c65 - c307;
            const double c394 = c153 * c107 + c308;
            const double c395 = c156 * c226;
            const double c396 = ( c311 + c395)  / c158 - c312;
            const double c397 = c78 * c232;
            const double c398 = c397 + c314;
            const double c399 = rhob * c231;
            const double c400 = c228 / c31;
            const double c401 = c400 - c327;
            const double c402 = c87 * c73;
            const double c403 = ( c329 + c402)  / c174 - c332;
            const double c404 = c178 * c109 + c334;
            const double c405 = c45 * c235;
            const double c406 = c337 + c405;
            const double c407 = c406 / c83 - c339;
            const double c408 = c128 * c111 + c340;
            const double c409 = c186 * c237;
            const double c410 = ( c344 + c409)  / c188 - c347;
            const double c411 = c78 * c240;
            const double c412 = c411 + c349;
            const double c413 = c191 * rhoa + c352;
            const double c414 = c85 + c351;
            const double c415 = c178 * c112 + c353;
            const double c416 = c45 * c243;
            const double c417 = c356 + c416;
            const double c418 = c417 / c83 - c358;
            const double c419 = c128 * c114 + c359;
            const double c420 = c186 * c245;
            const double c421 = ( c362 + c420)  / c188 - c363;
            const double c422 = c78 * c251;
            const double c423 = c422 + c365;
            const double c424 = rhob * c250;
            const double c425 = c168 + c368;
            const double c426 = c247 / c31;
            const double c427 = c426 - c371;
            const double c428 = c87 * c115;
            const double c429 = ( c373 + c428)  / c174 - c374;
            const double c430 = c178 * c117 + c375;
            const double c431 = c45 * c254;
            const double c432 = c378 + c431;
            const double c433 = c432 / c83 - c380;
            const double c434 = c128 * c119 + c381;
            const double c435 = c186 * c256;
            const double c436 = ( c384 + c435)  / c188 - c385;
            const double c437 = c45 * c80;
            const double c438 = c437 / c83;
            const double c439 = c128 * c28;
            const double c440 = ( c186 * c258)  / c188;
            const double c441 = c45 * c91;
            const double c442 = c441 / c83;
            const double c443 = c128 * c33;
            const double c444 = ( c186 * c260)  / c188;
            const double c445 = c45 * c100;
            const double c446 = c445 / c83;
            const double c447 = c128 * c38;
            const double c448 = ( c186 * c262)  / c188;
            const double c449 = c104 * c129;
            const double c450 = ( c387 + c449)  / c48 - c388 / c134 - c389;
            const double c451 = c63 * c267;
            const double c452 = c107 * c153 + c451;
            const double c453 = ( c394 + c452)  / c65 - c395 / c158 - c396;
            const double c454 = c170 / c31;
            const double c455 = c454 - c402 / c174;
            const double c456 = c455 - c403;
            const double c457 = c109 * c178;
            const double c458 = c78 * c269;
            const double c459 = c457 + c458 + c404;
            const double c460 = c45 * c271;
            const double c461 = c111 * c128 + c460;
            const double c462 = ( c408 + c461)  / c83 - c409 / c188 - c410;
            const double c463 = rhoa * c191;
            const double c464 = c463 + c413;
            const double c465 = c112 * c178;
            const double c466 = c78 * c272;
            const double c467 = c465 + c466 + c415;
            const double c468 = c45 * c274;
            const double c469 = c114 * c128 + c468;
            const double c470 = ( c419 + c469)  / c83 - c420 / c188 - c421;
            const double c471 = c168 + c425;
            const double c472 = c275 / c31;
            const double c473 = c472 - c428 / c174;
            const double c474 = c473 - c429;
            const double c475 = c117 * c178;
            const double c476 = c78 * c277;
            const double c477 = c475 + c476 + c430;
            const double c478 = c45 * c279;
            const double c479 = c119 * c128 + c478;
            const double c480 = ( c434 + c479)  / c83 - c435 / c188 - c436;
            const double c481 = c45 * c110;
            const double c482 = ( c439 + c481)  / c83 - c440;
            const double c483 = c45 * c113;
            const double c484 = ( c443 + c483)  / c83 - c444;
            const double c485 = c45 * c118;
            const double c486 = ( c447 + c485)  / c83 - c448;
            const double c487 = c106 * c265;
            const double c488 = c105 * c266;
            const double c489 = rhoa * c268;
            const double c490 = rhoa * c276;
            if (rhoa >= eps)
                result.d3e_drarara =  - ( (  - c280)  / c48 - c281 - ( ( c129 * c40 + c288 + c280)  / c48 - c290 - ( ( c291 + c289)  / c134 - c292) )  + ( c293 + c294 + c137 * c61 + c16 * c7 * c50 * c136 * std::pow(rhoa, c295) + c294 + c293 + c149 * c51 + c8 * rhob * ( c145 + c302) )  / c18 - c304 - ( c306 / c65 - c307)  - ( ( c153 * c62 + c308 + c306)  / c65 - c310 - ( ( c311 + c309)  / c158 - c312) )  + ( gammaaa * ( c313 + c314 + c315 + c27 * ( c316 + c176 * rhob + c25 * ( c322 - ( ( c168 + c324 + c168)  / c2 - c325 - c328 - ( c328 - ( ( c329 + c326)  / c174 - c332) ) ) )  + c316)  / 9. + c314 + c313 + c178 * c77 + c334) )  / c5 - c336 - ( c338 / c83 - c339)  - ( ( c128 * c81 + c340 + c338)  / c83 - c342 - ( ( c344 + c341)  / c188 - c347) )  + ( gammaab * ( c348 + c349 + c350 + c27 * ( c351 + c191 * rhob + c352 + c351)  / 9. + c349 + c348 + c178 * c89 + c353) )  / c5 - c355 - ( c357 / c83 - c358)  - ( ( c128 * c92 + c359 + c357)  / c83 - c361 - ( ( c362 + c360)  / c188 - c363) )  + ( gammabb * ( c364 + c365 + c366 + c27 * ( c367 + c209 * rhob + c25 * ( c322 - ( c368 / c2 - c369 - c372 - ( c372 - ( ( c373 + c370)  / c174 - c374) ) ) )  + c367)  / 9. + c365 + c364 + c178 * c98 + c375) )  / c5 - c377 - ( c379 / c83 - c380)  - ( ( c128 * c101 + c381 + c379)  / c83 - c383 - ( ( c384 + c382)  / c188 - c385) ) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb =  - ( (  - c386)  / c48 - c281 - ( ( c387 + c386)  / c48 - c290 - c389)  + ( c390 + c137 * c106 + c390 + c149 * c105 + c8 * ( c148 + rhob * c302) )  / c18 - c304 - c393 - ( ( c394 + c392)  / c65 - c310 - c396)  + ( gammaaa * ( c398 + c315 + c27 * ( c399 + c76 + c176 * rhoa + c25 * ( c322 - ( ( c324 + c168)  / c2 - c325 - c401 - ( c401 - c403) ) )  + c76 + c399)  / 9. + c314 + c397 + c404) )  / c5 - c336 - c407 - ( ( c408 + c406)  / c83 - c342 - c410)  + ( gammaab * ( c412 + c350 + c27 * ( c351 + c85 + c413 + c414)  / 9. + c349 + c411 + c415) )  / c5 - c355 - c418 - ( ( c419 + c417)  / c83 - c361 - c421)  + ( gammabb * ( c423 + c366 + c27 * ( c424 + c97 + c209 * rhoa + c25 * ( c322 - ( c425 / c2 - c369 - c427 - ( c427 - c429) ) )  + c97 + c424)  / 9. + c365 + c422 + c430) )  / c5 - c377 - c433 - ( ( c434 + c432)  / c83 - c383 - c436) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa =  - ( c180 / c5 - c438 - ( ( c439 + c437)  / c83 - c440) ) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_draragab =  - ( c196 / c5 - c442 - ( ( c443 + c441)  / c83 - c444) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb =  - ( c212 / c5 - c446 - ( ( c447 + c445)  / c83 - c448) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb =  - ( ( -0.19672 * c46)  / c48 - ( c386 / c48 - ( c132 * c120)  / c134)  - c450 + ( c51 * c266 + c105 * c223 + c61 * c265 + c223 * c105 + c8 * ( c147 + c147 + rhob * c301) )  / c18 - c391 / c65 - c393 - c453 + ( gammaaa * ( c398 + c232 * c78 + c27 * ( rhoa * c231 + c231 * rhoa + c25 * ( c322 - ( ( c323 + c168)  / c2 - c400 - c401 - c456) )  + c108 + rhob * c268 + c108)  / 9. + c459) )  / c5 - c405 / c83 - c407 - c462 + ( gammaab * ( c412 + c240 * c78 + c27 * ( c464 + c414 + c85)  / 9. + c467) )  / c5 - c416 / c83 - c418 - c470 + ( gammabb * ( c423 + c251 * c78 + c27 * ( rhoa * c250 + c250 * rhoa + c25 * ( c322 - ( c471 / c2 - c426 - c427 - c474) )  + c116 + rhob * c276 + c116)  / 9. + c477) )  / c5 - c431 / c83 - c433 - c480) ;
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa =  - ( c234 / c5 - c438 - c482) ;
            if (rhoa >= eps && rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drarbgab =  - ( c242 / c5 - c442 - c484) ;
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb =  - ( c253 / c5 - c446 - c486) ;
            if (rhob >= eps)
                result.d3e_drbrbrb =  - ( (  - c449)  / c48 - ( c132 * c264)  / c134 - c450 + ( c487 + c488 + c265 * c106 + c16 * c7 * c50 * c136 * std::pow(rhob, c295) + c488 + c487 + c266 * c105 + c8 * ( c146 + c146 + c146 + rhob * c300) )  / c18 - c451 / c65 - ( c452 / c65 - ( c156 * c225)  / c158)  - c453 + ( gammaaa * ( c458 + c457 + c269 * c78 + c27 * ( c489 + c268 * rhoa + c25 * ( c322 - ( c323 / c2 - c454 - c455 - c456) )  + c489)  / 9. + c459) )  / c5 - c460 / c83 - ( c461 / c83 - ( c186 * c236)  / c188)  - c462 + ( gammaab * ( c466 + c465 + c272 * c78 + c27 * ( c464 + c463)  / 9. + c467) )  / c5 - c468 / c83 - ( c469 / c83 - ( c186 * c244)  / c188)  - c470 + ( gammabb * ( c476 + c475 + c277 * c78 + c27 * ( c490 + c276 * rhoa + c25 * ( c322 - ( ( c471 + c168)  / c2 - c472 - c473 - c474) )  + c490)  / 9. + c477) )  / c5 - c478 / c83 - ( c479 / c83 - ( c186 * c255)  / c188)  - c480) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa =  - ( c270 / c5 - c481 / c83 - c482) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbrbgab =  - ( c273 / c5 - c483 / c83 - c484) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb =  - ( c278 / c5 - c485 / c83 - c486) ;


            return result;
        }
    }
}

