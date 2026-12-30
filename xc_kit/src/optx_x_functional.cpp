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
        XCFunctionalData optx_x_functional(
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
            const double c4 = 0.006 * c3 + 1.;
            const double c5 = std::pow(c4, -1);
            const double c6 = 0.006 * c3 * c5;
            const double c7 = 1.53858184043055961327 * std::pow(c6, 2) + 1.05151;
            const double c8 = std::pow(rhob, 1.33333333333333333333);
            const double c9 = std::pow(rhob, -2.66666666666666666666);
            const double c10 = gammabb * c9;
            const double c11 = 0.006 * c10 + 1.;
            const double c12 = std::pow(c11, -1);
            const double c13 = 0.006 * c10 * c12;
            const double c14 = 1.53858184043055961327 * std::pow(c13, 2) + 1.05151;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c7 : 0.) + (rhob >= eps ? -0.930525736349100025 * c8 * c14 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c15 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c16 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c17 = gammaaa * c16;
            const double c18 = std::pow(c4, -2);
            const double c19 = 0.006 * c17;
            const double c20 =  - c18 * c19;
            const double c21 = 0.006 * ( c5 * c17 + c3 * c20) ;
            const double c22 = 1.53858184043055961327 * 2. * c6 * c21;
            const double c23 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c24 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c25 = gammabb * c24;
            const double c26 = std::pow(c11, -2);
            const double c27 = 0.006 * c25;
            const double c28 =  - c26 * c27;
            const double c29 = 0.006 * ( c12 * c25 + c10 * c28) ;
            const double c30 = 1.53858184043055961327 * 2. * c13 * c29;
            const double c31 = 0.006 * c2;
            const double c32 =  - c18 * c31;
            const double c33 = 0.006 * ( c5 * c2 + c3 * c32) ;
            const double c34 = 1.53858184043055961327 * 2. * c6 * c33;
            const double c35 = 0.006 * c9;
            const double c36 =  - c26 * c35;
            const double c37 = 0.006 * ( c12 * c9 + c10 * c36) ;
            const double c38 = 1.53858184043055961327 * 2. * c13 * c37;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c7 * c15 + c1 * c22)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c14 * c23 + c8 * c30)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c34 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c8 * c38 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c39 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c40 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c41 = gammaaa * c40;
            const double c42 = std::pow(c4, -3);
            const double c43 = -2. * c42 * c19;
            const double c44 = 0.006 * c41;
            const double c45 =  - ( c19 * c43 + c18 * c44) ;
            const double c46 = 0.006 * ( c17 * c20 + c5 * c41 + c20 * c17 + c3 * c45) ;
            const double c47 = 1.53858184043055961327 * 2. * ( std::pow(c21, 2) + c6 * c46) ;
            const double c48 = -2. * c42 * c31;
            const double c49 = 0.006 * c16;
            const double c50 =  - ( c19 * c48 + c18 * c49) ;
            const double c51 = 0.006 * ( c17 * c32 + c5 * c16 + c20 * c2 + c3 * c50) ;
            const double c52 = 1.53858184043055961327 * 2. * ( c21 * c33 + c6 * c51) ;
            const double c53 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c54 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c55 = gammabb * c54;
            const double c56 = std::pow(c11, -3);
            const double c57 = -2. * c56 * c27;
            const double c58 = 0.006 * c55;
            const double c59 =  - ( c27 * c57 + c26 * c58) ;
            const double c60 = 0.006 * ( c25 * c28 + c12 * c55 + c28 * c25 + c10 * c59) ;
            const double c61 = 1.53858184043055961327 * 2. * ( std::pow(c29, 2) + c13 * c60) ;
            const double c62 = -2. * c56 * c35;
            const double c63 = 0.006 * c24;
            const double c64 =  - ( c27 * c62 + c26 * c63) ;
            const double c65 = 0.006 * ( c25 * c36 + c12 * c24 + c28 * c9 + c10 * c64) ;
            const double c66 = 1.53858184043055961327 * 2. * ( c29 * c37 + c13 * c65) ;
            const double c67 =  - c31 * c48;
            const double c68 = 0.006 * ( c2 * c32 + c32 * c2 + c3 * c67) ;
            const double c69 = 1.53858184043055961327 * 2. * ( std::pow(c33, 2) + c6 * c68) ;
            const double c70 =  - c35 * c62;
            const double c71 = 0.006 * ( c9 * c36 + c36 * c9 + c10 * c70) ;
            const double c72 = 1.53858184043055961327 * 2. * ( std::pow(c37, 2) + c13 * c71) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c15 * c22 + c7 * c39 + c22 * c15 + c1 * c47)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c15 * c34 + c1 * c52)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c23 * c30 + c14 * c53 + c30 * c23 + c8 * c61)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c23 * c38 + c8 * c66)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c69 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c8 * c72 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c73 = c22 * c39;
            const double c74 = c15 * c47;
            const double c75 = c20 * c41;
            const double c76 = c17 * c45;
            const double c77 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666);
            const double c78 = std::pow(c4, -4);
            const double c79 = c15 * c52;
            const double c80 = c20 * c16;
            const double c81 = c17 * c50;
            const double c82 = -3. * c78 * c31;
            const double c83 = -2. * c31 * c82;
            const double c84 = c30 * c53;
            const double c85 = c23 * c61;
            const double c86 = c28 * c55;
            const double c87 = c25 * c59;
            const double c88 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666);
            const double c89 = std::pow(c11, -4);
            const double c90 = c23 * c66;
            const double c91 = c28 * c24;
            const double c92 = c25 * c64;
            const double c93 = -3. * c89 * c35;
            const double c94 = -2. * c35 * c93;
            const double c95 = c2 * c67;
            const double c96 = c9 * c70;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.930525736349100025 * ( c73 + c74 + c39 * c22 + c7 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666) + c74 + c73 + c47 * c15 + c1 * 1.53858184043055961327 * 2. * ( 2. * c21 * c46 + c46 * c21 + c6 * 0.006 * ( c75 + c76 + c41 * c20 + c5 * c77 + c76 + c75 + c45 * c17 + c3 * (  - ( c43 * c44 + c19 * -2. * ( c19 * -3. * c78 * c19 + c42 * c44)  + c44 * c43 + c18 * 0.006 * c77) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.930525736349100025 * ( c79 + c39 * c34 + c79 + c1 * 1.53858184043055961327 * 2. * ( 2. * c21 * c51 + c46 * c33 + c6 * 0.006 * ( c80 + c81 + c41 * c32 + c5 * c40 + c81 + c80 + c45 * c2 + c3 * (  - ( c43 * c49 + c19 * -2. * ( c19 * c82 + c42 * c49)  + c44 * c48 + c18 * 0.006 * c40) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.930525736349100025 * ( c15 * c69 + c1 * 1.53858184043055961327 * 2. * ( c33 * c51 + c21 * c68 + c51 * c33 + c6 * 0.006 * ( c32 * c16 + c17 * c67 + c16 * c32 + c2 * c50 + c50 * c2 + c3 * (  - ( c48 * c49 + c19 * c83 + c49 * c48) ) ) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.930525736349100025 * ( c84 + c85 + c53 * c30 + c14 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666) + c85 + c84 + c61 * c23 + c8 * 1.53858184043055961327 * 2. * ( 2. * c29 * c60 + c60 * c29 + c13 * 0.006 * ( c86 + c87 + c55 * c28 + c12 * c88 + c87 + c86 + c59 * c25 + c10 * (  - ( c57 * c58 + c27 * -2. * ( c27 * -3. * c89 * c27 + c56 * c58)  + c58 * c57 + c26 * 0.006 * c88) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.930525736349100025 * ( c90 + c53 * c38 + c90 + c8 * 1.53858184043055961327 * 2. * ( 2. * c29 * c65 + c60 * c37 + c13 * 0.006 * ( c91 + c92 + c55 * c36 + c12 * c54 + c92 + c91 + c59 * c9 + c10 * (  - ( c57 * c63 + c27 * -2. * ( c27 * c93 + c56 * c63)  + c58 * c62 + c26 * 0.006 * c54) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.930525736349100025 * ( c23 * c72 + c8 * 1.53858184043055961327 * 2. * ( c37 * c65 + c29 * c71 + c65 * c37 + c13 * 0.006 * ( c36 * c24 + c25 * c70 + c24 * c36 + c9 * c64 + c64 * c9 + c10 * (  - ( c62 * c63 + c27 * c94 + c63 * c62) ) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * 1.53858184043055961327 * 2. * ( 2. * c33 * c68 + c68 * c33 + c6 * 0.006 * ( c95 + c95 + c67 * c2 + c3 * (  - c31 * c83) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.930525736349100025 * c8 * 1.53858184043055961327 * 2. * ( 2. * c37 * c71 + c71 * c37 + c13 * 0.006 * ( c96 + c96 + c70 * c9 + c10 * (  - c35 * c94) ) )  : 0.);


            return result;
        }
    }
}

