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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = -8. / 3.;
            const double c4 = std::pow(rhoa, c3);
            const double c5 = gammaaa * c4;
            const double c6 = 0.2031519487163031e-2 * c5 + 0.804;
            const double c7 = std::pow(c6, -1);
            const double c8 = 0.1633341667679077e-2 * c5 * c7 + 1;
            const double c9 = std::pow(rhob, c1);
            const double c10 = std::pow(rhob, c3);
            const double c11 = gammabb * c10;
            const double c12 = 0.2031519487163031e-2 * c11 + 0.804;
            const double c13 = std::pow(c12, -1);
            const double c14 = 0.1633341667679077e-2 * c11 * c13 + 1;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c8 : 0.) + (rhob >= eps ? -0.9305257363491 * c9 * c14 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c15 = c1 - 1;
            const double c16 = c1 * std::pow(rhoa, c15);
            const double c17 = c3 - 1;
            const double c18 = c3 * std::pow(rhoa, c17);
            const double c19 = gammaaa * c18;
            const double c20 = std::pow(c6, -2);
            const double c21 = 0.2031519487163031e-2 * c19;
            const double c22 =  - c20 * c21;
            const double c23 = 0.1633341667679077e-2 * ( c7 * c19 + c5 * c22) ;
            const double c24 = c1 * std::pow(rhob, c15);
            const double c25 = c3 * std::pow(rhob, c17);
            const double c26 = gammabb * c25;
            const double c27 = std::pow(c12, -2);
            const double c28 = 0.2031519487163031e-2 * c26;
            const double c29 =  - c27 * c28;
            const double c30 = 0.1633341667679077e-2 * ( c13 * c26 + c11 * c29) ;
            const double c31 = 0.2031519487163031e-2 * c4;
            const double c32 =  - c20 * c31;
            const double c33 = 0.1633341667679077e-2 * ( c7 * c4 + c5 * c32) ;
            const double c34 = 0.2031519487163031e-2 * c10;
            const double c35 =  - c27 * c34;
            const double c36 = 0.1633341667679077e-2 * ( c13 * c10 + c11 * c35) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c8 * c16 + c2 * c23)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c14 * c24 + c9 * c30)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c33 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c9 * c36 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c37 = c15 - 1;
            const double c38 = c1 * c15 * std::pow(rhoa, c37);
            const double c39 = c17 - 1;
            const double c40 = c3 * c17 * std::pow(rhoa, c39);
            const double c41 = gammaaa * c40;
            const double c42 = std::pow(c6, -3);
            const double c43 = -2 * c42 * c21;
            const double c44 = 0.2031519487163031e-2 * c41;
            const double c45 =  - ( c21 * c43 + c20 * c44) ;
            const double c46 = 0.1633341667679077e-2 * ( c19 * c22 + c7 * c41 + c22 * c19 + c5 * c45) ;
            const double c47 = -2 * c42 * c31;
            const double c48 = 0.2031519487163031e-2 * c18;
            const double c49 =  - ( c21 * c47 + c20 * c48) ;
            const double c50 = 0.1633341667679077e-2 * ( c19 * c32 + c7 * c18 + c22 * c4 + c5 * c49) ;
            const double c51 = c1 * c15 * std::pow(rhob, c37);
            const double c52 = c3 * c17 * std::pow(rhob, c39);
            const double c53 = gammabb * c52;
            const double c54 = std::pow(c12, -3);
            const double c55 = -2 * c54 * c28;
            const double c56 = 0.2031519487163031e-2 * c53;
            const double c57 =  - ( c28 * c55 + c27 * c56) ;
            const double c58 = 0.1633341667679077e-2 * ( c26 * c29 + c13 * c53 + c29 * c26 + c11 * c57) ;
            const double c59 = -2 * c54 * c34;
            const double c60 = 0.2031519487163031e-2 * c25;
            const double c61 =  - ( c28 * c59 + c27 * c60) ;
            const double c62 = 0.1633341667679077e-2 * ( c26 * c35 + c13 * c25 + c29 * c10 + c11 * c61) ;
            const double c63 =  - c31 * c47;
            const double c64 = 0.1633341667679077e-2 * ( c4 * c32 + c32 * c4 + c5 * c63) ;
            const double c65 =  - c34 * c59;
            const double c66 = 0.1633341667679077e-2 * ( c10 * c35 + c35 * c10 + c11 * c65) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c16 * c23 + c8 * c38 + c23 * c16 + c2 * c46)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c16 * c33 + c2 * c50)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c24 * c30 + c14 * c51 + c30 * c24 + c9 * c58)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c24 * c36 + c9 * c62)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * c64 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c9 * c66 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c67 = c23 * c38;
            const double c68 = c16 * c46;
            const double c69 = c37 - 1;
            const double c70 = c22 * c41;
            const double c71 = c19 * c45;
            const double c72 = c39 - 1;
            const double c73 = gammaaa * c3 * c17 * c39 * std::pow(rhoa, c72);
            const double c74 = std::pow(c6, -4);
            const double c75 = c16 * c50;
            const double c76 = c22 * c18;
            const double c77 = c19 * c49;
            const double c78 = -3 * c74 * c31;
            const double c79 = -2 * c31 * c78;
            const double c80 = c30 * c51;
            const double c81 = c24 * c58;
            const double c82 = c29 * c53;
            const double c83 = c26 * c57;
            const double c84 = gammabb * c3 * c17 * c39 * std::pow(rhob, c72);
            const double c85 = std::pow(c12, -4);
            const double c86 = c24 * c62;
            const double c87 = c29 * c25;
            const double c88 = c26 * c61;
            const double c89 = -3 * c85 * c34;
            const double c90 = -2 * c34 * c89;
            const double c91 = c4 * c63;
            const double c92 = c10 * c65;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.9305257363491 * ( c67 + c68 + c38 * c23 + c8 * c1 * c15 * c37 * std::pow(rhoa, c69) + c68 + c67 + c46 * c16 + c2 * 0.1633341667679077e-2 * ( c70 + c71 + c41 * c22 + c7 * c73 + c71 + c70 + c45 * c19 + c5 * (  - ( c43 * c44 + c21 * -2 * ( c21 * -3 * c74 * c21 + c42 * c44)  + c44 * c43 + c20 * 0.2031519487163031e-2 * c73) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.9305257363491 * ( c75 + c38 * c33 + c75 + c2 * 0.1633341667679077e-2 * ( c76 + c77 + c41 * c32 + c7 * c40 + c77 + c76 + c45 * c4 + c5 * (  - ( c43 * c48 + c21 * -2 * ( c21 * c78 + c42 * c48)  + c44 * c47 + c20 * 0.2031519487163031e-2 * c40) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.9305257363491 * ( c16 * c64 + c2 * 0.1633341667679077e-2 * ( c32 * c18 + c19 * c63 + c18 * c32 + c4 * c49 + c49 * c4 + c5 * (  - ( c47 * c48 + c21 * c79 + c48 * c47) ) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.9305257363491 * ( c80 + c81 + c51 * c30 + c14 * c1 * c15 * c37 * std::pow(rhob, c69) + c81 + c80 + c58 * c24 + c9 * 0.1633341667679077e-2 * ( c82 + c83 + c53 * c29 + c13 * c84 + c83 + c82 + c57 * c26 + c11 * (  - ( c55 * c56 + c28 * -2 * ( c28 * -3 * c85 * c28 + c54 * c56)  + c56 * c55 + c27 * 0.2031519487163031e-2 * c84) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.9305257363491 * ( c86 + c51 * c36 + c86 + c9 * 0.1633341667679077e-2 * ( c87 + c88 + c53 * c35 + c13 * c52 + c88 + c87 + c57 * c10 + c11 * (  - ( c55 * c60 + c28 * -2 * ( c28 * c89 + c54 * c60)  + c56 * c59 + c27 * 0.2031519487163031e-2 * c52) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.9305257363491 * ( c24 * c66 + c9 * 0.1633341667679077e-2 * ( c35 * c25 + c26 * c65 + c25 * c35 + c10 * c61 + c61 * c10 + c11 * (  - ( c59 * c60 + c28 * c90 + c60 * c59) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * 0.1633341667679077e-2 * ( c91 + c91 + c63 * c4 + c5 * (  - c31 * c79) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.9305257363491 * c9 * 0.1633341667679077e-2 * ( c92 + c92 + c65 * c10 + c11 * (  - c34 * c90) )  : 0.);


            return result;
        }
    }
}

