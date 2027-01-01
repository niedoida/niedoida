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
        XCFunctionalData pbe_c_functional(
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

            const double c1 = rhoa + rhob;
            const double c2 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c3 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c4 = c2 * c3;
            const double c5 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c6 = std::pow(c5, 2);
            const double c7 = c6 + 1.;
            const double c8 = c4 * c7;
            const double c9 = Pi * c1;
            const double c10 = 48. / c9;
            const double c11 = std::pow(c10, 0.33333333333333333333);
            const double c12 = 0.0278125 * c11 + 1.;
            const double c13 = 0.25 * c11;
            const double c14 = std::sqrt(c13);
            const double c15 = c11 * c14;
            const double c16 = std::pow(c13, 2);
            const double c17 = 0.0337738 * ( 10.357 * c14 + 0.905775 * c11 + 0.220065 * c15 + 0.49671 * c16) ;
            const double c18 = 1. / c17;
            const double c19 = std::log1p(c18);
            const double c20 = c12 * c19;
            const double c21 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c22 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c23 = 0.5 * ( std::pow(c21, 1.33333333333333333333) + std::pow(c22, 1.33333333333333333333) - 2.) ;
            const double c24 = 0.0337738 * c20 * c23;
            const double c25 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c26 = 1.70992093416136527557 * c25;
            const double c27 = 0.053425 * c11 + 1.;
            const double c28 = 0.0621814 * ( 7.5957 * c14 + 0.8969 * c11 + 0.40955 * c15 + 0.49294 * c16) ;
            const double c29 = 1. / c28;
            const double c30 = std::log1p(c29);
            const double c31 = 0.0621814 * c27 * c30;
            const double c32 = std::pow(c5, 4);
            const double c33 = 0.05137 * c11 + 1.;
            const double c34 = 0.0310907 * ( 14.1189 * c14 + 1.549425 * c11 + 0.84155 * c15 + 0.62517 * c16) ;
            const double c35 = 1. / c34;
            const double c36 = std::log1p(c35);
            const double c37 = c31 - 0.0310907 * c33 * c36;
            const double c38 = c37 * c23;
            const double c39 = ( c8 * c24)  / c26 - c31 + ( c32 * c38)  / c25;
            const double c40 = 0.5 * std::pow(c21, 0.66666666666666666666) + 0.5 * std::pow(c22, 0.66666666666666666666);
            const double c41 = std::pow(c40, 3);
            const double c42 = gammaaa + 2. * gammaab + gammabb;
            const double c43 = std::pow(Pi, 2);
            const double c44 = 3. * c43 * c1;
            const double c45 = std::sqrt(std::pow(c44, 0.33333333333333333333) / Pi);
            const double c46 = 2. * c45;
            const double c47 = c40 * c46;
            const double c48 = c47 * c1;
            const double c49 = std::pow(c48, -2);
            const double c50 = c42 * c49;
            const double c51 = 0.016681137650787305 * c50;
            const double c52 = 0.031090690869654895034 * c41;
            const double c53 =  - c39 / c52;
            const double c54 = 0.031090690869654895034 * std::expm1(c53);
            const double c55 = c51 / c54;
            const double c56 = c55 + 1.;
            const double c57 = c50 * c56;
            const double c58 = 0.031090690869654895034 * ( c55 + std::pow(c55, 2) + 1.) ;
            const double c59 = std::pow(c58, -1);
            const double c60 = 0.016681137650787305 * c57 * c59;
            const double c61 = std::log1p(c60);
            const double c62 = c39 + 0.031090690869654895034 * c41 * c61;
            result.e = c1 * c62;


            if (n < 1)
                return result;

            // First derivatives

            const double c63 = 2. * rhob;
            const double c64 = std::pow(c1, 2);
            const double c65 = c63 / c64;
            const double c66 = -2. * rhob;
            const double c67 = c66 / c64;
            const double c68 = c3 * c65 + c2 * c67;
            const double c69 = 2. * c5 * c65;
            const double c70 = c7 * c68 + c4 * c69;
            const double c71 = std::pow(c10, -0.66666666666666666666);
            const double c72 = -48. * Pi;
            const double c73 = std::pow(c9, 2);
            const double c74 = c72 / c73;
            const double c75 = 0.33333333333333333333 * c71 * c74;
            const double c76 = 0.0278125 * c75;
            const double c77 = 0.25 * c75;
            const double c78 = 2. * c14;
            const double c79 = c77 / c78;
            const double c80 = c14 * c75 + c11 * c79;
            const double c81 = 2. * c13 * c77;
            const double c82 = 0.0337738 * ( 10.357 * c79 + 0.905775 * c75 + 0.220065 * c80 + 0.49671 * c81) ;
            const double c83 =  - c82;
            const double c84 = std::pow(c17, 2);
            const double c85 = c83 / c84;
            const double c86 = c18 + 1.;
            const double c87 = c85 / c86;
            const double c88 = c19 * c76 + c12 * c87;
            const double c89 = c23 * c88;
            const double c90 = std::pow(c21, 0.33333333333333333333);
            const double c91 = 1.9999999999999998 * rhob;
            const double c92 = c91 / c64;
            const double c93 = std::pow(c22, 0.33333333333333333333);
            const double c94 = -1.9999999999999998 * rhob;
            const double c95 = c94 / c64;
            const double c96 = 0.5 * ( 1.33333333333333333333 * c90 * c92 + 1.33333333333333333333 * c93 * c95) ;
            const double c97 = 0.0337738 * ( c89 + c20 * c96) ;
            const double c98 = 0.053425 * c75;
            const double c99 = 0.0621814 * ( 7.5957 * c79 + 0.8969 * c75 + 0.40955 * c80 + 0.49294 * c81) ;
            const double c100 =  - c99;
            const double c101 = std::pow(c28, 2);
            const double c102 = c100 / c101;
            const double c103 = c29 + 1.;
            const double c104 = c102 / c103;
            const double c105 = 0.0621814 * ( c30 * c98 + c27 * c104) ;
            const double c106 = std::pow(c5, 3);
            const double c107 = 4. * c106 * c65;
            const double c108 = 0.05137 * c75;
            const double c109 = 0.0310907 * ( 14.1189 * c79 + 1.549425 * c75 + 0.84155 * c80 + 0.62517 * c81) ;
            const double c110 =  - c109;
            const double c111 = std::pow(c34, 2);
            const double c112 = c110 / c111;
            const double c113 = c35 + 1.;
            const double c114 = c112 / c113;
            const double c115 = c105 - 0.0310907 * ( c36 * c108 + c33 * c114) ;
            const double c116 = c23 * c115;
            const double c117 = c116 + c37 * c96;
            const double c118 = ( c24 * c70 + c8 * c97)  / c26 - c105 + ( c38 * c107 + c32 * c117)  / c25;
            const double c119 = std::pow(c40, 2);
            const double c120 = std::pow(c21, -0.33333333333333333333);
            const double c121 = std::pow(c22, -0.33333333333333333333);
            const double c122 = 0.5 * 0.66666666666666666666 * c120 * c92 + 0.5 * 0.66666666666666666666 * c121 * c95;
            const double c123 = 3. * c119 * c122;
            const double c124 = std::pow(c48, -3);
            const double c125 = 3. * c43;
            const double c126 = ( 0.33333333333333333333 * std::pow(c44, -0.66666666666666666666) * c125)  / Pi;
            const double c127 = 2. * c45;
            const double c128 = c126 / c127;
            const double c129 = 2. * c128;
            const double c130 = c40 * c129;
            const double c131 = c46 * c122 + c130;
            const double c132 = c1 * c131 + c47;
            const double c133 = -2. * c124 * c132;
            const double c134 = c42 * c133;
            const double c135 = 0.016681137650787305 * c134;
            const double c136 = std::exp(c53);
            const double c137 = 0.031090690869654895034 * c123;
            const double c138 = c137 * c39;
            const double c139 = std::pow(c52, 2);
            const double c140 =  - ( c118 / c52 - c138 / c139) ;
            const double c141 = c136 * c140;
            const double c142 = 0.031090690869654895034 * c141;
            const double c143 = c142 * c51;
            const double c144 = std::pow(c54, 2);
            const double c145 = c135 / c54 - c143 / c144;
            const double c146 = c56 * c134 + c50 * c145;
            const double c147 = std::pow(c58, -2);
            const double c148 = 0.031090690869654895034 * ( c145 + 2. * c55 * c145) ;
            const double c149 =  - c147 * c148;
            const double c150 = 0.016681137650787305 * ( c59 * c146 + c57 * c149) ;
            const double c151 = c60 + 1.;
            const double c152 = c150 / c151;
            const double c153 = c118 + 0.031090690869654895034 * ( c61 * c123 + c41 * c152) ;
            const double c154 = -2. * rhoa;
            const double c155 = c154 / c64;
            const double c156 = 2. * rhoa;
            const double c157 = c156 / c64;
            const double c158 = c3 * c155 + c2 * c157;
            const double c159 = 2. * c5 * c155;
            const double c160 = c7 * c158 + c4 * c159;
            const double c161 = -1.9999999999999998 * rhoa;
            const double c162 = c161 / c64;
            const double c163 = 1.9999999999999998 * rhoa;
            const double c164 = c163 / c64;
            const double c165 = 0.5 * ( 1.33333333333333333333 * c90 * c162 + 1.33333333333333333333 * c93 * c164) ;
            const double c166 = 0.0337738 * ( c89 + c20 * c165) ;
            const double c167 = 4. * c106 * c155;
            const double c168 = c116 + c37 * c165;
            const double c169 = ( c24 * c160 + c8 * c166)  / c26 - c105 + ( c38 * c167 + c32 * c168)  / c25;
            const double c170 = 0.5 * 0.66666666666666666666 * c120 * c162 + 0.5 * 0.66666666666666666666 * c121 * c164;
            const double c171 = 3. * c119 * c170;
            const double c172 = c46 * c170 + c130;
            const double c173 = c1 * c172 + c47;
            const double c174 = -2. * c124 * c173;
            const double c175 = c42 * c174;
            const double c176 = 0.016681137650787305 * c175;
            const double c177 = 0.031090690869654895034 * c171;
            const double c178 = c177 * c39;
            const double c179 =  - ( c169 / c52 - c178 / c139) ;
            const double c180 = c136 * c179;
            const double c181 = 0.031090690869654895034 * c180;
            const double c182 = c181 * c51;
            const double c183 = c176 / c54 - c182 / c144;
            const double c184 = c56 * c175 + c50 * c183;
            const double c185 = 0.031090690869654895034 * ( c183 + 2. * c55 * c183) ;
            const double c186 =  - c147 * c185;
            const double c187 = 0.016681137650787305 * ( c59 * c184 + c57 * c186) ;
            const double c188 = c187 / c151;
            const double c189 = c169 + 0.031090690869654895034 * ( c61 * c171 + c41 * c188) ;
            const double c190 = 0.016681137650787305 * c49;
            const double c191 = c190 / c54;
            const double c192 = c56 * c49 + c50 * c191;
            const double c193 = 0.031090690869654895034 * ( c191 + 2. * c55 * c191) ;
            const double c194 =  - c147 * c193;
            const double c195 = 0.016681137650787305 * ( c59 * c192 + c57 * c194) ;
            const double c196 = c195 / c151;
            const double c197 = 0.031090690869654895034 * c41 * c196;
            const double c198 = c1 * c197;
            const double c199 = 2. * c49;
            const double c200 = 0.016681137650787305 * c199;
            const double c201 = c200 / c54;
            const double c202 = c56 * c199 + c50 * c201;
            const double c203 = 0.031090690869654895034 * ( c201 + 2. * c55 * c201) ;
            const double c204 =  - c147 * c203;
            const double c205 = 0.016681137650787305 * ( c59 * c202 + c57 * c204) ;
            const double c206 = c205 / c151;
            const double c207 = 0.031090690869654895034 * c41 * c206;
            if (rhoa >= eps)
                result.de_dra = c62 + c1 * c153;
            if (rhob >= eps)
                result.de_drb = c62 + c1 * c189;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c198;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c207;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c198;


            if (n < 2)
                return result;

            // Second derivatives

            const double c208 = 2. * c1;
            const double c209 = c208 * c63;
            const double c210 =  - c209;
            const double c211 = std::pow(c64, 2);
            const double c212 = c210 / c211;
            const double c213 = c208 * c66;
            const double c214 =  - c213;
            const double c215 = c214 / c211;
            const double c216 = c65 * c67 + c3 * c212 + c67 * c65 + c2 * c215;
            const double c217 = 2. * ( std::pow(c65, 2) + c5 * c212) ;
            const double c218 = c68 * c69 + c7 * c216 + c69 * c68 + c4 * c217;
            const double c219 = std::pow(c10, -1.66666666666666666666);
            const double c220 = -0.66666666666666666666 * c219 * c74;
            const double c221 = 2. * c9 * Pi;
            const double c222 =  - c221 * c72;
            const double c223 = std::pow(c73, 2);
            const double c224 = c222 / c223;
            const double c225 = 0.33333333333333333333 * ( c74 * c220 + c71 * c224) ;
            const double c226 = 0.0278125 * c225;
            const double c227 = 0.25 * c225;
            const double c228 = 2. * c79;
            const double c229 = c228 * c77;
            const double c230 = std::pow(c78, 2);
            const double c231 = c227 / c78 - c229 / c230;
            const double c232 = c75 * c79 + c14 * c225 + c79 * c75 + c11 * c231;
            const double c233 = 2. * ( std::pow(c77, 2) + c13 * c227) ;
            const double c234 = 0.0337738 * ( 10.357 * c231 + 0.905775 * c225 + 0.220065 * c232 + 0.49671 * c233) ;
            const double c235 =  - c234;
            const double c236 = 2. * c17 * c82;
            const double c237 = c236 * c83;
            const double c238 = std::pow(c84, 2);
            const double c239 = c235 / c84 - c237 / c238;
            const double c240 = std::pow(c85, 2);
            const double c241 = std::pow(c86, 2);
            const double c242 = c239 / c86 - c240 / c241;
            const double c243 = c76 * c87 + c19 * c226 + c87 * c76 + c12 * c242;
            const double c244 = c23 * c243;
            const double c245 = c96 * c88;
            const double c246 = std::pow(c21, -0.66666666666666666666);
            const double c247 = 0.33333333333333333333 * c246 * c92;
            const double c248 = c208 * c91;
            const double c249 =  - c248;
            const double c250 = c249 / c211;
            const double c251 = std::pow(c22, -0.66666666666666666666);
            const double c252 = 0.33333333333333333333 * c251 * c95;
            const double c253 = c208 * c94;
            const double c254 =  - c253;
            const double c255 = c254 / c211;
            const double c256 = 0.5 * ( 1.33333333333333333333 * ( c92 * c247 + c90 * c250)  + 1.33333333333333333333 * ( c95 * c252 + c93 * c255) ) ;
            const double c257 = 0.0337738 * ( c88 * c96 + c244 + c245 + c20 * c256) ;
            const double c258 = 0.053425 * c225;
            const double c259 = 0.0621814 * ( 7.5957 * c231 + 0.8969 * c225 + 0.40955 * c232 + 0.49294 * c233) ;
            const double c260 =  - c259;
            const double c261 = 2. * c28 * c99;
            const double c262 = c261 * c100;
            const double c263 = std::pow(c101, 2);
            const double c264 = c260 / c101 - c262 / c263;
            const double c265 = std::pow(c102, 2);
            const double c266 = std::pow(c103, 2);
            const double c267 = c264 / c103 - c265 / c266;
            const double c268 = 0.0621814 * ( c98 * c104 + c30 * c258 + c104 * c98 + c27 * c267) ;
            const double c269 = 3. * c6 * c65;
            const double c270 = 4. * ( c65 * c269 + c106 * c212) ;
            const double c271 = 0.05137 * c225;
            const double c272 = 0.0310907 * ( 14.1189 * c231 + 1.549425 * c225 + 0.84155 * c232 + 0.62517 * c233) ;
            const double c273 =  - c272;
            const double c274 = 2. * c34 * c109;
            const double c275 = c274 * c110;
            const double c276 = std::pow(c111, 2);
            const double c277 = c273 / c111 - c275 / c276;
            const double c278 = std::pow(c112, 2);
            const double c279 = std::pow(c113, 2);
            const double c280 = c277 / c113 - c278 / c279;
            const double c281 = c268 - 0.0310907 * ( c108 * c114 + c36 * c271 + c114 * c108 + c33 * c280) ;
            const double c282 = c23 * c281;
            const double c283 = c96 * c115;
            const double c284 = c115 * c96 + c282 + c283 + c37 * c256;
            const double c285 = ( c70 * c97 + c24 * c218 + c97 * c70 + c8 * c257)  / c26 - c268 + ( c107 * c117 + c38 * c270 + c117 * c107 + c32 * c284)  / c25;
            const double c286 = 2. * c40 * c122;
            const double c287 = std::pow(c21, -1.33333333333333333333);
            const double c288 = -0.33333333333333333333 * c287 * c92;
            const double c289 = std::pow(c22, -1.33333333333333333333);
            const double c290 = -0.33333333333333333333 * c289 * c95;
            const double c291 = 0.5 * 0.66666666666666666666 * ( c92 * c288 + c120 * c250)  + 0.5 * 0.66666666666666666666 * ( c95 * c290 + c121 * c255) ;
            const double c292 = 3. * ( c122 * c286 + c119 * c291) ;
            const double c293 = std::pow(c48, -4);
            const double c294 = -3. * c293 * c132;
            const double c295 = c122 * c129;
            const double c296 = ( 0.33333333333333333333 * c125 * -0.66666666666666666666 * std::pow(c44, -1.66666666666666666666) * c125)  / Pi;
            const double c297 = 2. * c128;
            const double c298 = c297 * c126;
            const double c299 = std::pow(c127, 2);
            const double c300 = c296 / c127 - c298 / c299;
            const double c301 = 2. * c300;
            const double c302 = c40 * c301;
            const double c303 = c295 + c46 * c291 + c129 * c122 + c302;
            const double c304 = c131 + c1 * c303 + c131;
            const double c305 = -2. * ( c132 * c294 + c124 * c304) ;
            const double c306 = c42 * c305;
            const double c307 = 0.016681137650787305 * c306;
            const double c308 = c142 * c135;
            const double c309 = c137 * c118;
            const double c310 = 0.031090690869654895034 * c292;
            const double c311 = c39 * c310 + c309;
            const double c312 = 2. * c52 * c137;
            const double c313 = c312 * c138;
            const double c314 = std::pow(c139, 2);
            const double c315 =  - ( c285 / c52 - c309 / c139 - ( c311 / c139 - c313 / c314) ) ;
            const double c316 = c140 * c141 + c136 * c315;
            const double c317 = 0.031090690869654895034 * c316;
            const double c318 = c51 * c317 + c308;
            const double c319 = 2. * c54 * c142;
            const double c320 = c319 * c143;
            const double c321 = std::pow(c144, 2);
            const double c322 = c307 / c54 - c308 / c144 - ( c318 / c144 - c320 / c321) ;
            const double c323 = c134 * c145 + c56 * c306 + c145 * c134 + c50 * c322;
            const double c324 = std::pow(c58, -3);
            const double c325 = -2. * c324 * c148;
            const double c326 = 0.031090690869654895034 * ( c322 + 2. * ( std::pow(c145, 2) + c55 * c322) ) ;
            const double c327 =  - ( c148 * c325 + c147 * c326) ;
            const double c328 = 0.016681137650787305 * ( c146 * c149 + c59 * c323 + c149 * c146 + c57 * c327) ;
            const double c329 = std::pow(c150, 2);
            const double c330 = std::pow(c151, 2);
            const double c331 = c328 / c151 - c329 / c330;
            const double c332 = c285 + 0.031090690869654895034 * ( c123 * c152 + c61 * c292 + c152 * c123 + c41 * c331) ;
            const double c333 = 2. / c64;
            const double c334 = c333 - c209 / c211;
            const double c335 =  - ( c333 + c213 / c211) ;
            const double c336 = c65 * c157 + c3 * c334 + c67 * c155 + c2 * c335;
            const double c337 = 2. * ( c65 * c155 + c5 * c334) ;
            const double c338 = c68 * c159 + c7 * c336 + c69 * c158 + c4 * c337;
            const double c339 = c88 * c165 + c244;
            const double c340 = 0.33333333333333333333 * c246 * c162;
            const double c341 = 1.9999999999999998 / c64;
            const double c342 = c341 - c248 / c211;
            const double c343 = 0.33333333333333333333 * c251 * c164;
            const double c344 =  - ( c341 + c253 / c211) ;
            const double c345 = 0.5 * ( 1.33333333333333333333 * ( c92 * c340 + c90 * c342)  + 1.33333333333333333333 * ( c95 * c343 + c93 * c344) ) ;
            const double c346 = 0.0337738 * ( c339 + c245 + c20 * c345) ;
            const double c347 = 3. * c6 * c155;
            const double c348 = 4. * ( c65 * c347 + c106 * c334) ;
            const double c349 = c115 * c165 + c282;
            const double c350 = c349 + c283 + c37 * c345;
            const double c351 = ( c70 * c166 + c24 * c338 + c97 * c160 + c8 * c346)  / c26 - c268 + ( c107 * c168 + c38 * c348 + c117 * c167 + c32 * c350)  / c25;
            const double c352 = 2. * c40 * c170;
            const double c353 = -0.33333333333333333333 * c287 * c162;
            const double c354 = -0.33333333333333333333 * c289 * c164;
            const double c355 = 0.5 * 0.66666666666666666666 * ( c92 * c353 + c120 * c342)  + 0.5 * 0.66666666666666666666 * ( c95 * c354 + c121 * c344) ;
            const double c356 = 3. * ( c122 * c352 + c119 * c355) ;
            const double c357 = -3. * c293 * c173;
            const double c358 = c129 * c170 + c302;
            const double c359 = c295 + c46 * c355 + c358;
            const double c360 = c131 + c1 * c359 + c172;
            const double c361 = -2. * ( c132 * c357 + c124 * c360) ;
            const double c362 = c42 * c361;
            const double c363 = 0.016681137650787305 * c362;
            const double c364 = c181 * c135;
            const double c365 = c177 * c118;
            const double c366 = 0.031090690869654895034 * c356;
            const double c367 = c39 * c366 + c137 * c169;
            const double c368 = 2. * c52 * c177;
            const double c369 = c368 * c138;
            const double c370 =  - ( c351 / c52 - c365 / c139 - ( c367 / c139 - c369 / c314) ) ;
            const double c371 = c140 * c180 + c136 * c370;
            const double c372 = 0.031090690869654895034 * c371;
            const double c373 = c51 * c372 + c142 * c176;
            const double c374 = 2. * c54 * c181;
            const double c375 = c374 * c143;
            const double c376 = c363 / c54 - c364 / c144 - ( c373 / c144 - c375 / c321) ;
            const double c377 = c134 * c183 + c56 * c362 + c145 * c175 + c50 * c376;
            const double c378 = -2. * c324 * c185;
            const double c379 = 0.031090690869654895034 * ( c376 + 2. * ( c145 * c183 + c55 * c376) ) ;
            const double c380 =  - ( c148 * c378 + c147 * c379) ;
            const double c381 = 0.016681137650787305 * ( c146 * c186 + c59 * c377 + c149 * c184 + c57 * c380) ;
            const double c382 = c187 * c150;
            const double c383 = c381 / c151 - c382 / c330;
            const double c384 = c351 + 0.031090690869654895034 * ( c123 * c188 + c61 * c356 + c152 * c171 + c41 * c383) ;
            const double c385 = 0.016681137650787305 * c133;
            const double c386 = c142 * c190;
            const double c387 = c385 / c54 - c386 / c144;
            const double c388 = c134 * c191 + c56 * c133 + c145 * c49 + c50 * c387;
            const double c389 = -2. * c324 * c193;
            const double c390 = 0.031090690869654895034 * ( c387 + 2. * ( c145 * c191 + c55 * c387) ) ;
            const double c391 =  - ( c148 * c389 + c147 * c390) ;
            const double c392 = 0.016681137650787305 * ( c146 * c194 + c59 * c388 + c149 * c192 + c57 * c391) ;
            const double c393 = c195 * c150;
            const double c394 = c392 / c151 - c393 / c330;
            const double c395 = 0.031090690869654895034 * ( c123 * c196 + c41 * c394) ;
            const double c396 = c197 + c1 * c395;
            const double c397 = 2. * c133;
            const double c398 = 0.016681137650787305 * c397;
            const double c399 = c142 * c200;
            const double c400 = c398 / c54 - c399 / c144;
            const double c401 = c134 * c201 + c56 * c397 + c145 * c199 + c50 * c400;
            const double c402 = -2. * c324 * c203;
            const double c403 = 0.031090690869654895034 * ( c400 + 2. * ( c145 * c201 + c55 * c400) ) ;
            const double c404 =  - ( c148 * c402 + c147 * c403) ;
            const double c405 = 0.016681137650787305 * ( c146 * c204 + c59 * c401 + c149 * c202 + c57 * c404) ;
            const double c406 = c205 * c150;
            const double c407 = c405 / c151 - c406 / c330;
            const double c408 = 0.031090690869654895034 * ( c123 * c206 + c41 * c407) ;
            const double c409 =  - c208 * c154;
            const double c410 = c409 / c211;
            const double c411 =  - c208 * c156;
            const double c412 = c411 / c211;
            const double c413 = c155 * c157 + c3 * c410 + c157 * c155 + c2 * c412;
            const double c414 = 2. * ( std::pow(c155, 2) + c5 * c410) ;
            const double c415 = c158 * c159 + c7 * c413 + c159 * c158 + c4 * c414;
            const double c416 =  - c208 * c161;
            const double c417 = c416 / c211;
            const double c418 =  - c208 * c163;
            const double c419 = c418 / c211;
            const double c420 = 0.5 * ( 1.33333333333333333333 * ( c162 * c340 + c90 * c417)  + 1.33333333333333333333 * ( c164 * c343 + c93 * c419) ) ;
            const double c421 = 0.0337738 * ( c339 + c165 * c88 + c20 * c420) ;
            const double c422 = 4. * ( c155 * c347 + c106 * c410) ;
            const double c423 = c349 + c165 * c115 + c37 * c420;
            const double c424 = ( c160 * c166 + c24 * c415 + c166 * c160 + c8 * c421)  / c26 - c268 + ( c167 * c168 + c38 * c422 + c168 * c167 + c32 * c423)  / c25;
            const double c425 = 0.5 * 0.66666666666666666666 * ( c162 * c353 + c120 * c417)  + 0.5 * 0.66666666666666666666 * ( c164 * c354 + c121 * c419) ;
            const double c426 = 3. * ( c170 * c352 + c119 * c425) ;
            const double c427 = c170 * c129 + c46 * c425 + c358;
            const double c428 = c172 + c1 * c427 + c172;
            const double c429 = -2. * ( c173 * c357 + c124 * c428) ;
            const double c430 = c42 * c429;
            const double c431 = 0.016681137650787305 * c430;
            const double c432 = c181 * c176;
            const double c433 = c177 * c169;
            const double c434 = 0.031090690869654895034 * c426;
            const double c435 = c39 * c434 + c433;
            const double c436 = c368 * c178;
            const double c437 =  - ( c424 / c52 - c433 / c139 - ( c435 / c139 - c436 / c314) ) ;
            const double c438 = c179 * c180 + c136 * c437;
            const double c439 = 0.031090690869654895034 * c438;
            const double c440 = c51 * c439 + c432;
            const double c441 = c374 * c182;
            const double c442 = c431 / c54 - c432 / c144 - ( c440 / c144 - c441 / c321) ;
            const double c443 = c175 * c183 + c56 * c430 + c183 * c175 + c50 * c442;
            const double c444 = 0.031090690869654895034 * ( c442 + 2. * ( std::pow(c183, 2) + c55 * c442) ) ;
            const double c445 =  - ( c185 * c378 + c147 * c444) ;
            const double c446 = 0.016681137650787305 * ( c184 * c186 + c59 * c443 + c186 * c184 + c57 * c445) ;
            const double c447 = std::pow(c187, 2);
            const double c448 = c446 / c151 - c447 / c330;
            const double c449 = c424 + 0.031090690869654895034 * ( c171 * c188 + c61 * c426 + c188 * c171 + c41 * c448) ;
            const double c450 = 0.016681137650787305 * c174;
            const double c451 = c181 * c190;
            const double c452 = c450 / c54 - c451 / c144;
            const double c453 = c175 * c191 + c56 * c174 + c183 * c49 + c50 * c452;
            const double c454 = 0.031090690869654895034 * ( c452 + 2. * ( c183 * c191 + c55 * c452) ) ;
            const double c455 =  - ( c185 * c389 + c147 * c454) ;
            const double c456 = 0.016681137650787305 * ( c184 * c194 + c59 * c453 + c186 * c192 + c57 * c455) ;
            const double c457 = c195 * c187;
            const double c458 = c456 / c151 - c457 / c330;
            const double c459 = 0.031090690869654895034 * ( c171 * c196 + c41 * c458) ;
            const double c460 = c197 + c1 * c459;
            const double c461 = 2. * c174;
            const double c462 = 0.016681137650787305 * c461;
            const double c463 = c181 * c200;
            const double c464 = c462 / c54 - c463 / c144;
            const double c465 = c175 * c201 + c56 * c461 + c183 * c199 + c50 * c464;
            const double c466 = 0.031090690869654895034 * ( c464 + 2. * ( c183 * c201 + c55 * c464) ) ;
            const double c467 =  - ( c185 * c402 + c147 * c466) ;
            const double c468 = 0.016681137650787305 * ( c184 * c204 + c59 * c465 + c186 * c202 + c57 * c467) ;
            const double c469 = c205 * c187;
            const double c470 = c468 / c151 - c469 / c330;
            const double c471 = 0.031090690869654895034 * ( c171 * c206 + c41 * c470) ;
            const double c472 = c49 * c191 + c191 * c49;
            const double c473 = 0.031090690869654895034 * 2. * std::pow(c191, 2);
            const double c474 =  - ( c193 * c389 + c147 * c473) ;
            const double c475 = 0.016681137650787305 * ( c192 * c194 + c59 * c472 + c194 * c192 + c57 * c474) ;
            const double c476 = std::pow(c195, 2);
            const double c477 = c475 / c151 - c476 / c330;
            const double c478 = 0.031090690869654895034 * c41 * c477;
            const double c479 = c1 * c478;
            const double c480 = c49 * c201 + c191 * c199;
            const double c481 = 0.031090690869654895034 * 2. * c191 * c201;
            const double c482 =  - ( c193 * c402 + c147 * c481) ;
            const double c483 = 0.016681137650787305 * ( c192 * c204 + c59 * c480 + c194 * c202 + c57 * c482) ;
            const double c484 = c205 * c195;
            const double c485 = c483 / c151 - c484 / c330;
            const double c486 = 0.031090690869654895034 * c41 * c485;
            const double c487 = c199 * c201 + c201 * c199;
            const double c488 = 0.031090690869654895034 * 2. * std::pow(c201, 2);
            const double c489 =  - ( c203 * c402 + c147 * c488) ;
            const double c490 = 0.016681137650787305 * ( c202 * c204 + c59 * c487 + c204 * c202 + c57 * c489) ;
            const double c491 = std::pow(c205, 2);
            const double c492 = c490 / c151 - c491 / c330;
            const double c493 = 0.031090690869654895034 * c41 * c492;
            const double c494 = c199 * c191 + c201 * c49;
            const double c495 = 0.031090690869654895034 * 2. * c201 * c191;
            const double c496 =  - ( c203 * c389 + c147 * c495) ;
            const double c497 = 0.016681137650787305 * ( c202 * c194 + c59 * c494 + c204 * c192 + c57 * c496) ;
            const double c498 = c195 * c205;
            const double c499 = c497 / c151 - c498 / c330;
            const double c500 = 0.031090690869654895034 * c41 * c499;
            if (rhoa >= eps)
                result.d2e_drara = c153 + c153 + c1 * c332;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c189 + c153 + c1 * c384;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c396;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c207 + c1 * c408;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c396;
            if (rhob >= eps)
                result.d2e_drbrb = c189 + c189 + c1 * c449;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c460;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c207 + c1 * c471;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c460;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c479;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * c486;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c479;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * c493;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * c500;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c479;


            if (n < 3)
                return result;

            // Third derivatives

            const double c501 = c97 * c218;
            const double c502 = c70 * c257;
            const double c503 = c69 * c216;
            const double c504 = c68 * c217;
            const double c505 = c67 * c212;
            const double c506 = c65 * c215;
            const double c507 = 2. * c63;
            const double c508 = 2. * c64 * c208;
            const double c509 = std::pow(c211, 2);
            const double c510 = ( c508 * c210)  / c509;
            const double c511 = (  - c507)  / c211 - c510;
            const double c512 = 2. * c66;
            const double c513 = ( c508 * c214)  / c509;
            const double c514 = c96 * c243;
            const double c515 = c88 * c256;
            const double c516 = c87 * c226;
            const double c517 = c76 * c242;
            const double c518 = 0.33333333333333333333 * ( c220 * c224 + c74 * -0.66666666666666666666 * ( c74 * -1.66666666666666666666 * std::pow(c10, -2.66666666666666666666) * c74 + c219 * c224)  + c224 * c220 + c71 * ( (  - c72 * 2. * c43)  / c223 - ( 2. * c73 * c221 * c222)  / std::pow(c223, 2)) ) ;
            const double c519 = 0.25 * c518;
            const double c520 = c228 * c227;
            const double c521 = c519 / c78 - c520 / c230 - ( ( c77 * 2. * c231 + c520)  / c230 - ( 2. * c78 * c228 * c229)  / std::pow(c230, 2)) ;
            const double c522 = c79 * c225;
            const double c523 = c75 * c231;
            const double c524 = c522 + c523 + c225 * c79 + c14 * c518 + c523 + c522 + c231 * c75 + c11 * c521;
            const double c525 = 2. * ( 2. * c77 * c227 + c227 * c77 + c13 * c519) ;
            const double c526 = c236 * c235;
            const double c527 = c85 * c239;
            const double c528 = c23 * ( c516 + c517 + c226 * c87 + c19 * 0.0278125 * c518 + c517 + c516 + c242 * c76 + c12 * ( ( (  - 0.0337738 * ( 10.357 * c521 + 0.905775 * c518 + 0.220065 * c524 + 0.49671 * c525) )  / c84 - c526 / c238 - ( ( c83 * 2. * ( std::pow(c82, 2) + c17 * c234)  + c526)  / c238 - ( 2. * c84 * c236 * c237)  / std::pow(c238, 2)) )  / c86 - c527 / c241 - ( ( 2. * c527)  / c241 - ( 2. * c86 * c85 * c240)  / std::pow(c241, 2)) ) ) ;
            const double c529 = c256 * c88;
            const double c530 = std::pow(c21, -1.66666666666666666666);
            const double c531 = 2. * c91;
            const double c532 = ( c508 * c249)  / c509;
            const double c533 = (  - c531)  / c211 - c532;
            const double c534 = std::pow(c22, -1.66666666666666666666);
            const double c535 = 2. * c94;
            const double c536 = ( c508 * c254)  / c509;
            const double c537 = (  - c535)  / c211 - c536;
            const double c538 = 0.5 * ( 1.33333333333333333333 * ( c247 * c250 + c92 * 0.33333333333333333333 * ( c92 * -0.66666666666666666666 * c530 * c92 + c246 * c250)  + c250 * c247 + c90 * c533)  + 1.33333333333333333333 * ( c252 * c255 + c95 * 0.33333333333333333333 * ( c95 * -0.66666666666666666666 * c534 * c95 + c251 * c255)  + c255 * c252 + c93 * c537) ) ;
            const double c539 = c104 * c258;
            const double c540 = c98 * c267;
            const double c541 = c261 * c260;
            const double c542 = c102 * c264;
            const double c543 = 0.0621814 * ( c539 + c540 + c258 * c104 + c30 * 0.053425 * c518 + c540 + c539 + c267 * c98 + c27 * ( ( (  - 0.0621814 * ( 7.5957 * c521 + 0.8969 * c518 + 0.40955 * c524 + 0.49294 * c525) )  / c101 - c541 / c263 - ( ( c100 * 2. * ( std::pow(c99, 2) + c28 * c259)  + c541)  / c263 - ( 2. * c101 * c261 * c262)  / std::pow(c263, 2)) )  / c103 - c542 / c266 - ( ( 2. * c542)  / c266 - ( 2. * c103 * c102 * c265)  / std::pow(c266, 2)) ) ) ;
            const double c544 = c117 * c270;
            const double c545 = c107 * c284;
            const double c546 = c96 * c281;
            const double c547 = c115 * c256;
            const double c548 = c114 * c271;
            const double c549 = c108 * c280;
            const double c550 = c274 * c273;
            const double c551 = c112 * c277;
            const double c552 = c23 * ( c543 - 0.0310907 * ( c548 + c549 + c271 * c114 + c36 * 0.05137 * c518 + c549 + c548 + c280 * c108 + c33 * ( ( (  - 0.0310907 * ( 14.1189 * c521 + 1.549425 * c518 + 0.84155 * c524 + 0.62517 * c525) )  / c111 - c550 / c276 - ( ( c110 * 2. * ( std::pow(c109, 2) + c34 * c272)  + c550)  / c276 - ( 2. * c111 * c274 * c275)  / std::pow(c276, 2)) )  / c113 - c551 / c279 - ( ( 2. * c551)  / c279 - ( 2. * c113 * c112 * c278)  / std::pow(c279, 2)) ) ) ) ;
            const double c553 = c256 * c115;
            const double c554 = ( c501 + c502 + c218 * c97 + c24 * ( c503 + c504 + c216 * c69 + c7 * ( c505 + c506 + c212 * c67 + c3 * c511 + c506 + c505 + c215 * c65 + c2 * ( (  - c512)  / c211 - c513) )  + c504 + c503 + c217 * c68 + c4 * 2. * ( 2. * c65 * c212 + c212 * c65 + c5 * c511) )  + c502 + c501 + c257 * c70 + c8 * 0.0337738 * ( c514 + c515 + c243 * c96 + c528 + c515 + c514 + c529 + c20 * c538) )  / c26 - c543 + ( c544 + c545 + c270 * c117 + c38 * 4. * ( c269 * c212 + c65 * 3. * ( c65 * c69 + c6 * c212)  + c212 * c269 + c106 * c511)  + c545 + c544 + c284 * c107 + c32 * ( c546 + c547 + c281 * c96 + c552 + c547 + c546 + c553 + c37 * c538) )  / c25;
            const double c555 = c152 * c292;
            const double c556 = c123 * c331;
            const double c557 = std::pow(c21, -2.33333333333333333333);
            const double c558 = std::pow(c22, -2.33333333333333333333);
            const double c559 = 0.5 * 0.66666666666666666666 * ( c288 * c250 + c92 * -0.33333333333333333333 * ( c92 * -1.33333333333333333333 * c557 * c92 + c287 * c250)  + c250 * c288 + c120 * c533)  + 0.5 * 0.66666666666666666666 * ( c290 * c255 + c95 * -0.33333333333333333333 * ( c95 * -1.33333333333333333333 * c558 * c95 + c289 * c255)  + c255 * c290 + c121 * c537) ;
            const double c560 = 3. * ( c286 * c291 + c122 * 2. * ( std::pow(c122, 2) + c40 * c291)  + c291 * c286 + c119 * c559) ;
            const double c561 = c149 * c323;
            const double c562 = c146 * c327;
            const double c563 = c145 * c306;
            const double c564 = c134 * c322;
            const double c565 = std::pow(c48, -5);
            const double c566 = c129 * c291;
            const double c567 = c122 * c301;
            const double c568 = c291 * c129;
            const double c569 = c297 * c296;
            const double c570 = c40 * 2. * ( ( 0.33333333333333333333 * c125 * -0.66666666666666666666 * c125 * -1.66666666666666666666 * std::pow(c44, -2.66666666666666666666) * c125)  / Pi / c127 - c569 / c299 - ( ( c126 * 2. * c300 + c569)  / c299 - ( 2. * c127 * c297 * c298)  / std::pow(c299, 2)) ) ;
            const double c571 = c42 * -2. * ( c294 * c304 + c132 * -3. * ( c132 * -4. * c565 * c132 + c293 * c304)  + c304 * c294 + c124 * ( c303 + c303 + c1 * ( c566 + c567 + c568 + c46 * c559 + c567 + c566 + c301 * c122 + c570)  + c303) ) ;
            const double c572 = c142 * c307;
            const double c573 = c135 * c317 + c572;
            const double c574 = c137 * c285;
            const double c575 = c118 * c310 + c574;
            const double c576 = c312 * c311;
            const double c577 = std::pow(c314, 2);
            const double c578 = c319 * c318;
            const double c579 = std::pow(c321, 2);
            const double c580 = ( 0.016681137650787305 * c571)  / c54 - c572 / c144 - ( c573 / c144 - ( c319 * c308)  / c321)  - ( ( c317 * c135 + c51 * 0.031090690869654895034 * ( c141 * c315 + c140 * c316 + c315 * c141 + c136 * (  - ( c554 / c52 - c574 / c139 - ( c575 / c139 - ( c312 * c309)  / c314)  - ( ( c310 * c118 + c39 * 0.031090690869654895034 * c560 + c575)  / c139 - c576 / c314 - ( ( c138 * 2. * ( std::pow(c137, 2) + c52 * c310)  + c576)  / c314 - ( 2. * c139 * c312 * c313)  / c577) ) ) ) )  + c573)  / c144 - c578 / c321 - ( ( c143 * 2. * ( std::pow(c142, 2) + c54 * c317)  + c578)  / c321 - ( 2. * c144 * c319 * c320)  / c579) ) ;
            const double c581 = std::pow(c58, -4);
            const double c582 = c150 * c328;
            const double c583 = std::pow(c330, 2);
            const double c584 = c97 * c338;
            const double c585 = c70 * c346;
            const double c586 = c69 * c336;
            const double c587 = c68 * c337;
            const double c588 = c67 * c334;
            const double c589 = c65 * c335;
            const double c590 = 2. * c208;
            const double c591 = c507 + c590;
            const double c592 = (  - c591)  / c211 - c510;
            const double c593 = c512 - c590;
            const double c594 = c88 * c345;
            const double c595 = c243 * c165 + c528;
            const double c596 = c594 + c514;
            const double c597 = -0.66666666666666666666 * c530 * c162;
            const double c598 = 1.9999999999999998 * c208;
            const double c599 = c531 + c598;
            const double c600 = (  - c599)  / c211 - c532;
            const double c601 = -0.66666666666666666666 * c534 * c164;
            const double c602 = c535 - c598;
            const double c603 = (  - c602)  / c211 - c536;
            const double c604 = 0.5 * ( 1.33333333333333333333 * ( c247 * c342 + c92 * 0.33333333333333333333 * ( c92 * c597 + c246 * c342)  + c250 * c340 + c90 * c600)  + 1.33333333333333333333 * ( c252 * c344 + c95 * 0.33333333333333333333 * ( c95 * c601 + c251 * c344)  + c255 * c343 + c93 * c603) ) ;
            const double c605 = c117 * c348;
            const double c606 = c107 * c350;
            const double c607 = c115 * c345;
            const double c608 = c281 * c165 + c552;
            const double c609 = c607 + c546;
            const double c610 = ( c584 + c585 + c218 * c166 + c24 * ( c586 + c587 + c216 * c159 + c7 * ( c588 + c589 + c212 * c157 + c3 * c592 + c589 + c588 + c215 * c155 + c2 * ( (  - c593)  / c211 - c513) )  + c587 + c586 + c217 * c158 + c4 * 2. * ( 2. * c65 * c334 + c212 * c155 + c5 * c592) )  + c585 + c584 + c257 * c160 + c8 * 0.0337738 * ( c514 + c594 + c595 + c596 + c529 + c20 * c604) )  / c26 - c543 + ( c605 + c606 + c270 * c168 + c38 * 4. * ( c269 * c334 + c65 * 3. * ( c65 * c159 + c6 * c334)  + c212 * c347 + c106 * c592)  + c606 + c605 + c284 * c167 + c32 * ( c546 + c607 + c608 + c609 + c553 + c37 * c604) )  / c25;
            const double c611 = c152 * c356;
            const double c612 = c123 * c383;
            const double c613 = -1.33333333333333333333 * c557 * c162;
            const double c614 = -1.33333333333333333333 * c558 * c164;
            const double c615 = 0.5 * 0.66666666666666666666 * ( c288 * c342 + c92 * -0.33333333333333333333 * ( c92 * c613 + c287 * c342)  + c250 * c353 + c120 * c600)  + 0.5 * 0.66666666666666666666 * ( c290 * c344 + c95 * -0.33333333333333333333 * ( c95 * c614 + c289 * c344)  + c255 * c354 + c121 * c603) ;
            const double c616 = 3. * ( c286 * c355 + c122 * 2. * ( c122 * c170 + c40 * c355)  + c291 * c352 + c119 * c615) ;
            const double c617 = c149 * c377;
            const double c618 = c146 * c380;
            const double c619 = c145 * c362;
            const double c620 = c134 * c376;
            const double c621 = -4. * c565 * c173;
            const double c622 = c129 * c355;
            const double c623 = c622 + c567;
            const double c624 = c301 * c170 + c570;
            const double c625 = c42 * -2. * ( c294 * c360 + c132 * -3. * ( c132 * c621 + c293 * c360)  + c304 * c357 + c124 * ( c359 + c303 + c1 * ( c623 + c568 + c46 * c615 + c567 + c622 + c624)  + c359) ) ;
            const double c626 = c135 * c372 + c142 * c363;
            const double c627 = c118 * c366 + c137 * c351;
            const double c628 = 2. * c139 * c368;
            const double c629 = 2. * c144 * c374;
            const double c630 = ( 0.016681137650787305 * c625)  / c54 - ( c181 * c307)  / c144 - ( c626 / c144 - ( c374 * c308)  / c321)  - ( ( c317 * c176 + c51 * 0.031090690869654895034 * ( c141 * c370 + c140 * c371 + c315 * c180 + c136 * (  - ( c610 / c52 - ( c177 * c285)  / c139 - ( c627 / c139 - ( c368 * c309)  / c314)  - ( ( c310 * c169 + c39 * 0.031090690869654895034 * c616 + c627)  / c139 - ( c368 * c311)  / c314 - ( ( c138 * 2. * ( c137 * c177 + c52 * c366)  + c312 * c367)  / c314 - ( c628 * c313)  / c577) ) ) ) )  + c626)  / c144 - ( c374 * c318)  / c321 - ( ( c143 * 2. * ( c142 * c181 + c54 * c372)  + c319 * c373)  / c321 - ( c629 * c320)  / c579) ) ;
            const double c631 = -3. * c581 * c185;
            const double c632 = 2. * c151 * c187;
            const double c633 = c123 * c394;
            const double c634 = c149 * c388;
            const double c635 = c146 * c391;
            const double c636 = c145 * c133;
            const double c637 = c134 * c387;
            const double c638 = c142 * c385;
            const double c639 = ( 0.016681137650787305 * c305)  / c54 - c638 / c144 - ( ( c317 * c190 + c638)  / c144 - ( c319 * c386)  / c321) ;
            const double c640 = -3. * c581 * c193;
            const double c641 = 2. * c151 * c195;
            const double c642 = c395 + c395 + c1 * 0.031090690869654895034 * ( c633 + c292 * c196 + c633 + c41 * ( ( 0.016681137650787305 * ( c634 + c635 + c323 * c194 + c59 * ( c636 + c637 + c306 * c191 + c56 * c305 + c637 + c636 + c322 * c49 + c50 * c639)  + c635 + c634 + c327 * c192 + c57 * (  - ( c325 * c390 + c148 * -2. * ( c148 * c640 + c324 * c390)  + c326 * c389 + c147 * 0.031090690869654895034 * ( c639 + 2. * ( 2. * c145 * c387 + c322 * c191 + c55 * c639) ) ) ) ) )  / c151 - ( c195 * c328)  / c330 - ( ( 2. * c150 * c392)  / c330 - ( c641 * c329)  / c583) ) ) ;
            const double c643 = c123 * c407;
            const double c644 = c149 * c401;
            const double c645 = c146 * c404;
            const double c646 = c145 * c397;
            const double c647 = c134 * c400;
            const double c648 = 2. * c305;
            const double c649 = c142 * c398;
            const double c650 = ( 0.016681137650787305 * c648)  / c54 - c649 / c144 - ( ( c317 * c200 + c649)  / c144 - ( c319 * c399)  / c321) ;
            const double c651 = -3. * c581 * c203;
            const double c652 = 2. * c151 * c205;
            const double c653 = ( -2. * c208)  / c211;
            const double c654 = c653 - ( c591 / c211 - ( c508 * c209)  / c509) ;
            const double c655 = c165 * c243;
            const double c656 = c88 * c420;
            const double c657 = c655 + c656 + c595;
            const double c658 = 0.33333333333333333333 * ( c162 * c597 + c246 * c417) ;
            const double c659 = ( -1.9999999999999998 * c208)  / c211;
            const double c660 = c659 - ( c599 / c211 - ( c508 * c248)  / c509) ;
            const double c661 = 0.33333333333333333333 * ( c164 * c601 + c251 * c419) ;
            const double c662 =  - ( c659 + c602 / c211 - ( c508 * c253)  / c509) ;
            const double c663 = 0.5 * ( 1.33333333333333333333 * ( c340 * c342 + c92 * c658 + c342 * c340 + c90 * c660)  + 1.33333333333333333333 * ( c343 * c344 + c95 * c661 + c344 * c343 + c93 * c662) ) ;
            const double c664 = 3. * ( c155 * c159 + c6 * c410) ;
            const double c665 = c165 * c281;
            const double c666 = c115 * c420;
            const double c667 = c665 + c666 + c608;
            const double c668 = ( c166 * c338 + c70 * c421 + c338 * c166 + c24 * ( c159 * c336 + c68 * c414 + c336 * c159 + c7 * ( c157 * c334 + c65 * c412 + c334 * c157 + c3 * c654 + c155 * c335 + c67 * c410 + c335 * c155 + c2 * (  - ( c653 + c593 / c211 - ( c508 * c213)  / c509) ) )  + c158 * c337 + c69 * c413 + c337 * c158 + c4 * 2. * ( c155 * c334 + c65 * c410 + c334 * c155 + c5 * c654) )  + c160 * c346 + c97 * c415 + c346 * c160 + c8 * 0.0337738 * ( c657 + c596 + c345 * c88 + c20 * c663) )  / c26 - c543 + ( c168 * c348 + c107 * c423 + c348 * c168 + c38 * 4. * ( c347 * c334 + c65 * c664 + c334 * c347 + c106 * c654)  + c167 * c350 + c117 * c422 + c350 * c167 + c32 * ( c667 + c609 + c345 * c115 + c37 * c663) )  / c25;
            const double c669 = 2. * ( std::pow(c170, 2) + c40 * c425) ;
            const double c670 = -0.33333333333333333333 * ( c162 * c613 + c287 * c417) ;
            const double c671 = -0.33333333333333333333 * ( c164 * c614 + c289 * c419) ;
            const double c672 = 0.5 * 0.66666666666666666666 * ( c353 * c342 + c92 * c670 + c342 * c353 + c120 * c660)  + 0.5 * 0.66666666666666666666 * ( c354 * c344 + c95 * c671 + c344 * c354 + c121 * c662) ;
            const double c673 = 3. * ( c352 * c355 + c122 * c669 + c355 * c352 + c119 * c672) ;
            const double c674 = -3. * ( c173 * c621 + c293 * c428) ;
            const double c675 = c170 * c301;
            const double c676 = c129 * c425;
            const double c677 = c675 + c676 + c624;
            const double c678 = c42 * -2. * ( c357 * c360 + c132 * c674 + c360 * c357 + c124 * ( c359 + c359 + c1 * ( c623 + c355 * c129 + c46 * c672 + c677)  + c427) ) ;
            const double c679 = c181 * c363;
            const double c680 = c177 * c351;
            const double c681 = c368 * c367;
            const double c682 = 2. * ( std::pow(c177, 2) + c52 * c434) ;
            const double c683 = c374 * c373;
            const double c684 = 2. * ( std::pow(c181, 2) + c54 * c439) ;
            const double c685 = ( 0.016681137650787305 * c678)  / c54 - c679 / c144 - ( ( c135 * c439 + c679)  / c144 - ( c374 * c364)  / c321)  - ( ( c372 * c176 + c51 * 0.031090690869654895034 * ( c180 * c370 + c140 * c438 + c370 * c180 + c136 * (  - ( c668 / c52 - c680 / c139 - ( ( c118 * c434 + c680)  / c139 - ( c368 * c365)  / c314)  - ( ( c366 * c169 + c39 * 0.031090690869654895034 * c673 + c169 * c366 + c137 * c424)  / c139 - c681 / c314 - ( ( c138 * c682 + c681)  / c314 - ( c628 * c369)  / c577) ) ) ) )  + c176 * c372 + c142 * c431)  / c144 - c683 / c321 - ( ( c143 * c684 + c683)  / c321 - ( c629 * c375)  / c579) ) ;
            const double c686 = -2. * ( c185 * c631 + c324 * c444) ;
            const double c687 = c187 * c381;
            const double c688 = ( 0.016681137650787305 * c361)  / c54 - ( c181 * c385)  / c144 - ( ( c372 * c190 + c142 * c450)  / c144 - ( c374 * c386)  / c321) ;
            const double c689 = -2. * ( c185 * c640 + c324 * c454) ;
            const double c690 = c459 + c395 + c1 * 0.031090690869654895034 * ( c123 * c458 + c356 * c196 + c171 * c394 + c41 * ( ( 0.016681137650787305 * ( c186 * c388 + c146 * c455 + c377 * c194 + c59 * ( c183 * c133 + c134 * c452 + c362 * c191 + c56 * c361 + c175 * c387 + c145 * c174 + c376 * c49 + c50 * c688)  + c184 * c391 + c149 * c453 + c380 * c192 + c57 * (  - ( c378 * c390 + c148 * c689 + c379 * c389 + c147 * 0.031090690869654895034 * ( c688 + 2. * ( c183 * c387 + c145 * c452 + c376 * c191 + c55 * c688) ) ) ) ) )  / c151 - ( c195 * c381)  / c330 - ( ( c150 * c456 + c187 * c392)  / c330 - ( c641 * c382)  / c583) ) ) ;
            const double c691 = 2. * c361;
            const double c692 = ( 0.016681137650787305 * c691)  / c54 - ( c181 * c398)  / c144 - ( ( c372 * c200 + c142 * c462)  / c144 - ( c374 * c399)  / c321) ;
            const double c693 = -2. * ( c185 * c651 + c324 * c466) ;
            const double c694 = -2. * ( c193 * c640 + c324 * c473) ;
            const double c695 = c195 * c392;
            const double c696 = c478 + c1 * 0.031090690869654895034 * ( c123 * c477 + c41 * ( ( 0.016681137650787305 * ( c194 * c388 + c146 * c474 + c388 * c194 + c59 * ( c191 * c133 + c133 * c191 + c49 * c387 + c387 * c49)  + c192 * c391 + c149 * c472 + c391 * c192 + c57 * (  - ( c389 * c390 + c148 * c694 + c390 * c389 + c147 * 0.031090690869654895034 * 2. * ( c191 * c387 + c387 * c191) ) ) ) )  / c151 - c695 / c330 - ( ( c150 * c475 + c695)  / c330 - ( c641 * c393)  / c583) ) ) ;
            const double c697 = -2. * ( c193 * c651 + c324 * c481) ;
            const double c698 = c205 * c392;
            const double c699 = c195 * c405;
            const double c700 = -2. * ( c203 * c651 + c324 * c488) ;
            const double c701 = c205 * c405;
            const double c702 = -2. * ( c203 * c640 + c324 * c495) ;
            const double c703 = c166 * c415;
            const double c704 = c160 * c421;
            const double c705 = c159 * c413;
            const double c706 = c158 * c414;
            const double c707 = c157 * c410;
            const double c708 = c155 * c412;
            const double c709 = (  - 2. * c154)  / c211 - ( c508 * c409)  / c509;
            const double c710 = (  - 2. * c161)  / c211 - ( c508 * c416)  / c509;
            const double c711 = (  - 2. * c163)  / c211 - ( c508 * c418)  / c509;
            const double c712 = 0.5 * ( 1.33333333333333333333 * ( c340 * c417 + c162 * c658 + c417 * c340 + c90 * c710)  + 1.33333333333333333333 * ( c343 * c419 + c164 * c661 + c419 * c343 + c93 * c711) ) ;
            const double c713 = c168 * c422;
            const double c714 = c167 * c423;
            const double c715 = ( c703 + c704 + c415 * c166 + c24 * ( c705 + c706 + c413 * c159 + c7 * ( c707 + c708 + c410 * c157 + c3 * c709 + c708 + c707 + c412 * c155 + c2 * ( (  - 2. * c156)  / c211 - ( c508 * c411)  / c509) )  + c706 + c705 + c414 * c158 + c4 * 2. * ( 2. * c155 * c410 + c410 * c155 + c5 * c709) )  + c704 + c703 + c421 * c160 + c8 * 0.0337738 * ( c657 + c656 + c655 + c420 * c88 + c20 * c712) )  / c26 - c543 + ( c713 + c714 + c422 * c168 + c38 * 4. * ( c347 * c410 + c155 * c664 + c410 * c347 + c106 * c709)  + c714 + c713 + c423 * c167 + c32 * ( c667 + c666 + c665 + c420 * c115 + c37 * c712) )  / c25;
            const double c716 = c188 * c426;
            const double c717 = c171 * c448;
            const double c718 = 0.5 * 0.66666666666666666666 * ( c353 * c417 + c162 * c670 + c417 * c353 + c120 * c710)  + 0.5 * 0.66666666666666666666 * ( c354 * c419 + c164 * c671 + c419 * c354 + c121 * c711) ;
            const double c719 = 3. * ( c352 * c425 + c170 * c669 + c425 * c352 + c119 * c718) ;
            const double c720 = c186 * c443;
            const double c721 = c184 * c445;
            const double c722 = c183 * c430;
            const double c723 = c175 * c442;
            const double c724 = c42 * -2. * ( c357 * c428 + c173 * c674 + c428 * c357 + c124 * ( c427 + c427 + c1 * ( c676 + c675 + c425 * c129 + c46 * c718 + c677)  + c427) ) ;
            const double c725 = c181 * c431;
            const double c726 = c176 * c439 + c725;
            const double c727 = c177 * c424;
            const double c728 = c169 * c434 + c727;
            const double c729 = c368 * c435;
            const double c730 = c374 * c440;
            const double c731 = ( 0.016681137650787305 * c724)  / c54 - c725 / c144 - ( c726 / c144 - ( c374 * c432)  / c321)  - ( ( c439 * c176 + c51 * 0.031090690869654895034 * ( c180 * c437 + c179 * c438 + c437 * c180 + c136 * (  - ( c715 / c52 - c727 / c139 - ( c728 / c139 - ( c368 * c433)  / c314)  - ( ( c434 * c169 + c39 * 0.031090690869654895034 * c719 + c728)  / c139 - c729 / c314 - ( ( c178 * c682 + c729)  / c314 - ( c628 * c436)  / c577) ) ) ) )  + c726)  / c144 - c730 / c321 - ( ( c182 * c684 + c730)  / c321 - ( c629 * c441)  / c579) ) ;
            const double c732 = c187 * c446;
            const double c733 = c171 * c458;
            const double c734 = c186 * c453;
            const double c735 = c184 * c455;
            const double c736 = c183 * c174;
            const double c737 = c175 * c452;
            const double c738 = c181 * c450;
            const double c739 = ( 0.016681137650787305 * c429)  / c54 - c738 / c144 - ( ( c439 * c190 + c738)  / c144 - ( c374 * c451)  / c321) ;
            const double c740 = c459 + c459 + c1 * 0.031090690869654895034 * ( c733 + c426 * c196 + c733 + c41 * ( ( 0.016681137650787305 * ( c734 + c735 + c443 * c194 + c59 * ( c736 + c737 + c430 * c191 + c56 * c429 + c737 + c736 + c442 * c49 + c50 * c739)  + c735 + c734 + c445 * c192 + c57 * (  - ( c378 * c454 + c185 * c689 + c444 * c389 + c147 * 0.031090690869654895034 * ( c739 + 2. * ( 2. * c183 * c452 + c442 * c191 + c55 * c739) ) ) ) ) )  / c151 - ( c195 * c446)  / c330 - ( ( 2. * c187 * c456)  / c330 - ( c641 * c447)  / c583) ) ) ;
            const double c741 = c171 * c470;
            const double c742 = c186 * c465;
            const double c743 = c184 * c467;
            const double c744 = c183 * c461;
            const double c745 = c175 * c464;
            const double c746 = 2. * c429;
            const double c747 = c181 * c462;
            const double c748 = ( 0.016681137650787305 * c746)  / c54 - c747 / c144 - ( ( c439 * c200 + c747)  / c144 - ( c374 * c463)  / c321) ;
            const double c749 = c195 * c456;
            const double c750 = c478 + c1 * 0.031090690869654895034 * ( c171 * c477 + c41 * ( ( 0.016681137650787305 * ( c194 * c453 + c184 * c474 + c453 * c194 + c59 * ( c191 * c174 + c174 * c191 + c49 * c452 + c452 * c49)  + c192 * c455 + c186 * c472 + c455 * c192 + c57 * (  - ( c389 * c454 + c185 * c694 + c454 * c389 + c147 * 0.031090690869654895034 * 2. * ( c191 * c452 + c452 * c191) ) ) ) )  / c151 - c749 / c330 - ( ( c187 * c475 + c749)  / c330 - ( c641 * c457)  / c583) ) ) ;
            const double c751 = c205 * c456;
            const double c752 = c195 * c468;
            const double c753 = c205 * c468;
            const double c754 = c194 * c472;
            const double c755 = c192 * c474;
            const double c756 = c195 * c475;
            const double c757 = c1 * 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c754 + c755 + c472 * c194 + c755 + c754 + c474 * c192 + c57 * (  - ( c389 * c473 + c193 * c694 + c473 * c389) ) ) )  / c151 - c756 / c330 - ( ( 2. * c756)  / c330 - ( c641 * c476)  / c583) ) ;
            const double c758 = c194 * c480;
            const double c759 = c192 * c482;
            const double c760 = c205 * c475;
            const double c761 = c195 * c483;
            const double c762 = c205 * c483;
            const double c763 = c195 * c490;
            const double c764 = c204 * c472;
            const double c765 = c192 * c496;
            const double c766 = c202 * c474;
            const double c767 = c194 * c494;
            const double c768 = c195 * c497;
            const double c769 = c204 * c487;
            const double c770 = c202 * c489;
            const double c771 = c205 * c490;
            const double c772 = c204 * c494;
            const double c773 = c202 * c496;
            if (rhoa >= eps)
                result.d3e_drarara = c332 + c332 + c332 + c1 * ( c554 + 0.031090690869654895034 * ( c555 + c556 + c292 * c152 + c61 * c560 + c556 + c555 + c331 * c123 + c41 * ( ( 0.016681137650787305 * ( c561 + c562 + c323 * c149 + c59 * ( c563 + c564 + c306 * c145 + c56 * c571 + c564 + c563 + c322 * c134 + c50 * c580)  + c562 + c561 + c327 * c146 + c57 * (  - ( c325 * c326 + c148 * -2. * ( c148 * -3. * c581 * c148 + c324 * c326)  + c326 * c325 + c147 * 0.031090690869654895034 * ( c580 + 2. * ( 2. * c145 * c322 + c322 * c145 + c55 * c580) ) ) ) ) )  / c151 - c582 / c330 - ( ( 2. * c582)  / c330 - ( 2. * c151 * c150 * c329)  / c583) ) ) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c384 + c384 + c332 + c1 * ( c610 + 0.031090690869654895034 * ( c611 + c612 + c292 * c188 + c61 * c616 + c612 + c611 + c331 * c171 + c41 * ( ( 0.016681137650787305 * ( c617 + c618 + c323 * c186 + c59 * ( c619 + c620 + c306 * c183 + c56 * c625 + c620 + c619 + c322 * c175 + c50 * c630)  + c618 + c617 + c327 * c184 + c57 * (  - ( c325 * c379 + c148 * -2. * ( c148 * c631 + c324 * c379)  + c326 * c378 + c147 * 0.031090690869654895034 * ( c630 + 2. * ( 2. * c145 * c376 + c322 * c183 + c55 * c630) ) ) ) ) )  / c151 - ( c187 * c328)  / c330 - ( ( 2. * c150 * c381)  / c330 - ( c632 * c329)  / c583) ) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = c642;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_draragab = c408 + c408 + c1 * 0.031090690869654895034 * ( c643 + c292 * c206 + c643 + c41 * ( ( 0.016681137650787305 * ( c644 + c645 + c323 * c204 + c59 * ( c646 + c647 + c306 * c201 + c56 * c648 + c647 + c646 + c322 * c199 + c50 * c650)  + c645 + c644 + c327 * c202 + c57 * (  - ( c325 * c403 + c148 * -2. * ( c148 * c651 + c324 * c403)  + c326 * c402 + c147 * 0.031090690869654895034 * ( c650 + 2. * ( 2. * c145 * c400 + c322 * c201 + c55 * c650) ) ) ) ) )  / c151 - ( c205 * c328)  / c330 - ( ( 2. * c150 * c405)  / c330 - ( c652 * c329)  / c583) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = c642;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c449 + c384 + c384 + c1 * ( c668 + 0.031090690869654895034 * ( c188 * c356 + c123 * c448 + c356 * c188 + c61 * c673 + c171 * c383 + c152 * c426 + c383 * c171 + c41 * ( ( 0.016681137650787305 * ( c186 * c377 + c146 * c445 + c377 * c186 + c59 * ( c183 * c362 + c134 * c442 + c362 * c183 + c56 * c678 + c175 * c376 + c145 * c430 + c376 * c175 + c50 * c685)  + c184 * c380 + c149 * c443 + c380 * c184 + c57 * (  - ( c378 * c379 + c148 * c686 + c379 * c378 + c147 * 0.031090690869654895034 * ( c685 + 2. * ( c183 * c376 + c145 * c442 + c376 * c183 + c55 * c685) ) ) ) ) )  / c151 - c687 / c330 - ( ( c150 * c446 + c687)  / c330 - ( c632 * c382)  / c583) ) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = c690;
            if (rhoa >= eps && rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drarbgab = c471 + c408 + c1 * 0.031090690869654895034 * ( c123 * c470 + c356 * c206 + c171 * c407 + c41 * ( ( 0.016681137650787305 * ( c186 * c401 + c146 * c467 + c377 * c204 + c59 * ( c183 * c397 + c134 * c464 + c362 * c201 + c56 * c691 + c175 * c400 + c145 * c461 + c376 * c199 + c50 * c692)  + c184 * c404 + c149 * c465 + c380 * c202 + c57 * (  - ( c378 * c403 + c148 * c693 + c379 * c402 + c147 * 0.031090690869654895034 * ( c692 + 2. * ( c183 * c400 + c145 * c464 + c376 * c201 + c55 * c692) ) ) ) ) )  / c151 - ( c205 * c381)  / c330 - ( ( c150 * c468 + c187 * c405)  / c330 - ( c652 * c382)  / c583) ) ) ;
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = c690;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = c696;
            if (rhoa >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragaagab = c486 + c1 * 0.031090690869654895034 * ( c123 * c485 + c41 * ( ( 0.016681137650787305 * ( c194 * c401 + c146 * c482 + c388 * c204 + c59 * ( c191 * c397 + c133 * c201 + c49 * c400 + c387 * c199)  + c192 * c404 + c149 * c480 + c391 * c202 + c57 * (  - ( c389 * c403 + c148 * c697 + c390 * c402 + c147 * 0.031090690869654895034 * 2. * ( c191 * c400 + c387 * c201) ) ) ) )  / c151 - c698 / c330 - ( ( c150 * c483 + c699)  / c330 - ( c652 * c393)  / c583) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = c696;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragabgab = c493 + c1 * 0.031090690869654895034 * ( c123 * c492 + c41 * ( ( 0.016681137650787305 * ( c204 * c401 + c146 * c489 + c401 * c204 + c59 * ( c201 * c397 + c397 * c201 + c199 * c400 + c400 * c199)  + c202 * c404 + c149 * c487 + c404 * c202 + c57 * (  - ( c402 * c403 + c148 * c700 + c403 * c402 + c147 * 0.031090690869654895034 * 2. * ( c201 * c400 + c400 * c201) ) ) ) )  / c151 - c701 / c330 - ( ( c150 * c490 + c701)  / c330 - ( c652 * c406)  / c583) ) ) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragabgbb = c500 + c1 * 0.031090690869654895034 * ( c123 * c499 + c41 * ( ( 0.016681137650787305 * ( c204 * c388 + c146 * c496 + c401 * c194 + c59 * ( c201 * c133 + c397 * c191 + c199 * c387 + c400 * c49)  + c202 * c391 + c149 * c494 + c404 * c192 + c57 * (  - ( c402 * c390 + c148 * c702 + c403 * c389 + c147 * 0.031090690869654895034 * 2. * ( c201 * c387 + c400 * c191) ) ) ) )  / c151 - c699 / c330 - ( ( c150 * c497 + c698)  / c330 - ( c641 * c406)  / c583) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = c696;
            if (rhob >= eps)
                result.d3e_drbrbrb = c449 + c449 + c449 + c1 * ( c715 + 0.031090690869654895034 * ( c716 + c717 + c426 * c188 + c61 * c719 + c717 + c716 + c448 * c171 + c41 * ( ( 0.016681137650787305 * ( c720 + c721 + c443 * c186 + c59 * ( c722 + c723 + c430 * c183 + c56 * c724 + c723 + c722 + c442 * c175 + c50 * c731)  + c721 + c720 + c445 * c184 + c57 * (  - ( c378 * c444 + c185 * c686 + c444 * c378 + c147 * 0.031090690869654895034 * ( c731 + 2. * ( 2. * c183 * c442 + c442 * c183 + c55 * c731) ) ) ) ) )  / c151 - c732 / c330 - ( ( 2. * c732)  / c330 - ( c632 * c447)  / c583) ) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = c740;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbrbgab = c471 + c471 + c1 * 0.031090690869654895034 * ( c741 + c426 * c206 + c741 + c41 * ( ( 0.016681137650787305 * ( c742 + c743 + c443 * c204 + c59 * ( c744 + c745 + c430 * c201 + c56 * c746 + c745 + c744 + c442 * c199 + c50 * c748)  + c743 + c742 + c445 * c202 + c57 * (  - ( c378 * c466 + c185 * c693 + c444 * c402 + c147 * 0.031090690869654895034 * ( c748 + 2. * ( 2. * c183 * c464 + c442 * c201 + c55 * c748) ) ) ) ) )  / c151 - ( c205 * c446)  / c330 - ( ( 2. * c187 * c468)  / c330 - ( c652 * c447)  / c583) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = c740;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = c750;
            if (rhob >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgaagab = c486 + c1 * 0.031090690869654895034 * ( c171 * c485 + c41 * ( ( 0.016681137650787305 * ( c194 * c465 + c184 * c482 + c453 * c204 + c59 * ( c191 * c461 + c174 * c201 + c49 * c464 + c452 * c199)  + c192 * c467 + c186 * c480 + c455 * c202 + c57 * (  - ( c389 * c466 + c185 * c697 + c454 * c402 + c147 * 0.031090690869654895034 * 2. * ( c191 * c464 + c452 * c201) ) ) ) )  / c151 - c751 / c330 - ( ( c187 * c483 + c752)  / c330 - ( c652 * c457)  / c583) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = c750;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgabgab = c493 + c1 * 0.031090690869654895034 * ( c171 * c492 + c41 * ( ( 0.016681137650787305 * ( c204 * c465 + c184 * c489 + c465 * c204 + c59 * ( c201 * c461 + c461 * c201 + c199 * c464 + c464 * c199)  + c202 * c467 + c186 * c487 + c467 * c202 + c57 * (  - ( c402 * c466 + c185 * c700 + c466 * c402 + c147 * 0.031090690869654895034 * 2. * ( c201 * c464 + c464 * c201) ) ) ) )  / c151 - c753 / c330 - ( ( c187 * c490 + c753)  / c330 - ( c652 * c469)  / c583) ) ) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgabgbb = c500 + c1 * 0.031090690869654895034 * ( c171 * c499 + c41 * ( ( 0.016681137650787305 * ( c204 * c453 + c184 * c496 + c465 * c194 + c59 * ( c201 * c174 + c461 * c191 + c199 * c452 + c464 * c49)  + c202 * c455 + c186 * c494 + c467 * c192 + c57 * (  - ( c402 * c454 + c185 * c702 + c466 * c389 + c147 * 0.031090690869654895034 * 2. * ( c201 * c452 + c464 * c191) ) ) ) )  / c151 - c752 / c330 - ( ( c187 * c497 + c751)  / c330 - ( c641 * c469)  / c583) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = c750;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = c757;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagaagab = c1 * 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c758 + c759 + c472 * c204 + c759 + c758 + c474 * c202 + c57 * (  - ( c389 * c481 + c193 * c697 + c473 * c402) ) ) )  / c151 - c760 / c330 - ( ( 2. * c761)  / c330 - ( c652 * c476)  / c583) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = c757;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagabgab = c1 * 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c204 * c480 + c192 * c489 + c480 * c204 + c202 * c482 + c194 * c487 + c482 * c202 + c57 * (  - ( c402 * c481 + c193 * c700 + c481 * c402) ) ) )  / c151 - c762 / c330 - ( ( c763 + c762)  / c330 - ( c652 * c484)  / c583) ) ;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagabgbb = c1 * 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c764 + c765 + c480 * c194 + c766 + c767 + c482 * c192 + c57 * (  - ( c402 * c473 + c193 * c702 + c481 * c389) ) ) )  / c151 - c761 / c330 - ( ( c768 + c760)  / c330 - ( c641 * c484)  / c583) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = c757;
            if (std::abs(gammaab) >= eps_gamma)
                result.d3e_dgabgabgab = c1 * 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c769 + c770 + c487 * c204 + c770 + c769 + c489 * c202 + c57 * (  - ( c402 * c488 + c203 * c700 + c488 * c402) ) ) )  / c151 - c771 / c330 - ( ( 2. * c771)  / c330 - ( c652 * c491)  / c583) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgabgbb = c1 * 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c772 + c773 + c487 * c194 + c773 + c772 + c489 * c192 + c57 * (  - ( c402 * c495 + c203 * c702 + c488 * c389) ) ) )  / c151 - c763 / c330 - ( ( 2. * c205 * c497)  / c330 - ( c641 * c491)  / c583) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgbbgbb = c1 * 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c767 + c766 + c494 * c194 + c765 + c764 + c496 * c192 + c57 * (  - ( c389 * c495 + c203 * c694 + c495 * c389) ) ) )  / c151 - c768 / c330 - ( ( c760 + c768)  / c330 - ( c641 * c498)  / c583) ) ;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = c757;


            return result;
        }
    }
}

