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
            const double c28 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c29 = 4. / 3.;
            const double c30 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c31 = std::pow(c28, c29) + std::pow(c30, c29) - 2.;
            const double c32 = c27 * c31;
            const double c33 = c5 + 7.06042 * c6 + 18.0578;
            const double c34 = c5 / c33;
            const double c35 = std::sqrt(0.223816694236e2);
            const double c36 = c10 + 7.06042;
            const double c37 = c35 / c36;
            const double c38 = std::atan(c37);
            const double c39 = c6 + 0.325;
            const double c40 = std::pow(c39, 2);
            const double c41 = c40 / c33;
            const double c42 = 6. * std::pow(Pi, 2);
            const double c43 = 1.7099209341613653 * ( 0.01554535000 * ( std::log(c34) + ( 0.1412084e2 * c38)  / c35 - ( -2.2946365 * ( std::log(c41) + ( 0.1282084e2 * c38)  / c35) )  / 15.8687885)  - c17)  * c42;
            const double c44 = c43 / c27 - 1;
            const double c45 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c46 = std::pow(c45, 4);
            const double c47 = c44 * c46 + 1;
            const double c48 = 3.4198418683227306 * ( std::pow(2., c4) - 1.)  * c42;
            const double c49 = c17 + ( c32 * c47)  / c48;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c49;
            if (rhoa < eps) {
                const double c50 = std::pow(3. / ( 4. * Pi * rhob) , c4);
                const double c51 = std::sqrt(c50);
                const double c52 = c50 + 3.72744 * c51 + 12.9352;
                const double c53 = 2 * c51;
                const double c54 = std::atan(c9 / ( c53 + 3.72744) );
                const double c55 = 0.03109070000 * ( std::log(c50 / c52) + ( 7.45488 * c54)  / c9 - ( -0.3913066512 * ( std::log(std::pow(c51 + 0.10498, 2) / c52) + ( 7.03496 * c54)  / c9) )  / 12.5549141492) ;
                const double c56 = c50 + 1.13107 * c51 + 13.0045;
                const double c57 = std::atan(c22 / ( c53 + 1.13107) );
                const double c58 = ( -0.005382083488 * ( std::log(std::pow(c51 + 0.0047584, 2) / c56) + ( 2.2431064 * c57)  / c22) )  / 12.99914055888256 - ( std::log(c50 / c56) + ( 2.26214 * c57)  / c22) ;
                const double c59 = c50 + 7.06042 * c51 + 18.0578;
                const double c60 = std::atan(c35 / ( c53 + 7.06042) );
                result.e = rhob * ( c55 + ( c58 * ( std::pow(( 0.1e-15 * rhob + 0.)  / rhob, c29) + std::pow(( 1.9999999999999999 * rhob + 0.)  / rhob, c29) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( std::log(c50 / c59) + ( 0.1412084e2 * c60)  / c35 - ( -2.2946365 * ( std::log(std::pow(c51 + 0.325, 2) / c59) + ( 0.1282084e2 * c60)  / c35) )  / 15.8687885)  - c55)  * c42)  / c58 - 1)  * std::pow((  - rhob)  / rhob, 4) + 1) )  / c48) ;
            }
            if (rhob < eps) {
                const double c61 = std::pow(3. / ( 4. * Pi * rhoa) , c4);
                const double c62 = std::sqrt(c61);
                const double c63 = c61 + 3.72744 * c62 + 12.9352;
                const double c64 = 2 * c62;
                const double c65 = std::atan(c9 / ( c64 + 3.72744) );
                const double c66 = 0.03109070000 * ( std::log(c61 / c63) + ( 7.45488 * c65)  / c9 - ( -0.3913066512 * ( std::log(std::pow(c62 + 0.10498, 2) / c63) + ( 7.03496 * c65)  / c9) )  / 12.5549141492) ;
                const double c67 = c61 + 1.13107 * c62 + 13.0045;
                const double c68 = std::atan(c22 / ( c64 + 1.13107) );
                const double c69 = ( -0.005382083488 * ( std::log(std::pow(c62 + 0.0047584, 2) / c67) + ( 2.2431064 * c68)  / c22) )  / 12.99914055888256 - ( std::log(c61 / c67) + ( 2.26214 * c68)  / c22) ;
                const double c70 = c61 + 7.06042 * c62 + 18.0578;
                const double c71 = std::atan(c35 / ( c64 + 7.06042) );
                result.e = rhoa * ( c66 + ( c69 * ( std::pow(( 1.9999999999999999 * rhoa + 0.)  / rhoa, c29) + std::pow(( 0.1e-15 * rhoa + 0.)  / rhoa, c29) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( std::log(c61 / c70) + ( 0.1412084e2 * c71)  / c35 - ( -2.2946365 * ( std::log(std::pow(c62 + 0.325, 2) / c70) + ( 0.1282084e2 * c71)  / c35) )  / 15.8687885)  - c66)  * c42)  / c69 - 1)  * std::pow(1, 4) + 1) )  / c48) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c72 = c4 - 1;
            const double c73 = c4 * std::pow(c3, c72);
            const double c74 = 4. * Pi;
            const double c75 = -3. * c74;
            const double c76 = std::pow(c2, 2);
            const double c77 = c75 / c76;
            const double c78 = c73 * c77;
            const double c79 = c78 / c10;
            const double c80 = c78 + 3.72744 * c79;
            const double c81 = c80 * c5;
            const double c82 = std::pow(c7, 2);
            const double c83 = c78 / c7 - c81 / c82;
            const double c84 = 2 * c79;
            const double c85 =  - c84 * c9;
            const double c86 = std::pow(c11, 2);
            const double c87 = c85 / c86;
            const double c88 = std::pow(c12, 2) + 1;
            const double c89 = c87 / c88;
            const double c90 = 2 * c14 * c79;
            const double c91 = c80 * c15;
            const double c92 = c90 / c7 - c91 / c82;
            const double c93 = 0.0310907 * ( c83 / c8 + ( 7.45488 * c89)  / c9 - ( -0.3913066512 * ( c92 / c16 + ( 7.03496 * c89)  / c9) )  / 12.5549141492) ;
            const double c94 = 2 * c18 * c79;
            const double c95 = c78 + 1.13107 * c79;
            const double c96 = c95 * c19;
            const double c97 = std::pow(c20, 2);
            const double c98 = c94 / c20 - c96 / c97;
            const double c99 =  - c84 * c22;
            const double c100 = std::pow(c23, 2);
            const double c101 = c99 / c100;
            const double c102 = std::pow(c24, 2) + 1;
            const double c103 = c101 / c102;
            const double c104 = c95 * c5;
            const double c105 = c78 / c20 - c104 / c97;
            const double c106 = ( -0.005382083488 * ( c98 / c21 + ( 2.2431064 * c103)  / c22) )  / 12.99914055888256 - ( c105 / c26 + ( 2.26214 * c103)  / c22) ;
            const double c107 = c31 * c106;
            const double c108 = c29 - 1;
            const double c109 = c29 * std::pow(c28, c108);
            const double c110 = 1.9999999999999998 * rhob;
            const double c111 = std::pow(c1, 2);
            const double c112 = c110 / c111;
            const double c113 = c29 * std::pow(c30, c108);
            const double c114 = -1.9999999999999998 * rhob;
            const double c115 = c114 / c111;
            const double c116 = c109 * c112 + c113 * c115;
            const double c117 = c107 + c27 * c116;
            const double c118 = c78 + 7.06042 * c79;
            const double c119 = c118 * c5;
            const double c120 = std::pow(c33, 2);
            const double c121 = c78 / c33 - c119 / c120;
            const double c122 =  - c84 * c35;
            const double c123 = std::pow(c36, 2);
            const double c124 = c122 / c123;
            const double c125 = std::pow(c37, 2) + 1;
            const double c126 = c124 / c125;
            const double c127 = 2 * c39 * c79;
            const double c128 = c118 * c40;
            const double c129 = c127 / c33 - c128 / c120;
            const double c130 = 1.7099209341613653 * c42 * ( 0.01554535 * ( c121 / c34 + ( 0.1412084e2 * c126)  / c35 - ( -2.2946365 * ( c129 / c41 + ( 0.1282084e2 * c126)  / c35) )  / 15.8687885)  - c93) ;
            const double c131 = c106 * c43;
            const double c132 = std::pow(c27, 2);
            const double c133 = c130 / c27 - c131 / c132;
            const double c134 = c46 * c133;
            const double c135 = std::pow(c45, 3);
            const double c136 = 2 * rhob;
            const double c137 = c136 / c111;
            const double c138 = 4 * c135 * c137;
            const double c139 = c134 + c44 * c138;
            const double c140 = c93 + ( c47 * c117 + c32 * c139)  / c48;
            const double c141 = -1.9999999999999998 * rhoa;
            const double c142 = c141 / c111;
            const double c143 = 1.9999999999999998 * rhoa;
            const double c144 = c143 / c111;
            const double c145 = c109 * c142 + c113 * c144;
            const double c146 = c107 + c27 * c145;
            const double c147 = -2 * rhoa;
            const double c148 = c147 / c111;
            const double c149 = 4 * c135 * c148;
            const double c150 = c134 + c44 * c149;
            const double c151 = c93 + ( c47 * c146 + c32 * c150)  / c48;
            if (rhoa >= eps)
                result.de_dra = c49 + c1 * c140;
            if (rhob >= eps)
                result.de_drb = c49 + c1 * c151;


            if (n < 2)
                return result;

            // Second derivatives

            const double c152 = c72 - 1;
            const double c153 = c72 * std::pow(c3, c152);
            const double c154 = c4 * c153 * c77;
            const double c155 = 2 * c2 * c74;
            const double c156 =  - c155 * c75;
            const double c157 = std::pow(c76, 2);
            const double c158 = c156 / c157;
            const double c159 = c77 * c154 + c73 * c158;
            const double c160 = c80 * c78;
            const double c161 = c84 * c78;
            const double c162 = std::pow(c10, 2);
            const double c163 = c159 / c10 - c161 / c162;
            const double c164 = c159 + 3.72744 * c163;
            const double c165 = c5 * c164 + c160;
            const double c166 = 2 * c7 * c80;
            const double c167 = c166 * c81;
            const double c168 = std::pow(c82, 2);
            const double c169 = c159 / c7 - c160 / c82 - ( c165 / c82 - c167 / c168) ;
            const double c170 = std::pow(c83, 2);
            const double c171 = std::pow(c8, 2);
            const double c172 = 2 * c163;
            const double c173 =  - c9 * c172;
            const double c174 = 2 * c11 * c84;
            const double c175 = c174 * c85;
            const double c176 = std::pow(c86, 2);
            const double c177 = c173 / c86 - c175 / c176;
            const double c178 = 2 * c12 * c87;
            const double c179 = c178 * c87;
            const double c180 = std::pow(c88, 2);
            const double c181 = c177 / c88 - c179 / c180;
            const double c182 = std::pow(c79, 2);
            const double c183 = 2 * ( c182 + c14 * c163) ;
            const double c184 = c80 * c90;
            const double c185 = c15 * c164 + c184;
            const double c186 = c166 * c91;
            const double c187 = c183 / c7 - c184 / c82 - ( c185 / c82 - c186 / c168) ;
            const double c188 = std::pow(c92, 2);
            const double c189 = std::pow(c16, 2);
            const double c190 = 0.0310907 * ( c169 / c8 - c170 / c171 + ( 7.45488 * c181)  / c9 - ( -0.3913066512 * ( c187 / c16 - c188 / c189 + ( 7.03496 * c181)  / c9) )  / 12.5549141492) ;
            const double c191 = 2 * ( c182 + c18 * c163) ;
            const double c192 = c95 * c94;
            const double c193 = c159 + 1.13107 * c163;
            const double c194 = c19 * c193 + c192;
            const double c195 = 2 * c20 * c95;
            const double c196 = c195 * c96;
            const double c197 = std::pow(c97, 2);
            const double c198 = c191 / c20 - c192 / c97 - ( c194 / c97 - c196 / c197) ;
            const double c199 = std::pow(c98, 2);
            const double c200 = std::pow(c21, 2);
            const double c201 =  - c22 * c172;
            const double c202 = 2 * c23 * c84;
            const double c203 = c202 * c99;
            const double c204 = std::pow(c100, 2);
            const double c205 = c201 / c100 - c203 / c204;
            const double c206 = 2 * c24 * c101;
            const double c207 = c206 * c101;
            const double c208 = std::pow(c102, 2);
            const double c209 = c205 / c102 - c207 / c208;
            const double c210 = c95 * c78;
            const double c211 = c5 * c193 + c210;
            const double c212 = c195 * c104;
            const double c213 = c159 / c20 - c210 / c97 - ( c211 / c97 - c212 / c197) ;
            const double c214 = std::pow(c105, 2);
            const double c215 = std::pow(c26, 2);
            const double c216 = ( -0.005382083488 * ( c198 / c21 - c199 / c200 + ( 2.2431064 * c209)  / c22) )  / 12.99914055888256 - ( c213 / c26 - c214 / c215 + ( 2.26214 * c209)  / c22) ;
            const double c217 = c31 * c216;
            const double c218 = c116 * c106;
            const double c219 = c108 - 1;
            const double c220 = c108 * std::pow(c28, c219);
            const double c221 = c29 * c220 * c112;
            const double c222 = 2 * c1;
            const double c223 = c222 * c110;
            const double c224 =  - c223;
            const double c225 = std::pow(c111, 2);
            const double c226 = c224 / c225;
            const double c227 = c108 * std::pow(c30, c219);
            const double c228 = c29 * c227 * c115;
            const double c229 = c222 * c114;
            const double c230 =  - c229;
            const double c231 = c230 / c225;
            const double c232 = c112 * c221 + c109 * c226 + c115 * c228 + c113 * c231;
            const double c233 = c106 * c116 + c217 + c218 + c27 * c232;
            const double c234 = c118 * c78;
            const double c235 = c159 + 7.06042 * c163;
            const double c236 = c5 * c235 + c234;
            const double c237 = 2 * c33 * c118;
            const double c238 = c237 * c119;
            const double c239 = std::pow(c120, 2);
            const double c240 = c159 / c33 - c234 / c120 - ( c236 / c120 - c238 / c239) ;
            const double c241 = std::pow(c121, 2);
            const double c242 = std::pow(c34, 2);
            const double c243 =  - c35 * c172;
            const double c244 = 2 * c36 * c84;
            const double c245 = c244 * c122;
            const double c246 = std::pow(c123, 2);
            const double c247 = c243 / c123 - c245 / c246;
            const double c248 = 2 * c37 * c124;
            const double c249 = c248 * c124;
            const double c250 = std::pow(c125, 2);
            const double c251 = c247 / c125 - c249 / c250;
            const double c252 = 2 * ( c182 + c39 * c163) ;
            const double c253 = c118 * c127;
            const double c254 = c40 * c235 + c253;
            const double c255 = c237 * c128;
            const double c256 = c252 / c33 - c253 / c120 - ( c254 / c120 - c255 / c239) ;
            const double c257 = std::pow(c129, 2);
            const double c258 = std::pow(c41, 2);
            const double c259 = 1.7099209341613653 * c42 * ( 0.01554535 * ( c240 / c34 - c241 / c242 + ( 0.1412084e2 * c251)  / c35 - ( -2.2946365 * ( c256 / c41 - c257 / c258 + ( 0.1282084e2 * c251)  / c35) )  / 15.8687885)  - c190) ;
            const double c260 = c106 * c130;
            const double c261 = c43 * c216 + c260;
            const double c262 = 2 * c27 * c106;
            const double c263 = c262 * c131;
            const double c264 = std::pow(c132, 2);
            const double c265 = c259 / c27 - c260 / c132 - ( c261 / c132 - c263 / c264) ;
            const double c266 = c46 * c265;
            const double c267 = c138 * c133;
            const double c268 = std::pow(c45, 2);
            const double c269 = 3 * c268 * c137;
            const double c270 = c222 * c136;
            const double c271 =  - c270;
            const double c272 = c271 / c225;
            const double c273 = 4 * ( c137 * c269 + c135 * c272) ;
            const double c274 = c133 * c138 + c266 + c267 + c44 * c273;
            const double c275 = c190 + ( c117 * c139 + c47 * c233 + c139 * c117 + c32 * c274)  / c48;
            const double c276 = c106 * c145 + c217;
            const double c277 = c29 * c220 * c142;
            const double c278 = 1.9999999999999998 / c111;
            const double c279 = c278 - c223 / c225;
            const double c280 = c29 * c227 * c144;
            const double c281 =  - ( c278 + c229 / c225) ;
            const double c282 = c112 * c277 + c109 * c279 + c115 * c280 + c113 * c281;
            const double c283 = c276 + c218 + c27 * c282;
            const double c284 = c133 * c149 + c266;
            const double c285 = 3 * c268 * c148;
            const double c286 = 2 / c111 - c270 / c225;
            const double c287 = 4 * ( c137 * c285 + c135 * c286) ;
            const double c288 = c284 + c267 + c44 * c287;
            const double c289 = c190 + ( c117 * c150 + c47 * c283 + c139 * c146 + c32 * c288)  / c48;
            const double c290 =  - c222 * c141;
            const double c291 = c290 / c225;
            const double c292 =  - c222 * c143;
            const double c293 = c292 / c225;
            const double c294 = c142 * c277 + c109 * c291 + c144 * c280 + c113 * c293;
            const double c295 = c276 + c145 * c106 + c27 * c294;
            const double c296 =  - c222 * c147;
            const double c297 = c296 / c225;
            const double c298 = 4 * ( c148 * c285 + c135 * c297) ;
            const double c299 = c284 + c149 * c133 + c44 * c298;
            const double c300 = c190 + ( c146 * c150 + c47 * c295 + c150 * c146 + c32 * c299)  / c48;
            if (rhoa >= eps)
                result.d2e_drara = c140 + c140 + c1 * c275;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c151 + c140 + c1 * c289;
            if (rhob >= eps)
                result.d2e_drbrb = c151 + c151 + c1 * c300;


            if (n < 3)
                return result;

            // Third derivatives

            const double c301 = c154 * c158 + c77 * c4 * ( c77 * c72 * c152 * std::pow(c3, c152 - 1) * c77 + c153 * c158)  + c158 * c154 + c73 * ( (  - c75 * 2 * std::pow(c74, 2))  / c157 - ( 2 * c76 * c155 * c156)  / std::pow(c157, 2)) ;
            const double c302 = c80 * c159;
            const double c303 = c78 * c164 + c302;
            const double c304 = c84 * c159;
            const double c305 = c301 / c10 - c304 / c162 - ( ( c78 * c172 + c304)  / c162 - ( 2 * c10 * c84 * c161)  / std::pow(c162, 2)) ;
            const double c306 = c301 + 3.72744 * c305;
            const double c307 = c166 * c165;
            const double c308 = 2 * ( std::pow(c80, 2) + c7 * c164) ;
            const double c309 = 2 * c82 * c166;
            const double c310 = std::pow(c168, 2);
            const double c311 = c83 * c169;
            const double c312 = 2 * c305;
            const double c313 = c174 * c173;
            const double c314 = std::pow(c84, 2);
            const double c315 = c178 * c177;
            const double c316 = ( (  - c9 * c312)  / c86 - c313 / c176 - ( ( c85 * 2 * ( c314 + c11 * c172)  + c313)  / c176 - ( 2 * c86 * c174 * c175)  / std::pow(c176, 2)) )  / c88 - c315 / c180 - ( ( c87 * 2 * ( std::pow(c87, 2) + c12 * c177)  + c315)  / c180 - ( 2 * c88 * c178 * c179)  / std::pow(c180, 2)) ;
            const double c317 = 2 * c79 * c163;
            const double c318 = c163 * c79;
            const double c319 = c80 * c183;
            const double c320 = c90 * c164 + c319;
            const double c321 = c166 * c185;
            const double c322 = c92 * c187;
            const double c323 = 0.0310907 * ( ( c301 / c7 - c302 / c82 - ( c303 / c82 - ( c166 * c160)  / c168)  - ( ( c164 * c78 + c5 * c306 + c303)  / c82 - c307 / c168 - ( ( c81 * c308 + c307)  / c168 - ( c309 * c167)  / c310) ) )  / c8 - c311 / c171 - ( ( 2 * c311)  / c171 - ( 2 * c8 * c83 * c170)  / std::pow(c171, 2))  + ( 7.45488 * c316)  / c9 - ( -0.3913066512 * ( ( ( 2 * ( c317 + c318 + c14 * c305) )  / c7 - c319 / c82 - ( c320 / c82 - ( c166 * c184)  / c168)  - ( ( c164 * c90 + c15 * c306 + c320)  / c82 - c321 / c168 - ( ( c91 * c308 + c321)  / c168 - ( c309 * c186)  / c310) ) )  / c16 - c322 / c189 - ( ( 2 * c322)  / c189 - ( 2 * c16 * c92 * c188)  / std::pow(c189, 2))  + ( 7.03496 * c316)  / c9) )  / 12.5549141492) ;
            const double c324 = c139 * c233;
            const double c325 = c117 * c274;
            const double c326 = c116 * c216;
            const double c327 = c106 * c232;
            const double c328 = c95 * c191;
            const double c329 = c94 * c193 + c328;
            const double c330 = c301 + 1.13107 * c305;
            const double c331 = c195 * c194;
            const double c332 = 2 * ( std::pow(c95, 2) + c20 * c193) ;
            const double c333 = 2 * c97 * c195;
            const double c334 = std::pow(c197, 2);
            const double c335 = c98 * c198;
            const double c336 = c202 * c201;
            const double c337 = c206 * c205;
            const double c338 = ( (  - c22 * c312)  / c100 - c336 / c204 - ( ( c99 * 2 * ( c314 + c23 * c172)  + c336)  / c204 - ( 2 * c100 * c202 * c203)  / std::pow(c204, 2)) )  / c102 - c337 / c208 - ( ( c101 * 2 * ( std::pow(c101, 2) + c24 * c205)  + c337)  / c208 - ( 2 * c102 * c206 * c207)  / std::pow(c208, 2)) ;
            const double c339 = c95 * c159;
            const double c340 = c78 * c193 + c339;
            const double c341 = c195 * c211;
            const double c342 = c105 * c213;
            const double c343 = ( -0.005382083488 * ( ( ( 2 * ( c317 + c318 + c18 * c305) )  / c20 - c328 / c97 - ( c329 / c97 - ( c195 * c192)  / c197)  - ( ( c193 * c94 + c19 * c330 + c329)  / c97 - c331 / c197 - ( ( c96 * c332 + c331)  / c197 - ( c333 * c196)  / c334) ) )  / c21 - c335 / c200 - ( ( 2 * c335)  / c200 - ( 2 * c21 * c98 * c199)  / std::pow(c200, 2))  + ( 2.2431064 * c338)  / c22) )  / 12.99914055888256 - ( ( c301 / c20 - c339 / c97 - ( c340 / c97 - ( c195 * c210)  / c197)  - ( ( c193 * c78 + c5 * c330 + c340)  / c97 - c341 / c197 - ( ( c104 * c332 + c341)  / c197 - ( c333 * c212)  / c334) ) )  / c26 - c342 / c215 - ( ( 2 * c342)  / c215 - ( 2 * c26 * c105 * c214)  / std::pow(c215, 2))  + ( 2.26214 * c338)  / c22) ;
            const double c344 = c31 * c343;
            const double c345 = c232 * c106;
            const double c346 = c219 - 1;
            const double c347 = c219 * std::pow(c28, c346);
            const double c348 = 2 * c110;
            const double c349 = 2 * c111 * c222;
            const double c350 = std::pow(c225, 2);
            const double c351 = ( c349 * c224)  / c350;
            const double c352 = c219 * std::pow(c30, c346);
            const double c353 = 2 * c114;
            const double c354 = ( c349 * c230)  / c350;
            const double c355 = c138 * c265;
            const double c356 = c133 * c273;
            const double c357 = c118 * c159;
            const double c358 = c78 * c235 + c357;
            const double c359 = c301 + 7.06042 * c305;
            const double c360 = c237 * c236;
            const double c361 = 2 * ( std::pow(c118, 2) + c33 * c235) ;
            const double c362 = 2 * c120 * c237;
            const double c363 = std::pow(c239, 2);
            const double c364 = c121 * c240;
            const double c365 = c244 * c243;
            const double c366 = c248 * c247;
            const double c367 = ( (  - c35 * c312)  / c123 - c365 / c246 - ( ( c122 * 2 * ( c314 + c36 * c172)  + c365)  / c246 - ( 2 * c123 * c244 * c245)  / std::pow(c246, 2)) )  / c125 - c366 / c250 - ( ( c124 * 2 * ( std::pow(c124, 2) + c37 * c247)  + c366)  / c250 - ( 2 * c125 * c248 * c249)  / std::pow(c250, 2)) ;
            const double c368 = c118 * c252;
            const double c369 = c127 * c235 + c368;
            const double c370 = c237 * c254;
            const double c371 = c129 * c256;
            const double c372 = c106 * c259;
            const double c373 = c130 * c216 + c372;
            const double c374 = c262 * c261;
            const double c375 = c46 * ( ( 1.7099209341613653 * c42 * ( 0.01554535 * ( ( c301 / c33 - c357 / c120 - ( c358 / c120 - ( c237 * c234)  / c239)  - ( ( c235 * c78 + c5 * c359 + c358)  / c120 - c360 / c239 - ( ( c119 * c361 + c360)  / c239 - ( c362 * c238)  / c363) ) )  / c34 - c364 / c242 - ( ( 2 * c364)  / c242 - ( 2 * c34 * c121 * c241)  / std::pow(c242, 2))  + ( 0.1412084e2 * c367)  / c35 - ( -2.2946365 * ( ( ( 2 * ( c317 + c318 + c39 * c305) )  / c33 - c368 / c120 - ( c369 / c120 - ( c237 * c253)  / c239)  - ( ( c235 * c127 + c40 * c359 + c369)  / c120 - c370 / c239 - ( ( c128 * c361 + c370)  / c239 - ( c362 * c255)  / c363) ) )  / c41 - c371 / c258 - ( ( 2 * c371)  / c258 - ( 2 * c41 * c129 * c257)  / std::pow(c258, 2))  + ( 0.1282084e2 * c367)  / c35) )  / 15.8687885)  - c323) )  / c27 - c372 / c132 - ( c373 / c132 - ( c262 * c260)  / c264)  - ( ( c216 * c130 + c43 * c343 + c373)  / c132 - c374 / c264 - ( ( c131 * 2 * ( std::pow(c106, 2) + c27 * c216)  + c374)  / c264 - ( 2 * c132 * c262 * c263)  / std::pow(c264, 2)) ) ) ;
            const double c376 = c273 * c133;
            const double c377 = 2 * c136;
            const double c378 = ( c349 * c271)  / c350;
            const double c379 = c139 * c283;
            const double c380 = c117 * c288;
            const double c381 = c106 * c282;
            const double c382 = c216 * c145 + c344;
            const double c383 = c381 + c326;
            const double c384 = c108 * c347 * c142;
            const double c385 = 1.9999999999999998 * c222;
            const double c386 = c348 + c385;
            const double c387 = c108 * c352 * c144;
            const double c388 = c353 - c385;
            const double c389 = c133 * c287;
            const double c390 = c265 * c149 + c375;
            const double c391 = c389 + c355;
            const double c392 = 2 * c45 * c148;
            const double c393 = c377 + 2 * c222;
            const double c394 = c145 * c216;
            const double c395 = c106 * c294;
            const double c396 = c394 + c395 + c382;
            const double c397 = c29 * ( c142 * c384 + c220 * c291) ;
            const double c398 = ( -1.9999999999999998 * c222)  / c225;
            const double c399 = c29 * ( c144 * c387 + c227 * c293) ;
            const double c400 = c149 * c265;
            const double c401 = c133 * c298;
            const double c402 = c400 + c401 + c390;
            const double c403 = 3 * ( c148 * c392 + c268 * c297) ;
            const double c404 = c150 * c295;
            const double c405 = c146 * c299;
            if (rhoa >= eps)
                result.d3e_drarara = c275 + c275 + c275 + c1 * ( c323 + ( c324 + c325 + c233 * c139 + c47 * ( c326 + c327 + c216 * c116 + c344 + c327 + c326 + c345 + c27 * ( c221 * c226 + c112 * c29 * ( c112 * c108 * c347 * c112 + c220 * c226)  + c226 * c221 + c109 * ( (  - c348)  / c225 - c351)  + c228 * c231 + c115 * c29 * ( c115 * c108 * c352 * c115 + c227 * c231)  + c231 * c228 + c113 * ( (  - c353)  / c225 - c354) ) )  + c325 + c324 + c274 * c117 + c32 * ( c355 + c356 + c265 * c138 + c375 + c356 + c355 + c376 + c44 * 4 * ( c269 * c272 + c137 * 3 * ( c137 * 2 * c45 * c137 + c268 * c272)  + c272 * c269 + c135 * ( (  - c377)  / c225 - c378) ) ) )  / c48) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c289 + c289 + c275 + c1 * ( c323 + ( c379 + c380 + c233 * c150 + c47 * ( c326 + c381 + c382 + c383 + c345 + c27 * ( c221 * c279 + c112 * c29 * ( c112 * c384 + c220 * c279)  + c226 * c277 + c109 * ( (  - c386)  / c225 - c351)  + c228 * c281 + c115 * c29 * ( c115 * c387 + c227 * c281)  + c231 * c280 + c113 * ( (  - c388)  / c225 - c354) ) )  + c380 + c379 + c274 * c146 + c32 * ( c355 + c389 + c390 + c391 + c376 + c44 * 4 * ( c269 * c286 + c137 * 3 * ( c137 * c392 + c268 * c286)  + c272 * c285 + c135 * ( (  - c393)  / c225 - c378) ) ) )  / c48) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c300 + c289 + c289 + c1 * ( c323 + ( c150 * c283 + c117 * c299 + c283 * c150 + c47 * ( c396 + c383 + c282 * c106 + c27 * ( c277 * c279 + c112 * c397 + c279 * c277 + c109 * ( c398 - ( c386 / c225 - ( c349 * c223)  / c350) )  + c280 * c281 + c115 * c399 + c281 * c280 + c113 * (  - ( c398 + c388 / c225 - ( c349 * c229)  / c350) ) ) )  + c146 * c288 + c139 * c295 + c288 * c146 + c32 * ( c402 + c391 + c287 * c133 + c44 * 4 * ( c285 * c286 + c137 * c403 + c286 * c285 + c135 * ( ( -2 * c222)  / c225 - ( c393 / c225 - ( c349 * c270)  / c350) ) ) ) )  / c48) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c300 + c300 + c300 + c1 * ( c323 + ( c404 + c405 + c295 * c150 + c47 * ( c396 + c395 + c394 + c294 * c106 + c27 * ( c277 * c291 + c142 * c397 + c291 * c277 + c109 * ( (  - 2 * c141)  / c225 - ( c349 * c290)  / c350)  + c280 * c293 + c144 * c399 + c293 * c280 + c113 * ( (  - 2 * c143)  / c225 - ( c349 * c292)  / c350) ) )  + c405 + c404 + c299 * c146 + c32 * ( c402 + c401 + c400 + c298 * c133 + c44 * 4 * ( c285 * c297 + c148 * c403 + c297 * c285 + c135 * ( (  - 2 * c147)  / c225 - ( c349 * c296)  / c350) ) ) )  / c48) ;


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
            const double c28 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c29 = 4. / 3.;
            const double c30 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c31 = std::pow(c28, c29) + std::pow(c30, c29) - 2.;
            const double c32 = c27 * c31;
            const double c33 = c5 + 20.1231 * c6 + 101.578;
            const double c34 = c5 / c33;
            const double c35 = std::sqrt(0.0137284639e2);
            const double c36 = c10 + 20.1231;
            const double c37 = c35 / c36;
            const double c38 = std::atan(c37);
            const double c39 = c6 + 0.743294;
            const double c40 = std::pow(c39, 2);
            const double c41 = c40 / c33;
            const double c42 = 6. * std::pow(Pi, 2);
            const double c43 = 1.7099209341613653 * ( 0.01554535000 * ( std::log(c34) + ( 0.402462e2 * c38)  / c35 - ( -0.149573794914e2 * ( std::log(c41) + ( 0.37273024e2 * c38)  / c35) )  / 0.87173106479036e2)  - c17)  * c42;
            const double c44 = c43 / c27 - 1;
            const double c45 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c46 = std::pow(c45, 4);
            const double c47 = c44 * c46 + 1;
            const double c48 = 3.4198418683227306 * ( std::pow(2., c4) - 1.)  * c42;
            const double c49 = c17 + ( c32 * c47)  / c48;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c49;
            if (rhoa < eps) {
                const double c50 = std::pow(3. / ( 4. * Pi * rhob) , c4);
                const double c51 = std::sqrt(c50);
                const double c52 = c50 + 13.0720 * c51 + 42.7198;
                const double c53 = 2 * c51;
                const double c54 = std::atan(c9 / ( c53 + 13.0720) );
                const double c55 = 0.03109070000 * ( std::log(c50 / c52) + ( 0.26144e2 * c54)  / c9 - ( -0.5350186592e1 * ( std::log(std::pow(c51 + 0.409286, 2) / c52) + ( 0.24506856e2 * c54)  / c9) )  / 37.537128437796) ;
                const double c56 = c50 + 1.06835 * c51 + 11.4813;
                const double c57 = std::atan(c22 / ( c53 + 1.06835) );
                const double c58 = ( -0.2439513124 * ( std::log(std::pow(c51 + 0.228344, 2) / c56) + ( 1.223324 * c57)  / c22) )  / 11.289489669936 - ( std::log(c50 / c56) + ( 2.1367 * c57)  / c22) ;
                const double c59 = c50 + 20.1231 * c51 + 101.578;
                const double c60 = std::atan(c35 / ( c53 + 20.1231) );
                result.e = rhob * ( c55 + ( c58 * ( std::pow(( 0.1e-15 * rhob + 0.)  / rhob, c29) + std::pow(( 1.9999999999999999 * rhob + 0.)  / rhob, c29) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( std::log(c50 / c59) + ( 0.402462e2 * c60)  / c35 - ( -0.149573794914e2 * ( std::log(std::pow(c51 + 0.743294, 2) / c59) + ( 0.37273024e2 * c60)  / c35) )  / 0.87173106479036e2)  - c55)  * c42)  / c58 - 1)  * std::pow((  - rhob)  / rhob, 4) + 1) )  / c48) ;
            }
            if (rhob < eps) {
                const double c61 = std::pow(3. / ( 4. * Pi * rhoa) , c4);
                const double c62 = std::sqrt(c61);
                const double c63 = c61 + 13.0720 * c62 + 42.7198;
                const double c64 = 2 * c62;
                const double c65 = std::atan(c9 / ( c64 + 13.0720) );
                const double c66 = 0.03109070000 * ( std::log(c61 / c63) + ( 0.26144e2 * c65)  / c9 - ( -0.5350186592e1 * ( std::log(std::pow(c62 + 0.409286, 2) / c63) + ( 0.24506856e2 * c65)  / c9) )  / 37.537128437796) ;
                const double c67 = c61 + 1.06835 * c62 + 11.4813;
                const double c68 = std::atan(c22 / ( c64 + 1.06835) );
                const double c69 = ( -0.2439513124 * ( std::log(std::pow(c62 + 0.228344, 2) / c67) + ( 1.223324 * c68)  / c22) )  / 11.289489669936 - ( std::log(c61 / c67) + ( 2.1367 * c68)  / c22) ;
                const double c70 = c61 + 20.1231 * c62 + 101.578;
                const double c71 = std::atan(c35 / ( c64 + 20.1231) );
                result.e = rhoa * ( c66 + ( c69 * ( std::pow(( 1.9999999999999999 * rhoa + 0.)  / rhoa, c29) + std::pow(( 0.1e-15 * rhoa + 0.)  / rhoa, c29) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( std::log(c61 / c70) + ( 0.402462e2 * c71)  / c35 - ( -0.149573794914e2 * ( std::log(std::pow(c62 + 0.743294, 2) / c70) + ( 0.37273024e2 * c71)  / c35) )  / 0.87173106479036e2)  - c66)  * c42)  / c69 - 1)  * std::pow(1, 4) + 1) )  / c48) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c72 = c4 - 1;
            const double c73 = c4 * std::pow(c3, c72);
            const double c74 = 4. * Pi;
            const double c75 = -3. * c74;
            const double c76 = std::pow(c2, 2);
            const double c77 = c75 / c76;
            const double c78 = c73 * c77;
            const double c79 = c78 / c10;
            const double c80 = c78 + 0.13072e2 * c79;
            const double c81 = c80 * c5;
            const double c82 = std::pow(c7, 2);
            const double c83 = c78 / c7 - c81 / c82;
            const double c84 = 2 * c79;
            const double c85 =  - c84 * c9;
            const double c86 = std::pow(c11, 2);
            const double c87 = c85 / c86;
            const double c88 = std::pow(c12, 2) + 1;
            const double c89 = c87 / c88;
            const double c90 = 2 * c14 * c79;
            const double c91 = c80 * c15;
            const double c92 = c90 / c7 - c91 / c82;
            const double c93 = 0.0310907 * ( c83 / c8 + ( 0.26144e2 * c89)  / c9 - ( -5.350186592 * ( c92 / c16 + ( 0.24506856e2 * c89)  / c9) )  / 37.537128437796) ;
            const double c94 = 2 * c18 * c79;
            const double c95 = c78 + 1.06835 * c79;
            const double c96 = c95 * c19;
            const double c97 = std::pow(c20, 2);
            const double c98 = c94 / c20 - c96 / c97;
            const double c99 =  - c84 * c22;
            const double c100 = std::pow(c23, 2);
            const double c101 = c99 / c100;
            const double c102 = std::pow(c24, 2) + 1;
            const double c103 = c101 / c102;
            const double c104 = c95 * c5;
            const double c105 = c78 / c20 - c104 / c97;
            const double c106 = ( -0.2439513124 * ( c98 / c21 + ( 1.223324 * c103)  / c22) )  / 11.289489669936 - ( c105 / c26 + ( 2.1367 * c103)  / c22) ;
            const double c107 = c31 * c106;
            const double c108 = c29 - 1;
            const double c109 = c29 * std::pow(c28, c108);
            const double c110 = 1.9999999999999998 * rhob;
            const double c111 = std::pow(c1, 2);
            const double c112 = c110 / c111;
            const double c113 = c29 * std::pow(c30, c108);
            const double c114 = -1.9999999999999998 * rhob;
            const double c115 = c114 / c111;
            const double c116 = c109 * c112 + c113 * c115;
            const double c117 = c107 + c27 * c116;
            const double c118 = c78 + 0.201231e2 * c79;
            const double c119 = c118 * c5;
            const double c120 = std::pow(c33, 2);
            const double c121 = c78 / c33 - c119 / c120;
            const double c122 =  - c84 * c35;
            const double c123 = std::pow(c36, 2);
            const double c124 = c122 / c123;
            const double c125 = std::pow(c37, 2) + 1;
            const double c126 = c124 / c125;
            const double c127 = 2 * c39 * c79;
            const double c128 = c118 * c40;
            const double c129 = c127 / c33 - c128 / c120;
            const double c130 = 1.7099209341613653 * c42 * ( 0.01554535 * ( c121 / c34 + ( 0.402462e2 * c126)  / c35 - ( -0.149573794914e2 * ( c129 / c41 + ( 0.37273024e2 * c126)  / c35) )  / 0.87173106479036e2)  - c93) ;
            const double c131 = c106 * c43;
            const double c132 = std::pow(c27, 2);
            const double c133 = c130 / c27 - c131 / c132;
            const double c134 = c46 * c133;
            const double c135 = std::pow(c45, 3);
            const double c136 = 2 * rhob;
            const double c137 = c136 / c111;
            const double c138 = 4 * c135 * c137;
            const double c139 = c134 + c44 * c138;
            const double c140 = c93 + ( c47 * c117 + c32 * c139)  / c48;
            const double c141 = -1.9999999999999998 * rhoa;
            const double c142 = c141 / c111;
            const double c143 = 1.9999999999999998 * rhoa;
            const double c144 = c143 / c111;
            const double c145 = c109 * c142 + c113 * c144;
            const double c146 = c107 + c27 * c145;
            const double c147 = -2 * rhoa;
            const double c148 = c147 / c111;
            const double c149 = 4 * c135 * c148;
            const double c150 = c134 + c44 * c149;
            const double c151 = c93 + ( c47 * c146 + c32 * c150)  / c48;
            if (rhoa >= eps)
                result.de_dra = c49 + c1 * c140;
            if (rhob >= eps)
                result.de_drb = c49 + c1 * c151;


            if (n < 2)
                return result;

            // Second derivatives

            const double c152 = c72 - 1;
            const double c153 = c72 * std::pow(c3, c152);
            const double c154 = c4 * c153 * c77;
            const double c155 = 2 * c2 * c74;
            const double c156 =  - c155 * c75;
            const double c157 = std::pow(c76, 2);
            const double c158 = c156 / c157;
            const double c159 = c77 * c154 + c73 * c158;
            const double c160 = c80 * c78;
            const double c161 = c84 * c78;
            const double c162 = std::pow(c10, 2);
            const double c163 = c159 / c10 - c161 / c162;
            const double c164 = c159 + 0.13072e2 * c163;
            const double c165 = c5 * c164 + c160;
            const double c166 = 2 * c7 * c80;
            const double c167 = c166 * c81;
            const double c168 = std::pow(c82, 2);
            const double c169 = c159 / c7 - c160 / c82 - ( c165 / c82 - c167 / c168) ;
            const double c170 = std::pow(c83, 2);
            const double c171 = std::pow(c8, 2);
            const double c172 = 2 * c163;
            const double c173 =  - c9 * c172;
            const double c174 = 2 * c11 * c84;
            const double c175 = c174 * c85;
            const double c176 = std::pow(c86, 2);
            const double c177 = c173 / c86 - c175 / c176;
            const double c178 = 2 * c12 * c87;
            const double c179 = c178 * c87;
            const double c180 = std::pow(c88, 2);
            const double c181 = c177 / c88 - c179 / c180;
            const double c182 = std::pow(c79, 2);
            const double c183 = 2 * ( c182 + c14 * c163) ;
            const double c184 = c80 * c90;
            const double c185 = c15 * c164 + c184;
            const double c186 = c166 * c91;
            const double c187 = c183 / c7 - c184 / c82 - ( c185 / c82 - c186 / c168) ;
            const double c188 = std::pow(c92, 2);
            const double c189 = std::pow(c16, 2);
            const double c190 = 0.0310907 * ( c169 / c8 - c170 / c171 + ( 0.26144e2 * c181)  / c9 - ( -5.350186592 * ( c187 / c16 - c188 / c189 + ( 0.24506856e2 * c181)  / c9) )  / 37.537128437796) ;
            const double c191 = 2 * ( c182 + c18 * c163) ;
            const double c192 = c95 * c94;
            const double c193 = c159 + 1.06835 * c163;
            const double c194 = c19 * c193 + c192;
            const double c195 = 2 * c20 * c95;
            const double c196 = c195 * c96;
            const double c197 = std::pow(c97, 2);
            const double c198 = c191 / c20 - c192 / c97 - ( c194 / c97 - c196 / c197) ;
            const double c199 = std::pow(c98, 2);
            const double c200 = std::pow(c21, 2);
            const double c201 =  - c22 * c172;
            const double c202 = 2 * c23 * c84;
            const double c203 = c202 * c99;
            const double c204 = std::pow(c100, 2);
            const double c205 = c201 / c100 - c203 / c204;
            const double c206 = 2 * c24 * c101;
            const double c207 = c206 * c101;
            const double c208 = std::pow(c102, 2);
            const double c209 = c205 / c102 - c207 / c208;
            const double c210 = c95 * c78;
            const double c211 = c5 * c193 + c210;
            const double c212 = c195 * c104;
            const double c213 = c159 / c20 - c210 / c97 - ( c211 / c97 - c212 / c197) ;
            const double c214 = std::pow(c105, 2);
            const double c215 = std::pow(c26, 2);
            const double c216 = ( -0.2439513124 * ( c198 / c21 - c199 / c200 + ( 1.223324 * c209)  / c22) )  / 11.289489669936 - ( c213 / c26 - c214 / c215 + ( 2.1367 * c209)  / c22) ;
            const double c217 = c31 * c216;
            const double c218 = c116 * c106;
            const double c219 = c108 - 1;
            const double c220 = c108 * std::pow(c28, c219);
            const double c221 = c29 * c220 * c112;
            const double c222 = 2 * c1;
            const double c223 = c222 * c110;
            const double c224 =  - c223;
            const double c225 = std::pow(c111, 2);
            const double c226 = c224 / c225;
            const double c227 = c108 * std::pow(c30, c219);
            const double c228 = c29 * c227 * c115;
            const double c229 = c222 * c114;
            const double c230 =  - c229;
            const double c231 = c230 / c225;
            const double c232 = c112 * c221 + c109 * c226 + c115 * c228 + c113 * c231;
            const double c233 = c106 * c116 + c217 + c218 + c27 * c232;
            const double c234 = c118 * c78;
            const double c235 = c159 + 0.201231e2 * c163;
            const double c236 = c5 * c235 + c234;
            const double c237 = 2 * c33 * c118;
            const double c238 = c237 * c119;
            const double c239 = std::pow(c120, 2);
            const double c240 = c159 / c33 - c234 / c120 - ( c236 / c120 - c238 / c239) ;
            const double c241 = std::pow(c121, 2);
            const double c242 = std::pow(c34, 2);
            const double c243 =  - c35 * c172;
            const double c244 = 2 * c36 * c84;
            const double c245 = c244 * c122;
            const double c246 = std::pow(c123, 2);
            const double c247 = c243 / c123 - c245 / c246;
            const double c248 = 2 * c37 * c124;
            const double c249 = c248 * c124;
            const double c250 = std::pow(c125, 2);
            const double c251 = c247 / c125 - c249 / c250;
            const double c252 = 2 * ( c182 + c39 * c163) ;
            const double c253 = c118 * c127;
            const double c254 = c40 * c235 + c253;
            const double c255 = c237 * c128;
            const double c256 = c252 / c33 - c253 / c120 - ( c254 / c120 - c255 / c239) ;
            const double c257 = std::pow(c129, 2);
            const double c258 = std::pow(c41, 2);
            const double c259 = 1.7099209341613653 * c42 * ( 0.01554535 * ( c240 / c34 - c241 / c242 + ( 0.402462e2 * c251)  / c35 - ( -0.149573794914e2 * ( c256 / c41 - c257 / c258 + ( 0.37273024e2 * c251)  / c35) )  / 0.87173106479036e2)  - c190) ;
            const double c260 = c106 * c130;
            const double c261 = c43 * c216 + c260;
            const double c262 = 2 * c27 * c106;
            const double c263 = c262 * c131;
            const double c264 = std::pow(c132, 2);
            const double c265 = c259 / c27 - c260 / c132 - ( c261 / c132 - c263 / c264) ;
            const double c266 = c46 * c265;
            const double c267 = c138 * c133;
            const double c268 = std::pow(c45, 2);
            const double c269 = 3 * c268 * c137;
            const double c270 = c222 * c136;
            const double c271 =  - c270;
            const double c272 = c271 / c225;
            const double c273 = 4 * ( c137 * c269 + c135 * c272) ;
            const double c274 = c133 * c138 + c266 + c267 + c44 * c273;
            const double c275 = c190 + ( c117 * c139 + c47 * c233 + c139 * c117 + c32 * c274)  / c48;
            const double c276 = c106 * c145 + c217;
            const double c277 = c29 * c220 * c142;
            const double c278 = 1.9999999999999998 / c111;
            const double c279 = c278 - c223 / c225;
            const double c280 = c29 * c227 * c144;
            const double c281 =  - ( c278 + c229 / c225) ;
            const double c282 = c112 * c277 + c109 * c279 + c115 * c280 + c113 * c281;
            const double c283 = c276 + c218 + c27 * c282;
            const double c284 = c133 * c149 + c266;
            const double c285 = 3 * c268 * c148;
            const double c286 = 2 / c111 - c270 / c225;
            const double c287 = 4 * ( c137 * c285 + c135 * c286) ;
            const double c288 = c284 + c267 + c44 * c287;
            const double c289 = c190 + ( c117 * c150 + c47 * c283 + c139 * c146 + c32 * c288)  / c48;
            const double c290 =  - c222 * c141;
            const double c291 = c290 / c225;
            const double c292 =  - c222 * c143;
            const double c293 = c292 / c225;
            const double c294 = c142 * c277 + c109 * c291 + c144 * c280 + c113 * c293;
            const double c295 = c276 + c145 * c106 + c27 * c294;
            const double c296 =  - c222 * c147;
            const double c297 = c296 / c225;
            const double c298 = 4 * ( c148 * c285 + c135 * c297) ;
            const double c299 = c284 + c149 * c133 + c44 * c298;
            const double c300 = c190 + ( c146 * c150 + c47 * c295 + c150 * c146 + c32 * c299)  / c48;
            if (rhoa >= eps)
                result.d2e_drara = c140 + c140 + c1 * c275;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c151 + c140 + c1 * c289;
            if (rhob >= eps)
                result.d2e_drbrb = c151 + c151 + c1 * c300;


            if (n < 3)
                return result;

            // Third derivatives

            const double c301 = c154 * c158 + c77 * c4 * ( c77 * c72 * c152 * std::pow(c3, c152 - 1) * c77 + c153 * c158)  + c158 * c154 + c73 * ( (  - c75 * 2 * std::pow(c74, 2))  / c157 - ( 2 * c76 * c155 * c156)  / std::pow(c157, 2)) ;
            const double c302 = c80 * c159;
            const double c303 = c78 * c164 + c302;
            const double c304 = c84 * c159;
            const double c305 = c301 / c10 - c304 / c162 - ( ( c78 * c172 + c304)  / c162 - ( 2 * c10 * c84 * c161)  / std::pow(c162, 2)) ;
            const double c306 = c301 + 0.13072e2 * c305;
            const double c307 = c166 * c165;
            const double c308 = 2 * ( std::pow(c80, 2) + c7 * c164) ;
            const double c309 = 2 * c82 * c166;
            const double c310 = std::pow(c168, 2);
            const double c311 = c83 * c169;
            const double c312 = 2 * c305;
            const double c313 = c174 * c173;
            const double c314 = std::pow(c84, 2);
            const double c315 = c178 * c177;
            const double c316 = ( (  - c9 * c312)  / c86 - c313 / c176 - ( ( c85 * 2 * ( c314 + c11 * c172)  + c313)  / c176 - ( 2 * c86 * c174 * c175)  / std::pow(c176, 2)) )  / c88 - c315 / c180 - ( ( c87 * 2 * ( std::pow(c87, 2) + c12 * c177)  + c315)  / c180 - ( 2 * c88 * c178 * c179)  / std::pow(c180, 2)) ;
            const double c317 = 2 * c79 * c163;
            const double c318 = c163 * c79;
            const double c319 = c80 * c183;
            const double c320 = c90 * c164 + c319;
            const double c321 = c166 * c185;
            const double c322 = c92 * c187;
            const double c323 = 0.0310907 * ( ( c301 / c7 - c302 / c82 - ( c303 / c82 - ( c166 * c160)  / c168)  - ( ( c164 * c78 + c5 * c306 + c303)  / c82 - c307 / c168 - ( ( c81 * c308 + c307)  / c168 - ( c309 * c167)  / c310) ) )  / c8 - c311 / c171 - ( ( 2 * c311)  / c171 - ( 2 * c8 * c83 * c170)  / std::pow(c171, 2))  + ( 0.26144e2 * c316)  / c9 - ( -5.350186592 * ( ( ( 2 * ( c317 + c318 + c14 * c305) )  / c7 - c319 / c82 - ( c320 / c82 - ( c166 * c184)  / c168)  - ( ( c164 * c90 + c15 * c306 + c320)  / c82 - c321 / c168 - ( ( c91 * c308 + c321)  / c168 - ( c309 * c186)  / c310) ) )  / c16 - c322 / c189 - ( ( 2 * c322)  / c189 - ( 2 * c16 * c92 * c188)  / std::pow(c189, 2))  + ( 0.24506856e2 * c316)  / c9) )  / 37.537128437796) ;
            const double c324 = c139 * c233;
            const double c325 = c117 * c274;
            const double c326 = c116 * c216;
            const double c327 = c106 * c232;
            const double c328 = c95 * c191;
            const double c329 = c94 * c193 + c328;
            const double c330 = c301 + 1.06835 * c305;
            const double c331 = c195 * c194;
            const double c332 = 2 * ( std::pow(c95, 2) + c20 * c193) ;
            const double c333 = 2 * c97 * c195;
            const double c334 = std::pow(c197, 2);
            const double c335 = c98 * c198;
            const double c336 = c202 * c201;
            const double c337 = c206 * c205;
            const double c338 = ( (  - c22 * c312)  / c100 - c336 / c204 - ( ( c99 * 2 * ( c314 + c23 * c172)  + c336)  / c204 - ( 2 * c100 * c202 * c203)  / std::pow(c204, 2)) )  / c102 - c337 / c208 - ( ( c101 * 2 * ( std::pow(c101, 2) + c24 * c205)  + c337)  / c208 - ( 2 * c102 * c206 * c207)  / std::pow(c208, 2)) ;
            const double c339 = c95 * c159;
            const double c340 = c78 * c193 + c339;
            const double c341 = c195 * c211;
            const double c342 = c105 * c213;
            const double c343 = ( -0.2439513124 * ( ( ( 2 * ( c317 + c318 + c18 * c305) )  / c20 - c328 / c97 - ( c329 / c97 - ( c195 * c192)  / c197)  - ( ( c193 * c94 + c19 * c330 + c329)  / c97 - c331 / c197 - ( ( c96 * c332 + c331)  / c197 - ( c333 * c196)  / c334) ) )  / c21 - c335 / c200 - ( ( 2 * c335)  / c200 - ( 2 * c21 * c98 * c199)  / std::pow(c200, 2))  + ( 1.223324 * c338)  / c22) )  / 11.289489669936 - ( ( c301 / c20 - c339 / c97 - ( c340 / c97 - ( c195 * c210)  / c197)  - ( ( c193 * c78 + c5 * c330 + c340)  / c97 - c341 / c197 - ( ( c104 * c332 + c341)  / c197 - ( c333 * c212)  / c334) ) )  / c26 - c342 / c215 - ( ( 2 * c342)  / c215 - ( 2 * c26 * c105 * c214)  / std::pow(c215, 2))  + ( 2.1367 * c338)  / c22) ;
            const double c344 = c31 * c343;
            const double c345 = c232 * c106;
            const double c346 = c219 - 1;
            const double c347 = c219 * std::pow(c28, c346);
            const double c348 = 2 * c110;
            const double c349 = 2 * c111 * c222;
            const double c350 = std::pow(c225, 2);
            const double c351 = ( c349 * c224)  / c350;
            const double c352 = c219 * std::pow(c30, c346);
            const double c353 = 2 * c114;
            const double c354 = ( c349 * c230)  / c350;
            const double c355 = c138 * c265;
            const double c356 = c133 * c273;
            const double c357 = c118 * c159;
            const double c358 = c78 * c235 + c357;
            const double c359 = c301 + 0.201231e2 * c305;
            const double c360 = c237 * c236;
            const double c361 = 2 * ( std::pow(c118, 2) + c33 * c235) ;
            const double c362 = 2 * c120 * c237;
            const double c363 = std::pow(c239, 2);
            const double c364 = c121 * c240;
            const double c365 = c244 * c243;
            const double c366 = c248 * c247;
            const double c367 = ( (  - c35 * c312)  / c123 - c365 / c246 - ( ( c122 * 2 * ( c314 + c36 * c172)  + c365)  / c246 - ( 2 * c123 * c244 * c245)  / std::pow(c246, 2)) )  / c125 - c366 / c250 - ( ( c124 * 2 * ( std::pow(c124, 2) + c37 * c247)  + c366)  / c250 - ( 2 * c125 * c248 * c249)  / std::pow(c250, 2)) ;
            const double c368 = c118 * c252;
            const double c369 = c127 * c235 + c368;
            const double c370 = c237 * c254;
            const double c371 = c129 * c256;
            const double c372 = c106 * c259;
            const double c373 = c130 * c216 + c372;
            const double c374 = c262 * c261;
            const double c375 = c46 * ( ( 1.7099209341613653 * c42 * ( 0.01554535 * ( ( c301 / c33 - c357 / c120 - ( c358 / c120 - ( c237 * c234)  / c239)  - ( ( c235 * c78 + c5 * c359 + c358)  / c120 - c360 / c239 - ( ( c119 * c361 + c360)  / c239 - ( c362 * c238)  / c363) ) )  / c34 - c364 / c242 - ( ( 2 * c364)  / c242 - ( 2 * c34 * c121 * c241)  / std::pow(c242, 2))  + ( 0.402462e2 * c367)  / c35 - ( -0.149573794914e2 * ( ( ( 2 * ( c317 + c318 + c39 * c305) )  / c33 - c368 / c120 - ( c369 / c120 - ( c237 * c253)  / c239)  - ( ( c235 * c127 + c40 * c359 + c369)  / c120 - c370 / c239 - ( ( c128 * c361 + c370)  / c239 - ( c362 * c255)  / c363) ) )  / c41 - c371 / c258 - ( ( 2 * c371)  / c258 - ( 2 * c41 * c129 * c257)  / std::pow(c258, 2))  + ( 0.37273024e2 * c367)  / c35) )  / 0.87173106479036e2)  - c323) )  / c27 - c372 / c132 - ( c373 / c132 - ( c262 * c260)  / c264)  - ( ( c216 * c130 + c43 * c343 + c373)  / c132 - c374 / c264 - ( ( c131 * 2 * ( std::pow(c106, 2) + c27 * c216)  + c374)  / c264 - ( 2 * c132 * c262 * c263)  / std::pow(c264, 2)) ) ) ;
            const double c376 = c273 * c133;
            const double c377 = 2 * c136;
            const double c378 = ( c349 * c271)  / c350;
            const double c379 = c139 * c283;
            const double c380 = c117 * c288;
            const double c381 = c106 * c282;
            const double c382 = c216 * c145 + c344;
            const double c383 = c381 + c326;
            const double c384 = c108 * c347 * c142;
            const double c385 = 1.9999999999999998 * c222;
            const double c386 = c348 + c385;
            const double c387 = c108 * c352 * c144;
            const double c388 = c353 - c385;
            const double c389 = c133 * c287;
            const double c390 = c265 * c149 + c375;
            const double c391 = c389 + c355;
            const double c392 = 2 * c45 * c148;
            const double c393 = c377 + 2 * c222;
            const double c394 = c145 * c216;
            const double c395 = c106 * c294;
            const double c396 = c394 + c395 + c382;
            const double c397 = c29 * ( c142 * c384 + c220 * c291) ;
            const double c398 = ( -1.9999999999999998 * c222)  / c225;
            const double c399 = c29 * ( c144 * c387 + c227 * c293) ;
            const double c400 = c149 * c265;
            const double c401 = c133 * c298;
            const double c402 = c400 + c401 + c390;
            const double c403 = 3 * ( c148 * c392 + c268 * c297) ;
            const double c404 = c150 * c295;
            const double c405 = c146 * c299;
            if (rhoa >= eps)
                result.d3e_drarara = c275 + c275 + c275 + c1 * ( c323 + ( c324 + c325 + c233 * c139 + c47 * ( c326 + c327 + c216 * c116 + c344 + c327 + c326 + c345 + c27 * ( c221 * c226 + c112 * c29 * ( c112 * c108 * c347 * c112 + c220 * c226)  + c226 * c221 + c109 * ( (  - c348)  / c225 - c351)  + c228 * c231 + c115 * c29 * ( c115 * c108 * c352 * c115 + c227 * c231)  + c231 * c228 + c113 * ( (  - c353)  / c225 - c354) ) )  + c325 + c324 + c274 * c117 + c32 * ( c355 + c356 + c265 * c138 + c375 + c356 + c355 + c376 + c44 * 4 * ( c269 * c272 + c137 * 3 * ( c137 * 2 * c45 * c137 + c268 * c272)  + c272 * c269 + c135 * ( (  - c377)  / c225 - c378) ) ) )  / c48) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c289 + c289 + c275 + c1 * ( c323 + ( c379 + c380 + c233 * c150 + c47 * ( c326 + c381 + c382 + c383 + c345 + c27 * ( c221 * c279 + c112 * c29 * ( c112 * c384 + c220 * c279)  + c226 * c277 + c109 * ( (  - c386)  / c225 - c351)  + c228 * c281 + c115 * c29 * ( c115 * c387 + c227 * c281)  + c231 * c280 + c113 * ( (  - c388)  / c225 - c354) ) )  + c380 + c379 + c274 * c146 + c32 * ( c355 + c389 + c390 + c391 + c376 + c44 * 4 * ( c269 * c286 + c137 * 3 * ( c137 * c392 + c268 * c286)  + c272 * c285 + c135 * ( (  - c393)  / c225 - c378) ) ) )  / c48) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c300 + c289 + c289 + c1 * ( c323 + ( c150 * c283 + c117 * c299 + c283 * c150 + c47 * ( c396 + c383 + c282 * c106 + c27 * ( c277 * c279 + c112 * c397 + c279 * c277 + c109 * ( c398 - ( c386 / c225 - ( c349 * c223)  / c350) )  + c280 * c281 + c115 * c399 + c281 * c280 + c113 * (  - ( c398 + c388 / c225 - ( c349 * c229)  / c350) ) ) )  + c146 * c288 + c139 * c295 + c288 * c146 + c32 * ( c402 + c391 + c287 * c133 + c44 * 4 * ( c285 * c286 + c137 * c403 + c286 * c285 + c135 * ( ( -2 * c222)  / c225 - ( c393 / c225 - ( c349 * c270)  / c350) ) ) ) )  / c48) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c300 + c300 + c300 + c1 * ( c323 + ( c404 + c405 + c295 * c150 + c47 * ( c396 + c395 + c394 + c294 * c106 + c27 * ( c277 * c291 + c142 * c397 + c291 * c277 + c109 * ( (  - 2 * c141)  / c225 - ( c349 * c290)  / c350)  + c280 * c293 + c144 * c399 + c293 * c280 + c113 * ( (  - 2 * c143)  / c225 - ( c349 * c292)  / c350) ) )  + c405 + c404 + c299 * c146 + c32 * ( c402 + c401 + c400 + c298 * c133 + c44 * 4 * ( c285 * c297 + c148 * c403 + c297 * c285 + c135 * ( (  - 2 * c147)  / c225 - ( c349 * c296)  / c350) ) ) )  / c48) ;


            return result;
        }
    }
}

