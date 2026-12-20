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
        XCFunctionalData vwn3_c_functional(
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
            const double c18 = c5 + 20.1231 * c6 + 101.578;
            const double c19 = c5 / c18;
            const double c20 = std::sqrt(0.0137284639e2);
            const double c21 = c10 + 20.1231;
            const double c22 = c20 / c21;
            const double c23 = std::atan(c22);
            const double c24 = c6 + 0.743294;
            const double c25 = std::pow(c24, 2);
            const double c26 = c25 / c18;
            const double c27 = 0.01554535000 * ( std::log(c19) + ( 0.402462e2 * c23)  / c20 - ( -0.149573794914e2 * ( std::log(c26) + ( 0.37273024e2 * c23)  / c20) )  / 0.87173106479036e2)  - c17;
            const double c28 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c29 = 4. / 3.;
            const double c30 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c31 = std::pow(c28, c29) + std::pow(c30, c29) - 2.;
            const double c32 = 2. * ( std::pow(2., c4) - 1.) ;
            const double c33 = c17 + ( c27 * c31)  / c32;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c33;
            if (rhoa < eps) {
                const double c34 = std::pow(3. / ( 4. * Pi * rhob) , c4);
                const double c35 = std::sqrt(c34);
                const double c36 = c34 + 13.0720 * c35 + 42.7198;
                const double c37 = 2 * c35;
                const double c38 = std::atan(c9 / ( c37 + 13.0720) );
                const double c39 = 0.03109070000 * ( std::log(c34 / c36) + ( 0.26144e2 * c38)  / c9 - ( -0.5350186592e1 * ( std::log(std::pow(c35 + 0.409286, 2) / c36) + ( 0.24506856e2 * c38)  / c9) )  / 37.537128437796) ;
                const double c40 = c34 + 20.1231 * c35 + 101.578;
                const double c41 = std::atan(c20 / ( c37 + 20.1231) );
                result.e = rhob * ( c39 + ( ( 0.01554535000 * ( std::log(c34 / c40) + ( 0.402462e2 * c41)  / c20 - ( -0.149573794914e2 * ( std::log(std::pow(c35 + 0.743294, 2) / c40) + ( 0.37273024e2 * c41)  / c20) )  / 0.87173106479036e2)  - c39)  * ( std::pow(( 0.1e-15 * rhob + 0.)  / rhob, c29) + std::pow(( 1.9999999999999999 * rhob + 0.)  / rhob, c29) - 2.) )  / c32) ;
            }
            if (rhob < eps) {
                const double c42 = std::pow(3. / ( 4. * Pi * rhoa) , c4);
                const double c43 = std::sqrt(c42);
                const double c44 = c42 + 13.0720 * c43 + 42.7198;
                const double c45 = 2 * c43;
                const double c46 = std::atan(c9 / ( c45 + 13.0720) );
                const double c47 = 0.03109070000 * ( std::log(c42 / c44) + ( 0.26144e2 * c46)  / c9 - ( -0.5350186592e1 * ( std::log(std::pow(c43 + 0.409286, 2) / c44) + ( 0.24506856e2 * c46)  / c9) )  / 37.537128437796) ;
                const double c48 = c42 + 20.1231 * c43 + 101.578;
                const double c49 = std::atan(c20 / ( c45 + 20.1231) );
                result.e = rhoa * ( c47 + ( ( 0.01554535000 * ( std::log(c42 / c48) + ( 0.402462e2 * c49)  / c20 - ( -0.149573794914e2 * ( std::log(std::pow(c43 + 0.743294, 2) / c48) + ( 0.37273024e2 * c49)  / c20) )  / 0.87173106479036e2)  - c47)  * ( std::pow(( 1.9999999999999999 * rhoa + 0.)  / rhoa, c29) + std::pow(( 0.1e-15 * rhoa + 0.)  / rhoa, c29) - 2.) )  / c32) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c50 = c4 - 1;
            const double c51 = c4 * std::pow(c3, c50);
            const double c52 = 4. * Pi;
            const double c53 = -3. * c52;
            const double c54 = std::pow(c2, 2);
            const double c55 = c53 / c54;
            const double c56 = c51 * c55;
            const double c57 = c56 / c10;
            const double c58 = c56 + 0.13072e2 * c57;
            const double c59 = c58 * c5;
            const double c60 = std::pow(c7, 2);
            const double c61 = c56 / c7 - c59 / c60;
            const double c62 = 2 * c57;
            const double c63 =  - c62 * c9;
            const double c64 = std::pow(c11, 2);
            const double c65 = c63 / c64;
            const double c66 = std::pow(c12, 2) + 1;
            const double c67 = c65 / c66;
            const double c68 = 2 * c14 * c57;
            const double c69 = c58 * c15;
            const double c70 = c68 / c7 - c69 / c60;
            const double c71 = 0.0310907 * ( c61 / c8 + ( 0.26144e2 * c67)  / c9 - ( -5.350186592 * ( c70 / c16 + ( 0.24506856e2 * c67)  / c9) )  / 37.537128437796) ;
            const double c72 = c56 + 0.201231e2 * c57;
            const double c73 = c72 * c5;
            const double c74 = std::pow(c18, 2);
            const double c75 = c56 / c18 - c73 / c74;
            const double c76 =  - c62 * c20;
            const double c77 = std::pow(c21, 2);
            const double c78 = c76 / c77;
            const double c79 = std::pow(c22, 2) + 1;
            const double c80 = c78 / c79;
            const double c81 = 2 * c24 * c57;
            const double c82 = c72 * c25;
            const double c83 = c81 / c18 - c82 / c74;
            const double c84 = 0.01554535 * ( c75 / c19 + ( 0.402462e2 * c80)  / c20 - ( -0.149573794914e2 * ( c83 / c26 + ( 0.37273024e2 * c80)  / c20) )  / 0.87173106479036e2)  - c71;
            const double c85 = c31 * c84;
            const double c86 = c29 - 1;
            const double c87 = c29 * std::pow(c28, c86);
            const double c88 = 1.9999999999999998 * rhob;
            const double c89 = std::pow(c1, 2);
            const double c90 = c88 / c89;
            const double c91 = c29 * std::pow(c30, c86);
            const double c92 = -1.9999999999999998 * rhob;
            const double c93 = c92 / c89;
            const double c94 = c87 * c90 + c91 * c93;
            const double c95 = c71 + ( c85 + c27 * c94)  / c32;
            const double c96 = -1.9999999999999998 * rhoa;
            const double c97 = c96 / c89;
            const double c98 = 1.9999999999999998 * rhoa;
            const double c99 = c98 / c89;
            const double c100 = c87 * c97 + c91 * c99;
            const double c101 = c71 + ( c85 + c27 * c100)  / c32;
            if (rhoa >= eps)
                result.de_dra = c33 + c1 * c95;
            if (rhob >= eps)
                result.de_drb = c33 + c1 * c101;


            if (n < 2)
                return result;

            // Second derivatives

            const double c102 = c50 - 1;
            const double c103 = c50 * std::pow(c3, c102);
            const double c104 = c4 * c103 * c55;
            const double c105 = 2 * c2 * c52;
            const double c106 =  - c105 * c53;
            const double c107 = std::pow(c54, 2);
            const double c108 = c106 / c107;
            const double c109 = c55 * c104 + c51 * c108;
            const double c110 = c58 * c56;
            const double c111 = c62 * c56;
            const double c112 = std::pow(c10, 2);
            const double c113 = c109 / c10 - c111 / c112;
            const double c114 = c109 + 0.13072e2 * c113;
            const double c115 = c5 * c114 + c110;
            const double c116 = 2 * c7 * c58;
            const double c117 = c116 * c59;
            const double c118 = std::pow(c60, 2);
            const double c119 = c109 / c7 - c110 / c60 - ( c115 / c60 - c117 / c118) ;
            const double c120 = std::pow(c61, 2);
            const double c121 = std::pow(c8, 2);
            const double c122 = 2 * c113;
            const double c123 =  - c9 * c122;
            const double c124 = 2 * c11 * c62;
            const double c125 = c124 * c63;
            const double c126 = std::pow(c64, 2);
            const double c127 = c123 / c64 - c125 / c126;
            const double c128 = 2 * c12 * c65;
            const double c129 = c128 * c65;
            const double c130 = std::pow(c66, 2);
            const double c131 = c127 / c66 - c129 / c130;
            const double c132 = std::pow(c57, 2);
            const double c133 = 2 * ( c132 + c14 * c113) ;
            const double c134 = c58 * c68;
            const double c135 = c15 * c114 + c134;
            const double c136 = c116 * c69;
            const double c137 = c133 / c7 - c134 / c60 - ( c135 / c60 - c136 / c118) ;
            const double c138 = std::pow(c70, 2);
            const double c139 = std::pow(c16, 2);
            const double c140 = 0.0310907 * ( c119 / c8 - c120 / c121 + ( 0.26144e2 * c131)  / c9 - ( -5.350186592 * ( c137 / c16 - c138 / c139 + ( 0.24506856e2 * c131)  / c9) )  / 37.537128437796) ;
            const double c141 = c72 * c56;
            const double c142 = c109 + 0.201231e2 * c113;
            const double c143 = c5 * c142 + c141;
            const double c144 = 2 * c18 * c72;
            const double c145 = c144 * c73;
            const double c146 = std::pow(c74, 2);
            const double c147 = c109 / c18 - c141 / c74 - ( c143 / c74 - c145 / c146) ;
            const double c148 = std::pow(c75, 2);
            const double c149 = std::pow(c19, 2);
            const double c150 =  - c20 * c122;
            const double c151 = 2 * c21 * c62;
            const double c152 = c151 * c76;
            const double c153 = std::pow(c77, 2);
            const double c154 = c150 / c77 - c152 / c153;
            const double c155 = 2 * c22 * c78;
            const double c156 = c155 * c78;
            const double c157 = std::pow(c79, 2);
            const double c158 = c154 / c79 - c156 / c157;
            const double c159 = 2 * ( c132 + c24 * c113) ;
            const double c160 = c72 * c81;
            const double c161 = c25 * c142 + c160;
            const double c162 = c144 * c82;
            const double c163 = c159 / c18 - c160 / c74 - ( c161 / c74 - c162 / c146) ;
            const double c164 = std::pow(c83, 2);
            const double c165 = std::pow(c26, 2);
            const double c166 = 0.01554535 * ( c147 / c19 - c148 / c149 + ( 0.402462e2 * c158)  / c20 - ( -0.149573794914e2 * ( c163 / c26 - c164 / c165 + ( 0.37273024e2 * c158)  / c20) )  / 0.87173106479036e2)  - c140;
            const double c167 = c31 * c166;
            const double c168 = c94 * c84;
            const double c169 = c86 - 1;
            const double c170 = c86 * std::pow(c28, c169);
            const double c171 = c29 * c170 * c90;
            const double c172 = 2 * c1;
            const double c173 = c172 * c88;
            const double c174 =  - c173;
            const double c175 = std::pow(c89, 2);
            const double c176 = c174 / c175;
            const double c177 = c86 * std::pow(c30, c169);
            const double c178 = c29 * c177 * c93;
            const double c179 = c172 * c92;
            const double c180 =  - c179;
            const double c181 = c180 / c175;
            const double c182 = c90 * c171 + c87 * c176 + c93 * c178 + c91 * c181;
            const double c183 = c140 + ( c84 * c94 + c167 + c168 + c27 * c182)  / c32;
            const double c184 = c84 * c100 + c167;
            const double c185 = c29 * c170 * c97;
            const double c186 = 1.9999999999999998 / c89;
            const double c187 = c186 - c173 / c175;
            const double c188 = c29 * c177 * c99;
            const double c189 =  - ( c186 + c179 / c175) ;
            const double c190 = c90 * c185 + c87 * c187 + c93 * c188 + c91 * c189;
            const double c191 = c140 + ( c184 + c168 + c27 * c190)  / c32;
            const double c192 =  - c172 * c96;
            const double c193 = c192 / c175;
            const double c194 =  - c172 * c98;
            const double c195 = c194 / c175;
            const double c196 = c97 * c185 + c87 * c193 + c99 * c188 + c91 * c195;
            const double c197 = c140 + ( c184 + c100 * c84 + c27 * c196)  / c32;
            if (rhoa >= eps)
                result.d2e_drara = c95 + c95 + c1 * c183;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c101 + c95 + c1 * c191;
            if (rhob >= eps)
                result.d2e_drbrb = c101 + c101 + c1 * c197;


            if (n < 3)
                return result;

            // Third derivatives

            const double c198 = c104 * c108 + c55 * c4 * ( c55 * c50 * c102 * std::pow(c3, c102 - 1) * c55 + c103 * c108)  + c108 * c104 + c51 * ( (  - c53 * 2 * std::pow(c52, 2))  / c107 - ( 2 * c54 * c105 * c106)  / std::pow(c107, 2)) ;
            const double c199 = c58 * c109;
            const double c200 = c56 * c114 + c199;
            const double c201 = c62 * c109;
            const double c202 = c198 / c10 - c201 / c112 - ( ( c56 * c122 + c201)  / c112 - ( 2 * c10 * c62 * c111)  / std::pow(c112, 2)) ;
            const double c203 = c198 + 0.13072e2 * c202;
            const double c204 = c116 * c115;
            const double c205 = 2 * ( std::pow(c58, 2) + c7 * c114) ;
            const double c206 = 2 * c60 * c116;
            const double c207 = std::pow(c118, 2);
            const double c208 = c61 * c119;
            const double c209 = 2 * c202;
            const double c210 = c124 * c123;
            const double c211 = std::pow(c62, 2);
            const double c212 = c128 * c127;
            const double c213 = ( (  - c9 * c209)  / c64 - c210 / c126 - ( ( c63 * 2 * ( c211 + c11 * c122)  + c210)  / c126 - ( 2 * c64 * c124 * c125)  / std::pow(c126, 2)) )  / c66 - c212 / c130 - ( ( c65 * 2 * ( std::pow(c65, 2) + c12 * c127)  + c212)  / c130 - ( 2 * c66 * c128 * c129)  / std::pow(c130, 2)) ;
            const double c214 = 2 * c57 * c113;
            const double c215 = c113 * c57;
            const double c216 = c58 * c133;
            const double c217 = c68 * c114 + c216;
            const double c218 = c116 * c135;
            const double c219 = c70 * c137;
            const double c220 = 0.0310907 * ( ( c198 / c7 - c199 / c60 - ( c200 / c60 - ( c116 * c110)  / c118)  - ( ( c114 * c56 + c5 * c203 + c200)  / c60 - c204 / c118 - ( ( c59 * c205 + c204)  / c118 - ( c206 * c117)  / c207) ) )  / c8 - c208 / c121 - ( ( 2 * c208)  / c121 - ( 2 * c8 * c61 * c120)  / std::pow(c121, 2))  + ( 0.26144e2 * c213)  / c9 - ( -5.350186592 * ( ( ( 2 * ( c214 + c215 + c14 * c202) )  / c7 - c216 / c60 - ( c217 / c60 - ( c116 * c134)  / c118)  - ( ( c114 * c68 + c15 * c203 + c217)  / c60 - c218 / c118 - ( ( c69 * c205 + c218)  / c118 - ( c206 * c136)  / c207) ) )  / c16 - c219 / c139 - ( ( 2 * c219)  / c139 - ( 2 * c16 * c70 * c138)  / std::pow(c139, 2))  + ( 0.24506856e2 * c213)  / c9) )  / 37.537128437796) ;
            const double c221 = c94 * c166;
            const double c222 = c84 * c182;
            const double c223 = c72 * c109;
            const double c224 = c56 * c142 + c223;
            const double c225 = c198 + 0.201231e2 * c202;
            const double c226 = c144 * c143;
            const double c227 = 2 * ( std::pow(c72, 2) + c18 * c142) ;
            const double c228 = 2 * c74 * c144;
            const double c229 = std::pow(c146, 2);
            const double c230 = c75 * c147;
            const double c231 = c151 * c150;
            const double c232 = c155 * c154;
            const double c233 = ( (  - c20 * c209)  / c77 - c231 / c153 - ( ( c76 * 2 * ( c211 + c21 * c122)  + c231)  / c153 - ( 2 * c77 * c151 * c152)  / std::pow(c153, 2)) )  / c79 - c232 / c157 - ( ( c78 * 2 * ( std::pow(c78, 2) + c22 * c154)  + c232)  / c157 - ( 2 * c79 * c155 * c156)  / std::pow(c157, 2)) ;
            const double c234 = c72 * c159;
            const double c235 = c81 * c142 + c234;
            const double c236 = c144 * c161;
            const double c237 = c83 * c163;
            const double c238 = c31 * ( 0.01554535 * ( ( c198 / c18 - c223 / c74 - ( c224 / c74 - ( c144 * c141)  / c146)  - ( ( c142 * c56 + c5 * c225 + c224)  / c74 - c226 / c146 - ( ( c73 * c227 + c226)  / c146 - ( c228 * c145)  / c229) ) )  / c19 - c230 / c149 - ( ( 2 * c230)  / c149 - ( 2 * c19 * c75 * c148)  / std::pow(c149, 2))  + ( 0.402462e2 * c233)  / c20 - ( -0.149573794914e2 * ( ( ( 2 * ( c214 + c215 + c24 * c202) )  / c18 - c234 / c74 - ( c235 / c74 - ( c144 * c160)  / c146)  - ( ( c142 * c81 + c25 * c225 + c235)  / c74 - c236 / c146 - ( ( c82 * c227 + c236)  / c146 - ( c228 * c162)  / c229) ) )  / c26 - c237 / c165 - ( ( 2 * c237)  / c165 - ( 2 * c26 * c83 * c164)  / std::pow(c165, 2))  + ( 0.37273024e2 * c233)  / c20) )  / 0.87173106479036e2)  - c220) ;
            const double c239 = c182 * c84;
            const double c240 = c169 - 1;
            const double c241 = c169 * std::pow(c28, c240);
            const double c242 = 2 * c88;
            const double c243 = 2 * c89 * c172;
            const double c244 = std::pow(c175, 2);
            const double c245 = ( c243 * c174)  / c244;
            const double c246 = c169 * std::pow(c30, c240);
            const double c247 = 2 * c92;
            const double c248 = ( c243 * c180)  / c244;
            const double c249 = c84 * c190;
            const double c250 = c166 * c100 + c238;
            const double c251 = c249 + c221;
            const double c252 = c86 * c241 * c97;
            const double c253 = 1.9999999999999998 * c172;
            const double c254 = c242 + c253;
            const double c255 = c86 * c246 * c99;
            const double c256 = c247 - c253;
            const double c257 = c100 * c166;
            const double c258 = c84 * c196;
            const double c259 = c257 + c258 + c250;
            const double c260 = c29 * ( c97 * c252 + c170 * c193) ;
            const double c261 = ( -1.9999999999999998 * c172)  / c175;
            const double c262 = c29 * ( c99 * c255 + c177 * c195) ;
            if (rhoa >= eps)
                result.d3e_drarara = c183 + c183 + c183 + c1 * ( c220 + ( c221 + c222 + c166 * c94 + c238 + c222 + c221 + c239 + c27 * ( c171 * c176 + c90 * c29 * ( c90 * c86 * c241 * c90 + c170 * c176)  + c176 * c171 + c87 * ( (  - c242)  / c175 - c245)  + c178 * c181 + c93 * c29 * ( c93 * c86 * c246 * c93 + c177 * c181)  + c181 * c178 + c91 * ( (  - c247)  / c175 - c248) ) )  / c32) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c191 + c191 + c183 + c1 * ( c220 + ( c221 + c249 + c250 + c251 + c239 + c27 * ( c171 * c187 + c90 * c29 * ( c90 * c252 + c170 * c187)  + c176 * c185 + c87 * ( (  - c254)  / c175 - c245)  + c178 * c189 + c93 * c29 * ( c93 * c255 + c177 * c189)  + c181 * c188 + c91 * ( (  - c256)  / c175 - c248) ) )  / c32) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c197 + c191 + c191 + c1 * ( c220 + ( c259 + c251 + c190 * c84 + c27 * ( c185 * c187 + c90 * c260 + c187 * c185 + c87 * ( c261 - ( c254 / c175 - ( c243 * c173)  / c244) )  + c188 * c189 + c93 * c262 + c189 * c188 + c91 * (  - ( c261 + c256 / c175 - ( c243 * c179)  / c244) ) ) )  / c32) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c197 + c197 + c197 + c1 * ( c220 + ( c259 + c258 + c257 + c196 * c84 + c27 * ( c185 * c193 + c97 * c260 + c193 * c185 + c87 * ( (  - 2 * c96)  / c175 - ( c243 * c192)  / c244)  + c188 * c195 + c99 * c262 + c195 * c188 + c91 * ( (  - 2 * c98)  / c175 - ( c243 * c194)  / c244) ) )  / c32) ;


            return result;
        }
    }
}

