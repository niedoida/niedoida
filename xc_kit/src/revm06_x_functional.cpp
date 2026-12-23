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
        XCFunctionalData revm06_x_functional(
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
            const double c16 = horner(c15, 0.6511394014, -0.1214497763, -0.1367041135, 0.3987218551, 0.6056741356, -2.379738662, -1.492098351, 3.03147342, 0.5149637108, 2.633751911, 0.9886749252, -4.243714128);
            const double c17 = c11 - 4.5577998723455969;
            const double c18 = 0.00186726 * ( c5 + 2 * c17)  + 1;
            const double c19 = std::pow(c18, -2);
            const double c20 = c8 * c16 + -0.0552394014 * std::pow(c18, -1) - 0.007565262466 * c17 * c19;
            const double c21 = std::pow(rhob, c1);
            const double c22 = std::pow(rhob, c3);
            const double c23 = gammabb * c22;
            const double c24 = 0.3612186453650947e-2 * c23 + 0.804;
            const double c25 = std::pow(c24, -1);
            const double c26 = 0.2904197908735361e-2 * c23 * c25 + 1;
            const double c27 = std::pow(rhob, c9);
            const double c28 = taub * c27;
            const double c29 = 4.5577998723455969 - c28;
            const double c30 = c28 + 4.5577998723455969;
            const double c31 = std::pow(c30, -1);
            const double c32 = c29 * c31;
            const double c33 = horner(c32, 0.6511394014, -0.1214497763, -0.1367041135, 0.3987218551, 0.6056741356, -2.379738662, -1.492098351, 3.03147342, 0.5149637108, 2.633751911, 0.9886749252, -4.243714128);
            const double c34 = c28 - 4.5577998723455969;
            const double c35 = 0.00186726 * ( c23 + 2 * c34)  + 1;
            const double c36 = std::pow(c35, -2);
            const double c37 = c26 * c33 + -0.0552394014 * std::pow(c35, -1) - 0.007565262466 * c34 * c36;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c20 : 0.) + (rhob >= eps ? -0.9305257363491 * c21 * c37 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c38 = c1 - 1;
            const double c39 = c1 * std::pow(rhoa, c38);
            const double c40 = c3 - 1;
            const double c41 = c3 * std::pow(rhoa, c40);
            const double c42 = gammaaa * c41;
            const double c43 = std::pow(c6, -2);
            const double c44 = 0.3612186453650947e-2 * c42;
            const double c45 =  - c43 * c44;
            const double c46 = 0.2904197908735361e-2 * ( c7 * c42 + c5 * c45) ;
            const double c47 = horner(c15, -0.1214497763, -0.273408227, 1.1961655653, 2.4226965424, -0.1189869331e2, -8.952590106, 0.2122031394e2, 4.1197096864, 0.23703767199e2, 9.886749252, -0.46680855408e2);
            const double c48 = c9 - 1;
            const double c49 = c9 * std::pow(rhoa, c48);
            const double c50 = taua * c49;
            const double c51 =  - c50;
            const double c52 = std::pow(c13, -2);
            const double c53 =  - c52 * c50;
            const double c54 = c14 * c51 + c12 * c53;
            const double c55 = c47 * c54;
            const double c56 = 0.00186726 * ( c42 + 2 * c50) ;
            const double c57 = std::pow(c18, -3);
            const double c58 = -2 * c57 * c56;
            const double c59 = c16 * c46 + c8 * c55 + -0.0552394014 * (  - c19 * c56)  - 0.007565262466 * ( c19 * c50 + c17 * c58) ;
            const double c60 = c1 * std::pow(rhob, c38);
            const double c61 = c3 * std::pow(rhob, c40);
            const double c62 = gammabb * c61;
            const double c63 = std::pow(c24, -2);
            const double c64 = 0.3612186453650947e-2 * c62;
            const double c65 =  - c63 * c64;
            const double c66 = 0.2904197908735361e-2 * ( c25 * c62 + c23 * c65) ;
            const double c67 = horner(c32, -0.1214497763, -0.273408227, 1.1961655653, 2.4226965424, -0.1189869331e2, -8.952590106, 0.2122031394e2, 4.1197096864, 0.23703767199e2, 9.886749252, -0.46680855408e2);
            const double c68 = c9 * std::pow(rhob, c48);
            const double c69 = taub * c68;
            const double c70 =  - c69;
            const double c71 = std::pow(c30, -2);
            const double c72 =  - c71 * c69;
            const double c73 = c31 * c70 + c29 * c72;
            const double c74 = c67 * c73;
            const double c75 = 0.00186726 * ( c62 + 2 * c69) ;
            const double c76 = std::pow(c35, -3);
            const double c77 = -2 * c76 * c75;
            const double c78 = c33 * c66 + c26 * c74 + -0.0552394014 * (  - c36 * c75)  - 0.007565262466 * ( c36 * c69 + c34 * c77) ;
            const double c79 = 0.3612186453650947e-2 * c4;
            const double c80 =  - c43 * c79;
            const double c81 = 0.2904197908735361e-2 * ( c7 * c4 + c5 * c80) ;
            const double c82 = 0.00186726 * c4;
            const double c83 = -2 * c57 * c82;
            const double c84 = c16 * c81 + -0.0552394014 * (  - c19 * c82)  - 0.007565262466 * c17 * c83;
            const double c85 = 0.3612186453650947e-2 * c22;
            const double c86 =  - c63 * c85;
            const double c87 = 0.2904197908735361e-2 * ( c25 * c22 + c23 * c86) ;
            const double c88 = 0.00186726 * c22;
            const double c89 = -2 * c76 * c88;
            const double c90 = c33 * c87 + -0.0552394014 * (  - c36 * c88)  - 0.007565262466 * c34 * c89;
            const double c91 =  - c10;
            const double c92 =  - c52 * c10;
            const double c93 = c14 * c91 + c12 * c92;
            const double c94 = c47 * c93;
            const double c95 = 0.00186726 * 2 * c10;
            const double c96 = -2 * c57 * c95;
            const double c97 = c8 * c94 + -0.0552394014 * (  - c19 * c95)  - 0.007565262466 * ( c19 * c10 + c17 * c96) ;
            const double c98 =  - c27;
            const double c99 =  - c71 * c27;
            const double c100 = c31 * c98 + c29 * c99;
            const double c101 = c67 * c100;
            const double c102 = 0.00186726 * 2 * c27;
            const double c103 = -2 * c76 * c102;
            const double c104 = c26 * c101 + -0.0552394014 * (  - c36 * c102)  - 0.007565262466 * ( c36 * c27 + c34 * c103) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c20 * c39 + c2 * c59)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c37 * c60 + c21 * c78)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c84 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c21 * c90 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c97 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c21 * c104 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c105 = c38 - 1;
            const double c106 = c40 - 1;
            const double c107 = gammaaa * c3 * c40 * std::pow(rhoa, c106);
            const double c108 = std::pow(c6, -3);
            const double c109 = horner(c15, -0.273408227, 2.3923311306, 7.2680896272, -0.4759477324e2, -0.4476295053e2, 0.12732188364e3, 0.288379678048e2, 0.189630137592e3, 0.88980743268e2, -0.46680855408e3);
            const double c110 = c48 - 1;
            const double c111 = taua * c9 * c48 * std::pow(rhoa, c110);
            const double c112 = std::pow(c13, -3);
            const double c113 = 0.00186726 * ( c107 + 2 * c111) ;
            const double c114 = std::pow(c18, -4);
            const double c115 = -2 * c108 * c79;
            const double c116 = 0.00186726 * c41;
            const double c117 = -3 * c114 * c82;
            const double c118 = c109 * c93;
            const double c119 = -2 * c112 * c10;
            const double c120 = 0.00186726 * 2 * c49;
            const double c121 = -3 * c114 * c95;
            const double c122 = gammabb * c3 * c40 * std::pow(rhob, c106);
            const double c123 = std::pow(c24, -3);
            const double c124 = horner(c32, -0.273408227, 2.3923311306, 7.2680896272, -0.4759477324e2, -0.4476295053e2, 0.12732188364e3, 0.288379678048e2, 0.189630137592e3, 0.88980743268e2, -0.46680855408e3);
            const double c125 = taub * c9 * c48 * std::pow(rhob, c110);
            const double c126 = std::pow(c30, -3);
            const double c127 = 0.00186726 * ( c122 + 2 * c125) ;
            const double c128 = std::pow(c35, -4);
            const double c129 = -2 * c123 * c85;
            const double c130 = 0.00186726 * c61;
            const double c131 = -3 * c128 * c88;
            const double c132 = c124 * c100;
            const double c133 = -2 * c126 * c27;
            const double c134 = 0.00186726 * 2 * c68;
            const double c135 = -3 * c128 * c102;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c39 * c59 + c20 * c1 * c38 * std::pow(rhoa, c105) + c59 * c39 + c2 * ( c46 * c55 + c16 * 0.2904197908735361e-2 * ( c42 * c45 + c7 * c107 + c45 * c42 + c5 * (  - ( c44 * -2 * c108 * c44 + c43 * 0.3612186453650947e-2 * c107) ) )  + c55 * c46 + c8 * ( c54 * c109 * c54 + c47 * ( c51 * c53 + c14 * (  - c111)  + c53 * c51 + c12 * (  - ( c50 * -2 * c112 * c50 + c52 * c111) ) ) )  + -0.0552394014 * (  - ( c56 * c58 + c19 * c113) )  - 0.007565262466 * ( c50 * c58 + c19 * c111 + c58 * c50 + c17 * -2 * ( c56 * -3 * c114 * c56 + c57 * c113) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c39 * c84 + c2 * ( c16 * 0.2904197908735361e-2 * ( c42 * c80 + c7 * c41 + c45 * c4 + c5 * (  - ( c44 * c115 + c43 * 0.3612186453650947e-2 * c41) ) )  + c55 * c81 + -0.0552394014 * (  - ( c56 * c83 + c19 * c116) )  - 0.007565262466 * ( c50 * c83 + c17 * -2 * ( c56 * c117 + c57 * c116) ) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c39 * c97 + c2 * ( c46 * c94 + c8 * ( c54 * c118 + c47 * ( c51 * c92 + c14 * (  - c49)  + c53 * c91 + c12 * (  - ( c50 * c119 + c52 * c49) ) ) )  + -0.0552394014 * (  - ( c56 * c96 + c19 * c120) )  - 0.007565262466 * ( c50 * c96 + c19 * c49 + c58 * c10 + c17 * -2 * ( c56 * c121 + c57 * c120) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c60 * c78 + c37 * c1 * c38 * std::pow(rhob, c105) + c78 * c60 + c21 * ( c66 * c74 + c33 * 0.2904197908735361e-2 * ( c62 * c65 + c25 * c122 + c65 * c62 + c23 * (  - ( c64 * -2 * c123 * c64 + c63 * 0.3612186453650947e-2 * c122) ) )  + c74 * c66 + c26 * ( c73 * c124 * c73 + c67 * ( c70 * c72 + c31 * (  - c125)  + c72 * c70 + c29 * (  - ( c69 * -2 * c126 * c69 + c71 * c125) ) ) )  + -0.0552394014 * (  - ( c75 * c77 + c36 * c127) )  - 0.007565262466 * ( c69 * c77 + c36 * c125 + c77 * c69 + c34 * -2 * ( c75 * -3 * c128 * c75 + c76 * c127) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c60 * c90 + c21 * ( c33 * 0.2904197908735361e-2 * ( c62 * c86 + c25 * c61 + c65 * c22 + c23 * (  - ( c64 * c129 + c63 * 0.3612186453650947e-2 * c61) ) )  + c74 * c87 + -0.0552394014 * (  - ( c75 * c89 + c36 * c130) )  - 0.007565262466 * ( c69 * c89 + c34 * -2 * ( c75 * c131 + c76 * c130) ) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c60 * c104 + c21 * ( c66 * c101 + c26 * ( c73 * c132 + c67 * ( c70 * c99 + c31 * (  - c68)  + c72 * c98 + c29 * (  - ( c69 * c133 + c71 * c68) ) ) )  + -0.0552394014 * (  - ( c75 * c103 + c36 * c134) )  - 0.007565262466 * ( c69 * c103 + c36 * c68 + c77 * c27 + c34 * -2 * ( c75 * c135 + c76 * c134) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( c16 * 0.2904197908735361e-2 * ( c4 * c80 + c80 * c4 + c5 * (  - c79 * c115) )  + -0.0552394014 * (  - c82 * c83)  - 0.007565262466 * c17 * -2 * c82 * c117)  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c81 * c94 + -0.0552394014 * (  - c82 * c96)  - 0.007565262466 * ( c83 * c10 + c17 * -2 * c82 * c121) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c21 * ( c33 * 0.2904197908735361e-2 * ( c22 * c86 + c86 * c22 + c23 * (  - c85 * c129) )  + -0.0552394014 * (  - c88 * c89)  - 0.007565262466 * c34 * -2 * c88 * c131)  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c21 * ( c87 * c101 + -0.0552394014 * (  - c88 * c103)  - 0.007565262466 * ( c89 * c27 + c34 * -2 * c88 * c135) )  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c8 * ( c93 * c118 + c47 * ( c91 * c92 + c92 * c91 + c12 * (  - c10 * c119) ) )  + -0.0552394014 * (  - c95 * c96)  - 0.007565262466 * ( c10 * c96 + c96 * c10 + c17 * -2 * c95 * c121) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c21 * ( c26 * ( c100 * c132 + c67 * ( c98 * c99 + c99 * c98 + c29 * (  - c27 * c133) ) )  + -0.0552394014 * (  - c102 * c103)  - 0.007565262466 * ( c27 * c103 + c103 * c27 + c34 * -2 * c102 * c135) )  : 0.);


            return result;
        }
    }
}

