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
        XCFunctionalData revm06_c_functional(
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

            const double c1 = Pi * rhoa;
            const double c2 = 48. / c1;
            const double c3 = std::pow(c2, 0.33333333333333333333);
            const double c4 = 0.05137 * c3 + 1.;
            const double c5 = 0.25 * c3;
            const double c6 = std::sqrt(c5);
            const double c7 = 0.0310907 * ( 14.1189 * c6 + 1.549425 * c3 + 0.84155 * c3 * c6 + 0.62517 * std::pow(c5, 2)) ;
            const double c8 = 1. / c7;
            const double c9 = std::log1p(c8);
            const double c10 = 0.0310907 * c4 * c9;
            const double c11 = rhoa * c10;
            const double c12 = std::pow(rhoa, -2.66666666666666666666);
            const double c13 = gammaaa * c12;
            const double c14 = std::pow(rhoa, -1.66666666666666666666);
            const double c15 = taua * c14;
            const double c16 = 8. * c15;
            const double c17 = 1. - c13 / c16;
            const double c18 = c11 * c17;
            const double c19 = 0.06 * c13 + 1.;
            const double c20 = std::pow(c19, -1);
            const double c21 = 0.06 * c13 * c20;
            const double c22 = c15 - 4.55779987234559713728;
            const double c23 = 2. * c22;
            const double c24 = 0.00515088 * ( c13 + c23)  + 1.;
            const double c25 = -0.0001832187007 * c13 + 0.1696874486 * c22;
            const double c26 = std::pow(c24, -2);
            const double c27 = std::pow(c23, 2);
            const double c28 = std::pow(c24, -3);
            const double c29 = horner(c21, 0.9017224575, 0.2079991827, -1.823747562, -1.384430429, -0.4423253381) + -0.14670959 * std::pow(c24, -1) + c25 * c26 + 0.0002280677172 * c27 * c28;
            const double c30 = Pi * rhob;
            const double c31 = 48. / c30;
            const double c32 = std::pow(c31, 0.33333333333333333333);
            const double c33 = 0.05137 * c32 + 1.;
            const double c34 = 0.25 * c32;
            const double c35 = std::sqrt(c34);
            const double c36 = 0.0310907 * ( 14.1189 * c35 + 1.549425 * c32 + 0.84155 * c32 * c35 + 0.62517 * std::pow(c34, 2)) ;
            const double c37 = 1. / c36;
            const double c38 = std::log1p(c37);
            const double c39 = 0.0310907 * c33 * c38;
            const double c40 = rhob * c39;
            const double c41 = std::pow(rhob, -2.66666666666666666666);
            const double c42 = gammabb * c41;
            const double c43 = std::pow(rhob, -1.66666666666666666666);
            const double c44 = taub * c43;
            const double c45 = 8. * c44;
            const double c46 = 1. - c42 / c45;
            const double c47 = c40 * c46;
            const double c48 = 0.06 * c42 + 1.;
            const double c49 = std::pow(c48, -1);
            const double c50 = 0.06 * c42 * c49;
            const double c51 = c44 - 4.55779987234559713728;
            const double c52 = 2. * c51;
            const double c53 = 0.00515088 * ( c42 + c52)  + 1.;
            const double c54 = -0.0001832187007 * c42 + 0.1696874486 * c51;
            const double c55 = std::pow(c53, -2);
            const double c56 = std::pow(c52, 2);
            const double c57 = std::pow(c53, -3);
            const double c58 = horner(c50, 0.9017224575, 0.2079991827, -1.823747562, -1.384430429, -0.4423253381) + -0.14670959 * std::pow(c53, -1) + c54 * c55 + 0.0002280677172 * c56 * c57;
            const double c59 = rhoa + rhob;
            const double c60 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c61 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c62 = c60 * c61;
            const double c63 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c64 = std::pow(c63, 2);
            const double c65 = c64 + 1.;
            const double c66 = c62 * c65;
            const double c67 = Pi * c59;
            const double c68 = 48. / c67;
            const double c69 = std::pow(c68, 0.33333333333333333333);
            const double c70 = 0.0278125 * c69 + 1.;
            const double c71 = 0.25 * c69;
            const double c72 = std::sqrt(c71);
            const double c73 = c69 * c72;
            const double c74 = std::pow(c71, 2);
            const double c75 = 0.0337738 * ( 10.357 * c72 + 0.905775 * c69 + 0.220065 * c73 + 0.49671 * c74) ;
            const double c76 = 1. / c75;
            const double c77 = std::log1p(c76);
            const double c78 = c70 * c77;
            const double c79 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c80 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c81 = 0.5 * ( std::pow(c79, 1.33333333333333333333) + std::pow(c80, 1.33333333333333333333) - 2.) ;
            const double c82 = 0.0337738 * c78 * c81;
            const double c83 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c84 = 1.70992093416136527557 * c83;
            const double c85 = 0.053425 * c69 + 1.;
            const double c86 = 0.0621814 * ( 7.5957 * c72 + 0.8969 * c69 + 0.40955 * c73 + 0.49294 * c74) ;
            const double c87 = 1. / c86;
            const double c88 = std::log1p(c87);
            const double c89 = 0.0621814 * c85 * c88;
            const double c90 = std::pow(c63, 4);
            const double c91 = 0.05137 * c69 + 1.;
            const double c92 = 0.0310907 * ( 14.1189 * c72 + 1.549425 * c69 + 0.84155 * c73 + 0.62517 * c74) ;
            const double c93 = 1. / c92;
            const double c94 = std::log1p(c93);
            const double c95 = c89 - 0.0310907 * c91 * c94;
            const double c96 = c95 * c81;
            const double c97 = ( c66 * c82)  / c84 - c89 + ( c90 * c96)  / c83;
            const double c98 = c59 * c97 + c11 + c40;
            const double c99 = c13 + c42;
            const double c100 = 0.0031 * c99 + 1.;
            const double c101 = std::pow(c100, -1);
            const double c102 = 0.0031 * c99 * c101;
            const double c103 = c15 + c44 - 9.11559974469119427457;
            const double c104 = 2. * c103;
            const double c105 = 0.00304966 * ( c99 + c104)  + 1.;
            const double c106 = 0.003790156384 * c99 - 0.0552497195 * c103;
            const double c107 = std::pow(c105, -2);
            const double c108 = std::pow(c104, 2);
            const double c109 = std::pow(c105, -3);
            const double c110 = horner(c102, 1.222401598, 0.6613907336, -1.884581043, -2.780360568, -3.068579344) + -0.339066672 * std::pow(c105, -1) + c106 * c107 + 0.0004076285162 * c108 * c109;
            result.e = (rhoa >= eps ?  - c18 * c29 : 0.) + (rhob >= eps ?  - c47 * c58 : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c110 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c111 = std::pow(c2, -0.66666666666666666666);
            const double c112 = -48. * Pi;
            const double c113 = std::pow(c1, 2);
            const double c114 = c112 / c113;
            const double c115 = 0.33333333333333333333 * c111 * c114;
            const double c116 = 0.05137 * c115;
            const double c117 = 0.25 * c115;
            const double c118 = 2. * c6;
            const double c119 = c117 / c118;
            const double c120 = 0.0310907 * ( 14.1189 * c119 + 1.549425 * c115 + 0.84155 * ( c6 * c115 + c3 * c119)  + 0.62517 * 2. * c5 * c117) ;
            const double c121 =  - c120;
            const double c122 = std::pow(c7, 2);
            const double c123 = c121 / c122;
            const double c124 = c8 + 1.;
            const double c125 = c123 / c124;
            const double c126 = 0.0310907 * ( c9 * c116 + c4 * c125) ;
            const double c127 = c10 + rhoa * c126;
            const double c128 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c129 = gammaaa * c128;
            const double c130 = -1.66666666666666666666 * c12;
            const double c131 = taua * c130;
            const double c132 = 8. * c131;
            const double c133 = c132 * c13;
            const double c134 = std::pow(c16, 2);
            const double c135 =  - ( c129 / c16 - c133 / c134) ;
            const double c136 = c17 * c127 + c11 * c135;
            const double c137 = horner(c21, 0.2079991827, -3.647495124, -4.153291287, -1.7693013524);
            const double c138 = std::pow(c19, -2);
            const double c139 = 0.06 * c129;
            const double c140 =  - c138 * c139;
            const double c141 = 0.06 * ( c20 * c129 + c13 * c140) ;
            const double c142 = 2. * c131;
            const double c143 = c129 + c142;
            const double c144 = 0.00515088 * c143;
            const double c145 = -0.0001832187007 * c129 + 0.1696874486 * c131;
            const double c146 = -2. * c28 * c144;
            const double c147 = 2. * c23 * c142;
            const double c148 = std::pow(c24, -4);
            const double c149 = -3. * c148 * c144;
            const double c150 = c137 * c141 + -0.14670959 * (  - c26 * c144)  + c26 * c145 + c25 * c146 + 0.0002280677172 * ( c28 * c147 + c27 * c149) ;
            const double c151 = 2. * rhob;
            const double c152 = std::pow(c59, 2);
            const double c153 = c151 / c152;
            const double c154 = -2. * rhob;
            const double c155 = c154 / c152;
            const double c156 = c61 * c153 + c60 * c155;
            const double c157 = 2. * c63 * c153;
            const double c158 = c65 * c156 + c62 * c157;
            const double c159 = std::pow(c68, -0.66666666666666666666);
            const double c160 = std::pow(c67, 2);
            const double c161 = c112 / c160;
            const double c162 = 0.33333333333333333333 * c159 * c161;
            const double c163 = 0.0278125 * c162;
            const double c164 = 0.25 * c162;
            const double c165 = 2. * c72;
            const double c166 = c164 / c165;
            const double c167 = c72 * c162 + c69 * c166;
            const double c168 = 2. * c71 * c164;
            const double c169 = 0.0337738 * ( 10.357 * c166 + 0.905775 * c162 + 0.220065 * c167 + 0.49671 * c168) ;
            const double c170 =  - c169;
            const double c171 = std::pow(c75, 2);
            const double c172 = c170 / c171;
            const double c173 = c76 + 1.;
            const double c174 = c172 / c173;
            const double c175 = c77 * c163 + c70 * c174;
            const double c176 = c81 * c175;
            const double c177 = std::pow(c79, 0.33333333333333333333);
            const double c178 = 1.9999999999999998 * rhob;
            const double c179 = c178 / c152;
            const double c180 = std::pow(c80, 0.33333333333333333333);
            const double c181 = -1.9999999999999998 * rhob;
            const double c182 = c181 / c152;
            const double c183 = 0.5 * ( 1.33333333333333333333 * c177 * c179 + 1.33333333333333333333 * c180 * c182) ;
            const double c184 = 0.0337738 * ( c176 + c78 * c183) ;
            const double c185 = 0.053425 * c162;
            const double c186 = 0.0621814 * ( 7.5957 * c166 + 0.8969 * c162 + 0.40955 * c167 + 0.49294 * c168) ;
            const double c187 =  - c186;
            const double c188 = std::pow(c86, 2);
            const double c189 = c187 / c188;
            const double c190 = c87 + 1.;
            const double c191 = c189 / c190;
            const double c192 = 0.0621814 * ( c88 * c185 + c85 * c191) ;
            const double c193 = std::pow(c63, 3);
            const double c194 = 4. * c193 * c153;
            const double c195 = 0.05137 * c162;
            const double c196 = 0.0310907 * ( 14.1189 * c166 + 1.549425 * c162 + 0.84155 * c167 + 0.62517 * c168) ;
            const double c197 =  - c196;
            const double c198 = std::pow(c92, 2);
            const double c199 = c197 / c198;
            const double c200 = c93 + 1.;
            const double c201 = c199 / c200;
            const double c202 = c192 - 0.0310907 * ( c94 * c195 + c91 * c201) ;
            const double c203 = c81 * c202;
            const double c204 = c203 + c95 * c183;
            const double c205 = ( c82 * c158 + c66 * c184)  / c84 - c192 + ( c96 * c194 + c90 * c204)  / c83;
            const double c206 = c97 + c59 * c205 + c127;
            const double c207 = horner(c102, 0.6613907336, -3.769162086, -8.341081704, -12.274317376);
            const double c208 = std::pow(c100, -2);
            const double c209 = 0.0031 * c129;
            const double c210 =  - c208 * c209;
            const double c211 = 0.0031 * ( c101 * c129 + c99 * c210) ;
            const double c212 = 0.00304966 * c143;
            const double c213 = 0.003790156384 * c129 - 0.0552497195 * c131;
            const double c214 = -2. * c109 * c212;
            const double c215 = 2. * c104 * c142;
            const double c216 = std::pow(c105, -4);
            const double c217 = -3. * c216 * c212;
            const double c218 = c207 * c211 + -0.339066672 * (  - c107 * c212)  + c107 * c213 + c106 * c214 + 0.0004076285162 * ( c109 * c215 + c108 * c217) ;
            const double c219 = std::pow(c31, -0.66666666666666666666);
            const double c220 = std::pow(c30, 2);
            const double c221 = c112 / c220;
            const double c222 = 0.33333333333333333333 * c219 * c221;
            const double c223 = 0.05137 * c222;
            const double c224 = 0.25 * c222;
            const double c225 = 2. * c35;
            const double c226 = c224 / c225;
            const double c227 = 0.0310907 * ( 14.1189 * c226 + 1.549425 * c222 + 0.84155 * ( c35 * c222 + c32 * c226)  + 0.62517 * 2. * c34 * c224) ;
            const double c228 =  - c227;
            const double c229 = std::pow(c36, 2);
            const double c230 = c228 / c229;
            const double c231 = c37 + 1.;
            const double c232 = c230 / c231;
            const double c233 = 0.0310907 * ( c38 * c223 + c33 * c232) ;
            const double c234 = c39 + rhob * c233;
            const double c235 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c236 = gammabb * c235;
            const double c237 = -1.66666666666666666666 * c41;
            const double c238 = taub * c237;
            const double c239 = 8. * c238;
            const double c240 = c239 * c42;
            const double c241 = std::pow(c45, 2);
            const double c242 =  - ( c236 / c45 - c240 / c241) ;
            const double c243 = c46 * c234 + c40 * c242;
            const double c244 = horner(c50, 0.2079991827, -3.647495124, -4.153291287, -1.7693013524);
            const double c245 = std::pow(c48, -2);
            const double c246 = 0.06 * c236;
            const double c247 =  - c245 * c246;
            const double c248 = 0.06 * ( c49 * c236 + c42 * c247) ;
            const double c249 = 2. * c238;
            const double c250 = c236 + c249;
            const double c251 = 0.00515088 * c250;
            const double c252 = -0.0001832187007 * c236 + 0.1696874486 * c238;
            const double c253 = -2. * c57 * c251;
            const double c254 = 2. * c52 * c249;
            const double c255 = std::pow(c53, -4);
            const double c256 = -3. * c255 * c251;
            const double c257 = c244 * c248 + -0.14670959 * (  - c55 * c251)  + c55 * c252 + c54 * c253 + 0.0002280677172 * ( c57 * c254 + c56 * c256) ;
            const double c258 = -2. * rhoa;
            const double c259 = c258 / c152;
            const double c260 = 2. * rhoa;
            const double c261 = c260 / c152;
            const double c262 = c61 * c259 + c60 * c261;
            const double c263 = 2. * c63 * c259;
            const double c264 = c65 * c262 + c62 * c263;
            const double c265 = -1.9999999999999998 * rhoa;
            const double c266 = c265 / c152;
            const double c267 = 1.9999999999999998 * rhoa;
            const double c268 = c267 / c152;
            const double c269 = 0.5 * ( 1.33333333333333333333 * c177 * c266 + 1.33333333333333333333 * c180 * c268) ;
            const double c270 = 0.0337738 * ( c176 + c78 * c269) ;
            const double c271 = 4. * c193 * c259;
            const double c272 = c203 + c95 * c269;
            const double c273 = ( c82 * c264 + c66 * c270)  / c84 - c192 + ( c96 * c271 + c90 * c272)  / c83;
            const double c274 = c97 + c59 * c273 + c234;
            const double c275 = 0.0031 * c236;
            const double c276 =  - c208 * c275;
            const double c277 = 0.0031 * ( c101 * c236 + c99 * c276) ;
            const double c278 = 0.00304966 * c250;
            const double c279 = 0.003790156384 * c236 - 0.0552497195 * c238;
            const double c280 = -2. * c109 * c278;
            const double c281 = 2. * c104 * c249;
            const double c282 = -3. * c216 * c278;
            const double c283 = c207 * c277 + -0.339066672 * (  - c107 * c278)  + c107 * c279 + c106 * c280 + 0.0004076285162 * ( c109 * c281 + c108 * c282) ;
            const double c284 =  - c12 / c16;
            const double c285 = c11 * c284;
            const double c286 = 0.06 * c12;
            const double c287 =  - c138 * c286;
            const double c288 = 0.06 * ( c20 * c12 + c13 * c287) ;
            const double c289 = 0.00515088 * c12;
            const double c290 = -0.0001832187007 * c12;
            const double c291 = -2. * c28 * c289;
            const double c292 = -3. * c148 * c289;
            const double c293 = c137 * c288 + -0.14670959 * (  - c26 * c289)  + c26 * c290 + c25 * c291 + 0.0002280677172 * c27 * c292;
            const double c294 = 0.0031 * c12;
            const double c295 =  - c208 * c294;
            const double c296 = 0.0031 * ( c101 * c12 + c99 * c295) ;
            const double c297 = 0.00304966 * c12;
            const double c298 = 0.003790156384 * c12;
            const double c299 = -2. * c109 * c297;
            const double c300 = -3. * c216 * c297;
            const double c301 = c207 * c296 + -0.339066672 * (  - c107 * c297)  + c107 * c298 + c106 * c299 + 0.0004076285162 * c108 * c300;
            const double c302 =  - c41 / c45;
            const double c303 = c40 * c302;
            const double c304 = 0.06 * c41;
            const double c305 =  - c245 * c304;
            const double c306 = 0.06 * ( c49 * c41 + c42 * c305) ;
            const double c307 = 0.00515088 * c41;
            const double c308 = -0.0001832187007 * c41;
            const double c309 = -2. * c57 * c307;
            const double c310 = -3. * c255 * c307;
            const double c311 = c244 * c306 + -0.14670959 * (  - c55 * c307)  + c55 * c308 + c54 * c309 + 0.0002280677172 * c56 * c310;
            const double c312 = 0.0031 * c41;
            const double c313 =  - c208 * c312;
            const double c314 = 0.0031 * ( c101 * c41 + c99 * c313) ;
            const double c315 = 0.00304966 * c41;
            const double c316 = 0.003790156384 * c41;
            const double c317 = -2. * c109 * c315;
            const double c318 = -3. * c216 * c315;
            const double c319 = c207 * c314 + -0.339066672 * (  - c107 * c315)  + c107 * c316 + c106 * c317 + 0.0004076285162 * c108 * c318;
            const double c320 = 8. * c14;
            const double c321 =  - c320 * c13;
            const double c322 =  - c321 / c134;
            const double c323 = c11 * c322;
            const double c324 = 2. * c14;
            const double c325 = 0.00515088 * c324;
            const double c326 = 0.1696874486 * c14;
            const double c327 = -2. * c28 * c325;
            const double c328 = 2. * c23 * c324;
            const double c329 = -3. * c148 * c325;
            const double c330 = -0.14670959 * (  - c26 * c325)  + c26 * c326 + c25 * c327 + 0.0002280677172 * ( c28 * c328 + c27 * c329) ;
            const double c331 = 0.00304966 * c324;
            const double c332 =  - 0.0552497195 * c14;
            const double c333 = -2. * c109 * c331;
            const double c334 = 2. * c104 * c324;
            const double c335 = -3. * c216 * c331;
            const double c336 = -0.339066672 * (  - c107 * c331)  + c107 * c332 + c106 * c333 + 0.0004076285162 * ( c109 * c334 + c108 * c335) ;
            const double c337 = 8. * c43;
            const double c338 =  - c337 * c42;
            const double c339 =  - c338 / c241;
            const double c340 = c40 * c339;
            const double c341 = 2. * c43;
            const double c342 = 0.00515088 * c341;
            const double c343 = 0.1696874486 * c43;
            const double c344 = -2. * c57 * c342;
            const double c345 = 2. * c52 * c341;
            const double c346 = -3. * c255 * c342;
            const double c347 = -0.14670959 * (  - c55 * c342)  + c55 * c343 + c54 * c344 + 0.0002280677172 * ( c57 * c345 + c56 * c346) ;
            const double c348 = 0.00304966 * c341;
            const double c349 =  - 0.0552497195 * c43;
            const double c350 = -2. * c109 * c348;
            const double c351 = 2. * c104 * c341;
            const double c352 = -3. * c216 * c348;
            const double c353 = -0.339066672 * (  - c107 * c348)  + c107 * c349 + c106 * c350 + 0.0004076285162 * ( c109 * c351 + c108 * c352) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c29 * c136 + c18 * c150)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c206 + c98 * c218 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c58 * c243 + c47 * c257)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c274 + c98 * c283 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c29 * c285 + c18 * c293)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c301 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c58 * c303 + c47 * c311)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c319 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ?  - ( c29 * c323 + c18 * c330)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c336 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ?  - ( c58 * c340 + c47 * c347)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c353 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c354 = 0.33333333333333333333 * ( c114 * -0.66666666666666666666 * std::pow(c2, -1.66666666666666666666) * c114 + c111 * (  - 2. * c1 * Pi * c112)  / std::pow(c113, 2)) ;
            const double c355 = 0.25 * c354;
            const double c356 = c355 / c118 - ( 2. * c119 * c117)  / std::pow(c118, 2);
            const double c357 = c126 + c126 + rhoa * 0.0310907 * ( c116 * c125 + c9 * 0.05137 * c354 + c125 * c116 + c4 * ( ( (  - 0.0310907 * ( 14.1189 * c356 + 1.549425 * c354 + 0.84155 * ( c115 * c119 + c6 * c354 + c119 * c115 + c3 * c356)  + 0.62517 * 2. * ( std::pow(c117, 2) + c5 * c355) ) )  / c122 - ( 2. * c7 * c120 * c121)  / std::pow(c122, 2))  / c124 - std::pow(c123, 2) / std::pow(c124, 2)) ) ;
            const double c358 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c359 = c132 * c129;
            const double c360 = taua * -1.66666666666666666666 * c128;
            const double c361 = std::pow(c134, 2);
            const double c362 = horner(c21, -3.647495124, -8.306582574, -5.3079040572);
            const double c363 = std::pow(c19, -3);
            const double c364 = 2. * c360;
            const double c365 = c358 + c364;
            const double c366 = 0.00515088 * c365;
            const double c367 = std::pow(c142, 2);
            const double c368 = std::pow(c24, -5);
            const double c369 = 2. * c59;
            const double c370 = c369 * c151;
            const double c371 = std::pow(c152, 2);
            const double c372 = (  - c370)  / c371;
            const double c373 = c369 * c154;
            const double c374 = 0.33333333333333333333 * ( c161 * -0.66666666666666666666 * std::pow(c68, -1.66666666666666666666) * c161 + c159 * (  - 2. * c67 * Pi * c112)  / std::pow(c160, 2)) ;
            const double c375 = 0.25 * c374;
            const double c376 = c375 / c165 - ( 2. * c166 * c164)  / std::pow(c165, 2);
            const double c377 = c162 * c166 + c72 * c374 + c166 * c162 + c69 * c376;
            const double c378 = 2. * ( std::pow(c164, 2) + c71 * c375) ;
            const double c379 = c81 * ( c163 * c174 + c77 * 0.0278125 * c374 + c174 * c163 + c70 * ( ( (  - 0.0337738 * ( 10.357 * c376 + 0.905775 * c374 + 0.220065 * c377 + 0.49671 * c378) )  / c171 - ( 2. * c75 * c169 * c170)  / std::pow(c171, 2))  / c173 - std::pow(c172, 2) / std::pow(c173, 2)) ) ;
            const double c380 = c183 * c175;
            const double c381 = std::pow(c79, -0.66666666666666666666);
            const double c382 = c369 * c178;
            const double c383 = std::pow(c80, -0.66666666666666666666);
            const double c384 = c369 * c181;
            const double c385 = 0.5 * ( 1.33333333333333333333 * ( c179 * 0.33333333333333333333 * c381 * c179 + c177 * (  - c382)  / c371)  + 1.33333333333333333333 * ( c182 * 0.33333333333333333333 * c383 * c182 + c180 * (  - c384)  / c371) ) ;
            const double c386 = 0.0621814 * ( c185 * c191 + c88 * 0.053425 * c374 + c191 * c185 + c85 * ( ( (  - 0.0621814 * ( 7.5957 * c376 + 0.8969 * c374 + 0.40955 * c377 + 0.49294 * c378) )  / c188 - ( 2. * c86 * c186 * c187)  / std::pow(c188, 2))  / c190 - std::pow(c189, 2) / std::pow(c190, 2)) ) ;
            const double c387 = c81 * ( c386 - 0.0310907 * ( c195 * c201 + c94 * 0.05137 * c374 + c201 * c195 + c91 * ( ( (  - 0.0310907 * ( 14.1189 * c376 + 1.549425 * c374 + 0.84155 * c377 + 0.62517 * c378) )  / c198 - ( 2. * c92 * c196 * c197)  / std::pow(c198, 2))  / c200 - std::pow(c199, 2) / std::pow(c200, 2)) ) ) ;
            const double c388 = c183 * c202;
            const double c389 = horner(c102, -3.769162086, -16.682163408, -36.822952128);
            const double c390 = std::pow(c100, -3);
            const double c391 = 0.00304966 * c365;
            const double c392 = std::pow(c105, -5);
            const double c393 = 2. / c152;
            const double c394 = c393 - c370 / c371;
            const double c395 = c175 * c269 + c379;
            const double c396 = 0.33333333333333333333 * c381 * c266;
            const double c397 = 1.9999999999999998 / c152;
            const double c398 = 0.33333333333333333333 * c383 * c268;
            const double c399 = 0.5 * ( 1.33333333333333333333 * ( c179 * c396 + c177 * ( c397 - c382 / c371) )  + 1.33333333333333333333 * ( c182 * c398 + c180 * (  - ( c397 + c384 / c371) ) ) ) ;
            const double c400 = 3. * c64 * c259;
            const double c401 = c202 * c269 + c387;
            const double c402 = c389 * c277;
            const double c403 = -2. * c390 * c275;
            const double c404 = -4. * c392 * c278;
            const double c405 = c362 * c288;
            const double c406 = -2. * c363 * c286;
            const double c407 = 0.00515088 * c128;
            const double c408 = -4. * c368 * c289;
            const double c409 = c389 * c296;
            const double c410 = -2. * c390 * c294;
            const double c411 = 0.00304966 * c128;
            const double c412 = -4. * c392 * c297;
            const double c413 = c389 * c314;
            const double c414 = -2. * c390 * c312;
            const double c415 = -4. * c392 * c315;
            const double c416 = 2. * c16 * c320;
            const double c417 = 2. * c130;
            const double c418 = 0.00515088 * c417;
            const double c419 = c142 * c324;
            const double c420 = -4. * c368 * c325;
            const double c421 = 0.00304966 * c417;
            const double c422 = -4. * c392 * c331;
            const double c423 = -4. * c392 * c348;
            const double c424 = 0.33333333333333333333 * ( c221 * -0.66666666666666666666 * std::pow(c31, -1.66666666666666666666) * c221 + c219 * (  - 2. * c30 * Pi * c112)  / std::pow(c220, 2)) ;
            const double c425 = 0.25 * c424;
            const double c426 = c425 / c225 - ( 2. * c226 * c224)  / std::pow(c225, 2);
            const double c427 = c233 + c233 + rhob * 0.0310907 * ( c223 * c232 + c38 * 0.05137 * c424 + c232 * c223 + c33 * ( ( (  - 0.0310907 * ( 14.1189 * c426 + 1.549425 * c424 + 0.84155 * ( c222 * c226 + c35 * c424 + c226 * c222 + c32 * c426)  + 0.62517 * 2. * ( std::pow(c224, 2) + c34 * c425) ) )  / c229 - ( 2. * c36 * c227 * c228)  / std::pow(c229, 2))  / c231 - std::pow(c230, 2) / std::pow(c231, 2)) ) ;
            const double c428 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c429 = c239 * c236;
            const double c430 = taub * -1.66666666666666666666 * c235;
            const double c431 = std::pow(c241, 2);
            const double c432 = horner(c50, -3.647495124, -8.306582574, -5.3079040572);
            const double c433 = std::pow(c48, -3);
            const double c434 = 2. * c430;
            const double c435 = c428 + c434;
            const double c436 = 0.00515088 * c435;
            const double c437 = std::pow(c249, 2);
            const double c438 = std::pow(c53, -5);
            const double c439 = (  - c369 * c258)  / c371;
            const double c440 = 0.5 * ( 1.33333333333333333333 * ( c266 * c396 + c177 * (  - c369 * c265)  / c371)  + 1.33333333333333333333 * ( c268 * c398 + c180 * (  - c369 * c267)  / c371) ) ;
            const double c441 = 0.00304966 * c435;
            const double c442 = c432 * c306;
            const double c443 = -2. * c433 * c304;
            const double c444 = 0.00515088 * c235;
            const double c445 = -4. * c438 * c307;
            const double c446 = 0.00304966 * c235;
            const double c447 = 2. * c45 * c337;
            const double c448 = 2. * c237;
            const double c449 = 0.00515088 * c448;
            const double c450 = c249 * c341;
            const double c451 = -4. * c438 * c342;
            const double c452 = 0.00304966 * c448;
            const double c453 = 2. * std::pow(c324, 2);
            const double c454 = 2. * std::pow(c341, 2);
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c136 * c150 + c29 * ( c127 * c135 + c17 * c357 + c135 * c127 + c11 * (  - ( c358 / c16 - c359 / c134 - ( ( c13 * 8. * c360 + c359)  / c134 - ( 2. * c16 * c132 * c133)  / c361) ) ) )  + c150 * c136 + c18 * ( c141 * c362 * c141 + c137 * 0.06 * ( c129 * c140 + c20 * c358 + c140 * c129 + c13 * (  - ( c139 * -2. * c363 * c139 + c138 * 0.06 * c358) ) )  + -0.14670959 * (  - ( c144 * c146 + c26 * c366) )  + c145 * c146 + c26 * ( -0.0001832187007 * c358 + 0.1696874486 * c360)  + c146 * c145 + c25 * -2. * ( c144 * c149 + c28 * c366)  + 0.0002280677172 * ( c147 * c149 + c28 * 2. * ( c367 + c23 * c364)  + c149 * c147 + c27 * -3. * ( c144 * -4. * c368 * c144 + c148 * c366) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c206 * c218 + c110 * ( c205 + c205 + c59 * ( ( c158 * c184 + c82 * ( c156 * c157 + c65 * ( c153 * c155 + c61 * c372 + c155 * c153 + c60 * (  - c373)  / c371)  + c157 * c156 + c62 * 2. * ( std::pow(c153, 2) + c63 * c372) )  + c184 * c158 + c66 * 0.0337738 * ( c175 * c183 + c379 + c380 + c78 * c385) )  / c84 - c386 + ( c194 * c204 + c96 * 4. * ( c153 * 3. * c64 * c153 + c193 * c372)  + c204 * c194 + c90 * ( c202 * c183 + c387 + c388 + c95 * c385) )  / c83)  + c357)  + c218 * c206 + c98 * ( c211 * c389 * c211 + c207 * 0.0031 * ( c129 * c210 + c101 * c358 + c210 * c129 + c99 * (  - ( c209 * -2. * c390 * c209 + c208 * 0.0031 * c358) ) )  + -0.339066672 * (  - ( c212 * c214 + c107 * c391) )  + c213 * c214 + c107 * ( 0.003790156384 * c358 - 0.0552497195 * c360)  + c214 * c213 + c106 * -2. * ( c212 * c217 + c109 * c391)  + 0.0004076285162 * ( c215 * c217 + c109 * 2. * ( c367 + c104 * c364)  + c217 * c215 + c108 * -3. * ( c212 * -4. * c392 * c212 + c216 * c391) ) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c206 * c283 + c110 * ( c273 + c205 + c59 * ( ( c158 * c270 + c82 * ( c156 * c263 + c65 * ( c153 * c261 + c61 * c394 + c155 * c259 + c60 * (  - ( c393 + c373 / c371) ) )  + c157 * c262 + c62 * 2. * ( c153 * c259 + c63 * c394) )  + c184 * c264 + c66 * 0.0337738 * ( c395 + c380 + c78 * c399) )  / c84 - c386 + ( c194 * c272 + c96 * 4. * ( c153 * c400 + c193 * c394)  + c204 * c271 + c90 * ( c401 + c388 + c95 * c399) )  / c83) )  + c218 * c274 + c98 * ( c211 * c402 + c207 * 0.0031 * ( c129 * c276 + c210 * c236 + c99 * (  - c209 * c403) )  + -0.339066672 * (  - c212 * c280)  + c213 * c280 + c214 * c279 + c106 * -2. * c212 * c282 + 0.0004076285162 * ( c215 * c282 + c109 * 2. * c142 * c249 + c217 * c281 + c108 * -3. * c212 * c404) )  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c136 * c293 + c29 * ( c127 * c284 + c11 * (  - ( c128 / c16 - ( c132 * c12)  / c134) ) )  + c150 * c285 + c18 * ( c141 * c405 + c137 * 0.06 * ( c129 * c287 + c20 * c128 + c140 * c12 + c13 * (  - ( c139 * c406 + c138 * 0.06 * c128) ) )  + -0.14670959 * (  - ( c144 * c291 + c26 * c407) )  + c145 * c291 + c26 * -0.0001832187007 * c128 + c146 * c290 + c25 * -2. * ( c144 * c292 + c28 * c407)  + 0.0002280677172 * ( c147 * c292 + c27 * -3. * ( c144 * c408 + c148 * c407) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c206 * c301 + c98 * ( c211 * c409 + c207 * 0.0031 * ( c129 * c295 + c101 * c128 + c210 * c12 + c99 * (  - ( c209 * c410 + c208 * 0.0031 * c128) ) )  + -0.339066672 * (  - ( c212 * c299 + c107 * c411) )  + c213 * c299 + c107 * 0.003790156384 * c128 + c214 * c298 + c106 * -2. * ( c212 * c300 + c109 * c411)  + 0.0004076285162 * ( c215 * c300 + c108 * -3. * ( c212 * c412 + c216 * c411) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c206 * c319 + c98 * ( c211 * c413 + c207 * 0.0031 * ( c129 * c313 + c210 * c41 + c99 * (  - c209 * c414) )  + -0.339066672 * (  - c212 * c317)  + c213 * c317 + c214 * c316 + c106 * -2. * c212 * c318 + 0.0004076285162 * ( c215 * c318 + c108 * -3. * c212 * c415) )  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ?  - ( c136 * c330 + c29 * ( c127 * c322 + c11 * (  - ( (  - c320 * c129)  / c134 - ( ( c13 * 8. * c130)  / c134 - ( c416 * c133)  / c361) ) ) )  + c150 * c323 + c18 * ( -0.14670959 * (  - ( c144 * c327 + c26 * c418) )  + c145 * c327 + c26 * 0.1696874486 * c130 + c146 * c326 + c25 * -2. * ( c144 * c329 + c28 * c418)  + 0.0002280677172 * ( c147 * c329 + c28 * 2. * ( c419 + c23 * c417)  + c149 * c328 + c27 * -3. * ( c144 * c420 + c148 * c418) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c206 * c336 + c98 * ( -0.339066672 * (  - ( c212 * c333 + c107 * c421) )  + c213 * c333 + c107 * (  - 0.0552497195 * c130)  + c214 * c332 + c106 * -2. * ( c212 * c335 + c109 * c421)  + 0.0004076285162 * ( c215 * c335 + c109 * 2. * ( c419 + c104 * c417)  + c217 * c334 + c108 * -3. * ( c212 * c422 + c216 * c421) ) )  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c206 * c353 + c98 * ( -0.339066672 * (  - c212 * c350)  + c213 * c350 + c214 * c349 + c106 * -2. * c212 * c352 + 0.0004076285162 * ( c215 * c352 + c109 * 2. * c142 * c341 + c217 * c351 + c108 * -3. * c212 * c423) )  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c243 * c257 + c58 * ( c234 * c242 + c46 * c427 + c242 * c234 + c40 * (  - ( c428 / c45 - c429 / c241 - ( ( c42 * 8. * c430 + c429)  / c241 - ( 2. * c45 * c239 * c240)  / c431) ) ) )  + c257 * c243 + c47 * ( c248 * c432 * c248 + c244 * 0.06 * ( c236 * c247 + c49 * c428 + c247 * c236 + c42 * (  - ( c246 * -2. * c433 * c246 + c245 * 0.06 * c428) ) )  + -0.14670959 * (  - ( c251 * c253 + c55 * c436) )  + c252 * c253 + c55 * ( -0.0001832187007 * c428 + 0.1696874486 * c430)  + c253 * c252 + c54 * -2. * ( c251 * c256 + c57 * c436)  + 0.0002280677172 * ( c254 * c256 + c57 * 2. * ( c437 + c52 * c434)  + c256 * c254 + c56 * -3. * ( c251 * -4. * c438 * c251 + c255 * c436) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c274 * c283 + c110 * ( c273 + c273 + c59 * ( ( c264 * c270 + c82 * ( c262 * c263 + c65 * ( c259 * c261 + c61 * c439 + c261 * c259 + c60 * (  - c369 * c260)  / c371)  + c263 * c262 + c62 * 2. * ( std::pow(c259, 2) + c63 * c439) )  + c270 * c264 + c66 * 0.0337738 * ( c395 + c269 * c175 + c78 * c440) )  / c84 - c386 + ( c271 * c272 + c96 * 4. * ( c259 * c400 + c193 * c439)  + c272 * c271 + c90 * ( c401 + c269 * c202 + c95 * c440) )  / c83)  + c427)  + c283 * c274 + c98 * ( c277 * c402 + c207 * 0.0031 * ( c236 * c276 + c101 * c428 + c276 * c236 + c99 * (  - ( c275 * c403 + c208 * 0.0031 * c428) ) )  + -0.339066672 * (  - ( c278 * c280 + c107 * c441) )  + c279 * c280 + c107 * ( 0.003790156384 * c428 - 0.0552497195 * c430)  + c280 * c279 + c106 * -2. * ( c278 * c282 + c109 * c441)  + 0.0004076285162 * ( c281 * c282 + c109 * 2. * ( c437 + c104 * c434)  + c282 * c281 + c108 * -3. * ( c278 * c404 + c216 * c441) ) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c274 * c301 + c98 * ( c277 * c409 + c207 * 0.0031 * ( c236 * c295 + c276 * c12 + c99 * (  - c275 * c410) )  + -0.339066672 * (  - c278 * c299)  + c279 * c299 + c280 * c298 + c106 * -2. * c278 * c300 + 0.0004076285162 * ( c281 * c300 + c108 * -3. * c278 * c412) )  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c243 * c311 + c58 * ( c234 * c302 + c40 * (  - ( c235 / c45 - ( c239 * c41)  / c241) ) )  + c257 * c303 + c47 * ( c248 * c442 + c244 * 0.06 * ( c236 * c305 + c49 * c235 + c247 * c41 + c42 * (  - ( c246 * c443 + c245 * 0.06 * c235) ) )  + -0.14670959 * (  - ( c251 * c309 + c55 * c444) )  + c252 * c309 + c55 * -0.0001832187007 * c235 + c253 * c308 + c54 * -2. * ( c251 * c310 + c57 * c444)  + 0.0002280677172 * ( c254 * c310 + c56 * -3. * ( c251 * c445 + c255 * c444) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c274 * c319 + c98 * ( c277 * c413 + c207 * 0.0031 * ( c236 * c313 + c101 * c235 + c276 * c41 + c99 * (  - ( c275 * c414 + c208 * 0.0031 * c235) ) )  + -0.339066672 * (  - ( c278 * c317 + c107 * c446) )  + c279 * c317 + c107 * 0.003790156384 * c235 + c280 * c316 + c106 * -2. * ( c278 * c318 + c109 * c446)  + 0.0004076285162 * ( c281 * c318 + c108 * -3. * ( c278 * c415 + c216 * c446) ) )  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c274 * c336 + c98 * ( -0.339066672 * (  - c278 * c333)  + c279 * c333 + c280 * c332 + c106 * -2. * c278 * c335 + 0.0004076285162 * ( c281 * c335 + c109 * 2. * c249 * c324 + c282 * c334 + c108 * -3. * c278 * c422) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ?  - ( c243 * c347 + c58 * ( c234 * c339 + c40 * (  - ( (  - c337 * c236)  / c241 - ( ( c42 * 8. * c237)  / c241 - ( c447 * c240)  / c431) ) ) )  + c257 * c340 + c47 * ( -0.14670959 * (  - ( c251 * c344 + c55 * c449) )  + c252 * c344 + c55 * 0.1696874486 * c237 + c253 * c343 + c54 * -2. * ( c251 * c346 + c57 * c449)  + 0.0002280677172 * ( c254 * c346 + c57 * 2. * ( c450 + c52 * c448)  + c256 * c345 + c56 * -3. * ( c251 * c451 + c255 * c449) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c274 * c353 + c98 * ( -0.339066672 * (  - ( c278 * c350 + c107 * c452) )  + c279 * c350 + c107 * (  - 0.0552497195 * c237)  + c280 * c349 + c106 * -2. * ( c278 * c352 + c109 * c452)  + 0.0004076285162 * ( c281 * c352 + c109 * 2. * ( c450 + c104 * c448)  + c282 * c351 + c108 * -3. * ( c278 * c423 + c216 * c452) ) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c285 * c293 + c293 * c285 + c18 * ( c288 * c405 + c137 * 0.06 * ( c12 * c287 + c287 * c12 + c13 * (  - c286 * c406) )  + -0.14670959 * (  - c289 * c291)  + c290 * c291 + c291 * c290 + c25 * -2. * c289 * c292 + 0.0002280677172 * c27 * -3. * c289 * c408) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( c296 * c409 + c207 * 0.0031 * ( c12 * c295 + c295 * c12 + c99 * (  - c294 * c410) )  + -0.339066672 * (  - c297 * c299)  + c298 * c299 + c299 * c298 + c106 * -2. * c297 * c300 + 0.0004076285162 * c108 * -3. * c297 * c412)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c98 * ( c296 * c413 + c207 * 0.0031 * ( c12 * c313 + c295 * c41 + c99 * (  - c294 * c414) )  + -0.339066672 * (  - c297 * c317)  + c298 * c317 + c299 * c316 + c106 * -2. * c297 * c318 + 0.0004076285162 * c108 * -3. * c297 * c415)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ?  - ( c285 * c330 + c29 * c11 * (  - (  - c320 * c12)  / c134)  + c293 * c323 + c18 * ( -0.14670959 * (  - c289 * c327)  + c290 * c327 + c291 * c326 + c25 * -2. * c289 * c329 + 0.0002280677172 * ( c292 * c328 + c27 * -3. * c289 * c420) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.339066672 * (  - c297 * c333)  + c298 * c333 + c299 * c332 + c106 * -2. * c297 * c335 + 0.0004076285162 * ( c300 * c334 + c108 * -3. * c297 * c422) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.339066672 * (  - c297 * c350)  + c298 * c350 + c299 * c349 + c106 * -2. * c297 * c352 + 0.0004076285162 * ( c300 * c351 + c108 * -3. * c297 * c423) )  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c303 * c311 + c311 * c303 + c47 * ( c306 * c442 + c244 * 0.06 * ( c41 * c305 + c305 * c41 + c42 * (  - c304 * c443) )  + -0.14670959 * (  - c307 * c309)  + c308 * c309 + c309 * c308 + c54 * -2. * c307 * c310 + 0.0002280677172 * c56 * -3. * c307 * c445) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( c314 * c413 + c207 * 0.0031 * ( c41 * c313 + c313 * c41 + c99 * (  - c312 * c414) )  + -0.339066672 * (  - c315 * c317)  + c316 * c317 + c317 * c316 + c106 * -2. * c315 * c318 + 0.0004076285162 * c108 * -3. * c315 * c415)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.339066672 * (  - c315 * c333)  + c316 * c333 + c317 * c332 + c106 * -2. * c315 * c335 + 0.0004076285162 * ( c318 * c334 + c108 * -3. * c315 * c422) )  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ?  - ( c303 * c347 + c58 * c40 * (  - (  - c337 * c41)  / c241)  + c311 * c340 + c47 * ( -0.14670959 * (  - c307 * c344)  + c308 * c344 + c309 * c343 + c54 * -2. * c307 * c346 + 0.0002280677172 * ( c310 * c345 + c56 * -3. * c307 * c451) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.339066672 * (  - c315 * c350)  + c316 * c350 + c317 * c349 + c106 * -2. * c315 * c352 + 0.0004076285162 * ( c318 * c351 + c108 * -3. * c315 * c423) )  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ?  - ( c323 * c330 + c29 * c11 * (  - (  - c416 * c321)  / c361)  + c330 * c323 + c18 * ( -0.14670959 * (  - c325 * c327)  + c326 * c327 + c327 * c326 + c25 * -2. * c325 * c329 + 0.0002280677172 * ( c328 * c329 + c28 * c453 + c329 * c328 + c27 * -3. * c325 * c420) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.339066672 * (  - c331 * c333)  + c332 * c333 + c333 * c332 + c106 * -2. * c331 * c335 + 0.0004076285162 * ( c334 * c335 + c109 * c453 + c335 * c334 + c108 * -3. * c331 * c422) )  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.339066672 * (  - c331 * c350)  + c332 * c350 + c333 * c349 + c106 * -2. * c331 * c352 + 0.0004076285162 * ( c334 * c352 + c109 * 2. * c324 * c341 + c335 * c351 + c108 * -3. * c331 * c423) )  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ?  - ( c340 * c347 + c58 * c40 * (  - (  - c447 * c338)  / c431)  + c347 * c340 + c47 * ( -0.14670959 * (  - c342 * c344)  + c343 * c344 + c344 * c343 + c54 * -2. * c342 * c346 + 0.0002280677172 * ( c345 * c346 + c57 * c454 + c346 * c345 + c56 * -3. * c342 * c451) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.339066672 * (  - c348 * c350)  + c349 * c350 + c350 * c349 + c106 * -2. * c348 * c352 + 0.0004076285162 * ( c351 * c352 + c109 * c454 + c352 * c351 + c108 * -3. * c348 * c423) )  : 0.) : 0.);


            return result;
        }
    }
}

