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

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = -8. / 3.;
            const double c4 = std::pow(rhoa, c3);
            const double c5 = gammaaa * c4;
            const double c6 = 0.2583483331825227e-2 * c5 + 1;
            const double c7 = std::pow(c6, -1);
            const double c8 = c5 * c7;
            const double c9 = 0.1645530784602055e-1 * c8;
            const double c10 = 0.3612104625279972e-2 * c8 - 0.015 * std::pow(c9, 2) + 1;
            const double c11 = std::pow(rhob, c1);
            const double c12 = std::pow(rhob, c3);
            const double c13 = gammabb * c12;
            const double c14 = 0.2583483331825227e-2 * c13 + 1;
            const double c15 = std::pow(c14, -1);
            const double c16 = c13 * c15;
            const double c17 = 0.1645530784602055e-1 * c16;
            const double c18 = 0.3612104625279972e-2 * c16 - 0.015 * std::pow(c17, 2) + 1;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c10 : 0.) + (rhob >= eps ? -0.9305257363491 * c11 * c18 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c19 = c1 - 1;
            const double c20 = c1 * std::pow(rhoa, c19);
            const double c21 = c3 - 1;
            const double c22 = c3 * std::pow(rhoa, c21);
            const double c23 = gammaaa * c22;
            const double c24 = std::pow(c6, -2);
            const double c25 = 0.2583483331825227e-2 * c23;
            const double c26 =  - c24 * c25;
            const double c27 = c7 * c23 + c5 * c26;
            const double c28 = 0.1645530784602055e-1 * c27;
            const double c29 = 0.3612104625279972e-2 * c27 - 0.015 * 2 * c9 * c28;
            const double c30 = c1 * std::pow(rhob, c19);
            const double c31 = c3 * std::pow(rhob, c21);
            const double c32 = gammabb * c31;
            const double c33 = std::pow(c14, -2);
            const double c34 = 0.2583483331825227e-2 * c32;
            const double c35 =  - c33 * c34;
            const double c36 = c15 * c32 + c13 * c35;
            const double c37 = 0.1645530784602055e-1 * c36;
            const double c38 = 0.3612104625279972e-2 * c36 - 0.015 * 2 * c17 * c37;
            const double c39 = 0.2583483331825227e-2 * c4;
            const double c40 =  - c24 * c39;
            const double c41 = c7 * c4 + c5 * c40;
            const double c42 = 0.1645530784602055e-1 * c41;
            const double c43 = 0.3612104625279972e-2 * c41 - 0.015 * 2 * c9 * c42;
            const double c44 = 0.2583483331825227e-2 * c12;
            const double c45 =  - c33 * c44;
            const double c46 = c15 * c12 + c13 * c45;
            const double c47 = 0.1645530784602055e-1 * c46;
            const double c48 = 0.3612104625279972e-2 * c46 - 0.015 * 2 * c17 * c47;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c10 * c20 + c2 * c29)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c18 * c30 + c11 * c38)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c43 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c11 * c48 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c49 = c19 - 1;
            const double c50 = c1 * c19 * std::pow(rhoa, c49);
            const double c51 = c21 - 1;
            const double c52 = c3 * c21 * std::pow(rhoa, c51);
            const double c53 = gammaaa * c52;
            const double c54 = std::pow(c6, -3);
            const double c55 = -2 * c54 * c25;
            const double c56 = 0.2583483331825227e-2 * c53;
            const double c57 =  - ( c25 * c55 + c24 * c56) ;
            const double c58 = c23 * c26 + c7 * c53 + c26 * c23 + c5 * c57;
            const double c59 = 0.1645530784602055e-1 * c58;
            const double c60 = 0.3612104625279972e-2 * c58 - 0.015 * 2 * ( std::pow(c28, 2) + c9 * c59) ;
            const double c61 = -2 * c54 * c39;
            const double c62 = 0.2583483331825227e-2 * c22;
            const double c63 =  - ( c25 * c61 + c24 * c62) ;
            const double c64 = c23 * c40 + c7 * c22 + c26 * c4 + c5 * c63;
            const double c65 = 0.1645530784602055e-1 * c64;
            const double c66 = 0.3612104625279972e-2 * c64 - 0.015 * 2 * ( c28 * c42 + c9 * c65) ;
            const double c67 = c1 * c19 * std::pow(rhob, c49);
            const double c68 = c3 * c21 * std::pow(rhob, c51);
            const double c69 = gammabb * c68;
            const double c70 = std::pow(c14, -3);
            const double c71 = -2 * c70 * c34;
            const double c72 = 0.2583483331825227e-2 * c69;
            const double c73 =  - ( c34 * c71 + c33 * c72) ;
            const double c74 = c32 * c35 + c15 * c69 + c35 * c32 + c13 * c73;
            const double c75 = 0.1645530784602055e-1 * c74;
            const double c76 = 0.3612104625279972e-2 * c74 - 0.015 * 2 * ( std::pow(c37, 2) + c17 * c75) ;
            const double c77 = -2 * c70 * c44;
            const double c78 = 0.2583483331825227e-2 * c31;
            const double c79 =  - ( c34 * c77 + c33 * c78) ;
            const double c80 = c32 * c45 + c15 * c31 + c35 * c12 + c13 * c79;
            const double c81 = 0.1645530784602055e-1 * c80;
            const double c82 = 0.3612104625279972e-2 * c80 - 0.015 * 2 * ( c37 * c47 + c17 * c81) ;
            const double c83 =  - c39 * c61;
            const double c84 = c4 * c40 + c40 * c4 + c5 * c83;
            const double c85 = 0.1645530784602055e-1 * c84;
            const double c86 = 0.3612104625279972e-2 * c84 - 0.015 * 2 * ( std::pow(c42, 2) + c9 * c85) ;
            const double c87 =  - c44 * c77;
            const double c88 = c12 * c45 + c45 * c12 + c13 * c87;
            const double c89 = 0.1645530784602055e-1 * c88;
            const double c90 = 0.3612104625279972e-2 * c88 - 0.015 * 2 * ( std::pow(c47, 2) + c17 * c89) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c20 * c29 + c10 * c50 + c29 * c20 + c2 * c60)  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c20 * c43 + c2 * c66)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c30 * c38 + c18 * c67 + c38 * c30 + c11 * c76)  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c30 * c48 + c11 * c82)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * c86 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c11 * c90 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c91 = c29 * c50;
            const double c92 = c20 * c60;
            const double c93 = c49 - 1;
            const double c94 = c26 * c53;
            const double c95 = c23 * c57;
            const double c96 = c51 - 1;
            const double c97 = gammaaa * c3 * c21 * c51 * std::pow(rhoa, c96);
            const double c98 = std::pow(c6, -4);
            const double c99 = c94 + c95 + c53 * c26 + c7 * c97 + c95 + c94 + c57 * c23 + c5 * (  - ( c55 * c56 + c25 * -2 * ( c25 * -3 * c98 * c25 + c54 * c56)  + c56 * c55 + c24 * 0.2583483331825227e-2 * c97) ) ;
            const double c100 = c20 * c66;
            const double c101 = c26 * c22;
            const double c102 = c23 * c63;
            const double c103 = -3 * c98 * c39;
            const double c104 = c101 + c102 + c53 * c40 + c7 * c52 + c102 + c101 + c57 * c4 + c5 * (  - ( c55 * c62 + c25 * -2 * ( c25 * c103 + c54 * c62)  + c56 * c61 + c24 * 0.2583483331825227e-2 * c52) ) ;
            const double c105 = -2 * c39 * c103;
            const double c106 = c40 * c22 + c23 * c83 + c22 * c40 + c4 * c63 + c63 * c4 + c5 * (  - ( c61 * c62 + c25 * c105 + c62 * c61) ) ;
            const double c107 = c38 * c67;
            const double c108 = c30 * c76;
            const double c109 = c35 * c69;
            const double c110 = c32 * c73;
            const double c111 = gammabb * c3 * c21 * c51 * std::pow(rhob, c96);
            const double c112 = std::pow(c14, -4);
            const double c113 = c109 + c110 + c69 * c35 + c15 * c111 + c110 + c109 + c73 * c32 + c13 * (  - ( c71 * c72 + c34 * -2 * ( c34 * -3 * c112 * c34 + c70 * c72)  + c72 * c71 + c33 * 0.2583483331825227e-2 * c111) ) ;
            const double c114 = c30 * c82;
            const double c115 = c35 * c31;
            const double c116 = c32 * c79;
            const double c117 = -3 * c112 * c44;
            const double c118 = c115 + c116 + c69 * c45 + c15 * c68 + c116 + c115 + c73 * c12 + c13 * (  - ( c71 * c78 + c34 * -2 * ( c34 * c117 + c70 * c78)  + c72 * c77 + c33 * 0.2583483331825227e-2 * c68) ) ;
            const double c119 = -2 * c44 * c117;
            const double c120 = c45 * c31 + c32 * c87 + c31 * c45 + c12 * c79 + c79 * c12 + c13 * (  - ( c77 * c78 + c34 * c119 + c78 * c77) ) ;
            const double c121 = c4 * c83;
            const double c122 = c121 + c121 + c83 * c4 + c5 * (  - c39 * c105) ;
            const double c123 = c12 * c87;
            const double c124 = c123 + c123 + c87 * c12 + c13 * (  - c44 * c119) ;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ? -0.9305257363491 * ( c91 + c92 + c50 * c29 + c10 * c1 * c19 * c49 * std::pow(rhoa, c93) + c92 + c91 + c60 * c20 + c2 * ( 0.3612104625279972e-2 * c99 - 0.015 * 2 * ( 2 * c28 * c59 + c59 * c28 + c9 * 0.1645530784602055e-1 * c99) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ? -0.9305257363491 * ( c100 + c50 * c43 + c100 + c2 * ( 0.3612104625279972e-2 * c104 - 0.015 * 2 * ( 2 * c28 * c65 + c59 * c42 + c9 * 0.1645530784602055e-1 * c104) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ? -0.9305257363491 * ( c20 * c86 + c2 * ( 0.3612104625279972e-2 * c106 - 0.015 * 2 * ( c42 * c65 + c28 * c85 + c65 * c42 + c9 * 0.1645530784602055e-1 * c106) ) )  : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ? -0.9305257363491 * ( c107 + c108 + c67 * c38 + c18 * c1 * c19 * c49 * std::pow(rhob, c93) + c108 + c107 + c76 * c30 + c11 * ( 0.3612104625279972e-2 * c113 - 0.015 * 2 * ( 2 * c37 * c75 + c75 * c37 + c17 * 0.1645530784602055e-1 * c113) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ? -0.9305257363491 * ( c114 + c67 * c48 + c114 + c11 * ( 0.3612104625279972e-2 * c118 - 0.015 * 2 * ( 2 * c37 * c81 + c75 * c47 + c17 * 0.1645530784602055e-1 * c118) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ? -0.9305257363491 * ( c30 * c90 + c11 * ( 0.3612104625279972e-2 * c120 - 0.015 * 2 * ( c47 * c81 + c37 * c89 + c81 * c47 + c17 * 0.1645530784602055e-1 * c120) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( 0.3612104625279972e-2 * c122 - 0.015 * 2 * ( 2 * c42 * c85 + c85 * c42 + c9 * 0.1645530784602055e-1 * c122) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ? -0.9305257363491 * c11 * ( 0.3612104625279972e-2 * c124 - 0.015 * 2 * ( 2 * c47 * c89 + c89 * c47 + c17 * 0.1645530784602055e-1 * c124) )  : 0.);


            return result;
        }
    }
}

