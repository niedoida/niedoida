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
        XCFunctionalData r2scan_c_functional(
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
            const double c61 = 0.25 * c56 * c60;
            const double c62 = 0.1778 * c59 + 1.;
            const double c63 = 0.031090690869654895034 * c47;
            const double c64 = c62 * c63;
            const double c65 = std::pow(c1, -2.66666666666666666666);
            const double c66 = c48 * c65;
            const double c67 = 0.026121172985233599567 * c66;
            const double c68 = std::exp( - 58.88045974722154299212 * std::pow(c67, 2));
            const double c69 = 1. - ( 0.30709672045079264417 * c23)  / c26;
            const double c70 = c69 * c8;
            const double c71 = c33 + std::pow(c5, 8) + 1.;
            const double c72 = c70 * c71;
            const double c73 = std::sqrt(c59);
            const double c74 = 2. * c73;
            const double c75 = -0.0285764 * ( 0.0889 / c74 + 0.125541) ;
            const double c76 =  - c72 * c75;
            const double c77 = 0.0889 * c73 + 0.125541 * c59 + 1.;
            const double c78 = std::pow(c77, 2);
            const double c79 = c59 * c73;
            const double c80 = std::pow(c58, 0.66666666666666666666);
            const double c81 = 0.0337738 * ( 10.357 * c73 + 3.6231 * c59 + 0.88026 * c79 + 0.49671 * c80) ;
            const double c82 = 1. / c81;
            const double c83 = 0.11125 * c59 + 1.;
            const double c84 = c59 / c74 + c73;
            const double c85 = 0.0337738 * ( 10.357 / c74 + 0.88026 * c84 + 0.99342 * c59 + 3.6231) ;
            const double c86 = c83 * c85;
            const double c87 = std::pow(c81, 2);
            const double c88 = c82 + 1.;
            const double c89 = c87 * c88;
            const double c90 = 0.11125 * std::log1p(c82) - c86 / c89;
            const double c91 = 0.0337738 * c90 * c24;
            const double c92 = 0.0621814 * ( 7.5957 * c73 + 3.5876 * c59 + 1.6382 * c79 + 0.49294 * c80) ;
            const double c93 = 1. / c92;
            const double c94 = 0.21370 * c59 + 1.;
            const double c95 = 0.0621814 * ( 7.5957 / c74 + 1.6382 * c84 + 0.98588 * c59 + 3.5876) ;
            const double c96 = c94 * c95;
            const double c97 = std::pow(c92, 2);
            const double c98 = c93 + 1.;
            const double c99 = c97 * c98;
            const double c100 = 0.0621814 * ( 0.2137 * std::log1p(c93) - c96 / c99) ;
            const double c101 = 0.0310907 * ( 14.1189 * c73 + 6.1977 * c59 + 3.3662 * c79 + 0.62517 * c80) ;
            const double c102 = 1. / c101;
            const double c103 = 0.20548 * c59 + 1.;
            const double c104 = 0.0310907 * ( 14.1189 / c74 + 3.3662 * c84 + 1.25034 * c59 + 6.1977) ;
            const double c105 = c103 * c104;
            const double c106 = std::pow(c101, 2);
            const double c107 = c102 + 1.;
            const double c108 = c106 * c107;
            const double c109 = c100 - 0.0310907 * ( 0.20548 * std::log1p(c102) - c105 / c108) ;
            const double c110 = c109 * c24;
            const double c111 = c76 / c78 - ( ( c8 * c91)  / c27 - c100 + ( c33 * c110)  / c26) ;
            const double c112 = -0.0285764 * c72;
            const double c113 = -0.026348234603304741851 * ( 20. * c59 * c111 - 0.045 * ( c112 / c77 - c40) ) ;
            const double c114 = 0.026121172985233599567 * c66 * c113;
            const double c115 = c68 * c114;
            const double c116 = 0.5 * std::pow(c21, 1.66666666666666666666) + 0.5 * std::pow(c22, 1.66666666666666666666);
            const double c117 = c116 * c45;
            const double c118 = c117 * c47;
            const double c119 = 4. * ( c61 / c64 - c115 / c118) ;
            const double c120 =  - 0.25 * std::log1p(c119);
            const double c121 = std::expm1(c120);
            const double c122 =  - c47 * c121;
            const double c123 = std::log1p(c122);
            const double c124 = c40 + 0.031090690869654895034 * c44 * c123;
            const double c125 = 8. * c1;
            const double c126 = taua + taub - c48 / c125;
            const double c127 = std::pow(c1, 1.66666666666666666666);
            const double c128 = 0.001 * c48;
            const double c129 = 2.87123400018819181593 * c127 * c116 + c128 / c125;
            const double c130 = std::pow(c129, -1);
            const double c131 = c126 * c130;
            const double c132 = 0.64 * c131;
            const double c133 = 1. - c131;
            const double c134 = std::exp( - c132 / c133);
            const double c135 = std::exp(1.5 / c133);
            const double c136 = (0 >= c131 ? c134 : (2.5 >= c131 ? horner(c131, 1., -0.64, -0.4352, -1.535685604548788751, 3.06156025217470934, -1.915710236205970866, 0.516884468372196746, -0.051848879792146469) :  - 0.7 * c135));
            const double c137 = 0.0285764 * c77;
            const double c138 = 0.0285764 / c137;
            const double c139 = std::expm1(c138);
            const double c140 = 0.013376741772130049893 * c66;
            const double c141 =  - 0.25 * std::log1p(c140);
            const double c142 = std::expm1(c141);
            const double c143 =  - c139 * c142;
            const double c144 = 0.0285764 * std::log1p(c143) - 0.0285764 / c77;
            const double c145 = c144 * c72 - c124;
            const double c146 = c124 + c136 * c145;
            result.e = c1 * c146;


            if (n < 1)
                return result;

            // First derivatives

            const double c147 = 2. * rhob;
            const double c148 = std::pow(c1, 2);
            const double c149 = c147 / c148;
            const double c150 = -2. * rhob;
            const double c151 = c150 / c148;
            const double c152 = c3 * c149 + c2 * c151;
            const double c153 = 2. * c5 * c149;
            const double c154 = c7 * c152 + c4 * c153;
            const double c155 = std::pow(c10, -0.66666666666666666666);
            const double c156 = -48. * Pi;
            const double c157 = std::pow(c9, 2);
            const double c158 = c156 / c157;
            const double c159 = 0.33333333333333333333 * c155 * c158;
            const double c160 = 0.0278125 * c159;
            const double c161 = 0.25 * c159;
            const double c162 = 2. * c14;
            const double c163 = c161 / c162;
            const double c164 = c14 * c159 + c11 * c163;
            const double c165 = 2. * c13 * c161;
            const double c166 = 0.0337738 * ( 10.357 * c163 + 0.905775 * c159 + 0.220065 * c164 + 0.49671 * c165) ;
            const double c167 =  - c166;
            const double c168 = std::pow(c17, 2);
            const double c169 = c167 / c168;
            const double c170 = c18 + 1.;
            const double c171 = c169 / c170;
            const double c172 = c19 * c160 + c12 * c171;
            const double c173 = c24 * c172;
            const double c174 = std::pow(c21, 0.33333333333333333333);
            const double c175 = 1.9999999999999998 * rhob;
            const double c176 = c175 / c148;
            const double c177 = std::pow(c22, 0.33333333333333333333);
            const double c178 = -1.9999999999999998 * rhob;
            const double c179 = c178 / c148;
            const double c180 = 1.33333333333333333333 * c174 * c176 + 1.33333333333333333333 * c177 * c179;
            const double c181 = 0.5 * c180;
            const double c182 = 0.0337738 * ( c173 + c20 * c181) ;
            const double c183 = 0.053425 * c159;
            const double c184 = 0.0621814 * ( 7.5957 * c163 + 0.8969 * c159 + 0.40955 * c164 + 0.49294 * c165) ;
            const double c185 =  - c184;
            const double c186 = std::pow(c29, 2);
            const double c187 = c185 / c186;
            const double c188 = c30 + 1.;
            const double c189 = c187 / c188;
            const double c190 = 0.0621814 * ( c31 * c183 + c28 * c189) ;
            const double c191 = std::pow(c5, 3);
            const double c192 = 4. * c191 * c149;
            const double c193 = 0.05137 * c159;
            const double c194 = 0.0310907 * ( 14.1189 * c163 + 1.549425 * c159 + 0.84155 * c164 + 0.62517 * c165) ;
            const double c195 =  - c194;
            const double c196 = std::pow(c35, 2);
            const double c197 = c195 / c196;
            const double c198 = c36 + 1.;
            const double c199 = c197 / c198;
            const double c200 = c190 - 0.0310907 * ( c37 * c193 + c34 * c199) ;
            const double c201 = c24 * c200;
            const double c202 = c201 + c38 * c181;
            const double c203 = ( c25 * c154 + c8 * c182)  / c27 - c190 + ( c39 * c192 + c33 * c202)  / c26;
            const double c204 = std::pow(c43, 2);
            const double c205 = std::pow(c21, -0.33333333333333333333);
            const double c206 = 0.66666666666666666666 * c205 * c176;
            const double c207 = std::pow(c22, -0.33333333333333333333);
            const double c208 = 0.66666666666666666666 * c207 * c179;
            const double c209 = 0.5 * c206 + 0.5 * c208;
            const double c210 = 3. * c204 * c209;
            const double c211 = std::exp(c46);
            const double c212 = 0.031090690869654895034 * c210;
            const double c213 = c212 * c40;
            const double c214 = std::pow(c45, 2);
            const double c215 =  - ( c203 / c45 - c213 / c214) ;
            const double c216 = c211 * c215;
            const double c217 = std::exp(c120);
            const double c218 = std::pow(c54, -3);
            const double c219 = 3. * c49;
            const double c220 = ( 0.33333333333333333333 * std::pow(c50, -0.66666666666666666666) * c219)  / Pi;
            const double c221 = 2. * c51;
            const double c222 = c220 / c221;
            const double c223 = 2. * c222;
            const double c224 = c43 * c223;
            const double c225 = c52 * c209 + c224;
            const double c226 = c1 * c225 + c53;
            const double c227 = -2. * c218 * c226;
            const double c228 = c48 * c227;
            const double c229 = std::pow(c58, -0.66666666666666666666);
            const double c230 = 4. * Pi;
            const double c231 = -3. * c230;
            const double c232 = std::pow(c57, 2);
            const double c233 = c231 / c232;
            const double c234 = 0.33333333333333333333 * c229 * c233;
            const double c235 = 0.06672455060314922 * 0.1 * c234;
            const double c236 = c56 * c235;
            const double c237 = 0.25 * ( c60 * c228 + c236) ;
            const double c238 = 0.1778 * c234;
            const double c239 = c63 * c238;
            const double c240 = 0.031090690869654895034 * c216;
            const double c241 = c239 + c62 * c240;
            const double c242 = c241 * c61;
            const double c243 = std::pow(c64, 2);
            const double c244 = -2.66666666666666666666 * std::pow(c1, -3.66666666666666666666);
            const double c245 = c48 * c244;
            const double c246 = 0.026121172985233599567 * c245;
            const double c247 =  - 58.88045974722154299212 * 2. * c67 * c246;
            const double c248 = c68 * c247;
            const double c249 = c114 * c248;
            const double c250 = c113 * c245;
            const double c251 = c111 * c234;
            const double c252 =  - ( 0.30709672045079264417 * c180)  / c26;
            const double c253 = c8 * c252 + c69 * c154;
            const double c254 = std::pow(c5, 7);
            const double c255 = c192 + 8. * c254 * c149;
            const double c256 = c71 * c253 + c70 * c255;
            const double c257 = c234 / c74;
            const double c258 = 2. * c257;
            const double c259 = -0.0889 * c258;
            const double c260 = std::pow(c74, 2);
            const double c261 = -0.0285764 * c259 / c260;
            const double c262 = c72 * c261;
            const double c263 =  - ( c75 * c256 + c262) ;
            const double c264 = 0.0889 * c257 + 0.125541 * c234;
            const double c265 = 2. * c77 * c264;
            const double c266 = c265 * c76;
            const double c267 = std::pow(c78, 2);
            const double c268 = c266 / c267;
            const double c269 = c73 * c234 + c59 * c257;
            const double c270 = std::pow(c58, -0.33333333333333333333);
            const double c271 = 0.66666666666666666666 * c270 * c233;
            const double c272 = 0.0337738 * ( 10.357 * c257 + 3.6231 * c234 + 0.88026 * c269 + 0.49671 * c271) ;
            const double c273 =  - c272;
            const double c274 = c273 / c87;
            const double c275 = 0.11125 * c234;
            const double c276 = -10.357 * c258;
            const double c277 = c258 * c59;
            const double c278 = c257 - c277 / c260 + c257;
            const double c279 = 0.0337738 * ( c276 / c260 + 0.88026 * c278 + 0.99342 * c234) ;
            const double c280 = c85 * c275 + c83 * c279;
            const double c281 = 2. * c81 * c272;
            const double c282 = c88 * c281 + c87 * c274;
            const double c283 = c282 * c86;
            const double c284 = std::pow(c89, 2);
            const double c285 = 0.11125 * c274 / c88 - ( c280 / c89 - c283 / c284) ;
            const double c286 = c24 * c285;
            const double c287 = 0.0337738 * ( c286 + c90 * c181) ;
            const double c288 = 0.0621814 * ( 7.5957 * c257 + 3.5876 * c234 + 1.6382 * c269 + 0.49294 * c271) ;
            const double c289 =  - c288;
            const double c290 = c289 / c97;
            const double c291 = 0.2137 * c234;
            const double c292 = -7.5957 * c258;
            const double c293 = 0.0621814 * ( c292 / c260 + 1.6382 * c278 + 0.98588 * c234) ;
            const double c294 = c95 * c291 + c94 * c293;
            const double c295 = 2. * c92 * c288;
            const double c296 = c98 * c295 + c97 * c290;
            const double c297 = c296 * c96;
            const double c298 = std::pow(c99, 2);
            const double c299 = 0.0621814 * ( 0.2137 * c290 / c98 - ( c294 / c99 - c297 / c298) ) ;
            const double c300 = 0.0310907 * ( 14.1189 * c257 + 6.1977 * c234 + 3.3662 * c269 + 0.62517 * c271) ;
            const double c301 =  - c300;
            const double c302 = c301 / c106;
            const double c303 = 0.20548 * c234;
            const double c304 = -14.1189 * c258;
            const double c305 = 0.0310907 * ( c304 / c260 + 3.3662 * c278 + 1.25034 * c234) ;
            const double c306 = c104 * c303 + c103 * c305;
            const double c307 = 2. * c101 * c300;
            const double c308 = c107 * c307 + c106 * c302;
            const double c309 = c308 * c105;
            const double c310 = std::pow(c108, 2);
            const double c311 = c299 - 0.0310907 * ( 0.20548 * c302 / c107 - ( c306 / c108 - c309 / c310) ) ;
            const double c312 = c24 * c311;
            const double c313 = c312 + c109 * c181;
            const double c314 = c263 / c78 - c268 - ( ( c91 * c154 + c8 * c287)  / c27 - c299 + ( c110 * c192 + c33 * c313)  / c26) ;
            const double c315 = -0.0285764 * c256;
            const double c316 = c264 * c112;
            const double c317 = c316 / c78;
            const double c318 = -0.026348234603304741851 * ( 20. * ( c251 + c59 * c314)  - 0.045 * ( c315 / c77 - c317 - c203) ) ;
            const double c319 = 0.026121172985233599567 * ( c250 + c66 * c318) ;
            const double c320 = c249 + c68 * c319;
            const double c321 = 0.5 * 1.66666666666666666666 * c41 * c176 + 0.5 * 1.66666666666666666666 * c42 * c179;
            const double c322 = c45 * c321 + c116 * c212;
            const double c323 = c47 * c322 + c117 * c216;
            const double c324 = c323 * c115;
            const double c325 = std::pow(c118, 2);
            const double c326 = 4. * ( c237 / c64 - c242 / c243 - ( c320 / c118 - c324 / c325) ) ;
            const double c327 = c119 + 1.;
            const double c328 =  - 0.25 * c326 / c327;
            const double c329 = c217 * c328;
            const double c330 =  - ( c121 * c216 + c47 * c329) ;
            const double c331 = c122 + 1.;
            const double c332 = c330 / c331;
            const double c333 = c203 + 0.031090690869654895034 * ( c123 * c210 + c44 * c332) ;
            const double c334 = -8. * c48;
            const double c335 = std::pow(c125, 2);
            const double c336 =  - c334 / c335;
            const double c337 = c130 * c336;
            const double c338 = std::pow(c129, -2);
            const double c339 = 1.66666666666666666666 * std::pow(c1, 0.66666666666666666666);
            const double c340 = c116 * c339;
            const double c341 = -8. * c128;
            const double c342 = c341 / c335;
            const double c343 = 2.87123400018819181593 * ( c340 + c127 * c321)  + c342;
            const double c344 =  - c338 * c343;
            const double c345 = c337 + c126 * c344;
            const double c346 = 0.64 * c345;
            const double c347 =  - c345;
            const double c348 = c347 * c132;
            const double c349 = std::pow(c133, 2);
            const double c350 =  - ( c346 / c133 - c348 / c349) ;
            const double c351 = c134 * c350;
            const double c352 = horner(c131, -0.64, -0.8704, -4.607056813646366253, 12.24624100869883736, -9.57855118102985433, 3.101306810233180476, -0.362942158545025283);
            const double c353 = -1.5 * c347;
            const double c354 = c353 / c349;
            const double c355 = c135 * c354;
            const double c356 = (0 >= c131 ? c351 : (2.5 >= c131 ? c352 * c345 :  - 0.7 * c355));
            const double c357 = std::exp(c138);
            const double c358 = 0.0285764 * c264;
            const double c359 = -0.0285764 * c358;
            const double c360 = std::pow(c137, 2);
            const double c361 = c359 / c360;
            const double c362 = c357 * c361;
            const double c363 = std::exp(c141);
            const double c364 = 0.013376741772130049893 * c245;
            const double c365 = c140 + 1.;
            const double c366 =  - 0.25 * c364 / c365;
            const double c367 = c363 * c366;
            const double c368 =  - ( c142 * c362 + c139 * c367) ;
            const double c369 = c143 + 1.;
            const double c370 = -0.0285764 * c264;
            const double c371 = 0.0285764 * c368 / c369 - c370 / c78;
            const double c372 = c72 * c371;
            const double c373 = c372 + c144 * c256 - c333;
            const double c374 = c333 + c145 * c356 + c136 * c373;
            const double c375 = -2. * rhoa;
            const double c376 = c375 / c148;
            const double c377 = 2. * rhoa;
            const double c378 = c377 / c148;
            const double c379 = c3 * c376 + c2 * c378;
            const double c380 = 2. * c5 * c376;
            const double c381 = c7 * c379 + c4 * c380;
            const double c382 = -1.9999999999999998 * rhoa;
            const double c383 = c382 / c148;
            const double c384 = 1.9999999999999998 * rhoa;
            const double c385 = c384 / c148;
            const double c386 = 1.33333333333333333333 * c174 * c383 + 1.33333333333333333333 * c177 * c385;
            const double c387 = 0.5 * c386;
            const double c388 = 0.0337738 * ( c173 + c20 * c387) ;
            const double c389 = 4. * c191 * c376;
            const double c390 = c201 + c38 * c387;
            const double c391 = ( c25 * c381 + c8 * c388)  / c27 - c190 + ( c39 * c389 + c33 * c390)  / c26;
            const double c392 = 0.66666666666666666666 * c205 * c383;
            const double c393 = 0.66666666666666666666 * c207 * c385;
            const double c394 = 0.5 * c392 + 0.5 * c393;
            const double c395 = 3. * c204 * c394;
            const double c396 = 0.031090690869654895034 * c395;
            const double c397 = c396 * c40;
            const double c398 =  - ( c391 / c45 - c397 / c214) ;
            const double c399 = c211 * c398;
            const double c400 = c52 * c394 + c224;
            const double c401 = c1 * c400 + c53;
            const double c402 = -2. * c218 * c401;
            const double c403 = c48 * c402;
            const double c404 = 0.25 * ( c60 * c403 + c236) ;
            const double c405 = 0.031090690869654895034 * c399;
            const double c406 = c239 + c62 * c405;
            const double c407 = c406 * c61;
            const double c408 =  - ( 0.30709672045079264417 * c386)  / c26;
            const double c409 = c8 * c408 + c69 * c381;
            const double c410 = c389 + 8. * c254 * c376;
            const double c411 = c71 * c409 + c70 * c410;
            const double c412 =  - ( c75 * c411 + c262) ;
            const double c413 = 0.0337738 * ( c286 + c90 * c387) ;
            const double c414 = c312 + c109 * c387;
            const double c415 = c412 / c78 - c268 - ( ( c91 * c381 + c8 * c413)  / c27 - c299 + ( c110 * c389 + c33 * c414)  / c26) ;
            const double c416 = -0.0285764 * c411;
            const double c417 = -0.026348234603304741851 * ( 20. * ( c251 + c59 * c415)  - 0.045 * ( c416 / c77 - c317 - c391) ) ;
            const double c418 = 0.026121172985233599567 * ( c250 + c66 * c417) ;
            const double c419 = c249 + c68 * c418;
            const double c420 = 0.5 * 1.66666666666666666666 * c41 * c383 + 0.5 * 1.66666666666666666666 * c42 * c385;
            const double c421 = c45 * c420 + c116 * c396;
            const double c422 = c47 * c421 + c117 * c399;
            const double c423 = c422 * c115;
            const double c424 = 4. * ( c404 / c64 - c407 / c243 - ( c419 / c118 - c423 / c325) ) ;
            const double c425 =  - 0.25 * c424 / c327;
            const double c426 = c217 * c425;
            const double c427 =  - ( c121 * c399 + c47 * c426) ;
            const double c428 = c427 / c331;
            const double c429 = c391 + 0.031090690869654895034 * ( c123 * c395 + c44 * c428) ;
            const double c430 = 2.87123400018819181593 * ( c340 + c127 * c420)  + c342;
            const double c431 =  - c338 * c430;
            const double c432 = c337 + c126 * c431;
            const double c433 = 0.64 * c432;
            const double c434 =  - c432;
            const double c435 = c434 * c132;
            const double c436 =  - ( c433 / c133 - c435 / c349) ;
            const double c437 = c134 * c436;
            const double c438 = -1.5 * c434;
            const double c439 = c438 / c349;
            const double c440 = c135 * c439;
            const double c441 = (0 >= c131 ? c437 : (2.5 >= c131 ? c352 * c432 :  - 0.7 * c440));
            const double c442 = c372 + c144 * c411 - c429;
            const double c443 = c429 + c145 * c441 + c136 * c442;
            const double c444 = 0.25 * c60 * c55;
            const double c445 = 0.026121172985233599567 * c65;
            const double c446 =  - 58.88045974722154299212 * 2. * c67 * c445;
            const double c447 = c68 * c446;
            const double c448 = 0.026121172985233599567 * c113 * c65;
            const double c449 = c114 * c447 + c68 * c448;
            const double c450 = 4. * ( c444 / c64 - c449 / c118) ;
            const double c451 =  - 0.25 * c450 / c327;
            const double c452 = c217 * c451;
            const double c453 =  - c47 * c452;
            const double c454 = c453 / c331;
            const double c455 = 0.031090690869654895034 * c44 * c454;
            const double c456 =  - 1. / c125;
            const double c457 = 0.001 / c125;
            const double c458 =  - c338 * c457;
            const double c459 = c130 * c456 + c126 * c458;
            const double c460 = 0.64 * c459;
            const double c461 =  - c459;
            const double c462 = c461 * c132;
            const double c463 =  - ( c460 / c133 - c462 / c349) ;
            const double c464 = c134 * c463;
            const double c465 = -1.5 * c461;
            const double c466 = c465 / c349;
            const double c467 = c135 * c466;
            const double c468 = (0 >= c131 ? c464 : (2.5 >= c131 ? c352 * c459 :  - 0.7 * c467));
            const double c469 = 0.013376741772130049893 * c65;
            const double c470 =  - 0.25 * c469 / c365;
            const double c471 = c363 * c470;
            const double c472 =  - c139 * c471;
            const double c473 = 0.0285764 * c472 / c369;
            const double c474 = c72 * c473 - c455;
            const double c475 = c455 + c145 * c468 + c136 * c474;
            const double c476 = c1 * c475;
            const double c477 = 2. * c55;
            const double c478 = 0.25 * c60 * c477;
            const double c479 = 2. * c65;
            const double c480 = 0.026121172985233599567 * c479;
            const double c481 =  - 58.88045974722154299212 * 2. * c67 * c480;
            const double c482 = c68 * c481;
            const double c483 = 0.026121172985233599567 * c113 * c479;
            const double c484 = c114 * c482 + c68 * c483;
            const double c485 = 4. * ( c478 / c64 - c484 / c118) ;
            const double c486 =  - 0.25 * c485 / c327;
            const double c487 = c217 * c486;
            const double c488 =  - c47 * c487;
            const double c489 = c488 / c331;
            const double c490 = 0.031090690869654895034 * c44 * c489;
            const double c491 =  - 2. / c125;
            const double c492 = 0.002 / c125;
            const double c493 =  - c338 * c492;
            const double c494 = c130 * c491 + c126 * c493;
            const double c495 = 0.64 * c494;
            const double c496 =  - c494;
            const double c497 = c496 * c132;
            const double c498 =  - ( c495 / c133 - c497 / c349) ;
            const double c499 = c134 * c498;
            const double c500 = -1.5 * c496;
            const double c501 = c500 / c349;
            const double c502 = c135 * c501;
            const double c503 = (0 >= c131 ? c499 : (2.5 >= c131 ? c352 * c494 :  - 0.7 * c502));
            const double c504 = 0.013376741772130049893 * c479;
            const double c505 =  - 0.25 * c504 / c365;
            const double c506 = c363 * c505;
            const double c507 =  - c139 * c506;
            const double c508 = 0.0285764 * c507 / c369;
            const double c509 = c72 * c508 - c490;
            const double c510 = c490 + c145 * c503 + c136 * c509;
            const double c511 = 0.64 * c130;
            const double c512 =  - c130;
            const double c513 = c512 * c132;
            const double c514 =  - ( c511 / c133 - c513 / c349) ;
            const double c515 = c134 * c514;
            const double c516 = -1.5 * c512;
            const double c517 = c516 / c349;
            const double c518 = c135 * c517;
            const double c519 = (0 >= c131 ? c515 : (2.5 >= c131 ? c352 * c130 :  - 0.7 * c518));
            const double c520 = c145 * c519;
            const double c521 = c1 * c520;
            if (rhoa >= eps)
                result.de_dra = c146 + c1 * c374;
            if (rhob >= eps)
                result.de_drb = c146 + c1 * c443;
            if (gammaaa >= eps_gamma)
                result.de_dgaa = c476;
            if (std::abs(gammaab) >= eps_gamma)
                result.de_dgab = c1 * c510;
            if (gammabb >= eps_gamma)
                result.de_dgbb = c476;
            if (tau_a)
                result.de_dta = c521;
            if (tau_b)
                result.de_dtb = c521;


            if (n < 2)
                return result;

            // Second derivatives

            const double c522 = 2. * c1;
            const double c523 = c522 * c147;
            const double c524 = std::pow(c148, 2);
            const double c525 = (  - c523)  / c524;
            const double c526 = c522 * c150;
            const double c527 = c152 * c153 + c7 * ( c149 * c151 + c3 * c525 + c151 * c149 + c2 * (  - c526)  / c524)  + c153 * c152 + c4 * 2. * ( std::pow(c149, 2) + c5 * c525) ;
            const double c528 = 0.33333333333333333333 * ( c158 * -0.66666666666666666666 * std::pow(c10, -1.66666666666666666666) * c158 + c155 * (  - 2. * c9 * Pi * c156)  / std::pow(c157, 2)) ;
            const double c529 = 0.25 * c528;
            const double c530 = c529 / c162 - ( 2. * c163 * c161)  / std::pow(c162, 2);
            const double c531 = c159 * c163 + c14 * c528 + c163 * c159 + c11 * c530;
            const double c532 = 2. * ( std::pow(c161, 2) + c13 * c529) ;
            const double c533 = c24 * ( c160 * c171 + c19 * 0.0278125 * c528 + c171 * c160 + c12 * ( ( (  - 0.0337738 * ( 10.357 * c530 + 0.905775 * c528 + 0.220065 * c531 + 0.49671 * c532) )  / c168 - ( 2. * c17 * c166 * c167)  / std::pow(c168, 2))  / c170 - std::pow(c169, 2) / std::pow(c170, 2)) ) ;
            const double c534 = c181 * c172;
            const double c535 = std::pow(c21, -0.66666666666666666666);
            const double c536 = c522 * c175;
            const double c537 = (  - c536)  / c524;
            const double c538 = std::pow(c22, -0.66666666666666666666);
            const double c539 = c522 * c178;
            const double c540 = (  - c539)  / c524;
            const double c541 = 1.33333333333333333333 * ( c176 * 0.33333333333333333333 * c535 * c176 + c174 * c537)  + 1.33333333333333333333 * ( c179 * 0.33333333333333333333 * c538 * c179 + c177 * c540) ;
            const double c542 = 0.5 * c541;
            const double c543 = 0.0621814 * ( c183 * c189 + c31 * 0.053425 * c528 + c189 * c183 + c28 * ( ( (  - 0.0621814 * ( 7.5957 * c530 + 0.8969 * c528 + 0.40955 * c531 + 0.49294 * c532) )  / c186 - ( 2. * c29 * c184 * c185)  / std::pow(c186, 2))  / c188 - std::pow(c187, 2) / std::pow(c188, 2)) ) ;
            const double c544 = 4. * ( c149 * 3. * c6 * c149 + c191 * c525) ;
            const double c545 = c24 * ( c543 - 0.0310907 * ( c193 * c199 + c37 * 0.05137 * c528 + c199 * c193 + c34 * ( ( (  - 0.0310907 * ( 14.1189 * c530 + 1.549425 * c528 + 0.84155 * c531 + 0.62517 * c532) )  / c196 - ( 2. * c35 * c194 * c195)  / std::pow(c196, 2))  / c198 - std::pow(c197, 2) / std::pow(c198, 2)) ) ) ;
            const double c546 = c181 * c200;
            const double c547 = ( c154 * c182 + c25 * c527 + c182 * c154 + c8 * 0.0337738 * ( c172 * c181 + c533 + c534 + c20 * c542) )  / c27 - c543 + ( c192 * c202 + c39 * c544 + c202 * c192 + c33 * ( c200 * c181 + c545 + c546 + c38 * c542) )  / c26;
            const double c548 = std::pow(c21, -1.33333333333333333333);
            const double c549 = std::pow(c22, -1.33333333333333333333);
            const double c550 = 0.5 * 0.66666666666666666666 * ( c176 * -0.33333333333333333333 * c548 * c176 + c205 * c537)  + 0.5 * 0.66666666666666666666 * ( c179 * -0.33333333333333333333 * c549 * c179 + c207 * c540) ;
            const double c551 = 3. * ( c209 * 2. * c43 * c209 + c204 * c550) ;
            const double c552 = c212 * c203;
            const double c553 = 0.031090690869654895034 * c551;
            const double c554 = std::pow(c214, 2);
            const double c555 = c215 * c216 + c211 * (  - ( c547 / c45 - c552 / c214 - ( ( c40 * c553 + c552)  / c214 - ( 2. * c45 * c212 * c213)  / c554) ) ) ;
            const double c556 = c228 * c235;
            const double c557 = std::pow(c54, -4);
            const double c558 = c209 * c223;
            const double c559 = c43 * 2. * ( ( 0.33333333333333333333 * c219 * -0.66666666666666666666 * std::pow(c50, -1.66666666666666666666) * c219)  / Pi / c221 - ( 2. * c222 * c220)  / std::pow(c221, 2)) ;
            const double c560 = (  - 2. * c57 * c230 * c231)  / std::pow(c232, 2);
            const double c561 = 0.33333333333333333333 * ( c233 * -0.66666666666666666666 * std::pow(c58, -1.66666666666666666666) * c233 + c229 * c560) ;
            const double c562 = c56 * 0.06672455060314922 * 0.1 * c561;
            const double c563 = c241 * c237;
            const double c564 = c63 * 0.1778 * c561;
            const double c565 = c240 * c238;
            const double c566 = std::pow(c243, 2);
            const double c567 = c48 * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(c1, -4.66666666666666666666);
            const double c568 = c114 * ( c247 * c248 + c68 * (  - 58.88045974722154299212 * 2. * ( std::pow(c246, 2) + c67 * 0.026121172985233599567 * c567) ) ) ;
            const double c569 = c319 * c248;
            const double c570 = c113 * c567;
            const double c571 = c318 * c245;
            const double c572 = c111 * c561;
            const double c573 = c314 * c234;
            const double c574 = c256 * c261;
            const double c575 = std::pow(c5, 6);
            const double c576 = c253 * c255 + c71 * ( c252 * c154 + c8 * (  - ( 0.30709672045079264417 * c541)  / c26)  + c154 * c252 + c69 * c527)  + c255 * c253 + c70 * ( c544 + 8. * ( c149 * 7. * c575 * c149 + c254 * c525) ) ;
            const double c577 = c258 * c234;
            const double c578 = c561 / c74 - c577 / c260;
            const double c579 = 2. * c578;
            const double c580 = 2. * c74 * c258;
            const double c581 = std::pow(c260, 2);
            const double c582 = c72 * -0.0285764 * ( ( -0.0889 * c579)  / c260 - ( c580 * c259)  / c581) ;
            const double c583 = c265 * c263;
            const double c584 = c583 / c267;
            const double c585 = 0.0889 * c578 + 0.125541 * c561;
            const double c586 = c76 * 2. * ( std::pow(c264, 2) + c77 * c585) ;
            const double c587 = ( 2. * c78 * c265 * c266)  / std::pow(c267, 2);
            const double c588 = c234 * c257 + c73 * c561 + c257 * c234 + c59 * c578;
            const double c589 = 0.66666666666666666666 * ( c233 * -0.33333333333333333333 * std::pow(c58, -1.33333333333333333333) * c233 + c270 * c560) ;
            const double c590 = 0.0337738 * ( 10.357 * c578 + 3.6231 * c561 + 0.88026 * c588 + 0.49671 * c589) ;
            const double c591 = (  - c590)  / c87 - ( c281 * c273)  / std::pow(c87, 2);
            const double c592 = c578 - ( ( c59 * c579 + c577)  / c260 - ( c580 * c277)  / c581)  + c578;
            const double c593 = c282 * c280;
            const double c594 = c24 * ( 0.11125 * ( c591 / c88 - std::pow(c274, 2) / std::pow(c88, 2))  - ( ( c275 * c279 + c85 * 0.11125 * c561 + c279 * c275 + c83 * 0.0337738 * ( ( -10.357 * c579)  / c260 - ( c580 * c276)  / c581 + 0.88026 * c592 + 0.99342 * c561) )  / c89 - c593 / c284 - ( ( c86 * ( c281 * c274 + c88 * 2. * ( std::pow(c272, 2) + c81 * c590)  + c274 * c281 + c87 * c591)  + c593)  / c284 - ( 2. * c89 * c282 * c283)  / std::pow(c284, 2)) ) ) ;
            const double c595 = c181 * c285;
            const double c596 = 0.0621814 * ( 7.5957 * c578 + 3.5876 * c561 + 1.6382 * c588 + 0.49294 * c589) ;
            const double c597 = (  - c596)  / c97 - ( c295 * c289)  / std::pow(c97, 2);
            const double c598 = c296 * c294;
            const double c599 = 0.0621814 * ( 0.2137 * ( c597 / c98 - std::pow(c290, 2) / std::pow(c98, 2))  - ( ( c291 * c293 + c95 * 0.2137 * c561 + c293 * c291 + c94 * 0.0621814 * ( ( -7.5957 * c579)  / c260 - ( c580 * c292)  / c581 + 1.6382 * c592 + 0.98588 * c561) )  / c99 - c598 / c298 - ( ( c96 * ( c295 * c290 + c98 * 2. * ( std::pow(c288, 2) + c92 * c596)  + c290 * c295 + c97 * c597)  + c598)  / c298 - ( 2. * c99 * c296 * c297)  / std::pow(c298, 2)) ) ) ;
            const double c600 = 0.0310907 * ( 14.1189 * c578 + 6.1977 * c561 + 3.3662 * c588 + 0.62517 * c589) ;
            const double c601 = (  - c600)  / c106 - ( c307 * c301)  / std::pow(c106, 2);
            const double c602 = c308 * c306;
            const double c603 = c24 * ( c599 - 0.0310907 * ( 0.20548 * ( c601 / c107 - std::pow(c302, 2) / std::pow(c107, 2))  - ( ( c303 * c305 + c104 * 0.20548 * c561 + c305 * c303 + c103 * 0.0310907 * ( ( -14.1189 * c579)  / c260 - ( c580 * c304)  / c581 + 3.3662 * c592 + 1.25034 * c561) )  / c108 - c602 / c310 - ( ( c105 * ( c307 * c302 + c107 * 2. * ( std::pow(c300, 2) + c101 * c600)  + c302 * c307 + c106 * c601)  + c602)  / c310 - ( 2. * c108 * c308 * c309)  / std::pow(c310, 2)) ) ) ) ;
            const double c604 = c181 * c311;
            const double c605 = c264 * c315;
            const double c606 = c605 / c78;
            const double c607 = c112 * c585;
            const double c608 = ( c265 * c316)  / c267;
            const double c609 = c323 * c320;
            const double c610 = 0.5 * 1.66666666666666666666 * ( c176 * c206 + c41 * c537)  + 0.5 * 1.66666666666666666666 * ( c179 * c208 + c42 * c540) ;
            const double c611 = std::pow(c325, 2);
            const double c612 = std::pow(c327, 2);
            const double c613 = std::pow(c331, 2);
            const double c614 = c547 + 0.031090690869654895034 * ( c210 * c332 + c123 * c551 + c332 * c210 + c44 * ( (  - ( c216 * c329 + c121 * c555 + c329 * c216 + c47 * ( c328 * c329 + c217 * (  - 0.25 * ( ( 4. * ( ( 0.25 * ( c556 + c60 * c48 * -2. * ( c226 * -3. * c557 * c226 + c218 * ( c225 + c1 * ( c558 + c52 * c550 + c223 * c209 + c559)  + c225) )  + c235 * c228 + c562) )  / c64 - c563 / c243 - ( ( c61 * ( c238 * c240 + c564 + c565 + c62 * 0.031090690869654895034 * c555)  + c563)  / c243 - ( 2. * c64 * c241 * c242)  / c566)  - ( ( c248 * c319 + c568 + c569 + c68 * 0.026121172985233599567 * ( c245 * c318 + c570 + c571 + c66 * -0.026348234603304741851 * ( 20. * ( c234 * c314 + c572 + c573 + c59 * ( (  - ( c574 + c75 * c576 + c261 * c256 + c582) )  / c78 - c584 - ( ( c586 + c583)  / c267 - c587)  - ( ( c154 * c287 + c91 * c527 + c287 * c154 + c8 * 0.0337738 * ( c285 * c181 + c594 + c595 + c90 * c542) )  / c27 - c599 + ( c192 * c313 + c110 * c544 + c313 * c192 + c33 * ( c311 * c181 + c603 + c604 + c109 * c542) )  / c26) ) )  - 0.045 * ( ( -0.0285764 * c576)  / c77 - c606 - ( ( c607 + c605)  / c78 - c608)  - c547) ) ) )  / c118 - c609 / c325 - ( ( c115 * ( c322 * c216 + c47 * ( c321 * c212 + c45 * c610 + c212 * c321 + c116 * c553)  + c216 * c322 + c117 * c555)  + c609)  / c325 - ( 2. * c118 * c323 * c324)  / c611) ) ) )  / c327 - std::pow(c326, 2) / c612) ) ) ) )  / c331 - std::pow(c330, 2) / c613) ) ;
            const double c615 = 16. * c125;
            const double c616 = std::pow(c335, 2);
            const double c617 = c130 * (  - (  - c615 * c334)  / c616) ;
            const double c618 = c344 * c336;
            const double c619 = std::pow(c129, -3);
            const double c620 = c116 * 1.66666666666666666666 * 0.66666666666666666666 * std::pow(c1, -0.33333333333333333333);
            const double c621 = c321 * c339;
            const double c622 = (  - c615 * c341)  / c616;
            const double c623 = c336 * c344 + c617 + c618 + c126 * (  - ( c343 * -2. * c619 * c343 + c338 * ( 2.87123400018819181593 * ( c339 * c321 + c620 + c621 + c127 * c610)  + c622) ) ) ;
            const double c624 = c347 * c346;
            const double c625 =  - c623;
            const double c626 = 2. * c133 * c347;
            const double c627 = std::pow(c349, 2);
            const double c628 = horner(c131, -0.8704, -9.214113627292732506, 36.73872302609651208, -38.31420472411941732, 15.50653405116590238, -2.177652951270151698);
            const double c629 = std::pow(c365, 2);
            const double c630 = std::pow(c369, 2);
            const double c631 = c72 * ( 0.0285764 * ( (  - ( c362 * c367 + c142 * ( c361 * c362 + c357 * ( ( -0.0285764 * 0.0285764 * c585)  / c360 - ( 2. * c137 * c358 * c359)  / std::pow(c360, 2)) )  + c367 * c362 + c139 * ( c366 * c367 + c363 * (  - 0.25 * ( ( 0.013376741772130049893 * c567)  / c365 - std::pow(c364, 2) / c629) ) ) ) )  / c369 - std::pow(c368, 2) / c630)  - ( ( -0.0285764 * c585)  / c78 - ( c265 * c370)  / c267) ) ;
            const double c632 = c256 * c371;
            const double c633 = 2. / c148;
            const double c634 = c633 - c523 / c524;
            const double c635 = c152 * c380 + c7 * ( c149 * c378 + c3 * c634 + c151 * c376 + c2 * (  - ( c633 + c526 / c524) ) )  + c153 * c379 + c4 * 2. * ( c149 * c376 + c5 * c634) ;
            const double c636 = c172 * c387 + c533;
            const double c637 = 0.33333333333333333333 * c535 * c383;
            const double c638 = 1.9999999999999998 / c148;
            const double c639 = c638 - c536 / c524;
            const double c640 = 0.33333333333333333333 * c538 * c385;
            const double c641 =  - ( c638 + c539 / c524) ;
            const double c642 = 1.33333333333333333333 * ( c176 * c637 + c174 * c639)  + 1.33333333333333333333 * ( c179 * c640 + c177 * c641) ;
            const double c643 = 0.5 * c642;
            const double c644 = 3. * c6 * c376;
            const double c645 = 4. * ( c149 * c644 + c191 * c634) ;
            const double c646 = c200 * c387 + c545;
            const double c647 = ( c154 * c388 + c25 * c635 + c182 * c381 + c8 * 0.0337738 * ( c636 + c534 + c20 * c643) )  / c27 - c543 + ( c192 * c390 + c39 * c645 + c202 * c389 + c33 * ( c646 + c546 + c38 * c643) )  / c26;
            const double c648 = 2. * c43 * c394;
            const double c649 = -0.33333333333333333333 * c548 * c383;
            const double c650 = -0.33333333333333333333 * c549 * c385;
            const double c651 = 0.5 * 0.66666666666666666666 * ( c176 * c649 + c205 * c639)  + 0.5 * 0.66666666666666666666 * ( c179 * c650 + c207 * c641) ;
            const double c652 = 3. * ( c209 * c648 + c204 * c651) ;
            const double c653 = 0.031090690869654895034 * c652;
            const double c654 = 2. * c45 * c396;
            const double c655 = c215 * c399 + c211 * (  - ( c647 / c45 - ( c396 * c203)  / c214 - ( ( c40 * c653 + c212 * c391)  / c214 - ( c654 * c213)  / c554) ) ) ;
            const double c656 = -3. * c557 * c401;
            const double c657 = c223 * c394 + c559;
            const double c658 = c235 * c403 + c562;
            const double c659 = c238 * c405 + c564;
            const double c660 = 2. * c64 * c406;
            const double c661 = c248 * c418 + c568;
            const double c662 = c245 * c417 + c570;
            const double c663 = c234 * c415 + c572;
            const double c664 = 7. * c575 * c376;
            const double c665 = c253 * c410 + c71 * ( c252 * c381 + c8 * (  - ( 0.30709672045079264417 * c642)  / c26)  + c154 * c408 + c69 * c635)  + c255 * c409 + c70 * ( c645 + 8. * ( c149 * c664 + c254 * c634) ) ;
            const double c666 = c261 * c411 + c582;
            const double c667 = c265 * c412;
            const double c668 = ( c586 + c667)  / c267 - c587;
            const double c669 = c285 * c387 + c594;
            const double c670 = c311 * c387 + c603;
            const double c671 = c264 * c416;
            const double c672 = ( c607 + c671)  / c78 - c608;
            const double c673 = 0.5 * 1.66666666666666666666 * ( c176 * c392 + c41 * c639)  + 0.5 * 1.66666666666666666666 * ( c179 * c393 + c42 * c641) ;
            const double c674 = 2. * c118 * c422;
            const double c675 = c647 + 0.031090690869654895034 * ( c210 * c428 + c123 * c652 + c332 * c395 + c44 * ( (  - ( c216 * c426 + c121 * c655 + c329 * c399 + c47 * ( c328 * c426 + c217 * (  - 0.25 * ( ( 4. * ( ( 0.25 * ( c556 + c60 * c48 * -2. * ( c226 * c656 + c218 * ( c225 + c1 * ( c558 + c52 * c651 + c657)  + c400) )  + c658) )  / c64 - ( c406 * c237)  / c243 - ( ( c61 * ( c659 + c565 + c62 * 0.031090690869654895034 * c655)  + c241 * c404)  / c243 - ( c660 * c242)  / c566)  - ( ( c661 + c569 + c68 * 0.026121172985233599567 * ( c662 + c571 + c66 * -0.026348234603304741851 * ( 20. * ( c663 + c573 + c59 * ( (  - ( c574 + c75 * c665 + c666) )  / c78 - c584 - c668 - ( ( c154 * c413 + c91 * c635 + c287 * c381 + c8 * 0.0337738 * ( c669 + c595 + c90 * c643) )  / c27 - c599 + ( c192 * c414 + c110 * c645 + c313 * c389 + c33 * ( c670 + c604 + c109 * c643) )  / c26) ) )  - 0.045 * ( ( -0.0285764 * c665)  / c77 - c606 - c672 - c647) ) ) )  / c118 - ( c422 * c320)  / c325 - ( ( c115 * ( c322 * c399 + c47 * ( c321 * c396 + c45 * c673 + c212 * c420 + c116 * c653)  + c216 * c421 + c117 * c655)  + c323 * c419)  / c325 - ( c674 * c324)  / c611) ) ) )  / c327 - ( c424 * c326)  / c612) ) ) ) )  / c331 - ( c427 * c330)  / c613) ) ;
            const double c676 = c336 * c431 + c617;
            const double c677 = -2. * c619 * c430;
            const double c678 = c339 * c420 + c620;
            const double c679 = c676 + c618 + c126 * (  - ( c343 * c677 + c338 * ( 2.87123400018819181593 * ( c678 + c621 + c127 * c673)  + c622) ) ) ;
            const double c680 =  - c679;
            const double c681 = 2. * c133 * c434;
            const double c682 = c628 * c432;
            const double c683 = c371 * c411 + c631;
            const double c684 = c235 * c55;
            const double c685 = c248 * c448 + c114 * ( c247 * c447 + c68 * (  - 58.88045974722154299212 * 2. * ( c246 * c445 + c67 * 0.026121172985233599567 * c244) ) ) ;
            const double c686 = c113 * c244;
            const double c687 = 0.031090690869654895034 * ( c210 * c454 + c44 * ( (  - ( c216 * c452 + c47 * ( c328 * c452 + c217 * (  - 0.25 * ( ( 4. * ( ( 0.25 * ( c60 * c227 + c684) )  / c64 - ( c241 * c444)  / c243 - ( ( c685 + c319 * c447 + c68 * 0.026121172985233599567 * ( c686 + c318 * c65) )  / c118 - ( c323 * c449)  / c325) ) )  / c327 - ( c450 * c326)  / c612) ) ) ) )  / c331 - ( c453 * c330)  / c613) ) ;
            const double c688 = c336 * c458 + c130 * (  - -8. / c335) ;
            const double c689 = -2. * c619 * c457;
            const double c690 = c338 * -0.008 / c335;
            const double c691 = c688 + c344 * c456 + c126 * (  - ( c343 * c689 + c690) ) ;
            const double c692 =  - c691;
            const double c693 = 2. * c133 * c461;
            const double c694 = c628 * c459;
            const double c695 = c72 * 0.0285764 * ( (  - ( c362 * c471 + c139 * ( c366 * c471 + c363 * (  - 0.25 * ( ( 0.013376741772130049893 * c244)  / c365 - ( c469 * c364)  / c629) ) ) ) )  / c369 - ( c472 * c368)  / c630) ;
            const double c696 = c475 + c1 * ( c687 + c356 * c474 + c145 * (0 >= c131 ? c350 * c464 + c134 * (  - ( ( 0.64 * c691)  / c133 - ( c461 * c346)  / c349 - ( ( c132 * c692 + c347 * c460)  / c349 - ( c693 * c348)  / c627) ) )  : (2.5 >= c131 ? c345 * c694 + c352 * c691 :  - 0.7 * ( c354 * c467 + c135 * ( ( -1.5 * c692)  / c349 - ( c693 * c353)  / c627) ) )) + c373 * c468 + c136 * ( c695 + c256 * c473 - c687) ) ;
            const double c697 = c235 * c477;
            const double c698 = 2. * c244;
            const double c699 = c248 * c483 + c114 * ( c247 * c482 + c68 * (  - 58.88045974722154299212 * 2. * ( c246 * c480 + c67 * 0.026121172985233599567 * c698) ) ) ;
            const double c700 = c113 * c698;
            const double c701 = 0.031090690869654895034 * ( c210 * c489 + c44 * ( (  - ( c216 * c487 + c47 * ( c328 * c487 + c217 * (  - 0.25 * ( ( 4. * ( ( 0.25 * ( c60 * 2. * c227 + c697) )  / c64 - ( c241 * c478)  / c243 - ( ( c699 + c319 * c482 + c68 * 0.026121172985233599567 * ( c700 + c318 * c479) )  / c118 - ( c323 * c484)  / c325) ) )  / c327 - ( c485 * c326)  / c612) ) ) ) )  / c331 - ( c488 * c330)  / c613) ) ;
            const double c702 = c336 * c493 + c130 * (  - -16. / c335) ;
            const double c703 = -2. * c619 * c492;
            const double c704 = c338 * -0.016 / c335;
            const double c705 = c702 + c344 * c491 + c126 * (  - ( c343 * c703 + c704) ) ;
            const double c706 =  - c705;
            const double c707 = 2. * c133 * c496;
            const double c708 = c628 * c494;
            const double c709 = c72 * 0.0285764 * ( (  - ( c362 * c506 + c139 * ( c366 * c506 + c363 * (  - 0.25 * ( ( 0.013376741772130049893 * c698)  / c365 - ( c504 * c364)  / c629) ) ) ) )  / c369 - ( c507 * c368)  / c630) ;
            const double c710 =  - c344;
            const double c711 = 2. * c133 * c512;
            const double c712 = c628 * c130;
            const double c713 = c520 + c1 * ( c145 * (0 >= c131 ? c350 * c515 + c134 * (  - ( ( 0.64 * c344)  / c133 - ( c512 * c346)  / c349 - ( ( c132 * c710 + c347 * c511)  / c349 - ( c711 * c348)  / c627) ) )  : (2.5 >= c131 ? c345 * c712 + c352 * c344 :  - 0.7 * ( c354 * c518 + c135 * ( ( -1.5 * c710)  / c349 - ( c711 * c353)  / c627) ) )) + c373 * c519) ;
            const double c714 = (  - c522 * c375)  / c524;
            const double c715 = c379 * c380 + c7 * ( c376 * c378 + c3 * c714 + c378 * c376 + c2 * (  - c522 * c377)  / c524)  + c380 * c379 + c4 * 2. * ( std::pow(c376, 2) + c5 * c714) ;
            const double c716 = (  - c522 * c382)  / c524;
            const double c717 = (  - c522 * c384)  / c524;
            const double c718 = 1.33333333333333333333 * ( c383 * c637 + c174 * c716)  + 1.33333333333333333333 * ( c385 * c640 + c177 * c717) ;
            const double c719 = 0.5 * c718;
            const double c720 = 4. * ( c376 * c644 + c191 * c714) ;
            const double c721 = ( c381 * c388 + c25 * c715 + c388 * c381 + c8 * 0.0337738 * ( c636 + c387 * c172 + c20 * c719) )  / c27 - c543 + ( c389 * c390 + c39 * c720 + c390 * c389 + c33 * ( c646 + c387 * c200 + c38 * c719) )  / c26;
            const double c722 = 0.5 * 0.66666666666666666666 * ( c383 * c649 + c205 * c716)  + 0.5 * 0.66666666666666666666 * ( c385 * c650 + c207 * c717) ;
            const double c723 = 3. * ( c394 * c648 + c204 * c722) ;
            const double c724 = c396 * c391;
            const double c725 = 0.031090690869654895034 * c723;
            const double c726 = c398 * c399 + c211 * (  - ( c721 / c45 - c724 / c214 - ( ( c40 * c725 + c724)  / c214 - ( c654 * c397)  / c554) ) ) ;
            const double c727 = c406 * c404;
            const double c728 = c409 * c410 + c71 * ( c408 * c381 + c8 * (  - ( 0.30709672045079264417 * c718)  / c26)  + c381 * c408 + c69 * c715)  + c410 * c409 + c70 * ( c720 + 8. * ( c376 * c664 + c254 * c714) ) ;
            const double c729 = c422 * c419;
            const double c730 = 0.5 * 1.66666666666666666666 * ( c383 * c392 + c41 * c716)  + 0.5 * 1.66666666666666666666 * ( c385 * c393 + c42 * c717) ;
            const double c731 = c721 + 0.031090690869654895034 * ( c395 * c428 + c123 * c723 + c428 * c395 + c44 * ( (  - ( c399 * c426 + c121 * c726 + c426 * c399 + c47 * ( c425 * c426 + c217 * (  - 0.25 * ( ( 4. * ( ( 0.25 * ( c403 * c235 + c60 * c48 * -2. * ( c401 * c656 + c218 * ( c400 + c1 * ( c394 * c223 + c52 * c722 + c657)  + c400) )  + c658) )  / c64 - c727 / c243 - ( ( c61 * ( c659 + c405 * c238 + c62 * 0.031090690869654895034 * c726)  + c727)  / c243 - ( c660 * c407)  / c566)  - ( ( c661 + c418 * c248 + c68 * 0.026121172985233599567 * ( c662 + c417 * c245 + c66 * -0.026348234603304741851 * ( 20. * ( c663 + c415 * c234 + c59 * ( (  - ( c411 * c261 + c75 * c728 + c666) )  / c78 - c667 / c267 - c668 - ( ( c381 * c413 + c91 * c715 + c413 * c381 + c8 * 0.0337738 * ( c669 + c387 * c285 + c90 * c719) )  / c27 - c599 + ( c389 * c414 + c110 * c720 + c414 * c389 + c33 * ( c670 + c387 * c311 + c109 * c719) )  / c26) ) )  - 0.045 * ( ( -0.0285764 * c728)  / c77 - c671 / c78 - c672 - c721) ) ) )  / c118 - c729 / c325 - ( ( c115 * ( c421 * c399 + c47 * ( c420 * c396 + c45 * c730 + c396 * c420 + c116 * c725)  + c399 * c421 + c117 * c726)  + c729)  / c325 - ( c674 * c423)  / c611) ) ) )  / c327 - std::pow(c424, 2) / c612) ) ) ) )  / c331 - std::pow(c427, 2) / c613) ) ;
            const double c732 = c676 + c431 * c336 + c126 * (  - ( c430 * c677 + c338 * ( 2.87123400018819181593 * ( c678 + c420 * c339 + c127 * c730)  + c622) ) ) ;
            const double c733 = c434 * c433;
            const double c734 =  - c732;
            const double c735 = 0.031090690869654895034 * ( c395 * c454 + c44 * ( (  - ( c399 * c452 + c47 * ( c425 * c452 + c217 * (  - 0.25 * ( ( 4. * ( ( 0.25 * ( c60 * c402 + c684) )  / c64 - ( c406 * c444)  / c243 - ( ( c685 + c418 * c447 + c68 * 0.026121172985233599567 * ( c686 + c417 * c65) )  / c118 - ( c422 * c449)  / c325) ) )  / c327 - ( c450 * c424)  / c612) ) ) ) )  / c331 - ( c453 * c427)  / c613) ) ;
            const double c736 = c688 + c431 * c456 + c126 * (  - ( c430 * c689 + c690) ) ;
            const double c737 =  - c736;
            const double c738 = c475 + c1 * ( c735 + c441 * c474 + c145 * (0 >= c131 ? c436 * c464 + c134 * (  - ( ( 0.64 * c736)  / c133 - ( c461 * c433)  / c349 - ( ( c132 * c737 + c434 * c460)  / c349 - ( c693 * c435)  / c627) ) )  : (2.5 >= c131 ? c432 * c694 + c352 * c736 :  - 0.7 * ( c439 * c467 + c135 * ( ( -1.5 * c737)  / c349 - ( c693 * c438)  / c627) ) )) + c442 * c468 + c136 * ( c695 + c411 * c473 - c735) ) ;
            const double c739 = 0.031090690869654895034 * ( c395 * c489 + c44 * ( (  - ( c399 * c487 + c47 * ( c425 * c487 + c217 * (  - 0.25 * ( ( 4. * ( ( 0.25 * ( c60 * 2. * c402 + c697) )  / c64 - ( c406 * c478)  / c243 - ( ( c699 + c418 * c482 + c68 * 0.026121172985233599567 * ( c700 + c417 * c479) )  / c118 - ( c422 * c484)  / c325) ) )  / c327 - ( c485 * c424)  / c612) ) ) ) )  / c331 - ( c488 * c427)  / c613) ) ;
            const double c740 = c702 + c431 * c491 + c126 * (  - ( c430 * c703 + c704) ) ;
            const double c741 =  - c740;
            const double c742 =  - c431;
            const double c743 = c520 + c1 * ( c145 * (0 >= c131 ? c436 * c515 + c134 * (  - ( ( 0.64 * c431)  / c133 - ( c512 * c433)  / c349 - ( ( c132 * c742 + c434 * c511)  / c349 - ( c711 * c435)  / c627) ) )  : (2.5 >= c131 ? c432 * c712 + c352 * c431 :  - 0.7 * ( c439 * c518 + c135 * ( ( -1.5 * c742)  / c349 - ( c711 * c438)  / c627) ) )) + c442 * c519) ;
            const double c744 = 0.031090690869654895034 * c44 * ( (  - c47 * ( c451 * c452 + c217 * (  - 0.25 * ( ( 4. * (  - ( c447 * c448 + c114 * ( c446 * c447 + c68 * (  - 58.88045974722154299212 * 2. * std::pow(c445, 2)) )  + c448 * c447)  / c118) )  / c327 - std::pow(c450, 2) / c612) ) ) )  / c331 - std::pow(c453, 2) / c613) ;
            const double c745 = c456 * c458 + c458 * c456 + c126 * (  - c457 * c689) ;
            const double c746 = c461 * c460;
            const double c747 =  - c745;
            const double c748 = c1 * ( c744 + c468 * c474 + c145 * (0 >= c131 ? c463 * c464 + c134 * (  - ( ( 0.64 * c745)  / c133 - c746 / c349 - ( ( c132 * c747 + c746)  / c349 - ( c693 * c462)  / c627) ) )  : (2.5 >= c131 ? c459 * c694 + c352 * c745 :  - 0.7 * ( c466 * c467 + c135 * ( ( -1.5 * c747)  / c349 - ( c693 * c465)  / c627) ) )) + c474 * c468 + c136 * ( c72 * 0.0285764 * ( (  - c139 * ( c470 * c471 + c363 * (  - 0.25 * (  - std::pow(c469, 2))  / c629) ) )  / c369 - std::pow(c472, 2) / c630)  - c744) ) ;
            const double c749 = 0.031090690869654895034 * c44 * ( (  - c47 * ( c451 * c487 + c217 * (  - 0.25 * ( ( 4. * (  - ( c447 * c483 + c114 * ( c446 * c482 + c68 * (  - 58.88045974722154299212 * 2. * c445 * c480) )  + c448 * c482)  / c118) )  / c327 - ( c485 * c450)  / c612) ) ) )  / c331 - ( c488 * c453)  / c613) ;
            const double c750 = c456 * c493 + c458 * c491 + c126 * (  - c457 * c703) ;
            const double c751 = c496 * c460;
            const double c752 =  - c750;
            const double c753 = c461 * c495;
            const double c754 =  - c458;
            const double c755 = c1 * ( c145 * (0 >= c131 ? c463 * c515 + c134 * (  - ( ( 0.64 * c458)  / c133 - ( c512 * c460)  / c349 - ( ( c132 * c754 + c461 * c511)  / c349 - ( c711 * c462)  / c627) ) )  : (2.5 >= c131 ? c459 * c712 + c352 * c458 :  - 0.7 * ( c466 * c518 + c135 * ( ( -1.5 * c754)  / c349 - ( c711 * c465)  / c627) ) )) + c474 * c519) ;
            const double c756 = 0.031090690869654895034 * c44 * ( (  - c47 * ( c486 * c487 + c217 * (  - 0.25 * ( ( 4. * (  - ( c482 * c483 + c114 * ( c481 * c482 + c68 * (  - 58.88045974722154299212 * 2. * std::pow(c480, 2)) )  + c483 * c482)  / c118) )  / c327 - std::pow(c485, 2) / c612) ) ) )  / c331 - std::pow(c488, 2) / c613) ;
            const double c757 = c491 * c493 + c493 * c491 + c126 * (  - c492 * c703) ;
            const double c758 = c496 * c495;
            const double c759 =  - c757;
            const double c760 = 0.031090690869654895034 * c44 * ( (  - c47 * ( c486 * c452 + c217 * (  - 0.25 * ( ( 4. * (  - ( c482 * c448 + c114 * ( c481 * c447 + c68 * (  - 58.88045974722154299212 * 2. * c480 * c445) )  + c483 * c447)  / c118) )  / c327 - ( c450 * c485)  / c612) ) ) )  / c331 - ( c453 * c488)  / c613) ;
            const double c761 = c491 * c458 + c493 * c456 + c126 * (  - c492 * c689) ;
            const double c762 =  - c761;
            const double c763 =  - c493;
            const double c764 = c1 * ( c145 * (0 >= c131 ? c498 * c515 + c134 * (  - ( ( 0.64 * c493)  / c133 - ( c512 * c495)  / c349 - ( ( c132 * c763 + c496 * c511)  / c349 - ( c711 * c497)  / c627) ) )  : (2.5 >= c131 ? c494 * c712 + c352 * c493 :  - 0.7 * ( c501 * c518 + c135 * ( ( -1.5 * c763)  / c349 - ( c711 * c500)  / c627) ) )) + c509 * c519) ;
            const double c765 = c512 * c511;
            const double c766 = c1 * c145 * (0 >= c131 ? c514 * c515 + c134 * (  - ( (  - c765)  / c349 - ( c765 / c349 - ( c711 * c513)  / c627) ) )  : (2.5 >= c131 ? c130 * c712 :  - 0.7 * ( c517 * c518 + c135 * (  - c711 * c516)  / c627) ));
            if (rhoa >= eps)
                result.d2e_drara = c374 + c374 + c1 * ( c614 + c356 * c373 + c145 * (0 >= c131 ? c350 * c351 + c134 * (  - ( ( 0.64 * c623)  / c133 - c624 / c349 - ( ( c132 * c625 + c624)  / c349 - ( c626 * c348)  / c627) ) )  : (2.5 >= c131 ? c345 * c628 * c345 + c352 * c623 :  - 0.7 * ( c354 * c355 + c135 * ( ( -1.5 * c625)  / c349 - ( c626 * c353)  / c627) ) )) + c373 * c356 + c136 * ( c371 * c256 + c631 + c632 + c144 * c576 - c614) ) ;
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = c443 + c374 + c1 * ( c675 + c356 * c442 + c145 * (0 >= c131 ? c350 * c437 + c134 * (  - ( ( 0.64 * c679)  / c133 - ( c434 * c346)  / c349 - ( ( c132 * c680 + c347 * c433)  / c349 - ( c681 * c348)  / c627) ) )  : (2.5 >= c131 ? c345 * c682 + c352 * c679 :  - 0.7 * ( c354 * c440 + c135 * ( ( -1.5 * c680)  / c349 - ( c681 * c353)  / c627) ) )) + c373 * c441 + c136 * ( c683 + c632 + c144 * c665 - c675) ) ;
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = c696;
            if (rhoa >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_dragab = c510 + c1 * ( c701 + c356 * c509 + c145 * (0 >= c131 ? c350 * c499 + c134 * (  - ( ( 0.64 * c705)  / c133 - ( c496 * c346)  / c349 - ( ( c132 * c706 + c347 * c495)  / c349 - ( c707 * c348)  / c627) ) )  : (2.5 >= c131 ? c345 * c708 + c352 * c705 :  - 0.7 * ( c354 * c502 + c135 * ( ( -1.5 * c706)  / c349 - ( c707 * c353)  / c627) ) )) + c373 * c503 + c136 * ( c709 + c256 * c508 - c701) ) ;
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = c696;
            if (rhoa >= eps && tau_a)
                result.d2e_drata = c713;
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = c713;
            if (rhob >= eps)
                result.d2e_drbrb = c443 + c443 + c1 * ( c731 + c441 * c442 + c145 * (0 >= c131 ? c436 * c437 + c134 * (  - ( ( 0.64 * c732)  / c133 - c733 / c349 - ( ( c132 * c734 + c733)  / c349 - ( c681 * c435)  / c627) ) )  : (2.5 >= c131 ? c432 * c682 + c352 * c732 :  - 0.7 * ( c439 * c440 + c135 * ( ( -1.5 * c734)  / c349 - ( c681 * c438)  / c627) ) )) + c442 * c441 + c136 * ( c683 + c411 * c371 + c144 * c728 - c731) ) ;
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = c738;
            if (rhob >= eps && std::abs(gammaab) >= eps_gamma)
                result.d2e_drbgab = c510 + c1 * ( c739 + c441 * c509 + c145 * (0 >= c131 ? c436 * c499 + c134 * (  - ( ( 0.64 * c740)  / c133 - ( c496 * c433)  / c349 - ( ( c132 * c741 + c434 * c495)  / c349 - ( c707 * c435)  / c627) ) )  : (2.5 >= c131 ? c432 * c708 + c352 * c740 :  - 0.7 * ( c439 * c502 + c135 * ( ( -1.5 * c741)  / c349 - ( c707 * c438)  / c627) ) )) + c442 * c503 + c136 * ( c709 + c411 * c508 - c739) ) ;
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = c738;
            if (rhob >= eps && tau_a)
                result.d2e_drbta = c743;
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = c743;
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = c748;
            if (gammaaa >= eps_gamma && std::abs(gammaab) >= eps_gamma)
                result.d2e_dgaagab = c1 * ( c749 + c468 * c509 + c145 * (0 >= c131 ? c463 * c499 + c134 * (  - ( ( 0.64 * c750)  / c133 - c751 / c349 - ( ( c132 * c752 + c753)  / c349 - ( c707 * c462)  / c627) ) )  : (2.5 >= c131 ? c459 * c708 + c352 * c750 :  - 0.7 * ( c466 * c502 + c135 * ( ( -1.5 * c752)  / c349 - ( c707 * c465)  / c627) ) )) + c474 * c503 + c136 * ( c72 * 0.0285764 * ( (  - c139 * ( c470 * c506 + c363 * (  - 0.25 * (  - c504 * c469)  / c629) ) )  / c369 - ( c507 * c472)  / c630)  - c749) ) ;
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = c748;
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = c755;
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = c755;
            if (std::abs(gammaab) >= eps_gamma)
                result.d2e_dgabgab = c1 * ( c756 + c503 * c509 + c145 * (0 >= c131 ? c498 * c499 + c134 * (  - ( ( 0.64 * c757)  / c133 - c758 / c349 - ( ( c132 * c759 + c758)  / c349 - ( c707 * c497)  / c627) ) )  : (2.5 >= c131 ? c494 * c708 + c352 * c757 :  - 0.7 * ( c501 * c502 + c135 * ( ( -1.5 * c759)  / c349 - ( c707 * c500)  / c627) ) )) + c509 * c503 + c136 * ( c72 * 0.0285764 * ( (  - c139 * ( c505 * c506 + c363 * (  - 0.25 * (  - std::pow(c504, 2))  / c629) ) )  / c369 - std::pow(c507, 2) / c630)  - c756) ) ;
            if (std::abs(gammaab) >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgbbgab = c1 * ( c760 + c503 * c474 + c145 * (0 >= c131 ? c498 * c464 + c134 * (  - ( ( 0.64 * c761)  / c133 - c753 / c349 - ( ( c132 * c762 + c751)  / c349 - ( c693 * c497)  / c627) ) )  : (2.5 >= c131 ? c494 * c694 + c352 * c761 :  - 0.7 * ( c501 * c467 + c135 * ( ( -1.5 * c762)  / c349 - ( c693 * c500)  / c627) ) )) + c509 * c468 + c136 * ( c72 * 0.0285764 * ( (  - c139 * ( c505 * c471 + c363 * (  - 0.25 * (  - c469 * c504)  / c629) ) )  / c369 - ( c472 * c507)  / c630)  - c760) ) ;
            if (std::abs(gammaab) >= eps_gamma && tau_a)
                result.d2e_dgabta = c764;
            if (std::abs(gammaab) >= eps_gamma && tau_b)
                result.d2e_dgabtb = c764;
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = c748;
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = c755;
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = c755;
            if (tau_a)
                result.d2e_dtata = c766;
            if (tau_a && tau_b)
                result.d2e_dtatb = c766;
            if (tau_b)
                result.d2e_dtbtb = c766;


            return result;
        }
    }
}

