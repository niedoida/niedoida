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
        XCFunctionalData wpbeh_x_functional(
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
            const double c3 = -8. / 3.;
            const double c4 = std::pow(rhoa, c3);
            const double c5 = 0.1645530784602055e-1 * gammaaa * c4;
            const double c6 = std::sqrt(c5);
            const double c7 = std::exp(c6 - 8.572844);
            const double c8 = c6 - std::log1p(c7);
            const double c9 = (c5 >= 1 ? (c5 >= 225 ? 0.73493654248336e2 : std::pow(c8, 2)) : c5);
            const double c10 = std::pow(c9, 2);
            const double c11 = 0.0410834 * c9 + 0.00979681;
            const double c12 = std::sqrt(c9 + eps_gamma);
            const double c13 = 0.187440 * c10 + 0.00120824 * c10 * c12 + 0.0347188 * std::pow(c9, 3) + 1;
            const double c14 = std::pow(c13, -1);
            const double c15 = c11 * c14;
            const double c16 = c10 * c15;
            const double c17 = c16 + 0.57786348;
            const double c18 = std::pow(c17, -1);
            const double c19 = 6.4753870612771709 * c9 * c15 + 0.4796583036270033;
            const double c20 = c9 * c19 + 1;
            const double c21 = 7. / 2.;
            const double c22 = std::pow(c17, c21);
            const double c23 = std::sqrt(c15);
            const double c24 = 1.4880583323442535 * c9 * c23;
            const double c25 = erfcx(c24);
            const double c26 = 1 - 1.0080249996899878 * c25;
            const double c27 = 8.1289152 * c17 - 1.48683344;
            const double c28 = -0.463292766 * c20 + c17 * c27;
            const double c29 = 21.2694462108661923 * c22 * c26 + c17 * c28;
            const double c30 = -0.386077305e-1 * c20 - ( c18 * c29)  / 15.;
            const double c31 = c18 * c30 - 0.18585418;
            const double c32 = 8. * ( 1.0161144 * wpbeh_moment(0, c16) + c18 * c31) ;
            const double c33 = std::pow(rhob, c1);
            const double c34 = std::pow(rhob, c3);
            const double c35 = 0.1645530784602055e-1 * gammabb * c34;
            const double c36 = std::sqrt(c35);
            const double c37 = std::exp(c36 - 8.572844);
            const double c38 = c36 - std::log1p(c37);
            const double c39 = (c35 >= 1 ? (c35 >= 225 ? 0.73493654248336e2 : std::pow(c38, 2)) : c35);
            const double c40 = std::pow(c39, 2);
            const double c41 = 0.0410834 * c39 + 0.00979681;
            const double c42 = std::sqrt(c39 + eps_gamma);
            const double c43 = 0.187440 * c40 + 0.00120824 * c40 * c42 + 0.0347188 * std::pow(c39, 3) + 1;
            const double c44 = std::pow(c43, -1);
            const double c45 = c41 * c44;
            const double c46 = c40 * c45;
            const double c47 = c46 + 0.57786348;
            const double c48 = std::pow(c47, -1);
            const double c49 = 6.4753870612771709 * c39 * c45 + 0.4796583036270033;
            const double c50 = c39 * c49 + 1;
            const double c51 = std::pow(c47, c21);
            const double c52 = std::sqrt(c45);
            const double c53 = 1.4880583323442535 * c39 * c52;
            const double c54 = erfcx(c53);
            const double c55 = 1 - 1.0080249996899878 * c54;
            const double c56 = 8.1289152 * c47 - 1.48683344;
            const double c57 = -0.463292766 * c50 + c47 * c56;
            const double c58 = 21.2694462108661923 * c51 * c55 + c47 * c57;
            const double c59 = -0.386077305e-1 * c50 - ( c48 * c58)  / 15.;
            const double c60 = c48 * c59 - 0.18585418;
            const double c61 = 8. * ( 1.0161144 * wpbeh_moment(0, c46) + c48 * c60) ;
            result.e = (rhoa >= eps ? ( 0.9305257363491 * c2 * c32)  / 9. : 0.) + (rhob >= eps ? ( 0.9305257363491 * c33 * c61)  / 9. : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c62 = c1 - 1;
            const double c63 = c1 * std::pow(rhoa, c62);
            const double c64 = wpbeh_moment(2, c16);
            const double c65 = c3 - 1;
            const double c66 = c3 * std::pow(rhoa, c65);
            const double c67 = 0.1645530784602055e-1 * gammaaa * c66;
            const double c68 = 2 * c6;
            const double c69 = c67 / c68;
            const double c70 = c7 * c69;
            const double c71 = c7 + 1;
            const double c72 = c69 - c70 / c71;
            const double c73 = (c5 >= 1 ? (c5 >= 225 ? 0. : 2 * c8 * c72) : c67);
            const double c74 = 2 * c9 * c73;
            const double c75 = 0.0410834 * c73;
            const double c76 = std::pow(c13, -2);
            const double c77 = 2 * c12;
            const double c78 = c73 / c77;
            const double c79 = 0.18744 * c74 + 0.00120824 * ( c12 * c74 + c10 * c78)  + 0.0347188 * 3 * c10 * c73;
            const double c80 =  - c76 * c79;
            const double c81 = c14 * c75 + c11 * c80;
            const double c82 = c15 * c74 + c10 * c81;
            const double c83 = std::pow(c17, -2);
            const double c84 =  - c83 * c82;
            const double c85 = 6.4753870612771709 * ( c15 * c73 + c9 * c81) ;
            const double c86 = c19 * c73 + c9 * c85;
            const double c87 = c21 - 1;
            const double c88 = c21 * std::pow(c17, c87);
            const double c89 = c88 * c82;
            const double c90 = 2 * c24 * c25 - 1.1283791670955125;
            const double c91 = 2 * c23;
            const double c92 = c81 / c91;
            const double c93 = 1.4880583323442535 * ( c23 * c73 + c9 * c92) ;
            const double c94 = c90 * c93;
            const double c95 =  - 1.0080249996899878 * c94;
            const double c96 = 8.1289152 * c82;
            const double c97 = -0.463292766 * c86 + c27 * c82 + c17 * c96;
            const double c98 = 21.2694462108661923 * ( c26 * c89 + c22 * c95)  + c28 * c82 + c17 * c97;
            const double c99 = -0.386077305e-1 * c86 - ( c29 * c84 + c18 * c98)  / 15.;
            const double c100 = c30 * c84 + c18 * c99;
            const double c101 = 8. * ( 1.0161144 * (  - c64 * c82)  + c31 * c84 + c18 * c100) ;
            const double c102 = c1 * std::pow(rhob, c62);
            const double c103 = wpbeh_moment(2, c46);
            const double c104 = c3 * std::pow(rhob, c65);
            const double c105 = 0.1645530784602055e-1 * gammabb * c104;
            const double c106 = 2 * c36;
            const double c107 = c105 / c106;
            const double c108 = c37 * c107;
            const double c109 = c37 + 1;
            const double c110 = c107 - c108 / c109;
            const double c111 = (c35 >= 1 ? (c35 >= 225 ? 0. : 2 * c38 * c110) : c105);
            const double c112 = 2 * c39 * c111;
            const double c113 = 0.0410834 * c111;
            const double c114 = std::pow(c43, -2);
            const double c115 = 2 * c42;
            const double c116 = c111 / c115;
            const double c117 = 0.18744 * c112 + 0.00120824 * ( c42 * c112 + c40 * c116)  + 0.0347188 * 3 * c40 * c111;
            const double c118 =  - c114 * c117;
            const double c119 = c44 * c113 + c41 * c118;
            const double c120 = c45 * c112 + c40 * c119;
            const double c121 = std::pow(c47, -2);
            const double c122 =  - c121 * c120;
            const double c123 = 6.4753870612771709 * ( c45 * c111 + c39 * c119) ;
            const double c124 = c49 * c111 + c39 * c123;
            const double c125 = c21 * std::pow(c47, c87);
            const double c126 = c125 * c120;
            const double c127 = 2 * c53 * c54 - 1.1283791670955125;
            const double c128 = 2 * c52;
            const double c129 = c119 / c128;
            const double c130 = 1.4880583323442535 * ( c52 * c111 + c39 * c129) ;
            const double c131 = c127 * c130;
            const double c132 =  - 1.0080249996899878 * c131;
            const double c133 = 8.1289152 * c120;
            const double c134 = -0.463292766 * c124 + c56 * c120 + c47 * c133;
            const double c135 = 21.2694462108661923 * ( c55 * c126 + c51 * c132)  + c57 * c120 + c47 * c134;
            const double c136 = -0.386077305e-1 * c124 - ( c58 * c122 + c48 * c135)  / 15.;
            const double c137 = c59 * c122 + c48 * c136;
            const double c138 = 8. * ( 1.0161144 * (  - c103 * c120)  + c60 * c122 + c48 * c137) ;
            const double c139 = 0.1645530784602055e-1 * c4;
            const double c140 = c139 / c68;
            const double c141 = c7 * c140;
            const double c142 = c140 - c141 / c71;
            const double c143 = (c5 >= 1 ? (c5 >= 225 ? 0. : 2 * c8 * c142) : c139);
            const double c144 = 2 * c9 * c143;
            const double c145 = 0.0410834 * c143;
            const double c146 = c143 / c77;
            const double c147 = 0.18744 * c144 + 0.00120824 * ( c12 * c144 + c10 * c146)  + 0.0347188 * 3 * c10 * c143;
            const double c148 =  - c76 * c147;
            const double c149 = c14 * c145 + c11 * c148;
            const double c150 = c15 * c144 + c10 * c149;
            const double c151 =  - c83 * c150;
            const double c152 = 6.4753870612771709 * ( c15 * c143 + c9 * c149) ;
            const double c153 = c19 * c143 + c9 * c152;
            const double c154 = c88 * c150;
            const double c155 = c149 / c91;
            const double c156 = 1.4880583323442535 * ( c23 * c143 + c9 * c155) ;
            const double c157 = c90 * c156;
            const double c158 =  - 1.0080249996899878 * c157;
            const double c159 = 8.1289152 * c150;
            const double c160 = -0.463292766 * c153 + c27 * c150 + c17 * c159;
            const double c161 = 21.2694462108661923 * ( c26 * c154 + c22 * c158)  + c28 * c150 + c17 * c160;
            const double c162 = -0.386077305e-1 * c153 - ( c29 * c151 + c18 * c161)  / 15.;
            const double c163 = c30 * c151 + c18 * c162;
            const double c164 = 8. * ( 1.0161144 * (  - c64 * c150)  + c31 * c151 + c18 * c163) ;
            const double c165 = 0.1645530784602055e-1 * c34;
            const double c166 = c165 / c106;
            const double c167 = c37 * c166;
            const double c168 = c166 - c167 / c109;
            const double c169 = (c35 >= 1 ? (c35 >= 225 ? 0. : 2 * c38 * c168) : c165);
            const double c170 = 2 * c39 * c169;
            const double c171 = 0.0410834 * c169;
            const double c172 = c169 / c115;
            const double c173 = 0.18744 * c170 + 0.00120824 * ( c42 * c170 + c40 * c172)  + 0.0347188 * 3 * c40 * c169;
            const double c174 =  - c114 * c173;
            const double c175 = c44 * c171 + c41 * c174;
            const double c176 = c45 * c170 + c40 * c175;
            const double c177 =  - c121 * c176;
            const double c178 = 6.4753870612771709 * ( c45 * c169 + c39 * c175) ;
            const double c179 = c49 * c169 + c39 * c178;
            const double c180 = c125 * c176;
            const double c181 = c175 / c128;
            const double c182 = 1.4880583323442535 * ( c52 * c169 + c39 * c181) ;
            const double c183 = c127 * c182;
            const double c184 =  - 1.0080249996899878 * c183;
            const double c185 = 8.1289152 * c176;
            const double c186 = -0.463292766 * c179 + c56 * c176 + c47 * c185;
            const double c187 = 21.2694462108661923 * ( c55 * c180 + c51 * c184)  + c57 * c176 + c47 * c186;
            const double c188 = -0.386077305e-1 * c179 - ( c58 * c177 + c48 * c187)  / 15.;
            const double c189 = c59 * c177 + c48 * c188;
            const double c190 = 8. * ( 1.0161144 * (  - c103 * c176)  + c60 * c177 + c48 * c189) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? ( 0.9305257363491 * ( c32 * c63 + c2 * c101) )  / 9. : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? ( 0.9305257363491 * ( c61 * c102 + c33 * c138) )  / 9. : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? ( 0.9305257363491 * c2 * c164)  / 9. : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? ( 0.9305257363491 * c33 * c190)  / 9. : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c191 = c62 - 1;
            const double c192 = c1 * c62 * std::pow(rhoa, c191);
            const double c193 = wpbeh_moment(4, c16);
            const double c194 =  - c193 * c82;
            const double c195 = c65 - 1;
            const double c196 = c3 * c65 * std::pow(rhoa, c195);
            const double c197 = 0.1645530784602055e-1 * gammaaa * c196;
            const double c198 = 2 * c69;
            const double c199 = c198 * c67;
            const double c200 = std::pow(c68, 2);
            const double c201 = c197 / c68 - c199 / c200;
            const double c202 = c69 * c70 + c7 * c201;
            const double c203 = std::pow(c70, 2);
            const double c204 = std::pow(c71, 2);
            const double c205 = c201 - ( c202 / c71 - c203 / c204) ;
            const double c206 = (c5 >= 1 ? (c5 >= 225 ? 0. : 2 * ( std::pow(c72, 2) + c8 * c205) ) : c197);
            const double c207 = 2 * ( std::pow(c73, 2) + c9 * c206) ;
            const double c208 = 0.0410834 * c206;
            const double c209 = std::pow(c13, -3);
            const double c210 = -2 * c209 * c79;
            const double c211 = 2 * c78;
            const double c212 = c211 * c73;
            const double c213 = std::pow(c77, 2);
            const double c214 = c206 / c77 - c212 / c213;
            const double c215 = 0.18744 * c207 + 0.00120824 * ( c74 * c78 + c12 * c207 + c78 * c74 + c10 * c214)  + 0.0347188 * 3 * ( c73 * c74 + c10 * c206) ;
            const double c216 =  - ( c79 * c210 + c76 * c215) ;
            const double c217 = c75 * c80 + c14 * c208 + c80 * c75 + c11 * c216;
            const double c218 = c74 * c81 + c15 * c207 + c81 * c74 + c10 * c217;
            const double c219 = std::pow(c17, -3);
            const double c220 = -2 * c219 * c82;
            const double c221 =  - ( c82 * c220 + c83 * c218) ;
            const double c222 = 6.4753870612771709 * ( c73 * c81 + c15 * c206 + c81 * c73 + c9 * c217) ;
            const double c223 = c73 * c85 + c19 * c206 + c85 * c73 + c9 * c222;
            const double c224 = c87 - 1;
            const double c225 = c87 * std::pow(c17, c224);
            const double c226 = c21 * c225 * c82;
            const double c227 = c82 * c226 + c88 * c218;
            const double c228 = 2 * ( c25 * c93 + c24 * c94) ;
            const double c229 = 2 * c92;
            const double c230 = c229 * c81;
            const double c231 = std::pow(c91, 2);
            const double c232 = c217 / c91 - c230 / c231;
            const double c233 = 1.4880583323442535 * ( c73 * c92 + c23 * c206 + c92 * c73 + c9 * c232) ;
            const double c234 = c93 * c228 + c90 * c233;
            const double c235 =  - 1.0080249996899878 * c234;
            const double c236 = 8.1289152 * c218;
            const double c237 = -0.463292766 * c223 + c82 * c96 + c27 * c218 + c96 * c82 + c17 * c236;
            const double c238 = 21.2694462108661923 * ( c89 * c95 + c26 * c227 + c95 * c89 + c22 * c235)  + c82 * c97 + c28 * c218 + c97 * c82 + c17 * c237;
            const double c239 = -0.386077305e-1 * c223 - ( c84 * c98 + c29 * c221 + c98 * c84 + c18 * c238)  / 15.;
            const double c240 = c84 * c99 + c30 * c221 + c99 * c84 + c18 * c239;
            const double c241 = 8. * ( 1.0161144 * (  - ( c82 * c194 + c64 * c218) )  + c84 * c100 + c31 * c221 + c100 * c84 + c18 * c240) ;
            const double c242 =  - c193 * c150;
            const double c243 = 0.1645530784602055e-1 * c66;
            const double c244 = 2 * c140;
            const double c245 = c244 * c67;
            const double c246 = c243 / c68 - c245 / c200;
            const double c247 = c69 * c141 + c7 * c246;
            const double c248 = c141 * c70;
            const double c249 = c246 - ( c247 / c71 - c248 / c204) ;
            const double c250 = (c5 >= 1 ? (c5 >= 225 ? 0. : 2 * ( c72 * c142 + c8 * c249) ) : c243);
            const double c251 = 2 * ( c73 * c143 + c9 * c250) ;
            const double c252 = 0.0410834 * c250;
            const double c253 = -2 * c209 * c147;
            const double c254 = 2 * c146;
            const double c255 = c254 * c73;
            const double c256 = c250 / c77 - c255 / c213;
            const double c257 = 0.18744 * c251 + 0.00120824 * ( c74 * c146 + c12 * c251 + c78 * c144 + c10 * c256)  + 0.0347188 * 3 * ( c73 * c144 + c10 * c250) ;
            const double c258 =  - ( c79 * c253 + c76 * c257) ;
            const double c259 = c75 * c148 + c14 * c252 + c80 * c145 + c11 * c258;
            const double c260 = c74 * c149 + c15 * c251 + c81 * c144 + c10 * c259;
            const double c261 = -2 * c219 * c150;
            const double c262 =  - ( c82 * c261 + c83 * c260) ;
            const double c263 = 6.4753870612771709 * ( c73 * c149 + c15 * c250 + c81 * c143 + c9 * c259) ;
            const double c264 = c73 * c152 + c19 * c250 + c85 * c143 + c9 * c263;
            const double c265 = c21 * c225 * c150;
            const double c266 = c82 * c265 + c88 * c260;
            const double c267 = 2 * ( c25 * c156 + c24 * c157) ;
            const double c268 = 2 * c155;
            const double c269 = c268 * c81;
            const double c270 = c259 / c91 - c269 / c231;
            const double c271 = 1.4880583323442535 * ( c73 * c155 + c23 * c250 + c92 * c143 + c9 * c270) ;
            const double c272 = c93 * c267 + c90 * c271;
            const double c273 =  - 1.0080249996899878 * c272;
            const double c274 = 8.1289152 * c260;
            const double c275 = -0.463292766 * c264 + c82 * c159 + c27 * c260 + c96 * c150 + c17 * c274;
            const double c276 = 21.2694462108661923 * ( c89 * c158 + c26 * c266 + c95 * c154 + c22 * c273)  + c82 * c160 + c28 * c260 + c97 * c150 + c17 * c275;
            const double c277 = -0.386077305e-1 * c264 - ( c84 * c161 + c29 * c262 + c98 * c151 + c18 * c276)  / 15.;
            const double c278 = c84 * c162 + c30 * c262 + c99 * c151 + c18 * c277;
            const double c279 = 8. * ( 1.0161144 * (  - ( c82 * c242 + c64 * c260) )  + c84 * c163 + c31 * c262 + c100 * c151 + c18 * c278) ;
            const double c280 = c1 * c62 * std::pow(rhob, c191);
            const double c281 = wpbeh_moment(4, c46);
            const double c282 =  - c281 * c120;
            const double c283 = c3 * c65 * std::pow(rhob, c195);
            const double c284 = 0.1645530784602055e-1 * gammabb * c283;
            const double c285 = 2 * c107;
            const double c286 = c285 * c105;
            const double c287 = std::pow(c106, 2);
            const double c288 = c284 / c106 - c286 / c287;
            const double c289 = c107 * c108 + c37 * c288;
            const double c290 = std::pow(c108, 2);
            const double c291 = std::pow(c109, 2);
            const double c292 = c288 - ( c289 / c109 - c290 / c291) ;
            const double c293 = (c35 >= 1 ? (c35 >= 225 ? 0. : 2 * ( std::pow(c110, 2) + c38 * c292) ) : c284);
            const double c294 = 2 * ( std::pow(c111, 2) + c39 * c293) ;
            const double c295 = 0.0410834 * c293;
            const double c296 = std::pow(c43, -3);
            const double c297 = -2 * c296 * c117;
            const double c298 = 2 * c116;
            const double c299 = c298 * c111;
            const double c300 = std::pow(c115, 2);
            const double c301 = c293 / c115 - c299 / c300;
            const double c302 = 0.18744 * c294 + 0.00120824 * ( c112 * c116 + c42 * c294 + c116 * c112 + c40 * c301)  + 0.0347188 * 3 * ( c111 * c112 + c40 * c293) ;
            const double c303 =  - ( c117 * c297 + c114 * c302) ;
            const double c304 = c113 * c118 + c44 * c295 + c118 * c113 + c41 * c303;
            const double c305 = c112 * c119 + c45 * c294 + c119 * c112 + c40 * c304;
            const double c306 = std::pow(c47, -3);
            const double c307 = -2 * c306 * c120;
            const double c308 =  - ( c120 * c307 + c121 * c305) ;
            const double c309 = 6.4753870612771709 * ( c111 * c119 + c45 * c293 + c119 * c111 + c39 * c304) ;
            const double c310 = c111 * c123 + c49 * c293 + c123 * c111 + c39 * c309;
            const double c311 = c87 * std::pow(c47, c224);
            const double c312 = c21 * c311 * c120;
            const double c313 = c120 * c312 + c125 * c305;
            const double c314 = 2 * ( c54 * c130 + c53 * c131) ;
            const double c315 = 2 * c129;
            const double c316 = c315 * c119;
            const double c317 = std::pow(c128, 2);
            const double c318 = c304 / c128 - c316 / c317;
            const double c319 = 1.4880583323442535 * ( c111 * c129 + c52 * c293 + c129 * c111 + c39 * c318) ;
            const double c320 = c130 * c314 + c127 * c319;
            const double c321 =  - 1.0080249996899878 * c320;
            const double c322 = 8.1289152 * c305;
            const double c323 = -0.463292766 * c310 + c120 * c133 + c56 * c305 + c133 * c120 + c47 * c322;
            const double c324 = 21.2694462108661923 * ( c126 * c132 + c55 * c313 + c132 * c126 + c51 * c321)  + c120 * c134 + c57 * c305 + c134 * c120 + c47 * c323;
            const double c325 = -0.386077305e-1 * c310 - ( c122 * c135 + c58 * c308 + c135 * c122 + c48 * c324)  / 15.;
            const double c326 = c122 * c136 + c59 * c308 + c136 * c122 + c48 * c325;
            const double c327 = 8. * ( 1.0161144 * (  - ( c120 * c282 + c103 * c305) )  + c122 * c137 + c60 * c308 + c137 * c122 + c48 * c326) ;
            const double c328 =  - c281 * c176;
            const double c329 = 0.1645530784602055e-1 * c104;
            const double c330 = 2 * c166;
            const double c331 = c330 * c105;
            const double c332 = c329 / c106 - c331 / c287;
            const double c333 = c107 * c167 + c37 * c332;
            const double c334 = c167 * c108;
            const double c335 = c332 - ( c333 / c109 - c334 / c291) ;
            const double c336 = (c35 >= 1 ? (c35 >= 225 ? 0. : 2 * ( c110 * c168 + c38 * c335) ) : c329);
            const double c337 = 2 * ( c111 * c169 + c39 * c336) ;
            const double c338 = 0.0410834 * c336;
            const double c339 = -2 * c296 * c173;
            const double c340 = 2 * c172;
            const double c341 = c340 * c111;
            const double c342 = c336 / c115 - c341 / c300;
            const double c343 = 0.18744 * c337 + 0.00120824 * ( c112 * c172 + c42 * c337 + c116 * c170 + c40 * c342)  + 0.0347188 * 3 * ( c111 * c170 + c40 * c336) ;
            const double c344 =  - ( c117 * c339 + c114 * c343) ;
            const double c345 = c113 * c174 + c44 * c338 + c118 * c171 + c41 * c344;
            const double c346 = c112 * c175 + c45 * c337 + c119 * c170 + c40 * c345;
            const double c347 = -2 * c306 * c176;
            const double c348 =  - ( c120 * c347 + c121 * c346) ;
            const double c349 = 6.4753870612771709 * ( c111 * c175 + c45 * c336 + c119 * c169 + c39 * c345) ;
            const double c350 = c111 * c178 + c49 * c336 + c123 * c169 + c39 * c349;
            const double c351 = c21 * c311 * c176;
            const double c352 = c120 * c351 + c125 * c346;
            const double c353 = 2 * ( c54 * c182 + c53 * c183) ;
            const double c354 = 2 * c181;
            const double c355 = c354 * c119;
            const double c356 = c345 / c128 - c355 / c317;
            const double c357 = 1.4880583323442535 * ( c111 * c181 + c52 * c336 + c129 * c169 + c39 * c356) ;
            const double c358 = c130 * c353 + c127 * c357;
            const double c359 =  - 1.0080249996899878 * c358;
            const double c360 = 8.1289152 * c346;
            const double c361 = -0.463292766 * c350 + c120 * c185 + c56 * c346 + c133 * c176 + c47 * c360;
            const double c362 = 21.2694462108661923 * ( c126 * c184 + c55 * c352 + c132 * c180 + c51 * c359)  + c120 * c186 + c57 * c346 + c134 * c176 + c47 * c361;
            const double c363 = -0.386077305e-1 * c350 - ( c122 * c187 + c58 * c348 + c135 * c177 + c48 * c362)  / 15.;
            const double c364 = c122 * c188 + c59 * c348 + c136 * c177 + c48 * c363;
            const double c365 = 8. * ( 1.0161144 * (  - ( c120 * c328 + c103 * c346) )  + c122 * c189 + c60 * c348 + c137 * c177 + c48 * c364) ;
            const double c366 =  - c244 * c139;
            const double c367 = c366 / c200;
            const double c368 = c140 * c141 + c7 * c367;
            const double c369 = std::pow(c141, 2);
            const double c370 = c367 - ( c368 / c71 - c369 / c204) ;
            const double c371 = (c5 >= 1 ? (c5 >= 225 ? 0. : 2 * ( std::pow(c142, 2) + c8 * c370) ) : 0.);
            const double c372 = 2 * ( std::pow(c143, 2) + c9 * c371) ;
            const double c373 = 0.0410834 * c371;
            const double c374 = c254 * c143;
            const double c375 = c371 / c77 - c374 / c213;
            const double c376 = 0.18744 * c372 + 0.00120824 * ( c144 * c146 + c12 * c372 + c146 * c144 + c10 * c375)  + 0.0347188 * 3 * ( c143 * c144 + c10 * c371) ;
            const double c377 =  - ( c147 * c253 + c76 * c376) ;
            const double c378 = c145 * c148 + c14 * c373 + c148 * c145 + c11 * c377;
            const double c379 = c144 * c149 + c15 * c372 + c149 * c144 + c10 * c378;
            const double c380 =  - ( c150 * c261 + c83 * c379) ;
            const double c381 = 6.4753870612771709 * ( c143 * c149 + c15 * c371 + c149 * c143 + c9 * c378) ;
            const double c382 = c143 * c152 + c19 * c371 + c152 * c143 + c9 * c381;
            const double c383 = c150 * c265 + c88 * c379;
            const double c384 = c268 * c149;
            const double c385 = c378 / c91 - c384 / c231;
            const double c386 = 1.4880583323442535 * ( c143 * c155 + c23 * c371 + c155 * c143 + c9 * c385) ;
            const double c387 = c156 * c267 + c90 * c386;
            const double c388 =  - 1.0080249996899878 * c387;
            const double c389 = 8.1289152 * c379;
            const double c390 = -0.463292766 * c382 + c150 * c159 + c27 * c379 + c159 * c150 + c17 * c389;
            const double c391 = 21.2694462108661923 * ( c154 * c158 + c26 * c383 + c158 * c154 + c22 * c388)  + c150 * c160 + c28 * c379 + c160 * c150 + c17 * c390;
            const double c392 = -0.386077305e-1 * c382 - ( c151 * c161 + c29 * c380 + c161 * c151 + c18 * c391)  / 15.;
            const double c393 = c151 * c162 + c30 * c380 + c162 * c151 + c18 * c392;
            const double c394 = 8. * ( 1.0161144 * (  - ( c150 * c242 + c64 * c379) )  + c151 * c163 + c31 * c380 + c163 * c151 + c18 * c393) ;
            const double c395 =  - c330 * c165;
            const double c396 = c395 / c287;
            const double c397 = c166 * c167 + c37 * c396;
            const double c398 = std::pow(c167, 2);
            const double c399 = c396 - ( c397 / c109 - c398 / c291) ;
            const double c400 = (c35 >= 1 ? (c35 >= 225 ? 0. : 2 * ( std::pow(c168, 2) + c38 * c399) ) : 0.);
            const double c401 = 2 * ( std::pow(c169, 2) + c39 * c400) ;
            const double c402 = 0.0410834 * c400;
            const double c403 = c340 * c169;
            const double c404 = c400 / c115 - c403 / c300;
            const double c405 = 0.18744 * c401 + 0.00120824 * ( c170 * c172 + c42 * c401 + c172 * c170 + c40 * c404)  + 0.0347188 * 3 * ( c169 * c170 + c40 * c400) ;
            const double c406 =  - ( c173 * c339 + c114 * c405) ;
            const double c407 = c171 * c174 + c44 * c402 + c174 * c171 + c41 * c406;
            const double c408 = c170 * c175 + c45 * c401 + c175 * c170 + c40 * c407;
            const double c409 =  - ( c176 * c347 + c121 * c408) ;
            const double c410 = 6.4753870612771709 * ( c169 * c175 + c45 * c400 + c175 * c169 + c39 * c407) ;
            const double c411 = c169 * c178 + c49 * c400 + c178 * c169 + c39 * c410;
            const double c412 = c176 * c351 + c125 * c408;
            const double c413 = c354 * c175;
            const double c414 = c407 / c128 - c413 / c317;
            const double c415 = 1.4880583323442535 * ( c169 * c181 + c52 * c400 + c181 * c169 + c39 * c414) ;
            const double c416 = c182 * c353 + c127 * c415;
            const double c417 =  - 1.0080249996899878 * c416;
            const double c418 = 8.1289152 * c408;
            const double c419 = -0.463292766 * c411 + c176 * c185 + c56 * c408 + c185 * c176 + c47 * c418;
            const double c420 = 21.2694462108661923 * ( c180 * c184 + c55 * c412 + c184 * c180 + c51 * c417)  + c176 * c186 + c57 * c408 + c186 * c176 + c47 * c419;
            const double c421 = -0.386077305e-1 * c411 - ( c177 * c187 + c58 * c409 + c187 * c177 + c48 * c420)  / 15.;
            const double c422 = c177 * c188 + c59 * c409 + c188 * c177 + c48 * c421;
            const double c423 = 8. * ( 1.0161144 * (  - ( c176 * c328 + c103 * c408) )  + c177 * c189 + c60 * c409 + c189 * c177 + c48 * c422) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? ( 0.9305257363491 * ( c63 * c101 + c32 * c192 + c101 * c63 + c2 * c241) )  / 9. : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? ( 0.9305257363491 * ( c63 * c164 + c2 * c279) )  / 9. : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? ( 0.9305257363491 * ( c102 * c138 + c61 * c280 + c138 * c102 + c33 * c327) )  / 9. : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? ( 0.9305257363491 * ( c102 * c190 + c33 * c365) )  / 9. : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? ( 0.9305257363491 * c2 * c394)  / 9. : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? ( 0.9305257363491 * c33 * c423)  / 9. : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c424 = c101 * c192;
            const double c425 = c63 * c241;
            const double c426 = c191 - 1;
            const double c427 = wpbeh_moment(6, c16);
            const double c428 = c81 * c207;
            const double c429 = c74 * c217;
            const double c430 = c195 - 1;
            const double c431 = 0.1645530784602055e-1 * gammaaa * c3 * c65 * c195 * std::pow(rhoa, c430);
            const double c432 = c198 * c197;
            const double c433 = std::pow(c200, 2);
            const double c434 = c431 / c68 - c432 / c200 - ( ( c67 * 2 * c201 + c432)  / c200 - ( 2 * c68 * c198 * c199)  / c433) ;
            const double c435 = c70 * c202;
            const double c436 = std::pow(c204, 2);
            const double c437 = (c5 >= 1 ? (c5 >= 225 ? 0. : 2 * ( 2 * c72 * c205 + c205 * c72 + c8 * ( c434 - ( ( c70 * c201 + c69 * c202 + c201 * c70 + c7 * c434)  / c71 - c435 / c204 - ( ( 2 * c435)  / c204 - ( 2 * c71 * c70 * c203)  / c436) ) ) ) ) : c431);
            const double c438 = 2 * ( 2 * c73 * c206 + c206 * c73 + c9 * c437) ;
            const double c439 = c80 * c208;
            const double c440 = c75 * c216;
            const double c441 = std::pow(c13, -4);
            const double c442 = c78 * c207;
            const double c443 = c74 * c214;
            const double c444 = c211 * c206;
            const double c445 = std::pow(c213, 2);
            const double c446 = c439 + c440 + c208 * c80 + c14 * 0.0410834 * c437 + c440 + c439 + c216 * c75 + c11 * (  - ( c210 * c215 + c79 * -2 * ( c79 * -3 * c441 * c79 + c209 * c215)  + c215 * c210 + c76 * ( 0.18744 * c438 + 0.00120824 * ( c442 + c443 + c207 * c78 + c12 * c438 + c443 + c442 + c214 * c74 + c10 * ( c437 / c77 - c444 / c213 - ( ( c73 * 2 * c214 + c444)  / c213 - ( 2 * c77 * c211 * c212)  / c445) ) )  + 0.0347188 * 3 * ( c74 * c206 + c73 * c207 + c206 * c74 + c10 * c437) ) ) ) ;
            const double c447 = c428 + c429 + c207 * c81 + c15 * c438 + c429 + c428 + c217 * c74 + c10 * c446;
            const double c448 = c100 * c221;
            const double c449 = c84 * c240;
            const double c450 = std::pow(c17, -4);
            const double c451 =  - ( c220 * c218 + c82 * -2 * ( c82 * -3 * c450 * c82 + c219 * c218)  + c218 * c220 + c83 * c447) ;
            const double c452 = c99 * c221;
            const double c453 = c84 * c239;
            const double c454 = c85 * c206;
            const double c455 = c73 * c222;
            const double c456 = c81 * c206;
            const double c457 = c73 * c217;
            const double c458 = c454 + c455 + c206 * c85 + c19 * c437 + c455 + c454 + c222 * c73 + c9 * 6.4753870612771709 * ( c456 + c457 + c206 * c81 + c15 * c437 + c457 + c456 + c217 * c73 + c9 * c446) ;
            const double c459 = c98 * c221;
            const double c460 = c84 * c238;
            const double c461 = c95 * c227;
            const double c462 = c89 * c235;
            const double c463 = c224 - 1;
            const double c464 = c224 * std::pow(c17, c463);
            const double c465 = c92 * c206;
            const double c466 = c73 * c232;
            const double c467 = c229 * c217;
            const double c468 = std::pow(c231, 2);
            const double c469 = c97 * c218;
            const double c470 = c82 * c237;
            const double c471 = c96 * c218;
            const double c472 = c82 * c236;
            const double c473 = c63 * c279;
            const double c474 =  - c427 * c150;
            const double c475 = c81 * c251;
            const double c476 = c74 * c259;
            const double c477 = 0.1645530784602055e-1 * c196;
            const double c478 = 2 * c68 * c244;
            const double c479 = c477 / c68 - ( c244 * c197)  / c200 - ( ( c67 * 2 * c246 + c198 * c243)  / c200 - ( c478 * c199)  / c433) ;
            const double c480 = 2 * c71 * c141;
            const double c481 = (c5 >= 1 ? (c5 >= 225 ? 0. : 2 * ( 2 * c72 * c249 + c205 * c142 + c8 * ( c479 - ( ( c70 * c246 + c69 * c247 + c201 * c141 + c7 * c479)  / c71 - ( c141 * c202)  / c204 - ( ( 2 * c70 * c247)  / c204 - ( c480 * c203)  / c436) ) ) ) ) : c477);
            const double c482 = 2 * ( 2 * c73 * c250 + c206 * c143 + c9 * c481) ;
            const double c483 = c80 * c252;
            const double c484 = c75 * c258;
            const double c485 = -3 * c441 * c147;
            const double c486 = c78 * c251;
            const double c487 = c74 * c256;
            const double c488 = 2 * c77 * c254;
            const double c489 = c483 + c484 + c208 * c148 + c14 * 0.0410834 * c481 + c484 + c483 + c216 * c145 + c11 * (  - ( c210 * c257 + c79 * -2 * ( c79 * c485 + c209 * c257)  + c215 * c253 + c76 * ( 0.18744 * c482 + 0.00120824 * ( c486 + c487 + c207 * c146 + c12 * c482 + c487 + c486 + c214 * c144 + c10 * ( c481 / c77 - ( c254 * c206)  / c213 - ( ( c73 * 2 * c256 + c211 * c250)  / c213 - ( c488 * c212)  / c445) ) )  + 0.0347188 * 3 * ( c74 * c250 + c73 * c251 + c206 * c144 + c10 * c481) ) ) ) ;
            const double c490 = c475 + c476 + c207 * c149 + c15 * c482 + c476 + c475 + c217 * c144 + c10 * c489;
            const double c491 = c100 * c262;
            const double c492 = c84 * c278;
            const double c493 = -3 * c450 * c150;
            const double c494 =  - ( c220 * c260 + c82 * -2 * ( c82 * c493 + c219 * c260)  + c218 * c261 + c83 * c490) ;
            const double c495 = c99 * c262;
            const double c496 = c84 * c277;
            const double c497 = c85 * c250;
            const double c498 = c73 * c263;
            const double c499 = c81 * c250;
            const double c500 = c73 * c259;
            const double c501 = c497 + c498 + c206 * c152 + c19 * c481 + c498 + c497 + c222 * c143 + c9 * 6.4753870612771709 * ( c499 + c500 + c206 * c149 + c15 * c481 + c500 + c499 + c217 * c143 + c9 * c489) ;
            const double c502 = c98 * c262;
            const double c503 = c84 * c276;
            const double c504 = c95 * c266;
            const double c505 = c89 * c273;
            const double c506 = c87 * c464 * c150;
            const double c507 = c92 * c250;
            const double c508 = c73 * c270;
            const double c509 = 2 * c91 * c268;
            const double c510 = c97 * c260;
            const double c511 = c82 * c275;
            const double c512 = c96 * c260;
            const double c513 = c82 * c274;
            const double c514 =  - ( c150 * c474 + c193 * c379) ;
            const double c515 = c244 * c243;
            const double c516 = 2 * c367;
            const double c517 = (  - c515)  / c200 - ( ( c67 * c516 + c515)  / c200 - ( c478 * c245)  / c433) ;
            const double c518 = c141 * c247;
            const double c519 = (c5 >= 1 ? (c5 >= 225 ? 0. : 2 * ( c142 * c249 + c72 * c370 + c249 * c142 + c8 * ( c517 - ( ( c141 * c246 + c69 * c368 + c246 * c141 + c7 * c517)  / c71 - c518 / c204 - ( ( c70 * c368 + c518)  / c204 - ( c480 * c248)  / c436) ) ) ) ) : 0.);
            const double c520 = 2 * ( c143 * c250 + c73 * c371 + c250 * c143 + c9 * c519) ;
            const double c521 = -2 * ( c147 * c485 + c209 * c376) ;
            const double c522 = c254 * c250;
            const double c523 = 2 * c375;
            const double c524 = c148 * c252 + c75 * c377 + c252 * c148 + c14 * 0.0410834 * c519 + c145 * c258 + c80 * c373 + c258 * c145 + c11 * (  - ( c253 * c257 + c79 * c521 + c257 * c253 + c76 * ( 0.18744 * c520 + 0.00120824 * ( c146 * c251 + c74 * c375 + c251 * c146 + c12 * c520 + c144 * c256 + c78 * c372 + c256 * c144 + c10 * ( c519 / c77 - c522 / c213 - ( ( c73 * c523 + c522)  / c213 - ( c488 * c255)  / c445) ) )  + 0.0347188 * 3 * ( c144 * c250 + c73 * c372 + c250 * c144 + c10 * c519) ) ) ) ;
            const double c525 = c149 * c251 + c74 * c378 + c251 * c149 + c15 * c520 + c144 * c259 + c81 * c372 + c259 * c144 + c10 * c524;
            const double c526 = -2 * ( c150 * c493 + c219 * c379) ;
            const double c527 =  - ( c261 * c260 + c82 * c526 + c260 * c261 + c83 * c525) ;
            const double c528 = c152 * c250 + c73 * c381 + c250 * c152 + c19 * c519 + c143 * c263 + c85 * c371 + c263 * c143 + c9 * 6.4753870612771709 * ( c149 * c250 + c73 * c378 + c250 * c149 + c15 * c519 + c143 * c259 + c81 * c371 + c259 * c143 + c9 * c524) ;
            const double c529 = c21 * ( c150 * c506 + c225 * c379) ;
            const double c530 = 2 * ( c156 * c157 + c25 * c386 + c157 * c156 + c24 * c387) ;
            const double c531 = c268 * c259;
            const double c532 = 2 * c385;
            const double c533 = c138 * c280;
            const double c534 = c102 * c327;
            const double c535 = wpbeh_moment(6, c46);
            const double c536 = c119 * c294;
            const double c537 = c112 * c304;
            const double c538 = 0.1645530784602055e-1 * gammabb * c3 * c65 * c195 * std::pow(rhob, c430);
            const double c539 = c285 * c284;
            const double c540 = std::pow(c287, 2);
            const double c541 = c538 / c106 - c539 / c287 - ( ( c105 * 2 * c288 + c539)  / c287 - ( 2 * c106 * c285 * c286)  / c540) ;
            const double c542 = c108 * c289;
            const double c543 = std::pow(c291, 2);
            const double c544 = (c35 >= 1 ? (c35 >= 225 ? 0. : 2 * ( 2 * c110 * c292 + c292 * c110 + c38 * ( c541 - ( ( c108 * c288 + c107 * c289 + c288 * c108 + c37 * c541)  / c109 - c542 / c291 - ( ( 2 * c542)  / c291 - ( 2 * c109 * c108 * c290)  / c543) ) ) ) ) : c538);
            const double c545 = 2 * ( 2 * c111 * c293 + c293 * c111 + c39 * c544) ;
            const double c546 = c118 * c295;
            const double c547 = c113 * c303;
            const double c548 = std::pow(c43, -4);
            const double c549 = c116 * c294;
            const double c550 = c112 * c301;
            const double c551 = c298 * c293;
            const double c552 = std::pow(c300, 2);
            const double c553 = c546 + c547 + c295 * c118 + c44 * 0.0410834 * c544 + c547 + c546 + c303 * c113 + c41 * (  - ( c297 * c302 + c117 * -2 * ( c117 * -3 * c548 * c117 + c296 * c302)  + c302 * c297 + c114 * ( 0.18744 * c545 + 0.00120824 * ( c549 + c550 + c294 * c116 + c42 * c545 + c550 + c549 + c301 * c112 + c40 * ( c544 / c115 - c551 / c300 - ( ( c111 * 2 * c301 + c551)  / c300 - ( 2 * c115 * c298 * c299)  / c552) ) )  + 0.0347188 * 3 * ( c112 * c293 + c111 * c294 + c293 * c112 + c40 * c544) ) ) ) ;
            const double c554 = c536 + c537 + c294 * c119 + c45 * c545 + c537 + c536 + c304 * c112 + c40 * c553;
            const double c555 = c137 * c308;
            const double c556 = c122 * c326;
            const double c557 = std::pow(c47, -4);
            const double c558 =  - ( c307 * c305 + c120 * -2 * ( c120 * -3 * c557 * c120 + c306 * c305)  + c305 * c307 + c121 * c554) ;
            const double c559 = c136 * c308;
            const double c560 = c122 * c325;
            const double c561 = c123 * c293;
            const double c562 = c111 * c309;
            const double c563 = c119 * c293;
            const double c564 = c111 * c304;
            const double c565 = c561 + c562 + c293 * c123 + c49 * c544 + c562 + c561 + c309 * c111 + c39 * 6.4753870612771709 * ( c563 + c564 + c293 * c119 + c45 * c544 + c564 + c563 + c304 * c111 + c39 * c553) ;
            const double c566 = c135 * c308;
            const double c567 = c122 * c324;
            const double c568 = c132 * c313;
            const double c569 = c126 * c321;
            const double c570 = c224 * std::pow(c47, c463);
            const double c571 = c129 * c293;
            const double c572 = c111 * c318;
            const double c573 = c315 * c304;
            const double c574 = std::pow(c317, 2);
            const double c575 = c134 * c305;
            const double c576 = c120 * c323;
            const double c577 = c133 * c305;
            const double c578 = c120 * c322;
            const double c579 = c102 * c365;
            const double c580 =  - c535 * c176;
            const double c581 = c119 * c337;
            const double c582 = c112 * c345;
            const double c583 = 0.1645530784602055e-1 * c283;
            const double c584 = 2 * c106 * c330;
            const double c585 = c583 / c106 - ( c330 * c284)  / c287 - ( ( c105 * 2 * c332 + c285 * c329)  / c287 - ( c584 * c286)  / c540) ;
            const double c586 = 2 * c109 * c167;
            const double c587 = (c35 >= 1 ? (c35 >= 225 ? 0. : 2 * ( 2 * c110 * c335 + c292 * c168 + c38 * ( c585 - ( ( c108 * c332 + c107 * c333 + c288 * c167 + c37 * c585)  / c109 - ( c167 * c289)  / c291 - ( ( 2 * c108 * c333)  / c291 - ( c586 * c290)  / c543) ) ) ) ) : c583);
            const double c588 = 2 * ( 2 * c111 * c336 + c293 * c169 + c39 * c587) ;
            const double c589 = c118 * c338;
            const double c590 = c113 * c344;
            const double c591 = -3 * c548 * c173;
            const double c592 = c116 * c337;
            const double c593 = c112 * c342;
            const double c594 = 2 * c115 * c340;
            const double c595 = c589 + c590 + c295 * c174 + c44 * 0.0410834 * c587 + c590 + c589 + c303 * c171 + c41 * (  - ( c297 * c343 + c117 * -2 * ( c117 * c591 + c296 * c343)  + c302 * c339 + c114 * ( 0.18744 * c588 + 0.00120824 * ( c592 + c593 + c294 * c172 + c42 * c588 + c593 + c592 + c301 * c170 + c40 * ( c587 / c115 - ( c340 * c293)  / c300 - ( ( c111 * 2 * c342 + c298 * c336)  / c300 - ( c594 * c299)  / c552) ) )  + 0.0347188 * 3 * ( c112 * c336 + c111 * c337 + c293 * c170 + c40 * c587) ) ) ) ;
            const double c596 = c581 + c582 + c294 * c175 + c45 * c588 + c582 + c581 + c304 * c170 + c40 * c595;
            const double c597 = c137 * c348;
            const double c598 = c122 * c364;
            const double c599 = -3 * c557 * c176;
            const double c600 =  - ( c307 * c346 + c120 * -2 * ( c120 * c599 + c306 * c346)  + c305 * c347 + c121 * c596) ;
            const double c601 = c136 * c348;
            const double c602 = c122 * c363;
            const double c603 = c123 * c336;
            const double c604 = c111 * c349;
            const double c605 = c119 * c336;
            const double c606 = c111 * c345;
            const double c607 = c603 + c604 + c293 * c178 + c49 * c587 + c604 + c603 + c309 * c169 + c39 * 6.4753870612771709 * ( c605 + c606 + c293 * c175 + c45 * c587 + c606 + c605 + c304 * c169 + c39 * c595) ;
            const double c608 = c135 * c348;
            const double c609 = c122 * c362;
            const double c610 = c132 * c352;
            const double c611 = c126 * c359;
            const double c612 = c87 * c570 * c176;
            const double c613 = c129 * c336;
            const double c614 = c111 * c356;
            const double c615 = 2 * c128 * c354;
            const double c616 = c134 * c346;
            const double c617 = c120 * c361;
            const double c618 = c133 * c346;
            const double c619 = c120 * c360;
            const double c620 =  - ( c176 * c580 + c281 * c408) ;
            const double c621 = c330 * c329;
            const double c622 = 2 * c396;
            const double c623 = (  - c621)  / c287 - ( ( c105 * c622 + c621)  / c287 - ( c584 * c331)  / c540) ;
            const double c624 = c167 * c333;
            const double c625 = (c35 >= 1 ? (c35 >= 225 ? 0. : 2 * ( c168 * c335 + c110 * c399 + c335 * c168 + c38 * ( c623 - ( ( c167 * c332 + c107 * c397 + c332 * c167 + c37 * c623)  / c109 - c624 / c291 - ( ( c108 * c397 + c624)  / c291 - ( c586 * c334)  / c543) ) ) ) ) : 0.);
            const double c626 = 2 * ( c169 * c336 + c111 * c400 + c336 * c169 + c39 * c625) ;
            const double c627 = -2 * ( c173 * c591 + c296 * c405) ;
            const double c628 = c340 * c336;
            const double c629 = 2 * c404;
            const double c630 = c174 * c338 + c113 * c406 + c338 * c174 + c44 * 0.0410834 * c625 + c171 * c344 + c118 * c402 + c344 * c171 + c41 * (  - ( c339 * c343 + c117 * c627 + c343 * c339 + c114 * ( 0.18744 * c626 + 0.00120824 * ( c172 * c337 + c112 * c404 + c337 * c172 + c42 * c626 + c170 * c342 + c116 * c401 + c342 * c170 + c40 * ( c625 / c115 - c628 / c300 - ( ( c111 * c629 + c628)  / c300 - ( c594 * c341)  / c552) ) )  + 0.0347188 * 3 * ( c170 * c336 + c111 * c401 + c336 * c170 + c40 * c625) ) ) ) ;
            const double c631 = c175 * c337 + c112 * c407 + c337 * c175 + c45 * c626 + c170 * c345 + c119 * c401 + c345 * c170 + c40 * c630;
            const double c632 = -2 * ( c176 * c599 + c306 * c408) ;
            const double c633 =  - ( c347 * c346 + c120 * c632 + c346 * c347 + c121 * c631) ;
            const double c634 = c178 * c336 + c111 * c410 + c336 * c178 + c49 * c625 + c169 * c349 + c123 * c400 + c349 * c169 + c39 * 6.4753870612771709 * ( c175 * c336 + c111 * c407 + c336 * c175 + c45 * c625 + c169 * c345 + c119 * c400 + c345 * c169 + c39 * c630) ;
            const double c635 = c21 * ( c176 * c612 + c311 * c408) ;
            const double c636 = 2 * ( c182 * c183 + c54 * c415 + c183 * c182 + c53 * c416) ;
            const double c637 = c354 * c345;
            const double c638 = 2 * c414;
            const double c639 = c149 * c372;
            const double c640 = c144 * c378;
            const double c641 = (  - c139 * c516)  / c200 - ( c478 * c366)  / c433;
            const double c642 = c141 * c368;
            const double c643 = (c5 >= 1 ? (c5 >= 225 ? 0. : 2 * ( 2 * c142 * c370 + c370 * c142 + c8 * ( c641 - ( ( c141 * c367 + c140 * c368 + c367 * c141 + c7 * c641)  / c71 - c642 / c204 - ( ( 2 * c642)  / c204 - ( c480 * c369)  / c436) ) ) ) ) : 0.);
            const double c644 = 2 * ( 2 * c143 * c371 + c371 * c143 + c9 * c643) ;
            const double c645 = c148 * c373;
            const double c646 = c145 * c377;
            const double c647 = c146 * c372;
            const double c648 = c144 * c375;
            const double c649 = c254 * c371;
            const double c650 = c645 + c646 + c373 * c148 + c14 * 0.0410834 * c643 + c646 + c645 + c377 * c145 + c11 * (  - ( c253 * c376 + c147 * c521 + c376 * c253 + c76 * ( 0.18744 * c644 + 0.00120824 * ( c647 + c648 + c372 * c146 + c12 * c644 + c648 + c647 + c375 * c144 + c10 * ( c643 / c77 - c649 / c213 - ( ( c143 * c523 + c649)  / c213 - ( c488 * c374)  / c445) ) )  + 0.0347188 * 3 * ( c144 * c371 + c143 * c372 + c371 * c144 + c10 * c643) ) ) ) ;
            const double c651 = c639 + c640 + c372 * c149 + c15 * c644 + c640 + c639 + c378 * c144 + c10 * c650;
            const double c652 = c163 * c380;
            const double c653 = c151 * c393;
            const double c654 =  - ( c261 * c379 + c150 * c526 + c379 * c261 + c83 * c651) ;
            const double c655 = c162 * c380;
            const double c656 = c151 * c392;
            const double c657 = c152 * c371;
            const double c658 = c143 * c381;
            const double c659 = c149 * c371;
            const double c660 = c143 * c378;
            const double c661 = c657 + c658 + c371 * c152 + c19 * c643 + c658 + c657 + c381 * c143 + c9 * 6.4753870612771709 * ( c659 + c660 + c371 * c149 + c15 * c643 + c660 + c659 + c378 * c143 + c9 * c650) ;
            const double c662 = c161 * c380;
            const double c663 = c151 * c391;
            const double c664 = c158 * c383;
            const double c665 = c154 * c388;
            const double c666 = c155 * c371;
            const double c667 = c143 * c385;
            const double c668 = c268 * c378;
            const double c669 = c160 * c379;
            const double c670 = c150 * c390;
            const double c671 = c159 * c379;
            const double c672 = c150 * c389;
            const double c673 = c175 * c401;
            const double c674 = c170 * c407;
            const double c675 = (  - c165 * c622)  / c287 - ( c584 * c395)  / c540;
            const double c676 = c167 * c397;
            const double c677 = (c35 >= 1 ? (c35 >= 225 ? 0. : 2 * ( 2 * c168 * c399 + c399 * c168 + c38 * ( c675 - ( ( c167 * c396 + c166 * c397 + c396 * c167 + c37 * c675)  / c109 - c676 / c291 - ( ( 2 * c676)  / c291 - ( c586 * c398)  / c543) ) ) ) ) : 0.);
            const double c678 = 2 * ( 2 * c169 * c400 + c400 * c169 + c39 * c677) ;
            const double c679 = c174 * c402;
            const double c680 = c171 * c406;
            const double c681 = c172 * c401;
            const double c682 = c170 * c404;
            const double c683 = c340 * c400;
            const double c684 = c679 + c680 + c402 * c174 + c44 * 0.0410834 * c677 + c680 + c679 + c406 * c171 + c41 * (  - ( c339 * c405 + c173 * c627 + c405 * c339 + c114 * ( 0.18744 * c678 + 0.00120824 * ( c681 + c682 + c401 * c172 + c42 * c678 + c682 + c681 + c404 * c170 + c40 * ( c677 / c115 - c683 / c300 - ( ( c169 * c629 + c683)  / c300 - ( c594 * c403)  / c552) ) )  + 0.0347188 * 3 * ( c170 * c400 + c169 * c401 + c400 * c170 + c40 * c677) ) ) ) ;
            const double c685 = c673 + c674 + c401 * c175 + c45 * c678 + c674 + c673 + c407 * c170 + c40 * c684;
            const double c686 = c189 * c409;
            const double c687 = c177 * c422;
            const double c688 =  - ( c347 * c408 + c176 * c632 + c408 * c347 + c121 * c685) ;
            const double c689 = c188 * c409;
            const double c690 = c177 * c421;
            const double c691 = c178 * c400;
            const double c692 = c169 * c410;
            const double c693 = c175 * c400;
            const double c694 = c169 * c407;
            const double c695 = c691 + c692 + c400 * c178 + c49 * c677 + c692 + c691 + c410 * c169 + c39 * 6.4753870612771709 * ( c693 + c694 + c400 * c175 + c45 * c677 + c694 + c693 + c407 * c169 + c39 * c684) ;
            const double c696 = c187 * c409;
            const double c697 = c177 * c420;
            const double c698 = c184 * c412;
            const double c699 = c180 * c417;
            const double c700 = c181 * c400;
            const double c701 = c169 * c414;
            const double c702 = c354 * c407;
            const double c703 = c186 * c408;
            const double c704 = c176 * c419;
            const double c705 = c185 * c408;
            const double c706 = c176 * c418;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? ( 0.9305257363491 * ( c424 + c425 + c192 * c101 + c32 * c1 * c62 * c191 * std::pow(rhoa, c426) + c425 + c424 + c241 * c63 + c2 * 8. * ( 1.0161144 * (  - ( c194 * c218 + c82 * (  - ( c82 * (  - c427 * c82)  + c193 * c218) )  + c218 * c194 + c64 * c447) )  + c448 + c449 + c221 * c100 + c31 * c451 + c449 + c448 + c240 * c84 + c18 * ( c452 + c453 + c221 * c99 + c30 * c451 + c453 + c452 + c239 * c84 + c18 * ( -0.386077305e-1 * c458 - ( c459 + c460 + c221 * c98 + c29 * c451 + c460 + c459 + c238 * c84 + c18 * ( 21.2694462108661923 * ( c461 + c462 + c227 * c95 + c26 * ( c226 * c218 + c82 * c21 * ( c82 * c87 * c464 * c82 + c225 * c218)  + c218 * c226 + c88 * c447)  + c462 + c461 + c235 * c89 + c22 * (  - 1.0080249996899878 * ( c228 * c233 + c93 * 2 * ( c93 * c94 + c25 * c233 + c94 * c93 + c24 * c234)  + c233 * c228 + c90 * 1.4880583323442535 * ( c465 + c466 + c206 * c92 + c23 * c437 + c466 + c465 + c232 * c73 + c9 * ( c446 / c91 - c467 / c231 - ( ( c81 * 2 * c232 + c467)  / c231 - ( 2 * c91 * c229 * c230)  / c468) ) ) ) ) )  + c469 + c470 + c218 * c97 + c28 * c447 + c470 + c469 + c237 * c82 + c17 * ( -0.463292766 * c458 + c471 + c472 + c218 * c96 + c27 * c447 + c472 + c471 + c236 * c82 + c17 * 8.1289152 * c447) ) )  / 15.) ) ) ) )  / 9. : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? ( 0.9305257363491 * ( c473 + c192 * c164 + c473 + c2 * 8. * ( 1.0161144 * (  - ( c194 * c260 + c82 * (  - ( c82 * c474 + c193 * c260) )  + c218 * c242 + c64 * c490) )  + c491 + c492 + c221 * c163 + c31 * c494 + c492 + c491 + c240 * c151 + c18 * ( c495 + c496 + c221 * c162 + c30 * c494 + c496 + c495 + c239 * c151 + c18 * ( -0.386077305e-1 * c501 - ( c502 + c503 + c221 * c161 + c29 * c494 + c503 + c502 + c238 * c151 + c18 * ( 21.2694462108661923 * ( c504 + c505 + c227 * c158 + c26 * ( c226 * c260 + c82 * c21 * ( c82 * c506 + c225 * c260)  + c218 * c265 + c88 * c490)  + c505 + c504 + c235 * c154 + c22 * (  - 1.0080249996899878 * ( c228 * c271 + c93 * 2 * ( c93 * c157 + c25 * c271 + c94 * c156 + c24 * c272)  + c233 * c267 + c90 * 1.4880583323442535 * ( c507 + c508 + c206 * c155 + c23 * c481 + c508 + c507 + c232 * c143 + c9 * ( c489 / c91 - ( c268 * c217)  / c231 - ( ( c81 * 2 * c270 + c229 * c259)  / c231 - ( c509 * c230)  / c468) ) ) ) ) )  + c510 + c511 + c218 * c160 + c28 * c490 + c511 + c510 + c237 * c150 + c17 * ( -0.463292766 * c501 + c512 + c513 + c218 * c159 + c27 * c490 + c513 + c512 + c236 * c150 + c17 * 8.1289152 * c490) ) )  / 15.) ) ) ) )  / 9. : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? ( 0.9305257363491 * ( c63 * c394 + c2 * 8. * ( 1.0161144 * (  - ( c242 * c260 + c82 * c514 + c260 * c242 + c64 * c525) )  + c163 * c262 + c84 * c393 + c262 * c163 + c31 * c527 + c151 * c278 + c100 * c380 + c278 * c151 + c18 * ( c162 * c262 + c84 * c392 + c262 * c162 + c30 * c527 + c151 * c277 + c99 * c380 + c277 * c151 + c18 * ( -0.386077305e-1 * c528 - ( c161 * c262 + c84 * c391 + c262 * c161 + c29 * c527 + c151 * c276 + c98 * c380 + c276 * c151 + c18 * ( 21.2694462108661923 * ( c158 * c266 + c89 * c388 + c266 * c158 + c26 * ( c265 * c260 + c82 * c529 + c260 * c265 + c88 * c525)  + c154 * c273 + c95 * c383 + c273 * c154 + c22 * (  - 1.0080249996899878 * ( c267 * c271 + c93 * c530 + c271 * c267 + c90 * 1.4880583323442535 * ( c155 * c250 + c73 * c385 + c250 * c155 + c23 * c519 + c143 * c270 + c92 * c371 + c270 * c143 + c9 * ( c524 / c91 - c531 / c231 - ( ( c81 * c532 + c531)  / c231 - ( c509 * c269)  / c468) ) ) ) ) )  + c160 * c260 + c82 * c390 + c260 * c160 + c28 * c525 + c150 * c275 + c97 * c379 + c275 * c150 + c17 * ( -0.463292766 * c528 + c159 * c260 + c82 * c389 + c260 * c159 + c27 * c525 + c150 * c274 + c96 * c379 + c274 * c150 + c17 * 8.1289152 * c525) ) )  / 15.) ) ) ) )  / 9. : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? ( 0.9305257363491 * ( c533 + c534 + c280 * c138 + c61 * c1 * c62 * c191 * std::pow(rhob, c426) + c534 + c533 + c327 * c102 + c33 * 8. * ( 1.0161144 * (  - ( c282 * c305 + c120 * (  - ( c120 * (  - c535 * c120)  + c281 * c305) )  + c305 * c282 + c103 * c554) )  + c555 + c556 + c308 * c137 + c60 * c558 + c556 + c555 + c326 * c122 + c48 * ( c559 + c560 + c308 * c136 + c59 * c558 + c560 + c559 + c325 * c122 + c48 * ( -0.386077305e-1 * c565 - ( c566 + c567 + c308 * c135 + c58 * c558 + c567 + c566 + c324 * c122 + c48 * ( 21.2694462108661923 * ( c568 + c569 + c313 * c132 + c55 * ( c312 * c305 + c120 * c21 * ( c120 * c87 * c570 * c120 + c311 * c305)  + c305 * c312 + c125 * c554)  + c569 + c568 + c321 * c126 + c51 * (  - 1.0080249996899878 * ( c314 * c319 + c130 * 2 * ( c130 * c131 + c54 * c319 + c131 * c130 + c53 * c320)  + c319 * c314 + c127 * 1.4880583323442535 * ( c571 + c572 + c293 * c129 + c52 * c544 + c572 + c571 + c318 * c111 + c39 * ( c553 / c128 - c573 / c317 - ( ( c119 * 2 * c318 + c573)  / c317 - ( 2 * c128 * c315 * c316)  / c574) ) ) ) ) )  + c575 + c576 + c305 * c134 + c57 * c554 + c576 + c575 + c323 * c120 + c47 * ( -0.463292766 * c565 + c577 + c578 + c305 * c133 + c56 * c554 + c578 + c577 + c322 * c120 + c47 * 8.1289152 * c554) ) )  / 15.) ) ) ) )  / 9. : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? ( 0.9305257363491 * ( c579 + c280 * c190 + c579 + c33 * 8. * ( 1.0161144 * (  - ( c282 * c346 + c120 * (  - ( c120 * c580 + c281 * c346) )  + c305 * c328 + c103 * c596) )  + c597 + c598 + c308 * c189 + c60 * c600 + c598 + c597 + c326 * c177 + c48 * ( c601 + c602 + c308 * c188 + c59 * c600 + c602 + c601 + c325 * c177 + c48 * ( -0.386077305e-1 * c607 - ( c608 + c609 + c308 * c187 + c58 * c600 + c609 + c608 + c324 * c177 + c48 * ( 21.2694462108661923 * ( c610 + c611 + c313 * c184 + c55 * ( c312 * c346 + c120 * c21 * ( c120 * c612 + c311 * c346)  + c305 * c351 + c125 * c596)  + c611 + c610 + c321 * c180 + c51 * (  - 1.0080249996899878 * ( c314 * c357 + c130 * 2 * ( c130 * c183 + c54 * c357 + c131 * c182 + c53 * c358)  + c319 * c353 + c127 * 1.4880583323442535 * ( c613 + c614 + c293 * c181 + c52 * c587 + c614 + c613 + c318 * c169 + c39 * ( c595 / c128 - ( c354 * c304)  / c317 - ( ( c119 * 2 * c356 + c315 * c345)  / c317 - ( c615 * c316)  / c574) ) ) ) ) )  + c616 + c617 + c305 * c186 + c57 * c596 + c617 + c616 + c323 * c176 + c47 * ( -0.463292766 * c607 + c618 + c619 + c305 * c185 + c56 * c596 + c619 + c618 + c322 * c176 + c47 * 8.1289152 * c596) ) )  / 15.) ) ) ) )  / 9. : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? ( 0.9305257363491 * ( c102 * c423 + c33 * 8. * ( 1.0161144 * (  - ( c328 * c346 + c120 * c620 + c346 * c328 + c103 * c631) )  + c189 * c348 + c122 * c422 + c348 * c189 + c60 * c633 + c177 * c364 + c137 * c409 + c364 * c177 + c48 * ( c188 * c348 + c122 * c421 + c348 * c188 + c59 * c633 + c177 * c363 + c136 * c409 + c363 * c177 + c48 * ( -0.386077305e-1 * c634 - ( c187 * c348 + c122 * c420 + c348 * c187 + c58 * c633 + c177 * c362 + c135 * c409 + c362 * c177 + c48 * ( 21.2694462108661923 * ( c184 * c352 + c126 * c417 + c352 * c184 + c55 * ( c351 * c346 + c120 * c635 + c346 * c351 + c125 * c631)  + c180 * c359 + c132 * c412 + c359 * c180 + c51 * (  - 1.0080249996899878 * ( c353 * c357 + c130 * c636 + c357 * c353 + c127 * 1.4880583323442535 * ( c181 * c336 + c111 * c414 + c336 * c181 + c52 * c625 + c169 * c356 + c129 * c400 + c356 * c169 + c39 * ( c630 / c128 - c637 / c317 - ( ( c119 * c638 + c637)  / c317 - ( c615 * c355)  / c574) ) ) ) ) )  + c186 * c346 + c120 * c419 + c346 * c186 + c57 * c631 + c176 * c361 + c134 * c408 + c361 * c176 + c47 * ( -0.463292766 * c634 + c185 * c346 + c120 * c418 + c346 * c185 + c56 * c631 + c176 * c360 + c133 * c408 + c360 * c176 + c47 * 8.1289152 * c631) ) )  / 15.) ) ) ) )  / 9. : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? ( 0.9305257363491 * c2 * 8. * ( 1.0161144 * (  - ( c242 * c379 + c150 * c514 + c379 * c242 + c64 * c651) )  + c652 + c653 + c380 * c163 + c31 * c654 + c653 + c652 + c393 * c151 + c18 * ( c655 + c656 + c380 * c162 + c30 * c654 + c656 + c655 + c392 * c151 + c18 * ( -0.386077305e-1 * c661 - ( c662 + c663 + c380 * c161 + c29 * c654 + c663 + c662 + c391 * c151 + c18 * ( 21.2694462108661923 * ( c664 + c665 + c383 * c158 + c26 * ( c265 * c379 + c150 * c529 + c379 * c265 + c88 * c651)  + c665 + c664 + c388 * c154 + c22 * (  - 1.0080249996899878 * ( c267 * c386 + c156 * c530 + c386 * c267 + c90 * 1.4880583323442535 * ( c666 + c667 + c371 * c155 + c23 * c643 + c667 + c666 + c385 * c143 + c9 * ( c650 / c91 - c668 / c231 - ( ( c149 * c532 + c668)  / c231 - ( c509 * c384)  / c468) ) ) ) ) )  + c669 + c670 + c379 * c160 + c28 * c651 + c670 + c669 + c390 * c150 + c17 * ( -0.463292766 * c661 + c671 + c672 + c379 * c159 + c27 * c651 + c672 + c671 + c389 * c150 + c17 * 8.1289152 * c651) ) )  / 15.) ) ) )  / 9. : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? ( 0.9305257363491 * c33 * 8. * ( 1.0161144 * (  - ( c328 * c408 + c176 * c620 + c408 * c328 + c103 * c685) )  + c686 + c687 + c409 * c189 + c60 * c688 + c687 + c686 + c422 * c177 + c48 * ( c689 + c690 + c409 * c188 + c59 * c688 + c690 + c689 + c421 * c177 + c48 * ( -0.386077305e-1 * c695 - ( c696 + c697 + c409 * c187 + c58 * c688 + c697 + c696 + c420 * c177 + c48 * ( 21.2694462108661923 * ( c698 + c699 + c412 * c184 + c55 * ( c351 * c408 + c176 * c635 + c408 * c351 + c125 * c685)  + c699 + c698 + c417 * c180 + c51 * (  - 1.0080249996899878 * ( c353 * c415 + c182 * c636 + c415 * c353 + c127 * 1.4880583323442535 * ( c700 + c701 + c400 * c181 + c52 * c677 + c701 + c700 + c414 * c169 + c39 * ( c684 / c128 - c702 / c317 - ( ( c175 * c638 + c702)  / c317 - ( c615 * c413)  / c574) ) ) ) ) )  + c703 + c704 + c408 * c186 + c57 * c685 + c704 + c703 + c419 * c176 + c47 * ( -0.463292766 * c695 + c705 + c706 + c408 * c185 + c56 * c685 + c706 + c705 + c418 * c176 + c47 * 8.1289152 * c685) ) )  / 15.) ) ) )  / 9. : 0.);


            return result;
        }
    }
}

