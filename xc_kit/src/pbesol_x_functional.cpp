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
        XCFunctionalData pbesol_x_functional(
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
            const double c4 = 0.002031519487163031791 * c3 + 0.804;
            const double c5 = std::pow(c4, -1);
            const double c6 = 0.0016333416676790775599 * c3 * c5 + 1.;
            const double c7 = std::pow(rhob, 1.33333333333333333333);
            const double c8 = std::pow(rhob, -2.66666666666666666666);
            const double c9 = gammabb * c8;
            const double c10 = 0.002031519487163031791 * c9 + 0.804;
            const double c11 = std::pow(c10, -1);
            const double c12 = 0.0016333416676790775599 * c9 * c11 + 1.;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c6 : 0.) + (rhob >= eps ? -0.930525736349100025 * c7 * c12 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c13 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c14 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c15 = gammaaa * c14;
            const double c16 = std::pow(c4, -2);
            const double c17 = 0.002031519487163031791 * c15;
            const double c18 =  - c16 * c17;
            const double c19 = 0.0016333416676790775599 * ( c5 * c15 + c3 * c18) ;
            const double c20 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c21 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c22 = gammabb * c21;
            const double c23 = std::pow(c10, -2);
            const double c24 = 0.002031519487163031791 * c22;
            const double c25 =  - c23 * c24;
            const double c26 = 0.0016333416676790775599 * ( c11 * c22 + c9 * c25) ;
            const double c27 = 0.002031519487163031791 * c2;
            const double c28 =  - c16 * c27;
            const double c29 = 0.0016333416676790775599 * ( c5 * c2 + c3 * c28) ;
            const double c30 = 0.002031519487163031791 * c8;
            const double c31 =  - c23 * c30;
            const double c32 = 0.0016333416676790775599 * ( c11 * c8 + c9 * c31) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c6 * c13 + c1 * c19)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c12 * c20 + c7 * c26)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c29 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c7 * c32 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c33 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c34 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c35 = gammaaa * c34;
            const double c36 = std::pow(c4, -3);
            const double c37 = -2. * c36 * c17;
            const double c38 = 0.002031519487163031791 * c35;
            const double c39 =  - ( c17 * c37 + c16 * c38) ;
            const double c40 = 0.0016333416676790775599 * ( c15 * c18 + c5 * c35 + c18 * c15 + c3 * c39) ;
            const double c41 = -2. * c36 * c27;
            const double c42 = 0.002031519487163031791 * c14;
            const double c43 =  - ( c17 * c41 + c16 * c42) ;
            const double c44 = 0.0016333416676790775599 * ( c15 * c28 + c5 * c14 + c18 * c2 + c3 * c43) ;
            const double c45 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c46 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c47 = gammabb * c46;
            const double c48 = std::pow(c10, -3);
            const double c49 = -2. * c48 * c24;
            const double c50 = 0.002031519487163031791 * c47;
            const double c51 =  - ( c24 * c49 + c23 * c50) ;
            const double c52 = 0.0016333416676790775599 * ( c22 * c25 + c11 * c47 + c25 * c22 + c9 * c51) ;
            const double c53 = -2. * c48 * c30;
            const double c54 = 0.002031519487163031791 * c21;
            const double c55 =  - ( c24 * c53 + c23 * c54) ;
            const double c56 = 0.0016333416676790775599 * ( c22 * c31 + c11 * c21 + c25 * c8 + c9 * c55) ;
            const double c57 =  - c27 * c41;
            const double c58 = 0.0016333416676790775599 * ( c2 * c28 + c28 * c2 + c3 * c57) ;
            const double c59 =  - c30 * c53;
            const double c60 = 0.0016333416676790775599 * ( c8 * c31 + c31 * c8 + c9 * c59) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c13 * c19 + c6 * c33 + c19 * c13 + c1 * c40)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c13 * c29 + c1 * c44)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c20 * c26 + c12 * c45 + c26 * c20 + c7 * c52)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c20 * c32 + c7 * c56)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c58 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c7 * c60 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c61 = c19 * c33;
            const double c62 = c13 * c40;
            const double c63 = c18 * c35;
            const double c64 = c15 * c39;
            const double c65 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666);
            const double c66 = std::pow(c4, -4);
            const double c67 = c13 * c44;
            const double c68 = c18 * c14;
            const double c69 = c15 * c43;
            const double c70 = -3. * c66 * c27;
            const double c71 = -2. * c27 * c70;
            const double c72 = c26 * c45;
            const double c73 = c20 * c52;
            const double c74 = c25 * c47;
            const double c75 = c22 * c51;
            const double c76 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666);
            const double c77 = std::pow(c10, -4);
            const double c78 = c20 * c56;
            const double c79 = c25 * c21;
            const double c80 = c22 * c55;
            const double c81 = -3. * c77 * c30;
            const double c82 = -2. * c30 * c81;
            const double c83 = c2 * c57;
            const double c84 = c8 * c59;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.930525736349100025 * ( c61 + c62 + c33 * c19 + c6 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666) + c62 + c61 + c40 * c13 + c1 * 0.0016333416676790775599 * ( c63 + c64 + c35 * c18 + c5 * c65 + c64 + c63 + c39 * c15 + c3 * (  - ( c37 * c38 + c17 * -2. * ( c17 * -3. * c66 * c17 + c36 * c38)  + c38 * c37 + c16 * 0.002031519487163031791 * c65) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.930525736349100025 * ( c67 + c33 * c29 + c67 + c1 * 0.0016333416676790775599 * ( c68 + c69 + c35 * c28 + c5 * c34 + c69 + c68 + c39 * c2 + c3 * (  - ( c37 * c42 + c17 * -2. * ( c17 * c70 + c36 * c42)  + c38 * c41 + c16 * 0.002031519487163031791 * c34) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.930525736349100025 * ( c13 * c58 + c1 * 0.0016333416676790775599 * ( c28 * c14 + c15 * c57 + c14 * c28 + c2 * c43 + c43 * c2 + c3 * (  - ( c41 * c42 + c17 * c71 + c42 * c41) ) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.930525736349100025 * ( c72 + c73 + c45 * c26 + c12 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666) + c73 + c72 + c52 * c20 + c7 * 0.0016333416676790775599 * ( c74 + c75 + c47 * c25 + c11 * c76 + c75 + c74 + c51 * c22 + c9 * (  - ( c49 * c50 + c24 * -2. * ( c24 * -3. * c77 * c24 + c48 * c50)  + c50 * c49 + c23 * 0.002031519487163031791 * c76) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.930525736349100025 * ( c78 + c45 * c32 + c78 + c7 * 0.0016333416676790775599 * ( c79 + c80 + c47 * c31 + c11 * c46 + c80 + c79 + c51 * c8 + c9 * (  - ( c49 * c54 + c24 * -2. * ( c24 * c81 + c48 * c54)  + c50 * c53 + c23 * 0.002031519487163031791 * c46) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.930525736349100025 * ( c20 * c60 + c7 * 0.0016333416676790775599 * ( c31 * c21 + c22 * c59 + c21 * c31 + c8 * c55 + c55 * c8 + c9 * (  - ( c53 * c54 + c24 * c82 + c54 * c53) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.0016333416676790775599 * ( c83 + c83 + c57 * c2 + c3 * (  - c27 * c71) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.930525736349100025 * c7 * 0.0016333416676790775599 * ( c84 + c84 + c59 * c8 + c9 * (  - c30 * c82) )  : 0.);


            return result;
        }
    }
}

