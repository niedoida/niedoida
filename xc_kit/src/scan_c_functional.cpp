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
        XCFunctionalData scan_c_functional(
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
            const double c2 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c3 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c4 = c2 * c3;
            const double c5 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c6 = std::pow(c5, 2);
            const double c7 = c6 + 1.;
            const double c8 = c4 * c7;
            const double c9 = Pi * c1;
            const double c10 = 48. / c9;
            const double c11 = std::pow(c10, 0.33333333333333333333);
            const double c12 = 0.0278125 * c11 + 1.;
            const double c13 = 0.25 * c11;
            const double c14 = std::sqrt(c13);
            const double c15 = c11 * c14;
            const double c16 = std::pow(c13, 2);
            const double c17 = 0.0337738 * ( 10.357 * c14 + 0.905775 * c11 + 0.220065 * c15 + 0.49671 * c16) ;
            const double c18 = 1. / c17;
            const double c19 = std::log1p(c18);
            const double c20 = c12 * c19;
            const double c21 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c22 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c23 = std::pow(c21, 1.33333333333333333333) + std::pow(c22, 1.33333333333333333333) - 2.;
            const double c24 = 0.5 * c23;
            const double c25 = 0.0337738 * c20 * c24;
            const double c26 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c27 = 1.70992093416136527557 * c26;
            const double c28 = 0.053425 * c11 + 1.;
            const double c29 = 0.0621814 * ( 7.5957 * c14 + 0.8969 * c11 + 0.40955 * c15 + 0.49294 * c16) ;
            const double c30 = 1. / c29;
            const double c31 = std::log1p(c30);
            const double c32 = 0.0621814 * c28 * c31;
            const double c33 = std::pow(c5, 4);
            const double c34 = 0.05137 * c11 + 1.;
            const double c35 = 0.0310907 * ( 14.1189 * c14 + 1.549425 * c11 + 0.84155 * c15 + 0.62517 * c16) ;
            const double c36 = 1. / c35;
            const double c37 = std::log1p(c36);
            const double c38 = c32 - 0.0310907 * c34 * c37;
            const double c39 = c38 * c24;
            const double c40 = ( c8 * c25)  / c27 - c32 + ( c33 * c39)  / c26;
            const double c41 = std::pow(c21, 0.66666666666666666666);
            const double c42 = std::pow(c22, 0.66666666666666666666);
            const double c43 = 0.5 * c41 + 0.5 * c42;
            const double c44 = std::pow(c43, 3);
            const double c45 = 0.031090690869654895034 * c44;
            const double c46 =  - c40 / c45;
            const double c47 = std::expm1(c46);
            const double c48 = gammaaa + 2. * gammaab + gammabb;
            const double c49 = std::pow(Pi, 2);
            const double c50 = 3. * c49 * c1;
            const double c51 = std::sqrt(std::pow(c50, 0.33333333333333333333) / Pi);
            const double c52 = 2. * c51;
            const double c53 = c43 * c52;
            const double c54 = c53 * c1;
            const double c55 = std::pow(c54, -2);
            const double c56 = c48 * c55;
            const double c57 = 4. * c9;
            const double c58 = 3. / c57;
            const double c59 = std::pow(c58, 0.33333333333333333333);
            const double c60 = 0.06672455060314922 * ( 0.1 * c59 + 1.) ;
            const double c61 = c56 * c60;
            const double c62 = 0.1778 * c59 + 1.;
            const double c63 = 0.031090690869654895034 * c47;
            const double c64 = c62 * c63;
            const double c65 = c61 / c64;
            const double c66 =  - 0.25 * std::log1p(c65);
            const double c67 = std::expm1(c66);
            const double c68 =  - c47 * c67;
            const double c69 = std::log1p(c68);
            const double c70 = c40 + 0.031090690869654895034 * c44 * c69;
            const double c71 = 8. * c1;
            const double c72 = taua + taub - c48 / c71;
            const double c73 = std::pow(c1, 1.66666666666666666666);
            const double c74 = 0.5 * std::pow(c21, 1.66666666666666666666) + 0.5 * std::pow(c22, 1.66666666666666666666);
            const double c75 = c73 * c74;
            const double c76 = 2.87123400018819181593 * c75;
            const double c77 = c72 / c76;
            const double c78 = 1. - c77;
            const double c79 = std::exp(1.5 / c78);
            const double c80 = 0.64 * c72;
            const double c81 = 2.87123400018819181593 * c75 * c78;
            const double c82 = std::exp( - c80 / c81);
            const double c83 = (c77 >= 1.01 ?  - 0.7 * c79 : (0.99 >= c77 ? c82 : 0.));
            const double c84 = std::sqrt(c59);
            const double c85 = 0.0889 * c84 + 0.125541 * c59 + 1.;
            const double c86 = 0.0285764 * c85;
            const double c87 = 0.0285764 / c86;
            const double c88 = std::expm1(c87);
            const double c89 = std::pow(c1, -2.66666666666666666666);
            const double c90 = 0.013376741772130049893 * c48 * c89;
            const double c91 =  - 0.25 * std::log1p(c90);
            const double c92 = std::expm1(c91);
            const double c93 =  - c88 * c92;
            const double c94 = 0.0285764 * std::log1p(c93) - 0.0285764 / c85;
            const double c95 = 1. - ( 0.30709672045079264417 * c23)  / c26;
            const double c96 = c95 * c8;
            const double c97 = c33 + std::pow(c5, 8) + 1.;
            const double c98 = c96 * c97;
            const double c99 = c94 * c98 - c70;
            const double c100 = c70 + c83 * c99;
            result.e = c1 * c100;


            if (n < 1)
                return result;

            // First derivatives

            const double c101 = 2. * rhob;
            const double c102 = std::pow(c1, 2);
            const double c103 = c101 / c102;
            const double c104 = -2. * rhob;
            const double c105 = c104 / c102;
            const double c106 = c3 * c103 + c2 * c105;
            const double c107 = 2. * c5 * c103;
            const double c108 = c7 * c106 + c4 * c107;
            const double c109 = std::pow(c10, -0.66666666666666666666);
            const double c110 = -48. * Pi;
            const double c111 = std::pow(c9, 2);
            const double c112 = c110 / c111;
            const double c113 = 0.33333333333333333333 * c109 * c112;
            const double c114 = 0.0278125 * c113;
            const double c115 = 0.25 * c113;
            const double c116 = 2. * c14;
            const double c117 = c115 / c116;
            const double c118 = c14 * c113 + c11 * c117;
            const double c119 = 2. * c13 * c115;
            const double c120 = 0.0337738 * ( 10.357 * c117 + 0.905775 * c113 + 0.220065 * c118 + 0.49671 * c119) ;
            const double c121 =  - c120;
            const double c122 = std::pow(c17, 2);
            const double c123 = c121 / c122;
            const double c124 = c18 + 1.;
            const double c125 = c123 / c124;
            const double c126 = c19 * c114 + c12 * c125;
            const double c127 = c24 * c126;
            const double c128 = std::pow(c21, 0.33333333333333333333);
            const double c129 = 1.9999999999999998 * rhob;
            const double c130 = c129 / c102;
            const double c131 = std::pow(c22, 0.33333333333333333333);
            const double c132 = -1.9999999999999998 * rhob;
            const double c133 = c132 / c102;
            const double c134 = 1.33333333333333333333 * c128 * c130 + 1.33333333333333333333 * c131 * c133;
            const double c135 = 0.5 * c134;
            const double c136 = 0.0337738 * ( c127 + c20 * c135) ;
            const double c137 = 0.053425 * c113;
            const double c138 = 0.0621814 * ( 7.5957 * c117 + 0.8969 * c113 + 0.40955 * c118 + 0.49294 * c119) ;
            const double c139 =  - c138;
            const double c140 = std::pow(c29, 2);
            const double c141 = c139 / c140;
            const double c142 = c30 + 1.;
            const double c143 = c141 / c142;
            const double c144 = 0.0621814 * ( c31 * c137 + c28 * c143) ;
            const double c145 = std::pow(c5, 3);
            const double c146 = 4. * c145 * c103;
            const double c147 = 0.05137 * c113;
            const double c148 = 0.0310907 * ( 14.1189 * c117 + 1.549425 * c113 + 0.84155 * c118 + 0.62517 * c119) ;
            const double c149 =  - c148;
            const double c150 = std::pow(c35, 2);
            const double c151 = c149 / c150;
            const double c152 = c36 + 1.;
            const double c153 = c151 / c152;
            const double c154 = c144 - 0.0310907 * ( c37 * c147 + c34 * c153) ;
            const double c155 = c24 * c154;
            const double c156 = c155 + c38 * c135;
            const double c157 = ( c25 * c108 + c8 * c136)  / c27 - c144 + ( c39 * c146 + c33 * c156)  / c26;
            const double c158 = std::pow(c43, 2);
            const double c159 = std::pow(c21, -0.33333333333333333333);
            const double c160 = 0.66666666666666666666 * c159 * c130;
            const double c161 = std::pow(c22, -0.33333333333333333333);
            const double c162 = 0.66666666666666666666 * c161 * c133;
            const double c163 = 0.5 * c160 + 0.5 * c162;
            const double c164 = 3. * c158 * c163;
            const double c165 = std::exp(c46);
            const double c166 = 0.031090690869654895034 * c164;
            const double c167 = c166 * c40;
            const double c168 = std::pow(c45, 2);
            const double c169 =  - ( c157 / c45 - c167 / c168) ;
            const double c170 = c165 * c169;
            const double c171 = std::exp(c66);
            const double c172 = std::pow(c54, -3);
            const double c173 = 3. * c49;
            const double c174 = ( 0.33333333333333333333 * std::pow(c50, -0.66666666666666666666) * c173)  / Pi;
            const double c175 = 2. * c51;
            const double c176 = c174 / c175;
            const double c177 = 2. * c176;
            const double c178 = c43 * c177;
            const double c179 = c52 * c163 + c178;
            const double c180 = c1 * c179 + c53;
            const double c181 = -2. * c172 * c180;
            const double c182 = c48 * c181;
            const double c183 = std::pow(c58, -0.66666666666666666666);
            const double c184 = 4. * Pi;
            const double c185 = -3. * c184;
            const double c186 = std::pow(c57, 2);
            const double c187 = c185 / c186;
            const double c188 = 0.33333333333333333333 * c183 * c187;
            const double c189 = 0.06672455060314922 * 0.1 * c188;
            const double c190 = c56 * c189;
            const double c191 = c60 * c182 + c190;
            const double c192 = 0.1778 * c188;
            const double c193 = c63 * c192;
            const double c194 = 0.031090690869654895034 * c170;
            const double c195 = c193 + c62 * c194;
            const double c196 = c195 * c61;
            const double c197 = std::pow(c64, 2);
            const double c198 = c191 / c64 - c196 / c197;
            const double c199 = c65 + 1.;
            const double c200 =  - 0.25 * c198 / c199;
            const double c201 = c171 * c200;
            const double c202 =  - ( c67 * c170 + c47 * c201) ;
            const double c203 = c68 + 1.;
            const double c204 = c202 / c203;
            const double c205 = c157 + 0.031090690869654895034 * ( c69 * c164 + c44 * c204) ;
            const double c206 = -8. * c48;
            const double c207 = std::pow(c71, 2);
            const double c208 =  - c206 / c207;
            const double c209 = c208 / c76;
            const double c210 = 1.66666666666666666666 * std::pow(c1, 0.66666666666666666666);
            const double c211 = c74 * c210;
            const double c212 = 0.5 * 1.66666666666666666666 * c41 * c130 + 0.5 * 1.66666666666666666666 * c42 * c133;
            const double c213 = c211 + c73 * c212;
            const double c214 = 2.87123400018819181593 * c213;
            const double c215 = c214 * c72;
            const double c216 = std::pow(c76, 2);
            const double c217 =  - ( c209 - c215 / c216) ;
            const double c218 = -1.5 * c217;
            const double c219 = std::pow(c78, 2);
            const double c220 = c218 / c219;
            const double c221 = c79 * c220;
            const double c222 = 0.64 * c208;
            const double c223 = c222 / c81;
            const double c224 = 2.87123400018819181593 * ( c78 * c213 + c75 * c217) ;
            const double c225 = c224 * c80;
            const double c226 = std::pow(c81, 2);
            const double c227 =  - ( c223 - c225 / c226) ;
            const double c228 = c82 * c227;
            const double c229 = (c77 >= 1.01 ?  - 0.7 * c221 : (0.99 >= c77 ? c228 : 0.));
            const double c230 = std::exp(c87);
            const double c231 = 2. * c84;
            const double c232 = c188 / c231;
            const double c233 = 0.0889 * c232 + 0.125541 * c188;
            const double c234 = 0.0285764 * c233;
            const double c235 = -0.0285764 * c234;
            const double c236 = std::pow(c86, 2);
            const double c237 = c235 / c236;
            const double c238 = c230 * c237;
            const double c239 = std::exp(c91);
            const double c240 = -2.66666666666666666666 * std::pow(c1, -3.66666666666666666666);
            const double c241 = 0.013376741772130049893 * c48 * c240;
            const double c242 = c90 + 1.;
            const double c243 =  - 0.25 * c241 / c242;
            const double c244 = c239 * c243;
            const double c245 =  - ( c92 * c238 + c88 * c244) ;
            const double c246 = c93 + 1.;
            const double c247 = -0.0285764 * c233;
            const double c248 = std::pow(c85, 2);
            const double c249 = 0.0285764 * c245 / c246 - c247 / c248;
            const double c250 = c98 * c249;
            const double c251 =  - ( 0.30709672045079264417 * c134)  / c26;
            const double c252 = c8 * c251 + c95 * c108;
            const double c253 = std::pow(c5, 7);
            const double c254 = c146 + 8. * c253 * c103;
            const double c255 = c97 * c252 + c96 * c254;
            const double c256 = c250 + c94 * c255 - c205;
            const double c257 = c205 + c99 * c229 + c83 * c256;
            const double c258 = -2. * rhoa;
            const double c259 = c258 / c102;
            const double c260 = 2. * rhoa;
            const double c261 = c260 / c102;
            const double c262 = c3 * c259 + c2 * c261;
            const double c263 = 2. * c5 * c259;
            const double c264 = c7 * c262 + c4 * c263;
            const double c265 = -1.9999999999999998 * rhoa;
            const double c266 = c265 / c102;
            const double c267 = 1.9999999999999998 * rhoa;
            const double c268 = c267 / c102;
            const double c269 = 1.33333333333333333333 * c128 * c266 + 1.33333333333333333333 * c131 * c268;
            const double c270 = 0.5 * c269;
            const double c271 = 0.0337738 * ( c127 + c20 * c270) ;
            const double c272 = 4. * c145 * c259;
            const double c273 = c155 + c38 * c270;
            const double c274 = ( c25 * c264 + c8 * c271)  / c27 - c144 + ( c39 * c272 + c33 * c273)  / c26;
            const double c275 = 0.66666666666666666666 * c159 * c266;
            const double c276 = 0.66666666666666666666 * c161 * c268;
            const double c277 = 0.5 * c275 + 0.5 * c276;
            const double c278 = 3. * c158 * c277;
            const double c279 = 0.031090690869654895034 * c278;
            const double c280 = c279 * c40;
            const double c281 =  - ( c274 / c45 - c280 / c168) ;
            const double c282 = c165 * c281;
            const double c283 = c52 * c277 + c178;
            const double c284 = c1 * c283 + c53;
            const double c285 = -2. * c172 * c284;
            const double c286 = c48 * c285;
            const double c287 = c60 * c286 + c190;
            const double c288 = 0.031090690869654895034 * c282;
            const double c289 = c193 + c62 * c288;
            const double c290 = c289 * c61;
            const double c291 = c287 / c64 - c290 / c197;
            const double c292 =  - 0.25 * c291 / c199;
            const double c293 = c171 * c292;
            const double c294 =  - ( c67 * c282 + c47 * c293) ;
            const double c295 = c294 / c203;
            const double c296 = c274 + 0.031090690869654895034 * ( c69 * c278 + c44 * c295) ;
            const double c297 = 0.5 * 1.66666666666666666666 * c41 * c266 + 0.5 * 1.66666666666666666666 * c42 * c268;
            const double c298 = c211 + c73 * c297;
            const double c299 = 2.87123400018819181593 * c298;
            const double c300 = c299 * c72;
            const double c301 =  - ( c209 - c300 / c216) ;
            const double c302 = -1.5 * c301;
            const double c303 = c302 / c219;
            const double c304 = c79 * c303;
            const double c305 = 2.87123400018819181593 * ( c78 * c298 + c75 * c301) ;
            const double c306 = c305 * c80;
            const double c307 =  - ( c223 - c306 / c226) ;
            const double c308 = c82 * c307;
            const double c309 = (c77 >= 1.01 ?  - 0.7 * c304 : (0.99 >= c77 ? c308 : 0.));
            const double c310 =  - ( 0.30709672045079264417 * c269)  / c26;
            const double c311 = c8 * c310 + c95 * c264;
            const double c312 = c272 + 8. * c253 * c259;
            const double c313 = c97 * c311 + c96 * c312;
            const double c314 = c250 + c94 * c313 - c296;
            const double c315 = c296 + c99 * c309 + c83 * c314;
            const double c316 = c60 * c55;
            const double c317 = c316 / c64;
            const double c318 =  - 0.25 * c317 / c199;
            const double c319 = c171 * c318;
            const double c320 =  - c47 * c319;
            const double c321 = c320 / c203;
            const double c322 = 0.031090690869654895034 * c44 * c321;
            const double c323 =  - 1. / c71;
            const double c324 =  - c323 / c76;
            const double c325 = -1.5 * c324;
            const double c326 = c325 / c219;
            const double c327 = c79 * c326;
            const double c328 = 0.64 * c323;
            const double c329 = 2.87123400018819181593 * c75 * c324;
            const double c330 = c329 * c80;
            const double c331 =  - ( c328 / c81 - c330 / c226) ;
            const double c332 = c82 * c331;
            const double c333 = (c77 >= 1.01 ?  - 0.7 * c327 : (0.99 >= c77 ? c332 : 0.));
            const double c334 = 0.013376741772130049893 * c89;
            const double c335 =  - 0.25 * c334 / c242;
            const double c336 = c239 * c335;
            const double c337 =  - c88 * c336;
            const double c338 = 0.0285764 * c337 / c246;
            const double c339 = c98 * c338 - c322;
            const double c340 = c322 + c99 * c333 + c83 * c339;
            const double c341 = c1 * c340;
            const double c342 = 2. * c55;
            const double c343 = c60 * c342;
            const double c344 = c343 / c64;
            const double c345 =  - 0.25 * c344 / c199;
            const double c346 = c171 * c345;
            const double c347 =  - c47 * c346;
            const double c348 = c347 / c203;
            const double c349 = 0.031090690869654895034 * c44 * c348;
            const double c350 =  - 2. / c71;
            const double c351 =  - c350 / c76;
            const double c352 = -1.5 * c351;
            const double c353 = c352 / c219;
            const double c354 = c79 * c353;
            const double c355 = 0.64 * c350;
            const double c356 = 2.87123400018819181593 * c75 * c351;
            const double c357 = c356 * c80;
            const double c358 =  - ( c355 / c81 - c357 / c226) ;
            const double c359 = c82 * c358;
            const double c360 = (c77 >= 1.01 ?  - 0.7 * c354 : (0.99 >= c77 ? c359 : 0.));
            const double c361 = 0.013376741772130049893 * 2. * c89;
            const double c362 =  - 0.25 * c361 / c242;
            const double c363 = c239 * c362;
            const double c364 =  - c88 * c363;
            const double c365 = 0.0285764 * c364 / c246;
            const double c366 = c98 * c365 - c349;
            const double c367 = c349 + c99 * c360 + c83 * c366;
            const double c368 =  - 1. / c76;
            const double c369 = -1.5 * c368;
            const double c370 = c369 / c219;
            const double c371 = c79 * c370;
            const double c372 = 2.87123400018819181593 * c75 * c368;
            const double c373 = c372 * c80;
            const double c374 =  - ( 0.64 / c81 - c373 / c226) ;
            const double c375 = c82 * c374;
            const double c376 = (c77 >= 1.01 ?  - 0.7 * c371 : (0.99 >= c77 ? c375 : 0.));
            const double c377 = c99 * c376;
            const double c378 = c1 * c377;
            if (rhoa >= eps)
                result.de_dra = c100 + c1 * c257;
            if (rhob >= eps)
                result.de_drb = c100 + c1 * c315;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c341;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c367;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c341;
            if (tau_a)
                result.de_dta = c378;
            if (tau_b)
                result.de_dtb = c378;


            if (n < 2)
                return result;

            // Second derivatives

            const double c379 = 2. * c1;
            const double c380 = c379 * c101;
            const double c381 = std::pow(c102, 2);
            const double c382 = (  - c380)  / c381;
            const double c383 = c379 * c104;
            const double c384 = c106 * c107 + c7 * ( c103 * c105 + c3 * c382 + c105 * c103 + c2 * (  - c383)  / c381)  + c107 * c106 + c4 * 2. * ( std::pow(c103, 2) + c5 * c382) ;
            const double c385 = 0.33333333333333333333 * ( c112 * -0.66666666666666666666 * std::pow(c10, -1.66666666666666666666) * c112 + c109 * (  - 2. * c9 * Pi * c110)  / std::pow(c111, 2)) ;
            const double c386 = 0.25 * c385;
            const double c387 = c386 / c116 - ( 2. * c117 * c115)  / std::pow(c116, 2);
            const double c388 = c113 * c117 + c14 * c385 + c117 * c113 + c11 * c387;
            const double c389 = 2. * ( std::pow(c115, 2) + c13 * c386) ;
            const double c390 = c24 * ( c114 * c125 + c19 * 0.0278125 * c385 + c125 * c114 + c12 * ( ( (  - 0.0337738 * ( 10.357 * c387 + 0.905775 * c385 + 0.220065 * c388 + 0.49671 * c389) )  / c122 - ( 2. * c17 * c120 * c121)  / std::pow(c122, 2))  / c124 - std::pow(c123, 2) / std::pow(c124, 2)) ) ;
            const double c391 = c135 * c126;
            const double c392 = std::pow(c21, -0.66666666666666666666);
            const double c393 = c379 * c129;
            const double c394 = (  - c393)  / c381;
            const double c395 = std::pow(c22, -0.66666666666666666666);
            const double c396 = c379 * c132;
            const double c397 = (  - c396)  / c381;
            const double c398 = 1.33333333333333333333 * ( c130 * 0.33333333333333333333 * c392 * c130 + c128 * c394)  + 1.33333333333333333333 * ( c133 * 0.33333333333333333333 * c395 * c133 + c131 * c397) ;
            const double c399 = 0.5 * c398;
            const double c400 = 0.0621814 * ( c137 * c143 + c31 * 0.053425 * c385 + c143 * c137 + c28 * ( ( (  - 0.0621814 * ( 7.5957 * c387 + 0.8969 * c385 + 0.40955 * c388 + 0.49294 * c389) )  / c140 - ( 2. * c29 * c138 * c139)  / std::pow(c140, 2))  / c142 - std::pow(c141, 2) / std::pow(c142, 2)) ) ;
            const double c401 = 4. * ( c103 * 3. * c6 * c103 + c145 * c382) ;
            const double c402 = c24 * ( c400 - 0.0310907 * ( c147 * c153 + c37 * 0.05137 * c385 + c153 * c147 + c34 * ( ( (  - 0.0310907 * ( 14.1189 * c387 + 1.549425 * c385 + 0.84155 * c388 + 0.62517 * c389) )  / c150 - ( 2. * c35 * c148 * c149)  / std::pow(c150, 2))  / c152 - std::pow(c151, 2) / std::pow(c152, 2)) ) ) ;
            const double c403 = c135 * c154;
            const double c404 = ( c108 * c136 + c25 * c384 + c136 * c108 + c8 * 0.0337738 * ( c126 * c135 + c390 + c391 + c20 * c399) )  / c27 - c400 + ( c146 * c156 + c39 * c401 + c156 * c146 + c33 * ( c154 * c135 + c402 + c403 + c38 * c399) )  / c26;
            const double c405 = std::pow(c21, -1.33333333333333333333);
            const double c406 = std::pow(c22, -1.33333333333333333333);
            const double c407 = 0.5 * 0.66666666666666666666 * ( c130 * -0.33333333333333333333 * c405 * c130 + c159 * c394)  + 0.5 * 0.66666666666666666666 * ( c133 * -0.33333333333333333333 * c406 * c133 + c161 * c397) ;
            const double c408 = 3. * ( c163 * 2. * c43 * c163 + c158 * c407) ;
            const double c409 = c166 * c157;
            const double c410 = std::pow(c168, 2);
            const double c411 = c169 * c170 + c165 * (  - ( c404 / c45 - c409 / c168 - ( ( c40 * 0.031090690869654895034 * c408 + c409)  / c168 - ( 2. * c45 * c166 * c167)  / c410) ) ) ;
            const double c412 = c182 * c189;
            const double c413 = std::pow(c54, -4);
            const double c414 = c163 * c177;
            const double c415 = c43 * 2. * ( ( 0.33333333333333333333 * c173 * -0.66666666666666666666 * std::pow(c50, -1.66666666666666666666) * c173)  / Pi / c175 - ( 2. * c176 * c174)  / std::pow(c175, 2)) ;
            const double c416 = 0.33333333333333333333 * ( c187 * -0.66666666666666666666 * std::pow(c58, -1.66666666666666666666) * c187 + c183 * (  - 2. * c57 * c184 * c185)  / std::pow(c186, 2)) ;
            const double c417 = c56 * 0.06672455060314922 * 0.1 * c416;
            const double c418 = c195 * c191;
            const double c419 = c63 * 0.1778 * c416;
            const double c420 = c194 * c192;
            const double c421 = std::pow(c197, 2);
            const double c422 = std::pow(c199, 2);
            const double c423 = std::pow(c203, 2);
            const double c424 = c404 + 0.031090690869654895034 * ( c164 * c204 + c69 * c408 + c204 * c164 + c44 * ( (  - ( c170 * c201 + c67 * c411 + c201 * c170 + c47 * ( c200 * c201 + c171 * (  - 0.25 * ( ( ( c412 + c60 * c48 * -2. * ( c180 * -3. * c413 * c180 + c172 * ( c179 + c1 * ( c414 + c52 * c407 + c177 * c163 + c415)  + c179) )  + c189 * c182 + c417)  / c64 - c418 / c197 - ( ( c61 * ( c192 * c194 + c419 + c420 + c62 * 0.031090690869654895034 * c411)  + c418)  / c197 - ( 2. * c64 * c195 * c196)  / c421) )  / c199 - std::pow(c198, 2) / c422) ) ) ) )  / c203 - std::pow(c202, 2) / c423) ) ;
            const double c425 =  - (  - 16. * c71 * c206)  / std::pow(c207, 2);
            const double c426 = c425 / c76;
            const double c427 = c214 * c208;
            const double c428 = c74 * 1.66666666666666666666 * 0.66666666666666666666 * std::pow(c1, -0.33333333333333333333);
            const double c429 = c212 * c210;
            const double c430 = c210 * c212 + c428 + c429 + c73 * ( 0.5 * 1.66666666666666666666 * ( c130 * c160 + c41 * c394)  + 0.5 * 1.66666666666666666666 * ( c133 * c162 + c42 * c397) ) ;
            const double c431 = std::pow(c216, 2);
            const double c432 =  - ( c426 - c427 / c216 - ( ( c72 * 2.87123400018819181593 * c430 + c427)  / c216 - ( 2. * c76 * c214 * c215)  / c431) ) ;
            const double c433 = std::pow(c219, 2);
            const double c434 = ( 0.64 * c425)  / c81;
            const double c435 = c224 * c222;
            const double c436 = std::pow(c226, 2);
            const double c437 = 0.0889 * ( c416 / c231 - ( 2. * c232 * c188)  / std::pow(c231, 2))  + 0.125541 * c416;
            const double c438 = std::pow(c242, 2);
            const double c439 = std::pow(c246, 2);
            const double c440 = c98 * ( 0.0285764 * ( (  - ( c238 * c244 + c92 * ( c237 * c238 + c230 * ( ( -0.0285764 * 0.0285764 * c437)  / c236 - ( 2. * c86 * c234 * c235)  / std::pow(c236, 2)) )  + c244 * c238 + c88 * ( c243 * c244 + c239 * (  - 0.25 * ( ( 0.013376741772130049893 * c48 * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(c1, -4.66666666666666666666))  / c242 - std::pow(c241, 2) / c438) ) ) ) )  / c246 - std::pow(c245, 2) / c439)  - ( ( -0.0285764 * c437)  / c248 - ( 2. * c85 * c233 * c247)  / std::pow(c248, 2)) ) ;
            const double c441 = c255 * c249;
            const double c442 = std::pow(c5, 6);
            const double c443 = 2. / c102;
            const double c444 = c443 - c380 / c381;
            const double c445 = c106 * c263 + c7 * ( c103 * c261 + c3 * c444 + c105 * c259 + c2 * (  - ( c443 + c383 / c381) ) )  + c107 * c262 + c4 * 2. * ( c103 * c259 + c5 * c444) ;
            const double c446 = c126 * c270 + c390;
            const double c447 = 0.33333333333333333333 * c392 * c266;
            const double c448 = 1.9999999999999998 / c102;
            const double c449 = c448 - c393 / c381;
            const double c450 = 0.33333333333333333333 * c395 * c268;
            const double c451 =  - ( c448 + c396 / c381) ;
            const double c452 = 1.33333333333333333333 * ( c130 * c447 + c128 * c449)  + 1.33333333333333333333 * ( c133 * c450 + c131 * c451) ;
            const double c453 = 0.5 * c452;
            const double c454 = 3. * c6 * c259;
            const double c455 = 4. * ( c103 * c454 + c145 * c444) ;
            const double c456 = c154 * c270 + c402;
            const double c457 = ( c108 * c271 + c25 * c445 + c136 * c264 + c8 * 0.0337738 * ( c446 + c391 + c20 * c453) )  / c27 - c400 + ( c146 * c273 + c39 * c455 + c156 * c272 + c33 * ( c456 + c403 + c38 * c453) )  / c26;
            const double c458 = 2. * c43 * c277;
            const double c459 = -0.33333333333333333333 * c405 * c266;
            const double c460 = -0.33333333333333333333 * c406 * c268;
            const double c461 = 0.5 * 0.66666666666666666666 * ( c130 * c459 + c159 * c449)  + 0.5 * 0.66666666666666666666 * ( c133 * c460 + c161 * c451) ;
            const double c462 = 3. * ( c163 * c458 + c158 * c461) ;
            const double c463 = 2. * c45 * c279;
            const double c464 = c169 * c282 + c165 * (  - ( c457 / c45 - ( c279 * c157)  / c168 - ( ( c40 * 0.031090690869654895034 * c462 + c166 * c274)  / c168 - ( c463 * c167)  / c410) ) ) ;
            const double c465 = -3. * c413 * c284;
            const double c466 = c177 * c277 + c415;
            const double c467 = c189 * c286 + c417;
            const double c468 = c192 * c288 + c419;
            const double c469 = 2. * c64 * c289;
            const double c470 = c457 + 0.031090690869654895034 * ( c164 * c295 + c69 * c462 + c204 * c278 + c44 * ( (  - ( c170 * c293 + c67 * c464 + c201 * c282 + c47 * ( c200 * c293 + c171 * (  - 0.25 * ( ( ( c412 + c60 * c48 * -2. * ( c180 * c465 + c172 * ( c179 + c1 * ( c414 + c52 * c461 + c466)  + c283) )  + c467)  / c64 - ( c289 * c191)  / c197 - ( ( c61 * ( c468 + c420 + c62 * 0.031090690869654895034 * c464)  + c195 * c287)  / c197 - ( c469 * c196)  / c421) )  / c199 - ( c291 * c198)  / c422) ) ) ) )  / c203 - ( c294 * c202)  / c423) ) ;
            const double c471 = c299 * c208;
            const double c472 = c426 - c471 / c216;
            const double c473 = c210 * c297 + c428;
            const double c474 = c473 + c429 + c73 * ( 0.5 * 1.66666666666666666666 * ( c130 * c275 + c41 * c449)  + 0.5 * 1.66666666666666666666 * ( c133 * c276 + c42 * c451) ) ;
            const double c475 = 2. * c76 * c299;
            const double c476 =  - ( c472 - ( ( c72 * 2.87123400018819181593 * c474 + c427)  / c216 - ( c475 * c215)  / c431) ) ;
            const double c477 = 2. * c78 * c301;
            const double c478 = c305 * c222;
            const double c479 = c434 - c478 / c226;
            const double c480 = 2. * c81 * c305;
            const double c481 = c249 * c313 + c440;
            const double c482 = 7. * c442 * c259;
            const double c483 = c189 * c55;
            const double c484 = 0.031090690869654895034 * ( c164 * c321 + c44 * ( (  - ( c170 * c319 + c47 * ( c200 * c319 + c171 * (  - 0.25 * ( ( ( c60 * c181 + c483)  / c64 - ( c195 * c316)  / c197)  / c199 - ( c317 * c198)  / c422) ) ) ) )  / c203 - ( c320 * c202)  / c423) ) ;
            const double c485 =  - -8. / c207;
            const double c486 = c485 / c76;
            const double c487 =  - ( c486 - ( c214 * c323)  / c216) ;
            const double c488 = 2. * c78 * c324;
            const double c489 = ( 0.64 * c485)  / c81 - ( c329 * c222)  / c226;
            const double c490 = 2. * c81 * c329;
            const double c491 = c98 * 0.0285764 * ( (  - ( c238 * c336 + c88 * ( c243 * c336 + c239 * (  - 0.25 * ( ( 0.013376741772130049893 * c240)  / c242 - ( c334 * c241)  / c438) ) ) ) )  / c246 - ( c337 * c245)  / c439) ;
            const double c492 = c340 + c1 * ( c484 + c229 * c339 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c220 * c327 + c79 * ( ( -1.5 * c487)  / c219 - ( c488 * c218)  / c433) )  : (0.99 >= c77 ? c227 * c332 + c82 * (  - ( c489 - ( ( c80 * 2.87123400018819181593 * ( c213 * c324 + c75 * c487)  + c224 * c328)  / c226 - ( c490 * c225)  / c436) ) )  : 0.)) + c256 * c333 + c83 * ( c491 + c255 * c338 - c484) ) ;
            const double c493 = c189 * c342;
            const double c494 = 0.031090690869654895034 * ( c164 * c348 + c44 * ( (  - ( c170 * c346 + c47 * ( c200 * c346 + c171 * (  - 0.25 * ( ( ( c60 * 2. * c181 + c493)  / c64 - ( c195 * c343)  / c197)  / c199 - ( c344 * c198)  / c422) ) ) ) )  / c203 - ( c347 * c202)  / c423) ) ;
            const double c495 =  - -16. / c207;
            const double c496 = c495 / c76;
            const double c497 =  - ( c496 - ( c214 * c350)  / c216) ;
            const double c498 = 2. * c78 * c351;
            const double c499 = ( 0.64 * c495)  / c81 - ( c356 * c222)  / c226;
            const double c500 = 2. * c81 * c356;
            const double c501 = c98 * 0.0285764 * ( (  - ( c238 * c363 + c88 * ( c243 * c363 + c239 * (  - 0.25 * ( ( 0.013376741772130049893 * 2. * c240)  / c242 - ( c361 * c241)  / c438) ) ) ) )  / c246 - ( c364 * c245)  / c439) ;
            const double c502 =  - (  - c214 / c216) ;
            const double c503 = 2. * c78 * c368;
            const double c504 = (  - c372 * c222)  / c226;
            const double c505 = 2. * c81 * c372;
            const double c506 = c377 + c1 * ( c99 * (c77 >= 1.01 ?  - 0.7 * ( c220 * c371 + c79 * ( ( -1.5 * c502)  / c219 - ( c503 * c218)  / c433) )  : (0.99 >= c77 ? c227 * c375 + c82 * (  - ( c504 - ( ( c80 * 2.87123400018819181593 * ( c213 * c368 + c75 * c502)  + 0.64 * c224)  / c226 - ( c505 * c225)  / c436) ) )  : 0.)) + c256 * c376) ;
            const double c507 = (  - c379 * c258)  / c381;
            const double c508 = c262 * c263 + c7 * ( c259 * c261 + c3 * c507 + c261 * c259 + c2 * (  - c379 * c260)  / c381)  + c263 * c262 + c4 * 2. * ( std::pow(c259, 2) + c5 * c507) ;
            const double c509 = (  - c379 * c265)  / c381;
            const double c510 = (  - c379 * c267)  / c381;
            const double c511 = 1.33333333333333333333 * ( c266 * c447 + c128 * c509)  + 1.33333333333333333333 * ( c268 * c450 + c131 * c510) ;
            const double c512 = 0.5 * c511;
            const double c513 = 4. * ( c259 * c454 + c145 * c507) ;
            const double c514 = ( c264 * c271 + c25 * c508 + c271 * c264 + c8 * 0.0337738 * ( c446 + c270 * c126 + c20 * c512) )  / c27 - c400 + ( c272 * c273 + c39 * c513 + c273 * c272 + c33 * ( c456 + c270 * c154 + c38 * c512) )  / c26;
            const double c515 = 0.5 * 0.66666666666666666666 * ( c266 * c459 + c159 * c509)  + 0.5 * 0.66666666666666666666 * ( c268 * c460 + c161 * c510) ;
            const double c516 = 3. * ( c277 * c458 + c158 * c515) ;
            const double c517 = c279 * c274;
            const double c518 = c281 * c282 + c165 * (  - ( c514 / c45 - c517 / c168 - ( ( c40 * 0.031090690869654895034 * c516 + c517)  / c168 - ( c463 * c280)  / c410) ) ) ;
            const double c519 = c289 * c287;
            const double c520 = c514 + 0.031090690869654895034 * ( c278 * c295 + c69 * c516 + c295 * c278 + c44 * ( (  - ( c282 * c293 + c67 * c518 + c293 * c282 + c47 * ( c292 * c293 + c171 * (  - 0.25 * ( ( ( c286 * c189 + c60 * c48 * -2. * ( c284 * c465 + c172 * ( c283 + c1 * ( c277 * c177 + c52 * c515 + c466)  + c283) )  + c467)  / c64 - c519 / c197 - ( ( c61 * ( c468 + c288 * c192 + c62 * 0.031090690869654895034 * c518)  + c519)  / c197 - ( c469 * c290)  / c421) )  / c199 - std::pow(c291, 2) / c422) ) ) ) )  / c203 - std::pow(c294, 2) / c423) ) ;
            const double c521 = c473 + c297 * c210 + c73 * ( 0.5 * 1.66666666666666666666 * ( c266 * c275 + c41 * c509)  + 0.5 * 1.66666666666666666666 * ( c268 * c276 + c42 * c510) ) ;
            const double c522 =  - ( c472 - ( ( c72 * 2.87123400018819181593 * c521 + c471)  / c216 - ( c475 * c300)  / c431) ) ;
            const double c523 = 0.031090690869654895034 * ( c278 * c321 + c44 * ( (  - ( c282 * c319 + c47 * ( c292 * c319 + c171 * (  - 0.25 * ( ( ( c60 * c285 + c483)  / c64 - ( c289 * c316)  / c197)  / c199 - ( c317 * c291)  / c422) ) ) ) )  / c203 - ( c320 * c294)  / c423) ) ;
            const double c524 =  - ( c486 - ( c299 * c323)  / c216) ;
            const double c525 = c340 + c1 * ( c523 + c309 * c339 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c303 * c327 + c79 * ( ( -1.5 * c524)  / c219 - ( c488 * c302)  / c433) )  : (0.99 >= c77 ? c307 * c332 + c82 * (  - ( c489 - ( ( c80 * 2.87123400018819181593 * ( c298 * c324 + c75 * c524)  + c305 * c328)  / c226 - ( c490 * c306)  / c436) ) )  : 0.)) + c314 * c333 + c83 * ( c491 + c313 * c338 - c523) ) ;
            const double c526 = 0.031090690869654895034 * ( c278 * c348 + c44 * ( (  - ( c282 * c346 + c47 * ( c292 * c346 + c171 * (  - 0.25 * ( ( ( c60 * 2. * c285 + c493)  / c64 - ( c289 * c343)  / c197)  / c199 - ( c344 * c291)  / c422) ) ) ) )  / c203 - ( c347 * c294)  / c423) ) ;
            const double c527 =  - ( c496 - ( c299 * c350)  / c216) ;
            const double c528 =  - (  - c299 / c216) ;
            const double c529 = c377 + c1 * ( c99 * (c77 >= 1.01 ?  - 0.7 * ( c303 * c371 + c79 * ( ( -1.5 * c528)  / c219 - ( c503 * c302)  / c433) )  : (0.99 >= c77 ? c307 * c375 + c82 * (  - ( c504 - ( ( c80 * 2.87123400018819181593 * ( c298 * c368 + c75 * c528)  + 0.64 * c305)  / c226 - ( c505 * c306)  / c436) ) )  : 0.)) + c314 * c376) ;
            const double c530 = 0.031090690869654895034 * c44 * ( (  - c47 * ( c318 * c319 + c171 * (  - 0.25 * (  - std::pow(c317, 2))  / c422) ) )  / c203 - std::pow(c320, 2) / c423) ;
            const double c531 = c329 * c328;
            const double c532 = c1 * ( c530 + c333 * c339 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c326 * c327 + c79 * (  - c488 * c325)  / c433)  : (0.99 >= c77 ? c331 * c332 + c82 * (  - ( (  - c531)  / c226 - ( c531 / c226 - ( c490 * c330)  / c436) ) )  : 0.)) + c339 * c333 + c83 * ( c98 * 0.0285764 * ( (  - c88 * ( c335 * c336 + c239 * (  - 0.25 * (  - std::pow(c334, 2))  / c438) ) )  / c246 - std::pow(c337, 2) / c439)  - c530) ) ;
            const double c533 = 0.031090690869654895034 * c44 * ( (  - c47 * ( c318 * c346 + c171 * (  - 0.25 * (  - c344 * c317)  / c422) ) )  / c203 - ( c347 * c320)  / c423) ;
            const double c534 = c356 * c328;
            const double c535 = c329 * c355;
            const double c536 = c1 * ( c99 * (c77 >= 1.01 ?  - 0.7 * ( c326 * c371 + c79 * (  - c503 * c325)  / c433)  : (0.99 >= c77 ? c331 * c375 + c82 * (  - ( (  - c372 * c328)  / c226 - ( ( 0.64 * c329)  / c226 - ( c505 * c330)  / c436) ) )  : 0.)) + c339 * c376) ;
            const double c537 = 0.031090690869654895034 * c44 * ( (  - c47 * ( c345 * c346 + c171 * (  - 0.25 * (  - std::pow(c344, 2))  / c422) ) )  / c203 - std::pow(c347, 2) / c423) ;
            const double c538 = c356 * c355;
            const double c539 = 0.031090690869654895034 * c44 * ( (  - c47 * ( c345 * c319 + c171 * (  - 0.25 * (  - c317 * c344)  / c422) ) )  / c203 - ( c320 * c347)  / c423) ;
            const double c540 = c1 * ( c99 * (c77 >= 1.01 ?  - 0.7 * ( c353 * c371 + c79 * (  - c503 * c352)  / c433)  : (0.99 >= c77 ? c358 * c375 + c82 * (  - ( (  - c372 * c355)  / c226 - ( ( 0.64 * c356)  / c226 - ( c505 * c357)  / c436) ) )  : 0.)) + c366 * c376) ;
            const double c541 = c1 * c99 * (c77 >= 1.01 ?  - 0.7 * ( c370 * c371 + c79 * (  - c503 * c369)  / c433)  : (0.99 >= c77 ? c374 * c375 + c82 * (  - ( ( -0.64 * c372)  / c226 - ( ( 0.64 * c372)  / c226 - ( c505 * c373)  / c436) ) )  : 0.));
            if (rhoa >= eps)
                result.d2e_drara = c257 + c257 + c1 * ( c424 + c229 * c256 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c220 * c221 + c79 * ( ( -1.5 * c432)  / c219 - ( 2. * c78 * c217 * c218)  / c433) )  : (0.99 >= c77 ? c227 * c228 + c82 * (  - ( c434 - c435 / c226 - ( ( c80 * 2.87123400018819181593 * ( c213 * c217 + c78 * c430 + c217 * c213 + c75 * c432)  + c435)  / c226 - ( 2. * c81 * c224 * c225)  / c436) ) )  : 0.)) + c256 * c229 + c83 * ( c249 * c255 + c440 + c441 + c94 * ( c252 * c254 + c97 * ( c251 * c108 + c8 * (  - ( 0.30709672045079264417 * c398)  / c26)  + c108 * c251 + c95 * c384)  + c254 * c252 + c96 * ( c401 + 8. * ( c103 * 7. * c442 * c103 + c253 * c382) ) )  - c424) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c315 + c257 + c1 * ( c470 + c229 * c314 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c220 * c304 + c79 * ( ( -1.5 * c476)  / c219 - ( c477 * c218)  / c433) )  : (0.99 >= c77 ? c227 * c308 + c82 * (  - ( c479 - ( ( c80 * 2.87123400018819181593 * ( c213 * c301 + c78 * c474 + c217 * c298 + c75 * c476)  + c435)  / c226 - ( c480 * c225)  / c436) ) )  : 0.)) + c256 * c309 + c83 * ( c481 + c441 + c94 * ( c252 * c312 + c97 * ( c251 * c264 + c8 * (  - ( 0.30709672045079264417 * c452)  / c26)  + c108 * c310 + c95 * c445)  + c254 * c311 + c96 * ( c455 + 8. * ( c103 * c482 + c253 * c444) ) )  - c470) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c492;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c367 + c1 * ( c494 + c229 * c366 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c220 * c354 + c79 * ( ( -1.5 * c497)  / c219 - ( c498 * c218)  / c433) )  : (0.99 >= c77 ? c227 * c359 + c82 * (  - ( c499 - ( ( c80 * 2.87123400018819181593 * ( c213 * c351 + c75 * c497)  + c224 * c355)  / c226 - ( c500 * c225)  / c436) ) )  : 0.)) + c256 * c360 + c83 * ( c501 + c255 * c365 - c494) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c492;
            if (rhoa >= eps && tau_a)
                result.d2e_drata = c506;
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = c506;
            if (rhob >= eps)
                result.d2e_drbrb = c315 + c315 + c1 * ( c520 + c309 * c314 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c303 * c304 + c79 * ( ( -1.5 * c522)  / c219 - ( c477 * c302)  / c433) )  : (0.99 >= c77 ? c307 * c308 + c82 * (  - ( c479 - ( ( c80 * 2.87123400018819181593 * ( c298 * c301 + c78 * c521 + c301 * c298 + c75 * c522)  + c478)  / c226 - ( c480 * c306)  / c436) ) )  : 0.)) + c314 * c309 + c83 * ( c481 + c313 * c249 + c94 * ( c311 * c312 + c97 * ( c310 * c264 + c8 * (  - ( 0.30709672045079264417 * c511)  / c26)  + c264 * c310 + c95 * c508)  + c312 * c311 + c96 * ( c513 + 8. * ( c259 * c482 + c253 * c507) ) )  - c520) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c525;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c367 + c1 * ( c526 + c309 * c366 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c303 * c354 + c79 * ( ( -1.5 * c527)  / c219 - ( c498 * c302)  / c433) )  : (0.99 >= c77 ? c307 * c359 + c82 * (  - ( c499 - ( ( c80 * 2.87123400018819181593 * ( c298 * c351 + c75 * c527)  + c305 * c355)  / c226 - ( c500 * c306)  / c436) ) )  : 0.)) + c314 * c360 + c83 * ( c501 + c313 * c365 - c526) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c525;
            if (rhob >= eps && tau_a)
                result.d2e_drbta = c529;
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = c529;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c532;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * ( c533 + c333 * c366 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c326 * c354 + c79 * (  - c498 * c325)  / c433)  : (0.99 >= c77 ? c331 * c359 + c82 * (  - ( (  - c534)  / c226 - ( c535 / c226 - ( c500 * c330)  / c436) ) )  : 0.)) + c339 * c360 + c83 * ( c98 * 0.0285764 * ( (  - c88 * ( c335 * c363 + c239 * (  - 0.25 * (  - c361 * c334)  / c438) ) )  / c246 - ( c364 * c337)  / c439)  - c533) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c532;
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = c536;
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = c536;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * ( c537 + c360 * c366 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c353 * c354 + c79 * (  - c498 * c352)  / c433)  : (0.99 >= c77 ? c358 * c359 + c82 * (  - ( (  - c538)  / c226 - ( c538 / c226 - ( c500 * c357)  / c436) ) )  : 0.)) + c366 * c360 + c83 * ( c98 * 0.0285764 * ( (  - c88 * ( c362 * c363 + c239 * (  - 0.25 * (  - std::pow(c361, 2))  / c438) ) )  / c246 - std::pow(c364, 2) / c439)  - c537) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * ( c539 + c360 * c339 + c99 * (c77 >= 1.01 ?  - 0.7 * ( c353 * c327 + c79 * (  - c488 * c352)  / c433)  : (0.99 >= c77 ? c358 * c332 + c82 * (  - ( (  - c535)  / c226 - ( c534 / c226 - ( c490 * c357)  / c436) ) )  : 0.)) + c366 * c333 + c83 * ( c98 * 0.0285764 * ( (  - c88 * ( c362 * c336 + c239 * (  - 0.25 * (  - c334 * c361)  / c438) ) )  / c246 - ( c337 * c364)  / c439)  - c539) ) ;
            if (std::abs(gammaab) >= eps_gamma && tau_a)
                result.d2e_dgabta = c540;
            if (std::abs(gammaab) >= eps_gamma && tau_b)
                result.d2e_dgabtb = c540;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c532;
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = c536;
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = c536;
            if (tau_a)
                result.d2e_dtata = c541;
            if (tau_a && tau_b)
                result.d2e_dtatb = c541;
            if (tau_b)
                result.d2e_dtbtb = c541;


            return result;
        }
    }
}

