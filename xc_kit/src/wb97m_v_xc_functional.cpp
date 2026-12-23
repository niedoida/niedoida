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
            const double c16 = 4.5577998723455969 - c15;
            const double c17 = c15 + 4.5577998723455969;
            const double c18 = std::pow(c17, -1);
            const double c19 = c16 * c18;
            const double c20 = 0.004028 * c10 * c12 + 0.259 * c19 + 0.85;
            const double c21 = std::pow(rhob, c1);
            const double c22 = 3.8977770897207539 * std::pow(rhob, c3);
            const double c23 = 0.15 * std::pow(c22, -1);
            const double c24 = attenuation(0, c23);
            const double c25 = c21 * c24;
            const double c26 = std::pow(rhob, c8);
            const double c27 = gammabb * c26;
            const double c28 = 0.004 * c27 + 1;
            const double c29 = std::pow(c28, -1);
            const double c30 = std::pow(rhob, c13);
            const double c31 = taub * c30;
            const double c32 = 4.5577998723455969 - c31;
            const double c33 = c31 + 4.5577998723455969;
            const double c34 = std::pow(c33, -1);
            const double c35 = c32 * c34;
            const double c36 = 0.004028 * c27 * c29 + 0.259 * c35 + 0.85;
            const double c37 = Pi * rhoa;
            const double c38 = 48. / c37;
            const double c39 = std::pow(c38, c3);
            const double c40 = ( 0.20548 * c39)  / 4. + 1;
            const double c41 = c39 / 4.;
            const double c42 = std::sqrt(c41);
            const double c43 = 3. / 2.;
            const double c44 = 0.0310907 * ( 14.1189 * c42 + ( 6.1977 * c39)  / 4. + 3.3662 * std::pow(c41, c43) + 0.62517 * std::pow(c41, 2)) ;
            const double c45 = 1. / c44;
            const double c46 = std::log1p(c45);
            const double c47 = 0.0310907 * c40 * c46;
            const double c48 = rhoa * c47;
            const double c49 = 0.2 * c10 + 1;
            const double c50 = std::pow(c49, -1);
            const double c51 = 0.2 * c10 * c50;
            const double c52 = std::pow(c19, 2);
            const double c53 = std::pow(c19, 4);
            const double c54 = std::pow(c51, 3);
            const double c55 = 0.443 - 1.437 * std::pow(c51, 4) - 4.535 * c19 - 3.39 * c52 + 4.278 * c53 * c54;
            const double c56 = Pi * rhob;
            const double c57 = 48. / c56;
            const double c58 = std::pow(c57, c3);
            const double c59 = ( 0.20548 * c58)  / 4. + 1;
            const double c60 = c58 / 4.;
            const double c61 = std::sqrt(c60);
            const double c62 = 0.0310907 * ( 14.1189 * c61 + ( 6.1977 * c58)  / 4. + 3.3662 * std::pow(c60, c43) + 0.62517 * std::pow(c60, 2)) ;
            const double c63 = 1. / c62;
            const double c64 = std::log1p(c63);
            const double c65 = 0.0310907 * c59 * c64;
            const double c66 = rhob * c65;
            const double c67 = 0.2 * c27 + 1;
            const double c68 = std::pow(c67, -1);
            const double c69 = 0.2 * c27 * c68;
            const double c70 = std::pow(c35, 2);
            const double c71 = std::pow(c35, 4);
            const double c72 = std::pow(c69, 3);
            const double c73 = 0.443 - 1.437 * std::pow(c69, 4) - 4.535 * c35 - 3.39 * c70 + 4.278 * c71 * c72;
            const double c74 = rhoa + rhob;
            const double c75 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c76 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c77 = c75 * c76;
            const double c78 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c79 = std::pow(c78, 2);
            const double c80 = c79 + 1;
            const double c81 = c77 * c80;
            const double c82 = Pi * c74;
            const double c83 = 48. / c82;
            const double c84 = std::pow(c83, c3);
            const double c85 = ( 0.11125 * c84)  / 4. + 1;
            const double c86 = c84 / 4.;
            const double c87 = std::sqrt(c86);
            const double c88 = std::pow(c86, c43);
            const double c89 = std::pow(c86, 2);
            const double c90 = 0.0337738 * ( 10.357 * c87 + ( 3.6231 * c84)  / 4. + 0.88026 * c88 + 0.49671 * c89) ;
            const double c91 = 1. / c90;
            const double c92 = std::log1p(c91);
            const double c93 = c85 * c92;
            const double c94 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c95 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c96 = std::pow(c94, c1) + std::pow(c95, c1) - 2.;
            const double c97 = 0.0337738 * c93 * c96;
            const double c98 = std::pow(2., c3) - 1.;
            const double c99 = 3.4198418683227306 * c98;
            const double c100 = ( 0.21370 * c84)  / 4. + 1;
            const double c101 = 0.0621814 * ( 7.5957 * c87 + ( 3.5876 * c84)  / 4. + 1.6382 * c88 + 0.49294 * c89) ;
            const double c102 = 1. / c101;
            const double c103 = std::log1p(c102);
            const double c104 = 0.0621814 * c100 * c103;
            const double c105 = std::pow(c78, 4);
            const double c106 = ( 0.20548 * c84)  / 4. + 1;
            const double c107 = 0.0310907 * ( 14.1189 * c87 + ( 6.1977 * c84)  / 4. + 3.3662 * c88 + 0.62517 * c89) ;
            const double c108 = 1. / c107;
            const double c109 = std::log1p(c108);
            const double c110 = c104 - 0.0310907 * c106 * c109;
            const double c111 = c110 * c96;
            const double c112 = 2. * c98;
            const double c113 = ( c81 * c97)  / c99 - c104 + ( c105 * c111)  / c112;
            const double c114 = c74 * c113 + c48 + c66;
            const double c115 = 4.5577998723455969 * ( c15 + c31) ;
            const double c116 = 2 * c15 * c31;
            const double c117 = c115 - c116;
            const double c118 = c115 + c116;
            const double c119 = std::pow(c118, -1);
            const double c120 = c117 * c119;
            const double c121 = std::pow(c120, 2);
            const double c122 = 0.006 * ( c10 + c27) ;
            const double c123 = c122 / 2 + 1;
            const double c124 = std::pow(c123, -1);
            const double c125 = c124 * c122;
            const double c126 = std::pow(c120, 6);
            const double c127 = 1.358 * c120 + 2.924 * c121 + ( -8.812 * c121 * c125)  / 2 - 1.39 * c126 + ( 9.142 * c126 * c125)  / 2 + 1.;
            result.e = (rhoa >= eps ? -0.9305257363491 * c7 * c20 : 0.) + (rhob >= eps ? -0.9305257363491 * c25 * c36 : 0.) + (rhoa >= eps ?  - c48 * c55 : 0.) + (rhob >= eps ?  - c66 * c73 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c127 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c128 = c1 - 1;
            const double c129 = c1 * std::pow(rhoa, c128);
            const double c130 = attenuation(1, c5);
            const double c131 = std::pow(c4, -2);
            const double c132 = c3 - 1;
            const double c133 = 3.8977770897207539 * c3 * std::pow(rhoa, c132);
            const double c134 = 0.15 * (  - c131 * c133) ;
            const double c135 = c130 * c134;
            const double c136 = c6 * c129 + c2 * c135;
            const double c137 = c8 - 1;
            const double c138 = c8 * std::pow(rhoa, c137);
            const double c139 = gammaaa * c138;
            const double c140 = std::pow(c11, -2);
            const double c141 = 0.004 * c139;
            const double c142 =  - c140 * c141;
            const double c143 = c13 - 1;
            const double c144 = c13 * std::pow(rhoa, c143);
            const double c145 = taua * c144;
            const double c146 =  - c145;
            const double c147 = std::pow(c17, -2);
            const double c148 =  - c147 * c145;
            const double c149 = c18 * c146 + c16 * c148;
            const double c150 = 0.004028 * ( c12 * c139 + c10 * c142)  + 0.259 * c149;
            const double c151 = c3 * std::pow(c38, c132);
            const double c152 = -48. * Pi;
            const double c153 = std::pow(c37, 2);
            const double c154 = c152 / c153;
            const double c155 = c151 * c154;
            const double c156 = ( 0.20548 * c155)  / 4.;
            const double c157 = c155 / 4.;
            const double c158 = 2 * c42;
            const double c159 = c157 / c158;
            const double c160 = c43 - 1;
            const double c161 = c43 * std::pow(c41, c160);
            const double c162 = 0.0310907 * ( 0.141189e2 * c159 + ( 6.1977 * c155)  / 4. + 3.3662 * c161 * c157 + 0.62517 * 2 * c41 * c157) ;
            const double c163 =  - c162;
            const double c164 = std::pow(c44, 2);
            const double c165 = c163 / c164;
            const double c166 = c45 + 1;
            const double c167 = c165 / c166;
            const double c168 = 0.0310907 * ( c46 * c156 + c40 * c167) ;
            const double c169 = c47 + rhoa * c168;
            const double c170 = std::pow(c49, -2);
            const double c171 = 0.2 * c139;
            const double c172 =  - c170 * c171;
            const double c173 = 0.2 * ( c50 * c139 + c10 * c172) ;
            const double c174 = std::pow(c19, 3);
            const double c175 = 4 * c174 * c149;
            const double c176 = std::pow(c51, 2);
            const double c177 = 3 * c176 * c173;
            const double c178 =  - 1.437 * 4 * c54 * c173 - 4.535 * c149 - 3.39 * 2 * c19 * c149 + 4.278 * ( c54 * c175 + c53 * c177) ;
            const double c179 = 2 * rhob;
            const double c180 = std::pow(c74, 2);
            const double c181 = c179 / c180;
            const double c182 = -2 * rhob;
            const double c183 = c182 / c180;
            const double c184 = c76 * c181 + c75 * c183;
            const double c185 = 2 * c78 * c181;
            const double c186 = c80 * c184 + c77 * c185;
            const double c187 = c3 * std::pow(c83, c132);
            const double c188 = std::pow(c82, 2);
            const double c189 = c152 / c188;
            const double c190 = c187 * c189;
            const double c191 = ( 0.11125 * c190)  / 4.;
            const double c192 = c190 / 4.;
            const double c193 = 2 * c87;
            const double c194 = c192 / c193;
            const double c195 = c43 * std::pow(c86, c160);
            const double c196 = c195 * c192;
            const double c197 = 2 * c86 * c192;
            const double c198 = 0.0337738 * ( 10.357 * c194 + ( 3.6231 * c190)  / 4. + 0.88026 * c196 + 0.49671 * c197) ;
            const double c199 =  - c198;
            const double c200 = std::pow(c90, 2);
            const double c201 = c199 / c200;
            const double c202 = c91 + 1;
            const double c203 = c201 / c202;
            const double c204 = c92 * c191 + c85 * c203;
            const double c205 = c96 * c204;
            const double c206 = c1 * std::pow(c94, c128);
            const double c207 = 1.9999999999999998 * rhob;
            const double c208 = c207 / c180;
            const double c209 = c1 * std::pow(c95, c128);
            const double c210 = -1.9999999999999998 * rhob;
            const double c211 = c210 / c180;
            const double c212 = c206 * c208 + c209 * c211;
            const double c213 = 0.0337738 * ( c205 + c93 * c212) ;
            const double c214 = ( 0.2137 * c190)  / 4.;
            const double c215 = 0.0621814 * ( 7.5957 * c194 + ( 3.5876 * c190)  / 4. + 1.6382 * c196 + 0.49294 * c197) ;
            const double c216 =  - c215;
            const double c217 = std::pow(c101, 2);
            const double c218 = c216 / c217;
            const double c219 = c102 + 1;
            const double c220 = c218 / c219;
            const double c221 = 0.0621814 * ( c103 * c214 + c100 * c220) ;
            const double c222 = std::pow(c78, 3);
            const double c223 = 4 * c222 * c181;
            const double c224 = ( 0.20548 * c190)  / 4.;
            const double c225 = 0.0310907 * ( 0.141189e2 * c194 + ( 6.1977 * c190)  / 4. + 3.3662 * c196 + 0.62517 * c197) ;
            const double c226 =  - c225;
            const double c227 = std::pow(c107, 2);
            const double c228 = c226 / c227;
            const double c229 = c108 + 1;
            const double c230 = c228 / c229;
            const double c231 = c221 - 0.0310907 * ( c109 * c224 + c106 * c230) ;
            const double c232 = c96 * c231;
            const double c233 = c232 + c110 * c212;
            const double c234 = ( c97 * c186 + c81 * c213)  / c99 - c221 + ( c111 * c223 + c105 * c233)  / c112;
            const double c235 = c113 + c74 * c234 + c169;
            const double c236 = 4.5577998723455969 * c145;
            const double c237 = 2 * c31 * c145;
            const double c238 = c236 - c237;
            const double c239 = std::pow(c118, -2);
            const double c240 = c236 + c237;
            const double c241 =  - c239 * c240;
            const double c242 = c119 * c238 + c117 * c241;
            const double c243 = 2 * c120 * c242;
            const double c244 = std::pow(c123, -2);
            const double c245 = 0.006 * c139;
            const double c246 = c245 / 2;
            const double c247 =  - c244 * c246;
            const double c248 = c122 * c247 + c124 * c245;
            const double c249 = std::pow(c120, 5);
            const double c250 = 6 * c249 * c242;
            const double c251 = 1.358 * c242 + 2.924 * c243 + ( -8.812 * ( c125 * c243 + c121 * c248) )  / 2 - 1.39 * c250 + ( 9.142 * ( c125 * c250 + c126 * c248) )  / 2;
            const double c252 = c1 * std::pow(rhob, c128);
            const double c253 = attenuation(1, c23);
            const double c254 = std::pow(c22, -2);
            const double c255 = 3.8977770897207539 * c3 * std::pow(rhob, c132);
            const double c256 = 0.15 * (  - c254 * c255) ;
            const double c257 = c253 * c256;
            const double c258 = c24 * c252 + c21 * c257;
            const double c259 = c8 * std::pow(rhob, c137);
            const double c260 = gammabb * c259;
            const double c261 = std::pow(c28, -2);
            const double c262 = 0.004 * c260;
            const double c263 =  - c261 * c262;
            const double c264 = c13 * std::pow(rhob, c143);
            const double c265 = taub * c264;
            const double c266 =  - c265;
            const double c267 = std::pow(c33, -2);
            const double c268 =  - c267 * c265;
            const double c269 = c34 * c266 + c32 * c268;
            const double c270 = 0.004028 * ( c29 * c260 + c27 * c263)  + 0.259 * c269;
            const double c271 = c3 * std::pow(c57, c132);
            const double c272 = std::pow(c56, 2);
            const double c273 = c152 / c272;
            const double c274 = c271 * c273;
            const double c275 = ( 0.20548 * c274)  / 4.;
            const double c276 = c274 / 4.;
            const double c277 = 2 * c61;
            const double c278 = c276 / c277;
            const double c279 = c43 * std::pow(c60, c160);
            const double c280 = 0.0310907 * ( 0.141189e2 * c278 + ( 6.1977 * c274)  / 4. + 3.3662 * c279 * c276 + 0.62517 * 2 * c60 * c276) ;
            const double c281 =  - c280;
            const double c282 = std::pow(c62, 2);
            const double c283 = c281 / c282;
            const double c284 = c63 + 1;
            const double c285 = c283 / c284;
            const double c286 = 0.0310907 * ( c64 * c275 + c59 * c285) ;
            const double c287 = c65 + rhob * c286;
            const double c288 = std::pow(c67, -2);
            const double c289 = 0.2 * c260;
            const double c290 =  - c288 * c289;
            const double c291 = 0.2 * ( c68 * c260 + c27 * c290) ;
            const double c292 = std::pow(c35, 3);
            const double c293 = 4 * c292 * c269;
            const double c294 = std::pow(c69, 2);
            const double c295 = 3 * c294 * c291;
            const double c296 =  - 1.437 * 4 * c72 * c291 - 4.535 * c269 - 3.39 * 2 * c35 * c269 + 4.278 * ( c72 * c293 + c71 * c295) ;
            const double c297 = -2 * rhoa;
            const double c298 = c297 / c180;
            const double c299 = 2 * rhoa;
            const double c300 = c299 / c180;
            const double c301 = c76 * c298 + c75 * c300;
            const double c302 = 2 * c78 * c298;
            const double c303 = c80 * c301 + c77 * c302;
            const double c304 = -1.9999999999999998 * rhoa;
            const double c305 = c304 / c180;
            const double c306 = 1.9999999999999998 * rhoa;
            const double c307 = c306 / c180;
            const double c308 = c206 * c305 + c209 * c307;
            const double c309 = 0.0337738 * ( c205 + c93 * c308) ;
            const double c310 = 4 * c222 * c298;
            const double c311 = c232 + c110 * c308;
            const double c312 = ( c97 * c303 + c81 * c309)  / c99 - c221 + ( c111 * c310 + c105 * c311)  / c112;
            const double c313 = c113 + c74 * c312 + c287;
            const double c314 = 4.5577998723455969 * c265;
            const double c315 = 2 * c15 * c265;
            const double c316 = c314 - c315;
            const double c317 = c314 + c315;
            const double c318 =  - c239 * c317;
            const double c319 = c119 * c316 + c117 * c318;
            const double c320 = 2 * c120 * c319;
            const double c321 = 0.006 * c260;
            const double c322 = c321 / 2;
            const double c323 =  - c244 * c322;
            const double c324 = c122 * c323 + c124 * c321;
            const double c325 = 6 * c249 * c319;
            const double c326 = 1.358 * c319 + 2.924 * c320 + ( -8.812 * ( c125 * c320 + c121 * c324) )  / 2 - 1.39 * c325 + ( 9.142 * ( c125 * c325 + c126 * c324) )  / 2;
            const double c327 = 0.004 * c9;
            const double c328 =  - c140 * c327;
            const double c329 = 0.004028 * ( c12 * c9 + c10 * c328) ;
            const double c330 = 0.2 * c9;
            const double c331 =  - c170 * c330;
            const double c332 = 0.2 * ( c50 * c9 + c10 * c331) ;
            const double c333 = 3 * c176 * c332;
            const double c334 =  - 1.437 * 4 * c54 * c332 + 4.278 * c53 * c333;
            const double c335 = 0.006 * c9;
            const double c336 = c335 / 2;
            const double c337 =  - c244 * c336;
            const double c338 = c122 * c337 + c124 * c335;
            const double c339 = ( -8.812 * c121 * c338)  / 2 + ( 9.142 * c126 * c338)  / 2;
            const double c340 = 0.004 * c26;
            const double c341 =  - c261 * c340;
            const double c342 = 0.004028 * ( c29 * c26 + c27 * c341) ;
            const double c343 = 0.2 * c26;
            const double c344 =  - c288 * c343;
            const double c345 = 0.2 * ( c68 * c26 + c27 * c344) ;
            const double c346 = 3 * c294 * c345;
            const double c347 =  - 1.437 * 4 * c72 * c345 + 4.278 * c71 * c346;
            const double c348 = 0.006 * c26;
            const double c349 = c348 / 2;
            const double c350 =  - c244 * c349;
            const double c351 = c122 * c350 + c124 * c348;
            const double c352 = ( -8.812 * c121 * c351)  / 2 + ( 9.142 * c126 * c351)  / 2;
            const double c353 =  - c14;
            const double c354 =  - c147 * c14;
            const double c355 = c18 * c353 + c16 * c354;
            const double c356 = 0.259 * c355;
            const double c357 = 4 * c174 * c355;
            const double c358 =  - 4.535 * c355 - 3.39 * 2 * c19 * c355 + 4.278 * c54 * c357;
            const double c359 = 4.5577998723455969 * c14;
            const double c360 = 2 * c31 * c14;
            const double c361 = c359 - c360;
            const double c362 = c359 + c360;
            const double c363 =  - c239 * c362;
            const double c364 = c119 * c361 + c117 * c363;
            const double c365 = 2 * c120 * c364;
            const double c366 = 6 * c249 * c364;
            const double c367 = 1.358 * c364 + 2.924 * c365 + ( -8.812 * c125 * c365)  / 2 - 1.39 * c366 + ( 9.142 * c125 * c366)  / 2;
            const double c368 =  - c30;
            const double c369 =  - c267 * c30;
            const double c370 = c34 * c368 + c32 * c369;
            const double c371 = 0.259 * c370;
            const double c372 = 4 * c292 * c370;
            const double c373 =  - 4.535 * c370 - 3.39 * 2 * c35 * c370 + 4.278 * c72 * c372;
            const double c374 = 4.5577998723455969 * c30;
            const double c375 = 2 * c15 * c30;
            const double c376 = c374 - c375;
            const double c377 = c374 + c375;
            const double c378 =  - c239 * c377;
            const double c379 = c119 * c376 + c117 * c378;
            const double c380 = 2 * c120 * c379;
            const double c381 = 6 * c249 * c379;
            const double c382 = 1.358 * c379 + 2.924 * c380 + ( -8.812 * c125 * c380)  / 2 - 1.39 * c381 + ( 9.142 * c125 * c381)  / 2;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c20 * c136 + c7 * c150)  : 0.) + (rhoa >= eps ?  - ( c55 * c169 + c48 * c178)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c127 * c235 + c114 * c251 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c36 * c258 + c25 * c270)  : 0.) + (rhob >= eps ?  - ( c73 * c287 + c66 * c296)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c127 * c313 + c114 * c326 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c7 * c329 : 0.) + (rhoa >= eps ?  - c48 * c334 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c339 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c25 * c342 : 0.) + (rhob >= eps ?  - c66 * c347 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c352 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c7 * c356 : 0.) + (rhoa >= eps ?  - c48 * c358 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c367 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c25 * c371 : 0.) + (rhob >= eps ?  - c66 * c373 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c382 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c383 = c128 - 1;
            const double c384 = c132 - 1;
            const double c385 = c137 - 1;
            const double c386 = gammaaa * c8 * c137 * std::pow(rhoa, c385);
            const double c387 = std::pow(c11, -3);
            const double c388 = c143 - 1;
            const double c389 = taua * c13 * c143 * std::pow(rhoa, c388);
            const double c390 = std::pow(c17, -3);
            const double c391 = c146 * c148 + c18 * (  - c389)  + c148 * c146 + c16 * (  - ( c145 * -2 * c390 * c145 + c147 * c389) ) ;
            const double c392 = c154 * c3 * c132 * std::pow(c38, c384) * c154 + c151 * (  - 2 * c37 * Pi * c152)  / std::pow(c153, 2);
            const double c393 = c392 / 4.;
            const double c394 = c160 - 1;
            const double c395 = c168 + c168 + rhoa * 0.0310907 * ( c156 * c167 + c46 * ( 0.20548 * c392)  / 4. + c167 * c156 + c40 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c393 / c158 - ( 2 * c159 * c157)  / std::pow(c158, 2))  + ( 6.1977 * c392)  / 4. + 3.3662 * ( c157 * c43 * c160 * std::pow(c41, c394) * c157 + c161 * c393)  + 0.62517 * 2 * ( std::pow(c157, 2) + c41 * c393) ) )  / c164 - ( 2 * c44 * c162 * c163)  / std::pow(c164, 2))  / c166 - std::pow(c165, 2) / std::pow(c166, 2)) ) ;
            const double c396 = std::pow(c49, -3);
            const double c397 = 0.2 * ( c139 * c172 + c50 * c386 + c172 * c139 + c10 * (  - ( c171 * -2 * c396 * c171 + c170 * 0.2 * c386) ) ) ;
            const double c398 = 2 * c74;
            const double c399 = c398 * c179;
            const double c400 = std::pow(c180, 2);
            const double c401 = (  - c399)  / c400;
            const double c402 = c398 * c182;
            const double c403 = c189 * c3 * c132 * std::pow(c83, c384) * c189 + c187 * (  - 2 * c82 * Pi * c152)  / std::pow(c188, 2);
            const double c404 = c403 / 4.;
            const double c405 = c404 / c193 - ( 2 * c194 * c192)  / std::pow(c193, 2);
            const double c406 = c192 * c43 * c160 * std::pow(c86, c394) * c192 + c195 * c404;
            const double c407 = 2 * ( std::pow(c192, 2) + c86 * c404) ;
            const double c408 = c96 * ( c191 * c203 + c92 * ( 0.11125 * c403)  / 4. + c203 * c191 + c85 * ( ( (  - 0.0337738 * ( 10.357 * c405 + ( 3.6231 * c403)  / 4. + 0.88026 * c406 + 0.49671 * c407) )  / c200 - ( 2 * c90 * c198 * c199)  / std::pow(c200, 2))  / c202 - std::pow(c201, 2) / std::pow(c202, 2)) ) ;
            const double c409 = c212 * c204;
            const double c410 = c128 * std::pow(c94, c383);
            const double c411 = c398 * c207;
            const double c412 = c128 * std::pow(c95, c383);
            const double c413 = c398 * c210;
            const double c414 = c208 * c1 * c410 * c208 + c206 * (  - c411)  / c400 + c211 * c1 * c412 * c211 + c209 * (  - c413)  / c400;
            const double c415 = 0.0621814 * ( c214 * c220 + c103 * ( 0.2137 * c403)  / 4. + c220 * c214 + c100 * ( ( (  - 0.0621814 * ( 7.5957 * c405 + ( 3.5876 * c403)  / 4. + 1.6382 * c406 + 0.49294 * c407) )  / c217 - ( 2 * c101 * c215 * c216)  / std::pow(c217, 2))  / c219 - std::pow(c218, 2) / std::pow(c219, 2)) ) ;
            const double c416 = c96 * ( c415 - 0.0310907 * ( c224 * c230 + c109 * ( 0.20548 * c403)  / 4. + c230 * c224 + c106 * ( ( (  - 0.0310907 * ( 0.141189e2 * c405 + ( 6.1977 * c403)  / 4. + 3.3662 * c406 + 0.62517 * c407) )  / c227 - ( 2 * c107 * c225 * c226)  / std::pow(c227, 2))  / c229 - std::pow(c228, 2) / std::pow(c229, 2)) ) ) ;
            const double c417 = c212 * c231;
            const double c418 = 4.5577998723455969 * c389;
            const double c419 = 2 * c31 * c389;
            const double c420 = std::pow(c118, -3);
            const double c421 = c238 * c241 + c119 * ( c418 - c419)  + c241 * c238 + c117 * (  - ( c240 * -2 * c420 * c240 + c239 * ( c418 + c419) ) ) ;
            const double c422 = 2 * ( std::pow(c242, 2) + c120 * c421) ;
            const double c423 = std::pow(c123, -3);
            const double c424 = 0.006 * c386;
            const double c425 = c247 * c245 + c122 * (  - ( c246 * -2 * c423 * c246 + c244 * c424 / 2) )  + c245 * c247 + c124 * c424;
            const double c426 = std::pow(c120, 4);
            const double c427 = 6 * ( c242 * 5 * c426 * c242 + c249 * c421) ;
            const double c428 = 2 / c180;
            const double c429 = c428 - c399 / c400;
            const double c430 = c204 * c308 + c408;
            const double c431 = c1 * c410 * c305;
            const double c432 = 1.9999999999999998 / c180;
            const double c433 = c1 * c412 * c307;
            const double c434 = c208 * c431 + c206 * ( c432 - c411 / c400)  + c211 * c433 + c209 * (  - ( c432 + c413 / c400) ) ;
            const double c435 = 3 * c79 * c298;
            const double c436 = c231 * c308 + c416;
            const double c437 = 2 * c145 * c265;
            const double c438 = -2 * c420 * c317;
            const double c439 = c238 * c318 + c119 * (  - c437)  + c241 * c316 + c117 * (  - ( c240 * c438 + c239 * c437) ) ;
            const double c440 = 2 * ( c242 * c319 + c120 * c439) ;
            const double c441 = -2 * c423 * c322;
            const double c442 = c247 * c321 + c122 * (  - c246 * c441)  + c245 * c323;
            const double c443 = 5 * c426 * c319;
            const double c444 = 6 * ( c242 * c443 + c249 * c439) ;
            const double c445 = -2 * c387 * c327;
            const double c446 = -2 * c396 * c330;
            const double c447 = 0.2 * ( c139 * c331 + c50 * c138 + c172 * c9 + c10 * (  - ( c171 * c446 + c170 * 0.2 * c138) ) ) ;
            const double c448 = 2 * c51 * c332;
            const double c449 = -2 * c423 * c336;
            const double c450 = 0.006 * c138;
            const double c451 = c247 * c335 + c122 * (  - ( c246 * c449 + c244 * c450 / 2) )  + c245 * c337 + c124 * c450;
            const double c452 = -2 * c423 * c349;
            const double c453 = c247 * c348 + c122 * (  - c246 * c452)  + c245 * c350;
            const double c454 = -2 * c390 * c14;
            const double c455 = c146 * c354 + c18 * (  - c144)  + c148 * c353 + c16 * (  - ( c145 * c454 + c147 * c144) ) ;
            const double c456 = 3 * c52 * c355;
            const double c457 = 4.5577998723455969 * c144;
            const double c458 = 2 * c31 * c144;
            const double c459 = -2 * c420 * c362;
            const double c460 = c238 * c363 + c119 * ( c457 - c458)  + c241 * c361 + c117 * (  - ( c240 * c459 + c239 * ( c457 + c458) ) ) ;
            const double c461 = 2 * ( c242 * c364 + c120 * c460) ;
            const double c462 = 5 * c426 * c364;
            const double c463 = 6 * ( c242 * c462 + c249 * c460) ;
            const double c464 = 2 * c145 * c30;
            const double c465 = -2 * c420 * c377;
            const double c466 = c238 * c378 + c119 * (  - c464)  + c241 * c376 + c117 * (  - ( c240 * c465 + c239 * c464) ) ;
            const double c467 = 2 * ( c242 * c379 + c120 * c466) ;
            const double c468 = 5 * c426 * c379;
            const double c469 = 6 * ( c242 * c468 + c249 * c466) ;
            const double c470 = gammabb * c8 * c137 * std::pow(rhob, c385);
            const double c471 = std::pow(c28, -3);
            const double c472 = taub * c13 * c143 * std::pow(rhob, c388);
            const double c473 = std::pow(c33, -3);
            const double c474 = c266 * c268 + c34 * (  - c472)  + c268 * c266 + c32 * (  - ( c265 * -2 * c473 * c265 + c267 * c472) ) ;
            const double c475 = c273 * c3 * c132 * std::pow(c57, c384) * c273 + c271 * (  - 2 * c56 * Pi * c152)  / std::pow(c272, 2);
            const double c476 = c475 / 4.;
            const double c477 = c286 + c286 + rhob * 0.0310907 * ( c275 * c285 + c64 * ( 0.20548 * c475)  / 4. + c285 * c275 + c59 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c476 / c277 - ( 2 * c278 * c276)  / std::pow(c277, 2))  + ( 6.1977 * c475)  / 4. + 3.3662 * ( c276 * c43 * c160 * std::pow(c60, c394) * c276 + c279 * c476)  + 0.62517 * 2 * ( std::pow(c276, 2) + c60 * c476) ) )  / c282 - ( 2 * c62 * c280 * c281)  / std::pow(c282, 2))  / c284 - std::pow(c283, 2) / std::pow(c284, 2)) ) ;
            const double c478 = std::pow(c67, -3);
            const double c479 = 0.2 * ( c260 * c290 + c68 * c470 + c290 * c260 + c27 * (  - ( c289 * -2 * c478 * c289 + c288 * 0.2 * c470) ) ) ;
            const double c480 = (  - c398 * c297)  / c400;
            const double c481 = c305 * c431 + c206 * (  - c398 * c304)  / c400 + c307 * c433 + c209 * (  - c398 * c306)  / c400;
            const double c482 = 4.5577998723455969 * c472;
            const double c483 = 2 * c15 * c472;
            const double c484 = c316 * c318 + c119 * ( c482 - c483)  + c318 * c316 + c117 * (  - ( c317 * c438 + c239 * ( c482 + c483) ) ) ;
            const double c485 = 2 * ( std::pow(c319, 2) + c120 * c484) ;
            const double c486 = 0.006 * c470;
            const double c487 = c323 * c321 + c122 * (  - ( c322 * c441 + c244 * c486 / 2) )  + c321 * c323 + c124 * c486;
            const double c488 = 6 * ( c319 * c443 + c249 * c484) ;
            const double c489 = c323 * c335 + c122 * (  - c322 * c449)  + c321 * c337;
            const double c490 = -2 * c471 * c340;
            const double c491 = -2 * c478 * c343;
            const double c492 = 0.2 * ( c260 * c344 + c68 * c259 + c290 * c26 + c27 * (  - ( c289 * c491 + c288 * 0.2 * c259) ) ) ;
            const double c493 = 2 * c69 * c345;
            const double c494 = 0.006 * c259;
            const double c495 = c323 * c348 + c122 * (  - ( c322 * c452 + c244 * c494 / 2) )  + c321 * c350 + c124 * c494;
            const double c496 = 2 * c265 * c14;
            const double c497 = c316 * c363 + c119 * (  - c496)  + c318 * c361 + c117 * (  - ( c317 * c459 + c239 * c496) ) ;
            const double c498 = 2 * ( c319 * c364 + c120 * c497) ;
            const double c499 = 6 * ( c319 * c462 + c249 * c497) ;
            const double c500 = -2 * c473 * c30;
            const double c501 = c266 * c369 + c34 * (  - c264)  + c268 * c368 + c32 * (  - ( c265 * c500 + c267 * c264) ) ;
            const double c502 = 3 * c70 * c370;
            const double c503 = 4.5577998723455969 * c264;
            const double c504 = 2 * c15 * c264;
            const double c505 = c316 * c378 + c119 * ( c503 - c504)  + c318 * c376 + c117 * (  - ( c317 * c465 + c239 * ( c503 + c504) ) ) ;
            const double c506 = 2 * ( c319 * c379 + c120 * c505) ;
            const double c507 = 6 * ( c319 * c468 + c249 * c505) ;
            const double c508 = 0.2 * ( c9 * c331 + c331 * c9 + c10 * (  - c330 * c446) ) ;
            const double c509 = c337 * c335 + c122 * (  - c336 * c449)  + c335 * c337;
            const double c510 = c337 * c348 + c122 * (  - c336 * c452)  + c335 * c350;
            const double c511 = 0.2 * ( c26 * c344 + c344 * c26 + c27 * (  - c343 * c491) ) ;
            const double c512 = c350 * c348 + c122 * (  - c349 * c452)  + c348 * c350;
            const double c513 = c353 * c354 + c354 * c353 + c16 * (  - c14 * c454) ;
            const double c514 = c361 * c363 + c363 * c361 + c117 * (  - c362 * c459) ;
            const double c515 = 2 * ( std::pow(c364, 2) + c120 * c514) ;
            const double c516 = 6 * ( c364 * c462 + c249 * c514) ;
            const double c517 = 2 * c14 * c30;
            const double c518 = c361 * c378 + c119 * (  - c517)  + c363 * c376 + c117 * (  - ( c362 * c465 + c239 * c517) ) ;
            const double c519 = 2 * ( c364 * c379 + c120 * c518) ;
            const double c520 = 6 * ( c364 * c468 + c249 * c518) ;
            const double c521 = c368 * c369 + c369 * c368 + c32 * (  - c30 * c500) ;
            const double c522 = c376 * c378 + c378 * c376 + c117 * (  - c377 * c465) ;
            const double c523 = 2 * ( std::pow(c379, 2) + c120 * c522) ;
            const double c524 = 6 * ( c379 * c468 + c249 * c522) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c136 * c150 + c20 * ( c129 * c135 + c6 * c1 * c128 * std::pow(rhoa, c383) + c135 * c129 + c2 * ( c134 * attenuation(2, c5) * c134 + c130 * 0.15 * (  - ( c133 * -2 * std::pow(c4, -3) * c133 + c131 * 3.8977770897207539 * c3 * c132 * std::pow(rhoa, c384)) ) ) )  + c150 * c136 + c7 * ( 0.004028 * ( c139 * c142 + c12 * c386 + c142 * c139 + c10 * (  - ( c141 * -2 * c387 * c141 + c140 * 0.004 * c386) ) )  + 0.259 * c391) )  : 0.) + (rhoa >= eps ?  - ( c169 * c178 + c55 * c395 + c178 * c169 + c48 * (  - 1.437 * 4 * ( c173 * c177 + c54 * c397)  - 4.535 * c391 - 3.39 * 2 * ( std::pow(c149, 2) + c19 * c391)  + 4.278 * ( c175 * c177 + c54 * 4 * ( c149 * 3 * c52 * c149 + c174 * c391)  + c177 * c175 + c53 * 3 * ( c173 * 2 * c51 * c173 + c176 * c397) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c235 * c251 + c127 * ( c234 + c234 + c74 * ( ( c186 * c213 + c97 * ( c184 * c185 + c80 * ( c181 * c183 + c76 * c401 + c183 * c181 + c75 * (  - c402)  / c400)  + c185 * c184 + c77 * 2 * ( std::pow(c181, 2) + c78 * c401) )  + c213 * c186 + c81 * 0.0337738 * ( c204 * c212 + c408 + c409 + c93 * c414) )  / c99 - c415 + ( c223 * c233 + c111 * 4 * ( c181 * 3 * c79 * c181 + c222 * c401)  + c233 * c223 + c105 * ( c231 * c212 + c416 + c417 + c110 * c414) )  / c112)  + c395)  + c251 * c235 + c114 * ( 1.358 * c421 + 2.924 * c422 + ( -8.812 * ( c243 * c248 + c125 * c422 + c248 * c243 + c121 * c425) )  / 2 - 1.39 * c427 + ( 9.142 * ( c250 * c248 + c125 * c427 + c248 * c250 + c126 * c425) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c235 * c326 + c127 * ( c312 + c234 + c74 * ( ( c186 * c309 + c97 * ( c184 * c302 + c80 * ( c181 * c300 + c76 * c429 + c183 * c298 + c75 * (  - ( c428 + c402 / c400) ) )  + c185 * c301 + c77 * 2 * ( c181 * c298 + c78 * c429) )  + c213 * c303 + c81 * 0.0337738 * ( c430 + c409 + c93 * c434) )  / c99 - c415 + ( c223 * c311 + c111 * 4 * ( c181 * c435 + c222 * c429)  + c233 * c310 + c105 * ( c436 + c417 + c110 * c434) )  / c112) )  + c251 * c313 + c114 * ( 1.358 * c439 + 2.924 * c440 + ( -8.812 * ( c243 * c324 + c125 * c440 + c248 * c320 + c121 * c442) )  / 2 - 1.39 * c444 + ( 9.142 * ( c250 * c324 + c125 * c444 + c248 * c325 + c126 * c442) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c136 * c329 + c7 * 0.004028 * ( c139 * c328 + c12 * c138 + c142 * c9 + c10 * (  - ( c141 * c445 + c140 * 0.004 * c138) ) ) )  : 0.) + (rhoa >= eps ?  - ( c169 * c334 + c48 * (  - 1.437 * 4 * ( c173 * c333 + c54 * c447)  + 4.278 * ( c175 * c333 + c53 * 3 * ( c173 * c448 + c176 * c447) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c235 * c339 + c114 * ( ( -8.812 * ( c243 * c338 + c121 * c451) )  / 2 + ( 9.142 * ( c250 * c338 + c126 * c451) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c235 * c352 + c114 * ( ( -8.812 * ( c243 * c351 + c121 * c453) )  / 2 + ( 9.142 * ( c250 * c351 + c126 * c453) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c136 * c356 + c7 * 0.259 * c455)  : 0.) + (rhoa >= eps ?  - ( c169 * c358 + c48 * (  - 4.535 * c455 - 3.39 * 2 * ( c149 * c355 + c19 * c455)  + 4.278 * ( c54 * 4 * ( c149 * c456 + c174 * c455)  + c177 * c357) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c235 * c367 + c114 * ( 1.358 * c460 + 2.924 * c461 + ( -8.812 * ( c125 * c461 + c248 * c365) )  / 2 - 1.39 * c463 + ( 9.142 * ( c125 * c463 + c248 * c366) )  / 2)  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c235 * c382 + c114 * ( 1.358 * c466 + 2.924 * c467 + ( -8.812 * ( c125 * c467 + c248 * c380) )  / 2 - 1.39 * c469 + ( 9.142 * ( c125 * c469 + c248 * c381) )  / 2)  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c258 * c270 + c36 * ( c252 * c257 + c24 * c1 * c128 * std::pow(rhob, c383) + c257 * c252 + c21 * ( c256 * attenuation(2, c23) * c256 + c253 * 0.15 * (  - ( c255 * -2 * std::pow(c22, -3) * c255 + c254 * 3.8977770897207539 * c3 * c132 * std::pow(rhob, c384)) ) ) )  + c270 * c258 + c25 * ( 0.004028 * ( c260 * c263 + c29 * c470 + c263 * c260 + c27 * (  - ( c262 * -2 * c471 * c262 + c261 * 0.004 * c470) ) )  + 0.259 * c474) )  : 0.) + (rhob >= eps ?  - ( c287 * c296 + c73 * c477 + c296 * c287 + c66 * (  - 1.437 * 4 * ( c291 * c295 + c72 * c479)  - 4.535 * c474 - 3.39 * 2 * ( std::pow(c269, 2) + c35 * c474)  + 4.278 * ( c293 * c295 + c72 * 4 * ( c269 * 3 * c70 * c269 + c292 * c474)  + c295 * c293 + c71 * 3 * ( c291 * 2 * c69 * c291 + c294 * c479) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c313 * c326 + c127 * ( c312 + c312 + c74 * ( ( c303 * c309 + c97 * ( c301 * c302 + c80 * ( c298 * c300 + c76 * c480 + c300 * c298 + c75 * (  - c398 * c299)  / c400)  + c302 * c301 + c77 * 2 * ( std::pow(c298, 2) + c78 * c480) )  + c309 * c303 + c81 * 0.0337738 * ( c430 + c308 * c204 + c93 * c481) )  / c99 - c415 + ( c310 * c311 + c111 * 4 * ( c298 * c435 + c222 * c480)  + c311 * c310 + c105 * ( c436 + c308 * c231 + c110 * c481) )  / c112)  + c477)  + c326 * c313 + c114 * ( 1.358 * c484 + 2.924 * c485 + ( -8.812 * ( c320 * c324 + c125 * c485 + c324 * c320 + c121 * c487) )  / 2 - 1.39 * c488 + ( 9.142 * ( c325 * c324 + c125 * c488 + c324 * c325 + c126 * c487) )  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c313 * c339 + c114 * ( ( -8.812 * ( c320 * c338 + c121 * c489) )  / 2 + ( 9.142 * ( c325 * c338 + c126 * c489) )  / 2)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c258 * c342 + c25 * 0.004028 * ( c260 * c341 + c29 * c259 + c263 * c26 + c27 * (  - ( c262 * c490 + c261 * 0.004 * c259) ) ) )  : 0.) + (rhob >= eps ?  - ( c287 * c347 + c66 * (  - 1.437 * 4 * ( c291 * c346 + c72 * c492)  + 4.278 * ( c293 * c346 + c71 * 3 * ( c291 * c493 + c294 * c492) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c313 * c352 + c114 * ( ( -8.812 * ( c320 * c351 + c121 * c495) )  / 2 + ( 9.142 * ( c325 * c351 + c126 * c495) )  / 2)  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c313 * c367 + c114 * ( 1.358 * c497 + 2.924 * c498 + ( -8.812 * ( c125 * c498 + c324 * c365) )  / 2 - 1.39 * c499 + ( 9.142 * ( c125 * c499 + c324 * c366) )  / 2)  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c258 * c371 + c25 * 0.259 * c501)  : 0.) + (rhob >= eps ?  - ( c287 * c373 + c66 * (  - 4.535 * c501 - 3.39 * 2 * ( c269 * c370 + c35 * c501)  + 4.278 * ( c72 * 4 * ( c269 * c502 + c292 * c501)  + c295 * c372) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c313 * c382 + c114 * ( 1.358 * c505 + 2.924 * c506 + ( -8.812 * ( c125 * c506 + c324 * c380) )  / 2 - 1.39 * c507 + ( 9.142 * ( c125 * c507 + c324 * c381) )  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c7 * 0.004028 * ( c9 * c328 + c328 * c9 + c10 * (  - c327 * c445) )  : 0.) + (rhoa >= eps ?  - c48 * (  - 1.437 * 4 * ( c332 * c333 + c54 * c508)  + 4.278 * c53 * 3 * ( c332 * c448 + c176 * c508) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * ( ( -8.812 * c121 * c509)  / 2 + ( 9.142 * c126 * c509)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c114 * ( ( -8.812 * c121 * c510)  / 2 + ( 9.142 * c126 * c510)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ?  - c48 * 4.278 * c333 * c357 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * ( ( -8.812 * c338 * c365)  / 2 + ( 9.142 * c338 * c366)  / 2)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c114 * ( ( -8.812 * c338 * c380)  / 2 + ( 9.142 * c338 * c381)  / 2)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c25 * 0.004028 * ( c26 * c341 + c341 * c26 + c27 * (  - c340 * c490) )  : 0.) + (rhob >= eps ?  - c66 * (  - 1.437 * 4 * ( c345 * c346 + c72 * c511)  + 4.278 * c71 * 3 * ( c345 * c493 + c294 * c511) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * ( ( -8.812 * c121 * c512)  / 2 + ( 9.142 * c126 * c512)  / 2)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c114 * ( ( -8.812 * c351 * c365)  / 2 + ( 9.142 * c351 * c366)  / 2)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ?  - c66 * 4.278 * c346 * c372 : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * ( ( -8.812 * c351 * c380)  / 2 + ( 9.142 * c351 * c381)  / 2)  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c7 * 0.259 * c513 : 0.) + (rhoa >= eps ?  - c48 * (  - 4.535 * c513 - 3.39 * 2 * ( std::pow(c355, 2) + c19 * c513)  + 4.278 * c54 * 4 * ( c355 * c456 + c174 * c513) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * ( 1.358 * c514 + 2.924 * c515 + ( -8.812 * c125 * c515)  / 2 - 1.39 * c516 + ( 9.142 * c125 * c516)  / 2)  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c114 * ( 1.358 * c518 + 2.924 * c519 + ( -8.812 * c125 * c519)  / 2 - 1.39 * c520 + ( 9.142 * c125 * c520)  / 2)  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c25 * 0.259 * c521 : 0.) + (rhob >= eps ?  - c66 * (  - 4.535 * c521 - 3.39 * 2 * ( std::pow(c370, 2) + c35 * c521)  + 4.278 * c72 * 4 * ( c370 * c502 + c292 * c521) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * ( 1.358 * c522 + 2.924 * c523 + ( -8.812 * c125 * c523)  / 2 - 1.39 * c524 + ( 9.142 * c125 * c524)  / 2)  : 0.) : 0.);


            return result;
        }
    }
}

