/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2220_3_2(const double ae,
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
    const double C18063 = t[940];
    const double C28171 = t[13];
    const double C35952 = t[15];
    const double C36095 = t[939];
    const double C36145 = t[636];
    const double cnst12 = t[8];
    const double C20927 =
        (C36145 - ((C18063 * C28171) * cnst12)) - (C35952 * C36095);
    const double p = t[5];
    const double C28529 = C20927 * p;
    const double C28353 = t[24];
    const double C28436 = t[102];
    const double cnst4 = t[7];
    const double cnst4354 = t[937];
    const double C12933 =
        ((3 * C28436) - (C28353 * cnst4354)) - (C28529 * cnst4);
    const double C28356 = (C12933 * p) * cnst4;
    const double cnst1674 = t[235];
    const double cnst1682 = t[237];
    const double C7195 = ((cnst1674 - (C28353 * cnst1682)) + C28436) - C28356;
    const double C28166 = t[23];
    const double C32461 = t[103];
    const double C32657 = t[115];
    const double C33144 = t[121];
    const double C36024 = t[33];
    const double cnst1071 = t[114];
    const double cnst40 = t[16];
    const double cnst52 = t[19];
    const double C32671 =
        ((3 * (C32461 - cnst1071)) * cnst52) -
        (((C32657 * C28166) * cnst12) + ((C33144 * C36024) * cnst40));
    const double C28176 = t[42];
    const double C31729 = t[938];
    const double C36030 = t[73];
    const double C31833 =
        -(((C31729 * C28176) * cnst12) + ((C32671 * C36030) * cnst40));
    const double C29363 = t[635];
    const double C30324 = t[632];
    const double C35944 = t[11];
    const double C38020 = t[75];
    const double cnst202 = t[44];
    const double C36096 =
        (-(((C29363 * C28176) * cnst12) + ((C30324 * C38020) * cnst202))) *
        C35944;
    const double cnst175 = t[40];
    const double C36201 = C36096 * cnst175;
    const double C35955 = t[10];
    const double C21014 = -(((C18063 * C28176) * cnst12) + (C35955 * C36095));
    const double C36028 = t[46];
    const double C28545 = ((C36201 - ((C21014 * C28171) * cnst12)) -
                           ((C31833 * C36028) * cnst40)) *
                          p;
    const double C21174 = t[119];
    const double C28462 = t[897];
    const double C28376 =
        ((((3 * C28462) - ((C21174 * C28353) * cnst4)) - (C28545 * cnst4)) *
         p) *
        cnst4;
    const double C13400 = t[243];
    const double cnst1704 = t[241];
    const double C7482 =
        ((cnst1704 - ((C13400 * C28353) * cnst4)) + C28462) - C28376;
    const double zAB = t[3];
    const double C5580 = C7482 + (zAB * C7195);
    const double C6343 = t[936];
    const double xAB = t[9];
    const double C968 = C5580 + (xAB * C6343);
    const double C975 = t[935];
    const double cnst2275 = t[369];
    gy[19] += (cnst2275 * C968) - (cnst2275 * C975);
    const double C8535 = t[486];
    const double C8632 = t[479];
    const double yAB = t[2];
    const double C6586 = C8535 + (yAB * C8632);
    const double C18580 = t[930];
    const double C18581 = t[931];
    const double C28354 = t[14];
    const double C28449 = t[880];
    const double cnst4147 = t[879];
    const double C7307 =
        (C28449 - ((((-cnst4147) * de) + (C18580 * C28354)) * cnst4)) -
        ((C18581 * p) * cnst4);
    const double C7490 = t[933];
    const double C1185 = (C7490 + (yAB * C7307)) + (xAB * C6586);
    const double C8520 = t[244];
    const double C8617 = t[495];
    const double C6577 = C8520 + (yAB * C8617);
    const double C28535 = C21014 * p;
    const double cnst1206 = t[137];
    const double C13464 =
        ((3 * C28449) - (C28353 * cnst1206)) - (C28535 * cnst4);
    const double C13399 = t[493];
    const double cnst2517 = t[404];
    const double C7291 = ((cnst2517 - ((C13399 * C28353) * cnst4)) + C28449) -
                         ((C13464 * p) * cnst4);
    const double C1178 = (C7482 + (yAB * C7291)) + (xAB * C6577);
    gy[79] += (cnst2275 * C1178) - (cnst2275 * C1185);
    const double C13264 = t[892];
    const double C3481 = C7195 - C13264;
    const double C13767 = t[896];
    const double C3744 = C7482 - C13767;
    const double C1842 = C3744 + (zAB * C3481);
    const double C2608 = t[246];
    const double cnst1 = t[1];
    gx[15] += cnst1 * (C1842 + (xAB * C2608));
    const double C4803 = t[245];
    const double C4900 = t[513];
    const double C2842 = C4803 + (yAB * C4900);
    const double C3577 = cnst4147 + C7291;
    gx[75] += cnst1 * ((C3744 + (yAB * C3577)) + (xAB * C2842));
    const double C5773 = t[861];
    const double C5870 = t[79];
    const double C492 = C5870 + (xAB * C5773);
    const double C28358 = t[43];
    const double C23172 = -(((C18063 * C28358) + C28535) * cnst4);
    const double C23188 = t[853];
    const double cnst4148 = t[881];
    const double C3416 =
        ((3 * cnst4148) - ((C23188 * C28353) * cnst4)) - ((C23172 * p) * cnst4);
    const double C23641 = t[132];
    const double cnst2 = t[4];
    const double cnst4455 = C23641 * cnst2;
    const double C28423 = C18063 * cnst2;
    const double C36270 = (C18063 - C36095) * cnst52;
    const double C28536 = (C36270 - (((C21014 * C28176) * cnst12) +
                                     ((C31833 * C36030) * cnst40))) *
                          p;
    const double C28639 = C28536 * cnst4;
    const double cnst4469 =
        (((C28423 - ((C21014 * C28358) * cnst4)) - C28639) * p) * cnst4;
    const double C23704 = t[138];
    const double C3712 =
        ((3 * cnst4455) - ((C23704 * C28353) * cnst4)) - cnst4469;
    const double C1714 = t[856];
    const double C245 = (C3712 + (zAB * C3416)) + (xAB * C1714);
    const double res11 = (cnst2275 * C245) - (cnst2275 * C492);
    gy[118] += res11;
    gz[115] += res11;
    gx[116] += res11;
    const double C10366 = t[135];
    const double C6612 = t[89];
    const double C1122 = C6612 + (yAB * C10366);
    const double C12424 = t[134];
    const double C3609 = t[140];
    const double C1085 =
        (C3712 + (xAB * C3609)) + (xAB * (C3609 + (xAB * C12424)));
    const double res12 = (cnst2275 * C1085) - (cnst2275 * C1122);
    gy[98] += res12;
    gz[95] += res12;
    gx[96] += res12;
    const double C18530 = t[106];
    const double C28555 = t[108];
    const double cnst2360 = t[386];
    const double cnst4155 = t[884];
    const double cnst4485 =
        ((-cnst4155) * de) +
        ((-(((cnst2360 + (C18530 * C28354)) + C28555) * cnst4)) * C28354);
    const double C33461 = t[211];
    const double C36217 = (C33461 * C35944) * cnst175;
    const double C33199 = t[104];
    const double C33466 = t[314];
    const double cnst4499 = ((C36217 - ((C33199 * C28171) * cnst12)) -
                             ((C33466 * C36028) * cnst40)) *
                            C36028;
    const double C32793 = t[309];
    const double C33209 = t[870];
    const double cnst4506 =
        (((C33209 * C35944) * cnst175) - ((C32793 * C28171) * cnst12)) -
        (cnst4499 * cnst40);
    const double C31971 = t[310];
    const double cnst2685 = t[455];
    const double cnst4511 = ((C31971 * C28166) * cnst12) +
                            (((cnst4506 + cnst2685) * C36024) * cnst40);
    const double C19347 = t[308];
    const double C21974 = t[312];
    const double cnst2039 = t[311];
    const double C21333 =
        ((C19347 - cnst2039) * cnst52) -
        (((C21974 * C28166) * cnst12) + (((-cnst4511) * C36024) * cnst40));
    const double C21348 = t[107];
    const double C28448 = t[131];
    const double cnst2468 = t[398];
    const double C18565 = (C28448 - ((cnst2468 + (C21348 * C28354)) * cnst4)) -
                          ((C21333 * p) * cnst4);
    const double C7306 = (C28448 - (cnst4485 * cnst4)) - ((C18565 * p) * cnst4);
    const double C5439 = C7306 + (zAB * C7307);
    const double C6638 = t[481];
    const double C1227 = C5439 + (xAB * C6638);
    const double C13383 = t[496];
    const double C21058 = t[125];
    const double C28648 = t[885];
    const double cnst2523 = t[406];
    const double C7290 =
        ((cnst2523 - ((C13383 * C28353) * cnst4)) + C28448) -
        ((((C28648 - ((C21058 * C28353) * cnst4)) - C28639) * p) * cnst4);
    const double C5430 = C7290 + (zAB * C7291);
    const double C6630 = t[498];
    const double C1220 = C5430 + (xAB * C6630);
    gy[94] += (cnst2275 * C1220) - (cnst2275 * C1227);
    const double C3576 = cnst4155 + C7290;
    const double C1695 = C3576 + (zAB * C3577);
    const double C2892 = t[515];
    gx[90] += cnst1 * (C1695 + (xAB * C2892));
    const double C7610 = t[543];
    const double C8470 = t[533];
    const double C6334 = C7610 + (yAB * C8470);
    const double C28617 = t[64];
    const double C28684 = t[620];
    const double cnst165 = t[37];
    const double C10973 = ((cnst4148 - (C28354 * cnst165)) + C28684) - C28617;
    const double cnst3275 = t[619];
    const double C7275 = cnst3275 + C10973;
    const double C16115 = t[603];
    const double C37080 = t[792];
    const double cnst4540 = ((C16115 * C28358) + C37080) * cnst4;
    const double C28683 = t[36];
    const double C28890 = 3 * C28683;
    const double C24226 = t[537];
    const double C36120 = t[539];
    const double C36289 = (C24226 - C36120) * cnst52;
    const double C34266 = t[538];
    const double C35086 = t[547];
    const double cnst4553 =
        (-(((C34266 * C28166) * cnst12) + ((C35086 * C36024) * cnst40))) *
        C36024;
    const double C26979 = t[540];
    const double C28892 =
        ((C36289 - (((C26979 * C28166) * cnst12) + (cnst4553 * cnst40))) * p) *
        cnst4;
    const double C26349 = t[61];
    const double C28616 =
        (((C28890 - ((C26349 * C28354) * cnst4)) - C28892) * p) * cnst4;
    const double C18406 = t[63];
    const double C10972 =
        ((cnst165 - ((C18406 * C28354) * cnst4)) + C28683) - C28616;
    const double C7274 = cnst4540 + C10972;
    const double C5421 = C7274 + (yAB * C7275);
    gy[1] += cnst1 * (C5421 + (xAB * C6334));
    const double C10957 = t[626];
    const double C11244 = t[639];
    const double C9342 = C11244 + (zAB * C10957);
    const double C10105 = t[573];
    const double C970 = C9342 + (xAB * C10105);
    const double C29561 = t[257];
    const double C30493 = t[270];
    const double C38014 = t[105];
    const double C38058 = t[74];
    const double C36049 = (C38058 - (((C29561 * C28166) * cnst12) +
                                     ((C30493 * C38014) * cnst202))) *
                          C35944;
    const double C36154 = C36049 * cnst175;
    const double C34325 = t[364];
    const double C28811 = ((C36154 - ((C26349 * C28176) * cnst12)) -
                           ((C34325 * C36030) * cnst40)) *
                          p;
    const double C26379 = t[578];
    const double C28822 = t[191];
    const double C28612 =
        (((C28822 - ((C26379 * C28354) * cnst4)) - (C28811 * cnst4)) * p) *
        cnst4;
    const double C23642 = t[109];
    const double C28710 = t[630];
    const double C11252 =
        ((cnst4455 - ((C23642 * C28354) * cnst4)) + C28710) - C28612;
    const double C9350 = C11252 + (zAB * C10973);
    const double C10114 = t[567];
    const double C977 = C9350 + (xAB * C10114);
    gz[19] += (cnst2275 * C970) - (cnst2275 * C977);
    const double C12282 = t[196];
    const double C12379 = t[158];
    const double C10339 = C12282 + (yAB * C12379);
    const double C11053 = t[650];
    const double C1180 = (C11244 + (yAB * C11053)) + (xAB * C10339);
    const double C12297 = t[305];
    const double C12394 = t[284];
    const double C10348 = C12297 + (yAB * C12394);
    const double C11069 = t[904];
    const double C1187 = (C11252 + (yAB * C11069)) + (xAB * C10348);
    gz[79] += (cnst2275 * C1180) - (cnst2275 * C1187);
    const double C13783 = t[629];
    const double C7522 = C11252 - C13783;
    const double C5620 = C7522 + (zAB * C7275);
    const double C6388 = t[534];
    gy[16] += cnst1 * (C5620 + (xAB * C6388));
    const double C8595 = t[306];
    const double C8692 = t[285];
    const double C6622 = C8595 + (yAB * C8692);
    const double C7371 = t[905];
    gy[76] += cnst1 * ((C7522 + (yAB * C7371)) + (xAB * C6622));
    const double C11372 = t[688];
    const double C12232 = t[684];
    const double C10096 = C11372 + (yAB * C12232);
    const double C17020 = t[251];
    const double C38055 = t[435];
    const double C17416 =
        C38055 - (((C17020 * C28166) * cnst12) + ((C29561 * C38014) * cnst202));
    const double C37115 = (C17416 * p) * cnst4;
    const double cnst3249 = t[607];
    const double C13247 = (cnst3249 - ((C16115 * C28354) * cnst4)) - C37115;
    const double C28435 = t[924];
    const double C7226 = (C28435 - ((C18406 * C28358) * cnst4)) - C28612;
    const double C11036 = C7226 - C13247;
    const double C11037 = t[894];
    const double C9183 = C11036 + (yAB * C11037);
    gz[1] += cnst1 * (C9183 + (xAB * C10096));
    const double C7602 = t[860];
    const double C7691 = t[863];
    const double C5719 = C7691 + (yAB * C7602);
    const double C28723 = C24226 * cnst2;
    const double C24243 = t[50];
    const double C28715 = t[21];
    const double C35948 = t[18];
    const double C19150 =
        ((3 * C28715) - ((C24243 * C28354) * cnst4)) - (C35948 * C28723);
    const double C28492 = C19150 * cnst2;
    const double C19134 = t[541];
    const double C7594 = t[65];
    const double C5822 =
        ((C28492 - ((C19134 * C28353) * cnst4)) - C28616) + (yAB * C7594);
    const double C450 = C5822 + (xAB * C5719);
    const double C3424 = t[855];
    const double C3513 = t[99];
    const double C1660 = C3513 + (yAB * C3424);
    const double C23124 = t[621];
    const double C28671 = C23124 * cnst2;
    const double C36118 = t[623];
    const double C36286 = (C23124 - C36118) * cnst52;
    const double C34057 = t[622];
    const double C34993 = t[631];
    const double cnst4635 =
        (-(((C34057 * C28171) * cnst12) + ((C34993 * C36028) * cnst40))) *
        C36028;
    const double C25988 = t[624];
    const double C28884 =
        ((C36286 - (((C25988 * C28171) * cnst12) + (cnst4635 * cnst40))) * p) *
        cnst4;
    const double cnst4640 =
        (((C28671 - ((C25988 * C28354) * cnst4)) - C28884) * p) * cnst4;
    const double C18310 = t[97];
    const double cnst4185 = t[898];
    const double C3664 =
        ((3 * cnst4185) - ((C18310 * C28353) * cnst4)) - cnst4640;
    const double C203 = (C3664 + (yAB * C3416)) + (xAB * C1660);
    const double res13 = (cnst2275 * C203) - (cnst2275 * C450);
    gz[100] += res13;
    gx[101] += res13;
    gy[103] += res13;
    const double C6326 = t[359];
    const double C870 = C5822 + (yAB * C6326);
    const double C8455 = t[39];
    const double C833 =
        (C3664 + (xAB * C3513)) + (xAB * (C3513 + (xAB * C8455)));
    const double res14 = (cnst2275 * C833) - (cnst2275 * C870);
    gz[20] += res14;
    gx[21] += res14;
    gy[23] += res14;
    const double C11308 = t[542];
    const double C12172 = t[532];
    const double C10064 = C11308 + (yAB * C12172);
    const double C9147 = C10972 + (yAB * C10973);
    const double C935 = C9147 + (xAB * C10064);
    const double C11292 = t[577];
    const double C12157 = t[572];
    const double C10056 = C11292 + (yAB * C12157);
    const double C13219 = t[576];
    const double C26032 = t[96];
    const double cnst3126 = t[575];
    const double C10956 =
        ((cnst3126 - ((C13219 * C28353) * cnst4)) + C28683) -
        ((((C28890 - ((C26032 * C28353) * cnst4)) - C28884) * p) * cnst4);
    const double C9138 = C10956 + (yAB * C10957);
    const double C928 = C9138 + (xAB * C10056);
    gz[4] += (cnst2275 * C928) - (cnst2275 * C935);
    const double C3832 = t[594];
    const double C4693 = t[592];
    const double C2564 = C3832 + (yAB * C4693);
    const double C3496 = cnst4540 + C10956;
    const double C3497 = t[627];
    const double C1650 = C3496 + (yAB * C3497);
    gx[3] += cnst1 * (C1650 + (xAB * C2564));
    const double C29711 = t[756];
    const double C30541 = t[766];
    const double C36181 = t[458];
    const double cnst4680 = ((C36181 - ((C29711 * C28166) * cnst12)) -
                             ((C30541 * C36024) * cnst40)) *
                            C36024;
    const double C29986 = t[460];
    const double C30537 = t[457];
    const double cnst4687 =
        (-(((C29986 * C28166) * cnst12) + ((C30537 * C38014) * cnst202))) *
        C35944;
    const double C17564 = t[759];
    const double cnst4692 =
        ((cnst4687 * cnst175) - ((C17564 * C28166) * cnst12)) -
        (cnst4680 * cnst40);
    const double C36247 = t[785];
    const double C28403 = ((cnst4692 + C36247) * p) * cnst4;
    const double C16517 = t[177];
    const double C28400 = t[731];
    const double cnst4694 =
        (((C28400 - ((C16517 * C28358) * cnst4)) - C28403) * p) * cnst4;
    const double C23590 = t[179];
    const double C28197 = t[385];
    const double cnst1268 = t[156];
    const double C3560 =
        ((cnst1268 - ((C23590 * C28358) * cnst4)) + C28197) - cnst4694;
    const double C13342 = t[526];
    const double C11116 = C3560 - C13342;
    const double C11117 = t[668];
    const double C9228 = C11116 + (zAB * C11117);
    const double C10424 = t[765];
    gz[93] += cnst1 * (C9228 + (xAB * C10424));
    const double C3768 = t[819];
    const double C4633 = t[705];
    const double C2532 = C3768 + (yAB * C4633);
    const double C13152 = t[815];
    const double cnst4698 = C13152 * cnst4;
    const double C28184 = t[615];
    const double C28394 = 3 * C28184;
    const double C16130 = t[612];
    const double cnst4705 = C16130 * de;
    const double C29367 = t[709];
    const double C30328 = t[716];
    const double cnst4715 =
        (-(((C29367 * C28171) * cnst12) + ((C30328 * C36028) * cnst40))) *
        C36028;
    const double C15827 = t[711];
    const double C36242 = t[733];
    const double C28388 =
        ((C36242 - (((C15827 * C28171) * cnst12) + (cnst4715 * cnst40))) * p) *
        cnst4;
    const double C15871 = t[817];
    const double cnst4721 =
        (((C28394 - ((cnst4705 + (C15871 * C28353)) * cnst4)) - C28388) * p) *
        cnst4;
    const double C13148 = t[614];
    const double C13153 = t[818];
    const double C3432 =
        ((cnst4698 - (((C13148 * de) + (C13153 * C28353)) * cnst4)) + C28184) -
        cnst4721;
    const double C3433 = t[713];
    const double C1614 = C3432 + (yAB * C3433);
    const double C924 = C1614 + (xAB * C2532);
    const double C3784 = t[831];
    const double C4648 = t[672];
    const double C2540 = C3784 + (yAB * C4648);
    const double C29581 = t[824];
    const double C30410 = t[832];
    const double C36176 = t[549];
    const double cnst4738 = ((C36176 - ((C29581 * C28166) * cnst12)) -
                             ((C30410 * C36024) * cnst40)) *
                            C36024;
    const double C29764 = t[551];
    const double C30406 = t[548];
    const double cnst4745 =
        (-(((C29764 * C28166) * cnst12) + ((C30406 * C38014) * cnst202))) *
        C35944;
    const double C16836 = t[827];
    const double cnst4750 =
        ((cnst4745 * cnst175) - ((C16836 * C28166) * cnst12)) -
        (cnst4738 * cnst40);
    const double C36245 = t[865];
    const double C28396 = ((cnst4750 + C36245) * p) * cnst4;
    const double C16194 = t[258];
    const double cnst4752 =
        (((C28394 - ((C16194 * C28354) * cnst4)) - C28396) * p) * cnst4;
    const double C18341 = t[260];
    const double C3448 =
        ((cnst1682 - ((C18341 * C28354) * cnst4)) + C28184) - cnst4752;
    const double C3449 = t[677];
    const double C1623 = C3448 + (yAB * C3449);
    const double C931 = C1623 + (xAB * C2540);
    gx[4] += (cnst2275 * C924) - (cnst2275 * C931);
    const double C7578 = t[847];
    const double C8440 = t[673];
    const double C6318 = C7578 + (yAB * C8440);
    const double C7242 = C3448 - C13148;
    const double C7243 = t[678];
    const double C5403 = C7242 + (yAB * C7243);
    gy[0] += cnst1 * (C5403 + (xAB * C6318));
    const double C4232 = t[763];
    const double C4885 = t[662];
    const double C2884 = C4232 + (zAB * C4885);
    const double C4498 = t[770];
    const double C4788 = t[652];
    const double C2598 = C4498 + (zAB * C4788);
    const double C1260 = t[403];
    const double C1267 = t[412];
    gx[82] += (3 * (C2598 + (yAB * C2884))) - ((1.5 * C1267) + (1.5 * C1260));
    const double C4326 = t[780];
    const double C5143 = t[774];
    const double C3172 = C4326 + (zAB * C5143);
    const double C1470 = t[416];
    const double C1477 = t[422];
    gx[42] += (3 * (C2598 + (xAB * C3172))) - ((1.5 * C1477) + (1.5 * C1470));
    const double C22735 = t[462];
    const double C32286 = t[459];
    const double C36165 = t[767];
    const double C36275 = t[886];
    const double C22393 = ((C36165 - ((C22735 * C28171) * cnst12)) -
                           ((C32286 * C36028) * cnst40)) +
                          C36275;
    const double C28663 = (C22393 * p) * cnst4;
    const double C22378 = t[317];
    const double C28661 = t[747];
    const double cnst4786 =
        (((C28661 - ((C22378 * C28358) * cnst4)) - C28663) * p) * cnst4;
    const double C24443 = t[334];
    const double C28481 = t[438];
    const double cnst2102 = t[324];
    const double C7754 =
        ((cnst2102 - ((C24443 * C28358) * cnst4)) + C28481) - cnst4786;
    const double C14288 = t[437];
    const double C11564 = C7754 - C14288;
    const double C11565 = t[694];
    const double C9543 = C11564 + (zAB * C11565);
    const double C10720 = t[477];
    gz[31] += cnst1 * (C9543 + (yAB * C10720));
    const double C7994 = t[449];
    const double C8647 = t[442];
    const double C6646 = C7994 + (zAB * C8647);
    const double C8260 = t[464];
    const double C8550 = t[452];
    const double C6360 = C8260 + (zAB * C8550);
    const double C1262 = t[501];
    const double C1269 = t[492];
    gy[82] += (3 * (C6360 + (yAB * C6646))) - ((1.5 * C1269) + (1.5 * C1262));
    const double C8088 = t[475];
    const double C8905 = t[469];
    const double C6934 = C8088 + (zAB * C8905);
    const double C1472 = t[512];
    const double C1479 = t[510];
    gy[42] += (3 * (C6360 + (xAB * C6934))) - ((1.5 * C1479) + (1.5 * C1472));
    const double cnst4807 = C17020 * de;
    const double C19165 = t[740];
    const double C35947 = t[25];
    const double C36099 = t[742];
    const double C21918 = -(((C19165 * C28166) * cnst12) + (C35947 * C36099));
    const double C19535 = t[917];
    const double C28466 = t[686];
    const double C19015 =
        ((3 * C28466) - ((cnst4807 + (C19535 * C28354)) * cnst4)) -
        ((C21918 * p) * cnst4);
    const double C18437 = t[919];
    const double C18453 = t[916];
    const double cnst1731 = t[254];
    const double C7546 =
        (((C18453 * cnst4) - ((cnst1731 + (C18437 * C28354)) * cnst4)) +
         C28466) -
        ((C19015 * p) * cnst4);
    const double C8410 = t[920];
    const double C6302 = C7546 + (yAB * C8410);
    const double C18144 = t[925];
    const double cnst4820 = C18144 * cnst4;
    const double C28642 = 3 * C28435;
    const double cnst4827 = C17416 * de;
    const double C31942 = t[741];
    const double C32764 = t[750];
    const double cnst4837 =
        (-(((C31942 * C28166) * cnst12) + ((C32764 * C36024) * cnst40))) *
        C36024;
    const double C36273 = t[749];
    const double C28644 =
        ((C36273 - (((C21918 * C28166) * cnst12) + (cnst4837 * cnst40))) * p) *
        cnst4;
    const double C21288 = t[927];
    const double C28610 =
        (((C28642 - ((cnst4827 + (C21288 * C28354)) * cnst4)) - C28644) * p) *
        cnst4;
    const double C18376 = t[928];
    const double C7210 =
        ((cnst4820 - (((C13247 * de) + (C18376 * C28354)) * cnst4)) + C28435) -
        C28610;
    const double C7211 = t[929];
    const double C5385 = C7210 + (yAB * C7211);
    const double C933 = C5385 + (xAB * C6302);
    const double C13909 = t[253];
    const double C3816 = t[261];
    const double C7530 = C13909 + C3816;
    const double C8395 = t[239];
    const double C6294 = C7530 + (yAB * C8395);
    const double C31310 = t[110];
    const double C36104 = t[116];
    const double C36172 = t[192];
    const double C31806 =
        (C36172 - ((C31310 * C28171) * cnst12)) - (C35952 * C36104);
    const double C18718 = t[112];
    const double C31801 = t[582];
    const double cnst4861 =
        (((C31801 * C35944) * cnst175) - ((C18718 * C28171) * cnst12)) -
        ((C31806 * C36028) * cnst40);
    const double C36271 = t[124];
    const double C20971 = cnst4861 + C36271;
    const double C36173 = t[633];
    const double cnst4870 = ((C36173 - ((C31729 * C28171) * cnst12)) -
                             ((C32671 * C36028) * cnst40)) *
                            C36028;
    const double C38018 = t[47];
    const double cnst4877 =
        (-(((C29363 * C28171) * cnst12) + ((C30324 * C38018) * cnst202))) *
        C35944;
    const double cnst4882 =
        ((cnst4877 * cnst175) - ((C20927 * C28171) * cnst12)) -
        (cnst4870 * cnst40);
    const double C28636 = ((cnst4882 + C36270) * p) * cnst4;
    const double cnst3414 = t[670];
    const double C7194 =
        ((cnst3414 - ((C18341 * C28353) * cnst4)) + C28435) -
        ((((C28642 - ((C20971 * C28353) * cnst4)) - C28636) * p) * cnst4);
    const double C5376 = C7194 + (yAB * C7195);
    const double C926 = C5376 + (xAB * C6294);
    gy[4] += (cnst2275 * C926) - (cnst2275 * C933);
    const double C4678 = t[240];
    const double C2556 = C3816 + (yAB * C4678);
    const double C3480 = C7194 - C13247;
    const double C1641 = C3480 + (yAB * C3481);
    gx[0] += cnst1 * (C1641 + (xAB * C2556));
    const double C15793 = t[371];
    const double C37075 = t[373];
    const double cnst4889 = ((C15793 * C28358) + C37075) * cnst4;
    const double C23204 = t[852];
    const double C28673 = t[31];
    const double cnst166 = t[38];
    const double C10880 = (C28673 - ((C23204 * C28354) * cnst4)) - cnst166;
    const double C7186 = cnst4889 + C10880;
    const double C5476 = C7371 + (zAB * C7186);
    const double C15746 = t[518];
    const double C37074 = t[521];
    const double cnst4897 = ((C15746 * C28358) + C37074) * cnst4;
    const double C28672 = t[91];
    const double cnst773 = t[98];
    const double C10872 = (C28672 - ((C23188 * C28354) * cnst4)) - cnst773;
    const double C7178 = cnst4897 + C10872;
    const double C37121 = C15746 * cnst2;
    const double C16443 = t[520];
    const double C37118 = t[525];
    const double C13690 = (C37121 - ((C16443 * C28358) * cnst4)) - C37118;
    const double C23866 = t[154];
    const double C28708 = C23866 * cnst2;
    const double C28872 = t[126];
    const double C11204 = (C28708 - ((C23704 * C28354) * cnst4)) - C28872;
    const double C7474 = C11204 - C13690;
    const double C247 = (C7474 + (zAB * C7178)) + (xAB * C5476);
    const double C16818 = t[232];
    const double C37092 = t[275];
    const double cnst4911 = ((C16818 * C28358) + C37092) * cnst4;
    const double C19062 = t[52];
    const double C19149 = t[22];
    const double C11316 =
        (((C19149 * cnst4) - ((C19062 * C28354) * cnst4)) + C28715) -
        (C35948 * C28492);
    const double C7618 = cnst4911 + C11316;
    const double C7803 = t[564];
    const double C5782 = C7803 + (zAB * C7618);
    const double C5878 = t[555];
    const double C499 = C5878 + (xAB * C5782);
    gy[116] += (cnst2275 * C247) - (cnst2275 * C499);
    const double C1087 =
        (C7474 + (xAB * C7371)) + (xAB * (C7371 + (xAB * C8692)));
    const double C6621 = t[566];
    const double C1129 = C6621 + (yAB * C6622);
    gy[96] += (cnst2275 * C1087) - (cnst2275 * C1129);
    const double C37070 = t[599];
    const double cnst4929 = ((C15793 * C28354) + C37070) * cnst4;
    const double C28425 = t[130];
    const double cnst1201 = t[133];
    const double C7135 = (C28425 - ((C23204 * C28358) * cnst4)) - cnst1201;
    const double C10948 = cnst4929 + C7135;
    const double C9184 = C11037 + (yAB * C10948);
    const double C37069 = t[609];
    const double cnst4937 = ((C15746 * C28354) + C37069) * cnst4;
    const double C28424 = t[136];
    const double cnst1210 = t[139];
    const double C7127 = (C28424 - ((C23188 * C28358) * cnst4)) - cnst1210;
    const double C10940 = cnst4937 + C7127;
    const double C16176 = t[608];
    const double C37114 = t[613];
    const double C13584 = (C37121 - ((C16176 * C28354) * cnst4)) - C37114;
    const double C28457 = t[113];
    const double C7402 = (C28457 - ((C18310 * C28358) * cnst4)) - C28872;
    const double C11188 = C7402 - C13584;
    const double C207 = (C11188 + (yAB * C10940)) + (xAB * C9184);
    const double C17005 = t[249];
    const double C37128 = C17005 * cnst2;
    const double C17998 = t[182];
    const double C13924 =
        ((C17998 * cnst4) - ((C16818 * C28354) * cnst4)) - (C35948 * C37128);
    const double C19000 = t[279];
    const double C28467 = C19000 * cnst2;
    const double C28628 = t[325];
    const double C7570 = (C28467 - ((C19062 * C28358) * cnst4)) - C28628;
    const double C11380 = C7570 - C13924;
    const double C38021 = t[250];
    const double cnst3240 = t[602];
    const double C16975 =
        (3 * cnst3240) - (((C17005 * C28171) * cnst12) + (C35952 * C38021));
    const double C37124 = t[556];
    const double C14113 =
        ((3 * C37124) - ((C17005 * C28354) * cnst4)) - ((C16975 * p) * cnst4);
    const double C19182 = t[483];
    const double C28476 = C19182 * cnst2;
    const double C28630 = t[562];
    const double C7659 = (C28476 - ((C19150 * C28358) * cnst4)) - C28630;
    const double C11469 = C7659 - C14113;
    const double C9490 = C11469 + (yAB * C11380);
    const double C16990 =
        -(((C16975 * C28166) * cnst12) + ((C29764 * C38014) * cnst202));
    const double C37093 = C16990 * p;
    const double cnst3037 = t[544];
    const double C14428 =
        ((3 * cnst3037) - ((C17020 * C28354) * cnst4)) - (C37093 * cnst4);
    const double C28490 = t[918];
    const double C28634 = t[554];
    const double C7834 = (C28490 - ((C19134 * C28358) * cnst4)) - C28634;
    const double C9592 = (C7834 - C14428) + (yAB * C11372);
    const double C459 = C9592 + (xAB * C9490);
    gz[101] += (cnst2275 * C207) - (cnst2275 * C459);
    const double C837 =
        (C11188 + (xAB * C11037)) + (xAB * (C11037 + (xAB * C12232)));
    const double C879 = C9592 + (yAB * C10096);
    gz[21] += (cnst2275 * C837) - (cnst2275 * C879);
    const double C11820 = t[229];
    const double C12637 = t[220];
    const double C10680 = C11820 + (zAB * C12637);
    const double C11484 = t[809];
    const double C11485 = t[588];
    const double C9498 = C11484 + (zAB * C11485);
    const double C1516 = C9498 + (yAB * C10680);
    const double C14899 = t[223];
    const double C8133 = t[335];
    const double C11835 = C14899 + C8133;
    const double C12652 = t[326];
    const double C10688 = C11835 + (zAB * C12652);
    const double C28729 = t[808];
    const double C28909 = 3 * C28729;
    const double C24770 = t[302];
    const double C34476 = t[301];
    const double C36159 = t[69];
    const double C36288 = t[56];
    const double C27237 = ((C36159 - ((C24770 * C28176) * cnst12)) -
                           ((C34476 * C36030) * cnst40)) +
                          C36288;
    const double C27207 = t[553];
    const double C34530 = t[550];
    const double C36161 = t[833];
    const double C27222 = ((C36161 - ((C27207 * C28176) * cnst12)) -
                           ((C34530 * C36030) * cnst40)) +
                          C36289;
    const double C28907 = (C27222 * p) * cnst4;
    const double cnst2723 = t[467];
    const double C11500 =
        ((cnst2723 - ((C24443 * C28354) * cnst4)) + C28729) -
        ((((C28909 - ((C27237 * C28354) * cnst4)) - C28907) * p) * cnst4);
    const double C11501 = t[563];
    const double C9507 = C11500 + (zAB * C11501);
    const double C1523 = C9507 + (yAB * C10688);
    gz[34] += (cnst2275 * C1516) - (cnst2275 * C1523);
    const double C14320 = t[800];
    const double C7802 = C11500 - C14320;
    const double C5781 = C7802 + (zAB * C7803);
    const double C6958 = t[336];
    gy[31] += cnst1 * (C5781 + (yAB * C6958));
    const double C25572 = t[28];
    const double C25658 = t[187];
    const double cnst3467 = t[701];
    const double C23545 =
        -(((cnst3467 + (C25572 * C28358)) + (C25658 * p)) * cnst4);
    const double C25036 = t[227];
    const double C33831 = t[806];
    const double C25308 =
        -(((C25036 * C28166) * cnst12) + ((C33831 * C36024) * cnst40));
    const double C28759 = C25308 * cnst2;
    const double C28766 = t[531];
    const double cnst2417 = t[392];
    const double C24016 =
        (C28766 - ((cnst2417 + (C25658 * C28358)) * cnst4)) - (C35948 * C28759);
    const double C28713 = C24016 * cnst4;
    const double cnst3003 = t[530];
    const double C12187 =
        (C28766 - ((((-cnst3003) * de) + (C23545 * C28358)) * cnst4)) -
        (p * C28713);
    const double C15539 = t[183];
    const double C28770 = t[188];
    const double cnst5050 =
        ((C23545 * cnst2) - (((C15539 * de) + (C24016 * C28358)) * cnst4)) +
        C28770;
    const double C24874 = t[224];
    const double C26567 = t[146];
    const double C36116 = t[226];
    const double C36140 = t[45];
    const double cnst1249 = t[148];
    const double C25141 =
        ((C36140 - ((C24874 * C28176) * cnst12)) - (C35955 * C36116)) +
        ((C26567 - cnst1249) * cnst12);
    const double C33709 = t[225];
    const double C33911 = t[147];
    const double C36126 = t[805];
    const double C36171 = t[101];
    const double cnst1439 = t[185];
    const double C33938 =
        ((C36171 - ((C33709 * C28176) * cnst12)) - (C35955 * C36126)) +
        ((C33911 - cnst1439) * cnst12);
    const double C28929 = t[6];
    const double C36121 = (C33938 * C28929) * cnst40;
    const double C25483 = -(((C25141 * C28171) * cnst12) + (C35952 * C36121));
    const double C35673 = t[34];
    const double C36132 = t[59];
    const double C36193 = t[388];
    const double C35770 =
        (C36193 - ((C35673 * C28176) * cnst12)) - (C35955 * C36132);
    const double cnst5084 = (C35770 * C28929) * cnst40;
    const double C35437 = t[802];
    const double C35764 = t[48];
    const double cnst5091 =
        (((C35764 * C35944) * cnst175) - ((C35437 * C28176) * cnst12)) -
        (C35955 * cnst5084);
    const double C36298 = t[57];
    const double C35520 = cnst5091 + C36298;
    const double C36130 = (C35520 * C28929) * cnst40;
    const double C34847 = t[184];
    const double C34861 = t[804];
    const double C36188 = t[208];
    const double cnst3828 = t[803];
    const double C35184 =
        ((C36188 - ((C34861 * C28176) * cnst12)) - (C35955 * C36130)) +
        ((C34847 - cnst3828) * cnst12);
    const double C36128 = (C35184 * C28929) * cnst40;
    const double C34596 = -(((C33938 * C28171) * cnst12) + (C35952 * C36128));
    const double cnst5100 = (C34596 * C28929) * cnst40;
    const double C27750 = -(((C25483 * C28166) * cnst12) + (C35947 * cnst5100));
    const double C28824 = t[189];
    const double cnst2458 = t[397];
    const double C25007 = (C28824 - ((cnst2458 + (C25308 * C28358)) * cnst4)) -
                          ((C27750 * p) * cnst4);
    const double C12312 = cnst5050 - ((C25007 * p) * cnst4);
    const double C10123 = C12312 + (zAB * C12187);
    const double C24046 = t[29];
    const double C24683 = t[299];
    const double cnst3854 = t[814];
    const double C23529 =
        -(((cnst3854 + (C24046 * C28358)) + (C24683 * p)) * cnst4);
    const double C36293 = (C33709 - C36126) * cnst52;
    const double C35114 = -(((C34861 * C28171) * cnst12) + (C35952 * C36130));
    const double C34296 =
        C36293 - (((C33831 * C28171) * cnst12) + ((C35114 * C36028) * cnst40));
    const double cnst5131 = (C34296 * C28929) * cnst40;
    const double C24408 = t[807];
    const double C27035 = -(((C24408 * C28166) * cnst12) + (C35947 * cnst5131));
    const double C28714 = t[536];
    const double cnst2775 = t[482];
    const double C24108 = (C28714 - ((cnst2775 + (C24683 * C28358)) * cnst4)) -
                          ((C27035 * p) * cnst4);
    const double cnst3012 = t[535];
    const double C11324 =
        (C28714 - ((((-cnst3012) * de) + (C23529 * C28358)) * cnst4)) -
        ((C24108 * p) * cnst4);
    const double C14533 = t[545];
    const double C28741 = t[546];
    const double cnst5141 =
        ((C23529 * cnst2) - (((C14533 * de) + (C24108 * C28358)) * cnst4)) +
        C28741;
    const double C36296 = (C33938 - C36128) * cnst52;
    const double C35818 = t[58];
    const double C35908 = t[362];
    const double C36195 = t[400];
    const double cnst5153 = ((C36195 - ((C35818 * C28176) * cnst12)) -
                             ((C35908 * C36030) * cnst40)) *
                            C36030;
    const double C35881 = t[210];
    const double cnst5160 =
        (((C35881 * C35944) * cnst175) - ((C35770 * C28176) * cnst12)) -
        (cnst5153 * cnst40);
    const double C36299 = t[361];
    const double C35784 = cnst5160 + C36299;
    const double C35600 = ((C36217 - ((C35520 * C28176) * cnst12)) -
                           ((C35784 * C36030) * cnst40)) +
                          ((C35437 - cnst5084) * cnst12);
    const double cnst5172 =
        (-(((C35184 * C28171) * cnst12) + ((C35600 * C36028) * cnst40))) *
        C36028;
    const double C34638 =
        C36296 - (((C34596 * C28171) * cnst12) + (cnst5172 * cnst40));
    const double C36290 = (C25141 - C36121) * cnst52;
    const double C27437 =
        C36290 - (((C25483 * C28171) * cnst12) + (C35952 * cnst5100));
    const double C28913 =
        ((-(((C27437 * C28166) * cnst12) + ((C34638 * C36024) * cnst40))) * p) *
        cnst4;
    const double C28843 = t[300];
    const double cnst2839 = t[487];
    const double C28883 =
        (((C28843 - ((cnst2839 + (C27035 * C28358)) * cnst4)) - C28913) * p) *
        cnst4;
    const double C11644 = cnst5141 - C28883;
    const double C9616 = C11644 + (zAB * C11324);
    const double C1012 = t[584];
    const double C1019 = t[569];
    gz[7] += (3 * (C9616 + (yAB * C10123))) - ((1.5 * C1019) + (1.5 * C1012));
    const double C25830 = t[186];
    const double C28753 = t[228];
    const double C28797 = t[570];
    const double cnst2401 = t[391];
    const double C24581 =
        (C28797 - ((cnst2401 + (C25830 * C28358)) * cnst4)) - (C35948 * C28753);
    const double C15717 = t[218];
    const double C26306 = t[17];
    const double cnst3460 = t[700];
    const double cnst5203 =
        ((-(((cnst3460 + (C26306 * C28358)) + (C25830 * p)) * cnst4)) * cnst2) -
        (((C15717 * de) + (C24581 * C28358)) * cnst4);
    const double C28765 = C25483 * cnst2;
    const double C28838 = t[321];
    const double cnst2442 = t[395];
    const double C24565 =
        (C28838 - ((cnst2442 + (C25036 * C28358)) * cnst4)) - (C35948 * C28765);
    const double C28775 = t[219];
    const double C12667 = (cnst5203 + C28775) - ((C24565 * p) * cnst4);
    const double C24061 = t[20];
    const double C24425 = t[298];
    const double cnst3847 = t[812];
    const double C24123 =
        -(((cnst3847 + (C24061 * C28358)) + (C24425 * p)) * cnst4);
    const double cnst2932 = t[502];
    const double C24124 =
        (C28715 - ((cnst2932 + (C24425 * C28358)) * cnst4)) - (C35948 * C28729);
    const double C14336 = t[557];
    const double C28730 = t[558];
    const double cnst5225 =
        ((C24123 * cnst2) - (((C14336 * de) + (C24124 * C28358)) * cnst4)) +
        C28730;
    const double cnst2098 = t[322];
    const double cnst2955 = t[507];
    const double C24476 =
        (cnst2098 - ((cnst2955 + (C24408 * C28358)) * cnst4)) -
        ((C27437 * p) * cnst4);
    const double C11517 = cnst5225 - ((C24476 * p) * cnst4);
    const double C10645 = C11517 + (yAB * C12667);
    const double C10356 = C11644 + (yAB * C12312);
    const double C1432 = t[591];
    const double C1439 = t[587];
    gz[27] += (3 * (C10356 + (xAB * C10645))) - ((1.5 * C1439) + (1.5 * C1432));
    const double C24045 = t[574];
    const double C11300 =
        (C28715 - ((C24045 * C28353) * cnst4)) - (p * cnst3126);
    const double C3840 = cnst4911 + C11300;
    const double C4025 = t[596];
    const double C2011 = C4025 + (zAB * C3840);
    const double C37095 = t[278];
    const double cnst5244 = ((C17005 * C28358) + C37095) * cnst4;
    const double C28724 = t[51];
    const double C28891 = t[62];
    const double cnst491 = t[55];
    const double C13972 = (C28724 - (C28353 * cnst491)) - C28891;
    const double C24244 = t[858];
    const double C11389 =
        (C28724 - ((C24244 * C28353) * cnst4)) - ((C13972 * p) * cnst4);
    const double C3929 = cnst5244 + C11389;
    const double C17474 = t[263];
    const double C37125 = t[436];
    const double C14624 = (C37128 - ((C17474 * C28358) * cnst4)) - C37125;
    const double C28743 = C24770 * cnst2;
    const double C24771 = t[87];
    const double cnst689 = t[78];
    const double C11676 = (C28743 - ((C24771 * C28353) * cnst4)) - cnst689;
    const double C4184 = C11676 - C14624;
    const double C532 = (C4184 + (zAB * C3929)) + (yAB * C2011);
    const double C23141 = t[90];
    const double C12980 =
        ((3 * C28673) - ((C23141 * C28353) * cnst4)) - (C35948 * C28671);
    const double C12996 = t[665];
    const double C13091 = t[659];
    const double C10863 =
        (((C13091 * cnst4) - ((C12996 * C28353) * cnst4)) + C28673) -
        ((C12980 * p) * cnst4);
    const double C3407 = cnst4889 + C10863;
    const double C3593 = t[651];
    const double C1705 = C3593 + (zAB * C3407);
    const double C1850 = t[641];
    const double C280 = C1850 + (yAB * C1705);
    gx[108] += (cnst2275 * C280) - (cnst2275 * C532);
    const double C3139 = t[597];
    const double C1372 = (C4184 + (yAB * C4025)) + (yAB * C3139);
    const double C3752 = t[640];
    const double C4818 = t[197];
    const double C5173 = t[221];
    const double C1330 =
        (C3752 + (xAB * C4818)) + (xAB * (C4818 + (xAB * C5173)));
    gx[48] += (cnst2275 * C1330) - (cnst2275 * C1372);
    const double C37089 = t[233];
    const double cnst5283 = ((C16818 * C28353) + C37089) * cnst4;
    const double C28216 = t[83];
    const double C28380 = t[84];
    const double C3808 = (C28216 - ((C24045 * C28358) * cnst4)) - C28380;
    const double C11364 = cnst5283 + C3808;
    const double C37090 = t[252];
    const double cnst5290 = ((C17005 * C28353) + C37090) * cnst4;
    const double C28225 = t[85];
    const double C28382 = t[88];
    const double C3897 = (C28225 - ((C24244 * C28358) * cnst4)) - C28382;
    const double C11453 = cnst5290 + C3897;
    const double C9481 = C11453 + (yAB * C11364);
    const double C14382 = (C37128 - ((C17020 * C28353) * cnst4)) - C37115;
    const double C28239 = t[68];
    const double C4072 = (C28239 - ((C13972 * C28358) * cnst4)) - cnst689;
    const double C11356 = t[605];
    const double C9584 = (C4072 - C14382) + (yAB * C11356);
    const double C452 = C9584 + (xAB * C9481);
    const double C15808 = t[141];
    const double C12896 =
        ((C15808 * cnst4) - ((C15793 * C28353) * cnst4)) - (C35948 * C37121);
    const double C12901 = t[173];
    const double C28170 = C12901 * cnst2;
    const double C28361 = t[157];
    const double C3373 = (C28170 - ((C12996 * C28358) * cnst4)) - C28361;
    const double C10931 = C3373 - C12896;
    const double C11021 = t[611];
    const double C9175 = C11021 + (yAB * C10931);
    const double C38015 = t[519];
    const double cnst2293 = t[372];
    const double C15761 = ((3 * (C15793 - cnst2293)) * cnst52) -
                          (((C15746 * C28166) * cnst12) + (C35947 * C38015));
    const double C37116 = t[643];
    const double C12878 =
        ((3 * C37116) - ((C15746 * C28353) * cnst4)) - ((C15761 * p) * cnst4);
    const double C12884 = t[376];
    const double C28169 = C12884 * cnst2;
    const double C28360 = t[649];
    const double C3365 = (C28169 - ((C12980 * C28358) * cnst4)) - C28360;
    const double C10923 = C3365 - C12878;
    const double C16659 =
        -(((C15761 * C28171) * cnst12) + ((C29363 * C38018) * cnst202));
    const double C37068 = C16659 * p;
    const double cnst3304 = t[628];
    const double C13538 =
        ((3 * cnst3304) - ((C16176 * C28353) * cnst4)) - (C37068 * cnst4);
    const double C13121 = t[625];
    const double C28206 = t[703];
    const double C28375 = t[638];
    const double C3640 = (C28206 - ((C13121 * C28358) * cnst4)) - C28375;
    const double C11180 = C3640 - C13538;
    const double C200 = (C11180 + (yAB * C10923)) + (xAB * C9175);
    gz[103] += (cnst2275 * C200) - (cnst2275 * C452);
    const double C10088 = t[606];
    const double C872 = C9584 + (yAB * C10088);
    const double C12217 = t[601];
    const double C830 =
        (C11180 + (xAB * C11021)) + (xAB * (C11021 + (xAB * C12217)));
    gz[23] += (cnst2275 * C830) - (cnst2275 * C872);
    const double C11740 = t[295];
    const double C10400 = C11740 + (zAB * C12394);
    const double C11068 = t[912];
    const double C9201 = C11068 + (zAB * C11069);
    const double C1229 = C9201 + (xAB * C10400);
    const double C14778 = t[168];
    const double C4264 = t[180];
    const double C11724 = C14778 + C4264;
    const double C10392 = C11724 + (zAB * C12379);
    const double C28696 = t[911];
    const double C28896 = 3 * C28696;
    const double C34173 = t[193];
    const double C36202 = t[117];
    const double C36287 = t[94];
    const double C26119 = ((C36202 - ((C23866 * C28176) * cnst12)) -
                           ((C34173 * C36030) * cnst40)) +
                          C36287;
    const double C26075 = t[637];
    const double C34159 = t[634];
    const double C26090 = ((C36201 - ((C26075 * C28176) * cnst12)) -
                           ((C34159 * C36030) * cnst40)) +
                          C36286;
    const double C28887 = (C26090 * p) * cnst4;
    const double cnst3394 = t[660];
    const double C11052 =
        ((cnst3394 - ((C23590 * C28353) * cnst4)) + C28696) -
        ((((C28896 - ((C26119 * C28353) * cnst4)) - C28887) * p) * cnst4);
    const double C9192 = C11052 + (zAB * C11053);
    const double C1222 = C9192 + (xAB * C10392);
    gz[94] += (cnst2275 * C1222) - (cnst2275 * C1229);
    const double C13476 = t[908];
    const double C3592 = C11052 - C13476;
    const double C1704 = C3592 + (zAB * C3593);
    const double C2900 = t[181];
    gx[93] += cnst1 * (C1704 + (xAB * C2900));
    const double C17489 = t[264];
    const double cnst5387 = C17489 * de;
    const double C22147 = t[743];
    const double C32206 = t[751];
    const double cnst5397 =
        ((-(((C22147 * C28166) * cnst12) + ((C32206 * C36024) * cnst40))) * p) *
        cnst4;
    const double C22017 = t[484];
    const double C28493 = t[689];
    const double C28494 =
        (((3 * C28493) - ((cnst5387 + (C22017 * C28354)) * cnst4)) - cnst5397) *
        p;
    const double C19460 = t[485];
    const double C28464 = t[478];
    const double cnst1802 = t[267];
    const double C7874 =
        ((C28464 - ((cnst1802 + (C19460 * C28354)) * cnst4)) + C28493) -
        (C28494 * cnst4);
    const double C5846 = C7874 + (zAB * C7546);
    const double C6352 = t[921];
    const double C1017 = C5846 + (yAB * C6352);
    const double C14518 = t[266];
    const double C4128 = t[273];
    const double C7866 = C14518 + C4128;
    const double C5838 = C7866 + (zAB * C7530);
    const double C1010 = C5838 + (yAB * C6343);
    gy[9] += (cnst2275 * C1010) - (cnst2275 * C1017);
    const double C7739 = t[745];
    const double C8890 = t[505];
    const double C6874 = C7739 + (yAB * C8890);
    const double C6585 = C7874 + (yAB * C8535);
    const double C1437 = C6585 + (xAB * C6874);
    const double C7723 = t[280];
    const double C8875 = t[276];
    const double C6865 = C7723 + (yAB * C8875);
    const double C6576 = C7866 + (yAB * C8520);
    const double C1430 = C6576 + (xAB * C6865);
    gy[29] += (cnst2275 * C1430) - (cnst2275 * C1437);
    const double C15179 = t[204];
    const double C4514 = t[215];
    const double C12006 = C15179 + C4514;
    const double C10104 = C12006 + (zAB * C12282);
    const double C1264 = C10104 + (yAB * C10392);
    const double C8284 = t[319];
    const double C12014 = C15179 + C8284;
    const double C10113 = C12014 + (zAB * C12297);
    const double C1271 = C10113 + (yAB * C10400);
    gz[84] += (cnst2275 * C1264) - (cnst2275 * C1271);
    const double C1474 = C10104 + (xAB * C10680);
    const double C1481 = C10113 + (xAB * C10688);
    gz[44] += (cnst2275 * C1474) - (cnst2275 * C1481);
    const double C4663 = t[600];
    const double C2599 = C4788 + (zAB * C4663);
    const double C3465 = t[610];
    const double C3736 = t[656];
    const double C1834 = C3736 + (zAB * C3465);
    const double C966 = t[720];
    const double C973 = t[699];
    gx[17] += (3 * (C1834 + (xAB * C2599))) - ((1.5 * C973) + (1.5 * C966));
    const double C2833 = C4788 + (yAB * C4885);
    const double C1176 = t[727];
    const double C1183 = t[722];
    const double C3561 = t[667];
    gx[77] += (3 * ((C3736 + (yAB * C3561)) + (xAB * C2833))) -
              ((1.5 * C1183) + (1.5 * C1176));
    const double C1686 = C3560 + (zAB * C3561);
    const double C1218 = t[736];
    const double C1225 = t[729];
    gx[92] += (3 * (C1686 + (xAB * C2884))) - ((1.5 * C1225) + (1.5 * C1218));
    const double C7755 = t[693];
    const double C5754 = C7754 + (zAB * C7755);
    const double C1514 = t[738];
    const double C1521 = t[754];
    gy[32] += (3 * (C5754 + (yAB * C6934))) - ((1.5 * C1521) + (1.5 * C1514));
    const double C9229 = C11117 + (zAB * C10931);
    const double C23609 = t[152];
    const double cnst2309 = t[375];
    const double C23253 =
        (C28673 - ((cnst2309 + (C23609 * C28358)) * cnst4)) - (C35948 * C28696);
    const double cnst5454 = C23253 * cnst4;
    const double cnst3582 = t[724];
    const double C23237 = (C28672 - ((cnst3582 + (C23866 * C28358)) * cnst4)) -
                          ((C26119 * p) * cnst4);
    const double C16688 =
        -(((C15761 * C28176) * cnst12) + ((C29363 * C38020) * cnst202));
    const double cnst5468 = C16688 * de;
    const double C28855 =
        (((C28671 - ((cnst5468 + (C26075 * C28358)) * cnst4)) - C28887) * p) *
        cnst4;
    const double C11228 =
        ((1.5 * cnst5454) - ((C23237 * C28353) * cnst4)) - C28855;
    const double C242 = (C11228 + (zAB * C10923)) + (xAB * C9229);
    const double C11549 = t[784];
    const double C9535 = C11549 + (zAB * C11364);
    const double C9632 = t[794];
    const double C494 = C9632 + (xAB * C9535);
    gz[118] += (cnst2275 * C242) - (cnst2275 * C494);
    const double C12439 = t[663];
    const double C1082 =
        (C11228 + (xAB * C11117)) + (xAB * (C11117 + (xAB * C12439)));
    const double C10374 = t[796];
    const double C10375 = t[664];
    const double C1124 = C10374 + (yAB * C10375);
    gz[98] += (cnst2275 * C1082) - (cnst2275 * C1124);
    const double C9374 = t[658];
    const double C284 = C9374 + (yAB * C9229);
    const double C37101 = t[265];
    const double cnst5489 = ((C17474 * C28353) + C37101) * cnst4;
    const double C14566 = t[70];
    const double C28244 = C14566 * cnst2;
    const double C28385 = t[352];
    const double cnst4036 = t[859];
    const double C4168 =
        ((cnst4036 - ((C24771 * C28358) * cnst4)) + C28244) - C28385;
    const double C11708 = cnst5489 + C4168;
    const double C536 = (C11708 + (zAB * C11453)) + (yAB * C9535);
    gz[108] += (cnst2275 * C284) - (cnst2275 * C536);
    const double C11276 = t[657];
    const double C12342 = t[653];
    const double C12697 = t[775];
    const double C1334 =
        (C11276 + (xAB * C12342)) + (xAB * (C12342 + (xAB * C12697)));
    const double C10663 = t[795];
    const double C1376 = (C11708 + (yAB * C11549)) + (yAB * C10663);
    gz[48] += (cnst2275 * C1334) - (cnst2275 * C1376);
    const double C12948 = t[675];
    const double C28357 = t[238];
    const double C3356 = (C28170 - ((C12948 * C28354) * cnst4)) - C28357;
    const double C7152 = C3356 - C12896;
    const double C5404 = C7243 + (yAB * C7152);
    const double C18080 = t[111];
    const double C12932 =
        ((3 * C28425) - ((C18080 * C28353) * cnst4)) - (C35948 * C28423);
    const double C3348 = (C28169 - ((C12932 * C28354) * cnst4)) - C28356;
    const double C7144 = C3348 - C12878;
    const double cnst3500 = t[707];
    const double C18128 = (C28424 - ((cnst3500 + (C18718 * C28354)) * cnst4)) -
                          ((C20971 * p) * cnst4);
    const double cnst5524 = C16659 * de;
    const double C28604 =
        (((C28423 - ((cnst5524 + (C20927 * C28354)) * cnst4)) - C28636) * p) *
        cnst4;
    const double C7410 =
        ((1.5 * cnst4820) - ((C18128 * C28353) * cnst4)) - C28604;
    const double C191 = (C7410 + (yAB * C7144)) + (xAB * C5404);
    const double C14022 = t[66];
    const double C28224 = t[864];
    const double C19183 =
        ((3 * C28216) - ((C14022 * C28354) * cnst4)) - (C35948 * C28224);
    const double cnst5540 = C19183 * cnst2;
    const double C18984 = t[247];
    const double C20510 = t[234];
    const double C3792 =
        (((C20510 * cnst4) - ((C18984 * C28354) * cnst4)) + C28216) -
        (C35948 * cnst5540);
    const double C7586 = cnst5283 + C3792;
    const double C14004 = t[826];
    const double C36048 = t[825];
    const double C36244 = t[77];
    const double C17038 =
        (4 * C36244) - (((C14004 * C28171) * cnst12) + (C35952 * C36048));
    const double C19166 =
        ((4 * C28225) - ((C14004 * C28354) * cnst4)) - ((C17038 * p) * cnst4);
    const double cnst1716 = t[248];
    const double C3881 =
        (((3 * cnst1716) - ((C19183 * C28354) * cnst4)) + C28225) -
        ((C19166 * p) * cnst4);
    const double C7675 = cnst5290 + C3881;
    const double C5710 = C7675 + (yAB * C7586);
    const double C36252 = t[72];
    const double C29823 = (4 * C36252) - (((C29581 * C28171) * cnst12) +
                                          ((C30410 * C36028) * cnst40));
    const double C29874 = (4 * C38058) - (((C29764 * C28171) * cnst12) +
                                          ((C30406 * C38018) * cnst202));
    const double C36160 = (C29874 * C35944) * cnst175;
    const double cnst5589 = ((C36160 - ((C17038 * C28166) * cnst12)) -
                             ((C29823 * C36024) * cnst40)) *
                            p;
    const double cnst3924 = t[823];
    const double cnst5591 =
        (((2 * cnst3924) - ((C16836 * C28354) * cnst4)) - (cnst5589 * cnst4)) *
        p;
    const double C19184 = t[829];
    const double C4064 =
        (((1.5 * cnst3414) - ((C19184 * C28354) * cnst4)) + C28239) -
        (cnst5591 * cnst4);
    const double C5814 = (C4064 - C14382) + (yAB * C7578);
    const double C443 = C5814 + (xAB * C5710);
    gy[100] += (cnst2275 * C191) - (cnst2275 * C443);
    const double C821 =
        (C7410 + (xAB * C7243)) + (xAB * (C7243 + (xAB * C8440)));
    const double C863 = C5814 + (yAB * C6318);
    gy[20] += (cnst2275 * C821) - (cnst2275 * C863);
    const double C7339 = t[523];
    const double C5458 = C7339 + (zAB * C7152);
    const double C5604 = t[681];
    const double C275 = C5604 + (yAB * C5458);
    const double C7771 = t[849];
    const double C5764 = C7771 + (zAB * C7586);
    const double C28337 =
        (-(((C17038 * C28176) * cnst12) + ((C29823 * C36030) * cnst40))) * p;
    const double C17068 = t[834];
    const double cnst707 = t[86];
    const double cnst5622 =
        ((((2 * cnst707) - ((C17068 * C28354) * cnst4)) - (C28337 * cnst4)) *
         p) *
        cnst4;
    const double C19710 = t[842];
    const double cnst1788 = t[262];
    const double C4160 =
        (((3 * cnst1788) - ((C19710 * C28354) * cnst4)) + C28244) - cnst5622;
    const double C7938 = cnst5489 + C4160;
    const double C527 = (C7938 + (zAB * C7675)) + (yAB * C5764);
    gy[105] += (cnst2275 * C275) - (cnst2275 * C527);
    const double C7506 = t[680];
    const double C8565 = t[426];
    const double C8920 = t[429];
    const double C1325 =
        (C7506 + (xAB * C8565)) + (xAB * (C8565 + (xAB * C8920)));
    const double C6892 = t[850];
    const double C1367 = (C7938 + (yAB * C7771)) + (yAB * C6892);
    gy[45] += (cnst2275 * C1325) - (cnst2275 * C1367);
    const double C3800 = t[604];
    const double C4120 = t[793];
    const double C2092 = C4120 + (zAB * C3800);
    const double C1008 = t[822];
    const double C1015 = t[837];
    gx[7] += (3 * (C2092 + (yAB * C2599))) - ((1.5 * C1015) + (1.5 * C1008));
    const double C3993 = t[783];
    const double C3121 = C3993 + (yAB * C5143);
    const double C2832 = C4120 + (yAB * C4788);
    const double C1428 = t[841];
    const double C1435 = t[846];
    gx[27] += (3 * (C2832 + (xAB * C3121))) - ((1.5 * C1435) + (1.5 * C1428));
    const double C24858 = t[162];
    const double C28253 = t[773];
    const double C11780 = -(((C24858 * C28354) + C28253) * cnst4);
    const double C14932 = t[758];
    const double C28256 = C14932 * cnst2;
    const double C14950 = t[160];
    const double C28246 = t[81];
    const double C25142 =
        ((3 * C28246) - ((C14950 * C28358) * cnst4)) - (C35948 * C28256);
    const double C28255 = t[779];
    const double C11959 = -(((C25142 * C28354) + C28255) * cnst4);
    const double C9832 = C11959 + (zAB * C11780);
    const double cnst5658 = C25142 * cnst2;
    const double C11865 = t[349];
    const double C25484 = t[778];
    const double C28383 = t[787];
    const double C9978 =
        ((cnst5658 - ((C25484 * C28354) * cnst4)) - C28383) + (zAB * C11865);
    const double C287 = t[857];
    const double C534 = t[867];
    const double res15 =
        (3 * (C9978 + (yAB * C9832))) - ((1.5 * C534) + (1.5 * C287));
    gx[56] += res15;
    gz[55] += res15;
    gy[58] += res15;
    const double C10704 = t[350];
    const double C1337 = t[868];
    const double C1374 = t[869];
    const double res16 =
        (3 * (C9978 + (zAB * C10704))) - ((1.5 * C1374) + (1.5 * C1337));
    gx[36] += res16;
    gz[35] += res16;
    gy[38] += res16;
    const double C3992 = t[788];
    const double C1992 = C3992 + (zAB * C3993);
    const double C1512 = t[873];
    const double C1519 = t[876];
    gx[32] += (3 * (C1992 + (yAB * C3172))) - ((1.5 * C1519) + (1.5 * C1512));
    const double C9544 = C11565 + (zAB * C11380);
    const double C9640 = t[692];
    const double C501 = C9640 + (xAB * C9544);
    const double C11133 = t[883];
    const double C9238 = C11133 + (zAB * C10948);
    const double C37087 = t[655];
    const double cnst5685 = ((C16443 * C28354) + C37087) * cnst4;
    const double C18805 = t[118];
    const double C28460 = C18805 * cnst2;
    const double cnst2225 = t[356];
    const double cnst4024 = t[854];
    const double C7450 =
        ((cnst4024 - ((C23704 * C28358) * cnst4)) + C28460) - cnst2225;
    const double C11236 = cnst5685 + C7450;
    const double C249 = (C11236 + (zAB * C10940)) + (xAB * C9238);
    gz[116] += (cnst2275 * C249) - (cnst2275 * C501);
    const double C10383 = t[696];
    const double C10384 = t[903];
    const double C1131 = C10383 + (yAB * C10384);
    const double C12454 = t[443];
    const double C1089 =
        (C11236 + (xAB * C11133)) + (xAB * (C11133 + (xAB * C12454)));
    gz[96] += (cnst2275 * C1089) - (cnst2275 * C1131);
    const double cnst5699 = C24124 * cnst4;
    const double cnst3629 = t[739];
    const double C24306 = (C28724 - ((cnst3629 + (C24770 * C28358)) * cnst4)) -
                          ((C27237 * p) * cnst4);
    const double C22575 =
        -(((C16975 * C28176) * cnst12) + ((C29764 * C38020) * cnst202));
    const double cnst5713 = C22575 * de;
    const double C28877 =
        (((C28723 - ((cnst5713 + (C27207 * C28358)) * cnst4)) - C28907) * p) *
        cnst4;
    const double C11716 =
        ((1.5 * cnst5699) - ((C24306 * C28354) * cnst4)) - C28877;
    const double C543 = (C11716 + (zAB * C11469)) + (yAB * C9544);
    const double C9382 = t[902];
    const double C291 = C9382 + (yAB * C9238);
    gz[106] += (cnst2275 * C291) - (cnst2275 * C543);
    const double C10672 = t[695];
    const double C1383 = (C11716 + (yAB * C11565)) + (yAB * C10672);
    const double C11284 = t[901];
    const double C12357 = t[453];
    const double C12712 = t[470];
    const double C1341 =
        (C11284 + (xAB * C12357)) + (xAB * (C12357 + (xAB * C12712)));
    gz[46] += (cnst2275 * C1341) - (cnst2275 * C1383);
    const double cnst3415 = t[671];
    const double C7538 = (C28467 - ((C18984 * C28353) * cnst4)) - cnst3415;
    const double C3824 = C7538 - C13924;
    const double cnst3943 = t[830];
    const double C7627 = (C28476 - ((C19183 * C28353) * cnst4)) - cnst3943;
    const double C3913 = C7627 - C14113;
    const double C1948 = C3913 + (yAB * C3824);
    const double cnst5737 = C14428 * de;
    const double C4080 =
        (cnst5540 - ((cnst5737 + (C19184 * C28353)) * cnst4)) - cnst4752;
    const double C2052 = C4080 + (yAB * C3816);
    const double C441 = C2052 + (xAB * C1948);
    const double C13044 = t[669];
    const double C7101 =
        (((C13044 * cnst4) - ((C12948 * C28353) * cnst4)) + C28425) -
        ((C12932 * p) * cnst4);
    const double C3390 = cnst4929 + C7101;
    const double C1642 = C3481 + (yAB * C3390);
    const double C20868 =
        (4 * C36271) - (((C18063 * C28166) * cnst12) + (C35947 * C36095));
    const double C12916 =
        ((4 * C28424) - ((C18063 * C28353) * cnst4)) - ((C20868 * p) * cnst4);
    const double cnst3422 = t[676];
    const double C7093 =
        (((3 * cnst3422) - ((C12932 * C28353) * cnst4)) + C28424) -
        ((C12916 * p) * cnst4);
    const double C3382 = cnst4937 + C7093;
    const double C36279 = t[120];
    const double C31743 = (4 * C36279) - (((C31729 * C28166) * cnst12) +
                                          ((C32671 * C36024) * cnst40));
    const double C38064 = t[122];
    const double C29378 = (4 * C38064) - (((C29363 * C28166) * cnst12) +
                                          ((C30324 * C38014) * cnst202));
    const double C36147 = (C29378 * C35944) * cnst175;
    const double C28541 = ((C36147 - ((C20868 * C28171) * cnst12)) -
                           ((C31743 * C36028) * cnst40)) *
                          p;
    const double C28173 =
        (((2 * cnst4354) - ((C20927 * C28353) * cnst4)) - (C28541 * cnst4)) * p;
    const double C28355 = C28173 * cnst4;
    const double C7386 =
        (((1.5 * cnst1682) - ((C12933 * C28353) * cnst4)) + C28457) - C28355;
    const double C3648 = C7386 - C13584;
    const double C189 = (C3648 + (yAB * C3382)) + (xAB * C1642);
    gx[100] += (cnst2275 * C189) - (cnst2275 * C441);
    const double C861 = C2052 + (yAB * C2556);
    const double C819 =
        (C3648 + (xAB * C3481)) + (xAB * (C3481 + (xAB * C4678)));
    gx[20] += (cnst2275 * C819) - (cnst2275 * C861);
    const double C4009 = t[281];
    const double C2002 = C4009 + (zAB * C3824);
    const double C2100 = t[274];
    const double C483 = C2100 + (xAB * C2002);
    const double C1696 = C3577 + (zAB * C3390);
    const double C28543 =
        (-(((C20868 * C28176) * cnst12) + ((C31743 * C36030) * cnst40))) * p;
    const double cnst5826 =
        (((2 * cnst1206) - ((C21014 * C28353) * cnst4)) - (C28543 * cnst4)) * p;
    const double cnst2895 = t[494];
    const double C7434 =
        (((3 * cnst2895) - ((C13464 * C28353) * cnst4)) + C28460) -
        (cnst5826 * cnst4);
    const double C3696 = cnst5685 + C7434;
    const double C231 = (C3696 + (zAB * C3382)) + (xAB * C1696);
    gx[115] += (cnst2275 * C231) - (cnst2275 * C483);
    const double C2841 = t[283];
    const double C1113 = C2841 + (yAB * C2842);
    const double C1071 =
        (C3696 + (xAB * C3577)) + (xAB * (C3577 + (xAB * C4900)));
    gx[95] += (cnst2275 * C1071) - (cnst2275 * C1113);
    const double C8425 = t[683];
    const double C6361 = C8550 + (zAB * C8425);
    const double C7227 = t[893];
    const double C7498 = t[900];
    const double C5596 = C7498 + (zAB * C7227);
    gy[17] += (3 * (C5596 + (xAB * C6361))) - ((1.5 * C975) + (1.5 * C968));
    const double C6595 = C8550 + (yAB * C8647);
    const double C7323 = t[882];
    gy[77] += (3 * ((C7498 + (yAB * C7323)) + (xAB * C6595))) -
              ((1.5 * C1185) + (1.5 * C1178));
    const double C37094 = C22575 * p;
    const double cnst3794 = t[791];
    const double C14609 =
        ((3 * cnst3794) - ((C17474 * C28354) * cnst4)) - (C37094 * cnst4);
    const double C28495 = t[503];
    const double cnst3982 = t[835];
    const double C7914 = (C28495 - ((C19710 * C28353) * cnst4)) - cnst3982;
    const double C4176 = C7914 - C14609;
    const double C525 = (C4176 + (zAB * C3913)) + (yAB * C2002);
    const double C273 = C1842 + (yAB * C1696);
    gx[105] += (cnst2275 * C273) - (cnst2275 * C525);
    const double C3130 = t[282];
    const double C1365 = (C4176 + (yAB * C4009)) + (yAB * C3130);
    const double C5158 = t[277];
    const double C1323 =
        (C3744 + (xAB * C4803)) + (xAB * (C4803 + (xAB * C5158)));
    gx[45] += (cnst2275 * C1323) - (cnst2275 * C1365);
    const double C5862 = t[848];
    const double C485 = C5862 + (xAB * C5764);
    const double C37073 = C16688 * p;
    const double cnst4181 = t[895];
    const double C13628 =
        ((3 * cnst4181) - ((C16443 * C28353) * cnst4)) - (C37073 * cnst4);
    const double C28209 = t[377];
    const double C3680 = (C28209 - ((C13464 * C28354) * cnst4)) - C28376;
    const double C7458 = C3680 - C13628;
    const double C233 = (C7458 + (zAB * C7144)) + (xAB * C5458);
    gy[115] += (cnst2275 * C233) - (cnst2275 * C485);
    const double C6603 = t[851];
    const double C6604 = t[682];
    const double C1115 = C6603 + (yAB * C6604);
    const double C8662 = t[423];
    const double C1073 =
        (C7458 + (xAB * C7339)) + (xAB * (C7339 + (xAB * C8662)));
    gy[95] += (cnst2275 * C1073) - (cnst2275 * C1115);
    const double C20063 = t[444];
    const double C28507 = C20063 * cnst2;
    const double C20080 = t[288];
    const double C28497 = t[128];
    const double C25174 =
        ((3 * C28497) - ((C20080 * C28358) * cnst4)) - (C35948 * C28507);
    const double C28763 = C25174 * cnst2;
    const double C11772 = t[339];
    const double C25235 = t[448];
    const double cnst4174 = t[888];
    const double C9930 =
        ((C28763 - ((C25235 * C28353) * cnst4)) - cnst4174) + (zAB * C11772);
    const double res17 =
        (3 * (C9930 + (xAB * C9832))) - ((1.5 * C492) + (1.5 * C245));
    gy[68] += res17;
    gz[65] += res17;
    gx[66] += res17;
    const double C10416 = t[340];
    const double res18 =
        (3 * (C9930 + (zAB * C10416))) - ((1.5 * C1122) + (1.5 * C1085));
    gy[88] += res18;
    gz[85] += res18;
    gx[86] += res18;
    const double C7322 = t[889];
    const double C5448 = C7322 + (zAB * C7323);
    gy[92] += (3 * (C5448 + (xAB * C6646))) - ((1.5 * C1227) + (1.5 * C1220));
    const double C27177 =
        (4 * C36288) - (((C24226 * C28171) * cnst12) + (C35952 * C36120));
    const double C19229 =
        ((4 * C28724) - ((C24226 * C28354) * cnst4)) - ((C27177 * p) * cnst4);
    const double C28472 = t[53];
    const double C11405 =
        (((3 * C28472) - ((C19150 * C28354) * cnst4)) + C28724) -
        ((C19229 * p) * cnst4);
    const double C7707 = cnst5244 + C11405;
    const double C5728 = C7707 + (yAB * C7618);
    const double cnst5936 = ((C17020 * C28358) + C37101) * cnst4;
    const double C24596 = t[54];
    const double C28738 = C24596 * cnst2;
    const double C36294 = t[360];
    const double C34503 = (4 * C36294) - (((C34266 * C28171) * cnst12) +
                                          ((C35086 * C36028) * cnst40));
    const double cnst5958 =
        ((-(((C27177 * C28166) * cnst12) + ((C34503 * C36024) * cnst40))) * p) *
        cnst4;
    const double cnst5959 =
        ((((2 * cnst491) - ((C26979 * C28354) * cnst4)) - cnst5958) * p) *
        cnst4;
    const double cnst3445 = t[690];
    const double C11588 =
        (((3 * cnst3445) - ((C19134 * C28354) * cnst4)) + C28738) - cnst5959;
    const double C5830 = (cnst5936 + C11588) + (yAB * C7610);
    const double C457 = C5830 + (xAB * C5728);
    const double C5422 = C7275 + (yAB * C7186);
    const double cnst5966 = ((C16176 * C28358) + C37087) * cnst4;
    const double C23779 = t[92];
    const double C28705 = C23779 * cnst2;
    const double C28615 = t[366];
    const double C11156 =
        ((cnst4024 - ((C18310 * C28354) * cnst4)) + C28705) - C28615;
    const double C7426 = cnst5966 + C11156;
    const double C205 = (C7426 + (yAB * C7178)) + (xAB * C5422);
    gy[101] += (cnst2275 * C205) - (cnst2275 * C457);
    const double C877 = C5830 + (yAB * C6334);
    const double C835 =
        (C7426 + (xAB * C7275)) + (xAB * (C7275 + (xAB * C8470)));
    gy[21] += (cnst2275 * C835) - (cnst2275 * C877);
    const double C23421 = t[32];
    const double C23956 = t[190];
    const double cnst3478 = t[702];
    const double C23386 =
        -(((cnst3478 + (C23421 * C28358)) + (C23956 * p)) * cnst4);
    const double cnst5997 =
        ((-(((C34861 * C28166) * cnst12) + (C35947 * C36130))) * C36024) *
        cnst40;
    const double C23591 = t[910];
    const double C33710 = t[909];
    const double cnst6005 =
        ((C23591 * C28171) * cnst12) +
        (((C36293 - (((C33710 * C28166) * cnst12) + cnst5997)) * C36028) *
         cnst40);
    const double C26409 = -cnst6005;
    const double cnst2428 = t[393];
    const double C23483 = (C28684 - ((cnst2428 + (C23956 * C28358)) * cnst4)) -
                          ((C26409 * p) * cnst4);
    const double C10989 =
        (C28684 - ((((-cnst3275) * de) + (C23386 * C28358)) * cnst4)) -
        ((C23483 * p) * cnst4);
    const double cnst6013 =
        ((C23386 * cnst2) - (((C13783 * de) + (C23483 * C28358)) * cnst4)) +
        C28710;
    const double cnst6023 =
        (-(((C35184 * C28166) * cnst12) + ((C35600 * C36024) * cnst40))) *
        C36024;
    const double C34380 = -(((C33938 * C28166) * cnst12) + (C35947 * C36128));
    const double C34423 =
        C36296 - (((C34380 * C28166) * cnst12) + (cnst6023 * cnst40));
    const double C25395 = -(((C25141 * C28166) * cnst12) + (C35947 * C36121));
    const double cnst6041 = (C34380 * C28929) * cnst40;
    const double C26666 =
        C36290 - (((C25395 * C28166) * cnst12) + (C35947 * cnst6041));
    const double C28901 =
        ((-(((C26666 * C28171) * cnst12) + ((C34423 * C36028) * cnst40))) * p) *
        cnst4;
    const double C28874 =
        (((C28822 - ((cnst2468 + (C26409 * C28358)) * cnst4)) - C28901) * p) *
        cnst4;
    const double C11260 = cnst6013 - C28874;
    const double C9358 = C11260 + (zAB * C10989);
    gz[17] += (3 * (C9358 + (xAB * C10123))) - ((1.5 * C977) + (1.5 * C970));
    const double C25744 = t[149];
    const double C28744 = t[287];
    const double C28806 = t[27];
    const double cnst2298 = t[374];
    const double C23735 =
        (C28806 - ((cnst2298 + (C25744 * C28358)) * cnst4)) - (C35948 * C28744);
    const double C15629 = t[145];
    const double C25959 = t[26];
    const double cnst4230 = t[915];
    const double cnst6064 =
        ((-(((cnst4230 + (C25959 * C28358)) + (C25744 * p)) * cnst4)) * cnst2) -
        (((C15629 * de) + (C23735 * C28358)) * cnst4);
    const double C28761 = C25395 * cnst2;
    const double C24859 = t[286];
    const double C28814 = t[151];
    const double cnst2350 = t[384];
    const double C23719 =
        (C28814 - ((cnst2350 + (C24859 * C28358)) * cnst4)) - (C35948 * C28761);
    const double C28771 = t[150];
    const double C12409 = (cnst6064 + C28771) - ((C23719 * p) * cnst4);
    const double C10357 = C12312 + (yAB * C12409);
    const double C23157 = t[30];
    const double cnst4259 = t[922];
    const double C23252 =
        -(((cnst4259 + (C23157 * C28358)) + (C23609 * p)) * cnst4);
    const double C13493 = t[644];
    const double C28697 = t[645];
    const double cnst6083 =
        ((C23252 * cnst2) - (((C13493 * de) + (C23253 * C28358)) * cnst4)) +
        C28697;
    const double cnst1260 = t[153];
    const double C23657 =
        (cnst1260 - ((cnst2360 + (C23591 * C28358)) * cnst4)) -
        ((C26666 * p) * cnst4);
    const double C11085 = cnst6083 - ((C23657 * p) * cnst4);
    gz[77] += (3 * ((C11260 + (yAB * C11085)) + (xAB * C10357))) -
              ((1.5 * C1187) + (1.5 * C1180));
    const double C28836 = ((C36160 - ((C27177 * C28176) * cnst12)) -
                           ((C34503 * C36030) * cnst40)) *
                          p;
    const double cnst3093 = t[559];
    const double C28477 =
        (((2 * cnst3093) - ((C27207 * C28354) * cnst4)) - (C28836 * cnst4)) * p;
    const double C28629 = C28477 * cnst4;
    const double C19245 = t[561];
    const double C11684 =
        (((1.5 * cnst2102) - ((C19245 * C28354) * cnst4)) + C28743) - C28629;
    const double C7954 = C11684 - C14624;
    const double C541 = (C7954 + (zAB * C7707)) + (yAB * C5782);
    const double C289 = C5620 + (yAB * C5476);
    gy[106] += (cnst2275 * C289) - (cnst2275 * C541);
    const double C6910 = t[565];
    const double C1381 = (C7954 + (yAB * C7803)) + (yAB * C6910);
    const double C8950 = t[327];
    const double C1339 =
        (C7522 + (xAB * C8595)) + (xAB * (C8595 + (xAB * C8950)));
    gy[46] += (cnst2275 * C1339) - (cnst2275 * C1381);
    const double C1957 = C3929 + (yAB * C3840);
    const double C28895 = t[365];
    const double C11580 =
        ((cnst4036 - ((C13972 * C28353) * cnst4)) + C28738) -
        ((((cnst491 - ((C26349 * C28353) * cnst4)) - C28895) * p) * cnst4);
    const double C2060 = (cnst5936 + C11580) + (yAB * C3832);
    const double C448 = C2060 + (xAB * C1957);
    const double C1651 = C3497 + (yAB * C3407);
    const double C25929 =
        (4 * C36287) - (((C23124 * C28166) * cnst12) + (C35947 * C36118));
    const double C12964 =
        ((4 * C28672) - ((C23124 * C28353) * cnst4)) - ((C25929 * p) * cnst4);
    const double C28195 = t[666];
    const double C10855 =
        (((3 * C28195) - ((C12980 * C28353) * cnst4)) + C28672) -
        ((C12964 * p) * cnst4);
    const double C3399 = cnst4897 + C10855;
    const double C36295 = t[579];
    const double C34071 = (4 * C36295) - (((C34057 * C28166) * cnst12) +
                                          ((C34993 * C36024) * cnst40));
    const double cnst6172 =
        ((-(((C25929 * C28171) * cnst12) + ((C34071 * C36028) * cnst40))) * p) *
        cnst4;
    const double cnst743 = t[93];
    const double cnst6173 =
        ((((2 * cnst743) - ((C25988 * C28353) * cnst4)) - cnst6172) * p) *
        cnst4;
    const double cnst3116 = t[571];
    const double C11148 =
        (((3 * cnst3116) - ((C13121 * C28353) * cnst4)) + C28705) - cnst6173;
    const double C3656 = cnst5966 + C11148;
    const double C196 = (C3656 + (yAB * C3399)) + (xAB * C1651);
    gx[103] += (cnst2275 * C196) - (cnst2275 * C448);
    const double C868 = C2060 + (yAB * C2564);
    const double C826 =
        (C3656 + (xAB * C3497)) + (xAB * (C3497 + (xAB * C4693)));
    gx[23] += (cnst2275 * C826) - (cnst2275 * C868);
    const double C2108 = t[595];
    const double C490 = C2108 + (xAB * C2011);
    const double C28791 = ((C36147 - ((C25929 * C28176) * cnst12)) -
                           ((C34071 * C36030) * cnst40)) *
                          p;
    const double cnst3362 = t[646];
    const double C28178 =
        (((2 * cnst3362) - ((C26075 * C28353) * cnst4)) - (C28791 * cnst4)) * p;
    const double C28359 = C28178 * cnst4;
    const double C12981 = t[648];
    const double C11196 =
        (((1.5 * cnst1268) - ((C12981 * C28353) * cnst4)) + C28708) - C28359;
    const double C3704 = C11196 - C13690;
    const double C238 = (C3704 + (zAB * C3399)) + (xAB * C1705);
    gx[118] += (cnst2275 * C238) - (cnst2275 * C490);
    const double C2850 = t[598];
    const double C2851 = t[642];
    const double C1120 = C2850 + (yAB * C2851);
    const double C4915 = t[159];
    const double C1078 =
        (C3704 + (xAB * C3593)) + (xAB * (C3593 + (xAB * C4915)));
    gx[98] += (cnst2275 * C1078) - (cnst2275 * C1120);
    const double C9778 = C11865 + (yAB * C11780);
    const double C12030 = t[346];
    const double res19 = (3 * ((C12030 + (yAB * C11772)) + (xAB * C9778))) -
                         ((1.5 * C450) + (1.5 * C203));
    gz[50] += res19;
    gx[51] += res19;
    gy[53] += res19;
    const double C10131 = t[347];
    const double C10132 = t[49];
    const double res20 =
        (3 * (C10131 + (zAB * C10132))) - ((1.5 * C870) + (1.5 * C833));
    gz[10] += res20;
    gx[11] += res20;
    gy[13] += res20;
    const double C10072 = C11324 + (yAB * C12187);
    const double C23403 = t[35];
    const double cnst3864 = t[816];
    const double cnst6227 =
        (-(((cnst3864 + (C23403 * C28358)) + (C26379 * p)) * cnst4)) * C28358;
    const double cnst6237 = (C34861 - C36130) * cnst52;
    const double cnst6243 =
        (-(((C35520 * C28171) * cnst12) + ((C35784 * C36028) * cnst40))) *
        C36028;
    const double cnst6248 =
        (cnst6237 - (((C35114 * C28171) * cnst12) + (cnst6243 * cnst40))) *
        C36024;
    const double cnst6254 =
        ((-(((C34296 * C28166) * cnst12) + (cnst6248 * cnst40))) * C36024) *
        cnst40;
    const double C26394 = ((C24408 - cnst5131) * cnst52) -
                          (((C27035 * C28166) * cnst12) + cnst6254);
    const double cnst3896 = t[820];
    const double C23468 = (C28683 - ((cnst3896 + (C26379 * C28358)) * cnst4)) -
                          ((C26394 * p) * cnst4);
    const double C10988 = (C28683 - ((((-cnst4540) * de) + cnst6227) * cnst4)) -
                          ((C23468 * p) * cnst4);
    const double C9156 = C10988 + (yAB * C10989);
    gz[2] += (3 * (C9156 + (xAB * C10072))) - ((1.5 * C935) + (1.5 * C928));
    const double C2548 = C3800 + (yAB * C4663);
    const double C3464 = t[616];
    const double C1632 = C3464 + (yAB * C3465);
    gx[2] += (3 * (C1632 + (xAB * C2548))) - ((1.5 * C931) + (1.5 * C924));
    const double C7562 = t[687];
    const double C6310 = C7562 + (yAB * C8425);
    const double C5394 = C7226 + (yAB * C7227);
    gy[2] += (3 * (C5394 + (xAB * C6310))) - ((1.5 * C933) + (1.5 * C926));
    const double C17707 = t[164];
    const double C37131 = C17707 * cnst2;
    const double C17518 = t[143];
    const double C18028 = t[142];
    const double C14793 =
        ((C18028 * cnst4) - ((C17518 * C28358) * cnst4)) - (C35948 * C37131);
    const double C28745 = C24874 * cnst2;
    const double C24904 = t[329];
    const double cnst2724 = t[468];
    const double C11748 = (C28745 - ((C24904 * C28354) * cnst4)) - cnst2724;
    const double C8050 = C11748 - C14793;
    const double C38022 = t[165];
    const double C38054 = t[383];
    const double C17677 =
        (3 * C38054) - (((C17707 * C28176) * cnst12) + (C35955 * C38022));
    const double C37130 = t[382];
    const double C15074 =
        ((3 * C37130) - ((C17707 * C28358) * cnst4)) - ((C17677 * p) * cnst4);
    const double C28756 = C25141 * cnst2;
    const double cnst2735 = t[474];
    const double C11927 = (C28756 - ((C25174 * C28354) * cnst4)) - cnst2735;
    const double C8229 = C11927 - C15074;
    const double C6088 = C8229 + (zAB * C8050);
    const double C17692 =
        -(((C17677 * C28166) * cnst12) + ((C29986 * C38014) * cnst202));
    const double C37107 = C17692 * p;
    const double C17722 = t[166];
    const double cnst2668 = t[454];
    const double C15270 =
        ((3 * cnst2668) - ((C17722 * C28358) * cnst4)) - (C37107 * cnst4);
    const double cnst2719 = t[463];
    const double C12062 = (C28761 - ((C25235 * C28354) * cnst4)) - cnst2719;
    const double C8042 = t[296];
    const double C6184 = (zAB * C8042) - (C15270 - C12062);
    gy[66] += (3 * (C6184 + (xAB * C6088))) - ((1.5 * C499) + (1.5 * C247));
    const double C6670 = t[297];
    gy[86] += (3 * (C6184 + (zAB * C6670))) - ((1.5 * C1129) + (1.5 * C1087));
    const double C37104 = t[217];
    const double cnst6326 = ((C17518 * C28354) + C37104) * cnst4;
    const double C25787 = t[129];
    const double C8002 =
        (((C25787 * cnst4) - ((C24904 * C28358) * cnst4)) + C28497) -
        (C35948 * C28763);
    const double C11812 = cnst6326 + C8002;
    const double C11895 = t[476];
    const double C9796 = C11895 + (yAB * C11812);
    const double C11804 = t[450];
    const double C12046 = t[465];
    gz[51] += (3 * ((C12046 + (yAB * C11804)) + (xAB * C9796))) -
              ((1.5 * C459) + (1.5 * C207));
    const double C10149 = t[466];
    const double C10150 = t[685];
    gz[11] += (3 * (C10149 + (zAB * C10150))) - ((1.5 * C879) + (1.5 * C837));
    const double C17954 = t[201];
    const double cnst6352 = C17954 * de;
    const double C36142 = t[170];
    const double C36285 = t[801];
    const double C25124 =
        ((C36142 - ((C25141 * C28176) * cnst12)) - (C35955 * C36121)) +
        (3 * C36285);
    const double C36180 = t[175];
    const double C34394 =
        ((C36180 - ((C33938 * C28176) * cnst12)) - (C35955 * C36128)) +
        (3 * C36293);
    const double C36122 = (C34394 * C28929) * cnst40;
    const double C27793 = -(((C25124 * C28171) * cnst12) + (C35952 * C36122));
    const double C25067 =
        ((3 * C28753) - ((cnst6352 + (C25483 * C28358)) * cnst4)) -
        ((C27793 * p) * cnst4);
    const double cnst2108 = t[331];
    const double C11850 =
        (((C24581 * cnst4) - ((cnst2108 + (C24565 * C28358)) * cnst4)) +
         C28753) -
        ((C25067 * p) * cnst4);
    const double C10696 = C11850 + (zAB * C12667);
    const double C23046 = t[798];
    const double cnst6383 = C23046 * de;
    const double C36291 = (C25124 - C36122) * cnst52;
    const double C36190 = t[212];
    const double C35211 = ((C36190 - ((C35184 * C28176) * cnst12)) -
                           ((C35600 * C36030) * cnst40)) +
                          (3 * cnst6237);
    const double C34610 =
        -(((C34394 * C28171) * cnst12) + ((C35211 * C36028) * cnst40));
    const double C28840 = (C36291 - (((C27793 * C28171) * cnst12) +
                                     ((C34610 * C36028) * cnst40))) *
                          p;
    const double C28731 = ((C28909 - ((cnst6383 + (C27437 * C28358)) * cnst4)) -
                           (C28840 * cnst4)) *
                          p;
    const double C11516 =
        ((cnst5699 - (((C14320 * de) + (C24476 * C28358)) * cnst4)) + C28729) -
        (C28731 * cnst4);
    const double C9516 = C11516 + (zAB * C11517);
    gz[32] += (3 * (C9516 + (yAB * C10696))) - ((1.5 * C1523) + (1.5 * C1516));
    const double cnst3395 = t[661];
    const double C11732 = (C28745 - ((C24858 * C28353) * cnst4)) - cnst3395;
    const double C4272 = C11732 - C14793;
    const double cnst3714 = t[762];
    const double C11911 = (C28756 - ((C25142 * C28353) * cnst4)) - cnst3714;
    const double C4451 = C11911 - C15074;
    const double C2317 = C4451 + (zAB * C4272);
    const double C22816 =
        -(((C17677 * C28171) * cnst12) + ((C29986 * C38018) * cnst202));
    const double C37108 = C22816 * p;
    const double cnst2448 = t[396];
    const double C15361 =
        ((3 * cnst2448) - ((C17954 * C28358) * cnst4)) - (C37108 * cnst4);
    const double cnst3753 = t[769];
    const double C12102 = (C28765 - ((C25484 * C28353) * cnst4)) - cnst3753;
    const double C4356 = t[230];
    const double C2462 = (zAB * C4356) - (C15361 - C12102);
    gx[58] += (3 * (C2462 + (yAB * C2317))) - ((1.5 * C532) + (1.5 * C280));
    const double C3188 = t[231];
    gx[38] += (3 * (C2462 + (zAB * C3188))) - ((1.5 * C1372) + (1.5 * C1330));
    const double C37102 = t[144];
    const double cnst6443 = ((C17518 * C28353) + C37102) * cnst4;
    const double C25743 = t[82];
    const double C4240 =
        (((C25743 * cnst4) - ((C24858 * C28358) * cnst4)) + C28246) -
        (C35948 * cnst5658);
    const double C11796 = cnst6443 + C4240;
    const double C11880 = t[781];
    const double C9787 = C11880 + (yAB * C11796);
    const double C11788 = t[764];
    const double C12038 = t[771];
    gz[53] += (3 * ((C12038 + (yAB * C11788)) + (xAB * C9787))) -
              ((1.5 * C452) + (1.5 * C200));
    const double C10140 = t[772];
    const double C10141 = t[654];
    gz[13] += (3 * (C10140 + (zAB * C10141))) - ((1.5 * C872) + (1.5 * C830));
    const double cnst6469 = C17722 * de;
    const double C27694 = -(((C25124 * C28166) * cnst12) + (C35947 * C36122));
    const double C24919 =
        ((3 * C28744) - ((cnst6469 + (C25395 * C28358)) * cnst4)) -
        ((C27694 * p) * cnst4);
    const double cnst1301 = t[169];
    const double C11756 =
        (((C23735 * cnst4) - ((cnst1301 + (C23719 * C28358)) * cnst4)) +
         C28744) -
        ((C24919 * p) * cnst4);
    const double C10408 = C11756 + (zAB * C12409);
    const double C17911 = t[906];
    const double cnst6488 = C17911 * de;
    const double cnst6498 =
        (-(((C34394 * C28166) * cnst12) + ((C35211 * C36024) * cnst40))) *
        C36024;
    const double C28899 =
        ((C36291 - (((C27694 * C28166) * cnst12) + (cnst6498 * cnst40))) * p) *
        cnst4;
    const double C28868 =
        (((C28896 - ((cnst6488 + (C26666 * C28358)) * cnst4)) - C28899) * p) *
        cnst4;
    const double C11084 =
        ((cnst5454 - (((C13476 * de) + (C23657 * C28358)) * cnst4)) + C28696) -
        C28868;
    const double C9210 = C11084 + (zAB * C11085);
    gz[92] += (3 * (C9210 + (xAB * C10408))) - ((1.5 * C1229) + (1.5 * C1222));
    const double C7882 = t[691];
    const double C5854 = C7882 + (zAB * C7562);
    gy[7] += (3 * (C5854 + (yAB * C6361))) - ((1.5 * C1017) + (1.5 * C1010));
    const double C6883 = C7755 + (yAB * C8905);
    const double C6594 = C7882 + (yAB * C8550);
    gy[27] += (3 * (C6594 + (xAB * C6883))) - ((1.5 * C1437) + (1.5 * C1430));
    const double C17969 = t[202];
    const double cnst6528 = C17969 * de;
    const double cnst6538 =
        ((-(((C27793 * C28166) * cnst12) + ((C34610 * C36024) * cnst40))) * p) *
        cnst4;
    const double C28760 =
        (((3 * C28759) - ((cnst6528 + (C27750 * C28358)) * cnst4)) - cnst6538) *
        p;
    const double cnst1503 = t[205];
    const double C12022 =
        ((C28713 - ((cnst1503 + (C25007 * C28358)) * cnst4)) + C28759) -
        (C28760 * cnst4);
    const double C10122 = C12022 + (zAB * C12312);
    gz[82] += (3 * (C10122 + (yAB * C10408))) - ((1.5 * C1271) + (1.5 * C1264));
    gz[42] += (3 * (C10122 + (xAB * C10696))) - ((1.5 * C1481) + (1.5 * C1474));
    const double cnst0 = t[0];
    const double cnst6549 = 0.75 * cnst0;
    const double C3977 = t[843];
    const double C1984 = C3977 + (zAB * C3792);
    const double C511 = (C4160 + (zAB * C3881)) + (yAB * C1984);
    const double C13817 = t[813];
    const double C3776 =
        (C28216 - ((((-cnst5283) * de) + (C13817 * C28353)) * cnst4)) -
        (p * cnst4698);
    const double C3961 = t[838];
    const double C1975 = C3961 + (zAB * C3776);
    const double cnst6563 = C17005 * de;
    const double C28305 = t[255];
    const double C14023 = -(((cnst6563 + (C14022 * C28353)) + C28305) * cnst4);
    const double C14386 = t[67];
    const double C28395 = t[259];
    const double C14024 =
        (C28225 - ((cnst4807 + (C14386 * C28353)) * cnst4)) - C28395;
    const double C3865 =
        (C28225 - ((((-cnst5290) * de) + (C14023 * C28353)) * cnst4)) -
        ((C14024 * p) * cnst4);
    const double C28330 = t[268];
    const double cnst6585 =
        ((-cnst5489) * de) +
        ((-(((cnst3629 + (C14566 * C28353)) + C28330) * cnst4)) * C28353);
    const double C16935 = t[71];
    const double C28408 = t[272];
    const double cnst6593 =
        (((C28244 - ((cnst5387 + (C16935 * C28353)) * cnst4)) - C28408) * p) *
        cnst4;
    const double C4152 = (C28244 - (cnst6585 * cnst4)) - cnst6593;
    const double C504 = (C4152 + (zAB * C3865)) + (yAB * C1975);
    const double C3545 = t[522];
    const double C1678 = C3545 + (zAB * C3356);
    const double C1826 = t[698];
    const double C259 = C1826 + (yAB * C1678);
    const double C15797 = t[41];
    const double C28277 = t[80];
    const double cnst6603 =
        ((C28277 - ((cnst4230 + (C15797 * C28353)) * cnst4)) -
         (C35948 * C28170)) *
        cnst4;
    const double C12883 =
        ((C15797 * cnst4) - ((cnst4259 + (C12901 * C28353)) * cnst4)) -
        (C35948 * C28169);
    const double cnst6617 = C15746 * de;
    const double C12865 = t[708];
    const double C28168 = C12865 * cnst2;
    const double C12863 =
        ((3 * C28170) - ((cnst6617 + (C12884 * C28353)) * cnst4)) -
        (C35948 * C28168);
    const double C3339 =
        ((cnst6603 - (((C12896 * de) + (C12883 * C28353)) * cnst4)) + C28170) -
        ((C12863 * p) * cnst4);
    const double C3529 = t[726];
    const double C1669 = C3529 + (zAB * C3339);
    const double C1818 = t[719];
    const double C252 = C1818 + (yAB * C1669);
    gx[109] += (((cnst6549 * C252) - (cnst6549 * C259)) - (cnst6549 * C504)) +
               (cnst6549 * C511);
    const double C3112 = t[844];
    const double C1351 = (C4160 + (yAB * C3977)) + (yAB * C3112);
    const double C3103 = t[839];
    const double C1344 = (C4152 + (yAB * C3961)) + (yAB * C3103);
    const double C3728 = t[679];
    const double C4773 = t[409];
    const double C5128 = t[417];
    const double C1309 =
        (C3728 + (xAB * C4773)) + (xAB * (C4773 + (xAB * C5128)));
    const double C3720 = t[718];
    const double C4758 = t[394];
    const double C5113 = t[413];
    const double C1302 =
        (C3720 + (xAB * C4758)) + (xAB * (C4758 + (xAB * C5113)));
    gx[49] += (((cnst6549 * C1302) - (cnst6549 * C1309)) - (cnst6549 * C1344)) +
              (cnst6549 * C1351);
    const double C37105 = t[167];
    const double cnst6649 = ((C17707 * C28353) + C37105) * cnst4;
    const double C36051 = t[757];
    const double C36246 = t[174];
    const double C17796 =
        (4 * C36246) - (((C14932 * C28176) * cnst12) + (C35955 * C36051));
    const double C28257 = t[161];
    const double C25125 =
        ((4 * C28257) - ((C14932 * C28358) * cnst4)) - ((C17796 * p) * cnst4);
    const double cnst1280 = t[163];
    const double C4419 =
        (((3 * cnst1280) - ((C25142 * C28358) * cnst4)) + C28257) -
        ((C25125 * p) * cnst4);
    const double C11975 = cnst6649 + C4419;
    const double C9841 = C11975 + (zAB * C11796);
    const double C37119 = t[907];
    const double C15208 = (C37131 - ((C17722 * C28353) * cnst4)) - C37119;
    const double C15212 = t[171];
    const double C28262 = C15212 * cnst2;
    const double C36254 = t[209];
    const double C30043 = (4 * C36254) - (((C29711 * C28176) * cnst12) +
                                          ((C30541 * C36030) * cnst40));
    const double C38059 = t[342];
    const double C30068 = (4 * C38059) - (((C29986 * C28176) * cnst12) +
                                          ((C30537 * C38020) * cnst202));
    const double C36166 = (C30068 * C35944) * cnst175;
    const double cnst6699 = ((C36166 - ((C17796 * C28166) * cnst12)) -
                             ((C30043 * C36024) * cnst40)) *
                            p;
    const double cnst3695 = t[755];
    const double cnst6701 =
        (((2 * cnst3695) - ((C17564 * C28358) * cnst4)) - (cnst6699 * cnst4)) *
        p;
    const double C25143 = t[761];
    const double cnst2144 = t[341];
    const double C4546 =
        (((3 * cnst2144) - ((C25143 * C28358) * cnst4)) + C28262) -
        (cnst6701 * cnst4);
    const double C9938 = (C4546 - C15208) + (zAB * C11788);
    gz[68] += (3 * (C9938 + (xAB * C9841))) - ((1.5 * C494) + (1.5 * C242));
    gz[88] += (3 * (C9938 + (zAB * C10424))) - ((1.5 * C1124) + (1.5 * C1082));
    const double C37109 = t[203];
    const double C15299 = -(((C17954 * C28353) + C37109) * cnst4);
    const double C15303 = t[198];
    const double C28266 = C15303 * cnst2;
    const double cnst6732 =
        ((-(((C17796 * C28171) * cnst12) + ((C30043 * C36028) * cnst40))) * p) *
        cnst4;
    const double C17665 = t[768];
    const double cnst3763 = t[776];
    const double C28259 =
        (((2 * cnst3763) - ((C17665 * C28358) * cnst4)) - cnst6732) * p;
    const double cnst1485 = t[200];
    const double C4594 =
        (((3 * cnst1485) - ((C25484 * C28358) * cnst4)) + C28266) -
        (C28259 * cnst4);
    const double C9986 = (zAB * C11880) - (C15299 - C4594);
    gz[58] += (3 * (C9986 + (yAB * C9841))) - ((1.5 * C536) + (1.5 * C284));
    const double C10712 = t[782];
    gz[38] += (3 * (C9986 + (zAB * C10712))) - ((1.5 * C1376) + (1.5 * C1334));
    const double C19797 = t[418];
    const double cnst2585 = t[419];
    const double C4224 =
        (C28246 - ((C19797 * C28354) * cnst4)) - (p * cnst2585);
    const double C8018 = cnst6443 + C4224;
    const double C8103 = t[430];
    const double C6016 = C8103 + (yAB * C8018);
    const double C8010 = t[424];
    const double C8268 = t[427];
    gy[50] += (3 * ((C8268 + (yAB * C8010)) + (xAB * C6016))) -
              ((1.5 * C443) + (1.5 * C191));
    const double C6369 = t[428];
    const double C6370 = t[674];
    gy[10] += (3 * (C6369 + (zAB * C6370))) - ((1.5 * C863) + (1.5 * C821));
    const double C28346 = t[199];
    const double C20081 = -(((C14950 * C28354) + C28346) * cnst4);
    const double C28414 = t[348];
    const double C20423 = (C28257 - (C28354 * cnst3763)) - C28414;
    const double C4403 =
        (C28257 - ((C20081 * C28354) * cnst4)) - ((C20423 * p) * cnst4);
    const double C8197 = cnst6649 + C4403;
    const double C6070 = C8197 + (zAB * C8018);
    const double cnst6773 = C20081 * cnst2;
    const double C17302 = t[344];
    const double C28418 = t[351];
    const double C4586 =
        ((cnst6773 - ((C20423 * C28354) * cnst4)) + C28266) -
        ((((cnst3763 - ((C17302 * C28354) * cnst4)) - C28418) * p) * cnst4);
    const double C6216 = (zAB * C8103) - (C15299 - C4586);
    gy[55] += (3 * (C6216 + (yAB * C6070))) - ((1.5 * C527) + (1.5 * C275));
    const double C6942 = t[431];
    gy[35] += (3 * (C6216 + (zAB * C6942))) - ((1.5 * C1367) + (1.5 * C1325));
    const double C37106 = t[222];
    const double cnst6796 = ((C17707 * C28354) + C37106) * cnst4;
    const double C36101 = t[446];
    const double C36274 = t[316];
    const double C22863 =
        (4 * C36274) - (((C20063 * C28176) * cnst12) + (C35955 * C36101));
    const double C28508 = t[328];
    const double C25158 =
        ((4 * C28508) - ((C20063 * C28358) * cnst4)) - ((C22863 * p) * cnst4);
    const double C28748 = t[330];
    const double C8181 =
        (((3 * C28748) - ((C25174 * C28358) * cnst4)) + C28508) -
        ((C25158 * p) * cnst4);
    const double C11991 = cnst6796 + C8181;
    const double C9850 = C11991 + (zAB * C11812);
    const double cnst6819 = ((C17722 * C28354) + C37109) * cnst4;
    const double C15254 = -cnst6819;
    const double C20334 = t[289];
    const double C28513 = C20334 * cnst2;
    const double C32069 = t[445];
    const double C32891 = t[456];
    const double C36280 = t[313];
    const double C32393 = (4 * C36280) - (((C32069 * C28176) * cnst12) +
                                          ((C32891 * C36030) * cnst40));
    const double cnst6841 =
        ((-(((C22863 * C28166) * cnst12) + ((C32393 * C36024) * cnst40))) * p) *
        cnst4;
    const double C22636 = t[447];
    const double cnst1927 = t[290];
    const double cnst6843 =
        ((((2 * cnst1927) - ((C22636 * C28358) * cnst4)) - cnst6841) * p) *
        cnst4;
    const double cnst1991 = t[307];
    const double C8308 =
        (((3 * cnst1991) - ((C25235 * C28358) * cnst4)) + C28513) - cnst6843;
    const double C9946 = (zAB * C11804) - (C15254 - C8308);
    gz[66] += (3 * (C9946 + (xAB * C9850))) - ((1.5 * C501) + (1.5 * C249));
    const double C10432 = t[451];
    gz[86] += (3 * (C9946 + (zAB * C10432))) - ((1.5 * C1131) + (1.5 * C1089));
    const double C37126 = t[799];
    const double C15346 = (C37131 - ((C17954 * C28354) * cnst4)) - C37126;
    const double C20422 = t[291];
    const double C28517 = C20422 * cnst2;
    const double cnst6873 = ((C36166 - ((C22863 * C28171) * cnst12)) -
                             ((C32393 * C36028) * cnst40)) *
                            p;
    const double cnst2730 = t[471];
    const double cnst6875 =
        (((2 * cnst2730) - ((C22735 * C28358) * cnst4)) - (cnst6873 * cnst4)) *
        p;
    const double C25175 = t[473];
    const double C8356 =
        (((1.5 * cnst2723) - ((C25175 * C28358) * cnst4)) + C28517) -
        (cnst6875 * cnst4);
    const double C9994 = (C8356 - C15346) + (zAB * C11895);
    gz[56] += (3 * (C9994 + (yAB * C9850))) - ((1.5 * C543) + (1.5 * C291));
    gz[36] += (3 * (C9994 + (zAB * C10720))) - ((1.5 * C1383) + (1.5 * C1341));
    const double C7970 =
        (C28497 - ((C19797 * C28353) * cnst4)) - (p * cnst2523);
    const double C4256 = cnst6326 + C7970;
    const double C4341 = t[433];
    const double C2254 = C4341 + (yAB * C4256);
    const double C4248 = t[514];
    const double C4506 = t[516];
    gx[50] += (3 * ((C4506 + (yAB * C4248)) + (xAB * C2254))) -
              ((1.5 * C441) + (1.5 * C189));
    const double C2607 = t[517];
    gx[10] += (3 * (C2607 + (zAB * C2608))) - ((1.5 * C861) + (1.5 * C819));
    const double C21245 = t[100];
    const double C28528 = t[127];
    const double cnst6907 =
        ((C28528 - ((cnst3460 + (C21245 * C28354)) * cnst4)) -
         (C35948 * C28467)) *
        cnst4;
    const double C19031 =
        ((C21245 * cnst4) - ((cnst3847 + (C19000 * C28354)) * cnst4)) -
        (C35948 * C28476);
    const double C28475 = C19165 * cnst2;
    const double C19032 =
        ((3 * C28467) - ((cnst6563 + (C19182 * C28354)) * cnst4)) -
        (C35948 * C28475);
    const double C7554 =
        ((cnst6907 - (((C13924 * de) + (C19031 * C28354)) * cnst4)) + C28467) -
        ((C19032 * p) * cnst4);
    const double C5746 = C7739 + (zAB * C7554);
    const double C471 = C5846 + (xAB * C5746);
    const double C5737 = C7723 + (zAB * C7538);
    const double C464 = C5838 + (xAB * C5737);
    const double C18143 = t[923];
    const double C7118 =
        (C28425 - ((((-cnst4929) * de) + (C18143 * C28354)) * cnst4)) -
        (p * cnst4820);
    const double C5440 = C7307 + (zAB * C7118);
    const double C28531 = t[236];
    const double C18127 = -(((cnst6617 + (C18080 * C28354)) + C28531) * cnst4);
    const double C7110 =
        (C28424 - ((((-cnst4937) * de) + (C18127 * C28354)) * cnst4)) -
        ((C18128 * p) * cnst4);
    const double C28546 = t[242];
    const double cnst6957 =
        ((-cnst5685) * de) +
        ((-(((cnst3582 + (C18805 * C28354)) + C28546) * cnst4)) * C28354);
    const double C36185 = t[715];
    const double cnst6969 = ((C36185 - ((C32657 * C28171) * cnst12)) -
                             ((C33144 * C36028) * cnst40)) *
                            C36028;
    const double C32845 = t[581];
    const double cnst6976 =
        (((C32845 * C35944) * cnst175) - ((C31806 * C28171) * cnst12)) -
        (cnst6969 * cnst40);
    const double C21420 = -(((C20971 * C28176) * cnst12) +
                            (((cnst6976 + C36279) * C36030) * cnst40));
    const double cnst3536 = t[714];
    const double C18821 = (C28460 - ((cnst3536 + (C21174 * C28354)) * cnst4)) -
                          ((C21420 * p) * cnst4);
    const double C7442 = (C28460 - (cnst6957 * cnst4)) - ((C18821 * p) * cnst4);
    const double C219 = (C7442 + (zAB * C7110)) + (xAB * C5440);
    const double C5431 = C7291 + (zAB * C7101);
    const double C212 = (C7434 + (zAB * C7093)) + (xAB * C5431);
    gy[119] += (((cnst6549 * C212) - (cnst6549 * C219)) - (cnst6549 * C464)) +
               (cnst6549 * C471);
    const double C1101 = C6585 + (yAB * C6586);
    const double C1094 = C6576 + (yAB * C6577);
    const double C1059 =
        (C7442 + (xAB * C7307)) + (xAB * (C7307 + (xAB * C8632)));
    const double C1052 =
        (C7434 + (xAB * C7291)) + (xAB * (C7291 + (xAB * C8617)));
    gy[99] += (((cnst6549 * C1052) - (cnst6549 * C1059)) - (cnst6549 * C1094)) +
              (cnst6549 * C1101);
    const double C28650 = t[338];
    const double C15046 = (C28508 - (C28353 * cnst1927)) - C28650;
    const double C8149 =
        (C28508 - ((C20081 * C28353) * cnst4)) - ((C15046 * p) * cnst4);
    const double C4435 = cnst6796 + C8149;
    const double C2308 = C4435 + (zAB * C4256);
    const double C21605 = t[337];
    const double C28652 = t[355];
    const double C8292 =
        ((cnst6773 - ((C15046 * C28353) * cnst4)) + C28513) -
        ((((cnst1927 - ((C21605 * C28353) * cnst4)) - C28652) * p) * cnst4);
    const double C2406 = (cnst6819 + C8292) + (zAB * C4248);
    gx[65] += (3 * (C2406 + (xAB * C2308))) - ((1.5 * C483) + (1.5 * C231));
    gx[85] += (3 * (C2406 + (zAB * C2892))) - ((1.5 * C1113) + (1.5 * C1071));
    const double cnst7039 = (((3 * C19031) * cnst2) -
                             (((C14113 * de) + (C19032 * C28354)) * cnst4)) +
                            C28476;
    const double cnst7041 = C16975 * de;
    const double C36158 = t[552];
    const double C36272 = t[489];
    const double C22116 =
        ((C36158 - ((C19165 * C28171) * cnst12)) - (C35952 * C36099)) +
        (4 * C36272);
    const double C19199 =
        ((4 * C28476) - ((cnst7041 + (C19165 * C28354)) * cnst4)) -
        ((C22116 * p) * cnst4);
    const double C7643 = cnst7039 - ((C19199 * p) * cnst4);
    const double C19399 = t[504];
    const double C19400 = t[744];
    const double cnst7064 = (((3 * C19399) * cnst2) -
                             (((C14609 * de) + (C19400 * C28354)) * cnst4)) +
                            C28495;
    const double C36278 = t[488];
    const double C32179 = ((C36176 - ((C31942 * C28171) * cnst12)) -
                           ((C32764 * C36028) * cnst40)) +
                          (4 * C36278);
    const double cnst7082 =
        ((-(((C22116 * C28176) * cnst12) + ((C32179 * C36030) * cnst40))) * p) *
        cnst4;
    const double cnst7083 =
        (((4 * C28495) - ((cnst5713 + (C22147 * C28354)) * cnst4)) - cnst7082) *
        p;
    const double C7922 = cnst7064 - (cnst7083 * cnst4);
    const double C513 = (C7922 + (zAB * C7643)) + (yAB * C5746);
    const double C506 = (C7914 + (zAB * C7627)) + (yAB * C5737);
    const double C5588 = t[934];
    const double C261 = C5588 + (yAB * C5440);
    const double C254 = C5580 + (yAB * C5431);
    gy[109] += (((cnst6549 * C254) - (cnst6549 * C261)) - (cnst6549 * C506)) +
               (cnst6549 * C513);
    const double C1353 = (C7922 + (yAB * C7739)) + (yAB * C6874);
    const double C1346 = (C7914 + (yAB * C7723)) + (yAB * C6865);
    const double C1311 =
        (C7490 + (xAB * C8535)) + (xAB * (C8535 + (xAB * C8890)));
    const double C1304 =
        (C7482 + (xAB * C8520)) + (xAB * (C8520 + (xAB * C8875)));
    gy[49] += (((cnst6549 * C1304) - (cnst6549 * C1311)) - (cnst6549 * C1346)) +
              (cnst6549 * C1353);
    const double C17620 = t[206];
    const double C28417 = t[345];
    const double cnst7120 =
        (((C28262 - ((C17620 * C28354) * cnst4)) - C28417) * p) * cnst4;
    const double C8340 = (C28517 - ((C20423 * C28353) * cnst4)) - cnst7120;
    const double C2454 = (zAB * C4341) - (C15346 - C8340);
    gx[55] += (3 * (C2454 + (yAB * C2308))) - ((1.5 * C525) + (1.5 * C273));
    const double C3180 = t[434];
    gx[35] += (3 * (C2454 + (zAB * C3180))) - ((1.5 * C1365) + (1.5 * C1323));
    const double C2084 = t[836];
    const double C469 = C2084 + (xAB * C1984);
    const double C2076 = t[821];
    const double C462 = C2076 + (xAB * C1975);
    const double cnst7143 = (((3 * C12883) * cnst2) -
                             (((C12878 * de) + (C12863 * C28353)) * cnst4)) +
                            C28169;
    const double cnst7145 = C15761 * de;
    const double C36041 = t[710];
    const double C36243 = t[387];
    const double C15765 =
        ((C36145 - ((C12865 * C28166) * cnst12)) - (C35947 * C36041)) +
        (4 * C36243);
    const double C12864 =
        ((4 * C28169) - ((cnst7145 + (C12865 * C28353)) * cnst4)) -
        ((C15765 * p) * cnst4);
    const double C3331 = cnst7143 - ((C12864 * p) * cnst4);
    const double C13366 = t[378];
    const double C13368 = t[725];
    const double cnst7168 = (((3 * C13366) * cnst2) -
                             (((C13628 * de) + (C13368 * C28353)) * cnst4)) +
                            C28209;
    const double C36253 = t[399];
    const double C29382 = ((C36173 - ((C29367 * C28166) * cnst12)) -
                           ((C30328 * C36024) * cnst40)) +
                          (4 * C36253);
    const double cnst7186 =
        ((-(((C15765 * C28176) * cnst12) + ((C29382 * C36030) * cnst40))) * p) *
        cnst4;
    const double C15914 = t[717];
    const double cnst7187 =
        (((4 * C28209) - ((cnst5468 + (C15914 * C28353)) * cnst4)) - cnst7186) *
        p;
    const double C3672 = cnst7168 - (cnst7187 * cnst4);
    const double C210 = (C3672 + (zAB * C3331)) + (xAB * C1669);
    const double C217 = (C3680 + (zAB * C3348)) + (xAB * C1678);
    gx[119] += (((cnst6549 * C210) - (cnst6549 * C217)) - (cnst6549 * C462)) +
               (cnst6549 * C469);
    const double C2823 = t[845];
    const double C2824 = t[721];
    const double C1099 = C2823 + (yAB * C2824);
    const double C2814 = t[840];
    const double C2815 = t[723];
    const double C1092 = C2814 + (yAB * C2815);
    const double C4855 = t[379];
    const double C1050 =
        (C3672 + (xAB * C3529)) + (xAB * (C3529 + (xAB * C4855)));
    const double C4870 = t[405];
    const double C1057 =
        (C3680 + (xAB * C3545)) + (xAB * (C3545 + (xAB * C4870)));
    gx[99] += (((cnst6549 * C1050) - (cnst6549 * C1057)) - (cnst6549 * C1092)) +
              (cnst6549 * C1099);
    const double C4538 = (C28262 - ((C15046 * C28354) * cnst4)) - cnst7120;
    const double C6168 = (C4538 - C15208) + (zAB * C8010);
    gy[65] += (3 * (C6168 + (xAB * C6070))) - ((1.5 * C485) + (1.5 * C233));
    const double C6654 = t[425];
    gy[85] += (3 * (C6168 + (zAB * C6654))) - ((1.5 * C1115) + (1.5 * C1073));
    const double C6034 = C8133 + (yAB * C8050);
    gy[51] += (3 * ((C8284 + (yAB * C8042)) + (xAB * C6034))) -
              ((1.5 * C457) + (1.5 * C205));
    const double C6387 = t[320];
    gy[11] += (3 * (C6387 + (zAB * C6388))) - ((1.5 * C877) + (1.5 * C835));
    const double C9508 = C11501 + (zAB * C11316);
    const double C515 = (C11684 + (zAB * C11405)) + (yAB * C9508);
    const double C9499 = C11485 + (zAB * C11300);
    const double C508 = (C11676 + (zAB * C11389)) + (yAB * C9499);
    const double C9193 = C11053 + (zAB * C10863);
    const double C256 = C9342 + (yAB * C9193);
    const double C9202 = C11069 + (zAB * C10880);
    const double C263 = C9350 + (yAB * C9202);
    gz[109] += (((cnst6549 * C256) - (cnst6549 * C263)) - (cnst6549 * C508)) +
               (cnst6549 * C515);
    const double C10636 = t[585];
    const double C1355 = (C11684 + (yAB * C11501)) + (yAB * C10636);
    const double C10627 = t[589];
    const double C1348 = (C11676 + (yAB * C11485)) + (yAB * C10627);
    const double C1306 =
        (C11244 + (xAB * C12282)) + (xAB * (C12282 + (xAB * C12637)));
    const double C1313 =
        (C11252 + (xAB * C12297)) + (xAB * (C12297 + (xAB * C12652)));
    gz[49] += (((cnst6549 * C1306) - (cnst6549 * C1313)) - (cnst6549 * C1348)) +
              (cnst6549 * C1355);
    const double cnst7269 = C15361 * de;
    const double C8380 =
        (C28763 - ((cnst7269 + (C25175 * C28354)) * cnst4)) - cnst4786;
    const double C6232 = C8380 + (zAB * C8133);
    gy[56] += (3 * (C6232 + (yAB * C6088))) - ((1.5 * C541) + (1.5 * C289));
    gy[36] += (3 * (C6232 + (zAB * C6958))) - ((1.5 * C1381) + (1.5 * C1339));
    const double C9454 = C11405 + (yAB * C11316);
    const double C9560 = C11588 + (yAB * C11308);
    const double C431 = C9560 + (xAB * C9454);
    const double C9445 = C11389 + (yAB * C11300);
    const double C9552 = C11580 + (yAB * C11292);
    const double C424 = C9552 + (xAB * C9445);
    const double C9148 = C10973 + (yAB * C10880);
    const double C179 = (C11156 + (yAB * C10872)) + (xAB * C9148);
    const double C9139 = C10957 + (yAB * C10863);
    const double C172 = (C11148 + (yAB * C10855)) + (xAB * C9139);
    gz[104] += (((cnst6549 * C172) - (cnst6549 * C179)) - (cnst6549 * C424)) +
               (cnst6549 * C431);
    const double C851 = C9560 + (yAB * C10064);
    const double C844 = C9552 + (yAB * C10056);
    const double C809 =
        (C11156 + (xAB * C10973)) + (xAB * (C10973 + (xAB * C12172)));
    const double C802 =
        (C11148 + (xAB * C10957)) + (xAB * (C10957 + (xAB * C12157)));
    gz[24] += (((cnst6549 * C802) - (cnst6549 * C809)) - (cnst6549 * C844)) +
              (cnst6549 * C851);
    const double C2263 = C4356 + (yAB * C4272);
    gx[53] += (3 * ((C4514 + (yAB * C4264)) + (xAB * C2263))) -
              ((1.5 * C448) + (1.5 * C196));
    const double C2616 = t[216];
    const double C2617 = t[593];
    gx[13] += (3 * (C2616 + (zAB * C2617))) - ((1.5 * C868) + (1.5 * C826));
    const double C9608 = t[568];
    const double C473 = C9608 + (xAB * C9508);
    const double C9600 = t[583];
    const double C466 = C9600 + (xAB * C9499);
    const double C221 = (C11204 + (zAB * C10872)) + (xAB * C9202);
    const double C214 = (C11196 + (zAB * C10855)) + (xAB * C9193);
    gz[119] += (((cnst6549 * C214) - (cnst6549 * C221)) - (cnst6549 * C466)) +
               (cnst6549 * C473);
    const double C10347 = t[586];
    const double C1103 = C10347 + (yAB * C10348);
    const double C10338 = t[590];
    const double C1096 = C10338 + (yAB * C10339);
    const double C1061 =
        (C11204 + (xAB * C11069)) + (xAB * (C11069 + (xAB * C12394)));
    const double C1054 =
        (C11196 + (xAB * C11053)) + (xAB * (C11053 + (xAB * C12379)));
    gz[99] += (((cnst6549 * C1054) - (cnst6549 * C1061)) - (cnst6549 * C1096)) +
              (cnst6549 * C1103);
    const double cnst7355 = C15270 * de;
    const double C4562 =
        (cnst5658 - ((cnst7355 + (C25143 * C28353)) * cnst4)) - cnst4694;
    const double C2414 = C4562 + (zAB * C4264);
    gx[68] += (3 * (C2414 + (xAB * C2317))) - ((1.5 * C490) + (1.5 * C238));
    gx[88] += (3 * (C2414 + (zAB * C2900))) - ((1.5 * C1120) + (1.5 * C1078));
    const double C5692 = C7643 + (yAB * C7554);
    const double cnst7378 =
        (((3 * C18437) * cnst2) - ((cnst5737 + (C19015 * C28354)) * cnst4)) +
        C28490;
    const double cnst7380 = C16990 * de;
    const double cnst7391 =
        ((-(((C22116 * C28166) * cnst12) + ((C32179 * C36024) * cnst40))) * p) *
        cnst4;
    const double C28479 =
        (((4 * C28490) - ((cnst7380 + (C21918 * C28354)) * cnst4)) - cnst7391) *
        p;
    const double C5798 = (cnst7378 - (C28479 * cnst4)) + (yAB * C7546);
    const double C429 = C5798 + (xAB * C5692);
    const double C5386 = C7211 + (yAB * C7118);
    const double cnst7403 =
        ((C18127 * cnst2) - (((C13584 * de) + (C18128 * C28354)) * cnst4)) +
        C28457;
    const double C32001 = t[932];
    const double cnst4295 = t[926];
    const double C21377 =
        ((C19535 - cnst4295) * cnst12) -
        (((C21288 * C28166) * cnst12) + ((C32001 * C36024) * cnst40));
    const double C18438 =
        (cnst4354 - ((cnst4705 + (C20971 * C28354)) * cnst4)) -
        ((C21377 * p) * cnst4);
    const double C7394 = cnst7403 - ((C18438 * p) * cnst4);
    const double C177 = (C7394 + (yAB * C7110)) + (xAB * C5386);
    const double C5377 = C7195 + (yAB * C7101);
    const double C170 = (C7386 + (yAB * C7093)) + (xAB * C5377);
    const double C5683 = C7627 + (yAB * C7538);
    const double C5790 = (C14428 + C4080) + (yAB * C7530);
    const double C422 = C5790 + (xAB * C5683);
    gy[104] += (((cnst6549 * C170) - (cnst6549 * C177)) - (cnst6549 * C422)) +
               (cnst6549 * C429);
    const double C849 = C5798 + (yAB * C6302);
    const double C807 =
        (C7394 + (xAB * C7211)) + (xAB * (C7211 + (xAB * C8410)));
    const double C800 =
        (C7386 + (xAB * C7195)) + (xAB * (C7195 + (xAB * C8395)));
    const double C842 = C5790 + (yAB * C6294);
    gy[24] += (((cnst6549 * C800) - (cnst6549 * C807)) - (cnst6549 * C842)) +
              (cnst6549 * C849);
    const double C24227 = t[862];
    const double C7690 =
        ((4 * cnst4036) - ((C24227 * C28354) * cnst4)) -
        (((-(((C17038 * C28358) + C28337) * cnst4)) * p) * cnst4);
    const double C366 = (C7690 + (yAB * C7691)) + (yAB * C5719);
    const double C7258 = t[367];
    const double C324 =
        (C7258 + (xAB * C7594)) + (xAB * (C7594 + (xAB * C7602)));
    const double C5412 = t[368];
    const double C114 = C5412 + (yAB * C1660);
    const double C3415 =
        ((4 * cnst4024) - ((C23172 * C28353) * cnst4)) -
        (((-(((C20868 * C28358) + C28543) * cnst4)) * p) * cnst4);
    const double C77 =
        (C3415 + (xAB * C3416)) + (xAB * (C3416 + (xAB * C3424)));
    const double res21 =
        (((cnst6549 * C77) - (cnst6549 * C114)) - (cnst6549 * C324)) +
        (cnst6549 * C366);
    gz[120] += res21;
    gy[123] += res21;
    gx[121] += res21;
    const double C22127 = (4 * C38055) - (((C16975 * C28171) * cnst12) +
                                          ((C29764 * C38018) * cnst202));
    const double C14097 =
        ((4 * C37128) - ((C16975 * C28354) * cnst4)) - ((C22127 * p) * cnst4);
    const double C7658 = (C28475 - ((C19229 * C28358) * cnst4)) - C28629;
    const double C375 = ((C7658 - C14097) + (yAB * C11469)) + (yAB * C9490);
    const double C333 =
        (C11036 + (xAB * C11372)) + (xAB * (C11372 + (xAB * C11380)));
    const double cnst7500 = ((C15761 * C28354) + C37068) * cnst4;
    const double C13009 = -cnst7500;
    const double C7126 = (C28423 - ((C23172 * C28358) * cnst4)) - cnst4469;
    const double C81 =
        ((xAB * C10940) - (C13009 - C7126)) + (xAB * (C10940 + (xAB * C10948)));
    const double C123 = C9183 + (yAB * C9184);
    gz[121] += (((cnst6549 * C81) - (cnst6549 * C123)) - (cnst6549 * C333)) +
               (cnst6549 * C375);
    const double C14000 = -(((C16975 * C28353) + C37093) * cnst4);
    const double C28381 = t[866];
    const double C3896 = (C28224 - ((C24227 * C28358) * cnst4)) - C28381;
    const double C368 = ((yAB * C11453) - (C14000 - C3896)) + (yAB * C9481);
    const double C11020 = t[617];
    const double C326 =
        (C11020 + (xAB * C11356)) + (xAB * (C11356 + (xAB * C11364)));
    const double C9174 = t[618];
    const double C116 = C9174 + (yAB * C9175);
    const double C38053 = t[524];
    const double C15777 = (4 * C38053) - (((C15761 * C28166) * cnst12) +
                                          ((C29363 * C38014) * cnst202));
    const double C12859 =
        ((4 * C37121) - ((C15761 * C28353) * cnst4)) - ((C15777 * p) * cnst4);
    const double C3364 = (C28168 - ((C12964 * C28358) * cnst4)) - C28359;
    const double C74 =
        ((C3364 - C12859) + (xAB * C10923)) + (xAB * (C10923 + (xAB * C10931)));
    gz[123] += (((cnst6549 * C74) - (cnst6549 * C116)) - (cnst6549 * C326)) +
               (cnst6549 * C368);
    const double cnst7551 = ((C16975 * C28358) + C37094) * cnst4;
    const double C27192 = (5 * C36289) - (((C27177 * C28171) * cnst12) +
                                          ((C34503 * C36028) * cnst40));
    const double cnst7569 = (((5 * C28723) - ((C27177 * C28354) * cnst4)) -
                             ((C27192 * p) * cnst4)) *
                            p;
    const double C11404 =
        (((4 * C28492) - ((C19229 * C28354) * cnst4)) + C28723) -
        (cnst7569 * cnst4);
    const double C373 = ((cnst7551 + C11404) + (yAB * C7707)) + (yAB * C5728);
    const double C331 =
        (C7274 + (xAB * C7610)) + (xAB * (C7610 + (xAB * C7618)));
    const double C121 = C5421 + (yAB * C5422);
    const double cnst7583 = ((C15761 * C28358) + C37073) * cnst4;
    const double C13056 = -cnst7583;
    const double C10871 = (C28671 - ((C23172 * C28354) * cnst4)) - cnst4640;
    const double C79 =
        ((xAB * C7178) - (C13056 - C10871)) + (xAB * (C7178 + (xAB * C7186)));
    gy[121] += (((cnst6549 * C79) - (cnst6549 * C121)) - (cnst6549 * C331)) +
               (cnst6549 * C373);
    const double C14128 = -cnst7551;
    const double C11388 =
        (C28723 - ((C24227 * C28353) * cnst4)) -
        ((((C28723 - ((C26979 * C28353) * cnst4)) - C28892) * p) * cnst4);
    const double C364 = ((yAB * C3929) - (C14128 - C11388)) + (yAB * C1957);
    const double C322 =
        (C3496 + (xAB * C3832)) + (xAB * (C3832 + (xAB * C3840)));
    const double C25944 = (5 * C36286) - (((C25929 * C28166) * cnst12) +
                                          ((C34071 * C36024) * cnst40));
    const double cnst7627 = (((5 * C28671) - ((C25929 * C28353) * cnst4)) -
                             ((C25944 * p) * cnst4)) *
                            p;
    const double C10854 =
        ((((2 * C12980) * cnst4) - ((C12964 * C28353) * cnst4)) + C28671) -
        (cnst7627 * cnst4);
    const double C70 =
        ((cnst7583 + C10854) + (xAB * C3399)) + (xAB * (C3399 + (xAB * C3407)));
    const double C112 = C1650 + (yAB * C1651);
    gx[123] += (((cnst6549 * C70) - (cnst6549 * C112)) - (cnst6549 * C322)) +
               (cnst6549 * C364);
    const double C17053 = (5 * C36245) - (((C17038 * C28171) * cnst12) +
                                          ((C29823 * C36028) * cnst40));
    const double cnst7653 = (((5 * C28224) - ((C17038 * C28354) * cnst4)) -
                             ((C17053 * p) * cnst4)) *
                            p;
    const double C3880 =
        (((4 * cnst5540) - ((C19166 * C28354) * cnst4)) + C28224) -
        (cnst7653 * cnst4);
    const double C359 = ((yAB * C7675) - (C14000 - C3880)) + (yAB * C5710);
    const double C317 =
        (C7242 + (xAB * C7578)) + (xAB * (C7578 + (xAB * C7586)));
    const double C3347 = (C28168 - ((C12916 * C28354) * cnst4)) - C28355;
    const double C65 =
        ((C3347 - C12859) + (xAB * C7144)) + (xAB * (C7144 + (xAB * C7152)));
    const double C107 = C5403 + (yAB * C5404);
    gy[120] += (((cnst6549 * C65) - (cnst6549 * C107)) - (cnst6549 * C317)) +
               (cnst6549 * C359);
    const double C1930 = C3881 + (yAB * C3792);
    const double C2036 = C4064 + (yAB * C3784);
    const double C427 = C2036 + (xAB * C1930);
    const double C1921 = C3865 + (yAB * C3776);
    const double cnst7685 =
        ((C14023 * cnst2) - (((C14382 * de) + (C14024 * C28353)) * cnst4)) +
        C28239;
    const double C29640 = t[271];
    const double cnst1770 = t[256];
    const double C16283 = ((C36154 - ((C16194 * C28166) * cnst12)) -
                           ((C29640 * C36024) * cnst40)) +
                          ((C14386 - cnst1770) * cnst12);
    const double C14387 =
        (cnst3924 - ((cnst4827 + (C16194 * C28353)) * cnst4)) -
        ((C16283 * p) * cnst4);
    const double C2028 = (cnst7685 - ((C14387 * p) * cnst4)) + (yAB * C3768);
    const double C420 = C2028 + (xAB * C1921);
    const double C1615 = C3433 + (yAB * C3339);
    const double C13172 = t[704];
    const double C13174 = t[712];
    const double cnst7711 = (((3 * C13172) * cnst2) -
                             (((C13538 * de) + (C13174 * C28353)) * cnst4)) +
                            C28206;
    const double cnst7722 =
        ((-(((C15765 * C28171) * cnst12) + ((C29382 * C36028) * cnst40))) * p) *
        cnst4;
    const double cnst7723 =
        (((4 * C28206) - ((cnst5524 + (C15827 * C28353)) * cnst4)) - cnst7722) *
        p;
    const double C3624 = cnst7711 - (cnst7723 * cnst4);
    const double C168 = (C3624 + (yAB * C3331)) + (xAB * C1615);
    const double C1624 = C3449 + (yAB * C3356);
    const double C3632 = C13538 + C7410;
    const double C175 = (C3632 + (yAB * C3348)) + (xAB * C1624);
    gx[104] += (((cnst6549 * C168) - (cnst6549 * C175)) - (cnst6549 * C420)) +
               (cnst6549 * C427);
    const double C847 = C2036 + (yAB * C2540);
    const double C840 = C2028 + (yAB * C2532);
    const double C798 =
        (C3624 + (xAB * C3433)) + (xAB * (C3433 + (xAB * C4633)));
    const double C805 =
        (C3632 + (xAB * C3449)) + (xAB * (C3449 + (xAB * C4648)));
    gx[24] += (((cnst6549 * C798) - (cnst6549 * C805)) - (cnst6549 * C840)) +
              (cnst6549 * C847);
    const double cnst7748 = C14097 * de;
    const double cnst7752 = ((cnst7748 + (C19166 * C28353)) + cnst5591) * cnst4;
    const double C357 = ((yAB * C3913) - cnst7752) + (yAB * C1948);
    const double C315 =
        (C3480 + (xAB * C3816)) + (xAB * (C3816 + (xAB * C3824)));
    const double C20883 = (5 * C36270) - (((C20868 * C28166) * cnst12) +
                                          ((C31743 * C36024) * cnst40));
    const double cnst7779 = (((5 * C28423) - ((C20868 * C28353) * cnst4)) -
                             ((C20883 * p) * cnst4)) *
                            p;
    const double C7092 =
        ((((2 * C12932) * cnst4) - ((C12916 * C28353) * cnst4)) + C28423) -
        (cnst7779 * cnst4);
    const double C63 =
        ((cnst7500 + C7092) + (xAB * C3382)) + (xAB * (C3382 + (xAB * C3390)));
    const double C105 = C1641 + (yAB * C1642);
    gx[120] += (((cnst6549 * C63) - (cnst6549 * C105)) - (cnst6549 * C315)) +
               (cnst6549 * C357);
    const double C2290 = C4403 + (zAB * C4224);
    const double C4311 = t[420];
    const double C2438 = C4586 + (zAB * C4311);
    const double C763 = C2438 + (yAB * C2290);
    const double C14657 = t[381];
    const double cnst3597 = t[730];
    const double C4208 =
        (C28246 - ((((-cnst6443) * de) + (C14657 * C28353)) * cnst4)) -
        (p * cnst3597);
    const double cnst7798 = C17707 * de;
    const double C28320 = t[172];
    const double C14951 = -(((cnst7798 + (C14950 * C28353)) + C28320) * cnst4);
    const double C28402 = t[178];
    const double C14952 =
        (C28257 - ((cnst6469 + (C15212 * C28353)) * cnst4)) - C28402;
    const double C4387 =
        (C28257 - ((((-cnst6649) * de) + (C14951 * C28353)) * cnst4)) -
        ((C14952 * p) * cnst4);
    const double C2281 = C4387 + (zAB * C4208);
    const double C28350 = t[207];
    const double cnst7821 =
        (C15299 * de) +
        ((-(((cnst6352 + (C15303 * C28353)) + C28350) * cnst4)) * C28353);
    const double C28405 = t[214];
    const double cnst7829 =
        (((C28266 - ((cnst6528 + (C17620 * C28353)) * cnst4)) - C28405) * p) *
        cnst4;
    const double C4296 = t[414];
    const double C2430 =
        ((C28266 - (cnst7821 * cnst4)) - cnst7829) + (zAB * C4296);
    const double C756 = C2430 + (yAB * C2281);
    const double cnst7831 = 0.75 * C511;
    const double cnst7832 = 0.75 * C504;
    const double cnst7833 = 0.75 * C259;
    const double cnst7834 = 0.75 * C252;
    gx[59] += ((((cnst7833 - cnst7834) - cnst7832) + cnst7831) + (1.5 * C756)) -
              (1.5 * C763);
    const double C1993 = C3993 + (zAB * C3808);
    const double C518 = (C4168 + (zAB * C3897)) + (yAB * C1993);
    const double C1687 = C3561 + (zAB * C3373);
    const double C266 = C1834 + (yAB * C1687);
    gx[107] +=
        ((((1.5 * C266) - (cnst7833 + cnst7834)) + cnst7832) + cnst7831) -
        (1.5 * C518);
    const double C3164 = t[421];
    const double C1393 = C2438 + (zAB * C3164);
    const double C3156 = t[415];
    const double C1386 = C2430 + (zAB * C3156);
    const double cnst7854 = 0.75 * C1351;
    const double cnst7855 = 0.75 * C1344;
    const double cnst7856 = 0.75 * C1309;
    const double cnst7857 = 0.75 * C1302;
    gx[39] +=
        ((((cnst7856 - cnst7857) - cnst7855) + cnst7854) + (1.5 * C1386)) -
        (1.5 * C1393);
    const double C1358 = (C4168 + (yAB * C3993)) + (yAB * C3121);
    const double C1316 =
        (C3736 + (xAB * C4788)) + (xAB * (C4788 + (xAB * C5143)));
    gx[47] +=
        ((((1.5 * C1316) - (cnst7856 + cnst7857)) + cnst7855) + cnst7854) -
        (1.5 * C1358);
    const double C5701 = C7659 + (yAB * C7570);
    const double C5806 = C7834 + (yAB * C7562);
    const double C436 = C5806 + (xAB * C5701);
    const double cnst7877 = 0.75 * C429;
    const double cnst7878 = 0.75 * C422;
    const double C5395 = C7227 + (yAB * C7135);
    const double C184 = (C7402 + (yAB * C7127)) + (xAB * C5395);
    const double cnst7883 = 0.75 * C177;
    const double cnst7884 = 0.75 * C170;
    gy[102] +=
        ((((1.5 * C184) - (cnst7883 + cnst7884)) + cnst7878) + cnst7877) -
        (1.5 * C436);
    const double C856 = C5806 + (yAB * C6310);
    const double cnst7891 = 0.75 * C849;
    const double cnst7892 = 0.75 * C842;
    const double C814 =
        (C7402 + (xAB * C7227)) + (xAB * (C7227 + (xAB * C8425)));
    const double cnst7897 = 0.75 * C807;
    const double cnst7898 = 0.75 * C800;
    gy[22] += ((((1.5 * C814) - (cnst7897 + cnst7898)) + cnst7892) + cnst7891) -
              (1.5 * C856);
    const double C19843 = t[506];
    const double cnst3656 = t[746];
    const double C7986 =
        (C28497 - ((((-cnst6326) * de) + (C19843 * C28354)) * cnst4)) -
        (p * cnst3656);
    const double C28597 = t[332];
    const double C20113 = -(((cnst7798 + (C20080 * C28354)) + C28597) * cnst4);
    const double C28662 = t[333];
    const double C20114 =
        (C28508 - ((cnst6352 + (C20422 * C28354)) * cnst4)) - C28662;
    const double C8165 =
        (C28508 - ((((-cnst6796) * de) + (C20113 * C28354)) * cnst4)) -
        ((C20114 * p) * cnst4);
    const double C6052 = C8165 + (zAB * C7986);
    const double C28601 = t[294];
    const double cnst7933 =
        (C15254 * de) +
        ((-(((cnst6469 + (C20334 * C28354)) + C28601) * cnst4)) * C28354);
    const double C22692 = t[293];
    const double C28665 = t[318];
    const double cnst7940 =
        (((C28513 - ((cnst6528 + (C22692 * C28354)) * cnst4)) - C28665) * p) *
        cnst4;
    const double C7978 = t[480];
    const double C6152 =
        ((C28513 - (cnst7933 * cnst4)) - cnst7940) + (zAB * C7978);
    const double C723 = C6152 + (xAB * C6052);
    const double C6043 = C8149 + (zAB * C7970);
    const double C7962 = t[497];
    const double C6144 = C8292 + (zAB * C7962);
    const double C716 = C6144 + (xAB * C6043);
    const double cnst7946 = 0.75 * C471;
    const double cnst7947 = 0.75 * C464;
    const double cnst7948 = 0.75 * C219;
    const double cnst7949 = 0.75 * C212;
    gy[69] += ((((cnst7948 - cnst7949) - cnst7947) + cnst7946) + (1.5 * C716)) -
              (1.5 * C723);
    const double C5755 = C7755 + (zAB * C7570);
    const double C478 = C5854 + (xAB * C5755);
    const double C5449 = C7323 + (zAB * C7135);
    const double C226 = (C7450 + (zAB * C7127)) + (xAB * C5449);
    gy[117] +=
        ((((1.5 * C226) - (cnst7948 + cnst7949)) + cnst7947) + cnst7946) -
        (1.5 * C478);
    const double C1143 = C6152 + (zAB * C6638);
    const double C1136 = C6144 + (zAB * C6630);
    const double cnst7969 = 0.75 * C1101;
    const double cnst7970 = 0.75 * C1094;
    const double cnst7971 = 0.75 * C1059;
    const double cnst7972 = 0.75 * C1052;
    gy[89] +=
        ((((cnst7971 - cnst7972) - cnst7970) + cnst7969) + (1.5 * C1136)) -
        (1.5 * C1143);
    const double C1108 = C6594 + (yAB * C6595);
    const double C1066 =
        (C7450 + (xAB * C7323)) + (xAB * (C7323 + (xAB * C8647)));
    gy[97] +=
        ((((1.5 * C1066) - (cnst7971 + cnst7972)) + cnst7970) + cnst7969) -
        (1.5 * C1108);
    const double cnst7994 =
        ((C20113 * cnst2) - (((C15346 * de) + (C20114 * C28354)) * cnst4)) +
        C28517;
    const double C32314 = t[315];
    const double C36162 = t[343];
    const double cnst1951 = t[292];
    const double C22466 = ((C36162 - ((C22378 * C28171) * cnst12)) -
                           ((C32314 * C36028) * cnst40)) +
                          ((C20422 - cnst1951) * cnst12);
    const double C20439 =
        (cnst2730 - ((cnst6383 + (C22378 * C28354)) * cnst4)) -
        ((C22466 * p) * cnst4);
    const double C8073 = t[508];
    const double C6200 = (cnst7994 - ((C20439 * p) * cnst4)) + (zAB * C8073);
    const double C765 = C6200 + (yAB * C6052);
    const double C8058 = t[432];
    const double C6192 = C8340 + (zAB * C8058);
    const double C758 = C6192 + (yAB * C6043);
    const double cnst8013 = 0.75 * C513;
    const double cnst8014 = 0.75 * C506;
    const double cnst8015 = 0.75 * C261;
    const double cnst8016 = 0.75 * C254;
    gy[59] += ((((cnst8015 - cnst8016) - cnst8014) + cnst8013) + (1.5 * C758)) -
              (1.5 * C765);
    const double C7930 = C14609 + C11716;
    const double C520 = (C7930 + (zAB * C7659)) + (yAB * C5755);
    const double C268 = C5596 + (yAB * C5449);
    gy[107] +=
        ((((1.5 * C268) - (cnst8015 + cnst8016)) + cnst8014) + cnst8013) -
        (1.5 * C520);
    const double C6926 = t[509];
    const double C1395 = C6200 + (zAB * C6926);
    const double C6918 = t[511];
    const double C1388 = C6192 + (zAB * C6918);
    const double cnst8034 = 0.75 * C1353;
    const double cnst8035 = 0.75 * C1346;
    const double cnst8036 = 0.75 * C1311;
    const double cnst8037 = 0.75 * C1304;
    gy[39] +=
        ((((cnst8036 - cnst8037) - cnst8035) + cnst8034) + (1.5 * C1388)) -
        (1.5 * C1395);
    const double C1360 = (C7930 + (yAB * C7755)) + (yAB * C6883);
    const double C1318 =
        (C7498 + (xAB * C8550)) + (xAB * (C8550 + (xAB * C8905)));
    gy[47] +=
        ((((1.5 * C1318) - (cnst8036 + cnst8037)) + cnst8035) + cnst8034) -
        (1.5 * C1360);
    const double C4216 = t[407];
    const double C2390 = C4538 + (zAB * C4216);
    const double C721 = C2390 + (xAB * C2290);
    const double cnst8064 =
        ((C14951 * cnst2) - (((C15208 * de) + (C14952 * C28353)) * cnst4)) +
        C28262;
    const double C29740 = t[213];
    const double C36157 = t[899];
    const double cnst1385 = t[176];
    const double C16618 = ((C36157 - ((C16517 * C28166) * cnst12)) -
                           ((C29740 * C36024) * cnst40)) +
                          ((C15212 - cnst1385) * cnst12);
    const double C15213 =
        (cnst3695 - ((cnst6488 + (C16517 * C28353)) * cnst4)) -
        ((C16618 * p) * cnst4);
    const double C4200 = t[389];
    const double C2382 = (cnst8064 - ((C15213 * p) * cnst4)) + (zAB * C4200);
    const double C714 = C2382 + (xAB * C2281);
    const double cnst8080 = 0.75 * C469;
    const double cnst8081 = 0.75 * C462;
    const double cnst8082 = 0.75 * C210;
    const double cnst8083 = 0.75 * C217;
    gx[69] += ((((cnst8083 - cnst8082) - cnst8081) + cnst8080) + (1.5 * C714)) -
              (1.5 * C721);
    const double C2876 = t[408];
    const double C1141 = C2390 + (zAB * C2876);
    const double C2868 = t[390];
    const double C1134 = C2382 + (zAB * C2868);
    const double cnst8092 = 0.75 * C1099;
    const double cnst8093 = 0.75 * C1092;
    const double cnst8094 = 0.75 * C1050;
    const double cnst8095 = 0.75 * C1057;
    gx[89] +=
        ((((cnst8095 - cnst8094) - cnst8093) + cnst8092) + (1.5 * C1134)) -
        (1.5 * C1141);
    const double C9814 = C11927 + (zAB * C11748);
    const double C9962 = (C15361 + C8380) + (zAB * C11835);
    const double C767 = C9962 + (yAB * C9814);
    const double C9805 = C11911 + (zAB * C11732);
    const double C9954 = C12102 + (zAB * C11820);
    const double C760 = C9954 + (yAB * C9805);
    const double cnst8108 = 0.75 * C515;
    const double cnst8109 = 0.75 * C508;
    const double cnst8110 = 0.75 * C256;
    const double cnst8111 = 0.75 * C263;
    gz[59] += ((((cnst8111 - cnst8110) - cnst8109) + cnst8108) + (1.5 * C760)) -
              (1.5 * C767);
    const double C11332 =
        (C28715 - ((((-cnst4911) * de) + (C24123 * C28358)) * cnst4)) -
        (p * cnst5699);
    const double C9517 = C11517 + (zAB * C11332);
    const double C28831 = t[323];
    const double C24211 = -(((cnst6563 + (C24243 * C28358)) + C28831) * cnst4);
    const double C11421 =
        (C28724 - ((((-cnst5244) * de) + (C24211 * C28358)) * cnst4)) -
        ((C24306 * p) * cnst4);
    const double cnst8138 =
        ((C24211 * cnst2) - (((C14624 * de) + (C24306 * C28358)) * cnst4)) +
        C28743;
    const double C27525 =
        ((C25483 - cnst5100) * cnst12) -
        (((C27437 * C28171) * cnst12) + ((C34638 * C36028) * cnst40));
    const double cnst3663 = t[748];
    const double C24566 =
        (cnst3093 - ((cnst3663 + (C27237 * C28358)) * cnst4)) -
        ((C27525 * p) * cnst4);
    const double C11692 = cnst8138 - ((C24566 * p) * cnst4);
    const double C522 = (C11692 + (zAB * C11421)) + (yAB * C9517);
    const double C10897 =
        (C28673 - ((((-cnst4889) * de) + (C23252 * C28358)) * cnst4)) -
        (p * cnst5454);
    const double C9211 = C11085 + (zAB * C10897);
    const double C270 = C9358 + (yAB * C9211);
    gz[107] +=
        ((((1.5 * C270) - (cnst8111 + cnst8110)) + cnst8109) + cnst8108) -
        (1.5 * C522);
    const double C1397 = C9962 + (zAB * C10688);
    const double C1390 = C9954 + (zAB * C10680);
    const double cnst8167 = 0.75 * C1355;
    const double cnst8168 = 0.75 * C1348;
    const double cnst8169 = 0.75 * C1306;
    const double cnst8170 = 0.75 * C1313;
    gz[39] +=
        ((((cnst8170 - cnst8169) - cnst8168) + cnst8167) + (1.5 * C1390)) -
        (1.5 * C1397);
    const double C1362 = (C11692 + (yAB * C11517)) + (yAB * C10645);
    const double C1320 =
        (C11260 + (xAB * C12312)) + (xAB * (C12312 + (xAB * C12667)));
    gz[47] +=
        ((((1.5 * C1320) - (cnst8170 + cnst8169)) + cnst8168) + cnst8167) -
        (1.5 * C1362);
    const double C9760 = C11835 + (yAB * C11748);
    const double C683 = (C12014 + (yAB * C11740)) + (xAB * C9760);
    const double C9751 = C11820 + (yAB * C11732);
    const double C676 = (C12006 + (yAB * C11724)) + (xAB * C9751);
    const double cnst8194 = 0.75 * C431;
    const double cnst8195 = 0.75 * C424;
    const double cnst8196 = 0.75 * C179;
    const double cnst8197 = 0.75 * C172;
    gz[54] += ((((cnst8196 - cnst8197) - cnst8195) + cnst8194) + (1.5 * C676)) -
              (1.5 * C683);
    const double C9463 = C11421 + (yAB * C11332);
    const double C28829 = t[304];
    const double cnst8211 =
        ((-cnst5936) * de) +
        ((-(((cnst4807 + (C24596 * C28358)) + C28829) * cnst4)) * C28358);
    const double C35059 = t[60];
    const double C35493 = t[363];
    const double C36189 = t[269];
    const double cnst8223 = ((C36189 - ((C35059 * C28176) * cnst12)) -
                             ((C35493 * C36030) * cnst40)) *
                            C36030;
    const double C35314 = t[76];
    const double cnst8230 =
        (((C35314 * C35944) * cnst175) - ((C34476 * C28176) * cnst12)) -
        (cnst8223 * cnst40);
    const double C27467 = -(((C27237 * C28166) * cnst12) +
                            (((cnst8230 + C36294) * C36024) * cnst40));
    const double C27078 = t[303];
    const double C24626 = (C28738 - ((cnst5387 + (C27078 * C28358)) * cnst4)) -
                          ((C27467 * p) * cnst4);
    const double C9568 =
        ((C28738 - (cnst8211 * cnst4)) - ((C24626 * p) * cnst4)) +
        (yAB * C11324);
    const double C438 = C9568 + (xAB * C9463);
    const double C9157 = C10989 + (yAB * C10897);
    const double C28785 = t[155];
    const double C23236 = -(((cnst6617 + (C23141 * C28358)) + C28785) * cnst4);
    const double C10889 =
        (C28672 - ((((-cnst4897) * de) + (C23236 * C28358)) * cnst4)) -
        ((C23237 * p) * cnst4);
    const double C28794 = t[195];
    const double cnst8255 =
        ((-cnst5966) * de) +
        ((-(((cnst3500 + (C23779 * C28358)) + C28794) * cnst4)) * C28358);
    const double C34979 = t[95];
    const double C35465 = t[580];
    const double cnst8267 = ((C36185 - ((C34979 * C28176) * cnst12)) -
                             ((C35465 * C36030) * cnst40)) *
                            C36030;
    const double C35220 = t[123];
    const double cnst8274 =
        (((C35220 * C35944) * cnst175) - ((C34173 * C28176) * cnst12)) -
        (cnst8267 * cnst40);
    const double C26710 = -(((C26119 * C28171) * cnst12) +
                            (((cnst8274 + C36295) * C36028) * cnst40));
    const double C26235 = t[194];
    const double C23809 = (C28705 - ((cnst3536 + (C26235 * C28358)) * cnst4)) -
                          ((C26710 * p) * cnst4);
    const double C11164 =
        (C28705 - (cnst8255 * cnst4)) - ((C23809 * p) * cnst4);
    const double C186 = (C11164 + (yAB * C10889)) + (xAB * C9157);
    gz[102] +=
        ((((1.5 * C186) - (cnst8196 + cnst8197)) + cnst8195) + cnst8194) -
        (1.5 * C438);
    const double C893 = C10113 + (zAB * C10114);
    const double C886 = C10104 + (zAB * C10105);
    const double cnst8289 = 0.75 * C851;
    const double cnst8290 = 0.75 * C844;
    const double cnst8291 = 0.75 * C809;
    const double cnst8292 = 0.75 * C802;
    gz[14] += ((((cnst8291 - cnst8292) - cnst8290) + cnst8289) + (1.5 * C886)) -
              (1.5 * C893);
    const double C858 = C9568 + (yAB * C10072);
    const double C816 =
        (C11164 + (xAB * C10989)) + (xAB * (C10989 + (xAB * C12187)));
    gz[22] += ((((1.5 * C816) - (cnst8291 + cnst8292)) + cnst8290) + cnst8289) -
              (1.5 * C858);
    const double C9914 = C12062 + (zAB * C11740);
    const double C725 = C9914 + (xAB * C9814);
    const double C9906 = (C15270 + C4562) + (zAB * C11724);
    const double C718 = C9906 + (xAB * C9805);
    const double cnst8313 = 0.75 * C473;
    const double cnst8314 = 0.75 * C466;
    const double cnst8315 = 0.75 * C221;
    const double cnst8316 = 0.75 * C214;
    gz[69] += ((((cnst8315 - cnst8316) - cnst8314) + cnst8313) + (1.5 * C718)) -
              (1.5 * C725);
    const double C480 = C9616 + (xAB * C9517);
    const double cnst8330 =
        ((C23236 * cnst2) - (((C13690 * de) + (C23237 * C28358)) * cnst4)) +
        C28708;
    const double C26767 =
        ((C25395 - cnst6041) * cnst12) -
        (((C26666 * C28166) * cnst12) + ((C34423 * C36024) * cnst40));
    const double cnst3604 = t[732];
    const double C23720 =
        (cnst3362 - ((cnst3604 + (C26119 * C28358)) * cnst4)) -
        ((C26767 * p) * cnst4);
    const double C11212 = cnst8330 - ((C23720 * p) * cnst4);
    const double C228 = (C11212 + (zAB * C10889)) + (xAB * C9211);
    gz[117] +=
        ((((1.5 * C228) - (cnst8315 + cnst8316)) + cnst8314) + cnst8313) -
        (1.5 * C480);
    const double C1145 = C9914 + (zAB * C10400);
    const double C1138 = C9906 + (zAB * C10392);
    const double cnst8351 = 0.75 * C1103;
    const double cnst8352 = 0.75 * C1096;
    const double cnst8353 = 0.75 * C1061;
    const double cnst8354 = 0.75 * C1054;
    gz[89] +=
        ((((cnst8353 - cnst8354) - cnst8352) + cnst8351) + (1.5 * C1138)) -
        (1.5 * C1145);
    const double C1110 = C10356 + (yAB * C10357);
    const double C1068 =
        (C11212 + (xAB * C11085)) + (xAB * (C11085 + (xAB * C12409)));
    gz[97] +=
        ((((1.5 * C1068) - (cnst8353 + cnst8354)) + cnst8352) + cnst8351) -
        (1.5 * C1110);
    const double C5998 = C8073 + (yAB * C7986);
    const double C8252 = t[490];
    const double C681 = (C8252 + (yAB * C7978)) + (xAB * C5998);
    const double C5989 = C8058 + (yAB * C7970);
    const double C8244 = t[499];
    const double C674 = (C8244 + (yAB * C7962)) + (xAB * C5989);
    gy[54] += ((((cnst7883 - cnst7884) - cnst7878) + cnst7877) + (1.5 * C674)) -
              (1.5 * C681);
    const double C6351 = t[491];
    const double C891 = C6351 + (zAB * C6352);
    const double C6342 = t[500];
    const double C884 = C6342 + (zAB * C6343);
    gy[14] += ((((cnst7897 - cnst7898) - cnst7892) + cnst7891) + (1.5 * C884)) -
              (1.5 * C891);
    const double C476 = C2092 + (xAB * C1993);
    const double C3688 = C13628 + C11228;
    const double C224 = (C3688 + (zAB * C3365)) + (xAB * C1687);
    gx[117] +=
        ((((1.5 * C224) - (cnst8083 + cnst8082)) + cnst8081) + cnst8080) -
        (1.5 * C476);
    const double C1106 = C2832 + (yAB * C2833);
    const double C1064 =
        (C3688 + (xAB * C3561)) + (xAB * (C3561 + (xAB * C4885)));
    gx[97] +=
        ((((1.5 * C1064) - (cnst8095 + cnst8094)) + cnst8093) + cnst8092) -
        (1.5 * C1106);
    const double C11532 = t[353];
    const double C613 = (C11532 + (yAB * C11865)) + (yAB * C9778);
    const double C11100 = t[357];
    const double C571 =
        (C11100 + (xAB * C11772)) + (xAB * (C11772 + (xAB * C11780)));
    const double cnst8415 = 0.75 * C366;
    const double cnst8416 = 0.75 * C324;
    const double cnst8417 = 0.75 * C114;
    const double cnst8418 = 0.75 * C77;
    const double res22 =
        ((((cnst8417 - cnst8418) - cnst8416) + cnst8415) + (1.5 * C571)) -
        (1.5 * C613);
    gz[70] += res22;
    gy[73] += res22;
    gx[71] += res22;
    const double C9525 = t[354];
    const double C403 = C9525 + (zAB * C5773);
    const double C9219 = t[358];
    const double C151 = C9219 + (zAB * C1714);
    const double res23 =
        ((((1.5 * C151) - (cnst8417 + cnst8418)) + cnst8416) + cnst8415) -
        (1.5 * C403);
    gz[110] += res23;
    gy[113] += res23;
    gx[111] += res23;
    const double C627 = (C11564 + (yAB * C11895)) + (yAB * C9796);
    const double C11132 = t[890];
    const double C585 =
        (C11132 + (xAB * C11804)) + (xAB * (C11804 + (xAB * C11812)));
    const double cnst8438 = 0.75 * C375;
    const double cnst8439 = 0.75 * C333;
    const double cnst8440 = 0.75 * C81;
    const double cnst8441 = 0.75 * C123;
    gz[71] += ((((cnst8441 - cnst8440) - cnst8439) + cnst8438) + (1.5 * C585)) -
              (1.5 * C627);
    const double C417 = C9543 + (zAB * C9544);
    const double C9237 = t[891];
    const double C165 = C9237 + (zAB * C9238);
    gz[111] +=
        ((((1.5 * C165) - (cnst8441 + cnst8440)) + cnst8439) + cnst8438) -
        (1.5 * C417);
    const double C11548 = t[789];
    const double C620 = (C11548 + (yAB * C11880)) + (yAB * C9787);
    const double C578 =
        (C11116 + (xAB * C11788)) + (xAB * (C11788 + (xAB * C11796)));
    const double cnst8461 = 0.75 * C368;
    const double cnst8462 = 0.75 * C326;
    const double cnst8463 = 0.75 * C116;
    const double cnst8464 = 0.75 * C74;
    gz[73] += ((((cnst8463 - cnst8464) - cnst8462) + cnst8461) + (1.5 * C578)) -
              (1.5 * C620);
    const double C9534 = t[790];
    const double C410 = C9534 + (zAB * C9535);
    const double C158 = C9228 + (zAB * C9229);
    gz[113] +=
        ((((1.5 * C158) - (cnst8463 + cnst8464)) + cnst8462) + cnst8461) -
        (1.5 * C410);
    const double C625 = (C7802 + (yAB * C8133)) + (yAB * C6034);
    const double C7370 = t[913];
    const double C583 =
        (C7370 + (xAB * C8042)) + (xAB * (C8042 + (xAB * C8050)));
    const double cnst8484 = 0.75 * C373;
    const double cnst8485 = 0.75 * C331;
    const double cnst8486 = 0.75 * C121;
    const double cnst8487 = 0.75 * C79;
    gy[71] += ((((cnst8486 - cnst8487) - cnst8485) + cnst8484) + (1.5 * C583)) -
              (1.5 * C625);
    const double C415 = C5781 + (zAB * C5782);
    const double C5475 = t[914];
    const double C163 = C5475 + (zAB * C5476);
    gy[111] +=
        ((((1.5 * C163) - (cnst8486 + cnst8487)) + cnst8485) + cnst8484) -
        (1.5 * C415);
    const double C4024 = t[810];
    const double C616 = (C4024 + (yAB * C4356)) + (yAB * C2263);
    const double C574 =
        (C3592 + (xAB * C4264)) + (xAB * (C4264 + (xAB * C4272)));
    const double cnst8507 = 0.75 * C364;
    const double cnst8508 = 0.75 * C322;
    const double cnst8509 = 0.75 * C70;
    const double cnst8510 = 0.75 * C112;
    gx[73] += ((((cnst8510 - cnst8509) - cnst8508) + cnst8507) + (1.5 * C574)) -
              (1.5 * C616);
    const double C2010 = t[811];
    const double C406 = C2010 + (zAB * C2011);
    const double C154 = C1704 + (zAB * C1705);
    gx[113] +=
        ((((1.5 * C154) - (cnst8510 + cnst8509)) + cnst8508) + cnst8507) -
        (1.5 * C406);
    const double C7770 = t[877];
    const double C611 = (C7770 + (yAB * C8103)) + (yAB * C6016);
    const double C7338 = t[528];
    const double C569 =
        (C7338 + (xAB * C8010)) + (xAB * (C8010 + (xAB * C8018)));
    const double cnst8530 = 0.75 * C359;
    const double cnst8531 = 0.75 * C317;
    const double cnst8532 = 0.75 * C65;
    const double cnst8533 = 0.75 * C107;
    gy[70] += ((((cnst8533 - cnst8532) - cnst8531) + cnst8530) + (1.5 * C569)) -
              (1.5 * C611);
    const double C5763 = t[878];
    const double C401 = C5763 + (zAB * C5764);
    const double C5457 = t[529];
    const double C149 = C5457 + (zAB * C5458);
    gy[110] +=
        ((((1.5 * C149) - (cnst8533 + cnst8532)) + cnst8531) + cnst8530) -
        (1.5 * C401);
    const double C2236 = C4311 + (yAB * C4224);
    const double C4490 = t[410];
    const double C679 = (C4490 + (yAB * C4216)) + (xAB * C2236);
    const double C2227 = C4296 + (yAB * C4208);
    const double C4482 = t[401];
    const double C672 = (C4482 + (yAB * C4200)) + (xAB * C2227);
    const double cnst8554 = 0.75 * C427;
    const double cnst8555 = 0.75 * C420;
    const double cnst8556 = 0.75 * C168;
    const double cnst8557 = 0.75 * C175;
    gx[54] += ((((cnst8557 - cnst8556) - cnst8555) + cnst8554) + (1.5 * C672)) -
              (1.5 * C679);
    const double C1939 = C3897 + (yAB * C3808);
    const double C2044 = C4072 + (yAB * C3800);
    const double C434 = C2044 + (xAB * C1939);
    const double C1633 = C3465 + (yAB * C3373);
    const double C182 = (C3640 + (yAB * C3365)) + (xAB * C1633);
    gx[102] +=
        ((((1.5 * C182) - (cnst8557 + cnst8556)) + cnst8555) + cnst8554) -
        (1.5 * C434);
    const double C2589 = t[411];
    const double C2590 = t[697];
    const double C889 = C2589 + (zAB * C2590);
    const double C2580 = t[402];
    const double C2581 = t[706];
    const double C882 = C2580 + (zAB * C2581);
    const double cnst8578 = 0.75 * C847;
    const double cnst8579 = 0.75 * C840;
    const double cnst8580 = 0.75 * C798;
    const double cnst8581 = 0.75 * C805;
    gx[14] += ((((cnst8581 - cnst8580) - cnst8579) + cnst8578) + (1.5 * C882)) -
              (1.5 * C889);
    const double C854 = C2044 + (yAB * C2548);
    const double C812 =
        (C3640 + (xAB * C3465)) + (xAB * (C3465 + (xAB * C4663)));
    gx[22] += ((((1.5 * C812) - (cnst8581 + cnst8580)) + cnst8579) + cnst8578) -
              (1.5 * C854);
    const double C4008 = t[440];
    const double C609 = (C4008 + (yAB * C4341)) + (yAB * C2254);
    const double C567 =
        (C3576 + (xAB * C4248)) + (xAB * (C4248 + (xAB * C4256)));
    const double cnst8603 = 0.75 * C357;
    const double cnst8604 = 0.75 * C315;
    const double cnst8605 = 0.75 * C63;
    const double cnst8606 = 0.75 * C105;
    gx[70] += ((((cnst8606 - cnst8605) - cnst8604) + cnst8603) + (1.5 * C567)) -
              (1.5 * C609);
    const double C2001 = t[441];
    const double C399 = C2001 + (zAB * C2002);
    const double C147 = C1695 + (zAB * C1696);
    gx[110] +=
        ((((1.5 * C147) - (cnst8606 + cnst8605)) + cnst8604) + cnst8603) -
        (1.5 * C399);
    const double C2299 = C4419 + (zAB * C4240);
    const double C2446 = C4594 + (zAB * C4326);
    const double cnst8623 = 0.5 * cnst0;
    const double cnst8627 = 0.25 * cnst0;
    const double cnst8635 =
        (((cnst8627 * C252) + (cnst8627 * C259)) - (cnst8623 * C266)) +
        (cnst8627 * C504);
    const double cnst8639 =
        (((cnst8635 + (cnst8627 * C511)) - (cnst8623 * C518)) -
         (cnst8623 * C756)) -
        (cnst8623 * C763);
    gx[57] += cnst8639 + (cnst0 * (C2446 + (yAB * C2299)));
    const double cnst8652 =
        (((cnst8627 * C1302) + (cnst8627 * C1309)) - (cnst8623 * C1316)) +
        (cnst8627 * C1344);
    const double cnst8655 =
        ((cnst8652 + (cnst8627 * C1351)) - (cnst8623 * C1358)) -
        (cnst8623 * C1386);
    gx[37] +=
        (cnst8655 - (cnst8623 * C1393)) + (cnst0 * (C2446 + (zAB * C3172)));
    const double C6007 = C8088 + (yAB * C8002);
    const double cnst8671 =
        (((cnst8627 * C170) + (cnst8627 * C177)) - (cnst8623 * C184)) +
        (cnst8627 * C422);
    const double cnst8675 =
        (((cnst8671 + (cnst8627 * C429)) - (cnst8623 * C436)) -
         (cnst8623 * C674)) -
        (cnst8623 * C681);
    gy[52] += cnst8675 + (cnst0 * ((C8260 + (yAB * C7994)) + (xAB * C6007)));
    const double cnst8688 =
        (((cnst8627 * C800) + (cnst8627 * C807)) - (cnst8623 * C814)) +
        (cnst8627 * C842);
    const double cnst8692 =
        (((cnst8688 + (cnst8627 * C849)) - (cnst8623 * C856)) -
         (cnst8623 * C884)) -
        (cnst8623 * C891);
    gy[12] += cnst8692 + (cnst0 * (C6360 + (zAB * C6361)));
    const double C6061 = C8181 + (zAB * C8002);
    const double C6160 = C8308 + (zAB * C7994);
    const double cnst8707 =
        (((cnst8627 * C212) + (cnst8627 * C219)) - (cnst8623 * C226)) +
        (cnst8627 * C464);
    const double cnst8711 =
        (((cnst8707 + (cnst8627 * C471)) - (cnst8623 * C478)) -
         (cnst8623 * C716)) -
        (cnst8623 * C723);
    gy[67] += cnst8711 + (cnst0 * (C6160 + (xAB * C6061)));
    const double cnst8724 =
        (((cnst8627 * C1052) + (cnst8627 * C1059)) - (cnst8623 * C1066)) +
        (cnst8627 * C1094);
    const double cnst8727 =
        ((cnst8724 + (cnst8627 * C1101)) - (cnst8623 * C1108)) -
        (cnst8623 * C1136);
    gy[87] +=
        (cnst8727 - (cnst8623 * C1143)) + (cnst0 * (C6160 + (zAB * C6646)));
    const double C6208 = C8356 + (zAB * C8088);
    const double cnst8742 =
        (((cnst8627 * C254) + (cnst8627 * C261)) - (cnst8623 * C268)) +
        (cnst8627 * C506);
    const double cnst8746 =
        (((cnst8742 + (cnst8627 * C513)) - (cnst8623 * C520)) -
         (cnst8623 * C758)) -
        (cnst8623 * C765);
    gy[57] += cnst8746 + (cnst0 * (C6208 + (yAB * C6061)));
    const double cnst8759 =
        (((cnst8627 * C1304) + (cnst8627 * C1311)) - (cnst8623 * C1318)) +
        (cnst8627 * C1346);
    const double cnst8762 =
        ((cnst8759 + (cnst8627 * C1353)) - (cnst8623 * C1360)) -
        (cnst8623 * C1388);
    gy[37] +=
        (cnst8762 - (cnst8623 * C1395)) + (cnst0 * (C6208 + (zAB * C6934)));
    const double C28776 = t[12];
    const double cnst2276 = t[370];
    const double cnst8769 =
        ((C28776 - ((cnst2276 + (C26567 * C28358)) * cnst4)) -
         (C35948 * C28745)) *
        cnst4;
    const double cnst2336 = t[380];
    const double C24935 =
        ((C26567 * cnst4) - ((cnst2336 + (C24874 * C28358)) * cnst4)) -
        (C35948 * C28756);
    const double C28755 = C25124 * cnst2;
    const double C24936 =
        ((3 * C28745) - ((cnst7798 + (C25141 * C28358)) * cnst4)) -
        (C35948 * C28755);
    const double C11764 =
        ((cnst8769 - (((C14793 * de) + (C24935 * C28358)) * cnst4)) + C28745) -
        ((C24936 * p) * cnst4);
    const double cnst8798 = (((3 * C24935) * cnst2) -
                             (((C15074 * de) + (C24936 * C28358)) * cnst4)) +
                            C28756;
    const double cnst8800 = C17677 * de;
    const double C36163 = t[461];
    const double C27920 =
        ((C36163 - ((C25124 * C28176) * cnst12)) - (C35955 * C36122)) +
        (4 * C36290);
    const double C25190 =
        ((4 * C28756) - ((cnst8800 + (C25124 * C28358)) * cnst4)) -
        ((C27920 * p) * cnst4);
    const double C11943 = cnst8798 - ((C25190 * p) * cnst4);
    const double C9823 = C11943 + (zAB * C11764);
    const double cnst8823 =
        (((3 * C24565) * cnst2) - ((cnst7269 + (C25067 * C28358)) * cnst4)) +
        C28765;
    const double cnst8825 = C22816 * de;
    const double C34717 = ((C36181 - ((C34394 * C28176) * cnst12)) -
                           ((C35211 * C36030) * cnst40)) +
                          (4 * C36296);
    const double cnst8843 =
        ((-(((C27920 * C28171) * cnst12) + ((C34717 * C36028) * cnst40))) * p) *
        cnst4;
    const double C28758 =
        (((4 * C28765) - ((cnst8825 + (C27793 * C28358)) * cnst4)) - cnst8843) *
        p;
    const double C9970 = (cnst8823 - (C28758 * cnst4)) + (zAB * C11850);
    const double cnst8856 =
        (((cnst8627 * C256) + (cnst8627 * C263)) - (cnst8623 * C270)) +
        (cnst8627 * C508);
    const double cnst8860 =
        (((cnst8856 + (cnst8627 * C515)) - (cnst8623 * C522)) -
         (cnst8623 * C760)) -
        (cnst8623 * C767);
    gz[57] += cnst8860 + (cnst0 * (C9970 + (yAB * C9823)));
    const double cnst8873 =
        (((cnst8627 * C1306) + (cnst8627 * C1313)) - (cnst8623 * C1320)) +
        (cnst8627 * C1348);
    const double cnst8876 =
        ((cnst8873 + (cnst8627 * C1355)) - (cnst8623 * C1362)) -
        (cnst8623 * C1390);
    gz[37] +=
        (cnst8876 - (cnst8623 * C1397)) + (cnst0 * (C9970 + (zAB * C10696)));
    const double C9769 = C11850 + (yAB * C11764);
    const double cnst8892 =
        (((cnst8627 * C172) + (cnst8627 * C179)) - (cnst8623 * C186)) +
        (cnst8627 * C424);
    const double cnst8896 =
        (((cnst8892 + (cnst8627 * C431)) - (cnst8623 * C438)) -
         (cnst8623 * C676)) -
        (cnst8623 * C683);
    gz[52] += cnst8896 + (cnst0 * ((C12022 + (yAB * C11756)) + (xAB * C9769)));
    const double cnst8909 =
        (((cnst8627 * C802) + (cnst8627 * C809)) - (cnst8623 * C816)) +
        (cnst8627 * C844);
    const double cnst8913 =
        (((cnst8909 + (cnst8627 * C851)) - (cnst8623 * C858)) -
         (cnst8623 * C886)) -
        (cnst8623 * C893);
    gz[12] += cnst8913 + (cnst0 * (C10122 + (zAB * C10123)));
    const double cnst8922 =
        (((3 * C23719) * cnst2) - ((cnst7355 + (C24919 * C28358)) * cnst4)) +
        C28761;
    const double cnst8924 = C17692 * de;
    const double cnst8935 =
        ((-(((C27920 * C28166) * cnst12) + ((C34717 * C36024) * cnst40))) * p) *
        cnst4;
    const double C28757 =
        (((4 * C28761) - ((cnst8924 + (C27694 * C28358)) * cnst4)) - cnst8935) *
        p;
    const double C9922 = (cnst8922 - (C28757 * cnst4)) + (zAB * C11756);
    const double cnst8948 =
        (((cnst8627 * C214) + (cnst8627 * C221)) - (cnst8623 * C228)) +
        (cnst8627 * C466);
    const double cnst8952 =
        (((cnst8948 + (cnst8627 * C473)) - (cnst8623 * C480)) -
         (cnst8623 * C718)) -
        (cnst8623 * C725);
    gz[67] += cnst8952 + (cnst0 * (C9922 + (xAB * C9823)));
    const double cnst8965 =
        (((cnst8627 * C1054) + (cnst8627 * C1061)) - (cnst8623 * C1068)) +
        (cnst8627 * C1096);
    const double cnst8968 =
        ((cnst8965 + (cnst8627 * C1103)) - (cnst8623 * C1110)) -
        (cnst8623 * C1138);
    gz[87] +=
        (cnst8968 - (cnst8623 * C1145)) + (cnst0 * (C9922 + (zAB * C10408)));
    const double cnst8970 = 0.375 * cnst0;
    const double C347 = (C11404 + (yAB * C11405)) + (yAB * C9454);
    const double C340 = (C11388 + (yAB * C11389)) + (yAB * C9445);
    const double C305 =
        (C10972 + (xAB * C11308)) + (xAB * (C11308 + (xAB * C11316)));
    const double C298 =
        (C10956 + (xAB * C11292)) + (xAB * (C11292 + (xAB * C11300)));
    const double C95 = C9147 + (yAB * C9148);
    const double C88 = C9138 + (yAB * C9139);
    const double cnst8989 = 0.125 * cnst0;
    const double C46 =
        (C10854 + (xAB * C10855)) + (xAB * (C10855 + (xAB * C10863)));
    const double cnst8993 = cnst8989 * C46;
    const double C53 =
        (C10871 + (xAB * C10872)) + (xAB * (C10872 + (xAB * C10880)));
    const double cnst8997 = cnst8989 * C53;
    const double cnst8998 = cnst8993 - cnst8997;
    const double cnst9002 =
        (((3 * cnst8998) - (cnst8970 * C88)) + (cnst8970 * C95)) -
        (cnst8970 * C298);
    gz[124] += ((cnst9002 + (cnst8970 * C305)) + (cnst8970 * C340)) -
               (cnst8970 * C347);
    const double cnst9013 =
        (((2 * C19032) * cnst4) - ((cnst7748 + (C19199 * C28354)) * cnst4)) +
        C28475;
    const double C22132 = ((C36160 - ((C22116 * C28171) * cnst12)) -
                           ((C32179 * C36028) * cnst40)) +
                          (5 * C36273);
    const double C19200 =
        ((5 * C28475) - (((C22127 * de) + (C22116 * C28354)) * cnst4)) -
        ((C22132 * p) * cnst4);
    const double C345 =
        ((cnst9013 - ((C19200 * p) * cnst4)) + (yAB * C7643)) + (yAB * C5692);
    const double C338 = ((C14097 - cnst7752) + (yAB * C7627)) + (yAB * C5683);
    const double C303 =
        (C7210 + (xAB * C7546)) + (xAB * (C7546 + (xAB * C7554)));
    const double C296 =
        (C7194 + (xAB * C7530)) + (xAB * (C7530 + (xAB * C7538)));
    const double C93 = C5385 + (yAB * C5386);
    const double C86 = C5376 + (yAB * C5377);
    const double C44 =
        (C7092 + (xAB * C7093)) + (xAB * (C7093 + (xAB * C7101)));
    const double cnst9050 = cnst8989 * C44;
    const double cnst9060 =
        (C13009 * de) +
        ((-(((cnst7145 + (C18063 * C28354)) + C28529) * cnst4)) * C28354);
    const double C51 =
        (((C28423 - (cnst9060 * cnst4)) - C28604) + (xAB * C7110)) +
        (xAB * (C7110 + (xAB * C7118)));
    const double cnst9063 = cnst8989 * C51;
    const double cnst9064 = cnst9050 - cnst9063;
    const double cnst9068 =
        (((3 * cnst9064) - (cnst8970 * C86)) + (cnst8970 * C93)) -
        (cnst8970 * C296);
    gy[124] += ((cnst9068 + (cnst8970 * C303)) + (cnst8970 * C338)) -
               (cnst8970 * C345);
    const double C2398 = C4546 + (zAB * C4232);
    const double cnst9084 =
        (((cnst8627 * C210) + (cnst8627 * C217)) - (cnst8623 * C224)) +
        (cnst8627 * C462);
    const double cnst9088 =
        (((cnst9084 + (cnst8627 * C469)) - (cnst8623 * C476)) -
         (cnst8623 * C714)) -
        (cnst8623 * C721);
    gx[67] += cnst9088 + (cnst0 * (C2398 + (xAB * C2299)));
    const double cnst9101 =
        (((cnst8627 * C1050) + (cnst8627 * C1057)) - (cnst8623 * C1064)) +
        (cnst8627 * C1092);
    const double cnst9104 =
        ((cnst9101 + (cnst8627 * C1099)) - (cnst8623 * C1106)) -
        (cnst8623 * C1134);
    gx[87] +=
        (cnst9104 - (cnst8623 * C1141)) + (cnst0 * (C2398 + (zAB * C2884)));
    const double C343 = (C3880 + (yAB * C3881)) + (yAB * C1930);
    const double C28326 = t[828];
    const double cnst9117 =
        (C14000 * de) +
        ((-(((cnst7041 + (C14004 * C28353)) + C28326) * cnst4)) * C28353);
    const double cnst9125 =
        (((C28224 - ((cnst7380 + (C16836 * C28353)) * cnst4)) - C28396) * p) *
        cnst4;
    const double C336 =
        (((C28224 - (cnst9117 * cnst4)) - cnst9125) + (yAB * C3865)) +
        (yAB * C1921);
    const double C301 =
        (C3448 + (xAB * C3784)) + (xAB * (C3784 + (xAB * C3792)));
    const double C294 =
        (C3432 + (xAB * C3768)) + (xAB * (C3768 + (xAB * C3776)));
    const double C91 = C1623 + (yAB * C1624);
    const double C84 = C1614 + (yAB * C1615);
    const double C49 =
        (C3347 + (xAB * C3348)) + (xAB * (C3348 + (xAB * C3356)));
    const double cnst9142 = cnst8989 * C49;
    const double cnst9153 = (((2 * C12863) * cnst4) -
                             (((C12859 * de) + (C12864 * C28353)) * cnst4)) +
                            C28168;
    const double C15781 = ((C36147 - ((C15765 * C28166) * cnst12)) -
                           ((C29382 * C36024) * cnst40)) +
                          (5 * C36242);
    const double C12866 =
        ((5 * C28168) - (((C15777 * de) + (C15765 * C28353)) * cnst4)) -
        ((C15781 * p) * cnst4);
    const double C40 = ((cnst9153 - ((C12866 * p) * cnst4)) + (xAB * C3331)) +
                       (xAB * (C3331 + (xAB * C3339)));
    const double cnst9171 = cnst8989 * C40;
    const double cnst9172 = cnst9171 - cnst9142;
    const double cnst9176 =
        (((3 * cnst9172) - (cnst8970 * C84)) + (cnst8970 * C91)) -
        (cnst8970 * C294);
    gx[124] += ((cnst9176 + (cnst8970 * C301)) + (cnst8970 * C336)) -
               (cnst8970 * C343);
    const double C655 =
        ((zAB * C11959) - (((C25125 * C28354) + C28259) * cnst4)) +
        (zAB * C9832);
    const double cnst9195 =
        (((cnst8627 * C77) + (cnst8627 * C114)) - (cnst8623 * C151)) +
        (cnst8627 * C324);
    const double cnst9199 =
        (((cnst9195 + (cnst8627 * C366)) - (cnst8623 * C403)) -
         (cnst8623 * C571)) -
        (cnst8623 * C613);
    const double res24 = cnst9199 + (cnst0 * C655);
    gz[60] += res24;
    gy[63] += res24;
    gx[61] += res24;
    const double C15026 = -(((C17677 * C28354) + C37108) * cnst4);
    const double C22878 = (5 * C36275) - (((C22863 * C28176) * cnst12) +
                                          ((C32393 * C36030) * cnst40));
    const double cnst9222 = (((5 * C28507) - ((C22863 * C28358) * cnst4)) -
                             ((C22878 * p) * cnst4)) *
                            p;
    const double C8180 =
        (((4 * C28763) - ((C25158 * C28358) * cnst4)) + C28507) -
        (cnst9222 * cnst4);
    const double cnst9236 =
        (((cnst8627 * C81) + (cnst8627 * C123)) - (cnst8623 * C165)) +
        (cnst8627 * C333);
    const double cnst9240 =
        (((cnst9236 + (cnst8627 * C375)) - (cnst8623 * C417)) -
         (cnst8623 * C585)) -
        (cnst8623 * C627);
    gz[61] += cnst9240 +
              (cnst0 * (((zAB * C11991) - (C15026 - C8180)) + (zAB * C9850)));
    const double C14928 = -(((C17677 * C28353) + C37107) * cnst4);
    const double C17811 = (5 * C36247) - (((C17796 * C28176) * cnst12) +
                                          ((C30043 * C36030) * cnst40));
    const double cnst9263 = (((5 * C28256) - ((C17796 * C28358) * cnst4)) -
                             ((C17811 * p) * cnst4)) *
                            p;
    const double C4418 =
        (((4 * cnst5658) - ((C25125 * C28358) * cnst4)) + C28256) -
        (cnst9263 * cnst4);
    const double cnst9277 =
        (((cnst8627 * C74) + (cnst8627 * C116)) - (cnst8623 * C158)) +
        (cnst8627 * C326);
    const double cnst9281 =
        (((cnst9277 + (cnst8627 * C368)) - (cnst8623 * C410)) -
         (cnst8623 * C578)) -
        (cnst8623 * C620);
    gz[63] += cnst9281 +
              (cnst0 * (((zAB * C11975) - (C14928 - C4418)) + (zAB * C9841)));
    const double C38056 = t[797];
    const double C27930 = (4 * C38056) - (((C17677 * C28176) * cnst12) +
                                          ((C29986 * C38020) * cnst202));
    const double C15058 =
        ((4 * C37131) - ((C17677 * C28358) * cnst4)) - ((C27930 * p) * cnst4);
    const double cnst9296 = C15058 * de;
    const double cnst9300 = ((cnst9296 + (C25158 * C28354)) + cnst6875) * cnst4;
    const double cnst9312 =
        (((cnst8627 * C79) + (cnst8627 * C121)) - (cnst8623 * C163)) +
        (cnst8627 * C331);
    const double cnst9316 =
        (((cnst9312 + (cnst8627 * C373)) - (cnst8623 * C415)) -
         (cnst8623 * C583)) -
        (cnst8623 * C625);
    gy[61] += cnst9316 + (cnst0 * (((zAB * C8229) - cnst9300) + (zAB * C6088)));
    const double cnst9322 = ((cnst9296 + (C25125 * C28353)) + cnst6701) * cnst4;
    const double cnst9334 =
        (((cnst8627 * C70) + (cnst8627 * C112)) - (cnst8623 * C154)) +
        (cnst8627 * C322);
    const double cnst9338 =
        (((cnst9334 + (cnst8627 * C364)) - (cnst8623 * C406)) -
         (cnst8623 * C574)) -
        (cnst8623 * C616);
    gx[63] += cnst9338 + (cnst0 * (((zAB * C4451) - cnst9322) + (zAB * C2317)));
    const double C28351 = t[777];
    const double C20064 = -(((C14932 * C28354) + C28351) * cnst4);
    const double C28415 = t[786];
    const double C4402 =
        (C28256 - ((C20064 * C28354) * cnst4)) -
        ((((C28256 - ((C17665 * C28354) * cnst4)) - C28415) * p) * cnst4);
    const double cnst9364 =
        (((cnst8627 * C65) + (cnst8627 * C107)) - (cnst8623 * C149)) +
        (cnst8627 * C317);
    const double cnst9368 =
        (((cnst9364 + (cnst8627 * C359)) - (cnst8623 * C401)) -
         (cnst8623 * C569)) -
        (cnst8623 * C611);
    gy[60] += cnst9368 +
              (cnst0 * (((zAB * C8197) - (C14928 - C4402)) + (zAB * C6070)));
    const double C2245 = C4326 + (yAB * C4240);
    const double cnst9383 =
        (((cnst8627 * C168) + (cnst8627 * C175)) - (cnst8623 * C182)) +
        (cnst8627 * C420);
    const double cnst9387 =
        (((cnst9383 + (cnst8627 * C427)) - (cnst8623 * C434)) -
         (cnst8623 * C672)) -
        (cnst8623 * C679);
    gx[52] += cnst9387 + (cnst0 * ((C4498 + (yAB * C4232)) + (xAB * C2245)));
    const double cnst9400 =
        (((cnst8627 * C798) + (cnst8627 * C805)) - (cnst8623 * C812)) +
        (cnst8627 * C840);
    const double cnst9404 =
        (((cnst9400 + (cnst8627 * C847)) - (cnst8623 * C854)) -
         (cnst8623 * C882)) -
        (cnst8623 * C889);
    gx[12] += cnst9404 + (cnst0 * (C2598 + (zAB * C2599)));
    const double C28651 = t[887];
    const double C8148 =
        (C28507 - ((C20064 * C28353) * cnst4)) -
        ((((C28507 - ((C22636 * C28353) * cnst4)) - C28651) * p) * cnst4);
    const double cnst9427 =
        (((cnst8627 * C63) + (cnst8627 * C105)) - (cnst8623 * C147)) +
        (cnst8627 * C315);
    const double cnst9431 =
        (((cnst9427 + (cnst8627 * C357)) - (cnst8623 * C399)) -
         (cnst8623 * C567)) -
        (cnst8623 * C609);
    gx[60] += cnst9431 +
              (cnst0 * (((zAB * C4435) - (C15026 - C8148)) + (zAB * C2308)));
    const double C599 = (C11500 + (yAB * C11835)) + (yAB * C9760);
    const double C592 = (C11484 + (yAB * C11820)) + (yAB * C9751);
    const double C557 =
        (C11068 + (xAB * C11740)) + (xAB * (C11740 + (xAB * C11748)));
    const double C550 =
        (C11052 + (xAB * C11724)) + (xAB * (C11724 + (xAB * C11732)));
    const double cnst9446 = 0.375 * C347;
    const double cnst9447 = 0.375 * C340;
    const double cnst9448 = 0.375 * C305;
    const double cnst9449 = 0.375 * C298;
    const double cnst9450 = 0.375 * C95;
    const double cnst9451 = 0.375 * C88;
    const double cnst9454 = (0.375 * C53) - (0.375 * C46);
    const double cnst9460 =
        (((((cnst9454 + cnst9451) - cnst9450) - cnst9449) + cnst9448) +
         cnst9447) -
        cnst9446;
    gz[74] += (((cnst9460 + (0.75 * C550)) - (0.75 * C557)) - (0.75 * C592)) +
              (0.75 * C599);
    const double C389 = C9507 + (zAB * C9508);
    const double C382 = C9498 + (zAB * C9499);
    const double C137 = C9201 + (zAB * C9202);
    const double C130 = C9192 + (zAB * C9193);
    const double cnst9476 =
        ((((cnst9454 - cnst9451) + cnst9450) + (0.75 * C130)) - (0.75 * C137)) +
        cnst9449;
    gz[114] +=
        ((((cnst9476 - cnst9448) + cnst9447) - cnst9446) - (0.75 * C382)) +
        (0.75 * C389);
    const double C7738 = t[752];
    const double C597 = (C7738 + (yAB * C8073)) + (yAB * C5998);
    const double C7722 = t[439];
    const double C590 = (C7722 + (yAB * C8058)) + (yAB * C5989);
    const double C555 =
        (C7306 + (xAB * C7978)) + (xAB * (C7978 + (xAB * C7986)));
    const double C548 =
        (C7290 + (xAB * C7962)) + (xAB * (C7962 + (xAB * C7970)));
    const double cnst9495 = 0.375 * C345;
    const double cnst9496 = 0.375 * C338;
    const double cnst9497 = 0.375 * C303;
    const double cnst9498 = 0.375 * C296;
    const double cnst9499 = 0.375 * C93;
    const double cnst9500 = 0.375 * C86;
    const double cnst9503 = (0.375 * C51) - (0.375 * C44);
    const double cnst9509 =
        (((((cnst9503 + cnst9500) - cnst9499) - cnst9498) + cnst9497) +
         cnst9496) -
        cnst9495;
    gy[74] += (((cnst9509 + (0.75 * C548)) - (0.75 * C555)) - (0.75 * C590)) +
              (0.75 * C597);
    const double C5745 = t[753];
    const double C387 = C5745 + (zAB * C5746);
    const double C5736 = t[737];
    const double C380 = C5736 + (zAB * C5737);
    const double C135 = C5439 + (zAB * C5440);
    const double C128 = C5430 + (zAB * C5431);
    const double cnst9525 =
        ((((cnst9503 - cnst9500) + cnst9499) + (0.75 * C128)) - (0.75 * C135)) +
        cnst9498;
    gy[114] +=
        ((((cnst9525 - cnst9497) + cnst9496) - cnst9495) - (0.75 * C380)) +
        (0.75 * C387);
    const double C3976 = t[874];
    const double C595 = (C3976 + (yAB * C4311)) + (yAB * C2236);
    const double C3960 = t[871];
    const double C588 = (C3960 + (yAB * C4296)) + (yAB * C2227);
    const double C3544 = t[527];
    const double C553 =
        (C3544 + (xAB * C4216)) + (xAB * (C4216 + (xAB * C4224)));
    const double C3528 = t[734];
    const double C546 =
        (C3528 + (xAB * C4200)) + (xAB * (C4200 + (xAB * C4208)));
    const double cnst9544 = 0.375 * C343;
    const double cnst9545 = 0.375 * C336;
    const double cnst9546 = 0.375 * C301;
    const double cnst9547 = 0.375 * C294;
    const double cnst9548 = 0.375 * C91;
    const double cnst9549 = 0.375 * C84;
    const double cnst9552 = (0.375 * C49) - (0.375 * C40);
    const double cnst9558 =
        (((((cnst9552 + cnst9549) - cnst9548) - cnst9547) + cnst9546) +
         cnst9545) -
        cnst9544;
    gx[74] += (((cnst9558 + (0.75 * C546)) - (0.75 * C553)) - (0.75 * C588)) +
              (0.75 * C595);
    const double C1983 = t[875];
    const double C385 = C1983 + (zAB * C1984);
    const double C1974 = t[872];
    const double C378 = C1974 + (zAB * C1975);
    const double C1677 = t[728];
    const double C133 = C1677 + (zAB * C1678);
    const double C1668 = t[735];
    const double C126 = C1668 + (zAB * C1669);
    const double cnst9574 =
        ((((cnst9552 - cnst9549) + cnst9548) + (0.75 * C126)) - (0.75 * C133)) +
        cnst9547;
    gx[114] +=
        ((((cnst9574 - cnst9546) + cnst9545) - cnst9544) - (0.75 * C378)) +
        (0.75 * C385);
    const double C352 = (C7658 + (yAB * C7659)) + (yAB * C5701);
    const double C310 =
        (C7226 + (xAB * C7562)) + (xAB * (C7562 + (xAB * C7570)));
    const double C100 = C5394 + (yAB * C5395);
    const double C58 =
        (C7126 + (xAB * C7127)) + (xAB * (C7127 + (xAB * C7135)));
    const double cnst9596 = ((-(0.125 * C44)) - (0.125 * C51)) + (0.25 * C58);
    const double cnst9602 =
        (((((3 * cnst9596) + cnst9500) + cnst9499) - (0.75 * C100)) +
         cnst9498) +
        cnst9497;
    gy[122] +=
        (((cnst9602 - (0.75 * C310)) - cnst9496) - cnst9495) + (0.75 * C352);
    const double C28832 = t[560];
    const double cnst9614 =
        (C14128 * de) +
        ((-(((cnst7041 + (C24226 * C28358)) + C28832) * cnst4)) * C28358);
    const double C354 =
        (((C28723 - (cnst9614 * cnst4)) - C28877) + (yAB * C11421)) +
        (yAB * C9463);
    const double C312 =
        (C10988 + (xAB * C11324)) + (xAB * (C11324 + (xAB * C11332)));
    const double C102 = C9156 + (yAB * C9157);
    const double C28783 = t[647];
    const double cnst9633 =
        (C13056 * de) +
        ((-(((cnst7145 + (C23124 * C28358)) + C28783) * cnst4)) * C28358);
    const double C60 =
        (((C28671 - (cnst9633 * cnst4)) - C28855) + (xAB * C10889)) +
        (xAB * (C10889 + (xAB * C10897)));
    const double cnst9641 = ((-(0.125 * C46)) - (0.125 * C53)) + (0.25 * C60);
    const double cnst9647 =
        (((((3 * cnst9641) + cnst9451) + cnst9450) - (0.75 * C102)) +
         cnst9449) +
        cnst9448;
    gz[122] +=
        (((cnst9647 - (0.75 * C312)) - cnst9447) - cnst9446) + (0.75 * C354);
    const double C350 = (C3896 + (yAB * C3897)) + (yAB * C1939);
    const double C308 =
        (C3464 + (xAB * C3800)) + (xAB * (C3800 + (xAB * C3808)));
    const double C98 = C1632 + (yAB * C1633);
    const double C56 =
        (C3364 + (xAB * C3365)) + (xAB * (C3365 + (xAB * C3373)));
    const double cnst9668 = ((-(0.125 * C40)) - (0.125 * C49)) + (0.25 * C56);
    const double cnst9674 =
        (((((3 * cnst9668) + cnst9549) + cnst9548) - (0.75 * C98)) + cnst9547) +
        cnst9546;
    gx[122] +=
        (((cnst9674 - (0.75 * C308)) - cnst9545) - cnst9544) + (0.75 * C350);
    const double C641 = ((C15058 - cnst9300) + (zAB * C11927)) + (zAB * C9814);
    const double C634 = ((C15058 - cnst9322) + (zAB * C11911)) + (zAB * C9805);
    const double cnst9684 = cnst8627 * C599;
    const double cnst9685 = cnst8627 * C592;
    const double cnst9686 = cnst8627 * C557;
    const double cnst9687 = cnst8627 * C550;
    const double cnst9688 = cnst8627 * C389;
    const double cnst9689 = cnst8627 * C382;
    const double cnst9690 = cnst8989 * C347;
    const double cnst9691 = cnst8989 * C340;
    const double cnst9692 = cnst8989 * C305;
    const double cnst9693 = cnst8989 * C298;
    const double cnst9694 = cnst8627 * C137;
    const double cnst9695 = cnst8627 * C130;
    const double cnst9696 = cnst8989 * C95;
    const double cnst9697 = cnst8989 * C88;
    const double cnst9703 =
        (((((cnst8998 + cnst9697) - cnst9696) - cnst9695) + cnst9694) +
         cnst9693) -
        cnst9692;
    const double cnst9709 =
        (((((cnst9703 + cnst9691) - cnst9690) - cnst9689) + cnst9688) -
         cnst9687) +
        cnst9686;
    gz[64] += (((cnst9709 - cnst9685) + cnst9684) + (cnst8623 * C634)) -
              (cnst8623 * C641);
    const double C606 = (C11516 + (yAB * C11850)) + (yAB * C9769);
    const double C564 =
        (C11084 + (xAB * C11756)) + (xAB * (C11756 + (xAB * C11764)));
    const double cnst9720 = cnst8627 * C354;
    const double cnst9721 = cnst8627 * C312;
    const double cnst9722 = cnst8627 * C102;
    const double cnst9725 = (cnst8993 + cnst8997) - (cnst8627 * C60);
    const double cnst9731 =
        (((((cnst9725 - cnst9697) - cnst9696) + cnst9722) + cnst9693) +
         cnst9692) -
        cnst9721;
    const double cnst9737 =
        (((((cnst9731 - cnst9691) - cnst9690) + cnst9720) - cnst9687) -
         cnst9686) +
        (cnst8623 * C564);
    gz[72] += ((cnst9737 + cnst9685) + cnst9684) - (cnst8623 * C606);
    const double C396 = C9516 + (zAB * C9517);
    const double C144 = C9210 + (zAB * C9211);
    const double cnst9749 =
        (((((cnst9725 + cnst9697) + cnst9696) - cnst9722) - cnst9695) -
         cnst9694) +
        (cnst8623 * C144);
    const double cnst9755 =
        (((((cnst9749 - cnst9693) - cnst9692) + cnst9721) - cnst9691) -
         cnst9690) +
        cnst9720;
    gz[112] += ((cnst9755 + cnst9689) + cnst9688) - (cnst8623 * C396);
    const double C28602 = t[472];
    const double cnst9766 =
        (C15026 * de) +
        ((-(((cnst8800 + (C20063 * C28354)) + C28602) * cnst4)) * C28354);
    const double cnst9774 =
        (((C28507 - ((cnst8825 + (C22735 * C28354)) * cnst4)) - C28663) * p) *
        cnst4;
    const double C639 =
        (((C28507 - (cnst9766 * cnst4)) - cnst9774) + (zAB * C8165)) +
        (zAB * C6052);
    const double C632 = (C8148 + (zAB * C8149)) + (zAB * C6043);
    const double cnst9779 = cnst8627 * C597;
    const double cnst9780 = cnst8627 * C590;
    const double cnst9781 = cnst8627 * C555;
    const double cnst9782 = cnst8627 * C548;
    const double cnst9783 = cnst8627 * C387;
    const double cnst9784 = cnst8627 * C380;
    const double cnst9785 = cnst8989 * C345;
    const double cnst9786 = cnst8989 * C338;
    const double cnst9787 = cnst8989 * C303;
    const double cnst9788 = cnst8989 * C296;
    const double cnst9789 = cnst8627 * C135;
    const double cnst9790 = cnst8627 * C128;
    const double cnst9791 = cnst8989 * C93;
    const double cnst9792 = cnst8989 * C86;
    const double cnst9798 =
        (((((cnst9064 + cnst9792) - cnst9791) - cnst9790) + cnst9789) +
         cnst9788) -
        cnst9787;
    const double cnst9804 =
        (((((cnst9798 + cnst9786) - cnst9785) - cnst9784) + cnst9783) -
         cnst9782) +
        cnst9781;
    gy[64] += (((cnst9804 - cnst9780) + cnst9779) + (cnst8623 * C632)) -
              (cnst8623 * C639);
    const double C604 = (C7754 + (yAB * C8088)) + (yAB * C6007);
    const double C562 =
        (C7322 + (xAB * C7994)) + (xAB * (C7994 + (xAB * C8002)));
    const double cnst9815 = cnst8627 * C352;
    const double cnst9816 = cnst8627 * C310;
    const double cnst9817 = cnst8627 * C100;
    const double cnst9820 = (cnst9050 + cnst9063) - (cnst8627 * C58);
    const double cnst9826 =
        (((((cnst9820 - cnst9792) - cnst9791) + cnst9817) + cnst9788) +
         cnst9787) -
        cnst9816;
    const double cnst9832 =
        (((((cnst9826 - cnst9786) - cnst9785) + cnst9815) - cnst9782) -
         cnst9781) +
        (cnst8623 * C562);
    gy[72] += ((cnst9832 + cnst9780) + cnst9779) - (cnst8623 * C604);
    const double C394 = C5754 + (zAB * C5755);
    const double C142 = C5448 + (zAB * C5449);
    const double cnst9844 =
        (((((cnst9820 + cnst9792) + cnst9791) - cnst9817) - cnst9790) -
         cnst9789) +
        (cnst8623 * C142);
    const double cnst9850 =
        (((((cnst9844 - cnst9788) - cnst9787) + cnst9816) - cnst9786) -
         cnst9785) +
        cnst9815;
    gy[112] += ((cnst9850 + cnst9784) + cnst9783) - (cnst8623 * C394);
    const double C637 = (C4402 + (zAB * C4403)) + (zAB * C2290);
    const double C28349 = t[760];
    const double cnst9864 =
        (C14928 * de) +
        ((-(((cnst8800 + (C14932 * C28353)) + C28349) * cnst4)) * C28353);
    const double cnst9872 =
        (((C28256 - ((cnst8924 + (C17564 * C28353)) * cnst4)) - C28403) * p) *
        cnst4;
    const double C630 =
        (((C28256 - (cnst9864 * cnst4)) - cnst9872) + (zAB * C4387)) +
        (zAB * C2281);
    const double cnst9874 = cnst8627 * C595;
    const double cnst9875 = cnst8627 * C588;
    const double cnst9876 = cnst8627 * C553;
    const double cnst9877 = cnst8627 * C546;
    const double cnst9878 = cnst8627 * C385;
    const double cnst9879 = cnst8627 * C378;
    const double cnst9880 = cnst8989 * C343;
    const double cnst9881 = cnst8989 * C336;
    const double cnst9882 = cnst8989 * C301;
    const double cnst9883 = cnst8989 * C294;
    const double cnst9884 = cnst8627 * C133;
    const double cnst9885 = cnst8627 * C126;
    const double cnst9886 = cnst8989 * C91;
    const double cnst9887 = cnst8989 * C84;
    const double cnst9893 =
        (((((cnst9172 + cnst9887) - cnst9886) - cnst9885) + cnst9884) +
         cnst9883) -
        cnst9882;
    const double cnst9899 =
        (((((cnst9893 + cnst9881) - cnst9880) - cnst9879) + cnst9878) -
         cnst9877) +
        cnst9876;
    gx[64] += (((cnst9899 - cnst9875) + cnst9874) + (cnst8623 * C630)) -
              (cnst8623 * C637);
    const double C602 = (C3992 + (yAB * C4326)) + (yAB * C2245);
    const double C560 =
        (C3560 + (xAB * C4232)) + (xAB * (C4232 + (xAB * C4240)));
    const double cnst9910 = cnst8627 * C350;
    const double cnst9911 = cnst8627 * C308;
    const double cnst9912 = cnst8627 * C98;
    const double cnst9915 = (cnst9171 + cnst9142) - (cnst8627 * C56);
    const double cnst9921 =
        (((((cnst9915 - cnst9887) - cnst9886) + cnst9912) + cnst9883) +
         cnst9882) -
        cnst9911;
    const double cnst9927 =
        (((((cnst9921 - cnst9881) - cnst9880) + cnst9910) - cnst9877) -
         cnst9876) +
        (cnst8623 * C560);
    gx[72] += ((cnst9927 + cnst9875) + cnst9874) - (cnst8623 * C602);
    const double C392 = C1992 + (zAB * C1993);
    const double C140 = C1686 + (zAB * C1687);
    const double cnst9939 =
        (((((cnst9915 + cnst9887) + cnst9886) - cnst9912) - cnst9885) -
         cnst9884) +
        (cnst8623 * C140);
    const double cnst9945 =
        (((((cnst9939 - cnst9883) - cnst9882) + cnst9911) - cnst9881) -
         cnst9880) +
        cnst9910;
    gx[112] += ((cnst9945 + cnst9879) + cnst9878) - (cnst8623 * C392);
    const double cnst9976 =
        (((cnst9596 - (0.125 * C86)) - (0.125 * C93)) + (0.25 * C100)) +
        (0.25 * C128);
    const double cnst9980 =
        (((cnst9976 + (0.25 * C135)) - (0.5 * C142)) - (0.125 * C296)) -
        (0.125 * C303);
    const double cnst9984 =
        (((cnst9980 + (0.25 * C310)) - (0.125 * C338)) - (0.125 * C345)) +
        (0.25 * C352);
    const double cnst9988 =
        (((cnst9984 + (0.25 * C380)) + (0.25 * C387)) - (0.5 * C394)) +
        (0.25 * C548);
    const double cnst9992 =
        (((cnst9988 + (0.25 * C555)) - (0.5 * C562)) + (0.25 * C590)) +
        (0.25 * C597);
    gy[62] += (((cnst9992 - (0.5 * C604)) - (0.5 * C632)) - (0.5 * C639)) +
              ((C8180 + (zAB * C8181)) + (zAB * C6061));
    const double cnst10004 =
        (((2 * C24936) * cnst4) - ((cnst9296 + (C25190 * C28358)) * cnst4)) +
        C28755;
    const double C27936 = ((C36166 - ((C27920 * C28176) * cnst12)) -
                           ((C34717 * C36030) * cnst40)) +
                          (5 * C36291);
    const double C25191 =
        ((5 * C28755) - (((C27930 * de) + (C27920 * C28358)) * cnst4)) -
        ((C27936 * p) * cnst4);
    const double C648 =
        ((cnst10004 - ((C25191 * p) * cnst4)) + (zAB * C11943)) + (zAB * C9823);
    const double cnst10048 =
        (((cnst9641 - (0.125 * C88)) - (0.125 * C95)) + (0.25 * C102)) +
        (0.25 * C130);
    const double cnst10052 =
        (((cnst10048 + (0.25 * C137)) - (0.5 * C144)) - (0.125 * C298)) -
        (0.125 * C305);
    const double cnst10056 =
        (((cnst10052 + (0.25 * C312)) - (0.125 * C340)) - (0.125 * C347)) +
        (0.25 * C354);
    const double cnst10060 =
        (((cnst10056 + (0.25 * C382)) + (0.25 * C389)) - (0.5 * C396)) +
        (0.25 * C550);
    const double cnst10064 =
        (((cnst10060 + (0.25 * C557)) - (0.5 * C564)) + (0.25 * C592)) +
        (0.25 * C599);
    gz[62] +=
        (((cnst10064 - (0.5 * C606)) - (0.5 * C634)) - (0.5 * C641)) + C648;
    const double cnst10096 =
        (((cnst9668 - (0.125 * C84)) - (0.125 * C91)) + (0.25 * C98)) +
        (0.25 * C126);
    const double cnst10100 =
        (((cnst10096 + (0.25 * C133)) - (0.5 * C140)) - (0.125 * C294)) -
        (0.125 * C301);
    const double cnst10104 =
        (((cnst10100 + (0.25 * C308)) - (0.125 * C336)) - (0.125 * C343)) +
        (0.25 * C350);
    const double cnst10108 =
        (((cnst10104 + (0.25 * C378)) + (0.25 * C385)) - (0.5 * C392)) +
        (0.25 * C546);
    const double cnst10112 =
        (((cnst10108 + (0.25 * C553)) - (0.5 * C560)) + (0.25 * C588)) +
        (0.25 * C595);
    gx[62] += (((cnst10112 - (0.5 * C602)) - (0.5 * C630)) - (0.5 * C637)) +
              ((C4418 + (zAB * C4419)) + (zAB * C2299));
}
