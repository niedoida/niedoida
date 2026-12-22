/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1110_4(const double ae,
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
    const double zAB = zA - zB;
    const double q = ce + de;
    const double cnst0 = 1 / q;
    const double p = ae + be;
    const double cnst1 = 1 / p;
    const double xAB = xA - xB;
    const double C2058 = be * xAB;
    const double C2138 = p * q;
    const double C2139 = p + q;
    const double cnst2 = 1 / (C2138 * (std::sqrt(C2139)));
    const double C3406 = bs[0];
    const double C3407 = ce * de;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C3407 * cnst0) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double C3411 = std::pow(Pi, 2.5);
    const double yAB = yA - yB;
    const double cnst15 =
        -(((ae * be) * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst15);
    const double cnst16 = 2 * ((C3411 * kab) * kcd);
    const double C3505 = (cnst16 * C3406) * cnst2;
    const double C3403 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst0);
    const double cnst26 = 1 / C2139;
    const double C3408 = bs[1];
    const double C2155 = (cnst16 * C3408) * cnst2;
    const double C3637 = (C2155 * q) * cnst26;
    const double C888 = -(((C3505 * C2058) * cnst1) + (C3403 * C3637));
    const double cnst31 = (C888 * de) * cnst0;
    const double C2061 = be * yAB;
    const double C2077 = C2061 + (de * yCD);
    const double C3431 = 4 * C3411;
    const double C3450 = kcd * (kab * C3407);
    const double C3465 = C3406 * C3450;
    const double cnst34 = 1 / (q * C2139);
    const double C3414 =
        (((ae * yA) + (be * yB)) * cnst1) - (((ce * yC) + (de * yD)) * cnst0);
    const double C3400 = C2138 * de;
    const double C3451 = kcd * (kab * C3400);
    const double C3466 = C3408 * C3451;
    const double C1295 =
        ((((yCD * C3465) * cnst0) + ((C3414 * C3466) * cnst34)) * C3431) *
        cnst2;
    const double cnst47 = 1 / (C2139 * p);
    const double C3467 = C3408 * C3450;
    const double C3417 = bs[2];
    const double C3468 = C3417 * C3451;
    const double C2572 =
        ((((yCD * C3467) * cnst0) + ((C3414 * C3468) * cnst34)) * C3431) *
        cnst2;
    const double C3442 = (C2572 * C2138) * cnst47;
    const double C1279 = -(((C1295 * C2058) * cnst1) + (C3403 * C3442));
    const double cnst56 = C1279 * cnst0;
    const double cnst60 = 1 / (C2139 * C2138);
    const double C3448 = (C2155 * C3400) * cnst60;
    const double C1370 = (C3448 - ((C1295 * C2061) * cnst1)) - (C3414 * C3442);
    const double C3470 = C3417 * C3450;
    const double C3419 = bs[3];
    const double C3471 = C3419 * C3451;
    const double C2841 =
        ((((yCD * C3470) * cnst0) + ((C3414 * C3471) * cnst34)) * C3431) *
        cnst2;
    const double C3443 = (C2841 * C2138) * cnst47;
    const double C2409 = (cnst16 * C3417) * cnst2;
    const double C3456 = (C2409 * C3400) * cnst60;
    const double C2634 = (C3456 - ((C2572 * C2061) * cnst1)) - (C3414 * C3443);
    const double cnst78 = (C2634 * C2138) * cnst47;
    const double C1325 = -(((C1370 * C2058) * cnst1) + (C3403 * cnst78));
    const double C2090 = C1325 * p;
    const double C452 = (cnst31 - (C2077 * cnst56)) - (C2090 * cnst0);
    const double C2065 = be * zAB;
    const double C3416 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst0);
    const double C1188 = -(((C3505 * C2065) * cnst1) + (C3416 * C3637));
    const double C3638 = C3403 * q;
    const double C3643 = (C2409 * q) * cnst26;
    const double C2232 = -(((C2155 * C2065) * cnst1) + (C3416 * C3643));
    const double cnst103 =
        ((-(((C1188 * C2058) * cnst1) + ((C2232 * C3638) * cnst26))) * de) *
        cnst0;
    const double C1415 = -(((C1295 * C2065) * cnst1) + (C3416 * C3442));
    const double C2661 = -(((C2572 * C2065) * cnst1) + (C3416 * C3443));
    const double cnst115 = (C2661 * C2138) * cnst47;
    const double C1355 = -(((C1415 * C2058) * cnst1) + (C3403 * cnst115));
    const double C3425 = C3403 * C2138;
    const double C3433 = C3414 * C2138;
    const double C3435 = C3416 * C2138;
    const double C3472 = C3419 * C3450;
    const double C3473 = (bs[4]) * C3451;
    const double C2945 =
        ((((yCD * C3472) * cnst0) + ((C3414 * C3473) * cnst34)) * C3431) *
        cnst2;
    const double C2911 =
        -(((C2841 * C2065) * cnst1) + ((C2945 * C3435) * cnst47));
    const double C3640 = C3416 * q;
    const double C2520 = (cnst16 * C3419) * cnst2;
    const double C2906 =
        -(((C2409 * C2065) * cnst1) + ((C2520 * C3640) * cnst26));
    const double C3461 = (C2906 * C3400) * cnst60;
    const double cnst143 =
        ((C3461 - ((C2661 * C2061) * cnst1)) - ((C2911 * C3433) * cnst47)) *
        C3425;
    const double C3453 = (C2232 * C3400) * cnst60;
    const double C1487 =
        (C3453 - ((C1415 * C2061) * cnst1)) - (C3414 * cnst115);
    const double C2096 =
        (-(((C1487 * C2058) * cnst1) + (cnst143 * cnst47))) * p;
    const double C500 = (cnst103 - ((C1355 * C2077) * cnst0)) - (C2096 * cnst0);
    gy[7] += C500 + (zAB * C452);
    const double cnst154 = (C1188 * de) * cnst0;
    const double cnst155 = C1415 * cnst0;
    const double C2099 = C1487 * p;
    const double C593 = (cnst154 - (C2077 * cnst155)) - (C2099 * cnst0);
    gy[19] += C500 + (xAB * C593);
    const double C2078 = C2065 + (de * zCD);
    const double C1691 =
        ((((zCD * C3465) * cnst0) + ((C3416 * C3466) * cnst34)) * C3431) *
        cnst2;
    const double C2993 =
        ((((zCD * C3467) * cnst0) + ((C3416 * C3468) * cnst34)) * C3431) *
        cnst2;
    const double C3445 = (C2993 * C2138) * cnst47;
    const double C1675 = -(((C1691 * C2058) * cnst1) + (C3403 * C3445));
    const double cnst176 = C1675 * cnst0;
    const double C1811 = (C3448 - ((C1691 * C2065) * cnst1)) - (C3416 * C3445);
    const double C3262 =
        ((((zCD * C3470) * cnst0) + ((C3416 * C3471) * cnst34)) * C3431) *
        cnst2;
    const double C3446 = (C3262 * C2138) * cnst47;
    const double C3082 = (C3456 - ((C2993 * C2065) * cnst1)) - (C3416 * C3446);
    const double cnst196 = (C3082 * C2138) * cnst47;
    const double C1751 = -(((C1811 * C2058) * cnst1) + (C3403 * cnst196));
    const double C2112 = C1751 * p;
    const double C667 = (cnst31 - (C2078 * cnst176)) - (C2112 * cnst0);
    const double C1055 = -(((C3505 * C2061) * cnst1) + (C3414 * C3637));
    const double C2204 = -(((C2155 * C2061) * cnst1) + (C3414 * C3643));
    const double cnst215 =
        ((-(((C1055 * C2058) * cnst1) + ((C2204 * C3638) * cnst26))) * de) *
        cnst0;
    const double C1766 = -(((C1691 * C2061) * cnst1) + (C3414 * C3445));
    const double C3055 = -(((C2993 * C2061) * cnst1) + (C3414 * C3446));
    const double cnst227 = (C3055 * C2138) * cnst47;
    const double C1721 = -(((C1766 * C2058) * cnst1) + (C3403 * cnst227));
    const double C3364 =
        ((((zCD * C3472) * cnst0) + ((C3416 * C3473) * cnst34)) * C3431) *
        cnst2;
    const double C3458 = (C2520 * C3400) * cnst60;
    const double C3330 =
        (C3458 - ((C3262 * C2065) * cnst1)) - ((C3364 * C3435) * cnst47);
    const double cnst250 =
        ((-(((C3082 * C2061) * cnst1) + ((C3330 * C3433) * cnst47))) * C3425) *
        cnst47;
    const double C1883 = -(((C1811 * C2061) * cnst1) + (C3414 * cnst196));
    const double C2116 = (-(((C1883 * C2058) * cnst1) + cnst250)) * p;
    const double C691 = (cnst215 - ((C1721 * C2078) * cnst0)) - (C2116 * cnst0);
    gz[5] += C691 + (yAB * C667);
    const double cnst260 = (C1055 * de) * cnst0;
    const double cnst261 = C1766 * cnst0;
    const double C2119 = C1883 * p;
    const double C739 = (cnst260 - (C2078 * cnst261)) - (C2119 * cnst0);
    gz[11] += C691 + (xAB * C739);
    const double C2144 =
        ((((xCD * C3467) * cnst0) + ((C3403 * C3468) * cnst34)) * C3431) *
        cnst2;
    const double C3426 = (C2144 * C2138) * cnst47;
    const double C892 =
        ((((xCD * C3465) * cnst0) + ((C3403 * C3466) * cnst34)) * C3431) *
        cnst2;
    const double C876 = (C3448 - ((C892 * C2058) * cnst1)) - (C3403 * C3426);
    const double C2413 =
        ((((xCD * C3470) * cnst0) + ((C3403 * C3471) * cnst34)) * C3431) *
        cnst2;
    const double C3440 = (C2413 * C2138) * cnst47;
    const double C2208 = -(((C2144 * C2061) * cnst1) + (C3414 * C3440));
    const double cnst294 = (C2208 * C2138) * cnst47;
    const double C3452 = (C2204 * C3400) * cnst60;
    const double C968 = -(((C892 * C2061) * cnst1) + (C3414 * C3426));
    const double C922 = (C3452 - ((C968 * C2058) * cnst1)) - (C3403 * cnst294);
    const double C2064 = C922 * p;
    const double C245 = -(((C876 * C2077) + C2064) * cnst0);
    const double cnst306 = 1 / (2 * p);
    const double C3464 = (C892 - C3426) * cnst306;
    const double C2143 = (C3456 - ((C2144 * C2058) * cnst1)) - (C3403 * C3440);
    const double cnst312 = (C2143 * C2138) * cnst47;
    const double C2136 = -(((C2155 * C2058) * cnst1) + (C3403 * C3643));
    const double cnst323 =
        (((C2136 * C3400) * cnst60) - ((C876 * C2058) * cnst1)) -
        (C3403 * cnst312);
    const double C875 = cnst323 + C3464;
    const double C3469 = (C2144 - C3440) * cnst306;
    const double C2524 =
        ((((xCD * C3472) * cnst0) + ((C3403 * C3473) * cnst34)) * C3431) *
        cnst2;
    const double cnst336 =
        ((C3458 - ((C2413 * C2058) * cnst1)) - ((C2524 * C3425) * cnst47)) *
        C3425;
    const double C2431 =
        -(((C2409 * C2058) * cnst1) + ((C2520 * C3638) * cnst26));
    const double cnst348 =
        (((C2431 * C3400) * cnst60) - ((C2143 * C2058) * cnst1)) -
        (cnst336 * cnst47);
    const double C2173 = cnst348 + C3469;
    const double C2063 =
        (-(((C875 * C2061) * cnst1) + ((C2173 * C3433) * cnst47))) * p;
    gx[1] += (xAB * C245) - (((C875 * C2077) + C2063) * cnst0);
    const double cnst356 = 1 / (2 * q);
    const double C2076 = C892 * cnst356;
    const double C2075 = C2058 + (de * xCD);
    const double cnst357 = C876 * cnst0;
    const double C237 =
        ((cnst31 - (C2075 * cnst357)) + C2076) - ((C875 * p) * cnst0);
    const double C2079 = C968 * cnst356;
    const double C261 =
        ((cnst215 - ((C922 * C2075) * cnst0)) + C2079) - (C2063 * cnst0);
    gx[3] += C261 + (yAB * C237);
    const double cnst369 = C968 * cnst0;
    const double C309 = (cnst260 - (C2075 * cnst369)) - (C2064 * cnst0);
    gx[9] += C261 + (xAB * C309);
    const double C2236 = -(((C2144 * C2065) * cnst1) + (C3416 * C3440));
    const double cnst380 = (C2236 * C2138) * cnst47;
    const double C1014 = -(((C892 * C2065) * cnst1) + (C3416 * C3426));
    const double C952 = (C3453 - ((C1014 * C2058) * cnst1)) - (C3403 * cnst380);
    const double C2068 = C952 * p;
    const double C253 = -(((C876 * C2078) + C2068) * cnst0);
    const double C2067 =
        (-(((C875 * C2065) * cnst1) + ((C2173 * C3435) * cnst47))) * p;
    gx[2] += (xAB * C253) - (((C875 * C2078) + C2067) * cnst0);
    const double C2082 = C1014 * cnst356;
    const double C285 =
        ((cnst103 - ((C952 * C2075) * cnst0)) + C2082) - (C2067 * cnst0);
    gx[6] += C285 + (zAB * C237);
    const double cnst406 = C1014 * cnst0;
    const double C378 = (cnst154 - (C2075 * cnst406)) - (C2068 * cnst0);
    gx[18] += C285 + (xAB * C378);
    const double C2094 = C1279 * cnst356;
    const double C3475 = (C2572 - C3443) * cnst306;
    const double cnst421 =
        ((C3458 - ((C2841 * C2061) * cnst1)) - ((C2945 * C3433) * cnst47)) *
        C3433;
    const double C3639 = C3414 * q;
    const double C2891 =
        -(((C2409 * C2061) * cnst1) + ((C2520 * C3639) * cnst26));
    const double cnst433 =
        (((C2891 * C3400) * cnst60) - ((C2634 * C2061) * cnst1)) -
        (cnst421 * cnst47);
    const double C2688 = cnst433 + C3475;
    const double C3474 = (C1295 - C3442) * cnst306;
    const double C1472 =
        ((C3452 - ((C1370 * C2061) * cnst1)) - (C3414 * cnst78)) + C3474;
    const double C2095 =
        (-(((C1472 * C2058) * cnst1) + ((C2688 * C3425) * cnst47))) * p;
    const double C476 =
        ((cnst215 - ((C1325 * C2077) * cnst0)) + C2094) - (C2095 * cnst0);
    gy[4] += C476 + (yAB * C452);
    const double C2088 = C1295 * cnst356;
    const double cnst445 = C1370 * cnst0;
    const double C524 =
        ((cnst260 - (C2077 * cnst445)) + C2088) - ((C1472 * p) * cnst0);
    gy[10] += C476 + (xAB * C524);
    const double C516 = -(((C1370 * C2075) + C2090) * cnst0);
    gy[12] += (yAB * C516) - (((C1472 * C2075) + C2095) * cnst0);
    const double C532 = -(((C1370 * C2078) + C2099) * cnst0);
    const double C2100 =
        (-(((C1472 * C2065) * cnst1) + ((C2688 * C3435) * cnst47))) * p;
    gy[14] += (yAB * C532) - (((C1472 * C2078) + C2100) * cnst0);
    const double C2097 = C1415 * cnst356;
    const double cnst478 =
        ((-(((C1188 * C2061) * cnst1) + ((C2232 * C3639) * cnst26))) * de) *
        cnst0;
    const double C569 =
        ((cnst478 - ((C1487 * C2077) * cnst0)) + C2097) - (C2100 * cnst0);
    gy[16] += C569 + (zAB * C524);
    gy[22] += C569 + (yAB * C593);
    const double C2114 = C1675 * cnst356;
    const double C3477 = (C2993 - C3446) * cnst306;
    const double C3150 =
        ((C3461 - ((C3082 * C2065) * cnst1)) - ((C3330 * C3435) * cnst47)) +
        C3477;
    const double C3476 = (C1691 - C3445) * cnst306;
    const double C2012 =
        ((C3453 - ((C1811 * C2065) * cnst1)) - (C3416 * cnst196)) + C3476;
    const double C2118 =
        (-(((C2012 * C2058) * cnst1) + ((C3150 * C3425) * cnst47))) * p;
    const double C715 =
        ((cnst103 - ((C1751 * C2078) * cnst0)) + C2114) - (C2118 * cnst0);
    gz[8] += C715 + (zAB * C667);
    const double C2108 = C1691 * cnst356;
    const double cnst507 = C1811 * cnst0;
    const double C808 =
        ((cnst154 - (C2078 * cnst507)) + C2108) - ((C2012 * p) * cnst0);
    gz[20] += C715 + (xAB * C808);
    const double C792 = -(((C1811 * C2075) + C2112) * cnst0);
    gz[24] += (zAB * C792) - (((C2012 * C2075) + C2118) * cnst0);
    const double C800 = -(((C1811 * C2077) + C2119) * cnst0);
    const double C2121 =
        (-(((C2012 * C2061) * cnst1) + ((C3150 * C3433) * cnst47))) * p;
    gz[25] += (zAB * C800) - (((C2012 * C2077) + C2121) * cnst0);
    const double C2113 = C1766 * cnst356;
    const double C784 =
        ((cnst478 - ((C1883 * C2078) * cnst0)) + C2113) - (C2121 * cnst0);
    gz[17] += C784 + (zAB * C739);
    gz[23] += C784 + (yAB * C808);
    const double C2080 = C876 * cnst356;
    const double C2489 =
        -(((C2413 * C2065) * cnst1) + ((C2524 * C3435) * cnst47));
    const double C2307 =
        C3469 - (((C2236 * C2065) * cnst1) + ((C2489 * C3435) * cnst47));
    const double C3648 = (C2155 - C3643) * cnst306;
    const double C3438 =
        (C3648 - (((C2232 * C2065) * cnst1) + ((C2906 * C3640) * cnst26))) *
        C3400;
    const double C3455 = C3438 * cnst60;
    const double C1219 =
        C3464 - (((C1014 * C2065) * cnst1) + (C3416 * cnst380));
    const double C2083 =
        (((C3455 - ((C1219 * C2058) * cnst1)) - ((C2307 * C3425) * cnst47)) *
         p) *
        cnst0;
    const double C301 = (C2080 - ((C952 * C2078) * cnst0)) - C2083;
    gx[8] += C301 + (zAB * C253);
    const double C394 = (C2076 - (C2078 * cnst406)) - ((C1219 * p) * cnst0);
    gx[20] += C301 + (xAB * C394);
    const double C3647 = (C3505 - C3637) * cnst306;
    const double cnst579 =
        (C3647 - (((C1188 * C2065) * cnst1) + ((C2232 * C3640) * cnst26))) * de;
    const double cnst580 = cnst579 * cnst0;
    gx[24] += ((cnst580 - ((C1219 * C2075) * cnst0)) - C2083) + (zAB * C378);
    const double C1087 = -(((C1014 * C2061) * cnst1) + (C3414 * cnst380));
    const double C2072 = C1087 * p;
    const double C386 = -(((C1014 * C2077) + C2072) * cnst0);
    const double C2074 =
        (-(((C1219 * C2061) * cnst1) + ((C2307 * C3433) * cnst47))) * p;
    gx[25] += (zAB * C386) - (((C1219 * C2077) + C2074) * cnst0);
    const double C325 = -(((C968 * C2078) + C2072) * cnst0);
    const double C370 = (C2079 - ((C1087 * C2078) * cnst0)) - (C2074 * cnst0);
    gx[17] += C370 + (zAB * C325);
    gx[23] += C370 + (yAB * C394);
    const double C1263 =
        ((C1014 - cnst380) * cnst1) -
        (((C1219 * C2065) * cnst1) + ((C2307 * C3435) * cnst47));
    gx[26] += ((cnst406 - ((C1219 * C2078) * cnst0)) - ((C1263 * p) * cnst0)) +
              (zAB * C394);
    const double cnst632 =
        ((-(((C2236 * C2061) * cnst1) + ((C2489 * C3433) * cnst47))) * C3425) *
        cnst47;
    const double cnst639 =
        ((-(((C2232 * C2061) * cnst1) + ((C2906 * C3639) * cnst26))) * C3400) *
        cnst60;
    const double C2070 = ((cnst639 - ((C1087 * C2058) * cnst1)) - cnst632) * p;
    const double C354 = (cnst478 - ((C1087 * C2075) * cnst0)) - (C2070 * cnst0);
    gx[15] += C354 + (zAB * C309);
    gx[21] += C354 + (yAB * C378);
    const double cnst655 =
        ((-(((C2413 * C2061) * cnst1) + ((C2524 * C3433) * cnst47))) * C3433) *
        cnst47;
    const double C2264 = C3469 - (((C2208 * C2061) * cnst1) + cnst655);
    const double C3437 =
        (C3648 - (((C2204 * C2061) * cnst1) + ((C2891 * C3639) * cnst26))) *
        C3400;
    const double C3454 = C3437 * cnst60;
    const double C1072 = C3464 - (((C968 * C2061) * cnst1) + (C3414 * cnst294));
    const double C2081 =
        (((C3454 - ((C1072 * C2058) * cnst1)) - ((C2264 * C3425) * cnst47)) *
         p) *
        cnst0;
    const double C269 = (C2080 - ((C922 * C2077) * cnst0)) - C2081;
    gx[4] += C269 + (yAB * C245);
    const double C317 = (C2076 - (C2077 * cnst369)) - ((C1072 * p) * cnst0);
    gx[10] += C269 + (xAB * C317);
    const double cnst684 =
        (C3647 - (((C1055 * C2061) * cnst1) + ((C2204 * C3639) * cnst26))) * de;
    const double cnst685 = cnst684 * cnst0;
    gx[12] += ((cnst685 - ((C1072 * C2075) * cnst0)) - C2081) + (yAB * C309);
    const double C1117 =
        ((C968 - cnst294) * cnst1) -
        (((C1072 * C2061) * cnst1) + ((C2264 * C3433) * cnst47));
    gx[13] += ((cnst369 - ((C1072 * C2077) * cnst0)) - ((C1117 * p) * cnst0)) +
              (yAB * C317);
    const double C2073 =
        (-(((C1072 * C2065) * cnst1) + ((C2264 * C3435) * cnst47))) * p;
    gx[14] += (yAB * C325) - (((C1072 * C2078) + C2073) * cnst0);
    const double C362 = (C2082 - ((C1087 * C2077) * cnst0)) - (C2073 * cnst0);
    gx[16] += C362 + (zAB * C317);
    gx[22] += C362 + (yAB * C386);
    const double C2092 = C1355 * p;
    const double C460 = -(((C1279 * C2078) + C2092) * cnst0);
    const double C2729 =
        C3475 - (((C2661 * C2065) * cnst1) + ((C2911 * C3435) * cnst47));
    const double C1616 =
        C3474 - (((C1415 * C2065) * cnst1) + (C3416 * cnst115));
    const double C2098 =
        (-(((C1616 * C2058) * cnst1) + ((C2729 * C3425) * cnst47))) * p;
    const double C508 = (C2094 - ((C1355 * C2078) * cnst0)) - (C2098 * cnst0);
    gy[8] += C508 + (zAB * C460);
    const double C601 = (C2088 - (C2078 * cnst155)) - ((C1616 * p) * cnst0);
    gy[20] += C508 + (xAB * C601);
    const double C585 = -(((C1415 * C2075) + C2092) * cnst0);
    gy[24] += (zAB * C585) - (((C1616 * C2075) + C2098) * cnst0);
    const double C2093 = C1370 * cnst356;
    const double C2103 =
        (((C3455 - ((C1616 * C2061) * cnst1)) - ((C2729 * C3433) * cnst47)) *
         p) *
        cnst0;
    const double C577 = (C2093 - ((C1487 * C2078) * cnst0)) - C2103;
    gy[17] += C577 + (zAB * C532);
    gy[23] += C577 + (yAB * C601);
    gy[25] += ((cnst580 - ((C1616 * C2077) * cnst0)) - C2103) + (zAB * C593);
    const double C1659 =
        ((C1415 - cnst115) * cnst1) -
        (((C1616 * C2065) * cnst1) + ((C2729 * C3435) * cnst47));
    gy[26] += ((cnst155 - ((C1616 * C2078) * cnst0)) - ((C1659 * p) * cnst0)) +
              (zAB * C601);
    const double C2586 = -(((C2572 * C2058) * cnst1) + (C3403 * C3443));
    const double cnst787 = (C2586 * C2138) * cnst47;
    const double C1280 =
        C3474 - (((C1279 * C2058) * cnst1) + (C3403 * cnst787));
    const double C444 = (C2088 - (C2075 * cnst56)) - ((C1280 * p) * cnst0);
    const double cnst804 =
        ((-(((C2841 * C2058) * cnst1) + ((C2945 * C3425) * cnst47))) * C3425) *
        cnst47;
    const double C2600 = C3475 - (((C2586 * C2058) * cnst1) + cnst804);
    const double C1281 =
        ((C1279 - cnst787) * cnst1) -
        (((C1280 * C2058) * cnst1) + ((C2600 * C3425) * cnst47));
    gy[0] += ((cnst56 - ((C1280 * C2075) * cnst0)) - ((C1281 * p) * cnst0)) +
             (xAB * C444);
    const double cnst822 =
        ((C3647 - (((C888 * C2058) * cnst1) + ((C2136 * C3638) * cnst26))) *
         de) *
        cnst0;
    const double C3428 =
        (C3648 - (((C2136 * C2058) * cnst1) + ((C2431 * C3638) * cnst26))) *
        C3400;
    const double C3449 = C3428 * cnst60;
    const double C2102 =
        (((C3449 - ((C1280 * C2061) * cnst1)) - ((C2600 * C3433) * cnst47)) *
         p) *
        cnst0;
    gy[1] += ((cnst822 - ((C1280 * C2077) * cnst0)) - C2102) + (xAB * C452);
    const double C468 = (C2093 - ((C1325 * C2075) * cnst0)) - C2102;
    gy[3] += C468 + (yAB * C444);
    gy[9] += C468 + (xAB * C516);
    const double C2091 =
        (-(((C1280 * C2065) * cnst1) + ((C2600 * C3435) * cnst47))) * p;
    gy[2] += (xAB * C460) - (((C1280 * C2078) + C2091) * cnst0);
    const double C492 = (C2097 - ((C1355 * C2075) * cnst0)) - (C2091 * cnst0);
    gy[6] += C492 + (zAB * C444);
    gy[18] += C492 + (xAB * C585);
    const double C2110 = C1721 * p;
    const double C659 = -(((C1675 * C2077) + C2110) * cnst0);
    const double cnst869 =
        ((-(((C3262 * C2061) * cnst1) + ((C3364 * C3433) * cnst47))) * C3433) *
        cnst47;
    const double C3109 = C3477 - (((C3055 * C2061) * cnst1) + cnst869);
    const double C1868 =
        C3476 - (((C1766 * C2061) * cnst1) + (C3414 * cnst227));
    const double C2115 =
        (-(((C1868 * C2058) * cnst1) + ((C3109 * C3425) * cnst47))) * p;
    const double C683 = (C2114 - ((C1721 * C2077) * cnst0)) - (C2115 * cnst0);
    gz[4] += C683 + (yAB * C659);
    const double C731 = (C2108 - (C2077 * cnst261)) - ((C1868 * p) * cnst0);
    gz[10] += C683 + (xAB * C731);
    const double C723 = -(((C1766 * C2075) + C2110) * cnst0);
    gz[12] += (yAB * C723) - (((C1868 * C2075) + C2115) * cnst0);
    const double C1912 =
        ((C1766 - cnst227) * cnst1) -
        (((C1868 * C2061) * cnst1) + ((C3109 * C3433) * cnst47));
    gz[13] += ((cnst261 - ((C1868 * C2077) * cnst0)) - ((C1912 * p) * cnst0)) +
              (yAB * C731);
    const double C2123 =
        (((C3454 - ((C1868 * C2065) * cnst1)) - ((C3109 * C3435) * cnst47)) *
         p) *
        cnst0;
    gz[14] += ((cnst685 - ((C1868 * C2078) * cnst0)) - C2123) + (yAB * C739);
    const double C2117 = C1811 * cnst356;
    const double C776 = (C2117 - ((C1883 * C2077) * cnst0)) - C2123;
    gz[16] += C776 + (zAB * C731);
    gz[22] += C776 + (yAB * C800);
    const double C3007 = -(((C2993 * C2058) * cnst1) + (C3403 * C3446));
    const double cnst931 = (C3007 * C2138) * cnst47;
    const double C1676 =
        C3476 - (((C1675 * C2058) * cnst1) + (C3403 * cnst931));
    const double C651 = (C2108 - (C2075 * cnst176)) - ((C1676 * p) * cnst0);
    const double cnst948 =
        ((-(((C3262 * C2058) * cnst1) + ((C3364 * C3425) * cnst47))) * C3425) *
        cnst47;
    const double C3021 = C3477 - (((C3007 * C2058) * cnst1) + cnst948);
    const double C1677 =
        ((C1675 - cnst931) * cnst1) -
        (((C1676 * C2058) * cnst1) + ((C3021 * C3425) * cnst47));
    gz[0] += ((cnst176 - ((C1676 * C2075) * cnst0)) - ((C1677 * p) * cnst0)) +
             (xAB * C651);
    const double C2109 =
        (-(((C1676 * C2061) * cnst1) + ((C3021 * C3433) * cnst47))) * p;
    gz[1] += (xAB * C659) - (((C1676 * C2077) + C2109) * cnst0);
    const double C675 = (C2113 - ((C1721 * C2075) * cnst0)) - (C2109 * cnst0);
    gz[3] += C675 + (yAB * C651);
    gz[9] += C675 + (xAB * C723);
    const double C2122 =
        (((C3449 - ((C1676 * C2065) * cnst1)) - ((C3021 * C3435) * cnst47)) *
         p) *
        cnst0;
    gz[2] += ((cnst822 - ((C1676 * C2078) * cnst0)) - C2122) + (xAB * C667);
    const double C699 = (C2117 - ((C1751 * C2075) * cnst0)) - C2122;
    gz[6] += C699 + (zAB * C651);
    gz[18] += C699 + (xAB * C792);
    const double C484 = -(((C1325 * C2078) + C2096) * cnst0);
    gy[5] += C484 + (yAB * C460);
    gy[11] += C484 + (xAB * C532);
    const double C561 = -(((C1487 * C2075) + C2096) * cnst0);
    gy[15] += C561 + (zAB * C516);
    gy[21] += C561 + (yAB * C585);
    const double C707 = -(((C1751 * C2077) + C2116) * cnst0);
    gz[7] += C707 + (zAB * C659);
    gz[19] += C707 + (xAB * C800);
    const double C768 = -(((C1883 * C2075) + C2116) * cnst0);
    gz[15] += C768 + (zAB * C723);
    gz[21] += C768 + (yAB * C792);
    const double C877 =
        ((C3449 - ((C875 * C2058) * cnst1)) - ((C2173 * C3425) * cnst47)) +
        ((C876 - cnst312) * cnst1);
    const double C236 =
        ((cnst822 - ((C875 * C2075) * cnst0)) + cnst357) - ((C877 * p) * cnst0);
    gx[0] += C236 + (xAB * C237);
    const double C1516 =
        ((C3454 - ((C1472 * C2061) * cnst1)) - ((C2688 * C3433) * cnst47)) +
        ((C1370 - cnst78) * cnst1);
    const double C546 = ((cnst685 - ((C1472 * C2077) * cnst0)) + cnst445) -
                        ((C1516 * p) * cnst0);
    gy[13] += C546 + (yAB * C524);
    const double C2055 =
        ((C3455 - ((C2012 * C2065) * cnst1)) - ((C3150 * C3435) * cnst47)) +
        ((C1811 - cnst196) * cnst1);
    const double C850 = ((cnst580 - ((C2012 * C2078) * cnst0)) + cnst507) -
                        ((C2055 * p) * cnst0);
    gz[26] += C850 + (zAB * C808);
    const double C277 = -(((C922 * C2078) + C2070) * cnst0);
    gx[5] += C277 + (yAB * C253);
    gx[11] += C277 + (xAB * C325);
    const double C293 = -(((C952 * C2077) + C2070) * cnst0);
    gx[7] += C293 + (zAB * C245);
    gx[19] += C293 + (xAB * C386);
}
