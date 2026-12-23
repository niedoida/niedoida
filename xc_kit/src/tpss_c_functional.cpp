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
            const double c7 = c6 + 1;
            const double c8 = c4 * c7;
            const double c9 = Pi * c1;
            const double c10 = 48. / c9;
            const double c11 = 1. / 3.;
            const double c12 = std::pow(c10, c11);
            const double c13 = ( 0.11125 * c12)  / 4. + 1;
            const double c14 = c12 / 4.;
            const double c15 = std::sqrt(c14);
            const double c16 = 3. / 2.;
            const double c17 = std::pow(c14, c16);
            const double c18 = std::pow(c14, 2);
            const double c19 = 0.0337738 * ( 10.357 * c15 + ( 3.6231 * c12)  / 4. + 0.88026 * c17 + 0.49671 * c18) ;
            const double c20 = 1. / c19;
            const double c21 = std::log1p(c20);
            const double c22 = c13 * c21;
            const double c23 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c24 = 4. / 3.;
            const double c25 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c26 = std::pow(c23, c24) + std::pow(c25, c24) - 2.;
            const double c27 = 0.0337738 * c22 * c26;
            const double c28 = std::pow(2., c11) - 1.;
            const double c29 = 3.4198418683227306 * c28;
            const double c30 = ( 0.21370 * c12)  / 4. + 1;
            const double c31 = 0.0621814 * ( 7.5957 * c15 + ( 3.5876 * c12)  / 4. + 1.6382 * c17 + 0.49294 * c18) ;
            const double c32 = 1. / c31;
            const double c33 = std::log1p(c32);
            const double c34 = 0.0621814 * c30 * c33;
            const double c35 = std::pow(c5, 4);
            const double c36 = ( 0.20548 * c12)  / 4. + 1;
            const double c37 = 0.0310907 * ( 14.1189 * c15 + ( 6.1977 * c12)  / 4. + 3.3662 * c17 + 0.62517 * c18) ;
            const double c38 = 1. / c37;
            const double c39 = std::log1p(c38);
            const double c40 = c34 - 0.0310907 * c36 * c39;
            const double c41 = c40 * c26;
            const double c42 = 2. * c28;
            const double c43 = ( c8 * c27)  / c29 - c34 + ( c35 * c41)  / c42;
            const double c44 = 2. / 3.;
            const double c45 = std::pow(c23, c44) + std::pow(c25, c44);
            const double c46 = c45 / 2.;
            const double c47 = std::pow(c46, 3);
            const double c48 = std::pow(Pi, 2);
            const double c49 = 3. * c48 * c1;
            const double c50 = std::sqrt(std::pow(c49, c11) / Pi);
            const double c51 = 2. * c50 * c45;
            const double c52 = ( c1 * c51)  / 2.;
            const double c53 = std::pow(c52, -2);
            const double c54 = 2 * gammaab;
            const double c55 = gammaaa + c54 + gammabb;
            const double c56 = 0.06672455060314922 * c53 * c55;
            const double c57 = 0.3109069086965489e-1 * c47;
            const double c58 =  - c43 / c57;
            const double c59 = 0.1243627634786195 * std::expm1(c58);
            const double c60 = c56 / c59;
            const double c61 = 0.3109069086965489e-1 * ( c60 + std::pow(c60, 2) + 1) ;
            const double c62 = std::pow(c61, -1);
            const double c63 = c60 + 1;
            const double c64 = c63 * c56;
            const double c65 = ( c62 * c64)  / 4.;
            const double c66 = std::log1p(c65);
            const double c67 = c43 + 0.3109069086965489e-1 * c47 * c66;
            const double c68 = taua + taub;
            const double c69 = 8 * c1 * c68;
            const double c70 = c55 / c69;
            const double c71 = std::pow(c70, 2);
            const double c72 = 1 - c71;
            const double c73 = horner(c6, 0.53, 0.87, 0.50, 2.26);
            const double c74 = -4. / 3.;
            const double c75 = std::pow(c2, c74) + std::pow(c3, c74);
            const double c76 = std::pow(rhob, 2);
            const double c77 = rhoa * rhob;
            const double c78 = std::pow(rhoa, 2);
            const double c79 = c76 * gammaaa - 2 * c77 * gammaab + c78 * gammabb;
            const double c80 = -14. / 3.;
            const double c81 = std::pow(c1, c80);
            const double c82 = 0.1044846919409343 * c79 * c81;
            const double c83 = ( c75 * c82)  / 2. + 1;
            const double c84 = std::pow(c83, -4);
            const double c85 = (rhoa >= eps ? (rhob >= eps ? c73 * c84 : 4.16) : 4.16) + 1;
            const double c86 = c85 * c71;
            const double c87 = 3. * c48 * rhoa;
            const double c88 = std::sqrt(std::pow(c87, c11) / Pi);
            const double c89 = 1.5874010519681994 * c88 * rhoa;
            const double c90 = std::pow(c89, -2);
            const double c91 = 0.06672455060314922 * c90 * gammaaa;
            const double c92 = Pi * rhoa;
            const double c93 = 48. / c92;
            const double c94 = std::pow(c93, c11);
            const double c95 = ( 0.20548 * c94)  / 4. + 1;
            const double c96 = c94 / 4.;
            const double c97 = std::sqrt(c96);
            const double c98 = 0.0310907 * ( 14.1189 * c97 + ( 6.1977 * c94)  / 4. + 3.3662 * std::pow(c96, c16) + 0.62517 * std::pow(c96, 2)) ;
            const double c99 = 1. / c98;
            const double c100 = std::log1p(c99);
            const double c101 = 0.0310907 * c95 * c100;
            const double c102 = c101 / 0.1554534543482744e-1;
            const double c103 = 0.1243627634786195 * std::expm1(c102);
            const double c104 = c91 / c103;
            const double c105 = 0.3109069086965489e-1 * ( c104 + std::pow(c104, 2) + 1) ;
            const double c106 = std::pow(c105, -1);
            const double c107 = c104 + 1;
            const double c108 = c107 * c91;
            const double c109 = ( c106 * c108)  / 4.;
            const double c110 = 0.1554534543482744e-1 * std::log1p(c109) - c101 - c67;
            const double c111 = (c110 >= 0 ? c110 : 0.);
            const double c112 = 3. * c48 * rhob;
            const double c113 = std::sqrt(std::pow(c112, c11) / Pi);
            const double c114 = 1.5874010519681994 * c113 * rhob;
            const double c115 = std::pow(c114, -2);
            const double c116 = 0.06672455060314922 * c115 * gammabb;
            const double c117 = Pi * rhob;
            const double c118 = 48. / c117;
            const double c119 = std::pow(c118, c11);
            const double c120 = ( 0.20548 * c119)  / 4. + 1;
            const double c121 = c119 / 4.;
            const double c122 = std::sqrt(c121);
            const double c123 = 0.0310907 * ( 14.1189 * c122 + ( 6.1977 * c119)  / 4. + 3.3662 * std::pow(c121, c16) + 0.62517 * std::pow(c121, 2)) ;
            const double c124 = 1. / c123;
            const double c125 = std::log1p(c124);
            const double c126 = 0.0310907 * c120 * c125;
            const double c127 = c126 / 0.1554534543482744e-1;
            const double c128 = 0.1243627634786195 * std::expm1(c127);
            const double c129 = c116 / c128;
            const double c130 = 0.3109069086965489e-1 * ( c129 + std::pow(c129, 2) + 1) ;
            const double c131 = std::pow(c130, -1);
            const double c132 = c129 + 1;
            const double c133 = c132 * c116;
            const double c134 = ( c131 * c133)  / 4.;
            const double c135 = 0.1554534543482744e-1 * std::log1p(c134) - c126 - c67;
            const double c136 = (c135 >= 0 ? c135 : 0.);
            const double c137 = (rhoa >= eps ? rhoa * c111 : 0.) + (rhob >= eps ? rhob * c136 : 0.);
            const double c138 = c86 * c137;
            const double c139 = c67 * c72 - c138 / c1;
            const double c140 = c1 * c139;
            const double c141 = std::pow(c70, 3);
            const double c142 = 2.8 * c139 * c141 + 1;
            result.e = c140 * c142;


            if (n < 1)
                return result;

            // First derivatives

            const double c143 = 2 * rhob;
            const double c144 = std::pow(c1, 2);
            const double c145 = c143 / c144;
            const double c146 = -2 * rhob;
            const double c147 = c146 / c144;
            const double c148 = c3 * c145 + c2 * c147;
            const double c149 = 2 * c5 * c145;
            const double c150 = c7 * c148 + c4 * c149;
            const double c151 = c11 - 1;
            const double c152 = c11 * std::pow(c10, c151);
            const double c153 = -48. * Pi;
            const double c154 = std::pow(c9, 2);
            const double c155 = c153 / c154;
            const double c156 = c152 * c155;
            const double c157 = ( 0.11125 * c156)  / 4.;
            const double c158 = c156 / 4.;
            const double c159 = 2 * c15;
            const double c160 = c158 / c159;
            const double c161 = c16 - 1;
            const double c162 = c16 * std::pow(c14, c161);
            const double c163 = c162 * c158;
            const double c164 = 2 * c14 * c158;
            const double c165 = 0.0337738 * ( 10.357 * c160 + ( 3.6231 * c156)  / 4. + 0.88026 * c163 + 0.49671 * c164) ;
            const double c166 =  - c165;
            const double c167 = std::pow(c19, 2);
            const double c168 = c166 / c167;
            const double c169 = c20 + 1;
            const double c170 = c168 / c169;
            const double c171 = c21 * c157 + c13 * c170;
            const double c172 = c26 * c171;
            const double c173 = c24 - 1;
            const double c174 = c24 * std::pow(c23, c173);
            const double c175 = 1.9999999999999998 * rhob;
            const double c176 = c175 / c144;
            const double c177 = c24 * std::pow(c25, c173);
            const double c178 = -1.9999999999999998 * rhob;
            const double c179 = c178 / c144;
            const double c180 = c174 * c176 + c177 * c179;
            const double c181 = 0.0337738 * ( c172 + c22 * c180) ;
            const double c182 = ( 0.2137 * c156)  / 4.;
            const double c183 = 0.0621814 * ( 7.5957 * c160 + ( 3.5876 * c156)  / 4. + 1.6382 * c163 + 0.49294 * c164) ;
            const double c184 =  - c183;
            const double c185 = std::pow(c31, 2);
            const double c186 = c184 / c185;
            const double c187 = c32 + 1;
            const double c188 = c186 / c187;
            const double c189 = 0.0621814 * ( c33 * c182 + c30 * c188) ;
            const double c190 = std::pow(c5, 3);
            const double c191 = 4 * c190 * c145;
            const double c192 = ( 0.20548 * c156)  / 4.;
            const double c193 = 0.0310907 * ( 0.141189e2 * c160 + ( 6.1977 * c156)  / 4. + 3.3662 * c163 + 0.62517 * c164) ;
            const double c194 =  - c193;
            const double c195 = std::pow(c37, 2);
            const double c196 = c194 / c195;
            const double c197 = c38 + 1;
            const double c198 = c196 / c197;
            const double c199 = c189 - 0.0310907 * ( c39 * c192 + c36 * c198) ;
            const double c200 = c26 * c199;
            const double c201 = c200 + c40 * c180;
            const double c202 = ( c27 * c150 + c8 * c181)  / c29 - c189 + ( c41 * c191 + c35 * c201)  / c42;
            const double c203 = std::pow(c46, 2);
            const double c204 = c44 - 1;
            const double c205 = c44 * std::pow(c23, c204);
            const double c206 = c44 * std::pow(c25, c204);
            const double c207 = c205 * c176 + c206 * c179;
            const double c208 = c207 / 2.;
            const double c209 = 3 * c203 * c208;
            const double c210 = std::pow(c61, -2);
            const double c211 = std::pow(c52, -3);
            const double c212 = 3. * c48;
            const double c213 = ( c11 * std::pow(c49, c151) * c212)  / Pi;
            const double c214 = 2 * c50;
            const double c215 = c213 / c214;
            const double c216 = c45 * c215;
            const double c217 = 2. * ( c216 + c50 * c207) ;
            const double c218 = ( c51 + c1 * c217)  / 2.;
            const double c219 = -2 * c211 * c218;
            const double c220 = 0.0667245506031492 * c55 * c219;
            const double c221 = std::exp(c58);
            const double c222 = 0.3109069086965489e-1 * c209;
            const double c223 = c222 * c43;
            const double c224 = std::pow(c57, 2);
            const double c225 =  - ( c202 / c57 - c223 / c224) ;
            const double c226 = c221 * c225;
            const double c227 = 0.1243627634786195 * c226;
            const double c228 = c227 * c56;
            const double c229 = std::pow(c59, 2);
            const double c230 = c220 / c59 - c228 / c229;
            const double c231 = 0.3109069086965489e-1 * ( c230 + 2 * c60 * c230) ;
            const double c232 =  - c210 * c231;
            const double c233 = c56 * c230 + c63 * c220;
            const double c234 = ( c64 * c232 + c62 * c233)  / 4.;
            const double c235 = c65 + 1;
            const double c236 = c234 / c235;
            const double c237 = c202 + 0.3109069086965489e-1 * ( c66 * c209 + c47 * c236) ;
            const double c238 = 8 * c68;
            const double c239 =  - c238 * c55;
            const double c240 = std::pow(c69, 2);
            const double c241 = c239 / c240;
            const double c242 = 2 * c70 * c241;
            const double c243 =  - c242;
            const double c244 = c67 * c243;
            const double c245 = horner(c6, 0.87, 1., 6.78);
            const double c246 = c245 * c149;
            const double c247 = std::pow(c83, -5);
            const double c248 = c74 - 1;
            const double c249 = c74 * std::pow(c2, c248);
            const double c250 = c74 * std::pow(c3, c248);
            const double c251 = c249 * c145 + c250 * c147;
            const double c252 = 2 * rhoa;
            const double c253 =  - 2 * gammaab * rhob + gammabb * c252;
            const double c254 = c80 - 1;
            const double c255 = c80 * std::pow(c1, c254);
            const double c256 = c79 * c255;
            const double c257 = 0.1044846919409343 * ( c81 * c253 + c256) ;
            const double c258 = ( c82 * c251 + c75 * c257)  / 2.;
            const double c259 = -4 * c247 * c258;
            const double c260 = (rhoa >= eps ? (rhob >= eps ? c84 * c246 + c73 * c259 : 0.) : 0.);
            const double c261 = c85 * c242;
            const double c262 = c71 * c260 + c261;
            const double c263 = std::pow(c105, -2);
            const double c264 = std::pow(c89, -3);
            const double c265 = ( c11 * std::pow(c87, c151) * c212)  / Pi;
            const double c266 = 2 * c88;
            const double c267 = c265 / c266;
            const double c268 = 1.5874010519681994 * ( rhoa * c267 + c88) ;
            const double c269 = -2 * c264 * c268;
            const double c270 = 0.0667245506031492 * gammaaa * c269;
            const double c271 = std::exp(c102);
            const double c272 = c11 * std::pow(c93, c151);
            const double c273 = std::pow(c92, 2);
            const double c274 = c153 / c273;
            const double c275 = c272 * c274;
            const double c276 = ( 0.20548 * c275)  / 4.;
            const double c277 = c275 / 4.;
            const double c278 = 2 * c97;
            const double c279 = c277 / c278;
            const double c280 = c16 * std::pow(c96, c161);
            const double c281 = 0.0310907 * ( 0.141189e2 * c279 + ( 6.1977 * c275)  / 4. + 3.3662 * c280 * c277 + 0.62517 * 2 * c96 * c277) ;
            const double c282 =  - c281;
            const double c283 = std::pow(c98, 2);
            const double c284 = c282 / c283;
            const double c285 = c99 + 1;
            const double c286 = c284 / c285;
            const double c287 = 0.0310907 * ( c100 * c276 + c95 * c286) ;
            const double c288 = c287 / 0.1554534543482744e-1;
            const double c289 = c271 * c288;
            const double c290 = 0.1243627634786195 * c289;
            const double c291 = c290 * c91;
            const double c292 = std::pow(c103, 2);
            const double c293 = c270 / c103 - c291 / c292;
            const double c294 = 0.3109069086965489e-1 * ( c293 + 2 * c104 * c293) ;
            const double c295 =  - c263 * c294;
            const double c296 = c91 * c293 + c107 * c270;
            const double c297 = ( c108 * c295 + c106 * c296)  / 4.;
            const double c298 = c109 + 1;
            const double c299 = (c110 >= 0 ? 0.1554534543482744e-1 * c297 / c298 - c287 - c237 : 0.);
            const double c300 = (c135 >= 0 ?  - c237 : 0.);
            const double c301 = (rhoa >= eps ? c111 + rhoa * c299 : 0.) + (rhob >= eps ? rhob * c300 : 0.);
            const double c302 = c137 * c262 + c86 * c301;
            const double c303 = c138 / c144;
            const double c304 = c72 * c237 + c244 - ( c302 / c1 - c303) ;
            const double c305 = c139 + c1 * c304;
            const double c306 = 3 * c71 * c241;
            const double c307 = c139 * c306;
            const double c308 = 2.8 * ( c141 * c304 + c307) ;
            const double c309 = -2 * rhoa;
            const double c310 = c309 / c144;
            const double c311 = c252 / c144;
            const double c312 = c3 * c310 + c2 * c311;
            const double c313 = 2 * c5 * c310;
            const double c314 = c7 * c312 + c4 * c313;
            const double c315 = -1.9999999999999998 * rhoa;
            const double c316 = c315 / c144;
            const double c317 = 1.9999999999999998 * rhoa;
            const double c318 = c317 / c144;
            const double c319 = c174 * c316 + c177 * c318;
            const double c320 = 0.0337738 * ( c172 + c22 * c319) ;
            const double c321 = 4 * c190 * c310;
            const double c322 = c200 + c40 * c319;
            const double c323 = ( c27 * c314 + c8 * c320)  / c29 - c189 + ( c41 * c321 + c35 * c322)  / c42;
            const double c324 = c205 * c316 + c206 * c318;
            const double c325 = c324 / 2.;
            const double c326 = 3 * c203 * c325;
            const double c327 = 2. * ( c216 + c50 * c324) ;
            const double c328 = ( c51 + c1 * c327)  / 2.;
            const double c329 = -2 * c211 * c328;
            const double c330 = 0.0667245506031492 * c55 * c329;
            const double c331 = 0.3109069086965489e-1 * c326;
            const double c332 = c331 * c43;
            const double c333 =  - ( c323 / c57 - c332 / c224) ;
            const double c334 = c221 * c333;
            const double c335 = 0.1243627634786195 * c334;
            const double c336 = c335 * c56;
            const double c337 = c330 / c59 - c336 / c229;
            const double c338 = 0.3109069086965489e-1 * ( c337 + 2 * c60 * c337) ;
            const double c339 =  - c210 * c338;
            const double c340 = c56 * c337 + c63 * c330;
            const double c341 = ( c64 * c339 + c62 * c340)  / 4.;
            const double c342 = c341 / c235;
            const double c343 = c323 + 0.3109069086965489e-1 * ( c66 * c326 + c47 * c342) ;
            const double c344 = c245 * c313;
            const double c345 = c249 * c310 + c250 * c311;
            const double c346 = gammaaa * c143 - 2 * gammaab * rhoa;
            const double c347 = 0.1044846919409343 * ( c81 * c346 + c256) ;
            const double c348 = ( c82 * c345 + c75 * c347)  / 2.;
            const double c349 = -4 * c247 * c348;
            const double c350 = (rhoa >= eps ? (rhob >= eps ? c84 * c344 + c73 * c349 : 0.) : 0.);
            const double c351 = c71 * c350 + c261;
            const double c352 = (c110 >= 0 ?  - c343 : 0.);
            const double c353 = std::pow(c130, -2);
            const double c354 = std::pow(c114, -3);
            const double c355 = ( c11 * std::pow(c112, c151) * c212)  / Pi;
            const double c356 = 2 * c113;
            const double c357 = c355 / c356;
            const double c358 = 1.5874010519681994 * ( rhob * c357 + c113) ;
            const double c359 = -2 * c354 * c358;
            const double c360 = 0.0667245506031492 * gammabb * c359;
            const double c361 = std::exp(c127);
            const double c362 = c11 * std::pow(c118, c151);
            const double c363 = std::pow(c117, 2);
            const double c364 = c153 / c363;
            const double c365 = c362 * c364;
            const double c366 = ( 0.20548 * c365)  / 4.;
            const double c367 = c365 / 4.;
            const double c368 = 2 * c122;
            const double c369 = c367 / c368;
            const double c370 = c16 * std::pow(c121, c161);
            const double c371 = 0.0310907 * ( 0.141189e2 * c369 + ( 6.1977 * c365)  / 4. + 3.3662 * c370 * c367 + 0.62517 * 2 * c121 * c367) ;
            const double c372 =  - c371;
            const double c373 = std::pow(c123, 2);
            const double c374 = c372 / c373;
            const double c375 = c124 + 1;
            const double c376 = c374 / c375;
            const double c377 = 0.0310907 * ( c125 * c366 + c120 * c376) ;
            const double c378 = c377 / 0.1554534543482744e-1;
            const double c379 = c361 * c378;
            const double c380 = 0.1243627634786195 * c379;
            const double c381 = c380 * c116;
            const double c382 = std::pow(c128, 2);
            const double c383 = c360 / c128 - c381 / c382;
            const double c384 = 0.3109069086965489e-1 * ( c383 + 2 * c129 * c383) ;
            const double c385 =  - c353 * c384;
            const double c386 = c116 * c383 + c132 * c360;
            const double c387 = ( c133 * c385 + c131 * c386)  / 4.;
            const double c388 = c134 + 1;
            const double c389 = (c135 >= 0 ? 0.1554534543482744e-1 * c387 / c388 - c377 - c343 : 0.);
            const double c390 = (rhoa >= eps ? rhoa * c352 : 0.) + (rhob >= eps ? c136 + rhob * c389 : 0.);
            const double c391 = c137 * c351 + c86 * c390;
            const double c392 = c72 * c343 + c244 - ( c391 / c1 - c303) ;
            const double c393 = c139 + c1 * c392;
            const double c394 = 2.8 * ( c141 * c392 + c307) ;
            const double c395 = 0.0667245506031492 * c53;
            const double c396 = c395 / c59;
            const double c397 = 0.3109069086965489e-1 * ( c396 + 2 * c60 * c396) ;
            const double c398 =  - c210 * c397;
            const double c399 = c56 * c396 + c63 * c395;
            const double c400 = ( c64 * c398 + c62 * c399)  / 4.;
            const double c401 = c400 / c235;
            const double c402 = 0.3109069086965489e-1 * c47 * c401;
            const double c403 = 1 / c69;
            const double c404 = 2 * c70 * c403;
            const double c405 =  - c404;
            const double c406 = c72 * c402 + c67 * c405;
            const double c407 = 0.1044846919409343 * c81 * c76;
            const double c408 = ( c75 * c407)  / 2.;
            const double c409 = -4 * c247 * c408;
            const double c410 = (rhoa >= eps ? (rhob >= eps ? c73 * c409 : 0.) : 0.);
            const double c411 = c85 * c404;
            const double c412 = c71 * c410 + c411;
            const double c413 = 0.0667245506031492 * c90;
            const double c414 = c413 / c103;
            const double c415 = 0.3109069086965489e-1 * ( c414 + 2 * c104 * c414) ;
            const double c416 =  - c263 * c415;
            const double c417 = c91 * c414 + c107 * c413;
            const double c418 = ( c108 * c416 + c106 * c417)  / 4.;
            const double c419 = (c110 >= 0 ? 0.1554534543482744e-1 * c418 / c298 - c402 : 0.);
            const double c420 =  - c402;
            const double c421 = (c135 >= 0 ? c420 : 0.);
            const double c422 = (rhoa >= eps ? rhoa * c419 : 0.) + (rhob >= eps ? rhob * c421 : 0.);
            const double c423 = c137 * c412 + c86 * c422;
            const double c424 = c406 - c423 / c1;
            const double c425 = c1 * c424;
            const double c426 = 3 * c71 * c403;
            const double c427 = c139 * c426;
            const double c428 = 2.8 * ( c141 * c424 + c427) ;
            const double c429 = 0.0667245506031492 * 2 * c53;
            const double c430 = c429 / c59;
            const double c431 = 0.3109069086965489e-1 * ( c430 + 2 * c60 * c430) ;
            const double c432 =  - c210 * c431;
            const double c433 = c56 * c430 + c63 * c429;
            const double c434 = ( c64 * c432 + c62 * c433)  / 4.;
            const double c435 = c434 / c235;
            const double c436 = 0.3109069086965489e-1 * c47 * c435;
            const double c437 = 2 / c69;
            const double c438 = 2 * c70 * c437;
            const double c439 =  - c438;
            const double c440 =  - 2 * c77;
            const double c441 = 0.1044846919409343 * c81 * c440;
            const double c442 = ( c75 * c441)  / 2.;
            const double c443 = -4 * c247 * c442;
            const double c444 = (rhoa >= eps ? (rhob >= eps ? c73 * c443 : 0.) : 0.);
            const double c445 = c71 * c444 + c85 * c438;
            const double c446 =  - c436;
            const double c447 = (c110 >= 0 ? c446 : 0.);
            const double c448 = (c135 >= 0 ? c446 : 0.);
            const double c449 = (rhoa >= eps ? rhoa * c447 : 0.) + (rhob >= eps ? rhob * c448 : 0.);
            const double c450 = c137 * c445 + c86 * c449;
            const double c451 = c72 * c436 + c67 * c439 - c450 / c1;
            const double c452 = c1 * c451;
            const double c453 = 3 * c71 * c437;
            const double c454 = 2.8 * ( c141 * c451 + c139 * c453) ;
            const double c455 = 0.1044846919409343 * c81 * c78;
            const double c456 = ( c75 * c455)  / 2.;
            const double c457 = -4 * c247 * c456;
            const double c458 = (rhoa >= eps ? (rhob >= eps ? c73 * c457 : 0.) : 0.);
            const double c459 = c71 * c458 + c411;
            const double c460 = (c110 >= 0 ? c420 : 0.);
            const double c461 = 0.0667245506031492 * c115;
            const double c462 = c461 / c128;
            const double c463 = 0.3109069086965489e-1 * ( c462 + 2 * c129 * c462) ;
            const double c464 =  - c353 * c463;
            const double c465 = c116 * c462 + c132 * c461;
            const double c466 = ( c133 * c464 + c131 * c465)  / 4.;
            const double c467 = (c135 >= 0 ? 0.1554534543482744e-1 * c466 / c388 - c402 : 0.);
            const double c468 = (rhoa >= eps ? rhoa * c460 : 0.) + (rhob >= eps ? rhob * c467 : 0.);
            const double c469 = c137 * c459 + c86 * c468;
            const double c470 = c406 - c469 / c1;
            const double c471 = c1 * c470;
            const double c472 = 2.8 * ( c141 * c470 + c427) ;
            const double c473 = 8 * c1;
            const double c474 =  - c473 * c55;
            const double c475 = c474 / c240;
            const double c476 = 2 * c70 * c475;
            const double c477 =  - c476;
            const double c478 = c85 * c476;
            const double c479 = c137 * c478;
            const double c480 = c67 * c477 - c479 / c1;
            const double c481 = c1 * c480;
            const double c482 = 3 * c71 * c475;
            const double c483 = 2.8 * ( c141 * c480 + c139 * c482) ;
            const double c484 = c142 * c481 + c140 * c483;
            if (rhoa >= eps)
                result.de_dra = c142 * c305 + c140 * c308;
            if (rhob >= eps)
                result.de_drb = c142 * c393 + c140 * c394;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c142 * c425 + c140 * c428;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c142 * c452 + c140 * c454;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c142 * c471 + c140 * c472;
            if (tau_a)
                result.de_dta = c484;
            if (tau_b)
                result.de_dtb = c484;


            if (n < 2)
                return result;

            // Second derivatives

            const double c485 = c237 * c243;
            const double c486 = 2 * c1;
            const double c487 = c486 * c143;
            const double c488 = std::pow(c144, 2);
            const double c489 = (  - c487)  / c488;
            const double c490 = c486 * c146;
            const double c491 = (  - c490)  / c488;
            const double c492 = 2 * ( std::pow(c145, 2) + c5 * c489) ;
            const double c493 = c151 - 1;
            const double c494 = c155 * c11 * c151 * std::pow(c10, c493) * c155 + c152 * (  - 2 * c9 * Pi * c153)  / std::pow(c154, 2);
            const double c495 = c494 / 4.;
            const double c496 = c495 / c159 - ( 2 * c160 * c158)  / std::pow(c159, 2);
            const double c497 = c161 - 1;
            const double c498 = c158 * c16 * c161 * std::pow(c14, c497) * c158 + c162 * c495;
            const double c499 = 2 * ( std::pow(c158, 2) + c14 * c495) ;
            const double c500 = c26 * ( c157 * c170 + c21 * ( 0.11125 * c494)  / 4. + c170 * c157 + c13 * ( ( (  - 0.0337738 * ( 10.357 * c496 + ( 3.6231 * c494)  / 4. + 0.88026 * c498 + 0.49671 * c499) )  / c167 - ( 2 * c19 * c165 * c166)  / std::pow(c167, 2))  / c169 - std::pow(c168, 2) / std::pow(c169, 2)) ) ;
            const double c501 = c180 * c171;
            const double c502 = c173 - 1;
            const double c503 = c173 * std::pow(c23, c502);
            const double c504 = c486 * c175;
            const double c505 = (  - c504)  / c488;
            const double c506 = c173 * std::pow(c25, c502);
            const double c507 = c486 * c178;
            const double c508 = (  - c507)  / c488;
            const double c509 = c176 * c24 * c503 * c176 + c174 * c505 + c179 * c24 * c506 * c179 + c177 * c508;
            const double c510 = 0.0621814 * ( c182 * c188 + c33 * ( 0.2137 * c494)  / 4. + c188 * c182 + c30 * ( ( (  - 0.0621814 * ( 7.5957 * c496 + ( 3.5876 * c494)  / 4. + 1.6382 * c498 + 0.49294 * c499) )  / c185 - ( 2 * c31 * c183 * c184)  / std::pow(c185, 2))  / c187 - std::pow(c186, 2) / std::pow(c187, 2)) ) ;
            const double c511 = c26 * ( c510 - 0.0310907 * ( c192 * c198 + c39 * ( 0.20548 * c494)  / 4. + c198 * c192 + c36 * ( ( (  - 0.0310907 * ( 0.141189e2 * c496 + ( 6.1977 * c494)  / 4. + 3.3662 * c498 + 0.62517 * c499) )  / c195 - ( 2 * c37 * c193 * c194)  / std::pow(c195, 2))  / c197 - std::pow(c196, 2) / std::pow(c197, 2)) ) ) ;
            const double c512 = c180 * c199;
            const double c513 = ( c150 * c181 + c27 * ( c148 * c149 + c7 * ( c145 * c147 + c3 * c489 + c147 * c145 + c2 * c491)  + c149 * c148 + c4 * c492)  + c181 * c150 + c8 * 0.0337738 * ( c171 * c180 + c500 + c501 + c22 * c509) )  / c29 - c510 + ( c191 * c201 + c41 * 4 * ( c145 * 3 * c6 * c145 + c190 * c489)  + c201 * c191 + c35 * ( c199 * c180 + c511 + c512 + c40 * c509) )  / c42;
            const double c514 = c204 - 1;
            const double c515 = c204 * std::pow(c23, c514);
            const double c516 = c204 * std::pow(c25, c514);
            const double c517 = c176 * c44 * c515 * c176 + c205 * c505 + c179 * c44 * c516 * c179 + c206 * c508;
            const double c518 = 3 * ( c208 * 2 * c46 * c208 + c203 * c517 / 2.) ;
            const double c519 = std::pow(c61, -3);
            const double c520 = std::pow(c52, -4);
            const double c521 = c45 * ( ( c212 * c11 * c151 * std::pow(c49, c493) * c212)  / Pi / c214 - ( 2 * c215 * c213)  / std::pow(c214, 2)) ;
            const double c522 = c207 * c215;
            const double c523 = 0.0667245506031492 * c55 * -2 * ( c218 * -3 * c520 * c218 + c211 * ( c217 + c217 + c1 * 2. * ( c215 * c207 + c521 + c522 + c50 * c517) )  / 2.) ;
            const double c524 = c227 * c220;
            const double c525 = c222 * c202;
            const double c526 = std::pow(c224, 2);
            const double c527 = std::pow(c229, 2);
            const double c528 = c523 / c59 - c524 / c229 - ( ( c56 * 0.1243627634786195 * ( c225 * c226 + c221 * (  - ( c513 / c57 - c525 / c224 - ( ( c43 * 0.3109069086965489e-1 * c518 + c525)  / c224 - ( 2 * c57 * c222 * c223)  / c526) ) ) )  + c524)  / c229 - ( 2 * c59 * c227 * c228)  / c527) ;
            const double c529 = std::pow(c235, 2);
            const double c530 = c513 + 0.3109069086965489e-1 * ( c209 * c236 + c66 * c518 + c236 * c209 + c47 * ( ( c232 * c233 + c64 * (  - ( c231 * -2 * c519 * c231 + c210 * 0.3109069086965489e-1 * ( c528 + 2 * ( std::pow(c230, 2) + c60 * c528) ) ) )  + c233 * c232 + c62 * ( c230 * c220 + c56 * c528 + c220 * c230 + c63 * c523) )  / 4. / c235 - std::pow(c234, 2) / c529) ) ;
            const double c531 = std::pow(c240, 2);
            const double c532 = (  - 2 * c69 * c238 * c239)  / c531;
            const double c533 = 2 * ( std::pow(c241, 2) + c70 * c532) ;
            const double c534 = c67 * (  - c533) ;
            const double c535 = c260 * c242;
            const double c536 = horner(c6, 1., 0.1356e2);
            const double c537 = std::pow(c83, -6);
            const double c538 = c248 - 1;
            const double c539 = c248 * std::pow(c2, c538);
            const double c540 = c248 * std::pow(c3, c538);
            const double c541 = c253 * c255;
            const double c542 = c79 * c80 * c254 * std::pow(c1, c254 - 1);
            const double c543 = c85 * c533;
            const double c544 = std::pow(c105, -3);
            const double c545 = 0.0667245506031492 * gammaaa * -2 * ( c268 * -3 * std::pow(c89, -4) * c268 + c264 * 1.5874010519681994 * ( c267 + rhoa * ( ( c212 * c11 * c151 * std::pow(c87, c493) * c212)  / Pi / c266 - ( 2 * c267 * c265)  / std::pow(c266, 2))  + c267) ) ;
            const double c546 = c290 * c270;
            const double c547 = c274 * c11 * c151 * std::pow(c93, c493) * c274 + c272 * (  - 2 * c92 * Pi * c153)  / std::pow(c273, 2);
            const double c548 = c547 / 4.;
            const double c549 = 0.0310907 * ( c276 * c286 + c100 * ( 0.20548 * c547)  / 4. + c286 * c276 + c95 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c548 / c278 - ( 2 * c279 * c277)  / std::pow(c278, 2))  + ( 6.1977 * c547)  / 4. + 3.3662 * ( c277 * c16 * c161 * std::pow(c96, c497) * c277 + c280 * c548)  + 0.62517 * 2 * ( std::pow(c277, 2) + c96 * c548) ) )  / c283 - ( 2 * c98 * c281 * c282)  / std::pow(c283, 2))  / c285 - std::pow(c284, 2) / std::pow(c285, 2)) ) ;
            const double c550 = c545 / c103 - c546 / c292 - ( ( c91 * 0.1243627634786195 * ( c288 * c289 + c271 * c549 / 0.1554534543482744e-1)  + c546)  / c292 - ( 2 * c103 * c290 * c291)  / std::pow(c292, 2)) ;
            const double c551 = std::pow(c298, 2);
            const double c552 = c302 / c144;
            const double c553 = ( c486 * c138)  / c488;
            const double c554 = c485 + c72 * c530 + c243 * c237 + c534 - ( ( c262 * c301 + c137 * ( c535 + c71 * (rhoa >= eps ? (rhob >= eps ? c246 * c259 + c84 * ( c149 * c536 * c149 + c245 * c492)  + c259 * c246 + c73 * -4 * ( c258 * -5 * c537 * c258 + c247 * ( c251 * c257 + c82 * ( c145 * c74 * c539 * c145 + c249 * c489 + c147 * c74 * c540 * c147 + c250 * c491)  + c257 * c251 + c75 * 0.1044846919409343 * ( c541 + c81 * 2 * gammabb + c255 * c253 + c542) )  / 2.)  : 0.) : 0.) + c242 * c260 + c543)  + c301 * c262 + c86 * ( (rhoa >= eps ? c299 + c299 + rhoa * (c110 >= 0 ? 0.1554534543482744e-1 * ( ( c295 * c296 + c108 * (  - ( c294 * -2 * c544 * c294 + c263 * 0.3109069086965489e-1 * ( c550 + 2 * ( std::pow(c293, 2) + c104 * c550) ) ) )  + c296 * c295 + c106 * ( c293 * c270 + c91 * c550 + c270 * c293 + c107 * c545) )  / 4. / c298 - std::pow(c297, 2) / c551)  - c549 - c530 : 0.) : 0.) + (rhob >= eps ? rhob * (c135 >= 0 ?  - c530 : 0.) : 0.)) )  / c1 - c552 - ( c552 - c553) ) ;
            const double c555 = c304 * c306;
            const double c556 = c139 * 3 * ( c241 * c242 + c71 * c532) ;
            const double c557 = 2 / c144;
            const double c558 = c557 - c487 / c488;
            const double c559 =  - ( c557 + c490 / c488) ;
            const double c560 = 2 * ( c145 * c310 + c5 * c558) ;
            const double c561 = c171 * c319 + c500;
            const double c562 = c24 * c503 * c316;
            const double c563 = 1.9999999999999998 / c144;
            const double c564 = c563 - c504 / c488;
            const double c565 = c24 * c506 * c318;
            const double c566 =  - ( c563 + c507 / c488) ;
            const double c567 = c176 * c562 + c174 * c564 + c179 * c565 + c177 * c566;
            const double c568 = 3 * c6 * c310;
            const double c569 = c199 * c319 + c511;
            const double c570 = ( c150 * c320 + c27 * ( c148 * c313 + c7 * ( c145 * c311 + c3 * c558 + c147 * c310 + c2 * c559)  + c149 * c312 + c4 * c560)  + c181 * c314 + c8 * 0.0337738 * ( c561 + c501 + c22 * c567) )  / c29 - c510 + ( c191 * c322 + c41 * 4 * ( c145 * c568 + c190 * c558)  + c201 * c321 + c35 * ( c569 + c512 + c40 * c567) )  / c42;
            const double c571 = 2 * c46 * c325;
            const double c572 = c44 * c515 * c316;
            const double c573 = c44 * c516 * c318;
            const double c574 = c176 * c572 + c205 * c564 + c179 * c573 + c206 * c566;
            const double c575 = 3 * ( c208 * c571 + c203 * c574 / 2.) ;
            const double c576 = -2 * c519 * c338;
            const double c577 = -3 * c520 * c328;
            const double c578 = c215 * c324 + c521;
            const double c579 = 0.0667245506031492 * c55 * -2 * ( c218 * c577 + c211 * ( c327 + c217 + c1 * 2. * ( c578 + c522 + c50 * c574) )  / 2.) ;
            const double c580 = 2 * c57 * c331;
            const double c581 = 2 * c59 * c335;
            const double c582 = c579 / c59 - ( c335 * c220)  / c229 - ( ( c56 * 0.1243627634786195 * ( c225 * c334 + c221 * (  - ( c570 / c57 - ( c331 * c202)  / c224 - ( ( c43 * 0.3109069086965489e-1 * c575 + c222 * c323)  / c224 - ( c580 * c223)  / c526) ) ) )  + c227 * c330)  / c229 - ( c581 * c228)  / c527) ;
            const double c583 = c570 + 0.3109069086965489e-1 * ( c209 * c342 + c66 * c575 + c236 * c326 + c47 * ( ( c232 * c340 + c64 * (  - ( c231 * c576 + c210 * 0.3109069086965489e-1 * ( c582 + 2 * ( c230 * c337 + c60 * c582) ) ) )  + c233 * c339 + c62 * ( c230 * c330 + c56 * c582 + c220 * c337 + c63 * c579) )  / 4. / c235 - ( c341 * c234)  / c529) ) ;
            const double c584 = c243 * c343 + c534;
            const double c585 = c536 * c313;
            const double c586 = -5 * c537 * c348;
            const double c587 = c74 * c539 * c310;
            const double c588 = c74 * c540 * c311;
            const double c589 = c255 * c346 + c542;
            const double c590 = c242 * c350 + c543;
            const double c591 =  - c583;
            const double c592 = c391 / c144;
            const double c593 = c592 - c553;
            const double c594 = c485 + c72 * c583 + c584 - ( ( c262 * c390 + c137 * ( c535 + c71 * (rhoa >= eps ? (rhob >= eps ? c246 * c349 + c84 * ( c149 * c585 + c245 * c560)  + c259 * c344 + c73 * -4 * ( c258 * c586 + c247 * ( c251 * c347 + c82 * ( c145 * c587 + c249 * c558 + c147 * c588 + c250 * c559)  + c257 * c345 + c75 * 0.1044846919409343 * ( c541 + c81 * (  - c54)  + c589) )  / 2.)  : 0.) : 0.) + c590)  + c301 * c351 + c86 * ( (rhoa >= eps ? c352 + rhoa * (c110 >= 0 ? c591 : 0.) : 0.) + (rhob >= eps ? c300 + rhob * (c135 >= 0 ? c591 : 0.) : 0.)) )  / c1 - c552 - c593) ;
            const double c595 = c306 * c392 + c556;
            const double c596 = -2 * c519 * c397;
            const double c597 = 0.0667245506031492 * c219;
            const double c598 = c597 / c59 - ( c227 * c395)  / c229;
            const double c599 = 0.3109069086965489e-1 * ( c209 * c401 + c47 * ( ( c232 * c399 + c64 * (  - ( c231 * c596 + c210 * 0.3109069086965489e-1 * ( c598 + 2 * ( c230 * c396 + c60 * c598) ) ) )  + c233 * c398 + c62 * ( c230 * c395 + c56 * c598 + c220 * c396 + c63 * c597) )  / 4. / c235 - ( c400 * c234)  / c529) ) ;
            const double c600 = (  - c238)  / c240;
            const double c601 = 2 * ( c241 * c403 + c70 * c600) ;
            const double c602 = c243 * c402 + c67 * (  - c601) ;
            const double c603 = c237 * c405 + c72 * c599 + c602;
            const double c604 = c260 * c404;
            const double c605 = -5 * c537 * c408;
            const double c606 = c255 * c76;
            const double c607 = c85 * c601;
            const double c608 = c242 * c410 + c607;
            const double c609 = -2 * c544 * c415;
            const double c610 = 0.0667245506031492 * c269;
            const double c611 = c610 / c103 - ( c290 * c413)  / c292;
            const double c612 =  - c599;
            const double c613 = (rhob >= eps ? rhob * (c135 >= 0 ? c612 : 0.) : 0.);
            const double c614 = c423 / c144;
            const double c615 = c603 - ( ( c262 * c422 + c137 * ( c604 + c71 * (rhoa >= eps ? (rhob >= eps ? c246 * c409 + c73 * -4 * ( c258 * c605 + c247 * ( c251 * c407 + c75 * 0.1044846919409343 * c606)  / 2.)  : 0.) : 0.) + c608)  + c301 * c412 + c86 * ( (rhoa >= eps ? c419 + rhoa * (c110 >= 0 ? 0.1554534543482744e-1 * ( ( c295 * c417 + c108 * (  - ( c294 * c609 + c263 * 0.3109069086965489e-1 * ( c611 + 2 * ( c293 * c414 + c104 * c611) ) ) )  + c296 * c416 + c106 * ( c293 * c413 + c91 * c611 + c270 * c414 + c107 * c610) )  / 4. / c298 - ( c418 * c297)  / c551)  - c599 : 0.) : 0.) + c613) )  / c1 - c614) ;
            const double c616 = c304 * c426;
            const double c617 = c139 * 3 * ( c241 * c404 + c71 * c600) ;
            const double c618 = c306 * c424 + c617;
            const double c619 = -2 * c519 * c431;
            const double c620 = 0.0667245506031492 * 2 * c219;
            const double c621 = c620 / c59 - ( c227 * c429)  / c229;
            const double c622 = 0.3109069086965489e-1 * ( c209 * c435 + c47 * ( ( c232 * c433 + c64 * (  - ( c231 * c619 + c210 * 0.3109069086965489e-1 * ( c621 + 2 * ( c230 * c430 + c60 * c621) ) ) )  + c233 * c432 + c62 * ( c230 * c429 + c56 * c621 + c220 * c430 + c63 * c620) )  / 4. / c235 - ( c434 * c234)  / c529) ) ;
            const double c623 = (  - 2 * c238)  / c240;
            const double c624 = 2 * ( c241 * c437 + c70 * c623) ;
            const double c625 = c243 * c436 + c67 * (  - c624) ;
            const double c626 = -5 * c537 * c442;
            const double c627 = c255 * c440;
            const double c628 = c242 * c444 + c85 * c624;
            const double c629 =  - c622;
            const double c630 = c450 / c144;
            const double c631 = c237 * c439 + c72 * c622 + c625 - ( ( c262 * c449 + c137 * ( c260 * c438 + c71 * (rhoa >= eps ? (rhob >= eps ? c246 * c443 + c73 * -4 * ( c258 * c626 + c247 * ( c251 * c441 + c75 * 0.1044846919409343 * ( c81 * (  - c143)  + c627) )  / 2.)  : 0.) : 0.) + c628)  + c301 * c445 + c86 * ( (rhoa >= eps ? c447 + rhoa * (c110 >= 0 ? c629 : 0.) : 0.) + (rhob >= eps ? rhob * (c135 >= 0 ? c629 : 0.) : 0.)) )  / c1 - c630) ;
            const double c632 = c306 * c451 + c139 * 3 * ( c241 * c438 + c71 * c623) ;
            const double c633 = -5 * c537 * c456;
            const double c634 = c255 * c78;
            const double c635 = c242 * c458 + c607;
            const double c636 = c469 / c144;
            const double c637 = c603 - ( ( c262 * c468 + c137 * ( c604 + c71 * (rhoa >= eps ? (rhob >= eps ? c246 * c457 + c73 * -4 * ( c258 * c633 + c247 * ( c251 * c455 + c75 * 0.1044846919409343 * ( c81 * c252 + c634) )  / 2.)  : 0.) : 0.) + c635)  + c301 * c459 + c86 * ( (rhoa >= eps ? c460 + rhoa * (c110 >= 0 ? c612 : 0.) : 0.) + c613) )  / c1 - c636) ;
            const double c638 = c306 * c470 + c617;
            const double c639 = 2 * c69 * c473;
            const double c640 = (  - 8 * c55)  / c240 - ( c639 * c239)  / c531;
            const double c641 = 2 * ( c241 * c475 + c70 * c640) ;
            const double c642 = c67 * (  - c641) ;
            const double c643 = c85 * c641;
            const double c644 = c479 / c144;
            const double c645 = c237 * c477 + c642 - ( ( c137 * ( c260 * c476 + c643)  + c301 * c478)  / c1 - c644) ;
            const double c646 = c306 * c480 + c139 * 3 * ( c241 * c476 + c71 * c640) ;
            const double c647 = c305 * c483 + c142 * ( c480 + c1 * c645)  + c308 * c481 + c140 * 2.8 * ( c304 * c482 + c141 * c645 + c646) ;
            const double c648 = (  - c486 * c309)  / c488;
            const double c649 = (  - c486 * c252)  / c488;
            const double c650 = 2 * ( std::pow(c310, 2) + c5 * c648) ;
            const double c651 = (  - c486 * c315)  / c488;
            const double c652 = (  - c486 * c317)  / c488;
            const double c653 = c316 * c562 + c174 * c651 + c318 * c565 + c177 * c652;
            const double c654 = ( c314 * c320 + c27 * ( c312 * c313 + c7 * ( c310 * c311 + c3 * c648 + c311 * c310 + c2 * c649)  + c313 * c312 + c4 * c650)  + c320 * c314 + c8 * 0.0337738 * ( c561 + c319 * c171 + c22 * c653) )  / c29 - c510 + ( c321 * c322 + c41 * 4 * ( c310 * c568 + c190 * c648)  + c322 * c321 + c35 * ( c569 + c319 * c199 + c40 * c653) )  / c42;
            const double c655 = c316 * c572 + c205 * c651 + c318 * c573 + c206 * c652;
            const double c656 = 3 * ( c325 * c571 + c203 * c655 / 2.) ;
            const double c657 = 0.0667245506031492 * c55 * -2 * ( c328 * c577 + c211 * ( c327 + c327 + c1 * 2. * ( c578 + c324 * c215 + c50 * c655) )  / 2.) ;
            const double c658 = c335 * c330;
            const double c659 = c331 * c323;
            const double c660 = c657 / c59 - c658 / c229 - ( ( c56 * 0.1243627634786195 * ( c333 * c334 + c221 * (  - ( c654 / c57 - c659 / c224 - ( ( c43 * 0.3109069086965489e-1 * c656 + c659)  / c224 - ( c580 * c332)  / c526) ) ) )  + c658)  / c229 - ( c581 * c336)  / c527) ;
            const double c661 = c654 + 0.3109069086965489e-1 * ( c326 * c342 + c66 * c656 + c342 * c326 + c47 * ( ( c339 * c340 + c64 * (  - ( c338 * c576 + c210 * 0.3109069086965489e-1 * ( c660 + 2 * ( std::pow(c337, 2) + c60 * c660) ) ) )  + c340 * c339 + c62 * ( c337 * c330 + c56 * c660 + c330 * c337 + c63 * c657) )  / 4. / c235 - std::pow(c341, 2) / c529) ) ;
            const double c662 = std::pow(c130, -3);
            const double c663 = 0.0667245506031492 * gammabb * -2 * ( c358 * -3 * std::pow(c114, -4) * c358 + c354 * 1.5874010519681994 * ( c357 + rhob * ( ( c212 * c11 * c151 * std::pow(c112, c493) * c212)  / Pi / c356 - ( 2 * c357 * c355)  / std::pow(c356, 2))  + c357) ) ;
            const double c664 = c380 * c360;
            const double c665 = c364 * c11 * c151 * std::pow(c118, c493) * c364 + c362 * (  - 2 * c117 * Pi * c153)  / std::pow(c363, 2);
            const double c666 = c665 / 4.;
            const double c667 = 0.0310907 * ( c366 * c376 + c125 * ( 0.20548 * c665)  / 4. + c376 * c366 + c120 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c666 / c368 - ( 2 * c369 * c367)  / std::pow(c368, 2))  + ( 6.1977 * c665)  / 4. + 3.3662 * ( c367 * c16 * c161 * std::pow(c121, c497) * c367 + c370 * c666)  + 0.62517 * 2 * ( std::pow(c367, 2) + c121 * c666) ) )  / c373 - ( 2 * c123 * c371 * c372)  / std::pow(c373, 2))  / c375 - std::pow(c374, 2) / std::pow(c375, 2)) ) ;
            const double c668 = c663 / c128 - c664 / c382 - ( ( c116 * 0.1243627634786195 * ( c378 * c379 + c361 * c667 / 0.1554534543482744e-1)  + c664)  / c382 - ( 2 * c128 * c380 * c381)  / std::pow(c382, 2)) ;
            const double c669 = std::pow(c388, 2);
            const double c670 = c343 * c243 + c72 * c661 + c584 - ( ( c351 * c390 + c137 * ( c350 * c242 + c71 * (rhoa >= eps ? (rhob >= eps ? c344 * c349 + c84 * ( c313 * c585 + c245 * c650)  + c349 * c344 + c73 * -4 * ( c348 * c586 + c247 * ( c345 * c347 + c82 * ( c310 * c587 + c249 * c648 + c311 * c588 + c250 * c649)  + c347 * c345 + c75 * 0.1044846919409343 * ( c346 * c255 + c81 * 2 * gammaaa + c589) )  / 2.)  : 0.) : 0.) + c590)  + c390 * c351 + c86 * ( (rhoa >= eps ? rhoa * (c110 >= 0 ?  - c661 : 0.) : 0.) + (rhob >= eps ? c389 + c389 + rhob * (c135 >= 0 ? 0.1554534543482744e-1 * ( ( c385 * c386 + c133 * (  - ( c384 * -2 * c662 * c384 + c353 * 0.3109069086965489e-1 * ( c668 + 2 * ( std::pow(c383, 2) + c129 * c668) ) ) )  + c386 * c385 + c131 * ( c383 * c360 + c116 * c668 + c360 * c383 + c132 * c663) )  / 4. / c388 - std::pow(c387, 2) / c669)  - c667 - c661 : 0.) : 0.)) )  / c1 - c592 - c593) ;
            const double c671 = 0.0667245506031492 * c329;
            const double c672 = c671 / c59 - ( c335 * c395)  / c229;
            const double c673 = 0.3109069086965489e-1 * ( c326 * c401 + c47 * ( ( c339 * c399 + c64 * (  - ( c338 * c596 + c210 * 0.3109069086965489e-1 * ( c672 + 2 * ( c337 * c396 + c60 * c672) ) ) )  + c340 * c398 + c62 * ( c337 * c395 + c56 * c672 + c330 * c396 + c63 * c671) )  / 4. / c235 - ( c400 * c341)  / c529) ) ;
            const double c674 = c343 * c405 + c72 * c673 + c602;
            const double c675 = c350 * c404;
            const double c676 =  - c673;
            const double c677 = (rhoa >= eps ? rhoa * (c110 >= 0 ? c676 : 0.) : 0.);
            const double c678 = c674 - ( ( c351 * c422 + c137 * ( c675 + c71 * (rhoa >= eps ? (rhob >= eps ? c344 * c409 + c73 * -4 * ( c348 * c605 + c247 * ( c345 * c407 + c75 * 0.1044846919409343 * ( c81 * c143 + c606) )  / 2.)  : 0.) : 0.) + c608)  + c390 * c412 + c86 * ( c677 + (rhob >= eps ? c421 + rhob * (c135 >= 0 ? c676 : 0.) : 0.)) )  / c1 - c614) ;
            const double c679 = c392 * c426;
            const double c680 = 0.0667245506031492 * 2 * c329;
            const double c681 = c680 / c59 - ( c335 * c429)  / c229;
            const double c682 = 0.3109069086965489e-1 * ( c326 * c435 + c47 * ( ( c339 * c433 + c64 * (  - ( c338 * c619 + c210 * 0.3109069086965489e-1 * ( c681 + 2 * ( c337 * c430 + c60 * c681) ) ) )  + c340 * c432 + c62 * ( c337 * c429 + c56 * c681 + c330 * c430 + c63 * c680) )  / 4. / c235 - ( c434 * c341)  / c529) ) ;
            const double c683 =  - c682;
            const double c684 = c343 * c439 + c72 * c682 + c625 - ( ( c351 * c449 + c137 * ( c350 * c438 + c71 * (rhoa >= eps ? (rhob >= eps ? c344 * c443 + c73 * -4 * ( c348 * c626 + c247 * ( c345 * c441 + c75 * 0.1044846919409343 * ( c81 * (  - c252)  + c627) )  / 2.)  : 0.) : 0.) + c628)  + c390 * c445 + c86 * ( (rhoa >= eps ? rhoa * (c110 >= 0 ? c683 : 0.) : 0.) + (rhob >= eps ? c448 + rhob * (c135 >= 0 ? c683 : 0.) : 0.)) )  / c1 - c630) ;
            const double c685 = -2 * c662 * c463;
            const double c686 = 0.0667245506031492 * c359;
            const double c687 = c686 / c128 - ( c380 * c461)  / c382;
            const double c688 = c674 - ( ( c351 * c468 + c137 * ( c675 + c71 * (rhoa >= eps ? (rhob >= eps ? c344 * c457 + c73 * -4 * ( c348 * c633 + c247 * ( c345 * c455 + c75 * 0.1044846919409343 * c634)  / 2.)  : 0.) : 0.) + c635)  + c390 * c459 + c86 * ( c677 + (rhob >= eps ? c467 + rhob * (c135 >= 0 ? 0.1554534543482744e-1 * ( ( c385 * c465 + c133 * (  - ( c384 * c685 + c353 * 0.3109069086965489e-1 * ( c687 + 2 * ( c383 * c462 + c129 * c687) ) ) )  + c386 * c464 + c131 * ( c383 * c461 + c116 * c687 + c360 * c462 + c132 * c686) )  / 4. / c388 - ( c466 * c387)  / c669)  - c673 : 0.) : 0.)) )  / c1 - c636) ;
            const double c689 = c343 * c477 + c642 - ( ( c137 * ( c350 * c476 + c643)  + c390 * c478)  / c1 - c644) ;
            const double c690 = c393 * c483 + c142 * ( c480 + c1 * c689)  + c394 * c481 + c140 * 2.8 * ( c392 * c482 + c141 * c689 + c646) ;
            const double c691 = 0.3109069086965489e-1 * c47 * ( ( c398 * c399 + c64 * (  - ( c397 * c596 + c210 * 0.3109069086965489e-1 * 2 * std::pow(c396, 2)) )  + c399 * c398 + c62 * ( c396 * c395 + c395 * c396) )  / 4. / c235 - std::pow(c400, 2) / c529) ;
            const double c692 = 2 * std::pow(c403, 2);
            const double c693 = c402 * c405 + c72 * c691 + c405 * c402 + c67 * (  - c692) ;
            const double c694 = c410 * c404;
            const double c695 = c85 * c692;
            const double c696 =  - c691;
            const double c697 = (rhob >= eps ? rhob * (c135 >= 0 ? c696 : 0.) : 0.);
            const double c698 = c693 - ( c412 * c422 + c137 * ( c694 + c71 * (rhoa >= eps ? (rhob >= eps ? c73 * -4 * c408 * c605 : 0.) : 0.) + c404 * c410 + c695)  + c422 * c412 + c86 * ( (rhoa >= eps ? rhoa * (c110 >= 0 ? 0.1554534543482744e-1 * ( ( c416 * c417 + c108 * (  - ( c415 * c609 + c263 * 0.3109069086965489e-1 * 2 * std::pow(c414, 2)) )  + c417 * c416 + c106 * ( c414 * c413 + c413 * c414) )  / 4. / c298 - std::pow(c418, 2) / c551)  - c691 : 0.) : 0.) + c697) )  / c1;
            const double c699 = c424 * c426;
            const double c700 = c139 * 3 * c403 * c404;
            const double c701 = 0.3109069086965489e-1 * c47 * ( ( c398 * c433 + c64 * (  - ( c397 * c619 + c210 * 0.3109069086965489e-1 * 2 * c396 * c430) )  + c399 * c432 + c62 * ( c396 * c429 + c395 * c430) )  / 4. / c235 - ( c434 * c400)  / c529) ;
            const double c702 = 2 * c403 * c437;
            const double c703 =  - c701;
            const double c704 = c402 * c439 + c72 * c701 + c405 * c436 + c67 * (  - c702)  - ( c412 * c449 + c137 * ( c410 * c438 + c71 * (rhoa >= eps ? (rhob >= eps ? c73 * -4 * c408 * c626 : 0.) : 0.) + c404 * c444 + c85 * c702)  + c422 * c445 + c86 * ( (rhoa >= eps ? rhoa * (c110 >= 0 ? c703 : 0.) : 0.) + (rhob >= eps ? rhob * (c135 >= 0 ? c703 : 0.) : 0.)) )  / c1;
            const double c705 = c404 * c458 + c695;
            const double c706 = (rhoa >= eps ? rhoa * (c110 >= 0 ? c696 : 0.) : 0.);
            const double c707 = c693 - ( c412 * c468 + c137 * ( c694 + c71 * (rhoa >= eps ? (rhob >= eps ? c73 * -4 * c408 * c633 : 0.) : 0.) + c705)  + c422 * c459 + c86 * ( c706 + c697) )  / c1;
            const double c708 = c426 * c470 + c700;
            const double c709 = (  - c473)  / c240;
            const double c710 = 2 * ( c403 * c475 + c70 * c709) ;
            const double c711 = c402 * c477 + c67 * (  - c710) ;
            const double c712 = c85 * c710;
            const double c713 = c711 - ( c137 * ( c410 * c476 + c712)  + c422 * c478)  / c1;
            const double c714 = c426 * c480 + c139 * 3 * ( c403 * c476 + c71 * c709) ;
            const double c715 = c425 * c483 + c142 * c1 * c713 + c428 * c481 + c140 * 2.8 * ( c424 * c482 + c141 * c713 + c714) ;
            const double c716 = 0.3109069086965489e-1 * c47 * ( ( c432 * c433 + c64 * (  - ( c431 * c619 + c210 * 0.3109069086965489e-1 * 2 * std::pow(c430, 2)) )  + c433 * c432 + c62 * ( c430 * c429 + c429 * c430) )  / 4. / c235 - std::pow(c434, 2) / c529) ;
            const double c717 = 2 * std::pow(c437, 2);
            const double c718 =  - c716;
            const double c719 = c436 * c439 + c72 * c716 + c439 * c436 + c67 * (  - c717)  - ( c445 * c449 + c137 * ( c444 * c438 + c71 * (rhoa >= eps ? (rhob >= eps ? c73 * -4 * c442 * c626 : 0.) : 0.) + c438 * c444 + c85 * c717)  + c449 * c445 + c86 * ( (rhoa >= eps ? rhoa * (c110 >= 0 ? c718 : 0.) : 0.) + (rhob >= eps ? rhob * (c135 >= 0 ? c718 : 0.) : 0.)) )  / c1;
            const double c720 = 0.3109069086965489e-1 * c47 * ( ( c432 * c399 + c64 * (  - ( c431 * c596 + c210 * 0.3109069086965489e-1 * 2 * c430 * c396) )  + c433 * c398 + c62 * ( c430 * c395 + c429 * c396) )  / 4. / c235 - ( c400 * c434)  / c529) ;
            const double c721 = 2 * c437 * c403;
            const double c722 =  - c720;
            const double c723 = c436 * c405 + c72 * c720 + c439 * c402 + c67 * (  - c721)  - ( c445 * c468 + c137 * ( c444 * c404 + c71 * (rhoa >= eps ? (rhob >= eps ? c73 * -4 * c442 * c633 : 0.) : 0.) + c438 * c458 + c85 * c721)  + c449 * c459 + c86 * ( (rhoa >= eps ? rhoa * (c110 >= 0 ? c722 : 0.) : 0.) + (rhob >= eps ? rhob * (c135 >= 0 ? c722 : 0.) : 0.)) )  / c1;
            const double c724 = ( -2 * c473)  / c240;
            const double c725 = 2 * ( c437 * c475 + c70 * c724) ;
            const double c726 = c436 * c477 + c67 * (  - c725)  - ( c137 * ( c444 * c476 + c85 * c725)  + c449 * c478)  / c1;
            const double c727 = c452 * c483 + c142 * c1 * c726 + c454 * c481 + c140 * 2.8 * ( c451 * c482 + c141 * c726 + c453 * c480 + c139 * 3 * ( c437 * c476 + c71 * c724) ) ;
            const double c728 = c693 - ( c459 * c468 + c137 * ( c458 * c404 + c71 * (rhoa >= eps ? (rhob >= eps ? c73 * -4 * c456 * c633 : 0.) : 0.) + c705)  + c468 * c459 + c86 * ( c706 + (rhob >= eps ? rhob * (c135 >= 0 ? 0.1554534543482744e-1 * ( ( c464 * c465 + c133 * (  - ( c463 * c685 + c353 * 0.3109069086965489e-1 * 2 * std::pow(c462, 2)) )  + c465 * c464 + c131 * ( c462 * c461 + c461 * c462) )  / 4. / c388 - std::pow(c466, 2) / c669)  - c691 : 0.) : 0.)) )  / c1;
            const double c729 = c711 - ( c137 * ( c458 * c476 + c712)  + c468 * c478)  / c1;
            const double c730 = c471 * c483 + c142 * c1 * c729 + c472 * c481 + c140 * 2.8 * ( c470 * c482 + c141 * c729 + c714) ;
            const double c731 = (  - c639 * c474)  / c531;
            const double c732 = 2 * ( std::pow(c475, 2) + c70 * c731) ;
            const double c733 = c67 * (  - c732)  - ( c137 * c85 * c732)  / c1;
            const double c734 = c481 * c483 + c142 * c1 * c733 + c483 * c481 + c140 * 2.8 * ( c480 * c482 + c141 * c733 + c482 * c480 + c139 * 3 * ( c475 * c476 + c71 * c731) ) ;
            if (rhoa >= eps)
                result.d2e_drara = c305 * c308 + c142 * ( c304 + c304 + c1 * c554)  + c308 * c305 + c140 * 2.8 * ( c555 + c141 * c554 + c306 * c304 + c556) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c305 * c394 + c142 * ( c392 + c304 + c1 * c594)  + c308 * c393 + c140 * 2.8 * ( c555 + c141 * c594 + c595) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c305 * c428 + c142 * ( c424 + c1 * c615)  + c308 * c425 + c140 * 2.8 * ( c616 + c141 * c615 + c618) ;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c305 * c454 + c142 * ( c451 + c1 * c631)  + c308 * c452 + c140 * 2.8 * ( c304 * c453 + c141 * c631 + c632) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c305 * c472 + c142 * ( c470 + c1 * c637)  + c308 * c471 + c140 * 2.8 * ( c616 + c141 * c637 + c638) ;
            if (rhoa >= eps && tau_a)
                result.d2e_drata = c647;
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = c647;
            if (rhob >= eps)
                result.d2e_drbrb = c393 * c394 + c142 * ( c392 + c392 + c1 * c670)  + c394 * c393 + c140 * 2.8 * ( c392 * c306 + c141 * c670 + c595) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c393 * c428 + c142 * ( c424 + c1 * c678)  + c394 * c425 + c140 * 2.8 * ( c679 + c141 * c678 + c618) ;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c393 * c454 + c142 * ( c451 + c1 * c684)  + c394 * c452 + c140 * 2.8 * ( c392 * c453 + c141 * c684 + c632) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c393 * c472 + c142 * ( c470 + c1 * c688)  + c394 * c471 + c140 * 2.8 * ( c679 + c141 * c688 + c638) ;
            if (rhob >= eps && tau_a)
                result.d2e_drbta = c690;
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = c690;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c425 * c428 + c142 * c1 * c698 + c428 * c425 + c140 * 2.8 * ( c699 + c141 * c698 + c426 * c424 + c700) ;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c425 * c454 + c142 * c1 * c704 + c428 * c452 + c140 * 2.8 * ( c424 * c453 + c141 * c704 + c426 * c451 + c139 * 3 * c403 * c438) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c425 * c472 + c142 * c1 * c707 + c428 * c471 + c140 * 2.8 * ( c699 + c141 * c707 + c708) ;
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = c715;
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = c715;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c452 * c454 + c142 * c1 * c719 + c454 * c452 + c140 * 2.8 * ( c451 * c453 + c141 * c719 + c453 * c451 + c139 * 3 * c437 * c438) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c452 * c472 + c142 * c1 * c723 + c454 * c471 + c140 * 2.8 * ( c451 * c426 + c141 * c723 + c453 * c470 + c139 * 3 * c437 * c404) ;
            if (std::abs(gammaab) >= eps_gamma && tau_a)
                result.d2e_dgabta = c727;
            if (std::abs(gammaab) >= eps_gamma && tau_b)
                result.d2e_dgabtb = c727;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c471 * c472 + c142 * c1 * c728 + c472 * c471 + c140 * 2.8 * ( c470 * c426 + c141 * c728 + c708) ;
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = c730;
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = c730;
            if (tau_a)
                result.d2e_dtata = c734;
            if (tau_a && tau_b)
                result.d2e_dtatb = c734;
            if (tau_b)
                result.d2e_dtbtb = c734;


            return result;
        }
    }
}

