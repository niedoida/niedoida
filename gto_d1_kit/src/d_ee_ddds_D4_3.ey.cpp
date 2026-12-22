/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2220_4_3(const double ae,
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
    const double C102 = t[195];
    const double cnst11070 = t[159];
    const double cnst11071 = t[160];
    const double cnst11072 = t[161];
    const double cnst11258 = t[197];
    const double cnst11263 =
        ((((3 * cnst11258) + cnst11072) + cnst11071) - (0.75 * C102)) +
        cnst11070;
    const double C312 = t[194];
    const double C354 = t[193];
    const double cnst11067 = t[156];
    const double cnst11068 = t[157];
    const double cnst11069 = t[158];
    gz[122] +=
        ((((cnst11263 + cnst11069) - (0.75 * C312)) - cnst11068) - cnst11067) +
        (0.75 * C354);
    const double C14069 = t[3];
    const double C1939 = t[86];
    const double C28224 = t[0];
    const double C28358 = t[15];
    const double C28385 = t[7];
    const double C3897 = t[70];
    const double cnst3 = t[4];
    const double yAB = t[9];
    const double C350 =
        (((C28224 - ((C14069 * C28358) * cnst3)) - C28385) + (yAB * C3897)) +
        (yAB * C1939);
    const double C3464 = t[52];
    const double C3800 = t[45];
    const double C3808 = t[68];
    const double xAB = t[1];
    const double C308 =
        (C3464 + (xAB * C3800)) + (xAB * (C3800 + (xAB * C3808)));
    const double C1632 = t[53];
    const double C1633 = t[87];
    const double C98 = C1632 + (yAB * C1633);
    const double C12964 = t[1091];
    const double C28168 = t[1093];
    const double C28359 = t[1095];
    const double C3365 = t[73];
    const double C3373 = t[71];
    const double C56 =
        (((C28168 - ((C12964 * C28358) * cnst3)) - C28359) + (xAB * C3365)) +
        (xAB * (C3365 + (xAB * C3373)));
    const double C40 = t[148];
    const double C49 = t[146];
    const double cnst11291 = ((-(0.125 * C40)) - (0.125 * C49)) + (0.25 * C56);
    const double cnst11167 = t[180];
    const double cnst11168 = t[181];
    const double cnst11169 = t[182];
    const double cnst11170 = t[183];
    const double cnst11297 =
        (((((3 * cnst11291) + cnst11170) + cnst11169) - (0.75 * C98)) +
         cnst11168) +
        cnst11167;
    const double cnst11165 = t[178];
    const double cnst11166 = t[179];
    gx[122] +=
        (((cnst11297 - (0.75 * C308)) - cnst11166) - cnst11165) + (0.75 * C350);
    const double C25158 = t[151];
    const double C27793 = t[33];
    const double C28354 = t[24];
    const double C28805 = t[54];
    const double C28975 = t[57];
    const double p = t[5];
    const double C11926 =
        (C28805 - ((C25158 * C28354) * cnst3)) -
        ((((C28805 - ((C27793 * C28354) * cnst3)) - C28975) * p) * cnst3);
    const double C11927 = t[80];
    const double C9814 = t[81];
    const double zAB = t[2];
    const double C641 = (C11926 + (zAB * C11927)) + (zAB * C9814);
    const double C25124 = t[29];
    const double C28353 = t[90];
    const double C28898 = t[31];
    const double cnst11319 =
        C28805 - (((-(((C25124 * C28353) + C28898) * cnst3)) * C28353) * cnst3);
    const double C27694 = t[30];
    const double C28959 = t[60];
    const double C11910 =
        cnst11319 -
        ((((C28805 - ((C27694 * C28353) * cnst3)) - C28959) * p) * cnst3);
    const double C11911 = t[82];
    const double C9805 = t[83];
    const double C634 = (C11910 + (zAB * C11911)) + (zAB * C9805);
    const double C599 = t[152];
    const double cnst10062 = t[96];
    const double cnst11326 = cnst10062 * C599;
    const double C592 = t[153];
    const double cnst11327 = cnst10062 * C592;
    const double C557 = t[154];
    const double cnst11328 = cnst10062 * C557;
    const double C550 = t[155];
    const double cnst11329 = cnst10062 * C550;
    const double C389 = t[162];
    const double cnst11330 = cnst10062 * C389;
    const double C382 = t[163];
    const double cnst11331 = cnst10062 * C382;
    const double C347 = t[116];
    const double cnst10624 = t[122];
    const double cnst11332 = cnst10624 * C347;
    const double C340 = t[117];
    const double cnst11333 = cnst10624 * C340;
    const double C305 = t[118];
    const double cnst11334 = cnst10624 * C305;
    const double C298 = t[119];
    const double cnst11335 = cnst10624 * C298;
    const double C137 = t[164];
    const double cnst11336 = cnst10062 * C137;
    const double C130 = t[165];
    const double cnst11337 = cnst10062 * C130;
    const double C95 = t[120];
    const double cnst11338 = cnst10624 * C95;
    const double C88 = t[121];
    const double cnst11339 = cnst10624 * C88;
    const double cnst10656 = t[125];
    const double cnst11344 =
        ((((cnst10656 + cnst11339) - cnst11338) - cnst11337) + cnst11336) +
        cnst11335;
    const double cnst11349 =
        ((((cnst11344 - cnst11334) + cnst11333) - cnst11332) - cnst11331) +
        cnst11330;
    const double cnst10058 = t[95];
    const double cnst11354 =
        ((((cnst11349 - cnst11329) + cnst11328) - cnst11327) + cnst11326) +
        (cnst10058 * C634);
    gz[64] += cnst11354 - (cnst10058 * C641);
    const double C11516 = t[58];
    const double C11850 = t[34];
    const double C9769 = t[115];
    const double C606 = (C11516 + (yAB * C11850)) + (yAB * C9769);
    const double C11084 = t[61];
    const double C11756 = t[32];
    const double C11764 = t[112];
    const double C564 =
        (C11084 + (xAB * C11756)) + (xAB * (C11756 + (xAB * C11764)));
    const double cnst11362 = cnst10062 * C354;
    const double cnst11363 = cnst10062 * C312;
    const double cnst11364 = cnst10062 * C102;
    const double C60 = t[196];
    const double cnst10648 = t[123];
    const double cnst10655 = t[124];
    const double cnst11367 = (cnst10648 + cnst10655) - (cnst10062 * C60);
    const double cnst11372 =
        ((((cnst11367 - cnst11339) - cnst11338) + cnst11364) + cnst11335) +
        cnst11334;
    const double cnst11377 =
        ((((cnst11372 - cnst11363) - cnst11333) - cnst11332) + cnst11362) -
        cnst11329;
    gz[72] += ((((cnst11377 - cnst11328) + (cnst10058 * C564)) + cnst11327) +
               cnst11326) -
              (cnst10058 * C606);
    const double C9516 = t[59];
    const double C9517 = t[84];
    const double C396 = C9516 + (zAB * C9517);
    const double C9210 = t[62];
    const double C9211 = t[85];
    const double C144 = C9210 + (zAB * C9211);
    const double cnst11390 =
        ((((cnst11367 + cnst11339) + cnst11338) - cnst11364) - cnst11337) -
        cnst11336;
    const double cnst11395 =
        ((((cnst11390 + (cnst10058 * C144)) - cnst11335) - cnst11334) +
         cnst11363) -
        cnst11333;
    gz[112] +=
        ((((cnst11395 - cnst11332) + cnst11362) + cnst11331) + cnst11330) -
        (cnst10058 * C396);
    const double C22735 = t[22];
    const double C28535 = t[21];
    const double C28708 = t[42];
    const double cnst10369 = t[110];
    const double cnst11411 =
        ((((cnst10369 - ((C22735 * C28354) * cnst3)) + C28535) - C28708) * p) *
        cnst3;
    const double C20097 = t[99];
    const double C8165 = t[74];
    const double cnst10816 = t[136];
    const double C6051 =
        (((cnst10816 - ((C20097 * C28354) * cnst3)) + C28535) - cnst11411) +
        (zAB * C8165);
    const double C6052 = t[75];
    const double C639 = C6051 + (zAB * C6052);
    const double C20063 = t[20];
    const double C28628 = t[26];
    const double cnst11420 =
        C28535 - (((-(((C20063 * C28353) + C28628) * cnst3)) * C28353) * cnst3);
    const double C22636 = t[25];
    const double C28693 = t[49];
    const double C8148 =
        cnst11420 -
        ((((C28535 - ((C22636 * C28353) * cnst3)) - C28693) * p) * cnst3);
    const double C6043 = t[77];
    const double C8149 = t[76];
    const double C632 = (C8148 + (zAB * C8149)) + (zAB * C6043);
    const double C597 = t[166];
    const double cnst11427 = cnst10062 * C597;
    const double C590 = t[167];
    const double cnst11428 = cnst10062 * C590;
    const double C555 = t[168];
    const double cnst11429 = cnst10062 * C555;
    const double C548 = t[169];
    const double cnst11430 = cnst10062 * C548;
    const double C387 = t[170];
    const double cnst11431 = cnst10062 * C387;
    const double C380 = t[171];
    const double cnst11432 = cnst10062 * C380;
    const double C345 = t[126];
    const double cnst11433 = cnst10624 * C345;
    const double C338 = t[127];
    const double cnst11434 = cnst10624 * C338;
    const double C303 = t[128];
    const double cnst11435 = cnst10624 * C303;
    const double C296 = t[129];
    const double cnst11436 = cnst10624 * C296;
    const double C135 = t[172];
    const double cnst11437 = cnst10062 * C135;
    const double C128 = t[173];
    const double cnst11438 = cnst10062 * C128;
    const double C93 = t[130];
    const double cnst11439 = cnst10624 * C93;
    const double C86 = t[131];
    const double cnst11440 = cnst10624 * C86;
    const double cnst10746 = t[134];
    const double cnst11445 =
        ((((cnst10746 + cnst11440) - cnst11439) - cnst11438) + cnst11437) +
        cnst11436;
    const double cnst11450 =
        ((((cnst11445 - cnst11435) + cnst11434) - cnst11433) - cnst11432) +
        cnst11431;
    const double cnst11455 =
        ((((cnst11450 - cnst11430) + cnst11429) - cnst11428) + cnst11427) +
        (cnst10058 * C632);
    gy[64] += cnst11455 - (cnst10058 * C639);
    const double C6007 = t[102];
    const double C7754 = t[43];
    const double C8088 = t[28];
    const double C604 = (C7754 + (yAB * C8088)) + (yAB * C6007);
    const double C7322 = t[50];
    const double C7994 = t[27];
    const double C8002 = t[101];
    const double C562 =
        (C7322 + (xAB * C7994)) + (xAB * (C7994 + (xAB * C8002)));
    const double C352 = t[188];
    const double cnst11463 = cnst10062 * C352;
    const double C310 = t[189];
    const double cnst11464 = cnst10062 * C310;
    const double C100 = t[190];
    const double cnst11465 = cnst10062 * C100;
    const double C58 = t[191];
    const double cnst10737 = t[132];
    const double cnst10745 = t[133];
    const double cnst11468 = (cnst10737 + cnst10745) - (cnst10062 * C58);
    const double cnst11473 =
        ((((cnst11468 - cnst11440) - cnst11439) + cnst11465) + cnst11436) +
        cnst11435;
    const double cnst11478 =
        ((((cnst11473 - cnst11464) - cnst11434) - cnst11433) + cnst11463) -
        cnst11430;
    gy[72] += ((((cnst11478 - cnst11429) + (cnst10058 * C562)) + cnst11428) +
               cnst11427) -
              (cnst10058 * C604);
    const double C5754 = t[44];
    const double C5755 = t[78];
    const double C394 = C5754 + (zAB * C5755);
    const double C5448 = t[51];
    const double C5449 = t[79];
    const double C142 = C5448 + (zAB * C5449);
    const double cnst11491 =
        ((((cnst11468 + cnst11440) + cnst11439) - cnst11465) - cnst11438) -
        cnst11437;
    const double cnst11496 =
        ((((cnst11491 + (cnst10058 * C142)) - cnst11436) - cnst11435) +
         cnst11464) -
        cnst11434;
    gy[112] +=
        ((((cnst11496 - cnst11433) + cnst11463) + cnst11432) + cnst11431) -
        (cnst10058 * C394);
    const double C14967 = t[137];
    const double C17665 = t[16];
    const double C28256 = t[11];
    const double C28440 = t[46];
    const double C4402 =
        (C28256 - ((C14967 * C28354) * cnst3)) -
        ((((C28256 - ((C17665 * C28354) * cnst3)) - C28440) * p) * cnst3);
    const double C2290 = t[64];
    const double C4403 = t[63];
    const double C637 = (C4402 + (zAB * C4403)) + (zAB * C2290);
    const double C14933 = t[10];
    const double C17677 = t[8];
    const double C28445 = t[13];
    const double C37171 = t[23];
    const double cnst10152 = t[98];
    const double cnst11524 =
        (((-(((C17677 * C28353) + C37171) * cnst3)) * de) * cnst3) -
        ((((cnst10152 - ((C14933 * C28353) * cnst3)) - C28445) * C28353) *
         cnst3);
    const double C17564 = t[12];
    const double C28423 = t[37];
    const double cnst10158 = t[100];
    const double cnst11531 =
        ((((cnst10158 - ((C17564 * C28353) * cnst3)) + C28256) - C28423) * p) *
        cnst3;
    const double C2281 = t[66];
    const double C4387 = t[65];
    const double C630 =
        (((cnst11524 + C28256) - cnst11531) + (zAB * C4387)) + (zAB * C2281);
    const double C595 = t[174];
    const double cnst11533 = cnst10062 * C595;
    const double C588 = t[175];
    const double cnst11534 = cnst10062 * C588;
    const double C553 = t[176];
    const double cnst11535 = cnst10062 * C553;
    const double C546 = t[177];
    const double cnst11536 = cnst10062 * C546;
    const double C385 = t[184];
    const double cnst11537 = cnst10062 * C385;
    const double C378 = t[185];
    const double cnst11538 = cnst10062 * C378;
    const double C343 = t[140];
    const double cnst11539 = cnst10624 * C343;
    const double C336 = t[141];
    const double cnst11540 = cnst10624 * C336;
    const double C301 = t[142];
    const double cnst11541 = cnst10624 * C301;
    const double C294 = t[143];
    const double cnst11542 = cnst10624 * C294;
    const double C133 = t[186];
    const double cnst11543 = cnst10062 * C133;
    const double C126 = t[187];
    const double cnst11544 = cnst10062 * C126;
    const double C91 = t[144];
    const double cnst11545 = cnst10624 * C91;
    const double C84 = t[145];
    const double cnst11546 = cnst10624 * C84;
    const double cnst10976 = t[150];
    const double cnst11551 =
        ((((cnst10976 + cnst11546) - cnst11545) - cnst11544) + cnst11543) +
        cnst11542;
    const double cnst11556 =
        ((((cnst11551 - cnst11541) + cnst11540) - cnst11539) - cnst11538) +
        cnst11537;
    const double cnst11561 =
        ((((cnst11556 - cnst11536) + cnst11535) - cnst11534) + cnst11533) +
        (cnst10058 * C630);
    gx[64] += cnst11561 - (cnst10058 * C637);
    const double C2245 = t[135];
    const double C3992 = t[47];
    const double C4326 = t[19];
    const double C602 = (C3992 + (yAB * C4326)) + (yAB * C2245);
    const double C3560 = t[38];
    const double C4232 = t[17];
    const double C4240 = t[88];
    const double C560 =
        (C3560 + (xAB * C4232)) + (xAB * (C4232 + (xAB * C4240)));
    const double cnst11569 = cnst10062 * C350;
    const double cnst11570 = cnst10062 * C308;
    const double cnst11571 = cnst10062 * C98;
    const double cnst10940 = t[147];
    const double cnst10975 = t[149];
    const double cnst11574 = (cnst10975 + cnst10940) - (cnst10062 * C56);
    const double cnst11579 =
        ((((cnst11574 - cnst11546) - cnst11545) + cnst11571) + cnst11542) +
        cnst11541;
    const double cnst11584 =
        ((((cnst11579 - cnst11570) - cnst11540) - cnst11539) + cnst11569) -
        cnst11536;
    gx[72] += ((((cnst11584 - cnst11535) + (cnst10058 * C560)) + cnst11534) +
               cnst11533) -
              (cnst10058 * C602);
    const double C1992 = t[48];
    const double C1993 = t[69];
    const double C392 = C1992 + (zAB * C1993);
    const double C1686 = t[39];
    const double C1687 = t[72];
    const double C140 = C1686 + (zAB * C1687);
    const double cnst11597 =
        ((((cnst11574 + cnst11546) + cnst11545) - cnst11571) - cnst11544) -
        cnst11543;
    const double cnst11602 =
        ((((cnst11597 + (cnst10058 * C140)) - cnst11542) - cnst11541) +
         cnst11570) -
        cnst11540;
    gx[112] +=
        ((((cnst11602 - cnst11539) + cnst11569) + cnst11538) + cnst11537) -
        (cnst10058 * C392);
    const double C22863 = t[103];
    const double C28176 = t[14];
    const double C32457 = t[107];
    const double C36094 = t[67];
    const double C36339 = t[41];
    const double cnst4 = t[6];
    const double cnst50 = t[18];
    const double C22878 = (5 * C36339) - (((C22863 * C28176) * cnst4) +
                                          ((C32457 * C36094) * cnst50));
    const double cnst11626 = (((5 * C28535) - ((C22863 * C28358) * cnst3)) -
                              ((C22878 * p) * cnst3)) *
                             p;
    const double C20129 = t[104];
    const double C28544 = t[40];
    const double C8180 =
        (((4 * C28544) - ((C20129 * C28358) * cnst3)) + C28535) -
        (cnst11626 * cnst3);
    const double cnst11223 = t[192];
    const double cnst11654 =
        (((cnst11223 - (0.125 * C86)) - (0.125 * C93)) + (0.25 * C100)) +
        (0.25 * C128);
    const double cnst11658 =
        (((cnst11654 + (0.25 * C135)) - (0.5 * C142)) - (0.125 * C296)) -
        (0.125 * C303);
    const double cnst11662 =
        (((cnst11658 + (0.25 * C310)) - (0.125 * C338)) - (0.125 * C345)) +
        (0.25 * C352);
    const double cnst11666 =
        (((cnst11662 + (0.25 * C380)) + (0.25 * C387)) - (0.5 * C394)) +
        (0.25 * C548);
    const double cnst11670 =
        (((cnst11666 + (0.25 * C555)) - (0.5 * C562)) + (0.25 * C590)) +
        (0.25 * C597);
    const double C6061 = t[106];
    const double C8181 = t[105];
    gy[62] += (((cnst11670 - (0.5 * C604)) - (0.5 * C632)) - (0.5 * C639)) +
              ((C8180 + (zAB * C8181)) + (zAB * C6061));
    const double C27920 = t[108];
    const double C34781 = t[111];
    const double C36230 = t[97];
    const double C36355 = t[56];
    const double C27936 = ((C36230 - ((C27920 * C28176) * cnst4)) -
                           ((C34781 * C36094) * cnst50)) +
                          (5 * C36355);
    const double C27930 = t[138];
    const double C25191 =
        ((((C27930 * de) * cnst3) - ((C27920 * C28358) * cnst3)) +
         (5 * C28805)) -
        ((C27936 * p) * cnst3);
    const double C25190 = t[109];
    const double C28814 = t[55];
    const double cnst10859 = t[139];
    const double C11942 =
        (((cnst10859 - ((C25190 * C28358) * cnst3)) + (4 * C28814)) + C28805) -
        ((C25191 * p) * cnst3);
    const double cnst11726 =
        (((cnst11258 - (0.125 * C88)) - (0.125 * C95)) + (0.25 * C102)) +
        (0.25 * C130);
    const double cnst11730 =
        (((cnst11726 + (0.25 * C137)) - (0.5 * C144)) - (0.125 * C298)) -
        (0.125 * C305);
    const double cnst11734 =
        (((cnst11730 + (0.25 * C312)) - (0.125 * C340)) - (0.125 * C347)) +
        (0.25 * C354);
    const double cnst11738 =
        (((cnst11734 + (0.25 * C382)) + (0.25 * C389)) - (0.5 * C396)) +
        (0.25 * C550);
    const double cnst11742 =
        (((cnst11738 + (0.25 * C557)) - (0.5 * C564)) + (0.25 * C592)) +
        (0.25 * C599);
    const double C11943 = t[113];
    const double C9823 = t[114];
    gz[62] += (((cnst11742 - (0.5 * C606)) - (0.5 * C634)) - (0.5 * C641)) +
              ((C11942 + (zAB * C11943)) + (zAB * C9823));
    const double C17796 = t[89];
    const double C30107 = t[94];
    const double C36311 = t[36];
    const double C17811 = (5 * C36311) - (((C17796 * C28176) * cnst4) +
                                          ((C30107 * C36094) * cnst50));
    const double cnst11765 = (((5 * C28256) - ((C17796 * C28358) * cnst3)) -
                              ((C17811 * p) * cnst3)) *
                             p;
    const double C14999 = t[91];
    const double C28265 = t[35];
    const double C4418 =
        (((4 * C28265) - ((C14999 * C28358) * cnst3)) + C28256) -
        (cnst11765 * cnst3);
    const double cnst11793 =
        (((cnst11291 - (0.125 * C84)) - (0.125 * C91)) + (0.25 * C98)) +
        (0.25 * C126);
    const double cnst11797 =
        (((cnst11793 + (0.25 * C133)) - (0.5 * C140)) - (0.125 * C294)) -
        (0.125 * C301);
    const double cnst11801 =
        (((cnst11797 + (0.25 * C308)) - (0.125 * C336)) - (0.125 * C343)) +
        (0.25 * C350);
    const double cnst11805 =
        (((cnst11801 + (0.25 * C378)) + (0.25 * C385)) - (0.5 * C392)) +
        (0.25 * C546);
    const double cnst11809 =
        (((cnst11805 + (0.25 * C553)) - (0.5 * C560)) + (0.25 * C588)) +
        (0.25 * C595);
    const double C2299 = t[93];
    const double C4419 = t[92];
    gx[62] += (((cnst11809 - (0.5 * C602)) - (0.5 * C630)) - (0.5 * C637)) +
              ((C4418 + (zAB * C4419)) + (zAB * C2299));
}
