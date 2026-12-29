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
        XCFunctionalData tpss_c_functional(
            double rhoa, double rhob,
            double gammaaa, double gammaab, double gammabb,
            double taua, double taub,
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
            // tau vanishes where the density does and, for a single
            // orbital, where its gradient does.  The functionals divide by
            // it, but have a limit there.
            const double eps_tau = 1e-20;
            const double Pi = 3.1415926535897932384626433832795028842;

            XCFunctionalData result;

            if (rhoa + rhob < 2 * eps)
                return result;

            const bool tau_a = taua >= eps_tau;
            const bool tau_b = taub >= eps_tau;
            taua = std::max(taua, eps_tau);
            taub = std::max(taub, eps_tau);

            // The derivatives share their subexpressions, so the variables
            // of each order serve the higher orders too.  They are computed
            // whatever the guards on the derivatives: those keep only the
            // derivatives with respect to a density below eps, a gamma below
            // eps_gamma, or a tau below eps_tau, zero, and the variables only they need may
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
            const double c42 = 2. * gammaab;
            const double c43 = gammaaa + c42 + gammabb;
            const double c44 = std::pow(Pi, 2);
            const double c45 = 3. * c44 * c1;
            const double c46 = std::sqrt(std::pow(c45, 0.33333333333333333333) / Pi);
            const double c47 = 2. * c46;
            const double c48 = c40 * c47;
            const double c49 = c48 * c1;
            const double c50 = std::pow(c49, -2);
            const double c51 = c43 * c50;
            const double c52 = 0.016681137650787305 * c51;
            const double c53 = 0.031090690869654895034 * c41;
            const double c54 =  - c39 / c53;
            const double c55 = 0.031090690869654895034 * std::expm1(c54);
            const double c56 = c52 / c55;
            const double c57 = c56 + 1.;
            const double c58 = c51 * c57;
            const double c59 = 0.031090690869654895034 * ( c56 + std::pow(c56, 2) + 1.) ;
            const double c60 = std::pow(c59, -1);
            const double c61 = 0.016681137650787305 * c58 * c60;
            const double c62 = std::log1p(c61);
            const double c63 = c39 + 0.031090690869654895034 * c41 * c62;
            const double c64 = taua + taub;
            const double c65 = 8. * c1 * c64;
            const double c66 = c43 / c65;
            const double c67 = std::pow(c66, 2);
            const double c68 = 1. - c67;
            const double c69 = horner(c6, 0.53, 0.87, 0.50, 2.26);
            const double c70 = std::pow(rhob, 2);
            const double c71 = rhoa * rhob;
            const double c72 = std::pow(rhoa, 2);
            const double c73 = c70 * gammaaa - 2. * c71 * gammaab + c72 * gammabb;
            const double c74 = std::pow(c1, -4.66666666666666666666);
            const double c75 = c73 * c74;
            const double c76 = std::pow(c2, -1.33333333333333333333) + std::pow(c3, -1.33333333333333333333);
            const double c77 = 0.052242345970467199135 * c75 * c76 + 1.;
            const double c78 = std::pow(c77, -4);
            const double c79 = (rhoa >= eps ? (rhob >= eps ? c69 * c78 : 4.16) : 4.16) + 1.;
            const double c80 = c79 * c67;
            const double c81 = 3. * c44 * rhoa;
            const double c82 = std::sqrt(std::pow(c81, 0.33333333333333333333) / Pi);
            const double c83 = 1.58740105196819947475 * c82 * rhoa;
            const double c84 = std::pow(c83, -2);
            const double c85 = gammaaa * c84;
            const double c86 = 0.016681137650787305 * c85;
            const double c87 = Pi * rhoa;
            const double c88 = 48. / c87;
            const double c89 = std::pow(c88, 0.33333333333333333333);
            const double c90 = 0.05137 * c89 + 1.;
            const double c91 = 0.25 * c89;
            const double c92 = std::sqrt(c91);
            const double c93 = 0.0310907 * ( 14.1189 * c92 + 1.549425 * c89 + 0.84155 * c89 * c92 + 0.62517 * std::pow(c91, 2)) ;
            const double c94 = 1. / c93;
            const double c95 = std::log1p(c94);
            const double c96 = 0.0310907 * c90 * c95;
            const double c97 = c96 / 0.015545345434827447517;
            const double c98 = 0.031090690869654895034 * std::expm1(c97);
            const double c99 = c86 / c98;
            const double c100 = c99 + 1.;
            const double c101 = c85 * c100;
            const double c102 = 0.031090690869654895034 * ( c99 + std::pow(c99, 2) + 1.) ;
            const double c103 = std::pow(c102, -1);
            const double c104 = 0.016681137650787305 * c101 * c103;
            const double c105 = 0.015545345434827447517 * std::log1p(c104) - c96 - c63;
            const double c106 = (c105 >= 0 ? c105 : 0.);
            const double c107 = 3. * c44 * rhob;
            const double c108 = std::sqrt(std::pow(c107, 0.33333333333333333333) / Pi);
            const double c109 = 1.58740105196819947475 * c108 * rhob;
            const double c110 = std::pow(c109, -2);
            const double c111 = gammabb * c110;
            const double c112 = 0.016681137650787305 * c111;
            const double c113 = Pi * rhob;
            const double c114 = 48. / c113;
            const double c115 = std::pow(c114, 0.33333333333333333333);
            const double c116 = 0.05137 * c115 + 1.;
            const double c117 = 0.25 * c115;
            const double c118 = std::sqrt(c117);
            const double c119 = 0.0310907 * ( 14.1189 * c118 + 1.549425 * c115 + 0.84155 * c115 * c118 + 0.62517 * std::pow(c117, 2)) ;
            const double c120 = 1. / c119;
            const double c121 = std::log1p(c120);
            const double c122 = 0.0310907 * c116 * c121;
            const double c123 = c122 / 0.015545345434827447517;
            const double c124 = 0.031090690869654895034 * std::expm1(c123);
            const double c125 = c112 / c124;
            const double c126 = c125 + 1.;
            const double c127 = c111 * c126;
            const double c128 = 0.031090690869654895034 * ( c125 + std::pow(c125, 2) + 1.) ;
            const double c129 = std::pow(c128, -1);
            const double c130 = 0.016681137650787305 * c127 * c129;
            const double c131 = 0.015545345434827447517 * std::log1p(c130) - c122 - c63;
            const double c132 = (c131 >= 0 ? c131 : 0.);
            const double c133 = (rhoa >= eps ? rhoa * c106 : 0.) + (rhob >= eps ? rhob * c132 : 0.);
            const double c134 = c80 * c133;
            const double c135 = c63 * c68 - c134 / c1;
            const double c136 = c1 * c135;
            const double c137 = std::pow(c66, 3);
            const double c138 = 2.8 * c135 * c137 + 1.;
            result.e = c136 * c138;


            if (n < 1)
                return result;

            // First derivatives

            const double c139 = 2. * rhob;
            const double c140 = std::pow(c1, 2);
            const double c141 = c139 / c140;
            const double c142 = -2. * rhob;
            const double c143 = c142 / c140;
            const double c144 = c3 * c141 + c2 * c143;
            const double c145 = 2. * c5 * c141;
            const double c146 = c7 * c144 + c4 * c145;
            const double c147 = std::pow(c10, -0.66666666666666666666);
            const double c148 = -48. * Pi;
            const double c149 = std::pow(c9, 2);
            const double c150 = c148 / c149;
            const double c151 = 0.33333333333333333333 * c147 * c150;
            const double c152 = 0.0278125 * c151;
            const double c153 = 0.25 * c151;
            const double c154 = 2. * c14;
            const double c155 = c153 / c154;
            const double c156 = c14 * c151 + c11 * c155;
            const double c157 = 2. * c13 * c153;
            const double c158 = 0.0337738 * ( 10.357 * c155 + 0.905775 * c151 + 0.220065 * c156 + 0.49671 * c157) ;
            const double c159 =  - c158;
            const double c160 = std::pow(c17, 2);
            const double c161 = c159 / c160;
            const double c162 = c18 + 1.;
            const double c163 = c161 / c162;
            const double c164 = c19 * c152 + c12 * c163;
            const double c165 = c23 * c164;
            const double c166 = std::pow(c21, 0.33333333333333333333);
            const double c167 = 1.9999999999999998 * rhob;
            const double c168 = c167 / c140;
            const double c169 = std::pow(c22, 0.33333333333333333333);
            const double c170 = -1.9999999999999998 * rhob;
            const double c171 = c170 / c140;
            const double c172 = 0.5 * ( 1.33333333333333333333 * c166 * c168 + 1.33333333333333333333 * c169 * c171) ;
            const double c173 = 0.0337738 * ( c165 + c20 * c172) ;
            const double c174 = 0.053425 * c151;
            const double c175 = 0.0621814 * ( 7.5957 * c155 + 0.8969 * c151 + 0.40955 * c156 + 0.49294 * c157) ;
            const double c176 =  - c175;
            const double c177 = std::pow(c28, 2);
            const double c178 = c176 / c177;
            const double c179 = c29 + 1.;
            const double c180 = c178 / c179;
            const double c181 = 0.0621814 * ( c30 * c174 + c27 * c180) ;
            const double c182 = std::pow(c5, 3);
            const double c183 = 4. * c182 * c141;
            const double c184 = 0.05137 * c151;
            const double c185 = 0.0310907 * ( 14.1189 * c155 + 1.549425 * c151 + 0.84155 * c156 + 0.62517 * c157) ;
            const double c186 =  - c185;
            const double c187 = std::pow(c34, 2);
            const double c188 = c186 / c187;
            const double c189 = c35 + 1.;
            const double c190 = c188 / c189;
            const double c191 = c181 - 0.0310907 * ( c36 * c184 + c33 * c190) ;
            const double c192 = c23 * c191;
            const double c193 = c192 + c37 * c172;
            const double c194 = ( c24 * c146 + c8 * c173)  / c26 - c181 + ( c38 * c183 + c32 * c193)  / c25;
            const double c195 = std::pow(c40, 2);
            const double c196 = std::pow(c21, -0.33333333333333333333);
            const double c197 = std::pow(c22, -0.33333333333333333333);
            const double c198 = 0.5 * 0.66666666666666666666 * c196 * c168 + 0.5 * 0.66666666666666666666 * c197 * c171;
            const double c199 = 3. * c195 * c198;
            const double c200 = std::pow(c49, -3);
            const double c201 = 3. * c44;
            const double c202 = ( 0.33333333333333333333 * std::pow(c45, -0.66666666666666666666) * c201)  / Pi;
            const double c203 = 2. * c46;
            const double c204 = c202 / c203;
            const double c205 = 2. * c204;
            const double c206 = c40 * c205;
            const double c207 = c47 * c198 + c206;
            const double c208 = c1 * c207 + c48;
            const double c209 = -2. * c200 * c208;
            const double c210 = c43 * c209;
            const double c211 = 0.016681137650787305 * c210;
            const double c212 = std::exp(c54);
            const double c213 = 0.031090690869654895034 * c199;
            const double c214 = c213 * c39;
            const double c215 = std::pow(c53, 2);
            const double c216 =  - ( c194 / c53 - c214 / c215) ;
            const double c217 = c212 * c216;
            const double c218 = 0.031090690869654895034 * c217;
            const double c219 = c218 * c52;
            const double c220 = std::pow(c55, 2);
            const double c221 = c211 / c55 - c219 / c220;
            const double c222 = c57 * c210 + c51 * c221;
            const double c223 = std::pow(c59, -2);
            const double c224 = 0.031090690869654895034 * ( c221 + 2. * c56 * c221) ;
            const double c225 =  - c223 * c224;
            const double c226 = 0.016681137650787305 * ( c60 * c222 + c58 * c225) ;
            const double c227 = c61 + 1.;
            const double c228 = c226 / c227;
            const double c229 = c194 + 0.031090690869654895034 * ( c62 * c199 + c41 * c228) ;
            const double c230 = 8. * c64;
            const double c231 =  - c230 * c43;
            const double c232 = std::pow(c65, 2);
            const double c233 = c231 / c232;
            const double c234 = 2. * c66 * c233;
            const double c235 =  - c234;
            const double c236 = c63 * c235;
            const double c237 = horner(c6, 0.87, 1., 6.78);
            const double c238 = c237 * c145;
            const double c239 = std::pow(c77, -5);
            const double c240 = 2. * rhoa;
            const double c241 =  - 2. * gammaab * rhob + gammabb * c240;
            const double c242 = -4.66666666666666666666 * std::pow(c1, -5.66666666666666666666);
            const double c243 = c73 * c242;
            const double c244 = c74 * c241 + c243;
            const double c245 = std::pow(c2, -2.33333333333333333333);
            const double c246 = std::pow(c3, -2.33333333333333333333);
            const double c247 = -1.33333333333333333333 * c245 * c141 + -1.33333333333333333333 * c246 * c143;
            const double c248 = 0.052242345970467199135 * ( c76 * c244 + c75 * c247) ;
            const double c249 = -4. * c239 * c248;
            const double c250 = (rhoa >= eps ? (rhob >= eps ? c78 * c238 + c69 * c249 : 0.) : 0.);
            const double c251 = c79 * c234;
            const double c252 = c67 * c250 + c251;
            const double c253 = std::pow(c83, -3);
            const double c254 = ( 0.33333333333333333333 * std::pow(c81, -0.66666666666666666666) * c201)  / Pi;
            const double c255 = 2. * c82;
            const double c256 = c254 / c255;
            const double c257 = 1.58740105196819947475 * ( rhoa * c256 + c82) ;
            const double c258 = -2. * c253 * c257;
            const double c259 = gammaaa * c258;
            const double c260 = 0.016681137650787305 * c259;
            const double c261 = std::exp(c97);
            const double c262 = std::pow(c88, -0.66666666666666666666);
            const double c263 = std::pow(c87, 2);
            const double c264 = c148 / c263;
            const double c265 = 0.33333333333333333333 * c262 * c264;
            const double c266 = 0.05137 * c265;
            const double c267 = 0.25 * c265;
            const double c268 = 2. * c92;
            const double c269 = c267 / c268;
            const double c270 = 0.0310907 * ( 14.1189 * c269 + 1.549425 * c265 + 0.84155 * ( c92 * c265 + c89 * c269)  + 0.62517 * 2. * c91 * c267) ;
            const double c271 =  - c270;
            const double c272 = std::pow(c93, 2);
            const double c273 = c271 / c272;
            const double c274 = c94 + 1.;
            const double c275 = c273 / c274;
            const double c276 = 0.0310907 * ( c95 * c266 + c90 * c275) ;
            const double c277 = 64.32793688582964224219 * c276;
            const double c278 = c261 * c277;
            const double c279 = 0.031090690869654895034 * c278;
            const double c280 = c279 * c86;
            const double c281 = std::pow(c98, 2);
            const double c282 = c260 / c98 - c280 / c281;
            const double c283 = c100 * c259 + c85 * c282;
            const double c284 = std::pow(c102, -2);
            const double c285 = 0.031090690869654895034 * ( c282 + 2. * c99 * c282) ;
            const double c286 =  - c284 * c285;
            const double c287 = 0.016681137650787305 * ( c103 * c283 + c101 * c286) ;
            const double c288 = c104 + 1.;
            const double c289 = (c105 >= 0 ? 0.015545345434827447517 * c287 / c288 - c276 - c229 : 0.);
            const double c290 = (c131 >= 0 ?  - c229 : 0.);
            const double c291 = (rhoa >= eps ? c106 + rhoa * c289 : 0.) + (rhob >= eps ? rhob * c290 : 0.);
            const double c292 = c133 * c252 + c80 * c291;
            const double c293 = c134 / c140;
            const double c294 = c68 * c229 + c236 - ( c292 / c1 - c293) ;
            const double c295 = c135 + c1 * c294;
            const double c296 = 3. * c67 * c233;
            const double c297 = c135 * c296;
            const double c298 = 2.8 * ( c137 * c294 + c297) ;
            const double c299 = -2. * rhoa;
            const double c300 = c299 / c140;
            const double c301 = c240 / c140;
            const double c302 = c3 * c300 + c2 * c301;
            const double c303 = 2. * c5 * c300;
            const double c304 = c7 * c302 + c4 * c303;
            const double c305 = -1.9999999999999998 * rhoa;
            const double c306 = c305 / c140;
            const double c307 = 1.9999999999999998 * rhoa;
            const double c308 = c307 / c140;
            const double c309 = 0.5 * ( 1.33333333333333333333 * c166 * c306 + 1.33333333333333333333 * c169 * c308) ;
            const double c310 = 0.0337738 * ( c165 + c20 * c309) ;
            const double c311 = 4. * c182 * c300;
            const double c312 = c192 + c37 * c309;
            const double c313 = ( c24 * c304 + c8 * c310)  / c26 - c181 + ( c38 * c311 + c32 * c312)  / c25;
            const double c314 = 0.5 * 0.66666666666666666666 * c196 * c306 + 0.5 * 0.66666666666666666666 * c197 * c308;
            const double c315 = 3. * c195 * c314;
            const double c316 = c47 * c314 + c206;
            const double c317 = c1 * c316 + c48;
            const double c318 = -2. * c200 * c317;
            const double c319 = c43 * c318;
            const double c320 = 0.016681137650787305 * c319;
            const double c321 = 0.031090690869654895034 * c315;
            const double c322 = c321 * c39;
            const double c323 =  - ( c313 / c53 - c322 / c215) ;
            const double c324 = c212 * c323;
            const double c325 = 0.031090690869654895034 * c324;
            const double c326 = c325 * c52;
            const double c327 = c320 / c55 - c326 / c220;
            const double c328 = c57 * c319 + c51 * c327;
            const double c329 = 0.031090690869654895034 * ( c327 + 2. * c56 * c327) ;
            const double c330 =  - c223 * c329;
            const double c331 = 0.016681137650787305 * ( c60 * c328 + c58 * c330) ;
            const double c332 = c331 / c227;
            const double c333 = c313 + 0.031090690869654895034 * ( c62 * c315 + c41 * c332) ;
            const double c334 = c237 * c303;
            const double c335 = gammaaa * c139 - 2. * gammaab * rhoa;
            const double c336 = c74 * c335 + c243;
            const double c337 = -1.33333333333333333333 * c245 * c300 + -1.33333333333333333333 * c246 * c301;
            const double c338 = 0.052242345970467199135 * ( c76 * c336 + c75 * c337) ;
            const double c339 = -4. * c239 * c338;
            const double c340 = (rhoa >= eps ? (rhob >= eps ? c78 * c334 + c69 * c339 : 0.) : 0.);
            const double c341 = c67 * c340 + c251;
            const double c342 = (c105 >= 0 ?  - c333 : 0.);
            const double c343 = std::pow(c109, -3);
            const double c344 = ( 0.33333333333333333333 * std::pow(c107, -0.66666666666666666666) * c201)  / Pi;
            const double c345 = 2. * c108;
            const double c346 = c344 / c345;
            const double c347 = 1.58740105196819947475 * ( rhob * c346 + c108) ;
            const double c348 = -2. * c343 * c347;
            const double c349 = gammabb * c348;
            const double c350 = 0.016681137650787305 * c349;
            const double c351 = std::exp(c123);
            const double c352 = std::pow(c114, -0.66666666666666666666);
            const double c353 = std::pow(c113, 2);
            const double c354 = c148 / c353;
            const double c355 = 0.33333333333333333333 * c352 * c354;
            const double c356 = 0.05137 * c355;
            const double c357 = 0.25 * c355;
            const double c358 = 2. * c118;
            const double c359 = c357 / c358;
            const double c360 = 0.0310907 * ( 14.1189 * c359 + 1.549425 * c355 + 0.84155 * ( c118 * c355 + c115 * c359)  + 0.62517 * 2. * c117 * c357) ;
            const double c361 =  - c360;
            const double c362 = std::pow(c119, 2);
            const double c363 = c361 / c362;
            const double c364 = c120 + 1.;
            const double c365 = c363 / c364;
            const double c366 = 0.0310907 * ( c121 * c356 + c116 * c365) ;
            const double c367 = 64.32793688582964224219 * c366;
            const double c368 = c351 * c367;
            const double c369 = 0.031090690869654895034 * c368;
            const double c370 = c369 * c112;
            const double c371 = std::pow(c124, 2);
            const double c372 = c350 / c124 - c370 / c371;
            const double c373 = c126 * c349 + c111 * c372;
            const double c374 = std::pow(c128, -2);
            const double c375 = 0.031090690869654895034 * ( c372 + 2. * c125 * c372) ;
            const double c376 =  - c374 * c375;
            const double c377 = 0.016681137650787305 * ( c129 * c373 + c127 * c376) ;
            const double c378 = c130 + 1.;
            const double c379 = (c131 >= 0 ? 0.015545345434827447517 * c377 / c378 - c366 - c333 : 0.);
            const double c380 = (rhoa >= eps ? rhoa * c342 : 0.) + (rhob >= eps ? c132 + rhob * c379 : 0.);
            const double c381 = c133 * c341 + c80 * c380;
            const double c382 = c68 * c333 + c236 - ( c381 / c1 - c293) ;
            const double c383 = c135 + c1 * c382;
            const double c384 = 2.8 * ( c137 * c382 + c297) ;
            const double c385 = 0.016681137650787305 * c50;
            const double c386 = c385 / c55;
            const double c387 = c57 * c50 + c51 * c386;
            const double c388 = 0.031090690869654895034 * ( c386 + 2. * c56 * c386) ;
            const double c389 =  - c223 * c388;
            const double c390 = 0.016681137650787305 * ( c60 * c387 + c58 * c389) ;
            const double c391 = c390 / c227;
            const double c392 = 0.031090690869654895034 * c41 * c391;
            const double c393 = 1. / c65;
            const double c394 = 2. * c66 * c393;
            const double c395 =  - c394;
            const double c396 = c68 * c392 + c63 * c395;
            const double c397 = c74 * c70;
            const double c398 = 0.052242345970467199135 * c76 * c397;
            const double c399 = -4. * c239 * c398;
            const double c400 = (rhoa >= eps ? (rhob >= eps ? c69 * c399 : 0.) : 0.);
            const double c401 = c79 * c394;
            const double c402 = c67 * c400 + c401;
            const double c403 = 0.016681137650787305 * c84;
            const double c404 = c403 / c98;
            const double c405 = c100 * c84 + c85 * c404;
            const double c406 = 0.031090690869654895034 * ( c404 + 2. * c99 * c404) ;
            const double c407 =  - c284 * c406;
            const double c408 = 0.016681137650787305 * ( c103 * c405 + c101 * c407) ;
            const double c409 = (c105 >= 0 ? 0.015545345434827447517 * c408 / c288 - c392 : 0.);
            const double c410 =  - c392;
            const double c411 = (c131 >= 0 ? c410 : 0.);
            const double c412 = (rhoa >= eps ? rhoa * c409 : 0.) + (rhob >= eps ? rhob * c411 : 0.);
            const double c413 = c133 * c402 + c80 * c412;
            const double c414 = c396 - c413 / c1;
            const double c415 = c1 * c414;
            const double c416 = 3. * c67 * c393;
            const double c417 = c135 * c416;
            const double c418 = 2.8 * ( c137 * c414 + c417) ;
            const double c419 = 2. * c50;
            const double c420 = 0.016681137650787305 * c419;
            const double c421 = c420 / c55;
            const double c422 = c57 * c419 + c51 * c421;
            const double c423 = 0.031090690869654895034 * ( c421 + 2. * c56 * c421) ;
            const double c424 =  - c223 * c423;
            const double c425 = 0.016681137650787305 * ( c60 * c422 + c58 * c424) ;
            const double c426 = c425 / c227;
            const double c427 = 0.031090690869654895034 * c41 * c426;
            const double c428 = 2. / c65;
            const double c429 = 2. * c66 * c428;
            const double c430 =  - c429;
            const double c431 =  - 2. * c71;
            const double c432 = c74 * c431;
            const double c433 = 0.052242345970467199135 * c76 * c432;
            const double c434 = -4. * c239 * c433;
            const double c435 = (rhoa >= eps ? (rhob >= eps ? c69 * c434 : 0.) : 0.);
            const double c436 = c67 * c435 + c79 * c429;
            const double c437 =  - c427;
            const double c438 = (c105 >= 0 ? c437 : 0.);
            const double c439 = (c131 >= 0 ? c437 : 0.);
            const double c440 = (rhoa >= eps ? rhoa * c438 : 0.) + (rhob >= eps ? rhob * c439 : 0.);
            const double c441 = c133 * c436 + c80 * c440;
            const double c442 = c68 * c427 + c63 * c430 - c441 / c1;
            const double c443 = c1 * c442;
            const double c444 = 3. * c67 * c428;
            const double c445 = 2.8 * ( c137 * c442 + c135 * c444) ;
            const double c446 = c74 * c72;
            const double c447 = 0.052242345970467199135 * c76 * c446;
            const double c448 = -4. * c239 * c447;
            const double c449 = (rhoa >= eps ? (rhob >= eps ? c69 * c448 : 0.) : 0.);
            const double c450 = c67 * c449 + c401;
            const double c451 = (c105 >= 0 ? c410 : 0.);
            const double c452 = 0.016681137650787305 * c110;
            const double c453 = c452 / c124;
            const double c454 = c126 * c110 + c111 * c453;
            const double c455 = 0.031090690869654895034 * ( c453 + 2. * c125 * c453) ;
            const double c456 =  - c374 * c455;
            const double c457 = 0.016681137650787305 * ( c129 * c454 + c127 * c456) ;
            const double c458 = (c131 >= 0 ? 0.015545345434827447517 * c457 / c378 - c392 : 0.);
            const double c459 = (rhoa >= eps ? rhoa * c451 : 0.) + (rhob >= eps ? rhob * c458 : 0.);
            const double c460 = c133 * c450 + c80 * c459;
            const double c461 = c396 - c460 / c1;
            const double c462 = c1 * c461;
            const double c463 = 2.8 * ( c137 * c461 + c417) ;
            const double c464 = 8. * c1;
            const double c465 =  - c464 * c43;
            const double c466 = c465 / c232;
            const double c467 = 2. * c66 * c466;
            const double c468 =  - c467;
            const double c469 = c79 * c467;
            const double c470 = c133 * c469;
            const double c471 = c63 * c468 - c470 / c1;
            const double c472 = c1 * c471;
            const double c473 = 3. * c67 * c466;
            const double c474 = 2.8 * ( c137 * c471 + c135 * c473) ;
            const double c475 = c138 * c472 + c136 * c474;
            if (rhoa >= eps)
                result.de_dra = c138 * c295 + c136 * c298;
            if (rhob >= eps)
                result.de_drb = c138 * c383 + c136 * c384;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c138 * c415 + c136 * c418;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c138 * c443 + c136 * c445;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c138 * c462 + c136 * c463;
            if (tau_a)
                result.de_dta = c475;
            if (tau_b)
                result.de_dtb = c475;


            if (n < 2)
                return result;

            // Second derivatives

            const double c476 = c229 * c235;
            const double c477 = 2. * c1;
            const double c478 = c477 * c139;
            const double c479 = std::pow(c140, 2);
            const double c480 = (  - c478)  / c479;
            const double c481 = c477 * c142;
            const double c482 = (  - c481)  / c479;
            const double c483 = 2. * ( std::pow(c141, 2) + c5 * c480) ;
            const double c484 = 0.33333333333333333333 * ( c150 * -0.66666666666666666666 * std::pow(c10, -1.66666666666666666666) * c150 + c147 * (  - 2. * c9 * Pi * c148)  / std::pow(c149, 2)) ;
            const double c485 = 0.25 * c484;
            const double c486 = c485 / c154 - ( 2. * c155 * c153)  / std::pow(c154, 2);
            const double c487 = c151 * c155 + c14 * c484 + c155 * c151 + c11 * c486;
            const double c488 = 2. * ( std::pow(c153, 2) + c13 * c485) ;
            const double c489 = c23 * ( c152 * c163 + c19 * 0.0278125 * c484 + c163 * c152 + c12 * ( ( (  - 0.0337738 * ( 10.357 * c486 + 0.905775 * c484 + 0.220065 * c487 + 0.49671 * c488) )  / c160 - ( 2. * c17 * c158 * c159)  / std::pow(c160, 2))  / c162 - std::pow(c161, 2) / std::pow(c162, 2)) ) ;
            const double c490 = c172 * c164;
            const double c491 = std::pow(c21, -0.66666666666666666666);
            const double c492 = c477 * c167;
            const double c493 = (  - c492)  / c479;
            const double c494 = std::pow(c22, -0.66666666666666666666);
            const double c495 = c477 * c170;
            const double c496 = (  - c495)  / c479;
            const double c497 = 0.5 * ( 1.33333333333333333333 * ( c168 * 0.33333333333333333333 * c491 * c168 + c166 * c493)  + 1.33333333333333333333 * ( c171 * 0.33333333333333333333 * c494 * c171 + c169 * c496) ) ;
            const double c498 = 0.0621814 * ( c174 * c180 + c30 * 0.053425 * c484 + c180 * c174 + c27 * ( ( (  - 0.0621814 * ( 7.5957 * c486 + 0.8969 * c484 + 0.40955 * c487 + 0.49294 * c488) )  / c177 - ( 2. * c28 * c175 * c176)  / std::pow(c177, 2))  / c179 - std::pow(c178, 2) / std::pow(c179, 2)) ) ;
            const double c499 = c23 * ( c498 - 0.0310907 * ( c184 * c190 + c36 * 0.05137 * c484 + c190 * c184 + c33 * ( ( (  - 0.0310907 * ( 14.1189 * c486 + 1.549425 * c484 + 0.84155 * c487 + 0.62517 * c488) )  / c187 - ( 2. * c34 * c185 * c186)  / std::pow(c187, 2))  / c189 - std::pow(c188, 2) / std::pow(c189, 2)) ) ) ;
            const double c500 = c172 * c191;
            const double c501 = ( c146 * c173 + c24 * ( c144 * c145 + c7 * ( c141 * c143 + c3 * c480 + c143 * c141 + c2 * c482)  + c145 * c144 + c4 * c483)  + c173 * c146 + c8 * 0.0337738 * ( c164 * c172 + c489 + c490 + c20 * c497) )  / c26 - c498 + ( c183 * c193 + c38 * 4. * ( c141 * 3. * c6 * c141 + c182 * c480)  + c193 * c183 + c32 * ( c191 * c172 + c499 + c500 + c37 * c497) )  / c25;
            const double c502 = std::pow(c21, -1.33333333333333333333);
            const double c503 = std::pow(c22, -1.33333333333333333333);
            const double c504 = 0.5 * 0.66666666666666666666 * ( c168 * -0.33333333333333333333 * c502 * c168 + c196 * c493)  + 0.5 * 0.66666666666666666666 * ( c171 * -0.33333333333333333333 * c503 * c171 + c197 * c496) ;
            const double c505 = 3. * ( c198 * 2. * c40 * c198 + c195 * c504) ;
            const double c506 = std::pow(c49, -4);
            const double c507 = c198 * c205;
            const double c508 = c40 * 2. * ( ( 0.33333333333333333333 * c201 * -0.66666666666666666666 * std::pow(c45, -1.66666666666666666666) * c201)  / Pi / c203 - ( 2. * c204 * c202)  / std::pow(c203, 2)) ;
            const double c509 = c43 * -2. * ( c208 * -3. * c506 * c208 + c200 * ( c207 + c1 * ( c507 + c47 * c504 + c205 * c198 + c508)  + c207) ) ;
            const double c510 = c218 * c211;
            const double c511 = c213 * c194;
            const double c512 = std::pow(c215, 2);
            const double c513 = std::pow(c220, 2);
            const double c514 = ( 0.016681137650787305 * c509)  / c55 - c510 / c220 - ( ( c52 * 0.031090690869654895034 * ( c216 * c217 + c212 * (  - ( c501 / c53 - c511 / c215 - ( ( c39 * 0.031090690869654895034 * c505 + c511)  / c215 - ( 2. * c53 * c213 * c214)  / c512) ) ) )  + c510)  / c220 - ( 2. * c55 * c218 * c219)  / c513) ;
            const double c515 = std::pow(c59, -3);
            const double c516 = std::pow(c227, 2);
            const double c517 = c501 + 0.031090690869654895034 * ( c199 * c228 + c62 * c505 + c228 * c199 + c41 * ( ( 0.016681137650787305 * ( c222 * c225 + c60 * ( c210 * c221 + c57 * c509 + c221 * c210 + c51 * c514)  + c225 * c222 + c58 * (  - ( c224 * -2. * c515 * c224 + c223 * 0.031090690869654895034 * ( c514 + 2. * ( std::pow(c221, 2) + c56 * c514) ) ) ) ) )  / c227 - std::pow(c226, 2) / c516) ) ;
            const double c518 = std::pow(c232, 2);
            const double c519 = (  - 2. * c65 * c230 * c231)  / c518;
            const double c520 = 2. * ( std::pow(c233, 2) + c66 * c519) ;
            const double c521 = c63 * (  - c520) ;
            const double c522 = c250 * c234;
            const double c523 = horner(c6, 1., 13.56);
            const double c524 = std::pow(c77, -6);
            const double c525 = c241 * c242;
            const double c526 = c73 * -4.66666666666666666666 * -5.66666666666666666666 * std::pow(c1, -6.66666666666666666666);
            const double c527 = std::pow(c2, -3.33333333333333333333);
            const double c528 = std::pow(c3, -3.33333333333333333333);
            const double c529 = c79 * c520;
            const double c530 = gammaaa * -2. * ( c257 * -3. * std::pow(c83, -4) * c257 + c253 * 1.58740105196819947475 * ( c256 + rhoa * ( ( 0.33333333333333333333 * c201 * -0.66666666666666666666 * std::pow(c81, -1.66666666666666666666) * c201)  / Pi / c255 - ( 2. * c256 * c254)  / std::pow(c255, 2))  + c256) ) ;
            const double c531 = c279 * c260;
            const double c532 = 0.33333333333333333333 * ( c264 * -0.66666666666666666666 * std::pow(c88, -1.66666666666666666666) * c264 + c262 * (  - 2. * c87 * Pi * c148)  / std::pow(c263, 2)) ;
            const double c533 = 0.25 * c532;
            const double c534 = c533 / c268 - ( 2. * c269 * c267)  / std::pow(c268, 2);
            const double c535 = 0.0310907 * ( c266 * c275 + c95 * 0.05137 * c532 + c275 * c266 + c90 * ( ( (  - 0.0310907 * ( 14.1189 * c534 + 1.549425 * c532 + 0.84155 * ( c265 * c269 + c92 * c532 + c269 * c265 + c89 * c534)  + 0.62517 * 2. * ( std::pow(c267, 2) + c91 * c533) ) )  / c272 - ( 2. * c93 * c270 * c271)  / std::pow(c272, 2))  / c274 - std::pow(c273, 2) / std::pow(c274, 2)) ) ;
            const double c536 = ( 0.016681137650787305 * c530)  / c98 - c531 / c281 - ( ( c86 * 0.031090690869654895034 * ( c277 * c278 + c261 * 64.32793688582964224219 * c535)  + c531)  / c281 - ( 2. * c98 * c279 * c280)  / std::pow(c281, 2)) ;
            const double c537 = std::pow(c102, -3);
            const double c538 = std::pow(c288, 2);
            const double c539 = c292 / c140;
            const double c540 = ( c477 * c134)  / c479;
            const double c541 = c476 + c68 * c517 + c235 * c229 + c521 - ( ( c252 * c291 + c133 * ( c522 + c67 * (rhoa >= eps ? (rhob >= eps ? c238 * c249 + c78 * ( c145 * c523 * c145 + c237 * c483)  + c249 * c238 + c69 * -4. * ( c248 * -5. * c524 * c248 + c239 * 0.052242345970467199135 * ( c244 * c247 + c76 * ( c525 + c74 * 2. * gammabb + c242 * c241 + c526)  + c247 * c244 + c75 * ( -1.33333333333333333333 * ( c141 * -2.33333333333333333333 * c527 * c141 + c245 * c480)  + -1.33333333333333333333 * ( c143 * -2.33333333333333333333 * c528 * c143 + c246 * c482) ) ) )  : 0.) : 0.) + c234 * c250 + c529)  + c291 * c252 + c80 * ( (rhoa >= eps ? c289 + c289 + rhoa * (c105 >= 0 ? 0.015545345434827447517 * ( ( 0.016681137650787305 * ( c283 * c286 + c103 * ( c259 * c282 + c100 * c530 + c282 * c259 + c85 * c536)  + c286 * c283 + c101 * (  - ( c285 * -2. * c537 * c285 + c284 * 0.031090690869654895034 * ( c536 + 2. * ( std::pow(c282, 2) + c99 * c536) ) ) ) ) )  / c288 - std::pow(c287, 2) / c538)  - c535 - c517 : 0.) : 0.) + (rhob >= eps ? rhob * (c131 >= 0 ?  - c517 : 0.) : 0.)) )  / c1 - c539 - ( c539 - c540) ) ;
            const double c542 = c294 * c296;
            const double c543 = c135 * 3. * ( c233 * c234 + c67 * c519) ;
            const double c544 = 2. / c140;
            const double c545 = c544 - c478 / c479;
            const double c546 =  - ( c544 + c481 / c479) ;
            const double c547 = 2. * ( c141 * c300 + c5 * c545) ;
            const double c548 = c164 * c309 + c489;
            const double c549 = 0.33333333333333333333 * c491 * c306;
            const double c550 = 1.9999999999999998 / c140;
            const double c551 = c550 - c492 / c479;
            const double c552 = 0.33333333333333333333 * c494 * c308;
            const double c553 =  - ( c550 + c495 / c479) ;
            const double c554 = 0.5 * ( 1.33333333333333333333 * ( c168 * c549 + c166 * c551)  + 1.33333333333333333333 * ( c171 * c552 + c169 * c553) ) ;
            const double c555 = 3. * c6 * c300;
            const double c556 = c191 * c309 + c499;
            const double c557 = ( c146 * c310 + c24 * ( c144 * c303 + c7 * ( c141 * c301 + c3 * c545 + c143 * c300 + c2 * c546)  + c145 * c302 + c4 * c547)  + c173 * c304 + c8 * 0.0337738 * ( c548 + c490 + c20 * c554) )  / c26 - c498 + ( c183 * c312 + c38 * 4. * ( c141 * c555 + c182 * c545)  + c193 * c311 + c32 * ( c556 + c500 + c37 * c554) )  / c25;
            const double c558 = 2. * c40 * c314;
            const double c559 = -0.33333333333333333333 * c502 * c306;
            const double c560 = -0.33333333333333333333 * c503 * c308;
            const double c561 = 0.5 * 0.66666666666666666666 * ( c168 * c559 + c196 * c551)  + 0.5 * 0.66666666666666666666 * ( c171 * c560 + c197 * c553) ;
            const double c562 = 3. * ( c198 * c558 + c195 * c561) ;
            const double c563 = -3. * c506 * c317;
            const double c564 = c205 * c314 + c508;
            const double c565 = c43 * -2. * ( c208 * c563 + c200 * ( c207 + c1 * ( c507 + c47 * c561 + c564)  + c316) ) ;
            const double c566 = 2. * c53 * c321;
            const double c567 = 2. * c55 * c325;
            const double c568 = ( 0.016681137650787305 * c565)  / c55 - ( c325 * c211)  / c220 - ( ( c52 * 0.031090690869654895034 * ( c216 * c324 + c212 * (  - ( c557 / c53 - ( c321 * c194)  / c215 - ( ( c39 * 0.031090690869654895034 * c562 + c213 * c313)  / c215 - ( c566 * c214)  / c512) ) ) )  + c218 * c320)  / c220 - ( c567 * c219)  / c513) ;
            const double c569 = -2. * c515 * c329;
            const double c570 = c557 + 0.031090690869654895034 * ( c199 * c332 + c62 * c562 + c228 * c315 + c41 * ( ( 0.016681137650787305 * ( c222 * c330 + c60 * ( c210 * c327 + c57 * c565 + c221 * c319 + c51 * c568)  + c225 * c328 + c58 * (  - ( c224 * c569 + c223 * 0.031090690869654895034 * ( c568 + 2. * ( c221 * c327 + c56 * c568) ) ) ) ) )  / c227 - ( c331 * c226)  / c516) ) ;
            const double c571 = c235 * c333 + c521;
            const double c572 = c523 * c303;
            const double c573 = -5. * c524 * c338;
            const double c574 = c242 * c335 + c526;
            const double c575 = -2.33333333333333333333 * c527 * c300;
            const double c576 = -2.33333333333333333333 * c528 * c301;
            const double c577 = c234 * c340 + c529;
            const double c578 =  - c570;
            const double c579 = c381 / c140;
            const double c580 = c579 - c540;
            const double c581 = c476 + c68 * c570 + c571 - ( ( c252 * c380 + c133 * ( c522 + c67 * (rhoa >= eps ? (rhob >= eps ? c238 * c339 + c78 * ( c145 * c572 + c237 * c547)  + c249 * c334 + c69 * -4. * ( c248 * c573 + c239 * 0.052242345970467199135 * ( c244 * c337 + c76 * ( c525 + c74 * (  - c42)  + c574)  + c247 * c336 + c75 * ( -1.33333333333333333333 * ( c141 * c575 + c245 * c545)  + -1.33333333333333333333 * ( c143 * c576 + c246 * c546) ) ) )  : 0.) : 0.) + c577)  + c291 * c341 + c80 * ( (rhoa >= eps ? c342 + rhoa * (c105 >= 0 ? c578 : 0.) : 0.) + (rhob >= eps ? c290 + rhob * (c131 >= 0 ? c578 : 0.) : 0.)) )  / c1 - c539 - c580) ;
            const double c582 = c296 * c382 + c543;
            const double c583 = ( 0.016681137650787305 * c209)  / c55 - ( c218 * c385)  / c220;
            const double c584 = -2. * c515 * c388;
            const double c585 = 0.031090690869654895034 * ( c199 * c391 + c41 * ( ( 0.016681137650787305 * ( c222 * c389 + c60 * ( c210 * c386 + c57 * c209 + c221 * c50 + c51 * c583)  + c225 * c387 + c58 * (  - ( c224 * c584 + c223 * 0.031090690869654895034 * ( c583 + 2. * ( c221 * c386 + c56 * c583) ) ) ) ) )  / c227 - ( c390 * c226)  / c516) ) ;
            const double c586 = (  - c230)  / c232;
            const double c587 = 2. * ( c233 * c393 + c66 * c586) ;
            const double c588 = c235 * c392 + c63 * (  - c587) ;
            const double c589 = c229 * c395 + c68 * c585 + c588;
            const double c590 = c250 * c394;
            const double c591 = -5. * c524 * c398;
            const double c592 = c242 * c70;
            const double c593 = c79 * c587;
            const double c594 = c234 * c400 + c593;
            const double c595 = ( 0.016681137650787305 * c258)  / c98 - ( c279 * c403)  / c281;
            const double c596 = -2. * c537 * c406;
            const double c597 =  - c585;
            const double c598 = (rhob >= eps ? rhob * (c131 >= 0 ? c597 : 0.) : 0.);
            const double c599 = c413 / c140;
            const double c600 = c589 - ( ( c252 * c412 + c133 * ( c590 + c67 * (rhoa >= eps ? (rhob >= eps ? c238 * c399 + c69 * -4. * ( c248 * c591 + c239 * 0.052242345970467199135 * ( c76 * c592 + c247 * c397) )  : 0.) : 0.) + c594)  + c291 * c402 + c80 * ( (rhoa >= eps ? c409 + rhoa * (c105 >= 0 ? 0.015545345434827447517 * ( ( 0.016681137650787305 * ( c283 * c407 + c103 * ( c259 * c404 + c100 * c258 + c282 * c84 + c85 * c595)  + c286 * c405 + c101 * (  - ( c285 * c596 + c284 * 0.031090690869654895034 * ( c595 + 2. * ( c282 * c404 + c99 * c595) ) ) ) ) )  / c288 - ( c408 * c287)  / c538)  - c585 : 0.) : 0.) + c598) )  / c1 - c599) ;
            const double c601 = c294 * c416;
            const double c602 = c135 * 3. * ( c233 * c394 + c67 * c586) ;
            const double c603 = c296 * c414 + c602;
            const double c604 = 2. * c209;
            const double c605 = ( 0.016681137650787305 * c604)  / c55 - ( c218 * c420)  / c220;
            const double c606 = -2. * c515 * c423;
            const double c607 = 0.031090690869654895034 * ( c199 * c426 + c41 * ( ( 0.016681137650787305 * ( c222 * c424 + c60 * ( c210 * c421 + c57 * c604 + c221 * c419 + c51 * c605)  + c225 * c422 + c58 * (  - ( c224 * c606 + c223 * 0.031090690869654895034 * ( c605 + 2. * ( c221 * c421 + c56 * c605) ) ) ) ) )  / c227 - ( c425 * c226)  / c516) ) ;
            const double c608 = (  - 2. * c230)  / c232;
            const double c609 = 2. * ( c233 * c428 + c66 * c608) ;
            const double c610 = c235 * c427 + c63 * (  - c609) ;
            const double c611 = -5. * c524 * c433;
            const double c612 = c242 * c431;
            const double c613 = c234 * c435 + c79 * c609;
            const double c614 =  - c607;
            const double c615 = c441 / c140;
            const double c616 = c229 * c430 + c68 * c607 + c610 - ( ( c252 * c440 + c133 * ( c250 * c429 + c67 * (rhoa >= eps ? (rhob >= eps ? c238 * c434 + c69 * -4. * ( c248 * c611 + c239 * 0.052242345970467199135 * ( c76 * ( c74 * (  - c139)  + c612)  + c247 * c432) )  : 0.) : 0.) + c613)  + c291 * c436 + c80 * ( (rhoa >= eps ? c438 + rhoa * (c105 >= 0 ? c614 : 0.) : 0.) + (rhob >= eps ? rhob * (c131 >= 0 ? c614 : 0.) : 0.)) )  / c1 - c615) ;
            const double c617 = c296 * c442 + c135 * 3. * ( c233 * c429 + c67 * c608) ;
            const double c618 = -5. * c524 * c447;
            const double c619 = c242 * c72;
            const double c620 = c234 * c449 + c593;
            const double c621 = c460 / c140;
            const double c622 = c589 - ( ( c252 * c459 + c133 * ( c590 + c67 * (rhoa >= eps ? (rhob >= eps ? c238 * c448 + c69 * -4. * ( c248 * c618 + c239 * 0.052242345970467199135 * ( c76 * ( c74 * c240 + c619)  + c247 * c446) )  : 0.) : 0.) + c620)  + c291 * c450 + c80 * ( (rhoa >= eps ? c451 + rhoa * (c105 >= 0 ? c597 : 0.) : 0.) + c598) )  / c1 - c621) ;
            const double c623 = c296 * c461 + c602;
            const double c624 = 2. * c65 * c464;
            const double c625 = (  - 8. * c43)  / c232 - ( c624 * c231)  / c518;
            const double c626 = 2. * ( c233 * c466 + c66 * c625) ;
            const double c627 = c63 * (  - c626) ;
            const double c628 = c79 * c626;
            const double c629 = c470 / c140;
            const double c630 = c229 * c468 + c627 - ( ( c133 * ( c250 * c467 + c628)  + c291 * c469)  / c1 - c629) ;
            const double c631 = c296 * c471 + c135 * 3. * ( c233 * c467 + c67 * c625) ;
            const double c632 = c295 * c474 + c138 * ( c471 + c1 * c630)  + c298 * c472 + c136 * 2.8 * ( c294 * c473 + c137 * c630 + c631) ;
            const double c633 = (  - c477 * c299)  / c479;
            const double c634 = (  - c477 * c240)  / c479;
            const double c635 = 2. * ( std::pow(c300, 2) + c5 * c633) ;
            const double c636 = (  - c477 * c305)  / c479;
            const double c637 = (  - c477 * c307)  / c479;
            const double c638 = 0.5 * ( 1.33333333333333333333 * ( c306 * c549 + c166 * c636)  + 1.33333333333333333333 * ( c308 * c552 + c169 * c637) ) ;
            const double c639 = ( c304 * c310 + c24 * ( c302 * c303 + c7 * ( c300 * c301 + c3 * c633 + c301 * c300 + c2 * c634)  + c303 * c302 + c4 * c635)  + c310 * c304 + c8 * 0.0337738 * ( c548 + c309 * c164 + c20 * c638) )  / c26 - c498 + ( c311 * c312 + c38 * 4. * ( c300 * c555 + c182 * c633)  + c312 * c311 + c32 * ( c556 + c309 * c191 + c37 * c638) )  / c25;
            const double c640 = 0.5 * 0.66666666666666666666 * ( c306 * c559 + c196 * c636)  + 0.5 * 0.66666666666666666666 * ( c308 * c560 + c197 * c637) ;
            const double c641 = 3. * ( c314 * c558 + c195 * c640) ;
            const double c642 = c43 * -2. * ( c317 * c563 + c200 * ( c316 + c1 * ( c314 * c205 + c47 * c640 + c564)  + c316) ) ;
            const double c643 = c325 * c320;
            const double c644 = c321 * c313;
            const double c645 = ( 0.016681137650787305 * c642)  / c55 - c643 / c220 - ( ( c52 * 0.031090690869654895034 * ( c323 * c324 + c212 * (  - ( c639 / c53 - c644 / c215 - ( ( c39 * 0.031090690869654895034 * c641 + c644)  / c215 - ( c566 * c322)  / c512) ) ) )  + c643)  / c220 - ( c567 * c326)  / c513) ;
            const double c646 = c639 + 0.031090690869654895034 * ( c315 * c332 + c62 * c641 + c332 * c315 + c41 * ( ( 0.016681137650787305 * ( c328 * c330 + c60 * ( c319 * c327 + c57 * c642 + c327 * c319 + c51 * c645)  + c330 * c328 + c58 * (  - ( c329 * c569 + c223 * 0.031090690869654895034 * ( c645 + 2. * ( std::pow(c327, 2) + c56 * c645) ) ) ) ) )  / c227 - std::pow(c331, 2) / c516) ) ;
            const double c647 = gammabb * -2. * ( c347 * -3. * std::pow(c109, -4) * c347 + c343 * 1.58740105196819947475 * ( c346 + rhob * ( ( 0.33333333333333333333 * c201 * -0.66666666666666666666 * std::pow(c107, -1.66666666666666666666) * c201)  / Pi / c345 - ( 2. * c346 * c344)  / std::pow(c345, 2))  + c346) ) ;
            const double c648 = c369 * c350;
            const double c649 = 0.33333333333333333333 * ( c354 * -0.66666666666666666666 * std::pow(c114, -1.66666666666666666666) * c354 + c352 * (  - 2. * c113 * Pi * c148)  / std::pow(c353, 2)) ;
            const double c650 = 0.25 * c649;
            const double c651 = c650 / c358 - ( 2. * c359 * c357)  / std::pow(c358, 2);
            const double c652 = 0.0310907 * ( c356 * c365 + c121 * 0.05137 * c649 + c365 * c356 + c116 * ( ( (  - 0.0310907 * ( 14.1189 * c651 + 1.549425 * c649 + 0.84155 * ( c355 * c359 + c118 * c649 + c359 * c355 + c115 * c651)  + 0.62517 * 2. * ( std::pow(c357, 2) + c117 * c650) ) )  / c362 - ( 2. * c119 * c360 * c361)  / std::pow(c362, 2))  / c364 - std::pow(c363, 2) / std::pow(c364, 2)) ) ;
            const double c653 = ( 0.016681137650787305 * c647)  / c124 - c648 / c371 - ( ( c112 * 0.031090690869654895034 * ( c367 * c368 + c351 * 64.32793688582964224219 * c652)  + c648)  / c371 - ( 2. * c124 * c369 * c370)  / std::pow(c371, 2)) ;
            const double c654 = std::pow(c128, -3);
            const double c655 = std::pow(c378, 2);
            const double c656 = c333 * c235 + c68 * c646 + c571 - ( ( c341 * c380 + c133 * ( c340 * c234 + c67 * (rhoa >= eps ? (rhob >= eps ? c334 * c339 + c78 * ( c303 * c572 + c237 * c635)  + c339 * c334 + c69 * -4. * ( c338 * c573 + c239 * 0.052242345970467199135 * ( c336 * c337 + c76 * ( c335 * c242 + c74 * 2. * gammaaa + c574)  + c337 * c336 + c75 * ( -1.33333333333333333333 * ( c300 * c575 + c245 * c633)  + -1.33333333333333333333 * ( c301 * c576 + c246 * c634) ) ) )  : 0.) : 0.) + c577)  + c380 * c341 + c80 * ( (rhoa >= eps ? rhoa * (c105 >= 0 ?  - c646 : 0.) : 0.) + (rhob >= eps ? c379 + c379 + rhob * (c131 >= 0 ? 0.015545345434827447517 * ( ( 0.016681137650787305 * ( c373 * c376 + c129 * ( c349 * c372 + c126 * c647 + c372 * c349 + c111 * c653)  + c376 * c373 + c127 * (  - ( c375 * -2. * c654 * c375 + c374 * 0.031090690869654895034 * ( c653 + 2. * ( std::pow(c372, 2) + c125 * c653) ) ) ) ) )  / c378 - std::pow(c377, 2) / c655)  - c652 - c646 : 0.) : 0.)) )  / c1 - c579 - c580) ;
            const double c657 = ( 0.016681137650787305 * c318)  / c55 - ( c325 * c385)  / c220;
            const double c658 = 0.031090690869654895034 * ( c315 * c391 + c41 * ( ( 0.016681137650787305 * ( c328 * c389 + c60 * ( c319 * c386 + c57 * c318 + c327 * c50 + c51 * c657)  + c330 * c387 + c58 * (  - ( c329 * c584 + c223 * 0.031090690869654895034 * ( c657 + 2. * ( c327 * c386 + c56 * c657) ) ) ) ) )  / c227 - ( c390 * c331)  / c516) ) ;
            const double c659 = c333 * c395 + c68 * c658 + c588;
            const double c660 = c340 * c394;
            const double c661 =  - c658;
            const double c662 = (rhoa >= eps ? rhoa * (c105 >= 0 ? c661 : 0.) : 0.);
            const double c663 = c659 - ( ( c341 * c412 + c133 * ( c660 + c67 * (rhoa >= eps ? (rhob >= eps ? c334 * c399 + c69 * -4. * ( c338 * c591 + c239 * 0.052242345970467199135 * ( c76 * ( c74 * c139 + c592)  + c337 * c397) )  : 0.) : 0.) + c594)  + c380 * c402 + c80 * ( c662 + (rhob >= eps ? c411 + rhob * (c131 >= 0 ? c661 : 0.) : 0.)) )  / c1 - c599) ;
            const double c664 = c382 * c416;
            const double c665 = 2. * c318;
            const double c666 = ( 0.016681137650787305 * c665)  / c55 - ( c325 * c420)  / c220;
            const double c667 = 0.031090690869654895034 * ( c315 * c426 + c41 * ( ( 0.016681137650787305 * ( c328 * c424 + c60 * ( c319 * c421 + c57 * c665 + c327 * c419 + c51 * c666)  + c330 * c422 + c58 * (  - ( c329 * c606 + c223 * 0.031090690869654895034 * ( c666 + 2. * ( c327 * c421 + c56 * c666) ) ) ) ) )  / c227 - ( c425 * c331)  / c516) ) ;
            const double c668 =  - c667;
            const double c669 = c333 * c430 + c68 * c667 + c610 - ( ( c341 * c440 + c133 * ( c340 * c429 + c67 * (rhoa >= eps ? (rhob >= eps ? c334 * c434 + c69 * -4. * ( c338 * c611 + c239 * 0.052242345970467199135 * ( c76 * ( c74 * (  - c240)  + c612)  + c337 * c432) )  : 0.) : 0.) + c613)  + c380 * c436 + c80 * ( (rhoa >= eps ? rhoa * (c105 >= 0 ? c668 : 0.) : 0.) + (rhob >= eps ? c439 + rhob * (c131 >= 0 ? c668 : 0.) : 0.)) )  / c1 - c615) ;
            const double c670 = ( 0.016681137650787305 * c348)  / c124 - ( c369 * c452)  / c371;
            const double c671 = -2. * c654 * c455;
            const double c672 = c659 - ( ( c341 * c459 + c133 * ( c660 + c67 * (rhoa >= eps ? (rhob >= eps ? c334 * c448 + c69 * -4. * ( c338 * c618 + c239 * 0.052242345970467199135 * ( c76 * c619 + c337 * c446) )  : 0.) : 0.) + c620)  + c380 * c450 + c80 * ( c662 + (rhob >= eps ? c458 + rhob * (c131 >= 0 ? 0.015545345434827447517 * ( ( 0.016681137650787305 * ( c373 * c456 + c129 * ( c349 * c453 + c126 * c348 + c372 * c110 + c111 * c670)  + c376 * c454 + c127 * (  - ( c375 * c671 + c374 * 0.031090690869654895034 * ( c670 + 2. * ( c372 * c453 + c125 * c670) ) ) ) ) )  / c378 - ( c457 * c377)  / c655)  - c658 : 0.) : 0.)) )  / c1 - c621) ;
            const double c673 = c333 * c468 + c627 - ( ( c133 * ( c340 * c467 + c628)  + c380 * c469)  / c1 - c629) ;
            const double c674 = c383 * c474 + c138 * ( c471 + c1 * c673)  + c384 * c472 + c136 * 2.8 * ( c382 * c473 + c137 * c673 + c631) ;
            const double c675 = 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c387 * c389 + c60 * ( c50 * c386 + c386 * c50)  + c389 * c387 + c58 * (  - ( c388 * c584 + c223 * 0.031090690869654895034 * 2. * std::pow(c386, 2)) ) ) )  / c227 - std::pow(c390, 2) / c516) ;
            const double c676 = 2. * std::pow(c393, 2);
            const double c677 = c392 * c395 + c68 * c675 + c395 * c392 + c63 * (  - c676) ;
            const double c678 = c400 * c394;
            const double c679 = c79 * c676;
            const double c680 =  - c675;
            const double c681 = (rhob >= eps ? rhob * (c131 >= 0 ? c680 : 0.) : 0.);
            const double c682 = c677 - ( c402 * c412 + c133 * ( c678 + c67 * (rhoa >= eps ? (rhob >= eps ? c69 * -4. * c398 * c591 : 0.) : 0.) + c394 * c400 + c679)  + c412 * c402 + c80 * ( (rhoa >= eps ? rhoa * (c105 >= 0 ? 0.015545345434827447517 * ( ( 0.016681137650787305 * ( c405 * c407 + c103 * ( c84 * c404 + c404 * c84)  + c407 * c405 + c101 * (  - ( c406 * c596 + c284 * 0.031090690869654895034 * 2. * std::pow(c404, 2)) ) ) )  / c288 - std::pow(c408, 2) / c538)  - c675 : 0.) : 0.) + c681) )  / c1;
            const double c683 = c414 * c416;
            const double c684 = c135 * 3. * c393 * c394;
            const double c685 = 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c387 * c424 + c60 * ( c50 * c421 + c386 * c419)  + c389 * c422 + c58 * (  - ( c388 * c606 + c223 * 0.031090690869654895034 * 2. * c386 * c421) ) ) )  / c227 - ( c425 * c390)  / c516) ;
            const double c686 = 2. * c393 * c428;
            const double c687 =  - c685;
            const double c688 = c392 * c430 + c68 * c685 + c395 * c427 + c63 * (  - c686)  - ( c402 * c440 + c133 * ( c400 * c429 + c67 * (rhoa >= eps ? (rhob >= eps ? c69 * -4. * c398 * c611 : 0.) : 0.) + c394 * c435 + c79 * c686)  + c412 * c436 + c80 * ( (rhoa >= eps ? rhoa * (c105 >= 0 ? c687 : 0.) : 0.) + (rhob >= eps ? rhob * (c131 >= 0 ? c687 : 0.) : 0.)) )  / c1;
            const double c689 = c394 * c449 + c679;
            const double c690 = (rhoa >= eps ? rhoa * (c105 >= 0 ? c680 : 0.) : 0.);
            const double c691 = c677 - ( c402 * c459 + c133 * ( c678 + c67 * (rhoa >= eps ? (rhob >= eps ? c69 * -4. * c398 * c618 : 0.) : 0.) + c689)  + c412 * c450 + c80 * ( c690 + c681) )  / c1;
            const double c692 = c416 * c461 + c684;
            const double c693 = (  - c464)  / c232;
            const double c694 = 2. * ( c393 * c466 + c66 * c693) ;
            const double c695 = c392 * c468 + c63 * (  - c694) ;
            const double c696 = c79 * c694;
            const double c697 = c695 - ( c133 * ( c400 * c467 + c696)  + c412 * c469)  / c1;
            const double c698 = c416 * c471 + c135 * 3. * ( c393 * c467 + c67 * c693) ;
            const double c699 = c415 * c474 + c138 * c1 * c697 + c418 * c472 + c136 * 2.8 * ( c414 * c473 + c137 * c697 + c698) ;
            const double c700 = 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c422 * c424 + c60 * ( c419 * c421 + c421 * c419)  + c424 * c422 + c58 * (  - ( c423 * c606 + c223 * 0.031090690869654895034 * 2. * std::pow(c421, 2)) ) ) )  / c227 - std::pow(c425, 2) / c516) ;
            const double c701 = 2. * std::pow(c428, 2);
            const double c702 =  - c700;
            const double c703 = c427 * c430 + c68 * c700 + c430 * c427 + c63 * (  - c701)  - ( c436 * c440 + c133 * ( c435 * c429 + c67 * (rhoa >= eps ? (rhob >= eps ? c69 * -4. * c433 * c611 : 0.) : 0.) + c429 * c435 + c79 * c701)  + c440 * c436 + c80 * ( (rhoa >= eps ? rhoa * (c105 >= 0 ? c702 : 0.) : 0.) + (rhob >= eps ? rhob * (c131 >= 0 ? c702 : 0.) : 0.)) )  / c1;
            const double c704 = 0.031090690869654895034 * c41 * ( ( 0.016681137650787305 * ( c422 * c389 + c60 * ( c419 * c386 + c421 * c50)  + c424 * c387 + c58 * (  - ( c423 * c584 + c223 * 0.031090690869654895034 * 2. * c421 * c386) ) ) )  / c227 - ( c390 * c425)  / c516) ;
            const double c705 = 2. * c428 * c393;
            const double c706 =  - c704;
            const double c707 = c427 * c395 + c68 * c704 + c430 * c392 + c63 * (  - c705)  - ( c436 * c459 + c133 * ( c435 * c394 + c67 * (rhoa >= eps ? (rhob >= eps ? c69 * -4. * c433 * c618 : 0.) : 0.) + c429 * c449 + c79 * c705)  + c440 * c450 + c80 * ( (rhoa >= eps ? rhoa * (c105 >= 0 ? c706 : 0.) : 0.) + (rhob >= eps ? rhob * (c131 >= 0 ? c706 : 0.) : 0.)) )  / c1;
            const double c708 = ( -2. * c464)  / c232;
            const double c709 = 2. * ( c428 * c466 + c66 * c708) ;
            const double c710 = c427 * c468 + c63 * (  - c709)  - ( c133 * ( c435 * c467 + c79 * c709)  + c440 * c469)  / c1;
            const double c711 = c443 * c474 + c138 * c1 * c710 + c445 * c472 + c136 * 2.8 * ( c442 * c473 + c137 * c710 + c444 * c471 + c135 * 3. * ( c428 * c467 + c67 * c708) ) ;
            const double c712 = c677 - ( c450 * c459 + c133 * ( c449 * c394 + c67 * (rhoa >= eps ? (rhob >= eps ? c69 * -4. * c447 * c618 : 0.) : 0.) + c689)  + c459 * c450 + c80 * ( c690 + (rhob >= eps ? rhob * (c131 >= 0 ? 0.015545345434827447517 * ( ( 0.016681137650787305 * ( c454 * c456 + c129 * ( c110 * c453 + c453 * c110)  + c456 * c454 + c127 * (  - ( c455 * c671 + c374 * 0.031090690869654895034 * 2. * std::pow(c453, 2)) ) ) )  / c378 - std::pow(c457, 2) / c655)  - c675 : 0.) : 0.)) )  / c1;
            const double c713 = c695 - ( c133 * ( c449 * c467 + c696)  + c459 * c469)  / c1;
            const double c714 = c462 * c474 + c138 * c1 * c713 + c463 * c472 + c136 * 2.8 * ( c461 * c473 + c137 * c713 + c698) ;
            const double c715 = (  - c624 * c465)  / c518;
            const double c716 = 2. * ( std::pow(c466, 2) + c66 * c715) ;
            const double c717 = c63 * (  - c716)  - ( c133 * c79 * c716)  / c1;
            const double c718 = c472 * c474 + c138 * c1 * c717 + c474 * c472 + c136 * 2.8 * ( c471 * c473 + c137 * c717 + c473 * c471 + c135 * 3. * ( c466 * c467 + c67 * c715) ) ;
            if (rhoa >= eps)
                result.d2e_drara = c295 * c298 + c138 * ( c294 + c294 + c1 * c541)  + c298 * c295 + c136 * 2.8 * ( c542 + c137 * c541 + c296 * c294 + c543) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c295 * c384 + c138 * ( c382 + c294 + c1 * c581)  + c298 * c383 + c136 * 2.8 * ( c542 + c137 * c581 + c582) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c295 * c418 + c138 * ( c414 + c1 * c600)  + c298 * c415 + c136 * 2.8 * ( c601 + c137 * c600 + c603) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c295 * c445 + c138 * ( c442 + c1 * c616)  + c298 * c443 + c136 * 2.8 * ( c294 * c444 + c137 * c616 + c617) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c295 * c463 + c138 * ( c461 + c1 * c622)  + c298 * c462 + c136 * 2.8 * ( c601 + c137 * c622 + c623) ;
            if (rhoa >= eps && tau_a)
                result.d2e_drata = c632;
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = c632;
            if (rhob >= eps)
                result.d2e_drbrb = c383 * c384 + c138 * ( c382 + c382 + c1 * c656)  + c384 * c383 + c136 * 2.8 * ( c382 * c296 + c137 * c656 + c582) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c383 * c418 + c138 * ( c414 + c1 * c663)  + c384 * c415 + c136 * 2.8 * ( c664 + c137 * c663 + c603) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c383 * c445 + c138 * ( c442 + c1 * c669)  + c384 * c443 + c136 * 2.8 * ( c382 * c444 + c137 * c669 + c617) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c383 * c463 + c138 * ( c461 + c1 * c672)  + c384 * c462 + c136 * 2.8 * ( c664 + c137 * c672 + c623) ;
            if (rhob >= eps && tau_a)
                result.d2e_drbta = c674;
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = c674;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c415 * c418 + c138 * c1 * c682 + c418 * c415 + c136 * 2.8 * ( c683 + c137 * c682 + c416 * c414 + c684) ;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c415 * c445 + c138 * c1 * c688 + c418 * c443 + c136 * 2.8 * ( c414 * c444 + c137 * c688 + c416 * c442 + c135 * 3. * c393 * c429) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c415 * c463 + c138 * c1 * c691 + c418 * c462 + c136 * 2.8 * ( c683 + c137 * c691 + c692) ;
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = c699;
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = c699;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c443 * c445 + c138 * c1 * c703 + c445 * c443 + c136 * 2.8 * ( c442 * c444 + c137 * c703 + c444 * c442 + c135 * 3. * c428 * c429) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c443 * c463 + c138 * c1 * c707 + c445 * c462 + c136 * 2.8 * ( c442 * c416 + c137 * c707 + c444 * c461 + c135 * 3. * c428 * c394) ;
            if (std::abs(gammaab) >= eps_gamma && tau_a)
                result.d2e_dgabta = c711;
            if (std::abs(gammaab) >= eps_gamma && tau_b)
                result.d2e_dgabtb = c711;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c462 * c463 + c138 * c1 * c712 + c463 * c462 + c136 * 2.8 * ( c461 * c416 + c137 * c712 + c692) ;
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = c714;
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = c714;
            if (tau_a)
                result.d2e_dtata = c718;
            if (tau_a && tau_b)
                result.d2e_dtatb = c718;
            if (tau_b)
                result.d2e_dtbtb = c718;


            return result;
        }
    }
}

