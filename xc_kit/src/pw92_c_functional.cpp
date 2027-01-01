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
            const double c7 = c6 + 1.;
            const double c8 = c4 * c7;
            const double c9 = 4. * Pi * c1;
            const double c10 = 3. / c9;
            const double c11 = std::pow(c10, 0.33333333333333333333);
            const double c12 = 0.11125 * c11 + 1.;
            const double c13 = std::sqrt(c11);
            const double c14 = c11 * c13;
            const double c15 = std::pow(c10, 0.66666666666666666666);
            const double c16 = 0.033774 * ( 10.357 * c13 + 3.6231 * c11 + 0.88026 * c14 + 0.49671 * c15) ;
            const double c17 = 1. / c16;
            const double c18 = std::log1p(c17);
            const double c19 = c12 * c18;
            const double c20 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c21 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c22 = 0.5 * ( std::pow(c20, 1.33333333333333333333) + std::pow(c21, 1.33333333333333333333) - 2.) ;
            const double c23 = 0.033774 * c19 * c22;
            const double c24 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c25 = 1.709921 * c24;
            const double c26 = 0.21370 * c11 + 1.;
            const double c27 = 0.062182 * ( 7.5957 * c13 + 3.5876 * c11 + 1.6382 * c14 + 0.49294 * c15) ;
            const double c28 = 1. / c27;
            const double c29 = std::log1p(c28);
            const double c30 = 0.062182 * c26 * c29;
            const double c31 = std::pow(c5, 4);
            const double c32 = 0.20548 * c11 + 1.;
            const double c33 = 0.03109 * ( 14.1189 * c13 + 6.1977 * c11 + 3.3662 * c14 + 0.62517 * c15) ;
            const double c34 = 1. / c33;
            const double c35 = std::log1p(c34);
            const double c36 = c30 - 0.03109 * c32 * c35;
            const double c37 = c36 * c22;
            const double c38 = ( c8 * c23)  / c25 - c30 + ( c31 * c37)  / c24;
            if (rhoa >= eps && rhob >= eps)
                result.e = c1 * c38;
            if (rhoa < eps) {
                const double c39 = (  - rhob)  / rhob;
                const double c40 = 3. / ( 4. * Pi * rhob) ;
                const double c41 = std::pow(c40, 0.33333333333333333333);
                const double c42 = std::sqrt(c41);
                const double c43 = c41 * c42;
                const double c44 = std::pow(c40, 0.66666666666666666666);
                const double c45 = 0.5 * ( std::pow(( 0.1e-15 * rhob)  / rhob, 1.33333333333333333333) + std::pow(( 1.9999999999999999 * rhob)  / rhob, 1.33333333333333333333) - 2.) ;
                const double c46 = 0.062182 * ( 0.21370 * c41 + 1.)  * std::log1p(1. / ( 0.062182 * ( 7.5957 * c42 + 3.5876 * c41 + 1.6382 * c43 + 0.49294 * c44) ) );
                result.e = rhob * ( ( 0 * ( 2 * rhob)  / rhob * ( std::pow(c39, 2) + 1.)  * 0.033774 * ( 0.11125 * c41 + 1.)  * std::log1p(1. / ( 0.033774 * ( 10.357 * c42 + 3.6231 * c41 + 0.88026 * c43 + 0.49671 * c44) ) ) * c45)  / c25 - c46 + ( std::pow(c39, 4) * ( c46 - 0.03109 * ( 0.20548 * c41 + 1.)  * std::log1p(1. / ( 0.03109 * ( 14.1189 * c42 + 6.1977 * c41 + 3.3662 * c43 + 0.62517 * c44) ) ))  * c45)  / c24) ;
            }
            if (rhob < eps) {
                const double c47 = 1;
                const double c48 = 3. / ( 4. * Pi * rhoa) ;
                const double c49 = std::pow(c48, 0.33333333333333333333);
                const double c50 = std::sqrt(c49);
                const double c51 = c49 * c50;
                const double c52 = std::pow(c48, 0.66666666666666666666);
                const double c53 = 0.5 * ( std::pow(( 1.9999999999999999 * rhoa)  / rhoa, 1.33333333333333333333) + std::pow(( 0.1e-15 * rhoa)  / rhoa, 1.33333333333333333333) - 2.) ;
                const double c54 = 0.062182 * ( 0.21370 * c49 + 1.)  * std::log1p(1. / ( 0.062182 * ( 7.5957 * c50 + 3.5876 * c49 + 1.6382 * c51 + 0.49294 * c52) ) );
                result.e = rhoa * ( ( ( 2 * rhoa)  / rhoa * 0 * ( std::pow(c47, 2) + 1.)  * 0.033774 * ( 0.11125 * c49 + 1.)  * std::log1p(1. / ( 0.033774 * ( 10.357 * c50 + 3.6231 * c49 + 0.88026 * c51 + 0.49671 * c52) ) ) * c53)  / c25 - c54 + ( std::pow(c47, 4) * ( c54 - 0.03109 * ( 0.20548 * c49 + 1.)  * std::log1p(1. / ( 0.03109 * ( 14.1189 * c50 + 6.1977 * c49 + 3.3662 * c51 + 0.62517 * c52) ) ))  * c53)  / c24) ;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c55 = 2. * rhob;
            const double c56 = std::pow(c1, 2);
            const double c57 = c55 / c56;
            const double c58 = -2. * rhob;
            const double c59 = c58 / c56;
            const double c60 = c3 * c57 + c2 * c59;
            const double c61 = 2. * c5 * c57;
            const double c62 = c7 * c60 + c4 * c61;
            const double c63 = std::pow(c10, -0.66666666666666666666);
            const double c64 = 4. * Pi;
            const double c65 = -3. * c64;
            const double c66 = std::pow(c9, 2);
            const double c67 = c65 / c66;
            const double c68 = 0.33333333333333333333 * c63 * c67;
            const double c69 = 0.11125 * c68;
            const double c70 = 2. * c13;
            const double c71 = c68 / c70;
            const double c72 = c13 * c68 + c11 * c71;
            const double c73 = std::pow(c10, -0.33333333333333333333);
            const double c74 = 0.66666666666666666666 * c73 * c67;
            const double c75 = 0.033774 * ( 10.357 * c71 + 3.6231 * c68 + 0.88026 * c72 + 0.49671 * c74) ;
            const double c76 =  - c75;
            const double c77 = std::pow(c16, 2);
            const double c78 = c76 / c77;
            const double c79 = c17 + 1.;
            const double c80 = c78 / c79;
            const double c81 = c18 * c69 + c12 * c80;
            const double c82 = c22 * c81;
            const double c83 = std::pow(c20, 0.33333333333333333333);
            const double c84 = 1.9999999999999998 * rhob;
            const double c85 = c84 / c56;
            const double c86 = std::pow(c21, 0.33333333333333333333);
            const double c87 = -1.9999999999999998 * rhob;
            const double c88 = c87 / c56;
            const double c89 = 0.5 * ( 1.33333333333333333333 * c83 * c85 + 1.33333333333333333333 * c86 * c88) ;
            const double c90 = 0.033774 * ( c82 + c19 * c89) ;
            const double c91 = 0.2137 * c68;
            const double c92 = 0.062182 * ( 7.5957 * c71 + 3.5876 * c68 + 1.6382 * c72 + 0.49294 * c74) ;
            const double c93 =  - c92;
            const double c94 = std::pow(c27, 2);
            const double c95 = c93 / c94;
            const double c96 = c28 + 1.;
            const double c97 = c95 / c96;
            const double c98 = 0.062182 * ( c29 * c91 + c26 * c97) ;
            const double c99 = std::pow(c5, 3);
            const double c100 = 4. * c99 * c57;
            const double c101 = 0.20548 * c68;
            const double c102 = 0.03109 * ( 14.1189 * c71 + 6.1977 * c68 + 3.3662 * c72 + 0.62517 * c74) ;
            const double c103 =  - c102;
            const double c104 = std::pow(c33, 2);
            const double c105 = c103 / c104;
            const double c106 = c34 + 1.;
            const double c107 = c105 / c106;
            const double c108 = c98 - 0.03109 * ( c35 * c101 + c32 * c107) ;
            const double c109 = c22 * c108;
            const double c110 = c109 + c36 * c89;
            const double c111 = ( c23 * c62 + c8 * c90)  / c25 - c98 + ( c37 * c100 + c31 * c110)  / c24;
            const double c112 = -2. * rhoa;
            const double c113 = c112 / c56;
            const double c114 = 2. * rhoa;
            const double c115 = c114 / c56;
            const double c116 = c3 * c113 + c2 * c115;
            const double c117 = 2. * c5 * c113;
            const double c118 = c7 * c116 + c4 * c117;
            const double c119 = -1.9999999999999998 * rhoa;
            const double c120 = c119 / c56;
            const double c121 = 1.9999999999999998 * rhoa;
            const double c122 = c121 / c56;
            const double c123 = 0.5 * ( 1.33333333333333333333 * c83 * c120 + 1.33333333333333333333 * c86 * c122) ;
            const double c124 = 0.033774 * ( c82 + c19 * c123) ;
            const double c125 = 4. * c99 * c113;
            const double c126 = c109 + c36 * c123;
            const double c127 = ( c23 * c118 + c8 * c124)  / c25 - c98 + ( c37 * c125 + c31 * c126)  / c24;
            if (rhoa >= eps)
                result.de_dra = c38 + c1 * c111;
            if (rhob >= eps)
                result.de_drb = c38 + c1 * c127;


            if (n < 2)
                return result;

            // Second derivatives

            const double c128 = 2. * c1;
            const double c129 = c128 * c55;
            const double c130 =  - c129;
            const double c131 = std::pow(c56, 2);
            const double c132 = c130 / c131;
            const double c133 = c128 * c58;
            const double c134 =  - c133;
            const double c135 = c134 / c131;
            const double c136 = c57 * c59 + c3 * c132 + c59 * c57 + c2 * c135;
            const double c137 = 2. * ( std::pow(c57, 2) + c5 * c132) ;
            const double c138 = c60 * c61 + c7 * c136 + c61 * c60 + c4 * c137;
            const double c139 = std::pow(c10, -1.66666666666666666666);
            const double c140 = -0.66666666666666666666 * c139 * c67;
            const double c141 = 2. * c9 * c64;
            const double c142 =  - c141 * c65;
            const double c143 = std::pow(c66, 2);
            const double c144 = c142 / c143;
            const double c145 = 0.33333333333333333333 * ( c67 * c140 + c63 * c144) ;
            const double c146 = 0.11125 * c145;
            const double c147 = 2. * c71;
            const double c148 = c147 * c68;
            const double c149 = std::pow(c70, 2);
            const double c150 = c145 / c70 - c148 / c149;
            const double c151 = c68 * c71 + c13 * c145 + c71 * c68 + c11 * c150;
            const double c152 = std::pow(c10, -1.33333333333333333333);
            const double c153 = -0.33333333333333333333 * c152 * c67;
            const double c154 = 0.66666666666666666666 * ( c67 * c153 + c73 * c144) ;
            const double c155 = 0.033774 * ( 10.357 * c150 + 3.6231 * c145 + 0.88026 * c151 + 0.49671 * c154) ;
            const double c156 =  - c155;
            const double c157 = 2. * c16 * c75;
            const double c158 = c157 * c76;
            const double c159 = std::pow(c77, 2);
            const double c160 = c156 / c77 - c158 / c159;
            const double c161 = std::pow(c78, 2);
            const double c162 = std::pow(c79, 2);
            const double c163 = c160 / c79 - c161 / c162;
            const double c164 = c69 * c80 + c18 * c146 + c80 * c69 + c12 * c163;
            const double c165 = c22 * c164;
            const double c166 = c89 * c81;
            const double c167 = std::pow(c20, -0.66666666666666666666);
            const double c168 = 0.33333333333333333333 * c167 * c85;
            const double c169 = c128 * c84;
            const double c170 =  - c169;
            const double c171 = c170 / c131;
            const double c172 = std::pow(c21, -0.66666666666666666666);
            const double c173 = 0.33333333333333333333 * c172 * c88;
            const double c174 = c128 * c87;
            const double c175 =  - c174;
            const double c176 = c175 / c131;
            const double c177 = 0.5 * ( 1.33333333333333333333 * ( c85 * c168 + c83 * c171)  + 1.33333333333333333333 * ( c88 * c173 + c86 * c176) ) ;
            const double c178 = 0.033774 * ( c81 * c89 + c165 + c166 + c19 * c177) ;
            const double c179 = 0.2137 * c145;
            const double c180 = 0.062182 * ( 7.5957 * c150 + 3.5876 * c145 + 1.6382 * c151 + 0.49294 * c154) ;
            const double c181 =  - c180;
            const double c182 = 2. * c27 * c92;
            const double c183 = c182 * c93;
            const double c184 = std::pow(c94, 2);
            const double c185 = c181 / c94 - c183 / c184;
            const double c186 = std::pow(c95, 2);
            const double c187 = std::pow(c96, 2);
            const double c188 = c185 / c96 - c186 / c187;
            const double c189 = 0.062182 * ( c91 * c97 + c29 * c179 + c97 * c91 + c26 * c188) ;
            const double c190 = 3. * c6 * c57;
            const double c191 = 4. * ( c57 * c190 + c99 * c132) ;
            const double c192 = 0.20548 * c145;
            const double c193 = 0.03109 * ( 14.1189 * c150 + 6.1977 * c145 + 3.3662 * c151 + 0.62517 * c154) ;
            const double c194 =  - c193;
            const double c195 = 2. * c33 * c102;
            const double c196 = c195 * c103;
            const double c197 = std::pow(c104, 2);
            const double c198 = c194 / c104 - c196 / c197;
            const double c199 = std::pow(c105, 2);
            const double c200 = std::pow(c106, 2);
            const double c201 = c198 / c106 - c199 / c200;
            const double c202 = c189 - 0.03109 * ( c101 * c107 + c35 * c192 + c107 * c101 + c32 * c201) ;
            const double c203 = c22 * c202;
            const double c204 = c89 * c108;
            const double c205 = c108 * c89 + c203 + c204 + c36 * c177;
            const double c206 = ( c62 * c90 + c23 * c138 + c90 * c62 + c8 * c178)  / c25 - c189 + ( c100 * c110 + c37 * c191 + c110 * c100 + c31 * c205)  / c24;
            const double c207 = 2. / c56;
            const double c208 = c207 - c129 / c131;
            const double c209 =  - ( c207 + c133 / c131) ;
            const double c210 = c57 * c115 + c3 * c208 + c59 * c113 + c2 * c209;
            const double c211 = 2. * ( c57 * c113 + c5 * c208) ;
            const double c212 = c60 * c117 + c7 * c210 + c61 * c116 + c4 * c211;
            const double c213 = c81 * c123 + c165;
            const double c214 = 0.33333333333333333333 * c167 * c120;
            const double c215 = 1.9999999999999998 / c56;
            const double c216 = c215 - c169 / c131;
            const double c217 = 0.33333333333333333333 * c172 * c122;
            const double c218 =  - ( c215 + c174 / c131) ;
            const double c219 = 0.5 * ( 1.33333333333333333333 * ( c85 * c214 + c83 * c216)  + 1.33333333333333333333 * ( c88 * c217 + c86 * c218) ) ;
            const double c220 = 0.033774 * ( c213 + c166 + c19 * c219) ;
            const double c221 = 3. * c6 * c113;
            const double c222 = 4. * ( c57 * c221 + c99 * c208) ;
            const double c223 = c108 * c123 + c203;
            const double c224 = c223 + c204 + c36 * c219;
            const double c225 = ( c62 * c124 + c23 * c212 + c90 * c118 + c8 * c220)  / c25 - c189 + ( c100 * c126 + c37 * c222 + c110 * c125 + c31 * c224)  / c24;
            const double c226 =  - c128 * c112;
            const double c227 = c226 / c131;
            const double c228 =  - c128 * c114;
            const double c229 = c228 / c131;
            const double c230 = c113 * c115 + c3 * c227 + c115 * c113 + c2 * c229;
            const double c231 = 2. * ( std::pow(c113, 2) + c5 * c227) ;
            const double c232 = c116 * c117 + c7 * c230 + c117 * c116 + c4 * c231;
            const double c233 =  - c128 * c119;
            const double c234 = c233 / c131;
            const double c235 =  - c128 * c121;
            const double c236 = c235 / c131;
            const double c237 = 0.5 * ( 1.33333333333333333333 * ( c120 * c214 + c83 * c234)  + 1.33333333333333333333 * ( c122 * c217 + c86 * c236) ) ;
            const double c238 = 0.033774 * ( c213 + c123 * c81 + c19 * c237) ;
            const double c239 = 4. * ( c113 * c221 + c99 * c227) ;
            const double c240 = c223 + c123 * c108 + c36 * c237;
            const double c241 = ( c118 * c124 + c23 * c232 + c124 * c118 + c8 * c238)  / c25 - c189 + ( c125 * c126 + c37 * c239 + c126 * c125 + c31 * c240)  / c24;
            if (rhoa >= eps)
                result.d2e_drara = c111 + c111 + c1 * c206;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c127 + c111 + c1 * c225;
            if (rhob >= eps)
                result.d2e_drbrb = c127 + c127 + c1 * c241;


            if (n < 3)
                return result;

            // Third derivatives

            const double c242 = c90 * c138;
            const double c243 = c62 * c178;
            const double c244 = c61 * c136;
            const double c245 = c60 * c137;
            const double c246 = c59 * c132;
            const double c247 = c57 * c135;
            const double c248 = 2. * c55;
            const double c249 = 2. * c56 * c128;
            const double c250 = std::pow(c131, 2);
            const double c251 = ( c249 * c130)  / c250;
            const double c252 = (  - c248)  / c131 - c251;
            const double c253 = 2. * c58;
            const double c254 = ( c249 * c134)  / c250;
            const double c255 = c89 * c164;
            const double c256 = c81 * c177;
            const double c257 = c80 * c146;
            const double c258 = c69 * c163;
            const double c259 = (  - c65 * 2. * std::pow(c64, 2))  / c143 - ( 2. * c66 * c141 * c142)  / std::pow(c143, 2);
            const double c260 = 0.33333333333333333333 * ( c140 * c144 + c67 * -0.66666666666666666666 * ( c67 * -1.66666666666666666666 * std::pow(c10, -2.66666666666666666666) * c67 + c139 * c144)  + c144 * c140 + c63 * c259) ;
            const double c261 = c147 * c145;
            const double c262 = c260 / c70 - c261 / c149 - ( ( c68 * 2. * c150 + c261)  / c149 - ( 2. * c70 * c147 * c148)  / std::pow(c149, 2)) ;
            const double c263 = c71 * c145;
            const double c264 = c68 * c150;
            const double c265 = c263 + c264 + c145 * c71 + c13 * c260 + c264 + c263 + c150 * c68 + c11 * c262;
            const double c266 = 0.66666666666666666666 * ( c153 * c144 + c67 * -0.33333333333333333333 * ( c67 * -1.33333333333333333333 * std::pow(c10, -2.33333333333333333333) * c67 + c152 * c144)  + c144 * c153 + c73 * c259) ;
            const double c267 = c157 * c156;
            const double c268 = c78 * c160;
            const double c269 = c22 * ( c257 + c258 + c146 * c80 + c18 * 0.11125 * c260 + c258 + c257 + c163 * c69 + c12 * ( ( (  - 0.033774 * ( 10.357 * c262 + 3.6231 * c260 + 0.88026 * c265 + 0.49671 * c266) )  / c77 - c267 / c159 - ( ( c76 * 2. * ( std::pow(c75, 2) + c16 * c155)  + c267)  / c159 - ( 2. * c77 * c157 * c158)  / std::pow(c159, 2)) )  / c79 - c268 / c162 - ( ( 2. * c268)  / c162 - ( 2. * c79 * c78 * c161)  / std::pow(c162, 2)) ) ) ;
            const double c270 = c177 * c81;
            const double c271 = std::pow(c20, -1.66666666666666666666);
            const double c272 = 2. * c84;
            const double c273 = ( c249 * c170)  / c250;
            const double c274 = std::pow(c21, -1.66666666666666666666);
            const double c275 = 2. * c87;
            const double c276 = ( c249 * c175)  / c250;
            const double c277 = 0.5 * ( 1.33333333333333333333 * ( c168 * c171 + c85 * 0.33333333333333333333 * ( c85 * -0.66666666666666666666 * c271 * c85 + c167 * c171)  + c171 * c168 + c83 * ( (  - c272)  / c131 - c273) )  + 1.33333333333333333333 * ( c173 * c176 + c88 * 0.33333333333333333333 * ( c88 * -0.66666666666666666666 * c274 * c88 + c172 * c176)  + c176 * c173 + c86 * ( (  - c275)  / c131 - c276) ) ) ;
            const double c278 = c97 * c179;
            const double c279 = c91 * c188;
            const double c280 = c182 * c181;
            const double c281 = c95 * c185;
            const double c282 = 0.062182 * ( c278 + c279 + c179 * c97 + c29 * 0.2137 * c260 + c279 + c278 + c188 * c91 + c26 * ( ( (  - 0.062182 * ( 7.5957 * c262 + 3.5876 * c260 + 1.6382 * c265 + 0.49294 * c266) )  / c94 - c280 / c184 - ( ( c93 * 2. * ( std::pow(c92, 2) + c27 * c180)  + c280)  / c184 - ( 2. * c94 * c182 * c183)  / std::pow(c184, 2)) )  / c96 - c281 / c187 - ( ( 2. * c281)  / c187 - ( 2. * c96 * c95 * c186)  / std::pow(c187, 2)) ) ) ;
            const double c283 = c110 * c191;
            const double c284 = c100 * c205;
            const double c285 = c89 * c202;
            const double c286 = c108 * c177;
            const double c287 = c107 * c192;
            const double c288 = c101 * c201;
            const double c289 = c195 * c194;
            const double c290 = c105 * c198;
            const double c291 = c22 * ( c282 - 0.03109 * ( c287 + c288 + c192 * c107 + c35 * 0.20548 * c260 + c288 + c287 + c201 * c101 + c32 * ( ( (  - 0.03109 * ( 14.1189 * c262 + 6.1977 * c260 + 3.3662 * c265 + 0.62517 * c266) )  / c104 - c289 / c197 - ( ( c103 * 2. * ( std::pow(c102, 2) + c33 * c193)  + c289)  / c197 - ( 2. * c104 * c195 * c196)  / std::pow(c197, 2)) )  / c106 - c290 / c200 - ( ( 2. * c290)  / c200 - ( 2. * c106 * c105 * c199)  / std::pow(c200, 2)) ) ) ) ;
            const double c292 = c177 * c108;
            const double c293 = c90 * c212;
            const double c294 = c62 * c220;
            const double c295 = c61 * c210;
            const double c296 = c60 * c211;
            const double c297 = c59 * c208;
            const double c298 = c57 * c209;
            const double c299 = 2. * c128;
            const double c300 = c248 + c299;
            const double c301 = (  - c300)  / c131 - c251;
            const double c302 = c253 - c299;
            const double c303 = c81 * c219;
            const double c304 = c164 * c123 + c269;
            const double c305 = c303 + c255;
            const double c306 = -0.66666666666666666666 * c271 * c120;
            const double c307 = 1.9999999999999998 * c128;
            const double c308 = c272 + c307;
            const double c309 = -0.66666666666666666666 * c274 * c122;
            const double c310 = c275 - c307;
            const double c311 = 0.5 * ( 1.33333333333333333333 * ( c168 * c216 + c85 * 0.33333333333333333333 * ( c85 * c306 + c167 * c216)  + c171 * c214 + c83 * ( (  - c308)  / c131 - c273) )  + 1.33333333333333333333 * ( c173 * c218 + c88 * 0.33333333333333333333 * ( c88 * c309 + c172 * c218)  + c176 * c217 + c86 * ( (  - c310)  / c131 - c276) ) ) ;
            const double c312 = c110 * c222;
            const double c313 = c100 * c224;
            const double c314 = c108 * c219;
            const double c315 = c202 * c123 + c291;
            const double c316 = c314 + c285;
            const double c317 = ( -2. * c128)  / c131;
            const double c318 = c317 - ( c300 / c131 - ( c249 * c129)  / c250) ;
            const double c319 = c123 * c164;
            const double c320 = c81 * c237;
            const double c321 = c319 + c320 + c304;
            const double c322 = 0.33333333333333333333 * ( c120 * c306 + c167 * c234) ;
            const double c323 = ( -1.9999999999999998 * c128)  / c131;
            const double c324 = 0.33333333333333333333 * ( c122 * c309 + c172 * c236) ;
            const double c325 = 0.5 * ( 1.33333333333333333333 * ( c214 * c216 + c85 * c322 + c216 * c214 + c83 * ( c323 - ( c308 / c131 - ( c249 * c169)  / c250) ) )  + 1.33333333333333333333 * ( c217 * c218 + c88 * c324 + c218 * c217 + c86 * (  - ( c323 + c310 / c131 - ( c249 * c174)  / c250) ) ) ) ;
            const double c326 = 3. * ( c113 * c117 + c6 * c227) ;
            const double c327 = c123 * c202;
            const double c328 = c108 * c237;
            const double c329 = c327 + c328 + c315;
            const double c330 = c124 * c232;
            const double c331 = c118 * c238;
            const double c332 = c117 * c230;
            const double c333 = c116 * c231;
            const double c334 = c115 * c227;
            const double c335 = c113 * c229;
            const double c336 = (  - 2. * c112)  / c131 - ( c249 * c226)  / c250;
            const double c337 = 0.5 * ( 1.33333333333333333333 * ( c214 * c234 + c120 * c322 + c234 * c214 + c83 * ( (  - 2. * c119)  / c131 - ( c249 * c233)  / c250) )  + 1.33333333333333333333 * ( c217 * c236 + c122 * c324 + c236 * c217 + c86 * ( (  - 2. * c121)  / c131 - ( c249 * c235)  / c250) ) ) ;
            const double c338 = c126 * c239;
            const double c339 = c125 * c240;
            if (rhoa >= eps)
                result.d3e_drarara = c206 + c206 + c206 + c1 * ( ( c242 + c243 + c138 * c90 + c23 * ( c244 + c245 + c136 * c61 + c7 * ( c246 + c247 + c132 * c59 + c3 * c252 + c247 + c246 + c135 * c57 + c2 * ( (  - c253)  / c131 - c254) )  + c245 + c244 + c137 * c60 + c4 * 2. * ( 2. * c57 * c132 + c132 * c57 + c5 * c252) )  + c243 + c242 + c178 * c62 + c8 * 0.033774 * ( c255 + c256 + c164 * c89 + c269 + c256 + c255 + c270 + c19 * c277) )  / c25 - c282 + ( c283 + c284 + c191 * c110 + c37 * 4. * ( c190 * c132 + c57 * 3. * ( c57 * c61 + c6 * c132)  + c132 * c190 + c99 * c252)  + c284 + c283 + c205 * c100 + c31 * ( c285 + c286 + c202 * c89 + c291 + c286 + c285 + c292 + c36 * c277) )  / c24) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c225 + c225 + c206 + c1 * ( ( c293 + c294 + c138 * c124 + c23 * ( c295 + c296 + c136 * c117 + c7 * ( c297 + c298 + c132 * c115 + c3 * c301 + c298 + c297 + c135 * c113 + c2 * ( (  - c302)  / c131 - c254) )  + c296 + c295 + c137 * c116 + c4 * 2. * ( 2. * c57 * c208 + c132 * c113 + c5 * c301) )  + c294 + c293 + c178 * c118 + c8 * 0.033774 * ( c255 + c303 + c304 + c305 + c270 + c19 * c311) )  / c25 - c282 + ( c312 + c313 + c191 * c126 + c37 * 4. * ( c190 * c208 + c57 * 3. * ( c57 * c117 + c6 * c208)  + c132 * c221 + c99 * c301)  + c313 + c312 + c205 * c125 + c31 * ( c285 + c314 + c315 + c316 + c292 + c36 * c311) )  / c24) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c241 + c225 + c225 + c1 * ( ( c124 * c212 + c62 * c238 + c212 * c124 + c23 * ( c117 * c210 + c60 * c231 + c210 * c117 + c7 * ( c115 * c208 + c57 * c229 + c208 * c115 + c3 * c318 + c113 * c209 + c59 * c227 + c209 * c113 + c2 * (  - ( c317 + c302 / c131 - ( c249 * c133)  / c250) ) )  + c116 * c211 + c61 * c230 + c211 * c116 + c4 * 2. * ( c113 * c208 + c57 * c227 + c208 * c113 + c5 * c318) )  + c118 * c220 + c90 * c232 + c220 * c118 + c8 * 0.033774 * ( c321 + c305 + c219 * c81 + c19 * c325) )  / c25 - c282 + ( c126 * c222 + c100 * c240 + c222 * c126 + c37 * 4. * ( c221 * c208 + c57 * c326 + c208 * c221 + c99 * c318)  + c125 * c224 + c110 * c239 + c224 * c125 + c31 * ( c329 + c316 + c219 * c108 + c36 * c325) )  / c24) ;
            if (rhob >= eps)
                result.d3e_drbrbrb = c241 + c241 + c241 + c1 * ( ( c330 + c331 + c232 * c124 + c23 * ( c332 + c333 + c230 * c117 + c7 * ( c334 + c335 + c227 * c115 + c3 * c336 + c335 + c334 + c229 * c113 + c2 * ( (  - 2. * c114)  / c131 - ( c249 * c228)  / c250) )  + c333 + c332 + c231 * c116 + c4 * 2. * ( 2. * c113 * c227 + c227 * c113 + c5 * c336) )  + c331 + c330 + c238 * c118 + c8 * 0.033774 * ( c321 + c320 + c319 + c237 * c81 + c19 * c337) )  / c25 - c282 + ( c338 + c339 + c239 * c126 + c37 * 4. * ( c221 * c227 + c113 * c326 + c227 * c221 + c99 * c336)  + c339 + c338 + c240 * c125 + c31 * ( c329 + c328 + c327 + c237 * c108 + c36 * c337) )  / c24) ;


            return result;
        }
    }
}

