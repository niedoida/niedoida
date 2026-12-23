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
        XCFunctionalData m08_hx_x_functional(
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
            const double c6 = 0.3612104625279972e-2 * c5 + 0.804;
            const double c7 = std::pow(c6, -1);
            const double c8 = 0.2904132118725098e-2 * c5 * c7 + 1;
            const double c9 = -5. / 3.;
            const double c10 = std::pow(rhoa, c9);
            const double c11 = taua * c10;
            const double c12 = 4.5577998723455969 - c11;
            const double c13 = c11 + 4.5577998723455969;
            const double c14 = std::pow(c13, -1);
            const double c15 = c12 * c14;
            const double c16 = horner(c15, 1.3340172, -9.4751087, -0.12541893e2, 9.1369974, 34.717204, 58.831807, 71.369574, 23.312961, 4.8314679, -6.5044167, -0.14058265e2, 12.88057);
            const double c17 =  - ( 0.2031519487163031e-2 * c5)  / 0.552;
            const double c18 = 1 - 0.552 * std::expm1(c17);
            const double c19 = horner(c15, -0.85631823, 9.2810354, 12.260749, -5.5189665, -0.35534989e2, -0.82049996e2, -0.68586558e2, 36.085694, -9.3740983, -0.59731688e2, 16.587868, 13.993203);
            const double c20 = c8 * c16 + c18 * c19;
            const double c21 = std::pow(rhob, c1);
            const double c22 = std::pow(rhob, c3);
            const double c23 = gammabb * c22;
            const double c24 = 0.3612104625279972e-2 * c23 + 0.804;
            const double c25 = std::pow(c24, -1);
            const double c26 = 0.2904132118725098e-2 * c23 * c25 + 1;
            const double c27 = std::pow(rhob, c9);
            const double c28 = taub * c27;
            const double c29 = 4.5577998723455969 - c28;
            const double c30 = c28 + 4.5577998723455969;
            const double c31 = std::pow(c30, -1);
            const double c32 = c29 * c31;
            const double c33 = horner(c32, 1.3340172, -9.4751087, -0.12541893e2, 9.1369974, 34.717204, 58.831807, 71.369574, 23.312961, 4.8314679, -6.5044167, -0.14058265e2, 12.88057);
            const double c34 =  - ( 0.2031519487163031e-2 * c23)  / 0.552;
            const double c35 = 1 - 0.552 * std::expm1(c34);
            const double c36 = horner(c32, -0.85631823, 9.2810354, 12.260749, -5.5189665, -0.35534989e2, -0.82049996e2, -0.68586558e2, 36.085694, -9.3740983, -0.59731688e2, 16.587868, 13.993203);
            const double c37 = c26 * c33 + c35 * c36;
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
            const double c44 = 0.3612104625279972e-2 * c42;
            const double c45 =  - c43 * c44;
            const double c46 = 0.2904132118725098e-2 * ( c7 * c42 + c5 * c45) ;
            const double c47 = horner(c15, -9.4751087, -0.25083786e2, 0.274109922e2, 0.138868816e3, 0.294159035e3, 0.428217444e3, 0.163190727e3, 0.386517432e2, -0.585397503e2, -0.14058265e3, 0.14168627e3);
            const double c48 = c9 - 1;
            const double c49 = c9 * std::pow(rhoa, c48);
            const double c50 = taua * c49;
            const double c51 =  - c50;
            const double c52 = std::pow(c13, -2);
            const double c53 =  - c52 * c50;
            const double c54 = c14 * c51 + c12 * c53;
            const double c55 = c47 * c54;
            const double c56 = std::exp(c17);
            const double c57 =  - ( 0.2031519487163031e-2 * c42)  / 0.552;
            const double c58 = c56 * c57;
            const double c59 =  - 0.552 * c58;
            const double c60 = horner(c15, 9.2810354, 0.24521498e2, -0.165568995e2, -0.142139956e3, -0.41024998e3, -0.411519348e3, 0.252599858e3, -0.749927864e2, -0.537585192e3, 0.16587868e3, 0.153925233e3);
            const double c61 = c60 * c54;
            const double c62 = c16 * c46 + c8 * c55 + c19 * c59 + c18 * c61;
            const double c63 = c1 * std::pow(rhob, c38);
            const double c64 = c3 * std::pow(rhob, c40);
            const double c65 = gammabb * c64;
            const double c66 = std::pow(c24, -2);
            const double c67 = 0.3612104625279972e-2 * c65;
            const double c68 =  - c66 * c67;
            const double c69 = 0.2904132118725098e-2 * ( c25 * c65 + c23 * c68) ;
            const double c70 = horner(c32, -9.4751087, -0.25083786e2, 0.274109922e2, 0.138868816e3, 0.294159035e3, 0.428217444e3, 0.163190727e3, 0.386517432e2, -0.585397503e2, -0.14058265e3, 0.14168627e3);
            const double c71 = c9 * std::pow(rhob, c48);
            const double c72 = taub * c71;
            const double c73 =  - c72;
            const double c74 = std::pow(c30, -2);
            const double c75 =  - c74 * c72;
            const double c76 = c31 * c73 + c29 * c75;
            const double c77 = c70 * c76;
            const double c78 = std::exp(c34);
            const double c79 =  - ( 0.2031519487163031e-2 * c65)  / 0.552;
            const double c80 = c78 * c79;
            const double c81 =  - 0.552 * c80;
            const double c82 = horner(c32, 9.2810354, 0.24521498e2, -0.165568995e2, -0.142139956e3, -0.41024998e3, -0.411519348e3, 0.252599858e3, -0.749927864e2, -0.537585192e3, 0.16587868e3, 0.153925233e3);
            const double c83 = c82 * c76;
            const double c84 = c33 * c69 + c26 * c77 + c36 * c81 + c35 * c83;
            const double c85 = 0.3612104625279972e-2 * c4;
            const double c86 =  - c43 * c85;
            const double c87 = 0.2904132118725098e-2 * ( c7 * c4 + c5 * c86) ;
            const double c88 =  - ( 0.2031519487163031e-2 * c4)  / 0.552;
            const double c89 = c56 * c88;
            const double c90 =  - 0.552 * c89;
            const double c91 = c16 * c87 + c19 * c90;
            const double c92 = 0.3612104625279972e-2 * c22;
            const double c93 =  - c66 * c92;
            const double c94 = 0.2904132118725098e-2 * ( c25 * c22 + c23 * c93) ;
            const double c95 =  - ( 0.2031519487163031e-2 * c22)  / 0.552;
            const double c96 = c78 * c95;
            const double c97 =  - 0.552 * c96;
            const double c98 = c33 * c94 + c36 * c97;
            const double c99 =  - c10;
            const double c100 =  - c52 * c10;
            const double c101 = c14 * c99 + c12 * c100;
            const double c102 = c47 * c101;
            const double c103 = c60 * c101;
            const double c104 = c8 * c102 + c18 * c103;
            const double c105 =  - c27;
            const double c106 =  - c74 * c27;
            const double c107 = c31 * c105 + c29 * c106;
            const double c108 = c70 * c107;
            const double c109 = c82 * c107;
            const double c110 = c26 * c108 + c35 * c109;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.9305257363491 * ( c20 * c39 + c2 * c62)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.9305257363491 * ( c37 * c63 + c21 * c84)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.9305257363491 * c2 * c91 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.9305257363491 * c21 * c98 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.9305257363491 * c2 * c104 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.9305257363491 * c21 * c110 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c111 = c38 - 1;
            const double c112 = c40 - 1;
            const double c113 = gammaaa * c3 * c40 * std::pow(rhoa, c112);
            const double c114 = std::pow(c6, -3);
            const double c115 = horner(c15, -0.25083786e2, 0.548219844e2, 0.416606448e3, 0.117663614e4, 0.214108722e4, 0.979144362e3, 0.2705622024e3, -0.4683180024e3, -0.126524385e4, 0.14168627e4);
            const double c116 = c48 - 1;
            const double c117 = taua * c9 * c48 * std::pow(rhoa, c116);
            const double c118 = std::pow(c13, -3);
            const double c119 = c51 * c53 + c14 * (  - c117)  + c53 * c51 + c12 * (  - ( c50 * -2 * c118 * c50 + c52 * c117) ) ;
            const double c120 = horner(c15, 0.24521498e2, -0.33113799e2, -0.426419868e3, -0.164099992e4, -0.205759674e4, 0.1515599148e4, -0.5249495048e3, -0.4300681536e4, 0.149290812e4, 0.153925233e4);
            const double c121 = -2 * c114 * c85;
            const double c122 = c115 * c101;
            const double c123 = -2 * c118 * c10;
            const double c124 = c51 * c100 + c14 * (  - c49)  + c53 * c99 + c12 * (  - ( c50 * c123 + c52 * c49) ) ;
            const double c125 = c120 * c101;
            const double c126 = gammabb * c3 * c40 * std::pow(rhob, c112);
            const double c127 = std::pow(c24, -3);
            const double c128 = horner(c32, -0.25083786e2, 0.548219844e2, 0.416606448e3, 0.117663614e4, 0.214108722e4, 0.979144362e3, 0.2705622024e3, -0.4683180024e3, -0.126524385e4, 0.14168627e4);
            const double c129 = taub * c9 * c48 * std::pow(rhob, c116);
            const double c130 = std::pow(c30, -3);
            const double c131 = c73 * c75 + c31 * (  - c129)  + c75 * c73 + c29 * (  - ( c72 * -2 * c130 * c72 + c74 * c129) ) ;
            const double c132 = horner(c32, 0.24521498e2, -0.33113799e2, -0.426419868e3, -0.164099992e4, -0.205759674e4, 0.1515599148e4, -0.5249495048e3, -0.4300681536e4, 0.149290812e4, 0.153925233e4);
            const double c133 = -2 * c127 * c92;
            const double c134 = c128 * c107;
            const double c135 = -2 * c130 * c27;
            const double c136 = c73 * c106 + c31 * (  - c71)  + c75 * c105 + c29 * (  - ( c72 * c135 + c74 * c71) ) ;
            const double c137 = c132 * c107;
            const double c138 = c99 * c100 + c100 * c99 + c12 * (  - c10 * c123) ;
            const double c139 = c105 * c106 + c106 * c105 + c29 * (  - c27 * c135) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.9305257363491 * ( c39 * c62 + c20 * c1 * c38 * std::pow(rhoa, c111) + c62 * c39 + c2 * ( c46 * c55 + c16 * 0.2904132118725098e-2 * ( c42 * c45 + c7 * c113 + c45 * c42 + c5 * (  - ( c44 * -2 * c114 * c44 + c43 * 0.3612104625279972e-2 * c113) ) )  + c55 * c46 + c8 * ( c54 * c115 * c54 + c47 * c119)  + c59 * c61 + c19 * (  - 0.552 * ( c57 * c58 + c56 * (  - ( 0.2031519487163031e-2 * c113)  / 0.552) ) )  + c61 * c59 + c18 * ( c54 * c120 * c54 + c60 * c119) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.9305257363491 * ( c39 * c91 + c2 * ( c16 * 0.2904132118725098e-2 * ( c42 * c86 + c7 * c41 + c45 * c4 + c5 * (  - ( c44 * c121 + c43 * 0.3612104625279972e-2 * c41) ) )  + c55 * c87 + c19 * (  - 0.552 * ( c57 * c89 + c56 * (  - ( 0.2031519487163031e-2 * c41)  / 0.552) ) )  + c61 * c90) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.9305257363491 * ( c39 * c104 + c2 * ( c46 * c102 + c8 * ( c54 * c122 + c47 * c124)  + c59 * c103 + c18 * ( c54 * c125 + c60 * c124) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.9305257363491 * ( c63 * c84 + c37 * c1 * c38 * std::pow(rhob, c111) + c84 * c63 + c21 * ( c69 * c77 + c33 * 0.2904132118725098e-2 * ( c65 * c68 + c25 * c126 + c68 * c65 + c23 * (  - ( c67 * -2 * c127 * c67 + c66 * 0.3612104625279972e-2 * c126) ) )  + c77 * c69 + c26 * ( c76 * c128 * c76 + c70 * c131)  + c81 * c83 + c36 * (  - 0.552 * ( c79 * c80 + c78 * (  - ( 0.2031519487163031e-2 * c126)  / 0.552) ) )  + c83 * c81 + c35 * ( c76 * c132 * c76 + c82 * c131) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.9305257363491 * ( c63 * c98 + c21 * ( c33 * 0.2904132118725098e-2 * ( c65 * c93 + c25 * c64 + c68 * c22 + c23 * (  - ( c67 * c133 + c66 * 0.3612104625279972e-2 * c64) ) )  + c77 * c94 + c36 * (  - 0.552 * ( c79 * c96 + c78 * (  - ( 0.2031519487163031e-2 * c64)  / 0.552) ) )  + c83 * c97) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.9305257363491 * ( c63 * c110 + c21 * ( c69 * c108 + c26 * ( c76 * c134 + c70 * c136)  + c81 * c109 + c35 * ( c76 * c137 + c82 * c136) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.9305257363491 * c2 * ( c16 * 0.2904132118725098e-2 * ( c4 * c86 + c86 * c4 + c5 * (  - c85 * c121) )  + c19 * (  - 0.552 * c88 * c89) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c87 * c102 + c90 * c103)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.9305257363491 * c21 * ( c33 * 0.2904132118725098e-2 * ( c22 * c93 + c93 * c22 + c23 * (  - c92 * c133) )  + c36 * (  - 0.552 * c95 * c96) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.9305257363491 * c21 * ( c94 * c108 + c97 * c109)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.9305257363491 * c2 * ( c8 * ( c101 * c122 + c47 * c138)  + c18 * ( c101 * c125 + c60 * c138) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.9305257363491 * c21 * ( c26 * ( c107 * c134 + c70 * c139)  + c35 * ( c107 * c137 + c82 * c139) )  : 0.);


            return result;
        }
    }
}

