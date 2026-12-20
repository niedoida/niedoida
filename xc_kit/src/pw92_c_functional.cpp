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
            const double c2 = rhoa - rhob;
            const double c3 = c2 / c1;
            const double c4 = std::pow(c3, 4);
            const double c5 = 1 - c4;
            const double c6 = 4. * Pi * c1;
            const double c7 = 3. / c6;
            const double c8 = 1. / 3.;
            const double c9 = std::pow(c7, c8);
            const double c10 = 0.11125 * c9 + 1;
            const double c11 = std::sqrt(c9);
            const double c12 = std::sqrt(c7);
            const double c13 = 2. / 3.;
            const double c14 = std::pow(c7, c13);
            const double c15 = 0.033774 * ( 10.357 * c11 + 3.6231 * c9 + 0.88026 * c12 + 0.49671 * c14) ;
            const double c16 = 1. / c15 + 1;
            const double c17 = std::log(c16);
            const double c18 = c10 * c17;
            const double c19 = 0.9999999999999999 * c2;
            const double c20 = c19 / c1;
            const double c21 = c20 + 1.;
            const double c22 = 4. / 3.;
            const double c23 = 1. - c20;
            const double c24 = std::pow(c21, c22) + std::pow(c23, c22) - 2.;
            const double c25 = 0.033774 * c18 * c24;
            const double c26 = std::pow(2., c8) - 1.;
            const double c27 = 3.419842 * c26;
            const double c28 = 0.21370 * c9 + 1;
            const double c29 = 0.062182 * ( 7.5957 * c11 + 3.5876 * c9 + 1.6382 * c12 + 0.49294 * c14) ;
            const double c30 = 1. / c29 + 1;
            const double c31 = std::log(c30);
            const double c32 = 0.062182 * c28 * c31;
            const double c33 = 0.20548 * c9 + 1;
            const double c34 = 0.03109 * ( 14.1189 * c11 + 6.1977 * c9 + 3.3662 * c12 + 0.62517 * c14) ;
            const double c35 = 1. / c34 + 1;
            const double c36 = std::log(c35);
            const double c37 = c32 - 0.03109 * c33 * c36;
            const double c38 = c37 * c24;
            const double c39 = 2. * c26;
            const double c40 = ( c5 * c25)  / c27 - c32 + ( c4 * c38)  / c39;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c40;
            if (rhoa < eps) {
                const double c41 = std::pow((  - rhob)  / rhob, 4);
                const double c42 = 3. / ( 4. * Pi * rhob) ;
                const double c43 = std::pow(c42, c8);
                const double c44 = std::sqrt(c43);
                const double c45 = std::sqrt(c42);
                const double c46 = std::pow(c42, c13);
                const double c47 = ( -0.9999999999999999 * rhob)  / rhob;
                const double c48 = std::pow(c47 + 1., c22) + std::pow(1. - c47, c22) - 2.;
                const double c49 = 0.062182 * ( 0.21370 * c43 + 1)  * std::log(1. / ( 0.062182 * ( 7.5957 * c44 + 3.5876 * c43 + 1.6382 * c45 + 0.49294 * c46) )  + 1);
                result.e = rhob * ( ( ( 1 - c41)  * 0.033774 * ( 0.11125 * c43 + 1)  * std::log(1. / ( 0.033774 * ( 10.357 * c44 + 3.6231 * c43 + 0.88026 * c45 + 0.49671 * c46) )  + 1) * c48)  / c27 - c49 + ( c41 * ( c49 - 0.03109 * ( 0.20548 * c43 + 1)  * std::log(1. / ( 0.03109 * ( 14.1189 * c44 + 6.1977 * c43 + 3.3662 * c45 + 0.62517 * c46) )  + 1))  * c48)  / c39) ;
            }
            if (rhob < eps) {
                const double c50 = 3. / ( 4. * Pi * rhoa) ;
                const double c51 = std::pow(c50, c8);
                const double c52 = std::sqrt(c51);
                const double c53 = std::sqrt(c50);
                const double c54 = std::pow(c50, c13);
                const double c55 = 0.062182 * ( 0.21370 * c51 + 1)  * std::log(1. / ( 0.062182 * ( 7.5957 * c52 + 3.5876 * c51 + 1.6382 * c53 + 0.49294 * c54) )  + 1);
                const double c56 = ( 0.9999999999999999 * rhoa)  / rhoa;
                result.e = rhoa * ( ( ( c55 - 0.03109 * ( 0.20548 * c51 + 1)  * std::log(1. / ( 0.03109 * ( 14.1189 * c52 + 6.1977 * c51 + 3.3662 * c53 + 0.62517 * c54) )  + 1))  * ( std::pow(c56 + 1., c22) + std::pow(1. - c56, c22) - 2.) )  / c39 - c55) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c57 = std::pow(c3, 3);
            const double c58 = 1 / c1;
            const double c59 = std::pow(c1, 2);
            const double c60 = c2 / c59;
            const double c61 = c58 - c60;
            const double c62 = 4 * c57 * c61;
            const double c63 =  - c62;
            const double c64 = c8 - 1;
            const double c65 = c8 * std::pow(c7, c64);
            const double c66 = 4. * Pi;
            const double c67 = -3. * c66;
            const double c68 = std::pow(c6, 2);
            const double c69 = c67 / c68;
            const double c70 = c65 * c69;
            const double c71 = 0.11125 * c70;
            const double c72 = 2 * c11;
            const double c73 = c70 / c72;
            const double c74 = 2 * c12;
            const double c75 = c69 / c74;
            const double c76 = c13 - 1;
            const double c77 = c13 * std::pow(c7, c76);
            const double c78 = c77 * c69;
            const double c79 = 0.033774 * ( 10.357 * c73 + 3.6231 * c70 + 0.88026 * c75 + 0.49671 * c78) ;
            const double c80 =  - c79;
            const double c81 = std::pow(c15, 2);
            const double c82 = c80 / c81;
            const double c83 = c82 / c16;
            const double c84 = c17 * c71 + c10 * c83;
            const double c85 = c24 * c84;
            const double c86 = c22 - 1;
            const double c87 = c22 * std::pow(c21, c86);
            const double c88 = 0.9999999999999999 / c1;
            const double c89 = c19 / c59;
            const double c90 = c88 - c89;
            const double c91 = c22 * std::pow(c23, c86);
            const double c92 =  - c90;
            const double c93 = c87 * c90 + c91 * c92;
            const double c94 = 0.033774 * ( c85 + c18 * c93) ;
            const double c95 = 0.2137 * c70;
            const double c96 = 0.062182 * ( 7.5957 * c73 + 3.5876 * c70 + 1.6382 * c75 + 0.49294 * c78) ;
            const double c97 =  - c96;
            const double c98 = std::pow(c29, 2);
            const double c99 = c97 / c98;
            const double c100 = c99 / c30;
            const double c101 = 0.062182 * ( c31 * c95 + c28 * c100) ;
            const double c102 = 0.20548 * c70;
            const double c103 = 0.03109 * ( 0.141189e2 * c73 + 6.1977 * c70 + 3.3662 * c75 + 0.62517 * c78) ;
            const double c104 =  - c103;
            const double c105 = std::pow(c34, 2);
            const double c106 = c104 / c105;
            const double c107 = c106 / c35;
            const double c108 = c101 - 0.03109 * ( c36 * c102 + c33 * c107) ;
            const double c109 = c24 * c108;
            const double c110 = c109 + c37 * c93;
            const double c111 = ( c25 * c63 + c5 * c94)  / c27 - c101 + ( c38 * c62 + c4 * c110)  / c39;
            const double c112 =  - ( c58 + c60) ;
            const double c113 = 4 * c57 * c112;
            const double c114 =  - c113;
            const double c115 =  - ( c88 + c89) ;
            const double c116 =  - c115;
            const double c117 = c87 * c115 + c91 * c116;
            const double c118 = 0.033774 * ( c85 + c18 * c117) ;
            const double c119 = c109 + c37 * c117;
            const double c120 = ( c25 * c114 + c5 * c118)  / c27 - c101 + ( c38 * c113 + c4 * c119)  / c39;
            if (rhoa >= eps)
                result.de_dra = c40 + c1 * c111;
            if (rhob >= eps)
                result.de_drb = c40 + c1 * c120;


            if (n < 2)
                return result;

            // Second derivatives

            const double c121 = std::pow(c3, 2);
            const double c122 = 3 * c121 * c61;
            const double c123 = -1 / c59;
            const double c124 = 1 / c59;
            const double c125 = 2 * c1;
            const double c126 = c125 * c2;
            const double c127 = std::pow(c59, 2);
            const double c128 = c126 / c127;
            const double c129 = c123 - ( c124 - c128) ;
            const double c130 = 4 * ( c61 * c122 + c57 * c129) ;
            const double c131 =  - c130;
            const double c132 = c64 - 1;
            const double c133 = c64 * std::pow(c7, c132);
            const double c134 = c8 * c133 * c69;
            const double c135 = 2 * c6 * c66;
            const double c136 =  - c135 * c67;
            const double c137 = std::pow(c68, 2);
            const double c138 = c136 / c137;
            const double c139 = c69 * c134 + c65 * c138;
            const double c140 = 0.11125 * c139;
            const double c141 = 2 * c73;
            const double c142 = c141 * c70;
            const double c143 = std::pow(c72, 2);
            const double c144 = c139 / c72 - c142 / c143;
            const double c145 = 2 * c75;
            const double c146 = c145 * c69;
            const double c147 = std::pow(c74, 2);
            const double c148 = c138 / c74 - c146 / c147;
            const double c149 = c76 - 1;
            const double c150 = c76 * std::pow(c7, c149);
            const double c151 = c13 * c150 * c69;
            const double c152 = c69 * c151 + c77 * c138;
            const double c153 = 0.033774 * ( 10.357 * c144 + 3.6231 * c139 + 0.88026 * c148 + 0.49671 * c152) ;
            const double c154 =  - c153;
            const double c155 = 2 * c15 * c79;
            const double c156 = c155 * c80;
            const double c157 = std::pow(c81, 2);
            const double c158 = c154 / c81 - c156 / c157;
            const double c159 = std::pow(c82, 2);
            const double c160 = std::pow(c16, 2);
            const double c161 = c158 / c16 - c159 / c160;
            const double c162 = c71 * c83 + c17 * c140 + c83 * c71 + c10 * c161;
            const double c163 = c24 * c162;
            const double c164 = c93 * c84;
            const double c165 = c86 - 1;
            const double c166 = c86 * std::pow(c21, c165);
            const double c167 = c22 * c166 * c90;
            const double c168 = -0.9999999999999999 / c59;
            const double c169 = 0.9999999999999999 / c59;
            const double c170 = c125 * c19;
            const double c171 = c170 / c127;
            const double c172 = c168 - ( c169 - c171) ;
            const double c173 = c86 * std::pow(c23, c165);
            const double c174 = c22 * c173 * c92;
            const double c175 =  - c172;
            const double c176 = c90 * c167 + c87 * c172 + c92 * c174 + c91 * c175;
            const double c177 = 0.033774 * ( c84 * c93 + c163 + c164 + c18 * c176) ;
            const double c178 = 0.2137 * c139;
            const double c179 = 0.062182 * ( 7.5957 * c144 + 3.5876 * c139 + 1.6382 * c148 + 0.49294 * c152) ;
            const double c180 =  - c179;
            const double c181 = 2 * c29 * c96;
            const double c182 = c181 * c97;
            const double c183 = std::pow(c98, 2);
            const double c184 = c180 / c98 - c182 / c183;
            const double c185 = std::pow(c99, 2);
            const double c186 = std::pow(c30, 2);
            const double c187 = c184 / c30 - c185 / c186;
            const double c188 = 0.062182 * ( c95 * c100 + c31 * c178 + c100 * c95 + c28 * c187) ;
            const double c189 = 0.20548 * c139;
            const double c190 = 0.03109 * ( 0.141189e2 * c144 + 6.1977 * c139 + 3.3662 * c148 + 0.62517 * c152) ;
            const double c191 =  - c190;
            const double c192 = 2 * c34 * c103;
            const double c193 = c192 * c104;
            const double c194 = std::pow(c105, 2);
            const double c195 = c191 / c105 - c193 / c194;
            const double c196 = std::pow(c106, 2);
            const double c197 = std::pow(c35, 2);
            const double c198 = c195 / c35 - c196 / c197;
            const double c199 = c188 - 0.03109 * ( c102 * c107 + c36 * c189 + c107 * c102 + c33 * c198) ;
            const double c200 = c24 * c199;
            const double c201 = c93 * c108;
            const double c202 = c108 * c93 + c200 + c201 + c37 * c176;
            const double c203 = ( c63 * c94 + c25 * c131 + c94 * c63 + c5 * c177)  / c27 - c188 + ( c62 * c110 + c38 * c130 + c110 * c62 + c4 * c202)  / c39;
            const double c204 = 3 * c121 * c112;
            const double c205 =  - ( c124 + c128) ;
            const double c206 = c123 - c205;
            const double c207 = 4 * ( c61 * c204 + c57 * c206) ;
            const double c208 =  - c207;
            const double c209 = c84 * c117 + c163;
            const double c210 = c22 * c166 * c115;
            const double c211 =  - ( c169 + c171) ;
            const double c212 = c168 - c211;
            const double c213 = c22 * c173 * c116;
            const double c214 =  - c212;
            const double c215 = c90 * c210 + c87 * c212 + c92 * c213 + c91 * c214;
            const double c216 = 0.033774 * ( c209 + c164 + c18 * c215) ;
            const double c217 = c108 * c117 + c200;
            const double c218 = c217 + c201 + c37 * c215;
            const double c219 = ( c63 * c118 + c25 * c208 + c94 * c114 + c5 * c216)  / c27 - c188 + ( c62 * c119 + c38 * c207 + c110 * c113 + c4 * c218)  / c39;
            const double c220 =  - ( c123 + c205) ;
            const double c221 = 4 * ( c112 * c204 + c57 * c220) ;
            const double c222 =  - c221;
            const double c223 =  - ( c168 + c211) ;
            const double c224 =  - c223;
            const double c225 = c115 * c210 + c87 * c223 + c116 * c213 + c91 * c224;
            const double c226 = 0.033774 * ( c209 + c117 * c84 + c18 * c225) ;
            const double c227 = c217 + c117 * c108 + c37 * c225;
            const double c228 = ( c114 * c118 + c25 * c222 + c118 * c114 + c5 * c226)  / c27 - c188 + ( c113 * c119 + c38 * c221 + c119 * c113 + c4 * c227)  / c39;
            if (rhoa >= eps)
                result.d2e_drara = c111 + c111 + c1 * c203;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c120 + c111 + c1 * c219;
            if (rhob >= eps)
                result.d2e_drbrb = c120 + c120 + c1 * c228;


            if (n < 3)
                return result;

            // Third derivatives

            const double c229 = c94 * c131;
            const double c230 = c63 * c177;
            const double c231 = c125 / c127;
            const double c232 = (  - c125)  / c127;
            const double c233 = 2 * c2;
            const double c234 = 2 * c59 * c125;
            const double c235 = std::pow(c127, 2);
            const double c236 = ( c234 * c126)  / c235;
            const double c237 = 4 * ( c122 * c129 + c61 * 3 * ( c61 * 2 * c3 * c61 + c121 * c129)  + c129 * c122 + c57 * ( c231 - ( c232 - ( ( c233 + c125)  / c127 - c236) ) ) ) ;
            const double c238 = c93 * c162;
            const double c239 = c84 * c176;
            const double c240 = c83 * c140;
            const double c241 = c71 * c161;
            const double c242 = (  - c67 * 2 * std::pow(c66, 2))  / c137 - ( 2 * c68 * c135 * c136)  / std::pow(c137, 2);
            const double c243 = c134 * c138 + c69 * c8 * ( c69 * c64 * c132 * std::pow(c7, c132 - 1) * c69 + c133 * c138)  + c138 * c134 + c65 * c242;
            const double c244 = c141 * c139;
            const double c245 = c243 / c72 - c244 / c143 - ( ( c70 * 2 * c144 + c244)  / c143 - ( 2 * c72 * c141 * c142)  / std::pow(c143, 2)) ;
            const double c246 = c145 * c138;
            const double c247 = c242 / c74 - c246 / c147 - ( ( c69 * 2 * c148 + c246)  / c147 - ( 2 * c74 * c145 * c146)  / std::pow(c147, 2)) ;
            const double c248 = c151 * c138 + c69 * c13 * ( c69 * c76 * c149 * std::pow(c7, c149 - 1) * c69 + c150 * c138)  + c138 * c151 + c77 * c242;
            const double c249 = c155 * c154;
            const double c250 = c82 * c158;
            const double c251 = c24 * ( c240 + c241 + c140 * c83 + c17 * 0.11125 * c243 + c241 + c240 + c161 * c71 + c10 * ( ( (  - 0.033774 * ( 10.357 * c245 + 3.6231 * c243 + 0.88026 * c247 + 0.49671 * c248) )  / c81 - c249 / c157 - ( ( c80 * 2 * ( std::pow(c79, 2) + c15 * c153)  + c249)  / c157 - ( 2 * c81 * c155 * c156)  / std::pow(c157, 2)) )  / c16 - c250 / c160 - ( ( 2 * c250)  / c160 - ( 2 * c16 * c82 * c159)  / std::pow(c160, 2)) ) ) ;
            const double c252 = c176 * c84;
            const double c253 = c165 - 1;
            const double c254 = c165 * std::pow(c21, c253);
            const double c255 = 0.9999999999999999 * c125;
            const double c256 = c255 / c127;
            const double c257 = ( -0.9999999999999999 * c125)  / c127;
            const double c258 = 2 * c19;
            const double c259 = ( c234 * c170)  / c235;
            const double c260 = c256 - ( c257 - ( ( c258 + c255)  / c127 - c259) ) ;
            const double c261 = c165 * std::pow(c23, c253);
            const double c262 = c167 * c172 + c90 * c22 * ( c90 * c86 * c254 * c90 + c166 * c172)  + c172 * c167 + c87 * c260 + c174 * c175 + c92 * c22 * ( c92 * c86 * c261 * c92 + c173 * c175)  + c175 * c174 + c91 * (  - c260) ;
            const double c263 = c100 * c178;
            const double c264 = c95 * c187;
            const double c265 = c181 * c180;
            const double c266 = c99 * c184;
            const double c267 = 0.062182 * ( c263 + c264 + c178 * c100 + c31 * 0.2137 * c243 + c264 + c263 + c187 * c95 + c28 * ( ( (  - 0.062182 * ( 7.5957 * c245 + 3.5876 * c243 + 1.6382 * c247 + 0.49294 * c248) )  / c98 - c265 / c183 - ( ( c97 * 2 * ( std::pow(c96, 2) + c29 * c179)  + c265)  / c183 - ( 2 * c98 * c181 * c182)  / std::pow(c183, 2)) )  / c30 - c266 / c186 - ( ( 2 * c266)  / c186 - ( 2 * c30 * c99 * c185)  / std::pow(c186, 2)) ) ) ;
            const double c268 = c110 * c130;
            const double c269 = c62 * c202;
            const double c270 = c93 * c199;
            const double c271 = c108 * c176;
            const double c272 = c107 * c189;
            const double c273 = c102 * c198;
            const double c274 = c192 * c191;
            const double c275 = c106 * c195;
            const double c276 = c24 * ( c267 - 0.03109 * ( c272 + c273 + c189 * c107 + c36 * 0.20548 * c243 + c273 + c272 + c198 * c102 + c33 * ( ( (  - 0.03109 * ( 0.141189e2 * c245 + 6.1977 * c243 + 3.3662 * c247 + 0.62517 * c248) )  / c105 - c274 / c194 - ( ( c104 * 2 * ( std::pow(c103, 2) + c34 * c190)  + c274)  / c194 - ( 2 * c105 * c192 * c193)  / std::pow(c194, 2)) )  / c35 - c275 / c197 - ( ( 2 * c275)  / c197 - ( 2 * c35 * c106 * c196)  / std::pow(c197, 2)) ) ) ) ;
            const double c277 = c176 * c108;
            const double c278 = c94 * c208;
            const double c279 = c63 * c216;
            const double c280 = 2 * c3 * c112;
            const double c281 = ( c233 - c125)  / c127 - c236;
            const double c282 = 4 * ( c122 * c206 + c61 * 3 * ( c61 * c280 + c121 * c206)  + c129 * c204 + c57 * ( c231 - ( c232 - c281) ) ) ;
            const double c283 = c84 * c215;
            const double c284 = c162 * c117 + c251;
            const double c285 = c283 + c238;
            const double c286 = c86 * c254 * c115;
            const double c287 = ( c258 - c255)  / c127 - c259;
            const double c288 = c256 - ( c257 - c287) ;
            const double c289 = c86 * c261 * c116;
            const double c290 = c167 * c212 + c90 * c22 * ( c90 * c286 + c166 * c212)  + c172 * c210 + c87 * c288 + c174 * c214 + c92 * c22 * ( c92 * c289 + c173 * c214)  + c175 * c213 + c91 * (  - c288) ;
            const double c291 = c110 * c207;
            const double c292 = c62 * c218;
            const double c293 = c108 * c215;
            const double c294 = c199 * c117 + c276;
            const double c295 = c293 + c270;
            const double c296 = 3 * ( c112 * c280 + c121 * c220) ;
            const double c297 =  - ( c232 + c281) ;
            const double c298 = 4 * ( c204 * c206 + c61 * c296 + c206 * c204 + c57 * ( c231 - c297) ) ;
            const double c299 = c117 * c162;
            const double c300 = c84 * c225;
            const double c301 = c299 + c300 + c284;
            const double c302 = c22 * ( c115 * c286 + c166 * c223) ;
            const double c303 =  - ( c257 + c287) ;
            const double c304 = c256 - c303;
            const double c305 = c22 * ( c116 * c289 + c173 * c224) ;
            const double c306 = c210 * c212 + c90 * c302 + c212 * c210 + c87 * c304 + c213 * c214 + c92 * c305 + c214 * c213 + c91 * (  - c304) ;
            const double c307 = c117 * c199;
            const double c308 = c108 * c225;
            const double c309 = c307 + c308 + c294;
            const double c310 = c118 * c222;
            const double c311 = c114 * c226;
            const double c312 = 4 * ( c204 * c220 + c112 * c296 + c220 * c204 + c57 * (  - ( c231 + c297) ) ) ;
            const double c313 =  - ( c256 + c303) ;
            const double c314 = c210 * c223 + c115 * c302 + c223 * c210 + c87 * c313 + c213 * c224 + c116 * c305 + c224 * c213 + c91 * (  - c313) ;
            const double c315 = c119 * c221;
            const double c316 = c113 * c227;
            if (rhoa >= eps)
                result.d3e_drarara = c203 + c203 + c203 + c1 * ( ( c229 + c230 + c131 * c94 + c25 * (  - c237)  + c230 + c229 + c177 * c63 + c5 * 0.033774 * ( c238 + c239 + c162 * c93 + c251 + c239 + c238 + c252 + c18 * c262) )  / c27 - c267 + ( c268 + c269 + c130 * c110 + c38 * c237 + c269 + c268 + c202 * c62 + c4 * ( c270 + c271 + c199 * c93 + c276 + c271 + c270 + c277 + c37 * c262) )  / c39) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c219 + c219 + c203 + c1 * ( ( c278 + c279 + c131 * c118 + c25 * (  - c282)  + c279 + c278 + c177 * c114 + c5 * 0.033774 * ( c238 + c283 + c284 + c285 + c252 + c18 * c290) )  / c27 - c267 + ( c291 + c292 + c130 * c119 + c38 * c282 + c292 + c291 + c202 * c113 + c4 * ( c270 + c293 + c294 + c295 + c277 + c37 * c290) )  / c39) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c228 + c219 + c219 + c1 * ( ( c118 * c208 + c63 * c226 + c208 * c118 + c25 * (  - c298)  + c114 * c216 + c94 * c222 + c216 * c114 + c5 * 0.033774 * ( c301 + c285 + c215 * c84 + c18 * c306) )  / c27 - c267 + ( c119 * c207 + c62 * c227 + c207 * c119 + c38 * c298 + c113 * c218 + c110 * c221 + c218 * c113 + c4 * ( c309 + c295 + c215 * c108 + c37 * c306) )  / c39) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c228 + c228 + c228 + c1 * ( ( c310 + c311 + c222 * c118 + c25 * (  - c312)  + c311 + c310 + c226 * c114 + c5 * 0.033774 * ( c301 + c300 + c299 + c225 * c84 + c18 * c314) )  / c27 - c267 + ( c315 + c316 + c221 * c119 + c38 * c312 + c316 + c315 + c227 * c113 + c4 * ( c309 + c308 + c307 + c225 * c108 + c37 * c314) )  / c39) ;


            return result;
        }
    }
}

