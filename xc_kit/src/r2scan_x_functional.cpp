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
        XCFunctionalData r2scan_x_functional(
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
            const double c7 = std::exp( - 58.880459747221543 * std::pow(c6, 2));
            const double c8 = -0.1208210260883206 * c7 + 0.1234567901234568;
            const double c9 = c8 * c6;
            const double c10 = c9 + 0.065;
            const double c11 = std::pow(c10, -1);
            const double c12 = 0.065 * c9 * c11;
            const double c13 = -5. / 3.;
            const double c14 = std::pow(rhoa, c13);
            const double c15 = taua * c14 - c5 / 8;
            const double c16 = 0.125e-3 * c5 + 4.5577998723455969;
            const double c17 = std::pow(c16, -1);
            const double c18 = c15 * c17;
            const double c19 = 0.667 * c18;
            const double c20 = 1 - c18;
            const double c21 = std::exp( - c19 / c20);
            const double c22 = std::exp(0.8 / c20);
            const double c23 = (0 >= c18 ? c21 : (2.5 >= c18 ? horner(c18, 1., -0.667, -0.4445555, -0.66308660104933727, 1.451297044489773403, -0.887998041596667199, 0.23452894147857145, -0.23185843322340385e-1) :  - 1.24 * c22));
            const double c24 = 1.174 - ( c12 + 1) ;
            const double c25 = c12 + c23 * c24 + 1;
            const double c26 = -1. / 4.;
            const double c27 =  - 4.9479 * std::pow(c6, c26);
            const double c28 = (c6 >= 1.0e-8 ?  - std::expm1(c27) : 1.);
            const double c29 = c25 * c28;
            const double c30 = std::pow(rhob, c1);
            const double c31 = std::pow(rhob, c3);
            const double c32 = gammabb * c31;
            const double c33 = 0.1645530784602055e-1 * c32;
            const double c34 = std::exp( - 58.880459747221543 * std::pow(c33, 2));
            const double c35 = -0.1208210260883206 * c34 + 0.1234567901234568;
            const double c36 = c35 * c33;
            const double c37 = c36 + 0.065;
            const double c38 = std::pow(c37, -1);
            const double c39 = 0.065 * c36 * c38;
            const double c40 = std::pow(rhob, c13);
            const double c41 = taub * c40 - c32 / 8;
            const double c42 = 0.125e-3 * c32 + 4.5577998723455969;
            const double c43 = std::pow(c42, -1);
            const double c44 = c41 * c43;
            const double c45 = 0.667 * c44;
            const double c46 = 1 - c44;
            const double c47 = std::exp( - c45 / c46);
            const double c48 = std::exp(0.8 / c46);
            const double c49 = (0 >= c44 ? c47 : (2.5 >= c44 ? horner(c44, 1., -0.667, -0.4445555, -0.66308660104933727, 1.451297044489773403, -0.887998041596667199, 0.23452894147857145, -0.23185843322340385e-1) :  - 1.24 * c48));
            const double c50 = 1.174 - ( c39 + 1) ;
            const double c51 = c39 + c49 * c50 + 1;
            const double c52 =  - 4.9479 * std::pow(c33, c26);
            const double c53 = (c33 >= 1.0e-8 ?  - std::expm1(c52) : 1.);
            const double c54 = c51 * c53;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c29 : 0.) + (rhob >= eps ? -0.9305257363491 * c30 * c54 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c55 = c1 - 1;
            const double c56 = c1 * std::pow(rhoa, c55);
            const double c57 = c3 - 1;
            const double c58 = c3 * std::pow(rhoa, c57);
            const double c59 = gammaaa * c58;
            const double c60 = 0.1645530784602055e-1 * c59;
            const double c61 =  - 58.880459747221543 * 2 * c6 * c60;
            const double c62 = c7 * c61;
            const double c63 = -0.1208210260883206 * c62;
            const double c64 = c6 * c63 + c8 * c60;
            const double c65 = std::pow(c10, -2);
            const double c66 =  - c65 * c64;
            const double c67 = 0.065 * ( c11 * c64 + c9 * c66) ;
            const double c68 = c13 - 1;
            const double c69 = c13 * std::pow(rhoa, c68);
            const double c70 = taua * c69 - c59 / 8;
            const double c71 = std::pow(c16, -2);
            const double c72 = 0.125e-3 * c59;
            const double c73 =  - c71 * c72;
            const double c74 = c17 * c70 + c15 * c73;
            const double c75 = 0.667 * c74;
            const double c76 =  - c74;
            const double c77 = c76 * c19;
            const double c78 = std::pow(c20, 2);
            const double c79 =  - ( c75 / c20 - c77 / c78) ;
            const double c80 = c21 * c79;
            const double c81 = horner(c18, -0.667, -0.889111, -1.9892598031480118, 5.8051881779590936, -4.439990207983336, 1.4071736488714287, -0.1623009032563827);
            const double c82 = -0.8 * c76;
            const double c83 = c82 / c78;
            const double c84 = c22 * c83;
            const double c85 = (0 >= c18 ? c80 : (2.5 >= c18 ? c81 * c74 :  - 1.24 * c84));
            const double c86 =  - c67;
            const double c87 = c67 + c24 * c85 + c23 * c86;
            const double c88 = std::exp(c27);
            const double c89 = c26 - 1;
            const double c90 = c26 * std::pow(c6, c89);
            const double c91 =  - 4.9479 * c90 * c60;
            const double c92 = c88 * c91;
            const double c93 = (c6 >= 1.0e-8 ?  - c92 : 0.);
            const double c94 = c28 * c87 + c25 * c93;
            const double c95 = c1 * std::pow(rhob, c55);
            const double c96 = c3 * std::pow(rhob, c57);
            const double c97 = gammabb * c96;
            const double c98 = 0.1645530784602055e-1 * c97;
            const double c99 =  - 58.880459747221543 * 2 * c33 * c98;
            const double c100 = c34 * c99;
            const double c101 = -0.1208210260883206 * c100;
            const double c102 = c33 * c101 + c35 * c98;
            const double c103 = std::pow(c37, -2);
            const double c104 =  - c103 * c102;
            const double c105 = 0.065 * ( c38 * c102 + c36 * c104) ;
            const double c106 = c13 * std::pow(rhob, c68);
            const double c107 = taub * c106 - c97 / 8;
            const double c108 = std::pow(c42, -2);
            const double c109 = 0.125e-3 * c97;
            const double c110 =  - c108 * c109;
            const double c111 = c43 * c107 + c41 * c110;
            const double c112 = 0.667 * c111;
            const double c113 =  - c111;
            const double c114 = c113 * c45;
            const double c115 = std::pow(c46, 2);
            const double c116 =  - ( c112 / c46 - c114 / c115) ;
            const double c117 = c47 * c116;
            const double c118 = horner(c44, -0.667, -0.889111, -1.9892598031480118, 5.8051881779590936, -4.439990207983336, 1.4071736488714287, -0.1623009032563827);
            const double c119 = -0.8 * c113;
            const double c120 = c119 / c115;
            const double c121 = c48 * c120;
            const double c122 = (0 >= c44 ? c117 : (2.5 >= c44 ? c118 * c111 :  - 1.24 * c121));
            const double c123 =  - c105;
            const double c124 = c105 + c50 * c122 + c49 * c123;
            const double c125 = std::exp(c52);
            const double c126 = c26 * std::pow(c33, c89);
            const double c127 =  - 4.9479 * c126 * c98;
            const double c128 = c125 * c127;
            const double c129 = (c33 >= 1.0e-8 ?  - c128 : 0.);
            const double c130 = c53 * c124 + c51 * c129;
            const double c131 = 0.1645530784602055e-1 * c4;
            const double c132 =  - 58.880459747221543 * 2 * c6 * c131;
            const double c133 = c7 * c132;
            const double c134 = -0.1208210260883206 * c133;
            const double c135 = c6 * c134 + c8 * c131;
            const double c136 =  - c65 * c135;
            const double c137 = 0.065 * ( c11 * c135 + c9 * c136) ;
            const double c138 =  - c4 / 8;
            const double c139 = 0.125e-3 * c4;
            const double c140 =  - c71 * c139;
            const double c141 = c17 * c138 + c15 * c140;
            const double c142 = 0.667 * c141;
            const double c143 =  - c141;
            const double c144 = c143 * c19;
            const double c145 =  - ( c142 / c20 - c144 / c78) ;
            const double c146 = c21 * c145;
            const double c147 = -0.8 * c143;
            const double c148 = c147 / c78;
            const double c149 = c22 * c148;
            const double c150 = (0 >= c18 ? c146 : (2.5 >= c18 ? c81 * c141 :  - 1.24 * c149));
            const double c151 =  - c137;
            const double c152 = c137 + c24 * c150 + c23 * c151;
            const double c153 =  - 4.9479 * c90 * c131;
            const double c154 = c88 * c153;
            const double c155 = (c6 >= 1.0e-8 ?  - c154 : 0.);
            const double c156 = c28 * c152 + c25 * c155;
            const double c157 = 0.1645530784602055e-1 * c31;
            const double c158 =  - 58.880459747221543 * 2 * c33 * c157;
            const double c159 = c34 * c158;
            const double c160 = -0.1208210260883206 * c159;
            const double c161 = c33 * c160 + c35 * c157;
            const double c162 =  - c103 * c161;
            const double c163 = 0.065 * ( c38 * c161 + c36 * c162) ;
            const double c164 =  - c31 / 8;
            const double c165 = 0.125e-3 * c31;
            const double c166 =  - c108 * c165;
            const double c167 = c43 * c164 + c41 * c166;
            const double c168 = 0.667 * c167;
            const double c169 =  - c167;
            const double c170 = c169 * c45;
            const double c171 =  - ( c168 / c46 - c170 / c115) ;
            const double c172 = c47 * c171;
            const double c173 = -0.8 * c169;
            const double c174 = c173 / c115;
            const double c175 = c48 * c174;
            const double c176 = (0 >= c44 ? c172 : (2.5 >= c44 ? c118 * c167 :  - 1.24 * c175));
            const double c177 =  - c163;
            const double c178 = c163 + c50 * c176 + c49 * c177;
            const double c179 =  - 4.9479 * c126 * c157;
            const double c180 = c125 * c179;
            const double c181 = (c33 >= 1.0e-8 ?  - c180 : 0.);
            const double c182 = c53 * c178 + c51 * c181;
            const double c183 = c17 * c14;
            const double c184 = 0.667 * c183;
            const double c185 =  - c183;
            const double c186 = c185 * c19;
            const double c187 =  - ( c184 / c20 - c186 / c78) ;
            const double c188 = c21 * c187;
            const double c189 = -0.8 * c185;
            const double c190 = c189 / c78;
            const double c191 = c22 * c190;
            const double c192 = (0 >= c18 ? c188 : (2.5 >= c18 ? c81 * c183 :  - 1.24 * c191));
            const double c193 = c24 * c192;
            const double c194 = c28 * c193;
            const double c195 = c43 * c40;
            const double c196 = 0.667 * c195;
            const double c197 =  - c195;
            const double c198 = c197 * c45;
            const double c199 =  - ( c196 / c46 - c198 / c115) ;
            const double c200 = c47 * c199;
            const double c201 = -0.8 * c197;
            const double c202 = c201 / c115;
            const double c203 = c48 * c202;
            const double c204 = (0 >= c44 ? c200 : (2.5 >= c44 ? c118 * c195 :  - 1.24 * c203));
            const double c205 = c50 * c204;
            const double c206 = c53 * c205;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c29 * c56 + c2 * c94)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c54 * c95 + c30 * c130)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c156 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c30 * c182 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c194 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c30 * c206 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c207 = c55 - 1;
            const double c208 = c57 - 1;
            const double c209 = gammaaa * c3 * c57 * std::pow(rhoa, c208);
            const double c210 = 0.1645530784602055e-1 * c209;
            const double c211 = c63 * c60 + c6 * -0.1208210260883206 * ( c61 * c62 + c7 * (  - 58.880459747221543 * 2 * ( std::pow(c60, 2) + c6 * c210) ) )  + c60 * c63 + c8 * c210;
            const double c212 = std::pow(c10, -3);
            const double c213 = 0.065 * ( c64 * c66 + c11 * c211 + c66 * c64 + c9 * (  - ( c64 * -2 * c212 * c64 + c65 * c211) ) ) ;
            const double c214 = c68 - 1;
            const double c215 = std::pow(c16, -3);
            const double c216 = c70 * c73 + c17 * ( taua * c13 * c68 * std::pow(rhoa, c214) - c209 / 8)  + c73 * c70 + c15 * (  - ( c72 * -2 * c215 * c72 + c71 * 0.125e-3 * c209) ) ;
            const double c217 = c76 * c75;
            const double c218 =  - c216;
            const double c219 = 2 * c20 * c76;
            const double c220 = std::pow(c78, 2);
            const double c221 = horner(c18, -0.889111, -3.9785196062960236, 17.4155645338772808, -17.7599608319333439, 7.0358682443571435, -0.9738054195382961);
            const double c222 = c89 - 1;
            const double c223 = c89 * std::pow(c6, c222);
            const double c224 = 0.1645530784602055e-1 * c58;
            const double c225 = c63 * c131 + c6 * -0.1208210260883206 * ( c61 * c133 + c7 * (  - 58.880459747221543 * 2 * ( c60 * c131 + c6 * c224) ) )  + c60 * c134 + c8 * c224;
            const double c226 = -2 * c212 * c135;
            const double c227 = 0.065 * ( c64 * c136 + c11 * c225 + c66 * c135 + c9 * (  - ( c64 * c226 + c65 * c225) ) ) ;
            const double c228 = -2 * c215 * c139;
            const double c229 = c70 * c140 + c17 * (  - c58 / 8)  + c73 * c138 + c15 * (  - ( c72 * c228 + c71 * 0.125e-3 * c58) ) ;
            const double c230 =  - c229;
            const double c231 = 2 * c20 * c143;
            const double c232 = c221 * c141;
            const double c233 = c26 * c223 * c131;
            const double c234 = c17 * c69 + c73 * c14;
            const double c235 =  - c234;
            const double c236 = 2 * c20 * c185;
            const double c237 = c221 * c183;
            const double c238 = gammabb * c3 * c57 * std::pow(rhob, c208);
            const double c239 = 0.1645530784602055e-1 * c238;
            const double c240 = c101 * c98 + c33 * -0.1208210260883206 * ( c99 * c100 + c34 * (  - 58.880459747221543 * 2 * ( std::pow(c98, 2) + c33 * c239) ) )  + c98 * c101 + c35 * c239;
            const double c241 = std::pow(c37, -3);
            const double c242 = 0.065 * ( c102 * c104 + c38 * c240 + c104 * c102 + c36 * (  - ( c102 * -2 * c241 * c102 + c103 * c240) ) ) ;
            const double c243 = std::pow(c42, -3);
            const double c244 = c107 * c110 + c43 * ( taub * c13 * c68 * std::pow(rhob, c214) - c238 / 8)  + c110 * c107 + c41 * (  - ( c109 * -2 * c243 * c109 + c108 * 0.125e-3 * c238) ) ;
            const double c245 = c113 * c112;
            const double c246 =  - c244;
            const double c247 = 2 * c46 * c113;
            const double c248 = std::pow(c115, 2);
            const double c249 = horner(c44, -0.889111, -3.9785196062960236, 17.4155645338772808, -17.7599608319333439, 7.0358682443571435, -0.9738054195382961);
            const double c250 = c89 * std::pow(c33, c222);
            const double c251 = 0.1645530784602055e-1 * c96;
            const double c252 = c101 * c157 + c33 * -0.1208210260883206 * ( c99 * c159 + c34 * (  - 58.880459747221543 * 2 * ( c98 * c157 + c33 * c251) ) )  + c98 * c160 + c35 * c251;
            const double c253 = -2 * c241 * c161;
            const double c254 = 0.065 * ( c102 * c162 + c38 * c252 + c104 * c161 + c36 * (  - ( c102 * c253 + c103 * c252) ) ) ;
            const double c255 = -2 * c243 * c165;
            const double c256 = c107 * c166 + c43 * (  - c96 / 8)  + c110 * c164 + c41 * (  - ( c109 * c255 + c108 * 0.125e-3 * c96) ) ;
            const double c257 =  - c256;
            const double c258 = 2 * c46 * c169;
            const double c259 = c249 * c167;
            const double c260 = c26 * c250 * c157;
            const double c261 = c43 * c106 + c110 * c40;
            const double c262 =  - c261;
            const double c263 = 2 * c46 * c197;
            const double c264 = c249 * c195;
            const double c265 = c134 * c131 + c6 * -0.1208210260883206 * ( c132 * c133 + c7 * (  - 58.880459747221543 * 2 * std::pow(c131, 2)) )  + c131 * c134;
            const double c266 = 0.065 * ( c135 * c136 + c11 * c265 + c136 * c135 + c9 * (  - ( c135 * c226 + c65 * c265) ) ) ;
            const double c267 = c138 * c140 + c140 * c138 + c15 * (  - c139 * c228) ;
            const double c268 = c143 * c142;
            const double c269 =  - c267;
            const double c270 = c140 * c14;
            const double c271 =  - c270;
            const double c272 = c160 * c157 + c33 * -0.1208210260883206 * ( c158 * c159 + c34 * (  - 58.880459747221543 * 2 * std::pow(c157, 2)) )  + c157 * c160;
            const double c273 = 0.065 * ( c161 * c162 + c38 * c272 + c162 * c161 + c36 * (  - ( c161 * c253 + c103 * c272) ) ) ;
            const double c274 = c164 * c166 + c166 * c164 + c41 * (  - c165 * c255) ;
            const double c275 = c169 * c168;
            const double c276 =  - c274;
            const double c277 = c166 * c40;
            const double c278 =  - c277;
            const double c279 = c185 * c184;
            const double c280 = c197 * c196;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c56 * c94 + c29 * c1 * c55 * std::pow(rhoa, c207) + c94 * c56 + c2 * ( c87 * c93 + c28 * ( c213 + c85 * c86 + c24 * (0 >= c18 ? c79 * c80 + c21 * (  - ( ( 0.667 * c216)  / c20 - c217 / c78 - ( ( c19 * c218 + c217)  / c78 - ( c219 * c77)  / c220) ) )  : (2.5 >= c18 ? c74 * c221 * c74 + c81 * c216 :  - 1.24 * ( c83 * c84 + c22 * ( ( -0.8 * c218)  / c78 - ( c219 * c82)  / c220) ) )) + c86 * c85 + c23 * (  - c213) )  + c93 * c87 + c25 * (c6 >= 1.0e-8 ?  - ( c91 * c92 + c88 * (  - 4.9479 * ( c60 * c26 * c223 * c60 + c90 * c210) ) )  : 0.)) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c56 * c156 + c2 * ( c87 * c155 + c28 * ( c227 + c85 * c151 + c24 * (0 >= c18 ? c79 * c146 + c21 * (  - ( ( 0.667 * c229)  / c20 - ( c143 * c75)  / c78 - ( ( c19 * c230 + c76 * c142)  / c78 - ( c231 * c77)  / c220) ) )  : (2.5 >= c18 ? c74 * c232 + c81 * c229 :  - 1.24 * ( c83 * c149 + c22 * ( ( -0.8 * c230)  / c78 - ( c231 * c82)  / c220) ) )) + c86 * c150 + c23 * (  - c227) )  + c93 * c152 + c25 * (c6 >= 1.0e-8 ?  - ( c91 * c154 + c88 * (  - 4.9479 * ( c60 * c233 + c90 * c224) ) )  : 0.)) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c56 * c194 + c2 * ( c28 * ( c24 * (0 >= c18 ? c79 * c188 + c21 * (  - ( ( 0.667 * c234)  / c20 - ( c185 * c75)  / c78 - ( ( c19 * c235 + c76 * c184)  / c78 - ( c236 * c77)  / c220) ) )  : (2.5 >= c18 ? c74 * c237 + c81 * c234 :  - 1.24 * ( c83 * c191 + c22 * ( ( -0.8 * c235)  / c78 - ( c236 * c82)  / c220) ) )) + c86 * c192)  + c93 * c193) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c95 * c130 + c54 * c1 * c55 * std::pow(rhob, c207) + c130 * c95 + c30 * ( c124 * c129 + c53 * ( c242 + c122 * c123 + c50 * (0 >= c44 ? c116 * c117 + c47 * (  - ( ( 0.667 * c244)  / c46 - c245 / c115 - ( ( c45 * c246 + c245)  / c115 - ( c247 * c114)  / c248) ) )  : (2.5 >= c44 ? c111 * c249 * c111 + c118 * c244 :  - 1.24 * ( c120 * c121 + c48 * ( ( -0.8 * c246)  / c115 - ( c247 * c119)  / c248) ) )) + c123 * c122 + c49 * (  - c242) )  + c129 * c124 + c51 * (c33 >= 1.0e-8 ?  - ( c127 * c128 + c125 * (  - 4.9479 * ( c98 * c26 * c250 * c98 + c126 * c239) ) )  : 0.)) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c95 * c182 + c30 * ( c124 * c181 + c53 * ( c254 + c122 * c177 + c50 * (0 >= c44 ? c116 * c172 + c47 * (  - ( ( 0.667 * c256)  / c46 - ( c169 * c112)  / c115 - ( ( c45 * c257 + c113 * c168)  / c115 - ( c258 * c114)  / c248) ) )  : (2.5 >= c44 ? c111 * c259 + c118 * c256 :  - 1.24 * ( c120 * c175 + c48 * ( ( -0.8 * c257)  / c115 - ( c258 * c119)  / c248) ) )) + c123 * c176 + c49 * (  - c254) )  + c129 * c178 + c51 * (c33 >= 1.0e-8 ?  - ( c127 * c180 + c125 * (  - 4.9479 * ( c98 * c260 + c126 * c251) ) )  : 0.)) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c95 * c206 + c30 * ( c53 * ( c50 * (0 >= c44 ? c116 * c200 + c47 * (  - ( ( 0.667 * c261)  / c46 - ( c197 * c112)  / c115 - ( ( c45 * c262 + c113 * c196)  / c115 - ( c263 * c114)  / c248) ) )  : (2.5 >= c44 ? c111 * c264 + c118 * c261 :  - 1.24 * ( c120 * c203 + c48 * ( ( -0.8 * c262)  / c115 - ( c263 * c119)  / c248) ) )) + c123 * c204)  + c129 * c205) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( c152 * c155 + c28 * ( c266 + c150 * c151 + c24 * (0 >= c18 ? c145 * c146 + c21 * (  - ( ( 0.667 * c267)  / c20 - c268 / c78 - ( ( c19 * c269 + c268)  / c78 - ( c231 * c144)  / c220) ) )  : (2.5 >= c18 ? c141 * c232 + c81 * c267 :  - 1.24 * ( c148 * c149 + c22 * ( ( -0.8 * c269)  / c78 - ( c231 * c147)  / c220) ) )) + c151 * c150 + c23 * (  - c266) )  + c155 * c152 + c25 * (c6 >= 1.0e-8 ?  - ( c153 * c154 + c88 * (  - 4.9479 * c131 * c233) )  : 0.))  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c28 * ( c24 * (0 >= c18 ? c145 * c188 + c21 * (  - ( ( 0.667 * c270)  / c20 - ( c185 * c142)  / c78 - ( ( c19 * c271 + c143 * c184)  / c78 - ( c236 * c144)  / c220) ) )  : (2.5 >= c18 ? c141 * c237 + c81 * c270 :  - 1.24 * ( c148 * c191 + c22 * ( ( -0.8 * c271)  / c78 - ( c236 * c147)  / c220) ) )) + c151 * c192)  + c155 * c193)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c30 * ( c178 * c181 + c53 * ( c273 + c176 * c177 + c50 * (0 >= c44 ? c171 * c172 + c47 * (  - ( ( 0.667 * c274)  / c46 - c275 / c115 - ( ( c45 * c276 + c275)  / c115 - ( c258 * c170)  / c248) ) )  : (2.5 >= c44 ? c167 * c259 + c118 * c274 :  - 1.24 * ( c174 * c175 + c48 * ( ( -0.8 * c276)  / c115 - ( c258 * c173)  / c248) ) )) + c177 * c176 + c49 * (  - c273) )  + c181 * c178 + c51 * (c33 >= 1.0e-8 ?  - ( c179 * c180 + c125 * (  - 4.9479 * c157 * c260) )  : 0.))  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c30 * ( c53 * ( c50 * (0 >= c44 ? c171 * c200 + c47 * (  - ( ( 0.667 * c277)  / c46 - ( c197 * c168)  / c115 - ( ( c45 * c278 + c169 * c196)  / c115 - ( c263 * c170)  / c248) ) )  : (2.5 >= c44 ? c167 * c264 + c118 * c277 :  - 1.24 * ( c174 * c203 + c48 * ( ( -0.8 * c278)  / c115 - ( c263 * c173)  / c248) ) )) + c177 * c204)  + c181 * c205)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * c28 * c24 * (0 >= c18 ? c187 * c188 + c21 * (  - ( (  - c279)  / c78 - ( c279 / c78 - ( c236 * c186)  / c220) ) )  : (2.5 >= c18 ? c183 * c237 :  - 1.24 * ( c190 * c191 + c22 * (  - c236 * c189)  / c220) )) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c30 * c53 * c50 * (0 >= c44 ? c199 * c200 + c47 * (  - ( (  - c280)  / c115 - ( c280 / c115 - ( c263 * c198)  / c248) ) )  : (2.5 >= c44 ? c195 * c264 :  - 1.24 * ( c202 * c203 + c48 * (  - c263 * c201)  / c248) )) : 0.);


            return result;
        }
    }
}

