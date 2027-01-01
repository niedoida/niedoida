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
        XCFunctionalData m05_c_functional(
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

            const double c1 = Pi * rhoa;
            const double c2 = 48. / c1;
            const double c3 = std::pow(c2, 0.33333333333333333333);
            const double c4 = 0.05137 * c3 + 1.;
            const double c5 = 0.25 * c3;
            const double c6 = std::sqrt(c5);
            const double c7 = 0.0310907 * ( 14.1189 * c6 + 1.549425 * c3 + 0.84155 * c3 * c6 + 0.62517 * std::pow(c5, 2)) ;
            const double c8 = 1. / c7;
            const double c9 = std::log1p(c8);
            const double c10 = 0.0310907 * c4 * c9;
            const double c11 = rhoa * c10;
            const double c12 = std::pow(rhoa, -2.66666666666666666666);
            const double c13 = gammaaa * c12;
            const double c14 = std::pow(rhoa, -1.66666666666666666666);
            const double c15 = 8. * taua * c14;
            const double c16 = 1. - c13 / c15;
            const double c17 = c11 * c16;
            const double c18 = 0.06 * c13 + 1.;
            const double c19 = std::pow(c18, -1);
            const double c20 = 0.06 * c13 * c19;
            const double c21 = horner(c20, 1, 3.77344, -26.04463, 30.69913, -9.22695);
            const double c22 = Pi * rhob;
            const double c23 = 48. / c22;
            const double c24 = std::pow(c23, 0.33333333333333333333);
            const double c25 = 0.05137 * c24 + 1.;
            const double c26 = 0.25 * c24;
            const double c27 = std::sqrt(c26);
            const double c28 = 0.0310907 * ( 14.1189 * c27 + 1.549425 * c24 + 0.84155 * c24 * c27 + 0.62517 * std::pow(c26, 2)) ;
            const double c29 = 1. / c28;
            const double c30 = std::log1p(c29);
            const double c31 = 0.0310907 * c25 * c30;
            const double c32 = rhob * c31;
            const double c33 = std::pow(rhob, -2.66666666666666666666);
            const double c34 = gammabb * c33;
            const double c35 = std::pow(rhob, -1.66666666666666666666);
            const double c36 = 8. * taub * c35;
            const double c37 = 1. - c34 / c36;
            const double c38 = c32 * c37;
            const double c39 = 0.06 * c34 + 1.;
            const double c40 = std::pow(c39, -1);
            const double c41 = 0.06 * c34 * c40;
            const double c42 = horner(c41, 1, 3.77344, -26.04463, 30.69913, -9.22695);
            const double c43 = rhoa + rhob;
            const double c44 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c45 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c46 = c44 * c45;
            const double c47 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c48 = std::pow(c47, 2);
            const double c49 = c48 + 1.;
            const double c50 = c46 * c49;
            const double c51 = Pi * c43;
            const double c52 = 48. / c51;
            const double c53 = std::pow(c52, 0.33333333333333333333);
            const double c54 = 0.0278125 * c53 + 1.;
            const double c55 = 0.25 * c53;
            const double c56 = std::sqrt(c55);
            const double c57 = c53 * c56;
            const double c58 = std::pow(c55, 2);
            const double c59 = 0.0337738 * ( 10.357 * c56 + 0.905775 * c53 + 0.220065 * c57 + 0.49671 * c58) ;
            const double c60 = 1. / c59;
            const double c61 = std::log1p(c60);
            const double c62 = c54 * c61;
            const double c63 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c64 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c65 = 0.5 * ( std::pow(c63, 1.33333333333333333333) + std::pow(c64, 1.33333333333333333333) - 2.) ;
            const double c66 = 0.0337738 * c62 * c65;
            const double c67 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c68 = 1.70992093416136527557 * c67;
            const double c69 = 0.053425 * c53 + 1.;
            const double c70 = 0.0621814 * ( 7.5957 * c56 + 0.8969 * c53 + 0.40955 * c57 + 0.49294 * c58) ;
            const double c71 = 1. / c70;
            const double c72 = std::log1p(c71);
            const double c73 = 0.0621814 * c69 * c72;
            const double c74 = std::pow(c47, 4);
            const double c75 = 0.05137 * c53 + 1.;
            const double c76 = 0.0310907 * ( 14.1189 * c56 + 1.549425 * c53 + 0.84155 * c57 + 0.62517 * c58) ;
            const double c77 = 1. / c76;
            const double c78 = std::log1p(c77);
            const double c79 = c73 - 0.0310907 * c75 * c78;
            const double c80 = c79 * c65;
            const double c81 = ( c50 * c66)  / c68 - c73 + ( c74 * c80)  / c67;
            const double c82 = c43 * c81 + c11 + c32;
            const double c83 = c13 + c34;
            const double c84 = 0.0031 * c83 + 1.;
            const double c85 = std::pow(c84, -1);
            const double c86 = 0.0031 * c83 * c85;
            const double c87 = horner(c86, 1, 3.78569, -14.15261, -7.46589, 17.94491);
            result.e = (rhoa >= eps ?  - c17 * c21 : 0.) + (rhob >= eps ?  - c38 * c42 : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * c87 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c88 = std::pow(c2, -0.66666666666666666666);
            const double c89 = -48. * Pi;
            const double c90 = std::pow(c1, 2);
            const double c91 = c89 / c90;
            const double c92 = 0.33333333333333333333 * c88 * c91;
            const double c93 = 0.05137 * c92;
            const double c94 = 0.25 * c92;
            const double c95 = 2. * c6;
            const double c96 = c94 / c95;
            const double c97 = 0.0310907 * ( 14.1189 * c96 + 1.549425 * c92 + 0.84155 * ( c6 * c92 + c3 * c96)  + 0.62517 * 2. * c5 * c94) ;
            const double c98 =  - c97;
            const double c99 = std::pow(c7, 2);
            const double c100 = c98 / c99;
            const double c101 = c8 + 1.;
            const double c102 = c100 / c101;
            const double c103 = 0.0310907 * ( c9 * c93 + c4 * c102) ;
            const double c104 = c10 + rhoa * c103;
            const double c105 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c106 = gammaaa * c105;
            const double c107 = -1.66666666666666666666 * c12;
            const double c108 = 8. * taua * c107;
            const double c109 = c108 * c13;
            const double c110 = std::pow(c15, 2);
            const double c111 =  - ( c106 / c15 - c109 / c110) ;
            const double c112 = c16 * c104 + c11 * c111;
            const double c113 = horner(c20, 3.77344, -52.08926, 92.09739, -36.9078);
            const double c114 = std::pow(c18, -2);
            const double c115 = 0.06 * c106;
            const double c116 =  - c114 * c115;
            const double c117 = 0.06 * ( c19 * c106 + c13 * c116) ;
            const double c118 = c113 * c117;
            const double c119 = 2. * rhob;
            const double c120 = std::pow(c43, 2);
            const double c121 = c119 / c120;
            const double c122 = -2. * rhob;
            const double c123 = c122 / c120;
            const double c124 = c45 * c121 + c44 * c123;
            const double c125 = 2. * c47 * c121;
            const double c126 = c49 * c124 + c46 * c125;
            const double c127 = std::pow(c52, -0.66666666666666666666);
            const double c128 = std::pow(c51, 2);
            const double c129 = c89 / c128;
            const double c130 = 0.33333333333333333333 * c127 * c129;
            const double c131 = 0.0278125 * c130;
            const double c132 = 0.25 * c130;
            const double c133 = 2. * c56;
            const double c134 = c132 / c133;
            const double c135 = c56 * c130 + c53 * c134;
            const double c136 = 2. * c55 * c132;
            const double c137 = 0.0337738 * ( 10.357 * c134 + 0.905775 * c130 + 0.220065 * c135 + 0.49671 * c136) ;
            const double c138 =  - c137;
            const double c139 = std::pow(c59, 2);
            const double c140 = c138 / c139;
            const double c141 = c60 + 1.;
            const double c142 = c140 / c141;
            const double c143 = c61 * c131 + c54 * c142;
            const double c144 = c65 * c143;
            const double c145 = std::pow(c63, 0.33333333333333333333);
            const double c146 = 1.9999999999999998 * rhob;
            const double c147 = c146 / c120;
            const double c148 = std::pow(c64, 0.33333333333333333333);
            const double c149 = -1.9999999999999998 * rhob;
            const double c150 = c149 / c120;
            const double c151 = 0.5 * ( 1.33333333333333333333 * c145 * c147 + 1.33333333333333333333 * c148 * c150) ;
            const double c152 = 0.0337738 * ( c144 + c62 * c151) ;
            const double c153 = 0.053425 * c130;
            const double c154 = 0.0621814 * ( 7.5957 * c134 + 0.8969 * c130 + 0.40955 * c135 + 0.49294 * c136) ;
            const double c155 =  - c154;
            const double c156 = std::pow(c70, 2);
            const double c157 = c155 / c156;
            const double c158 = c71 + 1.;
            const double c159 = c157 / c158;
            const double c160 = 0.0621814 * ( c72 * c153 + c69 * c159) ;
            const double c161 = std::pow(c47, 3);
            const double c162 = 4. * c161 * c121;
            const double c163 = 0.05137 * c130;
            const double c164 = 0.0310907 * ( 14.1189 * c134 + 1.549425 * c130 + 0.84155 * c135 + 0.62517 * c136) ;
            const double c165 =  - c164;
            const double c166 = std::pow(c76, 2);
            const double c167 = c165 / c166;
            const double c168 = c77 + 1.;
            const double c169 = c167 / c168;
            const double c170 = c160 - 0.0310907 * ( c78 * c163 + c75 * c169) ;
            const double c171 = c65 * c170;
            const double c172 = c171 + c79 * c151;
            const double c173 = ( c66 * c126 + c50 * c152)  / c68 - c160 + ( c80 * c162 + c74 * c172)  / c67;
            const double c174 = c81 + c43 * c173 + c104;
            const double c175 = horner(c86, 3.78569, -28.30522, -22.39767, 71.77964);
            const double c176 = std::pow(c84, -2);
            const double c177 = 0.0031 * c106;
            const double c178 =  - c176 * c177;
            const double c179 = 0.0031 * ( c85 * c106 + c83 * c178) ;
            const double c180 = c175 * c179;
            const double c181 = std::pow(c23, -0.66666666666666666666);
            const double c182 = std::pow(c22, 2);
            const double c183 = c89 / c182;
            const double c184 = 0.33333333333333333333 * c181 * c183;
            const double c185 = 0.05137 * c184;
            const double c186 = 0.25 * c184;
            const double c187 = 2. * c27;
            const double c188 = c186 / c187;
            const double c189 = 0.0310907 * ( 14.1189 * c188 + 1.549425 * c184 + 0.84155 * ( c27 * c184 + c24 * c188)  + 0.62517 * 2. * c26 * c186) ;
            const double c190 =  - c189;
            const double c191 = std::pow(c28, 2);
            const double c192 = c190 / c191;
            const double c193 = c29 + 1.;
            const double c194 = c192 / c193;
            const double c195 = 0.0310907 * ( c30 * c185 + c25 * c194) ;
            const double c196 = c31 + rhob * c195;
            const double c197 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c198 = gammabb * c197;
            const double c199 = -1.66666666666666666666 * c33;
            const double c200 = 8. * taub * c199;
            const double c201 = c200 * c34;
            const double c202 = std::pow(c36, 2);
            const double c203 =  - ( c198 / c36 - c201 / c202) ;
            const double c204 = c37 * c196 + c32 * c203;
            const double c205 = horner(c41, 3.77344, -52.08926, 92.09739, -36.9078);
            const double c206 = std::pow(c39, -2);
            const double c207 = 0.06 * c198;
            const double c208 =  - c206 * c207;
            const double c209 = 0.06 * ( c40 * c198 + c34 * c208) ;
            const double c210 = c205 * c209;
            const double c211 = -2. * rhoa;
            const double c212 = c211 / c120;
            const double c213 = 2. * rhoa;
            const double c214 = c213 / c120;
            const double c215 = c45 * c212 + c44 * c214;
            const double c216 = 2. * c47 * c212;
            const double c217 = c49 * c215 + c46 * c216;
            const double c218 = -1.9999999999999998 * rhoa;
            const double c219 = c218 / c120;
            const double c220 = 1.9999999999999998 * rhoa;
            const double c221 = c220 / c120;
            const double c222 = 0.5 * ( 1.33333333333333333333 * c145 * c219 + 1.33333333333333333333 * c148 * c221) ;
            const double c223 = 0.0337738 * ( c144 + c62 * c222) ;
            const double c224 = 4. * c161 * c212;
            const double c225 = c171 + c79 * c222;
            const double c226 = ( c66 * c217 + c50 * c223)  / c68 - c160 + ( c80 * c224 + c74 * c225)  / c67;
            const double c227 = c81 + c43 * c226 + c196;
            const double c228 = 0.0031 * c198;
            const double c229 =  - c176 * c228;
            const double c230 = 0.0031 * ( c85 * c198 + c83 * c229) ;
            const double c231 = c175 * c230;
            const double c232 =  - c12 / c15;
            const double c233 = c11 * c232;
            const double c234 = 0.06 * c12;
            const double c235 =  - c114 * c234;
            const double c236 = 0.06 * ( c19 * c12 + c13 * c235) ;
            const double c237 = c113 * c236;
            const double c238 = 0.0031 * c12;
            const double c239 =  - c176 * c238;
            const double c240 = 0.0031 * ( c85 * c12 + c83 * c239) ;
            const double c241 = c175 * c240;
            const double c242 =  - c33 / c36;
            const double c243 = c32 * c242;
            const double c244 = 0.06 * c33;
            const double c245 =  - c206 * c244;
            const double c246 = 0.06 * ( c40 * c33 + c34 * c245) ;
            const double c247 = c205 * c246;
            const double c248 = 0.0031 * c33;
            const double c249 =  - c176 * c248;
            const double c250 = 0.0031 * ( c85 * c33 + c83 * c249) ;
            const double c251 = c175 * c250;
            const double c252 = 8. * c14;
            const double c253 =  - c252 * c13;
            const double c254 =  - c253 / c110;
            const double c255 = c11 * c254;
            const double c256 = 8. * c35;
            const double c257 =  - c256 * c34;
            const double c258 =  - c257 / c202;
            const double c259 = c32 * c258;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ?  - ( c21 * c112 + c17 * c118)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c87 * c174 + c82 * c180 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ?  - ( c42 * c204 + c38 * c210)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c87 * c227 + c82 * c231 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ?  - ( c21 * c233 + c17 * c237)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * c241 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ?  - ( c42 * c243 + c38 * c247)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * c251 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ?  - c21 * c255 : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ?  - c42 * c259 : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c260 = 0.33333333333333333333 * ( c91 * -0.66666666666666666666 * std::pow(c2, -1.66666666666666666666) * c91 + c88 * (  - 2. * c1 * Pi * c89)  / std::pow(c90, 2)) ;
            const double c261 = 0.25 * c260;
            const double c262 = c261 / c95 - ( 2. * c96 * c94)  / std::pow(c95, 2);
            const double c263 = c103 + c103 + rhoa * 0.0310907 * ( c93 * c102 + c9 * 0.05137 * c260 + c102 * c93 + c4 * ( ( (  - 0.0310907 * ( 14.1189 * c262 + 1.549425 * c260 + 0.84155 * ( c92 * c96 + c6 * c260 + c96 * c92 + c3 * c262)  + 0.62517 * 2. * ( std::pow(c94, 2) + c5 * c261) ) )  / c99 - ( 2. * c7 * c97 * c98)  / std::pow(c99, 2))  / c101 - std::pow(c100, 2) / std::pow(c101, 2)) ) ;
            const double c264 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c265 = c108 * c106;
            const double c266 = std::pow(c110, 2);
            const double c267 = horner(c20, -52.08926, 184.19478, -110.7234);
            const double c268 = std::pow(c18, -3);
            const double c269 = 2. * c43;
            const double c270 = c269 * c119;
            const double c271 = std::pow(c120, 2);
            const double c272 = (  - c270)  / c271;
            const double c273 = c269 * c122;
            const double c274 = 0.33333333333333333333 * ( c129 * -0.66666666666666666666 * std::pow(c52, -1.66666666666666666666) * c129 + c127 * (  - 2. * c51 * Pi * c89)  / std::pow(c128, 2)) ;
            const double c275 = 0.25 * c274;
            const double c276 = c275 / c133 - ( 2. * c134 * c132)  / std::pow(c133, 2);
            const double c277 = c130 * c134 + c56 * c274 + c134 * c130 + c53 * c276;
            const double c278 = 2. * ( std::pow(c132, 2) + c55 * c275) ;
            const double c279 = c65 * ( c131 * c142 + c61 * 0.0278125 * c274 + c142 * c131 + c54 * ( ( (  - 0.0337738 * ( 10.357 * c276 + 0.905775 * c274 + 0.220065 * c277 + 0.49671 * c278) )  / c139 - ( 2. * c59 * c137 * c138)  / std::pow(c139, 2))  / c141 - std::pow(c140, 2) / std::pow(c141, 2)) ) ;
            const double c280 = c151 * c143;
            const double c281 = std::pow(c63, -0.66666666666666666666);
            const double c282 = c269 * c146;
            const double c283 = std::pow(c64, -0.66666666666666666666);
            const double c284 = c269 * c149;
            const double c285 = 0.5 * ( 1.33333333333333333333 * ( c147 * 0.33333333333333333333 * c281 * c147 + c145 * (  - c282)  / c271)  + 1.33333333333333333333 * ( c150 * 0.33333333333333333333 * c283 * c150 + c148 * (  - c284)  / c271) ) ;
            const double c286 = 0.0621814 * ( c153 * c159 + c72 * 0.053425 * c274 + c159 * c153 + c69 * ( ( (  - 0.0621814 * ( 7.5957 * c276 + 0.8969 * c274 + 0.40955 * c277 + 0.49294 * c278) )  / c156 - ( 2. * c70 * c154 * c155)  / std::pow(c156, 2))  / c158 - std::pow(c157, 2) / std::pow(c158, 2)) ) ;
            const double c287 = c65 * ( c286 - 0.0310907 * ( c163 * c169 + c78 * 0.05137 * c274 + c169 * c163 + c75 * ( ( (  - 0.0310907 * ( 14.1189 * c276 + 1.549425 * c274 + 0.84155 * c277 + 0.62517 * c278) )  / c166 - ( 2. * c76 * c164 * c165)  / std::pow(c166, 2))  / c168 - std::pow(c167, 2) / std::pow(c168, 2)) ) ) ;
            const double c288 = c151 * c170;
            const double c289 = horner(c86, -28.30522, -44.79534, 215.33892);
            const double c290 = std::pow(c84, -3);
            const double c291 = 2. / c120;
            const double c292 = c291 - c270 / c271;
            const double c293 = c143 * c222 + c279;
            const double c294 = 0.33333333333333333333 * c281 * c219;
            const double c295 = 1.9999999999999998 / c120;
            const double c296 = 0.33333333333333333333 * c283 * c221;
            const double c297 = 0.5 * ( 1.33333333333333333333 * ( c147 * c294 + c145 * ( c295 - c282 / c271) )  + 1.33333333333333333333 * ( c150 * c296 + c148 * (  - ( c295 + c284 / c271) ) ) ) ;
            const double c298 = 3. * c48 * c212;
            const double c299 = c170 * c222 + c287;
            const double c300 = c289 * c230;
            const double c301 = -2. * c290 * c228;
            const double c302 = c267 * c236;
            const double c303 = -2. * c268 * c234;
            const double c304 = c289 * c240;
            const double c305 = -2. * c290 * c238;
            const double c306 = c289 * c250;
            const double c307 = -2. * c290 * c248;
            const double c308 = 2. * c15 * c252;
            const double c309 = 0.33333333333333333333 * ( c183 * -0.66666666666666666666 * std::pow(c23, -1.66666666666666666666) * c183 + c181 * (  - 2. * c22 * Pi * c89)  / std::pow(c182, 2)) ;
            const double c310 = 0.25 * c309;
            const double c311 = c310 / c187 - ( 2. * c188 * c186)  / std::pow(c187, 2);
            const double c312 = c195 + c195 + rhob * 0.0310907 * ( c185 * c194 + c30 * 0.05137 * c309 + c194 * c185 + c25 * ( ( (  - 0.0310907 * ( 14.1189 * c311 + 1.549425 * c309 + 0.84155 * ( c184 * c188 + c27 * c309 + c188 * c184 + c24 * c311)  + 0.62517 * 2. * ( std::pow(c186, 2) + c26 * c310) ) )  / c191 - ( 2. * c28 * c189 * c190)  / std::pow(c191, 2))  / c193 - std::pow(c192, 2) / std::pow(c193, 2)) ) ;
            const double c313 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c314 = c200 * c198;
            const double c315 = std::pow(c202, 2);
            const double c316 = horner(c41, -52.08926, 184.19478, -110.7234);
            const double c317 = std::pow(c39, -3);
            const double c318 = (  - c269 * c211)  / c271;
            const double c319 = 0.5 * ( 1.33333333333333333333 * ( c219 * c294 + c145 * (  - c269 * c218)  / c271)  + 1.33333333333333333333 * ( c221 * c296 + c148 * (  - c269 * c220)  / c271) ) ;
            const double c320 = c316 * c246;
            const double c321 = -2. * c317 * c244;
            const double c322 = 2. * c36 * c256;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ?  - ( c112 * c118 + c21 * ( c104 * c111 + c16 * c263 + c111 * c104 + c11 * (  - ( c264 / c15 - c265 / c110 - ( ( c13 * 8. * taua * -1.66666666666666666666 * c105 + c265)  / c110 - ( 2. * c15 * c108 * c109)  / c266) ) ) )  + c118 * c112 + c17 * ( c117 * c267 * c117 + c113 * 0.06 * ( c106 * c116 + c19 * c264 + c116 * c106 + c13 * (  - ( c115 * -2. * c268 * c115 + c114 * 0.06 * c264) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c174 * c180 + c87 * ( c173 + c173 + c43 * ( ( c126 * c152 + c66 * ( c124 * c125 + c49 * ( c121 * c123 + c45 * c272 + c123 * c121 + c44 * (  - c273)  / c271)  + c125 * c124 + c46 * 2. * ( std::pow(c121, 2) + c47 * c272) )  + c152 * c126 + c50 * 0.0337738 * ( c143 * c151 + c279 + c280 + c62 * c285) )  / c68 - c286 + ( c162 * c172 + c80 * 4. * ( c121 * 3. * c48 * c121 + c161 * c272)  + c172 * c162 + c74 * ( c170 * c151 + c287 + c288 + c79 * c285) )  / c67)  + c263)  + c180 * c174 + c82 * ( c179 * c289 * c179 + c175 * 0.0031 * ( c106 * c178 + c85 * c264 + c178 * c106 + c83 * (  - ( c177 * -2. * c290 * c177 + c176 * 0.0031 * c264) ) ) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c174 * c231 + c87 * ( c226 + c173 + c43 * ( ( c126 * c223 + c66 * ( c124 * c216 + c49 * ( c121 * c214 + c45 * c292 + c123 * c212 + c44 * (  - ( c291 + c273 / c271) ) )  + c125 * c215 + c46 * 2. * ( c121 * c212 + c47 * c292) )  + c152 * c217 + c50 * 0.0337738 * ( c293 + c280 + c62 * c297) )  / c68 - c286 + ( c162 * c225 + c80 * 4. * ( c121 * c298 + c161 * c292)  + c172 * c224 + c74 * ( c299 + c288 + c79 * c297) )  / c67) )  + c180 * c227 + c82 * ( c179 * c300 + c175 * 0.0031 * ( c106 * c229 + c178 * c198 + c83 * (  - c177 * c301) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ?  - ( c112 * c237 + c21 * ( c104 * c232 + c11 * (  - ( c105 / c15 - ( c108 * c12)  / c110) ) )  + c118 * c233 + c17 * ( c117 * c302 + c113 * 0.06 * ( c106 * c235 + c19 * c105 + c116 * c12 + c13 * (  - ( c115 * c303 + c114 * 0.06 * c105) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c174 * c241 + c82 * ( c179 * c304 + c175 * 0.0031 * ( c106 * c239 + c85 * c105 + c178 * c12 + c83 * (  - ( c177 * c305 + c176 * 0.0031 * c105) ) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c174 * c251 + c82 * ( c179 * c306 + c175 * 0.0031 * ( c106 * c249 + c178 * c33 + c83 * (  - c177 * c307) ) )  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ?  - ( c21 * ( c104 * c254 + c11 * (  - ( (  - c252 * c106)  / c110 - ( ( c13 * 8. * c107)  / c110 - ( c308 * c109)  / c266) ) ) )  + c118 * c255)  : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ?  - ( c204 * c210 + c42 * ( c196 * c203 + c37 * c312 + c203 * c196 + c32 * (  - ( c313 / c36 - c314 / c202 - ( ( c34 * 8. * taub * -1.66666666666666666666 * c197 + c314)  / c202 - ( 2. * c36 * c200 * c201)  / c315) ) ) )  + c210 * c204 + c38 * ( c209 * c316 * c209 + c205 * 0.06 * ( c198 * c208 + c40 * c313 + c208 * c198 + c34 * (  - ( c207 * -2. * c317 * c207 + c206 * 0.06 * c313) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c227 * c231 + c87 * ( c226 + c226 + c43 * ( ( c217 * c223 + c66 * ( c215 * c216 + c49 * ( c212 * c214 + c45 * c318 + c214 * c212 + c44 * (  - c269 * c213)  / c271)  + c216 * c215 + c46 * 2. * ( std::pow(c212, 2) + c47 * c318) )  + c223 * c217 + c50 * 0.0337738 * ( c293 + c222 * c143 + c62 * c319) )  / c68 - c286 + ( c224 * c225 + c80 * 4. * ( c212 * c298 + c161 * c318)  + c225 * c224 + c74 * ( c299 + c222 * c170 + c79 * c319) )  / c67)  + c312)  + c231 * c227 + c82 * ( c230 * c300 + c175 * 0.0031 * ( c198 * c229 + c85 * c313 + c229 * c198 + c83 * (  - ( c228 * c301 + c176 * 0.0031 * c313) ) ) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c227 * c241 + c82 * ( c230 * c304 + c175 * 0.0031 * ( c198 * c239 + c229 * c12 + c83 * (  - c228 * c305) ) )  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ?  - ( c204 * c247 + c42 * ( c196 * c242 + c32 * (  - ( c197 / c36 - ( c200 * c33)  / c202) ) )  + c210 * c243 + c38 * ( c209 * c320 + c205 * 0.06 * ( c198 * c245 + c40 * c197 + c208 * c33 + c34 * (  - ( c207 * c321 + c206 * 0.06 * c197) ) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c227 * c251 + c82 * ( c230 * c306 + c175 * 0.0031 * ( c198 * c249 + c85 * c197 + c229 * c33 + c83 * (  - ( c228 * c307 + c176 * 0.0031 * c197) ) ) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ?  - ( c42 * ( c196 * c258 + c32 * (  - ( (  - c256 * c198)  / c202 - ( ( c34 * 8. * c199)  / c202 - ( c322 * c201)  / c315) ) ) )  + c210 * c259)  : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ?  - ( c233 * c237 + c237 * c233 + c17 * ( c236 * c302 + c113 * 0.06 * ( c12 * c235 + c235 * c12 + c13 * (  - c234 * c303) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * ( c240 * c304 + c175 * 0.0031 * ( c12 * c239 + c239 * c12 + c83 * (  - c238 * c305) ) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c82 * ( c240 * c306 + c175 * 0.0031 * ( c12 * c249 + c239 * c33 + c83 * (  - c238 * c307) ) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ?  - ( c21 * c11 * (  - (  - c252 * c12)  / c110)  + c237 * c255)  : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ?  - ( c243 * c247 + c247 * c243 + c38 * ( c246 * c320 + c205 * 0.06 * ( c33 * c245 + c245 * c33 + c34 * (  - c244 * c321) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c82 * ( c250 * c306 + c175 * 0.0031 * ( c33 * c249 + c249 * c33 + c83 * (  - c248 * c307) ) )  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ?  - ( c42 * c32 * (  - (  - c256 * c33)  / c202)  + c247 * c259)  : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ?  - c21 * c11 * (  - (  - c308 * c253)  / c266)  : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ?  - c42 * c32 * (  - (  - c322 * c257)  / c315)  : 0.);


            return result;
        }
    }
}

