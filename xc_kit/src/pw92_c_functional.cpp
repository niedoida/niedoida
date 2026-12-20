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
        XCFunctionalData pw92_c_functional(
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
            const double c2 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c3 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c4 = c2 * c3;
            const double c5 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c6 = std::pow(c5, 2);
            const double c7 = c6 + 1;
            const double c8 = c4 * c7;
            const double c9 = 4. * Pi * c1;
            const double c10 = 3. / c9;
            const double c11 = 1. / 3.;
            const double c12 = std::pow(c10, c11);
            const double c13 = 0.11125 * c12 + 1;
            const double c14 = std::sqrt(c12);
            const double c15 = std::sqrt(c10);
            const double c16 = 2. / 3.;
            const double c17 = std::pow(c10, c16);
            const double c18 = 0.033774 * ( 10.357 * c14 + 3.6231 * c12 + 0.88026 * c15 + 0.49671 * c17) ;
            const double c19 = 1. / c18 + 1;
            const double c20 = std::log(c19);
            const double c21 = c13 * c20;
            const double c22 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c23 = 4. / 3.;
            const double c24 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c25 = std::pow(c22, c23) + std::pow(c24, c23) - 2.;
            const double c26 = 0.033774 * c21 * c25;
            const double c27 = std::pow(2., c11) - 1.;
            const double c28 = 3.419842 * c27;
            const double c29 = 0.21370 * c12 + 1;
            const double c30 = 0.062182 * ( 7.5957 * c14 + 3.5876 * c12 + 1.6382 * c15 + 0.49294 * c17) ;
            const double c31 = 1. / c30 + 1;
            const double c32 = std::log(c31);
            const double c33 = 0.062182 * c29 * c32;
            const double c34 = std::pow(c5, 4);
            const double c35 = 0.20548 * c12 + 1;
            const double c36 = 0.03109 * ( 14.1189 * c14 + 6.1977 * c12 + 3.3662 * c15 + 0.62517 * c17) ;
            const double c37 = 1. / c36 + 1;
            const double c38 = std::log(c37);
            const double c39 = c33 - 0.03109 * c35 * c38;
            const double c40 = c39 * c25;
            const double c41 = 2. * c27;
            const double c42 = ( c8 * c26)  / c28 - c33 + ( c34 * c40)  / c41;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c42;
            if (rhoa < eps) {
                const double c43 = (  - rhob)  / rhob;
                const double c44 = 3. / ( 4. * Pi * rhob) ;
                const double c45 = std::pow(c44, c11);
                const double c46 = std::sqrt(c45);
                const double c47 = std::sqrt(c44);
                const double c48 = std::pow(c44, c16);
                const double c49 = std::pow(( 0.1e-15 * rhob + 0.)  / rhob, c23) + std::pow(( 1.9999999999999999 * rhob + 0.)  / rhob, c23) - 2.;
                const double c50 = 0.062182 * ( 0.21370 * c45 + 1)  * std::log(1. / ( 0.062182 * ( 7.5957 * c46 + 3.5876 * c45 + 1.6382 * c47 + 0.49294 * c48) )  + 1);
                result.e = rhob * ( ( 0 * ( 2 * rhob)  / rhob * ( std::pow(c43, 2) + 1)  * 0.033774 * ( 0.11125 * c45 + 1)  * std::log(1. / ( 0.033774 * ( 10.357 * c46 + 3.6231 * c45 + 0.88026 * c47 + 0.49671 * c48) )  + 1) * c49)  / c28 - c50 + ( std::pow(c43, 4) * ( c50 - 0.03109 * ( 0.20548 * c45 + 1)  * std::log(1. / ( 0.03109 * ( 14.1189 * c46 + 6.1977 * c45 + 3.3662 * c47 + 0.62517 * c48) )  + 1))  * c49)  / c41) ;
            }
            if (rhob < eps) {
                const double c51 = 1;
                const double c52 = 3. / ( 4. * Pi * rhoa) ;
                const double c53 = std::pow(c52, c11);
                const double c54 = std::sqrt(c53);
                const double c55 = std::sqrt(c52);
                const double c56 = std::pow(c52, c16);
                const double c57 = std::pow(( 1.9999999999999999 * rhoa + 0.)  / rhoa, c23) + std::pow(( 0.1e-15 * rhoa + 0.)  / rhoa, c23) - 2.;
                const double c58 = 0.062182 * ( 0.21370 * c53 + 1)  * std::log(1. / ( 0.062182 * ( 7.5957 * c54 + 3.5876 * c53 + 1.6382 * c55 + 0.49294 * c56) )  + 1);
                result.e = rhoa * ( ( ( 2 * rhoa)  / rhoa * 0 * ( std::pow(c51, 2) + 1)  * 0.033774 * ( 0.11125 * c53 + 1)  * std::log(1. / ( 0.033774 * ( 10.357 * c54 + 3.6231 * c53 + 0.88026 * c55 + 0.49671 * c56) )  + 1) * c57)  / c28 - c58 + ( std::pow(c51, 4) * ( c58 - 0.03109 * ( 0.20548 * c53 + 1)  * std::log(1. / ( 0.03109 * ( 14.1189 * c54 + 6.1977 * c53 + 3.3662 * c55 + 0.62517 * c56) )  + 1))  * c57)  / c41) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c59 = 2 * rhob;
            const double c60 = std::pow(c1, 2);
            const double c61 = c59 / c60;
            const double c62 = -2 * rhob;
            const double c63 = c62 / c60;
            const double c64 = c3 * c61 + c2 * c63;
            const double c65 = 2 * c5 * c61;
            const double c66 = c7 * c64 + c4 * c65;
            const double c67 = c11 - 1;
            const double c68 = c11 * std::pow(c10, c67);
            const double c69 = 4. * Pi;
            const double c70 = -3. * c69;
            const double c71 = std::pow(c9, 2);
            const double c72 = c70 / c71;
            const double c73 = c68 * c72;
            const double c74 = 0.11125 * c73;
            const double c75 = 2 * c14;
            const double c76 = c73 / c75;
            const double c77 = 2 * c15;
            const double c78 = c72 / c77;
            const double c79 = c16 - 1;
            const double c80 = c16 * std::pow(c10, c79);
            const double c81 = c80 * c72;
            const double c82 = 0.033774 * ( 10.357 * c76 + 3.6231 * c73 + 0.88026 * c78 + 0.49671 * c81) ;
            const double c83 =  - c82;
            const double c84 = std::pow(c18, 2);
            const double c85 = c83 / c84;
            const double c86 = c85 / c19;
            const double c87 = c20 * c74 + c13 * c86;
            const double c88 = c25 * c87;
            const double c89 = c23 - 1;
            const double c90 = c23 * std::pow(c22, c89);
            const double c91 = 1.9999999999999998 * rhob;
            const double c92 = c91 / c60;
            const double c93 = c23 * std::pow(c24, c89);
            const double c94 = -1.9999999999999998 * rhob;
            const double c95 = c94 / c60;
            const double c96 = c90 * c92 + c93 * c95;
            const double c97 = 0.033774 * ( c88 + c21 * c96) ;
            const double c98 = 0.2137 * c73;
            const double c99 = 0.062182 * ( 7.5957 * c76 + 3.5876 * c73 + 1.6382 * c78 + 0.49294 * c81) ;
            const double c100 =  - c99;
            const double c101 = std::pow(c30, 2);
            const double c102 = c100 / c101;
            const double c103 = c102 / c31;
            const double c104 = 0.062182 * ( c32 * c98 + c29 * c103) ;
            const double c105 = std::pow(c5, 3);
            const double c106 = 4 * c105 * c61;
            const double c107 = 0.20548 * c73;
            const double c108 = 0.03109 * ( 0.141189e2 * c76 + 6.1977 * c73 + 3.3662 * c78 + 0.62517 * c81) ;
            const double c109 =  - c108;
            const double c110 = std::pow(c36, 2);
            const double c111 = c109 / c110;
            const double c112 = c111 / c37;
            const double c113 = c104 - 0.03109 * ( c38 * c107 + c35 * c112) ;
            const double c114 = c25 * c113;
            const double c115 = c114 + c39 * c96;
            const double c116 = ( c26 * c66 + c8 * c97)  / c28 - c104 + ( c40 * c106 + c34 * c115)  / c41;
            const double c117 = -2 * rhoa;
            const double c118 = c117 / c60;
            const double c119 = 2 * rhoa;
            const double c120 = c119 / c60;
            const double c121 = c3 * c118 + c2 * c120;
            const double c122 = 2 * c5 * c118;
            const double c123 = c7 * c121 + c4 * c122;
            const double c124 = -1.9999999999999998 * rhoa;
            const double c125 = c124 / c60;
            const double c126 = 1.9999999999999998 * rhoa;
            const double c127 = c126 / c60;
            const double c128 = c90 * c125 + c93 * c127;
            const double c129 = 0.033774 * ( c88 + c21 * c128) ;
            const double c130 = 4 * c105 * c118;
            const double c131 = c114 + c39 * c128;
            const double c132 = ( c26 * c123 + c8 * c129)  / c28 - c104 + ( c40 * c130 + c34 * c131)  / c41;
            if (rhoa >= eps)
                result.de_dra = c42 + c1 * c116;
            if (rhob >= eps)
                result.de_drb = c42 + c1 * c132;


            if (n < 2)
                return result;

            // Second derivatives

            const double c133 = 2 * c1;
            const double c134 = c133 * c59;
            const double c135 =  - c134;
            const double c136 = std::pow(c60, 2);
            const double c137 = c135 / c136;
            const double c138 = c133 * c62;
            const double c139 =  - c138;
            const double c140 = c139 / c136;
            const double c141 = c61 * c63 + c3 * c137 + c63 * c61 + c2 * c140;
            const double c142 = 2 * ( std::pow(c61, 2) + c5 * c137) ;
            const double c143 = c64 * c65 + c7 * c141 + c65 * c64 + c4 * c142;
            const double c144 = c67 - 1;
            const double c145 = c67 * std::pow(c10, c144);
            const double c146 = c11 * c145 * c72;
            const double c147 = 2 * c9 * c69;
            const double c148 =  - c147 * c70;
            const double c149 = std::pow(c71, 2);
            const double c150 = c148 / c149;
            const double c151 = c72 * c146 + c68 * c150;
            const double c152 = 0.11125 * c151;
            const double c153 = 2 * c76;
            const double c154 = c153 * c73;
            const double c155 = std::pow(c75, 2);
            const double c156 = c151 / c75 - c154 / c155;
            const double c157 = 2 * c78;
            const double c158 = c157 * c72;
            const double c159 = std::pow(c77, 2);
            const double c160 = c150 / c77 - c158 / c159;
            const double c161 = c79 - 1;
            const double c162 = c79 * std::pow(c10, c161);
            const double c163 = c16 * c162 * c72;
            const double c164 = c72 * c163 + c80 * c150;
            const double c165 = 0.033774 * ( 10.357 * c156 + 3.6231 * c151 + 0.88026 * c160 + 0.49671 * c164) ;
            const double c166 =  - c165;
            const double c167 = 2 * c18 * c82;
            const double c168 = c167 * c83;
            const double c169 = std::pow(c84, 2);
            const double c170 = c166 / c84 - c168 / c169;
            const double c171 = std::pow(c85, 2);
            const double c172 = std::pow(c19, 2);
            const double c173 = c170 / c19 - c171 / c172;
            const double c174 = c74 * c86 + c20 * c152 + c86 * c74 + c13 * c173;
            const double c175 = c25 * c174;
            const double c176 = c96 * c87;
            const double c177 = c89 - 1;
            const double c178 = c89 * std::pow(c22, c177);
            const double c179 = c23 * c178 * c92;
            const double c180 = c133 * c91;
            const double c181 =  - c180;
            const double c182 = c181 / c136;
            const double c183 = c89 * std::pow(c24, c177);
            const double c184 = c23 * c183 * c95;
            const double c185 = c133 * c94;
            const double c186 =  - c185;
            const double c187 = c186 / c136;
            const double c188 = c92 * c179 + c90 * c182 + c95 * c184 + c93 * c187;
            const double c189 = 0.033774 * ( c87 * c96 + c175 + c176 + c21 * c188) ;
            const double c190 = 0.2137 * c151;
            const double c191 = 0.062182 * ( 7.5957 * c156 + 3.5876 * c151 + 1.6382 * c160 + 0.49294 * c164) ;
            const double c192 =  - c191;
            const double c193 = 2 * c30 * c99;
            const double c194 = c193 * c100;
            const double c195 = std::pow(c101, 2);
            const double c196 = c192 / c101 - c194 / c195;
            const double c197 = std::pow(c102, 2);
            const double c198 = std::pow(c31, 2);
            const double c199 = c196 / c31 - c197 / c198;
            const double c200 = 0.062182 * ( c98 * c103 + c32 * c190 + c103 * c98 + c29 * c199) ;
            const double c201 = 3 * c6 * c61;
            const double c202 = 4 * ( c61 * c201 + c105 * c137) ;
            const double c203 = 0.20548 * c151;
            const double c204 = 0.03109 * ( 0.141189e2 * c156 + 6.1977 * c151 + 3.3662 * c160 + 0.62517 * c164) ;
            const double c205 =  - c204;
            const double c206 = 2 * c36 * c108;
            const double c207 = c206 * c109;
            const double c208 = std::pow(c110, 2);
            const double c209 = c205 / c110 - c207 / c208;
            const double c210 = std::pow(c111, 2);
            const double c211 = std::pow(c37, 2);
            const double c212 = c209 / c37 - c210 / c211;
            const double c213 = c200 - 0.03109 * ( c107 * c112 + c38 * c203 + c112 * c107 + c35 * c212) ;
            const double c214 = c25 * c213;
            const double c215 = c96 * c113;
            const double c216 = c113 * c96 + c214 + c215 + c39 * c188;
            const double c217 = ( c66 * c97 + c26 * c143 + c97 * c66 + c8 * c189)  / c28 - c200 + ( c106 * c115 + c40 * c202 + c115 * c106 + c34 * c216)  / c41;
            const double c218 = 2 / c60;
            const double c219 = c218 - c134 / c136;
            const double c220 =  - ( c218 + c138 / c136) ;
            const double c221 = c61 * c120 + c3 * c219 + c63 * c118 + c2 * c220;
            const double c222 = 2 * ( c61 * c118 + c5 * c219) ;
            const double c223 = c64 * c122 + c7 * c221 + c65 * c121 + c4 * c222;
            const double c224 = c87 * c128 + c175;
            const double c225 = c23 * c178 * c125;
            const double c226 = 1.9999999999999998 / c60;
            const double c227 = c226 - c180 / c136;
            const double c228 = c23 * c183 * c127;
            const double c229 =  - ( c226 + c185 / c136) ;
            const double c230 = c92 * c225 + c90 * c227 + c95 * c228 + c93 * c229;
            const double c231 = 0.033774 * ( c224 + c176 + c21 * c230) ;
            const double c232 = 3 * c6 * c118;
            const double c233 = 4 * ( c61 * c232 + c105 * c219) ;
            const double c234 = c113 * c128 + c214;
            const double c235 = c234 + c215 + c39 * c230;
            const double c236 = ( c66 * c129 + c26 * c223 + c97 * c123 + c8 * c231)  / c28 - c200 + ( c106 * c131 + c40 * c233 + c115 * c130 + c34 * c235)  / c41;
            const double c237 =  - c133 * c117;
            const double c238 = c237 / c136;
            const double c239 =  - c133 * c119;
            const double c240 = c239 / c136;
            const double c241 = c118 * c120 + c3 * c238 + c120 * c118 + c2 * c240;
            const double c242 = 2 * ( std::pow(c118, 2) + c5 * c238) ;
            const double c243 = c121 * c122 + c7 * c241 + c122 * c121 + c4 * c242;
            const double c244 =  - c133 * c124;
            const double c245 = c244 / c136;
            const double c246 =  - c133 * c126;
            const double c247 = c246 / c136;
            const double c248 = c125 * c225 + c90 * c245 + c127 * c228 + c93 * c247;
            const double c249 = 0.033774 * ( c224 + c128 * c87 + c21 * c248) ;
            const double c250 = 4 * ( c118 * c232 + c105 * c238) ;
            const double c251 = c234 + c128 * c113 + c39 * c248;
            const double c252 = ( c123 * c129 + c26 * c243 + c129 * c123 + c8 * c249)  / c28 - c200 + ( c130 * c131 + c40 * c250 + c131 * c130 + c34 * c251)  / c41;
            if (rhoa >= eps)
                result.d2e_drara = c116 + c116 + c1 * c217;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c132 + c116 + c1 * c236;
            if (rhob >= eps)
                result.d2e_drbrb = c132 + c132 + c1 * c252;


            if (n < 3)
                return result;

            // Third derivatives

            const double c253 = c97 * c143;
            const double c254 = c66 * c189;
            const double c255 = c65 * c141;
            const double c256 = c64 * c142;
            const double c257 = c63 * c137;
            const double c258 = c61 * c140;
            const double c259 = 2 * c59;
            const double c260 = 2 * c60 * c133;
            const double c261 = std::pow(c136, 2);
            const double c262 = ( c260 * c135)  / c261;
            const double c263 = (  - c259)  / c136 - c262;
            const double c264 = 2 * c62;
            const double c265 = ( c260 * c139)  / c261;
            const double c266 = c96 * c174;
            const double c267 = c87 * c188;
            const double c268 = c86 * c152;
            const double c269 = c74 * c173;
            const double c270 = (  - c70 * 2 * std::pow(c69, 2))  / c149 - ( 2 * c71 * c147 * c148)  / std::pow(c149, 2);
            const double c271 = c146 * c150 + c72 * c11 * ( c72 * c67 * c144 * std::pow(c10, c144 - 1) * c72 + c145 * c150)  + c150 * c146 + c68 * c270;
            const double c272 = c153 * c151;
            const double c273 = c271 / c75 - c272 / c155 - ( ( c73 * 2 * c156 + c272)  / c155 - ( 2 * c75 * c153 * c154)  / std::pow(c155, 2)) ;
            const double c274 = c157 * c150;
            const double c275 = c270 / c77 - c274 / c159 - ( ( c72 * 2 * c160 + c274)  / c159 - ( 2 * c77 * c157 * c158)  / std::pow(c159, 2)) ;
            const double c276 = c163 * c150 + c72 * c16 * ( c72 * c79 * c161 * std::pow(c10, c161 - 1) * c72 + c162 * c150)  + c150 * c163 + c80 * c270;
            const double c277 = c167 * c166;
            const double c278 = c85 * c170;
            const double c279 = c25 * ( c268 + c269 + c152 * c86 + c20 * 0.11125 * c271 + c269 + c268 + c173 * c74 + c13 * ( ( (  - 0.033774 * ( 10.357 * c273 + 3.6231 * c271 + 0.88026 * c275 + 0.49671 * c276) )  / c84 - c277 / c169 - ( ( c83 * 2 * ( std::pow(c82, 2) + c18 * c165)  + c277)  / c169 - ( 2 * c84 * c167 * c168)  / std::pow(c169, 2)) )  / c19 - c278 / c172 - ( ( 2 * c278)  / c172 - ( 2 * c19 * c85 * c171)  / std::pow(c172, 2)) ) ) ;
            const double c280 = c188 * c87;
            const double c281 = c177 - 1;
            const double c282 = c177 * std::pow(c22, c281);
            const double c283 = 2 * c91;
            const double c284 = ( c260 * c181)  / c261;
            const double c285 = c177 * std::pow(c24, c281);
            const double c286 = 2 * c94;
            const double c287 = ( c260 * c186)  / c261;
            const double c288 = c179 * c182 + c92 * c23 * ( c92 * c89 * c282 * c92 + c178 * c182)  + c182 * c179 + c90 * ( (  - c283)  / c136 - c284)  + c184 * c187 + c95 * c23 * ( c95 * c89 * c285 * c95 + c183 * c187)  + c187 * c184 + c93 * ( (  - c286)  / c136 - c287) ;
            const double c289 = c103 * c190;
            const double c290 = c98 * c199;
            const double c291 = c193 * c192;
            const double c292 = c102 * c196;
            const double c293 = 0.062182 * ( c289 + c290 + c190 * c103 + c32 * 0.2137 * c271 + c290 + c289 + c199 * c98 + c29 * ( ( (  - 0.062182 * ( 7.5957 * c273 + 3.5876 * c271 + 1.6382 * c275 + 0.49294 * c276) )  / c101 - c291 / c195 - ( ( c100 * 2 * ( std::pow(c99, 2) + c30 * c191)  + c291)  / c195 - ( 2 * c101 * c193 * c194)  / std::pow(c195, 2)) )  / c31 - c292 / c198 - ( ( 2 * c292)  / c198 - ( 2 * c31 * c102 * c197)  / std::pow(c198, 2)) ) ) ;
            const double c294 = c115 * c202;
            const double c295 = c106 * c216;
            const double c296 = c96 * c213;
            const double c297 = c113 * c188;
            const double c298 = c112 * c203;
            const double c299 = c107 * c212;
            const double c300 = c206 * c205;
            const double c301 = c111 * c209;
            const double c302 = c25 * ( c293 - 0.03109 * ( c298 + c299 + c203 * c112 + c38 * 0.20548 * c271 + c299 + c298 + c212 * c107 + c35 * ( ( (  - 0.03109 * ( 0.141189e2 * c273 + 6.1977 * c271 + 3.3662 * c275 + 0.62517 * c276) )  / c110 - c300 / c208 - ( ( c109 * 2 * ( std::pow(c108, 2) + c36 * c204)  + c300)  / c208 - ( 2 * c110 * c206 * c207)  / std::pow(c208, 2)) )  / c37 - c301 / c211 - ( ( 2 * c301)  / c211 - ( 2 * c37 * c111 * c210)  / std::pow(c211, 2)) ) ) ) ;
            const double c303 = c188 * c113;
            const double c304 = c97 * c223;
            const double c305 = c66 * c231;
            const double c306 = c65 * c221;
            const double c307 = c64 * c222;
            const double c308 = c63 * c219;
            const double c309 = c61 * c220;
            const double c310 = 2 * c133;
            const double c311 = c259 + c310;
            const double c312 = (  - c311)  / c136 - c262;
            const double c313 = c264 - c310;
            const double c314 = c87 * c230;
            const double c315 = c174 * c128 + c279;
            const double c316 = c314 + c266;
            const double c317 = c89 * c282 * c125;
            const double c318 = 1.9999999999999998 * c133;
            const double c319 = c283 + c318;
            const double c320 = c89 * c285 * c127;
            const double c321 = c286 - c318;
            const double c322 = c179 * c227 + c92 * c23 * ( c92 * c317 + c178 * c227)  + c182 * c225 + c90 * ( (  - c319)  / c136 - c284)  + c184 * c229 + c95 * c23 * ( c95 * c320 + c183 * c229)  + c187 * c228 + c93 * ( (  - c321)  / c136 - c287) ;
            const double c323 = c115 * c233;
            const double c324 = c106 * c235;
            const double c325 = c113 * c230;
            const double c326 = c213 * c128 + c302;
            const double c327 = c325 + c296;
            const double c328 = ( -2 * c133)  / c136;
            const double c329 = c328 - ( c311 / c136 - ( c260 * c134)  / c261) ;
            const double c330 = c128 * c174;
            const double c331 = c87 * c248;
            const double c332 = c330 + c331 + c315;
            const double c333 = c23 * ( c125 * c317 + c178 * c245) ;
            const double c334 = ( -1.9999999999999998 * c133)  / c136;
            const double c335 = c23 * ( c127 * c320 + c183 * c247) ;
            const double c336 = c225 * c227 + c92 * c333 + c227 * c225 + c90 * ( c334 - ( c319 / c136 - ( c260 * c180)  / c261) )  + c228 * c229 + c95 * c335 + c229 * c228 + c93 * (  - ( c334 + c321 / c136 - ( c260 * c185)  / c261) ) ;
            const double c337 = 3 * ( c118 * c122 + c6 * c238) ;
            const double c338 = c128 * c213;
            const double c339 = c113 * c248;
            const double c340 = c338 + c339 + c326;
            const double c341 = c129 * c243;
            const double c342 = c123 * c249;
            const double c343 = c122 * c241;
            const double c344 = c121 * c242;
            const double c345 = c120 * c238;
            const double c346 = c118 * c240;
            const double c347 = (  - 2 * c117)  / c136 - ( c260 * c237)  / c261;
            const double c348 = c225 * c245 + c125 * c333 + c245 * c225 + c90 * ( (  - 2 * c124)  / c136 - ( c260 * c244)  / c261)  + c228 * c247 + c127 * c335 + c247 * c228 + c93 * ( (  - 2 * c126)  / c136 - ( c260 * c246)  / c261) ;
            const double c349 = c131 * c250;
            const double c350 = c130 * c251;
            if (rhoa >= eps)
                result.d3e_drarara = c217 + c217 + c217 + c1 * ( ( c253 + c254 + c143 * c97 + c26 * ( c255 + c256 + c141 * c65 + c7 * ( c257 + c258 + c137 * c63 + c3 * c263 + c258 + c257 + c140 * c61 + c2 * ( (  - c264)  / c136 - c265) )  + c256 + c255 + c142 * c64 + c4 * 2 * ( 2 * c61 * c137 + c137 * c61 + c5 * c263) )  + c254 + c253 + c189 * c66 + c8 * 0.033774 * ( c266 + c267 + c174 * c96 + c279 + c267 + c266 + c280 + c21 * c288) )  / c28 - c293 + ( c294 + c295 + c202 * c115 + c40 * 4 * ( c201 * c137 + c61 * 3 * ( c61 * c65 + c6 * c137)  + c137 * c201 + c105 * c263)  + c295 + c294 + c216 * c106 + c34 * ( c296 + c297 + c213 * c96 + c302 + c297 + c296 + c303 + c39 * c288) )  / c41) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c236 + c236 + c217 + c1 * ( ( c304 + c305 + c143 * c129 + c26 * ( c306 + c307 + c141 * c122 + c7 * ( c308 + c309 + c137 * c120 + c3 * c312 + c309 + c308 + c140 * c118 + c2 * ( (  - c313)  / c136 - c265) )  + c307 + c306 + c142 * c121 + c4 * 2 * ( 2 * c61 * c219 + c137 * c118 + c5 * c312) )  + c305 + c304 + c189 * c123 + c8 * 0.033774 * ( c266 + c314 + c315 + c316 + c280 + c21 * c322) )  / c28 - c293 + ( c323 + c324 + c202 * c131 + c40 * 4 * ( c201 * c219 + c61 * 3 * ( c61 * c122 + c6 * c219)  + c137 * c232 + c105 * c312)  + c324 + c323 + c216 * c130 + c34 * ( c296 + c325 + c326 + c327 + c303 + c39 * c322) )  / c41) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c252 + c236 + c236 + c1 * ( ( c129 * c223 + c66 * c249 + c223 * c129 + c26 * ( c122 * c221 + c64 * c242 + c221 * c122 + c7 * ( c120 * c219 + c61 * c240 + c219 * c120 + c3 * c329 + c118 * c220 + c63 * c238 + c220 * c118 + c2 * (  - ( c328 + c313 / c136 - ( c260 * c138)  / c261) ) )  + c121 * c222 + c65 * c241 + c222 * c121 + c4 * 2 * ( c118 * c219 + c61 * c238 + c219 * c118 + c5 * c329) )  + c123 * c231 + c97 * c243 + c231 * c123 + c8 * 0.033774 * ( c332 + c316 + c230 * c87 + c21 * c336) )  / c28 - c293 + ( c131 * c233 + c106 * c251 + c233 * c131 + c40 * 4 * ( c232 * c219 + c61 * c337 + c219 * c232 + c105 * c329)  + c130 * c235 + c115 * c250 + c235 * c130 + c34 * ( c340 + c327 + c230 * c113 + c39 * c336) )  / c41) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c252 + c252 + c252 + c1 * ( ( c341 + c342 + c243 * c129 + c26 * ( c343 + c344 + c241 * c122 + c7 * ( c345 + c346 + c238 * c120 + c3 * c347 + c346 + c345 + c240 * c118 + c2 * ( (  - 2 * c119)  / c136 - ( c260 * c239)  / c261) )  + c344 + c343 + c242 * c121 + c4 * 2 * ( 2 * c118 * c238 + c238 * c118 + c5 * c347) )  + c342 + c341 + c249 * c123 + c8 * 0.033774 * ( c332 + c331 + c330 + c248 * c87 + c21 * c348) )  / c28 - c293 + ( c349 + c350 + c250 * c131 + c40 * 4 * ( c232 * c238 + c118 * c337 + c238 * c232 + c105 * c347)  + c350 + c349 + c251 * c130 + c34 * ( c340 + c339 + c338 + c248 * c113 + c39 * c348) )  / c41) ;


            return result;
        }
    }
}

