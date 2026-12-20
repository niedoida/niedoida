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
        XCFunctionalData vwn_c_functional(
            double rhoa, double rhob,
            unsigned n)
        {
            const double eps = std::numeric_limits<double>::epsilon();
            const double Pi = 3.1415926535897932384626433832795028842;

            XCFunctionalData result;

            if (rhoa + rhob < 2 * eps)
                return result;

            // The derivatives share their subexpressions, so the variables
            // of each order serve the higher orders too.  They are computed
            // whatever the guards on the derivatives: those keep only the
            // derivatives with respect to a density below eps zero, and the
            // variables only they need may come out infinite or NaN, unused.

            // Value of the functional itself, and its limits where one of
            // the densities is below eps

            const double c1 = rhoa + rhob;
            const double c2 = 4. * Pi * c1;
            const double c3 = 3. / c2;
            const double c4 = 1. / 3.;
            const double c5 = std::pow(c3, c4);
            const double c6 = std::sqrt(c5);
            const double c7 = c5 + 3.72744 * c6 + 12.9352;
            const double c8 = c5 / c7;
            const double c9 = std::sqrt(0.378469910464e2);
            const double c10 = 2 * c6;
            const double c11 = c10 + 3.72744;
            const double c12 = c9 / c11;
            const double c13 = std::atan(c12);
            const double c14 = c6 + 0.10498;
            const double c15 = std::pow(c14, 2);
            const double c16 = c15 / c7;
            const double c17 = 0.03109070000 * ( std::log(c8) + ( 7.45488 * c13)  / c9 - ( -0.3913066512 * ( std::log(c16) + ( 7.03496 * c13)  / c9) )  / 12.5549141492) ;
            const double c18 = c6 + 0.0047584;
            const double c19 = std::pow(c18, 2);
            const double c20 = c5 + 1.13107 * c6 + 13.0045;
            const double c21 = c19 / c20;
            const double c22 = std::sqrt(0.507386806551e2);
            const double c23 = c10 + 1.13107;
            const double c24 = c22 / c23;
            const double c25 = std::atan(c24);
            const double c26 = c5 / c20;
            const double c27 = ( -0.005382083488 * ( std::log(c21) + ( 2.2431064 * c25)  / c22) )  / 12.99914055888256 - ( std::log(c26) + ( 2.26214 * c25)  / c22) ;
            const double c28 = rhoa - rhob;
            const double c29 = 0.9999999999999999 * c28;
            const double c30 = c29 / c1;
            const double c31 = c30 + 1.;
            const double c32 = 4. / 3.;
            const double c33 = 1. - c30;
            const double c34 = std::pow(c31, c32) + std::pow(c33, c32) - 2.;
            const double c35 = c27 * c34;
            const double c36 = c5 + 7.06042 * c6 + 18.0578;
            const double c37 = c5 / c36;
            const double c38 = std::sqrt(0.223816694236e2);
            const double c39 = c10 + 7.06042;
            const double c40 = c38 / c39;
            const double c41 = std::atan(c40);
            const double c42 = c6 + 0.325;
            const double c43 = std::pow(c42, 2);
            const double c44 = c43 / c36;
            const double c45 = 6. * std::pow(Pi, 2);
            const double c46 = 1.7099209341613653 * ( 0.01554535000 * ( std::log(c37) + ( 0.1412084e2 * c41)  / c38 - ( -2.2946365 * ( std::log(c44) + ( 0.1282084e2 * c41)  / c38) )  / 15.8687885)  - c17)  * c45;
            const double c47 = c46 / c27 - 1;
            const double c48 = c28 / c1;
            const double c49 = std::pow(c48, 4);
            const double c50 = c47 * c49 + 1;
            const double c51 = 3.4198418683227306 * ( std::pow(2., c4) - 1.)  * c45;
            const double c52 = c17 + ( c35 * c50)  / c51;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c52;
            if (rhoa < eps) {
                const double c53 = std::pow(3. / ( 4. * Pi * rhob) , c4);
                const double c54 = std::sqrt(c53);
                const double c55 = c53 + 3.72744 * c54 + 12.9352;
                const double c56 = 2 * c54;
                const double c57 = std::atan(c9 / ( c56 + 3.72744) );
                const double c58 = 0.03109070000 * ( std::log(c53 / c55) + ( 7.45488 * c57)  / c9 - ( -0.3913066512 * ( std::log(std::pow(c54 + 0.10498, 2) / c55) + ( 7.03496 * c57)  / c9) )  / 12.5549141492) ;
                const double c59 = c53 + 1.13107 * c54 + 13.0045;
                const double c60 = std::atan(c22 / ( c56 + 1.13107) );
                const double c61 = ( -0.005382083488 * ( std::log(std::pow(c54 + 0.0047584, 2) / c59) + ( 2.2431064 * c60)  / c22) )  / 12.99914055888256 - ( std::log(c53 / c59) + ( 2.26214 * c60)  / c22) ;
                const double c62 = ( -0.9999999999999999 * rhob)  / rhob;
                const double c63 = c53 + 7.06042 * c54 + 18.0578;
                const double c64 = std::atan(c38 / ( c56 + 7.06042) );
                result.e = rhob * ( c58 + ( c61 * ( std::pow(c62 + 1., c32) + std::pow(1. - c62, c32) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( std::log(c53 / c63) + ( 0.1412084e2 * c64)  / c38 - ( -2.2946365 * ( std::log(std::pow(c54 + 0.325, 2) / c63) + ( 0.1282084e2 * c64)  / c38) )  / 15.8687885)  - c58)  * c45)  / c61 - 1)  * std::pow((  - rhob)  / rhob, 4) + 1) )  / c51) ;
            }
            if (rhob < eps) {
                const double c65 = std::pow(3. / ( 4. * Pi * rhoa) , c4);
                const double c66 = std::sqrt(c65);
                const double c67 = c65 + 3.72744 * c66 + 12.9352;
                const double c68 = 2 * c66;
                const double c69 = std::atan(c9 / ( c68 + 3.72744) );
                const double c70 = 0.03109070000 * ( std::log(c65 / c67) + ( 7.45488 * c69)  / c9 - ( -0.3913066512 * ( std::log(std::pow(c66 + 0.10498, 2) / c67) + ( 7.03496 * c69)  / c9) )  / 12.5549141492) ;
                const double c71 = c65 + 1.13107 * c66 + 13.0045;
                const double c72 = std::atan(c22 / ( c68 + 1.13107) );
                const double c73 = ( -0.005382083488 * ( std::log(std::pow(c66 + 0.0047584, 2) / c71) + ( 2.2431064 * c72)  / c22) )  / 12.99914055888256 - ( std::log(c65 / c71) + ( 2.26214 * c72)  / c22) ;
                const double c74 = ( 0.9999999999999999 * rhoa)  / rhoa;
                const double c75 = c65 + 7.06042 * c66 + 18.0578;
                const double c76 = std::atan(c38 / ( c68 + 7.06042) );
                result.e = rhoa * ( c70 + ( c73 * ( std::pow(c74 + 1., c32) + std::pow(1. - c74, c32) - 2.)  * 1.7099209341613653 * ( 0.01554535000 * ( std::log(c65 / c75) + ( 0.1412084e2 * c76)  / c38 - ( -2.2946365 * ( std::log(std::pow(c66 + 0.325, 2) / c75) + ( 0.1282084e2 * c76)  / c38) )  / 15.8687885)  - c70)  * c45)  / ( c73 * c51) ) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c77 = c4 - 1;
            const double c78 = c4 * std::pow(c3, c77);
            const double c79 = 4. * Pi;
            const double c80 = -3. * c79;
            const double c81 = std::pow(c2, 2);
            const double c82 = c80 / c81;
            const double c83 = c78 * c82;
            const double c84 = c83 / c10;
            const double c85 = c83 + 3.72744 * c84;
            const double c86 = c85 * c5;
            const double c87 = std::pow(c7, 2);
            const double c88 = c83 / c7 - c86 / c87;
            const double c89 = 2 * c84;
            const double c90 =  - c89 * c9;
            const double c91 = std::pow(c11, 2);
            const double c92 = c90 / c91;
            const double c93 = std::pow(c12, 2) + 1;
            const double c94 = c92 / c93;
            const double c95 = 2 * c14 * c84;
            const double c96 = c85 * c15;
            const double c97 = c95 / c7 - c96 / c87;
            const double c98 = 0.0310907 * ( c88 / c8 + ( 7.45488 * c94)  / c9 - ( -0.3913066512 * ( c97 / c16 + ( 7.03496 * c94)  / c9) )  / 12.5549141492) ;
            const double c99 = 2 * c18 * c84;
            const double c100 = c83 + 1.13107 * c84;
            const double c101 = c100 * c19;
            const double c102 = std::pow(c20, 2);
            const double c103 = c99 / c20 - c101 / c102;
            const double c104 =  - c89 * c22;
            const double c105 = std::pow(c23, 2);
            const double c106 = c104 / c105;
            const double c107 = std::pow(c24, 2) + 1;
            const double c108 = c106 / c107;
            const double c109 = c100 * c5;
            const double c110 = c83 / c20 - c109 / c102;
            const double c111 = ( -0.005382083488 * ( c103 / c21 + ( 2.2431064 * c108)  / c22) )  / 12.99914055888256 - ( c110 / c26 + ( 2.26214 * c108)  / c22) ;
            const double c112 = c34 * c111;
            const double c113 = c32 - 1;
            const double c114 = c32 * std::pow(c31, c113);
            const double c115 = 0.9999999999999999 / c1;
            const double c116 = std::pow(c1, 2);
            const double c117 = c29 / c116;
            const double c118 = c115 - c117;
            const double c119 = c32 * std::pow(c33, c113);
            const double c120 =  - c118;
            const double c121 = c114 * c118 + c119 * c120;
            const double c122 = c112 + c27 * c121;
            const double c123 = c83 + 7.06042 * c84;
            const double c124 = c123 * c5;
            const double c125 = std::pow(c36, 2);
            const double c126 = c83 / c36 - c124 / c125;
            const double c127 =  - c89 * c38;
            const double c128 = std::pow(c39, 2);
            const double c129 = c127 / c128;
            const double c130 = std::pow(c40, 2) + 1;
            const double c131 = c129 / c130;
            const double c132 = 2 * c42 * c84;
            const double c133 = c123 * c43;
            const double c134 = c132 / c36 - c133 / c125;
            const double c135 = 1.7099209341613653 * c45 * ( 0.01554535 * ( c126 / c37 + ( 0.1412084e2 * c131)  / c38 - ( -2.2946365 * ( c134 / c44 + ( 0.1282084e2 * c131)  / c38) )  / 15.8687885)  - c98) ;
            const double c136 = c111 * c46;
            const double c137 = std::pow(c27, 2);
            const double c138 = c135 / c27 - c136 / c137;
            const double c139 = c49 * c138;
            const double c140 = std::pow(c48, 3);
            const double c141 = 1 / c1;
            const double c142 = c28 / c116;
            const double c143 = c141 - c142;
            const double c144 = 4 * c140 * c143;
            const double c145 = c139 + c47 * c144;
            const double c146 = c98 + ( c50 * c122 + c35 * c145)  / c51;
            const double c147 =  - ( c115 + c117) ;
            const double c148 =  - c147;
            const double c149 = c114 * c147 + c119 * c148;
            const double c150 = c112 + c27 * c149;
            const double c151 =  - ( c141 + c142) ;
            const double c152 = 4 * c140 * c151;
            const double c153 = c139 + c47 * c152;
            const double c154 = c98 + ( c50 * c150 + c35 * c153)  / c51;
            if (rhoa >= eps)
                result.de_dra = c52 + c1 * c146;
            if (rhob >= eps)
                result.de_drb = c52 + c1 * c154;


            if (n < 2)
                return result;

            // Second derivatives

            const double c155 = c77 - 1;
            const double c156 = c77 * std::pow(c3, c155);
            const double c157 = c4 * c156 * c82;
            const double c158 = 2 * c2 * c79;
            const double c159 =  - c158 * c80;
            const double c160 = std::pow(c81, 2);
            const double c161 = c159 / c160;
            const double c162 = c82 * c157 + c78 * c161;
            const double c163 = c85 * c83;
            const double c164 = c89 * c83;
            const double c165 = std::pow(c10, 2);
            const double c166 = c162 / c10 - c164 / c165;
            const double c167 = c162 + 3.72744 * c166;
            const double c168 = c5 * c167 + c163;
            const double c169 = 2 * c7 * c85;
            const double c170 = c169 * c86;
            const double c171 = std::pow(c87, 2);
            const double c172 = c162 / c7 - c163 / c87 - ( c168 / c87 - c170 / c171) ;
            const double c173 = std::pow(c88, 2);
            const double c174 = std::pow(c8, 2);
            const double c175 = 2 * c166;
            const double c176 =  - c9 * c175;
            const double c177 = 2 * c11 * c89;
            const double c178 = c177 * c90;
            const double c179 = std::pow(c91, 2);
            const double c180 = c176 / c91 - c178 / c179;
            const double c181 = 2 * c12 * c92;
            const double c182 = c181 * c92;
            const double c183 = std::pow(c93, 2);
            const double c184 = c180 / c93 - c182 / c183;
            const double c185 = std::pow(c84, 2);
            const double c186 = 2 * ( c185 + c14 * c166) ;
            const double c187 = c85 * c95;
            const double c188 = c15 * c167 + c187;
            const double c189 = c169 * c96;
            const double c190 = c186 / c7 - c187 / c87 - ( c188 / c87 - c189 / c171) ;
            const double c191 = std::pow(c97, 2);
            const double c192 = std::pow(c16, 2);
            const double c193 = 0.0310907 * ( c172 / c8 - c173 / c174 + ( 7.45488 * c184)  / c9 - ( -0.3913066512 * ( c190 / c16 - c191 / c192 + ( 7.03496 * c184)  / c9) )  / 12.5549141492) ;
            const double c194 = 2 * ( c185 + c18 * c166) ;
            const double c195 = c100 * c99;
            const double c196 = c162 + 1.13107 * c166;
            const double c197 = c19 * c196 + c195;
            const double c198 = 2 * c20 * c100;
            const double c199 = c198 * c101;
            const double c200 = std::pow(c102, 2);
            const double c201 = c194 / c20 - c195 / c102 - ( c197 / c102 - c199 / c200) ;
            const double c202 = std::pow(c103, 2);
            const double c203 = std::pow(c21, 2);
            const double c204 =  - c22 * c175;
            const double c205 = 2 * c23 * c89;
            const double c206 = c205 * c104;
            const double c207 = std::pow(c105, 2);
            const double c208 = c204 / c105 - c206 / c207;
            const double c209 = 2 * c24 * c106;
            const double c210 = c209 * c106;
            const double c211 = std::pow(c107, 2);
            const double c212 = c208 / c107 - c210 / c211;
            const double c213 = c100 * c83;
            const double c214 = c5 * c196 + c213;
            const double c215 = c198 * c109;
            const double c216 = c162 / c20 - c213 / c102 - ( c214 / c102 - c215 / c200) ;
            const double c217 = std::pow(c110, 2);
            const double c218 = std::pow(c26, 2);
            const double c219 = ( -0.005382083488 * ( c201 / c21 - c202 / c203 + ( 2.2431064 * c212)  / c22) )  / 12.99914055888256 - ( c216 / c26 - c217 / c218 + ( 2.26214 * c212)  / c22) ;
            const double c220 = c34 * c219;
            const double c221 = c121 * c111;
            const double c222 = c113 - 1;
            const double c223 = c113 * std::pow(c31, c222);
            const double c224 = c32 * c223 * c118;
            const double c225 = -0.9999999999999999 / c116;
            const double c226 = 0.9999999999999999 / c116;
            const double c227 = 2 * c1;
            const double c228 = c227 * c29;
            const double c229 = std::pow(c116, 2);
            const double c230 = c228 / c229;
            const double c231 = c225 - ( c226 - c230) ;
            const double c232 = c113 * std::pow(c33, c222);
            const double c233 = c32 * c232 * c120;
            const double c234 =  - c231;
            const double c235 = c118 * c224 + c114 * c231 + c120 * c233 + c119 * c234;
            const double c236 = c111 * c121 + c220 + c221 + c27 * c235;
            const double c237 = c123 * c83;
            const double c238 = c162 + 7.06042 * c166;
            const double c239 = c5 * c238 + c237;
            const double c240 = 2 * c36 * c123;
            const double c241 = c240 * c124;
            const double c242 = std::pow(c125, 2);
            const double c243 = c162 / c36 - c237 / c125 - ( c239 / c125 - c241 / c242) ;
            const double c244 = std::pow(c126, 2);
            const double c245 = std::pow(c37, 2);
            const double c246 =  - c38 * c175;
            const double c247 = 2 * c39 * c89;
            const double c248 = c247 * c127;
            const double c249 = std::pow(c128, 2);
            const double c250 = c246 / c128 - c248 / c249;
            const double c251 = 2 * c40 * c129;
            const double c252 = c251 * c129;
            const double c253 = std::pow(c130, 2);
            const double c254 = c250 / c130 - c252 / c253;
            const double c255 = 2 * ( c185 + c42 * c166) ;
            const double c256 = c123 * c132;
            const double c257 = c43 * c238 + c256;
            const double c258 = c240 * c133;
            const double c259 = c255 / c36 - c256 / c125 - ( c257 / c125 - c258 / c242) ;
            const double c260 = std::pow(c134, 2);
            const double c261 = std::pow(c44, 2);
            const double c262 = 1.7099209341613653 * c45 * ( 0.01554535 * ( c243 / c37 - c244 / c245 + ( 0.1412084e2 * c254)  / c38 - ( -2.2946365 * ( c259 / c44 - c260 / c261 + ( 0.1282084e2 * c254)  / c38) )  / 15.8687885)  - c193) ;
            const double c263 = c111 * c135;
            const double c264 = c46 * c219 + c263;
            const double c265 = 2 * c27 * c111;
            const double c266 = c265 * c136;
            const double c267 = std::pow(c137, 2);
            const double c268 = c262 / c27 - c263 / c137 - ( c264 / c137 - c266 / c267) ;
            const double c269 = c49 * c268;
            const double c270 = c144 * c138;
            const double c271 = std::pow(c48, 2);
            const double c272 = 3 * c271 * c143;
            const double c273 = -1 / c116;
            const double c274 = 1 / c116;
            const double c275 = c227 * c28;
            const double c276 = c275 / c229;
            const double c277 = c273 - ( c274 - c276) ;
            const double c278 = 4 * ( c143 * c272 + c140 * c277) ;
            const double c279 = c138 * c144 + c269 + c270 + c47 * c278;
            const double c280 = c193 + ( c122 * c145 + c50 * c236 + c145 * c122 + c35 * c279)  / c51;
            const double c281 = c111 * c149 + c220;
            const double c282 = c32 * c223 * c147;
            const double c283 =  - ( c226 + c230) ;
            const double c284 = c225 - c283;
            const double c285 = c32 * c232 * c148;
            const double c286 =  - c284;
            const double c287 = c118 * c282 + c114 * c284 + c120 * c285 + c119 * c286;
            const double c288 = c281 + c221 + c27 * c287;
            const double c289 = c138 * c152 + c269;
            const double c290 = 3 * c271 * c151;
            const double c291 =  - ( c274 + c276) ;
            const double c292 = c273 - c291;
            const double c293 = 4 * ( c143 * c290 + c140 * c292) ;
            const double c294 = c289 + c270 + c47 * c293;
            const double c295 = c193 + ( c122 * c153 + c50 * c288 + c145 * c150 + c35 * c294)  / c51;
            const double c296 =  - ( c225 + c283) ;
            const double c297 =  - c296;
            const double c298 = c147 * c282 + c114 * c296 + c148 * c285 + c119 * c297;
            const double c299 = c281 + c149 * c111 + c27 * c298;
            const double c300 =  - ( c273 + c291) ;
            const double c301 = 4 * ( c151 * c290 + c140 * c300) ;
            const double c302 = c289 + c152 * c138 + c47 * c301;
            const double c303 = c193 + ( c150 * c153 + c50 * c299 + c153 * c150 + c35 * c302)  / c51;
            if (rhoa >= eps)
                result.d2e_drara = c146 + c146 + c1 * c280;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c154 + c146 + c1 * c295;
            if (rhob >= eps)
                result.d2e_drbrb = c154 + c154 + c1 * c303;


            if (n < 3)
                return result;

            // Third derivatives

            const double c304 = c157 * c161 + c82 * c4 * ( c82 * c77 * c155 * std::pow(c3, c155 - 1) * c82 + c156 * c161)  + c161 * c157 + c78 * ( (  - c80 * 2 * std::pow(c79, 2))  / c160 - ( 2 * c81 * c158 * c159)  / std::pow(c160, 2)) ;
            const double c305 = c85 * c162;
            const double c306 = c83 * c167 + c305;
            const double c307 = c89 * c162;
            const double c308 = c304 / c10 - c307 / c165 - ( ( c83 * c175 + c307)  / c165 - ( 2 * c10 * c89 * c164)  / std::pow(c165, 2)) ;
            const double c309 = c304 + 3.72744 * c308;
            const double c310 = c169 * c168;
            const double c311 = 2 * ( std::pow(c85, 2) + c7 * c167) ;
            const double c312 = 2 * c87 * c169;
            const double c313 = std::pow(c171, 2);
            const double c314 = c88 * c172;
            const double c315 = 2 * c308;
            const double c316 = c177 * c176;
            const double c317 = std::pow(c89, 2);
            const double c318 = c181 * c180;
            const double c319 = ( (  - c9 * c315)  / c91 - c316 / c179 - ( ( c90 * 2 * ( c317 + c11 * c175)  + c316)  / c179 - ( 2 * c91 * c177 * c178)  / std::pow(c179, 2)) )  / c93 - c318 / c183 - ( ( c92 * 2 * ( std::pow(c92, 2) + c12 * c180)  + c318)  / c183 - ( 2 * c93 * c181 * c182)  / std::pow(c183, 2)) ;
            const double c320 = 2 * c84 * c166;
            const double c321 = c166 * c84;
            const double c322 = c85 * c186;
            const double c323 = c95 * c167 + c322;
            const double c324 = c169 * c188;
            const double c325 = c97 * c190;
            const double c326 = 0.0310907 * ( ( c304 / c7 - c305 / c87 - ( c306 / c87 - ( c169 * c163)  / c171)  - ( ( c167 * c83 + c5 * c309 + c306)  / c87 - c310 / c171 - ( ( c86 * c311 + c310)  / c171 - ( c312 * c170)  / c313) ) )  / c8 - c314 / c174 - ( ( 2 * c314)  / c174 - ( 2 * c8 * c88 * c173)  / std::pow(c174, 2))  + ( 7.45488 * c319)  / c9 - ( -0.3913066512 * ( ( ( 2 * ( c320 + c321 + c14 * c308) )  / c7 - c322 / c87 - ( c323 / c87 - ( c169 * c187)  / c171)  - ( ( c167 * c95 + c15 * c309 + c323)  / c87 - c324 / c171 - ( ( c96 * c311 + c324)  / c171 - ( c312 * c189)  / c313) ) )  / c16 - c325 / c192 - ( ( 2 * c325)  / c192 - ( 2 * c16 * c97 * c191)  / std::pow(c192, 2))  + ( 7.03496 * c319)  / c9) )  / 12.5549141492) ;
            const double c327 = c145 * c236;
            const double c328 = c122 * c279;
            const double c329 = c121 * c219;
            const double c330 = c111 * c235;
            const double c331 = c100 * c194;
            const double c332 = c99 * c196 + c331;
            const double c333 = c304 + 1.13107 * c308;
            const double c334 = c198 * c197;
            const double c335 = 2 * ( std::pow(c100, 2) + c20 * c196) ;
            const double c336 = 2 * c102 * c198;
            const double c337 = std::pow(c200, 2);
            const double c338 = c103 * c201;
            const double c339 = c205 * c204;
            const double c340 = c209 * c208;
            const double c341 = ( (  - c22 * c315)  / c105 - c339 / c207 - ( ( c104 * 2 * ( c317 + c23 * c175)  + c339)  / c207 - ( 2 * c105 * c205 * c206)  / std::pow(c207, 2)) )  / c107 - c340 / c211 - ( ( c106 * 2 * ( std::pow(c106, 2) + c24 * c208)  + c340)  / c211 - ( 2 * c107 * c209 * c210)  / std::pow(c211, 2)) ;
            const double c342 = c100 * c162;
            const double c343 = c83 * c196 + c342;
            const double c344 = c198 * c214;
            const double c345 = c110 * c216;
            const double c346 = ( -0.005382083488 * ( ( ( 2 * ( c320 + c321 + c18 * c308) )  / c20 - c331 / c102 - ( c332 / c102 - ( c198 * c195)  / c200)  - ( ( c196 * c99 + c19 * c333 + c332)  / c102 - c334 / c200 - ( ( c101 * c335 + c334)  / c200 - ( c336 * c199)  / c337) ) )  / c21 - c338 / c203 - ( ( 2 * c338)  / c203 - ( 2 * c21 * c103 * c202)  / std::pow(c203, 2))  + ( 2.2431064 * c341)  / c22) )  / 12.99914055888256 - ( ( c304 / c20 - c342 / c102 - ( c343 / c102 - ( c198 * c213)  / c200)  - ( ( c196 * c83 + c5 * c333 + c343)  / c102 - c344 / c200 - ( ( c109 * c335 + c344)  / c200 - ( c336 * c215)  / c337) ) )  / c26 - c345 / c218 - ( ( 2 * c345)  / c218 - ( 2 * c26 * c110 * c217)  / std::pow(c218, 2))  + ( 2.26214 * c341)  / c22) ;
            const double c347 = c34 * c346;
            const double c348 = c235 * c111;
            const double c349 = c222 - 1;
            const double c350 = c222 * std::pow(c31, c349);
            const double c351 = 0.9999999999999999 * c227;
            const double c352 = c351 / c229;
            const double c353 = ( -0.9999999999999999 * c227)  / c229;
            const double c354 = 2 * c29;
            const double c355 = 2 * c116 * c227;
            const double c356 = std::pow(c229, 2);
            const double c357 = ( c355 * c228)  / c356;
            const double c358 = c352 - ( c353 - ( ( c354 + c351)  / c229 - c357) ) ;
            const double c359 = c222 * std::pow(c33, c349);
            const double c360 = c144 * c268;
            const double c361 = c138 * c278;
            const double c362 = c123 * c162;
            const double c363 = c83 * c238 + c362;
            const double c364 = c304 + 7.06042 * c308;
            const double c365 = c240 * c239;
            const double c366 = 2 * ( std::pow(c123, 2) + c36 * c238) ;
            const double c367 = 2 * c125 * c240;
            const double c368 = std::pow(c242, 2);
            const double c369 = c126 * c243;
            const double c370 = c247 * c246;
            const double c371 = c251 * c250;
            const double c372 = ( (  - c38 * c315)  / c128 - c370 / c249 - ( ( c127 * 2 * ( c317 + c39 * c175)  + c370)  / c249 - ( 2 * c128 * c247 * c248)  / std::pow(c249, 2)) )  / c130 - c371 / c253 - ( ( c129 * 2 * ( std::pow(c129, 2) + c40 * c250)  + c371)  / c253 - ( 2 * c130 * c251 * c252)  / std::pow(c253, 2)) ;
            const double c373 = c123 * c255;
            const double c374 = c132 * c238 + c373;
            const double c375 = c240 * c257;
            const double c376 = c134 * c259;
            const double c377 = c111 * c262;
            const double c378 = c135 * c219 + c377;
            const double c379 = c265 * c264;
            const double c380 = c49 * ( ( 1.7099209341613653 * c45 * ( 0.01554535 * ( ( c304 / c36 - c362 / c125 - ( c363 / c125 - ( c240 * c237)  / c242)  - ( ( c238 * c83 + c5 * c364 + c363)  / c125 - c365 / c242 - ( ( c124 * c366 + c365)  / c242 - ( c367 * c241)  / c368) ) )  / c37 - c369 / c245 - ( ( 2 * c369)  / c245 - ( 2 * c37 * c126 * c244)  / std::pow(c245, 2))  + ( 0.1412084e2 * c372)  / c38 - ( -2.2946365 * ( ( ( 2 * ( c320 + c321 + c42 * c308) )  / c36 - c373 / c125 - ( c374 / c125 - ( c240 * c256)  / c242)  - ( ( c238 * c132 + c43 * c364 + c374)  / c125 - c375 / c242 - ( ( c133 * c366 + c375)  / c242 - ( c367 * c258)  / c368) ) )  / c44 - c376 / c261 - ( ( 2 * c376)  / c261 - ( 2 * c44 * c134 * c260)  / std::pow(c261, 2))  + ( 0.1282084e2 * c372)  / c38) )  / 15.8687885)  - c326) )  / c27 - c377 / c137 - ( c378 / c137 - ( c265 * c263)  / c267)  - ( ( c219 * c135 + c46 * c346 + c378)  / c137 - c379 / c267 - ( ( c136 * 2 * ( std::pow(c111, 2) + c27 * c219)  + c379)  / c267 - ( 2 * c137 * c265 * c266)  / std::pow(c267, 2)) ) ) ;
            const double c381 = c278 * c138;
            const double c382 = c227 / c229;
            const double c383 = (  - c227)  / c229;
            const double c384 = 2 * c28;
            const double c385 = ( c355 * c275)  / c356;
            const double c386 = c145 * c288;
            const double c387 = c122 * c294;
            const double c388 = c111 * c287;
            const double c389 = c219 * c149 + c347;
            const double c390 = c388 + c329;
            const double c391 = c113 * c350 * c147;
            const double c392 = ( c354 - c351)  / c229 - c357;
            const double c393 = c352 - ( c353 - c392) ;
            const double c394 = c113 * c359 * c148;
            const double c395 = c138 * c293;
            const double c396 = c268 * c152 + c380;
            const double c397 = c395 + c360;
            const double c398 = 2 * c48 * c151;
            const double c399 = ( c384 - c227)  / c229 - c385;
            const double c400 = c149 * c219;
            const double c401 = c111 * c298;
            const double c402 = c400 + c401 + c389;
            const double c403 = c32 * ( c147 * c391 + c223 * c296) ;
            const double c404 =  - ( c353 + c392) ;
            const double c405 = c352 - c404;
            const double c406 = c32 * ( c148 * c394 + c232 * c297) ;
            const double c407 = c152 * c268;
            const double c408 = c138 * c301;
            const double c409 = c407 + c408 + c396;
            const double c410 = 3 * ( c151 * c398 + c271 * c300) ;
            const double c411 =  - ( c383 + c399) ;
            const double c412 = c153 * c299;
            const double c413 = c150 * c302;
            const double c414 =  - ( c352 + c404) ;
            if (rhoa >= eps)
                result.d3e_drarara = c280 + c280 + c280 + c1 * ( c326 + ( c327 + c328 + c236 * c145 + c50 * ( c329 + c330 + c219 * c121 + c347 + c330 + c329 + c348 + c27 * ( c224 * c231 + c118 * c32 * ( c118 * c113 * c350 * c118 + c223 * c231)  + c231 * c224 + c114 * c358 + c233 * c234 + c120 * c32 * ( c120 * c113 * c359 * c120 + c232 * c234)  + c234 * c233 + c119 * (  - c358) ) )  + c328 + c327 + c279 * c122 + c35 * ( c360 + c361 + c268 * c144 + c380 + c361 + c360 + c381 + c47 * 4 * ( c272 * c277 + c143 * 3 * ( c143 * 2 * c48 * c143 + c271 * c277)  + c277 * c272 + c140 * ( c382 - ( c383 - ( ( c384 + c227)  / c229 - c385) ) ) ) ) )  / c51) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c295 + c295 + c280 + c1 * ( c326 + ( c386 + c387 + c236 * c153 + c50 * ( c329 + c388 + c389 + c390 + c348 + c27 * ( c224 * c284 + c118 * c32 * ( c118 * c391 + c223 * c284)  + c231 * c282 + c114 * c393 + c233 * c286 + c120 * c32 * ( c120 * c394 + c232 * c286)  + c234 * c285 + c119 * (  - c393) ) )  + c387 + c386 + c279 * c150 + c35 * ( c360 + c395 + c396 + c397 + c381 + c47 * 4 * ( c272 * c292 + c143 * 3 * ( c143 * c398 + c271 * c292)  + c277 * c290 + c140 * ( c382 - ( c383 - c399) ) ) ) )  / c51) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c303 + c295 + c295 + c1 * ( c326 + ( c153 * c288 + c122 * c302 + c288 * c153 + c50 * ( c402 + c390 + c287 * c111 + c27 * ( c282 * c284 + c118 * c403 + c284 * c282 + c114 * c405 + c285 * c286 + c120 * c406 + c286 * c285 + c119 * (  - c405) ) )  + c150 * c294 + c145 * c299 + c294 * c150 + c35 * ( c409 + c397 + c293 * c138 + c47 * 4 * ( c290 * c292 + c143 * c410 + c292 * c290 + c140 * ( c382 - c411) ) ) )  / c51) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c303 + c303 + c303 + c1 * ( c326 + ( c412 + c413 + c299 * c153 + c50 * ( c402 + c401 + c400 + c298 * c111 + c27 * ( c282 * c296 + c147 * c403 + c296 * c282 + c114 * c414 + c285 * c297 + c148 * c406 + c297 * c285 + c119 * (  - c414) ) )  + c413 + c412 + c302 * c150 + c35 * ( c409 + c408 + c407 + c301 * c138 + c47 * 4 * ( c290 * c300 + c151 * c410 + c300 * c290 + c140 * (  - ( c382 + c411) ) ) ) )  / c51) ;


            return result;
        }
    }
}
/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated, do not modify
namespace niedoida {
    namespace xc {
        XCFunctionalData vwn_rpa_c_functional(
            double rhoa, double rhob,
            unsigned n)
        {
            const double eps = std::numeric_limits<double>::epsilon();
            const double Pi = 3.1415926535897932384626433832795028842;

            XCFunctionalData result;

            if (rhoa + rhob < 2 * eps)
                return result;

            // The derivatives share their subexpressions, so the variables
            // of each order serve the higher orders too.  They are computed
            // whatever the guards on the derivatives: those keep only the
            // derivatives with respect to a density below eps zero, and the
            // variables only they need may come out infinite or NaN, unused.

            // Value of the functional itself, and its limits where one of
            // the densities is below eps

            const double c1 = rhoa + rhob;
            const double c2 = 4. * Pi * c1;
            const double c3 = 3. / c2;
            const double c4 = 1. / 3.;
            const double c5 = std::pow(c3, c4);
            const double c6 = std::sqrt(c5);
            const double c7 = c5 + 13.0720 * c6 + 42.7198;
            const double c8 = c5 / c7;
            const double c9 = std::sqrt(0.00002016e2);
            const double c10 = 2 * c6;
            const double c11 = c10 + 13.0720;
            const double c12 = c9 / c11;
            const double c13 = std::atan(c12);
            const double c14 = c6 + 0.409286;
            const double c15 = std::pow(c14, 2);
            const double c16 = c15 / c7;
            const double c17 = 0.03109070000 * ( std::log(c8) + ( 0.26144e2 * c13)  / c9 - ( -0.5350186592e1 * ( std::log(c16) + ( 0.24506856e2 * c13)  / c9) )  / 37.537128437796) ;
            const double c18 = c6 + 0.228344;
            const double c19 = std::pow(c18, 2);
            const double c20 = c5 + 1.06835 * c6 + 11.4813;
            const double c21 = c19 / c20;
            const double c22 = std::sqrt(0.447838282775e2);
            const double c23 = c10 + 1.06835;
            const double c24 = c22 / c23;
            const double c25 = std::atan(c24);
            const double c26 = c5 / c20;
            const double c27 = ( -0.2439513124 * ( std::log(c21) + ( 1.223324 * c25)  / c22) )  / 11.289489669936 - ( std::log(c26) + ( 2.1367 * c25)  / c22) ;
            const double c28 = rhoa - rhob;
            const double c29 = 0.9999999999999999 * c28;
            const double c30 = c29 / c1;
            const double c31 = c30 + 1.;
            const double c32 = 4. / 3.;
            const double c33 = 1. - c30;
            const double c34 = std::pow(c31, c32) + std::pow(c33, c32) - 2.;
            const double c35 = c27 * c34;
            const double c36 = c5 + 20.1231 * c6 + 101.578;
            const double c37 = c5 / c36;
            const double c38 = std::sqrt(0.0137284639e2);
            const double c39 = c10 + 20.1231;
            const double c40 = c38 / c39;
            const double c41 = std::atan(c40);
            const double c42 = c6 + 0.743294;
            const double c43 = std::pow(c42, 2);
            const double c44 = c43 / c36;
            const double c45 = 6. * std::pow(Pi, 2);
            const double c46 = 1.7099209341613653 * ( 0.01554535000 * ( std::log(c37) + ( 0.402462e2 * c41)  / c38 - ( -0.149573794914e2 * ( std::log(c44) + ( 0.37273024e2 * c41)  / c38) )  / 0.87173106479036e2)  - c17)  * c45;
            const double c47 = c46 / c27 - 1;
            const double c48 = c28 / c1;
            const double c49 = std::pow(c48, 4);
            const double c50 = c47 * c49 + 1;
            const double c51 = 3.4198418683227306 * ( std::pow(2., c4) - 1.)  * c45;
            const double c52 = c17 + ( c35 * c50)  / c51;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c52;
            if (rhoa < eps) {
                const double c53 = std::pow(3. / ( 4. * Pi * rhob) , c4);
                const double c54 = std::sqrt(c53);
                const double c55 = c53 + 13.0720 * c54 + 42.7198;
                const double c56 = 2 * c54;
                const double c57 = std::atan(c9 / ( c56 + 13.0720) );
                const double c58 = 0.03109070000 * ( std::log(c53 / c55) + ( 0.26144e2 * c57)  / c9 - ( -0.5350186592e1 * ( std::log(std::pow(c54 + 0.409286, 2) / c55) + ( 0.24506856e2 * c57)  / c9) )  / 37.537128437796) ;
                const double c59 = c53 + 1.06835 * c54 + 11.4813;
                const double c60 = std::atan(c22 / ( c56 + 1.06835) );
                const double c61 = ( -0.2439513124 * ( std::log(std::pow(c54 + 0.228344, 2) / c59) + ( 1.223324 * c60)  / c22) )  / 11.289489669936 - ( std::log(c53 / c59) + ( 2.1367 * c60)  / c22) ;
                const double c62 = ( -0.9999999999999999 * rhob)  / rhob;
                const double c63 = c53 + 20.1231 * c54 + 101.578;
                const double c64 = std::atan(c38 / ( c56 + 20.1231) );
                result.e = rhob * ( c58 + ( c61 * ( std::pow(c62 + 1., c32) + std::pow(1. - c62, c32) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( std::log(c53 / c63) + ( 0.402462e2 * c64)  / c38 - ( -0.149573794914e2 * ( std::log(std::pow(c54 + 0.743294, 2) / c63) + ( 0.37273024e2 * c64)  / c38) )  / 0.87173106479036e2)  - c58)  * c45)  / c61 - 1)  * std::pow((  - rhob)  / rhob, 4) + 1) )  / c51) ;
            }
            if (rhob < eps) {
                const double c65 = std::pow(3. / ( 4. * Pi * rhoa) , c4);
                const double c66 = std::sqrt(c65);
                const double c67 = c65 + 13.0720 * c66 + 42.7198;
                const double c68 = 2 * c66;
                const double c69 = std::atan(c9 / ( c68 + 13.0720) );
                const double c70 = 0.03109070000 * ( std::log(c65 / c67) + ( 0.26144e2 * c69)  / c9 - ( -0.5350186592e1 * ( std::log(std::pow(c66 + 0.409286, 2) / c67) + ( 0.24506856e2 * c69)  / c9) )  / 37.537128437796) ;
                const double c71 = c65 + 1.06835 * c66 + 11.4813;
                const double c72 = std::atan(c22 / ( c68 + 1.06835) );
                const double c73 = ( -0.2439513124 * ( std::log(std::pow(c66 + 0.228344, 2) / c71) + ( 1.223324 * c72)  / c22) )  / 11.289489669936 - ( std::log(c65 / c71) + ( 2.1367 * c72)  / c22) ;
                const double c74 = ( 0.9999999999999999 * rhoa)  / rhoa;
                const double c75 = c65 + 20.1231 * c66 + 101.578;
                const double c76 = std::atan(c38 / ( c68 + 20.1231) );
                result.e = rhoa * ( c70 + ( c73 * ( std::pow(c74 + 1., c32) + std::pow(1. - c74, c32) - 2.)  * 1.7099209341613653 * ( 0.01554535000 * ( std::log(c65 / c75) + ( 0.402462e2 * c76)  / c38 - ( -0.149573794914e2 * ( std::log(std::pow(c66 + 0.743294, 2) / c75) + ( 0.37273024e2 * c76)  / c38) )  / 0.87173106479036e2)  - c70)  * c45)  / ( c73 * c51) ) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c77 = c4 - 1;
            const double c78 = c4 * std::pow(c3, c77);
            const double c79 = 4. * Pi;
            const double c80 = -3. * c79;
            const double c81 = std::pow(c2, 2);
            const double c82 = c80 / c81;
            const double c83 = c78 * c82;
            const double c84 = c83 / c10;
            const double c85 = c83 + 0.13072e2 * c84;
            const double c86 = c85 * c5;
            const double c87 = std::pow(c7, 2);
            const double c88 = c83 / c7 - c86 / c87;
            const double c89 = 2 * c84;
            const double c90 =  - c89 * c9;
            const double c91 = std::pow(c11, 2);
            const double c92 = c90 / c91;
            const double c93 = std::pow(c12, 2) + 1;
            const double c94 = c92 / c93;
            const double c95 = 2 * c14 * c84;
            const double c96 = c85 * c15;
            const double c97 = c95 / c7 - c96 / c87;
            const double c98 = 0.0310907 * ( c88 / c8 + ( 0.26144e2 * c94)  / c9 - ( -5.350186592 * ( c97 / c16 + ( 0.24506856e2 * c94)  / c9) )  / 37.537128437796) ;
            const double c99 = 2 * c18 * c84;
            const double c100 = c83 + 1.06835 * c84;
            const double c101 = c100 * c19;
            const double c102 = std::pow(c20, 2);
            const double c103 = c99 / c20 - c101 / c102;
            const double c104 =  - c89 * c22;
            const double c105 = std::pow(c23, 2);
            const double c106 = c104 / c105;
            const double c107 = std::pow(c24, 2) + 1;
            const double c108 = c106 / c107;
            const double c109 = c100 * c5;
            const double c110 = c83 / c20 - c109 / c102;
            const double c111 = ( -0.2439513124 * ( c103 / c21 + ( 1.223324 * c108)  / c22) )  / 11.289489669936 - ( c110 / c26 + ( 2.1367 * c108)  / c22) ;
            const double c112 = c34 * c111;
            const double c113 = c32 - 1;
            const double c114 = c32 * std::pow(c31, c113);
            const double c115 = 0.9999999999999999 / c1;
            const double c116 = std::pow(c1, 2);
            const double c117 = c29 / c116;
            const double c118 = c115 - c117;
            const double c119 = c32 * std::pow(c33, c113);
            const double c120 =  - c118;
            const double c121 = c114 * c118 + c119 * c120;
            const double c122 = c112 + c27 * c121;
            const double c123 = c83 + 0.201231e2 * c84;
            const double c124 = c123 * c5;
            const double c125 = std::pow(c36, 2);
            const double c126 = c83 / c36 - c124 / c125;
            const double c127 =  - c89 * c38;
            const double c128 = std::pow(c39, 2);
            const double c129 = c127 / c128;
            const double c130 = std::pow(c40, 2) + 1;
            const double c131 = c129 / c130;
            const double c132 = 2 * c42 * c84;
            const double c133 = c123 * c43;
            const double c134 = c132 / c36 - c133 / c125;
            const double c135 = 1.7099209341613653 * c45 * ( 0.01554535 * ( c126 / c37 + ( 0.402462e2 * c131)  / c38 - ( -0.149573794914e2 * ( c134 / c44 + ( 0.37273024e2 * c131)  / c38) )  / 0.87173106479036e2)  - c98) ;
            const double c136 = c111 * c46;
            const double c137 = std::pow(c27, 2);
            const double c138 = c135 / c27 - c136 / c137;
            const double c139 = c49 * c138;
            const double c140 = std::pow(c48, 3);
            const double c141 = 1 / c1;
            const double c142 = c28 / c116;
            const double c143 = c141 - c142;
            const double c144 = 4 * c140 * c143;
            const double c145 = c139 + c47 * c144;
            const double c146 = c98 + ( c50 * c122 + c35 * c145)  / c51;
            const double c147 =  - ( c115 + c117) ;
            const double c148 =  - c147;
            const double c149 = c114 * c147 + c119 * c148;
            const double c150 = c112 + c27 * c149;
            const double c151 =  - ( c141 + c142) ;
            const double c152 = 4 * c140 * c151;
            const double c153 = c139 + c47 * c152;
            const double c154 = c98 + ( c50 * c150 + c35 * c153)  / c51;
            if (rhoa >= eps)
                result.de_dra = c52 + c1 * c146;
            if (rhob >= eps)
                result.de_drb = c52 + c1 * c154;


            if (n < 2)
                return result;

            // Second derivatives

            const double c155 = c77 - 1;
            const double c156 = c77 * std::pow(c3, c155);
            const double c157 = c4 * c156 * c82;
            const double c158 = 2 * c2 * c79;
            const double c159 =  - c158 * c80;
            const double c160 = std::pow(c81, 2);
            const double c161 = c159 / c160;
            const double c162 = c82 * c157 + c78 * c161;
            const double c163 = c85 * c83;
            const double c164 = c89 * c83;
            const double c165 = std::pow(c10, 2);
            const double c166 = c162 / c10 - c164 / c165;
            const double c167 = c162 + 0.13072e2 * c166;
            const double c168 = c5 * c167 + c163;
            const double c169 = 2 * c7 * c85;
            const double c170 = c169 * c86;
            const double c171 = std::pow(c87, 2);
            const double c172 = c162 / c7 - c163 / c87 - ( c168 / c87 - c170 / c171) ;
            const double c173 = std::pow(c88, 2);
            const double c174 = std::pow(c8, 2);
            const double c175 = 2 * c166;
            const double c176 =  - c9 * c175;
            const double c177 = 2 * c11 * c89;
            const double c178 = c177 * c90;
            const double c179 = std::pow(c91, 2);
            const double c180 = c176 / c91 - c178 / c179;
            const double c181 = 2 * c12 * c92;
            const double c182 = c181 * c92;
            const double c183 = std::pow(c93, 2);
            const double c184 = c180 / c93 - c182 / c183;
            const double c185 = std::pow(c84, 2);
            const double c186 = 2 * ( c185 + c14 * c166) ;
            const double c187 = c85 * c95;
            const double c188 = c15 * c167 + c187;
            const double c189 = c169 * c96;
            const double c190 = c186 / c7 - c187 / c87 - ( c188 / c87 - c189 / c171) ;
            const double c191 = std::pow(c97, 2);
            const double c192 = std::pow(c16, 2);
            const double c193 = 0.0310907 * ( c172 / c8 - c173 / c174 + ( 0.26144e2 * c184)  / c9 - ( -5.350186592 * ( c190 / c16 - c191 / c192 + ( 0.24506856e2 * c184)  / c9) )  / 37.537128437796) ;
            const double c194 = 2 * ( c185 + c18 * c166) ;
            const double c195 = c100 * c99;
            const double c196 = c162 + 1.06835 * c166;
            const double c197 = c19 * c196 + c195;
            const double c198 = 2 * c20 * c100;
            const double c199 = c198 * c101;
            const double c200 = std::pow(c102, 2);
            const double c201 = c194 / c20 - c195 / c102 - ( c197 / c102 - c199 / c200) ;
            const double c202 = std::pow(c103, 2);
            const double c203 = std::pow(c21, 2);
            const double c204 =  - c22 * c175;
            const double c205 = 2 * c23 * c89;
            const double c206 = c205 * c104;
            const double c207 = std::pow(c105, 2);
            const double c208 = c204 / c105 - c206 / c207;
            const double c209 = 2 * c24 * c106;
            const double c210 = c209 * c106;
            const double c211 = std::pow(c107, 2);
            const double c212 = c208 / c107 - c210 / c211;
            const double c213 = c100 * c83;
            const double c214 = c5 * c196 + c213;
            const double c215 = c198 * c109;
            const double c216 = c162 / c20 - c213 / c102 - ( c214 / c102 - c215 / c200) ;
            const double c217 = std::pow(c110, 2);
            const double c218 = std::pow(c26, 2);
            const double c219 = ( -0.2439513124 * ( c201 / c21 - c202 / c203 + ( 1.223324 * c212)  / c22) )  / 11.289489669936 - ( c216 / c26 - c217 / c218 + ( 2.1367 * c212)  / c22) ;
            const double c220 = c34 * c219;
            const double c221 = c121 * c111;
            const double c222 = c113 - 1;
            const double c223 = c113 * std::pow(c31, c222);
            const double c224 = c32 * c223 * c118;
            const double c225 = -0.9999999999999999 / c116;
            const double c226 = 0.9999999999999999 / c116;
            const double c227 = 2 * c1;
            const double c228 = c227 * c29;
            const double c229 = std::pow(c116, 2);
            const double c230 = c228 / c229;
            const double c231 = c225 - ( c226 - c230) ;
            const double c232 = c113 * std::pow(c33, c222);
            const double c233 = c32 * c232 * c120;
            const double c234 =  - c231;
            const double c235 = c118 * c224 + c114 * c231 + c120 * c233 + c119 * c234;
            const double c236 = c111 * c121 + c220 + c221 + c27 * c235;
            const double c237 = c123 * c83;
            const double c238 = c162 + 0.201231e2 * c166;
            const double c239 = c5 * c238 + c237;
            const double c240 = 2 * c36 * c123;
            const double c241 = c240 * c124;
            const double c242 = std::pow(c125, 2);
            const double c243 = c162 / c36 - c237 / c125 - ( c239 / c125 - c241 / c242) ;
            const double c244 = std::pow(c126, 2);
            const double c245 = std::pow(c37, 2);
            const double c246 =  - c38 * c175;
            const double c247 = 2 * c39 * c89;
            const double c248 = c247 * c127;
            const double c249 = std::pow(c128, 2);
            const double c250 = c246 / c128 - c248 / c249;
            const double c251 = 2 * c40 * c129;
            const double c252 = c251 * c129;
            const double c253 = std::pow(c130, 2);
            const double c254 = c250 / c130 - c252 / c253;
            const double c255 = 2 * ( c185 + c42 * c166) ;
            const double c256 = c123 * c132;
            const double c257 = c43 * c238 + c256;
            const double c258 = c240 * c133;
            const double c259 = c255 / c36 - c256 / c125 - ( c257 / c125 - c258 / c242) ;
            const double c260 = std::pow(c134, 2);
            const double c261 = std::pow(c44, 2);
            const double c262 = 1.7099209341613653 * c45 * ( 0.01554535 * ( c243 / c37 - c244 / c245 + ( 0.402462e2 * c254)  / c38 - ( -0.149573794914e2 * ( c259 / c44 - c260 / c261 + ( 0.37273024e2 * c254)  / c38) )  / 0.87173106479036e2)  - c193) ;
            const double c263 = c111 * c135;
            const double c264 = c46 * c219 + c263;
            const double c265 = 2 * c27 * c111;
            const double c266 = c265 * c136;
            const double c267 = std::pow(c137, 2);
            const double c268 = c262 / c27 - c263 / c137 - ( c264 / c137 - c266 / c267) ;
            const double c269 = c49 * c268;
            const double c270 = c144 * c138;
            const double c271 = std::pow(c48, 2);
            const double c272 = 3 * c271 * c143;
            const double c273 = -1 / c116;
            const double c274 = 1 / c116;
            const double c275 = c227 * c28;
            const double c276 = c275 / c229;
            const double c277 = c273 - ( c274 - c276) ;
            const double c278 = 4 * ( c143 * c272 + c140 * c277) ;
            const double c279 = c138 * c144 + c269 + c270 + c47 * c278;
            const double c280 = c193 + ( c122 * c145 + c50 * c236 + c145 * c122 + c35 * c279)  / c51;
            const double c281 = c111 * c149 + c220;
            const double c282 = c32 * c223 * c147;
            const double c283 =  - ( c226 + c230) ;
            const double c284 = c225 - c283;
            const double c285 = c32 * c232 * c148;
            const double c286 =  - c284;
            const double c287 = c118 * c282 + c114 * c284 + c120 * c285 + c119 * c286;
            const double c288 = c281 + c221 + c27 * c287;
            const double c289 = c138 * c152 + c269;
            const double c290 = 3 * c271 * c151;
            const double c291 =  - ( c274 + c276) ;
            const double c292 = c273 - c291;
            const double c293 = 4 * ( c143 * c290 + c140 * c292) ;
            const double c294 = c289 + c270 + c47 * c293;
            const double c295 = c193 + ( c122 * c153 + c50 * c288 + c145 * c150 + c35 * c294)  / c51;
            const double c296 =  - ( c225 + c283) ;
            const double c297 =  - c296;
            const double c298 = c147 * c282 + c114 * c296 + c148 * c285 + c119 * c297;
            const double c299 = c281 + c149 * c111 + c27 * c298;
            const double c300 =  - ( c273 + c291) ;
            const double c301 = 4 * ( c151 * c290 + c140 * c300) ;
            const double c302 = c289 + c152 * c138 + c47 * c301;
            const double c303 = c193 + ( c150 * c153 + c50 * c299 + c153 * c150 + c35 * c302)  / c51;
            if (rhoa >= eps)
                result.d2e_drara = c146 + c146 + c1 * c280;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c154 + c146 + c1 * c295;
            if (rhob >= eps)
                result.d2e_drbrb = c154 + c154 + c1 * c303;


            if (n < 3)
                return result;

            // Third derivatives

            const double c304 = c157 * c161 + c82 * c4 * ( c82 * c77 * c155 * std::pow(c3, c155 - 1) * c82 + c156 * c161)  + c161 * c157 + c78 * ( (  - c80 * 2 * std::pow(c79, 2))  / c160 - ( 2 * c81 * c158 * c159)  / std::pow(c160, 2)) ;
            const double c305 = c85 * c162;
            const double c306 = c83 * c167 + c305;
            const double c307 = c89 * c162;
            const double c308 = c304 / c10 - c307 / c165 - ( ( c83 * c175 + c307)  / c165 - ( 2 * c10 * c89 * c164)  / std::pow(c165, 2)) ;
            const double c309 = c304 + 0.13072e2 * c308;
            const double c310 = c169 * c168;
            const double c311 = 2 * ( std::pow(c85, 2) + c7 * c167) ;
            const double c312 = 2 * c87 * c169;
            const double c313 = std::pow(c171, 2);
            const double c314 = c88 * c172;
            const double c315 = 2 * c308;
            const double c316 = c177 * c176;
            const double c317 = std::pow(c89, 2);
            const double c318 = c181 * c180;
            const double c319 = ( (  - c9 * c315)  / c91 - c316 / c179 - ( ( c90 * 2 * ( c317 + c11 * c175)  + c316)  / c179 - ( 2 * c91 * c177 * c178)  / std::pow(c179, 2)) )  / c93 - c318 / c183 - ( ( c92 * 2 * ( std::pow(c92, 2) + c12 * c180)  + c318)  / c183 - ( 2 * c93 * c181 * c182)  / std::pow(c183, 2)) ;
            const double c320 = 2 * c84 * c166;
            const double c321 = c166 * c84;
            const double c322 = c85 * c186;
            const double c323 = c95 * c167 + c322;
            const double c324 = c169 * c188;
            const double c325 = c97 * c190;
            const double c326 = 0.0310907 * ( ( c304 / c7 - c305 / c87 - ( c306 / c87 - ( c169 * c163)  / c171)  - ( ( c167 * c83 + c5 * c309 + c306)  / c87 - c310 / c171 - ( ( c86 * c311 + c310)  / c171 - ( c312 * c170)  / c313) ) )  / c8 - c314 / c174 - ( ( 2 * c314)  / c174 - ( 2 * c8 * c88 * c173)  / std::pow(c174, 2))  + ( 0.26144e2 * c319)  / c9 - ( -5.350186592 * ( ( ( 2 * ( c320 + c321 + c14 * c308) )  / c7 - c322 / c87 - ( c323 / c87 - ( c169 * c187)  / c171)  - ( ( c167 * c95 + c15 * c309 + c323)  / c87 - c324 / c171 - ( ( c96 * c311 + c324)  / c171 - ( c312 * c189)  / c313) ) )  / c16 - c325 / c192 - ( ( 2 * c325)  / c192 - ( 2 * c16 * c97 * c191)  / std::pow(c192, 2))  + ( 0.24506856e2 * c319)  / c9) )  / 37.537128437796) ;
            const double c327 = c145 * c236;
            const double c328 = c122 * c279;
            const double c329 = c121 * c219;
            const double c330 = c111 * c235;
            const double c331 = c100 * c194;
            const double c332 = c99 * c196 + c331;
            const double c333 = c304 + 1.06835 * c308;
            const double c334 = c198 * c197;
            const double c335 = 2 * ( std::pow(c100, 2) + c20 * c196) ;
            const double c336 = 2 * c102 * c198;
            const double c337 = std::pow(c200, 2);
            const double c338 = c103 * c201;
            const double c339 = c205 * c204;
            const double c340 = c209 * c208;
            const double c341 = ( (  - c22 * c315)  / c105 - c339 / c207 - ( ( c104 * 2 * ( c317 + c23 * c175)  + c339)  / c207 - ( 2 * c105 * c205 * c206)  / std::pow(c207, 2)) )  / c107 - c340 / c211 - ( ( c106 * 2 * ( std::pow(c106, 2) + c24 * c208)  + c340)  / c211 - ( 2 * c107 * c209 * c210)  / std::pow(c211, 2)) ;
            const double c342 = c100 * c162;
            const double c343 = c83 * c196 + c342;
            const double c344 = c198 * c214;
            const double c345 = c110 * c216;
            const double c346 = ( -0.2439513124 * ( ( ( 2 * ( c320 + c321 + c18 * c308) )  / c20 - c331 / c102 - ( c332 / c102 - ( c198 * c195)  / c200)  - ( ( c196 * c99 + c19 * c333 + c332)  / c102 - c334 / c200 - ( ( c101 * c335 + c334)  / c200 - ( c336 * c199)  / c337) ) )  / c21 - c338 / c203 - ( ( 2 * c338)  / c203 - ( 2 * c21 * c103 * c202)  / std::pow(c203, 2))  + ( 1.223324 * c341)  / c22) )  / 11.289489669936 - ( ( c304 / c20 - c342 / c102 - ( c343 / c102 - ( c198 * c213)  / c200)  - ( ( c196 * c83 + c5 * c333 + c343)  / c102 - c344 / c200 - ( ( c109 * c335 + c344)  / c200 - ( c336 * c215)  / c337) ) )  / c26 - c345 / c218 - ( ( 2 * c345)  / c218 - ( 2 * c26 * c110 * c217)  / std::pow(c218, 2))  + ( 2.1367 * c341)  / c22) ;
            const double c347 = c34 * c346;
            const double c348 = c235 * c111;
            const double c349 = c222 - 1;
            const double c350 = c222 * std::pow(c31, c349);
            const double c351 = 0.9999999999999999 * c227;
            const double c352 = c351 / c229;
            const double c353 = ( -0.9999999999999999 * c227)  / c229;
            const double c354 = 2 * c29;
            const double c355 = 2 * c116 * c227;
            const double c356 = std::pow(c229, 2);
            const double c357 = ( c355 * c228)  / c356;
            const double c358 = c352 - ( c353 - ( ( c354 + c351)  / c229 - c357) ) ;
            const double c359 = c222 * std::pow(c33, c349);
            const double c360 = c144 * c268;
            const double c361 = c138 * c278;
            const double c362 = c123 * c162;
            const double c363 = c83 * c238 + c362;
            const double c364 = c304 + 0.201231e2 * c308;
            const double c365 = c240 * c239;
            const double c366 = 2 * ( std::pow(c123, 2) + c36 * c238) ;
            const double c367 = 2 * c125 * c240;
            const double c368 = std::pow(c242, 2);
            const double c369 = c126 * c243;
            const double c370 = c247 * c246;
            const double c371 = c251 * c250;
            const double c372 = ( (  - c38 * c315)  / c128 - c370 / c249 - ( ( c127 * 2 * ( c317 + c39 * c175)  + c370)  / c249 - ( 2 * c128 * c247 * c248)  / std::pow(c249, 2)) )  / c130 - c371 / c253 - ( ( c129 * 2 * ( std::pow(c129, 2) + c40 * c250)  + c371)  / c253 - ( 2 * c130 * c251 * c252)  / std::pow(c253, 2)) ;
            const double c373 = c123 * c255;
            const double c374 = c132 * c238 + c373;
            const double c375 = c240 * c257;
            const double c376 = c134 * c259;
            const double c377 = c111 * c262;
            const double c378 = c135 * c219 + c377;
            const double c379 = c265 * c264;
            const double c380 = c49 * ( ( 1.7099209341613653 * c45 * ( 0.01554535 * ( ( c304 / c36 - c362 / c125 - ( c363 / c125 - ( c240 * c237)  / c242)  - ( ( c238 * c83 + c5 * c364 + c363)  / c125 - c365 / c242 - ( ( c124 * c366 + c365)  / c242 - ( c367 * c241)  / c368) ) )  / c37 - c369 / c245 - ( ( 2 * c369)  / c245 - ( 2 * c37 * c126 * c244)  / std::pow(c245, 2))  + ( 0.402462e2 * c372)  / c38 - ( -0.149573794914e2 * ( ( ( 2 * ( c320 + c321 + c42 * c308) )  / c36 - c373 / c125 - ( c374 / c125 - ( c240 * c256)  / c242)  - ( ( c238 * c132 + c43 * c364 + c374)  / c125 - c375 / c242 - ( ( c133 * c366 + c375)  / c242 - ( c367 * c258)  / c368) ) )  / c44 - c376 / c261 - ( ( 2 * c376)  / c261 - ( 2 * c44 * c134 * c260)  / std::pow(c261, 2))  + ( 0.37273024e2 * c372)  / c38) )  / 0.87173106479036e2)  - c326) )  / c27 - c377 / c137 - ( c378 / c137 - ( c265 * c263)  / c267)  - ( ( c219 * c135 + c46 * c346 + c378)  / c137 - c379 / c267 - ( ( c136 * 2 * ( std::pow(c111, 2) + c27 * c219)  + c379)  / c267 - ( 2 * c137 * c265 * c266)  / std::pow(c267, 2)) ) ) ;
            const double c381 = c278 * c138;
            const double c382 = c227 / c229;
            const double c383 = (  - c227)  / c229;
            const double c384 = 2 * c28;
            const double c385 = ( c355 * c275)  / c356;
            const double c386 = c145 * c288;
            const double c387 = c122 * c294;
            const double c388 = c111 * c287;
            const double c389 = c219 * c149 + c347;
            const double c390 = c388 + c329;
            const double c391 = c113 * c350 * c147;
            const double c392 = ( c354 - c351)  / c229 - c357;
            const double c393 = c352 - ( c353 - c392) ;
            const double c394 = c113 * c359 * c148;
            const double c395 = c138 * c293;
            const double c396 = c268 * c152 + c380;
            const double c397 = c395 + c360;
            const double c398 = 2 * c48 * c151;
            const double c399 = ( c384 - c227)  / c229 - c385;
            const double c400 = c149 * c219;
            const double c401 = c111 * c298;
            const double c402 = c400 + c401 + c389;
            const double c403 = c32 * ( c147 * c391 + c223 * c296) ;
            const double c404 =  - ( c353 + c392) ;
            const double c405 = c352 - c404;
            const double c406 = c32 * ( c148 * c394 + c232 * c297) ;
            const double c407 = c152 * c268;
            const double c408 = c138 * c301;
            const double c409 = c407 + c408 + c396;
            const double c410 = 3 * ( c151 * c398 + c271 * c300) ;
            const double c411 =  - ( c383 + c399) ;
            const double c412 = c153 * c299;
            const double c413 = c150 * c302;
            const double c414 =  - ( c352 + c404) ;
            if (rhoa >= eps)
                result.d3e_drarara = c280 + c280 + c280 + c1 * ( c326 + ( c327 + c328 + c236 * c145 + c50 * ( c329 + c330 + c219 * c121 + c347 + c330 + c329 + c348 + c27 * ( c224 * c231 + c118 * c32 * ( c118 * c113 * c350 * c118 + c223 * c231)  + c231 * c224 + c114 * c358 + c233 * c234 + c120 * c32 * ( c120 * c113 * c359 * c120 + c232 * c234)  + c234 * c233 + c119 * (  - c358) ) )  + c328 + c327 + c279 * c122 + c35 * ( c360 + c361 + c268 * c144 + c380 + c361 + c360 + c381 + c47 * 4 * ( c272 * c277 + c143 * 3 * ( c143 * 2 * c48 * c143 + c271 * c277)  + c277 * c272 + c140 * ( c382 - ( c383 - ( ( c384 + c227)  / c229 - c385) ) ) ) ) )  / c51) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c295 + c295 + c280 + c1 * ( c326 + ( c386 + c387 + c236 * c153 + c50 * ( c329 + c388 + c389 + c390 + c348 + c27 * ( c224 * c284 + c118 * c32 * ( c118 * c391 + c223 * c284)  + c231 * c282 + c114 * c393 + c233 * c286 + c120 * c32 * ( c120 * c394 + c232 * c286)  + c234 * c285 + c119 * (  - c393) ) )  + c387 + c386 + c279 * c150 + c35 * ( c360 + c395 + c396 + c397 + c381 + c47 * 4 * ( c272 * c292 + c143 * 3 * ( c143 * c398 + c271 * c292)  + c277 * c290 + c140 * ( c382 - ( c383 - c399) ) ) ) )  / c51) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c303 + c295 + c295 + c1 * ( c326 + ( c153 * c288 + c122 * c302 + c288 * c153 + c50 * ( c402 + c390 + c287 * c111 + c27 * ( c282 * c284 + c118 * c403 + c284 * c282 + c114 * c405 + c285 * c286 + c120 * c406 + c286 * c285 + c119 * (  - c405) ) )  + c150 * c294 + c145 * c299 + c294 * c150 + c35 * ( c409 + c397 + c293 * c138 + c47 * 4 * ( c290 * c292 + c143 * c410 + c292 * c290 + c140 * ( c382 - c411) ) ) )  / c51) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c303 + c303 + c303 + c1 * ( c326 + ( c412 + c413 + c299 * c153 + c50 * ( c402 + c401 + c400 + c298 * c111 + c27 * ( c282 * c296 + c147 * c403 + c296 * c282 + c114 * c414 + c285 * c297 + c148 * c406 + c297 * c285 + c119 * (  - c414) ) )  + c413 + c412 + c302 * c150 + c35 * ( c409 + c408 + c407 + c301 * c138 + c47 * 4 * ( c290 * c300 + c151 * c410 + c300 * c290 + c140 * (  - ( c382 + c411) ) ) ) )  / c51) ;


            return result;
        }
    }
}

