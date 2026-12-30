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
        XCFunctionalData revtpss_c_functional(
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
            const double c52 = 4. * c9;
            const double c53 = 3. / c52;
            const double c54 = std::pow(c53, 0.33333333333333333333);
            const double c55 = 0.06672455060314922 * ( 0.1 * c54 + 1.) ;
            const double c56 = 0.25 * c51 * c55;
            const double c57 = 0.1778 * c54 + 1.;
            const double c58 = 0.031090690869654895034 * c41;
            const double c59 =  - c39 / c58;
            const double c60 = 0.031090690869654895034 * std::expm1(c59);
            const double c61 = c57 * c60;
            const double c62 = c56 / c61;
            const double c63 = 0.031090690869654895034 * ( c62 + std::pow(c62, 2) + 1.) ;
            const double c64 = std::pow(c63, -1);
            const double c65 = c62 + 1.;
            const double c66 = c65 * c56;
            const double c67 = c64 * c66;
            const double c68 = c67 / c57;
            const double c69 = std::log1p(c68);
            const double c70 = c39 + 0.031090690869654895034 * c41 * c69;
            const double c71 = taua + taub;
            const double c72 = 8. * c1 * c71;
            const double c73 = c43 / c72;
            const double c74 = std::pow(c73, 2);
            const double c75 = 1. - c74;
            const double c76 = horner(c6, 0.59, 0.9269, 0.6225, 2.1540);
            const double c77 = std::pow(rhob, 2);
            const double c78 = rhoa * rhob;
            const double c79 = std::pow(rhoa, 2);
            const double c80 = c77 * gammaaa - 2. * c78 * gammaab + c79 * gammabb;
            const double c81 = std::pow(c1, -4.66666666666666666666);
            const double c82 = c80 * c81;
            const double c83 = std::pow(c2, -1.33333333333333333333) + std::pow(c3, -1.33333333333333333333);
            const double c84 = 0.052242345970467199135 * c82 * c83 + 1.;
            const double c85 = std::pow(c84, -4);
            const double c86 = (rhoa >= eps ? (rhob >= eps ? c76 * c85 : 4.2934) : 4.2934) + 1.;
            const double c87 = c86 * c74;
            const double c88 = 3. * c44 * rhoa;
            const double c89 = std::sqrt(std::pow(c88, 0.33333333333333333333) / Pi);
            const double c90 = 1.58740105196819947475 * c89 * rhoa;
            const double c91 = std::pow(c90, -2);
            const double c92 = gammaaa * c91;
            const double c93 = Pi * rhoa;
            const double c94 = 4. * c93;
            const double c95 = 3. / c94;
            const double c96 = std::pow(c95, 0.33333333333333333333);
            const double c97 = 0.06672455060314922 * ( 0.1 * c96 + 1.) ;
            const double c98 = 0.25 * c92 * c97;
            const double c99 = 0.1778 * c96 + 1.;
            const double c100 = 48. / c93;
            const double c101 = std::pow(c100, 0.33333333333333333333);
            const double c102 = 0.05137 * c101 + 1.;
            const double c103 = 0.25 * c101;
            const double c104 = std::sqrt(c103);
            const double c105 = 0.0310907 * ( 14.1189 * c104 + 1.549425 * c101 + 0.84155 * c101 * c104 + 0.62517 * std::pow(c103, 2)) ;
            const double c106 = 1. / c105;
            const double c107 = std::log1p(c106);
            const double c108 = 0.0310907 * c102 * c107;
            const double c109 = c108 / 0.015545345434827447517;
            const double c110 = 0.031090690869654895034 * std::expm1(c109);
            const double c111 = c99 * c110;
            const double c112 = c98 / c111;
            const double c113 = 0.031090690869654895034 * ( c112 + std::pow(c112, 2) + 1.) ;
            const double c114 = std::pow(c113, -1);
            const double c115 = c112 + 1.;
            const double c116 = c115 * c98;
            const double c117 = c114 * c116;
            const double c118 = c117 / c99;
            const double c119 = 0.015545345434827447517 * std::log1p(c118) - c108 - c70;
            const double c120 = (c119 >= 0 ? c119 : 0.);
            const double c121 = 3. * c44 * rhob;
            const double c122 = std::sqrt(std::pow(c121, 0.33333333333333333333) / Pi);
            const double c123 = 1.58740105196819947475 * c122 * rhob;
            const double c124 = std::pow(c123, -2);
            const double c125 = gammabb * c124;
            const double c126 = Pi * rhob;
            const double c127 = 4. * c126;
            const double c128 = 3. / c127;
            const double c129 = std::pow(c128, 0.33333333333333333333);
            const double c130 = 0.06672455060314922 * ( 0.1 * c129 + 1.) ;
            const double c131 = 0.25 * c125 * c130;
            const double c132 = 0.1778 * c129 + 1.;
            const double c133 = 48. / c126;
            const double c134 = std::pow(c133, 0.33333333333333333333);
            const double c135 = 0.05137 * c134 + 1.;
            const double c136 = 0.25 * c134;
            const double c137 = std::sqrt(c136);
            const double c138 = 0.0310907 * ( 14.1189 * c137 + 1.549425 * c134 + 0.84155 * c134 * c137 + 0.62517 * std::pow(c136, 2)) ;
            const double c139 = 1. / c138;
            const double c140 = std::log1p(c139);
            const double c141 = 0.0310907 * c135 * c140;
            const double c142 = c141 / 0.015545345434827447517;
            const double c143 = 0.031090690869654895034 * std::expm1(c142);
            const double c144 = c132 * c143;
            const double c145 = c131 / c144;
            const double c146 = 0.031090690869654895034 * ( c145 + std::pow(c145, 2) + 1.) ;
            const double c147 = std::pow(c146, -1);
            const double c148 = c145 + 1.;
            const double c149 = c148 * c131;
            const double c150 = c147 * c149;
            const double c151 = c150 / c132;
            const double c152 = 0.015545345434827447517 * std::log1p(c151) - c141 - c70;
            const double c153 = (c152 >= 0 ? c152 : 0.);
            const double c154 = (rhoa >= eps ? rhoa * c120 : 0.) + (rhob >= eps ? rhob * c153 : 0.);
            const double c155 = c87 * c154;
            const double c156 = c70 * c75 - c155 / c1;
            const double c157 = c1 * c156;
            const double c158 = std::pow(c73, 3);
            const double c159 = 2.8 * c156 * c158 + 1.;
            result.e = c157 * c159;


            if (n < 1)
                return result;

            // First derivatives

            const double c160 = 2. * rhob;
            const double c161 = std::pow(c1, 2);
            const double c162 = c160 / c161;
            const double c163 = -2. * rhob;
            const double c164 = c163 / c161;
            const double c165 = c3 * c162 + c2 * c164;
            const double c166 = 2. * c5 * c162;
            const double c167 = c7 * c165 + c4 * c166;
            const double c168 = std::pow(c10, -0.66666666666666666666);
            const double c169 = -48. * Pi;
            const double c170 = std::pow(c9, 2);
            const double c171 = c169 / c170;
            const double c172 = 0.33333333333333333333 * c168 * c171;
            const double c173 = 0.0278125 * c172;
            const double c174 = 0.25 * c172;
            const double c175 = 2. * c14;
            const double c176 = c174 / c175;
            const double c177 = c14 * c172 + c11 * c176;
            const double c178 = 2. * c13 * c174;
            const double c179 = 0.0337738 * ( 10.357 * c176 + 0.905775 * c172 + 0.220065 * c177 + 0.49671 * c178) ;
            const double c180 =  - c179;
            const double c181 = std::pow(c17, 2);
            const double c182 = c180 / c181;
            const double c183 = c18 + 1.;
            const double c184 = c182 / c183;
            const double c185 = c19 * c173 + c12 * c184;
            const double c186 = c23 * c185;
            const double c187 = std::pow(c21, 0.33333333333333333333);
            const double c188 = 1.9999999999999998 * rhob;
            const double c189 = c188 / c161;
            const double c190 = std::pow(c22, 0.33333333333333333333);
            const double c191 = -1.9999999999999998 * rhob;
            const double c192 = c191 / c161;
            const double c193 = 0.5 * ( 1.33333333333333333333 * c187 * c189 + 1.33333333333333333333 * c190 * c192) ;
            const double c194 = 0.0337738 * ( c186 + c20 * c193) ;
            const double c195 = 0.053425 * c172;
            const double c196 = 0.0621814 * ( 7.5957 * c176 + 0.8969 * c172 + 0.40955 * c177 + 0.49294 * c178) ;
            const double c197 =  - c196;
            const double c198 = std::pow(c28, 2);
            const double c199 = c197 / c198;
            const double c200 = c29 + 1.;
            const double c201 = c199 / c200;
            const double c202 = 0.0621814 * ( c30 * c195 + c27 * c201) ;
            const double c203 = std::pow(c5, 3);
            const double c204 = 4. * c203 * c162;
            const double c205 = 0.05137 * c172;
            const double c206 = 0.0310907 * ( 14.1189 * c176 + 1.549425 * c172 + 0.84155 * c177 + 0.62517 * c178) ;
            const double c207 =  - c206;
            const double c208 = std::pow(c34, 2);
            const double c209 = c207 / c208;
            const double c210 = c35 + 1.;
            const double c211 = c209 / c210;
            const double c212 = c202 - 0.0310907 * ( c36 * c205 + c33 * c211) ;
            const double c213 = c23 * c212;
            const double c214 = c213 + c37 * c193;
            const double c215 = ( c24 * c167 + c8 * c194)  / c26 - c202 + ( c38 * c204 + c32 * c214)  / c25;
            const double c216 = std::pow(c40, 2);
            const double c217 = std::pow(c21, -0.33333333333333333333);
            const double c218 = std::pow(c22, -0.33333333333333333333);
            const double c219 = 0.5 * 0.66666666666666666666 * c217 * c189 + 0.5 * 0.66666666666666666666 * c218 * c192;
            const double c220 = 3. * c216 * c219;
            const double c221 = std::pow(c63, -2);
            const double c222 = std::pow(c49, -3);
            const double c223 = 3. * c44;
            const double c224 = ( 0.33333333333333333333 * std::pow(c45, -0.66666666666666666666) * c223)  / Pi;
            const double c225 = 2. * c46;
            const double c226 = c224 / c225;
            const double c227 = 2. * c226;
            const double c228 = c40 * c227;
            const double c229 = c47 * c219 + c228;
            const double c230 = c1 * c229 + c48;
            const double c231 = -2. * c222 * c230;
            const double c232 = c43 * c231;
            const double c233 = std::pow(c53, -0.66666666666666666666);
            const double c234 = 4. * Pi;
            const double c235 = -3. * c234;
            const double c236 = std::pow(c52, 2);
            const double c237 = c235 / c236;
            const double c238 = 0.33333333333333333333 * c233 * c237;
            const double c239 = 0.06672455060314922 * 0.1 * c238;
            const double c240 = c51 * c239;
            const double c241 = 0.25 * ( c55 * c232 + c240) ;
            const double c242 = 0.1778 * c238;
            const double c243 = c60 * c242;
            const double c244 = std::exp(c59);
            const double c245 = 0.031090690869654895034 * c220;
            const double c246 = c245 * c39;
            const double c247 = std::pow(c58, 2);
            const double c248 =  - ( c215 / c58 - c246 / c247) ;
            const double c249 = c244 * c248;
            const double c250 = 0.031090690869654895034 * c249;
            const double c251 = c243 + c57 * c250;
            const double c252 = c251 * c56;
            const double c253 = std::pow(c61, 2);
            const double c254 = c241 / c61 - c252 / c253;
            const double c255 = 0.031090690869654895034 * ( c254 + 2. * c62 * c254) ;
            const double c256 =  - c221 * c255;
            const double c257 = c56 * c254 + c65 * c241;
            const double c258 = c66 * c256 + c64 * c257;
            const double c259 = c242 * c67;
            const double c260 = std::pow(c57, 2);
            const double c261 = c259 / c260;
            const double c262 = c258 / c57 - c261;
            const double c263 = c68 + 1.;
            const double c264 = c262 / c263;
            const double c265 = c215 + 0.031090690869654895034 * ( c69 * c220 + c41 * c264) ;
            const double c266 = 8. * c71;
            const double c267 =  - c266 * c43;
            const double c268 = std::pow(c72, 2);
            const double c269 = c267 / c268;
            const double c270 = 2. * c73 * c269;
            const double c271 =  - c270;
            const double c272 = c70 * c271;
            const double c273 = horner(c6, 0.9269, 1.245, 6.462);
            const double c274 = c273 * c166;
            const double c275 = std::pow(c84, -5);
            const double c276 = 2. * rhoa;
            const double c277 =  - 2. * gammaab * rhob + gammabb * c276;
            const double c278 = -4.66666666666666666666 * std::pow(c1, -5.66666666666666666666);
            const double c279 = c80 * c278;
            const double c280 = c81 * c277 + c279;
            const double c281 = std::pow(c2, -2.33333333333333333333);
            const double c282 = std::pow(c3, -2.33333333333333333333);
            const double c283 = -1.33333333333333333333 * c281 * c162 + -1.33333333333333333333 * c282 * c164;
            const double c284 = 0.052242345970467199135 * ( c83 * c280 + c82 * c283) ;
            const double c285 = -4. * c275 * c284;
            const double c286 = (rhoa >= eps ? (rhob >= eps ? c85 * c274 + c76 * c285 : 0.) : 0.);
            const double c287 = c86 * c270;
            const double c288 = c74 * c286 + c287;
            const double c289 = std::pow(c113, -2);
            const double c290 = std::pow(c90, -3);
            const double c291 = ( 0.33333333333333333333 * std::pow(c88, -0.66666666666666666666) * c223)  / Pi;
            const double c292 = 2. * c89;
            const double c293 = c291 / c292;
            const double c294 = 1.58740105196819947475 * ( rhoa * c293 + c89) ;
            const double c295 = -2. * c290 * c294;
            const double c296 = gammaaa * c295;
            const double c297 = std::pow(c95, -0.66666666666666666666);
            const double c298 = std::pow(c94, 2);
            const double c299 = c235 / c298;
            const double c300 = 0.33333333333333333333 * c297 * c299;
            const double c301 = 0.06672455060314922 * 0.1 * c300;
            const double c302 = 0.25 * ( c97 * c296 + c92 * c301) ;
            const double c303 = 0.1778 * c300;
            const double c304 = std::exp(c109);
            const double c305 = std::pow(c100, -0.66666666666666666666);
            const double c306 = std::pow(c93, 2);
            const double c307 = c169 / c306;
            const double c308 = 0.33333333333333333333 * c305 * c307;
            const double c309 = 0.05137 * c308;
            const double c310 = 0.25 * c308;
            const double c311 = 2. * c104;
            const double c312 = c310 / c311;
            const double c313 = 0.0310907 * ( 14.1189 * c312 + 1.549425 * c308 + 0.84155 * ( c104 * c308 + c101 * c312)  + 0.62517 * 2. * c103 * c310) ;
            const double c314 =  - c313;
            const double c315 = std::pow(c105, 2);
            const double c316 = c314 / c315;
            const double c317 = c106 + 1.;
            const double c318 = c316 / c317;
            const double c319 = 0.0310907 * ( c107 * c309 + c102 * c318) ;
            const double c320 = 64.32793688582964224219 * c319;
            const double c321 = c304 * c320;
            const double c322 = 0.031090690869654895034 * c321;
            const double c323 = c110 * c303 + c99 * c322;
            const double c324 = c323 * c98;
            const double c325 = std::pow(c111, 2);
            const double c326 = c302 / c111 - c324 / c325;
            const double c327 = 0.031090690869654895034 * ( c326 + 2. * c112 * c326) ;
            const double c328 =  - c289 * c327;
            const double c329 = c98 * c326 + c115 * c302;
            const double c330 = c116 * c328 + c114 * c329;
            const double c331 = c303 * c117;
            const double c332 = std::pow(c99, 2);
            const double c333 = c330 / c99 - c331 / c332;
            const double c334 = c118 + 1.;
            const double c335 = (c119 >= 0 ? 0.015545345434827447517 * c333 / c334 - c319 - c265 : 0.);
            const double c336 = (c152 >= 0 ?  - c265 : 0.);
            const double c337 = (rhoa >= eps ? c120 + rhoa * c335 : 0.) + (rhob >= eps ? rhob * c336 : 0.);
            const double c338 = c154 * c288 + c87 * c337;
            const double c339 = c155 / c161;
            const double c340 = c75 * c265 + c272 - ( c338 / c1 - c339) ;
            const double c341 = c156 + c1 * c340;
            const double c342 = 3. * c74 * c269;
            const double c343 = c156 * c342;
            const double c344 = 2.8 * ( c158 * c340 + c343) ;
            const double c345 = -2. * rhoa;
            const double c346 = c345 / c161;
            const double c347 = c276 / c161;
            const double c348 = c3 * c346 + c2 * c347;
            const double c349 = 2. * c5 * c346;
            const double c350 = c7 * c348 + c4 * c349;
            const double c351 = -1.9999999999999998 * rhoa;
            const double c352 = c351 / c161;
            const double c353 = 1.9999999999999998 * rhoa;
            const double c354 = c353 / c161;
            const double c355 = 0.5 * ( 1.33333333333333333333 * c187 * c352 + 1.33333333333333333333 * c190 * c354) ;
            const double c356 = 0.0337738 * ( c186 + c20 * c355) ;
            const double c357 = 4. * c203 * c346;
            const double c358 = c213 + c37 * c355;
            const double c359 = ( c24 * c350 + c8 * c356)  / c26 - c202 + ( c38 * c357 + c32 * c358)  / c25;
            const double c360 = 0.5 * 0.66666666666666666666 * c217 * c352 + 0.5 * 0.66666666666666666666 * c218 * c354;
            const double c361 = 3. * c216 * c360;
            const double c362 = c47 * c360 + c228;
            const double c363 = c1 * c362 + c48;
            const double c364 = -2. * c222 * c363;
            const double c365 = c43 * c364;
            const double c366 = 0.25 * ( c55 * c365 + c240) ;
            const double c367 = 0.031090690869654895034 * c361;
            const double c368 = c367 * c39;
            const double c369 =  - ( c359 / c58 - c368 / c247) ;
            const double c370 = c244 * c369;
            const double c371 = 0.031090690869654895034 * c370;
            const double c372 = c243 + c57 * c371;
            const double c373 = c372 * c56;
            const double c374 = c366 / c61 - c373 / c253;
            const double c375 = 0.031090690869654895034 * ( c374 + 2. * c62 * c374) ;
            const double c376 =  - c221 * c375;
            const double c377 = c56 * c374 + c65 * c366;
            const double c378 = c66 * c376 + c64 * c377;
            const double c379 = c378 / c57 - c261;
            const double c380 = c379 / c263;
            const double c381 = c359 + 0.031090690869654895034 * ( c69 * c361 + c41 * c380) ;
            const double c382 = c273 * c349;
            const double c383 = gammaaa * c160 - 2. * gammaab * rhoa;
            const double c384 = c81 * c383 + c279;
            const double c385 = -1.33333333333333333333 * c281 * c346 + -1.33333333333333333333 * c282 * c347;
            const double c386 = 0.052242345970467199135 * ( c83 * c384 + c82 * c385) ;
            const double c387 = -4. * c275 * c386;
            const double c388 = (rhoa >= eps ? (rhob >= eps ? c85 * c382 + c76 * c387 : 0.) : 0.);
            const double c389 = c74 * c388 + c287;
            const double c390 = (c119 >= 0 ?  - c381 : 0.);
            const double c391 = std::pow(c146, -2);
            const double c392 = std::pow(c123, -3);
            const double c393 = ( 0.33333333333333333333 * std::pow(c121, -0.66666666666666666666) * c223)  / Pi;
            const double c394 = 2. * c122;
            const double c395 = c393 / c394;
            const double c396 = 1.58740105196819947475 * ( rhob * c395 + c122) ;
            const double c397 = -2. * c392 * c396;
            const double c398 = gammabb * c397;
            const double c399 = std::pow(c128, -0.66666666666666666666);
            const double c400 = std::pow(c127, 2);
            const double c401 = c235 / c400;
            const double c402 = 0.33333333333333333333 * c399 * c401;
            const double c403 = 0.06672455060314922 * 0.1 * c402;
            const double c404 = 0.25 * ( c130 * c398 + c125 * c403) ;
            const double c405 = 0.1778 * c402;
            const double c406 = std::exp(c142);
            const double c407 = std::pow(c133, -0.66666666666666666666);
            const double c408 = std::pow(c126, 2);
            const double c409 = c169 / c408;
            const double c410 = 0.33333333333333333333 * c407 * c409;
            const double c411 = 0.05137 * c410;
            const double c412 = 0.25 * c410;
            const double c413 = 2. * c137;
            const double c414 = c412 / c413;
            const double c415 = 0.0310907 * ( 14.1189 * c414 + 1.549425 * c410 + 0.84155 * ( c137 * c410 + c134 * c414)  + 0.62517 * 2. * c136 * c412) ;
            const double c416 =  - c415;
            const double c417 = std::pow(c138, 2);
            const double c418 = c416 / c417;
            const double c419 = c139 + 1.;
            const double c420 = c418 / c419;
            const double c421 = 0.0310907 * ( c140 * c411 + c135 * c420) ;
            const double c422 = 64.32793688582964224219 * c421;
            const double c423 = c406 * c422;
            const double c424 = 0.031090690869654895034 * c423;
            const double c425 = c143 * c405 + c132 * c424;
            const double c426 = c425 * c131;
            const double c427 = std::pow(c144, 2);
            const double c428 = c404 / c144 - c426 / c427;
            const double c429 = 0.031090690869654895034 * ( c428 + 2. * c145 * c428) ;
            const double c430 =  - c391 * c429;
            const double c431 = c131 * c428 + c148 * c404;
            const double c432 = c149 * c430 + c147 * c431;
            const double c433 = c405 * c150;
            const double c434 = std::pow(c132, 2);
            const double c435 = c432 / c132 - c433 / c434;
            const double c436 = c151 + 1.;
            const double c437 = (c152 >= 0 ? 0.015545345434827447517 * c435 / c436 - c421 - c381 : 0.);
            const double c438 = (rhoa >= eps ? rhoa * c390 : 0.) + (rhob >= eps ? c153 + rhob * c437 : 0.);
            const double c439 = c154 * c389 + c87 * c438;
            const double c440 = c75 * c381 + c272 - ( c439 / c1 - c339) ;
            const double c441 = c156 + c1 * c440;
            const double c442 = 2.8 * ( c158 * c440 + c343) ;
            const double c443 = 0.25 * c55 * c50;
            const double c444 = c443 / c61;
            const double c445 = 0.031090690869654895034 * ( c444 + 2. * c62 * c444) ;
            const double c446 =  - c221 * c445;
            const double c447 = c56 * c444 + c65 * c443;
            const double c448 = c66 * c446 + c64 * c447;
            const double c449 = c448 / c57;
            const double c450 = c449 / c263;
            const double c451 = 0.031090690869654895034 * c41 * c450;
            const double c452 = 1. / c72;
            const double c453 = 2. * c73 * c452;
            const double c454 =  - c453;
            const double c455 = c75 * c451 + c70 * c454;
            const double c456 = c81 * c77;
            const double c457 = 0.052242345970467199135 * c83 * c456;
            const double c458 = -4. * c275 * c457;
            const double c459 = (rhoa >= eps ? (rhob >= eps ? c76 * c458 : 0.) : 0.);
            const double c460 = c86 * c453;
            const double c461 = c74 * c459 + c460;
            const double c462 = 0.25 * c97 * c91;
            const double c463 = c462 / c111;
            const double c464 = 0.031090690869654895034 * ( c463 + 2. * c112 * c463) ;
            const double c465 =  - c289 * c464;
            const double c466 = c98 * c463 + c115 * c462;
            const double c467 = c116 * c465 + c114 * c466;
            const double c468 = c467 / c99;
            const double c469 = (c119 >= 0 ? 0.015545345434827447517 * c468 / c334 - c451 : 0.);
            const double c470 =  - c451;
            const double c471 = (c152 >= 0 ? c470 : 0.);
            const double c472 = (rhoa >= eps ? rhoa * c469 : 0.) + (rhob >= eps ? rhob * c471 : 0.);
            const double c473 = c154 * c461 + c87 * c472;
            const double c474 = c455 - c473 / c1;
            const double c475 = c1 * c474;
            const double c476 = 3. * c74 * c452;
            const double c477 = c156 * c476;
            const double c478 = 2.8 * ( c158 * c474 + c477) ;
            const double c479 = 2. * c50;
            const double c480 = 0.25 * c55 * c479;
            const double c481 = c480 / c61;
            const double c482 = 0.031090690869654895034 * ( c481 + 2. * c62 * c481) ;
            const double c483 =  - c221 * c482;
            const double c484 = c56 * c481 + c65 * c480;
            const double c485 = c66 * c483 + c64 * c484;
            const double c486 = c485 / c57;
            const double c487 = c486 / c263;
            const double c488 = 0.031090690869654895034 * c41 * c487;
            const double c489 = 2. / c72;
            const double c490 = 2. * c73 * c489;
            const double c491 =  - c490;
            const double c492 =  - 2. * c78;
            const double c493 = c81 * c492;
            const double c494 = 0.052242345970467199135 * c83 * c493;
            const double c495 = -4. * c275 * c494;
            const double c496 = (rhoa >= eps ? (rhob >= eps ? c76 * c495 : 0.) : 0.);
            const double c497 = c74 * c496 + c86 * c490;
            const double c498 =  - c488;
            const double c499 = (c119 >= 0 ? c498 : 0.);
            const double c500 = (c152 >= 0 ? c498 : 0.);
            const double c501 = (rhoa >= eps ? rhoa * c499 : 0.) + (rhob >= eps ? rhob * c500 : 0.);
            const double c502 = c154 * c497 + c87 * c501;
            const double c503 = c75 * c488 + c70 * c491 - c502 / c1;
            const double c504 = c1 * c503;
            const double c505 = 3. * c74 * c489;
            const double c506 = 2.8 * ( c158 * c503 + c156 * c505) ;
            const double c507 = c81 * c79;
            const double c508 = 0.052242345970467199135 * c83 * c507;
            const double c509 = -4. * c275 * c508;
            const double c510 = (rhoa >= eps ? (rhob >= eps ? c76 * c509 : 0.) : 0.);
            const double c511 = c74 * c510 + c460;
            const double c512 = (c119 >= 0 ? c470 : 0.);
            const double c513 = 0.25 * c130 * c124;
            const double c514 = c513 / c144;
            const double c515 = 0.031090690869654895034 * ( c514 + 2. * c145 * c514) ;
            const double c516 =  - c391 * c515;
            const double c517 = c131 * c514 + c148 * c513;
            const double c518 = c149 * c516 + c147 * c517;
            const double c519 = c518 / c132;
            const double c520 = (c152 >= 0 ? 0.015545345434827447517 * c519 / c436 - c451 : 0.);
            const double c521 = (rhoa >= eps ? rhoa * c512 : 0.) + (rhob >= eps ? rhob * c520 : 0.);
            const double c522 = c154 * c511 + c87 * c521;
            const double c523 = c455 - c522 / c1;
            const double c524 = c1 * c523;
            const double c525 = 2.8 * ( c158 * c523 + c477) ;
            const double c526 = 8. * c1;
            const double c527 =  - c526 * c43;
            const double c528 = c527 / c268;
            const double c529 = 2. * c73 * c528;
            const double c530 =  - c529;
            const double c531 = c86 * c529;
            const double c532 = c154 * c531;
            const double c533 = c70 * c530 - c532 / c1;
            const double c534 = c1 * c533;
            const double c535 = 3. * c74 * c528;
            const double c536 = 2.8 * ( c158 * c533 + c156 * c535) ;
            const double c537 = c159 * c534 + c157 * c536;
            if (rhoa >= eps)
                result.de_dra = c159 * c341 + c157 * c344;
            if (rhob >= eps)
                result.de_drb = c159 * c441 + c157 * c442;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c159 * c475 + c157 * c478;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c159 * c504 + c157 * c506;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c159 * c524 + c157 * c525;
            if (tau_a)
                result.de_dta = c537;
            if (tau_b)
                result.de_dtb = c537;


            if (n < 2)
                return result;

            // Second derivatives

            const double c538 = c265 * c271;
            const double c539 = 2. * c1;
            const double c540 = c539 * c160;
            const double c541 = std::pow(c161, 2);
            const double c542 = (  - c540)  / c541;
            const double c543 = c539 * c163;
            const double c544 = (  - c543)  / c541;
            const double c545 = 2. * ( std::pow(c162, 2) + c5 * c542) ;
            const double c546 = 0.33333333333333333333 * ( c171 * -0.66666666666666666666 * std::pow(c10, -1.66666666666666666666) * c171 + c168 * (  - 2. * c9 * Pi * c169)  / std::pow(c170, 2)) ;
            const double c547 = 0.25 * c546;
            const double c548 = c547 / c175 - ( 2. * c176 * c174)  / std::pow(c175, 2);
            const double c549 = c172 * c176 + c14 * c546 + c176 * c172 + c11 * c548;
            const double c550 = 2. * ( std::pow(c174, 2) + c13 * c547) ;
            const double c551 = c23 * ( c173 * c184 + c19 * 0.0278125 * c546 + c184 * c173 + c12 * ( ( (  - 0.0337738 * ( 10.357 * c548 + 0.905775 * c546 + 0.220065 * c549 + 0.49671 * c550) )  / c181 - ( 2. * c17 * c179 * c180)  / std::pow(c181, 2))  / c183 - std::pow(c182, 2) / std::pow(c183, 2)) ) ;
            const double c552 = c193 * c185;
            const double c553 = std::pow(c21, -0.66666666666666666666);
            const double c554 = c539 * c188;
            const double c555 = (  - c554)  / c541;
            const double c556 = std::pow(c22, -0.66666666666666666666);
            const double c557 = c539 * c191;
            const double c558 = (  - c557)  / c541;
            const double c559 = 0.5 * ( 1.33333333333333333333 * ( c189 * 0.33333333333333333333 * c553 * c189 + c187 * c555)  + 1.33333333333333333333 * ( c192 * 0.33333333333333333333 * c556 * c192 + c190 * c558) ) ;
            const double c560 = 0.0621814 * ( c195 * c201 + c30 * 0.053425 * c546 + c201 * c195 + c27 * ( ( (  - 0.0621814 * ( 7.5957 * c548 + 0.8969 * c546 + 0.40955 * c549 + 0.49294 * c550) )  / c198 - ( 2. * c28 * c196 * c197)  / std::pow(c198, 2))  / c200 - std::pow(c199, 2) / std::pow(c200, 2)) ) ;
            const double c561 = c23 * ( c560 - 0.0310907 * ( c205 * c211 + c36 * 0.05137 * c546 + c211 * c205 + c33 * ( ( (  - 0.0310907 * ( 14.1189 * c548 + 1.549425 * c546 + 0.84155 * c549 + 0.62517 * c550) )  / c208 - ( 2. * c34 * c206 * c207)  / std::pow(c208, 2))  / c210 - std::pow(c209, 2) / std::pow(c210, 2)) ) ) ;
            const double c562 = c193 * c212;
            const double c563 = ( c167 * c194 + c24 * ( c165 * c166 + c7 * ( c162 * c164 + c3 * c542 + c164 * c162 + c2 * c544)  + c166 * c165 + c4 * c545)  + c194 * c167 + c8 * 0.0337738 * ( c185 * c193 + c551 + c552 + c20 * c559) )  / c26 - c560 + ( c204 * c214 + c38 * 4. * ( c162 * 3. * c6 * c162 + c203 * c542)  + c214 * c204 + c32 * ( c212 * c193 + c561 + c562 + c37 * c559) )  / c25;
            const double c564 = std::pow(c21, -1.33333333333333333333);
            const double c565 = std::pow(c22, -1.33333333333333333333);
            const double c566 = 0.5 * 0.66666666666666666666 * ( c189 * -0.33333333333333333333 * c564 * c189 + c217 * c555)  + 0.5 * 0.66666666666666666666 * ( c192 * -0.33333333333333333333 * c565 * c192 + c218 * c558) ;
            const double c567 = 3. * ( c219 * 2. * c40 * c219 + c216 * c566) ;
            const double c568 = std::pow(c63, -3);
            const double c569 = c232 * c239;
            const double c570 = std::pow(c49, -4);
            const double c571 = c219 * c227;
            const double c572 = c40 * 2. * ( ( 0.33333333333333333333 * c223 * -0.66666666666666666666 * std::pow(c45, -1.66666666666666666666) * c223)  / Pi / c225 - ( 2. * c226 * c224)  / std::pow(c225, 2)) ;
            const double c573 = 0.33333333333333333333 * ( c237 * -0.66666666666666666666 * std::pow(c53, -1.66666666666666666666) * c237 + c233 * (  - 2. * c52 * c234 * c235)  / std::pow(c236, 2)) ;
            const double c574 = c51 * 0.06672455060314922 * 0.1 * c573;
            const double c575 = 0.25 * ( c569 + c55 * c43 * -2. * ( c230 * -3. * c570 * c230 + c222 * ( c229 + c1 * ( c571 + c47 * c566 + c227 * c219 + c572)  + c229) )  + c239 * c232 + c574) ;
            const double c576 = c251 * c241;
            const double c577 = 0.1778 * c573;
            const double c578 = c60 * c577;
            const double c579 = c250 * c242;
            const double c580 = c245 * c215;
            const double c581 = std::pow(c247, 2);
            const double c582 = std::pow(c253, 2);
            const double c583 = c575 / c61 - c576 / c253 - ( ( c56 * ( c242 * c250 + c578 + c579 + c57 * 0.031090690869654895034 * ( c248 * c249 + c244 * (  - ( c563 / c58 - c580 / c247 - ( ( c39 * 0.031090690869654895034 * c567 + c580)  / c247 - ( 2. * c58 * c245 * c246)  / c581) ) ) ) )  + c576)  / c253 - ( 2. * c61 * c251 * c252)  / c582) ;
            const double c584 = c242 * c258;
            const double c585 = c584 / c260;
            const double c586 = c67 * c577;
            const double c587 = ( 2. * c57 * c242 * c259)  / std::pow(c260, 2);
            const double c588 = std::pow(c263, 2);
            const double c589 = c563 + 0.031090690869654895034 * ( c220 * c264 + c69 * c567 + c264 * c220 + c41 * ( ( ( c256 * c257 + c66 * (  - ( c255 * -2. * c568 * c255 + c221 * 0.031090690869654895034 * ( c583 + 2. * ( std::pow(c254, 2) + c62 * c583) ) ) )  + c257 * c256 + c64 * ( c254 * c241 + c56 * c583 + c241 * c254 + c65 * c575) )  / c57 - c585 - ( ( c586 + c584)  / c260 - c587) )  / c263 - std::pow(c262, 2) / c588) ) ;
            const double c590 = std::pow(c268, 2);
            const double c591 = (  - 2. * c72 * c266 * c267)  / c590;
            const double c592 = 2. * ( std::pow(c269, 2) + c73 * c591) ;
            const double c593 = c70 * (  - c592) ;
            const double c594 = c286 * c270;
            const double c595 = horner(c6, 1.245, 12.924);
            const double c596 = std::pow(c84, -6);
            const double c597 = c277 * c278;
            const double c598 = c80 * -4.66666666666666666666 * -5.66666666666666666666 * std::pow(c1, -6.66666666666666666666);
            const double c599 = std::pow(c2, -3.33333333333333333333);
            const double c600 = std::pow(c3, -3.33333333333333333333);
            const double c601 = c86 * c592;
            const double c602 = std::pow(c113, -3);
            const double c603 = 0.33333333333333333333 * ( c299 * -0.66666666666666666666 * std::pow(c95, -1.66666666666666666666) * c299 + c297 * (  - 2. * c94 * c234 * c235)  / std::pow(c298, 2)) ;
            const double c604 = 0.25 * ( c296 * c301 + c97 * gammaaa * -2. * ( c294 * -3. * std::pow(c90, -4) * c294 + c290 * 1.58740105196819947475 * ( c293 + rhoa * ( ( 0.33333333333333333333 * c223 * -0.66666666666666666666 * std::pow(c88, -1.66666666666666666666) * c223)  / Pi / c292 - ( 2. * c293 * c291)  / std::pow(c292, 2))  + c293) )  + c301 * c296 + c92 * 0.06672455060314922 * 0.1 * c603) ;
            const double c605 = c323 * c302;
            const double c606 = 0.1778 * c603;
            const double c607 = 0.33333333333333333333 * ( c307 * -0.66666666666666666666 * std::pow(c100, -1.66666666666666666666) * c307 + c305 * (  - 2. * c93 * Pi * c169)  / std::pow(c306, 2)) ;
            const double c608 = 0.25 * c607;
            const double c609 = c608 / c311 - ( 2. * c312 * c310)  / std::pow(c311, 2);
            const double c610 = 0.0310907 * ( c309 * c318 + c107 * 0.05137 * c607 + c318 * c309 + c102 * ( ( (  - 0.0310907 * ( 14.1189 * c609 + 1.549425 * c607 + 0.84155 * ( c308 * c312 + c104 * c607 + c312 * c308 + c101 * c609)  + 0.62517 * 2. * ( std::pow(c310, 2) + c103 * c608) ) )  / c315 - ( 2. * c105 * c313 * c314)  / std::pow(c315, 2))  / c317 - std::pow(c316, 2) / std::pow(c317, 2)) ) ;
            const double c611 = c604 / c111 - c605 / c325 - ( ( c98 * ( c303 * c322 + c110 * c606 + c322 * c303 + c99 * 0.031090690869654895034 * ( c320 * c321 + c304 * 64.32793688582964224219 * c610) )  + c605)  / c325 - ( 2. * c111 * c323 * c324)  / std::pow(c325, 2)) ;
            const double c612 = c303 * c330;
            const double c613 = std::pow(c334, 2);
            const double c614 = c338 / c161;
            const double c615 = ( c539 * c155)  / c541;
            const double c616 = c538 + c75 * c589 + c271 * c265 + c593 - ( ( c288 * c337 + c154 * ( c594 + c74 * (rhoa >= eps ? (rhob >= eps ? c274 * c285 + c85 * ( c166 * c595 * c166 + c273 * c545)  + c285 * c274 + c76 * -4. * ( c284 * -5. * c596 * c284 + c275 * 0.052242345970467199135 * ( c280 * c283 + c83 * ( c597 + c81 * 2. * gammabb + c278 * c277 + c598)  + c283 * c280 + c82 * ( -1.33333333333333333333 * ( c162 * -2.33333333333333333333 * c599 * c162 + c281 * c542)  + -1.33333333333333333333 * ( c164 * -2.33333333333333333333 * c600 * c164 + c282 * c544) ) ) )  : 0.) : 0.) + c270 * c286 + c601)  + c337 * c288 + c87 * ( (rhoa >= eps ? c335 + c335 + rhoa * (c119 >= 0 ? 0.015545345434827447517 * ( ( ( c328 * c329 + c116 * (  - ( c327 * -2. * c602 * c327 + c289 * 0.031090690869654895034 * ( c611 + 2. * ( std::pow(c326, 2) + c112 * c611) ) ) )  + c329 * c328 + c114 * ( c326 * c302 + c98 * c611 + c302 * c326 + c115 * c604) )  / c99 - c612 / c332 - ( ( c117 * c606 + c612)  / c332 - ( 2. * c99 * c303 * c331)  / std::pow(c332, 2)) )  / c334 - std::pow(c333, 2) / c613)  - c610 - c589 : 0.) : 0.) + (rhob >= eps ? rhob * (c152 >= 0 ?  - c589 : 0.) : 0.)) )  / c1 - c614 - ( c614 - c615) ) ;
            const double c617 = c340 * c342;
            const double c618 = c156 * 3. * ( c269 * c270 + c74 * c591) ;
            const double c619 = 2. / c161;
            const double c620 = c619 - c540 / c541;
            const double c621 =  - ( c619 + c543 / c541) ;
            const double c622 = 2. * ( c162 * c346 + c5 * c620) ;
            const double c623 = c185 * c355 + c551;
            const double c624 = 0.33333333333333333333 * c553 * c352;
            const double c625 = 1.9999999999999998 / c161;
            const double c626 = c625 - c554 / c541;
            const double c627 = 0.33333333333333333333 * c556 * c354;
            const double c628 =  - ( c625 + c557 / c541) ;
            const double c629 = 0.5 * ( 1.33333333333333333333 * ( c189 * c624 + c187 * c626)  + 1.33333333333333333333 * ( c192 * c627 + c190 * c628) ) ;
            const double c630 = 3. * c6 * c346;
            const double c631 = c212 * c355 + c561;
            const double c632 = ( c167 * c356 + c24 * ( c165 * c349 + c7 * ( c162 * c347 + c3 * c620 + c164 * c346 + c2 * c621)  + c166 * c348 + c4 * c622)  + c194 * c350 + c8 * 0.0337738 * ( c623 + c552 + c20 * c629) )  / c26 - c560 + ( c204 * c358 + c38 * 4. * ( c162 * c630 + c203 * c620)  + c214 * c357 + c32 * ( c631 + c562 + c37 * c629) )  / c25;
            const double c633 = 2. * c40 * c360;
            const double c634 = -0.33333333333333333333 * c564 * c352;
            const double c635 = -0.33333333333333333333 * c565 * c354;
            const double c636 = 0.5 * 0.66666666666666666666 * ( c189 * c634 + c217 * c626)  + 0.5 * 0.66666666666666666666 * ( c192 * c635 + c218 * c628) ;
            const double c637 = 3. * ( c219 * c633 + c216 * c636) ;
            const double c638 = -2. * c568 * c375;
            const double c639 = -3. * c570 * c363;
            const double c640 = c227 * c360 + c572;
            const double c641 = c239 * c365 + c574;
            const double c642 = 0.25 * ( c569 + c55 * c43 * -2. * ( c230 * c639 + c222 * ( c229 + c1 * ( c571 + c47 * c636 + c640)  + c362) )  + c641) ;
            const double c643 = c242 * c371 + c578;
            const double c644 = 2. * c58 * c367;
            const double c645 = 2. * c61 * c372;
            const double c646 = c642 / c61 - ( c372 * c241)  / c253 - ( ( c56 * ( c643 + c579 + c57 * 0.031090690869654895034 * ( c248 * c370 + c244 * (  - ( c632 / c58 - ( c367 * c215)  / c247 - ( ( c39 * 0.031090690869654895034 * c637 + c245 * c359)  / c247 - ( c644 * c246)  / c581) ) ) ) )  + c251 * c366)  / c253 - ( c645 * c252)  / c582) ;
            const double c647 = c242 * c378;
            const double c648 = ( c586 + c647)  / c260 - c587;
            const double c649 = c632 + 0.031090690869654895034 * ( c220 * c380 + c69 * c637 + c264 * c361 + c41 * ( ( ( c256 * c377 + c66 * (  - ( c255 * c638 + c221 * 0.031090690869654895034 * ( c646 + 2. * ( c254 * c374 + c62 * c646) ) ) )  + c257 * c376 + c64 * ( c254 * c366 + c56 * c646 + c241 * c374 + c65 * c642) )  / c57 - c585 - c648)  / c263 - ( c379 * c262)  / c588) ) ;
            const double c650 = c271 * c381 + c593;
            const double c651 = c595 * c349;
            const double c652 = -5. * c596 * c386;
            const double c653 = c278 * c383 + c598;
            const double c654 = -2.33333333333333333333 * c599 * c346;
            const double c655 = -2.33333333333333333333 * c600 * c347;
            const double c656 = c270 * c388 + c601;
            const double c657 =  - c649;
            const double c658 = c439 / c161;
            const double c659 = c658 - c615;
            const double c660 = c538 + c75 * c649 + c650 - ( ( c288 * c438 + c154 * ( c594 + c74 * (rhoa >= eps ? (rhob >= eps ? c274 * c387 + c85 * ( c166 * c651 + c273 * c622)  + c285 * c382 + c76 * -4. * ( c284 * c652 + c275 * 0.052242345970467199135 * ( c280 * c385 + c83 * ( c597 + c81 * (  - c42)  + c653)  + c283 * c384 + c82 * ( -1.33333333333333333333 * ( c162 * c654 + c281 * c620)  + -1.33333333333333333333 * ( c164 * c655 + c282 * c621) ) ) )  : 0.) : 0.) + c656)  + c337 * c389 + c87 * ( (rhoa >= eps ? c390 + rhoa * (c119 >= 0 ? c657 : 0.) : 0.) + (rhob >= eps ? c336 + rhob * (c152 >= 0 ? c657 : 0.) : 0.)) )  / c1 - c614 - c659) ;
            const double c661 = c342 * c440 + c618;
            const double c662 = -2. * c568 * c445;
            const double c663 = c239 * c50;
            const double c664 = 0.25 * ( c55 * c231 + c663) ;
            const double c665 = c664 / c61 - ( c251 * c443)  / c253;
            const double c666 = ( c242 * c448)  / c260;
            const double c667 = 0.031090690869654895034 * ( c220 * c450 + c41 * ( ( ( c256 * c447 + c66 * (  - ( c255 * c662 + c221 * 0.031090690869654895034 * ( c665 + 2. * ( c254 * c444 + c62 * c665) ) ) )  + c257 * c446 + c64 * ( c254 * c443 + c56 * c665 + c241 * c444 + c65 * c664) )  / c57 - c666)  / c263 - ( c449 * c262)  / c588) ) ;
            const double c668 = (  - c266)  / c268;
            const double c669 = 2. * ( c269 * c452 + c73 * c668) ;
            const double c670 = c271 * c451 + c70 * (  - c669) ;
            const double c671 = c265 * c454 + c75 * c667 + c670;
            const double c672 = c286 * c453;
            const double c673 = -5. * c596 * c457;
            const double c674 = c278 * c77;
            const double c675 = c86 * c669;
            const double c676 = c270 * c459 + c675;
            const double c677 = -2. * c602 * c464;
            const double c678 = 0.25 * ( c97 * c295 + c301 * c91) ;
            const double c679 = c678 / c111 - ( c323 * c462)  / c325;
            const double c680 =  - c667;
            const double c681 = (rhob >= eps ? rhob * (c152 >= 0 ? c680 : 0.) : 0.);
            const double c682 = c473 / c161;
            const double c683 = c671 - ( ( c288 * c472 + c154 * ( c672 + c74 * (rhoa >= eps ? (rhob >= eps ? c274 * c458 + c76 * -4. * ( c284 * c673 + c275 * 0.052242345970467199135 * ( c83 * c674 + c283 * c456) )  : 0.) : 0.) + c676)  + c337 * c461 + c87 * ( (rhoa >= eps ? c469 + rhoa * (c119 >= 0 ? 0.015545345434827447517 * ( ( ( c328 * c466 + c116 * (  - ( c327 * c677 + c289 * 0.031090690869654895034 * ( c679 + 2. * ( c326 * c463 + c112 * c679) ) ) )  + c329 * c465 + c114 * ( c326 * c462 + c98 * c679 + c302 * c463 + c115 * c678) )  / c99 - ( c303 * c467)  / c332)  / c334 - ( c468 * c333)  / c613)  - c667 : 0.) : 0.) + c681) )  / c1 - c682) ;
            const double c684 = c340 * c476;
            const double c685 = c156 * 3. * ( c269 * c453 + c74 * c668) ;
            const double c686 = c342 * c474 + c685;
            const double c687 = -2. * c568 * c482;
            const double c688 = c239 * c479;
            const double c689 = 0.25 * ( c55 * 2. * c231 + c688) ;
            const double c690 = c689 / c61 - ( c251 * c480)  / c253;
            const double c691 = ( c242 * c485)  / c260;
            const double c692 = 0.031090690869654895034 * ( c220 * c487 + c41 * ( ( ( c256 * c484 + c66 * (  - ( c255 * c687 + c221 * 0.031090690869654895034 * ( c690 + 2. * ( c254 * c481 + c62 * c690) ) ) )  + c257 * c483 + c64 * ( c254 * c480 + c56 * c690 + c241 * c481 + c65 * c689) )  / c57 - c691)  / c263 - ( c486 * c262)  / c588) ) ;
            const double c693 = (  - 2. * c266)  / c268;
            const double c694 = 2. * ( c269 * c489 + c73 * c693) ;
            const double c695 = c271 * c488 + c70 * (  - c694) ;
            const double c696 = -5. * c596 * c494;
            const double c697 = c278 * c492;
            const double c698 = c270 * c496 + c86 * c694;
            const double c699 =  - c692;
            const double c700 = c502 / c161;
            const double c701 = c265 * c491 + c75 * c692 + c695 - ( ( c288 * c501 + c154 * ( c286 * c490 + c74 * (rhoa >= eps ? (rhob >= eps ? c274 * c495 + c76 * -4. * ( c284 * c696 + c275 * 0.052242345970467199135 * ( c83 * ( c81 * (  - c160)  + c697)  + c283 * c493) )  : 0.) : 0.) + c698)  + c337 * c497 + c87 * ( (rhoa >= eps ? c499 + rhoa * (c119 >= 0 ? c699 : 0.) : 0.) + (rhob >= eps ? rhob * (c152 >= 0 ? c699 : 0.) : 0.)) )  / c1 - c700) ;
            const double c702 = c342 * c503 + c156 * 3. * ( c269 * c490 + c74 * c693) ;
            const double c703 = -5. * c596 * c508;
            const double c704 = c278 * c79;
            const double c705 = c270 * c510 + c675;
            const double c706 = c522 / c161;
            const double c707 = c671 - ( ( c288 * c521 + c154 * ( c672 + c74 * (rhoa >= eps ? (rhob >= eps ? c274 * c509 + c76 * -4. * ( c284 * c703 + c275 * 0.052242345970467199135 * ( c83 * ( c81 * c276 + c704)  + c283 * c507) )  : 0.) : 0.) + c705)  + c337 * c511 + c87 * ( (rhoa >= eps ? c512 + rhoa * (c119 >= 0 ? c680 : 0.) : 0.) + c681) )  / c1 - c706) ;
            const double c708 = c342 * c523 + c685;
            const double c709 = 2. * c72 * c526;
            const double c710 = (  - 8. * c43)  / c268 - ( c709 * c267)  / c590;
            const double c711 = 2. * ( c269 * c528 + c73 * c710) ;
            const double c712 = c70 * (  - c711) ;
            const double c713 = c86 * c711;
            const double c714 = c532 / c161;
            const double c715 = c265 * c530 + c712 - ( ( c154 * ( c286 * c529 + c713)  + c337 * c531)  / c1 - c714) ;
            const double c716 = c342 * c533 + c156 * 3. * ( c269 * c529 + c74 * c710) ;
            const double c717 = c341 * c536 + c159 * ( c533 + c1 * c715)  + c344 * c534 + c157 * 2.8 * ( c340 * c535 + c158 * c715 + c716) ;
            const double c718 = (  - c539 * c345)  / c541;
            const double c719 = (  - c539 * c276)  / c541;
            const double c720 = 2. * ( std::pow(c346, 2) + c5 * c718) ;
            const double c721 = (  - c539 * c351)  / c541;
            const double c722 = (  - c539 * c353)  / c541;
            const double c723 = 0.5 * ( 1.33333333333333333333 * ( c352 * c624 + c187 * c721)  + 1.33333333333333333333 * ( c354 * c627 + c190 * c722) ) ;
            const double c724 = ( c350 * c356 + c24 * ( c348 * c349 + c7 * ( c346 * c347 + c3 * c718 + c347 * c346 + c2 * c719)  + c349 * c348 + c4 * c720)  + c356 * c350 + c8 * 0.0337738 * ( c623 + c355 * c185 + c20 * c723) )  / c26 - c560 + ( c357 * c358 + c38 * 4. * ( c346 * c630 + c203 * c718)  + c358 * c357 + c32 * ( c631 + c355 * c212 + c37 * c723) )  / c25;
            const double c725 = 0.5 * 0.66666666666666666666 * ( c352 * c634 + c217 * c721)  + 0.5 * 0.66666666666666666666 * ( c354 * c635 + c218 * c722) ;
            const double c726 = 3. * ( c360 * c633 + c216 * c725) ;
            const double c727 = 0.25 * ( c365 * c239 + c55 * c43 * -2. * ( c363 * c639 + c222 * ( c362 + c1 * ( c360 * c227 + c47 * c725 + c640)  + c362) )  + c641) ;
            const double c728 = c372 * c366;
            const double c729 = c367 * c359;
            const double c730 = c727 / c61 - c728 / c253 - ( ( c56 * ( c643 + c371 * c242 + c57 * 0.031090690869654895034 * ( c369 * c370 + c244 * (  - ( c724 / c58 - c729 / c247 - ( ( c39 * 0.031090690869654895034 * c726 + c729)  / c247 - ( c644 * c368)  / c581) ) ) ) )  + c728)  / c253 - ( c645 * c373)  / c582) ;
            const double c731 = c724 + 0.031090690869654895034 * ( c361 * c380 + c69 * c726 + c380 * c361 + c41 * ( ( ( c376 * c377 + c66 * (  - ( c375 * c638 + c221 * 0.031090690869654895034 * ( c730 + 2. * ( std::pow(c374, 2) + c62 * c730) ) ) )  + c377 * c376 + c64 * ( c374 * c366 + c56 * c730 + c366 * c374 + c65 * c727) )  / c57 - c647 / c260 - c648)  / c263 - std::pow(c379, 2) / c588) ) ;
            const double c732 = std::pow(c146, -3);
            const double c733 = 0.33333333333333333333 * ( c401 * -0.66666666666666666666 * std::pow(c128, -1.66666666666666666666) * c401 + c399 * (  - 2. * c127 * c234 * c235)  / std::pow(c400, 2)) ;
            const double c734 = 0.25 * ( c398 * c403 + c130 * gammabb * -2. * ( c396 * -3. * std::pow(c123, -4) * c396 + c392 * 1.58740105196819947475 * ( c395 + rhob * ( ( 0.33333333333333333333 * c223 * -0.66666666666666666666 * std::pow(c121, -1.66666666666666666666) * c223)  / Pi / c394 - ( 2. * c395 * c393)  / std::pow(c394, 2))  + c395) )  + c403 * c398 + c125 * 0.06672455060314922 * 0.1 * c733) ;
            const double c735 = c425 * c404;
            const double c736 = 0.1778 * c733;
            const double c737 = 0.33333333333333333333 * ( c409 * -0.66666666666666666666 * std::pow(c133, -1.66666666666666666666) * c409 + c407 * (  - 2. * c126 * Pi * c169)  / std::pow(c408, 2)) ;
            const double c738 = 0.25 * c737;
            const double c739 = c738 / c413 - ( 2. * c414 * c412)  / std::pow(c413, 2);
            const double c740 = 0.0310907 * ( c411 * c420 + c140 * 0.05137 * c737 + c420 * c411 + c135 * ( ( (  - 0.0310907 * ( 14.1189 * c739 + 1.549425 * c737 + 0.84155 * ( c410 * c414 + c137 * c737 + c414 * c410 + c134 * c739)  + 0.62517 * 2. * ( std::pow(c412, 2) + c136 * c738) ) )  / c417 - ( 2. * c138 * c415 * c416)  / std::pow(c417, 2))  / c419 - std::pow(c418, 2) / std::pow(c419, 2)) ) ;
            const double c741 = c734 / c144 - c735 / c427 - ( ( c131 * ( c405 * c424 + c143 * c736 + c424 * c405 + c132 * 0.031090690869654895034 * ( c422 * c423 + c406 * 64.32793688582964224219 * c740) )  + c735)  / c427 - ( 2. * c144 * c425 * c426)  / std::pow(c427, 2)) ;
            const double c742 = c405 * c432;
            const double c743 = std::pow(c436, 2);
            const double c744 = c381 * c271 + c75 * c731 + c650 - ( ( c389 * c438 + c154 * ( c388 * c270 + c74 * (rhoa >= eps ? (rhob >= eps ? c382 * c387 + c85 * ( c349 * c651 + c273 * c720)  + c387 * c382 + c76 * -4. * ( c386 * c652 + c275 * 0.052242345970467199135 * ( c384 * c385 + c83 * ( c383 * c278 + c81 * 2. * gammaaa + c653)  + c385 * c384 + c82 * ( -1.33333333333333333333 * ( c346 * c654 + c281 * c718)  + -1.33333333333333333333 * ( c347 * c655 + c282 * c719) ) ) )  : 0.) : 0.) + c656)  + c438 * c389 + c87 * ( (rhoa >= eps ? rhoa * (c119 >= 0 ?  - c731 : 0.) : 0.) + (rhob >= eps ? c437 + c437 + rhob * (c152 >= 0 ? 0.015545345434827447517 * ( ( ( c430 * c431 + c149 * (  - ( c429 * -2. * c732 * c429 + c391 * 0.031090690869654895034 * ( c741 + 2. * ( std::pow(c428, 2) + c145 * c741) ) ) )  + c431 * c430 + c147 * ( c428 * c404 + c131 * c741 + c404 * c428 + c148 * c734) )  / c132 - c742 / c434 - ( ( c150 * c736 + c742)  / c434 - ( 2. * c132 * c405 * c433)  / std::pow(c434, 2)) )  / c436 - std::pow(c435, 2) / c743)  - c740 - c731 : 0.) : 0.)) )  / c1 - c658 - c659) ;
            const double c745 = 0.25 * ( c55 * c364 + c663) ;
            const double c746 = c745 / c61 - ( c372 * c443)  / c253;
            const double c747 = 0.031090690869654895034 * ( c361 * c450 + c41 * ( ( ( c376 * c447 + c66 * (  - ( c375 * c662 + c221 * 0.031090690869654895034 * ( c746 + 2. * ( c374 * c444 + c62 * c746) ) ) )  + c377 * c446 + c64 * ( c374 * c443 + c56 * c746 + c366 * c444 + c65 * c745) )  / c57 - c666)  / c263 - ( c449 * c379)  / c588) ) ;
            const double c748 = c381 * c454 + c75 * c747 + c670;
            const double c749 = c388 * c453;
            const double c750 =  - c747;
            const double c751 = (rhoa >= eps ? rhoa * (c119 >= 0 ? c750 : 0.) : 0.);
            const double c752 = c748 - ( ( c389 * c472 + c154 * ( c749 + c74 * (rhoa >= eps ? (rhob >= eps ? c382 * c458 + c76 * -4. * ( c386 * c673 + c275 * 0.052242345970467199135 * ( c83 * ( c81 * c160 + c674)  + c385 * c456) )  : 0.) : 0.) + c676)  + c438 * c461 + c87 * ( c751 + (rhob >= eps ? c471 + rhob * (c152 >= 0 ? c750 : 0.) : 0.)) )  / c1 - c682) ;
            const double c753 = c440 * c476;
            const double c754 = 0.25 * ( c55 * 2. * c364 + c688) ;
            const double c755 = c754 / c61 - ( c372 * c480)  / c253;
            const double c756 = 0.031090690869654895034 * ( c361 * c487 + c41 * ( ( ( c376 * c484 + c66 * (  - ( c375 * c687 + c221 * 0.031090690869654895034 * ( c755 + 2. * ( c374 * c481 + c62 * c755) ) ) )  + c377 * c483 + c64 * ( c374 * c480 + c56 * c755 + c366 * c481 + c65 * c754) )  / c57 - c691)  / c263 - ( c486 * c379)  / c588) ) ;
            const double c757 =  - c756;
            const double c758 = c381 * c491 + c75 * c756 + c695 - ( ( c389 * c501 + c154 * ( c388 * c490 + c74 * (rhoa >= eps ? (rhob >= eps ? c382 * c495 + c76 * -4. * ( c386 * c696 + c275 * 0.052242345970467199135 * ( c83 * ( c81 * (  - c276)  + c697)  + c385 * c493) )  : 0.) : 0.) + c698)  + c438 * c497 + c87 * ( (rhoa >= eps ? rhoa * (c119 >= 0 ? c757 : 0.) : 0.) + (rhob >= eps ? c500 + rhob * (c152 >= 0 ? c757 : 0.) : 0.)) )  / c1 - c700) ;
            const double c759 = -2. * c732 * c515;
            const double c760 = 0.25 * ( c130 * c397 + c403 * c124) ;
            const double c761 = c760 / c144 - ( c425 * c513)  / c427;
            const double c762 = c748 - ( ( c389 * c521 + c154 * ( c749 + c74 * (rhoa >= eps ? (rhob >= eps ? c382 * c509 + c76 * -4. * ( c386 * c703 + c275 * 0.052242345970467199135 * ( c83 * c704 + c385 * c507) )  : 0.) : 0.) + c705)  + c438 * c511 + c87 * ( c751 + (rhob >= eps ? c520 + rhob * (c152 >= 0 ? 0.015545345434827447517 * ( ( ( c430 * c517 + c149 * (  - ( c429 * c759 + c391 * 0.031090690869654895034 * ( c761 + 2. * ( c428 * c514 + c145 * c761) ) ) )  + c431 * c516 + c147 * ( c428 * c513 + c131 * c761 + c404 * c514 + c148 * c760) )  / c132 - ( c405 * c518)  / c434)  / c436 - ( c519 * c435)  / c743)  - c747 : 0.) : 0.)) )  / c1 - c706) ;
            const double c763 = c381 * c530 + c712 - ( ( c154 * ( c388 * c529 + c713)  + c438 * c531)  / c1 - c714) ;
            const double c764 = c441 * c536 + c159 * ( c533 + c1 * c763)  + c442 * c534 + c157 * 2.8 * ( c440 * c535 + c158 * c763 + c716) ;
            const double c765 = 0.031090690869654895034 * c41 * ( ( c446 * c447 + c66 * (  - ( c445 * c662 + c221 * 0.031090690869654895034 * 2. * std::pow(c444, 2)) )  + c447 * c446 + c64 * ( c444 * c443 + c443 * c444) )  / c57 / c263 - std::pow(c449, 2) / c588) ;
            const double c766 = 2. * std::pow(c452, 2);
            const double c767 = c451 * c454 + c75 * c765 + c454 * c451 + c70 * (  - c766) ;
            const double c768 = c459 * c453;
            const double c769 = c86 * c766;
            const double c770 =  - c765;
            const double c771 = (rhob >= eps ? rhob * (c152 >= 0 ? c770 : 0.) : 0.);
            const double c772 = c767 - ( c461 * c472 + c154 * ( c768 + c74 * (rhoa >= eps ? (rhob >= eps ? c76 * -4. * c457 * c673 : 0.) : 0.) + c453 * c459 + c769)  + c472 * c461 + c87 * ( (rhoa >= eps ? rhoa * (c119 >= 0 ? 0.015545345434827447517 * ( ( c465 * c466 + c116 * (  - ( c464 * c677 + c289 * 0.031090690869654895034 * 2. * std::pow(c463, 2)) )  + c466 * c465 + c114 * ( c463 * c462 + c462 * c463) )  / c99 / c334 - std::pow(c468, 2) / c613)  - c765 : 0.) : 0.) + c771) )  / c1;
            const double c773 = c474 * c476;
            const double c774 = c156 * 3. * c452 * c453;
            const double c775 = 0.031090690869654895034 * c41 * ( ( c446 * c484 + c66 * (  - ( c445 * c687 + c221 * 0.031090690869654895034 * 2. * c444 * c481) )  + c447 * c483 + c64 * ( c444 * c480 + c443 * c481) )  / c57 / c263 - ( c486 * c449)  / c588) ;
            const double c776 = 2. * c452 * c489;
            const double c777 =  - c775;
            const double c778 = c451 * c491 + c75 * c775 + c454 * c488 + c70 * (  - c776)  - ( c461 * c501 + c154 * ( c459 * c490 + c74 * (rhoa >= eps ? (rhob >= eps ? c76 * -4. * c457 * c696 : 0.) : 0.) + c453 * c496 + c86 * c776)  + c472 * c497 + c87 * ( (rhoa >= eps ? rhoa * (c119 >= 0 ? c777 : 0.) : 0.) + (rhob >= eps ? rhob * (c152 >= 0 ? c777 : 0.) : 0.)) )  / c1;
            const double c779 = c453 * c510 + c769;
            const double c780 = (rhoa >= eps ? rhoa * (c119 >= 0 ? c770 : 0.) : 0.);
            const double c781 = c767 - ( c461 * c521 + c154 * ( c768 + c74 * (rhoa >= eps ? (rhob >= eps ? c76 * -4. * c457 * c703 : 0.) : 0.) + c779)  + c472 * c511 + c87 * ( c780 + c771) )  / c1;
            const double c782 = c476 * c523 + c774;
            const double c783 = (  - c526)  / c268;
            const double c784 = 2. * ( c452 * c528 + c73 * c783) ;
            const double c785 = c451 * c530 + c70 * (  - c784) ;
            const double c786 = c86 * c784;
            const double c787 = c785 - ( c154 * ( c459 * c529 + c786)  + c472 * c531)  / c1;
            const double c788 = c476 * c533 + c156 * 3. * ( c452 * c529 + c74 * c783) ;
            const double c789 = c475 * c536 + c159 * c1 * c787 + c478 * c534 + c157 * 2.8 * ( c474 * c535 + c158 * c787 + c788) ;
            const double c790 = 0.031090690869654895034 * c41 * ( ( c483 * c484 + c66 * (  - ( c482 * c687 + c221 * 0.031090690869654895034 * 2. * std::pow(c481, 2)) )  + c484 * c483 + c64 * ( c481 * c480 + c480 * c481) )  / c57 / c263 - std::pow(c486, 2) / c588) ;
            const double c791 = 2. * std::pow(c489, 2);
            const double c792 =  - c790;
            const double c793 = c488 * c491 + c75 * c790 + c491 * c488 + c70 * (  - c791)  - ( c497 * c501 + c154 * ( c496 * c490 + c74 * (rhoa >= eps ? (rhob >= eps ? c76 * -4. * c494 * c696 : 0.) : 0.) + c490 * c496 + c86 * c791)  + c501 * c497 + c87 * ( (rhoa >= eps ? rhoa * (c119 >= 0 ? c792 : 0.) : 0.) + (rhob >= eps ? rhob * (c152 >= 0 ? c792 : 0.) : 0.)) )  / c1;
            const double c794 = 0.031090690869654895034 * c41 * ( ( c483 * c447 + c66 * (  - ( c482 * c662 + c221 * 0.031090690869654895034 * 2. * c481 * c444) )  + c484 * c446 + c64 * ( c481 * c443 + c480 * c444) )  / c57 / c263 - ( c449 * c486)  / c588) ;
            const double c795 = 2. * c489 * c452;
            const double c796 =  - c794;
            const double c797 = c488 * c454 + c75 * c794 + c491 * c451 + c70 * (  - c795)  - ( c497 * c521 + c154 * ( c496 * c453 + c74 * (rhoa >= eps ? (rhob >= eps ? c76 * -4. * c494 * c703 : 0.) : 0.) + c490 * c510 + c86 * c795)  + c501 * c511 + c87 * ( (rhoa >= eps ? rhoa * (c119 >= 0 ? c796 : 0.) : 0.) + (rhob >= eps ? rhob * (c152 >= 0 ? c796 : 0.) : 0.)) )  / c1;
            const double c798 = ( -2. * c526)  / c268;
            const double c799 = 2. * ( c489 * c528 + c73 * c798) ;
            const double c800 = c488 * c530 + c70 * (  - c799)  - ( c154 * ( c496 * c529 + c86 * c799)  + c501 * c531)  / c1;
            const double c801 = c504 * c536 + c159 * c1 * c800 + c506 * c534 + c157 * 2.8 * ( c503 * c535 + c158 * c800 + c505 * c533 + c156 * 3. * ( c489 * c529 + c74 * c798) ) ;
            const double c802 = c767 - ( c511 * c521 + c154 * ( c510 * c453 + c74 * (rhoa >= eps ? (rhob >= eps ? c76 * -4. * c508 * c703 : 0.) : 0.) + c779)  + c521 * c511 + c87 * ( c780 + (rhob >= eps ? rhob * (c152 >= 0 ? 0.015545345434827447517 * ( ( c516 * c517 + c149 * (  - ( c515 * c759 + c391 * 0.031090690869654895034 * 2. * std::pow(c514, 2)) )  + c517 * c516 + c147 * ( c514 * c513 + c513 * c514) )  / c132 / c436 - std::pow(c519, 2) / c743)  - c765 : 0.) : 0.)) )  / c1;
            const double c803 = c785 - ( c154 * ( c510 * c529 + c786)  + c521 * c531)  / c1;
            const double c804 = c524 * c536 + c159 * c1 * c803 + c525 * c534 + c157 * 2.8 * ( c523 * c535 + c158 * c803 + c788) ;
            const double c805 = (  - c709 * c527)  / c590;
            const double c806 = 2. * ( std::pow(c528, 2) + c73 * c805) ;
            const double c807 = c70 * (  - c806)  - ( c154 * c86 * c806)  / c1;
            const double c808 = c534 * c536 + c159 * c1 * c807 + c536 * c534 + c157 * 2.8 * ( c533 * c535 + c158 * c807 + c535 * c533 + c156 * 3. * ( c528 * c529 + c74 * c805) ) ;
            if (rhoa >= eps)
                result.d2e_drara = c341 * c344 + c159 * ( c340 + c340 + c1 * c616)  + c344 * c341 + c157 * 2.8 * ( c617 + c158 * c616 + c342 * c340 + c618) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c341 * c442 + c159 * ( c440 + c340 + c1 * c660)  + c344 * c441 + c157 * 2.8 * ( c617 + c158 * c660 + c661) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c341 * c478 + c159 * ( c474 + c1 * c683)  + c344 * c475 + c157 * 2.8 * ( c684 + c158 * c683 + c686) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c341 * c506 + c159 * ( c503 + c1 * c701)  + c344 * c504 + c157 * 2.8 * ( c340 * c505 + c158 * c701 + c702) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c341 * c525 + c159 * ( c523 + c1 * c707)  + c344 * c524 + c157 * 2.8 * ( c684 + c158 * c707 + c708) ;
            if (rhoa >= eps && tau_a)
                result.d2e_drata = c717;
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = c717;
            if (rhob >= eps)
                result.d2e_drbrb = c441 * c442 + c159 * ( c440 + c440 + c1 * c744)  + c442 * c441 + c157 * 2.8 * ( c440 * c342 + c158 * c744 + c661) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c441 * c478 + c159 * ( c474 + c1 * c752)  + c442 * c475 + c157 * 2.8 * ( c753 + c158 * c752 + c686) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c441 * c506 + c159 * ( c503 + c1 * c758)  + c442 * c504 + c157 * 2.8 * ( c440 * c505 + c158 * c758 + c702) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c441 * c525 + c159 * ( c523 + c1 * c762)  + c442 * c524 + c157 * 2.8 * ( c753 + c158 * c762 + c708) ;
            if (rhob >= eps && tau_a)
                result.d2e_drbta = c764;
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = c764;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c475 * c478 + c159 * c1 * c772 + c478 * c475 + c157 * 2.8 * ( c773 + c158 * c772 + c476 * c474 + c774) ;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c475 * c506 + c159 * c1 * c778 + c478 * c504 + c157 * 2.8 * ( c474 * c505 + c158 * c778 + c476 * c503 + c156 * 3. * c452 * c490) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c475 * c525 + c159 * c1 * c781 + c478 * c524 + c157 * 2.8 * ( c773 + c158 * c781 + c782) ;
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = c789;
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = c789;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c504 * c506 + c159 * c1 * c793 + c506 * c504 + c157 * 2.8 * ( c503 * c505 + c158 * c793 + c505 * c503 + c156 * 3. * c489 * c490) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c504 * c525 + c159 * c1 * c797 + c506 * c524 + c157 * 2.8 * ( c503 * c476 + c158 * c797 + c505 * c523 + c156 * 3. * c489 * c453) ;
            if (std::abs(gammaab) >= eps_gamma && tau_a)
                result.d2e_dgabta = c801;
            if (std::abs(gammaab) >= eps_gamma && tau_b)
                result.d2e_dgabtb = c801;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c524 * c525 + c159 * c1 * c802 + c525 * c524 + c157 * 2.8 * ( c523 * c476 + c158 * c802 + c782) ;
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = c804;
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = c804;
            if (tau_a)
                result.d2e_dtata = c808;
            if (tau_a && tau_b)
                result.d2e_dtatb = c808;
            if (tau_b)
                result.d2e_dtbtb = c808;


            return result;
        }
    }
}

