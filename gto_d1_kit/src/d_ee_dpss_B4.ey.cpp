/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2010_2(const double ae,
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
    const double cnst0 = std::sqrt(3);
    const double q = ce + de;
    const double cnst1 = 1 / (2 * q);
    const double p = ae + be;
    const double cnst2 = 1 / p;
    const double yAB = yA - yB;
    const double C998 = be * yAB;
    const double C1066 = p * q;
    const double C1067 = p + q;
    const double cnst3 = 1 / (C1066 * (std::sqrt(C1067)));
    const double C2442 = std::pow(Pi, 2.5);
    const double C2475 = 4 * C2442;
    const double xAB = xA - xB;
    const double C2440 = bs[0];
    const double cnst5 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst11 =
        -(((ce * de) * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst11);
    const double C2441 = ae * be;
    const double zAB = zA - zB;
    const double kab = std::exp(
        (-((C2441 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C2495 = kcd * (kab * C2441);
    const double C2505 = C2440 * C2495;
    const double C2439 = C1067 * p;
    const double cnst20 = 1 / C2439;
    const double C2423 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst5);
    const double C2437 = bs[1];
    const double C2421 = C1066 * be;
    const double C2494 = kcd * (kab * C2421);
    const double C2504 = C2437 * C2494;
    const double cnst31 =
        ((((C2423 * C2504) * cnst20) - ((xAB * C2505) * cnst2)) * C2475) *
        cnst3;
    const double C1072 = -cnst31;
    const double C2429 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst5);
    const double C2507 = C2437 * C2495;
    const double C2444 = bs[2];
    const double C2506 = C2444 * C2494;
    const double cnst46 =
        ((((C2423 * C2506) * cnst20) - ((xAB * C2507) * cnst2)) * C2475) *
        cnst3;
    const double C1073 = -cnst46;
    const double C2456 = (C1073 * C1066) * cnst20;
    const double C252 = -(((C1072 * C998) * cnst2) + (C2429 * C2456));
    const double C1015 = C252 * cnst1;
    const double C1001 = be * zAB;
    const double C1012 = C1001 + (de * zCD);
    const double C2431 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst5);
    const double C315 = -(((C1072 * C1001) * cnst2) + (C2431 * C2456));
    const double C2510 = C2444 * C2495;
    const double C2446 = bs[3];
    const double C2509 = C2446 * C2494;
    const double cnst69 =
        ((((C2423 * C2509) * cnst20) - ((xAB * C2510) * cnst2)) * C2475) *
        cnst3;
    const double C1357 = -cnst69;
    const double C2477 = (C1357 * C1066) * cnst20;
    const double C1221 = -(((C1073 * C1001) * cnst2) + (C2431 * C2477));
    const double cnst73 = (C1221 * C1066) * cnst20;
    const double C421 = -(((C315 * C998) * cnst2) + (C2429 * cnst73));
    const double C2461 = C2429 * C1066;
    const double cnst79 = 1 / (2 * p);
    const double C2508 = (C1073 - C2477) * cnst79;
    const double C2462 = C2431 * C1066;
    const double C2512 = C2446 * C2495;
    const double C2511 = (bs[4]) * C2494;
    const double cnst86 =
        ((((C2423 * C2511) * cnst20) - ((xAB * C2512) * cnst2)) * C2475) *
        cnst3;
    const double C1482 = -cnst86;
    const double C1445 =
        -(((C1357 * C1001) * cnst2) + ((C1482 * C2462) * cnst20));
    const double C1237 =
        C2508 - (((C1221 * C1001) * cnst2) + ((C1445 * C2462) * cnst20));
    const double C2503 = (C1072 - C2456) * cnst79;
    const double C284 = C2503 - (((C315 * C1001) * cnst2) + (C2431 * cnst73));
    const double C1007 =
        (-(((C284 * C998) * cnst2) + ((C1237 * C2461) * cnst20))) * p;
    gx[5] += cnst0 * ((C1015 - ((C421 * C1012) * cnst5)) - (C1007 * cnst5));
    const double C1017 = C315 * cnst1;
    const double C1011 = C998 + (de * yCD);
    const double cnst116 =
        ((-(((C1357 * C998) * cnst2) + ((C1482 * C2461) * cnst20))) * C2461) *
        cnst20;
    const double C1148 = -(((C1073 * C998) * cnst2) + (C2429 * C2477));
    const double C1164 = C2508 - (((C1148 * C998) * cnst2) + cnst116);
    const double cnst129 = (C1148 * C1066) * cnst20;
    const double C236 = C2503 - (((C252 * C998) * cnst2) + (C2429 * cnst129));
    const double C1005 =
        (-(((C236 * C1001) * cnst2) + ((C1164 * C2462) * cnst20))) * p;
    gx[4] += cnst0 * ((C1017 - ((C421 * C1011) * cnst5)) - (C1005 * cnst5));
    const double C996 = be * xAB;
    const double cnst142 =
        ((((C2429 * C2504) * cnst20) - ((yAB * C2505) * cnst2)) * C2475) *
        cnst3;
    const double C1533 = -cnst142;
    const double cnst151 =
        ((((C2429 * C2506) * cnst20) - ((yAB * C2507) * cnst2)) * C2475) *
        cnst3;
    const double C1534 = -cnst151;
    const double C2480 = (C1534 * C1066) * cnst20;
    const double C465 = -(((C1533 * C996) * cnst2) + (C2423 * C2480));
    const double C1029 = C465 * cnst1;
    const double C590 = -(((C1533 * C1001) * cnst2) + (C2431 * C2480));
    const double cnst168 =
        ((((C2429 * C2509) * cnst20) - ((yAB * C2510) * cnst2)) * C2475) *
        cnst3;
    const double C1822 = -cnst168;
    const double C2481 = (C1822 * C1066) * cnst20;
    const double C1679 = -(((C1534 * C1001) * cnst2) + (C2431 * C2481));
    const double cnst172 = (C1679 * C1066) * cnst20;
    const double C650 = -(((C590 * C996) * cnst2) + (C2423 * cnst172));
    const double C2455 = C2423 * C1066;
    const double C2514 = (C1534 - C2481) * cnst79;
    const double cnst184 =
        ((((C2429 * C2511) * cnst20) - ((yAB * C2512) * cnst2)) * C2475) *
        cnst3;
    const double C1933 = -cnst184;
    const double C1896 =
        -(((C1822 * C1001) * cnst2) + ((C1933 * C2462) * cnst20));
    const double C1694 =
        C2514 - (((C1679 * C1001) * cnst2) + ((C1896 * C2462) * cnst20));
    const double C2513 = (C1533 - C2480) * cnst79;
    const double C559 = C2513 - (((C590 * C1001) * cnst2) + (C2431 * cnst172));
    const double C1026 =
        (-(((C559 * C996) * cnst2) + ((C1694 * C2455) * cnst20))) * p;
    gy[11] += cnst0 * ((C1029 - ((C650 * C1012) * cnst5)) - (C1026 * cnst5));
    const double C1031 = C590 * cnst1;
    const double C1010 = C996 + (de * xCD);
    const double cnst214 =
        ((-(((C1822 * C996) * cnst2) + ((C1933 * C2455) * cnst20))) * C2455) *
        cnst20;
    const double C1549 = -(((C1534 * C996) * cnst2) + (C2423 * C2481));
    const double C1564 = C2514 - (((C1549 * C996) * cnst2) + cnst214);
    const double cnst227 = (C1549 * C1066) * cnst20;
    const double C466 = C2513 - (((C465 * C996) * cnst2) + (C2423 * cnst227));
    const double C1023 =
        (-(((C466 * C1001) * cnst2) + ((C1564 * C2462) * cnst20))) * p;
    gy[9] += cnst0 * ((C1031 - ((C650 * C1010) * cnst5)) - (C1023 * cnst5));
    const double cnst240 =
        ((((C2431 * C2504) * cnst20) - ((zAB * C2505) * cnst2)) * C2475) *
        cnst3;
    const double C1984 = -cnst240;
    const double cnst249 =
        ((((C2431 * C2506) * cnst20) - ((zAB * C2507) * cnst2)) * C2475) *
        cnst3;
    const double C1985 = -cnst249;
    const double C2484 = (C1985 * C1066) * cnst20;
    const double C737 = -(((C1984 * C996) * cnst2) + (C2423 * C2484));
    const double C1045 = C737 * cnst1;
    const double C800 = -(((C1984 * C998) * cnst2) + (C2429 * C2484));
    const double cnst266 =
        ((((C2431 * C2509) * cnst20) - ((zAB * C2510) * cnst2)) * C2475) *
        cnst3;
    const double C2273 = -cnst266;
    const double C2485 = (C2273 * C1066) * cnst20;
    const double C2058 = -(((C1985 * C998) * cnst2) + (C2429 * C2485));
    const double cnst270 = (C2058 * C1066) * cnst20;
    const double C878 = -(((C800 * C996) * cnst2) + (C2423 * cnst270));
    const double C2516 = (C1985 - C2485) * cnst79;
    const double cnst282 =
        ((((C2431 * C2511) * cnst20) - ((zAB * C2512) * cnst2)) * C2475) *
        cnst3;
    const double C2382 = -cnst282;
    const double cnst289 =
        ((-(((C2273 * C998) * cnst2) + ((C2382 * C2461) * cnst20))) * C2461) *
        cnst20;
    const double C2073 = C2516 - (((C2058 * C998) * cnst2) + cnst289);
    const double C2515 = (C1984 - C2484) * cnst79;
    const double C784 = C2515 - (((C800 * C998) * cnst2) + (C2429 * cnst270));
    const double C1040 =
        (-(((C784 * C996) * cnst2) + ((C2073 * C2455) * cnst20))) * p;
    gz[1] += cnst0 * ((C1045 - ((C878 * C1011) * cnst5)) - (C1040 * cnst5));
    const double C1044 = C800 * cnst1;
    const double cnst312 =
        ((-(((C2273 * C996) * cnst2) + ((C2382 * C2455) * cnst20))) * C2455) *
        cnst20;
    const double C2000 = -(((C1985 * C996) * cnst2) + (C2423 * C2485));
    const double C2015 = C2516 - (((C2000 * C996) * cnst2) + cnst312);
    const double cnst325 = (C2000 * C1066) * cnst20;
    const double C738 = C2515 - (((C737 * C996) * cnst2) + (C2423 * cnst325));
    const double C1038 =
        (-(((C738 * C998) * cnst2) + ((C2015 * C2461) * cnst20))) * p;
    gz[0] += cnst0 * ((C1044 - ((C878 * C1010) * cnst5)) - (C1038 * cnst5));
    const double cnst332 = 1 / C1067;
    const double C2676 = C2423 * q;
    const double cnst333 = 2 * ((C2442 * kab) * kcd);
    const double C1086 = (cnst333 * C2437) * cnst3;
    const double C2471 = (C1086 * be) * cnst2;
    const double C1353 = (cnst333 * C2444) * cnst3;
    const double C2681 = (C1353 * q) * cnst332;
    const double C1324 = -((zAB * C2471) + (C2431 * C2681));
    const double C1085 = (cnst333 * C2440) * cnst3;
    const double C2457 = (C1085 * be) * cnst2;
    const double C2675 = (C1086 * q) * cnst332;
    const double C2469 = ((-((zAB * C2457) + (C2431 * C2675))) * be) * cnst2;
    const double cnst348 =
        ((-((xAB * C2469) + ((C1324 * C2676) * cnst332))) * be) * cnst5;
    const double cnst354 = 1 / (p * C2439);
    const double C2678 = C2431 * q;
    const double C1478 = (cnst333 * C2446) * cnst3;
    const double C2478 = (C1353 * be) * cnst2;
    const double C1907 = -((zAB * C2478) + ((C1478 * C2678) * cnst332));
    const double C2500 = (C1907 * C2421) * cnst354;
    const double C2482 = (C1324 * be) * cnst2;
    const double C1765 = ((C2482 - ((C1679 * C998) * cnst2)) - C2500) -
                         ((C1896 * C2461) * cnst20);
    const double C2492 = (C1324 * C2421) * cnst354;
    const double C693 =
        ((C2469 - ((C590 * C998) * cnst2)) - C2492) - (C2429 * cnst172);
    const double C1030 =
        (-(((C693 * C996) * cnst2) + ((C1765 * C2455) * cnst20))) * p;
    gy[10] += cnst0 * ((cnst348 - ((C650 * C1011) * cnst5)) - (C1030 * cnst5));
    const double C1292 = -((yAB * C2471) + (C2429 * C2681));
    const double C2467 = ((-((yAB * C2457) + (C2429 * C2675))) * be) * cnst2;
    const double cnst386 =
        ((-((xAB * C2467) + ((C1292 * C2676) * cnst332))) * be) * cnst5;
    const double C2497 = (C1478 * C2421) * cnst354;
    const double C2346 = ((C2478 - ((C2273 * C1001) * cnst2)) - C2497) -
                         ((C2382 * C2462) * cnst20);
    const double C2493 = (C1353 * C2421) * cnst354;
    const double C2130 =
        ((C2471 - ((C1985 * C1001) * cnst2)) - C2493) - (C2431 * C2485);
    const double cnst407 =
        ((-(((C2130 * C998) * cnst2) + ((C2346 * C2461) * cnst20))) * C2455) *
        cnst20;
    const double C2487 = (C1086 * C2421) * cnst354;
    const double C862 =
        ((C2457 - ((C1984 * C1001) * cnst2)) - C2487) - (C2431 * C2484);
    const double cnst416 = (C2130 * C1066) * cnst20;
    const double C965 = -(((C862 * C998) * cnst2) + (C2429 * cnst416));
    const double C1046 = (-(((C965 * C996) * cnst2) + cnst407)) * p;
    gz[2] += cnst0 * ((cnst386 - ((C878 * C1012) * cnst5)) - (C1046 * cnst5));
    const double C189 =
        ((C2457 - ((C1072 * C996) * cnst2)) - C2487) - (C2423 * C2456);
    const double C1016 = C189 * cnst1;
    const double C377 =
        ((C2469 - ((C315 * C996) * cnst2)) - C2492) - (C2423 * cnst73);
    const double C2686 = (C1086 - C2681) * cnst79;
    const double C2490 =
        ((C2686 - ((zAB * C2482) + ((C1907 * C2678) * cnst332))) * C2421) *
        cnst354;
    const double C2685 = (C1085 - C2675) * cnst79;
    const double C2433 =
        (C2685 - ((zAB * C2469) + ((C1324 * C2678) * cnst332))) * be;
    const double C2465 = C2433 * cnst2;
    const double C285 = ((C2465 - ((C284 * C996) * cnst2)) - C2490) -
                        ((C1237 * C2455) * cnst20);
    const double C1014 = (C285 * p) * cnst5;
    gx[11] += cnst0 * ((C1016 - ((C377 * C1012) * cnst5)) - C1014);
    const double C2677 = C2429 * q;
    const double cnst454 =
        (-((yAB * C2469) + ((C1324 * C2677) * cnst332))) * be;
    const double cnst455 = cnst454 * cnst5;
    const double cnst465 =
        ((-(((C1221 * C998) * cnst2) + ((C1445 * C2461) * cnst20))) * C2455) *
        cnst20;
    const double cnst476 =
        ((cnst454 * cnst2) - ((C421 * C996) * cnst2)) -
        (((-((yAB * C2482) + ((C1907 * C2677) * cnst332))) * C2421) * cnst354);
    const double C1009 = (cnst476 - cnst465) * p;
    gx[3] += cnst0 * ((cnst455 - ((C421 * C1010) * cnst5)) - (C1009 * cnst5));
    const double C2491 = (C1292 * C2421) * cnst354;
    const double C332 =
        ((C2467 - ((C252 * C996) * cnst2)) - C2491) - (C2423 * cnst129);
    const double C1862 = -((yAB * C2478) + ((C1478 * C2677) * cnst332));
    const double cnst495 = (C1292 * be) * cnst2;
    const double C2489 =
        ((C2686 - ((yAB * cnst495) + ((C1862 * C2677) * cnst332))) * C2421) *
        cnst354;
    const double C2432 =
        (C2685 - ((yAB * C2467) + ((C1292 * C2677) * cnst332))) * be;
    const double C2463 = C2432 * cnst2;
    const double C237 = ((C2463 - ((C236 * C996) * cnst2)) - C2489) -
                        ((C1164 * C2455) * cnst20);
    const double C1013 = (C237 * p) * cnst5;
    gx[1] += cnst0 * ((C1016 - ((C332 * C1011) * cnst5)) - C1013);
    const double C528 =
        ((C2457 - ((C1533 * C998) * cnst2)) - C2487) - (C2429 * C2480);
    const double C1028 = C528 * cnst1;
    const double C575 = ((C2465 - ((C559 * C998) * cnst2)) - C2490) -
                        ((C1694 * C2461) * cnst20);
    const double C1033 = (C575 * p) * cnst5;
    gy[5] += cnst0 * ((C1028 - ((C693 * C1012) * cnst5)) - C1033);
    const double C1607 =
        ((C2471 - ((C1534 * C998) * cnst2)) - C2493) - (C2429 * C2481);
    const double cnst528 = (C1607 * C1066) * cnst20;
    const double C606 = -(((C528 * C996) * cnst2) + (C2423 * cnst528));
    const double C1383 = -((xAB * C2478) + ((C1478 * C2676) * cnst332));
    const double C1064 = -((xAB * C2471) + (C2423 * C2681));
    const double cnst546 = (C1064 * be) * cnst2;
    const double C2488 =
        ((C2686 - ((xAB * cnst546) + ((C1383 * C2676) * cnst332))) * C2421) *
        cnst354;
    const double cnst555 = ((-((xAB * C2457) + (C2423 * C2675))) * be) * cnst2;
    const double C2427 =
        (C2685 - ((xAB * cnst555) + ((C1064 * C2676) * cnst332))) * be;
    const double C2459 = C2427 * cnst2;
    const double C482 = ((C2459 - ((C466 * C998) * cnst2)) - C2488) -
                        ((C1564 * C2461) * cnst20);
    const double C1032 = (C482 * p) * cnst5;
    gy[0] += cnst0 * ((C1028 - ((C606 * C1010) * cnst5)) - C1032);
    const double C1047 = C862 * cnst1;
    const double C816 = ((C2463 - ((C784 * C1001) * cnst2)) - C2489) -
                        ((C2073 * C2462) * cnst20);
    const double C1049 = (C816 * p) * cnst5;
    gz[4] += cnst0 * ((C1047 - ((C965 * C1011) * cnst5)) - C1049);
    const double C922 = -(((C862 * C996) * cnst2) + (C2423 * cnst416));
    const double C769 = ((C2459 - ((C738 * C1001) * cnst2)) - C2488) -
                        ((C2015 * C2462) * cnst20);
    const double C1048 = (C769 * p) * cnst5;
    gz[9] += cnst0 * ((C1047 - ((C922 * C1010) * cnst5)) - C1048);
    gy[2] += cnst0 * (-(((C606 * C1012) + C1030) * cnst5));
    gy[3] += cnst0 * (-(((C693 * C1010) + C1030) * cnst5));
    gz[10] += cnst0 * (-(((C922 * C1011) + C1046) * cnst5));
    gz[3] += cnst0 * (-(((C965 * C1010) + C1046) * cnst5));
    const double C1387 = ((C2478 - ((C1357 * C996) * cnst2)) - C2497) -
                         ((C1482 * C2455) * cnst20);
    const double C1071 =
        ((C2471 - ((C1073 * C996) * cnst2)) - C2493) - (C2423 * C2477);
    const double cnst619 =
        ((cnst546 - ((C1071 * C996) * cnst2)) - ((C1383 * C2421) * cnst354)) -
        ((C1387 * C2455) * cnst20);
    const double C1105 = cnst619 + C2508;
    const double cnst623 = (C1071 * C1066) * cnst20;
    const double cnst631 =
        ((cnst555 - ((C189 * C996) * cnst2)) - ((C1064 * C2421) * cnst354)) -
        (C2423 * cnst623);
    const double C188 = cnst631 + C2503;
    const double C1000 =
        (-(((C188 * C998) * cnst2) + ((C1105 * C2461) * cnst20))) * p;
    gx[0] += cnst0 *
             (((cnst386 - ((C332 * C1010) * cnst5)) + C1015) - (C1000 * cnst5));
    const double C1003 =
        (-(((C188 * C1001) * cnst2) + ((C1105 * C2462) * cnst20))) * p;
    gx[9] += cnst0 *
             (((cnst348 - ((C377 * C1010) * cnst5)) + C1017) - (C1003 * cnst5));
    const double C1867 = ((C2478 - ((C1822 * C998) * cnst2)) - C2497) -
                         ((C1933 * C2461) * cnst20);
    const double cnst664 =
        ((cnst495 - ((C1607 * C998) * cnst2)) - ((C1862 * C2421) * cnst354)) -
        ((C1867 * C2461) * cnst20);
    const double C1622 = cnst664 + C2514;
    const double C512 =
        (((C2467 - ((C528 * C998) * cnst2)) - C2491) - (C2429 * cnst528)) +
        C2513;
    const double C1024 =
        (-(((C512 * C996) * cnst2) + ((C1622 * C2455) * cnst20))) * p;
    gy[1] += cnst0 *
             (((cnst386 - ((C606 * C1011) * cnst5)) + C1029) - (C1024 * cnst5));
    const double C1025 =
        (-(((C512 * C1001) * cnst2) + ((C1622 * C2462) * cnst20))) * p;
    gy[4] += cnst0 *
             (((cnst455 - ((C693 * C1011) * cnst5)) + C1031) - (C1025 * cnst5));
    const double cnst697 = ((C2482 - ((C2130 * C1001) * cnst2)) - C2500) -
                           ((C2346 * C2462) * cnst20);
    const double C2145 = cnst697 + C2516;
    const double C831 =
        (((C2469 - ((C862 * C1001) * cnst2)) - C2492) - (C2431 * cnst416)) +
        C2515;
    const double C1042 =
        (-(((C831 * C996) * cnst2) + ((C2145 * C2455) * cnst20))) * p;
    gz[11] += cnst0 * (((cnst348 - ((C922 * C1012) * cnst5)) + C1045) -
                       (C1042 * cnst5));
    const double C1043 =
        (-(((C831 * C998) * cnst2) + ((C2145 * C2461) * cnst20))) * p;
    gz[5] += cnst0 *
             (((cnst455 - ((C965 * C1012) * cnst5)) + C1044) - (C1043 * cnst5));
    gx[2] += cnst0 * (-(((C332 * C1012) + C1009) * cnst5));
    gx[10] += cnst0 * (-(((C377 * C1011) + C1009) * cnst5));
    const double cnst726 = 0.5 * cnst0;
    const double C739 = ((C737 - cnst325) * cnst2) -
                        (((C738 * C996) * cnst2) + ((C2015 * C2455) * cnst20));
    const double C46 =
        ((C737 * cnst5) - ((C738 * C1010) * cnst5)) - ((C739 * p) * cnst5);
    const double C67 = -(((C784 * C1010) + C1040) * cnst5);
    gz[12] += (cnst726 * C46) - (cnst726 * C67);
    const double C801 = ((C800 - cnst270) * cnst2) -
                        (((C784 * C998) * cnst2) + ((C2073 * C2461) * cnst20));
    const double C74 =
        ((C800 * cnst5) - ((C784 * C1011) * cnst5)) - ((C801 * p) * cnst5);
    const double cnst761 = ((C738 * C1011) + C1038) * cnst5;
    gz[13] += (cnst726 * (-cnst761)) - (cnst726 * C74);
    gz[7] +=
        ((0.5 * cnst761) - (0.5 * C74)) - (((C831 * C1011) + C1043) * cnst5);
    const double cnst769 = C2432 * cnst5;
    const double C81 = (cnst769 - ((C784 * C1012) * cnst5)) - C1049;
    const double cnst774 = C2427 * cnst5;
    const double C60 = (cnst774 - ((C738 * C1012) * cnst5)) - C1048;
    gz[14] += (cnst726 * C60) - (cnst726 * C81);
    gz[6] +=
        ((-(0.5 * C46)) - (0.5 * C67)) - (((C831 * C1010) + C1042) * cnst5);
    const double C253 = ((C252 - cnst129) * cnst2) -
                        (((C236 * C998) * cnst2) + ((C1164 * C2461) * cnst20));
    const double C70 =
        ((C252 * cnst5) - ((C236 * C1011) * cnst5)) - ((C253 * p) * cnst5);
    const double cnst802 = ((C188 * C1011) + C1000) * cnst5;
    gx[13] += (cnst726 * (-cnst802)) - (cnst726 * C70);
    gx[7] +=
        ((0.5 * cnst802) - (0.5 * C70)) - (((C284 * C1011) + C1007) * cnst5);
    const double C77 = -(((C236 * C1012) + C1005) * cnst5);
    const double cnst816 = ((C188 * C1012) + C1003) * cnst5;
    gx[14] += (cnst726 * (-cnst816)) - (cnst726 * C77);
    const double C316 = ((C315 - cnst73) * cnst2) -
                        (((C284 * C1001) * cnst2) + ((C1237 * C2462) * cnst20));
    gx[8] +=
        ((0.5 * cnst816) - (0.5 * C77)) +
        (((C315 * cnst5) - ((C284 * C1012) * cnst5)) - ((C316 * p) * cnst5));
    const double C467 = ((C465 - cnst227) * cnst2) -
                        (((C466 * C996) * cnst2) + ((C1564 * C2455) * cnst20));
    const double C44 =
        ((C465 * cnst5) - ((C466 * C1010) * cnst5)) - ((C467 * p) * cnst5);
    const double C65 = -(((C512 * C1010) + C1024) * cnst5);
    gy[12] += (cnst726 * C44) - (cnst726 * C65);
    const double cnst854 = ((C466 * C1012) + C1023) * cnst5;
    const double C79 = -(((C512 * C1012) + C1025) * cnst5);
    gy[14] += (cnst726 * (-cnst854)) - (cnst726 * C79);
    const double cnst861 = C2433 * cnst5;
    const double cnst874 = ((C2465 - ((C831 * C1001) * cnst2)) - C2490) -
                           ((C2145 * C2462) * cnst20);
    const double C102 =
        ((cnst861 - ((C831 * C1012) * cnst5)) + (C862 * cnst5)) -
        (((cnst874 + ((C862 - cnst416) * cnst2)) * p) * cnst5);
    gz[8] += ((-(0.5 * C60)) - (0.5 * C81)) + C102;
    const double C63 = (cnst769 - ((C236 * C1010) * cnst5)) - C1013;
    const double cnst898 = ((C2459 - ((C188 * C996) * cnst2)) - C2488) -
                           ((C1105 * C2455) * cnst20);
    const double C40 = ((cnst774 - ((C188 * C1010) * cnst5)) + (C189 * cnst5)) -
                       (((cnst898 + ((C189 - cnst623) * cnst2)) * p) * cnst5);
    gx[12] += (cnst726 * C40) - (cnst726 * C63);
    gy[6] +=
        ((-(0.5 * C44)) - (0.5 * C65)) - (((C559 * C1010) + C1026) * cnst5);
    const double C51 = (cnst774 - ((C466 * C1011) * cnst5)) - C1032;
    const double cnst926 = ((C2463 - ((C512 * C998) * cnst2)) - C2489) -
                           ((C1622 * C2461) * cnst20);
    const double C72 = ((cnst769 - ((C512 * C1011) * cnst5)) + (C528 * cnst5)) -
                       (((cnst926 + ((C528 - cnst528) * cnst2)) * p) * cnst5);
    gy[13] += (cnst726 * C51) - (cnst726 * C72);
    const double C591 = ((C590 - cnst172) * cnst2) -
                        (((C559 * C1001) * cnst2) + ((C1694 * C2462) * cnst20));
    gy[8] +=
        ((0.5 * cnst854) - (0.5 * C79)) +
        (((C590 * cnst5) - ((C559 * C1012) * cnst5)) - ((C591 * p) * cnst5));
    gy[7] += ((-(0.5 * C51)) - (0.5 * C72)) +
             ((cnst861 - ((C559 * C1011) * cnst5)) - C1033);
    gx[6] += ((-(0.5 * C40)) - (0.5 * C63)) +
             ((cnst861 - ((C284 * C1010) * cnst5)) - C1014);
}
