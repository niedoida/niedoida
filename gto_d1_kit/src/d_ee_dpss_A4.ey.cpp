/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2010_1(const double ae,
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
    const double C1060 = p * q;
    const double C1061 = p + q;
    const double cnst3 = 1 / (C1060 * (std::sqrt(C1061)));
    const double C2430 = std::pow(Pi, 2.5);
    const double C2454 = 4 * C2430;
    const double xAB = xA - xB;
    const double C2425 = bs[0];
    const double cnst5 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst11 =
        -(((ce * de) * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst11);
    const double C2426 = ae * be;
    const double zAB = zA - zB;
    const double kab = std::exp(
        (-((C2426 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C2477 = kcd * (kab * C2426);
    const double C2494 = C2425 * C2477;
    const double C2429 = C1061 * p;
    const double cnst20 = 1 / C2429;
    const double C2418 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst5);
    const double C2427 = bs[1];
    const double C2453 = kcd * (kab * C1060);
    const double C2495 = (C2427 * C2453) * ae;
    const double cnst31 =
        ((((xAB * C2494) * cnst2) + ((C2418 * C2495) * cnst20)) * C2454) *
        cnst3;
    const double C1064 = -cnst31;
    const double C2422 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst5);
    const double C2420 = 2 * p;
    const double cnst40 = 1 / (p * C2429);
    const double C2416 = ae * C1060;
    const double C996 = be * xAB;
    const double cnst41 = 2 * ((C2430 * kab) * kcd);
    const double C1058 = (cnst41 * C2427) * cnst3;
    const double cnst45 = 1 / C1061;
    const double C2432 = bs[2];
    const double C1361 = (cnst41 * C2432) * cnst3;
    const double C2671 = (C1361 * q) * cnst45;
    const double C1078 = -(((C1058 * C996) * cnst2) + (C2418 * C2671));
    const double cnst50 = (C1078 * C2416) * cnst40;
    const double C2444 = C2420 * cnst50;
    const double C465 = -(((C1064 * C998) * cnst2) + (C2422 * C2444));
    const double C1027 = C465 * cnst1;
    const double C1001 = be * zAB;
    const double C1012 = C1001 + (de * zCD);
    const double C2424 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst5);
    const double C737 = -(((C1064 * C1001) * cnst2) + (C2424 * C2444));
    const double C2496 = C2427 * C2477;
    const double C2497 = (C2432 * C2453) * ae;
    const double cnst71 =
        ((((xAB * C2496) * cnst2) + ((C2418 * C2497) * cnst20)) * C2454) *
        cnst3;
    const double C1065 = -cnst71;
    const double C2666 = C2418 * q;
    const double C2434 = bs[3];
    const double C1472 = (cnst41 * C2434) * cnst3;
    const double C1377 =
        -(((C1361 * C996) * cnst2) + ((C1472 * C2666) * cnst45));
    const double cnst81 = (C1377 * C2416) * cnst40;
    const double C2457 = C2420 * cnst81;
    const double C1994 = -(((C1065 * C1001) * cnst2) + (C2424 * C2457));
    const double cnst85 = (C1994 * C1060) * cnst20;
    const double C878 = -(((C737 * C998) * cnst2) + (C2422 * cnst85));
    const double C2446 = C2422 * C1060;
    const double cnst91 = 1 / C2420;
    const double C2498 = (C1065 - C2457) * cnst91;
    const double C2447 = C2424 * C1060;
    const double C2501 = C2434 * C2477;
    const double C2502 = ((bs[4]) * C2453) * ae;
    const double cnst98 =
        ((((xAB * C2501) * cnst2) + ((C2418 * C2502) * cnst20)) * C2454) *
        cnst3;
    const double C1476 = -cnst98;
    const double C2499 = C2432 * C2477;
    const double C2500 = (C2434 * C2453) * ae;
    const double cnst107 =
        ((((xAB * C2499) * cnst2) + ((C2418 * C2500) * cnst20)) * C2454) *
        cnst3;
    const double C1365 = -cnst107;
    const double C2282 =
        -(((C1365 * C1001) * cnst2) + ((C1476 * C2447) * cnst20));
    const double C1231 =
        C2498 - (((C1994 * C1001) * cnst2) + ((C2282 * C2447) * cnst20));
    const double C2493 = (C1064 - C2444) * cnst91;
    const double C284 = C2493 - (((C737 * C1001) * cnst2) + (C2424 * cnst85));
    const double C560 = -(((C284 * C998) * cnst2) + ((C1231 * C2446) * cnst20));
    const double C1024 = C560 * p;
    const double C142 = (C1027 - ((C878 * C1012) * cnst5)) - (C1024 * cnst5);
    const double res0 = cnst0 * C142;
    gx[5] += res0;
    gy[11] += res0;
    gz[2] += cnst0 * C142;
    const double C1041 = C737 * cnst1;
    const double C1011 = C998 + (de * yCD);
    const double C1831 =
        -(((C1365 * C998) * cnst2) + ((C1476 * C2446) * cnst20));
    const double C1543 = -(((C1065 * C998) * cnst2) + (C2422 * C2457));
    const double C1158 =
        C2498 - (((C1543 * C998) * cnst2) + ((C1831 * C2446) * cnst20));
    const double cnst148 = (C1543 * C1060) * cnst20;
    const double C236 = C2493 - (((C465 * C998) * cnst2) + (C2422 * cnst148));
    const double C785 =
        -(((C236 * C1001) * cnst2) + ((C1158 * C2447) * cnst20));
    const double C1036 = C785 * p;
    const double C116 = (C1041 - ((C878 * C1011) * cnst5)) - (C1036 * cnst5);
    const double res1 = cnst0 * C116;
    gx[4] += res1;
    gz[1] += res1;
    gy[10] += cnst0 * C116;
    const double cnst161 =
        ((((yAB * C2494) * cnst2) + ((C2422 * C2495) * cnst20)) * C2454) *
        cnst3;
    const double C1527 = -cnst161;
    const double C1286 = -(((C1058 * C998) * cnst2) + (C2422 * C2671));
    const double C2474 = (C1286 * C2416) * cnst40;
    const double C2459 = C2420 * C2474;
    const double C800 = -(((C1527 * C1001) * cnst2) + (C2424 * C2459));
    const double C1040 = C800 * cnst1;
    const double C1010 = C996 + (de * xCD);
    const double cnst179 =
        ((((yAB * C2496) * cnst2) + ((C2422 * C2497) * cnst20)) * C2454) *
        cnst3;
    const double C1528 = -cnst179;
    const double C2667 = C2422 * q;
    const double C1856 =
        -(((C1361 * C998) * cnst2) + ((C1472 * C2667) * cnst45));
    const double cnst186 = (C1856 * C2416) * cnst40;
    const double C2460 = C2420 * cnst186;
    const double C2504 = (C1528 - C2460) * cnst91;
    const double C2443 = C2418 * C1060;
    const double C1558 =
        C2504 - (((C1543 * C996) * cnst2) + ((C1831 * C2443) * cnst20));
    const double C2503 = (C1527 - C2459) * cnst91;
    const double C466 = C2503 - (((C465 * C996) * cnst2) + (C2418 * cnst148));
    const double C754 =
        -(((C466 * C1001) * cnst2) + ((C1558 * C2447) * cnst20));
    const double C1034 = C754 * p;
    const double C109 = (C1040 - ((C878 * C1010) * cnst5)) - (C1034 * cnst5);
    const double res2 = cnst0 * C109;
    gy[9] += res2;
    gz[0] += res2;
    gx[3] += cnst0 * C109;
    const double C2414 = ae * cnst2;
    const double C2665 = (C1058 * q) * cnst45;
    const double C2465 = C2414 * C2665;
    const double C2440 = C2414 - 1;
    const double C1057 = (cnst41 * C2425) * cnst3;
    const double C2464 = C2440 * C1057;
    const double C188 =
        ((C2464 - ((C1064 * C996) * cnst2)) - C2465) - (C2418 * C2444);
    const double C1014 = C188 * cnst1;
    const double cnst211 = ((C1057 * C1001) * cnst2) + (C2424 * C2665);
    const double cnst218 =
        ((((zAB * C2494) * cnst2) + ((C2424 * C2495) * cnst20)) * C2454) *
        cnst3;
    const double C1978 = -cnst218;
    const double C1318 = -(((C1058 * C1001) * cnst2) + (C2424 * C2671));
    const double C2476 = (C1318 * C2416) * cnst40;
    const double C2462 = C2420 * C2476;
    const double C2505 = (C1978 - C2462) * cnst91;
    const double C738 = C2505 - (((C737 * C996) * cnst2) + (C2418 * cnst85));
    const double C377 = cnst211 + C738;
    const double C2676 = (C1058 - C2671) * cnst91;
    const double C2668 = C2424 * q;
    const double C1901 =
        -(((C1361 * C1001) * cnst2) + ((C1472 * C2668) * cnst45));
    const double C2449 =
        (C2676 - (((C1318 * C1001) * cnst2) + ((C1901 * C2668) * cnst45))) *
        C2416;
    const double C2472 = C2449 * cnst40;
    const double C2675 = (C1057 - C2665) * cnst91;
    const double C1317 = -cnst211;
    const double C280 =
        C2675 - (((C1317 * C1001) * cnst2) + ((C1318 * C2668) * cnst45));
    const double C2471 = C2440 * C280;
    const double C285 = ((C2471 - ((C284 * C996) * cnst2)) - C2472) -
                        ((C1231 * C2443) * cnst20);
    const double C1006 = C285 * p;
    gx[11] += cnst0 * ((C1014 - ((C377 * C1012) * cnst5)) - (C1006 * cnst5));
    const double C862 =
        ((C2464 - ((C1978 * C1001) * cnst2)) - C2465) - (C2424 * C2462);
    const double C1043 = C862 * cnst1;
    const double cnst260 = ((C1057 * C996) * cnst2) + (C2418 * C2665);
    const double C922 = cnst260 + C284;
    const double cnst270 =
        ((((zAB * C2496) * cnst2) + ((C2424 * C2497) * cnst20)) * C2454) *
        cnst3;
    const double C1979 = -cnst270;
    const double C2490 = (C1901 * C2416) * cnst40;
    const double C2463 = C2420 * C2490;
    const double C2506 = (C1979 - C2463) * cnst91;
    const double C2009 =
        C2506 - (((C1994 * C996) * cnst2) + ((C2282 * C2443) * cnst20));
    const double C2445 =
        (C2676 - (((C1078 * C996) * cnst2) + ((C1377 * C2666) * cnst45))) *
        C2416;
    const double C2468 = C2445 * cnst40;
    const double C1077 = -cnst260;
    const double C184 =
        C2675 - (((C1077 * C996) * cnst2) + ((C1078 * C2666) * cnst45));
    const double C2467 = C2440 * C184;
    const double C769 = ((C2467 - ((C738 * C1001) * cnst2)) - C2468) -
                        ((C2009 * C2447) * cnst20);
    const double C1035 = C769 * p;
    gz[9] += cnst0 * ((C1043 - ((C922 * C1010) * cnst5)) - (C1035 * cnst5));
    const double cnst296 = ((C1057 * C998) * cnst2) + (C2422 * C2665);
    const double C332 = cnst296 + C466;
    const double C2448 =
        (C2676 - (((C1286 * C998) * cnst2) + ((C1856 * C2667) * cnst45))) *
        C2416;
    const double C2470 = C2448 * cnst40;
    const double C1285 = -cnst296;
    const double C232 =
        C2675 - (((C1285 * C998) * cnst2) + ((C1286 * C2667) * cnst45));
    const double C2469 = C2440 * C232;
    const double C237 = ((C2469 - ((C236 * C996) * cnst2)) - C2470) -
                        ((C1158 * C2443) * cnst20);
    const double C1004 = C237 * p;
    gx[1] += cnst0 * ((C1014 - ((C332 * C1011) * cnst5)) - (C1004 * cnst5));
    const double C528 =
        ((C2464 - ((C1527 * C998) * cnst2)) - C2465) - (C2422 * C2459);
    const double C1026 = C528 * cnst1;
    const double C606 = cnst260 + C236;
    const double C482 = ((C2467 - ((C466 * C998) * cnst2)) - C2468) -
                        ((C1558 * C2446) * cnst20);
    const double C1020 = C482 * p;
    gy[0] += cnst0 * ((C1026 - ((C606 * C1010) * cnst5)) - (C1020 * cnst5));
    const double C2052 = -(((C1528 * C1001) * cnst2) + (C2424 * C2460));
    const double cnst339 = (C2052 * C1060) * cnst20;
    const double C784 = C2505 - (((C800 * C998) * cnst2) + (C2422 * cnst339));
    const double C693 = cnst211 + C784;
    const double cnst351 =
        ((((yAB * C2501) * cnst2) + ((C2422 * C2502) * cnst20)) * C2454) *
        cnst3;
    const double C1927 = -cnst351;
    const double cnst360 =
        ((((yAB * C2499) * cnst2) + ((C2422 * C2500) * cnst20)) * C2454) *
        cnst3;
    const double C1816 = -cnst360;
    const double C2311 =
        -(((C1816 * C1001) * cnst2) + ((C1927 * C2447) * cnst20));
    const double C1688 =
        C2504 - (((C2052 * C1001) * cnst2) + ((C2311 * C2447) * cnst20));
    const double C559 = C2503 - (((C800 * C1001) * cnst2) + (C2424 * cnst339));
    const double C575 = ((C2471 - ((C559 * C998) * cnst2)) - C2472) -
                        ((C1688 * C2446) * cnst20);
    const double C1025 = C575 * p;
    gy[5] += cnst0 * ((C1026 - ((C693 * C1012) * cnst5)) - (C1025 * cnst5));
    const double C965 = cnst296 + C559;
    const double C2067 =
        C2506 - (((C2052 * C998) * cnst2) + ((C2311 * C2446) * cnst20));
    const double C816 = ((C2469 - ((C784 * C1001) * cnst2)) - C2470) -
                        ((C2067 * C2447) * cnst20);
    const double C1037 = C816 * p;
    gz[4] += cnst0 * ((C1043 - ((C965 * C1011) * cnst5)) - (C1037 * cnst5));
    const double cnst399 =
        ((C1285 * C996) * cnst2) + ((C1286 * C2666) * cnst45);
    const double cnst400 = (-cnst399) * be;
    const double C2485 = (C1472 * C2416) * cnst40;
    const double C2484 = C2440 * C1361;
    const double C1381 = ((C2484 - ((C1365 * C996) * cnst2)) - C2485) -
                         ((C1476 * C2443) * cnst20);
    const double C2481 = C2414 * C2671;
    const double C2480 = C2440 * C1058;
    const double C1083 =
        ((C2480 - ((C1065 * C996) * cnst2)) - C2481) - (C2418 * C2457);
    const double cnst423 =
        (((C2440 * C1078) - ((C1083 * C996) * cnst2)) - cnst81) -
        ((C1381 * C2443) * cnst20);
    const double C1099 = cnst423 + C2498;
    const double cnst427 = (C1083 * C1060) * cnst20;
    const double cnst434 =
        (((C2440 * C1077) - ((C188 * C996) * cnst2)) - cnst50) -
        (C2418 * cnst427);
    const double C189 = cnst434 + C2493;
    const double C1000 =
        (-(((C189 * C998) * cnst2) + ((C1099 * C2446) * cnst20))) * p;
    gx[0] += cnst0 *
             ((C1027 - ((cnst400 + (C332 * C1010)) * cnst5)) - (C1000 * cnst5));
    const double cnst443 =
        ((C1317 * C996) * cnst2) + ((C1318 * C2666) * cnst45);
    const double cnst444 = (-cnst443) * be;
    const double C1003 =
        (-(((C189 * C1001) * cnst2) + ((C1099 * C2447) * cnst20))) * p;
    gx[9] += cnst0 *
             ((C1041 - ((cnst444 + (C377 * C1010)) * cnst5)) - (C1003 * cnst5));
    const double C1861 = ((C2484 - ((C1816 * C998) * cnst2)) - C2485) -
                         ((C1927 * C2446) * cnst20);
    const double C1601 =
        ((C2480 - ((C1528 * C998) * cnst2)) - C2481) - (C2422 * C2460);
    const double cnst477 =
        (((C2440 * C1286) - ((C1601 * C998) * cnst2)) - cnst186) -
        ((C1861 * C2446) * cnst20);
    const double C1616 = cnst477 + C2504;
    const double cnst481 = (C1601 * C1060) * cnst20;
    const double cnst487 =
        (((C2440 * C1285) - ((C528 * C998) * cnst2)) - C2474) -
        (C2422 * cnst481);
    const double C512 = cnst487 + C2503;
    const double C1022 =
        (-(((C512 * C996) * cnst2) + ((C1616 * C2443) * cnst20))) * p;
    gy[1] += cnst0 *
             ((C1027 - ((cnst400 + (C606 * C1011)) * cnst5)) - (C1022 * cnst5));
    const double cnst496 =
        ((C1317 * C998) * cnst2) + ((C1318 * C2667) * cnst45);
    const double cnst497 = (-cnst496) * be;
    const double C1023 =
        (-(((C512 * C1001) * cnst2) + ((C1616 * C2447) * cnst20))) * p;
    gy[4] += cnst0 *
             ((C1040 - ((cnst497 + (C693 * C1011)) * cnst5)) - (C1023 * cnst5));
    const double cnst518 =
        ((((zAB * C2501) * cnst2) + ((C2424 * C2502) * cnst20)) * C2454) *
        cnst3;
    const double cnst527 =
        ((((zAB * C2499) * cnst2) + ((C2424 * C2500) * cnst20)) * C2454) *
        cnst3;
    const double C2340 = ((C2484 - (((-cnst527) * C1001) * cnst2)) - C2485) -
                         (((-cnst518) * C2447) * cnst20);
    const double C2124 =
        ((C2480 - ((C1979 * C1001) * cnst2)) - C2481) - (C2424 * C2463);
    const double cnst543 =
        (((C2440 * C1318) - ((C2124 * C1001) * cnst2)) - C2490) -
        ((C2340 * C2447) * cnst20);
    const double C2139 = cnst543 + C2506;
    const double cnst547 = (C2124 * C1060) * cnst20;
    const double cnst553 =
        (((C2440 * C1317) - ((C862 * C1001) * cnst2)) - C2476) -
        (C2424 * cnst547);
    const double C831 = cnst553 + C2505;
    const double C1038 =
        (-(((C831 * C996) * cnst2) + ((C2139 * C2443) * cnst20))) * p;
    gz[11] += cnst0 * ((C1041 - ((cnst444 + (C922 * C1012)) * cnst5)) -
                       (C1038 * cnst5));
    const double C1039 =
        (-(((C831 * C998) * cnst2) + ((C2139 * C2446) * cnst20))) * p;
    gz[5] += cnst0 *
             ((C1040 - ((cnst497 + (C965 * C1012)) * cnst5)) - (C1039 * cnst5));
    const double C1042 = (cnst399 + C560) * p;
    gz[10] += cnst0 * (-(((C922 * C1011) + C1042) * cnst5));
    gz[3] += cnst0 * (-(((C965 * C1010) + C1042) * cnst5));
    const double cnst574 = 0.5 * cnst0;
    const double cnst575 = C737 * cnst5;
    const double cnst580 = (C737 - cnst85) * cnst2;
    const double cnst587 =
        ((cnst580 - (((C738 * C996) * cnst2) + ((C2009 * C2443) * cnst20))) *
         p) *
        cnst5;
    const double C46 = (cnst575 - ((C738 * C1010) * cnst5)) - cnst587;
    const double C67 = -(((C784 * C1010) + C1036) * cnst5);
    gz[12] += (cnst574 * C46) - (cnst574 * C67);
    const double C1028 = (cnst443 + C785) * p;
    gy[2] += cnst0 * (-(((C606 * C1012) + C1028) * cnst5));
    gy[3] += cnst0 * (-(((C693 * C1010) + C1028) * cnst5));
    const double cnst599 = C800 * cnst5;
    const double cnst604 = (C800 - cnst339) * cnst2;
    const double cnst611 =
        ((cnst604 - (((C784 * C998) * cnst2) + ((C2067 * C2446) * cnst20))) *
         p) *
        cnst5;
    const double C74 = (cnst599 - ((C784 * C1011) * cnst5)) - cnst611;
    const double cnst615 = ((C738 * C1011) + C1034) * cnst5;
    gz[13] += (cnst574 * (-cnst615)) - (cnst574 * C74);
    const double C1009 = (cnst496 + C754) * p;
    gx[2] += cnst0 * (-(((C332 * C1012) + C1009) * cnst5));
    gx[10] += cnst0 * (-(((C377 * C1011) + C1009) * cnst5));
    gz[7] +=
        ((0.5 * cnst615) - (0.5 * C74)) - (((C831 * C1011) + C1039) * cnst5);
    gz[6] +=
        ((-(0.5 * C46)) - (0.5 * C67)) - (((C831 * C1010) + C1038) * cnst5);
    const double cnst636 = C184 * be;
    const double cnst640 = ((cnst636 + (C738 * C1012)) + C1035) * cnst5;
    const double cnst642 = C232 * be;
    const double C81 = -(((cnst642 + (C784 * C1012)) + C1037) * cnst5);
    gz[14] += (cnst574 * (-cnst640)) - (cnst574 * C81);
    const double cnst648 = C465 * cnst5;
    const double cnst653 = (C465 - cnst148) * cnst2;
    const double cnst660 =
        ((cnst653 - (((C236 * C998) * cnst2) + ((C1158 * C2446) * cnst20))) *
         p) *
        cnst5;
    const double C70 = (cnst648 - ((C236 * C1011) * cnst5)) - cnst660;
    const double cnst664 = ((C189 * C1011) + C1000) * cnst5;
    gx[13] += (cnst574 * (-cnst664)) - (cnst574 * C70);
    gx[7] +=
        ((0.5 * cnst664) - (0.5 * C70)) - (((C284 * C1011) + C1024) * cnst5);
    const double C77 = -(((C236 * C1012) + C1036) * cnst5);
    const double cnst678 = ((C189 * C1012) + C1003) * cnst5;
    gx[14] += (cnst574 * (-cnst678)) - (cnst574 * C77);
    const double cnst688 =
        (cnst580 - (((C284 * C1001) * cnst2) + ((C1231 * C2447) * cnst20))) * p;
    gx[8] += ((0.5 * cnst678) - (0.5 * C77)) +
             ((cnst575 - ((C284 * C1012) * cnst5)) - (cnst688 * cnst5));
    const double cnst702 =
        ((cnst653 - (((C466 * C996) * cnst2) + ((C1558 * C2443) * cnst20))) *
         p) *
        cnst5;
    const double C44 = (cnst648 - ((C466 * C1010) * cnst5)) - cnst702;
    const double C65 = -(((C512 * C1010) + C1022) * cnst5);
    gy[12] += (cnst574 * C44) - (cnst574 * C65);
    const double cnst710 = ((C466 * C1012) + C1034) * cnst5;
    const double C79 = -(((C512 * C1012) + C1023) * cnst5);
    gy[14] += (cnst574 * (-cnst710)) - (cnst574 * C79);
    const double cnst717 = C280 * be;
    const double cnst730 = ((C2471 - ((C831 * C1001) * cnst2)) - C2472) -
                           ((C2139 * C2447) * cnst20);
    const double C102 =
        ((C862 * cnst5) - ((cnst717 + (C831 * C1012)) * cnst5)) -
        (((cnst730 + ((C862 - cnst547) * cnst2)) * p) * cnst5);
    gz[8] += ((0.5 * cnst640) - (0.5 * C81)) + C102;
    const double C63 = -(((cnst642 + (C236 * C1010)) + C1004) * cnst5);
    const double cnst754 = ((C2467 - ((C189 * C996) * cnst2)) - C2468) -
                           ((C1099 * C2443) * cnst20);
    const double C40 = ((C188 * cnst5) - ((cnst636 + (C189 * C1010)) * cnst5)) -
                       (((cnst754 + ((C188 - cnst427) * cnst2)) * p) * cnst5);
    gx[12] += (cnst574 * C40) - (cnst574 * C63);
    gy[6] +=
        ((-(0.5 * C44)) - (0.5 * C65)) - (((C559 * C1010) + C1024) * cnst5);
    const double cnst768 = ((cnst636 + (C466 * C1011)) + C1020) * cnst5;
    const double cnst783 = ((C2469 - ((C512 * C998) * cnst2)) - C2470) -
                           ((C1616 * C2446) * cnst20);
    const double C72 = ((C528 * cnst5) - ((cnst642 + (C512 * C1011)) * cnst5)) -
                       (((cnst783 + ((C528 - cnst481) * cnst2)) * p) * cnst5);
    gy[13] += (cnst574 * (-cnst768)) - (cnst574 * C72);
    const double cnst795 =
        (cnst604 - (((C559 * C1001) * cnst2) + ((C1688 * C2447) * cnst20))) * p;
    gy[8] += ((0.5 * cnst710) - (0.5 * C79)) +
             ((cnst599 - ((C559 * C1012) * cnst5)) - (cnst795 * cnst5));
    gy[7] += ((0.5 * cnst768) - (0.5 * C72)) -
             (((cnst717 + (C559 * C1011)) + C1025) * cnst5);
    gx[6] += ((-(0.5 * C40)) - (0.5 * C63)) -
             (((cnst717 + (C284 * C1010)) + C1006) * cnst5);
}
