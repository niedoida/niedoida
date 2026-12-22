/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2121_1_3(const double ae,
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
                           double* const t,
                           double* const gx,
                           double* const gy,
                           double* const gz)
{
    const double C358833 = t[194];
    const double cnst5164 = t[754];
    const double xAB = t[13];
    const double C356191 = cnst5164 + (xAB * C358833);
    const double C378496 = t[195];
    const double cnst4 = t[10];
    const double cnst6779 = C378496 * cnst4;
    const double C358767 = t[196];
    const double C358923 = t[821];
    const double C392479 = t[229];
    const double p = t[4];
    const double C358778 =
        (cnst6779 - ((C358767 * C392479) * cnst4)) - ((C358923 * p) * cnst4);
    const double cnst6398 = t[1034];
    const double C356130 = cnst6398 + (xAB * C358778);
    const double zCD = t[0];
    const double C122373 = C356130 + (zCD * C356191);
    const double cnst4576 = t[624];
    const double C358365 = -cnst4576;
    const double C371383 = t[824];
    const double C392246 = t[830];
    const double C358368 = -(((C371383 * C392479) + C392246) * cnst4);
    const double C358369 = t[950];
    const double C355765 = (C358368 + C358365) + (xAB * C358369);
    const double C358303 = t[834];
    const double C392243 = t[287];
    const double C358314 = -(((C358303 * C392479) + C392243) * cnst4);
    const double cnst6391 = t[1032];
    const double C358310 = -cnst6391;
    const double C358302 = t[841];
    const double C392242 = t[847];
    const double C355704 =
        (C358310 - (((C358302 * C392479) + C392242) * cnst4)) + (xAB * C358314);
    const double C72585 = C355704 + (zCD * C355765);
    gx[185] += (1.5 * C72585) - (1.5 * C122373);
    const double C373352 = t[247];
    const double C392347 = t[157];
    const double C392478 = t[37];
    const double cnst2246 = t[119];
    const double C359286 =
        -(((cnst2246 + (C373352 * C392478)) + C392347) * cnst4);
    const double C364450 = t[140];
    const double yAB = t[9];
    const double C356737 = (yAB * C359286) + C364450;
    const double C359227 = t[78];
    const double cnst6808 = C359227 * be;
    const double C359231 = t[273];
    const double C392340 = t[1115];
    const double C359220 =
        -(((cnst6808 + (C359231 * C392478)) + C392340) * cnst4);
    const double C364390 = t[222];
    const double C356689 = (yAB * C359220) + C364390;
    const double C136203 = t[823];
    const double C86415 = t[849];
    const double cnst4607 = t[632];
    const double cnst4650 = t[639];
    gx[116] += (cnst4607 * (C356689 + (zCD * C356737))) -
               ((cnst4650 * C136203) + (cnst4650 * C86415));
    const double C358829 = t[753];
    const double C358832 = t[419];
    const double C358811 =
        -((((C358829 * be) + (C358833 * C392478)) + (C358832 * p)) * cnst4);
    const double C359103 = t[659];
    const double zAB = t[1];
    const double C356445 = C359103 + (zAB * C358811);
    const double C356430 = t[856];
    const double C150033 = C356445 + (zCD * C356430);
    const double C371553 = t[145];
    const double C371815 = t[146];
    const double cnst6837 =
        ((-(((C371553 * C392479) + (C371815 * p)) * cnst4)) * cnst4) -
        (((C358365 * be) + (C358369 * C392478)) * cnst4);
    const double C358347 = cnst6837 - ((C358368 * p) * cnst4);
    const double C358657 = t[729];
    const double C360177 = t[175];
    const double C371384 = t[839];
    const double C372041 = t[1036];
    const double C392395 = t[846];
    const double C358639 =
        ((C360177 * cnst4) - (((C372041 * be) + (C358657 * C392478)) * cnst4)) -
        (((-(((C371384 * C392479) + C392395) * cnst4)) * p) * cnst4);
    const double C356019 = C358639 + (zAB * C358347);
    const double C356004 = t[863];
    const double C100245 = C356019 + (zCD * C356004);
    gx[212] += (1.5 * C100245) - (1.5 * C150033);
    const double C358822 = t[814];
    const double C359112 = t[641];
    const double C356453 = C359112 + (zAB * C358822);
    const double yCD = t[12];
    const double C151877 = C356445 + (yCD * C356453);
    const double C371400 = t[293];
    const double C372057 = t[71];
    const double C392282 = t[81];
    const double C392485 = t[840];
    const double C358648 =
        (C392282 - (((C372057 * be) + (C371400 * C392478)) * cnst4)) - C392485;
    const double C358358 = t[826];
    const double C356027 = C358648 + (zAB * C358358);
    const double C102089 = C356019 + (yCD * C356027);
    gx[220] += (1.5 * C102089) - (1.5 * C151877);
    const double C356475 = t[946];
    const double xCD = t[11];
    const double C153721 = C356445 + (xCD * C356475);
    const double C356049 = t[951];
    const double C103933 = C356019 + (xCD * C356049);
    gx[213] += (1.5 * C103933) - (1.5 * C153721);
    const double C360154 = t[1037];
    const double cnst6870 = C358639 + C360154;
    const double C360157 = t[1086];
    const double C357439 = cnst6870 + (xAB * C360157);
    const double C357424 = t[879];
    gx[137] += 3 * (C357439 + (zCD * C357424));
    const double C360164 = t[640];
    const double cnst6872 = C358648 + C360164;
    const double C360167 = t[295];
    const double C357447 = cnst6872 + (xAB * C360167);
    gx[145] += 3 * (C357439 + (yCD * C357447));
    const double C357469 = t[956];
    gx[138] += 3 * (C357439 + (xCD * C357469));
    const double C373215 = t[186];
    const double C373231 = t[337];
    const double C373440 = t[408];
    const double C359264 =
        -((((C373440 * be) + (C373231 * C392478)) + (C373215 * p)) * cnst4);
    const double C373865 = t[347];
    const double C373966 = t[969];
    const double C373970 = t[190];
    const double C356856 =
        (zAB * C359264) -
        ((((C373966 * be) + (C373865 * C392478)) + (C373970 * p)) * cnst4);
    const double C359183 = t[411];
    const double cnst6889 = C359183 * be;
    const double C359187 = t[244];
    const double C392334 = t[189];
    const double C359176 =
        -(((cnst6889 + (C359187 * C392478)) + C392334) * cnst4);
    const double C373847 = t[970];
    const double cnst6895 = C373847 * be;
    const double C360074 = t[239];
    const double C369476 = t[254];
    const double cnst6896 = C369476 + C360074;
    const double C359495 = C360074 + cnst6896;
    const double C392338 = t[191];
    const double C356806 =
        (zAB * C359176) -
        (((cnst6895 + (C359495 * C392478)) + C392338) * cnst4);
    const double C149111 = t[859];
    const double C99323 = t[877];
    gx[121] += (cnst4607 * (C356806 + (yCD * C356856))) -
               ((cnst4650 * C149111) + (cnst4650 * C99323));
    const double C372755 = t[382];
    const double cnst6906 = C372755 * be;
    const double C358800 = t[855];
    const double C372260 = t[22];
    const double C392293 = t[393];
    const double C356288 =
        (yAB * C358800) -
        (((cnst6906 + (C372260 * C392478)) + C392293) * cnst4);
    const double C372786 = t[752];
    const double C377808 = t[381];
    const double C392480 = t[19];
    const double C403327 = t[649];
    const double cnst6097 = t[958];
    const double C372770 =
        ((3 * cnst6097) - ((C372786 * C392479) * cnst4)) -
        (((-(((C377808 * C392480) + C403327) * cnst4)) * p) * cnst4);
    const double C359742 = t[108];
    const double cnst5919 = t[917];
    const double C358977 = C359742 + cnst5919;
    const double C375961 = t[391];
    const double C393121 = t[16];
    const double cnst6933 =
        ((-(((C375961 * C392480) + (C393121 - C403327)) * cnst4)) * p) * cnst4;
    const double C372544 = t[418];
    const double cnst2375 = t[166];
    const double cnst6935 =
        ((C372770 * be) + (C358977 * C392478)) +
        ((((3 * cnst2375) - ((C372544 * C392479) * cnst4)) - cnst6933) * p);
    const double C356303 = (yAB * C358811) - (cnst6935 * cnst4);
    const double C133437 = C356303 + (zCD * C356288);
    const double C371279 = t[433];
    const double C371779 = t[377];
    const double C392266 = t[181];
    const double C392481 = t[870];
    const double C358486 =
        (C392266 - (((C371779 * be) + (C371279 * C392478)) * cnst4)) - C392481;
    const double C358336 = t[862];
    const double C355862 = C358486 + (yAB * C358336);
    const double cnst0 = t[3];
    const double C392396 = C371383 * cnst0;
    const double C371568 = t[829];
    const double C375128 = t[867];
    const double C392456 = t[874];
    const double C371799 =
        (C392396 - ((C371568 * C392479) * cnst4)) -
        (((-(((C375128 * C392480) + C392456) * cnst4)) * p) * cnst4);
    const double C358513 = t[883];
    const double C359745 = t[148];
    const double C371795 = t[966];
    const double C358495 =
        ((C359745 * cnst4) - (((C371795 * be) + (C358513 * C392478)) * cnst4)) -
        ((C371799 * p) * cnst4);
    const double C355877 = C358495 + (yAB * C358347);
    const double C83649 = C355877 + (zCD * C355862);
    gx[197] += (1.5 * C83649) - (1.5 * C133437);
    const double C356311 = t[816];
    const double C135281 = C356303 + (yCD * C356311);
    const double C355885 = t[831];
    const double C85493 = C355877 + (yCD * C355885);
    gx[205] += (1.5 * C85493) - (1.5 * C135281);
    const double C356333 = C358977 + (yAB * C358833);
    const double C137125 = C356303 + (xCD * C356333);
    const double C355907 = C358513 + (yAB * C358369);
    const double C87337 = C355877 + (xCD * C355907);
    gx[198] += (1.5 * C87337) - (1.5 * C137125);
    const double C359712 = t[606];
    const double cnst6974 = C358486 + C359712;
    const double C359715 = t[435];
    const double C356998 = cnst6974 + (xAB * C359715);
    const double C359722 = t[967];
    const double cnst6977 = C358495 + C359722;
    const double C359725 = t[1083];
    const double C357013 = cnst6977 + (xAB * C359725);
    gx[2] += 3 * (C357013 + (zCD * C356998));
    const double C357021 = t[851];
    gx[10] += 3 * (C357013 + (yCD * C357021));
    const double C357043 = t[942];
    gx[3] += 3 * (C357013 + (xCD * C357043));
    const double C359441 = t[252];
    const double C364460 = 1 * C359441;
    const double C364461 = t[126];
    const double C361829 = C364460 + (xAB * C364461);
    const double C364401 = t[165];
    const double C392674 = t[1098];
    const double C364411 =
        -(((cnst6808 + (C364401 * C392479)) + C392674) * cnst4);
    const double C359396 = t[279];
    const double C361768 = (xAB * C364411) + C359396;
    const double C122680 = t[916];
    const double C72892 = t[892];
    gy[95] += (cnst4607 * (C361768 + (zCD * C361829))) -
              ((cnst4650 * C122680) + (cnst4650 * C72892));
    const double C363555 = t[579];
    const double cnst6565 = t[1076];
    const double C361097 = cnst6565 + (yAB * C363555);
    const double C363504 = t[890];
    const double C363505 = t[152];
    const double C363495 =
        (cnst6779 - ((C363505 * C392478) * cnst4)) - ((C363504 * p) * cnst4);
    const double cnst6577 = t[1080];
    const double C361049 = cnst6577 + (yAB * C363495);
    const double C86722 = C361049 + (zCD * C361097);
    const double C358818 = t[619];
    const double C364003 = t[584];
    const double C379659 = t[893];
    const double C392638 = t[899];
    const double C361523 =
        (C358818 - (((C379659 * C392478) + C392638) * cnst4)) + (yAB * C364003);
    const double C363953 = t[573];
    const double C392629 = t[205];
    const double C363943 = -(((C363953 * C392478) + C392629) * cnst4);
    const double cnst6570 = t[1078];
    const double C358752 = -cnst6570;
    const double C364103 = t[908];
    const double C392632 = t[914];
    const double C361475 =
        (C358752 - (((C364103 * C392478) + C392632) * cnst4)) + (yAB * C363943);
    const double C136510 = C361475 + (zCD * C361523);
    gy[206] += (1.5 * C86722) - (1.5 * C136510);
    const double cnst3256 = t[367];
    const double cnst7015 = cnst3256 + C392266;
    const double C378271 = t[350];
    const double C392718 = t[462];
    const double cnst4890 = t[694];
    const double cnst7023 =
        ((-(((cnst4890 + (C378271 * C392479)) + C392718) * cnst4)) * p) * cnst4;
    const double cnst866 = t[325];
    const double C363535 = (cnst866 - (C392478 * cnst7015)) - cnst7023;
    const double C368798 = t[28];
    const double C361216 = (zAB * C363535) + C368798;
    const double C363564 = t[884];
    const double C363565 = t[882];
    const double cnst6582 = t[1082];
    const double C363545 = ((2 * cnst6582) - ((C363565 * C392478) * cnst4)) -
                           ((C363564 * p) * cnst4);
    const double C363835 = t[750];
    const double C361231 = C363835 + (zAB * C363545);
    const double C100552 = C361231 + (zCD * C361216);
    const double C379347 = t[664];
    const double C379364 = t[370];
    const double C363983 = -(((C379364 * C392478) + (C379347 * p)) * cnst4);
    const double C376419 = t[106];
    const double C382964 = t[43];
    const double C392761 = t[897];
    const double C403279 = t[66];
    const double cnst648 = t[240];
    const double C380089 = ((cnst648 - C403279) -
                            (((C376419 * be) + (C382964 * C392479)) * cnst4)) -
                           (C392761 * cnst4);
    const double C379986 = t[680];
    const double C364274 = -(((C379986 * C392478) + (C380089 * p)) * cnst4);
    const double C361642 = C364274 + (zAB * C363983);
    const double C364012 = t[900];
    const double C364013 = t[895];
    const double C363993 = -(((C364013 * C392478) + (C364012 * p)) * cnst4);
    const double C373030 = t[130];
    const double C379484 = t[227];
    const double C392655 = t[133];
    const double C392836 = t[907];
    const double C364301 =
        (C392655 - (((C373030 * be) + (C379484 * C392479)) * cnst4)) - C392836;
    const double C379468 = t[203];
    const double C383585 = t[114];
    const double C392704 = t[332];
    const double C392860 = t[913];
    const double cnst7064 =
        ((C392704 - (((C383585 * be) + (C379468 * C392479)) * cnst4)) -
         C392860) *
        p;
    const double C364283 = -(((C364301 * C392478) + cnst7064) * cnst4);
    const double C361657 = C364283 + (zAB * C363993);
    const double C150340 = C361657 + (zCD * C361642);
    gy[212] += (1.5 * C100552) - (1.5 * C150340);
    const double C361239 = t[580];
    const double C102396 = C361231 + (yCD * C361239);
    const double C361665 = t[585];
    const double C152184 = C361657 + (yCD * C361665);
    gy[220] += (1.5 * C102396) - (1.5 * C152184);
    const double C363853 = t[749];
    const double C361261 = C363853 + (zAB * C363565);
    const double C104240 = C361231 + (xCD * C361261);
    const double C361687 = C364301 + (zAB * C364013);
    const double C154028 = C361657 + (xCD * C361687);
    gy[213] += (1.5 * C104240) - (1.5 * C154028);
    const double C360560 = t[560];
    const double cnst7079 = C364274 + C360560;
    const double C365682 = t[401];
    const double C363204 = cnst7079 + (yAB * C365682);
    const double cnst6598 = t[1084];
    const double C360570 = -cnst6598;
    const double cnst7082 = C364283 + C360570;
    const double C365691 = t[1038];
    const double C363219 = cnst7082 + (yAB * C365691);
    gy[62] += 3 * (C363219 + (zCD * C363204));
    const double C363227 = t[593];
    gy[70] += 3 * (C363219 + (yCD * C363227));
    const double C360590 = t[608];
    const double cnst7085 = C364301 + C360590;
    const double C365709 = t[217];
    const double C363249 = cnst7085 + (yAB * C365709);
    gy[63] += 3 * (C363219 + (xCD * C363249));
    const double cnst7088 = C379364 * cnst0;
    const double cnst7089 = C379347 * cnst4;
    const double C375880 = t[376];
    const double cnst7092 = C375880 * be;
    const double C392222 = t[36];
    const double C396218 = t[665];
    const double C400745 = t[39];
    const double C400907 = t[668];
    const double cnst2 = t[8];
    const double C396219 =
        -(((C396218 * C392222) * cnst2) + (C400745 * C400907));
    const double C393226 = t[5];
    const double cnst19 = t[14];
    const double cnst7104 = (C396219 * C393226) * cnst19;
    const double C382934 = t[662];
    const double C401123 = t[903];
    const double C382552 =
        C401123 - (((C382934 * C392222) * cnst2) + (C400745 * cnst7104));
    const double C392853 = (C382552 * p) * cnst4;
    const double C382196 = t[361];
    const double cnst3179 = t[345];
    const double C378797 =
        (cnst3179 - ((cnst7092 + (C382196 * C392479)) * cnst4)) - C392853;
    const double C363982 =
        (cnst7088 - (C392478 * cnst7089)) - ((C378797 * p) * cnst4);
    const double C364866 = t[364];
    const double C362352 = (C363982 + C359712) + (yAB * C364866);
    const double C379689 = t[368];
    const double C392752 = t[663];
    const double C379674 = -(((C379689 * C392478) + C392752) * cnst4);
    const double cnst7119 = C382934 * cnst4;
    const double C392639 = t[369];
    const double C379690 = (C392639 - (C392478 * cnst7119)) - C392853;
    const double C397220 = t[667];
    const double C397828 = t[912];
    const double C400824 = t[87];
    const double cnst7136 =
        (-(((C397220 * C392222) * cnst2) + ((C397828 * C400824) * cnst19))) *
        C400824;
    const double C401130 = t[911];
    const double C396641 =
        C401130 - (((C396219 * C392222) * cnst2) + (cnst7136 * cnst19));
    const double C384480 =
        ((C382934 - cnst7104) * cnst2) -
        (((C382552 * C392222) * cnst2) + ((C396641 * C400824) * cnst19));
    const double cnst7146 =
        ((cnst7119 - ((C382552 * C392478) * cnst4)) - ((C384480 * p) * cnst4)) *
        p;
    const double C392750 = t[910];
    const double C379260 =
        (((C379674 * cnst0) - ((C379690 * C392478) * cnst4)) + C392750) -
        (cnst7146 * cnst4);
    const double C392831 = (C379260 * p) * cnst4;
    const double C363872 = t[466];
    const double C372087 = t[745];
    const double C392579 = t[785];
    const double C363882 =
        (C392579 - (((C372087 * be) + (C363872 * C392479)) * cnst4)) - C392831;
    const double C359612 = t[747];
    const double cnst7148 = C363882 + C359612;
    const double C364776 = t[469];
    const double C362286 = cnst7148 + (yAB * C364776);
    gy[15] += 3 * (C362286 + (xCD * C362352));
    const double C363425 = t[51];
    const double C392562 = t[786];
    const double cnst4899 = t[697];
    const double C363435 =
        -(((cnst4899 + (C363425 * C392479)) + C392562) * cnst4);
    const double C368708 = t[47];
    const double C361150 = (zAB * C363435) + C368708;
    const double C98708 = C361150 + (xCD * C361216);
    const double cnst7162 = C379674 * cnst4;
    const double C364031 =
        (C392639 - (C392478 * cnst7162)) - ((C379690 * p) * cnst4);
    const double C363873 = t[587];
    const double C379275 = t[349];
    const double cnst4912 = t[703];
    const double C363883 =
        ((C379275 * cnst4) - ((cnst4912 + (C363873 * C392479)) * cnst4)) -
        ((C364031 * p) * cnst4);
    const double C383245 = t[679];
    const double C392765 = C383245 * cnst0;
    const double cnst7180 =
        C392765 -
        (((-(((C383245 * C392478) + C392761) * cnst4)) * C392478) * cnst4);
    const double C392230 = t[18];
    const double C400827 = t[21];
    const double C392795 =
        (-(((C382552 * C392230) * cnst2) + ((C396641 * C400827) * cnst19))) * p;
    const double C383216 = t[896];
    const double cnst7190 =
        (((C392765 - ((C383216 * C392478) * cnst4)) - (C392795 * cnst4)) * p) *
        cnst4;
    const double C392640 = (cnst7180 - cnst7190) * p;
    const double C364175 = t[474];
    const double C372816 = t[538];
    const double C392645 = t[354];
    const double C364184 =
        (C392645 - (((C372816 * be) + (C364175 * C392479)) * cnst4)) -
        (C392640 * cnst4);
    const double C361576 = C364184 + (zAB * C363883);
    const double C148496 = C361576 + (xCD * C361642);
    gy[210] += (1.5 * C98708) - (1.5 * C148496);
    const double C360460 = t[539];
    const double cnst7195 = C364184 + C360460;
    const double C365592 = t[475];
    const double C363138 = cnst7195 + (yAB * C365592);
    gy[60] += 3 * (C363138 + (xCD * C363204));
    const double C387445 = t[63];
    const double C387621 = t[996];
    const double C369577 = -(((C387445 * C392479) + (C387621 * p)) * cnst4);
    const double C392226 = t[24];
    const double C398772 = t[978];
    const double C400749 = t[15];
    const double C400928 = t[982];
    const double C398947 =
        -(((C398772 * C392226) * cnst2) + (C400749 * C400928));
    const double cnst7216 = (C398947 * C393226) * cnst19;
    const double C390960 = t[994];
    const double C390945 =
        -(((C390960 * C392222) * cnst2) + (C400745 * cnst7216));
    const double C393108 = C390945 * p;
    const double C376962 = t[97];
    const double C390656 = t[472];
    const double C403273 = t[241];
    const double cnst323 = t[111];
    const double C387606 = ((cnst323 - C403273) -
                            (((C376962 * be) + (C390656 * C392480)) * cnst4)) -
                           (C393108 * cnst4);
    const double C393007 = C387606 * p;
    const double C387428 = t[977];
    const double C369576 = -(((C387428 * C392479) + C393007) * cnst4);
    const double C366945 = C369576 + (xAB * C369577);
    const double C387884 = t[61];
    const double C393109 = t[995];
    const double C387943 = -(((C387884 * C392479) + C393109) * cnst4);
    const double cnst7231 = C387943 * cnst4;
    const double cnst7234 = C390960 * cnst4;
    const double C400919 = t[979];
    const double cnst157 = t[50];
    const double C401140 = (C387884 - C400919) * cnst157;
    const double C390541 =
        C401140 - (((C390960 * C392226) * cnst2) + (C400749 * cnst7216));
    const double C393191 = (C390541 * p) * cnst4;
    const double C393015 = t[62];
    const double C387944 = (C393015 - (C392479 * cnst7234)) - C393191;
    const double C369775 =
        (C393015 - (C392479 * cnst7231)) - ((C387944 * p) * cnst4);
    const double C369477 = t[554];
    const double C387385 = t[478];
    const double C369497 =
        ((C387385 * cnst4) - ((cnst6889 + (C369477 * C392480)) * cnst4)) -
        ((C369775 * p) * cnst4);
    const double C390672 = t[975];
    const double C393102 = C390672 * cnst0;
    const double C388046 = -(((C390672 * C392479) + C393108) * cnst4);
    const double C401148 = (C398772 - C400928) * cnst157;
    const double C400244 = t[251];
    const double C400571 = t[557];
    const double C401068 = t[576];
    const double C401069 = t[575];
    const double cnst7268 =
        ((C401068 - ((C400244 * C392230) * cnst2)) - C401069) -
        ((C400571 * C400827) * cnst19);
    const double C400214 = t[467];
    const double cnst2681 = t[250];
    const double C400359 = cnst7268 + ((C400214 - cnst2681) * cnst2);
    const double C399768 = t[981];
    const double C400826 = t[38];
    const double cnst7274 =
        (-(((C399768 * C392226) * cnst2) + ((C400359 * C400826) * cnst19))) *
        C400826;
    const double C399341 =
        C401148 - (((C398947 * C392226) * cnst2) + (cnst7274 * cnst19));
    const double C393131 =
        (-(((C390541 * C392222) * cnst2) + ((C399341 * C400824) * cnst19))) * p;
    const double C393206 = C393131 * cnst4;
    const double C387370 =
        (C393102 - ((C388046 * C392479) * cnst4)) -
        ((((C393102 - ((C390945 * C392479) * cnst4)) - C393206) * p) * cnst4);
    const double C392997 = C387370 * p;
    const double C373183 = t[405];
    const double C392933 = t[479];
    const double C369496 =
        (C392933 - (((C373183 * be) + (C369476 * C392480)) * cnst4)) -
        (C392997 * cnst4);
    const double C366867 = C369496 + (xAB * C369497);
    const double C122065 = t[726];
    const double C72277 = t[739];
    gz[94] += (cnst4607 * (C366867 + (yCD * C366945))) -
              ((cnst4650 * C122065) + (cnst4650 * C72277));
    const double C360174 = t[728];
    const double cnst7289 = C369576 + C360174;
    const double C370425 = t[105];
    const double C368081 = cnst7289 + (zAB * C370425);
    const double C360094 = t[406];
    const double cnst7292 = C369496 + C360094;
    const double C370353 = t[256];
    const double C368003 = cnst7292 + (zAB * C370353);
    gz[169] += 3 * (C368003 + (yCD * C368081));
    const double C393005 = C387445 * cnst0;
    const double cnst7294 = C387621 * cnst4;
    const double C377942 = t[112];
    const double cnst7297 = C377942 * be;
    const double C390140 = t[249];
    const double cnst2760 = t[264];
    const double C387058 =
        (cnst2760 - ((cnst7297 + (C390140 * C392480)) * cnst4)) - C393191;
    const double C369721 =
        (C393005 - (C392479 * cnst7294)) - ((C387058 * p) * cnst4);
    const double C370825 = t[127];
    const double C368507 = (C369721 + C360590) + (zAB * C370825);
    const double C393110 = C390960 * cnst0;
    const double C391919 =
        ((C390960 - cnst7216) * cnst2) -
        (((C390541 * C392226) * cnst2) + ((C399341 * C400826) * cnst19));
    const double cnst7325 =
        ((cnst7234 - ((C390541 * C392479) * cnst4)) - ((C391919 * p) * cnst4)) *
        p;
    const double C387739 =
        (((C387943 * cnst0) - ((C387944 * C392479) * cnst4)) + C393110) -
        (cnst7325 * cnst4);
    const double C393176 = (C387739 * p) * cnst4;
    const double C369631 = t[275];
    const double C373607 = t[1040];
    const double C392976 = t[711];
    const double C369649 =
        (C392976 - (((C373607 * be) + (C369631 * C392480)) * cnst4)) - C393176;
    const double C360510 = t[1042];
    const double cnst7327 = C369649 + C360510;
    const double C370753 = t[277];
    const double C368429 = cnst7327 + (zAB * C370753);
    gz[79] += 3 * (C368429 + (yCD * C368507));
    const double cnst7329 = C387428 * cnst4;
    const double C376610 = t[70];
    const double cnst7332 = C376610 * be;
    const double C398773 =
        -(((C398772 * C392222) * cnst2) + (C400745 * C400928));
    const double cnst7344 = (C398773 * C393226) * cnst19;
    const double C389808 =
        C401140 - (((C390672 * C392222) * cnst2) + (C400745 * cnst7344));
    const double C393185 = (C389808 * p) * cnst4;
    const double C389324 = t[55];
    const double cnst2932 = t[304];
    const double C386108 =
        (cnst2932 - ((cnst7332 + (C389324 * C392480)) * cnst4)) - C393185;
    const double C369566 =
        (C393005 - (C392478 * cnst7329)) - ((C386108 * p) * cnst4);
    const double C370416 = t[58];
    const double C368059 = (C369566 + C360164) + (zAB * C370416);
    const double C393104 = t[976];
    const double C387869 = -(((C387884 * C392478) + C393104) * cnst4);
    const double cnst7359 = C390672 * cnst4;
    const double C387885 = (C393015 - (C392478 * cnst7359)) - C393185;
    const double cnst7376 =
        (-(((C399768 * C392222) * cnst2) + ((C400359 * C400824) * cnst19))) *
        C400824;
    const double C399194 =
        C401148 - (((C398773 * C392222) * cnst2) + (cnst7376 * cnst19));
    const double C391527 =
        ((C390672 - cnst7344) * cnst2) -
        (((C389808 * C392222) * cnst2) + ((C399194 * C400824) * cnst19));
    const double cnst7386 =
        ((cnst7359 - ((C389808 * C392478) * cnst4)) - ((C391527 * p) * cnst4)) *
        p;
    const double C387251 =
        (((C387869 * cnst0) - ((C387885 * C392478) * cnst4)) + C393102) -
        (cnst7386 * cnst4);
    const double C393172 = (C387251 * p) * cnst4;
    const double C369436 = t[309];
    const double C373060 = t[1091];
    const double C392929 = t[795];
    const double C369456 =
        (C392929 - (((C373060 * be) + (C369436 * C392480)) * cnst4)) - C393172;
    const double C360054 = t[1093];
    const double cnst7388 = C369456 + C360054;
    const double C370317 = t[311];
    const double C367978 = cnst7388 + (zAB * C370317);
    gz[174] += 3 * (C367978 + (xCD * C368059));
    const double C369567 = -(((C387445 * C392478) + (C387428 * p)) * cnst4);
    const double C369712 = -(((C387621 * C392478) + C393007) * cnst4);
    const double C367065 = C369712 + (yAB * C369567);
    const double C359139 = t[489];
    const double cnst7401 = C359139 * be;
    const double cnst7406 = C387869 * cnst4;
    const double C369739 =
        (C393015 - (C392478 * cnst7406)) - ((C387885 * p) * cnst4);
    const double C369437 = t[565];
    const double C387266 = t[484];
    const double C369457 =
        ((C387266 * cnst4) - ((cnst7401 + (C369437 * C392480)) * cnst4)) -
        ((C369739 * p) * cnst4);
    const double cnst7424 =
        C393110 -
        (((-(((C390960 * C392478) + C393108) * cnst4)) * C392478) * cnst4);
    const double C393125 =
        (-(((C389808 * C392226) * cnst2) + ((C399194 * C400826) * cnst19))) * p;
    const double C393202 = C393125 * cnst4;
    const double C387681 =
        cnst7424 -
        ((((C393110 - ((C390945 * C392478) * cnst4)) - C393202) * p) * cnst4);
    const double C393010 = C387681 * p;
    const double C369595 = t[326];
    const double C373545 = t[544];
    const double C392973 = t[485];
    const double C369613 =
        (C392973 - (((C373545 * be) + (C369595 * C392480)) * cnst4)) -
        (C393010 * cnst4);
    const double C366984 = C369613 + (yAB * C369457);
    const double C134973 = t[709];
    const double C85185 = t[700];
    gz[114] += (cnst4607 * (C366984 + (xCD * C367065))) -
               ((cnst4650 * C134973) + (cnst4650 * C85185));
    const double C360580 = t[592];
    const double cnst7438 = C369712 + C360580;
    const double C370816 = t[100];
    const double C368485 = cnst7438 + (zAB * C370816);
    const double C360470 = t[545];
    const double cnst7441 = C369613 + C360470;
    const double C370717 = t[330];
    const double C368404 = cnst7441 + (zAB * C370717);
    gz[84] += 3 * (C368404 + (xCD * C368485));
    const double C361358 = C363982 + (xAB * C363983);
    const double C361292 = C363882 + (xAB * C363883);
    const double C115304 = C361292 + (xCD * C361358);
    const double C360932 = (C359712 + cnst6974) + (xAB * C363535);
    const double C382061 = t[502];
    const double C396582 = t[501];
    const double C400971 = t[810];
    const double C400972 = t[808];
    const double C384435 =
        ((C400971 - ((C382061 * C392226) * cnst2)) - C400972) -
        ((C396582 * C400826) * cnst19);
    const double C382360 = t[531];
    const double C392716 = t[493];
    const double C382091 = ((4 * C392716) - ((C382360 * C392478) * cnst4)) -
                           ((C384435 * p) * cnst4);
    const double C378738 = t[532];
    const double cnst3649 = t[463];
    const double C378303 =
        (((1.5 * cnst3649) - ((C378738 * C392478) * cnst4)) + C392716) -
        ((C382091 * p) * cnst4);
    const double C392561 = C378303 * p;
    const double C375017 = t[526];
    const double C377374 = t[809];
    const double C403267 = t[523];
    const double C374970 = ((4 * C403267) - ((C375017 * C392478) * cnst4)) -
                           ((C377374 * p) * cnst4);
    const double C371135 = t[527];
    const double cnst4115 = t[525];
    const double C371102 =
        (((1.5 * cnst4115) - ((C371135 * C392478) * cnst4)) + C403267) -
        ((C374970 * p) * cnst4);
    const double cnst7481 = C371102 * be;
    const double C358387 = t[770];
    const double C359602 = t[312];
    const double cnst7482 = C358387 + C359602;
    const double C363424 = C359602 + cnst7482;
    const double C360866 =
        (xAB * C363435) -
        (((cnst7481 + (C363424 * C392479)) + C392561) * cnst4);
    const double C65516 = C360866 + (xCD * C360932);
    gy[180] += (1.5 * C65516) - (1.5 * C115304);
    const double C363790 = t[431];
    const double C361191 = C363790 + (zAB * C363495);
    const double C103318 = C361191 + (zCD * C361239);
    const double C379467 = t[198];
    const double cnst7494 = C379467 * cnst0;
    const double C395370 = t[132];
    const double C400743 = t[49];
    const double cnst156 = t[48];
    const double C401030 = (C395370 * C400743) * cnst156;
    const double C394754 = t[115];
    const double C400821 = t[390];
    const double C401029 = C400821 * C394754;
    const double C397279 = t[926];
    const double C397871 = t[925];
    const double C397587 =
        ((C401029 - ((C397279 * C392226) * cnst2)) - C401030) -
        ((C397871 * C400826) * cnst19);
    const double C393998 = t[122];
    const double C396454 = t[230];
    const double cnst1151 = t[426];
    const double cnst7517 =
        (((C400821 * C393998) - ((C396454 * C392226) * cnst2)) - cnst1151) -
        ((C397587 * C400826) * cnst19);
    const double C401132 = t[428];
    const double C396850 = cnst7517 + C401132;
    const double C383545 = t[233];
    const double C392803 =
        (-(((C383545 * C392222) * cnst2) + ((C396850 * C400824) * cnst19))) * p;
    const double C383112 = t[202];
    const double C392800 = t[200];
    const double C392861 =
        (((C392800 - ((C383112 * C392480) * cnst4)) - (C392803 * cnst4)) * p) *
        cnst4;
    const double C392751 = t[1101];
    const double C392633 =
        (((cnst7494 - ((C379468 * C392480) * cnst4)) + C392751) - C392861) * p;
    const double C364247 = t[234];
    const double C364238 = -(((C364247 * C392478) + C392633) * cnst4);
    const double C361617 = C364238 + (zAB * C363943);
    const double C153106 = C361617 + (zCD * C361665);
    gy[221] += (1.5 * C103318) - (1.5 * C153106);
    const double cnst2855 = t[288];
    const double C360520 = -cnst2855;
    const double cnst7526 = C364238 + C360520;
    const double C365646 = t[340];
    const double C363179 = cnst7526 + (yAB * C365646);
    gy[71] += 3 * (C363179 + (zCD * C363227));
    const double C403236 = t[598];
    const double C359238 = -(((C359227 * C392479) + C403236) * cnst4);
    const double C359241 = t[599];
    const double cnst7532 = C359241 + C359238;
    const double C370380 = t[109];
    const double C367736 = (xAB * C370380) - (C358310 - cnst7532);
    const double C367797 = t[631];
    gz[140] += 3 * (C367736 + (zCD * C367797));
    const double C403235 = t[603];
    const double C359216 = -(((C359227 * C392478) + C403235) * cnst4);
    const double C364542 = t[604];
    const double cnst7539 = C364542 + C359216;
    const double C370762 = t[102];
    const double C368295 = (yAB * C370762) - (C358752 - cnst7539);
    const double C368343 = t[622];
    gz[71] += 3 * (C368295 + (zCD * C368343));
    const double C359076 = t[318];
    const double C356414 = C359076 + (zAB * C358778);
    const double C155565 = C356414 + (zCD * C356475);
    const double C375421 = t[412];
    const double C392406 = C375421 * cnst0;
    const double C394758 = t[215];
    const double C395374 = t[213];
    const double C394977 =
        ((C401029 - ((C394758 * C392222) * cnst2)) - C401030) -
        ((C395374 * C400824) * cnst19);
    const double C393742 = t[117];
    const double C393746 = t[297];
    const double cnst391 = t[134];
    const double cnst7569 =
        (((C400821 * C393742) - ((C393746 * C392222) * cnst2)) - cnst391) -
        ((C394977 * C400824) * cnst19);
    const double C401106 = t[315];
    const double C394179 = cnst7569 + C401106;
    const double C375767 = t[299];
    const double C392466 =
        (-(((C375767 * C392226) * cnst2) + ((C394179 * C400826) * cnst19))) * p;
    const double C375559 = t[284];
    const double C392463 = t[282];
    const double cnst7573 =
        (((C392463 - ((C375559 * C392480) * cnst4)) - (C392466 * cnst4)) * p) *
        cnst4;
    const double C371737 = t[285];
    const double cnst1107 = t[415];
    const double C392265 =
        (((cnst1107 - ((C371737 * C392480) * cnst4)) + C392406) - cnst7573) * p;
    const double C358603 = t[300];
    const double C358612 = -(((C358603 * C392479) + C392265) * cnst4);
    const double C355988 = C358612 + (zAB * C358314);
    const double C105777 = C355988 + (zCD * C356049);
    gx[215] += (1.5 * C105777) - (1.5 * C155565);
    const double cnst2566 = t[211];
    const double C360124 = -cnst2566;
    const double cnst7579 = C358612 + C360124;
    const double C360127 = t[176];
    const double C357408 = cnst7579 + (xAB * C360127);
    gx[140] += 3 * (C357408 + (zCD * C357469));
    const double C207811 = t[512];
    const double C309539 = t[508];
    const double cnst7582 = (cnst4650 * C309539) + (cnst4650 * C207811);
    const double C357826 = t[760];
    const double C362620 = t[964];
    const double cnst7584 = cnst4607 * (C362620 + (yCD * C357826));
    gx[52] += cnst7584 - cnst7582;
    gy[142] += cnst7584 - cnst7582;
    gz[7] += cnst7584 - cnst7582;
    const double C359293 = t[625];
    const double C373485 = t[206];
    const double C403298 = t[210];
    const double cnst7592 = (C359293 * C392478) +
                            ((-(((C373485 * C392479) + C403298) * cnst4)) * p);
    const double cnst7593 = cnst7592 * cnst4;
    const double C359271 = -cnst7593;
    const double C372511 = t[107];
    const double C403251 = t[387];
    const double cnst4550 = t[617];
    const double cnst7599 =
        (C358829 * C392478) +
        (((C403251 - ((C372511 * C392479) * cnst4)) - cnst4550) * p);
    const double cnst7600 = cnst7599 * cnst4;
    const double C358807 = -cnst7600;
    const double C369399 = t[618];
    const double cnst7601 = C369399 + C358807;
    const double C363361 = (zAB * C365691) - (C359271 - cnst7601);
    const double C363346 = t[1051];
    gy[77] += 3 * (C363361 + (zCD * C363346));
    const double C363369 = t[341];
    gy[85] += 3 * (C363361 + (yCD * C363369));
    const double C363391 = t[922];
    gy[78] += 3 * (C363361 + (xCD * C363391));
    const double C386377 = t[494];
    const double C392963 = t[334];
    const double C369099 = -(((C386377 * C392478) + C392963) * cnst4);
    const double cnst6458 = t[1050];
    const double C366758 = cnst6458 + (zAB * C369099);
    const double C369128 = t[721];
    const double C369129 = t[216];
    const double C369109 = -(((C369129 * C392478) + (C369128 * p)) * cnst4);
    const double C366773 = cnst7601 + (zAB * C369109);
    const double C150647 = C366773 + (zCD * C366758);
    const double C400747 = t[23];
    const double cnst1618 = t[30];
    const double cnst2434 = t[182];
    const double cnst2630 = t[237];
    const double C368651 =
        (cnst2630 - (C392478 * cnst2434)) - (C400747 * cnst1618);
    const double cnst6536 = t[1068];
    const double C366332 = cnst6536 + (zAB * C368651);
    const double C368680 = t[730];
    const double C368681 = t[727];
    const double cnst6605 = t[1085];
    const double C368661 = ((2 * cnst6605) - ((C368681 * C392478) * cnst4)) -
                           ((C368680 * p) * cnst4);
    const double C371533 = t[887];
    const double cnst4596 = t[628];
    const double C371502 = -(((C371533 * C392479) + cnst4596) * cnst4);
    const double cnst2173 = t[103];
    const double C358343 =
        (((-cnst2173) * cnst4) - ((C358365 * C392478) * cnst4)) -
        ((C371502 * p) * cnst4);
    const double C368951 = t[629];
    const double cnst7637 = C368951 + C358343;
    const double C366347 = cnst7637 + (zAB * C368661);
    const double C100859 = C366347 + (zCD * C366332);
    gz[212] += (1.5 * C100859) - (1.5 * C150647);
    const double C369119 = t[701];
    const double cnst4561 = t[621];
    const double C366781 = (zAB * C369119) + cnst4561;
    const double C152491 = C366773 + (yCD * C366781);
    const double C368671 = t[695];
    const double cnst5979 = t[935];
    const double C366355 = cnst5979 + (zAB * C368671);
    const double C102703 = C366347 + (yCD * C366355);
    gz[220] += (1.5 * C102703) - (1.5 * C152491);
    const double cnst5924 = t[921];
    const double C366803 = cnst5924 + (zAB * C369129);
    const double C154335 = C366773 + (xCD * C366803);
    const double cnst4580 = t[626];
    const double C366377 = (zAB * C368681) + cnst4580;
    const double C104547 = C366347 + (xCD * C366377);
    gz[213] += (1.5 * C104547) - (1.5 * C154335);
    const double C357723 = (cnst7593 + cnst7637) + (zAB * C360157);
    const double C357708 = t[1069];
    gx[167] += 3 * (C357723 + (zCD * C357708));
    const double C357731 = t[936];
    gx[175] += 3 * (C357723 + (yCD * C357731));
    const double C357753 = t[179];
    gx[168] += 3 * (C357723 + (xCD * C357753));
    const double cnst2739 = t[260];
    const double C359662 = -cnst2739;
    const double C394696 = t[7];
    const double C395330 = t[6];
    const double C401027 = t[1019];
    const double C401028 = t[1018];
    const double C394917 =
        ((C401027 - ((C394696 * C392222) * cnst2)) - C401028) -
        ((C395330 * C400824) * cnst19);
    const double C393681 = t[289];
    const double C393685 = t[440];
    const double cnst810 = t[305];
    const double cnst7680 =
        (((C400821 * C393681) - ((C393685 * C392222) * cnst2)) - cnst810) -
        ((C394917 * C400824) * cnst19);
    const double C401104 = t[421];
    const double C394118 = cnst7680 + C401104;
    const double C375514 = t[443];
    const double C392464 =
        (-(((C375514 * C392230) * cnst2) + ((C394118 * C400827) * cnst19))) * p;
    const double C375647 = t[453];
    const double cnst7685 =
        (((C392463 - ((C375647 * C392479) * cnst4)) - (C392464 * cnst4)) * p) *
        cnst4;
    const double C371924 = t[454];
    const double cnst1617 = t[29];
    const double C392259 =
        (((cnst1617 - ((C371924 * C392479) * cnst4)) + C392406) - cnst7685) * p;
    const double C358423 = t[444];
    const double C358441 = -(((C358423 * C392480) + C392259) * cnst4);
    const double cnst7688 = C358441 + C359662;
    const double C359665 = t[425];
    const double C356965 = cnst7688 + (xAB * C359665);
    gx[4] += 3 * (C356965 + (yCD * C357043));
    const double C368246 = t[719];
    const double C368262 = t[1008];
    const double C324905 = C368262 + (zCD * C368246);
    const double C368271 = t[710];
    const double C368287 = t[1015];
    const double C327671 = C368287 + (zCD * C368271);
    gz[74] += (1.5 * C324905) - (1.5 * C327671);
    const double C360450 = t[319];
    const double cnst7694 = C369595 + C360450;
    const double C370699 = t[322];
    const double C368388 = cnst7694 + (zAB * C370699);
    const double C392989 = t[1057];
    const double cnst3060 = t[323];
    const double C369586 =
        (cnst3060 - ((C369595 * C392478) * cnst4)) - (C392989 * cnst4);
    const double C360440 = t[773];
    const double cnst7700 = C369586 + C360440;
    const double C370690 = t[802];
    const double C339657 = (cnst7700 + (zAB * C370690)) + (xCD * C368388);
    const double C360490 = t[263];
    const double cnst7703 = C369631 + C360490;
    const double C370735 = t[266];
    const double C368413 = cnst7703 + (zAB * C370735);
    const double C368412 = t[1023];
    const double C342423 = C368412 + (xCD * C368413);
    gz[87] += (1.5 * C339657) - (1.5 * C342423);
    const double cnst6129 = t[968];
    const double C358277 = -cnst6129;
    const double C358258 = t[871];
    const double C358281 = t[952];
    const double C392238 = t[875];
    const double C355687 =
        (C358277 - (((C358258 * C392480) + C392238) * cnst4)) + (xAB * C358281);
    const double C71663 = C355687 + (yCD * C355765);
    const double C358719 = t[383];
    const double C403224 = t[651];
    const double C358741 = -(((C358719 * C392480) + C403224) * cnst4);
    const double C358744 = t[652];
    const double cnst7718 = C358744 + C358741;
    const double C358745 = t[947];
    const double C356113 = cnst7718 + (xAB * C358745);
    const double C121451 = C356113 + (yCD * C356191);
    gx[184] += (1.5 * C71663) - (1.5 * C121451);
    const double C364821 = t[404];
    const double C362177 = (xAB * C364821) - (C358277 - cnst7718);
    const double C362255 = t[759];
    gy[4] += 3 * (C362177 + (yCD * C362255));
    const double C385389 = t[238];
    const double cnst7724 = C385389 * cnst4;
    const double C368580 = t[737];
    const double C368581 = t[184];
    const double C368571 =
        (cnst7724 - ((C368581 * C392478) * cnst4)) - ((C368580 * p) * cnst4);
    const double cnst6548 = t[1072];
    const double C366282 = cnst6548 + (zAB * C368571);
    const double C99937 = C366282 + (yCD * C366332);
    const double C369029 = t[514];
    const double C392951 = t[457];
    const double C369019 = -(((C369029 * C392478) + C392951) * cnst4);
    const double C403223 = t[656];
    const double C358708 = -(((C358719 * C392478) + C403223) * cnst4);
    const double C369318 = t[657];
    const double cnst7740 = C369318 + C358708;
    const double C366708 = cnst7740 + (zAB * C369019);
    const double C149725 = C366708 + (yCD * C366758);
    gz[211] += (1.5 * C99937) - (1.5 * C149725);
    const double cnst6541 = t[1070];
    const double C359172 = -cnst6541;
    const double C365610 = t[403];
    const double C363296 = (zAB * C365610) - (C359172 - cnst7740);
    gy[76] += 3 * (C363296 + (yCD * C363346));
    const double C367678 = t[807];
    const double C367686 = t[804];
    const double C257599 = C367686 + (yCD * C367678);
    const double C358255 = t[378];
    const double C403338 = t[690];
    const double cnst3286 = t[375];
    const double C358266 = (cnst3286 - ((C358255 * C392479) * cnst4)) - C403338;
    const double C403345 = t[1041];
    const double cnst3400 = t[410];
    const double C359194 = (cnst3400 - ((C359183 * C392479) * cnst4)) - C403345;
    const double C359186 = t[188];
    const double C392517 = t[427];
    const double cnst2442 = t[187];
    const double C359197 = (cnst2442 - ((C359186 * C392479) * cnst4)) - C392517;
    const double cnst7758 = C359197 + C359194;
    const double C367703 = t[805];
    const double C370344 = t[740];
    const double C260365 =
        ((cnst7758 - C358266) + (xAB * C370344)) + (yCD * C367703);
    gz[148] += (1.5 * C257599) - (1.5 * C260365);
    const double C366661 = (C360590 + cnst7085) + (yAB * C369129);
    const double C384883 = t[714];
    const double C403287 = t[379];
    const double C383331 = ((4 * C403287) - ((C377808 * C392479) * cnst4)) -
                           ((C384883 * p) * cnst4);
    const double cnst3301 = t[380];
    const double C372635 =
        (((1.5 * cnst3301) - ((C372755 * C392479) * cnst4)) + C403287) -
        ((C383331 * p) * cnst4);
    const double cnst7776 = C372635 * be;
    const double C364211 = t[684];
    const double cnst7777 = C364211 + C360490;
    const double C369183 = C360490 + cnst7777;
    const double C369049 = t[724];
    const double C392969 = t[716];
    const double C366583 =
        (yAB * C369049) -
        (((cnst7776 + (C369183 * C392480)) + C392969) * cnst4);
    const double C138661 = C366583 + (yCD * C366661);
    const double C366235 = (yAB * C368681) + C363853;
    const double C368601 = t[733];
    const double C368753 = t[1044];
    const double C366157 = C368753 + (yAB * C368601);
    const double C88873 = C366157 + (yCD * C366235);
    gz[199] += (1.5 * C88873) - (1.5 * C138661);
    const double C362578 = t[52];
    const double C367252 = t[499];
    const double C258214 = C362578 + (zCD * C367252);
    const double cnst7788 = 1.5 * C258214;
    const double C357801 = t[498];
    const double C367293 = t[1045];
    const double C211499 = C367293 + (zCD * C357801);
    const double cnst7790 = 1.5 * C211499;
    gx[59] += cnst7788 - cnst7790;
    gy[149] += cnst7788 - cnst7790;
    gz[14] += cnst7788 - cnst7790;
    const double C362895 = t[223];
    const double C362896 = t[633];
    const double cnst7792 = cnst4607 * (C362895 + (xCD * C362896));
    const double C240081 = t[1046];
    const double C242847 = t[1047];
    const double cnst7795 = (cnst4650 * C242847) + (cnst4650 * C240081);
    gy[171] += cnst7792 - cnst7795;
    gz[36] += cnst7792 - cnst7795;
    gx[81] += cnst7792 - cnst7795;
    const double C364515 = t[414];
    const double C365619 = t[402];
    const double C363297 = C364515 + (zAB * C365619);
    const double C401358 = t[687];
    const double C358730 =
        (((C401358 * cnst4) - ((C358719 * C392479) * cnst4)) + cnst3301) -
        ((C372635 * p) * cnst4);
    const double C369336 = t[717];
    const double cnst7806 = C369336 + C358730;
    const double C365628 = t[686];
    const double C343038 =
        ((cnst7806 - C359194) + (zAB * C365628)) + (yCD * C363297);
    const double C364479 = t[356];
    const double C365583 = t[353];
    const double C363272 = C364479 + (zAB * C365583);
    const double C363280 = t[1055];
    const double C340272 = C363280 + (yCD * C363272);
    gy[88] += (1.5 * C340272) - (1.5 * C343038);
    const double C370335 = t[245];
    const double C367987 = cnst6896 + (zAB * C370335);
    const double C392995 = t[1020];
    const double cnst2659 = t[248];
    const double C369486 =
        (cnst2659 - ((C369476 * C392479) * cnst4)) - (C392995 * cnst4);
    const double C360084 = t[678];
    const double cnst7817 = C369486 + C360084;
    const double C293557 = (cnst7817 + (zAB * C370344)) + (yCD * C367987);
    const double C360034 = t[303];
    const double cnst7820 = C369436 + C360034;
    const double C370299 = t[307];
    const double C367962 = cnst7820 + (zAB * C370299);
    const double C367970 = t[1060];
    const double C290791 = C367970 + (yCD * C367962);
    gz[178] += (1.5 * C290791) - (1.5 * C293557);
    const double C367719 = t[973];
    const double C261287 = C367719 + (zCD * C367703);
    const double C367694 = t[1067];
    const double C258521 = C367694 + (zCD * C367678);
    gz[149] += (1.5 * C258521) - (1.5 * C261287);
    const double C358118 = t[280];
    const double cnst7828 = cnst4607 * (C358118 + (yCD * C362896));
    const double C241003 = t[1075];
    const double C243769 = t[1074];
    const double cnst7831 = (cnst4650 * C243769) + (cnst4650 * C241003);
    gx[82] += cnst7828 - cnst7831;
    gz[37] += cnst7828 - cnst7831;
    gy[172] += cnst7828 - cnst7831;
    const double C368270 = t[658];
    const double C325827 = C368270 + (xCD * C368271);
    const double C358675 = t[487];
    const double C403341 = t[746];
    const double cnst3840 = t[486];
    const double C358664 = (cnst3840 - ((C358675 * C392478) * cnst4)) - C403341;
    const double C403344 = t[1092];
    const double cnst3850 = t[488];
    const double C359128 = (cnst3850 - ((C359139 * C392478) * cnst4)) - C403344;
    const double C392847 = t[497];
    const double cnst3195 = t[355];
    const double C364470 = (cnst3195 - ((C364479 * C392478) * cnst4)) - C392847;
    const double cnst7845 = C364470 + C359128;
    const double C323061 =
        ((cnst7845 - C358664) + (yAB * C370690)) + (xCD * C368246);
    gz[72] += (1.5 * C323061) - (1.5 * C325827);
    const double C366071 = (C360164 + cnst6872) + (xAB * C368671);
    const double C358531 = t[778];
    const double cnst7850 = C358531 + C360034;
    const double C368540 = C360034 + cnst7850;
    const double C368561 = t[698];
    const double C392891 = t[811];
    const double C365990 =
        (xAB * C368561) -
        (((cnst7481 + (C368540 * C392480)) + C392891) * cnst4);
    const double C68589 = C365990 + (xCD * C366071);
    const double C366497 = (xAB * C369119) + C359112;
    const double C369008 = t[1095];
    const double C369009 = t[704];
    const double C366416 = C369008 + (xAB * C369009);
    const double C118377 = C366416 + (xCD * C366497);
    gz[189] += (1.5 * C68589) - (1.5 * C118377);
    const double C357959 = t[27];
    const double C367419 = t[456];
    const double C327057 = C357959 + (zCD * C367419);
    const double cnst7861 = 1.5 * C327057;
    const double C362704 = t[461];
    const double C367410 = t[1096];
    const double C225329 = C367410 + (zCD * C362704);
    const double cnst7863 = 1.5 * C225329;
    gy[164] += cnst7863 - cnst7861;
    gx[74] += cnst7863 - cnst7861;
    gz[29] += cnst7863 - cnst7861;
    const double C363691 = t[758];
    const double cnst7866 = C363691 + C358343;
    const double C357155 = (cnst7600 + cnst7866) + (yAB * C359725);
    const double C357140 = t[1026];
    gx[17] += 3 * (C357155 + (zCD * C357140));
    const double C357163 = t[1077];
    gx[25] += 3 * (C357155 + (yCD * C357163));
    const double C357185 = t[420];
    gx[18] += 3 * (C357155 + (xCD * C357185));
    const double C363619 = t[396];
    const double C364803 = t[373];
    const double C362161 = C363619 + (xAB * C364803);
    const double C376287 = t[459];
    const double C394285 = t[458];
    const double C400980 = t[715];
    const double C400981 = t[713];
    const double C377723 =
        ((C400980 - ((C376287 * C392222) * cnst2)) - C400981) -
        ((C394285 * C400824) * cnst19);
    const double C392419 = t[385];
    const double C376018 = ((4 * C392419) - ((C375961 * C392479) * cnst4)) -
                           ((C377723 * p) * cnst4);
    const double C372243 = t[392];
    const double cnst3326 = t[386];
    const double C372275 =
        (((1.5 * cnst3326) - ((C372243 * C392479) * cnst4)) + C392419) -
        ((C376018 * p) * cnst4);
    const double C392294 = C372275 * p;
    const double C358722 = t[394];
    const double C392254 = t[781];
    const double C358733 =
        ((C392254 - ((C358722 * C392479) * cnst4)) + cnst3326) -
        (C392294 * cnst4);
    const double cnst7896 = C358733 + C358730;
    const double C364812 = t[677];
    const double C210270 =
        ((cnst7896 - C358266) + (xAB * C364812)) + (yCD * C362161);
    const double C363583 = t[533];
    const double C364767 = t[464];
    const double C362136 = C363583 + (xAB * C364767);
    const double C362144 = t[1110];
    const double C207504 = C362144 + (yCD * C362136);
    gy[13] += (1.5 * C207504) - (1.5 * C210270);
    const double C359645 = t[424];
    const double C357091 = C358722 + (yAB * C359645);
    const double C357090 = t[1031];
    const double C225637 = C357090 + (xCD * C357091);
    const double C358678 = t[535];
    const double C359605 = t[521];
    const double C357066 = C358678 + (yAB * C359605);
    const double C358211 = t[528];
    const double C401177 = t[743];
    const double C358200 =
        (((C401177 * cnst4) - ((C358211 * C392478) * cnst4)) + cnst4115) -
        ((C371102 * p) * cnst4);
    const double C363574 =
        ((C392579 - ((C363583 * C392478) * cnst4)) + cnst3649) -
        (C392561 * cnst4);
    const double cnst7919 = C363574 + C358200;
    const double C359595 = t[772];
    const double C222871 =
        ((cnst7919 - C358664) + (yAB * C359595)) + (xCD * C357066);
    gx[27] += (1.5 * C222871) - (1.5 * C225637);
    const double cnst6265 = t[1004];
    const double C358697 = -cnst6265;
    const double C403212 = t[790];
    const double C358233 = -(((C358211 * C392480) + C403212) * cnst4);
    const double C363601 = t[793];
    const double cnst7926 = C363601 + C358233;
    const double C359625 = t[543];
    const double C357082 = (yAB * C359625) - (C358697 - cnst7926);
    gx[24] += 3 * (C357082 + (xCD * C357163));
    const double C386288 = t[317];
    const double cnst7929 = C386288 * cnst4;
    const double C368989 = t[352];
    const double C369147 = t[707];
    const double C368999 =
        (cnst7929 - ((C368989 * C392479) * cnst4)) - ((C369147 * p) * cnst4);
    const double cnst6471 = t[1054];
    const double C366692 = cnst6471 + (zAB * C368999);
    const double C148803 = C366692 + (xCD * C366758);
    const double C368541 = t[45];
    const double C392890 = t[500];
    const double C368551 = -(((C368541 * C392479) + C392890) * cnst4);
    const double C403209 = t[799];
    const double C358222 = -(((C358211 * C392479) + C403209) * cnst4);
    const double C368852 = t[803];
    const double cnst7945 = C368852 + C358222;
    const double C366266 = cnst7945 + (zAB * C368551);
    const double C99015 = C366266 + (xCD * C366332);
    gz[210] += (1.5 * C99015) - (1.5 * C148803);
    const double cnst6464 = t[1052];
    const double C359150 = -cnst6464;
    const double C360047 = t[541];
    const double C357642 = (zAB * C360047) - (C359150 - cnst7945);
    gx[165] += 3 * (C357642 + (xCD * C357708));
    const double C360077 = t[185];
    const double C357659 = C359186 + (zAB * C360077);
    const double C357658 = t[1073];
    const double C292021 = C357658 + (xCD * C357659);
    const double C359142 = t[548];
    const double C360037 = t[540];
    const double C357634 = C359142 + (zAB * C360037);
    const double C368834 = t[812];
    const double cnst7956 = C368834 + C358200;
    const double C360027 = t[780];
    const double C289255 =
        ((cnst7956 - C359128) + (zAB * C360027)) + (xCD * C357634);
    gx[177] += (1.5 * C289255) - (1.5 * C292021);
    const double C359297 = t[104];
    const double C356617 = cnst4580 + (xAB * C359297);
    const double C392671 = t[634];
    const double C359242 = -(((C359231 * C392479) + C392671) * cnst4);
    const double C356556 = cnst7532 + (xAB * C359242);
    gx[95] += (cnst4607 * (C356556 + (zCD * C356617))) -
              ((cnst4650 * C122373) + (cnst4650 * C72585));
    const double C364002 = t[570];
    const double C361381 = C364002 + (xAB * C364003);
    const double C363942 = t[577];
    const double C361333 = C363942 + (xAB * C363943);
    const double C119914 = C361333 + (zCD * C361381);
    const double C359732 = t[60];
    const double cnst5690 = t[850];
    const double C360955 = (C359732 + cnst5690) + (xAB * C363555);
    const double C359672 = t[99];
    const double cnst5693 = t[852];
    const double C360907 = (C359672 + cnst5693) + (xAB * C363495);
    const double C70126 = C360907 + (zCD * C360955);
    gy[191] += (1.5 * C70126) - (1.5 * C119914);
    const double C359296 = t[177];
    const double C359275 =
        -((((C359293 * be) + (C359297 * C392478)) + (C359296 * p)) * cnst4);
    const double C359585 = C360174 + cnst7289;
    const double C373998 = t[77];
    const double C403301 = t[597];
    const double cnst7993 =
        ((-(((C373998 * C392479) + C403301) * cnst4)) * be) +
        (C359585 * C392478);
    const double C373336 = t[90];
    const double cnst612 = t[219];
    const double cnst7994 =
        cnst7993 +
        ((-(((C373336 * C392479) + (cnst612 - C403301)) * cnst4)) * p);
    const double C356871 = (zAB * C359275) - (cnst7994 * cnst4);
    gx[122] += (cnst4607 * (C356871 + (zCD * C356856))) -
               ((cnst4650 * C150033) + (cnst4650 * C100245));
    const double cnst8001 = C373998 * be;
    const double C373353 = t[272];
    const double C392341 = t[91];
    const double C356879 =
        (zAB * C359286) -
        (((cnst8001 + (C373353 * C392478)) + C392341) * cnst4);
    gx[130] += (cnst4607 * (C356871 + (yCD * C356879))) -
               ((cnst4650 * C151877) + (cnst4650 * C102089));
    const double C356901 = C359585 + (zAB * C359297);
    gx[123] += (cnst4607 * (C356871 + (xCD * C356901))) -
               ((cnst4650 * C153721) + (cnst4650 * C103933));
    const double C369098 = t[503];
    const double C366474 = C369098 + (xAB * C369099);
    const double C369018 = t[17];
    const double C366424 = C369018 + (xAB * C369019);
    const double C116533 = C366424 + (yCD * C366474);
    const double C360144 = t[365];
    const double cnst5785 = t[878];
    const double C366048 = (C360144 + cnst5785) + (xAB * C368651);
    const double C360064 = t[399];
    const double cnst5788 = t[880];
    const double C365998 = (C360064 + cnst5788) + (xAB * C368571);
    const double C66745 = C365998 + (yCD * C366048);
    gz[181] += (1.5 * C66745) - (1.5 * C116533);
    const double C359414 = t[607];
    const double C356714 = C359414 + (yAB * C359264);
    const double C359423 = t[612];
    const double C356729 = C359423 + (yAB * C359275);
    gx[107] += (cnst4607 * (C356729 + (zCD * C356714))) -
               ((cnst4650 * C133437) + (cnst4650 * C83649));
    gx[115] += (cnst4607 * (C356729 + (yCD * C356737))) -
               ((cnst4650 * C135281) + (cnst4650 * C85493));
    const double C356759 = C359441 + (yAB * C359297);
    gx[108] += (cnst4607 * (C356729 + (xCD * C356759))) -
               ((cnst4650 * C137125) + (cnst4650 * C87337));
    const double C358468 = t[944];
    const double C355846 = C358468 + (yAB * C358314);
    const double C89181 = C355846 + (zCD * C355907);
    const double C359692 = t[116];
    const double cnst5922 = t[919];
    const double C356272 = (C359692 + cnst5922) + (yAB * C358778);
    const double C138969 = C356272 + (zCD * C356333);
    gx[200] += (1.5 * C89181) - (1.5 * C138969);
    const double C380432 = t[110];
    const double C392678 = t[154];
    const double C364451 = -(((C380432 * C392478) + C392678) * cnst4);
    const double C361949 = cnst4561 + (yAB * C364451);
    const double C364391 = -(((C364401 * C392478) + C392671) * cnst4);
    const double C361901 = cnst7539 + (yAB * C364391);
    gy[116] += (cnst4607 * (C361901 + (zCD * C361949))) -
               ((cnst4650 * C136510) + (cnst4650 * C86722));
    const double C363445 = t[581];
    const double C361016 = cnst7926 + (yAB * C363445);
    const double C84878 = C361016 + (xCD * C361097);
    const double C363893 = t[588];
    const double C361442 =
        (C358697 - (((C364031 * C392480) + C392640) * cnst4)) + (yAB * C363893);
    const double C134666 = C361442 + (xCD * C361523);
    gy[204] += (1.5 * C84878) - (1.5 * C134666);
    const double C383062 = t[366];
    const double C386998 = t[265];
    const double C380312 = C383062 + C386998;
    const double cnst2650 = t[243];
    const double C364431 = -(((C380312 * C392478) + cnst2650) * cnst4);
    const double cnst3518 = t[438];
    const double cnst4303 = t[562];
    const double C362068 = (zAB * C364431) - (cnst3518 - cnst4303);
    const double C364321 = t[321];
    const double C392662 = t[357];
    const double C364331 =
        -(((cnst7401 + (C364321 * C392479)) + C392662) * cnst4);
    const double C373785 = t[1005];
    const double cnst8083 = C373785 * be;
    const double C364623 = C360450 + cnst7694;
    const double C392682 = t[358];
    const double C362002 =
        (zAB * C364331) -
        (((cnst8083 + (C364623 * C392479)) + C392682) * cnst4);
    gy[120] += (cnst4607 * (C362002 + (xCD * C362068))) -
               ((cnst4650 * C148496) + (cnst4650 * C98708));
    const double C378946 = t[569];
    const double C383196 = t[965];
    const double C392595 = t[331];
    const double C379586 =
        (C392595 - (((C383196 * be) + (C378946 * C392479)) * cnst4)) -
        (((-(((C382552 * C392480) + C392795) * cnst4)) * p) * cnst4);
    const double C363992 = ((C364013 * cnst0) - ((C364012 * C392478) * cnst4)) -
                           ((C379586 * p) * cnst4);
    const double C364875 = t[755];
    const double C362367 = (C363992 + C359722) + (yAB * C364875);
    gy[17] += 3 * (C362367 + (zCD * C362352));
    const double C362375 = t[571];
    gy[25] += 3 * (C362367 + (yCD * C362375));
    const double C362397 = t[918];
    gy[18] += 3 * (C362367 + (xCD * C362397));
    const double cnst8116 = C387428 * cnst0;
    const double C377957 = t[113];
    const double C390111 = t[253];
    const double C393128 = t[492];
    const double C393088 =
        ((C393128 - (((C377957 * be) + (C390111 * C392480)) * cnst4)) -
         C393206) *
        p;
    const double cnst8126 =
        (C369721 * C392478) +
        (((cnst8116 - ((C387606 * C392479) * cnst4)) - (C393088 * cnst4)) * p);
    const double C369703 = -(cnst8126 * cnst4);
    const double cnst8128 = C369703 + C360570;
    const double C370807 = t[613];
    const double C368477 = cnst8128 + (zAB * C370807);
    const double C368462 = t[563];
    gz[77] += 3 * (C368477 + (zCD * C368462));
    gz[85] += 3 * (C368477 + (yCD * C368485));
    gz[78] += 3 * (C368477 + (xCD * C368507));
    const double C294479 = C368003 + (zCD * C367987);
    const double C291713 = C367978 + (zCD * C367962);
    gz[179] += (1.5 * C291713) - (1.5 * C294479);
    const double C378001 = t[98];
    const double C389604 = t[324];
    const double C393122 = t[477];
    const double C393069 =
        ((C393122 - (((C378001 * be) + (C389604 * C392480)) * cnst4)) -
         C393202) *
        p;
    const double C369556 =
        ((C369577 * cnst0) - ((C369576 * C392478) * cnst4)) -
        (((-(((C386108 * C392479) + C393069) * cnst4)) * p) * cnst4);
    const double C370407 = t[627];
    const double C368051 = (C369556 + C360154) + (zAB * C370407);
    const double C368036 = t[552];
    gz[167] += 3 * (C368051 + (zCD * C368036));
    gz[175] += 3 * (C368051 + (yCD * C368059));
    gz[168] += 3 * (C368051 + (xCD * C368081));
    const double C344267 = C368429 + (zCD * C368413);
    const double C341501 = C368404 + (zCD * C368388);
    gz[89] += (1.5 * C341501) - (1.5 * C344267);
    const double C358679 = C401177 + C364767;
    const double C392944 = t[40];
    const double C358701 = -(((C358679 * C392480) + C392944) * cnst4);
    const double cnst6650 = t[1094];
    const double C356372 = (zAB * C358701) + cnst6650;
    const double C150955 = C356372 + (xCD * C356453);
    const double C371123 = t[518];
    const double C371153 = t[524];
    const double C371157 = t[515];
    const double C392225 = t[290];
    const double cnst8171 =
        ((C371157 * cnst4) - (((C371153 * be) + (C371123 * C392478)) * cnst4)) +
        C392225;
    const double C374958 = t[762];
    const double C392382 = C374958 * cnst0;
    const double C371140 = t[516];
    const double C371106 =
        ((3 * C392225) - ((cnst4890 + (C371140 * C392478)) * cnst4)) -
        (C400747 * C392382);
    const double cnst8178 = C371106 * cnst4;
    const double C358215 = cnst8171 - (p * cnst8178);
    const double C392233 = t[779];
    const double C358237 = -(((C358215 * C392480) + C392233) * cnst4);
    const double C392251 = C358215 * cnst0;
    const double C373095 = t[79];
    const double C392329 = t[226];
    const double C392524 = t[292];
    const double cnst6156 = t[974];
    const double C392326 =
        ((C392329 - ((cnst6156 + (C373095 * C392478)) * cnst4)) - C392524) *
        cnst4;
    const double C375274 = t[283];
    const double C392523 = t[838];
    const double cnst2099 = t[80];
    const double cnst8196 =
        ((cnst2099 - ((cnst7332 + (C375274 * C392478)) * cnst4)) - C392523) *
        C392478;
    const double C400852 = t[766];
    const double C401097 = (C374958 - C400852) * cnst157;
    const double C394606 = t[764];
    const double C395314 = t[845];
    const double C401025 = t[757];
    const double C401026 = t[756];
    const double cnst8215 =
        ((C401025 - ((C394606 * C392222) * cnst2)) - C401026) -
        ((C395314 * C400824) * cnst19);
    const double C394590 = t[409];
    const double cnst5278 = t[763];
    const double C394887 = cnst8215 + ((3 * (C394590 - cnst5278)) * cnst157);
    const double C393501 = t[765];
    const double C394148 =
        -(((C393501 * C392230) * cnst2) + ((C394887 * C400827) * cnst19));
    const double C375377 = t[775];
    const double C377485 = C401097 - (((C375377 * C392230) * cnst2) +
                                      ((C394148 * C400827) * cnst19));
    const double C392539 = (C377485 * p) * cnst4;
    const double C375245 = t[837];
    const double C377646 = t[495];
    const double C392547 = t[938];
    const double cnst8226 =
        ((C392547 - (((C377646 * be) + (C375245 * C392478)) * cnst4)) -
         C392539) *
        p;
    const double C375705 = t[1090];
    const double C392416 = t[291];
    const double C371893 =
        ((C392326 - (((C375705 * be) + cnst8196) * cnst4)) + C392416) -
        (cnst8226 * cnst4);
    const double C358549 =
        (C392251 - ((C358531 * C392480) * cnst4)) - ((C371893 * p) * cnst4);
    const double C355946 = C358549 + (zAB * C358237);
    const double C101167 = C355946 + (xCD * C356027);
    gx[219] += (1.5 * C101167) - (1.5 * C150955);
    const double C360057 = t[550];
    const double C357366 = (C358549 + C360054) + (xAB * C360057);
    gx[144] += 3 * (C357366 + (xCD * C357447));
    const double C372122 = t[147];
    const double C392287 = t[231];
    const double C392522 = t[432];
    const double cnst4764 = t[661];
    const double C392284 =
        ((C392287 - ((cnst4764 + (C372122 * C392478)) * cnst4)) - C392522) *
        cnst4;
    const double C375157 = t[429];
    const double C392521 = t[868];
    const double cnst2421 = t[180];
    const double cnst8246 =
        ((cnst2421 - ((cnst7092 + (C375157 * C392478)) * cnst4)) - C392521) *
        C392478;
    const double cnst8261 =
        (-(((C393501 * C392226) * cnst2) + ((C394887 * C400826) * cnst19))) *
        C400826;
    const double C375319 = t[767];
    const double C392536 =
        ((C401097 - (((C375319 * C392226) * cnst2) + (cnst8261 * cnst19))) *
         p) *
        cnst4;
    const double C377542 = t[491];
    const double C392542 = t[1028];
    const double cnst8266 =
        ((C392542 - (((C377542 * be) + (C375128 * C392478)) * cnst4)) -
         C392536) *
        p;
    const double C375479 = t[744];
    const double C392405 = t[430];
    const double C371632 =
        ((C392284 - (((C375479 * be) + cnst8246) * cnst4)) + C392405) -
        (cnst8266 * cnst4);
    const double C358396 =
        (C392251 - ((C358387 * C392479) * cnst4)) - ((C371632 * p) * cnst4);
    const double C359615 = t[537];
    const double C356932 = (C358396 + C359612) + (xAB * C359615);
    gx[0] += 3 * (C356932 + (xCD * C356998));
    const double C361784 = (xAB * C364431) + C359414;
    const double C364330 = t[748];
    const double C361718 = C364330 + (xAB * C364331);
    gy[90] += (cnst4607 * (C361718 + (xCD * C361784))) -
              ((cnst4650 * C115304) + (cnst4650 * C65516));
    const double C363465 = C401358 + C359645;
    const double C392896 = t[510];
    const double C363485 = -(((C363465 * C392480) + C392896) * cnst4);
    const double cnst6435 = t[1043];
    const double C361183 = (zAB * C363485) + cnst6435;
    const double C105162 = C361183 + (yCD * C361261);
    const double C379363 = t[360];
    const double C392618 = t[221];
    const double cnst5694 = t[854];
    const double cnst8288 =
        ((C379363 * cnst4) - ((cnst5694 + (C379364 * C392479)) * cnst4)) +
        C392618;
    const double C383036 = t[666];
    const double C392764 = C383036 * cnst0;
    const double cnst2577 = t[214];
    const double C379365 =
        ((3 * C392618) - ((cnst2577 + (C379689 * C392479)) * cnst4)) -
        (C400747 * C392764);
    const double cnst8295 = C379365 * cnst4;
    const double C363913 = cnst8288 - (p * cnst8295);
    const double C392627 = t[685];
    const double C363933 = -(((C363913 * C392480) + C392627) * cnst4);
    const double C392622 = C363913 * cnst0;
    const double C380638 = t[120];
    const double C392660 = t[35];
    const double C392859 = t[225];
    const double cnst6227 = t[993];
    const double C392683 =
        ((C392660 - ((cnst6227 + (C380638 * C392479)) * cnst4)) - C392859) *
        cnst4;
    const double C383141 = t[201];
    const double C392862 = t[905];
    const double cnst2254 = t[121];
    const double cnst8313 =
        ((cnst2254 - ((cnst7297 + (C383141 * C392479)) * cnst4)) - C392862) *
        C392479;
    const double C400900 = t[670];
    const double C401126 = (C383036 - C400900) * cnst157;
    const double cnst8332 =
        ((C401027 - ((C397220 * C392226) * cnst2)) - C401028) -
        ((C397828 * C400826) * cnst19);
    const double C397148 = t[42];
    const double cnst3716 = t[473];
    const double C397498 = cnst8332 + ((3 * (C397148 - cnst3716)) * cnst157);
    const double C396324 = t[669];
    const double C396820 =
        -(((C396324 * C392230) * cnst2) + ((C397498 * C400827) * cnst19));
    const double C383428 = t[681];
    const double C384919 = C401126 - (((C383428 * C392230) * cnst2) +
                                      ((C396820 * C400827) * cnst19));
    const double C392879 = (C384919 * p) * cnst4;
    const double C383367 = t[904];
    const double C384987 = t[422];
    const double C392881 = t[924];
    const double cnst8343 =
        ((C392881 - (((C384987 * be) + (C383367 * C392479)) * cnst4)) -
         C392879) *
        p;
    const double C383525 = t[1039];
    const double C392768 = t[224];
    const double C380016 =
        ((C392683 - (((C383525 * be) + cnst8313) * cnst4)) + C392768) -
        (cnst8343 * cnst4);
    const double C364229 =
        (C392622 - ((C364211 * C392480) * cnst4)) - ((C380016 * p) * cnst4);
    const double C361609 = C364229 + (zAB * C363933);
    const double C154950 = C361609 + (yCD * C361687);
    gy[214] += (1.5 * C105162) - (1.5 * C154950);
    const double C365637 = t[417];
    const double C363171 = (C364229 + C360510) + (yAB * C365637);
    gy[64] += 3 * (C363171 + (yCD * C363249));
    const double cnst8370 =
        (-(((C396324 * C392222) * cnst2) + ((C397498 * C400824) * cnst19))) *
        C400824;
    const double C382994 = t[671];
    const double C392871 =
        ((C401126 - (((C382994 * C392222) * cnst2) + (cnst8370 * cnst19))) *
         p) *
        cnst4;
    const double C377690 = t[482];
    const double C392870 = t[1107];
    const double cnst8375 =
        ((C392870 - (((C377690 * be) + (C382552 * C392479)) * cnst4)) -
         C392871) *
        p;
    const double C382563 = t[688];
    const double C392588 = t[363];
    const double C392736 = t[362];
    const double C378812 =
        ((C392588 - (((C382563 * be) + (C378797 * C392479)) * cnst4)) +
         C392736) -
        (cnst8375 * cnst4);
    const double C363912 = t[675];
    const double C363902 =
        (C392622 - ((C363912 * C392478) * cnst4)) - ((C378812 * p) * cnst4);
    const double C359632 = t[691];
    const double C364794 = t[398];
    const double C362302 = (C363902 + C359632) + (yAB * C364794);
    gy[16] += 3 * (C362302 + (yCD * C362352));
    const double C387444 = t[54];
    const double C392988 = t[53];
    const double cnst8385 =
        ((C387444 * cnst4) - ((cnst2246 + (C387445 * C392480)) * cnst4)) +
        C392988;
    const double C390858 = t[980];
    const double C393112 = C390858 * cnst0;
    const double C377067 = t[73];
    const double C387446 =
        ((3 * C392988) - (((C377067 * be) + (C387884 * C392480)) * cnst4)) -
        (C400747 * C393112);
    const double cnst8393 = C387446 * cnst4;
    const double C369517 = cnst8385 - (p * cnst8393);
    const double C392998 = C369517 * cnst0;
    const double C400922 = t[984];
    const double C401143 = (C390858 - C400922) * cnst157;
    const double cnst8416 =
        ((C401029 - ((C399768 * C392230) * cnst2)) - C401030) -
        ((C400359 * C400827) * cnst19);
    const double cnst4247 = t[556];
    const double C400016 = cnst8416 + (3 * cnst4247);
    const double C398990 = t[983];
    const double C399412 =
        -(((C398990 * C392226) * cnst2) + ((C400016 * C400826) * cnst19));
    const double C391048 = t[997];
    const double C391990 = C401143 - (((C391048 * C392226) * cnst2) +
                                      ((C399412 * C400826) * cnst19));
    const double C393210 = (C391990 * p) * cnst4;
    const double C385145 = t[172];
    const double C393209 = t[1010];
    const double cnst8427 =
        ((C393209 - (((C385145 * be) + (C390541 * C392480)) * cnst4)) -
         C393210) *
        p;
    const double C390551 = t[610];
    const double C392980 = t[614];
    const double C393096 = t[271];
    const double C387087 =
        ((C392980 - (((C390551 * be) + (C387058 * C392480)) * cnst4)) +
         C393096) -
        (cnst8427 * cnst4);
    const double C369667 = t[1001];
    const double C369676 =
        (C392998 - ((C369667 * C392479) * cnst4)) - ((C387087 * p) * cnst4);
    const double C360540 = t[961];
    const double C370780 = t[144];
    const double C368446 = (C369676 + C360540) + (zAB * C370780);
    gz[80] += 3 * (C368446 + (zCD * C368507));
    const double cnst8451 =
        (-(((C398990 * C392222) * cnst2) + ((C400016 * C400824) * cnst19))) *
        C400824;
    const double C390816 = t[985];
    const double C393204 =
        ((C401143 - (((C390816 * C392222) * cnst2) + (cnst8451 * cnst19))) *
         p) *
        cnst4;
    const double C378016 = t[338];
    const double C393203 = t[1062];
    const double cnst8456 =
        ((C393203 - (((C378016 * be) + (C389808 * C392480)) * cnst4)) -
         C393204) *
        p;
    const double C383934 = t[643];
    const double C392938 = t[57];
    const double C393075 = t[56];
    const double C386137 =
        ((C392938 - (((C383934 * be) + (C386108 * C392480)) * cnst4)) +
         C393075) -
        (cnst8456 * cnst4);
    const double C369516 = t[989];
    const double C369506 =
        (C392998 - ((C369516 * C392478) * cnst4)) - ((C386137 * p) * cnst4);
    const double C360104 = t[646];
    const double C370362 = t[96];
    const double C368011 = (C369506 + C360104) + (zAB * C370362);
    gz[176] += 3 * (C368011 + (zCD * C368059));
    const double C363515 = t[886];
    const double C363808 = t[963];
    const double C361200 = C363808 + (zAB * C363515);
    const double C106084 = C361200 + (zCD * C361261);
    const double C400984 = t[173];
    const double C400985 = t[168];
    const double cnst8485 =
        ((C400984 - ((C383545 * C392226) * cnst2)) - C400985) -
        ((C396850 * C400826) * cnst19);
    const double C383968 = t[123];
    const double cnst2621 = t[232];
    const double cnst5853 = t[902];
    const double C383397 =
        (cnst5853 - ((C383367 * C392480) * cnst4)) -
        (((cnst8485 + ((C383968 - cnst2621) * cnst2)) * p) * cnst4);
    const double C379808 = t[906];
    const double C379838 =
        (((C379659 * cnst0) - ((C379808 * C392480) * cnst4)) + C392765) -
        ((C383397 * p) * cnst4);
    const double C392837 = (C379838 * p) * cnst4;
    const double C372939 = t[959];
    const double C392651 = t[1097];
    const double C364256 =
        (C392651 - (((C372939 * be) + (C364247 * C392479)) * cnst4)) - C392837;
    const double C363963 = t[909];
    const double C361626 = C364256 + (zAB * C363963);
    const double C155872 = C361626 + (zCD * C361687);
    gy[215] += (1.5 * C106084) - (1.5 * C155872);
    const double cnst8491 = C364256 + C360540;
    const double C365664 = t[236];
    const double C363188 = cnst8491 + (yAB * C365664);
    gy[65] += 3 * (C363188 + (zCD * C363249));
    const double C358756 = t[818];
    const double C359058 = t[647];
    const double C356405 = C359058 + (zAB * C358756);
    const double C152799 = C356405 + (zCD * C356453);
    const double C400976 = t[339];
    const double C400977 = t[336];
    const double cnst8517 =
        ((C400976 - ((C375767 * C392222) * cnst2)) - C400977) -
        ((C394179 * C400824) * cnst19);
    const double C376646 = t[83];
    const double cnst2886 = t[298];
    const double cnst5623 = t[835];
    const double C375304 =
        (cnst5623 - ((C375245 * C392480) * cnst4)) -
        (((cnst8517 + ((C376646 - cnst2886) * cnst2)) * p) * cnst4);
    const double C392386 = t[873];
    const double C371444 =
        ((C392396 - ((C371384 * C392480) * cnst4)) + C392386) -
        ((C375304 * p) * cnst4);
    const double C392487 = (C371444 * p) * cnst4;
    const double C371965 = t[644];
    const double C392277 = t[1114];
    const double C358594 =
        (C392277 - (((C371965 * be) + (C358603 * C392478)) * cnst4)) - C392487;
    const double C358292 = t[842];
    const double C355979 = C358594 + (zAB * C358292);
    const double C103011 = C355979 + (zCD * C356027);
    gx[221] += (1.5 * C103011) - (1.5 * C152799);
    const double cnst8523 = C358594 + C360104;
    const double C360107 = t[302];
    const double C357399 = cnst8523 + (xAB * C360107);
    gx[146] += 3 * (C357399 + (zCD * C357447));
    const double C359642 = t[257];
    const double cnst8526 = C363912 + C359642;
    const double C358887 = C359642 + cnst8526;
    const double C358712 = t[857];
    const double C356238 =
        (yAB * C358712) -
        (((cnst7776 + (C358887 * C392478)) + C392294) * cnst4);
    const double C132515 = C356238 + (yCD * C356288);
    const double C400974 = t[483];
    const double C400975 = t[481];
    const double cnst8555 =
        ((C400974 - ((C375514 * C392222) * cnst2)) - C400975) -
        ((C394118 * C400824) * cnst19);
    const double C375899 = t[384];
    const double cnst3541 = t[442];
    const double cnst5739 = t[866];
    const double C375172 =
        (cnst5739 - ((C375128 * C392479) * cnst4)) -
        (((cnst8555 + ((C375899 - cnst3541) * cnst2)) * p) * cnst4);
    const double C371262 = t[860];
    const double C371263 = t[869];
    const double C392385 = t[843];
    const double C371294 =
        (((C371262 * cnst0) - ((C371263 * C392479) * cnst4)) + C392385) -
        ((C375172 * p) * cnst4);
    const double C392483 = (C371294 * p) * cnst4;
    const double C371659 = t[689];
    const double C358414 =
        (C392254 - (((C371659 * be) + (C358423 * C392478)) * cnst4)) - C392483;
    const double C358248 = t[872];
    const double C355812 = C358414 + (yAB * C358248);
    const double C82727 = C355812 + (yCD * C355862);
    gx[196] += (1.5 * C82727) - (1.5 * C132515);
    const double cnst8561 = C358414 + C359632;
    const double C359635 = t[446];
    const double C356948 = cnst8561 + (xAB * C359635);
    gx[1] += 3 * (C356948 + (yCD * C356998));
    const double C360117 = t[158];
    const double C401530 = t[642];
    const double C368621 = C401530 + C360117;
    const double C392576 = t[160];
    const double C368631 = -(((C368621 * C392479) + C392576) * cnst4);
    const double C366316 = (zAB * C368631) + cnst7532;
    const double C106391 = C366316 + (zCD * C366377);
    const double C380492 = t[150];
    const double cnst8569 = C380492 * cnst4;
    const double C365655 = t[218];
    const double C369069 = C401530 + C365655;
    const double C360530 = t[162];
    const double cnst8573 = C364247 + C360530;
    const double C369219 = C360530 + cnst8573;
    const double C369079 =
        (cnst8569 - ((C369069 * C392479) * cnst4)) - ((C369219 * p) * cnst4);
    const double C364560 = t[932];
    const double cnst8577 = C364560 + C359238;
    const double C366742 = (zAB * C369079) + cnst8577;
    const double C156179 = C366742 + (zCD * C366803);
    gz[215] += (1.5 * C106391) - (1.5 * C156179);
    const double C358774 = t[1033];
    const double C368304 = (cnst8577 - C358774) + (yAB * C370780);
    const double C368365 = t[623];
    gz[65] += 3 * (C368304 + (zCD * C368365));
    const double C392303 = t[269];
    const double C369059 = -(((C369069 * C392478) + C392303) * cnst4);
    const double C366733 = (zAB * C369059) + cnst7539;
    const double C153413 = C366733 + (zCD * C366781);
    const double C373412 = t[262];
    const double cnst8588 = C373412 * cnst4;
    const double C360114 = t[207];
    const double cnst8592 = C358603 + C360114;
    const double C368620 = C360114 + cnst8592;
    const double C368611 =
        (cnst8588 - ((C368621 * C392478) * cnst4)) - ((C368620 * p) * cnst4);
    const double C359219 = t[940];
    const double cnst8596 = C359219 + C359216;
    const double C366307 = (zAB * C368611) + cnst8596;
    const double C103625 = C366307 + (zCD * C366355);
    gz[221] += (1.5 * C103625) - (1.5 * C153413);
    const double C358288 = t[1079];
    const double C367727 = (cnst8596 - C358288) + (xAB * C370362);
    const double C367775 = t[630];
    gz[146] += 3 * (C367727 + (zCD * C367775));
    const double cnst6147 = t[972];
    const double C366299 = (zAB * C368601) + cnst6147;
    const double C105469 = C366299 + (yCD * C366377);
    const double C369345 = t[1014];
    const double cnst8605 = C369345 + C358741;
    const double C366725 = cnst8605 + (zAB * C369049);
    const double C155257 = C366725 + (yCD * C366803);
    gz[214] += (1.5 * C105469) - (1.5 * C155257);
    const double C359205 = t[971];
    const double C363313 = (cnst8605 - C359205) + (zAB * C365637);
    gy[79] += 3 * (C363313 + (yCD * C363391));
    const double C369363 = t[142];
    const double C370771 = t[101];
    const double C368296 = C369363 + (yAB * C370771);
    const double C358763 = t[131];
    const double C403343 = t[960];
    const double cnst2244 = t[118];
    const double C358785 = (cnst2244 - ((C358763 * C392480) * cnst4)) - C403343;
    const double C378162 = t[76];
    const double C393968 = t[171];
    const double C404242 = t[128];
    const double C404281 = t[170];
    const double cnst56 = t[26];
    const double C392213 = (4 * C404281) - (((C378162 * C392230) * cnst2) +
                                            ((C393968 * C404242) * cnst56));
    const double C403303 = t[74];
    const double C391191 = ((4 * C403303) - ((C378162 * C392480) * cnst4)) -
                           ((C392213 * p) * cnst4);
    const double cnst4505 = t[609];
    const double C373907 =
        (((3 * cnst4505) - ((C373998 * C392480) * cnst4)) + C403303) -
        ((C391191 * p) * cnst4);
    const double cnst2075 = t[75];
    const double C359249 =
        (((C401530 * cnst4) - ((C359227 * C392480) * cnst4)) + cnst2075) -
        ((C373907 * p) * cnst4);
    const double C396497 = t[930];
    const double C397528 = t[927];
    const double C396950 = (4 * C401132) - (((C396497 * C392230) * cnst2) +
                                            ((C397528 * C400827) * cnst19));
    const double C395021 = t[169];
    const double C404285 = t[167];
    const double C394431 = (4 * C404285) - (((C393968 * C392230) * cnst2) +
                                            ((C395021 * C404242) * cnst56));
    const double C400989 = (C394431 * C400743) * cnst156;
    const double C400988 = C400821 * C392213;
    const double C383865 = t[163];
    const double C400751 = t[20];
    const double C400901 = t[183];
    const double C401124 = t[125];
    const double cnst8673 = ((4 * C401124) - (((C383865 * C392230) * cnst2) +
                                              (C400751 * C400901))) *
                            C392226;
    const double C385164 = ((C400988 - (cnst8673 * cnst2)) - C400989) -
                           ((C396950 * C400826) * cnst19);
    const double C384057 = t[136];
    const double C392782 = t[124];
    const double C384072 = ((4 * C392782) - ((C384057 * C392480) * cnst4)) -
                           ((C385164 * p) * cnst4);
    const double C380755 = t[137];
    const double cnst2277 = t[135];
    const double C380784 =
        (((1.5 * cnst2277) - ((C380755 * C392480) * cnst4)) + C392782) -
        ((C384072 * p) * cnst4);
    const double C392686 = C380784 * p;
    const double C364551 = t[139];
    const double C364569 =
        ((C392651 - ((C364551 * C392480) * cnst4)) + cnst2277) -
        (C392686 * cnst4);
    const double cnst8682 = C364569 + C359249;
    const double C370789 = t[1003];
    gz[68] += (cnst4607 *
               (((cnst8682 - C358785) + (yAB * C370789)) + (zCD * C368296))) -
              ((cnst4650 * C327671) + (cnst4650 * C324905));
    const double C368396 = t[568];
    const double C340579 = C368396 + (yCD * C368388);
    const double C392992 = t[555];
    const double C393011 = t[274];
    const double C393168 = t[1013];
    const double C369640 =
        ((C392992 - ((C369631 * C392479) * cnst4)) + C393011) - C393168;
    const double C360500 = t[783];
    const double cnst8695 = C369640 + C360500;
    const double C370744 = t[712];
    const double C343345 = (cnst8695 + (zAB * C370744)) + (yCD * C368413);
    gz[88] += (1.5 * C340579) - (1.5 * C343345);
    const double C358711 = t[1030];
    const double cnst8699 = C358711 + C358708;
    const double C358244 = t[1071];
    const double C362160 = (cnst8699 - C358244) + (xAB * C364794);
    const double C362210 = t[751];
    gy[1] += 3 * (C362160 + (yCD * C362210));
    const double C359209 =
        (cnst7724 - ((C359187 * C392480) * cnst4)) - ((C359495 * p) * cnst4);
    const double C356539 = cnst6147 + (xAB * C359209);
    gx[94] += (cnst4607 * (C356539 + (yCD * C356617))) -
              ((cnst4650 * C121451) + (cnst4650 * C71663));
    const double C362152 = t[794];
    const double C208426 = C362152 + (zCD * C362136);
    const double C211192 = C362177 + (zCD * C362161);
    gy[14] += (1.5 * C208426) - (1.5 * C211192);
    const double C387309 = t[246];
    const double C387325 = t[267];
    const double C369547 = -(((C387325 * C392478) + (C387309 * p)) * cnst4);
    const double C359260 = t[1048];
    const double C367184 =
        (C359260 - (((C387943 * C392478) + (C388046 * p)) * cnst4)) +
        (zAB * C369547);
    const double C392993 = t[255];
    const double C369467 = -(((C369477 * C392478) + C392993) * cnst4);
    const double C367134 =
        (C359172 - (((C369775 * C392478) + C392997) * cnst4)) + (zAB * C369467);
    gz[121] += (cnst4607 * (C367134 + (yCD * C367184))) -
               ((cnst4650 * C149725) + (cnst4650 * C99937));
    const double C365574 = t[792];
    const double C339350 = (C364470 + (zAB * C365574)) + (xCD * C363272);
    const double C342116 = C363296 + (xCD * C363297);
    gy[87] += (1.5 * C339350) - (1.5 * C342116);
    const double C368915 = t[94];
    const double C370371 = t[67];
    const double C367728 = C368915 + (xAB * C370371);
    gz[142] += (cnst4607 * (C367736 + (yCD * C367728))) -
               ((cnst4650 * C260365) + (cnst4650 * C257599));
    const double C361593 = C364211 + (zAB * C363913);
    const double C144808 = C361609 + (zCD * C361593);
    const double C361568 = C364175 + (zAB * C363873);
    const double C361584 = t[590];
    const double C142042 = C361584 + (zCD * C361568);
    const double C368699 = t[46];
    const double C361142 = C368699 + (zAB * C363425);
    const double C361158 = t[582];
    const double C92254 = C361158 + (zCD * C361142);
    const double cnst1414 = t[509];
    const double C361167 = (zAB * C363465) + cnst1414;
    const double C95020 = C361183 + (zCD * C361167);
    gy[224] += (((0.75 * C92254) - (0.75 * C95020)) - (0.75 * C142042)) +
               (0.75 * C144808);
    const double C367087 = C369721 + (yAB * C369577);
    const double C367009 = C369649 + (yAB * C369497);
    gz[109] += (cnst4607 * (C367009 + (yCD * C367087))) -
               ((cnst4650 * C138661) + (cnst4650 * C88873));
    const double C365273 = t[635];
    const double cnst6752 = t[1113];
    const double cnst8772 =
        cnst4607 * ((cnst6752 + (xAB * C365273)) + (zCD * C357826));
    const double cnst8775 = (cnst4650 * C211499) + (cnst4650 * C258214);
    gx[53] += cnst8772 - cnst8775;
    gz[8] += cnst8772 - cnst8775;
    gy[143] += cnst8772 - cnst8775;
    const double C363322 = C364551 + (zAB * C365655);
    const double C363330 = t[933];
    gy[82] += (cnst4607 * (C363330 + (yCD * C363322))) -
              ((cnst4650 * C343038) + (cnst4650 * C340272));
    const double cnst6283 = t[1007];
    const double C366700 = (zAB * C369009) + cnst6283;
    const double C151569 = C366700 + (xCD * C366781);
    const double C368861 = t[1066];
    const double cnst8787 = C368861 + C358233;
    const double C366274 = cnst8787 + (zAB * C368561);
    const double C101781 = C366274 + (xCD * C366355);
    gz[219] += (1.5 * C101781) - (1.5 * C151569);
    const double C359161 = t[1006];
    const double C357650 = (cnst8787 - C359161) + (zAB * C360057);
    gx[174] += 3 * (C357650 + (xCD * C357731));
    const double C358299 = t[72];
    const double C403340 = t[645];
    const double cnst2056 = t[69];
    const double C358321 = (cnst2056 - ((C358299 * C392480) * cnst4)) - C403340;
    const double C377161 = t[637];
    const double C394435 = t[636];
    const double C378077 =
        ((C400988 - ((C377161 * C392222) * cnst2)) - C400989) -
        ((C394435 * C400824) * cnst19);
    const double C376791 = t[89];
    const double C392443 = t[84];
    const double C376863 = ((4 * C392443) - ((C376791 * C392480) * cnst4)) -
                           ((C378077 * p) * cnst4);
    const double cnst4515 = t[611];
    const double C373397 =
        (((3 * cnst4515) - ((C373336 * C392480) * cnst4)) + C392443) -
        ((C376863 * p) * cnst4);
    const double C392344 = C373397 * p;
    const double C359230 = t[92];
    const double cnst2109 = t[85];
    const double C359252 =
        ((C392277 - ((C359230 * C392480) * cnst4)) + cnst2109) -
        (C392344 * cnst4);
    const double cnst8820 = C359252 + C359249;
    const double C370389 = t[991];
    gz[143] += (cnst4607 *
                (((cnst8820 - C358321) + (xAB * C370389)) + (zCD * C367728))) -
               ((cnst4650 * C261287) + (cnst4650 * C258521));
    const double C367986 = t[559];
    const double C292635 = C367986 + (xCD * C367987);
    const double C392984 = t[566];
    const double C392985 = t[308];
    const double C393152 = t[1065];
    const double C369426 =
        ((C392984 - ((C369436 * C392478) * cnst4)) + C392985) - C393152;
    const double C360024 = t[791];
    const double cnst8833 = C369426 + C360024;
    const double C370290 = t[796];
    const double C289869 = (cnst8833 + (zAB * C370290)) + (xCD * C367962);
    gz[177] += (1.5 * C289869) - (1.5 * C292635);
    gz[66] += (cnst4607 * (C368295 + (xCD * C368296))) -
              ((cnst4650 * C325827) + (cnst4650 * C323061));
    const double C366923 = C369566 + (xAB * C369567);
    const double C366842 = C369456 + (xAB * C369457);
    gz[99] += (cnst4607 * (C366842 + (xCD * C366923))) -
              ((cnst4650 * C118377) + (cnst4650 * C68589));
    const double C362754 = t[660];
    const double cnst6630 = t[1089];
    const double cnst8849 =
        cnst4607 * ((cnst6630 + (yAB * C365273)) + (zCD * C362754));
    const double cnst8852 = (cnst4650 * C327057) + (cnst4650 * C225329);
    gy[158] += cnst8849 - cnst8852;
    gz[23] += cnst8849 - cnst8852;
    gx[68] += cnst8849 - cnst8852;
    const double C363592 = t[1109];
    const double cnst8855 = C363592 + C358222;
    const double C358686 = t[1053];
    const double C357074 = (cnst8855 - C358686) + (yAB * C359615);
    gx[15] += 3 * (C357074 + (xCD * C357140));
    const double C363655 = t[335];
    const double C364839 = t[197];
    const double C362186 = C363655 + (xAB * C364839);
    const double C362194 = t[1035];
    gy[7] += (cnst4607 * (C362194 + (yCD * C362186))) -
             ((cnst4650 * C210270) + (cnst4650 * C207504));
    const double C358766 = t[156];
    const double C359685 = t[153];
    const double C357116 = C358766 + (yAB * C359685);
    const double C357115 = t[1081];
    gx[21] += (cnst4607 * (C357115 + (xCD * C357116))) -
              ((cnst4650 * C225637) + (cnst4650 * C222871));
    const double C357107 = t[653];
    const double C227481 = C357107 + (zCD * C357091);
    const double C224715 = C357082 + (zCD * C357066);
    gx[29] += (1.5 * C224715) - (1.5 * C227481);
    const double C392990 = t[329];
    const double C369447 = -(((C369437 * C392479) + C392990) * cnst4);
    const double C367118 =
        (C359150 - (((C369739 * C392479) + C393010) * cnst4)) + (zAB * C369447);
    gz[120] += (cnst4607 * (C367118 + (xCD * C367184))) -
               ((cnst4650 * C148803) + (cnst4650 * C99015));
    const double C360087 = t[784];
    const double C292943 = (C359197 + (zAB * C360087)) + (yCD * C357659);
    const double C290177 = C357642 + (yCD * C357634);
    gx[178] += (1.5 * C290177) - (1.5 * C292943);
    const double C357684 = C359230 + (zAB * C360117);
    const double C357683 = t[941];
    gx[171] += (cnst4607 * (C357683 + (xCD * C357684))) -
               ((cnst4650 * C292021) + (cnst4650 * C289255));
    const double C361807 = C364450 + (xAB * C364451);
    const double C361759 = C364390 + (xAB * C364391);
    gy[101] += (cnst4607 * (C361759 + (zCD * C361807))) -
               ((cnst4650 * C119914) + (cnst4650 * C70126));
    const double C366489 = (xAB * C369109) + C359103;
    const double C117455 = C366489 + (zCD * C366474);
    const double C366063 = (C360154 + cnst6870) + (xAB * C368661);
    const double C67667 = C366063 + (zCD * C366048);
    gz[182] += (1.5 * C67667) - (1.5 * C117455);
    const double C119299 = C366489 + (yCD * C366497);
    const double C69511 = C366063 + (yCD * C366071);
    gz[190] += (1.5 * C69511) - (1.5 * C119299);
    const double C366519 = t[722];
    const double C121143 = C366489 + (xCD * C366519);
    const double C366093 = t[731];
    const double C71355 = C366063 + (xCD * C366093);
    gz[183] += (1.5 * C71355) - (1.5 * C121143);
    const double C369546 = t[551];
    const double C366900 = C369546 + (xAB * C369547);
    const double C369466 = t[558];
    const double C366850 = C369466 + (xAB * C369467);
    gz[91] += (cnst4607 * (C366850 + (yCD * C366900))) -
              ((cnst4650 * C116533) + (cnst4650 * C66745));
    const double C361373 = C363992 + (xAB * C363993);
    const double C117148 = C361373 + (zCD * C361358);
    const double C360947 = (C359722 + cnst6977) + (xAB * C363545);
    const double C67360 = C360947 + (zCD * C360932);
    gy[182] += (1.5 * C67360) - (1.5 * C117148);
    const double C118992 = C361373 + (yCD * C361381);
    const double C69204 = C360947 + (yCD * C360955);
    gy[190] += (1.5 * C69204) - (1.5 * C118992);
    const double C361403 = t[901];
    const double C120836 = C361373 + (xCD * C361403);
    const double C360977 = t[885];
    const double C71048 = C360947 + (xCD * C360977);
    gy[183] += (1.5 * C71048) - (1.5 * C120836);
    const double C356698 = C359396 + (yAB * C359242);
    gx[110] += (cnst4607 * (C356698 + (zCD * C356759))) -
               ((cnst4650 * C138969) + (cnst4650 * C89181));
    const double C366190 = C368798 + (yAB * C368651);
    const double C366205 = (yAB * C368661) + C363835;
    const double C84263 = C366205 + (zCD * C366190);
    const double C366616 = (yAB * C369099) - (cnst3518 - cnst7079);
    const double C366631 = (yAB * C369109) - (cnst6598 - cnst7082);
    const double C134051 = C366631 + (zCD * C366616);
    gz[197] += (1.5 * C84263) - (1.5 * C134051);
    const double C366213 = t[696];
    const double C86107 = C366205 + (yCD * C366213);
    const double C366639 = t[702];
    const double C135895 = C366631 + (yCD * C366639);
    gz[205] += (1.5 * C86107) - (1.5 * C135895);
    const double C87951 = C366205 + (xCD * C366235);
    const double C137739 = C366631 + (xCD * C366661);
    gz[198] += (1.5 * C87951) - (1.5 * C137739);
    const double C392229 = t[771];
    const double C358226 = -(((C358215 * C392479) + C392229) * cnst4);
    const double C355796 = C358396 + (yAB * C358226);
    const double C81805 = C355796 + (xCD * C355862);
    const double C378255 = t[437];
    const double cnst8969 = C378255 * cnst4;
    const double cnst8973 = C363872 + C359602;
    const double C358851 = C359602 + cnst8973;
    const double C358690 =
        (cnst8969 - ((C358679 * C392479) * cnst4)) - ((C358851 * p) * cnst4);
    const double C356222 = (C359612 + cnst7148) + (yAB * C358690);
    const double C131593 = C356222 + (xCD * C356288);
    gx[195] += (1.5 * C81805) - (1.5 * C131593);
    const double C364341 =
        (cnst7929 - ((C364321 * C392480) * cnst4)) - ((C364623 * p) * cnst4);
    const double C361868 = cnst6283 + (yAB * C364341);
    gy[114] += (cnst4607 * (C361868 + (xCD * C361949))) -
               ((cnst4650 * C134666) + (cnst4650 * C84878));
    const double C366124 = C368708 + (yAB * C368551);
    const double C82419 = C366124 + (xCD * C366190);
    const double C366550 = (C360460 + cnst7195) + (yAB * C368999);
    const double C132207 = C366550 + (xCD * C366616);
    gz[195] += (1.5 * C82419) - (1.5 * C132207);
    const double C356823 = (C360094 + cnst7292) + (zAB * C359209);
    const double C104855 = t[955];
    const double C154643 = t[949];
    gx[124] += (cnst4607 * (C356823 + (yCD * C356901))) -
               ((cnst4650 * C154643) + (cnst4650 * C104855));
    const double cnst2810 = t[278];
    const double C362091 = (zAB * C364451) - (cnst2810 - cnst7438);
    const double C362010 = (C360470 + cnst7441) + (zAB * C364341);
    const double C101474 = t[583];
    const double C151262 = t[591];
    gy[129] += (cnst4607 * (C362010 + (xCD * C362091))) -
               ((cnst4650 * C151262) + (cnst4650 * C101474));
    const double cnst3037 = t[316];
    const double cnst6675 = t[1104];
    const double C356230 = (yAB * C358701) - (cnst3037 - cnst6675);
    const double C134359 = C356230 + (xCD * C356311);
    const double C377288 = t[59];
    const double C392401 = t[828];
    const double C392440 = t[82];
    const double C374280 =
        (C392440 - (((C377288 * be) + (C375421 * C392478)) * cnst4)) -
        (C392401 * cnst4);
    const double C375495 = t[314];
    const double cnst1196 = t[441];
    const double cnst1222 = t[452];
    const double cnst9027 = ((cnst1196 - cnst1222) -
                             (((C375495 * be) + (C374280 * C392478)) * cnst4)) +
                            C392406;
    const double C392460 =
        (-(((C375377 * C392226) * cnst2) + ((C394148 * C400826) * cnst19))) * p;
    const double C375406 = t[827];
    const double C377557 = t[313];
    const double C375499 =
        ((3 * C392406) - (((C377557 * be) + (C375406 * C392478)) * cnst4)) -
        (C392460 * cnst4);
    const double C392253 = (cnst9027 - ((C375499 * p) * cnst4)) * p;
    const double C358405 = -(((C358387 * C392480) + C392253) * cnst4);
    const double C355804 = C358405 + (yAB * C358237);
    const double C84571 = C355804 + (xCD * C355885);
    gx[204] += (1.5 * C84571) - (1.5 * C134359);
    const double C359622 = t[1100];
    const double cnst9047 = C358405 + C359622;
    const double C356940 = cnst9047 + (xAB * C359625);
    gx[9] += 3 * (C356940 + (xCD * C357021));
    const double C368998 = t[44];
    const double C356364 = (zAB * C358690) + C368998;
    const double C148189 = C356364 + (xCD * C356430);
    const double C358540 = -(((C358531 * C392479) + C392253) * cnst4);
    const double C355938 = C358540 + (zAB * C358226);
    const double C98401 = C355938 + (xCD * C356004);
    gx[210] += (1.5 * C98401) - (1.5 * C148189);
    const double C360044 = t[1056];
    const double cnst9059 = C358540 + C360044;
    const double C357358 = cnst9059 + (xAB * C360047);
    gx[135] += 3 * (C357358 + (xCD * C357424));
    const double C356169 = (xAB * C358822) + cnst6565;
    const double C356121 = (xAB * C358756) + cnst6577;
    const double C119607 = C356121 + (zCD * C356169);
    const double C392399 = t[776];
    const double C371537 = -(((C374958 * C392480) + C392399) * cnst4);
    const double C392268 = t[296];
    const double C358357 =
        ((3 * C392268) - (((C371533 * be) + (C371383 * C392478)) * cnst4)) -
        ((C371537 * p) * cnst4);
    const double C358354 = t[934];
    const double C355743 = (C358357 + C358354) + (xAB * C358358);
    const double C371353 =
        (C392382 - ((C371537 * C392480) * cnst4)) -
        ((((C392382 - ((C375377 * C392480) * cnst4)) - C392539) * p) * cnst4);
    const double C392262 = t[943];
    const double cnst5810 = t[888];
    const double C358291 =
        ((3 * C392262) - ((cnst5810 + (C358302 * C392478)) * cnst4)) -
        ((C371353 * p) * cnst4);
    const double C355695 = (C358291 + C358288) + (xAB * C358292);
    const double C69819 = C355695 + (zCD * C355743);
    gx[191] += (1.5 * C69819) - (1.5 * C119607);
    const double C385268 = t[33];
    const double cnst9097 = C385268 * cnst4;
    const double C359143 = C401177 + C370299;
    const double C359459 = C360034 + cnst7820;
    const double C359165 =
        (cnst9097 - ((C359143 * C392480) * cnst4)) - ((C359459 * p) * cnst4);
    const double C356798 = (C360054 + cnst7388) + (zAB * C359165);
    gx[129] += (cnst4607 * (C356798 + (xCD * C356879))) -
               ((cnst4650 * C150955) + (cnst4650 * C101167));
    const double cnst5058 = t[736];
    const double C357375 = cnst5058 + (xAB * C360077);
    const double C357391 = t[957];
    const double C260673 = C357391 + (zCD * C357375);
    const double C357350 = cnst7850 + (xAB * C360037);
    const double C257907 = C357366 + (zCD * C357350);
    gx[149] += (1.5 * C257907) - (1.5 * C260673);
    const double cnst3422 = t[413];
    const double C366709 = cnst3422 + (zAB * C369029);
    const double C143271 = C366708 + (xCD * C366709);
    const double cnst3857 = t[490];
    const double C366684 = cnst3857 + (zAB * C368989);
    const double C393158 = t[41];
    const double cnst3186 = t[351];
    const double C368979 = (cnst3186 - ((C368989 * C392478) * cnst4)) - C393158;
    const double C140505 = (cnst7845 + (zAB * C368979)) + (xCD * C366684);
    const double cnst3785 = t[480];
    const double C366283 = cnst3785 + (zAB * C368581);
    const double C93483 = C366282 + (xCD * C366283);
    const double cnst4219 = t[547];
    const double C366258 = cnst4219 + (zAB * C368541);
    const double cnst1691 = t[32];
    const double C368531 =
        ((cnst9097 - ((C368541 * C392478) * cnst4)) + cnst1691) -
        ((C368540 * p) * cnst4);
    const double C90717 = (cnst7956 + (zAB * C368531)) + (xCD * C366258);
    gz[222] += (((0.75 * C90717) - (0.75 * C93483)) - (0.75 * C140505)) +
               (0.75 * C143271);
    const double C369028 = t[2];
    const double C366425 = C369028 + (xAB * C369029);
    const double C366441 = t[725];
    const double C111923 = C366441 + (zCD * C366425);
    const double cnst1709 = t[34];
    const double C366400 = cnst1709 + (xAB * C368989);
    const double C109157 = C366416 + (zCD * C366400);
    const double C365999 = C368580 + (xAB * C368581);
    const double C366015 = t[738];
    const double C62135 = C366015 + (zCD * C365999);
    const double C365974 = C368540 + (xAB * C368541);
    const double C59369 = C365990 + (zCD * C365974);
    gz[194] += (((0.75 * C59369) - (0.75 * C62135)) - (0.75 * C109157)) +
               (0.75 * C111923);
    const double cnst6356 = t[1025];
    const double C356146 = (xAB * C358800) + cnst6356;
    const double C356096 = cnst8699 + (xAB * C358712);
    const double C115919 = C356096 + (yCD * C356146);
    const double C392397 = t[768];
    const double C371474 = -(((C374958 * C392479) + C392397) * cnst4);
    const double C371470 = t[734];
    const double cnst3528 = t[439];
    const double C358335 =
        ((3 * cnst3528) - (((C371470 * be) + (C371262 * C392478)) * cnst4)) -
        ((C371474 * p) * cnst4);
    const double C358332 = t[1024];
    const double C355720 = (C358335 + C358332) + (xAB * C358336);
    const double C371232 =
        (C392382 - ((C371474 * C392479) * cnst4)) -
        ((((C392382 - ((C375319 * C392479) * cnst4)) - C392536) * p) * cnst4);
    const double C392256 = t[953];
    const double cnst5057 = t[735];
    const double C358247 =
        ((3 * C392256) - ((cnst5057 + (C358258 * C392478)) * cnst4)) -
        ((C371232 * p) * cnst4);
    const double C355670 = (C358247 + C358244) + (xAB * C358248);
    const double C66131 = C355670 + (yCD * C355720);
    gx[181] += (1.5 * C66131) - (1.5 * C115919);
    const double cnst9190 = C358423 + C359642;
    const double C356949 = cnst9190 + (xAB * C359645);
    const double C392257 = t[434];
    const double C392491 = t[1029];
    const double C358432 =
        ((C392256 - ((C358423 * C392479) * cnst4)) + C392257) - C392491;
    const double C359652 = t[741];
    const double cnst9197 = C358432 + C359652;
    const double C359655 = t[782];
    const double C209963 = (cnst9197 + (xAB * C359655)) + (yCD * C356949);
    const double C356924 = cnst7482 + (xAB * C359605);
    const double C207197 = C356932 + (yCD * C356924);
    gx[13] += (1.5 * C207197) - (1.5 * C209963);
    const double C381393 = t[400];
    const double C383078 = t[259];
    const double cnst9210 =
        ((C381393 * cnst4) - (((C383078 * be) + (C380089 * C392479)) * cnst4)) +
        C392751;
    const double C392801 =
        (-(((C383428 * C392222) * cnst2) + ((C396820 * C400824) * cnst19))) * p;
    const double C377853 = t[258];
    const double C383083 =
        ((3 * C392751) - (((C377853 * be) + (C383216 * C392479)) * cnst4)) -
        (C392801 * cnst4);
    const double C392626 = (cnst9210 - ((C383083 * p) * cnst4)) * p;
    const double C363932 = -(((C363912 * C392480) + C392626) * cnst4);
    const double cnst9227 = C363932 + C359662;
    const double C362319 = cnst9227 + (yAB * C364821);
    gy[19] += 3 * (C362319 + (yCD * C362397));
    const double C392830 = t[468];
    const double cnst4420 = t[586];
    const double C363863 = (cnst4420 - ((C363873 * C392478) * cnst4)) - C392830;
    const double C392620 = t[1102];
    const double cnst3692 = t[471];
    const double C364166 =
        (cnst3692 - ((C364175 * C392478) * cnst4)) - (C392620 * cnst4);
    const double C140198 = (C364166 + (zAB * C363863)) + (xCD * C361568);
    const double C372290 = t[328];
    const double cnst9238 = C372290 * cnst4;
    const double C363464 = C359642 + cnst9190;
    const double C363455 =
        (cnst9238 - ((C363465 * C392478) * cnst4)) - ((C363464 * p) * cnst4);
    const double C368726 = t[31];
    const double C361166 = (zAB * C363455) + C368726;
    const double C93176 = C361166 + (xCD * C361167);
    const double cnst1181 = t[436];
    const double C363415 =
        ((cnst8969 - ((C363425 * C392478) * cnst4)) + cnst1181) -
        ((C363424 * p) * cnst4);
    const double C368690 = t[504];
    const double C90410 = (C368690 + (zAB * C363415)) + (xCD * C361142);
    const double C392623 = t[676];
    const double C363903 = -(((C363913 * C392478) + C392623) * cnst4);
    const double C364202 = -(((C364211 * C392478) + C392626) * cnst4);
    const double C361592 = C364202 + (zAB * C363903);
    const double C142964 = C361592 + (xCD * C361593);
    gy[222] += (((0.75 * C90410) - (0.75 * C93176)) - (0.75 * C140198)) +
               (0.75 * C142964);
    const double C99630 = C361166 + (yCD * C361216);
    const double C149418 = C361592 + (yCD * C361642);
    gy[211] += (1.5 * C99630) - (1.5 * C149418);
    const double C360480 = t[1016];
    const double cnst9272 = C364202 + C360480;
    const double C363154 = cnst9272 + (yAB * C365610);
    gy[61] += 3 * (C363154 + (yCD * C363204));
    const double C361119 = (yAB * C363565) + cnst5164;
    const double C361058 = (yAB * C363515) + cnst6398;
    const double C89488 = C361058 + (zCD * C361119);
    const double C392767 = t[682];
    const double C379896 = -(((C383036 * C392480) + C392767) * cnst4);
    const double C392636 = t[220];
    const double cnst5560 = t[815];
    const double C364157 =
        ((3 * C392636) - ((cnst5560 + (C379659 * C392479)) * cnst4)) -
        ((C379896 * p) * cnst4);
    const double C361545 = (C364157 + C358829) + (yAB * C364013);
    const double C379823 =
        (C392764 - ((C379896 * C392480) * cnst4)) -
        ((((C392764 - ((C383428 * C392480) * cnst4)) - C392879) * p) * cnst4);
    const double C392628 = t[574];
    const double cnst5575 = t[819];
    const double C364112 =
        ((3 * C392628) - ((cnst5575 + (C364103 * C392479)) * cnst4)) -
        ((C379823 * p) * cnst4);
    const double C361484 = (C364112 + C358774) + (yAB * C363963);
    const double C139276 = C361484 + (zCD * C361545);
    gy[200] += (1.5 * C89488) - (1.5 * C139276);
    const double C380433 = t[164];
    const double C392685 = t[138];
    const double C362113 =
        (zAB * C364461) -
        (((cnst8001 + (C380433 * C392479)) + C392685) * cnst4);
    const double C386408 = t[506];
    const double cnst9314 = C386408 * cnst4;
    const double C364361 = C401358 + C370735;
    const double C364659 = C360490 + cnst7703;
    const double C364381 =
        (cnst9314 - ((C364361 * C392480) * cnst4)) - ((C364659 * p) * cnst4);
    const double C362035 = (C360510 + cnst7327) + (zAB * C364381);
    gy[124] += (cnst4607 * (C362035 + (yCD * C362113))) -
               ((cnst4650 * C154950) + (cnst4650 * C105162));
    const double cnst4930 = t[706];
    const double C363130 = cnst4930 + (yAB * C365583);
    const double C363146 = t[594];
    const double C324598 = C363146 + (zCD * C363130);
    const double C363155 = cnst7777 + (yAB * C365619);
    const double C327364 = C363171 + (zCD * C363155);
    gy[74] += (1.5 * C324598) - (1.5 * C327364);
    const double C361074 = cnst6356 + (yAB * C363535);
    const double C361008 = cnst8855 + (yAB * C363435);
    const double C82112 = C361008 + (xCD * C361074);
    const double C358796 = t[1049];
    const double C392624 = t[674];
    const double C361500 =
        (C358796 - (((C379365 * C392478) + C392624) * cnst4)) + (yAB * C363983);
    const double C392753 = t[672];
    const double cnst9352 =
        C392764 -
        (((-(((C383036 * C392478) + C392753) * cnst4)) * C392478) * cnst4);
    const double C379705 =
        cnst9352 -
        ((((C392764 - ((C382994 * C392478) * cnst4)) - C392871) * p) * cnst4);
    const double C392614 = t[589];
    const double cnst4929 = t[705];
    const double C364040 =
        ((3 * C392614) - ((cnst4929 + (C364031 * C392479)) * cnst4)) -
        ((C379705 * p) * cnst4);
    const double C361434 = (C364040 + C358686) + (yAB * C363883);
    const double C131900 = C361434 + (xCD * C361500);
    gy[195] += (1.5 * C82112) - (1.5 * C131900);
    const double C362278 = cnst8973 + (yAB * C364767);
    const double C392615 = t[465];
    const double C392817 = t[1108];
    const double C363862 =
        ((C392614 - ((C363872 * C392478) * cnst4)) + C392615) - C392817;
    const double C359592 = t[800];
    const double cnst9369 = C363862 + C359592;
    const double C364758 = t[787];
    const double C223178 = (cnst9369 + (yAB * C364758)) + (xCD * C362278);
    const double C362303 = cnst8526 + (yAB * C364803);
    const double C225944 = C362302 + (xCD * C362303);
    gy[27] += (1.5 * C223178) - (1.5 * C225944);
    const double cnst9394 =
        (-(((C391048 * C392222) * cnst2) + ((C399412 * C400824) * cnst19))) * p;
    const double C378118 = t[208];
    const double C393101 = t[1017];
    const double C390873 =
        ((3 * C393101) - (((C378118 * be) + (C390945 * C392480)) * cnst4)) -
        (cnst9394 * cnst4);
    const double C393106 = C390873 * p;
    const double C384083 = t[209];
    const double C393032 = t[615];
    const double C387461 =
        ((C393032 - (((C384083 * be) + (C387606 * C392480)) * cnst4)) +
         C393101) -
        (C393106 * cnst4);
    const double C393001 = C387461 * p;
    const double C369526 = -(((C369516 * C392479) + C393001) * cnst4);
    const double cnst9399 = C369526 + C360124;
    const double C368020 = cnst9399 + (zAB * C370380);
    gz[170] += 3 * (C368020 + (zCD * C368081));
    const double C369658 = -(((C369667 * C392478) + C393001) * cnst4);
    const double cnst9405 = C369658 + C360520;
    const double C368437 = cnst9405 + (zAB * C370762);
    gz[86] += 3 * (C368437 + (zCD * C368485));
    const double C392812 = t[397];
    const double cnst5040 = t[732];
    const double C363475 =
        (cnst7015 - ((cnst5040 + (C363465 * C392479)) * cnst4)) - C392812;
    const double cnst4069 = t[507];
    const double C94098 = (cnst4069 + (zAB * C363475)) + (yCD * C361167);
    const double C91332 = C361150 + (yCD * C361142);
    const double C141120 = C361576 + (yCD * C361568);
    const double C379395 = t[372];
    const double cnst3279 = t[371];
    const double cnst5027 = t[723];
    const double cnst9425 =
        ((C379395 * cnst4) - ((cnst5027 + (C363913 * C392479)) * cnst4)) +
        cnst3279;
    const double C400959 = t[389];
    const double C400960 = t[388];
    const double cnst9444 =
        ((C400959 - ((C383036 * C392226) * cnst2)) - C400960) -
        (C400749 * C400900);
    const double C383320 = cnst9444 + (4 * C401123);
    const double C379749 =
        ((4 * C392639) - (((C377808 * be) + (C383036 * C392479)) * cnst4)) -
        ((C383320 * p) * cnst4);
    const double C364067 =
        (((3 * cnst7088) - ((cnst6906 + (C379365 * C392479)) * cnst4)) +
         C392639) -
        ((C379749 * p) * cnst4);
    const double C363923 = cnst9425 - ((C364067 * p) * cnst4);
    const double cnst9452 = C379986 * cnst4;
    const double C379987 = t[683];
    const double C383347 = t[650];
    const double cnst9464 =
        ((1.5 * cnst9452) - (((C383347 * be) + (C379987 * C392479)) * cnst4)) +
        C392765;
    const double C401013 = t[1012];
    const double C401014 = t[1011];
    const double cnst9478 =
        ((C401013 - ((C396324 * C392226) * cnst2)) - C401014) -
        ((C397498 * C400826) * cnst19);
    const double C396805 = cnst9478 + (4 * C401130);
    const double cnst9484 =
        (-(((C383320 * C392230) * cnst2) + ((C396805 * C400827) * cnst19))) * p;
    const double C384899 = t[648];
    const double C383352 =
        ((2 * cnst5853) - (((C384899 * be) + (C383428 * C392479)) * cnst4)) -
        (cnst9484 * cnst4);
    const double C392641 = (cnst9464 - ((C383352 * p) * cnst4)) * p;
    const double C392648 = t[407];
    const double cnst6286 = t[1009];
    const double C364220 =
        ((C392648 - ((cnst6286 + (C364211 * C392479)) * cnst4)) + cnst9452) -
        (C392641 * cnst4);
    const double C143886 = (C364220 + (zAB * C363923)) + (yCD * C361593);
    gy[223] += (((0.75 * C91332) - (0.75 * C94098)) - (0.75 * C141120)) +
               (0.75 * C143886);
    const double cnst9492 = C373907 * be;
    const double cnst9493 = C369667 + C360530;
    const double C364695 = C360530 + cnst9493;
    const double C362052 =
        (zAB * C364411) -
        (((cnst9492 + (C364695 * C392479)) + C392686) * cnst4);
    gy[125] += (cnst4607 * (C362052 + (zCD * C362113))) -
               ((cnst4650 * C155872) + (cnst4650 * C106084));
    const double cnst9504 = C369516 + C360114;
    const double C359531 = C360114 + cnst9504;
    const double C356831 =
        (zAB * C359220) -
        (((cnst9492 + (C359531 * C392478)) + C392344) * cnst4);
    gx[131] += (cnst4607 * (C356831 + (zCD * C356879))) -
               ((cnst4650 * C152799) + (cnst4650 * C103011));
    const double C359342 = t[692];
    const double C356664 = C359342 + (yAB * C359176);
    gx[106] += (cnst4607 * (C356664 + (yCD * C356714))) -
               ((cnst4650 * C132515) + (cnst4650 * C82727));
    const double C366165 = C363790 + (yAB * C368611);
    const double C87029 = C366165 + (zCD * C366213);
    const double C366591 = (yAB * C369059) - (cnst2855 - cnst7526);
    const double C136817 = C366591 + (zCD * C366639);
    gz[206] += (1.5 * C87029) - (1.5 * C136817);
    const double C323983 = t[720];
    const double C326749 = t[718];
    gz[67] += (cnst4607 * (C368304 + (yCD * C368296))) -
              ((cnst4650 * C326749) + (cnst4650 * C323983));
    const double C256677 = t[813];
    const double C259443 = t[806];
    gz[141] += (cnst4607 * (C367727 + (xCD * C367728))) -
               ((cnst4650 * C259443) + (cnst4650 * C256677));
    const double C366458 = C359076 + (xAB * C369079);
    const double C122987 = C366458 + (zCD * C366519);
    const double C366032 = (xAB * C368631) - (cnst2566 - cnst7579);
    const double C73199 = C366032 + (zCD * C366093);
    gz[185] += (1.5 * C73199) - (1.5 * C122987);
    const double C361325 = C363932 + (xAB * C363933);
    const double C121758 = C361325 + (yCD * C361403);
    const double C360899 = (xAB * C363485) - (cnst2739 - cnst7688);
    const double C71970 = C360899 + (yCD * C360977);
    gy[184] += (1.5 * C71970) - (1.5 * C121758);
    const double C393013 = t[1000];
    const double C369865 = -(((C387446 * C392479) + C393013) * cnst4);
    const double C367229 = (C369865 + C359293) + (zAB * C369577);
    const double C393111 = t[998];
    const double cnst9567 =
        C393112 -
        (((-(((C390858 * C392479) + C393111) * cnst4)) * C392479) * cnst4);
    const double C387973 =
        cnst9567 -
        ((((C393112 - ((C391048 * C392479) * cnst4)) - C393210) * p) * cnst4);
    const double C369793 =
        ((3 * C392992) - ((cnst6895 + (C369775 * C392480)) * cnst4)) -
        ((C387973 * p) * cnst4);
    const double C367151 = (C369793 + C359205) + (zAB * C369497);
    gz[124] += (cnst4607 * (C367151 + (yCD * C367229))) -
               ((cnst4650 * C155257) + (cnst4650 * C105469));
    const double C363288 = t[359];
    const double C341194 = C363288 + (zCD * C363272);
    const double C343960 = C363313 + (zCD * C363297);
    gy[89] += (1.5 * C341194) - (1.5 * C343960);
    const double C368438 = cnst9493 + (zAB * C370771);
    gz[82] += (cnst4607 * (C368446 + (yCD * C368438))) -
              ((cnst4650 * C343345) + (cnst4650 * C340579));
    const double C206582 = (C363574 + (xAB * C364758)) + (xCD * C362136);
    const double C209348 = C362160 + (xCD * C362161);
    gy[12] += (1.5 * C206582) - (1.5 * C209348);
    const double C392506 = t[174];
    const double cnst2350 = t[155];
    const double C358788 = (cnst2350 - ((C358766 * C392480) * cnst4)) - C392506;
    const double cnst9600 = C358788 + C358785;
    const double C364857 = t[1087];
    gy[8] += (cnst4607 *
              (((cnst9600 - C358321) + (xAB * C364857)) + (zCD * C362186))) -
             ((cnst4650 * C211192) + (cnst4650 * C208426));
    const double C363321 = t[605];
    gy[81] += (cnst4607 * (C363321 + (xCD * C363322))) -
              ((cnst4650 * C342116) + (cnst4650 * C339350));
    const double C366567 = C369183 + (yAB * C369029);
    const double C128519 = C366583 + (zCD * C366567);
    const double C366542 = C369147 + (yAB * C368989);
    const double C366558 = t[708];
    const double C125753 = C366558 + (zCD * C366542);
    const double C366116 = C368699 + (yAB * C368541);
    const double C366132 = t[699];
    const double C75965 = C366132 + (zCD * C366116);
    const double C366141 = cnst1414 + (yAB * C368581);
    const double C78731 = C366157 + (zCD * C366141);
    gz[209] += (((0.75 * C75965) - (0.75 * C78731)) - (0.75 * C125753)) +
               (0.75 * C128519);
    const double C359282 = t[620];
    const double C393000 = t[988];
    const double C367207 =
        (C359282 - (((C387446 * C392478) + C393000) * cnst4)) + (zAB * C369567);
    const double C393105 = t[986];
    const double cnst9641 =
        C393112 -
        (((-(((C390858 * C392478) + C393105) * cnst4)) * C392478) * cnst4);
    const double C387914 =
        cnst9641 -
        ((((C393112 - ((C390816 * C392478) * cnst4)) - C393204) * p) * cnst4);
    const double C369757 =
        ((3 * C392984) - ((cnst8083 + (C369739 * C392480)) * cnst4)) -
        ((C387914 * p) * cnst4);
    const double C367126 = (C369757 + C359161) + (zAB * C369457);
    gz[129] += (cnst4607 * (C367126 + (xCD * C367207))) -
               ((cnst4650 * C151569) + (cnst4650 * C101781));
    const double C357675 = t[192];
    const double C293865 = C357675 + (zCD * C357659);
    const double C291099 = C357650 + (zCD * C357634);
    gx[179] += (1.5 * C291099) - (1.5 * C293865);
    const double C368012 = cnst9504 + (zAB * C370371);
    gz[171] += (cnst4607 * (C368011 + (xCD * C368012))) -
               ((cnst4650 * C292635) + (cnst4650 * C289869));
    const double C226559 = (C358733 + (yAB * C359655)) + (yCD * C357091);
    const double C223793 = C357074 + (yCD * C357066);
    gx[28] += (1.5 * C223793) - (1.5 * C226559);
    const double C359705 = t[1111];
    gx[23] += (cnst4607 * ((C358788 + (yAB * C359705)) + (zCD * C357116))) -
              ((cnst4650 * C227481) + (cnst4650 * C224715));
    const double cnst1403 = t[505];
    const double C369039 =
        ((cnst9314 - ((C369029 * C392479) * cnst4)) + cnst1403) -
        ((C369183 * p) * cnst4);
    const double C144193 = (cnst7806 + (zAB * C369039)) + (yCD * C366709);
    const double C141427 = C366692 + (yCD * C366684);
    const double C393140 = t[511];
    const double C368591 = (cnst2434 - ((C368581 * C392479) * cnst4)) - C393140;
    const double C94405 = (cnst7758 + (zAB * C368591)) + (yCD * C366283);
    const double C91639 = C366266 + (yCD * C366258);
    gz[223] += (((0.75 * C91639) - (0.75 * C94405)) - (0.75 * C141427)) +
               (0.75 * C144193);
    const double C357692 = t[600];
    gx[172] += (cnst4607 * (C357692 + (yCD * C357684))) -
               ((cnst4650 * C292943) + (cnst4650 * C290177));
    const double C369557 = -(((C369577 * C392478) + (C369576 * p)) * cnst4);
    const double C366915 = C369556 + (xAB * C369557);
    gz[92] += (cnst4607 * (C366915 + (zCD * C366900))) -
              ((cnst4650 * C117455) + (cnst4650 * C67667));
    gz[100] += (cnst4607 * (C366915 + (yCD * C366923))) -
               ((cnst4650 * C119299) + (cnst4650 * C69511));
    gz[93] += (cnst4607 * (C366915 + (xCD * C366945))) -
              ((cnst4650 * C121143) + (cnst4650 * C71355));
    const double C364441 = -(((C364461 * C392478) + (C364460 * p)) * cnst4);
    const double C361799 = (xAB * C364441) + C359423;
    gy[92] += (cnst4607 * (C361799 + (zCD * C361784))) -
              ((cnst4650 * C117148) + (cnst4650 * C67360));
    gy[100] += (cnst4607 * (C361799 + (yCD * C361807))) -
               ((cnst4650 * C118992) + (cnst4650 * C69204));
    gy[93] += (cnst4607 * (C361799 + (xCD * C361829))) -
              ((cnst4650 * C120836) + (cnst4650 * C71048));
    const double C369694 = t[561];
    const double C367042 = C369694 + (yAB * C369547);
    const double C367057 = C369703 + (yAB * C369557);
    gz[107] += (cnst4607 * (C367057 + (zCD * C367042))) -
               ((cnst4650 * C134051) + (cnst4650 * C84263));
    gz[115] += (cnst4607 * (C367057 + (yCD * C367065))) -
               ((cnst4650 * C135895) + (cnst4650 * C86107));
    gz[108] += (cnst4607 * (C367057 + (xCD * C367087))) -
               ((cnst4650 * C137739) + (cnst4650 * C87951));
    const double C392658 = t[448];
    const double C359154 = -(((C359143 * C392479) + C392658) * cnst4);
    const double C356648 = (yAB * C359154) + C364330;
    gx[105] += (cnst4607 * (C356648 + (xCD * C356714))) -
               ((cnst4650 * C131593) + (cnst4650 * C81805));
    const double C369604 = t[567];
    const double C366976 = C369604 + (yAB * C369447);
    gz[105] += (cnst4607 * (C366976 + (xCD * C367042))) -
               ((cnst4650 * C132207) + (cnst4650 * C82419));
    const double C362083 = (zAB * C364441) - (cnst6598 - cnst8128);
    gy[122] += (cnst4607 * (C362083 + (zCD * C362068))) -
               ((cnst4650 * C150340) + (cnst4650 * C100552));
    gy[130] += (cnst4607 * (C362083 + (yCD * C362091))) -
               ((cnst4650 * C152184) + (cnst4650 * C102396));
    gy[123] += (cnst4607 * (C362083 + (xCD * C362113))) -
               ((cnst4650 * C154028) + (cnst4650 * C104240));
    const double C364340 = t[476];
    const double C356656 = (yAB * C359165) + C364340;
    gx[114] += (cnst4607 * (C356656 + (xCD * C356737))) -
               ((cnst4650 * C134359) + (cnst4650 * C84571));
    const double C210885 = C356965 + (zCD * C356949);
    const double C208119 = C356940 + (zCD * C356924);
    gx[14] += (1.5 * C208119) - (1.5 * C210885);
    const double cnst3686 = t[470];
    const double cnst6505 = t[1059];
    const double C356790 = (zAB * C359154) - (cnst3686 - cnst6505);
    gx[120] += (cnst4607 * (C356790 + (xCD * C356856))) -
               ((cnst4650 * C148189) + (cnst4650 * C98401));
    const double C358567 = t[455];
    const double cnst3558 = t[451];
    const double C358576 =
        (cnst3558 - ((C358567 * C392479) * cnst4)) - (C392259 * cnst4);
    const double cnst9812 = C358576 + C360084;
    const double C259751 = (cnst9812 + (xAB * C360087)) + (yCD * C357375);
    const double C256985 = C357358 + (yCD * C357350);
    gx[148] += (1.5 * C256985) - (1.5 * C259751);
    const double C356595 = (xAB * C359286) + cnst5979;
    const double C356547 = cnst8596 + (xAB * C359220);
    gx[101] += (cnst4607 * (C356547 + (zCD * C356595))) -
               ((cnst4650 * C119607) + (cnst4650 * C69819));
    const double C358723 = t[25];
    const double C356381 = C369028 + (zAB * C358723);
    const double C356397 = t[948];
    const double C144501 = C356397 + (zCD * C356381);
    const double C356356 = (zAB * C358679) + cnst1709;
    const double C141735 = C356372 + (zCD * C356356);
    const double C358259 = t[865];
    const double C355955 = C358567 + (zAB * C358259);
    const double C355971 = t[954];
    const double C94713 = C355971 + (zCD * C355955);
    const double C355930 = C358531 + (zAB * C358215);
    const double C91947 = C355946 + (zCD * C355930);
    gx[224] += (((0.75 * C91947) - (0.75 * C94713)) - (0.75 * C141735)) +
               (0.75 * C144501);
    const double C357400 = cnst8592 + (xAB * C360117);
    const double C392279 = t[294];
    const double C392501 = t[939];
    const double C358621 =
        ((C392262 - ((C358603 * C392480) * cnst4)) + C392279) - C392501;
    const double C360134 = t[1088];
    const double cnst9844 = C358621 + C360134;
    const double C360137 = t[1116];
    gx[143] += (cnst4607 * ((cnst9844 + (xAB * C360137)) + (zCD * C357400))) -
               ((cnst4650 * C260673) + (cnst4650 * C257907));
    const double C356572 = (xAB * C359264) + cnst6536;
    const double C356522 = (xAB * C359176) + cnst6548;
    gx[91] += (cnst4607 * (C356522 + (yCD * C356572))) -
              ((cnst4650 * C115919) + (cnst4650 * C66131));
    const double cnst5811 = t[889];
    const double C356974 = cnst5811 + (xAB * C359685);
    const double C356982 = t[945];
    gx[7] += (cnst4607 * (C356982 + (yCD * C356974))) -
             ((cnst4650 * C209963) + (cnst4650 * C207197));
    const double C361089 = cnst7866 + (yAB * C363545);
    const double C83956 = C361089 + (zCD * C361074);
    const double C379643 = t[898];
    const double C383408 = t[616];
    const double C379867 =
        ((3 * cnst7494) - (((C383408 * be) + (C379643 * C392479)) * cnst4)) -
        (((-(((C382994 * C392480) + C392801) * cnst4)) * p) * cnst4);
    const double C361515 =
        (C358807 - (((C364157 * C392478) + (C379867 * p)) * cnst4)) +
        (yAB * C363993);
    const double C133744 = C361515 + (zCD * C361500);
    gy[197] += (1.5 * C83956) - (1.5 * C133744);
    const double C85800 = C361089 + (yCD * C361097);
    const double C135588 = C361515 + (yCD * C361523);
    gy[205] += (1.5 * C85800) - (1.5 * C135588);
    const double C87644 = C361089 + (xCD * C361119);
    const double C137432 = C361515 + (xCD * C361545);
    gy[198] += (1.5 * C87644) - (1.5 * C137432);
    const double C362294 = t[1105];
    const double C225022 = C362294 + (zCD * C362278);
    const double C227788 = C362319 + (zCD * C362303);
    gy[29] += (1.5 * C225022) - (1.5 * C227788);
    const double C392337 = t[343];
    const double C364351 = -(((C364361 * C392478) + C392337) * cnst4);
    const double cnst3552 = t[450];
    const double cnst6347 = t[1022];
    const double C362018 = (zAB * C364351) - (cnst3552 - cnst6347);
    gy[121] += (cnst4607 * (C362018 + (yCD * C362068))) -
               ((cnst4650 * C149418) + (cnst4650 * C99630));
    const double cnst9908 = C364166 + C360440;
    const double C322754 = (cnst9908 + (yAB * C365574)) + (xCD * C363130);
    const double C325520 = C363154 + (xCD * C363155);
    gy[72] += (1.5 * C322754) - (1.5 * C325520);
    const double C361971 = (yAB * C364461) + cnst5924;
    const double C361910 = cnst8577 + (yAB * C364411);
    gy[110] += (cnst4607 * (C361910 + (zCD * C361971))) -
               ((cnst4650 * C139276) + (cnst4650 * C89488));
    const double C363180 = cnst8573 + (yAB * C365655);
    const double C392652 = t[228];
    const double C392842 = t[931];
    const double C364265 =
        ((C392628 - ((C364247 * C392480) * cnst4)) + C392652) - C392842;
    const double C360550 = t[1112];
    const double cnst9926 = C364265 + C360550;
    const double C365673 = t[1099];
    gy[68] += (cnst4607 * ((cnst9926 + (yAB * C365673)) + (zCD * C363180))) -
              ((cnst4650 * C327364) + (cnst4650 * C324598));
    const double C361926 = (yAB * C364431) + cnst6458;
    const double C361860 = (yAB * C364331) + cnst6471;
    gy[105] += (cnst4607 * (C361860 + (xCD * C361926))) -
               ((cnst4650 * C131900) + (cnst4650 * C82112));
    const double cnst5576 = t[820];
    const double C362328 = cnst5576 + (yAB * C364839);
    const double C362327 = t[578];
    gy[21] += (cnst4607 * (C362327 + (xCD * C362328))) -
              ((cnst4650 * C225944) + (cnst4650 * C223178));
    gz[172] += (cnst4607 * (C368020 + (yCD * C368012))) -
               ((cnst4650 * C293557) + (cnst4650 * C290791));
    gz[81] += (cnst4607 * (C368437 + (xCD * C368438))) -
              ((cnst4650 * C342423) + (cnst4650 * C339657));
    const double C387429 = t[987];
    const double cnst9964 = (C369865 * C392478) +
                            ((-(((C387429 * C392479) + C393106) * cnst4)) * p);
    const double C367199 = (C359271 - (cnst9964 * cnst4)) + (zAB * C369557);
    gz[122] += (cnst4607 * (C367199 + (zCD * C367184))) -
               ((cnst4650 * C150647) + (cnst4650 * C100859));
    gz[130] += (cnst4607 * (C367199 + (yCD * C367207))) -
               ((cnst4650 * C152491) + (cnst4650 * C102703));
    gz[123] += (cnst4607 * (C367199 + (xCD * C367229))) -
               ((cnst4650 * C154335) + (cnst4650 * C104547));
    const double C356080 = (xAB * C358690) + cnst8855;
    const double C114997 = C356080 + (xCD * C356146);
    const double C392224 = t[517];
    const double cnst4107 = t[519];
    const double cnst9989 =
        ((1.5 * cnst4107) - (((C371135 * be) + (C371106 * C392478)) * cnst4)) +
        C392224;
    const double C400948 = t[530];
    const double C400949 = t[529];
    const double cnst10002 =
        ((C400948 - ((C374958 * C392222) * cnst2)) - C400949) -
        (C400745 * C400852);
    const double C401093 = t[836];
    const double C375021 = cnst10002 + (4 * C401093);
    const double C371141 =
        ((4 * C392224) - (((C375017 * be) + (C374958 * C392478)) * cnst4)) -
        ((C375021 * p) * cnst4);
    const double C358214 = cnst9989 - ((C371141 * p) * cnst4);
    const double C371599 = t[761];
    const double cnst10008 = C371599 * cnst4;
    const double C371617 = t[769];
    const double C375048 = t[798];
    const double cnst10015 =
        ((1.5 * cnst10008) - (((C375048 * be) + (C371617 * C392478)) * cnst4)) +
        C392385;
    const double C401008 = t[1064];
    const double C401009 = t[1063];
    const double cnst10029 =
        ((C401008 - ((C393501 * C392222) * cnst2)) - C401009) -
        ((C394887 * C400824) * cnst19);
    const double C401105 = t[844];
    const double C394059 = cnst10029 + (4 * C401105);
    const double cnst10035 =
        (-(((C375021 * C392226) * cnst2) + ((C394059 * C400826) * cnst19))) * p;
    const double C377405 = t[797];
    const double C375053 =
        ((2 * cnst5739) - (((C377405 * be) + (C375319 * C392478)) * cnst4)) -
        (cnst10035 * cnst4);
    const double C392228 = (cnst10015 - ((C375053 * p) * cnst4)) * p;
    const double C355654 =
        (C358222 - (((C358214 * C392479) + C392228) * cnst4)) + (xAB * C358226);
    const double C65209 = C355654 + (xCD * C355720);
    gx[180] += (1.5 * C65209) - (1.5 * C114997);
    const double C209041 = C356948 + (xCD * C356949);
    const double C392248 = t[522];
    const double cnst6678 = t[1106];
    const double C358378 =
        ((C392248 - ((cnst6678 + (C358387 * C392478)) * cnst4)) + cnst10008) -
        (C392228 * cnst4);
    const double cnst10053 = C358378 + C359592;
    const double C206275 = (cnst10053 + (xAB * C359595)) + (xCD * C356924);
    gx[12] += (1.5 * C206275) - (1.5 * C209041);
    const double C356088 = (xAB * C358701) + cnst7926;
    const double C117763 = C356088 + (xCD * C356169);
    const double C371846 = t[774];
    const double cnst10061 = C371846 * cnst4;
    const double C371864 = t[777];
    const double C375065 = t[789];
    const double cnst10068 =
        ((1.5 * cnst10061) - (((C375065 * be) + (C371864 * C392478)) * cnst4)) +
        C392386;
    const double cnst10080 =
        (-(((C375021 * C392230) * cnst2) + ((C394059 * C400827) * cnst19))) * p;
    const double C377421 = t[788];
    const double C375070 =
        ((2 * cnst5623) - (((C377421 * be) + (C375377 * C392478)) * cnst4)) -
        (cnst10080 * cnst4);
    const double C392232 = (cnst10068 - ((C375070 * p) * cnst4)) * p;
    const double C355662 =
        (C358233 - (((C358214 * C392480) + C392232) * cnst4)) + (xAB * C358237);
    const double C67975 = C355662 + (xCD * C355743);
    gx[189] += (1.5 * C67975) - (1.5 * C117763);
    const double C357374 = t[881];
    const double C258829 = C357374 + (xCD * C357375);
    const double C392270 = t[546];
    const double cnst6508 = t[1061];
    const double C358522 =
        ((C392270 - ((cnst6508 + (C358531 * C392478)) * cnst4)) + cnst10061) -
        (C392232 * cnst4);
    const double cnst10098 = C358522 + C360024;
    const double C256063 = (cnst10098 + (xAB * C360027)) + (xCD * C357350);
    gx[147] += (1.5 * C256063) - (1.5 * C258829);
    const double C361024 = (yAB * C363455) + cnst8699;
    const double C83034 = C361024 + (yCD * C361074);
    const double C379348 = t[673];
    const double C383047 = t[655];
    const double cnst10112 =
        ((1.5 * cnst7089) - (((C383047 * be) + (C379348 * C392479)) * cnst4)) +
        C392750;
    const double cnst10124 =
        (-(((C383320 * C392222) * cnst2) + ((C396805 * C400824) * cnst19))) * p;
    const double C377823 = t[654];
    const double C383052 =
        ((2 * cnst7119) - (((C377823 * be) + (C382994 * C392479)) * cnst4)) -
        (cnst10124 * cnst4);
    const double C392625 = (cnst10112 - ((C383052 * p) * cnst4)) * p;
    const double C361450 =
        (C358708 - (((C364067 * C392478) + C392625) * cnst4)) + (yAB * C363903);
    const double C132822 = C361450 + (yCD * C361500);
    gy[196] += (1.5 * C83034) - (1.5 * C132822);
    const double C224100 = C362286 + (yCD * C362278);
    const double C392585 = t[374];
    const double cnst6359 = t[1027];
    const double C363922 =
        ((C392585 - ((cnst6359 + (C363912 * C392479)) * cnst4)) + cnst7089) -
        (C392625 * cnst4);
    const double cnst10142 = C363922 + C359652;
    const double C226866 = (cnst10142 + (yAB * C364812)) + (yCD * C362303);
    gy[28] += (1.5 * C224100) - (1.5 * C226866);
    const double C361426 = (C364031 + C358675) + (yAB * C363873);
    const double C125446 = C361442 + (zCD * C361426);
    const double cnst3341 = t[395];
    const double C361025 = (yAB * C363465) + cnst3341;
    const double C361041 = (yAB * C363485) + cnst7718;
    const double C78424 = C361041 + (zCD * C361025);
    const double cnst4149 = t[534];
    const double C361000 = cnst4149 + (yAB * C363425);
    const double C75658 = C361016 + (zCD * C361000);
    const double C361451 = (C364067 + C358719) + (yAB * C363913);
    const double C361467 =
        (C358741 - (((C364067 * C392480) + C392641) * cnst4)) + (yAB * C363933);
    const double C128212 = C361467 + (zCD * C361451);
    gy[209] += (((0.75 * C75658) - (0.75 * C78424)) - (0.75 * C125446)) +
               (0.75 * C128212);
    const double C88566 = C361041 + (yCD * C361119);
    const double C138354 = C361467 + (yCD * C361545);
    gy[199] += (1.5 * C88566) - (1.5 * C138354);
    const double C323676 = C363138 + (yCD * C363130);
    const double cnst10174 = C364220 + C360500;
    const double C326442 = (cnst10174 + (yAB * C365628)) + (yCD * C363155);
    gy[73] += (1.5 * C323676) - (1.5 * C326442);
    const double C392999 = t[990];
    const double C369507 = -(((C369517 * C392478) + C392999) * cnst4);
    const double C400967 = t[88];
    const double C400968 = t[86];
    const double cnst10202 =
        ((C400967 - ((C390858 * C392230) * cnst2)) - C400968) -
        (C400751 * C400922);
    const double C391181 = cnst10202 + (4 * C401140);
    const double C388002 =
        ((4 * C393015) - (((C378162 * be) + (C390858 * C392480)) * cnst4)) -
        ((C391181 * p) * cnst4);
    const double C369811 =
        (((3 * C393005) - ((cnst8001 + (C387446 * C392480)) * cnst4)) +
         C393015) -
        ((C388002 * p) * cnst4);
    const double C384231 = t[602];
    const double cnst10214 =
        ((3 * cnst8116) - (((C384231 * be) + (C387429 * C392480)) * cnst4)) +
        C393102;
    const double C401015 = t[929];
    const double C401016 = t[928];
    const double cnst10228 =
        ((C401015 - ((C398990 * C392230) * cnst2)) - C401016) -
        ((C400016 * C400827) * cnst19);
    const double C399441 = cnst10228 + (4 * C401148);
    const double cnst10234 =
        (-(((C391181 * C392222) * cnst2) + ((C399441 * C400824) * cnst19))) * p;
    const double C378177 = t[601];
    const double C390888 =
        ((2 * cnst7359) - (((C378177 * be) + (C390816 * C392480)) * cnst4)) -
        (cnst10234 * cnst4);
    const double C393003 = (cnst10214 - ((C390888 * p) * cnst4)) * p;
    const double C367159 =
        (C359216 - (((C369811 * C392478) + C393003) * cnst4)) + (zAB * C369507);
    gz[131] += (cnst4607 * (C367159 + (zCD * C367207))) -
               ((cnst4650 * C153413) + (cnst4650 * C103625));
    const double C392936 = t[68];
    const double cnst5982 = t[937];
    const double C369536 =
        ((C392936 - ((cnst5982 + (C369516 * C392480)) * cnst4)) + cnst7329) -
        (C393003 * cnst4);
    const double cnst10253 = C369536 + C360134;
    gz[173] += (cnst4607 * ((cnst10253 + (zAB * C370389)) + (zCD * C368012))) -
               ((cnst4650 * C294479) + (cnst4650 * C291713));
    const double C393002 = t[1002];
    const double C369527 = -(((C369517 * C392479) + C393002) * cnst4);
    const double C387768 = t[999];
    const double C391058 = t[596];
    const double cnst10270 =
        ((1.5 * cnst7294) - (((C391058 * be) + (C387768 * C392480)) * cnst4)) +
        C393110;
    const double cnst10282 =
        (-(((C391181 * C392226) * cnst2) + ((C399441 * C400826) * cnst19))) * p;
    const double C385217 = t[595];
    const double C391064 =
        ((2 * cnst7234) - (((C385217 * be) + (C391048 * C392480)) * cnst4)) -
        (cnst10282 * cnst4);
    const double C393014 = (cnst10270 - ((C391064 * p) * cnst4)) * p;
    const double C367168 =
        (C359238 - (((C369811 * C392479) + C393014) * cnst4)) + (zAB * C369527);
    gz[125] += (cnst4607 * (C367168 + (zCD * C367229))) -
               ((cnst4650 * C156179) + (cnst4650 * C106391));
    const double C392979 = t[129];
    const double cnst5927 = t[923];
    const double C369685 =
        ((C392979 - ((cnst5927 + (C369667 * C392480)) * cnst4)) + cnst7294) -
        (C393014 * cnst4);
    const double cnst10301 = C369685 + C360550;
    gz[83] += (cnst4607 * ((cnst10301 + (zAB * C370789)) + (zCD * C368438))) -
              ((cnst4650 * C344267) + (cnst4650 * C341501));
    const double cnst6102 = t[962];
    const double C366174 = (yAB * C368631) + cnst6102;
    const double C89795 = C366174 + (zCD * C366235);
    const double C366600 = (C360540 + cnst8491) + (yAB * C369079);
    const double C139583 = C366600 + (zCD * C366661);
    gz[200] += (1.5 * C89795) - (1.5 * C139583);
    const double C366449 = (xAB * C369059) + C359058;
    const double C120221 = C366449 + (zCD * C366497);
    const double C366023 = (C360104 + cnst8523) + (xAB * C368611);
    const double C70433 = C366023 + (zCD * C366071);
    gz[191] += (1.5 * C70433) - (1.5 * C120221);
    const double C361308 = C363902 + (xAB * C363903);
    const double C116226 = C361308 + (yCD * C361358);
    const double C360882 = (C359632 + cnst8561) + (xAB * C363455);
    const double C66438 = C360882 + (yCD * C360932);
    gy[181] += (1.5 * C66438) - (1.5 * C116226);
    const double C367017 = C369658 + (yAB * C369507);
    gz[116] += (cnst4607 * (C367017 + (zCD * C367065))) -
               ((cnst4650 * C136817) + (cnst4650 * C87029));
    const double C366884 = C369526 + (xAB * C369527);
    gz[95] += (cnst4607 * (C366884 + (zCD * C366945))) -
              ((cnst4650 * C122987) + (cnst4650 * C73199));
    const double C361618 = C364247 + (zAB * C363953);
    const double C146652 = C361626 + (yCD * C361618);
    const double cnst10336 = 0.25 * cnst4607;
    const double cnst10337 = cnst10336 * C143886;
    const double cnst10338 = cnst10336 * C141120;
    const double cnst10339 = cnst10336 * C94098;
    const double cnst10340 = cnst10336 * C91332;
    const double cnst432 = t[159];
    const double C361192 = cnst432 + (zAB * C363505);
    const double C96864 = C361200 + (yCD * C361192);
    gy[217] += ((((cnst4650 * C96864) - (cnst10339 + cnst10340)) + cnst10338) +
                cnst10337) -
               (cnst4650 * C146652);
    const double C359369 = t[348];
    const double C361751 = C359369 + (xAB * C364381);
    gy[94] += (cnst4607 * (C361751 + (yCD * C361829))) -
              ((cnst4650 * C121758) + (cnst4650 * C71970));
    gy[83] += (cnst4607 * ((C364569 + (zAB * C365673)) + (zCD * C363322))) -
              ((cnst4650 * C343960) + (cnst4650 * C341194));
    const double C126368 = C361450 + (xCD * C361451);
    const double C361425 =
        (((cnst7162 - ((C364031 * C392478) * cnst4)) - C392831) + C358664) +
        (yAB * C363863);
    const double C123602 = C361425 + (xCD * C361426);
    const double C73814 = (cnst7919 + (yAB * C363415)) + (xCD * C361000);
    const double C76580 = C361024 + (xCD * C361025);
    gy[207] += (((0.75 * C73814) - (0.75 * C76580)) - (0.75 * C123602)) +
               (0.75 * C126368);
    const double C362185 = t[496];
    gy[6] += (cnst4607 * (C362185 + (xCD * C362186))) -
             ((cnst4650 * C209348) + (cnst4650 * C206582));
    const double C362019 = C364659 + (zAB * C364361);
    const double C194596 = C362035 + (zCD * C362019);
    const double C361994 = C364623 + (zAB * C364321);
    const double C191830 = C362010 + (zCD * C361994);
    const double cnst10387 = cnst10336 * C144808;
    const double cnst10388 = cnst10336 * C142042;
    const double cnst10389 = cnst10336 * C92254;
    const double cnst10390 = cnst10336 * C95020;
    gy[134] += ((((cnst10390 - cnst10389) - cnst10388) + cnst10387) +
                (cnst4650 * C191830)) -
               (cnst4650 * C194596);
    const double C392835 = t[235];
    const double cnst4334 = t[572];
    const double C363973 = (cnst4334 - ((C363953 * C392480) * cnst4)) - C392835;
    const double C147574 = (C364265 + (zAB * C363973)) + (zCD * C361618);
    const double C392816 = t[161];
    const double cnst2345 = t[151];
    const double C363525 = (cnst2345 - ((C363505 * C392480) * cnst4)) - C392816;
    const double C97786 = (cnst6752 + (zAB * C363525)) + (zCD * C361192);
    gy[218] += ((((cnst4650 * C97786) - (cnst10390 + cnst10389)) + cnst10388) +
                cnst10387) -
               (cnst4650 * C147574);
    const double C145115 = C366725 + (zCD * C366709);
    const double C142349 = C366700 + (zCD * C366684);
    const double C95327 = C366299 + (zCD * C366283);
    const double C92561 = C366274 + (zCD * C366258);
    gz[224] += (((0.75 * C92561) - (0.75 * C95327)) - (0.75 * C142349)) +
               (0.75 * C145115);
    gx[173] += (cnst4607 * ((C359252 + (zAB * C360137)) + (zCD * C357684))) -
               ((cnst4650 * C293865) + (cnst4650 * C291099));
    const double C357124 = t[423];
    gx[22] += (cnst4607 * (C357124 + (yCD * C357116))) -
              ((cnst4650 * C226559) + (cnst4650 * C223793));
    const double C356161 = (xAB * C358811) + cnst7866;
    const double C116841 = C356161 + (zCD * C356146);
    const double cnst10443 = ((3 * C358369) * cnst0) -
                             (((C371502 * be) + (C358368 * C392478)) * cnst4);
    const double cnst10449 = (C371537 * C392479) +
                             ((-(((C375319 * C392480) + C392460) * cnst4)) * p);
    const double C355735 =
        ((cnst10443 - (((-(cnst10449 * cnst4)) * p) * cnst4)) + C358343) +
        (xAB * C358347);
    const double C67053 = C355735 + (zCD * C355720);
    gx[182] += (1.5 * C67053) - (1.5 * C116841);
    const double C118685 = C356161 + (yCD * C356169);
    const double C68897 = C355735 + (yCD * C355743);
    gx[190] += (1.5 * C68897) - (1.5 * C118685);
    const double C120529 = C356161 + (xCD * C356191);
    const double C70741 = C355735 + (xCD * C355765);
    gx[183] += (1.5 * C70741) - (1.5 * C120529);
    const double C358459 = t[286];
    const double C392264 = t[281];
    const double C358477 =
        (C392264 - ((C358459 * C392480) * cnst4)) - (C392265 * cnst4);
    const double C359702 = t[992];
    const double cnst10468 = C358477 + C359702;
    gx[8] += (cnst4607 * ((cnst10468 + (xAB * C359705)) + (zCD * C356974))) -
             ((cnst4650 * C210885) + (cnst4650 * C208119));
    const double C363892 = t[1103];
    const double C361300 = C363892 + (xAB * C363893);
    const double C118070 = C361300 + (xCD * C361381);
    const double C360874 = (xAB * C363445) - (cnst3037 - cnst9047);
    const double C68282 = C360874 + (xCD * C360955);
    gy[189] += (1.5 * C68282) - (1.5 * C118070);
    const double cnst874 = t[327];
    const double C358734 =
        ((cnst9238 - ((C358723 * C392479) * cnst4)) + cnst874) -
        ((C358887 * p) * cnst4);
    const double C369038 = t[460];
    const double C143579 = (C369038 + (zAB * C358734)) + (yCD * C356381);
    const double C140813 = C356364 + (yCD * C356356);
    const double C392484 = t[445];
    const double cnst5730 = t[864];
    const double C358270 = (cnst5730 - ((C358259 * C392479) * cnst4)) - C392484;
    const double C93791 = (C358576 + (zAB * C358270)) + (yCD * C355955);
    const double C91025 = C355938 + (yCD * C355930);
    gx[223] += (((0.75 * C91025) - (0.75 * C93791)) - (0.75 * C140813)) +
               (0.75 * C143579);
    gx[142] += (cnst4607 * (C357408 + (yCD * C357400))) -
               ((cnst4650 * C259751) + (cnst4650 * C256985));
    const double C366408 = C368998 + (xAB * C368999);
    const double C115611 = C366408 + (xCD * C366474);
    const double C365982 = (xAB * C368551) - (cnst3686 - cnst9059);
    const double C65823 = C365982 + (xCD * C366048);
    gz[180] += (1.5 * C65823) - (1.5 * C115611);
    const double C367135 = (C369775 + C359183) + (zAB * C369477);
    const double C193059 = C367134 + (xCD * C367135);
    const double C367110 = (C369739 + C359139) + (zAB * C369437);
    const double C393171 = t[310];
    const double cnst4306 = t[564];
    const double C369427 = (cnst4306 - ((C369437 * C392478) * cnst4)) - C393171;
    const double C367109 =
        (((cnst7406 - ((C369739 * C392478) * cnst4)) - C393172) + C359128) +
        (zAB * C369427);
    const double C190293 = C367109 + (xCD * C367110);
    const double cnst10529 = cnst10336 * C143271;
    const double cnst10530 = cnst10336 * C140505;
    const double cnst10531 = cnst10336 * C93483;
    const double cnst10532 = cnst10336 * C90717;
    gz[132] += ((((cnst10531 - cnst10532) - cnst10530) + cnst10529) +
                (cnst4650 * C190293)) -
               (cnst4650 * C193059);
    const double C366851 = C369476 + (xAB * C369477);
    const double C161711 = C366867 + (zCD * C366851);
    const double C366826 = C369436 + (xAB * C369437);
    const double C158945 = C366842 + (zCD * C366826);
    const double cnst10543 = cnst10336 * C111923;
    const double cnst10544 = cnst10336 * C109157;
    const double cnst10545 = cnst10336 * C62135;
    const double cnst10546 = cnst10336 * C59369;
    gz[104] += ((((cnst10545 - cnst10546) - cnst10544) + cnst10543) +
                (cnst4650 * C158945)) -
               (cnst4650 * C161711);
    const double C145730 = C361617 + (xCD * C361618);
    const double cnst10553 = cnst10336 * C142964;
    const double cnst10554 = cnst10336 * C140198;
    const double C95942 = C361191 + (xCD * C361192);
    const double cnst10557 = cnst10336 * C93176;
    const double cnst10558 = cnst10336 * C90410;
    gy[216] += ((((cnst4650 * C95942) - (cnst10557 + cnst10558)) + cnst10554) +
                cnst10553) -
               (cnst4650 * C145730);
    const double C361941 = (yAB * C364441) + cnst7601;
    gy[107] += (cnst4607 * (C361941 + (zCD * C361926))) -
               ((cnst4650 * C133744) + (cnst4650 * C83956));
    gy[115] += (cnst4607 * (C361941 + (yCD * C361949))) -
               ((cnst4650 * C135588) + (cnst4650 * C85800));
    gy[108] += (cnst4607 * (C361941 + (xCD * C361971))) -
               ((cnst4650 * C137432) + (cnst4650 * C87644));
    const double C363952 = t[204];
    const double cnst2493 = t[199];
    const double C363972 =
        (cnst2493 - ((C363952 * C392480) * cnst4)) - (C392633 * cnst4);
    const double cnst10584 = C363972 + C359702;
    gy[23] += (cnst4607 * ((cnst10584 + (yAB * C364857)) + (zCD * C362328))) -
              ((cnst4650 * C227788) + (cnst4650 * C225022));
    const double C356214 = C358851 + (yAB * C358679);
    const double C125139 = C356230 + (zCD * C356214);
    const double C355813 = C358423 + (yAB * C358259);
    const double C355829 = C358441 + (yAB * C358281);
    const double C78117 = C355829 + (zCD * C355813);
    const double C355788 = C358387 + (yAB * C358215);
    const double C75351 = C355804 + (zCD * C355788);
    const double C356239 = C358887 + (yAB * C358723);
    const double C356255 = (yAB * C358745) - (cnst2739 - cnst9227);
    const double C127905 = C356255 + (zCD * C356239);
    gx[209] += (((0.75 * C75351) - (0.75 * C78117)) - (0.75 * C125139)) +
               (0.75 * C127905);
    const double C88259 = C355829 + (yCD * C355907);
    const double C138047 = C356255 + (yCD * C356333);
    gx[199] += (1.5 * C88259) - (1.5 * C138047);
    const double C192752 = C362018 + (xCD * C362019);
    const double C392843 = t[449];
    const double cnst3052 = t[320];
    const double C364311 = (cnst3052 - ((C364321 * C392478) * cnst4)) - C392843;
    const double C189986 =
        ((C360440 + cnst7700) + (zAB * C364311)) + (xCD * C361994);
    gy[132] += ((((cnst10557 - cnst10558) - cnst10554) + cnst10553) +
                (cnst4650 * C189986)) -
               (cnst4650 * C192752);
    gy[66] += (cnst4607 * (C363179 + (xCD * C363180))) -
              ((cnst4650 * C325520) + (cnst4650 * C322754));
    const double C123909 =
        ((C360440 + cnst9908) + (yAB * C368979)) + (xCD * C366542);
    const double C366140 = C368726 + (yAB * C368571);
    const double C76887 = C366140 + (xCD * C366141);
    const double C74121 = (C368690 + (yAB * C368531)) + (xCD * C366116);
    const double C366566 = (yAB * C369019) - (cnst3552 - cnst9272);
    const double C126675 = C366566 + (xCD * C366567);
    gz[207] += (((0.75 * C74121) - (0.75 * C76887)) - (0.75 * C123909)) +
               (0.75 * C126675);
    const double C83341 = C366140 + (yCD * C366190);
    const double C133129 = C366566 + (yCD * C366616);
    gz[196] += (1.5 * C83341) - (1.5 * C133129);
    const double C356840 = (zAB * C359242) - (cnst2566 - cnst9399);
    gx[125] += (cnst4607 * (C356840 + (zCD * C356901))) -
               ((cnst4650 * C155565) + (cnst4650 * C105777));
    const double C362043 = (zAB * C364391) - (cnst2855 - cnst9405);
    gy[131] += (cnst4607 * (C362043 + (zCD * C362091))) -
               ((cnst4650 * C153106) + (cnst4650 * C103318));
    const double C356506 = (xAB * C359154) + cnst7945;
    gx[90] += (cnst4607 * (C356506 + (xCD * C356572))) -
              ((cnst4650 * C114997) + (cnst4650 * C65209));
    const double C126061 = C356238 + (xCD * C356239);
    const double C392502 = t[536];
    const double C392580 = t[346];
    const double cnst4078 = t[513];
    const double C358668 =
        ((cnst4078 + C392580) - ((cnst4912 + (C358679 * C392478)) * cnst4)) -
        C392502;
    const double C123295 =
        ((C359592 + cnst9369) + (yAB * C358668)) + (xCD * C356214);
    const double C76273 = C355812 + (xCD * C355813);
    const double C371122 = t[520];
    const double cnst10684 =
        ((C371122 * cnst4) - ((cnst4899 + (C358215 * C392478)) * cnst4)) +
        cnst4107;
    const double C358204 = cnst10684 - ((C358214 * p) * cnst4);
    const double C73507 = (C358378 + (yAB * C358204)) + (xCD * C355788);
    gx[207] += (((0.75 * C73507) - (0.75 * C76273)) - (0.75 * C123295)) +
               (0.75 * C126061);
    const double C356973 = t[853];
    gx[6] += (cnst4607 * (C356973 + (xCD * C356974))) -
             ((cnst4650 * C209041) + (cnst4650 * C206275));
    const double C356514 = (xAB * C359165) + cnst8787;
    gx[99] += (cnst4607 * (C356514 + (xCD * C356595))) -
              ((cnst4650 * C117763) + (cnst4650 * C67975));
    const double C356380 = t[858];
    const double C142657 = C356380 + (xCD * C356381);
    const double cnst4179 = t[542];
    const double C139891 = (cnst4179 + (zAB * C358668)) + (xCD * C356356);
    const double C355954 = t[876];
    const double C92869 = C355954 + (xCD * C355955);
    const double C90103 = (C358522 + (zAB * C358204)) + (xCD * C355930);
    gx[222] += (((0.75 * C90103) - (0.75 * C92869)) - (0.75 * C139891)) +
               (0.75 * C142657);
    gx[141] += (cnst4607 * (C357399 + (xCD * C357400))) -
               ((cnst4650 * C258829) + (cnst4650 * C256063));
    const double C361876 = (yAB * C364351) + cnst7740;
    gy[106] += (cnst4607 * (C361876 + (yCD * C361926))) -
               ((cnst4650 * C132822) + (cnst4650 * C83034));
    const double C362336 = t[920];
    gy[22] += (cnst4607 * (C362336 + (yCD * C362328))) -
              ((cnst4650 * C226866) + (cnst4650 * C224100));
    const double C124217 = C356222 + (yCD * C356214);
    const double C77195 = (C358432 + (yAB * C358270)) + (yCD * C355813);
    const double C74429 = C355796 + (yCD * C355788);
    const double C126983 =
        ((C359652 + cnst10142) + (yAB * C358734)) + (yCD * C356239);
    gx[208] += (((0.75 * C74429) - (0.75 * C77195)) - (0.75 * C124217)) +
               (0.75 * C126983);
    const double C361893 = (yAB * C364381) + cnst8605;
    gy[109] += (cnst4607 * (C361893 + (yCD * C361971))) -
               ((cnst4650 * C138354) + (cnst4650 * C88566));
    const double C392846 = t[416];
    const double C364371 =
        ((C380312 * cnst4) - ((cnst6889 + (C364361 * C392479)) * cnst4)) -
        C392846;
    const double C193674 =
        ((C360500 + cnst8695) + (zAB * C364371)) + (yCD * C362019);
    const double C190908 = C362002 + (yCD * C361994);
    gy[133] += ((((cnst10339 - cnst10340) - cnst10338) + cnst10337) +
                (cnst4650 * C190908)) -
               (cnst4650 * C193674);
    gy[67] += (cnst4607 * (C363188 + (yCD * C363180))) -
              ((cnst4650 * C326442) + (cnst4650 * C323676));
    const double C77809 = (cnst4069 + (yAB * C368591)) + (yCD * C366141);
    const double C75043 = C366124 + (yCD * C366116);
    const double C124831 = C366550 + (yCD * C366542);
    const double C127597 =
        ((C360500 + cnst10174) + (yAB * C369039)) + (yCD * C366567);
    gz[208] += (((0.75 * C75043) - (0.75 * C77809)) - (0.75 * C124831)) +
               (0.75 * C127597);
    const double C367026 = C369676 + (yAB * C369527);
    gz[110] += (cnst4607 * (C367026 + (zCD * C367087))) -
               ((cnst4650 * C139583) + (cnst4650 * C89795));
    const double C366875 = C369506 + (xAB * C369507);
    gz[101] += (cnst4607 * (C366875 + (zCD * C366923))) -
               ((cnst4650 * C120221) + (cnst4650 * C70433));
    const double C361734 = (xAB * C364351) + C359342;
    gy[91] += (cnst4607 * (C361734 + (yCD * C361784))) -
              ((cnst4650 * C116226) + (cnst4650 * C66438));
    const double cnst2292 = t[141];
    const double C366734 = (zAB * C369069) + cnst2292;
    const double C146037 = C366733 + (xCD * C366734);
    const double cnst2124 = t[93];
    const double C366308 = (zAB * C368621) + cnst2124;
    const double C96249 = C366307 + (xCD * C366308);
    gz[216] += ((((cnst4650 * C96249) - (cnst10531 + cnst10532)) + cnst10530) +
                cnst10529) -
               (cnst4650 * C146037);
    const double C361309 = C363912 + (xAB * C363913);
    const double C110694 = (C363922 + (xAB * C363923)) + (yCD * C361309);
    const double C361284 = C363872 + (xAB * C363873);
    const double C107928 = C361292 + (yCD * C361284);
    const double C360858 = C363424 + (xAB * C363425);
    const double C58140 = C360866 + (yCD * C360858);
    const double C360883 = C363464 + (xAB * C363465);
    const double C60906 =
        ((C359652 + cnst9197) + (xAB * C363475)) + (yCD * C360883);
    gy[193] += (((0.75 * C58140) - (0.75 * C60906)) - (0.75 * C107928)) +
               (0.75 * C110694);
    const double C366993 = C369631 + (yAB * C369477);
    const double C178307 = C367009 + (zCD * C366993);
    const double C366968 = C369595 + (yAB * C369437);
    const double C175541 = C366984 + (zCD * C366968);
    const double cnst10829 = cnst10336 * C128519;
    const double cnst10830 = cnst10336 * C125753;
    const double cnst10831 = cnst10336 * C75965;
    const double cnst10832 = cnst10336 * C78731;
    gz[119] += ((((cnst10832 - cnst10831) - cnst10830) + cnst10829) +
                (cnst4650 * C175541)) -
               (cnst4650 * C178307);
    const double C366592 = C369219 + (yAB * C369069);
    const double C393163 = t[143];
    const double cnst2570 = t[212];
    const double cnst5566 = t[817];
    const double C369089 =
        (cnst2570 - ((cnst5566 + (C369069 * C392480)) * cnst4)) - C393163;
    const double C131285 =
        ((C360550 + cnst9926) + (yAB * C369089)) + (zCD * C366592);
    const double C366166 = cnst432 + (yAB * C368621);
    const double C393144 = t[95];
    const double cnst4887 = t[693];
    const double cnst5613 = t[832];
    const double C368641 =
        (cnst4887 - ((cnst5613 + (C368621 * C392480)) * cnst4)) - C393144;
    const double C81497 = (cnst6752 + (yAB * C368641)) + (zCD * C366166);
    gz[203] += ((((cnst4650 * C81497) - (cnst10832 + cnst10831)) + cnst10830) +
                cnst10829) -
               (cnst4650 * C131285);
    const double C361476 = (C364103 + C358763) + (yAB * C363953);
    const double cnst5824 = t[894];
    const double C361492 =
        (((cnst5824 - ((C364103 * C392480) * cnst4)) - C392837) + C358785) +
        (yAB * C363973);
    const double C130978 = C361492 + (zCD * C361476);
    const double cnst10866 = cnst10336 * C128212;
    const double cnst10867 = cnst10336 * C125446;
    const double cnst3125 = t[333];
    const double C361050 = cnst3125 + (yAB * C363505);
    const double C81190 = (cnst9600 + (yAB * C363525)) + (zCD * C361050);
    const double cnst10872 = cnst10336 * C78424;
    const double cnst10873 = cnst10336 * C75658;
    gy[203] += ((((cnst4650 * C81190) - (cnst10872 + cnst10873)) + cnst10867) +
                cnst10866) -
               (cnst4650 * C130978);
    const double C393174 = t[276];
    const double cnst4232 = t[553];
    const double C369487 = (cnst4232 - ((C369477 * C392479) * cnst4)) - C393174;
    const double C367143 =
        (((cnst7231 - ((C369775 * C392479) * cnst4)) - C393176) + C359194) +
        (zAB * C369487);
    const double C193981 = C367143 + (yCD * C367135);
    const double C191215 = C367118 + (yCD * C367110);
    const double cnst10890 = cnst10336 * C144193;
    const double cnst10891 = cnst10336 * C141427;
    const double cnst10892 = cnst10336 * C94405;
    const double cnst10893 = cnst10336 * C91639;
    gz[133] += ((((cnst10892 - cnst10893) - cnst10891) + cnst10890) +
                (cnst4650 * C191215)) -
               (cnst4650 * C193981);
    const double C146959 = C366742 + (yCD * C366734);
    const double C97171 = C366316 + (yCD * C366308);
    gz[217] += ((((cnst4650 * C97171) - (cnst10892 + cnst10893)) + cnst10891) +
                cnst10890) -
               (cnst4650 * C146959);
    const double C356587 = (xAB * C359275) + cnst7637;
    gx[92] += (cnst4607 * (C356587 + (zCD * C356572))) -
              ((cnst4650 * C116841) + (cnst4650 * C67053));
    gx[100] += (cnst4607 * (C356587 + (yCD * C356595))) -
               ((cnst4650 * C118685) + (cnst4650 * C68897));
    gx[93] += (cnst4607 * (C356587 + (xCD * C356617))) -
              ((cnst4650 * C120529) + (cnst4650 * C70741));
    const double C361726 = C364340 + (xAB * C364341);
    gy[99] += (cnst4607 * (C361726 + (xCD * C361807))) -
              ((cnst4650 * C118070) + (cnst4650 * C68282));
    const double C369446 = t[1058];
    const double C366834 = C369446 + (xAB * C369447);
    gz[90] += (cnst4607 * (C366834 + (xCD * C366900))) -
              ((cnst4650 * C115611) + (cnst4650 * C65823));
    const double C356807 = C359495 + (zAB * C359187);
    const double C194289 = C356823 + (zCD * C356807);
    const double C356782 = C359459 + (zAB * C359143);
    const double C191523 = C356798 + (zCD * C356782);
    const double cnst10940 = cnst10336 * C144501;
    const double cnst10941 = cnst10336 * C141735;
    const double cnst10942 = cnst10336 * C94713;
    const double cnst10943 = cnst10336 * C91947;
    gx[134] += ((((cnst10942 - cnst10943) - cnst10941) + cnst10940) +
                (cnst4650 * C191523)) -
               (cnst4650 * C194289);
    const double cnst693 = t[268];
    const double C356406 = cnst693 + (zAB * C358767);
    const double C392507 = t[270];
    const double cnst2466 = t[193];
    const double C358789 = (cnst2466 - ((C358767 * C392480) * cnst4)) - C392507;
    const double C147267 = (cnst6630 + (zAB * C358789)) + (zCD * C356406);
    const double C355980 = C358603 + (zAB * C358303);
    const double C392488 = t[301];
    const double cnst5614 = t[833];
    const double C358325 = (cnst5614 - ((C358303 * C392480) * cnst4)) - C392488;
    const double C97479 = (C358621 + (zAB * C358325)) + (zCD * C355980);
    gx[218] += ((((cnst4650 * C97479) - (cnst10942 + cnst10943)) + cnst10941) +
                cnst10940) -
               (cnst4650 * C147267);
    const double C356681 = C359369 + (yAB * C359209);
    gx[109] += (cnst4607 * (C356681 + (yCD * C356759))) -
               ((cnst4650 * C138047) + (cnst4650 * C88259));
    const double C129441 = C366591 + (xCD * C366592);
    const double cnst10974 = cnst10336 * C123909;
    const double C79653 = C366165 + (xCD * C366166);
    const double cnst10977 = cnst10336 * C76887;
    const double cnst10978 = cnst10336 * C74121;
    const double cnst10982 = cnst10336 * C126675;
    gz[201] += ((((cnst4650 * C79653) - (cnst10977 + cnst10978)) + cnst10974) +
                cnst10982) -
               (cnst4650 * C129441);
    const double C369622 = t[1021];
    const double C366992 = C369622 + (yAB * C369467);
    gz[106] += (cnst4607 * (C366992 + (yCD * C367042))) -
               ((cnst4650 * C133129) + (cnst4650 * C83341));
    const double C356097 = cnst3341 + (xAB * C358723);
    const double C110387 = (cnst7896 + (xAB * C358734)) + (yCD * C356097);
    const double C356072 = (xAB * C358679) + cnst4149;
    const double C107621 = C356080 + (yCD * C356072);
    const double C355671 = (C358258 + C358255) + (xAB * C358259);
    const double cnst5715 = t[861];
    const double C355679 =
        (((cnst5715 - ((C358258 * C392479) * cnst4)) - C392483) + C358266) +
        (xAB * C358270);
    const double C60599 = C355679 + (yCD * C355671);
    const double C355646 = (C358214 + C358211) + (xAB * C358215);
    const double C57833 = C355654 + (yCD * C355646);
    gx[193] += (((0.75 * C57833) - (0.75 * C60599)) - (0.75 * C107621)) +
               (0.75 * C110387);
    const double C111309 = C356113 + (zCD * C356097);
    const double C108543 = C356088 + (zCD * C356072);
    const double C61521 = C355687 + (zCD * C355671);
    const double C58755 = C355662 + (zCD * C355646);
    gx[194] += (((0.75 * C58755) - (0.75 * C61521)) - (0.75 * C108543)) +
               (0.75 * C111309);
    const double C356264 = C358923 + (yAB * C358767);
    const double C129749 = C356272 + (yCD * C356264);
    const double cnst11025 = cnst10336 * C124217;
    const double C355838 = C358459 + (yAB * C358303);
    const double C79961 = C355846 + (yCD * C355838);
    const double cnst11029 = cnst10336 * C77195;
    const double cnst11030 = cnst10336 * C74429;
    const double cnst11034 = cnst10336 * C126983;
    gx[202] += ((((cnst4650 * C79961) - (cnst11029 + cnst11030)) + cnst11025) +
                cnst11034) -
               (cnst4650 * C129749);
    const double C361877 = (yAB * C364361) + cnst3422;
    const double C178000 = C361893 + (zCD * C361877);
    const double C361852 = cnst3857 + (yAB * C364321);
    const double C175234 = C361868 + (zCD * C361852);
    gy[119] += ((((cnst10872 - cnst10873) - cnst10867) + cnst10866) +
                (cnst4650 * C175234)) -
               (cnst4650 * C178000);
    const double C130363 = C366600 + (yCD * C366592);
    const double cnst11048 = cnst10336 * C77809;
    const double cnst11049 = cnst10336 * C75043;
    const double C80575 = C366174 + (yCD * C366166);
    const double cnst11054 = cnst10336 * C124831;
    const double cnst11056 = cnst10336 * C127597;
    gz[202] += ((((cnst4650 * C80575) - (cnst11048 + cnst11049)) + cnst11054) +
                cnst11056) -
               (cnst4650 * C130363);
    const double C124524 = C361434 + (yCD * C361426);
    const double C77502 = (cnst7896 + (yAB * C363475)) + (yCD * C361025);
    const double C74736 = C361008 + (yCD * C361000);
    const double cnst11081 =
        ((2 * cnst8295) - (((C383331 * be) + (C379749 * C392479)) * cnst4)) +
        C392764;
    const double cnst11095 =
        ((C400980 - ((C383320 * C392226) * cnst2)) - C400981) -
        ((C396805 * C400826) * cnst19);
    const double C383336 =
        ((5 * C392764) - (((C384883 * be) + (C383320 * C392479)) * cnst4)) -
        (((cnst11095 + (5 * C401126)) * p) * cnst4);
    const double C364076 =
        (((3 * C392622) - ((cnst7776 + (C364067 * C392479)) * cnst4)) +
         cnst8295) -
        (((cnst11081 - ((C383336 * p) * cnst4)) * p) * cnst4);
    const double C127290 =
        ((C364076 + C358730) + (yAB * C363923)) + (yCD * C361451);
    gy[208] += (((0.75 * C74736) - (0.75 * C77502)) - (0.75 * C124524)) +
               (0.75 * C127290);
    const double C366450 = cnst693 + (xAB * C369069);
    const double C114689 = (cnst6630 + (xAB * C369089)) + (zCD * C366450);
    const double C366024 = C368620 + (xAB * C368621);
    const double C64901 =
        ((C360134 + cnst9844) + (xAB * C368641)) + (zCD * C366024);
    gz[188] += ((((cnst4650 * C64901) - (cnst10545 + cnst10546)) + cnst10544) +
                cnst10543) -
               (cnst4650 * C114689);
    const double C176156 = C361876 + (xCD * C361877);
    const double C173390 = (cnst7845 + (yAB * C364311)) + (xCD * C361852);
    const double cnst11121 = cnst10336 * C126368;
    const double cnst11122 = cnst10336 * C123602;
    const double cnst11123 = cnst10336 * C73814;
    const double cnst11124 = cnst10336 * C76580;
    gy[117] += ((((cnst11124 - cnst11123) - cnst11122) + cnst11121) +
                (cnst4650 * C173390)) -
               (cnst4650 * C176156);
    const double C129134 = C361475 + (xCD * C361476);
    const double C79346 = C361049 + (xCD * C361050);
    gy[201] += ((((cnst4650 * C79346) - (cnst11124 + cnst11123)) + cnst11122) +
                cnst11121) -
               (cnst4650 * C129134);
    const double C194903 = C367151 + (zCD * C367135);
    const double C192137 = C367126 + (zCD * C367110);
    const double cnst11141 = cnst10336 * C145115;
    const double cnst11142 = cnst10336 * C142349;
    const double cnst11143 = cnst10336 * C95327;
    const double cnst11144 = cnst10336 * C92561;
    gz[134] += ((((cnst11143 - cnst11144) - cnst11142) + cnst11141) +
                (cnst4650 * C192137)) -
               (cnst4650 * C194903);
    const double C147881 = (cnst8682 + (zAB * C369089)) + (zCD * C366734);
    const double C98093 = (cnst8820 + (zAB * C368641)) + (zCD * C366308);
    gz[218] += ((((cnst4650 * C98093) - (cnst11143 + cnst11144)) + cnst11142) +
                cnst11141) -
               (cnst4650 * C147881);
    const double C130671 =
        ((C359702 + cnst10584) + (yAB * C358789)) + (zCD * C356264);
    const double cnst11162 = cnst10336 * C127905;
    const double cnst11163 = cnst10336 * C125139;
    const double C80883 = (C358477 + (yAB * C358325)) + (zCD * C355838);
    const double cnst11167 = cnst10336 * C78117;
    const double cnst11168 = cnst10336 * C75351;
    gx[203] += ((((cnst4650 * C80883) - (cnst11167 + cnst11168)) + cnst11163) +
                cnst11162) -
               (cnst4650 * C130671);
    const double C111616 = C361325 + (zCD * C361309);
    const double C108850 = C361300 + (zCD * C361284);
    const double C61828 = C360899 + (zCD * C360883);
    const double C59062 = C360874 + (zCD * C360858);
    gy[194] += (((0.75 * C59062) - (0.75 * C61828)) - (0.75 * C108850)) +
               (0.75 * C111616);
    const double C392518 = t[344];
    const double cnst2647 = t[242];
    const double C359198 = (cnst2647 - ((C359187 * C392479) * cnst4)) - C392518;
    const double C193367 =
        ((C360084 + cnst7817) + (zAB * C359198)) + (yCD * C356807);
    const double C190601 = C356790 + (yCD * C356782);
    const double cnst11191 = cnst10336 * C143579;
    const double cnst11192 = cnst10336 * C140813;
    const double cnst11193 = cnst10336 * C93791;
    const double cnst11194 = cnst10336 * C91025;
    gx[133] += ((((cnst11193 - cnst11194) - cnst11192) + cnst11191) +
                (cnst4650 * C190601)) -
               (cnst4650 * C193367);
    const double C146345 = C356414 + (yCD * C356406);
    const double C96557 = C355988 + (yCD * C355980);
    gx[217] += ((((cnst4650 * C96557) - (cnst11193 + cnst11194)) + cnst11192) +
                cnst11191) -
               (cnst4650 * C146345);
    const double C111001 = (C369038 + (xAB * C369039)) + (yCD * C366425);
    const double C108235 = C366408 + (yCD * C366400);
    const double C61213 =
        ((C360084 + cnst9812) + (xAB * C368591)) + (yCD * C365999);
    const double C58447 = C365982 + (yCD * C365974);
    gz[193] += (((0.75 * C58447) - (0.75 * C61213)) - (0.75 * C108235)) +
               (0.75 * C111001);
    const double cnst905 = t[342];
    const double C356665 = cnst905 + (yAB * C359187);
    const double C177693 = C356681 + (zCD * C356665);
    const double cnst1214 = t[447];
    const double C356640 = (yAB * C359143) + cnst1214;
    const double C174927 = C356656 + (zCD * C356640);
    gx[119] += ((((cnst11167 - cnst11168) - cnst11163) + cnst11162) +
                (cnst4650 * C174927)) -
               (cnst4650 * C177693);
    const double C176463 = C366992 + (xCD * C366993);
    const double C173697 = (C369586 + (yAB * C369427)) + (xCD * C366968);
    gz[117] += ((((cnst10977 - cnst10978) - cnst10974) + cnst10982) +
                (cnst4650 * C173697)) -
               (cnst4650 * C176463);
    const double C175849 = C356664 + (xCD * C356665);
    const double C392515 = t[549];
    const double C392930 = t[306];
    const double C359132 =
        ((cnst4078 + C392930) - ((cnst7401 + (C359143 * C392478)) * cnst4)) -
        C392515;
    const double cnst5449 = t[801];
    const double C173083 = (cnst5449 + (yAB * C359132)) + (xCD * C356640);
    const double cnst11248 = cnst10336 * C126061;
    const double cnst11249 = cnst10336 * C123295;
    const double cnst11250 = cnst10336 * C76273;
    const double cnst11251 = cnst10336 * C73507;
    gx[117] += ((((cnst11250 - cnst11251) - cnst11249) + cnst11248) +
                (cnst4650 * C173083)) -
               (cnst4650 * C175849);
    const double C356263 = t[822];
    const double C128827 = C356263 + (xCD * C356264);
    const double C355837 = t[848];
    const double C79039 = C355837 + (xCD * C355838);
    gx[201] += ((((cnst4650 * C79039) - (cnst11250 + cnst11251)) + cnst11249) +
                cnst11248) -
               (cnst4650 * C128827);
    const double C109772 = C361308 + (xCD * C361309);
    const double C107006 = (C363862 + (xAB * C363863)) + (xCD * C361284);
    const double C59984 = C360882 + (xCD * C360883);
    const double C57218 =
        ((C359592 + cnst10053) + (xAB * C363415)) + (xCD * C360858);
    gy[192] += (((0.75 * C57218) - (0.75 * C59984)) - (0.75 * C107006)) +
               (0.75 * C109772);
    const double C192445 = C356806 + (xCD * C356807);
    const double C189679 =
        ((C360024 + cnst8833) + (zAB * C359132)) + (xCD * C356782);
    const double cnst11281 = cnst10336 * C142657;
    const double cnst11282 = cnst10336 * C139891;
    const double cnst11283 = cnst10336 * C92869;
    const double cnst11284 = cnst10336 * C90103;
    gx[132] += ((((cnst11283 - cnst11284) - cnst11282) + cnst11281) +
                (cnst4650 * C189679)) -
               (cnst4650 * C192445);
    const double C145423 = C356405 + (xCD * C356406);
    const double C95635 = C355979 + (xCD * C355980);
    gx[216] += ((((cnst4650 * C95635) - (cnst11283 + cnst11284)) + cnst11282) +
                cnst11281) -
               (cnst4650 * C145423);
    const double C110079 = C366424 + (xCD * C366425);
    const double C107313 = (cnst4179 + (xAB * C368979)) + (xCD * C366400);
    const double C60291 = C365998 + (xCD * C365999);
    const double C57525 =
        ((C360024 + cnst10098) + (xAB * C368531)) + (xCD * C365974);
    gz[192] += (((0.75 * C57525) - (0.75 * C60291)) - (0.75 * C107313)) +
               (0.75 * C110079);
    const double cnst5078 = t[742];
    const double C176771 = (cnst5078 + (yAB * C359198)) + (yCD * C356665);
    const double C174005 = C356648 + (yCD * C356640);
    gx[118] += ((((cnst11029 - cnst11030) - cnst11025) + cnst11034) +
                (cnst4650 * C174005)) -
               (cnst4650 * C176771);
    const double C177385 = (C369640 + (yAB * C369487)) + (yCD * C366993);
    const double C174619 = C366976 + (yCD * C366968);
    gz[118] += ((((cnst11048 - cnst11049) - cnst11054) + cnst11056) +
                (cnst4650 * C174619)) -
               (cnst4650 * C177385);
    const double C130056 = C361484 + (yCD * C361476);
    const double cnst11329 = cnst10336 * C124524;
    const double C80268 = C361058 + (yCD * C361050);
    const double cnst11332 = cnst10336 * C77502;
    const double cnst11333 = cnst10336 * C74736;
    const double cnst11337 = cnst10336 * C127290;
    gy[202] += ((((cnst4650 * C80268) - (cnst11332 + cnst11333)) + cnst11329) +
                cnst11337) -
               (cnst4650 * C130056);
    const double C362044 = C364695 + (zAB * C364401);
    const double cnst11351 =
        (((0.25 * C91332) + (0.25 * C94098)) - (0.5 * C96864)) +
        (0.25 * C141120);
    const double cnst11355 =
        (((cnst11351 + (0.25 * C143886)) - (0.5 * C146652)) - (0.5 * C190908)) -
        (0.5 * C193674);
    gy[127] += cnst11355 + (C362052 + (yCD * C362044));
    const double C361735 = cnst905 + (xAB * C364361);
    const double C160482 = (cnst5078 + (xAB * C364371)) + (yCD * C361735);
    const double C361710 = cnst1214 + (xAB * C364321);
    const double C157716 = C361718 + (yCD * C361710);
    const double cnst11363 = cnst10336 * C110694;
    const double cnst11364 = cnst10336 * C107928;
    const double cnst11365 = cnst10336 * C58140;
    const double cnst11366 = cnst10336 * C60906;
    gy[103] += ((((cnst11366 - cnst11365) - cnst11364) + cnst11363) +
                (cnst4650 * C157716)) -
               (cnst4650 * C160482);
    const double C361334 = C363952 + (xAB * C363953);
    const double C361342 = t[915];
    const double C113460 = C361342 + (yCD * C361334);
    const double C360908 = C363504 + (xAB * C363505);
    const double C360916 = t[891];
    const double C63672 = C360916 + (yCD * C360908);
    gy[187] += ((((cnst4650 * C63672) - (cnst11366 + cnst11365)) + cnst11364) +
                cnst11363) -
               (cnst4650 * C113460);
    const double cnst415 = t[149];
    const double C364421 =
        ((cnst8569 - ((C364401 * C392480) * cnst4)) + cnst415) -
        ((C364695 * p) * cnst4);
    const double cnst11399 =
        (((0.25 * C92254) + (0.25 * C95020)) - (0.5 * C97786)) +
        (0.25 * C142042);
    const double cnst11403 =
        (((cnst11399 + (0.25 * C144808)) - (0.5 * C147574)) - (0.5 * C191830)) -
        (0.5 * C194596);
    gy[128] += cnst11403 +
               (((C360550 + cnst10301) + (zAB * C364421)) + (zCD * C362044));
    const double cnst11415 =
        (((0.25 * C90410) + (0.25 * C93176)) - (0.5 * C95942)) +
        (0.25 * C140198);
    const double cnst11419 =
        (((cnst11415 + (0.25 * C142964)) - (0.5 * C145730)) - (0.5 * C189986)) -
        (0.5 * C192752);
    gy[126] += cnst11419 + (C362043 + (xCD * C362044));
    const double C356523 = cnst3785 + (xAB * C359187);
    const double C160175 = (cnst7758 + (xAB * C359198)) + (yCD * C356523);
    const double C356498 = (xAB * C359143) + cnst4219;
    const double C157409 = C356506 + (yCD * C356498);
    const double cnst11427 = cnst10336 * C110387;
    const double cnst11428 = cnst10336 * C107621;
    const double cnst11429 = cnst10336 * C60599;
    const double cnst11430 = cnst10336 * C57833;
    gx[103] += ((((cnst11429 - cnst11430) - cnst11428) + cnst11427) +
                (cnst4650 * C157409)) -
               (cnst4650 * C160175);
    const double C356122 = cnst3125 + (xAB * C358767);
    const double C113153 = C356130 + (yCD * C356122);
    const double C355696 = (C358302 + C358299) + (xAB * C358303);
    const double C63365 = C355704 + (yCD * C355696);
    gx[187] += ((((cnst4650 * C63365) - (cnst11429 + cnst11430)) + cnst11428) +
                cnst11427) -
               (cnst4650 * C113153);
    const double C161097 = C356539 + (zCD * C356523);
    const double C158331 = C356514 + (zCD * C356498);
    const double cnst11450 = cnst10336 * C111309;
    const double cnst11451 = cnst10336 * C108543;
    const double cnst11452 = cnst10336 * C61521;
    const double cnst11453 = cnst10336 * C58755;
    gx[104] += ((((cnst11452 - cnst11453) - cnst11451) + cnst11450) +
                (cnst4650 * C158331)) -
               (cnst4650 * C161097);
    const double C114075 = (cnst9600 + (xAB * C358789)) + (zCD * C356122);
    const double cnst5590 = t[825];
    const double C355712 =
        (((cnst5590 - ((C358302 * C392480) * cnst4)) - C392487) + C358321) +
        (xAB * C358325);
    const double C64287 = C355712 + (zCD * C355696);
    gx[188] += ((((cnst4650 * C64287) - (cnst11452 + cnst11453)) + cnst11451) +
                cnst11450) -
               (cnst4650 * C114075);
    const double C109465 = C356096 + (xCD * C356097);
    const double C106699 = ((xAB * C358668) + cnst7919) + (xCD * C356072);
    const double C59677 = C355670 + (xCD * C355671);
    const double cnst11493 =
        ((2 * cnst8178) - (((C374970 * be) + (C371141 * C392478)) * cnst4)) +
        C392382;
    const double cnst11507 =
        ((C400971 - ((C375021 * C392222) * cnst2)) - C400972) -
        ((C394059 * C400824) * cnst19);
    const double C374974 =
        ((5 * C392382) - (((C377374 * be) + (C375021 * C392478)) * cnst4)) -
        (((cnst11507 + (5 * C401097)) * p) * cnst4);
    const double C358203 =
        (((3 * C392251) - ((cnst7481 + (C358214 * C392478)) * cnst4)) +
         cnst8178) -
        (((cnst11493 - ((C374974 * p) * cnst4)) * p) * cnst4);
    const double C56912 =
        ((C358203 + C358200) + (xAB * C358204)) + (xCD * C355646);
    gx[192] += (((0.75 * C56912) - (0.75 * C59677)) - (0.75 * C106699)) +
               (0.75 * C109465);
    const double C177078 = ((yAB * C364371) + cnst7806) + (yCD * C361877);
    const double C174312 = C361860 + (yCD * C361852);
    gy[118] += ((((cnst11332 - cnst11333) - cnst11329) + cnst11337) +
                (cnst4650 * C174312)) -
               (cnst4650 * C177078);
    const double C367160 = (C369811 + C359227) + (zAB * C369517);
    const double cnst11540 =
        (((0.25 * C90717) + (0.25 * C93483)) - (0.5 * C96249)) +
        (0.25 * C140505);
    const double cnst11544 =
        (((cnst11540 + (0.25 * C143271)) - (0.5 * C146037)) - (0.5 * C190293)) -
        (0.5 * C193059);
    gz[126] += cnst11544 + (C367159 + (xCD * C367160));
    const double C367018 = C369667 + (yAB * C369517);
    const double C387505 = t[65];
    const double cnst2039 = t[64];
    const double cnst11552 =
        ((C387505 * cnst4) - ((cnst6808 + (C369517 * C392480)) * cnst4)) +
        cnst2039;
    const double C369537 = cnst11552 - ((C369811 * p) * cnst4);
    const double cnst11566 =
        (((0.25 * C75965) + (0.25 * C78731)) - (0.5 * C81497)) +
        (0.25 * C125753);
    const double cnst11570 =
        (((cnst11566 + (0.25 * C128519)) - (0.5 * C131285)) - (0.5 * C175541)) -
        (0.5 * C178307);
    gz[113] += cnst11570 + ((C369685 + (yAB * C369537)) + (zCD * C367018));
    const double C361902 = cnst2292 + (yAB * C364401);
    const double cnst11584 =
        (((0.25 * C75658) + (0.25 * C78424)) - (0.5 * C81190)) +
        (0.25 * C125446);
    const double cnst11588 =
        (((cnst11584 + (0.25 * C128212)) - (0.5 * C130978)) - (0.5 * C175234)) -
        (0.5 * C178000);
    gy[113] += cnst11588 + ((cnst8682 + (yAB * C364421)) + (zCD * C361902));
    const double cnst11600 =
        (((0.25 * C91639) + (0.25 * C94405)) - (0.5 * C97171)) +
        (0.25 * C141427);
    const double cnst11604 =
        (((cnst11600 + (0.25 * C144193)) - (0.5 * C146959)) - (0.5 * C191215)) -
        (0.5 * C193981);
    gz[127] += cnst11604 + (C367168 + (yCD * C367160));
    const double C161404 = C361751 + (zCD * C361735);
    const double C158638 = C361726 + (zCD * C361710);
    const double cnst11609 = cnst10336 * C111616;
    const double cnst11610 = cnst10336 * C108850;
    const double cnst11611 = cnst10336 * C61828;
    const double cnst11612 = cnst10336 * C59062;
    gy[104] += ((((cnst11611 - cnst11612) - cnst11610) + cnst11609) +
                (cnst4650 * C158638)) -
               (cnst4650 * C161404);
    const double C114382 = (C363972 + (xAB * C363973)) + (zCD * C361334);
    const double C64594 =
        ((C359702 + cnst10468) + (xAB * C363525)) + (zCD * C360908);
    gy[188] += ((((cnst4650 * C64594) - (cnst11611 + cnst11612)) + cnst11610) +
                cnst11609) -
               (cnst4650 * C114382);
    const double C160789 = (C369486 + (xAB * C369487)) + (yCD * C366851);
    const double C158023 = C366834 + (yCD * C366826);
    const double cnst11632 = cnst10336 * C111001;
    const double cnst11633 = cnst10336 * C108235;
    const double cnst11634 = cnst10336 * C61213;
    const double cnst11635 = cnst10336 * C58447;
    gz[103] += ((((cnst11634 - cnst11635) - cnst11633) + cnst11632) +
                (cnst4650 * C158023)) -
               (cnst4650 * C160789);
    const double C113767 = C366458 + (yCD * C366450);
    const double C63979 = C366032 + (yCD * C366024);
    gz[187] += ((((cnst4650 * C63979) - (cnst11634 + cnst11635)) + cnst11633) +
                cnst11632) -
               (cnst4650 * C113767);
    const double C356832 = C359531 + (zAB * C359231);
    const double cnst683 = t[261];
    const double C359253 =
        ((cnst8588 - ((C359231 * C392480) * cnst4)) + cnst683) -
        ((C359531 * p) * cnst4);
    const double cnst11667 =
        (((0.25 * C91947) + (0.25 * C94713)) - (0.5 * C97479)) +
        (0.25 * C141735);
    const double cnst11671 =
        (((cnst11667 + (0.25 * C144501)) - (0.5 * C147267)) - (0.5 * C191523)) -
        (0.5 * C194289);
    gx[128] += cnst11671 +
               (((C360134 + cnst10253) + (zAB * C359253)) + (zCD * C356832));
    const double cnst11682 =
        (((0.25 * C74121) + (0.25 * C76887)) - (0.5 * C79653)) +
        (0.25 * C123909);
    const double cnst11687 =
        (((cnst11682 + (0.25 * C126675)) - (0.5 * C129441)) - (0.5 * C173697)) -
        (0.5 * C176463);
    gz[111] += cnst11687 + (C367017 + (xCD * C367018));
    const double C159560 = C361734 + (xCD * C361735);
    const double C156794 = (cnst5449 + (xAB * C364311)) + (xCD * C361710);
    const double cnst11693 = cnst10336 * C109772;
    const double cnst11694 = cnst10336 * C107006;
    const double cnst11695 = cnst10336 * C59984;
    const double cnst11696 = cnst10336 * C57218;
    gy[102] += ((((cnst11695 - cnst11696) - cnst11694) + cnst11693) +
                (cnst4650 * C156794)) -
               (cnst4650 * C159560);
    const double C112538 = C361333 + (xCD * C361334);
    const double C62750 = C360907 + (xCD * C360908);
    gy[186] += ((((cnst4650 * C62750) - (cnst11695 + cnst11696)) + cnst11694) +
                cnst11693) -
               (cnst4650 * C112538);
    const double C159867 = C366850 + (xCD * C366851);
    const double C157101 = (C369426 + (xAB * C369427)) + (xCD * C366826);
    const double cnst11714 = cnst10336 * C110079;
    const double cnst11715 = cnst10336 * C107313;
    const double cnst11716 = cnst10336 * C60291;
    const double cnst11717 = cnst10336 * C57525;
    gz[102] += ((((cnst11716 - cnst11717) - cnst11715) + cnst11714) +
                (cnst4650 * C157101)) -
               (cnst4650 * C159867);
    const double C112845 = C366449 + (xCD * C366450);
    const double C63057 = C366023 + (xCD * C366024);
    gz[186] += ((((cnst4650 * C63057) - (cnst11716 + cnst11717)) + cnst11715) +
                cnst11714) -
               (cnst4650 * C112845);
    const double C364400 = t[178];
    const double C356690 = C364400 + (yAB * C359231);
    const double cnst11741 =
        (((0.25 * C74429) + (0.25 * C77195)) - (0.5 * C79961)) +
        (0.25 * C124217);
    const double cnst11746 =
        (((cnst11741 + (0.25 * C126983)) - (0.5 * C129749)) - (0.5 * C174005)) -
        (0.5 * C176771);
    gx[112] += cnst11746 + (C356698 + (yCD * C356690));
    const double cnst11757 =
        (((0.25 * C75043) + (0.25 * C77809)) - (0.5 * C80575)) +
        (0.25 * C124831);
    const double cnst11762 =
        (((cnst11757 + (0.25 * C127597)) - (0.5 * C130363)) - (0.5 * C174619)) -
        (0.5 * C177385);
    gz[112] += cnst11762 + (C367026 + (yCD * C367018));
    const double C366876 = C369516 + (xAB * C369517);
    const double cnst11776 =
        (((0.25 * C59369) + (0.25 * C62135)) - (0.5 * C64901)) +
        (0.25 * C109157);
    const double cnst11780 =
        (((cnst11776 + (0.25 * C111923)) - (0.5 * C114689)) - (0.5 * C158945)) -
        (0.5 * C161711);
    gz[98] += cnst11780 + ((C369536 + (xAB * C369537)) + (zCD * C366876));
    const double cnst11792 =
        (((0.25 * C73814) + (0.25 * C76580)) - (0.5 * C79346)) +
        (0.25 * C123602);
    const double cnst11796 =
        (((cnst11792 + (0.25 * C126368)) - (0.5 * C129134)) - (0.5 * C173390)) -
        (0.5 * C176156);
    gy[111] += cnst11796 + (C361901 + (xCD * C361902));
    const double cnst11811 =
        ((2 * cnst8393) - (((C391191 * be) + (C388002 * C392480)) * cnst4)) +
        C393112;
    const double cnst11825 =
        ((C400988 - ((C391181 * C392230) * cnst2)) - C400989) -
        ((C399441 * C400827) * cnst19);
    const double C391197 =
        ((5 * C393112) - (((C392213 * be) + (C391181 * C392480)) * cnst4)) -
        (((cnst11825 + (5 * C401143)) * p) * cnst4);
    const double C369829 =
        (((3 * C392998) - ((cnst9492 + (C369811 * C392480)) * cnst4)) +
         cnst8393) -
        (((cnst11811 - ((C391197 * p) * cnst4)) * p) * cnst4);
    const double cnst11843 =
        (((0.25 * C92561) + (0.25 * C95327)) - (0.5 * C98093)) +
        (0.25 * C142349);
    const double cnst11847 =
        (((cnst11843 + (0.25 * C145115)) - (0.5 * C147881)) - (0.5 * C192137)) -
        (0.5 * C194903);
    gz[128] +=
        cnst11847 + (((C369829 + C359249) + (zAB * C369537)) + (zCD * C367160));
    const double cnst11860 =
        (((0.25 * C75351) + (0.25 * C78117)) - (0.5 * C80883)) +
        (0.25 * C125139);
    const double cnst11864 =
        (((cnst11860 + (0.25 * C127905)) - (0.5 * C130671)) - (0.5 * C174927)) -
        (0.5 * C177693);
    const double C364420 = t[638];
    gx[113] += cnst11864 + ((C364420 + (yAB * C359253)) + (zCD * C356690));
    const double cnst11876 =
        (((0.25 * C91025) + (0.25 * C93791)) - (0.5 * C96557)) +
        (0.25 * C140813);
    const double cnst11880 =
        (((cnst11876 + (0.25 * C143579)) - (0.5 * C146345)) - (0.5 * C190601)) -
        (0.5 * C193367);
    gx[127] += cnst11880 + (C356840 + (yCD * C356832));
    const double cnst11892 =
        (((0.25 * C73507) + (0.25 * C76273)) - (0.5 * C79039)) +
        (0.25 * C123295);
    const double cnst11896 =
        (((cnst11892 + (0.25 * C126061)) - (0.5 * C128827)) - (0.5 * C173083)) -
        (0.5 * C175849);
    gx[111] += cnst11896 + (C356689 + (xCD * C356690));
    const double cnst11908 =
        (((0.25 * C90103) + (0.25 * C92869)) - (0.5 * C95635)) +
        (0.25 * C139891);
    const double cnst11912 =
        (((cnst11908 + (0.25 * C142657)) - (0.5 * C145423)) - (0.5 * C189679)) -
        (0.5 * C192445);
    gx[126] += cnst11912 + (C356831 + (xCD * C356832));
    const double C159253 = C356522 + (xCD * C356523);
    const double C156487 = ((xAB * C359132) + cnst7956) + (xCD * C356498);
    const double cnst11918 = cnst10336 * C109465;
    const double cnst11919 = cnst10336 * C106699;
    const double cnst11920 = cnst10336 * C59677;
    const double cnst11921 = cnst10336 * C56912;
    gx[102] += ((((cnst11920 - cnst11921) - cnst11919) + cnst11918) +
                (cnst4650 * C156487)) -
               (cnst4650 * C159253);
    const double C112231 = C356121 + (xCD * C356122);
    const double C62443 = C355695 + (xCD * C355696);
    gx[186] += ((((cnst4650 * C62443) - (cnst11920 + cnst11921)) + cnst11919) +
                cnst11918) -
               (cnst4650 * C112231);
    const double cnst11944 =
        (((0.25 * C74736) + (0.25 * C77502)) - (0.5 * C80268)) +
        (0.25 * C124524);
    const double cnst11949 =
        (((cnst11944 + (0.25 * C127290)) - (0.5 * C130056)) - (0.5 * C174312)) -
        (0.5 * C177078);
    gy[112] += cnst11949 + (C361910 + (yCD * C361902));
    const double C361760 = C364400 + (xAB * C364401);
    const double cnst11962 =
        (((0.25 * C58140) + (0.25 * C60906)) - (0.5 * C63672)) +
        (0.25 * C107928);
    const double cnst11966 =
        (((cnst11962 + (0.25 * C110694)) - (0.5 * C113460)) - (0.5 * C157716)) -
        (0.5 * C160482);
    gy[97] += cnst11966 + (C361768 + (yCD * C361760));
    const double C356548 = cnst2124 + (xAB * C359231);
    const double cnst11979 =
        (((0.25 * C57833) + (0.25 * C60599)) - (0.5 * C63365)) +
        (0.25 * C107621);
    const double cnst11983 =
        (((cnst11979 + (0.25 * C110387)) - (0.5 * C113153)) - (0.5 * C157409)) -
        (0.5 * C160175);
    gx[97] += cnst11983 + (C356556 + (yCD * C356548));
    const double cnst11996 =
        (((0.25 * C58755) + (0.25 * C61521)) - (0.5 * C64287)) +
        (0.25 * C108543);
    const double cnst12000 =
        (((cnst11996 + (0.25 * C111309)) - (0.5 * C114075)) - (0.5 * C158331)) -
        (0.5 * C161097);
    gx[98] += cnst12000 + ((cnst8820 + (xAB * C359253)) + (zCD * C356548));
    const double cnst12013 =
        (((0.25 * C59062) + (0.25 * C61828)) - (0.5 * C64594)) +
        (0.25 * C108850);
    const double cnst12017 =
        (((cnst12013 + (0.25 * C111616)) - (0.5 * C114382)) - (0.5 * C158638)) -
        (0.5 * C161404);
    gy[98] += cnst12017 + ((C364420 + (xAB * C364421)) + (zCD * C361760));
    const double cnst12029 =
        (((0.25 * C58447) + (0.25 * C61213)) - (0.5 * C63979)) +
        (0.25 * C108235);
    const double cnst12033 =
        (((cnst12029 + (0.25 * C111001)) - (0.5 * C113767)) - (0.5 * C158023)) -
        (0.5 * C160789);
    gz[97] += cnst12033 + (C366884 + (yCD * C366876));
    const double cnst12045 =
        (((0.25 * C57218) + (0.25 * C59984)) - (0.5 * C62750)) +
        (0.25 * C107006);
    const double cnst12049 =
        (((cnst12045 + (0.25 * C109772)) - (0.5 * C112538)) - (0.5 * C156794)) -
        (0.5 * C159560);
    gy[96] += cnst12049 + (C361759 + (xCD * C361760));
    const double cnst12061 =
        (((0.25 * C57525) + (0.25 * C60291)) - (0.5 * C63057)) +
        (0.25 * C107313);
    const double cnst12065 =
        (((cnst12061 + (0.25 * C110079)) - (0.5 * C112845)) - (0.5 * C157101)) -
        (0.5 * C159867);
    gz[96] += cnst12065 + (C366875 + (xCD * C366876));
    const double cnst12077 =
        (((0.25 * C56912) + (0.25 * C59677)) - (0.5 * C62443)) +
        (0.25 * C106699);
    const double cnst12081 =
        (((cnst12077 + (0.25 * C109465)) - (0.5 * C112231)) - (0.5 * C156487)) -
        (0.5 * C159253);
    gx[96] += cnst12081 + (C356547 + (xCD * C356548));
}
