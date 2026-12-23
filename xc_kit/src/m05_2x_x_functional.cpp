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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = -8. / 3.;
            const double c4 = std::pow(rhoa, c3);
            const double c5 = gammaaa * c4;
            const double c6 = 0.3612186453650947e-2 * c5 + 0.804;
            const double c7 = std::pow(c6, -1);
            const double c8 = 0.2904197908735361e-2 * c5 * c7 + 1;
            const double c9 = -5. / 3.;
            const double c10 = std::pow(rhoa, c9);
            const double c11 = taua * c10;
            const double c12 = 4.5577998723455969 - c11;
            const double c13 = c11 + 4.5577998723455969;
            const double c14 = std::pow(c13, -1);
            const double c15 = c12 * c14;
            const double c16 = horner(c15, 1, -0.56833, -1.30057, 5.5007, 9.06402, -0.3221075e2, -0.2373298e2, 70.22996, 29.88614, -0.6025778e2, -0.1322205e2, 15.23694);
            const double c17 = 0.44 * c8 * c16;
            const double c18 = std::pow(rhob, c1);
            const double c19 = std::pow(rhob, c3);
            const double c20 = gammabb * c19;
            const double c21 = 0.3612186453650947e-2 * c20 + 0.804;
            const double c22 = std::pow(c21, -1);
            const double c23 = 0.2904197908735361e-2 * c20 * c22 + 1;
            const double c24 = std::pow(rhob, c9);
            const double c25 = taub * c24;
            const double c26 = 4.5577998723455969 - c25;
            const double c27 = c25 + 4.5577998723455969;
            const double c28 = std::pow(c27, -1);
            const double c29 = c26 * c28;
            const double c30 = horner(c29, 1, -0.56833, -1.30057, 5.5007, 9.06402, -0.3221075e2, -0.2373298e2, 70.22996, 29.88614, -0.6025778e2, -0.1322205e2, 15.23694);
            const double c31 = 0.44 * c23 * c30;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c17 : 0.) + (rhob >= eps ? -0.9305257363491 * c18 * c31 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c32 = c1 - 1;
            const double c33 = c1 * std::pow(rhoa, c32);
            const double c34 = c3 - 1;
            const double c35 = c3 * std::pow(rhoa, c34);
            const double c36 = gammaaa * c35;
            const double c37 = std::pow(c6, -2);
            const double c38 = 0.3612186453650947e-2 * c36;
            const double c39 =  - c37 * c38;
            const double c40 = 0.2904197908735361e-2 * ( c7 * c36 + c5 * c39) ;
            const double c41 = horner(c15, -0.56833, -2.60114, 0.165021e2, 0.3625608e2, -0.16105375e3, -0.14239788e3, 0.49160972e3, 0.23908912e3, -0.54232002e3, -0.1322205e3, 0.16760634e3);
            const double c42 = c9 - 1;
            const double c43 = c9 * std::pow(rhoa, c42);
            const double c44 = taua * c43;
            const double c45 =  - c44;
            const double c46 = std::pow(c13, -2);
            const double c47 =  - c46 * c44;
            const double c48 = c14 * c45 + c12 * c47;
            const double c49 = c41 * c48;
            const double c50 = 0.44 * ( c16 * c40 + c8 * c49) ;
            const double c51 = c1 * std::pow(rhob, c32);
            const double c52 = c3 * std::pow(rhob, c34);
            const double c53 = gammabb * c52;
            const double c54 = std::pow(c21, -2);
            const double c55 = 0.3612186453650947e-2 * c53;
            const double c56 =  - c54 * c55;
            const double c57 = 0.2904197908735361e-2 * ( c22 * c53 + c20 * c56) ;
            const double c58 = horner(c29, -0.56833, -2.60114, 0.165021e2, 0.3625608e2, -0.16105375e3, -0.14239788e3, 0.49160972e3, 0.23908912e3, -0.54232002e3, -0.1322205e3, 0.16760634e3);
            const double c59 = c9 * std::pow(rhob, c42);
            const double c60 = taub * c59;
            const double c61 =  - c60;
            const double c62 = std::pow(c27, -2);
            const double c63 =  - c62 * c60;
            const double c64 = c28 * c61 + c26 * c63;
            const double c65 = c58 * c64;
            const double c66 = 0.44 * ( c30 * c57 + c23 * c65) ;
            const double c67 = 0.3612186453650947e-2 * c4;
            const double c68 =  - c37 * c67;
            const double c69 = 0.2904197908735361e-2 * ( c7 * c4 + c5 * c68) ;
            const double c70 = 0.44 * c16 * c69;
            const double c71 = 0.3612186453650947e-2 * c19;
            const double c72 =  - c54 * c71;
            const double c73 = 0.2904197908735361e-2 * ( c22 * c19 + c20 * c72) ;
            const double c74 = 0.44 * c30 * c73;
            const double c75 =  - c10;
            const double c76 =  - c46 * c10;
            const double c77 = c14 * c75 + c12 * c76;
            const double c78 = c41 * c77;
            const double c79 = 0.44 * c8 * c78;
            const double c80 =  - c24;
            const double c81 =  - c62 * c24;
            const double c82 = c28 * c80 + c26 * c81;
            const double c83 = c58 * c82;
            const double c84 = 0.44 * c23 * c83;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c17 * c33 + c2 * c50)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c31 * c51 + c18 * c66)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c70 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c18 * c74 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c79 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c18 * c84 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c85 = c32 - 1;
            const double c86 = c34 - 1;
            const double c87 = gammaaa * c3 * c34 * std::pow(rhoa, c86);
            const double c88 = std::pow(c6, -3);
            const double c89 = horner(c15, -2.60114, 0.330042e2, 0.10876824e3, -0.644215e3, -0.7119894e3, 0.294965832e4, 0.167362384e4, -0.433856016e4, -0.11899845e4, 0.16760634e4);
            const double c90 = c42 - 1;
            const double c91 = taua * c9 * c42 * std::pow(rhoa, c90);
            const double c92 = std::pow(c13, -3);
            const double c93 = -2 * c88 * c67;
            const double c94 = c89 * c77;
            const double c95 = -2 * c92 * c10;
            const double c96 = gammabb * c3 * c34 * std::pow(rhob, c86);
            const double c97 = std::pow(c21, -3);
            const double c98 = horner(c29, -2.60114, 0.330042e2, 0.10876824e3, -0.644215e3, -0.7119894e3, 0.294965832e4, 0.167362384e4, -0.433856016e4, -0.11899845e4, 0.16760634e4);
            const double c99 = taub * c9 * c42 * std::pow(rhob, c90);
            const double c100 = std::pow(c27, -3);
            const double c101 = -2 * c97 * c71;
            const double c102 = c98 * c82;
            const double c103 = -2 * c100 * c24;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c33 * c50 + c17 * c1 * c32 * std::pow(rhoa, c85) + c50 * c33 + c2 * 0.44 * ( c40 * c49 + c16 * 0.2904197908735361e-2 * ( c36 * c39 + c7 * c87 + c39 * c36 + c5 * (  - ( c38 * -2 * c88 * c38 + c37 * 0.3612186453650947e-2 * c87) ) )  + c49 * c40 + c8 * ( c48 * c89 * c48 + c41 * ( c45 * c47 + c14 * (  - c91)  + c47 * c45 + c12 * (  - ( c44 * -2 * c92 * c44 + c46 * c91) ) ) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c33 * c70 + c2 * 0.44 * ( c16 * 0.2904197908735361e-2 * ( c36 * c68 + c7 * c35 + c39 * c4 + c5 * (  - ( c38 * c93 + c37 * 0.3612186453650947e-2 * c35) ) )  + c49 * c69) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c33 * c79 + c2 * 0.44 * ( c40 * c78 + c8 * ( c48 * c94 + c41 * ( c45 * c76 + c14 * (  - c43)  + c47 * c75 + c12 * (  - ( c44 * c95 + c46 * c43) ) ) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c51 * c66 + c31 * c1 * c32 * std::pow(rhob, c85) + c66 * c51 + c18 * 0.44 * ( c57 * c65 + c30 * 0.2904197908735361e-2 * ( c53 * c56 + c22 * c96 + c56 * c53 + c20 * (  - ( c55 * -2 * c97 * c55 + c54 * 0.3612186453650947e-2 * c96) ) )  + c65 * c57 + c23 * ( c64 * c98 * c64 + c58 * ( c61 * c63 + c28 * (  - c99)  + c63 * c61 + c26 * (  - ( c60 * -2 * c100 * c60 + c62 * c99) ) ) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c51 * c74 + c18 * 0.44 * ( c30 * 0.2904197908735361e-2 * ( c53 * c72 + c22 * c52 + c56 * c19 + c20 * (  - ( c55 * c101 + c54 * 0.3612186453650947e-2 * c52) ) )  + c65 * c73) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c51 * c84 + c18 * 0.44 * ( c57 * c83 + c23 * ( c64 * c102 + c58 * ( c61 * c81 + c28 * (  - c59)  + c63 * c80 + c26 * (  - ( c60 * c103 + c62 * c59) ) ) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * 0.44 * c16 * 0.2904197908735361e-2 * ( c4 * c68 + c68 * c4 + c5 * (  - c67 * c93) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * 0.44 * c69 * c78 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c18 * 0.44 * c30 * 0.2904197908735361e-2 * ( c19 * c72 + c72 * c19 + c20 * (  - c71 * c101) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c18 * 0.44 * c73 * c83 : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * 0.44 * c8 * ( c77 * c94 + c41 * ( c75 * c76 + c76 * c75 + c12 * (  - c10 * c95) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c18 * 0.44 * c23 * ( c82 * c102 + c58 * ( c80 * c81 + c81 * c80 + c26 * (  - c24 * c103) ) )  : 0.);


            return result;
        }
    }
}

