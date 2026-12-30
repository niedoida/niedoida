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
        XCFunctionalData m06_hf_c_functional(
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
            const double c25 = -0.234583 * c13 + 0.4736346 * c22;
            const double c26 = std::pow(c24, -2);
            const double c27 = -0.000991389 * std::pow(c13, 2) - 0.01146165 * c13 * c23;
            const double c28 = std::pow(c24, -3);
            const double c29 = horner(c21, 0.1023254, -2.453783, 29.1318, -34.94358, 23.15955) + 0.8976746 * std::pow(c24, -1) + c25 * c26 + c27 * c28;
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
            const double c54 = -0.234583 * c42 + 0.4736346 * c51;
            const double c55 = std::pow(c53, -2);
            const double c56 = -0.000991389 * std::pow(c42, 2) - 0.01146165 * c42 * c52;
            const double c57 = std::pow(c53, -3);
            const double c58 = horner(c50, 0.1023254, -2.453783, 29.1318, -34.94358, 23.15955) + 0.8976746 * std::pow(c53, -1) + c54 * c55 + c56 * c57;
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
            const double c106 = -0.1534002 * c99 - 0.18043042 * c103;
            const double c107 = std::pow(c105, -2);
            const double c108 = -0.001292037 * std::pow(c99, 2) - 0.0002352983 * c99 * c104;
            const double c109 = std::pow(c105, -3);
            const double c110 = horner(c102, 1.674634, 57.32017, 59.55416, -231.1007, 125.5199) + -0.6746338 * std::pow(c105, -1) + c106 * c107 + c108 * c109;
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
            const double c137 = horner(c21, -2.453783, 58.2636, -104.83074, 92.6382);
            const double c138 = std::pow(c19, -2);
            const double c139 = 0.06 * c129;
            const double c140 =  - c138 * c139;
            const double c141 = 0.06 * ( c20 * c129 + c13 * c140) ;
            const double c142 = 2. * c131;
            const double c143 = c129 + c142;
            const double c144 = 0.00515088 * c143;
            const double c145 = -0.234583 * c129 + 0.4736346 * c131;
            const double c146 = -2. * c28 * c144;
            const double c147 = -0.000991389 * 2. * c13 * c129 - 0.01146165 * ( c23 * c129 + c13 * c142) ;
            const double c148 = std::pow(c24, -4);
            const double c149 = -3. * c148 * c144;
            const double c150 = c137 * c141 + 0.8976746 * (  - c26 * c144)  + c26 * c145 + c25 * c146 + c28 * c147 + c27 * c149;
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
            const double c207 = horner(c102, 57.32017, 119.10832, -693.3021, 502.0796);
            const double c208 = std::pow(c100, -2);
            const double c209 = 0.0031 * c129;
            const double c210 =  - c208 * c209;
            const double c211 = 0.0031 * ( c101 * c129 + c99 * c210) ;
            const double c212 = 0.00304966 * c143;
            const double c213 = -0.1534002 * c129 - 0.18043042 * c131;
            const double c214 = -2. * c109 * c212;
            const double c215 = -0.001292037 * 2. * c99 * c129 - 0.0002352983 * ( c104 * c129 + c99 * c142) ;
            const double c216 = std::pow(c105, -4);
            const double c217 = -3. * c216 * c212;
            const double c218 = c207 * c211 + -0.6746338 * (  - c107 * c212)  + c107 * c213 + c106 * c214 + c109 * c215 + c108 * c217;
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
            const double c244 = horner(c50, -2.453783, 58.2636, -104.83074, 92.6382);
            const double c245 = std::pow(c48, -2);
            const double c246 = 0.06 * c236;
            const double c247 =  - c245 * c246;
            const double c248 = 0.06 * ( c49 * c236 + c42 * c247) ;
            const double c249 = 2. * c238;
            const double c250 = c236 + c249;
            const double c251 = 0.00515088 * c250;
            const double c252 = -0.234583 * c236 + 0.4736346 * c238;
            const double c253 = -2. * c57 * c251;
            const double c254 = -0.000991389 * 2. * c42 * c236 - 0.01146165 * ( c52 * c236 + c42 * c249) ;
            const double c255 = std::pow(c53, -4);
            const double c256 = -3. * c255 * c251;
            const double c257 = c244 * c248 + 0.8976746 * (  - c55 * c251)  + c55 * c252 + c54 * c253 + c57 * c254 + c56 * c256;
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
            const double c279 = -0.1534002 * c236 - 0.18043042 * c238;
            const double c280 = -2. * c109 * c278;
            const double c281 = -0.001292037 * 2. * c99 * c236 - 0.0002352983 * ( c104 * c236 + c99 * c249) ;
            const double c282 = -3. * c216 * c278;
            const double c283 = c207 * c277 + -0.6746338 * (  - c107 * c278)  + c107 * c279 + c106 * c280 + c109 * c281 + c108 * c282;
            const double c284 =  - c12 / c16;
            const double c285 = c11 * c284;
            const double c286 = 0.06 * c12;
            const double c287 =  - c138 * c286;
            const double c288 = 0.06 * ( c20 * c12 + c13 * c287) ;
            const double c289 = 0.00515088 * c12;
            const double c290 = -0.234583 * c12;
            const double c291 = -2. * c28 * c289;
            const double c292 = -0.000991389 * 2. * c13 * c12 - 0.01146165 * c23 * c12;
            const double c293 = -3. * c148 * c289;
            const double c294 = c137 * c288 + 0.8976746 * (  - c26 * c289)  + c26 * c290 + c25 * c291 + c28 * c292 + c27 * c293;
            const double c295 = 0.0031 * c12;
            const double c296 =  - c208 * c295;
            const double c297 = 0.0031 * ( c101 * c12 + c99 * c296) ;
            const double c298 = 0.00304966 * c12;
            const double c299 = -0.1534002 * c12;
            const double c300 = -2. * c109 * c298;
            const double c301 = -0.001292037 * 2. * c99 * c12 - 0.0002352983 * c104 * c12;
            const double c302 = -3. * c216 * c298;
            const double c303 = c207 * c297 + -0.6746338 * (  - c107 * c298)  + c107 * c299 + c106 * c300 + c109 * c301 + c108 * c302;
            const double c304 =  - c41 / c45;
            const double c305 = c40 * c304;
            const double c306 = 0.06 * c41;
            const double c307 =  - c245 * c306;
            const double c308 = 0.06 * ( c49 * c41 + c42 * c307) ;
            const double c309 = 0.00515088 * c41;
            const double c310 = -0.234583 * c41;
            const double c311 = -2. * c57 * c309;
            const double c312 = -0.000991389 * 2. * c42 * c41 - 0.01146165 * c52 * c41;
            const double c313 = -3. * c255 * c309;
            const double c314 = c244 * c308 + 0.8976746 * (  - c55 * c309)  + c55 * c310 + c54 * c311 + c57 * c312 + c56 * c313;
            const double c315 = 0.0031 * c41;
            const double c316 =  - c208 * c315;
            const double c317 = 0.0031 * ( c101 * c41 + c99 * c316) ;
            const double c318 = 0.00304966 * c41;
            const double c319 = -0.1534002 * c41;
            const double c320 = -2. * c109 * c318;
            const double c321 = -0.001292037 * 2. * c99 * c41 - 0.0002352983 * c104 * c41;
            const double c322 = -3. * c216 * c318;
            const double c323 = c207 * c317 + -0.6746338 * (  - c107 * c318)  + c107 * c319 + c106 * c320 + c109 * c321 + c108 * c322;
            const double c324 = 8. * c14;
            const double c325 =  - c324 * c13;
            const double c326 =  - c325 / c134;
            const double c327 = c11 * c326;
            const double c328 = 2. * c14;
            const double c329 = 0.00515088 * c328;
            const double c330 = 0.4736346 * c14;
            const double c331 = -2. * c28 * c329;
            const double c332 =  - 0.01146165 * c13 * c328;
            const double c333 = -3. * c148 * c329;
            const double c334 = 0.8976746 * (  - c26 * c329)  + c26 * c330 + c25 * c331 + c28 * c332 + c27 * c333;
            const double c335 = 0.00304966 * c328;
            const double c336 =  - 0.18043042 * c14;
            const double c337 = -2. * c109 * c335;
            const double c338 =  - 0.0002352983 * c99 * c328;
            const double c339 = -3. * c216 * c335;
            const double c340 = -0.6746338 * (  - c107 * c335)  + c107 * c336 + c106 * c337 + c109 * c338 + c108 * c339;
            const double c341 = 8. * c43;
            const double c342 =  - c341 * c42;
            const double c343 =  - c342 / c241;
            const double c344 = c40 * c343;
            const double c345 = 2. * c43;
            const double c346 = 0.00515088 * c345;
            const double c347 = 0.4736346 * c43;
            const double c348 = -2. * c57 * c346;
            const double c349 =  - 0.01146165 * c42 * c345;
            const double c350 = -3. * c255 * c346;
            const double c351 = 0.8976746 * (  - c55 * c346)  + c55 * c347 + c54 * c348 + c57 * c349 + c56 * c350;
            const double c352 = 0.00304966 * c345;
            const double c353 =  - 0.18043042 * c43;
            const double c354 = -2. * c109 * c352;
            const double c355 =  - 0.0002352983 * c99 * c345;
            const double c356 = -3. * c216 * c352;
            const double c357 = -0.6746338 * (  - c107 * c352)  + c107 * c353 + c106 * c354 + c109 * c355 + c108 * c356;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c29 * c136 + c18 * c150)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c206 + c98 * c218 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c58 * c243 + c47 * c257)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c110 * c274 + c98 * c283 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c29 * c285 + c18 * c294)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c303 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c58 * c305 + c47 * c314)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c323 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ?  - ( c29 * c327 + c18 * c334)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c340 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ?  - ( c58 * c344 + c47 * c351)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * c357 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c358 = 0.33333333333333333333 * ( c114 * -0.66666666666666666666 * std::pow(c2, -1.66666666666666666666) * c114 + c111 * (  - 2. * c1 * Pi * c112)  / std::pow(c113, 2)) ;
            const double c359 = 0.25 * c358;
            const double c360 = c359 / c118 - ( 2. * c119 * c117)  / std::pow(c118, 2);
            const double c361 = c126 + c126 + rhoa * 0.0310907 * ( c116 * c125 + c9 * 0.05137 * c358 + c125 * c116 + c4 * ( ( (  - 0.0310907 * ( 14.1189 * c360 + 1.549425 * c358 + 0.84155 * ( c115 * c119 + c6 * c358 + c119 * c115 + c3 * c360)  + 0.62517 * 2. * ( std::pow(c117, 2) + c5 * c359) ) )  / c122 - ( 2. * c7 * c120 * c121)  / std::pow(c122, 2))  / c124 - std::pow(c123, 2) / std::pow(c124, 2)) ) ;
            const double c362 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c363 = c132 * c129;
            const double c364 = taua * -1.66666666666666666666 * c128;
            const double c365 = std::pow(c134, 2);
            const double c366 = horner(c21, 58.2636, -209.66148, 277.9146);
            const double c367 = std::pow(c19, -3);
            const double c368 = 2. * c364;
            const double c369 = c362 + c368;
            const double c370 = 0.00515088 * c369;
            const double c371 = std::pow(c129, 2);
            const double c372 = c129 * c142;
            const double c373 = c142 * c129;
            const double c374 = std::pow(c24, -5);
            const double c375 = 2. * c59;
            const double c376 = c375 * c151;
            const double c377 = std::pow(c152, 2);
            const double c378 = (  - c376)  / c377;
            const double c379 = c375 * c154;
            const double c380 = 0.33333333333333333333 * ( c161 * -0.66666666666666666666 * std::pow(c68, -1.66666666666666666666) * c161 + c159 * (  - 2. * c67 * Pi * c112)  / std::pow(c160, 2)) ;
            const double c381 = 0.25 * c380;
            const double c382 = c381 / c165 - ( 2. * c166 * c164)  / std::pow(c165, 2);
            const double c383 = c162 * c166 + c72 * c380 + c166 * c162 + c69 * c382;
            const double c384 = 2. * ( std::pow(c164, 2) + c71 * c381) ;
            const double c385 = c81 * ( c163 * c174 + c77 * 0.0278125 * c380 + c174 * c163 + c70 * ( ( (  - 0.0337738 * ( 10.357 * c382 + 0.905775 * c380 + 0.220065 * c383 + 0.49671 * c384) )  / c171 - ( 2. * c75 * c169 * c170)  / std::pow(c171, 2))  / c173 - std::pow(c172, 2) / std::pow(c173, 2)) ) ;
            const double c386 = c183 * c175;
            const double c387 = std::pow(c79, -0.66666666666666666666);
            const double c388 = c375 * c178;
            const double c389 = std::pow(c80, -0.66666666666666666666);
            const double c390 = c375 * c181;
            const double c391 = 0.5 * ( 1.33333333333333333333 * ( c179 * 0.33333333333333333333 * c387 * c179 + c177 * (  - c388)  / c377)  + 1.33333333333333333333 * ( c182 * 0.33333333333333333333 * c389 * c182 + c180 * (  - c390)  / c377) ) ;
            const double c392 = 0.0621814 * ( c185 * c191 + c88 * 0.053425 * c380 + c191 * c185 + c85 * ( ( (  - 0.0621814 * ( 7.5957 * c382 + 0.8969 * c380 + 0.40955 * c383 + 0.49294 * c384) )  / c188 - ( 2. * c86 * c186 * c187)  / std::pow(c188, 2))  / c190 - std::pow(c189, 2) / std::pow(c190, 2)) ) ;
            const double c393 = c81 * ( c392 - 0.0310907 * ( c195 * c201 + c94 * 0.05137 * c380 + c201 * c195 + c91 * ( ( (  - 0.0310907 * ( 14.1189 * c382 + 1.549425 * c380 + 0.84155 * c383 + 0.62517 * c384) )  / c198 - ( 2. * c92 * c196 * c197)  / std::pow(c198, 2))  / c200 - std::pow(c199, 2) / std::pow(c200, 2)) ) ) ;
            const double c394 = c183 * c202;
            const double c395 = horner(c102, 119.10832, -1386.6042, 1506.2388);
            const double c396 = std::pow(c100, -3);
            const double c397 = 0.00304966 * c369;
            const double c398 = std::pow(c105, -5);
            const double c399 = 2. / c152;
            const double c400 = c399 - c376 / c377;
            const double c401 = c175 * c269 + c385;
            const double c402 = 0.33333333333333333333 * c387 * c266;
            const double c403 = 1.9999999999999998 / c152;
            const double c404 = 0.33333333333333333333 * c389 * c268;
            const double c405 = 0.5 * ( 1.33333333333333333333 * ( c179 * c402 + c177 * ( c403 - c388 / c377) )  + 1.33333333333333333333 * ( c182 * c404 + c180 * (  - ( c403 + c390 / c377) ) ) ) ;
            const double c406 = 3. * c64 * c259;
            const double c407 = c202 * c269 + c393;
            const double c408 = c395 * c277;
            const double c409 = -2. * c396 * c275;
            const double c410 = -4. * c398 * c278;
            const double c411 = c366 * c288;
            const double c412 = -2. * c367 * c286;
            const double c413 = 0.00515088 * c128;
            const double c414 = c129 * c12;
            const double c415 = c142 * c12;
            const double c416 = -4. * c374 * c289;
            const double c417 = c395 * c297;
            const double c418 = -2. * c396 * c295;
            const double c419 = 0.00304966 * c128;
            const double c420 = -4. * c398 * c298;
            const double c421 = c395 * c317;
            const double c422 = -2. * c396 * c315;
            const double c423 = -4. * c398 * c318;
            const double c424 = 2. * c16 * c324;
            const double c425 = 2. * c130;
            const double c426 = 0.00515088 * c425;
            const double c427 = c129 * c328;
            const double c428 = -4. * c374 * c329;
            const double c429 = 0.00304966 * c425;
            const double c430 = -4. * c398 * c335;
            const double c431 = -4. * c398 * c352;
            const double c432 = 0.33333333333333333333 * ( c221 * -0.66666666666666666666 * std::pow(c31, -1.66666666666666666666) * c221 + c219 * (  - 2. * c30 * Pi * c112)  / std::pow(c220, 2)) ;
            const double c433 = 0.25 * c432;
            const double c434 = c433 / c225 - ( 2. * c226 * c224)  / std::pow(c225, 2);
            const double c435 = c233 + c233 + rhob * 0.0310907 * ( c223 * c232 + c38 * 0.05137 * c432 + c232 * c223 + c33 * ( ( (  - 0.0310907 * ( 14.1189 * c434 + 1.549425 * c432 + 0.84155 * ( c222 * c226 + c35 * c432 + c226 * c222 + c32 * c434)  + 0.62517 * 2. * ( std::pow(c224, 2) + c34 * c433) ) )  / c229 - ( 2. * c36 * c227 * c228)  / std::pow(c229, 2))  / c231 - std::pow(c230, 2) / std::pow(c231, 2)) ) ;
            const double c436 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c437 = c239 * c236;
            const double c438 = taub * -1.66666666666666666666 * c235;
            const double c439 = std::pow(c241, 2);
            const double c440 = horner(c50, 58.2636, -209.66148, 277.9146);
            const double c441 = std::pow(c48, -3);
            const double c442 = 2. * c438;
            const double c443 = c436 + c442;
            const double c444 = 0.00515088 * c443;
            const double c445 = std::pow(c236, 2);
            const double c446 = c236 * c249;
            const double c447 = c249 * c236;
            const double c448 = std::pow(c53, -5);
            const double c449 = (  - c375 * c258)  / c377;
            const double c450 = 0.5 * ( 1.33333333333333333333 * ( c266 * c402 + c177 * (  - c375 * c265)  / c377)  + 1.33333333333333333333 * ( c268 * c404 + c180 * (  - c375 * c267)  / c377) ) ;
            const double c451 = 0.00304966 * c443;
            const double c452 = c440 * c308;
            const double c453 = -2. * c441 * c306;
            const double c454 = 0.00515088 * c235;
            const double c455 = c236 * c41;
            const double c456 = c249 * c41;
            const double c457 = -4. * c448 * c309;
            const double c458 = 0.00304966 * c235;
            const double c459 = 2. * c45 * c341;
            const double c460 = 2. * c237;
            const double c461 = 0.00515088 * c460;
            const double c462 = c236 * c345;
            const double c463 = -4. * c448 * c346;
            const double c464 = 0.00304966 * c460;
            const double c465 = 2. * std::pow(c12, 2);
            const double c466 = c12 * c328;
            const double c467 = 2. * std::pow(c41, 2);
            const double c468 = c41 * c345;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c136 * c150 + c29 * ( c127 * c135 + c17 * c361 + c135 * c127 + c11 * (  - ( c362 / c16 - c363 / c134 - ( ( c13 * 8. * c364 + c363)  / c134 - ( 2. * c16 * c132 * c133)  / c365) ) ) )  + c150 * c136 + c18 * ( c141 * c366 * c141 + c137 * 0.06 * ( c129 * c140 + c20 * c362 + c140 * c129 + c13 * (  - ( c139 * -2. * c367 * c139 + c138 * 0.06 * c362) ) )  + 0.8976746 * (  - ( c144 * c146 + c26 * c370) )  + c145 * c146 + c26 * ( -0.234583 * c362 + 0.4736346 * c364)  + c146 * c145 + c25 * -2. * ( c144 * c149 + c28 * c370)  + c147 * c149 + c28 * ( -0.000991389 * 2. * ( c371 + c13 * c362)  - 0.01146165 * ( c372 + c23 * c362 + c373 + c13 * c368) )  + c149 * c147 + c27 * -3. * ( c144 * -4. * c374 * c144 + c148 * c370) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c206 * c218 + c110 * ( c205 + c205 + c59 * ( ( c158 * c184 + c82 * ( c156 * c157 + c65 * ( c153 * c155 + c61 * c378 + c155 * c153 + c60 * (  - c379)  / c377)  + c157 * c156 + c62 * 2. * ( std::pow(c153, 2) + c63 * c378) )  + c184 * c158 + c66 * 0.0337738 * ( c175 * c183 + c385 + c386 + c78 * c391) )  / c84 - c392 + ( c194 * c204 + c96 * 4. * ( c153 * 3. * c64 * c153 + c193 * c378)  + c204 * c194 + c90 * ( c202 * c183 + c393 + c394 + c95 * c391) )  / c83)  + c361)  + c218 * c206 + c98 * ( c211 * c395 * c211 + c207 * 0.0031 * ( c129 * c210 + c101 * c362 + c210 * c129 + c99 * (  - ( c209 * -2. * c396 * c209 + c208 * 0.0031 * c362) ) )  + -0.6746338 * (  - ( c212 * c214 + c107 * c397) )  + c213 * c214 + c107 * ( -0.1534002 * c362 - 0.18043042 * c364)  + c214 * c213 + c106 * -2. * ( c212 * c217 + c109 * c397)  + c215 * c217 + c109 * ( -0.001292037 * 2. * ( c371 + c99 * c362)  - 0.0002352983 * ( c372 + c104 * c362 + c373 + c99 * c368) )  + c217 * c215 + c108 * -3. * ( c212 * -4. * c398 * c212 + c216 * c397) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c206 * c283 + c110 * ( c273 + c205 + c59 * ( ( c158 * c270 + c82 * ( c156 * c263 + c65 * ( c153 * c261 + c61 * c400 + c155 * c259 + c60 * (  - ( c399 + c379 / c377) ) )  + c157 * c262 + c62 * 2. * ( c153 * c259 + c63 * c400) )  + c184 * c264 + c66 * 0.0337738 * ( c401 + c386 + c78 * c405) )  / c84 - c392 + ( c194 * c272 + c96 * 4. * ( c153 * c406 + c193 * c400)  + c204 * c271 + c90 * ( c407 + c394 + c95 * c405) )  / c83) )  + c218 * c274 + c98 * ( c211 * c408 + c207 * 0.0031 * ( c129 * c276 + c210 * c236 + c99 * (  - c209 * c409) )  + -0.6746338 * (  - c212 * c280)  + c213 * c280 + c214 * c279 + c106 * -2. * c212 * c282 + c215 * c282 + c109 * ( -0.001292037 * 2. * c129 * c236 - 0.0002352983 * ( c129 * c249 + c142 * c236) )  + c217 * c281 + c108 * -3. * c212 * c410)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c136 * c294 + c29 * ( c127 * c284 + c11 * (  - ( c128 / c16 - ( c132 * c12)  / c134) ) )  + c150 * c285 + c18 * ( c141 * c411 + c137 * 0.06 * ( c129 * c287 + c20 * c128 + c140 * c12 + c13 * (  - ( c139 * c412 + c138 * 0.06 * c128) ) )  + 0.8976746 * (  - ( c144 * c291 + c26 * c413) )  + c145 * c291 + c26 * -0.234583 * c128 + c146 * c290 + c25 * -2. * ( c144 * c293 + c28 * c413)  + c147 * c293 + c28 * ( -0.000991389 * 2. * ( c414 + c13 * c128)  - 0.01146165 * ( c23 * c128 + c415) )  + c149 * c292 + c27 * -3. * ( c144 * c416 + c148 * c413) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c206 * c303 + c98 * ( c211 * c417 + c207 * 0.0031 * ( c129 * c296 + c101 * c128 + c210 * c12 + c99 * (  - ( c209 * c418 + c208 * 0.0031 * c128) ) )  + -0.6746338 * (  - ( c212 * c300 + c107 * c419) )  + c213 * c300 + c107 * -0.1534002 * c128 + c214 * c299 + c106 * -2. * ( c212 * c302 + c109 * c419)  + c215 * c302 + c109 * ( -0.001292037 * 2. * ( c414 + c99 * c128)  - 0.0002352983 * ( c104 * c128 + c415) )  + c217 * c301 + c108 * -3. * ( c212 * c420 + c216 * c419) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c206 * c323 + c98 * ( c211 * c421 + c207 * 0.0031 * ( c129 * c316 + c210 * c41 + c99 * (  - c209 * c422) )  + -0.6746338 * (  - c212 * c320)  + c213 * c320 + c214 * c319 + c106 * -2. * c212 * c322 + c215 * c322 + c109 * ( -0.001292037 * 2. * c129 * c41 - 0.0002352983 * c142 * c41)  + c217 * c321 + c108 * -3. * c212 * c423)  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ?  - ( c136 * c334 + c29 * ( c127 * c326 + c11 * (  - ( (  - c324 * c129)  / c134 - ( ( c13 * 8. * c130)  / c134 - ( c424 * c133)  / c365) ) ) )  + c150 * c327 + c18 * ( 0.8976746 * (  - ( c144 * c331 + c26 * c426) )  + c145 * c331 + c26 * 0.4736346 * c130 + c146 * c330 + c25 * -2. * ( c144 * c333 + c28 * c426)  + c147 * c333 + c28 * (  - 0.01146165 * ( c427 + c13 * c425) )  + c149 * c332 + c27 * -3. * ( c144 * c428 + c148 * c426) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c206 * c340 + c98 * ( -0.6746338 * (  - ( c212 * c337 + c107 * c429) )  + c213 * c337 + c107 * (  - 0.18043042 * c130)  + c214 * c336 + c106 * -2. * ( c212 * c339 + c109 * c429)  + c215 * c339 + c109 * (  - 0.0002352983 * ( c427 + c99 * c425) )  + c217 * c338 + c108 * -3. * ( c212 * c430 + c216 * c429) )  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c206 * c357 + c98 * ( -0.6746338 * (  - c212 * c354)  + c213 * c354 + c214 * c353 + c106 * -2. * c212 * c356 + c215 * c356 + c109 * (  - 0.0002352983 * c129 * c345)  + c217 * c355 + c108 * -3. * c212 * c431)  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c243 * c257 + c58 * ( c234 * c242 + c46 * c435 + c242 * c234 + c40 * (  - ( c436 / c45 - c437 / c241 - ( ( c42 * 8. * c438 + c437)  / c241 - ( 2. * c45 * c239 * c240)  / c439) ) ) )  + c257 * c243 + c47 * ( c248 * c440 * c248 + c244 * 0.06 * ( c236 * c247 + c49 * c436 + c247 * c236 + c42 * (  - ( c246 * -2. * c441 * c246 + c245 * 0.06 * c436) ) )  + 0.8976746 * (  - ( c251 * c253 + c55 * c444) )  + c252 * c253 + c55 * ( -0.234583 * c436 + 0.4736346 * c438)  + c253 * c252 + c54 * -2. * ( c251 * c256 + c57 * c444)  + c254 * c256 + c57 * ( -0.000991389 * 2. * ( c445 + c42 * c436)  - 0.01146165 * ( c446 + c52 * c436 + c447 + c42 * c442) )  + c256 * c254 + c56 * -3. * ( c251 * -4. * c448 * c251 + c255 * c444) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c274 * c283 + c110 * ( c273 + c273 + c59 * ( ( c264 * c270 + c82 * ( c262 * c263 + c65 * ( c259 * c261 + c61 * c449 + c261 * c259 + c60 * (  - c375 * c260)  / c377)  + c263 * c262 + c62 * 2. * ( std::pow(c259, 2) + c63 * c449) )  + c270 * c264 + c66 * 0.0337738 * ( c401 + c269 * c175 + c78 * c450) )  / c84 - c392 + ( c271 * c272 + c96 * 4. * ( c259 * c406 + c193 * c449)  + c272 * c271 + c90 * ( c407 + c269 * c202 + c95 * c450) )  / c83)  + c435)  + c283 * c274 + c98 * ( c277 * c408 + c207 * 0.0031 * ( c236 * c276 + c101 * c436 + c276 * c236 + c99 * (  - ( c275 * c409 + c208 * 0.0031 * c436) ) )  + -0.6746338 * (  - ( c278 * c280 + c107 * c451) )  + c279 * c280 + c107 * ( -0.1534002 * c436 - 0.18043042 * c438)  + c280 * c279 + c106 * -2. * ( c278 * c282 + c109 * c451)  + c281 * c282 + c109 * ( -0.001292037 * 2. * ( c445 + c99 * c436)  - 0.0002352983 * ( c446 + c104 * c436 + c447 + c99 * c442) )  + c282 * c281 + c108 * -3. * ( c278 * c410 + c216 * c451) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c274 * c303 + c98 * ( c277 * c417 + c207 * 0.0031 * ( c236 * c296 + c276 * c12 + c99 * (  - c275 * c418) )  + -0.6746338 * (  - c278 * c300)  + c279 * c300 + c280 * c299 + c106 * -2. * c278 * c302 + c281 * c302 + c109 * ( -0.001292037 * 2. * c236 * c12 - 0.0002352983 * c249 * c12)  + c282 * c301 + c108 * -3. * c278 * c420)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c243 * c314 + c58 * ( c234 * c304 + c40 * (  - ( c235 / c45 - ( c239 * c41)  / c241) ) )  + c257 * c305 + c47 * ( c248 * c452 + c244 * 0.06 * ( c236 * c307 + c49 * c235 + c247 * c41 + c42 * (  - ( c246 * c453 + c245 * 0.06 * c235) ) )  + 0.8976746 * (  - ( c251 * c311 + c55 * c454) )  + c252 * c311 + c55 * -0.234583 * c235 + c253 * c310 + c54 * -2. * ( c251 * c313 + c57 * c454)  + c254 * c313 + c57 * ( -0.000991389 * 2. * ( c455 + c42 * c235)  - 0.01146165 * ( c52 * c235 + c456) )  + c256 * c312 + c56 * -3. * ( c251 * c457 + c255 * c454) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c274 * c323 + c98 * ( c277 * c421 + c207 * 0.0031 * ( c236 * c316 + c101 * c235 + c276 * c41 + c99 * (  - ( c275 * c422 + c208 * 0.0031 * c235) ) )  + -0.6746338 * (  - ( c278 * c320 + c107 * c458) )  + c279 * c320 + c107 * -0.1534002 * c235 + c280 * c319 + c106 * -2. * ( c278 * c322 + c109 * c458)  + c281 * c322 + c109 * ( -0.001292037 * 2. * ( c455 + c99 * c235)  - 0.0002352983 * ( c104 * c235 + c456) )  + c282 * c321 + c108 * -3. * ( c278 * c423 + c216 * c458) )  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c274 * c340 + c98 * ( -0.6746338 * (  - c278 * c337)  + c279 * c337 + c280 * c336 + c106 * -2. * c278 * c339 + c281 * c339 + c109 * (  - 0.0002352983 * c236 * c328)  + c282 * c338 + c108 * -3. * c278 * c430)  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ?  - ( c243 * c351 + c58 * ( c234 * c343 + c40 * (  - ( (  - c341 * c236)  / c241 - ( ( c42 * 8. * c237)  / c241 - ( c459 * c240)  / c439) ) ) )  + c257 * c344 + c47 * ( 0.8976746 * (  - ( c251 * c348 + c55 * c461) )  + c252 * c348 + c55 * 0.4736346 * c237 + c253 * c347 + c54 * -2. * ( c251 * c350 + c57 * c461)  + c254 * c350 + c57 * (  - 0.01146165 * ( c462 + c42 * c460) )  + c256 * c349 + c56 * -3. * ( c251 * c463 + c255 * c461) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c274 * c357 + c98 * ( -0.6746338 * (  - ( c278 * c354 + c107 * c464) )  + c279 * c354 + c107 * (  - 0.18043042 * c237)  + c280 * c353 + c106 * -2. * ( c278 * c356 + c109 * c464)  + c281 * c356 + c109 * (  - 0.0002352983 * ( c462 + c99 * c460) )  + c282 * c355 + c108 * -3. * ( c278 * c431 + c216 * c464) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c285 * c294 + c294 * c285 + c18 * ( c288 * c411 + c137 * 0.06 * ( c12 * c287 + c287 * c12 + c13 * (  - c286 * c412) )  + 0.8976746 * (  - c289 * c291)  + c290 * c291 + c291 * c290 + c25 * -2. * c289 * c293 + c292 * c293 + c28 * -0.000991389 * c465 + c293 * c292 + c27 * -3. * c289 * c416) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( c297 * c417 + c207 * 0.0031 * ( c12 * c296 + c296 * c12 + c99 * (  - c295 * c418) )  + -0.6746338 * (  - c298 * c300)  + c299 * c300 + c300 * c299 + c106 * -2. * c298 * c302 + c301 * c302 + c109 * -0.001292037 * c465 + c302 * c301 + c108 * -3. * c298 * c420)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c98 * ( c297 * c421 + c207 * 0.0031 * ( c12 * c316 + c296 * c41 + c99 * (  - c295 * c422) )  + -0.6746338 * (  - c298 * c320)  + c299 * c320 + c300 * c319 + c106 * -2. * c298 * c322 + c301 * c322 + c109 * -0.001292037 * 2. * c12 * c41 + c302 * c321 + c108 * -3. * c298 * c423)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ?  - ( c285 * c334 + c29 * c11 * (  - (  - c324 * c12)  / c134)  + c294 * c327 + c18 * ( 0.8976746 * (  - c289 * c331)  + c290 * c331 + c291 * c330 + c25 * -2. * c289 * c333 + c292 * c333 + c28 * (  - 0.01146165 * c466)  + c293 * c332 + c27 * -3. * c289 * c428) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.6746338 * (  - c298 * c337)  + c299 * c337 + c300 * c336 + c106 * -2. * c298 * c339 + c301 * c339 + c109 * (  - 0.0002352983 * c466)  + c302 * c338 + c108 * -3. * c298 * c430)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.6746338 * (  - c298 * c354)  + c299 * c354 + c300 * c353 + c106 * -2. * c298 * c356 + c301 * c356 + c109 * (  - 0.0002352983 * c12 * c345)  + c302 * c355 + c108 * -3. * c298 * c431)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c305 * c314 + c314 * c305 + c47 * ( c308 * c452 + c244 * 0.06 * ( c41 * c307 + c307 * c41 + c42 * (  - c306 * c453) )  + 0.8976746 * (  - c309 * c311)  + c310 * c311 + c311 * c310 + c54 * -2. * c309 * c313 + c312 * c313 + c57 * -0.000991389 * c467 + c313 * c312 + c56 * -3. * c309 * c457) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( c317 * c421 + c207 * 0.0031 * ( c41 * c316 + c316 * c41 + c99 * (  - c315 * c422) )  + -0.6746338 * (  - c318 * c320)  + c319 * c320 + c320 * c319 + c106 * -2. * c318 * c322 + c321 * c322 + c109 * -0.001292037 * c467 + c322 * c321 + c108 * -3. * c318 * c423)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.6746338 * (  - c318 * c337)  + c319 * c337 + c320 * c336 + c106 * -2. * c318 * c339 + c321 * c339 + c109 * (  - 0.0002352983 * c41 * c328)  + c322 * c338 + c108 * -3. * c318 * c430)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ?  - ( c305 * c351 + c58 * c40 * (  - (  - c341 * c41)  / c241)  + c314 * c344 + c47 * ( 0.8976746 * (  - c309 * c348)  + c310 * c348 + c311 * c347 + c54 * -2. * c309 * c350 + c312 * c350 + c57 * (  - 0.01146165 * c468)  + c313 * c349 + c56 * -3. * c309 * c463) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.6746338 * (  - c318 * c354)  + c319 * c354 + c320 * c353 + c106 * -2. * c318 * c356 + c321 * c356 + c109 * (  - 0.0002352983 * c468)  + c322 * c355 + c108 * -3. * c318 * c431)  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ?  - ( c327 * c334 + c29 * c11 * (  - (  - c424 * c325)  / c365)  + c334 * c327 + c18 * ( 0.8976746 * (  - c329 * c331)  + c330 * c331 + c331 * c330 + c25 * -2. * c329 * c333 + c332 * c333 + c333 * c332 + c27 * -3. * c329 * c428) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.6746338 * (  - c335 * c337)  + c336 * c337 + c337 * c336 + c106 * -2. * c335 * c339 + c338 * c339 + c339 * c338 + c108 * -3. * c335 * c430)  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.6746338 * (  - c335 * c354)  + c336 * c354 + c337 * c353 + c106 * -2. * c335 * c356 + c338 * c356 + c339 * c355 + c108 * -3. * c335 * c431)  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ?  - ( c344 * c351 + c58 * c40 * (  - (  - c459 * c342)  / c439)  + c351 * c344 + c47 * ( 0.8976746 * (  - c346 * c348)  + c347 * c348 + c348 * c347 + c54 * -2. * c346 * c350 + c349 * c350 + c350 * c349 + c56 * -3. * c346 * c463) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c98 * ( -0.6746338 * (  - c352 * c354)  + c353 * c354 + c354 * c353 + c106 * -2. * c352 * c356 + c355 * c356 + c356 * c355 + c108 * -3. * c352 * c431)  : 0.) : 0.);


            return result;
        }
    }
}

