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
            const double c19 = 1. / c18;
            const double c20 = std::log1p(c19);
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
            const double c31 = 1. / c30;
            const double c32 = std::log1p(c31);
            const double c33 = 0.062182 * c29 * c32;
            const double c34 = std::pow(c5, 4);
            const double c35 = 0.20548 * c12 + 1;
            const double c36 = 0.03109 * ( 14.1189 * c14 + 6.1977 * c12 + 3.3662 * c15 + 0.62517 * c17) ;
            const double c37 = 1. / c36;
            const double c38 = std::log1p(c37);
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
                const double c50 = 0.062182 * ( 0.21370 * c45 + 1)  * std::log1p(1. / ( 0.062182 * ( 7.5957 * c46 + 3.5876 * c45 + 1.6382 * c47 + 0.49294 * c48) ) );
                result.e = rhob * ( ( 0 * ( 2 * rhob)  / rhob * ( std::pow(c43, 2) + 1)  * 0.033774 * ( 0.11125 * c45 + 1)  * std::log1p(1. / ( 0.033774 * ( 10.357 * c46 + 3.6231 * c45 + 0.88026 * c47 + 0.49671 * c48) ) ) * c49)  / c28 - c50 + ( std::pow(c43, 4) * ( c50 - 0.03109 * ( 0.20548 * c45 + 1)  * std::log1p(1. / ( 0.03109 * ( 14.1189 * c46 + 6.1977 * c45 + 3.3662 * c47 + 0.62517 * c48) ) ))  * c49)  / c41) ;
            }
            if (rhob < eps) {
                const double c51 = 1;
                const double c52 = 3. / ( 4. * Pi * rhoa) ;
                const double c53 = std::pow(c52, c11);
                const double c54 = std::sqrt(c53);
                const double c55 = std::sqrt(c52);
                const double c56 = std::pow(c52, c16);
                const double c57 = std::pow(( 1.9999999999999999 * rhoa + 0.)  / rhoa, c23) + std::pow(( 0.1e-15 * rhoa + 0.)  / rhoa, c23) - 2.;
                const double c58 = 0.062182 * ( 0.21370 * c53 + 1)  * std::log1p(1. / ( 0.062182 * ( 7.5957 * c54 + 3.5876 * c53 + 1.6382 * c55 + 0.49294 * c56) ) );
                result.e = rhoa * ( ( ( 2 * rhoa)  / rhoa * 0 * ( std::pow(c51, 2) + 1)  * 0.033774 * ( 0.11125 * c53 + 1)  * std::log1p(1. / ( 0.033774 * ( 10.357 * c54 + 3.6231 * c53 + 0.88026 * c55 + 0.49671 * c56) ) ) * c57)  / c28 - c58 + ( std::pow(c51, 4) * ( c58 - 0.03109 * ( 0.20548 * c53 + 1)  * std::log1p(1. / ( 0.03109 * ( 14.1189 * c54 + 6.1977 * c53 + 3.3662 * c55 + 0.62517 * c56) ) ))  * c57)  / c41) ;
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
            const double c86 = c19 + 1;
            const double c87 = c85 / c86;
            const double c88 = c20 * c74 + c13 * c87;
            const double c89 = c25 * c88;
            const double c90 = c23 - 1;
            const double c91 = c23 * std::pow(c22, c90);
            const double c92 = 1.9999999999999998 * rhob;
            const double c93 = c92 / c60;
            const double c94 = c23 * std::pow(c24, c90);
            const double c95 = -1.9999999999999998 * rhob;
            const double c96 = c95 / c60;
            const double c97 = c91 * c93 + c94 * c96;
            const double c98 = 0.033774 * ( c89 + c21 * c97) ;
            const double c99 = 0.2137 * c73;
            const double c100 = 0.062182 * ( 7.5957 * c76 + 3.5876 * c73 + 1.6382 * c78 + 0.49294 * c81) ;
            const double c101 =  - c100;
            const double c102 = std::pow(c30, 2);
            const double c103 = c101 / c102;
            const double c104 = c31 + 1;
            const double c105 = c103 / c104;
            const double c106 = 0.062182 * ( c32 * c99 + c29 * c105) ;
            const double c107 = std::pow(c5, 3);
            const double c108 = 4 * c107 * c61;
            const double c109 = 0.20548 * c73;
            const double c110 = 0.03109 * ( 0.141189e2 * c76 + 6.1977 * c73 + 3.3662 * c78 + 0.62517 * c81) ;
            const double c111 =  - c110;
            const double c112 = std::pow(c36, 2);
            const double c113 = c111 / c112;
            const double c114 = c37 + 1;
            const double c115 = c113 / c114;
            const double c116 = c106 - 0.03109 * ( c38 * c109 + c35 * c115) ;
            const double c117 = c25 * c116;
            const double c118 = c117 + c39 * c97;
            const double c119 = ( c26 * c66 + c8 * c98)  / c28 - c106 + ( c40 * c108 + c34 * c118)  / c41;
            const double c120 = -2 * rhoa;
            const double c121 = c120 / c60;
            const double c122 = 2 * rhoa;
            const double c123 = c122 / c60;
            const double c124 = c3 * c121 + c2 * c123;
            const double c125 = 2 * c5 * c121;
            const double c126 = c7 * c124 + c4 * c125;
            const double c127 = -1.9999999999999998 * rhoa;
            const double c128 = c127 / c60;
            const double c129 = 1.9999999999999998 * rhoa;
            const double c130 = c129 / c60;
            const double c131 = c91 * c128 + c94 * c130;
            const double c132 = 0.033774 * ( c89 + c21 * c131) ;
            const double c133 = 4 * c107 * c121;
            const double c134 = c117 + c39 * c131;
            const double c135 = ( c26 * c126 + c8 * c132)  / c28 - c106 + ( c40 * c133 + c34 * c134)  / c41;
            if (rhoa >= eps)
                result.de_dra = c42 + c1 * c119;
            if (rhob >= eps)
                result.de_drb = c42 + c1 * c135;


            if (n < 2)
                return result;

            // Second derivatives

            const double c136 = 2 * c1;
            const double c137 = c136 * c59;
            const double c138 =  - c137;
            const double c139 = std::pow(c60, 2);
            const double c140 = c138 / c139;
            const double c141 = c136 * c62;
            const double c142 =  - c141;
            const double c143 = c142 / c139;
            const double c144 = c61 * c63 + c3 * c140 + c63 * c61 + c2 * c143;
            const double c145 = 2 * ( std::pow(c61, 2) + c5 * c140) ;
            const double c146 = c64 * c65 + c7 * c144 + c65 * c64 + c4 * c145;
            const double c147 = c67 - 1;
            const double c148 = c67 * std::pow(c10, c147);
            const double c149 = c11 * c148 * c72;
            const double c150 = 2 * c9 * c69;
            const double c151 =  - c150 * c70;
            const double c152 = std::pow(c71, 2);
            const double c153 = c151 / c152;
            const double c154 = c72 * c149 + c68 * c153;
            const double c155 = 0.11125 * c154;
            const double c156 = 2 * c76;
            const double c157 = c156 * c73;
            const double c158 = std::pow(c75, 2);
            const double c159 = c154 / c75 - c157 / c158;
            const double c160 = 2 * c78;
            const double c161 = c160 * c72;
            const double c162 = std::pow(c77, 2);
            const double c163 = c153 / c77 - c161 / c162;
            const double c164 = c79 - 1;
            const double c165 = c79 * std::pow(c10, c164);
            const double c166 = c16 * c165 * c72;
            const double c167 = c72 * c166 + c80 * c153;
            const double c168 = 0.033774 * ( 10.357 * c159 + 3.6231 * c154 + 0.88026 * c163 + 0.49671 * c167) ;
            const double c169 =  - c168;
            const double c170 = 2 * c18 * c82;
            const double c171 = c170 * c83;
            const double c172 = std::pow(c84, 2);
            const double c173 = c169 / c84 - c171 / c172;
            const double c174 = std::pow(c85, 2);
            const double c175 = std::pow(c86, 2);
            const double c176 = c173 / c86 - c174 / c175;
            const double c177 = c74 * c87 + c20 * c155 + c87 * c74 + c13 * c176;
            const double c178 = c25 * c177;
            const double c179 = c97 * c88;
            const double c180 = c90 - 1;
            const double c181 = c90 * std::pow(c22, c180);
            const double c182 = c23 * c181 * c93;
            const double c183 = c136 * c92;
            const double c184 =  - c183;
            const double c185 = c184 / c139;
            const double c186 = c90 * std::pow(c24, c180);
            const double c187 = c23 * c186 * c96;
            const double c188 = c136 * c95;
            const double c189 =  - c188;
            const double c190 = c189 / c139;
            const double c191 = c93 * c182 + c91 * c185 + c96 * c187 + c94 * c190;
            const double c192 = 0.033774 * ( c88 * c97 + c178 + c179 + c21 * c191) ;
            const double c193 = 0.2137 * c154;
            const double c194 = 0.062182 * ( 7.5957 * c159 + 3.5876 * c154 + 1.6382 * c163 + 0.49294 * c167) ;
            const double c195 =  - c194;
            const double c196 = 2 * c30 * c100;
            const double c197 = c196 * c101;
            const double c198 = std::pow(c102, 2);
            const double c199 = c195 / c102 - c197 / c198;
            const double c200 = std::pow(c103, 2);
            const double c201 = std::pow(c104, 2);
            const double c202 = c199 / c104 - c200 / c201;
            const double c203 = 0.062182 * ( c99 * c105 + c32 * c193 + c105 * c99 + c29 * c202) ;
            const double c204 = 3 * c6 * c61;
            const double c205 = 4 * ( c61 * c204 + c107 * c140) ;
            const double c206 = 0.20548 * c154;
            const double c207 = 0.03109 * ( 0.141189e2 * c159 + 6.1977 * c154 + 3.3662 * c163 + 0.62517 * c167) ;
            const double c208 =  - c207;
            const double c209 = 2 * c36 * c110;
            const double c210 = c209 * c111;
            const double c211 = std::pow(c112, 2);
            const double c212 = c208 / c112 - c210 / c211;
            const double c213 = std::pow(c113, 2);
            const double c214 = std::pow(c114, 2);
            const double c215 = c212 / c114 - c213 / c214;
            const double c216 = c203 - 0.03109 * ( c109 * c115 + c38 * c206 + c115 * c109 + c35 * c215) ;
            const double c217 = c25 * c216;
            const double c218 = c97 * c116;
            const double c219 = c116 * c97 + c217 + c218 + c39 * c191;
            const double c220 = ( c66 * c98 + c26 * c146 + c98 * c66 + c8 * c192)  / c28 - c203 + ( c108 * c118 + c40 * c205 + c118 * c108 + c34 * c219)  / c41;
            const double c221 = 2 / c60;
            const double c222 = c221 - c137 / c139;
            const double c223 =  - ( c221 + c141 / c139) ;
            const double c224 = c61 * c123 + c3 * c222 + c63 * c121 + c2 * c223;
            const double c225 = 2 * ( c61 * c121 + c5 * c222) ;
            const double c226 = c64 * c125 + c7 * c224 + c65 * c124 + c4 * c225;
            const double c227 = c88 * c131 + c178;
            const double c228 = c23 * c181 * c128;
            const double c229 = 1.9999999999999998 / c60;
            const double c230 = c229 - c183 / c139;
            const double c231 = c23 * c186 * c130;
            const double c232 =  - ( c229 + c188 / c139) ;
            const double c233 = c93 * c228 + c91 * c230 + c96 * c231 + c94 * c232;
            const double c234 = 0.033774 * ( c227 + c179 + c21 * c233) ;
            const double c235 = 3 * c6 * c121;
            const double c236 = 4 * ( c61 * c235 + c107 * c222) ;
            const double c237 = c116 * c131 + c217;
            const double c238 = c237 + c218 + c39 * c233;
            const double c239 = ( c66 * c132 + c26 * c226 + c98 * c126 + c8 * c234)  / c28 - c203 + ( c108 * c134 + c40 * c236 + c118 * c133 + c34 * c238)  / c41;
            const double c240 =  - c136 * c120;
            const double c241 = c240 / c139;
            const double c242 =  - c136 * c122;
            const double c243 = c242 / c139;
            const double c244 = c121 * c123 + c3 * c241 + c123 * c121 + c2 * c243;
            const double c245 = 2 * ( std::pow(c121, 2) + c5 * c241) ;
            const double c246 = c124 * c125 + c7 * c244 + c125 * c124 + c4 * c245;
            const double c247 =  - c136 * c127;
            const double c248 = c247 / c139;
            const double c249 =  - c136 * c129;
            const double c250 = c249 / c139;
            const double c251 = c128 * c228 + c91 * c248 + c130 * c231 + c94 * c250;
            const double c252 = 0.033774 * ( c227 + c131 * c88 + c21 * c251) ;
            const double c253 = 4 * ( c121 * c235 + c107 * c241) ;
            const double c254 = c237 + c131 * c116 + c39 * c251;
            const double c255 = ( c126 * c132 + c26 * c246 + c132 * c126 + c8 * c252)  / c28 - c203 + ( c133 * c134 + c40 * c253 + c134 * c133 + c34 * c254)  / c41;
            if (rhoa >= eps)
                result.d2e_drara = c119 + c119 + c1 * c220;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c135 + c119 + c1 * c239;
            if (rhob >= eps)
                result.d2e_drbrb = c135 + c135 + c1 * c255;


            if (n < 3)
                return result;

            // Third derivatives

            const double c256 = c98 * c146;
            const double c257 = c66 * c192;
            const double c258 = c65 * c144;
            const double c259 = c64 * c145;
            const double c260 = c63 * c140;
            const double c261 = c61 * c143;
            const double c262 = 2 * c59;
            const double c263 = 2 * c60 * c136;
            const double c264 = std::pow(c139, 2);
            const double c265 = ( c263 * c138)  / c264;
            const double c266 = (  - c262)  / c139 - c265;
            const double c267 = 2 * c62;
            const double c268 = ( c263 * c142)  / c264;
            const double c269 = c97 * c177;
            const double c270 = c88 * c191;
            const double c271 = c87 * c155;
            const double c272 = c74 * c176;
            const double c273 = (  - c70 * 2 * std::pow(c69, 2))  / c152 - ( 2 * c71 * c150 * c151)  / std::pow(c152, 2);
            const double c274 = c149 * c153 + c72 * c11 * ( c72 * c67 * c147 * std::pow(c10, c147 - 1) * c72 + c148 * c153)  + c153 * c149 + c68 * c273;
            const double c275 = c156 * c154;
            const double c276 = c274 / c75 - c275 / c158 - ( ( c73 * 2 * c159 + c275)  / c158 - ( 2 * c75 * c156 * c157)  / std::pow(c158, 2)) ;
            const double c277 = c160 * c153;
            const double c278 = c273 / c77 - c277 / c162 - ( ( c72 * 2 * c163 + c277)  / c162 - ( 2 * c77 * c160 * c161)  / std::pow(c162, 2)) ;
            const double c279 = c166 * c153 + c72 * c16 * ( c72 * c79 * c164 * std::pow(c10, c164 - 1) * c72 + c165 * c153)  + c153 * c166 + c80 * c273;
            const double c280 = c170 * c169;
            const double c281 = c85 * c173;
            const double c282 = c25 * ( c271 + c272 + c155 * c87 + c20 * 0.11125 * c274 + c272 + c271 + c176 * c74 + c13 * ( ( (  - 0.033774 * ( 10.357 * c276 + 3.6231 * c274 + 0.88026 * c278 + 0.49671 * c279) )  / c84 - c280 / c172 - ( ( c83 * 2 * ( std::pow(c82, 2) + c18 * c168)  + c280)  / c172 - ( 2 * c84 * c170 * c171)  / std::pow(c172, 2)) )  / c86 - c281 / c175 - ( ( 2 * c281)  / c175 - ( 2 * c86 * c85 * c174)  / std::pow(c175, 2)) ) ) ;
            const double c283 = c191 * c88;
            const double c284 = c180 - 1;
            const double c285 = c180 * std::pow(c22, c284);
            const double c286 = 2 * c92;
            const double c287 = ( c263 * c184)  / c264;
            const double c288 = c180 * std::pow(c24, c284);
            const double c289 = 2 * c95;
            const double c290 = ( c263 * c189)  / c264;
            const double c291 = c182 * c185 + c93 * c23 * ( c93 * c90 * c285 * c93 + c181 * c185)  + c185 * c182 + c91 * ( (  - c286)  / c139 - c287)  + c187 * c190 + c96 * c23 * ( c96 * c90 * c288 * c96 + c186 * c190)  + c190 * c187 + c94 * ( (  - c289)  / c139 - c290) ;
            const double c292 = c105 * c193;
            const double c293 = c99 * c202;
            const double c294 = c196 * c195;
            const double c295 = c103 * c199;
            const double c296 = 0.062182 * ( c292 + c293 + c193 * c105 + c32 * 0.2137 * c274 + c293 + c292 + c202 * c99 + c29 * ( ( (  - 0.062182 * ( 7.5957 * c276 + 3.5876 * c274 + 1.6382 * c278 + 0.49294 * c279) )  / c102 - c294 / c198 - ( ( c101 * 2 * ( std::pow(c100, 2) + c30 * c194)  + c294)  / c198 - ( 2 * c102 * c196 * c197)  / std::pow(c198, 2)) )  / c104 - c295 / c201 - ( ( 2 * c295)  / c201 - ( 2 * c104 * c103 * c200)  / std::pow(c201, 2)) ) ) ;
            const double c297 = c118 * c205;
            const double c298 = c108 * c219;
            const double c299 = c97 * c216;
            const double c300 = c116 * c191;
            const double c301 = c115 * c206;
            const double c302 = c109 * c215;
            const double c303 = c209 * c208;
            const double c304 = c113 * c212;
            const double c305 = c25 * ( c296 - 0.03109 * ( c301 + c302 + c206 * c115 + c38 * 0.20548 * c274 + c302 + c301 + c215 * c109 + c35 * ( ( (  - 0.03109 * ( 0.141189e2 * c276 + 6.1977 * c274 + 3.3662 * c278 + 0.62517 * c279) )  / c112 - c303 / c211 - ( ( c111 * 2 * ( std::pow(c110, 2) + c36 * c207)  + c303)  / c211 - ( 2 * c112 * c209 * c210)  / std::pow(c211, 2)) )  / c114 - c304 / c214 - ( ( 2 * c304)  / c214 - ( 2 * c114 * c113 * c213)  / std::pow(c214, 2)) ) ) ) ;
            const double c306 = c191 * c116;
            const double c307 = c98 * c226;
            const double c308 = c66 * c234;
            const double c309 = c65 * c224;
            const double c310 = c64 * c225;
            const double c311 = c63 * c222;
            const double c312 = c61 * c223;
            const double c313 = 2 * c136;
            const double c314 = c262 + c313;
            const double c315 = (  - c314)  / c139 - c265;
            const double c316 = c267 - c313;
            const double c317 = c88 * c233;
            const double c318 = c177 * c131 + c282;
            const double c319 = c317 + c269;
            const double c320 = c90 * c285 * c128;
            const double c321 = 1.9999999999999998 * c136;
            const double c322 = c286 + c321;
            const double c323 = c90 * c288 * c130;
            const double c324 = c289 - c321;
            const double c325 = c182 * c230 + c93 * c23 * ( c93 * c320 + c181 * c230)  + c185 * c228 + c91 * ( (  - c322)  / c139 - c287)  + c187 * c232 + c96 * c23 * ( c96 * c323 + c186 * c232)  + c190 * c231 + c94 * ( (  - c324)  / c139 - c290) ;
            const double c326 = c118 * c236;
            const double c327 = c108 * c238;
            const double c328 = c116 * c233;
            const double c329 = c216 * c131 + c305;
            const double c330 = c328 + c299;
            const double c331 = ( -2 * c136)  / c139;
            const double c332 = c331 - ( c314 / c139 - ( c263 * c137)  / c264) ;
            const double c333 = c131 * c177;
            const double c334 = c88 * c251;
            const double c335 = c333 + c334 + c318;
            const double c336 = c23 * ( c128 * c320 + c181 * c248) ;
            const double c337 = ( -1.9999999999999998 * c136)  / c139;
            const double c338 = c23 * ( c130 * c323 + c186 * c250) ;
            const double c339 = c228 * c230 + c93 * c336 + c230 * c228 + c91 * ( c337 - ( c322 / c139 - ( c263 * c183)  / c264) )  + c231 * c232 + c96 * c338 + c232 * c231 + c94 * (  - ( c337 + c324 / c139 - ( c263 * c188)  / c264) ) ;
            const double c340 = 3 * ( c121 * c125 + c6 * c241) ;
            const double c341 = c131 * c216;
            const double c342 = c116 * c251;
            const double c343 = c341 + c342 + c329;
            const double c344 = c132 * c246;
            const double c345 = c126 * c252;
            const double c346 = c125 * c244;
            const double c347 = c124 * c245;
            const double c348 = c123 * c241;
            const double c349 = c121 * c243;
            const double c350 = (  - 2 * c120)  / c139 - ( c263 * c240)  / c264;
            const double c351 = c228 * c248 + c128 * c336 + c248 * c228 + c91 * ( (  - 2 * c127)  / c139 - ( c263 * c247)  / c264)  + c231 * c250 + c130 * c338 + c250 * c231 + c94 * ( (  - 2 * c129)  / c139 - ( c263 * c249)  / c264) ;
            const double c352 = c134 * c253;
            const double c353 = c133 * c254;
            if (rhoa >= eps)
                result.d3e_drarara = c220 + c220 + c220 + c1 * ( ( c256 + c257 + c146 * c98 + c26 * ( c258 + c259 + c144 * c65 + c7 * ( c260 + c261 + c140 * c63 + c3 * c266 + c261 + c260 + c143 * c61 + c2 * ( (  - c267)  / c139 - c268) )  + c259 + c258 + c145 * c64 + c4 * 2 * ( 2 * c61 * c140 + c140 * c61 + c5 * c266) )  + c257 + c256 + c192 * c66 + c8 * 0.033774 * ( c269 + c270 + c177 * c97 + c282 + c270 + c269 + c283 + c21 * c291) )  / c28 - c296 + ( c297 + c298 + c205 * c118 + c40 * 4 * ( c204 * c140 + c61 * 3 * ( c61 * c65 + c6 * c140)  + c140 * c204 + c107 * c266)  + c298 + c297 + c219 * c108 + c34 * ( c299 + c300 + c216 * c97 + c305 + c300 + c299 + c306 + c39 * c291) )  / c41) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c239 + c239 + c220 + c1 * ( ( c307 + c308 + c146 * c132 + c26 * ( c309 + c310 + c144 * c125 + c7 * ( c311 + c312 + c140 * c123 + c3 * c315 + c312 + c311 + c143 * c121 + c2 * ( (  - c316)  / c139 - c268) )  + c310 + c309 + c145 * c124 + c4 * 2 * ( 2 * c61 * c222 + c140 * c121 + c5 * c315) )  + c308 + c307 + c192 * c126 + c8 * 0.033774 * ( c269 + c317 + c318 + c319 + c283 + c21 * c325) )  / c28 - c296 + ( c326 + c327 + c205 * c134 + c40 * 4 * ( c204 * c222 + c61 * 3 * ( c61 * c125 + c6 * c222)  + c140 * c235 + c107 * c315)  + c327 + c326 + c219 * c133 + c34 * ( c299 + c328 + c329 + c330 + c306 + c39 * c325) )  / c41) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c255 + c239 + c239 + c1 * ( ( c132 * c226 + c66 * c252 + c226 * c132 + c26 * ( c125 * c224 + c64 * c245 + c224 * c125 + c7 * ( c123 * c222 + c61 * c243 + c222 * c123 + c3 * c332 + c121 * c223 + c63 * c241 + c223 * c121 + c2 * (  - ( c331 + c316 / c139 - ( c263 * c141)  / c264) ) )  + c124 * c225 + c65 * c244 + c225 * c124 + c4 * 2 * ( c121 * c222 + c61 * c241 + c222 * c121 + c5 * c332) )  + c126 * c234 + c98 * c246 + c234 * c126 + c8 * 0.033774 * ( c335 + c319 + c233 * c88 + c21 * c339) )  / c28 - c296 + ( c134 * c236 + c108 * c254 + c236 * c134 + c40 * 4 * ( c235 * c222 + c61 * c340 + c222 * c235 + c107 * c332)  + c133 * c238 + c118 * c253 + c238 * c133 + c34 * ( c343 + c330 + c233 * c116 + c39 * c339) )  / c41) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c255 + c255 + c255 + c1 * ( ( c344 + c345 + c246 * c132 + c26 * ( c346 + c347 + c244 * c125 + c7 * ( c348 + c349 + c241 * c123 + c3 * c350 + c349 + c348 + c243 * c121 + c2 * ( (  - 2 * c122)  / c139 - ( c263 * c242)  / c264) )  + c347 + c346 + c245 * c124 + c4 * 2 * ( 2 * c121 * c241 + c241 * c121 + c5 * c350) )  + c345 + c344 + c252 * c126 + c8 * 0.033774 * ( c335 + c334 + c333 + c251 * c88 + c21 * c351) )  / c28 - c296 + ( c352 + c353 + c253 * c134 + c40 * 4 * ( c235 * c241 + c121 * c340 + c241 * c235 + c107 * c350)  + c353 + c352 + c254 * c133 + c34 * ( c343 + c342 + c341 + c251 * c116 + c39 * c351) )  / c41) ;


            return result;
        }
    }
}

