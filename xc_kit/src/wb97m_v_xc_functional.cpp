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
        XCFunctionalData wb97m_v_xc_functional(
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
            const double c2 = std::pow(rhoa, 0.33333333333333333333);
            const double c3 = 3.89777708972075395896 * c2;
            const double c4 = 0.15 * std::pow(c3, -1);
            const double c5 = attenuation(0, c4);
            const double c6 = c1 * c5;
            const double c7 = std::pow(rhoa, -2.66666666666666666666);
            const double c8 = gammaaa * c7;
            const double c9 = 0.004 * c8 + 1.;
            const double c10 = std::pow(c9, -1);
            const double c11 = std::pow(rhoa, -1.66666666666666666666);
            const double c12 = taua * c11;
            const double c13 = c12 + 4.55779987234559713728;
            const double c14 = 9.11559974469119427457 * std::pow(c13, -1) - 1.;
            const double c15 = 0.004028 * c8 * c10 + 0.259 * c14 + 0.85;
            const double c16 = std::pow(rhob, 1.33333333333333333333);
            const double c17 = std::pow(rhob, 0.33333333333333333333);
            const double c18 = 3.89777708972075395896 * c17;
            const double c19 = 0.15 * std::pow(c18, -1);
            const double c20 = attenuation(0, c19);
            const double c21 = c16 * c20;
            const double c22 = std::pow(rhob, -2.66666666666666666666);
            const double c23 = gammabb * c22;
            const double c24 = 0.004 * c23 + 1.;
            const double c25 = std::pow(c24, -1);
            const double c26 = std::pow(rhob, -1.66666666666666666666);
            const double c27 = taub * c26;
            const double c28 = c27 + 4.55779987234559713728;
            const double c29 = 9.11559974469119427457 * std::pow(c28, -1) - 1.;
            const double c30 = 0.004028 * c23 * c25 + 0.259 * c29 + 0.85;
            const double c31 = Pi * rhoa;
            const double c32 = 48. / c31;
            const double c33 = std::pow(c32, 0.33333333333333333333);
            const double c34 = 0.05137 * c33 + 1.;
            const double c35 = 0.25 * c33;
            const double c36 = std::sqrt(c35);
            const double c37 = 0.0310907 * ( 14.1189 * c36 + 1.549425 * c33 + 0.84155 * c33 * c36 + 0.62517 * std::pow(c35, 2)) ;
            const double c38 = 1. / c37;
            const double c39 = std::log1p(c38);
            const double c40 = 0.0310907 * c34 * c39;
            const double c41 = rhoa * c40;
            const double c42 = 0.2 * c8 + 1.;
            const double c43 = std::pow(c42, -1);
            const double c44 = 0.2 * c8 * c43;
            const double c45 = std::pow(c14, 2);
            const double c46 = std::pow(c14, 4);
            const double c47 = std::pow(c44, 3);
            const double c48 = 0.443 - 1.437 * std::pow(c44, 4) - 4.535 * c14 - 3.39 * c45 + 4.278 * c46 * c47;
            const double c49 = Pi * rhob;
            const double c50 = 48. / c49;
            const double c51 = std::pow(c50, 0.33333333333333333333);
            const double c52 = 0.05137 * c51 + 1.;
            const double c53 = 0.25 * c51;
            const double c54 = std::sqrt(c53);
            const double c55 = 0.0310907 * ( 14.1189 * c54 + 1.549425 * c51 + 0.84155 * c51 * c54 + 0.62517 * std::pow(c53, 2)) ;
            const double c56 = 1. / c55;
            const double c57 = std::log1p(c56);
            const double c58 = 0.0310907 * c52 * c57;
            const double c59 = rhob * c58;
            const double c60 = 0.2 * c23 + 1.;
            const double c61 = std::pow(c60, -1);
            const double c62 = 0.2 * c23 * c61;
            const double c63 = std::pow(c29, 2);
            const double c64 = std::pow(c29, 4);
            const double c65 = std::pow(c62, 3);
            const double c66 = 0.443 - 1.437 * std::pow(c62, 4) - 4.535 * c29 - 3.39 * c63 + 4.278 * c64 * c65;
            const double c67 = rhoa + rhob;
            const double c68 = ( 2 * rhoa)  / ( rhoa + rhob) ;
            const double c69 = ( 2 * rhob)  / ( rhoa + rhob) ;
            const double c70 = c68 * c69;
            const double c71 = ( rhoa - rhob)  / ( rhoa + rhob) ;
            const double c72 = std::pow(c71, 2);
            const double c73 = c72 + 1.;
            const double c74 = c70 * c73;
            const double c75 = Pi * c67;
            const double c76 = 48. / c75;
            const double c77 = std::pow(c76, 0.33333333333333333333);
            const double c78 = 0.0278125 * c77 + 1.;
            const double c79 = 0.25 * c77;
            const double c80 = std::sqrt(c79);
            const double c81 = c77 * c80;
            const double c82 = std::pow(c79, 2);
            const double c83 = 0.0337738 * ( 10.357 * c80 + 0.905775 * c77 + 0.220065 * c81 + 0.49671 * c82) ;
            const double c84 = 1. / c83;
            const double c85 = std::log1p(c84);
            const double c86 = c78 * c85;
            const double c87 = ( 1.9999999999999999 * rhoa + 0.1e-15 * rhob)  / ( rhoa + rhob) ;
            const double c88 = ( 0.1e-15 * rhoa + 1.9999999999999999 * rhob)  / ( rhoa + rhob) ;
            const double c89 = 0.5 * ( std::pow(c87, 1.33333333333333333333) + std::pow(c88, 1.33333333333333333333) - 2.) ;
            const double c90 = 0.0337738 * c86 * c89;
            const double c91 = std::pow(2., 0.33333333333333333333) - 1.;
            const double c92 = 1.70992093416136527557 * c91;
            const double c93 = 0.053425 * c77 + 1.;
            const double c94 = 0.0621814 * ( 7.5957 * c80 + 0.8969 * c77 + 0.40955 * c81 + 0.49294 * c82) ;
            const double c95 = 1. / c94;
            const double c96 = std::log1p(c95);
            const double c97 = 0.0621814 * c93 * c96;
            const double c98 = std::pow(c71, 4);
            const double c99 = 0.05137 * c77 + 1.;
            const double c100 = 0.0310907 * ( 14.1189 * c80 + 1.549425 * c77 + 0.84155 * c81 + 0.62517 * c82) ;
            const double c101 = 1. / c100;
            const double c102 = std::log1p(c101);
            const double c103 = c97 - 0.0310907 * c99 * c102;
            const double c104 = c103 * c89;
            const double c105 = ( c74 * c90)  / c92 - c97 + ( c98 * c104)  / c91;
            const double c106 = c67 * c105 + c41 + c59;
            const double c107 = ( 4.55779987234559713728 * ( c12 + c27)  - 2 * c12 * c27)  * std::pow(4.55779987234559713728 * ( c12 + c27)  + 2 * c12 * c27, -1);
            const double c108 = std::pow(c107, 2);
            const double c109 = 0.006 * ( c8 + c23) ;
            const double c110 = c109 / 2. + 1.;
            const double c111 = std::pow(c110, -1);
            const double c112 = c111 * c109;
            const double c113 = std::pow(c107, 6);
            const double c114 = 1.358 * c107 + 2.924 * c108 + ( -8.812 * c108 * c112)  / 2. - 1.39 * c113 + ( 9.142 * c113 * c112)  / 2. + 1.;
            result.e = (rhoa >= eps ? -0.930525736349100025 * c6 * c15 : 0.) + (rhob >= eps ? -0.930525736349100025 * c21 * c30 : 0.) + (rhoa >= eps ?  - c41 * c48 : 0.) + (rhob >= eps ?  - c59 * c66 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c114 : 0.) : 0.);


            if (n < 1)
                return result;

            // First derivatives

            const double c115 = 1.33333333333333333333 * c2;
            const double c116 = attenuation(1, c4);
            const double c117 = std::pow(c3, -2);
            const double c118 = 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            const double c119 = 3.89777708972075395896 * c118;
            const double c120 = 0.15 * (  - c117 * c119) ;
            const double c121 = c116 * c120;
            const double c122 = c5 * c115 + c1 * c121;
            const double c123 = -2.66666666666666666666 * std::pow(rhoa, -3.66666666666666666666);
            const double c124 = gammaaa * c123;
            const double c125 = std::pow(c9, -2);
            const double c126 = 0.004 * c124;
            const double c127 =  - c125 * c126;
            const double c128 = std::pow(c13, -2);
            const double c129 = -1.66666666666666666666 * c7;
            const double c130 = taua * c129;
            const double c131 = 9.11559974469119427457 * (  - c128 * c130) ;
            const double c132 = 0.004028 * ( c10 * c124 + c8 * c127)  + 0.259 * c131;
            const double c133 = std::pow(c32, -0.66666666666666666666);
            const double c134 = -48. * Pi;
            const double c135 = std::pow(c31, 2);
            const double c136 = c134 / c135;
            const double c137 = 0.33333333333333333333 * c133 * c136;
            const double c138 = 0.05137 * c137;
            const double c139 = 0.25 * c137;
            const double c140 = 2. * c36;
            const double c141 = c139 / c140;
            const double c142 = 0.0310907 * ( 14.1189 * c141 + 1.549425 * c137 + 0.84155 * ( c36 * c137 + c33 * c141)  + 0.62517 * 2. * c35 * c139) ;
            const double c143 =  - c142;
            const double c144 = std::pow(c37, 2);
            const double c145 = c143 / c144;
            const double c146 = c38 + 1.;
            const double c147 = c145 / c146;
            const double c148 = 0.0310907 * ( c39 * c138 + c34 * c147) ;
            const double c149 = c40 + rhoa * c148;
            const double c150 = std::pow(c42, -2);
            const double c151 = 0.2 * c124;
            const double c152 =  - c150 * c151;
            const double c153 = 0.2 * ( c43 * c124 + c8 * c152) ;
            const double c154 = std::pow(c14, 3);
            const double c155 = 4. * c154 * c131;
            const double c156 = std::pow(c44, 2);
            const double c157 = 3. * c156 * c153;
            const double c158 =  - 1.437 * 4. * c47 * c153 - 4.535 * c131 - 3.39 * 2. * c14 * c131 + 4.278 * ( c47 * c155 + c46 * c157) ;
            const double c159 = 2. * rhob;
            const double c160 = std::pow(c67, 2);
            const double c161 = c159 / c160;
            const double c162 = -2. * rhob;
            const double c163 = c162 / c160;
            const double c164 = c69 * c161 + c68 * c163;
            const double c165 = 2. * c71 * c161;
            const double c166 = c73 * c164 + c70 * c165;
            const double c167 = std::pow(c76, -0.66666666666666666666);
            const double c168 = std::pow(c75, 2);
            const double c169 = c134 / c168;
            const double c170 = 0.33333333333333333333 * c167 * c169;
            const double c171 = 0.0278125 * c170;
            const double c172 = 0.25 * c170;
            const double c173 = 2. * c80;
            const double c174 = c172 / c173;
            const double c175 = c80 * c170 + c77 * c174;
            const double c176 = 2. * c79 * c172;
            const double c177 = 0.0337738 * ( 10.357 * c174 + 0.905775 * c170 + 0.220065 * c175 + 0.49671 * c176) ;
            const double c178 =  - c177;
            const double c179 = std::pow(c83, 2);
            const double c180 = c178 / c179;
            const double c181 = c84 + 1.;
            const double c182 = c180 / c181;
            const double c183 = c85 * c171 + c78 * c182;
            const double c184 = c89 * c183;
            const double c185 = std::pow(c87, 0.33333333333333333333);
            const double c186 = 1.9999999999999998 * rhob;
            const double c187 = c186 / c160;
            const double c188 = std::pow(c88, 0.33333333333333333333);
            const double c189 = -1.9999999999999998 * rhob;
            const double c190 = c189 / c160;
            const double c191 = 0.5 * ( 1.33333333333333333333 * c185 * c187 + 1.33333333333333333333 * c188 * c190) ;
            const double c192 = 0.0337738 * ( c184 + c86 * c191) ;
            const double c193 = 0.053425 * c170;
            const double c194 = 0.0621814 * ( 7.5957 * c174 + 0.8969 * c170 + 0.40955 * c175 + 0.49294 * c176) ;
            const double c195 =  - c194;
            const double c196 = std::pow(c94, 2);
            const double c197 = c195 / c196;
            const double c198 = c95 + 1.;
            const double c199 = c197 / c198;
            const double c200 = 0.0621814 * ( c96 * c193 + c93 * c199) ;
            const double c201 = std::pow(c71, 3);
            const double c202 = 4. * c201 * c161;
            const double c203 = 0.05137 * c170;
            const double c204 = 0.0310907 * ( 14.1189 * c174 + 1.549425 * c170 + 0.84155 * c175 + 0.62517 * c176) ;
            const double c205 =  - c204;
            const double c206 = std::pow(c100, 2);
            const double c207 = c205 / c206;
            const double c208 = c101 + 1.;
            const double c209 = c207 / c208;
            const double c210 = c200 - 0.0310907 * ( c102 * c203 + c99 * c209) ;
            const double c211 = c89 * c210;
            const double c212 = c211 + c103 * c191;
            const double c213 = ( c90 * c166 + c74 * c192)  / c92 - c200 + ( c104 * c202 + c98 * c212)  / c91;
            const double c214 = c105 + c67 * c213 + c149;
            const double c215 = c27 * std::pow(4.55779987234559713728 * ( c12 + c27)  + 2 * c12 * c27, -1);
            const double c216 = std::pow(c215, 2);
            const double c217 =  - 18.23119948938238854915 * c216 * c130;
            const double c218 = 2. * c107 * c217;
            const double c219 = std::pow(c110, -2);
            const double c220 = 0.006 * c124;
            const double c221 = c220 / 2.;
            const double c222 =  - c219 * c221;
            const double c223 = c109 * c222 + c111 * c220;
            const double c224 = std::pow(c107, 5);
            const double c225 = 6. * c224 * c217;
            const double c226 = 1.358 * c217 + 2.924 * c218 + ( -8.812 * ( c112 * c218 + c108 * c223) )  / 2. - 1.39 * c225 + ( 9.142 * ( c112 * c225 + c113 * c223) )  / 2.;
            const double c227 = 1.33333333333333333333 * c17;
            const double c228 = attenuation(1, c19);
            const double c229 = std::pow(c18, -2);
            const double c230 = 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);
            const double c231 = 3.89777708972075395896 * c230;
            const double c232 = 0.15 * (  - c229 * c231) ;
            const double c233 = c228 * c232;
            const double c234 = c20 * c227 + c16 * c233;
            const double c235 = -2.66666666666666666666 * std::pow(rhob, -3.66666666666666666666);
            const double c236 = gammabb * c235;
            const double c237 = std::pow(c24, -2);
            const double c238 = 0.004 * c236;
            const double c239 =  - c237 * c238;
            const double c240 = std::pow(c28, -2);
            const double c241 = -1.66666666666666666666 * c22;
            const double c242 = taub * c241;
            const double c243 = 9.11559974469119427457 * (  - c240 * c242) ;
            const double c244 = 0.004028 * ( c25 * c236 + c23 * c239)  + 0.259 * c243;
            const double c245 = std::pow(c50, -0.66666666666666666666);
            const double c246 = std::pow(c49, 2);
            const double c247 = c134 / c246;
            const double c248 = 0.33333333333333333333 * c245 * c247;
            const double c249 = 0.05137 * c248;
            const double c250 = 0.25 * c248;
            const double c251 = 2. * c54;
            const double c252 = c250 / c251;
            const double c253 = 0.0310907 * ( 14.1189 * c252 + 1.549425 * c248 + 0.84155 * ( c54 * c248 + c51 * c252)  + 0.62517 * 2. * c53 * c250) ;
            const double c254 =  - c253;
            const double c255 = std::pow(c55, 2);
            const double c256 = c254 / c255;
            const double c257 = c56 + 1.;
            const double c258 = c256 / c257;
            const double c259 = 0.0310907 * ( c57 * c249 + c52 * c258) ;
            const double c260 = c58 + rhob * c259;
            const double c261 = std::pow(c60, -2);
            const double c262 = 0.2 * c236;
            const double c263 =  - c261 * c262;
            const double c264 = 0.2 * ( c61 * c236 + c23 * c263) ;
            const double c265 = std::pow(c29, 3);
            const double c266 = 4. * c265 * c243;
            const double c267 = std::pow(c62, 2);
            const double c268 = 3. * c267 * c264;
            const double c269 =  - 1.437 * 4. * c65 * c264 - 4.535 * c243 - 3.39 * 2. * c29 * c243 + 4.278 * ( c65 * c266 + c64 * c268) ;
            const double c270 = -2. * rhoa;
            const double c271 = c270 / c160;
            const double c272 = 2. * rhoa;
            const double c273 = c272 / c160;
            const double c274 = c69 * c271 + c68 * c273;
            const double c275 = 2. * c71 * c271;
            const double c276 = c73 * c274 + c70 * c275;
            const double c277 = -1.9999999999999998 * rhoa;
            const double c278 = c277 / c160;
            const double c279 = 1.9999999999999998 * rhoa;
            const double c280 = c279 / c160;
            const double c281 = 0.5 * ( 1.33333333333333333333 * c185 * c278 + 1.33333333333333333333 * c188 * c280) ;
            const double c282 = 0.0337738 * ( c184 + c86 * c281) ;
            const double c283 = 4. * c201 * c271;
            const double c284 = c211 + c103 * c281;
            const double c285 = ( c90 * c276 + c74 * c282)  / c92 - c200 + ( c104 * c283 + c98 * c284)  / c91;
            const double c286 = c105 + c67 * c285 + c260;
            const double c287 = c12 * std::pow(4.55779987234559713728 * ( c27 + c12)  + 2 * c27 * c12, -1);
            const double c288 = std::pow(c287, 2);
            const double c289 =  - 18.23119948938238854915 * c288 * c242;
            const double c290 = 2. * c107 * c289;
            const double c291 = 0.006 * c236;
            const double c292 = c291 / 2.;
            const double c293 =  - c219 * c292;
            const double c294 = c109 * c293 + c111 * c291;
            const double c295 = 6. * c224 * c289;
            const double c296 = 1.358 * c289 + 2.924 * c290 + ( -8.812 * ( c112 * c290 + c108 * c294) )  / 2. - 1.39 * c295 + ( 9.142 * ( c112 * c295 + c113 * c294) )  / 2.;
            const double c297 = 0.004 * c7;
            const double c298 =  - c125 * c297;
            const double c299 = 0.004028 * ( c10 * c7 + c8 * c298) ;
            const double c300 = 0.2 * c7;
            const double c301 =  - c150 * c300;
            const double c302 = 0.2 * ( c43 * c7 + c8 * c301) ;
            const double c303 = 3. * c156 * c302;
            const double c304 =  - 1.437 * 4. * c47 * c302 + 4.278 * c46 * c303;
            const double c305 = 0.006 * c7;
            const double c306 = c305 / 2.;
            const double c307 =  - c219 * c306;
            const double c308 = c109 * c307 + c111 * c305;
            const double c309 = ( -8.812 * c108 * c308)  / 2. + ( 9.142 * c113 * c308)  / 2.;
            const double c310 = 0.004 * c22;
            const double c311 =  - c237 * c310;
            const double c312 = 0.004028 * ( c25 * c22 + c23 * c311) ;
            const double c313 = 0.2 * c22;
            const double c314 =  - c261 * c313;
            const double c315 = 0.2 * ( c61 * c22 + c23 * c314) ;
            const double c316 = 3. * c267 * c315;
            const double c317 =  - 1.437 * 4. * c65 * c315 + 4.278 * c64 * c316;
            const double c318 = 0.006 * c22;
            const double c319 = c318 / 2.;
            const double c320 =  - c219 * c319;
            const double c321 = c109 * c320 + c111 * c318;
            const double c322 = ( -8.812 * c108 * c321)  / 2. + ( 9.142 * c113 * c321)  / 2.;
            const double c323 = 9.11559974469119427457 * (  - c128 * c11) ;
            const double c324 = 0.259 * c323;
            const double c325 = 4. * c154 * c323;
            const double c326 =  - 4.535 * c323 - 3.39 * 2. * c14 * c323 + 4.278 * c47 * c325;
            const double c327 =  - 18.23119948938238854915 * c216 * c11;
            const double c328 = 2. * c107 * c327;
            const double c329 = 6. * c224 * c327;
            const double c330 = 1.358 * c327 + 2.924 * c328 + ( -8.812 * c112 * c328)  / 2. - 1.39 * c329 + ( 9.142 * c112 * c329)  / 2.;
            const double c331 = 9.11559974469119427457 * (  - c240 * c26) ;
            const double c332 = 0.259 * c331;
            const double c333 = 4. * c265 * c331;
            const double c334 =  - 4.535 * c331 - 3.39 * 2. * c29 * c331 + 4.278 * c65 * c333;
            const double c335 =  - 18.23119948938238854915 * c288 * c26;
            const double c336 = 2. * c107 * c335;
            const double c337 = 6. * c224 * c335;
            const double c338 = 1.358 * c335 + 2.924 * c336 + ( -8.812 * c112 * c336)  / 2. - 1.39 * c337 + ( 9.142 * c112 * c337)  / 2.;
            if (rhoa >= eps)
                result.de_dra = (rhoa >= eps ? -0.930525736349100025 * ( c15 * c122 + c6 * c132)  : 0.) + (rhoa >= eps ?  - ( c48 * c149 + c41 * c158)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c214 + c106 * c226 : 0.) : 0.);
            if (rhob >= eps)
                result.de_drb = (rhob >= eps ? -0.930525736349100025 * ( c30 * c234 + c21 * c244)  : 0.) + (rhob >= eps ?  - ( c66 * c260 + c59 * c269)  : 0.) + (rhoa >= eps ? (rhob >= eps ? c114 * c286 + c106 * c296 : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.de_dgaa = (rhoa >= eps ? -0.930525736349100025 * c6 * c299 : 0.) + (rhoa >= eps ?  - c41 * c304 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c309 : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.de_dgbb = (rhob >= eps ? -0.930525736349100025 * c21 * c312 : 0.) + (rhob >= eps ?  - c59 * c317 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c322 : 0.) : 0.);
            if (tau_a)
                result.de_dta = (rhoa >= eps ? -0.930525736349100025 * c6 * c324 : 0.) + (rhoa >= eps ?  - c41 * c326 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c330 : 0.) : 0.);
            if (tau_b)
                result.de_dtb = (rhob >= eps ? -0.930525736349100025 * c21 * c332 : 0.) + (rhob >= eps ?  - c59 * c334 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * c338 : 0.) : 0.);


            if (n < 2)
                return result;

            // Second derivatives

            const double c339 = gammaaa * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhoa, -4.66666666666666666666);
            const double c340 = std::pow(c9, -3);
            const double c341 = std::pow(c13, -3);
            const double c342 = taua * -1.66666666666666666666 * c123;
            const double c343 = 9.11559974469119427457 * (  - ( c130 * -2. * c341 * c130 + c128 * c342) ) ;
            const double c344 = 0.33333333333333333333 * ( c136 * -0.66666666666666666666 * std::pow(c32, -1.66666666666666666666) * c136 + c133 * (  - 2. * c31 * Pi * c134)  / std::pow(c135, 2)) ;
            const double c345 = 0.25 * c344;
            const double c346 = c345 / c140 - ( 2. * c141 * c139)  / std::pow(c140, 2);
            const double c347 = c148 + c148 + rhoa * 0.0310907 * ( c138 * c147 + c39 * 0.05137 * c344 + c147 * c138 + c34 * ( ( (  - 0.0310907 * ( 14.1189 * c346 + 1.549425 * c344 + 0.84155 * ( c137 * c141 + c36 * c344 + c141 * c137 + c33 * c346)  + 0.62517 * 2. * ( std::pow(c139, 2) + c35 * c345) ) )  / c144 - ( 2. * c37 * c142 * c143)  / std::pow(c144, 2))  / c146 - std::pow(c145, 2) / std::pow(c146, 2)) ) ;
            const double c348 = std::pow(c42, -3);
            const double c349 = 0.2 * ( c124 * c152 + c43 * c339 + c152 * c124 + c8 * (  - ( c151 * -2. * c348 * c151 + c150 * 0.2 * c339) ) ) ;
            const double c350 = 2. * c67;
            const double c351 = c350 * c159;
            const double c352 = std::pow(c160, 2);
            const double c353 = (  - c351)  / c352;
            const double c354 = c350 * c162;
            const double c355 = 0.33333333333333333333 * ( c169 * -0.66666666666666666666 * std::pow(c76, -1.66666666666666666666) * c169 + c167 * (  - 2. * c75 * Pi * c134)  / std::pow(c168, 2)) ;
            const double c356 = 0.25 * c355;
            const double c357 = c356 / c173 - ( 2. * c174 * c172)  / std::pow(c173, 2);
            const double c358 = c170 * c174 + c80 * c355 + c174 * c170 + c77 * c357;
            const double c359 = 2. * ( std::pow(c172, 2) + c79 * c356) ;
            const double c360 = c89 * ( c171 * c182 + c85 * 0.0278125 * c355 + c182 * c171 + c78 * ( ( (  - 0.0337738 * ( 10.357 * c357 + 0.905775 * c355 + 0.220065 * c358 + 0.49671 * c359) )  / c179 - ( 2. * c83 * c177 * c178)  / std::pow(c179, 2))  / c181 - std::pow(c180, 2) / std::pow(c181, 2)) ) ;
            const double c361 = c191 * c183;
            const double c362 = std::pow(c87, -0.66666666666666666666);
            const double c363 = c350 * c186;
            const double c364 = std::pow(c88, -0.66666666666666666666);
            const double c365 = c350 * c189;
            const double c366 = 0.5 * ( 1.33333333333333333333 * ( c187 * 0.33333333333333333333 * c362 * c187 + c185 * (  - c363)  / c352)  + 1.33333333333333333333 * ( c190 * 0.33333333333333333333 * c364 * c190 + c188 * (  - c365)  / c352) ) ;
            const double c367 = 0.0621814 * ( c193 * c199 + c96 * 0.053425 * c355 + c199 * c193 + c93 * ( ( (  - 0.0621814 * ( 7.5957 * c357 + 0.8969 * c355 + 0.40955 * c358 + 0.49294 * c359) )  / c196 - ( 2. * c94 * c194 * c195)  / std::pow(c196, 2))  / c198 - std::pow(c197, 2) / std::pow(c198, 2)) ) ;
            const double c368 = c89 * ( c367 - 0.0310907 * ( c203 * c209 + c102 * 0.05137 * c355 + c209 * c203 + c99 * ( ( (  - 0.0310907 * ( 14.1189 * c357 + 1.549425 * c355 + 0.84155 * c358 + 0.62517 * c359) )  / c206 - ( 2. * c100 * c204 * c205)  / std::pow(c206, 2))  / c208 - std::pow(c207, 2) / std::pow(c208, 2)) ) ) ;
            const double c369 = c191 * c210;
            const double c370 = std::pow(4.55779987234559713728 * ( c12 + c27)  + 2. * c12 * c27, -2);
            const double c371 = c27 * ( 2. * c27 + 4.55779987234559713728)  * c370;
            const double c372 =  - 18.23119948938238854915 * ( c130 * 2. * c215 * (  - c371 * c130)  + c216 * c342) ;
            const double c373 = 2. * ( std::pow(c217, 2) + c107 * c372) ;
            const double c374 = std::pow(c110, -3);
            const double c375 = 0.006 * c339;
            const double c376 = c222 * c220 + c109 * (  - ( c221 * -2. * c374 * c221 + c219 * c375 / 2.) )  + c220 * c222 + c111 * c375;
            const double c377 = std::pow(c107, 4);
            const double c378 = 6. * ( c217 * 5. * c377 * c217 + c224 * c372) ;
            const double c379 = 2. / c160;
            const double c380 = c379 - c351 / c352;
            const double c381 = c183 * c281 + c360;
            const double c382 = 0.33333333333333333333 * c362 * c278;
            const double c383 = 1.9999999999999998 / c160;
            const double c384 = 0.33333333333333333333 * c364 * c280;
            const double c385 = 0.5 * ( 1.33333333333333333333 * ( c187 * c382 + c185 * ( c383 - c363 / c352) )  + 1.33333333333333333333 * ( c190 * c384 + c188 * (  - ( c383 + c365 / c352) ) ) ) ;
            const double c386 = 3. * c72 * c271;
            const double c387 = c210 * c281 + c368;
            const double c388 = c12 * c370;
            const double c389 =  - 18.23119948938238854915 * c130 * 2. * c215 * 4.55779987234559713728 * c388 * c242;
            const double c390 = 2. * ( c217 * c289 + c107 * c389) ;
            const double c391 = -2. * c374 * c292;
            const double c392 = c222 * c291 + c109 * (  - c221 * c391)  + c220 * c293;
            const double c393 = 5. * c377 * c289;
            const double c394 = 6. * ( c217 * c393 + c224 * c389) ;
            const double c395 = -2. * c340 * c297;
            const double c396 = -2. * c348 * c300;
            const double c397 = 0.2 * ( c124 * c301 + c43 * c123 + c152 * c7 + c8 * (  - ( c151 * c396 + c150 * 0.2 * c123) ) ) ;
            const double c398 = 2. * c44 * c302;
            const double c399 = -2. * c374 * c306;
            const double c400 = 0.006 * c123;
            const double c401 = c222 * c305 + c109 * (  - ( c221 * c399 + c219 * c400 / 2.) )  + c220 * c307 + c111 * c400;
            const double c402 = -2. * c374 * c319;
            const double c403 = c222 * c318 + c109 * (  - c221 * c402)  + c220 * c320;
            const double c404 = -2. * c341 * c11;
            const double c405 = 9.11559974469119427457 * (  - ( c130 * c404 + c128 * c129) ) ;
            const double c406 = 3. * c45 * c323;
            const double c407 = 2. * c215 * (  - c371 * c11) ;
            const double c408 =  - 18.23119948938238854915 * ( c130 * c407 + c216 * c129) ;
            const double c409 = 2. * ( c217 * c327 + c107 * c408) ;
            const double c410 = 5. * c377 * c327;
            const double c411 = 6. * ( c217 * c410 + c224 * c408) ;
            const double c412 = 2. * c215 * 4.55779987234559713728 * c388 * c26;
            const double c413 =  - 18.23119948938238854915 * c130 * c412;
            const double c414 = 2. * ( c217 * c335 + c107 * c413) ;
            const double c415 = 5. * c377 * c335;
            const double c416 = 6. * ( c217 * c415 + c224 * c413) ;
            const double c417 = gammabb * -2.66666666666666666666 * -3.66666666666666666666 * std::pow(rhob, -4.66666666666666666666);
            const double c418 = std::pow(c24, -3);
            const double c419 = std::pow(c28, -3);
            const double c420 = taub * -1.66666666666666666666 * c235;
            const double c421 = 9.11559974469119427457 * (  - ( c242 * -2. * c419 * c242 + c240 * c420) ) ;
            const double c422 = 0.33333333333333333333 * ( c247 * -0.66666666666666666666 * std::pow(c50, -1.66666666666666666666) * c247 + c245 * (  - 2. * c49 * Pi * c134)  / std::pow(c246, 2)) ;
            const double c423 = 0.25 * c422;
            const double c424 = c423 / c251 - ( 2. * c252 * c250)  / std::pow(c251, 2);
            const double c425 = c259 + c259 + rhob * 0.0310907 * ( c249 * c258 + c57 * 0.05137 * c422 + c258 * c249 + c52 * ( ( (  - 0.0310907 * ( 14.1189 * c424 + 1.549425 * c422 + 0.84155 * ( c248 * c252 + c54 * c422 + c252 * c248 + c51 * c424)  + 0.62517 * 2. * ( std::pow(c250, 2) + c53 * c423) ) )  / c255 - ( 2. * c55 * c253 * c254)  / std::pow(c255, 2))  / c257 - std::pow(c256, 2) / std::pow(c257, 2)) ) ;
            const double c426 = std::pow(c60, -3);
            const double c427 = 0.2 * ( c236 * c263 + c61 * c417 + c263 * c236 + c23 * (  - ( c262 * -2. * c426 * c262 + c261 * 0.2 * c417) ) ) ;
            const double c428 = (  - c350 * c270)  / c352;
            const double c429 = 0.5 * ( 1.33333333333333333333 * ( c278 * c382 + c185 * (  - c350 * c277)  / c352)  + 1.33333333333333333333 * ( c280 * c384 + c188 * (  - c350 * c279)  / c352) ) ;
            const double c430 = std::pow(4.55779987234559713728 * ( c27 + c12)  + 2. * c27 * c12, -2);
            const double c431 = c12 * ( 2. * c12 + 4.55779987234559713728)  * c430;
            const double c432 =  - 18.23119948938238854915 * ( c242 * 2. * c287 * (  - c431 * c242)  + c288 * c420) ;
            const double c433 = 2. * ( std::pow(c289, 2) + c107 * c432) ;
            const double c434 = 0.006 * c417;
            const double c435 = c293 * c291 + c109 * (  - ( c292 * c391 + c219 * c434 / 2.) )  + c291 * c293 + c111 * c434;
            const double c436 = 6. * ( c289 * c393 + c224 * c432) ;
            const double c437 = c293 * c305 + c109 * (  - c292 * c399)  + c291 * c307;
            const double c438 = -2. * c418 * c310;
            const double c439 = -2. * c426 * c313;
            const double c440 = 0.2 * ( c236 * c314 + c61 * c235 + c263 * c22 + c23 * (  - ( c262 * c439 + c261 * 0.2 * c235) ) ) ;
            const double c441 = 2. * c62 * c315;
            const double c442 = 0.006 * c235;
            const double c443 = c293 * c318 + c109 * (  - ( c292 * c402 + c219 * c442 / 2.) )  + c291 * c320 + c111 * c442;
            const double c444 =  - 18.23119948938238854915 * c242 * 2. * c287 * 4.55779987234559713728 * c27 * c430 * c11;
            const double c445 = 2. * ( c289 * c327 + c107 * c444) ;
            const double c446 = 6. * ( c289 * c410 + c224 * c444) ;
            const double c447 = -2. * c419 * c26;
            const double c448 = 9.11559974469119427457 * (  - ( c242 * c447 + c240 * c241) ) ;
            const double c449 = 3. * c63 * c331;
            const double c450 = 2. * c287 * (  - c431 * c26) ;
            const double c451 =  - 18.23119948938238854915 * ( c242 * c450 + c288 * c241) ;
            const double c452 = 2. * ( c289 * c335 + c107 * c451) ;
            const double c453 = 6. * ( c289 * c415 + c224 * c451) ;
            const double c454 = 0.2 * ( c7 * c301 + c301 * c7 + c8 * (  - c300 * c396) ) ;
            const double c455 = c307 * c305 + c109 * (  - c306 * c399)  + c305 * c307;
            const double c456 = c307 * c318 + c109 * (  - c306 * c402)  + c305 * c320;
            const double c457 = 0.2 * ( c22 * c314 + c314 * c22 + c23 * (  - c313 * c439) ) ;
            const double c458 = c320 * c318 + c109 * (  - c319 * c402)  + c318 * c320;
            const double c459 = 9.11559974469119427457 * (  - c11 * c404) ;
            const double c460 =  - 18.23119948938238854915 * c11 * c407;
            const double c461 = 2. * ( std::pow(c327, 2) + c107 * c460) ;
            const double c462 = 6. * ( c327 * c410 + c224 * c460) ;
            const double c463 =  - 18.23119948938238854915 * c11 * c412;
            const double c464 = 2. * ( c327 * c335 + c107 * c463) ;
            const double c465 = 6. * ( c327 * c415 + c224 * c463) ;
            const double c466 = 9.11559974469119427457 * (  - c26 * c447) ;
            const double c467 =  - 18.23119948938238854915 * c26 * c450;
            const double c468 = 2. * ( std::pow(c335, 2) + c107 * c467) ;
            const double c469 = 6. * ( c335 * c415 + c224 * c467) ;
            if (rhoa >= eps)
                result.d2e_drara = (rhoa >= eps ? -0.930525736349100025 * ( c122 * c132 + c15 * ( c115 * c121 + c5 * 1.33333333333333333333 * c118 + c121 * c115 + c1 * ( c120 * attenuation(2, c4) * c120 + c116 * 0.15 * (  - ( c119 * -2. * std::pow(c3, -3) * c119 + c117 * 3.89777708972075395896 * 0.33333333333333333333 * -0.66666666666666666666 * c11) ) ) )  + c132 * c122 + c6 * ( 0.004028 * ( c124 * c127 + c10 * c339 + c127 * c124 + c8 * (  - ( c126 * -2. * c340 * c126 + c125 * 0.004 * c339) ) )  + 0.259 * c343) )  : 0.) + (rhoa >= eps ?  - ( c149 * c158 + c48 * c347 + c158 * c149 + c41 * (  - 1.437 * 4. * ( c153 * c157 + c47 * c349)  - 4.535 * c343 - 3.39 * 2. * ( std::pow(c131, 2) + c14 * c343)  + 4.278 * ( c155 * c157 + c47 * 4. * ( c131 * 3. * c45 * c131 + c154 * c343)  + c157 * c155 + c46 * 3. * ( c153 * 2. * c44 * c153 + c156 * c349) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c214 * c226 + c114 * ( c213 + c213 + c67 * ( ( c166 * c192 + c90 * ( c164 * c165 + c73 * ( c161 * c163 + c69 * c353 + c163 * c161 + c68 * (  - c354)  / c352)  + c165 * c164 + c70 * 2. * ( std::pow(c161, 2) + c71 * c353) )  + c192 * c166 + c74 * 0.0337738 * ( c183 * c191 + c360 + c361 + c86 * c366) )  / c92 - c367 + ( c202 * c212 + c104 * 4. * ( c161 * 3. * c72 * c161 + c201 * c353)  + c212 * c202 + c98 * ( c210 * c191 + c368 + c369 + c103 * c366) )  / c91)  + c347)  + c226 * c214 + c106 * ( 1.358 * c372 + 2.924 * c373 + ( -8.812 * ( c218 * c223 + c112 * c373 + c223 * c218 + c108 * c376) )  / 2. - 1.39 * c378 + ( 9.142 * ( c225 * c223 + c112 * c378 + c223 * c225 + c113 * c376) )  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && rhob >= eps)
                result.d2e_drarb = (rhoa >= eps ? (rhob >= eps ? c214 * c296 + c114 * ( c285 + c213 + c67 * ( ( c166 * c282 + c90 * ( c164 * c275 + c73 * ( c161 * c273 + c69 * c380 + c163 * c271 + c68 * (  - ( c379 + c354 / c352) ) )  + c165 * c274 + c70 * 2. * ( c161 * c271 + c71 * c380) )  + c192 * c276 + c74 * 0.0337738 * ( c381 + c361 + c86 * c385) )  / c92 - c367 + ( c202 * c284 + c104 * 4. * ( c161 * c386 + c201 * c380)  + c212 * c283 + c98 * ( c387 + c369 + c103 * c385) )  / c91) )  + c226 * c286 + c106 * ( 1.358 * c389 + 2.924 * c390 + ( -8.812 * ( c218 * c294 + c112 * c390 + c223 * c290 + c108 * c392) )  / 2. - 1.39 * c394 + ( 9.142 * ( c225 * c294 + c112 * c394 + c223 * c295 + c113 * c392) )  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammaaa >= eps_gamma)
                result.d2e_dragaa = (rhoa >= eps ? -0.930525736349100025 * ( c122 * c299 + c6 * 0.004028 * ( c124 * c298 + c10 * c123 + c127 * c7 + c8 * (  - ( c126 * c395 + c125 * 0.004 * c123) ) ) )  : 0.) + (rhoa >= eps ?  - ( c149 * c304 + c41 * (  - 1.437 * 4. * ( c153 * c303 + c47 * c397)  + 4.278 * ( c155 * c303 + c46 * 3. * ( c153 * c398 + c156 * c397) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c214 * c309 + c106 * ( ( -8.812 * ( c218 * c308 + c108 * c401) )  / 2. + ( 9.142 * ( c225 * c308 + c113 * c401) )  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && gammabb >= eps_gamma)
                result.d2e_dragbb = (rhoa >= eps ? (rhob >= eps ? c214 * c322 + c106 * ( ( -8.812 * ( c218 * c321 + c108 * c403) )  / 2. + ( 9.142 * ( c225 * c321 + c113 * c403) )  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && tau_a)
                result.d2e_drata = (rhoa >= eps ? -0.930525736349100025 * ( c122 * c324 + c6 * 0.259 * c405)  : 0.) + (rhoa >= eps ?  - ( c149 * c326 + c41 * (  - 4.535 * c405 - 3.39 * 2. * ( c131 * c323 + c14 * c405)  + 4.278 * ( c47 * 4. * ( c131 * c406 + c154 * c405)  + c157 * c325) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c214 * c330 + c106 * ( 1.358 * c408 + 2.924 * c409 + ( -8.812 * ( c112 * c409 + c223 * c328) )  / 2. - 1.39 * c411 + ( 9.142 * ( c112 * c411 + c223 * c329) )  / 2.)  : 0.) : 0.);
            if (rhoa >= eps && tau_b)
                result.d2e_dratb = (rhoa >= eps ? (rhob >= eps ? c214 * c338 + c106 * ( 1.358 * c413 + 2.924 * c414 + ( -8.812 * ( c112 * c414 + c223 * c336) )  / 2. - 1.39 * c416 + ( 9.142 * ( c112 * c416 + c223 * c337) )  / 2.)  : 0.) : 0.);
            if (rhob >= eps)
                result.d2e_drbrb = (rhob >= eps ? -0.930525736349100025 * ( c234 * c244 + c30 * ( c227 * c233 + c20 * 1.33333333333333333333 * c230 + c233 * c227 + c16 * ( c232 * attenuation(2, c19) * c232 + c228 * 0.15 * (  - ( c231 * -2. * std::pow(c18, -3) * c231 + c229 * 3.89777708972075395896 * 0.33333333333333333333 * -0.66666666666666666666 * c26) ) ) )  + c244 * c234 + c21 * ( 0.004028 * ( c236 * c239 + c25 * c417 + c239 * c236 + c23 * (  - ( c238 * -2. * c418 * c238 + c237 * 0.004 * c417) ) )  + 0.259 * c421) )  : 0.) + (rhob >= eps ?  - ( c260 * c269 + c66 * c425 + c269 * c260 + c59 * (  - 1.437 * 4. * ( c264 * c268 + c65 * c427)  - 4.535 * c421 - 3.39 * 2. * ( std::pow(c243, 2) + c29 * c421)  + 4.278 * ( c266 * c268 + c65 * 4. * ( c243 * 3. * c63 * c243 + c265 * c421)  + c268 * c266 + c64 * 3. * ( c264 * 2. * c62 * c264 + c267 * c427) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c286 * c296 + c114 * ( c285 + c285 + c67 * ( ( c276 * c282 + c90 * ( c274 * c275 + c73 * ( c271 * c273 + c69 * c428 + c273 * c271 + c68 * (  - c350 * c272)  / c352)  + c275 * c274 + c70 * 2. * ( std::pow(c271, 2) + c71 * c428) )  + c282 * c276 + c74 * 0.0337738 * ( c381 + c281 * c183 + c86 * c429) )  / c92 - c367 + ( c283 * c284 + c104 * 4. * ( c271 * c386 + c201 * c428)  + c284 * c283 + c98 * ( c387 + c281 * c210 + c103 * c429) )  / c91)  + c425)  + c296 * c286 + c106 * ( 1.358 * c432 + 2.924 * c433 + ( -8.812 * ( c290 * c294 + c112 * c433 + c294 * c290 + c108 * c435) )  / 2. - 1.39 * c436 + ( 9.142 * ( c295 * c294 + c112 * c436 + c294 * c295 + c113 * c435) )  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammaaa >= eps_gamma)
                result.d2e_drbgaa = (rhoa >= eps ? (rhob >= eps ? c286 * c309 + c106 * ( ( -8.812 * ( c290 * c308 + c108 * c437) )  / 2. + ( 9.142 * ( c295 * c308 + c113 * c437) )  / 2.)  : 0.) : 0.);
            if (rhob >= eps && gammabb >= eps_gamma)
                result.d2e_drbgbb = (rhob >= eps ? -0.930525736349100025 * ( c234 * c312 + c21 * 0.004028 * ( c236 * c311 + c25 * c235 + c239 * c22 + c23 * (  - ( c238 * c438 + c237 * 0.004 * c235) ) ) )  : 0.) + (rhob >= eps ?  - ( c260 * c317 + c59 * (  - 1.437 * 4. * ( c264 * c316 + c65 * c440)  + 4.278 * ( c266 * c316 + c64 * 3. * ( c264 * c441 + c267 * c440) ) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c286 * c322 + c106 * ( ( -8.812 * ( c290 * c321 + c108 * c443) )  / 2. + ( 9.142 * ( c295 * c321 + c113 * c443) )  / 2.)  : 0.) : 0.);
            if (rhob >= eps && tau_a)
                result.d2e_drbta = (rhoa >= eps ? (rhob >= eps ? c286 * c330 + c106 * ( 1.358 * c444 + 2.924 * c445 + ( -8.812 * ( c112 * c445 + c294 * c328) )  / 2. - 1.39 * c446 + ( 9.142 * ( c112 * c446 + c294 * c329) )  / 2.)  : 0.) : 0.);
            if (rhob >= eps && tau_b)
                result.d2e_drbtb = (rhob >= eps ? -0.930525736349100025 * ( c234 * c332 + c21 * 0.259 * c448)  : 0.) + (rhob >= eps ?  - ( c260 * c334 + c59 * (  - 4.535 * c448 - 3.39 * 2. * ( c243 * c331 + c29 * c448)  + 4.278 * ( c65 * 4. * ( c243 * c449 + c265 * c448)  + c268 * c333) ) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c286 * c338 + c106 * ( 1.358 * c451 + 2.924 * c452 + ( -8.812 * ( c112 * c452 + c294 * c336) )  / 2. - 1.39 * c453 + ( 9.142 * ( c112 * c453 + c294 * c337) )  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma)
                result.d2e_dgaagaa = (rhoa >= eps ? -0.930525736349100025 * c6 * 0.004028 * ( c7 * c298 + c298 * c7 + c8 * (  - c297 * c395) )  : 0.) + (rhoa >= eps ?  - c41 * (  - 1.437 * 4. * ( c302 * c303 + c47 * c454)  + 4.278 * c46 * 3. * ( c302 * c398 + c156 * c454) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( ( -8.812 * c108 * c455)  / 2. + ( 9.142 * c113 * c455)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && gammabb >= eps_gamma)
                result.d2e_dgaagbb = (rhoa >= eps ? (rhob >= eps ? c106 * ( ( -8.812 * c108 * c456)  / 2. + ( 9.142 * c113 * c456)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_a)
                result.d2e_dgaata = (rhoa >= eps ?  - c41 * 4.278 * c303 * c325 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( ( -8.812 * c308 * c328)  / 2. + ( 9.142 * c308 * c329)  / 2.)  : 0.) : 0.);
            if (gammaaa >= eps_gamma && tau_b)
                result.d2e_dgaatb = (rhoa >= eps ? (rhob >= eps ? c106 * ( ( -8.812 * c308 * c336)  / 2. + ( 9.142 * c308 * c337)  / 2.)  : 0.) : 0.);
            if (gammabb >= eps_gamma)
                result.d2e_dgbbgbb = (rhob >= eps ? -0.930525736349100025 * c21 * 0.004028 * ( c22 * c311 + c311 * c22 + c23 * (  - c310 * c438) )  : 0.) + (rhob >= eps ?  - c59 * (  - 1.437 * 4. * ( c315 * c316 + c65 * c457)  + 4.278 * c64 * 3. * ( c315 * c441 + c267 * c457) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( ( -8.812 * c108 * c458)  / 2. + ( 9.142 * c113 * c458)  / 2.)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_a)
                result.d2e_dgbbta = (rhoa >= eps ? (rhob >= eps ? c106 * ( ( -8.812 * c321 * c328)  / 2. + ( 9.142 * c321 * c329)  / 2.)  : 0.) : 0.);
            if (gammabb >= eps_gamma && tau_b)
                result.d2e_dgbbtb = (rhob >= eps ?  - c59 * 4.278 * c316 * c333 : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( ( -8.812 * c321 * c336)  / 2. + ( 9.142 * c321 * c337)  / 2.)  : 0.) : 0.);
            if (tau_a)
                result.d2e_dtata = (rhoa >= eps ? -0.930525736349100025 * c6 * 0.259 * c459 : 0.) + (rhoa >= eps ?  - c41 * (  - 4.535 * c459 - 3.39 * 2. * ( std::pow(c323, 2) + c14 * c459)  + 4.278 * c47 * 4. * ( c323 * c406 + c154 * c459) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( 1.358 * c460 + 2.924 * c461 + ( -8.812 * c112 * c461)  / 2. - 1.39 * c462 + ( 9.142 * c112 * c462)  / 2.)  : 0.) : 0.);
            if (tau_a && tau_b)
                result.d2e_dtatb = (rhoa >= eps ? (rhob >= eps ? c106 * ( 1.358 * c463 + 2.924 * c464 + ( -8.812 * c112 * c464)  / 2. - 1.39 * c465 + ( 9.142 * c112 * c465)  / 2.)  : 0.) : 0.);
            if (tau_b)
                result.d2e_dtbtb = (rhob >= eps ? -0.930525736349100025 * c21 * 0.259 * c466 : 0.) + (rhob >= eps ?  - c59 * (  - 4.535 * c466 - 3.39 * 2. * ( std::pow(c331, 2) + c29 * c466)  + 4.278 * c65 * 4. * ( c331 * c449 + c265 * c466) )  : 0.) + (rhoa >= eps ? (rhob >= eps ? c106 * ( 1.358 * c467 + 2.924 * c468 + ( -8.812 * c112 * c468)  / 2. - 1.39 * c469 + ( 9.142 * c112 * c469)  / 2.)  : 0.) : 0.);


            return result;
        }
    }
}

