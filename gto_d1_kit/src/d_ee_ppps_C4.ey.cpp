/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1110_3(const double ae,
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
    const double yAB = yA - yB;
    const double q = ce + de;
    const double cnst0 = 1 / (2 * q);
    const double p = ae + be;
    const double C2132 = p * q;
    const double C2133 = p + q;
    const double cnst1 = 1 / (C2132 * (std::sqrt(C2133)));
    const double C3405 = std::pow(Pi, 2.5);
    const double C3425 = 4 * C3405;
    const double cnst2 = 1 / q;
    const double xCD = xC - xD;
    const double C3403 = bs[0];
    const double C3404 = ce * de;
    const double zCD = zC - zD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C3404 * cnst2) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double cnst10 = 1 / p;
    const double zAB = zA - zB;
    const double xAB = xA - xB;
    const double cnst16 =
        -(((ae * be) * cnst10) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst16);
    const double C3445 = kcd * (kab * C3404);
    const double C3460 = C3403 * C3445;
    const double cnst19 = 1 / (q * C2133);
    const double C3397 =
        (((ae * xA) + (be * xB)) * cnst10) - (((ce * xC) + (de * xD)) * cnst2);
    const double C3400 = bs[1];
    const double C3394 = C2132 * ce;
    const double C3444 = kcd * (kab * C3394);
    const double C3459 = C3400 * C3444;
    const double C892 =
        ((((C3397 * C3459) * cnst19) - ((xCD * C3460) * cnst2)) * C3425) *
        cnst1;
    const double C2076 = C892 * cnst0;
    const double C2058 = be * xAB;
    const double cnst30 = 2 * ((C3405 * kab) * kcd);
    const double C3499 = (cnst30 * C3403) * cnst1;
    const double cnst34 = 1 / C2133;
    const double C2130 = (cnst30 * C3400) * cnst1;
    const double C3631 = (C2130 * q) * cnst34;
    const double C888 = -(((C3499 * C2058) * cnst10) + (C3397 * C3631));
    const double cnst38 = C888 * de;
    const double C2075 = C2058 + (de * xCD);
    const double cnst39 = 1 / (C2133 * p);
    const double C3462 = C3400 * C3445;
    const double C3411 = bs[2];
    const double C3461 = C3411 * C3444;
    const double C2136 =
        ((((C3397 * C3461) * cnst19) - ((xCD * C3462) * cnst2)) * C3425) *
        cnst1;
    const double C3421 = (C2136 * C2132) * cnst39;
    const double cnst47 = 1 / (C2133 * C2132);
    const double C3441 = (C2130 * C3394) * cnst47;
    const double C875 = (C3441 - ((C892 * C2058) * cnst10)) - (C3397 * C3421);
    const double cnst55 = 1 / (2 * p);
    const double C3458 = (C892 - C3421) * cnst55;
    const double C3465 = C3411 * C3445;
    const double C3413 = bs[3];
    const double C3464 = C3413 * C3444;
    const double C2414 =
        ((((C3397 * C3464) * cnst19) - ((xCD * C3465) * cnst2)) * C3425) *
        cnst1;
    const double C3434 = (C2414 * C2132) * cnst39;
    const double C2410 = (cnst30 * C3411) * cnst1;
    const double C3450 = (C2410 * C3394) * cnst47;
    const double C2152 = (C3450 - ((C2136 * C2058) * cnst10)) - (C3397 * C3434);
    const double cnst68 = (C2152 * C2132) * cnst39;
    const double C3637 = (C2410 * q) * cnst34;
    const double C2147 = -(((C2130 * C2058) * cnst10) + (C3397 * C3637));
    const double cnst79 =
        (((C2147 * C3394) * cnst47) - ((C875 * C2058) * cnst10)) -
        (C3397 * cnst68);
    const double C876 = cnst79 + C3458;
    const double C237 =
        (C2076 - ((cnst38 + (C875 * C2075)) * cnst2)) - ((C876 * p) * cnst2);
    const double C2061 = be * yAB;
    const double C3408 =
        (((ae * yA) + (be * yB)) * cnst10) - (((ce * yC) + (de * yD)) * cnst2);
    const double C968 = -(((C892 * C2061) * cnst10) + (C3408 * C3421));
    const double C2079 = C968 * cnst0;
    const double C1055 = -(((C3499 * C2061) * cnst10) + (C3408 * C3631));
    const double C3632 = C3397 * q;
    const double C2198 = -(((C2130 * C2061) * cnst10) + (C3408 * C3637));
    const double cnst106 =
        (-(((C1055 * C2058) * cnst10) + ((C2198 * C3632) * cnst34))) * de;
    const double C2202 = -(((C2136 * C2061) * cnst10) + (C3408 * C3434));
    const double cnst112 = (C2202 * C2132) * cnst39;
    const double C3446 = (C2198 * C3394) * cnst47;
    const double C922 = (C3446 - ((C968 * C2058) * cnst10)) - (C3397 * cnst112);
    const double C3427 = C3408 * C2132;
    const double C3463 = (C2136 - C3434) * cnst55;
    const double C3420 = C3397 * C2132;
    const double C3467 = C3413 * C3445;
    const double C3466 = (bs[4]) * C3444;
    const double C2518 =
        ((((C3397 * C3466) * cnst19) - ((xCD * C3467) * cnst2)) * C3425) *
        cnst1;
    const double C2514 = (cnst30 * C3413) * cnst1;
    const double C3452 = (C2514 * C3394) * cnst47;
    const double cnst133 =
        ((C3452 - ((C2414 * C2058) * cnst10)) - ((C2518 * C3420) * cnst39)) *
        C3420;
    const double C2425 =
        -(((C2410 * C2058) * cnst10) + ((C2514 * C3632) * cnst34));
    const double cnst145 =
        (((C2425 * C3394) * cnst47) - ((C2152 * C2058) * cnst10)) -
        (cnst133 * cnst39);
    const double C2167 = cnst145 + C3463;
    const double cnst151 =
        ((-(((C876 * C2061) * cnst10) + ((C2167 * C3427) * cnst39))) * p) *
        cnst2;
    const double C261 =
        (C2079 - ((cnst106 + (C922 * C2075)) * cnst2)) - cnst151;
    gx[3] += C261 + (yAB * C237);
    const double cnst152 = C1055 * de;
    const double C309 = -(((cnst152 + (C968 * C2075)) + (C922 * p)) * cnst2);
    gx[9] += C261 + (xAB * C309);
    const double C2065 = be * zAB;
    const double C3410 =
        (((ae * zA) + (be * zB)) * cnst10) - (((ce * zC) + (de * zD)) * cnst2);
    const double C1014 = -(((C892 * C2065) * cnst10) + (C3410 * C3421));
    const double C2081 = C1014 * cnst0;
    const double C1188 = -(((C3499 * C2065) * cnst10) + (C3410 * C3631));
    const double C2226 = -(((C2130 * C2065) * cnst10) + (C3410 * C3637));
    const double cnst182 =
        (-(((C1188 * C2058) * cnst10) + ((C2226 * C3632) * cnst34))) * de;
    const double C2230 = -(((C2136 * C2065) * cnst10) + (C3410 * C3434));
    const double cnst188 = (C2230 * C2132) * cnst39;
    const double C3447 = (C2226 * C3394) * cnst47;
    const double C952 =
        (C3447 - ((C1014 * C2058) * cnst10)) - (C3397 * cnst188);
    const double C3429 = C3410 * C2132;
    const double cnst202 =
        ((-(((C876 * C2065) * cnst10) + ((C2167 * C3429) * cnst39))) * p) *
        cnst2;
    const double C285 =
        (C2081 - ((cnst182 + (C952 * C2075)) * cnst2)) - cnst202;
    gx[6] += C285 + (zAB * C237);
    const double cnst203 = C1188 * de;
    const double C378 = -(((cnst203 + (C1014 * C2075)) + (C952 * p)) * cnst2);
    gx[18] += C285 + (xAB * C378);
    const double C2077 = C2061 + (de * yCD);
    const double C1295 =
        ((((C3408 * C3459) * cnst19) - ((yCD * C3460) * cnst2)) * C3425) *
        cnst1;
    const double C2566 =
        ((((C3408 * C3461) * cnst19) - ((yCD * C3462) * cnst2)) * C3425) *
        cnst1;
    const double C3436 = (C2566 * C2132) * cnst39;
    const double C1279 = -(((C1295 * C2058) * cnst10) + (C3397 * C3436));
    const double C1370 = (C3441 - ((C1295 * C2061) * cnst10)) - (C3408 * C3436);
    const double C2835 =
        ((((C3408 * C3464) * cnst19) - ((yCD * C3465) * cnst2)) * C3425) *
        cnst1;
    const double C3437 = (C2835 * C2132) * cnst39;
    const double C2628 = (C3450 - ((C2566 * C2061) * cnst10)) - (C3408 * C3437);
    const double cnst244 = (C2628 * C2132) * cnst39;
    const double C1325 = -(((C1370 * C2058) * cnst10) + (C3397 * cnst244));
    const double C452 = -(((cnst38 + (C1279 * C2077)) + (C1325 * p)) * cnst2);
    const double C2092 = C1279 * cnst0;
    const double C3469 = (C2566 - C3437) * cnst55;
    const double C2939 =
        ((((C3408 * C3466) * cnst19) - ((yCD * C3467) * cnst2)) * C3425) *
        cnst1;
    const double cnst265 =
        ((C3452 - ((C2835 * C2061) * cnst10)) - ((C2939 * C3427) * cnst39)) *
        C3427;
    const double C3633 = C3408 * q;
    const double C2885 =
        -(((C2410 * C2061) * cnst10) + ((C2514 * C3633) * cnst34));
    const double cnst277 =
        (((C2885 * C3394) * cnst47) - ((C2628 * C2061) * cnst10)) -
        (cnst265 * cnst39);
    const double C2682 = cnst277 + C3469;
    const double C3468 = (C1295 - C3436) * cnst55;
    const double C1472 =
        ((C3446 - ((C1370 * C2061) * cnst10)) - (C3408 * cnst244)) + C3468;
    const double cnst288 =
        ((-(((C1472 * C2058) * cnst10) + ((C2682 * C3420) * cnst39))) * p) *
        cnst2;
    const double C476 =
        (C2092 - ((cnst106 + (C1325 * C2077)) * cnst2)) - cnst288;
    gy[4] += C476 + (yAB * C452);
    const double C2086 = C1295 * cnst0;
    const double C524 =
        (C2086 - ((cnst152 + (C1370 * C2077)) * cnst2)) - ((C1472 * p) * cnst2);
    gy[10] += C476 + (xAB * C524);
    const double C1415 = -(((C1295 * C2065) * cnst10) + (C3410 * C3436));
    const double C2095 = C1415 * cnst0;
    const double cnst306 =
        (-(((C1188 * C2061) * cnst10) + ((C2226 * C3633) * cnst34))) * de;
    const double C2655 = -(((C2566 * C2065) * cnst10) + (C3410 * C3437));
    const double cnst312 = (C2655 * C2132) * cnst39;
    const double C1487 =
        (C3447 - ((C1415 * C2061) * cnst10)) - (C3408 * cnst312);
    const double cnst326 =
        ((-(((C1472 * C2065) * cnst10) + ((C2682 * C3429) * cnst39))) * p) *
        cnst2;
    const double C569 =
        (C2095 - ((cnst306 + (C1487 * C2077)) * cnst2)) - cnst326;
    gy[16] += C569 + (zAB * C524);
    const double C593 = -(((cnst203 + (C1415 * C2077)) + (C1487 * p)) * cnst2);
    gy[22] += C569 + (yAB * C593);
    const double C2078 = C2065 + (de * zCD);
    const double C1691 =
        ((((C3410 * C3459) * cnst19) - ((zCD * C3460) * cnst2)) * C3425) *
        cnst1;
    const double C2987 =
        ((((C3410 * C3461) * cnst19) - ((zCD * C3462) * cnst2)) * C3425) *
        cnst1;
    const double C3439 = (C2987 * C2132) * cnst39;
    const double C1675 = -(((C1691 * C2058) * cnst10) + (C3397 * C3439));
    const double C1811 = (C3441 - ((C1691 * C2065) * cnst10)) - (C3410 * C3439);
    const double C3256 =
        ((((C3410 * C3464) * cnst19) - ((zCD * C3465) * cnst2)) * C3425) *
        cnst1;
    const double C3440 = (C3256 * C2132) * cnst39;
    const double C3076 = (C3450 - ((C2987 * C2065) * cnst10)) - (C3410 * C3440);
    const double cnst367 = (C3076 * C2132) * cnst39;
    const double C1751 = -(((C1811 * C2058) * cnst10) + (C3397 * cnst367));
    const double C667 = -(((cnst38 + (C1675 * C2078)) + (C1751 * p)) * cnst2);
    const double C2110 = C1675 * cnst0;
    const double C3471 = (C2987 - C3440) * cnst55;
    const double C3358 =
        ((((C3410 * C3466) * cnst19) - ((zCD * C3467) * cnst2)) * C3425) *
        cnst1;
    const double C3324 =
        (C3452 - ((C3256 * C2065) * cnst10)) - ((C3358 * C3429) * cnst39);
    const double C3634 = C3410 * q;
    const double C2900 =
        -(((C2410 * C2065) * cnst10) + ((C2514 * C3634) * cnst34));
    const double C3455 = (C2900 * C3394) * cnst47;
    const double C3144 =
        ((C3455 - ((C3076 * C2065) * cnst10)) - ((C3324 * C3429) * cnst39)) +
        C3471;
    const double C3470 = (C1691 - C3439) * cnst55;
    const double C2012 =
        ((C3447 - ((C1811 * C2065) * cnst10)) - (C3410 * cnst367)) + C3470;
    const double cnst409 =
        ((-(((C2012 * C2058) * cnst10) + ((C3144 * C3420) * cnst39))) * p) *
        cnst2;
    const double C715 =
        (C2110 - ((cnst182 + (C1751 * C2078)) * cnst2)) - cnst409;
    gz[8] += C715 + (zAB * C667);
    const double C2104 = C1691 * cnst0;
    const double C808 =
        (C2104 - ((cnst203 + (C1811 * C2078)) * cnst2)) - ((C2012 * p) * cnst2);
    gz[20] += C715 + (xAB * C808);
    const double C1766 = -(((C1691 * C2061) * cnst10) + (C3408 * C3439));
    const double C1883 = -(((C1811 * C2061) * cnst10) + (C3408 * cnst367));
    const double C739 = -(((cnst152 + (C1766 * C2078)) + (C1883 * p)) * cnst2);
    const double C2109 = C1766 * cnst0;
    const double cnst439 =
        ((-(((C2012 * C2061) * cnst10) + ((C3144 * C3427) * cnst39))) * p) *
        cnst2;
    const double C784 =
        (C2109 - ((cnst306 + (C1883 * C2078)) * cnst2)) - cnst439;
    gz[17] += C784 + (zAB * C739);
    gz[23] += C784 + (yAB * C808);
    const double cnst441 = C1675 * cnst2;
    const double C3001 = -(((C2987 * C2058) * cnst10) + (C3397 * C3440));
    const double cnst451 = (C3001 * C2132) * cnst39;
    const double C1676 =
        C3470 - (((C1675 * C2058) * cnst10) + (C3397 * cnst451));
    const double C253 = (C2104 - (C2075 * cnst441)) - ((C1676 * p) * cnst2);
    const double C2080 = C875 * cnst0;
    const double C2483 =
        -(((C2414 * C2065) * cnst10) + ((C2518 * C3429) * cnst39));
    const double C2301 =
        C3463 - (((C2230 * C2065) * cnst10) + ((C2483 * C3429) * cnst39));
    const double C3642 = (C2130 - C3637) * cnst55;
    const double C3432 =
        (C3642 - (((C2226 * C2065) * cnst10) + ((C2900 * C3634) * cnst34))) *
        C3394;
    const double C3449 = C3432 * cnst47;
    const double C1219 =
        C3458 - (((C1014 * C2065) * cnst10) + (C3410 * cnst188));
    const double C2071 =
        ((C3449 - ((C1219 * C2058) * cnst10)) - ((C2301 * C3420) * cnst39)) * p;
    const double C699 = (C2080 - ((C952 * C2078) * cnst2)) - (C2071 * cnst2);
    const double C88 = C699 + (zAB * C253);
    gx[8] += C88;
    gz[6] += C88;
    const double cnst485 = C1014 * cnst2;
    const double C792 = (C2076 - (C2078 * cnst485)) - ((C1219 * p) * cnst2);
    const double C172 = C699 + (xAB * C792);
    gx[20] += C172;
    gz[18] += C172;
    const double C3641 = (C3499 - C3631) * cnst55;
    const double cnst497 =
        (C3641 - (((C1188 * C2065) * cnst10) + ((C2226 * C3634) * cnst34))) *
        de;
    gx[24] += (zAB * C378) - (((cnst497 + (C1219 * C2075)) + C2071) * cnst2);
    const double C1087 = -(((C1014 * C2061) * cnst10) + (C3408 * cnst188));
    const double C2072 = C1087 * p;
    const double C585 = -(((C1014 * C2077) + C2072) * cnst2);
    const double C2074 =
        (-(((C1219 * C2061) * cnst10) + ((C2301 * C3427) * cnst39))) * p;
    const double C212 = (zAB * C585) - (((C1219 * C2077) + C2074) * cnst2);
    gx[25] += C212;
    gy[24] += C212;
    const double C723 = -(((C968 * C2078) + C2072) * cnst2);
    const double C768 = (C2079 - ((C1087 * C2078) * cnst2)) - (C2074 * cnst2);
    const double C151 = C768 + (zAB * C723);
    gx[17] += C151;
    gz[15] += C151;
    const double C193 = C768 + (yAB * C792);
    gx[23] += C193;
    gz[21] += C193;
    const double C1263 =
        ((C1014 - cnst188) * cnst10) -
        (((C1219 * C2065) * cnst10) + ((C2301 * C3429) * cnst39));
    const double C214 =
        ((cnst485 - ((C1219 * C2078) * cnst2)) - ((C1263 * p) * cnst2)) +
        (zAB * C792);
    gx[26] += C214;
    gz[24] += C214;
    const double cnst540 = C1279 * cnst2;
    const double C2580 = -(((C2566 * C2058) * cnst10) + (C3397 * C3437));
    const double cnst550 = (C2580 * C2132) * cnst39;
    const double C1280 =
        C3468 - (((C1279 * C2058) * cnst10) + (C3397 * cnst550));
    const double C245 = (C2086 - (C2075 * cnst540)) - ((C1280 * p) * cnst2);
    const double cnst565 =
        ((-(((C2414 * C2061) * cnst10) + ((C2518 * C3427) * cnst39))) * C3427) *
        cnst39;
    const double C2258 = C3463 - (((C2202 * C2061) * cnst10) + cnst565);
    const double C3431 =
        (C3642 - (((C2198 * C2061) * cnst10) + ((C2885 * C3633) * cnst34))) *
        C3394;
    const double C3448 = C3431 * cnst47;
    const double C1072 =
        C3458 - (((C968 * C2061) * cnst10) + (C3408 * cnst112));
    const double C2069 =
        ((C3448 - ((C1072 * C2058) * cnst10)) - ((C2258 * C3420) * cnst39)) * p;
    const double C468 = (C2080 - ((C922 * C2077) * cnst2)) - (C2069 * cnst2);
    const double C65 = C468 + (yAB * C245);
    gx[4] += C65;
    gy[3] += C65;
    const double cnst584 = C968 * cnst2;
    const double C516 = (C2076 - (C2077 * cnst584)) - ((C1072 * p) * cnst2);
    const double C107 = C468 + (xAB * C516);
    gx[10] += C107;
    gy[9] += C107;
    const double cnst596 =
        (C3641 - (((C1055 * C2061) * cnst10) + ((C2198 * C3633) * cnst34))) *
        de;
    gx[12] += (yAB * C309) - (((cnst596 + (C1072 * C2075)) + C2069) * cnst2);
    const double C1117 =
        ((C968 - cnst112) * cnst10) -
        (((C1072 * C2061) * cnst10) + ((C2258 * C3427) * cnst39));
    const double C128 =
        ((cnst584 - ((C1072 * C2077) * cnst2)) - ((C1117 * p) * cnst2)) +
        (yAB * C516);
    gx[13] += C128;
    gy[12] += C128;
    const double C2073 =
        (-(((C1072 * C2065) * cnst10) + ((C2258 * C3429) * cnst39))) * p;
    const double C130 = (yAB * C723) - (((C1072 * C2078) + C2073) * cnst2);
    gx[14] += C130;
    gz[12] += C130;
    const double C561 = (C2081 - ((C1087 * C2077) * cnst2)) - (C2073 * cnst2);
    const double C149 = C561 + (zAB * C516);
    gx[16] += C149;
    gy[15] += C149;
    const double C191 = C561 + (yAB * C585);
    gx[22] += C191;
    gy[21] += C191;
    const double C1355 = -(((C1415 * C2058) * cnst10) + (C3397 * cnst312));
    const double C659 = -(((C1279 * C2078) + (C1355 * p)) * cnst2);
    const double C2905 =
        -(((C2835 * C2065) * cnst10) + ((C2939 * C3429) * cnst39));
    const double C2723 =
        C3469 - (((C2655 * C2065) * cnst10) + ((C2905 * C3429) * cnst39));
    const double C1616 =
        C3468 - (((C1415 * C2065) * cnst10) + (C3410 * cnst312));
    const double cnst659 =
        ((-(((C1616 * C2058) * cnst10) + ((C2723 * C3420) * cnst39))) * p) *
        cnst2;
    const double C707 = (C2092 - ((C1355 * C2078) * cnst2)) - cnst659;
    const double C95 = C707 + (zAB * C659);
    gy[8] += C95;
    gz[7] += C95;
    const double cnst660 = C1415 * cnst2;
    const double C800 = (C2086 - (C2078 * cnst660)) - ((C1616 * p) * cnst2);
    const double C179 = C707 + (xAB * C800);
    gy[20] += C179;
    gz[19] += C179;
    const double C2099 =
        ((C3449 - ((C1616 * C2061) * cnst10)) - ((C2723 * C3427) * cnst39)) * p;
    gy[25] += (zAB * C593) - (((cnst497 + (C1616 * C2077)) + C2099) * cnst2);
    const double cnst676 = C1766 * cnst2;
    const double C3049 = -(((C2987 * C2061) * cnst10) + (C3408 * C3440));
    const double cnst686 = (C3049 * C2132) * cnst39;
    const double C1868 =
        C3470 - (((C1766 * C2061) * cnst10) + (C3408 * cnst686));
    const double C532 = (C2104 - (C2077 * cnst676)) - ((C1868 * p) * cnst2);
    const double C776 =
        ((C1370 * cnst0) - ((C1487 * C2078) * cnst2)) - (C2099 * cnst2);
    const double C158 = C776 + (zAB * C532);
    gy[17] += C158;
    gz[16] += C158;
    const double C200 = C776 + (yAB * C800);
    gy[23] += C200;
    gz[22] += C200;
    const double C1659 =
        ((C1415 - cnst312) * cnst10) -
        (((C1616 * C2065) * cnst10) + ((C2723 * C3429) * cnst39));
    const double C221 =
        ((cnst660 - ((C1616 * C2078) * cnst2)) - ((C1659 * p) * cnst2)) +
        (zAB * C800);
    gy[26] += C221;
    gz[25] += C221;
    const double cnst722 =
        ((-(((C2835 * C2058) * cnst10) + ((C2939 * C3420) * cnst39))) * C3420) *
        cnst39;
    const double C2594 = C3469 - (((C2580 * C2058) * cnst10) + cnst722);
    const double C1281 =
        ((C1279 - cnst550) * cnst10) -
        (((C1280 * C2058) * cnst10) + ((C2594 * C3420) * cnst39));
    const double C49 =
        ((cnst540 - ((C1280 * C2075) * cnst2)) - ((C1281 * p) * cnst2)) +
        (xAB * C245);
    gy[0] += C49;
    gx[1] += C49;
    const double cnst739 =
        (C3641 - (((C888 * C2058) * cnst10) + ((C2147 * C3632) * cnst34))) * de;
    const double C3422 =
        (C3642 - (((C2147 * C2058) * cnst10) + ((C2425 * C3632) * cnst34))) *
        C3394;
    const double C3443 = C3422 * cnst47;
    const double C2087 =
        ((C3443 - ((C1280 * C2061) * cnst10)) - ((C2594 * C3427) * cnst39)) * p;
    gy[1] += (xAB * C452) - (((cnst739 + (C1280 * C2077)) + C2087) * cnst2);
    const double C2089 =
        (-(((C1280 * C2065) * cnst10) + ((C2594 * C3429) * cnst39))) * p;
    const double C53 = (xAB * C659) - (((C1280 * C2078) + C2089) * cnst2);
    gy[2] += C53;
    gz[1] += C53;
    const double C293 = (C2095 - ((C1355 * C2075) * cnst2)) - (C2089 * cnst2);
    const double C91 = C293 + (zAB * C245);
    gy[6] += C91;
    gx[7] += C91;
    const double C175 = C293 + (xAB * C585);
    gy[18] += C175;
    gx[19] += C175;
    const double C1721 = -(((C1766 * C2058) * cnst10) + (C3397 * cnst686));
    const double cnst783 =
        ((-(((C3256 * C2061) * cnst10) + ((C3358 * C3427) * cnst39))) * C3427) *
        cnst39;
    const double C3103 = C3471 - (((C3049 * C2061) * cnst10) + cnst783);
    const double cnst792 =
        ((-(((C1868 * C2058) * cnst10) + ((C3103 * C3420) * cnst39))) * p) *
        cnst2;
    const double C484 = (C2110 - ((C1721 * C2077) * cnst2)) - cnst792;
    const double C79 = C484 + (yAB * C659);
    gz[4] += C79;
    gy[5] += C79;
    const double C121 = C484 + (xAB * C532);
    gz[10] += C121;
    gy[11] += C121;
    const double C1912 =
        ((C1766 - cnst686) * cnst10) -
        (((C1868 * C2061) * cnst10) + ((C3103 * C3427) * cnst39));
    const double C142 =
        ((cnst676 - ((C1868 * C2077) * cnst2)) - ((C1912 * p) * cnst2)) +
        (yAB * C532);
    gz[13] += C142;
    gy[14] += C142;
    const double C2116 =
        ((C3448 - ((C1868 * C2065) * cnst10)) - ((C3103 * C3429) * cnst39)) * p;
    gz[14] += (yAB * C739) - (((cnst596 + (C1868 * C2078)) + C2116) * cnst2);
    const double cnst829 =
        ((-(((C3256 * C2058) * cnst10) + ((C3358 * C3420) * cnst39))) * C3420) *
        cnst39;
    const double C3015 = C3471 - (((C3001 * C2058) * cnst10) + cnst829);
    const double C1677 =
        ((C1675 - cnst451) * cnst10) -
        (((C1676 * C2058) * cnst10) + ((C3015 * C3420) * cnst39));
    const double C56 =
        ((cnst441 - ((C1676 * C2075) * cnst2)) - ((C1677 * p) * cnst2)) +
        (xAB * C253);
    gz[0] += C56;
    gx[2] += C56;
    const double cnst849 =
        ((-(((C1676 * C2061) * cnst10) + ((C3015 * C3427) * cnst39))) * p) *
        cnst2;
    const double C277 = (C2109 - ((C1721 * C2075) * cnst2)) - cnst849;
    const double C77 = C277 + (yAB * C253);
    gz[3] += C77;
    gx[5] += C77;
    const double C119 = C277 + (xAB * C723);
    gz[9] += C119;
    gx[11] += C119;
    const double C2107 =
        ((C3443 - ((C1676 * C2065) * cnst10)) - ((C3015 * C3429) * cnst39)) * p;
    gz[2] += (xAB * C667) - (((cnst739 + (C1676 * C2078)) + C2107) * cnst2);
    const double cnst869 =
        ((C3455 - ((C2655 * C2061) * cnst10)) - ((C2905 * C3427) * cnst39)) *
        C3420;
    const double cnst874 =
        (cnst182 + (C1355 * C2077)) +
        ((-(((C1487 * C2058) * cnst10) + (cnst869 * cnst39))) * p);
    const double C500 = -(cnst874 * cnst2);
    gy[7] += C500 + (zAB * C452);
    gy[19] += C500 + (xAB * C593);
    const double cnst886 =
        ((-(((C3076 * C2061) * cnst10) + ((C3324 * C3427) * cnst39))) * C3420) *
        cnst39;
    const double cnst890 = (cnst106 + (C1721 * C2078)) +
                           ((-(((C1883 * C2058) * cnst10) + cnst886)) * p);
    const double C691 = -(cnst890 * cnst2);
    gz[5] += C691 + (yAB * C667);
    gz[11] += C691 + (xAB * C739);
    const double C877 =
        ((C3443 - ((C876 * C2058) * cnst10)) - ((C2167 * C3420) * cnst39)) +
        ((C875 - cnst68) * cnst10);
    const double C236 =
        ((C875 * cnst2) - ((cnst739 + (C876 * C2075)) * cnst2)) -
        ((C877 * p) * cnst2);
    gx[0] += C236 + (xAB * C237);
    const double C1516 =
        ((C3448 - ((C1472 * C2061) * cnst10)) - ((C2682 * C3427) * cnst39)) +
        ((C1370 - cnst244) * cnst10);
    const double C546 =
        ((C1370 * cnst2) - ((cnst596 + (C1472 * C2077)) * cnst2)) -
        ((C1516 * p) * cnst2);
    gy[13] += C546 + (yAB * C524);
    const double C2055 =
        ((C3449 - ((C2012 * C2065) * cnst10)) - ((C3144 * C3429) * cnst39)) +
        ((C1811 - cnst367) * cnst10);
    const double C850 =
        ((C1811 * cnst2) - ((cnst497 + (C2012 * C2078)) * cnst2)) -
        ((C2055 * p) * cnst2);
    gz[26] += C850 + (zAB * C808);
    const double cnst950 =
        ((-(((C2230 * C2061) * cnst10) + ((C2483 * C3427) * cnst39))) * C3420) *
        cnst39;
    const double cnst957 =
        ((-(((C2226 * C2061) * cnst10) + ((C2900 * C3633) * cnst34))) * C3394) *
        cnst47;
    const double cnst961 =
        (cnst306 + (C1087 * C2075)) +
        (((cnst957 - ((C1087 * C2058) * cnst10)) - cnst950) * p);
    const double C354 = -(cnst961 * cnst2);
    gx[15] += C354 + (zAB * C309);
    gx[21] += C354 + (yAB * C378);
}
