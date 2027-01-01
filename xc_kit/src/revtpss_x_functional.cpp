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
        XCFunctionalData revtpss_x_functional(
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
            const double c8 = std::pow(c7, 3);
            const double c9 = std::pow(c7, 2);
            const double c10 = c9 + 1.;
            const double c11 = std::pow(c10, -2);
            const double c12 = 2.35203946 * c8 * c11 + 0.12345679012345679012;
            const double c13 = 0.016455307846020557507 * c3;
            const double c14 = c5 - c3 / 8.;
            const double c15 = c14 / 4.55779987234559713728 - 1.;
            const double c16 = 0.45 * c15;
            const double c17 = 0.40 * c14;
            const double c18 = std::sqrt(( c15 * c17)  / 4.55779987234559713728 + 1.);
            const double c19 = c16 / c18 + 0.010970205230680371671 * c3;
            const double c20 = std::sqrt(10.38676983817677078015 * std::pow(c5, -2) + 0.5);
            const double c21 = 0.016455307846020557507 * c3 * c20;
            const double c22 = std::pow(c13, 2);
            const double c23 = c12 * c13 + 0.072098765432098765432 * std::pow(c19, 2) - 0.18024691358024691358 * c19 * c21 + 0.018957187845257783631 * c22 + 0.13087206049147369719 * c9 + 0.3034778236 * std::pow(c13, 3);
            const double c24 = 0.024227325493090021675 * c3 + 1.;
            const double c25 = std::pow(c24, -2);
            const double c26 = c23 * c25;
            const double c27 = c26 + 0.804;
            const double c28 = std::pow(c27, -1);
            const double c29 = 0.804 * c26 * c28 + 1.;
            const double c30 = std::pow(rhob, 1.33333333333333333333);
            const double c31 = std::pow(rhob, -2.66666666666666666666);
            const double c32 = gammabb * c31;
            const double c33 = std::pow(rhob, -1.66666666666666666666);
            const double c34 = taub * c33;
            const double c35 = 8. * c34;
            const double c36 = c32 / c35;
            const double c37 = std::pow(c36, 3);
            const double c38 = std::pow(c36, 2);
            const double c39 = c38 + 1.;
            const double c40 = std::pow(c39, -2);
            const double c41 = 2.35203946 * c37 * c40 + 0.12345679012345679012;
            const double c42 = 0.016455307846020557507 * c32;
            const double c43 = c34 - c32 / 8.;
            const double c44 = c43 / 4.55779987234559713728 - 1.;
            const double c45 = 0.45 * c44;
            const double c46 = 0.40 * c43;
            const double c47 = std::sqrt(( c44 * c46)  / 4.55779987234559713728 + 1.);
            const double c48 = c45 / c47 + 0.010970205230680371671 * c32;
            const double c49 = std::sqrt(10.38676983817677078015 * std::pow(c34, -2) + 0.5);
            const double c50 = 0.016455307846020557507 * c32 * c49;
            const double c51 = std::pow(c42, 2);
            const double c52 = c41 * c42 + 0.072098765432098765432 * std::pow(c48, 2) - 0.18024691358024691358 * c48 * c50 + 0.018957187845257783631 * c51 + 0.13087206049147369719 * c38 + 0.3034778236 * std::pow(c42, 3);
            const double c53 = 0.024227325493090021675 * c32 + 1.;
            const double c54 = std::pow(c53, -2);
            const double c55 = c52 * c54;
            const double c56 = c55 + 0.804;
            const double c57 = std::pow(c56, -1);
            const double c58 = 0.804 * c55 * c57 + 1.;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c29 : 0.) + (rhob >= eps ? -0.930525736349100025 * c30 * c58 : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c59 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c60 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c61 = gammaaa * c60;
            const double c62 = -1.66666666666666666666 * c2;
            const double c63 = taua * c62;
            const double c64 = 8. * c63;
            const double c65 = c64 * c3;
            const double c66 = std::pow(c6, 2);
            const double c67 = c61 / c6 - c65 / c66;
            const double c68 = 3. * c9 * c67;
            const double c69 = std::pow(c10, -3);
            const double c70 = 2. * c7 * c67;
            const double c71 = -2. * c69 * c70;
            const double c72 = 2.35203946 * ( c11 * c68 + c8 * c71) ;
            const double c73 = 0.016455307846020557507 * c61;
            const double c74 = c63 - c61 / 8.;
            const double c75 = 0.21940410461360743342 * c74;
            const double c76 = 0.45 * c75;
            const double c77 = 0.4 * c74;
            const double c78 = 0.21940410461360743342 * ( c17 * c75 + c15 * c77) ;
            const double c79 = 2. * c18;
            const double c80 = c78 / c79;
            const double c81 = c80 * c16;
            const double c82 = std::pow(c18, 2);
            const double c83 = c76 / c18 - c81 / c82 + 0.010970205230680371671 * c61;
            const double c84 = std::pow(c5, -3);
            const double c85 = 10.38676983817677078015 * -2. * c84 * c63;
            const double c86 = 2. * c20;
            const double c87 = c85 / c86;
            const double c88 = 0.016455307846020557507 * ( c20 * c61 + c3 * c87) ;
            const double c89 = 2. * c13 * c73;
            const double c90 = c13 * c72 + c12 * c73 + 0.072098765432098765432 * 2. * c19 * c83 - 0.18024691358024691358 * ( c21 * c83 + c19 * c88)  + 0.018957187845257783631 * c89 + 0.13087206049147369719 * c70 + 0.3034778236 * 3. * c22 * c73;
            const double c91 = std::pow(c24, -3);
            const double c92 = 0.024227325493090021675 * c61;
            const double c93 = -2. * c91 * c92;
            const double c94 = c25 * c90 + c23 * c93;
            const double c95 = std::pow(c27, -2);
            const double c96 =  - c95 * c94;
            const double c97 = 0.804 * ( c28 * c94 + c26 * c96) ;
            const double c98 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c99 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c100 = gammabb * c99;
            const double c101 = -1.66666666666666666666 * c31;
            const double c102 = taub * c101;
            const double c103 = 8. * c102;
            const double c104 = c103 * c32;
            const double c105 = std::pow(c35, 2);
            const double c106 = c100 / c35 - c104 / c105;
            const double c107 = 3. * c38 * c106;
            const double c108 = std::pow(c39, -3);
            const double c109 = 2. * c36 * c106;
            const double c110 = -2. * c108 * c109;
            const double c111 = 2.35203946 * ( c40 * c107 + c37 * c110) ;
            const double c112 = 0.016455307846020557507 * c100;
            const double c113 = c102 - c100 / 8.;
            const double c114 = 0.21940410461360743342 * c113;
            const double c115 = 0.45 * c114;
            const double c116 = 0.4 * c113;
            const double c117 = 0.21940410461360743342 * ( c46 * c114 + c44 * c116) ;
            const double c118 = 2. * c47;
            const double c119 = c117 / c118;
            const double c120 = c119 * c45;
            const double c121 = std::pow(c47, 2);
            const double c122 = c115 / c47 - c120 / c121 + 0.010970205230680371671 * c100;
            const double c123 = std::pow(c34, -3);
            const double c124 = 10.38676983817677078015 * -2. * c123 * c102;
            const double c125 = 2. * c49;
            const double c126 = c124 / c125;
            const double c127 = 0.016455307846020557507 * ( c49 * c100 + c32 * c126) ;
            const double c128 = 2. * c42 * c112;
            const double c129 = c42 * c111 + c41 * c112 + 0.072098765432098765432 * 2. * c48 * c122 - 0.18024691358024691358 * ( c50 * c122 + c48 * c127)  + 0.018957187845257783631 * c128 + 0.13087206049147369719 * c109 + 0.3034778236 * 3. * c51 * c112;
            const double c130 = std::pow(c53, -3);
            const double c131 = 0.024227325493090021675 * c100;
            const double c132 = -2. * c130 * c131;
            const double c133 = c54 * c129 + c52 * c132;
            const double c134 = std::pow(c56, -2);
            const double c135 =  - c134 * c133;
            const double c136 = 0.804 * ( c57 * c133 + c55 * c135) ;
            const double c137 = c2 / c6;
            const double c138 = 3. * c9 * c137;
            const double c139 = 2. * c7 * c137;
            const double c140 = -2. * c69 * c139;
            const double c141 = 2.35203946 * ( c11 * c138 + c8 * c140) ;
            const double c142 = 0.016455307846020557507 * c2;
            const double c143 =  - c2 / 8.;
            const double c144 = 0.21940410461360743342 * c143;
            const double c145 = 0.45 * c144;
            const double c146 = 0.4 * c143;
            const double c147 = 0.21940410461360743342 * ( c17 * c144 + c15 * c146) ;
            const double c148 = c147 / c79;
            const double c149 = c148 * c16;
            const double c150 = c145 / c18 - c149 / c82 + 0.010970205230680371671 * c2;
            const double c151 = 0.016455307846020557507 * c20 * c2;
            const double c152 = 2. * c13 * c142;
            const double c153 = c13 * c141 + c12 * c142 + 0.072098765432098765432 * 2. * c19 * c150 - 0.18024691358024691358 * ( c21 * c150 + c19 * c151)  + 0.018957187845257783631 * c152 + 0.13087206049147369719 * c139 + 0.3034778236 * 3. * c22 * c142;
            const double c154 = 0.024227325493090021675 * c2;
            const double c155 = -2. * c91 * c154;
            const double c156 = c25 * c153 + c23 * c155;
            const double c157 =  - c95 * c156;
            const double c158 = 0.804 * ( c28 * c156 + c26 * c157) ;
            const double c159 = c31 / c35;
            const double c160 = 3. * c38 * c159;
            const double c161 = 2. * c36 * c159;
            const double c162 = -2. * c108 * c161;
            const double c163 = 2.35203946 * ( c40 * c160 + c37 * c162) ;
            const double c164 = 0.016455307846020557507 * c31;
            const double c165 =  - c31 / 8.;
            const double c166 = 0.21940410461360743342 * c165;
            const double c167 = 0.45 * c166;
            const double c168 = 0.4 * c165;
            const double c169 = 0.21940410461360743342 * ( c46 * c166 + c44 * c168) ;
            const double c170 = c169 / c118;
            const double c171 = c170 * c45;
            const double c172 = c167 / c47 - c171 / c121 + 0.010970205230680371671 * c31;
            const double c173 = 0.016455307846020557507 * c49 * c31;
            const double c174 = 2. * c42 * c164;
            const double c175 = c42 * c163 + c41 * c164 + 0.072098765432098765432 * 2. * c48 * c172 - 0.18024691358024691358 * ( c50 * c172 + c48 * c173)  + 0.018957187845257783631 * c174 + 0.13087206049147369719 * c161 + 0.3034778236 * 3. * c51 * c164;
            const double c176 = 0.024227325493090021675 * c31;
            const double c177 = -2. * c130 * c176;
            const double c178 = c54 * c175 + c52 * c177;
            const double c179 =  - c134 * c178;
            const double c180 = 0.804 * ( c57 * c178 + c55 * c179) ;
            const double c181 = 8. * c4;
            const double c182 =  - c181 * c3;
            const double c183 = c182 / c66;
            const double c184 = 3. * c9 * c183;
            const double c185 = 2. * c7 * c183;
            const double c186 = -2. * c69 * c185;
            const double c187 = 2.35203946 * ( c11 * c184 + c8 * c186) ;
            const double c188 = 0.21940410461360743342 * c4;
            const double c189 = 0.45 * c188;
            const double c190 = 0.4 * c4;
            const double c191 = 0.21940410461360743342 * ( c17 * c188 + c15 * c190) ;
            const double c192 = c191 / c79;
            const double c193 = c192 * c16;
            const double c194 = c189 / c18 - c193 / c82;
            const double c195 = 10.38676983817677078015 * -2. * c84 * c4;
            const double c196 = c195 / c86;
            const double c197 = 0.016455307846020557507 * c3 * c196;
            const double c198 = c13 * c187 + 0.072098765432098765432 * 2. * c19 * c194 - 0.18024691358024691358 * ( c21 * c194 + c19 * c197)  + 0.13087206049147369719 * c185;
            const double c199 = c25 * c198;
            const double c200 =  - c95 * c199;
            const double c201 = 0.804 * ( c28 * c199 + c26 * c200) ;
            const double c202 = 8. * c33;
            const double c203 =  - c202 * c32;
            const double c204 = c203 / c105;
            const double c205 = 3. * c38 * c204;
            const double c206 = 2. * c36 * c204;
            const double c207 = -2. * c108 * c206;
            const double c208 = 2.35203946 * ( c40 * c205 + c37 * c207) ;
            const double c209 = 0.21940410461360743342 * c33;
            const double c210 = 0.45 * c209;
            const double c211 = 0.4 * c33;
            const double c212 = 0.21940410461360743342 * ( c46 * c209 + c44 * c211) ;
            const double c213 = c212 / c118;
            const double c214 = c213 * c45;
            const double c215 = c210 / c47 - c214 / c121;
            const double c216 = 10.38676983817677078015 * -2. * c123 * c33;
            const double c217 = c216 / c125;
            const double c218 = 0.016455307846020557507 * c32 * c217;
            const double c219 = c42 * c208 + 0.072098765432098765432 * 2. * c48 * c215 - 0.18024691358024691358 * ( c50 * c215 + c48 * c218)  + 0.13087206049147369719 * c206;
            const double c220 = c54 * c219;
            const double c221 =  - c134 * c220;
            const double c222 = 0.804 * ( c57 * c220 + c55 * c221) ;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c29 * c59 + c1 * c97)  : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c58 * c98 + c30 * c136)  : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c158 : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c30 * c180 : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c201 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c30 * c222 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c223 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c224 = c64 * c61;
            const double c225 = taua * -1.66666666666666666666 * c60;
            const double c226 = std::pow(c66, 2);
            const double c227 = c223 / c6 - c224 / c66 - ( ( c3 * 8. * c225 + c224)  / c66 - ( 2. * c6 * c64 * c65)  / c226) ;
            const double c228 = std::pow(c10, -4);
            const double c229 = 2. * ( std::pow(c67, 2) + c7 * c227) ;
            const double c230 = 0.016455307846020557507 * c223;
            const double c231 = c225 - c223 / 8.;
            const double c232 = 0.21940410461360743342 * c231;
            const double c233 = c80 * c76;
            const double c234 = std::pow(c79, 2);
            const double c235 = std::pow(c82, 2);
            const double c236 = ( 0.45 * c232)  / c18 - c233 / c82 - ( ( c16 * ( ( 0.21940410461360743342 * ( c75 * c77 + c17 * c232 + c77 * c75 + c15 * 0.4 * c231) )  / c79 - ( 2. * c80 * c78)  / c234)  + c233)  / c82 - ( 2. * c18 * c80 * c81)  / c235)  + 0.010970205230680371671 * c223;
            const double c237 = std::pow(c5, -4);
            const double c238 = std::pow(c86, 2);
            const double c239 = std::pow(c24, -4);
            const double c240 = c90 * c93 + c25 * ( c72 * c73 + c13 * 2.35203946 * ( c68 * c71 + c11 * 3. * ( c67 * c70 + c9 * c227)  + c71 * c68 + c8 * -2. * ( c70 * -3. * c228 * c70 + c69 * c229) )  + c73 * c72 + c12 * c230 + 0.072098765432098765432 * 2. * ( std::pow(c83, 2) + c19 * c236)  - 0.18024691358024691358 * ( c83 * c88 + c21 * c236 + c88 * c83 + c19 * 0.016455307846020557507 * ( c61 * c87 + c20 * c223 + c87 * c61 + c3 * ( ( 10.38676983817677078015 * -2. * ( c63 * -3. * c237 * c63 + c84 * c225) )  / c86 - ( 2. * c87 * c85)  / c238) ) )  + 0.018957187845257783631 * 2. * ( std::pow(c73, 2) + c13 * c230)  + 0.13087206049147369719 * c229 + 0.3034778236 * 3. * ( c73 * c89 + c22 * c230) )  + c93 * c90 + c23 * -2. * ( c92 * -3. * c239 * c92 + c91 * 0.024227325493090021675 * c223) ;
            const double c241 = std::pow(c27, -3);
            const double c242 = c60 / c6 - ( c64 * c2)  / c66;
            const double c243 = -3. * c228 * c139;
            const double c244 = 2. * ( c67 * c137 + c7 * c242) ;
            const double c245 = 0.016455307846020557507 * c60;
            const double c246 =  - c60 / 8.;
            const double c247 = 0.21940410461360743342 * c246;
            const double c248 = 2. * c148;
            const double c249 = 2. * c18 * c148;
            const double c250 = ( 0.45 * c247)  / c18 - ( c148 * c76)  / c82 - ( ( c16 * ( ( 0.21940410461360743342 * ( c75 * c146 + c17 * c247 + c77 * c144 + c15 * 0.4 * c246) )  / c79 - ( c248 * c78)  / c234)  + c80 * c145)  / c82 - ( c249 * c81)  / c235)  + 0.010970205230680371671 * c60;
            const double c251 = -3. * c239 * c154;
            const double c252 = c90 * c155 + c25 * ( c72 * c142 + c13 * 2.35203946 * ( c68 * c140 + c11 * 3. * ( c67 * c139 + c9 * c242)  + c71 * c138 + c8 * -2. * ( c70 * c243 + c69 * c244) )  + c73 * c141 + c12 * c245 + 0.072098765432098765432 * 2. * ( c83 * c150 + c19 * c250)  - 0.18024691358024691358 * ( c83 * c151 + c21 * c250 + c88 * c150 + c19 * 0.016455307846020557507 * ( c20 * c60 + c87 * c2) )  + 0.018957187845257783631 * 2. * ( c73 * c142 + c13 * c245)  + 0.13087206049147369719 * c244 + 0.3034778236 * 3. * ( c73 * c152 + c22 * c245) )  + c93 * c153 + c23 * -2. * ( c92 * c251 + c91 * 0.024227325493090021675 * c60) ;
            const double c253 = -2. * c241 * c156;
            const double c254 = 2. * c6 * c181;
            const double c255 = (  - c181 * c61)  / c66 - ( ( c3 * 8. * c62)  / c66 - ( c254 * c65)  / c226) ;
            const double c256 = -3. * c228 * c185;
            const double c257 = 2. * ( c67 * c183 + c7 * c255) ;
            const double c258 = 0.21940410461360743342 * c62;
            const double c259 = 2. * c192;
            const double c260 = 2. * c18 * c192;
            const double c261 = ( 0.45 * c258)  / c18 - ( c192 * c76)  / c82 - ( ( c16 * ( ( 0.21940410461360743342 * ( c75 * c190 + c17 * c258 + c77 * c188 + c15 * 0.4 * c62) )  / c79 - ( c259 * c78)  / c234)  + c80 * c189)  / c82 - ( c260 * c81)  / c235) ;
            const double c262 = -3. * c237 * c4;
            const double c263 = 2. * c196;
            const double c264 = c25 * ( c13 * 2.35203946 * ( c68 * c186 + c11 * 3. * ( c67 * c185 + c9 * c255)  + c71 * c184 + c8 * -2. * ( c70 * c256 + c69 * c257) )  + c73 * c187 + 0.072098765432098765432 * 2. * ( c83 * c194 + c19 * c261)  - 0.18024691358024691358 * ( c83 * c197 + c21 * c261 + c88 * c194 + c19 * 0.016455307846020557507 * ( c61 * c196 + c3 * ( ( 10.38676983817677078015 * -2. * ( c63 * c262 + c84 * c62) )  / c86 - ( c263 * c85)  / c238) ) )  + 0.13087206049147369719 * c257)  + c93 * c198;
            const double c265 = -2. * c241 * c199;
            const double c266 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c267 = c103 * c100;
            const double c268 = taub * -1.66666666666666666666 * c99;
            const double c269 = std::pow(c105, 2);
            const double c270 = c266 / c35 - c267 / c105 - ( ( c32 * 8. * c268 + c267)  / c105 - ( 2. * c35 * c103 * c104)  / c269) ;
            const double c271 = std::pow(c39, -4);
            const double c272 = 2. * ( std::pow(c106, 2) + c36 * c270) ;
            const double c273 = 0.016455307846020557507 * c266;
            const double c274 = c268 - c266 / 8.;
            const double c275 = 0.21940410461360743342 * c274;
            const double c276 = c119 * c115;
            const double c277 = std::pow(c118, 2);
            const double c278 = std::pow(c121, 2);
            const double c279 = ( 0.45 * c275)  / c47 - c276 / c121 - ( ( c45 * ( ( 0.21940410461360743342 * ( c114 * c116 + c46 * c275 + c116 * c114 + c44 * 0.4 * c274) )  / c118 - ( 2. * c119 * c117)  / c277)  + c276)  / c121 - ( 2. * c47 * c119 * c120)  / c278)  + 0.010970205230680371671 * c266;
            const double c280 = std::pow(c34, -4);
            const double c281 = std::pow(c125, 2);
            const double c282 = std::pow(c53, -4);
            const double c283 = c129 * c132 + c54 * ( c111 * c112 + c42 * 2.35203946 * ( c107 * c110 + c40 * 3. * ( c106 * c109 + c38 * c270)  + c110 * c107 + c37 * -2. * ( c109 * -3. * c271 * c109 + c108 * c272) )  + c112 * c111 + c41 * c273 + 0.072098765432098765432 * 2. * ( std::pow(c122, 2) + c48 * c279)  - 0.18024691358024691358 * ( c122 * c127 + c50 * c279 + c127 * c122 + c48 * 0.016455307846020557507 * ( c100 * c126 + c49 * c266 + c126 * c100 + c32 * ( ( 10.38676983817677078015 * -2. * ( c102 * -3. * c280 * c102 + c123 * c268) )  / c125 - ( 2. * c126 * c124)  / c281) ) )  + 0.018957187845257783631 * 2. * ( std::pow(c112, 2) + c42 * c273)  + 0.13087206049147369719 * c272 + 0.3034778236 * 3. * ( c112 * c128 + c51 * c273) )  + c132 * c129 + c52 * -2. * ( c131 * -3. * c282 * c131 + c130 * 0.024227325493090021675 * c266) ;
            const double c284 = std::pow(c56, -3);
            const double c285 = c99 / c35 - ( c103 * c31)  / c105;
            const double c286 = -3. * c271 * c161;
            const double c287 = 2. * ( c106 * c159 + c36 * c285) ;
            const double c288 = 0.016455307846020557507 * c99;
            const double c289 =  - c99 / 8.;
            const double c290 = 0.21940410461360743342 * c289;
            const double c291 = 2. * c170;
            const double c292 = 2. * c47 * c170;
            const double c293 = ( 0.45 * c290)  / c47 - ( c170 * c115)  / c121 - ( ( c45 * ( ( 0.21940410461360743342 * ( c114 * c168 + c46 * c290 + c116 * c166 + c44 * 0.4 * c289) )  / c118 - ( c291 * c117)  / c277)  + c119 * c167)  / c121 - ( c292 * c120)  / c278)  + 0.010970205230680371671 * c99;
            const double c294 = -3. * c282 * c176;
            const double c295 = c129 * c177 + c54 * ( c111 * c164 + c42 * 2.35203946 * ( c107 * c162 + c40 * 3. * ( c106 * c161 + c38 * c285)  + c110 * c160 + c37 * -2. * ( c109 * c286 + c108 * c287) )  + c112 * c163 + c41 * c288 + 0.072098765432098765432 * 2. * ( c122 * c172 + c48 * c293)  - 0.18024691358024691358 * ( c122 * c173 + c50 * c293 + c127 * c172 + c48 * 0.016455307846020557507 * ( c49 * c99 + c126 * c31) )  + 0.018957187845257783631 * 2. * ( c112 * c164 + c42 * c288)  + 0.13087206049147369719 * c287 + 0.3034778236 * 3. * ( c112 * c174 + c51 * c288) )  + c132 * c175 + c52 * -2. * ( c131 * c294 + c130 * 0.024227325493090021675 * c99) ;
            const double c296 = -2. * c284 * c178;
            const double c297 = 2. * c35 * c202;
            const double c298 = (  - c202 * c100)  / c105 - ( ( c32 * 8. * c101)  / c105 - ( c297 * c104)  / c269) ;
            const double c299 = -3. * c271 * c206;
            const double c300 = 2. * ( c106 * c204 + c36 * c298) ;
            const double c301 = 0.21940410461360743342 * c101;
            const double c302 = 2. * c213;
            const double c303 = 2. * c47 * c213;
            const double c304 = ( 0.45 * c301)  / c47 - ( c213 * c115)  / c121 - ( ( c45 * ( ( 0.21940410461360743342 * ( c114 * c211 + c46 * c301 + c116 * c209 + c44 * 0.4 * c101) )  / c118 - ( c302 * c117)  / c277)  + c119 * c210)  / c121 - ( c303 * c120)  / c278) ;
            const double c305 = -3. * c280 * c33;
            const double c306 = 2. * c217;
            const double c307 = c54 * ( c42 * 2.35203946 * ( c107 * c207 + c40 * 3. * ( c106 * c206 + c38 * c298)  + c110 * c205 + c37 * -2. * ( c109 * c299 + c108 * c300) )  + c112 * c208 + 0.072098765432098765432 * 2. * ( c122 * c215 + c48 * c304)  - 0.18024691358024691358 * ( c122 * c218 + c50 * c304 + c127 * c215 + c48 * 0.016455307846020557507 * ( c100 * c217 + c32 * ( ( 10.38676983817677078015 * -2. * ( c102 * c305 + c123 * c101) )  / c125 - ( c306 * c124)  / c281) ) )  + 0.13087206049147369719 * c300)  + c132 * c219;
            const double c308 = -2. * c284 * c220;
            const double c309 = 2. * std::pow(c137, 2);
            const double c310 = c148 * c145;
            const double c311 = (  - c310)  / c82 - ( ( c16 * ( ( 0.21940410461360743342 * ( c144 * c146 + c146 * c144) )  / c79 - ( c248 * c147)  / c234)  + c310)  / c82 - ( c249 * c149)  / c235) ;
            const double c312 = c153 * c155 + c25 * ( c141 * c142 + c13 * 2.35203946 * ( c138 * c140 + c11 * 3. * c137 * c139 + c140 * c138 + c8 * -2. * ( c139 * c243 + c69 * c309) )  + c142 * c141 + 0.072098765432098765432 * 2. * ( std::pow(c150, 2) + c19 * c311)  - 0.18024691358024691358 * ( c150 * c151 + c21 * c311 + c151 * c150)  + 0.018957187845257783631 * 2. * std::pow(c142, 2) + 0.13087206049147369719 * c309 + 0.3034778236 * 3. * c142 * c152)  + c155 * c153 + c23 * -2. * c154 * c251;
            const double c313 = (  - c181 * c2)  / c66;
            const double c314 = 2. * ( c137 * c183 + c7 * c313) ;
            const double c315 = (  - c192 * c145)  / c82 - ( ( c16 * ( ( 0.21940410461360743342 * ( c144 * c190 + c146 * c188) )  / c79 - ( c259 * c147)  / c234)  + c148 * c189)  / c82 - ( c260 * c149)  / c235) ;
            const double c316 = c25 * ( c13 * 2.35203946 * ( c138 * c186 + c11 * 3. * ( c137 * c185 + c9 * c313)  + c140 * c184 + c8 * -2. * ( c139 * c256 + c69 * c314) )  + c142 * c187 + 0.072098765432098765432 * 2. * ( c150 * c194 + c19 * c315)  - 0.18024691358024691358 * ( c150 * c197 + c21 * c315 + c151 * c194 + c19 * 0.016455307846020557507 * c2 * c196)  + 0.13087206049147369719 * c314)  + c155 * c198;
            const double c317 = 2. * std::pow(c159, 2);
            const double c318 = c170 * c167;
            const double c319 = (  - c318)  / c121 - ( ( c45 * ( ( 0.21940410461360743342 * ( c166 * c168 + c168 * c166) )  / c118 - ( c291 * c169)  / c277)  + c318)  / c121 - ( c292 * c171)  / c278) ;
            const double c320 = c175 * c177 + c54 * ( c163 * c164 + c42 * 2.35203946 * ( c160 * c162 + c40 * 3. * c159 * c161 + c162 * c160 + c37 * -2. * ( c161 * c286 + c108 * c317) )  + c164 * c163 + 0.072098765432098765432 * 2. * ( std::pow(c172, 2) + c48 * c319)  - 0.18024691358024691358 * ( c172 * c173 + c50 * c319 + c173 * c172)  + 0.018957187845257783631 * 2. * std::pow(c164, 2) + 0.13087206049147369719 * c317 + 0.3034778236 * 3. * c164 * c174)  + c177 * c175 + c52 * -2. * c176 * c294;
            const double c321 = (  - c202 * c31)  / c105;
            const double c322 = 2. * ( c159 * c204 + c36 * c321) ;
            const double c323 = (  - c213 * c167)  / c121 - ( ( c45 * ( ( 0.21940410461360743342 * ( c166 * c211 + c168 * c209) )  / c118 - ( c302 * c169)  / c277)  + c170 * c210)  / c121 - ( c303 * c171)  / c278) ;
            const double c324 = c54 * ( c42 * 2.35203946 * ( c160 * c207 + c40 * 3. * ( c159 * c206 + c38 * c321)  + c162 * c205 + c37 * -2. * ( c161 * c299 + c108 * c322) )  + c164 * c208 + 0.072098765432098765432 * 2. * ( c172 * c215 + c48 * c323)  - 0.18024691358024691358 * ( c172 * c218 + c50 * c323 + c173 * c215 + c48 * 0.016455307846020557507 * c31 * c217)  + 0.13087206049147369719 * c322)  + c177 * c219;
            const double c325 = (  - c254 * c182)  / c226;
            const double c326 = 2. * ( std::pow(c183, 2) + c7 * c325) ;
            const double c327 = c192 * c189;
            const double c328 = (  - c327)  / c82 - ( ( c16 * ( ( 0.21940410461360743342 * ( c188 * c190 + c190 * c188) )  / c79 - ( c259 * c191)  / c234)  + c327)  / c82 - ( c260 * c193)  / c235) ;
            const double c329 = c25 * ( c13 * 2.35203946 * ( c184 * c186 + c11 * 3. * ( c183 * c185 + c9 * c325)  + c186 * c184 + c8 * -2. * ( c185 * c256 + c69 * c326) )  + 0.072098765432098765432 * 2. * ( std::pow(c194, 2) + c19 * c328)  - 0.18024691358024691358 * ( c194 * c197 + c21 * c328 + c197 * c194 + c19 * 0.016455307846020557507 * c3 * ( ( 10.38676983817677078015 * -2. * c4 * c262)  / c86 - ( c263 * c195)  / c238) )  + 0.13087206049147369719 * c326) ;
            const double c330 = (  - c297 * c203)  / c269;
            const double c331 = 2. * ( std::pow(c204, 2) + c36 * c330) ;
            const double c332 = c213 * c210;
            const double c333 = (  - c332)  / c121 - ( ( c45 * ( ( 0.21940410461360743342 * ( c209 * c211 + c211 * c209) )  / c118 - ( c302 * c212)  / c277)  + c332)  / c121 - ( c303 * c214)  / c278) ;
            const double c334 = c54 * ( c42 * 2.35203946 * ( c205 * c207 + c40 * 3. * ( c204 * c206 + c38 * c330)  + c207 * c205 + c37 * -2. * ( c206 * c299 + c108 * c331) )  + 0.072098765432098765432 * 2. * ( std::pow(c215, 2) + c48 * c333)  - 0.18024691358024691358 * ( c215 * c218 + c50 * c333 + c218 * c215 + c48 * 0.016455307846020557507 * c32 * ( ( 10.38676983817677078015 * -2. * c33 * c305)  / c125 - ( c306 * c216)  / c281) )  + 0.13087206049147369719 * c331) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c59 * c97 + c29 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c97 * c59 + c1 * 0.804 * ( c94 * c96 + c28 * c240 + c96 * c94 + c26 * (  - ( c94 * -2. * c241 * c94 + c95 * c240) ) ) )  : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c59 * c158 + c1 * 0.804 * ( c94 * c157 + c28 * c252 + c96 * c156 + c26 * (  - ( c94 * c253 + c95 * c252) ) ) )  : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c59 * c201 + c1 * 0.804 * ( c94 * c200 + c28 * c264 + c96 * c199 + c26 * (  - ( c94 * c265 + c95 * c264) ) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c98 * c136 + c58 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c136 * c98 + c30 * 0.804 * ( c133 * c135 + c57 * c283 + c135 * c133 + c55 * (  - ( c133 * -2. * c284 * c133 + c134 * c283) ) ) )  : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c98 * c180 + c30 * 0.804 * ( c133 * c179 + c57 * c295 + c135 * c178 + c55 * (  - ( c133 * c296 + c134 * c295) ) ) )  : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c98 * c222 + c30 * 0.804 * ( c133 * c221 + c57 * c307 + c135 * c220 + c55 * (  - ( c133 * c308 + c134 * c307) ) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.804 * ( c156 * c157 + c28 * c312 + c157 * c156 + c26 * (  - ( c156 * c253 + c95 * c312) ) )  : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.804 * ( c156 * c200 + c28 * c316 + c157 * c199 + c26 * (  - ( c156 * c265 + c95 * c316) ) )  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c30 * 0.804 * ( c178 * c179 + c57 * c320 + c179 * c178 + c55 * (  - ( c178 * c296 + c134 * c320) ) )  : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c30 * 0.804 * ( c178 * c221 + c57 * c324 + c179 * c220 + c55 * (  - ( c178 * c308 + c134 * c324) ) )  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * 0.804 * ( c199 * c200 + c28 * c329 + c200 * c199 + c26 * (  - ( c199 * c265 + c95 * c329) ) )  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c30 * 0.804 * ( c220 * c221 + c57 * c334 + c221 * c220 + c55 * (  - ( c220 * c308 + c134 * c334) ) )  : 0.);


            return result;
        }
    }
}

