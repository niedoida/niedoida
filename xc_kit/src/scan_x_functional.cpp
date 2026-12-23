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
        XCFunctionalData scan_x_functional(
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
            const double c3 = -8. / 3.;
            const double c4 = std::pow(rhoa, c3);
            const double c5 = gammaaa * c4;
            const double c6 = 0.1645530784602055e-1 * c5;
            const double c7 = std::pow(c6, 2);
            const double c8 = std::exp( - 0.1623867754686057e-1 * c5);
            const double c9 = -5. / 3.;
            const double c10 = std::pow(rhoa, c9);
            const double c11 = taua * c10 - c5 / 8;
            const double c12 = c11 / 4.5577998723455969;
            const double c13 = 1 - c12;
            const double c14 = std::pow(c13, 2);
            const double c15 = std::exp( - 0.5 * c14);
            const double c16 = 0.2577429052762639e-2 * c5 + 0.1208304597359457 * c13 * c15;
            const double c17 = 0.2031519487163031e-2 * c5 + 0.1218315102059958 * c7 * c8 + std::pow(c16, 2);
            const double c18 = c17 + 0.065;
            const double c19 = std::pow(c18, -1);
            const double c20 = 0.065 * c17 * c19 + 1;
            const double c21 = std::exp(0.8 / c13);
            const double c22 = 0.667 * c11;
            const double c23 = 4.5577998723455969 * c13;
            const double c24 = std::exp( - c22 / c23);
            const double c25 = (c12 >= 1.01 ?  - 1.24 * c21 : (0.99 >= c12 ? c24 : 0.));
            const double c26 = 1 - c25;
            const double c27 = c20 * c26 + 1.174 * c25;
            const double c28 = -1. / 4.;
            const double c29 =  - 4.9479 * std::pow(c6, c28);
            const double c30 = (c6 >= 1.0e-8 ?  - std::expm1(c29) : 1.);
            const double c31 = c27 * c30;
            const double c32 = std::pow(rhob, c1);
            const double c33 = std::pow(rhob, c3);
            const double c34 = gammabb * c33;
            const double c35 = 0.1645530784602055e-1 * c34;
            const double c36 = std::pow(c35, 2);
            const double c37 = std::exp( - 0.1623867754686057e-1 * c34);
            const double c38 = std::pow(rhob, c9);
            const double c39 = taub * c38 - c34 / 8;
            const double c40 = c39 / 4.5577998723455969;
            const double c41 = 1 - c40;
            const double c42 = std::pow(c41, 2);
            const double c43 = std::exp( - 0.5 * c42);
            const double c44 = 0.2577429052762639e-2 * c34 + 0.1208304597359457 * c41 * c43;
            const double c45 = 0.2031519487163031e-2 * c34 + 0.1218315102059958 * c36 * c37 + std::pow(c44, 2);
            const double c46 = c45 + 0.065;
            const double c47 = std::pow(c46, -1);
            const double c48 = 0.065 * c45 * c47 + 1;
            const double c49 = std::exp(0.8 / c41);
            const double c50 = 0.667 * c39;
            const double c51 = 4.5577998723455969 * c41;
            const double c52 = std::exp( - c50 / c51);
            const double c53 = (c40 >= 1.01 ?  - 1.24 * c49 : (0.99 >= c40 ? c52 : 0.));
            const double c54 = 1 - c53;
            const double c55 = c48 * c54 + 1.174 * c53;
            const double c56 =  - 4.9479 * std::pow(c35, c28);
            const double c57 = (c35 >= 1.0e-8 ?  - std::expm1(c56) : 1.);
            const double c58 = c55 * c57;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c31 : 0.) + (rhob >= eps ? -0.9305257363491 * c32 * c58 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c59 = c1 - 1;
            const double c60 = c1 * std::pow(rhoa, c59);
            const double c61 = c3 - 1;
            const double c62 = c3 * std::pow(rhoa, c61);
            const double c63 = gammaaa * c62;
            const double c64 = 0.1645530784602055e-1 * c63;
            const double c65 = 2 * c6 * c64;
            const double c66 =  - 0.1623867754686057e-1 * c63;
            const double c67 = c8 * c66;
            const double c68 = c9 - 1;
            const double c69 = c9 * std::pow(rhoa, c68);
            const double c70 = taua * c69 - c63 / 8;
            const double c71 =  - c70 / 4.5577998723455969;
            const double c72 = 2 * c13 * c71;
            const double c73 =  - 0.5 * c72;
            const double c74 = c15 * c73;
            const double c75 = 0.2577429052762639e-2 * c63 + 0.1208304597359457 * ( c15 * c71 + c13 * c74) ;
            const double c76 = 0.2031519487163031e-2 * c63 + 0.1218315102059958 * ( c8 * c65 + c7 * c67)  + 2 * c16 * c75;
            const double c77 = std::pow(c18, -2);
            const double c78 =  - c77 * c76;
            const double c79 = 0.065 * ( c19 * c76 + c17 * c78) ;
            const double c80 = -0.8 * c71;
            const double c81 = c80 / c14;
            const double c82 = c21 * c81;
            const double c83 = 0.667 * c70;
            const double c84 = 4.5577998723455969 * c71;
            const double c85 = c84 * c22;
            const double c86 = std::pow(c23, 2);
            const double c87 =  - ( c83 / c23 - c85 / c86) ;
            const double c88 = c24 * c87;
            const double c89 = (c12 >= 1.01 ?  - 1.24 * c82 : (0.99 >= c12 ? c88 : 0.));
            const double c90 =  - c89;
            const double c91 = c26 * c79 + c20 * c90 + 1.174 * c89;
            const double c92 = std::exp(c29);
            const double c93 = c28 - 1;
            const double c94 = c28 * std::pow(c6, c93);
            const double c95 =  - 4.9479 * c94 * c64;
            const double c96 = c92 * c95;
            const double c97 = (c6 >= 1.0e-8 ?  - c96 : 0.);
            const double c98 = c30 * c91 + c27 * c97;
            const double c99 = c1 * std::pow(rhob, c59);
            const double c100 = c3 * std::pow(rhob, c61);
            const double c101 = gammabb * c100;
            const double c102 = 0.1645530784602055e-1 * c101;
            const double c103 = 2 * c35 * c102;
            const double c104 =  - 0.1623867754686057e-1 * c101;
            const double c105 = c37 * c104;
            const double c106 = c9 * std::pow(rhob, c68);
            const double c107 = taub * c106 - c101 / 8;
            const double c108 =  - c107 / 4.5577998723455969;
            const double c109 = 2 * c41 * c108;
            const double c110 =  - 0.5 * c109;
            const double c111 = c43 * c110;
            const double c112 = 0.2577429052762639e-2 * c101 + 0.1208304597359457 * ( c43 * c108 + c41 * c111) ;
            const double c113 = 0.2031519487163031e-2 * c101 + 0.1218315102059958 * ( c37 * c103 + c36 * c105)  + 2 * c44 * c112;
            const double c114 = std::pow(c46, -2);
            const double c115 =  - c114 * c113;
            const double c116 = 0.065 * ( c47 * c113 + c45 * c115) ;
            const double c117 = -0.8 * c108;
            const double c118 = c117 / c42;
            const double c119 = c49 * c118;
            const double c120 = 0.667 * c107;
            const double c121 = 4.5577998723455969 * c108;
            const double c122 = c121 * c50;
            const double c123 = std::pow(c51, 2);
            const double c124 =  - ( c120 / c51 - c122 / c123) ;
            const double c125 = c52 * c124;
            const double c126 = (c40 >= 1.01 ?  - 1.24 * c119 : (0.99 >= c40 ? c125 : 0.));
            const double c127 =  - c126;
            const double c128 = c54 * c116 + c48 * c127 + 1.174 * c126;
            const double c129 = std::exp(c56);
            const double c130 = c28 * std::pow(c35, c93);
            const double c131 =  - 4.9479 * c130 * c102;
            const double c132 = c129 * c131;
            const double c133 = (c35 >= 1.0e-8 ?  - c132 : 0.);
            const double c134 = c57 * c128 + c55 * c133;
            const double c135 = 0.1645530784602055e-1 * c4;
            const double c136 = 2 * c6 * c135;
            const double c137 =  - 0.1623867754686057e-1 * c4;
            const double c138 = c8 * c137;
            const double c139 =  - c4 / 8;
            const double c140 =  - c139 / 4.5577998723455969;
            const double c141 = 2 * c13 * c140;
            const double c142 =  - 0.5 * c141;
            const double c143 = c15 * c142;
            const double c144 = 0.2577429052762639e-2 * c4 + 0.1208304597359457 * ( c15 * c140 + c13 * c143) ;
            const double c145 = 0.2031519487163031e-2 * c4 + 0.1218315102059958 * ( c8 * c136 + c7 * c138)  + 2 * c16 * c144;
            const double c146 =  - c77 * c145;
            const double c147 = 0.065 * ( c19 * c145 + c17 * c146) ;
            const double c148 = -0.8 * c140;
            const double c149 = c148 / c14;
            const double c150 = c21 * c149;
            const double c151 = 0.667 * c139;
            const double c152 = 4.5577998723455969 * c140;
            const double c153 = c152 * c22;
            const double c154 =  - ( c151 / c23 - c153 / c86) ;
            const double c155 = c24 * c154;
            const double c156 = (c12 >= 1.01 ?  - 1.24 * c150 : (0.99 >= c12 ? c155 : 0.));
            const double c157 =  - c156;
            const double c158 = c26 * c147 + c20 * c157 + 1.174 * c156;
            const double c159 =  - 4.9479 * c94 * c135;
            const double c160 = c92 * c159;
            const double c161 = (c6 >= 1.0e-8 ?  - c160 : 0.);
            const double c162 = c30 * c158 + c27 * c161;
            const double c163 = 0.1645530784602055e-1 * c33;
            const double c164 = 2 * c35 * c163;
            const double c165 =  - 0.1623867754686057e-1 * c33;
            const double c166 = c37 * c165;
            const double c167 =  - c33 / 8;
            const double c168 =  - c167 / 4.5577998723455969;
            const double c169 = 2 * c41 * c168;
            const double c170 =  - 0.5 * c169;
            const double c171 = c43 * c170;
            const double c172 = 0.2577429052762639e-2 * c33 + 0.1208304597359457 * ( c43 * c168 + c41 * c171) ;
            const double c173 = 0.2031519487163031e-2 * c33 + 0.1218315102059958 * ( c37 * c164 + c36 * c166)  + 2 * c44 * c172;
            const double c174 =  - c114 * c173;
            const double c175 = 0.065 * ( c47 * c173 + c45 * c174) ;
            const double c176 = -0.8 * c168;
            const double c177 = c176 / c42;
            const double c178 = c49 * c177;
            const double c179 = 0.667 * c167;
            const double c180 = 4.5577998723455969 * c168;
            const double c181 = c180 * c50;
            const double c182 =  - ( c179 / c51 - c181 / c123) ;
            const double c183 = c52 * c182;
            const double c184 = (c40 >= 1.01 ?  - 1.24 * c178 : (0.99 >= c40 ? c183 : 0.));
            const double c185 =  - c184;
            const double c186 = c54 * c175 + c48 * c185 + 1.174 * c184;
            const double c187 =  - 4.9479 * c130 * c163;
            const double c188 = c129 * c187;
            const double c189 = (c35 >= 1.0e-8 ?  - c188 : 0.);
            const double c190 = c57 * c186 + c55 * c189;
            const double c191 =  - c10 / 4.5577998723455969;
            const double c192 = 2 * c13 * c191;
            const double c193 =  - 0.5 * c192;
            const double c194 = c15 * c193;
            const double c195 = 0.1208304597359457 * ( c15 * c191 + c13 * c194) ;
            const double c196 = 2 * c16 * c195;
            const double c197 =  - c77 * c196;
            const double c198 = 0.065 * ( c19 * c196 + c17 * c197) ;
            const double c199 = -0.8 * c191;
            const double c200 = c199 / c14;
            const double c201 = c21 * c200;
            const double c202 = 0.667 * c10;
            const double c203 = 4.5577998723455969 * c191;
            const double c204 = c203 * c22;
            const double c205 =  - ( c202 / c23 - c204 / c86) ;
            const double c206 = c24 * c205;
            const double c207 = (c12 >= 1.01 ?  - 1.24 * c201 : (0.99 >= c12 ? c206 : 0.));
            const double c208 =  - c207;
            const double c209 = c26 * c198 + c20 * c208 + 1.174 * c207;
            const double c210 = c30 * c209;
            const double c211 =  - c38 / 4.5577998723455969;
            const double c212 = 2 * c41 * c211;
            const double c213 =  - 0.5 * c212;
            const double c214 = c43 * c213;
            const double c215 = 0.1208304597359457 * ( c43 * c211 + c41 * c214) ;
            const double c216 = 2 * c44 * c215;
            const double c217 =  - c114 * c216;
            const double c218 = 0.065 * ( c47 * c216 + c45 * c217) ;
            const double c219 = -0.8 * c211;
            const double c220 = c219 / c42;
            const double c221 = c49 * c220;
            const double c222 = 0.667 * c38;
            const double c223 = 4.5577998723455969 * c211;
            const double c224 = c223 * c50;
            const double c225 =  - ( c222 / c51 - c224 / c123) ;
            const double c226 = c52 * c225;
            const double c227 = (c40 >= 1.01 ?  - 1.24 * c221 : (0.99 >= c40 ? c226 : 0.));
            const double c228 =  - c227;
            const double c229 = c54 * c218 + c48 * c228 + 1.174 * c227;
            const double c230 = c57 * c229;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c31 * c60 + c2 * c98)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c58 * c99 + c32 * c134)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c162 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c32 * c190 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c210 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c32 * c230 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c231 = c59 - 1;
            const double c232 = c61 - 1;
            const double c233 = gammaaa * c3 * c61 * std::pow(rhoa, c232);
            const double c234 = 0.1645530784602055e-1 * c233;
            const double c235 = c68 - 1;
            const double c236 = taua * c9 * c68 * std::pow(rhoa, c235) - c233 / 8;
            const double c237 =  - c236 / 4.5577998723455969;
            const double c238 = 0.2031519487163031e-2 * c233 + 0.1218315102059958 * ( c65 * c67 + c8 * 2 * ( std::pow(c64, 2) + c6 * c234)  + c67 * c65 + c7 * ( c66 * c67 + c8 * (  - 0.1623867754686057e-1 * c233) ) )  + 2 * ( std::pow(c75, 2) + c16 * ( 0.2577429052762639e-2 * c233 + 0.1208304597359457 * ( c71 * c74 + c15 * c237 + c74 * c71 + c13 * ( c73 * c74 + c15 * (  - 0.5 * 2 * ( std::pow(c71, 2) + c13 * c237) ) ) ) ) ) ;
            const double c239 = std::pow(c18, -3);
            const double c240 = std::pow(c14, 2);
            const double c241 = c84 * c83;
            const double c242 = std::pow(c86, 2);
            const double c243 = (c12 >= 1.01 ?  - 1.24 * ( c81 * c82 + c21 * ( ( -0.8 * c237)  / c14 - ( c72 * c80)  / c240) )  : (0.99 >= c12 ? c87 * c88 + c24 * (  - ( ( 0.667 * c236)  / c23 - c241 / c86 - ( ( c22 * 4.5577998723455969 * c237 + c241)  / c86 - ( 2 * c23 * c84 * c85)  / c242) ) )  : 0.));
            const double c244 = c93 - 1;
            const double c245 = c93 * std::pow(c6, c244);
            const double c246 = 0.1645530784602055e-1 * c62;
            const double c247 =  - c62 / 8;
            const double c248 =  - c247 / 4.5577998723455969;
            const double c249 = 0.2031519487163031e-2 * c62 + 0.1218315102059958 * ( c65 * c138 + c8 * 2 * ( c64 * c135 + c6 * c246)  + c67 * c136 + c7 * ( c66 * c138 + c8 * (  - 0.1623867754686057e-1 * c62) ) )  + 2 * ( c75 * c144 + c16 * ( 0.2577429052762639e-2 * c62 + 0.1208304597359457 * ( c71 * c143 + c15 * c248 + c74 * c140 + c13 * ( c73 * c143 + c15 * (  - 0.5 * 2 * ( c71 * c140 + c13 * c248) ) ) ) ) ) ;
            const double c250 = -2 * c239 * c145;
            const double c251 = 2 * c23 * c152;
            const double c252 = (c12 >= 1.01 ?  - 1.24 * ( c81 * c150 + c21 * ( ( -0.8 * c248)  / c14 - ( c141 * c80)  / c240) )  : (0.99 >= c12 ? c87 * c155 + c24 * (  - ( ( 0.667 * c247)  / c23 - ( c152 * c83)  / c86 - ( ( c22 * 4.5577998723455969 * c248 + c84 * c151)  / c86 - ( c251 * c85)  / c242) ) )  : 0.));
            const double c253 = c28 * c245 * c135;
            const double c254 =  - c69 / 4.5577998723455969;
            const double c255 = 2 * ( c75 * c195 + c16 * 0.1208304597359457 * ( c71 * c194 + c15 * c254 + c74 * c191 + c13 * ( c73 * c194 + c15 * (  - 0.5 * 2 * ( c71 * c191 + c13 * c254) ) ) ) ) ;
            const double c256 = -2 * c239 * c196;
            const double c257 = 2 * c23 * c203;
            const double c258 = (c12 >= 1.01 ?  - 1.24 * ( c81 * c201 + c21 * ( ( -0.8 * c254)  / c14 - ( c192 * c80)  / c240) )  : (0.99 >= c12 ? c87 * c206 + c24 * (  - ( ( 0.667 * c69)  / c23 - ( c203 * c83)  / c86 - ( ( c22 * 4.5577998723455969 * c254 + c84 * c202)  / c86 - ( c257 * c85)  / c242) ) )  : 0.));
            const double c259 = gammabb * c3 * c61 * std::pow(rhob, c232);
            const double c260 = 0.1645530784602055e-1 * c259;
            const double c261 = taub * c9 * c68 * std::pow(rhob, c235) - c259 / 8;
            const double c262 =  - c261 / 4.5577998723455969;
            const double c263 = 0.2031519487163031e-2 * c259 + 0.1218315102059958 * ( c103 * c105 + c37 * 2 * ( std::pow(c102, 2) + c35 * c260)  + c105 * c103 + c36 * ( c104 * c105 + c37 * (  - 0.1623867754686057e-1 * c259) ) )  + 2 * ( std::pow(c112, 2) + c44 * ( 0.2577429052762639e-2 * c259 + 0.1208304597359457 * ( c108 * c111 + c43 * c262 + c111 * c108 + c41 * ( c110 * c111 + c43 * (  - 0.5 * 2 * ( std::pow(c108, 2) + c41 * c262) ) ) ) ) ) ;
            const double c264 = std::pow(c46, -3);
            const double c265 = std::pow(c42, 2);
            const double c266 = c121 * c120;
            const double c267 = std::pow(c123, 2);
            const double c268 = (c40 >= 1.01 ?  - 1.24 * ( c118 * c119 + c49 * ( ( -0.8 * c262)  / c42 - ( c109 * c117)  / c265) )  : (0.99 >= c40 ? c124 * c125 + c52 * (  - ( ( 0.667 * c261)  / c51 - c266 / c123 - ( ( c50 * 4.5577998723455969 * c262 + c266)  / c123 - ( 2 * c51 * c121 * c122)  / c267) ) )  : 0.));
            const double c269 = c93 * std::pow(c35, c244);
            const double c270 = 0.1645530784602055e-1 * c100;
            const double c271 =  - c100 / 8;
            const double c272 =  - c271 / 4.5577998723455969;
            const double c273 = 0.2031519487163031e-2 * c100 + 0.1218315102059958 * ( c103 * c166 + c37 * 2 * ( c102 * c163 + c35 * c270)  + c105 * c164 + c36 * ( c104 * c166 + c37 * (  - 0.1623867754686057e-1 * c100) ) )  + 2 * ( c112 * c172 + c44 * ( 0.2577429052762639e-2 * c100 + 0.1208304597359457 * ( c108 * c171 + c43 * c272 + c111 * c168 + c41 * ( c110 * c171 + c43 * (  - 0.5 * 2 * ( c108 * c168 + c41 * c272) ) ) ) ) ) ;
            const double c274 = -2 * c264 * c173;
            const double c275 = 2 * c51 * c180;
            const double c276 = (c40 >= 1.01 ?  - 1.24 * ( c118 * c178 + c49 * ( ( -0.8 * c272)  / c42 - ( c169 * c117)  / c265) )  : (0.99 >= c40 ? c124 * c183 + c52 * (  - ( ( 0.667 * c271)  / c51 - ( c180 * c120)  / c123 - ( ( c50 * 4.5577998723455969 * c272 + c121 * c179)  / c123 - ( c275 * c122)  / c267) ) )  : 0.));
            const double c277 = c28 * c269 * c163;
            const double c278 =  - c106 / 4.5577998723455969;
            const double c279 = 2 * ( c112 * c215 + c44 * 0.1208304597359457 * ( c108 * c214 + c43 * c278 + c111 * c211 + c41 * ( c110 * c214 + c43 * (  - 0.5 * 2 * ( c108 * c211 + c41 * c278) ) ) ) ) ;
            const double c280 = -2 * c264 * c216;
            const double c281 = 2 * c51 * c223;
            const double c282 = (c40 >= 1.01 ?  - 1.24 * ( c118 * c221 + c49 * ( ( -0.8 * c278)  / c42 - ( c212 * c117)  / c265) )  : (0.99 >= c40 ? c124 * c226 + c52 * (  - ( ( 0.667 * c106)  / c51 - ( c223 * c120)  / c123 - ( ( c50 * 4.5577998723455969 * c278 + c121 * c222)  / c123 - ( c281 * c122)  / c267) ) )  : 0.));
            const double c283 = 0.1218315102059958 * ( c136 * c138 + c8 * 2 * std::pow(c135, 2) + c138 * c136 + c7 * c137 * c138)  + 2 * ( std::pow(c144, 2) + c16 * 0.1208304597359457 * ( c140 * c143 + c143 * c140 + c13 * ( c142 * c143 + c15 * (  - 0.5 * 2 * std::pow(c140, 2)) ) ) ) ;
            const double c284 = c152 * c151;
            const double c285 = (c12 >= 1.01 ?  - 1.24 * ( c149 * c150 + c21 * (  - c141 * c148)  / c240)  : (0.99 >= c12 ? c154 * c155 + c24 * (  - ( (  - c284)  / c86 - ( c284 / c86 - ( c251 * c153)  / c242) ) )  : 0.));
            const double c286 = 2 * ( c144 * c195 + c16 * 0.1208304597359457 * ( c140 * c194 + c143 * c191 + c13 * ( c142 * c194 + c15 * (  - 0.5 * 2 * c140 * c191) ) ) ) ;
            const double c287 = (c12 >= 1.01 ?  - 1.24 * ( c149 * c201 + c21 * (  - c192 * c148)  / c240)  : (0.99 >= c12 ? c154 * c206 + c24 * (  - ( (  - c203 * c151)  / c86 - ( ( c152 * c202)  / c86 - ( c257 * c153)  / c242) ) )  : 0.));
            const double c288 = 0.1218315102059958 * ( c164 * c166 + c37 * 2 * std::pow(c163, 2) + c166 * c164 + c36 * c165 * c166)  + 2 * ( std::pow(c172, 2) + c44 * 0.1208304597359457 * ( c168 * c171 + c171 * c168 + c41 * ( c170 * c171 + c43 * (  - 0.5 * 2 * std::pow(c168, 2)) ) ) ) ;
            const double c289 = c180 * c179;
            const double c290 = (c40 >= 1.01 ?  - 1.24 * ( c177 * c178 + c49 * (  - c169 * c176)  / c265)  : (0.99 >= c40 ? c182 * c183 + c52 * (  - ( (  - c289)  / c123 - ( c289 / c123 - ( c275 * c181)  / c267) ) )  : 0.));
            const double c291 = 2 * ( c172 * c215 + c44 * 0.1208304597359457 * ( c168 * c214 + c171 * c211 + c41 * ( c170 * c214 + c43 * (  - 0.5 * 2 * c168 * c211) ) ) ) ;
            const double c292 = (c40 >= 1.01 ?  - 1.24 * ( c177 * c221 + c49 * (  - c212 * c176)  / c265)  : (0.99 >= c40 ? c182 * c226 + c52 * (  - ( (  - c223 * c179)  / c123 - ( ( c180 * c222)  / c123 - ( c281 * c181)  / c267) ) )  : 0.));
            const double c293 = 2 * ( std::pow(c195, 2) + c16 * 0.1208304597359457 * ( c191 * c194 + c194 * c191 + c13 * ( c193 * c194 + c15 * (  - 0.5 * 2 * std::pow(c191, 2)) ) ) ) ;
            const double c294 = c203 * c202;
            const double c295 = (c12 >= 1.01 ?  - 1.24 * ( c200 * c201 + c21 * (  - c192 * c199)  / c240)  : (0.99 >= c12 ? c205 * c206 + c24 * (  - ( (  - c294)  / c86 - ( c294 / c86 - ( c257 * c204)  / c242) ) )  : 0.));
            const double c296 = 2 * ( std::pow(c215, 2) + c44 * 0.1208304597359457 * ( c211 * c214 + c214 * c211 + c41 * ( c213 * c214 + c43 * (  - 0.5 * 2 * std::pow(c211, 2)) ) ) ) ;
            const double c297 = c223 * c222;
            const double c298 = (c40 >= 1.01 ?  - 1.24 * ( c220 * c221 + c49 * (  - c212 * c219)  / c265)  : (0.99 >= c40 ? c225 * c226 + c52 * (  - ( (  - c297)  / c123 - ( c297 / c123 - ( c281 * c224)  / c267) ) )  : 0.));
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c60 * c98 + c31 * c1 * c59 * std::pow(rhoa, c231) + c98 * c60 + c2 * ( c91 * c97 + c30 * ( c79 * c90 + c26 * 0.065 * ( c76 * c78 + c19 * c238 + c78 * c76 + c17 * (  - ( c76 * -2 * c239 * c76 + c77 * c238) ) )  + c90 * c79 + c20 * (  - c243)  + 1.174 * c243)  + c97 * c91 + c27 * (c6 >= 1.0e-8 ?  - ( c95 * c96 + c92 * (  - 4.9479 * ( c64 * c28 * c245 * c64 + c94 * c234) ) )  : 0.)) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c60 * c162 + c2 * ( c91 * c161 + c30 * ( c79 * c157 + c26 * 0.065 * ( c76 * c146 + c19 * c249 + c78 * c145 + c17 * (  - ( c76 * c250 + c77 * c249) ) )  + c90 * c147 + c20 * (  - c252)  + 1.174 * c252)  + c97 * c158 + c27 * (c6 >= 1.0e-8 ?  - ( c95 * c160 + c92 * (  - 4.9479 * ( c64 * c253 + c94 * c246) ) )  : 0.)) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c60 * c210 + c2 * ( c30 * ( c79 * c208 + c26 * 0.065 * ( c76 * c197 + c19 * c255 + c78 * c196 + c17 * (  - ( c76 * c256 + c77 * c255) ) )  + c90 * c198 + c20 * (  - c258)  + 1.174 * c258)  + c97 * c209) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c99 * c134 + c58 * c1 * c59 * std::pow(rhob, c231) + c134 * c99 + c32 * ( c128 * c133 + c57 * ( c116 * c127 + c54 * 0.065 * ( c113 * c115 + c47 * c263 + c115 * c113 + c45 * (  - ( c113 * -2 * c264 * c113 + c114 * c263) ) )  + c127 * c116 + c48 * (  - c268)  + 1.174 * c268)  + c133 * c128 + c55 * (c35 >= 1.0e-8 ?  - ( c131 * c132 + c129 * (  - 4.9479 * ( c102 * c28 * c269 * c102 + c130 * c260) ) )  : 0.)) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c99 * c190 + c32 * ( c128 * c189 + c57 * ( c116 * c185 + c54 * 0.065 * ( c113 * c174 + c47 * c273 + c115 * c173 + c45 * (  - ( c113 * c274 + c114 * c273) ) )  + c127 * c175 + c48 * (  - c276)  + 1.174 * c276)  + c133 * c186 + c55 * (c35 >= 1.0e-8 ?  - ( c131 * c188 + c129 * (  - 4.9479 * ( c102 * c277 + c130 * c270) ) )  : 0.)) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c99 * c230 + c32 * ( c57 * ( c116 * c228 + c54 * 0.065 * ( c113 * c217 + c47 * c279 + c115 * c216 + c45 * (  - ( c113 * c280 + c114 * c279) ) )  + c127 * c218 + c48 * (  - c282)  + 1.174 * c282)  + c133 * c229) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( c158 * c161 + c30 * ( c147 * c157 + c26 * 0.065 * ( c145 * c146 + c19 * c283 + c146 * c145 + c17 * (  - ( c145 * c250 + c77 * c283) ) )  + c157 * c147 + c20 * (  - c285)  + 1.174 * c285)  + c161 * c158 + c27 * (c6 >= 1.0e-8 ?  - ( c159 * c160 + c92 * (  - 4.9479 * c135 * c253) )  : 0.))  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c30 * ( c147 * c208 + c26 * 0.065 * ( c145 * c197 + c19 * c286 + c146 * c196 + c17 * (  - ( c145 * c256 + c77 * c286) ) )  + c157 * c198 + c20 * (  - c287)  + 1.174 * c287)  + c161 * c209)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c32 * ( c186 * c189 + c57 * ( c175 * c185 + c54 * 0.065 * ( c173 * c174 + c47 * c288 + c174 * c173 + c45 * (  - ( c173 * c274 + c114 * c288) ) )  + c185 * c175 + c48 * (  - c290)  + 1.174 * c290)  + c189 * c186 + c55 * (c35 >= 1.0e-8 ?  - ( c187 * c188 + c129 * (  - 4.9479 * c163 * c277) )  : 0.))  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c32 * ( c57 * ( c175 * c228 + c54 * 0.065 * ( c173 * c217 + c47 * c291 + c174 * c216 + c45 * (  - ( c173 * c280 + c114 * c291) ) )  + c185 * c218 + c48 * (  - c292)  + 1.174 * c292)  + c189 * c229)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * c30 * ( c198 * c208 + c26 * 0.065 * ( c196 * c197 + c19 * c293 + c197 * c196 + c17 * (  - ( c196 * c256 + c77 * c293) ) )  + c208 * c198 + c20 * (  - c295)  + 1.174 * c295)  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c32 * c57 * ( c218 * c228 + c54 * 0.065 * ( c216 * c217 + c47 * c296 + c217 * c216 + c45 * (  - ( c216 * c280 + c114 * c296) ) )  + c228 * c218 + c48 * (  - c298)  + 1.174 * c298)  : 0.);


            return result;
        }
    }
}

