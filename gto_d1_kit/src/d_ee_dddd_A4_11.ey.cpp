/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2222_1_11(const double ae,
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
    const double C58708 = t[1004];
    const double C58724 = t[104];
    const double xCD = t[13];
    const double C3642 = C58724 + (xCD * C58708);
    const double C42055 = t[4997];
    const double C81316 = t[1764];
    const double cnst33414 = t[3143];
    const double zAB = t[3];
    const double C69833 = (C42055 + cnst33414) + (zAB * C81316);
    const double C58657 = t[1009];
    const double C69777 = t[1373];
    const double zCD = t[1];
    const double C3600 = (C69833 + (zCD * C69777)) + (xCD * C58657);
    const double C3390 = t[403];
    const double cnst52011 = 0.75 * C3390;
    const double C3348 = t[406];
    const double cnst52012 = 0.75 * C3348;
    const double C3138 = t[407];
    const double cnst52013 = 0.75 * C3138;
    const double C3096 = t[408];
    const double cnst52014 = 0.75 * C3096;
    const double C2130 = t[409];
    const double cnst52015 = 0.75 * C2130;
    const double C2088 = t[410];
    const double cnst52016 = 0.75 * C2088;
    const double C1878 = t[1562];
    const double cnst52017 = 0.375 * C1878;
    const double C1836 = t[1565];
    const double cnst52018 = 0.375 * C1836;
    const double C1626 = t[1566];
    const double cnst52019 = 0.375 * C1626;
    const double C1584 = t[1569];
    const double cnst52020 = 0.375 * C1584;
    const double C618 = t[411];
    const double cnst52021 = 0.75 * C618;
    const double C576 = t[412];
    const double cnst52022 = 0.75 * C576;
    const double C366 = t[1571];
    const double cnst52023 = 0.375 * C366;
    const double C324 = t[1572];
    const double cnst52024 = 0.375 * C324;
    const double cnst45039 = t[1587];
    const double cnst52029 =
        ((((cnst45039 + cnst52024) - cnst52023) - cnst52022) + cnst52021) +
        cnst52020;
    const double cnst52034 =
        ((((cnst52029 - cnst52019) + cnst52018) - cnst52017) - cnst52016) +
        cnst52015;
    const double cnst52039 =
        ((((cnst52034 - cnst52014) + cnst52013) - cnst52012) + cnst52011) +
        (1.5 * C3600);
    gy[323] += cnst52039 - (1.5 * C3642);
    const double C69589 = t[681];
    const double C81176 = t[288];
    const double cnst29060 = t[4386];
    const double yAB = t[2];
    const double C58480 = (cnst29060 + (yAB * C81176)) + (zCD * C69589);
    const double C58464 = t[1014];
    const double C3432 = C58480 + (xCD * C58464);
    const double C69257 = t[694];
    const double C80865 = t[4440];
    const double C92876 = t[4963];
    const double C92885 = t[1401];
    const double xAB = t[11];
    const double C58185 =
        (C80865 + (xAB * (C92876 + (xAB * C92885)))) + (zCD * C69257);
    const double C58169 = t[1018];
    const double C3180 = C58185 + (xCD * C58169);
    const double C1920 = t[591];
    const double cnst52049 = 0.75 * C1920;
    const double C1668 = t[593];
    const double cnst52050 = 0.75 * C1668;
    const double C408 = t[596];
    const double cnst52051 = 0.75 * C408;
    const double C156 = t[602];
    const double cnst45033 = t[1574];
    const double cnst45038 = t[1579];
    const double cnst52054 = (cnst45038 + cnst45033) - (0.75 * C156);
    const double cnst52059 =
        ((((cnst52054 - cnst52024) - cnst52023) + cnst52051) + cnst52020) +
        cnst52019;
    const double cnst52064 =
        ((((cnst52059 - cnst52050) - cnst52018) - cnst52017) + cnst52049) -
        cnst52014;
    gy[363] +=
        ((((cnst52064 - cnst52013) + (1.5 * C3180)) + cnst52012) + cnst52011) -
        (1.5 * C3432);
    const double C67929 = t[404];
    const double C79718 = t[63];
    const double C79719 = t[1768];
    const double C57005 = (C79718 + (zAB * C79719)) + (zCD * C67929);
    const double C56989 = t[1022];
    const double C2172 = C57005 + (xCD * C56989);
    const double C65937 = t[426];
    const double C77951 = t[4970];
    const double C77952 = t[1777];
    const double C55235 = (C77951 + (zAB * C77952)) + (zCD * C65937);
    const double C55219 = t[1027];
    const double C660 = C55235 + (xCD * C55219);
    const double cnst52081 =
        ((((cnst52054 + cnst52024) + cnst52023) - cnst52051) - cnst52022) -
        cnst52021;
    const double cnst52086 =
        ((((cnst52081 + (1.5 * C660)) - cnst52020) - cnst52019) + cnst52050) -
        cnst52018;
    gy[563] +=
        ((((cnst52086 - cnst52017) + cnst52049) + cnst52016) + cnst52015) -
        (1.5 * C2172);
    const double C58847 = t[105];
    const double C58848 = t[1784];
    const double yCD = t[0];
    const double C3747 = C58847 + (yCD * C58848);
    const double C69810 = t[747];
    const double C70036 = t[741];
    const double C3740 =
        (C69833 + (xCD * C69810)) + (xCD * (C69810 + (xCD * C70036)));
    const double C3495 = t[413];
    const double cnst52097 = 0.75 * C3495;
    const double C3488 = t[414];
    const double cnst52098 = 0.75 * C3488;
    const double C3243 = t[417];
    const double cnst52099 = 0.75 * C3243;
    const double C3236 = t[418];
    const double cnst52100 = 0.75 * C3236;
    const double C2235 = t[419];
    const double cnst52101 = 0.75 * C2235;
    const double C2228 = t[420];
    const double cnst52102 = 0.75 * C2228;
    const double C1983 = t[1589];
    const double cnst52103 = 0.375 * C1983;
    const double C1976 = t[1591];
    const double cnst52104 = 0.375 * C1976;
    const double C1731 = t[1593];
    const double cnst52105 = 0.375 * C1731;
    const double C1724 = t[1594];
    const double cnst52106 = 0.375 * C1724;
    const double C723 = t[421];
    const double cnst52107 = 0.75 * C723;
    const double C716 = t[422];
    const double cnst52108 = 0.75 * C716;
    const double C471 = t[1595];
    const double cnst52109 = 0.375 * C471;
    const double C464 = t[1598];
    const double cnst52110 = 0.375 * C464;
    const double cnst45070 = t[1610];
    const double cnst52115 =
        ((((cnst45070 + cnst52110) - cnst52109) - cnst52108) + cnst52107) +
        cnst52106;
    const double cnst52120 =
        ((((cnst52115 - cnst52105) + cnst52104) - cnst52103) - cnst52102) +
        cnst52101;
    const double cnst52125 =
        ((((cnst52120 - cnst52100) + cnst52099) - cnst52098) + cnst52097) +
        (1.5 * C3740);
    gy[319] += cnst52125 - (1.5 * C3747);
    const double C58561 = t[686];
    const double C3502 = C58480 + (zCD * C58561);
    const double C58266 = t[695];
    const double C3250 = C58185 + (zCD * C58266);
    const double C1990 = t[605];
    const double cnst52130 = 0.75 * C1990;
    const double C1738 = t[608];
    const double cnst52131 = 0.75 * C1738;
    const double C478 = t[609];
    const double cnst52132 = 0.75 * C478;
    const double C226 = t[610];
    const double cnst45065 = t[1600];
    const double cnst45069 = t[1604];
    const double cnst52135 = (cnst45069 + cnst45065) - (0.75 * C226);
    const double cnst52140 =
        ((((cnst52135 - cnst52110) - cnst52109) + cnst52132) + cnst52106) +
        cnst52105;
    const double cnst52145 =
        ((((cnst52140 - cnst52131) - cnst52104) - cnst52103) + cnst52130) -
        cnst52100;
    gy[367] +=
        ((((cnst52145 - cnst52099) + (1.5 * C3250)) + cnst52098) + cnst52097) -
        (1.5 * C3502);
    const double C57086 = t[405];
    const double C2242 = C57005 + (zCD * C57086);
    const double C55316 = t[429];
    const double C730 = C55235 + (zCD * C55316);
    const double cnst52158 =
        ((((cnst52135 + cnst52110) + cnst52109) - cnst52132) - cnst52108) -
        cnst52107;
    const double cnst52163 =
        ((((cnst52158 + (1.5 * C730)) - cnst52106) - cnst52105) + cnst52131) -
        cnst52104;
    gy[567] +=
        ((((cnst52163 - cnst52103) + cnst52130) + cnst52102) + cnst52101) -
        (1.5 * C2242);
    const double C114408 = t[1206];
    const double C114417 = t[1208];
    const double C103250 = C114417 + (yCD * C114408);
    const double C138279 = t[2654];
    const double C138333 = t[317];
    const double C138337 = t[2622];
    const double C216041 = t[526];
    const double C218094 = t[3154];
    const double C36842 = t[319];
    const double cnst4 = t[12];
    const double cnst52177 =
        ((C138333 - (((C138279 * C216041) + C218094) * cnst4)) +
         (zAB * C138337)) +
        C36842;
    const double C114400 = t[24];
    const double C125947 = t[2623];
    const double C103267 = (cnst52177 + (zAB * C125947)) + (yCD * C114400);
    const double C3637 = C103267 + (xCD * C103250);
    const double C114336 = t[1214];
    const double C114345 = t[589];
    const double C103199 = C114345 + (yCD * C114336);
    const double C138051 = t[669];
    const double C138162 = t[5325];
    const double C138166 = t[2636];
    const double C216043 = t[40];
    const double C218090 = t[3141];
    const double C36752 = t[5326];
    const double cnst52188 =
        ((C138162 - (((C138051 * C216043) + C218090) * cnst4)) +
         (zAB * C138166)) +
        C36752;
    const double C125857 = t[2637];
    const double C114376 = cnst52188 + (zAB * C125857);
    const double C114328 = t[1249];
    const double C3595 = (C114376 + (yCD * C114328)) + (xCD * C103199);
    const double C3385 = t[424];
    const double cnst52190 = 0.75 * C3385;
    const double C3343 = t[430];
    const double cnst52191 = 0.75 * C3343;
    const double C3133 = t[434];
    const double cnst52192 = 0.75 * C3133;
    const double C3091 = t[439];
    const double cnst52193 = 0.75 * C3091;
    const double C2125 = t[443];
    const double cnst52194 = 0.75 * C2125;
    const double C2083 = t[449];
    const double cnst52195 = 0.75 * C2083;
    const double C1873 = t[1616];
    const double cnst52196 = 0.375 * C1873;
    const double C1831 = t[1620];
    const double cnst52197 = 0.375 * C1831;
    const double C1621 = t[1625];
    const double cnst52198 = 0.375 * C1621;
    const double C1579 = t[1629];
    const double cnst52199 = 0.375 * C1579;
    const double C613 = t[451];
    const double cnst52200 = 0.75 * C613;
    const double C571 = t[453];
    const double cnst52201 = 0.75 * C571;
    const double C361 = t[1633];
    const double cnst52202 = 0.375 * C361;
    const double C319 = t[1636];
    const double cnst52203 = 0.375 * C319;
    const double cnst45121 = t[1656];
    const double cnst52208 =
        ((((cnst45121 + cnst52203) - cnst52202) - cnst52201) + cnst52200) +
        cnst52199;
    const double cnst52213 =
        ((((cnst52208 - cnst52198) + cnst52197) - cnst52196) - cnst52195) +
        cnst52194;
    const double cnst52218 =
        ((((cnst52213 - cnst52193) + cnst52192) - cnst52191) + cnst52190) +
        (1.5 * C3595);
    gz[320] += cnst52218 - (1.5 * C3637);
    const double C114148 = t[1220];
    const double C114156 = t[2647];
    const double C103006 = C114156 + (yCD * C114148);
    const double C114140 = t[4582];
    const double C114187 = t[4592];
    const double C3427 = (C114187 + (yCD * C114140)) + (xCD * C103006);
    const double C113816 = t[1227];
    const double C113824 = t[2664];
    const double C102711 = C113824 + (yCD * C113816);
    const double C113808 = t[4611];
    const double C113855 = t[4622];
    const double C3175 = (C113855 + (yCD * C113808)) + (xCD * C102711);
    const double C1915 = t[613];
    const double cnst52227 = 0.75 * C1915;
    const double C1663 = t[618];
    const double cnst52228 = 0.75 * C1663;
    const double C403 = t[620];
    const double cnst52229 = 0.75 * C403;
    const double C151 = t[622];
    const double cnst45114 = t[1645];
    const double cnst45120 = t[1653];
    const double cnst52232 = (cnst45120 + cnst45114) - (0.75 * C151);
    const double cnst52237 =
        ((((cnst52232 - cnst52203) - cnst52202) + cnst52229) + cnst52199) +
        cnst52198;
    const double cnst52242 =
        ((((cnst52237 - cnst52228) - cnst52197) - cnst52196) + cnst52227) -
        cnst52193;
    gz[360] +=
        ((((cnst52242 - cnst52192) + (1.5 * C3175)) + cnst52191) + cnst52190) -
        (1.5 * C3427);
    const double C112488 = t[1232];
    const double C112496 = t[2674];
    const double C101531 = C112496 + (yCD * C112488);
    const double C112480 = t[4629];
    const double C112527 = t[4633];
    const double C2167 = (C112527 + (yCD * C112480)) + (xCD * C101531);
    const double C110496 = t[1238];
    const double C110504 = t[2689];
    const double C99761 = C110504 + (yCD * C110496);
    const double C110488 = t[4641];
    const double C110535 = t[4646];
    const double C655 = (C110535 + (yCD * C110488)) + (xCD * C99761);
    const double cnst52259 =
        ((((cnst52232 + cnst52203) + cnst52202) - cnst52229) - cnst52201) -
        cnst52200;
    const double cnst52264 =
        ((((cnst52259 + (1.5 * C655)) - cnst52199) - cnst52198) + cnst52228) -
        cnst52197;
    gz[560] +=
        ((((cnst52264 - cnst52196) + cnst52227) + cnst52195) + cnst52194) -
        (1.5 * C2167);
    const double C103351 = t[587];
    const double C3707 = C103267 + (yCD * C103351);
    const double C114550 = t[7];
    const double C3700 =
        (C114376 + (xCD * C114345)) + (xCD * (C114345 + (xCD * C114550)));
    const double C3455 = t[454];
    const double cnst52275 = 0.75 * C3455;
    const double C3448 = t[455];
    const double cnst52276 = 0.75 * C3448;
    const double C3203 = t[456];
    const double cnst52277 = 0.75 * C3203;
    const double C3196 = t[457];
    const double cnst52278 = 0.75 * C3196;
    const double C2195 = t[458];
    const double cnst52279 = 0.75 * C2195;
    const double C2188 = t[459];
    const double cnst52280 = 0.75 * C2188;
    const double C1943 = t[1657];
    const double cnst52281 = 0.375 * C1943;
    const double C1936 = t[1658];
    const double cnst52282 = 0.375 * C1936;
    const double C1691 = t[1660];
    const double cnst52283 = 0.375 * C1691;
    const double C1684 = t[1661];
    const double cnst52284 = 0.375 * C1684;
    const double C683 = t[460];
    const double cnst52285 = 0.75 * C683;
    const double C676 = t[461];
    const double cnst52286 = 0.75 * C676;
    const double C431 = t[1664];
    const double cnst52287 = 0.375 * C431;
    const double C424 = t[1667];
    const double cnst52288 = 0.375 * C424;
    const double cnst45152 = t[1681];
    const double cnst52293 =
        ((((cnst45152 + cnst52288) - cnst52287) - cnst52286) + cnst52285) +
        cnst52284;
    const double cnst52298 =
        ((((cnst52293 - cnst52283) + cnst52282) - cnst52281) - cnst52280) +
        cnst52279;
    const double cnst52303 =
        ((((cnst52298 - cnst52278) + cnst52277) - cnst52276) + cnst52275) +
        (1.5 * C3700);
    gz[304] += cnst52303 - (1.5 * C3707);
    const double C103064 = t[4595];
    const double C103065 = t[2537];
    const double C3462 = C103064 + (zCD * C103065);
    const double C102769 = t[4623];
    const double C102770 = t[2544];
    const double C3210 = C102769 + (zCD * C102770);
    const double C1950 = t[625];
    const double cnst52308 = 0.75 * C1950;
    const double C1698 = t[626];
    const double cnst52309 = 0.75 * C1698;
    const double C438 = t[627];
    const double cnst52310 = 0.75 * C438;
    const double C186 = t[628];
    const double cnst45147 = t[1670];
    const double cnst45151 = t[1679];
    const double cnst52313 = (cnst45151 + cnst45147) - (0.75 * C186);
    const double cnst52318 =
        ((((cnst52313 - cnst52288) - cnst52287) + cnst52310) + cnst52284) +
        cnst52283;
    const double cnst52323 =
        ((((cnst52318 - cnst52309) - cnst52282) - cnst52281) + cnst52308) -
        cnst52278;
    gz[352] +=
        ((((cnst52323 - cnst52277) + (1.5 * C3210)) + cnst52276) + cnst52275) -
        (1.5 * C3462);
    const double C101589 = t[4635];
    const double C101590 = t[2555];
    const double C2202 = C101589 + (zCD * C101590);
    const double C99819 = t[4647];
    const double C99820 = t[2570];
    const double C690 = C99819 + (zCD * C99820);
    const double cnst52336 =
        ((((cnst52313 + cnst52288) + cnst52287) - cnst52310) - cnst52286) -
        cnst52285;
    const double cnst52341 =
        ((((cnst52336 + (1.5 * C690)) - cnst52284) - cnst52283) + cnst52309) -
        cnst52282;
    gz[552] +=
        ((((cnst52341 - cnst52281) + cnst52308) + cnst52280) + cnst52279) -
        (1.5 * C2202);
    const double C103596 = t[1682];
    const double C114764 = t[4401];
    const double C114820 = t[4343];
    const double C3917 = (C114764 + (yCD * C114820)) + (yCD * C103596);
    const double C114692 = t[4463];
    const double C114804 = t[4425];
    const double C114812 = t[855];
    const double C3910 =
        (C114692 + (xCD * C114804)) + (xCD * (C114804 + (xCD * C114812)));
    const double C3875 = t[513];
    const double cnst52353 = 0.75 * C3875;
    const double C3868 = t[515];
    const double cnst52354 = 0.75 * C3868;
    const double C3833 = t[516];
    const double cnst52355 = 0.75 * C3833;
    const double C3826 = t[518];
    const double cnst52356 = 0.75 * C3826;
    const double C2405 = t[519];
    const double cnst52357 = 0.75 * C2405;
    const double C2398 = t[520];
    const double cnst52358 = 0.75 * C2398;
    const double C2363 = t[1823];
    const double cnst52359 = 0.375 * C2363;
    const double C2356 = t[1827];
    const double cnst52360 = 0.375 * C2356;
    const double C2321 = t[1828];
    const double cnst52361 = 0.375 * C2321;
    const double C2314 = t[1831];
    const double cnst52362 = 0.375 * C2314;
    const double C893 = t[523];
    const double cnst52363 = 0.75 * C893;
    const double C886 = t[524];
    const double cnst52364 = 0.75 * C886;
    const double C851 = t[1835];
    const double cnst52365 = 0.375 * C851;
    const double C844 = t[1837];
    const double cnst52366 = 0.375 * C844;
    const double cnst45491 = t[1848];
    const double cnst52371 =
        ((((cnst45491 + cnst52366) - cnst52365) - cnst52364) + cnst52363) +
        cnst52362;
    const double cnst52376 =
        ((((cnst52371 - cnst52361) + cnst52360) - cnst52359) - cnst52358) +
        cnst52357;
    const double cnst52381 =
        ((((cnst52376 - cnst52356) + cnst52355) - cnst52354) + cnst52353) +
        (1.5 * C3910);
    gz[264] += cnst52381 - (1.5 * C3917);
    const double C103553 = t[4405];
    const double C103554 = t[584];
    const double C3882 = C103553 + (zCD * C103554);
    const double C103502 = t[4466];
    const double C103503 = t[606];
    const double C3840 = C103502 + (zCD * C103503);
    const double C2370 = t[771];
    const double cnst52386 = 0.75 * C2370;
    const double C2328 = t[772];
    const double cnst52387 = 0.75 * C2328;
    const double C858 = t[774];
    const double cnst52388 = 0.75 * C858;
    const double C816 = t[775];
    const double cnst45484 = t[1839];
    const double cnst45490 = t[1844];
    const double cnst52391 = (cnst45490 + cnst45484) - (0.75 * C816);
    const double cnst52396 =
        ((((cnst52391 - cnst52366) - cnst52365) + cnst52388) + cnst52362) +
        cnst52361;
    const double cnst52401 =
        ((((cnst52396 - cnst52387) - cnst52360) - cnst52359) + cnst52386) -
        cnst52356;
    gz[272] +=
        ((((cnst52401 - cnst52355) + (1.5 * C3840)) + cnst52354) + cnst52353) -
        (1.5 * C3882);
    const double C134840 = t[918];
    const double C53601 = t[2038];
    const double cnst38570 = t[2154];
    const double C123930 = (C53601 + cnst38570) + (yAB * C134840);
    const double C101835 = t[615];
    const double C112844 = t[614];
    const double cnst38586 = t[2161];
    const double C2412 =
        ((cnst38586 + (xAB * C123930)) + (zCD * C112844)) + (zCD * C101835);
    const double C132321 = t[922];
    const double C132879 = t[873];
    const double C122163 = C132879 + (yAB * C132321);
    const double C100065 = t[630];
    const double C110852 = t[629];
    const double C40157 = t[2160];
    const double cnst46403 = t[80];
    const double C900 =
        (((C40157 + cnst46403) + (xAB * C122163)) + (zCD * C110852)) +
        (zCD * C100065);
    const double cnst52420 =
        ((((cnst52391 + cnst52366) + cnst52365) - cnst52388) - cnst52364) -
        cnst52363;
    const double cnst52425 =
        ((((cnst52420 + (1.5 * C900)) - cnst52362) - cnst52361) + cnst52387) -
        cnst52360;
    gz[512] +=
        ((((cnst52425 - cnst52359) + cnst52386) + cnst52358) + cnst52357) -
        (1.5 * C2412);
    const double C14247 = t[1761];
    const double C25489 = t[2865];
    const double C25545 = t[2122];
    const double C4417 = (C25489 + (yCD * C25545)) + (yCD * C14247);
    const double C25417 = t[2787];
    const double C25529 = t[2768];
    const double C25537 = t[1186];
    const double C4410 =
        (C25417 + (xCD * C25529)) + (xCD * (C25529 + (xCD * C25537)));
    const double C4375 = t[724];
    const double cnst52437 = 0.75 * C4375;
    const double C4368 = t[725];
    const double cnst52438 = 0.75 * C4368;
    const double C4333 = t[732];
    const double cnst52439 = 0.75 * C4333;
    const double C4326 = t[738];
    const double cnst52440 = 0.75 * C4326;
    const double C2905 = t[739];
    const double cnst52441 = 0.75 * C2905;
    const double C2898 = t[745];
    const double cnst52442 = 0.75 * C2898;
    const double C2863 = t[25];
    const double cnst52443 = 0.375 * C2863;
    const double C2856 = t[26];
    const double cnst52444 = 0.375 * C2856;
    const double C2821 = t[27];
    const double cnst52445 = 0.375 * C2821;
    const double C2814 = t[36];
    const double cnst52446 = 0.375 * C2814;
    const double C1393 = t[746];
    const double cnst52447 = 0.75 * C1393;
    const double C1386 = t[750];
    const double cnst52448 = 0.75 * C1386;
    const double C1351 = t[43];
    const double cnst52449 = 0.375 * C1351;
    const double C1344 = t[44];
    const double cnst52450 = 0.375 * C1344;
    const double cnst46301 = t[50];
    const double cnst52455 =
        ((((cnst46301 + cnst52450) - cnst52449) - cnst52448) + cnst52447) +
        cnst52446;
    const double cnst52460 =
        ((((cnst52455 - cnst52445) + cnst52444) - cnst52443) - cnst52442) +
        cnst52441;
    const double cnst52465 =
        ((((cnst52460 - cnst52440) + cnst52439) - cnst52438) + cnst52437) +
        (1.5 * C4410);
    gx[289] += cnst52465 - (1.5 * C4417);
    const double C14204 = t[2869];
    const double C14205 = t[2173];
    const double C4382 = C14204 + (zCD * C14205);
    const double C14153 = t[2791];
    const double C14154 = t[2178];
    const double C4340 = C14153 + (zCD * C14154);
    const double C2870 = t[876];
    const double cnst52470 = 0.75 * C2870;
    const double C2828 = t[877];
    const double cnst52471 = 0.75 * C2828;
    const double C1358 = t[878];
    const double cnst52472 = 0.75 * C1358;
    const double C1316 = t[879];
    const double cnst46287 = t[45];
    const double cnst46300 = t[49];
    const double cnst52475 = (cnst46300 + cnst46287) - (0.75 * C1316);
    const double cnst52480 =
        ((((cnst52475 - cnst52450) - cnst52449) + cnst52472) + cnst52446) +
        cnst52445;
    const double cnst52485 =
        ((((cnst52480 - cnst52471) - cnst52444) - cnst52443) + cnst52470) -
        cnst52440;
    gx[297] +=
        ((((cnst52485 - cnst52439) + (1.5 * C4340)) + cnst52438) + cnst52437) -
        (1.5 * C4382);
    const double C215436 = t[1486];
    const double C216044 = t[18];
    const double C216176 = t[803];
    const double C45587 = t[554];
    const double C45567 =
        ((3 * C215436) - ((C45587 * C216044) * cnst4)) - C216176;
    const double cnst37889 = t[1861];
    const double C34425 = cnst37889 + (zAB * C45567);
    const double C12486 = t[1155];
    const double C23569 = t[1154];
    const double C38678 = t[595];
    const double cnst44836 = t[1517];
    const double C2912 =
        (((C38678 + cnst44836) + (yAB * C34425)) + (zCD * C23569)) +
        (zCD * C12486);
    const double C216058 = t[5296];
    const double C216064 = t[71];
    const double C43007 = t[5322];
    const double C42986 = (C216058 - ((C43007 * C216044) * cnst4)) - C216064;
    const double C44118 = t[79];
    const double C32565 = C44118 + (zAB * C42986);
    const double C10716 = t[1170];
    const double C21577 = t[1169];
    const double C33472 = t[299];
    const double C1400 =
        ((C33472 + (yAB * C32565)) + (zCD * C21577)) + (zCD * C10716);
    const double cnst52510 =
        ((((cnst52475 + cnst52450) + cnst52449) - cnst52472) - cnst52448) -
        cnst52447;
    const double cnst52515 =
        ((((cnst52510 + (1.5 * C1400)) - cnst52446) - cnst52445) + cnst52471) -
        cnst52444;
    gx[537] +=
        ((((cnst52515 - cnst52443) + cnst52470) + cnst52442) + cnst52441) -
        (1.5 * C2912);
    const double C16902 = t[2202];
    const double C28477 = t[1233];
    const double C28533 = t[1230];
    const double C6685 = (C28477 + (yCD * C28533)) + (yCD * C16902);
    const double C28405 = t[4090];
    const double C28517 = t[2930];
    const double C28525 = t[1500];
    const double C6678 =
        (C28405 + (xCD * C28517)) + (xCD * (C28517 + (xCD * C28525)));
    const double C6643 = t[752];
    const double cnst52527 = 0.75 * C6643;
    const double C6636 = t[755];
    const double cnst52528 = 0.75 * C6636;
    const double C6601 = t[756];
    const double cnst52529 = 0.75 * C6601;
    const double C6594 = t[763];
    const double cnst52530 = 0.75 * C6594;
    const double C6433 = t[764];
    const double cnst52531 = 0.75 * C6433;
    const double C6426 = t[767];
    const double cnst52532 = 0.75 * C6426;
    const double C6391 = t[52];
    const double cnst52533 = 0.375 * C6391;
    const double C6384 = t[53];
    const double cnst52534 = 0.375 * C6384;
    const double C6349 = t[62];
    const double cnst52535 = 0.375 * C6349;
    const double C6342 = t[64];
    const double cnst52536 = 0.375 * C6342;
    const double C6181 = t[768];
    const double cnst52537 = 0.75 * C6181;
    const double C6174 = t[769];
    const double cnst52538 = 0.75 * C6174;
    const double C6139 = t[65];
    const double cnst52539 = 0.375 * C6139;
    const double C6132 = t[68];
    const double cnst52540 = 0.375 * C6132;
    const double cnst46384 = t[75];
    const double cnst52545 =
        ((((cnst46384 + cnst52540) - cnst52539) - cnst52538) + cnst52537) +
        cnst52536;
    const double cnst52550 =
        ((((cnst52545 - cnst52535) + cnst52534) - cnst52533) - cnst52532) +
        cnst52531;
    const double cnst52555 =
        ((((cnst52550 - cnst52530) + cnst52529) - cnst52528) + cnst52527) +
        (1.5 * C6678);
    gx[439] += cnst52555 - (1.5 * C6685);
    const double C16859 = t[1235];
    const double C16860 = t[2096];
    const double C6650 = C16859 + (zCD * C16860);
    const double C16808 = t[4091];
    const double C16809 = t[2104];
    const double C6608 = C16808 + (zCD * C16809);
    const double C6398 = t[881];
    const double cnst52560 = 0.75 * C6398;
    const double C6356 = t[882];
    const double cnst52561 = 0.75 * C6356;
    const double C6146 = t[884];
    const double cnst52562 = 0.75 * C6146;
    const double C6104 = t[885];
    const double cnst46339 = t[69];
    const double cnst46383 = t[74];
    const double cnst52565 = (cnst46383 + cnst46339) - (0.75 * C6104);
    const double cnst52570 =
        ((((cnst52565 - cnst52540) - cnst52539) + cnst52562) + cnst52536) +
        cnst52535;
    const double cnst52575 =
        ((((cnst52570 - cnst52561) - cnst52534) - cnst52533) + cnst52560) -
        cnst52530;
    gx[447] +=
        ((((cnst52575 - cnst52529) + (1.5 * C6608)) + cnst52528) + cnst52527) -
        (1.5 * C6650);
    const double C16616 = t[2111];
    const double C28217 = t[2110];
    const double C39570 = t[2044];
    const double C39571 = t[77];
    const double C6440 =
        ((C39570 + (yAB * C39571)) + (zCD * C28217)) + (zCD * C16616);
    const double C52020 = t[1860];
    const double cnst52587 = C44118 + C52020;
    const double C52011 = t[1869];
    const double C39249 = C52011 + (xAB * C52020);
    const double C215397 = t[2208];
    const double C215401 = t[4809];
    const double C216140 = t[3365];
    const double C44765 = t[1376];
    const double C44756 =
        ((C215397 - ((C44765 * C216044) * cnst4)) + (3 * C215401)) - C216140;
    const double cnst52597 = ((C44756 + C52011) + (xAB * C44118)) + C39249;
    const double C16321 = t[2127];
    const double C27885 = t[2121];
    const double C52023 = t[73];
    const double C6188 =
        ((cnst52597 + (xAB * (cnst52587 + (xAB * C52023)))) + (zCD * C27885)) +
        (zCD * C16321);
    const double cnst52603 =
        ((((cnst52565 + cnst52540) + cnst52539) - cnst52562) - cnst52538) -
        cnst52537;
    const double cnst52608 =
        ((((cnst52603 + (1.5 * C6188)) - cnst52536) - cnst52535) + cnst52561) -
        cnst52534;
    gx[487] +=
        ((((cnst52608 - cnst52533) + cnst52560) + cnst52532) + cnst52531) -
        (1.5 * C6440);
    const double C15132 = t[1765];
    const double C26485 = t[3193];
    const double C26541 = t[3176];
    const double C5173 = (C26485 + (yCD * C26541)) + (yCD * C15132);
    const double C26413 = t[4797];
    const double C26525 = t[1012];
    const double C26533 = t[863];
    const double C5166 =
        (C26413 + (xCD * C26525)) + (xCD * (C26525 + (xCD * C26533)));
    const double C5131 = t[779];
    const double cnst52620 = 0.75 * C5131;
    const double C5124 = t[781];
    const double cnst52621 = 0.75 * C5124;
    const double C5089 = t[783];
    const double cnst52622 = 0.75 * C5089;
    const double C5082 = t[789];
    const double cnst52623 = 0.75 * C5082;
    const double C4921 = t[791];
    const double cnst52624 = 0.75 * C4921;
    const double C4914 = t[793];
    const double cnst52625 = 0.75 * C4914;
    const double C4879 = t[83];
    const double cnst52626 = 0.375 * C4879;
    const double C4872 = t[85];
    const double cnst52627 = 0.375 * C4872;
    const double C4837 = t[86];
    const double cnst52628 = 0.375 * C4837;
    const double C4830 = t[90];
    const double cnst52629 = 0.375 * C4830;
    const double C4669 = t[795];
    const double cnst52630 = 0.75 * C4669;
    const double C4662 = t[796];
    const double cnst52631 = 0.75 * C4662;
    const double C4627 = t[93];
    const double cnst52632 = 0.375 * C4627;
    const double C4620 = t[94];
    const double cnst52633 = 0.375 * C4620;
    const double cnst46508 = t[102];
    const double cnst52638 =
        ((((cnst46508 + cnst52633) - cnst52632) - cnst52631) + cnst52630) +
        cnst52629;
    const double cnst52643 =
        ((((cnst52638 - cnst52628) + cnst52627) - cnst52626) - cnst52625) +
        cnst52624;
    const double cnst52648 =
        ((((cnst52643 - cnst52623) + cnst52622) - cnst52621) + cnst52620) +
        (1.5 * C5166);
    gx[64] += cnst52648 - (1.5 * C5173);
    const double C15089 = t[3194];
    const double C15090 = t[794];
    const double C5138 = C15089 + (zCD * C15090);
    const double C15038 = t[4799];
    const double C15039 = t[801];
    const double C5096 = C15038 + (zCD * C15039);
    const double C4886 = t[888];
    const double cnst52653 = 0.75 * C4886;
    const double C4844 = t[889];
    const double cnst52654 = 0.75 * C4844;
    const double C4634 = t[890];
    const double cnst52655 = 0.75 * C4634;
    const double C4592 = t[891];
    const double cnst46462 = t[98];
    const double cnst46507 = t[100];
    const double cnst52658 = (cnst46507 + cnst46462) - (0.75 * C4592);
    const double cnst52663 =
        ((((cnst52658 - cnst52633) - cnst52632) + cnst52655) + cnst52629) +
        cnst52628;
    const double cnst52668 =
        ((((cnst52663 - cnst52654) - cnst52627) - cnst52626) + cnst52653) -
        cnst52623;
    gx[72] +=
        ((((cnst52668 - cnst52622) + (1.5 * C5096)) + cnst52621) + cnst52620) -
        (1.5 * C5138);
    const double C14846 = t[808];
    const double C26225 = t[807];
    const double C34735 = t[1985];
    const double C37812 = t[304];
    const double C4928 =
        ((C34735 + (yAB * C37812)) + (zCD * C26225)) + (zCD * C14846);
    const double C43560 = t[298];
    const double C50656 = t[1927];
    const double cnst52680 = C43560 + C50656;
    const double C87761 = C50656 + cnst52680;
    const double C216417 = t[4480];
    const double C217276 = t[4846];
    const double C87779 = t[819];
    const double C77301 =
        (((3 * C216417) - ((C87779 * C216044) * cnst4)) - C217276) +
        (xAB * C87761);
    const double C25893 = t[824];
    const double C37513 = t[908];
    const double C50659 = t[659];
    const double C14550 =
        ((C77301 - C37513) + (xAB * (cnst52680 + (xAB * C50659)))) +
        (zCD * C25893);
    const double C14551 = t[825];
    const double C4676 = C14550 + (zCD * C14551);
    const double cnst52693 =
        ((((cnst52658 + cnst52633) + cnst52632) - cnst52655) - cnst52631) -
        cnst52630;
    const double cnst52698 =
        ((((cnst52693 + (1.5 * C4676)) - cnst52629) - cnst52628) + cnst52654) -
        cnst52627;
    gx[112] +=
        ((((cnst52698 - cnst52626) + cnst52653) + cnst52625) + cnst52624) -
        (1.5 * C4928);
    const double C59340 = t[287];
    const double C70545 = t[3488];
    const double C70601 = t[3471];
    const double C4167 = (C70545 + (yCD * C70601)) + (yCD * C59340);
    const double C70473 = t[2709];
    const double C70585 = t[2169];
    const double C70593 = t[2109];
    const double C4160 =
        (C70473 + (xCD * C70585)) + (xCD * (C70585 + (xCD * C70593)));
    const double C4125 = t[926];
    const double cnst52710 = 0.75 * C4125;
    const double C4118 = t[927];
    const double cnst52711 = 0.75 * C4118;
    const double C4083 = t[929];
    const double cnst52712 = 0.75 * C4083;
    const double C4076 = t[931];
    const double cnst52713 = 0.75 * C4076;
    const double C2655 = t[933];
    const double cnst52714 = 0.75 * C2655;
    const double C2648 = t[934];
    const double cnst52715 = 0.75 * C2648;
    const double C2613 = t[480];
    const double cnst52716 = 0.375 * C2613;
    const double C2606 = t[483];
    const double cnst52717 = 0.375 * C2606;
    const double C2571 = t[484];
    const double cnst52718 = 0.375 * C2571;
    const double C2564 = t[485];
    const double cnst52719 = 0.375 * C2564;
    const double C1143 = t[935];
    const double cnst52720 = 0.75 * C1143;
    const double C1136 = t[936];
    const double cnst52721 = 0.75 * C1136;
    const double C1101 = t[488];
    const double cnst52722 = 0.375 * C1101;
    const double C1094 = t[489];
    const double cnst52723 = 0.375 * C1094;
    const double cnst48243 = t[493];
    const double cnst52728 =
        ((((cnst48243 + cnst52723) - cnst52722) - cnst52721) + cnst52720) +
        cnst52719;
    const double cnst52733 =
        ((((cnst52728 - cnst52718) + cnst52717) - cnst52716) - cnst52715) +
        cnst52714;
    const double cnst52738 =
        ((((cnst52733 - cnst52713) + cnst52712) - cnst52711) + cnst52710) +
        (1.5 * C4160);
    gy[339] += cnst52738 - (1.5 * C4167);
    const double C59297 = t[3489];
    const double C59298 = t[121];
    const double C4132 = C59297 + (zCD * C59298);
    const double C59246 = t[2710];
    const double C59247 = t[126];
    const double C4090 = C59246 + (zCD * C59247);
    const double C2620 = t[1081];
    const double cnst52743 = 0.75 * C2620;
    const double C2578 = t[1082];
    const double cnst52744 = 0.75 * C2578;
    const double C1108 = t[1083];
    const double cnst52745 = 0.75 * C1108;
    const double C1066 = t[1085];
    const double cnst48237 = t[490];
    const double cnst48242 = t[492];
    const double cnst52748 = (cnst48242 + cnst48237) - (0.75 * C1066);
    const double cnst52753 =
        ((((cnst52748 - cnst52723) - cnst52722) + cnst52745) + cnst52719) +
        cnst52718;
    const double cnst52758 =
        ((((cnst52753 - cnst52744) - cnst52717) - cnst52716) + cnst52743) -
        cnst52713;
    gy[347] +=
        ((((cnst52758 - cnst52712) + (1.5 * C4090)) + cnst52711) + cnst52710) -
        (1.5 * C4132);
    const double C57579 = t[130];
    const double C68625 = t[129];
    const double C79689 = t[996];
    const double C80255 = t[1516];
    const double C2662 =
        ((C80255 + (xAB * C79689)) + (zCD * C68625)) + (zCD * C57579);
    const double C55809 = t[133];
    const double C66633 = t[132];
    const double C77922 = t[1001];
    const double cnst47384 = t[300];
    const double C1150 =
        (((C38678 + cnst47384) + (xAB * C77922)) + (zCD * C66633)) +
        (zCD * C55809);
    const double cnst52775 =
        ((((cnst52748 + cnst52723) + cnst52722) - cnst52745) - cnst52721) -
        cnst52720;
    const double cnst52780 =
        ((((cnst52775 + (1.5 * C1150)) - cnst52719) - cnst52718) + cnst52744) -
        cnst52717;
    gy[587] +=
        ((((cnst52780 - cnst52716) + cnst52743) + cnst52715) + cnst52714) -
        (1.5 * C2662);
    const double C103891 = t[257];
    const double C115096 = t[2030];
    const double C115152 = t[1991];
    const double C4169 = (C115096 + (yCD * C115152)) + (yCD * C103891);
    const double C115024 = t[4667];
    const double C115136 = t[4333];
    const double C115144 = t[2082];
    const double C4162 =
        (C115024 + (xCD * C115136)) + (xCD * (C115136 + (xCD * C115144)));
    const double C4127 = t[937];
    const double cnst52792 = 0.75 * C4127;
    const double C4120 = t[939];
    const double cnst52793 = 0.75 * C4120;
    const double C4085 = t[940];
    const double cnst52794 = 0.75 * C4085;
    const double C4078 = t[942];
    const double cnst52795 = 0.75 * C4078;
    const double C2657 = t[943];
    const double cnst52796 = 0.75 * C2657;
    const double C2650 = t[944];
    const double cnst52797 = 0.75 * C2650;
    const double C2615 = t[498];
    const double cnst52798 = 0.375 * C2615;
    const double C2608 = t[499];
    const double cnst52799 = 0.375 * C2608;
    const double C2573 = t[503];
    const double cnst52800 = 0.375 * C2573;
    const double C2566 = t[504];
    const double cnst52801 = 0.375 * C2566;
    const double C1145 = t[945];
    const double cnst52802 = 0.75 * C1145;
    const double C1138 = t[946];
    const double cnst52803 = 0.75 * C1138;
    const double C1103 = t[505];
    const double cnst52804 = 0.375 * C1103;
    const double C1096 = t[506];
    const double cnst52805 = 0.375 * C1096;
    const double cnst48300 = t[509];
    const double cnst52810 =
        ((((cnst48300 + cnst52805) - cnst52804) - cnst52803) + cnst52802) +
        cnst52801;
    const double cnst52815 =
        ((((cnst52810 - cnst52800) + cnst52799) - cnst52798) - cnst52797) +
        cnst52796;
    const double cnst52820 =
        ((((cnst52815 - cnst52795) + cnst52794) - cnst52793) + cnst52792) +
        (1.5 * C4162);
    gz[339] += cnst52820 - (1.5 * C4169);
    const double C103848 = t[2031];
    const double C103849 = t[84];
    const double C4134 = C103848 + (zCD * C103849);
    const double C103797 = t[4668];
    const double C103798 = t[87];
    const double C4092 = C103797 + (zCD * C103798);
    const double C2622 = t[1087];
    const double cnst52825 = 0.75 * C2622;
    const double C2580 = t[1088];
    const double cnst52826 = 0.75 * C2580;
    const double C1110 = t[1089];
    const double cnst52827 = 0.75 * C1110;
    const double C1068 = t[1090];
    const double cnst48294 = t[507];
    const double cnst48299 = t[508];
    const double cnst52830 = (cnst48299 + cnst48294) - (0.75 * C1068);
    const double cnst52835 =
        ((((cnst52830 - cnst52805) - cnst52804) + cnst52827) + cnst52801) +
        cnst52800;
    const double cnst52840 =
        ((((cnst52835 - cnst52826) - cnst52799) - cnst52798) + cnst52825) -
        cnst52795;
    gz[347] +=
        ((((cnst52840 - cnst52794) + (1.5 * C4092)) + cnst52793) + cnst52792) -
        (1.5 * C4134);
    const double C102130 = t[91];
    const double C113176 = t[89];
    const double C124240 = t[920];
    const double cnst40483 = t[4];
    const double C2664 =
        ((cnst40483 + (xAB * C124240)) + (zCD * C113176)) + (zCD * C102130);
    const double C100360 = t[96];
    const double C111184 = t[95];
    const double C122473 = t[924];
    const double C40445 = t[643];
    const double cnst47409 = t[303];
    const double C1152 =
        (((C40445 + cnst47409) + (xAB * C122473)) + (zCD * C111184)) +
        (zCD * C100360);
    const double cnst52857 =
        ((((cnst52830 + cnst52805) + cnst52804) - cnst52827) - cnst52803) -
        cnst52802;
    const double cnst52862 =
        ((((cnst52857 + (1.5 * C1152)) - cnst52801) - cnst52800) + cnst52826) -
        cnst52799;
    gz[587] +=
        ((((cnst52862 - cnst52798) + cnst52825) + cnst52797) + cnst52796) -
        (1.5 * C2664);
    const double C59045 = t[286];
    const double C70213 = t[3820];
    const double C70269 = t[2238];
    const double C3915 = (C70213 + (yCD * C70269)) + (yCD * C59045);
    const double C70141 = t[2734];
    const double C70253 = t[2219];
    const double C70261 = t[2123];
    const double C3908 =
        (C70141 + (xCD * C70253)) + (xCD * (C70253 + (xCD * C70261)));
    const double C3873 = t[949];
    const double cnst52874 = 0.75 * C3873;
    const double C3866 = t[950];
    const double cnst52875 = 0.75 * C3866;
    const double C3831 = t[951];
    const double cnst52876 = 0.75 * C3831;
    const double C3824 = t[954];
    const double cnst52877 = 0.75 * C3824;
    const double C2403 = t[955];
    const double cnst52878 = 0.75 * C2403;
    const double C2396 = t[956];
    const double cnst52879 = 0.75 * C2396;
    const double C2361 = t[532];
    const double cnst52880 = 0.375 * C2361;
    const double C2354 = t[534];
    const double cnst52881 = 0.375 * C2354;
    const double C2319 = t[536];
    const double cnst52882 = 0.375 * C2319;
    const double C2312 = t[538];
    const double cnst52883 = 0.375 * C2312;
    const double C891 = t[957];
    const double cnst52884 = 0.75 * C891;
    const double C884 = t[958];
    const double cnst52885 = 0.75 * C884;
    const double C849 = t[539];
    const double cnst52886 = 0.375 * C849;
    const double C842 = t[540];
    const double cnst52887 = 0.375 * C842;
    const double cnst48432 = t[543];
    const double cnst52892 =
        ((((cnst48432 + cnst52887) - cnst52886) - cnst52885) + cnst52884) +
        cnst52883;
    const double cnst52897 =
        ((((cnst52892 - cnst52882) + cnst52881) - cnst52880) - cnst52879) +
        cnst52878;
    const double cnst52902 =
        ((((cnst52897 - cnst52877) + cnst52876) - cnst52875) + cnst52874) +
        (1.5 * C3908);
    gy[264] += cnst52902 - (1.5 * C3915);
    const double C59002 = t[3823];
    const double C59003 = t[172];
    const double C3880 = C59002 + (zCD * C59003);
    const double C58951 = t[2735];
    const double C58952 = t[185];
    const double C3838 = C58951 + (zCD * C58952);
    const double C2368 = t[1093];
    const double cnst52907 = 0.75 * C2368;
    const double C2326 = t[1097];
    const double cnst52908 = 0.75 * C2326;
    const double C856 = t[1098];
    const double cnst52909 = 0.75 * C856;
    const double C814 = t[1099];
    const double cnst48425 = t[541];
    const double cnst48431 = t[542];
    const double cnst52912 = (cnst48431 + cnst48425) - (0.75 * C814);
    const double cnst52917 =
        ((((cnst52912 - cnst52887) - cnst52886) + cnst52909) + cnst52883) +
        cnst52882;
    const double cnst52922 =
        ((((cnst52917 - cnst52908) - cnst52881) - cnst52880) + cnst52907) -
        cnst52877;
    gy[272] +=
        ((((cnst52922 - cnst52876) + (1.5 * C3838)) + cnst52875) + cnst52874) -
        (1.5 * C3880);
    const double C45564 = t[1874];
    const double C90289 = t[995];
    const double C90862 = t[997];
    const double C79379 = (C90862 + C45564) + (yAB * C90289);
    const double C57284 = t[190];
    const double C68293 = t[189];
    const double C79976 = t[1194];
    const double C2410 =
        ((C79976 + (xAB * C79379)) + (zCD * C68293)) + (zCD * C57284);
    const double C87770 = t[1000];
    const double cnst50930 = t[1198];
    const double C77612 = cnst50930 + (yAB * C87770);
    const double C38399 = t[3375];
    const double C55514 = t[198];
    const double C66301 = t[196];
    const double cnst47470 = t[306];
    const double C898 =
        (((C38399 + cnst47470) + (xAB * C77612)) + (zCD * C66301)) +
        (zCD * C55514);
    const double cnst52942 =
        ((((cnst52912 + cnst52887) + cnst52886) - cnst52909) - cnst52885) -
        cnst52884;
    const double cnst52947 =
        ((((cnst52942 + (1.5 * C898)) - cnst52883) - cnst52882) + cnst52908) -
        cnst52881;
    gy[512] +=
        ((((cnst52947 - cnst52880) + cnst52907) + cnst52879) + cnst52878) -
        (1.5 * C2410);
    const double C13657 = t[307];
    const double C24825 = t[3351];
    const double C24881 = t[3338];
    const double C3913 = (C24825 + (yCD * C24881)) + (yCD * C13657);
    const double C24753 = t[3222];
    const double C24865 = t[5084];
    const double C24873 = t[290];
    const double C3906 =
        (C24753 + (xCD * C24865)) + (xCD * (C24865 + (xCD * C24873)));
    const double C3871 = t[960];
    const double cnst52959 = 0.75 * C3871;
    const double C3864 = t[961];
    const double cnst52960 = 0.75 * C3864;
    const double C3829 = t[962];
    const double cnst52961 = 0.75 * C3829;
    const double C3822 = t[965];
    const double cnst52962 = 0.75 * C3822;
    const double C2401 = t[968];
    const double cnst52963 = 0.75 * C2401;
    const double C2394 = t[972];
    const double cnst52964 = 0.75 * C2394;
    const double C2359 = t[545];
    const double cnst52965 = 0.375 * C2359;
    const double C2352 = t[546];
    const double cnst52966 = 0.375 * C2352;
    const double C2317 = t[547];
    const double cnst52967 = 0.375 * C2317;
    const double C2310 = t[549];
    const double cnst52968 = 0.375 * C2310;
    const double C889 = t[973];
    const double cnst52969 = 0.75 * C889;
    const double C882 = t[974];
    const double cnst52970 = 0.75 * C882;
    const double C847 = t[552];
    const double cnst52971 = 0.375 * C847;
    const double C840 = t[555];
    const double cnst52972 = 0.375 * C840;
    const double cnst48571 = t[571];
    const double cnst52977 =
        ((((cnst48571 + cnst52972) - cnst52971) - cnst52970) + cnst52969) +
        cnst52968;
    const double cnst52982 =
        ((((cnst52977 - cnst52967) + cnst52966) - cnst52965) - cnst52964) +
        cnst52963;
    const double cnst52987 =
        ((((cnst52982 - cnst52962) + cnst52961) - cnst52960) + cnst52959) +
        (1.5 * C3906);
    gx[264] += cnst52987 - (1.5 * C3913);
    const double C13614 = t[3352];
    const double C13615 = t[1067];
    const double C3878 = C13614 + (zCD * C13615);
    const double C13563 = t[3223];
    const double C13564 = t[1084];
    const double C3836 = C13563 + (zCD * C13564);
    const double C2366 = t[1140];
    const double cnst52992 = 0.75 * C2366;
    const double C2324 = t[1141];
    const double cnst52993 = 0.75 * C2324;
    const double C854 = t[1142];
    const double cnst52994 = 0.75 * C854;
    const double C812 = t[1143];
    const double cnst48472 = t[557];
    const double cnst48570 = t[569];
    const double cnst52997 = (cnst48570 + cnst48472) - (0.75 * C812);
    const double cnst53002 =
        ((((cnst52997 - cnst52972) - cnst52971) + cnst52994) + cnst52968) +
        cnst52967;
    const double cnst53007 =
        ((((cnst53002 - cnst52993) - cnst52966) - cnst52965) + cnst52992) -
        cnst52962;
    gx[272] +=
        ((((cnst53007 - cnst52961) + (1.5 * C3836)) + cnst52960) + cnst52959) -
        (1.5 * C3878);
    const double cnst45671 = t[1976];
    const double C34115 = (C50656 + cnst45671) + (yAB * C45567);
    const double C11896 = t[1095];
    const double C22905 = t[1094];
    const double cnst45683 = t[1986];
    const double C2408 =
        ((cnst45683 + (xAB * C34115)) + (zCD * C22905)) + (zCD * C11896);
    const double C32255 = C43560 + (yAB * C42986);
    const double C215199 = t[4803];
    const double C216063 = t[1377];
    const double C42997 = t[2205];
    const double C42976 =
        ((3 * C215199) - ((C42997 * C216044) * cnst4)) - C216063;
    const double C215385 = t[5428];
    const double C216143 = t[3326];
    const double C44486 = t[3318];
    const double C32875 =
        (((3 * C215385) - ((C44486 * C216044) * cnst4)) - C216143) +
        (yAB * C42976);
    const double C10126 = t[1108];
    const double C20913 = t[1107];
    const double C32872 = t[1936];
    const double C896 =
        (((C32875 + C32872) + (xAB * C32255)) + (zCD * C20913)) +
        (zCD * C10126);
    const double cnst53036 =
        ((((cnst52997 + cnst52972) + cnst52971) - cnst52994) - cnst52970) -
        cnst52969;
    const double cnst53041 =
        ((((cnst53036 + (1.5 * C896)) - cnst52968) - cnst52967) + cnst52993) -
        cnst52966;
    gx[512] +=
        ((((cnst53041 - cnst52965) + cnst52992) + cnst52964) + cnst52963) -
        (1.5 * C2408);
    const double C13952 = t[297];
    const double C25157 = t[2819];
    const double C25213 = t[2801];
    const double C4165 = (C25157 + (yCD * C25213)) + (yCD * C13952);
    const double C25085 = t[3354];
    const double C25197 = t[2712];
    const double C25205 = t[2198];
    const double C4158 =
        (C25085 + (xCD * C25197)) + (xCD * (C25197 + (xCD * C25205)));
    const double C4123 = t[975];
    const double cnst53053 = 0.75 * C4123;
    const double C4116 = t[976];
    const double cnst53054 = 0.75 * C4116;
    const double C4081 = t[977];
    const double cnst53055 = 0.75 * C4081;
    const double C4074 = t[978];
    const double cnst53056 = 0.75 * C4074;
    const double C2653 = t[979];
    const double cnst53057 = 0.75 * C2653;
    const double C2646 = t[980];
    const double cnst53058 = 0.75 * C2646;
    const double C2611 = t[573];
    const double cnst53059 = 0.375 * C2611;
    const double C2604 = t[576];
    const double cnst53060 = 0.375 * C2604;
    const double C2569 = t[577];
    const double cnst53061 = 0.375 * C2569;
    const double C2562 = t[579];
    const double cnst53062 = 0.375 * C2562;
    const double C1141 = t[981];
    const double cnst53063 = 0.75 * C1141;
    const double C1134 = t[982];
    const double cnst53064 = 0.75 * C1134;
    const double C1099 = t[580];
    const double cnst53065 = 0.375 * C1099;
    const double C1092 = t[581];
    const double cnst53066 = 0.375 * C1092;
    const double cnst48656 = t[590];
    const double cnst53071 =
        ((((cnst48656 + cnst53066) - cnst53065) - cnst53064) + cnst53063) +
        cnst53062;
    const double cnst53076 =
        ((((cnst53071 - cnst53061) + cnst53060) - cnst53059) - cnst53058) +
        cnst53057;
    const double cnst53081 =
        ((((cnst53076 - cnst53056) + cnst53055) - cnst53054) + cnst53053) +
        (1.5 * C4158);
    gx[339] += cnst53081 - (1.5 * C4165);
    const double C13909 = t[2821];
    const double C13910 = t[333];
    const double C4130 = C13909 + (zCD * C13910);
    const double C13858 = t[3360];
    const double C13859 = t[337];
    const double C4088 = C13858 + (zCD * C13859);
    const double C2618 = t[1177];
    const double cnst53086 = 0.75 * C2618;
    const double C2576 = t[1179];
    const double cnst53087 = 0.75 * C2576;
    const double C1106 = t[1181];
    const double cnst53088 = 0.75 * C1106;
    const double C1064 = t[1184];
    const double cnst48608 = t[585];
    const double cnst48655 = t[588];
    const double cnst53091 = (cnst48655 + cnst48608) - (0.75 * C1064);
    const double cnst53096 =
        ((((cnst53091 - cnst53066) - cnst53065) + cnst53088) + cnst53062) +
        cnst53061;
    const double cnst53101 =
        ((((cnst53096 - cnst53087) - cnst53060) - cnst53059) + cnst53086) -
        cnst53056;
    gx[347] +=
        ((((cnst53101 - cnst53055) + (1.5 * C4088)) + cnst53054) + cnst53053) -
        (1.5 * C4130);
    const double C12191 = t[341];
    const double C23237 = t[340];
    const double cnst37914 = t[1893];
    const double C2660 =
        ((cnst37914 + (xAB * C34425)) + (zCD * C23237)) + (zCD * C12191);
    const double C21245 = t[343];
    const double C33182 = t[1872];
    const double C10420 =
        (((C44756 + (zAB * C42976)) + C33182) + (xAB * C32565)) +
        (zCD * C21245);
    const double C10421 = t[344];
    const double C1148 = C10420 + (zCD * C10421);
    const double cnst53120 =
        ((((cnst53091 + cnst53066) + cnst53065) - cnst53088) - cnst53064) -
        cnst53063;
    const double cnst53125 =
        ((((cnst53120 + (1.5 * C1148)) - cnst53062) - cnst53061) + cnst53087) -
        cnst53060;
    gx[587] +=
        ((((cnst53125 - cnst53059) + cnst53086) + cnst53058) + cnst53057) -
        (1.5 * C2660);
    const double C36175 = t[2168];
    const double C40346 = t[4257];
    const double cnst32518 = t[2297];
    const double C24469 = (C40346 + cnst32518) + (zAB * C36175);
    const double C24494 = t[2099];
    const double C13320 = C24494 + (zCD * C24469);
    const double C36195 = t[2589];
    const double C40364 = t[4275];
    const double cnst32523 = t[2308];
    const double C24478 = (C40364 + cnst32523) + (zAB * C36195);
    const double C36245 = t[2601];
    const double C40409 = t[4301];
    const double cnst33443 = t[3159];
    const double C24525 = (C40409 + cnst33443) + (zAB * C36245);
    const double C3647 = (C24525 + (zCD * C24478)) + (yCD * C13320);
    const double C36085 = t[2175];
    const double C40265 = t[1876];
    const double cnst32546 = t[2335];
    const double C24397 = (C40265 + cnst32546) + (zAB * C36085);
    const double C24422 = t[495];
    const double C13269 = C24422 + (zCD * C24397);
    const double C13293 = t[687];
    const double C3605 = C13293 + (yCD * C13269);
    const double C3395 = t[1038];
    const double cnst53141 = 0.75 * C3395;
    const double C3353 = t[1042];
    const double cnst53142 = 0.75 * C3353;
    const double C3143 = t[1047];
    const double cnst53143 = 0.75 * C3143;
    const double C3101 = t[1050];
    const double cnst53144 = 0.75 * C3101;
    const double C2135 = t[1056];
    const double cnst53145 = 0.75 * C2135;
    const double C2093 = t[1059];
    const double cnst53146 = 0.75 * C2093;
    const double C1883 = t[635];
    const double cnst53147 = 0.375 * C1883;
    const double C1841 = t[646];
    const double cnst53148 = 0.375 * C1841;
    const double C1631 = t[651];
    const double cnst53149 = 0.375 * C1631;
    const double C1589 = t[654];
    const double cnst53150 = 0.375 * C1589;
    const double C623 = t[1065];
    const double cnst53151 = 0.75 * C623;
    const double C581 = t[1070];
    const double cnst53152 = 0.75 * C581;
    const double C371 = t[662];
    const double cnst53153 = 0.375 * C371;
    const double C329 = t[665];
    const double cnst53154 = 0.375 * C329;
    const double cnst48848 = t[683];
    const double cnst53159 =
        ((((cnst48848 + cnst53154) - cnst53153) - cnst53152) + cnst53151) +
        cnst53150;
    const double cnst53164 =
        ((((cnst53159 - cnst53149) + cnst53148) - cnst53147) - cnst53146) +
        cnst53145;
    const double cnst53169 =
        ((((cnst53164 - cnst53144) + cnst53143) - cnst53142) + cnst53141) +
        (1.5 * C3605);
    gx[321] += cnst53169 - (1.5 * C3647);
    const double C35955 = t[289];
    const double C81725 = t[1723];
    const double C24209 = C81725 + (yAB * C35955);
    const double C35985 = t[291];
    const double C81752 = t[1783];
    const double C24233 = C81752 + (yAB * C35985);
    const double C13076 = C24233 + (zCD * C24209);
    const double C24217 = t[427];
    const double C36014 = t[1873];
    const double C36015 = t[295];
    const double C13100 = (C36014 + (yAB * C36015)) + (zCD * C24217);
    const double C3437 = C13100 + (yCD * C13076);
    const double C48100 = t[236];
    const double cnst29000 = t[4298];
    const double cnst6393 = t[1934];
    const double C23877 = cnst29000 + (xAB * (cnst6393 + (xAB * C48100)));
    const double C48160 = t[1867];
    const double cnst19351 = t[5078];
    const double cnst37569 = t[1671];
    const double C23901 = cnst37569 + (xAB * (cnst19351 + (xAB * C48160)));
    const double C12781 = C23901 + (zCD * C23877);
    const double C23885 = t[440];
    const double C48220 = t[1193];
    const double cnst36833 = t[1212];
    const double cnst37582 = t[1680];
    const double C12805 =
        (cnst37582 + (xAB * (cnst36833 + (xAB * C48220)))) + (zCD * C23885);
    const double C3185 = C12805 + (yCD * C12781);
    const double C1925 = t[1277];
    const double cnst53187 = 0.75 * C1925;
    const double C1673 = t[1281];
    const double cnst53188 = 0.75 * C1673;
    const double C413 = t[1286];
    const double cnst53189 = 0.75 * C413;
    const double C161 = t[1290];
    const double cnst48838 = t[672];
    const double cnst48847 = t[680];
    const double cnst53192 = (cnst48847 + cnst48838) - (0.75 * C161);
    const double cnst53197 =
        ((((cnst53192 - cnst53154) - cnst53153) + cnst53189) + cnst53150) +
        cnst53149;
    const double cnst53202 =
        ((((cnst53197 - cnst53188) - cnst53148) - cnst53147) + cnst53187) -
        cnst53144;
    gx[361] +=
        ((((cnst53202 - cnst53143) + (1.5 * C3185)) + cnst53142) + cnst53141) -
        (1.5 * C3437);
    const double C34405 = t[1149];
    const double cnst18366 = t[4733];
    const double C22549 = cnst18366 + (zAB * C34405);
    const double C34435 = t[1153];
    const double cnst18388 = t[4742];
    const double C22573 = cnst18388 + (zAB * C34435);
    const double C11601 = C22573 + (zCD * C22549);
    const double C22557 = t[99];
    const double C34464 = t[4768];
    const double C34465 = t[1157];
    const double C11625 = (C34464 + (zAB * C34465)) + (zCD * C22557);
    const double C2177 = C11625 + (yCD * C11601);
    const double C32544 = t[4974];
    const double C32545 = t[1165];
    const double C20557 = C32544 + (zAB * C32545);
    const double C32574 = t[5001];
    const double C32575 = t[1167];
    const double C20581 = C32574 + (zAB * C32575);
    const double C9831 = C20581 + (zCD * C20557);
    const double C20565 = t[109];
    const double C32604 = t[5034];
    const double C32605 = t[1174];
    const double C9855 = (C32604 + (zAB * C32605)) + (zCD * C20565);
    const double C665 = C9855 + (yCD * C9831);
    const double cnst53225 =
        ((((cnst53192 + cnst53154) + cnst53153) - cnst53189) - cnst53152) -
        cnst53151;
    const double cnst53230 =
        ((((cnst53225 + (1.5 * C665)) - cnst53150) - cnst53149) + cnst53188) -
        cnst53148;
    gx[561] +=
        ((((cnst53230 - cnst53147) + cnst53187) + cnst53146) + cnst53145) -
        (1.5 * C2177);
    const double C13508 = t[466];
    const double C3787 = (C24525 + (yCD * C24494)) + (yCD * C13508);
    const double C24453 = t[684];
    const double C24626 = t[390];
    const double C24691 = t[2092];
    const double C3780 =
        (C24453 + (xCD * C24626)) + (xCD * (C24626 + (xCD * C24691)));
    const double C3535 = t[1071];
    const double cnst53242 = 0.75 * C3535;
    const double C3528 = t[1072];
    const double cnst53243 = 0.75 * C3528;
    const double C3283 = t[1073];
    const double cnst53244 = 0.75 * C3283;
    const double C3276 = t[1076];
    const double cnst53245 = 0.75 * C3276;
    const double C2275 = t[1077];
    const double cnst53246 = 0.75 * C2275;
    const double C2268 = t[1078];
    const double cnst53247 = 0.75 * C2268;
    const double C2023 = t[696];
    const double cnst53248 = 0.375 * C2023;
    const double C2016 = t[700];
    const double cnst53249 = 0.375 * C2016;
    const double C1771 = t[702];
    const double cnst53250 = 0.375 * C1771;
    const double C1764 = t[703];
    const double cnst53251 = 0.375 * C1764;
    const double C763 = t[1079];
    const double cnst53252 = 0.75 * C763;
    const double C756 = t[1080];
    const double cnst53253 = 0.75 * C756;
    const double C511 = t[704];
    const double cnst53254 = 0.375 * C511;
    const double C504 = t[705];
    const double cnst53255 = 0.375 * C504;
    const double cnst48921 = t[719];
    const double cnst53260 =
        ((((cnst48921 + cnst53255) - cnst53254) - cnst53253) + cnst53252) +
        cnst53251;
    const double cnst53265 =
        ((((cnst53260 - cnst53250) + cnst53249) - cnst53248) - cnst53247) +
        cnst53246;
    const double cnst53270 =
        ((((cnst53265 - cnst53245) + cnst53244) - cnst53243) + cnst53242) +
        (1.5 * C3780);
    gx[309] += cnst53270 - (1.5 * C3787);
    const double C13221 = t[428];
    const double C3542 = C13100 + (zCD * C13221);
    const double C12926 = t[442];
    const double C3290 = C12805 + (zCD * C12926);
    const double C2030 = t[1292];
    const double cnst53275 = 0.75 * C2030;
    const double C1778 = t[1293];
    const double cnst53276 = 0.75 * C1778;
    const double C518 = t[1294];
    const double cnst53277 = 0.75 * C518;
    const double C266 = t[1295];
    const double cnst48916 = t[709];
    const double cnst48920 = t[717];
    const double cnst53280 = (cnst48920 + cnst48916) - (0.75 * C266);
    const double cnst53285 =
        ((((cnst53280 - cnst53255) - cnst53254) + cnst53277) + cnst53251) +
        cnst53250;
    const double cnst53290 =
        ((((cnst53285 - cnst53276) - cnst53249) - cnst53248) + cnst53275) -
        cnst53245;
    gx[357] +=
        ((((cnst53290 - cnst53244) + (1.5 * C3290)) + cnst53243) + cnst53242) -
        (1.5 * C3542);
    const double C11746 = t[101];
    const double C2282 = C11625 + (zCD * C11746);
    const double C9976 = t[110];
    const double C770 = C9855 + (zCD * C9976);
    const double cnst53303 =
        ((((cnst53280 + cnst53255) + cnst53254) - cnst53277) - cnst53253) -
        cnst53252;
    const double cnst53308 =
        ((((cnst53303 + (1.5 * C770)) - cnst53251) - cnst53250) + cnst53276) -
        cnst53249;
    gx[557] +=
        ((((cnst53308 - cnst53248) + cnst53275) + cnst53247) + cnst53246) -
        (1.5 * C2282);
    const double C13311 = C24478 + (yCD * C24469);
    const double C24461 = t[464];
    const double C36225 = t[2688];
    const double C40391 = t[645];
    const double cnst32538 = t[2326];
    const double C13328 =
        ((C40391 + cnst32538) + (zAB * C36225)) + (yCD * C24461);
    const double C3633 = C13328 + (xCD * C13311);
    const double C24406 = t[529];
    const double C13260 = C24406 + (yCD * C24397);
    const double C36075 = t[2187];
    const double C40256 = t[1880];
    const double cnst32552 = t[2346];
    const double C24389 = (C40256 + cnst32552) + (zAB * C36075);
    const double C36135 = t[2698];
    const double C40310 = t[637];
    const double cnst32589 = t[2365];
    const double C24437 = (C40310 + cnst32589) + (zAB * C36135);
    const double C3591 = (C24437 + (yCD * C24389)) + (xCD * C13260);
    const double C3381 = t[1102];
    const double cnst53324 = 0.75 * C3381;
    const double C3339 = t[1106];
    const double cnst53325 = 0.75 * C3339;
    const double C3129 = t[1110];
    const double cnst53326 = 0.75 * C3129;
    const double C3087 = t[1113];
    const double cnst53327 = 0.75 * C3087;
    const double C2121 = t[1115];
    const double cnst53328 = 0.75 * C2121;
    const double C2079 = t[1119];
    const double cnst53329 = 0.75 * C2079;
    const double C1869 = t[799];
    const double cnst53330 = 0.375 * C1869;
    const double C1827 = t[804];
    const double cnst53331 = 0.375 * C1827;
    const double C1617 = t[806];
    const double cnst53332 = 0.375 * C1617;
    const double C1575 = t[812];
    const double cnst53333 = 0.375 * C1575;
    const double C609 = t[1121];
    const double cnst53334 = 0.75 * C609;
    const double C567 = t[1126];
    const double cnst53335 = 0.75 * C567;
    const double C357 = t[814];
    const double cnst53336 = 0.375 * C357;
    const double C315 = t[818];
    const double cnst53337 = 0.375 * C315;
    const double cnst49209 = t[827];
    const double cnst53342 =
        ((((cnst49209 + cnst53337) - cnst53336) - cnst53335) + cnst53334) +
        cnst53333;
    const double cnst53347 =
        ((((cnst53342 - cnst53332) + cnst53331) - cnst53330) - cnst53329) +
        cnst53328;
    const double cnst53352 =
        ((((cnst53347 - cnst53327) + cnst53326) - cnst53325) + cnst53324) +
        (1.5 * C3591);
    gx[320] += cnst53352 - (1.5 * C3633);
    const double C13067 = C24217 + (yCD * C24209);
    const double C24201 = t[1519];
    const double C24248 = t[1522];
    const double C3423 = (C24248 + (yCD * C24201)) + (xCD * C13067);
    const double C12772 = C23885 + (yCD * C23877);
    const double C23869 = t[1526];
    const double C23916 = t[1533];
    const double C3171 = (C23916 + (yCD * C23869)) + (xCD * C12772);
    const double C1911 = t[1344];
    const double cnst53361 = 0.75 * C1911;
    const double C1659 = t[1346];
    const double cnst53362 = 0.75 * C1659;
    const double C399 = t[1348];
    const double cnst53363 = 0.75 * C399;
    const double C147 = t[1350];
    const double cnst49189 = t[821];
    const double cnst49208 = t[826];
    const double cnst53366 = (cnst49208 + cnst49189) - (0.75 * C147);
    const double cnst53371 =
        ((((cnst53366 - cnst53337) - cnst53336) + cnst53363) + cnst53333) +
        cnst53332;
    const double cnst53376 =
        ((((cnst53371 - cnst53362) - cnst53331) - cnst53330) + cnst53361) -
        cnst53327;
    gx[360] +=
        ((((cnst53376 - cnst53326) + (1.5 * C3171)) + cnst53325) + cnst53324) -
        (1.5 * C3423);
    const double C11592 = C22557 + (yCD * C22549);
    const double C22541 = t[1538];
    const double C22588 = t[1541];
    const double C2163 = (C22588 + (yCD * C22541)) + (xCD * C11592);
    const double C9822 = C20565 + (yCD * C20557);
    const double C20549 = t[1546];
    const double C20596 = t[1549];
    const double C651 = (C20596 + (yCD * C20549)) + (xCD * C9822);
    const double cnst53393 =
        ((((cnst53366 + cnst53337) + cnst53336) - cnst53363) - cnst53335) -
        cnst53334;
    const double cnst53398 =
        ((((cnst53393 + (1.5 * C651)) - cnst53333) - cnst53332) + cnst53362) -
        cnst53331;
    gx[560] +=
        ((((cnst53398 - cnst53330) + cnst53361) + cnst53329) + cnst53328) -
        (1.5 * C2163);
    const double C13412 = t[525];
    const double C3703 = C13328 + (yCD * C13412);
    const double C24611 = t[462];
    const double C3696 =
        (C24437 + (xCD * C24406)) + (xCD * (C24406 + (xCD * C24611)));
    const double C3451 = t[1127];
    const double cnst53409 = 0.75 * C3451;
    const double C3444 = t[1129];
    const double cnst53410 = 0.75 * C3444;
    const double C3199 = t[1131];
    const double cnst53411 = 0.75 * C3199;
    const double C3192 = t[1132];
    const double cnst53412 = 0.75 * C3192;
    const double C2191 = t[1135];
    const double cnst53413 = 0.75 * C2191;
    const double C2184 = t[1136];
    const double cnst53414 = 0.75 * C2184;
    const double C1939 = t[828];
    const double cnst53415 = 0.375 * C1939;
    const double C1932 = t[835];
    const double cnst53416 = 0.375 * C1932;
    const double C1687 = t[836];
    const double cnst53417 = 0.375 * C1687;
    const double C1680 = t[837];
    const double cnst53418 = 0.375 * C1680;
    const double C679 = t[1137];
    const double cnst53419 = 0.75 * C679;
    const double C672 = t[1138];
    const double cnst53420 = 0.75 * C672;
    const double C427 = t[838];
    const double cnst53421 = 0.375 * C427;
    const double C420 = t[839];
    const double cnst53422 = 0.375 * C420;
    const double cnst49240 = t[842];
    const double cnst53427 =
        ((((cnst49240 + cnst53422) - cnst53421) - cnst53420) + cnst53419) +
        cnst53418;
    const double cnst53432 =
        ((((cnst53427 - cnst53417) + cnst53416) - cnst53415) - cnst53414) +
        cnst53413;
    const double cnst53437 =
        ((((cnst53432 - cnst53412) + cnst53411) - cnst53410) + cnst53409) +
        (1.5 * C3696);
    gx[304] += cnst53437 - (1.5 * C3703);
    const double C13125 = t[1523];
    const double C13126 = t[1685];
    const double C3458 = C13125 + (zCD * C13126);
    const double C12830 = t[1534];
    const double C12831 = t[1706];
    const double C3206 = C12830 + (zCD * C12831);
    const double C1946 = t[1352];
    const double cnst53442 = 0.75 * C1946;
    const double C1694 = t[1353];
    const double cnst53443 = 0.75 * C1694;
    const double C434 = t[1354];
    const double cnst53444 = 0.75 * C434;
    const double C182 = t[1355];
    const double cnst49235 = t[840];
    const double cnst49239 = t[841];
    const double cnst53447 = (cnst49239 + cnst49235) - (0.75 * C182);
    const double cnst53452 =
        ((((cnst53447 - cnst53422) - cnst53421) + cnst53444) + cnst53418) +
        cnst53417;
    const double cnst53457 =
        ((((cnst53452 - cnst53443) - cnst53416) - cnst53415) + cnst53442) -
        cnst53412;
    gx[352] +=
        ((((cnst53457 - cnst53411) + (1.5 * C3206)) + cnst53410) + cnst53409) -
        (1.5 * C3458);
    const double C11650 = t[1542];
    const double C11651 = t[1715];
    const double C2198 = C11650 + (zCD * C11651);
    const double C9880 = t[1551];
    const double C9881 = t[1729];
    const double C686 = C9880 + (zCD * C9881);
    const double cnst53470 =
        ((((cnst53447 + cnst53422) + cnst53421) - cnst53444) - cnst53420) -
        cnst53419;
    const double cnst53475 =
        ((((cnst53470 + (1.5 * C686)) - cnst53418) - cnst53417) + cnst53443) -
        cnst53416;
    gx[552] +=
        ((((cnst53475 - cnst53415) + cnst53442) + cnst53414) + cnst53413) -
        (1.5 * C2198);
    const double C13336 = t[465];
    const double C3640 = C13336 + (xCD * C13320);
    const double C36145 = t[2190];
    const double C40319 = t[4014];
    const double cnst35513 = t[251];
    const double C24445 = (C40319 + cnst35513) + (zAB * C36145);
    const double C3598 = (C24445 + (zCD * C24389)) + (xCD * C13269);
    const double C3388 = t[1146];
    const double cnst53486 = 0.75 * C3388;
    const double C3346 = t[1147];
    const double cnst53487 = 0.75 * C3346;
    const double C3136 = t[1148];
    const double cnst53488 = 0.75 * C3136;
    const double C3094 = t[1151];
    const double cnst53489 = 0.75 * C3094;
    const double C2128 = t[1152];
    const double cnst53490 = 0.75 * C2128;
    const double C2086 = t[1156];
    const double cnst53491 = 0.75 * C2086;
    const double C1876 = t[843];
    const double cnst53492 = 0.375 * C1876;
    const double C1834 = t[844];
    const double cnst53493 = 0.375 * C1834;
    const double C1624 = t[845];
    const double cnst53494 = 0.375 * C1624;
    const double C1582 = t[846];
    const double cnst53495 = 0.375 * C1582;
    const double C616 = t[1162];
    const double cnst53496 = 0.75 * C616;
    const double C574 = t[1163];
    const double cnst53497 = 0.75 * C574;
    const double C364 = t[847];
    const double cnst53498 = 0.375 * C364;
    const double C322 = t[848];
    const double cnst53499 = 0.375 * C322;
    const double cnst49285 = t[851];
    const double cnst53504 =
        ((((cnst49285 + cnst53499) - cnst53498) - cnst53497) + cnst53496) +
        cnst53495;
    const double cnst53509 =
        ((((cnst53504 - cnst53494) + cnst53493) - cnst53492) - cnst53491) +
        cnst53490;
    const double cnst53514 =
        ((((cnst53509 - cnst53489) + cnst53488) - cnst53487) + cnst53486) +
        (1.5 * C3598);
    gx[323] += cnst53514 - (1.5 * C3640);
    const double C36004 = t[1282];
    const double C36005 = t[296];
    const double C13092 = (C36004 + (yAB * C36005)) + (zCD * C24201);
    const double C3430 = C13092 + (xCD * C13076);
    const double C48200 = t[1559];
    const double cnst33247 = t[2940];
    const double cnst40126 = t[3327];
    const double C12797 =
        (cnst40126 + (xAB * (cnst33247 + (xAB * C48200)))) + (zCD * C23869);
    const double C3178 = C12797 + (xCD * C12781);
    const double C1918 = t[1357];
    const double cnst53524 = 0.75 * C1918;
    const double C1666 = t[1358];
    const double cnst53525 = 0.75 * C1666;
    const double C406 = t[1359];
    const double cnst53526 = 0.75 * C406;
    const double C154 = t[1360];
    const double cnst49272 = t[849];
    const double cnst49284 = t[850];
    const double cnst53529 = (cnst49284 + cnst49272) - (0.75 * C154);
    const double cnst53534 =
        ((((cnst53529 - cnst53499) - cnst53498) + cnst53526) + cnst53495) +
        cnst53494;
    const double cnst53539 =
        ((((cnst53534 - cnst53525) - cnst53493) - cnst53492) + cnst53524) -
        cnst53489;
    gx[363] +=
        ((((cnst53539 - cnst53488) + (1.5 * C3178)) + cnst53487) + cnst53486) -
        (1.5 * C3430);
    const double C34454 = t[3070];
    const double C34455 = t[2201];
    const double C11617 = (C34454 + (zAB * C34455)) + (zCD * C22541);
    const double C2170 = C11617 + (xCD * C11601);
    const double C32594 = t[3372];
    const double C32595 = t[2213];
    const double C9847 = (C32594 + (zAB * C32595)) + (zCD * C20549);
    const double C658 = C9847 + (xCD * C9831);
    const double cnst53556 =
        ((((cnst53529 + cnst53499) + cnst53498) - cnst53526) - cnst53497) -
        cnst53496;
    const double cnst53561 =
        ((((cnst53556 + (1.5 * C658)) - cnst53495) - cnst53494) + cnst53525) -
        cnst53493;
    gx[563] +=
        ((((cnst53561 - cnst53492) + cnst53524) + cnst53491) + cnst53490) -
        (1.5 * C2170);
    const double C13459 = t[467];
    const double C13460 = t[693];
    const double C3745 = C13459 + (yCD * C13460);
    const double C24648 = t[387];
    const double C3738 =
        (C24445 + (xCD * C24422)) + (xCD * (C24422 + (xCD * C24648)));
    const double C3493 = t[1164];
    const double cnst53572 = 0.75 * C3493;
    const double C3486 = t[1166];
    const double cnst53573 = 0.75 * C3486;
    const double C3241 = t[1168];
    const double cnst53574 = 0.75 * C3241;
    const double C3234 = t[1171];
    const double cnst53575 = 0.75 * C3234;
    const double C2233 = t[1172];
    const double cnst53576 = 0.75 * C2233;
    const double C2226 = t[1173];
    const double cnst53577 = 0.75 * C2226;
    const double C1981 = t[852];
    const double cnst53578 = 0.375 * C1981;
    const double C1974 = t[853];
    const double cnst53579 = 0.375 * C1974;
    const double C1729 = t[854];
    const double cnst53580 = 0.375 * C1729;
    const double C1722 = t[856];
    const double cnst53581 = 0.375 * C1722;
    const double C721 = t[1175];
    const double cnst53582 = 0.75 * C721;
    const double C714 = t[1176];
    const double cnst53583 = 0.75 * C714;
    const double C469 = t[859];
    const double cnst53584 = 0.375 * C469;
    const double C462 = t[860];
    const double cnst53585 = 0.375 * C462;
    const double cnst49316 = t[866];
    const double cnst53590 =
        ((((cnst49316 + cnst53585) - cnst53584) - cnst53583) + cnst53582) +
        cnst53581;
    const double cnst53595 =
        ((((cnst53590 - cnst53580) + cnst53579) - cnst53578) - cnst53577) +
        cnst53576;
    const double cnst53600 =
        ((((cnst53595 - cnst53575) + cnst53574) - cnst53573) + cnst53572) +
        (1.5 * C3738);
    gx[319] += cnst53600 - (1.5 * C3745);
    const double C13173 = t[1520];
    const double C3500 = C13092 + (zCD * C13173);
    const double C12878 = t[1531];
    const double C3248 = C12797 + (zCD * C12878);
    const double C1988 = t[1362];
    const double cnst53605 = 0.75 * C1988;
    const double C1736 = t[1363];
    const double cnst53606 = 0.75 * C1736;
    const double C476 = t[1364];
    const double cnst53607 = 0.75 * C476;
    const double C224 = t[1365];
    const double cnst49311 = t[862];
    const double cnst49315 = t[864];
    const double cnst53610 = (cnst49315 + cnst49311) - (0.75 * C224);
    const double cnst53615 =
        ((((cnst53610 - cnst53585) - cnst53584) + cnst53607) + cnst53581) +
        cnst53580;
    const double cnst53620 =
        ((((cnst53615 - cnst53606) - cnst53579) - cnst53578) + cnst53605) -
        cnst53575;
    gx[367] +=
        ((((cnst53620 - cnst53574) + (1.5 * C3248)) + cnst53573) + cnst53572) -
        (1.5 * C3500);
    const double C11698 = t[1539];
    const double C2240 = C11617 + (zCD * C11698);
    const double C9928 = t[1547];
    const double C728 = C9847 + (zCD * C9928);
    const double cnst53633 =
        ((((cnst53610 + cnst53585) + cnst53584) - cnst53607) - cnst53583) -
        cnst53582;
    const double cnst53638 =
        ((((cnst53633 + (1.5 * C728)) - cnst53581) - cnst53580) + cnst53606) -
        cnst53579;
    gx[567] +=
        ((((cnst53638 - cnst53578) + cnst53605) + cnst53577) + cnst53576) -
        (1.5 * C2240);
    const double C62299 = t[2090];
    const double C73937 = t[2089];
    const double C82022 = t[597];
    const double C84843 = t[2086];
    const double cnst12862 = t[3798];
    const double cnst53646 =
        cnst12862 *
        (((C82022 + (zAB * C84843)) + (zCD * C73937)) + (zCD * C62299));
    const double cnst53647 = 0.5 * cnst12862;
    const double C4624 = t[359];
    const double C4638 = t[1434];
    const double C7651 = t[358];
    const double cnst44642 = t[1437];
    const double cnst44645 = t[1442];
    const double cnst44649 = t[1446];
    const double cnst53673 =
        ((cnst44649 - (cnst44645 * C4624)) - (cnst44645 * C7651)) +
        (cnst44642 * C4638);
    const double C4666 = t[715];
    const double C4673 = t[714];
    const double C4680 = t[874];
    const double cnst53676 =
        ((cnst53673 + (cnst44642 * C4666)) + (cnst44642 * C4673)) -
        (cnst53647 * C4680);
    const double C4841 = t[354];
    const double C4848 = t[1430];
    const double C6344 = t[357];
    const double cnst53679 =
        ((cnst53676 - (cnst44645 * C6344)) - (cnst44645 * C4841)) +
        (cnst44642 * C4848);
    const double C4876 = t[351];
    const double C4883 = t[350];
    const double C4890 = t[1426];
    const double cnst53682 =
        ((cnst53679 - (cnst44645 * C4876)) - (cnst44645 * C4883)) +
        (cnst44642 * C4890);
    const double C4918 = t[713];
    const double C4925 = t[712];
    const double C6442 = t[872];
    const double cnst53685 =
        ((cnst53682 + (cnst44642 * C4918)) + (cnst44642 * C4925)) -
        (cnst53647 * C6442);
    const double C5086 = t[710];
    const double C5093 = t[708];
    const double C5100 = t[871];
    const double cnst53688 =
        ((cnst53685 + (cnst44642 * C5086)) + (cnst44642 * C5093)) -
        (cnst53647 * C5100);
    const double C5128 = t[707];
    const double C5135 = t[706];
    const double C6652 = t[870];
    const double cnst53691 =
        ((cnst53688 + (cnst44642 * C5128)) + (cnst44642 * C5135)) -
        (cnst53647 * C6652);
    const double C5170 = t[868];
    const double C6687 = t[867];
    const double cnst53693 =
        (cnst53691 - (cnst53647 * C5170)) - (cnst53647 * C6687);
    gx[187] += cnst53646 + cnst53693;
    gy[437] += cnst53646 + cnst53693;
    gz[62] += cnst53646 + cnst53693;
    const double C11246 = t[798];
    const double C22154 = t[634];
    const double C34015 = t[544];
    const double C38309 = t[2825];
    const double cnst42515 = t[666];
    const double C1855 =
        (((C38309 + cnst42515) + (yAB * C34015)) + (yCD * C22154)) +
        (yCD * C11246);
    const double C22081 = t[511];
    const double C22137 = t[379];
    const double C22145 = t[632];
    const double C1848 =
        (C22081 + (xCD * C22137)) + (xCD * (C22137 + (xCD * C22145)));
    const double C11194 = t[512];
    const double C11195 = t[800];
    const double C1813 = C11194 + (yCD * C11195);
    const double C22065 = t[802];
    const double C22073 = t[636];
    const double C33895 = t[548];
    const double C38201 = t[3089];
    const double cnst42534 = t[677];
    const double C1806 =
        (((C38201 + cnst42534) + (yAB * C33895)) + (xCD * C22065)) +
        (xCD * (C22065 + (xCD * C22073)));
    const double C10951 = t[805];
    const double C21822 = t[649];
    const double C45367 = t[15];
    const double cnst42539 = t[679];
    const double cnst42549 = t[691];
    const double C1603 =
        ((cnst42549 + (xAB * (cnst42539 + (xAB * C45367)))) + (yCD * C21822)) +
        (yCD * C10951);
    const double C21749 = t[521];
    const double C21805 = t[386];
    const double C21813 = t[647];
    const double C1596 =
        (C21749 + (xCD * C21805)) + (xCD * (C21805 + (xCD * C21813)));
    const double C10899 = t[522];
    const double C10900 = t[809];
    const double C1561 = C10899 + (yCD * C10900);
    const double C143561 = t[3436];
    const double C247601 = t[3527];
    const double C42531 = t[1394];
    const double cnst33690 = t[3417];
    const double p = t[6];
    const double C42510 =
        (((3 * C247601) - ((C42531 * C216041) * cnst4)) + (0.75 * cnst33690)) -
        ((C143561 * p) * cnst4);
    const double C42521 = t[1397];
    const double C31691 = C42510 + (xAB * C42521);
    const double C21733 = t[811];
    const double C45127 = t[34];
    const double C82382 = t[698];
    const double cnst39813 = t[3085];
    const double C10890 =
        ((C31691 + C82382) + (xAB * (cnst39813 + (xAB * C45127)))) +
        (xCD * C21733);
    const double C21741 = t[652];
    const double C1554 = C10890 + (xCD * (C21733 + (xCD * C21741)));
    const double C20162 = t[660];
    const double C32154 = t[3078];
    const double C32155 = t[550];
    const double C9476 = t[813];
    const double C343 =
        ((C32154 + (yAB * C32155)) + (yCD * C20162)) + (yCD * C9476);
    const double C20089 = t[527];
    const double C20145 = t[394];
    const double C20153 = t[655];
    const double C336 =
        (C20089 + (xCD * C20145)) + (xCD * (C20145 + (xCD * C20153)));
    const double C9424 = t[528];
    const double C9425 = t[815];
    const double C301 = C9424 + (yCD * C9425);
    const double C20073 = t[817];
    const double C20081 = t[663];
    const double C32034 = t[3096];
    const double C32035 = t[558];
    const double C294 = ((C32034 + (yAB * C32035)) + (xCD * C20073)) +
                        (xCD * (C20073 + (xCD * C20081)));
    const double C215190 = t[1609];
    const double C216049 = t[3117];
    const double C42762 = t[685];
    const double C42766 = t[551];
    const double C42786 = t[2959];
    const double C31826 =
        ((((3 * C215190) - ((C42786 * C216043) * cnst4)) - C216049) + C42762) +
        (xAB * C42766);
    const double C19830 = t[670];
    const double C31823 = t[688];
    const double C42773 = t[1816];
    const double C42776 = t[37];
    const double C9180 =
        ((C31826 + C31823) + (xAB * ((C42766 + C42773) + (xAB * C42776)))) +
        (yCD * C19830);
    const double C9181 = t[820];
    const double C91 = C9180 + (yCD * C9181);
    const double cnst53763 = 0.1875 * C91;
    const double C19757 = t[533];
    const double C19813 = t[399];
    const double C19821 = t[667];
    const double C84 =
        (C19757 + (xCD * C19813)) + (xCD * (C19813 + (xCD * C19821)));
    const double cnst53767 = 0.1875 * C84;
    const double C9129 = t[535];
    const double C9130 = t[822];
    const double C49 = C9129 + (yCD * C9130);
    const double C215387 = t[3057];
    const double C42534 = t[565];
    const double C42555 = t[2898];
    const double cnst0 = t[5];
    const double cnst33718 = t[3438];
    const double cnst53784 =
        ((4 * C215387) - ((cnst33718 + (C42534 * C216041)) * cnst4)) +
        ((3 * C42555) * cnst0);
    const double C143612 = t[563];
    const double C157720 = t[3430];
    const double cnst53791 = ((5 * C42555) * cnst0) -
                             (((C157720 * be) + (C143612 * C216041)) * cnst4);
    const double C157771 = t[562];
    const double C163863 = t[3428];
    const double C215941 = t[2887];
    const double cnst39485 = t[2895];
    const double cnst53799 =
        ((3 * cnst39485) - (((C163863 * be) + (C157771 * C216041)) * cnst4)) +
        C215941;
    const double C163898 = t[559];
    const double C215183 = t[23];
    const double C220637 = t[567];
    const double C235670 = t[537];
    const double C235979 = t[3458];
    const double C235980 = t[3444];
    const double cnst19 = t[14];
    const double cnst2 = t[10];
    const double cnst53813 =
        ((C235979 - ((C163898 * C215183) * cnst2)) - C235980) -
        ((C220637 * C235670) * cnst19);
    const double C166316 = t[3422];
    const double C236248 = t[3036];
    const double C163867 =
        ((7 * C215941) - (((C166316 * be) + (C163898 * C216041)) * cnst4)) -
        (((cnst53813 + (7 * C236248)) * p) * cnst4);
    const double C143565 =
        (cnst53791 + cnst39485) -
        (((cnst53799 - ((C163867 * p) * cnst4)) * p) * cnst4);
    const double C42514 = t[566];
    const double cnst53823 =
        (((cnst53784 - ((C143565 * p) * cnst4)) + C42510) + (xAB * C42514)) +
        C31691;
    const double C19741 = t[823];
    const double C42524 = t[46];
    const double C9120 =
        (cnst53823 + (xAB * ((C42514 + C42521) + (xAB * C42524)))) +
        (xCD * C19741);
    const double C19749 = t[675];
    const double C40 = C9120 + (xCD * (C19741 + (xCD * C19749)));
    const double cnst53825 = (0.1875 * C40) - (0.1875 * C49);
    const double cnst53827 = (cnst53825 - cnst53767) + cnst53763;
    const double cnst53831 =
        (((3 * cnst53827) - (0.5625 * C294)) + (0.5625 * C301)) +
        (0.5625 * C336);
    const double cnst53835 =
        (((cnst53831 - (0.5625 * C343)) - (0.5625 * C1554)) +
         (0.5625 * C1561)) +
        (0.5625 * C1596);
    const double cnst53839 =
        (((cnst53835 - (0.5625 * C1603)) + (0.5625 * C1806)) -
         (0.5625 * C1813)) -
        (0.5625 * C1848);
    gx[624] += cnst53839 + (0.5625 * C1855);
    const double C64069 = t[640];
    const double C75929 = t[639];
    const double C82301 = t[737];
    const double C86517 = t[641];
    const double cnst53843 =
        cnst12862 *
        (((C82301 + (zAB * C86517)) + (zCD * C75929)) + (zCD * C64069));
    const double C7646 = t[1829];
    const double C7653 = t[1826];
    const double C7660 = t[1989];
    const double cnst45747 = t[1993];
    const double cnst53869 =
        ((cnst45747 - (cnst44645 * C7646)) - (cnst44645 * C7653)) +
        (cnst44642 * C7660);
    const double C7688 = t[1415];
    const double C7695 = t[1414];
    const double C7702 = t[901];
    const double cnst53872 =
        ((cnst53869 + (cnst44642 * C7688)) + (cnst44642 * C7695)) -
        (cnst53647 * C7702);
    const double C7856 = t[1821];
    const double C7863 = t[1810];
    const double C7870 = t[1988];
    const double cnst53875 =
        ((cnst53872 - (cnst44645 * C7856)) - (cnst44645 * C7863)) +
        (cnst44642 * C7870);
    const double C7898 = t[1807];
    const double C7905 = t[1806];
    const double C7912 = t[1987];
    const double cnst53878 =
        ((cnst53875 - (cnst44645 * C7898)) - (cnst44645 * C7905)) +
        (cnst44642 * C7912);
    const double C7940 = t[1413];
    const double C7947 = t[1412];
    const double C7954 = t[898];
    const double cnst53881 =
        ((cnst53878 + (cnst44642 * C7940)) + (cnst44642 * C7947)) -
        (cnst53647 * C7954);
    const double C8108 = t[1411];
    const double C8115 = t[1410];
    const double C8122 = t[896];
    const double cnst53884 =
        ((cnst53881 + (cnst44642 * C8108)) + (cnst44642 * C8115)) -
        (cnst53647 * C8122);
    const double C8150 = t[1409];
    const double C8157 = t[1408];
    const double C8164 = t[895];
    const double cnst53887 =
        ((cnst53884 + (cnst44642 * C8150)) + (cnst44642 * C8157)) -
        (cnst53647 * C8164);
    const double C8192 = t[894];
    const double C8199 = t[893];
    gy[187] +=
        ((cnst53887 - (cnst53647 * C8192)) - (cnst53647 * C8199)) + cnst53843;
    const double C139385 = t[1971];
    const double C218131 = t[2094];
    const double cnst28192 = t[3569];
    const double cnst43296 = t[984];
    const double cnst53900 =
        ((3 * cnst43296) - ((cnst28192 + (C139385 * C216044)) * cnst4)) +
        (3 * C218131);
    const double C202265 = t[1962];
    const double cnst53901 = C202265 * cnst4;
    const double C186734 = t[1327];
    const double C202003 = t[1968];
    const double cnst32122 = t[2004];
    const double cnst53908 =
        ((2 * cnst32122) - (((C186734 * be) + (C202003 * C216044)) * cnst4)) +
        cnst53901;
    const double C210579 = t[1967];
    const double C213751 = t[1324];
    const double C218432 = t[816];
    const double cnst53915 =
        ((2.5 * cnst53901) - (((C213751 * be) + (C210579 * C216044)) * cnst4)) +
        C218432;
    const double C215201 = t[17];
    const double C231702 = t[1964];
    const double C233616 = t[1980];
    const double C235676 = t[20];
    const double C236055 = t[3572];
    const double C236056 = t[3571];
    const double cnst53930 =
        ((C236055 - ((C231702 * C215201) * cnst2)) - C236056) -
        ((C233616 * C235676) * cnst19);
    const double C236220 = t[2018];
    const double C232361 = cnst53930 + ((3 * C236220) * cnst2);
    const double C210563 = t[1963];
    const double C235528 = t[19];
    const double C235874 = t[1965];
    const double C235975 = t[761];
    const double C235976 = t[760];
    const double cnst53940 =
        ((C235975 - ((C210563 * C215201) * cnst2)) - C235976) -
        (C235528 * C235874);
    const double C236204 = t[60];
    const double C213709 = cnst53940 + ((3 * C236204) * cnst2);
    const double C215193 = t[39];
    const double C235674 = t[42];
    const double cnst53944 =
        (-(((C213709 * C215193) * cnst2) + ((C232361 * C235674) * cnst19))) * p;
    const double C213677 = t[1966];
    const double C215146 = t[1322];
    const double cnst40552 = t[33];
    const double C213757 =
        ((3 * cnst40552) - (((C215146 * be) + (C213677 * C216044)) * cnst4)) -
        (cnst53944 * cnst4);
    const double C218098 =
        (cnst53908 - (((cnst53915 - ((C213757 * p) * cnst4)) * p) * cnst4)) * p;
    const double C137878 = t[601];
    const double C93378 = t[1939];
    const double C126852 =
        ((cnst53900 - (C218098 * cnst4)) + C93378) + (zAB * C137878);
    const double C42181 = t[78];
    const double cnst53952 = C126852 + C42181;
    const double C108620 = t[1977];
    const double C120480 = t[1975];
    const double C131068 = t[607];
    const double cnst53953 =
        cnst12862 *
        (((cnst53952 + (zAB * C131068)) + (zCD * C120480)) + (zCD * C108620));
    const double C7648 = t[1907];
    const double C7655 = t[1905];
    const double C7662 = t[2061];
    const double cnst45833 = t[2065];
    const double cnst53979 =
        ((cnst45833 - (cnst44645 * C7648)) - (cnst44645 * C7655)) +
        (cnst44642 * C7662);
    const double C7690 = t[1425];
    const double C7697 = t[1424];
    const double C7704 = t[911];
    const double cnst53982 =
        ((cnst53979 + (cnst44642 * C7690)) + (cnst44642 * C7697)) -
        (cnst53647 * C7704);
    const double C7858 = t[1902];
    const double C7865 = t[1900];
    const double C7872 = t[2060];
    const double cnst53985 =
        ((cnst53982 - (cnst44645 * C7858)) - (cnst44645 * C7865)) +
        (cnst44642 * C7872);
    const double C7900 = t[1899];
    const double C7907 = t[1897];
    const double C7914 = t[2053];
    const double cnst53988 =
        ((cnst53985 - (cnst44645 * C7900)) - (cnst44645 * C7907)) +
        (cnst44642 * C7914);
    const double C7942 = t[1423];
    const double C7949 = t[1422];
    const double C7956 = t[907];
    const double cnst53991 =
        ((cnst53988 + (cnst44642 * C7942)) + (cnst44642 * C7949)) -
        (cnst53647 * C7956);
    const double C8110 = t[1421];
    const double C8117 = t[1419];
    const double C8124 = t[905];
    const double cnst53994 =
        ((cnst53991 + (cnst44642 * C8110)) + (cnst44642 * C8117)) -
        (cnst53647 * C8124);
    const double C8152 = t[1418];
    const double C8159 = t[1417];
    const double C8166 = t[904];
    const double cnst53997 =
        ((cnst53994 + (cnst44642 * C8152)) + (cnst44642 * C8159)) -
        (cnst53647 * C8166);
    const double C8194 = t[903];
    const double C8201 = t[902];
    gz[187] +=
        ((cnst53997 - (cnst53647 * C8194)) - (cnst53647 * C8201)) + cnst53953;
    const double C137369 = t[32];
    const double C200706 = t[1794];
    const double C218671 = t[143];
    const double cnst44320 = t[1382];
    const double cnst54007 =
        ((C200706 * cnst4) - ((cnst44320 + (C137369 * C216044)) * cnst4)) +
        C218671;
    const double C218126 = t[716];
    const double C235521 = t[22];
    const double C137351 = cnst54007 - (C235521 * C218126);
    const double C138470 = t[146];
    const double C218059 = t[48];
    const double C218089 = t[31];
    const double cnst44326 = t[1387];
    const double cnst54016 =
        ((3 * C218059) - ((cnst44326 + (C138470 * C216044)) * cnst4)) +
        (3 * C218089);
    const double C138412 = t[57];
    const double C154216 = t[749];
    const double cnst19652 = t[29];
    const double cnst54023 =
        ((4 * C218089) - (((C154216 * be) + (C138412 * C216044)) * cnst4)) +
        cnst19652;
    const double C201974 = t[54];
    const double C210605 = t[748];
    const double C218360 = t[8];
    const double cnst54030 =
        ((2.5 * cnst19652) - (((C210605 * be) + (C201974 * C216044)) * cnst4)) +
        C218360;
    const double C210296 = t[5188];
    const double C213703 = t[744];
    const double cnst54037 = ((3 * C210296) * cnst4) -
                             (((C213703 * be) + (C210563 * C216044)) * cnst4);
    const double C210611 = cnst54037 - ((C213709 * p) * cnst4);
    const double C202061 = cnst54030 - ((C210611 * p) * cnst4);
    const double C138469 = cnst54023 - ((C202061 * p) * cnst4);
    const double C138451 = cnst54016 - ((C138469 * p) * cnst4);
    const double C48137 = t[1938];
    const double C126007 = (C138451 + C48137) + (zAB * C137351);
    const double C104195 = t[152];
    const double C115500 = t[148];
    const double cnst54048 =
        cnst12862 *
        (((C126852 + (yAB * C126007)) + (zCD * C115500)) + (zCD * C104195));
    const double C1348 = t[2075];
    const double C1355 = t[2072];
    const double C1362 = t[2071];
    const double cnst45854 = t[2080];
    const double cnst54074 =
        ((cnst45854 - (cnst44645 * C1348)) - (cnst44645 * C1355)) +
        (cnst44642 * C1362);
    const double C1390 = t[1498];
    const double C1397 = t[1497];
    const double C1404 = t[925];
    const double cnst54077 =
        ((cnst54074 + (cnst44642 * C1390)) + (cnst44642 * C1397)) -
        (cnst53647 * C1404);
    const double C2818 = t[2066];
    const double C2825 = t[2059];
    const double C2832 = t[2069];
    const double cnst54080 =
        ((cnst54077 - (cnst44645 * C2818)) - (cnst44645 * C2825)) +
        (cnst44642 * C2832);
    const double C2860 = t[2056];
    const double C2867 = t[2055];
    const double C2874 = t[2067];
    const double cnst54083 =
        ((cnst54080 - (cnst44645 * C2860)) - (cnst44645 * C2867)) +
        (cnst44642 * C2874);
    const double C2902 = t[1494];
    const double C2909 = t[1492];
    const double C2916 = t[921];
    const double cnst54086 =
        ((cnst54083 + (cnst44642 * C2902)) + (cnst44642 * C2909)) -
        (cnst53647 * C2916);
    const double C4330 = t[1949];
    const double C4337 = t[1935];
    const double C4344 = t[917];
    const double cnst54089 =
        ((cnst54086 + (cnst44642 * C4330)) + (cnst44642 * C4337)) -
        (cnst53647 * C4344);
    const double C4372 = t[1931];
    const double C4379 = t[1929];
    const double C4386 = t[916];
    const double cnst54092 =
        ((cnst54089 + (cnst44642 * C4372)) + (cnst44642 * C4379)) -
        (cnst53647 * C4386);
    const double C4414 = t[915];
    const double C4421 = t[914];
    gz[287] +=
        ((cnst54092 - (cnst53647 * C4414)) - (cnst53647 * C4421)) + cnst54048;
    const double C139106 = t[164];
    const double C218121 = t[2013];
    const double cnst28849 = t[4176];
    const double cnst42990 = t[861];
    const double cnst54105 =
        ((3 * cnst42990) - ((cnst28849 + (C139106 * C216044)) * cnst4)) +
        (3 * C218121);
    const double C202236 = t[9];
    const double cnst54106 = C202236 * cnst4;
    const double C162722 = t[787];
    const double C201944 = t[162];
    const double cnst32243 = t[2088];
    const double cnst54113 =
        ((2 * cnst32243) - (((C162722 * be) + (C201944 * C216044)) * cnst4)) +
        cnst54106;
    const double C210534 = t[161];
    const double C213735 = t[786];
    const double C218431 = t[38];
    const double cnst54120 =
        ((2.5 * cnst54106) - (((C213735 * be) + (C210534 * C216044)) * cnst4)) +
        C218431;
    const double cnst54132 =
        (-(((C213709 * C215183) * cnst2) + ((C232361 * C235670) * cnst19))) * p;
    const double C213662 = t[157];
    const double C215130 = t[785];
    const double cnst42382 = t[650];
    const double C213741 =
        ((3 * cnst42382) - (((C215130 * be) + (C213662 * C216044)) * cnst4)) -
        (cnst54132 * cnst4);
    const double C218097 =
        (cnst54113 - (((cnst54120 - ((C213741 * p) * cnst4)) * p) * cnst4)) * p;
    const double C137342 = t[598];
    const double C48127 = t[642];
    const double C126573 =
        ((cnst54105 - (C218097 * cnst4)) + C48127) + (zAB * C137342);
    const double cnst54140 = C126573 + C40445;
    const double C106850 = t[1395];
    const double C118488 = t[1393];
    const double C129394 = t[600];
    const double cnst54141 =
        cnst12862 *
        (((cnst54140 + (zAB * C129394)) + (zCD * C118488)) + (zCD * C106850));
    const double C6136 = t[2015];
    const double C6143 = t[2011];
    const double C6150 = t[139];
    const double cnst46662 = t[140];
    const double cnst54167 =
        ((cnst46662 - (cnst44645 * C6136)) - (cnst44645 * C6143)) +
        (cnst44642 * C6150);
    const double C6178 = t[1491];
    const double C6185 = t[1488];
    const double C6192 = t[990];
    const double cnst54170 =
        ((cnst54167 + (cnst44642 * C6178)) + (cnst44642 * C6185)) -
        (cnst53647 * C6192);
    const double C6346 = t[2005];
    const double C6353 = t[2002];
    const double C6360 = t[138];
    const double cnst54173 =
        ((cnst54170 - (cnst44645 * C6346)) - (cnst44645 * C6353)) +
        (cnst44642 * C6360);
    const double C6388 = t[1998];
    const double C6395 = t[1995];
    const double C6402 = t[136];
    const double cnst54176 =
        ((cnst54173 - (cnst44645 * C6388)) - (cnst44645 * C6395)) +
        (cnst44642 * C6402);
    const double C6430 = t[1484];
    const double C6437 = t[1483];
    const double C6444 = t[986];
    const double cnst54179 =
        ((cnst54176 + (cnst44642 * C6430)) + (cnst44642 * C6437)) -
        (cnst53647 * C6444);
    const double C6598 = t[1468];
    const double C6605 = t[1455];
    const double C6612 = t[985];
    const double cnst54182 =
        ((cnst54179 + (cnst44642 * C6598)) + (cnst44642 * C6605)) -
        (cnst53647 * C6612);
    const double C6640 = t[1454];
    const double C6647 = t[1453];
    const double C6654 = t[983];
    const double cnst54185 =
        ((cnst54182 + (cnst44642 * C6640)) + (cnst44642 * C6647)) -
        (cnst53647 * C6654);
    const double C6682 = t[913];
    const double C6689 = t[912];
    gz[437] +=
        ((cnst54185 - (cnst53647 * C6682)) - (cnst53647 * C6689)) + cnst54141;
    const double C216817 = t[623];
    const double C216912 = t[5169];
    const double C92849 = t[1736];
    const double cnst36124 = t[616];
    const double C92831 =
        ((cnst36124 - ((C92849 * C216044) * cnst4)) + (3 * C216817)) -
        (C235521 * C216912);
    const double cnst42197 = t[603];
    const double C81456 = (C53601 + cnst42197) + (zAB * C92831);
    const double C59644 = t[1381];
    const double C70949 = t[1379];
    const double cnst42776 = t[740];
    const double cnst54197 =
        cnst12862 *
        (((cnst42776 + (yAB * C81456)) + (zCD * C70949)) + (zCD * C59644));
    const double C1346 = t[3563];
    const double C1353 = t[3558];
    const double C1360 = t[150];
    const double cnst46683 = t[151];
    const double cnst54223 =
        ((cnst46683 - (cnst44645 * C1346)) - (cnst44645 * C1353)) +
        (cnst44642 * C1360);
    const double C1388 = t[2049];
    const double C1395 = t[2047];
    const double C1402 = t[1002];
    const double cnst54226 =
        ((cnst54223 + (cnst44642 * C1388)) + (cnst44642 * C1395)) -
        (cnst53647 * C1402);
    const double C2816 = t[3543];
    const double C2823 = t[3528];
    const double C2830 = t[142];
    const double cnst54229 =
        ((cnst54226 - (cnst44645 * C2816)) - (cnst44645 * C2823)) +
        (cnst44642 * C2830);
    const double C2858 = t[3521];
    const double C2865 = t[3517];
    const double C2872 = t[141];
    const double cnst54232 =
        ((cnst54229 - (cnst44645 * C2858)) - (cnst44645 * C2865)) +
        (cnst44642 * C2872);
    const double C2900 = t[2039];
    const double C2907 = t[2037];
    const double C2914 = t[998];
    const double cnst54235 =
        ((cnst54232 + (cnst44642 * C2900)) + (cnst44642 * C2907)) -
        (cnst53647 * C2914);
    const double C4328 = t[2012];
    const double C4335 = t[2007];
    const double C4342 = t[994];
    const double cnst54238 =
        ((cnst54235 + (cnst44642 * C4328)) + (cnst44642 * C4335)) -
        (cnst53647 * C4342);
    const double C4370 = t[2006];
    const double C4377 = t[2001];
    const double C4384 = t[993];
    const double cnst54241 =
        ((cnst54238 + (cnst44642 * C4370)) + (cnst44642 * C4377)) -
        (cnst53647 * C4384);
    const double C4412 = t[992];
    const double C4419 = t[991];
    gy[287] +=
        ((cnst54241 - (cnst53647 * C4412)) - (cnst53647 * C4419)) + cnst54197;
    const double C42163 = t[28];
    const double C81436 = t[1372];
    const double cnst38091 = t[1956];
    const double C69929 = (C42163 + cnst38091) + (zAB * C81436);
    const double C42190 = t[55];
    const double C81466 = t[1378];
    const double cnst38143 = t[1973];
    const double C69953 = (C42190 + cnst38143) + (zAB * C81466);
    const double C58759 = C69953 + (zCD * C69929);
    const double C42217 = t[2899];
    const double C69937 = t[1182];
    const double C81496 = t[1390];
    const double cnst42648 = t[721];
    const double C58783 =
        ((C42217 + cnst42648) + (zAB * C81496)) + (zCD * C69937);
    const double C331 = t[246];
    const double C373 = t[232];
    const double C415 = t[240];
    const double cnst46899 = t[248];
    const double cnst54276 =
        ((cnst46899 - (cnst44645 * C331)) - (cnst44645 * C373)) +
        (cnst44642 * C415);
    const double C583 = t[2159];
    const double C625 = t[2153];
    const double C667 = t[1028];
    const double cnst54279 =
        ((cnst54276 + (cnst44642 * C583)) + (cnst44642 * C625)) -
        (cnst53647 * C667);
    const double C1591 = t[217];
    const double C1633 = t[214];
    const double C1675 = t[231];
    const double cnst54282 =
        ((cnst54279 - (cnst44645 * C1591)) - (cnst44645 * C1633)) +
        (cnst44642 * C1675);
    const double C1843 = t[210];
    const double C1885 = t[207];
    const double C1927 = t[224];
    const double cnst54285 =
        ((cnst54282 - (cnst44645 * C1843)) - (cnst44645 * C1885)) +
        (cnst44642 * C1927);
    const double C2095 = t[2142];
    const double C2137 = t[2139];
    const double C2179 = t[1024];
    const double cnst54288 =
        ((cnst54285 + (cnst44642 * C2095)) + (cnst44642 * C2137)) -
        (cnst53647 * C2179);
    const double C3103 = t[125];
    const double C3145 = t[122];
    const double C3187 = t[1019];
    const double cnst54291 =
        ((cnst54288 + (cnst44642 * C3103)) + (cnst44642 * C3145)) -
        (cnst53647 * C3187);
    const double C3355 = t[116];
    const double C3397 = t[112];
    const double C3439 = t[1015];
    const double cnst54294 =
        ((cnst54291 + (cnst44642 * C3355)) + (cnst44642 * C3397)) -
        (cnst53647 * C3439);
    const double C3607 = t[1010];
    const double C3649 = t[1007];
    gy[311] += ((cnst54294 - (cnst53647 * C3607)) - (cnst53647 * C3649)) +
               (cnst12862 * (C58783 + (yCD * C58759)));
    const double C506 = t[267];
    const double C513 = t[266];
    const double C520 = t[254];
    const double cnst46920 = t[255];
    const double cnst54324 =
        ((cnst46920 - (cnst44645 * C506)) - (cnst44645 * C513)) +
        (cnst44642 * C520);
    const double C758 = t[2191];
    const double C765 = t[2184];
    const double C772 = t[1034];
    const double cnst54327 =
        ((cnst54324 + (cnst44642 * C758)) + (cnst44642 * C765)) -
        (cnst53647 * C772);
    const double C1766 = t[264];
    const double C1773 = t[263];
    const double C1780 = t[253];
    const double cnst54330 =
        ((cnst54327 - (cnst44645 * C1766)) - (cnst44645 * C1773)) +
        (cnst44642 * C1780);
    const double C2018 = t[262];
    const double C2025 = t[261];
    const double C2032 = t[252];
    const double cnst54333 =
        ((cnst54330 - (cnst44645 * C2018)) - (cnst44645 * C2025)) +
        (cnst44642 * C2032);
    const double C2270 = t[2166];
    const double C2277 = t[2165];
    const double C2284 = t[1033];
    const double cnst54336 =
        ((cnst54333 + (cnst44642 * C2270)) + (cnst44642 * C2277)) -
        (cnst53647 * C2284);
    const double C3278 = t[134];
    const double C3285 = t[131];
    const double C3292 = t[1032];
    const double cnst54339 =
        ((cnst54336 + (cnst44642 * C3278)) + (cnst44642 * C3285)) -
        (cnst53647 * C3292);
    const double C3530 = t[128];
    const double C3537 = t[127];
    const double C3544 = t[1031];
    const double cnst54342 =
        ((cnst54339 + (cnst44642 * C3530)) + (cnst44642 * C3537)) -
        (cnst53647 * C3544);
    const double C3782 = t[1030];
    const double C3789 = t[1029];
    const double C58904 = t[1183];
    gy[307] += ((cnst54342 - (cnst53647 * C3782)) - (cnst53647 * C3789)) +
               (cnst12862 * (C58783 + (zCD * C58904)));
    const double C101236 = t[612];
    const double C112108 = t[1201];
    const double C112164 = t[1199];
    const double C1901 = (C112108 + (yCD * C112164)) + (yCD * C101236);
    const double C112036 = t[4034];
    const double C112148 = t[2939];
    const double C112156 = t[364];
    const double C1894 =
        (C112036 + (xCD * C112148)) + (xCD * (C112148 + (xCD * C112156)));
    const double cnst54352 = 0.1875 * cnst12862;
    const double C1859 = t[1297];
    const double cnst54353 = cnst54352 * C1859;
    const double C1852 = t[1298];
    const double cnst54354 = cnst54352 * C1852;
    const double C1817 = t[1299];
    const double cnst54355 = cnst54352 * C1817;
    const double C1810 = t[1300];
    const double cnst54356 = cnst54352 * C1810;
    const double C100941 = t[617];
    const double C111776 = t[1211];
    const double C111832 = t[1209];
    const double C1649 = (C111776 + (yCD * C111832)) + (yCD * C100941);
    const double C111704 = t[4056];
    const double C111816 = t[2962];
    const double C111824 = t[368];
    const double C1642 =
        (C111704 + (xCD * C111816)) + (xCD * (C111816 + (xCD * C111824)));
    const double C1607 = t[1301];
    const double cnst54364 = cnst54352 * C1607;
    const double C1600 = t[1302];
    const double cnst54365 = cnst54352 * C1600;
    const double C1565 = t[1303];
    const double cnst54366 = cnst54352 * C1565;
    const double C1558 = t[1304];
    const double cnst54367 = cnst54352 * C1558;
    const double C110116 = t[1218];
    const double C110172 = t[1215];
    const double C99466 = t[619];
    const double C389 = (C110116 + (yCD * C110172)) + (yCD * C99466);
    const double C110044 = t[4070];
    const double C110156 = t[2971];
    const double C110164 = t[372];
    const double C382 =
        (C110044 + (xCD * C110156)) + (xCD * (C110156 + (xCD * C110164)));
    const double C347 = t[1305];
    const double cnst54375 = cnst54352 * C347;
    const double C340 = t[1306];
    const double cnst54376 = cnst54352 * C340;
    const double C305 = t[1307];
    const double cnst54377 = cnst54352 * C305;
    const double C298 = t[1308];
    const double cnst54378 = cnst54352 * C298;
    const double C109784 = t[1225];
    const double C109840 = t[1223];
    const double C99171 = t[621];
    const double C137 = (C109784 + (yCD * C109840)) + (yCD * C99171);
    const double cnst54381 = cnst44645 * C137;
    const double C109712 = t[4084];
    const double C109824 = t[3008];
    const double C109832 = t[377];
    const double C130 =
        (C109712 + (xCD * C109824)) + (xCD * (C109824 + (xCD * C109832)));
    const double cnst54385 = cnst44645 * C130;
    const double cnst54386 = 0.0625 * cnst12862;
    const double C95 = t[1309];
    const double cnst54387 = cnst54386 * C95;
    const double C88 = t[1311];
    const double cnst54388 = cnst54386 * C88;
    const double C53 = t[1313];
    const double cnst54389 = cnst54386 * C53;
    const double C46 = t[1314];
    const double cnst54390 = cnst54386 * C46;
    const double cnst54391 = cnst54389 - cnst54390;
    const double cnst54395 =
        (((cnst54391 - cnst54388) + cnst54387) + cnst54385) - cnst54381;
    const double cnst42593 = t[711];
    const double cnst54401 =
        (((((3 * cnst54395) + cnst54378) - cnst54377) + cnst54376) -
         cnst54375) -
        (cnst42593 * C382);
    const double cnst54406 =
        ((((cnst54401 + (cnst42593 * C389)) + cnst54367) - cnst54366) +
         cnst54365) -
        cnst54364;
    const double cnst54410 =
        (((cnst54406 - (cnst42593 * C1642)) + (cnst42593 * C1649)) -
         cnst54356) +
        cnst54355;
    gz[614] += (((cnst54410 - cnst54354) + cnst54353) + (cnst42593 * C1894)) -
               (cnst42593 * C1901);
    const double C102955 = t[423];
    const double C114085 = t[158];
    const double C125597 = t[510];
    const double C135767 = t[4763];
    const double C137708 = t[3540];
    const double C3371 =
        (((C135767 + (yAB * C137708)) + (yAB * C125597)) + (yCD * C114085)) +
        (yCD * C102955);
    const double C114012 = t[883];
    const double C114068 = t[875];
    const double C114076 = t[155];
    const double C3364 =
        (C114012 + (xCD * C114068)) + (xCD * (C114068 + (xCD * C114076)));
    const double C102903 = t[887];
    const double C102904 = t[425];
    const double C3329 = C102903 + (yCD * C102904);
    const double C125477 = t[517];
    const double C135569 = t[4349];
    const double C137504 = t[3553];
    const double C218615 = t[514];
    const double C218616 = t[2329];
    const double C113995 =
        (((C218615 - ((C135569 * C216041) * cnst4)) - C218616) +
         (yAB * C137504)) +
        (yAB * C125477);
    const double C113996 = t[260];
    const double C114004 = t[160];
    const double C3322 =
        (C113995 + (xCD * C113996)) + (xCD * (C113996 + (xCD * C114004)));
    const double C133274 = t[4058];
    const double C137162 = t[3493];
    const double C137171 = t[1922];
    const double C218546 = t[259];
    const double C218547 = t[4712];
    const double C113752 =
        (((C218546 - ((C133274 * C216043) * cnst4)) - C218547) +
         (xAB * C137162)) +
        (xAB * (C137162 + (xAB * C137171)));
    const double C102660 = t[432];
    const double C113753 = t[175];
    const double C3119 = (C113752 + (yCD * C113753)) + (yCD * C102660);
    const double C113680 = t[909];
    const double C113736 = t[899];
    const double C113744 = t[171];
    const double C3112 =
        (C113680 + (xCD * C113736)) + (xCD * (C113736 + (xCD * C113744)));
    const double C102608 = t[919];
    const double C102609 = t[438];
    const double C3077 = C102608 + (yCD * C102609);
    const double C113664 = t[269];
    const double C133040 = t[2508];
    const double C136946 = t[3508];
    const double C136955 = t[1941];
    const double C102599 =
        ((C133040 + (xAB * C136946)) + (xAB * (C136946 + (xAB * C136955)))) +
        (xCD * C113664);
    const double C113672 = t[177];
    const double C3070 = C102599 + (xCD * (C113664 + (xCD * C113672)));
    const double cnst54460 =
        ((3 * cnst54391) + (cnst54352 * C88)) - (cnst54352 * C95);
    const double cnst54465 =
        ((((cnst54460 + cnst54378) - cnst54377) - cnst54376) + cnst54375) -
        cnst54367;
    const double cnst54470 =
        ((((cnst54465 + cnst54366) + cnst54365) - cnst54364) + cnst54356) -
        cnst54355;
    const double cnst54474 =
        (((cnst54470 - cnst54354) + cnst54353) + (cnst42593 * C3070)) -
        (cnst42593 * C3077);
    const double cnst54477 =
        ((cnst54474 - (cnst42593 * C3112)) + (cnst42593 * C3119)) -
        (cnst42593 * C3322);
    gz[374] += ((cnst54477 + (cnst42593 * C3329)) + (cnst42593 * C3364)) -
               (cnst42593 * C3371);
    const double C101480 = t[441];
    const double C112425 = t[182];
    const double C124140 = t[2054];
    const double cnst44511 = t[1407];
    const double C2111 =
        ((cnst44511 + (zAB * C124140)) + (yCD * C112425)) + (yCD * C101480);
    const double C112352 = t[4721];
    const double C112408 = t[2558];
    const double C112416 = t[180];
    const double C2104 =
        (C112352 + (xCD * C112408)) + (xCD * (C112408 + (xCD * C112416)));
    const double C101428 = t[4722];
    const double C101429 = t[447];
    const double C2069 = C101428 + (yCD * C101429);
    const double C112336 = t[272];
    const double C112344 = t[187];
    const double C124020 = t[2064];
    const double cnst29345 = t[4794];
    const double C2062 = ((cnst29345 + (zAB * C124020)) + (xCD * C112336)) +
                         (xCD * (C112336 + (xCD * C112344)));
    const double C110433 = t[194];
    const double C122373 = t[2070];
    const double C99710 = t[450];
    const double cnst32736 = t[2499];
    const double C599 =
        ((cnst32736 + (zAB * C122373)) + (yCD * C110433)) + (yCD * C99710);
    const double C110360 = t[4775];
    const double C110416 = t[2577];
    const double C110424 = t[192];
    const double C592 =
        (C110360 + (xCD * C110416)) + (xCD * (C110416 + (xCD * C110424)));
    const double C99658 = t[4777];
    const double C99659 = t[452];
    const double C557 = C99658 + (yCD * C99659);
    const double C110344 = t[275];
    const double C110352 = t[197];
    const double C122253 = t[2077];
    const double cnst49007 = t[759];
    const double C550 = ((cnst49007 + (zAB * C122253)) + (xCD * C110344)) +
                        (xCD * (C110344 + (xCD * C110352)));
    const double cnst54514 =
        ((((cnst54460 - cnst54378) + cnst54377) + cnst54376) - cnst54375) +
        (cnst42593 * C550);
    const double cnst54517 =
        ((cnst54514 - (cnst42593 * C557)) - (cnst42593 * C592)) +
        (cnst42593 * C599);
    const double cnst54522 =
        ((((cnst54517 + cnst54367) - cnst54366) - cnst54365) + cnst54364) +
        cnst54356;
    const double cnst54527 =
        ((((cnst54522 - cnst54355) - cnst54354) + cnst54353) -
         (cnst42593 * C2062)) +
        (cnst42593 * C2069);
    gz[574] += (cnst54527 + (cnst42593 * C2104)) - (cnst42593 * C2111);
    const double C101193 = t[1204];
    const double C101194 = t[757];
    const double C1866 = C101193 + (zCD * C101194);
    const double C101142 = t[4037];
    const double C101143 = t[765];
    const double C1824 = C101142 + (zCD * C101143);
    const double C100898 = t[1213];
    const double C100899 = t[770];
    const double C1614 = C100898 + (zCD * C100899);
    const double C100847 = t[4065];
    const double C100848 = t[776];
    const double C1572 = C100847 + (zCD * C100848);
    const double C99423 = t[1219];
    const double C99424 = t[780];
    const double C354 = C99423 + (zCD * C99424);
    const double C99372 = t[4080];
    const double C99373 = t[784];
    const double C312 = C99372 + (zCD * C99373);
    const double C99128 = t[1226];
    const double C99129 = t[797];
    const double C102 = C99128 + (zCD * C99129);
    const double cnst54542 = cnst44645 * C102;
    const double C99077 = t[4086];
    const double C99078 = t[810];
    const double C60 = C99077 + (zCD * C99078);
    const double cnst54546 = (cnst44645 * C60) - (cnst54389 + cnst54390);
    const double cnst54549 = ((cnst54546 + cnst54388) + cnst54387) - cnst54542;
    const double cnst54554 =
        ((((3 * cnst54549) + cnst54378) + cnst54377) - (cnst42593 * C312)) -
        cnst54376;
    const double cnst54559 =
        ((((cnst54554 - cnst54375) + (cnst42593 * C354)) + cnst54367) +
         cnst54366) -
        (cnst42593 * C1572);
    const double cnst54564 =
        ((((cnst54559 - cnst54365) - cnst54364) + (cnst42593 * C1614)) -
         cnst54356) -
        cnst54355;
    gz[622] += (((cnst54564 + (cnst42593 * C1824)) + cnst54354) + cnst54353) -
               (cnst42593 * C1866);
    const double C56685 = t[468];
    const double C67557 = t[1576];
    const double C67613 = t[3796];
    const double C1899 = (C67557 + (yCD * C67613)) + (yCD * C56685);
    const double C67485 = t[183];
    const double C67597 = t[173];
    const double C67605 = t[218];
    const double C1892 =
        (C67485 + (xCD * C67597)) + (xCD * (C67597 + (xCD * C67605)));
    const double C1857 = t[1317];
    const double cnst54575 = cnst54352 * C1857;
    const double C1850 = t[1318];
    const double cnst54576 = cnst54352 * C1850;
    const double C1815 = t[1320];
    const double cnst54577 = cnst54352 * C1815;
    const double C1808 = t[1321];
    const double cnst54578 = cnst54352 * C1808;
    const double C56390 = t[470];
    const double C67225 = t[1567];
    const double C67281 = t[3756];
    const double C1647 = (C67225 + (yCD * C67281)) + (yCD * C56390);
    const double C67153 = t[144];
    const double C67265 = t[137];
    const double C67273 = t[225];
    const double C1640 =
        (C67153 + (xCD * C67265)) + (xCD * (C67265 + (xCD * C67273)));
    const double C1605 = t[1323];
    const double cnst54586 = cnst54352 * C1605;
    const double C1598 = t[1325];
    const double cnst54587 = cnst54352 * C1598;
    const double C1563 = t[1326];
    const double cnst54588 = cnst54352 * C1563;
    const double C1556 = t[1328];
    const double cnst54589 = cnst54352 * C1556;
    const double C54915 = t[472];
    const double C65565 = t[1561];
    const double C65621 = t[3769];
    const double C387 = (C65565 + (yCD * C65621)) + (yCD * C54915);
    const double C65493 = t[168];
    const double C65605 = t[163];
    const double C65613 = t[233];
    const double C380 =
        (C65493 + (xCD * C65605)) + (xCD * (C65605 + (xCD * C65613)));
    const double C345 = t[1329];
    const double cnst54597 = cnst54352 * C345;
    const double C338 = t[1332];
    const double cnst54598 = cnst54352 * C338;
    const double C303 = t[1333];
    const double cnst54599 = cnst54352 * C303;
    const double C296 = t[1334];
    const double cnst54600 = cnst54352 * C296;
    const double C54620 = t[474];
    const double C65233 = t[1554];
    const double C65289 = t[3785];
    const double C135 = (C65233 + (yCD * C65289)) + (yCD * C54620);
    const double cnst54603 = cnst44645 * C135;
    const double C65161 = t[153];
    const double C65273 = t[149];
    const double C65281 = t[241];
    const double C128 =
        (C65161 + (xCD * C65273)) + (xCD * (C65273 + (xCD * C65281)));
    const double cnst54607 = cnst44645 * C128;
    const double C93 = t[1335];
    const double cnst54608 = cnst54386 * C93;
    const double C86 = t[1337];
    const double cnst54609 = cnst54386 * C86;
    const double C51 = t[1339];
    const double cnst54610 = cnst54386 * C51;
    const double C44 = t[1340];
    const double cnst54611 = cnst54386 * C44;
    const double cnst54612 = cnst54610 - cnst54611;
    const double cnst54616 =
        (((cnst54612 - cnst54609) + cnst54608) + cnst54607) - cnst54603;
    const double cnst54622 =
        (((((3 * cnst54616) + cnst54600) - cnst54599) + cnst54598) -
         cnst54597) -
        (cnst42593 * C380);
    const double cnst54627 =
        ((((cnst54622 + (cnst42593 * C387)) + cnst54589) - cnst54588) +
         cnst54587) -
        cnst54586;
    const double cnst54631 =
        (((cnst54627 - (cnst42593 * C1640)) + (cnst42593 * C1647)) -
         cnst54578) +
        cnst54577;
    gy[614] += (((cnst54631 - cnst54576) + cnst54575) + (cnst42593 * C1892)) -
               (cnst42593 * C1899);
    const double C130680 = t[1894];
    const double C34632 = t[58];
    const double C58404 = t[323];
    const double C69534 = t[111];
    const double C81046 = t[948];
    const double C3369 =
        (((C34632 + C130680) + (yAB * C81046)) + (yCD * C69534)) +
        (yCD * C58404);
    const double C69461 = t[568];
    const double C69517 = t[564];
    const double C69525 = t[107];
    const double C3362 =
        (C69461 + (xCD * C69517)) + (xCD * (C69517 + (xCD * C69525)));
    const double C58352 = t[570];
    const double C58353 = t[325];
    const double C3327 = C58352 + (yCD * C58353);
    const double C130560 = t[1901];
    const double C34512 = t[88];
    const double C69445 = t[326];
    const double C69453 = t[113];
    const double C80926 = t[952];
    const double C3320 =
        (((C34512 + C130560) + (yAB * C80926)) + (xCD * C69445)) +
        (xCD * (C69445 + (xCD * C69453)));
    const double C130370 = t[1904];
    const double C37403 = t[92];
    const double C69202 = t[120];
    const double C92651 = t[1997];
    const double cnst21302 = t[2032];
    const double C58108 =
        ((C37403 + C130370) + (xAB * (cnst21302 + (xAB * C92651)))) +
        (yCD * C69202);
    const double C58109 = t[328];
    const double C3117 = C58108 + (yCD * C58109);
    const double C69129 = t[574];
    const double C69185 = t[572];
    const double C69193 = t[118];
    const double C3110 =
        (C69129 + (xCD * C69185)) + (xCD * (C69185 + (xCD * C69193)));
    const double C58057 = t[575];
    const double C58058 = t[330];
    const double C3075 = C58057 + (yCD * C58058);
    const double C69113 = t[331];
    const double C69121 = t[123];
    const double C80615 = t[1911];
    const double C92435 = t[2008];
    const double cnst21340 = t[2074];
    const double C3068 =
        ((C80615 + (xAB * (cnst21340 + (xAB * C92435)))) + (xCD * C69113)) +
        (xCD * (C69113 + (xCD * C69121)));
    const double cnst54673 =
        ((3 * cnst54612) + (cnst54352 * C86)) - (cnst54352 * C93);
    const double cnst54678 =
        ((((cnst54673 + cnst54600) - cnst54599) - cnst54598) + cnst54597) -
        cnst54589;
    const double cnst54683 =
        ((((cnst54678 + cnst54588) + cnst54587) - cnst54586) + cnst54578) -
        cnst54577;
    const double cnst54687 =
        (((cnst54683 - cnst54576) + cnst54575) + (cnst42593 * C3068)) -
        (cnst42593 * C3075);
    const double cnst54690 =
        ((cnst54687 - (cnst42593 * C3110)) + (cnst42593 * C3117)) -
        (cnst42593 * C3320);
    gy[374] += ((cnst54690 + (cnst42593 * C3327)) + (cnst42593 * C3362)) -
               (cnst42593 * C3369);
    const double C56929 = t[334];
    const double C67874 = t[2138];
    const double C79588 = t[4508];
    const double C79589 = t[3480];
    const double C2109 =
        ((C79588 + (zAB * C79589)) + (yCD * C67874)) + (yCD * C56929);
    const double C67801 = t[3290];
    const double C67857 = t[3285];
    const double C67865 = t[2134];
    const double C2102 =
        (C67801 + (xCD * C67857)) + (xCD * (C67857 + (xCD * C67865)));
    const double C56877 = t[3293];
    const double C56878 = t[336];
    const double C2067 = C56877 + (yCD * C56878);
    const double C67785 = t[338];
    const double C67793 = t[2140];
    const double C79468 = t[4492];
    const double C79469 = t[3530];
    const double C2060 = ((C79468 + (zAB * C79469)) + (xCD * C67785)) +
                         (xCD * (C67785 + (xCD * C67793)));
    const double C123228 = t[3212];
    const double C55159 = t[342];
    const double C65882 = t[2152];
    const double C77822 = t[3549];
    const double C597 =
        ((C123228 + (zAB * C77822)) + (yCD * C65882)) + (yCD * C55159);
    const double C65809 = t[3302];
    const double C65865 = t[3298];
    const double C65873 = t[2148];
    const double C590 =
        (C65809 + (xCD * C65865)) + (xCD * (C65865 + (xCD * C65873)));
    const double C55107 = t[3304];
    const double C55108 = t[346];
    const double C555 = C55107 + (yCD * C55108);
    const double C123120 = t[3224];
    const double C65793 = t[347];
    const double C65801 = t[2156];
    const double C77702 = t[3581];
    const double C548 = ((C123120 + (zAB * C77702)) + (xCD * C65793)) +
                        (xCD * (C65793 + (xCD * C65801)));
    const double cnst54727 =
        ((((cnst54673 - cnst54600) + cnst54599) + cnst54598) - cnst54597) +
        (cnst42593 * C548);
    const double cnst54730 =
        ((cnst54727 - (cnst42593 * C555)) - (cnst42593 * C590)) +
        (cnst42593 * C597);
    const double cnst54735 =
        ((((cnst54730 + cnst54589) - cnst54588) - cnst54587) + cnst54586) +
        cnst54578;
    const double cnst54740 =
        ((((cnst54735 - cnst54577) - cnst54576) + cnst54575) -
         (cnst42593 * C2060)) +
        (cnst42593 * C2067);
    gy[574] += (cnst54740 + (cnst42593 * C2102)) - (cnst42593 * C2109);
    const double C56642 = t[1577];
    const double C56643 = t[205];
    const double C1864 = C56642 + (zCD * C56643);
    const double C56591 = t[184];
    const double C56592 = t[209];
    const double C1822 = C56591 + (zCD * C56592);
    const double C56347 = t[1570];
    const double C56348 = t[212];
    const double C1612 = C56347 + (zCD * C56348);
    const double C56296 = t[145];
    const double C56297 = t[216];
    const double C1570 = C56296 + (zCD * C56297);
    const double C54872 = t[1563];
    const double C54873 = t[222];
    const double C352 = C54872 + (zCD * C54873);
    const double C54821 = t[170];
    const double C54822 = t[242];
    const double C310 = C54821 + (zCD * C54822);
    const double C54577 = t[1556];
    const double C54578 = t[250];
    const double C100 = C54577 + (zCD * C54578);
    const double cnst54755 = cnst44645 * C100;
    const double C54526 = t[154];
    const double C54527 = t[256];
    const double C58 = C54526 + (zCD * C54527);
    const double cnst54759 = (cnst44645 * C58) - (cnst54610 + cnst54611);
    const double cnst54762 = ((cnst54759 + cnst54609) + cnst54608) - cnst54755;
    const double cnst54767 =
        ((((3 * cnst54762) + cnst54600) + cnst54599) - (cnst42593 * C310)) -
        cnst54598;
    const double cnst54772 =
        ((((cnst54767 - cnst54597) + (cnst42593 * C352)) + cnst54589) +
         cnst54588) -
        (cnst42593 * C1570);
    const double cnst54777 =
        ((((cnst54772 - cnst54587) - cnst54586) + (cnst42593 * C1612)) -
         cnst54578) -
        cnst54577;
    gy[622] += (((cnst54777 + (cnst42593 * C1822)) + cnst54576) + cnst54575) -
               (cnst42593 * C1864);
    const double C60529 = t[1775];
    const double C71945 = t[1772];
    const double C83191 = t[644];
    const double C83192 = t[1863];
    const double cnst54784 =
        cnst12862 *
        (((C83191 + (zAB * C83192)) + (zCD * C71945)) + (zCD * C60529));
    const double C4622 = t[697];
    const double C4629 = t[692];
    const double C4636 = t[321];
    const double cnst47590 = t[322];
    const double cnst54810 =
        ((cnst47590 - (cnst44645 * C4622)) - (cnst44645 * C4629)) +
        (cnst44642 * C4636);
    const double C4664 = t[316];
    const double C4671 = t[315];
    const double C4678 = t[1205];
    const double cnst54813 =
        ((cnst54810 + (cnst44642 * C4664)) + (cnst44642 * C4671)) -
        (cnst53647 * C4678);
    const double C4832 = t[678];
    const double C4839 = t[674];
    const double C4846 = t[320];
    const double cnst54816 =
        ((cnst54813 - (cnst44645 * C4832)) - (cnst44645 * C4839)) +
        (cnst44642 * C4846);
    const double C4874 = t[673];
    const double C4881 = t[671];
    const double C4888 = t[318];
    const double cnst54819 =
        ((cnst54816 - (cnst44645 * C4874)) - (cnst44645 * C4881)) +
        (cnst44642 * C4888);
    const double C4916 = t[314];
    const double C4923 = t[312];
    const double C4930 = t[1197];
    const double cnst54822 =
        ((cnst54819 + (cnst44642 * C4916)) + (cnst44642 * C4923)) -
        (cnst53647 * C4930);
    const double C5084 = t[311];
    const double C5091 = t[310];
    const double C5098 = t[1192];
    const double cnst54825 =
        ((cnst54822 + (cnst44642 * C5084)) + (cnst44642 * C5091)) -
        (cnst53647 * C5098);
    const double C5126 = t[309];
    const double C5133 = t[308];
    const double C5140 = t[1190];
    const double cnst54828 =
        ((cnst54825 + (cnst44642 * C5126)) + (cnst44642 * C5133)) -
        (cnst53647 * C5140);
    const double C5168 = t[1368];
    const double C5175 = t[1367];
    gy[62] +=
        ((cnst54828 - (cnst53647 * C5168)) - (cnst53647 * C5175)) + cnst54784;
    const double C125987 = t[135];
    const double C138409 = t[446];
    const double C138413 = t[30];
    const double C36882 = t[727];
    const double C114480 =
        (((C138412 + C138409) + (zAB * C138413)) + C36882) + (zAB * C125987);
    const double C126017 = t[147];
    const double C138466 = t[751];
    const double C36912 = t[758];
    const double C114504 =
        (((C138469 + C138466) + (zAB * C138470)) + C36912) + (zAB * C126017);
    const double C103310 = C114504 + (zCD * C114480);
    const double C138523 = t[1330];
    const double C138527 = t[1202];
    const double C36942 = t[1331];
    const double cnst54848 =
        ((C138523 - (((C138469 * C216043) + C218098) * cnst4)) +
         (zAB * C138527)) +
        C36942;
    const double C114488 = t[59];
    const double C126047 = t[1203];
    const double C103334 = (cnst54848 + (zAB * C126047)) + (zCD * C114488);
    const double C333 = t[788];
    const double C375 = t[782];
    const double C417 = t[376];
    const double cnst47765 = t[381];
    const double cnst54875 =
        ((cnst47765 - (cnst44645 * C333)) - (cnst44645 * C375)) +
        (cnst44642 * C417);
    const double C585 = t[200];
    const double C627 = t[195];
    const double C669 = t[1241];
    const double cnst54878 =
        ((cnst54875 + (cnst44642 * C585)) + (cnst44642 * C627)) -
        (cnst53647 * C669);
    const double C1593 = t[777];
    const double C1635 = t[773];
    const double C1677 = t[371];
    const double cnst54881 =
        ((cnst54878 - (cnst44645 * C1593)) - (cnst44645 * C1635)) +
        (cnst44642 * C1677);
    const double C1845 = t[766];
    const double C1887 = t[762];
    const double C1929 = t[367];
    const double cnst54884 =
        ((cnst54881 - (cnst44645 * C1845)) - (cnst44645 * C1887)) +
        (cnst44642 * C1929);
    const double C2097 = t[191];
    const double C2139 = t[186];
    const double C2181 = t[1237];
    const double cnst54887 =
        ((cnst54884 + (cnst44642 * C2097)) + (cnst44642 * C2139)) -
        (cnst53647 * C2181);
    const double C3105 = t[179];
    const double C3147 = t[176];
    const double C3189 = t[1231];
    const double cnst54890 =
        ((cnst54887 + (cnst44642 * C3105)) + (cnst44642 * C3147)) -
        (cnst53647 * C3189);
    const double C3357 = t[169];
    const double C3399 = t[159];
    const double C3441 = t[1224];
    const double cnst54893 =
        ((cnst54890 + (cnst44642 * C3357)) + (cnst44642 * C3399)) -
        (cnst53647 * C3441);
    const double C3609 = t[1217];
    const double C3651 = t[1210];
    gz[311] += ((cnst54893 - (cnst53647 * C3609)) - (cnst53647 * C3651)) +
               (cnst12862 * (C103334 + (yCD * C103310)));
    const double C508 = t[834];
    const double C515 = t[833];
    const double C522 = t[384];
    const double cnst47786 = t[385];
    const double cnst54923 =
        ((cnst47786 - (cnst44645 * C508)) - (cnst44645 * C515)) +
        (cnst44642 * C522);
    const double C760 = t[215];
    const double C767 = t[213];
    const double C774 = t[1247];
    const double cnst54926 =
        ((cnst54923 + (cnst44642 * C760)) + (cnst44642 * C767)) -
        (cnst53647 * C774);
    const double C1768 = t[832];
    const double C1775 = t[831];
    const double C1782 = t[383];
    const double cnst54929 =
        ((cnst54926 - (cnst44645 * C1768)) - (cnst44645 * C1775)) +
        (cnst44642 * C1782);
    const double C2020 = t[830];
    const double C2027 = t[829];
    const double C2034 = t[382];
    const double cnst54932 =
        ((cnst54929 - (cnst44645 * C2020)) - (cnst44645 * C2027)) +
        (cnst44642 * C2034);
    const double C2272 = t[211];
    const double C2279 = t[208];
    const double C2286 = t[1246];
    const double cnst54935 =
        ((cnst54932 + (cnst44642 * C2272)) + (cnst44642 * C2279)) -
        (cnst53647 * C2286);
    const double C3280 = t[206];
    const double C3287 = t[204];
    const double C3294 = t[1245];
    const double cnst54938 =
        ((cnst54935 + (cnst44642 * C3280)) + (cnst44642 * C3287)) -
        (cnst53647 * C3294);
    const double C3532 = t[202];
    const double C3539 = t[201];
    const double C3546 = t[1244];
    const double cnst54941 =
        ((cnst54938 + (cnst44642 * C3532)) + (cnst44642 * C3539)) -
        (cnst53647 * C3546);
    const double C103455 = t[61];
    const double C3784 = t[1243];
    const double C3791 = t[1242];
    gz[307] += ((cnst54941 - (cnst53647 * C3784)) - (cnst53647 * C3791)) +
               (cnst12862 * (C103334 + (zCD * C103455)));
    const double C138504 = t[790];
    const double C138508 = t[165];
    const double C36932 = t[792];
    const double cnst54952 =
        ((C138504 - (((C138469 * C216041) + C218097) * cnst4)) +
         (zAB * C138508)) +
        C36932;
    const double C114472 = t[578];
    const double C126037 = t[167];
    const double C103326 = (cnst54952 + (zAB * C126037)) + (zCD * C114472);
    const double C326 = t[947];
    const double C368 = t[941];
    const double C410 = t[396];
    const double cnst47857 = t[397];
    const double cnst54979 =
        ((cnst47857 - (cnst44645 * C326)) - (cnst44645 * C368)) +
        (cnst44642 * C410);
    const double C578 = t[276];
    const double C620 = t[274];
    const double C662 = t[1254];
    const double cnst54982 =
        ((cnst54979 + (cnst44642 * C578)) + (cnst44642 * C620)) -
        (cnst53647 * C662);
    const double C1586 = t[938];
    const double C1628 = t[932];
    const double C1670 = t[395];
    const double cnst54985 =
        ((cnst54982 - (cnst44645 * C1586)) - (cnst44645 * C1628)) +
        (cnst44642 * C1670);
    const double C1838 = t[930];
    const double C1880 = t[928];
    const double C1922 = t[393];
    const double cnst54988 =
        ((cnst54985 - (cnst44645 * C1838)) - (cnst44645 * C1880)) +
        (cnst44642 * C1922);
    const double C2090 = t[273];
    const double C2132 = t[271];
    const double C2174 = t[1253];
    const double cnst54991 =
        ((cnst54988 + (cnst44642 * C2090)) + (cnst44642 * C2132)) -
        (cnst53647 * C2174);
    const double C3098 = t[270];
    const double C3140 = t[268];
    const double C3182 = t[1252];
    const double cnst54994 =
        ((cnst54991 + (cnst44642 * C3098)) + (cnst44642 * C3140)) -
        (cnst53647 * C3182);
    const double C3350 = t[265];
    const double C3392 = t[258];
    const double C3434 = t[1251];
    const double cnst54997 =
        ((cnst54994 + (cnst44642 * C3350)) + (cnst44642 * C3392)) -
        (cnst53647 * C3434);
    const double C3602 = t[1250];
    const double C3644 = t[1248];
    gz[313] += ((cnst54997 - (cnst53647 * C3602)) - (cnst53647 * C3644)) +
               (cnst12862 * (C103326 + (xCD * C103310)));
    const double C466 = t[971];
    const double C473 = t[970];
    const double C480 = t[401];
    const double cnst47878 = t[402];
    const double cnst55027 =
        ((cnst47878 - (cnst44645 * C466)) - (cnst44645 * C473)) +
        (cnst44642 * C480);
    const double C718 = t[285];
    const double C725 = t[284];
    const double C732 = t[1261];
    const double cnst55030 =
        ((cnst55027 + (cnst44642 * C718)) + (cnst44642 * C725)) -
        (cnst53647 * C732);
    const double C1726 = t[969];
    const double C1733 = t[967];
    const double C1740 = t[400];
    const double cnst55033 =
        ((cnst55030 - (cnst44645 * C1726)) - (cnst44645 * C1733)) +
        (cnst44642 * C1740);
    const double C1978 = t[966];
    const double C1985 = t[964];
    const double C1992 = t[398];
    const double cnst55036 =
        ((cnst55033 - (cnst44645 * C1978)) - (cnst44645 * C1985)) +
        (cnst44642 * C1992);
    const double C2230 = t[283];
    const double C2237 = t[282];
    const double C2244 = t[1260];
    const double cnst55039 =
        ((cnst55036 + (cnst44642 * C2230)) + (cnst44642 * C2237)) -
        (cnst53647 * C2244);
    const double C3238 = t[281];
    const double C3245 = t[280];
    const double C3252 = t[1259];
    const double cnst55042 =
        ((cnst55039 + (cnst44642 * C3238)) + (cnst44642 * C3245)) -
        (cnst53647 * C3252);
    const double C3490 = t[279];
    const double C3497 = t[278];
    const double C3504 = t[1257];
    const double cnst55045 =
        ((cnst55042 + (cnst44642 * C3490)) + (cnst44642 * C3497)) -
        (cnst53647 * C3504);
    const double C103407 = t[582];
    const double C3742 = t[1256];
    const double C3749 = t[1255];
    gz[317] += ((cnst55045 - (cnst53647 * C3742)) - (cnst53647 * C3749)) +
               (cnst12862 * (C103326 + (zCD * C103407)));
    const double C58750 = C69937 + (yCD * C69929);
    const double C317 = t[1133];
    const double C359 = t[1130];
    const double C401 = t[473];
    const double cnst48182 = t[475];
    const double cnst55077 =
        ((cnst48182 - (cnst44645 * C317)) - (cnst44645 * C359)) +
        (cnst44642 * C401);
    const double C569 = t[348];
    const double C611 = t[345];
    const double C653 = t[1269];
    const double cnst55080 =
        ((cnst55077 + (cnst44642 * C569)) + (cnst44642 * C611)) -
        (cnst53647 * C653);
    const double C1577 = t[1128];
    const double C1619 = t[1125];
    const double C1661 = t[471];
    const double cnst55083 =
        ((cnst55080 - (cnst44645 * C1577)) - (cnst44645 * C1619)) +
        (cnst44642 * C1661);
    const double C1829 = t[1122];
    const double C1871 = t[1117];
    const double C1913 = t[469];
    const double cnst55086 =
        ((cnst55083 - (cnst44645 * C1829)) - (cnst44645 * C1871)) +
        (cnst44642 * C1913);
    const double C2081 = t[339];
    const double C2123 = t[335];
    const double C2165 = t[1267];
    const double cnst55089 =
        ((cnst55086 + (cnst44642 * C2081)) + (cnst44642 * C2123)) -
        (cnst53647 * C2165);
    const double C3089 = t[332];
    const double C3131 = t[329];
    const double C3173 = t[1265];
    const double cnst55092 =
        ((cnst55089 + (cnst44642 * C3089)) + (cnst44642 * C3131)) -
        (cnst53647 * C3173);
    const double C3341 = t[327];
    const double C3383 = t[324];
    const double C3425 = t[1263];
    const double cnst55095 =
        ((cnst55092 + (cnst44642 * C3341)) + (cnst44642 * C3383)) -
        (cnst53647 * C3425);
    const double C3593 = t[1374];
    const double C3635 = t[1370];
    const double C69921 = t[742];
    const double C69968 = t[1178];
    gy[310] += ((cnst55095 - (cnst53647 * C3593)) - (cnst53647 * C3635)) +
               (cnst12862 * ((C69968 + (yCD * C69921)) + (xCD * C58750)));
    const double C422 = t[1161];
    const double C429 = t[1160];
    const double C436 = t[478];
    const double cnst48203 = t[479];
    const double cnst55125 =
        ((cnst48203 - (cnst44645 * C422)) - (cnst44645 * C429)) +
        (cnst44642 * C436);
    const double C674 = t[363];
    const double C681 = t[362];
    const double C688 = t[1273];
    const double cnst55128 =
        ((cnst55125 + (cnst44642 * C674)) + (cnst44642 * C681)) -
        (cnst53647 * C688);
    const double C1682 = t[1159];
    const double C1689 = t[1158];
    const double C1696 = t[477];
    const double cnst55131 =
        ((cnst55128 - (cnst44645 * C1682)) - (cnst44645 * C1689)) +
        (cnst44642 * C1696);
    const double C1934 = t[1150];
    const double C1941 = t[1145];
    const double C1948 = t[476];
    const double cnst55134 =
        ((cnst55131 - (cnst44645 * C1934)) - (cnst44645 * C1941)) +
        (cnst44642 * C1948);
    const double C2186 = t[361];
    const double C2193 = t[360];
    const double C2200 = t[1272];
    const double cnst55137 =
        ((cnst55134 + (cnst44642 * C2186)) + (cnst44642 * C2193)) -
        (cnst53647 * C2200);
    const double C3194 = t[356];
    const double C3201 = t[355];
    const double C3208 = t[1271];
    const double cnst55140 =
        ((cnst55137 + (cnst44642 * C3194)) + (cnst44642 * C3201)) -
        (cnst53647 * C3208);
    const double C3446 = t[353];
    const double C3453 = t[352];
    const double C3460 = t[1270];
    const double cnst55143 =
        ((cnst55140 + (cnst44642 * C3446)) + (cnst44642 * C3453)) -
        (cnst53647 * C3460);
    const double C3698 = t[1380];
    const double C3705 = t[1375];
    const double C58808 = t[1180];
    const double C58809 = t[1779];
    gy[302] += ((cnst55143 - (cnst53647 * C3698)) - (cnst53647 * C3705)) +
               (cnst12862 * (C58808 + (zCD * C58809)));
    const double C42208 = t[82];
    const double C81486 = t[1402];
    const double cnst38194 = t[1994];
    const double C58775 =
        ((C42208 + cnst38194) + (zAB * C81486)) + (zCD * C69921);
    const double cnst48694 = t[604];
    const double cnst55175 =
        ((cnst48694 - (cnst44645 * C324)) - (cnst44645 * C366)) +
        (cnst44642 * C408);
    const double cnst55178 =
        ((cnst55175 + (cnst44642 * C576)) + (cnst44642 * C618)) -
        (cnst53647 * C660);
    const double cnst55181 =
        ((cnst55178 - (cnst44645 * C1584)) - (cnst44645 * C1626)) +
        (cnst44642 * C1668);
    const double cnst55184 =
        ((cnst55181 - (cnst44645 * C1836)) - (cnst44645 * C1878)) +
        (cnst44642 * C1920);
    const double cnst55187 =
        ((cnst55184 + (cnst44642 * C2088)) + (cnst44642 * C2130)) -
        (cnst53647 * C2172);
    const double cnst55190 =
        ((cnst55187 + (cnst44642 * C3096)) + (cnst44642 * C3138)) -
        (cnst53647 * C3180);
    const double cnst55193 =
        ((cnst55190 + (cnst44642 * C3348)) + (cnst44642 * C3390)) -
        (cnst53647 * C3432);
    gy[313] += ((cnst55193 - (cnst53647 * C3600)) - (cnst53647 * C3642)) +
               (cnst12862 * (C58775 + (xCD * C58759)));
    const double cnst48715 = t[611];
    const double cnst55223 =
        ((cnst48715 - (cnst44645 * C464)) - (cnst44645 * C471)) +
        (cnst44642 * C478);
    const double cnst55226 =
        ((cnst55223 + (cnst44642 * C716)) + (cnst44642 * C723)) -
        (cnst53647 * C730);
    const double cnst55229 =
        ((cnst55226 - (cnst44645 * C1724)) - (cnst44645 * C1731)) +
        (cnst44642 * C1738);
    const double cnst55232 =
        ((cnst55229 - (cnst44645 * C1976)) - (cnst44645 * C1983)) +
        (cnst44642 * C1990);
    const double cnst55235 =
        ((cnst55232 + (cnst44642 * C2228)) + (cnst44642 * C2235)) -
        (cnst53647 * C2242);
    const double cnst55238 =
        ((cnst55235 + (cnst44642 * C3236)) + (cnst44642 * C3243)) -
        (cnst53647 * C3250);
    const double cnst55241 =
        ((cnst55238 + (cnst44642 * C3488)) + (cnst44642 * C3495)) -
        (cnst53647 * C3502);
    const double C58856 = t[743];
    gy[317] += ((cnst55241 - (cnst53647 * C3740)) - (cnst53647 * C3747)) +
               (cnst12862 * (C58775 + (zCD * C58856)));
    const double C103301 = C114488 + (yCD * C114480);
    const double cnst48744 = t[624];
    const double cnst55273 =
        ((cnst48744 - (cnst44645 * C319)) - (cnst44645 * C361)) +
        (cnst44642 * C403);
    const double cnst55276 =
        ((cnst55273 + (cnst44642 * C571)) + (cnst44642 * C613)) -
        (cnst53647 * C655);
    const double cnst55279 =
        ((cnst55276 - (cnst44645 * C1579)) - (cnst44645 * C1621)) +
        (cnst44642 * C1663);
    const double cnst55282 =
        ((cnst55279 - (cnst44645 * C1831)) - (cnst44645 * C1873)) +
        (cnst44642 * C1915);
    const double cnst55285 =
        ((cnst55282 + (cnst44642 * C2083)) + (cnst44642 * C2125)) -
        (cnst53647 * C2167);
    const double cnst55288 =
        ((cnst55285 + (cnst44642 * C3091)) + (cnst44642 * C3133)) -
        (cnst53647 * C3175);
    const double cnst55291 =
        ((cnst55288 + (cnst44642 * C3343)) + (cnst44642 * C3385)) -
        (cnst53647 * C3427);
    const double C114519 = t[583];
    gz[310] += ((cnst55291 - (cnst53647 * C3595)) - (cnst53647 * C3637)) +
               (cnst12862 * ((C114519 + (yCD * C114472)) + (xCD * C103301)));
    const double cnst48765 = t[631];
    const double cnst55321 =
        ((cnst48765 - (cnst44645 * C424)) - (cnst44645 * C431)) +
        (cnst44642 * C438);
    const double cnst55324 =
        ((cnst55321 + (cnst44642 * C676)) + (cnst44642 * C683)) -
        (cnst53647 * C690);
    const double cnst55327 =
        ((cnst55324 - (cnst44645 * C1684)) - (cnst44645 * C1691)) +
        (cnst44642 * C1698);
    const double cnst55330 =
        ((cnst55327 - (cnst44645 * C1936)) - (cnst44645 * C1943)) +
        (cnst44642 * C1950);
    const double cnst55333 =
        ((cnst55330 + (cnst44642 * C2188)) + (cnst44642 * C2195)) -
        (cnst53647 * C2202);
    const double cnst55336 =
        ((cnst55333 + (cnst44642 * C3196)) + (cnst44642 * C3203)) -
        (cnst53647 * C3210);
    const double cnst55339 =
        ((cnst55336 + (cnst44642 * C3448)) + (cnst44642 * C3455)) -
        (cnst53647 * C3462);
    const double C103359 = t[586];
    const double C103360 = t[21];
    gz[302] += ((cnst55339 - (cnst53647 * C3700)) - (cnst53647 * C3707)) +
               (cnst12862 * (C103359 + (zCD * C103360)));
    const double C125697 = C137878 + (yAB * C137351);
    const double C138827 = t[5126];
    const double C140623 = t[5065];
    const double C154947 = t[4759];
    const double C218689 = t[1978];
    const double cnst55352 =
        ((C140623 * cnst4) - (((C154947 * be) + (C138827 * C216044)) * cnst4)) +
        C218689;
    const double C114836 = t[857];
    const double C218113 = t[1990];
    const double C103604 =
        (((cnst55352 - (C218113 * cnst4)) + (yAB * C137342)) +
         (xAB * C125697)) +
        (zCD * C114836);
    const double cnst49061 = t[778];
    const double cnst55380 =
        ((cnst49061 - (cnst44645 * C844)) - (cnst44645 * C851)) +
        (cnst44642 * C858);
    const double cnst55383 =
        ((cnst55380 + (cnst44642 * C886)) + (cnst44642 * C893)) -
        (cnst53647 * C900);
    const double cnst55386 =
        ((cnst55383 - (cnst44645 * C2314)) - (cnst44645 * C2321)) +
        (cnst44642 * C2328);
    const double cnst55389 =
        ((cnst55386 - (cnst44645 * C2356)) - (cnst44645 * C2363)) +
        (cnst44642 * C2370);
    const double cnst55392 =
        ((cnst55389 + (cnst44642 * C2398)) + (cnst44642 * C2405)) -
        (cnst53647 * C2412);
    const double cnst55395 =
        ((cnst55392 + (cnst44642 * C3826)) + (cnst44642 * C3833)) -
        (cnst53647 * C3840);
    const double cnst55398 =
        ((cnst55395 + (cnst44642 * C3868)) + (cnst44642 * C3875)) -
        (cnst53647 * C3882);
    const double C103605 = t[858];
    gz[262] += ((cnst55398 - (cnst53647 * C3910)) - (cnst53647 * C3917)) +
               (cnst12862 * (C103604 + (zCD * C103605)));
    const double C215600 = t[237];
    const double C215695 = t[349];
    const double cnst33239 = t[2919];
    const double C48140 =
        ((cnst33239 - ((C48160 * C216044) * cnst4)) + (3 * C215600)) -
        (C235521 * C215695);
    const double cnst42170 = t[599];
    const double C36285 = (C52020 + cnst42170) + (zAB * C48140);
    const double C14256 = t[1191];
    const double C25561 = t[1188];
    const double cnst55410 =
        cnst12862 *
        (((C82022 + (yAB * C36285)) + (zCD * C25561)) + (zCD * C14256));
    const double cnst49423 = t[880];
    const double cnst55436 =
        ((cnst49423 - (cnst44645 * C1344)) - (cnst44645 * C1351)) +
        (cnst44642 * C1358);
    const double cnst55439 =
        ((cnst55436 + (cnst44642 * C1386)) + (cnst44642 * C1393)) -
        (cnst53647 * C1400);
    const double cnst55442 =
        ((cnst55439 - (cnst44645 * C2814)) - (cnst44645 * C2821)) +
        (cnst44642 * C2828);
    const double cnst55445 =
        ((cnst55442 - (cnst44645 * C2856)) - (cnst44645 * C2863)) +
        (cnst44642 * C2870);
    const double cnst55448 =
        ((cnst55445 + (cnst44642 * C2898)) + (cnst44642 * C2905)) -
        (cnst53647 * C2912);
    const double cnst55451 =
        ((cnst55448 + (cnst44642 * C4326)) + (cnst44642 * C4333)) -
        (cnst53647 * C4340);
    const double cnst55454 =
        ((cnst55451 + (cnst44642 * C4368)) + (cnst44642 * C4375)) -
        (cnst53647 * C4382);
    gx[287] +=
        ((cnst55454 - (cnst53647 * C4410)) - (cnst53647 * C4417)) + cnst55410;
    const double C16911 = t[1506];
    const double C28549 = t[1503];
    const double C36905 = t[1403];
    const double C39858 = t[76];
    const double cnst55460 =
        cnst12862 *
        (((C36905 + (zAB * C39858)) + (zCD * C28549)) + (zCD * C16911));
    const double cnst49444 = t[886];
    const double cnst55486 =
        ((cnst49444 - (cnst44645 * C6132)) - (cnst44645 * C6139)) +
        (cnst44642 * C6146);
    const double cnst55489 =
        ((cnst55486 + (cnst44642 * C6174)) + (cnst44642 * C6181)) -
        (cnst53647 * C6188);
    const double cnst55492 =
        ((cnst55489 - (cnst44645 * C6342)) - (cnst44645 * C6349)) +
        (cnst44642 * C6356);
    const double cnst55495 =
        ((cnst55492 - (cnst44645 * C6384)) - (cnst44645 * C6391)) +
        (cnst44642 * C6398);
    const double cnst55498 =
        ((cnst55495 + (cnst44642 * C6426)) + (cnst44642 * C6433)) -
        (cnst53647 * C6440);
    const double cnst55501 =
        ((cnst55498 + (cnst44642 * C6594)) + (cnst44642 * C6601)) -
        (cnst53647 * C6608);
    const double cnst55504 =
        ((cnst55501 + (cnst44642 * C6636)) + (cnst44642 * C6643)) -
        (cnst53647 * C6650);
    gx[437] +=
        ((cnst55504 - (cnst53647 * C6678)) - (cnst53647 * C6685)) + cnst55460;
    const double C15141 = t[869];
    const double C26557 = t[865];
    const double C38113 = t[81];
    const double C38114 = t[661];
    const double cnst55510 =
        cnst12862 *
        (((C38113 + (zAB * C38114)) + (zCD * C26557)) + (zCD * C15141));
    const double cnst49465 = t[892];
    const double cnst55536 =
        ((cnst49465 - (cnst44645 * C4620)) - (cnst44645 * C4627)) +
        (cnst44642 * C4634);
    const double cnst55539 =
        ((cnst55536 + (cnst44642 * C4662)) + (cnst44642 * C4669)) -
        (cnst53647 * C4676);
    const double cnst55542 =
        ((cnst55539 - (cnst44645 * C4830)) - (cnst44645 * C4837)) +
        (cnst44642 * C4844);
    const double cnst55545 =
        ((cnst55542 - (cnst44645 * C4872)) - (cnst44645 * C4879)) +
        (cnst44642 * C4886);
    const double cnst55548 =
        ((cnst55545 + (cnst44642 * C4914)) + (cnst44642 * C4921)) -
        (cnst53647 * C4928);
    const double cnst55551 =
        ((cnst55548 + (cnst44642 * C5082)) + (cnst44642 * C5089)) -
        (cnst53647 * C5096);
    const double cnst55554 =
        ((cnst55551 + (cnst44642 * C5124)) + (cnst44642 * C5131)) -
        (cnst53647 * C5138);
    gx[62] +=
        ((cnst55554 - (cnst53647 * C5166)) - (cnst53647 * C5173)) + cnst55510;
    const double C59349 = t[2116];
    const double C70617 = t[2112];
    const double cnst55560 =
        cnst12862 *
        (((C82022 + (xAB * C81456)) + (zCD * C70617)) + (zCD * C59349));
    const double cnst50554 = t[1086];
    const double cnst55586 =
        ((cnst50554 - (cnst44645 * C1094)) - (cnst44645 * C1101)) +
        (cnst44642 * C1108);
    const double cnst55589 =
        ((cnst55586 + (cnst44642 * C1136)) + (cnst44642 * C1143)) -
        (cnst53647 * C1150);
    const double cnst55592 =
        ((cnst55589 - (cnst44645 * C2564)) - (cnst44645 * C2571)) +
        (cnst44642 * C2578);
    const double cnst55595 =
        ((cnst55592 - (cnst44645 * C2606)) - (cnst44645 * C2613)) +
        (cnst44642 * C2620);
    const double cnst55598 =
        ((cnst55595 + (cnst44642 * C2648)) + (cnst44642 * C2655)) -
        (cnst53647 * C2662);
    const double cnst55601 =
        ((cnst55598 + (cnst44642 * C4076)) + (cnst44642 * C4083)) -
        (cnst53647 * C4090);
    const double cnst55604 =
        ((cnst55601 + (cnst44642 * C4118)) + (cnst44642 * C4125)) -
        (cnst53647 * C4132);
    gy[337] +=
        ((cnst55604 - (cnst53647 * C4160)) - (cnst53647 * C4167)) + cnst55560;
    const double C103900 = t[2091];
    const double C115168 = t[2085];
    const double cnst55610 =
        cnst12862 *
        (((C126573 + (xAB * C126007)) + (zCD * C115168)) + (zCD * C103900));
    const double cnst50575 = t[1091];
    const double cnst55636 =
        ((cnst50575 - (cnst44645 * C1096)) - (cnst44645 * C1103)) +
        (cnst44642 * C1110);
    const double cnst55639 =
        ((cnst55636 + (cnst44642 * C1138)) + (cnst44642 * C1145)) -
        (cnst53647 * C1152);
    const double cnst55642 =
        ((cnst55639 - (cnst44645 * C2566)) - (cnst44645 * C2573)) +
        (cnst44642 * C2580);
    const double cnst55645 =
        ((cnst55642 - (cnst44645 * C2608)) - (cnst44645 * C2615)) +
        (cnst44642 * C2622);
    const double cnst55648 =
        ((cnst55645 + (cnst44642 * C2650)) + (cnst44642 * C2657)) -
        (cnst53647 * C2664);
    const double cnst55651 =
        ((cnst55648 + (cnst44642 * C4078)) + (cnst44642 * C4085)) -
        (cnst53647 * C4092);
    const double cnst55654 =
        ((cnst55651 + (cnst44642 * C4120)) + (cnst44642 * C4127)) -
        (cnst53647 * C4134);
    gz[337] +=
        ((cnst55654 - (cnst53647 * C4162)) - (cnst53647 * C4169)) + cnst55610;
    const double cnst40153 = t[3366];
    const double C81146 = cnst40153 + (yAB * C92831);
    const double C59054 = t[2131];
    const double C70285 = t[2125];
    const double C81743 = t[3388];
    const double cnst55661 =
        cnst12862 *
        (((C81743 + (xAB * C81146)) + (zCD * C70285)) + (zCD * C59054));
    const double cnst50596 = t[1100];
    const double cnst55687 =
        ((cnst50596 - (cnst44645 * C842)) - (cnst44645 * C849)) +
        (cnst44642 * C856);
    const double cnst55690 =
        ((cnst55687 + (cnst44642 * C884)) + (cnst44642 * C891)) -
        (cnst53647 * C898);
    const double cnst55693 =
        ((cnst55690 - (cnst44645 * C2312)) - (cnst44645 * C2319)) +
        (cnst44642 * C2326);
    const double cnst55696 =
        ((cnst55693 - (cnst44645 * C2354)) - (cnst44645 * C2361)) +
        (cnst44642 * C2368);
    const double cnst55699 =
        ((cnst55696 + (cnst44642 * C2396)) + (cnst44642 * C2403)) -
        (cnst53647 * C2410);
    const double cnst55702 =
        ((cnst55699 + (cnst44642 * C3824)) + (cnst44642 * C3831)) -
        (cnst53647 * C3838);
    const double cnst55705 =
        ((cnst55702 + (cnst44642 * C3866)) + (cnst44642 * C3873)) -
        (cnst53647 * C3880);
    gy[262] +=
        ((cnst55705 - (cnst53647 * C3908)) - (cnst53647 * C3915)) + cnst55661;
    const double C92822 = t[1928];
    const double C35975 = C92822 + (yAB * C48140);
    const double C13666 = t[294];
    const double C24897 = t[292];
    const double cnst38031 = t[1947];
    const double cnst55712 =
        cnst12862 *
        (((cnst38031 + (xAB * C35975)) + (zCD * C24897)) + (zCD * C13666));
    const double cnst50745 = t[1144];
    const double cnst55738 =
        ((cnst50745 - (cnst44645 * C840)) - (cnst44645 * C847)) +
        (cnst44642 * C854);
    const double cnst55741 =
        ((cnst55738 + (cnst44642 * C882)) + (cnst44642 * C889)) -
        (cnst53647 * C896);
    const double cnst55744 =
        ((cnst55741 - (cnst44645 * C2310)) - (cnst44645 * C2317)) +
        (cnst44642 * C2324);
    const double cnst55747 =
        ((cnst55744 - (cnst44645 * C2352)) - (cnst44645 * C2359)) +
        (cnst44642 * C2366);
    const double cnst55750 =
        ((cnst55747 + (cnst44642 * C2394)) + (cnst44642 * C2401)) -
        (cnst53647 * C2408);
    const double cnst55753 =
        ((cnst55750 + (cnst44642 * C3822)) + (cnst44642 * C3829)) -
        (cnst53647 * C3836);
    const double cnst55756 =
        ((cnst55753 + (cnst44642 * C3864)) + (cnst44642 * C3871)) -
        (cnst53647 * C3878);
    gx[262] +=
        ((cnst55756 - (cnst53647 * C3906)) - (cnst53647 * C3913)) + cnst55712;
    const double C13961 = t[2200];
    const double C25229 = t[2199];
    const double cnst44490 = t[1404];
    const double cnst55762 =
        cnst12862 *
        (((cnst44490 + (xAB * C36285)) + (zCD * C25229)) + (zCD * C13961));
    const double cnst50870 = t[1189];
    const double cnst55788 =
        ((cnst50870 - (cnst44645 * C1092)) - (cnst44645 * C1099)) +
        (cnst44642 * C1106);
    const double cnst55791 =
        ((cnst55788 + (cnst44642 * C1134)) + (cnst44642 * C1141)) -
        (cnst53647 * C1148);
    const double cnst55794 =
        ((cnst55791 - (cnst44645 * C2562)) - (cnst44645 * C2569)) +
        (cnst44642 * C2576);
    const double cnst55797 =
        ((cnst55794 - (cnst44645 * C2604)) - (cnst44645 * C2611)) +
        (cnst44642 * C2618);
    const double cnst55800 =
        ((cnst55797 + (cnst44642 * C2646)) + (cnst44642 * C2653)) -
        (cnst53647 * C2660);
    const double cnst55803 =
        ((cnst55800 + (cnst44642 * C4074)) + (cnst44642 * C4081)) -
        (cnst53647 * C4088);
    const double cnst55806 =
        ((cnst55803 + (cnst44642 * C4116)) + (cnst44642 * C4123)) -
        (cnst53647 * C4130);
    gx[337] +=
        ((cnst55806 - (cnst53647 * C4158)) - (cnst53647 * C4165)) + cnst55762;
    const double C36265 = t[1185];
    const double C40427 = t[4732];
    const double cnst38051 = t[1952];
    const double C24541 = (C40427 + cnst38051) + (zAB * C36265);
    const double C36295 = t[1187];
    const double C40454 = t[4740];
    const double cnst44369 = t[1391];
    const double C24565 = (C40454 + cnst44369) + (zAB * C36295);
    const double C13371 = C24565 + (zCD * C24541);
    const double C24549 = t[2093];
    const double C36325 = t[1195];
    const double C40481 = t[4762];
    const double cnst44378 = t[1396];
    const double C13395 =
        ((C40481 + cnst44378) + (zAB * C36325)) + (zCD * C24549);
    const double cnst51570 = t[1291];
    const double cnst55841 =
        ((cnst51570 - (cnst44645 * C329)) - (cnst44645 * C371)) +
        (cnst44642 * C413);
    const double cnst55844 =
        ((cnst55841 + (cnst44642 * C581)) + (cnst44642 * C623)) -
        (cnst53647 * C665);
    const double cnst55847 =
        ((cnst55844 - (cnst44645 * C1589)) - (cnst44645 * C1631)) +
        (cnst44642 * C1673);
    const double cnst55850 =
        ((cnst55847 - (cnst44645 * C1841)) - (cnst44645 * C1883)) +
        (cnst44642 * C1925);
    const double cnst55853 =
        ((cnst55850 + (cnst44642 * C2093)) + (cnst44642 * C2135)) -
        (cnst53647 * C2177);
    const double cnst55856 =
        ((cnst55853 + (cnst44642 * C3101)) + (cnst44642 * C3143)) -
        (cnst53647 * C3185);
    const double cnst55859 =
        ((cnst55856 + (cnst44642 * C3353)) + (cnst44642 * C3395)) -
        (cnst53647 * C3437);
    gx[311] += ((cnst55859 - (cnst53647 * C3605)) - (cnst53647 * C3647)) +
               (cnst12862 * (C13395 + (yCD * C13371)));
    const double cnst51591 = t[1296];
    const double cnst55889 =
        ((cnst51591 - (cnst44645 * C504)) - (cnst44645 * C511)) +
        (cnst44642 * C518);
    const double cnst55892 =
        ((cnst55889 + (cnst44642 * C756)) + (cnst44642 * C763)) -
        (cnst53647 * C770);
    const double cnst55895 =
        ((cnst55892 - (cnst44645 * C1764)) - (cnst44645 * C1771)) +
        (cnst44642 * C1778);
    const double cnst55898 =
        ((cnst55895 - (cnst44645 * C2016)) - (cnst44645 * C2023)) +
        (cnst44642 * C2030);
    const double cnst55901 =
        ((cnst55898 + (cnst44642 * C2268)) + (cnst44642 * C2275)) -
        (cnst53647 * C2282);
    const double cnst55904 =
        ((cnst55901 + (cnst44642 * C3276)) + (cnst44642 * C3283)) -
        (cnst53647 * C3290);
    const double cnst55907 =
        ((cnst55904 + (cnst44642 * C3528)) + (cnst44642 * C3535)) -
        (cnst53647 * C3542);
    const double C13516 = t[2097];
    gx[307] += ((cnst55907 - (cnst53647 * C3780)) - (cnst53647 * C3787)) +
               (cnst12862 * (C13395 + (zCD * C13516)));
    const double C13362 = C24549 + (yCD * C24541);
    const double cnst51838 = t[1351];
    const double cnst55939 =
        ((cnst51838 - (cnst44645 * C315)) - (cnst44645 * C357)) +
        (cnst44642 * C399);
    const double cnst55942 =
        ((cnst55939 + (cnst44642 * C567)) + (cnst44642 * C609)) -
        (cnst53647 * C651);
    const double cnst55945 =
        ((cnst55942 - (cnst44645 * C1575)) - (cnst44645 * C1617)) +
        (cnst44642 * C1659);
    const double cnst55948 =
        ((cnst55945 - (cnst44645 * C1827)) - (cnst44645 * C1869)) +
        (cnst44642 * C1911);
    const double cnst55951 =
        ((cnst55948 + (cnst44642 * C2079)) + (cnst44642 * C2121)) -
        (cnst53647 * C2163);
    const double cnst55954 =
        ((cnst55951 + (cnst44642 * C3087)) + (cnst44642 * C3129)) -
        (cnst53647 * C3171);
    const double cnst55957 =
        ((cnst55954 + (cnst44642 * C3339)) + (cnst44642 * C3381)) -
        (cnst53647 * C3423);
    const double C24533 = t[388];
    const double C24580 = t[391];
    gx[310] += ((cnst55957 - (cnst53647 * C3591)) - (cnst53647 * C3633)) +
               (cnst12862 * ((C24580 + (yCD * C24533)) + (xCD * C13362)));
    const double cnst51859 = t[1356];
    const double cnst55987 =
        ((cnst51859 - (cnst44645 * C420)) - (cnst44645 * C427)) +
        (cnst44642 * C434);
    const double cnst55990 =
        ((cnst55987 + (cnst44642 * C672)) + (cnst44642 * C679)) -
        (cnst53647 * C686);
    const double cnst55993 =
        ((cnst55990 - (cnst44645 * C1680)) - (cnst44645 * C1687)) +
        (cnst44642 * C1694);
    const double cnst55996 =
        ((cnst55993 - (cnst44645 * C1932)) - (cnst44645 * C1939)) +
        (cnst44642 * C1946);
    const double cnst55999 =
        ((cnst55996 + (cnst44642 * C2184)) + (cnst44642 * C2191)) -
        (cnst53647 * C2198);
    const double cnst56002 =
        ((cnst55999 + (cnst44642 * C3192)) + (cnst44642 * C3199)) -
        (cnst53647 * C3206);
    const double cnst56005 =
        ((cnst56002 + (cnst44642 * C3444)) + (cnst44642 * C3451)) -
        (cnst53647 * C3458);
    const double C13420 = t[392];
    const double C13421 = t[463];
    gx[302] += ((cnst56005 - (cnst53647 * C3696)) - (cnst53647 * C3703)) +
               (cnst12862 * (C13420 + (zCD * C13421)));
    const double C36315 = t[1560];
    const double C40472 = t[3039];
    const double cnst45634 = t[1972];
    const double C13387 =
        ((C40472 + cnst45634) + (zAB * C36315)) + (zCD * C24533);
    const double cnst51905 = t[1361];
    const double cnst56037 =
        ((cnst51905 - (cnst44645 * C322)) - (cnst44645 * C364)) +
        (cnst44642 * C406);
    const double cnst56040 =
        ((cnst56037 + (cnst44642 * C574)) + (cnst44642 * C616)) -
        (cnst53647 * C658);
    const double cnst56043 =
        ((cnst56040 - (cnst44645 * C1582)) - (cnst44645 * C1624)) +
        (cnst44642 * C1666);
    const double cnst56046 =
        ((cnst56043 - (cnst44645 * C1834)) - (cnst44645 * C1876)) +
        (cnst44642 * C1918);
    const double cnst56049 =
        ((cnst56046 + (cnst44642 * C2086)) + (cnst44642 * C2128)) -
        (cnst53647 * C2170);
    const double cnst56052 =
        ((cnst56049 + (cnst44642 * C3094)) + (cnst44642 * C3136)) -
        (cnst53647 * C3178);
    const double cnst56055 =
        ((cnst56052 + (cnst44642 * C3346)) + (cnst44642 * C3388)) -
        (cnst53647 * C3430);
    gx[313] += ((cnst56055 - (cnst53647 * C3598)) - (cnst53647 * C3640)) +
               (cnst12862 * (C13387 + (xCD * C13371)));
    const double cnst51926 = t[1366];
    const double cnst56085 =
        ((cnst51926 - (cnst44645 * C462)) - (cnst44645 * C469)) +
        (cnst44642 * C476);
    const double cnst56088 =
        ((cnst56085 + (cnst44642 * C714)) + (cnst44642 * C721)) -
        (cnst53647 * C728);
    const double cnst56091 =
        ((cnst56088 - (cnst44645 * C1722)) - (cnst44645 * C1729)) +
        (cnst44642 * C1736);
    const double cnst56094 =
        ((cnst56091 - (cnst44645 * C1974)) - (cnst44645 * C1981)) +
        (cnst44642 * C1988);
    const double cnst56097 =
        ((cnst56094 + (cnst44642 * C2226)) + (cnst44642 * C2233)) -
        (cnst53647 * C2240);
    const double cnst56100 =
        ((cnst56097 + (cnst44642 * C3234)) + (cnst44642 * C3241)) -
        (cnst53647 * C3248);
    const double cnst56103 =
        ((cnst56100 + (cnst44642 * C3486)) + (cnst44642 * C3493)) -
        (cnst53647 * C3500);
    const double C13468 = t[389];
    gx[317] += ((cnst56103 - (cnst53647 * C3738)) - (cnst53647 * C3745)) +
               (cnst12862 * (C13387 + (zCD * C13468)));
    const double C11297 = t[1343];
    const double C22169 = t[1134];
    const double C22225 = t[1103];
    const double C1897 = (C22169 + (yCD * C22225)) + (yCD * C11297);
    const double C22097 = t[481];
    const double C22209 = t[277];
    const double C22217 = t[1274];
    const double C1890 =
        (C22097 + (xCD * C22209)) + (xCD * (C22209 + (xCD * C22217)));
    const double cnst56113 = cnst54352 * C1855;
    const double cnst56114 = cnst54352 * C1848;
    const double cnst56115 = cnst54352 * C1813;
    const double cnst56116 = cnst54352 * C1806;
    const double C11002 = t[1345];
    const double C21837 = t[1040];
    const double C21893 = t[1023];
    const double C1645 = (C21837 + (yCD * C21893)) + (yCD * C11002);
    const double C21765 = t[486];
    const double C21877 = t[293];
    const double C21885 = t[1278];
    const double C1638 =
        (C21765 + (xCD * C21877)) + (xCD * (C21877 + (xCD * C21885)));
    const double cnst56124 = cnst54352 * C1603;
    const double cnst56125 = cnst54352 * C1596;
    const double cnst56126 = cnst54352 * C1561;
    const double cnst56127 = cnst54352 * C1554;
    const double C20177 = t[1062];
    const double C20233 = t[1054];
    const double C9527 = t[1347];
    const double C385 = (C20177 + (yCD * C20233)) + (yCD * C9527);
    const double C20105 = t[491];
    const double C20217 = t[301];
    const double C20225 = t[1283];
    const double C378 =
        (C20105 + (xCD * C20217)) + (xCD * (C20217 + (xCD * C20225)));
    const double cnst56135 = cnst54352 * C343;
    const double cnst56136 = cnst54352 * C336;
    const double cnst56137 = cnst54352 * C301;
    const double cnst56138 = cnst54352 * C294;
    const double C19845 = t[1092];
    const double C19901 = t[1075];
    const double C9232 = t[1349];
    const double C133 = (C19845 + (yCD * C19901)) + (yCD * C9232);
    const double cnst56141 = cnst44645 * C133;
    const double C19773 = t[500];
    const double C19885 = t[313];
    const double C19893 = t[1287];
    const double C126 =
        (C19773 + (xCD * C19885)) + (xCD * (C19885 + (xCD * C19893)));
    const double cnst56145 = cnst44645 * C126;
    const double cnst56146 = cnst54386 * C91;
    const double cnst56147 = cnst54386 * C84;
    const double cnst56148 = cnst54386 * C49;
    const double cnst56149 = cnst54386 * C40;
    const double cnst56150 = cnst56148 - cnst56149;
    const double cnst56154 =
        (((cnst56150 - cnst56147) + cnst56146) + cnst56145) - cnst56141;
    const double cnst56160 =
        (((((3 * cnst56154) + cnst56138) - cnst56137) + cnst56136) -
         cnst56135) -
        (cnst42593 * C378);
    const double cnst56165 =
        ((((cnst56160 + (cnst42593 * C385)) + cnst56127) - cnst56126) +
         cnst56125) -
        cnst56124;
    const double cnst56169 =
        (((cnst56165 - (cnst42593 * C1638)) + (cnst42593 * C1645)) -
         cnst56116) +
        cnst56115;
    gx[614] += (((cnst56169 - cnst56114) + cnst56113) + (cnst42593 * C1890)) -
               (cnst42593 * C1897);
    const double C13016 = t[1101];
    const double C24146 = t[1037];
    const double C35874 = t[2827];
    const double C35875 = t[959];
    const double C3367 =
        ((C35874 + (yAB * C35875)) + (yCD * C24146)) + (yCD * C13016);
    const double C24073 = t[1855];
    const double C24129 = t[1687];
    const double C24137 = t[1035];
    const double C3360 =
        (C24073 + (xCD * C24129)) + (xCD * (C24129 + (xCD * C24137)));
    const double C12964 = t[1856];
    const double C12965 = t[1104];
    const double C3325 = C12964 + (yCD * C12965);
    const double C24057 = t[1105];
    const double C24065 = t[1039];
    const double C35755 = t[963];
    const double C81545 = t[953];
    const double C3318 = ((C81545 + (yAB * C35755)) + (xCD * C24057)) +
                         (xCD * (C24057 + (xCD * C24065)));
    const double C128696 = t[2009];
    const double C23814 = t[1046];
    const double C47940 = t[720];
    const double cnst21309 = t[2040];
    const double C12720 =
        ((C31823 + C128696) + (xAB * (cnst21309 + (xAB * C47940)))) +
        (yCD * C23814);
    const double C12721 = t[1109];
    const double C3115 = C12720 + (yCD * C12721);
    const double C23741 = t[1875];
    const double C23797 = t[1710];
    const double C23805 = t[1043];
    const double C3108 =
        (C23741 + (xCD * C23797)) + (xCD * (C23797 + (xCD * C23805)));
    const double C12669 = t[1881];
    const double C12670 = t[1111];
    const double C3073 = C12669 + (yCD * C12670);
    const double C128576 = t[2016];
    const double C23725 = t[1112];
    const double C47700 = t[733];
    const double cnst26486 = t[1399];
    const double C12660 =
        ((C31691 + C128576) + (xAB * (cnst26486 + (xAB * C47700)))) +
        (xCD * C23725);
    const double C23733 = t[1048];
    const double C3066 = C12660 + (xCD * (C23725 + (xCD * C23733)));
    const double cnst56211 =
        ((3 * cnst56150) + (cnst54352 * C84)) - (cnst54352 * C91);
    const double cnst56216 =
        ((((cnst56211 + cnst56138) - cnst56137) - cnst56136) + cnst56135) -
        cnst56127;
    const double cnst56221 =
        ((((cnst56216 + cnst56126) + cnst56125) - cnst56124) + cnst56116) -
        cnst56115;
    const double cnst56225 =
        (((cnst56221 - cnst56114) + cnst56113) + (cnst42593 * C3066)) -
        (cnst42593 * C3073);
    const double cnst56228 =
        ((cnst56225 - (cnst42593 * C3108)) + (cnst42593 * C3115)) -
        (cnst42593 * C3318);
    gx[374] += ((cnst56228 + (cnst42593 * C3325)) + (cnst42593 * C3360)) -
               (cnst42593 * C3367);
    const double C11541 = t[1114];
    const double C124716 = t[1055];
    const double C22486 = t[1053];
    const double C34325 = t[16];
    const double C2107 =
        ((C124716 + (zAB * C34325)) + (yCD * C22486)) + (yCD * C11541);
    const double C22413 = t[1890];
    const double C22469 = t[1716];
    const double C22477 = t[1051];
    const double C2100 =
        (C22413 + (xCD * C22469)) + (xCD * (C22469 + (xCD * C22477)));
    const double C11489 = t[1891];
    const double C11490 = t[1116];
    const double C2065 = C11489 + (yCD * C11490);
    const double C124608 = t[1074];
    const double C22397 = t[1118];
    const double C22405 = t[1057];
    const double C34205 = t[35];
    const double C2058 = ((C124608 + (zAB * C34205)) + (xCD * C22397)) +
                         (xCD * (C22397 + (xCD * C22405)));
    const double C20494 = t[1063];
    const double C32464 = t[3022];
    const double C32465 = t[41];
    const double C9771 = t[1120];
    const double C595 =
        ((C32464 + (zAB * C32465)) + (yCD * C20494)) + (yCD * C9771);
    const double C20421 = t[1908];
    const double C20477 = t[1733];
    const double C20485 = t[1060];
    const double C588 =
        (C20421 + (xCD * C20477)) + (xCD * (C20477 + (xCD * C20485)));
    const double C9719 = t[1913];
    const double C9720 = t[1123];
    const double C553 = C9719 + (yCD * C9720);
    const double C20405 = t[1124];
    const double C20413 = t[1066];
    const double C32344 = t[3040];
    const double C32345 = t[47];
    const double C546 = ((C32344 + (zAB * C32345)) + (xCD * C20405)) +
                        (xCD * (C20405 + (xCD * C20413)));
    const double cnst56265 =
        ((((cnst56211 - cnst56138) + cnst56137) + cnst56136) - cnst56135) +
        (cnst42593 * C546);
    const double cnst56268 =
        ((cnst56265 - (cnst42593 * C553)) - (cnst42593 * C588)) +
        (cnst42593 * C595);
    const double cnst56273 =
        ((((cnst56268 + cnst56127) - cnst56126) - cnst56125) + cnst56124) +
        cnst56116;
    const double cnst56278 =
        ((((cnst56273 - cnst56115) - cnst56114) + cnst56113) -
         (cnst42593 * C2058)) +
        (cnst42593 * C2065);
    gx[574] += (cnst56278 + (cnst42593 * C2100)) - (cnst42593 * C2107);
    const double C11254 = t[1139];
    const double C11255 = t[633];
    const double C1862 = C11254 + (zCD * C11255);
    const double C11203 = t[482];
    const double C11204 = t[638];
    const double C1820 = C11203 + (zCD * C11204);
    const double C10959 = t[1044];
    const double C10960 = t[648];
    const double C1610 = C10959 + (zCD * C10960);
    const double C10908 = t[487];
    const double C10909 = t[653];
    const double C1568 = C10908 + (zCD * C10909);
    const double C9484 = t[1064];
    const double C9485 = t[658];
    const double C350 = C9484 + (zCD * C9485);
    const double C9433 = t[494];
    const double C9434 = t[664];
    const double C308 = C9433 + (zCD * C9434);
    const double C9189 = t[1096];
    const double C9190 = t[668];
    const double C98 = C9189 + (zCD * C9190);
    const double cnst56293 = cnst44645 * C98;
    const double C9138 = t[502];
    const double C9139 = t[676];
    const double C56 = C9138 + (zCD * C9139);
    const double cnst56297 = (cnst44645 * C56) - (cnst56148 + cnst56149);
    const double cnst56300 = ((cnst56297 + cnst56147) + cnst56146) - cnst56293;
    const double cnst56305 =
        ((((3 * cnst56300) + cnst56138) + cnst56137) - (cnst42593 * C308)) -
        cnst56136;
    const double cnst56310 =
        ((((cnst56305 - cnst56135) + (cnst42593 * C350)) + cnst56127) +
         cnst56126) -
        (cnst42593 * C1568);
    const double cnst56315 =
        ((((cnst56310 - cnst56125) - cnst56124) + (cnst42593 * C1610)) -
         cnst56116) -
        cnst56115;
    gx[622] += (((cnst56315 + (cnst42593 * C1820)) + cnst56114) + cnst56113) -
               (cnst42593 * C1862);
    const double C138257 = t[2485];
    const double C138261 = t[1924];
    const double C218085 = t[448];
    const double C218681 = t[374];
    const double C125906 =
        ((((3 * C218085) - ((C138279 * C216043) * cnst4)) - C218681) +
         C138257) +
        (zAB * C138261);
    const double C125907 = t[1926];
    const double C36802 = t[2493];
    const double C3623 =
        (((C125906 + C36802) + (zAB * C125907)) + (yCD * C114417)) +
        (yCD * C103250);
    const double C114344 = t[592];
    const double C3616 =
        (C114344 + (xCD * C114400)) + (xCD * (C114400 + (xCD * C114408)));
    const double C103198 = t[594];
    const double C3581 = C103198 + (yCD * C103199);
    const double C138029 = t[4787];
    const double C138033 = t[1944];
    const double C218679 = t[249];
    const double cnst30446 = t[501];
    const double C125786 =
        ((((3 * cnst30446) - ((C138051 * C216041) * cnst4)) - C218679) +
         C138029) +
        (zAB * C138033);
    const double C125787 = t[1945];
    const double C36682 = t[4790];
    const double C3574 =
        (((C125786 + C36682) + (zAB * C125787)) + (xCD * C114328)) +
        (xCD * (C114328 + (xCD * C114336)));
    const double cnst56348 = 0.375 * C3371;
    const double cnst56349 = 0.375 * C3364;
    const double cnst56350 = 0.375 * C3329;
    const double cnst56351 = 0.375 * C3322;
    const double cnst56352 = 0.375 * C3119;
    const double cnst56353 = 0.375 * C3112;
    const double cnst56354 = 0.375 * C3077;
    const double cnst56355 = 0.375 * C3070;
    const double cnst56356 = 0.375 * C2111;
    const double cnst56357 = 0.375 * C2104;
    const double cnst56358 = 0.375 * C2069;
    const double cnst56359 = 0.375 * C2062;
    const double cnst56360 = 0.1875 * C1859;
    const double cnst56361 = 0.1875 * C1852;
    const double cnst56362 = 0.1875 * C1817;
    const double cnst56363 = 0.1875 * C1810;
    const double cnst56364 = 0.1875 * C1607;
    const double cnst56365 = 0.1875 * C1600;
    const double cnst56366 = 0.1875 * C1565;
    const double cnst56367 = 0.1875 * C1558;
    const double cnst56368 = 0.375 * C599;
    const double cnst56369 = 0.375 * C592;
    const double cnst56370 = 0.375 * C557;
    const double cnst56371 = 0.375 * C550;
    const double cnst56372 = 0.1875 * C347;
    const double cnst56373 = 0.1875 * C340;
    const double cnst56374 = 0.1875 * C305;
    const double cnst56375 = 0.1875 * C298;
    const double cnst51667 = t[1316];
    const double cnst56380 =
        ((((cnst51667 + cnst56375) - cnst56374) - cnst56373) + cnst56372) -
        cnst56371;
    const double cnst56385 =
        ((((cnst56380 + cnst56370) + cnst56369) - cnst56368) + cnst56367) -
        cnst56366;
    const double cnst56390 =
        ((((cnst56385 - cnst56365) + cnst56364) + cnst56363) - cnst56362) -
        cnst56361;
    const double cnst56395 =
        ((((cnst56390 + cnst56360) - cnst56359) + cnst56358) + cnst56357) -
        cnst56356;
    const double cnst56400 =
        ((((cnst56395 - cnst56355) + cnst56354) + cnst56353) - cnst56352) -
        cnst56351;
    const double cnst56405 =
        ((((cnst56400 + cnst56350) + cnst56349) - cnst56348) + (0.75 * C3574)) -
        (0.75 * C3581);
    gz[324] += (cnst56405 - (0.75 * C3616)) + (0.75 * C3623);
    const double C114100 = t[2656];
    const double C3413 = (C114100 + (yCD * C114156)) + (yCD * C103006);
    const double C114028 = t[220];
    const double C3406 =
        (C114028 + (xCD * C114140)) + (xCD * (C114140 + (xCD * C114148)));
    const double C113768 = t[2670];
    const double C3161 = (C113768 + (yCD * C113824)) + (yCD * C102711);
    const double C113696 = t[229];
    const double C3154 =
        (C113696 + (xCD * C113808)) + (xCD * (C113808 + (xCD * C113816)));
    const double cnst56421 = 0.375 * C1901;
    const double cnst56422 = 0.375 * C1894;
    const double cnst56423 = 0.375 * C1649;
    const double cnst56424 = 0.375 * C1642;
    const double cnst56425 = 0.375 * C389;
    const double cnst56426 = 0.375 * C382;
    const double cnst51652 = t[1310];
    const double cnst51656 = t[1312];
    const double cnst51665 = t[1315];
    const double cnst56432 =
        (((cnst51665 + cnst51656) - cnst51652) - (0.375 * C130)) +
        (0.375 * C137);
    const double cnst56437 =
        ((((cnst56432 - cnst56375) + cnst56374) - cnst56373) + cnst56372) +
        cnst56426;
    const double cnst56442 =
        ((((cnst56437 - cnst56425) + cnst56367) - cnst56366) + cnst56365) -
        cnst56364;
    const double cnst56447 =
        ((((cnst56442 - cnst56424) + cnst56423) - cnst56363) + cnst56362) -
        cnst56361;
    const double cnst56452 =
        ((((cnst56447 + cnst56360) + cnst56422) - cnst56421) - cnst56355) +
        cnst56354;
    const double cnst56456 =
        (((cnst56452 - cnst56353) + cnst56352) + (0.75 * C3154)) -
        (0.75 * C3161);
    const double cnst56461 =
        ((((cnst56456 + cnst56351) - cnst56350) + cnst56349) - cnst56348) -
        (0.75 * C3406);
    gz[364] += cnst56461 + (0.75 * C3413);
    const double C112440 = t[2679];
    const double C2153 = (C112440 + (yCD * C112496)) + (yCD * C101531);
    const double C112368 = t[235];
    const double C2146 =
        (C112368 + (xCD * C112480)) + (xCD * (C112480 + (xCD * C112488)));
    const double C110448 = t[2691];
    const double C641 = (C110448 + (yCD * C110504)) + (yCD * C99761);
    const double C110376 = t[243];
    const double C634 =
        (C110376 + (xCD * C110488)) + (xCD * (C110488 + (xCD * C110496)));
    const double cnst56480 =
        ((((cnst56432 + cnst56375) - cnst56374) + cnst56373) - cnst56372) -
        cnst56426;
    const double cnst56485 =
        ((((cnst56480 + cnst56425) - cnst56371) + cnst56370) - cnst56369) +
        cnst56368;
    const double cnst56490 =
        ((((cnst56485 + (0.75 * C634)) - (0.75 * C641)) - cnst56367) +
         cnst56366) -
        cnst56365;
    const double cnst56495 =
        ((((cnst56490 + cnst56364) + cnst56424) - cnst56423) - cnst56363) +
        cnst56362;
    const double cnst56500 =
        ((((cnst56495 - cnst56361) + cnst56360) + cnst56422) - cnst56421) +
        cnst56359;
    gz[564] +=
        ((((cnst56500 - cnst56358) + cnst56357) - cnst56356) - (0.75 * C2146)) +
        (0.75 * C2153);
    const double C42091 = t[3209];
    const double C58699 = t[1369];
    const double C69866 = t[1006];
    const double C81356 = t[2000];
    const double cnst44575 = t[1416];
    const double C3621 =
        (((C42091 + cnst44575) + (zAB * C81356)) + (yCD * C69866)) +
        (yCD * C58699);
    const double C69793 = t[1959];
    const double C69849 = t[1955];
    const double C69857 = t[1003];
    const double C3614 =
        (C69793 + (xCD * C69849)) + (xCD * (C69849 + (xCD * C69857)));
    const double C58647 = t[1960];
    const double C58648 = t[1371];
    const double C3579 = C58647 + (yCD * C58648);
    const double C41983 = t[1405];
    const double C69785 = t[1008];
    const double C81236 = t[2010];
    const double cnst44593 = t[1420];
    const double C3572 =
        (((C41983 + cnst44593) + (zAB * C81236)) + (xCD * C69777)) +
        (xCD * (C69777 + (xCD * C69785)));
    const double cnst56520 = 0.375 * C3369;
    const double cnst56521 = 0.375 * C3362;
    const double cnst56522 = 0.375 * C3327;
    const double cnst56523 = 0.375 * C3320;
    const double cnst56524 = 0.375 * C3117;
    const double cnst56525 = 0.375 * C3110;
    const double cnst56526 = 0.375 * C3075;
    const double cnst56527 = 0.375 * C3068;
    const double cnst56528 = 0.375 * C2109;
    const double cnst56529 = 0.375 * C2102;
    const double cnst56530 = 0.375 * C2067;
    const double cnst56531 = 0.375 * C2060;
    const double cnst56532 = 0.1875 * C1857;
    const double cnst56533 = 0.1875 * C1850;
    const double cnst56534 = 0.1875 * C1815;
    const double cnst56535 = 0.1875 * C1808;
    const double cnst56536 = 0.1875 * C1605;
    const double cnst56537 = 0.1875 * C1598;
    const double cnst56538 = 0.1875 * C1563;
    const double cnst56539 = 0.1875 * C1556;
    const double cnst56540 = 0.375 * C597;
    const double cnst56541 = 0.375 * C590;
    const double cnst56542 = 0.375 * C555;
    const double cnst56543 = 0.375 * C548;
    const double cnst56544 = 0.1875 * C345;
    const double cnst56545 = 0.1875 * C338;
    const double cnst56546 = 0.1875 * C303;
    const double cnst56547 = 0.1875 * C296;
    const double cnst51806 = t[1342];
    const double cnst56552 =
        ((((cnst51806 + cnst56547) - cnst56546) - cnst56545) + cnst56544) -
        cnst56543;
    const double cnst56557 =
        ((((cnst56552 + cnst56542) + cnst56541) - cnst56540) + cnst56539) -
        cnst56538;
    const double cnst56562 =
        ((((cnst56557 - cnst56537) + cnst56536) + cnst56535) - cnst56534) -
        cnst56533;
    const double cnst56567 =
        ((((cnst56562 + cnst56532) - cnst56531) + cnst56530) + cnst56529) -
        cnst56528;
    const double cnst56572 =
        ((((cnst56567 - cnst56527) + cnst56526) + cnst56525) - cnst56524) -
        cnst56523;
    const double cnst56577 =
        ((((cnst56572 + cnst56522) + cnst56521) - cnst56520) + (0.75 * C3572)) -
        (0.75 * C3579);
    gy[324] += (cnst56577 - (0.75 * C3614)) + (0.75 * C3621);
    const double C58455 = t[1262];
    const double C69549 = t[553];
    const double C69605 = t[2573];
    const double C3411 = (C69549 + (yCD * C69605)) + (yCD * C58455);
    const double C69477 = t[689];
    const double C69597 = t[1011];
    const double C3404 =
        (C69477 + (xCD * C69589)) + (xCD * (C69589 + (xCD * C69597)));
    const double C58160 = t[1264];
    const double C69217 = t[560];
    const double C69273 = t[2584];
    const double C3159 = (C69217 + (yCD * C69273)) + (yCD * C58160);
    const double C69145 = t[699];
    const double C69265 = t[1016];
    const double C3152 =
        (C69145 + (xCD * C69257)) + (xCD * (C69257 + (xCD * C69265)));
    const double cnst56593 = 0.375 * C1899;
    const double cnst56594 = 0.375 * C1892;
    const double cnst56595 = 0.375 * C1647;
    const double cnst56596 = 0.375 * C1640;
    const double cnst56597 = 0.375 * C387;
    const double cnst56598 = 0.375 * C380;
    const double cnst51791 = t[1336];
    const double cnst51795 = t[1338];
    const double cnst51804 = t[1341];
    const double cnst56604 =
        (((cnst51804 + cnst51795) - cnst51791) - (0.375 * C128)) +
        (0.375 * C135);
    const double cnst56609 =
        ((((cnst56604 - cnst56547) + cnst56546) - cnst56545) + cnst56544) +
        cnst56598;
    const double cnst56614 =
        ((((cnst56609 - cnst56597) + cnst56539) - cnst56538) + cnst56537) -
        cnst56536;
    const double cnst56619 =
        ((((cnst56614 - cnst56596) + cnst56595) - cnst56535) + cnst56534) -
        cnst56533;
    const double cnst56624 =
        ((((cnst56619 + cnst56532) + cnst56594) - cnst56593) - cnst56527) +
        cnst56526;
    const double cnst56628 =
        (((cnst56624 - cnst56525) + cnst56524) + (0.75 * C3152)) -
        (0.75 * C3159);
    const double cnst56633 =
        ((((cnst56628 + cnst56523) - cnst56522) + cnst56521) - cnst56520) -
        (0.75 * C3404);
    gy[364] += cnst56633 + (0.75 * C3411);
    const double C56980 = t[1266];
    const double C67889 = t[3240];
    const double C67945 = t[999];
    const double C2151 = (C67889 + (yCD * C67945)) + (yCD * C56980);
    const double C67817 = t[415];
    const double C67937 = t[1020];
    const double C2144 =
        (C67817 + (xCD * C67929)) + (xCD * (C67929 + (xCD * C67937)));
    const double C55210 = t[1268];
    const double C65897 = t[3246];
    const double C65953 = t[1005];
    const double C639 = (C65897 + (yCD * C65953)) + (yCD * C55210);
    const double C65825 = t[431];
    const double C65945 = t[1025];
    const double C632 =
        (C65825 + (xCD * C65937)) + (xCD * (C65937 + (xCD * C65945)));
    const double cnst56652 =
        ((((cnst56604 + cnst56547) - cnst56546) + cnst56545) - cnst56544) -
        cnst56598;
    const double cnst56657 =
        ((((cnst56652 + cnst56597) - cnst56543) + cnst56542) - cnst56541) +
        cnst56540;
    const double cnst56662 =
        ((((cnst56657 + (0.75 * C632)) - (0.75 * C639)) - cnst56539) +
         cnst56538) -
        cnst56537;
    const double cnst56667 =
        ((((cnst56662 + cnst56536) + cnst56596) - cnst56595) - cnst56535) +
        cnst56534;
    const double cnst56672 =
        ((((cnst56667 - cnst56533) + cnst56532) + cnst56594) - cnst56593) +
        cnst56531;
    gy[564] +=
        ((((cnst56672 - cnst56530) + cnst56529) - cnst56528) - (0.75 * C2144)) +
        (0.75 * C2151);
    const double C101245 = t[366];
    const double C112180 = t[365];
    const double C41902 = t[2041];
    const double cnst49545 = t[897];
    const double C1908 =
        (((C41902 + cnst49545) + (yAB * C123930)) + (zCD * C112180)) +
        (zCD * C101245);
    const double cnst56681 = 0.375 * C1866;
    const double cnst56682 = 0.375 * C1824;
    const double C111848 = t[369];
    const double C85919 = t[900];
    const double C100949 =
        ((C39249 + C85919) + (xAB * (cnst37889 + (xAB * C134840)))) +
        (zCD * C111848);
    const double C100950 = t[370];
    const double C1656 = C100949 + (zCD * C100950);
    const double cnst56688 = 0.375 * C1614;
    const double cnst56689 = 0.375 * C1572;
    const double C110188 = t[373];
    const double C85122 = t[2045];
    const double C99475 = t[375];
    const double C396 =
        ((C85122 + (yAB * C122163)) + (zCD * C110188)) + (zCD * C99475);
    const double cnst56694 = 0.375 * C354;
    const double cnst56695 = 0.375 * C312;
    const double C109856 = t[378];
    const double C99179 = ((C39249 + cnst52597) +
                           (xAB * ((C52020 + cnst52587) + (xAB * C132321)))) +
                          (zCD * C109856);
    const double C99180 = t[380];
    const double C144 = C99179 + (zCD * C99180);
    const double cnst56710 = ((0.0625 * C46) + (0.0625 * C53)) - (0.125 * C60);
    const double cnst56714 =
        (((cnst56710 + (0.0625 * C88)) + (0.0625 * C95)) - (0.125 * C102)) -
        (0.125 * C130);
    const double cnst56716 = (cnst56714 - (0.125 * C137)) + (0.25 * C144);
    const double cnst56722 =
        (((((3 * cnst56716) - cnst56375) - cnst56374) + cnst56695) -
         cnst56373) -
        cnst56372;
    const double cnst56727 =
        ((((cnst56722 + cnst56694) + cnst56426) + cnst56425) - (0.75 * C396)) -
        cnst56367;
    const double cnst56732 =
        ((((cnst56727 - cnst56366) + cnst56689) - cnst56365) - cnst56364) +
        cnst56688;
    const double cnst56737 =
        ((((cnst56732 + cnst56424) + cnst56423) - (0.75 * C1656)) + cnst56363) +
        cnst56362;
    const double cnst56742 =
        ((((cnst56737 - cnst56682) + cnst56361) + cnst56360) - cnst56681) -
        cnst56422;
    gz[612] += (cnst56742 - cnst56421) + (0.75 * C1908);
    const double C102963 = t[2657];
    const double C102964 = t[156];
    const double C3378 = C102963 + (zCD * C102964);
    const double C102912 = t[223];
    const double C102913 = t[166];
    const double C3336 = C102912 + (zCD * C102913);
    const double C102668 = t[2672];
    const double C102669 = t[174];
    const double C3126 = C102668 + (zCD * C102669);
    const double C102617 = t[230];
    const double C102618 = t[178];
    const double C3084 = C102617 + (zCD * C102618);
    const double cnst56756 =
        (((3 * cnst56710) - cnst51656) - cnst51652) + (0.375 * C102);
    const double cnst56761 =
        ((((cnst56756 - cnst56375) - cnst56374) + cnst56695) + cnst56373) +
        cnst56372;
    const double cnst56766 =
        ((((cnst56761 - cnst56694) + cnst56367) + cnst56366) - cnst56689) -
        cnst56365;
    const double cnst56771 =
        ((((cnst56766 - cnst56364) + cnst56688) - cnst56363) - cnst56362) +
        cnst56682;
    const double cnst56776 =
        ((((cnst56771 + cnst56361) + cnst56360) - cnst56681) - cnst56355) -
        cnst56354;
    const double cnst56780 =
        (((cnst56776 + (0.75 * C3084)) + cnst56353) + cnst56352) -
        (0.75 * C3126);
    const double cnst56785 =
        ((((cnst56780 + cnst56351) + cnst56350) - (0.75 * C3336)) - cnst56349) -
        cnst56348;
    gz[372] += cnst56785 + (0.75 * C3378);
    const double C101488 = t[2681];
    const double C101489 = t[181];
    const double C2118 = C101488 + (zCD * C101489);
    const double C101437 = t[238];
    const double C101438 = t[188];
    const double C2076 = C101437 + (zCD * C101438);
    const double C99718 = t[2692];
    const double C99719 = t[193];
    const double C606 = C99718 + (zCD * C99719);
    const double C99667 = t[244];
    const double C99668 = t[199];
    const double C564 = C99667 + (zCD * C99668);
    const double cnst56798 =
        ((((cnst56756 + cnst56375) + cnst56374) - cnst56695) - cnst56373) -
        cnst56372;
    const double cnst56803 =
        ((((cnst56798 + cnst56694) - cnst56371) - cnst56370) + (0.75 * C564)) +
        cnst56369;
    const double cnst56808 =
        ((((cnst56803 + cnst56368) - (0.75 * C606)) - cnst56367) - cnst56366) +
        cnst56689;
    const double cnst56813 =
        ((((cnst56808 + cnst56365) + cnst56364) - cnst56688) - cnst56363) -
        cnst56362;
    const double cnst56818 =
        ((((cnst56813 + cnst56682) + cnst56361) + cnst56360) - cnst56681) +
        cnst56359;
    gz[572] +=
        ((((cnst56818 + cnst56358) - (0.75 * C2076)) - cnst56357) - cnst56356) +
        (0.75 * C2118);
    const double C216698 = t[203];
    const double C217397 = t[1603];
    const double C90858 = t[1982];
    const double C90880 = t[1596];
    const double C79378 =
        ((((3 * C216698) - ((C90880 * C216044) * cnst4)) - C217397) + C90858) +
        (yAB * C90862);
    const double C34732 = t[1983];
    const double C56694 = t[221];
    const double C67629 = t[219];
    const double C1906 =
        (((C79378 + C34732) + (yAB * C79379)) + (zCD * C67629)) +
        (zCD * C56694);
    const double cnst56834 = 0.375 * C1864;
    const double cnst56835 = 0.375 * C1822;
    const double C217307 = t[3938];
    const double C217308 = t[682];
    const double C88345 = t[3734];
    const double C90280 = t[1515];
    const double C67296 =
        (((C217307 - ((C88345 * C216044) * cnst4)) - C217308) +
         (xAB * C90280)) +
        (xAB * (C90280 + (xAB * C90289)));
    const double C56399 = t[228];
    const double C67297 = t[226];
    const double C1654 = (C67296 + (zCD * C67297)) + (zCD * C56399);
    const double cnst56845 = 0.375 * C1612;
    const double cnst56846 = 0.375 * C1570;
    const double C54924 = t[239];
    const double C65637 = t[234];
    const double C394 =
        ((cnst45683 + (yAB * C77612)) + (zCD * C65637)) + (zCD * C54924);
    const double cnst56851 = 0.375 * C352;
    const double cnst56852 = 0.375 * C310;
    const double C54629 = t[247];
    const double C65305 = t[245];
    const double C142 =
        ((C77301 + (xAB * (C87761 + (xAB * C87770)))) + (zCD * C65305)) +
        (zCD * C54629);
    const double cnst56867 = ((0.0625 * C44) + (0.0625 * C51)) - (0.125 * C58);
    const double cnst56871 =
        (((cnst56867 + (0.0625 * C86)) + (0.0625 * C93)) - (0.125 * C100)) -
        (0.125 * C128);
    const double cnst56873 = (cnst56871 - (0.125 * C135)) + (0.25 * C142);
    const double cnst56879 =
        (((((3 * cnst56873) - cnst56547) - cnst56546) + cnst56852) -
         cnst56545) -
        cnst56544;
    const double cnst56884 =
        ((((cnst56879 + cnst56851) + cnst56598) + cnst56597) - (0.75 * C394)) -
        cnst56539;
    const double cnst56889 =
        ((((cnst56884 - cnst56538) + cnst56846) - cnst56537) - cnst56536) +
        cnst56845;
    const double cnst56894 =
        ((((cnst56889 + cnst56596) + cnst56595) - (0.75 * C1654)) + cnst56535) +
        cnst56534;
    const double cnst56899 =
        ((((cnst56894 - cnst56835) + cnst56533) + cnst56532) - cnst56834) -
        cnst56594;
    gy[612] += (cnst56899 - cnst56593) + (0.75 * C1906);
    const double C58412 = t[556];
    const double C58413 = t[108];
    const double C3376 = C58412 + (zCD * C58413);
    const double C58361 = t[690];
    const double C58362 = t[114];
    const double C3334 = C58361 + (zCD * C58362);
    const double C58117 = t[561];
    const double C58118 = t[119];
    const double C3124 = C58117 + (zCD * C58118);
    const double C58066 = t[701];
    const double C58067 = t[124];
    const double C3082 = C58066 + (zCD * C58067);
    const double cnst56913 =
        (((3 * cnst56867) - cnst51795) - cnst51791) + (0.375 * C100);
    const double cnst56918 =
        ((((cnst56913 - cnst56547) - cnst56546) + cnst56852) + cnst56545) +
        cnst56544;
    const double cnst56923 =
        ((((cnst56918 - cnst56851) + cnst56539) + cnst56538) - cnst56846) -
        cnst56537;
    const double cnst56928 =
        ((((cnst56923 - cnst56536) + cnst56845) - cnst56535) - cnst56534) +
        cnst56835;
    const double cnst56933 =
        ((((cnst56928 + cnst56533) + cnst56532) - cnst56834) - cnst56527) -
        cnst56526;
    const double cnst56937 =
        (((cnst56933 + (0.75 * C3082)) + cnst56525) + cnst56524) -
        (0.75 * C3124);
    const double cnst56942 =
        ((((cnst56937 + cnst56523) + cnst56522) - (0.75 * C3334)) - cnst56521) -
        cnst56520;
    gy[372] += cnst56942 + (0.75 * C3376);
    const double C56937 = t[3241];
    const double C56938 = t[2137];
    const double C2116 = C56937 + (zCD * C56938);
    const double C56886 = t[416];
    const double C56887 = t[2141];
    const double C2074 = C56886 + (zCD * C56887);
    const double C55167 = t[3248];
    const double C55168 = t[2149];
    const double C604 = C55167 + (zCD * C55168);
    const double C55116 = t[433];
    const double C55117 = t[2157];
    const double C562 = C55116 + (zCD * C55117);
    const double cnst56955 =
        ((((cnst56913 + cnst56547) + cnst56546) - cnst56852) - cnst56545) -
        cnst56544;
    const double cnst56960 =
        ((((cnst56955 + cnst56851) - cnst56543) - cnst56542) + (0.75 * C562)) +
        cnst56541;
    const double cnst56965 =
        ((((cnst56960 + cnst56540) - (0.75 * C604)) - cnst56539) - cnst56538) +
        cnst56846;
    const double cnst56970 =
        ((((cnst56965 + cnst56537) + cnst56536) - cnst56845) - cnst56535) -
        cnst56534;
    const double cnst56975 =
        ((((cnst56970 + cnst56835) + cnst56533) + cnst56532) - cnst56834) +
        cnst56531;
    gy[572] +=
        ((((cnst56975 + cnst56530) - (0.75 * C2074)) - cnst56529) - cnst56528) +
        (0.75 * C2116);
    const double C36185 = t[722];
    const double C40355 = t[3957];
    const double cnst44668 = t[1451];
    const double C3619 =
        (((C40355 + cnst44668) + (zAB * C36185)) + (yCD * C24478)) +
        (yCD * C13311);
    const double C24405 = t[530];
    const double C3612 =
        (C24405 + (xCD * C24461)) + (xCD * (C24461 + (xCD * C24469)));
    const double C13259 = t[531];
    const double C3577 = C13259 + (yCD * C13260);
    const double C36065 = t[734];
    const double C40247 = t[1069];
    const double cnst44687 = t[1460];
    const double C3570 =
        (((C40247 + cnst44687) + (zAB * C36065)) + (xCD * C24389)) +
        (xCD * (C24389 + (xCD * C24397)));
    const double cnst56995 = 0.375 * C3367;
    const double cnst56996 = 0.375 * C3360;
    const double cnst56997 = 0.375 * C3325;
    const double cnst56998 = 0.375 * C3318;
    const double cnst56999 = 0.375 * C3115;
    const double cnst57000 = 0.375 * C3108;
    const double cnst57001 = 0.375 * C3073;
    const double cnst57002 = 0.375 * C3066;
    const double cnst57003 = 0.375 * C2107;
    const double cnst57004 = 0.375 * C2100;
    const double cnst57005 = 0.375 * C2065;
    const double cnst57006 = 0.375 * C2058;
    const double cnst57007 = 0.1875 * C1855;
    const double cnst57008 = 0.1875 * C1848;
    const double cnst57009 = 0.1875 * C1813;
    const double cnst57010 = 0.1875 * C1806;
    const double cnst57011 = 0.1875 * C1603;
    const double cnst57012 = 0.1875 * C1596;
    const double cnst57013 = 0.1875 * C1561;
    const double cnst57014 = 0.1875 * C1554;
    const double cnst57015 = 0.375 * C595;
    const double cnst57016 = 0.375 * C588;
    const double cnst57017 = 0.375 * C553;
    const double cnst57018 = 0.375 * C546;
    const double cnst57019 = 0.1875 * C343;
    const double cnst57020 = 0.1875 * C336;
    const double cnst57021 = 0.1875 * C301;
    const double cnst57022 = 0.1875 * C294;
    const double cnst57027 =
        ((((cnst53827 + cnst57022) - cnst57021) - cnst57020) + cnst57019) -
        cnst57018;
    const double cnst57032 =
        ((((cnst57027 + cnst57017) + cnst57016) - cnst57015) + cnst57014) -
        cnst57013;
    const double cnst57037 =
        ((((cnst57032 - cnst57012) + cnst57011) + cnst57010) - cnst57009) -
        cnst57008;
    const double cnst57042 =
        ((((cnst57037 + cnst57007) - cnst57006) + cnst57005) + cnst57004) -
        cnst57003;
    const double cnst57047 =
        ((((cnst57042 - cnst57002) + cnst57001) + cnst57000) - cnst56999) -
        cnst56998;
    const double cnst57052 =
        ((((cnst57047 + cnst56997) + cnst56996) - cnst56995) + (0.75 * C3570)) -
        (0.75 * C3577);
    gx[324] += (cnst57052 - (0.75 * C3612)) + (0.75 * C3619);
    const double C24161 = t[435];
    const double C3409 = (C24161 + (yCD * C24217)) + (yCD * C13067);
    const double C24089 = t[1787];
    const double C3402 =
        (C24089 + (xCD * C24201)) + (xCD * (C24201 + (xCD * C24209)));
    const double C23829 = t[444];
    const double C3157 = (C23829 + (yCD * C23885)) + (yCD * C12772);
    const double C23757 = t[1792];
    const double C3150 =
        (C23757 + (xCD * C23869)) + (xCD * (C23869 + (xCD * C23877)));
    const double cnst57068 = 0.375 * C1897;
    const double cnst57069 = 0.375 * C1890;
    const double cnst57070 = 0.375 * C1645;
    const double cnst57071 = 0.375 * C1638;
    const double cnst57072 = 0.375 * C385;
    const double cnst57073 = 0.375 * C378;
    const double cnst57079 =
        (((cnst53825 + cnst53767) - cnst53763) - (0.375 * C126)) +
        (0.375 * C133);
    const double cnst57084 =
        ((((cnst57079 - cnst57022) + cnst57021) - cnst57020) + cnst57019) +
        cnst57073;
    const double cnst57089 =
        ((((cnst57084 - cnst57072) + cnst57014) - cnst57013) + cnst57012) -
        cnst57011;
    const double cnst57094 =
        ((((cnst57089 - cnst57071) + cnst57070) - cnst57010) + cnst57009) -
        cnst57008;
    const double cnst57099 =
        ((((cnst57094 + cnst57007) + cnst57069) - cnst57068) - cnst57002) +
        cnst57001;
    const double cnst57103 =
        (((cnst57099 - cnst57000) + cnst56999) + (0.75 * C3150)) -
        (0.75 * C3157);
    const double cnst57108 =
        ((((cnst57103 + cnst56998) - cnst56997) + cnst56996) - cnst56995) -
        (0.75 * C3402);
    gx[364] += cnst57108 + (0.75 * C3409);
    const double C22501 = t[103];
    const double C2149 = (C22501 + (yCD * C22557)) + (yCD * C11592);
    const double C22429 = t[1799];
    const double C2142 =
        (C22429 + (xCD * C22541)) + (xCD * (C22541 + (xCD * C22549)));
    const double C20509 = t[115];
    const double C637 = (C20509 + (yCD * C20565)) + (yCD * C9822);
    const double C20437 = t[1808];
    const double C630 =
        (C20437 + (xCD * C20549)) + (xCD * (C20549 + (xCD * C20557)));
    const double cnst57127 =
        ((((cnst57079 + cnst57022) - cnst57021) + cnst57020) - cnst57019) -
        cnst57073;
    const double cnst57132 =
        ((((cnst57127 + cnst57072) - cnst57018) + cnst57017) - cnst57016) +
        cnst57015;
    const double cnst57137 =
        ((((cnst57132 + (0.75 * C630)) - (0.75 * C637)) - cnst57014) +
         cnst57013) -
        cnst57012;
    const double cnst57142 =
        ((((cnst57137 + cnst57011) + cnst57071) - cnst57070) - cnst57010) +
        cnst57009;
    const double cnst57147 =
        ((((cnst57142 - cnst57008) + cnst57007) + cnst57069) - cnst57068) +
        cnst57006;
    gx[564] +=
        ((((cnst57147 - cnst57005) + cnst57004) - cnst57003) - (0.75 * C2142)) +
        (0.75 * C2149);
    const double C11306 = t[1276];
    const double C22241 = t[1275];
    const double cnst50923 = t[1196];
    const double C1904 =
        (((C38399 + cnst50923) + (yAB * C34115)) + (zCD * C22241)) +
        (zCD * C11306);
    const double cnst57156 = 0.375 * C1862;
    const double cnst57157 = 0.375 * C1820;
    const double C21909 = t[1279];
    const double C31933 = t[988];
    const double C82602 = t[1200];
    const double C11010 =
        ((C31933 + C82602) + (xAB * (cnst50930 + (xAB * C45567)))) +
        (zCD * C21909);
    const double C11011 = t[1280];
    const double C1652 = C11010 + (zCD * C11011);
    const double cnst57164 = 0.375 * C1610;
    const double cnst57165 = 0.375 * C1568;
    const double C20249 = t[1284];
    const double C32254 = t[305];
    const double C9536 = t[1285];
    const double C392 =
        ((C32254 + (yAB * C32255)) + (zCD * C20249)) + (zCD * C9536);
    const double cnst57170 = 0.375 * C350;
    const double cnst57171 = 0.375 * C308;
    const double C215198 = t[5300];
    const double C216062 = t[1319];
    const double C42972 = t[987];
    const double C42996 = t[1258];
    const double C31936 =
        ((((3 * C215198) - ((C42996 * C216044) * cnst4)) - C216062) + C42972) +
        (xAB * C42976);
    const double C19917 = t[1288];
    const double C42983 = t[1864];
    const double C9240 =
        ((C31936 + C31933) + (xAB * ((C42976 + C42983) + (xAB * C42986)))) +
        (zCD * C19917);
    const double C9241 = t[1289];
    const double C140 = C9240 + (zCD * C9241);
    const double cnst57194 = ((0.0625 * C40) + (0.0625 * C49)) - (0.125 * C56);
    const double cnst57198 =
        (((cnst57194 + (0.0625 * C84)) + (0.0625 * C91)) - (0.125 * C98)) -
        (0.125 * C126);
    const double cnst57200 = (cnst57198 - (0.125 * C133)) + (0.25 * C140);
    const double cnst57206 =
        (((((3 * cnst57200) - cnst57022) - cnst57021) + cnst57171) -
         cnst57020) -
        cnst57019;
    const double cnst57211 =
        ((((cnst57206 + cnst57170) + cnst57073) + cnst57072) - (0.75 * C392)) -
        cnst57014;
    const double cnst57216 =
        ((((cnst57211 - cnst57013) + cnst57165) - cnst57012) - cnst57011) +
        cnst57164;
    const double cnst57221 =
        ((((cnst57216 + cnst57071) + cnst57070) - (0.75 * C1652)) + cnst57010) +
        cnst57009;
    const double cnst57226 =
        ((((cnst57221 - cnst57157) + cnst57008) + cnst57007) - cnst57156) -
        cnst57069;
    gx[612] += (cnst57226 - cnst57068) + (0.75 * C1904);
    const double C13024 = t[436];
    const double C13025 = t[1036];
    const double C3374 = C13024 + (zCD * C13025);
    const double C12973 = t[1788];
    const double C12974 = t[1041];
    const double C3332 = C12973 + (zCD * C12974);
    const double C12729 = t[445];
    const double C12730 = t[1045];
    const double C3122 = C12729 + (zCD * C12730);
    const double C12678 = t[1793];
    const double C12679 = t[1049];
    const double C3080 = C12678 + (zCD * C12679);
    const double cnst57240 =
        (((3 * cnst57194) - cnst53767) - cnst53763) + (0.375 * C98);
    const double cnst57245 =
        ((((cnst57240 - cnst57022) - cnst57021) + cnst57171) + cnst57020) +
        cnst57019;
    const double cnst57250 =
        ((((cnst57245 - cnst57170) + cnst57014) + cnst57013) - cnst57165) -
        cnst57012;
    const double cnst57255 =
        ((((cnst57250 - cnst57011) + cnst57164) - cnst57010) - cnst57009) +
        cnst57157;
    const double cnst57260 =
        ((((cnst57255 + cnst57008) + cnst57007) - cnst57156) - cnst57002) -
        cnst57001;
    const double cnst57264 =
        (((cnst57260 + (0.75 * C3080)) + cnst57000) + cnst56999) -
        (0.75 * C3122);
    const double cnst57269 =
        ((((cnst57264 + cnst56998) + cnst56997) - (0.75 * C3332)) - cnst56996) -
        cnst56995;
    gx[372] += cnst57269 + (0.75 * C3374);
    const double C11549 = t[106];
    const double C11550 = t[1052];
    const double C2114 = C11549 + (zCD * C11550);
    const double C11498 = t[1800];
    const double C11499 = t[1058];
    const double C2072 = C11498 + (zCD * C11499);
    const double C9779 = t[117];
    const double C9780 = t[1061];
    const double C602 = C9779 + (zCD * C9780);
    const double C9728 = t[1815];
    const double C9729 = t[1068];
    const double C560 = C9728 + (zCD * C9729);
    const double cnst57282 =
        ((((cnst57240 + cnst57022) + cnst57021) - cnst57171) - cnst57020) -
        cnst57019;
    const double cnst57287 =
        ((((cnst57282 + cnst57170) - cnst57018) - cnst57017) + (0.75 * C560)) +
        cnst57016;
    const double cnst57292 =
        ((((cnst57287 + cnst57015) - (0.75 * C602)) - cnst57014) - cnst57013) +
        cnst57165;
    const double cnst57297 =
        ((((cnst57292 + cnst57012) + cnst57011) - cnst57164) - cnst57010) -
        cnst57009;
    const double cnst57302 =
        ((((cnst57297 + cnst57157) + cnst57008) + cnst57007) - cnst57156) +
        cnst57006;
    gx[572] +=
        ((((cnst57302 + cnst57005) - (0.75 * C2072)) - cnst57004) - cnst57003) +
        (0.75 * C2114);
    const double C114432 = t[70];
    const double C3665 = (C114432 + (yCD * C114488)) + (yCD * C103301);
    const double C114360 = t[656];
    const double C3658 =
        (C114360 + (xCD * C114472)) + (xCD * (C114472 + (xCD * C114480)));
    const double cnst57314 = cnst44642 * C3623;
    const double cnst57315 = cnst44642 * C3616;
    const double cnst57316 = cnst44642 * C3581;
    const double cnst57317 = cnst44642 * C3574;
    const double cnst57318 = cnst44642 * C3413;
    const double cnst57319 = cnst44642 * C3406;
    const double cnst57320 = cnst44645 * C3371;
    const double cnst57321 = cnst44645 * C3364;
    const double cnst57322 = cnst44645 * C3329;
    const double cnst57323 = cnst44645 * C3322;
    const double cnst57324 = cnst44642 * C3161;
    const double cnst57325 = cnst44642 * C3154;
    const double cnst57326 = cnst44645 * C3119;
    const double cnst57327 = cnst44645 * C3112;
    const double cnst57328 = cnst44645 * C3077;
    const double cnst57329 = cnst44645 * C3070;
    const double cnst57330 = cnst44642 * C2153;
    const double cnst57331 = cnst44642 * C2146;
    const double cnst57332 = cnst44645 * C2111;
    const double cnst57333 = cnst44645 * C2104;
    const double cnst57334 = cnst44645 * C2069;
    const double cnst57335 = cnst44645 * C2062;
    const double cnst57336 = cnst44645 * C1901;
    const double cnst57337 = cnst44645 * C1894;
    const double cnst57338 = cnst54386 * C1859;
    const double cnst57339 = cnst54386 * C1852;
    const double cnst57340 = cnst54386 * C1817;
    const double cnst57341 = cnst54386 * C1810;
    const double cnst57342 = cnst44645 * C1649;
    const double cnst57343 = cnst44645 * C1642;
    const double cnst57344 = cnst54386 * C1607;
    const double cnst57345 = cnst54386 * C1600;
    const double cnst57346 = cnst54386 * C1565;
    const double cnst57347 = cnst54386 * C1558;
    const double cnst57348 = cnst44642 * C641;
    const double cnst57349 = cnst44642 * C634;
    const double cnst57350 = cnst44645 * C599;
    const double cnst57351 = cnst44645 * C592;
    const double cnst57352 = cnst44645 * C557;
    const double cnst57353 = cnst44645 * C550;
    const double cnst57354 = cnst44645 * C389;
    const double cnst57355 = cnst44645 * C382;
    const double cnst57356 = cnst54386 * C347;
    const double cnst57357 = cnst54386 * C340;
    const double cnst57358 = cnst54386 * C305;
    const double cnst57359 = cnst54386 * C298;
    const double cnst57364 =
        ((((cnst54395 - cnst57359) + cnst57358) - cnst57357) + cnst57356) +
        cnst57355;
    const double cnst57369 =
        ((((cnst57364 - cnst57354) + cnst57353) - cnst57352) + cnst57351) -
        cnst57350;
    const double cnst57374 =
        ((((cnst57369 - cnst57349) + cnst57348) - cnst57347) + cnst57346) -
        cnst57345;
    const double cnst57379 =
        ((((cnst57374 + cnst57344) + cnst57343) - cnst57342) - cnst57341) +
        cnst57340;
    const double cnst57384 =
        ((((cnst57379 - cnst57339) + cnst57338) + cnst57337) - cnst57336) +
        cnst57335;
    const double cnst57389 =
        ((((cnst57384 - cnst57334) + cnst57333) - cnst57332) - cnst57331) +
        cnst57330;
    const double cnst57394 =
        ((((cnst57389 + cnst57329) - cnst57328) + cnst57327) - cnst57326) -
        cnst57325;
    const double cnst57399 =
        ((((cnst57394 + cnst57324) + cnst57323) - cnst57322) + cnst57321) -
        cnst57320;
    const double cnst57404 =
        ((((cnst57399 - cnst57319) + cnst57318) - cnst57317) + cnst57316) -
        cnst57315;
    gz[314] +=
        ((cnst57404 + cnst57314) + (cnst53647 * C3658)) - (cnst53647 * C3665);
    const double C103258 = t[72];
    const double C103259 = t[1207];
    const double C3630 = C103258 + (zCD * C103259);
    const double C103207 = t[657];
    const double C103208 = t[1216];
    const double C3588 = C103207 + (zCD * C103208);
    const double cnst57411 = cnst44642 * C3378;
    const double cnst57412 = cnst44642 * C3336;
    const double cnst57413 = cnst44642 * C3126;
    const double cnst57414 = cnst44642 * C3084;
    const double cnst57415 = cnst44642 * C2118;
    const double cnst57416 = cnst44642 * C2076;
    const double cnst57417 = cnst44645 * C1866;
    const double cnst57418 = cnst44645 * C1824;
    const double cnst57419 = cnst44645 * C1614;
    const double cnst57420 = cnst44645 * C1572;
    const double cnst57421 = cnst44642 * C606;
    const double cnst57422 = cnst44642 * C564;
    const double cnst57423 = cnst44645 * C354;
    const double cnst57424 = cnst44645 * C312;
    const double cnst57429 =
        ((((cnst54549 - cnst57359) - cnst57358) + cnst57424) + cnst57357) +
        cnst57356;
    const double cnst57434 =
        ((((cnst57429 - cnst57423) + cnst57353) + cnst57352) - cnst57422) -
        cnst57351;
    const double cnst57439 =
        ((((cnst57434 - cnst57350) + cnst57421) - cnst57347) - cnst57346) +
        cnst57420;
    const double cnst57444 =
        ((((cnst57439 + cnst57345) + cnst57344) - cnst57419) - cnst57341) -
        cnst57340;
    const double cnst57449 =
        ((((cnst57444 + cnst57418) + cnst57339) + cnst57338) - cnst57417) +
        cnst57335;
    const double cnst57454 =
        ((((cnst57449 + cnst57334) - cnst57416) - cnst57333) - cnst57332) +
        cnst57415;
    const double cnst57459 =
        ((((cnst57454 + cnst57329) + cnst57328) - cnst57414) - cnst57327) -
        cnst57326;
    const double cnst57464 =
        ((((cnst57459 + cnst57413) + cnst57323) + cnst57322) - cnst57412) -
        cnst57321;
    const double cnst57469 =
        ((((cnst57464 - cnst57320) + cnst57411) - cnst57317) - cnst57316) +
        (cnst53647 * C3588);
    gz[322] += ((cnst57469 + cnst57315) + cnst57314) - (cnst53647 * C3630);
    const double C135965 = t[437];
    const double C218638 = t[2651];
    const double C218639 = t[718];
    const double cnst16052 = t[1812];
    const double cnst34238 = t[4000];
    const double C135947 =
        ((cnst16052 - ((cnst34238 + (C135965 * C216044)) * cnst4)) + C218638) -
        C218639;
    const double C103015 = t[1222];
    const double C114172 = t[1221];
    const double C3420 =
        (((C135947 + (yAB * C137878)) + (yAB * C125697)) + (zCD * C114172)) +
        (zCD * C103015);
    const double C133454 = t[97];
    const double C218562 = t[227];
    const double C218563 = t[1969];
    const double cnst19352 = t[5080];
    const double cnst33626 = t[3362];
    const double C133436 =
        ((cnst19352 - ((cnst33626 + (C133454 * C216044)) * cnst4)) + C218562) -
        C218563;
    const double C113840 = t[1228];
    const double C102719 =
        ((C133436 + (xAB * C137342)) + (xAB * (C137342 + (xAB * C137351)))) +
        (zCD * C113840);
    const double C102720 = t[1229];
    const double C3168 = C102719 + (zCD * C102720);
    const double cnst57493 = cnst44642 * C1908;
    const double cnst57494 = cnst44642 * C1656;
    const double cnst57495 = cnst44642 * C396;
    const double cnst57501 =
        ((((cnst54546 - cnst54388) - cnst54387) + cnst54542) + cnst54385) +
        cnst54381;
    const double cnst57502 = cnst57501 - (cnst44642 * C144);
    const double cnst57507 =
        ((((cnst57502 + cnst57359) + cnst57358) - cnst57424) + cnst57357) +
        cnst57356;
    const double cnst57512 =
        ((((cnst57507 - cnst57423) - cnst57355) - cnst57354) + cnst57495) -
        cnst57347;
    const double cnst57517 =
        ((((cnst57512 - cnst57346) + cnst57420) - cnst57345) - cnst57344) +
        cnst57419;
    const double cnst57522 =
        ((((cnst57517 + cnst57343) + cnst57342) - cnst57494) + cnst57341) +
        cnst57340;
    const double cnst57527 =
        ((((cnst57522 - cnst57418) + cnst57339) + cnst57338) - cnst57417) -
        cnst57337;
    const double cnst57532 =
        ((((cnst57527 - cnst57336) + cnst57493) + cnst57329) + cnst57328) -
        cnst57414;
    const double cnst57537 =
        ((((cnst57532 + cnst57327) + cnst57326) - cnst57413) - cnst57325) -
        cnst57324;
    const double cnst57542 =
        ((((cnst57537 + (cnst53647 * C3168)) - cnst57323) - cnst57322) +
         cnst57412) -
        cnst57321;
    gz[362] +=
        ((((cnst57542 - cnst57320) + cnst57411) + cnst57319) + cnst57318) -
        (cnst53647 * C3420);
    const double C101540 = t[1236];
    const double C112512 = t[1234];
    const double C2160 =
        ((cnst42776 + (zAB * C124240)) + (zCD * C112512)) + (zCD * C101540);
    const double C110520 = t[1239];
    const double C99770 = t[1240];
    const double C648 =
        ((cnst44490 + (zAB * C122473)) + (zCD * C110520)) + (zCD * C99770);
    const double cnst57559 =
        ((((cnst57502 - cnst57359) - cnst57358) + cnst57424) - cnst57357) -
        cnst57356;
    const double cnst57564 =
        ((((cnst57559 + cnst57423) + cnst57355) + cnst57354) - cnst57495) +
        cnst57353;
    const double cnst57569 =
        ((((cnst57564 + cnst57352) - cnst57422) + cnst57351) + cnst57350) -
        cnst57421;
    const double cnst57574 =
        ((((cnst57569 - cnst57349) - cnst57348) + (cnst53647 * C648)) +
         cnst57347) +
        cnst57346;
    const double cnst57579 =
        ((((cnst57574 - cnst57420) + cnst57345) + cnst57344) - cnst57419) -
        cnst57343;
    const double cnst57584 =
        ((((cnst57579 - cnst57342) + cnst57494) + cnst57341) + cnst57340) -
        cnst57418;
    const double cnst57589 =
        ((((cnst57584 + cnst57339) + cnst57338) - cnst57417) - cnst57337) -
        cnst57336;
    const double cnst57594 =
        ((((cnst57589 + cnst57493) - cnst57335) - cnst57334) + cnst57416) -
        cnst57333;
    gz[562] +=
        ((((cnst57594 - cnst57332) + cnst57415) + cnst57331) + cnst57330) -
        (cnst53647 * C2160);
    const double C69881 = t[1918];
    const double C3663 = (C69881 + (yCD * C69937)) + (yCD * C58750);
    const double C69809 = t[753];
    const double C3656 =
        (C69809 + (xCD * C69921)) + (xCD * (C69921 + (xCD * C69929)));
    const double cnst57606 = cnst44642 * C3621;
    const double cnst57607 = cnst44642 * C3614;
    const double cnst57608 = cnst44642 * C3579;
    const double cnst57609 = cnst44642 * C3572;
    const double cnst57610 = cnst44642 * C3411;
    const double cnst57611 = cnst44642 * C3404;
    const double cnst57612 = cnst44645 * C3369;
    const double cnst57613 = cnst44645 * C3362;
    const double cnst57614 = cnst44645 * C3327;
    const double cnst57615 = cnst44645 * C3320;
    const double cnst57616 = cnst44642 * C3159;
    const double cnst57617 = cnst44642 * C3152;
    const double cnst57618 = cnst44645 * C3117;
    const double cnst57619 = cnst44645 * C3110;
    const double cnst57620 = cnst44645 * C3075;
    const double cnst57621 = cnst44645 * C3068;
    const double cnst57622 = cnst44642 * C2151;
    const double cnst57623 = cnst44642 * C2144;
    const double cnst57624 = cnst44645 * C2109;
    const double cnst57625 = cnst44645 * C2102;
    const double cnst57626 = cnst44645 * C2067;
    const double cnst57627 = cnst44645 * C2060;
    const double cnst57628 = cnst44645 * C1899;
    const double cnst57629 = cnst44645 * C1892;
    const double cnst57630 = cnst54386 * C1857;
    const double cnst57631 = cnst54386 * C1850;
    const double cnst57632 = cnst54386 * C1815;
    const double cnst57633 = cnst54386 * C1808;
    const double cnst57634 = cnst44645 * C1647;
    const double cnst57635 = cnst44645 * C1640;
    const double cnst57636 = cnst54386 * C1605;
    const double cnst57637 = cnst54386 * C1598;
    const double cnst57638 = cnst54386 * C1563;
    const double cnst57639 = cnst54386 * C1556;
    const double cnst57640 = cnst44642 * C639;
    const double cnst57641 = cnst44642 * C632;
    const double cnst57642 = cnst44645 * C597;
    const double cnst57643 = cnst44645 * C590;
    const double cnst57644 = cnst44645 * C555;
    const double cnst57645 = cnst44645 * C548;
    const double cnst57646 = cnst44645 * C387;
    const double cnst57647 = cnst44645 * C380;
    const double cnst57648 = cnst54386 * C345;
    const double cnst57649 = cnst54386 * C338;
    const double cnst57650 = cnst54386 * C303;
    const double cnst57651 = cnst54386 * C296;
    const double cnst57656 =
        ((((cnst54616 - cnst57651) + cnst57650) - cnst57649) + cnst57648) +
        cnst57647;
    const double cnst57661 =
        ((((cnst57656 - cnst57646) + cnst57645) - cnst57644) + cnst57643) -
        cnst57642;
    const double cnst57666 =
        ((((cnst57661 - cnst57641) + cnst57640) - cnst57639) + cnst57638) -
        cnst57637;
    const double cnst57671 =
        ((((cnst57666 + cnst57636) + cnst57635) - cnst57634) - cnst57633) +
        cnst57632;
    const double cnst57676 =
        ((((cnst57671 - cnst57631) + cnst57630) + cnst57629) - cnst57628) +
        cnst57627;
    const double cnst57681 =
        ((((cnst57676 - cnst57626) + cnst57625) - cnst57624) - cnst57623) +
        cnst57622;
    const double cnst57686 =
        ((((cnst57681 + cnst57621) - cnst57620) + cnst57619) - cnst57618) -
        cnst57617;
    const double cnst57691 =
        ((((cnst57686 + cnst57616) + cnst57615) - cnst57614) + cnst57613) -
        cnst57612;
    const double cnst57696 =
        ((((cnst57691 - cnst57611) + cnst57610) - cnst57609) + cnst57608) -
        cnst57607;
    gy[314] +=
        ((cnst57696 + cnst57606) + (cnst53647 * C3656)) - (cnst53647 * C3663);
    const double C58707 = t[1921];
    const double C3628 = C58707 + (zCD * C58708);
    const double C58656 = t[754];
    const double C3586 = C58656 + (zCD * C58657);
    const double cnst57703 = cnst44642 * C3376;
    const double cnst57704 = cnst44642 * C3334;
    const double cnst57705 = cnst44642 * C3124;
    const double cnst57706 = cnst44642 * C3082;
    const double cnst57707 = cnst44642 * C2116;
    const double cnst57708 = cnst44642 * C2074;
    const double cnst57709 = cnst44645 * C1864;
    const double cnst57710 = cnst44645 * C1822;
    const double cnst57711 = cnst44645 * C1612;
    const double cnst57712 = cnst44645 * C1570;
    const double cnst57713 = cnst44642 * C604;
    const double cnst57714 = cnst44642 * C562;
    const double cnst57715 = cnst44645 * C352;
    const double cnst57716 = cnst44645 * C310;
    const double cnst57721 =
        ((((cnst54762 - cnst57651) - cnst57650) + cnst57716) + cnst57649) +
        cnst57648;
    const double cnst57726 =
        ((((cnst57721 - cnst57715) + cnst57645) + cnst57644) - cnst57714) -
        cnst57643;
    const double cnst57731 =
        ((((cnst57726 - cnst57642) + cnst57713) - cnst57639) - cnst57638) +
        cnst57712;
    const double cnst57736 =
        ((((cnst57731 + cnst57637) + cnst57636) - cnst57711) - cnst57633) -
        cnst57632;
    const double cnst57741 =
        ((((cnst57736 + cnst57710) + cnst57631) + cnst57630) - cnst57709) +
        cnst57627;
    const double cnst57746 =
        ((((cnst57741 + cnst57626) - cnst57708) - cnst57625) - cnst57624) +
        cnst57707;
    const double cnst57751 =
        ((((cnst57746 + cnst57621) + cnst57620) - cnst57706) - cnst57619) -
        cnst57618;
    const double cnst57756 =
        ((((cnst57751 + cnst57705) + cnst57615) + cnst57614) - cnst57704) -
        cnst57613;
    const double cnst57761 =
        ((((cnst57756 - cnst57612) + cnst57703) - cnst57609) - cnst57608) +
        (cnst53647 * C3586);
    gy[322] += ((cnst57761 + cnst57607) + cnst57606) - (cnst53647 * C3628);
    const double C69621 = t[1013];
    const double cnst49636 = t[906];
    const double C3418 =
        ((cnst49636 + (yAB * C81146)) + (zCD * C69621)) + (zCD * C58464);
    const double C69289 = t[1017];
    const double C80835 = t[910];
    const double C3166 =
        ((C80835 + (xAB * (C92822 + (xAB * C92831)))) + (zCD * C69289)) +
        (zCD * C58169);
    const double cnst57773 = cnst44642 * C1906;
    const double cnst57774 = cnst44642 * C1654;
    const double cnst57775 = cnst44642 * C394;
    const double cnst57781 =
        ((((cnst54759 - cnst54609) - cnst54608) + cnst54755) + cnst54607) +
        cnst54603;
    const double cnst57782 = cnst57781 - (cnst44642 * C142);
    const double cnst57787 =
        ((((cnst57782 + cnst57651) + cnst57650) - cnst57716) + cnst57649) +
        cnst57648;
    const double cnst57792 =
        ((((cnst57787 - cnst57715) - cnst57647) - cnst57646) + cnst57775) -
        cnst57639;
    const double cnst57797 =
        ((((cnst57792 - cnst57638) + cnst57712) - cnst57637) - cnst57636) +
        cnst57711;
    const double cnst57802 =
        ((((cnst57797 + cnst57635) + cnst57634) - cnst57774) + cnst57633) +
        cnst57632;
    const double cnst57807 =
        ((((cnst57802 - cnst57710) + cnst57631) + cnst57630) - cnst57709) -
        cnst57629;
    const double cnst57812 =
        ((((cnst57807 - cnst57628) + cnst57773) + cnst57621) + cnst57620) -
        cnst57706;
    const double cnst57817 =
        ((((cnst57812 + cnst57619) + cnst57618) - cnst57705) - cnst57617) -
        cnst57616;
    const double cnst57822 =
        ((((cnst57817 + (cnst53647 * C3166)) - cnst57615) - cnst57614) +
         cnst57704) -
        cnst57613;
    gy[362] +=
        ((((cnst57822 - cnst57612) + cnst57703) + cnst57611) + cnst57610) -
        (cnst53647 * C3418);
    const double C67961 = t[1021];
    const double C79688 = t[1511];
    const double C2158 =
        ((C79688 + (zAB * C79689)) + (zCD * C67961)) + (zCD * C56989);
    const double C65969 = t[1026];
    const double cnst38415 = t[2087];
    const double C646 =
        ((cnst38415 + (zAB * C77922)) + (zCD * C65969)) + (zCD * C55219);
    const double cnst57839 =
        ((((cnst57782 - cnst57651) - cnst57650) + cnst57716) - cnst57649) -
        cnst57648;
    const double cnst57844 =
        ((((cnst57839 + cnst57715) + cnst57647) + cnst57646) - cnst57775) +
        cnst57645;
    const double cnst57849 =
        ((((cnst57844 + cnst57644) - cnst57714) + cnst57643) + cnst57642) -
        cnst57713;
    const double cnst57854 =
        ((((cnst57849 - cnst57641) - cnst57640) + (cnst53647 * C646)) +
         cnst57639) +
        cnst57638;
    const double cnst57859 =
        ((((cnst57854 - cnst57712) + cnst57637) + cnst57636) - cnst57711) -
        cnst57635;
    const double cnst57864 =
        ((((cnst57859 - cnst57634) + cnst57774) + cnst57633) + cnst57632) -
        cnst57710;
    const double cnst57869 =
        ((((cnst57864 + cnst57631) + cnst57630) - cnst57709) - cnst57629) -
        cnst57628;
    const double cnst57874 =
        ((((cnst57869 + cnst57773) - cnst57627) - cnst57626) + cnst57708) -
        cnst57625;
    gy[562] +=
        ((((cnst57874 - cnst57624) + cnst57707) + cnst57623) + cnst57622) -
        (cnst53647 * C2158);
    const double C24493 = t[2102];
    const double C3661 = (C24493 + (yCD * C24549)) + (yCD * C13362);
    const double C24421 = t[496];
    const double C3654 =
        (C24421 + (xCD * C24533)) + (xCD * (C24533 + (xCD * C24541)));
    const double cnst57886 = cnst44642 * C3619;
    const double cnst57887 = cnst44642 * C3612;
    const double cnst57888 = cnst44642 * C3577;
    const double cnst57889 = cnst44642 * C3570;
    const double cnst57890 = cnst44642 * C3409;
    const double cnst57891 = cnst44642 * C3402;
    const double cnst57892 = cnst44645 * C3367;
    const double cnst57893 = cnst44645 * C3360;
    const double cnst57894 = cnst44645 * C3325;
    const double cnst57895 = cnst44645 * C3318;
    const double cnst57896 = cnst44642 * C3157;
    const double cnst57897 = cnst44642 * C3150;
    const double cnst57898 = cnst44645 * C3115;
    const double cnst57899 = cnst44645 * C3108;
    const double cnst57900 = cnst44645 * C3073;
    const double cnst57901 = cnst44645 * C3066;
    const double cnst57902 = cnst44642 * C2149;
    const double cnst57903 = cnst44642 * C2142;
    const double cnst57904 = cnst44645 * C2107;
    const double cnst57905 = cnst44645 * C2100;
    const double cnst57906 = cnst44645 * C2065;
    const double cnst57907 = cnst44645 * C2058;
    const double cnst57908 = cnst44645 * C1897;
    const double cnst57909 = cnst44645 * C1890;
    const double cnst57910 = cnst54386 * C1855;
    const double cnst57911 = cnst54386 * C1848;
    const double cnst57912 = cnst54386 * C1813;
    const double cnst57913 = cnst54386 * C1806;
    const double cnst57914 = cnst44645 * C1645;
    const double cnst57915 = cnst44645 * C1638;
    const double cnst57916 = cnst54386 * C1603;
    const double cnst57917 = cnst54386 * C1596;
    const double cnst57918 = cnst54386 * C1561;
    const double cnst57919 = cnst54386 * C1554;
    const double cnst57920 = cnst44642 * C637;
    const double cnst57921 = cnst44642 * C630;
    const double cnst57922 = cnst44645 * C595;
    const double cnst57923 = cnst44645 * C588;
    const double cnst57924 = cnst44645 * C553;
    const double cnst57925 = cnst44645 * C546;
    const double cnst57926 = cnst44645 * C385;
    const double cnst57927 = cnst44645 * C378;
    const double cnst57928 = cnst54386 * C343;
    const double cnst57929 = cnst54386 * C336;
    const double cnst57930 = cnst54386 * C301;
    const double cnst57931 = cnst54386 * C294;
    const double cnst57936 =
        ((((cnst56154 - cnst57931) + cnst57930) - cnst57929) + cnst57928) +
        cnst57927;
    const double cnst57941 =
        ((((cnst57936 - cnst57926) + cnst57925) - cnst57924) + cnst57923) -
        cnst57922;
    const double cnst57946 =
        ((((cnst57941 - cnst57921) + cnst57920) - cnst57919) + cnst57918) -
        cnst57917;
    const double cnst57951 =
        ((((cnst57946 + cnst57916) + cnst57915) - cnst57914) - cnst57913) +
        cnst57912;
    const double cnst57956 =
        ((((cnst57951 - cnst57911) + cnst57910) + cnst57909) - cnst57908) +
        cnst57907;
    const double cnst57961 =
        ((((cnst57956 - cnst57906) + cnst57905) - cnst57904) - cnst57903) +
        cnst57902;
    const double cnst57966 =
        ((((cnst57961 + cnst57901) - cnst57900) + cnst57899) - cnst57898) -
        cnst57897;
    const double cnst57971 =
        ((((cnst57966 + cnst57896) + cnst57895) - cnst57894) + cnst57893) -
        cnst57892;
    const double cnst57976 =
        ((((cnst57971 - cnst57891) + cnst57890) - cnst57889) + cnst57888) -
        cnst57887;
    gx[314] +=
        ((cnst57976 + cnst57886) + (cnst53647 * C3654)) - (cnst53647 * C3661);
    const double C13319 = t[2105];
    const double C3626 = C13319 + (zCD * C13320);
    const double C13268 = t[497];
    const double C3584 = C13268 + (zCD * C13269);
    const double cnst57983 = cnst44642 * C3374;
    const double cnst57984 = cnst44642 * C3332;
    const double cnst57985 = cnst44642 * C3122;
    const double cnst57986 = cnst44642 * C3080;
    const double cnst57987 = cnst44642 * C2114;
    const double cnst57988 = cnst44642 * C2072;
    const double cnst57989 = cnst44645 * C1862;
    const double cnst57990 = cnst44645 * C1820;
    const double cnst57991 = cnst44645 * C1610;
    const double cnst57992 = cnst44645 * C1568;
    const double cnst57993 = cnst44642 * C602;
    const double cnst57994 = cnst44642 * C560;
    const double cnst57995 = cnst44645 * C350;
    const double cnst57996 = cnst44645 * C308;
    const double cnst58001 =
        ((((cnst56300 - cnst57931) - cnst57930) + cnst57996) + cnst57929) +
        cnst57928;
    const double cnst58006 =
        ((((cnst58001 - cnst57995) + cnst57925) + cnst57924) - cnst57994) -
        cnst57923;
    const double cnst58011 =
        ((((cnst58006 - cnst57922) + cnst57993) - cnst57919) - cnst57918) +
        cnst57992;
    const double cnst58016 =
        ((((cnst58011 + cnst57917) + cnst57916) - cnst57991) - cnst57913) -
        cnst57912;
    const double cnst58021 =
        ((((cnst58016 + cnst57990) + cnst57911) + cnst57910) - cnst57989) +
        cnst57907;
    const double cnst58026 =
        ((((cnst58021 + cnst57906) - cnst57988) - cnst57905) - cnst57904) +
        cnst57987;
    const double cnst58031 =
        ((((cnst58026 + cnst57901) + cnst57900) - cnst57986) - cnst57899) -
        cnst57898;
    const double cnst58036 =
        ((((cnst58031 + cnst57985) + cnst57895) + cnst57894) - cnst57984) -
        cnst57893;
    const double cnst58041 =
        ((((cnst58036 - cnst57892) + cnst57983) - cnst57889) - cnst57888) +
        (cnst53647 * C3584);
    gx[322] += ((cnst58041 + cnst57887) + cnst57886) - (cnst53647 * C3626);
    const double C3416 =
        ((C81743 + (yAB * C35975)) + (zCD * C24233)) + (zCD * C13076);
    const double cnst49771 = t[923];
    const double cnst50114 = t[989];
    const double C3164 =
        ((cnst50114 + (xAB * (cnst49771 + (xAB * C48140)))) + (zCD * C23901)) +
        (zCD * C12781);
    const double cnst58053 = cnst44642 * C1904;
    const double cnst58054 = cnst44642 * C1652;
    const double cnst58055 = cnst44642 * C392;
    const double cnst58061 =
        ((((cnst56297 - cnst56147) - cnst56146) + cnst56293) + cnst56145) +
        cnst56141;
    const double cnst58062 = cnst58061 - (cnst44642 * C140);
    const double cnst58067 =
        ((((cnst58062 + cnst57931) + cnst57930) - cnst57996) + cnst57929) +
        cnst57928;
    const double cnst58072 =
        ((((cnst58067 - cnst57995) - cnst57927) - cnst57926) + cnst58055) -
        cnst57919;
    const double cnst58077 =
        ((((cnst58072 - cnst57918) + cnst57992) - cnst57917) - cnst57916) +
        cnst57991;
    const double cnst58082 =
        ((((cnst58077 + cnst57915) + cnst57914) - cnst58054) + cnst57913) +
        cnst57912;
    const double cnst58087 =
        ((((cnst58082 - cnst57990) + cnst57911) + cnst57910) - cnst57989) -
        cnst57909;
    const double cnst58092 =
        ((((cnst58087 - cnst57908) + cnst58053) + cnst57901) + cnst57900) -
        cnst57986;
    const double cnst58097 =
        ((((cnst58092 + cnst57899) + cnst57898) - cnst57985) - cnst57897) -
        cnst57896;
    const double cnst58102 =
        ((((cnst58097 + (cnst53647 * C3164)) - cnst57895) - cnst57894) +
         cnst57984) -
        cnst57893;
    gx[362] +=
        ((((cnst58102 - cnst57892) + cnst57983) + cnst57891) + cnst57890) -
        (cnst53647 * C3416);
    const double C2156 =
        ((cnst40483 + (zAB * C34425)) + (zCD * C22573)) + (zCD * C11601);
    const double C32564 = t[302];
    const double C644 =
        ((C32564 + (zAB * C32565)) + (zCD * C20581)) + (zCD * C9831);
    const double cnst58119 =
        ((((cnst58062 - cnst57931) - cnst57930) + cnst57996) - cnst57929) -
        cnst57928;
    const double cnst58124 =
        ((((cnst58119 + cnst57995) + cnst57927) + cnst57926) - cnst58055) +
        cnst57925;
    const double cnst58129 =
        ((((cnst58124 + cnst57924) - cnst57994) + cnst57923) + cnst57922) -
        cnst57993;
    const double cnst58134 =
        ((((cnst58129 - cnst57921) - cnst57920) + (cnst53647 * C644)) +
         cnst57919) +
        cnst57918;
    const double cnst58139 =
        ((((cnst58134 - cnst57992) + cnst57917) + cnst57916) - cnst57991) -
        cnst57915;
    const double cnst58144 =
        ((((cnst58139 - cnst57914) + cnst58054) + cnst57913) + cnst57912) -
        cnst57990;
    const double cnst58149 =
        ((((cnst58144 + cnst57911) + cnst57910) - cnst57989) - cnst57909) -
        cnst57908;
    const double cnst58154 =
        ((((cnst58149 + cnst58053) - cnst57907) - cnst57906) + cnst57988) -
        cnst57905;
    gx[562] +=
        ((((cnst58154 - cnst57904) + cnst57987) + cnst57903) + cnst57902) -
        (cnst53647 * C2156);
    const double C154393 = t[729];
    const double C218088 = t[66];
    const double cnst58170 =
        ((4 * C218126) - (((C154393 * be) + (C138469 * C216044)) * cnst4)) +
        (3 * C218088);
    const double C210589 = t[728];
    const double cnst40681 = t[56];
    const double cnst58177 =
        ((5 * C218088) - (((C210589 * be) + (C202061 * C216044)) * cnst4)) +
        cnst40681;
    const double C213687 = t[726];
    const double cnst40679 = t[51];
    const double cnst58184 =
        ((3 * cnst40681) - (((C213687 * be) + (C210611 * C216044)) * cnst4)) +
        cnst40679;
    const double C236005 = t[736];
    const double C236006 = t[735];
    const double cnst58198 =
        ((C236005 - ((C213709 * C215201) * cnst2)) - C236006) -
        ((C232361 * C235676) * cnst19);
    const double C215099 = t[723];
    const double C236338 = t[67];
    const double C213693 =
        ((7 * cnst40679) - (((C215099 * be) + (C213709 * C216044)) * cnst4)) -
        (((cnst58198 + (7 * C236338)) * p) * cnst4);
    const double cnst58205 =
        (cnst58177 - (((cnst58184 - ((C213693 * p) * cnst4)) * p) * cnst4)) * p;
    const double C138447 = t[730];
    const double C36902 = t[731];
    const double cnst58208 =
        (((cnst58170 - (cnst58205 * cnst4)) + C138447) + (zAB * C138451)) +
        C36902;
    const double cnst58283 =
        (((cnst56716 + (0.0625 * C298)) + (0.0625 * C305)) - (0.125 * C312)) +
        (0.0625 * C340);
    const double cnst58287 =
        (((cnst58283 + (0.0625 * C347)) - (0.125 * C354)) - (0.125 * C382)) -
        (0.125 * C389);
    const double cnst58291 =
        (((cnst58287 + (0.25 * C396)) - (0.125 * C550)) - (0.125 * C557)) +
        (0.25 * C564);
    const double cnst58295 =
        (((cnst58291 - (0.125 * C592)) - (0.125 * C599)) + (0.25 * C606)) +
        (0.25 * C634);
    const double cnst58299 =
        (((cnst58295 + (0.25 * C641)) - (0.5 * C648)) + (0.0625 * C1558)) +
        (0.0625 * C1565);
    const double cnst58303 =
        (((cnst58299 - (0.125 * C1572)) + (0.0625 * C1600)) +
         (0.0625 * C1607)) -
        (0.125 * C1614);
    const double cnst58307 =
        (((cnst58303 - (0.125 * C1642)) - (0.125 * C1649)) + (0.25 * C1656)) +
        (0.0625 * C1810);
    const double cnst58311 =
        (((cnst58307 + (0.0625 * C1817)) - (0.125 * C1824)) +
         (0.0625 * C1852)) +
        (0.0625 * C1859);
    const double cnst58315 =
        (((cnst58311 - (0.125 * C1866)) - (0.125 * C1894)) - (0.125 * C1901)) +
        (0.25 * C1908);
    const double cnst58319 =
        (((cnst58315 - (0.125 * C2062)) - (0.125 * C2069)) + (0.25 * C2076)) -
        (0.125 * C2104);
    const double cnst58323 =
        (((cnst58319 - (0.125 * C2111)) + (0.25 * C2118)) + (0.25 * C2146)) +
        (0.25 * C2153);
    const double cnst58327 =
        (((cnst58323 - (0.5 * C2160)) - (0.125 * C3070)) - (0.125 * C3077)) +
        (0.25 * C3084);
    const double cnst58331 =
        (((cnst58327 - (0.125 * C3112)) - (0.125 * C3119)) + (0.25 * C3126)) +
        (0.25 * C3154);
    const double cnst58335 =
        (((cnst58331 + (0.25 * C3161)) - (0.5 * C3168)) - (0.125 * C3322)) -
        (0.125 * C3329);
    const double cnst58339 =
        (((cnst58335 + (0.25 * C3336)) - (0.125 * C3364)) - (0.125 * C3371)) +
        (0.25 * C3378);
    const double cnst58343 =
        (((cnst58339 + (0.25 * C3406)) + (0.25 * C3413)) - (0.5 * C3420)) +
        (0.25 * C3574);
    const double cnst58347 =
        (((cnst58343 + (0.25 * C3581)) - (0.5 * C3588)) + (0.25 * C3616)) +
        (0.25 * C3623);
    gz[312] +=
        (((cnst58347 - (0.5 * C3630)) - (0.5 * C3658)) - (0.5 * C3665)) +
        (((cnst58208 + (zAB * C126007)) + (zCD * C114504)) + (zCD * C103310));
    const double C3670 =
        (((C42181 + cnst53952) + (zAB * C81456)) + (zCD * C69953)) +
        (zCD * C58759);
    const double cnst58428 =
        (((cnst56873 + (0.0625 * C296)) + (0.0625 * C303)) - (0.125 * C310)) +
        (0.0625 * C338);
    const double cnst58432 =
        (((cnst58428 + (0.0625 * C345)) - (0.125 * C352)) - (0.125 * C380)) -
        (0.125 * C387);
    const double cnst58436 =
        (((cnst58432 + (0.25 * C394)) - (0.125 * C548)) - (0.125 * C555)) +
        (0.25 * C562);
    const double cnst58440 =
        (((cnst58436 - (0.125 * C590)) - (0.125 * C597)) + (0.25 * C604)) +
        (0.25 * C632);
    const double cnst58444 =
        (((cnst58440 + (0.25 * C639)) - (0.5 * C646)) + (0.0625 * C1556)) +
        (0.0625 * C1563);
    const double cnst58448 =
        (((cnst58444 - (0.125 * C1570)) + (0.0625 * C1598)) +
         (0.0625 * C1605)) -
        (0.125 * C1612);
    const double cnst58452 =
        (((cnst58448 - (0.125 * C1640)) - (0.125 * C1647)) + (0.25 * C1654)) +
        (0.0625 * C1808);
    const double cnst58456 =
        (((cnst58452 + (0.0625 * C1815)) - (0.125 * C1822)) +
         (0.0625 * C1850)) +
        (0.0625 * C1857);
    const double cnst58460 =
        (((cnst58456 - (0.125 * C1864)) - (0.125 * C1892)) - (0.125 * C1899)) +
        (0.25 * C1906);
    const double cnst58464 =
        (((cnst58460 - (0.125 * C2060)) - (0.125 * C2067)) + (0.25 * C2074)) -
        (0.125 * C2102);
    const double cnst58468 =
        (((cnst58464 - (0.125 * C2109)) + (0.25 * C2116)) + (0.25 * C2144)) +
        (0.25 * C2151);
    const double cnst58472 =
        (((cnst58468 - (0.5 * C2158)) - (0.125 * C3068)) - (0.125 * C3075)) +
        (0.25 * C3082);
    const double cnst58476 =
        (((cnst58472 - (0.125 * C3110)) - (0.125 * C3117)) + (0.25 * C3124)) +
        (0.25 * C3152);
    const double cnst58480 =
        (((cnst58476 + (0.25 * C3159)) - (0.5 * C3166)) - (0.125 * C3320)) -
        (0.125 * C3327);
    const double cnst58484 =
        (((cnst58480 + (0.25 * C3334)) - (0.125 * C3362)) - (0.125 * C3369)) +
        (0.25 * C3376);
    const double cnst58488 =
        (((cnst58484 + (0.25 * C3404)) + (0.25 * C3411)) - (0.5 * C3418)) +
        (0.25 * C3572);
    const double cnst58492 =
        (((cnst58488 + (0.25 * C3579)) - (0.5 * C3586)) + (0.25 * C3614)) +
        (0.25 * C3621);
    gy[312] +=
        (((cnst58492 - (0.5 * C3628)) - (0.5 * C3656)) - (0.5 * C3663)) + C3670;
    const double C3668 =
        (((C40445 + cnst54140) + (zAB * C36285)) + (zCD * C24565)) +
        (zCD * C13371);
    const double cnst58573 =
        (((cnst57200 + (0.0625 * C294)) + (0.0625 * C301)) - (0.125 * C308)) +
        (0.0625 * C336);
    const double cnst58577 =
        (((cnst58573 + (0.0625 * C343)) - (0.125 * C350)) - (0.125 * C378)) -
        (0.125 * C385);
    const double cnst58581 =
        (((cnst58577 + (0.25 * C392)) - (0.125 * C546)) - (0.125 * C553)) +
        (0.25 * C560);
    const double cnst58585 =
        (((cnst58581 - (0.125 * C588)) - (0.125 * C595)) + (0.25 * C602)) +
        (0.25 * C630);
    const double cnst58589 =
        (((cnst58585 + (0.25 * C637)) - (0.5 * C644)) + (0.0625 * C1554)) +
        (0.0625 * C1561);
    const double cnst58593 =
        (((cnst58589 - (0.125 * C1568)) + (0.0625 * C1596)) +
         (0.0625 * C1603)) -
        (0.125 * C1610);
    const double cnst58597 =
        (((cnst58593 - (0.125 * C1638)) - (0.125 * C1645)) + (0.25 * C1652)) +
        (0.0625 * C1806);
    const double cnst58601 =
        (((cnst58597 + (0.0625 * C1813)) - (0.125 * C1820)) +
         (0.0625 * C1848)) +
        (0.0625 * C1855);
    const double cnst58605 =
        (((cnst58601 - (0.125 * C1862)) - (0.125 * C1890)) - (0.125 * C1897)) +
        (0.25 * C1904);
    const double cnst58609 =
        (((cnst58605 - (0.125 * C2058)) - (0.125 * C2065)) + (0.25 * C2072)) -
        (0.125 * C2100);
    const double cnst58613 =
        (((cnst58609 - (0.125 * C2107)) + (0.25 * C2114)) + (0.25 * C2142)) +
        (0.25 * C2149);
    const double cnst58617 =
        (((cnst58613 - (0.5 * C2156)) - (0.125 * C3066)) - (0.125 * C3073)) +
        (0.25 * C3080);
    const double cnst58621 =
        (((cnst58617 - (0.125 * C3108)) - (0.125 * C3115)) + (0.25 * C3122)) +
        (0.25 * C3150);
    const double cnst58625 =
        (((cnst58621 + (0.25 * C3157)) - (0.5 * C3164)) - (0.125 * C3318)) -
        (0.125 * C3325);
    const double cnst58629 =
        (((cnst58625 + (0.25 * C3332)) - (0.125 * C3360)) - (0.125 * C3367)) +
        (0.25 * C3374);
    const double cnst58633 =
        (((cnst58629 + (0.25 * C3402)) + (0.25 * C3409)) - (0.5 * C3416)) +
        (0.25 * C3570);
    const double cnst58637 =
        (((cnst58633 + (0.25 * C3577)) - (0.5 * C3584)) + (0.25 * C3612)) +
        (0.25 * C3619);
    gx[312] +=
        (((cnst58637 - (0.5 * C3626)) - (0.5 * C3654)) - (0.5 * C3661)) + C3668;
}
