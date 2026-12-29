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
        XCFunctionalData scan_x_functional(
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
            const double c4 = 0.016455307846020557507 * c3;
            const double c5 = std::pow(c4, 2);
            const double c6 = std::exp( - 0.016238677546860576521 * c3);
            const double c7 = std::pow(rhoa, -1.66666666666666666666);
            const double c8 = taua * c7 - c3 / 8.;
            const double c9 = c8 / 4.55779987234559713728;
            const double c10 = 1. - c9;
            const double c11 = std::pow(c10, 2);
            const double c12 = std::exp( - 0.5 * c11);
            const double c13 = 0.0025774290527626390281 * c3 + 0.1208304597359457206828 * c10 * c12;
            const double c14 = 0.002031519487163031791 * c3 + 0.1218315102059958027 * c5 * c6 + std::pow(c13, 2);
            const double c15 = c14 + 0.065;
            const double c16 = std::pow(c15, -1);
            const double c17 = 0.065 * c14 * c16 + 1.;
            const double c18 = std::exp(0.8 / c10);
            const double c19 = 0.667 * c8;
            const double c20 = 4.55779987234559713728 * c10;
            const double c21 = std::exp( - c19 / c20);
            const double c22 = (c9 >= 1.01 ?  - 1.24 * c18 : (0.99 >= c9 ? c21 : 0.));
            const double c23 = 1. - c22;
            const double c24 = c17 * c23 + 1.174 * c22;
            const double c25 =  - 4.9479 * std::pow(c4, -0.25);
            const double c26 = (c4 >= 1.0e-8 ?  - std::expm1(c25) : 1.);
            const double c27 = c24 * c26;
            const double c28 = std::pow(rhob, 1.33333333333333333333);
            const double c29 = std::pow(rhob, -2.66666666666666666666);
            const double c30 = gammabb * c29;
            const double c31 = 0.016455307846020557507 * c30;
            const double c32 = std::pow(c31, 2);
            const double c33 = std::exp( - 0.016238677546860576521 * c30);
            const double c34 = std::pow(rhob, -1.66666666666666666666);
            const double c35 = taub * c34 - c30 / 8.;
            const double c36 = c35 / 4.55779987234559713728;
            const double c37 = 1. - c36;
            const double c38 = std::pow(c37, 2);
            const double c39 = std::exp( - 0.5 * c38);
            const double c40 = 0.0025774290527626390281 * c30 + 0.1208304597359457206828 * c37 * c39;
            const double c41 = 0.002031519487163031791 * c30 + 0.1218315102059958027 * c32 * c33 + std::pow(c40, 2);
            const double c42 = c41 + 0.065;
            const double c43 = std::pow(c42, -1);
            const double c44 = 0.065 * c41 * c43 + 1.;
            const double c45 = std::exp(0.8 / c37);
            const double c46 = 0.667 * c35;
            const double c47 = 4.55779987234559713728 * c37;
            const double c48 = std::exp( - c46 / c47);
            const double c49 = (c36 >= 1.01 ?  - 1.24 * c45 : (0.99 >= c36 ? c48 : 0.));
            const double c50 = 1. - c49;
            const double c51 = c44 * c50 + 1.174 * c49;
            const double c52 =  - 4.9479 * std::pow(c31, -0.25);
            const double c53 = (c31 >= 1.0e-8 ?  - std::expm1(c52) : 1.);
            const double c54 = c51 * c53;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c27 : 0.) + (rhob >= eps ? -0.930525736349100025 * c28 * c54 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c55 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c56 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c57 = gammaaa * c56;
            const double c58 = 0.016455307846020557507 * c57;
            const double c59 = 2. * c4 * c58;
            const double c60 =  - 0.016238677546860576521 * c57;
            const double c61 = c6 * c60;
            const double c62 = -1.66666666666666666666 * c2;
            const double c63 = taua * c62 - c57 / 8.;
            const double c64 =  - 0.21940410461360743342 * c63;
            const double c65 = 2. * c10 * c64;
            const double c66 =  - 0.5 * c65;
            const double c67 = c12 * c66;
            const double c68 = 0.0025774290527626390281 * c57 + 0.12083045973594572068 * ( c12 * c64 + c10 * c67) ;
            const double c69 = 0.002031519487163031791 * c57 + 0.1218315102059958027 * ( c6 * c59 + c5 * c61)  + 2. * c13 * c68;
            const double c70 = std::pow(c15, -2);
            const double c71 =  - c70 * c69;
            const double c72 = 0.065 * ( c16 * c69 + c14 * c71) ;
            const double c73 = -0.8 * c64;
            const double c74 = c73 / c11;
            const double c75 = c18 * c74;
            const double c76 = 0.667 * c63;
            const double c77 = 4.55779987234559713728 * c64;
            const double c78 = c77 * c19;
            const double c79 = std::pow(c20, 2);
            const double c80 =  - ( c76 / c20 - c78 / c79) ;
            const double c81 = c21 * c80;
            const double c82 = (c9 >= 1.01 ?  - 1.24 * c75 : (0.99 >= c9 ? c81 : 0.));
            const double c83 =  - c82;
            const double c84 = c23 * c72 + c17 * c83 + 1.174 * c82;
            const double c85 = std::exp(c25);
            const double c86 = std::pow(c4, -1.25);
            const double c87 =  - 4.9479 * -0.25 * c86 * c58;
            const double c88 = c85 * c87;
            const double c89 = (c4 >= 1.0e-8 ?  - c88 : 0.);
            const double c90 = c26 * c84 + c24 * c89;
            const double c91 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c92 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c93 = gammabb * c92;
            const double c94 = 0.016455307846020557507 * c93;
            const double c95 = 2. * c31 * c94;
            const double c96 =  - 0.016238677546860576521 * c93;
            const double c97 = c33 * c96;
            const double c98 = -1.66666666666666666666 * c29;
            const double c99 = taub * c98 - c93 / 8.;
            const double c100 =  - 0.21940410461360743342 * c99;
            const double c101 = 2. * c37 * c100;
            const double c102 =  - 0.5 * c101;
            const double c103 = c39 * c102;
            const double c104 = 0.0025774290527626390281 * c93 + 0.12083045973594572068 * ( c39 * c100 + c37 * c103) ;
            const double c105 = 0.002031519487163031791 * c93 + 0.1218315102059958027 * ( c33 * c95 + c32 * c97)  + 2. * c40 * c104;
            const double c106 = std::pow(c42, -2);
            const double c107 =  - c106 * c105;
            const double c108 = 0.065 * ( c43 * c105 + c41 * c107) ;
            const double c109 = -0.8 * c100;
            const double c110 = c109 / c38;
            const double c111 = c45 * c110;
            const double c112 = 0.667 * c99;
            const double c113 = 4.55779987234559713728 * c100;
            const double c114 = c113 * c46;
            const double c115 = std::pow(c47, 2);
            const double c116 =  - ( c112 / c47 - c114 / c115) ;
            const double c117 = c48 * c116;
            const double c118 = (c36 >= 1.01 ?  - 1.24 * c111 : (0.99 >= c36 ? c117 : 0.));
            const double c119 =  - c118;
            const double c120 = c50 * c108 + c44 * c119 + 1.174 * c118;
            const double c121 = std::exp(c52);
            const double c122 = std::pow(c31, -1.25);
            const double c123 =  - 4.9479 * -0.25 * c122 * c94;
            const double c124 = c121 * c123;
            const double c125 = (c31 >= 1.0e-8 ?  - c124 : 0.);
            const double c126 = c53 * c120 + c51 * c125;
            const double c127 = 0.016455307846020557507 * c2;
            const double c128 = 2. * c4 * c127;
            const double c129 =  - 0.016238677546860576521 * c2;
            const double c130 = c6 * c129;
            const double c131 =  - c2 / 8.;
            const double c132 =  - 0.21940410461360743342 * c131;
            const double c133 = 2. * c10 * c132;
            const double c134 =  - 0.5 * c133;
            const double c135 = c12 * c134;
            const double c136 = 0.0025774290527626390281 * c2 + 0.12083045973594572068 * ( c12 * c132 + c10 * c135) ;
            const double c137 = 0.002031519487163031791 * c2 + 0.1218315102059958027 * ( c6 * c128 + c5 * c130)  + 2. * c13 * c136;
            const double c138 =  - c70 * c137;
            const double c139 = 0.065 * ( c16 * c137 + c14 * c138) ;
            const double c140 = -0.8 * c132;
            const double c141 = c140 / c11;
            const double c142 = c18 * c141;
            const double c143 = 0.667 * c131;
            const double c144 = 4.55779987234559713728 * c132;
            const double c145 = c144 * c19;
            const double c146 =  - ( c143 / c20 - c145 / c79) ;
            const double c147 = c21 * c146;
            const double c148 = (c9 >= 1.01 ?  - 1.24 * c142 : (0.99 >= c9 ? c147 : 0.));
            const double c149 =  - c148;
            const double c150 = c23 * c139 + c17 * c149 + 1.174 * c148;
            const double c151 =  - 4.9479 * -0.25 * c86 * c127;
            const double c152 = c85 * c151;
            const double c153 = (c4 >= 1.0e-8 ?  - c152 : 0.);
            const double c154 = c26 * c150 + c24 * c153;
            const double c155 = 0.016455307846020557507 * c29;
            const double c156 = 2. * c31 * c155;
            const double c157 =  - 0.016238677546860576521 * c29;
            const double c158 = c33 * c157;
            const double c159 =  - c29 / 8.;
            const double c160 =  - 0.21940410461360743342 * c159;
            const double c161 = 2. * c37 * c160;
            const double c162 =  - 0.5 * c161;
            const double c163 = c39 * c162;
            const double c164 = 0.0025774290527626390281 * c29 + 0.12083045973594572068 * ( c39 * c160 + c37 * c163) ;
            const double c165 = 0.002031519487163031791 * c29 + 0.1218315102059958027 * ( c33 * c156 + c32 * c158)  + 2. * c40 * c164;
            const double c166 =  - c106 * c165;
            const double c167 = 0.065 * ( c43 * c165 + c41 * c166) ;
            const double c168 = -0.8 * c160;
            const double c169 = c168 / c38;
            const double c170 = c45 * c169;
            const double c171 = 0.667 * c159;
            const double c172 = 4.55779987234559713728 * c160;
            const double c173 = c172 * c46;
            const double c174 =  - ( c171 / c47 - c173 / c115) ;
            const double c175 = c48 * c174;
            const double c176 = (c36 >= 1.01 ?  - 1.24 * c170 : (0.99 >= c36 ? c175 : 0.));
            const double c177 =  - c176;
            const double c178 = c50 * c167 + c44 * c177 + 1.174 * c176;
            const double c179 =  - 4.9479 * -0.25 * c122 * c155;
            const double c180 = c121 * c179;
            const double c181 = (c31 >= 1.0e-8 ?  - c180 : 0.);
            const double c182 = c53 * c178 + c51 * c181;
            const double c183 =  - 0.21940410461360743342 * c7;
            const double c184 = 2. * c10 * c183;
            const double c185 =  - 0.5 * c184;
            const double c186 = c12 * c185;
            const double c187 = 0.12083045973594572068 * ( c12 * c183 + c10 * c186) ;
            const double c188 = 2. * c13 * c187;
            const double c189 =  - c70 * c188;
            const double c190 = 0.065 * ( c16 * c188 + c14 * c189) ;
            const double c191 = -0.8 * c183;
            const double c192 = c191 / c11;
            const double c193 = c18 * c192;
            const double c194 = 0.667 * c7;
            const double c195 = 4.55779987234559713728 * c183;
            const double c196 = c195 * c19;
            const double c197 =  - ( c194 / c20 - c196 / c79) ;
            const double c198 = c21 * c197;
            const double c199 = (c9 >= 1.01 ?  - 1.24 * c193 : (0.99 >= c9 ? c198 : 0.));
            const double c200 =  - c199;
            const double c201 = c23 * c190 + c17 * c200 + 1.174 * c199;
            const double c202 = c26 * c201;
            const double c203 =  - 0.21940410461360743342 * c34;
            const double c204 = 2. * c37 * c203;
            const double c205 =  - 0.5 * c204;
            const double c206 = c39 * c205;
            const double c207 = 0.12083045973594572068 * ( c39 * c203 + c37 * c206) ;
            const double c208 = 2. * c40 * c207;
            const double c209 =  - c106 * c208;
            const double c210 = 0.065 * ( c43 * c208 + c41 * c209) ;
            const double c211 = -0.8 * c203;
            const double c212 = c211 / c38;
            const double c213 = c45 * c212;
            const double c214 = 0.667 * c34;
            const double c215 = 4.55779987234559713728 * c203;
            const double c216 = c215 * c46;
            const double c217 =  - ( c214 / c47 - c216 / c115) ;
            const double c218 = c48 * c217;
            const double c219 = (c36 >= 1.01 ?  - 1.24 * c213 : (0.99 >= c36 ? c218 : 0.));
            const double c220 =  - c219;
            const double c221 = c50 * c210 + c44 * c220 + 1.174 * c219;
            const double c222 = c53 * c221;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c27 * c55 + c1 * c90)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c54 * c91 + c28 * c126)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c154 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c28 * c182 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c202 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c28 * c222 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c223 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c224 = 0.016455307846020557507 * c223;
            const double c225 = taua * -1.66666666666666666666 * c56 - c223 / 8.;
            const double c226 =  - 0.21940410461360743342 * c225;
            const double c227 = 0.002031519487163031791 * c223 + 0.1218315102059958027 * ( c59 * c61 + c6 * 2. * ( std::pow(c58, 2) + c4 * c224)  + c61 * c59 + c5 * ( c60 * c61 + c6 * (  - 0.016238677546860576521 * c223) ) )  + 2. * ( std::pow(c68, 2) + c13 * ( 0.0025774290527626390281 * c223 + 0.12083045973594572068 * ( c64 * c67 + c12 * c226 + c67 * c64 + c10 * ( c66 * c67 + c12 * (  - 0.5 * 2. * ( std::pow(c64, 2) + c10 * c226) ) ) ) ) ) ;
            const double c228 = std::pow(c15, -3);
            const double c229 = std::pow(c11, 2);
            const double c230 = c77 * c76;
            const double c231 = std::pow(c79, 2);
            const double c232 = (c9 >= 1.01 ?  - 1.24 * ( c74 * c75 + c18 * ( ( -0.8 * c226)  / c11 - ( c65 * c73)  / c229) )  : (0.99 >= c9 ? c80 * c81 + c21 * (  - ( ( 0.667 * c225)  / c20 - c230 / c79 - ( ( c19 * 4.55779987234559713728 * c226 + c230)  / c79 - ( 2. * c20 * c77 * c78)  / c231) ) )  : 0.));
            const double c233 = std::pow(c4, -2.25);
            const double c234 = 0.016455307846020557507 * c56;
            const double c235 =  - c56 / 8.;
            const double c236 =  - 0.21940410461360743342 * c235;
            const double c237 = 0.002031519487163031791 * c56 + 0.1218315102059958027 * ( c59 * c130 + c6 * 2. * ( c58 * c127 + c4 * c234)  + c61 * c128 + c5 * ( c60 * c130 + c6 * (  - 0.016238677546860576521 * c56) ) )  + 2. * ( c68 * c136 + c13 * ( 0.0025774290527626390281 * c56 + 0.12083045973594572068 * ( c64 * c135 + c12 * c236 + c67 * c132 + c10 * ( c66 * c135 + c12 * (  - 0.5 * 2. * ( c64 * c132 + c10 * c236) ) ) ) ) ) ;
            const double c238 = -2. * c228 * c137;
            const double c239 = 2. * c20 * c144;
            const double c240 = (c9 >= 1.01 ?  - 1.24 * ( c74 * c142 + c18 * ( ( -0.8 * c236)  / c11 - ( c133 * c73)  / c229) )  : (0.99 >= c9 ? c80 * c147 + c21 * (  - ( ( 0.667 * c235)  / c20 - ( c144 * c76)  / c79 - ( ( c19 * 4.55779987234559713728 * c236 + c77 * c143)  / c79 - ( c239 * c78)  / c231) ) )  : 0.));
            const double c241 = -1.25 * c233 * c127;
            const double c242 =  - 0.21940410461360743342 * c62;
            const double c243 = 2. * ( c68 * c187 + c13 * 0.12083045973594572068 * ( c64 * c186 + c12 * c242 + c67 * c183 + c10 * ( c66 * c186 + c12 * (  - 0.5 * 2. * ( c64 * c183 + c10 * c242) ) ) ) ) ;
            const double c244 = -2. * c228 * c188;
            const double c245 = 2. * c20 * c195;
            const double c246 = (c9 >= 1.01 ?  - 1.24 * ( c74 * c193 + c18 * ( ( -0.8 * c242)  / c11 - ( c184 * c73)  / c229) )  : (0.99 >= c9 ? c80 * c198 + c21 * (  - ( ( 0.667 * c62)  / c20 - ( c195 * c76)  / c79 - ( ( c19 * 4.55779987234559713728 * c242 + c77 * c194)  / c79 - ( c245 * c78)  / c231) ) )  : 0.));
            const double c247 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c248 = 0.016455307846020557507 * c247;
            const double c249 = taub * -1.66666666666666666666 * c92 - c247 / 8.;
            const double c250 =  - 0.21940410461360743342 * c249;
            const double c251 = 0.002031519487163031791 * c247 + 0.1218315102059958027 * ( c95 * c97 + c33 * 2. * ( std::pow(c94, 2) + c31 * c248)  + c97 * c95 + c32 * ( c96 * c97 + c33 * (  - 0.016238677546860576521 * c247) ) )  + 2. * ( std::pow(c104, 2) + c40 * ( 0.0025774290527626390281 * c247 + 0.12083045973594572068 * ( c100 * c103 + c39 * c250 + c103 * c100 + c37 * ( c102 * c103 + c39 * (  - 0.5 * 2. * ( std::pow(c100, 2) + c37 * c250) ) ) ) ) ) ;
            const double c252 = std::pow(c42, -3);
            const double c253 = std::pow(c38, 2);
            const double c254 = c113 * c112;
            const double c255 = std::pow(c115, 2);
            const double c256 = (c36 >= 1.01 ?  - 1.24 * ( c110 * c111 + c45 * ( ( -0.8 * c250)  / c38 - ( c101 * c109)  / c253) )  : (0.99 >= c36 ? c116 * c117 + c48 * (  - ( ( 0.667 * c249)  / c47 - c254 / c115 - ( ( c46 * 4.55779987234559713728 * c250 + c254)  / c115 - ( 2. * c47 * c113 * c114)  / c255) ) )  : 0.));
            const double c257 = std::pow(c31, -2.25);
            const double c258 = 0.016455307846020557507 * c92;
            const double c259 =  - c92 / 8.;
            const double c260 =  - 0.21940410461360743342 * c259;
            const double c261 = 0.002031519487163031791 * c92 + 0.1218315102059958027 * ( c95 * c158 + c33 * 2. * ( c94 * c155 + c31 * c258)  + c97 * c156 + c32 * ( c96 * c158 + c33 * (  - 0.016238677546860576521 * c92) ) )  + 2. * ( c104 * c164 + c40 * ( 0.0025774290527626390281 * c92 + 0.12083045973594572068 * ( c100 * c163 + c39 * c260 + c103 * c160 + c37 * ( c102 * c163 + c39 * (  - 0.5 * 2. * ( c100 * c160 + c37 * c260) ) ) ) ) ) ;
            const double c262 = -2. * c252 * c165;
            const double c263 = 2. * c47 * c172;
            const double c264 = (c36 >= 1.01 ?  - 1.24 * ( c110 * c170 + c45 * ( ( -0.8 * c260)  / c38 - ( c161 * c109)  / c253) )  : (0.99 >= c36 ? c116 * c175 + c48 * (  - ( ( 0.667 * c259)  / c47 - ( c172 * c112)  / c115 - ( ( c46 * 4.55779987234559713728 * c260 + c113 * c171)  / c115 - ( c263 * c114)  / c255) ) )  : 0.));
            const double c265 = -1.25 * c257 * c155;
            const double c266 =  - 0.21940410461360743342 * c98;
            const double c267 = 2. * ( c104 * c207 + c40 * 0.12083045973594572068 * ( c100 * c206 + c39 * c266 + c103 * c203 + c37 * ( c102 * c206 + c39 * (  - 0.5 * 2. * ( c100 * c203 + c37 * c266) ) ) ) ) ;
            const double c268 = -2. * c252 * c208;
            const double c269 = 2. * c47 * c215;
            const double c270 = (c36 >= 1.01 ?  - 1.24 * ( c110 * c213 + c45 * ( ( -0.8 * c266)  / c38 - ( c204 * c109)  / c253) )  : (0.99 >= c36 ? c116 * c218 + c48 * (  - ( ( 0.667 * c98)  / c47 - ( c215 * c112)  / c115 - ( ( c46 * 4.55779987234559713728 * c266 + c113 * c214)  / c115 - ( c269 * c114)  / c255) ) )  : 0.));
            const double c271 = 0.1218315102059958027 * ( c128 * c130 + c6 * 2. * std::pow(c127, 2) + c130 * c128 + c5 * c129 * c130)  + 2. * ( std::pow(c136, 2) + c13 * 0.12083045973594572068 * ( c132 * c135 + c135 * c132 + c10 * ( c134 * c135 + c12 * (  - 0.5 * 2. * std::pow(c132, 2)) ) ) ) ;
            const double c272 = c144 * c143;
            const double c273 = (c9 >= 1.01 ?  - 1.24 * ( c141 * c142 + c18 * (  - c133 * c140)  / c229)  : (0.99 >= c9 ? c146 * c147 + c21 * (  - ( (  - c272)  / c79 - ( c272 / c79 - ( c239 * c145)  / c231) ) )  : 0.));
            const double c274 = 2. * ( c136 * c187 + c13 * 0.12083045973594572068 * ( c132 * c186 + c135 * c183 + c10 * ( c134 * c186 + c12 * (  - 0.5 * 2. * c132 * c183) ) ) ) ;
            const double c275 = (c9 >= 1.01 ?  - 1.24 * ( c141 * c193 + c18 * (  - c184 * c140)  / c229)  : (0.99 >= c9 ? c146 * c198 + c21 * (  - ( (  - c195 * c143)  / c79 - ( ( c144 * c194)  / c79 - ( c245 * c145)  / c231) ) )  : 0.));
            const double c276 = 0.1218315102059958027 * ( c156 * c158 + c33 * 2. * std::pow(c155, 2) + c158 * c156 + c32 * c157 * c158)  + 2. * ( std::pow(c164, 2) + c40 * 0.12083045973594572068 * ( c160 * c163 + c163 * c160 + c37 * ( c162 * c163 + c39 * (  - 0.5 * 2. * std::pow(c160, 2)) ) ) ) ;
            const double c277 = c172 * c171;
            const double c278 = (c36 >= 1.01 ?  - 1.24 * ( c169 * c170 + c45 * (  - c161 * c168)  / c253)  : (0.99 >= c36 ? c174 * c175 + c48 * (  - ( (  - c277)  / c115 - ( c277 / c115 - ( c263 * c173)  / c255) ) )  : 0.));
            const double c279 = 2. * ( c164 * c207 + c40 * 0.12083045973594572068 * ( c160 * c206 + c163 * c203 + c37 * ( c162 * c206 + c39 * (  - 0.5 * 2. * c160 * c203) ) ) ) ;
            const double c280 = (c36 >= 1.01 ?  - 1.24 * ( c169 * c213 + c45 * (  - c204 * c168)  / c253)  : (0.99 >= c36 ? c174 * c218 + c48 * (  - ( (  - c215 * c171)  / c115 - ( ( c172 * c214)  / c115 - ( c269 * c173)  / c255) ) )  : 0.));
            const double c281 = 2. * ( std::pow(c187, 2) + c13 * 0.12083045973594572068 * ( c183 * c186 + c186 * c183 + c10 * ( c185 * c186 + c12 * (  - 0.5 * 2. * std::pow(c183, 2)) ) ) ) ;
            const double c282 = c195 * c194;
            const double c283 = (c9 >= 1.01 ?  - 1.24 * ( c192 * c193 + c18 * (  - c184 * c191)  / c229)  : (0.99 >= c9 ? c197 * c198 + c21 * (  - ( (  - c282)  / c79 - ( c282 / c79 - ( c245 * c196)  / c231) ) )  : 0.));
            const double c284 = 2. * ( std::pow(c207, 2) + c40 * 0.12083045973594572068 * ( c203 * c206 + c206 * c203 + c37 * ( c205 * c206 + c39 * (  - 0.5 * 2. * std::pow(c203, 2)) ) ) ) ;
            const double c285 = c215 * c214;
            const double c286 = (c36 >= 1.01 ?  - 1.24 * ( c212 * c213 + c45 * (  - c204 * c211)  / c253)  : (0.99 >= c36 ? c217 * c218 + c48 * (  - ( (  - c285)  / c115 - ( c285 / c115 - ( c269 * c216)  / c255) ) )  : 0.));
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c55 * c90 + c27 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c90 * c55 + c1 * ( c84 * c89 + c26 * ( c72 * c83 + c23 * 0.065 * ( c69 * c71 + c16 * c227 + c71 * c69 + c14 * (  - ( c69 * -2. * c228 * c69 + c70 * c227) ) )  + c83 * c72 + c17 * (  - c232)  + 1.174 * c232)  + c89 * c84 + c24 * (c4 >= 1.0e-8 ?  - ( c87 * c88 + c85 * (  - 4.9479 * -0.25 * ( c58 * -1.25 * c233 * c58 + c86 * c224) ) )  : 0.)) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c55 * c154 + c1 * ( c84 * c153 + c26 * ( c72 * c149 + c23 * 0.065 * ( c69 * c138 + c16 * c237 + c71 * c137 + c14 * (  - ( c69 * c238 + c70 * c237) ) )  + c83 * c139 + c17 * (  - c240)  + 1.174 * c240)  + c89 * c150 + c24 * (c4 >= 1.0e-8 ?  - ( c87 * c152 + c85 * (  - 4.9479 * -0.25 * ( c58 * c241 + c86 * c234) ) )  : 0.)) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c55 * c202 + c1 * ( c26 * ( c72 * c200 + c23 * 0.065 * ( c69 * c189 + c16 * c243 + c71 * c188 + c14 * (  - ( c69 * c244 + c70 * c243) ) )  + c83 * c190 + c17 * (  - c246)  + 1.174 * c246)  + c89 * c201) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c91 * c126 + c54 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c126 * c91 + c28 * ( c120 * c125 + c53 * ( c108 * c119 + c50 * 0.065 * ( c105 * c107 + c43 * c251 + c107 * c105 + c41 * (  - ( c105 * -2. * c252 * c105 + c106 * c251) ) )  + c119 * c108 + c44 * (  - c256)  + 1.174 * c256)  + c125 * c120 + c51 * (c31 >= 1.0e-8 ?  - ( c123 * c124 + c121 * (  - 4.9479 * -0.25 * ( c94 * -1.25 * c257 * c94 + c122 * c248) ) )  : 0.)) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c91 * c182 + c28 * ( c120 * c181 + c53 * ( c108 * c177 + c50 * 0.065 * ( c105 * c166 + c43 * c261 + c107 * c165 + c41 * (  - ( c105 * c262 + c106 * c261) ) )  + c119 * c167 + c44 * (  - c264)  + 1.174 * c264)  + c125 * c178 + c51 * (c31 >= 1.0e-8 ?  - ( c123 * c180 + c121 * (  - 4.9479 * -0.25 * ( c94 * c265 + c122 * c258) ) )  : 0.)) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c91 * c222 + c28 * ( c53 * ( c108 * c220 + c50 * 0.065 * ( c105 * c209 + c43 * c267 + c107 * c208 + c41 * (  - ( c105 * c268 + c106 * c267) ) )  + c119 * c210 + c44 * (  - c270)  + 1.174 * c270)  + c125 * c221) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c150 * c153 + c26 * ( c139 * c149 + c23 * 0.065 * ( c137 * c138 + c16 * c271 + c138 * c137 + c14 * (  - ( c137 * c238 + c70 * c271) ) )  + c149 * c139 + c17 * (  - c273)  + 1.174 * c273)  + c153 * c150 + c24 * (c4 >= 1.0e-8 ?  - ( c151 * c152 + c85 * (  - 4.9479 * -0.25 * c127 * c241) )  : 0.))  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c26 * ( c139 * c200 + c23 * 0.065 * ( c137 * c189 + c16 * c274 + c138 * c188 + c14 * (  - ( c137 * c244 + c70 * c274) ) )  + c149 * c190 + c17 * (  - c275)  + 1.174 * c275)  + c153 * c201)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c28 * ( c178 * c181 + c53 * ( c167 * c177 + c50 * 0.065 * ( c165 * c166 + c43 * c276 + c166 * c165 + c41 * (  - ( c165 * c262 + c106 * c276) ) )  + c177 * c167 + c44 * (  - c278)  + 1.174 * c278)  + c181 * c178 + c51 * (c31 >= 1.0e-8 ?  - ( c179 * c180 + c121 * (  - 4.9479 * -0.25 * c155 * c265) )  : 0.))  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c28 * ( c53 * ( c167 * c220 + c50 * 0.065 * ( c165 * c209 + c43 * c279 + c166 * c208 + c41 * (  - ( c165 * c268 + c106 * c279) ) )  + c177 * c210 + c44 * (  - c280)  + 1.174 * c280)  + c181 * c221)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * c26 * ( c190 * c200 + c23 * 0.065 * ( c188 * c189 + c16 * c281 + c189 * c188 + c14 * (  - ( c188 * c244 + c70 * c281) ) )  + c200 * c190 + c17 * (  - c283)  + 1.174 * c283)  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c28 * c53 * ( c210 * c220 + c50 * 0.065 * ( c208 * c209 + c43 * c284 + c209 * c208 + c41 * (  - ( c208 * c268 + c106 * c284) ) )  + c220 * c210 + c44 * (  - c286)  + 1.174 * c286)  : 0.);


            return result;
        }
    }
}

