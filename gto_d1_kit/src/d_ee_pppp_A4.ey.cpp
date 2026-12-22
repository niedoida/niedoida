/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1111_1(const double ae,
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
    const double zCD = zC - zD;
    const double zAB = zA - zB;
    const double q = ce + de;
    const double cnst0 = 1 / q;
    const double C9411 = be * zAB;
    const double C9457 = C9411 + (de * zCD);
    const double p = ae + be;
    const double C9603 = p + q;
    const double C12260 = C9603 * p;
    const double cnst1 = 1 / C12260;
    const double C9602 = p * q;
    const double cnst2 = 1 / p;
    const double C12264 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst0);
    const double C12295 = C12264 * C9602;
    const double cnst9 = 1 / (C9602 * (std::sqrt(C9603)));
    const double C12261 = std::pow(Pi, 2.5);
    const double C12293 = 4 * C12261;
    const double xAB = xA - xB;
    const double C12258 = bs[1];
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst16 =
        -(((ce * de) * cnst0) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst16);
    const double C12257 = ae * be;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C12257 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C12331 = kcd * (kab * C12257);
    const double C12385 = C12258 * C12331;
    const double C12253 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst0);
    const double C12269 = bs[2];
    const double C12292 = kcd * (kab * C9602);
    const double C12386 = (C12269 * C12292) * ae;
    const double cnst35 =
        ((((xAB * C12385) * cnst2) + ((C12253 * C12386) * cnst1)) * C12293) *
        cnst9;
    const double C9608 = -cnst35;
    const double C9403 = be * yAB;
    const double C12256 = bs[0];
    const double C12382 = C12256 * C12331;
    const double C12383 = (C12258 * C12292) * ae;
    const double cnst44 =
        ((((xAB * C12382) * cnst2) + ((C12253 * C12383) * cnst1)) * C12293) *
        cnst9;
    const double C4676 = -cnst44;
    const double C6259 =
        -(((C4676 * C9403) * cnst2) + ((C9608 * C12295) * cnst1));
    const double C12266 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst0);
    const double C12297 = C12266 * C9602;
    const double C7843 =
        -(((C4676 * C9411) * cnst2) + ((C9608 * C12297) * cnst1));
    const double C12388 = C12269 * C12331;
    const double C12271 = bs[3];
    const double C12389 = (C12271 * C12292) * ae;
    const double cnst68 =
        ((((xAB * C12388) * cnst2) + ((C12253 * C12389) * cnst1)) * C12293) *
        cnst9;
    const double C10121 = -cnst68;
    const double C11386 =
        -(((C9608 * C9411) * cnst2) + ((C10121 * C12297) * cnst1));
    const double cnst75 = (C11386 * C9602) * cnst1;
    const double C7960 = -(((C7843 * C9403) * cnst2) + (C12264 * cnst75));
    const double C9535 = C7960 * p;
    const double C2650 = -(((C6259 * C9457) + C9535) * cnst0);
    const double cnst81 = 1 / (2 * q);
    const double C9468 = C6259 * cnst81;
    const double C9574 = C7960 * cnst0;
    const double C9396 = be * xAB;
    const double cnst84 = 2 * ((C12261 * kab) * kcd);
    const double C5841 = (cnst84 * C12256) * cnst9;
    const double cnst88 = 1 / C9603;
    const double C9620 = (cnst84 * C12258) * cnst9;
    const double C13115 = (C9620 * q) * cnst88;
    const double cnst91 = ((C5841 * C9396) * cnst2) + (C12253 * C13115);
    const double C4672 = -cnst91;
    const double C10117 = (cnst84 * C12269) * cnst9;
    const double C13121 = (C10117 * q) * cnst88;
    const double C9600 = -(((C9620 * C9396) * cnst2) + (C12253 * C13121));
    const double cnst98 = (C9600 * q) * cnst88;
    const double cnst100 = (C4672 - cnst98) * cnst2;
    const double C12381 = ae * cnst100;
    const double C5665 =
        C12381 - (((C7843 * C9411) * cnst2) + (C12266 * cnst75));
    const double C12255 = 2 * p;
    const double cnst107 = 1 / (p * C12260);
    const double C12251 = ae * C9602;
    const double C13116 = C12253 * q;
    const double cnst108 = 1 / C12255;
    const double C10353 = (cnst84 * C12271) * cnst9;
    const double C13122 = (C10353 * q) * cnst88;
    const double C13129 = (C10117 - C13122) * cnst108;
    const double C13118 = C12266 * q;
    const double C12273 = bs[4];
    const double C10450 = (cnst84 * C12273) * cnst9;
    const double C12183 =
        -(((C10353 * C9411) * cnst2) + ((C10450 * C13118) * cnst88));
    const double C11082 = -(((C10117 * C9411) * cnst2) + (C12266 * C13122));
    const double C10274 =
        C13129 - (((C11082 * C9411) * cnst2) + ((C12183 * C13118) * cnst88));
    const double C13128 = (C9620 - C13121) * cnst108;
    const double C9702 = -(((C9620 * C9411) * cnst2) + (C12266 * C13121));
    const double cnst134 = (C11082 * q) * cnst88;
    const double C9778 =
        C13128 - (((C9702 * C9411) * cnst2) + (C12266 * cnst134));
    const double cnst140 =
        (-(((C9778 * C9396) * cnst2) + ((C10274 * C13116) * cnst88))) * C12251;
    const double cnst141 = cnst140 * cnst107;
    const double C12303 = C12255 * cnst141;
    const double C6743 = -(((C5665 * C9403) * cnst2) + (C12264 * C12303));
    const double C9496 = C6743 * p;
    const double C2812 = (C9468 - (C9457 * C9574)) - (C9496 * cnst0);
    const double C2150 = C2812 + (zAB * C2650);
    const double cnst146 = C2650 * cnst0;
    const double C9481 = C2812 * p;
    const double C2659 = (C9468 - (C9457 * cnst146)) - (C9481 * cnst0);
    const double C9544 = C7960 * cnst81;
    const double C10397 =
        -(((C10353 * C9396) * cnst2) + ((C10450 * C13116) * cnst88));
    const double cnst166 = (C10397 * C12251) * cnst107;
    const double C12313 = C12255 * cnst166;
    const double C11906 = -(((C10121 * C9411) * cnst2) + (C12266 * C12313));
    const double cnst170 = (C11906 * C9602) * cnst1;
    const double cnst172 = (C11386 - cnst170) * cnst2;
    const double C12390 = (C10121 - C12313) * cnst108;
    const double C12393 = C12273 * C12331;
    const double C12394 = ((bs[5]) * C12292) * ae;
    const double cnst179 =
        ((((xAB * C12393) * cnst2) + ((C12253 * C12394) * cnst1)) * C12293) *
        cnst9;
    const double C10454 = -cnst179;
    const double C12391 = C12271 * C12331;
    const double C12392 = (C12273 * C12292) * ae;
    const double cnst188 =
        ((((xAB * C12391) * cnst2) + ((C12253 * C12392) * cnst1)) * C12293) *
        cnst9;
    const double C10357 = -cnst188;
    const double C12158 =
        -(((C10357 * C9411) * cnst2) + ((C10454 * C12297) * cnst1));
    const double C10278 =
        C12390 - (((C11906 * C9411) * cnst2) + ((C12158 * C12297) * cnst1));
    const double C10140 = -(((C10117 * C9396) * cnst2) + (C12253 * C13122));
    const double cnst204 = (C10140 * q) * cnst88;
    const double cnst206 = (C9600 - cnst204) * cnst2;
    const double C12387 = ae * cnst206;
    const double C9782 =
        C12387 - (((C11386 * C9411) * cnst2) + (C12266 * cnst170));
    const double C10035 =
        cnst172 - (((C9782 * C9411) * cnst2) + ((C10278 * C12297) * cnst1));
    const double cnst217 = (C7843 - cnst75) * cnst2;
    const double C5798 =
        cnst217 - (((C5665 * C9411) * cnst2) + (C12266 * C12303));
    const double cnst226 =
        ((-(((C5798 * C9403) * cnst2) + ((C10035 * C12295) * cnst1))) * p) *
        cnst0;
    const double C9497 = ((C9574 - ((C6743 * C9457) * cnst0)) - cnst226) * p;
    const double C2821 =
        (((C2650 * cnst81) - ((C2812 * C9457) * cnst0)) + C9544) -
        (C9497 * cnst0);
    const double C226 = (C2821 + (zAB * C2659)) + (zCD * C2150);
    gx[53] += C226;
    gy[26] += C226;
    const double C9400 = C4676 * cnst81;
    const double cnst228 = C7843 * cnst0;
    const double C9441 = C5665 * cnst81;
    const double C1803 = (C9400 - (C9457 * cnst228)) - (C12255 * C9441);
    const double C1145 = C2812 + (yAB * C1803);
    const double cnst233 = zCD * C1145;
    const double C9530 = C7843 * cnst81;
    const double cnst235 = C7843 * p;
    const double C9402 = (-(((C4676 * C9457) + cnst235) * cnst0)) * cnst81;
    const double cnst238 = C1803 * cnst0;
    const double C1949 =
        (cnst228 - ((C5665 * C9457) * cnst0)) - ((C5798 * p) * cnst0);
    const double C1813 =
        ((C9402 - (C9457 * cnst238)) + C9530) - ((C1949 * p) * cnst0);
    const double C1159 = C2821 + (yAB * C1813);
    gx[71] += C1159 + cnst233;
    gz[17] += cnst233 + C1159;
    const double cnst256 =
        ((((yAB * C12382) * cnst2) + ((C12264 * C12383) * cnst1)) * C12293) *
        cnst9;
    const double C6288 = -cnst256;
    const double C9469 = C6288 * cnst81;
    const double cnst263 =
        ((((yAB * C12385) * cnst2) + ((C12264 * C12386) * cnst1)) * C12293) *
        cnst9;
    const double C10505 = -cnst263;
    const double C8107 =
        -(((C6288 * C9411) * cnst2) + ((C10505 * C12297) * cnst1));
    const double cnst269 = C8107 * cnst0;
    const double cnst275 = ((C5841 * C9403) * cnst2) + (C12264 * C13115);
    const double C5182 = -cnst275;
    const double C9672 = -(((C9620 * C9403) * cnst2) + (C12264 * C13121));
    const double cnst281 = (C9672 * q) * cnst88;
    const double cnst283 = (C5182 - cnst281) * cnst2;
    const double C12395 = ae * cnst283;
    const double cnst292 =
        ((((yAB * C12388) * cnst2) + ((C12264 * C12389) * cnst1)) * C12293) *
        cnst9;
    const double C11012 = -cnst292;
    const double C11451 =
        -(((C10505 * C9411) * cnst2) + ((C11012 * C12297) * cnst1));
    const double cnst299 = (C11451 * C9602) * cnst1;
    const double C7257 =
        C12395 - (((C8107 * C9411) * cnst2) + (C12266 * cnst299));
    const double C9506 = C7257 * cnst81;
    const double C3127 = (C9469 - (C9457 * cnst269)) - (C12255 * C9506);
    const double C2426 = C2812 + (xAB * C3127);
    const double cnst304 = zCD * C2426;
    const double C9545 = C8107 * cnst81;
    const double cnst306 = C8107 * p;
    const double C9471 = (-(((C6288 * C9457) + cnst306) * cnst0)) * cnst81;
    const double cnst309 = C3127 * cnst0;
    const double cnst317 = (C8107 - cnst299) * cnst2;
    const double C13117 = C12264 * q;
    const double C12305 =
        (-(((C9778 * C9403) * cnst2) + ((C10274 * C13117) * cnst88))) * C12251;
    const double C12348 = C12305 * cnst107;
    const double C12317 = C12255 * C12348;
    const double C7386 =
        cnst317 - (((C7257 * C9411) * cnst2) + (C12266 * C12317));
    const double C3272 =
        (cnst269 - ((C7257 * C9457) * cnst0)) - ((C7386 * p) * cnst0);
    const double C3136 =
        ((C9471 - (C9457 * cnst309)) + C9545) - ((C3272 * p) * cnst0);
    const double C2440 = C2821 + (xAB * C3136);
    gy[62] += C2440 + cnst304;
    gz[35] += cnst304 + C2440;
    const double C9455 = C9403 + (de * yCD);
    const double C3946 = -(((C7843 * C9455) + C9535) * cnst0);
    const double cnst339 = -(((C5665 * C9455) + C9496) * cnst0);
    const double C3450 = cnst339 + (zAB * C3946);
    const double cnst340 = zCD * C3450;
    const double C1793 = -(((C1803 * C9455) + C9481) * cnst0);
    const double cnst347 = ((C1949 * C9455) + C9497) * cnst0;
    const double C1206 = (zAB * C1793) - cnst347;
    gx[77] += C1206 + cnst340;
    const double C1214 = C1949 + (zAB * C1803);
    const double cnst349 = yCD * C1214;
    gx[79] += C1206 + cnst349;
    gz[25] += cnst349 + C1206;
    gz[23] += cnst340 + C1206;
    const double C9454 = C9396 + (de * xCD);
    const double C4162 = -(((C8107 * C9454) + C9535) * cnst0);
    const double cnst356 = ((C7257 * C9454) + C9496) * cnst0;
    const double cnst357 = -cnst356;
    const double C3633 = cnst357 + (zAB * C4162);
    const double cnst358 = zCD * C3633;
    const double C3091 = -(((C3127 * C9454) + C9481) * cnst0);
    const double cnst365 = ((C3272 * C9454) + C9497) * cnst0;
    const double C2533 = (zAB * C3091) - cnst365;
    gy[74] += C2533 + cnst358;
    const double C2564 = C3272 + (zAB * C3127);
    const double cnst367 = xCD * C2564;
    gy[78] += C2533 + cnst367;
    gz[51] += cnst367 + C2533;
    gz[47] += cnst358 + C2533;
    const double cnst368 = zCD * C1214;
    const double C12384 = (C5665 - C12303) * cnst108;
    const double C6227 = (3 * C12384) - (((C5798 * C9411) * cnst2) +
                                         ((C10035 * C12297) * cnst1));
    const double cnst386 =
        (((3 * C9441) - ((C5798 * C9457) * cnst0)) - ((C6227 * p) * cnst0)) * p;
    const double C1957 =
        ((cnst238 - ((C1949 * C9457) * cnst0)) + C9441) - (cnst386 * cnst0);
    const double C1228 = C1957 + (zAB * C1813);
    gx[80] += C1228 + cnst368;
    gz[26] += cnst368 + C1228;
    const double C10506 =
        -(((C9608 * C9403) * cnst2) + ((C10121 * C12295) * cnst1));
    const double cnst397 = (C10506 * C9602) * cnst1;
    const double C6243 =
        C12395 - (((C6259 * C9396) * cnst2) + (C12253 * cnst397));
    const double C11066 = -(((C10117 * C9403) * cnst2) + (C12264 * C13122));
    const double cnst408 = (C11066 * q) * cnst88;
    const double cnst410 = (C9672 - cnst408) * cnst2;
    const double C12397 = ae * cnst410;
    const double C11027 = -(((C10121 * C9403) * cnst2) + (C12264 * C12313));
    const double cnst418 = (C11027 * C9602) * cnst1;
    const double C10535 =
        C12397 - (((C10506 * C9396) * cnst2) + (C12253 * cnst418));
    const double cnst422 = (C10535 * C9602) * cnst1;
    const double C7945 = -(((C6243 * C9411) * cnst2) + (C12266 * cnst422));
    const double C9534 = C7945 * p;
    const double cnst427 = -(((C6243 * C9457) + C9534) * cnst0);
    const double C869 = cnst427 + (xAB * C2650);
    const double C9467 = C6243 * cnst81;
    const double C12396 = (C7257 - C12317) * cnst108;
    const double C12287 = C12253 * C9602;
    const double C10860 =
        -(((C9782 * C9403) * cnst2) + ((C10278 * C12295) * cnst1));
    const double C9511 =
        (C12396 - (((C6743 * C9396) * cnst2) + ((C10860 * C12287) * cnst1))) *
        p;
    const double C9523 = C9511 * cnst0;
    const double C9480 = ((C9467 - ((C7945 * C9457) * cnst0)) - C9523) * p;
    const double C9520 = C9480 * cnst0;
    const double cnst446 = (C9467 - ((cnst427 * C9457) * cnst0)) - C9520;
    const double C287 = (cnst446 + (xAB * C2659)) + (zCD * C869);
    gy[8] += C287;
    gx[35] += C287;
    const double cnst447 = C6259 * cnst0;
    const double C2596 = (C9469 - (C9454 * cnst447)) - (C12255 * C9467);
    const double C4000 = (C9545 - (C9454 * C9574)) - (C9534 * cnst0);
    const double C2103 = C4000 + (zAB * C2596);
    const double cnst455 = zCD * C2103;
    const double C2614 = (C9471 - (C9454 * cnst146)) - ((cnst427 * p) * cnst0);
    const double C2776 = ((C3127 * cnst81) - ((C2812 * C9454) * cnst0)) - C9520;
    const double C2119 = C2776 + (zAB * C2614);
    gy[20] += C2119 + cnst455;
    const double cnst464 = xCD * C2150;
    gy[24] += C2119 + cnst464;
    gx[47] += cnst455 + C2119;
    gx[51] += cnst464 + C2119;
    const double C3495 = C4000 + (xAB * C4162);
    const double cnst466 = zCD * C3495;
    const double C2395 = C2776 + (xAB * C3091);
    gy[56] += C2395 + cnst466;
    const double cnst468 = xCD * C2426;
    gy[60] += C2395 + cnst468;
    gz[33] += cnst468 + C2395;
    gz[29] += cnst466 + C2395;
    const double cnst475 =
        ((((zAB * C12382) * cnst2) + ((C12266 * C12383) * cnst1)) * C12293) *
        cnst9;
    const double C7872 = -cnst475;
    const double C9531 = C7872 * cnst81;
    const double cnst481 = ((C5841 * C9411) * cnst2) + (C12266 * C13115);
    const double C5578 = -cnst481;
    const double cnst483 = (C9702 * q) * cnst88;
    const double cnst485 = (C5578 - cnst483) * cnst2;
    const double C12399 = ae * cnst485;
    const double C7827 =
        C12399 - (((C7843 * C9396) * cnst2) + (C12253 * cnst75));
    const double C9529 = C7827 * cnst81;
    const double C3919 = (C9531 - (C9454 * cnst228)) - (C12255 * C9529);
    const double C3357 = C4000 + (yAB * C3919);
    const double cnst492 = zCD * C3357;
    const double cnst493 = C5841 * be;
    const double cnst502 =
        ((((zAB * C12385) * cnst2) + ((C12266 * C12386) * cnst1)) * C12293) *
        cnst9;
    const double C11385 = -cnst502;
    const double C12249 = ae * cnst2;
    const double C12328 = C12249 * C13115;
    const double C12285 = C12249 - 1;
    const double C12327 = C12285 * C5841;
    const double C8240 = ((C12327 - ((C7872 * C9411) * cnst2)) - C12328) -
                         ((C11385 * C12297) * cnst1);
    const double C9533 =
        (-(((cnst493 + (C7872 * C9457)) + (C8240 * p)) * cnst0)) * cnst81;
    const double C12804 = C5841 * cnst81;
    const double cnst514 = C5578 * cnst0;
    const double C13127 = (C5841 - C13115) * cnst108;
    const double C5706 =
        C13127 - (((C5578 * C9411) * cnst2) + (C12266 * cnst483));
    const double C1800 = (C12804 - (C9457 * cnst514)) - ((C5706 * p) * cnst0);
    const double C4645 = ((C12327 - ((C4676 * C9396) * cnst2)) - C12328) -
                         ((C9608 * C12287) * cnst1);
    const double C9399 = C4645 * cnst81;
    const double C4854 = cnst481 + C7827;
    const double C9450 = C4854 * cnst0;
    const double C12340 = (C9778 * C12251) * cnst107;
    const double C12339 = C12285 * C5706;
    const double C5141 =
        ((C12339 - ((C5665 * C9396) * cnst2)) - C12340) - (C12253 * C12303);
    const double C1471 = (C9399 - (C9457 * C9450)) - ((C5141 * p) * cnst0);
    const double C3972 = C1800 + C1471;
    const double C3937 = (C9533 - (C9454 * cnst238)) - ((C3972 * p) * cnst0);
    const double C3373 = (yAB * C3937) + C2776;
    gz[11] += C3373 + cnst492;
    const double cnst540 = xCD * C1145;
    gz[15] += C3373 + cnst540;
    const double C4153 =
        (C9545 - ((C4162 * C9454) * cnst0)) - ((C4000 * p) * cnst0);
    const double cnst556 =
        (C9506 - ((cnst357 * C9454) * cnst0)) -
        ((((C9506 - ((C6743 * C9454) * cnst0)) - C9523) * p) * cnst0);
    const double C361 = (cnst556 + (zAB * C4153)) + (xCD * C3633);
    gy[72] += C361;
    gz[45] += C361;
    const double C5227 =
        C12381 - (((C6259 * C9403) * cnst2) + (C12264 * cnst397));
    const double C11292 =
        -(((C10353 * C9403) * cnst2) + ((C10450 * C13117) * cnst88));
    const double C10244 =
        C13129 - (((C11066 * C9403) * cnst2) + ((C11292 * C13117) * cnst88));
    const double C9732 =
        C13128 - (((C9672 * C9403) * cnst2) + (C12264 * cnst408));
    const double cnst584 =
        (-(((C9732 * C9396) * cnst2) + ((C10244 * C13116) * cnst88))) * C12251;
    const double cnst585 = cnst584 * cnst107;
    const double C12302 = C12255 * cnst585;
    const double C8150 = -(((C5227 * C9411) * cnst2) + (C12266 * C12302));
    const double C9547 = C8150 * p;
    const double cnst590 = -(((C5227 * C9457) + C9547) * cnst0);
    const double C2081 = cnst590 + (yAB * C2650);
    const double C9435 = C5227 * cnst81;
    const double C9452 =
        (C12384 - (((C6743 * C9403) * cnst2) + ((C10860 * C12295) * cnst1))) *
        p;
    const double C9462 = C9452 * cnst0;
    const double C9437 = ((C9435 - ((C8150 * C9457) * cnst0)) - C9462) * p;
    const double C9459 = C9437 * cnst0;
    const double cnst604 = (C9435 - ((cnst590 * C9457) * cnst0)) - C9459;
    const double C163 = (cnst604 + (yAB * C2659)) + (zCD * C2081);
    gx[44] += C163;
    gy[17] += C163;
    const double C1530 = (C9400 - (C9455 * cnst447)) - (C12255 * C9435);
    const double C4027 = (C9530 - (C9455 * C9574)) - (C9547 * cnst0);
    const double C984 = C4027 + (zAB * C1530);
    const double cnst612 = zCD * C984;
    const double C1550 = (C9402 - (C9455 * cnst146)) - ((cnst590 * p) * cnst0);
    const double C1705 = ((C1803 * cnst81) - ((C2812 * C9455) * cnst0)) - C9459;
    const double C999 = C1705 + (zAB * C1550);
    gx[50] += C999 + cnst612;
    const double cnst621 = yCD * C2150;
    gx[52] += C999 + cnst621;
    gy[23] += cnst612 + C999;
    gy[25] += cnst621 + C999;
    const double C3381 = C4027 + (yAB * C3946);
    const double cnst623 = zCD * C3381;
    const double C1137 = C1705 + (yAB * C1793);
    gx[68] += C1137 + cnst623;
    const double cnst625 = yCD * C1145;
    gx[70] += C1137 + cnst625;
    gz[16] += cnst625 + C1137;
    gz[14] += cnst623 + C1137;
    const double C8412 =
        C12399 - (((C8107 * C9403) * cnst2) + (C12264 * cnst299));
    const double C9562 = C8412 * cnst81;
    const double C4189 = (C9531 - (C9455 * cnst269)) - (C12255 * C9562);
    const double C3519 = C4027 + (xAB * C4189);
    const double cnst634 = zCD * C3519;
    const double C6523 = ((C12327 - ((C6288 * C9403) * cnst2)) - C12328) -
                         ((C10505 * C12295) * cnst1);
    const double C9483 = C6523 * cnst81;
    const double C6869 = cnst481 + C8412;
    const double C9518 = C6869 * cnst0;
    const double C7130 =
        ((C12339 - ((C7257 * C9403) * cnst2)) - C12340) - (C12264 * C12317);
    const double C3046 = (C9483 - (C9457 * C9518)) - ((C7130 * p) * cnst0);
    const double C4289 = C1800 + C3046;
    const double C4207 = (C9533 - (C9455 * cnst309)) - ((C4289 * p) * cnst0);
    const double C3534 = (xAB * C4207) + C1705;
    gz[32] += C3534 + cnst634;
    const double cnst654 = yCD * C2426;
    gz[34] += C3534 + cnst654;
    const double cnst656 = C3946 * cnst0;
    const double C9537 = C4027 * p;
    const double C3955 = (C9530 - (C9455 * cnst656)) - (C9537 * cnst0);
    const double cnst667 = ((C9441 - ((C6743 * C9455) * cnst0)) - C9462) * p;
    const double cnst669 =
        (C9441 - ((cnst339 * C9455) * cnst0)) - (cnst667 * cnst0);
    const double C200 = (cnst669 + (zAB * C3955)) + (yCD * C3450);
    gx[76] += C200;
    gz[22] += C200;
    const double cnst670 = zCD * C2564;
    const double cnst684 = (C11292 * C12251) * cnst107;
    const double C12320 = C12255 * cnst684;
    const double C11949 = -(((C11012 * C9411) * cnst2) + (C12266 * C12320));
    const double cnst688 = (C11949 * C9602) * cnst1;
    const double cnst690 = (C11451 - cnst688) * cnst2;
    const double C12398 = (C11012 - C12320) * cnst108;
    const double cnst697 =
        ((((yAB * C12393) * cnst2) + ((C12264 * C12394) * cnst1)) * C12293) *
        cnst9;
    const double C11334 = -cnst697;
    const double cnst706 =
        ((((yAB * C12391) * cnst2) + ((C12264 * C12392) * cnst1)) * C12293) *
        cnst9;
    const double C11238 = -cnst706;
    const double C12173 =
        -(((C11238 * C9411) * cnst2) + ((C11334 * C12297) * cnst1));
    const double C11160 =
        C12398 - (((C11949 * C9411) * cnst2) + ((C12173 * C12297) * cnst1));
    const double C10673 =
        C12397 - (((C11451 * C9411) * cnst2) + (C12266 * cnst688));
    const double C10920 =
        cnst690 - (((C10673 * C9411) * cnst2) + ((C11160 * C12297) * cnst1));
    const double C7811 = (3 * C12396) - (((C7386 * C9411) * cnst2) +
                                         ((C10920 * C12297) * cnst1));
    const double cnst731 =
        (((3 * C9506) - ((C7386 * C9457) * cnst0)) - ((C7811 * p) * cnst0)) * p;
    const double C3280 =
        ((cnst309 - ((C3272 * C9457) * cnst0)) + C9506) - (cnst731 * cnst0);
    const double C2578 = C3280 + (zAB * C3136);
    gy[80] += C2578 + cnst670;
    gz[53] += cnst670 + C2578;
    const double cnst736 = ((C7827 * C9455) + C9534) * cnst0;
    const double cnst737 = -cnst736;
    const double C1053 = cnst737 + (xAB * C3946);
    const double cnst747 = (C9702 - cnst134) * cnst2;
    const double C12401 = ae * cnst747;
    const double C11509 =
        C12401 - (((C11451 * C9403) * cnst2) + (C12264 * cnst688));
    const double C12322 = (C11509 * C9602) * cnst1;
    const double cnst752 = (C8412 - C12322) * cnst108;
    const double C11281 =
        -(((C10357 * C9403) * cnst2) + ((C10454 * C12295) * cnst1));
    const double C10248 =
        C12390 - (((C11027 * C9403) * cnst2) + ((C11281 * C12295) * cnst1));
    const double C9736 =
        C12387 - (((C10506 * C9403) * cnst2) + (C12264 * cnst418));
    const double cnst772 =
        (-(((C9736 * C9411) * cnst2) + ((C10248 * C12297) * cnst1))) * C12287;
    const double C9571 =
        (cnst752 - (((C8150 * C9396) * cnst2) + (cnst772 * cnst1))) * p;
    const double C9584 = C9571 * cnst0;
    const double C9581 =
        (((C9529 - ((C7945 * C9455) * cnst0)) - C9584) * p) * cnst0;
    const double cnst777 = (C9529 - ((cnst737 * C9455) * cnst0)) - C9581;
    const double C448 = (cnst777 + (xAB * C3955)) + (yCD * C1053);
    gz[4] += C448;
    gx[58] += C448;
    const double cnst778 = yCD * C3357;
    const double C9532 = (-(((C7872 * C9455) + cnst306) * cnst0)) * cnst81;
    const double C3928 = (C9532 - (C9454 * cnst656)) - ((cnst737 * p) * cnst0);
    const double C4009 = ((C4189 * cnst81) - ((C4027 * C9454) * cnst0)) - C9581;
    const double C3365 = C4009 + (yAB * C3928);
    gz[10] += C3365 + cnst778;
    const double cnst791 = xCD * C3381;
    gz[12] += C3365 + cnst791;
    gx[64] += cnst778 + C3365;
    gx[66] += cnst791 + C3365;
    const double cnst792 = yCD * C3495;
    const double C4171 = -(((C4189 * C9454) + C9537) * cnst0);
    const double C3503 = C4009 + (xAB * C4171);
    gz[28] += C3503 + cnst792;
    const double cnst797 = xCD * C3519;
    gz[30] += C3503 + cnst797;
    gy[57] += cnst797 + C3503;
    gy[55] += cnst792 + C3503;
    const double cnst798 = yCD * C2103;
    const double C9470 =
        (-(((cnst493 + (C6288 * C9455)) + (C6523 * p)) * cnst0)) * cnst81;
    const double cnst804 = C1530 * cnst0;
    const double cnst807 = C5182 * cnst0;
    const double C5310 =
        C13127 - (((C5182 * C9403) * cnst2) + (C12264 * cnst281));
    const double C1527 = (C12804 - (C9455 * cnst807)) - ((C5310 * p) * cnst0);
    const double C4766 = cnst275 + C6243;
    const double C9447 = C4766 * cnst0;
    const double C12338 = (C9732 * C12251) * cnst107;
    const double C12337 = C12285 * C5310;
    const double C4960 =
        ((C12337 - ((C5227 * C9396) * cnst2)) - C12338) - (C12253 * C12302);
    const double C1363 = (C9399 - (C9455 * C9447)) - ((C4960 * p) * cnst0);
    const double C2622 = C1527 + C1363;
    const double C2605 = (C9470 - (C9454 * cnst804)) - ((C2622 * p) * cnst0);
    const double C2111 = (zAB * C2605) + C4009;
    gy[19] += C2111 + cnst798;
    const double cnst827 = xCD * C984;
    gy[21] += C2111 + cnst827;
    const double cnst831 = ((C8412 * C9454) + C9547) * cnst0;
    const double cnst832 = -cnst831;
    const double C2448 = cnst832 + (yAB * C4162);
    const double cnst843 =
        (C9562 - ((cnst832 * C9454) * cnst0)) -
        ((((C9562 - ((C8150 * C9454) * cnst0)) - C9584) * p) * cnst0);
    const double C485 = (cnst843 + (yAB * C4153)) + (xCD * C2448);
    gz[36] += C485;
    gy[63] += C485;
    const double cnst844 = yCD * C984;
    const double cnst846 = C6259 * p;
    const double C9401 = (-(((C4676 * C9455) + cnst846) * cnst0)) * cnst81;
    const double cnst856 = (C6259 - cnst397) * cnst2;
    const double C5358 =
        cnst856 - (((C5227 * C9403) * cnst2) + (C12264 * C12302));
    const double C1610 =
        (cnst447 - ((C5227 * C9455) * cnst0)) - ((C5358 * p) * cnst0);
    const double C1540 =
        ((C9401 - (C9455 * cnst804)) + C9468) - ((C1610 * p) * cnst0);
    const double cnst875 = (C10506 - cnst418) * cnst2;
    const double C9987 =
        cnst875 - (((C9736 * C9403) * cnst2) + ((C10248 * C12295) * cnst1));
    const double cnst886 =
        (-(((C5358 * C9411) * cnst2) + ((C9987 * C12297) * cnst1))) * p;
    const double C9548 =
        ((C9574 - ((C8150 * C9455) * cnst0)) - (cnst886 * cnst0)) * p;
    const double C4036 =
        (((C3946 * cnst81) - ((C4027 * C9455) * cnst0)) + C9544) -
        (C9548 * cnst0);
    const double C991 = C4036 + (zAB * C1540);
    gx[49] += C991 + cnst844;
    gy[22] += cnst844 + C991;
    const double C137 = (C4036 + (yAB * C3955)) + (yCD * C3381);
    gx[67] += C137;
    gz[13] += C137;
    const double cnst891 = yCD * C3519;
    const double cnst892 = C4189 * cnst0;
    const double C8539 =
        cnst317 - (((C8412 * C9403) * cnst2) + (C12264 * C12322));
    const double C4265 =
        (cnst269 - ((C8412 * C9455) * cnst0)) - ((C8539 * p) * cnst0);
    const double C4198 =
        ((C9532 - (C9455 * cnst892)) + C9545) - ((C4265 * p) * cnst0);
    const double C3526 = C4036 + (xAB * C4198);
    gz[31] += C3526 + cnst891;
    gy[58] += cnst891 + C3526;
    const double cnst908 = yCD * C2448;
    const double cnst912 = ((C4265 * C9454) + C9548) * cnst0;
    const double C3572 = (yAB * C4171) - cnst912;
    gz[37] += C3572 + cnst908;
    const double C3588 = C4265 + (yAB * C4189);
    const double cnst914 = xCD * C3588;
    gz[39] += C3572 + cnst914;
    gy[66] += cnst914 + C3572;
    gy[64] += cnst908 + C3572;
    const double C915 = C1610 + (yAB * C1530);
    const double cnst916 = yCD * C915;
    const double cnst926 = (C5227 - C12302) * cnst108;
    const double C6095 = (3 * cnst926) - (((C5358 * C9403) * cnst2) +
                                          ((C9987 * C12295) * cnst1));
    const double cnst935 =
        (((3 * C9435) - ((C5358 * C9455) * cnst0)) - ((C6095 * p) * cnst0)) * p;
    const double C1618 =
        ((cnst804 - ((C1610 * C9455) * cnst0)) + C9435) - (cnst935 * cnst0);
    const double C922 = C1618 + (yAB * C1540);
    gx[40] += C922 + cnst916;
    gy[13] += cnst916 + C922;
    const double C11415 =
        C12401 - (((C11386 * C9396) * cnst2) + (C12253 * cnst170));
    const double cnst948 = (C11415 * C9602) * cnst1;
    const double C7858 =
        cnst217 - (((C7827 * C9396) * cnst2) + (C12253 * cnst948));
    const double C3918 =
        (cnst228 - ((C7827 * C9454) * cnst0)) - ((C7858 * p) * cnst0);
    const double C3288 = C3918 + (xAB * C3919);
    const double cnst953 = xCD * C3288;
    const double cnst958 = C3919 * cnst0;
    const double cnst960 =
        ((-(((C7872 * C9454) + cnst235) * cnst0)) * cnst81) - (C9454 * cnst958);
    const double C3910 = (cnst960 + C9530) - ((C3918 * p) * cnst0);
    const double cnst982 =
        ((((zAB * C12388) * cnst2) + ((C12266 * C12389) * cnst1)) * C12293) *
        cnst9;
    const double C11891 = -cnst982;
    const double cnst984 = (C12183 * C12251) * cnst107;
    const double C12325 = C12255 * cnst984;
    const double C12402 = (C11891 - C12325) * cnst108;
    const double cnst990 =
        (C12402 - (((C11906 * C9396) * cnst2) + ((C12158 * C12287) * cnst1))) *
        C12287;
    const double C11666 =
        cnst172 - (((C11415 * C9396) * cnst2) + (cnst990 * cnst1));
    const double C9000 =
        ((3 * (C7827 - cnst948)) * cnst108) -
        (((C7858 * C9396) * cnst2) + ((C11666 * C12287) * cnst1));
    const double cnst1002 =
        (((3 * C9529) - ((C7858 * C9454) * cnst0)) - ((C9000 * p) * cnst0)) * p;
    const double C3909 =
        ((cnst958 - ((C3918 * C9454) * cnst0)) + C9529) - (cnst1002 * cnst0);
    const double C3287 = C3909 + (xAB * C3910);
    gz[0] += C3287 + cnst953;
    gx[54] += cnst953 + C3287;
    const double C6274 =
        cnst856 - (((C6243 * C9396) * cnst2) + (C12253 * cnst422));
    const double C2595 =
        (cnst447 - ((C6243 * C9454) * cnst0)) - ((C6274 * p) * cnst0);
    const double C1965 = C2595 + (xAB * C2596);
    const double cnst1014 = xCD * C1965;
    const double cnst1019 = C2596 * cnst0;
    const double cnst1021 =
        ((-(((C6288 * C9454) + cnst846) * cnst0)) * cnst81) -
        (C9454 * cnst1019);
    const double C2587 = (cnst1021 + C9468) - ((C2595 * p) * cnst0);
    const double cnst1042 =
        (C12398 - (((C11027 * C9396) * cnst2) + ((C11281 * C12287) * cnst1))) *
        C12287;
    const double C10786 =
        cnst875 - (((C10535 * C9396) * cnst2) + (cnst1042 * cnst1));
    const double C7416 =
        ((3 * (C6243 - cnst422)) * cnst108) -
        (((C6274 * C9396) * cnst2) + ((C10786 * C12287) * cnst1));
    const double cnst1054 =
        (((3 * C9467) - ((C6274 * C9454) * cnst0)) - ((C7416 * p) * cnst0)) * p;
    const double C2586 =
        ((cnst1019 - ((C2595 * C9454) * cnst0)) + C9467) - (cnst1054 * cnst0);
    const double C1964 = C2586 + (xAB * C2587);
    gy[0] += C1964 + cnst1014;
    gx[27] += cnst1014 + C1964;
    const double cnst1056 = xCD * C2103;
    const double C9569 =
        (-(((C6274 * C9411) * cnst2) + ((C10786 * C12297) * cnst1))) * p;
    const double C3991 =
        (((C4162 * cnst81) - ((C4000 * C9454) * cnst0)) + C9544) -
        ((((C9574 - ((C7945 * C9454) * cnst0)) - (C9569 * cnst0)) * p) * cnst0);
    const double C2102 = C3991 + (zAB * C2587);
    gy[18] += C2102 + cnst1056;
    gx[45] += cnst1056 + C2102;
    const double C235 = (C3991 + (xAB * C4153)) + (xCD * C3495);
    gy[54] += C235;
    gz[27] += C235;
    const double cnst1076 = xCD * C3357;
    const double C3356 = C3991 + (yAB * C3910);
    gz[9] += C3356 + cnst1076;
    gx[63] += cnst1076 + C3356;
    const double cnst1078 = yCD * C3588;
    const double cnst1094 =
        (C12402 - (((C11949 * C9403) * cnst2) + ((C12173 * C12295) * cnst1))) *
        C12295;
    const double C11754 =
        cnst690 - (((C11509 * C9403) * cnst2) + (cnst1094 * cnst1));
    const double C9262 = (3 * cnst752) - (((C8539 * C9403) * cnst2) +
                                          ((C11754 * C12295) * cnst1));
    const double cnst1106 =
        (((3 * C9562) - ((C8539 * C9455) * cnst0)) - ((C9262 * p) * cnst0)) * p;
    const double C4273 =
        ((cnst892 - ((C4265 * C9455) * cnst0)) + C9562) - (cnst1106 * cnst0);
    const double C3595 = C4273 + (yAB * C4198);
    gz[40] += C3595 + cnst1078;
    gy[67] += cnst1078 + C3595;
    const double C1308 = -(((C4645 * C9457) + (C4854 * p)) * cnst0);
    const double C800 = C1471 + (zAB * C1308);
    const double cnst1113 = C1308 * cnst0;
    const double C1318 = (C9399 - (C9457 * cnst1113)) - ((C1471 * p) * cnst0);
    const double C9422 = C1308 * cnst81;
    const double C12306 =
        (cnst747 - (((C9778 * C9411) * cnst2) + ((C10274 * C13118) * cnst88))) *
        C12251;
    const double C12350 = C12306 * cnst107;
    const double C9387 =
        cnst485 - (((C5706 * C9411) * cnst2) + ((C9778 * C13118) * cnst88));
    const double C12349 = C12285 * C9387;
    const double C6065 = ((C12349 - ((C5798 * C9396) * cnst2)) - C12350) -
                         ((C10035 * C12287) * cnst1);
    const double C9432 =
        ((C9450 - ((C5141 * C9457) * cnst0)) - ((C6065 * p) * cnst0)) * p;
    const double C1480 =
        ((C9422 - ((C1471 * C9457) * cnst0)) + (C4854 * cnst81)) -
        (C9432 * cnst0);
    gx[26] += (C1480 + (zAB * C1318)) + (zCD * C800);
    const double C8453 = cnst275 + C7257;
    const double C4423 = -(((C8240 * C9455) + (C8453 * p)) * cnst0);
    const double C4911 = -(((C5182 * C9396) * cnst2) + (C12253 * cnst281));
    const double C12809 = C4911 * p;
    const double cnst1154 = ((C4672 * C9455) + C12809) * cnst0;
    const double C4108 = cnst1154 + cnst339;
    const double C3726 = C4108 + (xAB * C4423);
    const double C12352 = C12249 * C13121;
    const double C12351 = C12285 * C9620;
    const double C11480 = ((C12351 - ((C11385 * C9411) * cnst2)) - C12352) -
                          ((C11891 * C12297) * cnst1);
    const double cnst1168 = (C11480 * C9602) * cnst1;
    const double cnst1174 =
        (((C12285 * C5578) - ((C8240 * C9411) * cnst2)) - (C12249 * cnst483)) -
        (C12266 * cnst1168);
    const double C8841 = cnst1174 + C12399;
    const double C9568 = C8841 * cnst81;
    const double C4450 =
        (C9531 - (((C5578 * be) + (C8240 * C9457)) * cnst0)) - (C12255 * C9568);
    const double C5446 = -(((C5578 * C9403) * cnst2) + (C12264 * cnst483));
    const double C12817 = C5446 * p;
    const double cnst1183 = ((C5182 * C9457) + C12817) * cnst0;
    const double C4369 = cnst1183 + C3272;
    const double C4441 = -(((C4450 * C9455) + (C4369 * p)) * cnst0);
    const double C5048 = -(((C5578 * C9396) * cnst2) + (C12253 * cnst483));
    const double C12814 = C5048 * p;
    const double cnst1193 = ((C4672 * C9457) + C12814) * cnst0;
    const double C1304 = -cnst1193;
    const double cnst1203 =
        ((-(((C9702 * C9403) * cnst2) + (C12264 * cnst134))) * C13116) * cnst88;
    const double C12823 = (-(((C5446 * C9396) * cnst2) + cnst1203)) * p;
    const double C12811 = (-(((C4911 * C9457) + C12823) * cnst0)) * p;
    const double cnst1208 = ((C1304 * C9455) + C12811) * cnst0;
    const double C1294 = -cnst1208;
    const double C3741 = (xAB * C4441) - (C1294 + cnst347);
    gz[59] += C3741 + (zCD * C3726);
    const double C4135 = cnst1193 + C1949;
    const double C3749 = C4135 + (xAB * C4450);
    gz[61] += C3741 + (yCD * C3749);
    const double C8048 = cnst91 + C5665;
    const double C4396 = -(((C8240 * C9454) + (C8048 * p)) * cnst0);
    const double cnst1218 = ((C5182 * C9454) + C12809) * cnst0;
    const double C1497 = -cnst1218;
    const double C3771 = (yAB * C4396) - (C1497 + cnst356);
    const double C4414 = -(((C4450 * C9454) + (C4135 * p)) * cnst0);
    const double C1557 = -cnst1183;
    const double cnst1227 = ((C1557 * C9454) + C12811) * cnst0;
    const double C1517 = -cnst1227;
    const double C3787 = (yAB * C4414) - (C1517 + cnst365);
    gz[65] += C3787 + (zCD * C3771);
    const double C3818 = C4369 + (yAB * C4450);
    gz[69] += C3787 + (xCD * C3818);
    const double C9554 = C8240 * cnst81;
    const double C12363 = C12249 * C13122;
    const double C12362 = C12285 * C10117;
    const double C11964 =
        ((C12362 - ((C11891 * C9411) * cnst2)) - C12363) - (C12266 * C12325);
    const double cnst1252 = (C11964 * C9602) * cnst1;
    const double cnst1258 =
        (((C12285 * C9702) - ((C11480 * C9411) * cnst2)) - (C12249 * cnst134)) -
        (C12266 * cnst1252);
    const double C11553 = cnst1258 + C12401;
    const double C12323 = (C11553 * C9602) * cnst1;
    const double C8970 =
        (((C12339 - ((C8841 * C9411) * cnst2)) - C12340) - (C12266 * C12323)) +
        ((C8240 - cnst1168) * cnst2);
    const double C4595 =
        ((C8240 * cnst0) - (((C5706 * be) + (C8841 * C9457)) * cnst0)) -
        ((C8970 * p) * cnst0);
    const double C4459 =
        ((C9533 - (((C1800 * be) + (C4450 * C9457)) * cnst0)) + C9554) -
        ((C4595 * p) * cnst0);
    const double C12803 = C4672 * cnst81;
    const double C6181 =
        -(((C5706 * C9396) * cnst2) + ((C9778 * C13116) * cnst88));
    const double C12815 =
        ((C12803 - ((C5048 * C9457) * cnst0)) - ((C6181 * p) * cnst0)) * p;
    const double C1314 =
        (C12803 - ((C1304 * C9457) * cnst0)) - (C12815 * cnst0);
    gz[62] += ((C1957 - C1314) + (xAB * C4459)) + (zCD * C3749);
    const double C1390 = cnst1183 + cnst427;
    const double C731 = C1390 + (yAB * C1308);
    const double C12816 = C5182 * cnst81;
    const double C7792 =
        -(((C5706 * C9403) * cnst2) + ((C9778 * C13117) * cnst88));
    const double C12818 =
        ((C12816 - ((C5446 * C9457) * cnst0)) - ((C7792 * p) * cnst0)) * p;
    const double C1567 =
        (C12816 - ((C1557 * C9457) * cnst0)) - (C12818 * cnst0);
    gx[17] += ((cnst446 - C1567) + (yAB * C1318)) + (zCD * C731);
    const double C1114 = 1 * C3373;
    gx[69] += cnst540 + C1114;
    gx[65] += cnst492 + C1114;
    const double C1278 = -(((C4645 * C9455) + (C4766 * p)) * cnst0);
    const double cnst1305 = ((C5578 * C9455) + C12817) * cnst0;
    const double C1770 = -cnst1305;
    const double C777 = (zAB * C1278) - (C1770 + cnst736);
    const double C1298 = -(((C1308 * C9455) + (C1390 * p)) * cnst0);
    const double cnst1314 = ((C1471 * C9455) + (C9480 - C12818)) * cnst0;
    const double C792 = (zAB * C1298) - cnst1314;
    gx[23] += C792 + (zCD * C777);
    gx[25] += C792 + (yCD * C800);
    const double C9577 = C8048 * cnst0;
    const double C9635 =
        C13128 - (((C9600 * C9396) * cnst2) + (C12253 * cnst204));
    const double C12330 = (C9635 * C12251) * cnst107;
    const double C4657 =
        C13127 - (((C4672 * C9396) * cnst2) + (C12253 * cnst98));
    const double C12329 = C12285 * C4657;
    const double C8033 =
        ((C12329 - ((C7827 * C9411) * cnst2)) - C12330) - (C12266 * cnst948);
    const double C4081 = (C9554 - (C9454 * C9577)) - ((C8033 * p) * cnst0);
    const double C4387 =
        (C9554 - ((C4396 * C9454) * cnst0)) - ((C4081 * p) * cnst0);
    const double C12820 =
        (-(((C4657 * C9403) * cnst2) + ((C9635 * C13117) * cnst88))) * p;
    const double cnst1352 =
        (((C12816 - ((C4911 * C9454) * cnst0)) - (C12820 * cnst0)) * p) * cnst0;
    const double C1487 = (C12816 - ((C1497 * C9454) * cnst0)) - cnst1352;
    gz[63] += ((cnst556 - C1487) + (yAB * C4387)) + (xCD * C3771);
    const double C2893 = -(((C6523 * C9457) + (C6869 * p)) * cnst0);
    const double C2731 = cnst1193 + cnst590;
    const double C2219 = C2731 + (xAB * C2893);
    const double cnst1358 = C2893 * cnst0;
    const double C2902 = (C9483 - (C9457 * cnst1358)) - ((C3046 * p) * cnst0);
    gy[35] += ((cnst604 - C1314) + (xAB * C2902)) + (zCD * C2219);
    const double C2418 = 1 * C3534;
    gy[61] += cnst654 + C2418;
    gy[59] += cnst634 + C2418;
    const double C6376 = cnst91 + C5227;
    const double C2839 = -(((C6523 * C9454) + (C6376 * p)) * cnst0);
    const double cnst1369 = ((C5578 * C9454) + C12814) * cnst0;
    const double C1740 = -cnst1369;
    const double C2310 = (zAB * C2839) - (C1740 + cnst831);
    const double C2857 = -(((C2893 * C9454) + (C2731 * p)) * cnst0);
    const double cnst1378 = ((C3046 * C9454) + (C9437 - C12815)) * cnst0;
    const double C2326 = (zAB * C2857) - cnst1378;
    gy[47] += C2326 + (zCD * C2310);
    const double C2357 = C3046 + (zAB * C2893);
    gy[51] += C2326 + (xCD * C2357);
    const double C9580 = C8453 * cnst0;
    const double C8584 =
        ((C12337 - ((C8412 * C9411) * cnst2)) - C12338) - (C12266 * C12322);
    const double C4342 = (C9554 - (C9455 * C9580)) - ((C8584 * p) * cnst0);
    const double C4432 =
        (C9554 - ((C4423 * C9455) * cnst0)) - ((C4342 * p) * cnst0);
    const double C1274 = -cnst1154;
    const double C6077 =
        -(((C5310 * C9396) * cnst2) + ((C9732 * C13116) * cnst88));
    const double C12810 =
        ((C12803 - ((C4911 * C9455) * cnst0)) - ((C6077 * p) * cnst0)) * p;
    const double C1284 =
        (C12803 - ((C1274 * C9455) * cnst0)) - (C12810 * cnst0);
    gz[58] += ((cnst669 - C1284) + (xAB * C4432)) + (yCD * C3726);
    const double C9484 = C2893 * cnst81;
    const double C7753 = ((C12349 - ((C7386 * C9403) * cnst2)) - C12350) -
                         ((C10920 * C12295) * cnst1);
    const double C9505 =
        ((C9518 - ((C7130 * C9457) * cnst0)) - ((C7753 * p) * cnst0)) * p;
    const double C3055 =
        ((C9484 - ((C3046 * C9457) * cnst0)) + (C6869 * cnst81)) -
        (C9505 * cnst0);
    gy[53] += (C3055 + (zAB * C2902)) + (zCD * C2357);
    gz[71] += ((C3280 - C1567) + (yAB * C4459)) + (zCD * C3818);
    const double cnst1430 = C1278 * cnst0;
    const double C1288 = (C9399 - (C9455 * cnst1430)) - ((C1363 * p) * cnst0);
    const double C12819 = C5578 * cnst81;
    const double C12825 =
        (-(((C5310 * C9411) * cnst2) + ((C9732 * C13118) * cnst88))) * p;
    const double cnst1448 =
        (((C12819 - ((C5446 * C9455) * cnst0)) - (C12825 * cnst0)) * p) * cnst0;
    const double C1780 = (C12819 - ((C1770 * C9455) * cnst0)) - cnst1448;
    gx[22] += ((cnst777 - C1780) + (zAB * C1288)) + (yCD * C777);
    const double C968 = 1 * C2111;
    gx[48] += cnst827 + C968;
    gx[46] += cnst798 + C968;
    const double C9512 = C6376 * cnst0;
    const double C6361 =
        ((C12329 - ((C6243 * C9403) * cnst2)) - C12330) - (C12264 * cnst422);
    const double C2677 = (C9483 - (C9454 * C9512)) - ((C6361 * p) * cnst0);
    const double C2830 =
        (C9483 - ((C2839 * C9454) * cnst0)) - ((C2677 * p) * cnst0);
    const double C12821 =
        (-(((C4657 * C9411) * cnst2) + ((C9635 * C13118) * cnst88))) * p;
    const double cnst1477 =
        (((C12819 - ((C5048 * C9454) * cnst0)) - (C12821 * cnst0)) * p) * cnst0;
    const double C1730 = (C12819 - ((C1740 * C9454) * cnst0)) - cnst1477;
    gy[45] += ((cnst843 - C1730) + (zAB * C2830)) + (xCD * C2310);
    const double C708 = C1363 + (yAB * C1278);
    const double C12304 =
        (cnst410 - (((C9732 * C9403) * cnst2) + ((C10244 * C13117) * cnst88))) *
        C12251;
    const double C12346 = C12304 * cnst107;
    const double C7674 =
        cnst283 - (((C5310 * C9403) * cnst2) + ((C9732 * C13117) * cnst88));
    const double C12345 = C12285 * C7674;
    const double C5977 = ((C12345 - ((C5358 * C9396) * cnst2)) - C12346) -
                         ((C9987 * C12287) * cnst1);
    const double C9421 =
        ((C9447 - ((C4960 * C9455) * cnst0)) - ((C5977 * p) * cnst0)) * p;
    const double C1372 =
        (((C1278 * cnst81) - ((C1363 * C9455) * cnst0)) + (C4766 * cnst81)) -
        (C9421 * cnst0);
    gx[13] += (C1372 + (yAB * C1288)) + (yCD * C708);
    const double cnst1508 = zCD * C915;
    const double C1626 =
        (cnst146 - ((cnst590 * C9455) * cnst0)) -
        (((-(((C5358 * C9457) + cnst886) * cnst0)) * p) * cnst0);
    const double C930 = C1626 + (yAB * C1550);
    gx[41] += C930 + cnst1508;
    const double cnst1518 = yCD * C2081;
    gx[43] += C930 + cnst1518;
    gy[14] += cnst1508 + C930;
    gy[16] += cnst1518 + C930;
    const double C10571 = ((C12351 - ((C10505 * C9403) * cnst2)) - C12352) -
                          ((C11012 * C12295) * cnst1);
    const double cnst1532 = (C10571 * C9602) * cnst1;
    const double cnst1538 =
        (((C12285 * C5182) - ((C6523 * C9403) * cnst2)) - (C12249 * cnst281)) -
        (C12264 * cnst1532);
    const double C6828 = cnst1538 + C12395;
    const double C9500 = C6828 * cnst81;
    const double C2866 =
        (C9469 - (((C5182 * be) + (C6523 * C9455)) * cnst0)) - (C12255 * C9500);
    const double C2704 = cnst1154 + C1610;
    const double C2848 = -(((C2866 * C9454) + (C2704 * p)) * cnst0);
    const double cnst1550 =
        ((C1770 * C9454) + ((-(((C5048 * C9455) + C12823) * cnst0)) * p)) *
        cnst0;
    const double C1750 = -cnst1550;
    const double C2318 = (zAB * C2848) - (C1750 + cnst912);
    gy[46] += C2318 + (yCD * C2310);
    const double C2334 = (cnst1305 + C4265) + (zAB * C2866);
    gy[48] += C2318 + (xCD * C2334);
    const double C2196 = C2704 + (xAB * C2866);
    const double C11071 =
        ((C12362 - ((C11012 * C9403) * cnst2)) - C12363) - (C12264 * C12320);
    const double cnst1576 = (C11071 * C9602) * cnst1;
    const double cnst1584 =
        (((C12285 * C9672) - ((C10571 * C9403) * cnst2)) - (C12249 * cnst408)) -
        (C12264 * cnst1576);
    const double C10629 = cnst1584 + C12397;
    const double C12316 = (C10629 * C9602) * cnst1;
    const double C6955 =
        (((C12337 - ((C6828 * C9403) * cnst2)) - C12338) - (C12264 * C12316)) +
        ((C6523 - cnst1532) * cnst2);
    const double C2942 =
        ((C6523 * cnst0) - (((C5310 * be) + (C6828 * C9455)) * cnst0)) -
        ((C6955 * p) * cnst0);
    const double C2875 =
        ((C9470 - (((C1527 * be) + (C2866 * C9455)) * cnst0)) + C9483) -
        ((C2942 * p) * cnst0);
    gy[31] += ((C1618 - C1284) + (xAB * C2875)) + (yCD * C2196);
    const double C9607 = ((C12351 - ((C9608 * C9396) * cnst2)) - C12352) -
                         ((C10121 * C12287) * cnst1);
    const double cnst1608 = (C9607 * C9602) * cnst1;
    const double cnst1616 =
        (((C12285 * C4672) - ((C4645 * C9396) * cnst2)) - (C12249 * cnst98)) -
        (C12253 * cnst1608);
    const double C4628 = cnst1616 + C12381;
    const double C9398 = C4628 * cnst81;
    const double C1248 =
        (C9400 - (((C4672 * be) + (C4645 * C9454)) * cnst0)) - (C12255 * C9398);
    const double C753 = (cnst1369 + C3918) + (zAB * C1248);
    const double cnst1626 = C4672 * cnst0;
    const double C1244 = (C12804 - (C9454 * cnst1626)) - ((C4657 * p) * cnst0);
    const double cnst1635 =
        ((-(((cnst493 + (C4676 * C9454)) + (C4645 * p)) * cnst0)) * cnst81) -
        (((C1244 * be) + (C1248 * C9454)) * cnst0);
    const double C10144 =
        ((C12362 - ((C10121 * C9396) * cnst2)) - C12363) - (C12253 * C12313);
    const double cnst1651 = (C10144 * C9602) * cnst1;
    const double cnst1659 =
        (((C12285 * C9600) - ((C9607 * C9396) * cnst2)) - (C12249 * cnst204)) -
        (C12253 * cnst1651);
    const double C9639 = cnst1659 + C12387;
    const double cnst1661 = (C9639 * C9602) * cnst1;
    const double C4661 = (((C12329 - ((C4628 * C9396) * cnst2)) - C12330) -
                          (C12253 * cnst1661)) +
                         ((C4645 - cnst1608) * cnst2);
    const double C1247 =
        ((C4645 * cnst0) - (((C4657 * be) + (C4628 * C9454)) * cnst0)) -
        ((C4661 * p) * cnst0);
    const double C1238 = (cnst1635 + C9399) - ((C1247 * p) * cnst0);
    gx[18] += ((C3909 - C1730) + (zAB * C1238)) + (xCD * C753);
    const double C3702 = C4081 + (xAB * C4396);
    const double C10228 =
        C13129 - (((C10140 * C9396) * cnst2) + ((C10397 * C13116) * cnst88));
    const double C12301 =
        (cnst206 - (((C9635 * C9396) * cnst2) + ((C10228 * C13116) * cnst88))) *
        C12251;
    const double C12342 = C12301 * cnst107;
    const double C5825 =
        cnst100 - (((C4657 * C9396) * cnst2) + ((C9635 * C13116) * cnst88));
    const double C12341 = C12285 * C5825;
    const double C9058 = ((C12341 - ((C7858 * C9411) * cnst2)) - C12342) -
                         ((C11666 * C12297) * cnst1);
    const double C9570 = C9058 * p;
    const double C4072 =
        (((C4396 * cnst81) - ((C4081 * C9454) * cnst0)) + (C8048 * cnst81)) -
        ((((C9577 - ((C8033 * C9454) * cnst0)) - (C9570 * cnst0)) * p) * cnst0);
    gz[54] += (C4072 + (xAB * C4387)) + (xCD * C3702);
    const double C684 = (cnst1218 + C2595) + (yAB * C1248);
    gx[9] += ((C2586 - C1487) + (yAB * C1238)) + (xCD * C684);
    const double C2172 = C2677 + (xAB * C2839);
    const double C7445 = ((C12341 - ((C6274 * C9403) * cnst2)) - C12342) -
                         ((C10786 * C12295) * cnst1);
    const double C9507 = C7445 * p;
    const double C2668 =
        (((C2839 * cnst81) - ((C2677 * C9454) * cnst0)) + (C6376 * cnst81)) -
        ((((C9512 - ((C6361 * C9454) * cnst0)) - (C9507 * cnst0)) * p) * cnst0);
    gy[27] += (C2668 + (xAB * C2830)) + (xCD * C2172);
    const double cnst1731 = zCD * C1965;
    const double C2613 = (cnst146 - ((cnst427 * C9454) * cnst0)) -
                         (((-(((C6274 * C9457) + C9569) * cnst0)) * p) * cnst0);
    const double C1981 = C2613 + (xAB * C2614);
    gy[2] += C1981 + cnst1731;
    const double cnst1741 = xCD * C869;
    gy[6] += C1981 + cnst1741;
    gx[29] += cnst1731 + C1981;
    gx[33] += cnst1741 + C1981;
    const double cnst1742 = yCD * C3288;
    const double C3927 = (cnst656 - ((cnst737 * C9454) * cnst0)) -
                         (((-(((C7858 * C9455) + C9569) * cnst0)) * p) * cnst0);
    const double C3296 = C3927 + (xAB * C3928);
    gz[1] += C3296 + cnst1742;
    const double cnst1752 = xCD * C1053;
    gz[3] += C3296 + cnst1752;
    gx[55] += cnst1742 + C3296;
    gx[57] += cnst1752 + C3296;
    const double C3795 = C4342 + (yAB * C4423);
    const double C9555 = C4423 * cnst81;
    const double C9277 = ((C12345 - ((C8539 * C9411) * cnst2)) - C12346) -
                         ((C11754 * C12297) * cnst1);
    const double C9578 = C9277 * p;
    const double C4351 =
        ((C9555 - ((C4342 * C9455) * cnst0)) + (C8453 * cnst81)) -
        ((((C9580 - ((C8584 * C9455) * cnst0)) - (C9578 * cnst0)) * p) * cnst0);
    gz[67] += (C4351 + (yAB * C4432)) + (yCD * C3795);
    gy[49] += ((C4273 - C1780) + (zAB * C2875)) + (yCD * C2334);
    const double C3335 = C3972 + (xAB * C1803);
    const double cnst1775 = zCD * C3335;
    const double C12806 = (-(((C5841 * C9457) + (C5578 * p)) * cnst0)) * cnst81;
    const double C5737 =
        (cnst514 - ((C5706 * C9457) * cnst0)) - ((C9387 * p) * cnst0);
    const double C1810 =
        ((C12806 - ((C1800 * C9457) * cnst0)) + C12819) - ((C5737 * p) * cnst0);
    const double C1090 = (C1480 + C1810) + (xAB * C1813);
    gx[62] += C1090 + cnst1775;
    gz[8] += cnst1775 + C1090;
    const double C3426 = (C4081 + C1244) + (zAB * C3919);
    const double cnst1795 = zCD * C3426;
    const double cnst1797 = C5737 * be;
    const double C1917 = -(((cnst1797 + (C1949 * C9454)) + C9432) * cnst0);
    const double C1183 = C1917 + (zAB * C3937);
    gx[74] += C1183 + cnst1795;
    const double cnst1802 = xCD * C1214;
    gx[78] += C1183 + cnst1802;
    gz[24] += cnst1802 + C1183;
    gz[20] += cnst1795 + C1183;
    const double cnst1803 = zCD * C1053;
    const double cnst1807 = ((C1800 * C9455) + C12818) * cnst0;
    const double C3327 = (xAB * C1793) - (cnst1807 + cnst1314);
    gz[5] += C3327 + cnst1803;
    const double cnst1809 = yCD * C3335;
    gz[7] += C3327 + cnst1809;
    const double C4405 = -(((C4423 * C9454) + (C4108 * p)) * cnst0);
    const double C4090 =
        (C9555 - ((C4108 * C9454) * cnst0)) -
        (((-(((C8033 * C9455) + (C9511 - C12820)) * cnst0)) * p) * cnst0);
    const double C3710 = C4090 + (xAB * C4405);
    gz[55] += C3710 + (yCD * C3702);
    gz[57] += C3710 + (xCD * C3726);
    const double cnst1825 = zCD * C2448;
    const double cnst1829 = ((C1800 * C9454) + C12815) * cnst0;
    const double C3580 = (yAB * C3091) - (cnst1829 + cnst1378);
    gz[38] += C3580 + cnst1825;
    const double C3611 = C4289 + (yAB * C3127);
    const double cnst1832 = xCD * C3611;
    gz[42] += C3580 + cnst1832;
    const double C4324 = -(((C4342 * C9454) + (cnst667 - C12810)) * cnst0);
    const double C3779 = C4324 + (yAB * C4405);
    gz[64] += C3779 + (yCD * C3771);
    gz[66] += C3779 + (xCD * C3795);
    const double cnst1839 = zCD * C3611;
    const double C2509 = (C3055 + C1810) + (yAB * C3136);
    gy[71] += C2509 + cnst1839;
    gz[44] += cnst1839 + C2509;
    const double C3657 = (C4342 + C1527) + (zAB * C4189);
    const double cnst1844 = zCD * C3657;
    const double C3264 = -(((cnst1797 + (C3272 * C9455)) + C9505) * cnst0);
    const double C2556 = C3264 + (zAB * C4207);
    gy[77] += C2556 + cnst1844;
    const double cnst1850 = yCD * C2564;
    gy[79] += C2556 + cnst1850;
    gz[52] += cnst1850 + C2556;
    gz[50] += cnst1844 + C2556;
    const double C1381 =
        (C9422 - ((C1390 * C9455) * cnst0)) -
        (((-(((C4960 * C9457) + (C9571 - C12825)) * cnst0)) * p) * cnst0);
    const double C723 = C1381 + (yAB * C1298);
    gx[14] += C723 + (zCD * C708);
    gx[16] += C723 + (yCD * C731);
    const double C1989 = C2622 + (xAB * C1530);
    const double cnst1862 = zCD * C1989;
    const double C4718 = -(((C4657 * C9457) + C12821) * cnst0);
    const double cnst1867 = C4718 * be;
    const double C9476 = (-(((C6361 * C9457) + (C9571 - C12821)) * cnst0)) * p;
    const double C2004 =
        (xAB * C1550) - (((cnst1867 + (cnst427 * C9455)) + C9476) * cnst0);
    gy[5] += C2004 + cnst1862;
    const double cnst1875 = yCD * C869;
    gy[7] += C2004 + cnst1875;
    const double C2695 = (C9484 - ((C2731 * C9454) * cnst0)) - (C9476 * cnst0);
    const double C2188 = C2695 + (xAB * C2857);
    gy[29] += C2188 + (zCD * C2172);
    gy[33] += C2188 + (xCD * C2219);
    const double cnst1883 = yCD * C1989;
    const double C12805 = (-(((C5841 * C9455) + (C5182 * p)) * cnst0)) * cnst81;
    const double C5325 =
        (cnst807 - ((C5310 * C9455) * cnst0)) - ((C7674 * p) * cnst0);
    const double C1537 =
        ((C12805 - ((C1527 * C9455) * cnst0)) + C12816) - ((C5325 * p) * cnst0);
    const double C853 = (C1372 + C1537) + (xAB * C1540);
    gx[31] += C853 + cnst1883;
    gy[4] += cnst1883 + C853;
    const double C2034 = (C2677 + C1244) + (yAB * C2596);
    const double cnst1903 = yCD * C2034;
    const double cnst1905 = C5325 * be;
    const double C1594 = -(((cnst1905 + (C1610 * C9454)) + C9421) * cnst0);
    const double C899 = C1594 + (yAB * C2605);
    gx[37] += C899 + cnst1903;
    const double cnst1910 = xCD * C915;
    gx[39] += C899 + cnst1910;
    gy[12] += cnst1910 + C899;
    gy[10] += cnst1903 + C899;
    const double C7000 = -(((C6828 * C9411) * cnst2) + (C12266 * C12316));
    const double C2966 = -(((C6828 * C9457) + (C7000 * p)) * cnst0);
    const double C2884 = (C9471 - (((C1557 * be) + (C2893 * C9455)) * cnst0)) -
                         ((C2966 * p) * cnst0);
    const double C2211 = (cnst1208 + C1626) + (xAB * C2884);
    gy[32] += C2211 + (zCD * C2196);
    gy[34] += C2211 + (yCD * C2219);
    const double cnst1928 = zCD * C3288;
    const double cnst1933 = C5825 * be;
    const double C3936 =
        (cnst238 - ((C3972 * C9454) * cnst0)) -
        (((-(((cnst1933 + (C7858 * C9457)) + C9570) * cnst0)) * p) * cnst0);
    const double C3304 = C3936 + (xAB * C3937);
    gz[2] += C3304 + cnst1928;
    const double cnst1940 = xCD * C3335;
    gz[6] += C3304 + cnst1940;
    gx[60] += cnst1940 + C3304;
    gx[56] += cnst1928 + C3304;
    const double cnst1941 = xCD * C3426;
    const double cnst1950 =
        ((-(((C5841 * C9454) + (C4672 * p)) * cnst0)) * cnst81) -
        ((C1244 * C9454) * cnst0);
    const double C4624 =
        (cnst1626 - ((C4657 * C9454) * cnst0)) - ((C5825 * p) * cnst0);
    const double C1234 = (cnst1950 + C12803) - ((C4624 * p) * cnst0);
    const double C3425 = (C4072 + C1234) + (zAB * C3910);
    gz[18] += C3425 + cnst1941;
    gx[72] += cnst1941 + C3425;
    const double cnst1960 = yCD * C1965;
    const double C2604 =
        (cnst804 - ((C2622 * C9454) * cnst0)) -
        (((-(((cnst1933 + (C6274 * C9455)) + C9507) * cnst0)) * p) * cnst0);
    const double C1973 = C2604 + (xAB * C2605);
    gy[1] += C1973 + cnst1960;
    const double cnst1971 = xCD * C1989;
    gy[3] += C1973 + cnst1971;
    gx[30] += cnst1971 + C1973;
    gx[28] += cnst1960 + C1973;
    const double cnst1972 = xCD * C2034;
    const double C2033 = (C2668 + C1234) + (yAB * C2587);
    gy[9] += C2033 + cnst1972;
    gx[36] += cnst1972 + C2033;
    const double C4839 = -(((C4628 * C9411) * cnst2) + (C12266 * cnst1661));
    const double C1307 = -(((C4628 * C9457) + (C4839 * p)) * cnst0);
    const double C1268 = (C9402 - (((C1304 * be) + (C1308 * C9454)) * cnst0)) -
                         ((C1307 * p) * cnst0);
    const double C700 = (cnst1227 + C2613) + (yAB * C1268);
    gx[11] += C700 + (zCD * C684);
    gx[15] += C700 + (xCD * C731);
    const double C4751 = -(((C4628 * C9403) * cnst2) + (C12264 * cnst1661));
    const double C1277 = -(((C4628 * C9455) + (C4751 * p)) * cnst0);
    const double C1258 = (C9401 - (((C1274 * be) + (C1278 * C9454)) * cnst0)) -
                         ((C1277 * p) * cnst0);
    const double C761 = (cnst1550 + C3927) + (zAB * C1258);
    gx[19] += C761 + (yCD * C753);
    gx[21] += C761 + (xCD * C777);
    const double cnst2009 = zCD * C3588;
    const double cnst2014 = C7674 * be;
    const double C4281 =
        (cnst309 - ((C4289 * C9455) * cnst0)) -
        (((-(((cnst2014 + (C8539 * C9457)) + C9578) * cnst0)) * p) * cnst0);
    const double C3603 = C4281 + (yAB * C4207);
    gz[41] += C3603 + cnst2009;
    const double cnst2021 = yCD * C3611;
    gz[43] += C3603 + cnst2021;
    gy[70] += cnst2021 + C3603;
    gy[68] += cnst2009 + C3603;
    const double cnst2022 = yCD * C3657;
    const double C3664 = (C4351 + C1537) + (zAB * C4198);
    gz[49] += C3664 + cnst2022;
    gy[76] += cnst2022 + C3664;
    const double C639 = (C1277 + C1274) + (xAB * C1278);
    const double C12358 = (C10244 * C12251) * cnst107;
    const double C12357 = C12285 * C9732;
    const double C9940 = ((C12357 - ((C9736 * C9396) * cnst2)) - C12358) -
                         ((C10248 * C12287) * cnst1);
    const double cnst2048 =
        (((C12285 * C6077) - ((C4960 * C9396) * cnst2)) - cnst585) -
        ((C9940 * C12287) * cnst1);
    const double C4781 = (C9398 - ((C4751 * C9455) * cnst0)) -
                         (((cnst2048 + cnst926) * p) * cnst0);
    const double C646 =
        (((C9398 - ((C1277 * C9455) * cnst0)) - ((C4781 * p) * cnst0)) +
         C1284) +
        (xAB * C1288);
    gx[4] += C646 + (yCD * C639);
    const double C662 = (C1307 + C1304) + (xAB * C1308);
    const double C12360 = (C10274 * C12251) * cnst107;
    const double C12359 = C12285 * C9778;
    const double C9971 = ((C12359 - ((C9782 * C9396) * cnst2)) - C12360) -
                         ((C10278 * C12287) * cnst1);
    const double cnst2073 =
        (((C12285 * C6181) - ((C5141 * C9396) * cnst2)) - cnst141) -
        ((C9971 * C12287) * cnst1);
    const double C4869 = (C9398 - ((C4839 * C9457) * cnst0)) -
                         (((cnst2073 + C12384) * p) * cnst0);
    const double C676 =
        (((C9398 - ((C1307 * C9457) * cnst0)) - ((C4869 * p) * cnst0)) +
         C1314) +
        (xAB * C1318);
    gx[8] += C676 + (zCD * C662);
    const double C6566 = -(((C6828 * C9396) * cnst2) + (C12253 * C12316));
    const double C2918 = -(((C6828 * C9454) + (C6566 * p)) * cnst0);
    const double C2241 = (C2918 + C1497) + (yAB * C2839);
    const double cnst2092 = (C6828 - C12316) * cnst108;
    const double C12367 = (C10450 * C12251) * cnst107;
    const double C12366 = C12285 * C10353;
    const double C11297 = ((C12366 - ((C11238 * C9403) * cnst2)) - C12367) -
                          ((C11334 * C12295) * cnst1);
    const double cnst2106 =
        (((C12285 * C11066) - ((C11071 * C9403) * cnst2)) - cnst684) -
        ((C11297 * C12295) * cnst1);
    const double C11131 = cnst2106 + C12398;
    const double cnst2112 =
        (-(((C10629 * C9396) * cnst2) + ((C11131 * C12287) * cnst1))) * C12287;
    const double C9522 =
        ((cnst2092 - (((C6566 * C9396) * cnst2) + (cnst2112 * cnst1))) * p) *
        cnst0;
    const double C2910 =
        (C9500 - ((C2918 * C9454) * cnst0)) -
        ((((C9500 - ((C6566 * C9454) * cnst0)) - C9522) * p) * cnst0);
    gy[36] += ((C2910 + C1487) + (yAB * C2830)) + (xCD * C2241);
    const double C2288 = (C2966 + C1557) + (yAB * C2893);
    const double C10905 = ((C12359 - ((C10673 * C9403) * cnst2)) - C12360) -
                          ((C11160 * C12295) * cnst1);
    const double cnst2142 =
        (((C12285 * C7792) - ((C7130 * C9403) * cnst2)) - C12348) -
        ((C10905 * C12295) * cnst1);
    const double C7015 = (C9500 - ((C7000 * C9457) * cnst0)) -
                         (((cnst2142 + C12396) * p) * cnst0);
    const double C2302 =
        (((C9500 - ((C2966 * C9457) * cnst0)) - ((C7015 * p) * cnst0)) +
         C1567) +
        (yAB * C2902);
    gy[44] += C2302 + (zCD * C2288);
    const double C8714 = -(((C8841 * C9403) * cnst2) + (C12264 * C12323));
    const double C4571 = -(((C8841 * C9455) + (C8714 * p)) * cnst0);
    const double C3864 = (C4571 + C1770) + (zAB * C4423);
    const double C12400 = (C8841 - C12323) * cnst108;
    const double cnst2167 =
        ((((zAB * C12393) * cnst2) + ((C12266 * C12394) * cnst1)) * C12293) *
        cnst9;
    const double cnst2176 =
        ((((zAB * C12391) * cnst2) + ((C12266 * C12392) * cnst1)) * C12293) *
        cnst9;
    const double C12189 =
        ((C12366 - (((-cnst2176) * C9411) * cnst2)) - C12367) -
        (((-cnst2167) * C12297) * cnst1);
    const double cnst2188 =
        (((C12285 * C11082) - ((C11964 * C9411) * cnst2)) - cnst984) -
        ((C12189 * C12297) * cnst1);
    const double C12037 = cnst2188 + C12402;
    const double C11784 =
        -(((C11553 * C9403) * cnst2) + ((C12037 * C12295) * cnst1));
    const double C9579 =
        (C12400 - (((C8714 * C9403) * cnst2) + ((C11784 * C12295) * cnst1))) *
        p;
    const double C4579 =
        (C9568 - ((C4571 * C9455) * cnst0)) -
        ((((C9568 - ((C8714 * C9455) * cnst0)) - (C9579 * cnst0)) * p) * cnst0);
    gz[76] += ((C4579 + C1780) + (zAB * C4432)) + (yCD * C3864);
    const double C8327 = -(((C8841 * C9396) * cnst2) + (C12253 * C12323));
    const double C4547 = -(((C8841 * C9454) + (C8327 * p)) * cnst0);
    const double C3840 = (C4547 + C1740) + (zAB * C4396);
    const double cnst2224 =
        (-(((C11553 * C9396) * cnst2) + ((C12037 * C12287) * cnst1))) * C12287;
    const double C9585 =
        ((C12400 - (((C8327 * C9396) * cnst2) + (cnst2224 * cnst1))) * p) *
        cnst0;
    const double C4539 =
        (C9568 - ((C4547 * C9454) * cnst0)) -
        ((((C9568 - ((C8327 * C9454) * cnst0)) - C9585) * p) * cnst0);
    gz[72] += ((C4539 + C1730) + (zAB * C4387)) + (xCD * C3840);
    const double C1264 =
        (C12806 - ((C1304 * C9454) * cnst0)) - ((C4718 * p) * cnst0);
    const double C3718 = (C1917 - C1264) + (xAB * C4414);
    gz[56] += C3718 + (zCD * C3702);
    gz[60] += C3718 + (xCD * C3749);
    const double C1068 = 1 * C3327;
    gx[59] += C1068 + cnst1803;
    gx[61] += cnst1809 + C1068;
    const double cnst2240 = yCD * C3426;
    const double C4688 = -(((C4657 * C9455) + C12820) * cnst0);
    const double C1254 =
        (C12805 - ((C1274 * C9454) * cnst0)) - ((C4688 * p) * cnst0);
    const double C3434 = (C4090 + C1254) + (zAB * C3928);
    gz[19] += C3434 + cnst2240;
    const double cnst2251 = xCD * C3450;
    gz[21] += C3434 + cnst2251;
    const double C2464 = 1 * C3580;
    gy[65] += C2464 + cnst1825;
    gy[69] += cnst1832 + C2464;
    const double cnst2252 = yCD * C3633;
    const double cnst2256 = ((C1527 * C9454) + C12810) * cnst0;
    const double C1507 = -cnst2256;
    const double C3641 = (C4324 + C1507) + (zAB * C4171);
    gz[46] += C3641 + cnst2252;
    const double cnst2258 = xCD * C3657;
    gz[48] += C3641 + cnst2258;
    const double C5340 = -(((C5310 * C9457) + C12825) * cnst0);
    const double C1547 =
        (C12806 - ((C1557 * C9455) * cnst0)) - ((C5340 * p) * cnst0);
    const double C3810 = (C3264 - C1547) + (yAB * C4441);
    gz[68] += C3810 + (zCD * C3795);
    gz[70] += C3810 + (yCD * C3818);
    const double C861 = 1 * C2004;
    gx[34] += C861 + cnst1875;
    gx[32] += cnst1862 + C861;
    const double cnst2270 = zCD * C2034;
    const double C2050 = (C2695 + C1264) + (yAB * C2614);
    gy[11] += C2050 + cnst2270;
    const double cnst2273 = xCD * C2081;
    gy[15] += C2050 + cnst2273;
    const double C2180 = (C1594 - C1254) + (xAB * C2848);
    gy[28] += C2180 + (yCD * C2172);
    gy[30] += C2180 + (xCD * C2196);
    const double C769 = (cnst1829 + C3936) + (zAB * C1268);
    gx[20] += C769 + (zCD * C753);
    gx[24] += C769 + (xCD * C800);
    const double C692 = (cnst2256 + C2604) + (yAB * C1258);
    gx[10] += C692 + (yCD * C684);
    gx[12] += C692 + (xCD * C708);
    const double C2349 = (cnst1807 + C4281) + (zAB * C2884);
    gy[50] += C2349 + (zCD * C2334);
    gy[52] += C2349 + (yCD * C2357);
    const double C10401 = ((C12366 - ((C10357 * C9396) * cnst2)) - C12367) -
                          ((C10454 * C12287) * cnst1);
    const double cnst2303 =
        (((C12285 * C10140) - ((C10144 * C9396) * cnst2)) - cnst166) -
        ((C10401 * C12287) * cnst1);
    const double C10232 = cnst2303 + C12390;
    const double cnst2309 =
        (-(((C9639 * C9411) * cnst2) + ((C10232 * C12297) * cnst1))) * C12295;
    const double cnst2314 =
        (C4751 * C9457) +
        ((-(((C4839 * C9403) * cnst2) + (cnst2309 * cnst1))) * p);
    const double C654 =
        (C1294 - (((C1307 * C9455) + ((-(cnst2314 * cnst0)) * p)) * cnst0)) +
        (xAB * C1298);
    gx[5] += C654 + (zCD * C639);
    gx[7] += C654 + (yCD * C662);
    const double cnst2329 =
        (-(((C10629 * C9411) * cnst2) + ((C11131 * C12297) * cnst1))) * C12287;
    const double cnst2334 =
        (C6566 * C9457) +
        ((-(((C7000 * C9396) * cnst2) + (cnst2329 * cnst1))) * p);
    const double C2257 =
        (C1517 - (((C2966 * C9454) + ((-(cnst2334 * cnst0)) * p)) * cnst0)) +
        (yAB * C2857);
    gy[38] += C2257 + (zCD * C2241);
    gy[42] += C2257 + (xCD * C2288);
    const double cnst2349 =
        (C8327 * C9455) +
        ((-(((C8714 * C9396) * cnst2) + ((C11784 * C12287) * cnst1))) * p);
    const double C3848 =
        (C1750 - (((C4571 * C9454) + ((-(cnst2349 * cnst0)) * p)) * cnst0)) +
        (zAB * C4405);
    gz[73] += C3848 + (yCD * C3840);
    gz[75] += C3848 + (xCD * C3864);
    const double cnst2372 = ((C12357 - ((C10629 * C9403) * cnst2)) - C12358) -
                            ((C11131 * C12295) * cnst1);
    const double C10875 = cnst2372 + ((C10571 - cnst1576) * cnst2);
    const double cnst2379 =
        ((-(((C6955 * C9396) * cnst2) + ((C10875 * C12287) * cnst1))) * p) *
        cnst0;
    const double cnst2380 =
        (C2942 * C9454) +
        (((C9512 - (((C6077 * be) + (C6566 * C9455)) * cnst0)) - cnst2379) * p);
    const double C2249 = (C1507 - (cnst2380 * cnst0)) + (yAB * C2848);
    gy[37] += C2249 + (yCD * C2241);
    const double C2265 = (C2942 + C1527) + (yAB * C2866);
    gy[39] += C2249 + (xCD * C2265);
    const double cnst2402 = ((C12359 - ((C11553 * C9411) * cnst2)) - C12360) -
                            ((C12037 * C12297) * cnst1);
    const double C11799 = cnst2402 + ((C11480 - cnst1252) * cnst2);
    const double cnst2409 =
        ((-(((C8970 * C9396) * cnst2) + ((C11799 * C12287) * cnst1))) * p) *
        cnst0;
    const double cnst2410 =
        (C4595 * C9454) +
        (((C9577 - (((C6181 * be) + (C8327 * C9457)) * cnst0)) - cnst2409) * p);
    const double C3856 = ((-cnst1829) - (cnst2410 * cnst0)) + (zAB * C4414);
    gz[74] += C3856 + (zCD * C3840);
    const double C3887 = (C4595 + C1800) + (zAB * C4450);
    gz[78] += C3856 + (xCD * C3887);
    const double cnst2430 =
        ((-(((C8970 * C9403) * cnst2) + ((C11799 * C12295) * cnst1))) * p) *
        cnst0;
    const double cnst2431 =
        (C4595 * C9455) +
        (((C9580 - (((C7792 * be) + (C8714 * C9457)) * cnst0)) - cnst2430) * p);
    const double C3879 = ((-cnst1807) - (cnst2431 * cnst0)) + (zAB * C4441);
    gz[77] += C3879 + (zCD * C3864);
    gz[79] += C3879 + (yCD * C3887);
    const double C1175 = 1 * C3434;
    gx[75] += C1175 + cnst2251;
    gx[73] += cnst2240 + C1175;
    const double C2525 = 1 * C3641;
    gy[73] += C2525 + cnst2252;
    gy[75] += cnst2258 + C2525;
    const double C907 = 1 * C2050;
    gx[42] += C907 + cnst2273;
    gx[38] += cnst2270 + C907;
    const double C615 = (C1247 + C1244) + (xAB * C1248);
    const double cnst2452 = ((C12285 * C9635) - ((C9639 * C9396) * cnst2)) -
                            ((C10228 * C12251) * cnst107);
    const double C9896 =
        (cnst2452 - ((C10232 * C12287) * cnst1)) + ((C9607 - cnst1651) * cnst2);
    const double cnst2459 =
        (C4661 * C9455) +
        ((-(((C4661 * C9403) * cnst2) + ((C9896 * C12295) * cnst1))) * p);
    const double C1257 =
        (cnst1430 - (((C4688 * be) + (C1277 * C9454)) * cnst0)) -
        (((-(cnst2459 * cnst0)) * p) * cnst0);
    const double C623 = (C1257 + C1254) + (xAB * C1258);
    gx[1] += C623 + (yCD * C615);
    gx[3] += C623 + (xCD * C639);
    const double cnst2477 =
        (C4661 * C9457) +
        ((-(((C4661 * C9411) * cnst2) + ((C9896 * C12297) * cnst1))) * p);
    const double C1267 = (cnst1113 - ((cnst1867 + (C1307 * C9454)) * cnst0)) -
                         (((-(cnst2477 * cnst0)) * p) * cnst0);
    const double C631 = (C1267 + C1264) + (xAB * C1268);
    gx[2] += C631 + (zCD * C615);
    gx[6] += C631 + (xCD * C662);
    const double cnst2496 =
        (C6955 * C9457) +
        ((-(((C6955 * C9411) * cnst2) + ((C10875 * C12297) * cnst1))) * p);
    const double C2958 =
        (cnst1358 - (((C5340 * be) + (C2966 * C9455)) * cnst0)) -
        (((-(cnst2496 * cnst0)) * p) * cnst0);
    const double C2280 = (C2958 + C1547) + (yAB * C2884);
    gy[41] += C2280 + (zCD * C2265);
    gy[43] += C2280 + (yCD * C2288);
    const double cnst2525 = ((C12341 - ((C4661 * C9396) * cnst2)) - C12342) -
                            ((C9896 * C12287) * cnst1);
    const double C4629 =
        ((3 * C9398) - ((cnst1933 + (C4661 * C9454)) * cnst0)) -
        (((cnst2525 + ((3 * (C4628 - cnst1661)) * cnst108)) * p) * cnst0);
    const double C1237 =
        (((C1248 * cnst0) - (((C4624 * be) + (C1247 * C9454)) * cnst0)) +
         C9398) -
        ((C4629 * p) * cnst0);
    gx[0] += ((C1237 + C1234) + (xAB * C1238)) + (xCD * C615);
    const double cnst2551 = ((C12345 - ((C6955 * C9403) * cnst2)) - C12346) -
                            ((C10875 * C12295) * cnst1);
    const double C6970 =
        ((3 * C9500) - ((cnst2014 + (C6955 * C9455)) * cnst0)) -
        (((cnst2551 + (3 * cnst2092)) * p) * cnst0);
    const double C2950 =
        (((C2866 * cnst0) - ((cnst1905 + (C2942 * C9455)) * cnst0)) + C9500) -
        ((C6970 * p) * cnst0);
    gy[40] += ((C2950 + C1537) + (yAB * C2875)) + (yCD * C2265);
    const double cnst2578 = ((C12349 - ((C8970 * C9411) * cnst2)) - C12350) -
                            ((C11799 * C12297) * cnst1);
    const double C8985 =
        ((3 * C9568) - (((C9387 * be) + (C8970 * C9457)) * cnst0)) -
        (((cnst2578 + (3 * C12400)) * p) * cnst0);
    const double C4603 =
        (((C4450 * cnst0) - ((cnst1797 + (C4595 * C9457)) * cnst0)) + C9568) -
        ((C8985 * p) * cnst0);
    gz[80] += ((C4603 + C1810) + (zAB * C4459)) + (zCD * C3887);
}
