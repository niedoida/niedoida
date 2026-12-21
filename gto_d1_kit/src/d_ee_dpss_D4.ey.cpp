/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2010_4(const double ae,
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
    const double cnst1 = 1 / q;
    const double p = ae + be;
    const double cnst2 = 1 / p;
    const double xAB = xA - xB;
    const double C996 = be * xAB;
    const double zAB = zA - zB;
    const double C1001 = be * zAB;
    const double C1064 = p * q;
    const double C1065 = p + q;
    const double cnst3 = 1 / (C1064 * (std::sqrt(C1065)));
    const double C2339 = bs[0];
    const double C2340 = ce * de;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C2340 * cnst1) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double C2344 = std::pow(Pi, 2.5);
    const double yAB = yA - yB;
    const double cnst16 =
        -(((ae * be) * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst16);
    const double cnst17 = 2 * ((C2344 * kab) * kcd);
    const double C2434 = (cnst17 * C2339) * cnst3;
    const double C2338 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst1);
    const double cnst27 = 1 / C1065;
    const double C2341 = bs[1];
    const double C1082 = (cnst17 * C2341) * cnst3;
    const double C2569 = (C1082 * q) * cnst27;
    const double C2450 = -(((C2434 * C1001) * cnst2) + (C2338 * C2569));
    const double C2332 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst1);
    const double C2570 = C2332 * q;
    const double C2346 = bs[2];
    const double C1329 = (cnst17 * C2346) * cnst3;
    const double C2575 = (C1329 * q) * cnst27;
    const double C1302 = -(((C1082 * C1001) * cnst2) + (C2338 * C2575));
    const double cnst48 =
        ((-(((C2450 * C996) * cnst2) + ((C1302 * C2570) * cnst27))) * de) *
        cnst1;
    const double C998 = be * yAB;
    const double C1011 = C998 + (de * yCD);
    const double C2367 = 4 * C2344;
    const double C2384 = kcd * (kab * C2340);
    const double C2394 = C2339 * C2384;
    const double cnst51 = 1 / (q * C1065);
    const double C2336 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst1);
    const double C2329 = C1064 * de;
    const double C2385 = kcd * (kab * C2329);
    const double C2395 = C2341 * C2385;
    const double C1499 =
        ((((yCD * C2394) * cnst1) + ((C2336 * C2395) * cnst51)) * C2367) *
        cnst3;
    const double cnst64 = 1 / (C1065 * p);
    const double C2396 = C2341 * C2384;
    const double C2397 = C2346 * C2385;
    const double C1500 =
        ((((yCD * C2396) * cnst1) + ((C2336 * C2397) * cnst51)) * C2367) *
        cnst3;
    const double C2371 = (C1500 * C1064) * cnst64;
    const double C590 = -(((C1499 * C1001) * cnst2) + (C2338 * C2371));
    const double C2399 = C2346 * C2384;
    const double C2348 = bs[3];
    const double C2400 = C2348 * C2385;
    const double C1769 =
        ((((yCD * C2399) * cnst1) + ((C2336 * C2400) * cnst51)) * C2367) *
        cnst3;
    const double C2372 = (C1769 * C1064) * cnst64;
    const double C1635 = -(((C1500 * C1001) * cnst2) + (C2338 * C2372));
    const double cnst86 = (C1635 * C1064) * cnst64;
    const double C650 = -(((C590 * C996) * cnst2) + (C2332 * cnst86));
    const double C2354 = C2332 * C1064;
    const double C2358 = C2336 * C1064;
    const double C2359 = C2338 * C1064;
    const double C2401 = C2348 * C2384;
    const double C2402 = (bs[4]) * C2385;
    const double C1873 =
        ((((yCD * C2401) * cnst1) + ((C2336 * C2402) * cnst51)) * C2367) *
        cnst3;
    const double C1838 =
        -(((C1769 * C1001) * cnst2) + ((C1873 * C2359) * cnst64));
    const double cnst105 = 1 / (C1065 * C1064);
    const double C2572 = C2338 * q;
    const double C1447 = (cnst17 * C2348) * cnst3;
    const double C1848 =
        -(((C1329 * C1001) * cnst2) + ((C1447 * C2572) * cnst27));
    const double C2390 = (C1848 * C2329) * cnst105;
    const double cnst115 =
        ((C2390 - ((C1635 * C998) * cnst2)) - ((C1838 * C2358) * cnst64)) *
        C2354;
    const double C2382 = (C1302 * C2329) * cnst105;
    const double C693 = (C2382 - ((C590 * C998) * cnst2)) - (C2336 * cnst86);
    const double C1030 = (-(((C693 * C996) * cnst2) + (cnst115 * cnst64))) * p;
    gy[10] += cnst0 * ((cnst48 - ((C650 * C1011) * cnst1)) - (C1030 * cnst1));
    const double C2443 = -(((C2434 * C998) * cnst2) + (C2336 * C2569));
    const double C1273 = -(((C1082 * C998) * cnst2) + (C2336 * C2575));
    const double cnst139 =
        ((-(((C2443 * C996) * cnst2) + ((C1273 * C2570) * cnst27))) * de) *
        cnst1;
    const double C1012 = C1001 + (de * zCD);
    const double C1921 =
        ((((zCD * C2394) * cnst1) + ((C2338 * C2395) * cnst51)) * C2367) *
        cnst3;
    const double C1922 =
        ((((zCD * C2396) * cnst1) + ((C2338 * C2397) * cnst51)) * C2367) *
        cnst3;
    const double C2374 = (C1922 * C1064) * cnst64;
    const double C800 = -(((C1921 * C998) * cnst2) + (C2336 * C2374));
    const double C2191 =
        ((((zCD * C2399) * cnst1) + ((C2338 * C2400) * cnst51)) * C2367) *
        cnst3;
    const double C2375 = (C2191 * C1064) * cnst64;
    const double C1990 = -(((C1922 * C998) * cnst2) + (C2336 * C2375));
    const double cnst169 = (C1990 * C1064) * cnst64;
    const double C878 = -(((C800 * C996) * cnst2) + (C2332 * cnst169));
    const double C2293 =
        ((((zCD * C2401) * cnst1) + ((C2338 * C2402) * cnst51)) * C2367) *
        cnst3;
    const double C2387 = (C1447 * C2329) * cnst105;
    const double C2259 =
        (C2387 - ((C2191 * C1001) * cnst2)) - ((C2293 * C2359) * cnst64);
    const double C2383 = (C1329 * C2329) * cnst105;
    const double C2057 = (C2383 - ((C1922 * C1001) * cnst2)) - (C2338 * C2375);
    const double cnst196 =
        ((-(((C2057 * C998) * cnst2) + ((C2259 * C2358) * cnst64))) * C2354) *
        cnst64;
    const double C2377 = (C1082 * C2329) * cnst105;
    const double C862 = (C2377 - ((C1921 * C1001) * cnst2)) - (C2338 * C2374);
    const double cnst204 = (C2057 * C1064) * cnst64;
    const double C965 = -(((C862 * C998) * cnst2) + (C2336 * cnst204));
    const double C1046 = (-(((C965 * C996) * cnst2) + cnst196)) * p;
    gz[2] += cnst0 * ((cnst139 - ((C878 * C1012) * cnst1)) - (C1046 * cnst1));
    const double cnst211 = 1 / (2 * q);
    const double C1070 =
        ((((xCD * C2394) * cnst1) + ((C2332 * C2395) * cnst51)) * C2367) *
        cnst3;
    const double C1071 =
        ((((xCD * C2396) * cnst1) + ((C2332 * C2397) * cnst51)) * C2367) *
        cnst3;
    const double C2355 = (C1071 * C1064) * cnst64;
    const double C252 = -(((C1070 * C998) * cnst2) + (C2336 * C2355));
    const double C1015 = C252 * cnst211;
    const double C1010 = C996 + (de * xCD);
    const double C1333 =
        ((((xCD * C2399) * cnst1) + ((C2332 * C2400) * cnst51)) * C2367) *
        cnst3;
    const double C2369 = (C1333 * C1064) * cnst64;
    const double C1140 = -(((C1071 * C998) * cnst2) + (C2336 * C2369));
    const double cnst239 = (C1140 * C1064) * cnst64;
    const double C2381 = (C1273 * C2329) * cnst105;
    const double C332 = (C2381 - ((C252 * C996) * cnst2)) - (C2332 * cnst239);
    const double cnst248 = 1 / (2 * p);
    const double C2398 = (C1071 - C2369) * cnst248;
    const double C1451 =
        ((((xCD * C2401) * cnst1) + ((C2332 * C2402) * cnst51)) * C2367) *
        cnst3;
    const double cnst260 =
        ((C2387 - ((C1333 * C996) * cnst2)) - ((C1451 * C2354) * cnst64)) *
        C2354;
    const double C1358 =
        -(((C1329 * C996) * cnst2) + ((C1447 * C2570) * cnst27));
    const double C1069 = (C2383 - ((C1071 * C996) * cnst2)) - (C2332 * C2369);
    const double cnst276 =
        (((C1358 * C2329) * cnst105) - ((C1069 * C996) * cnst2)) -
        (cnst260 * cnst64);
    const double C1100 = cnst276 + C2398;
    const double C2393 = (C1070 - C2355) * cnst248;
    const double cnst280 = (C1069 * C1064) * cnst64;
    const double C1062 = -(((C1082 * C996) * cnst2) + (C2332 * C2575));
    const double C189 = (C2377 - ((C1070 * C996) * cnst2)) - (C2332 * C2355);
    const double cnst295 =
        (((C1062 * C2329) * cnst105) - ((C189 * C996) * cnst2)) -
        (C2332 * cnst280);
    const double C188 = cnst295 + C2393;
    const double C1000 =
        (-(((C188 * C998) * cnst2) + ((C1100 * C2358) * cnst64))) * p;
    gx[0] += cnst0 *
             (((cnst139 - ((C332 * C1010) * cnst1)) + C1015) - (C1000 * cnst1));
    const double C315 = -(((C1070 * C1001) * cnst2) + (C2338 * C2355));
    const double C1017 = C315 * cnst211;
    const double C1208 = -(((C1071 * C1001) * cnst2) + (C2338 * C2369));
    const double cnst309 = (C1208 * C1064) * cnst64;
    const double C377 = (C2382 - ((C315 * C996) * cnst2)) - (C2332 * cnst309);
    const double C1003 =
        (-(((C188 * C1001) * cnst2) + ((C1100 * C2359) * cnst64))) * p;
    gx[9] += cnst0 *
             (((cnst48 - ((C377 * C1010) * cnst1)) + C1017) - (C1003 * cnst1));
    const double C465 = -(((C1499 * C996) * cnst2) + (C2332 * C2371));
    const double C1029 = C465 * cnst211;
    const double C528 = (C2377 - ((C1499 * C998) * cnst2)) - (C2336 * C2371);
    const double C1568 = (C2383 - ((C1500 * C998) * cnst2)) - (C2336 * C2372);
    const double cnst339 = (C1568 * C1064) * cnst64;
    const double C606 = -(((C528 * C996) * cnst2) + (C2332 * cnst339));
    const double C2404 = (C1500 - C2372) * cnst248;
    const double cnst351 =
        ((C2387 - ((C1769 * C998) * cnst2)) - ((C1873 * C2358) * cnst64)) *
        C2358;
    const double C2571 = C2336 * q;
    const double C1806 =
        -(((C1329 * C998) * cnst2) + ((C1447 * C2571) * cnst27));
    const double cnst363 =
        (((C1806 * C2329) * cnst105) - ((C1568 * C998) * cnst2)) -
        (cnst351 * cnst64);
    const double C1582 = cnst363 + C2404;
    const double C2403 = (C1499 - C2371) * cnst248;
    const double C512 =
        ((C2381 - ((C528 * C998) * cnst2)) - (C2336 * cnst339)) + C2403;
    const double C1024 =
        (-(((C512 * C996) * cnst2) + ((C1582 * C2354) * cnst64))) * p;
    gy[1] += cnst0 *
             (((cnst139 - ((C606 * C1011) * cnst1)) + C1029) - (C1024 * cnst1));
    const double C1031 = C590 * cnst211;
    const double cnst381 =
        ((-(((C2450 * C998) * cnst2) + ((C1302 * C2571) * cnst27))) * de) *
        cnst1;
    const double C1025 =
        (-(((C512 * C1001) * cnst2) + ((C1582 * C2359) * cnst64))) * p;
    gy[4] += cnst0 *
             (((cnst381 - ((C693 * C1011) * cnst1)) + C1031) - (C1025 * cnst1));
    const double C737 = -(((C1921 * C996) * cnst2) + (C2332 * C2374));
    const double C1045 = C737 * cnst211;
    const double C922 = -(((C862 * C996) * cnst2) + (C2332 * cnst204));
    const double C2406 = (C1922 - C2375) * cnst248;
    const double C2071 =
        ((C2390 - ((C2057 * C1001) * cnst2)) - ((C2259 * C2359) * cnst64)) +
        C2406;
    const double C2405 = (C1921 - C2374) * cnst248;
    const double C831 =
        ((C2382 - ((C862 * C1001) * cnst2)) - (C2338 * cnst204)) + C2405;
    const double C1042 =
        (-(((C831 * C996) * cnst2) + ((C2071 * C2354) * cnst64))) * p;
    gz[11] += cnst0 *
              (((cnst48 - ((C922 * C1012) * cnst1)) + C1045) - (C1042 * cnst1));
    const double C1044 = C800 * cnst211;
    const double C1043 =
        (-(((C831 * C998) * cnst2) + ((C2071 * C2358) * cnst64))) * p;
    gz[5] += cnst0 *
             (((cnst381 - ((C965 * C1012) * cnst1)) + C1044) - (C1043 * cnst1));
    const double C1016 = C189 * cnst211;
    const double C1416 =
        -(((C1333 * C1001) * cnst2) + ((C1451 * C2359) * cnst64));
    const double C1223 =
        C2398 - (((C1208 * C1001) * cnst2) + ((C1416 * C2359) * cnst64));
    const double C2580 = (C1082 - C2575) * cnst248;
    const double C2361 =
        (C2580 - (((C1302 * C1001) * cnst2) + ((C1848 * C2572) * cnst27))) *
        C2329;
    const double C2380 = C2361 * cnst105;
    const double C284 = C2393 - (((C315 * C1001) * cnst2) + (C2338 * cnst309));
    const double C1014 =
        (((C2380 - ((C284 * C996) * cnst2)) - ((C1223 * C2354) * cnst64)) * p) *
        cnst1;
    gx[11] += cnst0 * ((C1016 - ((C377 * C1012) * cnst1)) - C1014);
    const double C421 = -(((C315 * C998) * cnst2) + (C2336 * cnst309));
    const double C1007 =
        (-(((C284 * C998) * cnst2) + ((C1223 * C2358) * cnst64))) * p;
    gx[5] += cnst0 * ((C1015 - ((C421 * C1012) * cnst1)) - (C1007 * cnst1));
    const double cnst480 =
        ((-(((C1208 * C998) * cnst2) + ((C1416 * C2358) * cnst64))) * C2354) *
        cnst64;
    const double cnst487 =
        ((-(((C1302 * C998) * cnst2) + ((C1848 * C2571) * cnst27))) * C2329) *
        cnst105;
    const double C1009 = ((cnst487 - ((C421 * C996) * cnst2)) - cnst480) * p;
    gx[3] += cnst0 * ((cnst381 - ((C421 * C1010) * cnst1)) - (C1009 * cnst1));
    const double cnst501 =
        ((-(((C1333 * C998) * cnst2) + ((C1451 * C2358) * cnst64))) * C2358) *
        cnst64;
    const double C1155 = C2398 - (((C1140 * C998) * cnst2) + cnst501);
    const double C2360 =
        (C2580 - (((C1273 * C998) * cnst2) + ((C1806 * C2571) * cnst27))) *
        C2329;
    const double C2379 = C2360 * cnst105;
    const double C236 = C2393 - (((C252 * C998) * cnst2) + (C2336 * cnst239));
    const double C1013 =
        (((C2379 - ((C236 * C996) * cnst2)) - ((C1155 * C2354) * cnst64)) * p) *
        cnst1;
    gx[1] += cnst0 * ((C1016 - ((C332 * C1011) * cnst1)) - C1013);
    const double C1005 =
        (-(((C236 * C1001) * cnst2) + ((C1155 * C2359) * cnst64))) * p;
    gx[4] += cnst0 * ((C1017 - ((C421 * C1011) * cnst1)) - (C1005 * cnst1));
    const double C1649 =
        C2404 - (((C1635 * C1001) * cnst2) + ((C1838 * C2359) * cnst64));
    const double C559 = C2403 - (((C590 * C1001) * cnst2) + (C2338 * cnst86));
    const double C1026 =
        (-(((C559 * C996) * cnst2) + ((C1649 * C2354) * cnst64))) * p;
    gy[11] += cnst0 * ((C1029 - ((C650 * C1012) * cnst1)) - (C1026 * cnst1));
    const double C1028 = C528 * cnst211;
    const double C1033 =
        (((C2380 - ((C559 * C998) * cnst2)) - ((C1649 * C2358) * cnst64)) * p) *
        cnst1;
    gy[5] += cnst0 * ((C1028 - ((C693 * C1012) * cnst1)) - C1033);
    const double cnst563 =
        ((-(((C1769 * C996) * cnst2) + ((C1873 * C2354) * cnst64))) * C2354) *
        cnst64;
    const double C1514 = -(((C1500 * C996) * cnst2) + (C2332 * C2372));
    const double C1528 = C2404 - (((C1514 * C996) * cnst2) + cnst563);
    const double C2357 =
        (C2580 - (((C1062 * C996) * cnst2) + ((C1358 * C2570) * cnst27))) *
        C2329;
    const double C2378 = C2357 * cnst105;
    const double cnst581 = (C1514 * C1064) * cnst64;
    const double C466 = C2403 - (((C465 * C996) * cnst2) + (C2332 * cnst581));
    const double C1032 =
        (((C2378 - ((C466 * C998) * cnst2)) - ((C1528 * C2358) * cnst64)) * p) *
        cnst1;
    gy[0] += cnst0 * ((C1028 - ((C606 * C1010) * cnst1)) - C1032);
    const double C1023 =
        (-(((C466 * C1001) * cnst2) + ((C1528 * C2359) * cnst64))) * p;
    gy[9] += cnst0 * ((C1031 - ((C650 * C1010) * cnst1)) - (C1023 * cnst1));
    const double cnst605 =
        ((-(((C2191 * C998) * cnst2) + ((C2293 * C2358) * cnst64))) * C2358) *
        cnst64;
    const double C2004 = C2406 - (((C1990 * C998) * cnst2) + cnst605);
    const double C784 = C2405 - (((C800 * C998) * cnst2) + (C2336 * cnst169));
    const double C1040 =
        (-(((C784 * C996) * cnst2) + ((C2004 * C2354) * cnst64))) * p;
    gz[1] += cnst0 * ((C1045 - ((C878 * C1011) * cnst1)) - (C1040 * cnst1));
    const double C1047 = C862 * cnst211;
    const double C1049 =
        (((C2379 - ((C784 * C1001) * cnst2)) - ((C2004 * C2359) * cnst64)) *
         p) *
        cnst1;
    gz[4] += cnst0 * ((C1047 - ((C965 * C1011) * cnst1)) - C1049);
    const double cnst636 =
        ((-(((C2191 * C996) * cnst2) + ((C2293 * C2354) * cnst64))) * C2354) *
        cnst64;
    const double C1936 = -(((C1922 * C996) * cnst2) + (C2332 * C2375));
    const double C1950 = C2406 - (((C1936 * C996) * cnst2) + cnst636);
    const double cnst649 = (C1936 * C1064) * cnst64;
    const double C738 = C2405 - (((C737 * C996) * cnst2) + (C2332 * cnst649));
    const double C1038 =
        (-(((C738 * C998) * cnst2) + ((C1950 * C2358) * cnst64))) * p;
    gz[0] += cnst0 * ((C1044 - ((C878 * C1010) * cnst1)) - (C1038 * cnst1));
    const double C1048 =
        (((C2378 - ((C738 * C1001) * cnst2)) - ((C1950 * C2359) * cnst64)) *
         p) *
        cnst1;
    gz[9] += cnst0 * ((C1047 - ((C922 * C1010) * cnst1)) - C1048);
    gy[2] += cnst0 * (-(((C606 * C1012) + C1030) * cnst1));
    gy[3] += cnst0 * (-(((C693 * C1010) + C1030) * cnst1));
    gz[10] += cnst0 * (-(((C922 * C1011) + C1046) * cnst1));
    gz[3] += cnst0 * (-(((C965 * C1010) + C1046) * cnst1));
    gx[2] += cnst0 * (-(((C332 * C1012) + C1009) * cnst1));
    gx[10] += cnst0 * (-(((C377 * C1011) + C1009) * cnst1));
    const double cnst682 = 0.5 * cnst0;
    const double C2579 = (C2434 - C2569) * cnst248;
    const double cnst689 =
        ((C2579 - (((C2443 * C998) * cnst2) + ((C1273 * C2571) * cnst27))) *
         de) *
        cnst1;
    const double C81 = (cnst689 - ((C784 * C1012) * cnst1)) - C1049;
    const double cnst702 =
        (((-(((C2434 * C996) * cnst2) + (C2332 * C2569))) * C996) * cnst2) +
        ((C1062 * C2570) * cnst27);
    const double cnst704 = ((C2579 - cnst702) * de) * cnst1;
    const double C60 = (cnst704 - ((C738 * C1012) * cnst1)) - C1048;
    gz[14] += (cnst682 * C60) - (cnst682 * C81);
    const double C63 = (cnst689 - ((C236 * C1010) * cnst1)) - C1013;
    const double C190 =
        ((C2378 - ((C188 * C996) * cnst2)) - ((C1100 * C2354) * cnst64)) +
        ((C189 - cnst280) * cnst2);
    const double C40 = ((cnst704 - ((C188 * C1010) * cnst1)) + (C189 * cnst1)) -
                       ((C190 * p) * cnst1);
    gx[12] += (cnst682 * C40) - (cnst682 * C63);
    const double C253 = ((C252 - cnst239) * cnst2) -
                        (((C236 * C998) * cnst2) + ((C1155 * C2358) * cnst64));
    const double C70 =
        ((C252 * cnst1) - ((C236 * C1011) * cnst1)) - ((C253 * p) * cnst1);
    const double cnst745 = ((C188 * C1011) + C1000) * cnst1;
    gx[13] += (cnst682 * (-cnst745)) - (cnst682 * C70);
    const double C467 = ((C465 - cnst581) * cnst2) -
                        (((C466 * C996) * cnst2) + ((C1528 * C2354) * cnst64));
    const double C44 =
        ((C465 * cnst1) - ((C466 * C1010) * cnst1)) - ((C467 * p) * cnst1);
    const double C65 = -(((C512 * C1010) + C1024) * cnst1);
    gy[12] += (cnst682 * C44) - (cnst682 * C65);
    const double C51 = (cnst704 - ((C466 * C1011) * cnst1)) - C1032;
    const double C529 =
        ((C2379 - ((C512 * C998) * cnst2)) - ((C1582 * C2358) * cnst64)) +
        ((C528 - cnst339) * cnst2);
    const double C72 = ((cnst689 - ((C512 * C1011) * cnst1)) + (C528 * cnst1)) -
                       ((C529 * p) * cnst1);
    gy[13] += (cnst682 * C51) - (cnst682 * C72);
    gx[7] +=
        ((0.5 * cnst745) - (0.5 * C70)) - (((C284 * C1011) + C1007) * cnst1);
    const double cnst793 = ((C188 * C1012) + C1003) * cnst1;
    const double C77 = -(((C236 * C1012) + C1005) * cnst1);
    gx[14] += (cnst682 * (-cnst793)) - (cnst682 * C77);
    const double C79 = -(((C512 * C1012) + C1025) * cnst1);
    const double cnst805 = ((C466 * C1012) + C1023) * cnst1;
    gy[14] += (cnst682 * (-cnst805)) - (cnst682 * C79);
    const double C739 = ((C737 - cnst649) * cnst2) -
                        (((C738 * C996) * cnst2) + ((C1950 * C2354) * cnst64));
    const double C46 =
        ((C737 * cnst1) - ((C738 * C1010) * cnst1)) - ((C739 * p) * cnst1);
    const double C67 = -(((C784 * C1010) + C1040) * cnst1);
    gz[12] += (cnst682 * C46) - (cnst682 * C67);
    const double C801 = ((C800 - cnst169) * cnst2) -
                        (((C784 * C998) * cnst2) + ((C2004 * C2358) * cnst64));
    const double C74 =
        ((C800 * cnst1) - ((C784 * C1011) * cnst1)) - ((C801 * p) * cnst1);
    const double cnst841 = ((C738 * C1011) + C1038) * cnst1;
    gz[13] += (cnst682 * (-cnst841)) - (cnst682 * C74);
    gz[7] +=
        ((0.5 * cnst841) - (0.5 * C74)) - (((C831 * C1011) + C1043) * cnst1);
    const double C591 = ((C590 - cnst86) * cnst2) -
                        (((C559 * C1001) * cnst2) + ((C1649 * C2359) * cnst64));
    gy[8] +=
        ((0.5 * cnst805) - (0.5 * C79)) +
        (((C590 * cnst1) - ((C559 * C1012) * cnst1)) - ((C591 * p) * cnst1));
    const double C316 = ((C315 - cnst309) * cnst2) -
                        (((C284 * C1001) * cnst2) + ((C1223 * C2359) * cnst64));
    gx[8] +=
        ((0.5 * cnst793) - (0.5 * C77)) +
        (((C315 * cnst1) - ((C284 * C1012) * cnst1)) - ((C316 * p) * cnst1));
    gy[6] +=
        ((-(0.5 * C44)) - (0.5 * C65)) - (((C559 * C1010) + C1026) * cnst1);
    const double cnst893 =
        (C2579 - (((C2450 * C1001) * cnst2) + ((C1302 * C2572) * cnst27))) * de;
    const double cnst894 = cnst893 * cnst1;
    gy[7] += ((-(0.5 * C51)) - (0.5 * C72)) +
             ((cnst894 - ((C559 * C1011) * cnst1)) - C1033);
    gz[6] +=
        ((-(0.5 * C46)) - (0.5 * C67)) - (((C831 * C1010) + C1042) * cnst1);
    const double C863 =
        ((C2380 - ((C831 * C1001) * cnst2)) - ((C2071 * C2359) * cnst64)) +
        ((C862 - cnst204) * cnst2);
    const double C102 =
        ((cnst894 - ((C831 * C1012) * cnst1)) + (C862 * cnst1)) -
        ((C863 * p) * cnst1);
    gz[8] += ((-(0.5 * C60)) - (0.5 * C81)) + C102;
    gx[6] += ((-(0.5 * C40)) - (0.5 * C63)) +
             ((cnst894 - ((C284 * C1010) * cnst1)) - C1014);
}
