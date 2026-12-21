/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2200_3(const double ae,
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
    const double zAB = zA - zB;
    const double p = ae + be;
    const double cnst0 = 1 / p;
    const double xAB = xA - xB;
    const double C4691 = be * xAB;
    const double C4699 = be * zAB;
    const double q = ce + de;
    const double C2203 = p * q;
    const double C2204 = p + q;
    const double cnst1 = 1 / (C2203 * (std::sqrt(C2204)));
    const double C4707 = std::pow(Pi, 2.5);
    const double C4745 = 4 * C4707;
    const double cnst2 = 1 / q;
    const double yCD = yC - yD;
    const double C4706 = ce * de;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double kcd = std::exp(
        (-((C4706 * cnst2) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double cnst15 =
        -(((ae * be) * cnst0) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst15);
    const double C4780 = kcd * (kab * C4706);
    const double C4801 = (bs[0]) * C4780;
    const double cnst18 = 1 / (q * C2204);
    const double C4697 =
        (((ae * yA) + (be * yB)) * cnst0) - (((ce * yC) + (de * yD)) * cnst2);
    const double C4702 = bs[1];
    const double C4689 = C2203 * ce;
    const double C4779 = kcd * (kab * C4689);
    const double C4800 = C4702 * C4779;
    const double C3082 =
        ((((C4697 * C4800) * cnst18) - ((yCD * C4801) * cnst2)) * C4745) *
        cnst1;
    const double C4700 =
        (((ae * zA) + (be * zB)) * cnst0) - (((ce * zC) + (de * zD)) * cnst2);
    const double cnst37 = 1 / (C2204 * p);
    const double C4803 = C4702 * C4780;
    const double C4709 = bs[2];
    const double C4802 = C4709 * C4779;
    const double C3083 =
        ((((C4697 * C4802) * cnst18) - ((yCD * C4803) * cnst2)) * C4745) *
        cnst1;
    const double C4752 = (C3083 * C2203) * cnst37;
    const double C3329 = -(((C3082 * C4699) * cnst0) + (C4700 * C4752));
    const double C4692 =
        (((ae * xA) + (be * xB)) * cnst0) - (((ce * xC) + (de * xD)) * cnst2);
    const double C4806 = C4709 * C4780;
    const double C4711 = bs[3];
    const double C4805 = C4711 * C4779;
    const double C3476 =
        ((((C4697 * C4805) * cnst18) - ((yCD * C4806) * cnst2)) * C4745) *
        cnst1;
    const double C4755 = (C3476 * C2203) * cnst37;
    const double C3330 = -(((C3083 * C4699) * cnst0) + (C4700 * C4755));
    const double cnst65 = (C3330 * C2203) * cnst37;
    const double C1482 = -(((C3329 * C4691) * cnst0) + (C4692 * cnst65));
    const double cnst69 = 1 / (2 * p);
    const double C4811 = (C3082 - C4752) * cnst69;
    const double C1375 = C4811 - (((C3329 * C4699) * cnst0) + (C4700 * cnst65));
    const double C4813 = (C3083 - C4755) * cnst69;
    const double C4808 = C4711 * C4780;
    const double C4712 = bs[4];
    const double C4807 = C4712 * C4779;
    const double C3740 =
        ((((C4697 * C4807) * cnst18) - ((yCD * C4808) * cnst2)) * C4745) *
        cnst1;
    const double C4757 = (C3740 * C2203) * cnst37;
    const double C3574 = -(((C3476 * C4699) * cnst0) + (C4700 * C4757));
    const double cnst89 = (C3574 * C2203) * cnst37;
    const double C3125 = C4813 - (((C3330 * C4699) * cnst0) + (C4700 * cnst89));
    const double C4754 = (C3125 * C2203) * cnst37;
    const double C1367 = -(((C1375 * C4691) * cnst0) + (C4692 * C4754));
    const double C1145 = C1367 + (zAB * C1482);
    const double C4725 = C4692 * C2203;
    const double cnst96 = 1 / (C2204 * C2203);
    const double cnst97 = 2 * ((C4707 * kab) * kcd);
    const double C2686 = (cnst97 * C4709) * cnst1;
    const double cnst101 = 1 / C2204;
    const double C2918 = (cnst97 * C4711) * cnst1;
    const double C5011 = (C2918 * q) * cnst101;
    const double C3715 = -(((C2686 * C4699) * cnst0) + (C4700 * C5011));
    const double C4790 = (C3715 * C4689) * cnst96;
    const double C4696 = be * yAB;
    const double cnst109 =
        (((C4790 - ((C3330 * C4696) * cnst0)) - (C4697 * cnst89)) * C4725) *
        cnst37;
    const double C2672 = (cnst97 * C4702) * cnst1;
    const double C5008 = (C2686 * q) * cnst101;
    const double C2614 = -(((C2672 * C4699) * cnst0) + (C4700 * C5008));
    const double C4774 = (C2614 * C4689) * cnst96;
    const double C1525 = (C4774 - ((C3329 * C4696) * cnst0)) - (C4697 * cnst65);
    const double C1460 = -(((C1525 * C4691) * cnst0) + cnst109);
    const double C4729 = C4697 * C2203;
    const double C4814 = (C3476 - C4757) * cnst69;
    const double C4731 = C4700 * C2203;
    const double C4810 = C4712 * C4780;
    const double C4809 = (bs[5]) * C4779;
    const double C3830 =
        ((((C4697 * C4809) * cnst18) - ((yCD * C4810) * cnst2)) * C4745) *
        cnst1;
    const double cnst135 =
        ((-(((C3740 * C4699) * cnst0) + ((C3830 * C4731) * cnst37))) * C4731) *
        cnst37;
    const double C3588 = C4814 - (((C3574 * C4699) * cnst0) + cnst135);
    const double C5018 = (C2686 - C5011) * cnst69;
    const double C5010 = C4700 * q;
    const double C2993 = (cnst97 * C4712) * cnst1;
    const double C4626 =
        -(((C2918 * C4699) * cnst0) + ((C2993 * C5010) * cnst101));
    const double C2743 =
        C5018 - (((C3715 * C4699) * cnst0) + ((C4626 * C5010) * cnst101));
    const double C4782 = (C2743 * C4689) * cnst96;
    const double C3249 =
        (C4782 - ((C3125 * C4696) * cnst0)) - ((C3588 * C4729) * cnst37);
    const double C5017 = (C2672 - C5008) * cnst69;
    const double cnst161 = (C3715 * q) * cnst101;
    const double C2475 =
        C5017 - (((C2614 * C4699) * cnst0) + (C4700 * cnst161));
    const double C4770 = (C2475 * C4689) * cnst96;
    const double C1383 = (C4770 - ((C1375 * C4696) * cnst0)) - (C4697 * C4754);
    const double C1414 =
        -(((C1383 * C4691) * cnst0) + ((C3249 * C4725) * cnst37));
    const double C1097 = C1414 + (zAB * C1460);
    gy[16] += 3 * (C1097 + (yAB * C1145));
    const double C1193 = C1383 + (zAB * C1525);
    gy[8] += 3 * (C1097 + (xAB * C1193));
    const double C3908 =
        ((((C4700 * C4800) * cnst18) - ((zCD * C4801) * cnst2)) * C4745) *
        cnst1;
    const double C3909 =
        ((((C4700 * C4802) * cnst18) - ((zCD * C4803) * cnst2)) * C4745) *
        cnst1;
    const double C4758 = (C3909 * C2203) * cnst37;
    const double C4032 = -(((C3908 * C4696) * cnst0) + (C4697 * C4758));
    const double C4301 =
        ((((C4700 * C4805) * cnst18) - ((zCD * C4806) * cnst2)) * C4745) *
        cnst1;
    const double C4761 = (C4301 * C2203) * cnst37;
    const double C4033 = -(((C3909 * C4696) * cnst0) + (C4697 * C4761));
    const double cnst201 = (C4033 * C2203) * cnst37;
    const double C2072 = -(((C4032 * C4691) * cnst0) + (C4692 * cnst201));
    const double C4778 = (C2686 * C4689) * cnst96;
    const double C4155 = (C4778 - ((C3909 * C4699) * cnst0)) - (C4700 * C4761);
    const double C4563 =
        ((((C4700 * C4807) * cnst18) - ((zCD * C4808) * cnst2)) * C4745) *
        cnst1;
    const double C4762 = (C4563 * C2203) * cnst37;
    const double C4784 = (C2918 * C4689) * cnst96;
    const double C4398 = (C4784 - ((C4301 * C4699) * cnst0)) - (C4700 * C4762);
    const double cnst222 = (C4398 * C2203) * cnst37;
    const double cnst226 =
        ((-(((C4155 * C4696) * cnst0) + (C4697 * cnst222))) * C4725) * cnst37;
    const double C4777 = (C2672 * C4689) * cnst96;
    const double C4154 = (C4777 - ((C3908 * C4699) * cnst0)) - (C4700 * C4758);
    const double cnst234 = (C4155 * C2203) * cnst37;
    const double C2152 = -(((C4154 * C4696) * cnst0) + (C4697 * cnst234));
    const double C2087 = -(((C2152 * C4691) * cnst0) + cnst226);
    const double C1725 = C2087 + (zAB * C2072);
    const double C4815 = (C3908 - C4758) * cnst69;
    const double C1930 =
        C4815 - (((C4032 * C4696) * cnst0) + (C4697 * cnst201));
    const double C4817 = (C3909 - C4761) * cnst69;
    const double C4370 = -(((C4301 * C4696) * cnst0) + (C4697 * C4762));
    const double cnst254 = (C4370 * C2203) * cnst37;
    const double C3923 =
        C4817 - (((C4033 * C4696) * cnst0) + (C4697 * cnst254));
    const double C4759 = (C3923 * C2203) * cnst37;
    const double C1922 = -(((C1930 * C4691) * cnst0) + (C4692 * C4759));
    const double C4818 = (C4301 - C4762) * cnst69;
    const double C4653 =
        ((((C4700 * C4809) * cnst18) - ((zCD * C4810) * cnst2)) * C4745) *
        cnst1;
    const double cnst272 =
        ((-(((C4563 * C4696) * cnst0) + ((C4653 * C4729) * cnst37))) * C4729) *
        cnst37;
    const double C4384 = C4818 - (((C4370 * C4696) * cnst0) + cnst272);
    const double C5009 = C4697 * q;
    const double C3777 =
        -(((C2918 * C4696) * cnst0) + ((C2993 * C5009) * cnst101));
    const double C3541 = -(((C2686 * C4696) * cnst0) + (C4697 * C5011));
    const double C2714 =
        C5018 - (((C3541 * C4696) * cnst0) + ((C3777 * C5009) * cnst101));
    const double C4781 = (C2714 * C4689) * cnst96;
    const double cnst295 =
        ((C4781 - ((C3923 * C4699) * cnst0)) - ((C4384 * C4731) * cnst37)) *
        C4725;
    const double C2585 = -(((C2672 * C4696) * cnst0) + (C4697 * C5008));
    const double cnst305 = (C3541 * q) * cnst101;
    const double C2350 =
        C5017 - (((C2585 * C4696) * cnst0) + (C4697 * cnst305));
    const double C4768 = (C2350 * C4689) * cnst96;
    const double C1955 = (C4768 - ((C1930 * C4699) * cnst0)) - (C4700 * C4759);
    const double C1978 = -(((C1955 * C4691) * cnst0) + (cnst295 * cnst37));
    const double C1640 = C1978 + (zAB * C1922);
    gz[1] += 3 * (C1640 + (yAB * C1725));
    const double C1812 = C1955 + (yAB * C2152);
    const double C1763 = C1978 + (yAB * C2087);
    gz[5] += 3 * (C1763 + (xAB * C1812));
    const double C3893 = -(((C3908 * C4691) * cnst0) + (C4692 * C4758));
    const double C3894 = -(((C3909 * C4691) * cnst0) + (C4692 * C4761));
    const double cnst329 = (C3894 * C2203) * cnst37;
    const double C1858 =
        C4815 - (((C3893 * C4691) * cnst0) + (C4692 * cnst329));
    const double C4302 = -(((C4301 * C4691) * cnst0) + (C4692 * C4762));
    const double cnst341 = (C4302 * C2203) * cnst37;
    const double C3878 =
        C4817 - (((C3894 * C4691) * cnst0) + (C4692 * cnst341));
    const double cnst345 = (C3878 * C2203) * cnst37;
    const double C1867 = -(((C1858 * C4696) * cnst0) + (C4697 * cnst345));
    const double cnst355 =
        ((-(((C4563 * C4691) * cnst0) + ((C4653 * C4725) * cnst37))) * C4725) *
        cnst37;
    const double C4316 = C4818 - (((C4302 * C4691) * cnst0) + cnst355);
    const double C5007 = C4692 * q;
    const double C2902 =
        -(((C2918 * C4691) * cnst0) + ((C2993 * C5007) * cnst101));
    const double C2657 = -(((C2686 * C4691) * cnst0) + (C4692 * C5011));
    const double C2641 =
        C5018 - (((C2657 * C4691) * cnst0) + ((C2902 * C5007) * cnst101));
    const double C4775 = (C2641 * C4689) * cnst96;
    const double cnst378 =
        ((C4775 - ((C3878 * C4699) * cnst0)) - ((C4316 * C4731) * cnst37)) *
        C4729;
    const double C2236 = -(((C2672 * C4691) * cnst0) + (C4692 * C5008));
    const double cnst388 = (C2657 * q) * cnst101;
    const double C2220 =
        C5017 - (((C2236 * C4691) * cnst0) + (C4692 * cnst388));
    const double C4764 = (C2220 * C4689) * cnst96;
    const double C1883 =
        (C4764 - ((C1858 * C4699) * cnst0)) - (C4700 * cnst345);
    const double C1914 = -(((C1883 * C4696) * cnst0) + (cnst378 * cnst37));
    const double C1597 = C1914 + (zAB * C1867);
    gz[3] += 3 * (C1597 + (xAB * C1725));
    const double C2109 = -(((C4154 * C4691) * cnst0) + (C4692 * cnst234));
    const double C1764 = C2087 + (yAB * C2109);
    gz[15] += 3 * ((C1914 + (yAB * C1883)) + (xAB * C1764));
    const double C2241 =
        ((((C4692 * C4802) * cnst18) - ((xCD * C4803) * cnst2)) * C4745) *
        cnst1;
    const double C2661 =
        ((((C4692 * C4805) * cnst18) - ((xCD * C4806) * cnst2)) * C4745) *
        cnst1;
    const double C4740 = (C2661 * C2203) * cnst37;
    const double C2368 = -(((C2241 * C4696) * cnst0) + (C4697 * C4740));
    const double cnst421 = (C2368 * C2203) * cnst37;
    const double C4773 = (C2585 * C4689) * cnst96;
    const double C2240 =
        ((((C4692 * C4800) * cnst18) - ((xCD * C4801) * cnst2)) * C4745) *
        cnst1;
    const double C4727 = (C2241 * C2203) * cnst37;
    const double C2367 = -(((C2240 * C4696) * cnst0) + (C4697 * C4727));
    const double C818 = (C4773 - ((C2367 * C4691) * cnst0)) - (C4692 * cnst421);
    const double C2493 = -(((C2241 * C4699) * cnst0) + (C4700 * C4740));
    const double C2907 =
        ((((C4692 * C4807) * cnst18) - ((xCD * C4808) * cnst2)) * C4745) *
        cnst1;
    const double C4749 = (C2907 * C2203) * cnst37;
    const double C2761 = -(((C2661 * C4699) * cnst0) + (C4700 * C4749));
    const double cnst454 = (C2761 * C2203) * cnst37;
    const double cnst458 =
        ((-(((C2493 * C4696) * cnst0) + (C4697 * cnst454))) * C4725) * cnst37;
    const double cnst464 =
        ((-(((C2614 * C4696) * cnst0) + (C4697 * cnst161))) * C4689) * cnst96;
    const double C2492 = -(((C2240 * C4699) * cnst0) + (C4700 * C4727));
    const double cnst472 = (C2493 * C2203) * cnst37;
    const double C898 = -(((C2492 * C4696) * cnst0) + (C4697 * cnst472));
    const double C833 = (cnst464 - ((C898 * C4691) * cnst0)) - cnst458;
    const double C471 = C833 + (zAB * C818);
    const double C4797 = (C2240 - C4727) * cnst69;
    const double C2225 = (C4778 - ((C2241 * C4691) * cnst0)) - (C4692 * C4740);
    const double cnst484 = (C2225 * C2203) * cnst37;
    const double C2224 = (C4777 - ((C2240 * C4691) * cnst0)) - (C4692 * C4727);
    const double cnst495 =
        (((C2236 * C4689) * cnst96) - ((C2224 * C4691) * cnst0)) -
        (C4692 * cnst484);
    const double C604 = cnst495 + C4797;
    const double C4799 = (C2241 - C4740) * cnst69;
    const double C2646 = (C4784 - ((C2661 * C4691) * cnst0)) - (C4692 * C4749);
    const double cnst503 = (C2646 * C2203) * cnst37;
    const double cnst510 =
        (((C2657 * C4689) * cnst96) - ((C2225 * C4691) * cnst0)) -
        (C4692 * cnst503);
    const double C2209 = cnst510 + C4799;
    const double cnst512 = (C2209 * C2203) * cnst37;
    const double C613 = -(((C604 * C4696) * cnst0) + (C4697 * cnst512));
    const double C4804 = (C2661 - C4749) * cnst69;
    const double C2997 =
        ((((C4692 * C4809) * cnst18) - ((xCD * C4810) * cnst2)) * C4745) *
        cnst1;
    const double C4785 = (C2993 * C4689) * cnst96;
    const double cnst527 =
        ((C4785 - ((C2907 * C4691) * cnst0)) - ((C2997 * C4725) * cnst37)) *
        C4725;
    const double cnst534 =
        (((C2902 * C4689) * cnst96) - ((C2646 * C4691) * cnst0)) -
        (cnst527 * cnst37);
    const double C2645 = cnst534 + C4804;
    const double cnst541 =
        ((-(((C2209 * C4699) * cnst0) + ((C2645 * C4731) * cnst37))) * C4729) *
        cnst37;
    const double C629 = -(((C604 * C4699) * cnst0) + (C4700 * cnst512));
    const double C660 = -(((C629 * C4696) * cnst0) + cnst541);
    const double C343 = C660 + (zAB * C613);
    gx[3] += 3 * (C343 + (xAB * C471));
    const double C855 = (C4774 - ((C2492 * C4691) * cnst0)) - (C4692 * cnst472);
    const double C510 = C833 + (yAB * C855);
    gx[15] += 3 * ((C660 + (yAB * C629)) + (xAB * C510));
    const double C3207 = (C4777 - ((C3082 * C4696) * cnst0)) - (C4697 * C4752);
    const double C3208 = (C4778 - ((C3083 * C4696) * cnst0)) - (C4697 * C4755);
    const double cnst567 = (C3208 * C2203) * cnst37;
    const double C1445 = -(((C3207 * C4691) * cnst0) + (C4692 * cnst567));
    const double C1098 = C1460 + (zAB * C1445);
    const double C1303 =
        ((C4773 - ((C3207 * C4696) * cnst0)) - (C4697 * cnst567)) + C4811;
    const double C3546 = (C4784 - ((C3476 * C4696) * cnst0)) - (C4697 * C4757);
    const double cnst584 = (C3546 * C2203) * cnst37;
    const double cnst591 =
        (((C3541 * C4689) * cnst96) - ((C3208 * C4696) * cnst0)) -
        (C4697 * cnst584);
    const double C3097 = cnst591 + C4813;
    const double C4753 = (C3097 * C2203) * cnst37;
    const double C1295 = -(((C1303 * C4691) * cnst0) + (C4692 * C4753));
    const double cnst600 =
        ((C4785 - ((C3740 * C4696) * cnst0)) - ((C3830 * C4729) * cnst37)) *
        C4729;
    const double cnst607 =
        (((C3777 * C4689) * cnst96) - ((C3546 * C4696) * cnst0)) -
        (cnst600 * cnst37);
    const double C3560 = cnst607 + C4814;
    const double cnst614 =
        ((-(((C3097 * C4699) * cnst0) + ((C3560 * C4731) * cnst37))) * C4725) *
        cnst37;
    const double C1328 = -(((C1303 * C4699) * cnst0) + (C4700 * C4753));
    const double C1351 = -(((C1328 * C4691) * cnst0) + cnst614);
    const double C1013 = C1351 + (zAB * C1295);
    gy[1] += 3 * (C1013 + (yAB * C1098));
    const double C1185 = C1328 + (yAB * C1525);
    const double C1136 = C1351 + (yAB * C1460);
    gy[5] += 3 * (C1136 + (xAB * C1185));
    const double C1089 = C1295 + (yAB * C1445);
    const double C3068 = -(((C3083 * C4691) * cnst0) + (C4692 * C4755));
    const double C3477 = -(((C3476 * C4691) * cnst0) + (C4692 * C4757));
    const double cnst638 = (C3477 * C2203) * cnst37;
    const double C3052 =
        C4813 - (((C3068 * C4691) * cnst0) + (C4692 * cnst638));
    const double cnst642 = (C3052 * C2203) * cnst37;
    const double C3067 = -(((C3082 * C4691) * cnst0) + (C4692 * C4752));
    const double cnst651 = (C3068 * C2203) * cnst37;
    const double C1231 =
        C4811 - (((C3067 * C4691) * cnst0) + (C4692 * cnst651));
    const double C1240 =
        (C4764 - ((C1231 * C4696) * cnst0)) - (C4697 * cnst642);
    const double cnst658 = (C1303 - C4753) * cnst69;
    const double cnst665 =
        ((-(((C3097 * C4691) * cnst0) + ((C3560 * C4725) * cnst37))) * C4725) *
        cnst37;
    const double C1239 = cnst658 - (((C1295 * C4691) * cnst0) + cnst665);
    const double C936 = C1239 + (yAB * C1240);
    gy[0] += 3 * (C936 + (xAB * C1089));
    const double C2002 =
        ((C4774 - ((C4154 * C4699) * cnst0)) - (C4700 * cnst234)) + C4815;
    const double C3951 =
        ((C4790 - ((C4155 * C4699) * cnst0)) - (C4700 * cnst222)) + C4817;
    const double C4760 = (C3951 * C2203) * cnst37;
    const double C1994 = -(((C2002 * C4691) * cnst0) + (C4692 * C4760));
    const double C1772 = C1994 + (zAB * C2109);
    const double cnst691 =
        ((C4785 - ((C4563 * C4699) * cnst0)) - ((C4653 * C4731) * cnst37)) *
        C4731;
    const double cnst698 =
        (((C4626 * C4689) * cnst96) - ((C4398 * C4699) * cnst0)) -
        (cnst691 * cnst37);
    const double C4412 = cnst698 + C4818;
    const double C4074 =
        -(((C3951 * C4696) * cnst0) + ((C4412 * C4729) * cnst37));
    const double C2010 = -(((C2002 * C4696) * cnst0) + (C4697 * C4760));
    const double C2041 =
        -(((C2010 * C4691) * cnst0) + ((C4074 * C4725) * cnst37));
    const double C1724 = C2041 + (zAB * C2087);
    gz[16] += 3 * (C1724 + (yAB * C1772));
    const double C1820 = C2010 + (zAB * C2152);
    gz[8] += 3 * (C1724 + (xAB * C1820));
    const double C4816 = (C2002 - C4760) * cnst69;
    const double C1954 =
        C4816 - (((C2010 * C4696) * cnst0) + ((C4074 * C4729) * cnst37));
    const double C1623 = C1954 + (zAB * C1955);
    gz[6] += 3 * (C1623 + (yAB * C1820));
    const double cnst730 =
        ((-(((C3951 * C4691) * cnst0) + ((C4412 * C4725) * cnst37))) * C4725) *
        cnst37;
    const double C1882 = C4816 - (((C1994 * C4691) * cnst0) + cnst730);
    const double C1572 = C1882 + (zAB * C1883);
    gz[18] += 3 * (C1572 + (xAB * C1772));
    const double C2286 =
        C4799 - (((C2493 * C4699) * cnst0) + (C4700 * cnst454));
    const double C4730 = (C2286 * C2203) * cnst37;
    const double C748 = C4797 - (((C2492 * C4699) * cnst0) + (C4700 * cnst472));
    const double C740 = (C4770 - ((C748 * C4691) * cnst0)) - (C4692 * C4730);
    const double C518 = C740 + (zAB * C855);
    const double cnst755 =
        ((-(((C2907 * C4699) * cnst0) + ((C2997 * C4731) * cnst37))) * C4731) *
        cnst37;
    const double C2747 = C4804 - (((C2761 * C4699) * cnst0) + cnst755);
    const double C2409 =
        -(((C2286 * C4696) * cnst0) + ((C2747 * C4729) * cnst37));
    const double C4771 =
        ((-(((C2475 * C4696) * cnst0) + ((C2743 * C5009) * cnst101))) * C4689) *
        cnst96;
    const double C756 = -(((C748 * C4696) * cnst0) + (C4697 * C4730));
    const double C787 =
        (C4771 - ((C756 * C4691) * cnst0)) - ((C2409 * C4725) * cnst37);
    const double C470 = C787 + (zAB * C833);
    gx[16] += 3 * (C470 + (yAB * C518));
    const double C566 = C756 + (zAB * C898);
    gx[8] += 3 * (C470 + (xAB * C566));
    const double C676 = C4797 - (((C2367 * C4696) * cnst0) + (C4697 * cnst421));
    const double C2732 = -(((C2661 * C4696) * cnst0) + (C4697 * C4749));
    const double cnst794 = (C2732 * C2203) * cnst37;
    const double C2257 =
        C4799 - (((C2368 * C4696) * cnst0) + (C4697 * cnst794));
    const double C4728 = (C2257 * C2203) * cnst37;
    const double C701 = -(((C676 * C4699) * cnst0) + (C4700 * C4728));
    const double C4798 = (C748 - C4730) * cnst69;
    const double C700 =
        C4798 - (((C756 * C4696) * cnst0) + ((C2409 * C4729) * cnst37));
    const double C369 = C700 + (zAB * C701);
    gx[6] += 3 * (C369 + (yAB * C566));
    const double C668 = (C4768 - ((C676 * C4691) * cnst0)) - (C4692 * C4728);
    const double cnst817 =
        ((-(((C2907 * C4696) * cnst0) + ((C2997 * C4729) * cnst37))) * C4729) *
        cnst37;
    const double C2718 = C4804 - (((C2732 * C4696) * cnst0) + cnst817);
    const double cnst827 =
        ((-(((C2257 * C4699) * cnst0) + ((C2718 * C4731) * cnst37))) * C4725) *
        cnst37;
    const double cnst834 =
        ((-(((C2350 * C4699) * cnst0) + ((C2714 * C5010) * cnst101))) * C4689) *
        cnst96;
    const double C724 = (cnst834 - ((C701 * C4691) * cnst0)) - cnst827;
    const double C386 = C724 + (zAB * C668);
    gx[1] += 3 * (C386 + (yAB * C471));
    const double C558 = C701 + (yAB * C898);
    const double C509 = C724 + (yAB * C833);
    gx[5] += 3 * (C509 + (xAB * C558));
    const double C1256 = -(((C1231 * C4699) * cnst0) + (C4700 * cnst642));
    const double C4812 = (C1375 - C4754) * cnst69;
    const double cnst853 =
        ((-(((C3125 * C4691) * cnst0) + ((C3588 * C4725) * cnst37))) * C4725) *
        cnst37;
    const double C1255 = C4812 - (((C1367 * C4691) * cnst0) + cnst853);
    const double C945 = C1255 + (zAB * C1256);
    gy[18] += 3 * (C945 + (xAB * C1145));
    const double cnst865 =
        ((-(((C3740 * C4691) * cnst0) + ((C3830 * C4725) * cnst37))) * C4725) *
        cnst37;
    const double C3491 = C4814 - (((C3477 * C4691) * cnst0) + cnst865);
    const double cnst875 =
        ((-(((C3052 * C4699) * cnst0) + ((C3491 * C4731) * cnst37))) * C4729) *
        cnst37;
    const double cnst882 =
        ((-(((C2220 * C4699) * cnst0) + ((C2641 * C5010) * cnst101))) * C4689) *
        cnst96;
    const double C1287 = (cnst882 - ((C1256 * C4696) * cnst0)) - cnst875;
    const double C970 = C1287 + (zAB * C1240);
    gy[3] += 3 * (C970 + (xAB * C1098));
    const double C1137 = C1460 + (yAB * C1482);
    gy[15] += 3 * ((C1287 + (yAB * C1256)) + (xAB * C1137));
    const double C1716 = C1922 + (yAB * C2072);
    const double cnst892 = (C1930 - C4759) * cnst69;
    const double cnst899 =
        ((-(((C3923 * C4691) * cnst0) + ((C4384 * C4725) * cnst37))) * C4725) *
        cnst37;
    const double C1866 = cnst892 - (((C1922 * C4691) * cnst0) + cnst899);
    const double C1563 = C1866 + (yAB * C1867);
    gz[0] += 3 * (C1563 + (xAB * C1716));
    const double cnst910 =
        ((C4782 - ((C2286 * C4691) * cnst0)) - ((C2747 * C4725) * cnst37)) *
        C4725;
    const double cnst918 =
        ((-(((C2475 * C4691) * cnst0) + ((C2743 * C5007) * cnst101))) * C4689) *
        cnst96;
    const double C628 =
        ((cnst918 - ((C740 * C4691) * cnst0)) - (cnst910 * cnst37)) + C4798;
    const double C318 = C628 + (zAB * C629);
    gx[18] += 3 * (C318 + (xAB * C518));
    const double C462 = C668 + (yAB * C818);
    const double cnst926 = (C676 - C4728) * cnst69;
    const double cnst932 =
        ((C4781 - ((C2257 * C4691) * cnst0)) - ((C2718 * C4725) * cnst37)) *
        C4725;
    const double cnst940 =
        ((-(((C2350 * C4691) * cnst0) + ((C2714 * C5007) * cnst101))) * C4689) *
        cnst96;
    const double C612 =
        ((cnst940 - ((C668 * C4691) * cnst0)) - (cnst932 * cnst37)) + cnst926;
    const double C309 = C612 + (yAB * C613);
    gx[0] += 3 * (C309 + (xAB * C462));
    const double C1327 =
        ((C4771 - ((C1383 * C4696) * cnst0)) - ((C3249 * C4729) * cnst37)) +
        C4812;
    const double C996 = C1327 + (zAB * C1328);
    gy[6] += 3 * (C996 + (yAB * C1193));
    const double C319 = C629 + (zAB * C604);
    const double C596 =
        ((C4764 - ((C604 * C4691) * cnst0)) - (C4692 * cnst512)) +
        ((C2224 - cnst484) * cnst0);
    const double C2208 =
        ((C4775 - ((C2209 * C4691) * cnst0)) - ((C2645 * C4725) * cnst37)) +
        ((C2225 - cnst503) * cnst0);
    const double C652 =
        -(((C596 * C4699) * cnst0) + ((C2208 * C4731) * cnst37));
    const double C70 = (C652 + (zAB * C596)) + (xAB * C319);
    const double C370 = C701 + (zAB * C676);
    const double C112 = C386 + (xAB * C370);
    gx[23] += (1.5 * C70) - (1.5 * C112);
    const double C210 = (C652 + (xAB * C629)) + (xAB * (C629 + (xAB * C855)));
    const double C217 = C509 + (yAB * C510);
    gx[19] += (1.5 * C210) - (1.5 * C217);
    const double C310 = C613 + (yAB * C604);
    const double C644 =
        -(((C596 * C4696) * cnst0) + ((C2208 * C4729) * cnst37));
    const double C63 = (C644 + (yAB * C596)) + (xAB * C310);
    const double C685 = ((C2367 - cnst421) * cnst0) -
                        (((C676 * C4696) * cnst0) + (C4697 * C4728));
    const double C361 = C685 + (yAB * C676);
    const double C2382 =
        ((C2368 - cnst794) * cnst0) -
        (((C2257 * C4696) * cnst0) + ((C2718 * C4729) * cnst37));
    const double C2433 =
        ((C2585 - cnst305) * cnst0) -
        (((C2350 * C4696) * cnst0) + ((C2714 * C5009) * cnst101));
    const double C4769 = (C2433 * C4689) * cnst96;
    const double C378 =
        ((C4769 - ((C685 * C4691) * cnst0)) - ((C2382 * C4725) * cnst37)) +
        (yAB * C668);
    const double C105 = C378 + (xAB * C361);
    gx[20] += (1.5 * C63) - (1.5 * C105);
    const double C168 = (C644 + (xAB * C613)) + (xAB * (C613 + (xAB * C818)));
    const double C175 = C378 + (yAB * C462);
    gx[4] += (1.5 * C168) - (1.5 * C175);
    const double C77 = C343 + (yAB * C319);
    const double C732 =
        -(((C685 * C4699) * cnst0) + ((C2382 * C4731) * cnst37));
    const double C119 = (C732 + (zAB * C685)) + (yAB * C370);
    gx[21] += (1.5 * C77) - (1.5 * C119);
    const double C252 = (C660 + (xAB * C833)) + (xAB * (C833 + (xAB * C898)));
    const double C259 = (C732 + (yAB * C701)) + (yAB * C558);
    gx[9] += (1.5 * C252) - (1.5 * C259);
    const double C997 = C1328 + (zAB * C1303);
    const double C1312 =
        ((C4768 - ((C1303 * C4696) * cnst0)) - (C4697 * C4753)) +
        ((C3207 - cnst567) * cnst0);
    const double C3222 =
        ((C4781 - ((C3097 * C4696) * cnst0)) - ((C3560 * C4729) * cnst37)) +
        ((C3208 - cnst584) * cnst0);
    const double C1359 =
        -(((C1312 * C4699) * cnst0) + ((C3222 * C4731) * cnst37));
    const double C121 = (C1359 + (zAB * C1312)) + (yAB * C997);
    const double C946 = C1256 + (zAB * C1231);
    const double C79 = C970 + (yAB * C946);
    gy[21] += (1.5 * C79) - (1.5 * C121);
    const double C261 = (C1359 + (yAB * C1328)) + (yAB * C1185);
    const double C254 =
        (C1287 + (xAB * C1460)) + (xAB * (C1460 + (xAB * C1525)));
    gy[9] += (1.5 * C254) - (1.5 * C261);
    const double C988 = C1312 + (yAB * C1303);
    const double C1005 = (yAB * C1295) - (((C1312 * C4691) * cnst0) +
                                          ((C3222 * C4725) * cnst37));
    const double C107 = C1005 + (xAB * C988);
    const double C937 = C1240 + (yAB * C1231);
    const double C1223 = ((C3067 - cnst651) * cnst0) -
                         (((C1231 * C4691) * cnst0) + (C4692 * cnst642));
    const double C3053 =
        ((C3068 - cnst638) * cnst0) -
        (((C3052 * C4691) * cnst0) + ((C3491 * C4725) * cnst37));
    const double C2201 =
        ((C2236 - cnst388) * cnst0) -
        (((C2220 * C4691) * cnst0) + ((C2641 * C5007) * cnst101));
    const double C4763 = (C2201 * C4689) * cnst96;
    const double C1271 =
        (C4763 - ((C1223 * C4696) * cnst0)) - ((C3053 * C4729) * cnst37);
    const double C65 = (C1271 + (yAB * C1223)) + (xAB * C937);
    gy[20] += (1.5 * C65) - (1.5 * C107);
    const double C177 = C1005 + (yAB * C1089);
    const double C170 =
        (C1271 + (xAB * C1240)) + (xAB * (C1240 + (xAB * C1445)));
    gy[4] += (1.5 * C170) - (1.5 * C177);
    const double C114 = C1013 + (xAB * C997);
    const double C1279 =
        -(((C1223 * C4699) * cnst0) + ((C3053 * C4731) * cnst37));
    const double C72 = (C1279 + (zAB * C1223)) + (xAB * C946);
    gy[23] += (1.5 * C72) - (1.5 * C114);
    const double C219 = C1136 + (yAB * C1137);
    const double C212 =
        (C1279 + (xAB * C1256)) + (xAB * (C1256 + (xAB * C1482)));
    gy[19] += (1.5 * C212) - (1.5 * C219);
    const double C1573 = C1883 + (zAB * C1858);
    const double C81 = C1597 + (yAB * C1573);
    const double C1624 = C1955 + (zAB * C1930);
    const double C1939 = ((C4032 - cnst201) * cnst0) -
                         (((C1930 * C4696) * cnst0) + (C4697 * C4759));
    const double C4047 =
        ((C4033 - cnst254) * cnst0) -
        (((C3923 * C4696) * cnst0) + ((C4384 * C4729) * cnst37));
    const double C1986 =
        (C4769 - ((C1939 * C4699) * cnst0)) - ((C4047 * C4731) * cnst37);
    const double C123 = (C1986 + (zAB * C1939)) + (yAB * C1624);
    gz[21] += (1.5 * C81) - (1.5 * C123);
    const double C256 =
        (C1914 + (xAB * C2087)) + (xAB * (C2087 + (xAB * C2152)));
    const double C263 = (C1986 + (yAB * C1955)) + (yAB * C1812);
    gz[9] += (1.5 * C256) - (1.5 * C263);
    const double C1615 = C1939 + (yAB * C1930);
    const double C1632 = (yAB * C1922) - (((C1939 * C4691) * cnst0) +
                                          ((C4047 * C4725) * cnst37));
    const double C109 = C1632 + (xAB * C1615);
    const double C1564 = C1867 + (yAB * C1858);
    const double C1850 = ((C3893 - cnst329) * cnst0) -
                         (((C1858 * C4691) * cnst0) + (C4692 * cnst345));
    const double C3879 =
        ((C3894 - cnst341) * cnst0) -
        (((C3878 * C4691) * cnst0) + ((C4316 * C4725) * cnst37));
    const double C1898 =
        -(((C1850 * C4696) * cnst0) + ((C3879 * C4729) * cnst37));
    const double C67 = (C1898 + (yAB * C1850)) + (xAB * C1564);
    gz[20] += (1.5 * C67) - (1.5 * C109);
    const double C179 = C1632 + (yAB * C1716);
    const double C172 =
        (C1898 + (xAB * C1867)) + (xAB * (C1867 + (xAB * C2072)));
    gz[4] += (1.5 * C172) - (1.5 * C179);
    const double C116 = C1640 + (xAB * C1624);
    const double C1906 =
        (C4763 - ((C1850 * C4699) * cnst0)) - ((C3879 * C4731) * cnst37);
    const double C74 = (C1906 + (zAB * C1850)) + (xAB * C1573);
    gz[23] += (1.5 * C74) - (1.5 * C116);
    const double C221 = C1763 + (yAB * C1764);
    const double C214 =
        (C1906 + (xAB * C1883)) + (xAB * (C1883 + (xAB * C2109)));
    gz[19] += (1.5 * C214) - (1.5 * C221);
    const double cnst1226 = std::sqrt(3);
    const double C772 = ((C2492 - cnst472) * cnst0) -
                        (((C748 * C4699) * cnst0) + (C4700 * C4730));
    const double C421 = C772 + (zAB * C748);
    const double C2520 =
        ((C2493 - cnst454) * cnst0) -
        (((C2286 * C4699) * cnst0) + ((C2747 * C4731) * cnst37));
    const double C2558 =
        ((C2614 - cnst161) * cnst0) -
        (((C2475 * C4699) * cnst0) + ((C2743 * C5010) * cnst101));
    const double C4772 = (C2558 * C4689) * cnst96;
    const double C437 =
        ((C4772 - ((C772 * C4691) * cnst0)) - ((C2520 * C4725) * cnst37)) +
        (zAB * C740);
    const double cnst1256 = 0.5 * cnst1226;
    gx[13] += (cnst1226 * (C437 + (xAB * C421))) -
              ((cnst1256 * C112) + (cnst1256 * C70));
    gx[17] += (cnst1226 * (C437 + (zAB * C518))) -
              ((cnst1256 * C217) + (cnst1256 * C210));
    const double C412 = C756 + (yAB * C748);
    gx[10] += (cnst1226 * ((C787 + (yAB * C740)) + (xAB * C412))) -
              ((cnst1256 * C105) + (cnst1256 * C63));
    gx[2] += (cnst1226 * (C470 + (zAB * C471))) -
             ((cnst1256 * C175) + (cnst1256 * C168));
    const double C445 =
        (zAB * C756) - (((C772 * C4696) * cnst0) + ((C2520 * C4729) * cnst37));
    gx[11] += (cnst1226 * (C445 + (yAB * C421))) -
              ((cnst1256 * C119) + (cnst1256 * C77));
    gx[7] += (cnst1226 * (C445 + (zAB * C566))) -
             ((cnst1256 * C259) + (cnst1256 * C252));
    const double C1399 = ((C3329 - cnst65) * cnst0) -
                         (((C1375 * C4699) * cnst0) + (C4700 * C4754));
    const double C1048 = C1399 + (zAB * C1375);
    const double C3357 =
        ((C3330 - cnst89) * cnst0) -
        (((C3125 * C4699) * cnst0) + ((C3588 * C4731) * cnst37));
    const double C1072 =
        ((C4772 - ((C1399 * C4696) * cnst0)) - ((C3357 * C4729) * cnst37)) +
        (zAB * C1383);
    gy[11] += (cnst1226 * (C1072 + (yAB * C1048))) -
              ((cnst1256 * C121) + (cnst1256 * C79));
    gy[7] += (cnst1226 * (C1072 + (zAB * C1193))) -
             ((cnst1256 * C261) + (cnst1256 * C254));
    const double C1039 = C1383 + (yAB * C1375);
    gy[10] += (cnst1226 * ((C1414 + (yAB * C1367)) + (xAB * C1039))) -
              ((cnst1256 * C107) + (cnst1256 * C65));
    gy[2] += (cnst1226 * (C1097 + (zAB * C1098))) -
             ((cnst1256 * C177) + (cnst1256 * C170));
    const double C1064 = (zAB * C1367) - (((C1399 * C4691) * cnst0) +
                                          ((C3357 * C4725) * cnst37));
    gy[13] += (cnst1226 * (C1064 + (xAB * C1048))) -
              ((cnst1256 * C114) + (cnst1256 * C72));
    gy[17] += (cnst1226 * (C1064 + (zAB * C1145))) -
              ((cnst1256 * C219) + (cnst1256 * C212));
    const double C2026 =
        ((C4770 - ((C2002 * C4699) * cnst0)) - (C4700 * C4760)) +
        ((C4154 - cnst234) * cnst0);
    const double C1675 = C2026 + (zAB * C2002);
    const double C4182 =
        ((C4782 - ((C3951 * C4699) * cnst0)) - ((C4412 * C4731) * cnst37)) +
        ((C4155 - cnst222) * cnst0);
    const double C1699 = (zAB * C2010) - (((C2026 * C4696) * cnst0) +
                                          ((C4182 * C4729) * cnst37));
    gz[11] += (cnst1226 * (C1699 + (yAB * C1675))) -
              ((cnst1256 * C123) + (cnst1256 * C81));
    gz[7] += (cnst1226 * (C1699 + (zAB * C1820))) -
             ((cnst1256 * C263) + (cnst1256 * C256));
    const double C1666 = C2010 + (yAB * C2002);
    gz[10] += (cnst1226 * ((C2041 + (yAB * C1994)) + (xAB * C1666))) -
              ((cnst1256 * C109) + (cnst1256 * C67));
    gz[2] += (cnst1226 * (C1724 + (zAB * C1725))) -
             ((cnst1256 * C179) + (cnst1256 * C172));
    const double C1691 = (zAB * C1994) - (((C2026 * C4691) * cnst0) +
                                          ((C4182 * C4725) * cnst37));
    gz[13] += (cnst1226 * (C1691 + (xAB * C1675))) -
              ((cnst1256 * C116) + (cnst1256 * C74));
    gz[17] += (cnst1226 * (C1691 + (zAB * C1772))) -
              ((cnst1256 * C221) + (cnst1256 * C214));
    const double C1311 =
        ((C4769 - ((C1312 * C4696) * cnst0)) - ((C3222 * C4729) * cnst37)) +
        (3 * cnst658);
    const double C93 = (C1311 + (yAB * C1312)) + (yAB * C988);
    const double C86 =
        (C1239 + (xAB * C1295)) + (xAB * (C1295 + (xAB * C1303)));
    const double C51 = C936 + (yAB * C937);
    const double C1222 =
        ((3 * (C1231 - cnst642)) * cnst69) -
        (((C1223 * C4691) * cnst0) + ((C3053 * C4725) * cnst37));
    const double C44 =
        (C1222 + (xAB * C1223)) + (xAB * (C1223 + (xAB * C1231)));
    gy[24] += (((0.75 * C44) - (0.75 * C51)) - (0.75 * C86)) + (0.75 * C93);
    const double C1938 = (3 * cnst892) - (((C1939 * C4696) * cnst0) +
                                          ((C4047 * C4729) * cnst37));
    const double C95 = (C1938 + (yAB * C1939)) + (yAB * C1615);
    const double C88 =
        (C1866 + (xAB * C1922)) + (xAB * (C1922 + (xAB * C1930)));
    const double C53 = C1563 + (yAB * C1564);
    const double C1849 =
        ((3 * (C1858 - cnst345)) * cnst69) -
        (((C1850 * C4691) * cnst0) + ((C3879 * C4725) * cnst37));
    const double C46 =
        (C1849 + (xAB * C1850)) + (xAB * (C1850 + (xAB * C1858)));
    gz[24] += (((0.75 * C46) - (0.75 * C53)) - (0.75 * C88)) + (0.75 * C95);
    const double C684 =
        (3 * cnst926) - (((C685 * C4696) * cnst0) + ((C2382 * C4729) * cnst37));
    const double C91 = (C684 + (yAB * C685)) + (yAB * C361);
    const double C84 = (C612 + (xAB * C668)) + (xAB * (C668 + (xAB * C676)));
    const double C49 = C309 + (yAB * C310);
    const double C595 =
        ((C4763 - ((C596 * C4691) * cnst0)) - ((C2208 * C4725) * cnst37)) +
        ((3 * (C604 - cnst512)) * cnst69);
    const double C40 = (C595 + (xAB * C596)) + (xAB * (C596 + (xAB * C604)));
    gx[24] += (((0.75 * C40) - (0.75 * C49)) - (0.75 * C84)) + (0.75 * C91);
    const double C135 = (C1327 + (yAB * C1383)) + (yAB * C1039);
    const double C128 =
        (C1255 + (xAB * C1367)) + (xAB * (C1367 + (xAB * C1375)));
    const double cnst1507 = 0.25 * cnst1226;
    const double cnst1508 = cnst1507 * C93;
    const double cnst1509 = cnst1507 * C86;
    const double cnst1510 = cnst1507 * C51;
    const double cnst1511 = cnst1507 * C44;
    gy[14] +=
        ((((cnst1510 - cnst1511) - cnst1509) + cnst1508) + (cnst1256 * C128)) -
        (cnst1256 * C135);
    const double C100 = C996 + (zAB * C997);
    const double C58 = C945 + (zAB * C946);
    gy[22] +=
        ((((cnst1256 * C58) - (cnst1510 + cnst1511)) + cnst1509) + cnst1508) -
        (cnst1256 * C100);
    const double C137 = (C1954 + (yAB * C2010)) + (yAB * C1666);
    const double C130 =
        (C1882 + (xAB * C1994)) + (xAB * (C1994 + (xAB * C2002)));
    const double cnst1531 = cnst1507 * C95;
    const double cnst1532 = cnst1507 * C88;
    const double cnst1533 = cnst1507 * C53;
    const double cnst1534 = cnst1507 * C46;
    gz[14] +=
        ((((cnst1533 - cnst1534) - cnst1532) + cnst1531) + (cnst1256 * C130)) -
        (cnst1256 * C137);
    const double C102 = C1623 + (zAB * C1624);
    const double C60 = C1572 + (zAB * C1573);
    gz[22] +=
        ((((cnst1256 * C60) - (cnst1533 + cnst1534)) + cnst1532) + cnst1531) -
        (cnst1256 * C102);
    const double C133 = (C700 + (yAB * C756)) + (yAB * C412);
    const double C126 = (C628 + (xAB * C740)) + (xAB * (C740 + (xAB * C748)));
    const double cnst1554 = cnst1507 * C91;
    const double cnst1555 = cnst1507 * C84;
    const double cnst1556 = cnst1507 * C49;
    const double cnst1557 = cnst1507 * C40;
    gx[14] +=
        ((((cnst1556 - cnst1557) - cnst1555) + cnst1554) + (cnst1256 * C126)) -
        (cnst1256 * C133);
    const double C98 = C369 + (zAB * C370);
    const double C56 = C318 + (zAB * C319);
    gx[22] +=
        ((((cnst1256 * C56) - (cnst1556 + cnst1557)) + cnst1555) + cnst1554) -
        (cnst1256 * C98);
    const double C1047 = ((3 * C4812) - (((C1399 * C4699) * cnst0) +
                                         ((C3357 * C4731) * cnst37))) +
                         (zAB * C1399);
    const double cnst1589 =
        ((((0.25 * C44) + (0.25 * C51)) - (0.5 * C58)) + (0.25 * C86)) +
        (0.25 * C93);
    gy[12] += (((cnst1589 - (0.5 * C100)) - (0.5 * C128)) - (0.5 * C135)) +
              (C1047 + (zAB * C1048));
    const double C2025 =
        ((C4772 - ((C2026 * C4699) * cnst0)) - ((C4182 * C4731) * cnst37)) +
        (3 * C4816);
    const double cnst1613 =
        ((((0.25 * C46) + (0.25 * C53)) - (0.5 * C60)) + (0.25 * C88)) +
        (0.25 * C95);
    gz[12] += (((cnst1613 - (0.5 * C102)) - (0.5 * C130)) - (0.5 * C137)) +
              ((C2025 + (zAB * C2026)) + (zAB * C1675));
    const double C420 = ((3 * C4798) - (((C772 * C4699) * cnst0) +
                                        ((C2520 * C4731) * cnst37))) +
                        (zAB * C772);
    const double cnst1636 =
        ((((0.25 * C40) + (0.25 * C49)) - (0.5 * C56)) + (0.25 * C84)) +
        (0.25 * C91);
    gx[12] += (((cnst1636 - (0.5 * C98)) - (0.5 * C126)) - (0.5 * C133)) +
              (C420 + (zAB * C421));
}
