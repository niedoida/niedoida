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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = -8. / 3.;
            const double c4 = std::pow(rhoa, c3);
            const double c5 = gammaaa * c4;
            const double c6 = 0.006 * c5 + 1;
            const double c7 = std::pow(c6, -1);
            const double c8 = 0.006 * c5 * c7;
            const double c9 = 1.5385818404305596 * std::pow(c8, 2) + 1.05151;
            const double c10 = std::pow(rhob, c1);
            const double c11 = std::pow(rhob, c3);
            const double c12 = gammabb * c11;
            const double c13 = 0.006 * c12 + 1;
            const double c14 = std::pow(c13, -1);
            const double c15 = 0.006 * c12 * c14;
            const double c16 = 1.5385818404305596 * std::pow(c15, 2) + 1.05151;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c9 : 0.) + (rhob >= eps ? -0.9305257363491 * c10 * c16 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c17 = c1 - 1;
            const double c18 = c1 * std::pow(rhoa, c17);
            const double c19 = c3 - 1;
            const double c20 = c3 * std::pow(rhoa, c19);
            const double c21 = gammaaa * c20;
            const double c22 = std::pow(c6, -2);
            const double c23 = 0.006 * c21;
            const double c24 =  - c22 * c23;
            const double c25 = 0.006 * ( c7 * c21 + c5 * c24) ;
            const double c26 = 1.5385818404305596 * 2 * c8 * c25;
            const double c27 = c1 * std::pow(rhob, c17);
            const double c28 = c3 * std::pow(rhob, c19);
            const double c29 = gammabb * c28;
            const double c30 = std::pow(c13, -2);
            const double c31 = 0.006 * c29;
            const double c32 =  - c30 * c31;
            const double c33 = 0.006 * ( c14 * c29 + c12 * c32) ;
            const double c34 = 1.5385818404305596 * 2 * c15 * c33;
            const double c35 = 0.006 * c4;
            const double c36 =  - c22 * c35;
            const double c37 = 0.006 * ( c7 * c4 + c5 * c36) ;
            const double c38 = 1.5385818404305596 * 2 * c8 * c37;
            const double c39 = 0.006 * c11;
            const double c40 =  - c30 * c39;
            const double c41 = 0.006 * ( c14 * c11 + c12 * c40) ;
            const double c42 = 1.5385818404305596 * 2 * c15 * c41;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c9 * c18 + c2 * c26)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c16 * c27 + c10 * c34)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c38 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c10 * c42 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c43 = c17 - 1;
            const double c44 = c1 * c17 * std::pow(rhoa, c43);
            const double c45 = c19 - 1;
            const double c46 = c3 * c19 * std::pow(rhoa, c45);
            const double c47 = gammaaa * c46;
            const double c48 = std::pow(c6, -3);
            const double c49 = -2 * c48 * c23;
            const double c50 = 0.006 * c47;
            const double c51 =  - ( c23 * c49 + c22 * c50) ;
            const double c52 = 0.006 * ( c21 * c24 + c7 * c47 + c24 * c21 + c5 * c51) ;
            const double c53 = 1.5385818404305596 * 2 * ( std::pow(c25, 2) + c8 * c52) ;
            const double c54 = -2 * c48 * c35;
            const double c55 = 0.006 * c20;
            const double c56 =  - ( c23 * c54 + c22 * c55) ;
            const double c57 = 0.006 * ( c21 * c36 + c7 * c20 + c24 * c4 + c5 * c56) ;
            const double c58 = 1.5385818404305596 * 2 * ( c25 * c37 + c8 * c57) ;
            const double c59 = c1 * c17 * std::pow(rhob, c43);
            const double c60 = c3 * c19 * std::pow(rhob, c45);
            const double c61 = gammabb * c60;
            const double c62 = std::pow(c13, -3);
            const double c63 = -2 * c62 * c31;
            const double c64 = 0.006 * c61;
            const double c65 =  - ( c31 * c63 + c30 * c64) ;
            const double c66 = 0.006 * ( c29 * c32 + c14 * c61 + c32 * c29 + c12 * c65) ;
            const double c67 = 1.5385818404305596 * 2 * ( std::pow(c33, 2) + c15 * c66) ;
            const double c68 = -2 * c62 * c39;
            const double c69 = 0.006 * c28;
            const double c70 =  - ( c31 * c68 + c30 * c69) ;
            const double c71 = 0.006 * ( c29 * c40 + c14 * c28 + c32 * c11 + c12 * c70) ;
            const double c72 = 1.5385818404305596 * 2 * ( c33 * c41 + c15 * c71) ;
            const double c73 =  - c35 * c54;
            const double c74 = 0.006 * ( c4 * c36 + c36 * c4 + c5 * c73) ;
            const double c75 = 1.5385818404305596 * 2 * ( std::pow(c37, 2) + c8 * c74) ;
            const double c76 =  - c39 * c68;
            const double c77 = 0.006 * ( c11 * c40 + c40 * c11 + c12 * c76) ;
            const double c78 = 1.5385818404305596 * 2 * ( std::pow(c41, 2) + c15 * c77) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c18 * c26 + c9 * c44 + c26 * c18 + c2 * c53)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c18 * c38 + c2 * c58)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c27 * c34 + c16 * c59 + c34 * c27 + c10 * c67)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c27 * c42 + c10 * c72)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * c75 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c10 * c78 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c79 = c26 * c44;
            const double c80 = c18 * c53;
            const double c81 = c43 - 1;
            const double c82 = c24 * c47;
            const double c83 = c21 * c51;
            const double c84 = c45 - 1;
            const double c85 = gammaaa * c3 * c19 * c45 * std::pow(rhoa, c84);
            const double c86 = std::pow(c6, -4);
            const double c87 = c18 * c58;
            const double c88 = c24 * c20;
            const double c89 = c21 * c56;
            const double c90 = -3 * c86 * c35;
            const double c91 = -2 * c35 * c90;
            const double c92 = c34 * c59;
            const double c93 = c27 * c67;
            const double c94 = c32 * c61;
            const double c95 = c29 * c65;
            const double c96 = gammabb * c3 * c19 * c45 * std::pow(rhob, c84);
            const double c97 = std::pow(c13, -4);
            const double c98 = c27 * c72;
            const double c99 = c32 * c28;
            const double c100 = c29 * c70;
            const double c101 = -3 * c97 * c39;
            const double c102 = -2 * c39 * c101;
            const double c103 = c4 * c73;
            const double c104 = c11 * c76;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.9305257363491 * ( c79 + c80 + c44 * c26 + c9 * c1 * c17 * c43 * std::pow(rhoa, c81) + c80 + c79 + c53 * c18 + c2 * 1.5385818404305596 * 2 * ( 2 * c25 * c52 + c52 * c25 + c8 * 0.006 * ( c82 + c83 + c47 * c24 + c7 * c85 + c83 + c82 + c51 * c21 + c5 * (  - ( c49 * c50 + c23 * -2 * ( c23 * -3 * c86 * c23 + c48 * c50)  + c50 * c49 + c22 * 0.006 * c85) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.9305257363491 * ( c87 + c44 * c38 + c87 + c2 * 1.5385818404305596 * 2 * ( 2 * c25 * c57 + c52 * c37 + c8 * 0.006 * ( c88 + c89 + c47 * c36 + c7 * c46 + c89 + c88 + c51 * c4 + c5 * (  - ( c49 * c55 + c23 * -2 * ( c23 * c90 + c48 * c55)  + c50 * c54 + c22 * 0.006 * c46) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.9305257363491 * ( c18 * c75 + c2 * 1.5385818404305596 * 2 * ( c37 * c57 + c25 * c74 + c57 * c37 + c8 * 0.006 * ( c36 * c20 + c21 * c73 + c20 * c36 + c4 * c56 + c56 * c4 + c5 * (  - ( c54 * c55 + c23 * c91 + c55 * c54) ) ) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.9305257363491 * ( c92 + c93 + c59 * c34 + c16 * c1 * c17 * c43 * std::pow(rhob, c81) + c93 + c92 + c67 * c27 + c10 * 1.5385818404305596 * 2 * ( 2 * c33 * c66 + c66 * c33 + c15 * 0.006 * ( c94 + c95 + c61 * c32 + c14 * c96 + c95 + c94 + c65 * c29 + c12 * (  - ( c63 * c64 + c31 * -2 * ( c31 * -3 * c97 * c31 + c62 * c64)  + c64 * c63 + c30 * 0.006 * c96) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.9305257363491 * ( c98 + c59 * c42 + c98 + c10 * 1.5385818404305596 * 2 * ( 2 * c33 * c71 + c66 * c41 + c15 * 0.006 * ( c99 + c100 + c61 * c40 + c14 * c60 + c100 + c99 + c65 * c11 + c12 * (  - ( c63 * c69 + c31 * -2 * ( c31 * c101 + c62 * c69)  + c64 * c68 + c30 * 0.006 * c60) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.9305257363491 * ( c27 * c78 + c10 * 1.5385818404305596 * 2 * ( c41 * c71 + c33 * c77 + c71 * c41 + c15 * 0.006 * ( c40 * c28 + c29 * c76 + c28 * c40 + c11 * c70 + c70 * c11 + c12 * (  - ( c68 * c69 + c31 * c102 + c69 * c68) ) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * 1.5385818404305596 * 2 * ( 2 * c37 * c74 + c74 * c37 + c8 * 0.006 * ( c103 + c103 + c73 * c4 + c5 * (  - c35 * c91) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.9305257363491 * c10 * 1.5385818404305596 * 2 * ( 2 * c41 * c77 + c77 * c41 + c15 * 0.006 * ( c104 + c104 + c76 * c11 + c12 * (  - c39 * c102) ) )  : 0.);


            return result;
        }
    }
}

