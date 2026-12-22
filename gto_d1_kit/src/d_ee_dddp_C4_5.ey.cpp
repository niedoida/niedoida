/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2221_3_5(const double ae,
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
    const double C22702 = t[745];
    const double C22720 = t[280];
    const double zCD = t[2];
    const double C1717 = C22720 + (zCD * C22702);
    const double C28138 = t[105];
    const double C32768 = t[425];
    const double C33663 = t[350];
    const double yAB = t[13];
    const double C22674 = (C32768 + (yAB * C33663)) + (yAB * C28138);
    const double C38475 = t[117];
    const double C1696 = C38475 + (zCD * C22674);
    const double C31680 = t[1502];
    const double C33472 = t[1497];
    const double C33480 = t[1491];
    const double xAB = t[3];
    const double C22542 =
        (C31680 + (xAB * C33472)) + (xAB * (C33472 + (xAB * C33480)));
    const double C22560 = t[282];
    const double C1591 = C22560 + (zCD * C22542);
    const double C31616 = t[492];
    const double C33408 = t[289];
    const double C33416 = t[451];
    const double C22514 =
        (C31616 + (xAB * C33408)) + (xAB * (C33408 + (xAB * C33416)));
    const double C38315 = t[118];
    const double C1570 = C38315 + (zCD * C22514);
    const double C961 = t[364];
    const double cnst21400 = 0.375 * C961;
    const double C940 = t[366];
    const double cnst21401 = 0.375 * C940;
    const double C835 = t[369];
    const double cnst21402 = 0.375 * C835;
    const double C814 = t[371];
    const double cnst21403 = 0.375 * C814;
    const double C205 = t[373];
    const double cnst21404 = 0.375 * C205;
    const double C184 = t[375];
    const double cnst21405 = 0.375 * C184;
    const double C58 = t[382];
    const double C79 = t[379];
    const double cnst21408 = (0.375 * C79) - (0.375 * C58);
    const double cnst21413 =
        ((((cnst21408 + cnst21405) - cnst21404) - cnst21403) + cnst21402) +
        cnst21401;
    const double cnst21417 =
        (((cnst21413 - cnst21400) + (0.75 * C1570)) - (0.75 * C1591)) -
        (0.75 * C1696);
    gy[224] += cnst21417 + (0.75 * C1717);
    const double C27501 = t[1860];
    const double C27502 = t[1349];
    const double zAB = t[4];
    const double C21902 = C27501 + (zAB * C27502);
    const double C21920 = t[284];
    const double C1087 = C21920 + (zCD * C21902);
    const double C27465 = t[1863];
    const double C27466 = t[1352];
    const double C21874 = C27465 + (zAB * C27466);
    const double C37675 = t[119];
    const double C1066 = C37675 + (zCD * C21874);
    const double C26685 = t[2085];
    const double C26686 = t[1357];
    const double C20942 = C26685 + (zAB * C26686);
    const double C20960 = t[286];
    const double C331 = C20960 + (zCD * C20942);
    const double C26649 = t[2088];
    const double C26650 = t[1363];
    const double C20914 = C26649 + (zAB * C26650);
    const double C36715 = t[121];
    const double C310 = C36715 + (zCD * C20914);
    const double cnst21434 =
        ((((cnst21408 - cnst21405) + cnst21404) + (0.75 * C310)) -
         (0.75 * C331)) +
        cnst21403;
    gy[344] +=
        ((((cnst21434 - cnst21402) + cnst21401) - cnst21400) - (0.75 * C1066)) +
        (0.75 * C1087);
    const double C23341 = t[8];
    const double C23342 = t[77];
    const double xCD = t[10];
    const double C2207 = C23341 + (xCD * C23342);
    const double C23314 = t[78];
    const double C7492 = t[1303];
    const double cnst18673 = t[329];
    const double C2186 = (C7492 + cnst18673) + (xCD * C23314);
    const double C1451 = t[545];
    const double cnst21443 = 0.75 * C1451;
    const double C1430 = t[546];
    const double cnst21444 = 0.75 * C1430;
    const double C695 = t[547];
    const double cnst21445 = 0.75 * C695;
    const double C674 = t[548];
    const double cnst21446 = 0.75 * C674;
    gy[177] +=
        ((((cnst21445 - cnst21446) - cnst21444) + cnst21443) + (1.5 * C2186)) -
        (1.5 * C2207);
    const double C22409 = t[1946];
    const double C22410 = t[202];
    const double C1472 = C22409 + (xCD * C22410);
    const double C21450 = t[204];
    const double C5484 = t[1939];
    const double C716 = C5484 + (xCD * C21450);
    gy[321] +=
        ((((1.5 * C716) - (cnst21445 + cnst21446)) + cnst21444) + cnst21443) -
        (1.5 * C1472);
    const double C25741 = t[14];
    const double C25742 = t[79];
    const double C4097 = C25741 + (xCD * C25742);
    const double C25714 = t[80];
    const double C9982 = t[1305];
    const double cnst18708 = t[334];
    const double C4076 = (C9982 + cnst18708) + (xCD * C25714);
    const double C3971 = t[560];
    const double cnst21463 = 0.75 * C3971;
    const double C3950 = t[562];
    const double cnst21464 = 0.75 * C3950;
    const double C3845 = t[563];
    const double cnst21465 = 0.75 * C3845;
    const double C3824 = t[564];
    const double cnst21466 = 0.75 * C3824;
    gy[117] +=
        ((((cnst21465 - cnst21466) - cnst21464) + cnst21463) + (1.5 * C4076)) -
        (1.5 * C4097);
    const double C25609 = t[1950];
    const double C25610 = t[206];
    const double C3992 = C25609 + (xCD * C25610);
    const double C25450 = t[207];
    const double C9634 = t[1948];
    const double C3866 = C9634 + (xCD * C25450);
    gy[141] +=
        ((((1.5 * C3866) - (cnst21465 + cnst21466)) + cnst21464) + cnst21463) -
        (1.5 * C3992);
    const double C39133 = t[612];
    const double C39134 = t[181];
    const double C2209 = C39133 + (xCD * C39134);
    const double C39106 = t[183];
    const double C7519 = t[1299];
    const double cnst18794 = t[345];
    const double C2188 = (C7519 + cnst18794) + (xCD * C39106);
    const double C1453 = t[572];
    const double cnst21483 = 0.75 * C1453;
    const double C1432 = t[573];
    const double cnst21484 = 0.75 * C1432;
    const double C697 = t[575];
    const double cnst21485 = 0.75 * C697;
    const double C676 = t[576];
    const double cnst21486 = 0.75 * C676;
    gz[177] +=
        ((((cnst21485 - cnst21486) - cnst21484) + cnst21483) + (1.5 * C2188)) -
        (1.5 * C2209);
    const double C38201 = t[1070];
    const double C38202 = t[185];
    const double C1474 = C38201 + (xCD * C38202);
    const double C37241 = t[1068];
    const double C37242 = t[188];
    const double C718 = C37241 + (xCD * C37242);
    gz[321] +=
        ((((1.5 * C718) - (cnst21485 + cnst21486)) + cnst21484) + cnst21483) -
        (1.5 * C1474);
    const double C41533 = t[617];
    const double C41534 = t[190];
    const double C4099 = C41533 + (xCD * C41534);
    const double C10009 = t[1300];
    const double C41506 = t[191];
    const double cnst18819 = t[351];
    const double C4078 = (C10009 + cnst18819) + (xCD * C41506);
    const double C3973 = t[582];
    const double cnst21503 = 0.75 * C3973;
    const double C3952 = t[583];
    const double cnst21504 = 0.75 * C3952;
    const double C3847 = t[584];
    const double cnst21505 = 0.75 * C3847;
    const double C3826 = t[586];
    const double cnst21506 = 0.75 * C3826;
    gz[117] +=
        ((((cnst21505 - cnst21506) - cnst21504) + cnst21503) + (1.5 * C4078)) -
        (1.5 * C4099);
    const double C41401 = t[1080];
    const double C41402 = t[192];
    const double C3994 = C41401 + (xCD * C41402);
    const double C41241 = t[1075];
    const double C41242 = t[193];
    const double C3868 = C41241 + (xCD * C41242);
    gz[141] +=
        ((((1.5 * C3868) - (cnst21505 + cnst21506)) + cnst21504) + cnst21503) -
        (1.5 * C3994);
    const double C38813 = t[776];
    const double C7106 = t[635];
    const double C1967 = C38813 + (zCD * C7106);
    const double C7077 = t[639];
    const double C7095 = t[593];
    const double C1946 = C7095 + (zCD * C7077);
    const double C1211 = t[587];
    const double cnst21523 = 0.75 * C1211;
    const double C1190 = t[588];
    const double cnst21524 = 0.75 * C1190;
    const double C455 = t[589];
    const double cnst21525 = 0.75 * C455;
    const double C434 = t[590];
    const double cnst21526 = 0.75 * C434;
    gx[164] +=
        ((((cnst21525 - cnst21526) - cnst21524) + cnst21523) + (1.5 * C1946)) -
        (1.5 * C1967);
    const double C6139 = t[642];
    const double C6191 = t[81];
    const double cnst10772 = t[88];
    const double C1232 = (C6191 + cnst10772) + (zCD * C6139);
    const double C5143 = t[645];
    const double C5195 = t[96];
    const double cnst10853 = t[109];
    const double C476 = (C5195 + cnst10853) + (zCD * C5143);
    gx[308] +=
        ((((1.5 * C476) - (cnst21525 + cnst21526)) + cnst21524) + cnst21523) -
        (1.5 * C1232);
    const double C37854 = t[1612];
    const double C6128 = t[2109];
    const double C1201 = C6128 + (xCD * C37854);
    const double C37826 = t[1618];
    const double cnst19924 = t[447];
    const double C1180 = (C6191 + cnst19924) + (xCD * C37826);
    const double C36894 = t[1621];
    const double C5132 = t[2113];
    const double C445 = C5132 + (xCD * C36894);
    const double C36866 = t[1625];
    const double cnst19933 = t[448];
    const double C424 = (C5195 + cnst19933) + (xCD * C36866);
    const double cnst14139 = t[1330];
    gz[312] +=
        (((cnst14139 * C424) - (cnst14139 * C445)) - (cnst14139 * C1180)) +
        (cnst14139 * C1201);
    const double C39613 = t[780];
    const double C7936 = t[651];
    const double C2597 = C39613 + (zCD * C7936);
    const double C7907 = t[653];
    const double C7925 = t[600];
    const double C2576 = C7925 + (zCD * C7907);
    const double C2471 = t[596];
    const double cnst21553 = 0.75 * C2471;
    const double C2450 = t[597];
    const double cnst21554 = 0.75 * C2450;
    const double C2345 = t[598];
    const double cnst21555 = 0.75 * C2345;
    const double C2324 = t[599];
    const double cnst21556 = 0.75 * C2324;
    gx[44] +=
        ((((cnst21555 - cnst21556) - cnst21554) + cnst21553) + (1.5 * C2576)) -
        (1.5 * C2597);
    const double C7799 = t[655];
    const double C7851 = t[110];
    const double cnst10859 = t[112];
    const double C2492 = (C7851 + cnst10859) + (zCD * C7799);
    const double C7633 = t[657];
    const double C7685 = t[113];
    const double cnst10871 = t[115];
    const double C2366 = (C7685 + cnst10871) + (zCD * C7633);
    gx[68] +=
        ((((1.5 * C2366) - (cnst21555 + cnst21556)) + cnst21554) + cnst21553) -
        (1.5 * C2492);
    const double C39454 = t[1634];
    const double C7788 = t[2115];
    const double C2461 = C7788 + (xCD * C39454);
    const double C39426 = t[1639];
    const double cnst19937 = t[449];
    const double C2440 = (C7851 + cnst19937) + (xCD * C39426);
    const double C39294 = t[1641];
    const double C7622 = t[2117];
    const double C2335 = C7622 + (xCD * C39294);
    const double C39266 = t[1643];
    const double cnst19943 = t[450];
    const double C2314 = (C7685 + cnst19943) + (xCD * C39266);
    gz[72] +=
        (((cnst14139 * C2314) - (cnst14139 * C2335)) - (cnst14139 * C2440)) +
        (cnst14139 * C2461);
    const double C7272 = t[664];
    const double C7326 = t[1134];
    const double cnst13777 = t[1142];
    const double yCD = t[11];
    const double C2086 = (C7326 + cnst13777) + (yCD * C7272);
    const double C7243 = t[666];
    const double C7252 = t[606];
    const double C2065 = C7252 + (yCD * C7243);
    const double C1330 = t[602];
    const double cnst21583 = 0.75 * C1330;
    const double C1309 = t[603];
    const double cnst21584 = 0.75 * C1309;
    const double C574 = t[604];
    const double cnst21585 = 0.75 * C574;
    const double C553 = t[605];
    const double cnst21586 = 0.75 * C553;
    gx[208] +=
        ((((cnst21585 - cnst21586) - cnst21584) + cnst21583) + (1.5 * C2065)) -
        (1.5 * C2086);
    const double C22249 = t[2076];
    const double C6305 = t[668];
    const double C1351 = C22249 + (yCD * C6305);
    const double C5309 = t[671];
    const double C5318 = t[2079];
    const double C595 = C5318 + (yCD * C5309);
    gx[352] +=
        ((((1.5 * C595) - (cnst21585 + cnst21586)) + cnst21584) + cnst21583) -
        (1.5 * C1351);
    const double C22221 = t[250];
    const double C22222 = t[1350];
    const double C1325 = C22221 + (xCD * C22222);
    const double C22194 = t[1353];
    const double C6330 = t[246];
    const double cnst19947 = t[452];
    const double C1304 = (C6330 + cnst19947) + (xCD * C22194);
    const double C21261 = t[240];
    const double C21262 = t[1359];
    const double C569 = C21261 + (xCD * C21262);
    const double C21234 = t[1364];
    const double C5334 = t[229];
    const double cnst19955 = t[453];
    const double C548 = (C5334 + cnst19955) + (xCD * C21234);
    gy[357] +=
        (((cnst14139 * C548) - (cnst14139 * C569)) - (cnst14139 * C1304)) +
        (cnst14139 * C1325);
    const double C8932 = t[677];
    const double C8986 = t[1157];
    const double cnst13796 = t[1159];
    const double C3346 = (C8986 + cnst13796) + (yCD * C8932);
    const double C8903 = t[679];
    const double C8912 = t[614];
    const double C3325 = C8912 + (yCD * C8903);
    const double C3220 = t[609];
    const double cnst21613 = 0.75 * C3220;
    const double C3199 = t[610];
    const double cnst21614 = 0.75 * C3199;
    const double C3094 = t[611];
    const double cnst21615 = 0.75 * C3094;
    const double C3073 = t[613];
    const double cnst21616 = 0.75 * C3073;
    gx[268] +=
        ((((cnst21615 - cnst21616) - cnst21614) + cnst21613) + (1.5 * C3325)) -
        (1.5 * C3346);
    const double C24649 = t[2081];
    const double C8795 = t[681];
    const double C3241 = C24649 + (yCD * C8795);
    const double C8629 = t[683];
    const double C8638 = t[2083];
    const double C3115 = C8638 + (yCD * C8629);
    gx[292] +=
        ((((1.5 * C3115) - (cnst21615 + cnst21616)) + cnst21614) + cnst21613) -
        (1.5 * C3241);
    const double C24621 = t[259];
    const double C24622 = t[1373];
    const double C3215 = C24621 + (xCD * C24622);
    const double C24594 = t[1376];
    const double C8820 = t[258];
    const double cnst19959 = t[454];
    const double C3194 = (C8820 + cnst19959) + (xCD * C24594);
    const double C24461 = t[255];
    const double C24462 = t[1378];
    const double C3089 = C24461 + (xCD * C24462);
    const double C24434 = t[1380];
    const double C8654 = t[253];
    const double cnst19965 = t[455];
    const double C3068 = (C8654 + cnst19965) + (xCD * C24434);
    gy[297] +=
        (((cnst14139 * C3068) - (cnst14139 * C3089)) - (cnst14139 * C3194)) +
        (cnst14139 * C3215);
    const double C7438 = t[531];
    const double cnst15928 = t[20];
    const double C2205 = (xCD * C7438) + cnst15928;
    const double C18113 = t[324];
    const double C57519 = t[479];
    const double C88834 = t[28];
    const double C88926 = t[489];
    const double cnst12021 = t[567];
    const double cnst4 = t[9];
    const double C18097 =
        ((C57519 * cnst4) - ((cnst12021 + (C18113 * C88834)) * cnst4)) - C88926;
    const double C17624 = t[1194];
    const double C56807 = t[1190];
    const double C88925 = t[497];
    const double cnst12003 = t[557];
    const double C17608 =
        ((C56807 * cnst4) - ((cnst12003 + (C17624 * C88834)) * cnst4)) - C88925;
    const double C12481 = C18097 + (zAB * C17608);
    const double C17856 = t[233];
    const double C18616 = t[2136];
    const double C58464 = t[2134];
    const double C88933 = t[517];
    const double cnst12051 = t[578];
    const double C12880 =
        (((C58464 * cnst4) - ((cnst12051 + (C18616 * C88834)) * cnst4)) -
         C88933) +
        (zAB * C17856);
    const double C7405 = t[15];
    const double C7409 = t[534];
    const double C2184 = ((C12880 + (yAB * C12481)) + C7405) + (xCD * C7409);
    const double C1449 = t[616];
    const double cnst21662 = 0.75 * C1449;
    const double C1428 = t[621];
    const double cnst21663 = 0.75 * C1428;
    const double C693 = t[622];
    const double cnst21664 = 0.75 * C693;
    const double C672 = t[627];
    const double cnst21665 = 0.75 * C672;
    gx[177] +=
        ((((cnst21664 - cnst21665) - cnst21663) + cnst21662) + (1.5 * C2184)) -
        (1.5 * C2205);
    const double C6471 = t[539];
    const double cnst14001 = t[1273];
    const double C1470 = (xCD * C6471) + cnst14001;
    const double C5475 = t[543];
    const double cnst13989 = t[1261];
    const double C714 = (xCD * C5475) + cnst13989;
    gx[321] +=
        ((((1.5 * C714) - (cnst21664 + cnst21665)) + cnst21663) + cnst21662) -
        (1.5 * C1470);
    const double C9928 = t[549];
    const double cnst15934 = t[22];
    const double C4095 = (xCD * C9928) + cnst15934;
    const double C14816 = t[234];
    const double C9895 = t[17];
    const double C9899 = t[551];
    const double C4074 = ((C12880 + (zAB * C14816)) + C9895) + (xCD * C9899);
    const double C3969 = t[628];
    const double cnst21684 = 0.75 * C3969;
    const double C3948 = t[629];
    const double cnst21685 = 0.75 * C3948;
    const double C3843 = t[630];
    const double cnst21686 = 0.75 * C3843;
    const double C3822 = t[631];
    const double cnst21687 = 0.75 * C3822;
    gx[117] +=
        ((((cnst21686 - cnst21687) - cnst21685) + cnst21684) + (1.5 * C4074)) -
        (1.5 * C4095);
    const double C9791 = t[553];
    const double cnst14014 = t[1282];
    const double C3990 = (xCD * C9791) + cnst14014;
    const double C9625 = t[556];
    const double cnst14007 = t[1278];
    const double C3864 = (xCD * C9625) + cnst14007;
    gx[141] +=
        ((((1.5 * C3864) - (cnst21686 + cnst21687)) + cnst21685) + cnst21684) -
        (1.5 * C3990);
    const double C43966 = t[142];
    const double C48624 = t[1371];
    const double C49515 = t[1356];
    const double C38494 = (C48624 + (yAB * C49515)) + (yAB * C43966);
    const double cnst18561 = t[307];
    const double C1719 = (zCD * C38494) + cnst18561;
    const double C43930 = t[145];
    const double C48560 = t[377];
    const double C49455 = t[766];
    const double C38466 = (C48560 + (yAB * C49455)) + (yAB * C43930);
    const double cnst16934 = t[135];
    const double C1698 = cnst16934 + (zCD * C38466);
    const double C47472 = t[481];
    const double C49264 = t[1006];
    const double C49272 = t[2151];
    const double C38334 =
        (C47472 + (xAB * C49264)) + (xAB * (C49264 + (xAB * C49272)));
    const double cnst16788 = t[95];
    const double C1593 = cnst16788 + (zCD * C38334);
    const double C47408 = t[1439];
    const double C49200 = t[1424];
    const double C49208 = t[2165];
    const double C38306 =
        (C47408 + (xAB * C49200)) + (xAB * (C49200 + (xAB * C49208)));
    const double cnst18588 = t[310];
    const double C1572 = (zCD * C38306) + cnst18588;
    const double C963 = t[472];
    const double cnst21718 = 0.375 * C963;
    const double C942 = t[474];
    const double cnst21719 = 0.375 * C942;
    const double C837 = t[476];
    const double cnst21720 = 0.375 * C837;
    const double C816 = t[478];
    const double cnst21721 = 0.375 * C816;
    const double C207 = t[482];
    const double cnst21722 = 0.375 * C207;
    const double C186 = t[484];
    const double cnst21723 = 0.375 * C186;
    const double C60 = t[491];
    const double C81 = t[486];
    const double cnst21726 = (0.375 * C81) - (0.375 * C60);
    const double cnst21731 =
        ((((cnst21726 + cnst21723) - cnst21722) - cnst21721) + cnst21720) +
        cnst21719;
    const double cnst21735 =
        (((cnst21731 - cnst21718) + (0.75 * C1572)) - (0.75 * C1593)) -
        (0.75 * C1698);
    gz[224] += cnst21735 + (0.75 * C1719);
    const double C43293 = t[916];
    const double C43294 = t[1809];
    const double C37694 = C43293 + (zAB * C43294);
    const double cnst18574 = t[308];
    const double C1089 = (zCD * C37694) + cnst18574;
    const double C43257 = t[914];
    const double C43258 = t[1814];
    const double C37666 = C43257 + (zAB * C43258);
    const double cnst16957 = t[140];
    const double C1068 = cnst16957 + (zCD * C37666);
    const double C42477 = t[856];
    const double C42478 = t[1819];
    const double C36734 = C42477 + (zAB * C42478);
    const double cnst17795 = t[239];
    const double C333 = cnst17795 + (zCD * C36734);
    const double C42441 = t[859];
    const double C42442 = t[1828];
    const double C36706 = C42441 + (zAB * C42442);
    const double cnst18602 = t[312];
    const double C312 = (zCD * C36706) + cnst18602;
    const double cnst21752 =
        ((((cnst21726 - cnst21723) + cnst21722) + (0.75 * C312)) -
         (0.75 * C333)) +
        cnst21721;
    gz[344] +=
        ((((cnst21752 - cnst21720) + cnst21719) - cnst21718) - (0.75 * C1068)) +
        (0.75 * C1089);
    const double C28183 = t[263];
    const double C32848 = t[623];
    const double C33738 = t[205];
    const double C6770 = t[167];
    const double C1710 =
        (((C32848 + (yAB * C33738)) + (yAB * C28183)) + C6770) + (yCD * C22702);
    const double cnst17090 = t[168];
    const double C1689 = cnst17090 + (yCD * C22674);
    const double C31696 = t[740];
    const double C33488 = t[195];
    const double C33496 = t[208];
    const double C6604 = t[94];
    const double cnst21768 =
        ((C31696 + (xAB * C33488)) + (xAB * (C33488 + (xAB * C33496)))) + C6604;
    const double C1584 = cnst21768 + (yCD * C22542);
    const double cnst18611 = t[313];
    const double C1563 = (yCD * C22514) + cnst18611;
    const double C954 = t[505];
    const double cnst21772 = 0.375 * C954;
    const double C933 = t[506];
    const double cnst21773 = 0.375 * C933;
    const double C828 = t[507];
    const double cnst21774 = 0.375 * C828;
    const double C807 = t[508];
    const double cnst21775 = 0.375 * C807;
    const double C198 = t[509];
    const double cnst21776 = 0.375 * C198;
    const double C177 = t[510];
    const double cnst21777 = 0.375 * C177;
    const double C51 = t[511];
    const double C72 = t[513];
    const double cnst21780 = (0.375 * C72) - (0.375 * C51);
    const double cnst21785 =
        ((((cnst21780 + cnst21777) - cnst21776) - cnst21775) + cnst21774) +
        cnst21773;
    const double cnst21789 =
        (((cnst21785 - cnst21772) + (0.75 * C1563)) - (0.75 * C1584)) -
        (0.75 * C1689);
    gy[223] += cnst21789 + (0.75 * C1710);
    const double C27510 = t[625];
    const double C27511 = t[1884];
    const double C5940 = t[171];
    const double C1080 = ((C27510 + (zAB * C27511)) + C5940) + (yCD * C21902);
    const double cnst17112 = t[172];
    const double C1059 = cnst17112 + (yCD * C21874);
    const double C26694 = t[747];
    const double C26695 = t[1];
    const double C4944 = t[238];
    const double C324 = ((C26694 + (zAB * C26695)) + C4944) + (yCD * C20942);
    const double cnst18624 = t[314];
    const double C303 = (yCD * C20914) + cnst18624;
    const double cnst21806 =
        ((((cnst21780 - cnst21777) + cnst21776) + (0.75 * C303)) -
         (0.75 * C324)) +
        cnst21775;
    gy[343] +=
        ((((cnst21806 - cnst21774) + cnst21773) - cnst21772) - (0.75 * C1059)) +
        (0.75 * C1080);
    const double C6881 = t[174];
    const double cnst18259 = t[281];
    const double C1712 = (C6881 + cnst18259) + (yCD * C38494);
    const double C1691 = C38475 + (yCD * C38466);
    const double C6715 = t[177];
    const double cnst18265 = t[283];
    const double C1586 = (C6715 + cnst18265) + (yCD * C38334);
    const double C1565 = C38315 + (yCD * C38306);
    const double C956 = t[516];
    const double cnst21819 = 0.375 * C956;
    const double C935 = t[518];
    const double cnst21820 = 0.375 * C935;
    const double C830 = t[519];
    const double cnst21821 = 0.375 * C830;
    const double C809 = t[520];
    const double cnst21822 = 0.375 * C809;
    const double C200 = t[521];
    const double cnst21823 = 0.375 * C200;
    const double C179 = t[522];
    const double cnst21824 = 0.375 * C179;
    const double C53 = t[523];
    const double C74 = t[525];
    const double cnst21827 = (0.375 * C74) - (0.375 * C53);
    const double cnst21832 =
        ((((cnst21827 + cnst21824) - cnst21823) - cnst21822) + cnst21821) +
        cnst21820;
    const double cnst21836 =
        (((cnst21832 - cnst21819) + (0.75 * C1565)) - (0.75 * C1586)) -
        (0.75 * C1691);
    gz[223] += cnst21836 + (0.75 * C1712);
    const double C6051 = t[215];
    const double cnst18277 = t[285];
    const double C1082 = (C6051 + cnst18277) + (yCD * C37694);
    const double C1061 = C37675 + (yCD * C37666);
    const double C5055 = t[218];
    const double cnst18281 = t[287];
    const double C326 = (C5055 + cnst18281) + (yCD * C36734);
    const double C305 = C36715 + (yCD * C36706);
    const double cnst21849 =
        ((((cnst21827 - cnst21824) + cnst21823) + (0.75 * C305)) -
         (0.75 * C326)) +
        cnst21822;
    gz[343] +=
        ((((cnst21849 - cnst21821) + cnst21820) - cnst21819) - (0.75 * C1061)) +
        (0.75 * C1082);
    const double C17752 = t[670];
    const double C18241 = t[541];
    const double C12562 = C18241 + (zAB * C17752);
    const double C17991 = t[726];
    const double C18680 = t[554];
    const double C12952 = C18680 + (zAB * C17991);
    const double C7467 = C12952 + (yAB * C12562);
    const double C1435 = t[318];
    const double C679 = t[322];
    const double C700 = t[320];
    const double C721 = t[544];
    const double cnst19225 = t[387];
    const double cnst19229 = t[388];
    const double cnst21869 =
        (((cnst19229 * C679) + (cnst19229 * C700)) - (cnst19225 * C721)) +
        (cnst19229 * C1435);
    const double C1456 = t[316];
    const double C1477 = t[540];
    const double C2191 = t[535];
    const double cnst21872 =
        ((cnst21869 + (cnst19229 * C1456)) - (cnst19225 * C1477)) -
        (cnst19225 * C2191);
    const double C2212 = t[532];
    const double C23369 = t[633];
    const double cnst0 = t[0];
    gx[172] +=
        (cnst21872 - (cnst19225 * C2212)) + (cnst0 * (C23369 + (yCD * C7467)));
    const double C14888 = t[1254];
    const double C9957 = C12952 + (zAB * C14888);
    const double C3829 = t[333];
    const double C3850 = t[332];
    const double C3871 = t[559];
    const double C3955 = t[331];
    const double cnst21887 =
        (((cnst19229 * C3829) + (cnst19229 * C3850)) - (cnst19225 * C3871)) +
        (cnst19229 * C3955);
    const double C3976 = t[330];
    const double C3997 = t[555];
    const double C4081 = t[552];
    const double cnst21890 =
        ((cnst21887 + (cnst19229 * C3976)) - (cnst19225 * C3997)) -
        (cnst19225 * C4081);
    const double C25769 = t[637];
    const double C4102 = t[550];
    gx[112] +=
        (cnst21890 - (cnst19225 * C4102)) + (cnst0 * (C25769 + (yCD * C9957)));
    const double C1442 = t[336];
    const double C686 = t[338];
    const double C707 = t[337];
    const double C728 = t[571];
    const double cnst21904 =
        (((cnst19229 * C686) + (cnst19229 * C707)) - (cnst19225 * C728)) +
        (cnst19229 * C1442);
    const double C1463 = t[335];
    const double C1484 = t[568];
    const double C2198 = t[566];
    const double cnst21907 =
        ((cnst21904 + (cnst19229 * C1463)) - (cnst19225 * C1484)) -
        (cnst19225 * C2198);
    const double C2219 = t[565];
    const double cnst15684 = t[1857];
    gx[173] += (cnst21907 - (cnst19225 * C2219)) +
               (cnst0 * ((C7519 + cnst15684) + (zCD * C7467)));
    const double C3836 = t[349];
    const double C3857 = t[348];
    const double C3878 = t[581];
    const double C3962 = t[347];
    const double cnst21921 =
        (((cnst19229 * C3836) + (cnst19229 * C3857)) - (cnst19225 * C3878)) +
        (cnst19229 * C3962);
    const double C3983 = t[346];
    const double C4004 = t[580];
    const double C4088 = t[579];
    const double cnst21924 =
        ((cnst21921 + (cnst19229 * C3983)) - (cnst19225 * C4004)) -
        (cnst19225 * C4088);
    const double C4109 = t[577];
    const double cnst15691 = t[1859];
    gx[113] += (cnst21924 - (cnst19225 * C4109)) +
               (cnst0 * ((C10009 + cnst15691) + (zCD * C9957)));
    const double C23021 = t[1734];
    const double C23022 = t[102];
    const double C1955 = C23021 + (xCD * C23022);
    const double C22994 = t[106];
    const double C7160 = t[1386];
    const double cnst19887 = t[440];
    const double C1934 = (C7160 + cnst19887) + (xCD * C22994);
    const double C1199 = t[647];
    const double cnst21930 = 0.75 * C1199;
    const double C1178 = t[648];
    const double cnst21931 = 0.75 * C1178;
    const double C443 = t[649];
    const double cnst21932 = 0.75 * C443;
    const double C422 = t[650];
    const double cnst21933 = 0.75 * C422;
    gy[162] +=
        ((((cnst21932 - cnst21933) - cnst21931) + cnst21930) + (1.5 * C1934)) -
        (1.5 * C1955);
    const double C22089 = t[2019];
    const double C22090 = t[196];
    const double C1220 = C22089 + (xCD * C22090);
    const double C21130 = t[198];
    const double C5152 = t[2027];
    const double C464 = C5152 + (xCD * C21130);
    gy[306] +=
        ((((1.5 * C464) - (cnst21932 + cnst21933)) + cnst21931) + cnst21930) -
        (1.5 * C1220);
    const double C23821 = t[1736];
    const double C23822 = t[107];
    const double C2585 = C23821 + (xCD * C23822);
    const double C23794 = t[116];
    const double C7990 = t[1387];
    const double cnst19912 = t[446];
    const double C2564 = (C7990 + cnst19912) + (xCD * C23794);
    const double C2459 = t[659];
    const double cnst21950 = 0.75 * C2459;
    const double C2438 = t[660];
    const double cnst21951 = 0.75 * C2438;
    const double C2333 = t[662];
    const double cnst21952 = 0.75 * C2333;
    const double C2312 = t[663];
    const double cnst21953 = 0.75 * C2312;
    gy[42] +=
        ((((cnst21952 - cnst21953) - cnst21951) + cnst21950) + (1.5 * C2564)) -
        (1.5 * C2585);
    const double C23689 = t[2029];
    const double C23690 = t[199];
    const double C2480 = C23689 + (xCD * C23690);
    const double C23530 = t[200];
    const double C7642 = t[2031];
    const double C2354 = C7642 + (xCD * C23530);
    gy[66] +=
        ((((1.5 * C2354) - (cnst21952 + cnst21953)) + cnst21951) + cnst21950) -
        (1.5 * C2480);
    const double C38973 = t[714];
    const double C38974 = t[272];
    const double C2083 = C38973 + (xCD * C38974);
    const double C38946 = t[273];
    const double C7353 = t[1388];
    const double cnst20018 = t[462];
    const double C2062 = (C7353 + cnst20018) + (xCD * C38946);
    const double C1327 = t[673];
    const double cnst21970 = 0.75 * C1327;
    const double C1306 = t[674];
    const double cnst21971 = 0.75 * C1306;
    const double C571 = t[675];
    const double cnst21972 = 0.75 * C571;
    const double C550 = t[676];
    const double cnst21973 = 0.75 * C550;
    gz[207] +=
        ((((cnst21972 - cnst21973) - cnst21971) + cnst21970) + (1.5 * C2062)) -
        (1.5 * C2083);
    const double C38041 = t[1024];
    const double C38042 = t[274];
    const double C1348 = C38041 + (xCD * C38042);
    const double C37081 = t[1030];
    const double C37082 = t[275];
    const double C592 = C37081 + (xCD * C37082);
    gz[351] +=
        ((((1.5 * C592) - (cnst21972 + cnst21973)) + cnst21971) + cnst21970) -
        (1.5 * C1348);
    const double C40573 = t[717];
    const double C40574 = t[276];
    const double C3343 = C40573 + (xCD * C40574);
    const double C40546 = t[277];
    const double C9013 = t[1389];
    const double cnst20043 = t[467];
    const double C3322 = (C9013 + cnst20043) + (xCD * C40546);
    const double C3217 = t[685];
    const double cnst21990 = 0.75 * C3217;
    const double C3196 = t[686];
    const double cnst21991 = 0.75 * C3196;
    const double C3091 = t[687];
    const double cnst21992 = 0.75 * C3091;
    const double C3070 = t[688];
    const double cnst21993 = 0.75 * C3070;
    gz[267] +=
        ((((cnst21992 - cnst21993) - cnst21991) + cnst21990) + (1.5 * C3322)) -
        (1.5 * C3343);
    const double C40441 = t[1033];
    const double C40442 = t[278];
    const double C3238 = C40441 + (xCD * C40442);
    const double C40281 = t[1038];
    const double C40282 = t[279];
    const double C3112 = C40281 + (xCD * C40282);
    gz[291] +=
        ((((1.5 * C3112) - (cnst21992 + cnst21993)) + cnst21991) + cnst21990) -
        (1.5 * C3238);
    const double C12355 = t[439];
    const double C16992 = t[1235];
    const double C17886 = t[1221];
    const double C6754 = (C16992 + (yAB * C17886)) + (yAB * C12355);
    const double C6828 = t[241];
    const double cnst22009 = C6754 + C6828;
    const double C6831 = t[166];
    const double C1743 = cnst22009 + (xCD * C6831);
    const double C15840 = t[304];
    const double C17632 = t[65];
    const double C17640 = t[323];
    const double C6588 =
        (C15840 + (xAB * C17632)) + (xAB * (C17632 + (xAB * C17640)));
    const double C6662 = t[242];
    const double cnst22015 = C6588 + C6662;
    const double C6665 = t[169];
    const double C1617 = cnst22015 + (xCD * C6665);
    const double C987 = t[693];
    const double cnst22017 = 0.75 * C987;
    const double C861 = t[696];
    const double cnst22018 = 0.75 * C861;
    const double C231 = t[699];
    const double cnst22019 = 0.75 * C231;
    const double C105 = t[708];
    const double cnst22020 = 0.75 * C105;
    gx[210] +=
        ((((cnst22019 - cnst22020) - cnst22018) + cnst22017) + (1.5 * C1617)) -
        (1.5 * C1743);
    const double C11682 = t[1238];
    const double C11683 = t[291];
    const double C5924 = C11682 + (zAB * C11683);
    const double C5998 = t[243];
    const double cnst22027 = C5924 + C5998;
    const double C6001 = t[170];
    const double C1113 = cnst22027 + (xCD * C6001);
    const double C10866 = t[305];
    const double C10867 = t[294];
    const double C4928 = C10866 + (zAB * C10867);
    const double C5002 = t[244];
    const double cnst22031 = C4928 + C5002;
    const double C5005 = t[173];
    const double C357 = cnst22031 + (xCD * C5005);
    gx[330] +=
        ((((1.5 * C357) - (cnst22019 + cnst22020)) + cnst22018) + cnst22017) -
        (1.5 * C1113);
    const double cnst16189 = t[43];
    const double C1953 = cnst16189 + (xCD * C7106);
    const double C12337 = C17856 + (yAB * C17608);
    const double C17600 = t[299];
    const double C18352 = t[301];
    const double C7073 = t[1628];
    const double C1932 =
        (((C18352 + (yAB * C17600)) + (xAB * C12337)) + C7073) + (xCD * C7077);
    const double C1197 = t[709];
    const double cnst22045 = 0.75 * C1197;
    const double C1176 = t[711];
    const double cnst22046 = 0.75 * C1176;
    const double C441 = t[712];
    const double cnst22047 = 0.75 * C441;
    const double C420 = t[716];
    const double cnst22048 = 0.75 * C420;
    gx[162] +=
        ((((cnst22047 - cnst22048) - cnst22046) + cnst22045) + (1.5 * C1932)) -
        (1.5 * C1953);
    const double cnst12928 = t[832];
    const double C1218 = cnst12928 + (xCD * C6139);
    const double cnst12971 = t[851];
    const double C462 = cnst12971 + (xCD * C5143);
    gx[306] +=
        ((((1.5 * C462) - (cnst22047 + cnst22048)) + cnst22046) + cnst22045) -
        (1.5 * C1218);
    const double cnst16196 = t[44];
    const double C2583 = cnst16196 + (xCD * C7936);
    const double C13280 = t[302];
    const double C13281 = t[295];
    const double C7903 = t[1645];
    const double C2562 = ((C13280 + (zAB * C13281)) + C7903) + (xCD * C7907);
    const double C2457 = t[718];
    const double cnst22067 = 0.75 * C2457;
    const double C2436 = t[719];
    const double cnst22068 = 0.75 * C2436;
    const double C2331 = t[720];
    const double cnst22069 = 0.75 * C2331;
    const double C2310 = t[721];
    const double cnst22070 = 0.75 * C2310;
    gx[42] +=
        ((((cnst22069 - cnst22070) - cnst22068) + cnst22067) + (1.5 * C2562)) -
        (1.5 * C2583);
    const double cnst12975 = t[853];
    const double C2478 = cnst12975 + (xCD * C7799);
    const double cnst12981 = t[855];
    const double C2352 = cnst12981 + (xCD * C7633);
    gx[66] +=
        ((((1.5 * C2352) - (cnst22069 + cnst22070)) + cnst22068) + cnst22067) -
        (1.5 * C2478);
    const double C12364 = t[592];
    const double C17008 = t[2147];
    const double C17901 = t[2138];
    const double C6763 = (C17008 + (yAB * C17901)) + (yAB * C12364);
    const double C6855 = t[245];
    const double cnst22086 = C6763 + C6855;
    const double C6858 = t[132];
    const double C1764 = cnst22086 + (xCD * C6858);
    const double C15856 = t[231];
    const double C17648 = t[493];
    const double C17656 = t[339];
    const double C6597 =
        (C15856 + (xAB * C17648)) + (xAB * (C17648 + (xAB * C17656)));
    const double C6689 = t[247];
    const double cnst22092 = C6597 + C6689;
    const double C6692 = t[136];
    const double C1638 = cnst22092 + (xCD * C6692);
    const double C1008 = t[724];
    const double cnst22094 = 0.75 * C1008;
    const double C882 = t[728];
    const double cnst22095 = 0.75 * C882;
    const double C252 = t[731];
    const double cnst22096 = 0.75 * C252;
    const double C126 = t[734];
    const double cnst22097 = 0.75 * C126;
    gx[219] +=
        ((((cnst22096 - cnst22097) - cnst22095) + cnst22094) + (1.5 * C1638)) -
        (1.5 * C1764);
    const double C11691 = t[2148];
    const double C11692 = t[297];
    const double C5933 = C11691 + (zAB * C11692);
    const double C6025 = t[248];
    const double cnst22104 = C5933 + C6025;
    const double C6028 = t[137];
    const double C1134 = cnst22104 + (xCD * C6028);
    const double C10875 = t[232];
    const double C10876 = t[298];
    const double C4937 = C10875 + (zAB * C10876);
    const double C5029 = t[249];
    const double cnst22108 = C4937 + C5029;
    const double C5032 = t[141];
    const double C378 = cnst22108 + (xCD * C5032);
    gx[339] +=
        ((((1.5 * C378) - (cnst22096 + cnst22097)) + cnst22095) + cnst22094) -
        (1.5 * C1134);
    const double cnst15977 = t[25];
    const double C2079 = cnst15977 + (xCD * C7272);
    const double C18488 = t[488];
    const double C58224 = t[23];
    const double C88657 = t[328];
    const double C88658 = t[228];
    const double C88869 = t[230];
    const double C18480 =
        ((C88657 - (((C58224 * de) + (C18488 * C88834)) * cnst4)) + C88658) -
        C88869;
    const double C12752 = C18480 + (zAB * C17600);
    const double C7239 = t[24];
    const double C2058 = ((C12752 + (xAB * C12481)) + C7239) + (xCD * C7243);
    const double C1323 = t[735];
    const double cnst22127 = 0.75 * C1323;
    const double C1302 = t[736];
    const double cnst22128 = 0.75 * C1302;
    const double C567 = t[737];
    const double cnst22129 = 0.75 * C567;
    const double C546 = t[738];
    const double cnst22130 = 0.75 * C546;
    gx[207] +=
        ((((cnst22129 - cnst22130) - cnst22128) + cnst22127) + (1.5 * C2058)) -
        (1.5 * C2079);
    const double cnst14922 = t[1546];
    const double C1344 = cnst14922 + (xCD * C6305);
    const double cnst15165 = t[1651];
    const double C588 = (xCD * C5309) + cnst15165;
    gx[351] +=
        ((((1.5 * C588) - (cnst22129 + cnst22130)) + cnst22128) + cnst22127) -
        (1.5 * C1344);
    const double cnst16000 = t[29];
    const double C3339 = cnst16000 + (xCD * C8932);
    const double C14048 = t[300];
    const double C8899 = t[26];
    const double C3318 = ((C12752 + (zAB * C14048)) + C8899) + (xCD * C8903);
    const double C3213 = t[739];
    const double cnst22149 = 0.75 * C3213;
    const double C3192 = t[742];
    const double cnst22150 = 0.75 * C3192;
    const double C3087 = t[743];
    const double cnst22151 = 0.75 * C3087;
    const double C3066 = t[744];
    const double cnst22152 = 0.75 * C3066;
    gx[267] +=
        ((((cnst22151 - cnst22152) - cnst22150) + cnst22149) + (1.5 * C3318)) -
        (1.5 * C3339);
    const double cnst14947 = t[1560];
    const double C3234 = cnst14947 + (xCD * C8795);
    const double cnst15170 = t[1654];
    const double C3108 = (xCD * C8629) + cnst15170;
    gx[291] +=
        ((((1.5 * C3108) - (cnst22151 + cnst22152)) + cnst22150) + cnst22149) -
        (1.5 * C3234);
    const double C27394 = t[194];
    const double C32640 = t[789];
    const double C32641 = t[760];
    const double C21770 = (C32640 + (yAB * C32641)) + (yAB * C27394);
    const double C5885 = t[1765];
    const double cnst15565 = t[1775];
    const double C982 = (C5885 + cnst15565) + (zCD * C21770);
    const double C31488 = t[1129];
    const double C32384 = t[1115];
    const double C32392 = t[757];
    const double C21610 =
        (C31488 + (xAB * C32384)) + (xAB * (C32384 + (xAB * C32392)));
    const double C5719 = t[1779];
    const double cnst15577 = t[1786];
    const double C856 = (C5719 + cnst15577) + (zCD * C21610);
    const double C26577 = t[1173];
    const double C26578 = t[197];
    const double C20810 = C26577 + (yAB * C26578);
    const double C4889 = t[1792];
    const double cnst15583 = t[1794];
    const double C226 = (C4889 + cnst15583) + (zCD * C20810);
    const double C31225 = t[2023];
    const double C31226 = t[836];
    const double C31234 = t[1118];
    const double C20650 =
        (C31225 + (xAB * C31226)) + (xAB * (C31226 + (xAB * C31234)));
    const double C4723 = t[1805];
    const double cnst15602 = t[1807];
    const double C100 = (C4723 + cnst15602) + (zCD * C20650);
    const double cnst22186 = ((-(0.125 * C58)) - (0.125 * C79)) + (0.25 * C100);
    const double cnst22191 =
        ((((3 * cnst22186) + cnst21405) + cnst21404) - (0.75 * C226)) +
        cnst21403;
    gy[368] +=
        ((((cnst22191 + cnst21402) - (0.75 * C856)) - cnst21401) - cnst21400) +
        (0.75 * C982);
    const double C43186 = t[149];
    const double C48432 = t[147];
    const double C48433 = t[83];
    const double C37562 = (C48432 + (yAB * C48433)) + (yAB * C43186);
    const double C37571 = t[1773];
    const double C977 = C37571 + (yCD * C37562);
    const double C47280 = t[1460];
    const double C48176 = t[1433];
    const double C48184 = t[1507];
    const double C37402 =
        (C47280 + (xAB * C48176)) + (xAB * (C48176 + (xAB * C48184)));
    const double C37411 = t[1782];
    const double C851 = C37411 + (yCD * C37402);
    const double C42369 = t[1527];
    const double C42370 = t[154];
    const double C36602 = C42369 + (yAB * C42370);
    const double C36611 = t[1793];
    const double C221 = C36611 + (yCD * C36602);
    const double C47017 = t[104];
    const double C47018 = t[97];
    const double C47026 = t[1457];
    const double C36442 =
        (C47017 + (xAB * C47018)) + (xAB * (C47018 + (xAB * C47026)));
    const double C36451 = t[1806];
    const double C95 = C36451 + (yCD * C36442);
    const double cnst22217 = ((-(0.125 * C53)) - (0.125 * C74)) + (0.25 * C95);
    const double cnst22222 =
        ((((3 * cnst22217) + cnst21824) + cnst21823) - (0.75 * C221)) +
        cnst21822;
    gz[367] +=
        ((((cnst22222 + cnst21821) - (0.75 * C851)) - cnst21820) - cnst21819) +
        (0.75 * C977);
    const double C12418 = C17991 + (yAB * C17752);
    const double C17744 = t[692];
    const double C18424 = t[741];
    const double C7135 = (C18424 + (yAB * C17744)) + (xAB * C12418);
    const double C1183 = t[434];
    const double C427 = t[438];
    const double C448 = t[436];
    const double C469 = t[646];
    const double cnst22242 =
        (((cnst19229 * C427) + (cnst19229 * C448)) - (cnst19225 * C469)) +
        (cnst19229 * C1183);
    const double C1204 = t[432];
    const double C1225 = t[643];
    const double C1939 = t[640];
    const double cnst22245 =
        ((cnst22242 + (cnst19229 * C1204)) - (cnst19225 * C1225)) -
        (cnst19225 * C1939);
    const double C1960 = t[636];
    const double C23049 = t[691];
    gx[157] +=
        (cnst22245 - (cnst19225 * C1960)) + (cnst0 * (C23049 + (yCD * C7135)));
    const double C13361 = t[1251];
    const double C13362 = t[5];
    const double C7965 = C13361 + (zAB * C13362);
    const double C2317 = t[444];
    const double C2338 = t[443];
    const double C2359 = t[658];
    const double C2443 = t[442];
    const double cnst22260 =
        (((cnst19229 * C2317) + (cnst19229 * C2338)) - (cnst19225 * C2359)) +
        (cnst19229 * C2443);
    const double C2464 = t[441];
    const double C2485 = t[656];
    const double C2569 = t[654];
    const double cnst22263 =
        ((cnst22260 + (cnst19229 * C2464)) - (cnst19225 * C2485)) -
        (cnst19225 * C2569);
    const double C23849 = t[701];
    const double C2590 = t[652];
    gx[37] +=
        (cnst22263 - (cnst19225 * C2590)) + (cnst0 * (C23849 + (yCD * C7965)));
    const double C38814 = t[143];
    const double C1957 = C38813 + (xCD * C38814);
    const double C38786 = t[146];
    const double C7187 = t[981];
    const double cnst20820 = t[595];
    const double C1936 = (C7187 + cnst20820) + (xCD * C38786);
    const double cnst22269 = 0.75 * C1201;
    const double cnst22270 = 0.75 * C1180;
    const double cnst22271 = 0.75 * C445;
    const double cnst22272 = 0.75 * C424;
    gz[162] +=
        ((((cnst22271 - cnst22272) - cnst22270) + cnst22269) + (1.5 * C1936)) -
        (1.5 * C1957);
    const double C37881 = t[87];
    const double C37882 = t[150];
    const double C1222 = C37881 + (xCD * C37882);
    const double C36921 = t[108];
    const double C36922 = t[155];
    const double C466 = C36921 + (xCD * C36922);
    gz[306] +=
        ((((1.5 * C466) - (cnst22271 + cnst22272)) + cnst22270) + cnst22269) -
        (1.5 * C1222);
    const double C39614 = t[159];
    const double C2587 = C39613 + (xCD * C39614);
    const double C39586 = t[160];
    const double C8017 = t[994];
    const double cnst20837 = t[601];
    const double C2566 = (C8017 + cnst20837) + (xCD * C39586);
    const double cnst22289 = 0.75 * C2461;
    const double cnst22290 = 0.75 * C2440;
    const double cnst22291 = 0.75 * C2335;
    const double cnst22292 = 0.75 * C2314;
    gz[42] +=
        ((((cnst22291 - cnst22292) - cnst22290) + cnst22289) + (1.5 * C2566)) -
        (1.5 * C2587);
    const double C39481 = t[111];
    const double C39482 = t[161];
    const double C2482 = C39481 + (xCD * C39482);
    const double C39321 = t[114];
    const double C39322 = t[162];
    const double C2356 = C39321 + (xCD * C39322);
    gz[66] +=
        ((((1.5 * C2356) - (cnst22291 + cnst22292)) + cnst22290) + cnst22289) -
        (1.5 * C2482);
    const double C23181 = t[1140];
    const double C23182 = t[72];
    const double C2081 = C23181 + (xCD * C23182);
    const double C23154 = t[74];
    const double cnst20858 = t[608];
    const double C2060 = (C7326 + cnst20858) + (xCD * C23154);
    const double cnst22309 = 0.75 * C1325;
    const double cnst22310 = 0.75 * C1304;
    const double cnst22311 = 0.75 * C569;
    const double cnst22312 = 0.75 * C548;
    gy[207] +=
        ((((cnst22311 - cnst22312) - cnst22310) + cnst22309) + (1.5 * C2060)) -
        (1.5 * C2081);
    const double C22250 = t[211];
    const double C1346 = C22249 + (xCD * C22250);
    const double C21290 = t[212];
    const double C590 = C5318 + (xCD * C21290);
    gy[351] +=
        ((((1.5 * C590) - (cnst22311 + cnst22312)) + cnst22310) + cnst22309) -
        (1.5 * C1346);
    const double C24781 = t[1158];
    const double C24782 = t[75];
    const double C3341 = C24781 + (xCD * C24782);
    const double C24754 = t[76];
    const double cnst20875 = t[615];
    const double C3320 = (C8986 + cnst20875) + (xCD * C24754);
    const double cnst22329 = 0.75 * C3215;
    const double cnst22330 = 0.75 * C3194;
    const double cnst22331 = 0.75 * C3089;
    const double cnst22332 = 0.75 * C3068;
    gy[267] +=
        ((((cnst22331 - cnst22332) - cnst22330) + cnst22329) + (1.5 * C3320)) -
        (1.5 * C3341);
    const double C24650 = t[213];
    const double C3236 = C24649 + (xCD * C24650);
    const double C24490 = t[214];
    const double C3110 = C8638 + (xCD * C24490);
    gy[291] +=
        ((((1.5 * C3110) - (cnst22331 + cnst22332)) + cnst22330) + cnst22329) -
        (1.5 * C3236);
    const double C18552 = t[1414];
    const double C12824 = C18552 + (zAB * C17744);
    const double C7301 = C12824 + (xAB * C12562);
    const double C1316 = t[458];
    const double C560 = t[460];
    const double C581 = t[459];
    const double C602 = t[672];
    const double cnst22359 =
        (((cnst19229 * C560) + (cnst19229 * C581)) - (cnst19225 * C602)) +
        (cnst19229 * C1316);
    const double C1337 = t[457];
    const double C1358 = t[669];
    const double C2072 = t[667];
    const double cnst22362 =
        ((cnst22359 + (cnst19229 * C1337)) - (cnst19225 * C1358)) -
        (cnst19225 * C2072);
    const double C2093 = t[665];
    const double cnst15656 = t[1853];
    gx[203] += (cnst22362 - (cnst19225 * C2093)) +
               (cnst0 * ((C7353 + cnst15656) + (zCD * C7301)));
    const double C14120 = t[1250];
    const double C8961 = C12824 + (zAB * C14120);
    const double C3080 = t[466];
    const double C3101 = t[465];
    const double C3122 = t[684];
    const double C3206 = t[464];
    const double cnst22377 =
        (((cnst19229 * C3080) + (cnst19229 * C3101)) - (cnst19225 * C3122)) +
        (cnst19229 * C3206);
    const double C3227 = t[463];
    const double C3248 = t[682];
    const double C3332 = t[680];
    const double cnst22380 =
        ((cnst22377 + (cnst19229 * C3227)) - (cnst19225 * C3248)) -
        (cnst19225 * C3332);
    const double C3353 = t[678];
    const double cnst15663 = t[1855];
    gx[263] += (cnst22380 - (cnst19225 * C3353)) +
               (cnst0 * ((C9013 + cnst15663) + (zCD * C8961)));
    const double cnst16742 = t[84];
    const double C975 = cnst16742 + (yCD * C21770);
    const double cnst16751 = t[86];
    const double C849 = cnst16751 + (yCD * C21610);
    const double cnst16765 = t[92];
    const double C219 = cnst16765 + (yCD * C20810);
    const double cnst16760 = t[90];
    const double C93 = cnst16760 + (yCD * C20650);
    const double cnst22394 = ((-(0.125 * C51)) - (0.125 * C72)) + (0.25 * C93);
    const double cnst22399 =
        ((((3 * cnst22394) + cnst21777) + cnst21776) - (0.75 * C219)) +
        cnst21775;
    gy[367] +=
        ((((cnst22399 + cnst21774) - (0.75 * C849)) - cnst21773) - cnst21772) +
        (0.75 * C975);
    const double C48465 = t[152];
    const double C79549 = t[144];
    const double C88836 = t[49];
    const double C90097 = t[967];
    const double cnst14458 = t[1420];
    const double C43203 =
        (((C79549 * cnst4) - ((cnst14458 + (C48432 * C88836)) * cnst4)) -
         C90097) +
        (yAB * C48465);
    const double C43204 = t[153];
    const double C5803 = t[82];
    const double C984 = ((C43203 + (yAB * C43204)) + C5803) + (zCD * C37562);
    const double C47312 = t[1539];
    const double C48208 = t[1534];
    const double C48216 = t[151];
    const double C5637 = t[85];
    const double cnst22418 =
        ((C47312 + (xAB * C48208)) + (xAB * (C48208 + (xAB * C48216)))) + C5637;
    const double C858 = cnst22418 + (zCD * C37402);
    const double C42387 = t[1540];
    const double C42388 = t[157];
    const double C4807 = t[91];
    const double C228 = ((C42387 + (yAB * C42388)) + C4807) + (zCD * C36602);
    const double C47052 = t[158];
    const double C76857 = t[103];
    const double C90040 = t[1029];
    const double cnst14513 = t[1431];
    const double C42243 =
        (((C76857 * cnst4) - ((cnst14513 + (C47017 * C88836)) * cnst4)) -
         C90040) +
        (xAB * C47052);
    const double C4641 = t[89];
    const double C47060 = t[156];
    const double C102 =
        ((C42243 + (xAB * (C47052 + (xAB * C47060)))) + C4641) + (zCD * C36442);
    const double cnst22439 = ((-(0.125 * C60)) - (0.125 * C81)) + (0.25 * C102);
    const double cnst22444 =
        ((((3 * cnst22439) + cnst21723) + cnst21722) - (0.75 * C228)) +
        cnst21721;
    gz[368] +=
        ((((cnst22444 + cnst21720) - (0.75 * C858)) - cnst21719) - cnst21718) +
        (0.75 * C984);
    const double cnst22461 =
        (((cnst19229 * C674) + (cnst19229 * C695)) - (cnst19225 * C716)) +
        (cnst19229 * C1430);
    const double cnst22464 =
        ((cnst22461 + (cnst19229 * C1451)) - (cnst19225 * C1472)) -
        (cnst19225 * C2186);
    const double C23370 = t[422];
    gy[171] +=
        (cnst22464 - (cnst19225 * C2207)) + (cnst0 * (C23369 + (xCD * C23370)));
    const double cnst22478 =
        (((cnst19229 * C3824) + (cnst19229 * C3845)) - (cnst19225 * C3866)) +
        (cnst19229 * C3950);
    const double cnst22481 =
        ((cnst22478 + (cnst19229 * C3971)) - (cnst19225 * C3992)) -
        (cnst19225 * C4076);
    const double C25770 = t[423];
    gy[111] +=
        (cnst22481 - (cnst19225 * C4097)) + (cnst0 * (C25769 + (xCD * C25770)));
    const double cnst22495 =
        (((cnst19229 * C676) + (cnst19229 * C697)) - (cnst19225 * C718)) +
        (cnst19229 * C1432);
    const double cnst22498 =
        ((cnst22495 + (cnst19229 * C1453)) - (cnst19225 * C1474)) -
        (cnst19225 * C2188);
    const double C39161 = t[1856];
    const double C39162 = t[409];
    gz[171] +=
        (cnst22498 - (cnst19225 * C2209)) + (cnst0 * (C39161 + (xCD * C39162)));
    const double cnst22512 =
        (((cnst19229 * C3826) + (cnst19229 * C3847)) - (cnst19225 * C3868)) +
        (cnst19229 * C3952);
    const double cnst22515 =
        ((cnst22512 + (cnst19229 * C3973)) - (cnst19225 * C3994)) -
        (cnst19225 * C4078);
    const double C41561 = t[1858];
    const double C41562 = t[417];
    gz[111] +=
        (cnst22515 - (cnst19225 * C4099)) + (cnst0 * (C41561 + (xCD * C41562)));
    const double cnst22529 =
        (((cnst19229 * C434) + (cnst19229 * C455)) - (cnst19225 * C476)) +
        (cnst19229 * C1190);
    const double cnst22532 =
        ((cnst22529 + (cnst19229 * C1211)) - (cnst19225 * C1232)) -
        (cnst19225 * C1946);
    const double cnst13414 = t[992];
    gx[158] += (cnst22532 - (cnst19225 * C1967)) +
               (cnst0 * ((C7187 + cnst13414) + (zCD * C7135)));
    const double cnst22546 =
        (((cnst19229 * C2324) + (cnst19229 * C2345)) - (cnst19225 * C2366)) +
        (cnst19229 * C2450);
    const double cnst22549 =
        ((cnst22546 + (cnst19229 * C2471)) - (cnst19225 * C2492)) -
        (cnst19225 * C2576);
    const double cnst13423 = t[996];
    gx[38] += (cnst22549 - (cnst19225 * C2597)) +
              (cnst0 * ((C8017 + cnst13423) + (zCD * C7965)));
    const double cnst22563 =
        (((cnst19229 * C553) + (cnst19229 * C574)) - (cnst19225 * C595)) +
        (cnst19229 * C1309);
    const double cnst22566 =
        ((cnst22563 + (cnst19229 * C1330)) - (cnst19225 * C1351)) -
        (cnst19225 * C2065);
    const double C7310 = t[758];
    gx[202] +=
        (cnst22566 - (cnst19225 * C2086)) + (cnst0 * (C7310 + (yCD * C7301)));
    const double cnst22580 =
        (((cnst19229 * C3073) + (cnst19229 * C3094)) - (cnst19225 * C3115)) +
        (cnst19229 * C3199);
    const double cnst22583 =
        ((cnst22580 + (cnst19229 * C3220)) - (cnst19225 * C3241)) -
        (cnst19225 * C3325);
    const double C8970 = t[759];
    gx[262] +=
        (cnst22583 - (cnst19225 * C3346)) + (cnst0 * (C8970 + (yCD * C8961)));
    const double cnst22597 =
        (((cnst19229 * C672) + (cnst19229 * C693)) - (cnst19225 * C714)) +
        (cnst19229 * C1428);
    const double cnst22600 =
        ((cnst22597 + (cnst19229 * C1449)) - (cnst19225 * C1470)) -
        (cnst19225 * C2184);
    const double cnst15915 = t[16];
    gx[171] += (cnst22600 - (cnst19225 * C2205)) +
               (cnst0 * ((xCD * C7467) + cnst15915));
    const double cnst22614 =
        (((cnst19229 * C3822) + (cnst19229 * C3843)) - (cnst19225 * C3864)) +
        (cnst19229 * C3948);
    const double cnst22617 =
        ((cnst22614 + (cnst19229 * C3969)) - (cnst19225 * C3990)) -
        (cnst19225 * C4074);
    const double cnst15922 = t[18];
    gx[111] += (cnst22617 - (cnst19225 * C4095)) +
               (cnst0 * ((xCD * C9957) + cnst15922));
    const double C11566 = t[431];
    const double C16784 = t[1440];
    const double C16785 = t[1881];
    const double C5778 = (C16784 + (yAB * C16785)) + (yAB * C11566);
    const double C5832 = t[30];
    const double cnst16229 = t[46];
    const double C952 = (C5832 + cnst16229) + (yCD * C5778);
    const double C11530 = t[433];
    const double C16720 = t[293];
    const double C16721 = t[290];
    const double C5749 = (C16720 + (yAB * C16721)) + (yAB * C11530);
    const double C5758 = t[689];
    const double C931 = C5758 + (yCD * C5749);
    const double C15632 = t[882];
    const double C16528 = t[868];
    const double C16536 = t[846];
    const double C5612 =
        (C15632 + (xAB * C16528)) + (xAB * (C16528 + (xAB * C16536)));
    const double C5666 = t[31];
    const double cnst16235 = t[50];
    const double C826 = (C5666 + cnst16235) + (yCD * C5612);
    const double C15568 = t[222];
    const double C16464 = t[359];
    const double C16472 = t[2143];
    const double C5583 =
        (C15568 + (xAB * C16464)) + (xAB * (C16464 + (xAB * C16472)));
    const double C5592 = t[694];
    const double C805 = C5592 + (yCD * C5583);
    const double C10749 = t[221];
    const double C10750 = t[435];
    const double C4782 = C10749 + (yAB * C10750);
    const double C4836 = t[32];
    const double cnst16239 = t[52];
    const double C196 = (C4836 + cnst16239) + (yCD * C4782);
    const double C10713 = t[223];
    const double C10714 = t[437];
    const double C4753 = C10713 + (yAB * C10714);
    const double C4762 = t[697];
    const double C175 = C4762 + (yCD * C4753);
    const double C15365 = t[1983];
    const double C15366 = t[1976];
    const double C15374 = t[1869];
    const double C4616 =
        (C15365 + (xAB * C15366)) + (xAB * (C15366 + (xAB * C15374)));
    const double C4670 = t[33];
    const double cnst16268 = t[54];
    const double C70 = (C4670 + cnst16268) + (yCD * C4616);
    const double cnst19152 = t[376];
    const double cnst22647 = cnst19152 * C70;
    const double C15297 = t[703];
    const double C15298 = t[357];
    const double C15306 = t[224];
    const double C4587 =
        (C15297 + (xAB * C15298)) + (xAB * (C15298 + (xAB * C15306)));
    const double C4596 = t[705];
    const double C49 = C4596 + (yCD * C4587);
    const double cnst22652 = cnst19152 * C49;
    const double cnst22653 = cnst22652 - cnst22647;
    const double cnst19127 = t[362];
    const double cnst22657 =
        (((3 * cnst22653) - (cnst19127 * C175)) + (cnst19127 * C196)) -
        (cnst19127 * C805);
    gx[373] += ((cnst22657 + (cnst19127 * C826)) + (cnst19127 * C931)) -
               (cnst19127 * C952);
    const double C37533 = t[1441];
    const double C959 = C37533 + (zCD * C5778);
    const double C5767 = t[722];
    const double C938 = C5767 + (zCD * C5749);
    const double C5630 = t[1444];
    const double C833 = C5630 + (zCD * C5612);
    const double C5601 = t[725];
    const double C812 = C5601 + (zCD * C5583);
    const double C4800 = t[1446];
    const double C203 = C4800 + (zCD * C4782);
    const double C4771 = t[729];
    const double C182 = C4771 + (zCD * C4753);
    const double C4634 = t[1450];
    const double C77 = C4634 + (zCD * C4616);
    const double cnst22673 = cnst19152 * C77;
    const double C4605 = t[732];
    const double C56 = C4605 + (zCD * C4587);
    const double cnst22675 = cnst19152 * C56;
    const double cnst22676 = cnst22675 - cnst22673;
    const double cnst22680 =
        (((3 * cnst22676) - (cnst19127 * C182)) + (cnst19127 * C203)) -
        (cnst19127 * C812);
    gx[374] += ((cnst22680 + (cnst19127 * C833)) + (cnst19127 * C938)) -
               (cnst19127 * C959);
    const double cnst22695 =
        (((cnst19229 * C422) + (cnst19229 * C443)) - (cnst19225 * C464)) +
        (cnst19229 * C1178);
    const double cnst22698 =
        ((cnst22695 + (cnst19229 * C1199)) - (cnst19225 * C1220)) -
        (cnst19225 * C1934);
    const double C23050 = t[419];
    gy[156] +=
        (cnst22698 - (cnst19225 * C1955)) + (cnst0 * (C23049 + (xCD * C23050)));
    const double cnst22712 =
        (((cnst19229 * C2312) + (cnst19229 * C2333)) - (cnst19225 * C2354)) +
        (cnst19229 * C2438);
    const double cnst22715 =
        ((cnst22712 + (cnst19229 * C2459)) - (cnst19225 * C2480)) -
        (cnst19225 * C2564);
    const double C23850 = t[420];
    gy[36] +=
        (cnst22715 - (cnst19225 * C2585)) + (cnst0 * (C23849 + (xCD * C23850)));
    const double cnst22729 =
        (((cnst19229 * C550) + (cnst19229 * C571)) - (cnst19225 * C592)) +
        (cnst19229 * C1306);
    const double cnst22732 =
        ((cnst22729 + (cnst19229 * C1327)) - (cnst19225 * C1348)) -
        (cnst19225 * C2062);
    const double C39001 = t[1852];
    const double C39002 = t[503];
    gz[201] +=
        (cnst22732 - (cnst19225 * C2083)) + (cnst0 * (C39001 + (xCD * C39002)));
    const double cnst22746 =
        (((cnst19229 * C3070) + (cnst19229 * C3091)) - (cnst19225 * C3112)) +
        (cnst19229 * C3196);
    const double cnst22749 =
        ((cnst22746 + (cnst19229 * C3217)) - (cnst19225 * C3238)) -
        (cnst19225 * C3322);
    const double C40601 = t[1854];
    const double C40602 = t[504];
    gz[261] +=
        (cnst22749 - (cnst19225 * C3343)) + (cnst0 * (C40601 + (xCD * C40602)));
    const double C12499 = t[326];
    const double C18112 = t[341];
    const double C18129 = t[325];
    const double C88642 = t[344];
    const double C88835 = t[19];
    const double C6920 =
        ((zAB * C18129) - (((C18112 * C88835) + C88642) * cnst4)) +
        (zAB * C12499);
    const double C6994 = t[470];
    const double cnst22757 = C6920 + C6994;
    const double cnst22769 =
        (((cnst19229 * C105) + (cnst19229 * C231)) - (cnst19225 * C357)) +
        (cnst19229 * C861);
    const double cnst22772 =
        ((cnst22769 + (cnst19229 * C987)) - (cnst19225 * C1113)) -
        (cnst19225 * C1617);
    const double C6997 = t[406];
    gx[180] += (cnst22772 - (cnst19225 * C1743)) +
               (cnst0 * (cnst22757 + (xCD * C6997)));
    const double cnst22786 =
        (((cnst19229 * C420) + (cnst19229 * C441)) - (cnst19225 * C462)) +
        (cnst19229 * C1176);
    const double cnst22789 =
        ((cnst22786 + (cnst19229 * C1197)) - (cnst19225 * C1218)) -
        (cnst19225 * C1932);
    const double cnst15132 = t[1632];
    gx[156] += (cnst22789 - (cnst19225 * C1953)) +
               (cnst0 * (cnst15132 + (xCD * C7135)));
    const double cnst22803 =
        (((cnst19229 * C2310) + (cnst19229 * C2331)) - (cnst19225 * C2352)) +
        (cnst19229 * C2436);
    const double cnst22806 =
        ((cnst22803 + (cnst19229 * C2457)) - (cnst19225 * C2478)) -
        (cnst19225 * C2562);
    const double cnst15157 = t[1647];
    gx[36] += (cnst22806 - (cnst19225 * C2583)) +
              (cnst0 * (cnst15157 + (xCD * C7965)));
    const double C107105 = t[1742];
    const double C62746 = t[537];
    const double C64280 = t[59];
    const double C88799 = t[570];
    const double cnst19496 = t[410];
    const double cnst22824 =
        ((-(((C64280 * C88834) + C107105) * cnst4)) * de) +
        ((-(((cnst19496 + (C62746 * C88834)) + C88799) * cnst4)) * C88834);
    const double C62983 = t[569];
    const double C88796 = t[538];
    const double C88988 = t[39];
    const double cnst20365 = t[500];
    const double p = t[7];
    const double cnst22832 =
        (((C88796 - ((cnst20365 + (C62983 * C88834)) * cnst4)) - C88988) * p) *
        cnst4;
    const double C18144 =
        ((4 * C88657) - ((C18112 * C88836) * cnst4)) -
        ((((C88796 - (cnst22824 * cnst4)) - cnst22832) * p) * cnst4);
    const double C12508 = t[343];
    const double C18145 = t[342];
    const double C6929 = (C18144 + (zAB * C18145)) + (zAB * C12508);
    const double C7021 = t[496];
    const double cnst22835 = C6929 + C7021;
    const double cnst22847 =
        (((cnst19229 * C126) + (cnst19229 * C252)) - (cnst19225 * C378)) +
        (cnst19229 * C882);
    const double cnst22850 =
        ((cnst22847 + (cnst19229 * C1008)) - (cnst19225 * C1134)) -
        (cnst19225 * C1638);
    const double C7024 = t[391];
    gx[189] += (cnst22850 - (cnst19225 * C1764)) +
               (cnst0 * (cnst22835 + (xCD * C7024)));
    const double cnst22864 =
        (((cnst19229 * C546) + (cnst19229 * C567)) - (cnst19225 * C588)) +
        (cnst19229 * C1302);
    const double cnst22867 =
        ((cnst22864 + (cnst19229 * C1323)) - (cnst19225 * C1344)) -
        (cnst19225 * C2058);
    const double cnst16168 = t[40];
    gx[201] += (cnst22867 - (cnst19225 * C2079)) +
               (cnst0 * (cnst16168 + (xCD * C7301)));
    const double cnst22881 =
        (((cnst19229 * C3066) + (cnst19229 * C3087)) - (cnst19225 * C3108)) +
        (cnst19229 * C3192);
    const double cnst22884 =
        ((cnst22881 + (cnst19229 * C3213)) - (cnst19225 * C3234)) -
        (cnst19225 * C3318);
    const double cnst16175 = t[41];
    gx[261] += (cnst22884 - (cnst19225 * C3339)) +
               (cnst0 * (cnst16175 + (xCD * C8961)));
    const double cnst22898 =
        (((cnst19229 * C424) + (cnst19229 * C445)) - (cnst19225 * C466)) +
        (cnst19229 * C1180);
    const double cnst22901 =
        ((cnst22898 + (cnst19229 * C1201)) - (cnst19225 * C1222)) -
        (cnst19225 * C1936);
    const double C38841 = t[988];
    const double C38842 = t[401];
    gz[156] +=
        (cnst22901 - (cnst19225 * C1957)) + (cnst0 * (C38841 + (xCD * C38842)));
    const double cnst22915 =
        (((cnst19229 * C2314) + (cnst19229 * C2335)) - (cnst19225 * C2356)) +
        (cnst19229 * C2440);
    const double cnst22918 =
        ((cnst22915 + (cnst19229 * C2461)) - (cnst19225 * C2482)) -
        (cnst19225 * C2566);
    const double C39641 = t[995];
    const double C39642 = t[405];
    gz[36] +=
        (cnst22918 - (cnst19225 * C2587)) + (cnst0 * (C39641 + (xCD * C39642)));
    const double cnst22932 =
        (((cnst19229 * C548) + (cnst19229 * C569)) - (cnst19225 * C590)) +
        (cnst19229 * C1304);
    const double cnst22935 =
        ((cnst22932 + (cnst19229 * C1325)) - (cnst19225 * C1346)) -
        (cnst19225 * C2060);
    const double C23210 = t[424];
    gy[201] +=
        (cnst22935 - (cnst19225 * C2081)) + (cnst0 * (C7310 + (xCD * C23210)));
    const double cnst22949 =
        (((cnst19229 * C3068) + (cnst19229 * C3089)) - (cnst19225 * C3110)) +
        (cnst19229 * C3194);
    const double cnst22952 =
        ((cnst22949 + (cnst19229 * C3215)) - (cnst19225 * C3236)) -
        (cnst19225 * C3320);
    const double C24810 = t[426];
    gy[261] +=
        (cnst22952 - (cnst19225 * C3341)) + (cnst0 * (C8970 + (xCD * C24810)));
    const double C21741 = t[45];
    const double C21742 = t[363];
    const double C947 = C21741 + (xCD * C21742);
    const double C21714 = t[365];
    const double cnst21166 = t[690];
    const double C926 = (C5832 + cnst21166) + (xCD * C21714);
    const double C21581 = t[47];
    const double C21582 = t[368];
    const double C821 = C21581 + (xCD * C21582);
    const double C21554 = t[370];
    const double cnst21172 = t[695];
    const double C800 = (C5666 + cnst21172) + (xCD * C21554);
    const double C20781 = t[51];
    const double C20782 = t[372];
    const double C191 = C20781 + (xCD * C20782);
    const double C20754 = t[374];
    const double cnst21176 = t[698];
    const double C170 = (C4836 + cnst21176) + (xCD * C20754);
    const double C20621 = t[53];
    const double C20622 = t[378];
    const double C65 = C20621 + (xCD * C20622);
    const double cnst22967 = cnst19152 * C65;
    const double C20594 = t[381];
    const double cnst21235 = t[707];
    const double C44 = (C4670 + cnst21235) + (xCD * C20594);
    const double cnst22969 = cnst19152 * C44;
    const double cnst22970 = cnst22969 - cnst22967;
    const double cnst22974 =
        (((3 * cnst22970) - (cnst19127 * C170)) + (cnst19127 * C191)) -
        (cnst19127 * C800);
    gy[372] += ((cnst22974 + (cnst19127 * C821)) + (cnst19127 * C926)) -
               (cnst19127 * C947);
    const double C37534 = t[471];
    const double C949 = C37533 + (xCD * C37534);
    const double C37506 = t[473];
    const double C5859 = t[34];
    const double cnst21300 = t[723];
    const double C928 = (C5859 + cnst21300) + (xCD * C37506);
    const double C37374 = t[475];
    const double C823 = C5630 + (xCD * C37374);
    const double C37346 = t[477];
    const double C5693 = t[35];
    const double cnst21306 = t[727];
    const double C802 = (C5693 + cnst21306) + (xCD * C37346);
    const double C36574 = t[480];
    const double C193 = C4800 + (xCD * C36574);
    const double C36546 = t[483];
    const double C4863 = t[36];
    const double cnst21310 = t[730];
    const double C172 = (C4863 + cnst21310) + (xCD * C36546);
    const double C36414 = t[485];
    const double C67 = C4634 + (xCD * C36414);
    const double cnst22990 = cnst19152 * C67;
    const double C36386 = t[490];
    const double C4697 = t[37];
    const double cnst21340 = t[733];
    const double C46 = (C4697 + cnst21340) + (xCD * C36386);
    const double cnst22992 = cnst19152 * C46;
    const double cnst22993 = cnst22992 - cnst22990;
    const double cnst22997 =
        (((3 * cnst22993) - (cnst19127 * C172)) + (cnst19127 * C193)) -
        (cnst19127 * C802);
    gz[372] += ((cnst22997 + (cnst19127 * C823)) + (cnst19127 * C928)) -
               (cnst19127 * C949);
    const double cnst15277 = t[1675];
    const double C945 = (xCD * C5778) + cnst15277;
    const double C16705 = t[618];
    const double C55105 = t[292];
    const double C88900 = t[355];
    const double cnst15254 = t[1672];
    const double C11520 =
        (((C55105 * cnst4) - ((cnst15254 + (C16720 * C88834)) * cnst4)) -
         C88900) +
        (yAB * C16705);
    const double C11521 = t[710];
    const double C5745 = t[1670];
    const double C924 = ((C11520 + (yAB * C11521)) + C5745) + (xCD * C5749);
    const double cnst17072 = t[163];
    const double C819 = cnst17072 + (xCD * C5612);
    const double C15552 = t[353];
    const double C16448 = t[296];
    const double C16456 = t[619];
    const double C5579 = t[123];
    const double cnst23018 =
        ((C15552 + (xAB * C16448)) + (xAB * (C16448 + (xAB * C16456)))) + C5579;
    const double C798 = cnst23018 + (xCD * C5583);
    const double cnst17078 = t[165];
    const double C189 = cnst17078 + (xCD * C4782);
    const double C10704 = t[354];
    const double C10705 = t[713];
    const double C4749 = t[130];
    const double C168 = ((C10704 + (yAB * C10705)) + C4749) + (xCD * C4753);
    const double cnst17075 = t[164];
    const double C63 = cnst17075 + (xCD * C4616);
    const double cnst23027 = cnst19152 * C63;
    const double C52189 = t[127];
    const double C88504 = t[358];
    const double cnst18958 = t[356];
    const double cnst23038 =
        ((4 * C88504) - (((C52189 * de) + (C15297 * C88834)) * cnst4)) +
        cnst18958;
    const double C52244 = t[702];
    const double C59646 = t[126];
    const double C88689 = t[1514];
    const double cnst23045 =
        ((2.5 * cnst18958) - (((C59646 * de) + (C52244 * C88834)) * cnst4)) +
        C88689;
    const double C100998 = t[38];
    const double C101194 = t[1515];
    const double C101195 = t[352];
    const double C59712 = t[700];
    const double C88397 = t[27];
    const double C91377 = t[704];
    const double cnst12 = t[12];
    const double cnst40 = t[21];
    const double C63303 = ((C101194 - ((C59712 * C88397) * cnst12)) -
                           ((C91377 * C100998) * cnst40)) +
                          ((3 * C101195) * cnst12);
    const double C59634 = t[1513];
    const double C63299 = t[125];
    const double C59650 = (((3 * C59634) * cnst4) -
                           (((C63299 * de) + (C59712 * C88834)) * cnst4)) -
                          ((C63303 * p) * cnst4);
    const double C15281 = t[715];
    const double C10560 =
        (cnst23038 - (((cnst23045 - ((C59650 * p) * cnst4)) * p) * cnst4)) +
        (xAB * C15281);
    const double C15289 = t[624];
    const double C4583 = t[128];
    const double C40 =
        ((C10560 + (xAB * (C15281 + (xAB * C15289)))) + C4583) + (xCD * C4587);
    const double cnst23068 = cnst19152 * C40;
    const double cnst23069 = cnst23068 - cnst23027;
    const double cnst23073 =
        (((3 * cnst23069) - (cnst19127 * C168)) + (cnst19127 * C189)) -
        (cnst19127 * C798);
    gx[372] += ((cnst23073 + (cnst19127 * C819)) + (cnst19127 * C924)) -
               (cnst19127 * C945);
    const double C28318 = t[71];
    const double C33968 = t[1108];
    const double C33969 = t[1098];
    const double C22862 = (C33968 + (zAB * C33969)) + (zAB * C28318);
    const double C22880 = t[528];
    const double C1843 = C22880 + (zCD * C22862);
    const double C28282 = t[73];
    const double C33904 = t[661];
    const double C33905 = t[594];
    const double C22834 = (C33904 + (zAB * C33905)) + (zAB * C28282);
    const double C38635 = t[390];
    const double C1822 = C38635 + (zCD * C22834);
    const double cnst23084 = cnst19229 * C1717;
    const double cnst23085 = cnst19229 * C1696;
    const double cnst23086 = cnst19229 * C1591;
    const double cnst23087 = cnst19229 * C1570;
    const double cnst23088 = cnst19229 * C1087;
    const double cnst23089 = cnst19229 * C1066;
    const double cnst23090 = cnst19152 * C961;
    const double cnst23091 = cnst19152 * C940;
    const double cnst23092 = cnst19152 * C835;
    const double cnst23093 = cnst19152 * C814;
    const double cnst23094 = cnst19229 * C331;
    const double cnst23095 = cnst19229 * C310;
    const double cnst23096 = cnst19152 * C205;
    const double cnst23097 = cnst19152 * C184;
    const double cnst19163 = t[384];
    const double cnst23102 =
        ((((cnst19163 + cnst23097) - cnst23096) - cnst23095) + cnst23094) +
        cnst23093;
    const double cnst23107 =
        ((((cnst23102 - cnst23092) + cnst23091) - cnst23090) - cnst23089) +
        cnst23088;
    const double cnst23112 =
        ((((cnst23107 - cnst23087) + cnst23086) - cnst23085) + cnst23084) +
        (cnst19225 * C1822);
    gy[194] += cnst23112 - (cnst19225 * C1843);
    const double C28210 = t[418];
    const double C32896 = t[1089];
    const double C33783 = t[1083];
    const double C22730 = (C32896 + (yAB * C33783)) + (yAB * C28210);
    const double cnst17129 = t[176];
    const double C1738 = (C6881 + cnst17129) + (zCD * C22730);
    const double C31744 = t[303];
    const double C33536 = t[1027];
    const double C33544 = t[1077];
    const double C22570 =
        (C31744 + (xAB * C33536)) + (xAB * (C33536 + (xAB * C33544)));
    const double cnst17141 = t[179];
    const double C1612 = (C6715 + cnst17141) + (zCD * C22570);
    const double cnst23122 = cnst19229 * C982;
    const double cnst23123 = cnst19229 * C856;
    const double cnst23124 = cnst19229 * C226;
    const double cnst19157 = t[380];
    const double cnst19162 = t[383];
    const double cnst23127 = (cnst19162 + cnst19157) - (cnst19229 * C100);
    const double cnst23132 =
        ((((cnst23127 - cnst23097) - cnst23096) + cnst23124) + cnst23093) +
        cnst23092;
    const double cnst23137 =
        ((((cnst23132 - cnst23123) - cnst23091) - cnst23090) + cnst23122) -
        cnst23087;
    gy[218] += ((((cnst23137 - cnst23086) + (cnst19225 * C1612)) + cnst23085) +
                cnst23084) -
               (cnst19225 * C1738);
    const double C27537 = t[1201];
    const double C27538 = t[201];
    const double C21930 = C27537 + (zAB * C27538);
    const double cnst17410 = t[217];
    const double C1108 = (C6051 + cnst17410) + (zCD * C21930);
    const double C26721 = t[1411];
    const double C26722 = t[203];
    const double C20970 = C26721 + (zAB * C26722);
    const double cnst17417 = t[220];
    const double C352 = (C5055 + cnst17417) + (zCD * C20970);
    const double cnst23152 =
        ((((cnst23127 + cnst23097) + cnst23096) - cnst23124) - cnst23095) -
        cnst23094;
    const double cnst23157 =
        ((((cnst23152 + (cnst19225 * C352)) - cnst23093) - cnst23092) +
         cnst23123) -
        cnst23091;
    gy[338] +=
        ((((cnst23157 - cnst23090) + cnst23122) + cnst23089) + cnst23088) -
        (cnst19225 * C1108);
    const double C12382 = t[634];
    const double C17040 = t[445];
    const double C17931 = t[969];
    const double C6774 = (C17040 + (yAB * C17931)) + (yAB * C12382);
    const double cnst18001 = t[252];
    const double C1708 = (C6828 + cnst18001) + (yCD * C6774);
    const double C12346 = t[638];
    const double C16976 = t[1214];
    const double C17871 = t[1205];
    const double C6745 = (C16976 + (yAB * C17871)) + (yAB * C12346);
    const double C1687 = C6754 + (yCD * C6745);
    const double C15888 = t[403];
    const double C17680 = t[367];
    const double C17688 = t[959];
    const double C6608 =
        (C15888 + (xAB * C17680)) + (xAB * (C17680 + (xAB * C17688)));
    const double cnst18007 = t[256];
    const double C1582 = (C6662 + cnst18007) + (yCD * C6608);
    const double C15824 = t[225];
    const double C17616 = t[456];
    const double C6579 =
        (C15824 + (xAB * C17616)) + (xAB * (C17616 + (xAB * C17624)));
    const double C1561 = C6588 + (yCD * C6579);
    const double cnst23180 = 0.375 * C952;
    const double cnst23181 = 0.375 * C931;
    const double cnst23182 = 0.375 * C826;
    const double cnst23183 = 0.375 * C805;
    const double cnst23184 = 0.375 * C196;
    const double cnst23185 = 0.375 * C175;
    const double cnst23188 = (0.375 * C70) - (0.375 * C49);
    const double cnst23193 =
        ((((cnst23188 + cnst23185) - cnst23184) - cnst23183) + cnst23182) +
        cnst23181;
    const double cnst23197 =
        (((cnst23193 - cnst23180) + (0.75 * C1561)) - (0.75 * C1582)) -
        (0.75 * C1687);
    gx[223] += cnst23197 + (0.75 * C1708);
    const double C11709 = t[2120];
    const double C11710 = t[315];
    const double C5944 = C11709 + (zAB * C11710);
    const double cnst18019 = t[260];
    const double C1078 = (C5998 + cnst18019) + (yCD * C5944);
    const double C11673 = t[2124];
    const double C11674 = t[317];
    const double C5915 = C11673 + (zAB * C11674);
    const double C1057 = C5924 + (yCD * C5915);
    const double C10893 = t[226];
    const double C10894 = t[319];
    const double C4948 = C10893 + (zAB * C10894);
    const double cnst18023 = t[262];
    const double C322 = (C5002 + cnst18023) + (yCD * C4948);
    const double C10857 = t[227];
    const double C10858 = t[321];
    const double C4919 = C10857 + (zAB * C10858);
    const double C301 = C4928 + (yCD * C4919);
    const double cnst23214 =
        ((((cnst23188 - cnst23185) + cnst23184) + (0.75 * C301)) -
         (0.75 * C322)) +
        cnst23183;
    gx[343] +=
        ((((cnst23214 - cnst23182) + cnst23181) - cnst23180) - (0.75 * C1057)) +
        (0.75 * C1078);
    const double C38493 = t[98];
    const double C1715 = C38493 + (zCD * C6774);
    const double C1694 = C6763 + (zCD * C6745);
    const double C38333 = t[99];
    const double C1589 = C38333 + (zCD * C6608);
    const double C1568 = C6597 + (zCD * C6579);
    const double cnst23227 = 0.375 * C959;
    const double cnst23228 = 0.375 * C938;
    const double cnst23229 = 0.375 * C833;
    const double cnst23230 = 0.375 * C812;
    const double cnst23231 = 0.375 * C203;
    const double cnst23232 = 0.375 * C182;
    const double cnst23235 = (0.375 * C77) - (0.375 * C56);
    const double cnst23240 =
        ((((cnst23235 + cnst23232) - cnst23231) - cnst23230) + cnst23229) +
        cnst23228;
    const double cnst23244 =
        (((cnst23240 - cnst23227) + (0.75 * C1568)) - (0.75 * C1589)) -
        (0.75 * C1694);
    gx[224] += cnst23244 + (0.75 * C1715);
    const double C37693 = t[100];
    const double C1085 = C37693 + (zCD * C5944);
    const double C1064 = C5933 + (zCD * C5915);
    const double C36733 = t[101];
    const double C329 = C36733 + (zCD * C4948);
    const double C308 = C4937 + (zCD * C4919);
    const double cnst23257 =
        ((((cnst23235 - cnst23232) + cnst23231) + (0.75 * C308)) -
         (0.75 * C329)) +
        cnst23230;
    gx[344] +=
        ((((cnst23257 - cnst23229) + cnst23228) - cnst23227) - (0.75 * C1064)) +
        (0.75 * C1085);
    const double C44110 = t[180];
    const double C49760 = t[68];
    const double C49761 = t[55];
    const double C38654 = (C49760 + (zAB * C49761)) + (zAB * C44110);
    const double cnst20085 = t[469];
    const double C1845 = cnst20085 + (zCD * C38654);
    const double C44074 = t[182];
    const double C49696 = t[574];
    const double C49697 = t[558];
    const double C38626 = (C49696 + (zAB * C49697)) + (zAB * C44074);
    const double cnst19378 = t[399];
    const double C1824 = cnst19378 + (zCD * C38626);
    const double cnst23270 = cnst19229 * C1719;
    const double cnst23271 = cnst19229 * C1698;
    const double cnst23272 = cnst19229 * C1593;
    const double cnst23273 = cnst19229 * C1572;
    const double cnst23274 = cnst19229 * C1089;
    const double cnst23275 = cnst19229 * C1068;
    const double cnst23276 = cnst19152 * C963;
    const double cnst23277 = cnst19152 * C942;
    const double cnst23278 = cnst19152 * C837;
    const double cnst23279 = cnst19152 * C816;
    const double cnst23280 = cnst19229 * C333;
    const double cnst23281 = cnst19229 * C312;
    const double cnst23282 = cnst19152 * C207;
    const double cnst23283 = cnst19152 * C186;
    const double cnst20213 = t[495];
    const double cnst23288 =
        ((((cnst20213 + cnst23283) - cnst23282) - cnst23281) + cnst23280) +
        cnst23279;
    const double cnst23293 =
        ((((cnst23288 - cnst23278) + cnst23277) - cnst23276) - cnst23275) +
        cnst23274;
    const double cnst23298 =
        ((((cnst23293 - cnst23273) + cnst23272) - cnst23271) + cnst23270) +
        (cnst19225 * C1824);
    gz[194] += cnst23298 - (cnst19225 * C1845);
    const double C44002 = t[400];
    const double C48688 = t[1774];
    const double C49575 = t[1772];
    const double C38522 = (C48688 + (yAB * C49575)) + (yAB * C44002);
    const double C44020 = t[404];
    const double C48720 = t[1698];
    const double C49605 = t[911];
    const double C6799 = t[133];
    const double C1740 =
        (((C48720 + (yAB * C49605)) + (yAB * C44020)) + C6799) + (zCD * C38522);
    const double C47536 = t[1795];
    const double C49328 = t[1741];
    const double C49336 = t[1767];
    const double C38362 =
        (C47536 + (xAB * C49328)) + (xAB * (C49328 + (xAB * C49336)));
    const double C47568 = t[1660];
    const double C49360 = t[886];
    const double C49368 = t[402];
    const double C6633 = t[93];
    const double cnst23313 =
        ((C47568 + (xAB * C49360)) + (xAB * (C49360 + (xAB * C49368)))) + C6633;
    const double C1614 = cnst23313 + (zCD * C38362);
    const double cnst23315 = cnst19229 * C984;
    const double cnst23316 = cnst19229 * C858;
    const double cnst23317 = cnst19229 * C228;
    const double cnst20207 = t[487];
    const double cnst20212 = t[494];
    const double cnst23320 = (cnst20212 + cnst20207) - (cnst19229 * C102);
    const double cnst23325 =
        ((((cnst23320 - cnst23283) - cnst23282) + cnst23317) + cnst23279) +
        cnst23278;
    const double cnst23330 =
        ((((cnst23325 - cnst23316) - cnst23277) - cnst23276) + cnst23315) -
        cnst23273;
    gz[218] += ((((cnst23330 - cnst23272) + (cnst19225 * C1614)) + cnst23271) +
                cnst23270) -
               (cnst19225 * C1740);
    const double C43329 = t[1692];
    const double C43330 = t[184];
    const double C37722 = C43329 + (zAB * C43330);
    const double C43347 = t[1701];
    const double C43348 = t[186];
    const double C5969 = t[138];
    const double C1110 = ((C43347 + (zAB * C43348)) + C5969) + (zCD * C37722);
    const double C42513 = t[1656];
    const double C42514 = t[187];
    const double C36762 = C42513 + (zAB * C42514);
    const double C42531 = t[1661];
    const double C42532 = t[189];
    const double C4973 = t[237];
    const double C354 = ((C42531 + (zAB * C42532)) + C4973) + (zCD * C36762);
    const double cnst23349 =
        ((((cnst23320 + cnst23283) + cnst23282) - cnst23317) - cnst23281) -
        cnst23280;
    const double cnst23354 =
        ((((cnst23349 + (cnst19225 * C354)) - cnst23279) - cnst23278) +
         cnst23316) -
        cnst23277;
    gz[338] +=
        ((((cnst23354 - cnst23276) + cnst23315) + cnst23275) + cnst23274) -
        (cnst19225 * C1110);
    const double C33985 = t[209];
    const double C69763 = t[1107];
    const double C89529 = t[1242];
    const double cnst19457 = t[407];
    const double C28326 =
        (((C69763 * cnst4) - ((cnst19457 + (C33968 * C88835)) * cnst4)) -
         C89529) +
        (zAB * C33985);
    const double C28327 = t[210];
    const double C6936 = t[468];
    const double C1836 = ((C28326 + (zAB * C28327)) + C6936) + (yCD * C22862);
    const double cnst20971 = t[632];
    const double C1815 = (yCD * C22834) + cnst20971;
    const double cnst23371 = cnst19229 * C1710;
    const double cnst23372 = cnst19229 * C1689;
    const double cnst23373 = cnst19229 * C1584;
    const double cnst23374 = cnst19229 * C1563;
    const double cnst23375 = cnst19229 * C1080;
    const double cnst23376 = cnst19229 * C1059;
    const double cnst23377 = cnst19152 * C954;
    const double cnst23378 = cnst19152 * C933;
    const double cnst23379 = cnst19152 * C828;
    const double cnst23380 = cnst19152 * C807;
    const double cnst23381 = cnst19229 * C324;
    const double cnst23382 = cnst19229 * C303;
    const double cnst23383 = cnst19152 * C198;
    const double cnst23384 = cnst19152 * C177;
    const double cnst20550 = t[515];
    const double cnst23389 =
        ((((cnst20550 + cnst23384) - cnst23383) - cnst23382) + cnst23381) +
        cnst23380;
    const double cnst23394 =
        ((((cnst23389 - cnst23379) + cnst23378) - cnst23377) - cnst23376) +
        cnst23375;
    const double cnst23399 =
        ((((cnst23394 - cnst23374) + cnst23373) - cnst23372) + cnst23371) +
        (cnst19225 * C1815);
    gy[193] += cnst23399 - (cnst19225 * C1836);
    const double C1731 = cnst18561 + (yCD * C22730);
    const double C1605 = (yCD * C22570) + cnst16788;
    const double cnst23404 = cnst19229 * C975;
    const double cnst23405 = cnst19229 * C849;
    const double cnst23406 = cnst19229 * C219;
    const double cnst20538 = t[512];
    const double cnst20549 = t[514];
    const double cnst23409 = (cnst20538 + cnst20549) - (cnst19229 * C93);
    const double cnst23414 =
        ((((cnst23409 - cnst23384) - cnst23383) + cnst23406) + cnst23380) +
        cnst23379;
    const double cnst23419 =
        ((((cnst23414 - cnst23405) - cnst23378) - cnst23377) + cnst23404) -
        cnst23374;
    gy[217] += ((((cnst23419 - cnst23373) + (cnst19225 * C1605)) + cnst23372) +
                cnst23371) -
               (cnst19225 * C1731);
    const double C1101 = cnst18574 + (yCD * C21930);
    const double C345 = (yCD * C20970) + cnst17795;
    const double cnst23432 =
        ((((cnst23409 + cnst23384) + cnst23383) - cnst23406) - cnst23382) -
        cnst23381;
    const double cnst23437 =
        ((((cnst23432 + (cnst19225 * C345)) - cnst23380) - cnst23379) +
         cnst23405) -
        cnst23378;
    gy[337] +=
        ((((cnst23437 - cnst23377) + cnst23404) + cnst23376) + cnst23375) -
        (cnst19225 * C1101);
    const double C7047 = t[428];
    const double cnst20641 = t[529];
    const double C1838 = (C7047 + cnst20641) + (yCD * C38654);
    const double C1817 = C38635 + (yCD * C38626);
    const double cnst23446 = cnst19229 * C1712;
    const double cnst23447 = cnst19229 * C1691;
    const double cnst23448 = cnst19229 * C1586;
    const double cnst23449 = cnst19229 * C1565;
    const double cnst23450 = cnst19229 * C1082;
    const double cnst23451 = cnst19229 * C1061;
    const double cnst23452 = cnst19152 * C956;
    const double cnst23453 = cnst19152 * C935;
    const double cnst23454 = cnst19152 * C830;
    const double cnst23455 = cnst19152 * C809;
    const double cnst23456 = cnst19229 * C326;
    const double cnst23457 = cnst19229 * C305;
    const double cnst23458 = cnst19152 * C200;
    const double cnst23459 = cnst19152 * C179;
    const double cnst20573 = t[527];
    const double cnst23464 =
        ((((cnst20573 + cnst23459) - cnst23458) - cnst23457) + cnst23456) +
        cnst23455;
    const double cnst23469 =
        ((((cnst23464 - cnst23454) + cnst23453) - cnst23452) - cnst23451) +
        cnst23450;
    const double cnst23474 =
        ((((cnst23469 - cnst23449) + cnst23448) - cnst23447) + cnst23446) +
        (cnst19225 * C1817);
    gz[193] += cnst23474 - (cnst19225 * C1838);
    const double C38531 = t[175];
    const double C1733 = C38531 + (yCD * C38522);
    const double C38371 = t[178];
    const double C1607 = C38371 + (yCD * C38362);
    const double cnst23479 = cnst19229 * C977;
    const double cnst23480 = cnst19229 * C851;
    const double cnst23481 = cnst19229 * C221;
    const double cnst20570 = t[524];
    const double cnst20572 = t[526];
    const double cnst23484 = (cnst20570 + cnst20572) - (cnst19229 * C95);
    const double cnst23489 =
        ((((cnst23484 - cnst23459) - cnst23458) + cnst23481) + cnst23455) +
        cnst23454;
    const double cnst23494 =
        ((((cnst23489 - cnst23480) - cnst23453) - cnst23452) + cnst23479) -
        cnst23449;
    gz[217] += ((((cnst23494 - cnst23448) + (cnst19225 * C1607)) + cnst23447) +
                cnst23446) -
               (cnst19225 * C1733);
    const double C37731 = t[216];
    const double C1103 = C37731 + (yCD * C37722);
    const double C36771 = t[219];
    const double C347 = C36771 + (yCD * C36762);
    const double cnst23507 =
        ((((cnst23484 + cnst23459) + cnst23458) - cnst23481) - cnst23457) -
        cnst23456;
    const double cnst23512 =
        ((((cnst23507 + (cnst19225 * C347)) - cnst23455) - cnst23454) +
         cnst23480) -
        cnst23453;
    gz[337] +=
        ((((cnst23512 - cnst23452) + cnst23479) + cnst23451) + cnst23450) -
        (cnst19225 * C1103);
    const double C11602 = t[641];
    const double C16848 = t[1943];
    const double C16849 = t[947];
    const double C5807 = (C16848 + (yAB * C16849)) + (yAB * C11602);
    const double C21769 = t[1333];
    const double C973 = C21769 + (yCD * C5807);
    const double C15696 = t[591];
    const double C16592 = t[148];
    const double C16600 = t[561];
    const double C5641 =
        (C15696 + (xAB * C16592)) + (xAB * (C16592 + (xAB * C16600)));
    const double C21609 = t[1342];
    const double C847 = C21609 + (yCD * C5641);
    const double C10785 = t[288];
    const double C10786 = t[644];
    const double C4811 = C10785 + (yAB * C10786);
    const double C20809 = t[1345];
    const double C217 = C20809 + (yCD * C4811);
    const double C15433 = t[1018];
    const double C15434 = t[997];
    const double C15442 = t[989];
    const double C4645 =
        (C15433 + (xAB * C15434)) + (xAB * (C15434 + (xAB * C15442)));
    const double C4654 = t[1347];
    const double C91 = C4654 + (yCD * C4645);
    const double cnst23538 = ((-(0.125 * C49)) - (0.125 * C70)) + (0.25 * C91);
    const double cnst23543 =
        ((((3 * cnst23538) + cnst23185) + cnst23184) - (0.75 * C217)) +
        cnst23183;
    gx[367] +=
        ((((cnst23543 + cnst23182) - (0.75 * C847)) - cnst23181) - cnst23180) +
        (0.75 * C973);
    const double C22701 = t[251];
    const double C1703 = C22701 + (xCD * C22702);
    const double C1682 = (C6828 + cnst22009) + (xCD * C22674);
    const double C22541 = t[254];
    const double C1577 = C22541 + (xCD * C22542);
    const double C1556 = (C6662 + cnst22015) + (xCD * C22514);
    const double cnst23556 = 0.375 * C947;
    const double cnst23557 = 0.375 * C926;
    const double cnst23558 = 0.375 * C821;
    const double cnst23559 = 0.375 * C800;
    const double cnst23560 = 0.375 * C191;
    const double cnst23561 = 0.375 * C170;
    const double cnst23564 = (0.375 * C65) - (0.375 * C44);
    const double cnst23569 =
        ((((cnst23564 + cnst23561) - cnst23560) - cnst23559) + cnst23558) +
        cnst23557;
    const double cnst23573 =
        (((cnst23569 - cnst23556) + (0.75 * C1556)) - (0.75 * C1577)) -
        (0.75 * C1682);
    gy[222] += cnst23573 + (0.75 * C1703);
    const double C21901 = t[257];
    const double C1073 = C21901 + (xCD * C21902);
    const double C1052 = (C5998 + cnst22027) + (xCD * C21874);
    const double C20941 = t[261];
    const double C317 = C20941 + (xCD * C20942);
    const double C296 = (C5002 + cnst22031) + (xCD * C20914);
    const double cnst23586 =
        ((((cnst23564 - cnst23561) + cnst23560) + (0.75 * C296)) -
         (0.75 * C317)) +
        cnst23559;
    gy[342] +=
        ((((cnst23586 - cnst23558) + cnst23557) - cnst23556) - (0.75 * C1052)) +
        (0.75 * C1073);
    const double cnst16345 = t[57];
    const double C980 = (C5859 + cnst16345) + (zCD * C5807);
    const double cnst16351 = t[60];
    const double C854 = (C5693 + cnst16351) + (zCD * C5641);
    const double cnst16355 = t[62];
    const double C224 = (C4863 + cnst16355) + (zCD * C4811);
    const double cnst16383 = t[64];
    const double C98 = (C4697 + cnst16383) + (zCD * C4645);
    const double cnst23603 = ((-(0.125 * C56)) - (0.125 * C77)) + (0.25 * C98);
    const double cnst23608 =
        ((((3 * cnst23603) + cnst23232) + cnst23231) - (0.75 * C224)) +
        cnst23230;
    gx[368] +=
        ((((cnst23608 + cnst23229) - (0.75 * C854)) - cnst23228) - cnst23227) +
        (0.75 * C980);
    const double C1705 = C38493 + (xCD * C38494);
    const double C1684 = (C6855 + cnst22086) + (xCD * C38466);
    const double C1579 = C38333 + (xCD * C38334);
    const double C1558 = (C6689 + cnst22092) + (xCD * C38306);
    const double cnst23621 = 0.375 * C949;
    const double cnst23622 = 0.375 * C928;
    const double cnst23623 = 0.375 * C823;
    const double cnst23624 = 0.375 * C802;
    const double cnst23625 = 0.375 * C193;
    const double cnst23626 = 0.375 * C172;
    const double cnst23629 = (0.375 * C67) - (0.375 * C46);
    const double cnst23634 =
        ((((cnst23629 + cnst23626) - cnst23625) - cnst23624) + cnst23623) +
        cnst23622;
    const double cnst23638 =
        (((cnst23634 - cnst23621) + (0.75 * C1558)) - (0.75 * C1579)) -
        (0.75 * C1684);
    gz[222] += cnst23638 + (0.75 * C1705);
    const double C1075 = C37693 + (xCD * C37694);
    const double C1054 = (C6025 + cnst22104) + (xCD * C37666);
    const double C319 = C36733 + (xCD * C36734);
    const double C298 = (C5029 + cnst22108) + (xCD * C36706);
    const double cnst23651 =
        ((((cnst23629 - cnst23626) + cnst23625) + (0.75 * C298)) -
         (0.75 * C319)) +
        cnst23624;
    gz[342] +=
        ((((cnst23651 - cnst23623) + cnst23622) - cnst23621) - (0.75 * C1054)) +
        (0.75 * C1075);
    const double C1701 = (xCD * C6774) + cnst17090;
    const double C16960 = t[235];
    const double C6741 = t[134];
    const double C1680 =
        (((C16960 + (yAB * C17856)) + (yAB * C12337)) + C6741) + (xCD * C6745);
    const double C1575 = cnst18611 + (xCD * C6608);
    const double C15808 = t[360];
    const double C6575 = t[309];
    const double cnst23669 =
        ((C15808 + (xAB * C17600)) + (xAB * (C17600 + (xAB * C17608)))) + C6575;
    const double C1554 = cnst23669 + (xCD * C6579);
    const double cnst23671 = 0.375 * C945;
    const double cnst23672 = 0.375 * C924;
    const double cnst23673 = 0.375 * C819;
    const double cnst23674 = 0.375 * C798;
    const double cnst23675 = 0.375 * C189;
    const double cnst23676 = 0.375 * C168;
    const double cnst23679 = (0.375 * C63) - (0.375 * C40);
    const double cnst23684 =
        ((((cnst23679 + cnst23676) - cnst23675) - cnst23674) + cnst23673) +
        cnst23672;
    const double cnst23688 =
        (((cnst23684 - cnst23671) + (0.75 * C1554)) - (0.75 * C1575)) -
        (0.75 * C1680);
    gx[222] += cnst23688 + (0.75 * C1701);
    const double C1071 = (xCD * C5944) + cnst17112;
    const double C11664 = t[236];
    const double C11665 = t[620];
    const double C5911 = t[139];
    const double C1050 = ((C11664 + (zAB * C11665)) + C5911) + (xCD * C5915);
    const double C315 = cnst18624 + (xCD * C4948);
    const double C10848 = t[361];
    const double C10849 = t[626];
    const double C4915 = t[311];
    const double C294 = ((C10848 + (zAB * C10849)) + C4915) + (xCD * C4919);
    const double cnst23705 =
        ((((cnst23679 - cnst23676) + cnst23675) + (0.75 * C294)) -
         (0.75 * C315)) +
        cnst23674;
    gx[342] +=
        ((((cnst23705 - cnst23673) + cnst23672) - cnst23671) - (0.75 * C1050)) +
        (0.75 * C1071);
    const double C968 = C21769 + (xCD * C21770);
    const double C842 = C21609 + (xCD * C21610);
    const double C212 = C20809 + (xCD * C20810);
    const double C86 = C4654 + (xCD * C20650);
    const double cnst23722 = ((-(0.125 * C44)) - (0.125 * C65)) + (0.25 * C86);
    const double cnst23727 =
        ((((3 * cnst23722) + cnst23561) + cnst23560) - (0.75 * C212)) +
        cnst23559;
    gy[366] +=
        ((((cnst23727 + cnst23558) - (0.75 * C842)) - cnst23557) - cnst23556) +
        (0.75 * C968);
    const double C37561 = t[56];
    const double C970 = C37561 + (xCD * C37562);
    const double C37401 = t[58];
    const double C844 = C37401 + (xCD * C37402);
    const double C36601 = t[61];
    const double C214 = C36601 + (xCD * C36602);
    const double C36441 = t[63];
    const double C88 = C36441 + (xCD * C36442);
    const double cnst23744 = ((-(0.125 * C46)) - (0.125 * C67)) + (0.25 * C88);
    const double cnst23749 =
        ((((3 * cnst23744) + cnst23626) + cnst23625) - (0.75 * C214)) +
        cnst23624;
    gz[366] +=
        ((((cnst23749 + cnst23623) - (0.75 * C844)) - cnst23622) - cnst23621) +
        (0.75 * C970);
    const double cnst16885 = t[122];
    const double C966 = cnst16885 + (xCD * C5807);
    const double cnst16891 = t[124];
    const double C840 = cnst16891 + (xCD * C5641);
    const double cnst16920 = t[131];
    const double C210 = cnst16920 + (xCD * C4811);
    const double cnst16916 = t[129];
    const double C84 = cnst16916 + (xCD * C4645);
    const double cnst23766 = ((-(0.125 * C40)) - (0.125 * C63)) + (0.25 * C84);
    const double cnst23771 =
        ((((3 * cnst23766) + cnst23676) + cnst23675) - (0.75 * C210)) +
        cnst23674;
    gx[366] +=
        ((((cnst23771 + cnst23673) - (0.75 * C840)) - cnst23672) - cnst23671) +
        (0.75 * C966);
    const double C12526 = t[530];
    const double C18176 = t[607];
    const double C18177 = t[585];
    const double C6940 = (C18176 + (zAB * C18177)) + (zAB * C12526);
    const double cnst20302 = t[499];
    const double C1834 = (C6994 + cnst20302) + (yCD * C6940);
    const double C12490 = t[533];
    const double C6911 = (C18112 + (zAB * C18113)) + (zAB * C12490);
    const double C1813 = C6920 + (yCD * C6911);
    const double cnst23784 = cnst19229 * C1708;
    const double cnst23785 = cnst19229 * C1687;
    const double cnst23786 = cnst19229 * C1582;
    const double cnst23787 = cnst19229 * C1561;
    const double cnst23788 = cnst19229 * C1078;
    const double cnst23789 = cnst19229 * C1057;
    const double cnst23790 = cnst19152 * C952;
    const double cnst23791 = cnst19152 * C931;
    const double cnst23792 = cnst19152 * C826;
    const double cnst23793 = cnst19152 * C805;
    const double cnst23794 = cnst19229 * C322;
    const double cnst23795 = cnst19229 * C301;
    const double cnst23796 = cnst19152 * C196;
    const double cnst23797 = cnst19152 * C175;
    const double cnst23802 =
        ((((cnst22653 + cnst23797) - cnst23796) - cnst23795) + cnst23794) +
        cnst23793;
    const double cnst23807 =
        ((((cnst23802 - cnst23792) + cnst23791) - cnst23790) - cnst23789) +
        cnst23788;
    const double cnst23812 =
        ((((cnst23807 - cnst23787) + cnst23786) - cnst23785) + cnst23784) +
        (cnst19225 * C1813);
    gx[193] += cnst23812 - (cnst19225 * C1834);
    const double C17104 = t[327];
    const double C6803 = (C17104 + (yAB * C17991)) + (yAB * C12418);
    const double C22729 = t[66];
    const double C1729 = C22729 + (yCD * C6803);
    const double C15952 = t[706];
    const double C6637 =
        (C15952 + (xAB * C17744)) + (xAB * (C17744 + (xAB * C17752)));
    const double C6646 = t[67];
    const double C1603 = C6646 + (yCD * C6637);
    const double cnst23822 = cnst19229 * C973;
    const double cnst23823 = cnst19229 * C847;
    const double cnst23824 = cnst19229 * C217;
    const double cnst23827 = (cnst22652 + cnst22647) - (cnst19229 * C91);
    const double cnst23832 =
        ((((cnst23827 - cnst23797) - cnst23796) + cnst23824) + cnst23793) +
        cnst23792;
    const double cnst23837 =
        ((((cnst23832 - cnst23823) - cnst23791) - cnst23790) + cnst23822) -
        cnst23787;
    gx[217] += ((((cnst23837 - cnst23786) + (cnst19225 * C1603)) + cnst23785) +
                cnst23784) -
               (cnst19225 * C1729);
    const double C11745 = t[6];
    const double C11746 = t[536];
    const double C5973 = C11745 + (zAB * C11746);
    const double C21929 = t[69];
    const double C1099 = C21929 + (yCD * C5973);
    const double C10929 = t[306];
    const double C10930 = t[542];
    const double C4977 = C10929 + (zAB * C10930);
    const double C4986 = t[70];
    const double C343 = C4986 + (yCD * C4977);
    const double cnst23852 =
        ((((cnst23827 + cnst23797) + cnst23796) - cnst23824) - cnst23795) -
        cnst23794;
    const double cnst23857 =
        ((((cnst23852 + (cnst19225 * C343)) - cnst23793) - cnst23792) +
         cnst23823) -
        cnst23791;
    gx[337] +=
        ((((cnst23857 - cnst23790) + cnst23822) + cnst23789) + cnst23788) -
        (cnst19225 * C1099);
    const double C38653 = t[389];
    const double C1841 = C38653 + (zCD * C6940);
    const double C1820 = C6929 + (zCD * C6911);
    const double cnst23866 = cnst19229 * C1715;
    const double cnst23867 = cnst19229 * C1694;
    const double cnst23868 = cnst19229 * C1589;
    const double cnst23869 = cnst19229 * C1568;
    const double cnst23870 = cnst19229 * C1085;
    const double cnst23871 = cnst19229 * C1064;
    const double cnst23872 = cnst19152 * C959;
    const double cnst23873 = cnst19152 * C938;
    const double cnst23874 = cnst19152 * C833;
    const double cnst23875 = cnst19152 * C812;
    const double cnst23876 = cnst19229 * C329;
    const double cnst23877 = cnst19229 * C308;
    const double cnst23878 = cnst19152 * C203;
    const double cnst23879 = cnst19152 * C182;
    const double cnst23884 =
        ((((cnst22676 + cnst23879) - cnst23878) - cnst23877) + cnst23876) +
        cnst23875;
    const double cnst23889 =
        ((((cnst23884 - cnst23874) + cnst23873) - cnst23872) - cnst23871) +
        cnst23870;
    const double cnst23894 =
        ((((cnst23889 - cnst23869) + cnst23868) - cnst23867) + cnst23866) +
        (cnst19225 * C1820);
    gx[194] += cnst23894 - (cnst19225 * C1841);
    const double cnst18078 = t[265];
    const double C1736 = (C6855 + cnst18078) + (zCD * C6803);
    const double cnst18084 = t[267];
    const double C1610 = (C6689 + cnst18084) + (zCD * C6637);
    const double cnst23899 = cnst19229 * C980;
    const double cnst23900 = cnst19229 * C854;
    const double cnst23901 = cnst19229 * C224;
    const double cnst23904 = (cnst22675 + cnst22673) - (cnst19229 * C98);
    const double cnst23909 =
        ((((cnst23904 - cnst23879) - cnst23878) + cnst23901) + cnst23875) +
        cnst23874;
    const double cnst23914 =
        ((((cnst23909 - cnst23900) - cnst23873) - cnst23872) + cnst23899) -
        cnst23869;
    gx[218] += ((((cnst23914 - cnst23868) + (cnst19225 * C1610)) + cnst23867) +
                cnst23866) -
               (cnst19225 * C1736);
    const double cnst18096 = t[269];
    const double C1106 = (C6025 + cnst18096) + (zCD * C5973);
    const double cnst18100 = t[271];
    const double C350 = (C5029 + cnst18100) + (zCD * C4977);
    const double cnst23927 =
        ((((cnst23904 + cnst23879) + cnst23878) - cnst23901) - cnst23877) -
        cnst23876;
    const double cnst23932 =
        ((((cnst23927 + (cnst19225 * C350)) - cnst23875) - cnst23874) +
         cnst23900) -
        cnst23873;
    gx[338] +=
        ((((cnst23932 - cnst23872) + cnst23899) + cnst23871) + cnst23870) -
        (cnst19225 * C1106);
    const double C22861 = t[498];
    const double C1829 = C22861 + (xCD * C22862);
    const double C1808 = (C6994 + cnst22757) + (xCD * C22834);
    const double cnst23941 = cnst19229 * C1703;
    const double cnst23942 = cnst19229 * C1682;
    const double cnst23943 = cnst19229 * C1577;
    const double cnst23944 = cnst19229 * C1556;
    const double cnst23945 = cnst19229 * C1073;
    const double cnst23946 = cnst19229 * C1052;
    const double cnst23947 = cnst19152 * C947;
    const double cnst23948 = cnst19152 * C926;
    const double cnst23949 = cnst19152 * C821;
    const double cnst23950 = cnst19152 * C800;
    const double cnst23951 = cnst19229 * C317;
    const double cnst23952 = cnst19229 * C296;
    const double cnst23953 = cnst19152 * C191;
    const double cnst23954 = cnst19152 * C170;
    const double cnst23959 =
        ((((cnst22970 + cnst23954) - cnst23953) - cnst23952) + cnst23951) +
        cnst23950;
    const double cnst23964 =
        ((((cnst23959 - cnst23949) + cnst23948) - cnst23947) - cnst23946) +
        cnst23945;
    const double cnst23969 =
        ((((cnst23964 - cnst23944) + cnst23943) - cnst23942) + cnst23941) +
        (cnst19225 * C1808);
    gy[192] += cnst23969 - (cnst19225 * C1829);
    const double C1724 = C22729 + (xCD * C22730);
    const double C1598 = C6646 + (xCD * C22570);
    const double cnst23974 = cnst19229 * C968;
    const double cnst23975 = cnst19229 * C842;
    const double cnst23976 = cnst19229 * C212;
    const double cnst23979 = (cnst22969 + cnst22967) - (cnst19229 * C86);
    const double cnst23984 =
        ((((cnst23979 - cnst23954) - cnst23953) + cnst23976) + cnst23950) +
        cnst23949;
    const double cnst23989 =
        ((((cnst23984 - cnst23975) - cnst23948) - cnst23947) + cnst23974) -
        cnst23944;
    gy[216] += ((((cnst23989 - cnst23943) + (cnst19225 * C1598)) + cnst23942) +
                cnst23941) -
               (cnst19225 * C1724);
    const double C1094 = C21929 + (xCD * C21930);
    const double C338 = C4986 + (xCD * C20970);
    const double cnst24002 =
        ((((cnst23979 + cnst23954) + cnst23953) - cnst23976) - cnst23952) -
        cnst23951;
    const double cnst24007 =
        ((((cnst24002 + (cnst19225 * C338)) - cnst23950) - cnst23949) +
         cnst23975) -
        cnst23948;
    gy[336] +=
        ((((cnst24007 - cnst23947) + cnst23974) + cnst23946) + cnst23945) -
        (cnst19225 * C1094);
    const double C1831 = C38653 + (xCD * C38654);
    const double C1810 = (C7021 + cnst22835) + (xCD * C38626);
    const double cnst24016 = cnst19229 * C1705;
    const double cnst24017 = cnst19229 * C1684;
    const double cnst24018 = cnst19229 * C1579;
    const double cnst24019 = cnst19229 * C1558;
    const double cnst24020 = cnst19229 * C1075;
    const double cnst24021 = cnst19229 * C1054;
    const double cnst24022 = cnst19152 * C949;
    const double cnst24023 = cnst19152 * C928;
    const double cnst24024 = cnst19152 * C823;
    const double cnst24025 = cnst19152 * C802;
    const double cnst24026 = cnst19229 * C319;
    const double cnst24027 = cnst19229 * C298;
    const double cnst24028 = cnst19152 * C193;
    const double cnst24029 = cnst19152 * C172;
    const double cnst24034 =
        ((((cnst22993 + cnst24029) - cnst24028) - cnst24027) + cnst24026) +
        cnst24025;
    const double cnst24039 =
        ((((cnst24034 - cnst24024) + cnst24023) - cnst24022) - cnst24021) +
        cnst24020;
    const double cnst24044 =
        ((((cnst24039 - cnst24019) + cnst24018) - cnst24017) + cnst24016) +
        (cnst19225 * C1810);
    gz[192] += cnst24044 - (cnst19225 * C1831);
    const double C38521 = t[264];
    const double C1726 = C38521 + (xCD * C38522);
    const double C38361 = t[266];
    const double C1600 = C38361 + (xCD * C38362);
    const double cnst24049 = cnst19229 * C970;
    const double cnst24050 = cnst19229 * C844;
    const double cnst24051 = cnst19229 * C214;
    const double cnst24054 = (cnst22992 + cnst22990) - (cnst19229 * C88);
    const double cnst24059 =
        ((((cnst24054 - cnst24029) - cnst24028) + cnst24051) + cnst24025) +
        cnst24024;
    const double cnst24064 =
        ((((cnst24059 - cnst24050) - cnst24023) - cnst24022) + cnst24049) -
        cnst24019;
    gz[216] += ((((cnst24064 - cnst24018) + (cnst19225 * C1600)) + cnst24017) +
                cnst24016) -
               (cnst19225 * C1726);
    const double C37721 = t[268];
    const double C1096 = C37721 + (xCD * C37722);
    const double C36761 = t[270];
    const double C340 = C36761 + (xCD * C36762);
    const double cnst24077 =
        ((((cnst24054 + cnst24029) + cnst24028) - cnst24051) - cnst24027) -
        cnst24026;
    const double cnst24082 =
        ((((cnst24077 + (cnst19225 * C340)) - cnst24025) - cnst24024) +
         cnst24050) -
        cnst24023;
    gz[336] +=
        ((((cnst24082 - cnst24022) + cnst24049) + cnst24021) + cnst24020) -
        (cnst19225 * C1096);
    const double C1827 = cnst20971 + (xCD * C6940);
    const double C57502 = t[340];
    const double C88931 = t[461];
    const double cnst19349 = t[397];
    const double C12480 =
        (((C57502 * cnst4) - ((cnst19349 + (C18112 * C88834)) * cnst4)) -
         C88931) +
        (zAB * C18097);
    const double C6907 = t[396];
    const double C1806 = ((C12480 + (zAB * C12481)) + C6907) + (xCD * C6911);
    const double cnst24099 = cnst19229 * C1701;
    const double cnst24100 = cnst19229 * C1680;
    const double cnst24101 = cnst19229 * C1575;
    const double cnst24102 = cnst19229 * C1554;
    const double cnst24103 = cnst19229 * C1071;
    const double cnst24104 = cnst19229 * C1050;
    const double cnst24105 = cnst19152 * C945;
    const double cnst24106 = cnst19152 * C924;
    const double cnst24107 = cnst19152 * C819;
    const double cnst24108 = cnst19152 * C798;
    const double cnst24109 = cnst19229 * C315;
    const double cnst24110 = cnst19229 * C294;
    const double cnst24111 = cnst19152 * C189;
    const double cnst24112 = cnst19152 * C168;
    const double cnst24117 =
        ((((cnst23069 + cnst24112) - cnst24111) - cnst24110) + cnst24109) +
        cnst24108;
    const double cnst24122 =
        ((((cnst24117 - cnst24107) + cnst24106) - cnst24105) - cnst24104) +
        cnst24103;
    const double cnst24127 =
        ((((cnst24122 - cnst24102) + cnst24101) - cnst24100) + cnst24099) +
        (cnst19225 * C1806);
    gx[192] += cnst24127 - (cnst19225 * C1827);
    const double C1722 = (xCD * C6803) + cnst16934;
    const double C1596 = cnst18588 + (xCD * C6637);
    const double cnst24132 = cnst19229 * C966;
    const double cnst24133 = cnst19229 * C840;
    const double cnst24134 = cnst19229 * C210;
    const double cnst24137 = (cnst23068 + cnst23027) - (cnst19229 * C84);
    const double cnst24142 =
        ((((cnst24137 - cnst24112) - cnst24111) + cnst24134) + cnst24108) +
        cnst24107;
    const double cnst24147 =
        ((((cnst24142 - cnst24133) - cnst24106) - cnst24105) + cnst24132) -
        cnst24102;
    gx[216] += ((((cnst24147 - cnst24101) + (cnst19225 * C1596)) + cnst24100) +
                cnst24099) -
               (cnst19225 * C1722);
    const double C1092 = (xCD * C5973) + cnst16957;
    const double C336 = cnst18602 + (xCD * C4977);
    const double cnst24160 =
        ((((cnst24137 + cnst24112) + cnst24111) - cnst24134) - cnst24110) -
        cnst24109;
    const double cnst24165 =
        ((((cnst24160 + (cnst19225 * C336)) - cnst24108) - cnst24107) +
         cnst24133) -
        cnst24106;
    gx[336] +=
        ((((cnst24165 - cnst24105) + cnst24132) + cnst24104) + cnst24103) -
        (cnst19225 * C1092);
    const double C28354 = t[421];
    const double C34032 = t[427];
    const double C34033 = t[42];
    const double C22890 = (C34032 + (zAB * C34033)) + (zAB * C28354);
    const double cnst24199 =
        (((cnst22186 - (0.125 * C184)) - (0.125 * C205)) + (0.25 * C226)) +
        (0.25 * C310);
    const double cnst24203 =
        (((cnst24199 + (0.25 * C331)) - (0.5 * C352)) - (0.125 * C814)) -
        (0.125 * C835);
    const double cnst24207 =
        (((cnst24203 + (0.25 * C856)) - (0.125 * C940)) - (0.125 * C961)) +
        (0.25 * C982);
    const double cnst24211 =
        (((cnst24207 + (0.25 * C1066)) + (0.25 * C1087)) - (0.5 * C1108)) +
        (0.25 * C1570);
    const double cnst24215 =
        (((cnst24211 + (0.25 * C1591)) - (0.5 * C1612)) + (0.25 * C1696)) +
        (0.25 * C1717);
    const double cnst19801 = t[430];
    gy[188] += (((cnst24215 - (0.5 * C1738)) - (0.5 * C1822)) - (0.5 * C1843)) +
               ((C7047 + cnst19801) + (zCD * C22890));
    const double C44146 = t[408];
    const double C49824 = t[413];
    const double C49825 = t[1181];
    const double C38682 = (C49824 + (zAB * C49825)) + (zAB * C44146);
    const double cnst24248 =
        (((cnst22217 - (0.125 * C179)) - (0.125 * C200)) + (0.25 * C221)) +
        (0.25 * C305);
    const double cnst24252 =
        (((cnst24248 + (0.25 * C326)) - (0.5 * C347)) - (0.125 * C809)) -
        (0.125 * C830);
    const double cnst24256 =
        (((cnst24252 + (0.25 * C851)) - (0.125 * C935)) - (0.125 * C956)) +
        (0.25 * C977);
    const double cnst24260 =
        (((cnst24256 + (0.25 * C1061)) + (0.25 * C1082)) - (0.5 * C1103)) +
        (0.25 * C1565);
    const double cnst24264 =
        (((cnst24260 + (0.25 * C1586)) - (0.5 * C1607)) + (0.25 * C1691)) +
        (0.25 * C1712);
    const double C38691 = t[429];
    gz[187] += (((cnst24264 - (0.5 * C1733)) - (0.5 * C1817)) - (0.5 * C1838)) +
               (C38691 + (yCD * C38682));
    const double cnst24295 =
        (((cnst22394 - (0.125 * C177)) - (0.125 * C198)) + (0.25 * C219)) +
        (0.25 * C303);
    const double cnst24299 =
        (((cnst24295 + (0.25 * C324)) - (0.5 * C345)) - (0.125 * C807)) -
        (0.125 * C828);
    const double cnst24303 =
        (((cnst24299 + (0.25 * C849)) - (0.125 * C933)) - (0.125 * C954)) +
        (0.25 * C975);
    const double cnst24307 =
        (((cnst24303 + (0.25 * C1059)) + (0.25 * C1080)) - (0.5 * C1101)) +
        (0.25 * C1563);
    const double cnst24311 =
        (((cnst24307 + (0.25 * C1584)) - (0.5 * C1605)) + (0.25 * C1689)) +
        (0.25 * C1710);
    gy[187] += (((cnst24311 - (0.5 * C1731)) - (0.5 * C1815)) - (0.5 * C1836)) +
               ((yCD * C22890) + cnst20085);
    const double C57744 = t[394];
    const double C89859 = t[1757];
    const double cnst13834 = t[1180];
    const double cnst24324 =
        ((4 * C89859) - (((C57744 * de) + (C49824 * C88836)) * cnst4)) +
        cnst13834;
    const double C81879 = t[412];
    const double C86904 = t[393];
    const double C89993 = t[1177];
    const double cnst24331 =
        ((2.5 * cnst13834) - (((C86904 * de) + (C81879 * C88836)) * cnst4)) +
        C89993;
    const double C101004 = t[120];
    const double C101204 = t[398];
    const double C101300 = t[1659];
    const double C86878 = t[411];
    const double C88407 = t[48];
    const double C98939 = t[416];
    const double C88351 = ((C101204 - ((C86878 * C88407) * cnst12)) -
                           ((C98939 * C101004) * cnst40)) +
                          ((3 * C101300) * cnst12);
    const double C86730 = t[876];
    const double C88345 = t[392];
    const double C86910 = (((3 * C86730) * cnst4) -
                           (((C88345 * de) + (C86878 * C88836)) * cnst4)) -
                          ((C88351 * p) * cnst4);
    const double C49857 = t[414];
    const double C44163 =
        (cnst24324 - (((cnst24331 - ((C86910 * p) * cnst4)) * p) * cnst4)) +
        (zAB * C49857);
    const double cnst24380 =
        (((cnst22439 - (0.125 * C186)) - (0.125 * C207)) + (0.25 * C228)) +
        (0.25 * C312);
    const double cnst24384 =
        (((cnst24380 + (0.25 * C333)) - (0.5 * C354)) - (0.125 * C816)) -
        (0.125 * C837);
    const double cnst24388 =
        (((cnst24384 + (0.25 * C858)) - (0.125 * C942)) - (0.125 * C963)) +
        (0.25 * C984);
    const double cnst24392 =
        (((cnst24388 + (0.25 * C1068)) + (0.25 * C1089)) - (0.5 * C1110)) +
        (0.25 * C1572);
    const double cnst24396 =
        (((cnst24392 + (0.25 * C1593)) - (0.5 * C1614)) + (0.25 * C1698)) +
        (0.25 * C1719);
    const double C44164 = t[415];
    const double C6965 = t[395];
    gz[188] += (((cnst24396 - (0.5 * C1740)) - (0.5 * C1824)) - (0.5 * C1845)) +
               (((C44163 + (zAB * C44164)) + C6965) + (zCD * C38682));
    const double C18240 = t[385];
    const double C6969 = (C18240 + (zAB * C18241)) + (zAB * C12562);
    const double cnst24429 =
        (((cnst23538 - (0.125 * C175)) - (0.125 * C196)) + (0.25 * C217)) +
        (0.25 * C301);
    const double cnst24433 =
        (((cnst24429 + (0.25 * C322)) - (0.5 * C343)) - (0.125 * C805)) -
        (0.125 * C826);
    const double cnst24437 =
        (((cnst24433 + (0.25 * C847)) - (0.125 * C931)) - (0.125 * C952)) +
        (0.25 * C973);
    const double cnst24441 =
        (((cnst24437 + (0.25 * C1057)) + (0.25 * C1078)) - (0.5 * C1099)) +
        (0.25 * C1561);
    const double cnst24445 =
        (((cnst24441 + (0.25 * C1582)) - (0.5 * C1603)) + (0.25 * C1687)) +
        (0.25 * C1708);
    const double C22889 = t[386];
    gx[187] += (((cnst24445 - (0.5 * C1729)) - (0.5 * C1813)) - (0.5 * C1834)) +
               (C22889 + (yCD * C6969));
    const double cnst24476 =
        (((cnst23603 - (0.125 * C182)) - (0.125 * C203)) + (0.25 * C224)) +
        (0.25 * C308);
    const double cnst24480 =
        (((cnst24476 + (0.25 * C329)) - (0.5 * C350)) - (0.125 * C812)) -
        (0.125 * C833);
    const double cnst24484 =
        (((cnst24480 + (0.25 * C854)) - (0.125 * C938)) - (0.125 * C959)) +
        (0.25 * C980);
    const double cnst24488 =
        (((cnst24484 + (0.25 * C1064)) + (0.25 * C1085)) - (0.5 * C1106)) +
        (0.25 * C1568);
    const double cnst24492 =
        (((cnst24488 + (0.25 * C1589)) - (0.5 * C1610)) + (0.25 * C1694)) +
        (0.25 * C1715);
    const double cnst20381 = t[502];
    gx[188] += (((cnst24492 - (0.5 * C1736)) - (0.5 * C1820)) - (0.5 * C1841)) +
               ((C7021 + cnst20381) + (zCD * C6969));
    const double cnst24523 =
        (((cnst23722 - (0.125 * C170)) - (0.125 * C191)) + (0.25 * C212)) +
        (0.25 * C296);
    const double cnst24527 =
        (((cnst24523 + (0.25 * C317)) - (0.5 * C338)) - (0.125 * C800)) -
        (0.125 * C821);
    const double cnst24531 =
        (((cnst24527 + (0.25 * C842)) - (0.125 * C926)) - (0.125 * C947)) +
        (0.25 * C968);
    const double cnst24535 =
        (((cnst24531 + (0.25 * C1052)) + (0.25 * C1073)) - (0.5 * C1094)) +
        (0.25 * C1556);
    const double cnst24539 =
        (((cnst24535 + (0.25 * C1577)) - (0.5 * C1598)) + (0.25 * C1682)) +
        (0.25 * C1703);
    gy[186] += (((cnst24539 - (0.5 * C1724)) - (0.5 * C1808)) - (0.5 * C1829)) +
               (C22889 + (xCD * C22890));
    const double cnst24570 =
        (((cnst23744 - (0.125 * C172)) - (0.125 * C193)) + (0.25 * C214)) +
        (0.25 * C298);
    const double cnst24574 =
        (((cnst24570 + (0.25 * C319)) - (0.5 * C340)) - (0.125 * C802)) -
        (0.125 * C823);
    const double cnst24578 =
        (((cnst24574 + (0.25 * C844)) - (0.125 * C928)) - (0.125 * C949)) +
        (0.25 * C970);
    const double cnst24582 =
        (((cnst24578 + (0.25 * C1054)) + (0.25 * C1075)) - (0.5 * C1096)) +
        (0.25 * C1558);
    const double cnst24586 =
        (((cnst24582 + (0.25 * C1579)) - (0.5 * C1600)) + (0.25 * C1684)) +
        (0.25 * C1705);
    const double C38681 = t[501];
    gz[186] += (((cnst24586 - (0.5 * C1726)) - (0.5 * C1810)) - (0.5 * C1831)) +
               (C38681 + (xCD * C38682));
    const double cnst24617 =
        (((cnst23766 - (0.125 * C168)) - (0.125 * C189)) + (0.25 * C210)) +
        (0.25 * C294);
    const double cnst24621 =
        (((cnst24617 + (0.25 * C315)) - (0.5 * C336)) - (0.125 * C798)) -
        (0.125 * C819);
    const double cnst24625 =
        (((cnst24621 + (0.25 * C840)) - (0.125 * C924)) - (0.125 * C945)) +
        (0.25 * C966);
    const double cnst24629 =
        (((cnst24625 + (0.25 * C1050)) + (0.25 * C1071)) - (0.5 * C1092)) +
        (0.25 * C1554);
    const double cnst24633 =
        (((cnst24629 + (0.25 * C1575)) - (0.5 * C1596)) + (0.25 * C1680)) +
        (0.25 * C1701);
    gx[186] += (((cnst24633 - (0.5 * C1722)) - (0.5 * C1806)) - (0.5 * C1827)) +
               ((xCD * C6969) + cnst19378);
}
