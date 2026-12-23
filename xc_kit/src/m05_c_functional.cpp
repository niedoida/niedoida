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
        XCFunctionalData m05_c_functional(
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
            const double c3 = 1. / 3.;
            const double c4 = std::pow(c2, c3);
            const double c5 = ( 0.20548 * c4)  / 4. + 1;
            const double c6 = c4 / 4.;
            const double c7 = std::sqrt(c6);
            const double c8 = 3. / 2.;
            const double c9 = 0.0310907 * ( 14.1189 * c7 + ( 6.1977 * c4)  / 4. + 3.3662 * std::pow(c6, c8) + 0.62517 * std::pow(c6, 2)) ;
            const double c10 = 1. / c9;
            const double c11 = std::log1p(c10);
            const double c12 = 0.0310907 * c5 * c11;
            const double c13 = rhoa * c12;
            const double c14 = -8. / 3.;
            const double c15 = std::pow(rhoa, c14);
            const double c16 = gammaaa * c15;
            const double c17 = -5. / 3.;
            const double c18 = std::pow(rhoa, c17);
            const double c19 = 8 * taua * c18;
            const double c20 = 1 - c16 / c19;
            const double c21 = c13 * c20;
            const double c22 = 0.06 * c16 + 1;
            const double c23 = std::pow(c22, -1);
            const double c24 = 0.06 * c16 * c23;
            const double c25 = horner(c24, 1, 3.77344, -0.2604463e2, 30.69913, -9.22695);
            const double c26 = Pi * rhob;
            const double c27 = 48. / c26;
            const double c28 = std::pow(c27, c3);
            const double c29 = ( 0.20548 * c28)  / 4. + 1;
            const double c30 = c28 / 4.;
            const double c31 = std::sqrt(c30);
            const double c32 = 0.0310907 * ( 14.1189 * c31 + ( 6.1977 * c28)  / 4. + 3.3662 * std::pow(c30, c8) + 0.62517 * std::pow(c30, 2)) ;
            const double c33 = 1. / c32;
            const double c34 = std::log1p(c33);
            const double c35 = 0.0310907 * c29 * c34;
            const double c36 = rhob * c35;
            const double c37 = std::pow(rhob, c14);
            const double c38 = gammabb * c37;
            const double c39 = std::pow(rhob, c17);
            const double c40 = 8 * taub * c39;
            const double c41 = 1 - c38 / c40;
            const double c42 = c36 * c41;
            const double c43 = 0.06 * c38 + 1;
            const double c44 = std::pow(c43, -1);
            const double c45 = 0.06 * c38 * c44;
            const double c46 = horner(c45, 1, 3.77344, -0.2604463e2, 30.69913, -9.22695);
            const double c47 = rhoa + rhob;
            const double c48 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c49 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c50 = c48 * c49;
            const double c51 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c52 = std::pow(c51, 2);
            const double c53 = c52 + 1;
            const double c54 = c50 * c53;
            const double c55 = Pi * c47;
            const double c56 = 48. / c55;
            const double c57 = std::pow(c56, c3);
            const double c58 = ( 0.11125 * c57)  / 4. + 1;
            const double c59 = c57 / 4.;
            const double c60 = std::sqrt(c59);
            const double c61 = std::pow(c59, c8);
            const double c62 = std::pow(c59, 2);
            const double c63 = 0.0337738 * ( 10.357 * c60 + ( 3.6231 * c57)  / 4. + 0.88026 * c61 + 0.49671 * c62) ;
            const double c64 = 1. / c63;
            const double c65 = std::log1p(c64);
            const double c66 = c58 * c65;
            const double c67 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c68 = 4. / 3.;
            const double c69 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c70 = std::pow(c67, c68) + std::pow(c69, c68) - 2.;
            const double c71 = 0.0337738 * c66 * c70;
            const double c72 = std::pow(2., c3) - 1.;
            const double c73 = 3.4198418683227306 * c72;
            const double c74 = ( 0.21370 * c57)  / 4. + 1;
            const double c75 = 0.0621814 * ( 7.5957 * c60 + ( 3.5876 * c57)  / 4. + 1.6382 * c61 + 0.49294 * c62) ;
            const double c76 = 1. / c75;
            const double c77 = std::log1p(c76);
            const double c78 = 0.0621814 * c74 * c77;
            const double c79 = std::pow(c51, 4);
            const double c80 = ( 0.20548 * c57)  / 4. + 1;
            const double c81 = 0.0310907 * ( 14.1189 * c60 + ( 6.1977 * c57)  / 4. + 3.3662 * c61 + 0.62517 * c62) ;
            const double c82 = 1. / c81;
            const double c83 = std::log1p(c82);
            const double c84 = c78 - 0.0310907 * c80 * c83;
            const double c85 = c84 * c70;
            const double c86 = 2. * c72;
            const double c87 = ( c54 * c71)  / c73 - c78 + ( c79 * c85)  / c86;
            const double c88 = c47 * c87 + c13 + c36;
            const double c89 = c16 + c38;
            const double c90 = 0.0031 * c89 + 1;
            const double c91 = std::pow(c90, -1);
            const double c92 = 0.0031 * c89 * c91;
            const double c93 = horner(c92, 1, 3.78569, -0.1415261e2, -7.46589, 17.94491);
            result.e = (rhoa >= eps ?  - c21 * c25 : 0.) + (rhob >= eps ?  - c42 * c46 : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c93 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c94 = c3 - 1;
            const double c95 = c3 * std::pow(c2, c94);
            const double c96 = -48. * Pi;
            const double c97 = std::pow(c1, 2);
            const double c98 = c96 / c97;
            const double c99 = c95 * c98;
            const double c100 = ( 0.20548 * c99)  / 4.;
            const double c101 = c99 / 4.;
            const double c102 = 2 * c7;
            const double c103 = c101 / c102;
            const double c104 = c8 - 1;
            const double c105 = c8 * std::pow(c6, c104);
            const double c106 = 0.0310907 * ( 0.141189e2 * c103 + ( 6.1977 * c99)  / 4. + 3.3662 * c105 * c101 + 0.62517 * 2 * c6 * c101) ;
            const double c107 =  - c106;
            const double c108 = std::pow(c9, 2);
            const double c109 = c107 / c108;
            const double c110 = c10 + 1;
            const double c111 = c109 / c110;
            const double c112 = 0.0310907 * ( c11 * c100 + c5 * c111) ;
            const double c113 = c12 + rhoa * c112;
            const double c114 = c14 - 1;
            const double c115 = c14 * std::pow(rhoa, c114);
            const double c116 = gammaaa * c115;
            const double c117 = c17 - 1;
            const double c118 = c17 * std::pow(rhoa, c117);
            const double c119 = 8 * taua * c118;
            const double c120 = c119 * c16;
            const double c121 = std::pow(c19, 2);
            const double c122 =  - ( c116 / c19 - c120 / c121) ;
            const double c123 = c20 * c113 + c13 * c122;
            const double c124 = horner(c24, 3.77344, -0.5208926e2, 0.9209739e2, -0.369078e2);
            const double c125 = std::pow(c22, -2);
            const double c126 = 0.06 * c116;
            const double c127 =  - c125 * c126;
            const double c128 = 0.06 * ( c23 * c116 + c16 * c127) ;
            const double c129 = c124 * c128;
            const double c130 = 2 * rhob;
            const double c131 = std::pow(c47, 2);
            const double c132 = c130 / c131;
            const double c133 = -2 * rhob;
            const double c134 = c133 / c131;
            const double c135 = c49 * c132 + c48 * c134;
            const double c136 = 2 * c51 * c132;
            const double c137 = c53 * c135 + c50 * c136;
            const double c138 = c3 * std::pow(c56, c94);
            const double c139 = std::pow(c55, 2);
            const double c140 = c96 / c139;
            const double c141 = c138 * c140;
            const double c142 = ( 0.11125 * c141)  / 4.;
            const double c143 = c141 / 4.;
            const double c144 = 2 * c60;
            const double c145 = c143 / c144;
            const double c146 = c8 * std::pow(c59, c104);
            const double c147 = c146 * c143;
            const double c148 = 2 * c59 * c143;
            const double c149 = 0.0337738 * ( 10.357 * c145 + ( 3.6231 * c141)  / 4. + 0.88026 * c147 + 0.49671 * c148) ;
            const double c150 =  - c149;
            const double c151 = std::pow(c63, 2);
            const double c152 = c150 / c151;
            const double c153 = c64 + 1;
            const double c154 = c152 / c153;
            const double c155 = c65 * c142 + c58 * c154;
            const double c156 = c70 * c155;
            const double c157 = c68 - 1;
            const double c158 = c68 * std::pow(c67, c157);
            const double c159 = 1.9999999999999998 * rhob;
            const double c160 = c159 / c131;
            const double c161 = c68 * std::pow(c69, c157);
            const double c162 = -1.9999999999999998 * rhob;
            const double c163 = c162 / c131;
            const double c164 = c158 * c160 + c161 * c163;
            const double c165 = 0.0337738 * ( c156 + c66 * c164) ;
            const double c166 = ( 0.2137 * c141)  / 4.;
            const double c167 = 0.0621814 * ( 7.5957 * c145 + ( 3.5876 * c141)  / 4. + 1.6382 * c147 + 0.49294 * c148) ;
            const double c168 =  - c167;
            const double c169 = std::pow(c75, 2);
            const double c170 = c168 / c169;
            const double c171 = c76 + 1;
            const double c172 = c170 / c171;
            const double c173 = 0.0621814 * ( c77 * c166 + c74 * c172) ;
            const double c174 = std::pow(c51, 3);
            const double c175 = 4 * c174 * c132;
            const double c176 = ( 0.20548 * c141)  / 4.;
            const double c177 = 0.0310907 * ( 0.141189e2 * c145 + ( 6.1977 * c141)  / 4. + 3.3662 * c147 + 0.62517 * c148) ;
            const double c178 =  - c177;
            const double c179 = std::pow(c81, 2);
            const double c180 = c178 / c179;
            const double c181 = c82 + 1;
            const double c182 = c180 / c181;
            const double c183 = c173 - 0.0310907 * ( c83 * c176 + c80 * c182) ;
            const double c184 = c70 * c183;
            const double c185 = c184 + c84 * c164;
            const double c186 = ( c71 * c137 + c54 * c165)  / c73 - c173 + ( c85 * c175 + c79 * c185)  / c86;
            const double c187 = c87 + c47 * c186 + c113;
            const double c188 = horner(c92, 3.78569, -0.2830522e2, -0.2239767e2, 0.7177964e2);
            const double c189 = std::pow(c90, -2);
            const double c190 = 0.0031 * c116;
            const double c191 =  - c189 * c190;
            const double c192 = 0.0031 * ( c91 * c116 + c89 * c191) ;
            const double c193 = c188 * c192;
            const double c194 = c3 * std::pow(c27, c94);
            const double c195 = std::pow(c26, 2);
            const double c196 = c96 / c195;
            const double c197 = c194 * c196;
            const double c198 = ( 0.20548 * c197)  / 4.;
            const double c199 = c197 / 4.;
            const double c200 = 2 * c31;
            const double c201 = c199 / c200;
            const double c202 = c8 * std::pow(c30, c104);
            const double c203 = 0.0310907 * ( 0.141189e2 * c201 + ( 6.1977 * c197)  / 4. + 3.3662 * c202 * c199 + 0.62517 * 2 * c30 * c199) ;
            const double c204 =  - c203;
            const double c205 = std::pow(c32, 2);
            const double c206 = c204 / c205;
            const double c207 = c33 + 1;
            const double c208 = c206 / c207;
            const double c209 = 0.0310907 * ( c34 * c198 + c29 * c208) ;
            const double c210 = c35 + rhob * c209;
            const double c211 = c14 * std::pow(rhob, c114);
            const double c212 = gammabb * c211;
            const double c213 = c17 * std::pow(rhob, c117);
            const double c214 = 8 * taub * c213;
            const double c215 = c214 * c38;
            const double c216 = std::pow(c40, 2);
            const double c217 =  - ( c212 / c40 - c215 / c216) ;
            const double c218 = c41 * c210 + c36 * c217;
            const double c219 = horner(c45, 3.77344, -0.5208926e2, 0.9209739e2, -0.369078e2);
            const double c220 = std::pow(c43, -2);
            const double c221 = 0.06 * c212;
            const double c222 =  - c220 * c221;
            const double c223 = 0.06 * ( c44 * c212 + c38 * c222) ;
            const double c224 = c219 * c223;
            const double c225 = -2 * rhoa;
            const double c226 = c225 / c131;
            const double c227 = 2 * rhoa;
            const double c228 = c227 / c131;
            const double c229 = c49 * c226 + c48 * c228;
            const double c230 = 2 * c51 * c226;
            const double c231 = c53 * c229 + c50 * c230;
            const double c232 = -1.9999999999999998 * rhoa;
            const double c233 = c232 / c131;
            const double c234 = 1.9999999999999998 * rhoa;
            const double c235 = c234 / c131;
            const double c236 = c158 * c233 + c161 * c235;
            const double c237 = 0.0337738 * ( c156 + c66 * c236) ;
            const double c238 = 4 * c174 * c226;
            const double c239 = c184 + c84 * c236;
            const double c240 = ( c71 * c231 + c54 * c237)  / c73 - c173 + ( c85 * c238 + c79 * c239)  / c86;
            const double c241 = c87 + c47 * c240 + c210;
            const double c242 = 0.0031 * c212;
            const double c243 =  - c189 * c242;
            const double c244 = 0.0031 * ( c91 * c212 + c89 * c243) ;
            const double c245 = c188 * c244;
            const double c246 =  - c15 / c19;
            const double c247 = c13 * c246;
            const double c248 = 0.06 * c15;
            const double c249 =  - c125 * c248;
            const double c250 = 0.06 * ( c23 * c15 + c16 * c249) ;
            const double c251 = c124 * c250;
            const double c252 = 0.0031 * c15;
            const double c253 =  - c189 * c252;
            const double c254 = 0.0031 * ( c91 * c15 + c89 * c253) ;
            const double c255 = c188 * c254;
            const double c256 =  - c37 / c40;
            const double c257 = c36 * c256;
            const double c258 = 0.06 * c37;
            const double c259 =  - c220 * c258;
            const double c260 = 0.06 * ( c44 * c37 + c38 * c259) ;
            const double c261 = c219 * c260;
            const double c262 = 0.0031 * c37;
            const double c263 =  - c189 * c262;
            const double c264 = 0.0031 * ( c91 * c37 + c89 * c263) ;
            const double c265 = c188 * c264;
            const double c266 = 8 * c18;
            const double c267 =  - c266 * c16;
            const double c268 =  - c267 / c121;
            const double c269 = c13 * c268;
            const double c270 = 8 * c39;
            const double c271 =  - c270 * c38;
            const double c272 =  - c271 / c216;
            const double c273 = c36 * c272;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c25 * c123 + c21 * c129)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c93 * c187 + c88 * c193 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c46 * c218 + c42 * c224)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c93 * c241 + c88 * c245 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c25 * c247 + c21 * c251)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c255 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c46 * c257 + c42 * c261)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * c265 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ?  - c25 * c269 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ?  - c46 * c273 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c274 = c94 - 1;
            const double c275 = c98 * c3 * c94 * std::pow(c2, c274) * c98 + c95 * (  - 2 * c1 * Pi * c96)  / std::pow(c97, 2);
            const double c276 = c275 / 4.;
            const double c277 = c104 - 1;
            const double c278 = c112 + c112 + rhoa * 0.0310907 * ( c100 * c111 + c11 * ( 0.20548 * c275)  / 4. + c111 * c100 + c5 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c276 / c102 - ( 2 * c103 * c101)  / std::pow(c102, 2))  + ( 6.1977 * c275)  / 4. + 3.3662 * ( c101 * c8 * c104 * std::pow(c6, c277) * c101 + c105 * c276)  + 0.62517 * 2 * ( std::pow(c101, 2) + c6 * c276) ) )  / c108 - ( 2 * c9 * c106 * c107)  / std::pow(c108, 2))  / c110 - std::pow(c109, 2) / std::pow(c110, 2)) ) ;
            const double c279 = c114 - 1;
            const double c280 = gammaaa * c14 * c114 * std::pow(rhoa, c279);
            const double c281 = c119 * c116;
            const double c282 = c117 - 1;
            const double c283 = std::pow(c121, 2);
            const double c284 = horner(c24, -0.5208926e2, 0.18419478e3, -0.1107234e3);
            const double c285 = std::pow(c22, -3);
            const double c286 = 2 * c47;
            const double c287 = c286 * c130;
            const double c288 = std::pow(c131, 2);
            const double c289 = (  - c287)  / c288;
            const double c290 = c286 * c133;
            const double c291 = c140 * c3 * c94 * std::pow(c56, c274) * c140 + c138 * (  - 2 * c55 * Pi * c96)  / std::pow(c139, 2);
            const double c292 = c291 / 4.;
            const double c293 = c292 / c144 - ( 2 * c145 * c143)  / std::pow(c144, 2);
            const double c294 = c143 * c8 * c104 * std::pow(c59, c277) * c143 + c146 * c292;
            const double c295 = 2 * ( std::pow(c143, 2) + c59 * c292) ;
            const double c296 = c70 * ( c142 * c154 + c65 * ( 0.11125 * c291)  / 4. + c154 * c142 + c58 * ( ( (  - 0.0337738 * ( 10.357 * c293 + ( 3.6231 * c291)  / 4. + 0.88026 * c294 + 0.49671 * c295) )  / c151 - ( 2 * c63 * c149 * c150)  / std::pow(c151, 2))  / c153 - std::pow(c152, 2) / std::pow(c153, 2)) ) ;
            const double c297 = c164 * c155;
            const double c298 = c157 - 1;
            const double c299 = c157 * std::pow(c67, c298);
            const double c300 = c286 * c159;
            const double c301 = c157 * std::pow(c69, c298);
            const double c302 = c286 * c162;
            const double c303 = c160 * c68 * c299 * c160 + c158 * (  - c300)  / c288 + c163 * c68 * c301 * c163 + c161 * (  - c302)  / c288;
            const double c304 = 0.0621814 * ( c166 * c172 + c77 * ( 0.2137 * c291)  / 4. + c172 * c166 + c74 * ( ( (  - 0.0621814 * ( 7.5957 * c293 + ( 3.5876 * c291)  / 4. + 1.6382 * c294 + 0.49294 * c295) )  / c169 - ( 2 * c75 * c167 * c168)  / std::pow(c169, 2))  / c171 - std::pow(c170, 2) / std::pow(c171, 2)) ) ;
            const double c305 = c70 * ( c304 - 0.0310907 * ( c176 * c182 + c83 * ( 0.20548 * c291)  / 4. + c182 * c176 + c80 * ( ( (  - 0.0310907 * ( 0.141189e2 * c293 + ( 6.1977 * c291)  / 4. + 3.3662 * c294 + 0.62517 * c295) )  / c179 - ( 2 * c81 * c177 * c178)  / std::pow(c179, 2))  / c181 - std::pow(c180, 2) / std::pow(c181, 2)) ) ) ;
            const double c306 = c164 * c183;
            const double c307 = horner(c92, -0.2830522e2, -0.4479534e2, 0.21533892e3);
            const double c308 = std::pow(c90, -3);
            const double c309 = 2 / c131;
            const double c310 = c309 - c287 / c288;
            const double c311 = c155 * c236 + c296;
            const double c312 = c68 * c299 * c233;
            const double c313 = 1.9999999999999998 / c131;
            const double c314 = c68 * c301 * c235;
            const double c315 = c160 * c312 + c158 * ( c313 - c300 / c288)  + c163 * c314 + c161 * (  - ( c313 + c302 / c288) ) ;
            const double c316 = 3 * c52 * c226;
            const double c317 = c183 * c236 + c305;
            const double c318 = c307 * c244;
            const double c319 = -2 * c308 * c242;
            const double c320 = c284 * c250;
            const double c321 = -2 * c285 * c248;
            const double c322 = c307 * c254;
            const double c323 = -2 * c308 * c252;
            const double c324 = c307 * c264;
            const double c325 = -2 * c308 * c262;
            const double c326 = 2 * c19 * c266;
            const double c327 = c196 * c3 * c94 * std::pow(c27, c274) * c196 + c194 * (  - 2 * c26 * Pi * c96)  / std::pow(c195, 2);
            const double c328 = c327 / 4.;
            const double c329 = c209 + c209 + rhob * 0.0310907 * ( c198 * c208 + c34 * ( 0.20548 * c327)  / 4. + c208 * c198 + c29 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c328 / c200 - ( 2 * c201 * c199)  / std::pow(c200, 2))  + ( 6.1977 * c327)  / 4. + 3.3662 * ( c199 * c8 * c104 * std::pow(c30, c277) * c199 + c202 * c328)  + 0.62517 * 2 * ( std::pow(c199, 2) + c30 * c328) ) )  / c205 - ( 2 * c32 * c203 * c204)  / std::pow(c205, 2))  / c207 - std::pow(c206, 2) / std::pow(c207, 2)) ) ;
            const double c330 = gammabb * c14 * c114 * std::pow(rhob, c279);
            const double c331 = c214 * c212;
            const double c332 = std::pow(c216, 2);
            const double c333 = horner(c45, -0.5208926e2, 0.18419478e3, -0.1107234e3);
            const double c334 = std::pow(c43, -3);
            const double c335 = (  - c286 * c225)  / c288;
            const double c336 = c233 * c312 + c158 * (  - c286 * c232)  / c288 + c235 * c314 + c161 * (  - c286 * c234)  / c288;
            const double c337 = c333 * c260;
            const double c338 = -2 * c334 * c258;
            const double c339 = 2 * c40 * c270;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c123 * c129 + c25 * ( c113 * c122 + c20 * c278 + c122 * c113 + c13 * (  - ( c280 / c19 - c281 / c121 - ( ( c16 * 8 * taua * c17 * c117 * std::pow(rhoa, c282) + c281)  / c121 - ( 2 * c19 * c119 * c120)  / c283) ) ) )  + c129 * c123 + c21 * ( c128 * c284 * c128 + c124 * 0.06 * ( c116 * c127 + c23 * c280 + c127 * c116 + c16 * (  - ( c126 * -2 * c285 * c126 + c125 * 0.06 * c280) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c187 * c193 + c93 * ( c186 + c186 + c47 * ( ( c137 * c165 + c71 * ( c135 * c136 + c53 * ( c132 * c134 + c49 * c289 + c134 * c132 + c48 * (  - c290)  / c288)  + c136 * c135 + c50 * 2 * ( std::pow(c132, 2) + c51 * c289) )  + c165 * c137 + c54 * 0.0337738 * ( c155 * c164 + c296 + c297 + c66 * c303) )  / c73 - c304 + ( c175 * c185 + c85 * 4 * ( c132 * 3 * c52 * c132 + c174 * c289)  + c185 * c175 + c79 * ( c183 * c164 + c305 + c306 + c84 * c303) )  / c86)  + c278)  + c193 * c187 + c88 * ( c192 * c307 * c192 + c188 * 0.0031 * ( c116 * c191 + c91 * c280 + c191 * c116 + c89 * (  - ( c190 * -2 * c308 * c190 + c189 * 0.0031 * c280) ) ) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c187 * c245 + c93 * ( c240 + c186 + c47 * ( ( c137 * c237 + c71 * ( c135 * c230 + c53 * ( c132 * c228 + c49 * c310 + c134 * c226 + c48 * (  - ( c309 + c290 / c288) ) )  + c136 * c229 + c50 * 2 * ( c132 * c226 + c51 * c310) )  + c165 * c231 + c54 * 0.0337738 * ( c311 + c297 + c66 * c315) )  / c73 - c304 + ( c175 * c239 + c85 * 4 * ( c132 * c316 + c174 * c310)  + c185 * c238 + c79 * ( c317 + c306 + c84 * c315) )  / c86) )  + c193 * c241 + c88 * ( c192 * c318 + c188 * 0.0031 * ( c116 * c243 + c191 * c212 + c89 * (  - c190 * c319) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c123 * c251 + c25 * ( c113 * c246 + c13 * (  - ( c115 / c19 - ( c119 * c15)  / c121) ) )  + c129 * c247 + c21 * ( c128 * c320 + c124 * 0.06 * ( c116 * c249 + c23 * c115 + c127 * c15 + c16 * (  - ( c126 * c321 + c125 * 0.06 * c115) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c187 * c255 + c88 * ( c192 * c322 + c188 * 0.0031 * ( c116 * c253 + c91 * c115 + c191 * c15 + c89 * (  - ( c190 * c323 + c189 * 0.0031 * c115) ) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c187 * c265 + c88 * ( c192 * c324 + c188 * 0.0031 * ( c116 * c263 + c191 * c37 + c89 * (  - c190 * c325) ) )  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ?  - ( c25 * ( c113 * c268 + c13 * (  - ( (  - c266 * c116)  / c121 - ( ( c16 * 8 * c118)  / c121 - ( c326 * c120)  / c283) ) ) )  + c129 * c269)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c218 * c224 + c46 * ( c210 * c217 + c41 * c329 + c217 * c210 + c36 * (  - ( c330 / c40 - c331 / c216 - ( ( c38 * 8 * taub * c17 * c117 * std::pow(rhob, c282) + c331)  / c216 - ( 2 * c40 * c214 * c215)  / c332) ) ) )  + c224 * c218 + c42 * ( c223 * c333 * c223 + c219 * 0.06 * ( c212 * c222 + c44 * c330 + c222 * c212 + c38 * (  - ( c221 * -2 * c334 * c221 + c220 * 0.06 * c330) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c241 * c245 + c93 * ( c240 + c240 + c47 * ( ( c231 * c237 + c71 * ( c229 * c230 + c53 * ( c226 * c228 + c49 * c335 + c228 * c226 + c48 * (  - c286 * c227)  / c288)  + c230 * c229 + c50 * 2 * ( std::pow(c226, 2) + c51 * c335) )  + c237 * c231 + c54 * 0.0337738 * ( c311 + c236 * c155 + c66 * c336) )  / c73 - c304 + ( c238 * c239 + c85 * 4 * ( c226 * c316 + c174 * c335)  + c239 * c238 + c79 * ( c317 + c236 * c183 + c84 * c336) )  / c86)  + c329)  + c245 * c241 + c88 * ( c244 * c318 + c188 * 0.0031 * ( c212 * c243 + c91 * c330 + c243 * c212 + c89 * (  - ( c242 * c319 + c189 * 0.0031 * c330) ) ) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c241 * c255 + c88 * ( c244 * c322 + c188 * 0.0031 * ( c212 * c253 + c243 * c15 + c89 * (  - c242 * c323) ) )  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c218 * c261 + c46 * ( c210 * c256 + c36 * (  - ( c211 / c40 - ( c214 * c37)  / c216) ) )  + c224 * c257 + c42 * ( c223 * c337 + c219 * 0.06 * ( c212 * c259 + c44 * c211 + c222 * c37 + c38 * (  - ( c221 * c338 + c220 * 0.06 * c211) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c241 * c265 + c88 * ( c244 * c324 + c188 * 0.0031 * ( c212 * c263 + c91 * c211 + c243 * c37 + c89 * (  - ( c242 * c325 + c189 * 0.0031 * c211) ) ) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ?  - ( c46 * ( c210 * c272 + c36 * (  - ( (  - c270 * c212)  / c216 - ( ( c38 * 8 * c213)  / c216 - ( c339 * c215)  / c332) ) ) )  + c224 * c273)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c247 * c251 + c251 * c247 + c21 * ( c250 * c320 + c124 * 0.06 * ( c15 * c249 + c249 * c15 + c16 * (  - c248 * c321) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * ( c254 * c322 + c188 * 0.0031 * ( c15 * c253 + c253 * c15 + c89 * (  - c252 * c323) ) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c88 * ( c254 * c324 + c188 * 0.0031 * ( c15 * c263 + c253 * c37 + c89 * (  - c252 * c325) ) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ?  - ( c25 * c13 * (  - (  - c266 * c15)  / c121)  + c251 * c269)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c257 * c261 + c261 * c257 + c42 * ( c260 * c337 + c219 * 0.06 * ( c37 * c259 + c259 * c37 + c38 * (  - c258 * c338) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c88 * ( c264 * c324 + c188 * 0.0031 * ( c37 * c263 + c263 * c37 + c89 * (  - c262 * c325) ) )  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ?  - ( c46 * c36 * (  - (  - c270 * c37)  / c216)  + c261 * c273)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ?  - c25 * c13 * (  - (  - c326 * c267)  / c283)  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ?  - c46 * c36 * (  - (  - c339 * c271)  / c332)  : 0.);


            return result;
        }
    }
}

