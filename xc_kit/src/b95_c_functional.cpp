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
        XCFunctionalData b95_c_functional(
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

            const double c1 = -8. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = gammaaa * c2;
            const double c4 = 0.038 * c3 + 1;
            const double c5 = std::pow(c4, -2);
            const double c6 = Pi * rhoa;
            const double c7 = 48. / c6;
            const double c8 = 1. / 3.;
            const double c9 = std::pow(c7, c8);
            const double c10 = ( 0.20548 * c9)  / 4. + 1;
            const double c11 = c9 / 4.;
            const double c12 = std::sqrt(c11);
            const double c13 = 3. / 2.;
            const double c14 = 0.0310907 * ( 14.1189 * c12 + ( 6.1977 * c9)  / 4. + 3.3662 * std::pow(c11, c13) + 0.62517 * std::pow(c11, 2)) ;
            const double c15 = 1. / c14;
            const double c16 = std::log1p(c15);
            const double c17 = 0.0310907 * c10 * c16;
            const double c18 = rhoa * c17;
            const double c19 = -5. / 3.;
            const double c20 = std::pow(rhoa, c19);
            const double c21 = taua * c20 - c3 / 8;
            const double c22 = c18 * c21;
            const double c23 = std::pow(rhob, c1);
            const double c24 = gammabb * c23;
            const double c25 = 0.038 * c24 + 1;
            const double c26 = std::pow(c25, -2);
            const double c27 = Pi * rhob;
            const double c28 = 48. / c27;
            const double c29 = std::pow(c28, c8);
            const double c30 = ( 0.20548 * c29)  / 4. + 1;
            const double c31 = c29 / 4.;
            const double c32 = std::sqrt(c31);
            const double c33 = 0.0310907 * ( 14.1189 * c32 + ( 6.1977 * c29)  / 4. + 3.3662 * std::pow(c31, c13) + 0.62517 * std::pow(c31, 2)) ;
            const double c34 = 1. / c33;
            const double c35 = std::log1p(c34);
            const double c36 = 0.0310907 * c30 * c35;
            const double c37 = rhob * c36;
            const double c38 = std::pow(rhob, c19);
            const double c39 = taub * c38 - c24 / 8;
            const double c40 = c37 * c39;
            const double c41 = rhoa + rhob;
            const double c42 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c43 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c44 = c42 * c43;
            const double c45 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c46 = std::pow(c45, 2);
            const double c47 = c46 + 1;
            const double c48 = c44 * c47;
            const double c49 = Pi * c41;
            const double c50 = 48. / c49;
            const double c51 = std::pow(c50, c8);
            const double c52 = ( 0.11125 * c51)  / 4. + 1;
            const double c53 = c51 / 4.;
            const double c54 = std::sqrt(c53);
            const double c55 = std::pow(c53, c13);
            const double c56 = std::pow(c53, 2);
            const double c57 = 0.0337738 * ( 10.357 * c54 + ( 3.6231 * c51)  / 4. + 0.88026 * c55 + 0.49671 * c56) ;
            const double c58 = 1. / c57;
            const double c59 = std::log1p(c58);
            const double c60 = c52 * c59;
            const double c61 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c62 = 4. / 3.;
            const double c63 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c64 = std::pow(c61, c62) + std::pow(c63, c62) - 2.;
            const double c65 = 0.0337738 * c60 * c64;
            const double c66 = std::pow(2., c8) - 1.;
            const double c67 = 3.4198418683227306 * c66;
            const double c68 = ( 0.21370 * c51)  / 4. + 1;
            const double c69 = 0.0621814 * ( 7.5957 * c54 + ( 3.5876 * c51)  / 4. + 1.6382 * c55 + 0.49294 * c56) ;
            const double c70 = 1. / c69;
            const double c71 = std::log1p(c70);
            const double c72 = 0.0621814 * c68 * c71;
            const double c73 = std::pow(c45, 4);
            const double c74 = ( 0.20548 * c51)  / 4. + 1;
            const double c75 = 0.0310907 * ( 14.1189 * c54 + ( 6.1977 * c51)  / 4. + 3.3662 * c55 + 0.62517 * c56) ;
            const double c76 = 1. / c75;
            const double c77 = std::log1p(c76);
            const double c78 = c72 - 0.0310907 * c74 * c77;
            const double c79 = c78 * c64;
            const double c80 = 2. * c66;
            const double c81 = ( c48 * c65)  / c67 - c72 + ( c73 * c79)  / c80;
            const double c82 = c41 * c81 + c18 + c37;
            const double c83 = 0.0031 * ( c3 + c24)  + 1;
            const double c84 = std::pow(c83, -1);
            result.e = (rhoa >= eps ? (  - c5 * c22)  / 4.5577998723455969 : 0.) + (rhob >= eps ? (  - c26 * c40)  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * c84 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c85 = std::pow(c4, -3);
            const double c86 = c1 - 1;
            const double c87 = c1 * std::pow(rhoa, c86);
            const double c88 = gammaaa * c87;
            const double c89 = 0.038 * c88;
            const double c90 = -2 * c85 * c89;
            const double c91 = c8 - 1;
            const double c92 = c8 * std::pow(c7, c91);
            const double c93 = -48. * Pi;
            const double c94 = std::pow(c6, 2);
            const double c95 = c93 / c94;
            const double c96 = c92 * c95;
            const double c97 = ( 0.20548 * c96)  / 4.;
            const double c98 = c96 / 4.;
            const double c99 = 2 * c12;
            const double c100 = c98 / c99;
            const double c101 = c13 - 1;
            const double c102 = c13 * std::pow(c11, c101);
            const double c103 = 0.0310907 * ( 0.141189e2 * c100 + ( 6.1977 * c96)  / 4. + 3.3662 * c102 * c98 + 0.62517 * 2 * c11 * c98) ;
            const double c104 =  - c103;
            const double c105 = std::pow(c14, 2);
            const double c106 = c104 / c105;
            const double c107 = c15 + 1;
            const double c108 = c106 / c107;
            const double c109 = 0.0310907 * ( c16 * c97 + c10 * c108) ;
            const double c110 = c17 + rhoa * c109;
            const double c111 = c19 - 1;
            const double c112 = c19 * std::pow(rhoa, c111);
            const double c113 = taua * c112 - c88 / 8;
            const double c114 = c21 * c110 + c18 * c113;
            const double c115 = 2 * rhob;
            const double c116 = std::pow(c41, 2);
            const double c117 = c115 / c116;
            const double c118 = -2 * rhob;
            const double c119 = c118 / c116;
            const double c120 = c43 * c117 + c42 * c119;
            const double c121 = 2 * c45 * c117;
            const double c122 = c47 * c120 + c44 * c121;
            const double c123 = c8 * std::pow(c50, c91);
            const double c124 = std::pow(c49, 2);
            const double c125 = c93 / c124;
            const double c126 = c123 * c125;
            const double c127 = ( 0.11125 * c126)  / 4.;
            const double c128 = c126 / 4.;
            const double c129 = 2 * c54;
            const double c130 = c128 / c129;
            const double c131 = c13 * std::pow(c53, c101);
            const double c132 = c131 * c128;
            const double c133 = 2 * c53 * c128;
            const double c134 = 0.0337738 * ( 10.357 * c130 + ( 3.6231 * c126)  / 4. + 0.88026 * c132 + 0.49671 * c133) ;
            const double c135 =  - c134;
            const double c136 = std::pow(c57, 2);
            const double c137 = c135 / c136;
            const double c138 = c58 + 1;
            const double c139 = c137 / c138;
            const double c140 = c59 * c127 + c52 * c139;
            const double c141 = c64 * c140;
            const double c142 = c62 - 1;
            const double c143 = c62 * std::pow(c61, c142);
            const double c144 = 1.9999999999999998 * rhob;
            const double c145 = c144 / c116;
            const double c146 = c62 * std::pow(c63, c142);
            const double c147 = -1.9999999999999998 * rhob;
            const double c148 = c147 / c116;
            const double c149 = c143 * c145 + c146 * c148;
            const double c150 = 0.0337738 * ( c141 + c60 * c149) ;
            const double c151 = ( 0.2137 * c126)  / 4.;
            const double c152 = 0.0621814 * ( 7.5957 * c130 + ( 3.5876 * c126)  / 4. + 1.6382 * c132 + 0.49294 * c133) ;
            const double c153 =  - c152;
            const double c154 = std::pow(c69, 2);
            const double c155 = c153 / c154;
            const double c156 = c70 + 1;
            const double c157 = c155 / c156;
            const double c158 = 0.0621814 * ( c71 * c151 + c68 * c157) ;
            const double c159 = std::pow(c45, 3);
            const double c160 = 4 * c159 * c117;
            const double c161 = ( 0.20548 * c126)  / 4.;
            const double c162 = 0.0310907 * ( 0.141189e2 * c130 + ( 6.1977 * c126)  / 4. + 3.3662 * c132 + 0.62517 * c133) ;
            const double c163 =  - c162;
            const double c164 = std::pow(c75, 2);
            const double c165 = c163 / c164;
            const double c166 = c76 + 1;
            const double c167 = c165 / c166;
            const double c168 = c158 - 0.0310907 * ( c77 * c161 + c74 * c167) ;
            const double c169 = c64 * c168;
            const double c170 = c169 + c78 * c149;
            const double c171 = ( c65 * c122 + c48 * c150)  / c67 - c158 + ( c79 * c160 + c73 * c170)  / c80;
            const double c172 = c81 + c41 * c171 + c110;
            const double c173 = std::pow(c83, -2);
            const double c174 = 0.0031 * c88;
            const double c175 =  - c173 * c174;
            const double c176 = std::pow(c25, -3);
            const double c177 = c1 * std::pow(rhob, c86);
            const double c178 = gammabb * c177;
            const double c179 = 0.038 * c178;
            const double c180 = -2 * c176 * c179;
            const double c181 = c8 * std::pow(c28, c91);
            const double c182 = std::pow(c27, 2);
            const double c183 = c93 / c182;
            const double c184 = c181 * c183;
            const double c185 = ( 0.20548 * c184)  / 4.;
            const double c186 = c184 / 4.;
            const double c187 = 2 * c32;
            const double c188 = c186 / c187;
            const double c189 = c13 * std::pow(c31, c101);
            const double c190 = 0.0310907 * ( 0.141189e2 * c188 + ( 6.1977 * c184)  / 4. + 3.3662 * c189 * c186 + 0.62517 * 2 * c31 * c186) ;
            const double c191 =  - c190;
            const double c192 = std::pow(c33, 2);
            const double c193 = c191 / c192;
            const double c194 = c34 + 1;
            const double c195 = c193 / c194;
            const double c196 = 0.0310907 * ( c35 * c185 + c30 * c195) ;
            const double c197 = c36 + rhob * c196;
            const double c198 = c19 * std::pow(rhob, c111);
            const double c199 = taub * c198 - c178 / 8;
            const double c200 = c39 * c197 + c37 * c199;
            const double c201 = -2 * rhoa;
            const double c202 = c201 / c116;
            const double c203 = 2 * rhoa;
            const double c204 = c203 / c116;
            const double c205 = c43 * c202 + c42 * c204;
            const double c206 = 2 * c45 * c202;
            const double c207 = c47 * c205 + c44 * c206;
            const double c208 = -1.9999999999999998 * rhoa;
            const double c209 = c208 / c116;
            const double c210 = 1.9999999999999998 * rhoa;
            const double c211 = c210 / c116;
            const double c212 = c143 * c209 + c146 * c211;
            const double c213 = 0.0337738 * ( c141 + c60 * c212) ;
            const double c214 = 4 * c159 * c202;
            const double c215 = c169 + c78 * c212;
            const double c216 = ( c65 * c207 + c48 * c213)  / c67 - c158 + ( c79 * c214 + c73 * c215)  / c80;
            const double c217 = c81 + c41 * c216 + c197;
            const double c218 = 0.0031 * c178;
            const double c219 =  - c173 * c218;
            const double c220 = 0.038 * c2;
            const double c221 = -2 * c85 * c220;
            const double c222 =  - c2 / 8;
            const double c223 = c18 * c222;
            const double c224 = 0.0031 * c2;
            const double c225 =  - c173 * c224;
            const double c226 = 0.038 * c23;
            const double c227 = -2 * c176 * c226;
            const double c228 =  - c23 / 8;
            const double c229 = c37 * c228;
            const double c230 = 0.0031 * c23;
            const double c231 =  - c173 * c230;
            const double c232 = c18 * c20;
            const double c233 = c37 * c38;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? (  - ( c22 * c90 + c5 * c114) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c84 * c172 + c82 * c175 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? (  - ( c40 * c180 + c26 * c200) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c84 * c217 + c82 * c219 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? (  - ( c22 * c221 + c5 * c223) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * c225 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? (  - ( c40 * c227 + c26 * c229) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * c231 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? (  - c5 * c232)  / 4.5577998723455969 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? (  - c26 * c233)  / 4.5577998723455969 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c234 = std::pow(c4, -4);
            const double c235 = c86 - 1;
            const double c236 = gammaaa * c1 * c86 * std::pow(rhoa, c235);
            const double c237 = c91 - 1;
            const double c238 = c95 * c8 * c91 * std::pow(c7, c237) * c95 + c92 * (  - 2 * c6 * Pi * c93)  / std::pow(c94, 2);
            const double c239 = c238 / 4.;
            const double c240 = c101 - 1;
            const double c241 = c109 + c109 + rhoa * 0.0310907 * ( c97 * c108 + c16 * ( 0.20548 * c238)  / 4. + c108 * c97 + c10 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c239 / c99 - ( 2 * c100 * c98)  / std::pow(c99, 2))  + ( 6.1977 * c238)  / 4. + 3.3662 * ( c98 * c13 * c101 * std::pow(c11, c240) * c98 + c102 * c239)  + 0.62517 * 2 * ( std::pow(c98, 2) + c11 * c239) ) )  / c105 - ( 2 * c14 * c103 * c104)  / std::pow(c105, 2))  / c107 - std::pow(c106, 2) / std::pow(c107, 2)) ) ;
            const double c242 = c111 - 1;
            const double c243 = 2 * c41;
            const double c244 = c243 * c115;
            const double c245 = std::pow(c116, 2);
            const double c246 = (  - c244)  / c245;
            const double c247 = c243 * c118;
            const double c248 = c125 * c8 * c91 * std::pow(c50, c237) * c125 + c123 * (  - 2 * c49 * Pi * c93)  / std::pow(c124, 2);
            const double c249 = c248 / 4.;
            const double c250 = c249 / c129 - ( 2 * c130 * c128)  / std::pow(c129, 2);
            const double c251 = c128 * c13 * c101 * std::pow(c53, c240) * c128 + c131 * c249;
            const double c252 = 2 * ( std::pow(c128, 2) + c53 * c249) ;
            const double c253 = c64 * ( c127 * c139 + c59 * ( 0.11125 * c248)  / 4. + c139 * c127 + c52 * ( ( (  - 0.0337738 * ( 10.357 * c250 + ( 3.6231 * c248)  / 4. + 0.88026 * c251 + 0.49671 * c252) )  / c136 - ( 2 * c57 * c134 * c135)  / std::pow(c136, 2))  / c138 - std::pow(c137, 2) / std::pow(c138, 2)) ) ;
            const double c254 = c149 * c140;
            const double c255 = c142 - 1;
            const double c256 = c142 * std::pow(c61, c255);
            const double c257 = c243 * c144;
            const double c258 = c142 * std::pow(c63, c255);
            const double c259 = c243 * c147;
            const double c260 = c145 * c62 * c256 * c145 + c143 * (  - c257)  / c245 + c148 * c62 * c258 * c148 + c146 * (  - c259)  / c245;
            const double c261 = 0.0621814 * ( c151 * c157 + c71 * ( 0.2137 * c248)  / 4. + c157 * c151 + c68 * ( ( (  - 0.0621814 * ( 7.5957 * c250 + ( 3.5876 * c248)  / 4. + 1.6382 * c251 + 0.49294 * c252) )  / c154 - ( 2 * c69 * c152 * c153)  / std::pow(c154, 2))  / c156 - std::pow(c155, 2) / std::pow(c156, 2)) ) ;
            const double c262 = c64 * ( c261 - 0.0310907 * ( c161 * c167 + c77 * ( 0.20548 * c248)  / 4. + c167 * c161 + c74 * ( ( (  - 0.0310907 * ( 0.141189e2 * c250 + ( 6.1977 * c248)  / 4. + 3.3662 * c251 + 0.62517 * c252) )  / c164 - ( 2 * c75 * c162 * c163)  / std::pow(c164, 2))  / c166 - std::pow(c165, 2) / std::pow(c166, 2)) ) ) ;
            const double c263 = c149 * c168;
            const double c264 = std::pow(c83, -3);
            const double c265 = 2 / c116;
            const double c266 = c265 - c244 / c245;
            const double c267 = c140 * c212 + c253;
            const double c268 = c62 * c256 * c209;
            const double c269 = 1.9999999999999998 / c116;
            const double c270 = c62 * c258 * c211;
            const double c271 = c145 * c268 + c143 * ( c269 - c257 / c245)  + c148 * c270 + c146 * (  - ( c269 + c259 / c245) ) ;
            const double c272 = 3 * c46 * c202;
            const double c273 = c168 * c212 + c262;
            const double c274 = -2 * c264 * c218;
            const double c275 = -3 * c234 * c220;
            const double c276 = -2 * c264 * c224;
            const double c277 = -2 * c264 * c230;
            const double c278 = std::pow(c25, -4);
            const double c279 = gammabb * c1 * c86 * std::pow(rhob, c235);
            const double c280 = c183 * c8 * c91 * std::pow(c28, c237) * c183 + c181 * (  - 2 * c27 * Pi * c93)  / std::pow(c182, 2);
            const double c281 = c280 / 4.;
            const double c282 = c196 + c196 + rhob * 0.0310907 * ( c185 * c195 + c35 * ( 0.20548 * c280)  / 4. + c195 * c185 + c30 * ( ( (  - 0.0310907 * ( 0.141189e2 * ( c281 / c187 - ( 2 * c188 * c186)  / std::pow(c187, 2))  + ( 6.1977 * c280)  / 4. + 3.3662 * ( c186 * c13 * c101 * std::pow(c31, c240) * c186 + c189 * c281)  + 0.62517 * 2 * ( std::pow(c186, 2) + c31 * c281) ) )  / c192 - ( 2 * c33 * c190 * c191)  / std::pow(c192, 2))  / c194 - std::pow(c193, 2) / std::pow(c194, 2)) ) ;
            const double c283 = (  - c243 * c201)  / c245;
            const double c284 = c209 * c268 + c143 * (  - c243 * c208)  / c245 + c211 * c270 + c146 * (  - c243 * c210)  / c245;
            const double c285 = -3 * c278 * c226;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? (  - ( c90 * c114 + c22 * -2 * ( c89 * -3 * c234 * c89 + c85 * 0.038 * c236)  + c114 * c90 + c5 * ( c110 * c113 + c21 * c241 + c113 * c110 + c18 * ( taua * c19 * c111 * std::pow(rhoa, c242) - c236 / 8) ) ) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c172 * c175 + c84 * ( c171 + c171 + c41 * ( ( c122 * c150 + c65 * ( c120 * c121 + c47 * ( c117 * c119 + c43 * c246 + c119 * c117 + c42 * (  - c247)  / c245)  + c121 * c120 + c44 * 2 * ( std::pow(c117, 2) + c45 * c246) )  + c150 * c122 + c48 * 0.0337738 * ( c140 * c149 + c253 + c254 + c60 * c260) )  / c67 - c261 + ( c160 * c170 + c79 * 4 * ( c117 * 3 * c46 * c117 + c159 * c246)  + c170 * c160 + c73 * ( c168 * c149 + c262 + c263 + c78 * c260) )  / c80)  + c241)  + c175 * c172 + c82 * (  - ( c174 * -2 * c264 * c174 + c173 * 0.0031 * c236) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c172 * c219 + c84 * ( c216 + c171 + c41 * ( ( c122 * c213 + c65 * ( c120 * c206 + c47 * ( c117 * c204 + c43 * c266 + c119 * c202 + c42 * (  - ( c265 + c247 / c245) ) )  + c121 * c205 + c44 * 2 * ( c117 * c202 + c45 * c266) )  + c150 * c207 + c48 * 0.0337738 * ( c267 + c254 + c60 * c271) )  / c67 - c261 + ( c160 * c215 + c79 * 4 * ( c117 * c272 + c159 * c266)  + c170 * c214 + c73 * ( c273 + c263 + c78 * c271) )  / c80) )  + c175 * c217 + c82 * (  - c174 * c274)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? (  - ( c90 * c223 + c22 * -2 * ( c89 * c275 + c85 * 0.038 * c87)  + c114 * c221 + c5 * ( c110 * c222 + c18 * (  - c87 / 8) ) ) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c172 * c225 + c82 * (  - ( c174 * c276 + c173 * 0.0031 * c87) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c172 * c231 + c82 * (  - c174 * c277)  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? (  - ( c90 * c232 + c5 * ( c110 * c20 + c18 * c112) ) )  / 4.5577998723455969 : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? (  - ( c180 * c200 + c40 * -2 * ( c179 * -3 * c278 * c179 + c176 * 0.038 * c279)  + c200 * c180 + c26 * ( c197 * c199 + c39 * c282 + c199 * c197 + c37 * ( taub * c19 * c111 * std::pow(rhob, c242) - c279 / 8) ) ) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c217 * c219 + c84 * ( c216 + c216 + c41 * ( ( c207 * c213 + c65 * ( c205 * c206 + c47 * ( c202 * c204 + c43 * c283 + c204 * c202 + c42 * (  - c243 * c203)  / c245)  + c206 * c205 + c44 * 2 * ( std::pow(c202, 2) + c45 * c283) )  + c213 * c207 + c48 * 0.0337738 * ( c267 + c212 * c140 + c60 * c284) )  / c67 - c261 + ( c214 * c215 + c79 * 4 * ( c202 * c272 + c159 * c283)  + c215 * c214 + c73 * ( c273 + c212 * c168 + c78 * c284) )  / c80)  + c282)  + c219 * c217 + c82 * (  - ( c218 * c274 + c173 * 0.0031 * c279) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c217 * c225 + c82 * (  - c218 * c276)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? (  - ( c180 * c229 + c40 * -2 * ( c179 * c285 + c176 * 0.038 * c177)  + c200 * c227 + c26 * ( c197 * c228 + c37 * (  - c177 / 8) ) ) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c217 * c231 + c82 * (  - ( c218 * c277 + c173 * 0.0031 * c177) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? (  - ( c180 * c233 + c26 * ( c197 * c38 + c37 * c198) ) )  / 4.5577998723455969 : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? (  - ( c221 * c223 + c22 * -2 * c220 * c275 + c223 * c221) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * (  - c224 * c276)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c82 * (  - c224 * c277)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? (  - c221 * c232)  / 4.5577998723455969 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? (  - ( c227 * c229 + c40 * -2 * c226 * c285 + c229 * c227) )  / 4.5577998723455969 : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * (  - c230 * c277)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? (  - c227 * c233)  / 4.5577998723455969 : 0.);


            return result;
        }
    }
}

