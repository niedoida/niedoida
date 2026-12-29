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

            const double c1 = std::pow(rhoa, 1.33333333333333333333);
            const double c2 = std::pow(rhoa, -2.66666666666666666666);
            const double c3 = 0.016455307846020557507 * gammaaa * c2;
            const double c4 = std::sqrt(c3);
            const double c5 = std::exp(c4 - 8.572844);
            const double c6 = c4 - std::log1p(c5);
            const double c7 = (c3 >= 1 ? (c3 >= 225 ? 73.493654248336 : std::pow(c6, 2)) : c3);
            const double c8 = std::pow(c7, 2);
            const double c9 = 0.0410834 * c7 + 0.00979681;
            const double c10 = std::sqrt(c7 + eps_gamma);
            const double c11 = 0.187440 * c8 + 0.00120824 * c8 * c10 + 0.0347188 * std::pow(c7, 3) + 1.;
            const double c12 = std::pow(c11, -1);
            const double c13 = c9 * c12;
            const double c14 = c8 * c13;
            const double c15 = c14 + 0.57786348;
            const double c16 = std::pow(c15, -1);
            const double c17 = 6.47538706127717090234 * c7 * c13 + 0.47965830362700336707;
            const double c18 = c7 * c17 + 1.;
            const double c19 = std::pow(c15, 3.5);
            const double c20 = std::sqrt(c13);
            const double c21 = 1.48805833234425353209 * c7 * c20;
            const double c22 = erfcx(c21);
            const double c23 = 1. - 1.0080249996899878474759 * c22;
            const double c24 = 8.1289152 * c15 - 1.48683344;
            const double c25 = -0.463292766 * c18 + c15 * c24;
            const double c26 = 0.066666666666666666666 * ( 21.26944621086619232757 * c19 * c23 + c15 * c25) ;
            const double c27 = -0.0386077305 * c18 - c16 * c26;
            const double c28 = c16 * c27 - 0.18585418;
            const double c29 = 0.88888888888888888888 * ( 1.0161144 * wpbeh_moment(0, c14) + c16 * c28) ;
            const double c30 = std::pow(rhob, 1.33333333333333333333);
            const double c31 = std::pow(rhob, -2.66666666666666666666);
            const double c32 = 0.016455307846020557507 * gammabb * c31;
            const double c33 = std::sqrt(c32);
            const double c34 = std::exp(c33 - 8.572844);
            const double c35 = c33 - std::log1p(c34);
            const double c36 = (c32 >= 1 ? (c32 >= 225 ? 73.493654248336 : std::pow(c35, 2)) : c32);
            const double c37 = std::pow(c36, 2);
            const double c38 = 0.0410834 * c36 + 0.00979681;
            const double c39 = std::sqrt(c36 + eps_gamma);
            const double c40 = 0.187440 * c37 + 0.00120824 * c37 * c39 + 0.0347188 * std::pow(c36, 3) + 1.;
            const double c41 = std::pow(c40, -1);
            const double c42 = c38 * c41;
            const double c43 = c37 * c42;
            const double c44 = c43 + 0.57786348;
            const double c45 = std::pow(c44, -1);
            const double c46 = 6.47538706127717090234 * c36 * c42 + 0.47965830362700336707;
            const double c47 = c36 * c46 + 1.;
            const double c48 = std::pow(c44, 3.5);
            const double c49 = std::sqrt(c42);
            const double c50 = 1.48805833234425353209 * c36 * c49;
            const double c51 = erfcx(c50);
            const double c52 = 1. - 1.0080249996899878474759 * c51;
            const double c53 = 8.1289152 * c44 - 1.48683344;
            const double c54 = -0.463292766 * c47 + c44 * c53;
            const double c55 = 0.066666666666666666666 * ( 21.26944621086619232757 * c48 * c52 + c44 * c54) ;
            const double c56 = -0.0386077305 * c47 - c45 * c55;
            const double c57 = c45 * c56 - 0.18585418;
            const double c58 = 0.88888888888888888888 * ( 1.0161144 * wpbeh_moment(0, c43) + c45 * c57) ;
            result.e = (rhoa >= eps ? 0.930525736349100025 * c1 * c29 : 0.) + (rhob >= eps ? 0.930525736349100025 * c30 * c58 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c59 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c60 = wpbeh_moment(2, c14);
            const double c61 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c62 = 0.016455307846020557507 * gammaaa * c61;
            const double c63 = 2. * c4;
            const double c64 = c62 / c63;
            const double c65 = c5 * c64;
            const double c66 = c5 + 1.;
            const double c67 = c64 - c65 / c66;
            const double c68 = (c3 >= 1 ? (c3 >= 225 ? 0. : 2. * c6 * c67) : c62);
            const double c69 = 2. * c7 * c68;
            const double c70 = 0.0410834 * c68;
            const double c71 = std::pow(c11, -2);
            const double c72 = 2. * c10;
            const double c73 = c68 / c72;
            const double c74 = 0.18744 * c69 + 0.00120824 * ( c10 * c69 + c8 * c73)  + 0.0347188 * 3. * c8 * c68;
            const double c75 =  - c71 * c74;
            const double c76 = c12 * c70 + c9 * c75;
            const double c77 = c13 * c69 + c8 * c76;
            const double c78 = std::pow(c15, -2);
            const double c79 =  - c78 * c77;
            const double c80 = 6.47538706127717090234 * ( c13 * c68 + c7 * c76) ;
            const double c81 = c17 * c68 + c7 * c80;
            const double c82 = std::pow(c15, 2.5);
            const double c83 = 3.5 * c82 * c77;
            const double c84 = 2. * c21 * c22 - 1.1283791670955125738961;
            const double c85 = 2. * c20;
            const double c86 = c76 / c85;
            const double c87 = 1.48805833234425353209 * ( c20 * c68 + c7 * c86) ;
            const double c88 = c84 * c87;
            const double c89 =  - 1.00802499968998784747 * c88;
            const double c90 = 8.1289152 * c77;
            const double c91 = -0.463292766 * c81 + c24 * c77 + c15 * c90;
            const double c92 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c23 * c83 + c19 * c89)  + c25 * c77 + c15 * c91) ;
            const double c93 = -0.0386077305 * c81 - ( c26 * c79 + c16 * c92) ;
            const double c94 = c27 * c79 + c16 * c93;
            const double c95 = 0.88888888888888888888 * ( 1.0161144 * (  - c60 * c77)  + c28 * c79 + c16 * c94) ;
            const double c96 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c97 = wpbeh_moment(2, c43);
            const double c98 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c99 = 0.016455307846020557507 * gammabb * c98;
            const double c100 = 2. * c33;
            const double c101 = c99 / c100;
            const double c102 = c34 * c101;
            const double c103 = c34 + 1.;
            const double c104 = c101 - c102 / c103;
            const double c105 = (c32 >= 1 ? (c32 >= 225 ? 0. : 2. * c35 * c104) : c99);
            const double c106 = 2. * c36 * c105;
            const double c107 = 0.0410834 * c105;
            const double c108 = std::pow(c40, -2);
            const double c109 = 2. * c39;
            const double c110 = c105 / c109;
            const double c111 = 0.18744 * c106 + 0.00120824 * ( c39 * c106 + c37 * c110)  + 0.0347188 * 3. * c37 * c105;
            const double c112 =  - c108 * c111;
            const double c113 = c41 * c107 + c38 * c112;
            const double c114 = c42 * c106 + c37 * c113;
            const double c115 = std::pow(c44, -2);
            const double c116 =  - c115 * c114;
            const double c117 = 6.47538706127717090234 * ( c42 * c105 + c36 * c113) ;
            const double c118 = c46 * c105 + c36 * c117;
            const double c119 = std::pow(c44, 2.5);
            const double c120 = 3.5 * c119 * c114;
            const double c121 = 2. * c50 * c51 - 1.1283791670955125738961;
            const double c122 = 2. * c49;
            const double c123 = c113 / c122;
            const double c124 = 1.48805833234425353209 * ( c49 * c105 + c36 * c123) ;
            const double c125 = c121 * c124;
            const double c126 =  - 1.00802499968998784747 * c125;
            const double c127 = 8.1289152 * c114;
            const double c128 = -0.463292766 * c118 + c53 * c114 + c44 * c127;
            const double c129 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c52 * c120 + c48 * c126)  + c54 * c114 + c44 * c128) ;
            const double c130 = -0.0386077305 * c118 - ( c55 * c116 + c45 * c129) ;
            const double c131 = c56 * c116 + c45 * c130;
            const double c132 = 0.88888888888888888888 * ( 1.0161144 * (  - c97 * c114)  + c57 * c116 + c45 * c131) ;
            const double c133 = 0.016455307846020557507 * c2;
            const double c134 = c133 / c63;
            const double c135 = c5 * c134;
            const double c136 = c134 - c135 / c66;
            const double c137 = (c3 >= 1 ? (c3 >= 225 ? 0. : 2. * c6 * c136) : c133);
            const double c138 = 2. * c7 * c137;
            const double c139 = 0.0410834 * c137;
            const double c140 = c137 / c72;
            const double c141 = 0.18744 * c138 + 0.00120824 * ( c10 * c138 + c8 * c140)  + 0.0347188 * 3. * c8 * c137;
            const double c142 =  - c71 * c141;
            const double c143 = c12 * c139 + c9 * c142;
            const double c144 = c13 * c138 + c8 * c143;
            const double c145 =  - c78 * c144;
            const double c146 = 6.47538706127717090234 * ( c13 * c137 + c7 * c143) ;
            const double c147 = c17 * c137 + c7 * c146;
            const double c148 = 3.5 * c82 * c144;
            const double c149 = c143 / c85;
            const double c150 = 1.48805833234425353209 * ( c20 * c137 + c7 * c149) ;
            const double c151 = c84 * c150;
            const double c152 =  - 1.00802499968998784747 * c151;
            const double c153 = 8.1289152 * c144;
            const double c154 = -0.463292766 * c147 + c24 * c144 + c15 * c153;
            const double c155 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c23 * c148 + c19 * c152)  + c25 * c144 + c15 * c154) ;
            const double c156 = -0.0386077305 * c147 - ( c26 * c145 + c16 * c155) ;
            const double c157 = c27 * c145 + c16 * c156;
            const double c158 = 0.88888888888888888888 * ( 1.0161144 * (  - c60 * c144)  + c28 * c145 + c16 * c157) ;
            const double c159 = 0.016455307846020557507 * c31;
            const double c160 = c159 / c100;
            const double c161 = c34 * c160;
            const double c162 = c160 - c161 / c103;
            const double c163 = (c32 >= 1 ? (c32 >= 225 ? 0. : 2. * c35 * c162) : c159);
            const double c164 = 2. * c36 * c163;
            const double c165 = 0.0410834 * c163;
            const double c166 = c163 / c109;
            const double c167 = 0.18744 * c164 + 0.00120824 * ( c39 * c164 + c37 * c166)  + 0.0347188 * 3. * c37 * c163;
            const double c168 =  - c108 * c167;
            const double c169 = c41 * c165 + c38 * c168;
            const double c170 = c42 * c164 + c37 * c169;
            const double c171 =  - c115 * c170;
            const double c172 = 6.47538706127717090234 * ( c42 * c163 + c36 * c169) ;
            const double c173 = c46 * c163 + c36 * c172;
            const double c174 = 3.5 * c119 * c170;
            const double c175 = c169 / c122;
            const double c176 = 1.48805833234425353209 * ( c49 * c163 + c36 * c175) ;
            const double c177 = c121 * c176;
            const double c178 =  - 1.00802499968998784747 * c177;
            const double c179 = 8.1289152 * c170;
            const double c180 = -0.463292766 * c173 + c53 * c170 + c44 * c179;
            const double c181 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c52 * c174 + c48 * c178)  + c54 * c170 + c44 * c180) ;
            const double c182 = -0.0386077305 * c173 - ( c55 * c171 + c45 * c181) ;
            const double c183 = c56 * c171 + c45 * c182;
            const double c184 = 0.88888888888888888888 * ( 1.0161144 * (  - c97 * c170)  + c57 * c171 + c45 * c183) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? 0.930525736349100025 * ( c29 * c59 + c1 * c95)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? 0.930525736349100025 * ( c58 * c96 + c30 * c132)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? 0.930525736349100025 * c1 * c158 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? 0.930525736349100025 * c30 * c184 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c185 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c186 = wpbeh_moment(4, c14);
            const double c187 =  - c186 * c77;
            const double c188 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c189 = 0.016455307846020557507 * gammaaa * c188;
            const double c190 = 2. * c64;
            const double c191 = c190 * c62;
            const double c192 = std::pow(c63, 2);
            const double c193 = c189 / c63 - c191 / c192;
            const double c194 = c64 * c65 + c5 * c193;
            const double c195 = std::pow(c65, 2);
            const double c196 = std::pow(c66, 2);
            const double c197 = c193 - ( c194 / c66 - c195 / c196) ;
            const double c198 = (c3 >= 1 ? (c3 >= 225 ? 0. : 2. * ( std::pow(c67, 2) + c6 * c197) ) : c189);
            const double c199 = 2. * ( std::pow(c68, 2) + c7 * c198) ;
            const double c200 = 0.0410834 * c198;
            const double c201 = std::pow(c11, -3);
            const double c202 = -2. * c201 * c74;
            const double c203 = 2. * c73;
            const double c204 = c203 * c68;
            const double c205 = std::pow(c72, 2);
            const double c206 = c198 / c72 - c204 / c205;
            const double c207 = 0.18744 * c199 + 0.00120824 * ( c69 * c73 + c10 * c199 + c73 * c69 + c8 * c206)  + 0.0347188 * 3. * ( c68 * c69 + c8 * c198) ;
            const double c208 =  - ( c74 * c202 + c71 * c207) ;
            const double c209 = c70 * c75 + c12 * c200 + c75 * c70 + c9 * c208;
            const double c210 = c69 * c76 + c13 * c199 + c76 * c69 + c8 * c209;
            const double c211 = std::pow(c15, -3);
            const double c212 = -2. * c211 * c77;
            const double c213 =  - ( c77 * c212 + c78 * c210) ;
            const double c214 = 6.47538706127717090234 * ( c68 * c76 + c13 * c198 + c76 * c68 + c7 * c209) ;
            const double c215 = c68 * c80 + c17 * c198 + c80 * c68 + c7 * c214;
            const double c216 = std::pow(c15, 1.5);
            const double c217 = 2.5 * c216 * c77;
            const double c218 = 3.5 * ( c77 * c217 + c82 * c210) ;
            const double c219 = 2. * ( c22 * c87 + c21 * c88) ;
            const double c220 = 2. * c86;
            const double c221 = c220 * c76;
            const double c222 = std::pow(c85, 2);
            const double c223 = c209 / c85 - c221 / c222;
            const double c224 = 1.48805833234425353209 * ( c68 * c86 + c20 * c198 + c86 * c68 + c7 * c223) ;
            const double c225 = c87 * c219 + c84 * c224;
            const double c226 =  - 1.00802499968998784747 * c225;
            const double c227 = 8.1289152 * c210;
            const double c228 = -0.463292766 * c215 + c77 * c90 + c24 * c210 + c90 * c77 + c15 * c227;
            const double c229 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c83 * c89 + c23 * c218 + c89 * c83 + c19 * c226)  + c77 * c91 + c25 * c210 + c91 * c77 + c15 * c228) ;
            const double c230 = -0.0386077305 * c215 - ( c79 * c92 + c26 * c213 + c92 * c79 + c16 * c229) ;
            const double c231 = c79 * c93 + c27 * c213 + c93 * c79 + c16 * c230;
            const double c232 = 0.88888888888888888888 * ( 1.0161144 * (  - ( c77 * c187 + c60 * c210) )  + c79 * c94 + c28 * c213 + c94 * c79 + c16 * c231) ;
            const double c233 =  - c186 * c144;
            const double c234 = 0.016455307846020557507 * c61;
            const double c235 = 2. * c134;
            const double c236 = c235 * c62;
            const double c237 = c234 / c63 - c236 / c192;
            const double c238 = c64 * c135 + c5 * c237;
            const double c239 = c135 * c65;
            const double c240 = c237 - ( c238 / c66 - c239 / c196) ;
            const double c241 = (c3 >= 1 ? (c3 >= 225 ? 0. : 2. * ( c67 * c136 + c6 * c240) ) : c234);
            const double c242 = 2. * ( c68 * c137 + c7 * c241) ;
            const double c243 = 0.0410834 * c241;
            const double c244 = -2. * c201 * c141;
            const double c245 = 2. * c140;
            const double c246 = c245 * c68;
            const double c247 = c241 / c72 - c246 / c205;
            const double c248 = 0.18744 * c242 + 0.00120824 * ( c69 * c140 + c10 * c242 + c73 * c138 + c8 * c247)  + 0.0347188 * 3. * ( c68 * c138 + c8 * c241) ;
            const double c249 =  - ( c74 * c244 + c71 * c248) ;
            const double c250 = c70 * c142 + c12 * c243 + c75 * c139 + c9 * c249;
            const double c251 = c69 * c143 + c13 * c242 + c76 * c138 + c8 * c250;
            const double c252 = -2. * c211 * c144;
            const double c253 =  - ( c77 * c252 + c78 * c251) ;
            const double c254 = 6.47538706127717090234 * ( c68 * c143 + c13 * c241 + c76 * c137 + c7 * c250) ;
            const double c255 = c68 * c146 + c17 * c241 + c80 * c137 + c7 * c254;
            const double c256 = 2.5 * c216 * c144;
            const double c257 = 3.5 * ( c77 * c256 + c82 * c251) ;
            const double c258 = 2. * ( c22 * c150 + c21 * c151) ;
            const double c259 = 2. * c149;
            const double c260 = c259 * c76;
            const double c261 = c250 / c85 - c260 / c222;
            const double c262 = 1.48805833234425353209 * ( c68 * c149 + c20 * c241 + c86 * c137 + c7 * c261) ;
            const double c263 = c87 * c258 + c84 * c262;
            const double c264 =  - 1.00802499968998784747 * c263;
            const double c265 = 8.1289152 * c251;
            const double c266 = -0.463292766 * c255 + c77 * c153 + c24 * c251 + c90 * c144 + c15 * c265;
            const double c267 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c83 * c152 + c23 * c257 + c89 * c148 + c19 * c264)  + c77 * c154 + c25 * c251 + c91 * c144 + c15 * c266) ;
            const double c268 = -0.0386077305 * c255 - ( c79 * c155 + c26 * c253 + c92 * c145 + c16 * c267) ;
            const double c269 = c79 * c156 + c27 * c253 + c93 * c145 + c16 * c268;
            const double c270 = 0.88888888888888888888 * ( 1.0161144 * (  - ( c77 * c233 + c60 * c251) )  + c79 * c157 + c28 * c253 + c94 * c145 + c16 * c269) ;
            const double c271 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c272 = wpbeh_moment(4, c43);
            const double c273 =  - c272 * c114;
            const double c274 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c275 = 0.016455307846020557507 * gammabb * c274;
            const double c276 = 2. * c101;
            const double c277 = c276 * c99;
            const double c278 = std::pow(c100, 2);
            const double c279 = c275 / c100 - c277 / c278;
            const double c280 = c101 * c102 + c34 * c279;
            const double c281 = std::pow(c102, 2);
            const double c282 = std::pow(c103, 2);
            const double c283 = c279 - ( c280 / c103 - c281 / c282) ;
            const double c284 = (c32 >= 1 ? (c32 >= 225 ? 0. : 2. * ( std::pow(c104, 2) + c35 * c283) ) : c275);
            const double c285 = 2. * ( std::pow(c105, 2) + c36 * c284) ;
            const double c286 = 0.0410834 * c284;
            const double c287 = std::pow(c40, -3);
            const double c288 = -2. * c287 * c111;
            const double c289 = 2. * c110;
            const double c290 = c289 * c105;
            const double c291 = std::pow(c109, 2);
            const double c292 = c284 / c109 - c290 / c291;
            const double c293 = 0.18744 * c285 + 0.00120824 * ( c106 * c110 + c39 * c285 + c110 * c106 + c37 * c292)  + 0.0347188 * 3. * ( c105 * c106 + c37 * c284) ;
            const double c294 =  - ( c111 * c288 + c108 * c293) ;
            const double c295 = c107 * c112 + c41 * c286 + c112 * c107 + c38 * c294;
            const double c296 = c106 * c113 + c42 * c285 + c113 * c106 + c37 * c295;
            const double c297 = std::pow(c44, -3);
            const double c298 = -2. * c297 * c114;
            const double c299 =  - ( c114 * c298 + c115 * c296) ;
            const double c300 = 6.47538706127717090234 * ( c105 * c113 + c42 * c284 + c113 * c105 + c36 * c295) ;
            const double c301 = c105 * c117 + c46 * c284 + c117 * c105 + c36 * c300;
            const double c302 = std::pow(c44, 1.5);
            const double c303 = 2.5 * c302 * c114;
            const double c304 = 3.5 * ( c114 * c303 + c119 * c296) ;
            const double c305 = 2. * ( c51 * c124 + c50 * c125) ;
            const double c306 = 2. * c123;
            const double c307 = c306 * c113;
            const double c308 = std::pow(c122, 2);
            const double c309 = c295 / c122 - c307 / c308;
            const double c310 = 1.48805833234425353209 * ( c105 * c123 + c49 * c284 + c123 * c105 + c36 * c309) ;
            const double c311 = c124 * c305 + c121 * c310;
            const double c312 =  - 1.00802499968998784747 * c311;
            const double c313 = 8.1289152 * c296;
            const double c314 = -0.463292766 * c301 + c114 * c127 + c53 * c296 + c127 * c114 + c44 * c313;
            const double c315 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c120 * c126 + c52 * c304 + c126 * c120 + c48 * c312)  + c114 * c128 + c54 * c296 + c128 * c114 + c44 * c314) ;
            const double c316 = -0.0386077305 * c301 - ( c116 * c129 + c55 * c299 + c129 * c116 + c45 * c315) ;
            const double c317 = c116 * c130 + c56 * c299 + c130 * c116 + c45 * c316;
            const double c318 = 0.88888888888888888888 * ( 1.0161144 * (  - ( c114 * c273 + c97 * c296) )  + c116 * c131 + c57 * c299 + c131 * c116 + c45 * c317) ;
            const double c319 =  - c272 * c170;
            const double c320 = 0.016455307846020557507 * c98;
            const double c321 = 2. * c160;
            const double c322 = c321 * c99;
            const double c323 = c320 / c100 - c322 / c278;
            const double c324 = c101 * c161 + c34 * c323;
            const double c325 = c161 * c102;
            const double c326 = c323 - ( c324 / c103 - c325 / c282) ;
            const double c327 = (c32 >= 1 ? (c32 >= 225 ? 0. : 2. * ( c104 * c162 + c35 * c326) ) : c320);
            const double c328 = 2. * ( c105 * c163 + c36 * c327) ;
            const double c329 = 0.0410834 * c327;
            const double c330 = -2. * c287 * c167;
            const double c331 = 2. * c166;
            const double c332 = c331 * c105;
            const double c333 = c327 / c109 - c332 / c291;
            const double c334 = 0.18744 * c328 + 0.00120824 * ( c106 * c166 + c39 * c328 + c110 * c164 + c37 * c333)  + 0.0347188 * 3. * ( c105 * c164 + c37 * c327) ;
            const double c335 =  - ( c111 * c330 + c108 * c334) ;
            const double c336 = c107 * c168 + c41 * c329 + c112 * c165 + c38 * c335;
            const double c337 = c106 * c169 + c42 * c328 + c113 * c164 + c37 * c336;
            const double c338 = -2. * c297 * c170;
            const double c339 =  - ( c114 * c338 + c115 * c337) ;
            const double c340 = 6.47538706127717090234 * ( c105 * c169 + c42 * c327 + c113 * c163 + c36 * c336) ;
            const double c341 = c105 * c172 + c46 * c327 + c117 * c163 + c36 * c340;
            const double c342 = 2.5 * c302 * c170;
            const double c343 = 3.5 * ( c114 * c342 + c119 * c337) ;
            const double c344 = 2. * ( c51 * c176 + c50 * c177) ;
            const double c345 = 2. * c175;
            const double c346 = c345 * c113;
            const double c347 = c336 / c122 - c346 / c308;
            const double c348 = 1.48805833234425353209 * ( c105 * c175 + c49 * c327 + c123 * c163 + c36 * c347) ;
            const double c349 = c124 * c344 + c121 * c348;
            const double c350 =  - 1.00802499968998784747 * c349;
            const double c351 = 8.1289152 * c337;
            const double c352 = -0.463292766 * c341 + c114 * c179 + c53 * c337 + c127 * c170 + c44 * c351;
            const double c353 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c120 * c178 + c52 * c343 + c126 * c174 + c48 * c350)  + c114 * c180 + c54 * c337 + c128 * c170 + c44 * c352) ;
            const double c354 = -0.0386077305 * c341 - ( c116 * c181 + c55 * c339 + c129 * c171 + c45 * c353) ;
            const double c355 = c116 * c182 + c56 * c339 + c130 * c171 + c45 * c354;
            const double c356 = 0.88888888888888888888 * ( 1.0161144 * (  - ( c114 * c319 + c97 * c337) )  + c116 * c183 + c57 * c339 + c131 * c171 + c45 * c355) ;
            const double c357 =  - c235 * c133;
            const double c358 = c357 / c192;
            const double c359 = c134 * c135 + c5 * c358;
            const double c360 = std::pow(c135, 2);
            const double c361 = c358 - ( c359 / c66 - c360 / c196) ;
            const double c362 = (c3 >= 1 ? (c3 >= 225 ? 0. : 2. * ( std::pow(c136, 2) + c6 * c361) ) : 0.);
            const double c363 = 2. * ( std::pow(c137, 2) + c7 * c362) ;
            const double c364 = 0.0410834 * c362;
            const double c365 = c245 * c137;
            const double c366 = c362 / c72 - c365 / c205;
            const double c367 = 0.18744 * c363 + 0.00120824 * ( c138 * c140 + c10 * c363 + c140 * c138 + c8 * c366)  + 0.0347188 * 3. * ( c137 * c138 + c8 * c362) ;
            const double c368 =  - ( c141 * c244 + c71 * c367) ;
            const double c369 = c139 * c142 + c12 * c364 + c142 * c139 + c9 * c368;
            const double c370 = c138 * c143 + c13 * c363 + c143 * c138 + c8 * c369;
            const double c371 =  - ( c144 * c252 + c78 * c370) ;
            const double c372 = 6.47538706127717090234 * ( c137 * c143 + c13 * c362 + c143 * c137 + c7 * c369) ;
            const double c373 = c137 * c146 + c17 * c362 + c146 * c137 + c7 * c372;
            const double c374 = 3.5 * ( c144 * c256 + c82 * c370) ;
            const double c375 = c259 * c143;
            const double c376 = c369 / c85 - c375 / c222;
            const double c377 = 1.48805833234425353209 * ( c137 * c149 + c20 * c362 + c149 * c137 + c7 * c376) ;
            const double c378 = c150 * c258 + c84 * c377;
            const double c379 =  - 1.00802499968998784747 * c378;
            const double c380 = 8.1289152 * c370;
            const double c381 = -0.463292766 * c373 + c144 * c153 + c24 * c370 + c153 * c144 + c15 * c380;
            const double c382 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c148 * c152 + c23 * c374 + c152 * c148 + c19 * c379)  + c144 * c154 + c25 * c370 + c154 * c144 + c15 * c381) ;
            const double c383 = -0.0386077305 * c373 - ( c145 * c155 + c26 * c371 + c155 * c145 + c16 * c382) ;
            const double c384 = c145 * c156 + c27 * c371 + c156 * c145 + c16 * c383;
            const double c385 = 0.88888888888888888888 * ( 1.0161144 * (  - ( c144 * c233 + c60 * c370) )  + c145 * c157 + c28 * c371 + c157 * c145 + c16 * c384) ;
            const double c386 =  - c321 * c159;
            const double c387 = c386 / c278;
            const double c388 = c160 * c161 + c34 * c387;
            const double c389 = std::pow(c161, 2);
            const double c390 = c387 - ( c388 / c103 - c389 / c282) ;
            const double c391 = (c32 >= 1 ? (c32 >= 225 ? 0. : 2. * ( std::pow(c162, 2) + c35 * c390) ) : 0.);
            const double c392 = 2. * ( std::pow(c163, 2) + c36 * c391) ;
            const double c393 = 0.0410834 * c391;
            const double c394 = c331 * c163;
            const double c395 = c391 / c109 - c394 / c291;
            const double c396 = 0.18744 * c392 + 0.00120824 * ( c164 * c166 + c39 * c392 + c166 * c164 + c37 * c395)  + 0.0347188 * 3. * ( c163 * c164 + c37 * c391) ;
            const double c397 =  - ( c167 * c330 + c108 * c396) ;
            const double c398 = c165 * c168 + c41 * c393 + c168 * c165 + c38 * c397;
            const double c399 = c164 * c169 + c42 * c392 + c169 * c164 + c37 * c398;
            const double c400 =  - ( c170 * c338 + c115 * c399) ;
            const double c401 = 6.47538706127717090234 * ( c163 * c169 + c42 * c391 + c169 * c163 + c36 * c398) ;
            const double c402 = c163 * c172 + c46 * c391 + c172 * c163 + c36 * c401;
            const double c403 = 3.5 * ( c170 * c342 + c119 * c399) ;
            const double c404 = c345 * c169;
            const double c405 = c398 / c122 - c404 / c308;
            const double c406 = 1.48805833234425353209 * ( c163 * c175 + c49 * c391 + c175 * c163 + c36 * c405) ;
            const double c407 = c176 * c344 + c121 * c406;
            const double c408 =  - 1.00802499968998784747 * c407;
            const double c409 = 8.1289152 * c399;
            const double c410 = -0.463292766 * c402 + c170 * c179 + c53 * c399 + c179 * c170 + c44 * c409;
            const double c411 = 0.066666666666666666666 * ( 21.26944621086619232757 * ( c174 * c178 + c52 * c403 + c178 * c174 + c48 * c408)  + c170 * c180 + c54 * c399 + c180 * c170 + c44 * c410) ;
            const double c412 = -0.0386077305 * c402 - ( c171 * c181 + c55 * c400 + c181 * c171 + c45 * c411) ;
            const double c413 = c171 * c182 + c56 * c400 + c182 * c171 + c45 * c412;
            const double c414 = 0.88888888888888888888 * ( 1.0161144 * (  - ( c170 * c319 + c97 * c399) )  + c171 * c183 + c57 * c400 + c183 * c171 + c45 * c413) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? 0.930525736349100025 * ( c59 * c95 + c29 * c185 + c95 * c59 + c1 * c232)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? 0.930525736349100025 * ( c59 * c158 + c1 * c270)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? 0.930525736349100025 * ( c96 * c132 + c58 * c271 + c132 * c96 + c30 * c318)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? 0.930525736349100025 * ( c96 * c184 + c30 * c356)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? 0.930525736349100025 * c1 * c385 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? 0.930525736349100025 * c30 * c414 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c415 = c95 * c185;
            const double c416 = c59 * c232;
            const double c417 = wpbeh_moment(6, c14);
            const double c418 = c76 * c199;
            const double c419 = c69 * c209;
            const double c420 = 0.016455307846020557507 * gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666);
            const double c421 = c190 * c189;
            const double c422 = std::pow(c192, 2);
            const double c423 = c420 / c63 - c421 / c192 - ( ( c62 * 2. * c193 + c421)  / c192 - ( 2. * c63 * c190 * c191)  / c422) ;
            const double c424 = c65 * c194;
            const double c425 = std::pow(c196, 2);
            const double c426 = (c3 >= 1 ? (c3 >= 225 ? 0. : 2. * ( 2. * c67 * c197 + c197 * c67 + c6 * ( c423 - ( ( c65 * c193 + c64 * c194 + c193 * c65 + c5 * c423)  / c66 - c424 / c196 - ( ( 2. * c424)  / c196 - ( 2. * c66 * c65 * c195)  / c425) ) ) ) ) : c420);
            const double c427 = 2. * ( 2. * c68 * c198 + c198 * c68 + c7 * c426) ;
            const double c428 = c75 * c200;
            const double c429 = c70 * c208;
            const double c430 = std::pow(c11, -4);
            const double c431 = c73 * c199;
            const double c432 = c69 * c206;
            const double c433 = c203 * c198;
            const double c434 = std::pow(c205, 2);
            const double c435 = c428 + c429 + c200 * c75 + c12 * 0.0410834 * c426 + c429 + c428 + c208 * c70 + c9 * (  - ( c202 * c207 + c74 * -2. * ( c74 * -3. * c430 * c74 + c201 * c207)  + c207 * c202 + c71 * ( 0.18744 * c427 + 0.00120824 * ( c431 + c432 + c199 * c73 + c10 * c427 + c432 + c431 + c206 * c69 + c8 * ( c426 / c72 - c433 / c205 - ( ( c68 * 2. * c206 + c433)  / c205 - ( 2. * c72 * c203 * c204)  / c434) ) )  + 0.0347188 * 3. * ( c69 * c198 + c68 * c199 + c198 * c69 + c8 * c426) ) ) ) ;
            const double c436 = c418 + c419 + c199 * c76 + c13 * c427 + c419 + c418 + c209 * c69 + c8 * c435;
            const double c437 = c94 * c213;
            const double c438 = c79 * c231;
            const double c439 = std::pow(c15, -4);
            const double c440 =  - ( c212 * c210 + c77 * -2. * ( c77 * -3. * c439 * c77 + c211 * c210)  + c210 * c212 + c78 * c436) ;
            const double c441 = c93 * c213;
            const double c442 = c79 * c230;
            const double c443 = c80 * c198;
            const double c444 = c68 * c214;
            const double c445 = c76 * c198;
            const double c446 = c68 * c209;
            const double c447 = c443 + c444 + c198 * c80 + c17 * c426 + c444 + c443 + c214 * c68 + c7 * 6.47538706127717090234 * ( c445 + c446 + c198 * c76 + c13 * c426 + c446 + c445 + c209 * c68 + c7 * c435) ;
            const double c448 = c92 * c213;
            const double c449 = c79 * c229;
            const double c450 = c89 * c218;
            const double c451 = c83 * c226;
            const double c452 = std::sqrt(c15);
            const double c453 = c86 * c198;
            const double c454 = c68 * c223;
            const double c455 = c220 * c209;
            const double c456 = std::pow(c222, 2);
            const double c457 = c91 * c210;
            const double c458 = c77 * c228;
            const double c459 = c90 * c210;
            const double c460 = c77 * c227;
            const double c461 = c59 * c270;
            const double c462 =  - c417 * c144;
            const double c463 = c76 * c242;
            const double c464 = c69 * c250;
            const double c465 = 0.016455307846020557507 * c188;
            const double c466 = 2. * c63 * c235;
            const double c467 = c465 / c63 - ( c235 * c189)  / c192 - ( ( c62 * 2. * c237 + c190 * c234)  / c192 - ( c466 * c191)  / c422) ;
            const double c468 = 2. * c66 * c135;
            const double c469 = (c3 >= 1 ? (c3 >= 225 ? 0. : 2. * ( 2. * c67 * c240 + c197 * c136 + c6 * ( c467 - ( ( c65 * c237 + c64 * c238 + c193 * c135 + c5 * c467)  / c66 - ( c135 * c194)  / c196 - ( ( 2. * c65 * c238)  / c196 - ( c468 * c195)  / c425) ) ) ) ) : c465);
            const double c470 = 2. * ( 2. * c68 * c241 + c198 * c137 + c7 * c469) ;
            const double c471 = c75 * c243;
            const double c472 = c70 * c249;
            const double c473 = -3. * c430 * c141;
            const double c474 = c73 * c242;
            const double c475 = c69 * c247;
            const double c476 = 2. * c72 * c245;
            const double c477 = c471 + c472 + c200 * c142 + c12 * 0.0410834 * c469 + c472 + c471 + c208 * c139 + c9 * (  - ( c202 * c248 + c74 * -2. * ( c74 * c473 + c201 * c248)  + c207 * c244 + c71 * ( 0.18744 * c470 + 0.00120824 * ( c474 + c475 + c199 * c140 + c10 * c470 + c475 + c474 + c206 * c138 + c8 * ( c469 / c72 - ( c245 * c198)  / c205 - ( ( c68 * 2. * c247 + c203 * c241)  / c205 - ( c476 * c204)  / c434) ) )  + 0.0347188 * 3. * ( c69 * c241 + c68 * c242 + c198 * c138 + c8 * c469) ) ) ) ;
            const double c478 = c463 + c464 + c199 * c143 + c13 * c470 + c464 + c463 + c209 * c138 + c8 * c477;
            const double c479 = c94 * c253;
            const double c480 = c79 * c269;
            const double c481 = -3. * c439 * c144;
            const double c482 =  - ( c212 * c251 + c77 * -2. * ( c77 * c481 + c211 * c251)  + c210 * c252 + c78 * c478) ;
            const double c483 = c93 * c253;
            const double c484 = c79 * c268;
            const double c485 = c80 * c241;
            const double c486 = c68 * c254;
            const double c487 = c76 * c241;
            const double c488 = c68 * c250;
            const double c489 = c485 + c486 + c198 * c146 + c17 * c469 + c486 + c485 + c214 * c137 + c7 * 6.47538706127717090234 * ( c487 + c488 + c198 * c143 + c13 * c469 + c488 + c487 + c209 * c137 + c7 * c477) ;
            const double c490 = c92 * c253;
            const double c491 = c79 * c267;
            const double c492 = c89 * c257;
            const double c493 = c83 * c264;
            const double c494 = 1.5 * c452 * c144;
            const double c495 = c86 * c241;
            const double c496 = c68 * c261;
            const double c497 = 2. * c85 * c259;
            const double c498 = c91 * c251;
            const double c499 = c77 * c266;
            const double c500 = c90 * c251;
            const double c501 = c77 * c265;
            const double c502 =  - ( c144 * c462 + c186 * c370) ;
            const double c503 = c235 * c234;
            const double c504 = 2. * c358;
            const double c505 = (  - c503)  / c192 - ( ( c62 * c504 + c503)  / c192 - ( c466 * c236)  / c422) ;
            const double c506 = c135 * c238;
            const double c507 = (c3 >= 1 ? (c3 >= 225 ? 0. : 2. * ( c136 * c240 + c67 * c361 + c240 * c136 + c6 * ( c505 - ( ( c135 * c237 + c64 * c359 + c237 * c135 + c5 * c505)  / c66 - c506 / c196 - ( ( c65 * c359 + c506)  / c196 - ( c468 * c239)  / c425) ) ) ) ) : 0.);
            const double c508 = 2. * ( c137 * c241 + c68 * c362 + c241 * c137 + c7 * c507) ;
            const double c509 = -2. * ( c141 * c473 + c201 * c367) ;
            const double c510 = c245 * c241;
            const double c511 = 2. * c366;
            const double c512 = c142 * c243 + c70 * c368 + c243 * c142 + c12 * 0.0410834 * c507 + c139 * c249 + c75 * c364 + c249 * c139 + c9 * (  - ( c244 * c248 + c74 * c509 + c248 * c244 + c71 * ( 0.18744 * c508 + 0.00120824 * ( c140 * c242 + c69 * c366 + c242 * c140 + c10 * c508 + c138 * c247 + c73 * c363 + c247 * c138 + c8 * ( c507 / c72 - c510 / c205 - ( ( c68 * c511 + c510)  / c205 - ( c476 * c246)  / c434) ) )  + 0.0347188 * 3. * ( c138 * c241 + c68 * c363 + c241 * c138 + c8 * c507) ) ) ) ;
            const double c513 = c143 * c242 + c69 * c369 + c242 * c143 + c13 * c508 + c138 * c250 + c76 * c363 + c250 * c138 + c8 * c512;
            const double c514 = -2. * ( c144 * c481 + c211 * c370) ;
            const double c515 =  - ( c252 * c251 + c77 * c514 + c251 * c252 + c78 * c513) ;
            const double c516 = c146 * c241 + c68 * c372 + c241 * c146 + c17 * c507 + c137 * c254 + c80 * c362 + c254 * c137 + c7 * 6.47538706127717090234 * ( c143 * c241 + c68 * c369 + c241 * c143 + c13 * c507 + c137 * c250 + c76 * c362 + c250 * c137 + c7 * c512) ;
            const double c517 = 2.5 * ( c144 * c494 + c216 * c370) ;
            const double c518 = 2. * ( c150 * c151 + c22 * c377 + c151 * c150 + c21 * c378) ;
            const double c519 = c259 * c250;
            const double c520 = 2. * c376;
            const double c521 = c132 * c271;
            const double c522 = c96 * c318;
            const double c523 = wpbeh_moment(6, c43);
            const double c524 = c113 * c285;
            const double c525 = c106 * c295;
            const double c526 = 0.016455307846020557507 * gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666);
            const double c527 = c276 * c275;
            const double c528 = std::pow(c278, 2);
            const double c529 = c526 / c100 - c527 / c278 - ( ( c99 * 2. * c279 + c527)  / c278 - ( 2. * c100 * c276 * c277)  / c528) ;
            const double c530 = c102 * c280;
            const double c531 = std::pow(c282, 2);
            const double c532 = (c32 >= 1 ? (c32 >= 225 ? 0. : 2. * ( 2. * c104 * c283 + c283 * c104 + c35 * ( c529 - ( ( c102 * c279 + c101 * c280 + c279 * c102 + c34 * c529)  / c103 - c530 / c282 - ( ( 2. * c530)  / c282 - ( 2. * c103 * c102 * c281)  / c531) ) ) ) ) : c526);
            const double c533 = 2. * ( 2. * c105 * c284 + c284 * c105 + c36 * c532) ;
            const double c534 = c112 * c286;
            const double c535 = c107 * c294;
            const double c536 = std::pow(c40, -4);
            const double c537 = c110 * c285;
            const double c538 = c106 * c292;
            const double c539 = c289 * c284;
            const double c540 = std::pow(c291, 2);
            const double c541 = c534 + c535 + c286 * c112 + c41 * 0.0410834 * c532 + c535 + c534 + c294 * c107 + c38 * (  - ( c288 * c293 + c111 * -2. * ( c111 * -3. * c536 * c111 + c287 * c293)  + c293 * c288 + c108 * ( 0.18744 * c533 + 0.00120824 * ( c537 + c538 + c285 * c110 + c39 * c533 + c538 + c537 + c292 * c106 + c37 * ( c532 / c109 - c539 / c291 - ( ( c105 * 2. * c292 + c539)  / c291 - ( 2. * c109 * c289 * c290)  / c540) ) )  + 0.0347188 * 3. * ( c106 * c284 + c105 * c285 + c284 * c106 + c37 * c532) ) ) ) ;
            const double c542 = c524 + c525 + c285 * c113 + c42 * c533 + c525 + c524 + c295 * c106 + c37 * c541;
            const double c543 = c131 * c299;
            const double c544 = c116 * c317;
            const double c545 = std::pow(c44, -4);
            const double c546 =  - ( c298 * c296 + c114 * -2. * ( c114 * -3. * c545 * c114 + c297 * c296)  + c296 * c298 + c115 * c542) ;
            const double c547 = c130 * c299;
            const double c548 = c116 * c316;
            const double c549 = c117 * c284;
            const double c550 = c105 * c300;
            const double c551 = c113 * c284;
            const double c552 = c105 * c295;
            const double c553 = c549 + c550 + c284 * c117 + c46 * c532 + c550 + c549 + c300 * c105 + c36 * 6.47538706127717090234 * ( c551 + c552 + c284 * c113 + c42 * c532 + c552 + c551 + c295 * c105 + c36 * c541) ;
            const double c554 = c129 * c299;
            const double c555 = c116 * c315;
            const double c556 = c126 * c304;
            const double c557 = c120 * c312;
            const double c558 = std::sqrt(c44);
            const double c559 = c123 * c284;
            const double c560 = c105 * c309;
            const double c561 = c306 * c295;
            const double c562 = std::pow(c308, 2);
            const double c563 = c128 * c296;
            const double c564 = c114 * c314;
            const double c565 = c127 * c296;
            const double c566 = c114 * c313;
            const double c567 = c96 * c356;
            const double c568 =  - c523 * c170;
            const double c569 = c113 * c328;
            const double c570 = c106 * c336;
            const double c571 = 0.016455307846020557507 * c274;
            const double c572 = 2. * c100 * c321;
            const double c573 = c571 / c100 - ( c321 * c275)  / c278 - ( ( c99 * 2. * c323 + c276 * c320)  / c278 - ( c572 * c277)  / c528) ;
            const double c574 = 2. * c103 * c161;
            const double c575 = (c32 >= 1 ? (c32 >= 225 ? 0. : 2. * ( 2. * c104 * c326 + c283 * c162 + c35 * ( c573 - ( ( c102 * c323 + c101 * c324 + c279 * c161 + c34 * c573)  / c103 - ( c161 * c280)  / c282 - ( ( 2. * c102 * c324)  / c282 - ( c574 * c281)  / c531) ) ) ) ) : c571);
            const double c576 = 2. * ( 2. * c105 * c327 + c284 * c163 + c36 * c575) ;
            const double c577 = c112 * c329;
            const double c578 = c107 * c335;
            const double c579 = -3. * c536 * c167;
            const double c580 = c110 * c328;
            const double c581 = c106 * c333;
            const double c582 = 2. * c109 * c331;
            const double c583 = c577 + c578 + c286 * c168 + c41 * 0.0410834 * c575 + c578 + c577 + c294 * c165 + c38 * (  - ( c288 * c334 + c111 * -2. * ( c111 * c579 + c287 * c334)  + c293 * c330 + c108 * ( 0.18744 * c576 + 0.00120824 * ( c580 + c581 + c285 * c166 + c39 * c576 + c581 + c580 + c292 * c164 + c37 * ( c575 / c109 - ( c331 * c284)  / c291 - ( ( c105 * 2. * c333 + c289 * c327)  / c291 - ( c582 * c290)  / c540) ) )  + 0.0347188 * 3. * ( c106 * c327 + c105 * c328 + c284 * c164 + c37 * c575) ) ) ) ;
            const double c584 = c569 + c570 + c285 * c169 + c42 * c576 + c570 + c569 + c295 * c164 + c37 * c583;
            const double c585 = c131 * c339;
            const double c586 = c116 * c355;
            const double c587 = -3. * c545 * c170;
            const double c588 =  - ( c298 * c337 + c114 * -2. * ( c114 * c587 + c297 * c337)  + c296 * c338 + c115 * c584) ;
            const double c589 = c130 * c339;
            const double c590 = c116 * c354;
            const double c591 = c117 * c327;
            const double c592 = c105 * c340;
            const double c593 = c113 * c327;
            const double c594 = c105 * c336;
            const double c595 = c591 + c592 + c284 * c172 + c46 * c575 + c592 + c591 + c300 * c163 + c36 * 6.47538706127717090234 * ( c593 + c594 + c284 * c169 + c42 * c575 + c594 + c593 + c295 * c163 + c36 * c583) ;
            const double c596 = c129 * c339;
            const double c597 = c116 * c353;
            const double c598 = c126 * c343;
            const double c599 = c120 * c350;
            const double c600 = 1.5 * c558 * c170;
            const double c601 = c123 * c327;
            const double c602 = c105 * c347;
            const double c603 = 2. * c122 * c345;
            const double c604 = c128 * c337;
            const double c605 = c114 * c352;
            const double c606 = c127 * c337;
            const double c607 = c114 * c351;
            const double c608 =  - ( c170 * c568 + c272 * c399) ;
            const double c609 = c321 * c320;
            const double c610 = 2. * c387;
            const double c611 = (  - c609)  / c278 - ( ( c99 * c610 + c609)  / c278 - ( c572 * c322)  / c528) ;
            const double c612 = c161 * c324;
            const double c613 = (c32 >= 1 ? (c32 >= 225 ? 0. : 2. * ( c162 * c326 + c104 * c390 + c326 * c162 + c35 * ( c611 - ( ( c161 * c323 + c101 * c388 + c323 * c161 + c34 * c611)  / c103 - c612 / c282 - ( ( c102 * c388 + c612)  / c282 - ( c574 * c325)  / c531) ) ) ) ) : 0.);
            const double c614 = 2. * ( c163 * c327 + c105 * c391 + c327 * c163 + c36 * c613) ;
            const double c615 = -2. * ( c167 * c579 + c287 * c396) ;
            const double c616 = c331 * c327;
            const double c617 = 2. * c395;
            const double c618 = c168 * c329 + c107 * c397 + c329 * c168 + c41 * 0.0410834 * c613 + c165 * c335 + c112 * c393 + c335 * c165 + c38 * (  - ( c330 * c334 + c111 * c615 + c334 * c330 + c108 * ( 0.18744 * c614 + 0.00120824 * ( c166 * c328 + c106 * c395 + c328 * c166 + c39 * c614 + c164 * c333 + c110 * c392 + c333 * c164 + c37 * ( c613 / c109 - c616 / c291 - ( ( c105 * c617 + c616)  / c291 - ( c582 * c332)  / c540) ) )  + 0.0347188 * 3. * ( c164 * c327 + c105 * c392 + c327 * c164 + c37 * c613) ) ) ) ;
            const double c619 = c169 * c328 + c106 * c398 + c328 * c169 + c42 * c614 + c164 * c336 + c113 * c392 + c336 * c164 + c37 * c618;
            const double c620 = -2. * ( c170 * c587 + c297 * c399) ;
            const double c621 =  - ( c338 * c337 + c114 * c620 + c337 * c338 + c115 * c619) ;
            const double c622 = c172 * c327 + c105 * c401 + c327 * c172 + c46 * c613 + c163 * c340 + c117 * c391 + c340 * c163 + c36 * 6.47538706127717090234 * ( c169 * c327 + c105 * c398 + c327 * c169 + c42 * c613 + c163 * c336 + c113 * c391 + c336 * c163 + c36 * c618) ;
            const double c623 = 2.5 * ( c170 * c600 + c302 * c399) ;
            const double c624 = 2. * ( c176 * c177 + c51 * c406 + c177 * c176 + c50 * c407) ;
            const double c625 = c345 * c336;
            const double c626 = 2. * c405;
            const double c627 = c143 * c363;
            const double c628 = c138 * c369;
            const double c629 = (  - c133 * c504)  / c192 - ( c466 * c357)  / c422;
            const double c630 = c135 * c359;
            const double c631 = (c3 >= 1 ? (c3 >= 225 ? 0. : 2. * ( 2. * c136 * c361 + c361 * c136 + c6 * ( c629 - ( ( c135 * c358 + c134 * c359 + c358 * c135 + c5 * c629)  / c66 - c630 / c196 - ( ( 2. * c630)  / c196 - ( c468 * c360)  / c425) ) ) ) ) : 0.);
            const double c632 = 2. * ( 2. * c137 * c362 + c362 * c137 + c7 * c631) ;
            const double c633 = c142 * c364;
            const double c634 = c139 * c368;
            const double c635 = c140 * c363;
            const double c636 = c138 * c366;
            const double c637 = c245 * c362;
            const double c638 = c633 + c634 + c364 * c142 + c12 * 0.0410834 * c631 + c634 + c633 + c368 * c139 + c9 * (  - ( c244 * c367 + c141 * c509 + c367 * c244 + c71 * ( 0.18744 * c632 + 0.00120824 * ( c635 + c636 + c363 * c140 + c10 * c632 + c636 + c635 + c366 * c138 + c8 * ( c631 / c72 - c637 / c205 - ( ( c137 * c511 + c637)  / c205 - ( c476 * c365)  / c434) ) )  + 0.0347188 * 3. * ( c138 * c362 + c137 * c363 + c362 * c138 + c8 * c631) ) ) ) ;
            const double c639 = c627 + c628 + c363 * c143 + c13 * c632 + c628 + c627 + c369 * c138 + c8 * c638;
            const double c640 = c157 * c371;
            const double c641 = c145 * c384;
            const double c642 =  - ( c252 * c370 + c144 * c514 + c370 * c252 + c78 * c639) ;
            const double c643 = c156 * c371;
            const double c644 = c145 * c383;
            const double c645 = c146 * c362;
            const double c646 = c137 * c372;
            const double c647 = c143 * c362;
            const double c648 = c137 * c369;
            const double c649 = c645 + c646 + c362 * c146 + c17 * c631 + c646 + c645 + c372 * c137 + c7 * 6.47538706127717090234 * ( c647 + c648 + c362 * c143 + c13 * c631 + c648 + c647 + c369 * c137 + c7 * c638) ;
            const double c650 = c155 * c371;
            const double c651 = c145 * c382;
            const double c652 = c152 * c374;
            const double c653 = c148 * c379;
            const double c654 = c149 * c362;
            const double c655 = c137 * c376;
            const double c656 = c259 * c369;
            const double c657 = c154 * c370;
            const double c658 = c144 * c381;
            const double c659 = c153 * c370;
            const double c660 = c144 * c380;
            const double c661 = c169 * c392;
            const double c662 = c164 * c398;
            const double c663 = (  - c159 * c610)  / c278 - ( c572 * c386)  / c528;
            const double c664 = c161 * c388;
            const double c665 = (c32 >= 1 ? (c32 >= 225 ? 0. : 2. * ( 2. * c162 * c390 + c390 * c162 + c35 * ( c663 - ( ( c161 * c387 + c160 * c388 + c387 * c161 + c34 * c663)  / c103 - c664 / c282 - ( ( 2. * c664)  / c282 - ( c574 * c389)  / c531) ) ) ) ) : 0.);
            const double c666 = 2. * ( 2. * c163 * c391 + c391 * c163 + c36 * c665) ;
            const double c667 = c168 * c393;
            const double c668 = c165 * c397;
            const double c669 = c166 * c392;
            const double c670 = c164 * c395;
            const double c671 = c331 * c391;
            const double c672 = c667 + c668 + c393 * c168 + c41 * 0.0410834 * c665 + c668 + c667 + c397 * c165 + c38 * (  - ( c330 * c396 + c167 * c615 + c396 * c330 + c108 * ( 0.18744 * c666 + 0.00120824 * ( c669 + c670 + c392 * c166 + c39 * c666 + c670 + c669 + c395 * c164 + c37 * ( c665 / c109 - c671 / c291 - ( ( c163 * c617 + c671)  / c291 - ( c582 * c394)  / c540) ) )  + 0.0347188 * 3. * ( c164 * c391 + c163 * c392 + c391 * c164 + c37 * c665) ) ) ) ;
            const double c673 = c661 + c662 + c392 * c169 + c42 * c666 + c662 + c661 + c398 * c164 + c37 * c672;
            const double c674 = c183 * c400;
            const double c675 = c171 * c413;
            const double c676 =  - ( c338 * c399 + c170 * c620 + c399 * c338 + c115 * c673) ;
            const double c677 = c182 * c400;
            const double c678 = c171 * c412;
            const double c679 = c172 * c391;
            const double c680 = c163 * c401;
            const double c681 = c169 * c391;
            const double c682 = c163 * c398;
            const double c683 = c679 + c680 + c391 * c172 + c46 * c665 + c680 + c679 + c401 * c163 + c36 * 6.47538706127717090234 * ( c681 + c682 + c391 * c169 + c42 * c665 + c682 + c681 + c398 * c163 + c36 * c672) ;
            const double c684 = c181 * c400;
            const double c685 = c171 * c411;
            const double c686 = c178 * c403;
            const double c687 = c174 * c408;
            const double c688 = c175 * c391;
            const double c689 = c163 * c405;
            const double c690 = c345 * c398;
            const double c691 = c180 * c399;
            const double c692 = c170 * c410;
            const double c693 = c179 * c399;
            const double c694 = c170 * c409;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? 0.930525736349100025 * ( c415 + c416 + c185 * c95 + c29 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666) + c416 + c415 + c232 * c59 + c1 * 0.88888888888888888888 * ( 1.0161144 * (  - ( c187 * c210 + c77 * (  - ( c77 * (  - c417 * c77)  + c186 * c210) )  + c210 * c187 + c60 * c436) )  + c437 + c438 + c213 * c94 + c28 * c440 + c438 + c437 + c231 * c79 + c16 * ( c441 + c442 + c213 * c93 + c27 * c440 + c442 + c441 + c230 * c79 + c16 * ( -0.0386077305 * c447 - ( c448 + c449 + c213 * c92 + c26 * c440 + c449 + c448 + c229 * c79 + c16 * 0.066666666666666666666 * ( 21.26944621086619232757 * ( c450 + c451 + c218 * c89 + c23 * 3.5 * ( c217 * c210 + c77 * 2.5 * ( c77 * 1.5 * c452 * c77 + c216 * c210)  + c210 * c217 + c82 * c436)  + c451 + c450 + c226 * c83 + c19 * (  - 1.00802499968998784747 * ( c219 * c224 + c87 * 2. * ( c87 * c88 + c22 * c224 + c88 * c87 + c21 * c225)  + c224 * c219 + c84 * 1.48805833234425353209 * ( c453 + c454 + c198 * c86 + c20 * c426 + c454 + c453 + c223 * c68 + c7 * ( c435 / c85 - c455 / c222 - ( ( c76 * 2. * c223 + c455)  / c222 - ( 2. * c85 * c220 * c221)  / c456) ) ) ) ) )  + c457 + c458 + c210 * c91 + c25 * c436 + c458 + c457 + c228 * c77 + c15 * ( -0.463292766 * c447 + c459 + c460 + c210 * c90 + c24 * c436 + c460 + c459 + c227 * c77 + c15 * 8.1289152 * c436) ) ) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? 0.930525736349100025 * ( c461 + c185 * c158 + c461 + c1 * 0.88888888888888888888 * ( 1.0161144 * (  - ( c187 * c251 + c77 * (  - ( c77 * c462 + c186 * c251) )  + c210 * c233 + c60 * c478) )  + c479 + c480 + c213 * c157 + c28 * c482 + c480 + c479 + c231 * c145 + c16 * ( c483 + c484 + c213 * c156 + c27 * c482 + c484 + c483 + c230 * c145 + c16 * ( -0.0386077305 * c489 - ( c490 + c491 + c213 * c155 + c26 * c482 + c491 + c490 + c229 * c145 + c16 * 0.066666666666666666666 * ( 21.26944621086619232757 * ( c492 + c493 + c218 * c152 + c23 * 3.5 * ( c217 * c251 + c77 * 2.5 * ( c77 * c494 + c216 * c251)  + c210 * c256 + c82 * c478)  + c493 + c492 + c226 * c148 + c19 * (  - 1.00802499968998784747 * ( c219 * c262 + c87 * 2. * ( c87 * c151 + c22 * c262 + c88 * c150 + c21 * c263)  + c224 * c258 + c84 * 1.48805833234425353209 * ( c495 + c496 + c198 * c149 + c20 * c469 + c496 + c495 + c223 * c137 + c7 * ( c477 / c85 - ( c259 * c209)  / c222 - ( ( c76 * 2. * c261 + c220 * c250)  / c222 - ( c497 * c221)  / c456) ) ) ) ) )  + c498 + c499 + c210 * c154 + c25 * c478 + c499 + c498 + c228 * c144 + c15 * ( -0.463292766 * c489 + c500 + c501 + c210 * c153 + c24 * c478 + c501 + c500 + c227 * c144 + c15 * 8.1289152 * c478) ) ) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? 0.930525736349100025 * ( c59 * c385 + c1 * 0.88888888888888888888 * ( 1.0161144 * (  - ( c233 * c251 + c77 * c502 + c251 * c233 + c60 * c513) )  + c157 * c253 + c79 * c384 + c253 * c157 + c28 * c515 + c145 * c269 + c94 * c371 + c269 * c145 + c16 * ( c156 * c253 + c79 * c383 + c253 * c156 + c27 * c515 + c145 * c268 + c93 * c371 + c268 * c145 + c16 * ( -0.0386077305 * c516 - ( c155 * c253 + c79 * c382 + c253 * c155 + c26 * c515 + c145 * c267 + c92 * c371 + c267 * c145 + c16 * 0.066666666666666666666 * ( 21.26944621086619232757 * ( c152 * c257 + c83 * c379 + c257 * c152 + c23 * 3.5 * ( c256 * c251 + c77 * c517 + c251 * c256 + c82 * c513)  + c148 * c264 + c89 * c374 + c264 * c148 + c19 * (  - 1.00802499968998784747 * ( c258 * c262 + c87 * c518 + c262 * c258 + c84 * 1.48805833234425353209 * ( c149 * c241 + c68 * c376 + c241 * c149 + c20 * c507 + c137 * c261 + c86 * c362 + c261 * c137 + c7 * ( c512 / c85 - c519 / c222 - ( ( c76 * c520 + c519)  / c222 - ( c497 * c260)  / c456) ) ) ) ) )  + c154 * c251 + c77 * c381 + c251 * c154 + c25 * c513 + c144 * c266 + c91 * c370 + c266 * c144 + c15 * ( -0.463292766 * c516 + c153 * c251 + c77 * c380 + c251 * c153 + c24 * c513 + c144 * c265 + c90 * c370 + c265 * c144 + c15 * 8.1289152 * c513) ) ) ) ) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? 0.930525736349100025 * ( c521 + c522 + c271 * c132 + c58 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666) + c522 + c521 + c318 * c96 + c30 * 0.88888888888888888888 * ( 1.0161144 * (  - ( c273 * c296 + c114 * (  - ( c114 * (  - c523 * c114)  + c272 * c296) )  + c296 * c273 + c97 * c542) )  + c543 + c544 + c299 * c131 + c57 * c546 + c544 + c543 + c317 * c116 + c45 * ( c547 + c548 + c299 * c130 + c56 * c546 + c548 + c547 + c316 * c116 + c45 * ( -0.0386077305 * c553 - ( c554 + c555 + c299 * c129 + c55 * c546 + c555 + c554 + c315 * c116 + c45 * 0.066666666666666666666 * ( 21.26944621086619232757 * ( c556 + c557 + c304 * c126 + c52 * 3.5 * ( c303 * c296 + c114 * 2.5 * ( c114 * 1.5 * c558 * c114 + c302 * c296)  + c296 * c303 + c119 * c542)  + c557 + c556 + c312 * c120 + c48 * (  - 1.00802499968998784747 * ( c305 * c310 + c124 * 2. * ( c124 * c125 + c51 * c310 + c125 * c124 + c50 * c311)  + c310 * c305 + c121 * 1.48805833234425353209 * ( c559 + c560 + c284 * c123 + c49 * c532 + c560 + c559 + c309 * c105 + c36 * ( c541 / c122 - c561 / c308 - ( ( c113 * 2. * c309 + c561)  / c308 - ( 2. * c122 * c306 * c307)  / c562) ) ) ) ) )  + c563 + c564 + c296 * c128 + c54 * c542 + c564 + c563 + c314 * c114 + c44 * ( -0.463292766 * c553 + c565 + c566 + c296 * c127 + c53 * c542 + c566 + c565 + c313 * c114 + c44 * 8.1289152 * c542) ) ) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? 0.930525736349100025 * ( c567 + c271 * c184 + c567 + c30 * 0.88888888888888888888 * ( 1.0161144 * (  - ( c273 * c337 + c114 * (  - ( c114 * c568 + c272 * c337) )  + c296 * c319 + c97 * c584) )  + c585 + c586 + c299 * c183 + c57 * c588 + c586 + c585 + c317 * c171 + c45 * ( c589 + c590 + c299 * c182 + c56 * c588 + c590 + c589 + c316 * c171 + c45 * ( -0.0386077305 * c595 - ( c596 + c597 + c299 * c181 + c55 * c588 + c597 + c596 + c315 * c171 + c45 * 0.066666666666666666666 * ( 21.26944621086619232757 * ( c598 + c599 + c304 * c178 + c52 * 3.5 * ( c303 * c337 + c114 * 2.5 * ( c114 * c600 + c302 * c337)  + c296 * c342 + c119 * c584)  + c599 + c598 + c312 * c174 + c48 * (  - 1.00802499968998784747 * ( c305 * c348 + c124 * 2. * ( c124 * c177 + c51 * c348 + c125 * c176 + c50 * c349)  + c310 * c344 + c121 * 1.48805833234425353209 * ( c601 + c602 + c284 * c175 + c49 * c575 + c602 + c601 + c309 * c163 + c36 * ( c583 / c122 - ( c345 * c295)  / c308 - ( ( c113 * 2. * c347 + c306 * c336)  / c308 - ( c603 * c307)  / c562) ) ) ) ) )  + c604 + c605 + c296 * c180 + c54 * c584 + c605 + c604 + c314 * c170 + c44 * ( -0.463292766 * c595 + c606 + c607 + c296 * c179 + c53 * c584 + c607 + c606 + c313 * c170 + c44 * 8.1289152 * c584) ) ) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? 0.930525736349100025 * ( c96 * c414 + c30 * 0.88888888888888888888 * ( 1.0161144 * (  - ( c319 * c337 + c114 * c608 + c337 * c319 + c97 * c619) )  + c183 * c339 + c116 * c413 + c339 * c183 + c57 * c621 + c171 * c355 + c131 * c400 + c355 * c171 + c45 * ( c182 * c339 + c116 * c412 + c339 * c182 + c56 * c621 + c171 * c354 + c130 * c400 + c354 * c171 + c45 * ( -0.0386077305 * c622 - ( c181 * c339 + c116 * c411 + c339 * c181 + c55 * c621 + c171 * c353 + c129 * c400 + c353 * c171 + c45 * 0.066666666666666666666 * ( 21.26944621086619232757 * ( c178 * c343 + c120 * c408 + c343 * c178 + c52 * 3.5 * ( c342 * c337 + c114 * c623 + c337 * c342 + c119 * c619)  + c174 * c350 + c126 * c403 + c350 * c174 + c48 * (  - 1.00802499968998784747 * ( c344 * c348 + c124 * c624 + c348 * c344 + c121 * 1.48805833234425353209 * ( c175 * c327 + c105 * c405 + c327 * c175 + c49 * c613 + c163 * c347 + c123 * c391 + c347 * c163 + c36 * ( c618 / c122 - c625 / c308 - ( ( c113 * c626 + c625)  / c308 - ( c603 * c346)  / c562) ) ) ) ) )  + c180 * c337 + c114 * c410 + c337 * c180 + c54 * c619 + c170 * c352 + c128 * c399 + c352 * c170 + c44 * ( -0.463292766 * c622 + c179 * c337 + c114 * c409 + c337 * c179 + c53 * c619 + c170 * c351 + c127 * c399 + c351 * c170 + c44 * 8.1289152 * c619) ) ) ) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? 0.930525736349100025 * c1 * 0.88888888888888888888 * ( 1.0161144 * (  - ( c233 * c370 + c144 * c502 + c370 * c233 + c60 * c639) )  + c640 + c641 + c371 * c157 + c28 * c642 + c641 + c640 + c384 * c145 + c16 * ( c643 + c644 + c371 * c156 + c27 * c642 + c644 + c643 + c383 * c145 + c16 * ( -0.0386077305 * c649 - ( c650 + c651 + c371 * c155 + c26 * c642 + c651 + c650 + c382 * c145 + c16 * 0.066666666666666666666 * ( 21.26944621086619232757 * ( c652 + c653 + c374 * c152 + c23 * 3.5 * ( c256 * c370 + c144 * c517 + c370 * c256 + c82 * c639)  + c653 + c652 + c379 * c148 + c19 * (  - 1.00802499968998784747 * ( c258 * c377 + c150 * c518 + c377 * c258 + c84 * 1.48805833234425353209 * ( c654 + c655 + c362 * c149 + c20 * c631 + c655 + c654 + c376 * c137 + c7 * ( c638 / c85 - c656 / c222 - ( ( c143 * c520 + c656)  / c222 - ( c497 * c375)  / c456) ) ) ) ) )  + c657 + c658 + c370 * c154 + c25 * c639 + c658 + c657 + c381 * c144 + c15 * ( -0.463292766 * c649 + c659 + c660 + c370 * c153 + c24 * c639 + c660 + c659 + c380 * c144 + c15 * 8.1289152 * c639) ) ) ) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? 0.930525736349100025 * c30 * 0.88888888888888888888 * ( 1.0161144 * (  - ( c319 * c399 + c170 * c608 + c399 * c319 + c97 * c673) )  + c674 + c675 + c400 * c183 + c57 * c676 + c675 + c674 + c413 * c171 + c45 * ( c677 + c678 + c400 * c182 + c56 * c676 + c678 + c677 + c412 * c171 + c45 * ( -0.0386077305 * c683 - ( c684 + c685 + c400 * c181 + c55 * c676 + c685 + c684 + c411 * c171 + c45 * 0.066666666666666666666 * ( 21.26944621086619232757 * ( c686 + c687 + c403 * c178 + c52 * 3.5 * ( c342 * c399 + c170 * c623 + c399 * c342 + c119 * c673)  + c687 + c686 + c408 * c174 + c48 * (  - 1.00802499968998784747 * ( c344 * c406 + c176 * c624 + c406 * c344 + c121 * 1.48805833234425353209 * ( c688 + c689 + c391 * c175 + c49 * c665 + c689 + c688 + c405 * c163 + c36 * ( c672 / c122 - c690 / c308 - ( ( c169 * c626 + c690)  / c308 - ( c603 * c404)  / c562) ) ) ) ) )  + c691 + c692 + c399 * c180 + c54 * c673 + c692 + c691 + c410 * c170 + c44 * ( -0.463292766 * c683 + c693 + c694 + c399 * c179 + c53 * c673 + c694 + c693 + c409 * c170 + c44 * 8.1289152 * c673) ) ) ) ) )  : 0.);


            return result;
        }
    }
}

