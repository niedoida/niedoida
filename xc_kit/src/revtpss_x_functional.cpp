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
        XCFunctionalData revtpss_x_functional(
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
            const double c3 = 10. / 81.;
            const double c4 = -8. / 3.;
            const double c5 = std::pow(rhoa, c4);
            const double c6 = gammaaa * c5;
            const double c7 = -5. / 3.;
            const double c8 = std::pow(rhoa, c7);
            const double c9 = taua * c8;
            const double c10 = 8 * c9;
            const double c11 = c6 / c10;
            const double c12 = std::pow(c11, 3);
            const double c13 = std::pow(c11, 2);
            const double c14 = c13 + 1;
            const double c15 = std::pow(c14, -2);
            const double c16 = c3 + 2.35203946 * c12 * c15;
            const double c17 = 0.1645530784602055e-1 * c6;
            const double c18 = c9 - c6 / 8;
            const double c19 = c18 / 4.5577998723455969 - 1;
            const double c20 = 9. * c19;
            const double c21 = 0.40 * c18;
            const double c22 = std::sqrt(( c19 * c21)  / 4.5577998723455969 + 1);
            const double c23 = 20. * c22;
            const double c24 = c20 / c23 + ( 0.3291061569204111e-1 * c6)  / 3.;
            const double c25 = 1. / 2.;
            const double c26 = std::sqrt(10.3867698381767701 * std::pow(c9, -2) + c25);
            const double c27 = c6 * c26;
            const double c28 = 73. * c24;
            const double c29 = std::pow(c17, 2);
            const double c30 = c16 * c17 + ( 146. * std::pow(c24, 2))  / 2025. - ( 0.1645530784602055e-1 * c27 * c28)  / 405. + 0.1895718784525778e-1 * c29 + 0.1308720604914737 * c13 + 0.3034778236 * std::pow(c17, 3);
            const double c31 = 0.2422732549309002e-1 * c6 + 1;
            const double c32 = std::pow(c31, -2);
            const double c33 = c30 * c32;
            const double c34 = c33 + 0.804;
            const double c35 = std::pow(c34, -1);
            const double c36 = 0.804 * c33 * c35 + 1;
            const double c37 = std::pow(rhob, c1);
            const double c38 = std::pow(rhob, c4);
            const double c39 = gammabb * c38;
            const double c40 = std::pow(rhob, c7);
            const double c41 = taub * c40;
            const double c42 = 8 * c41;
            const double c43 = c39 / c42;
            const double c44 = std::pow(c43, 3);
            const double c45 = std::pow(c43, 2);
            const double c46 = c45 + 1;
            const double c47 = std::pow(c46, -2);
            const double c48 = c3 + 2.35203946 * c44 * c47;
            const double c49 = 0.1645530784602055e-1 * c39;
            const double c50 = c41 - c39 / 8;
            const double c51 = c50 / 4.5577998723455969 - 1;
            const double c52 = 9. * c51;
            const double c53 = 0.40 * c50;
            const double c54 = std::sqrt(( c51 * c53)  / 4.5577998723455969 + 1);
            const double c55 = 20. * c54;
            const double c56 = c52 / c55 + ( 0.3291061569204111e-1 * c39)  / 3.;
            const double c57 = std::sqrt(10.3867698381767701 * std::pow(c41, -2) + c25);
            const double c58 = c39 * c57;
            const double c59 = 73. * c56;
            const double c60 = std::pow(c49, 2);
            const double c61 = c48 * c49 + ( 146. * std::pow(c56, 2))  / 2025. - ( 0.1645530784602055e-1 * c58 * c59)  / 405. + 0.1895718784525778e-1 * c60 + 0.1308720604914737 * c45 + 0.3034778236 * std::pow(c49, 3);
            const double c62 = 0.2422732549309002e-1 * c39 + 1;
            const double c63 = std::pow(c62, -2);
            const double c64 = c61 * c63;
            const double c65 = c64 + 0.804;
            const double c66 = std::pow(c65, -1);
            const double c67 = 0.804 * c64 * c66 + 1;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c36 : 0.) + (rhob >= eps ? -0.9305257363491 * c37 * c67 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c68 = c1 - 1;
            const double c69 = c1 * std::pow(rhoa, c68);
            const double c70 = c4 - 1;
            const double c71 = c4 * std::pow(rhoa, c70);
            const double c72 = gammaaa * c71;
            const double c73 = c7 - 1;
            const double c74 = c7 * std::pow(rhoa, c73);
            const double c75 = taua * c74;
            const double c76 = 8 * c75;
            const double c77 = c76 * c6;
            const double c78 = std::pow(c10, 2);
            const double c79 = c72 / c10 - c77 / c78;
            const double c80 = 3 * c13 * c79;
            const double c81 = std::pow(c14, -3);
            const double c82 = 2 * c11 * c79;
            const double c83 = -2 * c81 * c82;
            const double c84 = 2.35203946 * ( c15 * c80 + c12 * c83) ;
            const double c85 = 0.1645530784602055e-1 * c72;
            const double c86 = c75 - c72 / 8;
            const double c87 = c86 / 4.5577998723455969;
            const double c88 = 9. * c87;
            const double c89 = 0.4 * c86;
            const double c90 = ( c21 * c87 + c19 * c89)  / 4.5577998723455969;
            const double c91 = 2 * c22;
            const double c92 = c90 / c91;
            const double c93 = 20. * c92;
            const double c94 = c93 * c20;
            const double c95 = std::pow(c23, 2);
            const double c96 = c88 / c23 - c94 / c95 + ( 0.3291061569204111e-1 * c72)  / 3.;
            const double c97 = std::pow(c9, -3);
            const double c98 = 10.3867698381767701 * -2 * c97 * c75;
            const double c99 = 2 * c26;
            const double c100 = c98 / c99;
            const double c101 = c26 * c72 + c6 * c100;
            const double c102 = 73. * c96;
            const double c103 = 2 * c17 * c85;
            const double c104 = c17 * c84 + c16 * c85 + ( 146. * 2 * c24 * c96)  / 2025. - ( 0.1645530784602055e-1 * ( c28 * c101 + c27 * c102) )  / 405. + 0.1895718784525778e-1 * c103 + 0.1308720604914737 * c82 + 0.3034778236 * 3 * c29 * c85;
            const double c105 = std::pow(c31, -3);
            const double c106 = 0.2422732549309002e-1 * c72;
            const double c107 = -2 * c105 * c106;
            const double c108 = c32 * c104 + c30 * c107;
            const double c109 = std::pow(c34, -2);
            const double c110 =  - c109 * c108;
            const double c111 = 0.804 * ( c35 * c108 + c33 * c110) ;
            const double c112 = c1 * std::pow(rhob, c68);
            const double c113 = c4 * std::pow(rhob, c70);
            const double c114 = gammabb * c113;
            const double c115 = c7 * std::pow(rhob, c73);
            const double c116 = taub * c115;
            const double c117 = 8 * c116;
            const double c118 = c117 * c39;
            const double c119 = std::pow(c42, 2);
            const double c120 = c114 / c42 - c118 / c119;
            const double c121 = 3 * c45 * c120;
            const double c122 = std::pow(c46, -3);
            const double c123 = 2 * c43 * c120;
            const double c124 = -2 * c122 * c123;
            const double c125 = 2.35203946 * ( c47 * c121 + c44 * c124) ;
            const double c126 = 0.1645530784602055e-1 * c114;
            const double c127 = c116 - c114 / 8;
            const double c128 = c127 / 4.5577998723455969;
            const double c129 = 9. * c128;
            const double c130 = 0.4 * c127;
            const double c131 = ( c53 * c128 + c51 * c130)  / 4.5577998723455969;
            const double c132 = 2 * c54;
            const double c133 = c131 / c132;
            const double c134 = 20. * c133;
            const double c135 = c134 * c52;
            const double c136 = std::pow(c55, 2);
            const double c137 = c129 / c55 - c135 / c136 + ( 0.3291061569204111e-1 * c114)  / 3.;
            const double c138 = std::pow(c41, -3);
            const double c139 = 10.3867698381767701 * -2 * c138 * c116;
            const double c140 = 2 * c57;
            const double c141 = c139 / c140;
            const double c142 = c57 * c114 + c39 * c141;
            const double c143 = 73. * c137;
            const double c144 = 2 * c49 * c126;
            const double c145 = c49 * c125 + c48 * c126 + ( 146. * 2 * c56 * c137)  / 2025. - ( 0.1645530784602055e-1 * ( c59 * c142 + c58 * c143) )  / 405. + 0.1895718784525778e-1 * c144 + 0.1308720604914737 * c123 + 0.3034778236 * 3 * c60 * c126;
            const double c146 = std::pow(c62, -3);
            const double c147 = 0.2422732549309002e-1 * c114;
            const double c148 = -2 * c146 * c147;
            const double c149 = c63 * c145 + c61 * c148;
            const double c150 = std::pow(c65, -2);
            const double c151 =  - c150 * c149;
            const double c152 = 0.804 * ( c66 * c149 + c64 * c151) ;
            const double c153 = c5 / c10;
            const double c154 = 3 * c13 * c153;
            const double c155 = 2 * c11 * c153;
            const double c156 = -2 * c81 * c155;
            const double c157 = 2.35203946 * ( c15 * c154 + c12 * c156) ;
            const double c158 = 0.1645530784602055e-1 * c5;
            const double c159 =  - c5 / 8;
            const double c160 = c159 / 4.5577998723455969;
            const double c161 = 9. * c160;
            const double c162 = 0.4 * c159;
            const double c163 = ( c21 * c160 + c19 * c162)  / 4.5577998723455969;
            const double c164 = c163 / c91;
            const double c165 = 20. * c164;
            const double c166 = c165 * c20;
            const double c167 = c161 / c23 - c166 / c95 + ( 0.3291061569204111e-1 * c5)  / 3.;
            const double c168 = c26 * c5;
            const double c169 = 73. * c167;
            const double c170 = 2 * c17 * c158;
            const double c171 = c17 * c157 + c16 * c158 + ( 146. * 2 * c24 * c167)  / 2025. - ( 0.1645530784602055e-1 * ( c28 * c168 + c27 * c169) )  / 405. + 0.1895718784525778e-1 * c170 + 0.1308720604914737 * c155 + 0.3034778236 * 3 * c29 * c158;
            const double c172 = 0.2422732549309002e-1 * c5;
            const double c173 = -2 * c105 * c172;
            const double c174 = c32 * c171 + c30 * c173;
            const double c175 =  - c109 * c174;
            const double c176 = 0.804 * ( c35 * c174 + c33 * c175) ;
            const double c177 = c38 / c42;
            const double c178 = 3 * c45 * c177;
            const double c179 = 2 * c43 * c177;
            const double c180 = -2 * c122 * c179;
            const double c181 = 2.35203946 * ( c47 * c178 + c44 * c180) ;
            const double c182 = 0.1645530784602055e-1 * c38;
            const double c183 =  - c38 / 8;
            const double c184 = c183 / 4.5577998723455969;
            const double c185 = 9. * c184;
            const double c186 = 0.4 * c183;
            const double c187 = ( c53 * c184 + c51 * c186)  / 4.5577998723455969;
            const double c188 = c187 / c132;
            const double c189 = 20. * c188;
            const double c190 = c189 * c52;
            const double c191 = c185 / c55 - c190 / c136 + ( 0.3291061569204111e-1 * c38)  / 3.;
            const double c192 = c57 * c38;
            const double c193 = 73. * c191;
            const double c194 = 2 * c49 * c182;
            const double c195 = c49 * c181 + c48 * c182 + ( 146. * 2 * c56 * c191)  / 2025. - ( 0.1645530784602055e-1 * ( c59 * c192 + c58 * c193) )  / 405. + 0.1895718784525778e-1 * c194 + 0.1308720604914737 * c179 + 0.3034778236 * 3 * c60 * c182;
            const double c196 = 0.2422732549309002e-1 * c38;
            const double c197 = -2 * c146 * c196;
            const double c198 = c63 * c195 + c61 * c197;
            const double c199 =  - c150 * c198;
            const double c200 = 0.804 * ( c66 * c198 + c64 * c199) ;
            const double c201 = 8 * c8;
            const double c202 =  - c201 * c6;
            const double c203 = c202 / c78;
            const double c204 = 3 * c13 * c203;
            const double c205 = 2 * c11 * c203;
            const double c206 = -2 * c81 * c205;
            const double c207 = 2.35203946 * ( c15 * c204 + c12 * c206) ;
            const double c208 = c8 / 4.5577998723455969;
            const double c209 = 9. * c208;
            const double c210 = 0.4 * c8;
            const double c211 = ( c21 * c208 + c19 * c210)  / 4.5577998723455969;
            const double c212 = c211 / c91;
            const double c213 = 20. * c212;
            const double c214 = c213 * c20;
            const double c215 = c209 / c23 - c214 / c95;
            const double c216 = 10.3867698381767701 * -2 * c97 * c8;
            const double c217 = c216 / c99;
            const double c218 = c6 * c217;
            const double c219 = 73. * c215;
            const double c220 = c17 * c207 + ( 146. * 2 * c24 * c215)  / 2025. - ( 0.1645530784602055e-1 * ( c28 * c218 + c27 * c219) )  / 405. + 0.1308720604914737 * c205;
            const double c221 = c32 * c220;
            const double c222 =  - c109 * c221;
            const double c223 = 0.804 * ( c35 * c221 + c33 * c222) ;
            const double c224 = 8 * c40;
            const double c225 =  - c224 * c39;
            const double c226 = c225 / c119;
            const double c227 = 3 * c45 * c226;
            const double c228 = 2 * c43 * c226;
            const double c229 = -2 * c122 * c228;
            const double c230 = 2.35203946 * ( c47 * c227 + c44 * c229) ;
            const double c231 = c40 / 4.5577998723455969;
            const double c232 = 9. * c231;
            const double c233 = 0.4 * c40;
            const double c234 = ( c53 * c231 + c51 * c233)  / 4.5577998723455969;
            const double c235 = c234 / c132;
            const double c236 = 20. * c235;
            const double c237 = c236 * c52;
            const double c238 = c232 / c55 - c237 / c136;
            const double c239 = 10.3867698381767701 * -2 * c138 * c40;
            const double c240 = c239 / c140;
            const double c241 = c39 * c240;
            const double c242 = 73. * c238;
            const double c243 = c49 * c230 + ( 146. * 2 * c56 * c238)  / 2025. - ( 0.1645530784602055e-1 * ( c59 * c241 + c58 * c242) )  / 405. + 0.1308720604914737 * c228;
            const double c244 = c63 * c243;
            const double c245 =  - c150 * c244;
            const double c246 = 0.804 * ( c66 * c244 + c64 * c245) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c36 * c69 + c2 * c111)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c67 * c112 + c37 * c152)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c176 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c37 * c200 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c223 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c37 * c246 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c247 = c68 - 1;
            const double c248 = c70 - 1;
            const double c249 = gammaaa * c4 * c70 * std::pow(rhoa, c248);
            const double c250 = c76 * c72;
            const double c251 = c73 - 1;
            const double c252 = taua * c7 * c73 * std::pow(rhoa, c251);
            const double c253 = std::pow(c78, 2);
            const double c254 = c249 / c10 - c250 / c78 - ( ( c6 * 8 * c252 + c250)  / c78 - ( 2 * c10 * c76 * c77)  / c253) ;
            const double c255 = std::pow(c14, -4);
            const double c256 = 2 * ( std::pow(c79, 2) + c11 * c254) ;
            const double c257 = 0.1645530784602055e-1 * c249;
            const double c258 = c252 - c249 / 8;
            const double c259 = c258 / 4.5577998723455969;
            const double c260 = c93 * c88;
            const double c261 = std::pow(c91, 2);
            const double c262 = std::pow(c95, 2);
            const double c263 = ( 9. * c259)  / c23 - c260 / c95 - ( ( c20 * 20. * ( ( c87 * c89 + c21 * c259 + c89 * c87 + c19 * 0.4 * c258)  / 4.5577998723455969 / c91 - ( 2 * c92 * c90)  / c261)  + c260)  / c95 - ( 2 * c23 * c93 * c94)  / c262)  + ( 0.3291061569204111e-1 * c249)  / 3.;
            const double c264 = std::pow(c9, -4);
            const double c265 = std::pow(c99, 2);
            const double c266 = std::pow(c31, -4);
            const double c267 = c104 * c107 + c32 * ( c84 * c85 + c17 * 2.35203946 * ( c80 * c83 + c15 * 3 * ( c79 * c82 + c13 * c254)  + c83 * c80 + c12 * -2 * ( c82 * -3 * c255 * c82 + c81 * c256) )  + c85 * c84 + c16 * c257 + ( 146. * 2 * ( std::pow(c96, 2) + c24 * c263) )  / 2025. - ( 0.1645530784602055e-1 * ( c101 * c102 + c28 * ( c72 * c100 + c26 * c249 + c100 * c72 + c6 * ( ( 10.3867698381767701 * -2 * ( c75 * -3 * c264 * c75 + c97 * c252) )  / c99 - ( 2 * c100 * c98)  / c265) )  + c102 * c101 + c27 * 73. * c263) )  / 405. + 0.1895718784525778e-1 * 2 * ( std::pow(c85, 2) + c17 * c257)  + 0.1308720604914737 * c256 + 0.3034778236 * 3 * ( c85 * c103 + c29 * c257) )  + c107 * c104 + c30 * -2 * ( c106 * -3 * c266 * c106 + c105 * 0.2422732549309002e-1 * c249) ;
            const double c268 = std::pow(c34, -3);
            const double c269 = c71 / c10 - ( c76 * c5)  / c78;
            const double c270 = -3 * c255 * c155;
            const double c271 = 2 * ( c79 * c153 + c11 * c269) ;
            const double c272 = 0.1645530784602055e-1 * c71;
            const double c273 =  - c71 / 8;
            const double c274 = c273 / 4.5577998723455969;
            const double c275 = 2 * c164;
            const double c276 = 2 * c23 * c165;
            const double c277 = ( 9. * c274)  / c23 - ( c165 * c88)  / c95 - ( ( c20 * 20. * ( ( c87 * c162 + c21 * c274 + c89 * c160 + c19 * 0.4 * c273)  / 4.5577998723455969 / c91 - ( c275 * c90)  / c261)  + c93 * c161)  / c95 - ( c276 * c94)  / c262)  + ( 0.3291061569204111e-1 * c71)  / 3.;
            const double c278 = -3 * c266 * c172;
            const double c279 = c104 * c173 + c32 * ( c84 * c158 + c17 * 2.35203946 * ( c80 * c156 + c15 * 3 * ( c79 * c155 + c13 * c269)  + c83 * c154 + c12 * -2 * ( c82 * c270 + c81 * c271) )  + c85 * c157 + c16 * c272 + ( 146. * 2 * ( c96 * c167 + c24 * c277) )  / 2025. - ( 0.1645530784602055e-1 * ( c101 * c169 + c28 * ( c26 * c71 + c100 * c5)  + c102 * c168 + c27 * 73. * c277) )  / 405. + 0.1895718784525778e-1 * 2 * ( c85 * c158 + c17 * c272)  + 0.1308720604914737 * c271 + 0.3034778236 * 3 * ( c85 * c170 + c29 * c272) )  + c107 * c171 + c30 * -2 * ( c106 * c278 + c105 * 0.2422732549309002e-1 * c71) ;
            const double c280 = -2 * c268 * c174;
            const double c281 = 2 * c10 * c201;
            const double c282 = (  - c201 * c72)  / c78 - ( ( c6 * 8 * c74)  / c78 - ( c281 * c77)  / c253) ;
            const double c283 = -3 * c255 * c205;
            const double c284 = 2 * ( c79 * c203 + c11 * c282) ;
            const double c285 = c74 / 4.5577998723455969;
            const double c286 = 2 * c212;
            const double c287 = 2 * c23 * c213;
            const double c288 = ( 9. * c285)  / c23 - ( c213 * c88)  / c95 - ( ( c20 * 20. * ( ( c87 * c210 + c21 * c285 + c89 * c208 + c19 * 0.4 * c74)  / 4.5577998723455969 / c91 - ( c286 * c90)  / c261)  + c93 * c209)  / c95 - ( c287 * c94)  / c262) ;
            const double c289 = -3 * c264 * c8;
            const double c290 = 2 * c217;
            const double c291 = c32 * ( c17 * 2.35203946 * ( c80 * c206 + c15 * 3 * ( c79 * c205 + c13 * c282)  + c83 * c204 + c12 * -2 * ( c82 * c283 + c81 * c284) )  + c85 * c207 + ( 146. * 2 * ( c96 * c215 + c24 * c288) )  / 2025. - ( 0.1645530784602055e-1 * ( c101 * c219 + c28 * ( c72 * c217 + c6 * ( ( 10.3867698381767701 * -2 * ( c75 * c289 + c97 * c74) )  / c99 - ( c290 * c98)  / c265) )  + c102 * c218 + c27 * 73. * c288) )  / 405. + 0.1308720604914737 * c284)  + c107 * c220;
            const double c292 = -2 * c268 * c221;
            const double c293 = gammabb * c4 * c70 * std::pow(rhob, c248);
            const double c294 = c117 * c114;
            const double c295 = taub * c7 * c73 * std::pow(rhob, c251);
            const double c296 = std::pow(c119, 2);
            const double c297 = c293 / c42 - c294 / c119 - ( ( c39 * 8 * c295 + c294)  / c119 - ( 2 * c42 * c117 * c118)  / c296) ;
            const double c298 = std::pow(c46, -4);
            const double c299 = 2 * ( std::pow(c120, 2) + c43 * c297) ;
            const double c300 = 0.1645530784602055e-1 * c293;
            const double c301 = c295 - c293 / 8;
            const double c302 = c301 / 4.5577998723455969;
            const double c303 = c134 * c129;
            const double c304 = std::pow(c132, 2);
            const double c305 = std::pow(c136, 2);
            const double c306 = ( 9. * c302)  / c55 - c303 / c136 - ( ( c52 * 20. * ( ( c128 * c130 + c53 * c302 + c130 * c128 + c51 * 0.4 * c301)  / 4.5577998723455969 / c132 - ( 2 * c133 * c131)  / c304)  + c303)  / c136 - ( 2 * c55 * c134 * c135)  / c305)  + ( 0.3291061569204111e-1 * c293)  / 3.;
            const double c307 = std::pow(c41, -4);
            const double c308 = std::pow(c140, 2);
            const double c309 = std::pow(c62, -4);
            const double c310 = c145 * c148 + c63 * ( c125 * c126 + c49 * 2.35203946 * ( c121 * c124 + c47 * 3 * ( c120 * c123 + c45 * c297)  + c124 * c121 + c44 * -2 * ( c123 * -3 * c298 * c123 + c122 * c299) )  + c126 * c125 + c48 * c300 + ( 146. * 2 * ( std::pow(c137, 2) + c56 * c306) )  / 2025. - ( 0.1645530784602055e-1 * ( c142 * c143 + c59 * ( c114 * c141 + c57 * c293 + c141 * c114 + c39 * ( ( 10.3867698381767701 * -2 * ( c116 * -3 * c307 * c116 + c138 * c295) )  / c140 - ( 2 * c141 * c139)  / c308) )  + c143 * c142 + c58 * 73. * c306) )  / 405. + 0.1895718784525778e-1 * 2 * ( std::pow(c126, 2) + c49 * c300)  + 0.1308720604914737 * c299 + 0.3034778236 * 3 * ( c126 * c144 + c60 * c300) )  + c148 * c145 + c61 * -2 * ( c147 * -3 * c309 * c147 + c146 * 0.2422732549309002e-1 * c293) ;
            const double c311 = std::pow(c65, -3);
            const double c312 = c113 / c42 - ( c117 * c38)  / c119;
            const double c313 = -3 * c298 * c179;
            const double c314 = 2 * ( c120 * c177 + c43 * c312) ;
            const double c315 = 0.1645530784602055e-1 * c113;
            const double c316 =  - c113 / 8;
            const double c317 = c316 / 4.5577998723455969;
            const double c318 = 2 * c188;
            const double c319 = 2 * c55 * c189;
            const double c320 = ( 9. * c317)  / c55 - ( c189 * c129)  / c136 - ( ( c52 * 20. * ( ( c128 * c186 + c53 * c317 + c130 * c184 + c51 * 0.4 * c316)  / 4.5577998723455969 / c132 - ( c318 * c131)  / c304)  + c134 * c185)  / c136 - ( c319 * c135)  / c305)  + ( 0.3291061569204111e-1 * c113)  / 3.;
            const double c321 = -3 * c309 * c196;
            const double c322 = c145 * c197 + c63 * ( c125 * c182 + c49 * 2.35203946 * ( c121 * c180 + c47 * 3 * ( c120 * c179 + c45 * c312)  + c124 * c178 + c44 * -2 * ( c123 * c313 + c122 * c314) )  + c126 * c181 + c48 * c315 + ( 146. * 2 * ( c137 * c191 + c56 * c320) )  / 2025. - ( 0.1645530784602055e-1 * ( c142 * c193 + c59 * ( c57 * c113 + c141 * c38)  + c143 * c192 + c58 * 73. * c320) )  / 405. + 0.1895718784525778e-1 * 2 * ( c126 * c182 + c49 * c315)  + 0.1308720604914737 * c314 + 0.3034778236 * 3 * ( c126 * c194 + c60 * c315) )  + c148 * c195 + c61 * -2 * ( c147 * c321 + c146 * 0.2422732549309002e-1 * c113) ;
            const double c323 = -2 * c311 * c198;
            const double c324 = 2 * c42 * c224;
            const double c325 = (  - c224 * c114)  / c119 - ( ( c39 * 8 * c115)  / c119 - ( c324 * c118)  / c296) ;
            const double c326 = -3 * c298 * c228;
            const double c327 = 2 * ( c120 * c226 + c43 * c325) ;
            const double c328 = c115 / 4.5577998723455969;
            const double c329 = 2 * c235;
            const double c330 = 2 * c55 * c236;
            const double c331 = ( 9. * c328)  / c55 - ( c236 * c129)  / c136 - ( ( c52 * 20. * ( ( c128 * c233 + c53 * c328 + c130 * c231 + c51 * 0.4 * c115)  / 4.5577998723455969 / c132 - ( c329 * c131)  / c304)  + c134 * c232)  / c136 - ( c330 * c135)  / c305) ;
            const double c332 = -3 * c307 * c40;
            const double c333 = 2 * c240;
            const double c334 = c63 * ( c49 * 2.35203946 * ( c121 * c229 + c47 * 3 * ( c120 * c228 + c45 * c325)  + c124 * c227 + c44 * -2 * ( c123 * c326 + c122 * c327) )  + c126 * c230 + ( 146. * 2 * ( c137 * c238 + c56 * c331) )  / 2025. - ( 0.1645530784602055e-1 * ( c142 * c242 + c59 * ( c114 * c240 + c39 * ( ( 10.3867698381767701 * -2 * ( c116 * c332 + c138 * c115) )  / c140 - ( c333 * c139)  / c308) )  + c143 * c241 + c58 * 73. * c331) )  / 405. + 0.1308720604914737 * c327)  + c148 * c243;
            const double c335 = -2 * c311 * c244;
            const double c336 = 2 * std::pow(c153, 2);
            const double c337 = c165 * c161;
            const double c338 = (  - c337)  / c95 - ( ( c20 * 20. * ( ( c160 * c162 + c162 * c160)  / 4.5577998723455969 / c91 - ( c275 * c163)  / c261)  + c337)  / c95 - ( c276 * c166)  / c262) ;
            const double c339 = c171 * c173 + c32 * ( c157 * c158 + c17 * 2.35203946 * ( c154 * c156 + c15 * 3 * c153 * c155 + c156 * c154 + c12 * -2 * ( c155 * c270 + c81 * c336) )  + c158 * c157 + ( 146. * 2 * ( std::pow(c167, 2) + c24 * c338) )  / 2025. - ( 0.1645530784602055e-1 * ( c168 * c169 + c169 * c168 + c27 * 73. * c338) )  / 405. + 0.1895718784525778e-1 * 2 * std::pow(c158, 2) + 0.1308720604914737 * c336 + 0.3034778236 * 3 * c158 * c170)  + c173 * c171 + c30 * -2 * c172 * c278;
            const double c340 = (  - c201 * c5)  / c78;
            const double c341 = 2 * ( c153 * c203 + c11 * c340) ;
            const double c342 = (  - c213 * c161)  / c95 - ( ( c20 * 20. * ( ( c160 * c210 + c162 * c208)  / 4.5577998723455969 / c91 - ( c286 * c163)  / c261)  + c165 * c209)  / c95 - ( c287 * c166)  / c262) ;
            const double c343 = c32 * ( c17 * 2.35203946 * ( c154 * c206 + c15 * 3 * ( c153 * c205 + c13 * c340)  + c156 * c204 + c12 * -2 * ( c155 * c283 + c81 * c341) )  + c158 * c207 + ( 146. * 2 * ( c167 * c215 + c24 * c342) )  / 2025. - ( 0.1645530784602055e-1 * ( c168 * c219 + c28 * c5 * c217 + c169 * c218 + c27 * 73. * c342) )  / 405. + 0.1308720604914737 * c341)  + c173 * c220;
            const double c344 = 2 * std::pow(c177, 2);
            const double c345 = c189 * c185;
            const double c346 = (  - c345)  / c136 - ( ( c52 * 20. * ( ( c184 * c186 + c186 * c184)  / 4.5577998723455969 / c132 - ( c318 * c187)  / c304)  + c345)  / c136 - ( c319 * c190)  / c305) ;
            const double c347 = c195 * c197 + c63 * ( c181 * c182 + c49 * 2.35203946 * ( c178 * c180 + c47 * 3 * c177 * c179 + c180 * c178 + c44 * -2 * ( c179 * c313 + c122 * c344) )  + c182 * c181 + ( 146. * 2 * ( std::pow(c191, 2) + c56 * c346) )  / 2025. - ( 0.1645530784602055e-1 * ( c192 * c193 + c193 * c192 + c58 * 73. * c346) )  / 405. + 0.1895718784525778e-1 * 2 * std::pow(c182, 2) + 0.1308720604914737 * c344 + 0.3034778236 * 3 * c182 * c194)  + c197 * c195 + c61 * -2 * c196 * c321;
            const double c348 = (  - c224 * c38)  / c119;
            const double c349 = 2 * ( c177 * c226 + c43 * c348) ;
            const double c350 = (  - c236 * c185)  / c136 - ( ( c52 * 20. * ( ( c184 * c233 + c186 * c231)  / 4.5577998723455969 / c132 - ( c329 * c187)  / c304)  + c189 * c232)  / c136 - ( c330 * c190)  / c305) ;
            const double c351 = c63 * ( c49 * 2.35203946 * ( c178 * c229 + c47 * 3 * ( c177 * c228 + c45 * c348)  + c180 * c227 + c44 * -2 * ( c179 * c326 + c122 * c349) )  + c182 * c230 + ( 146. * 2 * ( c191 * c238 + c56 * c350) )  / 2025. - ( 0.1645530784602055e-1 * ( c192 * c242 + c59 * c38 * c240 + c193 * c241 + c58 * 73. * c350) )  / 405. + 0.1308720604914737 * c349)  + c197 * c243;
            const double c352 = (  - c281 * c202)  / c253;
            const double c353 = 2 * ( std::pow(c203, 2) + c11 * c352) ;
            const double c354 = c213 * c209;
            const double c355 = (  - c354)  / c95 - ( ( c20 * 20. * ( ( c208 * c210 + c210 * c208)  / 4.5577998723455969 / c91 - ( c286 * c211)  / c261)  + c354)  / c95 - ( c287 * c214)  / c262) ;
            const double c356 = c32 * ( c17 * 2.35203946 * ( c204 * c206 + c15 * 3 * ( c203 * c205 + c13 * c352)  + c206 * c204 + c12 * -2 * ( c205 * c283 + c81 * c353) )  + ( 146. * 2 * ( std::pow(c215, 2) + c24 * c355) )  / 2025. - ( 0.1645530784602055e-1 * ( c218 * c219 + c28 * c6 * ( ( 10.3867698381767701 * -2 * c8 * c289)  / c99 - ( c290 * c216)  / c265)  + c219 * c218 + c27 * 73. * c355) )  / 405. + 0.1308720604914737 * c353) ;
            const double c357 = (  - c324 * c225)  / c296;
            const double c358 = 2 * ( std::pow(c226, 2) + c43 * c357) ;
            const double c359 = c236 * c232;
            const double c360 = (  - c359)  / c136 - ( ( c52 * 20. * ( ( c231 * c233 + c233 * c231)  / 4.5577998723455969 / c132 - ( c329 * c234)  / c304)  + c359)  / c136 - ( c330 * c237)  / c305) ;
            const double c361 = c63 * ( c49 * 2.35203946 * ( c227 * c229 + c47 * 3 * ( c226 * c228 + c45 * c357)  + c229 * c227 + c44 * -2 * ( c228 * c326 + c122 * c358) )  + ( 146. * 2 * ( std::pow(c238, 2) + c56 * c360) )  / 2025. - ( 0.1645530784602055e-1 * ( c241 * c242 + c59 * c39 * ( ( 10.3867698381767701 * -2 * c40 * c332)  / c140 - ( c333 * c239)  / c308)  + c242 * c241 + c58 * 73. * c360) )  / 405. + 0.1308720604914737 * c358) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c69 * c111 + c36 * c1 * c68 * std::pow(rhoa, c247) + c111 * c69 + c2 * 0.804 * ( c108 * c110 + c35 * c267 + c110 * c108 + c33 * (  - ( c108 * -2 * c268 * c108 + c109 * c267) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c69 * c176 + c2 * 0.804 * ( c108 * c175 + c35 * c279 + c110 * c174 + c33 * (  - ( c108 * c280 + c109 * c279) ) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c69 * c223 + c2 * 0.804 * ( c108 * c222 + c35 * c291 + c110 * c221 + c33 * (  - ( c108 * c292 + c109 * c291) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c112 * c152 + c67 * c1 * c68 * std::pow(rhob, c247) + c152 * c112 + c37 * 0.804 * ( c149 * c151 + c66 * c310 + c151 * c149 + c64 * (  - ( c149 * -2 * c311 * c149 + c150 * c310) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c112 * c200 + c37 * 0.804 * ( c149 * c199 + c66 * c322 + c151 * c198 + c64 * (  - ( c149 * c323 + c150 * c322) ) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c112 * c246 + c37 * 0.804 * ( c149 * c245 + c66 * c334 + c151 * c244 + c64 * (  - ( c149 * c335 + c150 * c334) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * 0.804 * ( c174 * c175 + c35 * c339 + c175 * c174 + c33 * (  - ( c174 * c280 + c109 * c339) ) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * 0.804 * ( c174 * c222 + c35 * c343 + c175 * c221 + c33 * (  - ( c174 * c292 + c109 * c343) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c37 * 0.804 * ( c198 * c199 + c66 * c347 + c199 * c198 + c64 * (  - ( c198 * c323 + c150 * c347) ) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c37 * 0.804 * ( c198 * c245 + c66 * c351 + c199 * c244 + c64 * (  - ( c198 * c335 + c150 * c351) ) )  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * 0.804 * ( c221 * c222 + c35 * c356 + c222 * c221 + c33 * (  - ( c221 * c292 + c109 * c356) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c37 * 0.804 * ( c244 * c245 + c66 * c361 + c245 * c244 + c64 * (  - ( c244 * c335 + c150 * c361) ) )  : 0.);


            return result;
        }
    }
}

