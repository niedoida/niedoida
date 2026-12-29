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
        XCFunctionalData m08_hx_x_functional(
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
            const double c2 = std::pow(rhoa, -2.66666666666666666666);
            const double c3 = gammaaa * c2;
            const double c4 = 0.0036121046252799725783 * c3 + 0.804;
            const double c5 = std::pow(c4, -1);
            const double c6 = 0.002904132118725097953 * c3 * c5 + 1.;
            const double c7 = std::pow(rhoa, -1.66666666666666666666);
            const double c8 = taua * c7;
            const double c9 = 4.55779987234559713728 - c8;
            const double c10 = c8 + 4.55779987234559713728;
            const double c11 = std::pow(c10, -1);
            const double c12 = c9 * c11;
            const double c13 = horner(c12, 1.3340172, -9.4751087, -12.541893, 9.1369974, 34.717204, 58.831807, 71.369574, 23.312961, 4.8314679, -6.5044167, -14.058265, 12.88057);
            const double c14 =  - 0.0036802889260199851286 * c3;
            const double c15 = 1. - 0.552 * std::expm1(c14);
            const double c16 = horner(c12, -0.85631823, 9.2810354, 12.260749, -5.5189665, -35.534989, -82.049996, -68.586558, 36.085694, -9.3740983, -59.731688, 16.587868, 13.993203);
            const double c17 = c6 * c13 + c15 * c16;
            const double c18 = std::pow(rhob, 1.33333333333333333333);
            const double c19 = std::pow(rhob, -2.66666666666666666666);
            const double c20 = gammabb * c19;
            const double c21 = 0.0036121046252799725783 * c20 + 0.804;
            const double c22 = std::pow(c21, -1);
            const double c23 = 0.002904132118725097953 * c20 * c22 + 1.;
            const double c24 = std::pow(rhob, -1.66666666666666666666);
            const double c25 = taub * c24;
            const double c26 = 4.55779987234559713728 - c25;
            const double c27 = c25 + 4.55779987234559713728;
            const double c28 = std::pow(c27, -1);
            const double c29 = c26 * c28;
            const double c30 = horner(c29, 1.3340172, -9.4751087, -12.541893, 9.1369974, 34.717204, 58.831807, 71.369574, 23.312961, 4.8314679, -6.5044167, -14.058265, 12.88057);
            const double c31 =  - 0.0036802889260199851286 * c20;
            const double c32 = 1. - 0.552 * std::expm1(c31);
            const double c33 = horner(c29, -0.85631823, 9.2810354, 12.260749, -5.5189665, -35.534989, -82.049996, -68.586558, 36.085694, -9.3740983, -59.731688, 16.587868, 13.993203);
            const double c34 = c23 * c30 + c32 * c33;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c17 : 0.) + (rhob >= eps ? -0.930525736349100025 * c18 * c34 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c35 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c36 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c37 = gammaaa * c36;
            const double c38 = std::pow(c4, -2);
            const double c39 = 0.0036121046252799725783 * c37;
            const double c40 =  - c38 * c39;
            const double c41 = 0.002904132118725097953 * ( c5 * c37 + c3 * c40) ;
            const double c42 = horner(c12, -9.4751087, -25.083786, 27.4109922, 138.868816, 294.159035, 428.217444, 163.190727, 38.6517432, -58.5397503, -140.58265, 141.68627);
            const double c43 = -1.66666666666666666666 * c2;
            const double c44 = taua * c43;
            const double c45 =  - c44;
            const double c46 = std::pow(c10, -2);
            const double c47 =  - c46 * c44;
            const double c48 = c11 * c45 + c9 * c47;
            const double c49 = c42 * c48;
            const double c50 = std::exp(c14);
            const double c51 =  - 0.0036802889260199851286 * c37;
            const double c52 = c50 * c51;
            const double c53 =  - 0.552 * c52;
            const double c54 = horner(c12, 9.2810354, 24.521498, -16.5568995, -142.139956, -410.24998, -411.519348, 252.599858, -74.9927864, -537.585192, 165.87868, 153.925233);
            const double c55 = c54 * c48;
            const double c56 = c13 * c41 + c6 * c49 + c16 * c53 + c15 * c55;
            const double c57 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c58 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c59 = gammabb * c58;
            const double c60 = std::pow(c21, -2);
            const double c61 = 0.0036121046252799725783 * c59;
            const double c62 =  - c60 * c61;
            const double c63 = 0.002904132118725097953 * ( c22 * c59 + c20 * c62) ;
            const double c64 = horner(c29, -9.4751087, -25.083786, 27.4109922, 138.868816, 294.159035, 428.217444, 163.190727, 38.6517432, -58.5397503, -140.58265, 141.68627);
            const double c65 = -1.66666666666666666666 * c19;
            const double c66 = taub * c65;
            const double c67 =  - c66;
            const double c68 = std::pow(c27, -2);
            const double c69 =  - c68 * c66;
            const double c70 = c28 * c67 + c26 * c69;
            const double c71 = c64 * c70;
            const double c72 = std::exp(c31);
            const double c73 =  - 0.0036802889260199851286 * c59;
            const double c74 = c72 * c73;
            const double c75 =  - 0.552 * c74;
            const double c76 = horner(c29, 9.2810354, 24.521498, -16.5568995, -142.139956, -410.24998, -411.519348, 252.599858, -74.9927864, -537.585192, 165.87868, 153.925233);
            const double c77 = c76 * c70;
            const double c78 = c30 * c63 + c23 * c71 + c33 * c75 + c32 * c77;
            const double c79 = 0.0036121046252799725783 * c2;
            const double c80 =  - c38 * c79;
            const double c81 = 0.002904132118725097953 * ( c5 * c2 + c3 * c80) ;
            const double c82 =  - 0.0036802889260199851286 * c2;
            const double c83 = c50 * c82;
            const double c84 =  - 0.552 * c83;
            const double c85 = c13 * c81 + c16 * c84;
            const double c86 = 0.0036121046252799725783 * c19;
            const double c87 =  - c60 * c86;
            const double c88 = 0.002904132118725097953 * ( c22 * c19 + c20 * c87) ;
            const double c89 =  - 0.0036802889260199851286 * c19;
            const double c90 = c72 * c89;
            const double c91 =  - 0.552 * c90;
            const double c92 = c30 * c88 + c33 * c91;
            const double c93 =  - c7;
            const double c94 =  - c46 * c7;
            const double c95 = c11 * c93 + c9 * c94;
            const double c96 = c42 * c95;
            const double c97 = c54 * c95;
            const double c98 = c6 * c96 + c15 * c97;
            const double c99 =  - c24;
            const double c100 =  - c68 * c24;
            const double c101 = c28 * c99 + c26 * c100;
            const double c102 = c64 * c101;
            const double c103 = c76 * c101;
            const double c104 = c23 * c102 + c32 * c103;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c17 * c35 + c1 * c56)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c34 * c57 + c18 * c78)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c85 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c18 * c92 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c98 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c18 * c104 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c105 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c106 = std::pow(c4, -3);
            const double c107 = horner(c12, -25.083786, 54.8219844, 416.606448, 1176.63614, 2141.08722, 979.144362, 270.5622024, -468.3180024, -1265.24385, 1416.8627);
            const double c108 = taua * -1.66666666666666666666 * c36;
            const double c109 = std::pow(c10, -3);
            const double c110 = c45 * c47 + c11 * (  - c108)  + c47 * c45 + c9 * (  - ( c44 * -2. * c109 * c44 + c46 * c108) ) ;
            const double c111 = horner(c12, 24.521498, -33.113799, -426.419868, -1640.99992, -2057.59674, 1515.599148, -524.9495048, -4300.681536, 1492.90812, 1539.25233);
            const double c112 = -2. * c106 * c79;
            const double c113 = c107 * c95;
            const double c114 = -2. * c109 * c7;
            const double c115 = c45 * c94 + c11 * (  - c43)  + c47 * c93 + c9 * (  - ( c44 * c114 + c46 * c43) ) ;
            const double c116 = c111 * c95;
            const double c117 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c118 = std::pow(c21, -3);
            const double c119 = horner(c29, -25.083786, 54.8219844, 416.606448, 1176.63614, 2141.08722, 979.144362, 270.5622024, -468.3180024, -1265.24385, 1416.8627);
            const double c120 = taub * -1.66666666666666666666 * c58;
            const double c121 = std::pow(c27, -3);
            const double c122 = c67 * c69 + c28 * (  - c120)  + c69 * c67 + c26 * (  - ( c66 * -2. * c121 * c66 + c68 * c120) ) ;
            const double c123 = horner(c29, 24.521498, -33.113799, -426.419868, -1640.99992, -2057.59674, 1515.599148, -524.9495048, -4300.681536, 1492.90812, 1539.25233);
            const double c124 = -2. * c118 * c86;
            const double c125 = c119 * c101;
            const double c126 = -2. * c121 * c24;
            const double c127 = c67 * c100 + c28 * (  - c65)  + c69 * c99 + c26 * (  - ( c66 * c126 + c68 * c65) ) ;
            const double c128 = c123 * c101;
            const double c129 = c93 * c94 + c94 * c93 + c9 * (  - c7 * c114) ;
            const double c130 = c99 * c100 + c100 * c99 + c26 * (  - c24 * c126) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c35 * c56 + c17 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c56 * c35 + c1 * ( c41 * c49 + c13 * 0.002904132118725097953 * ( c37 * c40 + c5 * c105 + c40 * c37 + c3 * (  - ( c39 * -2. * c106 * c39 + c38 * 0.0036121046252799725783 * c105) ) )  + c49 * c41 + c6 * ( c48 * c107 * c48 + c42 * c110)  + c53 * c55 + c16 * (  - 0.552 * ( c51 * c52 + c50 * (  - 0.0036802889260199851286 * c105) ) )  + c55 * c53 + c15 * ( c48 * c111 * c48 + c54 * c110) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c35 * c85 + c1 * ( c13 * 0.002904132118725097953 * ( c37 * c80 + c5 * c36 + c40 * c2 + c3 * (  - ( c39 * c112 + c38 * 0.0036121046252799725783 * c36) ) )  + c49 * c81 + c16 * (  - 0.552 * ( c51 * c83 + c50 * (  - 0.0036802889260199851286 * c36) ) )  + c55 * c84) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c35 * c98 + c1 * ( c41 * c96 + c6 * ( c48 * c113 + c42 * c115)  + c53 * c97 + c15 * ( c48 * c116 + c54 * c115) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c57 * c78 + c34 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c78 * c57 + c18 * ( c63 * c71 + c30 * 0.002904132118725097953 * ( c59 * c62 + c22 * c117 + c62 * c59 + c20 * (  - ( c61 * -2. * c118 * c61 + c60 * 0.0036121046252799725783 * c117) ) )  + c71 * c63 + c23 * ( c70 * c119 * c70 + c64 * c122)  + c75 * c77 + c33 * (  - 0.552 * ( c73 * c74 + c72 * (  - 0.0036802889260199851286 * c117) ) )  + c77 * c75 + c32 * ( c70 * c123 * c70 + c76 * c122) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c57 * c92 + c18 * ( c30 * 0.002904132118725097953 * ( c59 * c87 + c22 * c58 + c62 * c19 + c20 * (  - ( c61 * c124 + c60 * 0.0036121046252799725783 * c58) ) )  + c71 * c88 + c33 * (  - 0.552 * ( c73 * c90 + c72 * (  - 0.0036802889260199851286 * c58) ) )  + c77 * c91) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c57 * c104 + c18 * ( c63 * c102 + c23 * ( c70 * c125 + c64 * c127)  + c75 * c103 + c32 * ( c70 * c128 + c76 * c127) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c13 * 0.002904132118725097953 * ( c2 * c80 + c80 * c2 + c3 * (  - c79 * c112) )  + c16 * (  - 0.552 * c82 * c83) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c81 * c96 + c84 * c97)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c18 * ( c30 * 0.002904132118725097953 * ( c19 * c87 + c87 * c19 + c20 * (  - c86 * c124) )  + c33 * (  - 0.552 * c89 * c90) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c18 * ( c88 * c102 + c91 * c103)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c6 * ( c95 * c113 + c42 * c129)  + c15 * ( c95 * c116 + c54 * c129) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c18 * ( c23 * ( c101 * c125 + c64 * c130)  + c32 * ( c101 * c128 + c76 * c130) )  : 0.);


            return result;
        }
    }
}

