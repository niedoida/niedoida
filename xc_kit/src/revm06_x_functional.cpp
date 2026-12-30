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
            const double c13 = horner(c12, 0.6511394014, -0.1214497763, -0.1367041135, 0.3987218551, 0.6056741356, -2.379738662, -1.492098351, 3.03147342, 0.5149637108, 2.633751911, 0.9886749252, -4.243714128);
            const double c14 = c8 - 4.55779987234559713728;
            const double c15 = 0.00186726 * ( c3 + 2. * c14)  + 1.;
            const double c16 = std::pow(c15, -2);
            const double c17 = c6 * c13 + -0.0552394014 * std::pow(c15, -1) - 0.007565262466 * c14 * c16;
            const double c18 = std::pow(rhob, 1.33333333333333333333);
            const double c19 = std::pow(rhob, -2.66666666666666666666);
            const double c20 = gammabb * c19;
            const double c21 = 0.0036121864536509472266 * c20 + 0.804;
            const double c22 = std::pow(c21, -1);
            const double c23 = 0.0029041979087353615702 * c20 * c22 + 1.;
            const double c24 = std::pow(rhob, -1.66666666666666666666);
            const double c25 = taub * c24;
            const double c26 = 4.55779987234559713728 - c25;
            const double c27 = c25 + 4.55779987234559713728;
            const double c28 = std::pow(c27, -1);
            const double c29 = c26 * c28;
            const double c30 = horner(c29, 0.6511394014, -0.1214497763, -0.1367041135, 0.3987218551, 0.6056741356, -2.379738662, -1.492098351, 3.03147342, 0.5149637108, 2.633751911, 0.9886749252, -4.243714128);
            const double c31 = c25 - 4.55779987234559713728;
            const double c32 = 0.00186726 * ( c20 + 2. * c31)  + 1.;
            const double c33 = std::pow(c32, -2);
            const double c34 = c23 * c30 + -0.0552394014 * std::pow(c32, -1) - 0.007565262466 * c31 * c33;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c17 : 0.) + (rhob >= eps ? -0.930525736349100025 * c18 * c34 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c35 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c36 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c37 = gammaaa * c36;
            const double c38 = std::pow(c4, -2);
            const double c39 = 0.0036121864536509472266 * c37;
            const double c40 =  - c38 * c39;
            const double c41 = 0.0029041979087353615702 * ( c5 * c37 + c3 * c40) ;
            const double c42 = horner(c12, -0.1214497763, -0.273408227, 1.1961655653, 2.4226965424, -11.89869331, -8.952590106, 21.22031394, 4.1197096864, 23.703767199, 9.886749252, -46.680855408);
            const double c43 = -1.66666666666666666666 * c2;
            const double c44 = taua * c43;
            const double c45 =  - c44;
            const double c46 = std::pow(c10, -2);
            const double c47 =  - c46 * c44;
            const double c48 = c11 * c45 + c9 * c47;
            const double c49 = c42 * c48;
            const double c50 = 0.00186726 * ( c37 + 2. * c44) ;
            const double c51 = std::pow(c15, -3);
            const double c52 = -2. * c51 * c50;
            const double c53 = c13 * c41 + c6 * c49 + -0.0552394014 * (  - c16 * c50)  - 0.007565262466 * ( c16 * c44 + c14 * c52) ;
            const double c54 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c55 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c56 = gammabb * c55;
            const double c57 = std::pow(c21, -2);
            const double c58 = 0.0036121864536509472266 * c56;
            const double c59 =  - c57 * c58;
            const double c60 = 0.0029041979087353615702 * ( c22 * c56 + c20 * c59) ;
            const double c61 = horner(c29, -0.1214497763, -0.273408227, 1.1961655653, 2.4226965424, -11.89869331, -8.952590106, 21.22031394, 4.1197096864, 23.703767199, 9.886749252, -46.680855408);
            const double c62 = -1.66666666666666666666 * c19;
            const double c63 = taub * c62;
            const double c64 =  - c63;
            const double c65 = std::pow(c27, -2);
            const double c66 =  - c65 * c63;
            const double c67 = c28 * c64 + c26 * c66;
            const double c68 = c61 * c67;
            const double c69 = 0.00186726 * ( c56 + 2. * c63) ;
            const double c70 = std::pow(c32, -3);
            const double c71 = -2. * c70 * c69;
            const double c72 = c30 * c60 + c23 * c68 + -0.0552394014 * (  - c33 * c69)  - 0.007565262466 * ( c33 * c63 + c31 * c71) ;
            const double c73 = 0.0036121864536509472266 * c2;
            const double c74 =  - c38 * c73;
            const double c75 = 0.0029041979087353615702 * ( c5 * c2 + c3 * c74) ;
            const double c76 = 0.00186726 * c2;
            const double c77 = -2. * c51 * c76;
            const double c78 = c13 * c75 + -0.0552394014 * (  - c16 * c76)  - 0.007565262466 * c14 * c77;
            const double c79 = 0.0036121864536509472266 * c19;
            const double c80 =  - c57 * c79;
            const double c81 = 0.0029041979087353615702 * ( c22 * c19 + c20 * c80) ;
            const double c82 = 0.00186726 * c19;
            const double c83 = -2. * c70 * c82;
            const double c84 = c30 * c81 + -0.0552394014 * (  - c33 * c82)  - 0.007565262466 * c31 * c83;
            const double c85 =  - c7;
            const double c86 =  - c46 * c7;
            const double c87 = c11 * c85 + c9 * c86;
            const double c88 = c42 * c87;
            const double c89 = 0.00186726 * 2. * c7;
            const double c90 = -2. * c51 * c89;
            const double c91 = c6 * c88 + -0.0552394014 * (  - c16 * c89)  - 0.007565262466 * ( c16 * c7 + c14 * c90) ;
            const double c92 =  - c24;
            const double c93 =  - c65 * c24;
            const double c94 = c28 * c92 + c26 * c93;
            const double c95 = c61 * c94;
            const double c96 = 0.00186726 * 2. * c24;
            const double c97 = -2. * c70 * c96;
            const double c98 = c23 * c95 + -0.0552394014 * (  - c33 * c96)  - 0.007565262466 * ( c33 * c24 + c31 * c97) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c17 * c35 + c1 * c53)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c34 * c54 + c18 * c72)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c78 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c18 * c84 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c91 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c18 * c98 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c99 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c100 = std::pow(c4, -3);
            const double c101 = horner(c12, -0.273408227, 2.3923311306, 7.2680896272, -47.59477324, -44.76295053, 127.32188364, 28.8379678048, 189.630137592, 88.980743268, -466.80855408);
            const double c102 = taua * -1.66666666666666666666 * c36;
            const double c103 = std::pow(c10, -3);
            const double c104 = 0.00186726 * ( c99 + 2. * c102) ;
            const double c105 = std::pow(c15, -4);
            const double c106 = -2. * c100 * c73;
            const double c107 = 0.00186726 * c36;
            const double c108 = -3. * c105 * c76;
            const double c109 = c101 * c87;
            const double c110 = -2. * c103 * c7;
            const double c111 = 0.00186726 * 2. * c43;
            const double c112 = -3. * c105 * c89;
            const double c113 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c114 = std::pow(c21, -3);
            const double c115 = horner(c29, -0.273408227, 2.3923311306, 7.2680896272, -47.59477324, -44.76295053, 127.32188364, 28.8379678048, 189.630137592, 88.980743268, -466.80855408);
            const double c116 = taub * -1.66666666666666666666 * c55;
            const double c117 = std::pow(c27, -3);
            const double c118 = 0.00186726 * ( c113 + 2. * c116) ;
            const double c119 = std::pow(c32, -4);
            const double c120 = -2. * c114 * c79;
            const double c121 = 0.00186726 * c55;
            const double c122 = -3. * c119 * c82;
            const double c123 = c115 * c94;
            const double c124 = -2. * c117 * c24;
            const double c125 = 0.00186726 * 2. * c62;
            const double c126 = -3. * c119 * c96;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c35 * c53 + c17 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c53 * c35 + c1 * ( c41 * c49 + c13 * 0.0029041979087353615702 * ( c37 * c40 + c5 * c99 + c40 * c37 + c3 * (  - ( c39 * -2. * c100 * c39 + c38 * 0.0036121864536509472266 * c99) ) )  + c49 * c41 + c6 * ( c48 * c101 * c48 + c42 * ( c45 * c47 + c11 * (  - c102)  + c47 * c45 + c9 * (  - ( c44 * -2. * c103 * c44 + c46 * c102) ) ) )  + -0.0552394014 * (  - ( c50 * c52 + c16 * c104) )  - 0.007565262466 * ( c44 * c52 + c16 * c102 + c52 * c44 + c14 * -2. * ( c50 * -3. * c105 * c50 + c51 * c104) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c35 * c78 + c1 * ( c13 * 0.0029041979087353615702 * ( c37 * c74 + c5 * c36 + c40 * c2 + c3 * (  - ( c39 * c106 + c38 * 0.0036121864536509472266 * c36) ) )  + c49 * c75 + -0.0552394014 * (  - ( c50 * c77 + c16 * c107) )  - 0.007565262466 * ( c44 * c77 + c14 * -2. * ( c50 * c108 + c51 * c107) ) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c35 * c91 + c1 * ( c41 * c88 + c6 * ( c48 * c109 + c42 * ( c45 * c86 + c11 * (  - c43)  + c47 * c85 + c9 * (  - ( c44 * c110 + c46 * c43) ) ) )  + -0.0552394014 * (  - ( c50 * c90 + c16 * c111) )  - 0.007565262466 * ( c44 * c90 + c16 * c43 + c52 * c7 + c14 * -2. * ( c50 * c112 + c51 * c111) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c54 * c72 + c34 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c72 * c54 + c18 * ( c60 * c68 + c30 * 0.0029041979087353615702 * ( c56 * c59 + c22 * c113 + c59 * c56 + c20 * (  - ( c58 * -2. * c114 * c58 + c57 * 0.0036121864536509472266 * c113) ) )  + c68 * c60 + c23 * ( c67 * c115 * c67 + c61 * ( c64 * c66 + c28 * (  - c116)  + c66 * c64 + c26 * (  - ( c63 * -2. * c117 * c63 + c65 * c116) ) ) )  + -0.0552394014 * (  - ( c69 * c71 + c33 * c118) )  - 0.007565262466 * ( c63 * c71 + c33 * c116 + c71 * c63 + c31 * -2. * ( c69 * -3. * c119 * c69 + c70 * c118) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c54 * c84 + c18 * ( c30 * 0.0029041979087353615702 * ( c56 * c80 + c22 * c55 + c59 * c19 + c20 * (  - ( c58 * c120 + c57 * 0.0036121864536509472266 * c55) ) )  + c68 * c81 + -0.0552394014 * (  - ( c69 * c83 + c33 * c121) )  - 0.007565262466 * ( c63 * c83 + c31 * -2. * ( c69 * c122 + c70 * c121) ) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c54 * c98 + c18 * ( c60 * c95 + c23 * ( c67 * c123 + c61 * ( c64 * c93 + c28 * (  - c62)  + c66 * c92 + c26 * (  - ( c63 * c124 + c65 * c62) ) ) )  + -0.0552394014 * (  - ( c69 * c97 + c33 * c125) )  - 0.007565262466 * ( c63 * c97 + c33 * c62 + c71 * c24 + c31 * -2. * ( c69 * c126 + c70 * c125) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c13 * 0.0029041979087353615702 * ( c2 * c74 + c74 * c2 + c3 * (  - c73 * c106) )  + -0.0552394014 * (  - c76 * c77)  - 0.007565262466 * c14 * -2. * c76 * c108)  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c75 * c88 + -0.0552394014 * (  - c76 * c90)  - 0.007565262466 * ( c77 * c7 + c14 * -2. * c76 * c112) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c18 * ( c30 * 0.0029041979087353615702 * ( c19 * c80 + c80 * c19 + c20 * (  - c79 * c120) )  + -0.0552394014 * (  - c82 * c83)  - 0.007565262466 * c31 * -2. * c82 * c122)  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c18 * ( c81 * c95 + -0.0552394014 * (  - c82 * c97)  - 0.007565262466 * ( c83 * c24 + c31 * -2. * c82 * c126) )  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c6 * ( c87 * c109 + c42 * ( c85 * c86 + c86 * c85 + c9 * (  - c7 * c110) ) )  + -0.0552394014 * (  - c89 * c90)  - 0.007565262466 * ( c7 * c90 + c90 * c7 + c14 * -2. * c89 * c112) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c18 * ( c23 * ( c94 * c123 + c61 * ( c92 * c93 + c93 * c92 + c26 * (  - c24 * c124) ) )  + -0.0552394014 * (  - c96 * c97)  - 0.007565262466 * ( c24 * c97 + c97 * c24 + c31 * -2. * c96 * c126) )  : 0.);


            return result;
        }
    }
}

