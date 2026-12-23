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
            const double c16 = horner(c15, 0.5877943, -0.1371776, 0.2682367, -2.515898, -2.978892, 8.710679, 16.88195, -4.489724, -0.3299983e2, -0.144905e2, 20.43747, 12.56504);
            const double c17 = c11 - 4.5577998723455969;
            const double c18 = 0.00186726 * ( c5 + 2 * c17)  + 1;
            const double c19 = 0.0007370319 * c5 - 0.03202746 * c17;
            const double c20 = std::pow(c18, -2);
            const double c21 = c8 * c16 + 0.1422057 * std::pow(c18, -1) + c19 * c20;
            const double c22 = std::pow(rhob, c1);
            const double c23 = std::pow(rhob, c3);
            const double c24 = gammabb * c23;
            const double c25 = 0.3612186453650947e-2 * c24 + 0.804;
            const double c26 = std::pow(c25, -1);
            const double c27 = 0.2904197908735361e-2 * c24 * c26 + 1;
            const double c28 = std::pow(rhob, c9);
            const double c29 = taub * c28;
            const double c30 = 4.5577998723455969 - c29;
            const double c31 = c29 + 4.5577998723455969;
            const double c32 = std::pow(c31, -1);
            const double c33 = c30 * c32;
            const double c34 = horner(c33, 0.5877943, -0.1371776, 0.2682367, -2.515898, -2.978892, 8.710679, 16.88195, -4.489724, -0.3299983e2, -0.144905e2, 20.43747, 12.56504);
            const double c35 = c29 - 4.5577998723455969;
            const double c36 = 0.00186726 * ( c24 + 2 * c35)  + 1;
            const double c37 = 0.0007370319 * c24 - 0.03202746 * c35;
            const double c38 = std::pow(c36, -2);
            const double c39 = c27 * c34 + 0.1422057 * std::pow(c36, -1) + c37 * c38;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c21 : 0.) + (rhob >= eps ? -0.9305257363491 * c22 * c39 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c40 = c1 - 1;
            const double c41 = c1 * std::pow(rhoa, c40);
            const double c42 = c3 - 1;
            const double c43 = c3 * std::pow(rhoa, c42);
            const double c44 = gammaaa * c43;
            const double c45 = std::pow(c6, -2);
            const double c46 = 0.3612186453650947e-2 * c44;
            const double c47 =  - c45 * c46;
            const double c48 = 0.2904197908735361e-2 * ( c7 * c44 + c5 * c47) ;
            const double c49 = horner(c15, -0.1371776, 0.5364734, -7.547694, -0.11915568e2, 0.43553395e2, 0.1012917e3, -0.31428068e2, -0.26399864e3, -0.1304145e3, 0.2043747e3, 0.13821544e3);
            const double c50 = c9 - 1;
            const double c51 = c9 * std::pow(rhoa, c50);
            const double c52 = taua * c51;
            const double c53 =  - c52;
            const double c54 = std::pow(c13, -2);
            const double c55 =  - c54 * c52;
            const double c56 = c14 * c53 + c12 * c55;
            const double c57 = c49 * c56;
            const double c58 = 0.00186726 * ( c44 + 2 * c52) ;
            const double c59 = 0.0007370319 * c44 - 0.03202746 * c52;
            const double c60 = std::pow(c18, -3);
            const double c61 = -2 * c60 * c58;
            const double c62 = c16 * c48 + c8 * c57 + 0.1422057 * (  - c20 * c58)  + c20 * c59 + c19 * c61;
            const double c63 = c1 * std::pow(rhob, c40);
            const double c64 = c3 * std::pow(rhob, c42);
            const double c65 = gammabb * c64;
            const double c66 = std::pow(c25, -2);
            const double c67 = 0.3612186453650947e-2 * c65;
            const double c68 =  - c66 * c67;
            const double c69 = 0.2904197908735361e-2 * ( c26 * c65 + c24 * c68) ;
            const double c70 = horner(c33, -0.1371776, 0.5364734, -7.547694, -0.11915568e2, 0.43553395e2, 0.1012917e3, -0.31428068e2, -0.26399864e3, -0.1304145e3, 0.2043747e3, 0.13821544e3);
            const double c71 = c9 * std::pow(rhob, c50);
            const double c72 = taub * c71;
            const double c73 =  - c72;
            const double c74 = std::pow(c31, -2);
            const double c75 =  - c74 * c72;
            const double c76 = c32 * c73 + c30 * c75;
            const double c77 = c70 * c76;
            const double c78 = 0.00186726 * ( c65 + 2 * c72) ;
            const double c79 = 0.0007370319 * c65 - 0.03202746 * c72;
            const double c80 = std::pow(c36, -3);
            const double c81 = -2 * c80 * c78;
            const double c82 = c34 * c69 + c27 * c77 + 0.1422057 * (  - c38 * c78)  + c38 * c79 + c37 * c81;
            const double c83 = 0.3612186453650947e-2 * c4;
            const double c84 =  - c45 * c83;
            const double c85 = 0.2904197908735361e-2 * ( c7 * c4 + c5 * c84) ;
            const double c86 = 0.00186726 * c4;
            const double c87 = 0.0007370319 * c4;
            const double c88 = -2 * c60 * c86;
            const double c89 = c16 * c85 + 0.1422057 * (  - c20 * c86)  + c20 * c87 + c19 * c88;
            const double c90 = 0.3612186453650947e-2 * c23;
            const double c91 =  - c66 * c90;
            const double c92 = 0.2904197908735361e-2 * ( c26 * c23 + c24 * c91) ;
            const double c93 = 0.00186726 * c23;
            const double c94 = 0.0007370319 * c23;
            const double c95 = -2 * c80 * c93;
            const double c96 = c34 * c92 + 0.1422057 * (  - c38 * c93)  + c38 * c94 + c37 * c95;
            const double c97 =  - c10;
            const double c98 =  - c54 * c10;
            const double c99 = c14 * c97 + c12 * c98;
            const double c100 = c49 * c99;
            const double c101 = 0.00186726 * 2 * c10;
            const double c102 =  - 0.03202746 * c10;
            const double c103 = -2 * c60 * c101;
            const double c104 = c8 * c100 + 0.1422057 * (  - c20 * c101)  + c20 * c102 + c19 * c103;
            const double c105 =  - c28;
            const double c106 =  - c74 * c28;
            const double c107 = c32 * c105 + c30 * c106;
            const double c108 = c70 * c107;
            const double c109 = 0.00186726 * 2 * c28;
            const double c110 =  - 0.03202746 * c28;
            const double c111 = -2 * c80 * c109;
            const double c112 = c27 * c108 + 0.1422057 * (  - c38 * c109)  + c38 * c110 + c37 * c111;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c21 * c41 + c2 * c62)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c39 * c63 + c22 * c82)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c89 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c22 * c96 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c104 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c22 * c112 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c113 = c40 - 1;
            const double c114 = c42 - 1;
            const double c115 = gammaaa * c3 * c42 * std::pow(rhoa, c114);
            const double c116 = std::pow(c6, -3);
            const double c117 = horner(c15, 0.5364734, -0.15095388e2, -0.35746704e2, 0.17421358e3, 0.5064585e3, -0.188568408e3, -0.184799048e4, -0.1043316e4, 0.18393723e4, 0.13821544e4);
            const double c118 = c50 - 1;
            const double c119 = taua * c9 * c50 * std::pow(rhoa, c118);
            const double c120 = std::pow(c13, -3);
            const double c121 = 0.00186726 * ( c115 + 2 * c119) ;
            const double c122 = std::pow(c18, -4);
            const double c123 = -2 * c116 * c83;
            const double c124 = 0.00186726 * c43;
            const double c125 = -3 * c122 * c86;
            const double c126 = c117 * c99;
            const double c127 = -2 * c120 * c10;
            const double c128 = 0.00186726 * 2 * c51;
            const double c129 = -3 * c122 * c101;
            const double c130 = gammabb * c3 * c42 * std::pow(rhob, c114);
            const double c131 = std::pow(c25, -3);
            const double c132 = horner(c33, 0.5364734, -0.15095388e2, -0.35746704e2, 0.17421358e3, 0.5064585e3, -0.188568408e3, -0.184799048e4, -0.1043316e4, 0.18393723e4, 0.13821544e4);
            const double c133 = taub * c9 * c50 * std::pow(rhob, c118);
            const double c134 = std::pow(c31, -3);
            const double c135 = 0.00186726 * ( c130 + 2 * c133) ;
            const double c136 = std::pow(c36, -4);
            const double c137 = -2 * c131 * c90;
            const double c138 = 0.00186726 * c64;
            const double c139 = -3 * c136 * c93;
            const double c140 = c132 * c107;
            const double c141 = -2 * c134 * c28;
            const double c142 = 0.00186726 * 2 * c71;
            const double c143 = -3 * c136 * c109;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c41 * c62 + c21 * c1 * c40 * std::pow(rhoa, c113) + c62 * c41 + c2 * ( c48 * c57 + c16 * 0.2904197908735361e-2 * ( c44 * c47 + c7 * c115 + c47 * c44 + c5 * (  - ( c46 * -2 * c116 * c46 + c45 * 0.3612186453650947e-2 * c115) ) )  + c57 * c48 + c8 * ( c56 * c117 * c56 + c49 * ( c53 * c55 + c14 * (  - c119)  + c55 * c53 + c12 * (  - ( c52 * -2 * c120 * c52 + c54 * c119) ) ) )  + 0.1422057 * (  - ( c58 * c61 + c20 * c121) )  + c59 * c61 + c20 * ( 0.0007370319 * c115 - 0.03202746 * c119)  + c61 * c59 + c19 * -2 * ( c58 * -3 * c122 * c58 + c60 * c121) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c41 * c89 + c2 * ( c16 * 0.2904197908735361e-2 * ( c44 * c84 + c7 * c43 + c47 * c4 + c5 * (  - ( c46 * c123 + c45 * 0.3612186453650947e-2 * c43) ) )  + c57 * c85 + 0.1422057 * (  - ( c58 * c88 + c20 * c124) )  + c59 * c88 + c20 * 0.0007370319 * c43 + c61 * c87 + c19 * -2 * ( c58 * c125 + c60 * c124) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c41 * c104 + c2 * ( c48 * c100 + c8 * ( c56 * c126 + c49 * ( c53 * c98 + c14 * (  - c51)  + c55 * c97 + c12 * (  - ( c52 * c127 + c54 * c51) ) ) )  + 0.1422057 * (  - ( c58 * c103 + c20 * c128) )  + c59 * c103 + c20 * (  - 0.03202746 * c51)  + c61 * c102 + c19 * -2 * ( c58 * c129 + c60 * c128) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c63 * c82 + c39 * c1 * c40 * std::pow(rhob, c113) + c82 * c63 + c22 * ( c69 * c77 + c34 * 0.2904197908735361e-2 * ( c65 * c68 + c26 * c130 + c68 * c65 + c24 * (  - ( c67 * -2 * c131 * c67 + c66 * 0.3612186453650947e-2 * c130) ) )  + c77 * c69 + c27 * ( c76 * c132 * c76 + c70 * ( c73 * c75 + c32 * (  - c133)  + c75 * c73 + c30 * (  - ( c72 * -2 * c134 * c72 + c74 * c133) ) ) )  + 0.1422057 * (  - ( c78 * c81 + c38 * c135) )  + c79 * c81 + c38 * ( 0.0007370319 * c130 - 0.03202746 * c133)  + c81 * c79 + c37 * -2 * ( c78 * -3 * c136 * c78 + c80 * c135) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c63 * c96 + c22 * ( c34 * 0.2904197908735361e-2 * ( c65 * c91 + c26 * c64 + c68 * c23 + c24 * (  - ( c67 * c137 + c66 * 0.3612186453650947e-2 * c64) ) )  + c77 * c92 + 0.1422057 * (  - ( c78 * c95 + c38 * c138) )  + c79 * c95 + c38 * 0.0007370319 * c64 + c81 * c94 + c37 * -2 * ( c78 * c139 + c80 * c138) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c63 * c112 + c22 * ( c69 * c108 + c27 * ( c76 * c140 + c70 * ( c73 * c106 + c32 * (  - c71)  + c75 * c105 + c30 * (  - ( c72 * c141 + c74 * c71) ) ) )  + 0.1422057 * (  - ( c78 * c111 + c38 * c142) )  + c79 * c111 + c38 * (  - 0.03202746 * c71)  + c81 * c110 + c37 * -2 * ( c78 * c143 + c80 * c142) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( c16 * 0.2904197908735361e-2 * ( c4 * c84 + c84 * c4 + c5 * (  - c83 * c123) )  + 0.1422057 * (  - c86 * c88)  + c87 * c88 + c88 * c87 + c19 * -2 * c86 * c125)  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c85 * c100 + 0.1422057 * (  - c86 * c103)  + c87 * c103 + c88 * c102 + c19 * -2 * c86 * c129)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c22 * ( c34 * 0.2904197908735361e-2 * ( c23 * c91 + c91 * c23 + c24 * (  - c90 * c137) )  + 0.1422057 * (  - c93 * c95)  + c94 * c95 + c95 * c94 + c37 * -2 * c93 * c139)  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c22 * ( c92 * c108 + 0.1422057 * (  - c93 * c111)  + c94 * c111 + c95 * c110 + c37 * -2 * c93 * c143)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c8 * ( c99 * c126 + c49 * ( c97 * c98 + c98 * c97 + c12 * (  - c10 * c127) ) )  + 0.1422057 * (  - c101 * c103)  + c102 * c103 + c103 * c102 + c19 * -2 * c101 * c129)  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c22 * ( c27 * ( c107 * c140 + c70 * ( c105 * c106 + c106 * c105 + c30 * (  - c28 * c141) ) )  + 0.1422057 * (  - c109 * c111)  + c110 * c111 + c111 * c110 + c37 * -2 * c109 * c143)  : 0.);


            return result;
        }
    }
}

