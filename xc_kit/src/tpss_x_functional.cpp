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
        XCFunctionalData tpss_x_functional(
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
            const double c12 = std::pow(c11, 2);
            const double c13 = c12 + 1;
            const double c14 = std::pow(c13, -2);
            const double c15 = c3 + 1.59096 * c12 * c14;
            const double c16 = 0.1645530784602055e-1 * c6;
            const double c17 = c9 - c6 / 8;
            const double c18 = c17 / 4.5577998723455969 - 1;
            const double c19 = 9. * c18;
            const double c20 = 0.40 * c17;
            const double c21 = std::sqrt(( c18 * c20)  / 4.5577998723455969 + 1);
            const double c22 = 20. * c21;
            const double c23 = c19 / c22 + ( 0.3291061569204111e-1 * c6)  / 3.;
            const double c24 = 1. / 2.;
            const double c25 = std::sqrt(10.3867698381767701 * std::pow(c9, -2) + c24);
            const double c26 = c6 * c25;
            const double c27 = 73. * c23;
            const double c28 = std::pow(c16, 2);
            const double c29 = c15 * c16 + ( 146. * std::pow(c23, 2))  / 2025. - ( 0.1645530784602055e-1 * c26 * c27)  / 405. + 0.1895718784525778e-1 * c28 + 0.1102007147475196 * c12 + 0.33738687 * std::pow(c16, 3);
            const double c30 = 0.2040060021774675e-1 * c6 + 1;
            const double c31 = std::pow(c30, -2);
            const double c32 = c29 * c31;
            const double c33 = c32 + 0.804;
            const double c34 = std::pow(c33, -1);
            const double c35 = 0.804 * c32 * c34 + 1;
            const double c36 = std::pow(rhob, c1);
            const double c37 = std::pow(rhob, c4);
            const double c38 = gammabb * c37;
            const double c39 = std::pow(rhob, c7);
            const double c40 = taub * c39;
            const double c41 = 8 * c40;
            const double c42 = c38 / c41;
            const double c43 = std::pow(c42, 2);
            const double c44 = c43 + 1;
            const double c45 = std::pow(c44, -2);
            const double c46 = c3 + 1.59096 * c43 * c45;
            const double c47 = 0.1645530784602055e-1 * c38;
            const double c48 = c40 - c38 / 8;
            const double c49 = c48 / 4.5577998723455969 - 1;
            const double c50 = 9. * c49;
            const double c51 = 0.40 * c48;
            const double c52 = std::sqrt(( c49 * c51)  / 4.5577998723455969 + 1);
            const double c53 = 20. * c52;
            const double c54 = c50 / c53 + ( 0.3291061569204111e-1 * c38)  / 3.;
            const double c55 = std::sqrt(10.3867698381767701 * std::pow(c40, -2) + c24);
            const double c56 = c38 * c55;
            const double c57 = 73. * c54;
            const double c58 = std::pow(c47, 2);
            const double c59 = c46 * c47 + ( 146. * std::pow(c54, 2))  / 2025. - ( 0.1645530784602055e-1 * c56 * c57)  / 405. + 0.1895718784525778e-1 * c58 + 0.1102007147475196 * c43 + 0.33738687 * std::pow(c47, 3);
            const double c60 = 0.2040060021774675e-1 * c38 + 1;
            const double c61 = std::pow(c60, -2);
            const double c62 = c59 * c61;
            const double c63 = c62 + 0.804;
            const double c64 = std::pow(c63, -1);
            const double c65 = 0.804 * c62 * c64 + 1;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c35 : 0.) + (rhob >= eps ? -0.9305257363491 * c36 * c65 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c66 = c1 - 1;
            const double c67 = c1 * std::pow(rhoa, c66);
            const double c68 = c4 - 1;
            const double c69 = c4 * std::pow(rhoa, c68);
            const double c70 = gammaaa * c69;
            const double c71 = c7 - 1;
            const double c72 = c7 * std::pow(rhoa, c71);
            const double c73 = taua * c72;
            const double c74 = 8 * c73;
            const double c75 = c74 * c6;
            const double c76 = std::pow(c10, 2);
            const double c77 = c70 / c10 - c75 / c76;
            const double c78 = 2 * c11 * c77;
            const double c79 = std::pow(c13, -3);
            const double c80 = -2 * c79 * c78;
            const double c81 = 1.59096 * ( c14 * c78 + c12 * c80) ;
            const double c82 = 0.1645530784602055e-1 * c70;
            const double c83 = c73 - c70 / 8;
            const double c84 = c83 / 4.5577998723455969;
            const double c85 = 9. * c84;
            const double c86 = 0.4 * c83;
            const double c87 = ( c20 * c84 + c18 * c86)  / 4.5577998723455969;
            const double c88 = 2 * c21;
            const double c89 = c87 / c88;
            const double c90 = 20. * c89;
            const double c91 = c90 * c19;
            const double c92 = std::pow(c22, 2);
            const double c93 = c85 / c22 - c91 / c92 + ( 0.3291061569204111e-1 * c70)  / 3.;
            const double c94 = std::pow(c9, -3);
            const double c95 = 10.3867698381767701 * -2 * c94 * c73;
            const double c96 = 2 * c25;
            const double c97 = c95 / c96;
            const double c98 = c25 * c70 + c6 * c97;
            const double c99 = 73. * c93;
            const double c100 = 2 * c16 * c82;
            const double c101 = c16 * c81 + c15 * c82 + ( 146. * 2 * c23 * c93)  / 2025. - ( 0.1645530784602055e-1 * ( c27 * c98 + c26 * c99) )  / 405. + 0.1895718784525778e-1 * c100 + 0.1102007147475196 * c78 + 0.33738687 * 3 * c28 * c82;
            const double c102 = std::pow(c30, -3);
            const double c103 = 0.2040060021774675e-1 * c70;
            const double c104 = -2 * c102 * c103;
            const double c105 = c31 * c101 + c29 * c104;
            const double c106 = std::pow(c33, -2);
            const double c107 =  - c106 * c105;
            const double c108 = 0.804 * ( c34 * c105 + c32 * c107) ;
            const double c109 = c1 * std::pow(rhob, c66);
            const double c110 = c4 * std::pow(rhob, c68);
            const double c111 = gammabb * c110;
            const double c112 = c7 * std::pow(rhob, c71);
            const double c113 = taub * c112;
            const double c114 = 8 * c113;
            const double c115 = c114 * c38;
            const double c116 = std::pow(c41, 2);
            const double c117 = c111 / c41 - c115 / c116;
            const double c118 = 2 * c42 * c117;
            const double c119 = std::pow(c44, -3);
            const double c120 = -2 * c119 * c118;
            const double c121 = 1.59096 * ( c45 * c118 + c43 * c120) ;
            const double c122 = 0.1645530784602055e-1 * c111;
            const double c123 = c113 - c111 / 8;
            const double c124 = c123 / 4.5577998723455969;
            const double c125 = 9. * c124;
            const double c126 = 0.4 * c123;
            const double c127 = ( c51 * c124 + c49 * c126)  / 4.5577998723455969;
            const double c128 = 2 * c52;
            const double c129 = c127 / c128;
            const double c130 = 20. * c129;
            const double c131 = c130 * c50;
            const double c132 = std::pow(c53, 2);
            const double c133 = c125 / c53 - c131 / c132 + ( 0.3291061569204111e-1 * c111)  / 3.;
            const double c134 = std::pow(c40, -3);
            const double c135 = 10.3867698381767701 * -2 * c134 * c113;
            const double c136 = 2 * c55;
            const double c137 = c135 / c136;
            const double c138 = c55 * c111 + c38 * c137;
            const double c139 = 73. * c133;
            const double c140 = 2 * c47 * c122;
            const double c141 = c47 * c121 + c46 * c122 + ( 146. * 2 * c54 * c133)  / 2025. - ( 0.1645530784602055e-1 * ( c57 * c138 + c56 * c139) )  / 405. + 0.1895718784525778e-1 * c140 + 0.1102007147475196 * c118 + 0.33738687 * 3 * c58 * c122;
            const double c142 = std::pow(c60, -3);
            const double c143 = 0.2040060021774675e-1 * c111;
            const double c144 = -2 * c142 * c143;
            const double c145 = c61 * c141 + c59 * c144;
            const double c146 = std::pow(c63, -2);
            const double c147 =  - c146 * c145;
            const double c148 = 0.804 * ( c64 * c145 + c62 * c147) ;
            const double c149 = c5 / c10;
            const double c150 = 2 * c11 * c149;
            const double c151 = -2 * c79 * c150;
            const double c152 = 1.59096 * ( c14 * c150 + c12 * c151) ;
            const double c153 = 0.1645530784602055e-1 * c5;
            const double c154 =  - c5 / 8;
            const double c155 = c154 / 4.5577998723455969;
            const double c156 = 9. * c155;
            const double c157 = 0.4 * c154;
            const double c158 = ( c20 * c155 + c18 * c157)  / 4.5577998723455969;
            const double c159 = c158 / c88;
            const double c160 = 20. * c159;
            const double c161 = c160 * c19;
            const double c162 = c156 / c22 - c161 / c92 + ( 0.3291061569204111e-1 * c5)  / 3.;
            const double c163 = c25 * c5;
            const double c164 = 73. * c162;
            const double c165 = 2 * c16 * c153;
            const double c166 = c16 * c152 + c15 * c153 + ( 146. * 2 * c23 * c162)  / 2025. - ( 0.1645530784602055e-1 * ( c27 * c163 + c26 * c164) )  / 405. + 0.1895718784525778e-1 * c165 + 0.1102007147475196 * c150 + 0.33738687 * 3 * c28 * c153;
            const double c167 = 0.2040060021774675e-1 * c5;
            const double c168 = -2 * c102 * c167;
            const double c169 = c31 * c166 + c29 * c168;
            const double c170 =  - c106 * c169;
            const double c171 = 0.804 * ( c34 * c169 + c32 * c170) ;
            const double c172 = c37 / c41;
            const double c173 = 2 * c42 * c172;
            const double c174 = -2 * c119 * c173;
            const double c175 = 1.59096 * ( c45 * c173 + c43 * c174) ;
            const double c176 = 0.1645530784602055e-1 * c37;
            const double c177 =  - c37 / 8;
            const double c178 = c177 / 4.5577998723455969;
            const double c179 = 9. * c178;
            const double c180 = 0.4 * c177;
            const double c181 = ( c51 * c178 + c49 * c180)  / 4.5577998723455969;
            const double c182 = c181 / c128;
            const double c183 = 20. * c182;
            const double c184 = c183 * c50;
            const double c185 = c179 / c53 - c184 / c132 + ( 0.3291061569204111e-1 * c37)  / 3.;
            const double c186 = c55 * c37;
            const double c187 = 73. * c185;
            const double c188 = 2 * c47 * c176;
            const double c189 = c47 * c175 + c46 * c176 + ( 146. * 2 * c54 * c185)  / 2025. - ( 0.1645530784602055e-1 * ( c57 * c186 + c56 * c187) )  / 405. + 0.1895718784525778e-1 * c188 + 0.1102007147475196 * c173 + 0.33738687 * 3 * c58 * c176;
            const double c190 = 0.2040060021774675e-1 * c37;
            const double c191 = -2 * c142 * c190;
            const double c192 = c61 * c189 + c59 * c191;
            const double c193 =  - c146 * c192;
            const double c194 = 0.804 * ( c64 * c192 + c62 * c193) ;
            const double c195 = 8 * c8;
            const double c196 =  - c195 * c6;
            const double c197 = c196 / c76;
            const double c198 = 2 * c11 * c197;
            const double c199 = -2 * c79 * c198;
            const double c200 = 1.59096 * ( c14 * c198 + c12 * c199) ;
            const double c201 = c8 / 4.5577998723455969;
            const double c202 = 9. * c201;
            const double c203 = 0.4 * c8;
            const double c204 = ( c20 * c201 + c18 * c203)  / 4.5577998723455969;
            const double c205 = c204 / c88;
            const double c206 = 20. * c205;
            const double c207 = c206 * c19;
            const double c208 = c202 / c22 - c207 / c92;
            const double c209 = 10.3867698381767701 * -2 * c94 * c8;
            const double c210 = c209 / c96;
            const double c211 = c6 * c210;
            const double c212 = 73. * c208;
            const double c213 = c16 * c200 + ( 146. * 2 * c23 * c208)  / 2025. - ( 0.1645530784602055e-1 * ( c27 * c211 + c26 * c212) )  / 405. + 0.1102007147475196 * c198;
            const double c214 = c31 * c213;
            const double c215 =  - c106 * c214;
            const double c216 = 0.804 * ( c34 * c214 + c32 * c215) ;
            const double c217 = 8 * c39;
            const double c218 =  - c217 * c38;
            const double c219 = c218 / c116;
            const double c220 = 2 * c42 * c219;
            const double c221 = -2 * c119 * c220;
            const double c222 = 1.59096 * ( c45 * c220 + c43 * c221) ;
            const double c223 = c39 / 4.5577998723455969;
            const double c224 = 9. * c223;
            const double c225 = 0.4 * c39;
            const double c226 = ( c51 * c223 + c49 * c225)  / 4.5577998723455969;
            const double c227 = c226 / c128;
            const double c228 = 20. * c227;
            const double c229 = c228 * c50;
            const double c230 = c224 / c53 - c229 / c132;
            const double c231 = 10.3867698381767701 * -2 * c134 * c39;
            const double c232 = c231 / c136;
            const double c233 = c38 * c232;
            const double c234 = 73. * c230;
            const double c235 = c47 * c222 + ( 146. * 2 * c54 * c230)  / 2025. - ( 0.1645530784602055e-1 * ( c57 * c233 + c56 * c234) )  / 405. + 0.1102007147475196 * c220;
            const double c236 = c61 * c235;
            const double c237 =  - c146 * c236;
            const double c238 = 0.804 * ( c64 * c236 + c62 * c237) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c35 * c67 + c2 * c108)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c65 * c109 + c36 * c148)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c171 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c36 * c194 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c216 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c36 * c238 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c239 = c66 - 1;
            const double c240 = c68 - 1;
            const double c241 = gammaaa * c4 * c68 * std::pow(rhoa, c240);
            const double c242 = c74 * c70;
            const double c243 = c71 - 1;
            const double c244 = taua * c7 * c71 * std::pow(rhoa, c243);
            const double c245 = std::pow(c76, 2);
            const double c246 = 2 * ( std::pow(c77, 2) + c11 * ( c241 / c10 - c242 / c76 - ( ( c6 * 8 * c244 + c242)  / c76 - ( 2 * c10 * c74 * c75)  / c245) ) ) ;
            const double c247 = std::pow(c13, -4);
            const double c248 = 0.1645530784602055e-1 * c241;
            const double c249 = c244 - c241 / 8;
            const double c250 = c249 / 4.5577998723455969;
            const double c251 = c90 * c85;
            const double c252 = std::pow(c88, 2);
            const double c253 = std::pow(c92, 2);
            const double c254 = ( 9. * c250)  / c22 - c251 / c92 - ( ( c19 * 20. * ( ( c84 * c86 + c20 * c250 + c86 * c84 + c18 * 0.4 * c249)  / 4.5577998723455969 / c88 - ( 2 * c89 * c87)  / c252)  + c251)  / c92 - ( 2 * c22 * c90 * c91)  / c253)  + ( 0.3291061569204111e-1 * c241)  / 3.;
            const double c255 = std::pow(c9, -4);
            const double c256 = std::pow(c96, 2);
            const double c257 = std::pow(c30, -4);
            const double c258 = c101 * c104 + c31 * ( c81 * c82 + c16 * 1.59096 * ( c78 * c80 + c14 * c246 + c80 * c78 + c12 * -2 * ( c78 * -3 * c247 * c78 + c79 * c246) )  + c82 * c81 + c15 * c248 + ( 146. * 2 * ( std::pow(c93, 2) + c23 * c254) )  / 2025. - ( 0.1645530784602055e-1 * ( c98 * c99 + c27 * ( c70 * c97 + c25 * c241 + c97 * c70 + c6 * ( ( 10.3867698381767701 * -2 * ( c73 * -3 * c255 * c73 + c94 * c244) )  / c96 - ( 2 * c97 * c95)  / c256) )  + c99 * c98 + c26 * 73. * c254) )  / 405. + 0.1895718784525778e-1 * 2 * ( std::pow(c82, 2) + c16 * c248)  + 0.1102007147475196 * c246 + 0.33738687 * 3 * ( c82 * c100 + c28 * c248) )  + c104 * c101 + c29 * -2 * ( c103 * -3 * c257 * c103 + c102 * 0.2040060021774675e-1 * c241) ;
            const double c259 = std::pow(c33, -3);
            const double c260 = 2 * ( c77 * c149 + c11 * ( c69 / c10 - ( c74 * c5)  / c76) ) ;
            const double c261 = -3 * c247 * c150;
            const double c262 = 0.1645530784602055e-1 * c69;
            const double c263 =  - c69 / 8;
            const double c264 = c263 / 4.5577998723455969;
            const double c265 = 2 * c159;
            const double c266 = 2 * c22 * c160;
            const double c267 = ( 9. * c264)  / c22 - ( c160 * c85)  / c92 - ( ( c19 * 20. * ( ( c84 * c157 + c20 * c264 + c86 * c155 + c18 * 0.4 * c263)  / 4.5577998723455969 / c88 - ( c265 * c87)  / c252)  + c90 * c156)  / c92 - ( c266 * c91)  / c253)  + ( 0.3291061569204111e-1 * c69)  / 3.;
            const double c268 = -3 * c257 * c167;
            const double c269 = c101 * c168 + c31 * ( c81 * c153 + c16 * 1.59096 * ( c78 * c151 + c14 * c260 + c80 * c150 + c12 * -2 * ( c78 * c261 + c79 * c260) )  + c82 * c152 + c15 * c262 + ( 146. * 2 * ( c93 * c162 + c23 * c267) )  / 2025. - ( 0.1645530784602055e-1 * ( c98 * c164 + c27 * ( c25 * c69 + c97 * c5)  + c99 * c163 + c26 * 73. * c267) )  / 405. + 0.1895718784525778e-1 * 2 * ( c82 * c153 + c16 * c262)  + 0.1102007147475196 * c260 + 0.33738687 * 3 * ( c82 * c165 + c28 * c262) )  + c104 * c166 + c29 * -2 * ( c103 * c268 + c102 * 0.2040060021774675e-1 * c69) ;
            const double c270 = -2 * c259 * c169;
            const double c271 = 2 * c10 * c195;
            const double c272 = 2 * ( c77 * c197 + c11 * ( (  - c195 * c70)  / c76 - ( ( c6 * 8 * c72)  / c76 - ( c271 * c75)  / c245) ) ) ;
            const double c273 = -3 * c247 * c198;
            const double c274 = c72 / 4.5577998723455969;
            const double c275 = 2 * c205;
            const double c276 = 2 * c22 * c206;
            const double c277 = ( 9. * c274)  / c22 - ( c206 * c85)  / c92 - ( ( c19 * 20. * ( ( c84 * c203 + c20 * c274 + c86 * c201 + c18 * 0.4 * c72)  / 4.5577998723455969 / c88 - ( c275 * c87)  / c252)  + c90 * c202)  / c92 - ( c276 * c91)  / c253) ;
            const double c278 = -3 * c255 * c8;
            const double c279 = 2 * c210;
            const double c280 = c31 * ( c16 * 1.59096 * ( c78 * c199 + c14 * c272 + c80 * c198 + c12 * -2 * ( c78 * c273 + c79 * c272) )  + c82 * c200 + ( 146. * 2 * ( c93 * c208 + c23 * c277) )  / 2025. - ( 0.1645530784602055e-1 * ( c98 * c212 + c27 * ( c70 * c210 + c6 * ( ( 10.3867698381767701 * -2 * ( c73 * c278 + c94 * c72) )  / c96 - ( c279 * c95)  / c256) )  + c99 * c211 + c26 * 73. * c277) )  / 405. + 0.1102007147475196 * c272)  + c104 * c213;
            const double c281 = -2 * c259 * c214;
            const double c282 = gammabb * c4 * c68 * std::pow(rhob, c240);
            const double c283 = c114 * c111;
            const double c284 = taub * c7 * c71 * std::pow(rhob, c243);
            const double c285 = std::pow(c116, 2);
            const double c286 = 2 * ( std::pow(c117, 2) + c42 * ( c282 / c41 - c283 / c116 - ( ( c38 * 8 * c284 + c283)  / c116 - ( 2 * c41 * c114 * c115)  / c285) ) ) ;
            const double c287 = std::pow(c44, -4);
            const double c288 = 0.1645530784602055e-1 * c282;
            const double c289 = c284 - c282 / 8;
            const double c290 = c289 / 4.5577998723455969;
            const double c291 = c130 * c125;
            const double c292 = std::pow(c128, 2);
            const double c293 = std::pow(c132, 2);
            const double c294 = ( 9. * c290)  / c53 - c291 / c132 - ( ( c50 * 20. * ( ( c124 * c126 + c51 * c290 + c126 * c124 + c49 * 0.4 * c289)  / 4.5577998723455969 / c128 - ( 2 * c129 * c127)  / c292)  + c291)  / c132 - ( 2 * c53 * c130 * c131)  / c293)  + ( 0.3291061569204111e-1 * c282)  / 3.;
            const double c295 = std::pow(c40, -4);
            const double c296 = std::pow(c136, 2);
            const double c297 = std::pow(c60, -4);
            const double c298 = c141 * c144 + c61 * ( c121 * c122 + c47 * 1.59096 * ( c118 * c120 + c45 * c286 + c120 * c118 + c43 * -2 * ( c118 * -3 * c287 * c118 + c119 * c286) )  + c122 * c121 + c46 * c288 + ( 146. * 2 * ( std::pow(c133, 2) + c54 * c294) )  / 2025. - ( 0.1645530784602055e-1 * ( c138 * c139 + c57 * ( c111 * c137 + c55 * c282 + c137 * c111 + c38 * ( ( 10.3867698381767701 * -2 * ( c113 * -3 * c295 * c113 + c134 * c284) )  / c136 - ( 2 * c137 * c135)  / c296) )  + c139 * c138 + c56 * 73. * c294) )  / 405. + 0.1895718784525778e-1 * 2 * ( std::pow(c122, 2) + c47 * c288)  + 0.1102007147475196 * c286 + 0.33738687 * 3 * ( c122 * c140 + c58 * c288) )  + c144 * c141 + c59 * -2 * ( c143 * -3 * c297 * c143 + c142 * 0.2040060021774675e-1 * c282) ;
            const double c299 = std::pow(c63, -3);
            const double c300 = 2 * ( c117 * c172 + c42 * ( c110 / c41 - ( c114 * c37)  / c116) ) ;
            const double c301 = -3 * c287 * c173;
            const double c302 = 0.1645530784602055e-1 * c110;
            const double c303 =  - c110 / 8;
            const double c304 = c303 / 4.5577998723455969;
            const double c305 = 2 * c182;
            const double c306 = 2 * c53 * c183;
            const double c307 = ( 9. * c304)  / c53 - ( c183 * c125)  / c132 - ( ( c50 * 20. * ( ( c124 * c180 + c51 * c304 + c126 * c178 + c49 * 0.4 * c303)  / 4.5577998723455969 / c128 - ( c305 * c127)  / c292)  + c130 * c179)  / c132 - ( c306 * c131)  / c293)  + ( 0.3291061569204111e-1 * c110)  / 3.;
            const double c308 = -3 * c297 * c190;
            const double c309 = c141 * c191 + c61 * ( c121 * c176 + c47 * 1.59096 * ( c118 * c174 + c45 * c300 + c120 * c173 + c43 * -2 * ( c118 * c301 + c119 * c300) )  + c122 * c175 + c46 * c302 + ( 146. * 2 * ( c133 * c185 + c54 * c307) )  / 2025. - ( 0.1645530784602055e-1 * ( c138 * c187 + c57 * ( c55 * c110 + c137 * c37)  + c139 * c186 + c56 * 73. * c307) )  / 405. + 0.1895718784525778e-1 * 2 * ( c122 * c176 + c47 * c302)  + 0.1102007147475196 * c300 + 0.33738687 * 3 * ( c122 * c188 + c58 * c302) )  + c144 * c189 + c59 * -2 * ( c143 * c308 + c142 * 0.2040060021774675e-1 * c110) ;
            const double c310 = -2 * c299 * c192;
            const double c311 = 2 * c41 * c217;
            const double c312 = 2 * ( c117 * c219 + c42 * ( (  - c217 * c111)  / c116 - ( ( c38 * 8 * c112)  / c116 - ( c311 * c115)  / c285) ) ) ;
            const double c313 = -3 * c287 * c220;
            const double c314 = c112 / 4.5577998723455969;
            const double c315 = 2 * c227;
            const double c316 = 2 * c53 * c228;
            const double c317 = ( 9. * c314)  / c53 - ( c228 * c125)  / c132 - ( ( c50 * 20. * ( ( c124 * c225 + c51 * c314 + c126 * c223 + c49 * 0.4 * c112)  / 4.5577998723455969 / c128 - ( c315 * c127)  / c292)  + c130 * c224)  / c132 - ( c316 * c131)  / c293) ;
            const double c318 = -3 * c295 * c39;
            const double c319 = 2 * c232;
            const double c320 = c61 * ( c47 * 1.59096 * ( c118 * c221 + c45 * c312 + c120 * c220 + c43 * -2 * ( c118 * c313 + c119 * c312) )  + c122 * c222 + ( 146. * 2 * ( c133 * c230 + c54 * c317) )  / 2025. - ( 0.1645530784602055e-1 * ( c138 * c234 + c57 * ( c111 * c232 + c38 * ( ( 10.3867698381767701 * -2 * ( c113 * c318 + c134 * c112) )  / c136 - ( c319 * c135)  / c296) )  + c139 * c233 + c56 * 73. * c317) )  / 405. + 0.1102007147475196 * c312)  + c144 * c235;
            const double c321 = -2 * c299 * c236;
            const double c322 = 2 * std::pow(c149, 2);
            const double c323 = c160 * c156;
            const double c324 = (  - c323)  / c92 - ( ( c19 * 20. * ( ( c155 * c157 + c157 * c155)  / 4.5577998723455969 / c88 - ( c265 * c158)  / c252)  + c323)  / c92 - ( c266 * c161)  / c253) ;
            const double c325 = c166 * c168 + c31 * ( c152 * c153 + c16 * 1.59096 * ( c150 * c151 + c14 * c322 + c151 * c150 + c12 * -2 * ( c150 * c261 + c79 * c322) )  + c153 * c152 + ( 146. * 2 * ( std::pow(c162, 2) + c23 * c324) )  / 2025. - ( 0.1645530784602055e-1 * ( c163 * c164 + c164 * c163 + c26 * 73. * c324) )  / 405. + 0.1895718784525778e-1 * 2 * std::pow(c153, 2) + 0.1102007147475196 * c322 + 0.33738687 * 3 * c153 * c165)  + c168 * c166 + c29 * -2 * c167 * c268;
            const double c326 = 2 * ( c149 * c197 + c11 * (  - c195 * c5)  / c76) ;
            const double c327 = (  - c206 * c156)  / c92 - ( ( c19 * 20. * ( ( c155 * c203 + c157 * c201)  / 4.5577998723455969 / c88 - ( c275 * c158)  / c252)  + c160 * c202)  / c92 - ( c276 * c161)  / c253) ;
            const double c328 = c31 * ( c16 * 1.59096 * ( c150 * c199 + c14 * c326 + c151 * c198 + c12 * -2 * ( c150 * c273 + c79 * c326) )  + c153 * c200 + ( 146. * 2 * ( c162 * c208 + c23 * c327) )  / 2025. - ( 0.1645530784602055e-1 * ( c163 * c212 + c27 * c5 * c210 + c164 * c211 + c26 * 73. * c327) )  / 405. + 0.1102007147475196 * c326)  + c168 * c213;
            const double c329 = 2 * std::pow(c172, 2);
            const double c330 = c183 * c179;
            const double c331 = (  - c330)  / c132 - ( ( c50 * 20. * ( ( c178 * c180 + c180 * c178)  / 4.5577998723455969 / c128 - ( c305 * c181)  / c292)  + c330)  / c132 - ( c306 * c184)  / c293) ;
            const double c332 = c189 * c191 + c61 * ( c175 * c176 + c47 * 1.59096 * ( c173 * c174 + c45 * c329 + c174 * c173 + c43 * -2 * ( c173 * c301 + c119 * c329) )  + c176 * c175 + ( 146. * 2 * ( std::pow(c185, 2) + c54 * c331) )  / 2025. - ( 0.1645530784602055e-1 * ( c186 * c187 + c187 * c186 + c56 * 73. * c331) )  / 405. + 0.1895718784525778e-1 * 2 * std::pow(c176, 2) + 0.1102007147475196 * c329 + 0.33738687 * 3 * c176 * c188)  + c191 * c189 + c59 * -2 * c190 * c308;
            const double c333 = 2 * ( c172 * c219 + c42 * (  - c217 * c37)  / c116) ;
            const double c334 = (  - c228 * c179)  / c132 - ( ( c50 * 20. * ( ( c178 * c225 + c180 * c223)  / 4.5577998723455969 / c128 - ( c315 * c181)  / c292)  + c183 * c224)  / c132 - ( c316 * c184)  / c293) ;
            const double c335 = c61 * ( c47 * 1.59096 * ( c173 * c221 + c45 * c333 + c174 * c220 + c43 * -2 * ( c173 * c313 + c119 * c333) )  + c176 * c222 + ( 146. * 2 * ( c185 * c230 + c54 * c334) )  / 2025. - ( 0.1645530784602055e-1 * ( c186 * c234 + c57 * c37 * c232 + c187 * c233 + c56 * 73. * c334) )  / 405. + 0.1102007147475196 * c333)  + c191 * c235;
            const double c336 = 2 * ( std::pow(c197, 2) + c11 * (  - c271 * c196)  / c245) ;
            const double c337 = c206 * c202;
            const double c338 = (  - c337)  / c92 - ( ( c19 * 20. * ( ( c201 * c203 + c203 * c201)  / 4.5577998723455969 / c88 - ( c275 * c204)  / c252)  + c337)  / c92 - ( c276 * c207)  / c253) ;
            const double c339 = c31 * ( c16 * 1.59096 * ( c198 * c199 + c14 * c336 + c199 * c198 + c12 * -2 * ( c198 * c273 + c79 * c336) )  + ( 146. * 2 * ( std::pow(c208, 2) + c23 * c338) )  / 2025. - ( 0.1645530784602055e-1 * ( c211 * c212 + c27 * c6 * ( ( 10.3867698381767701 * -2 * c8 * c278)  / c96 - ( c279 * c209)  / c256)  + c212 * c211 + c26 * 73. * c338) )  / 405. + 0.1102007147475196 * c336) ;
            const double c340 = 2 * ( std::pow(c219, 2) + c42 * (  - c311 * c218)  / c285) ;
            const double c341 = c228 * c224;
            const double c342 = (  - c341)  / c132 - ( ( c50 * 20. * ( ( c223 * c225 + c225 * c223)  / 4.5577998723455969 / c128 - ( c315 * c226)  / c292)  + c341)  / c132 - ( c316 * c229)  / c293) ;
            const double c343 = c61 * ( c47 * 1.59096 * ( c220 * c221 + c45 * c340 + c221 * c220 + c43 * -2 * ( c220 * c313 + c119 * c340) )  + ( 146. * 2 * ( std::pow(c230, 2) + c54 * c342) )  / 2025. - ( 0.1645530784602055e-1 * ( c233 * c234 + c57 * c38 * ( ( 10.3867698381767701 * -2 * c39 * c318)  / c136 - ( c319 * c231)  / c296)  + c234 * c233 + c56 * 73. * c342) )  / 405. + 0.1102007147475196 * c340) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c67 * c108 + c35 * c1 * c66 * std::pow(rhoa, c239) + c108 * c67 + c2 * 0.804 * ( c105 * c107 + c34 * c258 + c107 * c105 + c32 * (  - ( c105 * -2 * c259 * c105 + c106 * c258) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c67 * c171 + c2 * 0.804 * ( c105 * c170 + c34 * c269 + c107 * c169 + c32 * (  - ( c105 * c270 + c106 * c269) ) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c67 * c216 + c2 * 0.804 * ( c105 * c215 + c34 * c280 + c107 * c214 + c32 * (  - ( c105 * c281 + c106 * c280) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c109 * c148 + c65 * c1 * c66 * std::pow(rhob, c239) + c148 * c109 + c36 * 0.804 * ( c145 * c147 + c64 * c298 + c147 * c145 + c62 * (  - ( c145 * -2 * c299 * c145 + c146 * c298) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c109 * c194 + c36 * 0.804 * ( c145 * c193 + c64 * c309 + c147 * c192 + c62 * (  - ( c145 * c310 + c146 * c309) ) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c109 * c238 + c36 * 0.804 * ( c145 * c237 + c64 * c320 + c147 * c236 + c62 * (  - ( c145 * c321 + c146 * c320) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * 0.804 * ( c169 * c170 + c34 * c325 + c170 * c169 + c32 * (  - ( c169 * c270 + c106 * c325) ) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * 0.804 * ( c169 * c215 + c34 * c328 + c170 * c214 + c32 * (  - ( c169 * c281 + c106 * c328) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c36 * 0.804 * ( c192 * c193 + c64 * c332 + c193 * c192 + c62 * (  - ( c192 * c310 + c146 * c332) ) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c36 * 0.804 * ( c192 * c237 + c64 * c335 + c193 * c236 + c62 * (  - ( c192 * c321 + c146 * c335) ) )  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * 0.804 * ( c214 * c215 + c34 * c339 + c215 * c214 + c32 * (  - ( c214 * c281 + c106 * c339) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c36 * 0.804 * ( c236 * c237 + c64 * c343 + c237 * c236 + c62 * (  - ( c236 * c321 + c146 * c343) ) )  : 0.);


            return result;
        }
    }
}

