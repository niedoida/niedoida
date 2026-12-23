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
        XCFunctionalData bmk_x_functional(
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
            const double c6 = 0.004 * c5 + 1;
            const double c7 = std::pow(c6, -1);
            const double c8 = 0.004 * c5 * c7;
            const double c9 = horner(c8, -0.192212, 4.73936, -0.266188e2, 22.4891);
            const double c10 = -5. / 3.;
            const double c11 = std::pow(rhoa, c10);
            const double c12 = taua * c11;
            const double c13 = 4.5577998723455969 - c12;
            const double c14 = c12 + 4.5577998723455969;
            const double c15 = std::pow(c14, -1);
            const double c16 = c13 * c15;
            const double c17 = horner(c16, 0, 1, 0, -2, 0, 1);
            const double c18 = horner(c8, 0.474302, 2.77701, -0.11423e2, 11.7167) + c9 * c17;
            const double c19 = std::pow(rhob, c1);
            const double c20 = std::pow(rhob, c3);
            const double c21 = gammabb * c20;
            const double c22 = 0.004 * c21 + 1;
            const double c23 = std::pow(c22, -1);
            const double c24 = 0.004 * c21 * c23;
            const double c25 = horner(c24, -0.192212, 4.73936, -0.266188e2, 22.4891);
            const double c26 = std::pow(rhob, c10);
            const double c27 = taub * c26;
            const double c28 = 4.5577998723455969 - c27;
            const double c29 = c27 + 4.5577998723455969;
            const double c30 = std::pow(c29, -1);
            const double c31 = c28 * c30;
            const double c32 = horner(c31, 0, 1, 0, -2, 0, 1);
            const double c33 = horner(c24, 0.474302, 2.77701, -0.11423e2, 11.7167) + c25 * c32;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c18 : 0.) + (rhob >= eps ? -0.9305257363491 * c19 * c33 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c34 = c1 - 1;
            const double c35 = c1 * std::pow(rhoa, c34);
            const double c36 = horner(c8, 2.77701, -0.22846e2, 0.351501e2);
            const double c37 = c3 - 1;
            const double c38 = c3 * std::pow(rhoa, c37);
            const double c39 = gammaaa * c38;
            const double c40 = std::pow(c6, -2);
            const double c41 = 0.004 * c39;
            const double c42 =  - c40 * c41;
            const double c43 = 0.004 * ( c7 * c39 + c5 * c42) ;
            const double c44 = horner(c8, 4.73936, -0.532376e2, 0.674673e2);
            const double c45 = c44 * c43;
            const double c46 = horner(c16, 1, 0, -6, 0, 5);
            const double c47 = c10 - 1;
            const double c48 = c10 * std::pow(rhoa, c47);
            const double c49 = taua * c48;
            const double c50 =  - c49;
            const double c51 = std::pow(c14, -2);
            const double c52 =  - c51 * c49;
            const double c53 = c15 * c50 + c13 * c52;
            const double c54 = c46 * c53;
            const double c55 = c36 * c43 + c17 * c45 + c9 * c54;
            const double c56 = c1 * std::pow(rhob, c34);
            const double c57 = horner(c24, 2.77701, -0.22846e2, 0.351501e2);
            const double c58 = c3 * std::pow(rhob, c37);
            const double c59 = gammabb * c58;
            const double c60 = std::pow(c22, -2);
            const double c61 = 0.004 * c59;
            const double c62 =  - c60 * c61;
            const double c63 = 0.004 * ( c23 * c59 + c21 * c62) ;
            const double c64 = horner(c24, 4.73936, -0.532376e2, 0.674673e2);
            const double c65 = c64 * c63;
            const double c66 = horner(c31, 1, 0, -6, 0, 5);
            const double c67 = c10 * std::pow(rhob, c47);
            const double c68 = taub * c67;
            const double c69 =  - c68;
            const double c70 = std::pow(c29, -2);
            const double c71 =  - c70 * c68;
            const double c72 = c30 * c69 + c28 * c71;
            const double c73 = c66 * c72;
            const double c74 = c57 * c63 + c32 * c65 + c25 * c73;
            const double c75 = 0.004 * c4;
            const double c76 =  - c40 * c75;
            const double c77 = 0.004 * ( c7 * c4 + c5 * c76) ;
            const double c78 = c44 * c77;
            const double c79 = c36 * c77 + c17 * c78;
            const double c80 = 0.004 * c20;
            const double c81 =  - c60 * c80;
            const double c82 = 0.004 * ( c23 * c20 + c21 * c81) ;
            const double c83 = c64 * c82;
            const double c84 = c57 * c82 + c32 * c83;
            const double c85 =  - c11;
            const double c86 =  - c51 * c11;
            const double c87 = c15 * c85 + c13 * c86;
            const double c88 = c46 * c87;
            const double c89 = c9 * c88;
            const double c90 =  - c26;
            const double c91 =  - c70 * c26;
            const double c92 = c30 * c90 + c28 * c91;
            const double c93 = c66 * c92;
            const double c94 = c25 * c93;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c18 * c35 + c2 * c55)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c33 * c56 + c19 * c74)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c79 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c19 * c84 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c89 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c19 * c94 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c95 = c34 - 1;
            const double c96 = horner(c8, -0.22846e2, 0.703002e2);
            const double c97 = c37 - 1;
            const double c98 = gammaaa * c3 * c37 * std::pow(rhoa, c97);
            const double c99 = std::pow(c6, -3);
            const double c100 = 0.004 * ( c39 * c42 + c7 * c98 + c42 * c39 + c5 * (  - ( c41 * -2 * c99 * c41 + c40 * 0.004 * c98) ) ) ;
            const double c101 = horner(c8, -0.532376e2, 0.1349346e3);
            const double c102 = horner(c16, 0, -12, 0, 20);
            const double c103 = c47 - 1;
            const double c104 = taua * c10 * c47 * std::pow(rhoa, c103);
            const double c105 = std::pow(c14, -3);
            const double c106 = c96 * c77;
            const double c107 = -2 * c99 * c75;
            const double c108 = 0.004 * ( c39 * c76 + c7 * c38 + c42 * c4 + c5 * (  - ( c41 * c107 + c40 * 0.004 * c38) ) ) ;
            const double c109 = c101 * c77;
            const double c110 = c102 * c87;
            const double c111 = -2 * c105 * c11;
            const double c112 = horner(c24, -0.22846e2, 0.703002e2);
            const double c113 = gammabb * c3 * c37 * std::pow(rhob, c97);
            const double c114 = std::pow(c22, -3);
            const double c115 = 0.004 * ( c59 * c62 + c23 * c113 + c62 * c59 + c21 * (  - ( c61 * -2 * c114 * c61 + c60 * 0.004 * c113) ) ) ;
            const double c116 = horner(c24, -0.532376e2, 0.1349346e3);
            const double c117 = horner(c31, 0, -12, 0, 20);
            const double c118 = taub * c10 * c47 * std::pow(rhob, c103);
            const double c119 = std::pow(c29, -3);
            const double c120 = c112 * c82;
            const double c121 = -2 * c114 * c80;
            const double c122 = 0.004 * ( c59 * c81 + c23 * c58 + c62 * c20 + c21 * (  - ( c61 * c121 + c60 * 0.004 * c58) ) ) ;
            const double c123 = c116 * c82;
            const double c124 = c117 * c92;
            const double c125 = -2 * c119 * c26;
            const double c126 = 0.004 * ( c4 * c76 + c76 * c4 + c5 * (  - c75 * c107) ) ;
            const double c127 = 0.004 * ( c20 * c81 + c81 * c20 + c21 * (  - c80 * c121) ) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c35 * c55 + c18 * c1 * c34 * std::pow(rhoa, c95) + c55 * c35 + c2 * ( c43 * c96 * c43 + c36 * c100 + c45 * c54 + c17 * ( c43 * c101 * c43 + c44 * c100)  + c54 * c45 + c9 * ( c53 * c102 * c53 + c46 * ( c50 * c52 + c15 * (  - c104)  + c52 * c50 + c13 * (  - ( c49 * -2 * c105 * c49 + c51 * c104) ) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c35 * c79 + c2 * ( c43 * c106 + c36 * c108 + c17 * ( c43 * c109 + c44 * c108)  + c54 * c78) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c35 * c89 + c2 * ( c45 * c88 + c9 * ( c53 * c110 + c46 * ( c50 * c86 + c15 * (  - c48)  + c52 * c85 + c13 * (  - ( c49 * c111 + c51 * c48) ) ) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c56 * c74 + c33 * c1 * c34 * std::pow(rhob, c95) + c74 * c56 + c19 * ( c63 * c112 * c63 + c57 * c115 + c65 * c73 + c32 * ( c63 * c116 * c63 + c64 * c115)  + c73 * c65 + c25 * ( c72 * c117 * c72 + c66 * ( c69 * c71 + c30 * (  - c118)  + c71 * c69 + c28 * (  - ( c68 * -2 * c119 * c68 + c70 * c118) ) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c56 * c84 + c19 * ( c63 * c120 + c57 * c122 + c32 * ( c63 * c123 + c64 * c122)  + c73 * c83) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c56 * c94 + c19 * ( c65 * c93 + c25 * ( c72 * c124 + c66 * ( c69 * c91 + c30 * (  - c67)  + c71 * c90 + c28 * (  - ( c68 * c125 + c70 * c67) ) ) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( c77 * c106 + c36 * c126 + c17 * ( c77 * c109 + c44 * c126) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * c78 * c88 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c19 * ( c82 * c120 + c57 * c127 + c32 * ( c82 * c123 + c64 * c127) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c19 * c83 * c93 : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * c9 * ( c87 * c110 + c46 * ( c85 * c86 + c86 * c85 + c13 * (  - c11 * c111) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c19 * c25 * ( c92 * c124 + c66 * ( c90 * c91 + c91 * c90 + c28 * (  - c26 * c125) ) )  : 0.);


            return result;
        }
    }
}

