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
        XCFunctionalData b97m_v_xc_functional(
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
            const double c4 = 0.004 * c3 + 1.;
            const double c5 = std::pow(c4, -1);
            const double c6 = c3 * c5;
            const double c7 = 0.004 * c6;
            const double c8 = std::pow(rhoa, -1.66666666666666666666);
            const double c9 = taua * c8;
            const double c10 = c9 + 4.55779987234559713728;
            const double c11 = 9.11559974469119427457 * std::pow(c10, -1) - 1.;
            const double c12 = 0.005232 * c6 + 1.901 * std::pow(c7, 2) + 0.416 * c11 + 3.070 * c11 * c7 + 1.;
            const double c13 = std::pow(rhob, 1.33333333333333333333);
            const double c14 = std::pow(rhob, -2.66666666666666666666);
            const double c15 = gammabb * c14;
            const double c16 = 0.004 * c15 + 1.;
            const double c17 = std::pow(c16, -1);
            const double c18 = c15 * c17;
            const double c19 = 0.004 * c18;
            const double c20 = std::pow(rhob, -1.66666666666666666666);
            const double c21 = taub * c20;
            const double c22 = c21 + 4.55779987234559713728;
            const double c23 = 9.11559974469119427457 * std::pow(c22, -1) - 1.;
            const double c24 = 0.005232 * c18 + 1.901 * std::pow(c19, 2) + 0.416 * c23 + 3.070 * c23 * c19 + 1.;
            const double c25 = Pi * rhoa;
            const double c26 = 48. / c25;
            const double c27 = std::pow(c26, 0.33333333333333333333);
            const double c28 = 0.05137 * c27 + 1.;
            const double c29 = 0.25 * c27;
            const double c30 = std::sqrt(c29);
            const double c31 = 0.0310907 * ( 14.1189 * c30 + 1.549425 * c27 + 0.84155 * c27 * c30 + 0.62517 * std::pow(c29, 2)) ;
            const double c32 = 1. / c31;
            const double c33 = std::log1p(c32);
            const double c34 = 0.0310907 * c28 * c33;
            const double c35 = rhoa * c34;
            const double c36 = 0.2 * c3 + 1.;
            const double c37 = std::pow(c36, -1);
            const double c38 = 0.2 * c3 * c37;
            const double c39 = std::pow(c38, 2);
            const double c40 = std::pow(c11, 3);
            const double c41 = std::pow(c11, 4);
            const double c42 = 1. - 1.855 * c39 - 5.668 * c11 - 20.497 * c40 * c39 - 20.364 * c41 * c39;
            const double c43 = Pi * rhob;
            const double c44 = 48. / c43;
            const double c45 = std::pow(c44, 0.33333333333333333333);
            const double c46 = 0.05137 * c45 + 1.;
            const double c47 = 0.25 * c45;
            const double c48 = std::sqrt(c47);
            const double c49 = 0.0310907 * ( 14.1189 * c48 + 1.549425 * c45 + 0.84155 * c45 * c48 + 0.62517 * std::pow(c47, 2)) ;
            const double c50 = 1. / c49;
            const double c51 = std::log1p(c50);
            const double c52 = 0.0310907 * c46 * c51;
            const double c53 = rhob * c52;
            const double c54 = 0.2 * c15 + 1.;
            const double c55 = std::pow(c54, -1);
            const double c56 = 0.2 * c15 * c55;
            const double c57 = std::pow(c56, 2);
            const double c58 = std::pow(c23, 3);
            const double c59 = std::pow(c23, 4);
            const double c60 = 1. - 1.855 * c57 - 5.668 * c23 - 20.497 * c58 * c57 - 20.364 * c59 * c57;
            const double c61 = rhoa + rhob;
            const double c62 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c63 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c64 = c62 * c63;
            const double c65 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c66 = std::pow(c65, 2);
            const double c67 = c66 + 1.;
            const double c68 = c64 * c67;
            const double c69 = Pi * c61;
            const double c70 = 48. / c69;
            const double c71 = std::pow(c70, 0.33333333333333333333);
            const double c72 = 0.0278125 * c71 + 1.;
            const double c73 = 0.25 * c71;
            const double c74 = std::sqrt(c73);
            const double c75 = c71 * c74;
            const double c76 = std::pow(c73, 2);
            const double c77 = 0.0337738 * ( 10.357 * c74 + 0.905775 * c71 + 0.220065 * c75 + 0.49671 * c76) ;
            const double c78 = 1. / c77;
            const double c79 = std::log1p(c78);
            const double c80 = c72 * c79;
            const double c81 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c82 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c83 = 0.5 * ( std::pow(c81, 1.33333333333333333333) + std::pow(c82, 1.33333333333333333333) - 2.) ;
            const double c84 = 0.0337738 * c80 * c83;
            const double c85 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c86 = 1.70992093416136527557 * c85;
            const double c87 = 0.053425 * c71 + 1.;
            const double c88 = 0.0621814 * ( 7.5957 * c74 + 0.8969 * c71 + 0.40955 * c75 + 0.49294 * c76) ;
            const double c89 = 1. / c88;
            const double c90 = std::log1p(c89);
            const double c91 = 0.0621814 * c87 * c90;
            const double c92 = std::pow(c65, 4);
            const double c93 = 0.05137 * c71 + 1.;
            const double c94 = 0.0310907 * ( 14.1189 * c74 + 1.549425 * c71 + 0.84155 * c75 + 0.62517 * c76) ;
            const double c95 = 1. / c94;
            const double c96 = std::log1p(c95);
            const double c97 = c91 - 0.0310907 * c93 * c96;
            const double c98 = c97 * c83;
            const double c99 = ( c68 * c84)  / c86 - c91 + ( c92 * c98)  / c85;
            const double c100 = c61 * c99 + c35 + c53;
            const double c101 = 0.006 * ( c3 + c15) ;
            const double c102 = c101 / 2. + 1.;
            const double c103 = std::pow(c102, -1);
            const double c104 = c103 * c101;
            const double c105 = c104 / 2.;
            const double c106 = ( 4.55779987234559713728 * ( c9 + c21)  - 2 * c9 * c21)  * std::pow(4.55779987234559713728 * ( c9 + c21)  + 2 * c9 * c21, -1);
            const double c107 = std::pow(c106, 3);
            const double c108 = std::pow(c105, 2);
            const double c109 = ( 1.573 * c104)  / 2. - 6.298 * std::pow(c105, 3) + 2.535 * c106 - 6.427 * c107 * c108 + 1.;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c1 * c12 : 0.) + (rhob >= eps ? -0.930525736349100025 * c13 * c24 : 0.) + (rhoa >= eps ?  - c35 * c42 : 0.) + (rhob >= eps ?  - c53 * c60 : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * c109 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c110 = 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            const double c111 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c112 = gammaaa * c111;
            const double c113 = std::pow(c4, -2);
            const double c114 = 0.004 * c112;
            const double c115 =  - c113 * c114;
            const double c116 = c5 * c112 + c3 * c115;
            const double c117 = 0.004 * c116;
            const double c118 = std::pow(c10, -2);
            const double c119 = -1.66666666666666666666 * c2;
            const double c120 = taua * c119;
            const double c121 = 9.11559974469119427457 * (  - c118 * c120) ;
            const double c122 = 0.005232 * c116 + 1.901 * 2. * c7 * c117 + 0.416 * c121 + 3.07 * ( c7 * c121 + c11 * c117) ;
            const double c123 = std::pow(c26, -0.66666666666666666666);
            const double c124 = -48. * Pi;
            const double c125 = std::pow(c25, 2);
            const double c126 = c124 / c125;
            const double c127 = 0.33333333333333333333 * c123 * c126;
            const double c128 = 0.05137 * c127;
            const double c129 = 0.25 * c127;
            const double c130 = 2. * c30;
            const double c131 = c129 / c130;
            const double c132 = 0.0310907 * ( 14.1189 * c131 + 1.549425 * c127 + 0.84155 * ( c30 * c127 + c27 * c131)  + 0.62517 * 2. * c29 * c129) ;
            const double c133 =  - c132;
            const double c134 = std::pow(c31, 2);
            const double c135 = c133 / c134;
            const double c136 = c32 + 1.;
            const double c137 = c135 / c136;
            const double c138 = 0.0310907 * ( c33 * c128 + c28 * c137) ;
            const double c139 = c34 + rhoa * c138;
            const double c140 = std::pow(c36, -2);
            const double c141 = 0.2 * c112;
            const double c142 =  - c140 * c141;
            const double c143 = 0.2 * ( c37 * c112 + c3 * c142) ;
            const double c144 = 2. * c38 * c143;
            const double c145 = std::pow(c11, 2);
            const double c146 = 3. * c145 * c121;
            const double c147 = 4. * c40 * c121;
            const double c148 =  - 1.855 * c144 - 5.668 * c121 - 20.497 * ( c39 * c146 + c40 * c144)  - 20.364 * ( c39 * c147 + c41 * c144) ;
            const double c149 = 2. * rhob;
            const double c150 = std::pow(c61, 2);
            const double c151 = c149 / c150;
            const double c152 = -2. * rhob;
            const double c153 = c152 / c150;
            const double c154 = c63 * c151 + c62 * c153;
            const double c155 = 2. * c65 * c151;
            const double c156 = c67 * c154 + c64 * c155;
            const double c157 = std::pow(c70, -0.66666666666666666666);
            const double c158 = std::pow(c69, 2);
            const double c159 = c124 / c158;
            const double c160 = 0.33333333333333333333 * c157 * c159;
            const double c161 = 0.0278125 * c160;
            const double c162 = 0.25 * c160;
            const double c163 = 2. * c74;
            const double c164 = c162 / c163;
            const double c165 = c74 * c160 + c71 * c164;
            const double c166 = 2. * c73 * c162;
            const double c167 = 0.0337738 * ( 10.357 * c164 + 0.905775 * c160 + 0.220065 * c165 + 0.49671 * c166) ;
            const double c168 =  - c167;
            const double c169 = std::pow(c77, 2);
            const double c170 = c168 / c169;
            const double c171 = c78 + 1.;
            const double c172 = c170 / c171;
            const double c173 = c79 * c161 + c72 * c172;
            const double c174 = c83 * c173;
            const double c175 = std::pow(c81, 0.33333333333333333333);
            const double c176 = 1.9999999999999998 * rhob;
            const double c177 = c176 / c150;
            const double c178 = std::pow(c82, 0.33333333333333333333);
            const double c179 = -1.9999999999999998 * rhob;
            const double c180 = c179 / c150;
            const double c181 = 0.5 * ( 1.33333333333333333333 * c175 * c177 + 1.33333333333333333333 * c178 * c180) ;
            const double c182 = 0.0337738 * ( c174 + c80 * c181) ;
            const double c183 = 0.053425 * c160;
            const double c184 = 0.0621814 * ( 7.5957 * c164 + 0.8969 * c160 + 0.40955 * c165 + 0.49294 * c166) ;
            const double c185 =  - c184;
            const double c186 = std::pow(c88, 2);
            const double c187 = c185 / c186;
            const double c188 = c89 + 1.;
            const double c189 = c187 / c188;
            const double c190 = 0.0621814 * ( c90 * c183 + c87 * c189) ;
            const double c191 = std::pow(c65, 3);
            const double c192 = 4. * c191 * c151;
            const double c193 = 0.05137 * c160;
            const double c194 = 0.0310907 * ( 14.1189 * c164 + 1.549425 * c160 + 0.84155 * c165 + 0.62517 * c166) ;
            const double c195 =  - c194;
            const double c196 = std::pow(c94, 2);
            const double c197 = c195 / c196;
            const double c198 = c95 + 1.;
            const double c199 = c197 / c198;
            const double c200 = c190 - 0.0310907 * ( c96 * c193 + c93 * c199) ;
            const double c201 = c83 * c200;
            const double c202 = c201 + c97 * c181;
            const double c203 = ( c84 * c156 + c68 * c182)  / c86 - c190 + ( c98 * c192 + c92 * c202)  / c85;
            const double c204 = c99 + c61 * c203 + c139;
            const double c205 = std::pow(c102, -2);
            const double c206 = 0.006 * c112;
            const double c207 = c206 / 2.;
            const double c208 =  - c205 * c207;
            const double c209 = c101 * c208 + c103 * c206;
            const double c210 = c209 / 2.;
            const double c211 = c21 * std::pow(4.55779987234559713728 * ( c9 + c21)  + 2 * c9 * c21, -1);
            const double c212 = std::pow(c211, 2);
            const double c213 =  - 18.23119948938238854915 * c212 * c120;
            const double c214 = std::pow(c106, 2);
            const double c215 = 3. * c214 * c213;
            const double c216 = 2. * c105 * c210;
            const double c217 = ( 1.573 * c209)  / 2. - 6.298 * 3. * c108 * c210 + 2.535 * c213 - 6.427 * ( c108 * c215 + c107 * c216) ;
            const double c218 = 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);
            const double c219 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c220 = gammabb * c219;
            const double c221 = std::pow(c16, -2);
            const double c222 = 0.004 * c220;
            const double c223 =  - c221 * c222;
            const double c224 = c17 * c220 + c15 * c223;
            const double c225 = 0.004 * c224;
            const double c226 = std::pow(c22, -2);
            const double c227 = -1.66666666666666666666 * c14;
            const double c228 = taub * c227;
            const double c229 = 9.11559974469119427457 * (  - c226 * c228) ;
            const double c230 = 0.005232 * c224 + 1.901 * 2. * c19 * c225 + 0.416 * c229 + 3.07 * ( c19 * c229 + c23 * c225) ;
            const double c231 = std::pow(c44, -0.66666666666666666666);
            const double c232 = std::pow(c43, 2);
            const double c233 = c124 / c232;
            const double c234 = 0.33333333333333333333 * c231 * c233;
            const double c235 = 0.05137 * c234;
            const double c236 = 0.25 * c234;
            const double c237 = 2. * c48;
            const double c238 = c236 / c237;
            const double c239 = 0.0310907 * ( 14.1189 * c238 + 1.549425 * c234 + 0.84155 * ( c48 * c234 + c45 * c238)  + 0.62517 * 2. * c47 * c236) ;
            const double c240 =  - c239;
            const double c241 = std::pow(c49, 2);
            const double c242 = c240 / c241;
            const double c243 = c50 + 1.;
            const double c244 = c242 / c243;
            const double c245 = 0.0310907 * ( c51 * c235 + c46 * c244) ;
            const double c246 = c52 + rhob * c245;
            const double c247 = std::pow(c54, -2);
            const double c248 = 0.2 * c220;
            const double c249 =  - c247 * c248;
            const double c250 = 0.2 * ( c55 * c220 + c15 * c249) ;
            const double c251 = 2. * c56 * c250;
            const double c252 = std::pow(c23, 2);
            const double c253 = 3. * c252 * c229;
            const double c254 = 4. * c58 * c229;
            const double c255 =  - 1.855 * c251 - 5.668 * c229 - 20.497 * ( c57 * c253 + c58 * c251)  - 20.364 * ( c57 * c254 + c59 * c251) ;
            const double c256 = -2. * rhoa;
            const double c257 = c256 / c150;
            const double c258 = 2. * rhoa;
            const double c259 = c258 / c150;
            const double c260 = c63 * c257 + c62 * c259;
            const double c261 = 2. * c65 * c257;
            const double c262 = c67 * c260 + c64 * c261;
            const double c263 = -1.9999999999999998 * rhoa;
            const double c264 = c263 / c150;
            const double c265 = 1.9999999999999998 * rhoa;
            const double c266 = c265 / c150;
            const double c267 = 0.5 * ( 1.33333333333333333333 * c175 * c264 + 1.33333333333333333333 * c178 * c266) ;
            const double c268 = 0.0337738 * ( c174 + c80 * c267) ;
            const double c269 = 4. * c191 * c257;
            const double c270 = c201 + c97 * c267;
            const double c271 = ( c84 * c262 + c68 * c268)  / c86 - c190 + ( c98 * c269 + c92 * c270)  / c85;
            const double c272 = c99 + c61 * c271 + c246;
            const double c273 = 0.006 * c220;
            const double c274 = c273 / 2.;
            const double c275 =  - c205 * c274;
            const double c276 = c101 * c275 + c103 * c273;
            const double c277 = c276 / 2.;
            const double c278 = c9 * std::pow(4.55779987234559713728 * ( c21 + c9)  + 2 * c21 * c9, -1);
            const double c279 = std::pow(c278, 2);
            const double c280 =  - 18.23119948938238854915 * c279 * c228;
            const double c281 = 3. * c214 * c280;
            const double c282 = 2. * c105 * c277;
            const double c283 = ( 1.573 * c276)  / 2. - 6.298 * 3. * c108 * c277 + 2.535 * c280 - 6.427 * ( c108 * c281 + c107 * c282) ;
            const double c284 = 0.004 * c2;
            const double c285 =  - c113 * c284;
            const double c286 = c5 * c2 + c3 * c285;
            const double c287 = 0.004 * c286;
            const double c288 = 0.005232 * c286 + 1.901 * 2. * c7 * c287 + 3.07 * c11 * c287;
            const double c289 = 0.2 * c2;
            const double c290 =  - c140 * c289;
            const double c291 = 0.2 * ( c37 * c2 + c3 * c290) ;
            const double c292 = 2. * c38 * c291;
            const double c293 =  - 1.855 * c292 - 20.497 * c40 * c292 - 20.364 * c41 * c292;
            const double c294 = 0.006 * c2;
            const double c295 = c294 / 2.;
            const double c296 =  - c205 * c295;
            const double c297 = c101 * c296 + c103 * c294;
            const double c298 = c297 / 2.;
            const double c299 = 2. * c105 * c298;
            const double c300 = ( 1.573 * c297)  / 2. - 6.298 * 3. * c108 * c298 - 6.427 * c107 * c299;
            const double c301 = 0.004 * c14;
            const double c302 =  - c221 * c301;
            const double c303 = c17 * c14 + c15 * c302;
            const double c304 = 0.004 * c303;
            const double c305 = 0.005232 * c303 + 1.901 * 2. * c19 * c304 + 3.07 * c23 * c304;
            const double c306 = 0.2 * c14;
            const double c307 =  - c247 * c306;
            const double c308 = 0.2 * ( c55 * c14 + c15 * c307) ;
            const double c309 = 2. * c56 * c308;
            const double c310 =  - 1.855 * c309 - 20.497 * c58 * c309 - 20.364 * c59 * c309;
            const double c311 = 0.006 * c14;
            const double c312 = c311 / 2.;
            const double c313 =  - c205 * c312;
            const double c314 = c101 * c313 + c103 * c311;
            const double c315 = c314 / 2.;
            const double c316 = 2. * c105 * c315;
            const double c317 = ( 1.573 * c314)  / 2. - 6.298 * 3. * c108 * c315 - 6.427 * c107 * c316;
            const double c318 = 9.11559974469119427457 * (  - c118 * c8) ;
            const double c319 = 0.416 * c318 + 3.07 * c7 * c318;
            const double c320 = 3. * c145 * c318;
            const double c321 = 4. * c40 * c318;
            const double c322 =  - 5.668 * c318 - 20.497 * c39 * c320 - 20.364 * c39 * c321;
            const double c323 =  - 18.23119948938238854915 * c212 * c8;
            const double c324 = 3. * c214 * c323;
            const double c325 = 2.535 * c323 - 6.427 * c108 * c324;
            const double c326 = 9.11559974469119427457 * (  - c226 * c20) ;
            const double c327 = 0.416 * c326 + 3.07 * c19 * c326;
            const double c328 = 3. * c252 * c326;
            const double c329 = 4. * c58 * c326;
            const double c330 =  - 5.668 * c326 - 20.497 * c57 * c328 - 20.364 * c57 * c329;
            const double c331 =  - 18.23119948938238854915 * c279 * c20;
            const double c332 = 3. * c214 * c331;
            const double c333 = 2.535 * c331 - 6.427 * c108 * c332;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c12 * c110 + c1 * c122)  : 0.) + (rhoa >= eps ?  - ( c42 * c139 + c35 * c148)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c109 * c204 + c100 * c217 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c24 * c218 + c13 * c230)  : 0.) + (rhob >= eps ?  - ( c60 * c246 + c53 * c255)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c109 * c272 + c100 * c283 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c1 * c288 : 0.) + (rhoa >= eps ?  - c35 * c293 : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * c300 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c13 * c305 : 0.) + (rhob >= eps ?  - c53 * c310 : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * c317 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c1 * c319 : 0.) + (rhoa >= eps ?  - c35 * c322 : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * c325 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c13 * c327 : 0.) + (rhob >= eps ?  - c53 * c330 : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * c333 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c334 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c335 = std::pow(c4, -3);
            const double c336 = c112 * c115 + c5 * c334 + c115 * c112 + c3 * (  - ( c114 * -2. * c335 * c114 + c113 * 0.004 * c334) ) ;
            const double c337 = 0.004 * c336;
            const double c338 = std::pow(c10, -3);
            const double c339 = taua * -1.66666666666666666666 * c111;
            const double c340 = 9.11559974469119427457 * (  - ( c120 * -2. * c338 * c120 + c118 * c339) ) ;
            const double c341 = 0.33333333333333333333 * ( c126 * -0.66666666666666666666 * std::pow(c26, -1.66666666666666666666) * c126 + c123 * (  - 2. * c25 * Pi * c124)  / std::pow(c125, 2)) ;
            const double c342 = 0.25 * c341;
            const double c343 = c342 / c130 - ( 2. * c131 * c129)  / std::pow(c130, 2);
            const double c344 = c138 + c138 + rhoa * 0.0310907 * ( c128 * c137 + c33 * 0.05137 * c341 + c137 * c128 + c28 * ( ( (  - 0.0310907 * ( 14.1189 * c343 + 1.549425 * c341 + 0.84155 * ( c127 * c131 + c30 * c341 + c131 * c127 + c27 * c343)  + 0.62517 * 2. * ( std::pow(c129, 2) + c29 * c342) ) )  / c134 - ( 2. * c31 * c132 * c133)  / std::pow(c134, 2))  / c136 - std::pow(c135, 2) / std::pow(c136, 2)) ) ;
            const double c345 = std::pow(c36, -3);
            const double c346 = 2. * ( std::pow(c143, 2) + c38 * 0.2 * ( c112 * c142 + c37 * c334 + c142 * c112 + c3 * (  - ( c141 * -2. * c345 * c141 + c140 * 0.2 * c334) ) ) ) ;
            const double c347 = 2. * c61;
            const double c348 = c347 * c149;
            const double c349 = std::pow(c150, 2);
            const double c350 = (  - c348)  / c349;
            const double c351 = c347 * c152;
            const double c352 = 0.33333333333333333333 * ( c159 * -0.66666666666666666666 * std::pow(c70, -1.66666666666666666666) * c159 + c157 * (  - 2. * c69 * Pi * c124)  / std::pow(c158, 2)) ;
            const double c353 = 0.25 * c352;
            const double c354 = c353 / c163 - ( 2. * c164 * c162)  / std::pow(c163, 2);
            const double c355 = c160 * c164 + c74 * c352 + c164 * c160 + c71 * c354;
            const double c356 = 2. * ( std::pow(c162, 2) + c73 * c353) ;
            const double c357 = c83 * ( c161 * c172 + c79 * 0.0278125 * c352 + c172 * c161 + c72 * ( ( (  - 0.0337738 * ( 10.357 * c354 + 0.905775 * c352 + 0.220065 * c355 + 0.49671 * c356) )  / c169 - ( 2. * c77 * c167 * c168)  / std::pow(c169, 2))  / c171 - std::pow(c170, 2) / std::pow(c171, 2)) ) ;
            const double c358 = c181 * c173;
            const double c359 = std::pow(c81, -0.66666666666666666666);
            const double c360 = c347 * c176;
            const double c361 = std::pow(c82, -0.66666666666666666666);
            const double c362 = c347 * c179;
            const double c363 = 0.5 * ( 1.33333333333333333333 * ( c177 * 0.33333333333333333333 * c359 * c177 + c175 * (  - c360)  / c349)  + 1.33333333333333333333 * ( c180 * 0.33333333333333333333 * c361 * c180 + c178 * (  - c362)  / c349) ) ;
            const double c364 = 0.0621814 * ( c183 * c189 + c90 * 0.053425 * c352 + c189 * c183 + c87 * ( ( (  - 0.0621814 * ( 7.5957 * c354 + 0.8969 * c352 + 0.40955 * c355 + 0.49294 * c356) )  / c186 - ( 2. * c88 * c184 * c185)  / std::pow(c186, 2))  / c188 - std::pow(c187, 2) / std::pow(c188, 2)) ) ;
            const double c365 = c83 * ( c364 - 0.0310907 * ( c193 * c199 + c96 * 0.05137 * c352 + c199 * c193 + c93 * ( ( (  - 0.0310907 * ( 14.1189 * c354 + 1.549425 * c352 + 0.84155 * c355 + 0.62517 * c356) )  / c196 - ( 2. * c94 * c194 * c195)  / std::pow(c196, 2))  / c198 - std::pow(c197, 2) / std::pow(c198, 2)) ) ) ;
            const double c366 = c181 * c200;
            const double c367 = std::pow(c102, -3);
            const double c368 = 0.006 * c334;
            const double c369 = c208 * c206 + c101 * (  - ( c207 * -2. * c367 * c207 + c205 * c368 / 2.) )  + c206 * c208 + c103 * c368;
            const double c370 = c369 / 2.;
            const double c371 = std::pow(4.55779987234559713728 * ( c9 + c21)  + 2. * c9 * c21, -2);
            const double c372 = c21 * ( 2. * c21 + 4.55779987234559713728)  * c371;
            const double c373 =  - 18.23119948938238854915 * ( c120 * 2. * c211 * (  - c372 * c120)  + c212 * c339) ;
            const double c374 = 2. / c150;
            const double c375 = c374 - c348 / c349;
            const double c376 = c173 * c267 + c357;
            const double c377 = 0.33333333333333333333 * c359 * c264;
            const double c378 = 1.9999999999999998 / c150;
            const double c379 = 0.33333333333333333333 * c361 * c266;
            const double c380 = 0.5 * ( 1.33333333333333333333 * ( c177 * c377 + c175 * ( c378 - c360 / c349) )  + 1.33333333333333333333 * ( c180 * c379 + c178 * (  - ( c378 + c362 / c349) ) ) ) ;
            const double c381 = 3. * c66 * c257;
            const double c382 = c200 * c267 + c365;
            const double c383 = -2. * c367 * c274;
            const double c384 = c208 * c273 + c101 * (  - c207 * c383)  + c206 * c275;
            const double c385 = c384 / 2.;
            const double c386 = c9 * c371;
            const double c387 =  - 18.23119948938238854915 * c120 * 2. * c211 * 4.55779987234559713728 * c386 * c228;
            const double c388 = 2. * c106 * c280;
            const double c389 = -2. * c335 * c284;
            const double c390 = c112 * c285 + c5 * c111 + c115 * c2 + c3 * (  - ( c114 * c389 + c113 * 0.004 * c111) ) ;
            const double c391 = 0.004 * c390;
            const double c392 = -2. * c345 * c289;
            const double c393 = 2. * ( c143 * c291 + c38 * 0.2 * ( c112 * c290 + c37 * c111 + c142 * c2 + c3 * (  - ( c141 * c392 + c140 * 0.2 * c111) ) ) ) ;
            const double c394 = -2. * c367 * c295;
            const double c395 = 0.006 * c111;
            const double c396 = c208 * c294 + c101 * (  - ( c207 * c394 + c205 * c395 / 2.) )  + c206 * c296 + c103 * c395;
            const double c397 = c396 / 2.;
            const double c398 = -2. * c367 * c312;
            const double c399 = c208 * c311 + c101 * (  - c207 * c398)  + c206 * c313;
            const double c400 = c399 / 2.;
            const double c401 = -2. * c338 * c8;
            const double c402 = 9.11559974469119427457 * (  - ( c120 * c401 + c118 * c119) ) ;
            const double c403 = 2. * c11 * c318;
            const double c404 = 2. * c211 * (  - c372 * c8) ;
            const double c405 =  - 18.23119948938238854915 * ( c120 * c404 + c212 * c119) ;
            const double c406 = 2. * c106 * c323;
            const double c407 = 2. * c211 * 4.55779987234559713728 * c386 * c20;
            const double c408 =  - 18.23119948938238854915 * c120 * c407;
            const double c409 = 2. * c106 * c331;
            const double c410 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c411 = std::pow(c16, -3);
            const double c412 = c220 * c223 + c17 * c410 + c223 * c220 + c15 * (  - ( c222 * -2. * c411 * c222 + c221 * 0.004 * c410) ) ;
            const double c413 = 0.004 * c412;
            const double c414 = std::pow(c22, -3);
            const double c415 = taub * -1.66666666666666666666 * c219;
            const double c416 = 9.11559974469119427457 * (  - ( c228 * -2. * c414 * c228 + c226 * c415) ) ;
            const double c417 = 0.33333333333333333333 * ( c233 * -0.66666666666666666666 * std::pow(c44, -1.66666666666666666666) * c233 + c231 * (  - 2. * c43 * Pi * c124)  / std::pow(c232, 2)) ;
            const double c418 = 0.25 * c417;
            const double c419 = c418 / c237 - ( 2. * c238 * c236)  / std::pow(c237, 2);
            const double c420 = c245 + c245 + rhob * 0.0310907 * ( c235 * c244 + c51 * 0.05137 * c417 + c244 * c235 + c46 * ( ( (  - 0.0310907 * ( 14.1189 * c419 + 1.549425 * c417 + 0.84155 * ( c234 * c238 + c48 * c417 + c238 * c234 + c45 * c419)  + 0.62517 * 2. * ( std::pow(c236, 2) + c47 * c418) ) )  / c241 - ( 2. * c49 * c239 * c240)  / std::pow(c241, 2))  / c243 - std::pow(c242, 2) / std::pow(c243, 2)) ) ;
            const double c421 = std::pow(c54, -3);
            const double c422 = 2. * ( std::pow(c250, 2) + c56 * 0.2 * ( c220 * c249 + c55 * c410 + c249 * c220 + c15 * (  - ( c248 * -2. * c421 * c248 + c247 * 0.2 * c410) ) ) ) ;
            const double c423 = (  - c347 * c256)  / c349;
            const double c424 = 0.5 * ( 1.33333333333333333333 * ( c264 * c377 + c175 * (  - c347 * c263)  / c349)  + 1.33333333333333333333 * ( c266 * c379 + c178 * (  - c347 * c265)  / c349) ) ;
            const double c425 = 0.006 * c410;
            const double c426 = c275 * c273 + c101 * (  - ( c274 * c383 + c205 * c425 / 2.) )  + c273 * c275 + c103 * c425;
            const double c427 = c426 / 2.;
            const double c428 = std::pow(4.55779987234559713728 * ( c21 + c9)  + 2. * c21 * c9, -2);
            const double c429 = c9 * ( 2. * c9 + 4.55779987234559713728)  * c428;
            const double c430 =  - 18.23119948938238854915 * ( c228 * 2. * c278 * (  - c429 * c228)  + c279 * c415) ;
            const double c431 = c275 * c294 + c101 * (  - c274 * c394)  + c273 * c296;
            const double c432 = c431 / 2.;
            const double c433 = -2. * c411 * c301;
            const double c434 = c220 * c302 + c17 * c219 + c223 * c14 + c15 * (  - ( c222 * c433 + c221 * 0.004 * c219) ) ;
            const double c435 = 0.004 * c434;
            const double c436 = -2. * c421 * c306;
            const double c437 = 2. * ( c250 * c308 + c56 * 0.2 * ( c220 * c307 + c55 * c219 + c249 * c14 + c15 * (  - ( c248 * c436 + c247 * 0.2 * c219) ) ) ) ;
            const double c438 = 0.006 * c219;
            const double c439 = c275 * c311 + c101 * (  - ( c274 * c398 + c205 * c438 / 2.) )  + c273 * c313 + c103 * c438;
            const double c440 = c439 / 2.;
            const double c441 =  - 18.23119948938238854915 * c228 * 2. * c278 * 4.55779987234559713728 * c21 * c428 * c8;
            const double c442 = -2. * c414 * c20;
            const double c443 = 9.11559974469119427457 * (  - ( c228 * c442 + c226 * c227) ) ;
            const double c444 = 2. * c23 * c326;
            const double c445 = 2. * c278 * (  - c429 * c20) ;
            const double c446 =  - 18.23119948938238854915 * ( c228 * c445 + c279 * c227) ;
            const double c447 = c2 * c285 + c285 * c2 + c3 * (  - c284 * c389) ;
            const double c448 = 0.004 * c447;
            const double c449 = 2. * ( std::pow(c291, 2) + c38 * 0.2 * ( c2 * c290 + c290 * c2 + c3 * (  - c289 * c392) ) ) ;
            const double c450 = c296 * c294 + c101 * (  - c295 * c394)  + c294 * c296;
            const double c451 = c450 / 2.;
            const double c452 = c296 * c311 + c101 * (  - c295 * c398)  + c294 * c313;
            const double c453 = c452 / 2.;
            const double c454 = c14 * c302 + c302 * c14 + c15 * (  - c301 * c433) ;
            const double c455 = 0.004 * c454;
            const double c456 = 2. * ( std::pow(c308, 2) + c56 * 0.2 * ( c14 * c307 + c307 * c14 + c15 * (  - c306 * c436) ) ) ;
            const double c457 = c313 * c311 + c101 * (  - c312 * c398)  + c311 * c313;
            const double c458 = c457 / 2.;
            const double c459 = 9.11559974469119427457 * (  - c8 * c401) ;
            const double c460 =  - 18.23119948938238854915 * c8 * c404;
            const double c461 =  - 18.23119948938238854915 * c8 * c407;
            const double c462 = 9.11559974469119427457 * (  - c20 * c442) ;
            const double c463 =  - 18.23119948938238854915 * c20 * c445;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c110 * c122 + c12 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666) + c122 * c110 + c1 * ( 0.005232 * c336 + 1.901 * 2. * ( std::pow(c117, 2) + c7 * c337)  + 0.416 * c340 + 3.07 * ( c121 * c117 + c7 * c340 + c117 * c121 + c11 * c337) ) )  : 0.) + (rhoa >= eps ?  - ( c139 * c148 + c42 * c344 + c148 * c139 + c35 * (  - 1.855 * c346 - 5.668 * c340 - 20.497 * ( c146 * c144 + c39 * 3. * ( c121 * 2. * c11 * c121 + c145 * c340)  + c144 * c146 + c40 * c346)  - 20.364 * ( c147 * c144 + c39 * 4. * ( c121 * c146 + c40 * c340)  + c144 * c147 + c41 * c346) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c204 * c217 + c109 * ( c203 + c203 + c61 * ( ( c156 * c182 + c84 * ( c154 * c155 + c67 * ( c151 * c153 + c63 * c350 + c153 * c151 + c62 * (  - c351)  / c349)  + c155 * c154 + c64 * 2. * ( std::pow(c151, 2) + c65 * c350) )  + c182 * c156 + c68 * 0.0337738 * ( c173 * c181 + c357 + c358 + c80 * c363) )  / c86 - c364 + ( c192 * c202 + c98 * 4. * ( c151 * 3. * c66 * c151 + c191 * c350)  + c202 * c192 + c92 * ( c200 * c181 + c365 + c366 + c97 * c363) )  / c85)  + c344)  + c217 * c204 + c100 * ( ( 1.573 * c369)  / 2. - 6.298 * 3. * ( c210 * c216 + c108 * c370)  + 2.535 * c373 - 6.427 * ( c215 * c216 + c108 * 3. * ( c213 * 2. * c106 * c213 + c214 * c373)  + c216 * c215 + c107 * 2. * ( std::pow(c210, 2) + c105 * c370) ) )  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c204 * c283 + c109 * ( c271 + c203 + c61 * ( ( c156 * c268 + c84 * ( c154 * c261 + c67 * ( c151 * c259 + c63 * c375 + c153 * c257 + c62 * (  - ( c374 + c351 / c349) ) )  + c155 * c260 + c64 * 2. * ( c151 * c257 + c65 * c375) )  + c182 * c262 + c68 * 0.0337738 * ( c376 + c358 + c80 * c380) )  / c86 - c364 + ( c192 * c270 + c98 * 4. * ( c151 * c381 + c191 * c375)  + c202 * c269 + c92 * ( c382 + c366 + c97 * c380) )  / c85) )  + c217 * c272 + c100 * ( ( 1.573 * c384)  / 2. - 6.298 * 3. * ( c210 * c282 + c108 * c385)  + 2.535 * c387 - 6.427 * ( c215 * c282 + c108 * 3. * ( c213 * c388 + c214 * c387)  + c216 * c281 + c107 * 2. * ( c210 * c277 + c105 * c385) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c110 * c288 + c1 * ( 0.005232 * c390 + 1.901 * 2. * ( c117 * c287 + c7 * c391)  + 3.07 * ( c121 * c287 + c11 * c391) ) )  : 0.) + (rhoa >= eps ?  - ( c139 * c293 + c35 * (  - 1.855 * c393 - 20.497 * ( c146 * c292 + c40 * c393)  - 20.364 * ( c147 * c292 + c41 * c393) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c204 * c300 + c100 * ( ( 1.573 * c396)  / 2. - 6.298 * 3. * ( c210 * c299 + c108 * c397)  - 6.427 * ( c215 * c299 + c107 * 2. * ( c210 * c298 + c105 * c397) ) )  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c204 * c317 + c100 * ( ( 1.573 * c399)  / 2. - 6.298 * 3. * ( c210 * c316 + c108 * c400)  - 6.427 * ( c215 * c316 + c107 * 2. * ( c210 * c315 + c105 * c400) ) )  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c110 * c319 + c1 * ( 0.416 * c402 + 3.07 * ( c7 * c402 + c117 * c318) ) )  : 0.) + (rhoa >= eps ?  - ( c139 * c322 + c35 * (  - 5.668 * c402 - 20.497 * ( c39 * 3. * ( c121 * c403 + c145 * c402)  + c144 * c320)  - 20.364 * ( c39 * 4. * ( c121 * c320 + c40 * c402)  + c144 * c321) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c204 * c325 + c100 * ( 2.535 * c405 - 6.427 * ( c108 * 3. * ( c213 * c406 + c214 * c405)  + c216 * c324) )  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c204 * c333 + c100 * ( 2.535 * c408 - 6.427 * ( c108 * 3. * ( c213 * c409 + c214 * c408)  + c216 * c332) )  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c218 * c230 + c24 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666) + c230 * c218 + c13 * ( 0.005232 * c412 + 1.901 * 2. * ( std::pow(c225, 2) + c19 * c413)  + 0.416 * c416 + 3.07 * ( c229 * c225 + c19 * c416 + c225 * c229 + c23 * c413) ) )  : 0.) + (rhob >= eps ?  - ( c246 * c255 + c60 * c420 + c255 * c246 + c53 * (  - 1.855 * c422 - 5.668 * c416 - 20.497 * ( c253 * c251 + c57 * 3. * ( c229 * 2. * c23 * c229 + c252 * c416)  + c251 * c253 + c58 * c422)  - 20.364 * ( c254 * c251 + c57 * 4. * ( c229 * c253 + c58 * c416)  + c251 * c254 + c59 * c422) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c272 * c283 + c109 * ( c271 + c271 + c61 * ( ( c262 * c268 + c84 * ( c260 * c261 + c67 * ( c257 * c259 + c63 * c423 + c259 * c257 + c62 * (  - c347 * c258)  / c349)  + c261 * c260 + c64 * 2. * ( std::pow(c257, 2) + c65 * c423) )  + c268 * c262 + c68 * 0.0337738 * ( c376 + c267 * c173 + c80 * c424) )  / c86 - c364 + ( c269 * c270 + c98 * 4. * ( c257 * c381 + c191 * c423)  + c270 * c269 + c92 * ( c382 + c267 * c200 + c97 * c424) )  / c85)  + c420)  + c283 * c272 + c100 * ( ( 1.573 * c426)  / 2. - 6.298 * 3. * ( c277 * c282 + c108 * c427)  + 2.535 * c430 - 6.427 * ( c281 * c282 + c108 * 3. * ( c280 * c388 + c214 * c430)  + c282 * c281 + c107 * 2. * ( std::pow(c277, 2) + c105 * c427) ) )  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c272 * c300 + c100 * ( ( 1.573 * c431)  / 2. - 6.298 * 3. * ( c277 * c299 + c108 * c432)  - 6.427 * ( c281 * c299 + c107 * 2. * ( c277 * c298 + c105 * c432) ) )  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c218 * c305 + c13 * ( 0.005232 * c434 + 1.901 * 2. * ( c225 * c304 + c19 * c435)  + 3.07 * ( c229 * c304 + c23 * c435) ) )  : 0.) + (rhob >= eps ?  - ( c246 * c310 + c53 * (  - 1.855 * c437 - 20.497 * ( c253 * c309 + c58 * c437)  - 20.364 * ( c254 * c309 + c59 * c437) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c272 * c317 + c100 * ( ( 1.573 * c439)  / 2. - 6.298 * 3. * ( c277 * c316 + c108 * c440)  - 6.427 * ( c281 * c316 + c107 * 2. * ( c277 * c315 + c105 * c440) ) )  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c272 * c325 + c100 * ( 2.535 * c441 - 6.427 * ( c108 * 3. * ( c280 * c406 + c214 * c441)  + c282 * c324) )  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c218 * c327 + c13 * ( 0.416 * c443 + 3.07 * ( c19 * c443 + c225 * c326) ) )  : 0.) + (rhob >= eps ?  - ( c246 * c330 + c53 * (  - 5.668 * c443 - 20.497 * ( c57 * 3. * ( c229 * c444 + c252 * c443)  + c251 * c328)  - 20.364 * ( c57 * 4. * ( c229 * c328 + c58 * c443)  + c251 * c329) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c272 * c333 + c100 * ( 2.535 * c446 - 6.427 * ( c108 * 3. * ( c280 * c409 + c214 * c446)  + c282 * c332) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c1 * ( 0.005232 * c447 + 1.901 * 2. * ( std::pow(c287, 2) + c7 * c448)  + 3.07 * c11 * c448)  : 0.) + (rhoa >= eps ?  - c35 * (  - 1.855 * c449 - 20.497 * c40 * c449 - 20.364 * c41 * c449)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * ( ( 1.573 * c450)  / 2. - 6.298 * 3. * ( c298 * c299 + c108 * c451)  - 6.427 * c107 * 2. * ( std::pow(c298, 2) + c105 * c451) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c100 * ( ( 1.573 * c452)  / 2. - 6.298 * 3. * ( c298 * c316 + c108 * c453)  - 6.427 * c107 * 2. * ( c298 * c315 + c105 * c453) )  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ? -0.930525736349100025 * c1 * 3.07 * c287 * c318 : 0.) + (rhoa >= eps ?  - c35 * (  - 20.497 * c292 * c320 - 20.364 * c292 * c321)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * (  - 6.427 * c299 * c324)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c100 * (  - 6.427 * c299 * c332)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c13 * ( 0.005232 * c454 + 1.901 * 2. * ( std::pow(c304, 2) + c19 * c455)  + 3.07 * c23 * c455)  : 0.) + (rhob >= eps ?  - c53 * (  - 1.855 * c456 - 20.497 * c58 * c456 - 20.364 * c59 * c456)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * ( ( 1.573 * c457)  / 2. - 6.298 * 3. * ( c315 * c316 + c108 * c458)  - 6.427 * c107 * 2. * ( std::pow(c315, 2) + c105 * c458) )  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c100 * (  - 6.427 * c316 * c324)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ? -0.930525736349100025 * c13 * 3.07 * c304 * c326 : 0.) + (rhob >= eps ?  - c53 * (  - 20.497 * c309 * c328 - 20.364 * c309 * c329)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * (  - 6.427 * c316 * c332)  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c1 * ( 0.416 * c459 + 3.07 * c7 * c459)  : 0.) + (rhoa >= eps ?  - c35 * (  - 5.668 * c459 - 20.497 * c39 * 3. * ( c318 * c403 + c145 * c459)  - 20.364 * c39 * 4. * ( c318 * c320 + c40 * c459) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * ( 2.535 * c460 - 6.427 * c108 * 3. * ( c323 * c406 + c214 * c460) )  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c100 * ( 2.535 * c461 - 6.427 * c108 * 3. * ( c323 * c409 + c214 * c461) )  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c13 * ( 0.416 * c462 + 3.07 * c19 * c462)  : 0.) + (rhob >= eps ?  - c53 * (  - 5.668 * c462 - 20.497 * c57 * 3. * ( c326 * c444 + c252 * c462)  - 20.364 * c57 * 4. * ( c326 * c328 + c58 * c462) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c100 * ( 2.535 * c463 - 6.427 * c108 * 3. * ( c331 * c409 + c214 * c463) )  : 0.) : 0.);


            return result;
        }
    }
}

