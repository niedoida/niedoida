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
            const double c16 = horner(c15, 0.3987756, 0.2548219, 0.3923994, -2.103655, -6.302147, 10.97615, 30.97273, -0.2318489e2, -0.567348e2, 21.60364, 34.21814, -9.049762);
            const double c17 = c11 - 4.5577998723455969;
            const double c18 = 2 * c17;
            const double c19 = 0.00186726 * ( c5 + c18)  + 1;
            const double c20 = 0.004748822 * c5 - 0.017270216 * c17;
            const double c21 = std::pow(c19, -2);
            const double c22 = -0.000009308062 * std::pow(c5, 2) + 0.00004482811 * c5 * c18;
            const double c23 = std::pow(c19, -3);
            const double c24 = c8 * c16 + 0.6012244 * std::pow(c19, -1) + c20 * c21 + c22 * c23;
            const double c25 = std::pow(rhob, c1);
            const double c26 = std::pow(rhob, c3);
            const double c27 = gammabb * c26;
            const double c28 = 0.3612186453650947e-2 * c27 + 0.804;
            const double c29 = std::pow(c28, -1);
            const double c30 = 0.2904197908735361e-2 * c27 * c29 + 1;
            const double c31 = std::pow(rhob, c9);
            const double c32 = taub * c31;
            const double c33 = 4.5577998723455969 - c32;
            const double c34 = c32 + 4.5577998723455969;
            const double c35 = std::pow(c34, -1);
            const double c36 = c33 * c35;
            const double c37 = horner(c36, 0.3987756, 0.2548219, 0.3923994, -2.103655, -6.302147, 10.97615, 30.97273, -0.2318489e2, -0.567348e2, 21.60364, 34.21814, -9.049762);
            const double c38 = c32 - 4.5577998723455969;
            const double c39 = 2 * c38;
            const double c40 = 0.00186726 * ( c27 + c39)  + 1;
            const double c41 = 0.004748822 * c27 - 0.017270216 * c38;
            const double c42 = std::pow(c40, -2);
            const double c43 = -0.000009308062 * std::pow(c27, 2) + 0.00004482811 * c27 * c39;
            const double c44 = std::pow(c40, -3);
            const double c45 = c30 * c37 + 0.6012244 * std::pow(c40, -1) + c41 * c42 + c43 * c44;
            result.e = (rhoa >= eps ? -0.9305257363491 * c2 * c24 : 0.) + (rhob >= eps ? -0.9305257363491 * c25 * c45 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c46 = c1 - 1;
            const double c47 = c1 * std::pow(rhoa, c46);
            const double c48 = c3 - 1;
            const double c49 = c3 * std::pow(rhoa, c48);
            const double c50 = gammaaa * c49;
            const double c51 = std::pow(c6, -2);
            const double c52 = 0.3612186453650947e-2 * c50;
            const double c53 =  - c51 * c52;
            const double c54 = 0.2904197908735361e-2 * ( c7 * c50 + c5 * c53) ;
            const double c55 = horner(c15, 0.2548219, 0.7847988, -6.310965, -0.25208588e2, 0.5488075e2, 0.18583638e3, -0.16229423e3, -0.4538784e3, 0.19443276e3, 0.3421814e3, -0.99547382e2);
            const double c56 = c9 - 1;
            const double c57 = c9 * std::pow(rhoa, c56);
            const double c58 = taua * c57;
            const double c59 =  - c58;
            const double c60 = std::pow(c13, -2);
            const double c61 =  - c60 * c58;
            const double c62 = c14 * c59 + c12 * c61;
            const double c63 = c55 * c62;
            const double c64 = 2 * c58;
            const double c65 = 0.00186726 * ( c50 + c64) ;
            const double c66 = 0.004748822 * c50 - 0.017270216 * c58;
            const double c67 = -2 * c23 * c65;
            const double c68 = -0.000009308062 * 2 * c5 * c50 + 0.00004482811 * ( c18 * c50 + c5 * c64) ;
            const double c69 = std::pow(c19, -4);
            const double c70 = -3 * c69 * c65;
            const double c71 = c16 * c54 + c8 * c63 + 0.6012244 * (  - c21 * c65)  + c21 * c66 + c20 * c67 + c23 * c68 + c22 * c70;
            const double c72 = c1 * std::pow(rhob, c46);
            const double c73 = c3 * std::pow(rhob, c48);
            const double c74 = gammabb * c73;
            const double c75 = std::pow(c28, -2);
            const double c76 = 0.3612186453650947e-2 * c74;
            const double c77 =  - c75 * c76;
            const double c78 = 0.2904197908735361e-2 * ( c29 * c74 + c27 * c77) ;
            const double c79 = horner(c36, 0.2548219, 0.7847988, -6.310965, -0.25208588e2, 0.5488075e2, 0.18583638e3, -0.16229423e3, -0.4538784e3, 0.19443276e3, 0.3421814e3, -0.99547382e2);
            const double c80 = c9 * std::pow(rhob, c56);
            const double c81 = taub * c80;
            const double c82 =  - c81;
            const double c83 = std::pow(c34, -2);
            const double c84 =  - c83 * c81;
            const double c85 = c35 * c82 + c33 * c84;
            const double c86 = c79 * c85;
            const double c87 = 2 * c81;
            const double c88 = 0.00186726 * ( c74 + c87) ;
            const double c89 = 0.004748822 * c74 - 0.017270216 * c81;
            const double c90 = -2 * c44 * c88;
            const double c91 = -0.000009308062 * 2 * c27 * c74 + 0.00004482811 * ( c39 * c74 + c27 * c87) ;
            const double c92 = std::pow(c40, -4);
            const double c93 = -3 * c92 * c88;
            const double c94 = c37 * c78 + c30 * c86 + 0.6012244 * (  - c42 * c88)  + c42 * c89 + c41 * c90 + c44 * c91 + c43 * c93;
            const double c95 = 0.3612186453650947e-2 * c4;
            const double c96 =  - c51 * c95;
            const double c97 = 0.2904197908735361e-2 * ( c7 * c4 + c5 * c96) ;
            const double c98 = 0.00186726 * c4;
            const double c99 = 0.004748822 * c4;
            const double c100 = -2 * c23 * c98;
            const double c101 = -0.000009308062 * 2 * c5 * c4 + 0.00004482811 * c18 * c4;
            const double c102 = -3 * c69 * c98;
            const double c103 = c16 * c97 + 0.6012244 * (  - c21 * c98)  + c21 * c99 + c20 * c100 + c23 * c101 + c22 * c102;
            const double c104 = 0.3612186453650947e-2 * c26;
            const double c105 =  - c75 * c104;
            const double c106 = 0.2904197908735361e-2 * ( c29 * c26 + c27 * c105) ;
            const double c107 = 0.00186726 * c26;
            const double c108 = 0.004748822 * c26;
            const double c109 = -2 * c44 * c107;
            const double c110 = -0.000009308062 * 2 * c27 * c26 + 0.00004482811 * c39 * c26;
            const double c111 = -3 * c92 * c107;
            const double c112 = c37 * c106 + 0.6012244 * (  - c42 * c107)  + c42 * c108 + c41 * c109 + c44 * c110 + c43 * c111;
            const double c113 =  - c10;
            const double c114 =  - c60 * c10;
            const double c115 = c14 * c113 + c12 * c114;
            const double c116 = c55 * c115;
            const double c117 = 2 * c10;
            const double c118 = 0.00186726 * c117;
            const double c119 =  - 0.017270216 * c10;
            const double c120 = -2 * c23 * c118;
            const double c121 = 0.00004482811 * c5 * c117;
            const double c122 = -3 * c69 * c118;
            const double c123 = c8 * c116 + 0.6012244 * (  - c21 * c118)  + c21 * c119 + c20 * c120 + c23 * c121 + c22 * c122;
            const double c124 =  - c31;
            const double c125 =  - c83 * c31;
            const double c126 = c35 * c124 + c33 * c125;
            const double c127 = c79 * c126;
            const double c128 = 2 * c31;
            const double c129 = 0.00186726 * c128;
            const double c130 =  - 0.017270216 * c31;
            const double c131 = -2 * c44 * c129;
            const double c132 = 0.00004482811 * c27 * c128;
            const double c133 = -3 * c92 * c129;
            const double c134 = c30 * c127 + 0.6012244 * (  - c42 * c129)  + c42 * c130 + c41 * c131 + c44 * c132 + c43 * c133;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c24 * c47 + c2 * c71)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c45 * c72 + c25 * c94)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c103 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c25 * c112 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c123 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c25 * c134 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c135 = c46 - 1;
            const double c136 = c48 - 1;
            const double c137 = gammaaa * c3 * c48 * std::pow(rhoa, c136);
            const double c138 = std::pow(c6, -3);
            const double c139 = horner(c15, 0.7847988, -0.1262193e2, -0.75625764e2, 0.219523e3, 0.9291819e3, -0.97376538e3, -0.31771488e4, 0.155546208e4, 0.30796326e4, -0.99547382e3);
            const double c140 = c56 - 1;
            const double c141 = taua * c9 * c56 * std::pow(rhoa, c140);
            const double c142 = std::pow(c13, -3);
            const double c143 = 2 * c141;
            const double c144 = 0.00186726 * ( c137 + c143) ;
            const double c145 = std::pow(c19, -5);
            const double c146 = -2 * c138 * c95;
            const double c147 = 0.00186726 * c49;
            const double c148 = -4 * c145 * c98;
            const double c149 = c139 * c115;
            const double c150 = -2 * c142 * c10;
            const double c151 = 2 * c57;
            const double c152 = 0.00186726 * c151;
            const double c153 = -4 * c145 * c118;
            const double c154 = gammabb * c3 * c48 * std::pow(rhob, c136);
            const double c155 = std::pow(c28, -3);
            const double c156 = horner(c36, 0.7847988, -0.1262193e2, -0.75625764e2, 0.219523e3, 0.9291819e3, -0.97376538e3, -0.31771488e4, 0.155546208e4, 0.30796326e4, -0.99547382e3);
            const double c157 = taub * c9 * c56 * std::pow(rhob, c140);
            const double c158 = std::pow(c34, -3);
            const double c159 = 2 * c157;
            const double c160 = 0.00186726 * ( c154 + c159) ;
            const double c161 = std::pow(c40, -5);
            const double c162 = -2 * c155 * c104;
            const double c163 = 0.00186726 * c73;
            const double c164 = -4 * c161 * c107;
            const double c165 = c156 * c126;
            const double c166 = -2 * c158 * c31;
            const double c167 = 2 * c80;
            const double c168 = 0.00186726 * c167;
            const double c169 = -4 * c161 * c129;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c47 * c71 + c24 * c1 * c46 * std::pow(rhoa, c135) + c71 * c47 + c2 * ( c54 * c63 + c16 * 0.2904197908735361e-2 * ( c50 * c53 + c7 * c137 + c53 * c50 + c5 * (  - ( c52 * -2 * c138 * c52 + c51 * 0.3612186453650947e-2 * c137) ) )  + c63 * c54 + c8 * ( c62 * c139 * c62 + c55 * ( c59 * c61 + c14 * (  - c141)  + c61 * c59 + c12 * (  - ( c58 * -2 * c142 * c58 + c60 * c141) ) ) )  + 0.6012244 * (  - ( c65 * c67 + c21 * c144) )  + c66 * c67 + c21 * ( 0.004748822 * c137 - 0.017270216 * c141)  + c67 * c66 + c20 * -2 * ( c65 * c70 + c23 * c144)  + c68 * c70 + c23 * ( -0.000009308062 * 2 * ( std::pow(c50, 2) + c5 * c137)  + 0.00004482811 * ( c50 * c64 + c18 * c137 + c64 * c50 + c5 * c143) )  + c70 * c68 + c22 * -3 * ( c65 * -4 * c145 * c65 + c69 * c144) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c47 * c103 + c2 * ( c16 * 0.2904197908735361e-2 * ( c50 * c96 + c7 * c49 + c53 * c4 + c5 * (  - ( c52 * c146 + c51 * 0.3612186453650947e-2 * c49) ) )  + c63 * c97 + 0.6012244 * (  - ( c65 * c100 + c21 * c147) )  + c66 * c100 + c21 * 0.004748822 * c49 + c67 * c99 + c20 * -2 * ( c65 * c102 + c23 * c147)  + c68 * c102 + c23 * ( -0.000009308062 * 2 * ( c50 * c4 + c5 * c49)  + 0.00004482811 * ( c18 * c49 + c64 * c4) )  + c70 * c101 + c22 * -3 * ( c65 * c148 + c69 * c147) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c47 * c123 + c2 * ( c54 * c116 + c8 * ( c62 * c149 + c55 * ( c59 * c114 + c14 * (  - c57)  + c61 * c113 + c12 * (  - ( c58 * c150 + c60 * c57) ) ) )  + 0.6012244 * (  - ( c65 * c120 + c21 * c152) )  + c66 * c120 + c21 * (  - 0.017270216 * c57)  + c67 * c119 + c20 * -2 * ( c65 * c122 + c23 * c152)  + c68 * c122 + c23 * 0.00004482811 * ( c50 * c117 + c5 * c151)  + c70 * c121 + c22 * -3 * ( c65 * c153 + c69 * c152) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c72 * c94 + c45 * c1 * c46 * std::pow(rhob, c135) + c94 * c72 + c25 * ( c78 * c86 + c37 * 0.2904197908735361e-2 * ( c74 * c77 + c29 * c154 + c77 * c74 + c27 * (  - ( c76 * -2 * c155 * c76 + c75 * 0.3612186453650947e-2 * c154) ) )  + c86 * c78 + c30 * ( c85 * c156 * c85 + c79 * ( c82 * c84 + c35 * (  - c157)  + c84 * c82 + c33 * (  - ( c81 * -2 * c158 * c81 + c83 * c157) ) ) )  + 0.6012244 * (  - ( c88 * c90 + c42 * c160) )  + c89 * c90 + c42 * ( 0.004748822 * c154 - 0.017270216 * c157)  + c90 * c89 + c41 * -2 * ( c88 * c93 + c44 * c160)  + c91 * c93 + c44 * ( -0.000009308062 * 2 * ( std::pow(c74, 2) + c27 * c154)  + 0.00004482811 * ( c74 * c87 + c39 * c154 + c87 * c74 + c27 * c159) )  + c93 * c91 + c43 * -3 * ( c88 * -4 * c161 * c88 + c92 * c160) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c72 * c112 + c25 * ( c37 * 0.2904197908735361e-2 * ( c74 * c105 + c29 * c73 + c77 * c26 + c27 * (  - ( c76 * c162 + c75 * 0.3612186453650947e-2 * c73) ) )  + c86 * c106 + 0.6012244 * (  - ( c88 * c109 + c42 * c163) )  + c89 * c109 + c42 * 0.004748822 * c73 + c90 * c108 + c41 * -2 * ( c88 * c111 + c44 * c163)  + c91 * c111 + c44 * ( -0.000009308062 * 2 * ( c74 * c26 + c27 * c73)  + 0.00004482811 * ( c39 * c73 + c87 * c26) )  + c93 * c110 + c43 * -3 * ( c88 * c164 + c92 * c163) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c72 * c134 + c25 * ( c78 * c127 + c30 * ( c85 * c165 + c79 * ( c82 * c125 + c35 * (  - c80)  + c84 * c124 + c33 * (  - ( c81 * c166 + c83 * c80) ) ) )  + 0.6012244 * (  - ( c88 * c131 + c42 * c168) )  + c89 * c131 + c42 * (  - 0.017270216 * c80)  + c90 * c130 + c41 * -2 * ( c88 * c133 + c44 * c168)  + c91 * c133 + c44 * 0.00004482811 * ( c74 * c128 + c27 * c167)  + c93 * c132 + c43 * -3 * ( c88 * c169 + c92 * c168) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( c16 * 0.2904197908735361e-2 * ( c4 * c96 + c96 * c4 + c5 * (  - c95 * c146) )  + 0.6012244 * (  - c98 * c100)  + c99 * c100 + c100 * c99 + c20 * -2 * c98 * c102 + c101 * c102 + c23 * -0.000009308062 * 2 * std::pow(c4, 2) + c102 * c101 + c22 * -3 * c98 * c148)  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c97 * c116 + 0.6012244 * (  - c98 * c120)  + c99 * c120 + c100 * c119 + c20 * -2 * c98 * c122 + c101 * c122 + c23 * 0.00004482811 * c4 * c117 + c102 * c121 + c22 * -3 * c98 * c153)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c25 * ( c37 * 0.2904197908735361e-2 * ( c26 * c105 + c105 * c26 + c27 * (  - c104 * c162) )  + 0.6012244 * (  - c107 * c109)  + c108 * c109 + c109 * c108 + c41 * -2 * c107 * c111 + c110 * c111 + c44 * -0.000009308062 * 2 * std::pow(c26, 2) + c111 * c110 + c43 * -3 * c107 * c164)  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c25 * ( c106 * c127 + 0.6012244 * (  - c107 * c131)  + c108 * c131 + c109 * c130 + c41 * -2 * c107 * c133 + c110 * c133 + c44 * 0.00004482811 * c26 * c128 + c111 * c132 + c43 * -3 * c107 * c169)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c8 * ( c115 * c149 + c55 * ( c113 * c114 + c114 * c113 + c12 * (  - c10 * c150) ) )  + 0.6012244 * (  - c118 * c120)  + c119 * c120 + c120 * c119 + c20 * -2 * c118 * c122 + c121 * c122 + c122 * c121 + c22 * -3 * c118 * c153)  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c25 * ( c30 * ( c126 * c165 + c79 * ( c124 * c125 + c125 * c124 + c33 * (  - c31 * c166) ) )  + 0.6012244 * (  - c129 * c131)  + c130 * c131 + c131 * c130 + c41 * -2 * c129 * c133 + c132 * c133 + c133 * c132 + c43 * -3 * c129 * c169)  : 0.);


            return result;
        }
    }
}

