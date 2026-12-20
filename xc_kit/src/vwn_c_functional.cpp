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
            const double c2 = std::sqrt(0.378469910464e2);
            const double c3 = 4. * Pi * c1;
            const double c4 = 3. / c3;
            const double c5 = 1. / 3.;
            const double c6 = std::pow(c4, c5);
            const double c7 = std::sqrt(c6);
            const double c8 = 2 * c7;
            const double c9 = c8 + 3.72744;
            const double c10 = c2 / c9;
            const double c11 = std::atan(c10);
            const double c12 = 3.72744 * c7 + 12.9352;
            const double c13 = c12 / c6;
            const double c14 = std::log1p(c13);
            const double c15 = 0.10498 / c7;
            const double c16 = 0.03109070000 * ( ( 7.45488 * c11)  / c2 - c14 - ( -0.3913066512 * ( 2 * std::log1p(c15) - c14 + ( 7.03496 * c11)  / c2) )  / 12.5549141492) ;
            const double c17 = 0.0047584 / c7;
            const double c18 = 1.13107 * c7 + 13.0045;
            const double c19 = c18 / c6;
            const double c20 = std::log1p(c19);
            const double c21 = std::sqrt(0.507386806551e2);
            const double c22 = c8 + 1.13107;
            const double c23 = c21 / c22;
            const double c24 = std::atan(c23);
            const double c25 = ( -0.005382083488 * ( 2 * std::log1p(c17) - c20 + ( 2.2431064 * c24)  / c21) )  / 12.99914055888256 - ( ( 2.26214 * c24)  / c21 - c20) ;
            const double c26 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c27 = 4. / 3.;
            const double c28 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c29 = std::pow(c26, c27) + std::pow(c28, c27) - 2.;
            const double c30 = c25 * c29;
            const double c31 = std::sqrt(0.223816694236e2);
            const double c32 = c8 + 7.06042;
            const double c33 = c31 / c32;
            const double c34 = std::atan(c33);
            const double c35 = 7.06042 * c7 + 18.0578;
            const double c36 = c35 / c6;
            const double c37 = std::log1p(c36);
            const double c38 = 0.325 / c7;
            const double c39 = 6. * std::pow(Pi, 2);
            const double c40 = 1.7099209341613653 * ( 0.01554535000 * ( ( 0.1412084e2 * c34)  / c31 - c37 - ( -2.2946365 * ( 2 * std::log1p(c38) - c37 + ( 0.1282084e2 * c34)  / c31) )  / 15.8687885)  - c16)  * c39;
            const double c41 = c40 / c25 - 1;
            const double c42 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c43 = std::pow(c42, 4);
            const double c44 = c41 * c43 + 1;
            const double c45 = 3.4198418683227306 * ( std::pow(2., c5) - 1.)  * c39;
            const double c46 = c16 + ( c30 * c44)  / c45;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c46;
            if (rhoa < eps) {
                const double c47 = std::pow(3. / ( 4. * Pi * rhob) , c5);
                const double c48 = std::sqrt(c47);
                const double c49 = 2 * c48;
                const double c50 = std::atan(c2 / ( c49 + 3.72744) );
                const double c51 = std::log1p(( 3.72744 * c48 + 12.9352)  / c47);
                const double c52 = 0.03109070000 * ( ( 7.45488 * c50)  / c2 - c51 - ( -0.3913066512 * ( 2 * std::log1p(0.10498 / c48) - c51 + ( 7.03496 * c50)  / c2) )  / 12.5549141492) ;
                const double c53 = std::log1p(( 1.13107 * c48 + 13.0045)  / c47);
                const double c54 = std::atan(c21 / ( c49 + 1.13107) );
                const double c55 = ( -0.005382083488 * ( 2 * std::log1p(0.0047584 / c48) - c53 + ( 2.2431064 * c54)  / c21) )  / 12.99914055888256 - ( ( 2.26214 * c54)  / c21 - c53) ;
                const double c56 = std::atan(c31 / ( c49 + 7.06042) );
                const double c57 = std::log1p(( 7.06042 * c48 + 18.0578)  / c47);
                result.e = rhob * ( c52 + ( c55 * ( std::pow(( 0.1e-15 * rhob + 0.)  / rhob, c27) + std::pow(( 1.9999999999999999 * rhob + 0.)  / rhob, c27) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( ( 0.1412084e2 * c56)  / c31 - c57 - ( -2.2946365 * ( 2 * std::log1p(0.325 / c48) - c57 + ( 0.1282084e2 * c56)  / c31) )  / 15.8687885)  - c52)  * c39)  / c55 - 1)  * std::pow((  - rhob)  / rhob, 4) + 1) )  / c45) ;
            }
            if (rhob < eps) {
                const double c58 = std::pow(3. / ( 4. * Pi * rhoa) , c5);
                const double c59 = std::sqrt(c58);
                const double c60 = 2 * c59;
                const double c61 = std::atan(c2 / ( c60 + 3.72744) );
                const double c62 = std::log1p(( 3.72744 * c59 + 12.9352)  / c58);
                const double c63 = 0.03109070000 * ( ( 7.45488 * c61)  / c2 - c62 - ( -0.3913066512 * ( 2 * std::log1p(0.10498 / c59) - c62 + ( 7.03496 * c61)  / c2) )  / 12.5549141492) ;
                const double c64 = std::log1p(( 1.13107 * c59 + 13.0045)  / c58);
                const double c65 = std::atan(c21 / ( c60 + 1.13107) );
                const double c66 = ( -0.005382083488 * ( 2 * std::log1p(0.0047584 / c59) - c64 + ( 2.2431064 * c65)  / c21) )  / 12.99914055888256 - ( ( 2.26214 * c65)  / c21 - c64) ;
                const double c67 = std::atan(c31 / ( c60 + 7.06042) );
                const double c68 = std::log1p(( 7.06042 * c59 + 18.0578)  / c58);
                result.e = rhoa * ( c63 + ( c66 * ( std::pow(( 1.9999999999999999 * rhoa + 0.)  / rhoa, c27) + std::pow(( 0.1e-15 * rhoa + 0.)  / rhoa, c27) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( ( 0.1412084e2 * c67)  / c31 - c68 - ( -2.2946365 * ( 2 * std::log1p(0.325 / c59) - c68 + ( 0.1282084e2 * c67)  / c31) )  / 15.8687885)  - c63)  * c39)  / c66 - 1)  * std::pow(1, 4) + 1) )  / c45) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c69 = c5 - 1;
            const double c70 = c5 * std::pow(c4, c69);
            const double c71 = 4. * Pi;
            const double c72 = -3. * c71;
            const double c73 = std::pow(c3, 2);
            const double c74 = c72 / c73;
            const double c75 = c70 * c74;
            const double c76 = c75 / c8;
            const double c77 = 2 * c76;
            const double c78 =  - c77 * c2;
            const double c79 = std::pow(c9, 2);
            const double c80 = c78 / c79;
            const double c81 = std::pow(c10, 2) + 1;
            const double c82 = c80 / c81;
            const double c83 = 3.72744 * c76;
            const double c84 = c75 * c12;
            const double c85 = std::pow(c6, 2);
            const double c86 = c83 / c6 - c84 / c85;
            const double c87 = c13 + 1;
            const double c88 = c86 / c87;
            const double c89 = -0.10498 * c76;
            const double c90 = std::pow(c7, 2);
            const double c91 = c89 / c90;
            const double c92 = c15 + 1;
            const double c93 = 0.0310907 * ( ( 7.45488 * c82)  / c2 - c88 - ( -0.3913066512 * ( 2 * c91 / c92 - c88 + ( 7.03496 * c82)  / c2) )  / 12.5549141492) ;
            const double c94 = -0.0047584 * c76;
            const double c95 = c94 / c90;
            const double c96 = c17 + 1;
            const double c97 = 1.13107 * c76;
            const double c98 = c75 * c18;
            const double c99 = c97 / c6 - c98 / c85;
            const double c100 = c19 + 1;
            const double c101 = c99 / c100;
            const double c102 =  - c77 * c21;
            const double c103 = std::pow(c22, 2);
            const double c104 = c102 / c103;
            const double c105 = std::pow(c23, 2) + 1;
            const double c106 = c104 / c105;
            const double c107 = ( -0.005382083488 * ( 2 * c95 / c96 - c101 + ( 2.2431064 * c106)  / c21) )  / 12.99914055888256 - ( ( 2.26214 * c106)  / c21 - c101) ;
            const double c108 = c29 * c107;
            const double c109 = c27 - 1;
            const double c110 = c27 * std::pow(c26, c109);
            const double c111 = 1.9999999999999998 * rhob;
            const double c112 = std::pow(c1, 2);
            const double c113 = c111 / c112;
            const double c114 = c27 * std::pow(c28, c109);
            const double c115 = -1.9999999999999998 * rhob;
            const double c116 = c115 / c112;
            const double c117 = c110 * c113 + c114 * c116;
            const double c118 = c108 + c25 * c117;
            const double c119 =  - c77 * c31;
            const double c120 = std::pow(c32, 2);
            const double c121 = c119 / c120;
            const double c122 = std::pow(c33, 2) + 1;
            const double c123 = c121 / c122;
            const double c124 = 7.06042 * c76;
            const double c125 = c75 * c35;
            const double c126 = c124 / c6 - c125 / c85;
            const double c127 = c36 + 1;
            const double c128 = c126 / c127;
            const double c129 = -0.325 * c76;
            const double c130 = c129 / c90;
            const double c131 = c38 + 1;
            const double c132 = 1.7099209341613653 * c39 * ( 0.01554535 * ( ( 0.1412084e2 * c123)  / c31 - c128 - ( -2.2946365 * ( 2 * c130 / c131 - c128 + ( 0.1282084e2 * c123)  / c31) )  / 15.8687885)  - c93) ;
            const double c133 = c107 * c40;
            const double c134 = std::pow(c25, 2);
            const double c135 = c132 / c25 - c133 / c134;
            const double c136 = c43 * c135;
            const double c137 = std::pow(c42, 3);
            const double c138 = 2 * rhob;
            const double c139 = c138 / c112;
            const double c140 = 4 * c137 * c139;
            const double c141 = c136 + c41 * c140;
            const double c142 = c93 + ( c44 * c118 + c30 * c141)  / c45;
            const double c143 = -1.9999999999999998 * rhoa;
            const double c144 = c143 / c112;
            const double c145 = 1.9999999999999998 * rhoa;
            const double c146 = c145 / c112;
            const double c147 = c110 * c144 + c114 * c146;
            const double c148 = c108 + c25 * c147;
            const double c149 = -2 * rhoa;
            const double c150 = c149 / c112;
            const double c151 = 4 * c137 * c150;
            const double c152 = c136 + c41 * c151;
            const double c153 = c93 + ( c44 * c148 + c30 * c152)  / c45;
            if (rhoa >= eps)
                result.de_dra = c46 + c1 * c142;
            if (rhob >= eps)
                result.de_drb = c46 + c1 * c153;


            if (n < 2)
                return result;

            // Second derivatives

            const double c154 = c69 - 1;
            const double c155 = c69 * std::pow(c4, c154);
            const double c156 = c5 * c155 * c74;
            const double c157 = 2 * c3 * c71;
            const double c158 =  - c157 * c72;
            const double c159 = std::pow(c73, 2);
            const double c160 = c158 / c159;
            const double c161 = c74 * c156 + c70 * c160;
            const double c162 = c77 * c75;
            const double c163 = std::pow(c8, 2);
            const double c164 = c161 / c8 - c162 / c163;
            const double c165 = 2 * c164;
            const double c166 =  - c2 * c165;
            const double c167 = 2 * c9 * c77;
            const double c168 = c167 * c78;
            const double c169 = std::pow(c79, 2);
            const double c170 = c166 / c79 - c168 / c169;
            const double c171 = 2 * c10 * c80;
            const double c172 = c171 * c80;
            const double c173 = std::pow(c81, 2);
            const double c174 = c170 / c81 - c172 / c173;
            const double c175 = 3.72744 * c164;
            const double c176 = c75 * c83;
            const double c177 = c12 * c161 + c176;
            const double c178 = 2 * c6 * c75;
            const double c179 = c178 * c84;
            const double c180 = std::pow(c85, 2);
            const double c181 = c175 / c6 - c176 / c85 - ( c177 / c85 - c179 / c180) ;
            const double c182 = std::pow(c86, 2);
            const double c183 = std::pow(c87, 2);
            const double c184 = c181 / c87 - c182 / c183;
            const double c185 = -0.10498 * c164;
            const double c186 = 2 * c7 * c76;
            const double c187 = c186 * c89;
            const double c188 = std::pow(c90, 2);
            const double c189 = c185 / c90 - c187 / c188;
            const double c190 = std::pow(c91, 2);
            const double c191 = std::pow(c92, 2);
            const double c192 = 0.0310907 * ( ( 7.45488 * c174)  / c2 - c184 - ( -0.3913066512 * ( 2 * ( c189 / c92 - c190 / c191)  - c184 + ( 7.03496 * c174)  / c2) )  / 12.5549141492) ;
            const double c193 = -0.0047584 * c164;
            const double c194 = c186 * c94;
            const double c195 = c193 / c90 - c194 / c188;
            const double c196 = std::pow(c95, 2);
            const double c197 = std::pow(c96, 2);
            const double c198 = 1.13107 * c164;
            const double c199 = c75 * c97;
            const double c200 = c18 * c161 + c199;
            const double c201 = c178 * c98;
            const double c202 = c198 / c6 - c199 / c85 - ( c200 / c85 - c201 / c180) ;
            const double c203 = std::pow(c99, 2);
            const double c204 = std::pow(c100, 2);
            const double c205 = c202 / c100 - c203 / c204;
            const double c206 =  - c21 * c165;
            const double c207 = 2 * c22 * c77;
            const double c208 = c207 * c102;
            const double c209 = std::pow(c103, 2);
            const double c210 = c206 / c103 - c208 / c209;
            const double c211 = 2 * c23 * c104;
            const double c212 = c211 * c104;
            const double c213 = std::pow(c105, 2);
            const double c214 = c210 / c105 - c212 / c213;
            const double c215 = ( -0.005382083488 * ( 2 * ( c195 / c96 - c196 / c197)  - c205 + ( 2.2431064 * c214)  / c21) )  / 12.99914055888256 - ( ( 2.26214 * c214)  / c21 - c205) ;
            const double c216 = c29 * c215;
            const double c217 = c117 * c107;
            const double c218 = c109 - 1;
            const double c219 = c109 * std::pow(c26, c218);
            const double c220 = c27 * c219 * c113;
            const double c221 = 2 * c1;
            const double c222 = c221 * c111;
            const double c223 =  - c222;
            const double c224 = std::pow(c112, 2);
            const double c225 = c223 / c224;
            const double c226 = c109 * std::pow(c28, c218);
            const double c227 = c27 * c226 * c116;
            const double c228 = c221 * c115;
            const double c229 =  - c228;
            const double c230 = c229 / c224;
            const double c231 = c113 * c220 + c110 * c225 + c116 * c227 + c114 * c230;
            const double c232 = c107 * c117 + c216 + c217 + c25 * c231;
            const double c233 =  - c31 * c165;
            const double c234 = 2 * c32 * c77;
            const double c235 = c234 * c119;
            const double c236 = std::pow(c120, 2);
            const double c237 = c233 / c120 - c235 / c236;
            const double c238 = 2 * c33 * c121;
            const double c239 = c238 * c121;
            const double c240 = std::pow(c122, 2);
            const double c241 = c237 / c122 - c239 / c240;
            const double c242 = 7.06042 * c164;
            const double c243 = c75 * c124;
            const double c244 = c35 * c161 + c243;
            const double c245 = c178 * c125;
            const double c246 = c242 / c6 - c243 / c85 - ( c244 / c85 - c245 / c180) ;
            const double c247 = std::pow(c126, 2);
            const double c248 = std::pow(c127, 2);
            const double c249 = c246 / c127 - c247 / c248;
            const double c250 = -0.325 * c164;
            const double c251 = c186 * c129;
            const double c252 = c250 / c90 - c251 / c188;
            const double c253 = std::pow(c130, 2);
            const double c254 = std::pow(c131, 2);
            const double c255 = 1.7099209341613653 * c39 * ( 0.01554535 * ( ( 0.1412084e2 * c241)  / c31 - c249 - ( -2.2946365 * ( 2 * ( c252 / c131 - c253 / c254)  - c249 + ( 0.1282084e2 * c241)  / c31) )  / 15.8687885)  - c192) ;
            const double c256 = c107 * c132;
            const double c257 = c40 * c215 + c256;
            const double c258 = 2 * c25 * c107;
            const double c259 = c258 * c133;
            const double c260 = std::pow(c134, 2);
            const double c261 = c255 / c25 - c256 / c134 - ( c257 / c134 - c259 / c260) ;
            const double c262 = c43 * c261;
            const double c263 = c140 * c135;
            const double c264 = std::pow(c42, 2);
            const double c265 = 3 * c264 * c139;
            const double c266 = c221 * c138;
            const double c267 =  - c266;
            const double c268 = c267 / c224;
            const double c269 = 4 * ( c139 * c265 + c137 * c268) ;
            const double c270 = c135 * c140 + c262 + c263 + c41 * c269;
            const double c271 = c192 + ( c118 * c141 + c44 * c232 + c141 * c118 + c30 * c270)  / c45;
            const double c272 = c107 * c147 + c216;
            const double c273 = c27 * c219 * c144;
            const double c274 = 1.9999999999999998 / c112;
            const double c275 = c274 - c222 / c224;
            const double c276 = c27 * c226 * c146;
            const double c277 =  - ( c274 + c228 / c224) ;
            const double c278 = c113 * c273 + c110 * c275 + c116 * c276 + c114 * c277;
            const double c279 = c272 + c217 + c25 * c278;
            const double c280 = c135 * c151 + c262;
            const double c281 = 3 * c264 * c150;
            const double c282 = 2 / c112 - c266 / c224;
            const double c283 = 4 * ( c139 * c281 + c137 * c282) ;
            const double c284 = c280 + c263 + c41 * c283;
            const double c285 = c192 + ( c118 * c152 + c44 * c279 + c141 * c148 + c30 * c284)  / c45;
            const double c286 =  - c221 * c143;
            const double c287 = c286 / c224;
            const double c288 =  - c221 * c145;
            const double c289 = c288 / c224;
            const double c290 = c144 * c273 + c110 * c287 + c146 * c276 + c114 * c289;
            const double c291 = c272 + c147 * c107 + c25 * c290;
            const double c292 =  - c221 * c149;
            const double c293 = c292 / c224;
            const double c294 = 4 * ( c150 * c281 + c137 * c293) ;
            const double c295 = c280 + c151 * c135 + c41 * c294;
            const double c296 = c192 + ( c148 * c152 + c44 * c291 + c152 * c148 + c30 * c295)  / c45;
            if (rhoa >= eps)
                result.d2e_drara = c142 + c142 + c1 * c271;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c153 + c142 + c1 * c285;
            if (rhob >= eps)
                result.d2e_drbrb = c153 + c153 + c1 * c296;


            if (n < 3)
                return result;

            // Third derivatives

            const double c297 = c156 * c160 + c74 * c5 * ( c74 * c69 * c154 * std::pow(c4, c154 - 1) * c74 + c155 * c160)  + c160 * c156 + c70 * ( (  - c72 * 2 * std::pow(c71, 2))  / c159 - ( 2 * c73 * c157 * c158)  / std::pow(c159, 2)) ;
            const double c298 = c77 * c161;
            const double c299 = c297 / c8 - c298 / c163 - ( ( c75 * c165 + c298)  / c163 - ( 2 * c8 * c77 * c162)  / std::pow(c163, 2)) ;
            const double c300 = 2 * c299;
            const double c301 = c167 * c166;
            const double c302 = std::pow(c77, 2);
            const double c303 = c171 * c170;
            const double c304 = ( (  - c2 * c300)  / c79 - c301 / c169 - ( ( c78 * 2 * ( c302 + c9 * c165)  + c301)  / c169 - ( 2 * c79 * c167 * c168)  / std::pow(c169, 2)) )  / c81 - c303 / c173 - ( ( c80 * 2 * ( std::pow(c80, 2) + c10 * c170)  + c303)  / c173 - ( 2 * c81 * c171 * c172)  / std::pow(c173, 2)) ;
            const double c305 = c75 * c175;
            const double c306 = c83 * c161 + c305;
            const double c307 = c178 * c177;
            const double c308 = 2 * ( std::pow(c75, 2) + c6 * c161) ;
            const double c309 = 2 * c85 * c178;
            const double c310 = std::pow(c180, 2);
            const double c311 = c86 * c181;
            const double c312 = ( ( 3.72744 * c299)  / c6 - c305 / c85 - ( c306 / c85 - ( c178 * c176)  / c180)  - ( ( c161 * c83 + c12 * c297 + c306)  / c85 - c307 / c180 - ( ( c84 * c308 + c307)  / c180 - ( c309 * c179)  / c310) ) )  / c87 - c311 / c183 - ( ( 2 * c311)  / c183 - ( 2 * c87 * c86 * c182)  / std::pow(c183, 2)) ;
            const double c313 = c186 * c185;
            const double c314 = 2 * ( std::pow(c76, 2) + c7 * c164) ;
            const double c315 = 2 * c90 * c186;
            const double c316 = std::pow(c188, 2);
            const double c317 = c91 * c189;
            const double c318 = 0.0310907 * ( ( 7.45488 * c304)  / c2 - c312 - ( -0.3913066512 * ( 2 * ( ( ( -0.10498 * c299)  / c90 - c313 / c188 - ( ( c89 * c314 + c313)  / c188 - ( c315 * c187)  / c316) )  / c92 - c317 / c191 - ( ( 2 * c317)  / c191 - ( 2 * c92 * c91 * c190)  / std::pow(c191, 2)) )  - c312 + ( 7.03496 * c304)  / c2) )  / 12.5549141492) ;
            const double c319 = c141 * c232;
            const double c320 = c118 * c270;
            const double c321 = c117 * c215;
            const double c322 = c107 * c231;
            const double c323 = c186 * c193;
            const double c324 = c95 * c195;
            const double c325 = c75 * c198;
            const double c326 = c97 * c161 + c325;
            const double c327 = c178 * c200;
            const double c328 = c99 * c202;
            const double c329 = ( ( 1.13107 * c299)  / c6 - c325 / c85 - ( c326 / c85 - ( c178 * c199)  / c180)  - ( ( c161 * c97 + c18 * c297 + c326)  / c85 - c327 / c180 - ( ( c98 * c308 + c327)  / c180 - ( c309 * c201)  / c310) ) )  / c100 - c328 / c204 - ( ( 2 * c328)  / c204 - ( 2 * c100 * c99 * c203)  / std::pow(c204, 2)) ;
            const double c330 = c207 * c206;
            const double c331 = c211 * c210;
            const double c332 = ( (  - c21 * c300)  / c103 - c330 / c209 - ( ( c102 * 2 * ( c302 + c22 * c165)  + c330)  / c209 - ( 2 * c103 * c207 * c208)  / std::pow(c209, 2)) )  / c105 - c331 / c213 - ( ( c104 * 2 * ( std::pow(c104, 2) + c23 * c210)  + c331)  / c213 - ( 2 * c105 * c211 * c212)  / std::pow(c213, 2)) ;
            const double c333 = ( -0.005382083488 * ( 2 * ( ( ( -0.0047584 * c299)  / c90 - c323 / c188 - ( ( c94 * c314 + c323)  / c188 - ( c315 * c194)  / c316) )  / c96 - c324 / c197 - ( ( 2 * c324)  / c197 - ( 2 * c96 * c95 * c196)  / std::pow(c197, 2)) )  - c329 + ( 2.2431064 * c332)  / c21) )  / 12.99914055888256 - ( ( 2.26214 * c332)  / c21 - c329) ;
            const double c334 = c29 * c333;
            const double c335 = c231 * c107;
            const double c336 = c218 - 1;
            const double c337 = c218 * std::pow(c26, c336);
            const double c338 = 2 * c111;
            const double c339 = 2 * c112 * c221;
            const double c340 = std::pow(c224, 2);
            const double c341 = ( c339 * c223)  / c340;
            const double c342 = c218 * std::pow(c28, c336);
            const double c343 = 2 * c115;
            const double c344 = ( c339 * c229)  / c340;
            const double c345 = c140 * c261;
            const double c346 = c135 * c269;
            const double c347 = c234 * c233;
            const double c348 = c238 * c237;
            const double c349 = ( (  - c31 * c300)  / c120 - c347 / c236 - ( ( c119 * 2 * ( c302 + c32 * c165)  + c347)  / c236 - ( 2 * c120 * c234 * c235)  / std::pow(c236, 2)) )  / c122 - c348 / c240 - ( ( c121 * 2 * ( std::pow(c121, 2) + c33 * c237)  + c348)  / c240 - ( 2 * c122 * c238 * c239)  / std::pow(c240, 2)) ;
            const double c350 = c75 * c242;
            const double c351 = c124 * c161 + c350;
            const double c352 = c178 * c244;
            const double c353 = c126 * c246;
            const double c354 = ( ( 7.06042 * c299)  / c6 - c350 / c85 - ( c351 / c85 - ( c178 * c243)  / c180)  - ( ( c161 * c124 + c35 * c297 + c351)  / c85 - c352 / c180 - ( ( c125 * c308 + c352)  / c180 - ( c309 * c245)  / c310) ) )  / c127 - c353 / c248 - ( ( 2 * c353)  / c248 - ( 2 * c127 * c126 * c247)  / std::pow(c248, 2)) ;
            const double c355 = c186 * c250;
            const double c356 = c130 * c252;
            const double c357 = c107 * c255;
            const double c358 = c132 * c215 + c357;
            const double c359 = c258 * c257;
            const double c360 = c43 * ( ( 1.7099209341613653 * c39 * ( 0.01554535 * ( ( 0.1412084e2 * c349)  / c31 - c354 - ( -2.2946365 * ( 2 * ( ( ( -0.325 * c299)  / c90 - c355 / c188 - ( ( c129 * c314 + c355)  / c188 - ( c315 * c251)  / c316) )  / c131 - c356 / c254 - ( ( 2 * c356)  / c254 - ( 2 * c131 * c130 * c253)  / std::pow(c254, 2)) )  - c354 + ( 0.1282084e2 * c349)  / c31) )  / 15.8687885)  - c318) )  / c25 - c357 / c134 - ( c358 / c134 - ( c258 * c256)  / c260)  - ( ( c215 * c132 + c40 * c333 + c358)  / c134 - c359 / c260 - ( ( c133 * 2 * ( std::pow(c107, 2) + c25 * c215)  + c359)  / c260 - ( 2 * c134 * c258 * c259)  / std::pow(c260, 2)) ) ) ;
            const double c361 = c269 * c135;
            const double c362 = 2 * c138;
            const double c363 = ( c339 * c267)  / c340;
            const double c364 = c141 * c279;
            const double c365 = c118 * c284;
            const double c366 = c107 * c278;
            const double c367 = c215 * c147 + c334;
            const double c368 = c366 + c321;
            const double c369 = c109 * c337 * c144;
            const double c370 = 1.9999999999999998 * c221;
            const double c371 = c338 + c370;
            const double c372 = c109 * c342 * c146;
            const double c373 = c343 - c370;
            const double c374 = c135 * c283;
            const double c375 = c261 * c151 + c360;
            const double c376 = c374 + c345;
            const double c377 = 2 * c42 * c150;
            const double c378 = c362 + 2 * c221;
            const double c379 = c147 * c215;
            const double c380 = c107 * c290;
            const double c381 = c379 + c380 + c367;
            const double c382 = c27 * ( c144 * c369 + c219 * c287) ;
            const double c383 = ( -1.9999999999999998 * c221)  / c224;
            const double c384 = c27 * ( c146 * c372 + c226 * c289) ;
            const double c385 = c151 * c261;
            const double c386 = c135 * c294;
            const double c387 = c385 + c386 + c375;
            const double c388 = 3 * ( c150 * c377 + c264 * c293) ;
            const double c389 = c152 * c291;
            const double c390 = c148 * c295;
            if (rhoa >= eps)
                result.d3e_drarara = c271 + c271 + c271 + c1 * ( c318 + ( c319 + c320 + c232 * c141 + c44 * ( c321 + c322 + c215 * c117 + c334 + c322 + c321 + c335 + c25 * ( c220 * c225 + c113 * c27 * ( c113 * c109 * c337 * c113 + c219 * c225)  + c225 * c220 + c110 * ( (  - c338)  / c224 - c341)  + c227 * c230 + c116 * c27 * ( c116 * c109 * c342 * c116 + c226 * c230)  + c230 * c227 + c114 * ( (  - c343)  / c224 - c344) ) )  + c320 + c319 + c270 * c118 + c30 * ( c345 + c346 + c261 * c140 + c360 + c346 + c345 + c361 + c41 * 4 * ( c265 * c268 + c139 * 3 * ( c139 * 2 * c42 * c139 + c264 * c268)  + c268 * c265 + c137 * ( (  - c362)  / c224 - c363) ) ) )  / c45) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c285 + c285 + c271 + c1 * ( c318 + ( c364 + c365 + c232 * c152 + c44 * ( c321 + c366 + c367 + c368 + c335 + c25 * ( c220 * c275 + c113 * c27 * ( c113 * c369 + c219 * c275)  + c225 * c273 + c110 * ( (  - c371)  / c224 - c341)  + c227 * c277 + c116 * c27 * ( c116 * c372 + c226 * c277)  + c230 * c276 + c114 * ( (  - c373)  / c224 - c344) ) )  + c365 + c364 + c270 * c148 + c30 * ( c345 + c374 + c375 + c376 + c361 + c41 * 4 * ( c265 * c282 + c139 * 3 * ( c139 * c377 + c264 * c282)  + c268 * c281 + c137 * ( (  - c378)  / c224 - c363) ) ) )  / c45) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c296 + c285 + c285 + c1 * ( c318 + ( c152 * c279 + c118 * c295 + c279 * c152 + c44 * ( c381 + c368 + c278 * c107 + c25 * ( c273 * c275 + c113 * c382 + c275 * c273 + c110 * ( c383 - ( c371 / c224 - ( c339 * c222)  / c340) )  + c276 * c277 + c116 * c384 + c277 * c276 + c114 * (  - ( c383 + c373 / c224 - ( c339 * c228)  / c340) ) ) )  + c148 * c284 + c141 * c291 + c284 * c148 + c30 * ( c387 + c376 + c283 * c135 + c41 * 4 * ( c281 * c282 + c139 * c388 + c282 * c281 + c137 * ( ( -2 * c221)  / c224 - ( c378 / c224 - ( c339 * c266)  / c340) ) ) ) )  / c45) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c296 + c296 + c296 + c1 * ( c318 + ( c389 + c390 + c291 * c152 + c44 * ( c381 + c380 + c379 + c290 * c107 + c25 * ( c273 * c287 + c144 * c382 + c287 * c273 + c110 * ( (  - 2 * c143)  / c224 - ( c339 * c286)  / c340)  + c276 * c289 + c146 * c384 + c289 * c276 + c114 * ( (  - 2 * c145)  / c224 - ( c339 * c288)  / c340) ) )  + c390 + c389 + c295 * c148 + c30 * ( c387 + c386 + c385 + c294 * c135 + c41 * 4 * ( c281 * c293 + c150 * c388 + c293 * c281 + c137 * ( (  - 2 * c149)  / c224 - ( c339 * c292)  / c340) ) ) )  / c45) ;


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
            const double c2 = std::sqrt(0.00002016e2);
            const double c3 = 4. * Pi * c1;
            const double c4 = 3. / c3;
            const double c5 = 1. / 3.;
            const double c6 = std::pow(c4, c5);
            const double c7 = std::sqrt(c6);
            const double c8 = 2 * c7;
            const double c9 = c8 + 13.0720;
            const double c10 = c2 / c9;
            const double c11 = std::atan(c10);
            const double c12 = 13.0720 * c7 + 42.7198;
            const double c13 = c12 / c6;
            const double c14 = std::log1p(c13);
            const double c15 = 0.409286 / c7;
            const double c16 = 0.03109070000 * ( ( 0.26144e2 * c11)  / c2 - c14 - ( -0.5350186592e1 * ( 2 * std::log1p(c15) - c14 + ( 0.24506856e2 * c11)  / c2) )  / 37.537128437796) ;
            const double c17 = 0.228344 / c7;
            const double c18 = 1.06835 * c7 + 11.4813;
            const double c19 = c18 / c6;
            const double c20 = std::log1p(c19);
            const double c21 = std::sqrt(0.447838282775e2);
            const double c22 = c8 + 1.06835;
            const double c23 = c21 / c22;
            const double c24 = std::atan(c23);
            const double c25 = ( -0.2439513124 * ( 2 * std::log1p(c17) - c20 + ( 1.223324 * c24)  / c21) )  / 11.289489669936 - ( ( 2.1367 * c24)  / c21 - c20) ;
            const double c26 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c27 = 4. / 3.;
            const double c28 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c29 = std::pow(c26, c27) + std::pow(c28, c27) - 2.;
            const double c30 = c25 * c29;
            const double c31 = std::sqrt(0.0137284639e2);
            const double c32 = c8 + 20.1231;
            const double c33 = c31 / c32;
            const double c34 = std::atan(c33);
            const double c35 = 20.1231 * c7 + 101.578;
            const double c36 = c35 / c6;
            const double c37 = std::log1p(c36);
            const double c38 = 0.743294 / c7;
            const double c39 = 6. * std::pow(Pi, 2);
            const double c40 = 1.7099209341613653 * ( 0.01554535000 * ( ( 0.402462e2 * c34)  / c31 - c37 - ( -0.149573794914e2 * ( 2 * std::log1p(c38) - c37 + ( 0.37273024e2 * c34)  / c31) )  / 0.87173106479036e2)  - c16)  * c39;
            const double c41 = c40 / c25 - 1;
            const double c42 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c43 = std::pow(c42, 4);
            const double c44 = c41 * c43 + 1;
            const double c45 = 3.4198418683227306 * ( std::pow(2., c5) - 1.)  * c39;
            const double c46 = c16 + ( c30 * c44)  / c45;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c46;
            if (rhoa < eps) {
                const double c47 = std::pow(3. / ( 4. * Pi * rhob) , c5);
                const double c48 = std::sqrt(c47);
                const double c49 = 2 * c48;
                const double c50 = std::atan(c2 / ( c49 + 13.0720) );
                const double c51 = std::log1p(( 13.0720 * c48 + 42.7198)  / c47);
                const double c52 = 0.03109070000 * ( ( 0.26144e2 * c50)  / c2 - c51 - ( -0.5350186592e1 * ( 2 * std::log1p(0.409286 / c48) - c51 + ( 0.24506856e2 * c50)  / c2) )  / 37.537128437796) ;
                const double c53 = std::log1p(( 1.06835 * c48 + 11.4813)  / c47);
                const double c54 = std::atan(c21 / ( c49 + 1.06835) );
                const double c55 = ( -0.2439513124 * ( 2 * std::log1p(0.228344 / c48) - c53 + ( 1.223324 * c54)  / c21) )  / 11.289489669936 - ( ( 2.1367 * c54)  / c21 - c53) ;
                const double c56 = std::atan(c31 / ( c49 + 20.1231) );
                const double c57 = std::log1p(( 20.1231 * c48 + 101.578)  / c47);
                result.e = rhob * ( c52 + ( c55 * ( std::pow(( 0.1e-15 * rhob + 0.)  / rhob, c27) + std::pow(( 1.9999999999999999 * rhob + 0.)  / rhob, c27) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( ( 0.402462e2 * c56)  / c31 - c57 - ( -0.149573794914e2 * ( 2 * std::log1p(0.743294 / c48) - c57 + ( 0.37273024e2 * c56)  / c31) )  / 0.87173106479036e2)  - c52)  * c39)  / c55 - 1)  * std::pow((  - rhob)  / rhob, 4) + 1) )  / c45) ;
            }
            if (rhob < eps) {
                const double c58 = std::pow(3. / ( 4. * Pi * rhoa) , c5);
                const double c59 = std::sqrt(c58);
                const double c60 = 2 * c59;
                const double c61 = std::atan(c2 / ( c60 + 13.0720) );
                const double c62 = std::log1p(( 13.0720 * c59 + 42.7198)  / c58);
                const double c63 = 0.03109070000 * ( ( 0.26144e2 * c61)  / c2 - c62 - ( -0.5350186592e1 * ( 2 * std::log1p(0.409286 / c59) - c62 + ( 0.24506856e2 * c61)  / c2) )  / 37.537128437796) ;
                const double c64 = std::log1p(( 1.06835 * c59 + 11.4813)  / c58);
                const double c65 = std::atan(c21 / ( c60 + 1.06835) );
                const double c66 = ( -0.2439513124 * ( 2 * std::log1p(0.228344 / c59) - c64 + ( 1.223324 * c65)  / c21) )  / 11.289489669936 - ( ( 2.1367 * c65)  / c21 - c64) ;
                const double c67 = std::atan(c31 / ( c60 + 20.1231) );
                const double c68 = std::log1p(( 20.1231 * c59 + 101.578)  / c58);
                result.e = rhoa * ( c63 + ( c66 * ( std::pow(( 1.9999999999999999 * rhoa + 0.)  / rhoa, c27) + std::pow(( 0.1e-15 * rhoa + 0.)  / rhoa, c27) - 2.)  * ( ( ( 1.7099209341613653 * ( 0.01554535000 * ( ( 0.402462e2 * c67)  / c31 - c68 - ( -0.149573794914e2 * ( 2 * std::log1p(0.743294 / c59) - c68 + ( 0.37273024e2 * c67)  / c31) )  / 0.87173106479036e2)  - c63)  * c39)  / c66 - 1)  * std::pow(1, 4) + 1) )  / c45) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c69 = c5 - 1;
            const double c70 = c5 * std::pow(c4, c69);
            const double c71 = 4. * Pi;
            const double c72 = -3. * c71;
            const double c73 = std::pow(c3, 2);
            const double c74 = c72 / c73;
            const double c75 = c70 * c74;
            const double c76 = c75 / c8;
            const double c77 = 2 * c76;
            const double c78 =  - c77 * c2;
            const double c79 = std::pow(c9, 2);
            const double c80 = c78 / c79;
            const double c81 = std::pow(c10, 2) + 1;
            const double c82 = c80 / c81;
            const double c83 = 0.13072e2 * c76;
            const double c84 = c75 * c12;
            const double c85 = std::pow(c6, 2);
            const double c86 = c83 / c6 - c84 / c85;
            const double c87 = c13 + 1;
            const double c88 = c86 / c87;
            const double c89 = -0.409286 * c76;
            const double c90 = std::pow(c7, 2);
            const double c91 = c89 / c90;
            const double c92 = c15 + 1;
            const double c93 = 0.0310907 * ( ( 0.26144e2 * c82)  / c2 - c88 - ( -5.350186592 * ( 2 * c91 / c92 - c88 + ( 0.24506856e2 * c82)  / c2) )  / 37.537128437796) ;
            const double c94 = -0.228344 * c76;
            const double c95 = c94 / c90;
            const double c96 = c17 + 1;
            const double c97 = 1.06835 * c76;
            const double c98 = c75 * c18;
            const double c99 = c97 / c6 - c98 / c85;
            const double c100 = c19 + 1;
            const double c101 = c99 / c100;
            const double c102 =  - c77 * c21;
            const double c103 = std::pow(c22, 2);
            const double c104 = c102 / c103;
            const double c105 = std::pow(c23, 2) + 1;
            const double c106 = c104 / c105;
            const double c107 = ( -0.2439513124 * ( 2 * c95 / c96 - c101 + ( 1.223324 * c106)  / c21) )  / 11.289489669936 - ( ( 2.1367 * c106)  / c21 - c101) ;
            const double c108 = c29 * c107;
            const double c109 = c27 - 1;
            const double c110 = c27 * std::pow(c26, c109);
            const double c111 = 1.9999999999999998 * rhob;
            const double c112 = std::pow(c1, 2);
            const double c113 = c111 / c112;
            const double c114 = c27 * std::pow(c28, c109);
            const double c115 = -1.9999999999999998 * rhob;
            const double c116 = c115 / c112;
            const double c117 = c110 * c113 + c114 * c116;
            const double c118 = c108 + c25 * c117;
            const double c119 =  - c77 * c31;
            const double c120 = std::pow(c32, 2);
            const double c121 = c119 / c120;
            const double c122 = std::pow(c33, 2) + 1;
            const double c123 = c121 / c122;
            const double c124 = 0.201231e2 * c76;
            const double c125 = c75 * c35;
            const double c126 = c124 / c6 - c125 / c85;
            const double c127 = c36 + 1;
            const double c128 = c126 / c127;
            const double c129 = -0.743294 * c76;
            const double c130 = c129 / c90;
            const double c131 = c38 + 1;
            const double c132 = 1.7099209341613653 * c39 * ( 0.01554535 * ( ( 0.402462e2 * c123)  / c31 - c128 - ( -0.149573794914e2 * ( 2 * c130 / c131 - c128 + ( 0.37273024e2 * c123)  / c31) )  / 0.87173106479036e2)  - c93) ;
            const double c133 = c107 * c40;
            const double c134 = std::pow(c25, 2);
            const double c135 = c132 / c25 - c133 / c134;
            const double c136 = c43 * c135;
            const double c137 = std::pow(c42, 3);
            const double c138 = 2 * rhob;
            const double c139 = c138 / c112;
            const double c140 = 4 * c137 * c139;
            const double c141 = c136 + c41 * c140;
            const double c142 = c93 + ( c44 * c118 + c30 * c141)  / c45;
            const double c143 = -1.9999999999999998 * rhoa;
            const double c144 = c143 / c112;
            const double c145 = 1.9999999999999998 * rhoa;
            const double c146 = c145 / c112;
            const double c147 = c110 * c144 + c114 * c146;
            const double c148 = c108 + c25 * c147;
            const double c149 = -2 * rhoa;
            const double c150 = c149 / c112;
            const double c151 = 4 * c137 * c150;
            const double c152 = c136 + c41 * c151;
            const double c153 = c93 + ( c44 * c148 + c30 * c152)  / c45;
            if (rhoa >= eps)
                result.de_dra = c46 + c1 * c142;
            if (rhob >= eps)
                result.de_drb = c46 + c1 * c153;


            if (n < 2)
                return result;

            // Second derivatives

            const double c154 = c69 - 1;
            const double c155 = c69 * std::pow(c4, c154);
            const double c156 = c5 * c155 * c74;
            const double c157 = 2 * c3 * c71;
            const double c158 =  - c157 * c72;
            const double c159 = std::pow(c73, 2);
            const double c160 = c158 / c159;
            const double c161 = c74 * c156 + c70 * c160;
            const double c162 = c77 * c75;
            const double c163 = std::pow(c8, 2);
            const double c164 = c161 / c8 - c162 / c163;
            const double c165 = 2 * c164;
            const double c166 =  - c2 * c165;
            const double c167 = 2 * c9 * c77;
            const double c168 = c167 * c78;
            const double c169 = std::pow(c79, 2);
            const double c170 = c166 / c79 - c168 / c169;
            const double c171 = 2 * c10 * c80;
            const double c172 = c171 * c80;
            const double c173 = std::pow(c81, 2);
            const double c174 = c170 / c81 - c172 / c173;
            const double c175 = 0.13072e2 * c164;
            const double c176 = c75 * c83;
            const double c177 = c12 * c161 + c176;
            const double c178 = 2 * c6 * c75;
            const double c179 = c178 * c84;
            const double c180 = std::pow(c85, 2);
            const double c181 = c175 / c6 - c176 / c85 - ( c177 / c85 - c179 / c180) ;
            const double c182 = std::pow(c86, 2);
            const double c183 = std::pow(c87, 2);
            const double c184 = c181 / c87 - c182 / c183;
            const double c185 = -0.409286 * c164;
            const double c186 = 2 * c7 * c76;
            const double c187 = c186 * c89;
            const double c188 = std::pow(c90, 2);
            const double c189 = c185 / c90 - c187 / c188;
            const double c190 = std::pow(c91, 2);
            const double c191 = std::pow(c92, 2);
            const double c192 = 0.0310907 * ( ( 0.26144e2 * c174)  / c2 - c184 - ( -5.350186592 * ( 2 * ( c189 / c92 - c190 / c191)  - c184 + ( 0.24506856e2 * c174)  / c2) )  / 37.537128437796) ;
            const double c193 = -0.228344 * c164;
            const double c194 = c186 * c94;
            const double c195 = c193 / c90 - c194 / c188;
            const double c196 = std::pow(c95, 2);
            const double c197 = std::pow(c96, 2);
            const double c198 = 1.06835 * c164;
            const double c199 = c75 * c97;
            const double c200 = c18 * c161 + c199;
            const double c201 = c178 * c98;
            const double c202 = c198 / c6 - c199 / c85 - ( c200 / c85 - c201 / c180) ;
            const double c203 = std::pow(c99, 2);
            const double c204 = std::pow(c100, 2);
            const double c205 = c202 / c100 - c203 / c204;
            const double c206 =  - c21 * c165;
            const double c207 = 2 * c22 * c77;
            const double c208 = c207 * c102;
            const double c209 = std::pow(c103, 2);
            const double c210 = c206 / c103 - c208 / c209;
            const double c211 = 2 * c23 * c104;
            const double c212 = c211 * c104;
            const double c213 = std::pow(c105, 2);
            const double c214 = c210 / c105 - c212 / c213;
            const double c215 = ( -0.2439513124 * ( 2 * ( c195 / c96 - c196 / c197)  - c205 + ( 1.223324 * c214)  / c21) )  / 11.289489669936 - ( ( 2.1367 * c214)  / c21 - c205) ;
            const double c216 = c29 * c215;
            const double c217 = c117 * c107;
            const double c218 = c109 - 1;
            const double c219 = c109 * std::pow(c26, c218);
            const double c220 = c27 * c219 * c113;
            const double c221 = 2 * c1;
            const double c222 = c221 * c111;
            const double c223 =  - c222;
            const double c224 = std::pow(c112, 2);
            const double c225 = c223 / c224;
            const double c226 = c109 * std::pow(c28, c218);
            const double c227 = c27 * c226 * c116;
            const double c228 = c221 * c115;
            const double c229 =  - c228;
            const double c230 = c229 / c224;
            const double c231 = c113 * c220 + c110 * c225 + c116 * c227 + c114 * c230;
            const double c232 = c107 * c117 + c216 + c217 + c25 * c231;
            const double c233 =  - c31 * c165;
            const double c234 = 2 * c32 * c77;
            const double c235 = c234 * c119;
            const double c236 = std::pow(c120, 2);
            const double c237 = c233 / c120 - c235 / c236;
            const double c238 = 2 * c33 * c121;
            const double c239 = c238 * c121;
            const double c240 = std::pow(c122, 2);
            const double c241 = c237 / c122 - c239 / c240;
            const double c242 = 0.201231e2 * c164;
            const double c243 = c75 * c124;
            const double c244 = c35 * c161 + c243;
            const double c245 = c178 * c125;
            const double c246 = c242 / c6 - c243 / c85 - ( c244 / c85 - c245 / c180) ;
            const double c247 = std::pow(c126, 2);
            const double c248 = std::pow(c127, 2);
            const double c249 = c246 / c127 - c247 / c248;
            const double c250 = -0.743294 * c164;
            const double c251 = c186 * c129;
            const double c252 = c250 / c90 - c251 / c188;
            const double c253 = std::pow(c130, 2);
            const double c254 = std::pow(c131, 2);
            const double c255 = 1.7099209341613653 * c39 * ( 0.01554535 * ( ( 0.402462e2 * c241)  / c31 - c249 - ( -0.149573794914e2 * ( 2 * ( c252 / c131 - c253 / c254)  - c249 + ( 0.37273024e2 * c241)  / c31) )  / 0.87173106479036e2)  - c192) ;
            const double c256 = c107 * c132;
            const double c257 = c40 * c215 + c256;
            const double c258 = 2 * c25 * c107;
            const double c259 = c258 * c133;
            const double c260 = std::pow(c134, 2);
            const double c261 = c255 / c25 - c256 / c134 - ( c257 / c134 - c259 / c260) ;
            const double c262 = c43 * c261;
            const double c263 = c140 * c135;
            const double c264 = std::pow(c42, 2);
            const double c265 = 3 * c264 * c139;
            const double c266 = c221 * c138;
            const double c267 =  - c266;
            const double c268 = c267 / c224;
            const double c269 = 4 * ( c139 * c265 + c137 * c268) ;
            const double c270 = c135 * c140 + c262 + c263 + c41 * c269;
            const double c271 = c192 + ( c118 * c141 + c44 * c232 + c141 * c118 + c30 * c270)  / c45;
            const double c272 = c107 * c147 + c216;
            const double c273 = c27 * c219 * c144;
            const double c274 = 1.9999999999999998 / c112;
            const double c275 = c274 - c222 / c224;
            const double c276 = c27 * c226 * c146;
            const double c277 =  - ( c274 + c228 / c224) ;
            const double c278 = c113 * c273 + c110 * c275 + c116 * c276 + c114 * c277;
            const double c279 = c272 + c217 + c25 * c278;
            const double c280 = c135 * c151 + c262;
            const double c281 = 3 * c264 * c150;
            const double c282 = 2 / c112 - c266 / c224;
            const double c283 = 4 * ( c139 * c281 + c137 * c282) ;
            const double c284 = c280 + c263 + c41 * c283;
            const double c285 = c192 + ( c118 * c152 + c44 * c279 + c141 * c148 + c30 * c284)  / c45;
            const double c286 =  - c221 * c143;
            const double c287 = c286 / c224;
            const double c288 =  - c221 * c145;
            const double c289 = c288 / c224;
            const double c290 = c144 * c273 + c110 * c287 + c146 * c276 + c114 * c289;
            const double c291 = c272 + c147 * c107 + c25 * c290;
            const double c292 =  - c221 * c149;
            const double c293 = c292 / c224;
            const double c294 = 4 * ( c150 * c281 + c137 * c293) ;
            const double c295 = c280 + c151 * c135 + c41 * c294;
            const double c296 = c192 + ( c148 * c152 + c44 * c291 + c152 * c148 + c30 * c295)  / c45;
            if (rhoa >= eps)
                result.d2e_drara = c142 + c142 + c1 * c271;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c153 + c142 + c1 * c285;
            if (rhob >= eps)
                result.d2e_drbrb = c153 + c153 + c1 * c296;


            if (n < 3)
                return result;

            // Third derivatives

            const double c297 = c156 * c160 + c74 * c5 * ( c74 * c69 * c154 * std::pow(c4, c154 - 1) * c74 + c155 * c160)  + c160 * c156 + c70 * ( (  - c72 * 2 * std::pow(c71, 2))  / c159 - ( 2 * c73 * c157 * c158)  / std::pow(c159, 2)) ;
            const double c298 = c77 * c161;
            const double c299 = c297 / c8 - c298 / c163 - ( ( c75 * c165 + c298)  / c163 - ( 2 * c8 * c77 * c162)  / std::pow(c163, 2)) ;
            const double c300 = 2 * c299;
            const double c301 = c167 * c166;
            const double c302 = std::pow(c77, 2);
            const double c303 = c171 * c170;
            const double c304 = ( (  - c2 * c300)  / c79 - c301 / c169 - ( ( c78 * 2 * ( c302 + c9 * c165)  + c301)  / c169 - ( 2 * c79 * c167 * c168)  / std::pow(c169, 2)) )  / c81 - c303 / c173 - ( ( c80 * 2 * ( std::pow(c80, 2) + c10 * c170)  + c303)  / c173 - ( 2 * c81 * c171 * c172)  / std::pow(c173, 2)) ;
            const double c305 = c75 * c175;
            const double c306 = c83 * c161 + c305;
            const double c307 = c178 * c177;
            const double c308 = 2 * ( std::pow(c75, 2) + c6 * c161) ;
            const double c309 = 2 * c85 * c178;
            const double c310 = std::pow(c180, 2);
            const double c311 = c86 * c181;
            const double c312 = ( ( 0.13072e2 * c299)  / c6 - c305 / c85 - ( c306 / c85 - ( c178 * c176)  / c180)  - ( ( c161 * c83 + c12 * c297 + c306)  / c85 - c307 / c180 - ( ( c84 * c308 + c307)  / c180 - ( c309 * c179)  / c310) ) )  / c87 - c311 / c183 - ( ( 2 * c311)  / c183 - ( 2 * c87 * c86 * c182)  / std::pow(c183, 2)) ;
            const double c313 = c186 * c185;
            const double c314 = 2 * ( std::pow(c76, 2) + c7 * c164) ;
            const double c315 = 2 * c90 * c186;
            const double c316 = std::pow(c188, 2);
            const double c317 = c91 * c189;
            const double c318 = 0.0310907 * ( ( 0.26144e2 * c304)  / c2 - c312 - ( -5.350186592 * ( 2 * ( ( ( -0.409286 * c299)  / c90 - c313 / c188 - ( ( c89 * c314 + c313)  / c188 - ( c315 * c187)  / c316) )  / c92 - c317 / c191 - ( ( 2 * c317)  / c191 - ( 2 * c92 * c91 * c190)  / std::pow(c191, 2)) )  - c312 + ( 0.24506856e2 * c304)  / c2) )  / 37.537128437796) ;
            const double c319 = c141 * c232;
            const double c320 = c118 * c270;
            const double c321 = c117 * c215;
            const double c322 = c107 * c231;
            const double c323 = c186 * c193;
            const double c324 = c95 * c195;
            const double c325 = c75 * c198;
            const double c326 = c97 * c161 + c325;
            const double c327 = c178 * c200;
            const double c328 = c99 * c202;
            const double c329 = ( ( 1.06835 * c299)  / c6 - c325 / c85 - ( c326 / c85 - ( c178 * c199)  / c180)  - ( ( c161 * c97 + c18 * c297 + c326)  / c85 - c327 / c180 - ( ( c98 * c308 + c327)  / c180 - ( c309 * c201)  / c310) ) )  / c100 - c328 / c204 - ( ( 2 * c328)  / c204 - ( 2 * c100 * c99 * c203)  / std::pow(c204, 2)) ;
            const double c330 = c207 * c206;
            const double c331 = c211 * c210;
            const double c332 = ( (  - c21 * c300)  / c103 - c330 / c209 - ( ( c102 * 2 * ( c302 + c22 * c165)  + c330)  / c209 - ( 2 * c103 * c207 * c208)  / std::pow(c209, 2)) )  / c105 - c331 / c213 - ( ( c104 * 2 * ( std::pow(c104, 2) + c23 * c210)  + c331)  / c213 - ( 2 * c105 * c211 * c212)  / std::pow(c213, 2)) ;
            const double c333 = ( -0.2439513124 * ( 2 * ( ( ( -0.228344 * c299)  / c90 - c323 / c188 - ( ( c94 * c314 + c323)  / c188 - ( c315 * c194)  / c316) )  / c96 - c324 / c197 - ( ( 2 * c324)  / c197 - ( 2 * c96 * c95 * c196)  / std::pow(c197, 2)) )  - c329 + ( 1.223324 * c332)  / c21) )  / 11.289489669936 - ( ( 2.1367 * c332)  / c21 - c329) ;
            const double c334 = c29 * c333;
            const double c335 = c231 * c107;
            const double c336 = c218 - 1;
            const double c337 = c218 * std::pow(c26, c336);
            const double c338 = 2 * c111;
            const double c339 = 2 * c112 * c221;
            const double c340 = std::pow(c224, 2);
            const double c341 = ( c339 * c223)  / c340;
            const double c342 = c218 * std::pow(c28, c336);
            const double c343 = 2 * c115;
            const double c344 = ( c339 * c229)  / c340;
            const double c345 = c140 * c261;
            const double c346 = c135 * c269;
            const double c347 = c234 * c233;
            const double c348 = c238 * c237;
            const double c349 = ( (  - c31 * c300)  / c120 - c347 / c236 - ( ( c119 * 2 * ( c302 + c32 * c165)  + c347)  / c236 - ( 2 * c120 * c234 * c235)  / std::pow(c236, 2)) )  / c122 - c348 / c240 - ( ( c121 * 2 * ( std::pow(c121, 2) + c33 * c237)  + c348)  / c240 - ( 2 * c122 * c238 * c239)  / std::pow(c240, 2)) ;
            const double c350 = c75 * c242;
            const double c351 = c124 * c161 + c350;
            const double c352 = c178 * c244;
            const double c353 = c126 * c246;
            const double c354 = ( ( 0.201231e2 * c299)  / c6 - c350 / c85 - ( c351 / c85 - ( c178 * c243)  / c180)  - ( ( c161 * c124 + c35 * c297 + c351)  / c85 - c352 / c180 - ( ( c125 * c308 + c352)  / c180 - ( c309 * c245)  / c310) ) )  / c127 - c353 / c248 - ( ( 2 * c353)  / c248 - ( 2 * c127 * c126 * c247)  / std::pow(c248, 2)) ;
            const double c355 = c186 * c250;
            const double c356 = c130 * c252;
            const double c357 = c107 * c255;
            const double c358 = c132 * c215 + c357;
            const double c359 = c258 * c257;
            const double c360 = c43 * ( ( 1.7099209341613653 * c39 * ( 0.01554535 * ( ( 0.402462e2 * c349)  / c31 - c354 - ( -0.149573794914e2 * ( 2 * ( ( ( -0.743294 * c299)  / c90 - c355 / c188 - ( ( c129 * c314 + c355)  / c188 - ( c315 * c251)  / c316) )  / c131 - c356 / c254 - ( ( 2 * c356)  / c254 - ( 2 * c131 * c130 * c253)  / std::pow(c254, 2)) )  - c354 + ( 0.37273024e2 * c349)  / c31) )  / 0.87173106479036e2)  - c318) )  / c25 - c357 / c134 - ( c358 / c134 - ( c258 * c256)  / c260)  - ( ( c215 * c132 + c40 * c333 + c358)  / c134 - c359 / c260 - ( ( c133 * 2 * ( std::pow(c107, 2) + c25 * c215)  + c359)  / c260 - ( 2 * c134 * c258 * c259)  / std::pow(c260, 2)) ) ) ;
            const double c361 = c269 * c135;
            const double c362 = 2 * c138;
            const double c363 = ( c339 * c267)  / c340;
            const double c364 = c141 * c279;
            const double c365 = c118 * c284;
            const double c366 = c107 * c278;
            const double c367 = c215 * c147 + c334;
            const double c368 = c366 + c321;
            const double c369 = c109 * c337 * c144;
            const double c370 = 1.9999999999999998 * c221;
            const double c371 = c338 + c370;
            const double c372 = c109 * c342 * c146;
            const double c373 = c343 - c370;
            const double c374 = c135 * c283;
            const double c375 = c261 * c151 + c360;
            const double c376 = c374 + c345;
            const double c377 = 2 * c42 * c150;
            const double c378 = c362 + 2 * c221;
            const double c379 = c147 * c215;
            const double c380 = c107 * c290;
            const double c381 = c379 + c380 + c367;
            const double c382 = c27 * ( c144 * c369 + c219 * c287) ;
            const double c383 = ( -1.9999999999999998 * c221)  / c224;
            const double c384 = c27 * ( c146 * c372 + c226 * c289) ;
            const double c385 = c151 * c261;
            const double c386 = c135 * c294;
            const double c387 = c385 + c386 + c375;
            const double c388 = 3 * ( c150 * c377 + c264 * c293) ;
            const double c389 = c152 * c291;
            const double c390 = c148 * c295;
            if (rhoa >= eps)
                result.d3e_drarara = c271 + c271 + c271 + c1 * ( c318 + ( c319 + c320 + c232 * c141 + c44 * ( c321 + c322 + c215 * c117 + c334 + c322 + c321 + c335 + c25 * ( c220 * c225 + c113 * c27 * ( c113 * c109 * c337 * c113 + c219 * c225)  + c225 * c220 + c110 * ( (  - c338)  / c224 - c341)  + c227 * c230 + c116 * c27 * ( c116 * c109 * c342 * c116 + c226 * c230)  + c230 * c227 + c114 * ( (  - c343)  / c224 - c344) ) )  + c320 + c319 + c270 * c118 + c30 * ( c345 + c346 + c261 * c140 + c360 + c346 + c345 + c361 + c41 * 4 * ( c265 * c268 + c139 * 3 * ( c139 * 2 * c42 * c139 + c264 * c268)  + c268 * c265 + c137 * ( (  - c362)  / c224 - c363) ) ) )  / c45) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c285 + c285 + c271 + c1 * ( c318 + ( c364 + c365 + c232 * c152 + c44 * ( c321 + c366 + c367 + c368 + c335 + c25 * ( c220 * c275 + c113 * c27 * ( c113 * c369 + c219 * c275)  + c225 * c273 + c110 * ( (  - c371)  / c224 - c341)  + c227 * c277 + c116 * c27 * ( c116 * c372 + c226 * c277)  + c230 * c276 + c114 * ( (  - c373)  / c224 - c344) ) )  + c365 + c364 + c270 * c148 + c30 * ( c345 + c374 + c375 + c376 + c361 + c41 * 4 * ( c265 * c282 + c139 * 3 * ( c139 * c377 + c264 * c282)  + c268 * c281 + c137 * ( (  - c378)  / c224 - c363) ) ) )  / c45) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c296 + c285 + c285 + c1 * ( c318 + ( c152 * c279 + c118 * c295 + c279 * c152 + c44 * ( c381 + c368 + c278 * c107 + c25 * ( c273 * c275 + c113 * c382 + c275 * c273 + c110 * ( c383 - ( c371 / c224 - ( c339 * c222)  / c340) )  + c276 * c277 + c116 * c384 + c277 * c276 + c114 * (  - ( c383 + c373 / c224 - ( c339 * c228)  / c340) ) ) )  + c148 * c284 + c141 * c291 + c284 * c148 + c30 * ( c387 + c376 + c283 * c135 + c41 * 4 * ( c281 * c282 + c139 * c388 + c282 * c281 + c137 * ( ( -2 * c221)  / c224 - ( c378 / c224 - ( c339 * c266)  / c340) ) ) ) )  / c45) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c296 + c296 + c296 + c1 * ( c318 + ( c389 + c390 + c291 * c152 + c44 * ( c381 + c380 + c379 + c290 * c107 + c25 * ( c273 * c287 + c144 * c382 + c287 * c273 + c110 * ( (  - 2 * c143)  / c224 - ( c339 * c286)  / c340)  + c276 * c289 + c146 * c384 + c289 * c276 + c114 * ( (  - 2 * c145)  / c224 - ( c339 * c288)  / c340) ) )  + c390 + c389 + c295 * c148 + c30 * ( c387 + c386 + c385 + c294 * c135 + c41 * 4 * ( c281 * c293 + c150 * c388 + c293 * c281 + c137 * ( (  - 2 * c149)  / c224 - ( c339 * c292)  / c340) ) ) )  / c45) ;


            return result;
        }
    }
}

