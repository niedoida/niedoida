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
        XCFunctionalData becke88_x_functional(
            double rhoa, double rhob,
            double gammaaa, double gammaab, double gammabb,
            unsigned n)
        {
            const double eps = std::numeric_limits<double>::epsilon();
            // gamma_aa, gamma_ab and gamma_bb are products of two density
            // gradients, so they count as zero below eps^2, where the
            // gradients are below eps, as the densities are in the guards
            // by eps.  Far from the nuclei gamma drops below eps while the
            // derivatives with respect to it stay large (those of B88 grow
            // like 1/|grad rho|): guarding them by eps left the potential
            // short of the derivative of the energy.
            const double eps_gamma = eps * eps;
            const double Pi = 3.1415926535897932384626433832795028842;

            XCFunctionalData result;

            if (rhoa + rhob < 2 * eps)
                return result;

            // The derivatives share their subexpressions, so the variables
            // of each order serve the higher orders too.  They are computed
            // whatever the guards on the derivatives: those keep only the
            // derivatives with respect to a density below eps, or a gamma
            // below eps_gamma, zero, and the variables only they need may
            // come out infinite or NaN, unused.

            // Value of the functional itself

            const double c1 = std::pow(rhoa, 1.33333333333333333333);
            const double c2 = 1.5 * std::pow(3. / ( 4. * Pi) , 0.33333333333333333333);
            const double c3 = std::sqrt(gammaaa);
            const double c4 = c3 / c1;
            const double c5 = std::pow(c4, 2);
            const double c6 = 0.0042 * c5;
            const double c7 = std::asinh(c4);
            const double c8 = 0.0252 * c3;
            const double c9 = c7 * c8;
            const double c10 = c9 / c1 + 1.;
            const double c11 = c2 + c6 / c10;
            const double c12 = std::pow(rhob, 1.33333333333333333333);
            const double c13 = std::sqrt(gammabb);
            const double c14 = c13 / c12;
            const double c15 = std::pow(c14, 2);
            const double c16 = 0.0042 * c15;
            const double c17 = std::asinh(c14);
            const double c18 = 0.0252 * c13;
            const double c19 = c17 * c18;
            const double c20 = c19 / c12 + 1.;
            const double c21 = c2 + c16 / c20;
            result.e = (rhoa >= eps ?  - c1 * c11 : 0.) + (rhob >= eps ?  - c12 * c21 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c22 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c23 =  - c22 * c3;
            const double c24 = std::pow(c1, 2);
            const double c25 = c23 / c24;
            const double c26 = 2. * c4 * c25;
            const double c27 = 0.0042 * c26;
            const double c28 = std::sqrt(c5 + 1.);
            const double c29 = c25 / c28;
            const double c30 = c8 * c29;
            const double c31 = c22 * c9;
            const double c32 = c30 / c1 - c31 / c24;
            const double c33 = c32 * c6;
            const double c34 = std::pow(c10, 2);
            const double c35 = c27 / c10 - c33 / c34;
            const double c36 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c37 =  - c36 * c13;
            const double c38 = std::pow(c12, 2);
            const double c39 = c37 / c38;
            const double c40 = 2. * c14 * c39;
            const double c41 = 0.0042 * c40;
            const double c42 = std::sqrt(c15 + 1.);
            const double c43 = c39 / c42;
            const double c44 = c18 * c43;
            const double c45 = c36 * c19;
            const double c46 = c44 / c12 - c45 / c38;
            const double c47 = c46 * c16;
            const double c48 = std::pow(c20, 2);
            const double c49 = c41 / c20 - c47 / c48;
            const double c50 = 2. * c3;
            const double c51 = 1. / c50;
            const double c52 = c51 / c1;
            const double c53 = 2. * c4 * c52;
            const double c54 = 0.0042 * c53;
            const double c55 = c52 / c28;
            const double c56 = 0.0252 * c51;
            const double c57 = c8 * c55 + c7 * c56;
            const double c58 = c57 / c1;
            const double c59 = c58 * c6;
            const double c60 = c54 / c10 - c59 / c34;
            const double c61 = 2. * c13;
            const double c62 = 1. / c61;
            const double c63 = c62 / c12;
            const double c64 = 2. * c14 * c63;
            const double c65 = 0.0042 * c64;
            const double c66 = c63 / c42;
            const double c67 = 0.0252 * c62;
            const double c68 = c18 * c66 + c17 * c67;
            const double c69 = c68 / c12;
            const double c70 = c69 * c16;
            const double c71 = c65 / c20 - c70 / c48;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c11 * c22 + c1 * c35)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c21 * c36 + c12 * c49)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - c1 * c60 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - c12 * c71 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c72 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c73 =  - c3 * c72;
            const double c74 = 2. * c1 * c22;
            const double c75 = c74 * c23;
            const double c76 = std::pow(c24, 2);
            const double c77 = c73 / c24 - c75 / c76;
            const double c78 = 2. * ( std::pow(c25, 2) + c4 * c77) ;
            const double c79 = 0.0042 * c78;
            const double c80 = c32 * c27;
            const double c81 = 2. * c28;
            const double c82 = c26 / c81;
            const double c83 = c82 * c25;
            const double c84 = std::pow(c28, 2);
            const double c85 = c77 / c28 - c83 / c84;
            const double c86 = c8 * c85;
            const double c87 = c22 * c30;
            const double c88 = c9 * c72 + c87;
            const double c89 = c74 * c31;
            const double c90 = c86 / c1 - c87 / c24 - ( c88 / c24 - c89 / c76) ;
            const double c91 = c6 * c90 + c80;
            const double c92 = 2. * c10 * c32;
            const double c93 = c92 * c33;
            const double c94 = std::pow(c34, 2);
            const double c95 = c79 / c10 - c80 / c34 - ( c91 / c34 - c93 / c94) ;
            const double c96 =  - c22 * c51;
            const double c97 = c96 / c24;
            const double c98 = 2. * ( c25 * c52 + c4 * c97) ;
            const double c99 = 0.0042 * c98;
            const double c100 = c58 * c27;
            const double c101 = c53 / c81;
            const double c102 = c101 * c25;
            const double c103 = c97 / c28 - c102 / c84;
            const double c104 = c29 * c56 + c8 * c103;
            const double c105 = c22 * c57;
            const double c106 = c104 / c1 - c105 / c24;
            const double c107 = c6 * c106 + c32 * c54;
            const double c108 = 2. * c10 * c58;
            const double c109 = c108 * c33;
            const double c110 = c99 / c10 - c100 / c34 - ( c107 / c34 - c109 / c94) ;
            const double c111 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c112 =  - c13 * c111;
            const double c113 = 2. * c12 * c36;
            const double c114 = c113 * c37;
            const double c115 = std::pow(c38, 2);
            const double c116 = c112 / c38 - c114 / c115;
            const double c117 = 2. * ( std::pow(c39, 2) + c14 * c116) ;
            const double c118 = 0.0042 * c117;
            const double c119 = c46 * c41;
            const double c120 = 2. * c42;
            const double c121 = c40 / c120;
            const double c122 = c121 * c39;
            const double c123 = std::pow(c42, 2);
            const double c124 = c116 / c42 - c122 / c123;
            const double c125 = c18 * c124;
            const double c126 = c36 * c44;
            const double c127 = c19 * c111 + c126;
            const double c128 = c113 * c45;
            const double c129 = c125 / c12 - c126 / c38 - ( c127 / c38 - c128 / c115) ;
            const double c130 = c16 * c129 + c119;
            const double c131 = 2. * c20 * c46;
            const double c132 = c131 * c47;
            const double c133 = std::pow(c48, 2);
            const double c134 = c118 / c20 - c119 / c48 - ( c130 / c48 - c132 / c133) ;
            const double c135 =  - c36 * c62;
            const double c136 = c135 / c38;
            const double c137 = 2. * ( c39 * c63 + c14 * c136) ;
            const double c138 = 0.0042 * c137;
            const double c139 = c69 * c41;
            const double c140 = c64 / c120;
            const double c141 = c140 * c39;
            const double c142 = c136 / c42 - c141 / c123;
            const double c143 = c43 * c67 + c18 * c142;
            const double c144 = c36 * c68;
            const double c145 = c143 / c12 - c144 / c38;
            const double c146 = c16 * c145 + c46 * c65;
            const double c147 = 2. * c20 * c69;
            const double c148 = c147 * c47;
            const double c149 = c138 / c20 - c139 / c48 - ( c146 / c48 - c148 / c133) ;
            const double c150 = 2. * c51;
            const double c151 =  - c150;
            const double c152 = std::pow(c50, 2);
            const double c153 = c151 / c152;
            const double c154 = c153 / c1;
            const double c155 = 2. * ( std::pow(c52, 2) + c4 * c154) ;
            const double c156 = 0.0042 * c155;
            const double c157 = c58 * c54;
            const double c158 = c101 * c52;
            const double c159 = c154 / c28 - c158 / c84;
            const double c160 = 0.0252 * c153;
            const double c161 = c55 * c56 + c8 * c159 + c56 * c55 + c7 * c160;
            const double c162 = c161 / c1;
            const double c163 = c6 * c162 + c157;
            const double c164 = c108 * c59;
            const double c165 = c156 / c10 - c157 / c34 - ( c163 / c34 - c164 / c94) ;
            const double c166 = 2. * c62;
            const double c167 =  - c166;
            const double c168 = std::pow(c61, 2);
            const double c169 = c167 / c168;
            const double c170 = c169 / c12;
            const double c171 = 2. * ( std::pow(c63, 2) + c14 * c170) ;
            const double c172 = 0.0042 * c171;
            const double c173 = c69 * c65;
            const double c174 = c140 * c63;
            const double c175 = c170 / c42 - c174 / c123;
            const double c176 = 0.0252 * c169;
            const double c177 = c66 * c67 + c18 * c175 + c67 * c66 + c17 * c176;
            const double c178 = c177 / c12;
            const double c179 = c16 * c178 + c173;
            const double c180 = c147 * c70;
            const double c181 = c172 / c20 - c173 / c48 - ( c179 / c48 - c180 / c133) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c22 * c35 + c11 * c72 + c35 * c22 + c1 * c95)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c22 * c60 + c1 * c110)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c36 * c49 + c21 * c111 + c49 * c36 + c12 * c134)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c36 * c71 + c12 * c149)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - c1 * c165 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - c12 * c181 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c182 = c35 * c72;
            const double c183 = c22 * c95;
            const double c184 = 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666);
            const double c185 = c74 * c73;
            const double c186 = 2. * ( std::pow(c22, 2) + c1 * c72) ;
            const double c187 = 2. * c24 * c74;
            const double c188 = std::pow(c76, 2);
            const double c189 = (  - c3 * c184)  / c24 - c185 / c76 - ( ( c23 * c186 + c185)  / c76 - ( c187 * c75)  / c188) ;
            const double c190 = c32 * c79;
            const double c191 = c27 * c90 + c190;
            const double c192 = c82 * c77;
            const double c193 = std::pow(c81, 2);
            const double c194 = std::pow(c84, 2);
            const double c195 = c22 * c86;
            const double c196 = c30 * c72 + c195;
            const double c197 = c74 * c88;
            const double c198 = c92 * c91;
            const double c199 = std::pow(c94, 2);
            const double c200 = c22 * c110;
            const double c201 = (  - c72 * c51)  / c24 - ( c74 * c96)  / c76;
            const double c202 = c27 * c106 + c32 * c99;
            const double c203 = 2. * c101;
            const double c204 = 2. * c28 * c101;
            const double c205 = c22 * c104;
            const double c206 = 2. * c34 * c108;
            const double c207 = (  - c22 * c153)  / c24;
            const double c208 = c58 * c99;
            const double c209 = c101 * c97;
            const double c210 = c155 / c81 - ( c203 * c53)  / c193;
            const double c211 = c108 * c107;
            const double c212 = 2. * ( std::pow(c58, 2) + c10 * c162) ;
            const double c213 = c49 * c111;
            const double c214 = c36 * c134;
            const double c215 = 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666);
            const double c216 = c113 * c112;
            const double c217 = 2. * ( std::pow(c36, 2) + c12 * c111) ;
            const double c218 = 2. * c38 * c113;
            const double c219 = std::pow(c115, 2);
            const double c220 = (  - c13 * c215)  / c38 - c216 / c115 - ( ( c37 * c217 + c216)  / c115 - ( c218 * c114)  / c219) ;
            const double c221 = c46 * c118;
            const double c222 = c41 * c129 + c221;
            const double c223 = c121 * c116;
            const double c224 = std::pow(c120, 2);
            const double c225 = std::pow(c123, 2);
            const double c226 = c36 * c125;
            const double c227 = c44 * c111 + c226;
            const double c228 = c113 * c127;
            const double c229 = c131 * c130;
            const double c230 = std::pow(c133, 2);
            const double c231 = c36 * c149;
            const double c232 = (  - c111 * c62)  / c38 - ( c113 * c135)  / c115;
            const double c233 = c41 * c145 + c46 * c138;
            const double c234 = 2. * c140;
            const double c235 = 2. * c42 * c140;
            const double c236 = c36 * c143;
            const double c237 = 2. * c48 * c147;
            const double c238 = (  - c36 * c169)  / c38;
            const double c239 = c69 * c138;
            const double c240 = c140 * c136;
            const double c241 = c171 / c120 - ( c234 * c64)  / c224;
            const double c242 = c147 * c146;
            const double c243 = 2. * ( std::pow(c69, 2) + c20 * c178) ;
            const double c244 = (  - 2. * c153)  / c152 - ( 2. * c50 * c150 * c151)  / std::pow(c152, 2);
            const double c245 = c244 / c1;
            const double c246 = c58 * c156;
            const double c247 = c54 * c162 + c246;
            const double c248 = c56 * c159;
            const double c249 = c55 * c160;
            const double c250 = c101 * c154;
            const double c251 = c108 * c163;
            const double c252 = (  - 2. * c169)  / c168 - ( 2. * c61 * c166 * c167)  / std::pow(c168, 2);
            const double c253 = c252 / c12;
            const double c254 = c69 * c172;
            const double c255 = c65 * c178 + c254;
            const double c256 = c67 * c175;
            const double c257 = c66 * c176;
            const double c258 = c140 * c170;
            const double c259 = c147 * c179;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c182 + c183 + c72 * c35 + c11 * c184 + c183 + c182 + c95 * c22 + c1 * ( ( 0.0042 * 2. * ( 2. * c25 * c77 + c77 * c25 + c4 * c189) )  / c10 - c190 / c34 - ( c191 / c34 - ( c92 * c80)  / c94)  - ( ( c90 * c27 + c6 * ( ( c8 * ( c189 / c28 - c192 / c84 - ( ( c25 * ( c78 / c81 - ( 2. * c82 * c26)  / c193)  + c192)  / c84 - ( 2. * c28 * c82 * c83)  / c194) ) )  / c1 - c195 / c24 - ( c196 / c24 - ( c74 * c87)  / c76)  - ( ( c72 * c30 + c9 * c184 + c196)  / c24 - c197 / c76 - ( ( c31 * c186 + c197)  / c76 - ( c187 * c89)  / c188) ) )  + c191)  / c34 - c198 / c94 - ( ( c33 * 2. * ( std::pow(c32, 2) + c10 * c90)  + c198)  / c94 - ( 2. * c34 * c92 * c93)  / c199) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c200 + c72 * c60 + c200 + c1 * ( ( 0.0042 * 2. * ( 2. * c25 * c97 + c77 * c52 + c4 * c201) )  / c10 - ( c58 * c79)  / c34 - ( c202 / c34 - ( c108 * c80)  / c94)  - ( ( c90 * c54 + c6 * ( ( c85 * c56 + c8 * ( c201 / c28 - ( c101 * c77)  / c84 - ( ( c25 * ( c98 / c81 - ( c203 * c26)  / c193)  + c82 * c97)  / c84 - ( c204 * c83)  / c194) ) )  / c1 - c205 / c24 - ( ( c72 * c57 + c205)  / c24 - ( c74 * c105)  / c76) )  + c202)  / c34 - ( c108 * c91)  / c94 - ( ( c33 * 2. * ( c32 * c58 + c10 * c106)  + c92 * c107)  / c94 - ( c206 * c93)  / c199) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c22 * c165 + c1 * ( ( 0.0042 * 2. * ( c52 * c97 + c25 * c154 + c97 * c52 + c4 * c207) )  / c10 - c208 / c34 - ( ( c27 * c162 + c208)  / c34 - ( c108 * c100)  / c94)  - ( ( c106 * c54 + c6 * ( ( c56 * c103 + c29 * c160 + c103 * c56 + c8 * ( c207 / c28 - c209 / c84 - ( ( c25 * c210 + c209)  / c84 - ( c204 * c102)  / c194) ) )  / c1 - ( c22 * c161)  / c24)  + c54 * c106 + c32 * c156)  / c34 - c211 / c94 - ( ( c33 * c212 + c211)  / c94 - ( c206 * c109)  / c199) ) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c213 + c214 + c111 * c49 + c21 * c215 + c214 + c213 + c134 * c36 + c12 * ( ( 0.0042 * 2. * ( 2. * c39 * c116 + c116 * c39 + c14 * c220) )  / c20 - c221 / c48 - ( c222 / c48 - ( c131 * c119)  / c133)  - ( ( c129 * c41 + c16 * ( ( c18 * ( c220 / c42 - c223 / c123 - ( ( c39 * ( c117 / c120 - ( 2. * c121 * c40)  / c224)  + c223)  / c123 - ( 2. * c42 * c121 * c122)  / c225) ) )  / c12 - c226 / c38 - ( c227 / c38 - ( c113 * c126)  / c115)  - ( ( c111 * c44 + c19 * c215 + c227)  / c38 - c228 / c115 - ( ( c45 * c217 + c228)  / c115 - ( c218 * c128)  / c219) ) )  + c222)  / c48 - c229 / c133 - ( ( c47 * 2. * ( std::pow(c46, 2) + c20 * c129)  + c229)  / c133 - ( 2. * c48 * c131 * c132)  / c230) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c231 + c111 * c71 + c231 + c12 * ( ( 0.0042 * 2. * ( 2. * c39 * c136 + c116 * c63 + c14 * c232) )  / c20 - ( c69 * c118)  / c48 - ( c233 / c48 - ( c147 * c119)  / c133)  - ( ( c129 * c65 + c16 * ( ( c124 * c67 + c18 * ( c232 / c42 - ( c140 * c116)  / c123 - ( ( c39 * ( c137 / c120 - ( c234 * c40)  / c224)  + c121 * c136)  / c123 - ( c235 * c122)  / c225) ) )  / c12 - c236 / c38 - ( ( c111 * c68 + c236)  / c38 - ( c113 * c144)  / c115) )  + c233)  / c48 - ( c147 * c130)  / c133 - ( ( c47 * 2. * ( c46 * c69 + c20 * c145)  + c131 * c146)  / c133 - ( c237 * c132)  / c230) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c36 * c181 + c12 * ( ( 0.0042 * 2. * ( c63 * c136 + c39 * c170 + c136 * c63 + c14 * c238) )  / c20 - c239 / c48 - ( ( c41 * c178 + c239)  / c48 - ( c147 * c139)  / c133)  - ( ( c145 * c65 + c16 * ( ( c67 * c142 + c43 * c176 + c142 * c67 + c18 * ( c238 / c42 - c240 / c123 - ( ( c39 * c241 + c240)  / c123 - ( c235 * c141)  / c225) ) )  / c12 - ( c36 * c177)  / c38)  + c65 * c145 + c46 * c172)  / c48 - c242 / c133 - ( ( c47 * c243 + c242)  / c133 - ( c237 * c148)  / c230) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - c1 * ( ( 0.0042 * 2. * ( 2. * c52 * c154 + c154 * c52 + c4 * c245) )  / c10 - c246 / c34 - ( c247 / c34 - ( c108 * c157)  / c94)  - ( ( c162 * c54 + c6 * ( c248 + c249 + c159 * c56 + c8 * ( c245 / c28 - c250 / c84 - ( ( c52 * c210 + c250)  / c84 - ( c204 * c158)  / c194) )  + c249 + c248 + c160 * c55 + c7 * 0.0252 * c244)  / c1 + c247)  / c34 - c251 / c94 - ( ( c59 * c212 + c251)  / c94 - ( c206 * c164)  / c199) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - c12 * ( ( 0.0042 * 2. * ( 2. * c63 * c170 + c170 * c63 + c14 * c253) )  / c20 - c254 / c48 - ( c255 / c48 - ( c147 * c173)  / c133)  - ( ( c178 * c65 + c16 * ( c256 + c257 + c175 * c67 + c18 * ( c253 / c42 - c258 / c123 - ( ( c63 * c241 + c258)  / c123 - ( c235 * c174)  / c225) )  + c257 + c256 + c176 * c66 + c17 * 0.0252 * c252)  / c12 + c255)  / c48 - c259 / c133 - ( ( c70 * c243 + c259)  / c133 - ( c237 * c180)  / c230) ) )  : 0.);


            return result;
        }
    }
}

