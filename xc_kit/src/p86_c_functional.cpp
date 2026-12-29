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
        XCFunctionalData p86_c_functional(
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

            const double c1 = rhoa + rhob;
            const double c2 = 4. * Pi * c1;
            const double c3 = 3. / c2;
            const double c4 = std::pow(c3, 0.33333333333333333333);
            const double c5 = std::sqrt(c4);
            const double c6 = 1.0529 * c5 + 0.3334 * c4 + 1.;
            const double c7 = std::log(c4);
            const double c8 = c4 * c7;
            const double c9 = (c4 >= 1 ? -0.1423 / c6 : 0.0311 * c7 + 0.0020 * c8 - 0.048 - 0.0116 * c4);
            const double c10 = 1.3981 * c5 + 0.2611 * c4 + 1.;
            const double c11 = (c4 >= 1 ? -0.0843 / c10 : 0.01555 * c7 + 0.0007 * c8 - 0.0269 - 0.0048 * c4) - c9;
            const double c12 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c13 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c14 = 0.5 * ( std::pow(c12, 1.33333333333333333333) + std::pow(c13, 1.33333333333333333333) - 2.) ;
            const double c15 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c16 = c9 + ( c11 * c14)  / c15;
            const double c17 = gammaaa + 2. * gammaab + gammabb;
            const double c18 = std::pow(c1, -1.33333333333333333333);
            const double c19 = c17 * c18;
            const double c20 = std::pow(c3, 0.66666666666666666666);
            const double c21 = 0.023266 * c4 + 7.389e-6 * c20 + 0.002568;
            const double c22 = 8.723 * c4 + 0.472 * c20 + 0.22167 / c2 + 1.;
            const double c23 = std::pow(c22, -1);
            const double c24 = c21 * c23 + 0.001667;
            const double c25 = c19 * c24;
            const double c26 = std::sqrt(c17);
            const double c27 = std::pow(c1, -1.16666666666666666666);
            const double c28 = 0.00081290825 * c26 * c27;
            const double c29 = std::exp( - (c17 >= eps_gamma ? c28 / c24 : 0.));
            const double c30 = c25 * c29;
            const double c31 = std::sqrt(0.5 * std::pow(c12, 1.66666666666666666666) + 0.5 * std::pow(c13, 1.66666666666666666666));
            result.e = c1 * c16 + c30 / c31;


            if (n < 1)
                return result;

            // First derivatives

            const double c32 = std::pow(c3, -0.66666666666666666666);
            const double c33 = 4. * Pi;
            const double c34 = -3. * c33;
            const double c35 = std::pow(c2, 2);
            const double c36 = c34 / c35;
            const double c37 = 0.33333333333333333333 * c32 * c36;
            const double c38 = 2. * c5;
            const double c39 = c37 / c38;
            const double c40 = 1.0529 * c39 + 0.3334 * c37;
            const double c41 = 0.1423 * c40;
            const double c42 = std::pow(c6, 2);
            const double c43 = c37 / c4;
            const double c44 = c7 * c37 + c4 * c43;
            const double c45 = (c4 >= 1 ? c41 / c42 : 0.0311 * c43 + 0.002 * c44 - 0.0116 * c37);
            const double c46 = 1.3981 * c39 + 0.2611 * c37;
            const double c47 = 0.0843 * c46;
            const double c48 = std::pow(c10, 2);
            const double c49 = (c4 >= 1 ? c47 / c48 : 0.01555 * c43 + 0.0007 * c44 - 0.0048 * c37) - c45;
            const double c50 = c14 * c49;
            const double c51 = std::pow(c12, 0.33333333333333333333);
            const double c52 = 1.9999999999999998 * rhob;
            const double c53 = std::pow(c1, 2);
            const double c54 = c52 / c53;
            const double c55 = std::pow(c13, 0.33333333333333333333);
            const double c56 = -1.9999999999999998 * rhob;
            const double c57 = c56 / c53;
            const double c58 = 0.5 * ( 1.33333333333333333333 * c51 * c54 + 1.33333333333333333333 * c55 * c57) ;
            const double c59 = c45 + ( c50 + c11 * c58)  / c15;
            const double c60 = -1.33333333333333333333 * std::pow(c1, -2.33333333333333333333);
            const double c61 = c17 * c60;
            const double c62 = std::pow(c3, -0.33333333333333333333);
            const double c63 = 0.66666666666666666666 * c62 * c36;
            const double c64 = 0.023266 * c37 + 0.7389e-5 * c63;
            const double c65 = std::pow(c22, -2);
            const double c66 = -0.22167 * c33;
            const double c67 = 8.723 * c37 + 0.472 * c63 + c66 / c35;
            const double c68 =  - c65 * c67;
            const double c69 = c23 * c64 + c21 * c68;
            const double c70 = c24 * c61 + c19 * c69;
            const double c71 = -1.16666666666666666666 * std::pow(c1, -2.16666666666666666666);
            const double c72 = 0.00081290825 * c26 * c71;
            const double c73 = c69 * c28;
            const double c74 = std::pow(c24, 2);
            const double c75 =  - (c17 >= eps_gamma ? c72 / c24 - c73 / c74 : 0.);
            const double c76 = c29 * c75;
            const double c77 = c29 * c70 + c25 * c76;
            const double c78 = c77 / c31;
            const double c79 = std::pow(c12, 0.66666666666666666666);
            const double c80 = std::pow(c13, 0.66666666666666666666);
            const double c81 = 0.5 * 1.66666666666666666666 * c79 * c54 + 0.5 * 1.66666666666666666666 * c80 * c57;
            const double c82 = 2. * c31;
            const double c83 = c81 / c82;
            const double c84 = c83 * c30;
            const double c85 = std::pow(c31, 2);
            const double c86 = -1.9999999999999998 * rhoa;
            const double c87 = c86 / c53;
            const double c88 = 1.9999999999999998 * rhoa;
            const double c89 = c88 / c53;
            const double c90 = 0.5 * ( 1.33333333333333333333 * c51 * c87 + 1.33333333333333333333 * c55 * c89) ;
            const double c91 = c45 + ( c50 + c11 * c90)  / c15;
            const double c92 = 0.5 * 1.66666666666666666666 * c79 * c87 + 0.5 * 1.66666666666666666666 * c80 * c89;
            const double c93 = c92 / c82;
            const double c94 = c93 * c30;
            const double c95 = c24 * c18;
            const double c96 = 2. * c26;
            const double c97 = 1. / c96;
            const double c98 = 0.00081290825 * c27 * c97;
            const double c99 =  - (c17 >= eps_gamma ? c98 / c24 : 0.);
            const double c100 = c29 * c99;
            const double c101 = c29 * c95 + c25 * c100;
            const double c102 = c101 / c31;
            const double c103 = 2. * c18;
            const double c104 = c24 * c103;
            const double c105 = 1. / c26;
            const double c106 = 0.00081290825 * c27 * c105;
            const double c107 =  - (c17 >= eps_gamma ? c106 / c24 : 0.);
            const double c108 = c29 * c107;
            const double c109 = c29 * c104 + c25 * c108;
            if (rhoa >= eps)
                result.de_dra = c16 + c1 * c59 + c78 - c84 / c85;
            if (rhob >= eps)
                result.de_drb = c16 + c1 * c91 + c78 - c94 / c85;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c102;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c109 / c31;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c102;


            if (n < 2)
                return result;

            // Second derivatives

            const double c110 = std::pow(c3, -1.66666666666666666666);
            const double c111 = -0.66666666666666666666 * c110 * c36;
            const double c112 = 2. * c2 * c33;
            const double c113 =  - c112 * c34;
            const double c114 = std::pow(c35, 2);
            const double c115 = c113 / c114;
            const double c116 = 0.33333333333333333333 * ( c36 * c111 + c32 * c115) ;
            const double c117 = 2. * c39;
            const double c118 = c117 * c37;
            const double c119 = std::pow(c38, 2);
            const double c120 = c116 / c38 - c118 / c119;
            const double c121 = 1.0529 * c120 + 0.3334 * c116;
            const double c122 = 0.1423 * c121;
            const double c123 = 2. * c6 * c40;
            const double c124 = c123 * c41;
            const double c125 = std::pow(c42, 2);
            const double c126 = std::pow(c37, 2);
            const double c127 = std::pow(c4, 2);
            const double c128 = c116 / c4 - c126 / c127;
            const double c129 = c37 * c43 + c7 * c116 + c43 * c37 + c4 * c128;
            const double c130 = (c4 >= 1 ? c122 / c42 - c124 / c125 : 0.0311 * c128 + 0.002 * c129 - 0.0116 * c116);
            const double c131 = 1.3981 * c120 + 0.2611 * c116;
            const double c132 = 0.0843 * c131;
            const double c133 = 2. * c10 * c46;
            const double c134 = c133 * c47;
            const double c135 = std::pow(c48, 2);
            const double c136 = (c4 >= 1 ? c132 / c48 - c134 / c135 : 0.01555 * c128 + 0.0007 * c129 - 0.0048 * c116) - c130;
            const double c137 = c14 * c136;
            const double c138 = c58 * c49;
            const double c139 = std::pow(c12, -0.66666666666666666666);
            const double c140 = 0.33333333333333333333 * c139 * c54;
            const double c141 = 2. * c1;
            const double c142 = c141 * c52;
            const double c143 =  - c142;
            const double c144 = std::pow(c53, 2);
            const double c145 = c143 / c144;
            const double c146 = std::pow(c13, -0.66666666666666666666);
            const double c147 = 0.33333333333333333333 * c146 * c57;
            const double c148 = c141 * c56;
            const double c149 =  - c148;
            const double c150 = c149 / c144;
            const double c151 = 0.5 * ( 1.33333333333333333333 * ( c54 * c140 + c51 * c145)  + 1.33333333333333333333 * ( c57 * c147 + c55 * c150) ) ;
            const double c152 = c130 + ( c49 * c58 + c137 + c138 + c11 * c151)  / c15;
            const double c153 = -1.33333333333333333333 * -2.33333333333333333333 * std::pow(c1, -3.33333333333333333333);
            const double c154 = c17 * c153;
            const double c155 = std::pow(c3, -1.33333333333333333333);
            const double c156 = -0.33333333333333333333 * c155 * c36;
            const double c157 = 0.66666666666666666666 * ( c36 * c156 + c62 * c115) ;
            const double c158 = 0.023266 * c116 + 0.7389e-5 * c157;
            const double c159 = std::pow(c22, -3);
            const double c160 = -2. * c159 * c67;
            const double c161 =  - c112 * c66;
            const double c162 = 8.723 * c116 + 0.472 * c157 + c161 / c114;
            const double c163 =  - ( c67 * c160 + c65 * c162) ;
            const double c164 = c64 * c68 + c23 * c158 + c68 * c64 + c21 * c163;
            const double c165 = c61 * c69 + c24 * c154 + c69 * c61 + c19 * c164;
            const double c166 = -1.16666666666666666666 * -2.16666666666666666666 * std::pow(c1, -3.16666666666666666666);
            const double c167 = 0.00081290825 * c26 * c166;
            const double c168 = c69 * c72;
            const double c169 = c28 * c164 + c168;
            const double c170 = 2. * c24 * c69;
            const double c171 = c170 * c73;
            const double c172 = std::pow(c74, 2);
            const double c173 =  - (c17 >= eps_gamma ? c167 / c24 - c168 / c74 - ( c169 / c74 - c171 / c172)  : 0.);
            const double c174 = c75 * c76 + c29 * c173;
            const double c175 = c70 * c76 + c29 * c165 + c76 * c70 + c25 * c174;
            const double c176 = c175 / c31;
            const double c177 = c83 * c77;
            const double c178 = std::pow(c12, -0.33333333333333333333);
            const double c179 = 0.66666666666666666666 * c178 * c54;
            const double c180 = std::pow(c13, -0.33333333333333333333);
            const double c181 = 0.66666666666666666666 * c180 * c57;
            const double c182 = 0.5 * 1.66666666666666666666 * ( c54 * c179 + c79 * c145)  + 0.5 * 1.66666666666666666666 * ( c57 * c181 + c80 * c150) ;
            const double c183 = 2. * c83;
            const double c184 = c183 * c81;
            const double c185 = std::pow(c82, 2);
            const double c186 = c182 / c82 - c184 / c185;
            const double c187 = c30 * c186 + c177;
            const double c188 = 2. * c31 * c83;
            const double c189 = c188 * c84;
            const double c190 = std::pow(c85, 2);
            const double c191 = c49 * c90 + c137;
            const double c192 = 0.33333333333333333333 * c139 * c87;
            const double c193 = 1.9999999999999998 / c53;
            const double c194 = c193 - c142 / c144;
            const double c195 = 0.33333333333333333333 * c146 * c89;
            const double c196 =  - ( c193 + c148 / c144) ;
            const double c197 = 0.5 * ( 1.33333333333333333333 * ( c54 * c192 + c51 * c194)  + 1.33333333333333333333 * ( c57 * c195 + c55 * c196) ) ;
            const double c198 = c130 + ( c191 + c138 + c11 * c197)  / c15;
            const double c199 = c93 * c77;
            const double c200 = c176 - c199 / c85;
            const double c201 = 0.66666666666666666666 * c178 * c87;
            const double c202 = 0.66666666666666666666 * c180 * c89;
            const double c203 = 0.5 * 1.66666666666666666666 * ( c54 * c201 + c79 * c194)  + 0.5 * 1.66666666666666666666 * ( c57 * c202 + c80 * c196) ;
            const double c204 = 2. * c93;
            const double c205 = c204 * c81;
            const double c206 = c203 / c82 - c205 / c185;
            const double c207 = c30 * c206 + c177;
            const double c208 = 2. * c31 * c93;
            const double c209 = c208 * c84;
            const double c210 = c24 * c60 + c69 * c18;
            const double c211 = 0.00081290825 * c71 * c97;
            const double c212 = c69 * c98;
            const double c213 =  - (c17 >= eps_gamma ? c211 / c24 - c212 / c74 : 0.);
            const double c214 = c75 * c100 + c29 * c213;
            const double c215 = c70 * c100 + c29 * c210 + c76 * c95 + c25 * c214;
            const double c216 = c215 / c31;
            const double c217 = c83 * c101;
            const double c218 = c216 - c217 / c85;
            const double c219 = 2. * c60;
            const double c220 = c24 * c219 + c69 * c103;
            const double c221 = 0.00081290825 * c71 * c105;
            const double c222 = c69 * c106;
            const double c223 =  - (c17 >= eps_gamma ? c221 / c24 - c222 / c74 : 0.);
            const double c224 = c75 * c108 + c29 * c223;
            const double c225 = c70 * c108 + c29 * c220 + c76 * c104 + c25 * c224;
            const double c226 = c225 / c31;
            const double c227 = c83 * c109;
            const double c228 =  - c141 * c86;
            const double c229 = c228 / c144;
            const double c230 =  - c141 * c88;
            const double c231 = c230 / c144;
            const double c232 = 0.5 * ( 1.33333333333333333333 * ( c87 * c192 + c51 * c229)  + 1.33333333333333333333 * ( c89 * c195 + c55 * c231) ) ;
            const double c233 = c130 + ( c191 + c90 * c49 + c11 * c232)  / c15;
            const double c234 = 0.5 * 1.66666666666666666666 * ( c87 * c201 + c79 * c229)  + 0.5 * 1.66666666666666666666 * ( c89 * c202 + c80 * c231) ;
            const double c235 = c204 * c92;
            const double c236 = c234 / c82 - c235 / c185;
            const double c237 = c30 * c236 + c199;
            const double c238 = c208 * c94;
            const double c239 = c93 * c101;
            const double c240 = c216 - c239 / c85;
            const double c241 = c93 * c109;
            const double c242 = 2. * c97;
            const double c243 =  - c242;
            const double c244 = std::pow(c96, 2);
            const double c245 = c243 / c244;
            const double c246 = 0.00081290825 * c27 * c245;
            const double c247 =  - (c17 >= eps_gamma ? c246 / c24 : 0.);
            const double c248 = c99 * c100 + c29 * c247;
            const double c249 = c95 * c100 + c100 * c95 + c25 * c248;
            const double c250 = c249 / c31;
            const double c251 = 2. * c105;
            const double c252 =  - c251;
            const double c253 = c252 / c244;
            const double c254 = 0.00081290825 * c27 * c253;
            const double c255 =  - (c17 >= eps_gamma ? c254 / c24 : 0.);
            const double c256 = c99 * c108 + c29 * c255;
            const double c257 = c95 * c108 + c100 * c104 + c25 * c256;
            const double c258 =  - c105;
            const double c259 = std::pow(c26, 2);
            const double c260 = c258 / c259;
            const double c261 = 0.00081290825 * c27 * c260;
            const double c262 =  - (c17 >= eps_gamma ? c261 / c24 : 0.);
            const double c263 = c107 * c108 + c29 * c262;
            const double c264 = c104 * c108 + c108 * c104 + c25 * c263;
            const double c265 =  - c97;
            const double c266 = c265 / c259;
            const double c267 = 0.00081290825 * c27 * c266;
            const double c268 =  - (c17 >= eps_gamma ? c267 / c24 : 0.);
            const double c269 = c107 * c100 + c29 * c268;
            const double c270 = c104 * c100 + c108 * c95 + c25 * c269;
            if (rhoa >= eps)
                result.d2e_drara = c59 + c59 + c1 * c152 + c176 - c177 / c85 - ( c187 / c85 - c189 / c190) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c91 + c59 + c1 * c198 + c200 - ( c207 / c85 - c209 / c190) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c218;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c226 - c227 / c85;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c218;
            if (rhob >= eps)
                result.d2e_drbrb = c91 + c91 + c1 * c233 + c200 - ( c237 / c85 - c238 / c190) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c240;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c226 - c241 / c85;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c240;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c250;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c257 / c31;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c250;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c264 / c31;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c270 / c31;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c250;


            if (n < 3)
                return result;

            // Third derivatives

            const double c271 = 2. * std::pow(c33, 2);
            const double c272 = 2. * c35 * c112;
            const double c273 = std::pow(c114, 2);
            const double c274 = (  - c34 * c271)  / c114 - ( c272 * c113)  / c273;
            const double c275 = 0.33333333333333333333 * ( c111 * c115 + c36 * -0.66666666666666666666 * ( c36 * -1.66666666666666666666 * std::pow(c3, -2.66666666666666666666) * c36 + c110 * c115)  + c115 * c111 + c32 * c274) ;
            const double c276 = c117 * c116;
            const double c277 = c275 / c38 - c276 / c119 - ( ( c37 * 2. * c120 + c276)  / c119 - ( 2. * c38 * c117 * c118)  / std::pow(c119, 2)) ;
            const double c278 = c123 * c122;
            const double c279 = c37 * c116;
            const double c280 = c275 / c4 - c279 / c127 - ( ( 2. * c279)  / c127 - ( 2. * c4 * c37 * c126)  / std::pow(c127, 2)) ;
            const double c281 = c43 * c116;
            const double c282 = c37 * c128;
            const double c283 = c281 + c282 + c116 * c43 + c7 * c275 + c282 + c281 + c128 * c37 + c4 * c280;
            const double c284 = (c4 >= 1 ? ( 0.1423 * ( 1.0529 * c277 + 0.3334 * c275) )  / c42 - c278 / c125 - ( ( c41 * 2. * ( std::pow(c40, 2) + c6 * c121)  + c278)  / c125 - ( 2. * c42 * c123 * c124)  / std::pow(c125, 2))  : 0.0311 * c280 + 0.002 * c283 - 0.0116 * c275);
            const double c285 = c58 * c136;
            const double c286 = c49 * c151;
            const double c287 = c133 * c132;
            const double c288 = c14 * ( (c4 >= 1 ? ( 0.0843 * ( 1.3981 * c277 + 0.2611 * c275) )  / c48 - c287 / c135 - ( ( c47 * 2. * ( std::pow(c46, 2) + c10 * c131)  + c287)  / c135 - ( 2. * c48 * c133 * c134)  / std::pow(c135, 2))  : 0.01555 * c280 + 0.0007 * c283 - 0.0048 * c275) - c284) ;
            const double c289 = c151 * c49;
            const double c290 = std::pow(c12, -1.66666666666666666666);
            const double c291 = 2. * c52;
            const double c292 = 2. * c53 * c141;
            const double c293 = std::pow(c144, 2);
            const double c294 = ( c292 * c143)  / c293;
            const double c295 = (  - c291)  / c144 - c294;
            const double c296 = std::pow(c13, -1.66666666666666666666);
            const double c297 = 2. * c56;
            const double c298 = ( c292 * c149)  / c293;
            const double c299 = (  - c297)  / c144 - c298;
            const double c300 = c76 * c165;
            const double c301 = c70 * c174;
            const double c302 = c69 * c154;
            const double c303 = c61 * c164;
            const double c304 = c68 * c158;
            const double c305 = c64 * c163;
            const double c306 = 0.66666666666666666666 * ( c156 * c115 + c36 * -0.33333333333333333333 * ( c36 * -1.33333333333333333333 * std::pow(c3, -2.33333333333333333333) * c36 + c155 * c115)  + c115 * c156 + c62 * c274) ;
            const double c307 = c304 + c305 + c158 * c68 + c23 * ( 0.023266 * c275 + 0.7389e-5 * c306)  + c305 + c304 + c163 * c64 + c21 * (  - ( c160 * c162 + c67 * -2. * ( c67 * -3. * std::pow(c22, -4) * c67 + c159 * c162)  + c162 * c160 + c65 * ( 8.723 * c275 + 0.472 * c306 + (  - c66 * c271)  / c114 - ( c272 * c161)  / c273) ) ) ;
            const double c308 = c69 * c167;
            const double c309 = c72 * c164 + c308;
            const double c310 = c170 * c169;
            const double c311 = ( c300 + c301 + c165 * c76 + c29 * ( c302 + c303 + c154 * c69 + c24 * c17 * -1.33333333333333333333 * -2.33333333333333333333 * -3.33333333333333333333 * std::pow(c1, -4.33333333333333333333) + c303 + c302 + c164 * c61 + c19 * c307)  + c301 + c300 + c174 * c70 + c25 * ( c76 * c173 + c75 * c174 + c173 * c76 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c26 * -1.16666666666666666666 * -2.16666666666666666666 * -3.16666666666666666666 * std::pow(c1, -4.16666666666666666666))  / c24 - c308 / c74 - ( c309 / c74 - ( c170 * c168)  / c172)  - ( ( c164 * c72 + c28 * c307 + c309)  / c74 - c310 / c172 - ( ( c73 * 2. * ( std::pow(c69, 2) + c24 * c164)  + c310)  / c172 - ( 2. * c74 * c170 * c171)  / std::pow(c172, 2)) )  : 0.)) ) )  / c31;
            const double c312 = c83 * c175;
            const double c313 = c77 * c186 + c312;
            const double c314 = c186 * c77;
            const double c315 = std::pow(c12, -1.33333333333333333333);
            const double c316 = std::pow(c13, -1.33333333333333333333);
            const double c317 = c183 * c182;
            const double c318 = std::pow(c185, 2);
            const double c319 = c188 * c187;
            const double c320 = std::pow(c190, 2);
            const double c321 = c49 * c197;
            const double c322 = c136 * c90 + c288;
            const double c323 = c321 + c285;
            const double c324 = -0.66666666666666666666 * c290 * c87;
            const double c325 = 1.9999999999999998 * c141;
            const double c326 = c291 + c325;
            const double c327 = (  - c326)  / c144 - c294;
            const double c328 = -0.66666666666666666666 * c296 * c89;
            const double c329 = c297 - c325;
            const double c330 = (  - c329)  / c144 - c298;
            const double c331 = c93 * c175;
            const double c332 = c311 - c331 / c85;
            const double c333 = c77 * c206 + c312;
            const double c334 = -0.33333333333333333333 * c315 * c87;
            const double c335 = -0.33333333333333333333 * c316 * c89;
            const double c336 = 2. * c82 * c204;
            const double c337 = 2. * c85 * c208;
            const double c338 = c76 * c210;
            const double c339 = c70 * c214;
            const double c340 = c69 * c60;
            const double c341 = c69 * c211;
            const double c342 = ( c338 + c339 + c165 * c100 + c29 * ( c340 + c24 * c153 + c340 + c164 * c18)  + c339 + c338 + c174 * c95 + c25 * ( c76 * c213 + c75 * c214 + c173 * c100 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c166 * c97)  / c24 - c341 / c74 - ( ( c164 * c98 + c341)  / c74 - ( c170 * c212)  / c172)  : 0.)) ) )  / c31;
            const double c343 = c83 * c215;
            const double c344 = c342 - c343 / c85 - ( ( c186 * c101 + c343)  / c85 - ( c188 * c217)  / c190) ;
            const double c345 = c76 * c220;
            const double c346 = c70 * c224;
            const double c347 = c69 * c219;
            const double c348 = c69 * c221;
            const double c349 = ( c345 + c346 + c165 * c108 + c29 * ( c347 + c24 * 2. * c153 + c347 + c164 * c103)  + c346 + c345 + c174 * c104 + c25 * ( c76 * c223 + c75 * c224 + c173 * c108 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c166 * c105)  / c24 - c348 / c74 - ( ( c164 * c106 + c348)  / c74 - ( c170 * c222)  / c172)  : 0.)) ) )  / c31;
            const double c350 = c83 * c225;
            const double c351 = c90 * c136;
            const double c352 = c49 * c232;
            const double c353 = c351 + c352 + c322;
            const double c354 = 0.33333333333333333333 * ( c87 * c324 + c139 * c229) ;
            const double c355 = ( -1.9999999999999998 * c141)  / c144;
            const double c356 = c355 - ( c326 / c144 - ( c292 * c142)  / c293) ;
            const double c357 = 0.33333333333333333333 * ( c89 * c328 + c146 * c231) ;
            const double c358 =  - ( c355 + c329 / c144 - ( c292 * c148)  / c293) ;
            const double c359 = c77 * c236 + c331;
            const double c360 = c332 - ( c359 / c85 - ( c208 * c199)  / c190) ;
            const double c361 = 0.66666666666666666666 * ( c87 * c334 + c178 * c229) ;
            const double c362 = 0.66666666666666666666 * ( c89 * c335 + c180 * c231) ;
            const double c363 = c204 * c203;
            const double c364 = 2. * c236;
            const double c365 = c208 * c207;
            const double c366 = 2. * ( std::pow(c93, 2) + c31 * c236) ;
            const double c367 = c93 * c215;
            const double c368 = c342 - c367 / c85;
            const double c369 = c368 - ( ( c206 * c101 + c343)  / c85 - ( c208 * c217)  / c190) ;
            const double c370 = c93 * c225;
            const double c371 = c349 - c370 / c85;
            const double c372 = ( c100 * c210 + c70 * c248 + c210 * c100 + c95 * c214 + c214 * c95 + c25 * ( c100 * c213 + c75 * c248 + c213 * c100 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c71 * c245)  / c24 - ( c69 * c246)  / c74 : 0.)) ) )  / c31;
            const double c373 = c372 - ( c83 * c249)  / c85;
            const double c374 = ( c100 * c220 + c70 * c256 + c210 * c108 + c95 * c224 + c214 * c104 + c25 * ( c100 * c223 + c75 * c256 + c213 * c108 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c71 * c253)  / c24 - ( c69 * c254)  / c74 : 0.)) ) )  / c31;
            const double c375 = ( c108 * c220 + c70 * c263 + c220 * c108 + c104 * c224 + c224 * c104 + c25 * ( c108 * c223 + c75 * c263 + c223 * c108 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c71 * c260)  / c24 - ( c69 * c261)  / c74 : 0.)) ) )  / c31;
            const double c376 = ( c108 * c210 + c70 * c269 + c220 * c100 + c104 * c214 + c224 * c95 + c25 * ( c108 * c213 + c75 * c269 + c223 * c100 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c71 * c266)  / c24 - ( c69 * c267)  / c74 : 0.)) ) )  / c31;
            const double c377 = (  - 2. * c86)  / c144 - ( c292 * c228)  / c293;
            const double c378 = (  - 2. * c88)  / c144 - ( c292 * c230)  / c293;
            const double c379 = c204 * c234;
            const double c380 = c208 * c237;
            const double c381 = c368 - ( ( c236 * c101 + c367)  / c85 - ( c208 * c239)  / c190) ;
            const double c382 = c372 - ( c93 * c249)  / c85;
            const double c383 = c95 * c248;
            const double c384 = 2. * c96 * c242;
            const double c385 = std::pow(c244, 2);
            const double c386 = ( c383 + c383 + c248 * c95 + c25 * ( c100 * c247 + c99 * c248 + c247 * c100 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c27 * ( (  - 2. * c245)  / c244 - ( c384 * c243)  / c385) )  / c24 : 0.)) ) )  / c31;
            const double c387 = c95 * c256;
            const double c388 = 2. * c96 * c251;
            const double c389 = c95 * c269;
            const double c390 = c104 * c248;
            const double c391 = c104 * c263;
            const double c392 = std::pow(c259, 2);
            const double c393 = c104 * c269;
            const double c394 = 2. * c26 * c97;
            if (rhoa >= eps)
                result.d3e_drarara = c152 + c152 + c152 + c1 * ( c284 + ( c285 + c286 + c136 * c58 + c288 + c286 + c285 + c289 + c11 * 0.5 * ( 1.33333333333333333333 * ( c140 * c145 + c54 * 0.33333333333333333333 * ( c54 * -0.66666666666666666666 * c290 * c54 + c139 * c145)  + c145 * c140 + c51 * c295)  + 1.33333333333333333333 * ( c147 * c150 + c57 * 0.33333333333333333333 * ( c57 * -0.66666666666666666666 * c296 * c57 + c146 * c150)  + c150 * c147 + c55 * c299) ) )  / c15)  + c311 - c312 / c85 - ( c313 / c85 - ( c188 * c177)  / c190)  - ( ( c314 + c30 * ( ( 0.5 * 1.66666666666666666666 * ( c179 * c145 + c54 * 0.66666666666666666666 * ( c54 * -0.33333333333333333333 * c315 * c54 + c178 * c145)  + c145 * c179 + c79 * c295)  + 0.5 * 1.66666666666666666666 * ( c181 * c150 + c57 * 0.66666666666666666666 * ( c57 * -0.33333333333333333333 * c316 * c57 + c180 * c150)  + c150 * c181 + c80 * c299) )  / c82 - c317 / c185 - ( ( c81 * 2. * c186 + c317)  / c185 - ( 2. * c82 * c183 * c184)  / c318) )  + c313)  / c85 - c319 / c190 - ( ( c84 * 2. * ( std::pow(c83, 2) + c31 * c186)  + c319)  / c190 - ( 2. * c85 * c188 * c189)  / c320) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drararb = c198 + c198 + c152 + c1 * ( c284 + ( c285 + c321 + c322 + c323 + c289 + c11 * 0.5 * ( 1.33333333333333333333 * ( c140 * c194 + c54 * 0.33333333333333333333 * ( c54 * c324 + c139 * c194)  + c145 * c192 + c51 * c327)  + 1.33333333333333333333 * ( c147 * c196 + c57 * 0.33333333333333333333 * ( c57 * c328 + c146 * c196)  + c150 * c195 + c55 * c330) ) )  / c15)  + c332 - ( c333 / c85 - ( c208 * c177)  / c190)  - ( ( c314 + c30 * ( ( 0.5 * 1.66666666666666666666 * ( c179 * c194 + c54 * 0.66666666666666666666 * ( c54 * c334 + c178 * c194)  + c145 * c201 + c79 * c327)  + 0.5 * 1.66666666666666666666 * ( c181 * c196 + c57 * 0.66666666666666666666 * ( c57 * c335 + c180 * c196)  + c150 * c202 + c80 * c330) )  / c82 - ( c204 * c182)  / c185 - ( ( c81 * 2. * c206 + c183 * c203)  / c185 - ( c336 * c184)  / c318) )  + c333)  / c85 - ( c208 * c187)  / c190 - ( ( c84 * 2. * ( c83 * c93 + c31 * c206)  + c188 * c207)  / c190 - ( c337 * c189)  / c320) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_draragaa = c344;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_draragab = c349 - c350 / c85 - ( ( c186 * c109 + c350)  / c85 - ( c188 * c227)  / c190) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_draragbb = c344;
            if (rhoa >= eps && rhob >= eps)
                result.d3e_drarbrb = c233 + c198 + c198 + c1 * ( c284 + ( c353 + c323 + c197 * c49 + c11 * 0.5 * ( 1.33333333333333333333 * ( c192 * c194 + c54 * c354 + c194 * c192 + c51 * c356)  + 1.33333333333333333333 * ( c195 * c196 + c57 * c357 + c196 * c195 + c55 * c358) ) )  / c15)  + c360 - ( ( c206 * c77 + c30 * ( ( 0.5 * 1.66666666666666666666 * ( c201 * c194 + c54 * c361 + c194 * c201 + c79 * c356)  + 0.5 * 1.66666666666666666666 * ( c202 * c196 + c57 * c362 + c196 * c202 + c80 * c358) )  / c82 - c363 / c185 - ( ( c81 * c364 + c363)  / c185 - ( c336 * c205)  / c318) )  + c333)  / c85 - c365 / c190 - ( ( c84 * c366 + c365)  / c190 - ( c337 * c209)  / c320) ) ;
            if (rhoa >= eps && rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drarbgaa = c369;
            if (rhoa >= eps && rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drarbgab = c371 - ( ( c206 * c109 + c350)  / c85 - ( c208 * c227)  / c190) ;
            if (rhoa >= eps && rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drarbgbb = c369;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d3e_dragaagaa = c373;
            if (rhoa >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragaagab = c374 - ( c83 * c257)  / c85;
            if (rhoa >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragaagbb = c373;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_dragabgab = c375 - ( c83 * c264)  / c85;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dragabgbb = c376 - ( c83 * c270)  / c85;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d3e_dragbbgbb = c373;
            if (rhob >= eps)
                result.d3e_drbrbrb = c233 + c233 + c233 + c1 * ( c284 + ( c353 + c352 + c351 + c232 * c49 + c11 * 0.5 * ( 1.33333333333333333333 * ( c192 * c229 + c87 * c354 + c229 * c192 + c51 * c377)  + 1.33333333333333333333 * ( c195 * c231 + c89 * c357 + c231 * c195 + c55 * c378) ) )  / c15)  + c360 - ( ( c236 * c77 + c30 * ( ( 0.5 * 1.66666666666666666666 * ( c201 * c229 + c87 * c361 + c229 * c201 + c79 * c377)  + 0.5 * 1.66666666666666666666 * ( c202 * c231 + c89 * c362 + c231 * c202 + c80 * c378) )  / c82 - c379 / c185 - ( ( c92 * c364 + c379)  / c185 - ( c336 * c235)  / c318) )  + c359)  / c85 - c380 / c190 - ( ( c94 * c366 + c380)  / c190 - ( c337 * c238)  / c320) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbrbgaa = c381;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbrbgab = c371 - ( ( c236 * c109 + c370)  / c85 - ( c208 * c241)  / c190) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbrbgbb = c381;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d3e_drbgaagaa = c382;
            if (rhob >= eps && gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgaagab = c374 - ( c93 * c257)  / c85;
            if (rhob >= eps && gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgaagbb = c382;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d3e_drbgabgab = c375 - ( c93 * c264)  / c85;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_drbgabgbb = c376 - ( c93 * c270)  / c85;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d3e_drbgbbgbb = c382;
            if (gammaaa >= eps_gamma)
                result.d3e_dgaagaagaa = c386;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagaagab = ( c387 + c387 + c248 * c104 + c25 * ( c100 * c255 + c99 * c256 + c247 * c108 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c27 * ( (  - 2. * c253)  / c244 - ( c388 * c243)  / c385) )  / c24 : 0.)) ) )  / c31;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagaagbb = c386;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d3e_dgaagabgab = ( c95 * c263 + c104 * c256 + c256 * c104 + c25 * ( c108 * c255 + c99 * c263 + c255 * c108 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c27 * ( (  - 2. * c260)  / c244 - ( c388 * c252)  / c385) )  / c24 : 0.)) ) )  / c31;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagabgbb = ( c389 + c390 + c256 * c95 + c25 * ( c108 * c247 + c99 * c269 + c255 * c100 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c27 * ( (  - 2. * c266)  / c244 - ( c384 * c252)  / c385) )  / c24 : 0.)) ) )  / c31;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgaagbbgbb = c386;
            if (std::abs(gammaab) >= eps_gamma)
                result.d3e_dgabgabgab = ( c391 + c391 + c263 * c104 + c25 * ( c108 * c262 + c107 * c263 + c262 * c108 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c27 * ( (  - c260)  / c259 - ( 2. * c26 * c105 * c258)  / c392) )  / c24 : 0.)) ) )  / c31;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgabgbb = ( c393 + c393 + c263 * c95 + c25 * ( c108 * c268 + c107 * c269 + c262 * c100 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c27 * ( (  - c266)  / c259 - ( c394 * c258)  / c392) )  / c24 : 0.)) ) )  / c31;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d3e_dgabgbbgbb = ( c390 + c389 + c269 * c95 + c25 * ( c100 * c268 + c107 * c248 + c268 * c100 + c29 * (  - (c17 >= eps_gamma ? ( 0.00081290825 * c27 * ( (  - c245)  / c259 - ( c394 * c265)  / c392) )  / c24 : 0.)) ) )  / c31;
            if (gammabb >= eps_gamma)
                result.d3e_dgbbgbbgbb = c386;


            return result;
        }
    }
}

