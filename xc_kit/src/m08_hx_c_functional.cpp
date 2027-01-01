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
            const double c2 = 2.87123400018819181593 * std::pow(c1, 1.66666666666666666666);
            const double c3 = taua + taub;
            const double c4 = c2 - c3;
            const double c5 = c2 + c3;
            const double c6 = std::pow(c5, -1);
            const double c7 = c4 * c6;
            const double c8 = horner(c7, 1, -0.40661387, -3.323253, 1.554098, 44.248033, -84.35193, -119.55581, 391.47081, 183.63851, -632.68223, -112.97403, 336.29312);
            const double c9 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c10 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c11 = c9 * c10;
            const double c12 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c13 = std::pow(c12, 2);
            const double c14 = c13 + 1.;
            const double c15 = c11 * c14;
            const double c16 = Pi * c1;
            const double c17 = 48. / c16;
            const double c18 = std::pow(c17, 0.33333333333333333333);
            const double c19 = 0.0278125 * c18 + 1.;
            const double c20 = 0.25 * c18;
            const double c21 = std::sqrt(c20);
            const double c22 = c18 * c21;
            const double c23 = std::pow(c20, 2);
            const double c24 = 0.0337738 * ( 10.357 * c21 + 0.905775 * c18 + 0.220065 * c22 + 0.49671 * c23) ;
            const double c25 = 1. / c24;
            const double c26 = std::log1p(c25);
            const double c27 = c19 * c26;
            const double c28 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c29 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c30 = 0.5 * ( std::pow(c28, 1.33333333333333333333) + std::pow(c29, 1.33333333333333333333) - 2.) ;
            const double c31 = 0.0337738 * c27 * c30;
            const double c32 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c33 = 1.70992093416136527557 * c32;
            const double c34 = 0.053425 * c18 + 1.;
            const double c35 = 0.0621814 * ( 7.5957 * c21 + 0.8969 * c18 + 0.40955 * c22 + 0.49294 * c23) ;
            const double c36 = 1. / c35;
            const double c37 = std::log1p(c36);
            const double c38 = 0.0621814 * c34 * c37;
            const double c39 = std::pow(c12, 4);
            const double c40 = 0.05137 * c18 + 1.;
            const double c41 = 0.0310907 * ( 14.1189 * c21 + 1.549425 * c18 + 0.84155 * c22 + 0.62517 * c23) ;
            const double c42 = 1. / c41;
            const double c43 = std::log1p(c42);
            const double c44 = c38 - 0.0310907 * c40 * c43;
            const double c45 = c44 * c30;
            const double c46 = ( c15 * c31)  / c33 - c38 + ( c39 * c45)  / c32;
            const double c47 = horner(c7, 1.3812334, -2.4683806, -11.901501, -54.112667, 10.055846, 148.00687, 115.6142, 255.91815, 213.20772, -484.12067, -434.30813, 56.627964);
            const double c48 = 0.5 * std::pow(c28, 0.66666666666666666666) + 0.5 * std::pow(c29, 0.66666666666666666666);
            const double c49 = std::pow(c48, 3);
            const double c50 = gammaaa + 2. * gammaab + gammabb;
            const double c51 = std::pow(Pi, 2);
            const double c52 = 3. * c51 * c1;
            const double c53 = std::sqrt(std::pow(c52, 0.33333333333333333333) / Pi);
            const double c54 = 2. * c53;
            const double c55 = c48 * c54;
            const double c56 = c55 * c1;
            const double c57 = std::pow(c56, -2);
            const double c58 = c50 * c57;
            const double c59 = 0.016681137650787305 * c58;
            const double c60 = 0.031090690869654895034 * c49;
            const double c61 =  - c46 / c60;
            const double c62 = 0.031090690869654895034 * std::expm1(c61);
            const double c63 = c59 / c62;
            const double c64 = c63 + 1.;
            const double c65 = c58 * c64;
            const double c66 = 0.031090690869654895034 * ( c63 + std::pow(c63, 2) + 1.) ;
            const double c67 = std::pow(c66, -1);
            const double c68 = 0.016681137650787305 * c65 * c67;
            const double c69 = std::log1p(c68);
            const double c70 = 0.031090690869654895034 * c49 * c69;
            const double c71 = c8 * c46 + c47 * c70;
            result.e = c1 * c71;


            if (n < 1)
                return result;

            // First derivatives

            const double c72 = horner(c7, -0.40661387, -6.646506, 4.662294, 176.992132, -421.75965, -717.33486, 2740.29567, 1469.10808, -5694.14007, -1129.7403, 3699.22432);
            const double c73 = 2.87123400018819181593 * 1.66666666666666666666 * std::pow(c1, 0.66666666666666666666);
            const double c74 = std::pow(c5, -2);
            const double c75 =  - c74 * c73;
            const double c76 = c6 * c73 + c4 * c75;
            const double c77 = c72 * c76;
            const double c78 = c46 * c77;
            const double c79 = 2. * rhob;
            const double c80 = std::pow(c1, 2);
            const double c81 = c79 / c80;
            const double c82 = -2. * rhob;
            const double c83 = c82 / c80;
            const double c84 = c10 * c81 + c9 * c83;
            const double c85 = 2. * c12 * c81;
            const double c86 = c14 * c84 + c11 * c85;
            const double c87 = std::pow(c17, -0.66666666666666666666);
            const double c88 = -48. * Pi;
            const double c89 = std::pow(c16, 2);
            const double c90 = c88 / c89;
            const double c91 = 0.33333333333333333333 * c87 * c90;
            const double c92 = 0.0278125 * c91;
            const double c93 = 0.25 * c91;
            const double c94 = 2. * c21;
            const double c95 = c93 / c94;
            const double c96 = c21 * c91 + c18 * c95;
            const double c97 = 2. * c20 * c93;
            const double c98 = 0.0337738 * ( 10.357 * c95 + 0.905775 * c91 + 0.220065 * c96 + 0.49671 * c97) ;
            const double c99 =  - c98;
            const double c100 = std::pow(c24, 2);
            const double c101 = c99 / c100;
            const double c102 = c25 + 1.;
            const double c103 = c101 / c102;
            const double c104 = c26 * c92 + c19 * c103;
            const double c105 = c30 * c104;
            const double c106 = std::pow(c28, 0.33333333333333333333);
            const double c107 = 1.9999999999999998 * rhob;
            const double c108 = c107 / c80;
            const double c109 = std::pow(c29, 0.33333333333333333333);
            const double c110 = -1.9999999999999998 * rhob;
            const double c111 = c110 / c80;
            const double c112 = 0.5 * ( 1.33333333333333333333 * c106 * c108 + 1.33333333333333333333 * c109 * c111) ;
            const double c113 = 0.0337738 * ( c105 + c27 * c112) ;
            const double c114 = 0.053425 * c91;
            const double c115 = 0.0621814 * ( 7.5957 * c95 + 0.8969 * c91 + 0.40955 * c96 + 0.49294 * c97) ;
            const double c116 =  - c115;
            const double c117 = std::pow(c35, 2);
            const double c118 = c116 / c117;
            const double c119 = c36 + 1.;
            const double c120 = c118 / c119;
            const double c121 = 0.0621814 * ( c37 * c114 + c34 * c120) ;
            const double c122 = std::pow(c12, 3);
            const double c123 = 4. * c122 * c81;
            const double c124 = 0.05137 * c91;
            const double c125 = 0.0310907 * ( 14.1189 * c95 + 1.549425 * c91 + 0.84155 * c96 + 0.62517 * c97) ;
            const double c126 =  - c125;
            const double c127 = std::pow(c41, 2);
            const double c128 = c126 / c127;
            const double c129 = c42 + 1.;
            const double c130 = c128 / c129;
            const double c131 = c121 - 0.0310907 * ( c43 * c124 + c40 * c130) ;
            const double c132 = c30 * c131;
            const double c133 = c132 + c44 * c112;
            const double c134 = ( c31 * c86 + c15 * c113)  / c33 - c121 + ( c45 * c123 + c39 * c133)  / c32;
            const double c135 = horner(c7, -2.4683806, -23.803002, -162.338001, 40.223384, 740.03435, 693.6852, 1791.42705, 1705.66176, -4357.08603, -4343.0813, 622.907604);
            const double c136 = c135 * c76;
            const double c137 = c70 * c136;
            const double c138 = std::pow(c48, 2);
            const double c139 = std::pow(c28, -0.33333333333333333333);
            const double c140 = std::pow(c29, -0.33333333333333333333);
            const double c141 = 0.5 * 0.66666666666666666666 * c139 * c108 + 0.5 * 0.66666666666666666666 * c140 * c111;
            const double c142 = 3. * c138 * c141;
            const double c143 = std::pow(c56, -3);
            const double c144 = 3. * c51;
            const double c145 = ( 0.33333333333333333333 * std::pow(c52, -0.66666666666666666666) * c144)  / Pi;
            const double c146 = 2. * c53;
            const double c147 = c145 / c146;
            const double c148 = 2. * c147;
            const double c149 = c48 * c148;
            const double c150 = c54 * c141 + c149;
            const double c151 = c1 * c150 + c55;
            const double c152 = -2. * c143 * c151;
            const double c153 = c50 * c152;
            const double c154 = 0.016681137650787305 * c153;
            const double c155 = std::exp(c61);
            const double c156 = 0.031090690869654895034 * c142;
            const double c157 = c156 * c46;
            const double c158 = std::pow(c60, 2);
            const double c159 =  - ( c134 / c60 - c157 / c158) ;
            const double c160 = c155 * c159;
            const double c161 = 0.031090690869654895034 * c160;
            const double c162 = c161 * c59;
            const double c163 = std::pow(c62, 2);
            const double c164 = c154 / c62 - c162 / c163;
            const double c165 = c64 * c153 + c58 * c164;
            const double c166 = std::pow(c66, -2);
            const double c167 = 0.031090690869654895034 * ( c164 + 2. * c63 * c164) ;
            const double c168 =  - c166 * c167;
            const double c169 = 0.016681137650787305 * ( c67 * c165 + c65 * c168) ;
            const double c170 = c68 + 1.;
            const double c171 = c169 / c170;
            const double c172 = 0.031090690869654895034 * ( c69 * c142 + c49 * c171) ;
            const double c173 = c78 + c8 * c134 + c137 + c47 * c172;
            const double c174 = -2. * rhoa;
            const double c175 = c174 / c80;
            const double c176 = 2. * rhoa;
            const double c177 = c176 / c80;
            const double c178 = c10 * c175 + c9 * c177;
            const double c179 = 2. * c12 * c175;
            const double c180 = c14 * c178 + c11 * c179;
            const double c181 = -1.9999999999999998 * rhoa;
            const double c182 = c181 / c80;
            const double c183 = 1.9999999999999998 * rhoa;
            const double c184 = c183 / c80;
            const double c185 = 0.5 * ( 1.33333333333333333333 * c106 * c182 + 1.33333333333333333333 * c109 * c184) ;
            const double c186 = 0.0337738 * ( c105 + c27 * c185) ;
            const double c187 = 4. * c122 * c175;
            const double c188 = c132 + c44 * c185;
            const double c189 = ( c31 * c180 + c15 * c186)  / c33 - c121 + ( c45 * c187 + c39 * c188)  / c32;
            const double c190 = 0.5 * 0.66666666666666666666 * c139 * c182 + 0.5 * 0.66666666666666666666 * c140 * c184;
            const double c191 = 3. * c138 * c190;
            const double c192 = c54 * c190 + c149;
            const double c193 = c1 * c192 + c55;
            const double c194 = -2. * c143 * c193;
            const double c195 = c50 * c194;
            const double c196 = 0.016681137650787305 * c195;
            const double c197 = 0.031090690869654895034 * c191;
            const double c198 = c197 * c46;
            const double c199 =  - ( c189 / c60 - c198 / c158) ;
            const double c200 = c155 * c199;
            const double c201 = 0.031090690869654895034 * c200;
            const double c202 = c201 * c59;
            const double c203 = c196 / c62 - c202 / c163;
            const double c204 = c64 * c195 + c58 * c203;
            const double c205 = 0.031090690869654895034 * ( c203 + 2. * c63 * c203) ;
            const double c206 =  - c166 * c205;
            const double c207 = 0.016681137650787305 * ( c67 * c204 + c65 * c206) ;
            const double c208 = c207 / c170;
            const double c209 = 0.031090690869654895034 * ( c69 * c191 + c49 * c208) ;
            const double c210 = c78 + c8 * c189 + c137 + c47 * c209;
            const double c211 = 0.016681137650787305 * c57;
            const double c212 = c211 / c62;
            const double c213 = c64 * c57 + c58 * c212;
            const double c214 = 0.031090690869654895034 * ( c212 + 2. * c63 * c212) ;
            const double c215 =  - c166 * c214;
            const double c216 = 0.016681137650787305 * ( c67 * c213 + c65 * c215) ;
            const double c217 = c216 / c170;
            const double c218 = 0.031090690869654895034 * c49 * c217;
            const double c219 = c47 * c218;
            const double c220 = c1 * c219;
            const double c221 = 2. * c57;
            const double c222 = 0.016681137650787305 * c221;
            const double c223 = c222 / c62;
            const double c224 = c64 * c221 + c58 * c223;
            const double c225 = 0.031090690869654895034 * ( c223 + 2. * c63 * c223) ;
            const double c226 =  - c166 * c225;
            const double c227 = 0.016681137650787305 * ( c67 * c224 + c65 * c226) ;
            const double c228 = c227 / c170;
            const double c229 = 0.031090690869654895034 * c49 * c228;
            const double c230 = c47 * c229;
            const double c231 =  - c74;
            const double c232 = c4 * c231 - c6;
            const double c233 = c72 * c232;
            const double c234 = c135 * c232;
            const double c235 = c46 * c233 + c70 * c234;
            const double c236 = c1 * c235;
            if (rhoa >= eps)
                result.de_dra = c71 + c1 * c173;
            if (rhob >= eps)
                result.de_drb = c71 + c1 * c210;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c220;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c230;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c220;
            if (tau_a)
                result.de_dta = c236;
            if (tau_b)
                result.de_dtb = c236;


            if (n < 2)
                return result;

            // Second derivatives

            const double c237 = horner(c7, -6.646506, 9.324588, 530.976396, -1687.0386, -3586.6743, 0.1644177402e5, 0.1028375656e5, -0.4555312056e5, -0.101676627e5, 0.369922432e5);
            const double c238 = 2.87123400018819181593 * 1.66666666666666666666 * 0.66666666666666666666 * std::pow(c1, -0.33333333333333333333);
            const double c239 = std::pow(c5, -3);
            const double c240 = c73 * c75 + c6 * c238 + c75 * c73 + c4 * (  - ( c73 * -2. * c239 * c73 + c74 * c238) ) ;
            const double c241 = c46 * ( c76 * c237 * c76 + c72 * c240) ;
            const double c242 = c134 * c77;
            const double c243 = 2. * c1;
            const double c244 = c243 * c79;
            const double c245 = std::pow(c80, 2);
            const double c246 = (  - c244)  / c245;
            const double c247 = c243 * c82;
            const double c248 = 0.33333333333333333333 * ( c90 * -0.66666666666666666666 * std::pow(c17, -1.66666666666666666666) * c90 + c87 * (  - 2. * c16 * Pi * c88)  / std::pow(c89, 2)) ;
            const double c249 = 0.25 * c248;
            const double c250 = c249 / c94 - ( 2. * c95 * c93)  / std::pow(c94, 2);
            const double c251 = c91 * c95 + c21 * c248 + c95 * c91 + c18 * c250;
            const double c252 = 2. * ( std::pow(c93, 2) + c20 * c249) ;
            const double c253 = c30 * ( c92 * c103 + c26 * 0.0278125 * c248 + c103 * c92 + c19 * ( ( (  - 0.0337738 * ( 10.357 * c250 + 0.905775 * c248 + 0.220065 * c251 + 0.49671 * c252) )  / c100 - ( 2. * c24 * c98 * c99)  / std::pow(c100, 2))  / c102 - std::pow(c101, 2) / std::pow(c102, 2)) ) ;
            const double c254 = c112 * c104;
            const double c255 = std::pow(c28, -0.66666666666666666666);
            const double c256 = c243 * c107;
            const double c257 = (  - c256)  / c245;
            const double c258 = std::pow(c29, -0.66666666666666666666);
            const double c259 = c243 * c110;
            const double c260 = (  - c259)  / c245;
            const double c261 = 0.5 * ( 1.33333333333333333333 * ( c108 * 0.33333333333333333333 * c255 * c108 + c106 * c257)  + 1.33333333333333333333 * ( c111 * 0.33333333333333333333 * c258 * c111 + c109 * c260) ) ;
            const double c262 = 0.0621814 * ( c114 * c120 + c37 * 0.053425 * c248 + c120 * c114 + c34 * ( ( (  - 0.0621814 * ( 7.5957 * c250 + 0.8969 * c248 + 0.40955 * c251 + 0.49294 * c252) )  / c117 - ( 2. * c35 * c115 * c116)  / std::pow(c117, 2))  / c119 - std::pow(c118, 2) / std::pow(c119, 2)) ) ;
            const double c263 = c30 * ( c262 - 0.0310907 * ( c124 * c130 + c43 * 0.05137 * c248 + c130 * c124 + c40 * ( ( (  - 0.0310907 * ( 14.1189 * c250 + 1.549425 * c248 + 0.84155 * c251 + 0.62517 * c252) )  / c127 - ( 2. * c41 * c125 * c126)  / std::pow(c127, 2))  / c129 - std::pow(c128, 2) / std::pow(c129, 2)) ) ) ;
            const double c264 = c112 * c131;
            const double c265 = ( c86 * c113 + c31 * ( c84 * c85 + c14 * ( c81 * c83 + c10 * c246 + c83 * c81 + c9 * (  - c247)  / c245)  + c85 * c84 + c11 * 2. * ( std::pow(c81, 2) + c12 * c246) )  + c113 * c86 + c15 * 0.0337738 * ( c104 * c112 + c253 + c254 + c27 * c261) )  / c33 - c262 + ( c123 * c133 + c45 * 4. * ( c81 * 3. * c13 * c81 + c122 * c246)  + c133 * c123 + c39 * ( c131 * c112 + c263 + c264 + c44 * c261) )  / c32;
            const double c266 = horner(c7, -23.803002, -324.676002, 120.670152, 2960.1374, 3468.426, 0.107485623e5, 0.1193963232e5, -0.3485668824e5, -0.390877317e5, 6229.07604);
            const double c267 = c70 * ( c76 * c266 * c76 + c135 * c240) ;
            const double c268 = c172 * c136;
            const double c269 = std::pow(c28, -1.33333333333333333333);
            const double c270 = std::pow(c29, -1.33333333333333333333);
            const double c271 = 0.5 * 0.66666666666666666666 * ( c108 * -0.33333333333333333333 * c269 * c108 + c139 * c257)  + 0.5 * 0.66666666666666666666 * ( c111 * -0.33333333333333333333 * c270 * c111 + c140 * c260) ;
            const double c272 = 3. * ( c141 * 2. * c48 * c141 + c138 * c271) ;
            const double c273 = std::pow(c56, -4);
            const double c274 = c141 * c148;
            const double c275 = c48 * 2. * ( ( 0.33333333333333333333 * c144 * -0.66666666666666666666 * std::pow(c52, -1.66666666666666666666) * c144)  / Pi / c146 - ( 2. * c147 * c145)  / std::pow(c146, 2)) ;
            const double c276 = c50 * -2. * ( c151 * -3. * c273 * c151 + c143 * ( c150 + c1 * ( c274 + c54 * c271 + c148 * c141 + c275)  + c150) ) ;
            const double c277 = c161 * c154;
            const double c278 = c156 * c134;
            const double c279 = std::pow(c158, 2);
            const double c280 = std::pow(c163, 2);
            const double c281 = ( 0.016681137650787305 * c276)  / c62 - c277 / c163 - ( ( c59 * 0.031090690869654895034 * ( c159 * c160 + c155 * (  - ( c265 / c60 - c278 / c158 - ( ( c46 * 0.031090690869654895034 * c272 + c278)  / c158 - ( 2. * c60 * c156 * c157)  / c279) ) ) )  + c277)  / c163 - ( 2. * c62 * c161 * c162)  / c280) ;
            const double c282 = std::pow(c66, -3);
            const double c283 = std::pow(c170, 2);
            const double c284 = c77 * c189 + c241;
            const double c285 = 2. / c80;
            const double c286 = c285 - c244 / c245;
            const double c287 = c104 * c185 + c253;
            const double c288 = 0.33333333333333333333 * c255 * c182;
            const double c289 = 1.9999999999999998 / c80;
            const double c290 = c289 - c256 / c245;
            const double c291 = 0.33333333333333333333 * c258 * c184;
            const double c292 =  - ( c289 + c259 / c245) ;
            const double c293 = 0.5 * ( 1.33333333333333333333 * ( c108 * c288 + c106 * c290)  + 1.33333333333333333333 * ( c111 * c291 + c109 * c292) ) ;
            const double c294 = 3. * c13 * c175;
            const double c295 = c131 * c185 + c263;
            const double c296 = ( c86 * c186 + c31 * ( c84 * c179 + c14 * ( c81 * c177 + c10 * c286 + c83 * c175 + c9 * (  - ( c285 + c247 / c245) ) )  + c85 * c178 + c11 * 2. * ( c81 * c175 + c12 * c286) )  + c113 * c180 + c15 * 0.0337738 * ( c287 + c254 + c27 * c293) )  / c33 - c262 + ( c123 * c188 + c45 * 4. * ( c81 * c294 + c122 * c286)  + c133 * c187 + c39 * ( c295 + c264 + c44 * c293) )  / c32;
            const double c297 = c136 * c209 + c267;
            const double c298 = 2. * c48 * c190;
            const double c299 = -0.33333333333333333333 * c269 * c182;
            const double c300 = -0.33333333333333333333 * c270 * c184;
            const double c301 = 0.5 * 0.66666666666666666666 * ( c108 * c299 + c139 * c290)  + 0.5 * 0.66666666666666666666 * ( c111 * c300 + c140 * c292) ;
            const double c302 = 3. * ( c141 * c298 + c138 * c301) ;
            const double c303 = -3. * c273 * c193;
            const double c304 = c148 * c190 + c275;
            const double c305 = c50 * -2. * ( c151 * c303 + c143 * ( c150 + c1 * ( c274 + c54 * c301 + c304)  + c192) ) ;
            const double c306 = 2. * c60 * c197;
            const double c307 = 2. * c62 * c201;
            const double c308 = ( 0.016681137650787305 * c305)  / c62 - ( c201 * c154)  / c163 - ( ( c59 * 0.031090690869654895034 * ( c159 * c200 + c155 * (  - ( c296 / c60 - ( c197 * c134)  / c158 - ( ( c46 * 0.031090690869654895034 * c302 + c156 * c189)  / c158 - ( c306 * c157)  / c279) ) ) )  + c161 * c196)  / c163 - ( c307 * c162)  / c280) ;
            const double c309 = -2. * c282 * c205;
            const double c310 = c136 * c218;
            const double c311 = ( 0.016681137650787305 * c152)  / c62 - ( c161 * c211)  / c163;
            const double c312 = -2. * c282 * c214;
            const double c313 = c219 + c1 * ( c310 + c47 * 0.031090690869654895034 * ( c142 * c217 + c49 * ( ( 0.016681137650787305 * ( c165 * c215 + c67 * ( c153 * c212 + c64 * c152 + c164 * c57 + c58 * c311)  + c168 * c213 + c65 * (  - ( c167 * c312 + c166 * 0.031090690869654895034 * ( c311 + 2. * ( c164 * c212 + c63 * c311) ) ) ) ) )  / c170 - ( c216 * c169)  / c283) ) ) ;
            const double c314 = c136 * c229;
            const double c315 = 2. * c152;
            const double c316 = ( 0.016681137650787305 * c315)  / c62 - ( c161 * c222)  / c163;
            const double c317 = -2. * c282 * c225;
            const double c318 = c237 * c232;
            const double c319 = -2. * c239;
            const double c320 = c73 * c231 + c4 * (  - c73 * c319)  - c75;
            const double c321 = c46 * ( c76 * c318 + c72 * c320) ;
            const double c322 = c266 * c232;
            const double c323 = c70 * ( c76 * c322 + c135 * c320) ;
            const double c324 = c235 + c1 * ( c321 + c134 * c233 + c323 + c172 * c234) ;
            const double c325 = (  - c243 * c174)  / c245;
            const double c326 = (  - c243 * c181)  / c245;
            const double c327 = (  - c243 * c183)  / c245;
            const double c328 = 0.5 * ( 1.33333333333333333333 * ( c182 * c288 + c106 * c326)  + 1.33333333333333333333 * ( c184 * c291 + c109 * c327) ) ;
            const double c329 = ( c180 * c186 + c31 * ( c178 * c179 + c14 * ( c175 * c177 + c10 * c325 + c177 * c175 + c9 * (  - c243 * c176)  / c245)  + c179 * c178 + c11 * 2. * ( std::pow(c175, 2) + c12 * c325) )  + c186 * c180 + c15 * 0.0337738 * ( c287 + c185 * c104 + c27 * c328) )  / c33 - c262 + ( c187 * c188 + c45 * 4. * ( c175 * c294 + c122 * c325)  + c188 * c187 + c39 * ( c295 + c185 * c131 + c44 * c328) )  / c32;
            const double c330 = 0.5 * 0.66666666666666666666 * ( c182 * c299 + c139 * c326)  + 0.5 * 0.66666666666666666666 * ( c184 * c300 + c140 * c327) ;
            const double c331 = 3. * ( c190 * c298 + c138 * c330) ;
            const double c332 = c50 * -2. * ( c193 * c303 + c143 * ( c192 + c1 * ( c190 * c148 + c54 * c330 + c304)  + c192) ) ;
            const double c333 = c201 * c196;
            const double c334 = c197 * c189;
            const double c335 = ( 0.016681137650787305 * c332)  / c62 - c333 / c163 - ( ( c59 * 0.031090690869654895034 * ( c199 * c200 + c155 * (  - ( c329 / c60 - c334 / c158 - ( ( c46 * 0.031090690869654895034 * c331 + c334)  / c158 - ( c306 * c198)  / c279) ) ) )  + c333)  / c163 - ( c307 * c202)  / c280) ;
            const double c336 = ( 0.016681137650787305 * c194)  / c62 - ( c201 * c211)  / c163;
            const double c337 = c219 + c1 * ( c310 + c47 * 0.031090690869654895034 * ( c191 * c217 + c49 * ( ( 0.016681137650787305 * ( c204 * c215 + c67 * ( c195 * c212 + c64 * c194 + c203 * c57 + c58 * c336)  + c206 * c213 + c65 * (  - ( c205 * c312 + c166 * 0.031090690869654895034 * ( c336 + 2. * ( c203 * c212 + c63 * c336) ) ) ) ) )  / c170 - ( c216 * c207)  / c283) ) ) ;
            const double c338 = 2. * c194;
            const double c339 = ( 0.016681137650787305 * c338)  / c62 - ( c201 * c222)  / c163;
            const double c340 = c235 + c1 * ( c321 + c189 * c233 + c323 + c209 * c234) ;
            const double c341 = c1 * c47 * 0.031090690869654895034 * c49 * ( ( 0.016681137650787305 * ( c213 * c215 + c67 * ( c57 * c212 + c212 * c57)  + c215 * c213 + c65 * (  - ( c214 * c312 + c166 * 0.031090690869654895034 * 2. * std::pow(c212, 2)) ) ) )  / c170 - std::pow(c216, 2) / c283) ;
            const double c342 = c1 * c218 * c234;
            const double c343 = c1 * c229 * c234;
            const double c344 = c4 * (  - c319)  - c231 - c231;
            const double c345 = c1 * ( c46 * ( c232 * c318 + c72 * c344)  + c70 * ( c232 * c322 + c135 * c344) ) ;
            if (rhoa >= eps)
                result.d2e_drara = c173 + c173 + c1 * ( c77 * c134 + c241 + c242 + c8 * c265 + c136 * c172 + c267 + c268 + c47 * 0.031090690869654895034 * ( c142 * c171 + c69 * c272 + c171 * c142 + c49 * ( ( 0.016681137650787305 * ( c165 * c168 + c67 * ( c153 * c164 + c64 * c276 + c164 * c153 + c58 * c281)  + c168 * c165 + c65 * (  - ( c167 * -2. * c282 * c167 + c166 * 0.031090690869654895034 * ( c281 + 2. * ( std::pow(c164, 2) + c63 * c281) ) ) ) ) )  / c170 - std::pow(c169, 2) / c283) ) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c210 + c173 + c1 * ( c284 + c242 + c8 * c296 + c297 + c268 + c47 * 0.031090690869654895034 * ( c142 * c208 + c69 * c302 + c171 * c191 + c49 * ( ( 0.016681137650787305 * ( c165 * c206 + c67 * ( c153 * c203 + c64 * c305 + c164 * c195 + c58 * c308)  + c168 * c204 + c65 * (  - ( c167 * c309 + c166 * 0.031090690869654895034 * ( c308 + 2. * ( c164 * c203 + c63 * c308) ) ) ) ) )  / c170 - ( c207 * c169)  / c283) ) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c313;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c230 + c1 * ( c314 + c47 * 0.031090690869654895034 * ( c142 * c228 + c49 * ( ( 0.016681137650787305 * ( c165 * c226 + c67 * ( c153 * c223 + c64 * c315 + c164 * c221 + c58 * c316)  + c168 * c224 + c65 * (  - ( c167 * c317 + c166 * 0.031090690869654895034 * ( c316 + 2. * ( c164 * c223 + c63 * c316) ) ) ) ) )  / c170 - ( c227 * c169)  / c283) ) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c313;
            if (rhoa >= eps && tau_a)
                result.d2e_drata = c324;
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = c324;
            if (rhob >= eps)
                result.d2e_drbrb = c210 + c210 + c1 * ( c284 + c189 * c77 + c8 * c329 + c297 + c209 * c136 + c47 * 0.031090690869654895034 * ( c191 * c208 + c69 * c331 + c208 * c191 + c49 * ( ( 0.016681137650787305 * ( c204 * c206 + c67 * ( c195 * c203 + c64 * c332 + c203 * c195 + c58 * c335)  + c206 * c204 + c65 * (  - ( c205 * c309 + c166 * 0.031090690869654895034 * ( c335 + 2. * ( std::pow(c203, 2) + c63 * c335) ) ) ) ) )  / c170 - std::pow(c207, 2) / c283) ) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c337;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c230 + c1 * ( c314 + c47 * 0.031090690869654895034 * ( c191 * c228 + c49 * ( ( 0.016681137650787305 * ( c204 * c226 + c67 * ( c195 * c223 + c64 * c338 + c203 * c221 + c58 * c339)  + c206 * c224 + c65 * (  - ( c205 * c317 + c166 * 0.031090690869654895034 * ( c339 + 2. * ( c203 * c223 + c63 * c339) ) ) ) ) )  / c170 - ( c227 * c207)  / c283) ) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c337;
            if (rhob >= eps && tau_a)
                result.d2e_drbta = c340;
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = c340;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c341;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * c47 * 0.031090690869654895034 * c49 * ( ( 0.016681137650787305 * ( c213 * c226 + c67 * ( c57 * c223 + c212 * c221)  + c215 * c224 + c65 * (  - ( c214 * c317 + c166 * 0.031090690869654895034 * 2. * c212 * c223) ) ) )  / c170 - ( c227 * c216)  / c283) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c341;
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = c342;
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = c342;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * c47 * 0.031090690869654895034 * c49 * ( ( 0.016681137650787305 * ( c224 * c226 + c67 * ( c221 * c223 + c223 * c221)  + c226 * c224 + c65 * (  - ( c225 * c317 + c166 * 0.031090690869654895034 * 2. * std::pow(c223, 2)) ) ) )  / c170 - std::pow(c227, 2) / c283) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * c47 * 0.031090690869654895034 * c49 * ( ( 0.016681137650787305 * ( c224 * c215 + c67 * ( c221 * c212 + c223 * c57)  + c226 * c213 + c65 * (  - ( c225 * c312 + c166 * 0.031090690869654895034 * 2. * c223 * c212) ) ) )  / c170 - ( c216 * c227)  / c283) ;
            if (std::abs(gammaab) >= eps_gamma && tau_a)
                result.d2e_dgabta = c343;
            if (std::abs(gammaab) >= eps_gamma && tau_b)
                result.d2e_dgabtb = c343;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c341;
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = c342;
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = c342;
            if (tau_a)
                result.d2e_dtata = c345;
            if (tau_a && tau_b)
                result.d2e_dtatb = c345;
            if (tau_b)
                result.d2e_dtbtb = c345;


            return result;
        }
    }
}

