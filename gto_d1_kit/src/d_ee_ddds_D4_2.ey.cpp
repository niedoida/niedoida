/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2220_4_2(const double ae,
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
    const double C13152 = t[1178];
    const double C13817 = t[1175];
    const double C28215 = t[268];
    const double cnst2 = t[3];
    const double cnst3 = t[4];
    const double cnst5429 = t[1177];
    const double p = t[5];
    const double C3768 =
        ((cnst5429 + (C13817 * cnst2)) + C28215) - ((C13152 * p) * cnst3);
    const double C14476 = t[189];
    const double C28242 = C14476 * cnst2;
    const double C28353 = t[90];
    const double C28431 = t[190];
    const double cnst2085 = t[294];
    const double cnst716 = t[100];
    const double C14210 = (cnst716 - (C28353 * cnst2085)) - C28431;
    const double C17185 = t[38];
    const double cnst5442 = C17185 * cnst2;
    const double C14211 = t[186];
    const double C28231 = C14211 * cnst2;
    const double C28344 = t[269];
    const double C28421 = t[196];
    const double cnst339 = t[40];
    const double C14212 = ((cnst339 - (C28353 * C28344)) + C28231) - C28421;
    const double C17200 = t[39];
    const double C37186 = t[206];
    const double cnst5453 =
        ((((cnst5442 - ((C17200 * C28353) * cnst3)) - C37186) * de) * cnst3) -
        ((C14212 * C28353) * cnst3);
    const double C16224 = t[195];
    const double C28429 = t[209];
    const double cnst624 = t[78];
    const double cnst5461 =
        ((((cnst624 - ((C16224 * C28353) * cnst3)) + C28344) - C28429) * p) *
        cnst3;
    const double C4104 = ((cnst5453 + (C14210 * cnst2)) + C28242) - cnst5461;
    const double zAB = t[2];
    const double C2076 = C4104 + (zAB * C3768);
    const double C2581 = t[1067];
    const double yAB = t[9];
    const double C1008 = C2076 + (yAB * C2581);
    const double C28171 = t[23];
    const double C29169 = t[277];
    const double C36016 = t[25];
    const double C36138 = t[281];
    const double cnst1390 = t[193];
    const double cnst4 = t[6];
    const double C29645 =
        (3 * cnst1390) - (((C29169 * C28171) * cnst4) + (C36016 * C36138));
    const double C28993 = t[8];
    const double cnst50 = t[18];
    const double C36112 = (C29645 * C28993) * cnst50;
    const double C14023 = t[279];
    const double C36111 = t[278];
    const double cnst1333 = t[180];
    const double C14005 =
        (3 * cnst1333) - (((C14023 * C28171) * cnst4) + (C36016 * C36111));
    const double C28166 = t[7];
    const double C36011 = t[10];
    const double C36222 = t[910];
    const double C16836 =
        (C36222 - ((C14005 * C28166) * cnst4)) - (C36011 * C36112);
    const double C28433 = (C16836 * p) * cnst3;
    const double C28354 = t[24];
    const double cnst2980 = t[505];
    const double C13849 = ((3 * C28215) - (C28354 * cnst2980)) - C28433;
    const double C28379 = (C13849 * p) * cnst3;
    const double C28191 = t[179];
    const double cnst2981 = t[507];
    const double C3784 = ((C28191 - (C28354 * cnst2981)) + C28215) - C28379;
    const double C30215 = t[181];
    const double C30459 = t[280];
    const double C30902 = t[288];
    const double C36092 = t[42];
    const double cnst1402 = t[194];
    const double cnst151 = t[30];
    const double C30474 =
        ((3 * (C30215 - cnst1402)) * cnst151) -
        (((C30459 * C28171) * cnst4) + ((C30902 * C36092) * cnst50));
    const double C28176 = t[14];
    const double C36094 = t[67];
    const double C29914 =
        -(((C29645 * C28176) * cnst4) + ((C30474 * C36094) * cnst50));
    const double C29828 = t[909];
    const double C30470 = t[920];
    const double C36008 = t[17];
    const double C38084 = t[77];
    const double cnst29 = t[11];
    const double C36120 =
        (-(((C29828 * C28176) * cnst4) + ((C30470 * C38084) * cnst29))) *
        C36008;
    const double cnst63 = t[20];
    const double C36225 = C36120 * cnst63;
    const double C36019 = t[16];
    const double C17068 = -(((C14005 * C28176) * cnst4) + (C36019 * C36112));
    const double C36088 = t[26];
    const double C28336 = ((C36225 - ((C17068 * C28166) * cnst4)) -
                           ((C29914 * C36088) * cnst50)) *
                          p;
    const double C16935 = t[283];
    const double C28396 =
        ((((3 * C28242) - ((C16935 * C28354) * cnst3)) - (C28336 * cnst3)) *
         p) *
        cnst3;
    const double C14308 = t[316];
    const double C28213 = t[191];
    const double C4112 =
        ((C28213 - ((C14308 * C28354) * cnst3)) + C28242) - C28396;
    const double C2084 = C4112 + (zAB * C3784);
    const double C2590 = t[1055];
    const double C1015 = C2084 + (yAB * C2590);
    const double cnst4109 = t[803];
    gx[9] += (cnst4109 * C1008) - (cnst4109 * C1015);
    const double C37155 = t[187];
    const double cnst5530 =
        (((-(((C17185 * C28353) + C37155) * cnst3)) * de) * cnst3) -
        ((C14210 * C28353) * cnst3);
    const double C3961 = (cnst5530 + C28231) - ((C14212 * p) * cnst3);
    const double C5113 = t[843];
    const double C3103 = C3961 + (yAB * C5113);
    const double C4758 = t[829];
    const double C2814 = C4104 + (yAB * C4758);
    const double xAB = t[1];
    const double C1428 = C2814 + (xAB * C3103);
    const double C28333 = C17068 * p;
    const double cnst2092 = t[300];
    const double C14246 =
        ((3 * C28231) - (C28354 * cnst2092)) - (C28333 * cnst3);
    const double C14245 = t[314];
    const double cnst2102 = t[305];
    const double C3977 = ((cnst2102 - ((C14245 * C28354) * cnst3)) + C28231) -
                         ((C14246 * p) * cnst3);
    const double C5128 = t[847];
    const double C3112 = C3977 + (yAB * C5128);
    const double C4773 = t[839];
    const double C2823 = C4112 + (yAB * C4773);
    const double C1435 = C2823 + (xAB * C3112);
    gx[29] += (cnst4109 * C1428) - (cnst4109 * C1435);
    const double C15793 = t[51];
    const double C37134 = t[1063];
    const double cnst5556 =
        ((-(((C15793 * C28354) + C37134) * cnst3)) * de) * cnst3;
    const double C12884 = t[149];
    const double C28280 = t[1064];
    const double C12932 = -(((C12884 * C28354) + C28280) * cnst3);
    const double cnst5564 = C12932 * cnst2;
    const double C12948 = t[1056];
    const double C13044 = t[1052];
    const double C36012 = t[29];
    const double C3390 =
        ((cnst5556 - ((C12948 * C28353) * cnst3)) + (C13044 * cnst3)) -
        (C36012 * cnst5564);
    const double C3577 = t[218];
    const double C1696 = C3577 + (zAB * C3390);
    const double C1842 = t[212];
    const double C273 = C1842 + (yAB * C1696);
    const double C16818 = t[31];
    const double C37192 = t[816];
    const double cnst686 = t[88];
    const double cnst5574 =
        (((cnst686 - ((C16818 * C28354) * cnst3)) - (C36012 * C37192)) * de) *
        cnst3;
    const double C13865 = t[501];
    const double C28382 = t[1053];
    const double C3824 = (cnst5574 - ((C13865 * C28353) * cnst3)) - C28382;
    const double C4009 = t[317];
    const double C2002 = C4009 + (zAB * C3824);
    const double C16975 = t[904];
    const double C17005 = t[312];
    const double C37188 = t[258];
    const double cnst5586 = (((3 * C37188) - ((C17005 * C28354) * cnst3)) -
                             ((C16975 * p) * cnst3)) *
                            de;
    const double cnst5587 = cnst5586 * cnst3;
    const double C28224 = C14005 * cnst2;
    const double C28216 = t[176];
    const double C13866 =
        ((3 * C28216) - ((C14023 * C28354) * cnst3)) - (C36012 * C28224);
    const double C3913 = (cnst5587 - ((C13866 * C28353) * cnst3)) - C28379;
    const double C22575 =
        -(((C16975 * C28176) * cnst4) + ((C29828 * C38084) * cnst29));
    const double C37158 = C22575 * p;
    const double C17474 = t[313];
    const double cnst5607 =
        (((3 * cnst5442) - ((C17474 * C28354) * cnst3)) - (C37158 * cnst3)) *
        de;
    const double cnst5608 = cnst5607 * cnst3;
    const double C4176 = (cnst5608 - ((C14246 * C28353) * cnst3)) - C28396;
    const double C525 = (C4176 + (zAB * C3913)) + (yAB * C2002);
    gx[105] += (cnst4109 * C273) - (cnst4109 * C525);
    const double C3744 = t[211];
    const double C4803 = t[197];
    const double C5158 = t[306];
    const double C1323 =
        (C3744 + (xAB * C4803)) + (xAB * (C4803 + (xAB * C5158)));
    const double C3130 = t[516];
    const double C1365 = (C4176 + (yAB * C4009)) + (yAB * C3130);
    gx[45] += (cnst4109 * C1323) - (cnst4109 * C1365);
    const double C1714 = t[1047];
    const double C1858 = t[489];
    const double C287 = C1858 + (yAB * C1714);
    const double C28358 = t[15];
    const double C14069 = -(((C14005 * C28358) + C28333) * cnst3);
    const double C13988 = t[814];
    const double C28221 = t[491];
    const double C3945 =
        ((3 * C28221) - ((C13988 * C28354) * cnst3)) - ((C14069 * p) * cnst3);
    const double C36309 = (C14005 - C36112) * cnst151;
    const double C28334 = (C36309 - (((C17068 * C28176) * cnst4) +
                                     ((C29914 * C36094) * cnst50))) *
                          p;
    const double C28436 = C28334 * cnst3;
    const double C28385 =
        (((C28224 - ((C17068 * C28358) * cnst3)) - C28436) * p) * cnst3;
    const double C14085 = t[301];
    const double cnst2915 = t[493];
    const double C4192 =
        ((3 * cnst2915) - ((C14085 * C28354) * cnst3)) - C28385;
    const double C2020 = t[1044];
    const double C539 = (C4192 + (zAB * C3945)) + (yAB * C2020);
    gx[106] += (cnst4109 * C287) - (cnst4109 * C539);
    const double C3760 = t[488];
    const double C4833 = t[275];
    const double C5188 = t[298];
    const double C1337 =
        (C3760 + (xAB * C4833)) + (xAB * (C4833 + (xAB * C5188)));
    const double C3148 = t[304];
    const double C4041 = t[303];
    const double C1379 = (C4192 + (yAB * C4041)) + (yAB * C3148);
    gx[46] += (cnst4109 * C1337) - (cnst4109 * C1379);
    const double C14193 = t[270];
    const double C17155 = t[241];
    const double C28434 = t[272];
    const double C37160 = t[242];
    const double cnst3728 = t[693];
    const double cnst5665 =
        (((-(((C17155 * C28353) + C37160) * cnst3)) * de) * cnst3) -
        ((((cnst3728 - ((C14193 * C28353) * cnst3)) - C28434) * C28353) *
         cnst3);
    const double C16892 = t[271];
    const double C28230 = t[295];
    const double C28415 = t[486];
    const double cnst3682 = t[678];
    const double cnst5672 =
        ((((cnst3682 - ((C16892 * C28353) * cnst3)) + C28230) - C28415) * p) *
        cnst3;
    const double C3960 = (cnst5665 + C28230) - cnst5672;
    const double C1974 = C3960 + (zAB * C3961);
    const double C3156 = t[845];
    const double C1512 = C1974 + (yAB * C3156);
    const double C28438 = 3 * C28230;
    const double C14228 = t[319];
    const double C17098 = t[291];
    const double cnst2114 = t[308];
    const double C3976 =
        ((cnst2114 - ((C14228 * C28354) * cnst3)) + C28230) -
        ((((C28438 - ((C17098 * C28354) * cnst3)) - C28436) * p) * cnst3);
    const double C1983 = C3976 + (zAB * C3977);
    const double C3164 = t[849];
    const double C1519 = C1983 + (yAB * C3164);
    gx[34] += (cnst4109 * C1512) - (cnst4109 * C1519);
    const double C19030 = t[641];
    const double C28499 = t[1132];
    const double C7586 = -(((C19030 * C28353) + C28499) * cnst3);
    const double C7771 = t[659];
    const double C5764 = C7771 + (zAB * C7586);
    const double C5862 = t[658];
    const double C485 = C5862 + (xAB * C5764);
    const double C18096 = t[323];
    const double C28677 = t[1116];
    const double cnst399 = t[52];
    const double C18143 = (cnst399 - ((C18096 * C28354) * cnst3)) - C28677;
    const double C18080 = t[341];
    const double C28675 = t[1118];
    const double cnst4578 = t[927];
    const double C18127 = (cnst4578 - ((C18080 * C28354) * cnst3)) - C28675;
    const double cnst5702 = C18127 * cnst2;
    const double C18236 = t[1131];
    const double C7152 =
        ((C18236 * cnst3) - ((C18143 * C28353) * cnst3)) - (C36012 * cnst5702);
    const double C7339 = t[353];
    const double C5458 = C7339 + (zAB * C7152);
    const double cnst5706 = C18143 * cnst2;
    const double C15762 = t[337];
    const double C38079 = t[339];
    const double cnst443 = t[59];
    const double C15746 = ((3 * (C15793 - cnst443)) * cnst151) -
                          (((C15762 * C28166) * cnst4) + (C36011 * C38079));
    const double cnst5719 = (C15746 * de) * cnst3;
    const double C36158 = t[343];
    const double cnst2197 = t[325];
    const double C18063 = ((3 * (C18096 - cnst2197)) * cnst151) -
                          (((C18080 * C28166) * cnst4) + (C36011 * C36158));
    const double C31373 = t[324];
    const double C31374 = t[342];
    const double C36168 = t[347];
    const double cnst2216 = t[327];
    const double C31793 = ((3 * (C31373 - cnst2216)) * cnst151) -
                          (((C31374 * C28166) * cnst4) + (C36011 * C36168));
    const double C36159 = (C31793 * C28993) * cnst50;
    const double C28991 = t[338];
    const double C29010 = t[56];
    const double C38088 = t[350];
    const double cnst590 = t[74];
    const double C29427 = ((3 * (C29010 - cnst590)) * cnst151) -
                          (((C28991 * C28166) * cnst4) + (C36011 * C38088));
    const double C36209 = (C29427 * C36008) * cnst63;
    const double C20927 =
        (C36209 - ((C18063 * C28171) * cnst4)) - (C36016 * C36159);
    const double C28673 = (C20927 * p) * cnst3;
    const double C18111 = (cnst5719 - ((C18063 * C28354) * cnst3)) - C28673;
    const double C7144 =
        ((3 * cnst5706) - ((C18127 * C28353) * cnst3)) - ((C18111 * p) * cnst3);
    const double C16688 =
        -(((C15746 * C28176) * cnst4) + ((C29427 * C38084) * cnst29));
    const double cnst5761 = (C16688 * de) * cnst3;
    const double C21014 = -(((C18063 * C28176) * cnst4) + (C36019 * C36159));
    const double C32525 = t[326];
    const double C32721 = t[346];
    const double C33208 = t[358];
    const double cnst2332 = t[345];
    const double C32735 =
        ((3 * (C32525 - cnst2332)) * cnst151) -
        (((C32721 * C28166) * cnst4) + ((C33208 * C36088) * cnst50));
    const double C31897 =
        -(((C31793 * C28176) * cnst4) + ((C32735 * C36094) * cnst50));
    const double C30159 = t[62];
    const double C30373 = t[349];
    const double C30870 = t[360];
    const double C38078 = t[35];
    const double cnst2346 = t[348];
    const double C30388 =
        ((3 * (C30159 - cnst2346)) * cnst151) -
        (((C30373 * C28166) * cnst4) + ((C30870 * C38078) * cnst29));
    const double C36160 =
        (-(((C29427 * C28176) * cnst4) + ((C30388 * C38084) * cnst29))) *
        C36008;
    const double C36265 = C36160 * cnst63;
    const double C28573 = ((C36265 - ((C21014 * C28171) * cnst4)) -
                           ((C31897 * C36092) * cnst50)) *
                          p;
    const double C28700 = C28573 * cnst3;
    const double C18643 = t[352];
    const double cnst2226 = t[330];
    const double C7458 =
        ((3 * cnst2226) - ((C18643 * C28353) * cnst3)) -
        ((((cnst5761 - ((C21014 * C28354) * cnst3)) - C28700) * p) * cnst3);
    const double C233 = (C7458 + (zAB * C7144)) + (xAB * C5458);
    gy[115] += (cnst4109 * C233) - (cnst4109 * C485);
    const double C6603 = t[661];
    const double C6604 = t[595];
    const double C1115 = C6603 + (yAB * C6604);
    const double C8662 = t[331];
    const double C1073 =
        (C7458 + (xAB * C7339)) + (xAB * (C7339 + (xAB * C8662)));
    gy[95] += (cnst4109 * C1073) - (cnst4109 * C1115);
    const double C28464 = t[367];
    const double C28642 = t[648];
    const double cnst1424 = t[199];
    const double cnst3323 = t[582];
    const double C7211 =
        (((cnst1424 - (C28354 * cnst3323)) + cnst5706) + C28464) - C28642;
    const double C18895 = t[328];
    const double C28490 = C18895 * cnst2;
    const double C18581 = t[571];
    const double C28657 = t[657];
    const double cnst1446 = t[207];
    const double C7490 =
        (((cnst1446 - ((C18581 * C28354) * cnst3)) + cnst2226) + C28490) -
        C28657;
    const double C5588 = C7490 + (zAB * C7211);
    const double C6352 = t[1134];
    const double C975 = C5588 + (xAB * C6352);
    const double cnst3328 = t[586];
    const double C18361 = ((3 * C28464) - (C28353 * cnst3328)) - C28673;
    const double C18359 = t[1119];
    const double cnst5209 = t[1117];
    const double C7195 = ((cnst5209 - ((C18359 * C28353) * cnst3)) + C28464) -
                         ((C18361 * p) * cnst3);
    const double C18894 = t[885];
    const double C21174 = t[351];
    const double cnst4424 = t[884];
    const double C7482 =
        ((cnst4424 - ((C18894 * C28353) * cnst3)) + C28490) -
        (((((3 * C28490) - ((C21174 * C28353) * cnst3)) - C28700) * p) * cnst3);
    const double C5580 = C7482 + (zAB * C7195);
    const double C6343 = t[1121];
    const double C968 = C5580 + (xAB * C6343);
    gy[19] += (cnst4109 * C968) - (cnst4109 * C975);
    const double C8535 = t[870];
    const double C8632 = t[866];
    const double C6586 = C8535 + (yAB * C8632);
    const double C18580 = t[329];
    const double C28477 = t[570];
    const double C28650 = t[572];
    const double cnst1495 = t[216];
    const double C7307 =
        ((cnst1495 - ((C18580 * C28354) * cnst3)) + C28477) - C28650;
    const double C1185 = (C7490 + (yAB * C7307)) + (xAB * C6586);
    const double C8520 = t[886];
    const double C8617 = t[877];
    const double C6577 = C8520 + (yAB * C8617);
    const double C28563 = C21014 * p;
    const double cnst2312 = t[344];
    const double C18549 =
        ((3 * C28477) - (C28353 * cnst2312)) - (C28563 * cnst3);
    const double C18547 = t[876];
    const double cnst4392 = t[875];
    const double C7291 = ((cnst4392 - ((C18547 * C28353) * cnst3)) + C28477) -
                         ((C18549 * p) * cnst3);
    const double C1178 = (C7482 + (yAB * C7291)) + (xAB * C6577);
    gy[79] += (cnst4109 * C1178) - (cnst4109 * C1185);
    const double C5773 = t[1111];
    const double C5870 = t[567];
    const double C492 = C5870 + (xAB * C5773);
    const double C18159 = -(((C18063 * C28358) + C28563) * cnst3);
    const double C18175 = t[859];
    const double C28474 = t[557];
    const double C7161 =
        ((3 * C28474) - ((C18175 * C28353) * cnst3)) - ((C18159 * p) * cnst3);
    const double C28451 = C18063 * cnst2;
    const double C36334 = (C18063 - C36159) * cnst151;
    const double C28564 = (C36334 - (((C21014 * C28176) * cnst4) +
                                     ((C31897 * C36094) * cnst50))) *
                          p;
    const double C28679 = C28564 * cnst3;
    const double C28635 =
        (((C28451 - ((C21014 * C28358) * cnst3)) - C28679) * p) * cnst3;
    const double C18176 = t[383];
    const double cnst3205 = t[560];
    const double C7466 =
        ((3 * cnst3205) - ((C18176 * C28353) * cnst3)) - C28635;
    const double C5467 = t[1108];
    const double C240 = (C7466 + (zAB * C7161)) + (xAB * C5467);
    gy[118] += (cnst4109 * C240) - (cnst4109 * C492);
    const double C6612 = t[568];
    const double C6613 = t[381];
    const double C1122 = C6612 + (yAB * C6613);
    const double C7355 = t[385];
    const double C8677 = t[380];
    const double C1080 =
        (C7466 + (xAB * C7355)) + (xAB * (C7355 + (xAB * C8677)));
    gy[98] += (cnst4109 * C1080) - (cnst4109 * C1122);
    const double C18564 = t[334];
    const double C28476 = t[377];
    const double C28649 = t[575];
    const double cnst3822 = t[722];
    const double C7306 =
        ((cnst3822 - ((C18564 * C28354) * cnst3)) + C28476) - C28649;
    const double C5439 = C7306 + (zAB * C7307);
    const double C6638 = t[868];
    const double C1227 = C5439 + (xAB * C6638);
    const double C28689 = 3 * C28476;
    const double C18529 = t[880];
    const double C21058 = t[356];
    const double cnst4408 = t[879];
    const double C7290 =
        ((cnst4408 - ((C18529 * C28353) * cnst3)) + C28476) -
        ((((C28689 - ((C21058 * C28353) * cnst3)) - C28679) * p) * cnst3);
    const double C5430 = C7290 + (zAB * C7291);
    const double C6630 = t[882];
    const double C1220 = C5430 + (xAB * C6630);
    gy[94] += (cnst4109 * C1220) - (cnst4109 * C1227);
    const double C23252 = t[57];
    const double C23341 = t[21];
    const double C28757 = t[930];
    const double C10931 =
        ((C23341 * cnst3) - ((C23252 * C28353) * cnst3)) - (C36012 * C28757);
    const double C11021 = t[397];
    const double C9175 = C11021 + (yAB * C10931);
    const double C23141 = t[388];
    const double C23157 = t[53];
    const double C36181 = t[390];
    const double cnst424 = t[55];
    const double C23124 = ((3 * (C23157 - cnst424)) * cnst151) -
                          (((C23141 * C28166) * cnst4) + (C36011 * C36181));
    const double C33702 = t[54];
    const double C33703 = t[389];
    const double C36188 = t[394];
    const double cnst466 = t[61];
    const double C34121 = ((3 * (C33702 - cnst466)) * cnst151) -
                          (((C33703 * C28166) * cnst4) + (C36011 * C36188));
    const double C36182 = (C34121 * C28993) * cnst50;
    const double C26075 =
        (C36209 - ((C23124 * C28176) * cnst4)) - (C36019 * C36182);
    const double C28937 = (C26075 * p) * cnst3;
    const double C23220 = (cnst5719 - ((C23124 * C28358) * cnst3)) - C28937;
    const double C23236 = t[928];
    const double C28744 = t[58];
    const double C10923 =
        ((3 * C28744) - ((C23236 * C28353) * cnst3)) - ((C23220 * p) * cnst3);
    const double C23386 = t[64];
    const double cnst5951 = C23386 * cnst2;
    const double C38082 = t[73];
    const double C16659 =
        -(((C15746 * C28171) * cnst4) + ((C29427 * C38082) * cnst29));
    const double cnst5962 = (C16659 * de) * cnst3;
    const double C25988 = -(((C23124 * C28171) * cnst4) + (C36016 * C36182));
    const double C34849 = t[60];
    const double C35043 = t[393];
    const double C35529 = t[403];
    const double cnst2520 = t[392];
    const double C35057 =
        ((3 * (C34849 - cnst2520)) * cnst151) -
        (((C35043 * C28166) * cnst4) + ((C35529 * C36088) * cnst50));
    const double C36237 = (C30388 * C36008) * cnst63;
    const double C34223 =
        (C36237 - ((C34121 * C28176) * cnst4)) - ((C35057 * C36094) * cnst50);
    const double C28843 =
        (-(((C26075 * C28171) * cnst4) + ((C34223 * C36092) * cnst50))) * p;
    const double C28944 = C28843 * cnst3;
    const double C28730 =
        ((cnst5962 - ((C25988 * C28358) * cnst3)) - C28944) * p;
    const double C23371 = t[396];
    const double C11180 =
        ((3 * cnst5951) - ((C23371 * C28353) * cnst3)) - (C28730 * cnst3);
    const double C200 = (C11180 + (yAB * C10923)) + (xAB * C9175);
    const double C24123 = t[95];
    const double C28771 = t[33];
    const double C11364 = -(((C24123 * C28353) + C28771) * cnst3);
    const double C24211 = t[901];
    const double C28772 = t[603];
    const double C11453 = -(((C24211 * C28353) + C28772) * cnst3);
    const double C9481 = C11453 + (yAB * C11364);
    const double C11356 = t[98];
    const double C24195 = t[602];
    const double C28790 = t[902];
    const double C28914 = t[794];
    const double C9584 =
        ((C28790 - ((C24195 * C28353) * cnst3)) - C28914) + (yAB * C11356);
    const double C452 = C9584 + (xAB * C9481);
    gz[103] += (cnst4109 * C200) - (cnst4109 * C452);
    const double C12217 = t[91];
    const double C830 =
        (C11180 + (xAB * C11021)) + (xAB * (C11021 + (xAB * C12217)));
    const double C10088 = t[386];
    const double C872 = C9584 + (yAB * C10088);
    gz[23] += (cnst4109 * C830) - (cnst4109 * C872);
    const double C28827 = C25988 * p;
    const double C28734 = t[72];
    const double cnst2502 = t[391];
    const double C23422 =
        ((3 * C28734) - (C28353 * cnst2502)) - (C28827 * cnst3);
    const double C23420 = t[951];
    const double cnst4637 = t[949];
    const double C10957 = ((cnst4637 - ((C23420 * C28353) * cnst3)) + C28734) -
                          ((C23422 * p) * cnst3);
    const double C23956 = t[63];
    const double C28760 = C23956 * cnst2;
    const double C23955 = t[955];
    const double C26235 = t[395];
    const double cnst4653 = t[954];
    const double C11244 =
        ((cnst4653 - ((C23955 * C28353) * cnst3)) + C28760) -
        (((((3 * C28760) - ((C26235 * C28353) * cnst3)) - C28944) * p) * cnst3);
    const double C9342 = C11244 + (zAB * C10957);
    const double C10105 = t[957];
    const double C970 = C9342 + (xAB * C10105);
    const double C28831 = t[948];
    const double C23204 = -(((C23157 * C28354) + C28831) * cnst3);
    const double cnst6036 = C23204 * cnst2;
    const double C28909 = t[785];
    const double cnst2619 = t[408];
    const double C10973 = ((cnst6036 - (C28354 * cnst2619)) + C28734) - C28909;
    const double C23642 = t[118];
    const double C28923 = t[798];
    const double cnst745 = t[109];
    const double C11252 =
        ((cnst745 - ((C23642 * C28354) * cnst3)) + C28760) - C28923;
    const double C9350 = C11252 + (zAB * C10973);
    const double C10114 = t[939];
    const double C977 = C9350 + (xAB * C10114);
    gz[19] += (cnst4109 * C970) - (cnst4109 * C977);
    const double C12282 = t[956];
    const double C12379 = t[1015];
    const double C10339 = C12282 + (yAB * C12379);
    const double C28747 = t[117];
    const double cnst3534 = t[637];
    const double C23610 = ((3 * C28747) - (C28353 * cnst3534)) - C28937;
    const double C23608 = t[1014];
    const double cnst4843 = t[1013];
    const double C11053 = ((cnst4843 - ((C23608 * C28353) * cnst3)) + C28747) -
                          ((C23610 * p) * cnst3);
    const double C1180 = (C11244 + (yAB * C11053)) + (xAB * C10339);
    const double C12297 = t[938];
    const double C12394 = t[1006];
    const double C10348 = C12297 + (yAB * C12394);
    const double C23641 = t[108];
    const double C28917 = t[119];
    const double C11069 = (C28747 - ((C23641 * C28354) * cnst3)) - C28917;
    const double C1187 = (C11252 + (yAB * C11069)) + (xAB * C10348);
    gz[79] += (cnst4109 * C1180) - (cnst4109 * C1187);
    const double C24092 = t[778];
    const double C28769 = t[935];
    const double C11348 = -(((C24092 * C28353) + C28769) * cnst3);
    const double C24226 = t[906];
    const double C28773 = C24226 * cnst2;
    const double C24243 = t[597];
    const double C28765 = t[99];
    const double C24093 =
        ((3 * C28765) - ((C24243 * C28354) * cnst3)) - (C36012 * C28773);
    const double C28766 = t[942];
    const double C11437 = -(((C24093 * C28353) + C28766) * cnst3);
    const double C9472 = C11437 + (yAB * C11348);
    const double cnst6080 = C24093 * cnst2;
    const double C28733 = t[76];
    const double C28947 = 3 * C28733;
    const double C36184 = t[908];
    const double C36353 = (C24226 - C36184) * cnst151;
    const double C34330 = t[907];
    const double C35150 = t[919];
    const double cnst6092 =
        (-(((C34330 * C28166) * cnst4) + ((C35150 * C36088) * cnst50))) *
        C36088;
    const double C26979 = t[918];
    const double C28949 =
        ((C36353 - (((C26979 * C28166) * cnst4) + (cnst6092 * cnst50))) * p) *
        cnst3;
    const double C26349 = t[782];
    const double C28908 =
        (((C28947 - ((C26349 * C28354) * cnst3)) - C28949) * p) * cnst3;
    const double C11340 = t[786];
    const double C24076 = t[941];
    const double C9576 =
        ((cnst6080 - ((C24076 * C28353) * cnst3)) - C28908) + (yAB * C11340);
    const double C445 = C9576 + (xAB * C9472);
    const double C28829 = t[950];
    const double C23188 = -(((C23141 * C28354) + C28829) * cnst3);
    const double cnst6105 = C23188 * cnst2;
    const double C23297 = t[934];
    const double C10914 =
        ((C23297 * cnst3) - ((C23204 * C28353) * cnst3)) - (C36012 * cnst6105);
    const double C11005 = t[415];
    const double C9166 = C11005 + (yAB * C10914);
    const double C23172 = -(((C23124 * C28354) + C28827) * cnst3);
    const double C10906 =
        ((3 * cnst6036) - ((C23188 * C28353) * cnst3)) - ((C23172 * p) * cnst3);
    const double C28721 = C23124 * cnst2;
    const double C36350 = (C23124 - C36182) * cnst151;
    const double cnst6131 =
        (-(((C34121 * C28171) * cnst4) + ((C35057 * C36092) * cnst50))) *
        C36092;
    const double C28934 =
        ((C36350 - (((C25988 * C28171) * cnst4) + (cnst6131 * cnst50))) * p) *
        cnst3;
    const double C28902 =
        (((C28721 - ((C25988 * C28354) * cnst3)) - C28934) * p) * cnst3;
    const double C23189 = t[413];
    const double C11172 =
        ((1.5 * cnst2619) - ((C23189 * C28353) * cnst3)) - C28902;
    const double C193 = (C11172 + (yAB * C10906)) + (xAB * C9166);
    gz[100] += (cnst4109 * C193) - (cnst4109 * C445);
    const double C10080 = t[787];
    const double C865 = C9576 + (yAB * C10080);
    const double C12202 = t[410];
    const double C823 =
        (C11172 + (xAB * C11005)) + (xAB * (C11005 + (xAB * C12202)));
    gz[20] += (cnst4109 * C823) - (cnst4109 * C865);
    const double C11308 = t[943];
    const double C12172 = t[936];
    const double C10064 = C11308 + (yAB * C12172);
    const double C23437 = t[784];
    const double C10972 =
        ((cnst2619 - ((C23437 * C28354) * cnst3)) + C28733) - C28908;
    const double C9147 = C10972 + (yAB * C10973);
    const double C935 = C9147 + (xAB * C10064);
    const double C11292 = t[961];
    const double C12157 = t[952];
    const double C10056 = C11292 + (yAB * C12157);
    const double C23402 = t[960];
    const double C26032 = t[401];
    const double cnst4668 = t[959];
    const double C10956 =
        ((cnst4668 - ((C23402 * C28353) * cnst3)) + C28733) -
        ((((C28947 - ((C26032 * C28353) * cnst3)) - C28934) * p) * cnst3);
    const double C9138 = C10956 + (yAB * C10957);
    const double C928 = C9138 + (xAB * C10056);
    gz[4] += (cnst4109 * C928) - (cnst4109 * C935);
    const double C4633 = t[1066];
    const double C2532 = C3768 + (yAB * C4633);
    const double C16130 = t[398];
    const double C37178 = (C16130 * p) * cnst3;
    const double C16100 = t[66];
    const double cnst170 = t[32];
    const double cnst6174 =
        ((((cnst170 - ((C16100 * C28353) * cnst3)) - C37178) * de) * cnst3) -
        ((C13152 * C28353) * cnst3);
    const double C28184 = t[182];
    const double C28412 = 3 * C28184;
    const double C29431 = t[1070];
    const double C30392 = t[1077];
    const double cnst6186 =
        (-(((C29431 * C28171) * cnst4) + ((C30392 * C36092) * cnst50))) *
        C36092;
    const double C15827 = t[1072];
    const double C36306 = t[1094];
    const double C28406 =
        ((C36306 - (((C15827 * C28171) * cnst4) + (cnst6186 * cnst50))) * p) *
        cnst3;
    const double C15871 = t[201];
    const double cnst2551 = t[399];
    const double cnst6192 =
        ((((cnst2551 - ((C15871 * C28353) * cnst3)) + C28412) - C28406) * p) *
        cnst3;
    const double cnst5427 = t[1176];
    const double C3432 = ((cnst6174 + cnst5427) + C28184) - cnst6192;
    const double C3433 = t[1075];
    const double C1614 = C3432 + (yAB * C3433);
    const double C924 = C1614 + (xAB * C2532);
    const double C4648 = t[1054];
    const double C2540 = C3784 + (yAB * C4648);
    const double C36240 = t[921];
    const double cnst6209 = ((C36240 - ((C29645 * C28166) * cnst4)) -
                             ((C30474 * C36088) * cnst50)) *
                            C36088;
    const double cnst6216 =
        (-(((C29828 * C28166) * cnst4) + ((C30470 * C38078) * cnst29))) *
        C36008;
    const double cnst6221 =
        ((cnst6216 * cnst63) - ((C16836 * C28166) * cnst4)) -
        (cnst6209 * cnst50);
    const double C28414 = ((cnst6221 + C36309) * p) * cnst3;
    const double C16194 = t[508];
    const double C28362 =
        (((C28412 - ((C16194 * C28354) * cnst3)) - C28414) * p) * cnst3;
    const double C13189 = t[510];
    const double cnst1356 = t[183];
    const double C3448 =
        ((cnst1356 - ((C13189 * C28354) * cnst3)) + C28184) - C28362;
    const double C3449 = t[1058];
    const double C1623 = C3448 + (yAB * C3449);
    const double C931 = C1623 + (xAB * C2540);
    gx[4] += (cnst4109 * C924) - (cnst4109 * C931);
    const double C3481 = t[204];
    const double C1642 = C3481 + (yAB * C3390);
    const double C37133 = t[1068];
    const double cnst6230 =
        ((-(((C15762 * C28354) + C37133) * cnst3)) * de) * cnst3;
    const double C12865 = t[1069];
    const double C28278 = t[1073];
    const double C12916 = -(((C12865 * C28354) + C28278) * cnst3);
    const double cnst4971 = t[1057];
    const double C3382 =
        ((cnst6230 - ((C12932 * C28353) * cnst3)) + (3 * cnst4971)) -
        ((C12916 * p) * cnst3);
    const double C16176 = t[387];
    const double C37185 = t[861];
    const double cnst6246 =
        (((C37185 - ((C16176 * C28354) * cnst3)) - C37178) * de) * cnst3;
    const double C28168 = t[1093];
    const double C28355 =
        (((C28168 - ((C15827 * C28354) * cnst3)) - C28406) * p) * cnst3;
    const double C12933 = t[202];
    const double C3648 =
        ((cnst6246 - ((C12933 * C28353) * cnst3)) + (1.5 * cnst1356)) - C28355;
    const double C189 = (C3648 + (yAB * C3382)) + (xAB * C1642);
    const double C1948 = C3913 + (yAB * C3824);
    const double cnst6258 = C13866 * cnst2;
    const double C16990 = t[916];
    const double C37157 = C16990 * p;
    const double C17020 = t[503];
    const double cnst1807 = t[240];
    const double cnst6264 =
        (((3 * cnst1807) - ((C17020 * C28354) * cnst3)) - (C37157 * cnst3)) *
        de;
    const double cnst6265 = cnst6264 * cnst3;
    const double C3816 = t[511];
    const double C2052 =
        (((cnst6265 - ((C13849 * C28353) * cnst3)) + cnst6258) - C28362) +
        (yAB * C3816);
    const double C441 = C2052 + (xAB * C1948);
    gx[100] += (cnst4109 * C189) - (cnst4109 * C441);
    const double C4678 = t[185];
    const double C819 =
        (C3648 + (xAB * C3481)) + (xAB * (C3481 + (xAB * C4678)));
    const double C2556 = t[982];
    const double C861 = C2052 + (yAB * C2556);
    gx[20] += (cnst4109 * C819) - (cnst4109 * C861);
    const double C17707 = t[427];
    const double C37195 = C17707 * cnst2;
    const double C17518 = t[137];
    const double cnst2163 = t[322];
    const double cnst6282 =
        (((cnst2163 - ((C17518 * C28358) * cnst3)) - (C36012 * C37195)) * de) *
        cnst3;
    const double cnst2689 = t[439];
    const double C28399 = p * cnst2689;
    const double C14735 = t[425];
    const double C4272 = (cnst6282 - ((C14735 * C28353) * cnst3)) - C28399;
    const double C38086 = t[429];
    const double C38118 = t[153];
    const double C17677 =
        (3 * C38118) - (((C17707 * C28176) * cnst4) + (C36019 * C38086));
    const double C37194 = t[307];
    const double cnst6298 = (((3 * C37194) - ((C17707 * C28358) * cnst3)) -
                             ((C17677 * p) * cnst3)) *
                            de;
    const double cnst6299 = cnst6298 * cnst3;
    const double C14951 = t[423];
    const double C36114 = t[434];
    const double C36303 = t[143];
    const double C14933 =
        (3 * C36303) - (((C14951 * C28176) * cnst4) + (C36019 * C36114));
    const double C28256 = C14933 * cnst2;
    const double C28246 = t[161];
    const double C14736 =
        ((3 * C28246) - ((C14951 * C28358) * cnst3)) - (C36012 * C28256);
    const double C29306 = t[433];
    const double C36141 = t[442];
    const double C36315 = t[142];
    const double C29775 =
        (3 * C36315) - (((C29306 * C28176) * cnst4) + (C36019 * C36141));
    const double C36115 = (C29775 * C28993) * cnst50;
    const double C29344 = t[428];
    const double C38092 = t[445];
    const double C38124 = t[154];
    const double C30050 =
        (3 * C38124) - (((C29344 * C28176) * cnst4) + (C36019 * C38092));
    const double C36227 = (C30050 * C36008) * cnst63;
    const double C17564 =
        (C36227 - ((C14933 * C28166) * cnst4)) - (C36011 * C36115);
    const double C28445 = (C17564 * p) * cnst3;
    const double C28245 = t[309];
    const double cnst2688 = t[437];
    const double C14719 = ((3 * C28245) - (C28358 * cnst2688)) - C28445;
    const double C28398 = (C14719 * p) * cnst3;
    const double C4451 = (cnst6299 - ((C14736 * C28353) * cnst3)) - C28398;
    const double C2317 = C4451 + (zAB * C4272);
    const double C22816 =
        -(((C17677 * C28171) * cnst4) + ((C30050 * C38082) * cnst29));
    const double C37172 = C22816 * p;
    const double C17954 = t[456];
    const double cnst4242 = t[831];
    const double cnst6342 =
        (((3 * cnst4242) - ((C17954 * C28358) * cnst3)) - (C37172 * cnst3)) *
        de;
    const double cnst6343 = cnst6342 * cnst3;
    const double C15304 = t[452];
    const double cnst6345 = C15304 * cnst3;
    const double C17665 = -(((C14933 * C28171) * cnst4) + (C36016 * C36115));
    const double C28351 = C17665 * p;
    const double C28254 = t[832];
    const double C14872 =
        ((3 * C28254) - (C28358 * cnst6345)) - (C28351 * cnst3);
    const double C30590 = t[441];
    const double C31012 = t[465];
    const double cnst2856 = t[484];
    const double C30605 = (3 * cnst2856) - (((C30590 * C28176) * cnst4) +
                                            ((C31012 * C36094) * cnst50));
    const double C29996 =
        -(((C29775 * C28171) * cnst4) + ((C30605 * C36092) * cnst50));
    const double C30586 = t[443];
    const double C31036 = t[466];
    const double cnst2869 = t[485];
    const double C30601 = (3 * cnst2869) - (((C30586 * C28176) * cnst4) +
                                            ((C31036 * C38084) * cnst29));
    const double C36124 =
        (-(((C30050 * C28171) * cnst4) + ((C30601 * C38082) * cnst29))) *
        C36008;
    const double C36229 = C36124 * cnst63;
    const double C28352 = ((C36229 - ((C17665 * C28166) * cnst4)) -
                           ((C29996 * C36088) * cnst50)) *
                          p;
    const double C17620 = t[460];
    const double C28260 = t[830];
    const double C28261 =
        (((3 * C28260) - ((C17620 * C28358) * cnst3)) - (C28352 * cnst3)) * p;
    const double C28402 = C28261 * cnst3;
    const double C4356 = t[478];
    const double C2462 =
        ((cnst6343 - ((C14872 * C28353) * cnst3)) - C28402) + (zAB * C4356);
    const double C280 = t[809];
    const double C532 = t[818];
    gx[58] += (3 * (C2462 + (yAB * C2317))) - ((1.5 * C532) + (1.5 * C280));
    const double C1330 = t[819];
    const double C1372 = t[820];
    const double C3188 = t[479];
    gx[38] += (3 * (C2462 + (zAB * C3188))) - ((1.5 * C1372) + (1.5 * C1330));
    const double C28204 = t[165];
    const double C28270 = t[264];
    const double C28272 = t[188];
    const double C4885 = ((C28270 - (C28358 * C28204)) + C28272) - C28399;
    const double C4232 = ((C28204 - (C28358 * cnst2689)) + C28245) - C28398;
    const double C2884 = C4232 + (zAB * C4885);
    const double C13301 = t[131];
    const double C28214 = t[140];
    const double C28271 = t[827];
    const double C28400 = t[477];
    const double C4788 =
        (((C13301 * cnst2) - (C28358 * C28214)) + C28271) - C28400;
    const double C14811 = t[463];
    const double C4498 =
        ((C28214 - ((C14811 * C28358) * cnst3)) + C28260) - C28402;
    const double C2598 = C4498 + (zAB * C4788);
    const double C1260 = t[835];
    const double C1267 = t[842];
    gx[82] += (3 * (C2598 + (yAB * C2884))) - ((1.5 * C1267) + (1.5 * C1260));
    const double C14354 = t[454];
    const double C28253 = C14354 * p;
    const double C28238 = t[293];
    const double C28269 = t[129];
    const double C28276 = t[828];
    const double C5143 =
        ((C28269 - (C28358 * C28238)) + C28276) - (C28253 * cnst3);
    const double C28255 = C14872 * p;
    const double cnst2833 = t[476];
    const double C4326 =
        ((C28238 - (C28358 * cnst2833)) + C28254) - (C28255 * cnst3);
    const double C3172 = C4326 + (zAB * C5143);
    const double C1470 = t[846];
    const double C1477 = t[850];
    gx[42] += (3 * (C2598 + (xAB * C3172))) - ((1.5 * C1477) + (1.5 * C1470));
    const double cnst3161 = t[550];
    const double C28668 = p * cnst3161;
    const double C19874 = t[546];
    const double C8050 = (cnst6282 - ((C19874 * C28354) * cnst3)) - C28668;
    const double C20080 = t[519];
    const double C36164 = t[521];
    const double C36333 = t[227];
    const double C20063 =
        (3 * C36333) - (((C20080 * C28176) * cnst4) + (C36019 * C36164));
    const double C28535 = C20063 * cnst2;
    const double C28525 = t[249];
    const double C19875 =
        ((3 * C28525) - ((C20080 * C28358) * cnst3)) - (C36012 * C28535);
    const double C31674 = t[520];
    const double C36172 = t[528];
    const double C36341 = t[228];
    const double C32133 =
        (3 * C36341) - (((C31674 * C28176) * cnst4) + (C36019 * C36172));
    const double C36165 = (C32133 * C28993) * cnst50;
    const double C22735 =
        (C36227 - ((C20063 * C28171) * cnst4)) - (C36016 * C36165);
    const double C28715 = (C22735 * p) * cnst3;
    const double C28533 = t[887];
    const double cnst3160 = t[548];
    const double C20006 = ((3 * C28533) - (C28358 * cnst3160)) - C28715;
    const double C28669 = (C20006 * p) * cnst3;
    const double C8229 = (cnst6299 - ((C19875 * C28354) * cnst3)) - C28669;
    const double C6088 = C8229 + (zAB * C8050);
    const double C17692 =
        -(((C17677 * C28166) * cnst4) + ((C30050 * C38078) * cnst29));
    const double C37171 = C17692 * p;
    const double C17722 = t[430];
    const double cnst2949 = t[498];
    const double cnst6473 =
        (((3 * cnst2949) - ((C17722 * C28358) * cnst3)) - (C37171 * cnst3)) *
        de;
    const double cnst6474 = cnst6473 * cnst3;
    const double C20334 = t[522];
    const double cnst6476 = C20334 * cnst3;
    const double C22636 = -(((C20063 * C28166) * cnst4) + (C36011 * C36165));
    const double C28628 = C22636 * p;
    const double C28524 = t[574];
    const double C19858 =
        ((3 * C28524) - (C28358 * cnst6476)) - (C28628 * cnst3);
    const double C32928 = t[527];
    const double C33344 = t[538];
    const double cnst3215 = t[562];
    const double C32955 = (3 * cnst3215) - (((C32928 * C28176) * cnst4) +
                                            ((C33344 * C36094) * cnst50));
    const double C36245 = (C30601 * C36008) * cnst63;
    const double C32350 =
        (C36245 - ((C32133 * C28171) * cnst4)) - ((C32955 * C36092) * cnst50);
    const double C28716 =
        ((-(((C22735 * C28166) * cnst4) + ((C32350 * C36088) * cnst50))) * p) *
        cnst3;
    const double C22692 = t[529];
    const double C28539 = t[871];
    const double C28540 =
        (((3 * C28539) - ((C22692 * C28358) * cnst3)) - C28716) * p;
    const double C28671 = C28540 * cnst3;
    const double C8042 = t[534];
    const double C6184 =
        ((cnst6474 - ((C19858 * C28354) * cnst3)) - C28671) + (zAB * C8042);
    const double C247 = t[863];
    const double C499 = t[855];
    gy[66] += (3 * (C6184 + (xAB * C6088))) - ((1.5 * C499) + (1.5 * C247));
    const double C1087 = t[865];
    const double C1129 = t[864];
    const double C6670 = t[535];
    gy[86] += (3 * (C6184 + (zAB * C6670))) - ((1.5 * C1129) + (1.5 * C1087));
    const double C18658 = t[524];
    const double C28530 = C18658 * p;
    const double C28483 = t[375];
    const double C28549 = t[219];
    const double C28551 = t[569];
    const double C8647 =
        ((C28549 - (C28358 * C28483)) + C28551) - (C28530 * cnst3);
    const double C28527 = C19858 * p;
    const double cnst3073 = t[525];
    const double C7994 =
        ((C28483 - (C28358 * cnst3073)) + C28524) - (C28527 * cnst3);
    const double C6646 = C7994 + (zAB * C8647);
    const double C18484 = t[220];
    const double C28493 = t[225];
    const double C28550 = t[869];
    const double C28667 = t[533];
    const double C8550 =
        (((C18484 * cnst2) - (C28358 * C28493)) + C28550) - C28667;
    const double C19946 = t[532];
    const double C8260 =
        ((C28493 - ((C19946 * C28358) * cnst3)) + C28539) - C28671;
    const double C6360 = C8260 + (zAB * C8550);
    const double C1262 = t[890];
    const double C1269 = t[874];
    gy[82] += (3 * (C6360 + (yAB * C6646))) - ((1.5 * C1269) + (1.5 * C1262));
    const double C28517 = t[253];
    const double C28548 = t[363];
    const double C28555 = t[883];
    const double C8905 = ((C28548 - (C28358 * C28517)) + C28555) - C28668;
    const double C8088 = ((C28517 - (C28358 * cnst3161)) + C28533) - C28669;
    const double C6934 = C8088 + (zAB * C8905);
    const double C1472 = t[899];
    const double C1479 = t[895];
    gy[42] += (3 * (C6360 + (xAB * C6934))) - ((1.5 * C1479) + (1.5 * C1472));
    const double C19182 = t[234];
    const double C28495 = t[254];
    const double C28503 = t[1162];
    const double cnst4482 = t[900];
    const double C19032 =
        ((cnst4482 - ((C19182 * C28354) * cnst3)) + (3 * C28495)) -
        (C36012 * C28503);
    const double C28496 = t[1142];
    const double C7675 = -(((C19032 * C28353) + C28496) * cnst3);
    const double C5710 = C7675 + (yAB * C7586);
    const double cnst6563 = C19032 * cnst2;
    const double C28463 = t[561];
    const double C28683 = 3 * C28463;
    const double C32006 = t[1137];
    const double C32828 = t[1144];
    const double cnst6576 =
        (-(((C32006 * C28166) * cnst4) + ((C32828 * C36088) * cnst50))) *
        C36088;
    const double C21918 = t[1139];
    const double C36337 = t[1163];
    const double C28685 =
        ((C36337 - (((C21918 * C28166) * cnst4) + (cnst6576 * cnst50))) * p) *
        cnst3;
    const double C21288 = t[645];
    const double cnst4076 = t[792];
    const double C28641 =
        ((((cnst4076 - ((C21288 * C28354) * cnst3)) + C28683) - C28685) * p) *
        cnst3;
    const double C19015 = t[1141];
    const double C7578 = t[649];
    const double C5814 =
        ((cnst6563 - ((C19015 * C28353) * cnst3)) - C28641) + (yAB * C7578);
    const double C443 = C5814 + (xAB * C5710);
    const double C7243 = t[590];
    const double C5404 = C7243 + (yAB * C7152);
    const double cnst6598 = ((C36237 - ((C31793 * C28171) * cnst4)) -
                             ((C32735 * C36092) * cnst50)) *
                            C36092;
    const double cnst6605 =
        (-(((C29427 * C28171) * cnst4) + ((C30388 * C38082) * cnst29))) *
        C36008;
    const double cnst6610 =
        ((cnst6605 * cnst63) - ((C20927 * C28171) * cnst4)) -
        (cnst6598 * cnst50);
    const double C28674 = ((cnst6610 + C36334) * p) * cnst3;
    const double C28632 =
        ((((cnst5962 - ((C20927 * C28354) * cnst3)) + C28451) - C28674) * p) *
        cnst3;
    const double C18128 = t[588];
    const double C7410 =
        ((1.5 * cnst3323) - ((C18128 * C28353) * cnst3)) - C28632;
    const double C191 = (C7410 + (yAB * C7144)) + (xAB * C5404);
    gy[100] += (cnst4109 * C191) - (cnst4109 * C443);
    const double C6318 = t[650];
    const double C863 = C5814 + (yAB * C6318);
    const double C8440 = t[584];
    const double C821 =
        (C7410 + (xAB * C7243)) + (xAB * (C7243 + (xAB * C8440)));
    gy[20] += (cnst4109 * C821) - (cnst4109 * C863);
    const double C7546 = t[1143];
    const double C8410 = t[1133];
    const double C6302 = C7546 + (yAB * C8410);
    const double C18376 = t[647];
    const double cnst4754 = t[984];
    const double C7210 =
        (((cnst4754 - ((C18376 * C28354) * cnst3)) + cnst3323) + C28463) -
        C28641;
    const double C5385 = C7210 + (yAB * C7211);
    const double C933 = C5385 + (xAB * C6302);
    const double C7530 = t[1125];
    const double C8395 = t[1120];
    const double C6294 = C7530 + (yAB * C8395);
    const double C18341 = t[1124];
    const double C20971 = t[587];
    const double cnst5225 = t[1123];
    const double C7194 =
        ((cnst5225 - ((C18341 * C28353) * cnst3)) + C28463) -
        ((((C28683 - ((C20971 * C28353) * cnst3)) - C28674) * p) * cnst3);
    const double C5376 = C7194 + (yAB * C7195);
    const double C926 = C5376 + (xAB * C6294);
    gy[4] += (cnst4109 * C926) - (cnst4109 * C933);
    const double C11101 = t[422];
    const double C9220 = C11101 + (zAB * C10914);
    const double C9366 = t[419];
    const double C277 = C9366 + (yAB * C9220);
    const double C11533 = t[800];
    const double C9526 = C11533 + (zAB * C11348);
    const double C24461 = t[966];
    const double C28792 = t[945];
    const double C11700 = -(((C24461 * C28353) + C28792) * cnst3);
    const double C529 = (C11700 + (zAB * C11437)) + (yAB * C9526);
    gz[105] += (cnst4109 * C277) - (cnst4109 * C529);
    const double C11268 = t[418];
    const double C12327 = t[120];
    const double C12682 = t[126];
    const double C1327 =
        (C11268 + (xAB * C12327)) + (xAB * (C12327 + (xAB * C12682)));
    const double C10654 = t[801];
    const double C1369 = (C11700 + (yAB * C11533)) + (yAB * C10654);
    gz[45] += (cnst4109 * C1327) - (cnst4109 * C1369);
    const double C10948 = t[925];
    const double C11133 = t[87];
    const double C9238 = C11133 + (zAB * C10948);
    const double C9382 = t[83];
    const double C291 = C9382 + (yAB * C9238);
    const double C11380 = t[903];
    const double C11565 = t[623];
    const double C9544 = C11565 + (zAB * C11380);
    const double cnst6668 = (C22575 * de) * cnst3;
    const double C27207 = t[911];
    const double C34594 = t[922];
    const double C27222 = ((C36225 - ((C27207 * C28176) * cnst4)) -
                           ((C34594 * C36094) * cnst50)) +
                          C36353;
    const double C28969 = (C27222 * p) * cnst3;
    const double C28927 =
        ((((cnst6668 - ((C27207 * C28358) * cnst3)) + C28773) - C28969) * p) *
        cnst3;
    const double C24306 = t[621];
    const double cnst720 = t[102];
    const double C11716 =
        ((3 * cnst720) - ((C24306 * C28354) * cnst3)) - C28927;
    const double C11469 = t[913];
    const double C543 = (C11716 + (zAB * C11469)) + (yAB * C9544);
    gz[106] += (cnst4109 * C291) - (cnst4109 * C543);
    const double C11284 = t[82];
    const double C12357 = t[49];
    const double C12712 = t[617];
    const double C1341 =
        (C11284 + (xAB * C12357)) + (xAB * (C12357 + (xAB * C12712)));
    const double C10672 = t[624];
    const double C1383 = (C11716 + (yAB * C11565)) + (yAB * C10672);
    gz[46] += (cnst4109 * C1341) - (cnst4109 * C1383);
    const double C24408 = t[43];
    const double C28779 = t[101];
    const double C28876 = t[46];
    const double cnst6694 =
        C28779 - (((-(((C24408 * C28353) + C28876) * cnst3)) * C28353) * cnst3);
    const double C27035 = t[45];
    const double C28951 = t[80];
    const double C11484 =
        cnst6694 -
        ((((C28779 - ((C27035 * C28353) * cnst3)) - C28951) * p) * cnst3);
    const double C11485 = t[972];
    const double C9498 = C11484 + (zAB * C11485);
    const double C10680 = t[1030];
    const double C1516 = C9498 + (yAB * C10680);
    const double C28973 = 3 * C28779;
    const double C24443 = t[1003];
    const double C27237 = t[609];
    const double cnst4886 = t[1025];
    const double C11500 =
        ((cnst4886 - ((C24443 * C28354) * cnst3)) + C28779) -
        ((((C28973 - ((C27237 * C28354) * cnst3)) - C28969) * p) * cnst3);
    const double C11501 = t[967];
    const double C9507 = C11500 + (zAB * C11501);
    const double C10688 = t[1027];
    const double C1523 = C9507 + (yAB * C10688);
    gz[34] += (cnst4109 * C1516) - (cnst4109 * C1523);
    const double C24565 = t[691];
    const double C28802 = C24565 * p;
    const double C24934 = t[688];
    const double C11812 = -(((C24934 * C28354) + C28802) * cnst3);
    const double C11895 = t[697];
    const double C9796 = C11895 + (yAB * C11812);
    const double C11804 = t[675];
    const double C12046 = t[685];
    const double C207 = t[931];
    const double C459 = t[924];
    gz[51] += (3 * ((C12046 + (yAB * C11804)) + (xAB * C9796))) -
              ((1.5 * C459) + (1.5 * C207));
    const double C10149 = t[686];
    const double C10150 = t[50];
    const double C837 = t[933];
    const double C879 = t[932];
    gz[11] += (3 * (C10149 + (zAB * C10150))) - ((1.5 * C879) + (1.5 * C837));
    const double C28742 = t[28];
    const double C28816 = t[34];
    const double C28817 = t[84];
    const double cnst836 = t[130];
    const double C12187 =
        ((cnst836 - (C28358 * C28742)) + C28816) - (C28817 * cnst3);
    const double C23545 = t[27];
    const double C28763 = t[36];
    const double C28801 = t[674];
    const double C28820 = t[937];
    const double cnst999 = t[138];
    const double C12312 =
        (((cnst999 - (C28358 * C28763)) + (C23545 * cnst2)) + C28820) -
        (C28801 * cnst3);
    const double C10123 = C12312 + (zAB * C12187);
    const double C28764 = t[37];
    const double C28925 = t[48];
    const double cnst1744 = t[232];
    const double cnst711 = t[97];
    const double C11324 = ((cnst1744 - (C28358 * cnst711)) + C28764) - C28925;
    const double C24108 = t[47];
    const double C28791 = t[944];
    const double C28933 = t[684];
    const double cnst1827 = t[243];
    const double cnst4525 = t[915];
    const double C11644 =
        (((cnst1827 - ((C24108 * C28358) * cnst3)) + cnst4525) + C28791) -
        C28933;
    const double C9616 = C11644 + (zAB * C11324);
    const double C1012 = t[964];
    const double C1019 = t[947];
    gz[7] += (3 * (C9616 + (yAB * C10123))) - ((1.5 * C1019) + (1.5 * C1012));
    const double C28787 = t[614];
    const double C28818 = t[89];
    const double C28825 = t[953];
    const double cnst1902 = t[252];
    const double C12667 =
        (((cnst1902 - (C28358 * C28787)) + C28818) + C28825) - (C28802 * cnst3);
    const double C28770 = t[96];
    const double C28780 = t[962];
    const double C28930 = t[696];
    const double cnst1917 = t[259];
    const double cnst3482 = t[615];
    const double C11517 =
        (((cnst1917 - (C28358 * cnst3482)) + C28770) + C28780) - C28930;
    const double C10645 = C11517 + (yAB * C12667);
    const double C10356 = C11644 + (yAB * C12312);
    const double C1432 = t[975];
    const double C1439 = t[970];
    gz[27] += (3 * (C10356 + (xAB * C10645))) - ((1.5 * C1439) + (1.5 * C1432));
    const double C9624 = t[799];
    const double C487 = C9624 + (xAB * C9526);
    const double C23704 = t[421];
    const double C11220 =
        ((3 * cnst745) - ((C23704 * C28353) * cnst3)) -
        (((-(((C26075 * C28354) + C28843) * cnst3)) * p) * cnst3);
    const double C235 = (C11220 + (zAB * C10906)) + (xAB * C9220);
    gz[115] += (cnst4109 * C235) - (cnst4109 * C487);
    const double C10365 = t[802];
    const double C10366 = t[420];
    const double C1117 = C10365 + (yAB * C10366);
    const double C12424 = t[110];
    const double C1075 =
        (C11220 + (xAB * C11101)) + (xAB * (C11101 + (xAB * C12424)));
    gz[95] += (cnst4109 * C1075) - (cnst4109 * C1117);
    const double C11549 = t[105];
    const double C9535 = C11549 + (zAB * C11364);
    const double C9632 = t[103];
    const double C494 = C9632 + (xAB * C9535);
    const double C11117 = t[640];
    const double C9229 = C11117 + (zAB * C10931);
    const double C26090 = ((C36265 - ((C26075 * C28176) * cnst4)) -
                           ((C34223 * C36094) * cnst50)) +
                          C36350;
    const double C28938 = (C26090 * p) * cnst3;
    const double C28905 =
        ((((cnst5761 - ((C26075 * C28358) * cnst3)) + C28721) - C28938) * p) *
        cnst3;
    const double C23237 = t[638];
    const double cnst584 = t[71];
    const double C11228 =
        ((3 * cnst584) - ((C23237 * C28353) * cnst3)) - C28905;
    const double C242 = (C11228 + (zAB * C10923)) + (xAB * C9229);
    gz[118] += (cnst4109 * C242) - (cnst4109 * C494);
    const double C10374 = t[107];
    const double C10375 = t[636];
    const double C1124 = C10374 + (yAB * C10375);
    const double C12439 = t[635];
    const double C1082 =
        (C11228 + (xAB * C11117)) + (xAB * (C11117 + (xAB * C12439)));
    gz[98] += (cnst4109 * C1082) - (cnst4109 * C1124);
    const double C23625 = t[113];
    const double C28746 = t[70];
    const double C28916 = t[123];
    const double C11068 = (C28746 - ((C23625 * C28354) * cnst3)) - C28916;
    const double C9201 = C11068 + (zAB * C11069);
    const double C10400 = t[1008];
    const double C1229 = C9201 + (xAB * C10400);
    const double C28957 = 3 * C28746;
    const double C23590 = t[1018];
    const double C26119 = t[627];
    const double cnst4858 = t[1017];
    const double C11052 =
        ((cnst4858 - ((C23590 * C28353) * cnst3)) + C28746) -
        ((((C28957 - ((C26119 * C28353) * cnst3)) - C28938) * p) * cnst3);
    const double C9192 = C11052 + (zAB * C11053);
    const double C10392 = t[1020];
    const double C1222 = C9192 + (xAB * C10392);
    gz[94] += (cnst4109 * C1222) - (cnst4109 * C1229);
    const double C9374 = t[631];
    const double C284 = C9374 + (yAB * C9229);
    const double C28789 = t[610];
    const double C11708 = -(((C24306 * C28353) + C28789) * cnst3);
    const double C536 = (C11708 + (zAB * C11453)) + (yAB * C9535);
    gz[108] += (cnst4109 * C284) - (cnst4109 * C536);
    const double C11276 = t[630];
    const double C12342 = t[93];
    const double C12697 = t[104];
    const double C1334 =
        (C11276 + (xAB * C12342)) + (xAB * (C12342 + (xAB * C12697)));
    const double C10663 = t[106];
    const double C1376 = (C11708 + (yAB * C11549)) + (yAB * C10663);
    gz[48] += (cnst4109 * C1334) - (cnst4109 * C1376);
    const double C9640 = t[612];
    const double C501 = C9640 + (xAB * C9544);
    const double C28756 = t[628];
    const double C11236 = -(((C23237 * C28354) + C28756) * cnst3);
    const double C10940 = t[929];
    const double C249 = (C11236 + (zAB * C10940)) + (xAB * C9238);
    gz[116] += (cnst4109 * C249) - (cnst4109 * C501);
    const double C10383 = t[625];
    const double C10384 = t[86];
    const double C1131 = C10383 + (yAB * C10384);
    const double C12454 = t[85];
    const double C1089 =
        (C11236 + (xAB * C11133)) + (xAB * (C11133 + (xAB * C12454)));
    gz[96] += (cnst4109 * C1089) - (cnst4109 * C1131);
    const double C23719 = t[667];
    const double C28800 = C23719 * p;
    const double C28753 = t[632];
    const double C28819 = t[22];
    const double C28821 = t[116];
    const double cnst1268 = t[164];
    const double C12409 =
        (((cnst1268 - (C28358 * C28753)) + C28819) + C28821) - (C28800 * cnst3);
    const double cnst6875 = (C17722 * de) * cnst3;
    const double C25395 = t[665];
    const double cnst6876 = C25395 * cnst3;
    const double C25141 = t[662];
    const double C36185 = t[664];
    const double C36206 = t[435];
    const double C36349 = t[41];
    const double C25124 =
        ((C36206 - ((C25141 * C28176) * cnst4)) - (C36019 * C36185)) +
        (3 * C36349);
    const double C34002 = t[663];
    const double C36192 = t[670];
    const double C36244 = t[444];
    const double C36357 = t[44];
    const double C34458 =
        ((C36244 - ((C34002 * C28176) * cnst4)) - (C36019 * C36192)) +
        (3 * C36357);
    const double C36186 = (C34458 * C28993) * cnst50;
    const double C27694 = -(((C25124 * C28166) * cnst4) + (C36011 * C36186));
    const double C28898 = C27694 * p;
    const double C28794 = t[122];
    const double C24919 =
        ((cnst6875 - (C28358 * cnst6876)) + (3 * C28794)) - (C28898 * cnst3);
    const double C28797 = C24919 * p;
    const double cnst2675 = t[432];
    const double cnst3753 = t[703];
    const double C11756 =
        (((cnst2675 - (C28358 * cnst3753)) + C28753) + C28794) -
        (C28797 * cnst3);
    const double C10408 = C11756 + (zAB * C12409);
    const double C17969 = t[457];
    const double cnst6907 = (C17969 * de) * cnst3;
    const double C35248 = t[669];
    const double C35664 = t[680];
    const double C36254 = t[467];
    const double cnst631 = t[79];
    const double C35275 = ((C36254 - ((C35248 * C28176) * cnst4)) -
                           ((C35664 * C36094) * cnst50)) +
                          (3 * cnst631);
    const double C34674 =
        -(((C34458 * C28171) * cnst4) + ((C35275 * C36092) * cnst50));
    const double C27793 = -(((C25124 * C28171) * cnst4) + (C36016 * C36186));
    const double C28901 =
        (-(((C27793 * C28166) * cnst4) + ((C34674 * C36088) * cnst50))) * p;
    const double C27750 = t[671];
    const double C28809 = t[1009];
    const double C25338 =
        ((cnst6907 - ((C27750 * C28358) * cnst3)) + (3 * C28809)) -
        (C28901 * cnst3);
    const double C28810 = C25338 * p;
    const double C25007 = t[673];
    const double cnst2753 = t[459];
    const double C12022 =
        (((cnst2753 - ((C25007 * C28358) * cnst3)) + C28763) + C28809) -
        (C28810 * cnst3);
    const double C10122 = C12022 + (zAB * C12312);
    const double C1264 = t[1024];
    const double C1271 = t[1012];
    gz[82] += (3 * (C10122 + (yAB * C10408))) - ((1.5 * C1271) + (1.5 * C1264));
    const double cnst6946 = (C17954 * de) * cnst3;
    const double C25483 = t[668];
    const double cnst6947 = C25483 * cnst3;
    const double C28900 = C27793 * p;
    const double C28803 = t[1021];
    const double C25067 =
        ((cnst6946 - (C28358 * cnst6947)) + (3 * C28803)) - (C28900 * cnst3);
    const double C28804 = C25067 * p;
    const double cnst2832 = t[475];
    const double cnst3724 = t[692];
    const double C11850 =
        (((cnst2832 - (C28358 * cnst3724)) + C28787) + C28803) -
        (C28804 * cnst3);
    const double C10696 = C11850 + (zAB * C12667);
    const double C1474 = t[1031];
    const double C1481 = t[1028];
    gz[42] += (3 * (C10122 + (xAB * C10696))) - ((1.5 * C1481) + (1.5 * C1474));
    const double C4288 = -(((C14735 * C28354) + C28253) * cnst3);
    const double C4467 = -(((C14736 * C28354) + C28255) * cnst3);
    const double C2326 = C4467 + (zAB * C4288);
    const double C4280 = t[744];
    const double C2422 = (zAB * C4280) - (((C14719 * C28354) + C28261) * cnst3);
    const double C245 = t[1049];
    const double C497 = t[1045];
    gx[66] += (3 * (C2422 + (xAB * C2326))) - ((1.5 * C497) + (1.5 * C245));
    const double C1085 = t[1051];
    const double C1127 = t[1050];
    const double C2908 = t[745];
    gx[86] += (3 * (C2422 + (zAB * C2908))) - ((1.5 * C1127) + (1.5 * C1085));
    const double C3840 = t[811];
    const double C3929 = t[815];
    const double C1957 = C3929 + (yAB * C3840);
    const double C37165 = t[513];
    const double cnst6986 =
        ((-(((C17020 * C28358) + C37165) * cnst3)) * de) * cnst3;
    const double C13972 = t[284];
    const double C28241 = t[1042];
    const double C28368 = t[990];
    const double C3832 = t[492];
    const double C2060 =
        (((cnst6986 - ((C13972 * C28353) * cnst3)) + C28241) - C28368) +
        (yAB * C3832);
    const double C448 = C2060 + (xAB * C1957);
    const double C3407 = t[807];
    const double C3497 = t[151];
    const double C1651 = C3497 + (yAB * C3407);
    const double C13136 = t[135];
    const double cnst6995 = C13136 * cnst2;
    const double C37151 = t[1076];
    const double cnst7001 =
        ((-(((C16176 * C28358) + C37151) * cnst3)) * de) * cnst3;
    const double C28294 = t[1079];
    const double C28181 = (-(((C15827 * C28358) + C28294) * cnst3)) * p;
    const double C13121 = t[150];
    const double C3656 =
        ((cnst7001 - ((C13121 * C28353) * cnst3)) + (3 * cnst6995)) -
        (C28181 * cnst3);
    const double C3399 = t[1092];
    const double C196 = (C3656 + (yAB * C3399)) + (xAB * C1651);
    gx[103] += (cnst4109 * C196) - (cnst4109 * C448);
    const double C2564 = t[725];
    const double C868 = C2060 + (yAB * C2564);
    const double C4693 = t[136];
    const double C826 =
        (C3656 + (xAB * C3497)) + (xAB * (C3497 + (xAB * C4693)));
    gx[23] += (cnst4109 * C826) - (cnst4109 * C868);
    const double C2100 = t[515];
    const double C483 = C2100 + (xAB * C2002);
    const double C16443 = t[340];
    const double cnst7026 =
        ((-(((C16443 * C28354) + C37151) * cnst3)) * de) * cnst3;
    const double C13464 = t[217];
    const double C15914 = t[1078];
    const double cnst1487 = t[213];
    const double C3696 =
        ((cnst7026 - ((C13464 * C28353) * cnst3)) + (3 * cnst1487)) -
        (((-(((C15914 * C28354) + C28294) * cnst3)) * p) * cnst3);
    const double C231 = (C3696 + (zAB * C3382)) + (xAB * C1696);
    gx[115] += (cnst4109 * C231) - (cnst4109 * C483);
    const double C2841 = t[517];
    const double C2842 = t[215];
    const double C1113 = C2841 + (yAB * C2842);
    const double C4900 = t[214];
    const double C1071 =
        (C3696 + (xAB * C3577)) + (xAB * (C3577 + (xAB * C4900)));
    gx[95] += (cnst4109 * C1071) - (cnst4109 * C1113);
    const double C28193 = t[132];
    const double C28267 = t[139];
    const double C28404 = t[473];
    const double C4663 = (C28267 - (C28358 * C28193)) - C28404;
    const double C2599 = C4788 + (zAB * C4663);
    const double C28185 = t[141];
    const double C28365 = t[145];
    const double cnst1095 = t[148];
    const double C3465 = (C28185 - (C28358 * cnst1095)) - C28365;
    const double C13235 = t[144];
    const double C28211 = t[1059];
    const double C28378 = t[470];
    const double C3736 =
        ((cnst6995 - ((C13235 * C28358) * cnst3)) + C28211) - C28378;
    const double C1834 = C3736 + (zAB * C3465);
    const double C966 = t[1082];
    const double C973 = t[1062];
    gx[17] += (3 * (C1834 + (xAB * C2599))) - ((1.5 * C973) + (1.5 * C966));
    const double C2833 = C4788 + (yAB * C4885);
    const double C28195 = t[481];
    const double C28198 = t[192];
    const double C28373 = t[449];
    const double cnst1282 = t[168];
    const double C3561 = ((C28195 - (C28358 * cnst1282)) + C28198) - C28373;
    const double C1176 = t[1089];
    const double C1183 = t[1085];
    gx[77] += (3 * ((C3736 + (yAB * C3561)) + (xAB * C2833))) -
              ((1.5 * C1183) + (1.5 * C1176));
    const double C28265 = C14736 * cnst2;
    const double C36311 = (C14933 - C36115) * cnst151;
    const double cnst7082 = ((C36245 - ((C29775 * C28166) * cnst4)) -
                             ((C30605 * C36088) * cnst50)) *
                            C36088;
    const double cnst7089 =
        (-(((C30050 * C28166) * cnst4) + ((C30601 * C38078) * cnst29))) *
        C36008;
    const double cnst7094 =
        ((cnst7089 * cnst63) - ((C17564 * C28166) * cnst4)) -
        (cnst7082 * cnst50);
    const double C28423 = ((cnst7094 + C36311) * p) * cnst3;
    const double C16517 = t[446];
    const double C28420 = t[1102];
    const double C28372 =
        (((C28420 - ((C16517 * C28358) * cnst3)) - C28423) * p) * cnst3;
    const double C4264 = t[450];
    const double C2414 =
        (((cnst6474 - ((C14719 * C28353) * cnst3)) + C28265) - C28372) +
        (zAB * C4264);
    const double C238 = t[1096];
    const double C490 = t[1090];
    gx[68] += (3 * (C2414 + (xAB * C2317))) - ((1.5 * C490) + (1.5 * C238));
    const double C1078 = t[1098];
    const double C1120 = t[1097];
    const double C2900 = t[451];
    gx[88] += (3 * (C2414 + (zAB * C2900))) - ((1.5 * C1120) + (1.5 * C1078));
    const double C13415 = t[448];
    const double C28197 = t[167];
    const double C3560 =
        ((cnst1282 - ((C13415 * C28358) * cnst3)) + C28197) - C28372;
    const double C1686 = C3560 + (zAB * C3561);
    const double C1218 = t[1105];
    const double C1225 = t[1101];
    gx[92] += (3 * (C1686 + (xAB * C2884))) - ((1.5 * C1225) + (1.5 * C1218));
    const double C8034 = -(((C19874 * C28353) + C28530) * cnst3);
    const double C8213 = -(((C19875 * C28353) + C28527) * cnst3);
    const double C6079 = C8213 + (zAB * C8034);
    const double C8118 = t[776];
    const double C6224 = (zAB * C8118) - (((C20006 * C28353) + C28540) * cnst3);
    const double C282 = t[1109];
    const double C534 = t[1113];
    gy[58] += (3 * (C6224 + (yAB * C6079))) - ((1.5 * C534) + (1.5 * C282));
    const double C1332 = t[1114];
    const double C1374 = t[1115];
    const double C6950 = t[777];
    gy[38] += (3 * (C6224 + (zAB * C6950))) - ((1.5 * C1374) + (1.5 * C1332));
    const double C7186 = t[856];
    const double C7275 = t[559];
    const double C5422 = C7275 + (yAB * C7186);
    const double C18310 = t[371];
    const double C28487 = t[1106];
    const double C28646 = t[1000];
    const double C7426 =
        ((cnst7001 - ((C18310 * C28354) * cnst3)) + C28487) - C28646;
    const double C7178 = t[860];
    const double C205 = (C7426 + (yAB * C7178)) + (xAB * C5422);
    const double C7618 = t[853];
    const double C7707 = t[1161];
    const double C5728 = C7707 + (yAB * C7618);
    const double C18468 = t[222];
    const double cnst7146 = C18468 * cnst2;
    const double C28615 = t[1146];
    const double C28508 = (-(((C21918 * C28358) + C28615) * cnst3)) * p;
    const double C19134 = t[238];
    const double C7858 =
        ((cnst6986 - ((C19134 * C28354) * cnst3)) + (3 * cnst7146)) -
        (C28508 * cnst3);
    const double C7610 = t[239];
    const double C5830 = C7858 + (yAB * C7610);
    const double C457 = C5830 + (xAB * C5728);
    gy[101] += (cnst4109 * C205) - (cnst4109 * C457);
    const double C8470 = t[223];
    const double C835 =
        (C7426 + (xAB * C7275)) + (xAB * (C7275 + (xAB * C8470)));
    const double C6334 = t[1034];
    const double C877 = C5830 + (yAB * C6334);
    gy[21] += (cnst4109 * C835) - (cnst4109 * C877);
    const double C28472 = t[221];
    const double C28546 = t[224];
    const double C28672 = t[518];
    const double C8425 = (C28546 - (C28358 * C28472)) - C28672;
    const double C6361 = C8550 + (zAB * C8425);
    const double C28494 = t[226];
    const double C28658 = t[230];
    const double cnst1745 = t[233];
    const double C7562 = (C28494 - (C28358 * cnst1745)) - C28658;
    const double C19047 = t[229];
    const double C28521 = t[1126];
    const double C28666 = t[542];
    const double C7882 =
        ((cnst7146 - ((C19047 * C28358) * cnst3)) + C28521) - C28666;
    const double C5854 = C7882 + (zAB * C7562);
    const double C1010 = t[1129];
    const double C1017 = t[1149];
    gy[7] += (3 * (C5854 + (yAB * C6361))) - ((1.5 * C1017) + (1.5 * C1010));
    const double C28500 = t[565];
    const double C28510 = t[1127];
    const double C28663 = t[553];
    const double cnst1912 = t[256];
    const double C7755 = ((C28500 - (C28358 * cnst1912)) + C28510) - C28663;
    const double C6883 = C7755 + (yAB * C8905);
    const double C6594 = C7882 + (yAB * C8550);
    const double C1430 = t[1153];
    const double C1437 = t[1158];
    gy[27] += (3 * (C6594 + (xAB * C6883))) - ((1.5 * C1437) + (1.5 * C1430));
    const double C5604 = t[594];
    const double C275 = C5604 + (yAB * C5458);
    const double C19400 = t[1154];
    const double C28522 = t[1147];
    const double C7938 = -(((C19400 * C28353) + C28522) * cnst3);
    const double C527 = (C7938 + (zAB * C7675)) + (yAB * C5764);
    gy[105] += (cnst4109 * C275) - (cnst4109 * C527);
    const double C7506 = t[593];
    const double C8565 = t[573];
    const double C8920 = t[578];
    const double C1325 =
        (C7506 + (xAB * C8565)) + (xAB * (C8565 + (xAB * C8920)));
    const double C6892 = t[660];
    const double C1367 = (C7938 + (yAB * C7771)) + (yAB * C6892);
    gy[45] += (cnst4109 * C1325) - (cnst4109 * C1367);
    const double C28544 = C19875 * cnst2;
    const double C36339 = (C20063 - C36165) * cnst151;
    const double C22393 = ((C36229 - ((C22735 * C28171) * cnst4)) -
                           ((C32350 * C36092) * cnst50)) +
                          C36339;
    const double C28708 = (C22393 * p) * cnst3;
    const double C22378 = t[540];
    const double C28706 = t[1171];
    const double C28662 =
        (((C28706 - ((C22378 * C28358) * cnst3)) - C28708) * p) * cnst3;
    const double C8133 = t[554];
    const double C6232 =
        (((cnst6343 - ((C20006 * C28354) * cnst3)) + C28544) - C28662) +
        (zAB * C8133);
    const double C289 = t[1159];
    const double C541 = t[1165];
    gy[56] += (3 * (C6232 + (yAB * C6088))) - ((1.5 * C541) + (1.5 * C289));
    const double C1339 = t[1166];
    const double C1381 = t[1167];
    const double C6958 = t[555];
    gy[36] += (3 * (C6232 + (zAB * C6958))) - ((1.5 * C1381) + (1.5 * C1339));
    const double C19415 = t[552];
    const double C28509 = t[255];
    const double C7754 =
        ((cnst1912 - ((C19415 * C28358) * cnst3)) + C28509) - C28662;
    const double C5754 = C7754 + (zAB * C7755);
    const double C1514 = t[1170];
    const double C1521 = t[1174];
    gy[32] += (3 * (C5754 + (yAB * C6934))) - ((1.5 * C1521) + (1.5 * C1514));
    const double C3424 = t[1046];
    const double C3513 = t[483];
    const double C1660 = C3513 + (yAB * C3424);
    const double C28208 = t[806];
    const double C28367 = t[727];
    const double C3664 = (C28208 - ((C13121 * C28354) * cnst3)) - C28367;
    const double C3416 = t[1048];
    const double C203 = (C3664 + (yAB * C3416)) + (xAB * C1660);
    const double C3856 = t[1043];
    const double C1966 = C3945 + (yAB * C3856);
    const double C13284 = t[265];
    const double cnst7247 = C13284 * cnst2;
    const double C28388 =
        ((-(((C16836 * C28358) + C28336) * cnst3)) * p) * cnst3;
    const double C3848 = t[285];
    const double C2068 =
        (((3 * cnst7247) - ((C13972 * C28354) * cnst3)) - C28388) +
        (yAB * C3848);
    const double C455 = C2068 + (xAB * C1966);
    gx[101] += (cnst4109 * C203) - (cnst4109 * C455);
    const double C4708 = t[267];
    const double C833 =
        (C3664 + (xAB * C3513)) + (xAB * (C3513 + (xAB * C4708)));
    const double C2572 = t[989];
    const double C875 = C2068 + (yAB * C2572);
    gx[21] += (cnst4109 * C833) - (cnst4109 * C875);
    const double C28380 = t[274];
    const double cnst1934 = t[266];
    const double C3800 = (C28215 - (C28358 * cnst1934)) - C28380;
    const double C13881 = t[273];
    const double C28393 = t[741];
    const double C4120 =
        ((cnst7247 - ((C13881 * C28358) * cnst3)) + C28242) - C28393;
    const double C2092 = C4120 + (zAB * C3800);
    gx[7] += (3 * (C2092 + (yAB * C2599))) - ((1.5 * C1015) + (1.5 * C1008));
    const double C28390 = t[749];
    const double cnst2088 = t[296];
    const double C3993 = ((C28221 - (C28358 * cnst2088)) + C28231) - C28390;
    const double C3121 = C3993 + (yAB * C5143);
    const double C2832 = C4120 + (yAB * C4788);
    gx[27] += (3 * (C2832 + (xAB * C3121))) - ((1.5 * C1435) + (1.5 * C1428));
    const double C37168 = t[251];
    const double cnst7288 =
        ((-(((C17518 * C28354) + C37168) * cnst3)) * de) * cnst3;
    const double C14704 = t[494];
    const double cnst2937 = t[495];
    const double C4256 =
        (cnst7288 - ((C14704 * C28353) * cnst3)) - (p * cnst2937);
    const double C37170 = t[474];
    const double cnst7298 =
        ((-(((C17707 * C28354) + C37170) * cnst3)) * de) * cnst3;
    const double C28346 = t[453];
    const double C14983 = -(((C14951 * C28354) + C28346) * cnst3);
    const double C15212 = t[436];
    const double C28350 = t[461];
    const double C15046 = -(((C15212 * C28354) + C28350) * cnst3);
    const double C4435 =
        (cnst7298 - ((C14983 * C28353) * cnst3)) - ((C15046 * p) * cnst3);
    const double C2308 = C4435 + (zAB * C4256);
    const double C37190 = t[734];
    const double cnst7316 =
        (((C37195 - ((C17954 * C28354) * cnst3)) - C37190) * de) * cnst3;
    const double C28257 = t[424];
    const double C28439 = t[737];
    const double C14984 = (C28257 - (C28354 * cnst6345)) - C28439;
    const double C28262 = C15212 * cnst2;
    const double C28443 = t[740];
    const double C28403 =
        (((C28262 - ((C17620 * C28354) * cnst3)) - C28443) * p) * cnst3;
    const double C4341 = t[310];
    const double C2454 =
        ((cnst7316 - ((C14984 * C28353) * cnst3)) - C28403) + (zAB * C4341);
    gx[55] += (3 * (C2454 + (yAB * C2308))) - ((1.5 * C525) + (1.5 * C273));
    const double C3180 = t[311];
    gx[35] += (3 * (C2454 + (zAB * C3180))) - ((1.5 * C1365) + (1.5 * C1323));
    const double C28341 = (C36311 - (((C17665 * C28171) * cnst4) +
                                     ((C29996 * C36092) * cnst50))) *
                          p;
    const double C28440 = C28341 * cnst3;
    const double C17302 = t[736];
    const double C28389 =
        (((C28438 - ((C17302 * C28358) * cnst3)) - C28440) * p) * cnst3;
    const double C4371 = t[750];
    const double C2470 =
        ((C28265 - ((C14872 * C28354) * cnst3)) - C28389) + (zAB * C4371);
    gx[56] += (3 * (C2470 + (yAB * C2326))) - ((1.5 * C539) + (1.5 * C287));
    const double C3196 = t[751];
    gx[36] += (3 * (C2470 + (zAB * C3196))) - ((1.5 * C1379) + (1.5 * C1337));
    const double C14261 = t[738];
    const double C3992 =
        ((cnst2088 - ((C14261 * C28358) * cnst3)) + C28230) - C28389;
    const double C1992 = C3992 + (zAB * C3993);
    gx[32] += (3 * (C1992 + (yAB * C3172))) - ((1.5 * C1519) + (1.5 * C1512));
    const double C18626 = t[333];
    const double C19843 = t[332];
    const double C8018 = -(((C19843 * C28353) + (C18626 * p)) * cnst3);
    const double cnst7372 = (C17707 * de) * cnst3;
    const double C28711 = t[549];
    const double C20113 = (cnst7372 - ((C20080 * C28354) * cnst3)) - C28711;
    const double C28714 = t[531];
    const double C20174 = (cnst6875 - (C28354 * cnst6476)) - C28714;
    const double C8197 = -(((C20113 * C28353) + (C20174 * p)) * cnst3);
    const double C6070 = C8197 + (zAB * C8018);
    const double C28543 = C20113 * cnst2;
    const double C17911 = t[766];
    const double cnst7388 = (C17911 * de) * cnst3;
    const double C21605 = t[756];
    const double C28698 = t[769];
    const double C8316 =
        (C28543 - ((C20174 * C28353) * cnst3)) -
        ((((cnst7388 - ((C21605 * C28354) * cnst3)) - C28698) * p) * cnst3);
    const double C8010 = t[335];
    const double C6168 = C8316 + (zAB * C8010);
    gy[65] += (3 * (C6168 + (xAB * C6070))) - ((1.5 * C485) + (1.5 * C233));
    const double C6654 = t[336];
    gy[85] += (3 * (C6168 + (zAB * C6654))) - ((1.5 * C1115) + (1.5 * C1073));
    const double C28644 = t[369];
    const double cnst2440 = t[365];
    const double C7227 = (C28464 - (C28358 * cnst2440)) - C28644;
    const double C18325 = t[364];
    const double cnst7407 = C18325 * cnst2;
    const double C18422 = t[368];
    const double C28654 = t[770];
    const double C7498 =
        ((cnst7407 - ((C18422 * C28358) * cnst3)) + C28490) - C28654;
    const double C5596 = C7498 + (zAB * C7227);
    gy[17] += (3 * (C5596 + (xAB * C6361))) - ((1.5 * C975) + (1.5 * C968));
    const double C6595 = C8550 + (yAB * C8647);
    const double C28652 = t[759];
    const double cnst2468 = t[378];
    const double C7323 = ((C28474 - (C28358 * cnst2468)) + C28477) - C28652;
    gy[77] += (3 * ((C7498 + (yAB * C7323)) + (xAB * C6595))) -
              ((1.5 * C1185) + (1.5 * C1178));
    const double C7602 = t[1110];
    const double C7691 = t[1112];
    const double C5719 = C7691 + (yAB * C7602);
    const double C28520 = t[852];
    const double C28647 = t[1035];
    const double C7594 = t[566];
    const double C5822 =
        ((C28520 - ((C19134 * C28353) * cnst3)) - C28647) + (yAB * C7594);
    const double C450 = C5822 + (xAB * C5719);
    const double C7169 = t[1107];
    const double C7259 = t[372];
    const double C5413 = C7259 + (yAB * C7169);
    const double C28638 =
        ((-(((C20927 * C28358) + C28573) * cnst3)) * p) * cnst3;
    const double C7418 =
        ((3 * cnst7407) - ((C18310 * C28353) * cnst3)) - C28638;
    const double C198 = (C7418 + (yAB * C7161)) + (xAB * C5413);
    gy[103] += (cnst4109 * C198) - (cnst4109 * C450);
    const double C6326 = t[999];
    const double C870 = C5822 + (yAB * C6326);
    const double C8455 = t[366];
    const double C828 =
        (C7418 + (xAB * C7259)) + (xAB * (C7259 + (xAB * C8455)));
    gy[23] += (cnst4109 * C828) - (cnst4109 * C870);
    const double cnst7463 =
        (-(((C32133 * C28166) * cnst4) + ((C32955 * C36088) * cnst50))) *
        C36088;
    const double C28693 =
        ((C36339 - (((C22636 * C28166) * cnst4) + (cnst7463 * cnst50))) * p) *
        cnst3;
    const double C28651 =
        (((C28689 - ((C21605 * C28358) * cnst3)) - C28693) * p) * cnst3;
    const double C8026 = t[760];
    const double C6176 =
        ((C28544 - ((C19858 * C28353) * cnst3)) - C28651) + (zAB * C8026);
    gy[68] += (3 * (C6176 + (xAB * C6079))) - ((1.5 * C492) + (1.5 * C240));
    const double C6662 = t[761];
    gy[88] += (3 * (C6176 + (zAB * C6662))) - ((1.5 * C1122) + (1.5 * C1080));
    const double C18596 = t[758];
    const double C7322 =
        ((cnst2468 - ((C18596 * C28358) * cnst3)) + C28476) - C28651;
    const double C5448 = C7322 + (zAB * C7323);
    gy[92] += (3 * (C5448 + (xAB * C6646))) - ((1.5 * C1227) + (1.5 * C1220));
    const double C11796 = -(((C24934 * C28353) + C28800) * cnst3);
    const double C11880 = t[720];
    const double C9787 = C11880 + (yAB * C11796);
    const double C11788 = t[708];
    const double C12038 = t[718];
    gz[53] += (3 * ((C12038 + (yAB * C11788)) + (xAB * C9787))) -
              ((1.5 * C452) + (1.5 * C200));
    const double C10140 = t[719];
    const double C10141 = t[94];
    gz[13] += (3 * (C10140 + (zAB * C10141))) - ((1.5 * C872) + (1.5 * C830));
    const double C28911 = t[92];
    const double cnst1094 = t[147];
    const double cnst486 = t[65];
    const double C10989 = ((cnst1094 - (C28358 * cnst486)) + C28734) - C28911;
    const double C23483 = t[75];
    const double C28924 = t[717];
    const double cnst1193 = t[155];
    const double C11260 =
        (((cnst1193 - ((C23483 * C28358) * cnst3)) + cnst5951) + C28760) -
        C28924;
    const double C9358 = C11260 + (zAB * C10989);
    gz[17] += (3 * (C9358 + (xAB * C10123))) - ((1.5 * C977) + (1.5 * C970));
    const double C10357 = C12312 + (yAB * C12409);
    const double C28919 = t[707];
    const double cnst1288 = t[171];
    const double cnst3529 = t[633];
    const double C11085 =
        (((cnst1288 - (C28358 * cnst3529)) + C28744) + C28747) - C28919;
    gz[77] += (3 * ((C11260 + (yAB * C11085)) + (xAB * C10357))) -
              ((1.5 * C1187) + (1.5 * C1180));
    const double C23687 = t[112];
    const double C24904 = t[111];
    const double C11780 = -(((C24904 * C28353) + (C23687 * p)) * cnst3);
    const double C11865 = t[127];
    const double C9778 = C11865 + (yAB * C11780);
    const double C11772 = t[114];
    const double C12030 = t[124];
    gz[50] += (3 * ((C12030 + (yAB * C11772)) + (xAB * C9778))) -
              ((1.5 * C445) + (1.5 * C193));
    const double C10131 = t[125];
    const double C10132 = t[411];
    gz[10] += (3 * (C10131 + (zAB * C10132))) - ((1.5 * C865) + (1.5 * C823));
    const double C10072 = C11324 + (yAB * C12187);
    const double C23467 = t[68];
    const double C28910 = t[81];
    const double cnst3839 = t[726];
    const double C10988 =
        ((cnst3839 - ((C23467 * C28358) * cnst3)) + C28733) - C28910;
    const double C9156 = C10988 + (yAB * C10989);
    gz[2] += (3 * (C9156 + (xAB * C10072))) - ((1.5 * C935) + (1.5 * C928));
    const double C2548 = C3800 + (yAB * C4663);
    const double C13219 = t[482];
    const double C28364 = t[487];
    const double C3464 = (C28184 - ((C13219 * C28358) * cnst3)) - C28364;
    const double C1632 = C3464 + (yAB * C3465);
    gx[2] += (3 * (C1632 + (xAB * C2548))) - ((1.5 * C931) + (1.5 * C924));
    const double C2254 = C4341 + (yAB * C4256);
    const double C4248 = t[496];
    const double C4506 = t[499];
    gx[50] += (3 * ((C4506 + (yAB * C4248)) + (xAB * C2254))) -
              ((1.5 * C441) + (1.5 * C189));
    const double C2607 = t[500];
    const double C2608 = t[198];
    gx[10] += (3 * (C2607 + (zAB * C2608))) - ((1.5 * C861) + (1.5 * C819));
    const double C8103 = t[579];
    const double C6016 = C8103 + (yAB * C8018);
    const double C8268 = t[576];
    gy[50] += (3 * ((C8268 + (yAB * C8010)) + (xAB * C6016))) -
              ((1.5 * C443) + (1.5 * C191));
    const double C6369 = t[577];
    const double C6370 = t[585];
    gy[10] += (3 * (C6369 + (zAB * C6370))) - ((1.5 * C863) + (1.5 * C821));
    const double C6310 = C7562 + (yAB * C8425);
    const double C18406 = t[558];
    const double C28643 = t[563];
    const double C7226 = (C28463 - ((C18406 * C28358) * cnst3)) - C28643;
    const double C5394 = C7226 + (yAB * C7227);
    gy[2] += (3 * (C5394 + (xAB * C6310))) - ((1.5 * C933) + (1.5 * C926));
    const double C28895 = t[690];
    const double C25174 = -(((C25141 * C28354) + C28895) * cnst3);
    const double C28899 = t[672];
    const double C25235 = -(((C25395 * C28354) + C28899) * cnst3);
    const double C11959 = -(((C25174 * C28353) + (C25235 * p)) * cnst3);
    const double C9832 = C11959 + (zAB * C11780);
    const double C28806 = t[687];
    const double C28974 = t[694];
    const double C25175 = (C28806 - (C28354 * cnst6947)) - C28974;
    const double C28811 = C25395 * cnst2;
    const double C28977 = t[683];
    const double C28812 = ((C28811 - ((C27750 * C28354) * cnst3)) - C28977) * p;
    const double C9978 =
        (zAB * C11865) - (((C25175 * C28353) + C28812) * cnst3);
    gz[55] += (3 * (C9978 + (yAB * C9832))) - ((1.5 * C529) + (1.5 * C277));
    const double C10704 = t[128];
    gz[35] += (3 * (C9978 + (zAB * C10704))) - ((1.5 * C1369) + (1.5 * C1327));
    const double C28805 = C25124 * cnst2;
    const double C28795 = t[121];
    const double C24936 =
        ((cnst7372 - ((C25141 * C28358) * cnst3)) + (3 * C28795)) -
        (C36012 * C28805);
    const double C11991 = -(((C24936 * C28354) + C28804) * cnst3);
    const double C9850 = C11991 + (zAB * C11812);
    const double C28814 = C24936 * cnst2;
    const double C23046 = t[733];
    const double cnst7644 = (C23046 * de) * cnst3;
    const double C36355 = (C25124 - C36186) * cnst151;
    const double C28890 = (C36355 - (((C27793 * C28171) * cnst4) +
                                     ((C34674 * C36092) * cnst50))) *
                          p;
    const double C28975 = C28890 * cnst3;
    const double C27437 = t[682];
    const double C28929 =
        ((((cnst7644 - ((C27437 * C28358) * cnst3)) + C28973) - C28975) * p) *
        cnst3;
    const double C9994 =
        ((C28814 - ((C25067 * C28354) * cnst3)) - C28929) + (zAB * C11895);
    gz[56] += (3 * (C9994 + (yAB * C9850))) - ((1.5 * C543) + (1.5 * C291));
    const double C10720 = t[698];
    gz[36] += (3 * (C9994 + (zAB * C10720))) - ((1.5 * C1383) + (1.5 * C1341));
    const double C24476 = t[695];
    const double cnst3871 = t[735];
    const double C11516 =
        (((cnst3871 - ((C24476 * C28358) * cnst3)) + cnst3482) + C28779) -
        C28929;
    const double C9516 = C11516 + (zAB * C11517);
    gz[32] += (3 * (C9516 + (yAB * C10696))) - ((1.5 * C1523) + (1.5 * C1516));
    const double C28813 = C25174 * cnst2;
    const double C26666 = t[704];
    const double C28873 = t[715];
    const double C12078 =
        (C28813 - ((C25235 * C28353) * cnst3)) -
        (((-(((C26666 * C28354) + C28873) * cnst3)) * p) * cnst3);
    const double C9930 = C12078 + (zAB * C11772);
    gz[65] += (3 * (C9930 + (xAB * C9832))) - ((1.5 * C487) + (1.5 * C235));
    const double C10416 = t[115];
    gz[85] += (3 * (C9930 + (zAB * C10416))) - ((1.5 * C1117) + (1.5 * C1075));
    const double C11975 = -(((C24936 * C28353) + C28797) * cnst3);
    const double C9841 = C11975 + (zAB * C11796);
    const double cnst7711 =
        (-(((C34458 * C28166) * cnst4) + ((C35275 * C36088) * cnst50))) *
        C36088;
    const double C28959 =
        ((C36355 - (((C27694 * C28166) * cnst4) + (cnst7711 * cnst50))) * p) *
        cnst3;
    const double C28918 =
        ((((cnst7388 - ((C26666 * C28358) * cnst3)) + C28957) - C28959) * p) *
        cnst3;
    const double C9938 =
        ((C28814 - ((C24919 * C28353) * cnst3)) - C28918) + (zAB * C11788);
    gz[68] += (3 * (C9938 + (xAB * C9841))) - ((1.5 * C494) + (1.5 * C242));
    const double C10424 = t[709];
    gz[88] += (3 * (C9938 + (zAB * C10424))) - ((1.5 * C1124) + (1.5 * C1082));
    const double C23657 = t[706];
    const double cnst3986 = t[768];
    const double C11084 =
        (((cnst3986 - ((C23657 * C28358) * cnst3)) + cnst3529) + C28746) -
        C28918;
    const double C9210 = C11084 + (zAB * C11085);
    gz[92] += (3 * (C9210 + (xAB * C10408))) - ((1.5 * C1229) + (1.5 * C1222));
    const double C9986 =
        (zAB * C11880) - (((C25067 * C28353) + C28810) * cnst3);
    gz[58] += (3 * (C9986 + (yAB * C9841))) - ((1.5 * C536) + (1.5 * C284));
    const double C10712 = t[721];
    gz[38] += (3 * (C9986 + (zAB * C10712))) - ((1.5 * C1376) + (1.5 * C1334));
    const double C9946 =
        (zAB * C11804) - (((C24919 * C28354) + C28810) * cnst3);
    gz[66] += (3 * (C9946 + (xAB * C9850))) - ((1.5 * C501) + (1.5 * C249));
    const double C10432 = t[676];
    gz[86] += (3 * (C9946 + (zAB * C10432))) - ((1.5 * C1131) + (1.5 * C1089));
    const double C2263 = C4356 + (yAB * C4272);
    const double C4514 = t[471];
    gx[53] += (3 * ((C4514 + (yAB * C4264)) + (xAB * C2263))) -
              ((1.5 * C448) + (1.5 * C196));
    const double C2616 = t[472];
    const double C2617 = t[146];
    gx[13] += (3 * (C2616 + (zAB * C2617))) - ((1.5 * C868) + (1.5 * C826));
    const double C28264 = C14983 * cnst2;
    const double C37173 = t[458];
    const double cnst7782 =
        ((-(((C17722 * C28354) + C37173) * cnst3)) * de) * cnst3;
    const double C28324 = t[468];
    const double C4554 =
        ((cnst7782 - ((C15046 * C28353) * cnst3)) + C28264) -
        (((-(((C16517 * C28354) + C28324) * cnst3)) * p) * cnst3);
    const double C2406 = C4554 + (zAB * C4248);
    gx[65] += (3 * (C2406 + (xAB * C2308))) - ((1.5 * C483) + (1.5 * C231));
    const double C2892 = t[497];
    gx[85] += (3 * (C2406 + (zAB * C2892))) - ((1.5 * C1113) + (1.5 * C1071));
    const double cnst0 = t[0];
    const double cnst7801 = 0.75 * cnst0;
    const double C13864 = t[177];
    const double C3792 =
        (((C13864 * cnst3) - ((C13865 * C28354) * cnst3)) + C28216) -
        (C36012 * cnst6258);
    const double C1984 = C3977 + (zAB * C3792);
    const double C36308 = t[290];
    const double C17038 =
        (4 * C36308) - (((C14005 * C28171) * cnst4) + (C36016 * C36112));
    const double C28225 = t[299];
    const double C14039 =
        ((4 * C28225) - ((C14005 * C28354) * cnst3)) - ((C17038 * p) * cnst3);
    const double cnst2968 = t[502];
    const double C3881 =
        (((3 * cnst2968) - ((C13866 * C28354) * cnst3)) + C28225) -
        ((C14039 * p) * cnst3);
    const double C14567 = t[282];
    const double C28244 = C14567 * cnst2;
    const double C36316 = t[287];
    const double C29887 = (4 * C36316) - (((C29645 * C28171) * cnst4) +
                                          ((C30474 * C36092) * cnst50));
    const double C28337 =
        (-(((C17038 * C28176) * cnst4) + ((C29887 * C36094) * cnst50))) * p;
    const double cnst7850 =
        (((2 * cnst2092) - ((C17068 * C28354) * cnst3)) - (C28337 * cnst3)) * p;
    const double cnst3006 = t[512];
    const double C4160 =
        (((3 * cnst3006) - ((C14246 * C28354) * cnst3)) + C28244) -
        (cnst7850 * cnst3);
    const double C511 = (C4160 + (zAB * C3881)) + (yAB * C1984);
    const double C37153 = t[178];
    const double cnst7860 =
        (((-(((C16818 * C28353) + C37153) * cnst3)) * de) * cnst3) -
        ((C13817 * C28353) * cnst3);
    const double C3776 = (cnst7860 + C28216) - (p * cnst5427);
    const double C1975 = C3961 + (zAB * C3776);
    const double C28417 = t[506];
    const double C14022 = (cnst4482 - ((C14023 * C28353) * cnst3)) - C28417;
    const double C37154 = t[504];
    const double cnst7875 =
        (((-(((C17005 * C28353) + C37154) * cnst3)) * de) * cnst3) -
        ((C14022 * C28353) * cnst3);
    const double C28413 = t[509];
    const double cnst3384 = t[596];
    const double C14024 = ((cnst3384 - (C28353 * cnst2980)) + C28225) - C28413;
    const double C3865 = (cnst7875 + C28225) - ((C14024 * p) * cnst3);
    const double C28442 = t[315];
    const double cnst3487 = t[619];
    const double cnst7892 =
        (((-(((C17474 * C28353) + C37165) * cnst3)) * de) * cnst3) -
        ((((cnst3487 - (C28353 * cnst2092)) - C28442) * C28353) * cnst3);
    const double C28430 = t[514];
    const double cnst3429 = t[606];
    const double cnst7899 =
        ((((cnst3429 - ((C16935 * C28353) * cnst3)) + C28244) - C28430) * p) *
        cnst3;
    const double C4152 = (cnst7892 + C28244) - cnst7899;
    const double C504 = (C4152 + (zAB * C3865)) + (yAB * C1975);
    const double C28170 = t[166];
    const double C28357 = t[184];
    const double C3356 = (C28170 - ((C12948 * C28354) * cnst3)) - C28357;
    const double C3545 = t[1084];
    const double C1678 = C3545 + (zAB * C3356);
    const double C1826 = t[1061];
    const double C259 = C1826 + (yAB * C1678);
    const double C15797 = t[133];
    const double cnst7907 = C15797 * cnst3;
    const double cnst33 = t[12];
    const double cnst7918 =
        (((cnst33 - ((C15793 * C28353) * cnst3)) - (C36012 * C37185)) * de) *
        cnst3;
    const double C12901 = t[134];
    const double C28169 = t[172];
    const double C12883 = ((cnst399 - ((C12901 * C28353) * cnst3)) + cnst7907) -
                          (C36012 * C28169);
    const double C28277 = t[160];
    const double cnst34 = t[13];
    const double cnst7927 =
        (cnst7918 - ((C12883 * C28353) * cnst3)) +
        ((((cnst34 - (C28353 * cnst7907)) + C28277) - (C36012 * C28170)) *
         cnst3);
    const double C12864 =
        ((cnst4578 - ((C12884 * C28353) * cnst3)) + (3 * C28170)) -
        (C36012 * C28168);
    const double C3339 = (cnst7927 + C28170) - ((C12864 * p) * cnst3);
    const double C3529 = t[1088];
    const double C1669 = C3529 + (zAB * C3339);
    const double C1818 = t[1081];
    const double C252 = C1818 + (yAB * C1669);
    gx[109] += (((cnst7801 * C252) - (cnst7801 * C259)) - (cnst7801 * C504)) +
               (cnst7801 * C511);
    const double C1351 = (C4160 + (yAB * C3977)) + (yAB * C3112);
    const double C1344 = (C4152 + (yAB * C3961)) + (yAB * C3103);
    const double C3728 = t[1060];
    const double C1309 =
        (C3728 + (xAB * C4773)) + (xAB * (C4773 + (xAB * C5128)));
    const double C3720 = t[1080];
    const double C1302 =
        (C3720 + (xAB * C4758)) + (xAB * (C4758 + (xAB * C5113)));
    gx[49] += (((cnst7801 * C1302) - (cnst7801 * C1309)) - (cnst7801 * C1344)) +
              (cnst7801 * C1351);
    const double C6034 = C8133 + (yAB * C8050);
    const double C8284 = t[543];
    gy[51] += (3 * ((C8284 + (yAB * C8042)) + (xAB * C6034))) -
              ((1.5 * C457) + (1.5 * C205));
    const double C6387 = t[544];
    const double C6388 = t[231];
    gy[11] += (3 * (C6387 + (zAB * C6388))) - ((1.5 * C877) + (1.5 * C835));
    const double C28536 = t[545];
    const double C28707 = t[551];
    const double C20114 = ((cnst6946 - (C28354 * cnst3160)) + C28536) - C28707;
    const double C28541 = C20334 * cnst2;
    const double C28710 = t[541];
    const double C28542 =
        (((cnst6907 - ((C22692 * C28354) * cnst3)) + C28541) - C28710) * p;
    const double C6216 = (zAB * C8103) - (((C20114 * C28353) + C28542) * cnst3);
    gy[55] += (3 * (C6216 + (yAB * C6070))) - ((1.5 * C527) + (1.5 * C275));
    const double C6942 = t[580];
    gy[35] += (3 * (C6216 + (zAB * C6942))) - ((1.5 * C1367) + (1.5 * C1325));
    const double C469 = C2084 + (xAB * C1984);
    const double C462 = C2076 + (xAB * C1975);
    const double C28356 = t[203];
    const double C3348 = (C28169 - ((C12932 * C28354) * cnst3)) - C28356;
    const double C28209 = t[208];
    const double C28376 = t[210];
    const double C3680 = (C28209 - ((C13464 * C28354) * cnst3)) - C28376;
    const double C217 = (C3680 + (zAB * C3348)) + (xAB * C1678);
    const double C37180 = t[170];
    const double cnst8013 = (((3 * C37180) - ((C15762 * C28353) * cnst3)) -
                             ((C15746 * p) * cnst3)) *
                            de;
    const double cnst8018 = ((cnst8013 * cnst3) - ((C12864 * C28353) * cnst3)) +
                            ((3 * C12883) * cnst2);
    const double C36105 = t[1071];
    const double C36307 = t[158];
    const double C15750 =
        ((C36209 - ((C12865 * C28166) * cnst4)) - (C36011 * C36105)) +
        (4 * C36307);
    const double C12863 =
        ((cnst5719 - ((C12865 * C28353) * cnst3)) + (4 * C28169)) -
        ((C15750 * p) * cnst3);
    const double C3331 = (cnst8018 + C28169) - ((C12863 * p) * cnst3);
    const double C37137 = C16688 * p;
    const double cnst1441 = t[205];
    const double cnst8043 =
        (((3 * cnst1441) - ((C16443 * C28353) * cnst3)) - (C37137 * cnst3)) *
        de;
    const double C13365 = t[821];
    const double C13368 = t[1087];
    const double cnst8048 = ((cnst8043 * cnst3) - ((C13368 * C28353) * cnst3)) +
                            ((3 * C13365) * cnst2);
    const double C36317 = t[157];
    const double C29446 = ((C36237 - ((C29431 * C28166) * cnst4)) -
                           ((C30392 * C36088) * cnst50)) +
                          (4 * C36317);
    const double C28292 =
        (-(((C15750 * C28176) * cnst4) + ((C29446 * C36094) * cnst50))) * p;
    const double cnst1292 = t[173];
    const double C13633 =
        ((cnst5761 - ((C15914 * C28353) * cnst3)) + (2 * cnst1292)) -
        (C28292 * cnst3);
    const double C3672 = (cnst8048 + C28209) - ((C13633 * p) * cnst3);
    const double C210 = (C3672 + (zAB * C3331)) + (xAB * C1669);
    gx[119] += (((cnst7801 * C210) - (cnst7801 * C217)) - (cnst7801 * C462)) +
               (cnst7801 * C469);
    const double C2824 = t[1083];
    const double C1099 = C2823 + (yAB * C2824);
    const double C2815 = t[1086];
    const double C1092 = C2814 + (yAB * C2815);
    const double C4870 = t[836];
    const double C1057 =
        (C3680 + (xAB * C3545)) + (xAB * (C3545 + (xAB * C4870)));
    const double C4855 = t[822];
    const double C1050 =
        (C3672 + (xAB * C3529)) + (xAB * (C3529 + (xAB * C4855)));
    gx[99] += (((cnst7801 * C1050) - (cnst7801 * C1057)) - (cnst7801 * C1092)) +
              (cnst7801 * C1099);
    const double C2272 = C4371 + (yAB * C4288);
    const double C4522 = t[747];
    gx[51] += (3 * ((C4522 + (yAB * C4280)) + (xAB * C2272))) -
              ((1.5 * C455) + (1.5 * C203));
    const double C2625 = t[748];
    const double C2626 = t[276];
    gx[11] += (3 * (C2625 + (zAB * C2626))) - ((1.5 * C875) + (1.5 * C833));
    const double C19165 = t[1136];
    const double C36163 = t[1138];
    const double C36336 = t[246];
    const double C22116 =
        ((C36222 - ((C19165 * C28171) * cnst4)) - (C36016 * C36163)) +
        (4 * C36336);
    const double C28504 = t[260];
    const double cnst4498 = t[905];
    const double C19199 =
        ((cnst4498 - ((C19165 * C28354) * cnst3)) + (4 * C28504)) -
        ((C22116 * p) * cnst3);
    const double C36342 = t[245];
    const double C32243 = ((C36240 - ((C32006 * C28171) * cnst4)) -
                           ((C32828 * C36092) * cnst50)) +
                          (4 * C36342);
    const double cnst8133 =
        ((-(((C22116 * C28166) * cnst4) + ((C32243 * C36088) * cnst50))) * p) *
        cnst3;
    const double cnst4536 = t[917];
    const double cnst5268 = t[1135];
    const double C28507 =
        (((cnst4536 - ((C21918 * C28354) * cnst3)) + (2 * cnst5268)) -
         cnst8133) *
        p;
    const double C359 =
        ((yAB * C7675) - (((C19199 * C28353) + C28507) * cnst3)) +
        (yAB * C5710);
    const double C7242 = t[653];
    const double C317 =
        (C7242 + (xAB * C7578)) + (xAB * (C7578 + (xAB * C7586)));
    const double C5403 = t[654];
    const double C107 = C5403 + (yAB * C5404);
    const double C38117 = t[354];
    const double C15777 = (4 * C38117) - (((C15746 * C28166) * cnst4) +
                                          ((C29427 * C38078) * cnst29));
    const double cnst8157 = (C15777 * de) * cnst3;
    const double C36335 = t[355];
    const double C20868 =
        (4 * C36335) - (((C18063 * C28166) * cnst4) + (C36011 * C36159));
    const double C36343 = t[357];
    const double C31807 = (4 * C36343) - (((C31793 * C28166) * cnst4) +
                                          ((C32735 * C36088) * cnst50));
    const double C38128 = t[359];
    const double C29442 = (4 * C38128) - (((C29427 * C28166) * cnst4) +
                                          ((C30388 * C38078) * cnst29));
    const double C36211 = (C29442 * C36008) * cnst63;
    const double C28569 = ((C36211 - ((C20868 * C28171) * cnst4)) -
                           ((C31807 * C36092) * cnst50)) *
                          p;
    const double C28682 = C28569 * cnst3;
    const double C7143 =
        ((4 * cnst5702) - ((C18111 * C28353) * cnst3)) -
        ((((cnst8157 - ((C20868 * C28354) * cnst3)) - C28682) * p) * cnst3);
    const double C65 =
        (C7143 + (xAB * C7144)) + (xAB * (C7144 + (xAB * C7152)));
    gy[120] += (((cnst7801 * C65) - (cnst7801 * C107)) - (cnst7801 * C317)) +
               (cnst7801 * C359);
    const double C19031 = t[581];
    const double C7554 =
        (((cnst5574 - ((C19030 * C28354) * cnst3)) + (C19031 * cnst3)) +
         C28495) -
        (C36012 * cnst6563);
    const double cnst3545 = t[642];
    const double C7643 =
        (((cnst5587 - ((C19032 * C28354) * cnst3)) + (3 * cnst3545)) + C28504) -
        ((C19199 * p) * cnst3);
    const double C5692 = C7643 + (yAB * C7554);
    const double C28518 = t[244];
    const double cnst3551 = t[644];
    const double C7826 =
        (((cnst6265 - ((C19015 * C28354) * cnst3)) + (1.5 * cnst3551)) +
         C28518) -
        (C28507 * cnst3);
    const double C5798 = C7826 + (yAB * C7546);
    const double C429 = C5798 + (xAB * C5692);
    const double C18984 = t[1122];
    const double C7538 =
        (C28495 - ((C18984 * C28353) * cnst3)) - (p * cnst5225);
    const double C28584 = t[643];
    const double C19183 = -(((C19182 * C28353) + C28584) * cnst3);
    const double C28684 = t[646];
    const double C19184 = (C28504 - (C28353 * cnst5268)) - C28684;
    const double C7627 =
        (C28504 - ((C19183 * C28353) * cnst3)) - ((C19184 * p) * cnst3);
    const double C5683 = C7627 + (yAB * C7538);
    const double C28688 = t[651];
    const double C7818 =
        (((C19183 * cnst2) - ((C19184 * C28353) * cnst3)) + C28518) -
        ((((cnst5268 - ((C21288 * C28353) * cnst3)) - C28688) * p) * cnst3);
    const double C5790 = C7818 + (yAB * C7530);
    const double C422 = C5790 + (xAB * C5683);
    const double C28453 = t[376];
    const double C28634 = t[583];
    const double C7118 =
        ((cnst5556 - ((C18143 * C28354) * cnst3)) + C28453) - C28634;
    const double C5386 = C7211 + (yAB * C7118);
    const double C28452 = t[382];
    const double C28633 = t[589];
    const double C7110 =
        ((cnst6230 - ((C18127 * C28354) * cnst3)) + C28452) - C28633;
    const double C28485 = t[373];
    const double C28645 = t[652];
    const double C7394 =
        (((cnst6246 - ((C18128 * C28354) * cnst3)) + cnst5702) + C28485) -
        C28645;
    const double C177 = (C7394 + (yAB * C7110)) + (xAB * C5386);
    const double cnst5251 = t[1130];
    const double C18079 =
        (cnst5251 - ((C18096 * C28353) * cnst3)) - (C36012 * C28452);
    const double C28556 = t[248];
    const double cnst8269 =
        (((C28556 - (C28353 * cnst5251)) - (C36012 * C28453)) * cnst3) -
        ((C18079 * C28353) * cnst3);
    const double C18061 =
        ((3 * C28453) - ((C18080 * C28353) * cnst3)) - (C36012 * C28451);
    const double C7101 = (cnst8269 + C28453) - ((C18061 * p) * cnst3);
    const double C5377 = C7195 + (yAB * C7101);
    const double C18062 =
        ((4 * C28452) - ((C18063 * C28353) * cnst3)) - ((C20868 * p) * cnst3);
    const double C7093 =
        ((((3 * C18079) * cnst2) - ((C18061 * C28353) * cnst3)) + C28452) -
        ((C18062 * p) * cnst3);
    const double cnst8306 =
        ((((2 * cnst3328) - ((C20927 * C28353) * cnst3)) - C28682) * p) * cnst3;
    const double C7386 =
        ((((3 * C18359) * cnst2) - ((C18361 * C28353) * cnst3)) + C28485) -
        cnst8306;
    const double C170 = (C7386 + (yAB * C7093)) + (xAB * C5377);
    gy[104] += (((cnst7801 * C170) - (cnst7801 * C177)) - (cnst7801 * C422)) +
               (cnst7801 * C429);
    const double C849 = C5798 + (yAB * C6302);
    const double C842 = C5790 + (yAB * C6294);
    const double C807 =
        (C7394 + (xAB * C7211)) + (xAB * (C7211 + (xAB * C8410)));
    const double C800 =
        (C7386 + (xAB * C7195)) + (xAB * (C7195 + (xAB * C8395)));
    gy[24] += (((cnst7801 * C800) - (cnst7801 * C807)) - (cnst7801 * C842)) +
              (cnst7801 * C849);
    const double C7739 = t[1155];
    const double C5746 = C7739 + (zAB * C7554);
    const double C5846 = t[1148];
    const double C471 = C5846 + (xAB * C5746);
    const double C7723 = t[1150];
    const double C5737 = C7723 + (zAB * C7538);
    const double C5838 = t[1128];
    const double C464 = C5838 + (xAB * C5737);
    const double C5440 = C7307 + (zAB * C7118);
    const double C28488 = t[591];
    const double C28656 = t[592];
    const double C7442 =
        ((cnst7026 - ((C18643 * C28354) * cnst3)) + C28488) - C28656;
    const double C219 = (C7442 + (zAB * C7110)) + (xAB * C5440);
    const double C5431 = C7291 + (zAB * C7101);
    const double C28571 =
        (-(((C20868 * C28176) * cnst4) + ((C31807 * C36094) * cnst50))) * p;
    const double cnst8357 =
        (((2 * cnst2312) - ((C21014 * C28353) * cnst3)) - (C28571 * cnst3)) * p;
    const double C7434 =
        ((((3 * C18547) * cnst2) - ((C18549 * C28353) * cnst3)) + C28488) -
        (cnst8357 * cnst3);
    const double C212 = (C7434 + (zAB * C7093)) + (xAB * C5431);
    gy[119] += (((cnst7801 * C212) - (cnst7801 * C219)) - (cnst7801 * C464)) +
               (cnst7801 * C471);
    const double C6585 = t[1157];
    const double C1101 = C6585 + (yAB * C6586);
    const double C6576 = t[1152];
    const double C1094 = C6576 + (yAB * C6577);
    const double C1059 =
        (C7442 + (xAB * C7307)) + (xAB * (C7307 + (xAB * C8632)));
    const double C1052 =
        (C7434 + (xAB * C7291)) + (xAB * (C7291 + (xAB * C8617)));
    gy[99] += (((cnst7801 * C1052) - (cnst7801 * C1059)) - (cnst7801 * C1094)) +
              (cnst7801 * C1101);
    const double C19709 = t[235];
    const double C28523 = C19709 * cnst2;
    const double C28616 =
        (-(((C22116 * C28176) * cnst4) + ((C32243 * C36094) * cnst50))) * p;
    const double C22147 = t[1145];
    const double cnst1921 = t[261];
    const double C19726 =
        ((cnst6668 - ((C22147 * C28354) * cnst3)) + (2 * cnst1921)) -
        (C28616 * cnst3);
    const double cnst3600 = t[655];
    const double C7922 =
        (((cnst5608 - ((C19400 * C28354) * cnst3)) + (3 * cnst3600)) + C28523) -
        ((C19726 * p) * cnst3);
    const double C513 = (C7922 + (zAB * C7643)) + (yAB * C5746);
    const double C28609 = t[237];
    const double cnst8405 =
        C28523 - (((-(((C19709 * C28353) + C28609) * cnst3)) * C28353) * cnst3);
    const double C22017 = t[236];
    const double C28701 = t[656];
    const double C7914 =
        cnst8405 -
        ((((C28523 - ((C22017 * C28353) * cnst3)) - C28701) * p) * cnst3);
    const double C506 = (C7914 + (zAB * C7627)) + (yAB * C5737);
    const double C261 = C5588 + (yAB * C5440);
    const double C254 = C5580 + (yAB * C5431);
    gy[109] += (((cnst7801 * C254) - (cnst7801 * C261)) - (cnst7801 * C506)) +
               (cnst7801 * C513);
    const double C6874 = t[1156];
    const double C1353 = (C7922 + (yAB * C7739)) + (yAB * C6874);
    const double C6865 = t[1151];
    const double C1346 = (C7914 + (yAB * C7723)) + (yAB * C6865);
    const double C8890 = t[891];
    const double C1311 =
        (C7490 + (xAB * C8535)) + (xAB * (C8535 + (xAB * C8890)));
    const double C8875 = t[896];
    const double C1304 =
        (C7482 + (xAB * C8520)) + (xAB * (C8520 + (xAB * C8875)));
    gy[49] += (((cnst7801 * C1304) - (cnst7801 * C1311)) - (cnst7801 * C1346)) +
              (cnst7801 * C1353);
    const double C6025 = C8118 + (yAB * C8034);
    const double C8276 = t[774];
    gy[53] += (3 * ((C8276 + (yAB * C8026)) + (xAB * C6025))) -
              ((1.5 * C450) + (1.5 * C198));
    const double C6378 = t[775];
    const double C6379 = t[370];
    gy[13] += (3 * (C6378 + (zAB * C6379))) - ((1.5 * C870) + (1.5 * C828));
    const double C38119 = t[318];
    const double C22127 = (4 * C38119) - (((C16975 * C28171) * cnst4) +
                                          ((C29828 * C38082) * cnst29));
    const double cnst8459 = (C22127 * de) * cnst3;
    const double C36352 = t[608];
    const double C27177 =
        (4 * C36352) - (((C24226 * C28171) * cnst4) + (C36016 * C36184));
    const double C36358 = t[607];
    const double C34567 = (4 * C36358) - (((C34330 * C28171) * cnst4) +
                                          ((C35150 * C36092) * cnst50));
    const double C38122 = t[289];
    const double C29938 = (4 * C38122) - (((C29828 * C28171) * cnst4) +
                                          ((C30470 * C38082) * cnst29));
    const double C36224 = (C29938 * C36008) * cnst63;
    const double C28886 = ((C36224 - ((C27177 * C28176) * cnst4)) -
                           ((C34567 * C36094) * cnst50)) *
                          p;
    const double C28972 = C28886 * cnst3;
    const double C24290 = t[912];
    const double C11468 =
        ((4 * C28790) - ((C24290 * C28354) * cnst3)) -
        ((((cnst8459 - ((C27177 * C28358) * cnst3)) - C28972) * p) * cnst3);
    const double C9490 = t[914];
    const double C375 = (C11468 + (yAB * C11469)) + (yAB * C9490);
    const double C11036 = t[795];
    const double C11372 = t[604];
    const double C333 =
        (C11036 + (xAB * C11372)) + (xAB * (C11372 + (xAB * C11380)));
    const double C81 =
        ((xAB * C10940) - (((C23220 * C28354) + C28730) * cnst3)) +
        (xAB * (C10940 + (xAB * C10948)));
    const double C9183 = t[796];
    const double C9184 = t[926];
    const double C123 = C9183 + (yAB * C9184);
    gz[121] += (((cnst7801 * C81) - (cnst7801 * C123)) - (cnst7801 * C333)) +
               (cnst7801 * C375);
    const double C24091 = t[407];
    const double C11316 =
        (((C24091 * cnst3) - ((C24092 * C28354) * cnst3)) + C28765) -
        (C36012 * cnst6080);
    const double C9508 = C11501 + (zAB * C11316);
    const double C28774 = t[618];
    const double C24260 =
        ((4 * C28774) - ((C24226 * C28354) * cnst3)) - ((C27177 * p) * cnst3);
    const double cnst4019 = t[779];
    const double C11405 =
        (((3 * cnst4019) - ((C24093 * C28354) * cnst3)) + C28774) -
        ((C24260 * p) * cnst3);
    const double C24770 = t[599];
    const double C28793 = C24770 * cnst2;
    const double cnst3488 = t[620];
    const double cnst8535 =
        ((((2 * cnst3488) - ((C27207 * C28354) * cnst3)) - C28972) * p) * cnst3;
    const double cnst4094 = t[797];
    const double C11684 =
        (((3 * cnst4094) - ((C24461 * C28354) * cnst3)) + C28793) - cnst8535;
    const double C515 = (C11684 + (zAB * C11405)) + (yAB * C9508);
    const double C24045 = t[958];
    const double C11300 =
        (C28765 - ((C24045 * C28353) * cnst3)) - (p * cnst4668);
    const double C9499 = C11485 + (zAB * C11300);
    const double C28854 = t[780];
    const double C24244 = -(((C24243 * C28353) + C28854) * cnst3);
    const double C28948 = t[783];
    const double cnst3401 = t[598];
    const double C24245 = (C28774 - (C28353 * cnst3401)) - C28948;
    const double C11389 =
        (C28774 - ((C24244 * C28353) * cnst3)) - ((C24245 * p) * cnst3);
    const double C28879 = t[601];
    const double cnst8559 =
        C28793 - (((-(((C24770 * C28353) + C28879) * cnst3)) * C28353) * cnst3);
    const double C27078 = t[600];
    const double C28956 = t[793];
    const double C11676 =
        cnst8559 -
        ((((C28793 - ((C27078 * C28353) * cnst3)) - C28956) * p) * cnst3);
    const double C508 = (C11676 + (zAB * C11389)) + (yAB * C9499);
    const double C28722 = t[412];
    const double cnst59 = t[19];
    const double C23140 =
        (cnst59 - ((C23157 * C28353) * cnst3)) - (C36012 * C28722);
    const double C28723 = t[69];
    const double C28826 = t[406];
    const double cnst8576 =
        (((C28826 - (C28353 * cnst59)) - (C36012 * C28723)) * cnst3) -
        ((C23140 * C28353) * cnst3);
    const double C23122 =
        ((3 * C28723) - ((C23141 * C28353) * cnst3)) - (C36012 * C28721);
    const double C10863 = (cnst8576 + C28723) - ((C23122 * p) * cnst3);
    const double C9193 = C11053 + (zAB * C10863);
    const double C256 = C9342 + (yAB * C9193);
    const double C28904 = t[409];
    const double C10880 = (C28723 - ((C23204 * C28354) * cnst3)) - C28904;
    const double C9202 = C11069 + (zAB * C10880);
    const double C263 = C9350 + (yAB * C9202);
    gz[109] += (((cnst7801 * C256) - (cnst7801 * C263)) - (cnst7801 * C508)) +
               (cnst7801 * C515);
    const double C10636 = t[968];
    const double C1355 = (C11684 + (yAB * C11501)) + (yAB * C10636);
    const double C10627 = t[973];
    const double C1348 = (C11676 + (yAB * C11485)) + (yAB * C10627);
    const double C12637 = t[971];
    const double C1306 =
        (C11244 + (xAB * C12282)) + (xAB * (C12282 + (xAB * C12637)));
    const double C12652 = t[965];
    const double C1313 =
        (C11252 + (xAB * C12297)) + (xAB * (C12297 + (xAB * C12652)));
    gz[49] += (((cnst7801 * C1306) - (cnst7801 * C1313)) - (cnst7801 * C1348)) +
              (cnst7801 * C1355);
    const double C9454 = C11405 + (yAB * C11316);
    const double cnst8630 =
        ((-(((C27177 * C28166) * cnst4) + ((C34567 * C36088) * cnst50))) * p) *
        cnst3;
    const double C28777 =
        (((2 * cnst3401) - ((C26979 * C28354) * cnst3)) - cnst8630) * p;
    const double C28788 = t[605];
    const double cnst4023 = t[781];
    const double C11588 =
        (((1.5 * cnst4023) - ((C24076 * C28354) * cnst3)) + C28788) -
        (C28777 * cnst3);
    const double C9560 = C11588 + (yAB * C11308);
    const double C431 = C9560 + (xAB * C9454);
    const double C9445 = C11389 + (yAB * C11300);
    const double C28953 = t[788];
    const double C11580 =
        (((C24244 * cnst2) - ((C24245 * C28353) * cnst3)) + C28788) -
        ((((cnst3401 - ((C26349 * C28353) * cnst3)) - C28953) * p) * cnst3);
    const double C9552 = C11580 + (yAB * C11292);
    const double C424 = C9552 + (xAB * C9445);
    const double C9148 = C10973 + (yAB * C10880);
    const double C28903 = t[414];
    const double C10872 = (C28722 - ((C23188 * C28354) * cnst3)) - C28903;
    const double C28755 = t[626];
    const double C28912 = t[789];
    const double C11156 =
        ((cnst6105 - ((C23189 * C28354) * cnst3)) + C28755) - C28912;
    const double C179 = (C11156 + (yAB * C10872)) + (xAB * C9148);
    const double C9139 = C10957 + (yAB * C10863);
    const double C36351 = t[400];
    const double C25929 =
        (4 * C36351) - (((C23124 * C28166) * cnst4) + (C36011 * C36182));
    const double C23123 =
        ((4 * C28722) - ((C23124 * C28353) * cnst3)) - ((C25929 * p) * cnst3);
    const double C10855 =
        ((((3 * C23140) * cnst2) - ((C23122 * C28353) * cnst3)) + C28722) -
        ((C23123 * p) * cnst3);
    const double C36359 = t[402];
    const double C34135 = (4 * C36359) - (((C34121 * C28166) * cnst4) +
                                          ((C35057 * C36088) * cnst50));
    const double C28839 =
        (-(((C25929 * C28171) * cnst4) + ((C34135 * C36092) * cnst50))) * p;
    const double cnst8702 =
        (((2 * cnst2502) - ((C25988 * C28353) * cnst3)) - (C28839 * cnst3)) * p;
    const double C11148 =
        ((((3 * C23420) * cnst2) - ((C23422 * C28353) * cnst3)) + C28755) -
        (cnst8702 * cnst3);
    const double C172 = (C11148 + (yAB * C10855)) + (xAB * C9139);
    gz[104] += (((cnst7801 * C172) - (cnst7801 * C179)) - (cnst7801 * C424)) +
               (cnst7801 * C431);
    const double C851 = C9560 + (yAB * C10064);
    const double C844 = C9552 + (yAB * C10056);
    const double C809 =
        (C11156 + (xAB * C10973)) + (xAB * (C10973 + (xAB * C12172)));
    const double C802 =
        (C11148 + (xAB * C10957)) + (xAB * (C10957 + (xAB * C12157)));
    gz[24] += (((cnst7801 * C802) - (cnst7801 * C809)) - (cnst7801 * C844)) +
              (cnst7801 * C851);
    const double C28778 = t[923];
    const double C368 =
        ((yAB * C11453) - (((C24290 * C28353) + C28778) * cnst3)) +
        (yAB * C9481);
    const double C11020 = t[404];
    const double C326 =
        (C11020 + (xAB * C11356)) + (xAB * (C11356 + (xAB * C11364)));
    const double C9174 = t[405];
    const double C116 = C9174 + (yAB * C9175);
    const double C28841 = ((C36211 - ((C25929 * C28176) * cnst4)) -
                           ((C34135 * C36094) * cnst50)) *
                          p;
    const double C28943 = C28841 * cnst3;
    const double C10922 =
        ((4 * C28757) - ((C23220 * C28353) * cnst3)) -
        ((((cnst8157 - ((C25929 * C28358) * cnst3)) - C28943) * p) * cnst3);
    const double C74 =
        (C10922 + (xAB * C10923)) + (xAB * (C10923 + (xAB * C10931)));
    gz[123] += (((cnst7801 * C74) - (cnst7801 * C116)) - (cnst7801 * C326)) +
               (cnst7801 * C368);
    const double C9608 = t[946];
    const double C473 = C9608 + (xAB * C9508);
    const double C9600 = t[963];
    const double C466 = C9600 + (xAB * C9499);
    const double C28758 = t[416];
    const double C28922 = t[417];
    const double C11204 = (C28758 - ((C23704 * C28354) * cnst3)) - C28922;
    const double C221 = (C11204 + (zAB * C10872)) + (xAB * C9202);
    const double cnst8776 =
        ((((2 * cnst3534) - ((C26075 * C28353) * cnst3)) - C28943) * p) * cnst3;
    const double C11196 =
        ((((3 * C23608) * cnst2) - ((C23610 * C28353) * cnst3)) + C28758) -
        cnst8776;
    const double C214 = (C11196 + (zAB * C10855)) + (xAB * C9193);
    gz[119] += (((cnst7801 * C214) - (cnst7801 * C221)) - (cnst7801 * C466)) +
               (cnst7801 * C473);
    const double C10347 = t[969];
    const double C1103 = C10347 + (yAB * C10348);
    const double C10338 = t[974];
    const double C1096 = C10338 + (yAB * C10339);
    const double C1061 =
        (C11204 + (xAB * C11069)) + (xAB * (C11069 + (xAB * C12394)));
    const double C1054 =
        (C11196 + (xAB * C11053)) + (xAB * (C11053 + (xAB * C12379)));
    gz[99] += (((cnst7801 * C1054) - (cnst7801 * C1061)) - (cnst7801 * C1096)) +
              (cnst7801 * C1103);
    const double C1930 = C3881 + (yAB * C3792);
    const double cnst8811 = ((C36224 - ((C17038 * C28166) * cnst4)) -
                             ((C29887 * C36088) * cnst50)) *
                            p;
    const double C28228 =
        (((2 * cnst2980) - ((C16836 * C28354) * cnst3)) - (cnst8811 * cnst3)) *
        p;
    const double C28387 = C28228 * cnst3;
    const double C28239 = t[286];
    const double C2036 =
        ((((1.5 * cnst2981) - ((C13849 * C28354) * cnst3)) + C28239) - C28387) +
        (yAB * C3784);
    const double C427 = C2036 + (xAB * C1930);
    const double C1921 = C3865 + (yAB * C3776);
    const double C37179 = t[983];
    const double cnst8825 =
        ((((C37192 - ((C17020 * C28353) * cnst3)) - C37179) * de) * cnst3) -
        ((C14024 * C28353) * cnst3);
    const double C28418 = t[985];
    const double cnst8833 =
        ((((cnst4076 - ((C16194 * C28353) * cnst3)) + cnst2980) - C28418) * p) *
        cnst3;
    const double C2028 =
        (((cnst8825 + (C14022 * cnst2)) + C28239) - cnst8833) + (yAB * C3768);
    const double C420 = C2028 + (xAB * C1921);
    const double C1615 = C3433 + (yAB * C3339);
    const double C37132 = C16659 * p;
    const double cnst1169 = t[152];
    const double cnst8845 =
        (((3 * cnst1169) - ((C16176 * C28353) * cnst3)) - (C37132 * cnst3)) *
        de;
    const double C13171 = t[1065];
    const double C13174 = t[1074];
    const double cnst8850 = ((cnst8845 * cnst3) - ((C13174 * C28353) * cnst3)) +
                            ((3 * C13171) * cnst2);
    const double C28290 =
        (-(((C15750 * C28171) * cnst4) + ((C29446 * C36092) * cnst50))) * p;
    const double cnst1428 = t[200];
    const double C13543 =
        ((cnst5962 - ((C15827 * C28353) * cnst3)) + (2 * cnst1428)) -
        (C28290 * cnst3);
    const double C28206 = t[156];
    const double C3624 = (cnst8850 + C28206) - ((C13543 * p) * cnst3);
    const double C168 = (C3624 + (yAB * C3331)) + (xAB * C1615);
    const double C1624 = C3449 + (yAB * C3356);
    const double C28366 = t[986];
    const double C3632 =
        ((cnst5564 - ((C12933 * C28354) * cnst3)) + C28206) - C28366;
    const double C175 = (C3632 + (yAB * C3348)) + (xAB * C1624);
    gx[104] += (((cnst7801 * C168) - (cnst7801 * C175)) - (cnst7801 * C420)) +
               (cnst7801 * C427);
    const double C847 = C2036 + (yAB * C2540);
    const double C840 = C2028 + (yAB * C2532);
    const double C798 =
        (C3624 + (xAB * C3433)) + (xAB * (C3433 + (xAB * C4633)));
    const double C805 =
        (C3632 + (xAB * C3449)) + (xAB * (C3449 + (xAB * C4648)));
    gx[24] += (((cnst7801 * C798) - (cnst7801 * C805)) - (cnst7801 * C840)) +
              (cnst7801 * C847);
    const double C3944 =
        ((4 * C28241) - ((C14069 * C28354) * cnst3)) -
        (((-(((C17038 * C28358) + C28337) * cnst3)) * p) * cnst3);
    const double C371 = (C3944 + (yAB * C3945)) + (yAB * C1966);
    const double C3512 = t[991];
    const double C329 =
        (C3512 + (xAB * C3848)) + (xAB * (C3848 + (xAB * C3856)));
    const double C1659 = t[992];
    const double C119 = C1659 + (yAB * C1660);
    const double C12964 = t[1091];
    const double C77 =
        ((xAB * C3416) - (((C12964 * C28354) + C28181) * cnst3)) +
        (xAB * (C3416 + (xAB * C3424)));
    gx[121] += (((cnst7801 * C77) - (cnst7801 * C119)) - (cnst7801 * C329)) +
               (cnst7801 * C371);
    const double cnst8925 = (((4 * C37192) - ((C16975 * C28354) * cnst3)) -
                             ((C22127 * p) * cnst3)) *
                            de;
    const double cnst8926 = cnst8925 * cnst3;
    const double C357 =
        (((cnst8926 - ((C14039 * C28353) * cnst3)) - C28387) + (yAB * C3913)) +
        (yAB * C1948);
    const double C3480 = t[987];
    const double C315 =
        (C3480 + (xAB * C3816)) + (xAB * (C3816 + (xAB * C3824)));
    const double C1641 = t[988];
    const double C105 = C1641 + (yAB * C1642);
    const double cnst8945 =
        ((-(((C15746 * C28354) + C37132) * cnst3)) * de) * cnst3;
    const double C3381 =
        ((cnst8945 - ((C12916 * C28353) * cnst3)) + (4 * cnst5564)) -
        (((-(((C15750 * C28354) + C28290) * cnst3)) * p) * cnst3);
    const double C63 =
        (C3381 + (xAB * C3382)) + (xAB * (C3382 + (xAB * C3390)));
    gx[120] += (((cnst7801 * C63) - (cnst7801 * C105)) - (cnst7801 * C315)) +
               (cnst7801 * C357);
    const double cnst8964 =
        ((-(((C16975 * C28358) + C37158) * cnst3)) * de) * cnst3;
    const double C364 =
        (((cnst8964 - ((C14069 * C28353) * cnst3)) - C28388) + (yAB * C3929)) +
        (yAB * C1957);
    const double C3496 = t[728];
    const double C322 =
        (C3496 + (xAB * C3832)) + (xAB * (C3832 + (xAB * C3840)));
    const double C1650 = t[729];
    const double C112 = C1650 + (yAB * C1651);
    const double cnst8983 =
        ((-(((C15746 * C28358) + C37137) * cnst3)) * de) * cnst3;
    const double C3398 =
        ((cnst8983 - ((C12964 * C28353) * cnst3)) + (4 * C28208)) -
        (((-(((C15750 * C28358) + C28292) * cnst3)) * p) * cnst3);
    const double C70 =
        (C3398 + (xAB * C3399)) + (xAB * (C3399 + (xAB * C3407)));
    gx[123] += (((cnst7801 * C70) - (cnst7801 * C112)) - (cnst7801 * C322)) +
               (cnst7801 * C364);
    const double C19229 = t[1160];
    const double C366 =
        ((yAB * C7691) - (((C19229 * C28353) + C28508) * cnst3)) +
        (yAB * C5719);
    const double C7258 = t[1001];
    const double C324 =
        (C7258 + (xAB * C7594)) + (xAB * (C7594 + (xAB * C7602)));
    const double C5412 = t[1002];
    const double C114 = C5412 + (yAB * C5413);
    const double C7160 =
        ((4 * C28487) - ((C18159 * C28353) * cnst3)) -
        (((-(((C20868 * C28358) + C28571) * cnst3)) * p) * cnst3);
    const double C72 =
        (C7160 + (xAB * C7161)) + (xAB * (C7161 + (xAB * C7169)));
    gy[123] += (((cnst7801 * C72) - (cnst7801 * C114)) - (cnst7801 * C324)) +
               (cnst7801 * C366);
    const double C7706 =
        ((cnst8964 - ((C19229 * C28354) * cnst3)) + (4 * C28520)) -
        (((-(((C22116 * C28358) + C28616) * cnst3)) * p) * cnst3);
    const double C373 = (C7706 + (yAB * C7707)) + (yAB * C5728);
    const double C7274 = t[1036];
    const double C331 =
        (C7274 + (xAB * C7610)) + (xAB * (C7610 + (xAB * C7618)));
    const double C5421 = t[1037];
    const double C121 = C5421 + (yAB * C5422);
    const double C79 =
        (((cnst8983 - ((C18159 * C28354) * cnst3)) - C28638) + (xAB * C7178)) +
        (xAB * (C7178 + (xAB * C7186)));
    gy[121] += (((cnst7801 * C79) - (cnst7801 * C121)) - (cnst7801 * C331)) +
               (cnst7801 * C373);
    const double C361 =
        ((yAB * C11437) - (((C24260 * C28353) + C28777) * cnst3)) +
        (yAB * C9472);
    const double C11004 = t[790];
    const double C319 =
        (C11004 + (xAB * C11340)) + (xAB * (C11340 + (xAB * C11348)));
    const double C9165 = t[791];
    const double C109 = C9165 + (yAB * C9166);
    const double C10905 =
        ((4 * cnst6105) - ((C23172 * C28353) * cnst3)) -
        (((-(((C25929 * C28354) + C28839) * cnst3)) * p) * cnst3);
    const double C67 =
        (C10905 + (xAB * C10906)) + (xAB * (C10906 + (xAB * C10914)));
    gz[120] += (((cnst7801 * C67) - (cnst7801 * C109)) - (cnst7801 * C319)) +
               (cnst7801 * C361);
    const double C4224 =
        (C28246 - ((C14704 * C28354) * cnst3)) - (p * cnst2114);
    const double C4403 =
        (C28257 - ((C14983 * C28354) * cnst3)) - ((C14984 * p) * cnst3);
    const double C2290 = C4403 + (zAB * C4224);
    const double C28266 = C15304 * cnst2;
    const double C28444 = t[752];
    const double C4586 =
        ((C28264 - ((C14984 * C28354) * cnst3)) + C28266) -
        ((((cnst6345 - ((C17302 * C28354) * cnst3)) - C28444) * p) * cnst3);
    const double C4311 = t[848];
    const double C2438 = C4586 + (zAB * C4311);
    const double C763 = C2438 + (yAB * C2290);
    const double C14657 = t[823];
    const double C37166 = t[163];
    const double cnst9107 =
        (((-(((C17518 * C28353) + C37166) * cnst3)) * de) * cnst3) -
        ((C14657 * C28353) * cnst3);
    const double cnst4201 = t[824];
    const double C4208 = (cnst9107 + C28246) - (p * cnst4201);
    const double C28424 = t[438];
    const double C14950 = (cnst7372 - ((C14951 * C28353) * cnst3)) - C28424;
    const double C37169 = t[431];
    const double cnst9121 =
        (((-(((C17707 * C28353) + C37169) * cnst3)) * de) * cnst3) -
        ((C14950 * C28353) * cnst3);
    const double C28422 = t[447];
    const double C14952 = ((cnst6875 - (C28353 * cnst2688)) + C28257) - C28422;
    const double C4387 = (cnst9121 + C28257) - ((C14952 * p) * cnst3);
    const double C2281 = C4387 + (zAB * C4208);
    const double C28446 = t[462];
    const double cnst9139 =
        (((-(((C17954 * C28353) + C37173) * cnst3)) * de) * cnst3) -
        ((((cnst6946 - (C28353 * cnst6345)) - C28446) * C28353) * cnst3);
    const double C28427 = t[469];
    const double cnst9146 =
        ((((cnst6907 - ((C17620 * C28353) * cnst3)) + C28266) - C28427) * p) *
        cnst3;
    const double C4296 = t[844];
    const double C2430 = ((cnst9139 + C28266) - cnst9146) + (zAB * C4296);
    const double C756 = C2430 + (yAB * C2281);
    const double cnst9148 = 0.75 * C511;
    const double cnst9149 = 0.75 * C504;
    const double cnst9150 = 0.75 * C259;
    const double cnst9151 = 0.75 * C252;
    gx[59] += ((((cnst9150 - cnst9151) - cnst9149) + cnst9148) + (1.5 * C756)) -
              (1.5 * C763);
    const double C13896 = t[490];
    const double C28381 = t[297];
    const double C3808 = (C28216 - ((C13896 * C28358) * cnst3)) - C28381;
    const double C1993 = C3993 + (zAB * C3808);
    const double C28386 = t[302];
    const double C3897 = (C28225 - ((C13988 * C28358) * cnst3)) - C28386;
    const double C28394 = t[753];
    const double C4168 =
        ((C28241 - ((C14085 * C28358) * cnst3)) + C28244) - C28394;
    const double C518 = (C4168 + (zAB * C3897)) + (yAB * C1993);
    const double C12996 = t[480];
    const double C28361 = t[169];
    const double C3373 = (C28170 - ((C12996 * C28358) * cnst3)) - C28361;
    const double C1687 = C3561 + (zAB * C3373);
    const double C266 = C1834 + (yAB * C1687);
    gx[107] +=
        ((((1.5 * C266) - (cnst9150 + cnst9151)) + cnst9149) + cnst9148) -
        (1.5 * C518);
    const double C1393 = C2438 + (zAB * C3164);
    const double C1386 = C2430 + (zAB * C3156);
    const double cnst9184 = 0.75 * C1351;
    const double cnst9185 = 0.75 * C1344;
    const double cnst9186 = 0.75 * C1309;
    const double cnst9187 = 0.75 * C1302;
    gx[39] +=
        ((((cnst9186 - cnst9187) - cnst9185) + cnst9184) + (1.5 * C1386)) -
        (1.5 * C1393);
    const double C1358 = (C4168 + (yAB * C3993)) + (yAB * C3121);
    const double C1316 =
        (C3736 + (xAB * C4788)) + (xAB * (C4788 + (xAB * C5143)));
    gx[47] +=
        ((((1.5 * C1316) - (cnst9186 + cnst9187)) + cnst9185) + cnst9184) -
        (1.5 * C1358);
    const double C4216 = t[837];
    const double C2390 =
        ((C28262 - ((C15046 * C28354) * cnst3)) - C28403) + (zAB * C4216);
    const double C721 = C2390 + (xAB * C2290);
    const double C37183 = t[767];
    const double cnst9219 =
        ((((C37195 - ((C17722 * C28353) * cnst3)) - C37183) * de) * cnst3) -
        ((C14952 * C28353) * cnst3);
    const double C28425 = t[976];
    const double cnst9227 =
        ((((cnst7388 - ((C16517 * C28353) * cnst3)) + cnst2688) - C28425) * p) *
        cnst3;
    const double C4200 = t[825];
    const double C2382 =
        (((cnst9219 + (C14950 * cnst2)) + C28262) - cnst9227) + (zAB * C4200);
    const double C714 = C2382 + (xAB * C2281);
    const double cnst9229 = 0.75 * C469;
    const double cnst9230 = 0.75 * C462;
    const double cnst9231 = 0.75 * C217;
    const double cnst9232 = 0.75 * C210;
    gx[69] += ((((cnst9231 - cnst9232) - cnst9230) + cnst9229) + (1.5 * C714)) -
              (1.5 * C721);
    const double C476 = C2092 + (xAB * C1993);
    const double C12980 = t[805];
    const double C28360 = t[175];
    const double C3365 = (C28169 - ((C12980 * C28358) * cnst3)) - C28360;
    const double C12981 = t[174];
    const double C28374 = t[977];
    const double C3688 =
        ((C28208 - ((C12981 * C28358) * cnst3)) + C28209) - C28374;
    const double C224 = (C3688 + (zAB * C3365)) + (xAB * C1687);
    gx[117] +=
        ((((1.5 * C224) - (cnst9231 + cnst9232)) + cnst9230) + cnst9229) -
        (1.5 * C476);
    const double C2876 = t[838];
    const double C1141 = C2390 + (zAB * C2876);
    const double C2868 = t[826];
    const double C1134 = C2382 + (zAB * C2868);
    const double cnst9257 = 0.75 * C1099;
    const double cnst9258 = 0.75 * C1092;
    const double cnst9259 = 0.75 * C1057;
    const double cnst9260 = 0.75 * C1050;
    gx[89] +=
        ((((cnst9259 - cnst9260) - cnst9258) + cnst9257) + (1.5 * C1134)) -
        (1.5 * C1141);
    const double C1106 = C2832 + (yAB * C2833);
    const double C1064 =
        (C3688 + (xAB * C3561)) + (xAB * (C3561 + (xAB * C4885)));
    gx[97] +=
        ((((1.5 * C1064) - (cnst9259 + cnst9260)) + cnst9258) + cnst9257) -
        (1.5 * C1106);
    const double C7770 = t[730];
    const double C611 = (C7770 + (yAB * C8103)) + (yAB * C6016);
    const double C7338 = t[361];
    const double C569 =
        (C7338 + (xAB * C8010)) + (xAB * (C8010 + (xAB * C8018)));
    const double cnst9282 = 0.75 * C359;
    const double cnst9283 = 0.75 * C317;
    const double cnst9284 = 0.75 * C107;
    const double cnst9285 = 0.75 * C65;
    gy[70] += ((((cnst9284 - cnst9285) - cnst9283) + cnst9282) + (1.5 * C569)) -
              (1.5 * C611);
    const double C5763 = t[731];
    const double C401 = C5763 + (zAB * C5764);
    const double C5457 = t[362];
    const double C149 = C5457 + (zAB * C5458);
    gy[110] +=
        ((((1.5 * C149) - (cnst9284 + cnst9285)) + cnst9283) + cnst9282) -
        (1.5 * C401);
    const double cnst4456 = t[892];
    const double C7986 =
        ((cnst7288 - ((C19843 * C28354) * cnst3)) + C28525) - (p * cnst4456);
    const double C8073 = t[893];
    const double C5998 = C8073 + (yAB * C7986);
    const double C7978 = t[867];
    const double C8252 = t[872];
    const double C681 = (C8252 + (yAB * C7978)) + (xAB * C5998);
    const double C19797 = t[878];
    const double C7970 =
        (C28525 - ((C19797 * C28353) * cnst3)) - (p * cnst4408);
    const double C8058 = t[897];
    const double C5989 = C8058 + (yAB * C7970);
    const double C7962 = t[881];
    const double C8244 = t[888];
    const double C674 = (C8244 + (yAB * C7962)) + (xAB * C5989);
    const double cnst9315 = 0.75 * C429;
    const double cnst9316 = 0.75 * C422;
    const double cnst9317 = 0.75 * C177;
    const double cnst9318 = 0.75 * C170;
    gy[54] += ((((cnst9317 - cnst9318) - cnst9316) + cnst9315) + (1.5 * C674)) -
              (1.5 * C681);
    const double C19062 = t[564];
    const double C28659 = t[257];
    const double C7570 = (C28495 - ((C19062 * C28358) * cnst3)) - C28659;
    const double C19150 = t[851];
    const double C28661 = t[263];
    const double C7659 = (C28504 - ((C19150 * C28358) * cnst3)) - C28661;
    const double C5701 = C7659 + (yAB * C7570);
    const double C28665 = t[247];
    const double C5806 =
        ((C28518 - ((C19134 * C28358) * cnst3)) - C28665) + (yAB * C7562);
    const double C436 = C5806 + (xAB * C5701);
    const double C18191 = t[556];
    const double C28637 = t[379];
    const double C7135 = (C28453 - ((C18191 * C28358) * cnst3)) - C28637;
    const double C5395 = C7227 + (yAB * C7135);
    const double C28636 = t[384];
    const double C7127 = (C28452 - ((C18175 * C28358) * cnst3)) - C28636;
    const double C28655 = t[374];
    const double C7402 = (C28485 - ((C18310 * C28358) * cnst3)) - C28655;
    const double C184 = (C7402 + (yAB * C7127)) + (xAB * C5395);
    gy[102] +=
        ((((1.5 * C184) - (cnst9317 + cnst9318)) + cnst9316) + cnst9315) -
        (1.5 * C436);
    const double C6351 = t[873];
    const double C891 = C6351 + (zAB * C6352);
    const double C6342 = t[889];
    const double C884 = C6342 + (zAB * C6343);
    const double cnst9357 = 0.75 * C849;
    const double cnst9358 = 0.75 * C842;
    const double cnst9359 = 0.75 * C807;
    const double cnst9360 = 0.75 * C800;
    gy[14] += ((((cnst9359 - cnst9360) - cnst9358) + cnst9357) + (1.5 * C884)) -
              (1.5 * C891);
    const double C856 = C5806 + (yAB * C6310);
    const double C814 =
        (C7402 + (xAB * C7227)) + (xAB * (C7227 + (xAB * C8425)));
    gy[22] += ((((1.5 * C814) - (cnst9359 + cnst9360)) + cnst9358) + cnst9357) -
              (1.5 * C856);
    const double C8165 = ((cnst7298 - ((C20113 * C28354) * cnst3)) + C28536) -
                         ((C20114 * p) * cnst3);
    const double C6052 = C8165 + (zAB * C7986);
    const double C6152 = (((cnst7782 - ((C20174 * C28354) * cnst3)) + C28541) -
                          (C28542 * cnst3)) +
                         (zAB * C7978);
    const double C723 = C6152 + (xAB * C6052);
    const double C28599 = t[523];
    const double C20081 = -(((C20080 * C28353) + C28599) * cnst3);
    const double C28692 = t[757];
    const double C20082 = (C28536 - (C28353 * cnst6476)) - C28692;
    const double C8149 =
        (C28536 - ((C20081 * C28353) * cnst3)) - ((C20082 * p) * cnst3);
    const double C6043 = C8149 + (zAB * C7970);
    const double C28697 = t[762];
    const double C8292 =
        (((C20081 * cnst2) - ((C20082 * C28353) * cnst3)) + C28541) -
        ((((cnst6476 - ((C21605 * C28353) * cnst3)) - C28697) * p) * cnst3);
    const double C6144 = C8292 + (zAB * C7962);
    const double C716 = C6144 + (xAB * C6043);
    const double cnst9414 = 0.75 * C471;
    const double cnst9415 = 0.75 * C464;
    const double cnst9416 = 0.75 * C219;
    const double cnst9417 = 0.75 * C212;
    gy[69] += ((((cnst9416 - cnst9417) - cnst9415) + cnst9414) + (1.5 * C716)) -
              (1.5 * C723);
    const double C5755 = C7755 + (zAB * C7570);
    const double C478 = C5854 + (xAB * C5755);
    const double C5449 = C7323 + (zAB * C7135);
    const double C28653 = t[763];
    const double C7450 =
        ((C28487 - ((C18176 * C28358) * cnst3)) + C28488) - C28653;
    const double C226 = (C7450 + (zAB * C7127)) + (xAB * C5449);
    gy[117] +=
        ((((1.5 * C226) - (cnst9416 + cnst9417)) + cnst9415) + cnst9414) -
        (1.5 * C478);
    const double C1143 = C6152 + (zAB * C6638);
    const double C1136 = C6144 + (zAB * C6630);
    const double cnst9441 = 0.75 * C1101;
    const double cnst9442 = 0.75 * C1094;
    const double cnst9443 = 0.75 * C1059;
    const double cnst9444 = 0.75 * C1052;
    gy[89] +=
        ((((cnst9443 - cnst9444) - cnst9442) + cnst9441) + (1.5 * C1136)) -
        (1.5 * C1143);
    const double C1108 = C6594 + (yAB * C6595);
    const double C1066 =
        (C7450 + (xAB * C7323)) + (xAB * (C7323 + (xAB * C8647)));
    gy[97] +=
        ((((1.5 * C1066) - (cnst9443 + cnst9444)) + cnst9442) + cnst9441) -
        (1.5 * C1108);
    const double C20422 = t[526];
    const double C28545 = C20422 * cnst2;
    const double C28712 = t[995];
    const double cnst9471 =
        ((((cnst7644 - ((C22378 * C28354) * cnst3)) + cnst3160) - C28712) * p) *
        cnst3;
    const double C8348 =
        (((cnst7316 - ((C20114 * C28354) * cnst3)) + C28543) + C28545) -
        cnst9471;
    const double C6200 = C8348 + (zAB * C8073);
    const double C765 = C6200 + (yAB * C6052);
    const double C28629 = t[530];
    const double cnst9480 =
        C28545 - (((-(((C20422 * C28353) + C28629) * cnst3)) * C28353) * cnst3);
    const double C8340 =
        cnst9480 -
        ((((C28545 - ((C22692 * C28353) * cnst3)) - C28698) * p) * cnst3);
    const double C6192 = C8340 + (zAB * C8058);
    const double C758 = C6192 + (yAB * C6043);
    const double cnst9487 = 0.75 * C513;
    const double cnst9488 = 0.75 * C506;
    const double cnst9489 = 0.75 * C261;
    const double cnst9490 = 0.75 * C254;
    gy[59] += ((((cnst9489 - cnst9490) - cnst9488) + cnst9487) + (1.5 * C758)) -
              (1.5 * C765);
    const double C19245 = t[262];
    const double C28664 = t[996];
    const double C7930 =
        ((C28520 - ((C19245 * C28358) * cnst3)) + C28523) - C28664;
    const double C520 = (C7930 + (zAB * C7659)) + (yAB * C5755);
    const double C268 = C5596 + (yAB * C5449);
    gy[107] +=
        ((((1.5 * C268) - (cnst9489 + cnst9490)) + cnst9488) + cnst9487) -
        (1.5 * C520);
    const double C6926 = t[894];
    const double C1395 = C6200 + (zAB * C6926);
    const double C6918 = t[898];
    const double C1388 = C6192 + (zAB * C6918);
    const double cnst9512 = 0.75 * C1353;
    const double cnst9513 = 0.75 * C1346;
    const double cnst9514 = 0.75 * C1311;
    const double cnst9515 = 0.75 * C1304;
    gy[39] +=
        ((((cnst9514 - cnst9515) - cnst9513) + cnst9512) + (1.5 * C1388)) -
        (1.5 * C1395);
    const double C1360 = (C7930 + (yAB * C7755)) + (yAB * C6883);
    const double C1318 =
        (C7498 + (xAB * C8550)) + (xAB * (C8550 + (xAB * C8905)));
    gy[47] +=
        ((((1.5 * C1318) - (cnst9514 + cnst9515)) + cnst9513) + cnst9512) -
        (1.5 * C1360);
    const double C11564 = t[701];
    const double C627 = (C11564 + (yAB * C11895)) + (yAB * C9796);
    const double C11132 = t[1040];
    const double C585 =
        (C11132 + (xAB * C11804)) + (xAB * (C11804 + (xAB * C11812)));
    const double cnst9538 = 0.75 * C375;
    const double cnst9539 = 0.75 * C333;
    const double cnst9540 = 0.75 * C81;
    const double cnst9541 = 0.75 * C123;
    gz[71] += ((((cnst9541 - cnst9540) - cnst9539) + cnst9538) + (1.5 * C585)) -
              (1.5 * C627);
    const double C9543 = t[702];
    const double C417 = C9543 + (zAB * C9544);
    const double C9237 = t[1041];
    const double C165 = C9237 + (zAB * C9238);
    gz[111] +=
        ((((1.5 * C165) - (cnst9541 + cnst9540)) + cnst9539) + cnst9538) -
        (1.5 * C417);
    const double C11748 =
        (C28795 - ((C24904 * C28354) * cnst3)) - (p * cnst4886);
    const double C11927 =
        (C28806 - ((C25174 * C28354) * cnst3)) - ((C25175 * p) * cnst3);
    const double C9814 = C11927 + (zAB * C11748);
    const double C28815 = C25483 * cnst2;
    const double C28978 = t[699];
    const double C12110 =
        ((C28813 - ((C25175 * C28354) * cnst3)) + C28815) -
        ((((cnst6947 - ((C27437 * C28354) * cnst3)) - C28978) * p) * cnst3);
    const double C11835 = t[1026];
    const double C9962 = C12110 + (zAB * C11835);
    const double C767 = C9962 + (yAB * C9814);
    const double C24858 = t[1016];
    const double C11732 =
        (C28795 - ((C24858 * C28353) * cnst3)) - (p * cnst4858);
    const double C28869 = t[666];
    const double C25142 = -(((C25141 * C28353) + C28869) * cnst3);
    const double C28958 = t[705];
    const double C25143 = (C28806 - (C28353 * cnst6876)) - C28958;
    const double C11911 =
        (C28806 - ((C25142 * C28353) * cnst3)) - ((C25143 * p) * cnst3);
    const double C9805 = C11911 + (zAB * C11732);
    const double cnst9598 =
        C28815 - (((-(((C25483 * C28353) + C28899) * cnst3)) * C28353) * cnst3);
    const double C28961 = t[716];
    const double C12102 =
        cnst9598 -
        ((((C28815 - ((C27750 * C28353) * cnst3)) - C28961) * p) * cnst3);
    const double C11820 = t[1029];
    const double C9954 = C12102 + (zAB * C11820);
    const double C760 = C9954 + (yAB * C9805);
    const double cnst9605 = 0.75 * C515;
    const double cnst9606 = 0.75 * C508;
    const double cnst9607 = 0.75 * C256;
    const double cnst9608 = 0.75 * C263;
    gz[59] += ((((cnst9608 - cnst9607) - cnst9606) + cnst9605) + (1.5 * C760)) -
              (1.5 * C767);
    const double C28926 = t[616];
    const double cnst4131 = t[810];
    const double C11332 =
        ((cnst4131 - ((C24123 * C28358) * cnst3)) + C28765) - C28926;
    const double C9517 = C11517 + (zAB * C11332);
    const double C28928 = t[622];
    const double cnst4141 = t[813];
    const double C11421 =
        ((cnst4141 - ((C24211 * C28358) * cnst3)) + C28774) - C28928;
    const double C28931 = t[700];
    const double cnst4153 = t[817];
    const double C11692 =
        (((cnst4153 - ((C24306 * C28358) * cnst3)) + C28790) + C28793) - C28931;
    const double C522 = (C11692 + (zAB * C11421)) + (yAB * C9517);
    const double C28907 = t[634];
    const double cnst4115 = t[804];
    const double C10897 =
        ((cnst4115 - ((C23252 * C28358) * cnst3)) + C28723) - C28907;
    const double C9211 = C11085 + (zAB * C10897);
    const double C270 = C9358 + (yAB * C9211);
    gz[107] +=
        ((((1.5 * C270) - (cnst9608 + cnst9607)) + cnst9606) + cnst9605) -
        (1.5 * C522);
    const double C1397 = C9962 + (zAB * C10688);
    const double C1390 = C9954 + (zAB * C10680);
    const double cnst9645 = 0.75 * C1355;
    const double cnst9646 = 0.75 * C1348;
    const double cnst9647 = 0.75 * C1306;
    const double cnst9648 = 0.75 * C1313;
    gz[39] +=
        ((((cnst9648 - cnst9647) - cnst9646) + cnst9645) + (1.5 * C1390)) -
        (1.5 * C1397);
    const double C1362 = (C11692 + (yAB * C11517)) + (yAB * C10645);
    const double C1320 =
        (C11260 + (xAB * C12312)) + (xAB * (C12312 + (xAB * C12667)));
    gz[47] +=
        ((((1.5 * C1320) - (cnst9648 + cnst9647)) + cnst9646) + cnst9645) -
        (1.5 * C1362);
    const double C9760 = C11835 + (yAB * C11748);
    const double C11740 = t[1007];
    const double C12014 = t[1010];
    const double C683 = (C12014 + (yAB * C11740)) + (xAB * C9760);
    const double C9751 = C11820 + (yAB * C11732);
    const double C11724 = t[1019];
    const double C12006 = t[1022];
    const double C676 = (C12006 + (yAB * C11724)) + (xAB * C9751);
    const double cnst9672 = 0.75 * C431;
    const double cnst9673 = 0.75 * C424;
    const double cnst9674 = 0.75 * C179;
    const double cnst9675 = 0.75 * C172;
    gz[54] += ((((cnst9674 - cnst9675) - cnst9673) + cnst9672) + (1.5 * C676)) -
              (1.5 * C683);
    const double C9463 = C11421 + (yAB * C11332);
    const double C28932 = t[611];
    const double C9568 =
        (((cnst6986 - ((C24195 * C28358) * cnst3)) + C28788) - C28932) +
        (yAB * C11324);
    const double C438 = C9568 + (xAB * C9463);
    const double C9157 = C10989 + (yAB * C10897);
    const double C28906 = t[639];
    const double cnst4337 = t[858];
    const double C10889 =
        ((cnst4337 - ((C23236 * C28358) * cnst3)) + C28722) - C28906;
    const double C28921 = t[629];
    const double C11164 =
        ((cnst7001 - ((C23371 * C28358) * cnst3)) + C28755) - C28921;
    const double C186 = (C11164 + (yAB * C10889)) + (xAB * C9157);
    gz[102] +=
        ((((1.5 * C186) - (cnst9674 + cnst9675)) + cnst9673) + cnst9672) -
        (1.5 * C438);
    const double C10113 = t[1011];
    const double C893 = C10113 + (zAB * C10114);
    const double C10104 = t[1023];
    const double C886 = C10104 + (zAB * C10105);
    const double cnst9708 = 0.75 * C851;
    const double cnst9709 = 0.75 * C844;
    const double cnst9710 = 0.75 * C809;
    const double cnst9711 = 0.75 * C802;
    gz[14] += ((((cnst9710 - cnst9711) - cnst9709) + cnst9708) + (1.5 * C886)) -
              (1.5 * C893);
    const double C858 = C9568 + (yAB * C10072);
    const double C816 =
        (C11164 + (xAB * C10989)) + (xAB * (C10989 + (xAB * C12187)));
    gz[22] += ((((1.5 * C816) - (cnst9710 + cnst9711)) + cnst9709) + cnst9708) -
              (1.5 * C858);
    const double C11548 = t[1038];
    const double C620 = (C11548 + (yAB * C11880)) + (yAB * C9787);
    const double C11116 = t[712];
    const double C578 =
        (C11116 + (xAB * C11788)) + (xAB * (C11788 + (xAB * C11796)));
    const double cnst9733 = 0.75 * C368;
    const double cnst9734 = 0.75 * C326;
    const double cnst9735 = 0.75 * C116;
    const double cnst9736 = 0.75 * C74;
    gz[73] += ((((cnst9735 - cnst9736) - cnst9734) + cnst9733) + (1.5 * C578)) -
              (1.5 * C620);
    const double C9534 = t[1039];
    const double C410 = C9534 + (zAB * C9535);
    const double C9228 = t[713];
    const double C158 = C9228 + (zAB * C9229);
    gz[113] +=
        ((((1.5 * C158) - (cnst9735 + cnst9736)) + cnst9734) + cnst9733) -
        (1.5 * C410);
    const double C9914 =
        ((C28811 - ((C25235 * C28354) * cnst3)) - (C28812 * cnst3)) +
        (zAB * C11740);
    const double C725 = C9914 + (xAB * C9814);
    const double C28960 = t[710];
    const double C12054 =
        (((C25142 * cnst2) - ((C25143 * C28353) * cnst3)) + C28811) -
        ((((cnst6876 - ((C26666 * C28353) * cnst3)) - C28960) * p) * cnst3);
    const double C9906 = C12054 + (zAB * C11724);
    const double C718 = C9906 + (xAB * C9805);
    const double cnst9769 = 0.75 * C473;
    const double cnst9770 = 0.75 * C466;
    const double cnst9771 = 0.75 * C221;
    const double cnst9772 = 0.75 * C214;
    gz[69] += ((((cnst9771 - cnst9772) - cnst9770) + cnst9769) + (1.5 * C718)) -
              (1.5 * C725);
    const double C480 = C9616 + (xAB * C9517);
    const double C28920 = t[711];
    const double cnst4349 = t[862];
    const double C11212 =
        (((cnst4349 - ((C23237 * C28358) * cnst3)) + C28757) + C28758) - C28920;
    const double C228 = (C11212 + (zAB * C10889)) + (xAB * C9211);
    gz[117] +=
        ((((1.5 * C228) - (cnst9771 + cnst9772)) + cnst9770) + cnst9769) -
        (1.5 * C480);
    const double C1145 = C9914 + (zAB * C10400);
    const double C1138 = C9906 + (zAB * C10392);
    const double cnst9795 = 0.75 * C1103;
    const double cnst9796 = 0.75 * C1096;
    const double cnst9797 = 0.75 * C1061;
    const double cnst9798 = 0.75 * C1054;
    gz[89] +=
        ((((cnst9797 - cnst9798) - cnst9796) + cnst9795) + (1.5 * C1138)) -
        (1.5 * C1145);
    const double C1110 = C10356 + (yAB * C10357);
    const double C1068 =
        (C11212 + (xAB * C11085)) + (xAB * (C11085 + (xAB * C12409)));
    gz[97] +=
        ((((1.5 * C1068) - (cnst9797 + cnst9798)) + cnst9796) + cnst9795) -
        (1.5 * C1110);
    const double C2236 = C4311 + (yAB * C4224);
    const double C4490 = t[840];
    const double C679 = (C4490 + (yAB * C4216)) + (xAB * C2236);
    const double C2227 = C4296 + (yAB * C4208);
    const double C4482 = t[833];
    const double C672 = (C4482 + (yAB * C4200)) + (xAB * C2227);
    const double cnst9821 = 0.75 * C427;
    const double cnst9822 = 0.75 * C420;
    const double cnst9823 = 0.75 * C168;
    const double cnst9824 = 0.75 * C175;
    gx[54] += ((((cnst9824 - cnst9823) - cnst9822) + cnst9821) + (1.5 * C672)) -
              (1.5 * C679);
    const double C1939 = C3897 + (yAB * C3808);
    const double C28395 = t[292];
    const double C2044 =
        ((C28239 - ((C13972 * C28358) * cnst3)) - C28395) + (yAB * C3800);
    const double C434 = C2044 + (xAB * C1939);
    const double C1633 = C3465 + (yAB * C3373);
    const double C28375 = t[159];
    const double C3640 = (C28206 - ((C13121 * C28358) * cnst3)) - C28375;
    const double C182 = (C3640 + (yAB * C3365)) + (xAB * C1633);
    gx[102] +=
        ((((1.5 * C182) - (cnst9824 + cnst9823)) + cnst9822) + cnst9821) -
        (1.5 * C434);
    const double C2589 = t[841];
    const double C889 = C2589 + (zAB * C2590);
    const double C2580 = t[834];
    const double C882 = C2580 + (zAB * C2581);
    const double cnst9851 = 0.75 * C847;
    const double cnst9852 = 0.75 * C840;
    const double cnst9853 = 0.75 * C798;
    const double cnst9854 = 0.75 * C805;
    gx[14] += ((((cnst9854 - cnst9853) - cnst9852) + cnst9851) + (1.5 * C882)) -
              (1.5 * C889);
    const double C854 = C2044 + (yAB * C2548);
    const double C812 =
        (C3640 + (xAB * C3465)) + (xAB * (C3465 + (xAB * C4663)));
    gx[22] += ((((1.5 * C812) - (cnst9854 + cnst9853)) + cnst9852) + cnst9851) -
              (1.5 * C854);
    const double C4040 = t[754];
    const double C623 = (C4040 + (yAB * C4371)) + (yAB * C2272);
    const double C3608 = t[980];
    const double C581 =
        (C3608 + (xAB * C4280)) + (xAB * (C4280 + (xAB * C4288)));
    const double cnst9876 = 0.75 * C371;
    const double cnst9877 = 0.75 * C329;
    const double cnst9878 = 0.75 * C119;
    const double cnst9879 = 0.75 * C77;
    gx[71] += ((((cnst9878 - cnst9879) - cnst9877) + cnst9876) + (1.5 * C581)) -
              (1.5 * C623);
    const double C2019 = t[755];
    const double C413 = C2019 + (zAB * C2020);
    const double C1713 = t[981];
    const double C161 = C1713 + (zAB * C1714);
    gx[111] +=
        ((((1.5 * C161) - (cnst9878 + cnst9879)) + cnst9877) + cnst9876) -
        (1.5 * C413);
    const double C4008 = t[320];
    const double C609 = (C4008 + (yAB * C4341)) + (yAB * C2254);
    const double C3576 = t[723];
    const double C567 =
        (C3576 + (xAB * C4248)) + (xAB * (C4248 + (xAB * C4256)));
    const double cnst9899 = 0.75 * C357;
    const double cnst9900 = 0.75 * C315;
    const double cnst9901 = 0.75 * C105;
    const double cnst9902 = 0.75 * C63;
    gx[70] += ((((cnst9901 - cnst9902) - cnst9900) + cnst9899) + (1.5 * C567)) -
              (1.5 * C609);
    const double C2001 = t[321];
    const double C399 = C2001 + (zAB * C2002);
    const double C1695 = t[724];
    const double C147 = C1695 + (zAB * C1696);
    gx[110] +=
        ((((1.5 * C147) - (cnst9901 + cnst9902)) + cnst9900) + cnst9899) -
        (1.5 * C399);
    const double C4024 = t[742];
    const double C616 = (C4024 + (yAB * C4356)) + (yAB * C2263);
    const double C3592 = t[978];
    const double C574 =
        (C3592 + (xAB * C4264)) + (xAB * (C4264 + (xAB * C4272)));
    const double cnst9922 = 0.75 * C364;
    const double cnst9923 = 0.75 * C322;
    const double cnst9924 = 0.75 * C112;
    const double cnst9925 = 0.75 * C70;
    gx[73] += ((((cnst9924 - cnst9925) - cnst9923) + cnst9922) + (1.5 * C574)) -
              (1.5 * C616);
    const double C2010 = t[743];
    const double C2011 = t[812];
    const double C406 = C2010 + (zAB * C2011);
    const double C1704 = t[979];
    const double C1705 = t[808];
    const double C154 = C1704 + (zAB * C1705);
    gx[113] +=
        ((((1.5 * C154) - (cnst9924 + cnst9925)) + cnst9923) + cnst9922) -
        (1.5 * C406);
    const double C7786 = t[993];
    const double C618 = (C7786 + (yAB * C8118)) + (yAB * C6025);
    const double C7354 = t[764];
    const double C576 =
        (C7354 + (xAB * C8026)) + (xAB * (C8026 + (xAB * C8034)));
    const double cnst9945 = 0.75 * C366;
    const double cnst9946 = 0.75 * C324;
    const double cnst9947 = 0.75 * C114;
    const double cnst9948 = 0.75 * C72;
    gy[73] += ((((cnst9947 - cnst9948) - cnst9946) + cnst9945) + (1.5 * C576)) -
              (1.5 * C618);
    const double C5772 = t[994];
    const double C408 = C5772 + (zAB * C5773);
    const double C5466 = t[765];
    const double C156 = C5466 + (zAB * C5467);
    gy[113] +=
        ((((1.5 * C156) - (cnst9947 + cnst9948)) + cnst9946) + cnst9945) -
        (1.5 * C408);
    const double C7802 = t[997];
    const double C625 = (C7802 + (yAB * C8133)) + (yAB * C6034);
    const double C7370 = t[771];
    const double C583 =
        (C7370 + (xAB * C8042)) + (xAB * (C8042 + (xAB * C8050)));
    const double cnst9968 = 0.75 * C373;
    const double cnst9969 = 0.75 * C331;
    const double cnst9970 = 0.75 * C121;
    const double cnst9971 = 0.75 * C79;
    gy[71] += ((((cnst9970 - cnst9971) - cnst9969) + cnst9968) + (1.5 * C583)) -
              (1.5 * C625);
    const double C5781 = t[998];
    const double C5782 = t[854];
    const double C415 = C5781 + (zAB * C5782);
    const double C5475 = t[772];
    const double C5476 = t[857];
    const double C163 = C5475 + (zAB * C5476);
    gy[111] +=
        ((((1.5 * C163) - (cnst9970 + cnst9971)) + cnst9969) + cnst9968) -
        (1.5 * C415);
    const double C11532 = t[1004];
    const double C613 = (C11532 + (yAB * C11865)) + (yAB * C9778);
    const double C11100 = t[1032];
    const double C571 =
        (C11100 + (xAB * C11772)) + (xAB * (C11772 + (xAB * C11780)));
    const double cnst9991 = 0.75 * C361;
    const double cnst9992 = 0.75 * C319;
    const double cnst9993 = 0.75 * C109;
    const double cnst9994 = 0.75 * C67;
    gz[70] += ((((cnst9993 - cnst9994) - cnst9992) + cnst9991) + (1.5 * C571)) -
              (1.5 * C613);
    const double C9525 = t[1005];
    const double C403 = C9525 + (zAB * C9526);
    const double C9219 = t[1033];
    const double C151 = C9219 + (zAB * C9220);
    gz[110] +=
        ((((1.5 * C151) - (cnst9993 + cnst9994)) + cnst9992) + cnst9991) -
        (1.5 * C403);
    const double C14734 = t[162];
    const double C4240 =
        (((C14734 * cnst3) - ((C14735 * C28358) * cnst3)) + C28246) -
        (C36012 * C28265);
    const double C36310 = t[440];
    const double C17796 =
        (4 * C36310) - (((C14933 * C28176) * cnst4) + (C36019 * C36115));
    const double C14999 =
        ((4 * C28257) - ((C14933 * C28358) * cnst3)) - ((C17796 * p) * cnst3);
    const double C28250 = t[426];
    const double C4419 =
        (((3 * C28250) - ((C14736 * C28358) * cnst3)) + C28257) -
        ((C14999 * p) * cnst3);
    const double C2299 = C4419 + (zAB * C4240);
    const double C36318 = t[464];
    const double C30107 = (4 * C36318) - (((C29775 * C28176) * cnst4) +
                                          ((C30605 * C36094) * cnst50));
    const double cnst10055 =
        ((-(((C17796 * C28171) * cnst4) + ((C30107 * C36092) * cnst50))) * p) *
        cnst3;
    const double C28259 =
        (((2 * cnst6345) - ((C17665 * C28358) * cnst3)) - cnst10055) * p;
    const double cnst2734 = t[455];
    const double C4594 =
        (((3 * cnst2734) - ((C14872 * C28358) * cnst3)) + C28266) -
        (C28259 * cnst3);
    const double C2446 = C4594 + (zAB * C4326);
    const double cnst10058 = 0.5 * cnst0;
    const double cnst10062 = 0.25 * cnst0;
    const double cnst10070 =
        (((cnst10062 * C252) + (cnst10062 * C259)) - (cnst10058 * C266)) +
        (cnst10062 * C504);
    const double cnst10073 =
        ((cnst10070 + (cnst10062 * C511)) - (cnst10058 * C518)) -
        (cnst10058 * C756);
    gx[57] +=
        (cnst10073 - (cnst10058 * C763)) + (cnst0 * (C2446 + (yAB * C2299)));
    const double cnst10087 =
        (((cnst10062 * C1302) + (cnst10062 * C1309)) - (cnst10058 * C1316)) +
        (cnst10062 * C1344);
    const double cnst10090 =
        ((cnst10087 + (cnst10062 * C1351)) - (cnst10058 * C1358)) -
        (cnst10058 * C1386);
    gx[37] +=
        (cnst10090 - (cnst10058 * C1393)) + (cnst0 * (C2446 + (zAB * C3172)));
    const double C38123 = t[739];
    const double C30132 = (4 * C38123) - (((C30050 * C28176) * cnst4) +
                                          ((C30601 * C38084) * cnst29));
    const double C36230 = (C30132 * C36008) * cnst63;
    const double cnst10114 = ((C36230 - ((C17796 * C28166) * cnst4)) -
                              ((C30107 * C36088) * cnst50)) *
                             p;
    const double C28258 =
        (((2 * cnst2688) - ((C17564 * C28358) * cnst3)) - (cnst10114 * cnst3)) *
        p;
    const double C28401 = C28258 * cnst3;
    const double cnst3911 = t[746];
    const double C2398 =
        ((((3 * cnst3911) - ((C14719 * C28358) * cnst3)) + C28262) - C28401) +
        (zAB * C4232);
    const double cnst10127 =
        (((cnst10062 * C210) + (cnst10062 * C217)) - (cnst10058 * C224)) +
        (cnst10062 * C462);
    const double cnst10130 =
        ((cnst10127 + (cnst10062 * C469)) - (cnst10058 * C476)) -
        (cnst10058 * C714);
    gx[67] +=
        (cnst10130 - (cnst10058 * C721)) + (cnst0 * (C2398 + (xAB * C2299)));
    const double cnst10144 =
        (((cnst10062 * C1050) + (cnst10062 * C1057)) - (cnst10058 * C1064)) +
        (cnst10062 * C1092);
    const double cnst10147 =
        ((cnst10144 + (cnst10062 * C1099)) - (cnst10058 * C1106)) -
        (cnst10058 * C1134);
    gx[87] +=
        (cnst10147 - (cnst10058 * C1141)) + (cnst0 * (C2398 + (zAB * C2884)));
    const double cnst10152 = (C17677 * de) * cnst3;
    const double C20097 = (cnst10152 - ((C20063 * C28354) * cnst3)) - C28715;
    const double cnst10158 = (C17692 * de) * cnst3;
    const double cnst10163 =
        (C20097 * C28353) +
        (((cnst10158 - ((C22636 * C28354) * cnst3)) - C28716) * p);
    const double cnst10176 =
        (((cnst10062 * C65) + (cnst10062 * C107)) - (cnst10058 * C149)) +
        (cnst10062 * C317);
    const double cnst10179 =
        ((cnst10176 + (cnst10062 * C359)) - (cnst10058 * C401)) -
        (cnst10058 * C569);
    gy[60] += (cnst10179 - (cnst10058 * C611)) +
              (cnst0 * (((zAB * C8197) - (cnst10163 * cnst3)) + (zAB * C6070)));
    const double C19873 = t[250];
    const double C8002 =
        (((C19873 * cnst3) - ((C19874 * C28358) * cnst3)) + C28525) -
        (C36012 * C28544);
    const double C6007 = C8088 + (yAB * C8002);
    const double cnst10201 =
        (((cnst10062 * C170) + (cnst10062 * C177)) - (cnst10058 * C184)) +
        (cnst10062 * C422);
    const double cnst10204 =
        ((cnst10201 + (cnst10062 * C429)) - (cnst10058 * C436)) -
        (cnst10058 * C674);
    gy[52] += (cnst10204 - (cnst10058 * C681)) +
              (cnst0 * ((C8260 + (yAB * C7994)) + (xAB * C6007)));
    const double cnst10218 =
        (((cnst10062 * C800) + (cnst10062 * C807)) - (cnst10058 * C814)) +
        (cnst10062 * C842);
    const double cnst10221 =
        ((cnst10218 + (cnst10062 * C849)) - (cnst10058 * C856)) -
        (cnst10058 * C884);
    gy[12] +=
        (cnst10221 - (cnst10058 * C891)) + (cnst0 * (C6360 + (zAB * C6361)));
    const double C36338 = t[539];
    const double C22863 =
        (4 * C36338) - (((C20063 * C28176) * cnst4) + (C36019 * C36165));
    const double C20129 =
        ((4 * C28536) - ((C20063 * C28358) * cnst3)) - ((C22863 * p) * cnst3);
    const double C28529 = t[547];
    const double C8181 =
        (((3 * C28529) - ((C19875 * C28358) * cnst3)) + C28536) -
        ((C20129 * p) * cnst3);
    const double C6061 = C8181 + (zAB * C8002);
    const double C36344 = t[537];
    const double C32457 = (4 * C36344) - (((C32133 * C28176) * cnst4) +
                                          ((C32955 * C36094) * cnst50));
    const double cnst10265 =
        ((-(((C22863 * C28166) * cnst4) + ((C32457 * C36088) * cnst50))) * p) *
        cnst3;
    const double C28537 =
        (((2 * cnst6476) - ((C22636 * C28358) * cnst3)) - cnst10265) * p;
    const double cnst3100 = t[536];
    const double C8308 =
        (((3 * cnst3100) - ((C19858 * C28358) * cnst3)) + C28541) -
        (C28537 * cnst3);
    const double C6160 = C8308 + (zAB * C7994);
    const double cnst10278 =
        (((cnst10062 * C212) + (cnst10062 * C219)) - (cnst10058 * C226)) +
        (cnst10062 * C464);
    const double cnst10281 =
        ((cnst10278 + (cnst10062 * C471)) - (cnst10058 * C478)) -
        (cnst10058 * C716);
    gy[67] +=
        (cnst10281 - (cnst10058 * C723)) + (cnst0 * (C6160 + (xAB * C6061)));
    const double cnst10295 =
        (((cnst10062 * C1052) + (cnst10062 * C1059)) - (cnst10058 * C1066)) +
        (cnst10062 * C1094);
    const double cnst10298 =
        ((cnst10295 + (cnst10062 * C1101)) - (cnst10058 * C1108)) -
        (cnst10058 * C1136);
    gy[87] +=
        (cnst10298 - (cnst10058 * C1143)) + (cnst0 * (C6160 + (zAB * C6646)));
    const double cnst10316 = ((C36230 - ((C22863 * C28171) * cnst4)) -
                              ((C32457 * C36092) * cnst50)) *
                             p;
    const double C28538 =
        (((2 * cnst3160) - ((C22735 * C28358) * cnst3)) - (cnst10316 * cnst3)) *
        p;
    const double C28670 = C28538 * cnst3;
    const double cnst4005 = t[773];
    const double C6208 =
        ((((3 * cnst4005) - ((C20006 * C28358) * cnst3)) + C28545) - C28670) +
        (zAB * C8088);
    const double cnst10329 =
        (((cnst10062 * C254) + (cnst10062 * C261)) - (cnst10058 * C268)) +
        (cnst10062 * C506);
    const double cnst10332 =
        ((cnst10329 + (cnst10062 * C513)) - (cnst10058 * C520)) -
        (cnst10058 * C758);
    gy[57] +=
        (cnst10332 - (cnst10058 * C765)) + (cnst0 * (C6208 + (yAB * C6061)));
    const double cnst10346 =
        (((cnst10062 * C1304) + (cnst10062 * C1311)) - (cnst10058 * C1318)) +
        (cnst10062 * C1346);
    const double cnst10349 =
        ((cnst10346 + (cnst10062 * C1353)) - (cnst10058 * C1360)) -
        (cnst10058 * C1388);
    gy[37] +=
        (cnst10349 - (cnst10058 * C1395)) + (cnst0 * (C6208 + (zAB * C6934)));
    const double C36354 = t[681];
    const double C27920 =
        ((C36227 - ((C25124 * C28176) * cnst4)) - (C36019 * C36186)) +
        (4 * C36354);
    const double C25190 =
        ((cnst10152 - ((C25124 * C28358) * cnst3)) + (4 * C28806)) -
        ((C27920 * p) * cnst3);
    const double cnst10369 = (C22816 * de) * cnst3;
    const double C36360 = t[679];
    const double C34781 = ((C36245 - ((C34458 * C28176) * cnst4)) -
                           ((C35275 * C36094) * cnst50)) +
                          (4 * C36360);
    const double cnst10387 =
        ((-(((C27920 * C28171) * cnst4) + ((C34781 * C36092) * cnst50))) * p) *
        cnst3;
    const double C28808 =
        (((cnst10369 - ((C27793 * C28358) * cnst3)) + (2 * cnst6947)) -
         cnst10387) *
        p;
    const double C669 =
        ((zAB * C11991) - (((C25190 * C28354) + C28808) * cnst3)) +
        (zAB * C9850);
    const double cnst10401 =
        (((cnst10062 * C81) + (cnst10062 * C123)) - (cnst10058 * C165)) +
        (cnst10062 * C333);
    const double cnst10404 =
        ((cnst10401 + (cnst10062 * C375)) - (cnst10058 * C417)) -
        (cnst10058 * C585);
    gz[61] += (cnst10404 - (cnst10058 * C627)) + (cnst0 * C669);
    const double C24935 = t[613];
    const double C11764 =
        (((cnst6282 - ((C24934 * C28358) * cnst3)) + (C24935 * cnst3)) +
         C28795) -
        (C36012 * C28814);
    const double C28799 = t[689];
    const double C11943 =
        (((cnst6299 - ((C24936 * C28358) * cnst3)) + (3 * C28799)) + C28806) -
        ((C25190 * p) * cnst3);
    const double C9823 = C11943 + (zAB * C11764);
    const double cnst3798 = t[714];
    const double C12118 =
        (((cnst6343 - ((C25067 * C28358) * cnst3)) + (3 * cnst3798)) + C28815) -
        (C28808 * cnst3);
    const double C9970 = C12118 + (zAB * C11850);
    const double cnst10442 =
        (((cnst10062 * C256) + (cnst10062 * C263)) - (cnst10058 * C270)) +
        (cnst10062 * C508);
    const double cnst10445 =
        ((cnst10442 + (cnst10062 * C515)) - (cnst10058 * C522)) -
        (cnst10058 * C760);
    gz[57] +=
        (cnst10445 - (cnst10058 * C767)) + (cnst0 * (C9970 + (yAB * C9823)));
    const double cnst10459 =
        (((cnst10062 * C1306) + (cnst10062 * C1313)) - (cnst10058 * C1320)) +
        (cnst10062 * C1348);
    const double cnst10462 =
        ((cnst10459 + (cnst10062 * C1355)) - (cnst10058 * C1362)) -
        (cnst10058 * C1390);
    gz[37] +=
        (cnst10462 - (cnst10058 * C1397)) + (cnst0 * (C9970 + (zAB * C10696)));
    const double C9769 = C11850 + (yAB * C11764);
    const double cnst10478 =
        (((cnst10062 * C172) + (cnst10062 * C179)) - (cnst10058 * C186)) +
        (cnst10062 * C424);
    const double cnst10481 =
        ((cnst10478 + (cnst10062 * C431)) - (cnst10058 * C438)) -
        (cnst10058 * C676);
    gz[52] += (cnst10481 - (cnst10058 * C683)) +
              (cnst0 * ((C12022 + (yAB * C11756)) + (xAB * C9769)));
    const double cnst10495 =
        (((cnst10062 * C802) + (cnst10062 * C809)) - (cnst10058 * C816)) +
        (cnst10062 * C844);
    const double cnst10498 =
        ((cnst10495 + (cnst10062 * C851)) - (cnst10058 * C858)) -
        (cnst10058 * C886);
    gz[12] +=
        (cnst10498 - (cnst10058 * C893)) + (cnst0 * (C10122 + (zAB * C10123)));
    const double cnst10514 =
        ((-(((C27920 * C28166) * cnst4) + ((C34781 * C36088) * cnst50))) * p) *
        cnst3;
    const double C28807 =
        (((cnst10158 - ((C27694 * C28358) * cnst3)) + (2 * cnst6876)) -
         cnst10514) *
        p;
    const double C662 =
        ((zAB * C11975) - (((C25190 * C28353) + C28807) * cnst3)) +
        (zAB * C9841);
    const double cnst10528 =
        (((cnst10062 * C74) + (cnst10062 * C116)) - (cnst10058 * C158)) +
        (cnst10062 * C326);
    const double cnst10531 =
        ((cnst10528 + (cnst10062 * C368)) - (cnst10058 * C410)) -
        (cnst10058 * C578);
    gz[63] += (cnst10531 - (cnst10058 * C620)) + (cnst0 * C662);
    const double cnst3677 = t[677];
    const double C12070 =
        (((cnst6474 - ((C24919 * C28358) * cnst3)) + (3 * cnst3677)) + C28811) -
        (C28807 * cnst3);
    const double C9922 = C12070 + (zAB * C11756);
    const double cnst10553 =
        (((cnst10062 * C214) + (cnst10062 * C221)) - (cnst10058 * C228)) +
        (cnst10062 * C466);
    const double cnst10556 =
        ((cnst10553 + (cnst10062 * C473)) - (cnst10058 * C480)) -
        (cnst10058 * C718);
    gz[67] +=
        (cnst10556 - (cnst10058 * C725)) + (cnst0 * (C9922 + (xAB * C9823)));
    const double cnst10570 =
        (((cnst10062 * C1054) + (cnst10062 * C1061)) - (cnst10058 * C1068)) +
        (cnst10062 * C1096);
    const double cnst10573 =
        ((cnst10570 + (cnst10062 * C1103)) - (cnst10058 * C1110)) -
        (cnst10058 * C1138);
    gz[87] +=
        (cnst10573 - (cnst10058 * C1145)) + (cnst0 * (C9922 + (zAB * C10408)));
    const double cnst10575 = 0.375 * cnst0;
    const double C27192 = (5 * C36353) - (((C27177 * C28171) * cnst4) +
                                          ((C34567 * C36092) * cnst50));
    const double cnst10595 = (((5 * C28773) - ((C27177 * C28354) * cnst3)) -
                              ((C27192 * p) * cnst3)) *
                             p;
    const double C11404 =
        (((4 * cnst6080) - ((C24260 * C28354) * cnst3)) + C28773) -
        (cnst10595 * cnst3);
    const double C347 = (C11404 + (yAB * C11405)) + (yAB * C9454);
    const double C28875 = t[940];
    const double cnst10605 =
        C28773 - (((-(((C24226 * C28353) + C28875) * cnst3)) * C28353) * cnst3);
    const double C11388 =
        cnst10605 -
        ((((C28773 - ((C26979 * C28353) * cnst3)) - C28949) * p) * cnst3);
    const double C340 = (C11388 + (yAB * C11389)) + (yAB * C9445);
    const double C305 =
        (C10972 + (xAB * C11308)) + (xAB * (C11308 + (xAB * C11316)));
    const double C298 =
        (C10956 + (xAB * C11292)) + (xAB * (C11292 + (xAB * C11300)));
    const double C95 = C9147 + (yAB * C9148);
    const double C88 = C9138 + (yAB * C9139);
    const double cnst10624 = 0.125 * cnst0;
    const double C25944 = (5 * C36350) - (((C25929 * C28166) * cnst4) +
                                          ((C34135 * C36088) * cnst50));
    const double cnst10646 = (((5 * C28721) - ((C25929 * C28353) * cnst3)) -
                              ((C25944 * p) * cnst3)) *
                             p;
    const double C10854 =
        ((((2 * C23122) * cnst3) - ((C23123 * C28353) * cnst3)) + C28721) -
        (cnst10646 * cnst3);
    const double C46 =
        (C10854 + (xAB * C10855)) + (xAB * (C10855 + (xAB * C10863)));
    const double cnst10648 = cnst10624 * C46;
    const double C53 =
        (((C28721 - ((C23172 * C28354) * cnst3)) - C28902) + (xAB * C10872)) +
        (xAB * (C10872 + (xAB * C10880)));
    const double cnst10655 = cnst10624 * C53;
    const double cnst10656 = cnst10648 - cnst10655;
    const double cnst10660 =
        (((3 * cnst10656) - (cnst10575 * C88)) + (cnst10575 * C95)) -
        (cnst10575 * C298);
    gz[124] += ((cnst10660 + (cnst10575 * C305)) + (cnst10575 * C340)) -
               (cnst10575 * C347);
    const double C22132 = ((C36224 - ((C22116 * C28171) * cnst4)) -
                           ((C32243 * C36092) * cnst50)) +
                          (5 * C36337);
    const double C19200 =
        ((cnst8459 - ((C22116 * C28354) * cnst3)) + (5 * C28503)) -
        ((C22132 * p) * cnst3);
    const double C7642 =
        (((cnst8926 - ((C19199 * C28354) * cnst3)) + (4 * cnst6563)) + C28503) -
        ((C19200 * p) * cnst3);
    const double C345 = (C7642 + (yAB * C7643)) + (yAB * C5692);
    const double C28605 = t[1140];
    const double cnst10695 =
        C28503 - (((-(((C19165 * C28353) + C28605) * cnst3)) * C28353) * cnst3);
    const double C7626 =
        cnst10695 -
        ((((C28503 - ((C21918 * C28353) * cnst3)) - C28685) * p) * cnst3);
    const double C338 = (C7626 + (yAB * C7627)) + (yAB * C5683);
    const double C303 =
        (C7210 + (xAB * C7546)) + (xAB * (C7546 + (xAB * C7554)));
    const double C296 =
        (C7194 + (xAB * C7530)) + (xAB * (C7530 + (xAB * C7538)));
    const double C93 = C5385 + (yAB * C5386);
    const double C86 = C5376 + (yAB * C5377);
    const double C20883 = (5 * C36334) - (((C20868 * C28166) * cnst4) +
                                          ((C31807 * C36088) * cnst50));
    const double cnst10735 = (((5 * C28451) - ((C20868 * C28353) * cnst3)) -
                              ((C20883 * p) * cnst3)) *
                             p;
    const double C7092 =
        ((((2 * C18061) * cnst3) - ((C18062 * C28353) * cnst3)) + C28451) -
        (cnst10735 * cnst3);
    const double C44 =
        (C7092 + (xAB * C7093)) + (xAB * (C7093 + (xAB * C7101)));
    const double cnst10737 = cnst10624 * C44;
    const double C5331 =
        (((cnst8945 - ((C18111 * C28354) * cnst3)) + C28451) - C28632) +
        (xAB * C7110);
    const double C51 = C5331 + (xAB * (C7110 + (xAB * C7118)));
    const double cnst10745 = cnst10624 * C51;
    const double cnst10746 = cnst10737 - cnst10745;
    const double cnst10750 =
        (((3 * cnst10746) - (cnst10575 * C86)) + (cnst10575 * C93)) -
        (cnst10575 * C296);
    gy[124] += ((cnst10750 + (cnst10575 * C303)) + (cnst10575 * C338)) -
               (cnst10575 * C345);
    const double C2245 = C4326 + (yAB * C4240);
    const double cnst10767 =
        (((cnst10062 * C168) + (cnst10062 * C175)) - (cnst10058 * C182)) +
        (cnst10062 * C420);
    const double cnst10770 =
        ((cnst10767 + (cnst10062 * C427)) - (cnst10058 * C434)) -
        (cnst10058 * C672);
    gx[52] += (cnst10770 - (cnst10058 * C679)) +
              (cnst0 * ((C4498 + (yAB * C4232)) + (xAB * C2245)));
    const double cnst10784 =
        (((cnst10062 * C798) + (cnst10062 * C805)) - (cnst10058 * C812)) +
        (cnst10062 * C840);
    const double cnst10787 =
        ((cnst10784 + (cnst10062 * C847)) - (cnst10058 * C854)) -
        (cnst10058 * C882);
    gx[12] +=
        (cnst10787 - (cnst10058 * C889)) + (cnst0 * (C2598 + (zAB * C2599)));
    const double C665 =
        ((zAB * C4467) - (((C14999 * C28354) + C28259) * cnst3)) +
        (zAB * C2326);
    const double cnst10805 =
        (((cnst10062 * C77) + (cnst10062 * C119)) - (cnst10058 * C161)) +
        (cnst10062 * C329);
    const double cnst10808 =
        ((cnst10805 + (cnst10062 * C371)) - (cnst10058 * C413)) -
        (cnst10058 * C581);
    gx[61] += (cnst10808 - (cnst10058 * C623)) + (cnst0 * C665);
    const double cnst10816 =
        ((-(((C17677 * C28354) + C37172) * cnst3)) * de) * cnst3;
    const double C14967 = -(((C14933 * C28354) + C28351) * cnst3);
    const double C4434 =
        (cnst10816 - ((C14967 * C28353) * cnst3)) -
        (((-(((C17564 * C28354) + C28352) * cnst3)) * p) * cnst3);
    const double cnst10839 =
        (((cnst10062 * C63) + (cnst10062 * C105)) - (cnst10058 * C147)) +
        (cnst10062 * C315);
    const double cnst10842 =
        ((cnst10839 + (cnst10062 * C357)) - (cnst10058 * C399)) -
        (cnst10058 * C567);
    gx[60] += (cnst10842 - (cnst10058 * C609)) +
              (cnst0 * ((C4434 + (zAB * C4435)) + (zAB * C2308)));
    const double C38120 = t[732];
    const double C27930 = (4 * C38120) - (((C17677 * C28176) * cnst4) +
                                          ((C30050 * C38084) * cnst29));
    const double cnst10858 = (((4 * C37195) - ((C17677 * C28358) * cnst3)) -
                              ((C27930 * p) * cnst3)) *
                             de;
    const double cnst10859 = cnst10858 * cnst3;
    const double C658 =
        (((cnst10859 - ((C14999 * C28353) * cnst3)) - C28401) + (zAB * C4451)) +
        (zAB * C2317);
    const double cnst10874 =
        (((cnst10062 * C70) + (cnst10062 * C112)) - (cnst10058 * C154)) +
        (cnst10062 * C322);
    const double cnst10877 =
        ((cnst10874 + (cnst10062 * C364)) - (cnst10058 * C406)) -
        (cnst10058 * C574);
    gx[63] += (cnst10877 - (cnst10058 * C616)) + (cnst0 * C658);
    const double C17053 = (5 * C36309) - (((C17038 * C28171) * cnst4) +
                                          ((C29887 * C36092) * cnst50));
    const double cnst10898 = (((5 * C28224) - ((C17038 * C28354) * cnst3)) -
                              ((C17053 * p) * cnst3)) *
                             p;
    const double C3880 =
        (((4 * cnst6258) - ((C14039 * C28354) * cnst3)) + C28224) -
        (cnst10898 * cnst3);
    const double C343 = (C3880 + (yAB * C3881)) + (yAB * C1930);
    const double cnst10913 =
        (((-(((C16975 * C28353) + C37157) * cnst3)) * de) * cnst3) -
        ((((cnst4498 - ((C14005 * C28353) * cnst3)) - C28433) * C28353) *
         cnst3);
    const double cnst10920 =
        ((((cnst4536 - ((C16836 * C28353) * cnst3)) + C28224) - C28414) * p) *
        cnst3;
    const double C336 =
        (((cnst10913 + C28224) - cnst10920) + (yAB * C3865)) + (yAB * C1921);
    const double C301 =
        (C3448 + (xAB * C3784)) + (xAB * (C3784 + (xAB * C3792)));
    const double C294 =
        (C3432 + (xAB * C3768)) + (xAB * (C3768 + (xAB * C3776)));
    const double C91 = C1623 + (yAB * C1624);
    const double C84 = C1614 + (yAB * C1615);
    const double C49 =
        (((C28168 - ((C12916 * C28354) * cnst3)) - C28355) + (xAB * C3348)) +
        (xAB * (C3348 + (xAB * C3356)));
    const double cnst10940 = cnst10624 * C49;
    const double cnst10952 = (((4 * C37185) - ((C15746 * C28353) * cnst3)) -
                              ((C15777 * p) * cnst3)) *
                             de;
    const double cnst10957 =
        ((cnst10952 * cnst3) - ((C12863 * C28353) * cnst3)) +
        ((2 * C12864) * cnst3);
    const double C15781 = ((C36211 - ((C15750 * C28166) * cnst4)) -
                           ((C29446 * C36088) * cnst50)) +
                          (5 * C36306);
    const double C12866 =
        ((cnst8157 - ((C15750 * C28353) * cnst3)) + (5 * C28168)) -
        ((C15781 * p) * cnst3);
    const double C40 =
        (((cnst10957 + C28168) - ((C12866 * p) * cnst3)) + (xAB * C3331)) +
        (xAB * (C3331 + (xAB * C3339)));
    const double cnst10975 = cnst10624 * C40;
    const double cnst10976 = cnst10975 - cnst10940;
    const double cnst10980 =
        (((3 * cnst10976) - (cnst10575 * C84)) + (cnst10575 * C91)) -
        (cnst10575 * C294);
    gx[124] += ((cnst10980 + (cnst10575 * C301)) + (cnst10575 * C336)) -
               (cnst10575 * C343);
    const double C660 =
        ((zAB * C8213) - (((C20129 * C28353) + C28537) * cnst3)) +
        (zAB * C6079);
    const double cnst10999 =
        (((cnst10062 * C72) + (cnst10062 * C114)) - (cnst10058 * C156)) +
        (cnst10062 * C324);
    const double cnst11002 =
        ((cnst10999 + (cnst10062 * C366)) - (cnst10058 * C408)) -
        (cnst10058 * C576);
    gy[63] += (cnst11002 - (cnst10058 * C618)) + (cnst0 * C660);
    const double C667 =
        (((cnst10859 - ((C20129 * C28354) * cnst3)) - C28670) + (zAB * C8229)) +
        (zAB * C6088);
    const double cnst11020 =
        (((cnst10062 * C79) + (cnst10062 * C121)) - (cnst10058 * C163)) +
        (cnst10062 * C331);
    const double cnst11023 =
        ((cnst11020 + (cnst10062 * C373)) - (cnst10058 * C415)) -
        (cnst10058 * C583);
    gy[61] += (cnst11023 - (cnst10058 * C625)) + (cnst0 * C667);
    const double C25158 = -(((C25124 * C28354) + C28900) * cnst3);
    const double cnst11036 =
        ((C25158 * C28353) + ((-(((C27694 * C28354) + C28901) * cnst3)) * p)) *
        cnst3;
    const double cnst11048 =
        (((cnst10062 * C67) + (cnst10062 * C109)) - (cnst10058 * C151)) +
        (cnst10062 * C319);
    const double cnst11051 =
        ((cnst11048 + (cnst10062 * C361)) - (cnst10058 * C403)) -
        (cnst10058 * C571);
    gz[60] += (cnst11051 - (cnst10058 * C613)) +
              (cnst0 * (((zAB * C11959) - cnst11036) + (zAB * C9832)));
    const double C599 = (C11500 + (yAB * C11835)) + (yAB * C9760);
    const double C592 = (C11484 + (yAB * C11820)) + (yAB * C9751);
    const double C557 =
        (C11068 + (xAB * C11740)) + (xAB * (C11740 + (xAB * C11748)));
    const double C550 =
        (C11052 + (xAB * C11724)) + (xAB * (C11724 + (xAB * C11732)));
    const double cnst11067 = 0.375 * C347;
    const double cnst11068 = 0.375 * C340;
    const double cnst11069 = 0.375 * C305;
    const double cnst11070 = 0.375 * C298;
    const double cnst11071 = 0.375 * C95;
    const double cnst11072 = 0.375 * C88;
    const double cnst11075 = (0.375 * C53) - (0.375 * C46);
    const double cnst11080 =
        ((((cnst11075 + cnst11072) - cnst11071) - cnst11070) + cnst11069) +
        cnst11068;
    const double cnst11084 =
        (((cnst11080 - cnst11067) + (0.75 * C550)) - (0.75 * C557)) -
        (0.75 * C592);
    gz[74] += cnst11084 + (0.75 * C599);
    const double C389 = C9507 + (zAB * C9508);
    const double C382 = C9498 + (zAB * C9499);
    const double C137 = C9201 + (zAB * C9202);
    const double C130 = C9192 + (zAB * C9193);
    const double cnst11097 =
        ((((cnst11075 - cnst11072) + cnst11071) + (0.75 * C130)) -
         (0.75 * C137)) +
        cnst11070;
    gz[114] +=
        ((((cnst11097 - cnst11069) + cnst11068) - cnst11067) - (0.75 * C382)) +
        (0.75 * C389);
    const double C7738 = t[1172];
    const double C597 = (C7738 + (yAB * C8073)) + (yAB * C5998);
    const double C7722 = t[1168];
    const double C590 = (C7722 + (yAB * C8058)) + (yAB * C5989);
    const double C555 =
        (C7306 + (xAB * C7978)) + (xAB * (C7978 + (xAB * C7986)));
    const double C548 =
        (C7290 + (xAB * C7962)) + (xAB * (C7962 + (xAB * C7970)));
    const double cnst11116 = 0.375 * C345;
    const double cnst11117 = 0.375 * C338;
    const double cnst11118 = 0.375 * C303;
    const double cnst11119 = 0.375 * C296;
    const double cnst11120 = 0.375 * C93;
    const double cnst11121 = 0.375 * C86;
    const double cnst11124 = (0.375 * C51) - (0.375 * C44);
    const double cnst11129 =
        ((((cnst11124 + cnst11121) - cnst11120) - cnst11119) + cnst11118) +
        cnst11117;
    const double cnst11133 =
        (((cnst11129 - cnst11116) + (0.75 * C548)) - (0.75 * C555)) -
        (0.75 * C590);
    gy[74] += cnst11133 + (0.75 * C597);
    const double C5745 = t[1173];
    const double C387 = C5745 + (zAB * C5746);
    const double C5736 = t[1169];
    const double C380 = C5736 + (zAB * C5737);
    const double C135 = C5439 + (zAB * C5440);
    const double C128 = C5430 + (zAB * C5431);
    const double cnst11146 =
        ((((cnst11124 - cnst11121) + cnst11120) + (0.75 * C128)) -
         (0.75 * C135)) +
        cnst11119;
    gy[114] +=
        ((((cnst11146 - cnst11118) + cnst11117) - cnst11116) - (0.75 * C380)) +
        (0.75 * C387);
    const double C595 = (C3976 + (yAB * C4311)) + (yAB * C2236);
    const double C588 = (C3960 + (yAB * C4296)) + (yAB * C2227);
    const double C3544 = t[1099];
    const double C553 =
        (C3544 + (xAB * C4216)) + (xAB * (C4216 + (xAB * C4224)));
    const double C3528 = t[1103];
    const double C546 =
        (C3528 + (xAB * C4200)) + (xAB * (C4200 + (xAB * C4208)));
    const double cnst11165 = 0.375 * C343;
    const double cnst11166 = 0.375 * C336;
    const double cnst11167 = 0.375 * C301;
    const double cnst11168 = 0.375 * C294;
    const double cnst11169 = 0.375 * C91;
    const double cnst11170 = 0.375 * C84;
    const double cnst11173 = (0.375 * C49) - (0.375 * C40);
    const double cnst11178 =
        ((((cnst11173 + cnst11170) - cnst11169) - cnst11168) + cnst11167) +
        cnst11166;
    const double cnst11182 =
        (((cnst11178 - cnst11165) + (0.75 * C546)) - (0.75 * C553)) -
        (0.75 * C588);
    gx[74] += cnst11182 + (0.75 * C595);
    const double C385 = C1983 + (zAB * C1984);
    const double C378 = C1974 + (zAB * C1975);
    const double C1677 = t[1100];
    const double C133 = C1677 + (zAB * C1678);
    const double C1668 = t[1104];
    const double C126 = C1668 + (zAB * C1669);
    const double cnst11195 =
        ((((cnst11173 - cnst11170) + cnst11169) + (0.75 * C126)) -
         (0.75 * C133)) +
        cnst11168;
    gx[114] +=
        ((((cnst11195 - cnst11167) + cnst11166) - cnst11165) - (0.75 * C378)) +
        (0.75 * C385);
    const double C28660 = t[1164];
    const double C352 =
        (((C28503 - ((C19229 * C28358) * cnst3)) - C28660) + (yAB * C7659)) +
        (yAB * C5701);
    const double C310 =
        (C7226 + (xAB * C7562)) + (xAB * (C7562 + (xAB * C7570)));
    const double C100 = C5394 + (yAB * C5395);
    const double C58 =
        (((C28451 - ((C18159 * C28358) * cnst3)) - C28635) + (xAB * C7127)) +
        (xAB * (C7127 + (xAB * C7135)));
    const double cnst11223 = ((-(0.125 * C44)) - (0.125 * C51)) + (0.25 * C58);
    const double cnst11228 =
        ((((3 * cnst11223) + cnst11121) + cnst11120) - (0.75 * C100)) +
        cnst11119;
    gy[122] +=
        ((((cnst11228 + cnst11118) - (0.75 * C310)) - cnst11117) - cnst11116) +
        (0.75 * C352);
    const double C9462 =
        (((cnst8964 - ((C24290 * C28358) * cnst3)) + C28773) - C28927) +
        (yAB * C11421);
    const double C354 = C9462 + (yAB * C9463);
    const double C312 =
        (C10988 + (xAB * C11324)) + (xAB * (C11324 + (xAB * C11332)));
    const double C102 = C9156 + (yAB * C9157);
    const double C9102 =
        (((cnst8983 - ((C23220 * C28358) * cnst3)) + C28721) - C28905) +
        (xAB * C10889);
    const double C60 = C9102 + (xAB * (C10889 + (xAB * C10897)));
    const double cnst11258 = ((-(0.125 * C46)) - (0.125 * C53)) + (0.25 * C60);
    t[0] = C28224;
    t[3] = C14069;
    t[7] = C28385;
    t[8] = C17677;
    t[10] = C14933;
    t[11] = C28256;
    t[12] = C17564;
    t[13] = C28445;
    t[16] = C17665;
    t[17] = C4232;
    t[19] = C4326;
    t[20] = C20063;
    t[21] = C28535;
    t[22] = C22735;
    t[23] = C37171;
    t[25] = C22636;
    t[26] = C28628;
    t[27] = C7994;
    t[28] = C8088;
    t[29] = C25124;
    t[30] = C27694;
    t[31] = C28898;
    t[32] = C11756;
    t[33] = C27793;
    t[34] = C11850;
    t[35] = C28265;
    t[36] = C36311;
    t[37] = C28423;
    t[38] = C3560;
    t[39] = C1686;
    t[40] = C28544;
    t[41] = C36339;
    t[42] = C28708;
    t[43] = C7754;
    t[44] = C5754;
    t[45] = C3800;
    t[46] = C28440;
    t[47] = C3992;
    t[48] = C1992;
    t[49] = C28693;
    t[50] = C7322;
    t[51] = C5448;
    t[52] = C3464;
    t[53] = C1632;
    t[54] = C28805;
    t[55] = C28814;
    t[56] = C36355;
    t[57] = C28975;
    t[58] = C11516;
    t[59] = C9516;
    t[60] = C28959;
    t[61] = C11084;
    t[62] = C9210;
    t[63] = C4403;
    t[64] = C2290;
    t[65] = C4387;
    t[66] = C2281;
    t[68] = C3808;
    t[69] = C1993;
    t[70] = C3897;
    t[71] = C3373;
    t[72] = C1687;
    t[73] = C3365;
    t[74] = C8165;
    t[75] = C6052;
    t[76] = C8149;
    t[77] = C6043;
    t[78] = C5755;
    t[79] = C5449;
    t[80] = C11927;
    t[81] = C9814;
    t[82] = C11911;
    t[83] = C9805;
    t[84] = C9517;
    t[85] = C9211;
    t[86] = C1939;
    t[87] = C1633;
    t[88] = C4240;
    t[89] = C17796;
    t[91] = C14999;
    t[92] = C4419;
    t[93] = C2299;
    t[94] = C30107;
    t[95] = cnst10058;
    t[96] = cnst10062;
    t[97] = C36230;
    t[98] = cnst10152;
    t[99] = C20097;
    t[100] = cnst10158;
    t[101] = C8002;
    t[102] = C6007;
    t[103] = C22863;
    t[104] = C20129;
    t[105] = C8181;
    t[106] = C6061;
    t[107] = C32457;
    t[108] = C27920;
    t[109] = C25190;
    t[110] = cnst10369;
    t[111] = C34781;
    t[112] = C11764;
    t[113] = C11943;
    t[114] = C9823;
    t[115] = C9769;
    t[116] = C347;
    t[117] = C340;
    t[118] = C305;
    t[119] = C298;
    t[120] = C95;
    t[121] = C88;
    t[122] = cnst10624;
    t[123] = cnst10648;
    t[124] = cnst10655;
    t[125] = cnst10656;
    t[126] = C345;
    t[127] = C338;
    t[128] = C303;
    t[129] = C296;
    t[130] = C93;
    t[131] = C86;
    t[132] = cnst10737;
    t[133] = cnst10745;
    t[134] = cnst10746;
    t[135] = C2245;
    t[136] = cnst10816;
    t[137] = C14967;
    t[138] = C27930;
    t[139] = cnst10859;
    t[140] = C343;
    t[141] = C336;
    t[142] = C301;
    t[143] = C294;
    t[144] = C91;
    t[145] = C84;
    t[146] = C49;
    t[147] = cnst10940;
    t[148] = C40;
    t[149] = cnst10975;
    t[150] = cnst10976;
    t[151] = C25158;
    t[152] = C599;
    t[153] = C592;
    t[154] = C557;
    t[155] = C550;
    t[156] = cnst11067;
    t[157] = cnst11068;
    t[158] = cnst11069;
    t[159] = cnst11070;
    t[160] = cnst11071;
    t[161] = cnst11072;
    t[162] = C389;
    t[163] = C382;
    t[164] = C137;
    t[165] = C130;
    t[166] = C597;
    t[167] = C590;
    t[168] = C555;
    t[169] = C548;
    t[170] = C387;
    t[171] = C380;
    t[172] = C135;
    t[173] = C128;
    t[174] = C595;
    t[175] = C588;
    t[176] = C553;
    t[177] = C546;
    t[178] = cnst11165;
    t[179] = cnst11166;
    t[180] = cnst11167;
    t[181] = cnst11168;
    t[182] = cnst11169;
    t[183] = cnst11170;
    t[184] = C385;
    t[185] = C378;
    t[186] = C133;
    t[187] = C126;
    t[188] = C352;
    t[189] = C310;
    t[190] = C100;
    t[191] = C58;
    t[192] = cnst11223;
    t[193] = C354;
    t[194] = C312;
    t[195] = C102;
    t[196] = C60;
    t[197] = cnst11258;
}
