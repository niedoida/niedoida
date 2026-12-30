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
        XCFunctionalData m05_2x_x_functional(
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
            const double c4 = 0.0036121864536509472266 * c3 + 0.804;
            const double c5 = std::pow(c4, -1);
            const double c6 = 0.0029041979087353615702 * c3 * c5 + 1.;
            const double c7 = std::pow(rhoa, -1.66666666666666666666);
            const double c8 = taua * c7;
            const double c9 = 4.55779987234559713728 - c8;
            const double c10 = c8 + 4.55779987234559713728;
            const double c11 = std::pow(c10, -1);
            const double c12 = c9 * c11;
            const double c13 = horner(c12, 1, -0.56833, -1.30057, 5.5007, 9.06402, -32.21075, -23.73298, 70.22996, 29.88614, -60.25778, -13.22205, 15.23694);
            const double c14 = 0.44 * c6 * c13;
            const double c15 = std::pow(rhob, 1.33333333333333333333);
            const double c16 = std::pow(rhob, -2.66666666666666666666);
            const double c17 = gammabb * c16;
            const double c18 = 0.0036121864536509472266 * c17 + 0.804;
            const double c19 = std::pow(c18, -1);
            const double c20 = 0.0029041979087353615702 * c17 * c19 + 1.;
            const double c21 = std::pow(rhob, -1.66666666666666666666);
            const double c22 = taub * c21;
            const double c23 = 4.55779987234559713728 - c22;
            const double c24 = c22 + 4.55779987234559713728;
            const double c25 = std::pow(c24, -1);
            const double c26 = c23 * c25;
            const double c27 = horner(c26, 1, -0.56833, -1.30057, 5.5007, 9.06402, -32.21075, -23.73298, 70.22996, 29.88614, -60.25778, -13.22205, 15.23694);
            const double c28 = 0.44 * c20 * c27;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c14 : 0.) + (rhob >= eps ? -0.930525736349100025 * c15 * c28 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c29 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c30 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c31 = gammaaa * c30;
            const double c32 = std::pow(c4, -2);
            const double c33 = 0.0036121864536509472266 * c31;
            const double c34 =  - c32 * c33;
            const double c35 = 0.0029041979087353615702 * ( c5 * c31 + c3 * c34) ;
            const double c36 = horner(c12, -0.56833, -2.60114, 16.5021, 36.25608, -161.05375, -142.39788, 491.60972, 239.08912, -542.32002, -132.2205, 167.60634);
            const double c37 = -1.66666666666666666666 * c2;
            const double c38 = taua * c37;
            const double c39 =  - c38;
            const double c40 = std::pow(c10, -2);
            const double c41 =  - c40 * c38;
            const double c42 = c11 * c39 + c9 * c41;
            const double c43 = c36 * c42;
            const double c44 = 0.44 * ( c13 * c35 + c6 * c43) ;
            const double c45 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c46 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c47 = gammabb * c46;
            const double c48 = std::pow(c18, -2);
            const double c49 = 0.0036121864536509472266 * c47;
            const double c50 =  - c48 * c49;
            const double c51 = 0.0029041979087353615702 * ( c19 * c47 + c17 * c50) ;
            const double c52 = horner(c26, -0.56833, -2.60114, 16.5021, 36.25608, -161.05375, -142.39788, 491.60972, 239.08912, -542.32002, -132.2205, 167.60634);
            const double c53 = -1.66666666666666666666 * c16;
            const double c54 = taub * c53;
            const double c55 =  - c54;
            const double c56 = std::pow(c24, -2);
            const double c57 =  - c56 * c54;
            const double c58 = c25 * c55 + c23 * c57;
            const double c59 = c52 * c58;
            const double c60 = 0.44 * ( c27 * c51 + c20 * c59) ;
            const double c61 = 0.0036121864536509472266 * c2;
            const double c62 =  - c32 * c61;
            const double c63 = 0.0029041979087353615702 * ( c5 * c2 + c3 * c62) ;
            const double c64 = 0.44 * c13 * c63;
            const double c65 = 0.0036121864536509472266 * c16;
            const double c66 =  - c48 * c65;
            const double c67 = 0.0029041979087353615702 * ( c19 * c16 + c17 * c66) ;
            const double c68 = 0.44 * c27 * c67;
            const double c69 =  - c7;
            const double c70 =  - c40 * c7;
            const double c71 = c11 * c69 + c9 * c70;
            const double c72 = c36 * c71;
            const double c73 = 0.44 * c6 * c72;
            const double c74 =  - c21;
            const double c75 =  - c56 * c21;
            const double c76 = c25 * c74 + c23 * c75;
            const double c77 = c52 * c76;
            const double c78 = 0.44 * c20 * c77;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c14 * c29 + c1 * c44)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c28 * c45 + c15 * c60)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c64 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c15 * c68 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c73 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c15 * c78 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c79 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c80 = std::pow(c4, -3);
            const double c81 = horner(c12, -2.60114, 33.0042, 108.76824, -644.215, -711.9894, 2949.65832, 1673.62384, -4338.56016, -1189.9845, 1676.0634);
            const double c82 = taua * -1.66666666666666666666 * c30;
            const double c83 = std::pow(c10, -3);
            const double c84 = -2. * c80 * c61;
            const double c85 = c81 * c71;
            const double c86 = -2. * c83 * c7;
            const double c87 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c88 = std::pow(c18, -3);
            const double c89 = horner(c26, -2.60114, 33.0042, 108.76824, -644.215, -711.9894, 2949.65832, 1673.62384, -4338.56016, -1189.9845, 1676.0634);
            const double c90 = taub * -1.66666666666666666666 * c46;
            const double c91 = std::pow(c24, -3);
            const double c92 = -2. * c88 * c65;
            const double c93 = c89 * c76;
            const double c94 = -2. * c91 * c21;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c29 * c44 + c14 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c44 * c29 + c1 * 0.44 * ( c35 * c43 + c13 * 0.0029041979087353615702 * ( c31 * c34 + c5 * c79 + c34 * c31 + c3 * (  - ( c33 * -2. * c80 * c33 + c32 * 0.0036121864536509472266 * c79) ) )  + c43 * c35 + c6 * ( c42 * c81 * c42 + c36 * ( c39 * c41 + c11 * (  - c82)  + c41 * c39 + c9 * (  - ( c38 * -2. * c83 * c38 + c40 * c82) ) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c29 * c64 + c1 * 0.44 * ( c13 * 0.0029041979087353615702 * ( c31 * c62 + c5 * c30 + c34 * c2 + c3 * (  - ( c33 * c84 + c32 * 0.0036121864536509472266 * c30) ) )  + c43 * c63) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c29 * c73 + c1 * 0.44 * ( c35 * c72 + c6 * ( c42 * c85 + c36 * ( c39 * c70 + c11 * (  - c37)  + c41 * c69 + c9 * (  - ( c38 * c86 + c40 * c37) ) ) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c45 * c60 + c28 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c60 * c45 + c15 * 0.44 * ( c51 * c59 + c27 * 0.0029041979087353615702 * ( c47 * c50 + c19 * c87 + c50 * c47 + c17 * (  - ( c49 * -2. * c88 * c49 + c48 * 0.0036121864536509472266 * c87) ) )  + c59 * c51 + c20 * ( c58 * c89 * c58 + c52 * ( c55 * c57 + c25 * (  - c90)  + c57 * c55 + c23 * (  - ( c54 * -2. * c91 * c54 + c56 * c90) ) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c45 * c68 + c15 * 0.44 * ( c27 * 0.0029041979087353615702 * ( c47 * c66 + c19 * c46 + c50 * c16 + c17 * (  - ( c49 * c92 + c48 * 0.0036121864536509472266 * c46) ) )  + c59 * c67) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c45 * c78 + c15 * 0.44 * ( c51 * c77 + c20 * ( c58 * c93 + c52 * ( c55 * c75 + c25 * (  - c53)  + c57 * c74 + c23 * (  - ( c54 * c94 + c56 * c53) ) ) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.44 * c13 * 0.0029041979087353615702 * ( c2 * c62 + c62 * c2 + c3 * (  - c61 * c84) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.44 * c63 * c72 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c15 * 0.44 * c27 * 0.0029041979087353615702 * ( c16 * c66 + c66 * c16 + c17 * (  - c65 * c92) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c15 * 0.44 * c67 * c77 : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.44 * c6 * ( c71 * c85 + c36 * ( c69 * c70 + c70 * c69 + c9 * (  - c7 * c86) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c15 * 0.44 * c20 * ( c76 * c93 + c52 * ( c74 * c75 + c75 * c74 + c23 * (  - c21 * c94) ) )  : 0.);


            return result;
        }
    }
}

