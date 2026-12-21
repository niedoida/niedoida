/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2200_1(const double ae,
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
    const double q = ce + de;
    const double C2476 = p + q;
    const double C5156 = C2476 * p;
    const double cnst0 = 1 / C5156;
    const double C2475 = p * q;
    const double cnst1 = 1 / p;
    const double cnst5 = 1 / q;
    const double C5147 =
        (((ae * yA) + (be * yB)) * cnst1) - (((ce * yC) + (de * yD)) * cnst5);
    const double C5181 = C5147 * C2475;
    const double C5150 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst5);
    const double C5183 = C5150 * C2475;
    const double cnst15 = 1 / (C2475 * (std::sqrt(C2476)));
    const double C5157 = std::pow(Pi, 2.5);
    const double C5197 = 4 * C5157;
    const double xAB = xA - xB;
    const double C5159 = bs[2];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst22 =
        -(((ce * de) * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst22);
    const double C5153 = ae * be;
    const double kab = std::exp(
        (-((C5153 * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C5243 = kcd * (kab * C5153);
    const double C5278 = C5159 * C5243;
    const double C5142 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst5);
    const double C5161 = bs[3];
    const double C5196 = kcd * (kab * C2475);
    const double C5279 = (C5161 * C5196) * ae;
    const double cnst41 =
        ((((xAB * C5278) * cnst1) + ((C5142 * C5279) * cnst0)) * C5197) *
        cnst15;
    const double C2968 = -cnst41;
    const double C5149 = be * zAB;
    const double C5154 = bs[1];
    const double C5275 = C5154 * C5243;
    const double C5276 = (C5159 * C5196) * ae;
    const double cnst50 =
        ((((xAB * C5275) * cnst1) + ((C5142 * C5276) * cnst0)) * C5197) *
        cnst15;
    const double C2516 = -cnst50;
    const double C4287 =
        -(((C2516 * C5149) * cnst1) + ((C2968 * C5183) * cnst0));
    const double C5146 = be * yAB;
    const double C5152 = bs[0];
    const double C5273 = C5152 * C5243;
    const double C5274 = (C5154 * C5196) * ae;
    const double cnst64 =
        ((((xAB * C5273) * cnst1) + ((C5142 * C5274) * cnst0)) * C5197) *
        cnst15;
    const double C2515 = -cnst64;
    const double C4286 =
        -(((C2515 * C5149) * cnst1) + ((C2516 * C5183) * cnst0));
    const double C2329 =
        -(((C4286 * C5146) * cnst1) + ((C4287 * C5181) * cnst0));
    const double C5139 = be * xAB;
    const double cnst72 = 2 * ((C5157 * kab) * kcd);
    const double C2980 = (cnst72 * C5152) * cnst15;
    const double cnst76 = 1 / C2476;
    const double C2981 = (cnst72 * C5154) * cnst15;
    const double C5689 = (C2981 * q) * cnst76;
    const double cnst79 = ((C2980 * C5139) * cnst1) + (C5142 * C5689);
    const double C2510 = -cnst79;
    const double C2996 = (cnst72 * C5159) * cnst15;
    const double C5692 = (C2996 * q) * cnst76;
    const double C2511 = -(((C2981 * C5139) * cnst1) + (C5142 * C5692));
    const double cnst86 = (C2511 * q) * cnst76;
    const double cnst88 = (C2510 - cnst86) * cnst1;
    const double C5270 = ae * cnst88;
    const double C828 =
        C5270 - (((C4286 * C5149) * cnst1) + ((C4287 * C5183) * cnst0));
    const double C5143 = 2 * p;
    const double cnst96 = 1 / (p * C5156);
    const double C5140 = ae * C2475;
    const double C5688 = C5142 * q;
    const double cnst97 = 1 / C5143;
    const double C3244 = (cnst72 * C5161) * cnst15;
    const double C5693 = (C3244 * q) * cnst76;
    const double C5702 = (C2996 - C5693) * cnst97;
    const double C5691 = C5150 * q;
    const double C5162 = bs[4];
    const double C3324 = (cnst72 * C5162) * cnst15;
    const double C5072 =
        -(((C3244 * C5149) * cnst1) + ((C3324 * C5691) * cnst76));
    const double C4097 = -(((C2996 * C5149) * cnst1) + (C5150 * C5693));
    const double C3056 =
        C5702 - (((C4097 * C5149) * cnst1) + ((C5072 * C5691) * cnst76));
    const double C5701 = (C2981 - C5692) * cnst97;
    const double C2918 = -(((C2981 * C5149) * cnst1) + (C5150 * C5692));
    const double cnst123 = (C4097 * q) * cnst76;
    const double C2767 =
        C5701 - (((C2918 * C5149) * cnst1) + (C5150 * cnst123));
    const double cnst130 =
        ((-(((C2767 * C5139) * cnst1) + ((C3056 * C5688) * cnst76))) * C5140) *
        cnst96;
    const double C5182 = C5143 * cnst130;
    const double cnst133 = -(((C828 * C5146) * cnst1) + (C5147 * C5182));
    const double C1937 = cnst133 + (zAB * C2329);
    const double C3403 =
        -(((C2516 * C5146) * cnst1) + ((C2968 * C5181) * cnst0));
    const double C3402 =
        -(((C2515 * C5146) * cnst1) + ((C2516 * C5181) * cnst0));
    const double C745 =
        C5270 - (((C3402 * C5146) * cnst1) + ((C3403 * C5181) * cnst0));
    const double C5690 = C5147 * q;
    const double C4163 =
        -(((C3244 * C5146) * cnst1) + ((C3324 * C5690) * cnst76));
    const double C3910 = -(((C2996 * C5146) * cnst1) + (C5147 * C5693));
    const double C3025 =
        C5702 - (((C3910 * C5146) * cnst1) + ((C4163 * C5690) * cnst76));
    const double C2886 = -(((C2981 * C5146) * cnst1) + (C5147 * C5692));
    const double cnst175 = (C3910 * q) * cnst76;
    const double C2633 =
        C5701 - (((C2886 * C5146) * cnst1) + (C5147 * cnst175));
    const double cnst182 =
        ((-(((C2633 * C5139) * cnst1) + ((C3025 * C5688) * cnst76))) * C5140) *
        cnst96;
    const double C5180 = C5143 * cnst182;
    const double cnst185 = -(((C745 * C5149) * cnst1) + (C5150 * C5180));
    const double C5271 = (C828 - C5182) * cnst97;
    const double C3227 =
        -(((C3244 * C5139) * cnst1) + ((C3324 * C5688) * cnst76));
    const double cnst193 = (C3227 * C5140) * cnst96;
    const double C5201 = C5143 * cnst193;
    const double C5277 = (C2968 - C5201) * cnst97;
    const double C5282 = C5162 * C5243;
    const double C5283 = ((bs[5]) * C5196) * ae;
    const double cnst200 =
        ((((xAB * C5282) * cnst1) + ((C5142 * C5283) * cnst0)) * C5197) *
        cnst15;
    const double C3328 = -cnst200;
    const double C5280 = C5161 * C5243;
    const double C5281 = (C5162 * C5196) * ae;
    const double cnst209 =
        ((((xAB * C5280) * cnst1) + ((C5142 * C5281) * cnst0)) * C5197) *
        cnst15;
    const double C3232 = -cnst209;
    const double C5019 =
        -(((C3232 * C5149) * cnst1) + ((C3328 * C5183) * cnst0));
    const double C4725 = -(((C2968 * C5149) * cnst1) + (C5150 * C5201));
    const double C3060 =
        C5277 - (((C4725 * C5149) * cnst1) + ((C5019 * C5183) * cnst0));
    const double C2964 = -(((C2996 * C5139) * cnst1) + (C5142 * C5693));
    const double cnst229 = (C2964 * q) * cnst76;
    const double cnst231 = (C2511 - cnst229) * cnst1;
    const double C5272 = ae * cnst231;
    const double cnst235 = (C4725 * C2475) * cnst0;
    const double C2564 =
        C5272 - (((C4287 * C5149) * cnst1) + (C5150 * cnst235));
    const double cnst242 =
        ((-(((C2564 * C5146) * cnst1) + ((C3060 * C5181) * cnst0))) * C5181) *
        cnst0;
    const double cnst246 = C5271 - (((cnst133 * C5146) * cnst1) + cnst242);
    const double C1842 = cnst246 + (zAB * cnst185);
    const double res0 = 3 * (C1842 + (yAB * C1937));
    gx[6] += res0;
    gy[16] += res0;
    gz[1] += res0;
    const double C2371 = cnst79 + C828;
    const double cnst251 = ((C2980 * C5146) * cnst1) + (C5147 * C5689);
    const double C2885 = -cnst251;
    const double cnst255 = (C2886 * q) * cnst76;
    const double cnst257 = ((C2885 * C5139) * cnst1) + (C5142 * cnst255);
    const double C2346 = cnst257 + cnst133;
    const double C1981 = C2346 + (yAB * C2371);
    const double C5700 = (C2980 - C5689) * cnst97;
    const double C659 = C5700 - (((C2510 * C5139) * cnst1) + (C5142 * cnst86));
    const double cnst266 = ((C2980 * C5149) * cnst1) + (C5150 * C5689);
    const double C2917 = -cnst266;
    const double cnst270 = (C2918 * q) * cnst76;
    const double C825 = C5700 - (((C2917 * C5149) * cnst1) + (C5150 * cnst270));
    const double C5227 = (C2767 * C5140) * cnst96;
    const double C5138 = ae * cnst1;
    const double C5174 = C5138 - 1;
    const double C5226 = C5174 * C825;
    const double C818 =
        ((C5226 - ((C828 * C5139) * cnst1)) - C5227) - (C5142 * C5182);
    const double cnst278 = C818 + C825;
    const double C2115 = cnst278 - C659;
    const double cnst286 =
        ((((zAB * C5278) * cnst1) + ((C5150 * C5279) * cnst0)) * C5197) *
        cnst15;
    const double C4724 = -cnst286;
    const double cnst288 = (C5072 * C5140) * cnst96;
    const double C5214 = C5143 * cnst288;
    const double C5291 = (C4724 - C5214) * cnst97;
    const double C5177 = C5142 * C2475;
    const double C4740 =
        C5291 - (((C4725 * C5139) * cnst1) + ((C5019 * C5177) * cnst0));
    const double C2947 =
        C5702 - (((C2964 * C5139) * cnst1) + ((C3227 * C5688) * cnst76));
    const double C5237 = (C2947 * C5140) * cnst96;
    const double C2493 =
        C5701 - (((C2511 * C5139) * cnst1) + (C5142 * cnst229));
    const double C5236 = C5174 * C2493;
    const double cnst306 = (C2918 - cnst123) * cnst1;
    const double C5290 = ae * cnst306;
    const double C4270 =
        C5290 - (((C4287 * C5139) * cnst1) + (C5142 * cnst235));
    const double C4406 = ((C5236 - ((C4270 * C5149) * cnst1)) - C5237) -
                         ((C4740 * C5183) * cnst0);
    const double cnst319 =
        ((C2115 * C5146) * cnst1) + ((C4406 * C5181) * cnst0);
    const double C1999 = (yAB * C2115) - cnst319;
    gz[15] += 3 * (C1999 + (xAB * C1981));
    const double C1272 = cnst185 + (yAB * C2329);
    const double cnst323 = (C2885 - cnst255) * cnst1;
    const double C5284 = ae * cnst323;
    const double C1378 =
        C5284 - (((C3402 * C5139) * cnst1) + ((C3403 * C5177) * cnst0));
    const double cnst332 = (C2886 - cnst175) * cnst1;
    const double C5286 = ae * cnst332;
    const double C3842 = -(((C2968 * C5146) * cnst1) + (C5147 * C5201));
    const double cnst340 = (C3842 * C2475) * cnst0;
    const double C3386 =
        C5286 - (((C3403 * C5139) * cnst1) + (C5142 * cnst340));
    const double cnst344 = (C3386 * C2475) * cnst0;
    const double cnst347 = -(((C1378 * C5149) * cnst1) + (C5150 * cnst344));
    const double cnst350 = (C2917 - cnst270) * cnst1;
    const double C5288 = ae * cnst350;
    const double cnst357 =
        ((((yAB * C5278) * cnst1) + ((C5147 * C5279) * cnst0)) * C5197) *
        cnst15;
    const double C3841 = -cnst357;
    const double cnst366 =
        ((((yAB * C5275) * cnst1) + ((C5147 * C5276) * cnst0)) * C5197) *
        cnst15;
    const double C3419 = -cnst366;
    const double C4436 =
        -(((C3419 * C5149) * cnst1) + ((C3841 * C5183) * cnst0));
    const double cnst380 =
        ((((yAB * C5273) * cnst1) + ((C5147 * C5274) * cnst0)) * C5197) *
        cnst15;
    const double C3418 = -cnst380;
    const double C4435 =
        -(((C3418 * C5149) * cnst1) + ((C3419 * C5183) * cnst0));
    const double C2168 =
        C5288 - (((C4435 * C5146) * cnst1) + ((C4436 * C5181) * cnst0));
    const double cnst392 = (C4163 * C5140) * cnst96;
    const double C5209 = C5143 * cnst392;
    const double C4797 = -(((C3841 * C5149) * cnst1) + (C5150 * C5209));
    const double cnst396 = (C4797 * C2475) * cnst0;
    const double C4318 =
        C5290 - (((C4436 * C5146) * cnst1) + (C5147 * cnst396));
    const double cnst399 = (C2168 - ((C4318 * C2475) * cnst0)) * cnst97;
    const double C4138 =
        -(((C3232 * C5146) * cnst1) + ((C3328 * C5181) * cnst0));
    const double C3029 =
        C5277 - (((C3842 * C5146) * cnst1) + ((C4138 * C5181) * cnst0));
    const double C2533 =
        C5272 - (((C3403 * C5146) * cnst1) + (C5147 * cnst340));
    const double cnst420 =
        ((-(((C2533 * C5149) * cnst1) + ((C3029 * C5183) * cnst0))) * C5177) *
        cnst0;
    const double cnst424 = cnst399 - (((cnst185 * C5139) * cnst1) + cnst420);
    const double C1290 = cnst424 + (yAB * cnst347);
    const double res1 = 3 * (C1290 + (xAB * C1272));
    gz[0] += res1;
    gx[5] += res1;
    gy[15] += res1;
    const double C1712 = cnst266 + C2168;
    const double C1541 =
        C5284 - (((C4435 * C5149) * cnst1) + ((C4436 * C5183) * cnst0));
    const double C5229 =
        ((-(((C2767 * C5146) * cnst1) + ((C3056 * C5690) * cnst76))) * C5140) *
        cnst96;
    const double C5206 = C5143 * C5229;
    const double C1551 =
        ((C5226 - ((C1541 * C5146) * cnst1)) - C5227) - (C5147 * C5206);
    const double C1335 = C1551 + (zAB * C1712);
    const double cnst445 = ((C2917 * C5139) * cnst1) + (C5142 * cnst270);
    const double C950 = -cnst445;
    const double C815 =
        -(((C825 * C5139) * cnst1) + ((C2767 * C5688) * cnst76));
    const double C575 = C815 + (zAB * C950);
    const double C1227 = C1842 - C575;
    gy[8] += 3 * (C1227 + (xAB * C1335));
    const double C2420 = cnst251 + C1541;
    const double C742 = C5700 - (((C2885 * C5146) * cnst1) + (C5147 * cnst255));
    const double cnst457 = C1551 + C825;
    const double C2196 = cnst457 - C742;
    const double C2035 = C2196 + (yAB * C2420);
    const double C906 = -cnst257;
    const double C732 =
        -(((C742 * C5139) * cnst1) + ((C2633 * C5688) * cnst76));
    const double C509 = C732 + (yAB * C906);
    const double C1181 = cnst246 + (yAB * cnst133);
    const double C1980 = C1181 - C509;
    gz[5] += 3 * (C1980 + (xAB * C2035));
    const double C897 =
        -(((C659 * C5146) * cnst1) + ((C2493 * C5690) * cnst76));
    const double cnst473 = C897 - cnst319;
    const double C1794 = cnst473 + (zAB * cnst347);
    const double res2 = 3 * (C1794 + (xAB * C1937));
    gy[18] += res2;
    gx[8] += res2;
    gz[3] += res2;
    const double C909 = cnst251 + C1378;
    const double cnst478 = ((C2917 * C5146) * cnst1) + (C5147 * cnst270);
    const double C926 = cnst478 + cnst347;
    const double C502 = C926 + (zAB * C909);
    const double C5223 = (C2633 * C5140) * cnst96;
    const double C5222 = C5174 * C742;
    const double C735 =
        ((C5222 - ((C745 * C5139) * cnst1)) - C5223) - (C5142 * C5180);
    const double cnst490 =
        ((C742 * C5149) * cnst1) + ((C2633 * C5691) * cnst76);
    const double C403 = (cnst490 + cnst424) + (zAB * C735);
    gx[1] += 3 * (C403 + (yAB * C502));
    const double C1001 = -cnst478;
    const double cnst500 =
        ((-(((C2918 * C5146) * cnst1) + (C5147 * cnst123))) * C5688) * cnst76;
    const double C992 = -(((C1001 * C5139) * cnst1) + cnst500);
    const double C518 = C992 + (zAB * C906);
    const double C5242 = C5138 * C5692;
    const double C5241 = C5174 * C2981;
    const double C2498 = ((C5241 - ((C2516 * C5139) * cnst1)) - C5242) -
                         ((C2968 * C5177) * cnst0);
    const double cnst509 = (C2498 * C2475) * cnst0;
    const double C5240 = C5138 * C5689;
    const double C5239 = C5174 * C2980;
    const double C2497 = ((C5239 - ((C2515 * C5139) * cnst1)) - C5240) -
                         ((C2516 * C5177) * cnst0);
    const double cnst523 =
        (((C5174 * C2510) - ((C2497 * C5139) * cnst1)) - (C5138 * cnst86)) -
        (C5142 * cnst509);
    const double C662 = cnst523 + C5270;
    const double C5252 = C5138 * C5693;
    const double C5251 = C5174 * C2996;
    const double C2952 =
        ((C5251 - ((C2968 * C5139) * cnst1)) - C5252) - (C5142 * C5201);
    const double cnst532 = (C2952 * C2475) * cnst0;
    const double cnst540 =
        (((C5174 * C2511) - ((C2498 * C5139) * cnst1)) - (C5138 * cnst229)) -
        (C5142 * cnst532);
    const double C2481 = cnst540 + C5272;
    const double cnst542 = (C2481 * C2475) * cnst0;
    const double C672 = -(((C662 * C5146) * cnst1) + (C5147 * cnst542));
    const double C5255 = (C3324 * C5140) * cnst96;
    const double C5254 = C5174 * C3244;
    const double C3231 = ((C5254 - ((C3232 * C5139) * cnst1)) - C5255) -
                         ((C3328 * C5177) * cnst0);
    const double cnst559 =
        (((C5174 * C2964) - ((C2952 * C5139) * cnst1)) - cnst193) -
        ((C3231 * C5177) * cnst0);
    const double C2951 = cnst559 + C5277;
    const double cnst566 =
        ((-(((C2481 * C5149) * cnst1) + ((C2951 * C5183) * cnst0))) * C5181) *
        cnst0;
    const double C690 = -(((C662 * C5149) * cnst1) + (C5150 * cnst542));
    const double C352 = (zAB * C672) - (((C690 * C5146) * cnst1) + cnst566);
    const double cnst574 = C352 + C518;
    gx[3] += 3 * (cnst574 + (xAB * C502));
    const double C1621 = cnst79 + C745;
    const double C1638 = cnst445 + cnst185;
    const double C1228 = C1638 + (zAB * C1621);
    const double C3553 = ((C5241 - ((C3419 * C5146) * cnst1)) - C5242) -
                         ((C3841 * C5181) * cnst0);
    const double cnst584 = (C3553 * C2475) * cnst0;
    const double C3552 = ((C5239 - ((C3418 * C5146) * cnst1)) - C5240) -
                         ((C3419 * C5181) * cnst0);
    const double cnst596 =
        (((C5174 * C2885) - ((C3552 * C5146) * cnst1)) - (C5138 * cnst255)) -
        (C5147 * cnst584);
    const double C1459 = cnst596 + C5284;
    const double C3915 =
        ((C5251 - ((C3841 * C5146) * cnst1)) - C5252) - (C5147 * C5209);
    const double cnst605 = (C3915 * C2475) * cnst0;
    const double cnst613 =
        (((C5174 * C2886) - ((C3553 * C5146) * cnst1)) - (C5138 * cnst175)) -
        (C5147 * cnst605);
    const double C3434 = cnst613 + C5286;
    const double C5205 = (C3434 * C2475) * cnst0;
    const double C1450 = -(((C1459 * C5139) * cnst1) + (C5142 * C5205));
    const double C5287 = (C3841 - C5209) * cnst97;
    const double cnst623 =
        ((((yAB * C5282) * cnst1) + ((C5147 * C5283) * cnst0)) * C5197) *
        cnst15;
    const double C4219 = -cnst623;
    const double cnst632 =
        ((((yAB * C5280) * cnst1) + ((C5147 * C5281) * cnst0)) * C5197) *
        cnst15;
    const double C4123 = -cnst632;
    const double C4168 = ((C5254 - ((C4123 * C5146) * cnst1)) - C5255) -
                         ((C4219 * C5181) * cnst0);
    const double cnst644 =
        (((C5174 * C3910) - ((C3915 * C5146) * cnst1)) - cnst392) -
        ((C4168 * C5181) * cnst0);
    const double C3930 = cnst644 + C5287;
    const double cnst651 =
        ((-(((C3434 * C5149) * cnst1) + ((C3930 * C5183) * cnst0))) * C5177) *
        cnst0;
    const double C1488 = -(((C1459 * C5149) * cnst1) + (C5150 * C5205));
    const double C1133 = (zAB * C1450) - (((C1488 * C5139) * cnst1) + cnst651);
    const double cnst659 = C1133 + C518;
    gy[1] += 3 * (cnst659 + (yAB * C1228));
    const double C2087 =
        C5288 - (((C4286 * C5139) * cnst1) + ((C4287 * C5177) * cnst0));
    const double C953 = cnst266 + C2087;
    const double C558 = C818 + (zAB * C953);
    const double C5249 = (C3056 * C5140) * cnst96;
    const double C5248 = C5174 * C2767;
    const double C2563 = ((C5248 - ((C2564 * C5139) * cnst1)) - C5249) -
                         ((C3060 * C5177) * cnst0);
    const double cnst681 =
        (((C5174 * C815) - ((C818 * C5139) * cnst1)) - cnst130) -
        ((C2563 * C5177) * cnst0);
    const double C322 = (cnst681 + C5271) + (zAB * C690);
    const double cnst682 = C322 + C575;
    gx[18] += 3 * (cnst682 + (xAB * C558));
    const double C1548 =
        -(((C825 * C5146) * cnst1) + ((C2767 * C5690) * cnst76));
    const double C631 = C1548 + (zAB * C1001);
    const double C501 = C1794 - C631;
    gx[16] += 3 * (C501 + (yAB * C558));
    const double C5048 =
        -(((C4123 * C5149) * cnst1) + ((C4219 * C5183) * cnst0));
    const double C3960 =
        C5287 - (((C4797 * C5149) * cnst1) + ((C5048 * C5183) * cnst0));
    const double C3464 =
        C5286 - (((C4436 * C5149) * cnst1) + (C5150 * cnst396));
    const double C3597 = ((C5248 - ((C3464 * C5146) * cnst1)) - C5249) -
                         ((C3960 * C5181) * cnst0);
    const double cnst718 =
        (((C5174 * C1548) - ((C1551 * C5146) * cnst1)) - C5229) -
        ((C3597 * C5181) * cnst0);
    const double C1114 = (cnst718 + ((C1541 - C5206) * cnst97)) + (zAB * C1488);
    const double cnst719 = C1114 + C631;
    gy[6] += 3 * (cnst719 + (yAB * C1335));
    const double C492 = C735 + (yAB * C909);
    const double C5247 = (C3025 * C5140) * cnst96;
    const double C5246 = C5174 * C2633;
    const double C2532 = ((C5246 - ((C2533 * C5139) * cnst1)) - C5247) -
                         ((C3029 * C5177) * cnst0);
    const double cnst737 =
        (((C5174 * C732) - ((C735 * C5139) * cnst1)) - cnst182) -
        ((C2532 * C5177) * cnst0);
    const double C312 = (cnst737 + ((C745 - C5180) * cnst97)) + (yAB * C672);
    const double cnst738 = C312 + C509;
    gx[0] += 3 * (cnst738 + (xAB * C492));
    const double C941 =
        -(((C659 * C5149) * cnst1) + ((C2493 * C5691) * cnst76));
    const double C340 = C941 + (zAB * C659);
    const double C1719 = -cnst490;
    const double C400 = C1719 + (zAB * C742);
    const double cnst747 = C403 + C400;
    gy[3] += 3 * ((cnst747 - C340) + (xAB * C1228));
    const double C1115 = C1488 + (zAB * C1459);
    const double C114 = C1133 + (xAB * C1115);
    const double C1058 = cnst347 + (zAB * C1378);
    const double C72 = (C518 + cnst574) + (xAB * C1058);
    gy[23] += (1.5 * C72) - (1.5 * C114);
    const double C323 = C690 + (zAB * C662);
    const double C77 = C352 + (yAB * C323);
    const double C383 = cnst185 + (zAB * C745);
    const double C119 = (C518 + cnst659) + (yAB * C383);
    gx[21] += (1.5 * C77) - (1.5 * C119);
    const double cnst761 = C1488 + C1001;
    const double C1326 = cnst761 + (yAB * C1712);
    const double C565 = C992 + (yAB * C950);
    const double cnst766 = (C3403 - cnst340) * cnst1;
    const double C2667 =
        cnst766 - (((C2533 * C5146) * cnst1) + ((C3029 * C5181) * cnst0));
    const double cnst774 = C1450 + C906;
    const double C755 = C906 + cnst774;
    const double cnst778 = (yAB * cnst185) - (((C755 * C5149) * cnst1) +
                                              ((C2667 * C5183) * cnst0));
    gy[5] += 3 * ((cnst778 - C565) + (xAB * C1326));
    const double cnst788 =
        ((((zAB * C5275) * cnst1) + ((C5150 * C5276) * cnst0)) * C5197) *
        cnst15;
    const double C4303 = -cnst788;
    const double C4567 = ((C5241 - ((C4303 * C5149) * cnst1)) - C5242) -
                         ((C4724 * C5183) * cnst0);
    const double cnst794 = (C4567 * C2475) * cnst0;
    const double cnst804 =
        ((((zAB * C5273) * cnst1) + ((C5150 * C5274) * cnst0)) * C5197) *
        cnst15;
    const double C4566 = ((C5239 - (((-cnst804) * C5149) * cnst1)) - C5240) -
                         ((C4303 * C5183) * cnst0);
    const double cnst813 =
        (((C5174 * C2917) - ((C4566 * C5149) * cnst1)) - (C5138 * cnst270)) -
        (C5150 * cnst794);
    const double C2249 = cnst813 + C5288;
    const double C4827 =
        ((C5251 - ((C4724 * C5149) * cnst1)) - C5252) - (C5150 * C5214);
    const double cnst822 = (C4827 * C2475) * cnst0;
    const double cnst828 =
        (((C5174 * C2918) - ((C4567 * C5149) * cnst1)) - (C5138 * cnst123)) -
        (C5150 * cnst822);
    const double C4348 = cnst828 + C5290;
    const double C5212 = (C4348 * C2475) * cnst0;
    const double C2240 = -(((C2249 * C5139) * cnst1) + (C5142 * C5212));
    const double cnst831 = C2240 + C950;
    const double C1990 = cnst831 + (zAB * C2371);
    const double cnst835 = (C4287 - cnst235) * cnst1;
    const double C2815 =
        cnst835 - (((C2564 * C5149) * cnst1) + ((C3060 * C5183) * cnst0));
    const double C855 = C950 + cnst831;
    const double cnst846 = (zAB * cnst133) - (((C855 * C5146) * cnst1) +
                                              ((C2815 * C5181) * cnst0));
    const double C1936 = cnst846 - C518;
    gz[16] += 3 * (C1936 + (yAB * C1990));
    const double C2258 = -(((C2249 * C5146) * cnst1) + (C5147 * C5212));
    const double cnst852 = C2258 + C1001;
    const double C2044 = cnst852 + (zAB * C2420);
    gz[8] += 3 * (C1936 + (xAB * C2044));
    const double C112 = cnst747 + (xAB * C383);
    const double cnst863 = ((C5174 * C659) - ((C662 * C5139) * cnst1)) -
                           ((C2493 * C5140) * cnst96);
    const double C652 =
        (cnst863 - (C5142 * cnst542)) + ((C2497 - cnst509) * cnst1);
    const double cnst874 = ((C5236 - ((C2481 * C5139) * cnst1)) - C5237) -
                           ((C2951 * C5177) * cnst0);
    const double C2480 = cnst874 + ((C2498 - cnst532) * cnst1);
    const double cnst880 = ((zAB * C652) - (((C652 * C5149) * cnst1) +
                                            ((C2480 * C5183) * cnst0))) +
                           C340;
    const double C70 = cnst880 + (xAB * C323);
    gx[23] += (1.5 * C70) - (1.5 * C112);
    const double C79 = cnst747 + (yAB * C1058);
    const double C1470 =
        (((C5222 - ((C1459 * C5146) * cnst1)) - C5223) - (C5147 * C5205)) +
        ((C3552 - cnst584) * cnst1);
    const double cnst902 = ((C5246 - ((C3434 * C5146) * cnst1)) - C5247) -
                           ((C3930 * C5181) * cnst0);
    const double C3568 = cnst902 + ((C3553 - cnst605) * cnst1);
    const double C1142 =
        (zAB * C1470) - (((C1470 * C5149) * cnst1) + ((C3568 * C5183) * cnst0));
    const double C121 = (C1142 + C400) + (yAB * C1115);
    gy[21] += (1.5 * C79) - (1.5 * C121);
    const double C1824 = cnst457 + (zAB * C2168);
    const double C116 = C1842 + (xAB * C1824);
    const double C1767 = cnst278 + (zAB * C2087);
    const double C74 = (C575 + cnst682) + (xAB * C1767);
    gz[23] += (1.5 * C74) - (1.5 * C116);
    const double C81 = C1794 + (yAB * C1767);
    const double C123 = (C631 + cnst719) + (yAB * C1824);
    gz[21] += (1.5 * C81) - (1.5 * C123);
    const double C1105 = (C1470 + C742) + (yAB * C1459);
    const double C1124 =
        (C732 - (((C1470 * C5139) * cnst1) + ((C3568 * C5177) * cnst0))) +
        (yAB * C1450);
    const double C107 = C1124 + (xAB * C1105);
    const double cnst932 = C735 + C742;
    const double C1048 = cnst932 + (yAB * C1378);
    const double C65 = (C509 + cnst738) + (xAB * C1048);
    gy[20] += (1.5 * C65) - (1.5 * C107);
    const double cnst935 = std::sqrt(3);
    const double C1569 = C1001 + cnst852;
    const double C1172 = C1569 + (zAB * C1541);
    const double cnst939 = 0.5 * cnst935;
    gy[13] += (cnst935 * (cnst846 + (xAB * C1172))) -
              ((cnst939 * C114) + (cnst939 * C72));
    const double C219 = cnst778 + (yAB * C1272);
    const double cnst953 =
        (C5287 - (((C3842 * C5139) * cnst1) + ((C4138 * C5177) * cnst0))) *
        C5177;
    const double C3387 =
        cnst766 - (((C3386 * C5139) * cnst1) + (cnst953 * cnst0));
    const double cnst960 = C672 + C906;
    const double C1369 = C906 + cnst960;
    const double C2132 =
        -(((C1369 * C5149) * cnst1) + ((C3387 * C5183) * cnst0));
    const double C252 =
        (C2132 + (xAB * cnst347)) + (xAB * (cnst347 + (xAB * C2329)));
    const double res3 = (1.5 * C252) - (1.5 * C219);
    gz[4] += res3;
    gx[9] += res3;
    gy[19] += res3;
    const double C2178 = C1001 + cnst761;
    const double C1814 = C2178 + (yAB * C2168);
    const double C109 = cnst778 + (xAB * C1814);
    const double C1757 = cnst347 + (yAB * C2087);
    const double cnst971 = C690 + C950;
    const double C2078 = C950 + cnst971;
    const double C1776 = C2132 + (yAB * C2078);
    const double C67 = C1776 + (xAB * C1757);
    gz[20] += (1.5 * C67) - (1.5 * C109);
    const double C549 = C926 + (yAB * C953);
    gx[15] += 3 * ((C1776 - C565) + (xAB * C549));
    const double C443 = C855 + (zAB * C828);
    gx[11] += (cnst935 * (cnst846 + (yAB * C443))) -
              ((cnst939 * C119) + (cnst939 * C77));
    const double C2277 =
        (((C5226 - ((C2249 * C5149) * cnst1)) - C5227) - (C5150 * C5212)) +
        ((C4566 - cnst794) * cnst1);
    const double C1881 = (C2277 + C825) + (zAB * C2249);
    const double cnst1003 =
        ((((zAB * C5282) * cnst1) + ((C5150 * C5283) * cnst0)) * C5197) *
        cnst15;
    const double cnst1012 =
        ((((zAB * C5280) * cnst1) + ((C5150 * C5281) * cnst0)) * C5197) *
        cnst15;
    const double C5078 = ((C5254 - (((-cnst1012) * C5149) * cnst1)) - C5255) -
                         (((-cnst1003) * C5183) * cnst0);
    const double cnst1024 =
        (((C5174 * C4097) - ((C4827 * C5149) * cnst1)) - cnst288) -
        ((C5078 * C5183) * cnst0);
    const double C4842 = cnst1024 + C5291;
    const double cnst1031 = ((C5248 - ((C4348 * C5149) * cnst1)) - C5249) -
                            ((C4842 * C5183) * cnst0);
    const double C4596 = cnst1031 + ((C4567 - cnst822) * cnst1);
    const double C1899 =
        (C815 - (((C2277 * C5139) * cnst1) + ((C4596 * C5177) * cnst0))) +
        (zAB * C2240);
    gz[13] += (cnst935 * (C1899 + (xAB * C1881))) -
              ((cnst939 * C116) + (cnst939 * C74));
    const double C1908 =
        (C1548 - (((C2277 * C5146) * cnst1) + ((C4596 * C5181) * cnst0))) +
        (zAB * C2258);
    gz[11] += (cnst935 * (C1908 + (yAB * C1881))) -
              ((cnst939 * C123) + (cnst939 * C81));
    const double C1162 = cnst457 + (yAB * C1541);
    gy[10] += (cnst935 * (C1181 + (xAB * C1162))) -
              ((cnst939 * C107) + (cnst939 * C65));
    const double C622 = C1719 + (yAB * C1001);
    const double C217 = (C1290 - C622) + (yAB * C549);
    const double C535 = C941 + (xAB * C950);
    const double C4271 =
        cnst835 - (((C4270 * C5139) * cnst1) + ((C4740 * C5177) * cnst0));
    const double C2077 =
        ((3 * (C2087 - ((C4270 * C2475) * cnst0))) * cnst97) -
        (((C2078 * C5139) * cnst1) + ((C4271 * C5177) * cnst0));
    const double C1746 = C2077 + (xAB * C2078);
    const double C210 = (C1746 - C535) + (xAB * (cnst971 + (xAB * C953)));
    gx[19] += (1.5 * C210) - (1.5 * C217);
    const double C221 = C1980 + (yAB * C1981);
    const double C5175 =
        (cnst231 - (((C2493 * C5139) * cnst1) + ((C2947 * C5688) * cnst76))) *
        C5140;
    const double C5216 = C5175 * cnst96;
    const double C648 =
        cnst88 - (((C659 * C5139) * cnst1) + ((C2493 * C5688) * cnst76));
    const double C5215 = C5174 * C648;
    const double C2141 = ((C5215 - ((C2078 * C5149) * cnst1)) - C5216) -
                         ((C4271 * C5183) * cnst0);
    const double C1970 = C2141 + (xAB * C2115);
    const double C214 = C1970 + (xAB * (C2115 + (xAB * C2371)));
    gz[19] += (1.5 * C214) - (1.5 * C221);
    const double C1218 = cnst774 + (yAB * C1621);
    const double cnst1108 = C1124 + C509;
    const double C177 = cnst1108 + (yAB * C1218);
    const double C1388 = cnst932 - C659;
    const double C1423 = ((C5215 - ((C1369 * C5146) * cnst1)) - C5216) -
                         ((C3387 * C5181) * cnst0);
    const double C1208 = C1423 + (xAB * C1388);
    const double C170 = C1208 + (xAB * (C1388 + (xAB * C1621)));
    gy[4] += (1.5 * C170) - (1.5 * C177);
    const double res4 = (cnst935 * (cnst846 + (zAB * C1937))) -
                        ((cnst939 * C219) + (cnst939 * C252));
    gz[2] += res4;
    gx[7] += res4;
    gy[17] += res4;
    const double C1871 = C2258 + (yAB * C2249);
    const double C4480 =
        -(((C4348 * C5146) * cnst1) + ((C4842 * C5181) * cnst0));
    const double C1890 =
        (yAB * C2240) - (((C2258 * C5139) * cnst1) + ((C4480 * C5177) * cnst0));
    gz[10] += (cnst935 * (C1890 + (xAB * C1871))) -
              ((cnst939 * C109) + (cnst939 * C67));
    const double C479 = C897 + (xAB * C906);
    const double C1151 = cnst473 + (xAB * cnst133);
    const double C256 = (C1151 - C479) + (xAB * (C2346 + (xAB * C2420)));
    const double cnst1150 = (C4436 - cnst396) * cnst1;
    const double cnst1156 =
        (C5291 - (((C4797 * C5146) * cnst1) + ((C5048 * C5181) * cnst0))) *
        C5181;
    const double C4451 =
        cnst1150 - (((C4318 * C5146) * cnst1) + (cnst1156 * cnst0));
    const double C5185 =
        (cnst332 - (((C2633 * C5146) * cnst1) + ((C3025 * C5690) * cnst76))) *
        C5140;
    const double C5225 = C5185 * cnst96;
    const double C1466 =
        cnst323 - (((C742 * C5146) * cnst1) + ((C2633 * C5690) * cnst76));
    const double C5224 = C5174 * C1466;
    const double C2231 = ((C5224 - ((C2178 * C5149) * cnst1)) - C5225) -
                         ((C4451 * C5183) * cnst0);
    const double C2034 = C2231 + (yAB * C2196);
    const double C263 = C2034 + (yAB * C2035);
    gz[9] += (1.5 * C256) - (1.5 * C263);
    const double C1803 = cnst424 + (xAB * cnst185);
    const double C254 = (C1803 - C535) + (xAB * (C1638 + (xAB * C1712)));
    const double C2177 =
        (3 * cnst399) - (((C2178 * C5146) * cnst1) + ((C4451 * C5181) * cnst0));
    const double C1813 = C2177 + (yAB * C2178);
    const double C261 = (C1813 - C622) + (yAB * C1326);
    gy[9] += (1.5 * C254) - (1.5 * C261);
    const double C1368 =
        ((3 * (C1378 - cnst344)) * cnst97) -
        (((C1369 * C5139) * cnst1) + ((C3387 * C5177) * cnst0));
    const double C1037 = C1368 + (xAB * C1369);
    const double C168 = (C1037 - C479) + (xAB * (cnst960 + (xAB * C909)));
    const double C790 = ((C5224 - ((C755 * C5139) * cnst1)) - C5225) -
                        ((C2667 * C5177) * cnst0);
    const double C393 = C790 + (yAB * C735);
    const double C175 = C393 + (yAB * C492);
    gx[4] += (1.5 * C168) - (1.5 * C175);
    const double C95 = C1813 + (yAB * C1814);
    const double C88 = C1803 + (xAB * (cnst185 + (xAB * C2168)));
    const double C53 = C1290 + (yAB * C1757);
    const double C46 = C1746 + (xAB * (C2078 + (xAB * C2087)));
    gz[24] += (((0.75 * C46) - (0.75 * C53)) - (0.75 * C88)) + (0.75 * C95);
    const double C5188 =
        (cnst306 - (((C2767 * C5149) * cnst1) + ((C3056 * C5691) * cnst76))) *
        C5140;
    const double C5231 = C5188 * cnst96;
    const double C2273 =
        cnst350 - (((C825 * C5149) * cnst1) + ((C2767 * C5691) * cnst76));
    const double C5230 = C5174 * C2273;
    const double C881 = ((C5230 - ((C855 * C5139) * cnst1)) - C5231) -
                        ((C2815 * C5177) * cnst0);
    const double C463 = C881 + (zAB * C818);
    gx[17] += (cnst935 * (C463 + (zAB * C558))) -
              ((cnst939 * C217) + (cnst939 * C210));
    const double cnst1249 = C1899 + C575;
    gz[17] += (cnst935 * (cnst1249 + (zAB * C1990))) -
              ((cnst939 * C221) + (cnst939 * C214));
    gy[2] += (cnst935 * (C1227 + (zAB * C1228))) -
             ((cnst939 * C177) + (cnst939 * C170));
    const double cnst1260 = C1908 + C631;
    gz[7] += (cnst935 * (cnst1260 + (zAB * C2044))) -
             ((cnst939 * C263) + (cnst939 * C256));
    const double cnst1272 =
        (cnst1150 - (((C3464 * C5149) * cnst1) + ((C3960 * C5183) * cnst0))) *
        C5181;
    const double C1199 =
        (((C5230 - ((C1569 * C5146) * cnst1)) - C5231) - (cnst1272 * cnst0)) +
        (zAB * C1551);
    gy[7] += (cnst935 * (C1199 + (zAB * C1335))) -
             ((cnst939 * C261) + (cnst939 * C254));
    const double C313 = C672 + (yAB * C662);
    const double C330 = C897 + (yAB * C659);
    const double cnst1291 = ((yAB * C652) - (((C652 * C5146) * cnst1) +
                                             ((C2480 * C5181) * cnst0))) +
                            C330;
    const double C63 = cnst1291 + (xAB * C313);
    const double C373 = C755 + (yAB * C745);
    const double C390 = C1466 + (yAB * C742);
    const double cnst1296 = C393 + C390;
    const double C105 = cnst1296 + (xAB * C373);
    gx[20] += (1.5 * C63) - (1.5 * C105);
    gy[0] += 3 * ((cnst1296 - C330) + (xAB * C1218));
    gx[2] += (cnst935 * (C501 + (zAB * C502))) -
             ((cnst939 * C175) + (cnst939 * C168));
    const double C460 = C2273 + (zAB * C825);
    const double cnst1309 = C1199 + C460;
    gy[11] += (cnst935 * (cnst1309 + (yAB * C1172))) -
              ((cnst939 * C121) + (cnst939 * C79));
    gz[6] += 3 * ((cnst1309 - C400) + (yAB * C2044));
    const double cnst1316 = C463 + C460;
    gx[13] += (cnst935 * (cnst1316 + (xAB * C443))) -
              ((cnst939 * C112) + (cnst939 * C70));
    gz[18] += 3 * ((cnst1316 - C340) + (xAB * C1990));
    const double C433 = cnst133 + (yAB * C828);
    gx[10] += (cnst935 * ((C330 + C1999) + (xAB * C433))) -
              ((cnst939 * C105) + (cnst939 * C63));
    const double C5289 = (C2249 - C5212) * cnst97;
    const double C1870 =
        (C5289 - (((C2258 * C5146) * cnst1) + ((C4480 * C5181) * cnst0))) +
        (yAB * C2258);
    const double C137 = C1870 + (yAB * C1871);
    const double cnst1343 =
        ((-(((C4348 * C5139) * cnst1) + ((C4842 * C5177) * cnst0))) * C5177) *
        cnst0;
    const double C130 =
        ((C5289 - (((C2240 * C5139) * cnst1) + cnst1343)) + (xAB * C2240)) +
        (xAB * (C2240 + (xAB * C2249)));
    const double cnst1348 = 0.25 * cnst935;
    const double cnst1349 = cnst1348 * C95;
    const double cnst1350 = cnst1348 * C88;
    const double cnst1351 = cnst1348 * C53;
    const double cnst1352 = cnst1348 * C46;
    gz[14] +=
        ((((cnst1351 - cnst1352) - cnst1350) + cnst1349) + (cnst939 * C130)) -
        (cnst939 * C137);
    const double cnst1359 = (C1459 - C5205) * cnst97;
    const double cnst1367 = ((C5224 - ((C1470 * C5146) * cnst1)) - C5225) -
                            ((C3568 * C5181) * cnst0);
    const double C93 =
        ((((cnst1367 + (3 * cnst1359)) + C1466) + (yAB * C1470)) + C390) +
        (yAB * C1105);
    const double cnst1380 =
        ((-(((C3434 * C5139) * cnst1) + ((C3930 * C5177) * cnst0))) * C5177) *
        cnst0;
    const double C86 =
        ((cnst1359 - (((C1450 * C5139) * cnst1) + cnst1380)) + (xAB * C1450)) +
        (xAB * (C1450 + (xAB * C1459)));
    const double C44 = C1037 + (xAB * (C1369 + (xAB * C1378)));
    const double C51 = cnst1296 + (yAB * C1048);
    gy[24] += (((0.75 * C44) - (0.75 * C51)) - (0.75 * C86)) + (0.75 * C93);
    const double C102 = cnst1309 + (zAB * C1824);
    const double C60 = cnst1316 + (zAB * C1767);
    gz[22] +=
        ((((cnst939 * C60) - (cnst1351 + cnst1352)) + cnst1350) + cnst1349) -
        (cnst939 * C102);
    const double C91 = (C509 + cnst1108) + (yAB * C373);
    const double C299 = C648 + (xAB * C659);
    const double C84 = (C299 + C1208) + (xAB * (cnst932 + (xAB * C745)));
    const double C49 = C312 + (yAB * C313);
    const double cnst1422 = ((C5215 - ((C652 * C5139) * cnst1)) - C5216) -
                            ((C2480 * C5177) * cnst0);
    const double cnst1424 =
        (((cnst1422 + ((3 * (C662 - cnst542)) * cnst97)) + C648) +
         (xAB * C652)) +
        C299;
    const double C40 = cnst1424 + (xAB * ((C652 + C659) + (xAB * C662)));
    gx[24] += (((0.75 * C40) - (0.75 * C49)) - (0.75 * C84)) + (0.75 * C91);
    const double C135 = (C390 + C2034) + (yAB * C1162);
    const double C128 = C1151 + (xAB * (cnst133 + (xAB * C1541)));
    const double cnst1434 = cnst1348 * C93;
    const double cnst1435 = cnst1348 * C86;
    const double cnst1436 = cnst1348 * C44;
    const double cnst1437 = cnst1348 * C51;
    gy[14] +=
        ((((cnst1437 - cnst1436) - cnst1435) + cnst1434) + (cnst939 * C128)) -
        (cnst939 * C135);
    const double C100 = C1114 + (zAB * C1115);
    const double C58 = C1794 + (zAB * C1058);
    gy[22] +=
        ((((cnst939 * C58) - (cnst1437 + cnst1436)) + cnst1435) + cnst1434) -
        (cnst939 * C100);
    const double C133 = C1181 + (yAB * C433);
    const double C126 = (C299 + C1970) + (xAB * (cnst278 + (xAB * C828)));
    const double cnst1456 = cnst1348 * C91;
    const double cnst1457 = cnst1348 * C84;
    const double cnst1458 = cnst1348 * C49;
    const double cnst1459 = cnst1348 * C40;
    gx[14] +=
        ((((cnst1458 - cnst1459) - cnst1457) + cnst1456) + (cnst939 * C126)) -
        (cnst939 * C133);
    const double C98 = C1842 + (zAB * C383);
    const double C56 = C322 + (zAB * C323);
    gx[22] +=
        ((((cnst939 * C56) - (cnst1458 + cnst1459)) + cnst1457) + cnst1456) -
        (cnst939 * C98);
    const double cnst1481 = ((C5230 - ((C2277 * C5149) * cnst1)) - C5231) -
                            ((C4596 * C5183) * cnst0);
    const double C144 =
        ((((cnst1481 + (3 * C5289)) + C2273) + (zAB * C2277)) + C460) +
        (zAB * C1881);
    const double cnst1495 =
        ((((0.25 * C46) + (0.25 * C53)) - (0.5 * C60)) + (0.25 * C88)) +
        (0.25 * C95);
    gz[12] +=
        (((cnst1495 - (0.5 * C102)) - (0.5 * C130)) - (0.5 * C137)) + C144;
    const double cnst1511 =
        ((((0.25 * C44) + (0.25 * C51)) - (0.5 * C58)) + (0.25 * C86)) +
        (0.25 * C93);
    gy[12] += (((cnst1511 - (0.5 * C100)) - (0.5 * C128)) - (0.5 * C135)) +
              ((C631 + cnst1260) + (zAB * C1172));
    const double cnst1527 =
        ((((0.25 * C40) + (0.25 * C49)) - (0.5 * C56)) + (0.25 * C84)) +
        (0.25 * C91);
    gx[12] += (((cnst1527 - (0.5 * C98)) - (0.5 * C126)) - (0.5 * C133)) +
              ((C575 + cnst1249) + (zAB * C443));
}
