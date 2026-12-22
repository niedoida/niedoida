/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2210_4(const double ae,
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
    const double xAB = xA - xB;
    const double zAB = zA - zB;
    const double q = ce + de;
    const double cnst0 = 1 / (2 * q);
    const double p = ae + be;
    const double cnst1 = 1 / p;
    const double C87360 = be * xAB;
    const double C87608 = p * q;
    const double C87609 = p + q;
    const double cnst2 = 1 / (C87608 * (std::sqrt(C87609)));
    const double C91982 = std::pow(Pi, 2.5);
    const double C92045 = 4 * C91982;
    const double cnst3 = 1 / q;
    const double yCD = yC - yD;
    const double C91977 = bs[0];
    const double C91978 = ce * de;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double kcd = std::exp(
        (-((C91978 * cnst3) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double yAB = yA - yB;
    const double cnst16 =
        -(((ae * be) * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst16);
    const double C92109 = kcd * (kab * C91978);
    const double C92154 = C91977 * C92109;
    const double cnst19 = 1 / (q * C87609);
    const double C91969 =
        (((ae * yA) + (be * yB)) * cnst1) - (((ce * yC) + (de * yD)) * cnst3);
    const double C91979 = bs[1];
    const double C91961 = C87608 * de;
    const double C92110 = kcd * (kab * C91961);
    const double C92155 = C91979 * C92110;
    const double C89132 =
        ((((yCD * C92154) * cnst3) + ((C91969 * C92155) * cnst19)) * C92045) *
        cnst2;
    const double C91964 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst3);
    const double cnst38 = 1 / (C87609 * p);
    const double C92156 = C91979 * C92109;
    const double C91984 = bs[2];
    const double C92157 = C91984 * C92110;
    const double C89133 =
        ((((yCD * C92156) * cnst3) + ((C91969 * C92157) * cnst19)) * C92045) *
        cnst2;
    const double C92061 = (C89133 * C87608) * cnst38;
    const double C84689 = -(((C89132 * C87360) * cnst1) + (C91964 * C92061));
    const double C87493 = C84689 * cnst0;
    const double C87363 = be * yAB;
    const double cnst47 = 2 * ((C91982 * kab) * kcd);
    const double C92228 = (cnst47 * C91977) * cnst2;
    const double cnst51 = 1 / C87609;
    const double C87671 = (cnst47 * C91979) * cnst2;
    const double C92738 = (C87671 * q) * cnst51;
    const double C92283 = -(((C92228 * C87363) * cnst1) + (C91969 * C92738));
    const double C88407 = (cnst47 * C91984) * cnst2;
    const double C92743 = (C88407 * q) * cnst51;
    const double C87807 = -(((C87671 * C87363) * cnst1) + (C91969 * C92743));
    const double cnst63 = (C87807 * q) * cnst51;
    const double cnst67 =
        ((-(((C92283 * C87360) * cnst1) + (C91964 * cnst63))) * de) * cnst3;
    const double C87409 = C87363 + (de * yCD);
    const double cnst69 = 1 / (C87609 * C87608);
    const double C92089 = (C87671 * C91961) * cnst69;
    const double C85147 =
        (C92089 - ((C89132 * C87363) * cnst1)) - (C91969 * C92061);
    const double C92160 = C91984 * C92109;
    const double C91988 = bs[3];
    const double C92161 = C91988 * C92110;
    const double C89837 =
        ((((yCD * C92160) * cnst3) + ((C91969 * C92161) * cnst19)) * C92045) *
        cnst2;
    const double C92067 = (C89837 * C87608) * cnst38;
    const double C92107 = (C88407 * C91961) * cnst69;
    const double C89281 =
        (C92107 - ((C89133 * C87363) * cnst1)) - (C91969 * C92067);
    const double cnst86 = (C89281 * C87608) * cnst38;
    const double C84811 = -(((C85147 * C87360) * cnst1) + (C91964 * cnst86));
    const double C87453 = C84811 * cnst3;
    const double C91965 = 2 * p;
    const double cnst92 = 1 / C91965;
    const double C92169 = (C89132 - C92061) * cnst92;
    const double C92092 = (C87807 * C91961) * cnst69;
    const double C85103 =
        ((C92092 - ((C85147 * C87363) * cnst1)) - (C91969 * cnst86)) + C92169;
    const double C92174 = (C89133 - C92067) * cnst92;
    const double C92162 = C91988 * C92109;
    const double C91989 = bs[4];
    const double C92163 = C91989 * C92110;
    const double C90225 =
        ((((yCD * C92162) * cnst3) + ((C91969 * C92163) * cnst19)) * C92045) *
        cnst2;
    const double C92071 = (C90225 * C87608) * cnst38;
    const double C88780 = (cnst47 * C91988) * cnst2;
    const double C92118 = (C88780 * C91961) * cnst69;
    const double C89908 =
        (C92118 - ((C89837 * C87363) * cnst1)) - (C91969 * C92071);
    const double cnst112 = (C89908 * C87608) * cnst38;
    const double C92748 = (C88780 * q) * cnst51;
    const double C89903 = -(((C88407 * C87363) * cnst1) + (C91969 * C92748));
    const double cnst123 =
        (((C89903 * C91961) * cnst69) - ((C89281 * C87363) * cnst1)) -
        (C91969 * cnst112);
    const double C89238 = cnst123 + C92174;
    const double C92062 = (C89238 * C87608) * cnst38;
    const double C84794 = -(((C85103 * C87360) * cnst1) + (C91964 * C92062));
    const double C87468 = C84794 * p;
    const double C81045 =
        ((cnst67 - (C87409 * C87453)) + C87493) - (C87468 * cnst3);
    const double C87368 = be * zAB;
    const double C91971 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst3);
    const double C85572 = -(((C89132 * C87368) * cnst1) + (C91971 * C92061));
    const double C89381 = -(((C89133 * C87368) * cnst1) + (C91971 * C92067));
    const double cnst145 = (C89381 * C87608) * cnst38;
    const double C84902 = -(((C85572 * C87360) * cnst1) + (C91964 * cnst145));
    const double C92338 = -(((C92228 * C87368) * cnst1) + (C91971 * C92738));
    const double C87910 = -(((C87671 * C87368) * cnst1) + (C91971 * C92743));
    const double cnst160 = (C87910 * q) * cnst51;
    const double C84610 = -(((C92338 * C87363) * cnst1) + (C91969 * cnst160));
    const double C92737 = C91964 * q;
    const double C90107 = -(((C88407 * C87368) * cnst1) + (C91971 * C92748));
    const double cnst172 = (C90107 * q) * cnst51;
    const double C87968 = -(((C87910 * C87363) * cnst1) + (C91969 * cnst172));
    const double cnst179 =
        ((-(((C84610 * C87360) * cnst1) + ((C87968 * C92737) * cnst51))) * de) *
        cnst3;
    const double C92016 = C91964 * C87608;
    const double C90016 = -(((C89837 * C87368) * cnst1) + (C91971 * C92071));
    const double cnst185 = (C90016 * C87608) * cnst38;
    const double C92134 = (C90107 * C91961) * cnst69;
    const double cnst191 =
        (((C92134 - ((C89381 * C87363) * cnst1)) - (C91969 * cnst185)) *
         C92016) *
        cnst38;
    const double C92096 = (C87910 * C91961) * cnst69;
    const double C85328 =
        (C92096 - ((C85572 * C87363) * cnst1)) - (C91969 * cnst145);
    const double C85060 = -(((C85328 * C87360) * cnst1) + cnst191);
    const double C87466 = C85060 * cnst3;
    const double C92176 = (C89837 - C92071) * cnst92;
    const double C92165 = C91989 * C92109;
    const double C91991 = bs[5];
    const double C92166 = C91991 * C92110;
    const double C90396 =
        ((((yCD * C92165) * cnst3) + ((C91969 * C92166) * cnst19)) * C92045) *
        cnst2;
    const double C92072 = (C90396 * C87608) * cnst38;
    const double C88939 = (cnst47 * C91989) * cnst2;
    const double C92121 = (C88939 * C91961) * cnst69;
    const double C90281 =
        (C92121 - ((C90225 * C87363) * cnst1)) - (C91969 * C92072);
    const double cnst216 = (C90281 * C87608) * cnst38;
    const double C92749 = (C88939 * q) * cnst51;
    const double C90276 = -(((C88780 * C87363) * cnst1) + (C91969 * C92749));
    const double cnst227 =
        (((C90276 * C91961) * cnst69) - ((C89908 * C87363) * cnst1)) -
        (C91969 * cnst216);
    const double C89922 = cnst227 + C92176;
    const double C92068 = (C89922 * C87608) * cnst38;
    const double cnst231 =
        ((-(((C89238 * C87368) * cnst1) + (C91971 * C92068))) * C92016) *
        cnst38;
    const double C85178 = -(((C85103 * C87368) * cnst1) + (C91971 * C92062));
    const double C85163 = -(((C85178 * C87360) * cnst1) + cnst231);
    const double C87470 = C85163 * p;
    const double C81104 =
        ((cnst179 - (C87409 * C87466)) + (C84902 * cnst0)) - (C87470 * cnst3);
    const double C80010 = C81104 + (zAB * C81045);
    const double C89089 = -(((C89133 * C87360) * cnst1) + (C91964 * C92067));
    const double cnst248 = (C89089 * C87608) * cnst38;
    const double C84674 =
        C92169 - (((C84689 * C87360) * cnst1) + (C91964 * cnst248));
    const double C87455 = C84674 * cnst0;
    const double C92759 = (C92228 - C92738) * cnst92;
    const double C92221 = -(((C92228 * C87360) * cnst1) + (C91964 * C92738));
    const double C87655 = -(((C87671 * C87360) * cnst1) + (C91964 * C92743));
    const double cnst262 = (C87655 * q) * cnst51;
    const double C83299 =
        C92759 - (((C92221 * C87360) * cnst1) + (C91964 * cnst262));
    const double C92761 = (C87671 - C92743) * cnst92;
    const double C88392 = -(((C88407 * C87360) * cnst1) + (C91964 * C92748));
    const double cnst274 = (C88392 * q) * cnst51;
    const double C87625 =
        C92761 - (((C87655 * C87360) * cnst1) + (C91964 * cnst274));
    const double cnst278 = (C87625 * q) * cnst51;
    const double cnst282 =
        ((-(((C83299 * C87363) * cnst1) + (C91969 * cnst278))) * de) * cnst3;
    const double C89851 = -(((C89837 * C87360) * cnst1) + (C91964 * C92071));
    const double cnst290 = (C89851 * C87608) * cnst38;
    const double C89090 =
        C92174 - (((C89089 * C87360) * cnst1) + (C91964 * cnst290));
    const double cnst294 = (C89090 * C87608) * cnst38;
    const double C92085 = (C87625 * C91961) * cnst69;
    const double C84734 =
        (C92085 - ((C84674 * C87363) * cnst1)) - (C91969 * cnst294);
    const double cnst299 = C84734 * cnst3;
    const double cnst303 = (C85103 - C92062) * cnst92;
    const double C89252 = -(((C89238 * C87360) * cnst1) + (C91964 * C92068));
    const double C84795 =
        cnst303 - (((C84794 * C87360) * cnst1) + ((C89252 * C92016) * cnst38));
    const double C87501 = (C84795 * p) * cnst3;
    const double C80443 = ((cnst282 - (C87409 * cnst299)) + C87455) - C87501;
    const double C84779 = -(((C84674 * C87368) * cnst1) + (C91971 * cnst294));
    const double cnst318 = C84779 * cnst0;
    const double C83516 = -(((C83299 * C87368) * cnst1) + (C91971 * cnst278));
    const double C92740 = C91969 * q;
    const double C92763 = (C88407 - C92748) * cnst92;
    const double C88764 = -(((C88780 * C87360) * cnst1) + (C91964 * C92749));
    const double cnst334 = (C88764 * q) * cnst51;
    const double C88376 =
        C92763 - (((C88392 * C87360) * cnst1) + (C91964 * cnst334));
    const double cnst338 = (C88376 * q) * cnst51;
    const double C89320 = -(((C87625 * C87368) * cnst1) + (C91971 * cnst338));
    const double cnst345 =
        ((-(((C83516 * C87363) * cnst1) + ((C89320 * C92740) * cnst51))) * de) *
        cnst3;
    const double C92022 = C91969 * C87608;
    const double C90239 = -(((C90225 * C87360) * cnst1) + (C91964 * C92072));
    const double cnst355 = (C90239 * C87608) * cnst38;
    const double C89865 =
        C92176 - (((C89851 * C87360) * cnst1) + (C91964 * cnst355));
    const double cnst359 = (C89865 * C87608) * cnst38;
    const double cnst363 =
        ((-(((C89090 * C87368) * cnst1) + (C91971 * cnst359))) * C92022) *
        cnst38;
    const double C84870 =
        (((C89320 * C91961) * cnst69) - ((C84779 * C87363) * cnst1)) - cnst363;
    const double C92023 = C91971 * C87608;
    const double cnst373 = (C89238 - C92068) * cnst92;
    const double C92177 = (C90225 - C92072) * cnst92;
    const double C92167 = C91991 * C92109;
    const double C92168 = (bs[6]) * C92110;
    const double C90486 =
        ((((yCD * C92167) * cnst3) + ((C91969 * C92168) * cnst19)) * C92045) *
        cnst2;
    const double C89037 = (cnst47 * C91991) * cnst2;
    const double C92123 = (C89037 * C91961) * cnst69;
    const double cnst386 = ((C92123 - ((C90396 * C87363) * cnst1)) -
                            ((C90486 * C92022) * cnst38)) *
                           C92022;
    const double C90433 =
        -(((C88939 * C87363) * cnst1) + ((C89037 * C92740) * cnst51));
    const double cnst398 =
        (((C90433 * C91961) * cnst69) - ((C90281 * C87363) * cnst1)) -
        (cnst386 * cnst38);
    const double C90295 = cnst398 + C92177;
    const double cnst404 =
        (-(((C89922 * C87360) * cnst1) + ((C90295 * C92016) * cnst38))) *
        C92016;
    const double cnst410 =
        ((cnst373 - (((C89252 * C87360) * cnst1) + (cnst404 * cnst38))) *
         C92023) *
        cnst38;
    const double C87457 = (-(((C84795 * C87368) * cnst1) + cnst410)) * p;
    const double C87508 = C87457 * cnst3;
    const double C80578 =
        ((cnst345 - ((C84870 * C87409) * cnst3)) + cnst318) - C87508;
    const double C79627 = C80578 + (zAB * C80443);
    gy[10] += 3 * (C79627 + (xAB * C80010));
    const double cnst419 =
        ((-(((C92338 * C87360) * cnst1) + (C91964 * cnst160))) * de) * cnst3;
    const double C87460 = C84902 * cnst3;
    const double C87494 = C85060 * p;
    const double C81156 = (cnst419 - (C87409 * C87460)) - (C87494 * cnst3);
    const double C80127 = C81104 + (yAB * C81156);
    const double cnst426 = (C83516 * de) * cnst3;
    const double cnst427 = C84779 * cnst3;
    const double C87458 = C84870 * p;
    const double C87504 = C87458 * cnst3;
    const double C80491 = (cnst426 - (C87409 * cnst427)) - C87504;
    gy[46] += 3 * ((C80578 + (yAB * C80491)) + (xAB * C80127));
    const double C87492 = C85147 * cnst0;
    const double C87408 = C87360 + (de * xCD);
    const double C87498 = p * cnst299;
    const double C81030 = (C87492 - (C87408 * C87453)) - C87498;
    const double C81089 = ((C85328 * cnst0) - (C87408 * C87466)) - C87504;
    const double C80001 = C81089 + (zAB * C81030);
    const double C87467 = C85103 * cnst0;
    const double cnst438 = C84794 * cnst3;
    const double C80594 = (C87467 - (C87408 * cnst438)) - C87501;
    const double cnst442 = C85178 * cnst0;
    const double C80762 = (cnst442 - ((C85163 * C87408) * cnst3)) - C87508;
    const double C79748 = C80762 + (zAB * C80594);
    gy[3] += 3 * (C79748 + (yAB * C80001));
    const double C81270 = -(((C85328 * C87408) + C87494) * cnst3);
    const double C80691 = -(((C85178 * C87408) + C87470) * cnst3);
    const double C80262 = C80691 + (yAB * C81270);
    const double C80117 = C80762 + (yAB * C81089);
    gy[15] += 3 * (C80117 + (xAB * C80262));
    const double C87410 = C87368 + (de * zCD);
    const double C90577 =
        ((((zCD * C92154) * cnst3) + ((C91971 * C92155) * cnst19)) * C92045) *
        cnst2;
    const double C90578 =
        ((((zCD * C92156) * cnst3) + ((C91971 * C92157) * cnst19)) * C92045) *
        cnst2;
    const double C92074 = (C90578 * C87608) * cnst38;
    const double C86505 = -(((C90577 * C87363) * cnst1) + (C91969 * C92074));
    const double C91279 =
        ((((zCD * C92160) * cnst3) + ((C91971 * C92161) * cnst19)) * C92045) *
        cnst2;
    const double C92079 = (C91279 * C87608) * cnst38;
    const double C90725 = -(((C90578 * C87363) * cnst1) + (C91969 * C92079));
    const double cnst484 = (C90725 * C87608) * cnst38;
    const double C86169 = -(((C86505 * C87360) * cnst1) + (C91964 * cnst484));
    const double C87529 = C86169 * cnst3;
    const double C90825 =
        (C92107 - ((C90578 * C87368) * cnst1)) - (C91971 * C92079);
    const double C91664 =
        ((((zCD * C92162) * cnst3) + ((C91971 * C92163) * cnst19)) * C92045) *
        cnst2;
    const double C92082 = (C91664 * C87608) * cnst38;
    const double C91457 =
        (C92118 - ((C91279 * C87368) * cnst1)) - (C91971 * C92082);
    const double cnst506 = (C91457 * C87608) * cnst38;
    const double cnst510 =
        ((-(((C90825 * C87363) * cnst1) + (C91969 * cnst506))) * C92016) *
        cnst38;
    const double C86930 =
        (C92089 - ((C90577 * C87368) * cnst1)) - (C91971 * C92074);
    const double cnst518 = (C90825 * C87608) * cnst38;
    const double C86686 = -(((C86930 * C87363) * cnst1) + (C91969 * cnst518));
    const double C86418 = -(((C86686 * C87360) * cnst1) + cnst510);
    const double C87570 = C86418 * p;
    const double C82941 = (cnst67 - (C87410 * C87529)) - (C87570 * cnst3);
    const double C87542 = C86418 * cnst3;
    const double C92183 = (C90578 - C92079) * cnst92;
    const double C90783 =
        ((C92134 - ((C90825 * C87368) * cnst1)) - (C91971 * cnst506)) + C92183;
    const double C92185 = (C91279 - C92082) * cnst92;
    const double C91835 =
        ((((zCD * C92165) * cnst3) + ((C91971 * C92166) * cnst19)) * C92045) *
        cnst2;
    const double C92083 = (C91835 * C87608) * cnst38;
    const double C91774 =
        (C92121 - ((C91664 * C87368) * cnst1)) - (C91971 * C92083);
    const double cnst548 = (C91774 * C87608) * cnst38;
    const double C91768 = -(((C88780 * C87368) * cnst1) + (C91971 * C92749));
    const double cnst559 =
        (((C91768 * C91961) * cnst69) - ((C91457 * C87368) * cnst1)) -
        (C91971 * cnst548);
    const double C91471 = cnst559 + C92185;
    const double C92081 = (C91471 * C87608) * cnst38;
    const double C91040 = -(((C90783 * C87363) * cnst1) + (C91969 * C92081));
    const double C92178 = (C90577 - C92074) * cnst92;
    const double C86857 =
        ((C92096 - ((C86930 * C87368) * cnst1)) - (C91971 * cnst518)) + C92178;
    const double C92077 = (C90783 * C87608) * cnst38;
    const double C86670 = -(((C86857 * C87363) * cnst1) + (C91969 * C92077));
    const double C86886 =
        -(((C86670 * C87360) * cnst1) + ((C91040 * C92016) * cnst38));
    const double C87560 = C86886 * p;
    const double C83000 =
        ((cnst179 - (C87410 * C87542)) + (C86169 * cnst0)) - (C87560 * cnst3);
    const double C81900 = C83000 + (zAB * C82941);
    const double C83737 =
        C92759 - (((C92283 * C87363) * cnst1) + (C91969 * cnst63));
    const double cnst587 = (C89903 * q) * cnst51;
    const double C87779 =
        C92761 - (((C87807 * C87363) * cnst1) + (C91969 * cnst587));
    const double C92739 = (C87779 * q) * cnst51;
    const double C83721 = -(((C83737 * C87360) * cnst1) + (C91964 * C92739));
    const double cnst593 = (C83721 * de) * cnst3;
    const double C86461 =
        C92178 - (((C86505 * C87363) * cnst1) + (C91969 * cnst484));
    const double C91349 = -(((C91279 * C87363) * cnst1) + (C91969 * C92082));
    const double cnst607 = (C91349 * C87608) * cnst38;
    const double C90683 =
        C92183 - (((C90725 * C87363) * cnst1) + (C91969 * cnst607));
    const double C92075 = (C90683 * C87608) * cnst38;
    const double C86152 = -(((C86461 * C87360) * cnst1) + (C91964 * C92075));
    const double cnst612 = C86152 * cnst3;
    const double C91719 = -(((C91664 * C87363) * cnst1) + (C91969 * C92083));
    const double cnst622 = (C91719 * C87608) * cnst38;
    const double C91363 =
        C92185 - (((C91349 * C87363) * cnst1) + (C91969 * cnst622));
    const double C92080 = (C91363 * C87608) * cnst38;
    const double cnst629 = (C90276 * q) * cnst51;
    const double C88450 =
        C92763 - (((C89903 * C87363) * cnst1) + (C91969 * cnst629));
    const double C92111 = (C88450 * C91961) * cnst69;
    const double cnst636 =
        (((C92111 - ((C90683 * C87368) * cnst1)) - (C91971 * C92080)) *
         C92016) *
        cnst38;
    const double C92091 = (C87779 * C91961) * cnst69;
    const double C86536 =
        (C92091 - ((C86461 * C87368) * cnst1)) - (C91971 * C92075);
    const double C86521 = -(((C86536 * C87360) * cnst1) + cnst636);
    const double C87546 = C86521 * p;
    const double C87585 = C87546 * cnst3;
    const double C82507 = (cnst593 - (C87410 * cnst612)) - C87585;
    const double cnst645 = C86152 * cnst0;
    const double C83921 = -(((C83737 * C87368) * cnst1) + (C91971 * C92739));
    const double C92746 = (C88450 * q) * cnst51;
    const double C88036 = -(((C87779 * C87368) * cnst1) + (C91971 * C92746));
    const double cnst660 =
        ((-(((C83921 * C87360) * cnst1) + ((C88036 * C92737) * cnst51))) * de) *
        cnst3;
    const double C92184 = (C90783 - C92081) * cnst92;
    const double C92186 = (C91664 - C92083) * cnst92;
    const double C91925 =
        ((((zCD * C92167) * cnst3) + ((C91971 * C92168) * cnst19)) * C92045) *
        cnst2;
    const double cnst676 = ((C92123 - ((C91835 * C87368) * cnst1)) -
                            ((C91925 * C92023) * cnst38)) *
                           C92023;
    const double C92742 = C91971 * q;
    const double C91898 =
        -(((C88939 * C87368) * cnst1) + ((C89037 * C92742) * cnst51));
    const double cnst688 =
        (((C91898 * C91961) * cnst69) - ((C91774 * C87368) * cnst1)) -
        (cnst676 * cnst38);
    const double C91788 = cnst688 + C92186;
    const double cnst694 =
        (-(((C91471 * C87363) * cnst1) + ((C91788 * C92022) * cnst38))) *
        C92022;
    const double cnst700 =
        ((C92184 - (((C91040 * C87363) * cnst1) + (cnst694 * cnst38))) *
         C92016) *
        cnst38;
    const double C92181 = (C86857 - C92077) * cnst92;
    const double C86640 =
        C92181 - (((C86670 * C87363) * cnst1) + ((C91040 * C92022) * cnst38));
    const double C87551 = (-(((C86640 * C87360) * cnst1) + cnst700)) * p;
    const double C87593 = C87551 * cnst3;
    const double C82659 =
        ((cnst660 - ((C86521 * C87410) * cnst3)) + cnst645) - C87593;
    const double C81645 = C82659 + (zAB * C82507);
    gz[5] += 3 * (C81645 + (yAB * C81900));
    const double C87568 = C86505 * cnst0;
    const double cnst710 = (C84610 * de) * cnst3;
    const double C87553 = C86686 * cnst3;
    const double C87561 = C86670 * p;
    const double C83181 =
        ((cnst710 - (C87410 * C87553)) + C87568) - (C87561 * cnst3);
    const double C87543 = C86461 * cnst0;
    const double cnst717 = (C83921 * de) * cnst3;
    const double cnst718 = C86536 * cnst3;
    const double C87591 = (C86640 * p) * cnst3;
    const double C82604 = ((cnst717 - (C87410 * cnst718)) + C87543) - C87591;
    const double C82161 = C82604 + (yAB * C83181);
    const double C82016 = C82659 + (yAB * C83000);
    gz[17] += 3 * (C82016 + (xAB * C82161));
    const double C86260 = -(((C86930 * C87360) * cnst1) + (C91964 * cnst518));
    const double C83037 = -(((C86260 * C87409) + C87570) * cnst3);
    const double C86243 = -(((C86857 * C87360) * cnst1) + (C91964 * C92077));
    const double C82707 = -(((C86243 * C87409) + C87560) * cnst3);
    const double C82033 = C82707 + (zAB * C83037);
    const double C82985 = ((C86260 * cnst0) - (C87409 * C87542)) - C87585;
    const double cnst744 = C86243 * cnst0;
    const double C82840 = (cnst744 - ((C86886 * C87409) * cnst3)) - C87593;
    const double C81890 = C82840 + (zAB * C82985);
    gz[49] += 3 * (C81890 + (yAB * C82033));
    const double C87571 = C86930 * cnst0;
    const double C87586 = p * cnst718;
    const double C83166 = (C87571 - (C87409 * C87553)) - C87586;
    const double C87558 = C86857 * cnst0;
    const double cnst751 = C86670 * cnst3;
    const double C82754 = (C87558 - (C87409 * cnst751)) - C87591;
    const double C82177 = C82754 + (zAB * C83166);
    gz[25] += 3 * (C81890 + (xAB * C82177));
    const double C86047 = -(((C90577 * C87360) * cnst1) + (C91964 * C92074));
    const double C90534 = -(((C90578 * C87360) * cnst1) + (C91964 * C92079));
    const double cnst767 = (C90534 * C87608) * cnst38;
    const double C86032 =
        C92178 - (((C86047 * C87360) * cnst1) + (C91964 * cnst767));
    const double C91293 = -(((C91279 * C87360) * cnst1) + (C91964 * C92082));
    const double cnst779 = (C91293 * C87608) * cnst38;
    const double C90535 =
        C92183 - (((C90534 * C87360) * cnst1) + (C91964 * cnst779));
    const double cnst783 = (C90535 * C87608) * cnst38;
    const double C86092 = -(((C86032 * C87363) * cnst1) + (C91969 * cnst783));
    const double cnst786 = C86092 * cnst3;
    const double C91678 = -(((C91664 * C87360) * cnst1) + (C91964 * C92083));
    const double cnst796 = (C91678 * C87608) * cnst38;
    const double C91307 =
        C92185 - (((C91293 * C87360) * cnst1) + (C91964 * cnst796));
    const double cnst800 = (C91307 * C87608) * cnst38;
    const double C92105 = (C88376 * C91961) * cnst69;
    const double cnst806 =
        (((C92105 - ((C90535 * C87368) * cnst1)) - (C91971 * cnst800)) *
         C92022) *
        cnst38;
    const double C86137 =
        (C92085 - ((C86032 * C87368) * cnst1)) - (C91971 * cnst783);
    const double C86228 = -(((C86137 * C87363) * cnst1) + cnst806);
    const double C87534 = C86228 * p;
    const double C87579 = C87534 * cnst3;
    const double C82340 = (cnst282 - (C87410 * cnst786)) - C87579;
    const double cnst815 = C86092 * cnst0;
    const double cnst825 =
        (-(((C91471 * C87360) * cnst1) + ((C91788 * C92016) * cnst38))) *
        C92016;
    const double C90797 = -(((C90783 * C87360) * cnst1) + (C91964 * C92081));
    const double cnst835 =
        ((C92184 - (((C90797 * C87360) * cnst1) + (cnst825 * cnst38))) *
         C92022) *
        cnst38;
    const double C86244 =
        C92181 - (((C86243 * C87360) * cnst1) + ((C90797 * C92016) * cnst38));
    const double C87537 = (-(((C86244 * C87363) * cnst1) + cnst835)) * p;
    const double C87584 = C87537 * cnst3;
    const double C82467 =
        ((cnst345 - ((C86228 * C87410) * cnst3)) + cnst815) - C87584;
    const double C81516 = C82467 + (zAB * C82340);
    gz[11] += 3 * (C81516 + (xAB * C81900));
    const double C87569 = C86047 * cnst0;
    const double C87536 = C86260 * cnst3;
    const double C87559 = C86243 * p;
    const double C83052 =
        ((cnst419 - (C87410 * C87536)) + C87569) - (C87559 * cnst3);
    const double C82017 = C83000 + (yAB * C83052);
    const double C87531 = C86032 * cnst0;
    const double cnst850 = C86137 * cnst3;
    const double C87582 = (C86244 * p) * cnst3;
    const double C82388 = ((cnst426 - (C87410 * cnst850)) + C87531) - C87582;
    gz[47] += 3 * ((C82467 + (yAB * C82388)) + (xAB * C82017));
    const double C87574 = p * cnst850;
    const double C83022 = (C87571 - (C87408 * C87536)) - C87574;
    const double cnst858 = C86243 * cnst3;
    const double C82691 = (C87558 - (C87408 * cnst858)) - C87582;
    const double C82025 = C82691 + (zAB * C83022);
    const double C82970 = ((C86686 * cnst0) - (C87408 * C87542)) - C87579;
    const double cnst866 = C86670 * cnst0;
    const double C82832 = (cnst866 - ((C86886 * C87408) * cnst3)) - C87584;
    const double C81881 = C82832 + (zAB * C82970);
    gz[48] += 3 * (C81881 + (yAB * C82025));
    const double C83151 = -(((C86686 * C87408) + C87570) * cnst3);
    const double C82739 = -(((C86670 * C87408) + C87560) * cnst3);
    const double C82169 = C82739 + (zAB * C83151);
    gz[24] += 3 * (C81881 + (xAB * C82169));
    const double C87660 =
        ((((xCD * C92156) * cnst3) + ((C91964 * C92157) * cnst19)) * C92045) *
        cnst2;
    const double C88396 =
        ((((xCD * C92160) * cnst3) + ((C91964 * C92161) * cnst19)) * C92045) *
        cnst2;
    const double C92040 = (C88396 * C87608) * cnst38;
    const double C87811 = -(((C87660 * C87363) * cnst1) + (C91969 * C92040));
    const double cnst895 = (C87811 * C87608) * cnst38;
    const double C87659 =
        ((((xCD * C92154) * cnst3) + ((C91964 * C92155) * cnst19)) * C92045) *
        cnst2;
    const double C92020 = (C87660 * C87608) * cnst38;
    const double C83770 = -(((C87659 * C87363) * cnst1) + (C91969 * C92020));
    const double C83427 =
        (C92092 - ((C83770 * C87360) * cnst1)) - (C91964 * cnst895);
    const double C87914 = -(((C87660 * C87368) * cnst1) + (C91971 * C92040));
    const double C88769 =
        ((((xCD * C92162) * cnst3) + ((C91964 * C92163) * cnst19)) * C92045) *
        cnst2;
    const double C92053 = (C88769 * C87608) * cnst38;
    const double C88579 = -(((C88396 * C87368) * cnst1) + (C91971 * C92053));
    const double cnst928 = (C88579 * C87608) * cnst38;
    const double cnst932 =
        ((-(((C87914 * C87363) * cnst1) + (C91969 * cnst928))) * C92016) *
        cnst38;
    const double C84204 = -(((C87659 * C87368) * cnst1) + (C91971 * C92020));
    const double cnst942 = (C87914 * C87608) * cnst38;
    const double C83955 = -(((C84204 * C87363) * cnst1) + (C91969 * cnst942));
    const double C83681 =
        (((C87968 * C91961) * cnst69) - ((C83955 * C87360) * cnst1)) - cnst932;
    const double C87407 = C83681 * p;
    const double C79179 = -(((C83427 * C87410) + C87407) * cnst3);
    const double C87385 = C83681 * cnst3;
    const double C92153 = (C87660 - C92040) * cnst92;
    const double C87871 =
        C92153 - (((C87914 * C87368) * cnst1) + (C91971 * cnst928));
    const double C92159 = (C88396 - C92053) * cnst92;
    const double C88943 =
        ((((xCD * C92165) * cnst3) + ((C91964 * C92166) * cnst19)) * C92045) *
        cnst2;
    const double C92058 = (C88943 * C87608) * cnst38;
    const double C88874 = -(((C88769 * C87368) * cnst1) + (C91971 * C92058));
    const double cnst973 = (C88874 * C87608) * cnst38;
    const double C88565 =
        C92159 - (((C88579 * C87368) * cnst1) + (C91971 * cnst973));
    const double C92051 = (C88565 * C87608) * cnst38;
    const double C88134 = -(((C87871 * C87363) * cnst1) + (C91969 * C92051));
    const double C87882 =
        C92761 - (((C87910 * C87368) * cnst1) + (C91971 * cnst172));
    const double cnst989 = (C91768 * q) * cnst51;
    const double C88561 =
        C92763 - (((C90107 * C87368) * cnst1) + (C91971 * cnst989));
    const double C92747 = (C88561 * q) * cnst51;
    const double C88241 = -(((C87882 * C87363) * cnst1) + (C91969 * C92747));
    const double C92101 = (C88241 * C91961) * cnst69;
    const double C92148 = (C87659 - C92020) * cnst92;
    const double C84130 =
        C92148 - (((C84204 * C87368) * cnst1) + (C91971 * cnst942));
    const double C92028 = (C87871 * C87608) * cnst38;
    const double C83939 = -(((C84130 * C87363) * cnst1) + (C91969 * C92028));
    const double C84160 =
        (C92101 - ((C83939 * C87360) * cnst1)) - ((C88134 * C92016) * cnst38);
    const double C87400 = C84160 * p;
    const double C87435 = C87400 * cnst3;
    const double C79238 = ((C83427 * cnst0) - (C87410 * C87385)) - C87435;
    const double C78138 = C79238 + (zAB * C79179);
    const double C88468 = -(((C88396 * C87363) * cnst1) + (C91969 * C92053));
    const double cnst1013 = (C88468 * C87608) * cnst38;
    const double C87768 =
        C92153 - (((C87811 * C87363) * cnst1) + (C91969 * cnst1013));
    const double C92024 = (C87768 * C87608) * cnst38;
    const double C83725 =
        C92148 - (((C83770 * C87363) * cnst1) + (C91969 * cnst895));
    const double C83410 =
        (C92091 - ((C83725 * C87360) * cnst1)) - (C91964 * C92024);
    const double C88819 = -(((C88769 * C87363) * cnst1) + (C91969 * C92058));
    const double cnst1034 = (C88819 * C87608) * cnst38;
    const double C88454 =
        C92159 - (((C88468 * C87363) * cnst1) + (C91969 * cnst1034));
    const double C92049 = (C88454 * C87608) * cnst38;
    const double cnst1040 =
        ((-(((C87768 * C87368) * cnst1) + (C91971 * C92049))) * C92016) *
        cnst38;
    const double C83801 = -(((C83725 * C87368) * cnst1) + (C91971 * C92024));
    const double C83786 =
        (((C88036 * C91961) * cnst69) - ((C83801 * C87360) * cnst1)) - cnst1040;
    const double C87388 = C83786 * p;
    const double C78745 = -(((C83410 * C87410) + C87388) * cnst3);
    const double cnst1053 = C83410 * cnst0;
    const double C92158 = (C87871 - C92051) * cnst92;
    const double C92164 = (C88769 - C92058) * cnst92;
    const double C89041 =
        ((((xCD * C92167) * cnst3) + ((C91964 * C92168) * cnst19)) * C92045) *
        cnst2;
    const double cnst1068 =
        (-(((C88943 * C87368) * cnst1) + ((C89041 * C92023) * cnst38))) *
        C92023;
    const double C88902 =
        C92164 - (((C88874 * C87368) * cnst1) + (cnst1068 * cnst38));
    const double cnst1078 =
        (-(((C88565 * C87363) * cnst1) + ((C88902 * C92022) * cnst38))) *
        C92022;
    const double cnst1084 =
        ((C92158 - (((C88134 * C87363) * cnst1) + (cnst1078 * cnst38))) *
         C92016) *
        cnst38;
    const double C92762 = (C87882 - C92747) * cnst92;
    const double C92764 = (C88780 - C92749) * cnst92;
    const double C88898 =
        C92764 - (((C91768 * C87368) * cnst1) + ((C91898 * C92742) * cnst51));
    const double C90160 =
        -(((C88561 * C87363) * cnst1) + ((C88898 * C92740) * cnst51));
    const double cnst1100 = (C92762 - (((C88241 * C87363) * cnst1) +
                                       ((C90160 * C92740) * cnst51))) *
                            C91961;
    const double C92151 = (C84130 - C92028) * cnst92;
    const double C83908 =
        C92151 - (((C83939 * C87363) * cnst1) + ((C88134 * C92022) * cnst38));
    const double C87425 =
        ((((cnst1100 * cnst69) - ((C83908 * C87360) * cnst1)) - cnst1084) * p) *
        cnst3;
    const double C78897 = (cnst1053 - ((C83786 * C87410) * cnst3)) - C87425;
    const double C77883 = C78897 + (zAB * C78745);
    gx[5] += 3 * (C77883 + (yAB * C78138));
    const double C87439 = C83770 * cnst0;
    const double C87395 = C83955 * cnst3;
    const double C87401 = C83939 * p;
    const double C79419 = (C87439 - (C87410 * C87395)) - (C87401 * cnst3);
    const double C87421 = C83725 * cnst0;
    const double cnst1114 = C83801 * cnst3;
    const double C87429 = (C83908 * p) * cnst3;
    const double C78842 = (C87421 - (C87410 * cnst1114)) - C87429;
    const double C78399 = C78842 + (yAB * C79419);
    const double C78254 = C78897 + (yAB * C79238);
    gx[17] += 3 * (C78254 + (xAB * C78399));
    const double C83520 =
        (C92096 - ((C84204 * C87360) * cnst1)) - (C91964 * cnst942);
    const double C79275 = -(((C83520 * C87409) + C87407) * cnst3);
    const double C92095 = (C87882 * C91961) * cnst69;
    const double C83503 =
        (C92095 - ((C84130 * C87360) * cnst1)) - (C91964 * C92028);
    const double C78945 = -(((C83503 * C87409) + C87400) * cnst3);
    const double C78271 = C78945 + (zAB * C79275);
    const double C87426 = C87388 * cnst3;
    const double C79223 = ((C83520 * cnst0) - (C87409 * C87385)) - C87426;
    const double cnst1139 = C83503 * cnst0;
    const double C79078 = (cnst1139 - ((C84160 * C87409) * cnst3)) - C87425;
    const double C78128 = C79078 + (zAB * C79223);
    gx[49] += 3 * (C78128 + (yAB * C78271));
    const double C87441 = C84204 * cnst0;
    const double C87389 = C83801 * p;
    const double C79404 = (C87441 - (C87409 * C87395)) - (C87389 * cnst3);
    const double C87432 = C84130 * cnst0;
    const double cnst1147 = C83939 * cnst3;
    const double C78992 = (C87432 - (C87409 * cnst1147)) - C87429;
    const double C78415 = C78992 + (zAB * C79404);
    gx[25] += 3 * (C78128 + (xAB * C78415));
    const double C79389 = (cnst710 - (C87408 * C87395)) - (C87407 * cnst3);
    const double C84142 =
        C92759 - (((C92338 * C87368) * cnst1) + (C91971 * cnst160));
    const double C92741 = (C87882 * q) * cnst51;
    const double C84217 = -(((C84142 * C87363) * cnst1) + (C91969 * C92741));
    const double cnst1164 = (C84217 * de) * cnst3;
    const double C78977 = (cnst1164 - (C87408 * cnst1147)) - C87435;
    const double C78407 = C78977 + (zAB * C79389);
    const double C78810 = (cnst717 - (C87408 * cnst1114)) - C87426;
    const double C92760 = (C84142 - C92741) * cnst92;
    const double cnst1176 = (C92760 - (((C84217 * C87363) * cnst1) +
                                       ((C88241 * C92740) * cnst51))) *
                            de;
    const double cnst1177 = cnst1176 * cnst3;
    const double C78809 = (cnst1177 - ((C83908 * C87408) * cnst3)) - C87425;
    const double C77816 = C78809 + (zAB * C78810);
    gx[18] += 3 * (C77816 + (yAB * C78407));
    const double C85499 =
        C92169 - (((C85572 * C87368) * cnst1) + (C91971 * cnst145));
    const double C89339 =
        C92174 - (((C89381 * C87368) * cnst1) + (C91971 * cnst185));
    const double C92064 = (C89339 * C87608) * cnst38;
    const double C84885 = -(((C85499 * C87360) * cnst1) + (C91964 * C92064));
    const double C87483 = C84885 * p;
    const double C81171 = (C87493 - (C87410 * C87460)) - (C87483 * cnst3);
    const double cnst1197 = C84885 * cnst3;
    const double C85573 = ((C85572 - cnst145) * cnst1) -
                          (((C85499 * C87368) * cnst1) + (C91971 * C92064));
    const double C90335 = -(((C90225 * C87368) * cnst1) + (C91971 * C92072));
    const double cnst1219 = (C90335 * C87608) * cnst38;
    const double C90030 =
        C92176 - (((C90016 * C87368) * cnst1) + (C91971 * cnst1219));
    const double C92069 = (C90030 * C87608) * cnst38;
    const double C89410 = ((C89381 - cnst185) * cnst1) -
                          (((C89339 * C87368) * cnst1) + (C91971 * C92069));
    const double C92065 = (C89410 * C87608) * cnst38;
    const double C85557 = -(((C85573 * C87360) * cnst1) + (C91964 * C92065));
    const double C87486 = C85557 * p;
    const double C80842 = (C87460 - (C87410 * cnst1197)) - (C87486 * cnst3);
    const double C80160 = C80842 + (zAB * C81171);
    const double C92114 = (C88561 * C91961) * cnst69;
    const double C89598 =
        (C92114 - ((C89339 * C87363) * cnst1)) - (C91969 * C92069);
    const double C85312 =
        (C92095 - ((C85499 * C87363) * cnst1)) - (C91969 * C92064);
    const double C85528 =
        -(((C85312 * C87360) * cnst1) + ((C89598 * C92016) * cnst38));
    const double C87484 = C85528 * p;
    const double C87513 = C87484 * cnst3;
    const double C81119 = ((C84811 * cnst0) - (C87410 * C87466)) - C87513;
    const double cnst1255 =
        (-(((C90396 * C87368) * cnst1) + ((C90486 * C92023) * cnst38))) *
        C92023;
    const double C90349 =
        C92177 - (((C90335 * C87368) * cnst1) + (cnst1255 * cnst38));
    const double C90097 =
        ((C90016 - cnst1219) * cnst1) -
        (((C90030 * C87368) * cnst1) + ((C90349 * C92023) * cnst38));
    const double C88631 =
        ((C90107 - cnst989) * cnst1) -
        (((C88561 * C87368) * cnst1) + ((C88898 * C92742) * cnst51));
    const double C92116 = (C88631 * C91961) * cnst69;
    const double C89666 =
        (C92116 - ((C89410 * C87363) * cnst1)) - ((C90097 * C92022) * cnst38);
    const double C88255 = ((C87910 - cnst172) * cnst1) -
                          (((C87882 * C87368) * cnst1) + (C91971 * C92747));
    const double C92102 = (C88255 * C91961) * cnst69;
    const double C85616 =
        (C92102 - ((C85573 * C87363) * cnst1)) - (C91969 * C92065);
    const double C87490 =
        (-(((C85616 * C87360) * cnst1) + ((C89666 * C92016) * cnst38))) * p;
    const double C87517 = C87490 * cnst3;
    const double C80967 = (C87466 - ((C85528 * C87410) * cnst3)) - C87517;
    const double C80018 = C80967 + (zAB * C81119);
    gy[50] += 3 * (C80018 + (yAB * C80160));
    const double C87477 = C85328 * cnst3;
    const double cnst1294 = C85312 * cnst3;
    const double C87514 = p * cnst1294;
    const double C81300 = (C87492 - (C87410 * C87477)) - C87514;
    const double C87515 = (C85616 * p) * cnst3;
    const double C80888 = (C87477 - (C87410 * cnst1294)) - C87515;
    const double C80304 = C80888 + (zAB * C81300);
    gy[26] += 3 * (C80018 + (xAB * C80304));
    const double C84126 = -(((C84142 * C87360) * cnst1) + (C91964 * C92741));
    const double cnst1305 = (C84126 * de) * cnst3;
    const double C80826 = (cnst1305 - (C87409 * cnst1197)) - C87513;
    const double C80152 = C80826 + (zAB * C81156);
    const double C87866 = -(((C87882 * C87360) * cnst1) + (C91964 * C92747));
    const double cnst1319 = (C92760 - (((C84126 * C87360) * cnst1) +
                                       ((C87866 * C92737) * cnst51))) *
                            de;
    const double cnst1320 = cnst1319 * cnst3;
    const double C92172 = (C85499 - C92064) * cnst92;
    const double C89353 = -(((C89339 * C87360) * cnst1) + (C91964 * C92069));
    const double C84886 =
        C92172 - (((C84885 * C87360) * cnst1) + ((C89353 * C92016) * cnst38));
    const double C92175 = (C89339 - C92069) * cnst92;
    const double cnst1338 =
        (-(((C90030 * C87360) * cnst1) + ((C90349 * C92016) * cnst38))) *
        C92016;
    const double cnst1344 =
        ((C92175 - (((C89353 * C87360) * cnst1) + (cnst1338 * cnst38))) *
         C92022) *
        cnst38;
    const double C88616 =
        -(((C88561 * C87360) * cnst1) + ((C88898 * C92737) * cnst51));
    const double cnst1355 = (C92762 - (((C87866 * C87360) * cnst1) +
                                       ((C88616 * C92737) * cnst51))) *
                            C91961;
    const double C87503 =
        ((((cnst1355 * cnst69) - ((C84886 * C87363) * cnst1)) - cnst1344) * p) *
        cnst3;
    const double C80490 = (cnst1320 - ((C84886 * C87409) * cnst3)) - C87503;
    const double C79553 = C80490 + (zAB * C80491);
    gy[55] += 3 * (C79553 + (xAB * C80152));
    const double C81060 = -(((C84811 * C87410) + C87494) * cnst3);
    const double C80019 = C81119 + (zAB * C81060);
    const double C80459 = -(((C84734 * C87410) + C87458) * cnst3);
    const double cnst1369 = C84734 * cnst0;
    const double C80586 = (cnst1369 - ((C84870 * C87410) * cnst3)) - C87503;
    const double C79635 = C80586 + (zAB * C80459);
    gy[11] += 3 * (C79635 + (xAB * C80019));
    const double C80136 = C81119 + (yAB * C81171);
    const double C87506 = (C84886 * p) * cnst3;
    const double C80507 = (C87455 - (C87410 * cnst427)) - C87506;
    gy[47] += 3 * ((C80586 + (yAB * C80507)) + (xAB * C80136));
    const double C87495 = C85572 * cnst0;
    const double C87451 = C84779 * p;
    const double C81141 = (C87495 - (C87408 * C87460)) - (C87451 * cnst3);
    const double C87482 = C85499 * cnst0;
    const double C80810 = (C87482 - (C87408 * cnst1197)) - C87506;
    const double C80144 = C80810 + (zAB * C81141);
    const double cnst1386 = C85312 * cnst0;
    const double C80951 = (cnst1386 - ((C85528 * C87408) * cnst3)) - C87503;
    const double C80000 = C80951 + (zAB * C81089);
    gy[48] += 3 * (C80000 + (yAB * C80144));
    const double C80858 = -(((C85312 * C87408) + C87484) * cnst3);
    const double C80288 = C80858 + (zAB * C81270);
    gy[24] += 3 * (C80000 + (xAB * C80288));
    const double C87544 = C86152 * p;
    const double C82926 = (C87569 - (C87409 * C87529)) - (C87544 * cnst3);
    const double C81891 = C82985 + (zAB * C82926);
    const double C86506 = ((C86505 - cnst484) * cnst1) -
                          (((C86461 * C87363) * cnst1) + (C91969 * C92075));
    const double C90739 = ((C90725 - cnst607) * cnst1) -
                          (((C90683 * C87363) * cnst1) + (C91969 * C92080));
    const double C92076 = (C90739 * C87608) * cnst38;
    const double C86490 = -(((C86506 * C87360) * cnst1) + (C91964 * C92076));
    const double C87545 = C86490 * p;
    const double C82491 = (C87529 - (C87409 * cnst612)) - (C87545 * cnst3);
    const double cnst1430 =
        (-(((C91835 * C87363) * cnst1) + ((C91925 * C92022) * cnst38))) *
        C92022;
    const double C91733 =
        C92186 - (((C91719 * C87363) * cnst1) + (cnst1430 * cnst38));
    const double C91416 =
        ((C91349 - cnst622) * cnst1) -
        (((C91363 * C87363) * cnst1) + ((C91733 * C92022) * cnst38));
    const double C88857 =
        C92764 - (((C90276 * C87363) * cnst1) + ((C90433 * C92740) * cnst51));
    const double C88505 =
        ((C89903 - cnst629) * cnst1) -
        (((C88450 * C87363) * cnst1) + ((C88857 * C92740) * cnst51));
    const double C92112 = (C88505 * C91961) * cnst69;
    const double C91081 =
        (C92112 - ((C90739 * C87368) * cnst1)) - ((C91416 * C92023) * cnst38);
    const double C87996 = ((C87807 - cnst587) * cnst1) -
                          (((C87779 * C87363) * cnst1) + (C91969 * C92746));
    const double C92098 = (C87996 * C91961) * cnst69;
    const double C86625 =
        (C92098 - ((C86506 * C87368) * cnst1)) - (C91971 * C92076);
    const double C87557 =
        (-(((C86625 * C87360) * cnst1) + ((C91081 * C92016) * cnst38))) * p;
    const double C87592 = C87557 * cnst3;
    const double C82651 = (C87542 - ((C86521 * C87409) * cnst3)) - C87592;
    const double C81637 = C82651 + (zAB * C82491);
    gz[4] += 3 * (C81637 + (yAB * C81891));
    const double C87588 = (C86625 * p) * cnst3;
    const double C82588 = (C87553 - (C87409 * cnst718)) - C87588;
    const double C82152 = C82588 + (yAB * C83166);
    const double C82007 = C82651 + (yAB * C82985);
    gz[16] += 3 * (C82007 + (xAB * C82152));
    const double C81873 = C82507 + (yAB * C82941);
    const double cnst1480 = (C83737 - C92739) * cnst92;
    const double C87763 = -(((C87779 * C87360) * cnst1) + (C91964 * C92746));
    const double cnst1490 = (cnst1480 - (((C83721 * C87360) * cnst1) +
                                         ((C87763 * C92737) * cnst51))) *
                            de;
    const double cnst1491 = cnst1490 * cnst3;
    const double cnst1492 = (C86461 - C92075) * cnst92;
    const double C90697 = -(((C90683 * C87360) * cnst1) + (C91964 * C92080));
    const double C86153 =
        cnst1492 - (((C86152 * C87360) * cnst1) + ((C90697 * C92016) * cnst38));
    const double cnst1505 = (C90683 - C92080) * cnst92;
    const double cnst1511 =
        (-(((C91363 * C87360) * cnst1) + ((C91733 * C92016) * cnst38))) *
        C92016;
    const double cnst1516 =
        (cnst1505 - (((C90697 * C87360) * cnst1) + (cnst1511 * cnst38))) *
        C92023;
    const double cnst1518 = (C87779 - C92746) * cnst92;
    const double C88533 =
        -(((C88450 * C87360) * cnst1) + ((C88857 * C92737) * cnst51));
    const double cnst1529 = (cnst1518 - (((C87763 * C87360) * cnst1) +
                                         ((C88533 * C92737) * cnst51))) *
                            C91961;
    const double C86213 = ((cnst1529 * cnst69) - ((C86153 * C87368) * cnst1)) -
                          (cnst1516 * cnst38);
    const double C87578 = (C86213 * p) * cnst3;
    const double C82339 = (cnst1491 - ((C86153 * C87410) * cnst3)) - C87578;
    const double C81416 = C82339 + (yAB * C82340);
    gz[2] += 3 * (C81416 + (xAB * C81873));
    const double C87577 = (C86153 * p) * cnst3;
    const double C82324 = (C87531 - (C87409 * cnst786)) - C87577;
    const double cnst1538 = C86137 * cnst0;
    const double C82459 = (cnst1538 - ((C86228 * C87409) * cnst3)) - C87578;
    const double C81508 = C82459 + (zAB * C82324);
    gz[10] += 3 * (C81508 + (xAB * C81891));
    const double C82008 = C82985 + (yAB * C83037);
    const double C82372 = -(((C86137 * C87409) + C87534) * cnst3);
    gz[46] += 3 * ((C82459 + (yAB * C82372)) + (xAB * C82008));
    const double C87524 = C86092 * p;
    const double C82911 = (C87568 - (C87408 * C87529)) - (C87524 * cnst3);
    const double C81882 = C82970 + (zAB * C82911);
    const double C82475 = (C87543 - (C87408 * cnst612)) - C87577;
    const double cnst1556 = C86536 * cnst0;
    const double C82643 = (cnst1556 - ((C86521 * C87408) * cnst3)) - C87578;
    const double C81629 = C82643 + (zAB * C82475);
    gz[3] += 3 * (C81629 + (yAB * C81882));
    const double C82572 = -(((C86536 * C87408) + C87546) * cnst3);
    const double C82143 = C82572 + (yAB * C83151);
    const double C81998 = C82643 + (yAB * C82970);
    gz[15] += 3 * (C81998 + (xAB * C82143));
    const double C86015 = ((C86047 - cnst767) * cnst1) -
                          (((C86032 * C87360) * cnst1) + (C91964 * cnst783));
    const double C90549 = ((C90534 - cnst779) * cnst1) -
                          (((C90535 * C87360) * cnst1) + (C91964 * cnst800));
    const double C92073 = (C90549 * C87608) * cnst38;
    const double C86077 = -(((C86015 * C87363) * cnst1) + (C91969 * C92073));
    const double C87523 = C86077 * p;
    const double C82308 = (C87529 - (C87408 * cnst786)) - (C87523 * cnst3);
    const double cnst1597 =
        (-(((C91835 * C87360) * cnst1) + ((C91925 * C92016) * cnst38))) *
        C92016;
    const double cnst1603 =
        ((C92186 - (((C91678 * C87360) * cnst1) + (cnst1597 * cnst38))) *
         C92016) *
        cnst38;
    const double C91321 =
        ((C91293 - cnst796) * cnst1) - (((C91307 * C87360) * cnst1) + cnst1603);
    const double C88961 =
        -(((C88939 * C87360) * cnst1) + ((C89037 * C92737) * cnst51));
    const double C88801 =
        C92764 - (((C88764 * C87360) * cnst1) + ((C88961 * C92737) * cnst51));
    const double C88421 =
        ((C88392 - cnst334) * cnst1) -
        (((C88376 * C87360) * cnst1) + ((C88801 * C92737) * cnst51));
    const double C92108 = (C88421 * C91961) * cnst69;
    const double C90811 =
        (C92108 - ((C90549 * C87368) * cnst1)) - ((C91321 * C92023) * cnst38);
    const double C87606 = ((C87655 - cnst274) * cnst1) -
                          (((C87625 * C87360) * cnst1) + (C91964 * cnst338));
    const double C92084 = (C87606 * C91961) * cnst69;
    const double C86122 =
        (C92084 - ((C86015 * C87368) * cnst1)) - (C91971 * C92073);
    const double C87541 =
        (-(((C86122 * C87363) * cnst1) + ((C90811 * C92022) * cnst38))) * p;
    const double C87583 = C87541 * cnst3;
    const double C82451 = (C87542 - ((C86228 * C87408) * cnst3)) - C87583;
    const double C81500 = C82451 + (zAB * C82308);
    gz[9] += 3 * (C81500 + (xAB * C81882));
    const double C81999 = C82970 + (yAB * C83022);
    const double C87573 = (C86122 * p) * cnst3;
    const double C82356 = (C87536 - (C87408 * cnst850)) - C87573;
    gz[45] += 3 * ((C82451 + (yAB * C82356)) + (xAB * C81999));
    const double C87629 =
        (C92107 - ((C87660 * C87360) * cnst1)) - (C91964 * C92040);
    const double cnst1655 = (C87629 * C87608) * cnst38;
    const double C83303 =
        (C92089 - ((C87659 * C87360) * cnst1)) - (C91964 * C92020);
    const double cnst1666 =
        (((C87655 * C91961) * cnst69) - ((C83303 * C87360) * cnst1)) -
        (C91964 * cnst1655);
    const double C83287 = cnst1666 + C92148;
    const double C88381 =
        (C92118 - ((C88396 * C87360) * cnst1)) - (C91964 * C92053);
    const double cnst1674 = (C88381 * C87608) * cnst38;
    const double cnst1681 =
        (((C88392 * C91961) * cnst69) - ((C87629 * C87360) * cnst1)) -
        (C91964 * cnst1674);
    const double C87614 = cnst1681 + C92153;
    const double cnst1683 = (C87614 * C87608) * cnst38;
    const double C83348 = -(((C83287 * C87363) * cnst1) + (C91969 * cnst1683));
    const double C88768 =
        (C92121 - ((C88769 * C87360) * cnst1)) - (C91964 * C92058);
    const double cnst1694 = (C88768 * C87608) * cnst38;
    const double cnst1701 =
        (((C88764 * C91961) * cnst69) - ((C88381 * C87360) * cnst1)) -
        (C91964 * cnst1694);
    const double C88380 = cnst1701 + C92159;
    const double cnst1703 = (C88380 * C87608) * cnst38;
    const double cnst1707 =
        ((-(((C87614 * C87368) * cnst1) + (C91971 * cnst1703))) * C92022) *
        cnst38;
    const double C83393 = -(((C83287 * C87368) * cnst1) + (C91971 * cnst1683));
    const double C83486 = -(((C83393 * C87363) * cnst1) + cnst1707);
    const double C87378 = C83486 * p;
    const double C78578 = -(((C83348 * C87410) + C87378) * cnst3);
    const double cnst1718 = C83348 * cnst0;
    const double C92120 = (C88898 * C91961) * cnst69;
    const double cnst1727 = ((C92120 - ((C88565 * C87360) * cnst1)) -
                             ((C88902 * C92016) * cnst38)) *
                            C92016;
    const double C87870 =
        (C92114 - ((C87871 * C87360) * cnst1)) - (C91964 * C92051);
    const double cnst1738 =
        (((C88616 * C91961) * cnst69) - ((C87870 * C87360) * cnst1)) -
        (cnst1727 * cnst38);
    const double cnst1748 =
        (((C87866 * C91961) * cnst69) - ((C83503 * C87360) * cnst1)) -
        ((C87870 * C92016) * cnst38);
    const double C83502 = cnst1748 + C92151;
    const double C83535 = -(((C83502 * C87363) * cnst1) +
                            (((cnst1738 + C92158) * C92022) * cnst38));
    const double C87381 = C83535 * p;
    const double C87420 = C87381 * cnst3;
    const double C78705 = (cnst1718 - ((C83486 * C87410) * cnst3)) - C87420;
    const double C77754 = C78705 + (zAB * C78578);
    gx[11] += 3 * (C77754 + (xAB * C78138));
    const double C87440 = C83303 * cnst0;
    const double C87380 = C83520 * cnst3;
    const double cnst1754 = C83503 * cnst3;
    const double C87433 = p * cnst1754;
    const double C79290 = (C87440 - (C87410 * C87380)) - C87433;
    const double C78255 = C79238 + (yAB * C79290);
    const double C87413 = C83287 * cnst0;
    const double cnst1757 = C83393 * cnst3;
    const double C87417 = (C83502 * p) * cnst3;
    const double C78626 = (C87413 - (C87410 * cnst1757)) - C87417;
    gx[47] += 3 * ((C78705 + (yAB * C78626)) + (xAB * C78255));
    const double C87372 = C83393 * p;
    const double C79260 =
        ((cnst419 - (C87408 * C87380)) + C87441) - (C87372 * cnst3);
    const double C78929 = ((cnst1305 - (C87408 * cnst1754)) + C87432) - C87417;
    const double C78263 = C78929 + (zAB * C79260);
    const double C79208 =
        ((cnst179 - (C87408 * C87385)) + (C83955 * cnst0)) - (C87378 * cnst3);
    const double cnst1776 = C83939 * cnst0;
    const double cnst1783 =
        ((-(((C84217 * C87360) * cnst1) + ((C88241 * C92737) * cnst51))) * de) *
        cnst3;
    const double C79070 =
        ((cnst1783 - ((C84160 * C87408) * cnst3)) + cnst1776) - C87420;
    const double C78119 = C79070 + (zAB * C79208);
    gx[48] += 3 * (C78119 + (yAB * C78263));
    gx[24] += 3 * (C78119 + (xAB * C78407));
    const double C87374 = C83427 * cnst3;
    const double cnst1791 = C83410 * cnst3;
    const double C87422 = p * cnst1791;
    const double C79164 = (C87440 - (C87409 * C87374)) - C87422;
    const double C78129 = C79223 + (zAB * C79164);
    const double cnst1794 = C83348 * cnst3;
    const double cnst1797 = (C83725 - C92024) * cnst92;
    const double C87767 =
        (C92111 - ((C87768 * C87360) * cnst1)) - (C91964 * C92049);
    const double cnst1809 =
        (((C87763 * C91961) * cnst69) - ((C83410 * C87360) * cnst1)) -
        ((C87767 * C92016) * cnst38);
    const double C83409 = cnst1809 + cnst1797;
    const double C87414 = (C83409 * p) * cnst3;
    const double C78562 = (C87413 - (C87409 * cnst1794)) - C87414;
    const double cnst1811 = C83393 * cnst0;
    const double cnst1815 = (C87768 - C92049) * cnst92;
    const double cnst1821 =
        (-(((C88943 * C87363) * cnst1) + ((C89041 * C92022) * cnst38))) *
        C92022;
    const double C88846 =
        C92164 - (((C88819 * C87363) * cnst1) + (cnst1821 * cnst38));
    const double C92119 = (C88857 * C91961) * cnst69;
    const double cnst1831 = ((C92119 - ((C88454 * C87360) * cnst1)) -
                             ((C88846 * C92016) * cnst38)) *
                            C92016;
    const double cnst1838 =
        (((C88533 * C91961) * cnst69) - ((C87767 * C87360) * cnst1)) -
        (cnst1831 * cnst38);
    const double cnst1843 = ((C83409 * C87368) * cnst1) +
                            (((cnst1838 + cnst1815) * C92023) * cnst38);
    const double C87377 = (-cnst1843) * p;
    const double C87419 = C87377 * cnst3;
    const double C78697 = (cnst1811 - ((C83486 * C87409) * cnst3)) - C87419;
    const double C77746 = C78697 + (zAB * C78562);
    gx[10] += 3 * (C77746 + (xAB * C78129));
    const double C78246 = C79223 + (yAB * C79275);
    const double C78610 = -(((C83393 * C87409) + C87378) * cnst3);
    gx[46] += 3 * ((C78697 + (yAB * C78610)) + (xAB * C78246));
    const double C87367 = C83348 * p;
    const double C79149 =
        ((cnst67 - (C87408 * C87374)) + C87439) - (C87367 * cnst3);
    const double C78120 = C79208 + (zAB * C79149);
    const double C78713 = ((cnst593 - (C87408 * cnst1791)) + C87421) - C87414;
    const double cnst1860 = C83801 * cnst0;
    const double C78881 =
        ((cnst660 - ((C83786 * C87408) * cnst3)) + cnst1860) - C87419;
    const double C77867 = C78881 + (zAB * C78713);
    gx[3] += 3 * (C77867 + (yAB * C78120));
    const double C78381 = C78810 + (yAB * C79389);
    const double C78236 = C78881 + (yAB * C79208);
    gx[15] += 3 * (C78236 + (xAB * C78381));
    const double C80626 = -(((C84794 * C87410) + C87470) * cnst3);
    const double cnst1873 = C84794 * cnst0;
    const double cnst1882 = ((C92120 - ((C90030 * C87363) * cnst1)) -
                             ((C90349 * C92022) * cnst38)) *
                            C92022;
    const double cnst1889 =
        (((C90160 * C91961) * cnst69) - ((C89598 * C87363) * cnst1)) -
        (cnst1882 * cnst38);
    const double C85282 = ((C92101 - ((C85312 * C87363) * cnst1)) -
                           ((C89598 * C92022) * cnst38)) +
                          C92172;
    const double C85283 = -(((C85282 * C87360) * cnst1) +
                            (((cnst1889 + C92175) * C92016) * cnst38));
    const double C87475 = C85283 * p;
    const double C87512 = C87475 * cnst3;
    const double C80778 = (cnst1873 - ((C85163 * C87410) * cnst3)) - C87512;
    const double C79764 = C80778 + (zAB * C80626);
    gy[5] += 3 * (C79764 + (yAB * C80019));
    const double cnst1902 = C85178 * cnst3;
    const double C87511 = (C85282 * p) * cnst3;
    const double C80723 = (C87467 - (C87410 * cnst1902)) - C87511;
    const double C80280 = C80723 + (yAB * C81300);
    const double C80135 = C80778 + (yAB * C81119);
    gy[17] += 3 * (C80135 + (xAB * C80280));
    const double cnst1909 = C84885 * cnst0;
    const double C80959 =
        ((cnst1783 - ((C85528 * C87409) * cnst3)) + cnst1909) - C87512;
    const double C80009 = C80959 + (zAB * C81104);
    gy[49] += 3 * (C80009 + (yAB * C80152));
    const double C87471 = C85178 * p;
    const double C81285 =
        ((cnst710 - (C87409 * C87477)) + C87495) - (C87471 * cnst3);
    const double C80873 = ((cnst1164 - (C87409 * cnst1294)) + C87482) - C87511;
    const double C80296 = C80873 + (zAB * C81285);
    gy[25] += 3 * (C80009 + (xAB * C80296));
    const double C83270 =
        ((C92085 - ((C83287 * C87360) * cnst1)) - (C91964 * cnst1683)) +
        ((C83303 - cnst1655) * cnst1);
    const double C87613 =
        ((C92105 - ((C87614 * C87360) * cnst1)) - (C91964 * cnst1703)) +
        ((C87629 - cnst1674) * cnst1);
    const double C92019 = (C87613 * C87608) * cnst38;
    const double C83333 = -(((C83270 * C87363) * cnst1) + (C91969 * C92019));
    const double C87366 = C83333 * p;
    const double C78546 =
        ((cnst282 - (C87408 * cnst1794)) + C87374) - (C87366 * cnst3);
    const double cnst1958 = ((C92123 - ((C88943 * C87360) * cnst1)) -
                             ((C89041 * C92016) * cnst38)) *
                            C92016;
    const double cnst1965 =
        (((C88961 * C91961) * cnst69) - ((C88768 * C87360) * cnst1)) -
        (cnst1958 * cnst38);
    const double cnst1973 =
        (((C88801 * C91961) * cnst69) - ((C88380 * C87360) * cnst1)) -
        (((cnst1965 + C92164) * C92016) * cnst38);
    const double C88425 = cnst1973 + ((C88381 - cnst1694) * cnst1);
    const double C87899 =
        -(((C87613 * C87368) * cnst1) + ((C88425 * C92023) * cnst38));
    const double C83378 = -(((C83270 * C87368) * cnst1) + (C91971 * C92019));
    const double C87384 =
        (-(((C83378 * C87363) * cnst1) + ((C87899 * C92022) * cnst38))) * p;
    const double C78689 =
        ((cnst345 - ((C83486 * C87408) * cnst3)) + C87385) - (C87384 * cnst3);
    const double C77738 = C78689 + (zAB * C78546);
    gx[9] += 3 * (C77738 + (xAB * C78120));
    const double C78237 = C79208 + (yAB * C79260);
    const double C87371 = C83378 * p;
    const double C78594 =
        ((cnst426 - (C87408 * cnst1757)) + C87380) - (C87371 * cnst3);
    gx[45] += 3 * ((C78689 + (yAB * C78594)) + (xAB * C78237));
    const double C92149 = (C83270 - C92019) * cnst92;
    const double C87379 = (C92149 - (((C83378 * C87368) * cnst1) +
                                     ((C87899 * C92023) * cnst38))) *
                          p;
    const double C87415 = C87379 * cnst3;
    const double C78593 =
        ((cnst1320 - ((C83502 * C87408) * cnst3)) + cnst1754) - C87415;
    const double C77663 = C78593 + (zAB * C78594);
    gx[54] += 3 * (C77663 + (xAB * C78263));
    const double C78095 = C78713 + (yAB * C79149);
    const double cnst2019 =
        (-(((C87613 * C87363) * cnst1) + ((C88425 * C92022) * cnst38))) *
        C92022;
    const double C87411 =
        ((C92149 - (((C83333 * C87363) * cnst1) + (cnst2019 * cnst38))) * p) *
        cnst3;
    const double C78545 =
        ((cnst1491 - ((C83409 * C87408) * cnst3)) + cnst1791) - C87411;
    const double C77636 = C78545 + (yAB * C78546);
    gx[0] += 3 * (C77636 + (xAB * C78095));
    const double C79992 = C80626 + (yAB * C81060);
    const double C80458 = -(((C84795 * C87410) + C87457) * cnst3);
    const double C79535 = C80458 + (yAB * C80459);
    gy[2] += 3 * (C79535 + (xAB * C79992));
    const double C85148 =
        ((C92091 - ((C85103 * C87363) * cnst1)) - (C91969 * C92062)) +
        ((C85147 - cnst86) * cnst1);
    const double C89295 =
        ((C92111 - ((C89238 * C87363) * cnst1)) - (C91969 * C92068)) +
        ((C89281 - cnst112) * cnst1);
    const double C92063 = (C89295 * C87608) * cnst38;
    const double C85132 = -(((C85148 * C87360) * cnst1) + (C91964 * C92063));
    const double C87469 = C85132 * p;
    const double C80610 =
        ((cnst593 - (C87409 * cnst438)) + C87453) - (C87469 * cnst3);
    const double C89975 = ((C92119 - ((C89922 * C87363) * cnst1)) -
                           ((C90295 * C92022) * cnst38)) +
                          ((C89908 - cnst216) * cnst1);
    const double C89639 =
        -(((C89295 * C87368) * cnst1) + ((C89975 * C92023) * cnst38));
    const double C85267 = -(((C85148 * C87368) * cnst1) + (C91971 * C92063));
    const double C87481 =
        (-(((C85267 * C87360) * cnst1) + ((C89639 * C92016) * cnst38))) * p;
    const double C80770 =
        ((cnst660 - ((C85163 * C87409) * cnst3)) + C87466) - (C87481 * cnst3);
    const double C79756 = C80770 + (zAB * C80610);
    gy[4] += 3 * (C79756 + (yAB * C80010));
    const double C87474 = C85267 * p;
    const double C80707 =
        ((cnst717 - (C87409 * cnst1902)) + C87477) - (C87474 * cnst3);
    const double C80271 = C80707 + (yAB * C81285);
    const double C80126 = C80770 + (yAB * C81104);
    gy[16] += 3 * (C80126 + (xAB * C80271));
    const double C92171 = (C85148 - C92063) * cnst92;
    const double C87476 = (C92171 - (((C85267 * C87368) * cnst1) +
                                     ((C89639 * C92023) * cnst38))) *
                          p;
    const double C87509 = C87476 * cnst3;
    const double C80706 =
        ((cnst1177 - ((C85282 * C87409) * cnst3)) + cnst1294) - C87509;
    const double C79706 = C80706 + (zAB * C80707);
    gy[19] += 3 * (C79706 + (yAB * C80296));
    const double C79984 = C80610 + (yAB * C81045);
    const double cnst2111 =
        (-(((C89295 * C87360) * cnst1) + ((C89975 * C92016) * cnst38))) *
        C92016;
    const double C87500 =
        ((C92171 - (((C85132 * C87360) * cnst1) + (cnst2111 * cnst38))) * p) *
        cnst3;
    const double C80442 =
        ((cnst1491 - ((C84795 * C87409) * cnst3)) + cnst299) - C87500;
    const double C79526 = C80442 + (yAB * C80443);
    gy[1] += 3 * (C79526 + (xAB * C79984));
    const double C82571 = -(((C86640 * C87408) + C87551) * cnst3);
    const double C81578 = C82571 + (zAB * C82572);
    gz[18] += 3 * (C81578 + (yAB * C82169));
    const double C82371 = -(((C86244 * C87409) + C87537) * cnst3);
    const double C81434 = C82371 + (zAB * C82372);
    gz[55] += 3 * (C81434 + (xAB * C82033));
    const double C86931 =
        ((C92095 - ((C86857 * C87368) * cnst1)) - (C91971 * C92077)) +
        ((C86930 - cnst518) * cnst1);
    const double C90853 =
        ((C92114 - ((C90783 * C87368) * cnst1)) - (C91971 * C92081)) +
        ((C90825 - cnst506) * cnst1);
    const double C92078 = (C90853 * C87608) * cnst38;
    const double C86915 = -(((C86931 * C87360) * cnst1) + (C91964 * C92078));
    const double C87562 = C86915 * p;
    const double C82723 =
        ((cnst1305 - (C87410 * cnst858)) + C87536) - (C87562 * cnst3);
    const double C82041 = C82723 + (zAB * C83052);
    const double C91538 = ((C92120 - ((C91471 * C87368) * cnst1)) -
                           ((C91788 * C92023) * cnst38)) +
                          ((C91457 - cnst548) * cnst1);
    const double C91108 =
        -(((C90853 * C87363) * cnst1) + ((C91538 * C92022) * cnst38));
    const double C86974 = -(((C86931 * C87363) * cnst1) + (C91969 * C92078));
    const double C87566 =
        (-(((C86974 * C87360) * cnst1) + ((C91108 * C92016) * cnst38))) * p;
    const double C82848 =
        ((cnst1783 - ((C86886 * C87410) * cnst3)) + C87542) - (C87566 * cnst3);
    const double C81899 = C82848 + (zAB * C83000);
    gz[50] += 3 * (C81899 + (yAB * C82041));
    const double C87563 = C86974 * p;
    const double C82769 =
        ((cnst1164 - (C87410 * cnst751)) + C87553) - (C87563 * cnst3);
    const double C82185 = C82769 + (zAB * C83181);
    gz[26] += 3 * (C81899 + (xAB * C82185));
    const double C92182 = (C86931 - C92078) * cnst92;
    const double C87554 = (C92182 - (((C86974 * C87363) * cnst1) +
                                     ((C91108 * C92022) * cnst38))) *
                          p;
    const double C87590 = C87554 * cnst3;
    const double C82603 =
        ((cnst1177 - ((C86640 * C87410) * cnst3)) + cnst718) - C87590;
    const double C81596 = C82603 + (zAB * C82604);
    gz[20] += 3 * (C81596 + (yAB * C82185));
    const double cnst2206 =
        (-(((C90853 * C87360) * cnst1) + ((C91538 * C92016) * cnst38))) *
        C92016;
    const double C87581 =
        ((C92182 - (((C86915 * C87360) * cnst1) + (cnst2206 * cnst38))) * p) *
        cnst3;
    const double C82387 =
        ((cnst1320 - ((C86244 * C87410) * cnst3)) + cnst850) - C87581;
    const double C81443 = C82387 + (zAB * C82388);
    gz[56] += 3 * (C81443 + (xAB * C82041));
    const double C87944 = ((C87914 - cnst928) * cnst1) -
                          (((C87871 * C87368) * cnst1) + (C91971 * C92051));
    const double C92031 = (C87944 * C87608) * cnst38;
    const double C84205 = ((C84204 - cnst942) * cnst1) -
                          (((C84130 * C87368) * cnst1) + (C91971 * C92028));
    const double C84189 =
        (C92102 - ((C84205 * C87360) * cnst1)) - (C91964 * C92031);
    const double C87434 = (C84189 * p) * cnst3;
    const double C78961 = (C87380 - (C87410 * cnst1754)) - C87434;
    const double C78279 = C78961 + (zAB * C79290);
    const double C88635 =
        ((C88579 - cnst973) * cnst1) -
        (((C88565 * C87368) * cnst1) + ((C88902 * C92023) * cnst38));
    const double C88203 =
        -(((C87944 * C87363) * cnst1) + ((C88635 * C92022) * cnst38));
    const double C92038 =
        (-(((C88255 * C87363) * cnst1) + ((C88631 * C92740) * cnst51))) *
        C91961;
    const double C92104 = C92038 * cnst69;
    const double C84249 = -(((C84205 * C87363) * cnst1) + (C91969 * C92031));
    const double C87406 = ((C92104 - ((C84249 * C87360) * cnst1)) -
                           ((C88203 * C92016) * cnst38)) *
                          p;
    const double C87437 = C87406 * cnst3;
    const double C79086 = (C87385 - ((C84160 * C87410) * cnst3)) - C87437;
    const double C78137 = C79086 + (zAB * C79238);
    gx[50] += 3 * (C78137 + (yAB * C78279));
    const double C87403 = C84249 * p;
    const double C79007 = (C87395 - (C87410 * cnst1147)) - (C87403 * cnst3);
    const double C78423 = C79007 + (zAB * C79419);
    gx[26] += 3 * (C78137 + (xAB * C78423));
    const double C92152 = (C84205 - C92031) * cnst92;
    const double C87396 = (C92152 - (((C84249 * C87363) * cnst1) +
                                     ((C88203 * C92022) * cnst38))) *
                          p;
    const double C87428 = C87396 * cnst3;
    const double C78841 = (cnst1114 - ((C83908 * C87410) * cnst3)) - C87428;
    const double C77834 = C78841 + (zAB * C78842);
    gx[20] += 3 * (C77834 + (yAB * C78423));
    const double C87827 = ((C87811 - cnst1013) * cnst1) -
                          (((C87768 * C87363) * cnst1) + (C91969 * C92049));
    const double C92027 = (C87827 * C87608) * cnst38;
    const double C83771 = ((C83770 - cnst895) * cnst1) -
                          (((C83725 * C87363) * cnst1) + (C91969 * C92024));
    const double C83755 =
        (C92098 - ((C83771 * C87360) * cnst1)) - (C91964 * C92027);
    const double C87423 = (C83755 * p) * cnst3;
    const double C78729 = (C87374 - (C87409 * cnst1791)) - C87423;
    const double C88509 =
        ((C88468 - cnst1034) * cnst1) -
        (((C88454 * C87363) * cnst1) + ((C88846 * C92022) * cnst38));
    const double C88176 =
        -(((C87827 * C87368) * cnst1) + ((C88509 * C92023) * cnst38));
    const double C92034 =
        (-(((C87996 * C87368) * cnst1) + ((C88505 * C92742) * cnst51))) *
        C91961;
    const double C92100 = C92034 * cnst69;
    const double C83892 = -(((C83771 * C87368) * cnst1) + (C91971 * C92027));
    const double C87398 = ((C92100 - ((C83892 * C87360) * cnst1)) -
                           ((C88176 * C92016) * cnst38)) *
                          p;
    const double C87431 = C87398 * cnst3;
    const double C78889 = (C87385 - ((C83786 * C87409) * cnst3)) - C87431;
    const double C77875 = C78889 + (zAB * C78729);
    gx[4] += 3 * (C77875 + (yAB * C78129));
    const double C87392 = C83892 * p;
    const double C78826 = (C87395 - (C87409 * cnst1114)) - (C87392 * cnst3);
    const double C78390 = C78826 + (yAB * C79404);
    const double C78245 = C78889 + (yAB * C79223);
    gx[16] += 3 * (C78245 + (xAB * C78390));
    const double C92150 = (C83771 - C92027) * cnst92;
    const double C87394 = (C92150 - (((C83892 * C87368) * cnst1) +
                                     ((C88176 * C92023) * cnst38))) *
                          p;
    const double C87427 = C87394 * cnst3;
    const double C78825 = (cnst1147 - ((C83908 * C87409) * cnst3)) - C87427;
    const double C77825 = C78825 + (zAB * C78826);
    gx[19] += 3 * (C77825 + (yAB * C78415));
    const double C92173 = (C85573 - C92065) * cnst92;
    const double cnst2351 =
        (-(((C89410 * C87360) * cnst1) + ((C90097 * C92016) * cnst38))) *
        C92016;
    const double C87505 =
        ((C92173 - (((C85557 * C87360) * cnst1) + (cnst2351 * cnst38))) * p) *
        cnst3;
    const double C80506 = (cnst427 - ((C84886 * C87410) * cnst3)) - C87505;
    const double C79562 = C80506 + (zAB * C80507);
    gy[56] += 3 * (C79562 + (xAB * C80160));
    const double C89104 = ((C89089 - cnst290) * cnst1) -
                          (((C89090 * C87360) * cnst1) + (C91964 * cnst359));
    const double C92060 = (C89104 * C87608) * cnst38;
    const double C84657 = ((C84689 - cnst248) * cnst1) -
                          (((C84674 * C87360) * cnst1) + (C91964 * cnst294));
    const double C84719 =
        (C92084 - ((C84657 * C87363) * cnst1)) - (C91969 * C92060);
    const double C87497 = (C84719 * p) * cnst3;
    const double C80427 = (C87453 - (C87408 * cnst299)) - C87497;
    const double cnst2386 =
        (-(((C90396 * C87360) * cnst1) + ((C90486 * C92016) * cnst38))) *
        C92016;
    const double cnst2392 =
        ((C92177 - (((C90239 * C87360) * cnst1) + (cnst2386 * cnst38))) *
         C92016) *
        cnst38;
    const double C89879 =
        ((C89851 - cnst355) * cnst1) - (((C89865 * C87360) * cnst1) + cnst2392);
    const double C89367 =
        -(((C89104 * C87368) * cnst1) + ((C89879 * C92023) * cnst38));
    const double C92066 =
        (-(((C87606 * C87368) * cnst1) + ((C88421 * C92742) * cnst51))) *
        C91961;
    const double C92130 = C92066 * cnst69;
    const double C84764 = -(((C84657 * C87368) * cnst1) + (C91971 * C92060));
    const double C87465 = ((C92130 - ((C84764 * C87363) * cnst1)) -
                           ((C89367 * C92022) * cnst38)) *
                          p;
    const double C87507 = C87465 * cnst3;
    const double C80570 = (C87466 - ((C84870 * C87408) * cnst3)) - C87507;
    const double C79619 = C80570 + (zAB * C80427);
    gy[9] += 3 * (C79619 + (xAB * C80001));
    const double C80118 = C81089 + (yAB * C81141);
    const double C87450 = C84764 * p;
    const double C80475 = (C87460 - (C87408 * cnst427)) - (C87450 * cnst3);
    gy[45] += 3 * ((C80570 + (yAB * C80475)) + (xAB * C80118));
    const double C92170 = (C84657 - C92060) * cnst92;
    const double C87459 = (C92170 - (((C84764 * C87368) * cnst1) +
                                     ((C89367 * C92023) * cnst38))) *
                          p;
    const double C87502 = C87459 * cnst3;
    const double C80474 = (cnst1197 - ((C84886 * C87408) * cnst3)) - C87502;
    const double C79544 = C80474 + (zAB * C80475);
    gy[54] += 3 * (C79544 + (xAB * C80144));
    const double C81865 = C82491 + (yAB * C82926);
    const double C92180 = (C86506 - C92076) * cnst92;
    const double cnst2442 =
        (-(((C90739 * C87360) * cnst1) + ((C91416 * C92016) * cnst38))) *
        C92016;
    const double C87576 =
        ((C92180 - (((C86490 * C87360) * cnst1) + (cnst2442 * cnst38))) * p) *
        cnst3;
    const double C82323 = (cnst786 - ((C86153 * C87409) * cnst3)) - C87576;
    const double C81407 = C82323 + (yAB * C82324);
    gz[1] += 3 * (C81407 + (xAB * C81865));
    const double C81857 = C82475 + (yAB * C82911);
    const double C92179 = (C86015 - C92073) * cnst92;
    const double cnst2458 =
        (-(((C90549 * C87363) * cnst1) + ((C91321 * C92022) * cnst38))) *
        C92022;
    const double C87575 =
        ((C92179 - (((C86077 * C87363) * cnst1) + (cnst2458 * cnst38))) * p) *
        cnst3;
    const double C82307 = (cnst612 - ((C86153 * C87408) * cnst3)) - C87575;
    const double C81398 = C82307 + (yAB * C82308);
    gz[0] += 3 * (C81398 + (xAB * C81857));
    const double cnst2473 = ((C92116 - ((C87944 * C87360) * cnst1)) -
                             ((C88635 * C92016) * cnst38)) *
                            C92016;
    const double cnst2480 =
        (-(((C88255 * C87360) * cnst1) + ((C88631 * C92737) * cnst51))) *
        C91961;
    const double cnst2485 =
        ((cnst2480 * cnst69) - ((C84189 * C87360) * cnst1)) -
        (cnst2473 * cnst38);
    const double C87416 = ((cnst2485 + C92152) * p) * cnst3;
    const double C78625 = (cnst1757 - ((C83502 * C87410) * cnst3)) - C87416;
    const double C77681 = C78625 + (zAB * C78626);
    gx[56] += 3 * (C77681 + (xAB * C78279));
    const double C78103 = C78729 + (yAB * C79164);
    const double cnst2497 = ((C92112 - ((C87827 * C87360) * cnst1)) -
                             ((C88509 * C92016) * cnst38)) *
                            C92016;
    const double cnst2504 =
        (-(((C87996 * C87360) * cnst1) + ((C88505 * C92737) * cnst51))) *
        C91961;
    const double cnst2509 =
        ((cnst2504 * cnst69) - ((C83755 * C87360) * cnst1)) -
        (cnst2497 * cnst38);
    const double C87412 = ((cnst2509 + C92150) * p) * cnst3;
    const double C78561 = (cnst1794 - ((C83409 * C87409) * cnst3)) - C87412;
    const double C77645 = C78561 + (yAB * C78562);
    gx[1] += 3 * (C77645 + (xAB * C78103));
    const double C85343 = ((C92104 - ((C85616 * C87363) * cnst1)) -
                           ((C89666 * C92022) * cnst38)) +
                          C92173;
    const double C87510 = (C85343 * p) * cnst3;
    const double C80722 = (cnst1902 - ((C85282 * C87410) * cnst3)) - C87510;
    const double C79715 = C80722 + (zAB * C80723);
    gy[20] += 3 * (C79715 + (yAB * C80304));
    const double C79976 = C80594 + (yAB * C81030);
    const double cnst2532 = ((C92108 - ((C89104 * C87363) * cnst1)) -
                             ((C89879 * C92022) * cnst38)) *
                            C92022;
    const double cnst2539 =
        (-(((C87606 * C87363) * cnst1) + ((C88421 * C92740) * cnst51))) *
        C91961;
    const double cnst2544 =
        ((cnst2539 * cnst69) - ((C84719 * C87363) * cnst1)) -
        (cnst2532 * cnst38);
    const double C87499 = ((cnst2544 + C92170) * p) * cnst3;
    const double C80426 = (cnst438 - ((C84795 * C87408) * cnst3)) - C87499;
    const double C79517 = C80426 + (yAB * C80427);
    gy[0] += 3 * (C79517 + (xAB * C79976));
    const double C86671 = ((C92100 - ((C86625 * C87368) * cnst1)) -
                           ((C91081 * C92023) * cnst38)) +
                          C92180;
    const double C87589 = (C86671 * p) * cnst3;
    const double C82587 = (cnst751 - ((C86640 * C87409) * cnst3)) - C87589;
    const double C81587 = C82587 + (zAB * C82588);
    gz[19] += 3 * (C81587 + (yAB * C82177));
    const double cnst2557 = (C83737 * de) * cnst3;
    const double C82515 = (cnst2557 - ((C86461 * C87410) * cnst3)) - C87586;
    const double C83830 = ((C92283 - cnst63) * cnst1) -
                          (((C83737 * C87363) * cnst1) + (C91969 * C92739));
    const double cnst2569 = (C83830 * de) * cnst3;
    const double C82556 = (cnst2569 - ((C86506 * C87410) * cnst3)) - C87588;
    const double C81570 = C82556 + (yAB * C82515);
    const double cnst2581 =
        ((-(((C83830 * C87360) * cnst1) + ((C87996 * C92737) * cnst51))) * de) *
        cnst3;
    const double C81621 =
        ((cnst2581 - ((C86490 * C87410) * cnst3)) - C87592) + (yAB * C82507);
    const double C34519 = C81621 + (xAB * C81570);
    const double cnst2587 = (C83299 * de) * cnst3;
    const double C82299 = (cnst2587 - ((C86032 * C87410) * cnst3)) - C87574;
    const double C81417 = C82340 + (yAB * C82299);
    const double C83283 = ((C92221 - cnst262) * cnst1) -
                          (((C83299 * C87360) * cnst1) + (C91964 * cnst278));
    const double cnst2600 = (C83283 * de) * cnst3;
    const double C82291 = (cnst2600 - ((C86015 * C87410) * cnst3)) - C87573;
    const double cnst2611 =
        ((-(((C83283 * C87363) * cnst1) + ((C87606 * C92740) * cnst51))) * de) *
        cnst3;
    const double C82419 = (cnst2611 - ((C86077 * C87410) * cnst3)) - C87583;
    const double C24619 = (C82419 + (yAB * C82291)) + (xAB * C81417);
    gz[62] += (1.5 * C24619) - (1.5 * C34519);
    const double C51019 = C81621 + (yAB * C81873);
    const double C49369 =
        (C82419 + (xAB * C82340)) + (xAB * (C82340 + (xAB * C82941)));
    gz[14] += (1.5 * C49369) - (1.5 * C51019);
    const double C86245 = ((C92130 - ((C86122 * C87368) * cnst1)) -
                           ((C90811 * C92023) * cnst38)) +
                          C92179;
    const double C87580 = (C86245 * p) * cnst3;
    const double C82355 = (cnst858 - ((C86244 * C87408) * cnst3)) - C87580;
    const double C81425 = C82355 + (zAB * C82356);
    gz[54] += 3 * (C81425 + (xAB * C82025));
    const double C78609 = -(((C83502 * C87409) + C87381) * cnst3);
    const double C77672 = C78609 + (zAB * C78610);
    gx[55] += 3 * (C77672 + (xAB * C78271));
    const double C78111 = C78745 + (yAB * C79179);
    const double C78577 = -(((C83409 * C87410) + C87377) * cnst3);
    const double C77654 = C78577 + (yAB * C78578);
    gx[2] += 3 * (C77654 + (xAB * C78111));
    const double C80690 = -(((C85282 * C87408) + C87475) * cnst3);
    const double C79697 = C80690 + (zAB * C80691);
    gy[18] += 3 * (C79697 + (yAB * C80288));
    const double C78753 = -(((C83725 * C87410) + C87389) * cnst3);
    const double C77835 = C78842 + (zAB * C78753);
    const double C35803 = C77883 + (xAB * C77835);
    const double C78537 = -(((C83287 * C87410) + C87372) * cnst3);
    const double C77682 = C78626 + (zAB * C78537);
    const double C78529 = -(((C83270 * C87410) + C87371) * cnst3);
    const double C87418 = C83270 * cnst0;
    const double C78681 = (C87418 - ((C83378 * C87410) * cnst3)) - C87415;
    const double C25903 = (C78681 + (zAB * C78529)) + (xAB * C77682);
    gx[71] += (1.5 * C25903) - (1.5 * C35803);
    const double C60553 = C78254 + (yAB * C78255);
    const double C58903 =
        (C78681 + (xAB * C78626)) + (xAB * (C78626 + (xAB * C79290)));
    gx[59] += (1.5 * C58903) - (1.5 * C60553);
    const double C80418 = -(((C84674 * C87410) + C87451) * cnst3);
    const double C79563 = C80507 + (zAB * C80418);
    const double C27736 = C79635 + (yAB * C79563);
    const double C80634 = -(((C85103 * C87410) + C87471) * cnst3);
    const double C79716 = C80723 + (zAB * C80634);
    const double C80675 = -(((C85148 * C87410) + C87474) * cnst3);
    const double C87480 = C85148 * cnst0;
    const double C80802 = (C87480 - ((C85267 * C87410) * cnst3)) - C87509;
    const double C37636 = (C80802 + (zAB * C80675)) + (yAB * C79716);
    gy[65] += (1.5 * C27736) - (1.5 * C37636);
    const double C68986 =
        (C80586 + (xAB * C81119)) + (xAB * (C81119 + (xAB * C81300)));
    const double C70636 = (C80802 + (yAB * C80723)) + (yAB * C80280);
    gy[29] += (1.5 * C68986) - (1.5 * C70636);
    const double C78721 = (cnst2557 - ((C83725 * C87408) * cnst3)) - C87422;
    const double C77817 = C78810 + (zAB * C78721);
    const double C34703 = C77867 + (xAB * C77817);
    const double C78503 =
        ((cnst2587 - ((C83287 * C87408) * cnst3)) + (C83303 * cnst3)) -
        (C91965 * C87418);
    const double C77664 = C78594 + (zAB * C78503);
    const double C83269 =
        ((C92084 - ((C83270 * C87360) * cnst1)) - (C91964 * C92019)) +
        ((3 * (C83287 - cnst1683)) * cnst92);
    const double C78495 =
        ((cnst2600 - ((C83270 * C87408) * cnst3)) + (3 * C87413)) -
        ((C83269 * p) * cnst3);
    const double cnst2737 =
        ((-(((C83283 * C87368) * cnst1) + ((C87606 * C92742) * cnst51))) * de) *
        cnst3;
    const double C87644 = ((C92108 - ((C87613 * C87360) * cnst1)) -
                           ((C88425 * C92016) * cnst38)) +
                          ((3 * (C87614 - cnst1703)) * cnst92);
    const double C87370 =
        (-(((C83269 * C87368) * cnst1) + ((C87644 * C92023) * cnst38))) * p;
    const double C78665 =
        ((cnst2737 - ((C83378 * C87408) * cnst3)) + (3 * cnst1811)) -
        (C87370 * cnst3);
    const double C24803 = (C78665 + (zAB * C78495)) + (xAB * C77664);
    gx[69] += (1.5 * C24803) - (1.5 * C34703);
    const double C59453 = C78236 + (yAB * C78237);
    const double C57803 =
        (C78665 + (xAB * C78594)) + (xAB * (C78594 + (xAB * C79260)));
    gx[57] += (1.5 * C57803) - (1.5 * C59453);
    const double C80401 = (cnst2587 - ((C84674 * C87409) * cnst3)) - C87498;
    const double C79554 = C80491 + (zAB * C80401);
    const double C27186 = C79627 + (yAB * C79554);
    const double C80618 =
        ((cnst2557 - ((C85103 * C87409) * cnst3)) + (C85147 * cnst3)) -
        (C91965 * C87480);
    const double C79707 = C80707 + (zAB * C80618);
    const double C85193 =
        ((C92098 - ((C85148 * C87363) * cnst1)) - (C91969 * C92063)) +
        (3 * cnst303);
    const double C80659 =
        ((cnst2569 - ((C85148 * C87409) * cnst3)) + (3 * C87467)) -
        ((C85193 * p) * cnst3);
    const double cnst2799 =
        ((-(((C83830 * C87368) * cnst1) + ((C87996 * C92742) * cnst51))) * de) *
        cnst3;
    const double C89545 = ((C92112 - ((C89295 * C87363) * cnst1)) -
                           ((C89975 * C92022) * cnst38)) +
                          (3 * cnst373);
    const double C87473 =
        (-(((C85193 * C87368) * cnst1) + ((C89545 * C92023) * cnst38))) * p;
    const double C80794 =
        ((cnst2799 - ((C85267 * C87409) * cnst3)) + (3 * cnst442)) -
        (C87473 * cnst3);
    const double C37086 = (C80794 + (zAB * C80659)) + (yAB * C79707);
    gy[64] += (1.5 * C27186) - (1.5 * C37086);
    const double C68436 =
        (C80578 + (xAB * C81104)) + (xAB * (C81104 + (xAB * C81285)));
    const double C70086 = (C80794 + (yAB * C80707)) + (yAB * C80271);
    gy[28] += (1.5 * C68436) - (1.5 * C70086);
    const double C78520 = -(((C83287 * C87409) + C87367) * cnst3);
    const double C77646 = C78562 + (yAB * C78520);
    const double C78512 = -(((C83270 * C87409) + C87366) * cnst3);
    const double C78649 = (C87418 - ((C83333 * C87409) * cnst3)) - C87411;
    const double C23703 = (C78649 + (yAB * C78512)) + (xAB * C77646);
    const double C87430 = C83771 * cnst0;
    const double C78737 =
        ((C83770 * cnst3) - ((C83725 * C87409) * cnst3)) - (C91965 * C87430);
    const double C83817 =
        (3 * cnst1797) - (((C83771 * C87363) * cnst1) + (C91969 * C92027));
    const double C78778 =
        ((3 * C87421) - ((C83771 * C87409) * cnst3)) - ((C83817 * p) * cnst3);
    const double C77799 = C78778 + (yAB * C78737);
    const double C88081 = (3 * cnst1815) - (((C87827 * C87363) * cnst1) +
                                            ((C88509 * C92022) * cnst38));
    const double C88077 = (3 * cnst1518) - (((C87996 * C87363) * cnst1) +
                                            ((C88505 * C92740) * cnst51));
    const double C92099 = (C88077 * C91961) * cnst69;
    const double C87390 = ((C92099 - ((C83817 * C87360) * cnst1)) -
                           ((C88081 * C92016) * cnst38)) *
                          p;
    const double C87424 = C87390 * cnst3;
    const double C77851 =
        (((3 * cnst1053) - ((C83755 * C87409) * cnst3)) - C87424) +
        (yAB * C78729);
    const double C33603 = C77851 + (xAB * C77799);
    gx[61] += (1.5 * C23703) - (1.5 * C33603);
    const double C48453 =
        (C78649 + (xAB * C78562)) + (xAB * (C78562 + (xAB * C79164)));
    const double C50103 = C77851 + (yAB * C78103);
    gx[13] += (1.5 * C48453) - (1.5 * C50103);
    const double C77673 = C78610 + (zAB * C78520);
    const double C27003 = C77746 + (yAB * C77673);
    const double C77826 = C78826 + (zAB * C78737);
    const double C87391 =
        (-(((C83817 * C87368) * cnst1) + ((C88081 * C92023) * cnst38))) * p;
    const double C78913 =
        ((3 * cnst1860) - ((C83892 * C87409) * cnst3)) - (C87391 * cnst3);
    const double C36903 = (C78913 + (zAB * C78778)) + (yAB * C77826);
    gx[64] += (1.5 * C27003) - (1.5 * C36903);
    const double C68253 =
        (C78697 + (xAB * C79223)) + (xAB * (C79223 + (xAB * C79404)));
    const double C69903 = (C78913 + (yAB * C78826)) + (yAB * C78390);
    gx[28] += (1.5 * C68253) - (1.5 * C69903);
    const double C26453 = C77738 + (yAB * C77664);
    const double C78762 = (cnst2569 - ((C83771 * C87408) * cnst3)) - C87423;
    const double C78905 = (cnst2799 - ((C83892 * C87408) * cnst3)) - C87431;
    const double C36353 = (C78905 + (zAB * C78762)) + (yAB * C77817);
    gx[63] += (1.5 * C26453) - (1.5 * C36353);
    const double C67703 =
        (C78689 + (xAB * C79208)) + (xAB * (C79208 + (xAB * C79389)));
    const double C69353 = (C78905 + (yAB * C78810)) + (yAB * C78381);
    gx[27] += (1.5 * C67703) - (1.5 * C69353);
    const double C27553 = C77754 + (yAB * C77682);
    const double C78794 = -(((C83771 * C87410) + C87392) * cnst3);
    const double C78921 = (C87430 - ((C83892 * C87410) * cnst3)) - C87427;
    const double C37453 = (C78921 + (zAB * C78794)) + (yAB * C77835);
    gx[65] += (1.5 * C27553) - (1.5 * C37453);
    const double C68803 =
        (C78705 + (xAB * C79238)) + (xAB * (C79238 + (xAB * C79419)));
    const double C70453 = (C78921 + (yAB * C78842)) + (yAB * C78399);
    gx[29] += (1.5 * C68803) - (1.5 * C70453);
    const double C35436 = C79756 + (xAB * C79707);
    const double C80393 = (cnst2600 - ((C84657 * C87409) * cnst3)) - C87497;
    const double C80554 = (cnst2737 - ((C84764 * C87409) * cnst3)) - C87507;
    const double C25536 = (C80554 + (zAB * C80393)) + (xAB * C79554);
    gy[70] += (1.5 * C25536) - (1.5 * C35436);
    const double C60186 = C80126 + (yAB * C80127);
    const double C58536 =
        (C80554 + (xAB * C80491)) + (xAB * (C80491 + (xAB * C81156)));
    gy[58] += (1.5 * C58536) - (1.5 * C60186);
    const double C35986 = C79764 + (xAB * C79716);
    const double C80410 = -(((C84657 * C87410) + C87450) * cnst3);
    const double C87464 = C84657 * cnst0;
    const double C80562 = (C87464 - ((C84764 * C87410) * cnst3)) - C87502;
    const double C26086 = (C80562 + (zAB * C80410)) + (xAB * C79563);
    gy[71] += (1.5 * C26086) - (1.5 * C35986);
    const double C60736 = C80135 + (yAB * C80136);
    const double C59086 =
        (C80562 + (xAB * C80507)) + (xAB * (C80507 + (xAB * C81171)));
    gy[59] += (1.5 * C59086) - (1.5 * C60736);
    const double C80602 = -(((C85103 * C87408) + C87468) * cnst3);
    const double C80643 = -(((C85148 * C87408) + C87469) * cnst3);
    const double C79671 = C80643 + (yAB * C80602);
    const double C79724 =
        ((C87480 - ((C85132 * C87408) * cnst3)) - C87500) + (yAB * C80594);
    const double C33236 = C79724 + (xAB * C79671);
    const double C80384 =
        ((C84689 * cnst3) - ((C84674 * C87408) * cnst3)) - (C91965 * C87464);
    const double C79518 = C80427 + (yAB * C80384);
    const double C84658 = ((3 * (C84674 - cnst294)) * cnst92) -
                          (((C84657 * C87360) * cnst1) + (C91964 * C92060));
    const double C80376 =
        ((3 * C87455) - ((C84657 * C87408) * cnst3)) - ((C84658 * p) * cnst3);
    const double C89118 =
        ((3 * (C89090 - cnst359)) * cnst92) -
        (((C89104 * C87360) * cnst1) + ((C89879 * C92016) * cnst38));
    const double C87640 =
        ((3 * (C87625 - cnst338)) * cnst92) -
        (((C87606 * C87360) * cnst1) + ((C88421 * C92737) * cnst51));
    const double C92086 = (C87640 * C91961) * cnst69;
    const double C87446 = ((C92086 - ((C84658 * C87363) * cnst1)) -
                           ((C89118 * C92022) * cnst38)) *
                          p;
    const double C87496 = C87446 * cnst3;
    const double C80522 =
        ((3 * cnst1369) - ((C84719 * C87408) * cnst3)) - C87496;
    const double C23336 = (C80522 + (yAB * C80376)) + (xAB * C79518);
    gy[60] += (1.5 * C23336) - (1.5 * C33236);
    const double C49736 = C79724 + (yAB * C79976);
    const double C48086 =
        (C80522 + (xAB * C80427)) + (xAB * (C80427 + (xAB * C81030)));
    gy[12] += (1.5 * C48086) - (1.5 * C49736);
    const double C79698 = C80691 + (zAB * C80602);
    const double C34886 = C79748 + (xAB * C79698);
    const double C79545 = C80475 + (zAB * C80384);
    const double C87449 =
        (-(((C84658 * C87368) * cnst1) + ((C89118 * C92023) * cnst38))) * p;
    const double C80546 =
        ((3 * cnst318) - ((C84764 * C87408) * cnst3)) - (C87449 * cnst3);
    const double C24986 = (C80546 + (zAB * C80376)) + (xAB * C79545);
    gy[69] += (1.5 * C24986) - (1.5 * C34886);
    const double C59636 = C80117 + (yAB * C80118);
    const double C57986 =
        (C80546 + (xAB * C80475)) + (xAB * (C80475 + (xAB * C81141)));
    gy[57] += (1.5 * C57986) - (1.5 * C59636);
    const double C82282 = -(((C86032 * C87409) + C87524) * cnst3);
    const double C81435 = C82372 + (zAB * C82282);
    const double C27369 = C81508 + (yAB * C81435);
    const double C87556 = C86506 * cnst0;
    const double C82499 =
        ((C86505 * cnst3) - ((C86461 * C87409) * cnst3)) - (C91965 * C87556);
    const double C81588 = C82588 + (zAB * C82499);
    const double C86551 =
        (3 * cnst1492) - (((C86506 * C87363) * cnst1) + (C91969 * C92076));
    const double C82540 =
        ((3 * C87543) - ((C86506 * C87409) * cnst3)) - ((C86551 * p) * cnst3);
    const double C90987 = (3 * cnst1505) - (((C90739 * C87363) * cnst1) +
                                            ((C91416 * C92022) * cnst38));
    const double C87549 = ((C92099 - ((C86551 * C87368) * cnst1)) -
                           ((C90987 * C92023) * cnst38)) *
                          p;
    const double C87587 = C87549 * cnst3;
    const double C82675 =
        ((3 * cnst1556) - ((C86625 * C87409) * cnst3)) - C87587;
    const double C37269 = (C82675 + (zAB * C82540)) + (yAB * C81588);
    gz[64] += (1.5 * C27369) - (1.5 * C37269);
    const double C68619 =
        (C82459 + (xAB * C82985)) + (xAB * (C82985 + (xAB * C83166)));
    const double C70269 = (C82675 + (yAB * C82588)) + (yAB * C82152);
    gz[28] += (1.5 * C68619) - (1.5 * C70269);
    const double C81561 = C82540 + (yAB * C82499);
    const double C87548 =
        (-(((C86551 * C87360) * cnst1) + ((C90987 * C92016) * cnst38))) * p;
    const double C81613 =
        (((3 * cnst645) - ((C86490 * C87409) * cnst3)) - (C87548 * cnst3)) +
        (yAB * C82491);
    const double C33969 = C81613 + (xAB * C81561);
    const double C81408 = C82324 + (yAB * C82282);
    const double C82274 = -(((C86015 * C87409) + C87523) * cnst3);
    const double C87540 = C86015 * cnst0;
    const double C82411 = (C87540 - ((C86077 * C87409) * cnst3)) - C87575;
    const double C24069 = (C82411 + (yAB * C82274)) + (xAB * C81408);
    gz[61] += (1.5 * C24069) - (1.5 * C33969);
    const double C50469 = C81613 + (yAB * C81865);
    const double C48819 =
        (C82411 + (xAB * C82324)) + (xAB * (C82324 + (xAB * C82926)));
    gz[13] += (1.5 * C48819) - (1.5 * C50469);
    const double C82483 = -(((C86461 * C87408) + C87544) * cnst3);
    const double C82524 = -(((C86506 * C87408) + C87545) * cnst3);
    const double C81552 = C82524 + (yAB * C82483);
    const double C81605 =
        ((C87556 - ((C86490 * C87408) * cnst3)) - C87576) + (yAB * C82475);
    const double C33419 = C81605 + (xAB * C81552);
    const double C82265 =
        ((C86047 * cnst3) - ((C86032 * C87408) * cnst3)) - (C91965 * C87540);
    const double C81399 = C82308 + (yAB * C82265);
    const double C86016 = ((3 * (C86032 - cnst783)) * cnst92) -
                          (((C86015 * C87360) * cnst1) + (C91964 * C92073));
    const double C82257 =
        ((3 * C87531) - ((C86015 * C87408) * cnst3)) - ((C86016 * p) * cnst3);
    const double C90563 =
        ((3 * (C90535 - cnst800)) * cnst92) -
        (((C90549 * C87360) * cnst1) + ((C91321 * C92016) * cnst38));
    const double C87522 =
        (-(((C86016 * C87363) * cnst1) + ((C90563 * C92022) * cnst38))) * p;
    const double C82403 =
        ((3 * cnst815) - ((C86077 * C87408) * cnst3)) - (C87522 * cnst3);
    const double C23519 = (C82403 + (yAB * C82257)) + (xAB * C81399);
    gz[60] += (1.5 * C23519) - (1.5 * C33419);
    const double C49919 = C81605 + (yAB * C81857);
    const double C48269 =
        (C82403 + (xAB * C82308)) + (xAB * (C82308 + (xAB * C82911)));
    gz[12] += (1.5 * C48269) - (1.5 * C49919);
    const double C81579 = C82572 + (zAB * C82483);
    const double C35069 = C81629 + (xAB * C81579);
    const double C81426 = C82356 + (zAB * C82265);
    const double C87525 = ((C92086 - ((C86016 * C87368) * cnst1)) -
                           ((C90563 * C92023) * cnst38)) *
                          p;
    const double C87572 = C87525 * cnst3;
    const double C82427 =
        ((3 * cnst1538) - ((C86122 * C87408) * cnst3)) - C87572;
    const double C25169 = (C82427 + (zAB * C82257)) + (xAB * C81426);
    gz[69] += (1.5 * C25169) - (1.5 * C35069);
    const double C59819 = C81998 + (yAB * C81999);
    const double C58169 =
        (C82427 + (xAB * C82356)) + (xAB * (C82356 + (xAB * C83022)));
    gz[57] += (1.5 * C58169) - (1.5 * C59819);
    const double C77637 = C78546 + (yAB * C78503);
    const double C87365 =
        (-(((C83269 * C87363) * cnst1) + ((C87644 * C92022) * cnst38))) * p;
    const double C78641 =
        ((cnst2611 - ((C83333 * C87408) * cnst3)) + (3 * cnst1718)) -
        (C87365 * cnst3);
    const double C23153 = (C78641 + (yAB * C78495)) + (xAB * C77637);
    const double C77790 = C78762 + (yAB * C78721);
    const double C77843 =
        (((cnst2581 - ((C83755 * C87408) * cnst3)) + C87430) - C87412) +
        (yAB * C78713);
    const double C33053 = C77843 + (xAB * C77790);
    gx[60] += (1.5 * C23153) - (1.5 * C33053);
    const double C47903 =
        (C78641 + (xAB * C78546)) + (xAB * (C78546 + (xAB * C79149)));
    const double C49553 = C77843 + (yAB * C78095);
    gx[12] += (1.5 * C47903) - (1.5 * C49553);
    const double C79680 = C80659 + (yAB * C80618);
    const double C87472 =
        (-(((C85193 * C87360) * cnst1) + ((C89545 * C92016) * cnst38))) * p;
    const double C80746 =
        ((cnst2581 - ((C85132 * C87409) * cnst3)) + (3 * cnst1873)) -
        (C87472 * cnst3);
    const double C79732 = C80746 + (yAB * C80610);
    const double C33786 = C79732 + (xAB * C79680);
    const double C79527 = C80443 + (yAB * C80401);
    const double C80530 =
        ((cnst2611 - ((C84719 * C87409) * cnst3)) + C87464) - C87499;
    const double C23886 = (C80530 + (yAB * C80393)) + (xAB * C79527);
    gy[61] += (1.5 * C23886) - (1.5 * C33786);
    const double C50286 = C79732 + (yAB * C79984);
    const double C48636 =
        (C80530 + (xAB * C80443)) + (xAB * (C80443 + (xAB * C81045)));
    gy[13] += (1.5 * C48636) - (1.5 * C50286);
    const double C26819 = C81500 + (yAB * C81426);
    const double C82667 = -(((C86625 * C87408) + C87557) * cnst3);
    const double C36719 = (C82667 + (zAB * C82524)) + (yAB * C81579);
    gz[63] += (1.5 * C26819) - (1.5 * C36719);
    const double C68069 =
        (C82451 + (xAB * C82970)) + (xAB * (C82970 + (xAB * C83151)));
    const double C69719 = (C82667 + (yAB * C82572)) + (yAB * C82143);
    gz[27] += (1.5 * C68069) - (1.5 * C69719);
    const double C81444 = C82388 + (zAB * C82299);
    const double C27919 = C81516 + (yAB * C81444);
    const double C81597 = C82604 + (zAB * C82515);
    const double C82683 =
        ((cnst2799 - ((C86625 * C87410) * cnst3)) + C87556) - C87589;
    const double C37819 = (C82683 + (zAB * C82556)) + (yAB * C81597);
    gz[65] += (1.5 * C27919) - (1.5 * C37819);
    const double C69169 =
        (C82467 + (xAB * C83000)) + (xAB * (C83000 + (xAB * C83181)));
    const double C70819 = (C82683 + (yAB * C82604)) + (yAB * C82161);
    gz[29] += (1.5 * C69169) - (1.5 * C70819);
    const double cnst3318 = std::sqrt(3);
    const double cnst3321 = (C84142 * de) * cnst3;
    const double C87567 = C86931 * cnst0;
    const double C82731 =
        ((cnst3321 - ((C86857 * C87410) * cnst3)) + (C86930 * cnst3)) -
        (C91965 * C87567);
    const double C81723 = C82769 + (yAB * C82731);
    const double cnst3331 = 0.5 * cnst3318;
    gz[32] += (cnst3318 * ((C82848 + (yAB * C82723)) + (xAB * C81723))) -
              ((cnst3331 * C34519) + (cnst3331 * C24619));
    gz[8] += (cnst3318 * (C81899 + (zAB * C81900))) -
             ((cnst3331 * C51019) + (cnst3331 * C49369));
    const double C35619 = C81637 + (xAB * C81588);
    const double C82435 = -(((C86122 * C87409) + C87541) * cnst3);
    const double C25719 = (C82435 + (zAB * C82274)) + (xAB * C81435);
    gz[70] += (1.5 * C25719) - (1.5 * C35619);
    const double C60369 = C82007 + (yAB * C82008);
    const double C58719 =
        (C82435 + (xAB * C82372)) + (xAB * (C82372 + (xAB * C83037)));
    gz[58] += (1.5 * C58719) - (1.5 * C60369);
    const double C36169 = C81645 + (xAB * C81597);
    const double C82443 =
        ((cnst2737 - ((C86122 * C87410) * cnst3)) + C87540) - C87580;
    const double C26269 = (C82443 + (zAB * C82291)) + (xAB * C81444);
    gz[71] += (1.5 * C26269) - (1.5 * C36169);
    const double C60919 = C82016 + (yAB * C82017);
    const double C59269 =
        (C82443 + (xAB * C82388)) + (xAB * (C82388 + (xAB * C83052)));
    gz[59] += (1.5 * C59269) - (1.5 * C60919);
    const double C77808 = C78794 + (yAB * C78753);
    const double C77859 =
        (yAB * C78745) - (((C83755 * C87410) + C87398) * cnst3);
    const double C34153 = C77859 + (xAB * C77808);
    const double C77655 = C78578 + (yAB * C78537);
    const double C78657 = -(((C83333 * C87410) + C87384) * cnst3);
    const double C24253 = (C78657 + (yAB * C78529)) + (xAB * C77655);
    gx[62] += (1.5 * C24253) - (1.5 * C34153);
    const double C50653 = C77859 + (yAB * C78111);
    const double C49003 =
        (C78657 + (xAB * C78578)) + (xAB * (C78578 + (xAB * C79179)));
    gx[14] += (1.5 * C49003) - (1.5 * C50653);
    const double C35253 = C77875 + (xAB * C77826);
    const double C78673 = -(((C83378 * C87409) + C87384) * cnst3);
    const double C25353 = (C78673 + (zAB * C78512)) + (xAB * C77673);
    gx[70] += (1.5 * C25353) - (1.5 * C35253);
    const double C60003 = C78245 + (yAB * C78246);
    const double C58353 =
        (C78673 + (xAB * C78610)) + (xAB * (C78610 + (xAB * C79275)));
    gx[58] += (1.5 * C58353) - (1.5 * C60003);
    const double C87438 = C84205 * cnst0;
    const double C78969 =
        ((C84204 * cnst3) - ((C84130 * C87410) * cnst3)) - (C91965 * C87438);
    const double C84265 =
        (3 * C92151) - (((C84205 * C87368) * cnst1) + (C91971 * C92031));
    const double C79055 =
        ((3 * C87432) - ((C84205 * C87410) * cnst3)) - ((C84265 * p) * cnst3);
    const double C77988 = C79055 + (zAB * C78969);
    const double C88325 = (3 * C92158) - (((C87944 * C87368) * cnst1) +
                                          ((C88635 * C92023) * cnst38));
    const double C88321 = (3 * C92762) - (((C88255 * C87368) * cnst1) +
                                          ((C88631 * C92742) * cnst51));
    const double C92103 = (C88321 * C91961) * cnst69;
    const double C87404 = ((C92103 - ((C84265 * C87360) * cnst1)) -
                           ((C88325 * C92016) * cnst38)) *
                          p;
    const double C87436 = C87404 * cnst3;
    const double C78036 =
        (((3 * cnst1139) - ((C84189 * C87410) * cnst3)) - C87436) +
        (zAB * C78961);
    gx[41] += (cnst3318 * (C78036 + (xAB * C77988))) -
              ((cnst3331 * C35803) + (cnst3331 * C25903));
    gx[53] += (cnst3318 * (C78036 + (zAB * C78279))) -
              ((cnst3331 * C60553) + (cnst3331 * C58903));
    const double C26636 = C79619 + (yAB * C79545);
    const double C80786 = -(((C85267 * C87408) + C87481) * cnst3);
    const double C36536 = (C80786 + (zAB * C80643)) + (yAB * C79698);
    gy[63] += (1.5 * C26636) - (1.5 * C36536);
    const double C67886 =
        (C80570 + (xAB * C81089)) + (xAB * (C81089 + (xAB * C81270)));
    const double C69536 = (C80786 + (yAB * C80691)) + (yAB * C80262);
    gy[27] += (1.5 * C67886) - (1.5 * C69536);
    const double C87491 = C85573 * cnst0;
    const double C80850 =
        ((C85572 * cnst3) - ((C85499 * C87410) * cnst3)) - (C91965 * C87491);
    const double C85631 =
        (3 * C92172) - (((C85573 * C87368) * cnst1) + (C91971 * C92065));
    const double C80936 =
        ((3 * C87482) - ((C85573 * C87410) * cnst3)) - ((C85631 * p) * cnst3);
    const double C79869 = C80936 + (zAB * C80850);
    const double C89784 = (3 * C92175) - (((C89410 * C87368) * cnst1) +
                                          ((C90097 * C92023) * cnst38));
    const double C87489 = ((C92103 - ((C85631 * C87363) * cnst1)) -
                           ((C89784 * C92022) * cnst38)) *
                          p;
    const double C87516 = C87489 * cnst3;
    const double C79941 =
        (((3 * cnst1386) - ((C85616 * C87410) * cnst3)) - C87516) +
        (zAB * C80888);
    gy[35] += (cnst3318 * (C79941 + (yAB * C79869))) -
              ((cnst3331 * C37636) + (cnst3331 * C27736));
    gy[23] += (cnst3318 * (C79941 + (zAB * C80304))) -
              ((cnst3331 * C70636) + (cnst3331 * C68986));
    const double C78937 = (cnst3321 - ((C84130 * C87408) * cnst3)) - C87433;
    const double C84278 = ((C92338 - cnst160) * cnst1) -
                          (((C84142 * C87368) * cnst1) + (C91971 * C92741));
    const double cnst3521 = (C84278 * de) * cnst3;
    const double C79023 = (cnst3521 - ((C84205 * C87408) * cnst3)) - C87434;
    const double C77970 = C79023 + (zAB * C78937);
    const double cnst3533 =
        ((-(((C84278 * C87360) * cnst1) + ((C88255 * C92737) * cnst51))) * de) *
        cnst3;
    const double C78020 =
        (((cnst3533 - ((C84189 * C87408) * cnst3)) + C87438) - C87416) +
        (zAB * C78929);
    gx[39] += (cnst3318 * (C78020 + (xAB * C77970))) -
              ((cnst3331 * C34703) + (cnst3331 * C24803));
    gx[51] += (cnst3318 * (C78020 + (zAB * C78263))) -
              ((cnst3331 * C59453) + (cnst3331 * C57803));
    const double C80834 = (cnst3321 - ((C85499 * C87409) * cnst3)) - C87514;
    const double C80920 = (cnst3521 - ((C85573 * C87409) * cnst3)) - C87515;
    const double C79860 = C80920 + (zAB * C80834);
    const double cnst3562 =
        ((-(((C84278 * C87363) * cnst1) + ((C88255 * C92740) * cnst51))) * de) *
        cnst3;
    const double C79933 =
        (((cnst3562 - ((C85616 * C87409) * cnst3)) + C87491) - C87510) +
        (zAB * C80873);
    gy[34] += (cnst3318 * (C79933 + (yAB * C79860))) -
              ((cnst3331 * C37086) + (cnst3331 * C27186));
    gy[22] += (cnst3318 * (C79933 + (zAB * C80296))) -
              ((cnst3331 * C70086) + (cnst3331 * C68436));
    const double C78953 = -(((C84130 * C87409) + C87401) * cnst3);
    const double C77952 = C78992 + (yAB * C78953);
    gx[31] += (cnst3318 * ((C79078 + (yAB * C78945)) + (xAB * C77952))) -
              ((cnst3331 * C33603) + (cnst3331 * C23703));
    gx[7] += (cnst3318 * (C78128 + (zAB * C78129))) -
             ((cnst3331 * C50103) + (cnst3331 * C48453));
    const double C79039 = -(((C84205 * C87409) + C87403) * cnst3);
    const double C77979 = C79039 + (zAB * C78953);
    const double C78052 =
        ((C87438 - ((C84249 * C87409) * cnst3)) - C87428) + (zAB * C78992);
    gx[34] += (cnst3318 * (C78052 + (yAB * C77979))) -
              ((cnst3331 * C36903) + (cnst3331 * C27003));
    gx[22] += (cnst3318 * (C78052 + (zAB * C78415))) -
              ((cnst3331 * C69903) + (cnst3331 * C68253));
    const double C78044 =
        ((cnst3562 - ((C84249 * C87408) * cnst3)) - C87437) + (zAB * C78977);
    gx[33] += (cnst3318 * (C78044 + (yAB * C77970))) -
              ((cnst3331 * C36353) + (cnst3331 * C26453));
    gx[21] += (cnst3318 * (C78044 + (zAB * C78407))) -
              ((cnst3331 * C69353) + (cnst3331 * C67703));
    const double C87405 =
        (-(((C84265 * C87363) * cnst1) + ((C88325 * C92022) * cnst38))) * p;
    const double C78060 =
        (((3 * cnst1776) - ((C84249 * C87410) * cnst3)) - (C87405 * cnst3)) +
        (zAB * C79007);
    gx[35] += (cnst3318 * (C78060 + (yAB * C77988))) -
              ((cnst3331 * C37453) + (cnst3331 * C27553));
    gx[23] += (cnst3318 * (C78060 + (zAB * C78423))) -
              ((cnst3331 * C70453) + (cnst3331 * C68803));
    const double C79909 =
        ((cnst3533 - ((C85557 * C87409) * cnst3)) - C87517) + (zAB * C80826);
    gy[40] += (cnst3318 * (C79909 + (xAB * C79860))) -
              ((cnst3331 * C35436) + (cnst3331 * C25536));
    gy[52] += (cnst3318 * (C79909 + (zAB * C80152))) -
              ((cnst3331 * C60186) + (cnst3331 * C58536));
    const double C79689 = C80675 + (yAB * C80634);
    const double C79740 =
        (yAB * C80626) - (((C85132 * C87410) + C87481) * cnst3);
    const double C34336 = C79740 + (xAB * C79689);
    const double C79536 = C80459 + (yAB * C80418);
    const double C80538 = -(((C84719 * C87410) + C87465) * cnst3);
    const double C24436 = (C80538 + (yAB * C80410)) + (xAB * C79536);
    gy[62] += (1.5 * C24436) - (1.5 * C34336);
    const double C50836 = C79740 + (yAB * C79992);
    const double C49186 =
        (C80538 + (xAB * C80459)) + (xAB * (C80459 + (xAB * C81060)));
    gy[14] += (1.5 * C49186) - (1.5 * C50836);
    const double C87488 =
        (-(((C85631 * C87360) * cnst1) + ((C89784 * C92016) * cnst38))) * p;
    const double C79917 =
        (((3 * cnst1909) - ((C85557 * C87410) * cnst3)) - (C87488 * cnst3)) +
        (zAB * C80842);
    gy[41] += (cnst3318 * (C79917 + (xAB * C79869))) -
              ((cnst3331 * C35986) + (cnst3331 * C26086));
    gy[53] += (cnst3318 * (C79917 + (zAB * C80160))) -
              ((cnst3331 * C60736) + (cnst3331 * C59086));
    const double C80818 = -(((C85499 * C87408) + C87483) * cnst3);
    const double C79824 = C80858 + (yAB * C80818);
    gy[30] += (cnst3318 * ((C80951 + (yAB * C80810)) + (xAB * C79824))) -
              ((cnst3331 * C33236) + (cnst3331 * C23336));
    gy[6] += (cnst3318 * (C80000 + (zAB * C80001))) -
             ((cnst3331 * C49736) + (cnst3331 * C48086));
    const double C80904 = -(((C85573 * C87408) + C87486) * cnst3);
    const double C79851 = C80904 + (zAB * C80818);
    const double C79901 =
        ((C87491 - ((C85557 * C87408) * cnst3)) - C87505) + (zAB * C80810);
    gy[39] += (cnst3318 * (C79901 + (xAB * C79851))) -
              ((cnst3331 * C34886) + (cnst3331 * C24986));
    gy[51] += (cnst3318 * (C79901 + (zAB * C80144))) -
              ((cnst3331 * C59636) + (cnst3331 * C57986));
    const double C82715 = -(((C86857 * C87409) + C87561) * cnst3);
    const double C82801 = -(((C86931 * C87409) + C87563) * cnst3);
    const double C81741 = C82801 + (zAB * C82715);
    const double C81814 =
        ((C87567 - ((C86974 * C87409) * cnst3)) - C87590) + (zAB * C82754);
    gz[34] += (cnst3318 * (C81814 + (yAB * C81741))) -
              ((cnst3331 * C37269) + (cnst3331 * C27369));
    gz[22] += (cnst3318 * (C81814 + (zAB * C82177))) -
              ((cnst3331 * C70269) + (cnst3331 * C68619));
    const double C81714 = C82754 + (yAB * C82715);
    gz[31] += (cnst3318 * ((C82840 + (yAB * C82707)) + (xAB * C81714))) -
              ((cnst3331 * C33969) + (cnst3331 * C24069));
    gz[7] += (cnst3318 * (C81890 + (zAB * C81891))) -
             ((cnst3331 * C50469) + (cnst3331 * C48819));
    const double C82699 = -(((C86857 * C87408) + C87559) * cnst3);
    const double C81705 = C82739 + (yAB * C82699);
    gz[30] += (cnst3318 * ((C82832 + (yAB * C82691)) + (xAB * C81705))) -
              ((cnst3331 * C33419) + (cnst3331 * C23519));
    gz[6] += (cnst3318 * (C81881 + (zAB * C81882))) -
             ((cnst3331 * C49919) + (cnst3331 * C48269));
    const double C82785 = -(((C86931 * C87408) + C87562) * cnst3);
    const double C81732 = C82785 + (zAB * C82699);
    const double C81782 =
        ((C87567 - ((C86915 * C87408) * cnst3)) - C87581) + (zAB * C82691);
    gz[39] += (cnst3318 * (C81782 + (xAB * C81732))) -
              ((cnst3331 * C35069) + (cnst3331 * C25169));
    gz[51] += (cnst3318 * (C81782 + (zAB * C82025))) -
              ((cnst3331 * C59819) + (cnst3331 * C58169));
    const double C77943 = C78977 + (yAB * C78937);
    gx[30] += (cnst3318 * ((C79070 + (yAB * C78929)) + (xAB * C77943))) -
              ((cnst3331 * C33053) + (cnst3331 * C23153));
    gx[6] += (cnst3318 * (C78119 + (zAB * C78120))) -
             ((cnst3331 * C49553) + (cnst3331 * C47903));
    const double C79833 = C80873 + (yAB * C80834);
    gy[31] += (cnst3318 * ((C80959 + (yAB * C80826)) + (xAB * C79833))) -
              ((cnst3331 * C33786) + (cnst3331 * C23886));
    gy[7] += (cnst3318 * (C80009 + (zAB * C80010))) -
             ((cnst3331 * C50286) + (cnst3331 * C48636));
    const double C81806 =
        (zAB * C82739) - (((C86974 * C87408) + C87566) * cnst3);
    gz[33] += (cnst3318 * (C81806 + (yAB * C81732))) -
              ((cnst3331 * C36719) + (cnst3331 * C26819));
    gz[21] += (cnst3318 * (C81806 + (zAB * C82169))) -
              ((cnst3331 * C69719) + (cnst3331 * C68069));
    const double C86989 =
        ((C92102 - ((C86931 * C87368) * cnst1)) - (C91971 * C92078)) +
        (3 * C92181);
    const double C82817 =
        ((cnst3521 - ((C86931 * C87410) * cnst3)) + (3 * C87558)) -
        ((C86989 * p) * cnst3);
    const double C81750 = C82817 + (zAB * C82731);
    const double C91226 = ((C92116 - ((C90853 * C87368) * cnst1)) -
                           ((C91538 * C92023) * cnst38)) +
                          (3 * C92184);
    const double C87565 =
        (-(((C86989 * C87363) * cnst1) + ((C91226 * C92022) * cnst38))) * p;
    const double C82896 =
        ((cnst3562 - ((C86974 * C87410) * cnst3)) + (3 * cnst866)) -
        (C87565 * cnst3);
    const double C81822 = C82896 + (zAB * C82769);
    gz[35] += (cnst3318 * (C81822 + (yAB * C81750))) -
              ((cnst3331 * C37819) + (cnst3331 * C27919));
    gz[23] += (cnst3318 * (C81822 + (zAB * C82185))) -
              ((cnst3331 * C70819) + (cnst3331 * C69169));
    const double C81790 =
        (zAB * C82707) - (((C86915 * C87409) + C87566) * cnst3);
    gz[40] += (cnst3318 * (C81790 + (xAB * C81741))) -
              ((cnst3331 * C35619) + (cnst3331 * C25719));
    gz[52] += (cnst3318 * (C81790 + (zAB * C82033))) -
              ((cnst3331 * C60369) + (cnst3331 * C58719));
    const double C87564 =
        (-(((C86989 * C87360) * cnst1) + ((C91226 * C92016) * cnst38))) * p;
    const double C82872 =
        ((cnst3533 - ((C86915 * C87410) * cnst3)) + (3 * cnst744)) -
        (C87564 * cnst3);
    const double C81798 = C82872 + (zAB * C82723);
    gz[41] += (cnst3318 * (C81798 + (xAB * C81750))) -
              ((cnst3331 * C36169) + (cnst3331 * C26269));
    gz[53] += (cnst3318 * (C81798 + (zAB * C82041))) -
              ((cnst3331 * C60919) + (cnst3331 * C59269));
    const double C77961 = C79007 + (yAB * C78969);
    gx[32] += (cnst3318 * ((C79086 + (yAB * C78961)) + (xAB * C77961))) -
              ((cnst3331 * C34153) + (cnst3331 * C24253));
    gx[8] += (cnst3318 * (C78137 + (zAB * C78138))) -
             ((cnst3331 * C50653) + (cnst3331 * C49003));
    const double C78028 =
        (zAB * C78945) - (((C84189 * C87409) + C87406) * cnst3);
    gx[40] += (cnst3318 * (C78028 + (xAB * C77979))) -
              ((cnst3331 * C35253) + (cnst3331 * C25353));
    gx[52] += (cnst3318 * (C78028 + (zAB * C78271))) -
              ((cnst3331 * C60003) + (cnst3331 * C58353));
    const double C79925 =
        (zAB * C80858) - (((C85616 * C87408) + C87490) * cnst3);
    gy[33] += (cnst3318 * (C79925 + (yAB * C79851))) -
              ((cnst3331 * C36536) + (cnst3331 * C26636));
    gy[21] += (cnst3318 * (C79925 + (zAB * C80288))) -
              ((cnst3331 * C69536) + (cnst3331 * C67886));
    const double C79842 = C80888 + (yAB * C80850);
    gy[32] += (cnst3318 * ((C80967 + (yAB * C80842)) + (xAB * C79842))) -
              ((cnst3331 * C34336) + (cnst3331 * C24436));
    gy[8] += (cnst3318 * (C80018 + (zAB * C80019))) -
             ((cnst3331 * C50836) + (cnst3331 * C49186));
    const double C83813 = (3 * cnst1480) - (((C83830 * C87363) * cnst1) +
                                            ((C87996 * C92740) * cnst51));
    const double cnst3977 = (C83813 * de) * cnst3;
    const double C85223 = ((C92099 - ((C85193 * C87363) * cnst1)) -
                           ((C89545 * C92022) * cnst38)) +
                          (4 * C92171);
    const double C80658 =
        ((cnst3977 - ((C85193 * C87409) * cnst3)) + (4 * C87480)) -
        ((C85223 * p) * cnst3);
    const double C30486 = (C80658 + (yAB * C80659)) + (yAB * C79680);
    const double C28836 =
        (C80442 + (xAB * C80610)) + (xAB * (C80610 + (xAB * C80618)));
    const double C20586 = C79526 + (yAB * C79527);
    const double C83265 =
        ((3 * (C83299 - cnst278)) * cnst92) -
        (((C83283 * C87360) * cnst1) + ((C87606 * C92737) * cnst51));
    const double cnst4010 = (C83265 * de) * cnst3;
    const double C18936 =
        (((cnst4010 - ((C84658 * C87409) * cnst3)) - C87496) + (xAB * C80393)) +
        (xAB * (C80393 + (xAB * C80401)));
    gy[73] += (((0.75 * C18936) - (0.75 * C20586)) - (0.75 * C28836)) +
              (0.75 * C30486);
    const double C31036 =
        ((yAB * C80675) - (((C85193 * C87410) + C87473) * cnst3)) +
        (yAB * C79689);
    const double C29386 =
        (C80458 + (xAB * C80626)) + (xAB * (C80626 + (xAB * C80634)));
    const double C21136 = C79535 + (yAB * C79536);
    const double C19486 =
        ((xAB * C80410) - (((C84658 * C87410) + C87449) * cnst3)) +
        (xAB * (C80410 + (xAB * C80418)));
    gy[74] += (((0.75 * C19486) - (0.75 * C21136)) - (0.75 * C29386)) +
              (0.75 * C31036);
    const double C86581 = (4 * C92180) - (((C86551 * C87363) * cnst1) +
                                          ((C90987 * C92022) * cnst38));
    const double C81560 = (((4 * C87556) - ((C86551 * C87409) * cnst3)) -
                           ((C86581 * p) * cnst3)) +
                          (yAB * C82540);
    const double C30669 = C81560 + (yAB * C81561);
    const double C29019 =
        (C82323 + (xAB * C82491)) + (xAB * (C82491 + (xAB * C82499)));
    const double C20769 = C81407 + (yAB * C81408);
    const double C19119 =
        ((xAB * C82274) - (((C86016 * C87409) + C87522) * cnst3)) +
        (xAB * (C82274 + (xAB * C82282)));
    gz[73] += (((0.75 * C19119) - (0.75 * C20769)) - (0.75 * C29019)) +
              (0.75 * C30669);
    const double C31219 =
        (((cnst3977 - ((C86551 * C87410) * cnst3)) - C87587) + (yAB * C82556)) +
        (yAB * C81570);
    const double C29569 =
        (C82339 + (xAB * C82507)) + (xAB * (C82507 + (xAB * C82515)));
    const double C21319 = C81416 + (yAB * C81417);
    const double C19669 =
        (((cnst4010 - ((C86016 * C87410) * cnst3)) - C87572) + (xAB * C82291)) +
        (xAB * (C82291 + (xAB * C82299)));
    gz[74] += (((0.75 * C19669) - (0.75 * C21319)) - (0.75 * C29569)) +
              (0.75 * C31219);
    const double C30119 =
        ((yAB * C82524) - (((C86551 * C87408) + C87548) * cnst3)) +
        (yAB * C81552);
    const double C28469 =
        (C82307 + (xAB * C82475)) + (xAB * (C82475 + (xAB * C82483)));
    const double C20219 = C81398 + (yAB * C81399);
    const double C86017 = (4 * C92179) - (((C86016 * C87360) * cnst1) +
                                          ((C90563 * C92016) * cnst38));
    const double C81371 = (((4 * C87540) - ((C86016 * C87408) * cnst3)) -
                           ((C86017 * p) * cnst3)) +
                          (xAB * C82257);
    const double C18569 = C81371 + (xAB * (C82257 + (xAB * C82265)));
    gz[72] += (((0.75 * C18569) - (0.75 * C20219)) - (0.75 * C28469)) +
              (0.75 * C30119);
    const double C83848 = (4 * C92150) - (((C83817 * C87363) * cnst1) +
                                          ((C88081 * C92022) * cnst38));
    const double C77798 = (((4 * C87430) - ((C83817 * C87409) * cnst3)) -
                           ((C83848 * p) * cnst3)) +
                          (yAB * C78778);
    const double C30303 = C77798 + (yAB * C77799);
    const double C28653 =
        (C78561 + (xAB * C78729)) + (xAB * (C78729 + (xAB * C78737)));
    const double C18753 =
        ((xAB * C78512) - (((C83269 * C87409) + C87365) * cnst3)) +
        (xAB * (C78512 + (xAB * C78520)));
    const double C20403 = C77645 + (yAB * C77646);
    gx[73] += (((0.75 * C18753) - (0.75 * C20403)) - (0.75 * C28653)) +
              (0.75 * C30303);
    const double C29936 =
        ((yAB * C80643) - (((C85193 * C87408) + C87472) * cnst3)) +
        (yAB * C79671);
    const double C28286 =
        (C80426 + (xAB * C80594)) + (xAB * (C80594 + (xAB * C80602)));
    const double C84659 = (4 * C92170) - (((C84658 * C87360) * cnst1) +
                                          ((C89118 * C92016) * cnst38));
    const double C79490 = (((4 * C87464) - ((C84658 * C87408) * cnst3)) -
                           ((C84659 * p) * cnst3)) +
                          (xAB * C80376);
    const double C18386 = C79490 + (xAB * (C80376 + (xAB * C80384)));
    const double C20036 = C79517 + (yAB * C79518);
    gy[72] += (((0.75 * C18386) - (0.75 * C20036)) - (0.75 * C28286)) +
              (0.75 * C29936);
    const double C30853 =
        ((yAB * C78794) - (((C83817 * C87410) + C87391) * cnst3)) +
        (yAB * C77808);
    const double C29203 =
        (C78577 + (xAB * C78745)) + (xAB * (C78745 + (xAB * C78753)));
    const double C19303 =
        ((xAB * C78529) - (((C83269 * C87410) + C87370) * cnst3)) +
        (xAB * (C78529 + (xAB * C78537)));
    const double C20953 = C77654 + (yAB * C77655);
    gx[74] += (((0.75 * C19303) - (0.75 * C20953)) - (0.75 * C29203)) +
              (0.75 * C30853);
    const double C29753 =
        (((cnst3977 - ((C83817 * C87408) * cnst3)) - C87424) + (yAB * C78762)) +
        (yAB * C77790);
    const double C28103 =
        (C78545 + (xAB * C78713)) + (xAB * (C78713 + (xAB * C78721)));
    const double C19853 = C77636 + (yAB * C77637);
    const double C83271 = ((C92086 - ((C83269 * C87360) * cnst1)) -
                           ((C87644 * C92016) * cnst38)) +
                          (4 * C92149);
    const double C78494 =
        ((cnst4010 - ((C83269 * C87408) * cnst3)) + (4 * C87418)) -
        ((C83271 * p) * cnst3);
    const double C18204 =
        (C78494 + (xAB * C78495)) + (xAB * (C78495 + (xAB * C78503)));
    gx[72] += (((0.75 * C18204) - (0.75 * C19853)) - (0.75 * C28103)) +
              (0.75 * C29753);
    const double C40386 = (C80706 + (yAB * C80873)) + (yAB * C79833);
    const double C38736 =
        (C80490 + (xAB * C80826)) + (xAB * (C80826 + (xAB * C80834)));
    const double cnst4239 = 0.25 * cnst3318;
    const double cnst4240 = cnst4239 * C30486;
    const double cnst4241 = cnst4239 * C28836;
    const double cnst4242 = cnst4239 * C20586;
    const double cnst4243 = cnst4239 * C18936;
    gy[43] += ((((cnst4242 - cnst4243) - cnst4241) + cnst4240) +
               (cnst3331 * C38736)) -
              (cnst3331 * C40386);
    const double C32136 = C79706 + (zAB * C79707);
    const double C22236 = C79553 + (zAB * C79554);
    gy[67] += ((((cnst3331 * C22236) - (cnst4242 + cnst4243)) + cnst4241) +
               cnst4240) -
              (cnst3331 * C32136);
    const double C40936 = (C80722 + (yAB * C80888)) + (yAB * C79842);
    const double C39286 =
        (C80506 + (xAB * C80842)) + (xAB * (C80842 + (xAB * C80850)));
    const double cnst4263 = cnst4239 * C31036;
    const double cnst4264 = cnst4239 * C29386;
    const double cnst4265 = cnst4239 * C21136;
    const double cnst4266 = cnst4239 * C19486;
    gy[44] += ((((cnst4265 - cnst4266) - cnst4264) + cnst4263) +
               (cnst3331 * C39286)) -
              (cnst3331 * C40936);
    const double C32686 = C79715 + (zAB * C79716);
    const double C22786 = C79562 + (zAB * C79563);
    gy[68] += ((((cnst3331 * C22786) - (cnst4265 + cnst4266)) + cnst4264) +
               cnst4263) -
              (cnst3331 * C32686);
    const double C40569 = (C82587 + (yAB * C82754)) + (yAB * C81714);
    const double C38919 =
        (C82371 + (xAB * C82707)) + (xAB * (C82707 + (xAB * C82715)));
    const double cnst4286 = cnst4239 * C30669;
    const double cnst4287 = cnst4239 * C29019;
    const double cnst4288 = cnst4239 * C20769;
    const double cnst4289 = cnst4239 * C19119;
    gz[43] += ((((cnst4288 - cnst4289) - cnst4287) + cnst4286) +
               (cnst3331 * C38919)) -
              (cnst3331 * C40569);
    const double C32319 = C81587 + (zAB * C81588);
    const double C22419 = C81434 + (zAB * C81435);
    gz[67] += ((((cnst3331 * C22419) - (cnst4288 + cnst4289)) + cnst4287) +
               cnst4286) -
              (cnst3331 * C32319);
    const double C41119 = (C82603 + (yAB * C82769)) + (yAB * C81723);
    const double C39469 =
        (C82387 + (xAB * C82723)) + (xAB * (C82723 + (xAB * C82731)));
    const double cnst4309 = cnst4239 * C31219;
    const double cnst4310 = cnst4239 * C29569;
    const double cnst4311 = cnst4239 * C21319;
    const double cnst4312 = cnst4239 * C19669;
    gz[44] += ((((cnst4311 - cnst4312) - cnst4310) + cnst4309) +
               (cnst3331 * C39469)) -
              (cnst3331 * C41119);
    const double C32869 = C81596 + (zAB * C81597);
    const double C22969 = C81443 + (zAB * C81444);
    gz[68] += ((((cnst3331 * C22969) - (cnst4311 + cnst4312)) + cnst4310) +
               cnst4309) -
              (cnst3331 * C32869);
    const double C40019 = (C82571 + (yAB * C82739)) + (yAB * C81705);
    const double C38369 =
        (C82355 + (xAB * C82691)) + (xAB * (C82691 + (xAB * C82699)));
    const double cnst4332 = cnst4239 * C30119;
    const double cnst4333 = cnst4239 * C28469;
    const double cnst4334 = cnst4239 * C20219;
    const double cnst4335 = cnst4239 * C18569;
    gz[42] += ((((cnst4334 - cnst4335) - cnst4333) + cnst4332) +
               (cnst3331 * C38369)) -
              (cnst3331 * C40019);
    const double C31769 = C81578 + (zAB * C81579);
    const double C21869 = C81425 + (zAB * C81426);
    gz[66] += ((((cnst3331 * C21869) - (cnst4334 + cnst4335)) + cnst4333) +
               cnst4332) -
              (cnst3331 * C31769);
    const double C40203 = (C78825 + (yAB * C78992)) + (yAB * C77952);
    const double C38553 =
        (C78609 + (xAB * C78945)) + (xAB * (C78945 + (xAB * C78953)));
    const double cnst4355 = cnst4239 * C30303;
    const double cnst4356 = cnst4239 * C28653;
    const double cnst4357 = cnst4239 * C18753;
    const double cnst4358 = cnst4239 * C20403;
    gx[43] += ((((cnst4358 - cnst4357) - cnst4356) + cnst4355) +
               (cnst3331 * C38553)) -
              (cnst3331 * C40203);
    const double C31953 = C77825 + (zAB * C77826);
    const double C22053 = C77672 + (zAB * C77673);
    gx[67] += ((((cnst3331 * C22053) - (cnst4358 + cnst4357)) + cnst4356) +
               cnst4355) -
              (cnst3331 * C31953);
    const double C39836 = (C80690 + (yAB * C80858)) + (yAB * C79824);
    const double C38186 =
        (C80474 + (xAB * C80810)) + (xAB * (C80810 + (xAB * C80818)));
    const double cnst4378 = cnst4239 * C29936;
    const double cnst4379 = cnst4239 * C28286;
    const double cnst4380 = cnst4239 * C18386;
    const double cnst4381 = cnst4239 * C20036;
    gy[42] += ((((cnst4381 - cnst4380) - cnst4379) + cnst4378) +
               (cnst3331 * C38186)) -
              (cnst3331 * C39836);
    const double C31586 = C79697 + (zAB * C79698);
    const double C21686 = C79544 + (zAB * C79545);
    gy[66] += ((((cnst3331 * C21686) - (cnst4381 + cnst4380)) + cnst4379) +
               cnst4378) -
              (cnst3331 * C31586);
    const double C40753 = (C78841 + (yAB * C79007)) + (yAB * C77961);
    const double C39103 =
        (C78625 + (xAB * C78961)) + (xAB * (C78961 + (xAB * C78969)));
    const double cnst4401 = cnst4239 * C30853;
    const double cnst4402 = cnst4239 * C29203;
    const double cnst4403 = cnst4239 * C19303;
    const double cnst4404 = cnst4239 * C20953;
    gx[44] += ((((cnst4404 - cnst4403) - cnst4402) + cnst4401) +
               (cnst3331 * C39103)) -
              (cnst3331 * C40753);
    const double C32503 = C77834 + (zAB * C77835);
    const double C22603 = C77681 + (zAB * C77682);
    gx[68] += ((((cnst3331 * C22603) - (cnst4404 + cnst4403)) + cnst4402) +
               cnst4401) -
              (cnst3331 * C32503);
    const double C39653 = (C78809 + (yAB * C78977)) + (yAB * C77943);
    const double C38003 =
        (C78593 + (xAB * C78929)) + (xAB * (C78929 + (xAB * C78937)));
    const double cnst4424 = cnst4239 * C29753;
    const double cnst4425 = cnst4239 * C28103;
    const double cnst4426 = cnst4239 * C19853;
    const double cnst4427 = cnst4239 * C18204;
    gx[42] += ((((cnst4426 - cnst4427) - cnst4425) + cnst4424) +
               (cnst3331 * C38003)) -
              (cnst3331 * C39653);
    const double C31403 = C77816 + (zAB * C77817);
    const double C21503 = C77663 + (zAB * C77664);
    gx[66] += ((((cnst3331 * C21503) - (cnst4426 + cnst4427)) + cnst4425) +
               cnst4424) -
              (cnst3331 * C31403);
    const double C84261 = (3 * C92760) - (((C84278 * C87368) * cnst1) +
                                          ((C88255 * C92742) * cnst51));
    const double cnst4449 = (C84261 * de) * cnst3;
    const double C42036 =
        (((cnst4449 - ((C85631 * C87409) * cnst3)) - C87516) + (zAB * C80920)) +
        (zAB * C79860);
    const double cnst4463 =
        (((0.25 * C18936) + (0.25 * C20586)) - (0.5 * C22236)) +
        (0.25 * C28836);
    const double cnst4467 =
        (((cnst4463 + (0.25 * C30486)) - (0.5 * C32136)) - (0.5 * C38736)) -
        (0.5 * C40386);
    gy[37] += cnst4467 + C42036;
    const double C85690 = (4 * C92173) - (((C85631 * C87368) * cnst1) +
                                          ((C89784 * C92023) * cnst38));
    const double C79868 = (((4 * C87491) - ((C85631 * C87410) * cnst3)) -
                           ((C85690 * p) * cnst3)) +
                          (zAB * C80936);
    const double cnst4492 =
        (((0.25 * C19486) + (0.25 * C21136)) - (0.5 * C22786)) +
        (0.25 * C29386);
    const double cnst4496 =
        (((cnst4492 + (0.25 * C31036)) - (0.5 * C32686)) - (0.5 * C39286)) -
        (0.5 * C40936);
    gy[38] += cnst4496 + (C79868 + (zAB * C79869));
    const double C42219 =
        ((zAB * C82801) - (((C86989 * C87409) + C87565) * cnst3)) +
        (zAB * C81741);
    const double cnst4512 =
        (((0.25 * C19119) + (0.25 * C20769)) - (0.5 * C22419)) +
        (0.25 * C29019);
    const double cnst4516 =
        (((cnst4512 + (0.25 * C30669)) - (0.5 * C32319)) - (0.5 * C38919)) -
        (0.5 * C40569);
    gz[37] += cnst4516 + C42219;
    const double C87048 = ((C92103 - ((C86989 * C87368) * cnst1)) -
                           ((C91226 * C92023) * cnst38)) +
                          (4 * C92182);
    const double C82816 =
        ((cnst4449 - ((C86989 * C87410) * cnst3)) + (4 * C87567)) -
        ((C87048 * p) * cnst3);
    const double cnst4543 =
        (((0.25 * C19669) + (0.25 * C21319)) - (0.5 * C22969)) +
        (0.25 * C29569);
    const double cnst4547 =
        (((cnst4543 + (0.25 * C31219)) - (0.5 * C32869)) - (0.5 * C39469)) -
        (0.5 * C41119);
    gz[38] += cnst4547 + ((C82816 + (zAB * C82817)) + (zAB * C81750));
    const double C41669 =
        ((zAB * C82785) - (((C86989 * C87408) + C87564) * cnst3)) +
        (zAB * C81732);
    const double cnst4563 =
        (((0.25 * C18569) + (0.25 * C20219)) - (0.5 * C21869)) +
        (0.25 * C28469);
    const double cnst4567 =
        (((cnst4563 + (0.25 * C30119)) - (0.5 * C31769)) - (0.5 * C38369)) -
        (0.5 * C40019);
    gz[36] += cnst4567 + C41669;
    const double C41853 =
        ((zAB * C79039) - (((C84265 * C87409) + C87405) * cnst3)) +
        (zAB * C77979);
    const double cnst4583 =
        (((0.25 * C18753) + (0.25 * C20403)) - (0.5 * C22053)) +
        (0.25 * C28653);
    const double cnst4587 =
        (((cnst4583 + (0.25 * C30303)) - (0.5 * C31953)) - (0.5 * C38553)) -
        (0.5 * C40203);
    gx[37] += cnst4587 + C41853;
    const double C41486 =
        ((zAB * C80904) - (((C85631 * C87408) + C87488) * cnst3)) +
        (zAB * C79851);
    const double cnst4603 =
        (((0.25 * C18386) + (0.25 * C20036)) - (0.5 * C21686)) +
        (0.25 * C28286);
    const double cnst4607 =
        (((cnst4603 + (0.25 * C29936)) - (0.5 * C31586)) - (0.5 * C38186)) -
        (0.5 * C39836);
    gy[36] += cnst4607 + C41486;
    const double C84325 = (4 * C92152) - (((C84265 * C87368) * cnst1) +
                                          ((C88325 * C92023) * cnst38));
    const double C77987 = (((4 * C87438) - ((C84265 * C87410) * cnst3)) -
                           ((C84325 * p) * cnst3)) +
                          (zAB * C79055);
    const double cnst4632 =
        (((0.25 * C19303) + (0.25 * C20953)) - (0.5 * C22603)) +
        (0.25 * C29203);
    const double cnst4636 =
        (((cnst4632 + (0.25 * C30853)) - (0.5 * C32503)) - (0.5 * C39103)) -
        (0.5 * C40753);
    gx[38] += cnst4636 + (C77987 + (zAB * C77988));
    const double C41303 =
        (((cnst4449 - ((C84265 * C87408) * cnst3)) - C87436) + (zAB * C79023)) +
        (zAB * C77970);
    const double cnst4652 =
        (((0.25 * C18204) + (0.25 * C19853)) - (0.5 * C21503)) +
        (0.25 * C28103);
    const double cnst4656 =
        (((cnst4652 + (0.25 * C29753)) - (0.5 * C31403)) - (0.5 * C38003)) -
        (0.5 * C39653);
    gx[36] += cnst4656 + C41303;
}
