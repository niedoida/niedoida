/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated file, do not modify
#include "xc_kit/xc_functionals.hpp"

#include <cmath>
#include <limits>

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

            const double c1 = std::sqrt(4 * gammaaa);
            const double c2 = std::pow(Pi, 2);
            const double c3 = 2 * rhoa;
            const double c4 = 3. * c2 * c3;
            const double c5 = 1. / 3.;
            const double c6 = std::pow(c4, c5);
            const double c7 = 2. * c6 * c3;
            const double c8 = c1 / c7;
            const double c9 = ( 0.2195149727645171 * std::pow(c8, 2))  / 1.245 + 1;
            const double c10 = 2.245 - 1.245 / c9;
            const double c11 = 3. * c6;
            const double c12 = rhoa * c11;
            const double c13 = 4. * Pi;
            const double c14 = std::sqrt(4 * gammabb);
            const double c15 = 2 * rhob;
            const double c16 = 3. * c2 * c15;
            const double c17 = std::pow(c16, c5);
            const double c18 = 2. * c17 * c15;
            const double c19 = c14 / c18;
            const double c20 = ( 0.2195149727645171 * std::pow(c19, 2))  / 1.245 + 1;
            const double c21 = 2.245 - 1.245 / c20;
            const double c22 = 3. * c17;
            const double c23 = rhob * c22;
            result.e = (rhoa >= eps ?  - ( c10 * c12)  / c13 : 0.) + (rhob >= eps ?  - ( c21 * c23)  / c13 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c24 = c5 - 1;
            const double c25 = 3. * 2 * c2;
            const double c26 = c5 * std::pow(c4, c24) * c25;
            const double c27 = 2. * ( c3 * c26 + 2 * c6) ;
            const double c28 =  - c27 * c1;
            const double c29 = std::pow(c7, 2);
            const double c30 = c28 / c29;
            const double c31 = ( 0.2195149727645171 * 2 * c8 * c30)  / 1.245;
            const double c32 = -1.245 * c31;
            const double c33 = std::pow(c9, 2);
            const double c34 =  - c32 / c33;
            const double c35 = 3. * c26;
            const double c36 = c11 + rhoa * c35;
            const double c37 = c5 * std::pow(c16, c24) * c25;
            const double c38 = 2. * ( c15 * c37 + 2 * c17) ;
            const double c39 =  - c38 * c14;
            const double c40 = std::pow(c18, 2);
            const double c41 = c39 / c40;
            const double c42 = ( 0.2195149727645171 * 2 * c19 * c41)  / 1.245;
            const double c43 = -1.245 * c42;
            const double c44 = std::pow(c20, 2);
            const double c45 =  - c43 / c44;
            const double c46 = 3. * c37;
            const double c47 = c22 + rhob * c46;
            const double c48 = 2 / c1;
            const double c49 = c48 / c7;
            const double c50 = ( 0.2195149727645171 * 2 * c8 * c49)  / 1.245;
            const double c51 = -1.245 * c50;
            const double c52 =  - c51 / c33;
            const double c53 = 2 / c14;
            const double c54 = c53 / c18;
            const double c55 = ( 0.2195149727645171 * 2 * c19 * c54)  / 1.245;
            const double c56 = -1.245 * c55;
            const double c57 =  - c56 / c44;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c12 * c34 + c10 * c36)  / c13 : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c23 * c45 + c21 * c47)  / c13 : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c12 * c52)  / c13 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c23 * c57)  / c13 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c58 = 2 * c26;
            const double c59 = c24 - 1;
            const double c60 = c25 * c5 * c24 * std::pow(c4, c59) * c25;
            const double c61 = 2. * ( c58 + c3 * c60 + c58) ;
            const double c62 =  - c1 * c61;
            const double c63 = 2 * c7 * c27;
            const double c64 = c63 * c28;
            const double c65 = std::pow(c29, 2);
            const double c66 = c62 / c29 - c64 / c65;
            const double c67 = ( 0.2195149727645171 * 2 * ( std::pow(c30, 2) + c8 * c66) )  / 1.245;
            const double c68 = -1.245 * c67;
            const double c69 = 2 * c9 * c31;
            const double c70 = c69 * c32;
            const double c71 = std::pow(c33, 2);
            const double c72 =  - ( c68 / c33 - c70 / c71) ;
            const double c73 = 3. * c60;
            const double c74 = c35 + c35 + rhoa * c73;
            const double c75 =  - c27 * c48;
            const double c76 = c75 / c29;
            const double c77 = ( 0.2195149727645171 * 2 * ( c30 * c49 + c8 * c76) )  / 1.245;
            const double c78 = -1.245 * c77;
            const double c79 = 2 * c9 * c50;
            const double c80 = c79 * c32;
            const double c81 =  - ( c78 / c33 - c80 / c71) ;
            const double c82 = 2 * c37;
            const double c83 = c25 * c5 * c24 * std::pow(c16, c59) * c25;
            const double c84 = 2. * ( c82 + c15 * c83 + c82) ;
            const double c85 =  - c14 * c84;
            const double c86 = 2 * c18 * c38;
            const double c87 = c86 * c39;
            const double c88 = std::pow(c40, 2);
            const double c89 = c85 / c40 - c87 / c88;
            const double c90 = ( 0.2195149727645171 * 2 * ( std::pow(c41, 2) + c19 * c89) )  / 1.245;
            const double c91 = -1.245 * c90;
            const double c92 = 2 * c20 * c42;
            const double c93 = c92 * c43;
            const double c94 = std::pow(c44, 2);
            const double c95 =  - ( c91 / c44 - c93 / c94) ;
            const double c96 = 3. * c83;
            const double c97 = c46 + c46 + rhob * c96;
            const double c98 =  - c38 * c53;
            const double c99 = c98 / c40;
            const double c100 = ( 0.2195149727645171 * 2 * ( c41 * c54 + c19 * c99) )  / 1.245;
            const double c101 = -1.245 * c100;
            const double c102 = 2 * c20 * c55;
            const double c103 = c102 * c43;
            const double c104 =  - ( c101 / c44 - c103 / c94) ;
            const double c105 = -2 * c48;
            const double c106 = std::pow(c1, 2);
            const double c107 = c105 / c106;
            const double c108 = c107 / c7;
            const double c109 = ( 0.2195149727645171 * 2 * ( std::pow(c49, 2) + c8 * c108) )  / 1.245;
            const double c110 = -1.245 * c109;
            const double c111 = c79 * c51;
            const double c112 =  - ( c110 / c33 - c111 / c71) ;
            const double c113 = -2 * c53;
            const double c114 = std::pow(c14, 2);
            const double c115 = c113 / c114;
            const double c116 = c115 / c18;
            const double c117 = ( 0.2195149727645171 * 2 * ( std::pow(c54, 2) + c19 * c116) )  / 1.245;
            const double c118 = -1.245 * c117;
            const double c119 = c102 * c56;
            const double c120 =  - ( c118 / c44 - c119 / c94) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c34 * c36 + c12 * c72 + c36 * c34 + c10 * c74)  / c13 : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c12 * c81 + c36 * c52)  / c13 : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c45 * c47 + c23 * c95 + c47 * c45 + c21 * c97)  / c13 : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c23 * c104 + c47 * c57)  / c13 : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c12 * c112)  / c13 : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c23 * c120)  / c13 : 0.);


            if (n < 3)
                return result;

            // Third derivatives

            const double c121 = c36 * c72;
            const double c122 = c34 * c74;
            const double c123 = 2 * c60;
            const double c124 = c59 - 1;
            const double c125 = c25 * c5 * c25 * c24 * c59 * std::pow(c4, c124) * c25;
            const double c126 = c63 * c62;
            const double c127 = c69 * c68;
            const double c128 = std::pow(c71, 2);
            const double c129 = c36 * c81;
            const double c130 = 2 * c33 * c79;
            const double c131 = c79 * c78;
            const double c132 = 2 * ( std::pow(c50, 2) + c9 * c109) ;
            const double c133 = c47 * c95;
            const double c134 = c45 * c97;
            const double c135 = 2 * c83;
            const double c136 = c25 * c5 * c25 * c24 * c59 * std::pow(c16, c124) * c25;
            const double c137 = c86 * c85;
            const double c138 = c92 * c91;
            const double c139 = std::pow(c94, 2);
            const double c140 = c47 * c104;
            const double c141 = 2 * c44 * c102;
            const double c142 = c102 * c101;
            const double c143 = 2 * ( std::pow(c55, 2) + c20 * c117) ;
            const double c144 = c79 * c110;
            const double c145 = c102 * c118;
            if (rhoa >= eps)
                result.d3e_drarara = (rhoa >= eps ?  - ( c121 + c122 + c72 * c36 + c12 * (  - ( ( -1.245 * ( 0.2195149727645171 * 2 * ( 2 * c30 * c66 + c66 * c30 + c8 * ( (  - c1 * 2. * ( c123 + c123 + c3 * c125 + c123) )  / c29 - c126 / c65 - ( ( c28 * 2 * ( std::pow(c27, 2) + c7 * c61)  + c126)  / c65 - ( 2 * c29 * c63 * c64)  / std::pow(c65, 2)) ) ) )  / 1.245)  / c33 - c127 / c71 - ( ( c32 * 2 * ( std::pow(c31, 2) + c9 * c67)  + c127)  / c71 - ( 2 * c33 * c69 * c70)  / c128) ) )  + c122 + c121 + c74 * c34 + c10 * ( c73 + c73 + c73 + rhoa * 3. * c125) )  / c13 : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = (rhoa >= eps ?  - ( c129 + c12 * (  - ( ( -1.245 * ( 0.2195149727645171 * 2 * ( 2 * c30 * c76 + c66 * c49 + c8 * ( (  - c61 * c48)  / c29 - ( c63 * c75)  / c65) ) )  / 1.245)  / c33 - ( c79 * c68)  / c71 - ( ( c32 * 2 * ( c31 * c50 + c9 * c77)  + c69 * c78)  / c71 - ( c130 * c70)  / c128) ) )  + c129 + c74 * c52)  / c13 : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = (rhoa >= eps ?  - ( c12 * (  - ( ( -1.245 * ( 0.2195149727645171 * 2 * ( c49 * c76 + c30 * c108 + c76 * c49 + c8 * (  - c27 * c107)  / c29) )  / 1.245)  / c33 - c131 / c71 - ( ( c32 * c132 + c131)  / c71 - ( c130 * c80)  / c128) ) )  + c36 * c112)  / c13 : 0.);
            if (rhob >= eps)
                result.d3e_drbrbrb = (rhob >= eps ?  - ( c133 + c134 + c95 * c47 + c23 * (  - ( ( -1.245 * ( 0.2195149727645171 * 2 * ( 2 * c41 * c89 + c89 * c41 + c19 * ( (  - c14 * 2. * ( c135 + c135 + c15 * c136 + c135) )  / c40 - c137 / c88 - ( ( c39 * 2 * ( std::pow(c38, 2) + c18 * c84)  + c137)  / c88 - ( 2 * c40 * c86 * c87)  / std::pow(c88, 2)) ) ) )  / 1.245)  / c44 - c138 / c94 - ( ( c43 * 2 * ( std::pow(c42, 2) + c20 * c90)  + c138)  / c94 - ( 2 * c44 * c92 * c93)  / c139) ) )  + c134 + c133 + c97 * c45 + c21 * ( c96 + c96 + c96 + rhob * 3. * c136) )  / c13 : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = (rhob >= eps ?  - ( c140 + c23 * (  - ( ( -1.245 * ( 0.2195149727645171 * 2 * ( 2 * c41 * c99 + c89 * c54 + c19 * ( (  - c84 * c53)  / c40 - ( c86 * c98)  / c88) ) )  / 1.245)  / c44 - ( c102 * c91)  / c94 - ( ( c43 * 2 * ( c42 * c55 + c20 * c100)  + c92 * c101)  / c94 - ( c141 * c93)  / c139) ) )  + c140 + c97 * c57)  / c13 : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = (rhob >= eps ?  - ( c23 * (  - ( ( -1.245 * ( 0.2195149727645171 * 2 * ( c54 * c99 + c41 * c116 + c99 * c54 + c19 * (  - c38 * c115)  / c40) )  / 1.245)  / c44 - c142 / c94 - ( ( c43 * c143 + c142)  / c94 - ( c141 * c103)  / c139) ) )  + c47 * c120)  / c13 : 0.);
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = (rhoa >= eps ?  - ( c12 * (  - ( ( -1.245 * ( 0.2195149727645171 * 2 * ( 2 * c49 * c108 + c108 * c49 + c8 * ( ( -2 * c107)  / c106 - ( 2 * c1 * c48 * c105)  / std::pow(c106, 2))  / c7) )  / 1.245)  / c33 - c144 / c71 - ( ( c51 * c132 + c144)  / c71 - ( c130 * c111)  / c128) ) ) )  / c13 : 0.);
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = (rhob >= eps ?  - ( c23 * (  - ( ( -1.245 * ( 0.2195149727645171 * 2 * ( 2 * c54 * c116 + c116 * c54 + c19 * ( ( -2 * c115)  / c114 - ( 2 * c14 * c53 * c113)  / std::pow(c114, 2))  / c18) )  / 1.245)  / c44 - c145 / c94 - ( ( c56 * c143 + c145)  / c94 - ( c141 * c119)  / c139) ) ) )  / c13 : 0.);


            return result;
        }
    }
}

