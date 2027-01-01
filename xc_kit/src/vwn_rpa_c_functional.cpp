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
            const double c16 = 0.228344 / c6;
            const double c17 = 1.06835 * c6 + 11.4813;
            const double c18 = c17 / c5;
            const double c19 = std::log1p(c18);
            const double c20 = std::sqrt(44.7838282775);
            const double c21 = c7 + 1.06835;
            const double c22 = c20 / c21;
            const double c23 = std::atan(c22);
            const double c24 = ( -0.2439513124 * ( 2. * std::log1p(c16) - c19 + ( 1.223324 * c23)  / c20) )  / 11.289489669936 - ( ( 2.1367 * c23)  / c20 - c19) ;
            const double c25 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c26 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c27 = 0.5 * ( std::pow(c25, 1.33333333333333333333) + std::pow(c26, 1.33333333333333333333) - 2.) ;
            const double c28 = c24 * c27;
            const double c29 = std::sqrt(1.37284639);
            const double c30 = c7 + 20.1231;
            const double c31 = c29 / c30;
            const double c32 = std::atan(c31);
            const double c33 = 20.1231 * c6 + 101.578;
            const double c34 = c33 / c5;
            const double c35 = std::log1p(c34);
            const double c36 = 0.743294 / c6;
            const double c37 = 6. * std::pow(Pi, 2);
            const double c38 = 1.70992093416136527557 * ( 0.01554535000 * ( ( 40.2462 * c32)  / c29 - c35 - ( -14.9573794914 * ( 2. * std::log1p(c36) - c35 + ( 37.273024 * c32)  / c29) )  / 87.173106479036)  - c15)  * c37;
            const double c39 = c38 / c24 - 1.;
            const double c40 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c41 = std::pow(c40, 4);
            const double c42 = c39 * c41 + 1.;
            const double c43 = 1.70992093416136527557 * ( std::pow(2., 0.33333333333333333333) - 1.)  * c37;
            const double c44 = c15 + ( c28 * c42)  / c43;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c44;
            if (rhoa < eps) {
                const double c45 = std::pow(3. / ( 4. * Pi * rhob) , 0.33333333333333333333);
                const double c46 = std::sqrt(c45);
                const double c47 = 2. * c46;
                const double c48 = std::atan(c2 / ( c47 + 13.0720) );
                const double c49 = std::log1p(( 13.0720 * c46 + 42.7198)  / c45);
                const double c50 = 0.03109070000 * ( ( 26.144 * c48)  / c2 - c49 - ( -5.350186592 * ( 2. * std::log1p(0.409286 / c46) - c49 + ( 24.506856 * c48)  / c2) )  / 37.537128437796) ;
                const double c51 = std::log1p(( 1.06835 * c46 + 11.4813)  / c45);
                const double c52 = std::atan(c20 / ( c47 + 1.06835) );
                const double c53 = ( -0.2439513124 * ( 2. * std::log1p(0.228344 / c46) - c51 + ( 1.223324 * c52)  / c20) )  / 11.289489669936 - ( ( 2.1367 * c52)  / c20 - c51) ;
                const double c54 = std::atan(c29 / ( c47 + 20.1231) );
                const double c55 = std::log1p(( 20.1231 * c46 + 101.578)  / c45);
                result.e = rhob * ( c50 + ( c53 * 0.5 * ( std::pow(( 0.1e-15 * rhob)  / rhob, 1.33333333333333333333) + std::pow(( 1.9999999999999999 * rhob)  / rhob, 1.33333333333333333333) - 2.)  * ( ( ( 1.70992093416136527557 * ( 0.01554535000 * ( ( 40.2462 * c54)  / c29 - c55 - ( -14.9573794914 * ( 2. * std::log1p(0.743294 / c46) - c55 + ( 37.273024 * c54)  / c29) )  / 87.173106479036)  - c50)  * c37)  / c53 - 1.)  * std::pow((  - rhob)  / rhob, 4) + 1.) )  / c43) ;
            }
            if (rhob < eps) {
                const double c56 = std::pow(3. / ( 4. * Pi * rhoa) , 0.33333333333333333333);
                const double c57 = std::sqrt(c56);
                const double c58 = 2. * c57;
                const double c59 = std::atan(c2 / ( c58 + 13.0720) );
                const double c60 = std::log1p(( 13.0720 * c57 + 42.7198)  / c56);
                const double c61 = 0.03109070000 * ( ( 26.144 * c59)  / c2 - c60 - ( -5.350186592 * ( 2. * std::log1p(0.409286 / c57) - c60 + ( 24.506856 * c59)  / c2) )  / 37.537128437796) ;
                const double c62 = std::log1p(( 1.06835 * c57 + 11.4813)  / c56);
                const double c63 = std::atan(c20 / ( c58 + 1.06835) );
                const double c64 = ( -0.2439513124 * ( 2. * std::log1p(0.228344 / c57) - c62 + ( 1.223324 * c63)  / c20) )  / 11.289489669936 - ( ( 2.1367 * c63)  / c20 - c62) ;
                const double c65 = std::atan(c29 / ( c58 + 20.1231) );
                const double c66 = std::log1p(( 20.1231 * c57 + 101.578)  / c56);
                result.e = rhoa * ( c61 + ( c64 * 0.5 * ( std::pow(( 1.9999999999999999 * rhoa)  / rhoa, 1.33333333333333333333) + std::pow(( 0.1e-15 * rhoa)  / rhoa, 1.33333333333333333333) - 2.)  * ( ( ( 1.70992093416136527557 * ( 0.01554535000 * ( ( 40.2462 * c65)  / c29 - c66 - ( -14.9573794914 * ( 2. * std::log1p(0.743294 / c57) - c66 + ( 37.273024 * c65)  / c29) )  / 87.173106479036)  - c61)  * c37)  / c64 - 1.)  * std::pow(1, 4) + 1.) )  / c43) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c67 = std::pow(c4, -0.66666666666666666666);
            const double c68 = 4. * Pi;
            const double c69 = -3. * c68;
            const double c70 = std::pow(c3, 2);
            const double c71 = c69 / c70;
            const double c72 = 0.33333333333333333333 * c67 * c71;
            const double c73 = c72 / c7;
            const double c74 = 2. * c73;
            const double c75 =  - c74 * c2;
            const double c76 = std::pow(c8, 2);
            const double c77 = c75 / c76;
            const double c78 = std::pow(c9, 2) + 1.;
            const double c79 = c77 / c78;
            const double c80 = 13.072 * c73;
            const double c81 = c72 * c11;
            const double c82 = std::pow(c5, 2);
            const double c83 = c80 / c5 - c81 / c82;
            const double c84 = c12 + 1.;
            const double c85 = c83 / c84;
            const double c86 = -0.409286 * c73;
            const double c87 = std::pow(c6, 2);
            const double c88 = c86 / c87;
            const double c89 = c14 + 1.;
            const double c90 = 0.0310907 * ( ( 26.144 * c79)  / c2 - c85 - 0.026640290336996145566 * -5.350186592 * ( 2. * c88 / c89 - c85 + ( 24.506856 * c79)  / c2) ) ;
            const double c91 = -0.228344 * c73;
            const double c92 = c91 / c87;
            const double c93 = c16 + 1.;
            const double c94 = 1.06835 * c73;
            const double c95 = c72 * c17;
            const double c96 = c94 / c5 - c95 / c82;
            const double c97 = c18 + 1.;
            const double c98 = c96 / c97;
            const double c99 =  - c74 * c20;
            const double c100 = std::pow(c21, 2);
            const double c101 = c99 / c100;
            const double c102 = std::pow(c22, 2) + 1.;
            const double c103 = c101 / c102;
            const double c104 = 0.088577963153020803432 * -0.2439513124 * ( 2. * c92 / c93 - c98 + ( 1.223324 * c103)  / c20)  - ( ( 2.1367 * c103)  / c20 - c98) ;
            const double c105 = c27 * c104;
            const double c106 = std::pow(c25, 0.33333333333333333333);
            const double c107 = 1.9999999999999998 * rhob;
            const double c108 = std::pow(c1, 2);
            const double c109 = c107 / c108;
            const double c110 = std::pow(c26, 0.33333333333333333333);
            const double c111 = -1.9999999999999998 * rhob;
            const double c112 = c111 / c108;
            const double c113 = 0.5 * ( 1.33333333333333333333 * c106 * c109 + 1.33333333333333333333 * c110 * c112) ;
            const double c114 = c105 + c24 * c113;
            const double c115 =  - c74 * c29;
            const double c116 = std::pow(c30, 2);
            const double c117 = c115 / c116;
            const double c118 = std::pow(c31, 2) + 1.;
            const double c119 = c117 / c118;
            const double c120 = 20.1231 * c73;
            const double c121 = c72 * c33;
            const double c122 = c120 / c5 - c121 / c82;
            const double c123 = c34 + 1.;
            const double c124 = c122 / c123;
            const double c125 = -0.743294 * c73;
            const double c126 = c125 / c87;
            const double c127 = c36 + 1.;
            const double c128 = 1.70992093416136527557 * c37 * ( 0.01554535 * ( ( 40.2462 * c119)  / c29 - c124 - 0.011471427833542756826 * -14.9573794914 * ( 2. * c126 / c127 - c124 + ( 37.273024 * c119)  / c29) )  - c90) ;
            const double c129 = c104 * c38;
            const double c130 = std::pow(c24, 2);
            const double c131 = c128 / c24 - c129 / c130;
            const double c132 = c41 * c131;
            const double c133 = std::pow(c40, 3);
            const double c134 = 2. * rhob;
            const double c135 = c134 / c108;
            const double c136 = 4. * c133 * c135;
            const double c137 = c132 + c39 * c136;
            const double c138 = c90 + ( c42 * c114 + c28 * c137)  / c43;
            const double c139 = -1.9999999999999998 * rhoa;
            const double c140 = c139 / c108;
            const double c141 = 1.9999999999999998 * rhoa;
            const double c142 = c141 / c108;
            const double c143 = 0.5 * ( 1.33333333333333333333 * c106 * c140 + 1.33333333333333333333 * c110 * c142) ;
            const double c144 = c105 + c24 * c143;
            const double c145 = -2. * rhoa;
            const double c146 = c145 / c108;
            const double c147 = 4. * c133 * c146;
            const double c148 = c132 + c39 * c147;
            const double c149 = c90 + ( c42 * c144 + c28 * c148)  / c43;
            if (rhoa >= eps)
                result.de_dra = c44 + c1 * c138;
            if (rhob >= eps)
                result.de_drb = c44 + c1 * c149;


            if (n < 2)
                return result;

            // Second derivatives

            const double c150 = std::pow(c4, -1.66666666666666666666);
            const double c151 = -0.66666666666666666666 * c150 * c71;
            const double c152 = 2. * c3 * c68;
            const double c153 =  - c152 * c69;
            const double c154 = std::pow(c70, 2);
            const double c155 = c153 / c154;
            const double c156 = 0.33333333333333333333 * ( c71 * c151 + c67 * c155) ;
            const double c157 = c74 * c72;
            const double c158 = std::pow(c7, 2);
            const double c159 = c156 / c7 - c157 / c158;
            const double c160 = 2. * c159;
            const double c161 =  - c2 * c160;
            const double c162 = 2. * c8 * c74;
            const double c163 = c162 * c75;
            const double c164 = std::pow(c76, 2);
            const double c165 = c161 / c76 - c163 / c164;
            const double c166 = 2. * c9 * c77;
            const double c167 = c166 * c77;
            const double c168 = std::pow(c78, 2);
            const double c169 = c165 / c78 - c167 / c168;
            const double c170 = 13.072 * c159;
            const double c171 = c72 * c80;
            const double c172 = c11 * c156 + c171;
            const double c173 = 2. * c5 * c72;
            const double c174 = c173 * c81;
            const double c175 = std::pow(c82, 2);
            const double c176 = c170 / c5 - c171 / c82 - ( c172 / c82 - c174 / c175) ;
            const double c177 = std::pow(c83, 2);
            const double c178 = std::pow(c84, 2);
            const double c179 = c176 / c84 - c177 / c178;
            const double c180 = -0.409286 * c159;
            const double c181 = 2. * c6 * c73;
            const double c182 = c181 * c86;
            const double c183 = std::pow(c87, 2);
            const double c184 = c180 / c87 - c182 / c183;
            const double c185 = std::pow(c88, 2);
            const double c186 = std::pow(c89, 2);
            const double c187 = 0.0310907 * ( ( 26.144 * c169)  / c2 - c179 - 0.026640290336996145566 * -5.350186592 * ( 2. * ( c184 / c89 - c185 / c186)  - c179 + ( 24.506856 * c169)  / c2) ) ;
            const double c188 = -0.228344 * c159;
            const double c189 = c181 * c91;
            const double c190 = c188 / c87 - c189 / c183;
            const double c191 = std::pow(c92, 2);
            const double c192 = std::pow(c93, 2);
            const double c193 = 1.06835 * c159;
            const double c194 = c72 * c94;
            const double c195 = c17 * c156 + c194;
            const double c196 = c173 * c95;
            const double c197 = c193 / c5 - c194 / c82 - ( c195 / c82 - c196 / c175) ;
            const double c198 = std::pow(c96, 2);
            const double c199 = std::pow(c97, 2);
            const double c200 = c197 / c97 - c198 / c199;
            const double c201 =  - c20 * c160;
            const double c202 = 2. * c21 * c74;
            const double c203 = c202 * c99;
            const double c204 = std::pow(c100, 2);
            const double c205 = c201 / c100 - c203 / c204;
            const double c206 = 2. * c22 * c101;
            const double c207 = c206 * c101;
            const double c208 = std::pow(c102, 2);
            const double c209 = c205 / c102 - c207 / c208;
            const double c210 = 0.088577963153020803432 * -0.2439513124 * ( 2. * ( c190 / c93 - c191 / c192)  - c200 + ( 1.223324 * c209)  / c20)  - ( ( 2.1367 * c209)  / c20 - c200) ;
            const double c211 = c27 * c210;
            const double c212 = c113 * c104;
            const double c213 = std::pow(c25, -0.66666666666666666666);
            const double c214 = 0.33333333333333333333 * c213 * c109;
            const double c215 = 2. * c1;
            const double c216 = c215 * c107;
            const double c217 =  - c216;
            const double c218 = std::pow(c108, 2);
            const double c219 = c217 / c218;
            const double c220 = std::pow(c26, -0.66666666666666666666);
            const double c221 = 0.33333333333333333333 * c220 * c112;
            const double c222 = c215 * c111;
            const double c223 =  - c222;
            const double c224 = c223 / c218;
            const double c225 = 0.5 * ( 1.33333333333333333333 * ( c109 * c214 + c106 * c219)  + 1.33333333333333333333 * ( c112 * c221 + c110 * c224) ) ;
            const double c226 = c104 * c113 + c211 + c212 + c24 * c225;
            const double c227 =  - c29 * c160;
            const double c228 = 2. * c30 * c74;
            const double c229 = c228 * c115;
            const double c230 = std::pow(c116, 2);
            const double c231 = c227 / c116 - c229 / c230;
            const double c232 = 2. * c31 * c117;
            const double c233 = c232 * c117;
            const double c234 = std::pow(c118, 2);
            const double c235 = c231 / c118 - c233 / c234;
            const double c236 = 20.1231 * c159;
            const double c237 = c72 * c120;
            const double c238 = c33 * c156 + c237;
            const double c239 = c173 * c121;
            const double c240 = c236 / c5 - c237 / c82 - ( c238 / c82 - c239 / c175) ;
            const double c241 = std::pow(c122, 2);
            const double c242 = std::pow(c123, 2);
            const double c243 = c240 / c123 - c241 / c242;
            const double c244 = -0.743294 * c159;
            const double c245 = c181 * c125;
            const double c246 = c244 / c87 - c245 / c183;
            const double c247 = std::pow(c126, 2);
            const double c248 = std::pow(c127, 2);
            const double c249 = 1.70992093416136527557 * c37 * ( 0.01554535 * ( ( 40.2462 * c235)  / c29 - c243 - 0.011471427833542756826 * -14.9573794914 * ( 2. * ( c246 / c127 - c247 / c248)  - c243 + ( 37.273024 * c235)  / c29) )  - c187) ;
            const double c250 = c104 * c128;
            const double c251 = c38 * c210 + c250;
            const double c252 = 2. * c24 * c104;
            const double c253 = c252 * c129;
            const double c254 = std::pow(c130, 2);
            const double c255 = c249 / c24 - c250 / c130 - ( c251 / c130 - c253 / c254) ;
            const double c256 = c41 * c255;
            const double c257 = c136 * c131;
            const double c258 = std::pow(c40, 2);
            const double c259 = 3. * c258 * c135;
            const double c260 = c215 * c134;
            const double c261 =  - c260;
            const double c262 = c261 / c218;
            const double c263 = 4. * ( c135 * c259 + c133 * c262) ;
            const double c264 = c131 * c136 + c256 + c257 + c39 * c263;
            const double c265 = c187 + ( c114 * c137 + c42 * c226 + c137 * c114 + c28 * c264)  / c43;
            const double c266 = c104 * c143 + c211;
            const double c267 = 0.33333333333333333333 * c213 * c140;
            const double c268 = 1.9999999999999998 / c108;
            const double c269 = c268 - c216 / c218;
            const double c270 = 0.33333333333333333333 * c220 * c142;
            const double c271 =  - ( c268 + c222 / c218) ;
            const double c272 = 0.5 * ( 1.33333333333333333333 * ( c109 * c267 + c106 * c269)  + 1.33333333333333333333 * ( c112 * c270 + c110 * c271) ) ;
            const double c273 = c266 + c212 + c24 * c272;
            const double c274 = c131 * c147 + c256;
            const double c275 = 3. * c258 * c146;
            const double c276 = 2. / c108 - c260 / c218;
            const double c277 = 4. * ( c135 * c275 + c133 * c276) ;
            const double c278 = c274 + c257 + c39 * c277;
            const double c279 = c187 + ( c114 * c148 + c42 * c273 + c137 * c144 + c28 * c278)  / c43;
            const double c280 =  - c215 * c139;
            const double c281 = c280 / c218;
            const double c282 =  - c215 * c141;
            const double c283 = c282 / c218;
            const double c284 = 0.5 * ( 1.33333333333333333333 * ( c140 * c267 + c106 * c281)  + 1.33333333333333333333 * ( c142 * c270 + c110 * c283) ) ;
            const double c285 = c266 + c143 * c104 + c24 * c284;
            const double c286 =  - c215 * c145;
            const double c287 = c286 / c218;
            const double c288 = 4. * ( c146 * c275 + c133 * c287) ;
            const double c289 = c274 + c147 * c131 + c39 * c288;
            const double c290 = c187 + ( c144 * c148 + c42 * c285 + c148 * c144 + c28 * c289)  / c43;
            if (rhoa >= eps)
                result.d2e_drara = c138 + c138 + c1 * c265;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c149 + c138 + c1 * c279;
            if (rhob >= eps)
                result.d2e_drbrb = c149 + c149 + c1 * c290;


            if (n < 3)
                return result;

            // Third derivatives

            const double c291 = 0.33333333333333333333 * ( c151 * c155 + c71 * -0.66666666666666666666 * ( c71 * -1.66666666666666666666 * std::pow(c4, -2.66666666666666666666) * c71 + c150 * c155)  + c155 * c151 + c67 * ( (  - c69 * 2. * std::pow(c68, 2))  / c154 - ( 2. * c70 * c152 * c153)  / std::pow(c154, 2)) ) ;
            const double c292 = c74 * c156;
            const double c293 = c291 / c7 - c292 / c158 - ( ( c72 * c160 + c292)  / c158 - ( 2. * c7 * c74 * c157)  / std::pow(c158, 2)) ;
            const double c294 = 2. * c293;
            const double c295 = c162 * c161;
            const double c296 = std::pow(c74, 2);
            const double c297 = c166 * c165;
            const double c298 = ( (  - c2 * c294)  / c76 - c295 / c164 - ( ( c75 * 2. * ( c296 + c8 * c160)  + c295)  / c164 - ( 2. * c76 * c162 * c163)  / std::pow(c164, 2)) )  / c78 - c297 / c168 - ( ( c77 * 2. * ( std::pow(c77, 2) + c9 * c165)  + c297)  / c168 - ( 2. * c78 * c166 * c167)  / std::pow(c168, 2)) ;
            const double c299 = c72 * c170;
            const double c300 = c80 * c156 + c299;
            const double c301 = c173 * c172;
            const double c302 = 2. * ( std::pow(c72, 2) + c5 * c156) ;
            const double c303 = 2. * c82 * c173;
            const double c304 = std::pow(c175, 2);
            const double c305 = c83 * c176;
            const double c306 = ( ( 13.072 * c293)  / c5 - c299 / c82 - ( c300 / c82 - ( c173 * c171)  / c175)  - ( ( c156 * c80 + c11 * c291 + c300)  / c82 - c301 / c175 - ( ( c81 * c302 + c301)  / c175 - ( c303 * c174)  / c304) ) )  / c84 - c305 / c178 - ( ( 2. * c305)  / c178 - ( 2. * c84 * c83 * c177)  / std::pow(c178, 2)) ;
            const double c307 = c181 * c180;
            const double c308 = 2. * ( std::pow(c73, 2) + c6 * c159) ;
            const double c309 = 2. * c87 * c181;
            const double c310 = std::pow(c183, 2);
            const double c311 = c88 * c184;
            const double c312 = 0.0310907 * ( ( 26.144 * c298)  / c2 - c306 - 0.026640290336996145566 * -5.350186592 * ( 2. * ( ( ( -0.409286 * c293)  / c87 - c307 / c183 - ( ( c86 * c308 + c307)  / c183 - ( c309 * c182)  / c310) )  / c89 - c311 / c186 - ( ( 2. * c311)  / c186 - ( 2. * c89 * c88 * c185)  / std::pow(c186, 2)) )  - c306 + ( 24.506856 * c298)  / c2) ) ;
            const double c313 = c137 * c226;
            const double c314 = c114 * c264;
            const double c315 = c113 * c210;
            const double c316 = c104 * c225;
            const double c317 = c181 * c188;
            const double c318 = c92 * c190;
            const double c319 = c72 * c193;
            const double c320 = c94 * c156 + c319;
            const double c321 = c173 * c195;
            const double c322 = c96 * c197;
            const double c323 = ( ( 1.06835 * c293)  / c5 - c319 / c82 - ( c320 / c82 - ( c173 * c194)  / c175)  - ( ( c156 * c94 + c17 * c291 + c320)  / c82 - c321 / c175 - ( ( c95 * c302 + c321)  / c175 - ( c303 * c196)  / c304) ) )  / c97 - c322 / c199 - ( ( 2. * c322)  / c199 - ( 2. * c97 * c96 * c198)  / std::pow(c199, 2)) ;
            const double c324 = c202 * c201;
            const double c325 = c206 * c205;
            const double c326 = ( (  - c20 * c294)  / c100 - c324 / c204 - ( ( c99 * 2. * ( c296 + c21 * c160)  + c324)  / c204 - ( 2. * c100 * c202 * c203)  / std::pow(c204, 2)) )  / c102 - c325 / c208 - ( ( c101 * 2. * ( std::pow(c101, 2) + c22 * c205)  + c325)  / c208 - ( 2. * c102 * c206 * c207)  / std::pow(c208, 2)) ;
            const double c327 = 0.088577963153020803432 * -0.2439513124 * ( 2. * ( ( ( -0.228344 * c293)  / c87 - c317 / c183 - ( ( c91 * c308 + c317)  / c183 - ( c309 * c189)  / c310) )  / c93 - c318 / c192 - ( ( 2. * c318)  / c192 - ( 2. * c93 * c92 * c191)  / std::pow(c192, 2)) )  - c323 + ( 1.223324 * c326)  / c20)  - ( ( 2.1367 * c326)  / c20 - c323) ;
            const double c328 = c27 * c327;
            const double c329 = c225 * c104;
            const double c330 = std::pow(c25, -1.66666666666666666666);
            const double c331 = 2. * c107;
            const double c332 = 2. * c108 * c215;
            const double c333 = std::pow(c218, 2);
            const double c334 = ( c332 * c217)  / c333;
            const double c335 = std::pow(c26, -1.66666666666666666666);
            const double c336 = 2. * c111;
            const double c337 = ( c332 * c223)  / c333;
            const double c338 = c136 * c255;
            const double c339 = c131 * c263;
            const double c340 = c228 * c227;
            const double c341 = c232 * c231;
            const double c342 = ( (  - c29 * c294)  / c116 - c340 / c230 - ( ( c115 * 2. * ( c296 + c30 * c160)  + c340)  / c230 - ( 2. * c116 * c228 * c229)  / std::pow(c230, 2)) )  / c118 - c341 / c234 - ( ( c117 * 2. * ( std::pow(c117, 2) + c31 * c231)  + c341)  / c234 - ( 2. * c118 * c232 * c233)  / std::pow(c234, 2)) ;
            const double c343 = c72 * c236;
            const double c344 = c120 * c156 + c343;
            const double c345 = c173 * c238;
            const double c346 = c122 * c240;
            const double c347 = ( ( 20.1231 * c293)  / c5 - c343 / c82 - ( c344 / c82 - ( c173 * c237)  / c175)  - ( ( c156 * c120 + c33 * c291 + c344)  / c82 - c345 / c175 - ( ( c121 * c302 + c345)  / c175 - ( c303 * c239)  / c304) ) )  / c123 - c346 / c242 - ( ( 2. * c346)  / c242 - ( 2. * c123 * c122 * c241)  / std::pow(c242, 2)) ;
            const double c348 = c181 * c244;
            const double c349 = c126 * c246;
            const double c350 = c104 * c249;
            const double c351 = c128 * c210 + c350;
            const double c352 = c252 * c251;
            const double c353 = c41 * ( ( 1.70992093416136527557 * c37 * ( 0.01554535 * ( ( 40.2462 * c342)  / c29 - c347 - 0.011471427833542756826 * -14.9573794914 * ( 2. * ( ( ( -0.743294 * c293)  / c87 - c348 / c183 - ( ( c125 * c308 + c348)  / c183 - ( c309 * c245)  / c310) )  / c127 - c349 / c248 - ( ( 2. * c349)  / c248 - ( 2. * c127 * c126 * c247)  / std::pow(c248, 2)) )  - c347 + ( 37.273024 * c342)  / c29) )  - c312) )  / c24 - c350 / c130 - ( c351 / c130 - ( c252 * c250)  / c254)  - ( ( c210 * c128 + c38 * c327 + c351)  / c130 - c352 / c254 - ( ( c129 * 2. * ( std::pow(c104, 2) + c24 * c210)  + c352)  / c254 - ( 2. * c130 * c252 * c253)  / std::pow(c254, 2)) ) ) ;
            const double c354 = c263 * c131;
            const double c355 = 2. * c134;
            const double c356 = ( c332 * c261)  / c333;
            const double c357 = c137 * c273;
            const double c358 = c114 * c278;
            const double c359 = c104 * c272;
            const double c360 = c210 * c143 + c328;
            const double c361 = c359 + c315;
            const double c362 = -0.66666666666666666666 * c330 * c140;
            const double c363 = 1.9999999999999998 * c215;
            const double c364 = c331 + c363;
            const double c365 = -0.66666666666666666666 * c335 * c142;
            const double c366 = c336 - c363;
            const double c367 = c131 * c277;
            const double c368 = c255 * c147 + c353;
            const double c369 = c367 + c338;
            const double c370 = 2. * c40 * c146;
            const double c371 = c355 + 2. * c215;
            const double c372 = c143 * c210;
            const double c373 = c104 * c284;
            const double c374 = c372 + c373 + c360;
            const double c375 = 0.33333333333333333333 * ( c140 * c362 + c213 * c281) ;
            const double c376 = ( -1.9999999999999998 * c215)  / c218;
            const double c377 = 0.33333333333333333333 * ( c142 * c365 + c220 * c283) ;
            const double c378 = c147 * c255;
            const double c379 = c131 * c288;
            const double c380 = c378 + c379 + c368;
            const double c381 = 3. * ( c146 * c370 + c258 * c287) ;
            const double c382 = c148 * c285;
            const double c383 = c144 * c289;
            if (rhoa >= eps)
                result.d3e_drarara = c265 + c265 + c265 + c1 * ( c312 + ( c313 + c314 + c226 * c137 + c42 * ( c315 + c316 + c210 * c113 + c328 + c316 + c315 + c329 + c24 * 0.5 * ( 1.33333333333333333333 * ( c214 * c219 + c109 * 0.33333333333333333333 * ( c109 * -0.66666666666666666666 * c330 * c109 + c213 * c219)  + c219 * c214 + c106 * ( (  - c331)  / c218 - c334) )  + 1.33333333333333333333 * ( c221 * c224 + c112 * 0.33333333333333333333 * ( c112 * -0.66666666666666666666 * c335 * c112 + c220 * c224)  + c224 * c221 + c110 * ( (  - c336)  / c218 - c337) ) ) )  + c314 + c313 + c264 * c114 + c28 * ( c338 + c339 + c255 * c136 + c353 + c339 + c338 + c354 + c39 * 4. * ( c259 * c262 + c135 * 3. * ( c135 * 2. * c40 * c135 + c258 * c262)  + c262 * c259 + c133 * ( (  - c355)  / c218 - c356) ) ) )  / c43) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c279 + c279 + c265 + c1 * ( c312 + ( c357 + c358 + c226 * c148 + c42 * ( c315 + c359 + c360 + c361 + c329 + c24 * 0.5 * ( 1.33333333333333333333 * ( c214 * c269 + c109 * 0.33333333333333333333 * ( c109 * c362 + c213 * c269)  + c219 * c267 + c106 * ( (  - c364)  / c218 - c334) )  + 1.33333333333333333333 * ( c221 * c271 + c112 * 0.33333333333333333333 * ( c112 * c365 + c220 * c271)  + c224 * c270 + c110 * ( (  - c366)  / c218 - c337) ) ) )  + c358 + c357 + c264 * c144 + c28 * ( c338 + c367 + c368 + c369 + c354 + c39 * 4. * ( c259 * c276 + c135 * 3. * ( c135 * c370 + c258 * c276)  + c262 * c275 + c133 * ( (  - c371)  / c218 - c356) ) ) )  / c43) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c290 + c279 + c279 + c1 * ( c312 + ( c148 * c273 + c114 * c289 + c273 * c148 + c42 * ( c374 + c361 + c272 * c104 + c24 * 0.5 * ( 1.33333333333333333333 * ( c267 * c269 + c109 * c375 + c269 * c267 + c106 * ( c376 - ( c364 / c218 - ( c332 * c216)  / c333) ) )  + 1.33333333333333333333 * ( c270 * c271 + c112 * c377 + c271 * c270 + c110 * (  - ( c376 + c366 / c218 - ( c332 * c222)  / c333) ) ) ) )  + c144 * c278 + c137 * c285 + c278 * c144 + c28 * ( c380 + c369 + c277 * c131 + c39 * 4. * ( c275 * c276 + c135 * c381 + c276 * c275 + c133 * ( ( -2. * c215)  / c218 - ( c371 / c218 - ( c332 * c260)  / c333) ) ) ) )  / c43) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c290 + c290 + c290 + c1 * ( c312 + ( c382 + c383 + c285 * c148 + c42 * ( c374 + c373 + c372 + c284 * c104 + c24 * 0.5 * ( 1.33333333333333333333 * ( c267 * c281 + c140 * c375 + c281 * c267 + c106 * ( (  - 2. * c139)  / c218 - ( c332 * c280)  / c333) )  + 1.33333333333333333333 * ( c270 * c283 + c142 * c377 + c283 * c270 + c110 * ( (  - 2. * c141)  / c218 - ( c332 * c282)  / c333) ) ) )  + c383 + c382 + c289 * c144 + c28 * ( c380 + c379 + c378 + c288 * c131 + c39 * 4. * ( c275 * c287 + c146 * c381 + c287 * c275 + c133 * ( (  - 2. * c145)  / c218 - ( c332 * c286)  / c333) ) ) )  / c43) ;


            return result;
        }
    }
}

