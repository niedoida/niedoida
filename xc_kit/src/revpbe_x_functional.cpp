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
        XCFunctionalData revpbe_x_functional(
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

            const double c1 = std::sqrt(4. * gammaaa);
            const double c2 = 0.5 * c1;
            const double c3 = std::pow(Pi, 2);
            const double c4 = 2. * rhoa;
            const double c5 = 3. * c3 * c4;
            const double c6 = std::pow(c5, 0.33333333333333333333);
            const double c7 = c6 * c4;
            const double c8 = c2 / c7;
            const double c9 = ( 0.2195149727645171 * std::pow(c8, 2))  / 1.245 + 1.;
            const double c10 = 2.245 - 1.245 / c9;
            const double c11 = 0.75 * c6;
            const double c12 = rhoa * c11;
            const double c13 = std::sqrt(4. * gammabb);
            const double c14 = 0.5 * c13;
            const double c15 = 2. * rhob;
            const double c16 = 3. * c3 * c15;
            const double c17 = std::pow(c16, 0.33333333333333333333);
            const double c18 = c17 * c15;
            const double c19 = c14 / c18;
            const double c20 = ( 0.2195149727645171 * std::pow(c19, 2))  / 1.245 + 1.;
            const double c21 = 2.245 - 1.245 / c20;
            const double c22 = 0.75 * c17;
            const double c23 = rhob * c22;
            result.e = (rhoa >= eps ?  - ( c10 * c12)  / Pi : 0.) + (rhob >= eps ?  - ( c21 * c23)  / Pi : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c24 = 3. * 2. * c3;
            const double c25 = 0.33333333333333333333 * std::pow(c5, -0.66666666666666666666) * c24;
            const double c26 = c4 * c25 + 2. * c6;
            const double c27 =  - c26 * c2;
            const double c28 = std::pow(c7, 2);
            const double c29 = c27 / c28;
            const double c30 = 0.80321285140562248996 * 0.2195149727645171 * 2. * c8 * c29;
            const double c31 = -1.245 * c30;
            const double c32 = std::pow(c9, 2);
            const double c33 =  - c31 / c32;
            const double c34 = 0.75 * c25;
            const double c35 = c11 + rhoa * c34;
            const double c36 = 0.33333333333333333333 * std::pow(c16, -0.66666666666666666666) * c24;
            const double c37 = c15 * c36 + 2. * c17;
            const double c38 =  - c37 * c14;
            const double c39 = std::pow(c18, 2);
            const double c40 = c38 / c39;
            const double c41 = 0.80321285140562248996 * 0.2195149727645171 * 2. * c19 * c40;
            const double c42 = -1.245 * c41;
            const double c43 = std::pow(c20, 2);
            const double c44 =  - c42 / c43;
            const double c45 = 0.75 * c36;
            const double c46 = c22 + rhob * c45;
            const double c47 = 2. / c1;
            const double c48 = 0.5 * c47;
            const double c49 = c48 / c7;
            const double c50 = 0.80321285140562248996 * 0.2195149727645171 * 2. * c8 * c49;
            const double c51 = -1.245 * c50;
            const double c52 =  - c51 / c32;
            const double c53 = 2. / c13;
            const double c54 = 0.5 * c53;
            const double c55 = c54 / c18;
            const double c56 = 0.80321285140562248996 * 0.2195149727645171 * 2. * c19 * c55;
            const double c57 = -1.245 * c56;
            const double c58 =  - c57 / c43;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c12 * c33 + c10 * c35)  / Pi : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c23 * c44 + c21 * c46)  / Pi : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c12 * c52)  / Pi : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c23 * c58)  / Pi : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c59 = 2. * c25;
            const double c60 = 0.33333333333333333333 * c24 * -0.66666666666666666666 * std::pow(c5, -1.66666666666666666666) * c24;
            const double c61 = c59 + c4 * c60 + c59;
            const double c62 =  - c2 * c61;
            const double c63 = 2. * c7 * c26;
            const double c64 = c63 * c27;
            const double c65 = std::pow(c28, 2);
            const double c66 = c62 / c28 - c64 / c65;
            const double c67 = 0.80321285140562248996 * 0.2195149727645171 * 2. * ( std::pow(c29, 2) + c8 * c66) ;
            const double c68 = -1.245 * c67;
            const double c69 = 2. * c9 * c30;
            const double c70 = c69 * c31;
            const double c71 = std::pow(c32, 2);
            const double c72 =  - ( c68 / c32 - c70 / c71) ;
            const double c73 = 0.75 * c60;
            const double c74 = c34 + c34 + rhoa * c73;
            const double c75 =  - c26 * c48;
            const double c76 = c75 / c28;
            const double c77 = 0.80321285140562248996 * 0.2195149727645171 * 2. * ( c29 * c49 + c8 * c76) ;
            const double c78 = -1.245 * c77;
            const double c79 = 2. * c9 * c50;
            const double c80 = c79 * c31;
            const double c81 =  - ( c78 / c32 - c80 / c71) ;
            const double c82 = 2. * c36;
            const double c83 = 0.33333333333333333333 * c24 * -0.66666666666666666666 * std::pow(c16, -1.66666666666666666666) * c24;
            const double c84 = c82 + c15 * c83 + c82;
            const double c85 =  - c14 * c84;
            const double c86 = 2. * c18 * c37;
            const double c87 = c86 * c38;
            const double c88 = std::pow(c39, 2);
            const double c89 = c85 / c39 - c87 / c88;
            const double c90 = 0.80321285140562248996 * 0.2195149727645171 * 2. * ( std::pow(c40, 2) + c19 * c89) ;
            const double c91 = -1.245 * c90;
            const double c92 = 2. * c20 * c41;
            const double c93 = c92 * c42;
            const double c94 = std::pow(c43, 2);
            const double c95 =  - ( c91 / c43 - c93 / c94) ;
            const double c96 = 0.75 * c83;
            const double c97 = c45 + c45 + rhob * c96;
            const double c98 =  - c37 * c54;
            const double c99 = c98 / c39;
            const double c100 = 0.80321285140562248996 * 0.2195149727645171 * 2. * ( c40 * c55 + c19 * c99) ;
            const double c101 = -1.245 * c100;
            const double c102 = 2. * c20 * c56;
            const double c103 = c102 * c42;
            const double c104 =  - ( c101 / c43 - c103 / c94) ;
            const double c105 = -2. * c47;
            const double c106 = std::pow(c1, 2);
            const double c107 = c105 / c106;
            const double c108 = 0.5 * c107;
            const double c109 = c108 / c7;
            const double c110 = 0.80321285140562248996 * 0.2195149727645171 * 2. * ( std::pow(c49, 2) + c8 * c109) ;
            const double c111 = -1.245 * c110;
            const double c112 = c79 * c51;
            const double c113 =  - ( c111 / c32 - c112 / c71) ;
            const double c114 = -2. * c53;
            const double c115 = std::pow(c13, 2);
            const double c116 = c114 / c115;
            const double c117 = 0.5 * c116;
            const double c118 = c117 / c18;
            const double c119 = 0.80321285140562248996 * 0.2195149727645171 * 2. * ( std::pow(c55, 2) + c19 * c118) ;
            const double c120 = -1.245 * c119;
            const double c121 = c102 * c57;
            const double c122 =  - ( c120 / c43 - c121 / c94) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c33 * c35 + c12 * c72 + c35 * c33 + c10 * c74)  / Pi : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c12 * c81 + c35 * c52)  / Pi : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c44 * c46 + c23 * c95 + c46 * c44 + c21 * c97)  / Pi : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c23 * c104 + c46 * c58)  / Pi : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c12 * c113)  / Pi : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c23 * c122)  / Pi : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c123 = c35 * c72;
            const double c124 = c33 * c74;
            const double c125 = 2. * c60;
            const double c126 = 0.33333333333333333333 * c24 * -0.66666666666666666666 * c24 * -1.66666666666666666666 * std::pow(c5, -2.66666666666666666666) * c24;
            const double c127 = c63 * c62;
            const double c128 = c69 * c68;
            const double c129 = std::pow(c71, 2);
            const double c130 = c35 * c81;
            const double c131 = 2. * c32 * c79;
            const double c132 = c79 * c78;
            const double c133 = 2. * ( std::pow(c50, 2) + c9 * c110) ;
            const double c134 = c46 * c95;
            const double c135 = c44 * c97;
            const double c136 = 2. * c83;
            const double c137 = 0.33333333333333333333 * c24 * -0.66666666666666666666 * c24 * -1.66666666666666666666 * std::pow(c16, -2.66666666666666666666) * c24;
            const double c138 = c86 * c85;
            const double c139 = c92 * c91;
            const double c140 = std::pow(c94, 2);
            const double c141 = c46 * c104;
            const double c142 = 2. * c43 * c102;
            const double c143 = c102 * c101;
            const double c144 = 2. * ( std::pow(c56, 2) + c20 * c119) ;
            const double c145 = c79 * c111;
            const double c146 = c102 * c120;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c123 + c124 + c72 * c35 + c12 * (  - ( ( -1.245 * 0.80321285140562248996 * 0.2195149727645171 * 2. * ( 2. * c29 * c66 + c66 * c29 + c8 * ( (  - c2 * ( c125 + c125 + c4 * c126 + c125) )  / c28 - c127 / c65 - ( ( c27 * 2. * ( std::pow(c26, 2) + c7 * c61)  + c127)  / c65 - ( 2. * c28 * c63 * c64)  / std::pow(c65, 2)) ) ) )  / c32 - c128 / c71 - ( ( c31 * 2. * ( std::pow(c30, 2) + c9 * c67)  + c128)  / c71 - ( 2. * c32 * c69 * c70)  / c129) ) )  + c124 + c123 + c74 * c33 + c10 * ( c73 + c73 + c73 + rhoa * 0.75 * c126) )  / Pi : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c130 + c12 * (  - ( ( -1.245 * 0.80321285140562248996 * 0.2195149727645171 * 2. * ( 2. * c29 * c76 + c66 * c49 + c8 * ( (  - c61 * c48)  / c28 - ( c63 * c75)  / c65) ) )  / c32 - ( c79 * c68)  / c71 - ( ( c31 * 2. * ( c30 * c50 + c9 * c77)  + c69 * c78)  / c71 - ( c131 * c70)  / c129) ) )  + c130 + c74 * c52)  / Pi : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c12 * (  - ( ( -1.245 * 0.80321285140562248996 * 0.2195149727645171 * 2. * ( c49 * c76 + c29 * c109 + c76 * c49 + c8 * (  - c26 * c108)  / c28) )  / c32 - c132 / c71 - ( ( c31 * c133 + c132)  / c71 - ( c131 * c80)  / c129) ) )  + c35 * c113)  / Pi : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c134 + c135 + c95 * c46 + c23 * (  - ( ( -1.245 * 0.80321285140562248996 * 0.2195149727645171 * 2. * ( 2. * c40 * c89 + c89 * c40 + c19 * ( (  - c14 * ( c136 + c136 + c15 * c137 + c136) )  / c39 - c138 / c88 - ( ( c38 * 2. * ( std::pow(c37, 2) + c18 * c84)  + c138)  / c88 - ( 2. * c39 * c86 * c87)  / std::pow(c88, 2)) ) ) )  / c43 - c139 / c94 - ( ( c42 * 2. * ( std::pow(c41, 2) + c20 * c90)  + c139)  / c94 - ( 2. * c43 * c92 * c93)  / c140) ) )  + c135 + c134 + c97 * c44 + c21 * ( c96 + c96 + c96 + rhob * 0.75 * c137) )  / Pi : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c141 + c23 * (  - ( ( -1.245 * 0.80321285140562248996 * 0.2195149727645171 * 2. * ( 2. * c40 * c99 + c89 * c55 + c19 * ( (  - c84 * c54)  / c39 - ( c86 * c98)  / c88) ) )  / c43 - ( c102 * c91)  / c94 - ( ( c42 * 2. * ( c41 * c56 + c20 * c100)  + c92 * c101)  / c94 - ( c142 * c93)  / c140) ) )  + c141 + c97 * c58)  / Pi : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c23 * (  - ( ( -1.245 * 0.80321285140562248996 * 0.2195149727645171 * 2. * ( c55 * c99 + c40 * c118 + c99 * c55 + c19 * (  - c37 * c117)  / c39) )  / c43 - c143 / c94 - ( ( c42 * c144 + c143)  / c94 - ( c142 * c103)  / c140) ) )  + c46 * c122)  / Pi : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - ( c12 * (  - ( ( -1.245 * 0.80321285140562248996 * 0.2195149727645171 * 2. * ( 2. * c49 * c109 + c109 * c49 + c8 * ( 0.5 * ( ( -2. * c107)  / c106 - ( 2. * c1 * c47 * c105)  / std::pow(c106, 2)) )  / c7) )  / c32 - c145 / c71 - ( ( c51 * c133 + c145)  / c71 - ( c131 * c112)  / c129) ) ) )  / Pi : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - ( c23 * (  - ( ( -1.245 * 0.80321285140562248996 * 0.2195149727645171 * 2. * ( 2. * c55 * c118 + c118 * c55 + c19 * ( 0.5 * ( ( -2. * c116)  / c115 - ( 2. * c13 * c53 * c114)  / std::pow(c115, 2)) )  / c18) )  / c43 - c146 / c94 - ( ( c57 * c144 + c146)  / c94 - ( c142 * c121)  / c140) ) ) )  / Pi : 0.);


            return result;
        }
    }
}

