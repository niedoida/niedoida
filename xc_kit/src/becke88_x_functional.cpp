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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = ( 3. * std::pow(3. / ( 4. * Pi) , 1. / 3.))  / 2.;
            const double c4 = std::sqrt(gammaaa);
            const double c5 = c4 / c2;
            const double c6 = std::pow(c5, 2);
            const double c7 = 0.0042 * c6;
            const double c8 = std::asinh(c5);
            const double c9 = 0.0252 * c4;
            const double c10 = c8 * c9;
            const double c11 = c10 / c2 + 1.;
            const double c12 = c3 + c7 / c11;
            const double c13 = std::pow(rhob, c1);
            const double c14 = std::sqrt(gammabb);
            const double c15 = c14 / c13;
            const double c16 = std::pow(c15, 2);
            const double c17 = 0.0042 * c16;
            const double c18 = std::asinh(c15);
            const double c19 = 0.0252 * c14;
            const double c20 = c18 * c19;
            const double c21 = c20 / c13 + 1.;
            const double c22 = c3 + c17 / c21;
            result.e = (rhoa >= eps ?  - c2 * c12 : 0.) + (rhob >= eps ?  - c13 * c22 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c23 = c1 - 1;
            const double c24 = c1 * std::pow(rhoa, c23);
            const double c25 =  - c24 * c4;
            const double c26 = std::pow(c2, 2);
            const double c27 = c25 / c26;
            const double c28 = 2 * c5 * c27;
            const double c29 = 0.0042 * c28;
            const double c30 = std::sqrt(c6 + 1);
            const double c31 = c27 / c30;
            const double c32 = c9 * c31;
            const double c33 = c24 * c10;
            const double c34 = c32 / c2 - c33 / c26;
            const double c35 = c34 * c7;
            const double c36 = std::pow(c11, 2);
            const double c37 = c29 / c11 - c35 / c36;
            const double c38 = c1 * std::pow(rhob, c23);
            const double c39 =  - c38 * c14;
            const double c40 = std::pow(c13, 2);
            const double c41 = c39 / c40;
            const double c42 = 2 * c15 * c41;
            const double c43 = 0.0042 * c42;
            const double c44 = std::sqrt(c16 + 1);
            const double c45 = c41 / c44;
            const double c46 = c19 * c45;
            const double c47 = c38 * c20;
            const double c48 = c46 / c13 - c47 / c40;
            const double c49 = c48 * c17;
            const double c50 = std::pow(c21, 2);
            const double c51 = c43 / c21 - c49 / c50;
            const double c52 = 2 * c4;
            const double c53 = 1 / c52;
            const double c54 = c53 / c2;
            const double c55 = 2 * c5 * c54;
            const double c56 = 0.0042 * c55;
            const double c57 = c54 / c30;
            const double c58 = 0.0252 * c53;
            const double c59 = c9 * c57 + c8 * c58;
            const double c60 = c59 / c2;
            const double c61 = c60 * c7;
            const double c62 = c56 / c11 - c61 / c36;
            const double c63 = 2 * c14;
            const double c64 = 1 / c63;
            const double c65 = c64 / c13;
            const double c66 = 2 * c15 * c65;
            const double c67 = 0.0042 * c66;
            const double c68 = c65 / c44;
            const double c69 = 0.0252 * c64;
            const double c70 = c19 * c68 + c18 * c69;
            const double c71 = c70 / c13;
            const double c72 = c71 * c17;
            const double c73 = c67 / c21 - c72 / c50;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c12 * c24 + c2 * c37)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c22 * c38 + c13 * c51)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - c2 * c62 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - c13 * c73 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c74 = c23 - 1;
            const double c75 = c1 * c23 * std::pow(rhoa, c74);
            const double c76 =  - c4 * c75;
            const double c77 = 2 * c2 * c24;
            const double c78 = c77 * c25;
            const double c79 = std::pow(c26, 2);
            const double c80 = c76 / c26 - c78 / c79;
            const double c81 = 2 * ( std::pow(c27, 2) + c5 * c80) ;
            const double c82 = 0.0042 * c81;
            const double c83 = c34 * c29;
            const double c84 = 2 * c30;
            const double c85 = c28 / c84;
            const double c86 = c85 * c27;
            const double c87 = std::pow(c30, 2);
            const double c88 = c80 / c30 - c86 / c87;
            const double c89 = c9 * c88;
            const double c90 = c24 * c32;
            const double c91 = c10 * c75 + c90;
            const double c92 = c77 * c33;
            const double c93 = c89 / c2 - c90 / c26 - ( c91 / c26 - c92 / c79) ;
            const double c94 = c7 * c93 + c83;
            const double c95 = 2 * c11 * c34;
            const double c96 = c95 * c35;
            const double c97 = std::pow(c36, 2);
            const double c98 = c82 / c11 - c83 / c36 - ( c94 / c36 - c96 / c97) ;
            const double c99 =  - c24 * c53;
            const double c100 = c99 / c26;
            const double c101 = 2 * ( c27 * c54 + c5 * c100) ;
            const double c102 = 0.0042 * c101;
            const double c103 = c60 * c29;
            const double c104 = c55 / c84;
            const double c105 = c104 * c27;
            const double c106 = c100 / c30 - c105 / c87;
            const double c107 = c31 * c58 + c9 * c106;
            const double c108 = c24 * c59;
            const double c109 = c107 / c2 - c108 / c26;
            const double c110 = c7 * c109 + c34 * c56;
            const double c111 = 2 * c11 * c60;
            const double c112 = c111 * c35;
            const double c113 = c102 / c11 - c103 / c36 - ( c110 / c36 - c112 / c97) ;
            const double c114 = c1 * c23 * std::pow(rhob, c74);
            const double c115 =  - c14 * c114;
            const double c116 = 2 * c13 * c38;
            const double c117 = c116 * c39;
            const double c118 = std::pow(c40, 2);
            const double c119 = c115 / c40 - c117 / c118;
            const double c120 = 2 * ( std::pow(c41, 2) + c15 * c119) ;
            const double c121 = 0.0042 * c120;
            const double c122 = c48 * c43;
            const double c123 = 2 * c44;
            const double c124 = c42 / c123;
            const double c125 = c124 * c41;
            const double c126 = std::pow(c44, 2);
            const double c127 = c119 / c44 - c125 / c126;
            const double c128 = c19 * c127;
            const double c129 = c38 * c46;
            const double c130 = c20 * c114 + c129;
            const double c131 = c116 * c47;
            const double c132 = c128 / c13 - c129 / c40 - ( c130 / c40 - c131 / c118) ;
            const double c133 = c17 * c132 + c122;
            const double c134 = 2 * c21 * c48;
            const double c135 = c134 * c49;
            const double c136 = std::pow(c50, 2);
            const double c137 = c121 / c21 - c122 / c50 - ( c133 / c50 - c135 / c136) ;
            const double c138 =  - c38 * c64;
            const double c139 = c138 / c40;
            const double c140 = 2 * ( c41 * c65 + c15 * c139) ;
            const double c141 = 0.0042 * c140;
            const double c142 = c71 * c43;
            const double c143 = c66 / c123;
            const double c144 = c143 * c41;
            const double c145 = c139 / c44 - c144 / c126;
            const double c146 = c45 * c69 + c19 * c145;
            const double c147 = c38 * c70;
            const double c148 = c146 / c13 - c147 / c40;
            const double c149 = c17 * c148 + c48 * c67;
            const double c150 = 2 * c21 * c71;
            const double c151 = c150 * c49;
            const double c152 = c141 / c21 - c142 / c50 - ( c149 / c50 - c151 / c136) ;
            const double c153 = 2 * c53;
            const double c154 =  - c153;
            const double c155 = std::pow(c52, 2);
            const double c156 = c154 / c155;
            const double c157 = c156 / c2;
            const double c158 = 2 * ( std::pow(c54, 2) + c5 * c157) ;
            const double c159 = 0.0042 * c158;
            const double c160 = c60 * c56;
            const double c161 = c104 * c54;
            const double c162 = c157 / c30 - c161 / c87;
            const double c163 = 0.0252 * c156;
            const double c164 = c57 * c58 + c9 * c162 + c58 * c57 + c8 * c163;
            const double c165 = c164 / c2;
            const double c166 = c7 * c165 + c160;
            const double c167 = c111 * c61;
            const double c168 = c159 / c11 - c160 / c36 - ( c166 / c36 - c167 / c97) ;
            const double c169 = 2 * c64;
            const double c170 =  - c169;
            const double c171 = std::pow(c63, 2);
            const double c172 = c170 / c171;
            const double c173 = c172 / c13;
            const double c174 = 2 * ( std::pow(c65, 2) + c15 * c173) ;
            const double c175 = 0.0042 * c174;
            const double c176 = c71 * c67;
            const double c177 = c143 * c65;
            const double c178 = c173 / c44 - c177 / c126;
            const double c179 = 0.0252 * c172;
            const double c180 = c68 * c69 + c19 * c178 + c69 * c68 + c18 * c179;
            const double c181 = c180 / c13;
            const double c182 = c17 * c181 + c176;
            const double c183 = c150 * c72;
            const double c184 = c175 / c21 - c176 / c50 - ( c182 / c50 - c183 / c136) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c24 * c37 + c12 * c75 + c37 * c24 + c2 * c98)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c24 * c62 + c2 * c113)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c38 * c51 + c22 * c114 + c51 * c38 + c13 * c137)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c38 * c73 + c13 * c152)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - c2 * c168 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - c13 * c184 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c185 = c37 * c75;
            const double c186 = c24 * c98;
            const double c187 = c74 - 1;
            const double c188 = c1 * c23 * c74 * std::pow(rhoa, c187);
            const double c189 = c77 * c76;
            const double c190 = 2 * ( std::pow(c24, 2) + c2 * c75) ;
            const double c191 = 2 * c26 * c77;
            const double c192 = std::pow(c79, 2);
            const double c193 = (  - c4 * c188)  / c26 - c189 / c79 - ( ( c25 * c190 + c189)  / c79 - ( c191 * c78)  / c192) ;
            const double c194 = c34 * c82;
            const double c195 = c29 * c93 + c194;
            const double c196 = c85 * c80;
            const double c197 = std::pow(c84, 2);
            const double c198 = std::pow(c87, 2);
            const double c199 = c24 * c89;
            const double c200 = c32 * c75 + c199;
            const double c201 = c77 * c91;
            const double c202 = c95 * c94;
            const double c203 = std::pow(c97, 2);
            const double c204 = c24 * c113;
            const double c205 = (  - c75 * c53)  / c26 - ( c77 * c99)  / c79;
            const double c206 = c29 * c109 + c34 * c102;
            const double c207 = 2 * c104;
            const double c208 = 2 * c30 * c104;
            const double c209 = c24 * c107;
            const double c210 = 2 * c36 * c111;
            const double c211 = (  - c24 * c156)  / c26;
            const double c212 = c60 * c102;
            const double c213 = c104 * c100;
            const double c214 = c158 / c84 - ( c207 * c55)  / c197;
            const double c215 = c111 * c110;
            const double c216 = 2 * ( std::pow(c60, 2) + c11 * c165) ;
            const double c217 = c51 * c114;
            const double c218 = c38 * c137;
            const double c219 = c1 * c23 * c74 * std::pow(rhob, c187);
            const double c220 = c116 * c115;
            const double c221 = 2 * ( std::pow(c38, 2) + c13 * c114) ;
            const double c222 = 2 * c40 * c116;
            const double c223 = std::pow(c118, 2);
            const double c224 = (  - c14 * c219)  / c40 - c220 / c118 - ( ( c39 * c221 + c220)  / c118 - ( c222 * c117)  / c223) ;
            const double c225 = c48 * c121;
            const double c226 = c43 * c132 + c225;
            const double c227 = c124 * c119;
            const double c228 = std::pow(c123, 2);
            const double c229 = std::pow(c126, 2);
            const double c230 = c38 * c128;
            const double c231 = c46 * c114 + c230;
            const double c232 = c116 * c130;
            const double c233 = c134 * c133;
            const double c234 = std::pow(c136, 2);
            const double c235 = c38 * c152;
            const double c236 = (  - c114 * c64)  / c40 - ( c116 * c138)  / c118;
            const double c237 = c43 * c148 + c48 * c141;
            const double c238 = 2 * c143;
            const double c239 = 2 * c44 * c143;
            const double c240 = c38 * c146;
            const double c241 = 2 * c50 * c150;
            const double c242 = (  - c38 * c172)  / c40;
            const double c243 = c71 * c141;
            const double c244 = c143 * c139;
            const double c245 = c174 / c123 - ( c238 * c66)  / c228;
            const double c246 = c150 * c149;
            const double c247 = 2 * ( std::pow(c71, 2) + c21 * c181) ;
            const double c248 = (  - 2 * c156)  / c155 - ( 2 * c52 * c153 * c154)  / std::pow(c155, 2);
            const double c249 = c248 / c2;
            const double c250 = c60 * c159;
            const double c251 = c56 * c165 + c250;
            const double c252 = c58 * c162;
            const double c253 = c57 * c163;
            const double c254 = c104 * c157;
            const double c255 = c111 * c166;
            const double c256 = (  - 2 * c172)  / c171 - ( 2 * c63 * c169 * c170)  / std::pow(c171, 2);
            const double c257 = c256 / c13;
            const double c258 = c71 * c175;
            const double c259 = c67 * c181 + c258;
            const double c260 = c69 * c178;
            const double c261 = c68 * c179;
            const double c262 = c143 * c173;
            const double c263 = c150 * c182;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c185 + c186 + c75 * c37 + c12 * c188 + c186 + c185 + c98 * c24 + c2 * ( ( 0.0042 * 2 * ( 2 * c27 * c80 + c80 * c27 + c5 * c193) )  / c11 - c194 / c36 - ( c195 / c36 - ( c95 * c83)  / c97)  - ( ( c93 * c29 + c7 * ( ( c9 * ( c193 / c30 - c196 / c87 - ( ( c27 * ( c81 / c84 - ( 2 * c85 * c28)  / c197)  + c196)  / c87 - ( 2 * c30 * c85 * c86)  / c198) ) )  / c2 - c199 / c26 - ( c200 / c26 - ( c77 * c90)  / c79)  - ( ( c75 * c32 + c10 * c188 + c200)  / c26 - c201 / c79 - ( ( c33 * c190 + c201)  / c79 - ( c191 * c92)  / c192) ) )  + c195)  / c36 - c202 / c97 - ( ( c35 * 2 * ( std::pow(c34, 2) + c11 * c93)  + c202)  / c97 - ( 2 * c36 * c95 * c96)  / c203) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c204 + c75 * c62 + c204 + c2 * ( ( 0.0042 * 2 * ( 2 * c27 * c100 + c80 * c54 + c5 * c205) )  / c11 - ( c60 * c82)  / c36 - ( c206 / c36 - ( c111 * c83)  / c97)  - ( ( c93 * c56 + c7 * ( ( c88 * c58 + c9 * ( c205 / c30 - ( c104 * c80)  / c87 - ( ( c27 * ( c101 / c84 - ( c207 * c28)  / c197)  + c85 * c100)  / c87 - ( c208 * c86)  / c198) ) )  / c2 - c209 / c26 - ( ( c75 * c59 + c209)  / c26 - ( c77 * c108)  / c79) )  + c206)  / c36 - ( c111 * c94)  / c97 - ( ( c35 * 2 * ( c34 * c60 + c11 * c109)  + c95 * c110)  / c97 - ( c210 * c96)  / c203) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c24 * c168 + c2 * ( ( 0.0042 * 2 * ( c54 * c100 + c27 * c157 + c100 * c54 + c5 * c211) )  / c11 - c212 / c36 - ( ( c29 * c165 + c212)  / c36 - ( c111 * c103)  / c97)  - ( ( c109 * c56 + c7 * ( ( c58 * c106 + c31 * c163 + c106 * c58 + c9 * ( c211 / c30 - c213 / c87 - ( ( c27 * c214 + c213)  / c87 - ( c208 * c105)  / c198) ) )  / c2 - ( c24 * c164)  / c26)  + c56 * c109 + c34 * c159)  / c36 - c215 / c97 - ( ( c35 * c216 + c215)  / c97 - ( c210 * c112)  / c203) ) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c217 + c218 + c114 * c51 + c22 * c219 + c218 + c217 + c137 * c38 + c13 * ( ( 0.0042 * 2 * ( 2 * c41 * c119 + c119 * c41 + c15 * c224) )  / c21 - c225 / c50 - ( c226 / c50 - ( c134 * c122)  / c136)  - ( ( c132 * c43 + c17 * ( ( c19 * ( c224 / c44 - c227 / c126 - ( ( c41 * ( c120 / c123 - ( 2 * c124 * c42)  / c228)  + c227)  / c126 - ( 2 * c44 * c124 * c125)  / c229) ) )  / c13 - c230 / c40 - ( c231 / c40 - ( c116 * c129)  / c118)  - ( ( c114 * c46 + c20 * c219 + c231)  / c40 - c232 / c118 - ( ( c47 * c221 + c232)  / c118 - ( c222 * c131)  / c223) ) )  + c226)  / c50 - c233 / c136 - ( ( c49 * 2 * ( std::pow(c48, 2) + c21 * c132)  + c233)  / c136 - ( 2 * c50 * c134 * c135)  / c234) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c235 + c114 * c73 + c235 + c13 * ( ( 0.0042 * 2 * ( 2 * c41 * c139 + c119 * c65 + c15 * c236) )  / c21 - ( c71 * c121)  / c50 - ( c237 / c50 - ( c150 * c122)  / c136)  - ( ( c132 * c67 + c17 * ( ( c127 * c69 + c19 * ( c236 / c44 - ( c143 * c119)  / c126 - ( ( c41 * ( c140 / c123 - ( c238 * c42)  / c228)  + c124 * c139)  / c126 - ( c239 * c125)  / c229) ) )  / c13 - c240 / c40 - ( ( c114 * c70 + c240)  / c40 - ( c116 * c147)  / c118) )  + c237)  / c50 - ( c150 * c133)  / c136 - ( ( c49 * 2 * ( c48 * c71 + c21 * c148)  + c134 * c149)  / c136 - ( c241 * c135)  / c234) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c38 * c184 + c13 * ( ( 0.0042 * 2 * ( c65 * c139 + c41 * c173 + c139 * c65 + c15 * c242) )  / c21 - c243 / c50 - ( ( c43 * c181 + c243)  / c50 - ( c150 * c142)  / c136)  - ( ( c148 * c67 + c17 * ( ( c69 * c145 + c45 * c179 + c145 * c69 + c19 * ( c242 / c44 - c244 / c126 - ( ( c41 * c245 + c244)  / c126 - ( c239 * c144)  / c229) ) )  / c13 - ( c38 * c180)  / c40)  + c67 * c148 + c48 * c175)  / c50 - c246 / c136 - ( ( c49 * c247 + c246)  / c136 - ( c241 * c151)  / c234) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - c2 * ( ( 0.0042 * 2 * ( 2 * c54 * c157 + c157 * c54 + c5 * c249) )  / c11 - c250 / c36 - ( c251 / c36 - ( c111 * c160)  / c97)  - ( ( c165 * c56 + c7 * ( c252 + c253 + c162 * c58 + c9 * ( c249 / c30 - c254 / c87 - ( ( c54 * c214 + c254)  / c87 - ( c208 * c161)  / c198) )  + c253 + c252 + c163 * c57 + c8 * 0.0252 * c248)  / c2 + c251)  / c36 - c255 / c97 - ( ( c61 * c216 + c255)  / c97 - ( c210 * c167)  / c203) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - c13 * ( ( 0.0042 * 2 * ( 2 * c65 * c173 + c173 * c65 + c15 * c257) )  / c21 - c258 / c50 - ( c259 / c50 - ( c150 * c176)  / c136)  - ( ( c181 * c67 + c17 * ( c260 + c261 + c178 * c69 + c19 * ( c257 / c44 - c262 / c126 - ( ( c65 * c245 + c262)  / c126 - ( c239 * c177)  / c229) )  + c261 + c260 + c179 * c68 + c18 * 0.0252 * c256)  / c13 + c259)  / c50 - c263 / c136 - ( ( c72 * c247 + c263)  / c136 - ( c241 * c183)  / c234) ) )  : 0.);


            return result;
        }
    }
}

