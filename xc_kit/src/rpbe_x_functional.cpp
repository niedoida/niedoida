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
        XCFunctionalData rpbe_x_functional(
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
            const double c5 =  - ( 0.3612186453650947e-2 * gammaaa * c4)  / 0.804;
            const double c6 = 1 - 0.804 * std::expm1(c5);
            const double c7 = std::pow(rhob, c1);
            const double c8 = std::pow(rhob, c3);
            const double c9 =  - ( 0.3612186453650947e-2 * gammabb * c8)  / 0.804;
            const double c10 = 1 - 0.804 * std::expm1(c9);
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c6 : 0.) + (rhob >= eps ? -0.9305257363491 * c7 * c10 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c11 = c1 - 1;
            const double c12 = c1 * std::pow(rhoa, c11);
            const double c13 = std::exp(c5);
            const double c14 = c3 - 1;
            const double c15 = c3 * std::pow(rhoa, c14);
            const double c16 =  - ( 0.3612186453650947e-2 * gammaaa * c15)  / 0.804;
            const double c17 = c13 * c16;
            const double c18 =  - 0.804 * c17;
            const double c19 = c1 * std::pow(rhob, c11);
            const double c20 = std::exp(c9);
            const double c21 = c3 * std::pow(rhob, c14);
            const double c22 =  - ( 0.3612186453650947e-2 * gammabb * c21)  / 0.804;
            const double c23 = c20 * c22;
            const double c24 =  - 0.804 * c23;
            const double c25 =  - ( 0.3612186453650947e-2 * c4)  / 0.804;
            const double c26 = c13 * c25;
            const double c27 =  - 0.804 * c26;
            const double c28 =  - ( 0.3612186453650947e-2 * c8)  / 0.804;
            const double c29 = c20 * c28;
            const double c30 =  - 0.804 * c29;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c6 * c12 + c2 * c18)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c10 * c19 + c7 * c24)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c27 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c7 * c30 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c31 = c11 - 1;
            const double c32 = c1 * c11 * std::pow(rhoa, c31);
            const double c33 = c14 - 1;
            const double c34 = c3 * c14 * std::pow(rhoa, c33);
            const double c35 =  - ( 0.3612186453650947e-2 * gammaaa * c34)  / 0.804;
            const double c36 = c16 * c17 + c13 * c35;
            const double c37 =  - 0.804 * c36;
            const double c38 =  - ( 0.3612186453650947e-2 * c15)  / 0.804;
            const double c39 = c16 * c26 + c13 * c38;
            const double c40 =  - 0.804 * c39;
            const double c41 = c1 * c11 * std::pow(rhob, c31);
            const double c42 = c3 * c14 * std::pow(rhob, c33);
            const double c43 =  - ( 0.3612186453650947e-2 * gammabb * c42)  / 0.804;
            const double c44 = c22 * c23 + c20 * c43;
            const double c45 =  - 0.804 * c44;
            const double c46 =  - ( 0.3612186453650947e-2 * c21)  / 0.804;
            const double c47 = c22 * c29 + c20 * c46;
            const double c48 =  - 0.804 * c47;
            const double c49 = c25 * c26;
            const double c50 =  - 0.804 * c49;
            const double c51 = c28 * c29;
            const double c52 =  - 0.804 * c51;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c12 * c18 + c6 * c32 + c18 * c12 + c2 * c37)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c12 * c27 + c2 * c40)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c19 * c24 + c10 * c41 + c24 * c19 + c7 * c45)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c19 * c30 + c7 * c48)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * c50 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c7 * c52 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c53 = c18 * c32;
            const double c54 = c12 * c37;
            const double c55 = c31 - 1;
            const double c56 = c33 - 1;
            const double c57 = c12 * c40;
            const double c58 = c24 * c41;
            const double c59 = c19 * c45;
            const double c60 = c19 * c48;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.9305257363491 * ( c53 + c54 + c32 * c18 + c6 * c1 * c11 * c31 * std::pow(rhoa, c55) + c54 + c53 + c37 * c12 + c2 * (  - 0.804 * ( c17 * c35 + c16 * c36 + c35 * c17 + c13 * (  - ( 0.3612186453650947e-2 * gammaaa * c3 * c14 * c33 * std::pow(rhoa, c56))  / 0.804) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.9305257363491 * ( c57 + c32 * c27 + c57 + c2 * (  - 0.804 * ( c17 * c38 + c16 * c39 + c35 * c26 + c13 * (  - ( 0.3612186453650947e-2 * c34)  / 0.804) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.9305257363491 * ( c12 * c50 + c2 * (  - 0.804 * ( c26 * c38 + c16 * c49 + c38 * c26) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.9305257363491 * ( c58 + c59 + c41 * c24 + c10 * c1 * c11 * c31 * std::pow(rhob, c55) + c59 + c58 + c45 * c19 + c7 * (  - 0.804 * ( c23 * c43 + c22 * c44 + c43 * c23 + c20 * (  - ( 0.3612186453650947e-2 * gammabb * c3 * c14 * c33 * std::pow(rhob, c56))  / 0.804) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.9305257363491 * ( c60 + c41 * c30 + c60 + c7 * (  - 0.804 * ( c23 * c46 + c22 * c47 + c43 * c29 + c20 * (  - ( 0.3612186453650947e-2 * c42)  / 0.804) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.9305257363491 * ( c19 * c52 + c7 * (  - 0.804 * ( c29 * c46 + c22 * c51 + c46 * c29) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * (  - 0.804 * c25 * c49)  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.9305257363491 * c7 * (  - 0.804 * c28 * c51)  : 0.);


            return result;
        }
    }
}

