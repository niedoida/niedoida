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
        XCFunctionalData m08_hx_c_functional(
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

            const double c1 = rhoa + rhob;
            const double c2 = 5. / 3.;
            const double c3 = 2.8712340001881921 * std::pow(c1, c2);
            const double c4 = taua + taub;
            const double c5 = c3 - c4;
            const double c6 = c3 + c4;
            const double c7 = std::pow(c6, -1);
            const double c8 = c5 * c7;
            const double c9 = horner(c8, 1, -0.40661387, -3.323253, 1.554098, 44.248033, -0.8435193e2, -0.11955581e3, 391.47081, 183.63851, -0.63268223e3, -0.11297403e3, 336.29312);
            const double c10 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c11 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c12 = c10 * c11;
            const double c13 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c14 = std::pow(c13, 2);
            const double c15 = c14 + 1;
            const double c16 = c12 * c15;
            const double c17 = Pi * c1;
            const double c18 = 48. / c17;
            const double c19 = 1. / 3.;
            const double c20 = std::pow(c18, c19);
            const double c21 = ( 0.11125 * c20)  / 4. + 1;
            const double c22 = c20 / 4.;
            const double c23 = std::sqrt(c22);
            const double c24 = 3. / 2.;
            const double c25 = std::pow(c22, c24);
            const double c26 = std::pow(c22, 2);
            const double c27 = 0.0337738 * ( 10.357 * c23 + ( 3.6231 * c20)  / 4. + 0.88026 * c25 + 0.49671 * c26) ;
            const double c28 = 1. / c27;
            const double c29 = std::log1p(c28);
            const double c30 = c21 * c29;
            const double c31 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c32 = 4. / 3.;
            const double c33 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c34 = std::pow(c31, c32) + std::pow(c33, c32) - 2.;
            const double c35 = 0.0337738 * c30 * c34;
            const double c36 = std::pow(2., c19) - 1.;
            const double c37 = 3.4198418683227306 * c36;
            const double c38 = ( 0.21370 * c20)  / 4. + 1;
            const double c39 = 0.0621814 * ( 7.5957 * c23 + ( 3.5876 * c20)  / 4. + 1.6382 * c25 + 0.49294 * c26) ;
            const double c40 = 1. / c39;
            const double c41 = std::log1p(c40);
            const double c42 = 0.0621814 * c38 * c41;
            const double c43 = std::pow(c13, 4);
            const double c44 = ( 0.20548 * c20)  / 4. + 1;
            const double c45 = 0.0310907 * ( 14.1189 * c23 + ( 6.1977 * c20)  / 4. + 3.3662 * c25 + 0.62517 * c26) ;
            const double c46 = 1. / c45;
            const double c47 = std::log1p(c46);
            const double c48 = c42 - 0.0310907 * c44 * c47;
            const double c49 = c48 * c34;
            const double c50 = 2. * c36;
            const double c51 = ( c16 * c35)  / c37 - c42 + ( c43 * c49)  / c50;
            const double c52 = horner(c8, 1.3812334, -2.4683806, -0.11901501e2, -0.54112667e2, 10.055846, 148.00687, 115.6142, 255.91815, 213.20772, -0.48412067e3, -0.43430813e3, 56.627964);
            const double c53 = 2. / 3.;
            const double c54 = std::pow(c31, c53) + std::pow(c33, c53);
            const double c55 = c54 / 2.;
            const double c56 = std::pow(c55, 3);
            const double c57 = std::pow(Pi, 2);
            const double c58 = 3. * c57 * c1;
            const double c59 = std::sqrt(std::pow(c58, c19) / Pi);
            const double c60 = 2. * c59 * c54;
            const double c61 = ( c1 * c60)  / 2.;
            const double c62 = std::pow(c61, -2);
            const double c63 = gammaaa + 2 * gammaab + gammabb;
            const double c64 = 0.06672455060314922 * c62 * c63;
            const double c65 = 0.3109069086965489e-1 * c56;
            const double c66 =  - c51 / c65;
            const double c67 = 0.1243627634786195 * std::expm1(c66);
            const double c68 = c64 / c67;
            const double c69 = 0.3109069086965489e-1 * ( c68 + std::pow(c68, 2) + 1) ;
            const double c70 = std::pow(c69, -1);
            const double c71 = c68 + 1;
            const double c72 = c71 * c64;
            const double c73 = ( c70 * c72)  / 4.;
            const double c74 = std::log1p(c73);
            const double c75 = 0.3109069086965489e-1 * c56 * c74;
            const double c76 = c9 * c51 + c52 * c75;
            result.e = c1 * c76;


            if (n < 1)
                return result;

            // First derivatives

            const double c77 = horner(c8, -0.40661387, -6.646506, 4.662294, 0.176992132e3, -0.42175965e3, -0.71733486e3, 0.274029567e4, 0.146910808e4, -0.569414007e4, -0.11297403e4, 0.369922432e4);
            const double c78 = c2 - 1;
            const double c79 = 2.8712340001881921 * c2 * std::pow(c1, c78);
            const double c80 = std::pow(c6, -2);
            const double c81 =  - c80 * c79;
            const double c82 = c7 * c79 + c5 * c81;
            const double c83 = c77 * c82;
            const double c84 = c51 * c83;
            const double c85 = 2 * rhob;
            const double c86 = std::pow(c1, 2);
            const double c87 = c85 / c86;
            const double c88 = -2 * rhob;
            const double c89 = c88 / c86;
            const double c90 = c11 * c87 + c10 * c89;
            const double c91 = 2 * c13 * c87;
            const double c92 = c15 * c90 + c12 * c91;
            const double c93 = c19 - 1;
            const double c94 = c19 * std::pow(c18, c93);
            const double c95 = -48. * Pi;
            const double c96 = std::pow(c17, 2);
            const double c97 = c95 / c96;
            const double c98 = c94 * c97;
            const double c99 = ( 0.11125 * c98)  / 4.;
            const double c100 = c98 / 4.;
            const double c101 = 2 * c23;
            const double c102 = c100 / c101;
            const double c103 = c24 - 1;
            const double c104 = c24 * std::pow(c22, c103);
            const double c105 = c104 * c100;
            const double c106 = 2 * c22 * c100;
            const double c107 = 0.0337738 * ( 10.357 * c102 + ( 3.6231 * c98)  / 4. + 0.88026 * c105 + 0.49671 * c106) ;
            const double c108 =  - c107;
            const double c109 = std::pow(c27, 2);
            const double c110 = c108 / c109;
            const double c111 = c28 + 1;
            const double c112 = c110 / c111;
            const double c113 = c29 * c99 + c21 * c112;
            const double c114 = c34 * c113;
            const double c115 = c32 - 1;
            const double c116 = c32 * std::pow(c31, c115);
            const double c117 = 1.9999999999999998 * rhob;
            const double c118 = c117 / c86;
            const double c119 = c32 * std::pow(c33, c115);
            const double c120 = -1.9999999999999998 * rhob;
            const double c121 = c120 / c86;
            const double c122 = c116 * c118 + c119 * c121;
            const double c123 = 0.0337738 * ( c114 + c30 * c122) ;
            const double c124 = ( 0.2137 * c98)  / 4.;
            const double c125 = 0.0621814 * ( 7.5957 * c102 + ( 3.5876 * c98)  / 4. + 1.6382 * c105 + 0.49294 * c106) ;
            const double c126 =  - c125;
            const double c127 = std::pow(c39, 2);
            const double c128 = c126 / c127;
            const double c129 = c40 + 1;
            const double c130 = c128 / c129;
            const double c131 = 0.0621814 * ( c41 * c124 + c38 * c130) ;
            const double c132 = std::pow(c13, 3);
            const double c133 = 4 * c132 * c87;
            const double c134 = ( 0.20548 * c98)  / 4.;
            const double c135 = 0.0310907 * ( 0.141189e2 * c102 + ( 6.1977 * c98)  / 4. + 3.3662 * c105 + 0.62517 * c106) ;
            const double c136 =  - c135;
            const double c137 = std::pow(c45, 2);
            const double c138 = c136 / c137;
            const double c139 = c46 + 1;
            const double c140 = c138 / c139;
            const double c141 = c131 - 0.0310907 * ( c47 * c134 + c44 * c140) ;
            const double c142 = c34 * c141;
            const double c143 = c142 + c48 * c122;
            const double c144 = ( c35 * c92 + c16 * c123)  / c37 - c131 + ( c49 * c133 + c43 * c143)  / c50;
            const double c145 = horner(c8, -2.4683806, -0.23803002e2, -0.162338001e3, 0.40223384e2, 0.74003435e3, 0.6936852e3, 0.179142705e4, 0.170566176e4, -0.435708603e4, -0.43430813e4, 0.622907604e3);
            const double c146 = c145 * c82;
            const double c147 = c75 * c146;
            const double c148 = std::pow(c55, 2);
            const double c149 = c53 - 1;
            const double c150 = c53 * std::pow(c31, c149);
            const double c151 = c53 * std::pow(c33, c149);
            const double c152 = c150 * c118 + c151 * c121;
            const double c153 = c152 / 2.;
            const double c154 = 3 * c148 * c153;
            const double c155 = std::pow(c69, -2);
            const double c156 = std::pow(c61, -3);
            const double c157 = 3. * c57;
            const double c158 = ( c19 * std::pow(c58, c93) * c157)  / Pi;
            const double c159 = 2 * c59;
            const double c160 = c158 / c159;
            const double c161 = c54 * c160;
            const double c162 = 2. * ( c161 + c59 * c152) ;
            const double c163 = ( c60 + c1 * c162)  / 2.;
            const double c164 = -2 * c156 * c163;
            const double c165 = 0.0667245506031492 * c63 * c164;
            const double c166 = std::exp(c66);
            const double c167 = 0.3109069086965489e-1 * c154;
            const double c168 = c167 * c51;
            const double c169 = std::pow(c65, 2);
            const double c170 =  - ( c144 / c65 - c168 / c169) ;
            const double c171 = c166 * c170;
            const double c172 = 0.1243627634786195 * c171;
            const double c173 = c172 * c64;
            const double c174 = std::pow(c67, 2);
            const double c175 = c165 / c67 - c173 / c174;
            const double c176 = 0.3109069086965489e-1 * ( c175 + 2 * c68 * c175) ;
            const double c177 =  - c155 * c176;
            const double c178 = c64 * c175 + c71 * c165;
            const double c179 = ( c72 * c177 + c70 * c178)  / 4.;
            const double c180 = c73 + 1;
            const double c181 = c179 / c180;
            const double c182 = 0.3109069086965489e-1 * ( c74 * c154 + c56 * c181) ;
            const double c183 = c84 + c9 * c144 + c147 + c52 * c182;
            const double c184 = -2 * rhoa;
            const double c185 = c184 / c86;
            const double c186 = 2 * rhoa;
            const double c187 = c186 / c86;
            const double c188 = c11 * c185 + c10 * c187;
            const double c189 = 2 * c13 * c185;
            const double c190 = c15 * c188 + c12 * c189;
            const double c191 = -1.9999999999999998 * rhoa;
            const double c192 = c191 / c86;
            const double c193 = 1.9999999999999998 * rhoa;
            const double c194 = c193 / c86;
            const double c195 = c116 * c192 + c119 * c194;
            const double c196 = 0.0337738 * ( c114 + c30 * c195) ;
            const double c197 = 4 * c132 * c185;
            const double c198 = c142 + c48 * c195;
            const double c199 = ( c35 * c190 + c16 * c196)  / c37 - c131 + ( c49 * c197 + c43 * c198)  / c50;
            const double c200 = c150 * c192 + c151 * c194;
            const double c201 = c200 / 2.;
            const double c202 = 3 * c148 * c201;
            const double c203 = 2. * ( c161 + c59 * c200) ;
            const double c204 = ( c60 + c1 * c203)  / 2.;
            const double c205 = -2 * c156 * c204;
            const double c206 = 0.0667245506031492 * c63 * c205;
            const double c207 = 0.3109069086965489e-1 * c202;
            const double c208 = c207 * c51;
            const double c209 =  - ( c199 / c65 - c208 / c169) ;
            const double c210 = c166 * c209;
            const double c211 = 0.1243627634786195 * c210;
            const double c212 = c211 * c64;
            const double c213 = c206 / c67 - c212 / c174;
            const double c214 = 0.3109069086965489e-1 * ( c213 + 2 * c68 * c213) ;
            const double c215 =  - c155 * c214;
            const double c216 = c64 * c213 + c71 * c206;
            const double c217 = ( c72 * c215 + c70 * c216)  / 4.;
            const double c218 = c217 / c180;
            const double c219 = 0.3109069086965489e-1 * ( c74 * c202 + c56 * c218) ;
            const double c220 = c84 + c9 * c199 + c147 + c52 * c219;
            const double c221 = 0.0667245506031492 * c62;
            const double c222 = c221 / c67;
            const double c223 = 0.3109069086965489e-1 * ( c222 + 2 * c68 * c222) ;
            const double c224 =  - c155 * c223;
            const double c225 = c64 * c222 + c71 * c221;
            const double c226 = ( c72 * c224 + c70 * c225)  / 4.;
            const double c227 = c226 / c180;
            const double c228 = 0.3109069086965489e-1 * c56 * c227;
            const double c229 = c52 * c228;
            const double c230 = c1 * c229;
            const double c231 = 0.0667245506031492 * 2 * c62;
            const double c232 = c231 / c67;
            const double c233 = 0.3109069086965489e-1 * ( c232 + 2 * c68 * c232) ;
            const double c234 =  - c155 * c233;
            const double c235 = c64 * c232 + c71 * c231;
            const double c236 = ( c72 * c234 + c70 * c235)  / 4.;
            const double c237 = c236 / c180;
            const double c238 = 0.3109069086965489e-1 * c56 * c237;
            const double c239 = c52 * c238;
            const double c240 =  - c80;
            const double c241 = c5 * c240 - c7;
            const double c242 = c77 * c241;
            const double c243 = c145 * c241;
            const double c244 = c51 * c242 + c75 * c243;
            const double c245 = c1 * c244;
            if (rhoa >= eps)
                result.de_dra = c76 + c1 * c183;
            if (rhob >= eps)
                result.de_drb = c76 + c1 * c220;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c230;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c239;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c230;
            if (tau_a)
                result.de_dta = c245;
            if (tau_b)
                result.de_dtb = c245;


            if (n < 2)
                return result;

            // Second derivatives

            const double c246 = horner(c8, -6.646506, 9.324588, 0.530976396e3, -0.16870386e4, -0.35866743e4, 0.1644177402e5, 0.1028375656e5, -0.4555312056e5, -0.101676627e5, 0.369922432e5);
            const double c247 = 2.8712340001881921 * c2 * c78 * std::pow(c1, c78 - 1);
            const double c248 = std::pow(c6, -3);
            const double c249 = c79 * c81 + c7 * c247 + c81 * c79 + c5 * (  - ( c79 * -2 * c248 * c79 + c80 * c247) ) ;
            const double c250 = c51 * ( c82 * c246 * c82 + c77 * c249) ;
            const double c251 = c144 * c83;
            const double c252 = 2 * c1;
            const double c253 = c252 * c85;
            const double c254 = std::pow(c86, 2);
            const double c255 = (  - c253)  / c254;
            const double c256 = c252 * c88;
            const double c257 = c93 - 1;
            const double c258 = c97 * c19 * c93 * std::pow(c18, c257) * c97 + c94 * (  - 2 * c17 * Pi * c95)  / std::pow(c96, 2);
            const double c259 = c258 / 4.;
            const double c260 = c259 / c101 - ( 2 * c102 * c100)  / std::pow(c101, 2);
            const double c261 = c100 * c24 * c103 * std::pow(c22, c103 - 1) * c100 + c104 * c259;
            const double c262 = 2 * ( std::pow(c100, 2) + c22 * c259) ;
            const double c263 = c34 * ( c99 * c112 + c29 * ( 0.11125 * c258)  / 4. + c112 * c99 + c21 * ( ( (  - 0.0337738 * ( 10.357 * c260 + ( 3.6231 * c258)  / 4. + 0.88026 * c261 + 0.49671 * c262) )  / c109 - ( 2 * c27 * c107 * c108)  / std::pow(c109, 2))  / c111 - std::pow(c110, 2) / std::pow(c111, 2)) ) ;
            const double c264 = c122 * c113;
            const double c265 = c115 - 1;
            const double c266 = c115 * std::pow(c31, c265);
            const double c267 = c252 * c117;
            const double c268 = (  - c267)  / c254;
            const double c269 = c115 * std::pow(c33, c265);
            const double c270 = c252 * c120;
            const double c271 = (  - c270)  / c254;
            const double c272 = c118 * c32 * c266 * c118 + c116 * c268 + c121 * c32 * c269 * c121 + c119 * c271;
            const double c273 = 0.0621814 * ( c124 * c130 + c41 * ( 0.2137 * c258)  / 4. + c130 * c124 + c38 * ( ( (  - 0.0621814 * ( 7.5957 * c260 + ( 3.5876 * c258)  / 4. + 1.6382 * c261 + 0.49294 * c262) )  / c127 - ( 2 * c39 * c125 * c126)  / std::pow(c127, 2))  / c129 - std::pow(c128, 2) / std::pow(c129, 2)) ) ;
            const double c274 = c34 * ( c273 - 0.0310907 * ( c134 * c140 + c47 * ( 0.20548 * c258)  / 4. + c140 * c134 + c44 * ( ( (  - 0.0310907 * ( 0.141189e2 * c260 + ( 6.1977 * c258)  / 4. + 3.3662 * c261 + 0.62517 * c262) )  / c137 - ( 2 * c45 * c135 * c136)  / std::pow(c137, 2))  / c139 - std::pow(c138, 2) / std::pow(c139, 2)) ) ) ;
            const double c275 = c122 * c141;
            const double c276 = ( c92 * c123 + c35 * ( c90 * c91 + c15 * ( c87 * c89 + c11 * c255 + c89 * c87 + c10 * (  - c256)  / c254)  + c91 * c90 + c12 * 2 * ( std::pow(c87, 2) + c13 * c255) )  + c123 * c92 + c16 * 0.0337738 * ( c113 * c122 + c263 + c264 + c30 * c272) )  / c37 - c273 + ( c133 * c143 + c49 * 4 * ( c87 * 3 * c14 * c87 + c132 * c255)  + c143 * c133 + c43 * ( c141 * c122 + c274 + c275 + c48 * c272) )  / c50;
            const double c277 = horner(c8, -0.23803002e2, -0.324676002e3, 0.120670152e3, 0.29601374e4, 0.3468426e4, 0.107485623e5, 0.1193963232e5, -0.3485668824e5, -0.390877317e5, 0.622907604e4);
            const double c278 = c75 * ( c82 * c277 * c82 + c145 * c249) ;
            const double c279 = c182 * c146;
            const double c280 = c149 - 1;
            const double c281 = c149 * std::pow(c31, c280);
            const double c282 = c149 * std::pow(c33, c280);
            const double c283 = c118 * c53 * c281 * c118 + c150 * c268 + c121 * c53 * c282 * c121 + c151 * c271;
            const double c284 = 3 * ( c153 * 2 * c55 * c153 + c148 * c283 / 2.) ;
            const double c285 = std::pow(c69, -3);
            const double c286 = std::pow(c61, -4);
            const double c287 = c54 * ( ( c157 * c19 * c93 * std::pow(c58, c257) * c157)  / Pi / c159 - ( 2 * c160 * c158)  / std::pow(c159, 2)) ;
            const double c288 = c152 * c160;
            const double c289 = 0.0667245506031492 * c63 * -2 * ( c163 * -3 * c286 * c163 + c156 * ( c162 + c162 + c1 * 2. * ( c160 * c152 + c287 + c288 + c59 * c283) )  / 2.) ;
            const double c290 = c172 * c165;
            const double c291 = c167 * c144;
            const double c292 = std::pow(c169, 2);
            const double c293 = std::pow(c174, 2);
            const double c294 = c289 / c67 - c290 / c174 - ( ( c64 * 0.1243627634786195 * ( c170 * c171 + c166 * (  - ( c276 / c65 - c291 / c169 - ( ( c51 * 0.3109069086965489e-1 * c284 + c291)  / c169 - ( 2 * c65 * c167 * c168)  / c292) ) ) )  + c290)  / c174 - ( 2 * c67 * c172 * c173)  / c293) ;
            const double c295 = std::pow(c180, 2);
            const double c296 = c83 * c199 + c250;
            const double c297 = 2 / c86;
            const double c298 = c297 - c253 / c254;
            const double c299 = c113 * c195 + c263;
            const double c300 = c32 * c266 * c192;
            const double c301 = 1.9999999999999998 / c86;
            const double c302 = c301 - c267 / c254;
            const double c303 = c32 * c269 * c194;
            const double c304 =  - ( c301 + c270 / c254) ;
            const double c305 = c118 * c300 + c116 * c302 + c121 * c303 + c119 * c304;
            const double c306 = 3 * c14 * c185;
            const double c307 = c141 * c195 + c274;
            const double c308 = ( c92 * c196 + c35 * ( c90 * c189 + c15 * ( c87 * c187 + c11 * c298 + c89 * c185 + c10 * (  - ( c297 + c256 / c254) ) )  + c91 * c188 + c12 * 2 * ( c87 * c185 + c13 * c298) )  + c123 * c190 + c16 * 0.0337738 * ( c299 + c264 + c30 * c305) )  / c37 - c273 + ( c133 * c198 + c49 * 4 * ( c87 * c306 + c132 * c298)  + c143 * c197 + c43 * ( c307 + c275 + c48 * c305) )  / c50;
            const double c309 = c146 * c219 + c278;
            const double c310 = 2 * c55 * c201;
            const double c311 = c53 * c281 * c192;
            const double c312 = c53 * c282 * c194;
            const double c313 = c118 * c311 + c150 * c302 + c121 * c312 + c151 * c304;
            const double c314 = 3 * ( c153 * c310 + c148 * c313 / 2.) ;
            const double c315 = -2 * c285 * c214;
            const double c316 = -3 * c286 * c204;
            const double c317 = c160 * c200 + c287;
            const double c318 = 0.0667245506031492 * c63 * -2 * ( c163 * c316 + c156 * ( c203 + c162 + c1 * 2. * ( c317 + c288 + c59 * c313) )  / 2.) ;
            const double c319 = 2 * c65 * c207;
            const double c320 = 2 * c67 * c211;
            const double c321 = c318 / c67 - ( c211 * c165)  / c174 - ( ( c64 * 0.1243627634786195 * ( c170 * c210 + c166 * (  - ( c308 / c65 - ( c207 * c144)  / c169 - ( ( c51 * 0.3109069086965489e-1 * c314 + c167 * c199)  / c169 - ( c319 * c168)  / c292) ) ) )  + c172 * c206)  / c174 - ( c320 * c173)  / c293) ;
            const double c322 = c146 * c228;
            const double c323 = -2 * c285 * c223;
            const double c324 = 0.0667245506031492 * c164;
            const double c325 = c324 / c67 - ( c172 * c221)  / c174;
            const double c326 = c229 + c1 * ( c322 + c52 * 0.3109069086965489e-1 * ( c154 * c227 + c56 * ( ( c177 * c225 + c72 * (  - ( c176 * c323 + c155 * 0.3109069086965489e-1 * ( c325 + 2 * ( c175 * c222 + c68 * c325) ) ) )  + c178 * c224 + c70 * ( c175 * c221 + c64 * c325 + c165 * c222 + c71 * c324) )  / 4. / c180 - ( c226 * c179)  / c295) ) ) ;
            const double c327 = c146 * c238;
            const double c328 = -2 * c285 * c233;
            const double c329 = 0.0667245506031492 * 2 * c164;
            const double c330 = c329 / c67 - ( c172 * c231)  / c174;
            const double c331 = c246 * c241;
            const double c332 = -2 * c248;
            const double c333 = c79 * c240 + c5 * (  - c79 * c332)  - c81;
            const double c334 = c51 * ( c82 * c331 + c77 * c333) ;
            const double c335 = c277 * c241;
            const double c336 = c75 * ( c82 * c335 + c145 * c333) ;
            const double c337 = c244 + c1 * ( c334 + c144 * c242 + c336 + c182 * c243) ;
            const double c338 = (  - c252 * c184)  / c254;
            const double c339 = (  - c252 * c191)  / c254;
            const double c340 = (  - c252 * c193)  / c254;
            const double c341 = c192 * c300 + c116 * c339 + c194 * c303 + c119 * c340;
            const double c342 = ( c190 * c196 + c35 * ( c188 * c189 + c15 * ( c185 * c187 + c11 * c338 + c187 * c185 + c10 * (  - c252 * c186)  / c254)  + c189 * c188 + c12 * 2 * ( std::pow(c185, 2) + c13 * c338) )  + c196 * c190 + c16 * 0.0337738 * ( c299 + c195 * c113 + c30 * c341) )  / c37 - c273 + ( c197 * c198 + c49 * 4 * ( c185 * c306 + c132 * c338)  + c198 * c197 + c43 * ( c307 + c195 * c141 + c48 * c341) )  / c50;
            const double c343 = c192 * c311 + c150 * c339 + c194 * c312 + c151 * c340;
            const double c344 = 3 * ( c201 * c310 + c148 * c343 / 2.) ;
            const double c345 = 0.0667245506031492 * c63 * -2 * ( c204 * c316 + c156 * ( c203 + c203 + c1 * 2. * ( c317 + c200 * c160 + c59 * c343) )  / 2.) ;
            const double c346 = c211 * c206;
            const double c347 = c207 * c199;
            const double c348 = c345 / c67 - c346 / c174 - ( ( c64 * 0.1243627634786195 * ( c209 * c210 + c166 * (  - ( c342 / c65 - c347 / c169 - ( ( c51 * 0.3109069086965489e-1 * c344 + c347)  / c169 - ( c319 * c208)  / c292) ) ) )  + c346)  / c174 - ( c320 * c212)  / c293) ;
            const double c349 = 0.0667245506031492 * c205;
            const double c350 = c349 / c67 - ( c211 * c221)  / c174;
            const double c351 = c229 + c1 * ( c322 + c52 * 0.3109069086965489e-1 * ( c202 * c227 + c56 * ( ( c215 * c225 + c72 * (  - ( c214 * c323 + c155 * 0.3109069086965489e-1 * ( c350 + 2 * ( c213 * c222 + c68 * c350) ) ) )  + c216 * c224 + c70 * ( c213 * c221 + c64 * c350 + c206 * c222 + c71 * c349) )  / 4. / c180 - ( c226 * c217)  / c295) ) ) ;
            const double c352 = 0.0667245506031492 * 2 * c205;
            const double c353 = c352 / c67 - ( c211 * c231)  / c174;
            const double c354 = c244 + c1 * ( c334 + c199 * c242 + c336 + c219 * c243) ;
            const double c355 = c1 * c52 * 0.3109069086965489e-1 * c56 * ( ( c224 * c225 + c72 * (  - ( c223 * c323 + c155 * 0.3109069086965489e-1 * 2 * std::pow(c222, 2)) )  + c225 * c224 + c70 * ( c222 * c221 + c221 * c222) )  / 4. / c180 - std::pow(c226, 2) / c295) ;
            const double c356 = c1 * c228 * c243;
            const double c357 = c1 * c238 * c243;
            const double c358 = c5 * (  - c332)  - c240 - c240;
            const double c359 = c1 * ( c51 * ( c241 * c331 + c77 * c358)  + c75 * ( c241 * c335 + c145 * c358) ) ;
            if (rhoa >= eps)
                result.d2e_drara = c183 + c183 + c1 * ( c83 * c144 + c250 + c251 + c9 * c276 + c146 * c182 + c278 + c279 + c52 * 0.3109069086965489e-1 * ( c154 * c181 + c74 * c284 + c181 * c154 + c56 * ( ( c177 * c178 + c72 * (  - ( c176 * -2 * c285 * c176 + c155 * 0.3109069086965489e-1 * ( c294 + 2 * ( std::pow(c175, 2) + c68 * c294) ) ) )  + c178 * c177 + c70 * ( c175 * c165 + c64 * c294 + c165 * c175 + c71 * c289) )  / 4. / c180 - std::pow(c179, 2) / c295) ) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c220 + c183 + c1 * ( c296 + c251 + c9 * c308 + c309 + c279 + c52 * 0.3109069086965489e-1 * ( c154 * c218 + c74 * c314 + c181 * c202 + c56 * ( ( c177 * c216 + c72 * (  - ( c176 * c315 + c155 * 0.3109069086965489e-1 * ( c321 + 2 * ( c175 * c213 + c68 * c321) ) ) )  + c178 * c215 + c70 * ( c175 * c206 + c64 * c321 + c165 * c213 + c71 * c318) )  / 4. / c180 - ( c217 * c179)  / c295) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c326;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c239 + c1 * ( c327 + c52 * 0.3109069086965489e-1 * ( c154 * c237 + c56 * ( ( c177 * c235 + c72 * (  - ( c176 * c328 + c155 * 0.3109069086965489e-1 * ( c330 + 2 * ( c175 * c232 + c68 * c330) ) ) )  + c178 * c234 + c70 * ( c175 * c231 + c64 * c330 + c165 * c232 + c71 * c329) )  / 4. / c180 - ( c236 * c179)  / c295) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c326;
            if (rhoa >= eps && tau_a)
                result.d2e_drata = c337;
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = c337;
            if (rhob >= eps)
                result.d2e_drbrb = c220 + c220 + c1 * ( c296 + c199 * c83 + c9 * c342 + c309 + c219 * c146 + c52 * 0.3109069086965489e-1 * ( c202 * c218 + c74 * c344 + c218 * c202 + c56 * ( ( c215 * c216 + c72 * (  - ( c214 * c315 + c155 * 0.3109069086965489e-1 * ( c348 + 2 * ( std::pow(c213, 2) + c68 * c348) ) ) )  + c216 * c215 + c70 * ( c213 * c206 + c64 * c348 + c206 * c213 + c71 * c345) )  / 4. / c180 - std::pow(c217, 2) / c295) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c351;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c239 + c1 * ( c327 + c52 * 0.3109069086965489e-1 * ( c202 * c237 + c56 * ( ( c215 * c235 + c72 * (  - ( c214 * c328 + c155 * 0.3109069086965489e-1 * ( c353 + 2 * ( c213 * c232 + c68 * c353) ) ) )  + c216 * c234 + c70 * ( c213 * c231 + c64 * c353 + c206 * c232 + c71 * c352) )  / 4. / c180 - ( c236 * c217)  / c295) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c351;
            if (rhob >= eps && tau_a)
                result.d2e_drbta = c354;
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = c354;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c355;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * c52 * 0.3109069086965489e-1 * c56 * ( ( c224 * c235 + c72 * (  - ( c223 * c328 + c155 * 0.3109069086965489e-1 * 2 * c222 * c232) )  + c225 * c234 + c70 * ( c222 * c231 + c221 * c232) )  / 4. / c180 - ( c236 * c226)  / c295) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c355;
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = c356;
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = c356;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * c52 * 0.3109069086965489e-1 * c56 * ( ( c234 * c235 + c72 * (  - ( c233 * c328 + c155 * 0.3109069086965489e-1 * 2 * std::pow(c232, 2)) )  + c235 * c234 + c70 * ( c232 * c231 + c231 * c232) )  / 4. / c180 - std::pow(c236, 2) / c295) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * c52 * 0.3109069086965489e-1 * c56 * ( ( c234 * c225 + c72 * (  - ( c233 * c323 + c155 * 0.3109069086965489e-1 * 2 * c232 * c222) )  + c235 * c224 + c70 * ( c232 * c221 + c231 * c222) )  / 4. / c180 - ( c226 * c236)  / c295) ;
            if (std::abs(gammaab) >= eps_gamma && tau_a)
                result.d2e_dgabta = c357;
            if (std::abs(gammaab) >= eps_gamma && tau_b)
                result.d2e_dgabtb = c357;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c355;
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = c356;
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = c356;
            if (tau_a)
                result.d2e_dtata = c359;
            if (tau_a && tau_b)
                result.d2e_dtatb = c359;
            if (tau_b)
                result.d2e_dtbtb = c359;


            return result;
        }
    }
}

