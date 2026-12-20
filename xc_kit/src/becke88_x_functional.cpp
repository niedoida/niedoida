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
            const double c2 = std::pow(rhob, c1);
            const double c3 = ( 3. * std::pow(3. / ( 4. * Pi) , 1. / 3.))  / 2.;
            const double c4 = std::sqrt(gammabb);
            const double c5 = rhob + 1e-16;
            const double c6 = std::pow(c5, c1);
            const double c7 = c4 / c6;
            const double c8 = std::pow(c7, 2);
            const double c9 = 0.0042 * c8;
            const double c10 = std::asinh(c7);
            const double c11 = 0.0252 * c4;
            const double c12 = c10 * c11;
            const double c13 = c12 / c6 + 1.;
            const double c14 = c3 + c9 / c13;
            const double c15 = std::pow(rhoa, c1);
            const double c16 = std::sqrt(gammaaa);
            const double c17 = rhoa + 1e-16;
            const double c18 = std::pow(c17, c1);
            const double c19 = c16 / c18;
            const double c20 = std::pow(c19, 2);
            const double c21 = 0.0042 * c20;
            const double c22 = std::asinh(c19);
            const double c23 = 0.0252 * c16;
            const double c24 = c22 * c23;
            const double c25 = c24 / c18 + 1.;
            const double c26 = c3 + c21 / c25;
            result.e =  - ( c2 * c14 + c15 * c26) ;


            if (n < 1)
                return result;

            // First derivatives

            const double c27 = c1 - 1;
            const double c28 = c1 * std::pow(rhoa, c27);
            const double c29 = c1 * std::pow(c17, c27);
            const double c30 =  - c29 * c16;
            const double c31 = std::pow(c18, 2);
            const double c32 = c30 / c31;
            const double c33 = 2 * c19 * c32;
            const double c34 = 0.0042 * c33;
            const double c35 = std::sqrt(c20 + 1);
            const double c36 = c32 / c35;
            const double c37 = c23 * c36;
            const double c38 = c29 * c24;
            const double c39 = c37 / c18 - c38 / c31;
            const double c40 = c39 * c21;
            const double c41 = std::pow(c25, 2);
            const double c42 = c34 / c25 - c40 / c41;
            const double c43 = c1 * std::pow(rhob, c27);
            const double c44 = c1 * std::pow(c5, c27);
            const double c45 =  - c44 * c4;
            const double c46 = std::pow(c6, 2);
            const double c47 = c45 / c46;
            const double c48 = 2 * c7 * c47;
            const double c49 = 0.0042 * c48;
            const double c50 = std::sqrt(c8 + 1);
            const double c51 = c47 / c50;
            const double c52 = c11 * c51;
            const double c53 = c44 * c12;
            const double c54 = c52 / c6 - c53 / c46;
            const double c55 = c54 * c9;
            const double c56 = std::pow(c13, 2);
            const double c57 = c49 / c13 - c55 / c56;
            const double c58 = 2 * c16;
            const double c59 = 1 / c58;
            const double c60 = c59 / c18;
            const double c61 = 2 * c19 * c60;
            const double c62 = 0.0042 * c61;
            const double c63 = c60 / c35;
            const double c64 = 0.0252 * c59;
            const double c65 = c23 * c63 + c22 * c64;
            const double c66 = c65 / c18;
            const double c67 = c66 * c21;
            const double c68 = c62 / c25 - c67 / c41;
            const double c69 = 2 * c4;
            const double c70 = 1 / c69;
            const double c71 = c70 / c6;
            const double c72 = 2 * c7 * c71;
            const double c73 = 0.0042 * c72;
            const double c74 = c71 / c50;
            const double c75 = 0.0252 * c70;
            const double c76 = c11 * c74 + c10 * c75;
            const double c77 = c76 / c6;
            const double c78 = c77 * c9;
            const double c79 = c73 / c13 - c78 / c56;
            if (rhoa >= eps)
                result.de_dra =  - ( c26 * c28 + c15 * c42) ;
            if (rhob >= eps)
                result.de_drb =  - ( c14 * c43 + c2 * c57) ;
            if (gammaaa >= eps_gamma)
                result.de_dgaa =  - c15 * c68;
            if (gammabb >= eps_gamma)
                result.de_dgbb =  - c2 * c79;


            if (n < 2)
                return result;

            // Second derivatives

            const double c80 = c27 - 1;
            const double c81 = c1 * c27 * std::pow(rhoa, c80);
            const double c82 = c1 * c27 * std::pow(c17, c80);
            const double c83 =  - c16 * c82;
            const double c84 = 2 * c18 * c29;
            const double c85 = c84 * c30;
            const double c86 = std::pow(c31, 2);
            const double c87 = c83 / c31 - c85 / c86;
            const double c88 = 2 * ( std::pow(c32, 2) + c19 * c87) ;
            const double c89 = 0.0042 * c88;
            const double c90 = c39 * c34;
            const double c91 = 2 * c35;
            const double c92 = c33 / c91;
            const double c93 = c92 * c32;
            const double c94 = std::pow(c35, 2);
            const double c95 = c87 / c35 - c93 / c94;
            const double c96 = c23 * c95;
            const double c97 = c29 * c37;
            const double c98 = c24 * c82 + c97;
            const double c99 = c84 * c38;
            const double c100 = c96 / c18 - c97 / c31 - ( c98 / c31 - c99 / c86) ;
            const double c101 = c21 * c100 + c90;
            const double c102 = 2 * c25 * c39;
            const double c103 = c102 * c40;
            const double c104 = std::pow(c41, 2);
            const double c105 = c89 / c25 - c90 / c41 - ( c101 / c41 - c103 / c104) ;
            const double c106 =  - c29 * c59;
            const double c107 = c106 / c31;
            const double c108 = 2 * ( c32 * c60 + c19 * c107) ;
            const double c109 = 0.0042 * c108;
            const double c110 = c66 * c34;
            const double c111 = c61 / c91;
            const double c112 = c111 * c32;
            const double c113 = c107 / c35 - c112 / c94;
            const double c114 = c36 * c64 + c23 * c113;
            const double c115 = c29 * c65;
            const double c116 = c114 / c18 - c115 / c31;
            const double c117 = c21 * c116 + c39 * c62;
            const double c118 = 2 * c25 * c66;
            const double c119 = c118 * c40;
            const double c120 = c109 / c25 - c110 / c41 - ( c117 / c41 - c119 / c104) ;
            const double c121 = c1 * c27 * std::pow(rhob, c80);
            const double c122 = c1 * c27 * std::pow(c5, c80);
            const double c123 =  - c4 * c122;
            const double c124 = 2 * c6 * c44;
            const double c125 = c124 * c45;
            const double c126 = std::pow(c46, 2);
            const double c127 = c123 / c46 - c125 / c126;
            const double c128 = 2 * ( std::pow(c47, 2) + c7 * c127) ;
            const double c129 = 0.0042 * c128;
            const double c130 = c54 * c49;
            const double c131 = 2 * c50;
            const double c132 = c48 / c131;
            const double c133 = c132 * c47;
            const double c134 = std::pow(c50, 2);
            const double c135 = c127 / c50 - c133 / c134;
            const double c136 = c11 * c135;
            const double c137 = c44 * c52;
            const double c138 = c12 * c122 + c137;
            const double c139 = c124 * c53;
            const double c140 = c136 / c6 - c137 / c46 - ( c138 / c46 - c139 / c126) ;
            const double c141 = c9 * c140 + c130;
            const double c142 = 2 * c13 * c54;
            const double c143 = c142 * c55;
            const double c144 = std::pow(c56, 2);
            const double c145 = c129 / c13 - c130 / c56 - ( c141 / c56 - c143 / c144) ;
            const double c146 =  - c44 * c70;
            const double c147 = c146 / c46;
            const double c148 = 2 * ( c47 * c71 + c7 * c147) ;
            const double c149 = 0.0042 * c148;
            const double c150 = c77 * c49;
            const double c151 = c72 / c131;
            const double c152 = c151 * c47;
            const double c153 = c147 / c50 - c152 / c134;
            const double c154 = c51 * c75 + c11 * c153;
            const double c155 = c44 * c76;
            const double c156 = c154 / c6 - c155 / c46;
            const double c157 = c9 * c156 + c54 * c73;
            const double c158 = 2 * c13 * c77;
            const double c159 = c158 * c55;
            const double c160 = c149 / c13 - c150 / c56 - ( c157 / c56 - c159 / c144) ;
            const double c161 = 2 * c59;
            const double c162 =  - c161;
            const double c163 = std::pow(c58, 2);
            const double c164 = c162 / c163;
            const double c165 = c164 / c18;
            const double c166 = 2 * ( std::pow(c60, 2) + c19 * c165) ;
            const double c167 = 0.0042 * c166;
            const double c168 = c66 * c62;
            const double c169 = c111 * c60;
            const double c170 = c165 / c35 - c169 / c94;
            const double c171 = 0.0252 * c164;
            const double c172 = c63 * c64 + c23 * c170 + c64 * c63 + c22 * c171;
            const double c173 = c172 / c18;
            const double c174 = c21 * c173 + c168;
            const double c175 = c118 * c67;
            const double c176 = c167 / c25 - c168 / c41 - ( c174 / c41 - c175 / c104) ;
            const double c177 = 2 * c70;
            const double c178 =  - c177;
            const double c179 = std::pow(c69, 2);
            const double c180 = c178 / c179;
            const double c181 = c180 / c6;
            const double c182 = 2 * ( std::pow(c71, 2) + c7 * c181) ;
            const double c183 = 0.0042 * c182;
            const double c184 = c77 * c73;
            const double c185 = c151 * c71;
            const double c186 = c181 / c50 - c185 / c134;
            const double c187 = 0.0252 * c180;
            const double c188 = c74 * c75 + c11 * c186 + c75 * c74 + c10 * c187;
            const double c189 = c188 / c6;
            const double c190 = c9 * c189 + c184;
            const double c191 = c158 * c78;
            const double c192 = c183 / c13 - c184 / c56 - ( c190 / c56 - c191 / c144) ;
            if (rhoa >= eps)
                result.d2e_drara =  - ( c28 * c42 + c26 * c81 + c42 * c28 + c15 * c105) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa =  - ( c28 * c68 + c15 * c120) ;
            if (rhob >= eps)
                result.d2e_drbrb =  - ( c43 * c57 + c14 * c121 + c57 * c43 + c2 * c145) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb =  - ( c43 * c79 + c2 * c160) ;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa =  - c15 * c176;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb =  - c2 * c192;


            if (n < 3)
                return result;

            // Third derivatives

            const double c193 = c42 * c81;
            const double c194 = c28 * c105;
            const double c195 = c80 - 1;
            const double c196 = c1 * c27 * c80 * std::pow(c17, c195);
            const double c197 = c84 * c83;
            const double c198 = 2 * ( std::pow(c29, 2) + c18 * c82) ;
            const double c199 = 2 * c31 * c84;
            const double c200 = std::pow(c86, 2);
            const double c201 = (  - c16 * c196)  / c31 - c197 / c86 - ( ( c30 * c198 + c197)  / c86 - ( c199 * c85)  / c200) ;
            const double c202 = c39 * c89;
            const double c203 = c34 * c100 + c202;
            const double c204 = c92 * c87;
            const double c205 = std::pow(c91, 2);
            const double c206 = std::pow(c94, 2);
            const double c207 = c29 * c96;
            const double c208 = c37 * c82 + c207;
            const double c209 = c84 * c98;
            const double c210 = c102 * c101;
            const double c211 = std::pow(c104, 2);
            const double c212 = c28 * c120;
            const double c213 = (  - c82 * c59)  / c31 - ( c84 * c106)  / c86;
            const double c214 = c34 * c116 + c39 * c109;
            const double c215 = 2 * c111;
            const double c216 = 2 * c35 * c111;
            const double c217 = c29 * c114;
            const double c218 = 2 * c41 * c118;
            const double c219 = (  - c29 * c164)  / c31;
            const double c220 = c66 * c109;
            const double c221 = c111 * c107;
            const double c222 = c166 / c91 - ( c215 * c61)  / c205;
            const double c223 = c118 * c117;
            const double c224 = 2 * ( std::pow(c66, 2) + c25 * c173) ;
            const double c225 = c57 * c121;
            const double c226 = c43 * c145;
            const double c227 = c1 * c27 * c80 * std::pow(c5, c195);
            const double c228 = c124 * c123;
            const double c229 = 2 * ( std::pow(c44, 2) + c6 * c122) ;
            const double c230 = 2 * c46 * c124;
            const double c231 = std::pow(c126, 2);
            const double c232 = (  - c4 * c227)  / c46 - c228 / c126 - ( ( c45 * c229 + c228)  / c126 - ( c230 * c125)  / c231) ;
            const double c233 = c54 * c129;
            const double c234 = c49 * c140 + c233;
            const double c235 = c132 * c127;
            const double c236 = std::pow(c131, 2);
            const double c237 = std::pow(c134, 2);
            const double c238 = c44 * c136;
            const double c239 = c52 * c122 + c238;
            const double c240 = c124 * c138;
            const double c241 = c142 * c141;
            const double c242 = std::pow(c144, 2);
            const double c243 = c43 * c160;
            const double c244 = (  - c122 * c70)  / c46 - ( c124 * c146)  / c126;
            const double c245 = c49 * c156 + c54 * c149;
            const double c246 = 2 * c151;
            const double c247 = 2 * c50 * c151;
            const double c248 = c44 * c154;
            const double c249 = 2 * c56 * c158;
            const double c250 = (  - c44 * c180)  / c46;
            const double c251 = c77 * c149;
            const double c252 = c151 * c147;
            const double c253 = c182 / c131 - ( c246 * c72)  / c236;
            const double c254 = c158 * c157;
            const double c255 = 2 * ( std::pow(c77, 2) + c13 * c189) ;
            const double c256 = (  - 2 * c164)  / c163 - ( 2 * c58 * c161 * c162)  / std::pow(c163, 2);
            const double c257 = c256 / c18;
            const double c258 = c66 * c167;
            const double c259 = c62 * c173 + c258;
            const double c260 = c64 * c170;
            const double c261 = c63 * c171;
            const double c262 = c111 * c165;
            const double c263 = c118 * c174;
            const double c264 = (  - 2 * c180)  / c179 - ( 2 * c69 * c177 * c178)  / std::pow(c179, 2);
            const double c265 = c264 / c6;
            const double c266 = c77 * c183;
            const double c267 = c73 * c189 + c266;
            const double c268 = c75 * c186;
            const double c269 = c74 * c187;
            const double c270 = c151 * c181;
            const double c271 = c158 * c190;
            if (rhoa >= eps)
                result.d3e_drarara =  - ( c193 + c194 + c81 * c42 + c26 * c1 * c27 * c80 * std::pow(rhoa, c195) + c194 + c193 + c105 * c28 + c15 * ( ( 0.0042 * 2 * ( 2 * c32 * c87 + c87 * c32 + c19 * c201) )  / c25 - c202 / c41 - ( c203 / c41 - ( c102 * c90)  / c104)  - ( ( c100 * c34 + c21 * ( ( c23 * ( c201 / c35 - c204 / c94 - ( ( c32 * ( c88 / c91 - ( 2 * c92 * c33)  / c205)  + c204)  / c94 - ( 2 * c35 * c92 * c93)  / c206) ) )  / c18 - c207 / c31 - ( c208 / c31 - ( c84 * c97)  / c86)  - ( ( c82 * c37 + c24 * c196 + c208)  / c31 - c209 / c86 - ( ( c38 * c198 + c209)  / c86 - ( c199 * c99)  / c200) ) )  + c203)  / c41 - c210 / c104 - ( ( c40 * 2 * ( std::pow(c39, 2) + c25 * c100)  + c210)  / c104 - ( 2 * c41 * c102 * c103)  / c211) ) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa =  - ( c212 + c81 * c68 + c212 + c15 * ( ( 0.0042 * 2 * ( 2 * c32 * c107 + c87 * c60 + c19 * c213) )  / c25 - ( c66 * c89)  / c41 - ( c214 / c41 - ( c118 * c90)  / c104)  - ( ( c100 * c62 + c21 * ( ( c95 * c64 + c23 * ( c213 / c35 - ( c111 * c87)  / c94 - ( ( c32 * ( c108 / c91 - ( c215 * c33)  / c205)  + c92 * c107)  / c94 - ( c216 * c93)  / c206) ) )  / c18 - c217 / c31 - ( ( c82 * c65 + c217)  / c31 - ( c84 * c115)  / c86) )  + c214)  / c41 - ( c118 * c101)  / c104 - ( ( c40 * 2 * ( c39 * c66 + c25 * c116)  + c102 * c117)  / c104 - ( c218 * c103)  / c211) ) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa =  - ( c28 * c176 + c15 * ( ( 0.0042 * 2 * ( c60 * c107 + c32 * c165 + c107 * c60 + c19 * c219) )  / c25 - c220 / c41 - ( ( c34 * c173 + c220)  / c41 - ( c118 * c110)  / c104)  - ( ( c116 * c62 + c21 * ( ( c64 * c113 + c36 * c171 + c113 * c64 + c23 * ( c219 / c35 - c221 / c94 - ( ( c32 * c222 + c221)  / c94 - ( c216 * c112)  / c206) ) )  / c18 - ( c29 * c172)  / c31)  + c62 * c116 + c39 * c167)  / c41 - c223 / c104 - ( ( c40 * c224 + c223)  / c104 - ( c218 * c119)  / c211) ) ) ) ;
            if (rhob >= eps)
                result.d3e_drbrbrb =  - ( c225 + c226 + c121 * c57 + c14 * c1 * c27 * c80 * std::pow(rhob, c195) + c226 + c225 + c145 * c43 + c2 * ( ( 0.0042 * 2 * ( 2 * c47 * c127 + c127 * c47 + c7 * c232) )  / c13 - c233 / c56 - ( c234 / c56 - ( c142 * c130)  / c144)  - ( ( c140 * c49 + c9 * ( ( c11 * ( c232 / c50 - c235 / c134 - ( ( c47 * ( c128 / c131 - ( 2 * c132 * c48)  / c236)  + c235)  / c134 - ( 2 * c50 * c132 * c133)  / c237) ) )  / c6 - c238 / c46 - ( c239 / c46 - ( c124 * c137)  / c126)  - ( ( c122 * c52 + c12 * c227 + c239)  / c46 - c240 / c126 - ( ( c53 * c229 + c240)  / c126 - ( c230 * c139)  / c231) ) )  + c234)  / c56 - c241 / c144 - ( ( c55 * 2 * ( std::pow(c54, 2) + c13 * c140)  + c241)  / c144 - ( 2 * c56 * c142 * c143)  / c242) ) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb =  - ( c243 + c121 * c79 + c243 + c2 * ( ( 0.0042 * 2 * ( 2 * c47 * c147 + c127 * c71 + c7 * c244) )  / c13 - ( c77 * c129)  / c56 - ( c245 / c56 - ( c158 * c130)  / c144)  - ( ( c140 * c73 + c9 * ( ( c135 * c75 + c11 * ( c244 / c50 - ( c151 * c127)  / c134 - ( ( c47 * ( c148 / c131 - ( c246 * c48)  / c236)  + c132 * c147)  / c134 - ( c247 * c133)  / c237) ) )  / c6 - c248 / c46 - ( ( c122 * c76 + c248)  / c46 - ( c124 * c155)  / c126) )  + c245)  / c56 - ( c158 * c141)  / c144 - ( ( c55 * 2 * ( c54 * c77 + c13 * c156)  + c142 * c157)  / c144 - ( c249 * c143)  / c242) ) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb =  - ( c43 * c192 + c2 * ( ( 0.0042 * 2 * ( c71 * c147 + c47 * c181 + c147 * c71 + c7 * c250) )  / c13 - c251 / c56 - ( ( c49 * c189 + c251)  / c56 - ( c158 * c150)  / c144)  - ( ( c156 * c73 + c9 * ( ( c75 * c153 + c51 * c187 + c153 * c75 + c11 * ( c250 / c50 - c252 / c134 - ( ( c47 * c253 + c252)  / c134 - ( c247 * c152)  / c237) ) )  / c6 - ( c44 * c188)  / c46)  + c73 * c156 + c54 * c183)  / c56 - c254 / c144 - ( ( c55 * c255 + c254)  / c144 - ( c249 * c159)  / c242) ) ) ) ;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa =  - c15 * ( ( 0.0042 * 2 * ( 2 * c60 * c165 + c165 * c60 + c19 * c257) )  / c25 - c258 / c41 - ( c259 / c41 - ( c118 * c168)  / c104)  - ( ( c173 * c62 + c21 * ( c260 + c261 + c170 * c64 + c23 * ( c257 / c35 - c262 / c94 - ( ( c60 * c222 + c262)  / c94 - ( c216 * c169)  / c206) )  + c261 + c260 + c171 * c63 + c22 * 0.0252 * c256)  / c18 + c259)  / c41 - c263 / c104 - ( ( c67 * c224 + c263)  / c104 - ( c218 * c175)  / c211) ) ) ;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb =  - c2 * ( ( 0.0042 * 2 * ( 2 * c71 * c181 + c181 * c71 + c7 * c265) )  / c13 - c266 / c56 - ( c267 / c56 - ( c158 * c184)  / c144)  - ( ( c189 * c73 + c9 * ( c268 + c269 + c186 * c75 + c11 * ( c265 / c50 - c270 / c134 - ( ( c71 * c253 + c270)  / c134 - ( c247 * c185)  / c237) )  + c269 + c268 + c187 * c74 + c10 * 0.0252 * c264)  / c6 + c267)  / c56 - c271 / c144 - ( ( c78 * c255 + c271)  / c144 - ( c249 * c191)  / c242) ) ) ;


            return result;
        }
    }
}

