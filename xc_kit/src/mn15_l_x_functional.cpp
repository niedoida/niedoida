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
        XCFunctionalData mn15_l_x_functional(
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

            const double c1 = std::pow(rhoa, 1.33333333333333333333);
            const double c2 = std::pow(rhoa, -1.66666666666666666666);
            const double c3 = taua * c2;
            const double c4 = 4.55779987234559713728 - c3;
            const double c5 = c3 + 4.55779987234559713728;
            const double c6 = std::pow(c5, -1);
            const double c7 = c4 * c6;
            const double c8 = std::pow(rhoa, -2.66666666666666666666);
            const double c9 = gammaaa * c8;
            const double c10 = 0.004 * c9 + 1.;
            const double c11 = std::pow(c10, -1);
            const double c12 = c9 * c11;
            const double c13 = horner(c7, -8.07344065, 2.429988978, 11.09485698);
            const double c14 = horner(c7, 9.419643818, 11.83939406, 5.086951311, 4.302369948) + 0.004 * c12 * c13;
            const double c15 = horner(c7, 0.972245178, -6.697641991, -4.322814495, -6.786641376, -5.687461462) + 0.004 * c12 * c14;
            const double c16 = 0.4 * std::pow(rhoa, -0.33333333333333333333) + 1.;
            const double c17 = std::pow(c16, -1);
            const double c18 = horner(c7, 0.599342114, 2.241702738, 2.035713838);
            const double c19 = horner(c7, -5.825759145, 2.537532196, 3.143390933, 2.939126332) + 0.004 * c12 * c18;
            const double c20 = horner(c7, 7.882032871, 11.93400684, 9.852928303);
            const double c21 = horner(c7, 0.584030245, -0.720941131, -2.836037078);
            const double c22 = horner(c7, -1.525344043, -2.325875691, 1.141940663, -1.563165026) + 0.004 * c12 * c20 + c17 * c21;
            const double c23 = horner(c7, 1.247333909, 3.700485291, 0.867791614, -0.591190518, -0.295305435) + 0.004 * c12 * c19 + c17 * c22;
            const double c24 = horner(c7, 0.670864162, -0.822003903, -1.022407046, 1.689460986, -0.00562032, -0.110293849) + 0.004 * c12 * c15 + c17 * c23;
            const double c25 = std::pow(rhob, 1.33333333333333333333);
            const double c26 = std::pow(rhob, -1.66666666666666666666);
            const double c27 = taub * c26;
            const double c28 = 4.55779987234559713728 - c27;
            const double c29 = c27 + 4.55779987234559713728;
            const double c30 = std::pow(c29, -1);
            const double c31 = c28 * c30;
            const double c32 = std::pow(rhob, -2.66666666666666666666);
            const double c33 = gammabb * c32;
            const double c34 = 0.004 * c33 + 1.;
            const double c35 = std::pow(c34, -1);
            const double c36 = c33 * c35;
            const double c37 = horner(c31, -8.07344065, 2.429988978, 11.09485698);
            const double c38 = horner(c31, 9.419643818, 11.83939406, 5.086951311, 4.302369948) + 0.004 * c36 * c37;
            const double c39 = horner(c31, 0.972245178, -6.697641991, -4.322814495, -6.786641376, -5.687461462) + 0.004 * c36 * c38;
            const double c40 = 0.4 * std::pow(rhob, -0.33333333333333333333) + 1.;
            const double c41 = std::pow(c40, -1);
            const double c42 = horner(c31, 0.599342114, 2.241702738, 2.035713838);
            const double c43 = horner(c31, -5.825759145, 2.537532196, 3.143390933, 2.939126332) + 0.004 * c36 * c42;
            const double c44 = horner(c31, 7.882032871, 11.93400684, 9.852928303);
            const double c45 = horner(c31, 0.584030245, -0.720941131, -2.836037078);
            const double c46 = horner(c31, -1.525344043, -2.325875691, 1.141940663, -1.563165026) + 0.004 * c36 * c44 + c41 * c45;
            const double c47 = horner(c31, 1.247333909, 3.700485291, 0.867791614, -0.591190518, -0.295305435) + 0.004 * c36 * c43 + c41 * c46;
            const double c48 = horner(c31, 0.670864162, -0.822003903, -1.022407046, 1.689460986, -0.00562032, -0.110293849) + 0.004 * c36 * c39 + c41 * c47;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c24 : 0.) + (rhob >= eps ? -0.930525736349100025 * c25 * c48 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c49 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c50 = horner(c7, -0.822003903, -2.044814092, 5.068382958, -0.02248128, -0.551469245);
            const double c51 = -1.66666666666666666666 * c8;
            const double c52 = taua * c51;
            const double c53 =  - c52;
            const double c54 = std::pow(c5, -2);
            const double c55 =  - c54 * c52;
            const double c56 = c6 * c53 + c4 * c55;
            const double c57 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c58 = gammaaa * c57;
            const double c59 = std::pow(c10, -2);
            const double c60 = 0.004 * c58;
            const double c61 =  - c59 * c60;
            const double c62 = c11 * c58 + c9 * c61;
            const double c63 = horner(c7, -6.697641991, -8.64562899, -20.359924128, -22.749845848);
            const double c64 = horner(c7, 11.83939406, 10.173902622, 12.907109844);
            const double c65 = horner(c7, 2.429988978, 22.18971396);
            const double c66 = c65 * c56;
            const double c67 = c64 * c56 + 0.004 * ( c13 * c62 + c12 * c66) ;
            const double c68 = c63 * c56 + 0.004 * ( c14 * c62 + c12 * c67) ;
            const double c69 = std::pow(c16, -2);
            const double c70 = 0.4 * -0.33333333333333333333 * std::pow(rhoa, -1.33333333333333333333);
            const double c71 =  - c69 * c70;
            const double c72 = horner(c7, 3.700485291, 1.735583228, -1.773571554, -1.18122174);
            const double c73 = horner(c7, 2.537532196, 6.286781866, 8.817378996);
            const double c74 = horner(c7, 2.241702738, 4.071427676);
            const double c75 = c74 * c56;
            const double c76 = c73 * c56 + 0.004 * ( c18 * c62 + c12 * c75) ;
            const double c77 = horner(c7, -2.325875691, 2.283881326, -4.689495078);
            const double c78 = horner(c7, 11.93400684, 19.705856606);
            const double c79 = c78 * c56;
            const double c80 = horner(c7, -0.720941131, -5.672074156);
            const double c81 = c80 * c56;
            const double c82 = c77 * c56 + 0.004 * ( c20 * c62 + c12 * c79)  + c21 * c71 + c17 * c81;
            const double c83 = c72 * c56 + 0.004 * ( c19 * c62 + c12 * c76)  + c22 * c71 + c17 * c82;
            const double c84 = c50 * c56 + 0.004 * ( c15 * c62 + c12 * c68)  + c23 * c71 + c17 * c83;
            const double c85 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c86 = horner(c31, -0.822003903, -2.044814092, 5.068382958, -0.02248128, -0.551469245);
            const double c87 = -1.66666666666666666666 * c32;
            const double c88 = taub * c87;
            const double c89 =  - c88;
            const double c90 = std::pow(c29, -2);
            const double c91 =  - c90 * c88;
            const double c92 = c30 * c89 + c28 * c91;
            const double c93 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c94 = gammabb * c93;
            const double c95 = std::pow(c34, -2);
            const double c96 = 0.004 * c94;
            const double c97 =  - c95 * c96;
            const double c98 = c35 * c94 + c33 * c97;
            const double c99 = horner(c31, -6.697641991, -8.64562899, -20.359924128, -22.749845848);
            const double c100 = horner(c31, 11.83939406, 10.173902622, 12.907109844);
            const double c101 = horner(c31, 2.429988978, 22.18971396);
            const double c102 = c101 * c92;
            const double c103 = c100 * c92 + 0.004 * ( c37 * c98 + c36 * c102) ;
            const double c104 = c99 * c92 + 0.004 * ( c38 * c98 + c36 * c103) ;
            const double c105 = std::pow(c40, -2);
            const double c106 = 0.4 * -0.33333333333333333333 * std::pow(rhob, -1.33333333333333333333);
            const double c107 =  - c105 * c106;
            const double c108 = horner(c31, 3.700485291, 1.735583228, -1.773571554, -1.18122174);
            const double c109 = horner(c31, 2.537532196, 6.286781866, 8.817378996);
            const double c110 = horner(c31, 2.241702738, 4.071427676);
            const double c111 = c110 * c92;
            const double c112 = c109 * c92 + 0.004 * ( c42 * c98 + c36 * c111) ;
            const double c113 = horner(c31, -2.325875691, 2.283881326, -4.689495078);
            const double c114 = horner(c31, 11.93400684, 19.705856606);
            const double c115 = c114 * c92;
            const double c116 = horner(c31, -0.720941131, -5.672074156);
            const double c117 = c116 * c92;
            const double c118 = c113 * c92 + 0.004 * ( c44 * c98 + c36 * c115)  + c45 * c107 + c41 * c117;
            const double c119 = c108 * c92 + 0.004 * ( c43 * c98 + c36 * c112)  + c46 * c107 + c41 * c118;
            const double c120 = c86 * c92 + 0.004 * ( c39 * c98 + c36 * c104)  + c47 * c107 + c41 * c119;
            const double c121 = 0.004 * c8;
            const double c122 =  - c59 * c121;
            const double c123 = c11 * c8 + c9 * c122;
            const double c124 = 0.004 * c13 * c123;
            const double c125 = 0.004 * ( c14 * c123 + c12 * c124) ;
            const double c126 = 0.004 * c18 * c123;
            const double c127 = 0.004 * c20 * c123;
            const double c128 = 0.004 * ( c19 * c123 + c12 * c126)  + c17 * c127;
            const double c129 = 0.004 * ( c15 * c123 + c12 * c125)  + c17 * c128;
            const double c130 = 0.004 * c32;
            const double c131 =  - c95 * c130;
            const double c132 = c35 * c32 + c33 * c131;
            const double c133 = 0.004 * c37 * c132;
            const double c134 = 0.004 * ( c38 * c132 + c36 * c133) ;
            const double c135 = 0.004 * c42 * c132;
            const double c136 = 0.004 * c44 * c132;
            const double c137 = 0.004 * ( c43 * c132 + c36 * c135)  + c41 * c136;
            const double c138 = 0.004 * ( c39 * c132 + c36 * c134)  + c41 * c137;
            const double c139 =  - c2;
            const double c140 =  - c54 * c2;
            const double c141 = c6 * c139 + c4 * c140;
            const double c142 = c65 * c141;
            const double c143 = c64 * c141 + 0.004 * c12 * c142;
            const double c144 = c63 * c141 + 0.004 * c12 * c143;
            const double c145 = c74 * c141;
            const double c146 = c73 * c141 + 0.004 * c12 * c145;
            const double c147 = c78 * c141;
            const double c148 = c80 * c141;
            const double c149 = c77 * c141 + 0.004 * c12 * c147 + c17 * c148;
            const double c150 = c72 * c141 + 0.004 * c12 * c146 + c17 * c149;
            const double c151 = c50 * c141 + 0.004 * c12 * c144 + c17 * c150;
            const double c152 =  - c26;
            const double c153 =  - c90 * c26;
            const double c154 = c30 * c152 + c28 * c153;
            const double c155 = c101 * c154;
            const double c156 = c100 * c154 + 0.004 * c36 * c155;
            const double c157 = c99 * c154 + 0.004 * c36 * c156;
            const double c158 = c110 * c154;
            const double c159 = c109 * c154 + 0.004 * c36 * c158;
            const double c160 = c114 * c154;
            const double c161 = c116 * c154;
            const double c162 = c113 * c154 + 0.004 * c36 * c160 + c41 * c161;
            const double c163 = c108 * c154 + 0.004 * c36 * c159 + c41 * c162;
            const double c164 = c86 * c154 + 0.004 * c36 * c157 + c41 * c163;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c24 * c49 + c1 * c84)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c48 * c85 + c25 * c120)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c129 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c25 * c138 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c151 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c25 * c164 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c165 = horner(c7, -2.044814092, 10.136765916, -0.06744384, -2.20587698);
            const double c166 = taua * -1.66666666666666666666 * c57;
            const double c167 = std::pow(c5, -3);
            const double c168 = c53 * c55 + c6 * (  - c166)  + c55 * c53 + c4 * (  - ( c52 * -2. * c167 * c52 + c54 * c166) ) ;
            const double c169 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c170 = std::pow(c10, -3);
            const double c171 = c58 * c61 + c11 * c169 + c61 * c58 + c9 * (  - ( c60 * -2. * c170 * c60 + c59 * 0.004 * c169) ) ;
            const double c172 = horner(c7, -8.64562899, -40.719848256, -68.249537544);
            const double c173 = horner(c7, 10.173902622, 25.814219688);
            const double c174 =  - ( c70 * -2. * std::pow(c16, -3) * c70 + c69 * 0.4 * -0.33333333333333333333 * -1.33333333333333333333 * std::pow(rhoa, -2.33333333333333333333)) ;
            const double c175 = horner(c7, 1.735583228, -3.547143108, -3.54366522);
            const double c176 = horner(c7, 6.286781866, 17.634757992);
            const double c177 = horner(c7, 2.283881326, -9.378990156);
            const double c178 = -2. * c170 * c121;
            const double c179 = c58 * c122 + c11 * c57 + c61 * c8 + c9 * (  - ( c60 * c178 + c59 * 0.004 * c57) ) ;
            const double c180 = c165 * c141;
            const double c181 = -2. * c167 * c2;
            const double c182 = c53 * c140 + c6 * (  - c51)  + c55 * c139 + c4 * (  - ( c52 * c181 + c54 * c51) ) ;
            const double c183 = c172 * c141;
            const double c184 = c173 * c141;
            const double c185 = 22.18971396 * c141;
            const double c186 = c175 * c141;
            const double c187 = c176 * c141;
            const double c188 = 4.071427676 * c141;
            const double c189 = c177 * c141;
            const double c190 = 19.705856606 * c141;
            const double c191 = -5.672074156 * c141;
            const double c192 = horner(c31, -2.044814092, 10.136765916, -0.06744384, -2.20587698);
            const double c193 = taub * -1.66666666666666666666 * c93;
            const double c194 = std::pow(c29, -3);
            const double c195 = c89 * c91 + c30 * (  - c193)  + c91 * c89 + c28 * (  - ( c88 * -2. * c194 * c88 + c90 * c193) ) ;
            const double c196 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c197 = std::pow(c34, -3);
            const double c198 = c94 * c97 + c35 * c196 + c97 * c94 + c33 * (  - ( c96 * -2. * c197 * c96 + c95 * 0.004 * c196) ) ;
            const double c199 = horner(c31, -8.64562899, -40.719848256, -68.249537544);
            const double c200 = horner(c31, 10.173902622, 25.814219688);
            const double c201 =  - ( c106 * -2. * std::pow(c40, -3) * c106 + c105 * 0.4 * -0.33333333333333333333 * -1.33333333333333333333 * std::pow(rhob, -2.33333333333333333333)) ;
            const double c202 = horner(c31, 1.735583228, -3.547143108, -3.54366522);
            const double c203 = horner(c31, 6.286781866, 17.634757992);
            const double c204 = horner(c31, 2.283881326, -9.378990156);
            const double c205 = -2. * c197 * c130;
            const double c206 = c94 * c131 + c35 * c93 + c97 * c32 + c33 * (  - ( c96 * c205 + c95 * 0.004 * c93) ) ;
            const double c207 = c192 * c154;
            const double c208 = -2. * c194 * c26;
            const double c209 = c89 * c153 + c30 * (  - c87)  + c91 * c152 + c28 * (  - ( c88 * c208 + c90 * c87) ) ;
            const double c210 = c199 * c154;
            const double c211 = c200 * c154;
            const double c212 = 22.18971396 * c154;
            const double c213 = c202 * c154;
            const double c214 = c203 * c154;
            const double c215 = 4.071427676 * c154;
            const double c216 = c204 * c154;
            const double c217 = 19.705856606 * c154;
            const double c218 = -5.672074156 * c154;
            const double c219 = c8 * c122 + c122 * c8 + c9 * (  - c121 * c178) ;
            const double c220 = c32 * c131 + c131 * c32 + c33 * (  - c130 * c205) ;
            const double c221 = c139 * c140 + c140 * c139 + c4 * (  - c2 * c181) ;
            const double c222 = c152 * c153 + c153 * c152 + c28 * (  - c26 * c208) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c49 * c84 + c24 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c84 * c49 + c1 * ( c56 * c165 * c56 + c50 * c168 + 0.004 * ( c62 * c68 + c15 * c171 + c68 * c62 + c12 * ( c56 * c172 * c56 + c63 * c168 + 0.004 * ( c62 * c67 + c14 * c171 + c67 * c62 + c12 * ( c56 * c173 * c56 + c64 * c168 + 0.004 * ( c62 * c66 + c13 * c171 + c66 * c62 + c12 * ( c56 * 22.18971396 * c56 + c65 * c168) ) ) ) ) )  + c71 * c83 + c23 * c174 + c83 * c71 + c17 * ( c56 * c175 * c56 + c72 * c168 + 0.004 * ( c62 * c76 + c19 * c171 + c76 * c62 + c12 * ( c56 * c176 * c56 + c73 * c168 + 0.004 * ( c62 * c75 + c18 * c171 + c75 * c62 + c12 * ( c56 * 4.071427676 * c56 + c74 * c168) ) ) )  + c71 * c82 + c22 * c174 + c82 * c71 + c17 * ( c56 * c177 * c56 + c77 * c168 + 0.004 * ( c62 * c79 + c20 * c171 + c79 * c62 + c12 * ( c56 * 19.705856606 * c56 + c78 * c168) )  + c71 * c81 + c21 * c174 + c81 * c71 + c17 * ( c56 * -5.672074156 * c56 + c80 * c168) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c49 * c129 + c1 * ( 0.004 * ( c62 * c125 + c15 * c179 + c68 * c123 + c12 * 0.004 * ( c62 * c124 + c14 * c179 + c67 * c123 + c12 * 0.004 * ( c13 * c179 + c66 * c123) ) )  + c71 * c128 + c17 * ( 0.004 * ( c62 * c126 + c19 * c179 + c76 * c123 + c12 * 0.004 * ( c18 * c179 + c75 * c123) )  + c71 * c127 + c17 * 0.004 * ( c20 * c179 + c79 * c123) ) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c49 * c151 + c1 * ( c56 * c180 + c50 * c182 + 0.004 * ( c62 * c144 + c12 * ( c56 * c183 + c63 * c182 + 0.004 * ( c62 * c143 + c12 * ( c56 * c184 + c64 * c182 + 0.004 * ( c62 * c142 + c12 * ( c56 * c185 + c65 * c182) ) ) ) ) )  + c71 * c150 + c17 * ( c56 * c186 + c72 * c182 + 0.004 * ( c62 * c146 + c12 * ( c56 * c187 + c73 * c182 + 0.004 * ( c62 * c145 + c12 * ( c56 * c188 + c74 * c182) ) ) )  + c71 * c149 + c17 * ( c56 * c189 + c77 * c182 + 0.004 * ( c62 * c147 + c12 * ( c56 * c190 + c78 * c182) )  + c71 * c148 + c17 * ( c56 * c191 + c80 * c182) ) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c85 * c120 + c48 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c120 * c85 + c25 * ( c92 * c192 * c92 + c86 * c195 + 0.004 * ( c98 * c104 + c39 * c198 + c104 * c98 + c36 * ( c92 * c199 * c92 + c99 * c195 + 0.004 * ( c98 * c103 + c38 * c198 + c103 * c98 + c36 * ( c92 * c200 * c92 + c100 * c195 + 0.004 * ( c98 * c102 + c37 * c198 + c102 * c98 + c36 * ( c92 * 22.18971396 * c92 + c101 * c195) ) ) ) ) )  + c107 * c119 + c47 * c201 + c119 * c107 + c41 * ( c92 * c202 * c92 + c108 * c195 + 0.004 * ( c98 * c112 + c43 * c198 + c112 * c98 + c36 * ( c92 * c203 * c92 + c109 * c195 + 0.004 * ( c98 * c111 + c42 * c198 + c111 * c98 + c36 * ( c92 * 4.071427676 * c92 + c110 * c195) ) ) )  + c107 * c118 + c46 * c201 + c118 * c107 + c41 * ( c92 * c204 * c92 + c113 * c195 + 0.004 * ( c98 * c115 + c44 * c198 + c115 * c98 + c36 * ( c92 * 19.705856606 * c92 + c114 * c195) )  + c107 * c117 + c45 * c201 + c117 * c107 + c41 * ( c92 * -5.672074156 * c92 + c116 * c195) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c85 * c138 + c25 * ( 0.004 * ( c98 * c134 + c39 * c206 + c104 * c132 + c36 * 0.004 * ( c98 * c133 + c38 * c206 + c103 * c132 + c36 * 0.004 * ( c37 * c206 + c102 * c132) ) )  + c107 * c137 + c41 * ( 0.004 * ( c98 * c135 + c43 * c206 + c112 * c132 + c36 * 0.004 * ( c42 * c206 + c111 * c132) )  + c107 * c136 + c41 * 0.004 * ( c44 * c206 + c115 * c132) ) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c85 * c164 + c25 * ( c92 * c207 + c86 * c209 + 0.004 * ( c98 * c157 + c36 * ( c92 * c210 + c99 * c209 + 0.004 * ( c98 * c156 + c36 * ( c92 * c211 + c100 * c209 + 0.004 * ( c98 * c155 + c36 * ( c92 * c212 + c101 * c209) ) ) ) ) )  + c107 * c163 + c41 * ( c92 * c213 + c108 * c209 + 0.004 * ( c98 * c159 + c36 * ( c92 * c214 + c109 * c209 + 0.004 * ( c98 * c158 + c36 * ( c92 * c215 + c110 * c209) ) ) )  + c107 * c162 + c41 * ( c92 * c216 + c113 * c209 + 0.004 * ( c98 * c160 + c36 * ( c92 * c217 + c114 * c209) )  + c107 * c161 + c41 * ( c92 * c218 + c116 * c209) ) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( 0.004 * ( c123 * c125 + c15 * c219 + c125 * c123 + c12 * 0.004 * ( c123 * c124 + c14 * c219 + c124 * c123 + c12 * 0.004 * c13 * c219) )  + c17 * ( 0.004 * ( c123 * c126 + c19 * c219 + c126 * c123 + c12 * 0.004 * c18 * c219)  + c17 * 0.004 * c20 * c219) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( 0.004 * ( c123 * c144 + c12 * 0.004 * ( c123 * c143 + c12 * 0.004 * c123 * c142) )  + c17 * ( 0.004 * ( c123 * c146 + c12 * 0.004 * c123 * c145)  + c17 * 0.004 * c123 * c147) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c25 * ( 0.004 * ( c132 * c134 + c39 * c220 + c134 * c132 + c36 * 0.004 * ( c132 * c133 + c38 * c220 + c133 * c132 + c36 * 0.004 * c37 * c220) )  + c41 * ( 0.004 * ( c132 * c135 + c43 * c220 + c135 * c132 + c36 * 0.004 * c42 * c220)  + c41 * 0.004 * c44 * c220) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c25 * ( 0.004 * ( c132 * c157 + c36 * 0.004 * ( c132 * c156 + c36 * 0.004 * c132 * c155) )  + c41 * ( 0.004 * ( c132 * c159 + c36 * 0.004 * c132 * c158)  + c41 * 0.004 * c132 * c160) )  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c141 * c180 + c50 * c221 + 0.004 * c12 * ( c141 * c183 + c63 * c221 + 0.004 * c12 * ( c141 * c184 + c64 * c221 + 0.004 * c12 * ( c141 * c185 + c65 * c221) ) )  + c17 * ( c141 * c186 + c72 * c221 + 0.004 * c12 * ( c141 * c187 + c73 * c221 + 0.004 * c12 * ( c141 * c188 + c74 * c221) )  + c17 * ( c141 * c189 + c77 * c221 + 0.004 * c12 * ( c141 * c190 + c78 * c221)  + c17 * ( c141 * c191 + c80 * c221) ) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c25 * ( c154 * c207 + c86 * c222 + 0.004 * c36 * ( c154 * c210 + c99 * c222 + 0.004 * c36 * ( c154 * c211 + c100 * c222 + 0.004 * c36 * ( c154 * c212 + c101 * c222) ) )  + c41 * ( c154 * c213 + c108 * c222 + 0.004 * c36 * ( c154 * c214 + c109 * c222 + 0.004 * c36 * ( c154 * c215 + c110 * c222) )  + c41 * ( c154 * c216 + c113 * c222 + 0.004 * c36 * ( c154 * c217 + c114 * c222)  + c41 * ( c154 * c218 + c116 * c222) ) ) )  : 0.);


            return result;
        }
    }
}

