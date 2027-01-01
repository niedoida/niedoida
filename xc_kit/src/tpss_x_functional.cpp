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
        XCFunctionalData tpss_x_functional(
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
            const double c4 = std::pow(rhoa, -1.66666666666666666666);
            const double c5 = taua * c4;
            const double c6 = 8. * c5;
            const double c7 = c3 / c6;
            const double c8 = std::pow(c7, 2);
            const double c9 = c8 + 1.;
            const double c10 = std::pow(c9, -2);
            const double c11 = 1.59096 * c8 * c10 + 0.12345679012345679012;
            const double c12 = 0.016455307846020557507 * c3;
            const double c13 = c5 - c3 / 8.;
            const double c14 = c13 / 4.55779987234559713728 - 1.;
            const double c15 = 0.45 * c14;
            const double c16 = 0.40 * c13;
            const double c17 = std::sqrt(( c14 * c16)  / 4.55779987234559713728 + 1.);
            const double c18 = c15 / c17 + 0.010970205230680371671 * c3;
            const double c19 = std::sqrt(10.38676983817677078015 * std::pow(c5, -2) + 0.5);
            const double c20 = 0.016455307846020557507 * c3 * c19;
            const double c21 = std::pow(c12, 2);
            const double c22 = c11 * c12 + 0.072098765432098765432 * std::pow(c18, 2) - 0.18024691358024691358 * c18 * c20 + 0.018957187845257783631 * c21 + 0.11020071474751966204 * c8 + 0.33738687 * std::pow(c12, 3);
            const double c23 = 0.020400600217746753627 * c3 + 1.;
            const double c24 = std::pow(c23, -2);
            const double c25 = c22 * c24;
            const double c26 = c25 + 0.804;
            const double c27 = std::pow(c26, -1);
            const double c28 = 0.804 * c25 * c27 + 1.;
            const double c29 = std::pow(rhob, 1.33333333333333333333);
            const double c30 = std::pow(rhob, -2.66666666666666666666);
            const double c31 = gammabb * c30;
            const double c32 = std::pow(rhob, -1.66666666666666666666);
            const double c33 = taub * c32;
            const double c34 = 8. * c33;
            const double c35 = c31 / c34;
            const double c36 = std::pow(c35, 2);
            const double c37 = c36 + 1.;
            const double c38 = std::pow(c37, -2);
            const double c39 = 1.59096 * c36 * c38 + 0.12345679012345679012;
            const double c40 = 0.016455307846020557507 * c31;
            const double c41 = c33 - c31 / 8.;
            const double c42 = c41 / 4.55779987234559713728 - 1.;
            const double c43 = 0.45 * c42;
            const double c44 = 0.40 * c41;
            const double c45 = std::sqrt(( c42 * c44)  / 4.55779987234559713728 + 1.);
            const double c46 = c43 / c45 + 0.010970205230680371671 * c31;
            const double c47 = std::sqrt(10.38676983817677078015 * std::pow(c33, -2) + 0.5);
            const double c48 = 0.016455307846020557507 * c31 * c47;
            const double c49 = std::pow(c40, 2);
            const double c50 = c39 * c40 + 0.072098765432098765432 * std::pow(c46, 2) - 0.18024691358024691358 * c46 * c48 + 0.018957187845257783631 * c49 + 0.11020071474751966204 * c36 + 0.33738687 * std::pow(c40, 3);
            const double c51 = 0.020400600217746753627 * c31 + 1.;
            const double c52 = std::pow(c51, -2);
            const double c53 = c50 * c52;
            const double c54 = c53 + 0.804;
            const double c55 = std::pow(c54, -1);
            const double c56 = 0.804 * c53 * c55 + 1.;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c28 : 0.) + (rhob >= eps ? -0.930525736349100025 * c29 * c56 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c57 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c58 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c59 = gammaaa * c58;
            const double c60 = -1.66666666666666666666 * c2;
            const double c61 = taua * c60;
            const double c62 = 8. * c61;
            const double c63 = c62 * c3;
            const double c64 = std::pow(c6, 2);
            const double c65 = c59 / c6 - c63 / c64;
            const double c66 = 2. * c7 * c65;
            const double c67 = std::pow(c9, -3);
            const double c68 = -2. * c67 * c66;
            const double c69 = 1.59096 * ( c10 * c66 + c8 * c68) ;
            const double c70 = 0.016455307846020557507 * c59;
            const double c71 = c61 - c59 / 8.;
            const double c72 = 0.21940410461360743342 * c71;
            const double c73 = 0.45 * c72;
            const double c74 = 0.4 * c71;
            const double c75 = 0.21940410461360743342 * ( c16 * c72 + c14 * c74) ;
            const double c76 = 2. * c17;
            const double c77 = c75 / c76;
            const double c78 = c77 * c15;
            const double c79 = std::pow(c17, 2);
            const double c80 = c73 / c17 - c78 / c79 + 0.010970205230680371671 * c59;
            const double c81 = std::pow(c5, -3);
            const double c82 = 10.38676983817677078015 * -2. * c81 * c61;
            const double c83 = 2. * c19;
            const double c84 = c82 / c83;
            const double c85 = 0.016455307846020557507 * ( c19 * c59 + c3 * c84) ;
            const double c86 = 2. * c12 * c70;
            const double c87 = c12 * c69 + c11 * c70 + 0.072098765432098765432 * 2. * c18 * c80 - 0.18024691358024691358 * ( c20 * c80 + c18 * c85)  + 0.018957187845257783631 * c86 + 0.11020071474751966204 * c66 + 0.33738687 * 3. * c21 * c70;
            const double c88 = std::pow(c23, -3);
            const double c89 = 0.020400600217746753627 * c59;
            const double c90 = -2. * c88 * c89;
            const double c91 = c24 * c87 + c22 * c90;
            const double c92 = std::pow(c26, -2);
            const double c93 =  - c92 * c91;
            const double c94 = 0.804 * ( c27 * c91 + c25 * c93) ;
            const double c95 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c96 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c97 = gammabb * c96;
            const double c98 = -1.66666666666666666666 * c30;
            const double c99 = taub * c98;
            const double c100 = 8. * c99;
            const double c101 = c100 * c31;
            const double c102 = std::pow(c34, 2);
            const double c103 = c97 / c34 - c101 / c102;
            const double c104 = 2. * c35 * c103;
            const double c105 = std::pow(c37, -3);
            const double c106 = -2. * c105 * c104;
            const double c107 = 1.59096 * ( c38 * c104 + c36 * c106) ;
            const double c108 = 0.016455307846020557507 * c97;
            const double c109 = c99 - c97 / 8.;
            const double c110 = 0.21940410461360743342 * c109;
            const double c111 = 0.45 * c110;
            const double c112 = 0.4 * c109;
            const double c113 = 0.21940410461360743342 * ( c44 * c110 + c42 * c112) ;
            const double c114 = 2. * c45;
            const double c115 = c113 / c114;
            const double c116 = c115 * c43;
            const double c117 = std::pow(c45, 2);
            const double c118 = c111 / c45 - c116 / c117 + 0.010970205230680371671 * c97;
            const double c119 = std::pow(c33, -3);
            const double c120 = 10.38676983817677078015 * -2. * c119 * c99;
            const double c121 = 2. * c47;
            const double c122 = c120 / c121;
            const double c123 = 0.016455307846020557507 * ( c47 * c97 + c31 * c122) ;
            const double c124 = 2. * c40 * c108;
            const double c125 = c40 * c107 + c39 * c108 + 0.072098765432098765432 * 2. * c46 * c118 - 0.18024691358024691358 * ( c48 * c118 + c46 * c123)  + 0.018957187845257783631 * c124 + 0.11020071474751966204 * c104 + 0.33738687 * 3. * c49 * c108;
            const double c126 = std::pow(c51, -3);
            const double c127 = 0.020400600217746753627 * c97;
            const double c128 = -2. * c126 * c127;
            const double c129 = c52 * c125 + c50 * c128;
            const double c130 = std::pow(c54, -2);
            const double c131 =  - c130 * c129;
            const double c132 = 0.804 * ( c55 * c129 + c53 * c131) ;
            const double c133 = c2 / c6;
            const double c134 = 2. * c7 * c133;
            const double c135 = -2. * c67 * c134;
            const double c136 = 1.59096 * ( c10 * c134 + c8 * c135) ;
            const double c137 = 0.016455307846020557507 * c2;
            const double c138 =  - c2 / 8.;
            const double c139 = 0.21940410461360743342 * c138;
            const double c140 = 0.45 * c139;
            const double c141 = 0.4 * c138;
            const double c142 = 0.21940410461360743342 * ( c16 * c139 + c14 * c141) ;
            const double c143 = c142 / c76;
            const double c144 = c143 * c15;
            const double c145 = c140 / c17 - c144 / c79 + 0.010970205230680371671 * c2;
            const double c146 = 0.016455307846020557507 * c19 * c2;
            const double c147 = 2. * c12 * c137;
            const double c148 = c12 * c136 + c11 * c137 + 0.072098765432098765432 * 2. * c18 * c145 - 0.18024691358024691358 * ( c20 * c145 + c18 * c146)  + 0.018957187845257783631 * c147 + 0.11020071474751966204 * c134 + 0.33738687 * 3. * c21 * c137;
            const double c149 = 0.020400600217746753627 * c2;
            const double c150 = -2. * c88 * c149;
            const double c151 = c24 * c148 + c22 * c150;
            const double c152 =  - c92 * c151;
            const double c153 = 0.804 * ( c27 * c151 + c25 * c152) ;
            const double c154 = c30 / c34;
            const double c155 = 2. * c35 * c154;
            const double c156 = -2. * c105 * c155;
            const double c157 = 1.59096 * ( c38 * c155 + c36 * c156) ;
            const double c158 = 0.016455307846020557507 * c30;
            const double c159 =  - c30 / 8.;
            const double c160 = 0.21940410461360743342 * c159;
            const double c161 = 0.45 * c160;
            const double c162 = 0.4 * c159;
            const double c163 = 0.21940410461360743342 * ( c44 * c160 + c42 * c162) ;
            const double c164 = c163 / c114;
            const double c165 = c164 * c43;
            const double c166 = c161 / c45 - c165 / c117 + 0.010970205230680371671 * c30;
            const double c167 = 0.016455307846020557507 * c47 * c30;
            const double c168 = 2. * c40 * c158;
            const double c169 = c40 * c157 + c39 * c158 + 0.072098765432098765432 * 2. * c46 * c166 - 0.18024691358024691358 * ( c48 * c166 + c46 * c167)  + 0.018957187845257783631 * c168 + 0.11020071474751966204 * c155 + 0.33738687 * 3. * c49 * c158;
            const double c170 = 0.020400600217746753627 * c30;
            const double c171 = -2. * c126 * c170;
            const double c172 = c52 * c169 + c50 * c171;
            const double c173 =  - c130 * c172;
            const double c174 = 0.804 * ( c55 * c172 + c53 * c173) ;
            const double c175 = 8. * c4;
            const double c176 =  - c175 * c3;
            const double c177 = c176 / c64;
            const double c178 = 2. * c7 * c177;
            const double c179 = -2. * c67 * c178;
            const double c180 = 1.59096 * ( c10 * c178 + c8 * c179) ;
            const double c181 = 0.21940410461360743342 * c4;
            const double c182 = 0.45 * c181;
            const double c183 = 0.4 * c4;
            const double c184 = 0.21940410461360743342 * ( c16 * c181 + c14 * c183) ;
            const double c185 = c184 / c76;
            const double c186 = c185 * c15;
            const double c187 = c182 / c17 - c186 / c79;
            const double c188 = 10.38676983817677078015 * -2. * c81 * c4;
            const double c189 = c188 / c83;
            const double c190 = 0.016455307846020557507 * c3 * c189;
            const double c191 = c12 * c180 + 0.072098765432098765432 * 2. * c18 * c187 - 0.18024691358024691358 * ( c20 * c187 + c18 * c190)  + 0.11020071474751966204 * c178;
            const double c192 = c24 * c191;
            const double c193 =  - c92 * c192;
            const double c194 = 0.804 * ( c27 * c192 + c25 * c193) ;
            const double c195 = 8. * c32;
            const double c196 =  - c195 * c31;
            const double c197 = c196 / c102;
            const double c198 = 2. * c35 * c197;
            const double c199 = -2. * c105 * c198;
            const double c200 = 1.59096 * ( c38 * c198 + c36 * c199) ;
            const double c201 = 0.21940410461360743342 * c32;
            const double c202 = 0.45 * c201;
            const double c203 = 0.4 * c32;
            const double c204 = 0.21940410461360743342 * ( c44 * c201 + c42 * c203) ;
            const double c205 = c204 / c114;
            const double c206 = c205 * c43;
            const double c207 = c202 / c45 - c206 / c117;
            const double c208 = 10.38676983817677078015 * -2. * c119 * c32;
            const double c209 = c208 / c121;
            const double c210 = 0.016455307846020557507 * c31 * c209;
            const double c211 = c40 * c200 + 0.072098765432098765432 * 2. * c46 * c207 - 0.18024691358024691358 * ( c48 * c207 + c46 * c210)  + 0.11020071474751966204 * c198;
            const double c212 = c52 * c211;
            const double c213 =  - c130 * c212;
            const double c214 = 0.804 * ( c55 * c212 + c53 * c213) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c28 * c57 + c1 * c94)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c56 * c95 + c29 * c132)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c153 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c29 * c174 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c194 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c29 * c214 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c215 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c216 = c62 * c59;
            const double c217 = taua * -1.66666666666666666666 * c58;
            const double c218 = std::pow(c64, 2);
            const double c219 = 2. * ( std::pow(c65, 2) + c7 * ( c215 / c6 - c216 / c64 - ( ( c3 * 8. * c217 + c216)  / c64 - ( 2. * c6 * c62 * c63)  / c218) ) ) ;
            const double c220 = std::pow(c9, -4);
            const double c221 = 0.016455307846020557507 * c215;
            const double c222 = c217 - c215 / 8.;
            const double c223 = 0.21940410461360743342 * c222;
            const double c224 = c77 * c73;
            const double c225 = std::pow(c76, 2);
            const double c226 = std::pow(c79, 2);
            const double c227 = ( 0.45 * c223)  / c17 - c224 / c79 - ( ( c15 * ( ( 0.21940410461360743342 * ( c72 * c74 + c16 * c223 + c74 * c72 + c14 * 0.4 * c222) )  / c76 - ( 2. * c77 * c75)  / c225)  + c224)  / c79 - ( 2. * c17 * c77 * c78)  / c226)  + 0.010970205230680371671 * c215;
            const double c228 = std::pow(c5, -4);
            const double c229 = std::pow(c83, 2);
            const double c230 = std::pow(c23, -4);
            const double c231 = c87 * c90 + c24 * ( c69 * c70 + c12 * 1.59096 * ( c66 * c68 + c10 * c219 + c68 * c66 + c8 * -2. * ( c66 * -3. * c220 * c66 + c67 * c219) )  + c70 * c69 + c11 * c221 + 0.072098765432098765432 * 2. * ( std::pow(c80, 2) + c18 * c227)  - 0.18024691358024691358 * ( c80 * c85 + c20 * c227 + c85 * c80 + c18 * 0.016455307846020557507 * ( c59 * c84 + c19 * c215 + c84 * c59 + c3 * ( ( 10.38676983817677078015 * -2. * ( c61 * -3. * c228 * c61 + c81 * c217) )  / c83 - ( 2. * c84 * c82)  / c229) ) )  + 0.018957187845257783631 * 2. * ( std::pow(c70, 2) + c12 * c221)  + 0.11020071474751966204 * c219 + 0.33738687 * 3. * ( c70 * c86 + c21 * c221) )  + c90 * c87 + c22 * -2. * ( c89 * -3. * c230 * c89 + c88 * 0.020400600217746753627 * c215) ;
            const double c232 = std::pow(c26, -3);
            const double c233 = 2. * ( c65 * c133 + c7 * ( c58 / c6 - ( c62 * c2)  / c64) ) ;
            const double c234 = -3. * c220 * c134;
            const double c235 = 0.016455307846020557507 * c58;
            const double c236 =  - c58 / 8.;
            const double c237 = 0.21940410461360743342 * c236;
            const double c238 = 2. * c143;
            const double c239 = 2. * c17 * c143;
            const double c240 = ( 0.45 * c237)  / c17 - ( c143 * c73)  / c79 - ( ( c15 * ( ( 0.21940410461360743342 * ( c72 * c141 + c16 * c237 + c74 * c139 + c14 * 0.4 * c236) )  / c76 - ( c238 * c75)  / c225)  + c77 * c140)  / c79 - ( c239 * c78)  / c226)  + 0.010970205230680371671 * c58;
            const double c241 = -3. * c230 * c149;
            const double c242 = c87 * c150 + c24 * ( c69 * c137 + c12 * 1.59096 * ( c66 * c135 + c10 * c233 + c68 * c134 + c8 * -2. * ( c66 * c234 + c67 * c233) )  + c70 * c136 + c11 * c235 + 0.072098765432098765432 * 2. * ( c80 * c145 + c18 * c240)  - 0.18024691358024691358 * ( c80 * c146 + c20 * c240 + c85 * c145 + c18 * 0.016455307846020557507 * ( c19 * c58 + c84 * c2) )  + 0.018957187845257783631 * 2. * ( c70 * c137 + c12 * c235)  + 0.11020071474751966204 * c233 + 0.33738687 * 3. * ( c70 * c147 + c21 * c235) )  + c90 * c148 + c22 * -2. * ( c89 * c241 + c88 * 0.020400600217746753627 * c58) ;
            const double c243 = -2. * c232 * c151;
            const double c244 = 2. * c6 * c175;
            const double c245 = 2. * ( c65 * c177 + c7 * ( (  - c175 * c59)  / c64 - ( ( c3 * 8. * c60)  / c64 - ( c244 * c63)  / c218) ) ) ;
            const double c246 = -3. * c220 * c178;
            const double c247 = 0.21940410461360743342 * c60;
            const double c248 = 2. * c185;
            const double c249 = 2. * c17 * c185;
            const double c250 = ( 0.45 * c247)  / c17 - ( c185 * c73)  / c79 - ( ( c15 * ( ( 0.21940410461360743342 * ( c72 * c183 + c16 * c247 + c74 * c181 + c14 * 0.4 * c60) )  / c76 - ( c248 * c75)  / c225)  + c77 * c182)  / c79 - ( c249 * c78)  / c226) ;
            const double c251 = -3. * c228 * c4;
            const double c252 = 2. * c189;
            const double c253 = c24 * ( c12 * 1.59096 * ( c66 * c179 + c10 * c245 + c68 * c178 + c8 * -2. * ( c66 * c246 + c67 * c245) )  + c70 * c180 + 0.072098765432098765432 * 2. * ( c80 * c187 + c18 * c250)  - 0.18024691358024691358 * ( c80 * c190 + c20 * c250 + c85 * c187 + c18 * 0.016455307846020557507 * ( c59 * c189 + c3 * ( ( 10.38676983817677078015 * -2. * ( c61 * c251 + c81 * c60) )  / c83 - ( c252 * c82)  / c229) ) )  + 0.11020071474751966204 * c245)  + c90 * c191;
            const double c254 = -2. * c232 * c192;
            const double c255 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c256 = c100 * c97;
            const double c257 = taub * -1.66666666666666666666 * c96;
            const double c258 = std::pow(c102, 2);
            const double c259 = 2. * ( std::pow(c103, 2) + c35 * ( c255 / c34 - c256 / c102 - ( ( c31 * 8. * c257 + c256)  / c102 - ( 2. * c34 * c100 * c101)  / c258) ) ) ;
            const double c260 = std::pow(c37, -4);
            const double c261 = 0.016455307846020557507 * c255;
            const double c262 = c257 - c255 / 8.;
            const double c263 = 0.21940410461360743342 * c262;
            const double c264 = c115 * c111;
            const double c265 = std::pow(c114, 2);
            const double c266 = std::pow(c117, 2);
            const double c267 = ( 0.45 * c263)  / c45 - c264 / c117 - ( ( c43 * ( ( 0.21940410461360743342 * ( c110 * c112 + c44 * c263 + c112 * c110 + c42 * 0.4 * c262) )  / c114 - ( 2. * c115 * c113)  / c265)  + c264)  / c117 - ( 2. * c45 * c115 * c116)  / c266)  + 0.010970205230680371671 * c255;
            const double c268 = std::pow(c33, -4);
            const double c269 = std::pow(c121, 2);
            const double c270 = std::pow(c51, -4);
            const double c271 = c125 * c128 + c52 * ( c107 * c108 + c40 * 1.59096 * ( c104 * c106 + c38 * c259 + c106 * c104 + c36 * -2. * ( c104 * -3. * c260 * c104 + c105 * c259) )  + c108 * c107 + c39 * c261 + 0.072098765432098765432 * 2. * ( std::pow(c118, 2) + c46 * c267)  - 0.18024691358024691358 * ( c118 * c123 + c48 * c267 + c123 * c118 + c46 * 0.016455307846020557507 * ( c97 * c122 + c47 * c255 + c122 * c97 + c31 * ( ( 10.38676983817677078015 * -2. * ( c99 * -3. * c268 * c99 + c119 * c257) )  / c121 - ( 2. * c122 * c120)  / c269) ) )  + 0.018957187845257783631 * 2. * ( std::pow(c108, 2) + c40 * c261)  + 0.11020071474751966204 * c259 + 0.33738687 * 3. * ( c108 * c124 + c49 * c261) )  + c128 * c125 + c50 * -2. * ( c127 * -3. * c270 * c127 + c126 * 0.020400600217746753627 * c255) ;
            const double c272 = std::pow(c54, -3);
            const double c273 = 2. * ( c103 * c154 + c35 * ( c96 / c34 - ( c100 * c30)  / c102) ) ;
            const double c274 = -3. * c260 * c155;
            const double c275 = 0.016455307846020557507 * c96;
            const double c276 =  - c96 / 8.;
            const double c277 = 0.21940410461360743342 * c276;
            const double c278 = 2. * c164;
            const double c279 = 2. * c45 * c164;
            const double c280 = ( 0.45 * c277)  / c45 - ( c164 * c111)  / c117 - ( ( c43 * ( ( 0.21940410461360743342 * ( c110 * c162 + c44 * c277 + c112 * c160 + c42 * 0.4 * c276) )  / c114 - ( c278 * c113)  / c265)  + c115 * c161)  / c117 - ( c279 * c116)  / c266)  + 0.010970205230680371671 * c96;
            const double c281 = -3. * c270 * c170;
            const double c282 = c125 * c171 + c52 * ( c107 * c158 + c40 * 1.59096 * ( c104 * c156 + c38 * c273 + c106 * c155 + c36 * -2. * ( c104 * c274 + c105 * c273) )  + c108 * c157 + c39 * c275 + 0.072098765432098765432 * 2. * ( c118 * c166 + c46 * c280)  - 0.18024691358024691358 * ( c118 * c167 + c48 * c280 + c123 * c166 + c46 * 0.016455307846020557507 * ( c47 * c96 + c122 * c30) )  + 0.018957187845257783631 * 2. * ( c108 * c158 + c40 * c275)  + 0.11020071474751966204 * c273 + 0.33738687 * 3. * ( c108 * c168 + c49 * c275) )  + c128 * c169 + c50 * -2. * ( c127 * c281 + c126 * 0.020400600217746753627 * c96) ;
            const double c283 = -2. * c272 * c172;
            const double c284 = 2. * c34 * c195;
            const double c285 = 2. * ( c103 * c197 + c35 * ( (  - c195 * c97)  / c102 - ( ( c31 * 8. * c98)  / c102 - ( c284 * c101)  / c258) ) ) ;
            const double c286 = -3. * c260 * c198;
            const double c287 = 0.21940410461360743342 * c98;
            const double c288 = 2. * c205;
            const double c289 = 2. * c45 * c205;
            const double c290 = ( 0.45 * c287)  / c45 - ( c205 * c111)  / c117 - ( ( c43 * ( ( 0.21940410461360743342 * ( c110 * c203 + c44 * c287 + c112 * c201 + c42 * 0.4 * c98) )  / c114 - ( c288 * c113)  / c265)  + c115 * c202)  / c117 - ( c289 * c116)  / c266) ;
            const double c291 = -3. * c268 * c32;
            const double c292 = 2. * c209;
            const double c293 = c52 * ( c40 * 1.59096 * ( c104 * c199 + c38 * c285 + c106 * c198 + c36 * -2. * ( c104 * c286 + c105 * c285) )  + c108 * c200 + 0.072098765432098765432 * 2. * ( c118 * c207 + c46 * c290)  - 0.18024691358024691358 * ( c118 * c210 + c48 * c290 + c123 * c207 + c46 * 0.016455307846020557507 * ( c97 * c209 + c31 * ( ( 10.38676983817677078015 * -2. * ( c99 * c291 + c119 * c98) )  / c121 - ( c292 * c120)  / c269) ) )  + 0.11020071474751966204 * c285)  + c128 * c211;
            const double c294 = -2. * c272 * c212;
            const double c295 = 2. * std::pow(c133, 2);
            const double c296 = c143 * c140;
            const double c297 = (  - c296)  / c79 - ( ( c15 * ( ( 0.21940410461360743342 * ( c139 * c141 + c141 * c139) )  / c76 - ( c238 * c142)  / c225)  + c296)  / c79 - ( c239 * c144)  / c226) ;
            const double c298 = c148 * c150 + c24 * ( c136 * c137 + c12 * 1.59096 * ( c134 * c135 + c10 * c295 + c135 * c134 + c8 * -2. * ( c134 * c234 + c67 * c295) )  + c137 * c136 + 0.072098765432098765432 * 2. * ( std::pow(c145, 2) + c18 * c297)  - 0.18024691358024691358 * ( c145 * c146 + c20 * c297 + c146 * c145)  + 0.018957187845257783631 * 2. * std::pow(c137, 2) + 0.11020071474751966204 * c295 + 0.33738687 * 3. * c137 * c147)  + c150 * c148 + c22 * -2. * c149 * c241;
            const double c299 = 2. * ( c133 * c177 + c7 * (  - c175 * c2)  / c64) ;
            const double c300 = (  - c185 * c140)  / c79 - ( ( c15 * ( ( 0.21940410461360743342 * ( c139 * c183 + c141 * c181) )  / c76 - ( c248 * c142)  / c225)  + c143 * c182)  / c79 - ( c249 * c144)  / c226) ;
            const double c301 = c24 * ( c12 * 1.59096 * ( c134 * c179 + c10 * c299 + c135 * c178 + c8 * -2. * ( c134 * c246 + c67 * c299) )  + c137 * c180 + 0.072098765432098765432 * 2. * ( c145 * c187 + c18 * c300)  - 0.18024691358024691358 * ( c145 * c190 + c20 * c300 + c146 * c187 + c18 * 0.016455307846020557507 * c2 * c189)  + 0.11020071474751966204 * c299)  + c150 * c191;
            const double c302 = 2. * std::pow(c154, 2);
            const double c303 = c164 * c161;
            const double c304 = (  - c303)  / c117 - ( ( c43 * ( ( 0.21940410461360743342 * ( c160 * c162 + c162 * c160) )  / c114 - ( c278 * c163)  / c265)  + c303)  / c117 - ( c279 * c165)  / c266) ;
            const double c305 = c169 * c171 + c52 * ( c157 * c158 + c40 * 1.59096 * ( c155 * c156 + c38 * c302 + c156 * c155 + c36 * -2. * ( c155 * c274 + c105 * c302) )  + c158 * c157 + 0.072098765432098765432 * 2. * ( std::pow(c166, 2) + c46 * c304)  - 0.18024691358024691358 * ( c166 * c167 + c48 * c304 + c167 * c166)  + 0.018957187845257783631 * 2. * std::pow(c158, 2) + 0.11020071474751966204 * c302 + 0.33738687 * 3. * c158 * c168)  + c171 * c169 + c50 * -2. * c170 * c281;
            const double c306 = 2. * ( c154 * c197 + c35 * (  - c195 * c30)  / c102) ;
            const double c307 = (  - c205 * c161)  / c117 - ( ( c43 * ( ( 0.21940410461360743342 * ( c160 * c203 + c162 * c201) )  / c114 - ( c288 * c163)  / c265)  + c164 * c202)  / c117 - ( c289 * c165)  / c266) ;
            const double c308 = c52 * ( c40 * 1.59096 * ( c155 * c199 + c38 * c306 + c156 * c198 + c36 * -2. * ( c155 * c286 + c105 * c306) )  + c158 * c200 + 0.072098765432098765432 * 2. * ( c166 * c207 + c46 * c307)  - 0.18024691358024691358 * ( c166 * c210 + c48 * c307 + c167 * c207 + c46 * 0.016455307846020557507 * c30 * c209)  + 0.11020071474751966204 * c306)  + c171 * c211;
            const double c309 = 2. * ( std::pow(c177, 2) + c7 * (  - c244 * c176)  / c218) ;
            const double c310 = c185 * c182;
            const double c311 = (  - c310)  / c79 - ( ( c15 * ( ( 0.21940410461360743342 * ( c181 * c183 + c183 * c181) )  / c76 - ( c248 * c184)  / c225)  + c310)  / c79 - ( c249 * c186)  / c226) ;
            const double c312 = c24 * ( c12 * 1.59096 * ( c178 * c179 + c10 * c309 + c179 * c178 + c8 * -2. * ( c178 * c246 + c67 * c309) )  + 0.072098765432098765432 * 2. * ( std::pow(c187, 2) + c18 * c311)  - 0.18024691358024691358 * ( c187 * c190 + c20 * c311 + c190 * c187 + c18 * 0.016455307846020557507 * c3 * ( ( 10.38676983817677078015 * -2. * c4 * c251)  / c83 - ( c252 * c188)  / c229) )  + 0.11020071474751966204 * c309) ;
            const double c313 = 2. * ( std::pow(c197, 2) + c35 * (  - c284 * c196)  / c258) ;
            const double c314 = c205 * c202;
            const double c315 = (  - c314)  / c117 - ( ( c43 * ( ( 0.21940410461360743342 * ( c201 * c203 + c203 * c201) )  / c114 - ( c288 * c204)  / c265)  + c314)  / c117 - ( c289 * c206)  / c266) ;
            const double c316 = c52 * ( c40 * 1.59096 * ( c198 * c199 + c38 * c313 + c199 * c198 + c36 * -2. * ( c198 * c286 + c105 * c313) )  + 0.072098765432098765432 * 2. * ( std::pow(c207, 2) + c46 * c315)  - 0.18024691358024691358 * ( c207 * c210 + c48 * c315 + c210 * c207 + c46 * 0.016455307846020557507 * c31 * ( ( 10.38676983817677078015 * -2. * c32 * c291)  / c121 - ( c292 * c208)  / c269) )  + 0.11020071474751966204 * c313) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c57 * c94 + c28 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c94 * c57 + c1 * 0.804 * ( c91 * c93 + c27 * c231 + c93 * c91 + c25 * (  - ( c91 * -2. * c232 * c91 + c92 * c231) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c57 * c153 + c1 * 0.804 * ( c91 * c152 + c27 * c242 + c93 * c151 + c25 * (  - ( c91 * c243 + c92 * c242) ) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c57 * c194 + c1 * 0.804 * ( c91 * c193 + c27 * c253 + c93 * c192 + c25 * (  - ( c91 * c254 + c92 * c253) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c95 * c132 + c56 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c132 * c95 + c29 * 0.804 * ( c129 * c131 + c55 * c271 + c131 * c129 + c53 * (  - ( c129 * -2. * c272 * c129 + c130 * c271) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c95 * c174 + c29 * 0.804 * ( c129 * c173 + c55 * c282 + c131 * c172 + c53 * (  - ( c129 * c283 + c130 * c282) ) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c95 * c214 + c29 * 0.804 * ( c129 * c213 + c55 * c293 + c131 * c212 + c53 * (  - ( c129 * c294 + c130 * c293) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.804 * ( c151 * c152 + c27 * c298 + c152 * c151 + c25 * (  - ( c151 * c243 + c92 * c298) ) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.804 * ( c151 * c193 + c27 * c301 + c152 * c192 + c25 * (  - ( c151 * c254 + c92 * c301) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c29 * 0.804 * ( c172 * c173 + c55 * c305 + c173 * c172 + c53 * (  - ( c172 * c283 + c130 * c305) ) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c29 * 0.804 * ( c172 * c213 + c55 * c308 + c173 * c212 + c53 * (  - ( c172 * c294 + c130 * c308) ) )  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.804 * ( c192 * c193 + c27 * c312 + c193 * c192 + c25 * (  - ( c192 * c254 + c92 * c312) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c29 * 0.804 * ( c212 * c213 + c55 * c316 + c213 * c212 + c53 * (  - ( c212 * c294 + c130 * c316) ) )  : 0.);


            return result;
        }
    }
}

