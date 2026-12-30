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
        XCFunctionalData b95_c_functional(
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

            const double c1 = std::pow(rhoa, -2.66666666666666666666);
            const double c2 = gammaaa * c1;
            const double c3 = 0.038 * c2 + 1.;
            const double c4 = std::pow(c3, -2);
            const double c5 = Pi * rhoa;
            const double c6 = 48. / c5;
            const double c7 = std::pow(c6, 0.33333333333333333333);
            const double c8 = 0.05137 * c7 + 1.;
            const double c9 = 0.25 * c7;
            const double c10 = std::sqrt(c9);
            const double c11 = 0.0310907 * ( 14.1189 * c10 + 1.549425 * c7 + 0.84155 * c7 * c10 + 0.62517 * std::pow(c9, 2)) ;
            const double c12 = 1. / c11;
            const double c13 = std::log1p(c12);
            const double c14 = 0.0310907 * c8 * c13;
            const double c15 = rhoa * c14;
            const double c16 = std::pow(rhoa, -1.66666666666666666666);
            const double c17 = taua * c16 - c2 / 8.;
            const double c18 = c15 * c17;
            const double c19 = std::pow(rhob, -2.66666666666666666666);
            const double c20 = gammabb * c19;
            const double c21 = 0.038 * c20 + 1.;
            const double c22 = std::pow(c21, -2);
            const double c23 = Pi * rhob;
            const double c24 = 48. / c23;
            const double c25 = std::pow(c24, 0.33333333333333333333);
            const double c26 = 0.05137 * c25 + 1.;
            const double c27 = 0.25 * c25;
            const double c28 = std::sqrt(c27);
            const double c29 = 0.0310907 * ( 14.1189 * c28 + 1.549425 * c25 + 0.84155 * c25 * c28 + 0.62517 * std::pow(c27, 2)) ;
            const double c30 = 1. / c29;
            const double c31 = std::log1p(c30);
            const double c32 = 0.0310907 * c26 * c31;
            const double c33 = rhob * c32;
            const double c34 = std::pow(rhob, -1.66666666666666666666);
            const double c35 = taub * c34 - c20 / 8.;
            const double c36 = c33 * c35;
            const double c37 = rhoa + rhob;
            const double c38 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c39 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c40 = c38 * c39;
            const double c41 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c42 = std::pow(c41, 2);
            const double c43 = c42 + 1.;
            const double c44 = c40 * c43;
            const double c45 = Pi * c37;
            const double c46 = 48. / c45;
            const double c47 = std::pow(c46, 0.33333333333333333333);
            const double c48 = 0.0278125 * c47 + 1.;
            const double c49 = 0.25 * c47;
            const double c50 = std::sqrt(c49);
            const double c51 = c47 * c50;
            const double c52 = std::pow(c49, 2);
            const double c53 = 0.0337738 * ( 10.357 * c50 + 0.905775 * c47 + 0.220065 * c51 + 0.49671 * c52) ;
            const double c54 = 1. / c53;
            const double c55 = std::log1p(c54);
            const double c56 = c48 * c55;
            const double c57 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c58 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c59 = 0.5 * ( std::pow(c57, 1.33333333333333333333) + std::pow(c58, 1.33333333333333333333) - 2.) ;
            const double c60 = 0.0337738 * c56 * c59;
            const double c61 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c62 = 1.70992093416136527557 * c61;
            const double c63 = 0.053425 * c47 + 1.;
            const double c64 = 0.0621814 * ( 7.5957 * c50 + 0.8969 * c47 + 0.40955 * c51 + 0.49294 * c52) ;
            const double c65 = 1. / c64;
            const double c66 = std::log1p(c65);
            const double c67 = 0.0621814 * c63 * c66;
            const double c68 = std::pow(c41, 4);
            const double c69 = 0.05137 * c47 + 1.;
            const double c70 = 0.0310907 * ( 14.1189 * c50 + 1.549425 * c47 + 0.84155 * c51 + 0.62517 * c52) ;
            const double c71 = 1. / c70;
            const double c72 = std::log1p(c71);
            const double c73 = c67 - 0.0310907 * c69 * c72;
            const double c74 = c73 * c59;
            const double c75 = ( c44 * c60)  / c62 - c67 + ( c68 * c74)  / c61;
            const double c76 = c37 * c75 + c15 + c33;
            const double c77 = 0.0031 * ( c2 + c20)  + 1.;
            const double c78 = std::pow(c77, -1);
            result.e = (rhoa >= eps ? (  - c4 * c18)  / 4.55779987234559713728 : 0.) + (rhob >= eps ? (  - c22 * c36)  / 4.55779987234559713728 : 0.) + (rhoa >= eps ? (rhob >= eps ? c76 * c78 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c79 = std::pow(c3, -3);
            const double c80 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c81 = gammaaa * c80;
            const double c82 = 0.038 * c81;
            const double c83 = -2. * c79 * c82;
            const double c84 = std::pow(c6, -0.66666666666666666666);
            const double c85 = -48. * Pi;
            const double c86 = std::pow(c5, 2);
            const double c87 = c85 / c86;
            const double c88 = 0.33333333333333333333 * c84 * c87;
            const double c89 = 0.05137 * c88;
            const double c90 = 0.25 * c88;
            const double c91 = 2. * c10;
            const double c92 = c90 / c91;
            const double c93 = 0.0310907 * ( 14.1189 * c92 + 1.549425 * c88 + 0.84155 * ( c10 * c88 + c7 * c92)  + 0.62517 * 2. * c9 * c90) ;
            const double c94 =  - c93;
            const double c95 = std::pow(c11, 2);
            const double c96 = c94 / c95;
            const double c97 = c12 + 1.;
            const double c98 = c96 / c97;
            const double c99 = 0.0310907 * ( c13 * c89 + c8 * c98) ;
            const double c100 = c14 + rhoa * c99;
            const double c101 = -1.66666666666666666666 * c1;
            const double c102 = taua * c101 - c81 / 8.;
            const double c103 = c17 * c100 + c15 * c102;
            const double c104 = 2. * rhob;
            const double c105 = std::pow(c37, 2);
            const double c106 = c104 / c105;
            const double c107 = -2. * rhob;
            const double c108 = c107 / c105;
            const double c109 = c39 * c106 + c38 * c108;
            const double c110 = 2. * c41 * c106;
            const double c111 = c43 * c109 + c40 * c110;
            const double c112 = std::pow(c46, -0.66666666666666666666);
            const double c113 = std::pow(c45, 2);
            const double c114 = c85 / c113;
            const double c115 = 0.33333333333333333333 * c112 * c114;
            const double c116 = 0.0278125 * c115;
            const double c117 = 0.25 * c115;
            const double c118 = 2. * c50;
            const double c119 = c117 / c118;
            const double c120 = c50 * c115 + c47 * c119;
            const double c121 = 2. * c49 * c117;
            const double c122 = 0.0337738 * ( 10.357 * c119 + 0.905775 * c115 + 0.220065 * c120 + 0.49671 * c121) ;
            const double c123 =  - c122;
            const double c124 = std::pow(c53, 2);
            const double c125 = c123 / c124;
            const double c126 = c54 + 1.;
            const double c127 = c125 / c126;
            const double c128 = c55 * c116 + c48 * c127;
            const double c129 = c59 * c128;
            const double c130 = std::pow(c57, 0.33333333333333333333);
            const double c131 = 1.9999999999999998 * rhob;
            const double c132 = c131 / c105;
            const double c133 = std::pow(c58, 0.33333333333333333333);
            const double c134 = -1.9999999999999998 * rhob;
            const double c135 = c134 / c105;
            const double c136 = 0.5 * ( 1.33333333333333333333 * c130 * c132 + 1.33333333333333333333 * c133 * c135) ;
            const double c137 = 0.0337738 * ( c129 + c56 * c136) ;
            const double c138 = 0.053425 * c115;
            const double c139 = 0.0621814 * ( 7.5957 * c119 + 0.8969 * c115 + 0.40955 * c120 + 0.49294 * c121) ;
            const double c140 =  - c139;
            const double c141 = std::pow(c64, 2);
            const double c142 = c140 / c141;
            const double c143 = c65 + 1.;
            const double c144 = c142 / c143;
            const double c145 = 0.0621814 * ( c66 * c138 + c63 * c144) ;
            const double c146 = std::pow(c41, 3);
            const double c147 = 4. * c146 * c106;
            const double c148 = 0.05137 * c115;
            const double c149 = 0.0310907 * ( 14.1189 * c119 + 1.549425 * c115 + 0.84155 * c120 + 0.62517 * c121) ;
            const double c150 =  - c149;
            const double c151 = std::pow(c70, 2);
            const double c152 = c150 / c151;
            const double c153 = c71 + 1.;
            const double c154 = c152 / c153;
            const double c155 = c145 - 0.0310907 * ( c72 * c148 + c69 * c154) ;
            const double c156 = c59 * c155;
            const double c157 = c156 + c73 * c136;
            const double c158 = ( c60 * c111 + c44 * c137)  / c62 - c145 + ( c74 * c147 + c68 * c157)  / c61;
            const double c159 = c75 + c37 * c158 + c100;
            const double c160 = std::pow(c77, -2);
            const double c161 = 0.0031 * c81;
            const double c162 =  - c160 * c161;
            const double c163 = std::pow(c21, -3);
            const double c164 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c165 = gammabb * c164;
            const double c166 = 0.038 * c165;
            const double c167 = -2. * c163 * c166;
            const double c168 = std::pow(c24, -0.66666666666666666666);
            const double c169 = std::pow(c23, 2);
            const double c170 = c85 / c169;
            const double c171 = 0.33333333333333333333 * c168 * c170;
            const double c172 = 0.05137 * c171;
            const double c173 = 0.25 * c171;
            const double c174 = 2. * c28;
            const double c175 = c173 / c174;
            const double c176 = 0.0310907 * ( 14.1189 * c175 + 1.549425 * c171 + 0.84155 * ( c28 * c171 + c25 * c175)  + 0.62517 * 2. * c27 * c173) ;
            const double c177 =  - c176;
            const double c178 = std::pow(c29, 2);
            const double c179 = c177 / c178;
            const double c180 = c30 + 1.;
            const double c181 = c179 / c180;
            const double c182 = 0.0310907 * ( c31 * c172 + c26 * c181) ;
            const double c183 = c32 + rhob * c182;
            const double c184 = -1.66666666666666666666 * c19;
            const double c185 = taub * c184 - c165 / 8.;
            const double c186 = c35 * c183 + c33 * c185;
            const double c187 = -2. * rhoa;
            const double c188 = c187 / c105;
            const double c189 = 2. * rhoa;
            const double c190 = c189 / c105;
            const double c191 = c39 * c188 + c38 * c190;
            const double c192 = 2. * c41 * c188;
            const double c193 = c43 * c191 + c40 * c192;
            const double c194 = -1.9999999999999998 * rhoa;
            const double c195 = c194 / c105;
            const double c196 = 1.9999999999999998 * rhoa;
            const double c197 = c196 / c105;
            const double c198 = 0.5 * ( 1.33333333333333333333 * c130 * c195 + 1.33333333333333333333 * c133 * c197) ;
            const double c199 = 0.0337738 * ( c129 + c56 * c198) ;
            const double c200 = 4. * c146 * c188;
            const double c201 = c156 + c73 * c198;
            const double c202 = ( c60 * c193 + c44 * c199)  / c62 - c145 + ( c74 * c200 + c68 * c201)  / c61;
            const double c203 = c75 + c37 * c202 + c183;
            const double c204 = 0.0031 * c165;
            const double c205 =  - c160 * c204;
            const double c206 = 0.038 * c1;
            const double c207 = -2. * c79 * c206;
            const double c208 =  - c1 / 8.;
            const double c209 = c15 * c208;
            const double c210 = 0.0031 * c1;
            const double c211 =  - c160 * c210;
            const double c212 = 0.038 * c19;
            const double c213 = -2. * c163 * c212;
            const double c214 =  - c19 / 8.;
            const double c215 = c33 * c214;
            const double c216 = 0.0031 * c19;
            const double c217 =  - c160 * c216;
            const double c218 = c15 * c16;
            const double c219 = c33 * c34;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? 0.21940410461360743342 * (  - ( c18 * c83 + c4 * c103) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c78 * c159 + c76 * c162 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? 0.21940410461360743342 * (  - ( c36 * c167 + c22 * c186) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c78 * c203 + c76 * c205 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? 0.21940410461360743342 * (  - ( c18 * c207 + c4 * c209) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c76 * c211 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? 0.21940410461360743342 * (  - ( c36 * c213 + c22 * c215) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c76 * c217 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? 0.21940410461360743342 * (  - c4 * c218)  : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? 0.21940410461360743342 * (  - c22 * c219)  : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c220 = std::pow(c3, -4);
            const double c221 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c222 = 0.33333333333333333333 * ( c87 * -0.66666666666666666666 * std::pow(c6, -1.66666666666666666666) * c87 + c84 * (  - 2. * c5 * Pi * c85)  / std::pow(c86, 2)) ;
            const double c223 = 0.25 * c222;
            const double c224 = c223 / c91 - ( 2. * c92 * c90)  / std::pow(c91, 2);
            const double c225 = c99 + c99 + rhoa * 0.0310907 * ( c89 * c98 + c13 * 0.05137 * c222 + c98 * c89 + c8 * ( ( (  - 0.0310907 * ( 14.1189 * c224 + 1.549425 * c222 + 0.84155 * ( c88 * c92 + c10 * c222 + c92 * c88 + c7 * c224)  + 0.62517 * 2. * ( std::pow(c90, 2) + c9 * c223) ) )  / c95 - ( 2. * c11 * c93 * c94)  / std::pow(c95, 2))  / c97 - std::pow(c96, 2) / std::pow(c97, 2)) ) ;
            const double c226 = 2. * c37;
            const double c227 = c226 * c104;
            const double c228 = std::pow(c105, 2);
            const double c229 = (  - c227)  / c228;
            const double c230 = c226 * c107;
            const double c231 = 0.33333333333333333333 * ( c114 * -0.66666666666666666666 * std::pow(c46, -1.66666666666666666666) * c114 + c112 * (  - 2. * c45 * Pi * c85)  / std::pow(c113, 2)) ;
            const double c232 = 0.25 * c231;
            const double c233 = c232 / c118 - ( 2. * c119 * c117)  / std::pow(c118, 2);
            const double c234 = c115 * c119 + c50 * c231 + c119 * c115 + c47 * c233;
            const double c235 = 2. * ( std::pow(c117, 2) + c49 * c232) ;
            const double c236 = c59 * ( c116 * c127 + c55 * 0.0278125 * c231 + c127 * c116 + c48 * ( ( (  - 0.0337738 * ( 10.357 * c233 + 0.905775 * c231 + 0.220065 * c234 + 0.49671 * c235) )  / c124 - ( 2. * c53 * c122 * c123)  / std::pow(c124, 2))  / c126 - std::pow(c125, 2) / std::pow(c126, 2)) ) ;
            const double c237 = c136 * c128;
            const double c238 = std::pow(c57, -0.66666666666666666666);
            const double c239 = c226 * c131;
            const double c240 = std::pow(c58, -0.66666666666666666666);
            const double c241 = c226 * c134;
            const double c242 = 0.5 * ( 1.33333333333333333333 * ( c132 * 0.33333333333333333333 * c238 * c132 + c130 * (  - c239)  / c228)  + 1.33333333333333333333 * ( c135 * 0.33333333333333333333 * c240 * c135 + c133 * (  - c241)  / c228) ) ;
            const double c243 = 0.0621814 * ( c138 * c144 + c66 * 0.053425 * c231 + c144 * c138 + c63 * ( ( (  - 0.0621814 * ( 7.5957 * c233 + 0.8969 * c231 + 0.40955 * c234 + 0.49294 * c235) )  / c141 - ( 2. * c64 * c139 * c140)  / std::pow(c141, 2))  / c143 - std::pow(c142, 2) / std::pow(c143, 2)) ) ;
            const double c244 = c59 * ( c243 - 0.0310907 * ( c148 * c154 + c72 * 0.05137 * c231 + c154 * c148 + c69 * ( ( (  - 0.0310907 * ( 14.1189 * c233 + 1.549425 * c231 + 0.84155 * c234 + 0.62517 * c235) )  / c151 - ( 2. * c70 * c149 * c150)  / std::pow(c151, 2))  / c153 - std::pow(c152, 2) / std::pow(c153, 2)) ) ) ;
            const double c245 = c136 * c155;
            const double c246 = std::pow(c77, -3);
            const double c247 = 2. / c105;
            const double c248 = c247 - c227 / c228;
            const double c249 = c128 * c198 + c236;
            const double c250 = 0.33333333333333333333 * c238 * c195;
            const double c251 = 1.9999999999999998 / c105;
            const double c252 = 0.33333333333333333333 * c240 * c197;
            const double c253 = 0.5 * ( 1.33333333333333333333 * ( c132 * c250 + c130 * ( c251 - c239 / c228) )  + 1.33333333333333333333 * ( c135 * c252 + c133 * (  - ( c251 + c241 / c228) ) ) ) ;
            const double c254 = 3. * c42 * c188;
            const double c255 = c155 * c198 + c244;
            const double c256 = -2. * c246 * c204;
            const double c257 = -3. * c220 * c206;
            const double c258 = -2. * c246 * c210;
            const double c259 = -2. * c246 * c216;
            const double c260 = std::pow(c21, -4);
            const double c261 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c262 = 0.33333333333333333333 * ( c170 * -0.66666666666666666666 * std::pow(c24, -1.66666666666666666666) * c170 + c168 * (  - 2. * c23 * Pi * c85)  / std::pow(c169, 2)) ;
            const double c263 = 0.25 * c262;
            const double c264 = c263 / c174 - ( 2. * c175 * c173)  / std::pow(c174, 2);
            const double c265 = c182 + c182 + rhob * 0.0310907 * ( c172 * c181 + c31 * 0.05137 * c262 + c181 * c172 + c26 * ( ( (  - 0.0310907 * ( 14.1189 * c264 + 1.549425 * c262 + 0.84155 * ( c171 * c175 + c28 * c262 + c175 * c171 + c25 * c264)  + 0.62517 * 2. * ( std::pow(c173, 2) + c27 * c263) ) )  / c178 - ( 2. * c29 * c176 * c177)  / std::pow(c178, 2))  / c180 - std::pow(c179, 2) / std::pow(c180, 2)) ) ;
            const double c266 = (  - c226 * c187)  / c228;
            const double c267 = 0.5 * ( 1.33333333333333333333 * ( c195 * c250 + c130 * (  - c226 * c194)  / c228)  + 1.33333333333333333333 * ( c197 * c252 + c133 * (  - c226 * c196)  / c228) ) ;
            const double c268 = -3. * c260 * c212;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? 0.21940410461360743342 * (  - ( c83 * c103 + c18 * -2. * ( c82 * -3. * c220 * c82 + c79 * 0.038 * c221)  + c103 * c83 + c4 * ( c100 * c102 + c17 * c225 + c102 * c100 + c15 * ( taua * -1.66666666666666666666 * c80 - c221 / 8.) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c159 * c162 + c78 * ( c158 + c158 + c37 * ( ( c111 * c137 + c60 * ( c109 * c110 + c43 * ( c106 * c108 + c39 * c229 + c108 * c106 + c38 * (  - c230)  / c228)  + c110 * c109 + c40 * 2. * ( std::pow(c106, 2) + c41 * c229) )  + c137 * c111 + c44 * 0.0337738 * ( c128 * c136 + c236 + c237 + c56 * c242) )  / c62 - c243 + ( c147 * c157 + c74 * 4. * ( c106 * 3. * c42 * c106 + c146 * c229)  + c157 * c147 + c68 * ( c155 * c136 + c244 + c245 + c73 * c242) )  / c61)  + c225)  + c162 * c159 + c76 * (  - ( c161 * -2. * c246 * c161 + c160 * 0.0031 * c221) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c159 * c205 + c78 * ( c202 + c158 + c37 * ( ( c111 * c199 + c60 * ( c109 * c192 + c43 * ( c106 * c190 + c39 * c248 + c108 * c188 + c38 * (  - ( c247 + c230 / c228) ) )  + c110 * c191 + c40 * 2. * ( c106 * c188 + c41 * c248) )  + c137 * c193 + c44 * 0.0337738 * ( c249 + c237 + c56 * c253) )  / c62 - c243 + ( c147 * c201 + c74 * 4. * ( c106 * c254 + c146 * c248)  + c157 * c200 + c68 * ( c255 + c245 + c73 * c253) )  / c61) )  + c162 * c203 + c76 * (  - c161 * c256)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? 0.21940410461360743342 * (  - ( c83 * c209 + c18 * -2. * ( c82 * c257 + c79 * 0.038 * c80)  + c103 * c207 + c4 * ( c100 * c208 + c15 * (  - c80 / 8.) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c159 * c211 + c76 * (  - ( c161 * c258 + c160 * 0.0031 * c80) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c159 * c217 + c76 * (  - c161 * c259)  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? 0.21940410461360743342 * (  - ( c83 * c218 + c4 * ( c100 * c16 + c15 * c101) ) )  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? 0.21940410461360743342 * (  - ( c167 * c186 + c36 * -2. * ( c166 * -3. * c260 * c166 + c163 * 0.038 * c261)  + c186 * c167 + c22 * ( c183 * c185 + c35 * c265 + c185 * c183 + c33 * ( taub * -1.66666666666666666666 * c164 - c261 / 8.) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c203 * c205 + c78 * ( c202 + c202 + c37 * ( ( c193 * c199 + c60 * ( c191 * c192 + c43 * ( c188 * c190 + c39 * c266 + c190 * c188 + c38 * (  - c226 * c189)  / c228)  + c192 * c191 + c40 * 2. * ( std::pow(c188, 2) + c41 * c266) )  + c199 * c193 + c44 * 0.0337738 * ( c249 + c198 * c128 + c56 * c267) )  / c62 - c243 + ( c200 * c201 + c74 * 4. * ( c188 * c254 + c146 * c266)  + c201 * c200 + c68 * ( c255 + c198 * c155 + c73 * c267) )  / c61)  + c265)  + c205 * c203 + c76 * (  - ( c204 * c256 + c160 * 0.0031 * c261) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c203 * c211 + c76 * (  - c204 * c258)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? 0.21940410461360743342 * (  - ( c167 * c215 + c36 * -2. * ( c166 * c268 + c163 * 0.038 * c164)  + c186 * c213 + c22 * ( c183 * c214 + c33 * (  - c164 / 8.) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c203 * c217 + c76 * (  - ( c204 * c259 + c160 * 0.0031 * c164) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? 0.21940410461360743342 * (  - ( c167 * c219 + c22 * ( c183 * c34 + c33 * c184) ) )  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? 0.21940410461360743342 * (  - ( c207 * c209 + c18 * -2. * c206 * c257 + c209 * c207) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c76 * (  - c210 * c258)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c76 * (  - c210 * c259)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? 0.21940410461360743342 * (  - c207 * c218)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? 0.21940410461360743342 * (  - ( c213 * c215 + c36 * -2. * c212 * c268 + c215 * c213) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c76 * (  - c216 * c259)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? 0.21940410461360743342 * (  - c213 * c219)  : 0.);


            return result;
        }
    }
}

