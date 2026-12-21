/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1110_1(const double ae,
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
    const double yAB = yA - yB;
    const double C2151 = be * yAB;
    const double yCD = yC - yD;
    const double C2167 = C2151 + (de * yCD);
    const double p = ae + be;
    const double cnst1 = 1 / p;
    const double C2155 = be * zAB;
    const double C2224 = p * q;
    const double C2225 = p + q;
    const double cnst2 = 1 / (C2224 * (std::sqrt(C2225)));
    const double C3584 = std::pow(Pi, 2.5);
    const double C3606 = 4 * C3584;
    const double xAB = xA - xB;
    const double C3579 = bs[0];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double cnst9 =
        -(((ce * de) * cnst0) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst9);
    const double C3580 = ae * be;
    const double kab = std::exp(
        (-((C3580 * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C3627 = kcd * (kab * C3580);
    const double C3652 = C3579 * C3627;
    const double C3583 = C2225 * p;
    const double cnst18 = 1 / C3583;
    const double C3576 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst0);
    const double C3581 = bs[1];
    const double C3605 = kcd * (kab * C2224);
    const double C3653 = (C3581 * C3605) * ae;
    const double cnst29 =
        ((((xAB * C3652) * cnst1) + ((C3576 * C3653) * cnst18)) * C3606) *
        cnst2;
    const double C982 = -cnst29;
    const double C3589 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst0);
    const double C3578 = 2 * p;
    const double cnst38 = 1 / (p * C3583);
    const double C3574 = ae * C2224;
    const double C2148 = be * xAB;
    const double cnst39 = 2 * ((C3584 * kab) * kcd);
    const double C2222 = (cnst39 * C3581) * cnst2;
    const double cnst43 = 1 / C2225;
    const double C3590 = bs[2];
    const double C2521 = (cnst39 * C3590) * cnst2;
    const double C3911 = (C2521 * q) * cnst43;
    const double C2240 = -(((C2222 * C2148) * cnst1) + (C3576 * C3911));
    const double cnst48 = (C2240 * C3574) * cnst38;
    const double C3602 = C3578 * cnst48;
    const double C1765 = -(((C982 * C2155) * cnst1) + (C3589 * C3602));
    const double C3587 =
        (((ae * yA) + (be * yB)) * cnst1) - (((ce * yC) + (de * yD)) * cnst0);
    const double C3654 = C3581 * C3627;
    const double C3655 = (C3590 * C3605) * ae;
    const double cnst66 =
        ((((xAB * C3654) * cnst1) + ((C3576 * C3655) * cnst18)) * C3606) *
        cnst2;
    const double C2228 = -cnst66;
    const double C3906 = C3576 * q;
    const double C3592 = bs[3];
    const double C2632 = (cnst39 * C3592) * cnst2;
    const double C2537 =
        -(((C2521 * C2148) * cnst1) + ((C2632 * C3906) * cnst43));
    const double cnst76 = (C2537 * C3574) * cnst38;
    const double C3615 = C3578 * cnst76;
    const double C3152 = -(((C2228 * C2155) * cnst1) + (C3589 * C3615));
    const double cnst80 = (C3152 * C2224) * cnst18;
    const double C1811 = -(((C1765 * C2151) * cnst1) + (C3587 * cnst80));
    const double C2196 = C1811 * p;
    const double C724 = -(((C1765 * C2167) + C2196) * cnst0);
    const double cnst86 = 1 / C3578;
    const double C3651 = (C982 - C3602) * cnst86;
    const double C1309 = C3651 - (((C1765 * C2155) * cnst1) + (C3589 * cnst80));
    const double C3608 = C3587 * C2224;
    const double C3656 = (C2228 - C3615) * cnst86;
    const double C3610 = C3589 * C2224;
    const double C3659 = C3592 * C3627;
    const double C3660 = ((bs[4]) * C3605) * ae;
    const double cnst98 =
        ((((xAB * C3659) * cnst1) + ((C3576 * C3660) * cnst18)) * C3606) *
        cnst2;
    const double C2636 = -cnst98;
    const double C3657 = C3590 * C3627;
    const double C3658 = (C3592 * C3605) * ae;
    const double cnst107 =
        ((((xAB * C3657) * cnst1) + ((C3576 * C3658) * cnst18)) * C3606) *
        cnst2;
    const double C2525 = -cnst107;
    const double C3440 =
        -(((C2525 * C2155) * cnst1) + ((C2636 * C3610) * cnst18));
    const double C2404 =
        C3656 - (((C3152 * C2155) * cnst1) + ((C3440 * C3610) * cnst18));
    const double C2186 =
        (-(((C1309 * C2151) * cnst1) + ((C2404 * C3608) * cnst18))) * p;
    const double cnst122 = ((C1309 * C2167) + C2186) * cnst0;
    const double C95 = (zAB * C724) - cnst122;
    gx[25] += C95;
    gz[7] += C95;
    const double C2168 = C2155 + (de * zCD);
    const double C1369 = -(((C982 * C2151) * cnst1) + (C3587 * C3602));
    const double C499 = -(((C1369 * C2168) + C2196) * cnst0);
    const double cnst131 = 1 / (2 * q);
    const double C553 =
        ((C1369 * cnst131) - ((C1811 * C2168) * cnst0)) - (C2186 * cnst0);
    const double C100 = C553 + (zAB * C499);
    gx[17] += C100;
    gy[8] += C100;
    const double C2166 = C982 * cnst131;
    const double cnst136 = C1765 * cnst0;
    const double C424 = (C2166 - (C2168 * cnst136)) - ((C1309 * p) * cnst0);
    const double cnst141 = yAB * C424;
    gx[23] += C553 + cnst141;
    const double cnst148 =
        ((((yAB * C3652) * cnst1) + ((C3587 * C3653) * cnst18)) * C3606) *
        cnst2;
    const double C1385 = -cnst148;
    const double C2176 = C1385 * cnst131;
    const double C2294 = -(((C2222 * C2151) * cnst1) + (C3587 * C3911));
    const double C3630 = (C2294 * C3574) * cnst38;
    const double C3617 = C3578 * C3630;
    const double C1856 = -(((C1385 * C2155) * cnst1) + (C3589 * C3617));
    const double cnst157 = C1856 * cnst0;
    const double C3661 = (C1385 - C3617) * cnst86;
    const double cnst168 =
        ((((yAB * C3654) * cnst1) + ((C3587 * C3655) * cnst18)) * C3606) *
        cnst2;
    const double C2687 = -cnst168;
    const double C3907 = C3587 * q;
    const double C3029 =
        -(((C2521 * C2151) * cnst1) + ((C2632 * C3907) * cnst43));
    const double cnst177 = (C3029 * C3574) * cnst38;
    const double C3618 = C3578 * cnst177;
    const double C3203 = -(((C2687 * C2155) * cnst1) + (C3589 * C3618));
    const double cnst181 = (C3203 * C2224) * cnst18;
    const double C1706 =
        C3661 - (((C1856 * C2155) * cnst1) + (C3589 * cnst181));
    const double C658 = (C2176 - (C2168 * cnst157)) - ((C1706 * p) * cnst0);
    const double cnst186 = xAB * C658;
    gy[20] += C553 + cnst186;
    gz[11] += cnst186 + C553;
    gz[5] += cnst141 + C553;
    const double C2165 = C2148 + (de * xCD);
    const double C796 = -(((C1856 * C2165) + C2196) * cnst0);
    const double cnst193 = ((C1706 * C2165) + C2186) * cnst0;
    const double C151 = (zAB * C796) - cnst193;
    gy[24] += C151;
    gz[15] += C151;
    const double cnst194 = zAB * C424;
    const double cnst199 = (C1765 - cnst80) * cnst1;
    const double cnst205 =
        (cnst199 - (((C1309 * C2155) * cnst1) + ((C2404 * C3610) * cnst18))) *
        p;
    const double C472 =
        (cnst136 - ((C1309 * C2168) * cnst0)) - (cnst205 * cnst0);
    gx[26] += C472 + cnst194;
    gz[8] += cnst194 + C472;
    const double cnst213 =
        ((((zAB * C3652) * cnst1) + ((C3589 * C3653) * cnst18)) * C3606) *
        cnst2;
    const double C1781 = -cnst213;
    const double C2194 = C1781 * cnst131;
    const double C2324 = -(((C2222 * C2155) * cnst1) + (C3589 * C3911));
    const double C3632 = (C2324 * C3574) * cnst38;
    const double C3620 = C3578 * C3632;
    const double C3663 = (C1781 - C3620) * cnst86;
    const double C1766 = C3663 - (((C1765 * C2148) * cnst1) + (C3576 * cnst80));
    const double C715 = (C2194 - (C2165 * cnst136)) - ((C1766 * p) * cnst0);
    const double cnst226 = xAB * C715;
    const double C3601 = C3576 * C2224;
    const double cnst236 =
        ((((zAB * C3654) * cnst1) + ((C3589 * C3655) * cnst18)) * C3606) *
        cnst2;
    const double C3137 = -cnst236;
    const double C3908 = C3589 * q;
    const double C3045 =
        -(((C2521 * C2155) * cnst1) + ((C2632 * C3908) * cnst43));
    const double C3648 = (C3045 * C3574) * cnst38;
    const double C3621 = C3578 * C3648;
    const double C3664 = (C3137 - C3621) * cnst86;
    const double C3167 =
        C3664 - (((C3152 * C2148) * cnst1) + ((C3440 * C3601) * cnst18));
    const double cnst252 =
        (cnst199 - (((C1766 * C2148) * cnst1) + ((C3167 * C3601) * cnst18))) *
        p;
    const double C714 =
        (cnst136 - ((C1766 * C2165) * cnst0)) - (cnst252 * cnst0);
    gz[0] += C714 + cnst226;
    gx[18] += cnst226 + C714;
    const double cnst254 = C1369 * cnst0;
    const double C2702 = -(((C2228 * C2151) * cnst1) + (C3587 * C3615));
    const double cnst264 = (C2702 * C2224) * cnst18;
    const double C1162 =
        C3651 - (((C1369 * C2151) * cnst1) + (C3587 * cnst264));
    const double C333 = (C2166 - (C2167 * cnst254)) - ((C1162 * p) * cnst0);
    const double cnst269 = yAB * C333;
    const double cnst274 = (C1369 - cnst264) * cnst1;
    const double C2990 =
        -(((C2525 * C2151) * cnst1) + ((C2636 * C3608) * cnst18));
    const double C2358 =
        C3656 - (((C2702 * C2151) * cnst1) + ((C2990 * C3608) * cnst18));
    const double cnst290 =
        (cnst274 - (((C1162 * C2151) * cnst1) + ((C2358 * C3608) * cnst18))) *
        p;
    const double C359 =
        (cnst254 - ((C1162 * C2167) * cnst0)) - (cnst290 * cnst0);
    gx[13] += C359 + cnst269;
    gy[4] += cnst269 + C359;
    const double C2201 =
        (-(((C1162 * C2155) * cnst1) + ((C2358 * C3610) * cnst18))) * p;
    const double cnst300 = ((C1162 * C2168) + C2201) * cnst0;
    const double C79 = (yAB * C499) - cnst300;
    gx[14] += C79;
    gy[5] += C79;
    const double cnst301 = zAB * C333;
    const double C751 =
        ((C1765 * cnst131) - ((C1811 * C2167) * cnst0)) - (C2201 * cnst0);
    gx[16] += C751 + cnst301;
    const double C74 = C751 + (yAB * C724);
    gx[22] += C74;
    gz[4] += C74;
    const double C1958 =
        C3663 - (((C1856 * C2151) * cnst1) + (C3587 * cnst181));
    const double C805 = (C2194 - (C2167 * cnst157)) - ((C1958 * p) * cnst0);
    const double cnst315 = xAB * C805;
    gz[10] += C751 + cnst315;
    gy[19] += cnst315 + C751;
    gy[7] += cnst301 + C751;
    const double cnst319 = ((C1958 * C2165) + C2201) * cnst0;
    const double C191 = (yAB * C796) - cnst319;
    gz[12] += C191;
    gy[21] += C191;
    const double C1370 =
        C3661 - (((C1369 * C2148) * cnst1) + (C3576 * cnst264));
    const double C481 = (C2176 - (C2165 * cnst254)) - ((C1370 * p) * cnst0);
    const double cnst328 = xAB * C481;
    const double C3662 = (C2687 - C3618) * cnst86;
    const double C2717 =
        C3662 - (((C2702 * C2148) * cnst1) + ((C2990 * C3601) * cnst18));
    const double cnst342 =
        (cnst274 - (((C1370 * C2148) * cnst1) + ((C2717 * C3601) * cnst18))) *
        p;
    const double C480 =
        (cnst254 - ((C1370 * C2165) * cnst0)) - (cnst342 * cnst0);
    gy[0] += C480 + cnst328;
    gx[9] += cnst328 + C480;
    const double C2195 =
        (-(((C1370 * C2155) * cnst1) + ((C2717 * C3610) * cnst18))) * p;
    const double cnst352 = ((C1370 * C2168) + C2195) * cnst0;
    const double C119 = (xAB * C499) - cnst352;
    gy[2] += C119;
    gx[11] += C119;
    const double cnst353 = zAB * C481;
    const double C742 =
        ((C1856 * cnst131) - ((C1811 * C2165) * cnst0)) - (C2195 * cnst0);
    gy[6] += C742 + cnst353;
    const double C109 = C742 + (xAB * C796);
    gy[18] += C109;
    gz[9] += C109;
    const double cnst359 = yAB * C715;
    gz[3] += C742 + cnst359;
    gx[21] += cnst359 + C742;
    gx[15] += cnst353 + C742;
    const double cnst363 = ((C1766 * C2167) + C2195) * cnst0;
    const double C175 = (xAB * C724) - cnst363;
    gz[1] += C175;
    gx[19] += C175;
    const double cnst364 = zAB * C658;
    const double cnst369 = (C1856 - cnst181) * cnst1;
    const double cnst376 =
        ((((yAB * C3659) * cnst1) + ((C3587 * C3660) * cnst18)) * C3606) *
        cnst2;
    const double C3086 = -cnst376;
    const double cnst385 =
        ((((yAB * C3657) * cnst1) + ((C3587 * C3658) * cnst18)) * C3606) *
        cnst2;
    const double C2975 = -cnst385;
    const double C3483 =
        -(((C2975 * C2155) * cnst1) + ((C3086 * C3610) * cnst18));
    const double C2855 =
        C3662 - (((C3203 * C2155) * cnst1) + ((C3483 * C3610) * cnst18));
    const double cnst399 =
        (cnst369 - (((C1706 * C2155) * cnst1) + ((C2855 * C3610) * cnst18))) *
        p;
    const double C706 =
        (cnst157 - ((C1706 * C2168) * cnst0)) - (cnst399 * cnst0);
    gy[26] += C706 + cnst364;
    gz[17] += cnst364 + C706;
    const double cnst401 = yAB * C805;
    const double C3261 =
        C3664 - (((C3203 * C2151) * cnst1) + ((C3483 * C3608) * cnst18));
    const double cnst415 =
        (cnst369 - (((C1958 * C2151) * cnst1) + ((C3261 * C3608) * cnst18))) *
        p;
    const double C830 =
        (cnst157 - ((C1958 * C2167) * cnst0)) - (cnst415 * cnst0);
    gz[13] += C830 + cnst401;
    gy[22] += cnst401 + C830;
    const double C3572 = ae * cnst1;
    const double C3905 = (C2222 * q) * cnst43;
    const double C3623 = C3572 * C3905;
    const double C3598 = C3572 - 1;
    const double C2221 = (cnst39 * C3579) * cnst2;
    const double C3622 = C3598 * C2221;
    const double C965 =
        ((C3622 - ((C982 * C2148) * cnst1)) - C3623) - (C3576 * C3602);
    const double cnst427 = ((C2221 * C2155) * cnst1) + (C3589 * C3905);
    const double C1042 = cnst427 + C1766;
    const double C259 = -(((C965 * C2168) + (C1042 * p)) * cnst0);
    const double C2170 = C965 * cnst131;
    const double C3916 = (C2222 - C3911) * cnst86;
    const double C3613 =
        (C3916 - (((C2324 * C2155) * cnst1) + ((C3045 * C3908) * cnst43))) *
        C3574;
    const double C3636 = C3613 * cnst38;
    const double C3915 = (C2221 - C3905) * cnst86;
    const double C1278 = -cnst427;
    const double C1321 =
        C3915 - (((C1278 * C2155) * cnst1) + ((C2324 * C3908) * cnst43));
    const double C3635 = C3598 * C1321;
    const double C1133 = ((C3635 - ((C1309 * C2148) * cnst1)) - C3636) -
                         ((C2404 * C3601) * cnst18);
    const double C313 =
        (C2170 - ((C1042 * C2168) * cnst0)) - ((C1133 * p) * cnst0);
    gx[8] += C313 + (zAB * C259);
    const double C1901 =
        ((C3622 - ((C1781 * C2155) * cnst1)) - C3623) - (C3589 * C3620);
    const double cnst460 = ((C2221 * C2151) * cnst1) + (C3587 * C3905);
    const double C1973 = cnst460 + C1706;
    const double C883 = -(((C1901 * C2167) + (C1973 * p)) * cnst0);
    const double cnst467 = ((C2221 * C2148) * cnst1) + (C3576 * C3905);
    const double C978 = -cnst467;
    const double C1145 = -cnst460;
    const double C3758 =
        (-(((C1145 * C2148) * cnst1) + ((C2294 * C3906) * cnst43))) * p;
    const double cnst475 = ((C978 * C2167) + C3758) * cnst0;
    const double C245 = -cnst475;
    gz[19] += (xAB * C883) - (C245 + cnst122);
    const double C1841 = cnst467 + C1309;
    const double C874 = -(((C1901 * C2165) + (C1841 * p)) * cnst0);
    const double cnst483 = ((C1145 * C2165) + C3758) * cnst0;
    const double C320 = -cnst483;
    gz[21] += (yAB * C874) - (C320 + cnst193);
    const double C3639 = C3572 * C3911;
    const double C3638 = C3598 * C2222;
    const double C3232 =
        ((C3638 - ((C3137 * C2155) * cnst1)) - C3639) - (C3589 * C3621);
    const double cnst496 = (C3232 * C2224) * cnst18;
    const double cnst502 =
        (((C3598 * C1278) - ((C1901 * C2155) * cnst1)) - C3632) -
        (C3589 * cnst496);
    const double C2102 = cnst502 + C3663;
    const double C892 = (C2194 - (((C1278 * be) + (C1901 * C2168)) * cnst0)) -
                        ((C2102 * p) * cnst0);
    const double C3761 =
        (-(((C1278 * C2148) * cnst1) + ((C2324 * C3906) * cnst43))) * p;
    const double cnst513 = ((C978 * C2168) + C3761) * cnst0;
    gz[20] += (cnst513 + C472) + (xAB * C892);
    const double C2245 =
        ((C3638 - ((C2228 * C2148) * cnst1)) - C3639) - (C3576 * C3615);
    const double cnst525 = (C2245 * C2224) * cnst18;
    const double cnst532 =
        (((C3598 * C978) - ((C965 * C2148) * cnst1)) - cnst48) -
        (C3576 * cnst525);
    const double C966 = cnst532 + C3651;
    const double C239 = (C2166 - (((C978 * be) + (C965 * C2165)) * cnst0)) -
                        ((C966 * p) * cnst0);
    const double cnst538 = ((C1278 * C2165) + C3761) * cnst0;
    gx[6] += (cnst538 + C714) + (zAB * C239);
    const double C2203 = C1901 * cnst131;
    const double C3603 =
        (C3916 - (((C2240 * C2148) * cnst1) + ((C2537 * C3906) * cnst43))) *
        C3574;
    const double C3626 = C3603 * cnst38;
    const double C961 =
        C3915 - (((C978 * C2148) * cnst1) + ((C2240 * C3906) * cnst43));
    const double C3625 = C3598 * C961;
    const double C1826 = ((C3625 - ((C1766 * C2155) * cnst1)) - C3626) -
                         ((C3167 * C3610) * cnst18);
    const double C769 =
        (C2203 - ((C1841 * C2165) * cnst0)) - ((C1826 * p) * cnst0);
    gz[18] += C769 + (xAB * C874);
    const double C1012 = cnst460 + C1370;
    const double C249 = -(((C965 * C2167) + (C1012 * p)) * cnst0);
    const double C3612 =
        (C3916 - (((C2294 * C2151) * cnst1) + ((C3029 * C3907) * cnst43))) *
        C3574;
    const double C3634 = C3612 * cnst38;
    const double C1189 =
        C3915 - (((C1145 * C2151) * cnst1) + ((C2294 * C3907) * cnst43));
    const double C3633 = C3598 * C1189;
    const double C1073 = ((C3633 - ((C1162 * C2148) * cnst1)) - C3634) -
                         ((C2358 * C3601) * cnst18);
    const double C277 =
        (C2170 - ((C1012 * C2167) * cnst0)) - ((C1073 * p) * cnst0);
    gx[4] += C277 + (yAB * C249);
    const double C1460 =
        ((C3622 - ((C1385 * C2151) * cnst1)) - C3623) - (C3587 * C3617);
    const double C2753 =
        ((C3638 - ((C2687 * C2151) * cnst1)) - C3639) - (C3587 * C3618);
    const double cnst600 = (C2753 * C2224) * cnst18;
    const double cnst606 =
        (((C3598 * C1145) - ((C1460 * C2151) * cnst1)) - C3630) -
        (C3587 * cnst600);
    const double C1562 = cnst606 + C3661;
    const double C571 = (C2176 - (((C1145 * be) + (C1460 * C2167)) * cnst0)) -
                        ((C1562 * p) * cnst0);
    gy[10] += (cnst475 + C359) + (xAB * C571);
    const double C1577 = cnst427 + C1958;
    const double C580 = -(((C1460 * C2168) + (C1577 * p)) * cnst0);
    const double C255 = -cnst513;
    gy[11] += (xAB * C580) - (C255 + cnst300);
    const double C1415 = cnst467 + C1162;
    const double C562 = -(((C1460 * C2165) + (C1415 * p)) * cnst0);
    const double C401 = -cnst538;
    gy[15] += (zAB * C562) - (C401 + cnst319);
    gx[3] += (cnst483 + C480) + (yAB * C239);
    const double C2181 = C1460 * cnst131;
    const double C1400 = ((C3625 - ((C1370 * C2151) * cnst1)) - C3626) -
                         ((C2717 * C3608) * cnst18);
    const double C508 =
        (C2181 - ((C1415 * C2165) * cnst0)) - ((C1400 * p) * cnst0);
    gy[9] += C508 + (xAB * C562);
    const double C3762 =
        (-(((C1278 * C2151) * cnst1) + ((C2324 * C3907) * cnst43))) * p;
    const double cnst640 = ((C1145 * C2168) + C3762) * cnst0;
    const double C340 = -cnst640;
    gx[5] += (yAB * C259) - (C340 + cnst352);
    const double cnst645 = ((C1278 * C2167) + C3762) * cnst0;
    const double C411 = -cnst645;
    gx[7] += (zAB * C249) - (C411 + cnst363);
    const double C1664 = ((C3635 - ((C1706 * C2151) * cnst1)) - C3636) -
                         ((C2855 * C3608) * cnst18);
    const double C631 =
        (C2181 - ((C1577 * C2168) * cnst0)) - ((C1664 * p) * cnst0);
    gy[17] += C631 + (zAB * C580);
    gz[23] += (cnst640 + C706) + (yAB * C892);
    gy[16] += (cnst645 + C830) + (zAB * C571);
    const double C2017 = ((C3633 - ((C1958 * C2155) * cnst1)) - C3634) -
                         ((C3261 * C3610) * cnst18);
    const double C856 =
        (C2203 - ((C1973 * C2167) * cnst0)) - ((C2017 * p) * cnst0);
    gz[22] += C856 + (yAB * C883);
    const double cnst671 = xAB * C424;
    const double C3763 = C2221 * cnst131;
    const double C421 =
        (C3763 - ((C1278 * C2168) * cnst0)) - ((C1321 * p) * cnst0);
    const double C732 = C421 + C313;
    gz[2] += C732 + cnst671;
    gx[20] += cnst671 + C732;
    const double cnst677 = zAB * C715;
    const double C235 =
        (C3763 - ((C978 * C2165) * cnst0)) - ((C961 * p) * cnst0);
    const double cnst683 = C769 + C235;
    gz[6] += cnst683 + cnst677;
    gx[24] += cnst677 + cnst683;
    const double cnst684 = xAB * C333;
    const double C330 =
        (C3763 - ((C1145 * C2167) * cnst0)) - ((C1189 * p) * cnst0);
    const double C489 = C330 + C277;
    gy[1] += C489 + cnst684;
    gx[10] += cnst684 + C489;
    const double cnst690 = yAB * C481;
    const double cnst691 = C508 + C235;
    gy[3] += cnst691 + cnst690;
    gx[12] += cnst690 + cnst691;
    const double cnst692 = yAB * C658;
    const double C838 = C421 + C631;
    gz[14] += C838 + cnst692;
    gy[23] += cnst692 + C838;
    const double cnst693 = zAB * C805;
    const double cnst694 = C856 + C330;
    gz[16] += cnst694 + cnst693;
    gy[25] += cnst693 + cnst694;
    const double C3643 = (C2632 * C3574) * cnst38;
    const double C3642 = C3598 * C2521;
    const double C2541 = ((C3642 - ((C2525 * C2148) * cnst1)) - C3643) -
                         ((C2636 * C3601) * cnst18);
    const double cnst710 =
        (((C3598 * C2240) - ((C2245 * C2148) * cnst1)) - cnst76) -
        ((C2541 * C3601) * cnst18);
    const double C2261 = cnst710 + C3656;
    const double cnst716 =
        (C966 * C2167) +
        ((-(((C966 * C2151) * cnst1) + ((C2261 * C3608) * cnst18))) * p);
    gx[1] += (C245 - (cnst716 * cnst0)) + (xAB * C249);
    const double cnst726 =
        (C966 * C2168) +
        ((-(((C966 * C2155) * cnst1) + ((C2261 * C3610) * cnst18))) * p);
    gx[2] += (C255 - (cnst726 * cnst0)) + (xAB * C259);
    const double C3034 = ((C3642 - ((C2975 * C2151) * cnst1)) - C3643) -
                         ((C3086 * C3608) * cnst18);
    const double cnst744 =
        (((C3598 * C2294) - ((C2753 * C2151) * cnst1)) - cnst177) -
        ((C3034 * C3608) * cnst18);
    const double C2811 = cnst744 + C3662;
    const double cnst750 =
        (C1562 * C2165) +
        ((-(((C1562 * C2148) * cnst1) + ((C2811 * C3601) * cnst18))) * p);
    gy[12] += (C320 - (cnst750 * cnst0)) + (yAB * C562);
    const double cnst760 =
        (C1562 * C2168) +
        ((-(((C1562 * C2155) * cnst1) + ((C2811 * C3610) * cnst18))) * p);
    gy[14] += (C340 - (cnst760 * cnst0)) + (yAB * C580);
    const double cnst771 =
        ((((zAB * C3659) * cnst1) + ((C3589 * C3660) * cnst18)) * C3606) *
        cnst2;
    const double cnst780 =
        ((((zAB * C3657) * cnst1) + ((C3589 * C3658) * cnst18)) * C3606) *
        cnst2;
    const double C3498 = ((C3642 - (((-cnst780) * C2155) * cnst1)) - C3643) -
                         (((-cnst771) * C3610) * cnst18);
    const double cnst791 =
        (((C3598 * C2324) - ((C3232 * C2155) * cnst1)) - C3648) -
        ((C3498 * C3610) * cnst18);
    const double C3305 = cnst791 + C3664;
    const double cnst797 =
        (C2102 * C2165) +
        ((-(((C2102 * C2148) * cnst1) + ((C3305 * C3601) * cnst18))) * p);
    gz[24] += (C401 - (cnst797 * cnst0)) + (zAB * C874);
    const double cnst807 =
        (C2102 * C2167) +
        ((-(((C2102 * C2151) * cnst1) + ((C3305 * C3608) * cnst18))) * p);
    gz[25] += (C411 - (cnst807 * cnst0)) + (zAB * C883);
    const double cnst825 = ((C3625 - ((C966 * C2148) * cnst1)) - C3626) -
                           ((C2261 * C3601) * cnst18);
    const double C238 =
        ((C965 * cnst0) - (((C961 * be) + (C966 * C2165)) * cnst0)) -
        (((cnst825 + ((C965 - cnst525) * cnst1)) * p) * cnst0);
    gx[0] += (C238 + C235) + (xAB * C239);
    const double cnst844 = ((C3633 - ((C1562 * C2151) * cnst1)) - C3634) -
                           ((C2811 * C3608) * cnst18);
    const double C596 =
        ((C1460 * cnst0) - (((C1189 * be) + (C1562 * C2167)) * cnst0)) -
        (((cnst844 + ((C1460 - cnst600) * cnst1)) * p) * cnst0);
    gy[13] += (C596 + C330) + (yAB * C571);
    const double cnst863 = ((C3635 - ((C2102 * C2155) * cnst1)) - C3636) -
                           ((C3305 * C3610) * cnst18);
    const double C940 =
        ((C1901 * cnst0) - (((C1321 * be) + (C2102 * C2168)) * cnst0)) -
        (((cnst863 + ((C1901 - cnst496) * cnst1)) * p) * cnst0);
    gz[26] += (C940 + C421) + (zAB * C892);
}
