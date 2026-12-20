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
            const double c17 = std::sqrt(0.0137284639e2);
            const double c18 = c8 + 20.1231;
            const double c19 = c17 / c18;
            const double c20 = std::atan(c19);
            const double c21 = 20.1231 * c7 + 101.578;
            const double c22 = c21 / c6;
            const double c23 = std::log1p(c22);
            const double c24 = 0.743294 / c7;
            const double c25 = 0.01554535000 * ( ( 0.402462e2 * c20)  / c17 - c23 - ( -0.149573794914e2 * ( 2 * std::log1p(c24) - c23 + ( 0.37273024e2 * c20)  / c17) )  / 0.87173106479036e2)  - c16;
            const double c26 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c27 = 4. / 3.;
            const double c28 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c29 = std::pow(c26, c27) + std::pow(c28, c27) - 2.;
            const double c30 = 2. * ( std::pow(2., c5) - 1.) ;
            const double c31 = c16 + ( c25 * c29)  / c30;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c31;
            if (rhoa < eps) {
                const double c32 = std::pow(3. / ( 4. * Pi * rhob) , c5);
                const double c33 = std::sqrt(c32);
                const double c34 = 2 * c33;
                const double c35 = std::atan(c2 / ( c34 + 13.0720) );
                const double c36 = std::log1p(( 13.0720 * c33 + 42.7198)  / c32);
                const double c37 = 0.03109070000 * ( ( 0.26144e2 * c35)  / c2 - c36 - ( -0.5350186592e1 * ( 2 * std::log1p(0.409286 / c33) - c36 + ( 0.24506856e2 * c35)  / c2) )  / 37.537128437796) ;
                const double c38 = std::atan(c17 / ( c34 + 20.1231) );
                const double c39 = std::log1p(( 20.1231 * c33 + 101.578)  / c32);
                result.e = rhob * ( c37 + ( ( 0.01554535000 * ( ( 0.402462e2 * c38)  / c17 - c39 - ( -0.149573794914e2 * ( 2 * std::log1p(0.743294 / c33) - c39 + ( 0.37273024e2 * c38)  / c17) )  / 0.87173106479036e2)  - c37)  * ( std::pow(( 0.1e-15 * rhob + 0.)  / rhob, c27) + std::pow(( 1.9999999999999999 * rhob + 0.)  / rhob, c27) - 2.) )  / c30) ;
            }
            if (rhob < eps) {
                const double c40 = std::pow(3. / ( 4. * Pi * rhoa) , c5);
                const double c41 = std::sqrt(c40);
                const double c42 = 2 * c41;
                const double c43 = std::atan(c2 / ( c42 + 13.0720) );
                const double c44 = std::log1p(( 13.0720 * c41 + 42.7198)  / c40);
                const double c45 = 0.03109070000 * ( ( 0.26144e2 * c43)  / c2 - c44 - ( -0.5350186592e1 * ( 2 * std::log1p(0.409286 / c41) - c44 + ( 0.24506856e2 * c43)  / c2) )  / 37.537128437796) ;
                const double c46 = std::atan(c17 / ( c42 + 20.1231) );
                const double c47 = std::log1p(( 20.1231 * c41 + 101.578)  / c40);
                result.e = rhoa * ( c45 + ( ( 0.01554535000 * ( ( 0.402462e2 * c46)  / c17 - c47 - ( -0.149573794914e2 * ( 2 * std::log1p(0.743294 / c41) - c47 + ( 0.37273024e2 * c46)  / c17) )  / 0.87173106479036e2)  - c45)  * ( std::pow(( 1.9999999999999999 * rhoa + 0.)  / rhoa, c27) + std::pow(( 0.1e-15 * rhoa + 0.)  / rhoa, c27) - 2.) )  / c30) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c48 = c5 - 1;
            const double c49 = c5 * std::pow(c4, c48);
            const double c50 = 4. * Pi;
            const double c51 = -3. * c50;
            const double c52 = std::pow(c3, 2);
            const double c53 = c51 / c52;
            const double c54 = c49 * c53;
            const double c55 = c54 / c8;
            const double c56 = 2 * c55;
            const double c57 =  - c56 * c2;
            const double c58 = std::pow(c9, 2);
            const double c59 = c57 / c58;
            const double c60 = std::pow(c10, 2) + 1;
            const double c61 = c59 / c60;
            const double c62 = 0.13072e2 * c55;
            const double c63 = c54 * c12;
            const double c64 = std::pow(c6, 2);
            const double c65 = c62 / c6 - c63 / c64;
            const double c66 = c13 + 1;
            const double c67 = c65 / c66;
            const double c68 = -0.409286 * c55;
            const double c69 = std::pow(c7, 2);
            const double c70 = c68 / c69;
            const double c71 = c15 + 1;
            const double c72 = 0.0310907 * ( ( 0.26144e2 * c61)  / c2 - c67 - ( -5.350186592 * ( 2 * c70 / c71 - c67 + ( 0.24506856e2 * c61)  / c2) )  / 37.537128437796) ;
            const double c73 =  - c56 * c17;
            const double c74 = std::pow(c18, 2);
            const double c75 = c73 / c74;
            const double c76 = std::pow(c19, 2) + 1;
            const double c77 = c75 / c76;
            const double c78 = 0.201231e2 * c55;
            const double c79 = c54 * c21;
            const double c80 = c78 / c6 - c79 / c64;
            const double c81 = c22 + 1;
            const double c82 = c80 / c81;
            const double c83 = -0.743294 * c55;
            const double c84 = c83 / c69;
            const double c85 = c24 + 1;
            const double c86 = 0.01554535 * ( ( 0.402462e2 * c77)  / c17 - c82 - ( -0.149573794914e2 * ( 2 * c84 / c85 - c82 + ( 0.37273024e2 * c77)  / c17) )  / 0.87173106479036e2)  - c72;
            const double c87 = c29 * c86;
            const double c88 = c27 - 1;
            const double c89 = c27 * std::pow(c26, c88);
            const double c90 = 1.9999999999999998 * rhob;
            const double c91 = std::pow(c1, 2);
            const double c92 = c90 / c91;
            const double c93 = c27 * std::pow(c28, c88);
            const double c94 = -1.9999999999999998 * rhob;
            const double c95 = c94 / c91;
            const double c96 = c89 * c92 + c93 * c95;
            const double c97 = c72 + ( c87 + c25 * c96)  / c30;
            const double c98 = -1.9999999999999998 * rhoa;
            const double c99 = c98 / c91;
            const double c100 = 1.9999999999999998 * rhoa;
            const double c101 = c100 / c91;
            const double c102 = c89 * c99 + c93 * c101;
            const double c103 = c72 + ( c87 + c25 * c102)  / c30;
            if (rhoa >= eps)
                result.de_dra = c31 + c1 * c97;
            if (rhob >= eps)
                result.de_drb = c31 + c1 * c103;


            if (n < 2)
                return result;

            // Second derivatives

            const double c104 = c48 - 1;
            const double c105 = c48 * std::pow(c4, c104);
            const double c106 = c5 * c105 * c53;
            const double c107 = 2 * c3 * c50;
            const double c108 =  - c107 * c51;
            const double c109 = std::pow(c52, 2);
            const double c110 = c108 / c109;
            const double c111 = c53 * c106 + c49 * c110;
            const double c112 = c56 * c54;
            const double c113 = std::pow(c8, 2);
            const double c114 = c111 / c8 - c112 / c113;
            const double c115 = 2 * c114;
            const double c116 =  - c2 * c115;
            const double c117 = 2 * c9 * c56;
            const double c118 = c117 * c57;
            const double c119 = std::pow(c58, 2);
            const double c120 = c116 / c58 - c118 / c119;
            const double c121 = 2 * c10 * c59;
            const double c122 = c121 * c59;
            const double c123 = std::pow(c60, 2);
            const double c124 = c120 / c60 - c122 / c123;
            const double c125 = 0.13072e2 * c114;
            const double c126 = c54 * c62;
            const double c127 = c12 * c111 + c126;
            const double c128 = 2 * c6 * c54;
            const double c129 = c128 * c63;
            const double c130 = std::pow(c64, 2);
            const double c131 = c125 / c6 - c126 / c64 - ( c127 / c64 - c129 / c130) ;
            const double c132 = std::pow(c65, 2);
            const double c133 = std::pow(c66, 2);
            const double c134 = c131 / c66 - c132 / c133;
            const double c135 = -0.409286 * c114;
            const double c136 = 2 * c7 * c55;
            const double c137 = c136 * c68;
            const double c138 = std::pow(c69, 2);
            const double c139 = c135 / c69 - c137 / c138;
            const double c140 = std::pow(c70, 2);
            const double c141 = std::pow(c71, 2);
            const double c142 = 0.0310907 * ( ( 0.26144e2 * c124)  / c2 - c134 - ( -5.350186592 * ( 2 * ( c139 / c71 - c140 / c141)  - c134 + ( 0.24506856e2 * c124)  / c2) )  / 37.537128437796) ;
            const double c143 =  - c17 * c115;
            const double c144 = 2 * c18 * c56;
            const double c145 = c144 * c73;
            const double c146 = std::pow(c74, 2);
            const double c147 = c143 / c74 - c145 / c146;
            const double c148 = 2 * c19 * c75;
            const double c149 = c148 * c75;
            const double c150 = std::pow(c76, 2);
            const double c151 = c147 / c76 - c149 / c150;
            const double c152 = 0.201231e2 * c114;
            const double c153 = c54 * c78;
            const double c154 = c21 * c111 + c153;
            const double c155 = c128 * c79;
            const double c156 = c152 / c6 - c153 / c64 - ( c154 / c64 - c155 / c130) ;
            const double c157 = std::pow(c80, 2);
            const double c158 = std::pow(c81, 2);
            const double c159 = c156 / c81 - c157 / c158;
            const double c160 = -0.743294 * c114;
            const double c161 = c136 * c83;
            const double c162 = c160 / c69 - c161 / c138;
            const double c163 = std::pow(c84, 2);
            const double c164 = std::pow(c85, 2);
            const double c165 = 0.01554535 * ( ( 0.402462e2 * c151)  / c17 - c159 - ( -0.149573794914e2 * ( 2 * ( c162 / c85 - c163 / c164)  - c159 + ( 0.37273024e2 * c151)  / c17) )  / 0.87173106479036e2)  - c142;
            const double c166 = c29 * c165;
            const double c167 = c96 * c86;
            const double c168 = c88 - 1;
            const double c169 = c88 * std::pow(c26, c168);
            const double c170 = c27 * c169 * c92;
            const double c171 = 2 * c1;
            const double c172 = c171 * c90;
            const double c173 =  - c172;
            const double c174 = std::pow(c91, 2);
            const double c175 = c173 / c174;
            const double c176 = c88 * std::pow(c28, c168);
            const double c177 = c27 * c176 * c95;
            const double c178 = c171 * c94;
            const double c179 =  - c178;
            const double c180 = c179 / c174;
            const double c181 = c92 * c170 + c89 * c175 + c95 * c177 + c93 * c180;
            const double c182 = c142 + ( c86 * c96 + c166 + c167 + c25 * c181)  / c30;
            const double c183 = c86 * c102 + c166;
            const double c184 = c27 * c169 * c99;
            const double c185 = 1.9999999999999998 / c91;
            const double c186 = c185 - c172 / c174;
            const double c187 = c27 * c176 * c101;
            const double c188 =  - ( c185 + c178 / c174) ;
            const double c189 = c92 * c184 + c89 * c186 + c95 * c187 + c93 * c188;
            const double c190 = c142 + ( c183 + c167 + c25 * c189)  / c30;
            const double c191 =  - c171 * c98;
            const double c192 = c191 / c174;
            const double c193 =  - c171 * c100;
            const double c194 = c193 / c174;
            const double c195 = c99 * c184 + c89 * c192 + c101 * c187 + c93 * c194;
            const double c196 = c142 + ( c183 + c102 * c86 + c25 * c195)  / c30;
            if (rhoa >= eps)
                result.d2e_drara = c97 + c97 + c1 * c182;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c103 + c97 + c1 * c190;
            if (rhob >= eps)
                result.d2e_drbrb = c103 + c103 + c1 * c196;


            if (n < 3)
                return result;

            // Third derivatives

            const double c197 = c106 * c110 + c53 * c5 * ( c53 * c48 * c104 * std::pow(c4, c104 - 1) * c53 + c105 * c110)  + c110 * c106 + c49 * ( (  - c51 * 2 * std::pow(c50, 2))  / c109 - ( 2 * c52 * c107 * c108)  / std::pow(c109, 2)) ;
            const double c198 = c56 * c111;
            const double c199 = c197 / c8 - c198 / c113 - ( ( c54 * c115 + c198)  / c113 - ( 2 * c8 * c56 * c112)  / std::pow(c113, 2)) ;
            const double c200 = 2 * c199;
            const double c201 = c117 * c116;
            const double c202 = std::pow(c56, 2);
            const double c203 = c121 * c120;
            const double c204 = ( (  - c2 * c200)  / c58 - c201 / c119 - ( ( c57 * 2 * ( c202 + c9 * c115)  + c201)  / c119 - ( 2 * c58 * c117 * c118)  / std::pow(c119, 2)) )  / c60 - c203 / c123 - ( ( c59 * 2 * ( std::pow(c59, 2) + c10 * c120)  + c203)  / c123 - ( 2 * c60 * c121 * c122)  / std::pow(c123, 2)) ;
            const double c205 = c54 * c125;
            const double c206 = c62 * c111 + c205;
            const double c207 = c128 * c127;
            const double c208 = 2 * ( std::pow(c54, 2) + c6 * c111) ;
            const double c209 = 2 * c64 * c128;
            const double c210 = std::pow(c130, 2);
            const double c211 = c65 * c131;
            const double c212 = ( ( 0.13072e2 * c199)  / c6 - c205 / c64 - ( c206 / c64 - ( c128 * c126)  / c130)  - ( ( c111 * c62 + c12 * c197 + c206)  / c64 - c207 / c130 - ( ( c63 * c208 + c207)  / c130 - ( c209 * c129)  / c210) ) )  / c66 - c211 / c133 - ( ( 2 * c211)  / c133 - ( 2 * c66 * c65 * c132)  / std::pow(c133, 2)) ;
            const double c213 = c136 * c135;
            const double c214 = 2 * ( std::pow(c55, 2) + c7 * c114) ;
            const double c215 = 2 * c69 * c136;
            const double c216 = std::pow(c138, 2);
            const double c217 = c70 * c139;
            const double c218 = 0.0310907 * ( ( 0.26144e2 * c204)  / c2 - c212 - ( -5.350186592 * ( 2 * ( ( ( -0.409286 * c199)  / c69 - c213 / c138 - ( ( c68 * c214 + c213)  / c138 - ( c215 * c137)  / c216) )  / c71 - c217 / c141 - ( ( 2 * c217)  / c141 - ( 2 * c71 * c70 * c140)  / std::pow(c141, 2)) )  - c212 + ( 0.24506856e2 * c204)  / c2) )  / 37.537128437796) ;
            const double c219 = c96 * c165;
            const double c220 = c86 * c181;
            const double c221 = c144 * c143;
            const double c222 = c148 * c147;
            const double c223 = ( (  - c17 * c200)  / c74 - c221 / c146 - ( ( c73 * 2 * ( c202 + c18 * c115)  + c221)  / c146 - ( 2 * c74 * c144 * c145)  / std::pow(c146, 2)) )  / c76 - c222 / c150 - ( ( c75 * 2 * ( std::pow(c75, 2) + c19 * c147)  + c222)  / c150 - ( 2 * c76 * c148 * c149)  / std::pow(c150, 2)) ;
            const double c224 = c54 * c152;
            const double c225 = c78 * c111 + c224;
            const double c226 = c128 * c154;
            const double c227 = c80 * c156;
            const double c228 = ( ( 0.201231e2 * c199)  / c6 - c224 / c64 - ( c225 / c64 - ( c128 * c153)  / c130)  - ( ( c111 * c78 + c21 * c197 + c225)  / c64 - c226 / c130 - ( ( c79 * c208 + c226)  / c130 - ( c209 * c155)  / c210) ) )  / c81 - c227 / c158 - ( ( 2 * c227)  / c158 - ( 2 * c81 * c80 * c157)  / std::pow(c158, 2)) ;
            const double c229 = c136 * c160;
            const double c230 = c84 * c162;
            const double c231 = c29 * ( 0.01554535 * ( ( 0.402462e2 * c223)  / c17 - c228 - ( -0.149573794914e2 * ( 2 * ( ( ( -0.743294 * c199)  / c69 - c229 / c138 - ( ( c83 * c214 + c229)  / c138 - ( c215 * c161)  / c216) )  / c85 - c230 / c164 - ( ( 2 * c230)  / c164 - ( 2 * c85 * c84 * c163)  / std::pow(c164, 2)) )  - c228 + ( 0.37273024e2 * c223)  / c17) )  / 0.87173106479036e2)  - c218) ;
            const double c232 = c181 * c86;
            const double c233 = c168 - 1;
            const double c234 = c168 * std::pow(c26, c233);
            const double c235 = 2 * c90;
            const double c236 = 2 * c91 * c171;
            const double c237 = std::pow(c174, 2);
            const double c238 = ( c236 * c173)  / c237;
            const double c239 = c168 * std::pow(c28, c233);
            const double c240 = 2 * c94;
            const double c241 = ( c236 * c179)  / c237;
            const double c242 = c86 * c189;
            const double c243 = c165 * c102 + c231;
            const double c244 = c242 + c219;
            const double c245 = c88 * c234 * c99;
            const double c246 = 1.9999999999999998 * c171;
            const double c247 = c235 + c246;
            const double c248 = c88 * c239 * c101;
            const double c249 = c240 - c246;
            const double c250 = c102 * c165;
            const double c251 = c86 * c195;
            const double c252 = c250 + c251 + c243;
            const double c253 = c27 * ( c99 * c245 + c169 * c192) ;
            const double c254 = ( -1.9999999999999998 * c171)  / c174;
            const double c255 = c27 * ( c101 * c248 + c176 * c194) ;
            if (rhoa >= eps)
                result.d3e_drarara = c182 + c182 + c182 + c1 * ( c218 + ( c219 + c220 + c165 * c96 + c231 + c220 + c219 + c232 + c25 * ( c170 * c175 + c92 * c27 * ( c92 * c88 * c234 * c92 + c169 * c175)  + c175 * c170 + c89 * ( (  - c235)  / c174 - c238)  + c177 * c180 + c95 * c27 * ( c95 * c88 * c239 * c95 + c176 * c180)  + c180 * c177 + c93 * ( (  - c240)  / c174 - c241) ) )  / c30) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c190 + c190 + c182 + c1 * ( c218 + ( c219 + c242 + c243 + c244 + c232 + c25 * ( c170 * c186 + c92 * c27 * ( c92 * c245 + c169 * c186)  + c175 * c184 + c89 * ( (  - c247)  / c174 - c238)  + c177 * c188 + c95 * c27 * ( c95 * c248 + c176 * c188)  + c180 * c187 + c93 * ( (  - c249)  / c174 - c241) ) )  / c30) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c196 + c190 + c190 + c1 * ( c218 + ( c252 + c244 + c189 * c86 + c25 * ( c184 * c186 + c92 * c253 + c186 * c184 + c89 * ( c254 - ( c247 / c174 - ( c236 * c172)  / c237) )  + c187 * c188 + c95 * c255 + c188 * c187 + c93 * (  - ( c254 + c249 / c174 - ( c236 * c178)  / c237) ) ) )  / c30) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c196 + c196 + c196 + c1 * ( c218 + ( c252 + c251 + c250 + c195 * c86 + c25 * ( c184 * c192 + c99 * c253 + c192 * c184 + c89 * ( (  - 2 * c98)  / c174 - ( c236 * c191)  / c237)  + c187 * c194 + c101 * c255 + c194 * c187 + c93 * ( (  - 2 * c100)  / c174 - ( c236 * c193)  / c237) ) )  / c30) ;


            return result;
        }
    }
}

