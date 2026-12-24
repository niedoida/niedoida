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
        XCFunctionalData wb97m_v_xc_functional(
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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = 1. / 3.;
            const double c4 = 3.8977770897207539 * std::pow(rhoa, c3);
            const double c5 = 0.15 * std::pow(c4, -1);
            const double c6 = attenuation(0, c5);
            const double c7 = c2 * c6;
            const double c8 = -8. / 3.;
            const double c9 = std::pow(rhoa, c8);
            const double c10 = gammaaa * c9;
            const double c11 = 0.004 * c10 + 1;
            const double c12 = std::pow(c11, -1);
            const double c13 = -5. / 3.;
            const double c14 = std::pow(rhoa, c13);
            const double c15 = taua * c14;
            const double c16 = c15 + 4.5577998723455969;
            const double c17 = 9.1155997446911939 * std::pow(c16, -1) - 1;
            const double c18 = 0.004028 * c10 * c12 + 0.259 * c17 + 0.85;
            const double c19 = std::pow(rhob, c1);
            const double c20 = 3.8977770897207539 * std::pow(rhob, c3);
            const double c21 = 0.15 * std::pow(c20, -1);
            const double c22 = attenuation(0, c21);
            const double c23 = c19 * c22;
            const double c24 = std::pow(rhob, c8);
            const double c25 = gammabb * c24;
            const double c26 = 0.004 * c25 + 1;
            const double c27 = std::pow(c26, -1);
            const double c28 = std::pow(rhob, c13);
            const double c29 = taub * c28;
            const double c30 = c29 + 4.5577998723455969;
            const double c31 = 9.1155997446911939 * std::pow(c30, -1) - 1;
            const double c32 = 0.004028 * c25 * c27 + 0.259 * c31 + 0.85;
            const double c33 = Pi * rhoa;
            const double c34 = 48. / c33;
            const double c35 = std::pow(c34, c3);
            const double c36 = ( 0.20548 * c35)  / 4. + 1;
            const double c37 = c35 / 4.;
            const double c38 = std::sqrt(c37);
            const double c39 = 3. / 2.;
            const double c40 = 0.0310907 * ( 14.1189 * c38 + ( 6.1977 * c35)  / 4. + 3.3662 * std::pow(c37, c39) + 0.62517 * std::pow(c37, 2)) ;
            const double c41 = 1. / c40;
            const double c42 = std::log1p(c41);
            const double c43 = 0.0310907 * c36 * c42;
            const double c44 = rhoa * c43;
            const double c45 = 0.2 * c10 + 1;
            const double c46 = std::pow(c45, -1);
            const double c47 = 0.2 * c10 * c46;
            const double c48 = std::pow(c17, 2);
            const double c49 = std::pow(c17, 4);
            const double c50 = std::pow(c47, 3);
            const double c51 = 0.443 - 1.437 * std::pow(c47, 4) - 4.535 * c17 - 3.39 * c48 + 4.278 * c49 * c50;
            const double c52 = Pi * rhob;
            const double c53 = 48. / c52;
            const double c54 = std::pow(c53, c3);
            const double c55 = ( 0.20548 * c54)  / 4. + 1;
            const double c56 = c54 / 4.;
            const double c57 = std::sqrt(c56);
            const double c58 = 0.0310907 * ( 14.1189 * c57 + ( 6.1977 * c54)  / 4. + 3.3662 * std::pow(c56, c39) + 0.62517 * std::pow(c56, 2)) ;
            const double c59 = 1. / c58;
            const double c60 = std::log1p(c59);
            const double c61 = 0.0310907 * c55 * c60;
            const double c62 = rhob * c61;
            const double c63 = 0.2 * c25 + 1;
            const double c64 = std::pow(c63, -1);
            const double c65 = 0.2 * c25 * c64;
            const double c66 = std::pow(c31, 2);
            const double c67 = std::pow(c31, 4);
            const double c68 = std::pow(c65, 3);
            const double c69 = 0.443 - 1.437 * std::pow(c65, 4) - 4.535 * c31 - 3.39 * c66 + 4.278 * c67 * c68;
            const double c70 = rhoa + rhob;
            const double c71 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c72 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c73 = c71 * c72;
            const double c74 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c75 = std::pow(c74, 2);
            const double c76 = c75 + 1;
            const double c77 = c73 * c76;
            const double c78 = Pi * c70;
            const double c79 = 48. / c78;
            const double c80 = std::pow(c79, c3);
            const double c81 = ( 0.11125 * c80)  / 4. + 1;
            const double c82 = c80 / 4.;
            const double c83 = std::sqrt(c82);
            const double c84 = std::pow(c82, c39);
            const double c85 = std::pow(c82, 2);
            const double c86 = 0.0337738 * ( 10.357 * c83 + ( 3.6231 * c80)  / 4. + 0.88026 * c84 + 0.49671 * c85) ;
            const double c87 = 1. / c86;
            const double c88 = std::log1p(c87);
            const double c89 = c81 * c88;
            const double c90 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c91 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c92 = std::pow(c90, c1) + std::pow(c91, c1) - 2.;
            const double c93 = 0.0337738 * c89 * c92;
            const double c94 = std::pow(2., c3) - 1.;
            const double c95 = 3.4198418683227306 * c94;
            const double c96 = ( 0.21370 * c80)  / 4. + 1;
            const double c97 = 0.0621814 * ( 7.5957 * c83 + ( 3.5876 * c80)  / 4. + 1.6382 * c84 + 0.49294 * c85) ;
            const double c98 = 1. / c97;
            const double c99 = std::log1p(c98);
            const double c100 = 0.0621814 * c96 * c99;
            const double c101 = std::pow(c74, 4);
            const double c102 = ( 0.20548 * c80)  / 4. + 1;
            const double c103 = 0.0310907 * ( 14.1189 * c83 + ( 6.1977 * c80)  / 4. + 3.3662 * c84 + 0.62517 * c85) ;
            const double c104 = 1. / c103;
            const double c105 = std::log1p(c104);
            const double c106 = c100 - 0.0310907 * c102 * c105;
            const double c107 = c106 * c92;
            const double c108 = 2. * c94;
            const double c109 = ( c77 * c93)  / c95 - c100 + ( c101 * c107)  / c108;
            const double c110 = c70 * c109 + c44 + c62;
            const double c111 = ( 4.5577998723455969 * ( c15 + c29)  - 2 * c15 * c29)  * std::pow(4.5577998723455969 * ( c15 + c29)  + 2 * c15 * c29, -1);
            const double c112 = std::pow(c111, 2);
            const double c113 = 0.006 * ( c10 + c25) ;
            const double c114 = c113 / 2 + 1;
            const double c115 = std::pow(c114, -1);
            const double c116 = c115 * c113;
            const double c117 = std::pow(c111, 6);
            const double c118 = 1.358 * c111 + 2.924 * c112 + ( -8.812 * c112 * c116)  / 2 - 1.39 * c117 + ( 9.142 * c117 * c116)  / 2 + 1.;
            result.e = (rhoa >= eps ? -0.9305257363491 * c7 * c18 : 0.) + (rhob >= eps ? -0.9305257363491 * c23 * c32 : 0.) + (rhoa >= eps ?  - c44 * c51 : 0.) + (rhob >= eps ?  - c62 * c69 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c118 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c119 = c1 - 1;
            const double c120 = c1 * std::pow(rhoa, c119);
            const double c121 = attenuation(1, c5);
            const double c122 = std::pow(c4, -2);
            const double c123 = c3 - 1;
            const double c124 = 3.8977770897207539 * c3 * std::pow(rhoa, c123);
            const double c125 = 0.15 * (  - c122 * c124) ;
            const double c126 = c121 * c125;
            const double c127 = c6 * c120 + c2 * c126;
            const double c128 = c8 - 1;
            const double c129 = c8 * std::pow(rhoa, c128);
            const double c130 = gammaaa * c129;
            const double c131 = std::pow(c11, -2);
            const double c132 = 0.004 * c130;
            const double c133 =  - c131 * c132;
            const double c134 = std::pow(c16, -2);
            const double c135 = c13 - 1;
            const double c136 = c13 * std::pow(rhoa, c135);
            const double c137 = taua * c136;
            const double c138 = 9.1155997446911939 * (  - c134 * c137) ;
            const double c139 = 0.004028 * ( c12 * c130 + c10 * c133)  + 0.259 * c138;
            const double c140 = c3 * std::pow(c34, c123);
            const double c141 = -48. * Pi;
            const double c142 = std::pow(c33, 2);
            const double c143 = c141 / c142;
            const double c144 = c140 * c143;
            const double c145 = ( 0.20548 * c144)  / 4.;
            const double c146 = c144 / 4.;
            const double c147 = 2 * c38;
            const double c148 = c146 / c147;
            const double c149 = c39 - 1;
            const double c150 = c39 * std::pow(c37, c149);
            const double c151 = 0.0310907 * ( 0.141189e2 * c148 + ( 6.1977 * c144)  / 4. + 3.3662 * c150 * c146 + 0.62517 * 2 * c37 * c146) ;
            const double c152 =  - c151;
            const double c153 = std::pow(c40, 2);
            const double c154 = c152 / c153;
            const double c155 = c41 + 1;
            const double c156 = c154 / c155;
            const double c157 = 0.0310907 * ( c42 * c145 + c36 * c156) ;
            const double c158 = c43 + rhoa * c157;
            const double c159 = std::pow(c45, -2);
            const double c160 = 0.2 * c130;
            const double c161 =  - c159 * c160;
            const double c162 = 0.2 * ( c46 * c130 + c10 * c161) ;
            const double c163 = std::pow(c17, 3);
            const double c164 = 4 * c163 * c138;
            const double c165 = std::pow(c47, 2);
            const double c166 = 3 * c165 * c162;
            const double c167 =  - 1.437 * 4 * c50 * c162 - 4.535 * c138 - 3.39 * 2 * c17 * c138 + 4.278 * ( c50 * c164 + c49 * c166) ;
            const double c168 = 2 * rhob;
            const double c169 = std::pow(c70, 2);
            const double c170 = c168 / c169;
            const double c171 = -2 * rhob;
            const double c172 = c171 / c169;
            const double c173 = c72 * c170 + c71 * c172;
            const double c174 = 2 * c74 * c170;
            const double c175 = c76 * c173 + c73 * c174;
            const double c176 = c3 * std::pow(c79, c123);
            const double c177 = std::pow(c78, 2);
            const double c178 = c141 / c177;
            const double c179 = c176 * c178;
            const double c180 = ( 0.11125 * c179)  / 4.;
            const double c181 = c179 / 4.;
            const double c182 = 2 * c83;
            const double c183 = c181 / c182;
            const double c184 = c39 * std::pow(c82, c149);
            const double c185 = c184 * c181;
            const double c186 = 2 * c82 * c181;
            const double c187 = 0.0337738 * ( 10.357 * c183 + ( 3.6231 * c179)  / 4. + 0.88026 * c185 + 0.49671 * c186) ;
            const double c188 =  - c187;
            const double c189 = std::pow(c86, 2);
            const double c190 = c188 / c189;
            const double c191 = c87 + 1;
            const double c192 = c190 / c191;
            const double c193 = c88 * c180 + c81 * c192;
            const double c194 = c92 * c193;
            const double c195 = c1 * std::pow(c90, c119);
            const double c196 = 1.9999999999999998 * rhob;
            const double c197 = c196 / c169;
            const double c198 = c1 * std::pow(c91, c119);
            const double c199 = -1.9999999999999998 * rhob;
            const double c200 = c199 / c169;
            const double c201 = c195 * c197 + c198 * c200;
            const double c202 = 0.0337738 * ( c194 + c89 * c201) ;
            const double c203 = ( 0.2137 * c179)  / 4.;
            const double c204 = 0.0621814 * ( 7.5957 * c183 + ( 3.5876 * c179)  / 4. + 1.6382 * c185 + 0.49294 * c186) ;
            const double c205 =  - c204;
            const double c206 = std::pow(c97, 2);
            const double c207 = c205 / c206;
            const double c208 = c98 + 1;
            const double c209 = c207 / c208;
            const double c210 = 0.0621814 * ( c99 * c203 + c96 * c209) ;
            const double c211 = std::pow(c74, 3);
            const double c212 = 4 * c211 * c170;
            const double c213 = ( 0.20548 * c179)  / 4.;
            const double c214 = 0.0310907 * ( 0.141189e2 * c183 + ( 6.1977 * c179)  / 4. + 3.3662 * c185 + 0.62517 * c186) ;
            const double c215 =  - c214;
            const double c216 = std::pow(c103, 2);
            const double c217 = c215 / c216;
            const double c218 = c104 + 1;
            const double c219 = c217 / c218;
            const double c220 = c210 - 0.0310907 * ( c105 * c213 + c102 * c219) ;
            const double c221 = c92 * c220;
            const double c222 = c221 + c106 * c201;
            const double c223 = ( c93 * c175 + c77 * c202)  / c95 - c210 + ( c107 * c212 + c101 * c222)  / c108;
            const double c224 = c109 + c70 * c223 + c158;
            const double c225 = c29 * std::pow(4.5577998723455969 * ( c15 + c29)  + 2 * c15 * c29, -1);
            const double c226 = std::pow(c225, 2);
            const double c227 =  - 18.2311994893823879 * c226 * c137;
            const double c228 = 2 * c111 * c227;
            const double c229 = std::pow(c114, -2);
            const double c230 = 0.006 * c130;
            const double c231 = c230 / 2;
            const double c232 =  - c229 * c231;
            const double c233 = c113 * c232 + c115 * c230;
            const double c234 = std::pow(c111, 5);
            const double c235 = 6 * c234 * c227;
            const double c236 = 1.358 * c227 + 2.924 * c228 + ( -8.812 * ( c116 * c228 + c112 * c233) )  / 2 - 1.39 * c235 + ( 9.142 * ( c116 * c235 + c117 * c233) )  / 2;
            const double c237 = c1 * std::pow(rhob, c119);
            const double c238 = attenuation(1, c21);
            const double c239 = std::pow(c20, -2);
            const double c240 = 3.8977770897207539 * c3 * std::pow(rhob, c123);
            const double c241 = 0.15 * (  - c239 * c240) ;
            const double c242 = c238 * c241;
            const double c243 = c22 * c237 + c19 * c242;
            const double c244 = c8 * std::pow(rhob, c128);
            const double c245 = gammabb * c244;
            const double c246 = std::pow(c26, -2);
            const double c247 = 0.004 * c245;
            const double c248 =  - c246 * c247;
            const double c249 = std::pow(c30, -2);
            const double c250 = c13 * std::pow(rhob, c135);
            const double c251 = taub * c250;
            const double c252 = 9.1155997446911939 * (  - c249 * c251) ;
            const double c253 = 0.004028 * ( c27 * c245 + c25 * c248)  + 0.259 * c252;
            const double c254 = c3 * std::pow(c53, c123);
            const double c255 = std::pow(c52, 2);
            const double c256 = c141 / c255;
            const double c257 = c254 * c256;
            const double c258 = ( 0.20548 * c257)  / 4.;
            const double c259 = c257 / 4.;
            const double c260 = 2 * c57;
            const double c261 = c259 / c260;
            const double c262 = c39 * std::pow(c56, c149);
            const double c263 = 0.0310907 * ( 0.141189e2 * c261 + ( 6.1977 * c257)  / 4. + 3.3662 * c262 * c259 + 0.62517 * 2 * c56 * c259) ;
            const double c264 =  - c263;
            const double c265 = std::pow(c58, 2);
            const double c266 = c264 / c265;
            const double c267 = c59 + 1;
            const double c268 = c266 / c267;
            const double c269 = 0.0310907 * ( c60 * c258 + c55 * c268) ;
            const double c270 = c61 + rhob * c269;
            const double c271 = std::pow(c63, -2);
            const double c272 = 0.2 * c245;
            const double c273 =  - c271 * c272;
            const double c274 = 0.2 * ( c64 * c245 + c25 * c273) ;
            const double c275 = std::pow(c31, 3);
            const double c276 = 4 * c275 * c252;
            const double c277 = std::pow(c65, 2);
            const double c278 = 3 * c277 * c274;
            const double c279 =  - 1.437 * 4 * c68 * c274 - 4.535 * c252 - 3.39 * 2 * c31 * c252 + 4.278 * ( c68 * c276 + c67 * c278) ;
            const double c280 = -2 * rhoa;
            const double c281 = c280 / c169;
            const double c282 = 2 * rhoa;
            const double c283 = c282 / c169;
            const double c284 = c72 * c281 + c71 * c283;
            const double c285 = 2 * c74 * c281;
            const double c286 = c76 * c284 + c73 * c285;
            const double c287 = -1.9999999999999998 * rhoa;
            const double c288 = c287 / c169;
            const double c289 = 1.9999999999999998 * rhoa;
            const double c290 = c289 / c169;
            const double c291 = c195 * c288 + c198 * c290;
            const double c292 = 0.0337738 * ( c194 + c89 * c291) ;
            const double c293 = 4 * c211 * c281;
            const double c294 = c221 + c106 * c291;
            const double c295 = ( c93 * c286 + c77 * c292)  / c95 - c210 + ( c107 * c293 + c101 * c294)  / c108;
            const double c296 = c109 + c70 * c295 + c270;
            const double c297 = c15 * std::pow(4.5577998723455969 * ( c29 + c15)  + 2 * c29 * c15, -1);
            const double c298 = std::pow(c297, 2);
            const double c299 =  - 18.2311994893823879 * c298 * c251;
            const double c300 = 2 * c111 * c299;
            const double c301 = 0.006 * c245;
            const double c302 = c301 / 2;
            const double c303 =  - c229 * c302;
            const double c304 = c113 * c303 + c115 * c301;
            const double c305 = 6 * c234 * c299;
            const double c306 = 1.358 * c299 + 2.924 * c300 + ( -8.812 * ( c116 * c300 + c112 * c304) )  / 2 - 1.39 * c305 + ( 9.142 * ( c116 * c305 + c117 * c304) )  / 2;
            const double c307 = 0.004 * c9;
            const double c308 =  - c131 * c307;
            const double c309 = 0.004028 * ( c12 * c9 + c10 * c308) ;
            const double c310 = 0.2 * c9;
            const double c311 =  - c159 * c310;
            const double c312 = 0.2 * ( c46 * c9 + c10 * c311) ;
            const double c313 = 3 * c165 * c312;
            const double c314 =  - 1.437 * 4 * c50 * c312 + 4.278 * c49 * c313;
            const double c315 = 0.006 * c9;
            const double c316 = c315 / 2;
            const double c317 =  - c229 * c316;
            const double c318 = c113 * c317 + c115 * c315;
            const double c319 = ( -8.812 * c112 * c318)  / 2 + ( 9.142 * c117 * c318)  / 2;
            const double c320 = 0.004 * c24;
            const double c321 =  - c246 * c320;
            const double c322 = 0.004028 * ( c27 * c24 + c25 * c321) ;
            const double c323 = 0.2 * c24;
            const double c324 =  - c271 * c323;
            const double c325 = 0.2 * ( c64 * c24 + c25 * c324) ;
            const double c326 = 3 * c277 * c325;
            const double c327 =  - 1.437 * 4 * c68 * c325 + 4.278 * c67 * c326;
            const double c328 = 0.006 * c24;
            const double c329 = c328 / 2;
            const double c330 =  - c229 * c329;
            const double c331 = c113 * c330 + c115 * c328;
            const double c332 = ( -8.812 * c112 * c331)  / 2 + ( 9.142 * c117 * c331)  / 2;
            const double c333 = 9.1155997446911939 * (  - c134 * c14) ;
            const double c334 = 0.259 * c333;
            const double c335 = 4 * c163 * c333;
            const double c336 =  - 4.535 * c333 - 3.39 * 2 * c17 * c333 + 4.278 * c50 * c335;
            const double c337 =  - 18.2311994893823879 * c226 * c14;
            const double c338 = 2 * c111 * c337;
            const double c339 = 6 * c234 * c337;
            const double c340 = 1.358 * c337 + 2.924 * c338 + ( -8.812 * c116 * c338)  / 2 - 1.39 * c339 + ( 9.142 * c116 * c339)  / 2;
            const double c341 = 9.1155997446911939 * (  - c249 * c28) ;
            const double c342 = 0.259 * c341;
            const double c343 = 4 * c275 * c341;
            const double c344 =  - 4.535 * c341 - 3.39 * 2 * c31 * c341 + 4.278 * c68 * c343;
            const double c345 =  - 18.2311994893823879 * c298 * c28;
            const double c346 = 2 * c111 * c345;
            const double c347 = 6 * c234 * c345;
            const double c348 = 1.358 * c345 + 2.924 * c346 + ( -8.812 * c116 * c346)  / 2 - 1.39 * c347 + ( 9.142 * c116 * c347)  / 2;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c18 * c127 + c7 * c139)  : 0.) + (rhoa >= eps ?  - ( c51 * c158 + c44 * c167)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c118 * c224 + c110 * c236 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c32 * c243 + c23 * c253)  : 0.) + (rhob >= eps ?  - ( c69 * c270 + c62 * c279)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c118 * c296 + c110 * c306 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c7 * c309 : 0.) + (rhoa >= eps ?  - c44 * c314 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c319 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c23 * c322 : 0.) + (rhob >= eps ?  - c62 * c327 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c332 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c7 * c334 : 0.) + (rhoa >= eps ?  - c44 * c336 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c340 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c23 * c342 : 0.) + (rhob >= eps ?  - c62 * c344 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c348 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c349 = c119 - 1;
            const double c350 = c123 - 1;
            const double c351 = c128 - 1;
            const double c352 = gammaaa * c8 * c128 * std::pow(rhoa, c351);
            const double c353 = std::pow(c11, -3);
            const double c354 = std::pow(c16, -3);
            const double c355 = c135 - 1;
            const double c356 = taua * c13 * c135 * std::pow(rhoa, c355);
            const double c357 = 9.1155997446911939 * (  - ( c137 * -2 * c354 * c137 + c134 * c356) ) ;
            const double c358 = c143 * c3 * c123 * std::pow(c34, c350) * c143 + c140 * (  - 2 * c33 * Pi * c141)  / std::pow(c142, 2);
            const double c359 = c358 / 4.;
            const double c360 = c149 - 1;
            const double c361 = c157 + c157 + rhoa * 0.0310907 * ( c145 * c156 + c42 * ( 0.20548 * c358)  / 4. + c156 * c145 + c36 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c359 / c147 - ( 2 * c148 * c146)  / std::pow(c147, 2))  + ( 6.1977 * c358)  / 4. + 3.3662 * ( c146 * c39 * c149 * std::pow(c37, c360) * c146 + c150 * c359)  + 0.62517 * 2 * ( std::pow(c146, 2) + c37 * c359) ) )  / c153 - ( 2 * c40 * c151 * c152)  / std::pow(c153, 2))  / c155 - std::pow(c154, 2) / std::pow(c155, 2)) ) ;
            const double c362 = std::pow(c45, -3);
            const double c363 = 0.2 * ( c130 * c161 + c46 * c352 + c161 * c130 + c10 * (  - ( c160 * -2 * c362 * c160 + c159 * 0.2 * c352) ) ) ;
            const double c364 = 2 * c70;
            const double c365 = c364 * c168;
            const double c366 = std::pow(c169, 2);
            const double c367 = (  - c365)  / c366;
            const double c368 = c364 * c171;
            const double c369 = c178 * c3 * c123 * std::pow(c79, c350) * c178 + c176 * (  - 2 * c78 * Pi * c141)  / std::pow(c177, 2);
            const double c370 = c369 / 4.;
            const double c371 = c370 / c182 - ( 2 * c183 * c181)  / std::pow(c182, 2);
            const double c372 = c181 * c39 * c149 * std::pow(c82, c360) * c181 + c184 * c370;
            const double c373 = 2 * ( std::pow(c181, 2) + c82 * c370) ;
            const double c374 = c92 * ( c180 * c192 + c88 * ( 0.11125 * c369)  / 4. + c192 * c180 + c81 * ( ( (  - 0.0337738 * ( 10.357 * c371 + ( 3.6231 * c369)  / 4. + 0.88026 * c372 + 0.49671 * c373) )  / c189 - ( 2 * c86 * c187 * c188)  / std::pow(c189, 2))  / c191 - std::pow(c190, 2) / std::pow(c191, 2)) ) ;
            const double c375 = c201 * c193;
            const double c376 = c119 * std::pow(c90, c349);
            const double c377 = c364 * c196;
            const double c378 = c119 * std::pow(c91, c349);
            const double c379 = c364 * c199;
            const double c380 = c197 * c1 * c376 * c197 + c195 * (  - c377)  / c366 + c200 * c1 * c378 * c200 + c198 * (  - c379)  / c366;
            const double c381 = 0.0621814 * ( c203 * c209 + c99 * ( 0.2137 * c369)  / 4. + c209 * c203 + c96 * ( ( (  - 0.0621814 * ( 7.5957 * c371 + ( 3.5876 * c369)  / 4. + 1.6382 * c372 + 0.49294 * c373) )  / c206 - ( 2 * c97 * c204 * c205)  / std::pow(c206, 2))  / c208 - std::pow(c207, 2) / std::pow(c208, 2)) ) ;
            const double c382 = c92 * ( c381 - 0.0310907 * ( c213 * c219 + c105 * ( 0.20548 * c369)  / 4. + c219 * c213 + c102 * ( ( (  - 0.0310907 * ( 0.141189e2 * c371 + ( 6.1977 * c369)  / 4. + 3.3662 * c372 + 0.62517 * c373) )  / c216 - ( 2 * c103 * c214 * c215)  / std::pow(c216, 2))  / c218 - std::pow(c217, 2) / std::pow(c218, 2)) ) ) ;
            const double c383 = c201 * c220;
            const double c384 = std::pow(4.5577998723455969 * ( c15 + c29)  + 2 * c15 * c29, -2);
            const double c385 = ( 0. - c29 * ( 2 * c29 + 4.5577998723455969) )  * c384;
            const double c386 =  - 18.2311994893823879 * ( c137 * 2 * c225 * c385 * c137 + c226 * c356) ;
            const double c387 = 2 * ( std::pow(c227, 2) + c111 * c386) ;
            const double c388 = std::pow(c114, -3);
            const double c389 = 0.006 * c352;
            const double c390 = c232 * c230 + c113 * (  - ( c231 * -2 * c388 * c231 + c229 * c389 / 2) )  + c230 * c232 + c115 * c389;
            const double c391 = std::pow(c111, 4);
            const double c392 = 6 * ( c227 * 5 * c391 * c227 + c234 * c386) ;
            const double c393 = 2 / c169;
            const double c394 = c393 - c365 / c366;
            const double c395 = c193 * c291 + c374;
            const double c396 = c1 * c376 * c288;
            const double c397 = 1.9999999999999998 / c169;
            const double c398 = c1 * c378 * c290;
            const double c399 = c197 * c396 + c195 * ( c397 - c377 / c366)  + c200 * c398 + c198 * (  - ( c397 + c379 / c366) ) ;
            const double c400 = 3 * c75 * c281;
            const double c401 = c220 * c291 + c382;
            const double c402 = c15 * c384;
            const double c403 =  - 18.2311994893823879 * c137 * 2 * c225 * 4.5577998723455969 * c402 * c251;
            const double c404 = 2 * ( c227 * c299 + c111 * c403) ;
            const double c405 = -2 * c388 * c302;
            const double c406 = c232 * c301 + c113 * (  - c231 * c405)  + c230 * c303;
            const double c407 = 5 * c391 * c299;
            const double c408 = 6 * ( c227 * c407 + c234 * c403) ;
            const double c409 = -2 * c353 * c307;
            const double c410 = -2 * c362 * c310;
            const double c411 = 0.2 * ( c130 * c311 + c46 * c129 + c161 * c9 + c10 * (  - ( c160 * c410 + c159 * 0.2 * c129) ) ) ;
            const double c412 = 2 * c47 * c312;
            const double c413 = -2 * c388 * c316;
            const double c414 = 0.006 * c129;
            const double c415 = c232 * c315 + c113 * (  - ( c231 * c413 + c229 * c414 / 2) )  + c230 * c317 + c115 * c414;
            const double c416 = -2 * c388 * c329;
            const double c417 = c232 * c328 + c113 * (  - c231 * c416)  + c230 * c330;
            const double c418 = -2 * c354 * c14;
            const double c419 = 9.1155997446911939 * (  - ( c137 * c418 + c134 * c136) ) ;
            const double c420 = 3 * c48 * c333;
            const double c421 = 2 * c225 * c385 * c14;
            const double c422 =  - 18.2311994893823879 * ( c137 * c421 + c226 * c136) ;
            const double c423 = 2 * ( c227 * c337 + c111 * c422) ;
            const double c424 = 5 * c391 * c337;
            const double c425 = 6 * ( c227 * c424 + c234 * c422) ;
            const double c426 = 2 * c225 * 4.5577998723455969 * c402 * c28;
            const double c427 =  - 18.2311994893823879 * c137 * c426;
            const double c428 = 2 * ( c227 * c345 + c111 * c427) ;
            const double c429 = 5 * c391 * c345;
            const double c430 = 6 * ( c227 * c429 + c234 * c427) ;
            const double c431 = gammabb * c8 * c128 * std::pow(rhob, c351);
            const double c432 = std::pow(c26, -3);
            const double c433 = std::pow(c30, -3);
            const double c434 = taub * c13 * c135 * std::pow(rhob, c355);
            const double c435 = 9.1155997446911939 * (  - ( c251 * -2 * c433 * c251 + c249 * c434) ) ;
            const double c436 = c256 * c3 * c123 * std::pow(c53, c350) * c256 + c254 * (  - 2 * c52 * Pi * c141)  / std::pow(c255, 2);
            const double c437 = c436 / 4.;
            const double c438 = c269 + c269 + rhob * 0.0310907 * ( c258 * c268 + c60 * ( 0.20548 * c436)  / 4. + c268 * c258 + c55 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c437 / c260 - ( 2 * c261 * c259)  / std::pow(c260, 2))  + ( 6.1977 * c436)  / 4. + 3.3662 * ( c259 * c39 * c149 * std::pow(c56, c360) * c259 + c262 * c437)  + 0.62517 * 2 * ( std::pow(c259, 2) + c56 * c437) ) )  / c265 - ( 2 * c58 * c263 * c264)  / std::pow(c265, 2))  / c267 - std::pow(c266, 2) / std::pow(c267, 2)) ) ;
            const double c439 = std::pow(c63, -3);
            const double c440 = 0.2 * ( c245 * c273 + c64 * c431 + c273 * c245 + c25 * (  - ( c272 * -2 * c439 * c272 + c271 * 0.2 * c431) ) ) ;
            const double c441 = (  - c364 * c280)  / c366;
            const double c442 = c288 * c396 + c195 * (  - c364 * c287)  / c366 + c290 * c398 + c198 * (  - c364 * c289)  / c366;
            const double c443 = std::pow(4.5577998723455969 * ( c29 + c15)  + 2 * c29 * c15, -2);
            const double c444 = ( 0. - c15 * ( 2 * c15 + 4.5577998723455969) )  * c443;
            const double c445 =  - 18.2311994893823879 * ( c251 * 2 * c297 * c444 * c251 + c298 * c434) ;
            const double c446 = 2 * ( std::pow(c299, 2) + c111 * c445) ;
            const double c447 = 0.006 * c431;
            const double c448 = c303 * c301 + c113 * (  - ( c302 * c405 + c229 * c447 / 2) )  + c301 * c303 + c115 * c447;
            const double c449 = 6 * ( c299 * c407 + c234 * c445) ;
            const double c450 = c303 * c315 + c113 * (  - c302 * c413)  + c301 * c317;
            const double c451 = -2 * c432 * c320;
            const double c452 = -2 * c439 * c323;
            const double c453 = 0.2 * ( c245 * c324 + c64 * c244 + c273 * c24 + c25 * (  - ( c272 * c452 + c271 * 0.2 * c244) ) ) ;
            const double c454 = 2 * c65 * c325;
            const double c455 = 0.006 * c244;
            const double c456 = c303 * c328 + c113 * (  - ( c302 * c416 + c229 * c455 / 2) )  + c301 * c330 + c115 * c455;
            const double c457 =  - 18.2311994893823879 * c251 * 2 * c297 * 4.5577998723455969 * c29 * c443 * c14;
            const double c458 = 2 * ( c299 * c337 + c111 * c457) ;
            const double c459 = 6 * ( c299 * c424 + c234 * c457) ;
            const double c460 = -2 * c433 * c28;
            const double c461 = 9.1155997446911939 * (  - ( c251 * c460 + c249 * c250) ) ;
            const double c462 = 3 * c66 * c341;
            const double c463 = 2 * c297 * c444 * c28;
            const double c464 =  - 18.2311994893823879 * ( c251 * c463 + c298 * c250) ;
            const double c465 = 2 * ( c299 * c345 + c111 * c464) ;
            const double c466 = 6 * ( c299 * c429 + c234 * c464) ;
            const double c467 = 0.2 * ( c9 * c311 + c311 * c9 + c10 * (  - c310 * c410) ) ;
            const double c468 = c317 * c315 + c113 * (  - c316 * c413)  + c315 * c317;
            const double c469 = c317 * c328 + c113 * (  - c316 * c416)  + c315 * c330;
            const double c470 = 0.2 * ( c24 * c324 + c324 * c24 + c25 * (  - c323 * c452) ) ;
            const double c471 = c330 * c328 + c113 * (  - c329 * c416)  + c328 * c330;
            const double c472 = 9.1155997446911939 * (  - c14 * c418) ;
            const double c473 =  - 18.2311994893823879 * c14 * c421;
            const double c474 = 2 * ( std::pow(c337, 2) + c111 * c473) ;
            const double c475 = 6 * ( c337 * c424 + c234 * c473) ;
            const double c476 =  - 18.2311994893823879 * c14 * c426;
            const double c477 = 2 * ( c337 * c345 + c111 * c476) ;
            const double c478 = 6 * ( c337 * c429 + c234 * c476) ;
            const double c479 = 9.1155997446911939 * (  - c28 * c460) ;
            const double c480 =  - 18.2311994893823879 * c28 * c463;
            const double c481 = 2 * ( std::pow(c345, 2) + c111 * c480) ;
            const double c482 = 6 * ( c345 * c429 + c234 * c480) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c127 * c139 + c18 * ( c120 * c126 + c6 * c1 * c119 * std::pow(rhoa, c349) + c126 * c120 + c2 * ( c125 * attenuation(2, c5) * c125 + c121 * 0.15 * (  - ( c124 * -2 * std::pow(c4, -3) * c124 + c122 * 3.8977770897207539 * c3 * c123 * std::pow(rhoa, c350)) ) ) )  + c139 * c127 + c7 * ( 0.004028 * ( c130 * c133 + c12 * c352 + c133 * c130 + c10 * (  - ( c132 * -2 * c353 * c132 + c131 * 0.004 * c352) ) )  + 0.259 * c357) )  : 0.) + (rhoa >= eps ?  - ( c158 * c167 + c51 * c361 + c167 * c158 + c44 * (  - 1.437 * 4 * ( c162 * c166 + c50 * c363)  - 4.535 * c357 - 3.39 * 2 * ( std::pow(c138, 2) + c17 * c357)  + 4.278 * ( c164 * c166 + c50 * 4 * ( c138 * 3 * c48 * c138 + c163 * c357)  + c166 * c164 + c49 * 3 * ( c162 * 2 * c47 * c162 + c165 * c363) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c224 * c236 + c118 * ( c223 + c223 + c70 * ( ( c175 * c202 + c93 * ( c173 * c174 + c76 * ( c170 * c172 + c72 * c367 + c172 * c170 + c71 * (  - c368)  / c366)  + c174 * c173 + c73 * 2 * ( std::pow(c170, 2) + c74 * c367) )  + c202 * c175 + c77 * 0.0337738 * ( c193 * c201 + c374 + c375 + c89 * c380) )  / c95 - c381 + ( c212 * c222 + c107 * 4 * ( c170 * 3 * c75 * c170 + c211 * c367)  + c222 * c212 + c101 * ( c220 * c201 + c382 + c383 + c106 * c380) )  / c108)  + c361)  + c236 * c224 + c110 * ( 1.358 * c386 + 2.924 * c387 + ( -8.812 * ( c228 * c233 + c116 * c387 + c233 * c228 + c112 * c390) )  / 2 - 1.39 * c392 + ( 9.142 * ( c235 * c233 + c116 * c392 + c233 * c235 + c117 * c390) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c224 * c306 + c118 * ( c295 + c223 + c70 * ( ( c175 * c292 + c93 * ( c173 * c285 + c76 * ( c170 * c283 + c72 * c394 + c172 * c281 + c71 * (  - ( c393 + c368 / c366) ) )  + c174 * c284 + c73 * 2 * ( c170 * c281 + c74 * c394) )  + c202 * c286 + c77 * 0.0337738 * ( c395 + c375 + c89 * c399) )  / c95 - c381 + ( c212 * c294 + c107 * 4 * ( c170 * c400 + c211 * c394)  + c222 * c293 + c101 * ( c401 + c383 + c106 * c399) )  / c108) )  + c236 * c296 + c110 * ( 1.358 * c403 + 2.924 * c404 + ( -8.812 * ( c228 * c304 + c116 * c404 + c233 * c300 + c112 * c406) )  / 2 - 1.39 * c408 + ( 9.142 * ( c235 * c304 + c116 * c408 + c233 * c305 + c117 * c406) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c127 * c309 + c7 * 0.004028 * ( c130 * c308 + c12 * c129 + c133 * c9 + c10 * (  - ( c132 * c409 + c131 * 0.004 * c129) ) ) )  : 0.) + (rhoa >= eps ?  - ( c158 * c314 + c44 * (  - 1.437 * 4 * ( c162 * c313 + c50 * c411)  + 4.278 * ( c164 * c313 + c49 * 3 * ( c162 * c412 + c165 * c411) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c224 * c319 + c110 * ( ( -8.812 * ( c228 * c318 + c112 * c415) )  / 2 + ( 9.142 * ( c235 * c318 + c117 * c415) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c224 * c332 + c110 * ( ( -8.812 * ( c228 * c331 + c112 * c417) )  / 2 + ( 9.142 * ( c235 * c331 + c117 * c417) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c127 * c334 + c7 * 0.259 * c419)  : 0.) + (rhoa >= eps ?  - ( c158 * c336 + c44 * (  - 4.535 * c419 - 3.39 * 2 * ( c138 * c333 + c17 * c419)  + 4.278 * ( c50 * 4 * ( c138 * c420 + c163 * c419)  + c166 * c335) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c224 * c340 + c110 * ( 1.358 * c422 + 2.924 * c423 + ( -8.812 * ( c116 * c423 + c233 * c338) )  / 2 - 1.39 * c425 + ( 9.142 * ( c116 * c425 + c233 * c339) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c224 * c348 + c110 * ( 1.358 * c427 + 2.924 * c428 + ( -8.812 * ( c116 * c428 + c233 * c346) )  / 2 - 1.39 * c430 + ( 9.142 * ( c116 * c430 + c233 * c347) )  / 2)  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c243 * c253 + c32 * ( c237 * c242 + c22 * c1 * c119 * std::pow(rhob, c349) + c242 * c237 + c19 * ( c241 * attenuation(2, c21) * c241 + c238 * 0.15 * (  - ( c240 * -2 * std::pow(c20, -3) * c240 + c239 * 3.8977770897207539 * c3 * c123 * std::pow(rhob, c350)) ) ) )  + c253 * c243 + c23 * ( 0.004028 * ( c245 * c248 + c27 * c431 + c248 * c245 + c25 * (  - ( c247 * -2 * c432 * c247 + c246 * 0.004 * c431) ) )  + 0.259 * c435) )  : 0.) + (rhob >= eps ?  - ( c270 * c279 + c69 * c438 + c279 * c270 + c62 * (  - 1.437 * 4 * ( c274 * c278 + c68 * c440)  - 4.535 * c435 - 3.39 * 2 * ( std::pow(c252, 2) + c31 * c435)  + 4.278 * ( c276 * c278 + c68 * 4 * ( c252 * 3 * c66 * c252 + c275 * c435)  + c278 * c276 + c67 * 3 * ( c274 * 2 * c65 * c274 + c277 * c440) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c296 * c306 + c118 * ( c295 + c295 + c70 * ( ( c286 * c292 + c93 * ( c284 * c285 + c76 * ( c281 * c283 + c72 * c441 + c283 * c281 + c71 * (  - c364 * c282)  / c366)  + c285 * c284 + c73 * 2 * ( std::pow(c281, 2) + c74 * c441) )  + c292 * c286 + c77 * 0.0337738 * ( c395 + c291 * c193 + c89 * c442) )  / c95 - c381 + ( c293 * c294 + c107 * 4 * ( c281 * c400 + c211 * c441)  + c294 * c293 + c101 * ( c401 + c291 * c220 + c106 * c442) )  / c108)  + c438)  + c306 * c296 + c110 * ( 1.358 * c445 + 2.924 * c446 + ( -8.812 * ( c300 * c304 + c116 * c446 + c304 * c300 + c112 * c448) )  / 2 - 1.39 * c449 + ( 9.142 * ( c305 * c304 + c116 * c449 + c304 * c305 + c117 * c448) )  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c296 * c319 + c110 * ( ( -8.812 * ( c300 * c318 + c112 * c450) )  / 2 + ( 9.142 * ( c305 * c318 + c117 * c450) )  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c243 * c322 + c23 * 0.004028 * ( c245 * c321 + c27 * c244 + c248 * c24 + c25 * (  - ( c247 * c451 + c246 * 0.004 * c244) ) ) )  : 0.) + (rhob >= eps ?  - ( c270 * c327 + c62 * (  - 1.437 * 4 * ( c274 * c326 + c68 * c453)  + 4.278 * ( c276 * c326 + c67 * 3 * ( c274 * c454 + c277 * c453) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c296 * c332 + c110 * ( ( -8.812 * ( c300 * c331 + c112 * c456) )  / 2 + ( 9.142 * ( c305 * c331 + c117 * c456) )  / 2)  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c296 * c340 + c110 * ( 1.358 * c457 + 2.924 * c458 + ( -8.812 * ( c116 * c458 + c304 * c338) )  / 2 - 1.39 * c459 + ( 9.142 * ( c116 * c459 + c304 * c339) )  / 2)  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c243 * c342 + c23 * 0.259 * c461)  : 0.) + (rhob >= eps ?  - ( c270 * c344 + c62 * (  - 4.535 * c461 - 3.39 * 2 * ( c252 * c341 + c31 * c461)  + 4.278 * ( c68 * 4 * ( c252 * c462 + c275 * c461)  + c278 * c343) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c296 * c348 + c110 * ( 1.358 * c464 + 2.924 * c465 + ( -8.812 * ( c116 * c465 + c304 * c346) )  / 2 - 1.39 * c466 + ( 9.142 * ( c116 * c466 + c304 * c347) )  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c7 * 0.004028 * ( c9 * c308 + c308 * c9 + c10 * (  - c307 * c409) )  : 0.) + (rhoa >= eps ?  - c44 * (  - 1.437 * 4 * ( c312 * c313 + c50 * c467)  + 4.278 * c49 * 3 * ( c312 * c412 + c165 * c467) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( ( -8.812 * c112 * c468)  / 2 + ( 9.142 * c117 * c468)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c110 * ( ( -8.812 * c112 * c469)  / 2 + ( 9.142 * c117 * c469)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ?  - c44 * 4.278 * c313 * c335 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( ( -8.812 * c318 * c338)  / 2 + ( 9.142 * c318 * c339)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c110 * ( ( -8.812 * c318 * c346)  / 2 + ( 9.142 * c318 * c347)  / 2)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c23 * 0.004028 * ( c24 * c321 + c321 * c24 + c25 * (  - c320 * c451) )  : 0.) + (rhob >= eps ?  - c62 * (  - 1.437 * 4 * ( c325 * c326 + c68 * c470)  + 4.278 * c67 * 3 * ( c325 * c454 + c277 * c470) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( ( -8.812 * c112 * c471)  / 2 + ( 9.142 * c117 * c471)  / 2)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c110 * ( ( -8.812 * c331 * c338)  / 2 + ( 9.142 * c331 * c339)  / 2)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ?  - c62 * 4.278 * c326 * c343 : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( ( -8.812 * c331 * c346)  / 2 + ( 9.142 * c331 * c347)  / 2)  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c7 * 0.259 * c472 : 0.) + (rhoa >= eps ?  - c44 * (  - 4.535 * c472 - 3.39 * 2 * ( std::pow(c333, 2) + c17 * c472)  + 4.278 * c50 * 4 * ( c333 * c420 + c163 * c472) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( 1.358 * c473 + 2.924 * c474 + ( -8.812 * c116 * c474)  / 2 - 1.39 * c475 + ( 9.142 * c116 * c475)  / 2)  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c110 * ( 1.358 * c476 + 2.924 * c477 + ( -8.812 * c116 * c477)  / 2 - 1.39 * c478 + ( 9.142 * c116 * c478)  / 2)  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c23 * 0.259 * c479 : 0.) + (rhob >= eps ?  - c62 * (  - 4.535 * c479 - 3.39 * 2 * ( std::pow(c341, 2) + c31 * c479)  + 4.278 * c68 * 4 * ( c341 * c462 + c275 * c479) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * ( 1.358 * c480 + 2.924 * c481 + ( -8.812 * c116 * c481)  / 2 - 1.39 * c482 + ( 9.142 * c116 * c482)  / 2)  : 0.) : 0.);


            return result;
        }
    }
}

