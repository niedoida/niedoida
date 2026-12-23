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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = -5. / 3.;
            const double c4 = std::pow(rhoa, c3);
            const double c5 = taua * c4;
            const double c6 = 4.5577998723455969 - c5;
            const double c7 = c5 + 4.5577998723455969;
            const double c8 = std::pow(c7, -1);
            const double c9 = c6 * c8;
            const double c10 = -8. / 3.;
            const double c11 = std::pow(rhoa, c10);
            const double c12 = gammaaa * c11;
            const double c13 = 0.004 * c12 + 1;
            const double c14 = std::pow(c13, -1);
            const double c15 = c12 * c14;
            const double c16 = horner(c9, -8.07344065, 2.429988978, 11.09485698);
            const double c17 = horner(c9, 9.419643818, 11.83939406, 5.086951311, 4.302369948) + 0.004 * c15 * c16;
            const double c18 = horner(c9, 0.972245178, -6.697641991, -4.322814495, -6.786641376, -5.687461462) + 0.004 * c15 * c17;
            const double c19 = -1. / 3.;
            const double c20 = 0.4 * std::pow(rhoa, c19) + 1;
            const double c21 = std::pow(c20, -1);
            const double c22 = horner(c9, 0.599342114, 2.241702738, 2.035713838);
            const double c23 = horner(c9, -5.825759145, 2.537532196, 3.143390933, 2.939126332) + 0.004 * c15 * c22;
            const double c24 = horner(c9, 7.882032871, 11.93400684, 9.852928303);
            const double c25 = horner(c9, 0.584030245, -0.720941131, -2.836037078);
            const double c26 = horner(c9, -1.525344043, -2.325875691, 1.141940663, -1.563165026) + 0.004 * c15 * c24 + c21 * c25;
            const double c27 = horner(c9, 1.247333909, 3.700485291, 0.867791614, -0.591190518, -0.295305435) + 0.004 * c15 * c23 + c21 * c26;
            const double c28 = horner(c9, 0.670864162, -0.822003903, -1.022407046, 1.689460986, -0.00562032, -0.110293849) + 0.004 * c15 * c18 + c21 * c27;
            const double c29 = std::pow(rhob, c1);
            const double c30 = std::pow(rhob, c3);
            const double c31 = taub * c30;
            const double c32 = 4.5577998723455969 - c31;
            const double c33 = c31 + 4.5577998723455969;
            const double c34 = std::pow(c33, -1);
            const double c35 = c32 * c34;
            const double c36 = std::pow(rhob, c10);
            const double c37 = gammabb * c36;
            const double c38 = 0.004 * c37 + 1;
            const double c39 = std::pow(c38, -1);
            const double c40 = c37 * c39;
            const double c41 = horner(c35, -8.07344065, 2.429988978, 11.09485698);
            const double c42 = horner(c35, 9.419643818, 11.83939406, 5.086951311, 4.302369948) + 0.004 * c40 * c41;
            const double c43 = horner(c35, 0.972245178, -6.697641991, -4.322814495, -6.786641376, -5.687461462) + 0.004 * c40 * c42;
            const double c44 = 0.4 * std::pow(rhob, c19) + 1;
            const double c45 = std::pow(c44, -1);
            const double c46 = horner(c35, 0.599342114, 2.241702738, 2.035713838);
            const double c47 = horner(c35, -5.825759145, 2.537532196, 3.143390933, 2.939126332) + 0.004 * c40 * c46;
            const double c48 = horner(c35, 7.882032871, 11.93400684, 9.852928303);
            const double c49 = horner(c35, 0.584030245, -0.720941131, -2.836037078);
            const double c50 = horner(c35, -1.525344043, -2.325875691, 1.141940663, -1.563165026) + 0.004 * c40 * c48 + c45 * c49;
            const double c51 = horner(c35, 1.247333909, 3.700485291, 0.867791614, -0.591190518, -0.295305435) + 0.004 * c40 * c47 + c45 * c50;
            const double c52 = horner(c35, 0.670864162, -0.822003903, -1.022407046, 1.689460986, -0.00562032, -0.110293849) + 0.004 * c40 * c43 + c45 * c51;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c28 : 0.) + (rhob >= eps ? -0.9305257363491 * c29 * c52 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c53 = c1 - 1;
            const double c54 = c1 * std::pow(rhoa, c53);
            const double c55 = horner(c9, -0.822003903, -2.044814092, 5.068382958, -0.02248128, -0.551469245);
            const double c56 = c3 - 1;
            const double c57 = c3 * std::pow(rhoa, c56);
            const double c58 = taua * c57;
            const double c59 =  - c58;
            const double c60 = std::pow(c7, -2);
            const double c61 =  - c60 * c58;
            const double c62 = c8 * c59 + c6 * c61;
            const double c63 = c10 - 1;
            const double c64 = c10 * std::pow(rhoa, c63);
            const double c65 = gammaaa * c64;
            const double c66 = std::pow(c13, -2);
            const double c67 = 0.004 * c65;
            const double c68 =  - c66 * c67;
            const double c69 = c14 * c65 + c12 * c68;
            const double c70 = horner(c9, -6.697641991, -8.64562899, -0.20359924128e2, -0.22749845848e2);
            const double c71 = horner(c9, 0.1183939406e2, 10.173902622, 0.12907109844e2);
            const double c72 = horner(c9, 2.429988978, 0.2218971396e2);
            const double c73 = c72 * c62;
            const double c74 = c71 * c62 + 0.004 * ( c16 * c69 + c15 * c73) ;
            const double c75 = c70 * c62 + 0.004 * ( c17 * c69 + c15 * c74) ;
            const double c76 = std::pow(c20, -2);
            const double c77 = c19 - 1;
            const double c78 = 0.4 * c19 * std::pow(rhoa, c77);
            const double c79 =  - c76 * c78;
            const double c80 = horner(c9, 3.700485291, 1.735583228, -1.773571554, -1.18122174);
            const double c81 = horner(c9, 2.537532196, 6.286781866, 8.817378996);
            const double c82 = horner(c9, 2.241702738, 4.071427676);
            const double c83 = c82 * c62;
            const double c84 = c81 * c62 + 0.004 * ( c22 * c69 + c15 * c83) ;
            const double c85 = horner(c9, -2.325875691, 2.283881326, -4.689495078);
            const double c86 = horner(c9, 0.1193400684e2, 0.19705856606e2);
            const double c87 = c86 * c62;
            const double c88 = horner(c9, -0.720941131, -5.672074156);
            const double c89 = c88 * c62;
            const double c90 = c85 * c62 + 0.004 * ( c24 * c69 + c15 * c87)  + c25 * c79 + c21 * c89;
            const double c91 = c80 * c62 + 0.004 * ( c23 * c69 + c15 * c84)  + c26 * c79 + c21 * c90;
            const double c92 = c55 * c62 + 0.004 * ( c18 * c69 + c15 * c75)  + c27 * c79 + c21 * c91;
            const double c93 = c1 * std::pow(rhob, c53);
            const double c94 = horner(c35, -0.822003903, -2.044814092, 5.068382958, -0.02248128, -0.551469245);
            const double c95 = c3 * std::pow(rhob, c56);
            const double c96 = taub * c95;
            const double c97 =  - c96;
            const double c98 = std::pow(c33, -2);
            const double c99 =  - c98 * c96;
            const double c100 = c34 * c97 + c32 * c99;
            const double c101 = c10 * std::pow(rhob, c63);
            const double c102 = gammabb * c101;
            const double c103 = std::pow(c38, -2);
            const double c104 = 0.004 * c102;
            const double c105 =  - c103 * c104;
            const double c106 = c39 * c102 + c37 * c105;
            const double c107 = horner(c35, -6.697641991, -8.64562899, -0.20359924128e2, -0.22749845848e2);
            const double c108 = horner(c35, 0.1183939406e2, 10.173902622, 0.12907109844e2);
            const double c109 = horner(c35, 2.429988978, 0.2218971396e2);
            const double c110 = c109 * c100;
            const double c111 = c108 * c100 + 0.004 * ( c41 * c106 + c40 * c110) ;
            const double c112 = c107 * c100 + 0.004 * ( c42 * c106 + c40 * c111) ;
            const double c113 = std::pow(c44, -2);
            const double c114 = 0.4 * c19 * std::pow(rhob, c77);
            const double c115 =  - c113 * c114;
            const double c116 = horner(c35, 3.700485291, 1.735583228, -1.773571554, -1.18122174);
            const double c117 = horner(c35, 2.537532196, 6.286781866, 8.817378996);
            const double c118 = horner(c35, 2.241702738, 4.071427676);
            const double c119 = c118 * c100;
            const double c120 = c117 * c100 + 0.004 * ( c46 * c106 + c40 * c119) ;
            const double c121 = horner(c35, -2.325875691, 2.283881326, -4.689495078);
            const double c122 = horner(c35, 0.1193400684e2, 0.19705856606e2);
            const double c123 = c122 * c100;
            const double c124 = horner(c35, -0.720941131, -5.672074156);
            const double c125 = c124 * c100;
            const double c126 = c121 * c100 + 0.004 * ( c48 * c106 + c40 * c123)  + c49 * c115 + c45 * c125;
            const double c127 = c116 * c100 + 0.004 * ( c47 * c106 + c40 * c120)  + c50 * c115 + c45 * c126;
            const double c128 = c94 * c100 + 0.004 * ( c43 * c106 + c40 * c112)  + c51 * c115 + c45 * c127;
            const double c129 = 0.004 * c11;
            const double c130 =  - c66 * c129;
            const double c131 = c14 * c11 + c12 * c130;
            const double c132 = 0.004 * c16 * c131;
            const double c133 = 0.004 * ( c17 * c131 + c15 * c132) ;
            const double c134 = 0.004 * c22 * c131;
            const double c135 = 0.004 * c24 * c131;
            const double c136 = 0.004 * ( c23 * c131 + c15 * c134)  + c21 * c135;
            const double c137 = 0.004 * ( c18 * c131 + c15 * c133)  + c21 * c136;
            const double c138 = 0.004 * c36;
            const double c139 =  - c103 * c138;
            const double c140 = c39 * c36 + c37 * c139;
            const double c141 = 0.004 * c41 * c140;
            const double c142 = 0.004 * ( c42 * c140 + c40 * c141) ;
            const double c143 = 0.004 * c46 * c140;
            const double c144 = 0.004 * c48 * c140;
            const double c145 = 0.004 * ( c47 * c140 + c40 * c143)  + c45 * c144;
            const double c146 = 0.004 * ( c43 * c140 + c40 * c142)  + c45 * c145;
            const double c147 =  - c4;
            const double c148 =  - c60 * c4;
            const double c149 = c8 * c147 + c6 * c148;
            const double c150 = c72 * c149;
            const double c151 = c71 * c149 + 0.004 * c15 * c150;
            const double c152 = c70 * c149 + 0.004 * c15 * c151;
            const double c153 = c82 * c149;
            const double c154 = c81 * c149 + 0.004 * c15 * c153;
            const double c155 = c86 * c149;
            const double c156 = c88 * c149;
            const double c157 = c85 * c149 + 0.004 * c15 * c155 + c21 * c156;
            const double c158 = c80 * c149 + 0.004 * c15 * c154 + c21 * c157;
            const double c159 = c55 * c149 + 0.004 * c15 * c152 + c21 * c158;
            const double c160 =  - c30;
            const double c161 =  - c98 * c30;
            const double c162 = c34 * c160 + c32 * c161;
            const double c163 = c109 * c162;
            const double c164 = c108 * c162 + 0.004 * c40 * c163;
            const double c165 = c107 * c162 + 0.004 * c40 * c164;
            const double c166 = c118 * c162;
            const double c167 = c117 * c162 + 0.004 * c40 * c166;
            const double c168 = c122 * c162;
            const double c169 = c124 * c162;
            const double c170 = c121 * c162 + 0.004 * c40 * c168 + c45 * c169;
            const double c171 = c116 * c162 + 0.004 * c40 * c167 + c45 * c170;
            const double c172 = c94 * c162 + 0.004 * c40 * c165 + c45 * c171;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c28 * c54 + c2 * c92)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c52 * c93 + c29 * c128)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c137 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c29 * c146 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c159 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c29 * c172 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c173 = c53 - 1;
            const double c174 = horner(c9, -2.044814092, 10.136765916, -0.06744384, -2.20587698);
            const double c175 = c56 - 1;
            const double c176 = taua * c3 * c56 * std::pow(rhoa, c175);
            const double c177 = std::pow(c7, -3);
            const double c178 = c59 * c61 + c8 * (  - c176)  + c61 * c59 + c6 * (  - ( c58 * -2 * c177 * c58 + c60 * c176) ) ;
            const double c179 = c63 - 1;
            const double c180 = gammaaa * c10 * c63 * std::pow(rhoa, c179);
            const double c181 = std::pow(c13, -3);
            const double c182 = c65 * c68 + c14 * c180 + c68 * c65 + c12 * (  - ( c67 * -2 * c181 * c67 + c66 * 0.004 * c180) ) ;
            const double c183 = horner(c9, -8.64562899, -0.40719848256e2, -0.68249537544e2);
            const double c184 = horner(c9, 10.173902622, 0.25814219688e2);
            const double c185 = c77 - 1;
            const double c186 =  - ( c78 * -2 * std::pow(c20, -3) * c78 + c76 * 0.4 * c19 * c77 * std::pow(rhoa, c185)) ;
            const double c187 = horner(c9, 1.735583228, -3.547143108, -3.54366522);
            const double c188 = horner(c9, 6.286781866, 0.17634757992e2);
            const double c189 = horner(c9, 2.283881326, -9.378990156);
            const double c190 = -2 * c181 * c129;
            const double c191 = c65 * c130 + c14 * c64 + c68 * c11 + c12 * (  - ( c67 * c190 + c66 * 0.004 * c64) ) ;
            const double c192 = c174 * c149;
            const double c193 = -2 * c177 * c4;
            const double c194 = c59 * c148 + c8 * (  - c57)  + c61 * c147 + c6 * (  - ( c58 * c193 + c60 * c57) ) ;
            const double c195 = c183 * c149;
            const double c196 = c184 * c149;
            const double c197 = 0.2218971396e2 * c149;
            const double c198 = c187 * c149;
            const double c199 = c188 * c149;
            const double c200 = 4.071427676 * c149;
            const double c201 = c189 * c149;
            const double c202 = 0.19705856606e2 * c149;
            const double c203 = -5.672074156 * c149;
            const double c204 = horner(c35, -2.044814092, 10.136765916, -0.06744384, -2.20587698);
            const double c205 = taub * c3 * c56 * std::pow(rhob, c175);
            const double c206 = std::pow(c33, -3);
            const double c207 = c97 * c99 + c34 * (  - c205)  + c99 * c97 + c32 * (  - ( c96 * -2 * c206 * c96 + c98 * c205) ) ;
            const double c208 = gammabb * c10 * c63 * std::pow(rhob, c179);
            const double c209 = std::pow(c38, -3);
            const double c210 = c102 * c105 + c39 * c208 + c105 * c102 + c37 * (  - ( c104 * -2 * c209 * c104 + c103 * 0.004 * c208) ) ;
            const double c211 = horner(c35, -8.64562899, -0.40719848256e2, -0.68249537544e2);
            const double c212 = horner(c35, 10.173902622, 0.25814219688e2);
            const double c213 =  - ( c114 * -2 * std::pow(c44, -3) * c114 + c113 * 0.4 * c19 * c77 * std::pow(rhob, c185)) ;
            const double c214 = horner(c35, 1.735583228, -3.547143108, -3.54366522);
            const double c215 = horner(c35, 6.286781866, 0.17634757992e2);
            const double c216 = horner(c35, 2.283881326, -9.378990156);
            const double c217 = -2 * c209 * c138;
            const double c218 = c102 * c139 + c39 * c101 + c105 * c36 + c37 * (  - ( c104 * c217 + c103 * 0.004 * c101) ) ;
            const double c219 = c204 * c162;
            const double c220 = -2 * c206 * c30;
            const double c221 = c97 * c161 + c34 * (  - c95)  + c99 * c160 + c32 * (  - ( c96 * c220 + c98 * c95) ) ;
            const double c222 = c211 * c162;
            const double c223 = c212 * c162;
            const double c224 = 0.2218971396e2 * c162;
            const double c225 = c214 * c162;
            const double c226 = c215 * c162;
            const double c227 = 4.071427676 * c162;
            const double c228 = c216 * c162;
            const double c229 = 0.19705856606e2 * c162;
            const double c230 = -5.672074156 * c162;
            const double c231 = c11 * c130 + c130 * c11 + c12 * (  - c129 * c190) ;
            const double c232 = c36 * c139 + c139 * c36 + c37 * (  - c138 * c217) ;
            const double c233 = c147 * c148 + c148 * c147 + c6 * (  - c4 * c193) ;
            const double c234 = c160 * c161 + c161 * c160 + c32 * (  - c30 * c220) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c54 * c92 + c28 * c1 * c53 * std::pow(rhoa, c173) + c92 * c54 + c2 * ( c62 * c174 * c62 + c55 * c178 + 0.004 * ( c69 * c75 + c18 * c182 + c75 * c69 + c15 * ( c62 * c183 * c62 + c70 * c178 + 0.004 * ( c69 * c74 + c17 * c182 + c74 * c69 + c15 * ( c62 * c184 * c62 + c71 * c178 + 0.004 * ( c69 * c73 + c16 * c182 + c73 * c69 + c15 * ( c62 * 0.2218971396e2 * c62 + c72 * c178) ) ) ) ) )  + c79 * c91 + c27 * c186 + c91 * c79 + c21 * ( c62 * c187 * c62 + c80 * c178 + 0.004 * ( c69 * c84 + c23 * c182 + c84 * c69 + c15 * ( c62 * c188 * c62 + c81 * c178 + 0.004 * ( c69 * c83 + c22 * c182 + c83 * c69 + c15 * ( c62 * 4.071427676 * c62 + c82 * c178) ) ) )  + c79 * c90 + c26 * c186 + c90 * c79 + c21 * ( c62 * c189 * c62 + c85 * c178 + 0.004 * ( c69 * c87 + c24 * c182 + c87 * c69 + c15 * ( c62 * 0.19705856606e2 * c62 + c86 * c178) )  + c79 * c89 + c25 * c186 + c89 * c79 + c21 * ( c62 * -5.672074156 * c62 + c88 * c178) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c54 * c137 + c2 * ( 0.004 * ( c69 * c133 + c18 * c191 + c75 * c131 + c15 * 0.004 * ( c69 * c132 + c17 * c191 + c74 * c131 + c15 * 0.004 * ( c16 * c191 + c73 * c131) ) )  + c79 * c136 + c21 * ( 0.004 * ( c69 * c134 + c23 * c191 + c84 * c131 + c15 * 0.004 * ( c22 * c191 + c83 * c131) )  + c79 * c135 + c21 * 0.004 * ( c24 * c191 + c87 * c131) ) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c54 * c159 + c2 * ( c62 * c192 + c55 * c194 + 0.004 * ( c69 * c152 + c15 * ( c62 * c195 + c70 * c194 + 0.004 * ( c69 * c151 + c15 * ( c62 * c196 + c71 * c194 + 0.004 * ( c69 * c150 + c15 * ( c62 * c197 + c72 * c194) ) ) ) ) )  + c79 * c158 + c21 * ( c62 * c198 + c80 * c194 + 0.004 * ( c69 * c154 + c15 * ( c62 * c199 + c81 * c194 + 0.004 * ( c69 * c153 + c15 * ( c62 * c200 + c82 * c194) ) ) )  + c79 * c157 + c21 * ( c62 * c201 + c85 * c194 + 0.004 * ( c69 * c155 + c15 * ( c62 * c202 + c86 * c194) )  + c79 * c156 + c21 * ( c62 * c203 + c88 * c194) ) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c93 * c128 + c52 * c1 * c53 * std::pow(rhob, c173) + c128 * c93 + c29 * ( c100 * c204 * c100 + c94 * c207 + 0.004 * ( c106 * c112 + c43 * c210 + c112 * c106 + c40 * ( c100 * c211 * c100 + c107 * c207 + 0.004 * ( c106 * c111 + c42 * c210 + c111 * c106 + c40 * ( c100 * c212 * c100 + c108 * c207 + 0.004 * ( c106 * c110 + c41 * c210 + c110 * c106 + c40 * ( c100 * 0.2218971396e2 * c100 + c109 * c207) ) ) ) ) )  + c115 * c127 + c51 * c213 + c127 * c115 + c45 * ( c100 * c214 * c100 + c116 * c207 + 0.004 * ( c106 * c120 + c47 * c210 + c120 * c106 + c40 * ( c100 * c215 * c100 + c117 * c207 + 0.004 * ( c106 * c119 + c46 * c210 + c119 * c106 + c40 * ( c100 * 4.071427676 * c100 + c118 * c207) ) ) )  + c115 * c126 + c50 * c213 + c126 * c115 + c45 * ( c100 * c216 * c100 + c121 * c207 + 0.004 * ( c106 * c123 + c48 * c210 + c123 * c106 + c40 * ( c100 * 0.19705856606e2 * c100 + c122 * c207) )  + c115 * c125 + c49 * c213 + c125 * c115 + c45 * ( c100 * -5.672074156 * c100 + c124 * c207) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c93 * c146 + c29 * ( 0.004 * ( c106 * c142 + c43 * c218 + c112 * c140 + c40 * 0.004 * ( c106 * c141 + c42 * c218 + c111 * c140 + c40 * 0.004 * ( c41 * c218 + c110 * c140) ) )  + c115 * c145 + c45 * ( 0.004 * ( c106 * c143 + c47 * c218 + c120 * c140 + c40 * 0.004 * ( c46 * c218 + c119 * c140) )  + c115 * c144 + c45 * 0.004 * ( c48 * c218 + c123 * c140) ) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c93 * c172 + c29 * ( c100 * c219 + c94 * c221 + 0.004 * ( c106 * c165 + c40 * ( c100 * c222 + c107 * c221 + 0.004 * ( c106 * c164 + c40 * ( c100 * c223 + c108 * c221 + 0.004 * ( c106 * c163 + c40 * ( c100 * c224 + c109 * c221) ) ) ) ) )  + c115 * c171 + c45 * ( c100 * c225 + c116 * c221 + 0.004 * ( c106 * c167 + c40 * ( c100 * c226 + c117 * c221 + 0.004 * ( c106 * c166 + c40 * ( c100 * c227 + c118 * c221) ) ) )  + c115 * c170 + c45 * ( c100 * c228 + c121 * c221 + 0.004 * ( c106 * c168 + c40 * ( c100 * c229 + c122 * c221) )  + c115 * c169 + c45 * ( c100 * c230 + c124 * c221) ) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( 0.004 * ( c131 * c133 + c18 * c231 + c133 * c131 + c15 * 0.004 * ( c131 * c132 + c17 * c231 + c132 * c131 + c15 * 0.004 * c16 * c231) )  + c21 * ( 0.004 * ( c131 * c134 + c23 * c231 + c134 * c131 + c15 * 0.004 * c22 * c231)  + c21 * 0.004 * c24 * c231) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * ( 0.004 * ( c131 * c152 + c15 * 0.004 * ( c131 * c151 + c15 * 0.004 * c131 * c150) )  + c21 * ( 0.004 * ( c131 * c154 + c15 * 0.004 * c131 * c153)  + c21 * 0.004 * c131 * c155) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c29 * ( 0.004 * ( c140 * c142 + c43 * c232 + c142 * c140 + c40 * 0.004 * ( c140 * c141 + c42 * c232 + c141 * c140 + c40 * 0.004 * c41 * c232) )  + c45 * ( 0.004 * ( c140 * c143 + c47 * c232 + c143 * c140 + c40 * 0.004 * c46 * c232)  + c45 * 0.004 * c48 * c232) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c29 * ( 0.004 * ( c140 * c165 + c40 * 0.004 * ( c140 * c164 + c40 * 0.004 * c140 * c163) )  + c45 * ( 0.004 * ( c140 * c167 + c40 * 0.004 * c140 * c166)  + c45 * 0.004 * c140 * c168) )  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c149 * c192 + c55 * c233 + 0.004 * c15 * ( c149 * c195 + c70 * c233 + 0.004 * c15 * ( c149 * c196 + c71 * c233 + 0.004 * c15 * ( c149 * c197 + c72 * c233) ) )  + c21 * ( c149 * c198 + c80 * c233 + 0.004 * c15 * ( c149 * c199 + c81 * c233 + 0.004 * c15 * ( c149 * c200 + c82 * c233) )  + c21 * ( c149 * c201 + c85 * c233 + 0.004 * c15 * ( c149 * c202 + c86 * c233)  + c21 * ( c149 * c203 + c88 * c233) ) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c29 * ( c162 * c219 + c94 * c234 + 0.004 * c40 * ( c162 * c222 + c107 * c234 + 0.004 * c40 * ( c162 * c223 + c108 * c234 + 0.004 * c40 * ( c162 * c224 + c109 * c234) ) )  + c45 * ( c162 * c225 + c116 * c234 + 0.004 * c40 * ( c162 * c226 + c117 * c234 + 0.004 * c40 * ( c162 * c227 + c118 * c234) )  + c45 * ( c162 * c228 + c121 * c234 + 0.004 * c40 * ( c162 * c229 + c122 * c234)  + c45 * ( c162 * c230 + c124 * c234) ) ) )  : 0.);


            return result;
        }
    }
}

