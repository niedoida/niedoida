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
        XCFunctionalData mpbe_x_functional(
            double rhoa, double rhob,
            double gammaaa, double gammaab, double gammabb,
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
            const double Pi = 3.1415926535897932384626433832795028842;

            XCFunctionalData result;

            if (rhoa + rhob < 2 * eps)
                return result;

            // The derivatives share their subexpressions, so the variables
            // of each order serve the higher orders too.  They are computed
            // whatever the guards on the derivatives: those keep only the
            // derivatives with respect to a density below eps, or a gamma
            // below eps_gamma, zero, and the variables only they need may
            // come out infinite or NaN, unused.

            // Value of the functional itself

            const double c1 = std::pow(rhoa, 1.33333333333333333333);
            const double c2 = std::pow(rhoa, -2.66666666666666666666);
            const double c3 = gammaaa * c2;
            const double c4 = 0.0025834833318252275286 * c3 + 1.;
            const double c5 = std::pow(c4, -1);
            const double c6 = c3 * c5;
            const double c7 = 0.016455307846020557507 * c6;
            const double c8 = 0.0036121046252799725783 * c6 - 0.015 * std::pow(c7, 2) + 1.;
            const double c9 = std::pow(rhob, 1.33333333333333333333);
            const double c10 = std::pow(rhob, -2.66666666666666666666);
            const double c11 = gammabb * c10;
            const double c12 = 0.0025834833318252275286 * c11 + 1.;
            const double c13 = std::pow(c12, -1);
            const double c14 = c11 * c13;
            const double c15 = 0.016455307846020557507 * c14;
            const double c16 = 0.0036121046252799725783 * c14 - 0.015 * std::pow(c15, 2) + 1.;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c8 : 0.) + (rhob >= eps ? -0.930525736349100025 * c9 * c16 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c17 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c18 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c19 = gammaaa * c18;
            const double c20 = std::pow(c4, -2);
            const double c21 = 0.0025834833318252275286 * c19;
            const double c22 =  - c20 * c21;
            const double c23 = c5 * c19 + c3 * c22;
            const double c24 = 0.016455307846020557507 * c23;
            const double c25 = 0.0036121046252799725783 * c23 - 0.015 * 2. * c7 * c24;
            const double c26 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c27 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c28 = gammabb * c27;
            const double c29 = std::pow(c12, -2);
            const double c30 = 0.0025834833318252275286 * c28;
            const double c31 =  - c29 * c30;
            const double c32 = c13 * c28 + c11 * c31;
            const double c33 = 0.016455307846020557507 * c32;
            const double c34 = 0.0036121046252799725783 * c32 - 0.015 * 2. * c15 * c33;
            const double c35 = 0.0025834833318252275286 * c2;
            const double c36 =  - c20 * c35;
            const double c37 = c5 * c2 + c3 * c36;
            const double c38 = 0.016455307846020557507 * c37;
            const double c39 = 0.0036121046252799725783 * c37 - 0.015 * 2. * c7 * c38;
            const double c40 = 0.0025834833318252275286 * c10;
            const double c41 =  - c29 * c40;
            const double c42 = c13 * c10 + c11 * c41;
            const double c43 = 0.016455307846020557507 * c42;
            const double c44 = 0.0036121046252799725783 * c42 - 0.015 * 2. * c15 * c43;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c8 * c17 + c1 * c25)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c16 * c26 + c9 * c34)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c39 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c9 * c44 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c45 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c46 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c47 = gammaaa * c46;
            const double c48 = std::pow(c4, -3);
            const double c49 = -2. * c48 * c21;
            const double c50 = 0.0025834833318252275286 * c47;
            const double c51 =  - ( c21 * c49 + c20 * c50) ;
            const double c52 = c19 * c22 + c5 * c47 + c22 * c19 + c3 * c51;
            const double c53 = 0.016455307846020557507 * c52;
            const double c54 = 0.0036121046252799725783 * c52 - 0.015 * 2. * ( std::pow(c24, 2) + c7 * c53) ;
            const double c55 = -2. * c48 * c35;
            const double c56 = 0.0025834833318252275286 * c18;
            const double c57 =  - ( c21 * c55 + c20 * c56) ;
            const double c58 = c19 * c36 + c5 * c18 + c22 * c2 + c3 * c57;
            const double c59 = 0.016455307846020557507 * c58;
            const double c60 = 0.0036121046252799725783 * c58 - 0.015 * 2. * ( c24 * c38 + c7 * c59) ;
            const double c61 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c62 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c63 = gammabb * c62;
            const double c64 = std::pow(c12, -3);
            const double c65 = -2. * c64 * c30;
            const double c66 = 0.0025834833318252275286 * c63;
            const double c67 =  - ( c30 * c65 + c29 * c66) ;
            const double c68 = c28 * c31 + c13 * c63 + c31 * c28 + c11 * c67;
            const double c69 = 0.016455307846020557507 * c68;
            const double c70 = 0.0036121046252799725783 * c68 - 0.015 * 2. * ( std::pow(c33, 2) + c15 * c69) ;
            const double c71 = -2. * c64 * c40;
            const double c72 = 0.0025834833318252275286 * c27;
            const double c73 =  - ( c30 * c71 + c29 * c72) ;
            const double c74 = c28 * c41 + c13 * c27 + c31 * c10 + c11 * c73;
            const double c75 = 0.016455307846020557507 * c74;
            const double c76 = 0.0036121046252799725783 * c74 - 0.015 * 2. * ( c33 * c43 + c15 * c75) ;
            const double c77 =  - c35 * c55;
            const double c78 = c2 * c36 + c36 * c2 + c3 * c77;
            const double c79 = 0.016455307846020557507 * c78;
            const double c80 = 0.0036121046252799725783 * c78 - 0.015 * 2. * ( std::pow(c38, 2) + c7 * c79) ;
            const double c81 =  - c40 * c71;
            const double c82 = c10 * c41 + c41 * c10 + c11 * c81;
            const double c83 = 0.016455307846020557507 * c82;
            const double c84 = 0.0036121046252799725783 * c82 - 0.015 * 2. * ( std::pow(c43, 2) + c15 * c83) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c17 * c25 + c8 * c45 + c25 * c17 + c1 * c54)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c17 * c39 + c1 * c60)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c26 * c34 + c16 * c61 + c34 * c26 + c9 * c70)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c26 * c44 + c9 * c76)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c80 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c9 * c84 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c85 = c25 * c45;
            const double c86 = c17 * c54;
            const double c87 = c22 * c47;
            const double c88 = c19 * c51;
            const double c89 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666);
            const double c90 = std::pow(c4, -4);
            const double c91 = c87 + c88 + c47 * c22 + c5 * c89 + c88 + c87 + c51 * c19 + c3 * (  - ( c49 * c50 + c21 * -2. * ( c21 * -3. * c90 * c21 + c48 * c50)  + c50 * c49 + c20 * 0.0025834833318252275286 * c89) ) ;
            const double c92 = c17 * c60;
            const double c93 = c22 * c18;
            const double c94 = c19 * c57;
            const double c95 = -3. * c90 * c35;
            const double c96 = c93 + c94 + c47 * c36 + c5 * c46 + c94 + c93 + c51 * c2 + c3 * (  - ( c49 * c56 + c21 * -2. * ( c21 * c95 + c48 * c56)  + c50 * c55 + c20 * 0.0025834833318252275286 * c46) ) ;
            const double c97 = -2. * c35 * c95;
            const double c98 = c36 * c18 + c19 * c77 + c18 * c36 + c2 * c57 + c57 * c2 + c3 * (  - ( c55 * c56 + c21 * c97 + c56 * c55) ) ;
            const double c99 = c34 * c61;
            const double c100 = c26 * c70;
            const double c101 = c31 * c63;
            const double c102 = c28 * c67;
            const double c103 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666);
            const double c104 = std::pow(c12, -4);
            const double c105 = c101 + c102 + c63 * c31 + c13 * c103 + c102 + c101 + c67 * c28 + c11 * (  - ( c65 * c66 + c30 * -2. * ( c30 * -3. * c104 * c30 + c64 * c66)  + c66 * c65 + c29 * 0.0025834833318252275286 * c103) ) ;
            const double c106 = c26 * c76;
            const double c107 = c31 * c27;
            const double c108 = c28 * c73;
            const double c109 = -3. * c104 * c40;
            const double c110 = c107 + c108 + c63 * c41 + c13 * c62 + c108 + c107 + c67 * c10 + c11 * (  - ( c65 * c72 + c30 * -2. * ( c30 * c109 + c64 * c72)  + c66 * c71 + c29 * 0.0025834833318252275286 * c62) ) ;
            const double c111 = -2. * c40 * c109;
            const double c112 = c41 * c27 + c28 * c81 + c27 * c41 + c10 * c73 + c73 * c10 + c11 * (  - ( c71 * c72 + c30 * c111 + c72 * c71) ) ;
            const double c113 = c2 * c77;
            const double c114 = c113 + c113 + c77 * c2 + c3 * (  - c35 * c97) ;
            const double c115 = c10 * c81;
            const double c116 = c115 + c115 + c81 * c10 + c11 * (  - c40 * c111) ;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.930525736349100025 * ( c85 + c86 + c45 * c25 + c8 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666) + c86 + c85 + c54 * c17 + c1 * ( 0.0036121046252799725783 * c91 - 0.015 * 2. * ( 2. * c24 * c53 + c53 * c24 + c7 * 0.016455307846020557507 * c91) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.930525736349100025 * ( c92 + c45 * c39 + c92 + c1 * ( 0.0036121046252799725783 * c96 - 0.015 * 2. * ( 2. * c24 * c59 + c53 * c38 + c7 * 0.016455307846020557507 * c96) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.930525736349100025 * ( c17 * c80 + c1 * ( 0.0036121046252799725783 * c98 - 0.015 * 2. * ( c38 * c59 + c24 * c79 + c59 * c38 + c7 * 0.016455307846020557507 * c98) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.930525736349100025 * ( c99 + c100 + c61 * c34 + c16 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666) + c100 + c99 + c70 * c26 + c9 * ( 0.0036121046252799725783 * c105 - 0.015 * 2. * ( 2. * c33 * c69 + c69 * c33 + c15 * 0.016455307846020557507 * c105) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.930525736349100025 * ( c106 + c61 * c44 + c106 + c9 * ( 0.0036121046252799725783 * c110 - 0.015 * 2. * ( 2. * c33 * c75 + c69 * c43 + c15 * 0.016455307846020557507 * c110) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.930525736349100025 * ( c26 * c84 + c9 * ( 0.0036121046252799725783 * c112 - 0.015 * 2. * ( c43 * c75 + c33 * c83 + c75 * c43 + c15 * 0.016455307846020557507 * c112) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( 0.0036121046252799725783 * c114 - 0.015 * 2. * ( 2. * c38 * c79 + c79 * c38 + c7 * 0.016455307846020557507 * c114) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.930525736349100025 * c9 * ( 0.0036121046252799725783 * c116 - 0.015 * 2. * ( 2. * c43 * c83 + c83 * c43 + c15 * 0.016455307846020557507 * c116) )  : 0.);


            return result;
        }
    }
}

