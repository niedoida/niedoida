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
        XCFunctionalData pw6b95_xc_functional(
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

            const double c1 = std::pow(6. / Pi, 0.33333333333333333333);
            const double c2 = std::pow(rhoa, 1.33333333333333333333);
            const double c3 = std::pow(rhob, 1.33333333333333333333);
            const double c4 = std::sqrt(gammaaa);
            const double c5 = c4 / c2;
            const double c6 = std::pow(c5, 2);
            const double c7 = 0.00538 - 5. * std::pow(36. * Pi, -1.66666666666666666666);
            const double c8 = c7 * c6;
            const double c9 = std::exp( - 1.7382 * c6);
            const double c10 = std::pow(c5, 3.8901);
            const double c11 = 0.00538 * c6 - c8 * c9 - 0.000001 * c10;
            const double c12 = std::asinh(c5);
            const double c13 = 0.03228 * c4;
            const double c14 = c12 * c13;
            const double c15 = std::pow(4. * Pi, 0.33333333333333333333);
            const double c16 = std::pow(3., 1.33333333333333333333);
            const double c17 = c14 / c2 + ( 0.2e-5 * c10 * c15)  / c16 + 1.;
            const double c18 = std::pow(c17, -1);
            const double c19 = c11 * c18;
            const double c20 = std::sqrt(gammabb);
            const double c21 = c20 / c3;
            const double c22 = std::pow(c21, 2);
            const double c23 = c7 * c22;
            const double c24 = std::exp( - 1.7382 * c22);
            const double c25 = std::pow(c21, 3.8901);
            const double c26 = 0.00538 * c22 - c23 * c24 - 0.000001 * c25;
            const double c27 = std::asinh(c21);
            const double c28 = 0.03228 * c20;
            const double c29 = c27 * c28;
            const double c30 = c29 / c3 + ( 0.2e-5 * c25 * c15)  / c16 + 1.;
            const double c31 = std::pow(c30, -1);
            const double c32 = c26 * c31;
            const double c33 = std::pow(rhoa, -2.66666666666666666666);
            const double c34 = gammaaa * c33;
            const double c35 = 0.03668 * c34 + 1.;
            const double c36 = std::pow(c35, -2);
            const double c37 = Pi * rhoa;
            const double c38 = 48. / c37;
            const double c39 = std::pow(c38, 0.33333333333333333333);
            const double c40 = 0.05137 * c39 + 1.;
            const double c41 = 0.25 * c39;
            const double c42 = std::sqrt(c41);
            const double c43 = 0.0310907 * ( 14.1189 * c42 + 1.549425 * c39 + 0.84155 * c39 * c42 + 0.62517 * std::pow(c41, 2)) ;
            const double c44 = 1. / c43;
            const double c45 = std::log1p(c44);
            const double c46 = 0.0310907 * c40 * c45;
            const double c47 = rhoa * c46;
            const double c48 = std::pow(rhoa, -1.66666666666666666666);
            const double c49 = taua * c48 - c34 / 8.;
            const double c50 = c47 * c49;
            const double c51 = std::pow(rhob, -2.66666666666666666666);
            const double c52 = gammabb * c51;
            const double c53 = 0.03668 * c52 + 1.;
            const double c54 = std::pow(c53, -2);
            const double c55 = Pi * rhob;
            const double c56 = 48. / c55;
            const double c57 = std::pow(c56, 0.33333333333333333333);
            const double c58 = 0.05137 * c57 + 1.;
            const double c59 = 0.25 * c57;
            const double c60 = std::sqrt(c59);
            const double c61 = 0.0310907 * ( 14.1189 * c60 + 1.549425 * c57 + 0.84155 * c57 * c60 + 0.62517 * std::pow(c59, 2)) ;
            const double c62 = 1. / c61;
            const double c63 = std::log1p(c62);
            const double c64 = 0.0310907 * c58 * c63;
            const double c65 = rhob * c64;
            const double c66 = std::pow(rhob, -1.66666666666666666666);
            const double c67 = taub * c66 - c52 / 8.;
            const double c68 = c65 * c67;
            const double c69 = rhoa + rhob;
            const double c70 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c71 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c72 = c70 * c71;
            const double c73 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c74 = std::pow(c73, 2);
            const double c75 = c74 + 1.;
            const double c76 = c72 * c75;
            const double c77 = Pi * c69;
            const double c78 = 48. / c77;
            const double c79 = std::pow(c78, 0.33333333333333333333);
            const double c80 = 0.0278125 * c79 + 1.;
            const double c81 = 0.25 * c79;
            const double c82 = std::sqrt(c81);
            const double c83 = c79 * c82;
            const double c84 = std::pow(c81, 2);
            const double c85 = 0.0337738 * ( 10.357 * c82 + 0.905775 * c79 + 0.220065 * c83 + 0.49671 * c84) ;
            const double c86 = 1. / c85;
            const double c87 = std::log1p(c86);
            const double c88 = c80 * c87;
            const double c89 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c90 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c91 = 0.5 * ( std::pow(c89, 1.33333333333333333333) + std::pow(c90, 1.33333333333333333333) - 2.) ;
            const double c92 = 0.0337738 * c88 * c91;
            const double c93 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c94 = 1.70992093416136527557 * c93;
            const double c95 = 0.053425 * c79 + 1.;
            const double c96 = 0.0621814 * ( 7.5957 * c82 + 0.8969 * c79 + 0.40955 * c83 + 0.49294 * c84) ;
            const double c97 = 1. / c96;
            const double c98 = std::log1p(c97);
            const double c99 = 0.0621814 * c95 * c98;
            const double c100 = std::pow(c73, 4);
            const double c101 = 0.05137 * c79 + 1.;
            const double c102 = 0.0310907 * ( 14.1189 * c82 + 1.549425 * c79 + 0.84155 * c83 + 0.62517 * c84) ;
            const double c103 = 1. / c102;
            const double c104 = std::log1p(c103);
            const double c105 = c99 - 0.0310907 * c101 * c104;
            const double c106 = c105 * c91;
            const double c107 = ( c76 * c92)  / c94 - c99 + ( c100 * c106)  / c93;
            const double c108 = c69 * c107 + c47 + c65;
            const double c109 = 0.00262 * ( c34 + c52)  + 1.;
            const double c110 = std::pow(c109, -1);
            result.e = -0.72 * ( 0.75 * c1 * ( c2 + c3)  + (rhoa >= eps ? c2 * c19 : 0.) + (rhob >= eps ? c3 * c32 : 0.))  + (rhoa >= eps ? (  - c36 * c50)  / 4.55779987234559713728 : 0.) + (rhob >= eps ? (  - c54 * c68)  / 4.55779987234559713728 : 0.) + (rhoa >= eps ? (rhob >= eps ? c108 * c110 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c111 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c112 =  - c111 * c4;
            const double c113 = std::pow(c2, 2);
            const double c114 = c112 / c113;
            const double c115 = 2. * c5 * c114;
            const double c116 = c7 * c115;
            const double c117 =  - 1.7382 * c115;
            const double c118 = c9 * c117;
            const double c119 = std::pow(c5, 2.8901);
            const double c120 = 3.8901 * c119 * c114;
            const double c121 = 0.00538 * c115 - ( c9 * c116 + c8 * c118)  - 0.1e-5 * c120;
            const double c122 = std::pow(c17, -2);
            const double c123 = std::sqrt(c6 + 1.);
            const double c124 = c114 / c123;
            const double c125 = c13 * c124;
            const double c126 = c111 * c14;
            const double c127 = c125 / c2 - c126 / c113 + ( 0.2e-5 * c15 * c120)  / c16;
            const double c128 =  - c122 * c127;
            const double c129 = c18 * c121 + c11 * c128;
            const double c130 = std::pow(c35, -3);
            const double c131 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c132 = gammaaa * c131;
            const double c133 = 0.03668 * c132;
            const double c134 = -2. * c130 * c133;
            const double c135 = std::pow(c38, -0.66666666666666666666);
            const double c136 = -48. * Pi;
            const double c137 = std::pow(c37, 2);
            const double c138 = c136 / c137;
            const double c139 = 0.33333333333333333333 * c135 * c138;
            const double c140 = 0.05137 * c139;
            const double c141 = 0.25 * c139;
            const double c142 = 2. * c42;
            const double c143 = c141 / c142;
            const double c144 = 0.0310907 * ( 14.1189 * c143 + 1.549425 * c139 + 0.84155 * ( c42 * c139 + c39 * c143)  + 0.62517 * 2. * c41 * c141) ;
            const double c145 =  - c144;
            const double c146 = std::pow(c43, 2);
            const double c147 = c145 / c146;
            const double c148 = c44 + 1.;
            const double c149 = c147 / c148;
            const double c150 = 0.0310907 * ( c45 * c140 + c40 * c149) ;
            const double c151 = c46 + rhoa * c150;
            const double c152 = -1.66666666666666666666 * c33;
            const double c153 = taua * c152 - c132 / 8.;
            const double c154 = c49 * c151 + c47 * c153;
            const double c155 = 2. * rhob;
            const double c156 = std::pow(c69, 2);
            const double c157 = c155 / c156;
            const double c158 = -2. * rhob;
            const double c159 = c158 / c156;
            const double c160 = c71 * c157 + c70 * c159;
            const double c161 = 2. * c73 * c157;
            const double c162 = c75 * c160 + c72 * c161;
            const double c163 = std::pow(c78, -0.66666666666666666666);
            const double c164 = std::pow(c77, 2);
            const double c165 = c136 / c164;
            const double c166 = 0.33333333333333333333 * c163 * c165;
            const double c167 = 0.0278125 * c166;
            const double c168 = 0.25 * c166;
            const double c169 = 2. * c82;
            const double c170 = c168 / c169;
            const double c171 = c82 * c166 + c79 * c170;
            const double c172 = 2. * c81 * c168;
            const double c173 = 0.0337738 * ( 10.357 * c170 + 0.905775 * c166 + 0.220065 * c171 + 0.49671 * c172) ;
            const double c174 =  - c173;
            const double c175 = std::pow(c85, 2);
            const double c176 = c174 / c175;
            const double c177 = c86 + 1.;
            const double c178 = c176 / c177;
            const double c179 = c87 * c167 + c80 * c178;
            const double c180 = c91 * c179;
            const double c181 = std::pow(c89, 0.33333333333333333333);
            const double c182 = 1.9999999999999998 * rhob;
            const double c183 = c182 / c156;
            const double c184 = std::pow(c90, 0.33333333333333333333);
            const double c185 = -1.9999999999999998 * rhob;
            const double c186 = c185 / c156;
            const double c187 = 0.5 * ( 1.33333333333333333333 * c181 * c183 + 1.33333333333333333333 * c184 * c186) ;
            const double c188 = 0.0337738 * ( c180 + c88 * c187) ;
            const double c189 = 0.053425 * c166;
            const double c190 = 0.0621814 * ( 7.5957 * c170 + 0.8969 * c166 + 0.40955 * c171 + 0.49294 * c172) ;
            const double c191 =  - c190;
            const double c192 = std::pow(c96, 2);
            const double c193 = c191 / c192;
            const double c194 = c97 + 1.;
            const double c195 = c193 / c194;
            const double c196 = 0.0621814 * ( c98 * c189 + c95 * c195) ;
            const double c197 = std::pow(c73, 3);
            const double c198 = 4. * c197 * c157;
            const double c199 = 0.05137 * c166;
            const double c200 = 0.0310907 * ( 14.1189 * c170 + 1.549425 * c166 + 0.84155 * c171 + 0.62517 * c172) ;
            const double c201 =  - c200;
            const double c202 = std::pow(c102, 2);
            const double c203 = c201 / c202;
            const double c204 = c103 + 1.;
            const double c205 = c203 / c204;
            const double c206 = c196 - 0.0310907 * ( c104 * c199 + c101 * c205) ;
            const double c207 = c91 * c206;
            const double c208 = c207 + c105 * c187;
            const double c209 = ( c92 * c162 + c76 * c188)  / c94 - c196 + ( c106 * c198 + c100 * c208)  / c93;
            const double c210 = c107 + c69 * c209 + c151;
            const double c211 = std::pow(c109, -2);
            const double c212 = 0.00262 * c132;
            const double c213 =  - c211 * c212;
            const double c214 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c215 =  - c214 * c20;
            const double c216 = std::pow(c3, 2);
            const double c217 = c215 / c216;
            const double c218 = 2. * c21 * c217;
            const double c219 = c7 * c218;
            const double c220 =  - 1.7382 * c218;
            const double c221 = c24 * c220;
            const double c222 = std::pow(c21, 2.8901);
            const double c223 = 3.8901 * c222 * c217;
            const double c224 = 0.00538 * c218 - ( c24 * c219 + c23 * c221)  - 0.1e-5 * c223;
            const double c225 = std::pow(c30, -2);
            const double c226 = std::sqrt(c22 + 1.);
            const double c227 = c217 / c226;
            const double c228 = c28 * c227;
            const double c229 = c214 * c29;
            const double c230 = c228 / c3 - c229 / c216 + ( 0.2e-5 * c15 * c223)  / c16;
            const double c231 =  - c225 * c230;
            const double c232 = c31 * c224 + c26 * c231;
            const double c233 = std::pow(c53, -3);
            const double c234 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c235 = gammabb * c234;
            const double c236 = 0.03668 * c235;
            const double c237 = -2. * c233 * c236;
            const double c238 = std::pow(c56, -0.66666666666666666666);
            const double c239 = std::pow(c55, 2);
            const double c240 = c136 / c239;
            const double c241 = 0.33333333333333333333 * c238 * c240;
            const double c242 = 0.05137 * c241;
            const double c243 = 0.25 * c241;
            const double c244 = 2. * c60;
            const double c245 = c243 / c244;
            const double c246 = 0.0310907 * ( 14.1189 * c245 + 1.549425 * c241 + 0.84155 * ( c60 * c241 + c57 * c245)  + 0.62517 * 2. * c59 * c243) ;
            const double c247 =  - c246;
            const double c248 = std::pow(c61, 2);
            const double c249 = c247 / c248;
            const double c250 = c62 + 1.;
            const double c251 = c249 / c250;
            const double c252 = 0.0310907 * ( c63 * c242 + c58 * c251) ;
            const double c253 = c64 + rhob * c252;
            const double c254 = -1.66666666666666666666 * c51;
            const double c255 = taub * c254 - c235 / 8.;
            const double c256 = c67 * c253 + c65 * c255;
            const double c257 = -2. * rhoa;
            const double c258 = c257 / c156;
            const double c259 = 2. * rhoa;
            const double c260 = c259 / c156;
            const double c261 = c71 * c258 + c70 * c260;
            const double c262 = 2. * c73 * c258;
            const double c263 = c75 * c261 + c72 * c262;
            const double c264 = -1.9999999999999998 * rhoa;
            const double c265 = c264 / c156;
            const double c266 = 1.9999999999999998 * rhoa;
            const double c267 = c266 / c156;
            const double c268 = 0.5 * ( 1.33333333333333333333 * c181 * c265 + 1.33333333333333333333 * c184 * c267) ;
            const double c269 = 0.0337738 * ( c180 + c88 * c268) ;
            const double c270 = 4. * c197 * c258;
            const double c271 = c207 + c105 * c268;
            const double c272 = ( c92 * c263 + c76 * c269)  / c94 - c196 + ( c106 * c270 + c100 * c271)  / c93;
            const double c273 = c107 + c69 * c272 + c253;
            const double c274 = 0.00262 * c235;
            const double c275 =  - c211 * c274;
            const double c276 = 2. * c4;
            const double c277 = 1. / c276;
            const double c278 = c277 / c2;
            const double c279 = 2. * c5 * c278;
            const double c280 = c7 * c279;
            const double c281 =  - 1.7382 * c279;
            const double c282 = c9 * c281;
            const double c283 = 3.8901 * c119 * c278;
            const double c284 = 0.00538 * c279 - ( c9 * c280 + c8 * c282)  - 0.1e-5 * c283;
            const double c285 = c278 / c123;
            const double c286 = 0.03228 * c277;
            const double c287 = c13 * c285 + c12 * c286;
            const double c288 = c287 / c2 + ( 0.2e-5 * c15 * c283)  / c16;
            const double c289 =  - c122 * c288;
            const double c290 = c18 * c284 + c11 * c289;
            const double c291 = 0.03668 * c33;
            const double c292 = -2. * c130 * c291;
            const double c293 =  - c33 / 8.;
            const double c294 = c47 * c293;
            const double c295 = 0.00262 * c33;
            const double c296 =  - c211 * c295;
            const double c297 = 2. * c20;
            const double c298 = 1. / c297;
            const double c299 = c298 / c3;
            const double c300 = 2. * c21 * c299;
            const double c301 = c7 * c300;
            const double c302 =  - 1.7382 * c300;
            const double c303 = c24 * c302;
            const double c304 = 3.8901 * c222 * c299;
            const double c305 = 0.00538 * c300 - ( c24 * c301 + c23 * c303)  - 0.1e-5 * c304;
            const double c306 = c299 / c226;
            const double c307 = 0.03228 * c298;
            const double c308 = c28 * c306 + c27 * c307;
            const double c309 = c308 / c3 + ( 0.2e-5 * c15 * c304)  / c16;
            const double c310 =  - c225 * c309;
            const double c311 = c31 * c305 + c26 * c310;
            const double c312 = 0.03668 * c51;
            const double c313 = -2. * c233 * c312;
            const double c314 =  - c51 / 8.;
            const double c315 = c65 * c314;
            const double c316 = 0.00262 * c51;
            const double c317 =  - c211 * c316;
            const double c318 = c47 * c48;
            const double c319 = c65 * c66;
            if (rhoa >= eps)
                result.de_dra = -0.72 * ( 0.75 * c1 * c111 + (rhoa >= eps ? c19 * c111 + c2 * c129 : 0.))  + (rhoa >= eps ? 0.21940410461360743342 * (  - ( c50 * c134 + c36 * c154) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c210 + c108 * c213 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = -0.72 * ( 0.75 * c1 * c214 + (rhob >= eps ? c32 * c214 + c3 * c232 : 0.))  + (rhob >= eps ? 0.21940410461360743342 * (  - ( c68 * c237 + c54 * c256) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c273 + c108 * c275 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = -0.72 * (rhoa >= eps ? c2 * c290 : 0.) + (rhoa >= eps ? 0.21940410461360743342 * (  - ( c50 * c292 + c36 * c294) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c108 * c296 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = -0.72 * (rhob >= eps ? c3 * c311 : 0.) + (rhob >= eps ? 0.21940410461360743342 * (  - ( c68 * c313 + c54 * c315) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c108 * c317 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? 0.21940410461360743342 * (  - c36 * c318)  : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? 0.21940410461360743342 * (  - c54 * c319)  : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c320 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c321 = 2. * c2 * c111;
            const double c322 = std::pow(c113, 2);
            const double c323 = (  - c4 * c320)  / c113 - ( c321 * c112)  / c322;
            const double c324 = 2. * ( std::pow(c114, 2) + c5 * c323) ;
            const double c325 = std::pow(c5, 1.8901);
            const double c326 = 3.8901 * ( c114 * 2.8901 * c325 * c114 + c119 * c323) ;
            const double c327 = std::pow(c17, -3);
            const double c328 = 2. * c123;
            const double c329 = std::pow(c123, 2);
            const double c330 = c111 * c125;
            const double c331 = std::pow(c35, -4);
            const double c332 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c333 = 0.33333333333333333333 * ( c138 * -0.66666666666666666666 * std::pow(c38, -1.66666666666666666666) * c138 + c135 * (  - 2. * c37 * Pi * c136)  / std::pow(c137, 2)) ;
            const double c334 = 0.25 * c333;
            const double c335 = c334 / c142 - ( 2. * c143 * c141)  / std::pow(c142, 2);
            const double c336 = c150 + c150 + rhoa * 0.0310907 * ( c140 * c149 + c45 * 0.05137 * c333 + c149 * c140 + c40 * ( ( (  - 0.0310907 * ( 14.1189 * c335 + 1.549425 * c333 + 0.84155 * ( c139 * c143 + c42 * c333 + c143 * c139 + c39 * c335)  + 0.62517 * 2. * ( std::pow(c141, 2) + c41 * c334) ) )  / c146 - ( 2. * c43 * c144 * c145)  / std::pow(c146, 2))  / c148 - std::pow(c147, 2) / std::pow(c148, 2)) ) ;
            const double c337 = 2. * c69;
            const double c338 = c337 * c155;
            const double c339 = std::pow(c156, 2);
            const double c340 = (  - c338)  / c339;
            const double c341 = c337 * c158;
            const double c342 = 0.33333333333333333333 * ( c165 * -0.66666666666666666666 * std::pow(c78, -1.66666666666666666666) * c165 + c163 * (  - 2. * c77 * Pi * c136)  / std::pow(c164, 2)) ;
            const double c343 = 0.25 * c342;
            const double c344 = c343 / c169 - ( 2. * c170 * c168)  / std::pow(c169, 2);
            const double c345 = c166 * c170 + c82 * c342 + c170 * c166 + c79 * c344;
            const double c346 = 2. * ( std::pow(c168, 2) + c81 * c343) ;
            const double c347 = c91 * ( c167 * c178 + c87 * 0.0278125 * c342 + c178 * c167 + c80 * ( ( (  - 0.0337738 * ( 10.357 * c344 + 0.905775 * c342 + 0.220065 * c345 + 0.49671 * c346) )  / c175 - ( 2. * c85 * c173 * c174)  / std::pow(c175, 2))  / c177 - std::pow(c176, 2) / std::pow(c177, 2)) ) ;
            const double c348 = c187 * c179;
            const double c349 = std::pow(c89, -0.66666666666666666666);
            const double c350 = c337 * c182;
            const double c351 = std::pow(c90, -0.66666666666666666666);
            const double c352 = c337 * c185;
            const double c353 = 0.5 * ( 1.33333333333333333333 * ( c183 * 0.33333333333333333333 * c349 * c183 + c181 * (  - c350)  / c339)  + 1.33333333333333333333 * ( c186 * 0.33333333333333333333 * c351 * c186 + c184 * (  - c352)  / c339) ) ;
            const double c354 = 0.0621814 * ( c189 * c195 + c98 * 0.053425 * c342 + c195 * c189 + c95 * ( ( (  - 0.0621814 * ( 7.5957 * c344 + 0.8969 * c342 + 0.40955 * c345 + 0.49294 * c346) )  / c192 - ( 2. * c96 * c190 * c191)  / std::pow(c192, 2))  / c194 - std::pow(c193, 2) / std::pow(c194, 2)) ) ;
            const double c355 = c91 * ( c354 - 0.0310907 * ( c199 * c205 + c104 * 0.05137 * c342 + c205 * c199 + c101 * ( ( (  - 0.0310907 * ( 14.1189 * c344 + 1.549425 * c342 + 0.84155 * c345 + 0.62517 * c346) )  / c202 - ( 2. * c102 * c200 * c201)  / std::pow(c202, 2))  / c204 - std::pow(c203, 2) / std::pow(c204, 2)) ) ) ;
            const double c356 = c187 * c206;
            const double c357 = std::pow(c109, -3);
            const double c358 = 2. / c156;
            const double c359 = c358 - c338 / c339;
            const double c360 = c179 * c268 + c347;
            const double c361 = 0.33333333333333333333 * c349 * c265;
            const double c362 = 1.9999999999999998 / c156;
            const double c363 = 0.33333333333333333333 * c351 * c267;
            const double c364 = 0.5 * ( 1.33333333333333333333 * ( c183 * c361 + c181 * ( c362 - c350 / c339) )  + 1.33333333333333333333 * ( c186 * c363 + c184 * (  - ( c362 + c352 / c339) ) ) ) ;
            const double c365 = 3. * c74 * c258;
            const double c366 = c206 * c268 + c355;
            const double c367 = -2. * c357 * c274;
            const double c368 = (  - c111 * c277)  / c113;
            const double c369 = 2. * ( c114 * c278 + c5 * c368) ;
            const double c370 = 2.8901 * c325 * c278;
            const double c371 = 3.8901 * ( c114 * c370 + c119 * c368) ;
            const double c372 = -2. * c327 * c288;
            const double c373 = c279 / c328;
            const double c374 = -3. * c331 * c291;
            const double c375 = -2. * c357 * c295;
            const double c376 = -2. * c357 * c316;
            const double c377 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c378 = 2. * c3 * c214;
            const double c379 = std::pow(c216, 2);
            const double c380 = (  - c20 * c377)  / c216 - ( c378 * c215)  / c379;
            const double c381 = 2. * ( std::pow(c217, 2) + c21 * c380) ;
            const double c382 = std::pow(c21, 1.8901);
            const double c383 = 3.8901 * ( c217 * 2.8901 * c382 * c217 + c222 * c380) ;
            const double c384 = std::pow(c30, -3);
            const double c385 = 2. * c226;
            const double c386 = std::pow(c226, 2);
            const double c387 = c214 * c228;
            const double c388 = std::pow(c53, -4);
            const double c389 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c390 = 0.33333333333333333333 * ( c240 * -0.66666666666666666666 * std::pow(c56, -1.66666666666666666666) * c240 + c238 * (  - 2. * c55 * Pi * c136)  / std::pow(c239, 2)) ;
            const double c391 = 0.25 * c390;
            const double c392 = c391 / c244 - ( 2. * c245 * c243)  / std::pow(c244, 2);
            const double c393 = c252 + c252 + rhob * 0.0310907 * ( c242 * c251 + c63 * 0.05137 * c390 + c251 * c242 + c58 * ( ( (  - 0.0310907 * ( 14.1189 * c392 + 1.549425 * c390 + 0.84155 * ( c241 * c245 + c60 * c390 + c245 * c241 + c57 * c392)  + 0.62517 * 2. * ( std::pow(c243, 2) + c59 * c391) ) )  / c248 - ( 2. * c61 * c246 * c247)  / std::pow(c248, 2))  / c250 - std::pow(c249, 2) / std::pow(c250, 2)) ) ;
            const double c394 = (  - c337 * c257)  / c339;
            const double c395 = 0.5 * ( 1.33333333333333333333 * ( c265 * c361 + c181 * (  - c337 * c264)  / c339)  + 1.33333333333333333333 * ( c267 * c363 + c184 * (  - c337 * c266)  / c339) ) ;
            const double c396 = (  - c214 * c298)  / c216;
            const double c397 = 2. * ( c217 * c299 + c21 * c396) ;
            const double c398 = 2.8901 * c382 * c299;
            const double c399 = 3.8901 * ( c217 * c398 + c222 * c396) ;
            const double c400 = -2. * c384 * c309;
            const double c401 = c300 / c385;
            const double c402 = -3. * c388 * c312;
            const double c403 = (  - 2. * c277)  / std::pow(c276, 2);
            const double c404 = c403 / c2;
            const double c405 = 2. * ( std::pow(c278, 2) + c5 * c404) ;
            const double c406 = 3.8901 * ( c278 * c370 + c119 * c404) ;
            const double c407 = (  - 2. * c298)  / std::pow(c297, 2);
            const double c408 = c407 / c3;
            const double c409 = 2. * ( std::pow(c299, 2) + c21 * c408) ;
            const double c410 = 3.8901 * ( c299 * c398 + c222 * c408) ;
            if (rhoa >= eps)
                result.d2e_drara = -0.72 * ( 0.75 * c1 * c320 + (rhoa >= eps ? c111 * c129 + c19 * c320 + c129 * c111 + c2 * ( c121 * c128 + c18 * ( 0.00538 * c324 - ( c116 * c118 + c9 * c7 * c324 + c118 * c116 + c8 * ( c117 * c118 + c9 * (  - 1.7382 * c324) ) )  - 0.1e-5 * c326)  + c128 * c121 + c11 * (  - ( c127 * -2. * c327 * c127 + c122 * ( ( c13 * ( c323 / c123 - ( c115 / c328 * c114)  / c329) )  / c2 - c330 / c113 - ( ( c14 * c320 + c330)  / c113 - ( c321 * c126)  / c322)  + ( 0.2e-5 * c15 * c326)  / c16) ) ) )  : 0.))  + (rhoa >= eps ? 0.21940410461360743342 * (  - ( c134 * c154 + c50 * -2. * ( c133 * -3. * c331 * c133 + c130 * 0.03668 * c332)  + c154 * c134 + c36 * ( c151 * c153 + c49 * c336 + c153 * c151 + c47 * ( taua * -1.66666666666666666666 * c131 - c332 / 8.) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c210 * c213 + c110 * ( c209 + c209 + c69 * ( ( c162 * c188 + c92 * ( c160 * c161 + c75 * ( c157 * c159 + c71 * c340 + c159 * c157 + c70 * (  - c341)  / c339)  + c161 * c160 + c72 * 2. * ( std::pow(c157, 2) + c73 * c340) )  + c188 * c162 + c76 * 0.0337738 * ( c179 * c187 + c347 + c348 + c88 * c353) )  / c94 - c354 + ( c198 * c208 + c106 * 4. * ( c157 * 3. * c74 * c157 + c197 * c340)  + c208 * c198 + c100 * ( c206 * c187 + c355 + c356 + c105 * c353) )  / c93)  + c336)  + c213 * c210 + c108 * (  - ( c212 * -2. * c357 * c212 + c211 * 0.00262 * c332) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c210 * c275 + c110 * ( c272 + c209 + c69 * ( ( c162 * c269 + c92 * ( c160 * c262 + c75 * ( c157 * c260 + c71 * c359 + c159 * c258 + c70 * (  - ( c358 + c341 / c339) ) )  + c161 * c261 + c72 * 2. * ( c157 * c258 + c73 * c359) )  + c188 * c263 + c76 * 0.0337738 * ( c360 + c348 + c88 * c364) )  / c94 - c354 + ( c198 * c271 + c106 * 4. * ( c157 * c365 + c197 * c359)  + c208 * c270 + c100 * ( c366 + c356 + c105 * c364) )  / c93) )  + c213 * c273 + c108 * (  - c212 * c367)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = -0.72 * (rhoa >= eps ? c111 * c290 + c2 * ( c121 * c289 + c18 * ( 0.00538 * c369 - ( c116 * c282 + c9 * c7 * c369 + c118 * c280 + c8 * ( c117 * c282 + c9 * (  - 1.7382 * c369) ) )  - 0.1e-5 * c371)  + c128 * c284 + c11 * (  - ( c127 * c372 + c122 * ( ( c124 * c286 + c13 * ( c368 / c123 - ( c373 * c114)  / c329) )  / c2 - ( c111 * c287)  / c113 + ( 0.2e-5 * c15 * c371)  / c16) ) ) )  : 0.) + (rhoa >= eps ? 0.21940410461360743342 * (  - ( c134 * c294 + c50 * -2. * ( c133 * c374 + c130 * 0.03668 * c131)  + c154 * c292 + c36 * ( c151 * c293 + c47 * (  - c131 / 8.) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c210 * c296 + c108 * (  - ( c212 * c375 + c211 * 0.00262 * c131) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c210 * c317 + c108 * (  - c212 * c376)  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? 0.21940410461360743342 * (  - ( c134 * c318 + c36 * ( c151 * c48 + c47 * c152) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = -0.72 * ( 0.75 * c1 * c377 + (rhob >= eps ? c214 * c232 + c32 * c377 + c232 * c214 + c3 * ( c224 * c231 + c31 * ( 0.00538 * c381 - ( c219 * c221 + c24 * c7 * c381 + c221 * c219 + c23 * ( c220 * c221 + c24 * (  - 1.7382 * c381) ) )  - 0.1e-5 * c383)  + c231 * c224 + c26 * (  - ( c230 * -2. * c384 * c230 + c225 * ( ( c28 * ( c380 / c226 - ( c218 / c385 * c217)  / c386) )  / c3 - c387 / c216 - ( ( c29 * c377 + c387)  / c216 - ( c378 * c229)  / c379)  + ( 0.2e-5 * c15 * c383)  / c16) ) ) )  : 0.))  + (rhob >= eps ? 0.21940410461360743342 * (  - ( c237 * c256 + c68 * -2. * ( c236 * -3. * c388 * c236 + c233 * 0.03668 * c389)  + c256 * c237 + c54 * ( c253 * c255 + c67 * c393 + c255 * c253 + c65 * ( taub * -1.66666666666666666666 * c234 - c389 / 8.) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c273 * c275 + c110 * ( c272 + c272 + c69 * ( ( c263 * c269 + c92 * ( c261 * c262 + c75 * ( c258 * c260 + c71 * c394 + c260 * c258 + c70 * (  - c337 * c259)  / c339)  + c262 * c261 + c72 * 2. * ( std::pow(c258, 2) + c73 * c394) )  + c269 * c263 + c76 * 0.0337738 * ( c360 + c268 * c179 + c88 * c395) )  / c94 - c354 + ( c270 * c271 + c106 * 4. * ( c258 * c365 + c197 * c394)  + c271 * c270 + c100 * ( c366 + c268 * c206 + c105 * c395) )  / c93)  + c393)  + c275 * c273 + c108 * (  - ( c274 * c367 + c211 * 0.00262 * c389) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c273 * c296 + c108 * (  - c274 * c375)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = -0.72 * (rhob >= eps ? c214 * c311 + c3 * ( c224 * c310 + c31 * ( 0.00538 * c397 - ( c219 * c303 + c24 * c7 * c397 + c221 * c301 + c23 * ( c220 * c303 + c24 * (  - 1.7382 * c397) ) )  - 0.1e-5 * c399)  + c231 * c305 + c26 * (  - ( c230 * c400 + c225 * ( ( c227 * c307 + c28 * ( c396 / c226 - ( c401 * c217)  / c386) )  / c3 - ( c214 * c308)  / c216 + ( 0.2e-5 * c15 * c399)  / c16) ) ) )  : 0.) + (rhob >= eps ? 0.21940410461360743342 * (  - ( c237 * c315 + c68 * -2. * ( c236 * c402 + c233 * 0.03668 * c234)  + c256 * c313 + c54 * ( c253 * c314 + c65 * (  - c234 / 8.) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c273 * c317 + c108 * (  - ( c274 * c376 + c211 * 0.00262 * c234) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? 0.21940410461360743342 * (  - ( c237 * c319 + c54 * ( c253 * c66 + c65 * c254) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = -0.72 * (rhoa >= eps ? c2 * ( c284 * c289 + c18 * ( 0.00538 * c405 - ( c280 * c282 + c9 * c7 * c405 + c282 * c280 + c8 * ( c281 * c282 + c9 * (  - 1.7382 * c405) ) )  - 0.1e-5 * c406)  + c289 * c284 + c11 * (  - ( c288 * c372 + c122 * ( ( c285 * c286 + c13 * ( c404 / c123 - ( c373 * c278)  / c329)  + c286 * c285 + c12 * 0.03228 * c403)  / c2 + ( 0.2e-5 * c15 * c406)  / c16) ) ) )  : 0.) + (rhoa >= eps ? 0.21940410461360743342 * (  - ( c292 * c294 + c50 * -2. * c291 * c374 + c294 * c292) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c108 * (  - c295 * c375)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c108 * (  - c295 * c376)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? 0.21940410461360743342 * (  - c292 * c318)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = -0.72 * (rhob >= eps ? c3 * ( c305 * c310 + c31 * ( 0.00538 * c409 - ( c301 * c303 + c24 * c7 * c409 + c303 * c301 + c23 * ( c302 * c303 + c24 * (  - 1.7382 * c409) ) )  - 0.1e-5 * c410)  + c310 * c305 + c26 * (  - ( c309 * c400 + c225 * ( ( c306 * c307 + c28 * ( c408 / c226 - ( c401 * c299)  / c386)  + c307 * c306 + c27 * 0.03228 * c407)  / c3 + ( 0.2e-5 * c15 * c410)  / c16) ) ) )  : 0.) + (rhob >= eps ? 0.21940410461360743342 * (  - ( c313 * c315 + c68 * -2. * c312 * c402 + c315 * c313) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c108 * (  - c316 * c376)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? 0.21940410461360743342 * (  - c313 * c319)  : 0.);


            return result;
        }
    }
}

