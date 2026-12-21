/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2010_3(const double ae,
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
    const double C1058 = p * q;
    const double C1059 = p + q;
    const double cnst3 = 1 / (C1058 * (std::sqrt(C1059)));
    const double C2338 = std::pow(Pi, 2.5);
    const double C2360 = 4 * C2338;
    const double cnst4 = 1 / q;
    const double xCD = xC - xD;
    const double C2336 = bs[0];
    const double C2337 = ce * de;
    const double zCD = zC - zD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C2337 * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double zAB = zA - zB;
    const double xAB = xA - xB;
    const double cnst17 =
        -(((ae * be) * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst17);
    const double C2378 = kcd * (kab * C2337);
    const double C2389 = C2336 * C2378;
    const double cnst20 = 1 / (q * C1059);
    const double C2326 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double C2333 = bs[1];
    const double C2323 = C1058 * ce;
    const double C2377 = kcd * (kab * C2323);
    const double C2388 = C2333 * C2377;
    const double C1062 =
        ((((C2326 * C2388) * cnst20) - ((xCD * C2389) * cnst4)) * C2360) *
        cnst3;
    const double C2330 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double cnst39 = 1 / (C1059 * p);
    const double C2391 = C2333 * C2378;
    const double C2340 = bs[2];
    const double C2390 = C2340 * C2377;
    const double C1063 =
        ((((C2326 * C2390) * cnst20) - ((xCD * C2391) * cnst4)) * C2360) *
        cnst3;
    const double C2350 = (C1063 * C1058) * cnst39;
    const double C252 = -(((C1062 * C998) * cnst2) + (C2330 * C2350));
    const double C1013 = C252 * cnst1;
    const double C996 = be * xAB;
    const double cnst48 = 2 * ((C2338 * kab) * kcd);
    const double C2428 = (cnst48 * C2336) * cnst3;
    const double cnst52 = 1 / C1059;
    const double C1056 = (cnst48 * C2333) * cnst3;
    const double C2563 = (C1056 * q) * cnst52;
    const double C2437 = -(((C2428 * C998) * cnst2) + (C2330 * C2563));
    const double C2564 = C2326 * q;
    const double C1337 = (cnst48 * C2340) * cnst3;
    const double C2569 = (C1337 * q) * cnst52;
    const double C1267 = -(((C1056 * C998) * cnst2) + (C2330 * C2569));
    const double cnst66 =
        (-(((C2437 * C996) * cnst2) + ((C1267 * C2564) * cnst52))) * de;
    const double C1010 = C996 + (de * xCD);
    const double C2394 = C2340 * C2378;
    const double C2342 = bs[3];
    const double C2393 = C2342 * C2377;
    const double C1341 =
        ((((C2326 * C2393) * cnst20) - ((xCD * C2394) * cnst4)) * C2360) *
        cnst3;
    const double C2363 = (C1341 * C1058) * cnst39;
    const double C1134 = -(((C1063 * C998) * cnst2) + (C2330 * C2363));
    const double cnst78 = (C1134 * C1058) * cnst39;
    const double cnst80 = 1 / (C1059 * C1058);
    const double C2375 = (C1267 * C2323) * cnst80;
    const double C332 = (C2375 - ((C252 * C996) * cnst2)) - (C2326 * cnst78);
    const double C2352 = C2330 * C1058;
    const double cnst88 = 1 / (2 * p);
    const double C2392 = (C1063 - C2363) * cnst88;
    const double C2349 = C2326 * C1058;
    const double C2396 = C2342 * C2378;
    const double C2395 = (bs[4]) * C2377;
    const double C1445 =
        ((((C2326 * C2395) * cnst20) - ((xCD * C2396) * cnst4)) * C2360) *
        cnst3;
    const double C1441 = (cnst48 * C2342) * cnst3;
    const double C2381 = (C1441 * C2323) * cnst80;
    const double cnst101 =
        ((C2381 - ((C1341 * C996) * cnst2)) - ((C1445 * C2349) * cnst39)) *
        C2349;
    const double C1352 =
        -(((C1337 * C996) * cnst2) + ((C1441 * C2564) * cnst52));
    const double C2379 = (C1337 * C2323) * cnst80;
    const double C1079 = (C2379 - ((C1063 * C996) * cnst2)) - (C2326 * C2363);
    const double cnst117 =
        (((C1352 * C2323) * cnst80) - ((C1079 * C996) * cnst2)) -
        (cnst101 * cnst39);
    const double C1094 = cnst117 + C2392;
    const double C2387 = (C1062 - C2350) * cnst88;
    const double cnst121 = (C1079 * C1058) * cnst39;
    const double C1074 = -(((C1056 * C996) * cnst2) + (C2326 * C2569));
    const double C2370 = (C1056 * C2323) * cnst80;
    const double C188 = (C2370 - ((C1062 * C996) * cnst2)) - (C2326 * C2350);
    const double cnst136 =
        (((C1074 * C2323) * cnst80) - ((C188 * C996) * cnst2)) -
        (C2326 * cnst121);
    const double C189 = cnst136 + C2387;
    const double cnst140 =
        ((-(((C189 * C998) * cnst2) + ((C1094 * C2352) * cnst39))) * p) * cnst4;
    gx[0] += cnst0 * ((C1013 - ((cnst66 + (C332 * C1010)) * cnst4)) - cnst140);
    const double C1001 = be * zAB;
    const double C2332 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C315 = -(((C1062 * C1001) * cnst2) + (C2332 * C2350));
    const double C1015 = C315 * cnst1;
    const double C2444 = -(((C2428 * C1001) * cnst2) + (C2332 * C2563));
    const double C1296 = -(((C1056 * C1001) * cnst2) + (C2332 * C2569));
    const double cnst164 =
        (-(((C2444 * C996) * cnst2) + ((C1296 * C2564) * cnst52))) * de;
    const double C1202 = -(((C1063 * C1001) * cnst2) + (C2332 * C2363));
    const double cnst170 = (C1202 * C1058) * cnst39;
    const double C2376 = (C1296 * C2323) * cnst80;
    const double C377 = (C2376 - ((C315 * C996) * cnst2)) - (C2326 * cnst170);
    const double C2353 = C2332 * C1058;
    const double cnst184 =
        ((-(((C189 * C1001) * cnst2) + ((C1094 * C2353) * cnst39))) * p) *
        cnst4;
    gx[9] += cnst0 * ((C1015 - ((cnst164 + (C377 * C1010)) * cnst4)) - cnst184);
    const double C1493 =
        ((((C2330 * C2388) * cnst20) - ((yCD * C2389) * cnst4)) * C2360) *
        cnst3;
    const double C1494 =
        ((((C2330 * C2390) * cnst20) - ((yCD * C2391) * cnst4)) * C2360) *
        cnst3;
    const double C2365 = (C1494 * C1058) * cnst39;
    const double C465 = -(((C1493 * C996) * cnst2) + (C2326 * C2365));
    const double C1027 = C465 * cnst1;
    const double C1011 = C998 + (de * yCD);
    const double C528 = (C2370 - ((C1493 * C998) * cnst2)) - (C2330 * C2365);
    const double C1763 =
        ((((C2330 * C2393) * cnst20) - ((yCD * C2394) * cnst4)) * C2360) *
        cnst3;
    const double C2366 = (C1763 * C1058) * cnst39;
    const double C1562 = (C2379 - ((C1494 * C998) * cnst2)) - (C2330 * C2366);
    const double cnst218 = (C1562 * C1058) * cnst39;
    const double cnst223 =
        (cnst66 + ((-(((C528 * C996) * cnst2) + (C2326 * cnst218))) * C1011)) *
        cnst4;
    const double C2398 = (C1494 - C2366) * cnst88;
    const double C1867 =
        ((((C2330 * C2395) * cnst20) - ((yCD * C2396) * cnst4)) * C2360) *
        cnst3;
    const double cnst236 =
        ((C2381 - ((C1763 * C998) * cnst2)) - ((C1867 * C2352) * cnst39)) *
        C2352;
    const double C2565 = C2330 * q;
    const double C1800 =
        -(((C1337 * C998) * cnst2) + ((C1441 * C2565) * cnst52));
    const double cnst248 =
        (((C1800 * C2323) * cnst80) - ((C1562 * C998) * cnst2)) -
        (cnst236 * cnst39);
    const double C1576 = cnst248 + C2398;
    const double C2397 = (C1493 - C2365) * cnst88;
    const double C512 =
        ((C2375 - ((C528 * C998) * cnst2)) - (C2330 * cnst218)) + C2397;
    const double cnst259 =
        ((-(((C512 * C996) * cnst2) + ((C1576 * C2349) * cnst39))) * p) * cnst4;
    gy[1] += cnst0 * ((C1027 - cnst223) - cnst259);
    const double C590 = -(((C1493 * C1001) * cnst2) + (C2332 * C2365));
    const double C1029 = C590 * cnst1;
    const double cnst269 =
        (-(((C2444 * C998) * cnst2) + ((C1296 * C2565) * cnst52))) * de;
    const double C1629 = -(((C1494 * C1001) * cnst2) + (C2332 * C2366));
    const double cnst275 = (C1629 * C1058) * cnst39;
    const double C693 = (C2376 - ((C590 * C998) * cnst2)) - (C2330 * cnst275);
    const double cnst289 =
        ((-(((C512 * C1001) * cnst2) + ((C1576 * C2353) * cnst39))) * p) *
        cnst4;
    gy[4] += cnst0 * ((C1029 - ((cnst269 + (C693 * C1011)) * cnst4)) - cnst289);
    const double C1915 =
        ((((C2332 * C2388) * cnst20) - ((zCD * C2389) * cnst4)) * C2360) *
        cnst3;
    const double C1916 =
        ((((C2332 * C2390) * cnst20) - ((zCD * C2391) * cnst4)) * C2360) *
        cnst3;
    const double C2368 = (C1916 * C1058) * cnst39;
    const double C737 = -(((C1915 * C996) * cnst2) + (C2326 * C2368));
    const double C1041 = C737 * cnst1;
    const double C1012 = C1001 + (de * zCD);
    const double C862 = (C2370 - ((C1915 * C1001) * cnst2)) - (C2332 * C2368);
    const double C2185 =
        ((((C2332 * C2393) * cnst20) - ((zCD * C2394) * cnst4)) * C2360) *
        cnst3;
    const double C2369 = (C2185 * C1058) * cnst39;
    const double C2051 = (C2379 - ((C1916 * C1001) * cnst2)) - (C2332 * C2369);
    const double cnst323 = (C2051 * C1058) * cnst39;
    const double cnst328 =
        (cnst164 + ((-(((C862 * C996) * cnst2) + (C2326 * cnst323))) * C1012)) *
        cnst4;
    const double C2400 = (C1916 - C2369) * cnst88;
    const double C2287 =
        ((((C2332 * C2395) * cnst20) - ((zCD * C2396) * cnst4)) * C2360) *
        cnst3;
    const double C2253 =
        (C2381 - ((C2185 * C1001) * cnst2)) - ((C2287 * C2353) * cnst39);
    const double C2566 = C2332 * q;
    const double C1842 =
        -(((C1337 * C1001) * cnst2) + ((C1441 * C2566) * cnst52));
    const double C2384 = (C1842 * C2323) * cnst80;
    const double C2065 =
        ((C2384 - ((C2051 * C1001) * cnst2)) - ((C2253 * C2353) * cnst39)) +
        C2400;
    const double C2399 = (C1915 - C2368) * cnst88;
    const double C831 =
        ((C2376 - ((C862 * C1001) * cnst2)) - (C2332 * cnst323)) + C2399;
    const double cnst362 =
        ((-(((C831 * C996) * cnst2) + ((C2065 * C2349) * cnst39))) * p) * cnst4;
    gz[11] += cnst0 * ((C1041 - cnst328) - cnst362);
    const double C800 = -(((C1915 * C998) * cnst2) + (C2330 * C2368));
    const double C1040 = C800 * cnst1;
    const double C965 = -(((C862 * C998) * cnst2) + (C2330 * cnst323));
    const double cnst380 =
        ((-(((C831 * C998) * cnst2) + ((C2065 * C2352) * cnst39))) * p) * cnst4;
    gz[5] += cnst0 * ((C1040 - ((cnst269 + (C965 * C1012)) * cnst4)) - cnst380);
    const double C1014 = C188 * cnst1;
    const double C1410 =
        -(((C1341 * C1001) * cnst2) + ((C1445 * C2353) * cnst39));
    const double C1217 =
        C2392 - (((C1202 * C1001) * cnst2) + ((C1410 * C2353) * cnst39));
    const double C2574 = (C1056 - C2569) * cnst88;
    const double C2355 =
        (C2574 - (((C1296 * C1001) * cnst2) + ((C1842 * C2566) * cnst52))) *
        C2323;
    const double C2374 = C2355 * cnst80;
    const double C284 = C2387 - (((C315 * C1001) * cnst2) + (C2332 * cnst170));
    const double C1006 =
        ((C2374 - ((C284 * C996) * cnst2)) - ((C1217 * C2349) * cnst39)) * p;
    const double res0 =
        cnst0 * ((C1014 - ((C377 * C1012) * cnst4)) - (C1006 * cnst4));
    gx[11] += res0;
    gz[9] += res0;
    const double C421 = -(((C315 * C998) * cnst2) + (C2330 * cnst170));
    const double C1007 =
        (-(((C284 * C998) * cnst2) + ((C1217 * C2352) * cnst39))) * p;
    const double res1 =
        cnst0 * ((C1013 - ((C421 * C1012) * cnst4)) - (C1007 * cnst4));
    gx[5] += res1;
    gz[3] += res1;
    const double cnst431 =
        ((-(((C1341 * C998) * cnst2) + ((C1445 * C2352) * cnst39))) * C2352) *
        cnst39;
    const double C1149 = C2392 - (((C1134 * C998) * cnst2) + cnst431);
    const double C2354 =
        (C2574 - (((C1267 * C998) * cnst2) + ((C1800 * C2565) * cnst52))) *
        C2323;
    const double C2373 = C2354 * cnst80;
    const double C236 = C2387 - (((C252 * C998) * cnst2) + (C2330 * cnst78));
    const double C1004 =
        ((C2373 - ((C236 * C996) * cnst2)) - ((C1149 * C2349) * cnst39)) * p;
    const double res2 =
        cnst0 * ((C1014 - ((C332 * C1011) * cnst4)) - (C1004 * cnst4));
    gx[1] += res2;
    gy[0] += res2;
    const double C1005 =
        (-(((C236 * C1001) * cnst2) + ((C1149 * C2353) * cnst39))) * p;
    const double res3 =
        cnst0 * ((C1015 - ((C421 * C1011) * cnst4)) - (C1005 * cnst4));
    gx[4] += res3;
    gy[3] += res3;
    const double C650 = -(((C590 * C996) * cnst2) + (C2326 * cnst275));
    const double C1832 =
        -(((C1763 * C1001) * cnst2) + ((C1867 * C2353) * cnst39));
    const double C1643 =
        C2398 - (((C1629 * C1001) * cnst2) + ((C1832 * C2353) * cnst39));
    const double C559 = C2397 - (((C590 * C1001) * cnst2) + (C2332 * cnst275));
    const double cnst485 =
        ((-(((C559 * C996) * cnst2) + ((C1643 * C2349) * cnst39))) * p) * cnst4;
    const double res4 = cnst0 * ((C1027 - ((C650 * C1012) * cnst4)) - cnst485);
    gy[11] += res4;
    gz[10] += res4;
    const double C1025 =
        ((C2374 - ((C559 * C998) * cnst2)) - ((C1643 * C2352) * cnst39)) * p;
    const double res5 =
        cnst0 * (((C528 * cnst1) - ((C693 * C1012) * cnst4)) - (C1025 * cnst4));
    gy[5] += res5;
    gz[4] += res5;
    const double cnst504 =
        ((-(((C1763 * C996) * cnst2) + ((C1867 * C2349) * cnst39))) * C2349) *
        cnst39;
    const double C1508 = -(((C1494 * C996) * cnst2) + (C2326 * C2366));
    const double C1522 = C2398 - (((C1508 * C996) * cnst2) + cnst504);
    const double cnst517 = (C1508 * C1058) * cnst39;
    const double C466 = C2397 - (((C465 * C996) * cnst2) + (C2326 * cnst517));
    const double C1021 =
        (-(((C466 * C1001) * cnst2) + ((C1522 * C2353) * cnst39))) * p;
    const double res6 =
        cnst0 * ((C1029 - ((C650 * C1010) * cnst4)) - (C1021 * cnst4));
    gy[9] += res6;
    gx[10] += res6;
    const double C1984 = -(((C1916 * C998) * cnst2) + (C2330 * C2369));
    const double cnst531 = (C1984 * C1058) * cnst39;
    const double C878 = -(((C800 * C996) * cnst2) + (C2326 * cnst531));
    const double cnst543 =
        ((-(((C2185 * C998) * cnst2) + ((C2287 * C2352) * cnst39))) * C2352) *
        cnst39;
    const double C1998 = C2400 - (((C1984 * C998) * cnst2) + cnst543);
    const double C784 = C2399 - (((C800 * C998) * cnst2) + (C2330 * cnst531));
    const double cnst556 =
        ((-(((C784 * C996) * cnst2) + ((C1998 * C2349) * cnst39))) * p) * cnst4;
    const double res7 = cnst0 * ((C1041 - ((C878 * C1011) * cnst4)) - cnst556);
    gz[1] += res7;
    gy[2] += res7;
    const double cnst566 =
        ((-(((C2185 * C996) * cnst2) + ((C2287 * C2349) * cnst39))) * C2349) *
        cnst39;
    const double C1930 = -(((C1916 * C996) * cnst2) + (C2326 * C2369));
    const double C1944 = C2400 - (((C1930 * C996) * cnst2) + cnst566);
    const double cnst579 = (C1930 * C1058) * cnst39;
    const double C738 = C2399 - (((C737 * C996) * cnst2) + (C2326 * cnst579));
    const double cnst585 =
        ((-(((C738 * C998) * cnst2) + ((C1944 * C2352) * cnst39))) * p) * cnst4;
    const double res8 = cnst0 * ((C1040 - ((C878 * C1010) * cnst4)) - cnst585);
    gz[0] += res8;
    gx[2] += res8;
    const double cnst593 =
        ((C2384 - ((C1629 * C998) * cnst2)) - ((C1832 * C2352) * cnst39)) *
        C2349;
    const double cnst598 =
        (cnst164 + (C650 * C1011)) +
        ((-(((C693 * C996) * cnst2) + (cnst593 * cnst39))) * p);
    gy[10] += cnst0 * (-(cnst598 * cnst4));
    const double cnst608 =
        ((-(((C2051 * C998) * cnst2) + ((C2253 * C2352) * cnst39))) * C2349) *
        cnst39;
    const double cnst612 = (cnst66 + (C878 * C1012)) +
                           ((-(((C965 * C996) * cnst2) + cnst608)) * p);
    gz[2] += cnst0 * (-(cnst612 * cnst4));
    const double cnst622 =
        ((-(((C1202 * C998) * cnst2) + ((C1410 * C2352) * cnst39))) * C2349) *
        cnst39;
    const double cnst629 =
        ((-(((C1296 * C998) * cnst2) + ((C1842 * C2565) * cnst52))) * C2323) *
        cnst80;
    const double cnst633 =
        (cnst269 + (C421 * C1010)) +
        (((cnst629 - ((C421 * C996) * cnst2)) - cnst622) * p);
    gx[3] += cnst0 * (-(cnst633 * cnst4));
    const double cnst635 = 0.5 * cnst0;
    const double C253 = ((C252 - cnst78) * cnst2) -
                        (((C236 * C998) * cnst2) + ((C1149 * C2352) * cnst39));
    const double C65 =
        ((C252 * cnst4) - ((C236 * C1011) * cnst4)) - ((C253 * p) * cnst4);
    const double C467 = ((C465 - cnst517) * cnst2) -
                        (((C466 * C996) * cnst2) + ((C1522 * C2349) * cnst39));
    const double C49 =
        ((C465 * cnst4) - ((C466 * C1010) * cnst4)) - ((C467 * p) * cnst4);
    const double res9 = (cnst635 * C49) - (cnst635 * C65);
    gx[13] += res9;
    gy[12] += res9;
    const double C2573 = (C2428 - C2563) * cnst88;
    const double cnst673 =
        (((-(((C2428 * C996) * cnst2) + (C2326 * C2563))) * C996) * cnst2) +
        ((C1074 * C2564) * cnst52);
    const double cnst674 = (C2573 - cnst673) * de;
    const double C2351 =
        (C2574 - (((C1074 * C996) * cnst2) + ((C1352 * C2564) * cnst52))) *
        C2323;
    const double C2372 = C2351 * cnst80;
    const double C190 =
        ((C2372 - ((C189 * C996) * cnst2)) - ((C1094 * C2349) * cnst39)) +
        ((C188 - cnst121) * cnst2);
    const double C40 = ((C188 * cnst4) - ((cnst674 + (C189 * C1010)) * cnst4)) -
                       ((C190 * p) * cnst4);
    const double cnst700 =
        (C2573 - (((C2437 * C998) * cnst2) + ((C1267 * C2565) * cnst52))) * de;
    const double C63 = -(((cnst700 + (C236 * C1010)) + C1004) * cnst4);
    gx[12] += (cnst635 * C40) - (cnst635 * C63);
    const double C739 = ((C737 - cnst579) * cnst2) -
                        (((C738 * C996) * cnst2) + ((C1944 * C2349) * cnst39));
    const double C56 =
        ((C737 * cnst4) - ((C738 * C1010) * cnst4)) - ((C739 * p) * cnst4);
    const double C67 = -(((C236 * C1012) + C1005) * cnst4);
    const double res10 = (cnst635 * C56) - (cnst635 * C67);
    gz[12] += res10;
    gx[14] += res10;
    const double C529 =
        ((C2373 - ((C512 * C998) * cnst2)) - ((C1576 * C2352) * cnst39)) +
        ((C528 - cnst218) * cnst2);
    const double C72 = ((C528 * cnst4) - ((cnst700 + (C512 * C1011)) * cnst4)) -
                       ((C529 * p) * cnst4);
    const double cnst747 =
        (cnst674 + (C466 * C1011)) +
        (((C2372 - ((C466 * C998) * cnst2)) - ((C1522 * C2352) * cnst39)) * p);
    const double cnst748 = cnst747 * cnst4;
    gy[13] += (cnst635 * (-cnst748)) - (cnst635 * C72);
    const double C801 = ((C800 - cnst531) * cnst2) -
                        (((C784 * C998) * cnst2) + ((C1998 * C2352) * cnst39));
    const double C79 =
        ((C800 * cnst4) - ((C784 * C1011) * cnst4)) - ((C801 * p) * cnst4);
    const double cnst766 = ((C466 * C1012) + C1021) * cnst4;
    const double res11 = (cnst635 * (-cnst766)) - (cnst635 * C79);
    gz[13] += res11;
    gy[14] += res11;
    const double C591 = ((C590 - cnst275) * cnst2) -
                        (((C559 * C1001) * cnst2) + ((C1643 * C2353) * cnst39));
    const double res12 =
        ((0.5 * cnst766) - (0.5 * C79)) +
        (((C590 * cnst4) - ((C559 * C1012) * cnst4)) - ((C591 * p) * cnst4));
    gy[8] += res12;
    gz[7] += res12;
    const double cnst791 =
        (cnst700 + (C784 * C1012)) +
        (((C2373 - ((C784 * C1001) * cnst2)) - ((C1998 * C2353) * cnst39)) * p);
    const double C81 = -(cnst791 * cnst4);
    const double cnst801 =
        (cnst674 + (C738 * C1012)) +
        (((C2372 - ((C738 * C1001) * cnst2)) - ((C1944 * C2353) * cnst39)) * p);
    const double cnst802 = cnst801 * cnst4;
    gz[14] += (cnst635 * (-cnst802)) - (cnst635 * C81);
    const double cnst809 =
        (C2573 - (((C2444 * C1001) * cnst2) + ((C1296 * C2566) * cnst52))) * de;
    gy[7] += ((0.5 * cnst748) - (0.5 * C72)) -
             (((cnst809 + (C559 * C1011)) + C1025) * cnst4);
    const double res13 =
        ((-(0.5 * C49)) - (0.5 * C65)) - (((C284 * C1011) + C1007) * cnst4);
    gy[6] += res13;
    gx[7] += res13;
    const double C863 =
        ((C2374 - ((C831 * C1001) * cnst2)) - ((C2065 * C2353) * cnst39)) +
        ((C862 - cnst323) * cnst2);
    const double C102 =
        ((C862 * cnst4) - ((cnst809 + (C831 * C1012)) * cnst4)) -
        ((C863 * p) * cnst4);
    gz[8] += ((0.5 * cnst802) - (0.5 * C81)) + C102;
    const double C316 = ((C315 - cnst170) * cnst2) -
                        (((C284 * C1001) * cnst2) + ((C1217 * C2353) * cnst39));
    const double res14 =
        ((-(0.5 * C56)) - (0.5 * C67)) +
        (((C315 * cnst4) - ((C284 * C1012) * cnst4)) - ((C316 * p) * cnst4));
    gz[6] += res14;
    gx[8] += res14;
    gx[6] += ((-(0.5 * C40)) - (0.5 * C63)) -
             (((cnst809 + (C284 * C1010)) + C1006) * cnst4);
}
