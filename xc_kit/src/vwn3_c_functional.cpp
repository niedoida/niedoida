/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated file, do not modify
#include "xc_functional_math.hpp"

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
            const double c2 = std::sqrt(0.002016);
            const double c3 = 4. * Pi * c1;
            const double c4 = 3. / c3;
            const double c5 = std::pow(c4, 0.33333333333333333333);
            const double c6 = std::sqrt(c5);
            const double c7 = 2. * c6;
            const double c8 = c7 + 13.0720;
            const double c9 = c2 / c8;
            const double c10 = std::atan(c9);
            const double c11 = 13.0720 * c6 + 42.7198;
            const double c12 = c11 / c5;
            const double c13 = std::log1p(c12);
            const double c14 = 0.409286 / c6;
            const double c15 = 0.03109070000 * ( ( 26.144 * c10)  / c2 - c13 - ( -5.350186592 * ( 2. * std::log1p(c14) - c13 + ( 24.506856 * c10)  / c2) )  / 37.537128437796) ;
            const double c16 = std::sqrt(1.37284639);
            const double c17 = c7 + 20.1231;
            const double c18 = c16 / c17;
            const double c19 = std::atan(c18);
            const double c20 = 20.1231 * c6 + 101.578;
            const double c21 = c20 / c5;
            const double c22 = std::log1p(c21);
            const double c23 = 0.743294 / c6;
            const double c24 = 0.01554535000 * ( ( 40.2462 * c19)  / c16 - c22 - ( -14.9573794914 * ( 2. * std::log1p(c23) - c22 + ( 37.273024 * c19)  / c16) )  / 87.173106479036)  - c15;
            const double c25 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c26 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c27 = 0.5 * ( std::pow(c25, 1.33333333333333333333) + std::pow(c26, 1.33333333333333333333) - 2.) ;
            const double c28 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c29 = c15 + ( c24 * c27)  / c28;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c29;
            if (rhoa < eps) {
                const double c30 = std::pow(3. / ( 4. * Pi * rhob) , 0.33333333333333333333);
                const double c31 = std::sqrt(c30);
                const double c32 = 2. * c31;
                const double c33 = std::atan(c2 / ( c32 + 13.0720) );
                const double c34 = std::log1p(( 13.0720 * c31 + 42.7198)  / c30);
                const double c35 = 0.03109070000 * ( ( 26.144 * c33)  / c2 - c34 - ( -5.350186592 * ( 2. * std::log1p(0.409286 / c31) - c34 + ( 24.506856 * c33)  / c2) )  / 37.537128437796) ;
                const double c36 = std::atan(c16 / ( c32 + 20.1231) );
                const double c37 = std::log1p(( 20.1231 * c31 + 101.578)  / c30);
                result.e = rhob * ( c35 + ( ( 0.01554535000 * ( ( 40.2462 * c36)  / c16 - c37 - ( -14.9573794914 * ( 2. * std::log1p(0.743294 / c31) - c37 + ( 37.273024 * c36)  / c16) )  / 87.173106479036)  - c35)  * 0.5 * ( std::pow(( 0.1e-15 * rhob)  / rhob, 1.33333333333333333333) + std::pow(( 1.9999999999999999 * rhob)  / rhob, 1.33333333333333333333) - 2.) )  / c28) ;
            }
            if (rhob < eps) {
                const double c38 = std::pow(3. / ( 4. * Pi * rhoa) , 0.33333333333333333333);
                const double c39 = std::sqrt(c38);
                const double c40 = 2. * c39;
                const double c41 = std::atan(c2 / ( c40 + 13.0720) );
                const double c42 = std::log1p(( 13.0720 * c39 + 42.7198)  / c38);
                const double c43 = 0.03109070000 * ( ( 26.144 * c41)  / c2 - c42 - ( -5.350186592 * ( 2. * std::log1p(0.409286 / c39) - c42 + ( 24.506856 * c41)  / c2) )  / 37.537128437796) ;
                const double c44 = std::atan(c16 / ( c40 + 20.1231) );
                const double c45 = std::log1p(( 20.1231 * c39 + 101.578)  / c38);
                result.e = rhoa * ( c43 + ( ( 0.01554535000 * ( ( 40.2462 * c44)  / c16 - c45 - ( -14.9573794914 * ( 2. * std::log1p(0.743294 / c39) - c45 + ( 37.273024 * c44)  / c16) )  / 87.173106479036)  - c43)  * 0.5 * ( std::pow(( 1.9999999999999999 * rhoa)  / rhoa, 1.33333333333333333333) + std::pow(( 0.1e-15 * rhoa)  / rhoa, 1.33333333333333333333) - 2.) )  / c28) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c46 = std::pow(c4, -0.66666666666666666666);
            const double c47 = 4. * Pi;
            const double c48 = -3. * c47;
            const double c49 = std::pow(c3, 2);
            const double c50 = c48 / c49;
            const double c51 = 0.33333333333333333333 * c46 * c50;
            const double c52 = c51 / c7;
            const double c53 = 2. * c52;
            const double c54 =  - c53 * c2;
            const double c55 = std::pow(c8, 2);
            const double c56 = c54 / c55;
            const double c57 = std::pow(c9, 2) + 1.;
            const double c58 = c56 / c57;
            const double c59 = 13.072 * c52;
            const double c60 = c51 * c11;
            const double c61 = std::pow(c5, 2);
            const double c62 = c59 / c5 - c60 / c61;
            const double c63 = c12 + 1.;
            const double c64 = c62 / c63;
            const double c65 = -0.409286 * c52;
            const double c66 = std::pow(c6, 2);
            const double c67 = c65 / c66;
            const double c68 = c14 + 1.;
            const double c69 = 0.0310907 * ( ( 26.144 * c58)  / c2 - c64 - 0.026640290336996145566 * -5.350186592 * ( 2. * c67 / c68 - c64 + ( 24.506856 * c58)  / c2) ) ;
            const double c70 =  - c53 * c16;
            const double c71 = std::pow(c17, 2);
            const double c72 = c70 / c71;
            const double c73 = std::pow(c18, 2) + 1.;
            const double c74 = c72 / c73;
            const double c75 = 20.1231 * c52;
            const double c76 = c51 * c20;
            const double c77 = c75 / c5 - c76 / c61;
            const double c78 = c21 + 1.;
            const double c79 = c77 / c78;
            const double c80 = -0.743294 * c52;
            const double c81 = c80 / c66;
            const double c82 = c23 + 1.;
            const double c83 = 0.01554535 * ( ( 40.2462 * c74)  / c16 - c79 - 0.011471427833542756826 * -14.9573794914 * ( 2. * c81 / c82 - c79 + ( 37.273024 * c74)  / c16) )  - c69;
            const double c84 = c27 * c83;
            const double c85 = std::pow(c25, 0.33333333333333333333);
            const double c86 = 1.9999999999999998 * rhob;
            const double c87 = std::pow(c1, 2);
            const double c88 = c86 / c87;
            const double c89 = std::pow(c26, 0.33333333333333333333);
            const double c90 = -1.9999999999999998 * rhob;
            const double c91 = c90 / c87;
            const double c92 = 0.5 * ( 1.33333333333333333333 * c85 * c88 + 1.33333333333333333333 * c89 * c91) ;
            const double c93 = c69 + ( c84 + c24 * c92)  / c28;
            const double c94 = -1.9999999999999998 * rhoa;
            const double c95 = c94 / c87;
            const double c96 = 1.9999999999999998 * rhoa;
            const double c97 = c96 / c87;
            const double c98 = 0.5 * ( 1.33333333333333333333 * c85 * c95 + 1.33333333333333333333 * c89 * c97) ;
            const double c99 = c69 + ( c84 + c24 * c98)  / c28;
            if (rhoa >= eps)
                result.de_dra = c29 + c1 * c93;
            if (rhob >= eps)
                result.de_drb = c29 + c1 * c99;


            if (n < 2)
                return result;

            // Second derivatives

            const double c100 = std::pow(c4, -1.66666666666666666666);
            const double c101 = -0.66666666666666666666 * c100 * c50;
            const double c102 = 2. * c3 * c47;
            const double c103 =  - c102 * c48;
            const double c104 = std::pow(c49, 2);
            const double c105 = c103 / c104;
            const double c106 = 0.33333333333333333333 * ( c50 * c101 + c46 * c105) ;
            const double c107 = c53 * c51;
            const double c108 = std::pow(c7, 2);
            const double c109 = c106 / c7 - c107 / c108;
            const double c110 = 2. * c109;
            const double c111 =  - c2 * c110;
            const double c112 = 2. * c8 * c53;
            const double c113 = c112 * c54;
            const double c114 = std::pow(c55, 2);
            const double c115 = c111 / c55 - c113 / c114;
            const double c116 = 2. * c9 * c56;
            const double c117 = c116 * c56;
            const double c118 = std::pow(c57, 2);
            const double c119 = c115 / c57 - c117 / c118;
            const double c120 = 13.072 * c109;
            const double c121 = c51 * c59;
            const double c122 = c11 * c106 + c121;
            const double c123 = 2. * c5 * c51;
            const double c124 = c123 * c60;
            const double c125 = std::pow(c61, 2);
            const double c126 = c120 / c5 - c121 / c61 - ( c122 / c61 - c124 / c125) ;
            const double c127 = std::pow(c62, 2);
            const double c128 = std::pow(c63, 2);
            const double c129 = c126 / c63 - c127 / c128;
            const double c130 = -0.409286 * c109;
            const double c131 = 2. * c6 * c52;
            const double c132 = c131 * c65;
            const double c133 = std::pow(c66, 2);
            const double c134 = c130 / c66 - c132 / c133;
            const double c135 = std::pow(c67, 2);
            const double c136 = std::pow(c68, 2);
            const double c137 = 0.0310907 * ( ( 26.144 * c119)  / c2 - c129 - 0.026640290336996145566 * -5.350186592 * ( 2. * ( c134 / c68 - c135 / c136)  - c129 + ( 24.506856 * c119)  / c2) ) ;
            const double c138 =  - c16 * c110;
            const double c139 = 2. * c17 * c53;
            const double c140 = c139 * c70;
            const double c141 = std::pow(c71, 2);
            const double c142 = c138 / c71 - c140 / c141;
            const double c143 = 2. * c18 * c72;
            const double c144 = c143 * c72;
            const double c145 = std::pow(c73, 2);
            const double c146 = c142 / c73 - c144 / c145;
            const double c147 = 20.1231 * c109;
            const double c148 = c51 * c75;
            const double c149 = c20 * c106 + c148;
            const double c150 = c123 * c76;
            const double c151 = c147 / c5 - c148 / c61 - ( c149 / c61 - c150 / c125) ;
            const double c152 = std::pow(c77, 2);
            const double c153 = std::pow(c78, 2);
            const double c154 = c151 / c78 - c152 / c153;
            const double c155 = -0.743294 * c109;
            const double c156 = c131 * c80;
            const double c157 = c155 / c66 - c156 / c133;
            const double c158 = std::pow(c81, 2);
            const double c159 = std::pow(c82, 2);
            const double c160 = 0.01554535 * ( ( 40.2462 * c146)  / c16 - c154 - 0.011471427833542756826 * -14.9573794914 * ( 2. * ( c157 / c82 - c158 / c159)  - c154 + ( 37.273024 * c146)  / c16) )  - c137;
            const double c161 = c27 * c160;
            const double c162 = c92 * c83;
            const double c163 = std::pow(c25, -0.66666666666666666666);
            const double c164 = 0.33333333333333333333 * c163 * c88;
            const double c165 = 2. * c1;
            const double c166 = c165 * c86;
            const double c167 =  - c166;
            const double c168 = std::pow(c87, 2);
            const double c169 = c167 / c168;
            const double c170 = std::pow(c26, -0.66666666666666666666);
            const double c171 = 0.33333333333333333333 * c170 * c91;
            const double c172 = c165 * c90;
            const double c173 =  - c172;
            const double c174 = c173 / c168;
            const double c175 = 0.5 * ( 1.33333333333333333333 * ( c88 * c164 + c85 * c169)  + 1.33333333333333333333 * ( c91 * c171 + c89 * c174) ) ;
            const double c176 = c137 + ( c83 * c92 + c161 + c162 + c24 * c175)  / c28;
            const double c177 = c83 * c98 + c161;
            const double c178 = 0.33333333333333333333 * c163 * c95;
            const double c179 = 1.9999999999999998 / c87;
            const double c180 = c179 - c166 / c168;
            const double c181 = 0.33333333333333333333 * c170 * c97;
            const double c182 =  - ( c179 + c172 / c168) ;
            const double c183 = 0.5 * ( 1.33333333333333333333 * ( c88 * c178 + c85 * c180)  + 1.33333333333333333333 * ( c91 * c181 + c89 * c182) ) ;
            const double c184 = c137 + ( c177 + c162 + c24 * c183)  / c28;
            const double c185 =  - c165 * c94;
            const double c186 = c185 / c168;
            const double c187 =  - c165 * c96;
            const double c188 = c187 / c168;
            const double c189 = 0.5 * ( 1.33333333333333333333 * ( c95 * c178 + c85 * c186)  + 1.33333333333333333333 * ( c97 * c181 + c89 * c188) ) ;
            const double c190 = c137 + ( c177 + c98 * c83 + c24 * c189)  / c28;
            if (rhoa >= eps)
                result.d2e_drara = c93 + c93 + c1 * c176;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c99 + c93 + c1 * c184;
            if (rhob >= eps)
                result.d2e_drbrb = c99 + c99 + c1 * c190;


            if (n < 3)
                return result;

            // Third derivatives

            const double c191 = 0.33333333333333333333 * ( c101 * c105 + c50 * -0.66666666666666666666 * ( c50 * -1.66666666666666666666 * std::pow(c4, -2.66666666666666666666) * c50 + c100 * c105)  + c105 * c101 + c46 * ( (  - c48 * 2. * std::pow(c47, 2))  / c104 - ( 2. * c49 * c102 * c103)  / std::pow(c104, 2)) ) ;
            const double c192 = c53 * c106;
            const double c193 = c191 / c7 - c192 / c108 - ( ( c51 * c110 + c192)  / c108 - ( 2. * c7 * c53 * c107)  / std::pow(c108, 2)) ;
            const double c194 = 2. * c193;
            const double c195 = c112 * c111;
            const double c196 = std::pow(c53, 2);
            const double c197 = c116 * c115;
            const double c198 = ( (  - c2 * c194)  / c55 - c195 / c114 - ( ( c54 * 2. * ( c196 + c8 * c110)  + c195)  / c114 - ( 2. * c55 * c112 * c113)  / std::pow(c114, 2)) )  / c57 - c197 / c118 - ( ( c56 * 2. * ( std::pow(c56, 2) + c9 * c115)  + c197)  / c118 - ( 2. * c57 * c116 * c117)  / std::pow(c118, 2)) ;
            const double c199 = c51 * c120;
            const double c200 = c59 * c106 + c199;
            const double c201 = c123 * c122;
            const double c202 = 2. * ( std::pow(c51, 2) + c5 * c106) ;
            const double c203 = 2. * c61 * c123;
            const double c204 = std::pow(c125, 2);
            const double c205 = c62 * c126;
            const double c206 = ( ( 13.072 * c193)  / c5 - c199 / c61 - ( c200 / c61 - ( c123 * c121)  / c125)  - ( ( c106 * c59 + c11 * c191 + c200)  / c61 - c201 / c125 - ( ( c60 * c202 + c201)  / c125 - ( c203 * c124)  / c204) ) )  / c63 - c205 / c128 - ( ( 2. * c205)  / c128 - ( 2. * c63 * c62 * c127)  / std::pow(c128, 2)) ;
            const double c207 = c131 * c130;
            const double c208 = 2. * ( std::pow(c52, 2) + c6 * c109) ;
            const double c209 = 2. * c66 * c131;
            const double c210 = std::pow(c133, 2);
            const double c211 = c67 * c134;
            const double c212 = 0.0310907 * ( ( 26.144 * c198)  / c2 - c206 - 0.026640290336996145566 * -5.350186592 * ( 2. * ( ( ( -0.409286 * c193)  / c66 - c207 / c133 - ( ( c65 * c208 + c207)  / c133 - ( c209 * c132)  / c210) )  / c68 - c211 / c136 - ( ( 2. * c211)  / c136 - ( 2. * c68 * c67 * c135)  / std::pow(c136, 2)) )  - c206 + ( 24.506856 * c198)  / c2) ) ;
            const double c213 = c92 * c160;
            const double c214 = c83 * c175;
            const double c215 = c139 * c138;
            const double c216 = c143 * c142;
            const double c217 = ( (  - c16 * c194)  / c71 - c215 / c141 - ( ( c70 * 2. * ( c196 + c17 * c110)  + c215)  / c141 - ( 2. * c71 * c139 * c140)  / std::pow(c141, 2)) )  / c73 - c216 / c145 - ( ( c72 * 2. * ( std::pow(c72, 2) + c18 * c142)  + c216)  / c145 - ( 2. * c73 * c143 * c144)  / std::pow(c145, 2)) ;
            const double c218 = c51 * c147;
            const double c219 = c75 * c106 + c218;
            const double c220 = c123 * c149;
            const double c221 = c77 * c151;
            const double c222 = ( ( 20.1231 * c193)  / c5 - c218 / c61 - ( c219 / c61 - ( c123 * c148)  / c125)  - ( ( c106 * c75 + c20 * c191 + c219)  / c61 - c220 / c125 - ( ( c76 * c202 + c220)  / c125 - ( c203 * c150)  / c204) ) )  / c78 - c221 / c153 - ( ( 2. * c221)  / c153 - ( 2. * c78 * c77 * c152)  / std::pow(c153, 2)) ;
            const double c223 = c131 * c155;
            const double c224 = c81 * c157;
            const double c225 = c27 * ( 0.01554535 * ( ( 40.2462 * c217)  / c16 - c222 - 0.011471427833542756826 * -14.9573794914 * ( 2. * ( ( ( -0.743294 * c193)  / c66 - c223 / c133 - ( ( c80 * c208 + c223)  / c133 - ( c209 * c156)  / c210) )  / c82 - c224 / c159 - ( ( 2. * c224)  / c159 - ( 2. * c82 * c81 * c158)  / std::pow(c159, 2)) )  - c222 + ( 37.273024 * c217)  / c16) )  - c212) ;
            const double c226 = c175 * c83;
            const double c227 = std::pow(c25, -1.66666666666666666666);
            const double c228 = 2. * c86;
            const double c229 = 2. * c87 * c165;
            const double c230 = std::pow(c168, 2);
            const double c231 = ( c229 * c167)  / c230;
            const double c232 = std::pow(c26, -1.66666666666666666666);
            const double c233 = 2. * c90;
            const double c234 = ( c229 * c173)  / c230;
            const double c235 = c83 * c183;
            const double c236 = c160 * c98 + c225;
            const double c237 = c235 + c213;
            const double c238 = -0.66666666666666666666 * c227 * c95;
            const double c239 = 1.9999999999999998 * c165;
            const double c240 = c228 + c239;
            const double c241 = -0.66666666666666666666 * c232 * c97;
            const double c242 = c233 - c239;
            const double c243 = c98 * c160;
            const double c244 = c83 * c189;
            const double c245 = c243 + c244 + c236;
            const double c246 = 0.33333333333333333333 * ( c95 * c238 + c163 * c186) ;
            const double c247 = ( -1.9999999999999998 * c165)  / c168;
            const double c248 = 0.33333333333333333333 * ( c97 * c241 + c170 * c188) ;
            if (rhoa >= eps)
                result.d3e_drarara = c176 + c176 + c176 + c1 * ( c212 + ( c213 + c214 + c160 * c92 + c225 + c214 + c213 + c226 + c24 * 0.5 * ( 1.33333333333333333333 * ( c164 * c169 + c88 * 0.33333333333333333333 * ( c88 * -0.66666666666666666666 * c227 * c88 + c163 * c169)  + c169 * c164 + c85 * ( (  - c228)  / c168 - c231) )  + 1.33333333333333333333 * ( c171 * c174 + c91 * 0.33333333333333333333 * ( c91 * -0.66666666666666666666 * c232 * c91 + c170 * c174)  + c174 * c171 + c89 * ( (  - c233)  / c168 - c234) ) ) )  / c28) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c184 + c184 + c176 + c1 * ( c212 + ( c213 + c235 + c236 + c237 + c226 + c24 * 0.5 * ( 1.33333333333333333333 * ( c164 * c180 + c88 * 0.33333333333333333333 * ( c88 * c238 + c163 * c180)  + c169 * c178 + c85 * ( (  - c240)  / c168 - c231) )  + 1.33333333333333333333 * ( c171 * c182 + c91 * 0.33333333333333333333 * ( c91 * c241 + c170 * c182)  + c174 * c181 + c89 * ( (  - c242)  / c168 - c234) ) ) )  / c28) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c190 + c184 + c184 + c1 * ( c212 + ( c245 + c237 + c183 * c83 + c24 * 0.5 * ( 1.33333333333333333333 * ( c178 * c180 + c88 * c246 + c180 * c178 + c85 * ( c247 - ( c240 / c168 - ( c229 * c166)  / c230) ) )  + 1.33333333333333333333 * ( c181 * c182 + c91 * c248 + c182 * c181 + c89 * (  - ( c247 + c242 / c168 - ( c229 * c172)  / c230) ) ) ) )  / c28) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c190 + c190 + c190 + c1 * ( c212 + ( c245 + c244 + c243 + c189 * c83 + c24 * 0.5 * ( 1.33333333333333333333 * ( c178 * c186 + c95 * c246 + c186 * c178 + c85 * ( (  - 2. * c94)  / c168 - ( c229 * c185)  / c230) )  + 1.33333333333333333333 * ( c181 * c188 + c97 * c248 + c188 * c181 + c89 * ( (  - 2. * c96)  / c168 - ( c229 * c187)  / c230) ) ) )  / c28) ;


            return result;
        }
    }
}

