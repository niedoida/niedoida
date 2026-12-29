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
        XCFunctionalData m06_x_functional(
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
            const double c13 = horner(c12, 0.5877943, -0.1371776, 0.2682367, -2.515898, -2.978892, 8.710679, 16.88195, -4.489724, -32.99983, -14.4905, 20.43747, 12.56504);
            const double c14 = c8 - 4.55779987234559713728;
            const double c15 = 0.00186726 * ( c3 + 2. * c14)  + 1.;
            const double c16 = 0.0007370319 * c3 - 0.03202746 * c14;
            const double c17 = std::pow(c15, -2);
            const double c18 = c6 * c13 + 0.1422057 * std::pow(c15, -1) + c16 * c17;
            const double c19 = std::pow(rhob, 1.33333333333333333333);
            const double c20 = std::pow(rhob, -2.66666666666666666666);
            const double c21 = gammabb * c20;
            const double c22 = 0.0036121864536509472266 * c21 + 0.804;
            const double c23 = std::pow(c22, -1);
            const double c24 = 0.0029041979087353615702 * c21 * c23 + 1.;
            const double c25 = std::pow(rhob, -1.66666666666666666666);
            const double c26 = taub * c25;
            const double c27 = 4.55779987234559713728 - c26;
            const double c28 = c26 + 4.55779987234559713728;
            const double c29 = std::pow(c28, -1);
            const double c30 = c27 * c29;
            const double c31 = horner(c30, 0.5877943, -0.1371776, 0.2682367, -2.515898, -2.978892, 8.710679, 16.88195, -4.489724, -32.99983, -14.4905, 20.43747, 12.56504);
            const double c32 = c26 - 4.55779987234559713728;
            const double c33 = 0.00186726 * ( c21 + 2. * c32)  + 1.;
            const double c34 = 0.0007370319 * c21 - 0.03202746 * c32;
            const double c35 = std::pow(c33, -2);
            const double c36 = c24 * c31 + 0.1422057 * std::pow(c33, -1) + c34 * c35;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c18 : 0.) + (rhob >= eps ? -0.930525736349100025 * c19 * c36 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c37 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c38 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c39 = gammaaa * c38;
            const double c40 = std::pow(c4, -2);
            const double c41 = 0.0036121864536509472266 * c39;
            const double c42 =  - c40 * c41;
            const double c43 = 0.0029041979087353615702 * ( c5 * c39 + c3 * c42) ;
            const double c44 = horner(c12, -0.1371776, 0.5364734, -7.547694, -11.915568, 43.553395, 101.2917, -31.428068, -263.99864, -130.4145, 204.3747, 138.21544);
            const double c45 = -1.66666666666666666666 * c2;
            const double c46 = taua * c45;
            const double c47 =  - c46;
            const double c48 = std::pow(c10, -2);
            const double c49 =  - c48 * c46;
            const double c50 = c11 * c47 + c9 * c49;
            const double c51 = c44 * c50;
            const double c52 = 0.00186726 * ( c39 + 2. * c46) ;
            const double c53 = 0.0007370319 * c39 - 0.03202746 * c46;
            const double c54 = std::pow(c15, -3);
            const double c55 = -2. * c54 * c52;
            const double c56 = c13 * c43 + c6 * c51 + 0.1422057 * (  - c17 * c52)  + c17 * c53 + c16 * c55;
            const double c57 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c58 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c59 = gammabb * c58;
            const double c60 = std::pow(c22, -2);
            const double c61 = 0.0036121864536509472266 * c59;
            const double c62 =  - c60 * c61;
            const double c63 = 0.0029041979087353615702 * ( c23 * c59 + c21 * c62) ;
            const double c64 = horner(c30, -0.1371776, 0.5364734, -7.547694, -11.915568, 43.553395, 101.2917, -31.428068, -263.99864, -130.4145, 204.3747, 138.21544);
            const double c65 = -1.66666666666666666666 * c20;
            const double c66 = taub * c65;
            const double c67 =  - c66;
            const double c68 = std::pow(c28, -2);
            const double c69 =  - c68 * c66;
            const double c70 = c29 * c67 + c27 * c69;
            const double c71 = c64 * c70;
            const double c72 = 0.00186726 * ( c59 + 2. * c66) ;
            const double c73 = 0.0007370319 * c59 - 0.03202746 * c66;
            const double c74 = std::pow(c33, -3);
            const double c75 = -2. * c74 * c72;
            const double c76 = c31 * c63 + c24 * c71 + 0.1422057 * (  - c35 * c72)  + c35 * c73 + c34 * c75;
            const double c77 = 0.0036121864536509472266 * c2;
            const double c78 =  - c40 * c77;
            const double c79 = 0.0029041979087353615702 * ( c5 * c2 + c3 * c78) ;
            const double c80 = 0.00186726 * c2;
            const double c81 = 0.0007370319 * c2;
            const double c82 = -2. * c54 * c80;
            const double c83 = c13 * c79 + 0.1422057 * (  - c17 * c80)  + c17 * c81 + c16 * c82;
            const double c84 = 0.0036121864536509472266 * c20;
            const double c85 =  - c60 * c84;
            const double c86 = 0.0029041979087353615702 * ( c23 * c20 + c21 * c85) ;
            const double c87 = 0.00186726 * c20;
            const double c88 = 0.0007370319 * c20;
            const double c89 = -2. * c74 * c87;
            const double c90 = c31 * c86 + 0.1422057 * (  - c35 * c87)  + c35 * c88 + c34 * c89;
            const double c91 =  - c7;
            const double c92 =  - c48 * c7;
            const double c93 = c11 * c91 + c9 * c92;
            const double c94 = c44 * c93;
            const double c95 = 0.00186726 * 2. * c7;
            const double c96 =  - 0.03202746 * c7;
            const double c97 = -2. * c54 * c95;
            const double c98 = c6 * c94 + 0.1422057 * (  - c17 * c95)  + c17 * c96 + c16 * c97;
            const double c99 =  - c25;
            const double c100 =  - c68 * c25;
            const double c101 = c29 * c99 + c27 * c100;
            const double c102 = c64 * c101;
            const double c103 = 0.00186726 * 2. * c25;
            const double c104 =  - 0.03202746 * c25;
            const double c105 = -2. * c74 * c103;
            const double c106 = c24 * c102 + 0.1422057 * (  - c35 * c103)  + c35 * c104 + c34 * c105;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c18 * c37 + c1 * c56)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c36 * c57 + c19 * c76)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c83 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c19 * c90 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c98 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c19 * c106 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c107 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c108 = std::pow(c4, -3);
            const double c109 = horner(c12, 0.5364734, -15.095388, -35.746704, 174.21358, 506.4585, -188.568408, -1847.99048, -1043.316, 1839.3723, 1382.1544);
            const double c110 = taua * -1.66666666666666666666 * c38;
            const double c111 = std::pow(c10, -3);
            const double c112 = 0.00186726 * ( c107 + 2. * c110) ;
            const double c113 = std::pow(c15, -4);
            const double c114 = -2. * c108 * c77;
            const double c115 = 0.00186726 * c38;
            const double c116 = -3. * c113 * c80;
            const double c117 = c109 * c93;
            const double c118 = -2. * c111 * c7;
            const double c119 = 0.00186726 * 2. * c45;
            const double c120 = -3. * c113 * c95;
            const double c121 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c122 = std::pow(c22, -3);
            const double c123 = horner(c30, 0.5364734, -15.095388, -35.746704, 174.21358, 506.4585, -188.568408, -1847.99048, -1043.316, 1839.3723, 1382.1544);
            const double c124 = taub * -1.66666666666666666666 * c58;
            const double c125 = std::pow(c28, -3);
            const double c126 = 0.00186726 * ( c121 + 2. * c124) ;
            const double c127 = std::pow(c33, -4);
            const double c128 = -2. * c122 * c84;
            const double c129 = 0.00186726 * c58;
            const double c130 = -3. * c127 * c87;
            const double c131 = c123 * c101;
            const double c132 = -2. * c125 * c25;
            const double c133 = 0.00186726 * 2. * c65;
            const double c134 = -3. * c127 * c103;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c37 * c56 + c18 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c56 * c37 + c1 * ( c43 * c51 + c13 * 0.0029041979087353615702 * ( c39 * c42 + c5 * c107 + c42 * c39 + c3 * (  - ( c41 * -2. * c108 * c41 + c40 * 0.0036121864536509472266 * c107) ) )  + c51 * c43 + c6 * ( c50 * c109 * c50 + c44 * ( c47 * c49 + c11 * (  - c110)  + c49 * c47 + c9 * (  - ( c46 * -2. * c111 * c46 + c48 * c110) ) ) )  + 0.1422057 * (  - ( c52 * c55 + c17 * c112) )  + c53 * c55 + c17 * ( 0.0007370319 * c107 - 0.03202746 * c110)  + c55 * c53 + c16 * -2. * ( c52 * -3. * c113 * c52 + c54 * c112) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c37 * c83 + c1 * ( c13 * 0.0029041979087353615702 * ( c39 * c78 + c5 * c38 + c42 * c2 + c3 * (  - ( c41 * c114 + c40 * 0.0036121864536509472266 * c38) ) )  + c51 * c79 + 0.1422057 * (  - ( c52 * c82 + c17 * c115) )  + c53 * c82 + c17 * 0.0007370319 * c38 + c55 * c81 + c16 * -2. * ( c52 * c116 + c54 * c115) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c37 * c98 + c1 * ( c43 * c94 + c6 * ( c50 * c117 + c44 * ( c47 * c92 + c11 * (  - c45)  + c49 * c91 + c9 * (  - ( c46 * c118 + c48 * c45) ) ) )  + 0.1422057 * (  - ( c52 * c97 + c17 * c119) )  + c53 * c97 + c17 * (  - 0.03202746 * c45)  + c55 * c96 + c16 * -2. * ( c52 * c120 + c54 * c119) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c57 * c76 + c36 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c76 * c57 + c19 * ( c63 * c71 + c31 * 0.0029041979087353615702 * ( c59 * c62 + c23 * c121 + c62 * c59 + c21 * (  - ( c61 * -2. * c122 * c61 + c60 * 0.0036121864536509472266 * c121) ) )  + c71 * c63 + c24 * ( c70 * c123 * c70 + c64 * ( c67 * c69 + c29 * (  - c124)  + c69 * c67 + c27 * (  - ( c66 * -2. * c125 * c66 + c68 * c124) ) ) )  + 0.1422057 * (  - ( c72 * c75 + c35 * c126) )  + c73 * c75 + c35 * ( 0.0007370319 * c121 - 0.03202746 * c124)  + c75 * c73 + c34 * -2. * ( c72 * -3. * c127 * c72 + c74 * c126) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c57 * c90 + c19 * ( c31 * 0.0029041979087353615702 * ( c59 * c85 + c23 * c58 + c62 * c20 + c21 * (  - ( c61 * c128 + c60 * 0.0036121864536509472266 * c58) ) )  + c71 * c86 + 0.1422057 * (  - ( c72 * c89 + c35 * c129) )  + c73 * c89 + c35 * 0.0007370319 * c58 + c75 * c88 + c34 * -2. * ( c72 * c130 + c74 * c129) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c57 * c106 + c19 * ( c63 * c102 + c24 * ( c70 * c131 + c64 * ( c67 * c100 + c29 * (  - c65)  + c69 * c99 + c27 * (  - ( c66 * c132 + c68 * c65) ) ) )  + 0.1422057 * (  - ( c72 * c105 + c35 * c133) )  + c73 * c105 + c35 * (  - 0.03202746 * c65)  + c75 * c104 + c34 * -2. * ( c72 * c134 + c74 * c133) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c13 * 0.0029041979087353615702 * ( c2 * c78 + c78 * c2 + c3 * (  - c77 * c114) )  + 0.1422057 * (  - c80 * c82)  + c81 * c82 + c82 * c81 + c16 * -2. * c80 * c116)  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c79 * c94 + 0.1422057 * (  - c80 * c97)  + c81 * c97 + c82 * c96 + c16 * -2. * c80 * c120)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c19 * ( c31 * 0.0029041979087353615702 * ( c20 * c85 + c85 * c20 + c21 * (  - c84 * c128) )  + 0.1422057 * (  - c87 * c89)  + c88 * c89 + c89 * c88 + c34 * -2. * c87 * c130)  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c19 * ( c86 * c102 + 0.1422057 * (  - c87 * c105)  + c88 * c105 + c89 * c104 + c34 * -2. * c87 * c134)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c6 * ( c93 * c117 + c44 * ( c91 * c92 + c92 * c91 + c9 * (  - c7 * c118) ) )  + 0.1422057 * (  - c95 * c97)  + c96 * c97 + c97 * c96 + c16 * -2. * c95 * c120)  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c19 * ( c24 * ( c101 * c131 + c64 * ( c99 * c100 + c100 * c99 + c27 * (  - c25 * c132) ) )  + 0.1422057 * (  - c103 * c105)  + c104 * c105 + c105 * c104 + c34 * -2. * c103 * c134)  : 0.);


            return result;
        }
    }
}

