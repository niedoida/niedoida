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

            const double c1 = std::pow(rhoa, 1.33333333333333333333);
            const double c2 = std::pow(rhoa, -2.66666666666666666666);
            const double c3 = gammaaa * c2;
            const double c4 = 0.004 * c3 + 1.;
            const double c5 = std::pow(c4, -1);
            const double c6 = 0.004 * c3 * c5;
            const double c7 = horner(c6, -0.192212, 4.73936, -26.6188, 22.4891);
            const double c8 = std::pow(rhoa, -1.66666666666666666666);
            const double c9 = taua * c8;
            const double c10 = 4.55779987234559713728 - c9;
            const double c11 = c9 + 4.55779987234559713728;
            const double c12 = std::pow(c11, -1);
            const double c13 = c10 * c12;
            const double c14 = horner(c13, 0, 1, 0, -2, 0, 1);
            const double c15 = horner(c6, 0.474302, 2.77701, -11.423, 11.7167) + c7 * c14;
            const double c16 = std::pow(rhob, 1.33333333333333333333);
            const double c17 = std::pow(rhob, -2.66666666666666666666);
            const double c18 = gammabb * c17;
            const double c19 = 0.004 * c18 + 1.;
            const double c20 = std::pow(c19, -1);
            const double c21 = 0.004 * c18 * c20;
            const double c22 = horner(c21, -0.192212, 4.73936, -26.6188, 22.4891);
            const double c23 = std::pow(rhob, -1.66666666666666666666);
            const double c24 = taub * c23;
            const double c25 = 4.55779987234559713728 - c24;
            const double c26 = c24 + 4.55779987234559713728;
            const double c27 = std::pow(c26, -1);
            const double c28 = c25 * c27;
            const double c29 = horner(c28, 0, 1, 0, -2, 0, 1);
            const double c30 = horner(c21, 0.474302, 2.77701, -11.423, 11.7167) + c22 * c29;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c15 : 0.) + (rhob >= eps ? -0.930525736349100025 * c16 * c30 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c31 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c32 = horner(c6, 2.77701, -22.846, 35.1501);
            const double c33 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c34 = gammaaa * c33;
            const double c35 = std::pow(c4, -2);
            const double c36 = 0.004 * c34;
            const double c37 =  - c35 * c36;
            const double c38 = 0.004 * ( c5 * c34 + c3 * c37) ;
            const double c39 = horner(c6, 4.73936, -53.2376, 67.4673);
            const double c40 = c39 * c38;
            const double c41 = horner(c13, 1, 0, -6, 0, 5);
            const double c42 = -1.66666666666666666666 * c2;
            const double c43 = taua * c42;
            const double c44 =  - c43;
            const double c45 = std::pow(c11, -2);
            const double c46 =  - c45 * c43;
            const double c47 = c12 * c44 + c10 * c46;
            const double c48 = c41 * c47;
            const double c49 = c32 * c38 + c14 * c40 + c7 * c48;
            const double c50 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c51 = horner(c21, 2.77701, -22.846, 35.1501);
            const double c52 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c53 = gammabb * c52;
            const double c54 = std::pow(c19, -2);
            const double c55 = 0.004 * c53;
            const double c56 =  - c54 * c55;
            const double c57 = 0.004 * ( c20 * c53 + c18 * c56) ;
            const double c58 = horner(c21, 4.73936, -53.2376, 67.4673);
            const double c59 = c58 * c57;
            const double c60 = horner(c28, 1, 0, -6, 0, 5);
            const double c61 = -1.66666666666666666666 * c17;
            const double c62 = taub * c61;
            const double c63 =  - c62;
            const double c64 = std::pow(c26, -2);
            const double c65 =  - c64 * c62;
            const double c66 = c27 * c63 + c25 * c65;
            const double c67 = c60 * c66;
            const double c68 = c51 * c57 + c29 * c59 + c22 * c67;
            const double c69 = 0.004 * c2;
            const double c70 =  - c35 * c69;
            const double c71 = 0.004 * ( c5 * c2 + c3 * c70) ;
            const double c72 = c39 * c71;
            const double c73 = c32 * c71 + c14 * c72;
            const double c74 = 0.004 * c17;
            const double c75 =  - c54 * c74;
            const double c76 = 0.004 * ( c20 * c17 + c18 * c75) ;
            const double c77 = c58 * c76;
            const double c78 = c51 * c76 + c29 * c77;
            const double c79 =  - c8;
            const double c80 =  - c45 * c8;
            const double c81 = c12 * c79 + c10 * c80;
            const double c82 = c41 * c81;
            const double c83 = c7 * c82;
            const double c84 =  - c23;
            const double c85 =  - c64 * c23;
            const double c86 = c27 * c84 + c25 * c85;
            const double c87 = c60 * c86;
            const double c88 = c22 * c87;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c15 * c31 + c1 * c49)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c30 * c50 + c16 * c68)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c73 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c16 * c78 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c83 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c16 * c88 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c89 = horner(c6, -22.846, 70.3002);
            const double c90 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c91 = std::pow(c4, -3);
            const double c92 = 0.004 * ( c34 * c37 + c5 * c90 + c37 * c34 + c3 * (  - ( c36 * -2. * c91 * c36 + c35 * 0.004 * c90) ) ) ;
            const double c93 = horner(c6, -53.2376, 134.9346);
            const double c94 = horner(c13, 0, -12, 0, 20);
            const double c95 = taua * -1.66666666666666666666 * c33;
            const double c96 = std::pow(c11, -3);
            const double c97 = c89 * c71;
            const double c98 = -2. * c91 * c69;
            const double c99 = 0.004 * ( c34 * c70 + c5 * c33 + c37 * c2 + c3 * (  - ( c36 * c98 + c35 * 0.004 * c33) ) ) ;
            const double c100 = c93 * c71;
            const double c101 = c94 * c81;
            const double c102 = -2. * c96 * c8;
            const double c103 = horner(c21, -22.846, 70.3002);
            const double c104 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c105 = std::pow(c19, -3);
            const double c106 = 0.004 * ( c53 * c56 + c20 * c104 + c56 * c53 + c18 * (  - ( c55 * -2. * c105 * c55 + c54 * 0.004 * c104) ) ) ;
            const double c107 = horner(c21, -53.2376, 134.9346);
            const double c108 = horner(c28, 0, -12, 0, 20);
            const double c109 = taub * -1.66666666666666666666 * c52;
            const double c110 = std::pow(c26, -3);
            const double c111 = c103 * c76;
            const double c112 = -2. * c105 * c74;
            const double c113 = 0.004 * ( c53 * c75 + c20 * c52 + c56 * c17 + c18 * (  - ( c55 * c112 + c54 * 0.004 * c52) ) ) ;
            const double c114 = c107 * c76;
            const double c115 = c108 * c86;
            const double c116 = -2. * c110 * c23;
            const double c117 = 0.004 * ( c2 * c70 + c70 * c2 + c3 * (  - c69 * c98) ) ;
            const double c118 = 0.004 * ( c17 * c75 + c75 * c17 + c18 * (  - c74 * c112) ) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c31 * c49 + c15 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c49 * c31 + c1 * ( c38 * c89 * c38 + c32 * c92 + c40 * c48 + c14 * ( c38 * c93 * c38 + c39 * c92)  + c48 * c40 + c7 * ( c47 * c94 * c47 + c41 * ( c44 * c46 + c12 * (  - c95)  + c46 * c44 + c10 * (  - ( c43 * -2. * c96 * c43 + c45 * c95) ) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c31 * c73 + c1 * ( c38 * c97 + c32 * c99 + c14 * ( c38 * c100 + c39 * c99)  + c48 * c72) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c31 * c83 + c1 * ( c40 * c82 + c7 * ( c47 * c101 + c41 * ( c44 * c80 + c12 * (  - c42)  + c46 * c79 + c10 * (  - ( c43 * c102 + c45 * c42) ) ) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c50 * c68 + c30 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c68 * c50 + c16 * ( c57 * c103 * c57 + c51 * c106 + c59 * c67 + c29 * ( c57 * c107 * c57 + c58 * c106)  + c67 * c59 + c22 * ( c66 * c108 * c66 + c60 * ( c63 * c65 + c27 * (  - c109)  + c65 * c63 + c25 * (  - ( c62 * -2. * c110 * c62 + c64 * c109) ) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c50 * c78 + c16 * ( c57 * c111 + c51 * c113 + c29 * ( c57 * c114 + c58 * c113)  + c67 * c77) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c50 * c88 + c16 * ( c59 * c87 + c22 * ( c66 * c115 + c60 * ( c63 * c85 + c27 * (  - c61)  + c65 * c84 + c25 * (  - ( c62 * c116 + c64 * c61) ) ) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c71 * c97 + c32 * c117 + c14 * ( c71 * c100 + c39 * c117) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * c72 * c82 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c16 * ( c76 * c111 + c51 * c118 + c29 * ( c76 * c114 + c58 * c118) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c16 * c77 * c87 : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * c7 * ( c81 * c101 + c41 * ( c79 * c80 + c80 * c79 + c10 * (  - c8 * c102) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c16 * c22 * ( c86 * c115 + c60 * ( c84 * c85 + c85 * c84 + c25 * (  - c23 * c116) ) )  : 0.);


            return result;
        }
    }
}

