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
            const double c28 = 0.9999999999999999 * ( rhoa - rhob) ;
            const double c29 = c28 / c1;
            const double c30 = c29 + 1.;
            const double c31 = 4. / 3.;
            const double c32 = 1. - c29;
            const double c33 = std::pow(c30, c31) + std::pow(c32, c31) - 2.;
            const double c34 = 2. * ( std::pow(2., c4) - 1.) ;
            const double c35 = c17 + ( c27 * c33)  / c34;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c35;
            if (rhoa < eps) {
                const double c36 = std::pow(3. / ( 4. * Pi * rhob) , c4);
                const double c37 = std::sqrt(c36);
                const double c38 = c36 + 13.0720 * c37 + 42.7198;
                const double c39 = 2 * c37;
                const double c40 = std::atan(c9 / ( c39 + 13.0720) );
                const double c41 = 0.03109070000 * ( std::log(c36 / c38) + ( 0.26144e2 * c40)  / c9 - ( -0.5350186592e1 * ( std::log(std::pow(c37 + 0.409286, 2) / c38) + ( 0.24506856e2 * c40)  / c9) )  / 37.537128437796) ;
                const double c42 = c36 + 20.1231 * c37 + 101.578;
                const double c43 = std::atan(c20 / ( c39 + 20.1231) );
                const double c44 = ( -0.9999999999999999 * rhob)  / rhob;
                result.e = rhob * ( c41 + ( ( 0.01554535000 * ( std::log(c36 / c42) + ( 0.402462e2 * c43)  / c20 - ( -0.149573794914e2 * ( std::log(std::pow(c37 + 0.743294, 2) / c42) + ( 0.37273024e2 * c43)  / c20) )  / 0.87173106479036e2)  - c41)  * ( std::pow(c44 + 1., c31) + std::pow(1. - c44, c31) - 2.) )  / c34) ;
            }
            if (rhob < eps) {
                const double c45 = std::pow(3. / ( 4. * Pi * rhoa) , c4);
                const double c46 = std::sqrt(c45);
                const double c47 = c45 + 13.0720 * c46 + 42.7198;
                const double c48 = 2 * c46;
                const double c49 = std::atan(c9 / ( c48 + 13.0720) );
                const double c50 = 0.03109070000 * ( std::log(c45 / c47) + ( 0.26144e2 * c49)  / c9 - ( -0.5350186592e1 * ( std::log(std::pow(c46 + 0.409286, 2) / c47) + ( 0.24506856e2 * c49)  / c9) )  / 37.537128437796) ;
                const double c51 = c45 + 20.1231 * c46 + 101.578;
                const double c52 = std::atan(c20 / ( c48 + 20.1231) );
                const double c53 = ( 0.9999999999999999 * rhoa)  / rhoa;
                result.e = rhoa * ( c50 + ( ( 0.01554535000 * ( std::log(c45 / c51) + ( 0.402462e2 * c52)  / c20 - ( -0.149573794914e2 * ( std::log(std::pow(c46 + 0.743294, 2) / c51) + ( 0.37273024e2 * c52)  / c20) )  / 0.87173106479036e2)  - c50)  * ( std::pow(c53 + 1., c31) + std::pow(1. - c53, c31) - 2.) )  / c34) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c54 = c4 - 1;
            const double c55 = c4 * std::pow(c3, c54);
            const double c56 = 4. * Pi;
            const double c57 = -3. * c56;
            const double c58 = std::pow(c2, 2);
            const double c59 = c57 / c58;
            const double c60 = c55 * c59;
            const double c61 = c60 / c10;
            const double c62 = c60 + 0.13072e2 * c61;
            const double c63 = c62 * c5;
            const double c64 = std::pow(c7, 2);
            const double c65 = c60 / c7 - c63 / c64;
            const double c66 = 2 * c61;
            const double c67 =  - c66 * c9;
            const double c68 = std::pow(c11, 2);
            const double c69 = c67 / c68;
            const double c70 = std::pow(c12, 2) + 1;
            const double c71 = c69 / c70;
            const double c72 = 2 * c14 * c61;
            const double c73 = c62 * c15;
            const double c74 = c72 / c7 - c73 / c64;
            const double c75 = 0.0310907 * ( c65 / c8 + ( 0.26144e2 * c71)  / c9 - ( -5.350186592 * ( c74 / c16 + ( 0.24506856e2 * c71)  / c9) )  / 37.537128437796) ;
            const double c76 = c60 + 0.201231e2 * c61;
            const double c77 = c76 * c5;
            const double c78 = std::pow(c18, 2);
            const double c79 = c60 / c18 - c77 / c78;
            const double c80 =  - c66 * c20;
            const double c81 = std::pow(c21, 2);
            const double c82 = c80 / c81;
            const double c83 = std::pow(c22, 2) + 1;
            const double c84 = c82 / c83;
            const double c85 = 2 * c24 * c61;
            const double c86 = c76 * c25;
            const double c87 = c85 / c18 - c86 / c78;
            const double c88 = 0.01554535 * ( c79 / c19 + ( 0.402462e2 * c84)  / c20 - ( -0.149573794914e2 * ( c87 / c26 + ( 0.37273024e2 * c84)  / c20) )  / 0.87173106479036e2)  - c75;
            const double c89 = c33 * c88;
            const double c90 = c31 - 1;
            const double c91 = c31 * std::pow(c30, c90);
            const double c92 = 0.9999999999999999 / c1;
            const double c93 = std::pow(c1, 2);
            const double c94 = c28 / c93;
            const double c95 = c92 - c94;
            const double c96 = c31 * std::pow(c32, c90);
            const double c97 =  - c95;
            const double c98 = c91 * c95 + c96 * c97;
            const double c99 = c75 + ( c89 + c27 * c98)  / c34;
            const double c100 =  - ( c92 + c94) ;
            const double c101 =  - c100;
            const double c102 = c91 * c100 + c96 * c101;
            const double c103 = c75 + ( c89 + c27 * c102)  / c34;
            if (rhoa >= eps)
                result.de_dra = c35 + c1 * c99;
            if (rhob >= eps)
                result.de_drb = c35 + c1 * c103;


            if (n < 2)
                return result;

            // Second derivatives

            const double c104 = c54 - 1;
            const double c105 = c54 * std::pow(c3, c104);
            const double c106 = c4 * c105 * c59;
            const double c107 = 2 * c2 * c56;
            const double c108 =  - c107 * c57;
            const double c109 = std::pow(c58, 2);
            const double c110 = c108 / c109;
            const double c111 = c59 * c106 + c55 * c110;
            const double c112 = c62 * c60;
            const double c113 = c66 * c60;
            const double c114 = std::pow(c10, 2);
            const double c115 = c111 / c10 - c113 / c114;
            const double c116 = c111 + 0.13072e2 * c115;
            const double c117 = c5 * c116 + c112;
            const double c118 = 2 * c7 * c62;
            const double c119 = c118 * c63;
            const double c120 = std::pow(c64, 2);
            const double c121 = c111 / c7 - c112 / c64 - ( c117 / c64 - c119 / c120) ;
            const double c122 = std::pow(c65, 2);
            const double c123 = std::pow(c8, 2);
            const double c124 = 2 * c115;
            const double c125 =  - c9 * c124;
            const double c126 = 2 * c11 * c66;
            const double c127 = c126 * c67;
            const double c128 = std::pow(c68, 2);
            const double c129 = c125 / c68 - c127 / c128;
            const double c130 = 2 * c12 * c69;
            const double c131 = c130 * c69;
            const double c132 = std::pow(c70, 2);
            const double c133 = c129 / c70 - c131 / c132;
            const double c134 = std::pow(c61, 2);
            const double c135 = 2 * ( c134 + c14 * c115) ;
            const double c136 = c62 * c72;
            const double c137 = c15 * c116 + c136;
            const double c138 = c118 * c73;
            const double c139 = c135 / c7 - c136 / c64 - ( c137 / c64 - c138 / c120) ;
            const double c140 = std::pow(c74, 2);
            const double c141 = std::pow(c16, 2);
            const double c142 = 0.0310907 * ( c121 / c8 - c122 / c123 + ( 0.26144e2 * c133)  / c9 - ( -5.350186592 * ( c139 / c16 - c140 / c141 + ( 0.24506856e2 * c133)  / c9) )  / 37.537128437796) ;
            const double c143 = c76 * c60;
            const double c144 = c111 + 0.201231e2 * c115;
            const double c145 = c5 * c144 + c143;
            const double c146 = 2 * c18 * c76;
            const double c147 = c146 * c77;
            const double c148 = std::pow(c78, 2);
            const double c149 = c111 / c18 - c143 / c78 - ( c145 / c78 - c147 / c148) ;
            const double c150 = std::pow(c79, 2);
            const double c151 = std::pow(c19, 2);
            const double c152 =  - c20 * c124;
            const double c153 = 2 * c21 * c66;
            const double c154 = c153 * c80;
            const double c155 = std::pow(c81, 2);
            const double c156 = c152 / c81 - c154 / c155;
            const double c157 = 2 * c22 * c82;
            const double c158 = c157 * c82;
            const double c159 = std::pow(c83, 2);
            const double c160 = c156 / c83 - c158 / c159;
            const double c161 = 2 * ( c134 + c24 * c115) ;
            const double c162 = c76 * c85;
            const double c163 = c25 * c144 + c162;
            const double c164 = c146 * c86;
            const double c165 = c161 / c18 - c162 / c78 - ( c163 / c78 - c164 / c148) ;
            const double c166 = std::pow(c87, 2);
            const double c167 = std::pow(c26, 2);
            const double c168 = 0.01554535 * ( c149 / c19 - c150 / c151 + ( 0.402462e2 * c160)  / c20 - ( -0.149573794914e2 * ( c165 / c26 - c166 / c167 + ( 0.37273024e2 * c160)  / c20) )  / 0.87173106479036e2)  - c142;
            const double c169 = c33 * c168;
            const double c170 = c98 * c88;
            const double c171 = c90 - 1;
            const double c172 = c90 * std::pow(c30, c171);
            const double c173 = c31 * c172 * c95;
            const double c174 = -0.9999999999999999 / c93;
            const double c175 = 0.9999999999999999 / c93;
            const double c176 = 2 * c1;
            const double c177 = c176 * c28;
            const double c178 = std::pow(c93, 2);
            const double c179 = c177 / c178;
            const double c180 = c174 - ( c175 - c179) ;
            const double c181 = c90 * std::pow(c32, c171);
            const double c182 = c31 * c181 * c97;
            const double c183 =  - c180;
            const double c184 = c95 * c173 + c91 * c180 + c97 * c182 + c96 * c183;
            const double c185 = c142 + ( c88 * c98 + c169 + c170 + c27 * c184)  / c34;
            const double c186 = c88 * c102 + c169;
            const double c187 = c31 * c172 * c100;
            const double c188 =  - ( c175 + c179) ;
            const double c189 = c174 - c188;
            const double c190 = c31 * c181 * c101;
            const double c191 =  - c189;
            const double c192 = c95 * c187 + c91 * c189 + c97 * c190 + c96 * c191;
            const double c193 = c142 + ( c186 + c170 + c27 * c192)  / c34;
            const double c194 =  - ( c174 + c188) ;
            const double c195 =  - c194;
            const double c196 = c100 * c187 + c91 * c194 + c101 * c190 + c96 * c195;
            const double c197 = c142 + ( c186 + c102 * c88 + c27 * c196)  / c34;
            if (rhoa >= eps)
                result.d2e_drara = c99 + c99 + c1 * c185;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c103 + c99 + c1 * c193;
            if (rhob >= eps)
                result.d2e_drbrb = c103 + c103 + c1 * c197;


            if (n < 3)
                return result;

            // Third derivatives

            const double c198 = c106 * c110 + c59 * c4 * ( c59 * c54 * c104 * std::pow(c3, c104 - 1) * c59 + c105 * c110)  + c110 * c106 + c55 * ( (  - c57 * 2 * std::pow(c56, 2))  / c109 - ( 2 * c58 * c107 * c108)  / std::pow(c109, 2)) ;
            const double c199 = c62 * c111;
            const double c200 = c60 * c116 + c199;
            const double c201 = c66 * c111;
            const double c202 = c198 / c10 - c201 / c114 - ( ( c60 * c124 + c201)  / c114 - ( 2 * c10 * c66 * c113)  / std::pow(c114, 2)) ;
            const double c203 = c198 + 0.13072e2 * c202;
            const double c204 = c118 * c117;
            const double c205 = 2 * ( std::pow(c62, 2) + c7 * c116) ;
            const double c206 = 2 * c64 * c118;
            const double c207 = std::pow(c120, 2);
            const double c208 = c65 * c121;
            const double c209 = 2 * c202;
            const double c210 = c126 * c125;
            const double c211 = std::pow(c66, 2);
            const double c212 = c130 * c129;
            const double c213 = ( (  - c9 * c209)  / c68 - c210 / c128 - ( ( c67 * 2 * ( c211 + c11 * c124)  + c210)  / c128 - ( 2 * c68 * c126 * c127)  / std::pow(c128, 2)) )  / c70 - c212 / c132 - ( ( c69 * 2 * ( std::pow(c69, 2) + c12 * c129)  + c212)  / c132 - ( 2 * c70 * c130 * c131)  / std::pow(c132, 2)) ;
            const double c214 = 2 * c61 * c115;
            const double c215 = c115 * c61;
            const double c216 = c62 * c135;
            const double c217 = c72 * c116 + c216;
            const double c218 = c118 * c137;
            const double c219 = c74 * c139;
            const double c220 = 0.0310907 * ( ( c198 / c7 - c199 / c64 - ( c200 / c64 - ( c118 * c112)  / c120)  - ( ( c116 * c60 + c5 * c203 + c200)  / c64 - c204 / c120 - ( ( c63 * c205 + c204)  / c120 - ( c206 * c119)  / c207) ) )  / c8 - c208 / c123 - ( ( 2 * c208)  / c123 - ( 2 * c8 * c65 * c122)  / std::pow(c123, 2))  + ( 0.26144e2 * c213)  / c9 - ( -5.350186592 * ( ( ( 2 * ( c214 + c215 + c14 * c202) )  / c7 - c216 / c64 - ( c217 / c64 - ( c118 * c136)  / c120)  - ( ( c116 * c72 + c15 * c203 + c217)  / c64 - c218 / c120 - ( ( c73 * c205 + c218)  / c120 - ( c206 * c138)  / c207) ) )  / c16 - c219 / c141 - ( ( 2 * c219)  / c141 - ( 2 * c16 * c74 * c140)  / std::pow(c141, 2))  + ( 0.24506856e2 * c213)  / c9) )  / 37.537128437796) ;
            const double c221 = c98 * c168;
            const double c222 = c88 * c184;
            const double c223 = c76 * c111;
            const double c224 = c60 * c144 + c223;
            const double c225 = c198 + 0.201231e2 * c202;
            const double c226 = c146 * c145;
            const double c227 = 2 * ( std::pow(c76, 2) + c18 * c144) ;
            const double c228 = 2 * c78 * c146;
            const double c229 = std::pow(c148, 2);
            const double c230 = c79 * c149;
            const double c231 = c153 * c152;
            const double c232 = c157 * c156;
            const double c233 = ( (  - c20 * c209)  / c81 - c231 / c155 - ( ( c80 * 2 * ( c211 + c21 * c124)  + c231)  / c155 - ( 2 * c81 * c153 * c154)  / std::pow(c155, 2)) )  / c83 - c232 / c159 - ( ( c82 * 2 * ( std::pow(c82, 2) + c22 * c156)  + c232)  / c159 - ( 2 * c83 * c157 * c158)  / std::pow(c159, 2)) ;
            const double c234 = c76 * c161;
            const double c235 = c85 * c144 + c234;
            const double c236 = c146 * c163;
            const double c237 = c87 * c165;
            const double c238 = c33 * ( 0.01554535 * ( ( c198 / c18 - c223 / c78 - ( c224 / c78 - ( c146 * c143)  / c148)  - ( ( c144 * c60 + c5 * c225 + c224)  / c78 - c226 / c148 - ( ( c77 * c227 + c226)  / c148 - ( c228 * c147)  / c229) ) )  / c19 - c230 / c151 - ( ( 2 * c230)  / c151 - ( 2 * c19 * c79 * c150)  / std::pow(c151, 2))  + ( 0.402462e2 * c233)  / c20 - ( -0.149573794914e2 * ( ( ( 2 * ( c214 + c215 + c24 * c202) )  / c18 - c234 / c78 - ( c235 / c78 - ( c146 * c162)  / c148)  - ( ( c144 * c85 + c25 * c225 + c235)  / c78 - c236 / c148 - ( ( c86 * c227 + c236)  / c148 - ( c228 * c164)  / c229) ) )  / c26 - c237 / c167 - ( ( 2 * c237)  / c167 - ( 2 * c26 * c87 * c166)  / std::pow(c167, 2))  + ( 0.37273024e2 * c233)  / c20) )  / 0.87173106479036e2)  - c220) ;
            const double c239 = c184 * c88;
            const double c240 = c171 - 1;
            const double c241 = c171 * std::pow(c30, c240);
            const double c242 = 0.9999999999999999 * c176;
            const double c243 = c242 / c178;
            const double c244 = ( -0.9999999999999999 * c176)  / c178;
            const double c245 = 2 * c28;
            const double c246 = ( 2 * c93 * c176 * c177)  / std::pow(c178, 2);
            const double c247 = c243 - ( c244 - ( ( c245 + c242)  / c178 - c246) ) ;
            const double c248 = c171 * std::pow(c32, c240);
            const double c249 = c88 * c192;
            const double c250 = c168 * c102 + c238;
            const double c251 = c249 + c221;
            const double c252 = c90 * c241 * c100;
            const double c253 = ( c245 - c242)  / c178 - c246;
            const double c254 = c243 - ( c244 - c253) ;
            const double c255 = c90 * c248 * c101;
            const double c256 = c102 * c168;
            const double c257 = c88 * c196;
            const double c258 = c256 + c257 + c250;
            const double c259 = c31 * ( c100 * c252 + c172 * c194) ;
            const double c260 =  - ( c244 + c253) ;
            const double c261 = c243 - c260;
            const double c262 = c31 * ( c101 * c255 + c181 * c195) ;
            const double c263 =  - ( c243 + c260) ;
            if (rhoa >= eps)
                result.d3e_drarara = c185 + c185 + c185 + c1 * ( c220 + ( c221 + c222 + c168 * c98 + c238 + c222 + c221 + c239 + c27 * ( c173 * c180 + c95 * c31 * ( c95 * c90 * c241 * c95 + c172 * c180)  + c180 * c173 + c91 * c247 + c182 * c183 + c97 * c31 * ( c97 * c90 * c248 * c97 + c181 * c183)  + c183 * c182 + c96 * (  - c247) ) )  / c34) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c193 + c193 + c185 + c1 * ( c220 + ( c221 + c249 + c250 + c251 + c239 + c27 * ( c173 * c189 + c95 * c31 * ( c95 * c252 + c172 * c189)  + c180 * c187 + c91 * c254 + c182 * c191 + c97 * c31 * ( c97 * c255 + c181 * c191)  + c183 * c190 + c96 * (  - c254) ) )  / c34) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c197 + c193 + c193 + c1 * ( c220 + ( c258 + c251 + c192 * c88 + c27 * ( c187 * c189 + c95 * c259 + c189 * c187 + c91 * c261 + c190 * c191 + c97 * c262 + c191 * c190 + c96 * (  - c261) ) )  / c34) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c197 + c197 + c197 + c1 * ( c220 + ( c258 + c257 + c256 + c196 * c88 + c27 * ( c187 * c194 + c100 * c259 + c194 * c187 + c91 * c263 + c190 * c195 + c101 * c262 + c195 * c190 + c96 * (  - c263) ) )  / c34) ;


            return result;
        }
    }
}

