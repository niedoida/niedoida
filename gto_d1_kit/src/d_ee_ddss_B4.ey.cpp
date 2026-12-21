/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2020_2(const double ae,
                         const double xA,
                         const double yA,
                         const double zA,
                         const double be,
                         const double xB,
                         const double yB,
                         const double zB,
                         const double ce,
                         const double xC,
                         const double yC,
                         const double zC,
                         const double de,
                         const double xD,
                         const double yD,
                         const double zD,
                         const double* const bs,
                         double* const gx,
                         double* const gy,
                         double* const gz)
{
    const double q = ce + de;
    const double cnst0 = 1 / (2 * q);
    const double p = ae + be;
    const double C4498 = p * q;
    const double C4499 = p + q;
    const double cnst1 = 1 / (C4498 * (std::sqrt(C4499)));
    const double C7165 = std::pow(Pi, 2.5);
    const double C7213 = 4 * C7165;
    const double cnst2 = 1 / p;
    const double xAB = xA - xB;
    const double C7163 = bs[0];
    const double cnst4 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst10 =
        -(((ce * de) * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst10);
    const double C7164 = ae * be;
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C7164 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C7261 = kcd * (kab * C7164);
    const double C7291 = C7163 * C7261;
    const double C7162 = C4499 * p;
    const double cnst19 = 1 / C7162;
    const double C7149 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double C7160 = bs[1];
    const double C7147 = C4498 * be;
    const double C7260 = kcd * (kab * C7147);
    const double C7290 = C7160 * C7260;
    const double cnst30 =
        ((((C7149 * C7290) * cnst19) - ((xAB * C7291) * cnst2)) * C7213) *
        cnst1;
    const double C911 = -cnst30;
    const double C4315 = C911 * cnst0;
    const double C4295 = be * zAB;
    const double C4344 = C4295 + (de * zCD);
    const double C7155 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C7294 = C7160 * C7261;
    const double C7176 = bs[2];
    const double C7293 = C7176 * C7260;
    const double cnst45 =
        ((((C7149 * C7293) * cnst19) - ((xAB * C7294) * cnst2)) * C7213) *
        cnst1;
    const double C4504 = -cnst45;
    const double C7200 = (C4504 * C4498) * cnst19;
    const double C1298 = -(((C911 * C4295) * cnst2) + (C7155 * C7200));
    const double cnst48 = C1298 * cnst4;
    const double C7151 = 2 * p;
    const double cnst51 = 1 / C7151;
    const double C7289 = (C911 - C7200) * cnst51;
    const double C7297 = C7176 * C7261;
    const double C7181 = bs[3];
    const double C7296 = C7181 * C7260;
    const double cnst62 =
        ((((C7149 * C7296) * cnst19) - ((xAB * C7297) * cnst2)) * C7213) *
        cnst1;
    const double C5018 = -cnst62;
    const double C7231 = (C5018 * C4498) * cnst19;
    const double C4534 = -(((C4504 * C4295) * cnst2) + (C7155 * C7231));
    const double cnst66 = (C4534 * C4498) * cnst19;
    const double C514 = C7289 - (((C1298 * C4295) * cnst2) + (C7155 * cnst66));
    const double C4303 = C514 * cnst0;
    const double C546 = (C4315 - (C4344 * cnst48)) - (C7151 * C4303);
    const double C4313 = C546 * cnst0;
    const double C4292 = be * yAB;
    const double C4342 = C4292 + (de * yCD);
    const double C7153 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double C1105 = -(((C911 * C4292) * cnst2) + (C7153 * C7200));
    const double C4337 = C1105 * cnst0;
    const double C803 = -(((C1298 * C4292) * cnst2) + (C7153 * cnst66));
    const double C4336 = C803 * cnst4;
    const double C7295 = (C4504 - C7231) * cnst51;
    const double C7300 = C7181 * C7261;
    const double C7184 = bs[4];
    const double C7299 = C7184 * C7260;
    const double cnst98 =
        ((((C7149 * C7299) * cnst19) - ((xAB * C7300) * cnst2)) * C7213) *
        cnst1;
    const double C5254 = -cnst98;
    const double C7240 = (C5254 * C4498) * cnst19;
    const double C5147 = -(((C5018 * C4295) * cnst2) + (C7155 * C7240));
    const double cnst102 = (C5147 * C4498) * cnst19;
    const double C4695 =
        C7295 - (((C4534 * C4295) * cnst2) + (C7155 * cnst102));
    const double C7218 = (C4695 * C4498) * cnst19;
    const double C1270 = -(((C514 * C4292) * cnst2) + (C7153 * C7218));
    const double C4333 = C1270 * p;
    const double C835 = (C4337 - (C4344 * C4336)) - (C4333 * cnst4);
    const double C4519 = -(((C4504 * C4292) * cnst2) + (C7153 * C7231));
    const double cnst118 = (C4519 * C4498) * cnst19;
    const double C415 = C7289 - (((C1105 * C4292) * cnst2) + (C7153 * cnst118));
    const double C4299 = C415 * cnst0;
    const double C5116 = -(((C5018 * C4292) * cnst2) + (C7153 * C7240));
    const double cnst130 = (C5116 * C4498) * cnst19;
    const double C4664 =
        C7295 - (((C4519 * C4292) * cnst2) + (C7153 * cnst130));
    const double C7217 = (C4664 * C4498) * cnst19;
    const double C1150 = -(((C415 * C4295) * cnst2) + (C7155 * C7217));
    const double C7292 = (C514 - C7218) * cnst51;
    const double C7201 = C7153 * C4498;
    const double C7298 = (C5018 - C7240) * cnst51;
    const double C7202 = C7155 * C4498;
    const double C7302 = C7184 * C7261;
    const double C7301 = (bs[5]) * C7260;
    const double cnst144 =
        ((((C7149 * C7301) * cnst19) - ((xAB * C7302) * cnst2)) * C7213) *
        cnst1;
    const double C5351 = -cnst144;
    const double cnst151 =
        ((-(((C5254 * C4295) * cnst2) + ((C5351 * C7202) * cnst19))) * C7202) *
        cnst19;
    const double C5132 = C7298 - (((C5147 * C4295) * cnst2) + cnst151);
    const double C4825 =
        -(((C4695 * C4292) * cnst2) + ((C5132 * C7201) * cnst19));
    const double C4355 =
        ((C7292 - (((C1270 * C4292) * cnst2) + ((C4825 * C7201) * cnst19))) *
         p) *
        cnst4;
    const double C4346 =
        (((C4299 - ((C1150 * C4344) * cnst4)) - C4355) * p) * cnst4;
    gx[6] += 3 * ((C4313 - ((C835 * C4342) * cnst4)) - C4346);
    const double cnst171 =
        ((((C7153 * C7290) * cnst19) - ((yAB * C7291) * cnst2)) * C7213) *
        cnst1;
    const double C2225 = -cnst171;
    const double C4381 = C2225 * cnst0;
    const double cnst180 =
        ((((C7153 * C7293) * cnst19) - ((yAB * C7294) * cnst2)) * C7213) *
        cnst1;
    const double C5402 = -cnst180;
    const double C7243 = (C5402 * C4498) * cnst19;
    const double C2625 = -(((C2225 * C4295) * cnst2) + (C7155 * C7243));
    const double cnst183 = C2625 * cnst4;
    const double C7303 = (C2225 - C7243) * cnst51;
    const double cnst196 =
        ((((C7153 * C7296) * cnst19) - ((yAB * C7297) * cnst2)) * C7213) *
        cnst1;
    const double C5909 = -cnst196;
    const double C7246 = (C5909 * C4498) * cnst19;
    const double C5433 = -(((C5402 * C4295) * cnst2) + (C7155 * C7246));
    const double cnst200 = (C5433 * C4498) * cnst19;
    const double C1857 =
        C7303 - (((C2625 * C4295) * cnst2) + (C7155 * cnst200));
    const double C4369 = C1857 * cnst0;
    const double C1890 = (C4381 - (C4344 * cnst183)) - (C7151 * C4369);
    const double C4379 = C1890 * cnst0;
    const double C4289 = be * xAB;
    const double C4341 = C4289 + (de * xCD);
    const double C2226 = -(((C2225 * C4289) * cnst2) + (C7149 * C7243));
    const double C4404 = C2226 * cnst0;
    const double C2045 = -(((C2625 * C4289) * cnst2) + (C7149 * cnst200));
    const double C4401 = C2045 * cnst4;
    const double C7305 = (C5402 - C7246) * cnst51;
    const double cnst226 =
        ((((C7153 * C7299) * cnst19) - ((yAB * C7300) * cnst2)) * C7213) *
        cnst1;
    const double C6135 = -cnst226;
    const double C7249 = (C6135 * C4498) * cnst19;
    const double C6013 = -(((C5909 * C4295) * cnst2) + (C7155 * C7249));
    const double cnst230 = (C6013 * C4498) * cnst19;
    const double C5585 =
        C7305 - (((C5433 * C4295) * cnst2) + (C7155 * cnst230));
    const double C7245 = (C5585 * C4498) * cnst19;
    const double C2567 = -(((C1857 * C4289) * cnst2) + (C7149 * C7245));
    const double C4398 = C2567 * p;
    const double C2077 = (C4404 - (C4344 * C4401)) - (C4398 * cnst4);
    const double C5403 = -(((C5402 * C4289) * cnst2) + (C7149 * C7246));
    const double cnst246 = (C5403 * C4498) * cnst19;
    const double C1666 =
        C7303 - (((C2226 * C4289) * cnst2) + (C7149 * cnst246));
    const double C4361 = C1666 * cnst0;
    const double C5952 = -(((C5909 * C4289) * cnst2) + (C7149 * C7249));
    const double cnst258 = (C5952 * C4498) * cnst19;
    const double C5511 =
        C7305 - (((C5403 * C4289) * cnst2) + (C7149 * cnst258));
    const double cnst262 = (C5511 * C4498) * cnst19;
    const double C2301 = -(((C1666 * C4295) * cnst2) + (C7155 * cnst262));
    const double C7304 = (C1857 - C7245) * cnst51;
    const double C7199 = C7149 * C4498;
    const double C7306 = (C5909 - C7249) * cnst51;
    const double cnst274 =
        ((((C7153 * C7301) * cnst19) - ((yAB * C7302) * cnst2)) * C7213) *
        cnst1;
    const double C6231 = -cnst274;
    const double cnst281 =
        ((-(((C6135 * C4295) * cnst2) + ((C6231 * C7202) * cnst19))) * C7202) *
        cnst19;
    const double C6028 = C7306 - (((C6013 * C4295) * cnst2) + cnst281);
    const double cnst291 =
        ((-(((C5585 * C4289) * cnst2) + ((C6028 * C7199) * cnst19))) * C7199) *
        cnst19;
    const double C4415 =
        ((C7304 - (((C2567 * C4289) * cnst2) + cnst291)) * p) * cnst4;
    const double C4408 =
        (((C4361 - ((C2301 * C4344) * cnst4)) - C4415) * p) * cnst4;
    gy[18] += 3 * ((C4379 - ((C2077 * C4341) * cnst4)) - C4408);
    const double cnst301 =
        ((((C7155 * C7290) * cnst19) - ((zAB * C7291) * cnst2)) * C7213) *
        cnst1;
    const double C3545 = -cnst301;
    const double C4445 = C3545 * cnst0;
    const double cnst310 =
        ((((C7155 * C7293) * cnst19) - ((zAB * C7294) * cnst2)) * C7213) *
        cnst1;
    const double C6282 = -cnst310;
    const double C7250 = (C6282 * C4498) * cnst19;
    const double C3752 = -(((C3545 * C4292) * cnst2) + (C7153 * C7250));
    const double cnst313 = C3752 * cnst4;
    const double C7307 = (C3545 - C7250) * cnst51;
    const double cnst326 =
        ((((C7155 * C7296) * cnst19) - ((zAB * C7297) * cnst2)) * C7213) *
        cnst1;
    const double C6788 = -cnst326;
    const double C7253 = (C6788 * C4498) * cnst19;
    const double C6298 = -(((C6282 * C4292) * cnst2) + (C7153 * C7253));
    const double cnst330 = (C6298 * C4498) * cnst19;
    const double C3081 =
        C7307 - (((C3752 * C4292) * cnst2) + (C7153 * cnst330));
    const double C4429 = C3081 * cnst0;
    const double C3098 = (C4445 - (C4342 * cnst313)) - (C7151 * C4429);
    const double C3546 = -(((C3545 * C4289) * cnst2) + (C7149 * C7250));
    const double C4468 = C3546 * cnst0;
    const double C3274 = -(((C3752 * C4289) * cnst2) + (C7149 * cnst330));
    const double C4458 = C3274 * cnst4;
    const double C7309 = (C6282 - C7253) * cnst51;
    const double cnst357 =
        ((((C7155 * C7299) * cnst19) - ((zAB * C7300) * cnst2)) * C7213) *
        cnst1;
    const double C7012 = -cnst357;
    const double C7254 = (C7012 * C4498) * cnst19;
    const double C6861 = -(((C6788 * C4292) * cnst2) + (C7153 * C7254));
    const double cnst361 = (C6861 * C4498) * cnst19;
    const double C6435 =
        C7309 - (((C6298 * C4292) * cnst2) + (C7153 * cnst361));
    const double C7251 = (C6435 * C4498) * cnst19;
    const double C3724 = -(((C3081 * C4289) * cnst2) + (C7149 * C7251));
    const double C4455 = C3724 * p;
    const double C3290 = (C4468 - (C4342 * C4458)) - (C4455 * cnst4);
    const double C6283 = -(((C6282 * C4289) * cnst2) + (C7149 * C7253));
    const double cnst377 = (C6283 * C4498) * cnst19;
    const double C2986 =
        C7307 - (((C3546 * C4289) * cnst2) + (C7149 * cnst377));
    const double C4425 = C2986 * cnst0;
    const double C6831 = -(((C6788 * C4289) * cnst2) + (C7149 * C7254));
    const double cnst389 = (C6831 * C4498) * cnst19;
    const double C6391 =
        C7309 - (((C6283 * C4289) * cnst2) + (C7149 * cnst389));
    const double cnst393 = (C6391 * C4498) * cnst19;
    const double C3591 = -(((C2986 * C4292) * cnst2) + (C7153 * cnst393));
    const double cnst399 = (C3081 - C7251) * cnst51;
    const double C7310 = (C6788 - C7254) * cnst51;
    const double cnst406 =
        ((((C7155 * C7301) * cnst19) - ((zAB * C7302) * cnst2)) * C7213) *
        cnst1;
    const double C7108 = -cnst406;
    const double cnst413 =
        ((-(((C7012 * C4292) * cnst2) + ((C7108 * C7201) * cnst19))) * C7201) *
        cnst19;
    const double C6876 = C7310 - (((C6861 * C4292) * cnst2) + cnst413);
    const double cnst423 =
        ((-(((C6435 * C4289) * cnst2) + ((C6876 * C7199) * cnst19))) * C7199) *
        cnst19;
    const double C4474 =
        ((cnst399 - (((C3724 * C4289) * cnst2) + cnst423)) * p) * cnst4;
    const double C4471 =
        (((C4425 - ((C3591 * C4342) * cnst4)) - C4474) * p) * cnst4;
    gz[0] += 3 * (((C3098 * cnst0) - ((C3290 * C4341) * cnst4)) - C4471);
    const double cnst427 = 2 * ((C7165 * kab) * kcd);
    const double C4590 = (cnst427 * C7163) * cnst1;
    const double C7207 = (C4590 * be) * cnst2;
    const double cnst430 = 1 / C4499;
    const double C4591 = (cnst427 * C7160) * cnst1;
    const double C7779 = (C4591 * q) * cnst430;
    const double C907 = -((xAB * C7207) + (C7149 * C7779));
    const double C7492 = C907 * cnst0;
    const double C1488 = -((zAB * C7207) + (C7155 * C7779));
    const double C7157 = C1488 * be;
    const double C7205 = C7157 * cnst2;
    const double C7229 = (C4591 * be) * cnst2;
    const double C5014 = (cnst427 * C7176) * cnst1;
    const double C7785 = (C5014 * q) * cnst430;
    const double C4561 = -((zAB * C7229) + (C7155 * C7785));
    const double cnst443 = (C4561 * q) * cnst430;
    const double C1473 = -((xAB * C7205) + (C7149 * cnst443));
    const double C7780 = C7149 * q;
    const double C7792 = (C4591 - C7785) * cnst51;
    const double C7247 = (C4561 * be) * cnst2;
    const double C7238 = (C5014 * be) * cnst2;
    const double C5250 = (cnst427 * C7181) * cnst1;
    const double C7786 = (C5250 * q) * cnst430;
    const double C6109 = -((zAB * C7238) + (C7155 * C7786));
    const double cnst455 = (C6109 * q) * cnst430;
    const double C4882 = C7792 - ((zAB * C7247) + (C7155 * cnst455));
    const double C7791 = (C4590 - C7779) * cnst51;
    const double C1236 = C7791 - ((zAB * C7205) + (C7155 * cnst443));
    const double C7172 = C1236 * be;
    const double C7223 = C7172 * cnst2;
    const double C1252 = -((xAB * C7223) + ((C4882 * C7780) * cnst430));
    const double C7484 = C1252 * p;
    const double cnst467 =
        (((C7492 - ((C1473 * C4344) * cnst4)) - (C7484 * cnst4)) * be) * cnst4;
    const double cnst472 = 1 / (p * C7162);
    const double C7258 = (C4591 * C7147) * cnst472;
    const double C2433 =
        ((C7207 - ((C2225 * C4292) * cnst2)) - C7258) - (C7153 * C7243);
    const double C7270 = (C5014 * C7147) * cnst472;
    const double C5418 =
        ((C7229 - ((C5402 * C4292) * cnst2)) - C7270) - (C7153 * C7246);
    const double cnst485 = (C5418 * C4498) * cnst19;
    const double C1954 = -(((C2433 * C4289) * cnst2) + (C7149 * cnst485));
    const double C4372 = C1954 * cnst0;
    const double C7282 = (C6109 * C7147) * cnst472;
    const double cnst493 =
        (((C7247 - ((C5433 * C4292) * cnst2)) - C7282) - (C7153 * cnst230)) *
        C7199;
    const double C7257 = (C4561 * C7147) * cnst472;
    const double C2136 =
        ((C7205 - ((C2625 * C4292) * cnst2)) - C7257) - (C7153 * cnst200);
    const double C2771 = -(((C2136 * C4289) * cnst2) + (cnst493 * cnst19));
    const double C7793 = (C5014 - C7786) * cnst51;
    const double C7782 = C7155 * q;
    const double C5347 = (cnst427 * C7184) * cnst1;
    const double C7241 = (C5250 * be) * cnst2;
    const double C7080 = -((zAB * C7241) + ((C5347 * C7782) * cnst430));
    const double cnst516 = (C6109 * be) * cnst2;
    const double C5128 =
        C7793 - ((zAB * cnst516) + ((C7080 * C7782) * cnst430));
    const double C7274 = (C5128 * C7147) * cnst472;
    const double C7236 = (C4882 * be) * cnst2;
    const double C5716 = ((C7236 - ((C5585 * C4292) * cnst2)) - C7274) -
                         ((C6028 * C7201) * cnst19);
    const double C7267 = (C4882 * C7147) * cnst472;
    const double C2596 =
        ((C7223 - ((C1857 * C4292) * cnst2)) - C7267) - (C7153 * C7245);
    const double C4419 =
        ((-(((C2596 * C4289) * cnst2) + ((C5716 * C7199) * cnst19))) * p) *
        cnst4;
    const double C4373 = ((C4372 - ((C2771 * C4344) * cnst4)) - C4419) * p;
    const double C4412 = C4373 * cnst4;
    gy[16] += 3 * ((cnst467 - ((C2077 * C4342) * cnst4)) - C4412);
    const double cnst533 = C907 * be;
    const double cnst534 = cnst533 * cnst4;
    const double cnst535 = C3546 * cnst4;
    const double C3944 =
        ((C7207 - ((C3545 * C4295) * cnst2)) - C7258) - (C7155 * C7250);
    const double C6313 =
        ((C7229 - ((C6282 * C4295) * cnst2)) - C7270) - (C7155 * C7253);
    const double cnst551 = (C6313 * C4498) * cnst19;
    const double C3365 = -(((C3944 * C4289) * cnst2) + (C7149 * cnst551));
    const double C4452 = C3365 * p;
    const double C3050 = (cnst534 - (C4344 * cnst535)) - (C4452 * cnst4);
    const double C4439 = C3050 * cnst0;
    const double C1400 = -((yAB * C7207) + (C7153 * C7779));
    const double C7156 = C1400 * be;
    const double C7203 = C7156 * cnst2;
    const double C4546 = -((yAB * C7229) + (C7153 * C7785));
    const double cnst563 = (C4546 * q) * cnst430;
    const double C1385 = -((xAB * C7203) + (C7149 * cnst563));
    const double cnst567 = (C1385 * be) * cnst4;
    const double C7275 = (C5250 * C7147) * cnst472;
    const double C6891 =
        ((C7238 - ((C6788 * C4295) * cnst2)) - C7275) - (C7155 * C7254);
    const double cnst578 = (C6891 * C4498) * cnst19;
    const double cnst582 =
        ((-(((C6313 * C4292) * cnst2) + (C7153 * cnst578))) * C7199) * cnst19;
    const double C3456 = -(((C3944 * C4292) * cnst2) + (C7153 * cnst551));
    const double C4090 = -(((C3456 * C4289) * cnst2) + cnst582);
    const double C4469 = C4090 * p;
    const double C3305 = (cnst567 - (C4344 * C4458)) - (C4469 * cnst4);
    const double cnst595 = (C4546 * be) * cnst2;
    const double C5978 = -((yAB * C7238) + (C7153 * C7786));
    const double cnst601 = (C5978 * q) * cnst430;
    const double C4750 = C7792 - ((yAB * cnst595) + (C7153 * cnst601));
    const double C1072 = C7791 - ((yAB * C7203) + (C7153 * cnst563));
    const double C7170 = C1072 * be;
    const double C7219 = C7170 * cnst2;
    const double C1088 = -((xAB * C7219) + ((C4750 * C7780) * cnst430));
    const double cnst611 = C1088 * be;
    const double cnst612 = cnst611 * cnst4;
    const double C7781 = C7153 * q;
    const double C6175 = -((yAB * C7241) + ((C5347 * C7781) * cnst430));
    const double cnst625 = (C5978 * be) * cnst2;
    const double C5097 =
        C7793 - ((yAB * cnst625) + ((C6175 * C7781) * cnst430));
    const double C7273 = (C5097 * C7147) * cnst472;
    const double C7234 = (C4750 * be) * cnst2;
    const double C6624 = ((C7234 - ((C6435 * C4295) * cnst2)) - C7273) -
                         ((C6876 * C7202) * cnst19);
    const double C7265 = (C4750 * C7147) * cnst472;
    const double C3797 =
        ((C7219 - ((C3081 * C4295) * cnst2)) - C7265) - (C7155 * C7251);
    const double C4481 =
        ((-(((C3797 * C4289) * cnst2) + ((C6624 * C7199) * cnst19))) * p) *
        cnst4;
    const double C4432 = ((cnst612 - ((C3724 * C4344) * cnst4)) - C4481) * p;
    gz[1] += 3 * ((C4439 - ((C3305 * C4342) * cnst4)) - (C4432 * cnst4));
    const double cnst643 = C7156 * cnst4;
    const double C4460 = C3456 * p;
    const double C3161 = (cnst643 - (C4344 * cnst313)) - (C4460 * cnst4);
    const double C4438 = C3161 * cnst0;
    const double C4496 = -((xAB * C7229) + (C7149 * C7785));
    const double cnst654 = (C4496 * be) * cnst2;
    const double C5065 = -((xAB * C7238) + (C7149 * C7786));
    const double cnst660 = (C5065 * q) * cnst430;
    const double C4606 = C7792 - ((xAB * cnst654) + (C7149 * cnst660));
    const double cnst665 = cnst533 * cnst2;
    const double cnst668 = (C4496 * q) * cnst430;
    const double C891 = C7791 - ((xAB * cnst665) + (C7149 * cnst668));
    const double C7159 = C891 * be;
    const double C7209 = C7159 * cnst2;
    const double C1415 = -((yAB * C7209) + ((C4606 * C7781) * cnst430));
    const double cnst674 = (C1415 * be) * cnst4;
    const double cnst684 =
        ((-(((C7012 * C4289) * cnst2) + ((C7108 * C7199) * cnst19))) * C7199) *
        cnst19;
    const double C6846 = C7310 - (((C6831 * C4289) * cnst2) + cnst684);
    const double C5266 = -((xAB * C7241) + ((C5347 * C7780) * cnst430));
    const double cnst697 = (C5065 * be) * cnst2;
    const double C5081 =
        C7793 - ((xAB * cnst697) + ((C5266 * C7780) * cnst430));
    const double C7272 = (C5081 * C7147) * cnst472;
    const double C7232 = (C4606 * be) * cnst2;
    const double C6509 = ((C7232 - ((C6391 * C4295) * cnst2)) - C7272) -
                         ((C6846 * C7202) * cnst19);
    const double C7259 = (C4606 * C7147) * cnst472;
    const double C3621 =
        ((C7209 - ((C2986 * C4295) * cnst2)) - C7259) - (C7155 * cnst393);
    const double C4454 =
        (-(((C3621 * C4292) * cnst2) + ((C6509 * C7201) * cnst19))) * p;
    const double C4478 = C4454 * cnst4;
    const double C4428 = ((cnst674 - ((C3591 * C4344) * cnst4)) - C4478) * p;
    gz[3] += 3 * ((C4438 - ((C3305 * C4341) * cnst4)) - (C4428 * cnst4));
    const double C7491 = C1400 * cnst0;
    const double C1588 = -((yAB * C7205) + (C7153 * cnst443));
    const double C2607 = -((yAB * C7223) + ((C4882 * C7781) * cnst430));
    const double C7485 = C2607 * p;
    const double cnst727 =
        (((C7491 - ((C1588 * C4344) * cnst4)) - (C7485 * cnst4)) * be) * cnst4;
    const double C7256 = (C4546 * C7147) * cnst472;
    const double C614 =
        ((C7203 - ((C1105 * C4289) * cnst2)) - C7256) - (C7149 * cnst118);
    const double C4306 = C614 * cnst0;
    const double cnst741 =
        ((-(((C4534 * C4292) * cnst2) + (C7153 * cnst102))) * C7199) * cnst19;
    const double C4998 = -((yAB * C7247) + (C7153 * cnst455));
    const double cnst747 = C1588 * be;
    const double cnst748 = cnst747 * cnst2;
    const double C1447 =
        ((cnst748 - ((C803 * C4289) * cnst2)) - ((C4998 * C7147) * cnst472)) -
        cnst741;
    const double C7268 =
        ((-((yAB * C7236) + ((C5128 * C7781) * cnst430))) * C7147) * cnst472;
    const double C7173 = C2607 * be;
    const double C7225 = C7173 * cnst2;
    const double C1343 = ((C7225 - ((C1270 * C4289) * cnst2)) - C7268) -
                         ((C4825 * C7199) * cnst19);
    const double C4334 = C1343 * p;
    const double C4307 =
        ((C4306 - ((C1447 * C4344) * cnst4)) - (C4334 * cnst4)) * p;
    const double C4350 = C4307 * cnst4;
    gx[8] += 3 * ((cnst727 - ((C835 * C4341) * cnst4)) - C4350);
    const double C7493 = C1488 * cnst0;
    const double C2950 = -((zAB * C7219) + ((C4750 * C7782) * cnst430));
    const double C7483 = C2950 * p;
    const double cnst776 =
        (((C7493 - ((C1588 * C4342) * cnst4)) - (C7483 * cnst4)) * be) * cnst4;
    const double C4340 = C1298 * cnst0;
    const double C4326 = C1150 * p;
    const double C819 = (C4340 - (C4342 * C4336)) - (C4326 * cnst4);
    const double C708 =
        ((C7205 - ((C1298 * C4289) * cnst2)) - C7257) - (C7149 * cnst66);
    const double C4310 = C708 * cnst0;
    const double cnst797 =
        ((-(((C5254 * C4292) * cnst2) + ((C5351 * C7201) * cnst19))) * C7201) *
        cnst19;
    const double C5101 = C7298 - (((C5116 * C4292) * cnst2) + cnst797);
    const double cnst807 =
        ((-(((C4664 * C4295) * cnst2) + ((C5101 * C7202) * cnst19))) * C7199) *
        cnst19;
    const double cnst814 = C2950 * be;
    const double cnst819 =
        ((cnst814 * cnst2) - ((C1150 * C4289) * cnst2)) -
        (((-((zAB * C7234) + ((C5097 * C7782) * cnst430))) * C7147) * cnst472);
    const double C4329 = (cnst819 - cnst807) * p;
    const double C4351 =
        (((C4310 - ((C1447 * C4342) * cnst4)) - (C4329 * cnst4)) * p) * cnst4;
    gx[5] += 3 * ((cnst776 - ((C819 * C4341) * cnst4)) - C4351);
    const double cnst821 = C7157 * cnst4;
    const double C4396 = C2136 * p;
    const double C4378 =
        ((cnst821 - (C4342 * cnst183)) - (C4396 * cnst4)) * cnst0;
    const double cnst826 = (C1473 * be) * cnst4;
    const double C4405 = C2771 * p;
    const double C2061 = (cnst826 - (C4342 * C4401)) - (C4405 * cnst4);
    const double C1503 = -((zAB * C7209) + ((C4606 * C7782) * cnst430));
    const double cnst837 = C1503 * be;
    const double cnst838 = cnst837 * cnst4;
    const double cnst848 =
        ((-(((C6135 * C4289) * cnst2) + ((C6231 * C7199) * cnst19))) * C7199) *
        cnst19;
    const double C5967 = C7306 - (((C5952 * C4289) * cnst2) + cnst848);
    const double cnst858 =
        ((-(((C5511 * C4295) * cnst2) + ((C5967 * C7202) * cnst19))) * C7201) *
        cnst19;
    const double cnst869 =
        ((cnst837 * cnst2) - ((C2301 * C4292) * cnst2)) -
        (((-((zAB * C7232) + ((C5081 * C7782) * cnst430))) * C7147) * cnst472);
    const double C4390 = (cnst869 - cnst858) * p;
    const double C4420 = C4390 * cnst4;
    const double C233 =
        (C4378 - ((C2061 * C4341) * cnst4)) -
        ((((cnst838 - ((C2301 * C4342) * cnst4)) - C4420) * p) * cnst4);
    gy[15] += 3 * C233;
    const double C4436 = C3274 * cnst0;
    const double C4450 = C3274 * p;
    const double C3034 = -(((C3546 * C4342) + C4450) * cnst4);
    const double C6566 =
        ((C6298 - cnst361) * cnst2) -
        (((C6435 * C4292) * cnst2) + ((C6876 * C7201) * cnst19));
    const double C3767 = ((C3752 - cnst330) * cnst2) -
                         (((C3081 * C4292) * cnst2) + (C7153 * C7251));
    const double cnst902 =
        ((-(((C3767 * C4289) * cnst2) + ((C6566 * C7199) * cnst19))) * p) *
        cnst4;
    const double C4431 = ((C4458 - ((C3724 * C4342) * cnst4)) - cnst902) * p;
    const double C179 =
        (((C3034 * cnst0) - ((C3290 * C4342) * cnst4)) + C4436) -
        (C4431 * cnst4);
    const double C4467 = C3752 * cnst0;
    const double C4446 = C3591 * p;
    const double cnst914 =
        ((-(((C3752 * C4341) + C4450) * cnst4)) * cnst0) -
        ((((C4467 - (C4341 * C4458)) - (C4446 * cnst4)) * C4341) * cnst4);
    const double C6406 =
        ((C6283 - cnst389) * cnst2) -
        (((C6391 * C4289) * cnst2) + ((C6846 * C7199) * cnst19));
    const double C3561 = ((C3546 - cnst377) * cnst2) -
                         (((C2986 * C4289) * cnst2) + (C7149 * cnst393));
    const double C4451 =
        (-(((C3561 * C4292) * cnst2) + ((C6406 * C7201) * cnst19))) * p;
    const double C172 =
        (cnst914 + C4436) -
        ((((C4458 - ((C3591 * C4341) * cnst4)) - (C4451 * cnst4)) * p) * cnst4);
    gz[4] += (1.5 * C172) - (1.5 * C179);
    const double C4403 = C2433 * cnst0;
    const double C4402 = C2136 * cnst4;
    const double C4418 = (C2596 * p) * cnst4;
    const double C2169 = (C4403 - (C4344 * C4402)) - C4418;
    gy[8] += 3 * (-(((C2169 * C4341) + C4373) * cnst4));
    const double C4470 = C3944 * cnst0;
    const double C4466 = C3456 * cnst4;
    const double C4479 = (C3797 * p) * cnst4;
    const double C3473 = (C4470 - (C4342 * C4466)) - C4479;
    const double C4440 = C3365 * cnst0;
    const double C4441 = ((C4440 - ((C4090 * C4342) * cnst4)) - C4481) * p;
    gz[5] += 3 * (-(((C3473 * C4341) + C4441) * cnst4));
    const double C4442 = (-(((C3944 * C4342) + C4460) * cnst4)) * cnst0;
    const double C3381 = -(((C3365 * C4342) + C4469) * cnst4);
    const double C235 = (C4442 - ((C3381 * C4341) * cnst4)) -
                        (((-(((C3621 * C4342) + C4454) * cnst4)) * p) * cnst4);
    gz[15] += 3 * C235;
    const double cnst968 = C2433 * cnst4;
    const double C1761 =
        (((C7203 - ((C2433 * C4292) * cnst2)) - C7256) - (C7153 * cnst485)) +
        C7303;
    const double C4365 = C1761 * cnst0;
    const double C1779 =
        ((cnst643 - (C4342 * cnst968)) + C4381) - (C7151 * C4365);
    const double C4394 = C1954 * cnst4;
    const double C5983 =
        ((C7238 - ((C5909 * C4292) * cnst2)) - C7275) - (C7153 * C7249);
    const double cnst991 = (C5983 * C4498) * cnst19;
    const double cnst999 =
        ((cnst595 - ((C5418 * C4292) * cnst2)) - ((C5978 * C7147) * cnst472)) -
        (C7153 * cnst991);
    const double C5555 = cnst999 + C7305;
    const double C7244 = (C5555 * C4498) * cnst19;
    const double C2404 = -(((C1761 * C4289) * cnst2) + (C7149 * C7244));
    const double C4391 = C2404 * p;
    const double C1970 =
        ((cnst567 - (C4342 * C4394)) + C4404) - (C4391 * cnst4);
    const double C2271 =
        ((C7209 - ((C1666 * C4292) * cnst2)) - C7259) - (C7153 * cnst262);
    const double cnst1015 = (C1761 - C7244) * cnst51;
    const double C7277 = (C5347 * C7147) * cnst472;
    const double C6180 = ((C7241 - ((C6135 * C4292) * cnst2)) - C7277) -
                         ((C6231 * C7201) * cnst19);
    const double cnst1030 =
        ((cnst625 - ((C5983 * C4292) * cnst2)) - ((C6175 * C7147) * cnst472)) -
        ((C6180 * C7201) * cnst19);
    const double C5998 = cnst1030 + C7306;
    const double cnst1037 =
        ((-(((C5555 * C4289) * cnst2) + ((C5998 * C7199) * cnst19))) * C7199) *
        cnst19;
    const double C4414 =
        ((cnst1015 - (((C2404 * C4289) * cnst2) + cnst1037)) * p) * cnst4;
    const double C4407 =
        ((((cnst674 - ((C2271 * C4342) * cnst4)) + C4361) - C4414) * p) * cnst4;
    gy[0] += 3 * (((C1779 * cnst0) - ((C1970 * C4341) * cnst4)) - C4407);
    const double cnst1041 = C3944 * cnst4;
    const double C3177 =
        (((C7205 - ((C3944 * C4295) * cnst2)) - C7257) - (C7155 * cnst551)) +
        C7307;
    const double C4433 = C3177 * cnst0;
    const double C3211 =
        ((cnst821 - (C4344 * cnst1041)) + C4445) - (C7151 * C4433);
    const double C4443 = C3211 * cnst0;
    const double cnst1052 = cnst747 * cnst4;
    const double C6465 =
        (((C7247 - ((C6313 * C4295) * cnst2)) - C7282) - (C7155 * cnst578)) +
        C7309;
    const double C7252 = (C6465 * C4498) * cnst19;
    const double C3915 = -(((C3177 * C4292) * cnst2) + (C7153 * C7252));
    const double C4463 = C3915 * p;
    const double C3489 =
        ((cnst1052 - (C4344 * C4466)) + C4467) - (C4463 * cnst4);
    const double cnst1070 = cnst814 * cnst4;
    const double C7308 = (C3177 - C7252) * cnst51;
    const double C7086 = ((C7241 - ((C7012 * C4295) * cnst2)) - C7277) -
                         ((C7108 * C7202) * cnst19);
    const double cnst1089 =
        ((cnst516 - ((C6891 * C4295) * cnst2)) - ((C7080 * C7147) * cnst472)) -
        ((C7086 * C7202) * cnst19);
    const double C6906 = cnst1089 + C7310;
    const double C6595 =
        -(((C6465 * C4292) * cnst2) + ((C6906 * C7201) * cnst19));
    const double C4480 =
        ((C7308 - (((C3915 * C4292) * cnst2) + ((C6595 * C7201) * cnst19))) *
         p) *
        cnst4;
    const double C4473 =
        ((((cnst1070 - ((C3797 * C4344) * cnst4)) + C4429) - C4480) * p) *
        cnst4;
    gz[6] += 3 * ((C4443 - ((C3489 * C4342) * cnst4)) - C4473);
    const double C4465 = C3365 * cnst4;
    const double C3886 = -(((C3177 * C4289) * cnst2) + (C7149 * C7252));
    const double C4462 = C3886 * p;
    const double C3397 =
        ((cnst826 - (C4344 * C4465)) + C4468) - (C4462 * cnst4);
    const double cnst1121 =
        ((-(((C6465 * C4289) * cnst2) + ((C6906 * C7199) * cnst19))) * C7199) *
        cnst19;
    const double C4476 =
        ((C7308 - (((C3886 * C4289) * cnst2) + cnst1121)) * p) * cnst4;
    const double C4472 =
        ((((cnst838 - ((C3621 * C4344) * cnst4)) + C4425) - C4476) * p) * cnst4;
    gz[18] += 3 * ((C4443 - ((C3397 * C4341) * cnst4)) - C4472);
    const double C895 =
        ((C7207 - ((C911 * C4289) * cnst2)) - C7258) - (C7149 * C7200);
    const double C4338 = C895 * cnst0;
    const double C4335 = C708 * cnst4;
    const double C1240 =
        ((C7223 - ((C514 * C4289) * cnst2)) - C7267) - (C7149 * C7218);
    const double C4356 = (C1240 * p) * cnst4;
    const double C740 = (C4338 - (C4344 * C4335)) - C4356;
    gx[16] += 3 * (-(((C740 * C4342) + C4307) * cnst4));
    const double C4322 = C708 * p;
    const double C382 = -(((C895 * C4344) + C4322) * cnst4);
    const double C4309 = C382 * cnst0;
    const double C4339 = C1447 * p;
    const double C645 = -(((C614 * C4344) + C4339) * cnst4);
    const double C1076 =
        ((C7219 - ((C415 * C4289) * cnst2)) - C7265) - (C7149 * C7217);
    const double C4348 = ((-(((C1076 * C4344) + C4329) * cnst4)) * p) * cnst4;
    gx[1] += 3 * ((C4309 - ((C645 * C4342) * cnst4)) - C4348);
    const double C1841 = -(((C2433 * C4344) + C4396) * cnst4);
    const double C4374 = C1841 * cnst0;
    const double C1985 = -(((C1954 * C4344) + C4405) * cnst4);
    const double C4409 = ((-(((C2271 * C4344) + C4390) * cnst4)) * p) * cnst4;
    gy[3] += 3 * ((C4374 - ((C1985 * C4341) * cnst4)) - C4409);
    const double C4444 = C3456 * cnst0;
    const double C256 =
        (C4444 - (((-(((C3456 * C4341) + C4469) * cnst4)) * C4341) * cnst4)) -
        ((((C4444 - ((C4090 * C4341) * cnst4)) - C4478) * p) * cnst4);
    const double C4837 = ((C4546 - cnst601) * cnst2) -
                         ((yAB * C7234) + ((C5097 * C7781) * cnst430));
    const double C7266 = (C4837 * C7147) * cnst472;
    const double C2458 = ((C1400 - cnst563) * cnst2) -
                         ((yAB * C7219) + ((C4750 * C7781) * cnst430));
    const double C7171 = C2458 * be;
    const double C7221 = C7171 * cnst2;
    const double C3871 = ((C7221 - ((C3767 * C4295) * cnst2)) - C7266) -
                         ((C6566 * C7202) * cnst19);
    const double C4482 = (C3871 * p) * cnst4;
    const double C263 =
        ((C4442 - ((C3473 * C4342) * cnst4)) + C4444) -
        ((((C4466 - ((C3797 * C4342) * cnst4)) - C4482) * p) * cnst4);
    gz[9] += (1.5 * C256) - (1.5 * C263);
    const double C3099 =
        (cnst313 - ((C3081 * C4342) * cnst4)) - ((C3767 * p) * cnst4);
    const double C109 = -(((C3099 * C4341) + C4431) * cnst4);
    const double C3002 = -(((C2986 * C4342) + C4446) * cnst4);
    const double C67 = ((C3034 * cnst4) - ((C3002 * C4341) * cnst4)) -
                       (((-(((C3561 * C4342) + C4451) * cnst4)) * p) * cnst4);
    gz[20] += (1.5 * C67) - (1.5 * C109);
    const double C221 = (C4440 - ((C3381 * C4342) * cnst4)) - (C4441 * cnst4);
    const double C4475 = (C3621 * p) * cnst4;
    const double cnst1244 =
        ((-(((C3944 * C4341) + C4452) * cnst4)) * cnst0) -
        ((((C4470 - (C4341 * C4465)) - C4475) * C4341) * cnst4);
    const double C4629 = ((C4496 - cnst660) * cnst2) -
                         ((xAB * C7232) + ((C5081 * C7780) * cnst430));
    const double C7262 = (C4629 * C7147) * cnst472;
    const double C923 = ((C907 - cnst668) * cnst2) -
                        ((xAB * C7209) + ((C4606 * C7780) * cnst430));
    const double C7167 = C923 * be;
    const double C7215 = C7167 * cnst2;
    const double C3694 = ((C7215 - ((C3561 * C4295) * cnst2)) - C7262) -
                         ((C6406 * C7202) * cnst19);
    const double C4477 = (C3694 * p) * cnst4;
    const double C214 =
        (cnst1244 + C4440) -
        ((((C4465 - ((C3621 * C4341) * cnst4)) - C4477) * p) * cnst4);
    gz[19] += (1.5 * C214) - (1.5 * C221);
    const double C4503 =
        ((C7229 - ((C4504 * C4289) * cnst2)) - C7270) - (C7149 * C7231);
    const double cnst1280 = (C4503 * C4498) * cnst19;
    const double cnst1288 =
        ((cnst665 - ((C895 * C4289) * cnst2)) - ((C4496 * C7147) * cnst472)) -
        (C7149 * cnst1280);
    const double C316 = cnst1288 + C7289;
    const double C4291 = C316 * cnst0;
    const double C5069 =
        ((C7238 - ((C5018 * C4289) * cnst2)) - C7275) - (C7149 * C7240);
    const double cnst1297 = (C5069 * C4498) * cnst19;
    const double cnst1305 =
        ((cnst654 - ((C4503 * C4289) * cnst2)) - ((C5065 * C7147) * cnst472)) -
        (C7149 * cnst1297);
    const double C4610 = cnst1305 + C7295;
    const double cnst1307 = (C4610 * C4498) * cnst19;
    const double C972 = -(((C316 * C4295) * cnst2) + (C7155 * cnst1307));
    const double C4694 = ((C7236 - ((C4695 * C4289) * cnst2)) - C7274) -
                         ((C5132 * C7199) * cnst19);
    const double cnst1327 = C1252 * be;
    const double cnst1332 =
        ((cnst1327 * cnst2) - ((C1240 * C4289) * cnst2)) -
        (((-((xAB * C7236) + ((C5128 * C7780) * cnst430))) * C7147) * cnst472);
    const double C4353 =
        (((cnst1332 - ((C4694 * C7199) * cnst19)) + C7292) * p) * cnst4;
    const double C4345 =
        (((C4291 - ((C972 * C4344) * cnst4)) - C4353) * p) * cnst4;
    gx[18] += 3 * (((cnst467 - ((C740 * C4341) * cnst4)) + C4313) - C4345);
    const double cnst1334 = C1105 * cnst4;
    const double C431 = (C4315 - (C4342 * cnst1334)) - (C7151 * C4299);
    const double C7482 = C1088 * p;
    const double cnst1344 =
        (((C7492 - ((C1385 * C4342) * cnst4)) - (C7482 * cnst4)) * be) * cnst4;
    const double C4328 = C614 * cnst4;
    const double C4354 = (C1076 * p) * cnst4;
    const double C630 = (C4338 - (C4342 * C4328)) - C4354;
    const double C942 = -(((C316 * C4292) * cnst2) + (C7153 * cnst1307));
    const double cnst1358 = (C415 - C7217) * cnst51;
    const double C4663 = ((C7234 - ((C4664 * C4289) * cnst2)) - C7273) -
                         ((C5101 * C7199) * cnst19);
    const double cnst1377 =
        ((cnst611 * cnst2) - ((C1076 * C4289) * cnst2)) -
        (((-((xAB * C7234) + ((C5097 * C7780) * cnst430))) * C7147) * cnst472);
    const double C4352 =
        (((cnst1377 - ((C4663 * C7199) * cnst19)) + cnst1358) * p) * cnst4;
    const double C4343 =
        (((C4291 - ((C942 * C4342) * cnst4)) - C4352) * p) * cnst4;
    gx[0] +=
        3 * (((cnst1344 - ((C630 * C4341) * cnst4)) + (C431 * cnst0)) - C4343);
    const double C2478 = -(((C1761 * C4295) * cnst2) + (C7155 * C7244));
    const double cnst1396 = ((C7225 - ((C2596 * C4292) * cnst2)) - C7268) -
                            ((C5716 * C7201) * cnst19);
    const double C4417 = ((cnst1396 + C7304) * p) * cnst4;
    const double C4410 =
        (((C4365 - ((C2478 * C4344) * cnst4)) - C4417) * p) * cnst4;
    gy[6] += 3 * (((cnst727 - ((C2169 * C4342) * cnst4)) + C4379) - C4410);
    const double cnst1398 = C7159 * cnst4;
    const double C3018 = (cnst1398 - ((C2986 * C4344) * cnst4)) - C4475;
    const double cnst1405 = C7167 * cnst4;
    const double C74 =
        ((C3050 * cnst4) - ((C3018 * C4341) * cnst4)) -
        ((((cnst1405 - ((C3561 * C4344) * cnst4)) - C4477) * p) * cnst4);
    const double cnst1412 = C7170 * cnst4;
    const double C3115 = (cnst1412 - ((C3081 * C4344) * cnst4)) - C4479;
    const double C116 = -(((C3115 * C4341) + C4432) * cnst4);
    gz[23] += (1.5 * C74) - (1.5 * C116);
    const double cnst1424 = C7171 * cnst4;
    const double C123 =
        ((C3161 * cnst4) - ((C3115 * C4342) * cnst4)) -
        ((((cnst1424 - ((C3767 * C4344) * cnst4)) - C4482) * p) * cnst4);
    const double C81 = -(((C3018 * C4342) + C4428) * cnst4);
    gz[21] += (1.5 * C81) - (1.5 * C123);
    const double C4330 = C803 * p;
    const double C496 = -(((C1105 * C4344) + C4330) * cnst4);
    const double C4308 = C496 * cnst0;
    const double C1603 = -((xAB * cnst748) + ((C4998 * C7780) * cnst430));
    const double C7487 = C1603 * p;
    const double cnst1446 =
        ((-(((C1385 * C4344) + C7487) * cnst4)) * be) * cnst4;
    const double C5270 = ((C7241 - ((C5254 * C4289) * cnst2)) - C7277) -
                         ((C5351 * C7199) * cnst19);
    const double cnst1466 =
        ((cnst697 - ((C5069 * C4289) * cnst2)) - ((C5266 * C7147) * cnst472)) -
        ((C5270 * C7199) * cnst19);
    const double C5085 = cnst1466 + C7298;
    const double cnst1473 =
        ((-(((C4610 * C4295) * cnst2) + ((C5085 * C7202) * cnst19))) * C7201) *
        cnst19;
    const double C4324 = (-(((C972 * C4292) * cnst2) + cnst1473)) * p;
    const double C4298 = (-(((C942 * C4344) + C4324) * cnst4)) * p;
    gx[3] +=
        3 * (((cnst1446 - ((C645 * C4341) * cnst4)) + C4308) - (C4298 * cnst4));
    const double C4312 = (-(((C1298 * C4342) + C4330) * cnst4)) * cnst0;
    const double cnst1487 =
        ((-(((C1473 * C4342) + C7487) * cnst4)) * be) * cnst4;
    const double C724 = -(((C708 * C4342) + C4339) * cnst4);
    const double C231 = ((cnst1487 - ((C724 * C4341) * cnst4)) + C4312) -
                        (((-(((C972 * C4342) + C4324) * cnst4)) * p) * cnst4);
    gx[15] += 3 * C231;
    const double C4314 = C803 * cnst0;
    const double C4796 =
        ((C4519 - cnst130) * cnst2) -
        (((C4664 * C4292) * cnst2) + ((C5101 * C7201) * cnst19));
    const double C1120 = ((C1105 - cnst118) * cnst2) -
                         (((C415 * C4292) * cnst2) + (C7153 * C7217));
    const double C4331 =
        (-(((C1120 * C4295) * cnst2) + ((C4796 * C7202) * cnst19))) * p;
    const double C259 =
        ((C4312 - ((C819 * C4342) * cnst4)) + C4314) -
        ((((C4336 - ((C1150 * C4342) * cnst4)) - (C4331 * cnst4)) * p) * cnst4);
    const double cnst1539 =
        (((-(((C1588 * C4341) + C7487) * cnst4)) * be) * cnst4) -
        ((((cnst1052 - (C4341 * C4336)) - (C4339 * cnst4)) * C4341) * cnst4);
    const double cnst1542 = (C1603 * be) * cnst4;
    const double cnst1548 =
        (((cnst1542 - ((C1447 * C4341) * cnst4)) + C4314) - (C4324 * cnst4)) *
        p;
    const double C252 = (cnst1539 + C4314) - (cnst1548 * cnst4);
    gx[9] += (1.5 * C252) - (1.5 * C259);
    const double C4388 = C2045 * p;
    const double C1730 = -(((C2226 * C4344) + C4388) * cnst4);
    const double C4375 = C1730 * cnst0;
    const double cnst1565 =
        ((-(((C5555 * C4295) * cnst2) + ((C5998 * C7202) * cnst19))) * C7199) *
        cnst19;
    const double C4395 = (-(((C2478 * C4289) * cnst2) + cnst1565)) * p;
    const double C4368 = (-(((C2404 * C4344) + C4395) * cnst4)) * p;
    gy[1] += 3 * (((cnst1446 - ((C1985 * C4342) * cnst4)) + C4375) -
                  (C4368 * cnst4));
    const double C4376 = C2045 * cnst0;
    const double C4406 = C2625 * cnst0;
    const double C4384 = C2301 * p;
    const double cnst1581 =
        ((-(((C2625 * C4341) + C4388) * cnst4)) * cnst0) -
        ((((C4406 - (C4341 * C4401)) - (C4384 * cnst4)) * C4341) * cnst4);
    const double C5526 =
        ((C5403 - cnst258) * cnst2) -
        (((C5511 * C4289) * cnst2) + ((C5967 * C7199) * cnst19));
    const double C2241 = ((C2226 - cnst246) * cnst2) -
                         (((C1666 * C4289) * cnst2) + (C7149 * cnst262));
    const double C4389 =
        (-(((C2241 * C4295) * cnst2) + ((C5526 * C7202) * cnst19))) * p;
    const double C212 =
        (cnst1581 + C4376) -
        ((((C4401 - ((C2301 * C4341) * cnst4)) - (C4389 * cnst4)) * p) * cnst4);
    const double C4377 =
        (((cnst1542 - ((C2771 * C4342) * cnst4)) + C4376) - (C4395 * cnst4)) *
        p;
    const double C219 =
        ((cnst1487 - ((C2061 * C4342) * cnst4)) + C4376) - (C4377 * cnst4);
    gy[19] += (1.5 * C212) - (1.5 * C219);
    const double C4392 = C2478 * p;
    const double C2153 =
        ((cnst1052 - (C4342 * C4402)) + C4406) - (C4392 * cnst4);
    gy[5] += 3 * (-(((C2153 * C4341) + C4377) * cnst4));
    const double cnst1626 = std::sqrt(3);
    const double cnst1627 = 0.5 * cnst1626;
    const double C4464 =
        (-(((C3915 * C4289) * cnst2) + ((C6595 * C7199) * cnst19))) * p;
    const double C4437 =
        (((cnst1542 - ((C4090 * C4344) * cnst4)) + C4436) - (C4464 * cnst4)) *
        p;
    const double cnst1646 =
        cnst1626 *
        (((cnst1446 - ((C3305 * C4344) * cnst4)) + C4436) - (C4437 * cnst4));
    gz[2] += cnst1646 - ((cnst1627 * C179) + (cnst1627 * C172));
    gz[16] += 3 * (-(((C3397 * C4342) + C4437) * cnst4));
    gz[8] += 3 * (-(((C3489 * C4341) + C4437) * cnst4));
    const double C3782 = (3 * cnst399) - (((C3767 * C4292) * cnst2) +
                                          ((C6566 * C7201) * cnst19));
    const double cnst1670 =
        (((3 * C4429) - ((C3767 * C4342) * cnst4)) - ((C3782 * p) * cnst4)) * p;
    const double C95 = (((C3098 * cnst4) - ((C3099 * C4342) * cnst4)) + C4429) -
                       (cnst1670 * cnst4);
    const double C88 =
        (C4429 - (((-(((C3081 * C4341) + C4455) * cnst4)) * C4341) * cnst4)) -
        ((((C4429 - ((C3724 * C4341) * cnst4)) - C4474) * p) * cnst4);
    const double C53 = (C4425 - ((C3002 * C4342) * cnst4)) - C4471;
    const double cnst1698 =
        ((cnst535 - ((C2986 * C4341) * cnst4)) - ((C3561 * p) * cnst4)) * C4341;
    const double cnst1700 =
        (((C4445 - (C4341 * cnst535)) - (C7151 * C4425)) * cnst4) -
        (cnst1698 * cnst4);
    const double C3576 =
        ((3 * (C2986 - cnst393)) * cnst51) -
        (((C3561 * C4289) * cnst2) + ((C6406 * C7199) * cnst19));
    const double cnst1716 =
        (((3 * C4425) - ((C3561 * C4341) * cnst4)) - ((C3576 * p) * cnst4)) * p;
    const double C46 = (cnst1700 + C4425) - (cnst1716 * cnst4);
    gz[24] += (((0.75 * C46) - (0.75 * C53)) - (0.75 * C88)) + (0.75 * C95);
    const double C4942 =
        ((C4534 - cnst102) * cnst2) -
        (((C4695 * C4295) * cnst2) + ((C5132 * C7202) * cnst19));
    const double C1313 = ((C1298 - cnst66) * cnst2) -
                         (((C514 * C4295) * cnst2) + (C7155 * C7218));
    const double cnst1747 =
        ((-(((C1313 * C4292) * cnst2) + ((C4942 * C7201) * cnst19))) * p) *
        cnst4;
    const double C4305 = ((C4336 - ((C1270 * C4344) * cnst4)) - cnst1747) * p;
    const double cnst1749 =
        cnst1626 *
        (((C4308 - ((C835 * C4344) * cnst4)) + C4314) - (C4305 * cnst4));
    gx[7] += cnst1749 - ((cnst1627 * C259) + (cnst1627 * C252));
    const double C5830 =
        ((C5433 - cnst230) * cnst2) -
        (((C5585 * C4295) * cnst2) + ((C6028 * C7202) * cnst19));
    const double C2640 = ((C2625 - cnst200) * cnst2) -
                         (((C1857 * C4295) * cnst2) + (C7155 * C7245));
    const double cnst1779 =
        ((-(((C2640 * C4289) * cnst2) + ((C5830 * C7199) * cnst19))) * p) *
        cnst4;
    const double C4370 = ((C4401 - ((C2567 * C4344) * cnst4)) - cnst1779) * p;
    const double cnst1781 =
        cnst1626 *
        (((C4375 - ((C2077 * C4344) * cnst4)) + C4376) - (C4370 * cnst4));
    gy[17] += cnst1781 - ((cnst1627 * C219) + (cnst1627 * C212));
    const double C4320 = C614 * p;
    const double C365 = -(((C895 * C4342) + C4320) * cnst4);
    const double C1180 = ((C7221 - ((C1120 * C4289) * cnst2)) - C7266) -
                         ((C4796 * C7199) * cnst19);
    const double C4347 =
        (((C4328 - ((C1076 * C4342) * cnst4)) - ((C1180 * p) * cnst4)) * p) *
        cnst4;
    const double C175 =
        (((C365 * cnst0) - ((C630 * C4342) * cnst4)) + C4306) - C4347;
    const double C7478 = C1415 * p;
    const double C4316 = C942 * p;
    const double cnst1820 =
        ((((cnst567 - (C4341 * C4328)) + C4337) - (C4316 * cnst4)) * C4341) *
        cnst4;
    const double cnst1821 =
        ((((C7491 - ((C1385 * C4341) * cnst4)) - (C7478 * cnst4)) * be) *
         cnst4) -
        cnst1820;
    const double cnst1823 =
        (cnst1821 +
         (((cnst643 - (C4341 * cnst1334)) - (C4320 * cnst4)) * cnst0)) +
        C4306;
    const double cnst1836 = ((C7232 - ((C4610 * C4289) * cnst2)) - C7272) -
                            ((C5085 * C7199) * cnst19);
    const double C4633 = cnst1836 + ((C4503 - cnst1297) * cnst2);
    const double C896 =
        (((C7209 - ((C316 * C4289) * cnst2)) - C7259) - (C7149 * cnst1307)) +
        ((C895 - cnst1280) * cnst2);
    const double C4321 =
        (-(((C896 * C4292) * cnst2) + ((C4633 * C7201) * cnst19))) * p;
    const double cnst1852 =
        ((((cnst674 - ((C942 * C4341) * cnst4)) + C4328) - (C4321 * cnst4)) *
         p) *
        cnst4;
    const double C168 = cnst1823 - cnst1852;
    gx[4] += (1.5 * C168) - (1.5 * C175);
    const double C217 = (C4310 - ((C724 * C4342) * cnst4)) - C4351;
    const double C7481 = C1503 * p;
    const double C4318 = C972 * p;
    const double cnst1873 =
        ((((cnst826 - (C4341 * C4335)) + C4340) - (C4318 * cnst4)) * C4341) *
        cnst4;
    const double cnst1874 =
        ((((C7493 - ((C1473 * C4341) * cnst4)) - (C7481 * cnst4)) * be) *
         cnst4) -
        cnst1873;
    const double cnst1876 =
        (cnst1874 +
         (((cnst821 - (C4341 * cnst48)) - (C4322 * cnst4)) * cnst0)) +
        C4310;
    const double C4323 =
        (-(((C896 * C4295) * cnst2) + ((C4633 * C7202) * cnst19))) * p;
    const double cnst1888 =
        ((((cnst838 - ((C972 * C4341) * cnst4)) + C4335) - (C4323 * cnst4)) *
         p) *
        cnst4;
    const double C210 = cnst1876 - cnst1888;
    gx[19] += (1.5 * C210) - (1.5 * C217);
    const double C4386 = C1954 * p;
    const double C4413 = (C2271 * p) * cnst4;
    const double cnst1898 =
        ((-(((C2433 * C4341) + C4386) * cnst4)) * cnst0) -
        ((((C4403 - (C4341 * C4394)) - C4413) * C4341) * cnst4);
    const double C2345 = ((C7215 - ((C2241 * C4292) * cnst2)) - C7262) -
                         ((C5526 * C7201) * cnst19);
    const double C4416 = (C2345 * p) * cnst4;
    const double C170 =
        (cnst1898 + C4372) -
        ((((C4394 - ((C2271 * C4341) * cnst4)) - C4416) * p) * cnst4);
    const double cnst1912 = C2226 * cnst4;
    const double C1714 = (cnst534 - (C4342 * cnst1912)) - (C4386 * cnst4);
    const double cnst1934 = ((C7234 - ((C5555 * C4292) * cnst2)) - C7273) -
                            ((C5998 * C7201) * cnst19);
    const double C5687 = cnst1934 + ((C5418 - cnst991) * cnst2);
    const double C2434 =
        (((C7219 - ((C1761 * C4292) * cnst2)) - C7265) - (C7153 * C7244)) +
        ((C2433 - cnst485) * cnst2);
    const double cnst1949 =
        ((-(((C2434 * C4289) * cnst2) + ((C5687 * C7199) * cnst19))) * p) *
        cnst4;
    const double C4367 =
        (((cnst612 - ((C2404 * C4342) * cnst4)) + C4394) - cnst1949) * p;
    const double C177 =
        (((cnst1344 - ((C1970 * C4342) * cnst4)) + (C1714 * cnst0)) + C4372) -
        (C4367 * cnst4);
    gy[4] += (1.5 * C170) - (1.5 * C177);
    const double C4380 = C2136 * cnst0;
    const double C254 =
        (C4380 - (((-(((C2136 * C4341) + C4405) * cnst4)) * C4341) * cnst4)) -
        ((((C4380 - ((C2771 * C4341) * cnst4)) - C4420) * p) * cnst4);
    const double C4397 =
        (-(((C2434 * C4295) * cnst2) + ((C5687 * C7202) * cnst19))) * p;
    const double cnst1979 =
        (((cnst1070 - ((C2478 * C4342) * cnst4)) + C4402) - (C4397 * cnst4)) *
        p;
    const double C261 =
        (((cnst776 - ((C2153 * C4342) * cnst4)) + C4378) + C4380) -
        (cnst1979 * cnst4);
    gy[9] += (1.5 * C254) - (1.5 * C261);
    const double cnst1990 = cnst1327 * cnst4;
    const double cnst2003 = ((C7236 - ((C6465 * C4295) * cnst2)) - C7274) -
                            ((C6906 * C7202) * cnst19);
    const double C6709 = cnst2003 + ((C6313 - cnst578) * cnst2);
    const double C3945 =
        (((C7223 - ((C3177 * C4295) * cnst2)) - C7267) - (C7155 * C7252)) +
        ((C3944 - cnst551) * cnst2);
    const double cnst2018 =
        ((-(((C3945 * C4289) * cnst2) + ((C6709 * C7199) * cnst19))) * p) *
        cnst4;
    const double C4434 =
        (((cnst1990 - ((C3886 * C4344) * cnst4)) + C4465) - cnst2018) * p;
    const double C228 =
        (((cnst467 - ((C3397 * C4344) * cnst4)) + C4439) + C4440) -
        (C4434 * cnst4);
    gz[17] += (cnst1626 * C228) - ((cnst1627 * C221) + (cnst1627 * C214));
    const double cnst2029 = C7173 * cnst4;
    const double cnst2040 =
        ((-(((C3945 * C4292) * cnst2) + ((C6709 * C7201) * cnst19))) * p) *
        cnst4;
    const double C4435 =
        (((cnst2029 - ((C3915 * C4344) * cnst4)) + C4466) - cnst2040) * p;
    const double C270 =
        (((cnst727 - ((C3489 * C4344) * cnst4)) + C4438) + C4444) -
        (C4435 * cnst4);
    gz[7] += (cnst1626 * C270) - ((cnst1627 * C263) + (cnst1627 * C256));
    const double C448 = -(((C415 * C4344) + C4326) * cnst4);
    const double C119 = ((C496 * cnst4) - ((C448 * C4342) * cnst4)) -
                        (((-(((C1120 * C4344) + C4331) * cnst4)) * p) * cnst4);
    const double C348 = -(((C316 * C4344) + C4318) * cnst4);
    const double C77 = -(((C348 * C4342) + C4298) * cnst4);
    gx[21] += (1.5 * C77) - (1.5 * C119);
    const double C1698 = -(((C1666 * C4344) + C4384) * cnst4);
    const double C72 = ((C1730 * cnst4) - ((C1698 * C4341) * cnst4)) -
                       (((-(((C2241 * C4344) + C4389) * cnst4)) * p) * cnst4);
    const double C1795 = -(((C1761 * C4344) + C4392) * cnst4);
    const double C114 = -(((C1795 * C4341) + C4368) * cnst4);
    gy[23] += (1.5 * C72) - (1.5 * C114);
    const double C3194 = -(((C3177 * C4342) + C4463) * cnst4);
    const double cnst2095 =
        ((C3194 * C4341) + ((-(((C3886 * C4342) + C4464) * cnst4)) * p)) *
        cnst4;
    gz[10] += (cnst1626 * (-cnst2095)) - ((cnst1627 * C109) + (cnst1627 * C67));
    const double cnst2103 = (((C1400 * cnst4) - ((C1072 * C4342) * cnst4)) -
                             ((C2458 * p) * cnst4)) *
                            be;
    const double cnst2104 = cnst2103 * cnst4;
    const double C432 =
        (cnst1334 - ((C415 * C4342) * cnst4)) - ((C1120 * p) * cnst4);
    const double C105 = (cnst2104 - ((C432 * C4341) * cnst4)) - C4347;
    const double cnst2119 =
        ((-(((C891 * C4342) + C7478) * cnst4)) * be) * cnst4;
    const double C332 = -(((C316 * C4342) + C4316) * cnst4);
    const double C63 =
        ((cnst2119 - ((C332 * C4341) * cnst4)) + (C365 * cnst4)) -
        (((-(((C896 * C4342) + C4321) * cnst4)) * p) * cnst4);
    gx[20] += (1.5 * C63) - (1.5 * C105);
    gx[2] += (cnst1626 * ((C4306 - ((C645 * C4344) * cnst4)) - C4350)) -
             ((cnst1627 * C175) + (cnst1627 * C168));
    const double cnst2144 =
        ((-(((C1072 * C4344) + C7483) * cnst4)) * be) * cnst4;
    const double C112 = (cnst2144 - ((C448 * C4341) * cnst4)) - C4348;
    const double cnst2154 =
        ((-(((C891 * C4344) + C7481) * cnst4)) * be) * cnst4;
    const double C70 =
        ((cnst2154 - ((C348 * C4341) * cnst4)) + (C382 * cnst4)) -
        (((-(((C896 * C4344) + C4323) * cnst4)) * p) * cnst4);
    gx[23] += (1.5 * C70) - (1.5 * C112);
    const double C4969 = ((C4561 - cnst455) * cnst2) -
                         ((zAB * C7236) + ((C5128 * C7782) * cnst430));
    const double C7269 = (C4969 * C7147) * cnst472;
    const double C3968 = ((C1488 - cnst443) * cnst2) -
                         ((zAB * C7223) + ((C4882 * C7782) * cnst430));
    const double C7174 = C3968 * be;
    const double C7227 = C7174 * cnst2;
    const double C1358 = ((C7227 - ((C1313 * C4289) * cnst2)) - C7269) -
                         ((C4942 * C7199) * cnst19);
    const double C4349 =
        (((C4335 - ((C1240 * C4344) * cnst4)) - ((C1358 * p) * cnst4)) * p) *
        cnst4;
    gx[17] +=
        (cnst1626 * (((C4309 - ((C740 * C4344) * cnst4)) + C4310) - C4349)) -
        ((cnst1627 * C217) + (cnst1627 * C210));
    const double C1682 = (cnst1398 - ((C1666 * C4342) * cnst4)) - C4413;
    const double C65 =
        ((C1714 * cnst4) - ((C1682 * C4341) * cnst4)) -
        ((((cnst1405 - ((C2241 * C4342) * cnst4)) - C4416) * p) * cnst4);
    const double C1778 = ((cnst1412 - ((C1761 * C4342) * cnst4)) + cnst968) -
                         ((C2434 * p) * cnst4);
    const double C107 = -(((C1778 * C4341) + C4367) * cnst4);
    gy[20] += (1.5 * C65) - (1.5 * C107);
    gy[2] += (cnst1626 * ((C4372 - ((C1985 * C4344) * cnst4)) - C4412)) -
             ((cnst1627 * C177) + (cnst1627 * C170));
    const double C79 = (cnst2154 - ((C1698 * C4342) * cnst4)) - C4409;
    const double C121 =
        ((cnst2144 - ((C1795 * C4342) * cnst4)) + (C1841 * cnst4)) -
        (((-(((C2434 * C4344) + C4397) * cnst4)) * p) * cnst4);
    gy[21] += (1.5 * C79) - (1.5 * C121);
    const double C2700 = ((C7227 - ((C2640 * C4292) * cnst2)) - C7269) -
                         ((C5830 * C7201) * cnst19);
    const double C4411 =
        (((C4402 - ((C2596 * C4344) * cnst4)) - ((C2700 * p) * cnst4)) * p) *
        cnst4;
    gy[7] +=
        (cnst1626 * (((C4374 - ((C2169 * C4344) * cnst4)) + C4380) - C4411)) -
        ((cnst1627 * C261) + (cnst1627 * C254));
    const double cnst2263 = C7172 * cnst4;
    const double C3210 = ((cnst2263 - ((C3177 * C4344) * cnst4)) + cnst1041) -
                         ((C3945 * p) * cnst4);
    gz[13] += (cnst1626 * (-(((C3210 * C4341) + C4434) * cnst4))) -
              ((cnst1627 * C116) + (cnst1627 * C74));
    gz[11] += (cnst1626 * (-(((C3210 * C4342) + C4435) * cnst4))) -
              ((cnst1627 * C123) + (cnst1627 * C81));
    const double C137 =
        (C4433 - ((C3194 * C4342) * cnst4)) -
        ((((C4433 - ((C3915 * C4342) * cnst4)) - C4480) * p) * cnst4);
    const double C130 =
        (C4433 - (((-(((C3177 * C4341) + C4462) * cnst4)) * C4341) * cnst4)) -
        ((((C4433 - ((C3886 * C4341) * cnst4)) - C4476) * p) * cnst4);
    const double cnst2302 = 0.25 * cnst1626;
    const double cnst2303 = cnst2302 * C95;
    const double cnst2304 = cnst2302 * C88;
    const double cnst2305 = cnst2302 * C53;
    const double cnst2306 = cnst2302 * C46;
    gz[14] +=
        ((((cnst2305 - cnst2306) - cnst2304) + cnst2303) + (cnst1627 * C130)) -
        (cnst1627 * C137);
    const double C547 =
        (cnst48 - ((C514 * C4344) * cnst4)) - ((C1313 * p) * cnst4);
    gx[11] += (cnst1626 * (-(((C547 * C4342) + C4305) * cnst4))) -
              ((cnst1627 * C119) + (cnst1627 * C77));
    const double C1891 =
        (cnst183 - ((C1857 * C4344) * cnst4)) - ((C2640 * p) * cnst4);
    gy[13] += (cnst1626 * (-(((C1891 * C4341) + C4370) * cnst4))) -
              ((cnst1627 * C114) + (cnst1627 * C72));
    const double C102 =
        ((cnst2144 - ((C3115 * C4344) * cnst4)) + C4429) - C4473;
    const double C60 = ((cnst2154 - ((C3018 * C4344) * cnst4)) + C4425) - C4472;
    gz[22] +=
        ((((cnst1627 * C60) - (cnst2305 + cnst2306)) + cnst2304) + cnst2303) -
        (cnst1627 * C102);
    const double cnst2353 =
        ((-(((C1236 * C4342) + C7485) * cnst4)) * be) * cnst4;
    const double C530 = -(((C514 * C4342) + C4333) * cnst4);
    const double C147 = (cnst2353 - ((C530 * C4341) * cnst4)) -
                        (((-(((C1240 * C4342) + C4334) * cnst4)) * p) * cnst4);
    gx[10] += (cnst1626 * C147) - ((cnst1627 * C105) + (cnst1627 * C63));
    const double cnst2375 = (((C1488 * cnst4) - ((C1236 * C4344) * cnst4)) -
                             ((C3968 * p) * cnst4)) *
                            be;
    const double cnst2376 = cnst2375 * cnst4;
    gx[13] += (cnst1626 * ((cnst2376 - ((C547 * C4341) * cnst4)) - C4349)) -
              ((cnst1627 * C112) + (cnst1627 * C70));
    const double C1874 = (cnst2263 - ((C1857 * C4342) * cnst4)) - C4418;
    const double cnst2392 =
        (C1874 * C4341) +
        (((cnst1990 - ((C2567 * C4342) * cnst4)) - C4419) * p);
    gy[10] += (cnst1626 * (-(cnst2392 * cnst4))) -
              ((cnst1627 * C107) + (cnst1627 * C65));
    gy[11] += (cnst1626 * ((cnst2376 - ((C1891 * C4342) * cnst4)) - C4411)) -
              ((cnst1627 * C121) + (cnst1627 * C79));
    const double C86 =
        (C4365 - (((-(((C1761 * C4341) + C4391) * cnst4)) * C4341) * cnst4)) -
        ((((C4365 - ((C2404 * C4341) * cnst4)) - C4414) * p) * cnst4);
    const double cnst2426 =
        ((cnst1912 - ((C1666 * C4341) * cnst4)) - ((C2241 * p) * cnst4)) *
        C4341;
    const double cnst2428 =
        (((C4381 - (C4341 * cnst1912)) - (C7151 * C4361)) * cnst4) -
        (cnst2426 * cnst4);
    const double C2256 =
        ((3 * (C1666 - cnst262)) * cnst51) -
        (((C2241 * C4289) * cnst2) + ((C5526 * C7199) * cnst19));
    const double cnst2444 =
        (((3 * C4361) - ((C2241 * C4341) * cnst4)) - ((C2256 * p) * cnst4)) * p;
    const double C44 = (cnst2428 + C4361) - (cnst2444 * cnst4);
    const double C51 = ((cnst2119 - ((C1682 * C4342) * cnst4)) + C4361) - C4407;
    const double cnst2472 = ((C7221 - ((C2434 * C4292) * cnst2)) - C7266) -
                            ((C5687 * C7201) * cnst19);
    const double C1780 =
        ((cnst1424 - ((C2434 * C4342) * cnst4)) + (3 * C4365)) -
        (((cnst2472 + (3 * cnst1015)) * p) * cnst4);
    const double C93 =
        (((cnst2104 - ((C1778 * C4342) * cnst4)) + (C1779 * cnst4)) + C4365) -
        ((C1780 * p) * cnst4);
    gy[24] += (((0.75 * C44) - (0.75 * C51)) - (0.75 * C86)) + (0.75 * C93);
    const double C100 = (C4365 - ((C1795 * C4344) * cnst4)) - C4410;
    const double cnst2482 = cnst2302 * C86;
    const double C58 = (C4361 - ((C1698 * C4344) * cnst4)) - C4408;
    const double cnst2487 = cnst2302 * C44;
    const double cnst2488 = cnst2302 * C51;
    const double cnst2492 = cnst2302 * C93;
    gy[22] +=
        ((((cnst1627 * C58) - (cnst2488 + cnst2487)) + cnst2482) + cnst2492) -
        (cnst1627 * C100);
    const double C1135 = (3 * cnst1358) - (((C1120 * C4292) * cnst2) +
                                           ((C4796 * C7201) * cnst19));
    const double cnst2511 =
        (((3 * C4299) - ((C1120 * C4342) * cnst4)) - ((C1135 * p) * cnst4)) * p;
    const double C91 = (((C431 * cnst4) - ((C432 * C4342) * cnst4)) + C4299) -
                       (cnst2511 * cnst4);
    const double cnst2524 =
        (((-(((C1072 * C4341) + C7482) * cnst4)) * be) * cnst4) -
        ((((cnst1412 - ((C415 * C4341) * cnst4)) - C4354) * C4341) * cnst4);
    const double cnst2531 =
        ((((cnst612 - ((C1076 * C4341) * cnst4)) + C4299) - C4352) * p) * cnst4;
    const double C84 = (cnst2524 + C4299) - cnst2531;
    const double C49 = (C4291 - ((C332 * C4342) * cnst4)) - C4343;
    const double cnst2537 = C895 * cnst4;
    const double cnst2549 =
        (((C907 * cnst4) - ((C891 * C4341) * cnst4)) - ((C923 * p) * cnst4)) *
        be;
    const double C314 = ((cnst1398 - ((C316 * C4341) * cnst4)) + cnst2537) -
                        ((C896 * p) * cnst4);
    const double cnst2560 =
        ((cnst2549 * cnst4) - ((C314 * C4341) * cnst4)) +
        ((((cnst534 - (C4341 * cnst2537)) + C4315) - (C7151 * C4291)) * cnst4);
    const double cnst2576 = ((C7215 - ((C896 * C4289) * cnst2)) - C7262) -
                            ((C4633 * C7199) * cnst19);
    const double C317 =
        ((cnst1405 - ((C896 * C4341) * cnst4)) + (3 * C4291)) -
        (((cnst2576 + ((3 * (C316 - cnst1307)) * cnst51)) * p) * cnst4);
    const double C40 = (cnst2560 + C4291) - ((C317 * p) * cnst4);
    gx[24] += (((0.75 * C40) - (0.75 * C49)) - (0.75 * C84)) + (0.75 * C91);
    const double cnst2593 =
        ((((cnst2029 - ((C2596 * C4342) * cnst4)) + C4369) - C4417) * p) *
        cnst4;
    const double C135 =
        ((cnst2353 - ((C1874 * C4342) * cnst4)) + C4369) - cnst2593;
    const double C128 =
        (C4369 - (((-(((C1857 * C4341) + C4398) * cnst4)) * C4341) * cnst4)) -
        ((((C4369 - ((C2567 * C4341) * cnst4)) - C4415) * p) * cnst4);
    gy[14] +=
        ((((cnst2488 - cnst2487) - cnst2482) + cnst2492) + (cnst1627 * C128)) -
        (cnst1627 * C135);
    const double cnst2630 = ((C7227 - ((C3945 * C4295) * cnst2)) - C7269) -
                            ((C6709 * C7202) * cnst19);
    const double C3212 =
        (((C7174 * cnst4) - ((C3945 * C4344) * cnst4)) + (3 * C4433)) -
        (((cnst2630 + (3 * C7308)) * p) * cnst4);
    const double C144 =
        (((cnst2376 - ((C3210 * C4344) * cnst4)) + (C3211 * cnst4)) + C4433) -
        ((C3212 * p) * cnst4);
    const double cnst2646 =
        ((((0.25 * C46) + (0.25 * C53)) - (0.5 * C60)) + (0.25 * C88)) +
        (0.25 * C95);
    gz[12] +=
        (((cnst2646 - (0.5 * C102)) - (0.5 * C130)) - (0.5 * C137)) + C144;
    const double C133 =
        (C4303 - ((C530 * C4342) * cnst4)) -
        ((((C4303 - ((C1270 * C4342) * cnst4)) - C4355) * p) * cnst4);
    const double cnst2669 =
        (((-(((C1236 * C4341) + C7484) * cnst4)) * be) * cnst4) -
        ((((cnst2263 - ((C514 * C4341) * cnst4)) - C4356) * C4341) * cnst4);
    const double cnst2676 =
        ((((cnst1990 - ((C1240 * C4341) * cnst4)) + C4303) - C4353) * p) *
        cnst4;
    const double C126 = (cnst2669 + C4303) - cnst2676;
    const double cnst2678 = cnst2302 * C91;
    const double cnst2679 = cnst2302 * C84;
    const double cnst2680 = cnst2302 * C49;
    const double cnst2681 = cnst2302 * C40;
    gx[14] +=
        ((((cnst2680 - cnst2681) - cnst2679) + cnst2678) + (cnst1627 * C126)) -
        (cnst1627 * C133);
    const double C98 = (C4299 - ((C448 * C4344) * cnst4)) - C4346;
    const double C56 = (C4291 - ((C348 * C4344) * cnst4)) - C4345;
    gx[22] +=
        ((((cnst1627 * C56) - (cnst2680 + cnst2681)) + cnst2679) + cnst2678) -
        (cnst1627 * C98);
    const double cnst2713 = ((3 * C7304) - (((C2640 * C4295) * cnst2) +
                                            ((C5830 * C7202) * cnst19))) *
                            p;
    const double cnst2716 =
        ((((3 * C4369) - ((C2640 * C4344) * cnst4)) - (cnst2713 * cnst4)) * p) *
        cnst4;
    const double cnst2728 =
        ((((0.25 * C44) + (0.25 * C51)) - (0.5 * C58)) + (0.25 * C86)) +
        (0.25 * C93);
    gy[12] +=
        (((cnst2728 - (0.5 * C100)) - (0.5 * C128)) - (0.5 * C135)) +
        ((((C1890 * cnst4) - ((C1891 * C4344) * cnst4)) + C4369) - cnst2716);
    const double cnst2747 = ((3 * C7292) - (((C1313 * C4295) * cnst2) +
                                            ((C4942 * C7202) * cnst19))) *
                            p;
    const double cnst2750 =
        ((((3 * C4303) - ((C1313 * C4344) * cnst4)) - (cnst2747 * cnst4)) * p) *
        cnst4;
    const double cnst2762 =
        ((((0.25 * C40) + (0.25 * C49)) - (0.5 * C56)) + (0.25 * C84)) +
        (0.25 * C91);
    gx[12] +=
        (((cnst2762 - (0.5 * C98)) - (0.5 * C126)) - (0.5 * C133)) +
        ((((C546 * cnst4) - ((C547 * C4344) * cnst4)) + C4303) - cnst2750);
}
