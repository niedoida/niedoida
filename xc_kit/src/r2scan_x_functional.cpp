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
        XCFunctionalData r2scan_x_functional(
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
            const double c5 = std::exp( - 58.88045974722154299212 * std::pow(c4, 2));
            const double c6 = -0.12082102608832064571 * c5 + 0.12345679012345679012;
            const double c7 = c6 * c4;
            const double c8 = c7 + 0.065;
            const double c9 = std::pow(c8, -1);
            const double c10 = 0.065 * c7 * c9;
            const double c11 = std::pow(rhoa, -1.66666666666666666666);
            const double c12 = taua * c11 - c3 / 8.;
            const double c13 = 0.000125 * c3 + 4.55779987234559713728;
            const double c14 = std::pow(c13, -1);
            const double c15 = c12 * c14;
            const double c16 = 0.667 * c15;
            const double c17 = 1. - c15;
            const double c18 = std::exp( - c16 / c17);
            const double c19 = std::exp(0.8 / c17);
            const double c20 = (0 >= c15 ? c18 : (2.5 >= c15 ? horner(c15, 1., -0.667, -0.4445555, -0.66308660104933727, 1.451297044489773403, -0.887998041596667199, 0.23452894147857145, -0.023185843322340385) :  - 1.24 * c19));
            const double c21 = 1.174 - ( c10 + 1.) ;
            const double c22 = c10 + c20 * c21 + 1.;
            const double c23 =  - 4.9479 * std::pow(c4, -0.25);
            const double c24 = (c4 >= 1.0e-8 ?  - std::expm1(c23) : 1.);
            const double c25 = c22 * c24;
            const double c26 = std::pow(rhob, 1.33333333333333333333);
            const double c27 = std::pow(rhob, -2.66666666666666666666);
            const double c28 = gammabb * c27;
            const double c29 = 0.016455307846020557507 * c28;
            const double c30 = std::exp( - 58.88045974722154299212 * std::pow(c29, 2));
            const double c31 = -0.12082102608832064571 * c30 + 0.12345679012345679012;
            const double c32 = c31 * c29;
            const double c33 = c32 + 0.065;
            const double c34 = std::pow(c33, -1);
            const double c35 = 0.065 * c32 * c34;
            const double c36 = std::pow(rhob, -1.66666666666666666666);
            const double c37 = taub * c36 - c28 / 8.;
            const double c38 = 0.000125 * c28 + 4.55779987234559713728;
            const double c39 = std::pow(c38, -1);
            const double c40 = c37 * c39;
            const double c41 = 0.667 * c40;
            const double c42 = 1. - c40;
            const double c43 = std::exp( - c41 / c42);
            const double c44 = std::exp(0.8 / c42);
            const double c45 = (0 >= c40 ? c43 : (2.5 >= c40 ? horner(c40, 1., -0.667, -0.4445555, -0.66308660104933727, 1.451297044489773403, -0.887998041596667199, 0.23452894147857145, -0.023185843322340385) :  - 1.24 * c44));
            const double c46 = 1.174 - ( c35 + 1.) ;
            const double c47 = c35 + c45 * c46 + 1.;
            const double c48 =  - 4.9479 * std::pow(c29, -0.25);
            const double c49 = (c29 >= 1.0e-8 ?  - std::expm1(c48) : 1.);
            const double c50 = c47 * c49;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c25 : 0.) + (rhob >= eps ? -0.930525736349100025 * c26 * c50 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c51 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c52 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c53 = gammaaa * c52;
            const double c54 = 0.016455307846020557507 * c53;
            const double c55 =  - 58.88045974722154299212 * 2. * c4 * c54;
            const double c56 = c5 * c55;
            const double c57 = -0.12082102608832064571 * c56;
            const double c58 = c4 * c57 + c6 * c54;
            const double c59 = std::pow(c8, -2);
            const double c60 =  - c59 * c58;
            const double c61 = 0.065 * ( c9 * c58 + c7 * c60) ;
            const double c62 = -1.66666666666666666666 * c2;
            const double c63 = taua * c62 - c53 / 8.;
            const double c64 = std::pow(c13, -2);
            const double c65 = 0.000125 * c53;
            const double c66 =  - c64 * c65;
            const double c67 = c14 * c63 + c12 * c66;
            const double c68 = 0.667 * c67;
            const double c69 =  - c67;
            const double c70 = c69 * c16;
            const double c71 = std::pow(c17, 2);
            const double c72 =  - ( c68 / c17 - c70 / c71) ;
            const double c73 = c18 * c72;
            const double c74 = horner(c15, -0.667, -0.889111, -1.98925980314801181, 5.805188177959093612, -4.439990207983335995, 1.4071736488714287, -0.162300903256382695);
            const double c75 = -0.8 * c69;
            const double c76 = c75 / c71;
            const double c77 = c19 * c76;
            const double c78 = (0 >= c15 ? c73 : (2.5 >= c15 ? c74 * c67 :  - 1.24 * c77));
            const double c79 =  - c61;
            const double c80 = c61 + c21 * c78 + c20 * c79;
            const double c81 = std::exp(c23);
            const double c82 = std::pow(c4, -1.25);
            const double c83 =  - 4.9479 * -0.25 * c82 * c54;
            const double c84 = c81 * c83;
            const double c85 = (c4 >= 1.0e-8 ?  - c84 : 0.);
            const double c86 = c24 * c80 + c22 * c85;
            const double c87 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c88 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c89 = gammabb * c88;
            const double c90 = 0.016455307846020557507 * c89;
            const double c91 =  - 58.88045974722154299212 * 2. * c29 * c90;
            const double c92 = c30 * c91;
            const double c93 = -0.12082102608832064571 * c92;
            const double c94 = c29 * c93 + c31 * c90;
            const double c95 = std::pow(c33, -2);
            const double c96 =  - c95 * c94;
            const double c97 = 0.065 * ( c34 * c94 + c32 * c96) ;
            const double c98 = -1.66666666666666666666 * c27;
            const double c99 = taub * c98 - c89 / 8.;
            const double c100 = std::pow(c38, -2);
            const double c101 = 0.000125 * c89;
            const double c102 =  - c100 * c101;
            const double c103 = c39 * c99 + c37 * c102;
            const double c104 = 0.667 * c103;
            const double c105 =  - c103;
            const double c106 = c105 * c41;
            const double c107 = std::pow(c42, 2);
            const double c108 =  - ( c104 / c42 - c106 / c107) ;
            const double c109 = c43 * c108;
            const double c110 = horner(c40, -0.667, -0.889111, -1.98925980314801181, 5.805188177959093612, -4.439990207983335995, 1.4071736488714287, -0.162300903256382695);
            const double c111 = -0.8 * c105;
            const double c112 = c111 / c107;
            const double c113 = c44 * c112;
            const double c114 = (0 >= c40 ? c109 : (2.5 >= c40 ? c110 * c103 :  - 1.24 * c113));
            const double c115 =  - c97;
            const double c116 = c97 + c46 * c114 + c45 * c115;
            const double c117 = std::exp(c48);
            const double c118 = std::pow(c29, -1.25);
            const double c119 =  - 4.9479 * -0.25 * c118 * c90;
            const double c120 = c117 * c119;
            const double c121 = (c29 >= 1.0e-8 ?  - c120 : 0.);
            const double c122 = c49 * c116 + c47 * c121;
            const double c123 = 0.016455307846020557507 * c2;
            const double c124 =  - 58.88045974722154299212 * 2. * c4 * c123;
            const double c125 = c5 * c124;
            const double c126 = -0.12082102608832064571 * c125;
            const double c127 = c4 * c126 + c6 * c123;
            const double c128 =  - c59 * c127;
            const double c129 = 0.065 * ( c9 * c127 + c7 * c128) ;
            const double c130 =  - c2 / 8.;
            const double c131 = 0.000125 * c2;
            const double c132 =  - c64 * c131;
            const double c133 = c14 * c130 + c12 * c132;
            const double c134 = 0.667 * c133;
            const double c135 =  - c133;
            const double c136 = c135 * c16;
            const double c137 =  - ( c134 / c17 - c136 / c71) ;
            const double c138 = c18 * c137;
            const double c139 = -0.8 * c135;
            const double c140 = c139 / c71;
            const double c141 = c19 * c140;
            const double c142 = (0 >= c15 ? c138 : (2.5 >= c15 ? c74 * c133 :  - 1.24 * c141));
            const double c143 =  - c129;
            const double c144 = c129 + c21 * c142 + c20 * c143;
            const double c145 =  - 4.9479 * -0.25 * c82 * c123;
            const double c146 = c81 * c145;
            const double c147 = (c4 >= 1.0e-8 ?  - c146 : 0.);
            const double c148 = c24 * c144 + c22 * c147;
            const double c149 = 0.016455307846020557507 * c27;
            const double c150 =  - 58.88045974722154299212 * 2. * c29 * c149;
            const double c151 = c30 * c150;
            const double c152 = -0.12082102608832064571 * c151;
            const double c153 = c29 * c152 + c31 * c149;
            const double c154 =  - c95 * c153;
            const double c155 = 0.065 * ( c34 * c153 + c32 * c154) ;
            const double c156 =  - c27 / 8.;
            const double c157 = 0.000125 * c27;
            const double c158 =  - c100 * c157;
            const double c159 = c39 * c156 + c37 * c158;
            const double c160 = 0.667 * c159;
            const double c161 =  - c159;
            const double c162 = c161 * c41;
            const double c163 =  - ( c160 / c42 - c162 / c107) ;
            const double c164 = c43 * c163;
            const double c165 = -0.8 * c161;
            const double c166 = c165 / c107;
            const double c167 = c44 * c166;
            const double c168 = (0 >= c40 ? c164 : (2.5 >= c40 ? c110 * c159 :  - 1.24 * c167));
            const double c169 =  - c155;
            const double c170 = c155 + c46 * c168 + c45 * c169;
            const double c171 =  - 4.9479 * -0.25 * c118 * c149;
            const double c172 = c117 * c171;
            const double c173 = (c29 >= 1.0e-8 ?  - c172 : 0.);
            const double c174 = c49 * c170 + c47 * c173;
            const double c175 = c14 * c11;
            const double c176 = 0.667 * c175;
            const double c177 =  - c175;
            const double c178 = c177 * c16;
            const double c179 =  - ( c176 / c17 - c178 / c71) ;
            const double c180 = c18 * c179;
            const double c181 = -0.8 * c177;
            const double c182 = c181 / c71;
            const double c183 = c19 * c182;
            const double c184 = (0 >= c15 ? c180 : (2.5 >= c15 ? c74 * c175 :  - 1.24 * c183));
            const double c185 = c21 * c184;
            const double c186 = c24 * c185;
            const double c187 = c39 * c36;
            const double c188 = 0.667 * c187;
            const double c189 =  - c187;
            const double c190 = c189 * c41;
            const double c191 =  - ( c188 / c42 - c190 / c107) ;
            const double c192 = c43 * c191;
            const double c193 = -0.8 * c189;
            const double c194 = c193 / c107;
            const double c195 = c44 * c194;
            const double c196 = (0 >= c40 ? c192 : (2.5 >= c40 ? c110 * c187 :  - 1.24 * c195));
            const double c197 = c46 * c196;
            const double c198 = c49 * c197;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c25 * c51 + c1 * c86)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c50 * c87 + c26 * c122)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c148 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c26 * c174 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c186 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c26 * c198 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c199 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c200 = 0.016455307846020557507 * c199;
            const double c201 = c57 * c54 + c4 * -0.12082102608832064571 * ( c55 * c56 + c5 * (  - 58.88045974722154299212 * 2. * ( std::pow(c54, 2) + c4 * c200) ) )  + c54 * c57 + c6 * c200;
            const double c202 = std::pow(c8, -3);
            const double c203 = 0.065 * ( c58 * c60 + c9 * c201 + c60 * c58 + c7 * (  - ( c58 * -2. * c202 * c58 + c59 * c201) ) ) ;
            const double c204 = std::pow(c13, -3);
            const double c205 = c63 * c66 + c14 * ( taua * -1.66666666666666666666 * c52 - c199 / 8.)  + c66 * c63 + c12 * (  - ( c65 * -2. * c204 * c65 + c64 * 0.000125 * c199) ) ;
            const double c206 = c69 * c68;
            const double c207 =  - c205;
            const double c208 = 2. * c17 * c69;
            const double c209 = std::pow(c71, 2);
            const double c210 = horner(c15, -0.889111, -3.97851960629602362, 17.415564533877280836, -17.75996083193334398, 7.0358682443571435, -0.97380541953829617);
            const double c211 = std::pow(c4, -2.25);
            const double c212 = 0.016455307846020557507 * c52;
            const double c213 = c57 * c123 + c4 * -0.12082102608832064571 * ( c55 * c125 + c5 * (  - 58.88045974722154299212 * 2. * ( c54 * c123 + c4 * c212) ) )  + c54 * c126 + c6 * c212;
            const double c214 = -2. * c202 * c127;
            const double c215 = 0.065 * ( c58 * c128 + c9 * c213 + c60 * c127 + c7 * (  - ( c58 * c214 + c59 * c213) ) ) ;
            const double c216 = -2. * c204 * c131;
            const double c217 = c63 * c132 + c14 * (  - c52 / 8.)  + c66 * c130 + c12 * (  - ( c65 * c216 + c64 * 0.000125 * c52) ) ;
            const double c218 =  - c217;
            const double c219 = 2. * c17 * c135;
            const double c220 = c210 * c133;
            const double c221 = -1.25 * c211 * c123;
            const double c222 = c14 * c62 + c66 * c11;
            const double c223 =  - c222;
            const double c224 = 2. * c17 * c177;
            const double c225 = c210 * c175;
            const double c226 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c227 = 0.016455307846020557507 * c226;
            const double c228 = c93 * c90 + c29 * -0.12082102608832064571 * ( c91 * c92 + c30 * (  - 58.88045974722154299212 * 2. * ( std::pow(c90, 2) + c29 * c227) ) )  + c90 * c93 + c31 * c227;
            const double c229 = std::pow(c33, -3);
            const double c230 = 0.065 * ( c94 * c96 + c34 * c228 + c96 * c94 + c32 * (  - ( c94 * -2. * c229 * c94 + c95 * c228) ) ) ;
            const double c231 = std::pow(c38, -3);
            const double c232 = c99 * c102 + c39 * ( taub * -1.66666666666666666666 * c88 - c226 / 8.)  + c102 * c99 + c37 * (  - ( c101 * -2. * c231 * c101 + c100 * 0.000125 * c226) ) ;
            const double c233 = c105 * c104;
            const double c234 =  - c232;
            const double c235 = 2. * c42 * c105;
            const double c236 = std::pow(c107, 2);
            const double c237 = horner(c40, -0.889111, -3.97851960629602362, 17.415564533877280836, -17.75996083193334398, 7.0358682443571435, -0.97380541953829617);
            const double c238 = std::pow(c29, -2.25);
            const double c239 = 0.016455307846020557507 * c88;
            const double c240 = c93 * c149 + c29 * -0.12082102608832064571 * ( c91 * c151 + c30 * (  - 58.88045974722154299212 * 2. * ( c90 * c149 + c29 * c239) ) )  + c90 * c152 + c31 * c239;
            const double c241 = -2. * c229 * c153;
            const double c242 = 0.065 * ( c94 * c154 + c34 * c240 + c96 * c153 + c32 * (  - ( c94 * c241 + c95 * c240) ) ) ;
            const double c243 = -2. * c231 * c157;
            const double c244 = c99 * c158 + c39 * (  - c88 / 8.)  + c102 * c156 + c37 * (  - ( c101 * c243 + c100 * 0.000125 * c88) ) ;
            const double c245 =  - c244;
            const double c246 = 2. * c42 * c161;
            const double c247 = c237 * c159;
            const double c248 = -1.25 * c238 * c149;
            const double c249 = c39 * c98 + c102 * c36;
            const double c250 =  - c249;
            const double c251 = 2. * c42 * c189;
            const double c252 = c237 * c187;
            const double c253 = c126 * c123 + c4 * -0.12082102608832064571 * ( c124 * c125 + c5 * (  - 58.88045974722154299212 * 2. * std::pow(c123, 2)) )  + c123 * c126;
            const double c254 = 0.065 * ( c127 * c128 + c9 * c253 + c128 * c127 + c7 * (  - ( c127 * c214 + c59 * c253) ) ) ;
            const double c255 = c130 * c132 + c132 * c130 + c12 * (  - c131 * c216) ;
            const double c256 = c135 * c134;
            const double c257 =  - c255;
            const double c258 = c132 * c11;
            const double c259 =  - c258;
            const double c260 = c152 * c149 + c29 * -0.12082102608832064571 * ( c150 * c151 + c30 * (  - 58.88045974722154299212 * 2. * std::pow(c149, 2)) )  + c149 * c152;
            const double c261 = 0.065 * ( c153 * c154 + c34 * c260 + c154 * c153 + c32 * (  - ( c153 * c241 + c95 * c260) ) ) ;
            const double c262 = c156 * c158 + c158 * c156 + c37 * (  - c157 * c243) ;
            const double c263 = c161 * c160;
            const double c264 =  - c262;
            const double c265 = c158 * c36;
            const double c266 =  - c265;
            const double c267 = c177 * c176;
            const double c268 = c189 * c188;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c51 * c86 + c25 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c86 * c51 + c1 * ( c80 * c85 + c24 * ( c203 + c78 * c79 + c21 * (0 >= c15 ? c72 * c73 + c18 * (  - ( ( 0.667 * c205)  / c17 - c206 / c71 - ( ( c16 * c207 + c206)  / c71 - ( c208 * c70)  / c209) ) )  : (2.5 >= c15 ? c67 * c210 * c67 + c74 * c205 :  - 1.24 * ( c76 * c77 + c19 * ( ( -0.8 * c207)  / c71 - ( c208 * c75)  / c209) ) )) + c79 * c78 + c20 * (  - c203) )  + c85 * c80 + c22 * (c4 >= 1.0e-8 ?  - ( c83 * c84 + c81 * (  - 4.9479 * -0.25 * ( c54 * -1.25 * c211 * c54 + c82 * c200) ) )  : 0.)) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c51 * c148 + c1 * ( c80 * c147 + c24 * ( c215 + c78 * c143 + c21 * (0 >= c15 ? c72 * c138 + c18 * (  - ( ( 0.667 * c217)  / c17 - ( c135 * c68)  / c71 - ( ( c16 * c218 + c69 * c134)  / c71 - ( c219 * c70)  / c209) ) )  : (2.5 >= c15 ? c67 * c220 + c74 * c217 :  - 1.24 * ( c76 * c141 + c19 * ( ( -0.8 * c218)  / c71 - ( c219 * c75)  / c209) ) )) + c79 * c142 + c20 * (  - c215) )  + c85 * c144 + c22 * (c4 >= 1.0e-8 ?  - ( c83 * c146 + c81 * (  - 4.9479 * -0.25 * ( c54 * c221 + c82 * c212) ) )  : 0.)) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c51 * c186 + c1 * ( c24 * ( c21 * (0 >= c15 ? c72 * c180 + c18 * (  - ( ( 0.667 * c222)  / c17 - ( c177 * c68)  / c71 - ( ( c16 * c223 + c69 * c176)  / c71 - ( c224 * c70)  / c209) ) )  : (2.5 >= c15 ? c67 * c225 + c74 * c222 :  - 1.24 * ( c76 * c183 + c19 * ( ( -0.8 * c223)  / c71 - ( c224 * c75)  / c209) ) )) + c79 * c184)  + c85 * c185) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c87 * c122 + c50 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c122 * c87 + c26 * ( c116 * c121 + c49 * ( c230 + c114 * c115 + c46 * (0 >= c40 ? c108 * c109 + c43 * (  - ( ( 0.667 * c232)  / c42 - c233 / c107 - ( ( c41 * c234 + c233)  / c107 - ( c235 * c106)  / c236) ) )  : (2.5 >= c40 ? c103 * c237 * c103 + c110 * c232 :  - 1.24 * ( c112 * c113 + c44 * ( ( -0.8 * c234)  / c107 - ( c235 * c111)  / c236) ) )) + c115 * c114 + c45 * (  - c230) )  + c121 * c116 + c47 * (c29 >= 1.0e-8 ?  - ( c119 * c120 + c117 * (  - 4.9479 * -0.25 * ( c90 * -1.25 * c238 * c90 + c118 * c227) ) )  : 0.)) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c87 * c174 + c26 * ( c116 * c173 + c49 * ( c242 + c114 * c169 + c46 * (0 >= c40 ? c108 * c164 + c43 * (  - ( ( 0.667 * c244)  / c42 - ( c161 * c104)  / c107 - ( ( c41 * c245 + c105 * c160)  / c107 - ( c246 * c106)  / c236) ) )  : (2.5 >= c40 ? c103 * c247 + c110 * c244 :  - 1.24 * ( c112 * c167 + c44 * ( ( -0.8 * c245)  / c107 - ( c246 * c111)  / c236) ) )) + c115 * c168 + c45 * (  - c242) )  + c121 * c170 + c47 * (c29 >= 1.0e-8 ?  - ( c119 * c172 + c117 * (  - 4.9479 * -0.25 * ( c90 * c248 + c118 * c239) ) )  : 0.)) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c87 * c198 + c26 * ( c49 * ( c46 * (0 >= c40 ? c108 * c192 + c43 * (  - ( ( 0.667 * c249)  / c42 - ( c189 * c104)  / c107 - ( ( c41 * c250 + c105 * c188)  / c107 - ( c251 * c106)  / c236) ) )  : (2.5 >= c40 ? c103 * c252 + c110 * c249 :  - 1.24 * ( c112 * c195 + c44 * ( ( -0.8 * c250)  / c107 - ( c251 * c111)  / c236) ) )) + c115 * c196)  + c121 * c197) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c144 * c147 + c24 * ( c254 + c142 * c143 + c21 * (0 >= c15 ? c137 * c138 + c18 * (  - ( ( 0.667 * c255)  / c17 - c256 / c71 - ( ( c16 * c257 + c256)  / c71 - ( c219 * c136)  / c209) ) )  : (2.5 >= c15 ? c133 * c220 + c74 * c255 :  - 1.24 * ( c140 * c141 + c19 * ( ( -0.8 * c257)  / c71 - ( c219 * c139)  / c209) ) )) + c143 * c142 + c20 * (  - c254) )  + c147 * c144 + c22 * (c4 >= 1.0e-8 ?  - ( c145 * c146 + c81 * (  - 4.9479 * -0.25 * c123 * c221) )  : 0.))  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( c24 * ( c21 * (0 >= c15 ? c137 * c180 + c18 * (  - ( ( 0.667 * c258)  / c17 - ( c177 * c134)  / c71 - ( ( c16 * c259 + c135 * c176)  / c71 - ( c224 * c136)  / c209) ) )  : (2.5 >= c15 ? c133 * c225 + c74 * c258 :  - 1.24 * ( c140 * c183 + c19 * ( ( -0.8 * c259)  / c71 - ( c224 * c139)  / c209) ) )) + c143 * c184)  + c147 * c185)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c26 * ( c170 * c173 + c49 * ( c261 + c168 * c169 + c46 * (0 >= c40 ? c163 * c164 + c43 * (  - ( ( 0.667 * c262)  / c42 - c263 / c107 - ( ( c41 * c264 + c263)  / c107 - ( c246 * c162)  / c236) ) )  : (2.5 >= c40 ? c159 * c247 + c110 * c262 :  - 1.24 * ( c166 * c167 + c44 * ( ( -0.8 * c264)  / c107 - ( c246 * c165)  / c236) ) )) + c169 * c168 + c45 * (  - c261) )  + c173 * c170 + c47 * (c29 >= 1.0e-8 ?  - ( c171 * c172 + c117 * (  - 4.9479 * -0.25 * c149 * c248) )  : 0.))  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c26 * ( c49 * ( c46 * (0 >= c40 ? c163 * c192 + c43 * (  - ( ( 0.667 * c265)  / c42 - ( c189 * c160)  / c107 - ( ( c41 * c266 + c161 * c188)  / c107 - ( c251 * c162)  / c236) ) )  : (2.5 >= c40 ? c159 * c252 + c110 * c265 :  - 1.24 * ( c166 * c195 + c44 * ( ( -0.8 * c266)  / c107 - ( c251 * c165)  / c236) ) )) + c169 * c196)  + c173 * c197)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * c24 * c21 * (0 >= c15 ? c179 * c180 + c18 * (  - ( (  - c267)  / c71 - ( c267 / c71 - ( c224 * c178)  / c209) ) )  : (2.5 >= c15 ? c175 * c225 :  - 1.24 * ( c182 * c183 + c19 * (  - c224 * c181)  / c209) )) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c26 * c49 * c46 * (0 >= c40 ? c191 * c192 + c43 * (  - ( (  - c268)  / c107 - ( c268 / c107 - ( c251 * c190)  / c236) ) )  : (2.5 >= c40 ? c187 * c252 :  - 1.24 * ( c194 * c195 + c44 * (  - c251 * c193)  / c236) )) : 0.);


            return result;
        }
    }
}

