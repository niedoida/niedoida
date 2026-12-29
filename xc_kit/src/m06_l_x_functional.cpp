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
        XCFunctionalData m06_l_x_functional(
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
            const double c13 = horner(c12, 0.3987756, 0.2548219, 0.3923994, -2.103655, -6.302147, 10.97615, 30.97273, -23.18489, -56.7348, 21.60364, 34.21814, -9.049762);
            const double c14 = c8 - 4.55779987234559713728;
            const double c15 = 2. * c14;
            const double c16 = 0.00186726 * ( c3 + c15)  + 1.;
            const double c17 = 0.004748822 * c3 - 0.017270216 * c14;
            const double c18 = std::pow(c16, -2);
            const double c19 = -0.9308062e-5 * std::pow(c3, 2) + 0.00004482811 * c3 * c15;
            const double c20 = std::pow(c16, -3);
            const double c21 = c6 * c13 + 0.6012244 * std::pow(c16, -1) + c17 * c18 + c19 * c20;
            const double c22 = std::pow(rhob, 1.33333333333333333333);
            const double c23 = std::pow(rhob, -2.66666666666666666666);
            const double c24 = gammabb * c23;
            const double c25 = 0.0036121864536509472266 * c24 + 0.804;
            const double c26 = std::pow(c25, -1);
            const double c27 = 0.0029041979087353615702 * c24 * c26 + 1.;
            const double c28 = std::pow(rhob, -1.66666666666666666666);
            const double c29 = taub * c28;
            const double c30 = 4.55779987234559713728 - c29;
            const double c31 = c29 + 4.55779987234559713728;
            const double c32 = std::pow(c31, -1);
            const double c33 = c30 * c32;
            const double c34 = horner(c33, 0.3987756, 0.2548219, 0.3923994, -2.103655, -6.302147, 10.97615, 30.97273, -23.18489, -56.7348, 21.60364, 34.21814, -9.049762);
            const double c35 = c29 - 4.55779987234559713728;
            const double c36 = 2. * c35;
            const double c37 = 0.00186726 * ( c24 + c36)  + 1.;
            const double c38 = 0.004748822 * c24 - 0.017270216 * c35;
            const double c39 = std::pow(c37, -2);
            const double c40 = -0.9308062e-5 * std::pow(c24, 2) + 0.00004482811 * c24 * c36;
            const double c41 = std::pow(c37, -3);
            const double c42 = c27 * c34 + 0.6012244 * std::pow(c37, -1) + c38 * c39 + c40 * c41;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c21 : 0.) + (rhob >= eps ? -0.930525736349100025 * c22 * c42 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c43 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c44 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c45 = gammaaa * c44;
            const double c46 = std::pow(c4, -2);
            const double c47 = 0.0036121864536509472266 * c45;
            const double c48 =  - c46 * c47;
            const double c49 = 0.0029041979087353615702 * ( c5 * c45 + c3 * c48) ;
            const double c50 = horner(c12, 0.2548219, 0.7847988, -6.310965, -25.208588, 54.88075, 185.83638, -162.29423, -453.8784, 194.43276, 342.1814, -99.547382);
            const double c51 = -1.66666666666666666666 * c2;
            const double c52 = taua * c51;
            const double c53 =  - c52;
            const double c54 = std::pow(c10, -2);
            const double c55 =  - c54 * c52;
            const double c56 = c11 * c53 + c9 * c55;
            const double c57 = c50 * c56;
            const double c58 = 2. * c52;
            const double c59 = 0.00186726 * ( c45 + c58) ;
            const double c60 = 0.004748822 * c45 - 0.017270216 * c52;
            const double c61 = -2. * c20 * c59;
            const double c62 = -0.9308062e-5 * 2. * c3 * c45 + 0.00004482811 * ( c15 * c45 + c3 * c58) ;
            const double c63 = std::pow(c16, -4);
            const double c64 = -3. * c63 * c59;
            const double c65 = c13 * c49 + c6 * c57 + 0.6012244 * (  - c18 * c59)  + c18 * c60 + c17 * c61 + c20 * c62 + c19 * c64;
            const double c66 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c67 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c68 = gammabb * c67;
            const double c69 = std::pow(c25, -2);
            const double c70 = 0.0036121864536509472266 * c68;
            const double c71 =  - c69 * c70;
            const double c72 = 0.0029041979087353615702 * ( c26 * c68 + c24 * c71) ;
            const double c73 = horner(c33, 0.2548219, 0.7847988, -6.310965, -25.208588, 54.88075, 185.83638, -162.29423, -453.8784, 194.43276, 342.1814, -99.547382);
            const double c74 = -1.66666666666666666666 * c23;
            const double c75 = taub * c74;
            const double c76 =  - c75;
            const double c77 = std::pow(c31, -2);
            const double c78 =  - c77 * c75;
            const double c79 = c32 * c76 + c30 * c78;
            const double c80 = c73 * c79;
            const double c81 = 2. * c75;
            const double c82 = 0.00186726 * ( c68 + c81) ;
            const double c83 = 0.004748822 * c68 - 0.017270216 * c75;
            const double c84 = -2. * c41 * c82;
            const double c85 = -0.9308062e-5 * 2. * c24 * c68 + 0.00004482811 * ( c36 * c68 + c24 * c81) ;
            const double c86 = std::pow(c37, -4);
            const double c87 = -3. * c86 * c82;
            const double c88 = c34 * c72 + c27 * c80 + 0.6012244 * (  - c39 * c82)  + c39 * c83 + c38 * c84 + c41 * c85 + c40 * c87;
            const double c89 = 0.0036121864536509472266 * c2;
            const double c90 =  - c46 * c89;
            const double c91 = 0.0029041979087353615702 * ( c5 * c2 + c3 * c90) ;
            const double c92 = 0.00186726 * c2;
            const double c93 = 0.004748822 * c2;
            const double c94 = -2. * c20 * c92;
            const double c95 = -0.9308062e-5 * 2. * c3 * c2 + 0.00004482811 * c15 * c2;
            const double c96 = -3. * c63 * c92;
            const double c97 = c13 * c91 + 0.6012244 * (  - c18 * c92)  + c18 * c93 + c17 * c94 + c20 * c95 + c19 * c96;
            const double c98 = 0.0036121864536509472266 * c23;
            const double c99 =  - c69 * c98;
            const double c100 = 0.0029041979087353615702 * ( c26 * c23 + c24 * c99) ;
            const double c101 = 0.00186726 * c23;
            const double c102 = 0.004748822 * c23;
            const double c103 = -2. * c41 * c101;
            const double c104 = -0.9308062e-5 * 2. * c24 * c23 + 0.00004482811 * c36 * c23;
            const double c105 = -3. * c86 * c101;
            const double c106 = c34 * c100 + 0.6012244 * (  - c39 * c101)  + c39 * c102 + c38 * c103 + c41 * c104 + c40 * c105;
            const double c107 =  - c7;
            const double c108 =  - c54 * c7;
            const double c109 = c11 * c107 + c9 * c108;
            const double c110 = c50 * c109;
            const double c111 = 2. * c7;
            const double c112 = 0.00186726 * c111;
            const double c113 =  - 0.017270216 * c7;
            const double c114 = -2. * c20 * c112;
            const double c115 = 0.00004482811 * c3 * c111;
            const double c116 = -3. * c63 * c112;
            const double c117 = c6 * c110 + 0.6012244 * (  - c18 * c112)  + c18 * c113 + c17 * c114 + c20 * c115 + c19 * c116;
            const double c118 =  - c28;
            const double c119 =  - c77 * c28;
            const double c120 = c32 * c118 + c30 * c119;
            const double c121 = c73 * c120;
            const double c122 = 2. * c28;
            const double c123 = 0.00186726 * c122;
            const double c124 =  - 0.017270216 * c28;
            const double c125 = -2. * c41 * c123;
            const double c126 = 0.00004482811 * c24 * c122;
            const double c127 = -3. * c86 * c123;
            const double c128 = c27 * c121 + 0.6012244 * (  - c39 * c123)  + c39 * c124 + c38 * c125 + c41 * c126 + c40 * c127;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c21 * c43 + c1 * c65)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c42 * c66 + c22 * c88)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c97 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c22 * c106 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c117 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c22 * c128 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c129 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c130 = std::pow(c4, -3);
            const double c131 = horner(c12, 0.7847988, -12.62193, -75.625764, 219.523, 929.1819, -973.76538, -3177.1488, 1555.46208, 3079.6326, -995.47382);
            const double c132 = taua * -1.66666666666666666666 * c44;
            const double c133 = std::pow(c10, -3);
            const double c134 = 2. * c132;
            const double c135 = 0.00186726 * ( c129 + c134) ;
            const double c136 = std::pow(c16, -5);
            const double c137 = -2. * c130 * c89;
            const double c138 = 0.00186726 * c44;
            const double c139 = -4. * c136 * c92;
            const double c140 = c131 * c109;
            const double c141 = -2. * c133 * c7;
            const double c142 = 2. * c51;
            const double c143 = 0.00186726 * c142;
            const double c144 = -4. * c136 * c112;
            const double c145 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c146 = std::pow(c25, -3);
            const double c147 = horner(c33, 0.7847988, -12.62193, -75.625764, 219.523, 929.1819, -973.76538, -3177.1488, 1555.46208, 3079.6326, -995.47382);
            const double c148 = taub * -1.66666666666666666666 * c67;
            const double c149 = std::pow(c31, -3);
            const double c150 = 2. * c148;
            const double c151 = 0.00186726 * ( c145 + c150) ;
            const double c152 = std::pow(c37, -5);
            const double c153 = -2. * c146 * c98;
            const double c154 = 0.00186726 * c67;
            const double c155 = -4. * c152 * c101;
            const double c156 = c147 * c120;
            const double c157 = -2. * c149 * c28;
            const double c158 = 2. * c74;
            const double c159 = 0.00186726 * c158;
            const double c160 = -4. * c152 * c123;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c43 * c65 + c21 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c65 * c43 + c1 * ( c49 * c57 + c13 * 0.0029041979087353615702 * ( c45 * c48 + c5 * c129 + c48 * c45 + c3 * (  - ( c47 * -2. * c130 * c47 + c46 * 0.0036121864536509472266 * c129) ) )  + c57 * c49 + c6 * ( c56 * c131 * c56 + c50 * ( c53 * c55 + c11 * (  - c132)  + c55 * c53 + c9 * (  - ( c52 * -2. * c133 * c52 + c54 * c132) ) ) )  + 0.6012244 * (  - ( c59 * c61 + c18 * c135) )  + c60 * c61 + c18 * ( 0.004748822 * c129 - 0.017270216 * c132)  + c61 * c60 + c17 * -2. * ( c59 * c64 + c20 * c135)  + c62 * c64 + c20 * ( -0.9308062e-5 * 2. * ( std::pow(c45, 2) + c3 * c129)  + 0.00004482811 * ( c45 * c58 + c15 * c129 + c58 * c45 + c3 * c134) )  + c64 * c62 + c19 * -3. * ( c59 * -4. * c136 * c59 + c63 * c135) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c43 * c97 + c1 * ( c13 * 0.0029041979087353615702 * ( c45 * c90 + c5 * c44 + c48 * c2 + c3 * (  - ( c47 * c137 + c46 * 0.0036121864536509472266 * c44) ) )  + c57 * c91 + 0.6012244 * (  - ( c59 * c94 + c18 * c138) )  + c60 * c94 + c18 * 0.004748822 * c44 + c61 * c93 + c17 * -2. * ( c59 * c96 + c20 * c138)  + c62 * c96 + c20 * ( -0.9308062e-5 * 2. * ( c45 * c2 + c3 * c44)  + 0.00004482811 * ( c15 * c44 + c58 * c2) )  + c64 * c95 + c19 * -3. * ( c59 * c139 + c63 * c138) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c43 * c117 + c1 * ( c49 * c110 + c6 * ( c56 * c140 + c50 * ( c53 * c108 + c11 * (  - c51)  + c55 * c107 + c9 * (  - ( c52 * c141 + c54 * c51) ) ) )  + 0.6012244 * (  - ( c59 * c114 + c18 * c143) )  + c60 * c114 + c18 * (  - 0.017270216 * c51)  + c61 * c113 + c17 * -2. * ( c59 * c116 + c20 * c143)  + c62 * c116 + c20 * 0.00004482811 * ( c45 * c111 + c3 * c142)  + c64 * c115 + c19 * -3. * ( c59 * c144 + c63 * c143) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c66 * c88 + c42 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c88 * c66 + c22 * ( c72 * c80 + c34 * 0.0029041979087353615702 * ( c68 * c71 + c26 * c145 + c71 * c68 + c24 * (  - ( c70 * -2. * c146 * c70 + c69 * 0.0036121864536509472266 * c145) ) )  + c80 * c72 + c27 * ( c79 * c147 * c79 + c73 * ( c76 * c78 + c32 * (  - c148)  + c78 * c76 + c30 * (  - ( c75 * -2. * c149 * c75 + c77 * c148) ) ) )  + 0.6012244 * (  - ( c82 * c84 + c39 * c151) )  + c83 * c84 + c39 * ( 0.004748822 * c145 - 0.017270216 * c148)  + c84 * c83 + c38 * -2. * ( c82 * c87 + c41 * c151)  + c85 * c87 + c41 * ( -0.9308062e-5 * 2. * ( std::pow(c68, 2) + c24 * c145)  + 0.00004482811 * ( c68 * c81 + c36 * c145 + c81 * c68 + c24 * c150) )  + c87 * c85 + c40 * -3. * ( c82 * -4. * c152 * c82 + c86 * c151) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c66 * c106 + c22 * ( c34 * 0.0029041979087353615702 * ( c68 * c99 + c26 * c67 + c71 * c23 + c24 * (  - ( c70 * c153 + c69 * 0.0036121864536509472266 * c67) ) )  + c80 * c100 + 0.6012244 * (  - ( c82 * c103 + c39 * c154) )  + c83 * c103 + c39 * 0.004748822 * c67 + c84 * c102 + c38 * -2. * ( c82 * c105 + c41 * c154)  + c85 * c105 + c41 * ( -0.9308062e-5 * 2. * ( c68 * c23 + c24 * c67)  + 0.00004482811 * ( c36 * c67 + c81 * c23) )  + c87 * c104 + c40 * -3. * ( c82 * c155 + c86 * c154) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c66 * c128 + c22 * ( c72 * c121 + c27 * ( c79 * c156 + c73 * ( c76 * c119 + c32 * (  - c74)  + c78 * c118 + c30 * (  - ( c75 * c157 + c77 * c74) ) ) )  + 0.6012244 * (  - ( c82 * c125 + c39 * c159) )  + c83 * c125 + c39 * (  - 0.017270216 * c74)  + c84 * c124 + c38 * -2. * ( c82 * c127 + c41 * c159)  + c85 * c127 + c41 * 0.00004482811 * ( c68 * c122 + c24 * c158)  + c87 * c126 + c40 * -3. * ( c82 * c160 + c86 * c159) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c13 * 0.0029041979087353615702 * ( c2 * c90 + c90 * c2 + c3 * (  - c89 * c137) )  + 0.6012244 * (  - c92 * c94)  + c93 * c94 + c94 * c93 + c17 * -2. * c92 * c96 + c95 * c96 + c20 * -0.9308062e-5 * 2. * std::pow(c2, 2) + c96 * c95 + c19 * -3. * c92 * c139)  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c91 * c110 + 0.6012244 * (  - c92 * c114)  + c93 * c114 + c94 * c113 + c17 * -2. * c92 * c116 + c95 * c116 + c20 * 0.00004482811 * c2 * c111 + c96 * c115 + c19 * -3. * c92 * c144)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c22 * ( c34 * 0.0029041979087353615702 * ( c23 * c99 + c99 * c23 + c24 * (  - c98 * c153) )  + 0.6012244 * (  - c101 * c103)  + c102 * c103 + c103 * c102 + c38 * -2. * c101 * c105 + c104 * c105 + c41 * -0.9308062e-5 * 2. * std::pow(c23, 2) + c105 * c104 + c40 * -3. * c101 * c155)  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c22 * ( c100 * c121 + 0.6012244 * (  - c101 * c125)  + c102 * c125 + c103 * c124 + c38 * -2. * c101 * c127 + c104 * c127 + c41 * 0.00004482811 * c23 * c122 + c105 * c126 + c40 * -3. * c101 * c160)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c6 * ( c109 * c140 + c50 * ( c107 * c108 + c108 * c107 + c9 * (  - c7 * c141) ) )  + 0.6012244 * (  - c112 * c114)  + c113 * c114 + c114 * c113 + c17 * -2. * c112 * c116 + c115 * c116 + c116 * c115 + c19 * -3. * c112 * c144)  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c22 * ( c27 * ( c120 * c156 + c73 * ( c118 * c119 + c119 * c118 + c30 * (  - c28 * c157) ) )  + 0.6012244 * (  - c123 * c125)  + c124 * c125 + c125 * c124 + c38 * -2. * c123 * c127 + c126 * c127 + c127 * c126 + c40 * -3. * c123 * c160)  : 0.);


            return result;
        }
    }
}

