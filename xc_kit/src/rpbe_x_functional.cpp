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

            const double c1 = std::pow(rhoa, 1.33333333333333333333);
            const double c2 = std::pow(rhoa, -2.66666666666666666666);
            const double c3 =  - 0.0044927692209588895853 * gammaaa * c2;
            const double c4 = 1. - 0.804 * std::expm1(c3);
            const double c5 = std::pow(rhob, 1.33333333333333333333);
            const double c6 = std::pow(rhob, -2.66666666666666666666);
            const double c7 =  - 0.0044927692209588895853 * gammabb * c6;
            const double c8 = 1. - 0.804 * std::expm1(c7);
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c4 : 0.) + (rhob >= eps ? -0.930525736349100025 * c5 * c8 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c9 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c10 = std::exp(c3);
            const double c11 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c12 =  - 0.0044927692209588895853 * gammaaa * c11;
            const double c13 = c10 * c12;
            const double c14 =  - 0.804 * c13;
            const double c15 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c16 = std::exp(c7);
            const double c17 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c18 =  - 0.0044927692209588895853 * gammabb * c17;
            const double c19 = c16 * c18;
            const double c20 =  - 0.804 * c19;
            const double c21 =  - 0.0044927692209588895853 * c2;
            const double c22 = c10 * c21;
            const double c23 =  - 0.804 * c22;
            const double c24 =  - 0.0044927692209588895853 * c6;
            const double c25 = c16 * c24;
            const double c26 =  - 0.804 * c25;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c4 * c9 + c1 * c14)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c8 * c15 + c5 * c20)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c23 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c5 * c26 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c27 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c28 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c29 =  - 0.0044927692209588895853 * gammaaa * c28;
            const double c30 = c12 * c13 + c10 * c29;
            const double c31 =  - 0.804 * c30;
            const double c32 =  - 0.0044927692209588895853 * c11;
            const double c33 = c12 * c22 + c10 * c32;
            const double c34 =  - 0.804 * c33;
            const double c35 = 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c36 = -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c37 =  - 0.0044927692209588895853 * gammabb * c36;
            const double c38 = c18 * c19 + c16 * c37;
            const double c39 =  - 0.804 * c38;
            const double c40 =  - 0.0044927692209588895853 * c17;
            const double c41 = c18 * c25 + c16 * c40;
            const double c42 =  - 0.804 * c41;
            const double c43 = c21 * c22;
            const double c44 =  - 0.804 * c43;
            const double c45 = c24 * c25;
            const double c46 =  - 0.804 * c45;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c9 * c14 + c4 * c27 + c14 * c9 + c1 * c31)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c9 * c23 + c1 * c34)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c15 * c20 + c8 * c35 + c20 * c15 + c5 * c39)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c15 * c26 + c5 * c42)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c44 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c5 * c46 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c47 = c14 * c27;
            const double c48 = c9 * c31;
            const double c49 = c9 * c34;
            const double c50 = c20 * c35;
            const double c51 = c15 * c39;
            const double c52 = c15 * c42;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.930525736349100025 * ( c47 + c48 + c27 * c14 + c4 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666) + c48 + c47 + c31 * c9 + c1 * (  - 0.804 * ( c13 * c29 + c12 * c30 + c29 * c13 + c10 * (  - 0.0044927692209588895853 * gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhoa, -5.66666666666666666666)) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.930525736349100025 * ( c49 + c27 * c23 + c49 + c1 * (  - 0.804 * ( c13 * c32 + c12 * c33 + c29 * c22 + c10 * (  - 0.0044927692209588895853 * c28) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.930525736349100025 * ( c9 * c44 + c1 * (  - 0.804 * ( c22 * c32 + c12 * c43 + c32 * c22) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.930525736349100025 * ( c50 + c51 + c35 * c20 + c8 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666) + c51 + c50 + c39 * c15 + c5 * (  - 0.804 * ( c19 * c37 + c18 * c38 + c37 * c19 + c16 * (  - 0.0044927692209588895853 * gammabb * -2.66666666666666666666 * -3.66666666666666666666 * -4.66666666666666666666 * std::pow(rhob, -5.66666666666666666666)) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.930525736349100025 * ( c52 + c35 * c26 + c52 + c5 * (  - 0.804 * ( c19 * c40 + c18 * c41 + c37 * c25 + c16 * (  - 0.0044927692209588895853 * c36) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.930525736349100025 * ( c15 * c46 + c5 * (  - 0.804 * ( c25 * c40 + c18 * c45 + c40 * c25) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * (  - 0.804 * c21 * c43)  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.930525736349100025 * c5 * (  - 0.804 * c24 * c45)  : 0.);


            return result;
        }
    }
}

