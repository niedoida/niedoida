/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2221_4_5(const double ae,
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
    const double C33480 = t[744];
    const double C33969 = t[429];
    const double zAB = t[4];
    const double C28318 = C33969 + (zAB * C33480);
    const double C33472 = t[746];
    const double C34312 = t[2287];
    const double C28584 = C34312 + (zAB * C33472);
    const double xAB = t[3];
    const double C23182 = C28584 + (xAB * C28318);
    const double C23181 = t[453];
    const double xCD = t[12];
    const double C2081 = C23181 + (xCD * C23182);
    const double cnst21352 = 1.5 * C2081;
    const double C33416 = t[626];
    const double C33905 = t[26];
    const double C28282 = C33905 + (zAB * C33416);
    const double C33408 = t[317];
    const double C34280 = t[326];
    const double C28552 = C34280 + (zAB * C33408);
    const double C23154 = C28552 + (xAB * C28282);
    const double C88834 = t[29];
    const double C89583 = t[319];
    const double cnst12223 = t[623];
    const double cnst3 = t[7];
    const double C33400 = (cnst12223 - ((C33416 * C88834) * cnst3)) - C89583;
    const double C89586 = t[327];
    const double cnst15994 = t[25];
    const double C33889 = (cnst15994 - ((C33905 * C88834) * cnst3)) - C89586;
    const double C28273 = C33889 + (zAB * C33400);
    const double C33392 = t[628];
    const double C89307 = t[49];
    const double C89308 = t[324];
    const double C89527 = t[1846];
    const double C28544 =
        (((C89307 - ((C34280 * C88834) * cnst3)) + C89308) - C89527) +
        (zAB * C33392);
    const double C2060 = (C28544 + (xAB * C28273)) + (xCD * C23154);
    const double C1325 = t[510];
    const double cnst21371 = 0.75 * C1325;
    const double C1304 = t[519];
    const double cnst21372 = 0.75 * C1304;
    const double C569 = t[521];
    const double cnst21373 = 0.75 * C569;
    const double C548 = t[539];
    const double cnst21374 = 0.75 * C548;
    const double cnst21378 =
        (((cnst21373 - cnst21374) - cnst21372) + cnst21371) + (1.5 * C2060);
    gy[207] += cnst21378 - cnst21352;
    gx[208] += cnst21378 - cnst21352;
    const double C32392 = t[1640];
    const double C32897 = t[1527];
    const double C27538 = C32897 + (zAB * C32392);
    const double C27800 = t[489];
    const double C22250 = C27800 + (xAB * C27538);
    const double C22249 = t[703];
    const double C1346 = C22249 + (xCD * C22250);
    const double cnst21382 = 1.5 * C1346;
    const double C31234 = t[1598];
    const double C31745 = t[284];
    const double C26722 = C31745 + (zAB * C31234);
    const double C31226 = t[705];
    const double C32056 = t[293];
    const double C21290 = (C32056 + (zAB * C31226)) + (xAB * C26722);
    const double C21289 = t[718];
    const double C590 = C21289 + (xCD * C21290);
    const double cnst21391 =
        (((1.5 * C590) - (cnst21373 + cnst21374)) + cnst21372) + cnst21371;
    gy[351] += cnst21391 - cnst21382;
    gx[352] += cnst21391 - cnst21382;
    const double C29880 = t[609];
    const double C24782 = C28584 + (zAB * C29880);
    const double C24781 = t[455];
    const double C3341 = C24781 + (xCD * C24782);
    const double cnst21394 = 1.5 * C3341;
    const double C29848 = t[614];
    const double C24754 = C28552 + (zAB * C29848);
    const double C29840 = t[629];
    const double C3320 = (C28544 + (zAB * C29840)) + (xCD * C24754);
    const double C3215 = t[540];
    const double cnst21399 = 0.75 * C3215;
    const double C3194 = t[541];
    const double cnst21400 = 0.75 * C3194;
    const double C3089 = t[542];
    const double cnst21401 = 0.75 * C3089;
    const double C3068 = t[543];
    const double cnst21402 = 0.75 * C3068;
    const double cnst21406 =
        (((cnst21401 - cnst21402) - cnst21400) + cnst21399) + (1.5 * C3320);
    gy[267] += cnst21406 - cnst21394;
    gx[268] += cnst21406 - cnst21394;
    const double C29777 = t[500];
    const double C29778 = t[41];
    const double yAB = t[14];
    const double C24650 = C29777 + (yAB * C29778);
    const double C24649 = t[722];
    const double C3236 = C24649 + (xCD * C24650);
    const double cnst21409 = 1.5 * C3236;
    const double C35262 = t[280];
    const double C24490 =
        (C32056 + (xAB * C31745)) + (xAB * (C31745 + (xAB * C35262)));
    const double C24489 = t[724];
    const double C3110 = C24489 + (xCD * C24490);
    const double cnst21418 =
        (((1.5 * C3110) - (cnst21401 + cnst21402)) + cnst21400) + cnst21399;
    gy[291] += cnst21418 - cnst21409;
    gx[292] += cnst21418 - cnst21409;
    const double C67700 = t[2606];
    const double C73813 = t[2648];
    const double C88835 = t[19];
    const double C88836 = t[115];
    const double C89476 = t[2656];
    const double cnst14081 = t[1728];
    const double cnst18362 = t[494];
    const double p = t[8];
    const double C67671 =
        ((cnst14081 - ((C67700 * C88835) * cnst3)) + (4 * cnst18362)) -
        (((-(((C73813 * C88836) + C89476) * cnst3)) * p) * cnst3);
    const double C27430 = t[459];
    const double C32705 = t[420];
    const double C32736 = t[1101];
    const double C21814 =
        ((yAB * C32705) - (((C32736 * C88834) + (C67671 * p)) * cnst3)) +
        (yAB * C27430);
    const double C21823 = t[792];
    const double C5859 = t[1071];
    const double yCD = t[13];
    const double C1017 = (C21814 - C5859) + (yCD * C21823);
    const double C31552 = t[34];
    const double C32448 = t[668];
    const double C32456 = t[62];
    const double C5693 = t[1074];
    const double cnst21442 =
        ((C31552 + (xAB * C32448)) + (xAB * (C32448 + (xAB * C32456)))) - C5693;
    const double C21663 = t[795];
    const double C891 = cnst21442 + (yCD * C21663);
    const double C20863 = t[801];
    const double C26613 = t[36];
    const double C26614 = t[458];
    const double C4863 = t[1079];
    const double C261 = ((C26613 + (yAB * C26614)) - C4863) + (yCD * C20863);
    const double C65083 = t[797];
    const double C72110 = t[532];
    const double C89458 = t[560];
    const double cnst21195 = t[1083];
    const double C65039 =
        (cnst21195 - ((C65083 * C88835) * cnst3)) -
        (((-(((C72110 * C88836) + C89458) * cnst3)) * p) * cnst3);
    const double C31327 = t[67];
    const double C31328 = t[1114];
    const double C31293 =
        (((2 * C31328) * cnst3) - ((C31327 * C88834) * cnst3)) -
        ((C65039 * p) * cnst3);
    const double C31294 = t[68];
    const double C31302 = t[65];
    const double C20694 =
        (C31293 + (xAB * C31294)) + (xAB * (C31294 + (xAB * C31302)));
    const double C20703 = t[798];
    const double C4697 = t[1082];
    const double C135 = (C20694 - C4697) + (yCD * C20703);
    const double cnst16694 = t[165];
    gy[370] +=
        (((cnst16694 * C135) - (cnst16694 * C261)) - (cnst16694 * C891)) +
        (cnst16694 * C1017);
    const double C55379 = t[407];
    const double C61587 = t[309];
    const double C88603 = t[1283];
    const double C88772 = t[340];
    const double C16944 =
        ((4 * C88603) - ((C55379 * C88835) * cnst3)) -
        (((-(((C61587 * C88836) + C88772) * cnst3)) * p) * cnst3);
    const double C11656 = t[1824];
    const double C16945 = t[408];
    const double C5888 = (C16944 + (yAB * C16945)) + (yAB * C11656);
    const double C11584 = t[1828];
    const double C16784 = t[973];
    const double C16817 = t[412];
    const double C88557 = t[976];
    const double C5796 =
        ((yAB * C16817) - (((C16784 * C88836) + C88557) * cnst3)) +
        (yAB * C11584);
    const double C1036 = C5796 + (yCD * C5888);
    const double cnst21488 = cnst16694 * C1036;
    const double C15792 = t[1295];
    const double C16688 = t[1291];
    const double C16696 = t[1284];
    const double C5722 =
        (C15792 + (xAB * C16688)) + (xAB * (C16688 + (xAB * C16696)));
    const double C15664 = t[2231];
    const double C16560 = t[1684];
    const double C16568 = t[411];
    const double C910 =
        ((C15664 + (xAB * C16560)) + (xAB * (C16560 + (xAB * C16568)))) +
        (yCD * C5722);
    const double C10839 = t[2228];
    const double C10840 = t[1842];
    const double C4892 = C10839 + (yAB * C10840);
    const double C10767 = t[2232];
    const double C10768 = t[1844];
    const double C280 = (C10767 + (yAB * C10768)) + (yCD * C4892);
    const double C20728 = t[1105];
    const double C149 = C20694 + (xCD * C20728);
    const double cnst20824 = t[981];
    const double cnst21502 = cnst20824 * C149;
    const double cnst21505 =
        ((3 * cnst21502) - (cnst16694 * C280)) - (cnst16694 * C910);
    gx[364] += cnst21505 + cnst21488;
    gy[363] += cnst21488 + cnst21505;
    const double C27582 = t[2254];
    const double C27583 = t[637];
    const double C21983 = C27582 + (zAB * C27583);
    const double C27528 = t[2257];
    const double C27529 = t[695];
    const double C21929 = C27528 + (zAB * C27529);
    const double zCD = t[2];
    const double C1150 = C21929 + (zCD * C21983);
    const double cnst21509 = 1.5 * C1150;
    const double C1019 = t[993];
    const double cnst21510 = 0.75 * C1019;
    const double C893 = t[994];
    const double cnst21511 = 0.75 * C893;
    const double C26766 = t[1706];
    const double C26767 = t[659];
    const double C21023 = C26766 + (zAB * C26767);
    const double C26712 = t[1746];
    const double C26713 = t[708];
    const double C20969 = C26712 + (zAB * C26713);
    const double C394 = C20969 + (zCD * C21023);
    const double C268 = t[1002];
    const double cnst21516 = 0.75 * C268;
    const double C142 = t[1005];
    const double cnst21517 = 0.75 * C142;
    const double cnst21521 =
        cnst21510 + (cnst21511 + ((1.5 * C394) - (cnst21516 + cnst21517)));
    gy[341] += cnst21521 - cnst21509;
    gz[340] += cnst21521 - cnst21509;
    const double C28255 = t[544];
    const double C32976 = t[2253];
    const double C33858 = t[358];
    const double C22783 = (C32976 + (yAB * C33858)) + (yAB * C28255);
    const double C33528 = t[81];
    const double C33768 = t[1810];
    const double C28201 = C33768 + (yAB * C33528);
    const double C32880 = t[2256];
    const double C22729 = (C32880 + (yAB * C33768)) + (yAB * C28201);
    const double C1780 = C22729 + (zCD * C22783);
    const double cnst21528 = 1.5 * C1780;
    const double C31824 = t[1705];
    const double C33616 = t[298];
    const double C33624 = t[46];
    const double C22623 =
        (C31824 + (xAB * C33616)) + (xAB * (C33616 + (xAB * C33624)));
    const double C31728 = t[1736];
    const double C33520 = t[1715];
    const double C22569 =
        (C31728 + (xAB * C33520)) + (xAB * (C33520 + (xAB * C33528)));
    const double C1654 = C22569 + (zCD * C22623);
    const double cnst21540 =
        (((cnst21516 - cnst21517) - cnst21511) + cnst21510) + (1.5 * C1654);
    gz[220] += cnst21540 - cnst21528;
    gy[221] += cnst21540 - cnst21528;
    const double C23200 = t[447];
    const double C2095 = C23200 + (zCD * C23182);
    const double cnst21542 = 1.5 * C2095;
    const double C23172 = t[58];
    const double C2074 = C23172 + (zCD * C23154);
    const double C1339 = t[546];
    const double cnst21545 = 0.75 * C1339;
    const double C1318 = t[547];
    const double cnst21546 = 0.75 * C1318;
    const double C583 = t[548];
    const double cnst21547 = 0.75 * C583;
    const double C562 = t[549];
    const double cnst21548 = 0.75 * C562;
    const double cnst21552 =
        (((cnst21547 - cnst21548) - cnst21546) + cnst21545) + (1.5 * C2074);
    gy[209] += cnst21552 - cnst21542;
    gz[208] += cnst21552 - cnst21542;
    const double C89190 = t[1641];
    const double C89231 = t[1514];
    const double C89575 = t[1547];
    const double cnst4591 = t[1528];
    const double C32929 = ((C89190 - (C88836 * cnst4591)) + C89231) - C89575;
    const double C89557 = t[1529];
    const double cnst4840 = t[1639];
    const double C27556 =
        C32929 + (zAB * ((cnst4840 - ((C32392 * C88836) * cnst3)) - C89557));
    const double C32384 = t[1593];
    const double cnst2 = t[6];
    const double cnst21565 = C32384 * cnst2;
    const double C33208 = t[1492];
    const double C89257 = t[1491];
    const double C89582 = t[1507];
    const double C33224 =
        ((cnst21565 - ((C33208 * C88836) * cnst3)) + C89257) - C89582;
    const double C89117 = t[1592];
    const double C89556 = t[1493];
    const double cnst4843 = t[1642];
    const double C22268 =
        (C33224 + (zAB * ((C89117 - (C88836 * cnst4843)) - C89556))) +
        (xAB * C27556);
    const double C1360 = C22268 + (zCD * C22250);
    const double cnst21570 = 1.5 * C1360;
    const double C89501 = t[286];
    const double cnst4743 = t[1597];
    const double C31268 = (cnst4743 - ((C31234 * C88836) * cnst3)) - C89501;
    const double C31777 = t[94];
    const double C26740 = C31777 + (zAB * C31268);
    const double C89500 = t[294];
    const double cnst12294 = t[657];
    const double C31260 = (cnst12294 - ((C31226 * C88836) * cnst3)) - C89500;
    const double C89160 = t[706];
    const double C89166 = t[202];
    const double C89536 = t[1730];
    const double C32072 =
        ((C89160 - ((C32056 * C88836) * cnst3)) + C89166) - C89536;
    const double C604 =
        ((C32072 + (zAB * C31260)) + (xAB * C26740)) + (zCD * C21290);
    const double cnst21589 =
        (((1.5 * C604) - (cnst21547 + cnst21548)) + cnst21546) + cnst21545;
    gy[353] += cnst21589 - cnst21570;
    gz[352] += cnst21589 - cnst21570;
    const double C24800 = t[448];
    const double C3355 = C24800 + (zCD * C24782);
    const double cnst21591 = 1.5 * C3355;
    const double C24772 = t[61];
    const double C3334 = C24772 + (zCD * C24754);
    const double C3229 = t[550];
    const double cnst21594 = 0.75 * C3229;
    const double C3208 = t[551];
    const double cnst21595 = 0.75 * C3208;
    const double C3103 = t[552];
    const double cnst21596 = 0.75 * C3103;
    const double C3082 = t[553];
    const double cnst21597 = 0.75 * C3082;
    const double cnst21601 =
        (((cnst21596 - cnst21597) - cnst21595) + cnst21594) + (1.5 * C3334);
    gy[269] += cnst21601 - cnst21591;
    gz[268] += cnst21601 - cnst21591;
    const double C35045 = t[1577];
    const double C35292 = t[1570];
    const double C3250 =
        ((C33224 + (yAB * C35045)) + (yAB * (C35045 + (yAB * C35292)))) +
        (zCD * C24650);
    const double cnst21606 = 1.5 * C3250;
    const double C3124 =
        ((C32072 + (xAB * C31777)) + (xAB * (C31777 + (xAB * C35292)))) +
        (zCD * C24490);
    const double cnst21615 =
        (((1.5 * C3124) - (cnst21596 + cnst21597)) + cnst21595) + cnst21594;
    gy[293] += cnst21615 - cnst21606;
    gz[292] += cnst21615 - cnst21606;
    const double C44029 = t[100];
    const double C48736 = t[2326];
    const double C49620 = t[2324];
    const double C38549 = (C48736 + (yAB * C49620)) + (yAB * C44029);
    const double C43957 = t[106];
    const double C48608 = t[2331];
    const double C49500 = t[2329];
    const double C38493 = (C48608 + (yAB * C49500)) + (yAB * C43957);
    const double C1754 = C38493 + (yCD * C38549);
    const double cnst21621 = 1.5 * C1754;
    const double C47584 = t[2389];
    const double C49376 = t[2386];
    const double C49384 = t[99];
    const double C38389 =
        (C47584 + (xAB * C49376)) + (xAB * (C49376 + (xAB * C49384)));
    const double C47456 = t[1356];
    const double C49248 = t[1352];
    const double C49256 = t[105];
    const double C38333 =
        (C47456 + (xAB * C49248)) + (xAB * (C49248 + (xAB * C49256)));
    const double C1628 = C38333 + (yCD * C38389);
    const double C998 = t[565];
    const double cnst21630 = 0.75 * C998;
    const double C872 = t[567];
    const double cnst21631 = 0.75 * C872;
    const double C242 = t[570];
    const double cnst21632 = 0.75 * C242;
    const double C116 = t[572];
    const double cnst21633 = 0.75 * C116;
    const double cnst21637 =
        (((cnst21632 - cnst21633) - cnst21631) + cnst21630) + (1.5 * C1628);
    gz[211] += cnst21637 - cnst21621;
    gy[212] += cnst21637 - cnst21621;
    const double C43356 = t[2327];
    const double C43357 = t[866];
    const double C37749 = C43356 + (zAB * C43357);
    const double C43284 = t[2332];
    const double C43285 = t[875];
    const double C37693 = C43284 + (zAB * C43285);
    const double C1124 = C37693 + (yCD * C37749);
    const double cnst21641 = 1.5 * C1124;
    const double C42540 = t[2390];
    const double C42541 = t[883];
    const double C36789 = C42540 + (zAB * C42541);
    const double C42468 = t[1357];
    const double C42469 = t[886];
    const double C36733 = C42468 + (zAB * C42469);
    const double C368 = C36733 + (yCD * C36789);
    const double cnst21649 =
        (((1.5 * C368) - (cnst21632 + cnst21633)) + cnst21631) + cnst21630;
    gz[331] += cnst21649 - cnst21641;
    gy[332] += cnst21649 - cnst21641;
    const double C49272 = t[1156];
    const double C49515 = t[140];
    const double C43966 = C49515 + (yAB * C49272);
    const double C49264 = t[1135];
    const double C49976 = t[79];
    const double C38814 = (C49976 + (yAB * C49264)) + (xAB * C43966);
    const double C90234 = t[142];
    const double cnst13158 = t[1152];
    const double C49288 = (cnst13158 - ((C49272 * C88835) * cnst3)) - C90234;
    const double C49530 = t[1158];
    const double C43975 = C49530 + (yAB * C49288);
    const double C49280 = t[1144];
    const double C49984 = t[1147];
    const double C1964 =
        ((C49984 + (yAB * C49280)) + (xAB * C43975)) + (yCD * C38814);
    const double cnst21660 = 1.5 * C1964;
    const double C49208 = t[1180];
    const double C49455 = t[1170];
    const double C43930 = C49455 + (yAB * C49208);
    const double C49200 = t[378];
    const double C49944 = t[213];
    const double C38786 = (C49944 + (yAB * C49200)) + (xAB * C43930);
    const double C38795 = t[103];
    const double C1943 = C38795 + (yCD * C38786);
    const double C1208 = t[578];
    const double cnst21666 = 0.75 * C1208;
    const double C1187 = t[581];
    const double cnst21667 = 0.75 * C1187;
    const double C452 = t[591];
    const double cnst21668 = 0.75 * C452;
    const double C431 = t[594];
    const double cnst21669 = 0.75 * C431;
    const double cnst21673 =
        (((cnst21668 - cnst21669) - cnst21667) + cnst21666) + (1.5 * C1943);
    gz[163] += cnst21673 - cnst21660;
    gy[164] += cnst21673 - cnst21660;
    const double C48184 = t[2401];
    const double C48433 = t[1588];
    const double C43186 = C48433 + (yAB * C48184);
    const double C48176 = t[2342];
    const double C48872 = t[2347];
    const double C43464 = C48872 + (yAB * C48176);
    const double C37882 = C43464 + (xAB * C43186);
    const double C37891 = t[1733];
    const double C1229 = C37891 + (yCD * C37882);
    const double cnst21678 = 1.5 * C1229;
    const double C47026 = t[2352];
    const double C47281 = t[1019];
    const double C42370 = C47281 + (yAB * C47026);
    const double C47018 = t[1627];
    const double C47720 = t[1075];
    const double C36922 = (C47720 + (yAB * C47018)) + (xAB * C42370);
    const double C36931 = t[1758];
    const double C473 = C36931 + (yCD * C36922);
    const double cnst21687 =
        (((1.5 * C473) - (cnst21668 + cnst21669)) + cnst21667) + cnst21666;
    gz[307] += cnst21687 - cnst21678;
    gy[308] += cnst21687 - cnst21678;
    const double C44909 = t[1143];
    const double C44910 = t[2064];
    const double C39614 = C44909 + (zAB * C44910);
    const double C44918 = t[1149];
    const double C44919 = t[2073];
    const double C2594 = (C44918 + (zAB * C44919)) + (yCD * C39614);
    const double cnst21691 = 1.5 * C2594;
    const double C44873 = t[1869];
    const double C44874 = t[2077];
    const double C39586 = C44873 + (zAB * C44874);
    const double C39595 = t[104];
    const double C2573 = C39595 + (yCD * C39586);
    const double C2468 = t[595];
    const double cnst21695 = 0.75 * C2468;
    const double C2447 = t[596];
    const double cnst21696 = 0.75 * C2447;
    const double C2342 = t[597];
    const double cnst21697 = 0.75 * C2342;
    const double C2321 = t[598];
    const double cnst21698 = 0.75 * C2321;
    const double cnst21702 =
        (((cnst21697 - cnst21698) - cnst21696) + cnst21695) + (1.5 * C2573);
    gz[43] += cnst21702 - cnst21691;
    gy[44] += cnst21702 - cnst21691;
    const double C44808 = t[97];
    const double C39482 = C43464 + (yAB * C44808);
    const double C39491 = t[1765];
    const double C2489 = C39491 + (yCD * C39482);
    const double cnst21705 = 1.5 * C2489;
    const double C50462 = t[1017];
    const double C39322 =
        (C47720 + (xAB * C47281)) + (xAB * (C47281 + (xAB * C50462)));
    const double C39331 = t[1777];
    const double C2363 = C39331 + (yCD * C39322);
    const double cnst21714 =
        (((1.5 * C2363) - (cnst21697 + cnst21698)) + cnst21696) + cnst21695;
    gz[67] += cnst21714 - cnst21705;
    gy[68] += cnst21714 - cnst21705;
    const double C38813 = t[107];
    const double C1957 = C38813 + (xCD * C38814);
    const double cnst21716 = 1.5 * C1957;
    const double C49192 = t[1050];
    const double C49440 = t[2778];
    const double C43921 = C49440 + (yAB * C49192);
    const double C49184 = t[1363];
    const double C49936 = t[2771];
    const double C1936 =
        ((C49936 + (yAB * C49184)) + (xAB * C43921)) + (xCD * C38786);
    const double C1201 = t[599];
    const double cnst21722 = 0.75 * C1201;
    const double C1180 = t[601];
    const double cnst21723 = 0.75 * C1180;
    const double C424 = t[608];
    const double cnst21724 = 0.75 * C424;
    const double C445 = t[611];
    const double cnst21725 = 0.75 * C445;
    const double cnst21729 =
        (((cnst21725 - cnst21724) - cnst21723) + cnst21722) + (1.5 * C1936);
    gz[162] += cnst21729 - cnst21716;
    gx[164] += cnst21729 - cnst21716;
    const double C37881 = t[1607];
    const double C1222 = C37881 + (xCD * C37882);
    const double cnst21731 = 1.5 * C1222;
    const double C36921 = t[1650];
    const double C466 = C36921 + (xCD * C36922);
    const double cnst21737 =
        (((1.5 * C466) - (cnst21725 + cnst21724)) + cnst21723) + cnst21722;
    gz[306] += cnst21737 - cnst21731;
    gx[308] += cnst21737 - cnst21731;
    const double C39613 = t[108];
    const double C2587 = C39613 + (xCD * C39614);
    const double cnst21739 = 1.5 * C2587;
    const double C44864 = t[2772];
    const double C44865 = t[2181];
    const double C2566 = (C44864 + (zAB * C44865)) + (xCD * C39586);
    const double C2461 = t[612];
    const double cnst21743 = 0.75 * C2461;
    const double C2440 = t[613];
    const double cnst21744 = 0.75 * C2440;
    const double C2314 = t[616];
    const double cnst21745 = 0.75 * C2314;
    const double C2335 = t[617];
    const double cnst21746 = 0.75 * C2335;
    const double cnst21750 =
        (((cnst21746 - cnst21745) - cnst21744) + cnst21743) + (1.5 * C2566);
    gz[42] += cnst21750 - cnst21739;
    gx[44] += cnst21750 - cnst21739;
    const double C39481 = t[1655];
    const double C2482 = C39481 + (xCD * C39482);
    const double cnst21752 = 1.5 * C2482;
    const double C39321 = t[1659];
    const double C2356 = C39321 + (xCD * C39322);
    const double cnst21758 =
        (((1.5 * C2356) - (cnst21746 + cnst21745)) + cnst21744) + cnst21743;
    gz[66] += cnst21758 - cnst21752;
    gx[68] += cnst21758 - cnst21752;
    const double C43939 = t[102];
    const double C48576 = t[1186];
    const double C49470 = t[1182];
    const double C38475 = (C48576 + (yAB * C49470)) + (yAB * C43939);
    const double C1747 = C38475 + (xCD * C38549);
    const double cnst21762 = 1.5 * C1747;
    const double C47424 = t[2394];
    const double C49216 = t[2392];
    const double C49224 = t[101];
    const double C1621 =
        ((C47424 + (xAB * C49216)) + (xAB * (C49216 + (xAB * C49224)))) +
        (xCD * C38389);
    const double C991 = t[619];
    const double cnst21768 = 0.75 * C991;
    const double C865 = t[622];
    const double cnst21769 = 0.75 * C865;
    const double C109 = t[625];
    const double cnst21770 = 0.75 * C109;
    const double C235 = t[631];
    const double cnst21771 = 0.75 * C235;
    const double cnst21775 =
        (((cnst21771 - cnst21770) - cnst21769) + cnst21768) + (1.5 * C1621);
    gz[210] += cnst21775 - cnst21762;
    gx[212] += cnst21775 - cnst21762;
    const double C43266 = t[1190];
    const double C43267 = t[921];
    const double C37675 = C43266 + (zAB * C43267);
    const double C1117 = C37675 + (xCD * C37749);
    const double cnst21778 = 1.5 * C1117;
    const double C42450 = t[2395];
    const double C42451 = t[928];
    const double C361 = (C42450 + (zAB * C42451)) + (xCD * C36789);
    const double cnst21785 =
        (((1.5 * C361) - (cnst21771 + cnst21770)) + cnst21769) + cnst21768;
    gz[330] += cnst21785 - cnst21778;
    gx[332] += cnst21785 - cnst21778;
    const double C50104 = t[1264];
    const double C44376 = C50104 + (zAB * C49264);
    const double C44110 = t[1044];
    const double C38974 = C44376 + (xAB * C44110);
    const double C38973 = t[116];
    const double C2083 = C38973 + (xCD * C38974);
    const double cnst21789 = 1.5 * C2083;
    const double C50072 = t[1329];
    const double C44344 = C50072 + (zAB * C49200);
    const double C44074 = t[1047];
    const double C38946 = C44344 + (xAB * C44074);
    const double C89950 = t[1313];
    const double C89951 = t[1311];
    const double C90169 = t[304];
    const double C44336 =
        (((C89950 - ((C50072 * C88834) * cnst3)) + C89951) - C90169) +
        (zAB * C49184);
    const double C44065 = t[1052];
    const double C2062 = (C44336 + (xAB * C44065)) + (xCD * C38946);
    const double C1327 = t[632];
    const double cnst21800 = 0.75 * C1327;
    const double C1306 = t[635];
    const double cnst21801 = 0.75 * C1306;
    const double C550 = t[638];
    const double cnst21802 = 0.75 * C550;
    const double C571 = t[639];
    const double cnst21803 = 0.75 * C571;
    const double cnst21807 =
        (((cnst21803 - cnst21802) - cnst21801) + cnst21800) + (1.5 * C2062);
    gz[207] += cnst21807 - cnst21789;
    gx[209] += cnst21807 - cnst21789;
    const double C43330 = t[1054];
    const double C43592 = t[1282];
    const double C38042 = C43592 + (xAB * C43330);
    const double C38041 = t[292];
    const double C1348 = C38041 + (xCD * C38042);
    const double cnst21810 = 1.5 * C1348;
    const double C42514 = t[1057];
    const double C47848 = t[1233];
    const double C37082 = (C47848 + (zAB * C47018)) + (xAB * C42514);
    const double C37081 = t[297];
    const double C592 = C37081 + (xCD * C37082);
    const double cnst21818 =
        (((1.5 * C592) - (cnst21803 + cnst21802)) + cnst21801) + cnst21800;
    gz[351] += cnst21818 - cnst21810;
    gx[353] += cnst21818 - cnst21810;
    const double C45672 = t[1141];
    const double C40574 = C44376 + (zAB * C45672);
    const double C40573 = t[119];
    const double C3343 = C40573 + (xCD * C40574);
    const double cnst21821 = 1.5 * C3343;
    const double C45640 = t[1359];
    const double C40546 = C44344 + (zAB * C45640);
    const double C45632 = t[1364];
    const double C3322 = (C44336 + (zAB * C45632)) + (xCD * C40546);
    const double C3217 = t[640];
    const double cnst21826 = 0.75 * C3217;
    const double C3196 = t[641];
    const double cnst21827 = 0.75 * C3196;
    const double C3070 = t[642];
    const double cnst21828 = 0.75 * C3070;
    const double C3091 = t[643];
    const double cnst21829 = 0.75 * C3091;
    const double cnst21833 =
        (((cnst21829 - cnst21828) - cnst21827) + cnst21826) + (1.5 * C3322);
    gz[267] += cnst21833 - cnst21821;
    gx[269] += cnst21833 - cnst21821;
    const double C45569 = t[1292];
    const double C45570 = t[1340];
    const double C40442 = C45569 + (yAB * C45570);
    const double C40441 = t[299];
    const double C3238 = C40441 + (xCD * C40442);
    const double cnst21836 = 1.5 * C3238;
    const double C47537 = t[1202];
    const double C51054 = t[1187];
    const double C40282 =
        (C47848 + (xAB * C47537)) + (xAB * (C47537 + (xAB * C51054)));
    const double C40281 = t[300];
    const double C3112 = C40281 + (xCD * C40282);
    const double cnst21845 =
        (((1.5 * C3112) - (cnst21829 + cnst21828)) + cnst21827) + cnst21826;
    gz[291] += cnst21845 - cnst21836;
    gx[293] += cnst21845 - cnst21836;
    const double C44056 = t[1230];
    const double C48784 = t[205];
    const double C49665 = t[2573];
    const double C38600 = (C48784 + (yAB * C49665)) + (yAB * C44056);
    const double C43984 = t[1260];
    const double C48656 = t[252];
    const double C49545 = t[1259];
    const double C38512 = (C48656 + (yAB * C49545)) + (yAB * C43984);
    const double C1796 = C38512 + (yCD * C38600);
    const double cnst21851 = 1.5 * C1796;
    const double C47632 = t[2568];
    const double C49424 = t[2566];
    const double C49432 = t[2565];
    const double C38440 =
        (C47632 + (xAB * C49424)) + (xAB * (C49424 + (xAB * C49432)));
    const double C47504 = t[302];
    const double C49296 = t[1271];
    const double C49304 = t[1245];
    const double C38352 =
        (C47504 + (xAB * C49296)) + (xAB * (C49296 + (xAB * C49304)));
    const double C1670 = C38352 + (yCD * C38440);
    const double C1040 = t[655];
    const double cnst21860 = 0.75 * C1040;
    const double C914 = t[658];
    const double cnst21861 = 0.75 * C914;
    const double C284 = t[661];
    const double cnst21862 = 0.75 * C284;
    const double C158 = t[666];
    const double cnst21863 = 0.75 * C158;
    const double cnst21867 =
        (((cnst21862 - cnst21863) - cnst21861) + cnst21860) + (1.5 * C1670);
    gz[214] += cnst21867 - cnst21851;
    gy[215] += cnst21867 - cnst21851;
    const double C43383 = t[206];
    const double C43384 = t[1104];
    const double C37800 = C43383 + (zAB * C43384);
    const double C43311 = t[254];
    const double C43312 = t[1106];
    const double C37712 = C43311 + (zAB * C43312);
    const double C1166 = C37712 + (yCD * C37800);
    const double cnst21871 = 1.5 * C1166;
    const double C42567 = t[2396];
    const double C42568 = t[1205];
    const double C36840 = C42567 + (zAB * C42568);
    const double C42495 = t[303];
    const double C42496 = t[1210];
    const double C36752 = C42495 + (zAB * C42496);
    const double C410 = C36752 + (yCD * C36840);
    const double cnst21879 =
        (((1.5 * C410) - (cnst21862 + cnst21863)) + cnst21861) + cnst21860;
    gz[334] += cnst21879 - cnst21871;
    gy[335] += cnst21879 - cnst21871;
    const double C44047 = t[1300];
    const double C48768 = t[2383];
    const double C49650 = t[268];
    const double C38575 = (C48768 + (yAB * C49650)) + (yAB * C44047);
    const double C43948 = t[1327];
    const double C48592 = t[243];
    const double C49485 = t[1324];
    const double C38484 = (C48592 + (yAB * C49485)) + (yAB * C43948);
    const double C1768 = C38484 + (xCD * C38575);
    const double cnst21885 = 1.5 * C1768;
    const double C47616 = t[217];
    const double C49408 = t[215];
    const double C49416 = t[1299];
    const double C38415 =
        (C47616 + (xAB * C49408)) + (xAB * (C49408 + (xAB * C49416)));
    const double C47440 = t[306];
    const double C49232 = t[1331];
    const double C49240 = t[1314];
    const double C38324 =
        (C47440 + (xAB * C49232)) + (xAB * (C49232 + (xAB * C49240)));
    const double C1642 = C38324 + (xCD * C38415);
    const double C1012 = t[673];
    const double cnst21894 = 0.75 * C1012;
    const double C886 = t[676];
    const double cnst21895 = 0.75 * C886;
    const double C130 = t[683];
    const double cnst21896 = 0.75 * C130;
    const double C256 = t[686];
    const double cnst21897 = 0.75 * C256;
    const double cnst21901 =
        (((cnst21897 - cnst21896) - cnst21895) + cnst21894) + (1.5 * C1642);
    gz[219] += cnst21901 - cnst21885;
    gx[221] += cnst21901 - cnst21885;
    const double C43374 = t[2384];
    const double C43375 = t[1371];
    const double C37775 = C43374 + (zAB * C43375);
    const double C43275 = t[247];
    const double C43276 = t[1376];
    const double C37684 = C43275 + (zAB * C43276);
    const double C1138 = C37684 + (xCD * C37775);
    const double cnst21905 = 1.5 * C1138;
    const double C42558 = t[218];
    const double C42559 = t[1394];
    const double C36815 = C42558 + (zAB * C42559);
    const double C42459 = t[307];
    const double C42460 = t[1399];
    const double C36724 = C42459 + (zAB * C42460);
    const double C382 = C36724 + (xCD * C36815);
    const double cnst21913 =
        (((1.5 * C382) - (cnst21897 + cnst21896)) + cnst21895) + cnst21894;
    gz[339] += cnst21913 - cnst21905;
    gx[341] += cnst21913 - cnst21905;
    const double C49761 = t[1243];
    const double C90236 = t[1258];
    const double cnst13337 = t[1240];
    const double cnst21919 =
        yAB *
        (((cnst13337 - ((C49761 * C88835) * cnst3)) - C90236) + (zAB * C49288));
    const double C50232 = t[1253];
    const double C89953 = t[1244];
    const double C89959 = t[1242];
    const double C90216 = t[250];
    const double C44512 =
        (((C89953 - ((C50232 * C88835) * cnst3)) + C89959) - C90216) +
        (zAB * C49530);
    const double C39134 = t[1045];
    const double C2216 = (C44512 + cnst21919) + (yCD * C39134);
    const double cnst21925 = 1.5 * C2216;
    const double C39106 = t[1048];
    const double C39115 = t[124];
    const double C2195 = C39115 + (yCD * C39106);
    const double C1460 = t[696];
    const double cnst21928 = 0.75 * C1460;
    const double C1439 = t[697];
    const double cnst21929 = 0.75 * C1439;
    const double C704 = t[699];
    const double cnst21930 = 0.75 * C704;
    const double C683 = t[700];
    const double cnst21931 = 0.75 * C683;
    const double cnst21935 =
        (((cnst21930 - cnst21931) - cnst21929) + cnst21928) + (1.5 * C2195);
    gz[178] += cnst21935 - cnst21925;
    gy[179] += cnst21935 - cnst21925;
    const double C38202 = t[1055];
    const double C38211 = t[238];
    const double C1481 = C38211 + (yCD * C38202);
    const double cnst21937 = 1.5 * C1481;
    const double C37242 = t[1058];
    const double C37251 = t[236];
    const double C725 = C37251 + (yCD * C37242);
    const double cnst21943 =
        (((1.5 * C725) - (cnst21930 + cnst21931)) + cnst21929) + cnst21928;
    gz[322] += cnst21943 - cnst21937;
    gy[323] += cnst21943 - cnst21937;
    const double C41534 = t[1060];
    const double C46448 = t[1159];
    const double C4106 = (C44512 + (zAB * C46448)) + (yCD * C41534);
    const double cnst21946 = 1.5 * C4106;
    const double C41506 = t[1062];
    const double C41515 = t[125];
    const double C4085 = C41515 + (yCD * C41506);
    const double C3980 = t[701];
    const double cnst21949 = 0.75 * C3980;
    const double C3959 = t[702];
    const double cnst21950 = 0.75 * C3959;
    const double C3854 = t[704];
    const double cnst21951 = 0.75 * C3854;
    const double C3833 = t[707];
    const double cnst21952 = 0.75 * C3833;
    const double cnst21956 =
        (((cnst21951 - cnst21952) - cnst21950) + cnst21949) + (1.5 * C4085);
    gz[118] += cnst21956 - cnst21946;
    gy[119] += cnst21956 - cnst21946;
    const double C41402 = t[1064];
    const double C41411 = t[240];
    const double C4001 = C41411 + (yCD * C41402);
    const double cnst21958 = 1.5 * C4001;
    const double C41242 = t[1069];
    const double C41251 = t[239];
    const double C3875 = C41251 + (yCD * C41242);
    const double cnst21964 =
        (((1.5 * C3875) - (cnst21951 + cnst21952)) + cnst21950) + cnst21949;
    gz[142] += cnst21964 - cnst21958;
    gy[143] += cnst21964 - cnst21958;
    const double C44038 = t[129];
    const double C48752 = t[1866];
    const double C49635 = t[2580];
    const double C38566 = (C48752 + (yAB * C49635)) + (yAB * C44038);
    const double C1789 = C38566 + (xCD * C38600);
    const double cnst21968 = 1.5 * C1789;
    const double C47600 = t[117];
    const double C49392 = t[2569];
    const double C49400 = t[128];
    const double C38406 =
        (C47600 + (xAB * C49392)) + (xAB * (C49392 + (xAB * C49400)));
    const double C1663 = C38406 + (xCD * C38440);
    const double C1033 = t[712];
    const double cnst21974 = 0.75 * C1033;
    const double C907 = t[713];
    const double cnst21975 = 0.75 * C907;
    const double C277 = t[714];
    const double cnst21976 = 0.75 * C277;
    const double C151 = t[716];
    const double cnst21977 = 0.75 * C151;
    const double cnst21981 =
        (((cnst21976 - cnst21977) - cnst21975) + cnst21974) + (1.5 * C1663);
    gz[213] += cnst21981 - cnst21968;
    gx[215] += cnst21981 - cnst21968;
    const double C43365 = t[1868];
    const double C43366 = t[1422];
    const double C37766 = C43365 + (zAB * C43366);
    const double C1159 = C37766 + (xCD * C37800);
    const double cnst21984 = 1.5 * C1159;
    const double C42549 = t[118];
    const double C42550 = t[2708];
    const double C36806 = C42549 + (zAB * C42550);
    const double C403 = C36806 + (xCD * C36840);
    const double cnst21991 =
        (((1.5 * C403) - (cnst21976 + cnst21977)) + cnst21975) + cnst21974;
    gz[333] += cnst21991 - cnst21984;
    gx[335] += cnst21991 - cnst21984;
    const double C56923 = t[1232];
    const double C57324 = t[1429];
    const double C102075 = C57324 + (yAB * C56923);
    const double C56908 = t[1406];
    const double C58047 = t[1415];
    const double C7102 = (C58047 + (yAB * C56908)) + (xAB * C102075);
    const double C38832 = t[1276];
    const double C1971 = (C38832 - C7102) + (zCD * C38814);
    const double C56803 = t[1304];
    const double C57263 = t[1315];
    const double C102068 = C57263 + (yAB * C56803);
    const double C56788 = t[1817];
    const double C57986 = t[1332];
    const double C7073 = (C57986 + (yAB * C56788)) + (xAB * C102068);
    const double C38804 = t[1335];
    const double C1950 = (C38804 - C7073) + (zCD * C38786);
    const double C1215 = t[719];
    const double cnst22004 = 0.75 * C1215;
    const double C1194 = t[721];
    const double cnst22005 = 0.75 * C1194;
    const double C459 = t[725];
    const double cnst22006 = 0.75 * C459;
    const double C438 = t[727];
    const double cnst22007 = 0.75 * C438;
    gz[164] +=
        ((((cnst22006 - cnst22007) - cnst22005) + cnst22004) + (1.5 * C1950)) -
        (1.5 * C1971);
    const double C54877 = t[2752];
    const double C55361 = t[2756];
    const double C101848 = C55361 + (yAB * C54877);
    const double C107149 = t[1302];
    const double C107289 = t[1309];
    const double C56288 = t[1285];
    const double C56198 = (C107149 - ((C56288 * C88836) * cnst3)) - C107289;
    const double C54862 = t[1940];
    const double C101929 = C56198 + (yAB * C54862);
    const double C6135 = C101929 + (xAB * C101848);
    const double C90201 = t[2521];
    const double cnst15601 = t[2753];
    const double cnst1723 = t[475];
    const double C48216 =
        ((cnst15601 - ((C48184 * C88836) * cnst3)) + cnst1723) - C90201;
    const double C90210 = t[2528];
    const double cnst15611 = t[2757];
    const double cnst1789 = t[497];
    const double C48465 =
        ((cnst15611 - ((C48433 * C88836) * cnst3)) + cnst1789) - C90210;
    const double C43204 = C48465 + (yAB * C48216);
    const double cnst22031 = (C56198 * de) * cnst3;
    const double C48208 = t[321];
    const double C90227 = t[2511];
    const double cnst8579 = t[1985];
    const double C43480 =
        (((cnst22031 - ((C48872 * C88836) * cnst3)) + cnst8579) - C90227) +
        (yAB * C48208);
    const double C1236 = ((C43480 + (xAB * C43204)) - C6135) + (zCD * C37882);
    const double C52588 = t[1115];
    const double C53186 = t[1602];
    const double C101614 = C53186 + (yAB * C52588);
    const double C107106 = t[1009];
    const double C107271 = t[1011];
    const double C54119 = t[1006];
    const double C54029 = (C107106 - ((C54119 * C88836) * cnst3)) - C107271;
    const double C52573 = t[1123];
    const double C5139 = (C54029 + (yAB * C52573)) + (xAB * C101614);
    const double C90144 = t[1204];
    const double cnst13086 = t[1117];
    const double cnst8916 = t[2112];
    const double C47060 =
        ((cnst13086 - ((C47026 * C88836) * cnst3)) + cnst8916) - C90144;
    const double C47313 = t[276];
    const double C42388 = C47313 + (yAB * C47060);
    const double C90143 = t[1234];
    const double cnst13096 = t[1124];
    const double cnst8919 = t[2113];
    const double C47052 =
        ((cnst13096 - ((C47018 * C88836) * cnst3)) + cnst8919) - C90143;
    const double cnst22057 = (C54029 * de) * cnst3;
    const double C89804 = t[533];
    const double C90186 = t[1122];
    const double C47736 =
        ((cnst22057 - ((C47720 * C88836) * cnst3)) + C89804) - C90186;
    const double C480 =
        (((C47736 + (yAB * C47052)) + (xAB * C42388)) - C5139) + (zCD * C36922);
    gz[308] +=
        ((((1.5 * C480) - (cnst22006 + cnst22007)) + cnst22005) + cnst22004) -
        (1.5 * C1236);
    const double C102344 = t[1884];
    const double C102345 = t[1663];
    const double C7932 = C102344 + (zAB * C102345);
    const double C39632 = t[1279];
    const double C2601 = (C39632 - C7932) + (zCD * C39614);
    const double C102337 = t[1876];
    const double C102338 = t[1671];
    const double C7903 = C102337 + (zAB * C102338);
    const double C39604 = t[1337];
    const double C2580 = (C39604 - C7903) + (zCD * C39586);
    const double C2475 = t[728];
    const double cnst22076 = 0.75 * C2475;
    const double C2454 = t[729];
    const double cnst22077 = 0.75 * C2454;
    const double C2349 = t[730];
    const double cnst22078 = 0.75 * C2349;
    const double C2328 = t[731];
    const double cnst22079 = 0.75 * C2328;
    gz[44] +=
        ((((cnst22078 - cnst22079) - cnst22077) + cnst22076) + (1.5 * C2580)) -
        (1.5 * C2601);
    const double C102313 = t[687];
    const double C7795 = C101929 + (yAB * C102313);
    const double C44824 = t[690];
    const double C2496 = ((C43480 + (yAB * C44824)) - C7795) + (zCD * C39482);
    const double C58813 = t[1590];
    const double C7629 =
        (C54029 + (xAB * C53186)) + (xAB * (C53186 + (xAB * C58813)));
    const double C50492 = t[272];
    const double cnst22096 =
        ((C47736 + (xAB * C47313)) + (xAB * (C47313 + (xAB * C50492)))) - C7629;
    const double C2370 = cnst22096 + (zCD * C39322);
    gz[68] +=
        ((((1.5 * C2370) - (cnst22078 + cnst22079)) + cnst22077) + cnst22076) -
        (1.5 * C2496);
    const double C67271 = t[620];
    const double C89203 = t[669];
    const double C89560 = t[684];
    const double C32641 = (C89203 - ((C67271 * C88836) * cnst3)) - C89560;
    const double C33336 = t[2263];
    const double C22410 = (C33336 + (zAB * C32641)) + (yAB * C27538);
    const double C89194 = t[491];
    const double C32625 = -(((C32641 * C88834) + C89194) * cnst3);
    const double C89252 = t[495];
    const double C33328 = -(((C33336 * C88834) + C89252) * cnst3);
    const double C1472 =
        ((C33328 + (zAB * C32625)) + (yAB * C27529)) + (xCD * C22410);
    const double cnst22116 = 1.5 * C1472;
    const double C1456 = t[977];
    const double cnst22117 = 0.75 * C1456;
    const double C1435 = t[978];
    const double cnst22118 = 0.75 * C1435;
    const double C27112 = t[40];
    const double C21450 = C27112 + (yAB * C26722);
    const double C21449 = t[1419];
    const double C716 = C21449 + (xCD * C21450);
    const double C674 = t[983];
    const double cnst22122 = 0.75 * C674;
    const double C700 = t[980];
    const double C695 = 1 * C700;
    const double cnst22123 = 0.75 * C695;
    const double cnst22127 =
        cnst22117 + (cnst22118 + ((1.5 * C716) - (cnst22123 + cnst22122)));
    gy[321] += cnst22127 - cnst22116;
    gx[322] += cnst22127 - cnst22116;
    const double C17688 = t[1403];
    const double C18177 = t[2790];
    const double C12526 = C18177 + (zAB * C17688);
    const double C17931 = t[1411];
    const double C18648 = t[1618];
    const double C12920 = C18648 + (zAB * C17931);
    const double C7438 = C12920 + (yAB * C12526);
    const double C88947 = t[1601];
    const double C88954 = t[1619];
    const double cnst15718 = t[2783];
    const double cnst4270 = t[1401];
    const double C12535 =
        ((cnst15718 - ((C18177 * C88835) * cnst3)) - C88954) +
        (zAB * ((cnst4270 - ((C17688 * C88835) * cnst3)) - C88947));
    const double C17946 = t[397];
    const double C88660 = t[2810];
    const double C88666 = t[1613];
    const double C88925 = t[1702];
    const double C12928 =
        (((C88660 - ((C18648 * C88835) * cnst3)) + C88666) - C88925) +
        (zAB * C17946);
    const double C2212 = (C12928 + (yAB * C12535)) + (yCD * C7438);
    const double cnst22145 = 1.5 * C2212;
    const double C33663 = t[367];
    const double C34408 = t[371];
    const double C28680 = C34408 + (zAB * C33663);
    const double C23314 = C28680 + (yAB * C28282);
    const double C89584 = t[348];
    const double cnst1232 = t[366];
    const double cnst1236 = t[368];
    const double C33648 = (cnst1232 - (C88834 * cnst1236)) - C89584;
    const double C89602 = t[353];
    const double cnst1240 = t[370];
    const double C28672 =
        ((cnst1240 - ((C34408 * C88834) * cnst3)) - C89602) + (zAB * C33648);
    const double C2186 = (C28672 + (yAB * C28273)) + (xCD * C23314);
    const double cnst22160 =
        (((cnst22123 - cnst22122) - cnst22118) + cnst22117) + (1.5 * C2186);
    gx[178] += cnst22160 - cnst22145;
    gy[177] += cnst22160 - cnst22145;
    const double C30546 = t[499];
    const double C25610 = (C33336 + (yAB * C32897)) + (yAB * C30546);
    const double C30537 = t[1652];
    const double C32881 = t[1651];
    const double C3992 =
        ((C33328 + (yAB * C32881)) + (yAB * C30537)) + (xCD * C25610);
    const double cnst22166 = 1.5 * C3992;
    const double C3976 = t[985];
    const double cnst22167 = 0.75 * C3976;
    const double C3955 = t[986];
    const double cnst22168 = 0.75 * C3955;
    const double C32184 = t[259];
    const double C35015 = t[255];
    const double C35950 = t[253];
    const double C25450 =
        (C32184 + (xAB * C35015)) + (xAB * (C35015 + (xAB * C35950)));
    const double C25449 = t[1431];
    const double C3866 = C25449 + (xCD * C25450);
    const double C3824 = t[990];
    const double cnst22174 = 0.75 * C3824;
    const double C3850 = t[987];
    const double C3845 = 1 * C3850;
    const double cnst22175 = 0.75 * C3845;
    const double cnst22179 =
        cnst22167 + (cnst22168 + ((1.5 * C3866) - (cnst22175 + cnst22174)));
    gy[141] += cnst22179 - cnst22166;
    gx[142] += cnst22179 - cnst22166;
    const double C14856 = t[394];
    const double C9928 = C12920 + (zAB * C14856);
    const double C14864 = t[399];
    const double C4102 = (C12928 + (zAB * C14864)) + (yCD * C9928);
    const double cnst22183 = 1.5 * C4102;
    const double C30616 = t[1160];
    const double C25714 = C28680 + (zAB * C30616);
    const double C35815 = t[989];
    const double C4076 =
        (C28672 + (zAB * (C33648 + (zAB * C35815)))) + (xCD * C25714);
    const double cnst22192 =
        (((cnst22175 - cnst22174) - cnst22168) + cnst22167) + (1.5 * C4076);
    gx[118] += cnst22192 - cnst22183;
    gy[117] += cnst22192 - cnst22183;
    const double C33723 = t[780];
    const double C28174 = C33723 + (yAB * C33480);
    const double C34184 = t[784];
    const double C23022 = (C34184 + (yAB * C33472)) + (xAB * C28174);
    const double C23021 = t[760];
    const double C1955 = C23021 + (xCD * C23022);
    const double cnst22197 = 1.5 * C1955;
    const double C28138 = C33663 + (yAB * C33416);
    const double C34152 = t[347];
    const double C22994 = (C34152 + (yAB * C33408)) + (xAB * C28138);
    const double C28129 = C33648 + (yAB * C33400);
    const double C89299 = t[345];
    const double C89525 = t[1834];
    const double C34144 =
        (((C33663 * cnst2) - ((C34152 * C88834) * cnst3)) + C89299) - C89525;
    const double C1934 =
        ((C34144 + (yAB * C33392)) + (xAB * C28129)) + (xCD * C22994);
    const double C1199 = t[738];
    const double cnst22211 = 0.75 * C1199;
    const double C1178 = t[745];
    const double cnst22212 = 0.75 * C1178;
    const double C422 = t[753];
    const double cnst22213 = 0.75 * C422;
    const double C443 = t[756];
    const double cnst22214 = 0.75 * C443;
    const double cnst22218 =
        (((cnst22214 - cnst22213) - cnst22212) + cnst22211) + (1.5 * C1934);
    gy[162] += cnst22218 - cnst22197;
    gx[163] += cnst22218 - cnst22197;
    const double C27394 = C32641 + (yAB * C32392);
    const double C33080 = t[490];
    const double C27672 = C33080 + (yAB * C32384);
    const double C22090 = C27672 + (xAB * C27394);
    const double C32376 = t[693];
    const double C27385 = C32625 + (yAB * C32376);
    const double C89250 = C32641 * cnst2;
    const double C32368 = t[1643];
    const double C89516 = t[787];
    const double C27664 =
        ((C89250 - ((C33080 * C88834) * cnst3)) - C89516) + (yAB * C32368);
    const double C1220 = (C27664 + (xAB * C27385)) + (xCD * C22090);
    const double cnst22229 = 1.5 * C1220;
    const double C31489 = t[248];
    const double C26578 = C31489 + (yAB * C31234);
    const double C31928 = t[262];
    const double C21130 = (C31928 + (yAB * C31226)) + (xAB * C26578);
    const double C65127 = t[42];
    const double C89342 = t[70];
    const double C89618 = t[74];
    const double C89496 =
        (((C89342 - ((C65127 * C88836) * cnst3)) - C89618) * p) * cnst3;
    const double cnst998 = t[249];
    const double C31920 =
        ((1.5 * cnst998) - ((C31928 * C88834) * cnst3)) - C89496;
    const double C26569 = t[995];
    const double C31209 = t[711];
    const double C464 =
        ((C31920 + (yAB * C31209)) + (xAB * C26569)) + (xCD * C21130);
    const double cnst22247 =
        (((1.5 * C464) - (cnst22214 + cnst22213)) + cnst22212) + cnst22211;
    gy[306] += cnst22247 - cnst22229;
    gx[307] += cnst22247 - cnst22229;
    const double C29117 = t[2227];
    const double C29118 = t[575];
    const double C23822 = C29117 + (zAB * C29118);
    const double C23821 = t[765];
    const double C2585 = C23821 + (xCD * C23822);
    const double cnst22250 = 1.5 * C2585;
    const double C29081 = t[1150];
    const double C29082 = t[579];
    const double C23794 = C29081 + (zAB * C29082);
    const double C29073 = t[583];
    const double C34880 = t[582];
    const double C2564 =
        ((C34144 + (zAB * C34880)) + (zAB * C29073)) + (xCD * C23794);
    const double C2459 = t[761];
    const double cnst22256 = 0.75 * C2459;
    const double C2438 = t[762];
    const double cnst22257 = 0.75 * C2438;
    const double C2312 = t[763];
    const double cnst22258 = 0.75 * C2312;
    const double C2333 = t[764];
    const double cnst22259 = 0.75 * C2333;
    const double cnst22263 =
        (((cnst22259 - cnst22258) - cnst22257) + cnst22256) + (1.5 * C2564);
    gy[42] += cnst22263 - cnst22250;
    gx[43] += cnst22263 - cnst22250;
    const double C29016 = t[783];
    const double C23690 = C27672 + (yAB * C29016);
    const double C34655 = t[251];
    const double C2480 =
        (C27664 + (yAB * (C32368 + (yAB * C34655)))) + (xCD * C23690);
    const double cnst22268 = 1.5 * C2480;
    const double C34670 = t[246];
    const double C23530 =
        (C31928 + (xAB * C31489)) + (xAB * (C31489 + (xAB * C34670)));
    const double C31473 = t[264];
    const double C2354 =
        ((C31920 + (xAB * C31473)) + (xAB * (C31473 + (xAB * C34655)))) +
        (xCD * C23530);
    const double cnst22280 =
        (((1.5 * C2354) - (cnst22259 + cnst22258)) + cnst22257) + cnst22256;
    gy[66] += cnst22280 - cnst22268;
    gx[67] += cnst22280 - cnst22268;
    const double C28237 = t[758];
    const double C32944 = t[2261];
    const double C33828 = t[1682];
    const double C22757 = (C32944 + (yAB * C33828)) + (yAB * C28237);
    const double C33432 = t[17];
    const double C33678 = t[2245];
    const double C28147 = C33678 + (yAB * C33432);
    const double C32784 = t[2683];
    const double C22683 = (C32784 + (yAB * C33678)) + (yAB * C28147);
    const double C1745 = C22683 + (xCD * C22757);
    const double cnst22287 = 1.5 * C1745;
    const double C31792 = t[111];
    const double C33584 = t[69];
    const double C33592 = t[1];
    const double C22597 =
        (C31792 + (xAB * C33584)) + (xAB * (C33584 + (xAB * C33592)));
    const double C31632 = t[1835];
    const double C33424 = t[1819];
    const double C22523 =
        (C31632 + (xAB * C33424)) + (xAB * (C33424 + (xAB * C33432)));
    const double C1619 = C22523 + (xCD * C22597);
    const double C989 = t[771];
    const double cnst22296 = 0.75 * C989;
    const double C863 = t[774];
    const double cnst22297 = 0.75 * C863;
    const double C107 = t[779];
    const double cnst22298 = 0.75 * C107;
    const double C233 = t[782];
    const double cnst22299 = 0.75 * C233;
    const double cnst22303 =
        (((cnst22299 - cnst22298) - cnst22297) + cnst22296) + (1.5 * C1619);
    gy[210] += cnst22303 - cnst22287;
    gx[211] += cnst22303 - cnst22287;
    const double C27564 = t[2262];
    const double C27565 = t[478];
    const double C21957 = C27564 + (zAB * C27565);
    const double C27474 = t[2684];
    const double C27475 = t[496];
    const double C21883 = C27474 + (zAB * C27475);
    const double C1115 = C21883 + (xCD * C21957);
    const double cnst22307 = 1.5 * C1115;
    const double C26748 = t[112];
    const double C26749 = t[515];
    const double C20997 = C26748 + (zAB * C26749);
    const double C26658 = t[1836];
    const double C26659 = t[523];
    const double C20923 = C26658 + (zAB * C26659);
    const double C359 = C20923 + (xCD * C20997);
    const double cnst22315 =
        (((1.5 * C359) - (cnst22299 + cnst22298)) + cnst22297) + cnst22296;
    gy[330] += cnst22315 - cnst22307;
    gx[331] += cnst22315 - cnst22307;
    const double C73961 = t[1451];
    const double C89425 = t[1516];
    const double C89435 = t[1457];
    const double cnst22327 =
        C89425 - (((-(((C73961 * C88834) + C89435) * cnst3)) * C88834) * cnst3);
    const double C74229 = t[1456];
    const double C89677 = t[1620];
    const double C67850 =
        cnst22327 -
        ((((C89425 - ((C74229 * C88834) * cnst3)) - C89677) * p) * cnst3);
    const double C89566 = (C67850 * p) * cnst3;
    const double C32768 = t[647];
    const double cnst11955 = t[492];
    const double C32800 = (cnst11955 - ((C32768 * C88836) * cnst3)) - C89566;
    const double C28156 = t[545];
    const double C33693 = t[373];
    const double C1766 =
        ((C32800 + (yAB * C33693)) + (yAB * C28156)) + (xCD * C22783);
    const double cnst22333 = 1.5 * C1766;
    const double C31648 = t[1847];
    const double C33440 = t[328];
    const double C33448 = t[50];
    const double C22532 =
        (C31648 + (xAB * C33440)) + (xAB * (C33440 + (xAB * C33448)));
    const double C1640 = C22532 + (xCD * C22623);
    const double C1010 = t[794];
    const double cnst22339 = 0.75 * C1010;
    const double C884 = t[796];
    const double cnst22340 = 0.75 * C884;
    const double C128 = t[800];
    const double cnst22341 = 0.75 * C128;
    const double C254 = t[802];
    const double cnst22342 = 0.75 * C254;
    const double cnst22346 =
        (((cnst22342 - cnst22341) - cnst22340) + cnst22339) + (1.5 * C1640);
    gy[219] += cnst22346 - cnst22333;
    gx[220] += cnst22346 - cnst22333;
    const double C27484 = t[651];
    const double C32801 = t[650];
    const double C1136 =
        ((C32800 + (zAB * C32801)) + (zAB * C27484)) + (xCD * C21983);
    const double cnst22350 = 1.5 * C1136;
    const double C26667 = t[1848];
    const double C26668 = t[675];
    const double C20932 = C26667 + (zAB * C26668);
    const double C380 = C20932 + (xCD * C21023);
    const double cnst22357 =
        (((1.5 * C380) - (cnst22342 + cnst22341)) + cnst22340) + cnst22339;
    gy[339] += cnst22357 - cnst22350;
    gx[340] += cnst22357 - cnst22350;
    const double C102103 = t[310];
    const double C55986 = t[1444];
    const double C57454 = t[1435];
    const double C6881 = (C55986 + (yAB * C57454)) + (yAB * C102103);
    const double C44011 = t[312];
    const double C48704 = t[211];
    const double C49590 = t[203];
    const double C1803 =
        (((C48704 + (yAB * C49590)) + (yAB * C44011)) - C6881) + (zCD * C38600);
    const double C53817 = t[2277];
    const double C57174 = t[1956];
    const double C57189 = t[2816];
    const double C6715 =
        (C53817 + (xAB * C57174)) + (xAB * (C57174 + (xAB * C57189)));
    const double C47552 = t[2397];
    const double C49344 = t[153];
    const double C49352 = t[311];
    const double cnst22372 =
        ((C47552 + (xAB * C49344)) + (xAB * (C49344 + (xAB * C49352)))) - C6715;
    const double C1677 = cnst22372 + (zCD * C38440);
    const double C1047 = t[815];
    const double cnst22374 = 0.75 * C1047;
    const double C921 = t[820];
    const double cnst22375 = 0.75 * C921;
    const double C291 = t[823];
    const double cnst22376 = 0.75 * C291;
    const double C165 = t[828];
    const double cnst22377 = 0.75 * C165;
    gz[215] +=
        ((((cnst22376 - cnst22377) - cnst22375) + cnst22374) + (1.5 * C1677)) -
        (1.5 * C1803);
    const double C57639 = t[2788];
    const double C102117 = C57639 + (zAB * C56923);
    const double C58521 = t[2794];
    const double C102229 = C58521 + (zAB * C57324);
    const double C7434 = C102229 + (yAB * C102117);
    const double C39152 = t[161];
    const double C2223 = (C39152 - C7434) + (zCD * C39134);
    const double C57515 = t[20];
    const double C102110 = C57515 + (zAB * C56803);
    const double C107189 = t[2434];
    const double C58476 = t[2441];
    const double C63025 = t[2435];
    const double C58460 =
        (C107189 - ((C58476 * C88834) * cnst3)) - ((C63025 * p) * cnst3);
    const double C102223 = C58460 + (zAB * C57263);
    const double C7405 = C102223 + (yAB * C102110);
    const double cnst22401 = (C58460 * de) * cnst3;
    const double C86628 = t[133];
    const double C90088 = t[159];
    const double C90090 = t[138];
    const double cnst22411 =
        C90088 - (((-(((C86628 * C88834) + C90090) * cnst3)) * C88834) * cnst3);
    const double C86925 = t[136];
    const double C90311 = t[260];
    const double C81672 =
        cnst22411 -
        ((((C90088 - ((C86925 * C88834) * cnst3)) - C90311) * p) * cnst3);
    const double C89935 = C81672 * p;
    const double C50200 = t[1322];
    const double cnst15673 = t[2770];
    const double C50216 =
        ((cnst22401 - ((C50200 * C88836) * cnst3)) + (3 * cnst15673)) -
        (C89935 * cnst3);
    const double C44488 = C50216 + (zAB * C49485);
    const double C44092 = t[208];
    const double C2202 = ((C44488 + (yAB * C44092)) - C7405) + (zCD * C39106);
    const double C1467 = t[831];
    const double cnst22420 = 0.75 * C1467;
    const double C1446 = t[834];
    const double cnst22421 = 0.75 * C1446;
    const double C711 = t[836];
    const double cnst22422 = 0.75 * C711;
    const double C690 = t[838];
    const double cnst22423 = 0.75 * C690;
    gz[179] +=
        ((((cnst22422 - cnst22423) - cnst22421) + cnst22420) + (1.5 * C2202)) -
        (1.5 * C2223);
    const double C55851 = t[1254];
    const double C101890 = C55851 + (zAB * C54877);
    const double C56671 = t[2759];
    const double C6467 = (C56671 + (zAB * C55361)) + (yAB * C101890);
    const double C48721 = t[331];
    const double C43348 = C48721 + (zAB * C48216);
    const double C49128 = t[2527];
    const double C89893 = t[1606];
    const double C89902 = t[126];
    const double C90220 = t[210];
    const double cnst15621 = t[2760];
    const double C49144 =
        (((cnst15621 - ((C49128 * C88836) * cnst3)) + C89893) + C89902) -
        C90220;
    const double C1488 =
        (((C49144 + (zAB * C48465)) + (yAB * C43348)) - C6467) + (zCD * C38202);
    const double C53680 = t[1631];
    const double C101656 = C53680 + (zAB * C52588);
    const double C101767 = t[270];
    const double C5471 = C101767 + (yAB * C101656);
    const double C47569 = t[289];
    const double C42532 = C47569 + (zAB * C47060);
    const double C42920 = t[279];
    const double C732 = ((C42920 + (yAB * C42532)) - C5471) + (zCD * C37242);
    gz[323] +=
        ((((1.5 * C732) - (cnst22422 + cnst22423)) + cnst22421) + cnst22420) -
        (1.5 * C1488);
    const double C102775 = t[1890];
    const double C9924 = C102229 + (zAB * C102775);
    const double C41552 = t[164];
    const double C4113 = (C41552 - C9924) + (zCD * C41534);
    const double C102769 = t[1887];
    const double C9895 = C102223 + (zAB * C102769);
    const double C46424 = t[1888];
    const double C4092 = ((C44488 + (zAB * C46424)) - C9895) + (zCD * C41506);
    const double C3987 = t[839];
    const double cnst22462 = 0.75 * C3987;
    const double C3966 = t[840];
    const double cnst22463 = 0.75 * C3966;
    const double C3861 = t[841];
    const double cnst22464 = 0.75 * C3861;
    const double C3840 = t[843];
    const double cnst22465 = 0.75 * C3840;
    gz[119] +=
        ((((cnst22464 - cnst22465) - cnst22463) + cnst22462) + (1.5 * C4092)) -
        (1.5 * C4113);
    const double C102742 = t[323];
    const double C9787 = (C56671 + (yAB * C55851)) + (yAB * C102742);
    const double C46356 = t[332];
    const double C4008 =
        (((C49144 + (yAB * C48721)) + (yAB * C46356)) - C9787) + (zCD * C41402);
    const double C54504 = t[1614];
    const double C59047 = t[907];
    const double C59514 = t[979];
    const double C9621 =
        (C54504 + (xAB * C59047)) + (xAB * (C59047 + (xAB * C59514)));
    const double C47992 = t[278];
    const double C50837 = t[273];
    const double C51772 = t[329];
    const double cnst22484 =
        ((C47992 + (xAB * C50837)) + (xAB * (C50837 + (xAB * C51772)))) - C9621;
    const double C3882 = cnst22484 + (zCD * C41242);
    gz[143] +=
        ((((1.5 * C3882) - (cnst22464 + cnst22465)) + cnst22463) + cnst22462) -
        (1.5 * C4008);
    const double C34440 = t[2492];
    const double C28712 = C34440 + (zAB * C33723);
    const double C89588 = t[2482];
    const double cnst13329 = t[1236];
    const double cnst6875 = t[742];
    const double C33496 =
        ((cnst13329 - ((C33480 * C88835) * cnst3)) + cnst6875) - C89588;
    const double C89594 = t[2493];
    const double cnst15737 = t[2789];
    const double cnst17888 = t[428];
    const double C33985 =
        ((cnst15737 - ((C33969 * C88835) * cnst3)) + cnst17888) - C89594;
    const double C28327 = C33985 + (zAB * C33496);
    const double C33738 = t[2252];
    const double C89310 = t[430];
    const double C89316 = t[2489];
    const double C89569 = t[75];
    const double cnst15753 = t[2795];
    const double C28720 =
        ((((cnst15753 - ((C34440 * C88835) * cnst3)) + C89310) + C89316) -
         C89569) +
        (zAB * C33738);
    const double C2214 =
        ((C28720 + (yAB * C28327)) - C7434) + (yCD * (C28712 + (yAB * C28318)));
    const double C28688 =
        (((cnst22401 - ((C34408 * C88835) * cnst3)) + C89307) - C89566) +
        (zAB * C33678);
    const double C28291 = t[30];
    const double C2193 = ((C28688 + (yAB * C28291)) - C7405) + (yCD * C23314);
    const double C1458 = t[871];
    const double cnst22520 = 0.75 * C1458;
    const double C1437 = t[873];
    const double cnst22521 = 0.75 * C1437;
    const double C681 = t[874];
    const double cnst22522 = 0.75 * C681;
    const double C702 = t[878];
    const double cnst22523 = 0.75 * C702;
    gy[178] +=
        ((((cnst22523 - cnst22522) - cnst22521) + cnst22520) + (1.5 * C2193)) -
        (1.5 * C2214);
    const double C101021 = t[37];
    const double C67128 = t[244];
    const double C32408 =
        ((cnst15601 - ((C32392 * C88835) * cnst3)) + (C67128 * cnst3)) -
        (C101021 * C89250);
    const double C32913 = t[2264];
    const double C27547 = C32913 + (zAB * C32408);
    const double C67553 = t[2596];
    const double C89202 = t[59];
    const double C89559 = t[2699];
    const double C32640 = (C89202 - ((C67553 * C88836) * cnst3)) - C89559;
    const double C32657 =
        ((cnst15611 - ((C32641 * C88835) * cnst3)) + (3 * C89190)) -
        ((C32640 * p) * cnst3);
    const double C67554 = t[2698];
    const double C73753 = t[55];
    const double C89415 = t[793];
    const double C89686 = t[73];
    const double cnst15147 = t[2599];
    const double cnst15188 = t[2623];
    const double C67613 =
        ((cnst15147 - ((C67554 * C88836) * cnst3)) + C89415) -
        ((((cnst15188 - ((C73753 * C88836) * cnst3)) - C89686) * p) * cnst3);
    const double cnst4847 = t[1644];
    const double C33344 =
        ((cnst15621 - ((C33336 * C88835) * cnst3)) + (3 * cnst4847)) -
        ((C67613 * p) * cnst3);
    const double C1479 =
        (((C33344 + (zAB * C32657)) + (yAB * C27547)) - C6467) + (yCD * C22410);
    const double C26731 = t[1121];
    const double C27120 = t[1622];
    const double C723 = ((C27120 + (yAB * C26731)) - C5471) + (yCD * C21450);
    gy[322] +=
        ((((1.5 * C723) - (cnst22523 + cnst22522)) + cnst22521) + cnst22520) -
        (1.5 * C1479);
    const double C30648 = t[2248];
    const double C30656 = t[2255];
    const double C4104 =
        ((C28720 + (zAB * C30656)) - C9924) + (yCD * (C28712 + (zAB * C30648)));
    const double C30624 = t[2246];
    const double C4083 = ((C28688 + (zAB * C30624)) - C9895) + (yCD * C25714);
    const double C3978 = t[880];
    const double cnst22581 = 0.75 * C3978;
    const double C3957 = t[881];
    const double cnst22582 = 0.75 * C3957;
    const double C3831 = t[885];
    const double cnst22583 = 0.75 * C3831;
    const double C3852 = t[888];
    const double cnst22584 = 0.75 * C3852;
    gy[118] +=
        ((((cnst22584 - cnst22583) - cnst22582) + cnst22581) + (1.5 * C4083)) -
        (1.5 * C4104);
    const double C30555 = t[501];
    const double C3999 =
        (((C33344 + (yAB * C32913)) + (yAB * C30555)) - C9787) + (yCD * C25610);
    const double C32192 = t[1621];
    const double C35030 = t[1494];
    const double C35965 = t[1530];
    const double cnst22598 =
        ((C32192 + (xAB * C35030)) + (xAB * (C35030 + (xAB * C35965)))) - C9621;
    const double C3873 = cnst22598 + (yCD * C25450);
    gy[142] +=
        ((((1.5 * C3873) - (cnst22584 + cnst22583)) + cnst22582) + cnst22581) -
        (1.5 * C3999);
    const double C101910 = t[72];
    const double C101911 = t[2191];
    const double C6051 = C101910 + (zAB * C101911);
    const double C43338 = t[212];
    const double C43339 = t[2372];
    const double C1173 = ((C43338 + (zAB * C43339)) - C6051) + (zCD * C37800);
    const double C101676 = t[2278];
    const double C101677 = t[2170];
    const double C5055 = C101676 + (zAB * C101677);
    const double C42522 = t[2400];
    const double C42523 = t[2377];
    const double C417 = ((C42522 + (zAB * C42523)) - C5055) + (zCD * C36840);
    gz[335] +=
        ((((1.5 * C417) - (cnst22376 + cnst22377)) + cnst22375) + cnst22374) -
        (1.5 * C1173);
    const double C55531 = t[443];
    const double C61784 = t[316];
    const double C88826 = t[349];
    const double cnst3990 = t[1289];
    const double C55500 =
        ((4 * cnst3990) - ((C55531 * C88835) * cnst3)) -
        (((-(((C61784 * C88836) + C88826) * cnst3)) * p) * cnst3);
    const double C55496 = t[812];
    const double C16912 =
        (((C55496 * de) * cnst3) - ((C16944 * C88834) * cnst3)) -
        ((C55500 * p) * cnst3);
    const double C11638 = t[417];
    const double C16913 = t[451];
    const double C5885 = t[813];
    const double C1029 =
        (((C16912 + (yAB * C16913)) + (yAB * C11638)) - C5885) + (xCD * C5888);
    const double C15760 = t[1856];
    const double C16656 = t[1296];
    const double C16664 = t[439];
    const double C5719 = t[818];
    const double cnst22643 =
        ((C15760 + (xAB * C16656)) + (xAB * (C16656 + (xAB * C16664)))) - C5719;
    const double C903 = cnst22643 + (xCD * C5722);
    const double C10821 = t[1858];
    const double C10822 = t[419];
    const double C4889 = t[821];
    const double C273 = ((C10821 + (yAB * C10822)) - C4889) + (xCD * C4892);
    const double C15535 = t[379];
    const double C15536 = t[424];
    const double C52785 = t[824];
    const double cnst22663 =
        (((C52785 * de) * cnst3) - ((C15535 * C88834) * cnst3)) +
        ((2 * C15536) * cnst3);
    const double C52836 = t[1097];
    const double C60066 = t[2415];
    const double C88808 = t[2436];
    const double cnst22670 =
        ((C52836 * C88835) + ((-(((C60066 * C88836) + C88808) * cnst3)) * p)) *
        cnst3;
    const double C15502 = t[380];
    const double C15510 = t[425];
    const double C4690 =
        ((cnst22663 - (((-cnst22670) * p) * cnst3)) + (xAB * C15502)) +
        (xAB * (C15502 + (xAB * C15510)));
    const double C15544 = t[402];
    const double C4723 = t[825];
    const double C147 =
        (C4690 - C4723) +
        (xCD * ((C15535 + (xAB * C15536)) + (xAB * (C15536 + (xAB * C15544)))));
    gx[363] +=
        (((cnst16694 * C147) - (cnst16694 * C273)) - (cnst16694 * C903)) +
        (cnst16694 * C1029);
    const double C7437 = t[2796];
    const double C2205 = (C7437 - C7434) + (xCD * C7438);
    const double C17624 = t[585];
    const double C18113 = t[386];
    const double C12490 = C18113 + (zAB * C17624);
    const double C17871 = t[509];
    const double C18616 = t[2443];
    const double C12888 = C18616 + (zAB * C17871);
    const double C88942 = t[2423];
    const double cnst13426 = t[1306];
    const double cnst6607 = t[584];
    const double C17608 =
        ((cnst13426 - ((C17624 * C88834) * cnst3)) + cnst6607) - C88942;
    const double C88943 = t[2430];
    const double cnst15993 = t[22];
    const double cnst17643 = t[384];
    const double C18097 =
        ((cnst15993 - ((C18113 * C88834) * cnst3)) + cnst17643) - C88943;
    const double C12481 = C18097 + (zAB * C17608);
    const double C17856 = t[1964];
    const double C88962 = t[2438];
    const double cnst10032 = t[2442];
    const double C12880 =
        (((cnst22401 - ((C18616 * C88834) * cnst3)) + cnst10032) - C88962) +
        (zAB * C17856);
    const double C2184 =
        ((C12880 + (yAB * C12481)) - C7405) + (xCD * (C12888 + (yAB * C12490)));
    const double C1449 = t[894];
    const double cnst22701 = 0.75 * C1449;
    const double C1428 = t[904];
    const double cnst22702 = 0.75 * C1428;
    const double C693 = t[908];
    const double cnst22703 = 0.75 * C693;
    const double C672 = t[913];
    const double cnst22704 = 0.75 * C672;
    gx[177] +=
        ((((cnst22703 - cnst22704) - cnst22702) + cnst22701) + (1.5 * C2184)) -
        (1.5 * C2205);
    const double C16600 = t[1938];
    const double C17105 = t[1256];
    const double C11746 = C17105 + (zAB * C16600);
    const double C16849 = t[1023];
    const double C17544 = t[1396];
    const double C6470 = t[2761];
    const double C1470 =
        (C6470 - C6467) + (xCD * ((C17544 + (zAB * C16849)) + (yAB * C11746)));
    const double C15442 = t[1923];
    const double C15953 = t[854];
    const double C10930 = C15953 + (zAB * C15442);
    const double C52623 = t[409];
    const double C88400 = t[423];
    const double C88844 = t[2197];
    const double C15434 = (C88400 - ((C52623 * C88836) * cnst3)) - C88844;
    const double C52592 = t[1460];
    const double C15425 =
        ((cnst13086 - ((C15442 * C88834) * cnst3)) + (C52592 * cnst3)) -
        ((C15434 * p) * cnst3);
    const double C15937 = t[2204];
    const double C10921 = C15937 + (zAB * C15425);
    const double C11312 = t[476];
    const double C11320 = t[469];
    const double C714 =
        ((C11312 + (yAB * C10921)) - C5471) + (xCD * (C11320 + (yAB * C10930)));
    gx[321] +=
        ((((1.5 * C714) - (cnst22703 + cnst22704)) + cnst22702) + cnst22701) -
        (1.5 * C1470);
    const double C9927 = t[2798];
    const double C4095 = (C9927 - C9924) + (xCD * C9928);
    const double C14816 = t[1965];
    const double C14824 = t[385];
    const double C4074 =
        ((C12880 + (zAB * C14816)) - C9895) + (xCD * (C12888 + (zAB * C14824)));
    const double C3969 = t[914];
    const double cnst22744 = 0.75 * C3969;
    const double C3948 = t[915];
    const double cnst22745 = 0.75 * C3948;
    const double C3843 = t[916];
    const double cnst22746 = 0.75 * C3843;
    const double C3822 = t[917];
    const double cnst22747 = 0.75 * C3822;
    gx[117] +=
        ((((cnst22746 - cnst22747) - cnst22745) + cnst22744) + (1.5 * C4074)) -
        (1.5 * C4095);
    const double C14754 = t[2802];
    const double C9790 = t[2766];
    const double C3990 =
        (C9790 - C9787) + (xCD * ((C17544 + (yAB * C17105)) + (yAB * C14754)));
    const double C16384 = t[474];
    const double C19208 = t[919];
    const double C20143 = t[982];
    const double cnst22764 =
        ((C16384 + (xAB * C19208)) + (xAB * (C19208 + (xAB * C20143)))) - C9621;
    const double C16392 = t[918];
    const double C19223 = t[912];
    const double C20158 = t[905];
    const double C3864 =
        cnst22764 +
        (xCD * ((C16392 + (xAB * C19223)) + (xAB * (C19223 + (xAB * C20158)))));
    gx[141] +=
        ((((1.5 * C3864) - (cnst22746 + cnst22747)) + cnst22745) + cnst22744) -
        (1.5 * C3990);
    const double C102089 = t[709];
    const double C103343 = t[2239];
    const double C103567 = t[568];
    const double C6828 = (C103343 + (yAB * C103567)) + (yAB * C102089);
    const double C12355 = t[735];
    const double C12445 = t[139];
    const double C16992 = t[2250];
    const double C17152 = t[1425];
    const double C17886 = t[592];
    const double C18036 = t[1423];
    const double C1743 =
        (((C16992 + (yAB * C17886)) + (yAB * C12355)) - C6828) +
        (xCD * ((C17152 + (yAB * C18036)) + (yAB * C12445)));
    const double C103055 = t[2308];
    const double C103503 = t[538];
    const double C103509 = t[404];
    const double C6662 =
        (C103055 + (xAB * C103503)) + (xAB * (C103503 + (xAB * C103509)));
    const double C15840 = t[1975];
    const double C17632 = t[557];
    const double C17640 = t[414];
    const double cnst22789 =
        ((C15840 + (xAB * C17632)) + (xAB * (C17632 + (xAB * C17640)))) - C6662;
    const double C16000 = t[1971];
    const double C17792 = t[1387];
    const double C17800 = t[2780];
    const double C1617 =
        cnst22789 +
        (xCD * ((C16000 + (xAB * C17792)) + (xAB * (C17792 + (xAB * C17800)))));
    const double C987 = t[920];
    const double cnst22791 = 0.75 * C987;
    const double C861 = t[922];
    const double cnst22792 = 0.75 * C861;
    const double C231 = t[923];
    const double cnst22793 = 0.75 * C231;
    const double C105 = t[931];
    const double cnst22794 = 0.75 * C105;
    gx[210] +=
        ((((cnst22793 - cnst22794) - cnst22792) + cnst22791) + (1.5 * C1617)) -
        (1.5 * C1743);
    const double C101896 = t[2240];
    const double C101897 = t[1986];
    const double C5998 = C101896 + (zAB * C101897);
    const double C11682 = t[2251];
    const double C11683 = t[2032];
    const double C11772 = t[1427];
    const double C11773 = t[301];
    const double C1113 =
        ((C11682 + (zAB * C11683)) - C5998) + (xCD * (C11772 + (zAB * C11773)));
    const double C101662 = t[2309];
    const double C101663 = t[2067];
    const double C5002 = C101662 + (zAB * C101663);
    const double C10866 = t[1978];
    const double C10867 = t[2070];
    const double C10956 = t[1972];
    const double C10957 = t[275];
    const double C357 =
        ((C10866 + (zAB * C10867)) - C5002) + (xCD * (C10956 + (zAB * C10957)));
    gx[330] +=
        ((((1.5 * C357) - (cnst22793 + cnst22794)) + cnst22792) + cnst22791) -
        (1.5 * C1113);
    const double C12382 = C17931 + (yAB * C17688);
    const double C17680 = t[1369];
    const double C18392 = t[1351];
    const double C7105 = t[143];
    const double C1953 =
        (C7105 - C7102) + (xCD * ((C18392 + (yAB * C17680)) + (xAB * C12382)));
    const double C12346 = C17871 + (yAB * C17624);
    const double C12337 = C17856 + (yAB * C17608);
    const double C17600 = t[1935];
    const double C17616 = t[556];
    const double C18352 = t[1946];
    const double C18360 = t[471];
    const double C1932 =
        (((C18352 + (yAB * C17600)) + (xAB * C12337)) - C7073) +
        (xCD * ((C18360 + (yAB * C17616)) + (xAB * C12346)));
    const double C1197 = t[933];
    const double cnst22830 = 0.75 * C1197;
    const double C1176 = t[937];
    const double cnst22831 = 0.75 * C1176;
    const double C441 = t[939];
    const double cnst22832 = 0.75 * C441;
    const double C420 = t[943];
    const double cnst22833 = 0.75 * C420;
    gx[162] +=
        ((((cnst22832 - cnst22833) - cnst22831) + cnst22830) + (1.5 * C1932)) -
        (1.5 * C1953);
    const double C11602 = C16849 + (yAB * C16600);
    const double C16592 = t[1500];
    const double C17288 = t[1517];
    const double C11880 = C17288 + (yAB * C16592);
    const double C16584 = t[2754];
    const double C16833 = t[2758];
    const double C11593 = C16833 + (yAB * C16584);
    const double C16576 = t[1942];
    const double C88600 = t[1024];
    const double C88860 = t[137];
    const double C11872 =
        (((cnst22031 - ((C17288 * C88834) * cnst3)) + C88600) - C88860) +
        (yAB * C16576);
    const double C1218 =
        ((C11872 + (xAB * C11593)) - C6135) + (xCD * (C11880 + (xAB * C11602)));
    const double C15697 = t[1925];
    const double C10786 = C15697 + (yAB * C15442);
    const double C15681 = t[473];
    const double C10777 = C15681 + (yAB * C15425);
    const double C52607 = t[2543];
    const double C88399 = t[2616];
    const double C88843 = t[2548];
    const double C15433 = (C88399 - ((C52607 * C88836) * cnst3)) - C88843;
    const double C88459 = t[1924];
    const double C15417 =
        ((cnst13096 - ((C15434 * C88834) * cnst3)) + (3 * C88459)) -
        ((C15433 * p) * cnst3);
    const double C52882 = t[377];
    const double C88692 = t[1078];
    const double C88706 = t[381];
    const double cnst22877 =
        (((C88692 - ((C52882 * C88836) * cnst3)) - (C88706 * cnst3)) * p) *
        cnst3;
    const double C16136 = t[472];
    const double cnst8412 = t[1926];
    const double C16128 =
        ((cnst22057 - ((C16136 * C88834) * cnst3)) + (1.5 * cnst8412)) -
        cnst22877;
    const double C462 = (((C16128 + (yAB * C15417)) + (xAB * C10777)) - C5139) +
                        (xCD * ((C16136 + (yAB * C15434)) + (xAB * C10786)));
    gx[306] +=
        ((((1.5 * C462) - (cnst22832 + cnst22833)) + cnst22831) + cnst22830) -
        (1.5 * C1218);
    const double C13325 = t[470];
    const double C13326 = t[360];
    const double C7935 = t[145];
    const double C2583 = (C7935 - C7932) + (xCD * (C13325 + (zAB * C13326)));
    const double C13280 = t[1947];
    const double C13281 = t[2095];
    const double C13289 = t[466];
    const double C13290 = t[356];
    const double C2562 =
        ((C13280 + (zAB * C13281)) - C7903) + (xCD * (C13289 + (zAB * C13290)));
    const double C2457 = t[944];
    const double cnst22893 = 0.75 * C2457;
    const double C2436 = t[945];
    const double cnst22894 = 0.75 * C2436;
    const double C2331 = t[948];
    const double cnst22895 = 0.75 * C2331;
    const double C2310 = t[949];
    const double cnst22896 = 0.75 * C2310;
    gx[42] +=
        ((((cnst22895 - cnst22896) - cnst22894) + cnst22893) + (1.5 * C2562)) -
        (1.5 * C2583);
    const double C13216 = t[732];
    const double C13224 = t[134];
    const double C2478 =
        ((C11872 + (yAB * C13216)) - C7795) + (xCD * (C11880 + (yAB * C13224)));
    const double C18863 = t[1936];
    const double cnst22913 =
        ((C16128 + (xAB * C15681)) + (xAB * (C15681 + (xAB * C18863)))) - C7629;
    const double C18878 = t[1477];
    const double C2352 =
        cnst22913 +
        (xCD * ((C16136 + (xAB * C15697)) + (xAB * (C15697 + (xAB * C18878)))));
    gx[66] +=
        ((((1.5 * C2352) - (cnst22895 + cnst22896)) + cnst22894) + cnst22893) -
        (1.5 * C2478);
    const double C18520 = t[1573];
    const double C12792 = C18520 + (zAB * C17680);
    const double C107186 = t[2470];
    const double C107187 = t[413];
    const double C58399 = t[2280];
    const double C58284 =
        (C107186 - ((C58399 * C88835) * cnst3)) - (C107187 * cnst3);
    const double C102193 = C58284 + (zAB * C56908);
    const double C7268 = C102193 + (xAB * C102117);
    const double cnst22931 = (C58284 * de) * cnst3;
    const double C58403 = t[892];
    const double C61047 = t[830];
    const double C88741 = t[772];
    const double C89034 = t[1929];
    const double C53638 =
        (C88741 - ((C58403 * C88835) * cnst3)) -
        ((((C88741 - ((C61047 * C88835) * cnst3)) - C89034) * p) * cnst3);
    const double C18512 = ((cnst22931 - ((C18520 * C88834) * cnst3)) + C88660) -
                          ((C53638 * p) * cnst3);
    const double C17664 = t[1408];
    const double C12784 = C18512 + (zAB * C17664);
    const double C12517 = t[2792];
    const double C2079 =
        ((C12784 + (xAB * C12517)) - C7268) + (xCD * (C12792 + (xAB * C12526)));
    const double C18488 = t[2429];
    const double C12760 = C18488 + (zAB * C17616);
    const double C58224 = t[31];
    const double C102187 = C58224 + (zAB * C56788);
    const double C7239 = C102187 + (xAB * C102110);
    const double C88657 = t[388];
    const double C88658 = t[2428];
    const double C88869 = t[2632];
    const double cnst16011 = t[32];
    const double C12752 =
        ((((cnst16011 - ((C18488 * C88834) * cnst3)) + C88657) + C88658) -
         C88869) +
        (zAB * C17600);
    const double C2058 =
        ((C12752 + (xAB * C12481)) - C7239) + (xCD * (C12760 + (xAB * C12490)));
    const double C1323 = t[951];
    const double cnst22960 = 0.75 * C1323;
    const double C1302 = t[952];
    const double cnst22961 = 0.75 * C1302;
    const double C567 = t[954];
    const double cnst22962 = 0.75 * C567;
    const double C546 = t[955];
    const double cnst22963 = 0.75 * C546;
    gx[207] +=
        ((((cnst22962 - cnst22963) - cnst22961) + cnst22960) + (1.5 * C2058)) -
        (1.5 * C2079);
    const double C101965 = t[318];
    const double C6301 = C101965 + (xAB * C101890);
    const double C11737 = t[2755];
    const double C12000 = t[1950];
    const double C12008 = t[2800];
    const double C1344 =
        ((C12000 + (xAB * C11737)) - C6301) + (xCD * (C12008 + (xAB * C11746)));
    const double C54266 = t[1128];
    const double C5305 = (C54266 + (zAB * C52573)) + (xAB * C101656);
    const double C52608 = t[2547];
    const double C59964 = t[2608];
    const double C88693 = t[953];
    const double C88707 = t[2544];
    const double C89027 = t[2631];
    const double cnst14985 = t[2473];
    const double C52698 =
        ((C88707 - ((C52608 * C88836) * cnst3)) + C88693) -
        ((((cnst14985 - ((C59964 * C88836) * cnst3)) - C89027) * p) * cnst3);
    const double C16264 = t[2203];
    const double cnst13106 = t[1130];
    const double cnst2842 = t[855];
    const double C16256 =
        ((cnst13106 - ((C16264 * C88834) * cnst3)) + (3 * cnst2842)) -
        ((C52698 * p) * cnst3);
    const double C588 = (((C16256 + (zAB * C15417)) + (xAB * C10921)) - C5305) +
                        (xCD * ((C16264 + (zAB * C15434)) + (xAB * C10930)));
    gx[351] +=
        ((((1.5 * C588) - (cnst22962 + cnst22963)) + cnst22961) + cnst22960) -
        (1.5 * C1344);
    const double C102559 = t[1883];
    const double C8928 = C102193 + (zAB * C102559);
    const double C14080 = t[1409];
    const double C14088 = t[467];
    const double C3339 =
        ((C12784 + (zAB * C14080)) - C8928) + (xCD * (C12792 + (zAB * C14088)));
    const double C102553 = t[1870];
    const double C8899 = C102187 + (zAB * C102553);
    const double C14048 = t[1943];
    const double C14056 = t[464];
    const double C3318 =
        ((C12752 + (zAB * C14048)) - C8899) + (xCD * (C12760 + (zAB * C14056)));
    const double C3213 = t[956];
    const double cnst23013 = 0.75 * C3213;
    const double C3192 = t[957];
    const double cnst23014 = 0.75 * C3192;
    const double C3087 = t[958];
    const double cnst23015 = 0.75 * C3087;
    const double C3066 = t[959];
    const double cnst23016 = 0.75 * C3066;
    gx[267] +=
        ((((cnst23015 - cnst23016) - cnst23014) + cnst23013) + (1.5 * C3318)) -
        (1.5 * C3339);
    const double C102525 = t[325];
    const double C102526 = t[282];
    const double C8791 = C102525 + (yAB * C102526);
    const double C13976 = t[1953];
    const double C13977 = t[480];
    const double C13985 = t[2803];
    const double C13986 = t[477];
    const double C3234 =
        ((C13976 + (yAB * C13977)) - C8791) + (xCD * (C13985 + (yAB * C13986)));
    const double C59280 = t[842];
    const double C8625 =
        (C54266 + (xAB * C53680)) + (xAB * (C53680 + (xAB * C59280)));
    const double C19455 = t[856];
    const double cnst23037 =
        ((C16256 + (xAB * C15937)) + (xAB * (C15937 + (xAB * C19455)))) - C8625;
    const double C19470 = t[848];
    const double C3108 =
        cnst23037 +
        (xCD * ((C16264 + (xAB * C15953)) + (xAB * (C15953 + (xAB * C19470)))));
    gx[291] +=
        ((((1.5 * C3108) - (cnst23015 + cnst23016)) + cnst23014) + cnst23013) -
        (1.5 * C3234);
    const double C33488 = t[2230];
    const double C89603 = t[2475];
    const double cnst9447 = t[2284];
    const double C28592 =
        (((cnst22931 - ((C34312 * C88835) * cnst3)) + cnst9447) - C89603) +
        (zAB * C33488);
    const double C2088 = ((C28592 + (xAB * C28327)) - C7268) + (yCD * C23182);
    const double C23163 = t[35];
    const double C2067 = (C23163 - C7239) + (yCD * C23154);
    const double C1332 = t[960];
    const double cnst23055 = 0.75 * C1332;
    const double C1311 = t[963];
    const double cnst23056 = 0.75 * C1311;
    const double C576 = t[965];
    const double cnst23057 = 0.75 * C576;
    const double C555 = t[966];
    const double cnst23058 = 0.75 * C555;
    gy[208] +=
        ((((cnst23057 - cnst23058) - cnst23056) + cnst23055) + (1.5 * C2067)) -
        (1.5 * C2088);
    const double C27808 = t[498];
    const double C1353 = ((C27808 + (xAB * C27547)) - C6301) + (yCD * C22250);
    const double C21299 = t[1132];
    const double C597 = (C21299 - C5305) + (yCD * C21290);
    gy[352] +=
        ((((1.5 * C597) - (cnst23057 + cnst23058)) + cnst23056) + cnst23055) -
        (1.5 * C1353);
    const double C29888 = t[2233];
    const double C3348 = ((C28592 + (zAB * C29888)) - C8928) + (yCD * C24782);
    const double C24763 = t[38];
    const double C3327 = (C24763 - C8899) + (yCD * C24754);
    const double C3222 = t[967];
    const double cnst23081 = 0.75 * C3222;
    const double C3201 = t[968];
    const double cnst23082 = 0.75 * C3201;
    const double C3096 = t[969];
    const double cnst23083 = 0.75 * C3096;
    const double C3075 = t[970];
    const double cnst23084 = 0.75 * C3075;
    gy[268] +=
        ((((cnst23083 - cnst23084) - cnst23082) + cnst23081) + (1.5 * C3327)) -
        (1.5 * C3348);
    const double C29786 = t[502];
    const double C29787 = t[1626];
    const double C3243 = ((C29786 + (yAB * C29787)) - C8791) + (yCD * C24650);
    const double C24499 = t[1140];
    const double C3117 = (C24499 - C8625) + (yCD * C24490);
    gy[292] +=
        ((((1.5 * C3117) - (cnst23083 + cnst23084)) + cnst23082) + cnst23081) -
        (1.5 * C3243);
    const double C28165 = t[759];
    const double C32816 = t[2269];
    const double C33708 = t[791];
    const double C22701 = (C32816 + (yAB * C33708)) + (yAB * C28165);
    const double C1752 = (C22701 - C6828) + (yCD * C22757);
    const double C31664 = t[2312];
    const double C33456 = t[750];
    const double C33464 = t[449];
    const double C22541 =
        (C31664 + (xAB * C33456)) + (xAB * (C33456 + (xAB * C33464)));
    const double C1626 = (C22541 - C6662) + (yCD * C22597);
    const double C996 = t[1010];
    const double cnst23111 = 0.75 * C996;
    const double C870 = t[1013];
    const double cnst23112 = 0.75 * C870;
    const double C240 = t[1015];
    const double cnst23113 = 0.75 * C240;
    const double C114 = t[1018];
    const double cnst23114 = 0.75 * C114;
    gy[211] +=
        ((((cnst23113 - cnst23114) - cnst23112) + cnst23111) + (1.5 * C1626)) -
        (1.5 * C1752);
    const double C27492 = t[2272];
    const double C27493 = t[2355];
    const double C21901 = C27492 + (zAB * C27493);
    const double C1122 = (C21901 - C5998) + (yCD * C21957);
    const double C26676 = t[2313];
    const double C26677 = t[2333];
    const double C20941 = C26676 + (zAB * C26677);
    const double C366 = (C20941 - C5002) + (yCD * C20997);
    gy[331] +=
        ((((1.5 * C366) - (cnst23113 + cnst23114)) + cnst23112) + cnst23111) -
        (1.5 * C1122);
    const double C28183 = C33738 + (yAB * C33496);
    const double C34192 = t[2236];
    const double C1962 =
        (((C34192 + (yAB * C33488)) + (xAB * C28183)) - C7102) + (yCD * C23022);
    const double C34160 = t[2218];
    const double C1941 =
        (((C34160 + (yAB * C33424)) + (xAB * C28147)) - C7073) + (yCD * C22994);
    const double C1206 = t[1021];
    const double cnst23142 = 0.75 * C1206;
    const double C1185 = t[1026];
    const double cnst23143 = 0.75 * C1185;
    const double C450 = t[1028];
    const double cnst23144 = 0.75 * C450;
    const double C429 = t[1030];
    const double cnst23145 = 0.75 * C429;
    gy[163] +=
        ((((cnst23144 - cnst23145) - cnst23143) + cnst23142) + (1.5 * C1941)) -
        (1.5 * C1962);
    const double C27403 = C32657 + (yAB * C32408);
    const double C89413 = t[421];
    const double C89647 = t[422];
    const double C89209 = ((C89413 - ((C67700 * C88836) * cnst3)) - C89647) * p;
    const double C33088 =
        ((cnst22031 - ((C33080 * C88835) * cnst3)) + (3 * cnst21565)) -
        (C89209 * cnst3);
    const double C32400 = t[493];
    const double C27680 = C33088 + (yAB * C32400);
    const double C1227 = ((C27680 + (xAB * C27403)) - C6135) + (yCD * C22090);
    const double C31251 = t[1119];
    const double C31505 = t[1605];
    const double C26587 = C31505 + (yAB * C31251);
    const double C89513 = t[997];
    const double C31936 =
        ((cnst22057 - ((C31928 * C88835) * cnst3)) + C89160) - C89513;
    const double C31243 = t[1125];
    const double C471 =
        (((C31936 + (yAB * C31243)) + (xAB * C26587)) - C5139) + (yCD * C21130);
    gy[307] +=
        ((((1.5 * C471) - (cnst23144 + cnst23145)) + cnst23143) + cnst23142) -
        (1.5 * C1227);
    const double C29126 = t[2237];
    const double C29127 = t[2282];
    const double C2592 = ((C29126 + (zAB * C29127)) - C7932) + (yCD * C23822);
    const double C29090 = t[2219];
    const double C29091 = t[1739];
    const double C2571 = ((C29090 + (zAB * C29091)) - C7903) + (yCD * C23794);
    const double C2466 = t[1031];
    const double cnst23187 = 0.75 * C2466;
    const double C2445 = t[1032];
    const double cnst23188 = 0.75 * C2445;
    const double C2340 = t[1033];
    const double cnst23189 = 0.75 * C2340;
    const double C2319 = t[1034];
    const double cnst23190 = 0.75 * C2319;
    gy[43] +=
        ((((cnst23189 - cnst23190) - cnst23188) + cnst23187) + (1.5 * C2571)) -
        (1.5 * C2592);
    const double C29024 = t[786];
    const double C2487 = ((C27680 + (yAB * C29024)) - C7795) + (yCD * C23690);
    const double C34685 = t[1595];
    const double cnst23203 =
        ((C31936 + (xAB * C31505)) + (xAB * (C31505 + (xAB * C34685)))) - C7629;
    const double C2361 = cnst23203 + (yCD * C23530);
    gy[67] +=
        ((((1.5 * C2361) - (cnst23189 + cnst23190)) + cnst23188) + cnst23187) -
        (1.5 * C2487);
    const double C1761 = (C38566 - C6828) + (zCD * C38549);
    const double C1635 = (C38406 - C6662) + (zCD * C38389);
    const double C1005 = t[1036];
    const double cnst23215 = 0.75 * C1005;
    const double C879 = t[1038];
    const double cnst23216 = 0.75 * C879;
    const double C249 = t[1041];
    const double cnst23217 = 0.75 * C249;
    const double C123 = t[1043];
    const double cnst23218 = 0.75 * C123;
    gz[212] +=
        ((((cnst23217 - cnst23218) - cnst23216) + cnst23215) + (1.5 * C1635)) -
        (1.5 * C1761);
    const double C1131 = (C37766 - C5998) + (zCD * C37749);
    const double C375 = (C36806 - C5002) + (zCD * C36789);
    gz[332] +=
        ((((1.5 * C375) - (cnst23217 + cnst23218)) + cnst23216) + cnst23215) -
        (1.5 * C1131);
    const double C102096 = t[258];
    const double C103355 = t[1039];
    const double C103578 = t[2273];
    const double C6855 = (C103355 + (yAB * C103578)) + (yAB * C102096);
    const double C43993 = t[265];
    const double C48672 = t[2388];
    const double C49560 = t[271];
    const double C38521 = (C48672 + (yAB * C49560)) + (yAB * C43993);
    const double C1782 = (C38521 - C6855) + (zCD * C38575);
    const double C103067 = t[1969];
    const double C103515 = t[1966];
    const double C103521 = t[256];
    const double C6689 =
        (C103067 + (xAB * C103515)) + (xAB * (C103515 + (xAB * C103521)));
    const double C47520 = t[242];
    const double C49312 = t[235];
    const double C49320 = t[263];
    const double C38361 =
        (C47520 + (xAB * C49312)) + (xAB * (C49312 + (xAB * C49320)));
    const double C1656 = (C38361 - C6689) + (zCD * C38415);
    const double C1026 = t[1073];
    const double cnst23249 = 0.75 * C1026;
    const double C900 = t[1077];
    const double cnst23250 = 0.75 * C900;
    const double C270 = t[1081];
    const double cnst23251 = 0.75 * C270;
    const double C144 = t[1085];
    const double cnst23252 = 0.75 * C144;
    gz[221] +=
        ((((cnst23251 - cnst23252) - cnst23250) + cnst23249) + (1.5 * C1656)) -
        (1.5 * C1782);
    const double C101903 = t[1040];
    const double C101904 = t[1894];
    const double C6025 = C101903 + (zAB * C101904);
    const double C43320 = t[2391];
    const double C43321 = t[290];
    const double C37721 = C43320 + (zAB * C43321);
    const double C1152 = (C37721 - C6025) + (zCD * C37775);
    const double C101669 = t[1970];
    const double C101670 = t[1917];
    const double C5029 = C101669 + (zAB * C101670);
    const double C42504 = t[245];
    const double C42505 = t[295];
    const double C36761 = C42504 + (zAB * C42505);
    const double C396 = (C36761 - C5029) + (zCD * C36815);
    gz[341] +=
        ((((1.5 * C396) - (cnst23251 + cnst23252)) + cnst23250) + cnst23249) -
        (1.5 * C1152);
    const double C86515 = t[127];
    const double C81966 = -(((C86515 * C88835) + C90090) * cnst3);
    const double C90087 = t[209];
    const double C90319 = t[171];
    const double C81730 =
        (C90087 - ((C81966 * C88835) * cnst3)) -
        ((((C90087 - ((C86925 * C88835) * cnst3)) - C90319) * p) * cnst3);
    const double C89936 = C81730 * p;
    const double cnst13143 = t[1145];
    const double C50120 =
        ((cnst22931 - ((C50104 * C88836) * cnst3)) + (3 * cnst13143)) -
        (C89936 * cnst3);
    const double C44392 = C50120 + (zAB * C49296);
    const double C44128 = t[158];
    const double C2097 = ((C44392 + (xAB * C44128)) - C7268) + (zCD * C38974);
    const double C38964 = t[216];
    const double C2076 = (C38964 - C7239) + (zCD * C38946);
    const double C1341 = t[1087];
    const double cnst23296 = 0.75 * C1341;
    const double C1320 = t[1088];
    const double cnst23297 = 0.75 * C1320;
    const double C585 = t[1089];
    const double cnst23298 = 0.75 * C585;
    const double C564 = t[1090];
    const double cnst23299 = 0.75 * C564;
    gz[209] +=
        ((((cnst23298 - cnst23299) - cnst23297) + cnst23296) + (1.5 * C2076)) -
        (1.5 * C2097);
    const double C43608 = t[322];
    const double C1362 = ((C43608 + (xAB * C43348)) - C6301) + (zCD * C38042);
    const double C89803 = t[1628];
    const double C89809 = t[343];
    const double C90177 = t[241];
    const double C47864 =
        (((cnst13106 - ((C47848 * C88836) * cnst3)) + C89803) + C89809) -
        C90177;
    const double C606 =
        (((C47864 + (zAB * C47052)) + (xAB * C42532)) - C5305) + (zCD * C37082);
    gz[353] +=
        ((((1.5 * C606) - (cnst23298 + cnst23299)) + cnst23297) + cnst23296) -
        (1.5 * C1362);
    const double C45688 = t[1885];
    const double C3357 = ((C44392 + (zAB * C45688)) - C8928) + (zCD * C40574);
    const double C40564 = t[219];
    const double C3336 = (C40564 - C8899) + (zCD * C40546);
    const double C3231 = t[1091];
    const double cnst23329 = 0.75 * C3231;
    const double C3210 = t[1092];
    const double cnst23330 = 0.75 * C3210;
    const double C3105 = t[1093];
    const double cnst23331 = 0.75 * C3105;
    const double C3084 = t[1094];
    const double cnst23332 = 0.75 * C3084;
    gz[269] +=
        ((((cnst23331 - cnst23332) - cnst23330) + cnst23329) + (1.5 * C3336)) -
        (1.5 * C3357);
    const double C45587 = t[333];
    const double C45588 = t[288];
    const double C3252 = ((C45587 + (yAB * C45588)) - C8791) + (zCD * C40442);
    const double C51084 = t[285];
    const double cnst23345 =
        ((C47864 + (xAB * C47569)) + (xAB * (C47569 + (xAB * C51084)))) - C8625;
    const double C3126 = cnst23345 + (zCD * C40282);
    gz[293] +=
        ((((1.5 * C3126) - (cnst23331 + cnst23332)) + cnst23330) + cnst23329) -
        (1.5 * C3252);
    const double C27591 = t[2260];
    const double C27592 = t[2189];
    const double C22008 = C27591 + (zAB * C27592);
    const double C27573 = t[1865];
    const double C27574 = t[64];
    const double C21974 = C27573 + (zAB * C27574);
    const double C1157 = C21974 + (xCD * C22008);
    const double cnst23354 = 1.5 * C1157;
    const double cnst23355 = 0.75 * C1036;
    const double cnst23356 = 0.75 * C910;
    const double C26775 = t[228];
    const double C26776 = t[1113];
    const double C21048 = C26775 + (zAB * C26776);
    const double C26757 = t[225];
    const double C26758 = t[66];
    const double C21014 = C26757 + (zAB * C26758);
    const double C401 = C21014 + (xCD * C21048);
    const double cnst23361 = 0.75 * C149;
    const double C275 = 1 * C280;
    const double cnst23362 = 0.75 * C275;
    const double cnst23366 =
        cnst23355 + (cnst23356 + ((1.5 * C401) - (cnst23362 + cnst23361)));
    gy[333] += cnst23366 - cnst23354;
    gx[334] += cnst23366 - cnst23354;
    const double C12472 = t[334];
    const double C17200 = t[1386];
    const double C18081 = t[1343];
    const double C6884 = (C17200 + (yAB * C18081)) + (yAB * C12472);
    const double C12400 = t[335];
    const double C17072 = t[1703];
    const double C17961 = t[1625];
    const double C1792 =
        ((C17072 + (yAB * C17961)) + (yAB * C12400)) + (yCD * C6884);
    const double cnst23372 = 1.5 * C1792;
    const double C31840 = t[192];
    const double C33632 = t[175];
    const double C33640 = t[163];
    const double C22648 =
        (C31840 + (xAB * C33632)) + (xAB * (C33632 + (xAB * C33640)));
    const double C31808 = t[224];
    const double C33600 = t[193];
    const double C33608 = t[554];
    const double C22614 =
        (C31808 + (xAB * C33600)) + (xAB * (C33600 + (xAB * C33608)));
    const double C1661 = C22614 + (xCD * C22648);
    const double cnst23384 =
        (((cnst23362 - cnst23361) - cnst23356) + cnst23355) + (1.5 * C1661);
    gx[214] += cnst23384 - cnst23372;
    gy[213] += cnst23384 - cnst23372;
    const double C12364 = t[891];
    const double C12463 = t[890];
    const double C17008 = t[1035];
    const double C17184 = t[1250];
    const double C17901 = t[2445];
    const double C18066 = t[972];
    const double C1764 =
        (((C17008 + (yAB * C17901)) + (yAB * C12364)) - C6855) +
        (xCD * ((C17184 + (yAB * C18066)) + (yAB * C12463)));
    const double C15856 = t[2633];
    const double C17648 = t[2431];
    const double C17656 = t[389];
    const double cnst23399 =
        ((C15856 + (xAB * C17648)) + (xAB * (C17648 + (xAB * C17656)))) - C6689;
    const double C16032 = t[2200];
    const double C17824 = t[776];
    const double C17832 = t[2715];
    const double C1638 =
        cnst23399 +
        (xCD * ((C16032 + (xAB * C17824)) + (xAB * (C17824 + (xAB * C17832)))));
    const double C1008 = t[1095];
    const double cnst23401 = 0.75 * C1008;
    const double C882 = t[1096];
    const double cnst23402 = 0.75 * C882;
    const double C126 = t[1098];
    const double cnst23403 = 0.75 * C126;
    const double C252 = t[1099];
    const double cnst23404 = 0.75 * C252;
    gx[219] +=
        ((((cnst23404 - cnst23403) - cnst23402) + cnst23401) + (1.5 * C1638)) -
        (1.5 * C1764);
    const double C11691 = t[1037];
    const double C11692 = t[1900];
    const double C11790 = t[1251];
    const double C11791 = t[432];
    const double C1134 =
        ((C11691 + (zAB * C11692)) - C6025) + (xCD * (C11790 + (zAB * C11791)));
    const double C10875 = t[2634];
    const double C10876 = t[1920];
    const double C10974 = t[2201];
    const double C10975 = t[418];
    const double C378 =
        ((C10875 + (zAB * C10876)) - C5029) + (xCD * (C10974 + (zAB * C10975)));
    gx[339] +=
        ((((1.5 * C378) - (cnst23404 + cnst23403)) + cnst23402) + cnst23401) -
        (1.5 * C1134);
    const double C28192 = t[488];
    const double C28264 = t[487];
    const double C32864 = t[76];
    const double C32992 = t[2259];
    const double C33753 = t[2494];
    const double C33873 = t[1520];
    const double C1794 =
        (((C32864 + (yAB * C33753)) + (yAB * C28192)) - C6881) +
        (yCD * ((C32992 + (yAB * C33873)) + (yAB * C28264)));
    const double C31712 = t[2296];
    const double C33504 = t[2289];
    const double C33512 = t[431];
    const double cnst23434 =
        ((C31712 + (xAB * C33504)) + (xAB * (C33504 + (xAB * C33512)))) - C6715;
    const double C1668 = cnst23434 + (yCD * C22648);
    const double C1038 = t[1102];
    const double cnst23436 = 0.75 * C1038;
    const double C912 = t[1103];
    const double cnst23437 = 0.75 * C912;
    const double C156 = t[1107];
    const double cnst23438 = 0.75 * C156;
    const double C282 = t[1108];
    const double cnst23439 = 0.75 * C282;
    gy[214] +=
        ((((cnst23439 - cnst23438) - cnst23437) + cnst23436) + (1.5 * C1668)) -
        (1.5 * C1794);
    const double C27519 = t[77];
    const double C27520 = t[2198];
    const double C1164 = ((C27519 + (zAB * C27520)) - C6051) + (yCD * C22008);
    const double C26703 = t[2297];
    const double C26704 = t[2176];
    const double C408 = ((C26703 + (zAB * C26704)) - C5055) + (yCD * C21048);
    gy[334] +=
        ((((1.5 * C408) - (cnst23439 + cnst23438)) + cnst23437) + cnst23436) -
        (1.5 * C1164);
    const double C28246 = t[889];
    const double C32960 = t[1861];
    const double C33843 = t[1686];
    const double C1773 =
        (((C32960 + (yAB * C33843)) + (yAB * C28246)) - C6855) + (yCD * C22783);
    const double C1647 = (C22614 - C6689) + (yCD * C22623);
    const double cnst23464 = 0.75 * C1017;
    const double cnst23465 = 0.75 * C891;
    const double cnst23466 = 0.75 * C261;
    const double cnst23467 = 0.75 * C135;
    gy[220] +=
        ((((cnst23466 - cnst23467) - cnst23465) + cnst23464) + (1.5 * C1647)) -
        (1.5 * C1773);
    const double C1143 = (C21974 - C6025) + (yCD * C21983);
    const double C387 = (C21014 - C5029) + (yCD * C21023);
    gy[340] +=
        ((((1.5 * C387) - (cnst23466 + cnst23467)) + cnst23465) + cnst23464) -
        (1.5 * C1143);
    const double C49336 = t[185];
    const double C49825 = t[463];
    const double C44146 = C49825 + (zAB * C49336);
    const double C49575 = t[195];
    const double C50264 = t[374];
    const double C44536 = C50264 + (zAB * C49575);
    const double C39162 = C44536 + (yAB * C44146);
    const double C39161 = t[852];
    const double cnst0 = t[0];
    const double cnst23486 = cnst0 * (C39161 + (xCD * C39162));
    const double cnst23487 = 0.5 * cnst0;
    const double C1432 = t[174];
    const double C676 = t[184];
    const double C697 = t[178];
    const double C718 = t[1059];
    const double cnst23498 =
        (((cnst20824 * C676) + (cnst20824 * C697)) - (cnst23487 * C718)) +
        (cnst20824 * C1432);
    const double C1453 = t[167];
    const double C1474 = t[1056];
    const double C2188 = t[1053];
    const double cnst23501 =
        ((cnst23498 + (cnst20824 * C1453)) - (cnst23487 * C1474)) -
        (cnst23487 * C2188);
    const double C2209 = t[1046];
    const double cnst23502 = cnst23501 - (cnst23487 * C2209);
    gz[171] += cnst23502 + cnst23486;
    gx[173] += cnst23486 + cnst23502;
    const double C46472 = t[146];
    const double C41562 = C44536 + (zAB * C46472);
    const double C41561 = t[857];
    const double cnst23505 = cnst0 * (C41561 + (xCD * C41562));
    const double C3826 = t[190];
    const double C3847 = t[189];
    const double C3868 = t[1070];
    const double C3952 = t[188];
    const double cnst23516 =
        (((cnst20824 * C3826) + (cnst20824 * C3847)) - (cnst23487 * C3868)) +
        (cnst20824 * C3952);
    const double C3973 = t[187];
    const double C3994 = t[1067];
    const double C4078 = t[1063];
    const double cnst23519 =
        ((cnst23516 + (cnst20824 * C3973)) - (cnst23487 * C3994)) -
        (cnst23487 * C4078);
    const double C4099 = t[1061];
    const double cnst23520 = cnst23519 - (cnst23487 * C4099);
    gz[111] += cnst23520 + cnst23505;
    gx[113] += cnst23505 + cnst23520;
    const double C12454 = t[862];
    const double C17168 = t[1452];
    const double C18051 = t[1436];
    const double C1785 =
        (((C17168 + (yAB * C18051)) + (yAB * C12454)) - C6881) + (xCD * C6884);
    const double C16016 = t[1822];
    const double C17808 = t[1958];
    const double C17816 = t[2817];
    const double cnst23533 =
        ((C16016 + (xAB * C17808)) + (xAB * (C17808 + (xAB * C17816)))) - C6715;
    const double C16048 = t[999];
    const double C17840 = t[996];
    const double C17848 = t[1955];
    const double C1659 =
        cnst23533 +
        (xCD * ((C16048 + (xAB * C17840)) + (xAB * (C17840 + (xAB * C17848)))));
    const double cnst23535 = 0.75 * C1029;
    const double cnst23536 = 0.75 * C903;
    const double cnst23537 = 0.75 * C273;
    const double cnst23538 = 0.75 * C147;
    gx[213] +=
        ((((cnst23537 - cnst23538) - cnst23536) + cnst23535) + (1.5 * C1659)) -
        (1.5 * C1785);
    const double C11781 = t[1453];
    const double C11782 = t[440];
    const double C11799 = t[1389];
    const double C11800 = t[406];
    const double C1155 =
        ((C11781 + (zAB * C11782)) - C6051) + (xCD * (C11799 + (zAB * C11800)));
    const double C10965 = t[1823];
    const double C10966 = t[426];
    const double C10983 = t[1000];
    const double C10984 = t[403];
    const double C399 =
        ((C10965 + (zAB * C10966)) - C5055) + (xCD * (C10983 + (zAB * C10984)));
    gx[333] +=
        ((((1.5 * C399) - (cnst23537 + cnst23538)) + cnst23536) + cnst23535) -
        (1.5 * C1155);
    const double C33544 = t[1534];
    const double C34033 = t[1476];
    const double C28354 = C34033 + (zAB * C33544);
    const double C33536 = t[1472];
    const double C34344 = t[1554];
    const double C28616 = C34344 + (zAB * C33536);
    const double C23210 = C28616 + (xAB * C28354);
    const double C23209 = t[91];
    const double cnst23561 = cnst0 * (C23209 + (xCD * C23210));
    const double cnst23572 =
        (((cnst20824 * C548) + (cnst20824 * C569)) - (cnst23487 * C590)) +
        (cnst20824 * C1304);
    const double cnst23575 =
        ((cnst23572 + (cnst20824 * C1325)) - (cnst23487 * C1346)) -
        (cnst23487 * C2060);
    const double cnst23576 = cnst23575 - (cnst23487 * C2081);
    gy[201] += cnst23576 + cnst23561;
    gx[202] += cnst23561 + cnst23576;
    const double C29912 = t[1564];
    const double C24810 = C28616 + (zAB * C29912);
    const double C24809 = t[92];
    const double cnst23579 = cnst0 * (C24809 + (xCD * C24810));
    const double cnst23590 =
        (((cnst20824 * C3068) + (cnst20824 * C3089)) - (cnst23487 * C3110)) +
        (cnst20824 * C3194);
    const double cnst23593 =
        ((cnst23590 + (cnst20824 * C3215)) - (cnst23487 * C3236)) -
        (cnst23487 * C3320);
    const double cnst23594 = cnst23593 - (cnst23487 * C3341);
    gy[261] += cnst23594 + cnst23579;
    gx[262] += cnst23579 + cnst23594;
    const double C28399 = t[48];
    const double C34113 = t[47];
    const double C69882 = t[1473];
    const double C89297 = t[1552];
    const double C22943 =
        ((zAB * C34113) - (((C69882 * C88834) + C89297) * cnst3)) +
        (zAB * C28399);
    const double C101028 = t[15];
    const double C101241 = t[1486];
    const double C101496 = t[1502];
    const double C74762 = t[1466];
    const double C88407 = t[10];
    const double cnst4 = t[9];
    const double C74913 =
        (5 * C101496) - (((C74762 * C88407) * cnst4) + (C101028 * C101241));
    const double C89290 = t[1531];
    const double C69883 =
        ((5 * C89290) - ((C74762 * C88836) * cnst3)) - ((C74913 * p) * cnst3);
    const double cnst13759 = t[1475];
    const double cnst4601 = t[1533];
    const double C34032 = (((2 * cnst4601) - (C88836 * cnst13759)) + C89290) -
                          ((C69883 * p) * cnst3);
    const double C101134 = t[90];
    const double C101507 = t[1498];
    const double C95039 = t[1483];
    const double C96349 = t[1555];
    const double cnst50 = t[23];
    const double C95534 = (5 * C101507) - (((C95039 * C88407) * cnst4) +
                                           ((C96349 * C101134) * cnst50));
    const double C101128 = t[33];
    const double C88397 = t[28];
    const double cnst23642 =
        ((-(((C74913 * C88397) * cnst4) + ((C95534 * C101128) * cnst50))) * p) *
        cnst3;
    const double C75003 = t[1541];
    const double cnst13811 = t[1539];
    const double cnst23644 =
        ((((2.5 * cnst13811) - ((C75003 * C88836) * cnst3)) - cnst23642) * p) *
        cnst3;
    const double C70029 = t[1551];
    const double C89444 = t[56];
    const double cnst13710 = t[1446];
    const double C89295 =
        ((((2 * cnst13710) - ((C70029 * C88836) * cnst3)) + C89444) -
         cnst23644) *
        p;
    const double C28345 = t[83];
    const double C34017 = t[82];
    const double C22889 =
        ((zAB * C34017) - (((C34032 * C88834) + C89295) * cnst3)) +
        (zAB * C28345);
    const double cnst23647 = cnst0 * (C22889 + (zCD * C22943));
    const double cnst20866 = t[1003];
    const double cnst20886 = t[1007];
    const double cnst23657 =
        (((cnst20886 + cnst20866) - (cnst23487 * C394)) + (cnst20824 * C893)) +
        (cnst20824 * C1019);
    const double cnst23660 =
        ((cnst23657 - (cnst23487 * C1150)) - (cnst23487 * C1654)) -
        (cnst23487 * C1780);
    gy[191] += cnst23660 + cnst23647;
    gz[190] += cnst23647 + cnst23660;
    const double C69257 = t[277];
    const double C89312 = t[84];
    const double cnst660 = t[157];
    const double C33576 =
        (((C69257 * cnst3) - ((C33544 * C88836) * cnst3)) + cnst660) -
        (C101021 * C89312);
    const double C89273 = t[1535];
    const double C34065 =
        (((3 * C89273) - ((C34033 * C88836) * cnst3)) + cnst4601) -
        ((C34032 * p) * cnst3);
    const double C28372 = C34065 + (zAB * C33576);
    const double cnst4518 = t[1495];
    const double C34360 =
        (((3 * cnst4518) - ((C34344 * C88836) * cnst3)) + cnst13710) -
        (C89295 * cnst3);
    const double C33568 = t[1574];
    const double C28632 = C34360 + (zAB * C33568);
    const double cnst23684 =
        cnst0 * ((C28632 + (xAB * C28372)) + (zCD * C23210));
    const double cnst23695 =
        (((cnst20824 * C562) + (cnst20824 * C583)) - (cnst23487 * C604)) +
        (cnst20824 * C1318);
    const double cnst23698 =
        ((cnst23695 + (cnst20824 * C1339)) - (cnst23487 * C1360)) -
        (cnst23487 * C2074);
    const double cnst23699 = cnst23698 - (cnst23487 * C2095);
    gy[203] += cnst23699 + cnst23684;
    gz[202] += cnst23684 + cnst23699;
    const double C29928 = t[1576];
    const double cnst23702 =
        cnst0 * ((C28632 + (zAB * C29928)) + (zCD * C24810));
    const double cnst23713 =
        (((cnst20824 * C3082) + (cnst20824 * C3103)) - (cnst23487 * C3124)) +
        (cnst20824 * C3208);
    const double cnst23716 =
        ((cnst23713 + (cnst20824 * C3229)) - (cnst23487 * C3250)) -
        (cnst23487 * C3334);
    const double cnst23717 = cnst23716 - (cnst23487 * C3355);
    gy[263] += cnst23717 + cnst23702;
    gz[262] += cnst23702 + cnst23717;
    const double cnst23718 = 0.375 * cnst0;
    const double C43150 = t[573];
    const double C48368 = t[562];
    const double C48369 = t[2006];
    const double C37534 = (C48368 + (yAB * C48369)) + (yAB * C43150);
    const double C37533 = t[564];
    const double C949 = C37533 + (xCD * C37534);
    const double cnst23722 = cnst23718 * C949;
    const double C43114 = t[580];
    const double C48304 = t[767];
    const double C48305 = t[2105];
    const double C37506 = (C48304 + (yAB * C48305)) + (yAB * C43114);
    const double C43105 = t[600];
    const double C48289 = t[173];
    const double C90202 = t[778];
    const double cnst12458 = t[766];
    const double C37505 =
        (((cnst12458 - ((C48304 * C88834) * cnst3)) - C90202) +
         (yAB * C48289)) +
        (yAB * C43105);
    const double C928 = C37505 + (xCD * C37506);
    const double C47216 = t[1857];
    const double C48112 = t[93];
    const double C48120 = t[154];
    const double C37374 =
        (C47216 + (xAB * C48112)) + (xAB * (C48112 + (xAB * C48120)));
    const double C37373 = t[566];
    const double C823 = C37373 + (xCD * C37374);
    const double C47152 = t[1893];
    const double C48048 = t[672];
    const double C48056 = t[2099];
    const double C37346 =
        (C47152 + (xAB * C48048)) + (xAB * (C48048 + (xAB * C48056)));
    const double C47136 = t[754];
    const double C48032 = t[747];
    const double C48040 = t[170];
    const double C802 =
        ((C47136 + (xAB * C48032)) + (xAB * (C48032 + (xAB * C48040)))) +
        (xCD * C37346);
    const double C42333 = t[736];
    const double C42334 = t[587];
    const double C36574 = C42333 + (yAB * C42334);
    const double C36573 = t[569];
    const double C193 = C36573 + (xCD * C36574);
    const double C42297 = t[741];
    const double C42298 = t[593];
    const double C36546 = C42297 + (yAB * C42298);
    const double C42288 = t[757];
    const double C42289 = t[602];
    const double C172 = (C42288 + (yAB * C42289)) + (xCD * C36546);
    const double cnst23752 = 0.125 * cnst0;
    const double C46881 = t[605];
    const double C46882 = t[2138];
    const double C46890 = t[387];
    const double C36386 =
        (C46881 + (xAB * C46882)) + (xAB * (C46882 + (xAB * C46890)));
    const double C101428 = t[752];
    const double C83751 = t[603];
    const double C98632 = t[607];
    const double C87280 =
        ((3 * C101428) * cnst4) -
        (((C83751 * C88397) * cnst4) + ((C98632 * C101128) * cnst50));
    const double C83678 = t[2135];
    const double C83693 =
        (((3 * C83678) * cnst3) - ((C83751 * C88834) * cnst3)) -
        ((C87280 * p) * cnst3);
    const double C76503 = t[604];
    const double C89982 = t[2136];
    const double cnst9005 = t[2137];
    const double C76456 =
        (((2.5 * cnst9005) - ((C76503 * C88834) * cnst3)) + C89982) -
        ((C83693 * p) * cnst3);
    const double C89797 = t[799];
    const double C46864 =
        (((4 * C89797) - ((C46881 * C88834) * cnst3)) + cnst9005) -
        ((C76456 * p) * cnst3);
    const double C46865 = t[606];
    const double C46873 = t[181];
    const double C46 =
        ((C46864 + (xAB * C46865)) + (xAB * (C46865 + (xAB * C46873)))) +
        (xCD * C36386);
    const double cnst23788 = cnst23752 * C46;
    const double C46949 = t[826];
    const double C46950 = t[2051];
    const double C46958 = t[2044];
    const double C36414 =
        (C46949 + (xAB * C46950)) + (xAB * (C46950 + (xAB * C46958)));
    const double C36413 = t[571];
    const double C67 = C36413 + (xCD * C36414);
    const double cnst23793 = cnst23752 * C67;
    const double cnst23794 = cnst23788 - cnst23793;
    const double cnst23798 =
        (((3 * cnst23794) - (cnst23718 * C172)) + (cnst23718 * C193)) -
        (cnst23718 * C802);
    const double cnst23800 =
        (cnst23798 + (cnst23718 * C823)) + (cnst23718 * C928);
    gz[372] += cnst23800 - cnst23722;
    gx[374] += cnst23800 - cnst23722;
    const double C44173 = t[110];
    const double C49873 = t[109];
    const double C81759 = t[151];
    const double C38709 =
        ((zAB * C49873) - (((C81759 * C88834) + (C81966 * p)) * cnst3)) +
        (zAB * C44173);
    const double C44101 = t[114];
    const double C49745 = t[113];
    const double C49760 = t[155];
    const double C38653 =
        ((zAB * C49745) - (((C49760 * C88834) + C89936) * cnst3)) +
        (zAB * C44101);
    const double cnst23813 = cnst0 * (C38653 + (yCD * C38709));
    const double cnst23824 =
        (((cnst20824 * C116) + (cnst20824 * C242)) - (cnst23487 * C368)) +
        (cnst20824 * C872);
    const double cnst23827 =
        ((cnst23824 + (cnst20824 * C998)) - (cnst23487 * C1124)) -
        (cnst23487 * C1628);
    const double cnst23828 = cnst23827 - (cnst23487 * C1754);
    gz[181] += cnst23828 + cnst23813;
    gy[182] += cnst23813 + cnst23828;
    const double C44002 = C49575 + (yAB * C49336);
    const double C49328 = t[131];
    const double C50008 = t[144];
    const double C38842 = (C50008 + (yAB * C49328)) + (xAB * C44002);
    const double C38851 = t[314];
    const double cnst23833 = cnst0 * (C38851 + (yCD * C38842));
    const double cnst23844 =
        (((cnst20824 * C431) + (cnst20824 * C452)) - (cnst23487 * C473)) +
        (cnst20824 * C1187);
    const double cnst23847 =
        ((cnst23844 + (cnst20824 * C1208)) - (cnst23487 * C1229)) -
        (cnst23487 * C1943);
    const double cnst23848 = cnst23847 - (cnst23487 * C1964);
    gz[157] += cnst23848 + cnst23833;
    gy[158] += cnst23833 + cnst23848;
    const double C44945 = t[336];
    const double C44946 = t[1280];
    const double C39642 = C44945 + (zAB * C44946);
    const double C39651 = t[315];
    const double cnst23851 = cnst0 * (C39651 + (yCD * C39642));
    const double cnst23862 =
        (((cnst20824 * C2321) + (cnst20824 * C2342)) - (cnst23487 * C2363)) +
        (cnst20824 * C2447);
    const double cnst23865 =
        ((cnst23862 + (cnst20824 * C2468)) - (cnst23487 * C2489)) -
        (cnst23487 * C2573);
    const double cnst23866 = cnst23865 - (cnst23487 * C2594);
    gz[37] += cnst23866 + cnst23851;
    gy[38] += cnst23851 + cnst23866;
    const double C101132 = t[44];
    const double C101429 = t[817];
    const double C85653 = t[559];
    const double C88402 = t[18];
    const double C98920 = t[563];
    const double C87876 =
        ((3 * C101429) * cnst4) -
        (((C85653 * C88402) * cnst4) + ((C98920 * C101132) * cnst50));
    const double C85590 = t[2002];
    const double C85668 =
        (((3 * C85590) * cnst3) - ((C85653 * C88835) * cnst3)) -
        ((C87876 * p) * cnst3);
    const double C79433 = t[561];
    const double C90057 = t[2003];
    const double cnst8640 = t[2005];
    const double C79462 =
        (((2.5 * cnst8640) - ((C79433 * C88835) * cnst3)) + C90057) -
        ((C85668 * p) * cnst3);
    const double C89891 = t[816];
    const double C48384 =
        (((4 * C89891) - ((C48368 * C88835) * cnst3)) + cnst8640) -
        ((C79462 * p) * cnst3);
    const double C43159 = t[577];
    const double C48385 = t[576];
    const double C956 =
        ((C48384 + (yAB * C48385)) + (yAB * C43159)) + (yCD * C37534);
    const double cnst23898 = cnst23718 * C956;
    const double C37515 = t[618];
    const double C935 = C37515 + (yCD * C37506);
    const double C47232 = t[853];
    const double C48128 = t[2075];
    const double C48136 = t[574];
    const double C830 =
        ((C47232 + (xAB * C48128)) + (xAB * (C48128 + (xAB * C48136)))) +
        (yCD * C37374);
    const double C37355 = t[621];
    const double C809 = C37355 + (yCD * C37346);
    const double C42342 = t[859];
    const double C42343 = t[589];
    const double C200 = (C42342 + (yAB * C42343)) + (yCD * C36574);
    const double C36555 = t[627];
    const double C179 = C36555 + (yCD * C36546);
    const double C36395 = t[624];
    const double C53 = C36395 + (yCD * C36386);
    const double cnst23914 = cnst23752 * C53;
    const double C46967 = t[590];
    const double C46975 = t[588];
    const double C90133 = t[832];
    const double cnst12496 = t[789];
    const double C36423 =
        (((cnst12496 - ((C46949 * C88835) * cnst3)) - C90133) +
         (xAB * C46967)) +
        (xAB * (C46967 + (xAB * C46975)));
    const double C74 = C36423 + (yCD * C36414);
    const double cnst23922 = cnst23752 * C74;
    const double cnst23923 = cnst23914 - cnst23922;
    const double cnst23927 =
        (((3 * cnst23923) - (cnst23718 * C179)) + (cnst23718 * C200)) -
        (cnst23718 * C809);
    const double cnst23929 =
        (cnst23927 + (cnst23718 * C830)) + (cnst23718 * C935);
    gz[373] += cnst23929 - cnst23898;
    gy[374] += cnst23929 - cnst23898;
    const double C38841 = t[266];
    const double cnst23931 = cnst0 * (C38841 + (xCD * C38842));
    const double cnst23942 =
        (((cnst20824 * C424) + (cnst20824 * C445)) - (cnst23487 * C466)) +
        (cnst20824 * C1180);
    const double cnst23945 =
        ((cnst23942 + (cnst20824 * C1201)) - (cnst23487 * C1222)) -
        (cnst23487 * C1936);
    const double cnst23946 = cnst23945 - (cnst23487 * C1957);
    gz[156] += cnst23946 + cnst23931;
    gx[158] += cnst23931 + cnst23946;
    const double C39641 = t[267];
    const double cnst23948 = cnst0 * (C39641 + (xCD * C39642));
    const double cnst23959 =
        (((cnst20824 * C2314) + (cnst20824 * C2335)) - (cnst23487 * C2356)) +
        (cnst20824 * C2440);
    const double cnst23962 =
        ((cnst23959 + (cnst20824 * C2461)) - (cnst23487 * C2482)) -
        (cnst23487 * C2566);
    const double cnst23963 = cnst23962 - (cnst23487 * C2587);
    gz[36] += cnst23963 + cnst23948;
    gx[38] += cnst23948 + cnst23963;
    const double C44083 = t[123];
    const double C49696 = t[204];
    const double C49713 = t[122];
    const double C38635 =
        ((zAB * C49713) - (((C49696 * C88835) + C89935) * cnst3)) +
        (zAB * C44083);
    const double cnst23970 = cnst0 * (C38635 + (xCD * C38709));
    const double cnst23981 =
        (((cnst20824 * C109) + (cnst20824 * C235)) - (cnst23487 * C361)) +
        (cnst20824 * C865);
    const double cnst23984 =
        ((cnst23981 + (cnst20824 * C991)) - (cnst23487 * C1117)) -
        (cnst23487 * C1621);
    const double cnst23985 = cnst23984 - (cnst23487 * C1747);
    gz[180] += cnst23985 + cnst23970;
    gx[182] += cnst23970 + cnst23985;
    const double C50136 = t[352];
    const double C44408 = C50136 + (zAB * C49328);
    const double C39002 = C44408 + (xAB * C44146);
    const double C39001 = t[847];
    const double cnst23989 = cnst0 * (C39001 + (xCD * C39002));
    const double cnst24000 =
        (((cnst20824 * C550) + (cnst20824 * C571)) - (cnst23487 * C592)) +
        (cnst20824 * C1306);
    const double cnst24003 =
        ((cnst24000 + (cnst20824 * C1327)) - (cnst23487 * C1348)) -
        (cnst23487 * C2062);
    const double cnst24004 = cnst24003 - (cnst23487 * C2083);
    gz[201] += cnst24004 + cnst23989;
    gx[203] += cnst23989 + cnst24004;
    const double C45704 = t[191];
    const double C40602 = C44408 + (zAB * C45704);
    const double C40601 = t[849];
    const double cnst24007 = cnst0 * (C40601 + (xCD * C40602));
    const double cnst24018 =
        (((cnst20824 * C3070) + (cnst20824 * C3091)) - (cnst23487 * C3112)) +
        (cnst20824 * C3196);
    const double cnst24021 =
        ((cnst24018 + (cnst20824 * C3217)) - (cnst23487 * C3238)) -
        (cnst23487 * C3322);
    const double cnst24022 = cnst24021 - (cnst23487 * C3343);
    gz[261] += cnst24022 + cnst24007;
    gx[263] += cnst24007 + cnst24022;
    const double C81878 = t[461];
    const double C89941 = t[372];
    const double C49920 = -(((C81878 * C88835) + C89941) * cnst3);
    const double C44200 = t[149];
    const double C49921 = t[148];
    const double C38760 = (C49920 + (zAB * C49921)) + (zAB * C44200);
    const double C107177 = t[1439];
    const double C57863 = t[433];
    const double C74847 = t[506];
    const double C57623 =
        (C107177 - ((C57863 * C88835) * cnst3)) - ((C74847 * p) * cnst3);
    const double cnst24038 = (C57623 * de) * cnst3;
    const double C86730 = t[339];
    const double C90089 = t[460];
    const double C90093 = t[365];
    const double cnst24048 =
        C90089 - (((-(((C86730 * C88835) + C90093) * cnst3)) * C88835) * cnst3);
    const double C86984 = t[359];
    const double C90321 = t[807];
    const double C81820 =
        cnst24048 -
        ((((C90089 - ((C86984 * C88835) * cnst3)) - C90321) * p) * cnst3);
    const double C49792 =
        ((cnst24038 - ((C49760 * C88836) * cnst3)) + (4 * C89953)) -
        ((C81820 * p) * cnst3);
    const double C49793 = t[156];
    const double C38672 = (C49792 + (zAB * C49793)) + (zAB * C44128);
    const double cnst24056 = cnst0 * (C38672 + (yCD * C38760));
    const double cnst24067 =
        (((cnst20824 * C158) + (cnst20824 * C284)) - (cnst23487 * C410)) +
        (cnst20824 * C914);
    const double cnst24070 =
        ((cnst24067 + (cnst20824 * C1040)) - (cnst23487 * C1166)) -
        (cnst23487 * C1670);
    const double cnst24071 = cnst24070 - (cnst23487 * C1796);
    gz[184] += cnst24071 + cnst24056;
    gy[185] += cnst24056 + cnst24071;
    const double C44191 = t[197];
    const double C49905 = t[196];
    const double C89940 = t[351];
    const double C38735 =
        ((zAB * C49905) - (((C81878 * C88834) + C89940) * cnst3)) +
        (zAB * C44191);
    const double C57531 = t[390];
    const double C62664 = t[484];
    const double C57498 =
        (C107177 - ((C57531 * C88834) * cnst3)) - ((C62664 * p) * cnst3);
    const double cnst24087 = (C57498 * de) * cnst3;
    const double C90092 = t[346];
    const double cnst24097 =
        C90089 - (((-(((C86730 * C88834) + C90092) * cnst3)) * C88834) * cnst3);
    const double C86969 = t[344];
    const double C90312 = t[846];
    const double C81701 =
        cnst24097 -
        ((((C90089 - ((C86969 * C88834) * cnst3)) - C90312) * p) * cnst3);
    const double C49728 =
        ((cnst24087 - ((C49696 * C88836) * cnst3)) + (4 * C89950)) -
        ((C81701 * p) * cnst3);
    const double C49729 = t[207];
    const double C38644 = (C49728 + (zAB * C49729)) + (zAB * C44092);
    const double cnst24105 = cnst0 * (C38644 + (xCD * C38735));
    const double cnst24116 =
        (((cnst20824 * C130) + (cnst20824 * C256)) - (cnst23487 * C382)) +
        (cnst20824 * C886);
    const double cnst24119 =
        ((cnst24116 + (cnst20824 * C1012)) - (cnst23487 * C1138)) -
        (cnst23487 * C1642);
    const double cnst24120 = cnst24119 - (cnst23487 * C1768);
    gz[189] += cnst24120 + cnst24105;
    gx[191] += cnst24105 + cnst24120;
    const double C39171 = t[808];
    const double cnst24122 = cnst0 * (C39171 + (yCD * C39162));
    const double cnst24133 =
        (((cnst20824 * C683) + (cnst20824 * C704)) - (cnst23487 * C725)) +
        (cnst20824 * C1439);
    const double cnst24136 =
        ((cnst24133 + (cnst20824 * C1460)) - (cnst23487 * C1481)) -
        (cnst23487 * C2195);
    const double cnst24137 = cnst24136 - (cnst23487 * C2216);
    gz[172] += cnst24137 + cnst24122;
    gy[173] += cnst24122 + cnst24137;
    const double C41571 = t[809];
    const double cnst24139 = cnst0 * (C41571 + (yCD * C41562));
    const double cnst24150 =
        (((cnst20824 * C3833) + (cnst20824 * C3854)) - (cnst23487 * C3875)) +
        (cnst20824 * C3959);
    const double cnst24153 =
        ((cnst24150 + (cnst20824 * C3980)) - (cnst23487 * C4001)) -
        (cnst23487 * C4085);
    const double cnst24154 = cnst24153 - (cnst23487 * C4106);
    gz[112] += cnst24154 + cnst24139;
    gy[113] += cnst24139 + cnst24154;
    const double C27358 = t[737];
    const double C32576 = t[868];
    const double C32577 = t[2620];
    const double C21742 = (C32576 + (yAB * C32577)) + (yAB * C27358);
    const double C21741 = t[1008];
    const double C947 = C21741 + (xCD * C21742);
    const double cnst24158 = cnst23718 * C947;
    const double C27322 = t[739];
    const double C32512 = t[769];
    const double C32513 = t[486];
    const double C21714 = (C32512 + (yAB * C32513)) + (yAB * C27322);
    const double C27313 = t[743];
    const double C32497 = t[740];
    const double C89558 = t[1022];
    const double cnst19522 = t[768];
    const double C21713 =
        (((cnst19522 - ((C32512 * C88834) * cnst3)) - C89558) +
         (yAB * C32497)) +
        (yAB * C27313);
    const double C926 = C21713 + (xCD * C21714);
    const double C31424 = t[89];
    const double C32320 = t[43];
    const double C32328 = t[63];
    const double C21582 =
        (C31424 + (xAB * C32320)) + (xAB * (C32320 + (xAB * C32328)));
    const double C21581 = t[1012];
    const double C821 = C21581 + (xCD * C21582);
    const double C31360 = t[1774];
    const double C32256 = t[1723];
    const double C32264 = t[481];
    const double C21554 =
        (C31360 + (xAB * C32256)) + (xAB * (C32256 + (xAB * C32264)));
    const double C89505 = t[1029];
    const double cnst5042 = t[1722];
    const double cnst5044 = t[1724];
    const double C31344 =
        ((cnst5044 - ((C31360 * C88834) * cnst3)) + cnst5042) - C89505;
    const double C32240 = t[518];
    const double C32248 = t[512];
    const double C800 =
        ((C31344 + (xAB * C32240)) + (xAB * (C32240 + (xAB * C32248)))) +
        (xCD * C21554);
    const double C26541 = t[227];
    const double C26542 = t[755];
    const double C20782 = C26541 + (yAB * C26542);
    const double C20781 = t[1014];
    const double C191 = C20781 + (xCD * C20782);
    const double C26505 = t[231];
    const double C26506 = t[748];
    const double C20754 = C26505 + (yAB * C26506);
    const double C26497 = t[751];
    const double C31345 = t[586];
    const double C170 =
        ((C31344 + (yAB * C31345)) + (yAB * C26497)) + (xCD * C20754);
    const double C31089 = t[535];
    const double C31090 = t[529];
    const double C31098 = t[1743];
    const double C20594 =
        (C31089 + (xAB * C31090)) + (xAB * (C31090 + (xAB * C31098)));
    const double C101394 = t[630];
    const double C71755 = t[531];
    const double C95092 = t[537];
    const double C75320 =
        ((3 * C101394) * cnst4) -
        (((C71755 * C88397) * cnst4) + ((C95092 * C101128) * cnst50));
    const double C71682 = t[524];
    const double C71697 =
        (((3 * C71682) * cnst3) - ((C71755 * C88834) * cnst3)) -
        ((C75320 * p) * cnst3);
    const double C64507 = t[534];
    const double C89339 = t[525];
    const double cnst12053 = t[528];
    const double C64460 =
        (((2.5 * cnst12053) - ((C64507 * C88834) * cnst3)) + C89339) -
        ((C71697 * p) * cnst3);
    const double C89154 = t[677];
    const double C31072 =
        (((4 * C89154) - ((C31089 * C88834) * cnst3)) + cnst12053) -
        ((C64460 * p) * cnst3);
    const double C31073 = t[536];
    const double C31081 = t[527];
    const double C44 =
        ((C31072 + (xAB * C31073)) + (xAB * (C31073 + (xAB * C31081)))) +
        (xCD * C20594);
    const double cnst24228 = cnst23752 * C44;
    const double C31157 = t[2340];
    const double C31158 = t[2177];
    const double C31166 = t[827];
    const double C20622 =
        (C31157 + (xAB * C31158)) + (xAB * (C31158 + (xAB * C31166)));
    const double C20621 = t[1016];
    const double C65 = C20621 + (xCD * C20622);
    const double cnst24233 = cnst23752 * C65;
    const double cnst24234 = cnst24228 - cnst24233;
    const double cnst24238 =
        (((3 * cnst24234) - (cnst23718 * C170)) + (cnst23718 * C191)) -
        (cnst23718 * C800);
    const double cnst24240 =
        (cnst24238 + (cnst23718 * C821)) + (cnst23718 * C926);
    gy[372] += cnst24240 - cnst24158;
    gx[373] += cnst24240 - cnst24158;
    const double C82025 = t[350];
    const double C90091 = t[361];
    const double cnst24250 =
        ((C49920 * C88834) + ((-(((C82025 * C88835) + C90091) * cnst3)) * p)) *
        cnst3;
    const double C44182 = t[804];
    const double C49889 = t[803];
    const double C38726 = ((zAB * C49889) - cnst24250) + (zAB * C44182);
    const double cnst24251 = cnst0 * (C38726 + (xCD * C38760));
    const double cnst24262 =
        (((cnst20824 * C151) + (cnst20824 * C277)) - (cnst23487 * C403)) +
        (cnst20824 * C907);
    const double cnst24265 =
        ((cnst24262 + (cnst20824 * C1033)) - (cnst23487 * C1159)) -
        (cnst23487 * C1663);
    const double cnst24266 = cnst24265 - (cnst23487 * C1789);
    gz[183] += cnst24266 + cnst24251;
    gx[185] += cnst24251 + cnst24266;
    const double C57040 = t[1450];
    const double C57381 = t[988];
    const double C102082 = C57381 + (yAB * C57040);
    const double C57025 = t[872];
    const double C58105 = t[935];
    const double C7131 = (C58105 + (yAB * C57025)) + (xAB * C102082);
    const double C81253 = t[1179];
    const double cnst13720 = t[1454];
    const double cnst7440 = t[1176];
    const double cnst24276 =
        ((cnst13720 - ((C49336 * C88836) * cnst3)) + (C81253 * cnst3)) +
        cnst7440;
    const double C89955 = t[805];
    const double C49368 = cnst24276 - (C101021 * C89955);
    const double C49605 = t[375];
    const double C44020 = C49605 + (yAB * C49368);
    const double C49360 = t[354];
    const double C50024 = t[362];
    const double C1992 =
        (((C50024 + (yAB * C49360)) + (xAB * C44020)) - C7131) + (zCD * C38842);
    const double cnst24293 =
        (((cnst20824 * C438) + (cnst20824 * C459)) - (cnst23487 * C480)) +
        (cnst20824 * C1194);
    const double cnst24296 =
        ((cnst24293 + (cnst20824 * C1215)) - (cnst23487 * C1236)) -
        (cnst23487 * C1950);
    gz[158] += (cnst24296 - (cnst23487 * C1971)) + (cnst0 * C1992);
    const double C102351 = t[338];
    const double C102352 = t[269];
    const double C7961 = C102351 + (zAB * C102352);
    const double cnst24313 =
        (((cnst20824 * C2328) + (cnst20824 * C2349)) - (cnst23487 * C2370)) +
        (cnst20824 * C2454);
    const double cnst24316 =
        ((cnst24313 + (cnst20824 * C2475)) - (cnst23487 * C2496)) -
        (cnst23487 * C2580);
    const double C44963 = t[363];
    const double C44964 = t[274];
    gz[38] += (cnst24316 - (cnst23487 * C2601)) +
              (cnst0 * (((C44963 + (zAB * C44964)) - C7961) + (zCD * C39642)));
    const double C33783 = t[1540];
    const double C34472 = t[1506];
    const double C28744 = C34472 + (zAB * C33783);
    const double C23370 = C28744 + (yAB * C28354);
    const double C23369 = t[233];
    const double cnst24321 = cnst0 * (C23369 + (xCD * C23370));
    const double cnst20827 = t[984];
    const double cnst24331 =
        ((cnst20827 + (cnst20824 * C695)) - (cnst23487 * C716)) +
        (cnst20824 * C1435);
    const double cnst24334 =
        ((cnst24331 + (cnst20824 * C1456)) - (cnst23487 * C1472)) -
        (cnst23487 * C2186);
    const double cnst24335 = cnst24334 - (cnst23487 * C2212);
    gy[171] += cnst24335 + cnst24321;
    gx[172] += cnst24321 + cnst24335;
    const double C30680 = t[1578];
    const double C25770 = C28744 + (zAB * C30680);
    const double C25769 = t[234];
    const double cnst24338 = cnst0 * (C25769 + (xCD * C25770));
    const double cnst20848 = t[991];
    const double cnst24348 =
        ((cnst20848 + (cnst20824 * C3845)) - (cnst23487 * C3866)) +
        (cnst20824 * C3955);
    const double cnst24351 =
        ((cnst24348 + (cnst20824 * C3976)) - (cnst23487 * C3992)) -
        (cnst23487 * C4076);
    const double cnst24352 = cnst24351 - (cnst23487 * C4102);
    gy[111] += cnst24352 + cnst24338;
    gx[112] += cnst24338 + cnst24352;
    const double C28210 = C33783 + (yAB * C33544);
    const double C34216 = t[1484];
    const double C23050 = (C34216 + (yAB * C33536)) + (xAB * C28210);
    const double C34208 = t[1804];
    const double cnst24359 =
        cnst0 * (((C34208 + (yAB * C33520)) + (xAB * C28201)) + (xCD * C23050));
    const double cnst24370 =
        (((cnst20824 * C422) + (cnst20824 * C443)) - (cnst23487 * C464)) +
        (cnst20824 * C1178);
    const double cnst24373 =
        ((cnst24370 + (cnst20824 * C1199)) - (cnst23487 * C1220)) -
        (cnst23487 * C1934);
    const double cnst24374 = cnst24373 - (cnst23487 * C1955);
    gy[156] += cnst24374 + cnst24359;
    gx[157] += cnst24359 + cnst24374;
    const double C29153 = t[1565];
    const double C29154 = t[39];
    const double C23850 = C29153 + (zAB * C29154);
    const double C29144 = t[1806];
    const double C29145 = t[261];
    const double cnst24378 =
        cnst0 * ((C29144 + (zAB * C29145)) + (xCD * C23850));
    const double cnst24389 =
        (((cnst20824 * C2312) + (cnst20824 * C2333)) - (cnst23487 * C2354)) +
        (cnst20824 * C2438);
    const double cnst24392 =
        ((cnst24389 + (cnst20824 * C2459)) - (cnst23487 * C2480)) -
        (cnst23487 * C2564);
    const double cnst24393 = cnst24392 - (cnst23487 * C2585);
    gy[36] += cnst24393 + cnst24378;
    gx[37] += cnst24378 + cnst24393;
    const double C28381 = t[11];
    const double C34081 = t[5];
    const double C69763 = t[435];
    const double C69970 = t[445];
    const double C22917 =
        ((zAB * C34081) - (((C69763 * C88834) + (C69970 * p)) * cnst3)) +
        (zAB * C28381);
    const double C74660 = t[1474];
    const double C89445 = t[505];
    const double C89447 = t[1479];
    const double cnst24411 =
        C89445 - (((-(((C74660 * C88834) + C89447) * cnst3)) * C88834) * cnst3);
    const double C74958 = t[1478];
    const double C89680 = t[1791];
    const double C69676 =
        cnst24411 -
        ((((C89445 - ((C74958 * C88834) * cnst3)) - C89680) * p) * cnst3);
    const double C33904 = t[52];
    const double C33921 = t[27];
    const double C28290 =
        ((cnst24087 - ((C33904 * C88835) * cnst3)) - ((C69676 * p) * cnst3)) +
        (zAB * C33921);
    const double C22843 = C28290 + (zAB * C28291);
    const double cnst24417 = cnst0 * (C22843 + (xCD * C22917));
    const double cnst24428 =
        (((cnst20824 * C107) + (cnst20824 * C233)) - (cnst23487 * C359)) +
        (cnst20824 * C863);
    const double cnst24431 =
        ((cnst24428 + (cnst20824 * C989)) - (cnst23487 * C1115)) -
        (cnst23487 * C1619);
    const double cnst24432 = cnst24431 - (cnst23487 * C1745);
    gy[180] += cnst24432 + cnst24417;
    gx[181] += cnst24417 + cnst24432;
    const double C89446 = t[1467];
    const double C89449 = t[1542];
    const double cnst24445 =
        C89446 - (((-(((C74762 * C88834) + C89449) * cnst3)) * C88834) * cnst3);
    const double C89681 = t[88];
    const double C69705 =
        cnst24445 -
        ((((C89446 - ((C75003 * C88834) * cnst3)) - C89681) * p) * cnst3);
    const double C33937 = t[53];
    const double C28299 = (((4 * C89307) - ((C33904 * C88836) * cnst3)) -
                           ((C69705 * p) * cnst3)) +
                          (zAB * C33937);
    const double C28300 = t[54];
    const double C22852 = C28299 + (zAB * C28300);
    const double cnst24453 = cnst0 * (C22852 + (xCD * C22943));
    const double cnst24464 =
        (((cnst20824 * C128) + (cnst20824 * C254)) - (cnst23487 * C380)) +
        (cnst20824 * C884);
    const double cnst24467 =
        ((cnst24464 + (cnst20824 * C1010)) - (cnst23487 * C1136)) -
        (cnst23487 * C1640);
    const double cnst24468 = cnst24467 - (cnst23487 * C1766);
    gy[189] += cnst24468 + cnst24453;
    gx[190] += cnst24453 + cnst24468;
    const double C57760 = t[1463];
    const double C102124 = C57760 + (zAB * C57040);
    const double C58579 = t[2738];
    const double C102235 = C58579 + (zAB * C57381);
    const double C7463 = C102235 + (yAB * C102124);
    const double C57926 = t[1459];
    const double cnst24482 = (C57926 * de) * cnst3;
    const double C64280 = t[1458];
    const double cnst24489 = (C64280 * de) * cnst3;
    const double C101272 = t[342];
    const double C101323 = t[1489];
    const double C101521 = t[168];
    const double C86878 =
        ((C101323 - ((C86730 * C88407) * cnst4)) - (C101028 * C101272)) +
        (5 * C101521);
    const double C89933 = t[180];
    const double C81879 =
        ((cnst24489 - ((C86730 * C88836) * cnst3)) + (5 * C89933)) -
        ((C86878 * p) * cnst3);
    const double cnst11232 = t[182];
    const double cnst18084 = t[462];
    const double C49824 =
        (((cnst24482 - (C88836 * cnst18084)) + (2 * cnst11232)) + C89933) -
        ((C81879 * p) * cnst3);
    const double C89916 = t[186];
    const double cnst13744 = t[1464];
    const double C49857 =
        (((cnst13744 - ((C49825 * C88836) * cnst3)) + (3 * C89916)) +
         cnst11232) -
        ((C49824 * p) * cnst3);
    const double C44164 = C49857 + (zAB * C49368);
    const double cnst11363 = t[257];
    const double cnst15539 = t[2739];
    const double cnst16643 = t[150];
    const double cnst24513 =
        ((cnst15539 - ((C50264 * C88836) * cnst3)) + (3 * cnst11363)) +
        cnst16643;
    const double C82054 = t[369];
    const double C86888 = t[2736];
    const double cnst24520 =
        (((C86888 * de) * cnst3) - ((C82054 * C88836) * cnst3)) +
        (2 * cnst16643);
    const double C76347 = t[2734];
    const double cnst24524 = (C76347 * de) * cnst3;
    const double C101358 = t[1557];
    const double C101532 = t[162];
    const double C98579 = t[341];
    const double C99880 = t[357];
    const double C99069 = ((C101358 - ((C98579 * C88407) * cnst4)) -
                           ((C99880 * C101134) * cnst50)) +
                          (5 * C101532);
    const double cnst24542 =
        ((-(((C86878 * C88402) * cnst4) + ((C99069 * C101132) * cnst50))) * p) *
        cnst3;
    const double cnst16659 = t[152];
    const double C86894 =
        ((cnst24524 - ((C86984 * C88836) * cnst3)) + (2.5 * cnst16659)) -
        cnst24542;
    const double C89939 = ((cnst24520 + C90088) - ((C86894 * p) * cnst3)) * p;
    const double C44552 = (cnst24513 - (C89939 * cnst3)) + (zAB * C49605);
    const double cnst24558 =
        (((cnst20824 * C690) + (cnst20824 * C711)) - (cnst23487 * C732)) +
        (cnst20824 * C1446);
    const double cnst24561 =
        ((cnst24558 + (cnst20824 * C1467)) - (cnst23487 * C1488)) -
        (cnst23487 * C2202);
    gz[173] += (cnst24561 - (cnst23487 * C2223)) +
               (cnst0 * (((C44552 + (yAB * C44164)) - C7463) + (zCD * C39162)));
    const double C102781 = t[364];
    const double C9953 = C102235 + (zAB * C102781);
    const double cnst24578 =
        (((cnst20824 * C3840) + (cnst20824 * C3861)) - (cnst23487 * C3882)) +
        (cnst20824 * C3966);
    const double cnst24581 =
        ((cnst24578 + (cnst20824 * C3987)) - (cnst23487 * C4008)) -
        (cnst23487 * C4092);
    const double C46488 = t[376];
    gz[113] += (cnst24581 - (cnst23487 * C4113)) +
               (cnst0 * (((C44552 + (zAB * C46488)) - C9953) + (zCD * C41562)));
    const double C101335 = t[2746];
    const double C101499 = t[87];
    const double C75018 = t[1490];
    const double C95506 = t[1558];
    const double C76152 = ((C101335 - ((C75018 * C88402) * cnst4)) -
                           ((C95506 * C101132) * cnst50)) +
                          C101499;
    const double C89690 = (C76152 * p) * cnst3;
    const double C68030 = t[1544];
    const double C74139 = t[1503];
    const double cnst4579 = t[1519];
    const double C68088 =
        (((1.5 * cnst4579) - ((C68030 * C88836) * cnst3)) + C89425) -
        (((((4 * C89425) - ((C74139 * C88836) * cnst3)) - C89690) * p) * cnst3);
    const double C89574 = (C68088 * p) * cnst3;
    const double C33798 = t[1548];
    const double C28752 =
        (((cnst15539 - ((C34472 * C88835) * cnst3)) + C89312) - C89574) +
        (zAB * C33798);
    const double cnst24619 =
        (((cnst20824 * C681) + (cnst20824 * C702)) - (cnst23487 * C723)) +
        (cnst20824 * C1437);
    const double cnst24622 =
        ((cnst24619 + (cnst20824 * C1458)) - (cnst23487 * C1479)) -
        (cnst23487 * C2193);
    const double C28363 = t[1513];
    gy[172] += (cnst24622 - (cnst23487 * C2214)) +
               (cnst0 * (((C28752 + (yAB * C28363)) - C7463) + (yCD * C23370)));
    const double cnst24638 =
        (((cnst20824 * C3831) + (cnst20824 * C3852)) - (cnst23487 * C3873)) +
        (cnst20824 * C3957);
    const double cnst24641 =
        ((cnst24638 + (cnst20824 * C3978)) - (cnst23487 * C3999)) -
        (cnst23487 * C4083);
    const double C30688 = t[1549];
    gy[112] += (cnst24641 - (cnst23487 * C4104)) +
               (cnst0 * (((C28752 + (zAB * C30688)) - C9953) + (yCD * C25770)));
    const double C107181 = t[2737];
    const double C57895 = -(((C57926 * C88835) + C107181) * cnst3);
    const double C102145 = t[427];
    const double C57911 = t[2818];
    const double C7047 = (C57895 + (zAB * C57911)) + (zAB * C102145);
    const double C44155 = t[468];
    const double C49841 = t[465];
    const double C38691 =
        ((zAB * C49841) - (((C49824 * C88835) + C89939) * cnst3)) +
        (zAB * C44155);
    const double cnst24666 =
        (((cnst20824 * C165) + (cnst20824 * C291)) - (cnst23487 * C417)) +
        (cnst20824 * C921);
    const double cnst24669 =
        ((cnst24666 + (cnst20824 * C1047)) - (cnst23487 * C1173)) -
        (cnst23487 * C1677);
    gz[185] += (cnst24669 - (cnst23487 * C1803)) +
               (cnst0 * ((C38691 - C7047) + (zCD * C38760)));
    const double C17752 = t[861];
    const double C18241 = t[2724];
    const double C12562 = C18241 + (zAB * C17752);
    const double C17991 = t[927];
    const double C18680 = t[2743];
    const double C12952 = C18680 + (zAB * C17991);
    const double cnst24687 =
        (((cnst20824 * C672) + (cnst20824 * C693)) - (cnst23487 * C714)) +
        (cnst20824 * C1428);
    const double cnst24690 =
        ((cnst24687 + (cnst20824 * C1449)) - (cnst23487 * C1470)) -
        (cnst23487 * C2184);
    const double C7466 = t[2749];
    gx[171] += (cnst24690 - (cnst23487 * C2205)) +
               (cnst0 * ((C7466 - C7463) + (xCD * (C12952 + (yAB * C12562)))));
    const double cnst24706 =
        (((cnst20824 * C3822) + (cnst20824 * C3843)) - (cnst23487 * C3864)) +
        (cnst20824 * C3948);
    const double cnst24709 =
        ((cnst24706 + (cnst20824 * C3969)) - (cnst23487 * C3990)) -
        (cnst23487 * C4074);
    const double C14888 = t[2773];
    const double C9956 = t[2763];
    gx[111] += (cnst24709 - (cnst23487 * C4095)) +
               (cnst0 * ((C9956 - C9953) + (xCD * (C12952 + (zAB * C14888)))));
    const double C18289 = t[2784];
    const double C57657 = t[2812];
    const double C57867 = t[2835];
    const double cnst17903 = t[434];
    const double C12588 =
        ((cnst17903 - ((C57657 * C88834) * cnst3)) - ((C57867 * p) * cnst3)) +
        (zAB * C18289);
    const double C102131 = t[410];
    const double C103630 = t[405];
    const double C74775 = t[444];
    const double C6994 =
        ((zAB * C103630) - (((C57863 * C88834) + (C74775 * p)) * cnst3)) +
        (zAB * C102131);
    const double C12499 = t[416];
    const double C18112 = t[392];
    const double C18129 = t[415];
    const double C88642 = t[401];
    const double C6920 =
        ((zAB * C18129) - (((C18112 * C88835) + C88642) * cnst3)) +
        (zAB * C12499);
    const double cnst24742 =
        (((cnst20824 * C105) + (cnst20824 * C231)) - (cnst23487 * C357)) +
        (cnst20824 * C861);
    const double cnst24745 =
        ((cnst24742 + (cnst20824 * C987)) - (cnst23487 * C1113)) -
        (cnst23487 * C1617);
    const double C12589 = t[2785];
    gx[180] += (cnst24745 - (cnst23487 * C1743)) +
               (cnst0 * ((C6920 - C6994) + (xCD * (C12588 + (zAB * C12589)))));
    const double C12418 = C17991 + (yAB * C17752);
    const double C17736 = t[2720];
    const double C17976 = t[992];
    const double C12409 = C17976 + (yAB * C17736);
    const double C17728 = t[900];
    const double C17744 = t[884];
    const double C18416 = t[961];
    const double C18424 = t[947];
    const double C1974 =
        (((C18416 + (yAB * C17728)) + (xAB * C12409)) - C7131) +
        (xCD * ((C18424 + (yAB * C17744)) + (xAB * C12418)));
    const double cnst24766 =
        (((cnst20824 * C420) + (cnst20824 * C441)) - (cnst23487 * C462)) +
        (cnst20824 * C1176);
    const double cnst24769 =
        ((cnst24766 + (cnst20824 * C1197)) - (cnst23487 * C1218)) -
        (cnst23487 * C1932);
    gx[156] += (cnst24769 - (cnst23487 * C1953)) + (cnst0 * C1974);
    const double C13352 = t[962];
    const double C13353 = t[1937];
    const double C13361 = t[2768];
    const double C13362 = t[2799];
    const double C2604 =
        ((C13352 + (zAB * C13353)) - C7961) + (xCD * (C13361 + (zAB * C13362)));
    const double cnst24786 =
        (((cnst20824 * C2310) + (cnst20824 * C2331)) - (cnst23487 * C2352)) +
        (cnst20824 * C2436);
    const double cnst24789 =
        ((cnst24786 + (cnst20824 * C2457)) - (cnst23487 * C2478)) -
        (cnst23487 * C2562);
    gx[36] += (cnst24789 - (cnst23487 * C2583)) + (cnst0 * C2604);
    const double C18552 = t[2731];
    const double C12824 = C18552 + (zAB * C17744);
    const double C58342 = t[1525];
    const double C102199 = C58342 + (zAB * C57025);
    const double C7297 = C102199 + (xAB * C102124);
    const double C91451 = t[2725];
    const double C92788 = t[2744];
    const double cnst24816 = ((C101358 - ((C91451 * C88397) * cnst4)) -
                              ((C92788 * C101128) * cnst50)) *
                             C101128;
    const double C101017 = t[21];
    const double C108681 = t[60];
    const double C91476 = t[1488];
    const double C92784 = t[1556];
    const double cnst29 = t[16];
    const double cnst24823 =
        (-(((C91476 * C88397) * cnst4) + ((C92784 * C108681) * cnst29))) *
        C101017;
    const double C62983 = t[2727];
    const double cnst75 = t[24];
    const double cnst24828 =
        ((cnst24823 * cnst75) - ((C62983 * C88397) * cnst4)) -
        (cnst24816 * cnst50);
    const double C101460 = t[132];
    const double C89038 = ((cnst24828 + C101460) * p) * cnst3;
    const double C53699 = t[897];
    const double C60887 = t[895];
    const double cnst2589 = t[775];
    const double C53757 =
        (((3 * cnst2589) - ((C53699 * C88836) * cnst3)) + C88741) -
        (((((4 * C88741) - ((C60887 * C88836) * cnst3)) - C89038) * p) * cnst3);
    const double C88662 = t[130];
    const double cnst13805 = t[1526];
    const double C18544 = ((cnst13805 - ((C18552 * C88834) * cnst3)) + C88662) -
                          ((C53757 * p) * cnst3);
    const double C12816 = C18544 + (zAB * C17728);
    const double C12553 = t[2733];
    const double C2100 =
        ((C12816 + (xAB * C12553)) - C7297) + (xCD * (C12824 + (xAB * C12562)));
    const double cnst24843 =
        (((cnst20824 * C546) + (cnst20824 * C567)) - (cnst23487 * C588)) +
        (cnst20824 * C1302);
    const double cnst24846 =
        ((cnst24843 + (cnst20824 * C1323)) - (cnst23487 * C1344)) -
        (cnst23487 * C2058);
    gx[201] += (cnst24846 - (cnst23487 * C2079)) + (cnst0 * C2100);
    const double C102565 = t[337];
    const double C8957 = C102199 + (zAB * C102565);
    const double C14112 = t[901];
    const double C14120 = t[2767];
    const double C3360 =
        ((C12816 + (zAB * C14112)) - C8957) + (xCD * (C12824 + (zAB * C14120)));
    const double cnst24864 =
        (((cnst20824 * C3066) + (cnst20824 * C3087)) - (cnst23487 * C3108)) +
        (cnst20824 * C3192);
    const double cnst24867 =
        ((cnst24864 + (cnst20824 * C3213)) - (cnst23487 * C3234)) -
        (cnst23487 * C3318);
    gx[261] += (cnst24867 - (cnst23487 * C3339)) + (cnst0 * C3360);
    const double cnst24882 =
        (((cnst20824 * C555) + (cnst20824 * C576)) - (cnst23487 * C597)) +
        (cnst20824 * C1311);
    const double cnst24885 =
        ((cnst24882 + (cnst20824 * C1332)) - (cnst23487 * C1353)) -
        (cnst23487 * C2067);
    const double C23219 = t[1561];
    gy[202] += (cnst24885 - (cnst23487 * C2088)) +
               (cnst0 * ((C23219 - C7297) + (yCD * C23210)));
    const double cnst24900 =
        (((cnst20824 * C3075) + (cnst20824 * C3096)) - (cnst23487 * C3117)) +
        (cnst20824 * C3201);
    const double cnst24903 =
        ((cnst24900 + (cnst20824 * C3222)) - (cnst23487 * C3243)) -
        (cnst23487 * C3327);
    const double C24819 = t[1563];
    gy[262] += (cnst24903 - (cnst23487 * C3348)) +
               (cnst0 * ((C24819 - C8957) + (yCD * C24810)));
    const double C101841 = t[717];
    const double C55226 = t[648];
    const double C55242 = t[2000];
    const double C5774 = (C55226 + (yAB * C55242)) + (yAB * C101841);
    const double C37552 = t[654];
    const double C963 = (C37552 - C5774) + (zCD * C37534);
    const double C101834 = t[720];
    const double C55101 = t[667];
    const double C55118 = t[2102];
    const double C5745 = (C55101 + (yAB * C55118)) + (yAB * C101834);
    const double C37524 = t[671];
    const double C942 = (C37524 - C5745) + (zCD * C37506);
    const double C53051 = t[1874];
    const double C54743 = t[1120];
    const double C54758 = t[1995];
    const double C5608 =
        (C53051 + (xAB * C54743)) + (xAB * (C54743 + (xAB * C54758)));
    const double C37392 = t[656];
    const double C837 = (C37392 - C5608) + (zCD * C37374);
    const double C52924 = t[1907];
    const double C54623 = t[1901];
    const double C54638 = t[2096];
    const double C5579 =
        (C52924 + (xAB * C54623)) + (xAB * (C54623 + (xAB * C54638)));
    const double C37364 = t[674];
    const double C816 = (C37364 - C5579) + (zCD * C37346);
    const double C101606 = t[120];
    const double C101607 = t[723];
    const double C4778 = C101606 + (yAB * C101607);
    const double C36592 = t[660];
    const double C207 = (C36592 - C4778) + (zCD * C36574);
    const double C101599 = t[121];
    const double C101600 = t[726];
    const double C4749 = C101599 + (yAB * C101600);
    const double C36564 = t[685];
    const double C186 = (C36564 - C4749) + (zCD * C36546);
    const double C52189 = t[680];
    const double C52206 = t[2133];
    const double C52222 = t[2127];
    const double C4583 =
        (C52189 + (xAB * C52206)) + (xAB * (C52206 + (xAB * C52222)));
    const double C36404 = t[682];
    const double C60 = (C36404 - C4583) + (zCD * C36386);
    const double cnst24940 = cnst23752 * C60;
    const double C52376 = t[663];
    const double C52392 = t[2048];
    const double C52407 = t[2041];
    const double C4612 =
        (C52376 + (xAB * C52392)) + (xAB * (C52392 + (xAB * C52407)));
    const double C36432 = t[665];
    const double C81 = (C36432 - C4612) + (zCD * C36414);
    const double cnst24946 = cnst23752 * C81;
    const double cnst24947 = cnst24940 - cnst24946;
    const double cnst24951 =
        (((3 * cnst24947) - (cnst23718 * C186)) + (cnst23718 * C207)) -
        (cnst23718 * C816);
    gz[374] += ((cnst24951 + (cnst23718 * C837)) + (cnst23718 * C942)) -
               (cnst23718 * C963);
    const double C28309 = t[452];
    const double C33953 = t[450];
    const double C33968 = t[437];
    const double C89293 = t[446];
    const double C22861 =
        ((zAB * C33953) - (((C33968 * C88834) + C89293) * cnst3)) +
        (zAB * C28309);
    const double cnst24972 =
        (((cnst20824 * C114) + (cnst20824 * C240)) - (cnst23487 * C366)) +
        (cnst20824 * C870);
    const double cnst24975 =
        ((cnst24972 + (cnst20824 * C996)) - (cnst23487 * C1122)) -
        (cnst23487 * C1626);
    gy[181] += (cnst24975 - (cnst23487 * C1752)) +
               (cnst0 * ((C22861 - C6994) + (yCD * C22917)));
    const double C33560 = t[1455];
    const double C28219 = C33798 + (yAB * C33560);
    const double C33552 = t[1487];
    const double C34224 = t[1508];
    const double C1983 =
        (((C34224 + (yAB * C33552)) + (xAB * C28219)) - C7131) + (yCD * C23050);
    const double cnst24993 =
        (((cnst20824 * C429) + (cnst20824 * C450)) - (cnst23487 * C471)) +
        (cnst20824 * C1185);
    const double cnst24996 =
        ((cnst24993 + (cnst20824 * C1206)) - (cnst23487 * C1227)) -
        (cnst23487 * C1941);
    gy[157] += (cnst24996 - (cnst23487 * C1962)) + (cnst0 * C1983);
    const double cnst25012 =
        (((cnst20824 * C2319) + (cnst20824 * C2340)) - (cnst23487 * C2361)) +
        (cnst20824 * C2445);
    const double cnst25015 =
        ((cnst25012 + (cnst20824 * C2466)) - (cnst23487 * C2487)) -
        (cnst23487 * C2571);
    const double C29162 = t[1509];
    const double C29163 = t[1596];
    gy[37] += (cnst25015 - (cnst23487 * C2592)) +
              (cnst0 * (((C29162 + (zAB * C29163)) - C7961) + (yCD * C23850)));
    const double cnst25030 =
        (((cnst20824 * C123) + (cnst20824 * C249)) - (cnst23487 * C375)) +
        (cnst20824 * C879);
    const double cnst25033 =
        ((cnst25030 + (cnst20824 * C1005)) - (cnst23487 * C1131)) -
        (cnst23487 * C1635);
    gz[182] += (cnst25033 - (cnst23487 * C1761)) +
               (cnst0 * ((C38726 - C6994) + (zCD * C38709)));
    const double C102138 = t[383];
    const double C103642 = t[382];
    const double C107188 = t[1524];
    const double C7021 =
        ((zAB * C103642) - (((C57926 * C88834) + C107188) * cnst3)) +
        (zAB * C102138);
    const double C74983 = t[1523];
    const double cnst25046 = (C74983 * de) * cnst3;
    const double C64295 = t[1515];
    const double cnst25054 = (C64295 * de) * cnst3;
    const double cnst25065 =
        ((-(((C86878 * C88397) * cnst4) + ((C99069 * C101128) * cnst50))) * p) *
        cnst3;
    const double cnst16806 = t[201];
    const double C86849 =
        ((cnst25054 - ((C86969 * C88836) * cnst3)) + (2.5 * cnst16806)) -
        cnst25065;
    const double cnst16790 = t[198];
    const double C81849 =
        (((cnst25046 - ((C82025 * C88836) * cnst3)) + (2 * cnst16790)) +
         C90087) -
        ((C86849 * p) * cnst3);
    const double C89938 = C81849 * p;
    const double C44137 = t[845];
    const double C49809 = t[844];
    const double C38681 =
        ((zAB * C49809) - (((C49824 * C88834) + C89938) * cnst3)) +
        (zAB * C44137);
    const double cnst25082 =
        (((cnst20824 * C144) + (cnst20824 * C270)) - (cnst23487 * C396)) +
        (cnst20824 * C900);
    const double cnst25085 =
        ((cnst25082 + (cnst20824 * C1026)) - (cnst23487 * C1152)) -
        (cnst23487 * C1656);
    gz[191] += (cnst25085 - (cnst23487 * C1782)) +
               (cnst0 * ((C38681 - C7021) + (zCD * C38735)));
    const double cnst11174 = t[160];
    const double cnst25095 =
        ((cnst13805 - ((C50136 * C88836) * cnst3)) + (3 * cnst11174)) +
        cnst16790;
    const double C44424 = (cnst25095 - (C89938 * cnst3)) + (zAB * C49360);
    const double cnst25109 =
        (((cnst20824 * C564) + (cnst20824 * C585)) - (cnst23487 * C606)) +
        (cnst20824 * C1320);
    const double cnst25112 =
        ((cnst25109 + (cnst20824 * C1341)) - (cnst23487 * C1362)) -
        (cnst23487 * C2076);
    gz[203] += (cnst25112 - (cnst23487 * C2097)) +
               (cnst0 * (((C44424 + (xAB * C44164)) - C7297) + (zCD * C39002)));
    const double cnst25128 =
        (((cnst20824 * C3084) + (cnst20824 * C3105)) - (cnst23487 * C3126)) +
        (cnst20824 * C3210);
    const double cnst25131 =
        ((cnst25128 + (cnst20824 * C3231)) - (cnst23487 * C3252)) -
        (cnst23487 * C3336);
    const double C45720 = t[355];
    gz[263] += (cnst25131 - (cnst23487 * C3357)) +
               (cnst0 * (((C44424 + (zAB * C45720)) - C8957) + (zCD * C40602)));
    const double C89601 = t[1499];
    const double C34128 = (cnst24482 - (C88835 * cnst13759)) - C89601;
    const double C28408 = t[1443];
    const double C34129 = t[1442];
    const double C22968 = (C34128 + (zAB * C34129)) + (zAB * C28408);
    const double C89663 = t[1559];
    const double cnst25145 =
        (C34128 * C88834) +
        (((cnst25046 - ((C70029 * C88835) * cnst3)) - C89663) * p);
    const double C28390 = t[558];
    const double C34097 = t[555];
    const double C22934 =
        ((zAB * C34097) - (cnst25145 * cnst3)) + (zAB * C28390);
    const double cnst25147 = cnst0 * (C22934 + (xCD * C22968));
    const double cnst25157 =
        ((cnst21502 + (cnst20824 * C275)) - (cnst23487 * C401)) +
        (cnst20824 * C910);
    const double cnst25160 =
        ((cnst25157 + (cnst20824 * C1036)) - (cnst23487 * C1157)) -
        (cnst23487 * C1661);
    const double cnst25161 = cnst25160 - (cnst23487 * C1792);
    gy[183] += cnst25161 + cnst25147;
    gx[184] += cnst25147 + cnst25161;
    const double C67437 = t[867];
    const double C73688 = t[645];
    const double cnst15179 = t[2615];
    const double cnst25177 =
        (((C73688 * de) * cnst3) - ((C67437 * C88835) * cnst3)) +
        (2.5 * cnst15179);
    const double C73613 = t[2612];
    const double C73677 = t[865];
    const double C75912 = t[644];
    const double cnst25186 =
        (((C75912 * de) * cnst3) - ((C73677 * C88835) * cnst3)) +
        ((3 * C73613) * cnst3);
    const double C101330 = t[652];
    const double C101398 = t[2690];
    const double C95385 = t[870];
    const double C75917 = ((C101330 - ((C73677 * C88402) * cnst4)) -
                           ((C95385 * C101132) * cnst50)) +
                          ((3 * C101398) * cnst4);
    const double C89414 = t[2613];
    const double C67466 = (cnst25177 + C89414) -
                          (((cnst25186 - ((C75917 * p) * cnst3)) * p) * cnst3);
    const double C89248 = t[2702];
    const double cnst19069 = t[649];
    const double C32592 =
        (((cnst19069 - ((C32576 * C88835) * cnst3)) + (4 * C89248)) +
         cnst15179) -
        ((C67466 * p) * cnst3);
    const double C27367 = t[1020];
    const double C32593 = t[869];
    const double C954 =
        (((C32592 + (yAB * C32593)) + (yAB * C27367)) - C5774) + (yCD * C21742);
    const double C21723 = t[770];
    const double C933 = (C21723 - C5745) + (yCD * C21714);
    const double C31440 = t[229];
    const double C32336 = t[2665];
    const double C32344 = t[863];
    const double cnst25210 =
        ((C31440 + (xAB * C32336)) + (xAB * (C32336 + (xAB * C32344)))) - C5608;
    const double C828 = cnst25210 + (yCD * C21582);
    const double C21563 = t[773];
    const double C807 = (C21563 - C5579) + (yCD * C21554);
    const double C26550 = t[230];
    const double C26551 = t[1027];
    const double C198 = ((C26550 + (yAB * C26551)) - C4778) + (yCD * C20782);
    const double C20763 = t[781];
    const double C177 = (C20763 - C4749) + (yCD * C20754);
    const double C20603 = t[777];
    const double C51 = (C20603 - C4583) + (yCD * C20594);
    const double cnst25224 = cnst23752 * C51;
    const double C31175 = t[964];
    const double C89490 = t[226];
    const double cnst12020 = t[517];
    const double cnst19121 = t[664];
    const double C26406 =
        (((cnst19121 - ((C31157 * C88835) * cnst3)) + cnst12020) - C89490) +
        (xAB * C31175);
    const double C31183 = t[876];
    const double C72 =
        ((C26406 + (xAB * (C31175 + (xAB * C31183)))) - C4612) + (yCD * C20622);
    const double cnst25234 = cnst23752 * C72;
    const double cnst25235 = cnst25224 - cnst25234;
    const double cnst25239 =
        (((3 * cnst25235) - (cnst23718 * C177)) + (cnst23718 * C198)) -
        (cnst23718 * C807);
    gy[373] += ((cnst25239 + (cnst23718 * C828)) + (cnst23718 * C933)) -
               (cnst23718 * C954);
    const double C12607 = t[2717];
    const double C18321 = t[2716];
    const double C57778 = t[2723];
    const double C88961 = t[2730];
    const double C7024 = (((cnst24482 - ((C57778 * C88834) * cnst3)) - C88961) +
                          (zAB * C18321)) +
                         (zAB * C12607);
    const double C107235 = t[1518];
    const double C62747 = t[2721];
    const double C89020 = t[2728];
    const double cnst25264 =
        (((-(((C64280 * C88834) + C107235) * cnst3)) * de) * cnst3) -
        ((((cnst24489 - ((C62747 * C88834) * cnst3)) - C89020) * C88834) *
         cnst3);
    const double C88796 = t[2722];
    const double cnst25271 =
        ((((cnst25054 - ((C62983 * C88834) * cnst3)) + C88796) - C89038) * p) *
        cnst3;
    const double C18144 = ((4 * C88657) - ((C18112 * C88836) * cnst3)) -
                          ((((cnst25264 + C88796) - cnst25271) * p) * cnst3);
    const double C12508 = t[400];
    const double C18145 = t[398];
    const double cnst25275 =
        cnst0 * ((((C18144 + (zAB * C18145)) + (zAB * C12508)) - C7021) +
                 (xCD * C7024));
    const double cnst25286 =
        (((cnst20824 * C126) + (cnst20824 * C252)) - (cnst23487 * C378)) +
        (cnst20824 * C882);
    const double cnst25289 =
        ((cnst25286 + (cnst20824 * C1008)) - (cnst23487 * C1134)) -
        (cnst23487 * C1638);
    gx[189] += (cnst25289 - (cnst23487 * C1764)) + cnst25275;
    const double C107244 = t[2735];
    const double C89664 = t[1496];
    const double cnst25308 =
        (((-(((C64280 * C88835) + C107244) * cnst3)) * de) * cnst3) -
        ((((cnst24489 - ((C74762 * C88835) * cnst3)) - C89664) * C88835) *
         cnst3);
    const double cnst25315 =
        ((((cnst24524 - ((C75018 * C88835) * cnst3)) + C89446) - C89690) * p) *
        cnst3;
    const double C34000 = ((4 * C89310) - ((C33968 * C88836) * cnst3)) -
                          ((((cnst25308 + C89446) - cnst25315) * p) * cnst3);
    const double C28336 = t[442];
    const double C34001 = t[438];
    const double C22880 = (C34000 + (zAB * C34001)) + (zAB * C28336);
    const double cnst25330 =
        (((cnst20824 * C156) + (cnst20824 * C282)) - (cnst23487 * C408)) +
        (cnst20824 * C912);
    const double cnst25333 =
        ((cnst25330 + (cnst20824 * C1038)) - (cnst23487 * C1164)) -
        (cnst23487 * C1668);
    gy[184] += (cnst25333 - (cnst23487 * C1794)) +
               (cnst0 * ((C22880 - C7047) + (yCD * C22968)));
    const double C61650 = t[971];
    const double C91801 = t[974];
    const double cnst25358 = ((C101330 - ((C61650 * C88397) * cnst4)) -
                              ((C91801 * C101128) * cnst50)) *
                             p;
    const double cnst3585 = t[1127];
    const double cnst25360 = (((2.5 * cnst3585) - ((C61784 * C88835) * cnst3)) -
                              (cnst25358 * cnst3)) *
                             p;
    const double C54776 = t[1129];
    const double C55469 = t[320];
    const double C88763 = t[456];
    const double C55230 =
        ((((2 * C54776) * cnst3) - ((C55469 * C88835) * cnst3)) + C88763) -
        (cnst25360 * cnst3);
    const double C16769 = t[330];
    const double C11556 =
        ((cnst19069 - ((C16784 * C88834) * cnst3)) - ((C55230 * p) * cnst3)) +
        (yAB * C16769);
    const double C11557 = t[1086];
    const double C11566 = t[932];
    const double C16785 = t[313];
    const double C945 = ((C11556 + (yAB * C11557)) - C5774) +
                        (xCD * ((C16784 + (yAB * C16785)) + (yAB * C11566)));
    const double C16705 = t[903];
    const double C16720 = t[2057];
    const double C88908 = t[223];
    const double cnst14440 = t[2040];
    const double cnst19142 = t[670];
    const double C11520 =
        (((cnst19142 - ((C16720 * C88834) * cnst3)) + cnst14440) - C88908) +
        (yAB * C16705);
    const double C11521 = t[936];
    const double C11530 = t[934];
    const double C16721 = t[1904];
    const double C924 = ((C11520 + (yAB * C11521)) - C5745) +
                        (xCD * ((C16720 + (yAB * C16721)) + (yAB * C11530)));
    const double C15616 = t[2224];
    const double C16512 = t[1148];
    const double C16520 = t[305];
    const double cnst25382 =
        ((C15616 + (xAB * C16512)) + (xAB * (C16512 + (xAB * C16520)))) - C5608;
    const double C15632 = t[1146];
    const double C16528 = t[1131];
    const double C16536 = t[1110];
    const double C819 =
        cnst25382 +
        (xCD * ((C15632 + (xAB * C16528)) + (xAB * (C16528 + (xAB * C16536)))));
    const double C15552 = t[221];
    const double C16448 = t[2101];
    const double C16456 = t[898];
    const double cnst25391 =
        ((C15552 + (xAB * C16448)) + (xAB * (C16448 + (xAB * C16456)))) - C5579;
    const double C15568 = t[2640];
    const double C16464 = t[479];
    const double C16472 = t[514];
    const double C798 =
        cnst25391 +
        (xCD * ((C15568 + (xAB * C16464)) + (xAB * (C16464 + (xAB * C16472)))));
    const double C10740 = t[2225];
    const double C10741 = t[1065];
    const double C10749 = t[1049];
    const double C10750 = t[938];
    const double C189 =
        ((C10740 + (yAB * C10741)) - C4778) + (xCD * (C10749 + (yAB * C10750)));
    const double C10704 = t[222];
    const double C10705 = t[941];
    const double C10713 = t[1042];
    const double C10714 = t[940];
    const double C168 =
        ((C10704 + (yAB * C10705)) - C4749) + (xCD * (C10713 + (yAB * C10714)));
    const double C52742 = t[924];
    const double C88689 = t[2555];
    const double C89022 = t[220];
    const double C52380 =
        (C88689 - ((C52742 * C88835) * cnst3)) -
        ((((C88689 - ((C60066 * C88835) * cnst3)) - C89022) * p) * cnst3);
    const double C15365 = t[1066];
    const double C88506 = t[283];
    const double C15348 =
        ((cnst19121 - ((C15365 * C88834) * cnst3)) + (4 * C88506)) -
        ((C52380 * p) * cnst3);
    const double C15349 = t[1068];
    const double C15357 = t[287];
    const double cnst25425 =
        ((C15348 + (xAB * C15349)) + (xAB * (C15349 + (xAB * C15357)))) - C4612;
    const double C15366 = t[281];
    const double C15374 = t[1375];
    const double C63 =
        cnst25425 +
        (xCD * ((C15365 + (xAB * C15366)) + (xAB * (C15366 + (xAB * C15374)))));
    const double cnst25426 = cnst23752 * C63;
    const double C52244 = t[926];
    const double C59646 = t[679];
    const double cnst15097 = t[2561];
    const double cnst25446 =
        (((C59646 * de) * cnst3) - ((C52244 * C88834) * cnst3)) +
        (2.5 * cnst15097);
    const double C59634 = t[2407];
    const double C59712 = t[925];
    const double C63299 = t[678];
    const double cnst25455 =
        (((C63299 * de) * cnst3) - ((C59712 * C88834) * cnst3)) +
        ((3 * C59634) * cnst3);
    const double C101324 = t[636];
    const double C101325 = t[2524];
    const double C91507 = t[930];
    const double C63303 = ((C101324 - ((C59712 * C88397) * cnst4)) -
                           ((C91507 * C101128) * cnst50)) +
                          ((3 * C101325) * cnst4);
    const double C52194 = (cnst25446 + C88689) -
                          (((cnst25455 - ((C63303 * p) * cnst3)) * p) * cnst3);
    const double C15297 = t[929];
    const double C88504 = t[2576];
    const double cnst19193 = t[681];
    const double C15280 =
        (((cnst19193 - ((C15297 * C88834) * cnst3)) + (4 * C88504)) +
         cnst15097) -
        ((C52194 * p) * cnst3);
    const double C15281 = t[942];
    const double C15289 = t[910];
    const double cnst25470 =
        ((C15280 + (xAB * C15281)) + (xAB * (C15281 + (xAB * C15289)))) - C4583;
    const double C15298 = t[2562];
    const double C15306 = t[2618];
    const double C40 =
        cnst25470 +
        (xCD * ((C15297 + (xAB * C15298)) + (xAB * (C15298 + (xAB * C15306)))));
    const double cnst25471 = cnst23752 * C40;
    const double cnst25472 = cnst25471 - cnst25426;
    const double cnst25476 =
        (((3 * cnst25472) - (cnst23718 * C168)) + (cnst23718 * C189)) -
        (cnst23718 * C798);
    gx[372] += ((cnst25476 + (cnst23718 * C819)) + (cnst23718 * C924)) -
               (cnst23718 * C945);
    const double cnst25492 =
        (((cnst20824 * C135) + (cnst20824 * C261)) - (cnst23487 * C387)) +
        (cnst20824 * C891);
    const double cnst25495 =
        ((cnst25492 + (cnst20824 * C1017)) - (cnst23487 * C1143)) -
        (cnst23487 * C1647);
    gy[190] += (cnst25495 - (cnst23487 * C1773)) +
               (cnst0 * ((C22934 - C7021) + (yCD * C22943)));
    const double C88648 = t[2742];
    const double C18336 = -(((C57778 * C88835) + C88648) * cnst3);
    const double C57930 = t[2729];
    const double C88798 = t[2747];
    const double C18304 =
        (((C57895 * de) * cnst3) - ((C18336 * C88834) * cnst3)) -
        (((-(((C57930 * C88835) + C88798) * cnst3)) * p) * cnst3);
    const double C12598 = t[2821];
    const double C12616 = t[2808];
    const double C18305 = t[2820];
    const double C18337 = t[2807];
    const double C1911 =
        (((C18304 + (zAB * C18305)) + (zAB * C12598)) - C7047) +
        (xCD * ((C18336 + (zAB * C18337)) + (zAB * C12616)));
    const double cnst25527 =
        (((cnst20824 * C147) + (cnst20824 * C273)) - (cnst23487 * C399)) +
        (cnst20824 * C903);
    const double cnst25530 =
        ((cnst25527 + (cnst20824 * C1029)) - (cnst23487 * C1155)) -
        (cnst23487 * C1659);
    gx[183] += (cnst25530 - (cnst23487 * C1785)) + (cnst0 * C1911);
    const double C48624 = t[177];
    const double C38494 = (C48624 + (yAB * C49515)) + (yAB * C43966);
    const double C1705 = C38493 + (xCD * C38494);
    const double cnst25535 = 0.75 * C1705;
    const double C48560 = t[1173];
    const double C38466 = (C48560 + (yAB * C49455)) + (yAB * C43930);
    const double C90211 = t[1380];
    const double cnst13201 = t[1172];
    const double C48544 = (cnst13201 - ((C48560 * C88834) * cnst3)) - C90211;
    const double C1684 =
        ((C48544 + (yAB * C49440)) + (yAB * C43921)) + (xCD * C38466);
    const double C47472 = t[1208];
    const double C38334 =
        (C47472 + (xAB * C49264)) + (xAB * (C49264 + (xAB * C49272)));
    const double C1579 = C38333 + (xCD * C38334);
    const double C47408 = t[396];
    const double C38306 =
        (C47408 + (xAB * C49200)) + (xAB * (C49200 + (xAB * C49208)));
    const double C47392 = t[1367];
    const double C1558 =
        ((C47392 + (xAB * C49184)) + (xAB * (C49184 + (xAB * C49192)))) +
        (xCD * C38306);
    const double cnst25558 = 0.375 * C949;
    const double cnst25559 = 0.375 * C928;
    const double cnst25560 = 0.375 * C823;
    const double cnst25561 = 0.375 * C802;
    const double cnst25562 = 0.375 * C193;
    const double cnst25563 = 0.375 * C172;
    const double cnst25566 = (0.375 * C67) - (0.375 * C46);
    const double cnst25571 =
        ((((cnst25566 + cnst25563) - cnst25562) - cnst25561) + cnst25560) +
        cnst25559;
    const double cnst25575 =
        (((cnst25571 - cnst25558) + (0.75 * C1558)) - (0.75 * C1579)) -
        (0.75 * C1684);
    gz[222] += cnst25575 + cnst25535;
    gx[224] += cnst25535 + cnst25575;
    const double C43293 = t[1194];
    const double C43294 = t[166];
    const double C37694 = C43293 + (zAB * C43294);
    const double C1075 = C37693 + (xCD * C37694);
    const double cnst25578 = 0.75 * C1075;
    const double C43257 = t[1174];
    const double C43258 = t[169];
    const double C37666 = C43257 + (zAB * C43258);
    const double C43249 = t[172];
    const double C48545 = t[975];
    const double C1054 =
        ((C48544 + (zAB * C48545)) + (zAB * C43249)) + (xCD * C37666);
    const double C42477 = t[1349];
    const double C42478 = t[176];
    const double C36734 = C42477 + (zAB * C42478);
    const double C319 = C36733 + (xCD * C36734);
    const double C42441 = t[1360];
    const double C42442 = t[179];
    const double C36706 = C42441 + (zAB * C42442);
    const double C42432 = t[1368];
    const double C42433 = t[183];
    const double C298 = (C42432 + (zAB * C42433)) + (xCD * C36706);
    const double cnst25595 =
        ((((cnst25566 - cnst25563) + cnst25562) + (0.75 * C298)) -
         (0.75 * C319)) +
        cnst25561;
    const double cnst25599 =
        (((cnst25595 - cnst25560) + cnst25559) - cnst25558) - (0.75 * C1054);
    gz[342] += cnst25599 + cnst25578;
    gx[344] += cnst25578 + cnst25599;
    const double C48640 = t[1198];
    const double C1712 =
        ((C48640 + (yAB * C49530)) + (yAB * C43975)) + (yCD * C38494);
    const double cnst25603 = 0.75 * C1712;
    const double C1691 = C38475 + (yCD * C38466);
    const double C90174 = t[1211];
    const double cnst9794 = t[2385];
    const double C47488 = (cnst9794 - ((C47472 * C88835) * cnst3)) - C90174;
    const double C1586 =
        ((C47488 + (xAB * C49280)) + (xAB * (C49280 + (xAB * C49288)))) +
        (yCD * C38334);
    const double C31616 = t[1830];
    const double C22514 =
        (C31616 + (xAB * C33408)) + (xAB * (C33408 + (xAB * C33416)));
    const double C1570 = C22532 + (zCD * C22514);
    const double C1565 = 1 * C1570;
    const double cnst25619 = 0.375 * C956;
    const double cnst25620 = 0.375 * C935;
    const double cnst25621 = 0.375 * C830;
    const double cnst25622 = 0.375 * C809;
    const double cnst25623 = 0.375 * C200;
    const double cnst25624 = 0.375 * C179;
    const double cnst25627 = (0.375 * C74) - (0.375 * C53);
    const double cnst25632 =
        ((((cnst25627 + cnst25624) - cnst25623) - cnst25622) + cnst25621) +
        cnst25620;
    const double cnst25636 =
        (((cnst25632 - cnst25619) + (0.75 * C1565)) - (0.75 * C1586)) -
        (0.75 * C1691);
    gz[223] += cnst25636 + cnst25603;
    gy[224] += cnst25603 + cnst25636;
    const double C43302 = t[1199];
    const double C43303 = t[694];
    const double C1082 = (C43302 + (zAB * C43303)) + (yCD * C37694);
    const double cnst25639 = 0.75 * C1082;
    const double C1061 = C37675 + (yCD * C37666);
    const double C42487 = t[698];
    const double C47489 = t[946];
    const double C326 =
        ((C47488 + (zAB * C47489)) + (zAB * C42487)) + (yCD * C36734);
    const double C26649 = t[615];
    const double C26650 = t[526];
    const double C20914 = C26649 + (zAB * C26650);
    const double C310 = C20932 + (zCD * C20914);
    const double C305 = 1 * C310;
    const double cnst25653 =
        ((((cnst25627 - cnst25624) + cnst25623) + (0.75 * C305)) -
         (0.75 * C326)) +
        cnst25622;
    const double cnst25657 =
        (((cnst25653 - cnst25621) + cnst25620) - cnst25619) - (0.75 * C1061);
    gz[343] += cnst25657 + cnst25639;
    gy[344] += cnst25639 + cnst25657;
    const double C32832 = t[71];
    const double C22702 = (C32832 + (yAB * C33723)) + (yAB * C28174);
    const double C1703 = C22701 + (xCD * C22702);
    const double cnst25661 = 0.75 * C1703;
    const double C22674 = (C32768 + (yAB * C33663)) + (yAB * C28138);
    const double C89563 = t[653];
    const double cnst12268 = t[646];
    const double C32752 = (cnst12268 - ((C32768 * C88834) * cnst3)) - C89563;
    const double C1682 =
        ((C32752 + (yAB * C33648)) + (yAB * C28129)) + (xCD * C22674);
    const double C31680 = t[749];
    const double C22542 =
        (C31680 + (xAB * C33472)) + (xAB * (C33472 + (xAB * C33480)));
    const double C1577 = C22541 + (xCD * C22542);
    const double C31600 = t[633];
    const double C1556 =
        ((C31600 + (xAB * C33392)) + (xAB * (C33392 + (xAB * C33400)))) +
        (xCD * C22514);
    const double cnst25681 = 0.375 * C947;
    const double cnst25682 = 0.375 * C926;
    const double cnst25683 = 0.375 * C821;
    const double cnst25684 = 0.375 * C800;
    const double cnst25685 = 0.375 * C191;
    const double cnst25686 = 0.375 * C170;
    const double cnst25689 = (0.375 * C65) - (0.375 * C44);
    const double cnst25694 =
        ((((cnst25689 + cnst25686) - cnst25685) - cnst25684) + cnst25683) +
        cnst25682;
    const double cnst25698 =
        (((cnst25694 - cnst25681) + (0.75 * C1556)) - (0.75 * C1577)) -
        (0.75 * C1682);
    gy[222] += cnst25698 + cnst25661;
    gx[223] += cnst25661 + cnst25698;
    const double C27501 = t[2686];
    const double C27502 = t[508];
    const double C21902 = C27501 + (zAB * C27502);
    const double C1073 = C21901 + (xCD * C21902);
    const double cnst25701 = 0.75 * C1073;
    const double C27465 = t[2678];
    const double C27466 = t[511];
    const double C21874 = C27465 + (zAB * C27466);
    const double C27457 = t[516];
    const double C32753 = t[513];
    const double C1052 =
        ((C32752 + (zAB * C32753)) + (zAB * C27457)) + (xCD * C21874);
    const double C26685 = t[610];
    const double C26686 = t[520];
    const double C20942 = C26685 + (zAB * C26686);
    const double C317 = C20941 + (xCD * C20942);
    const double C26640 = t[634];
    const double C26641 = t[530];
    const double C296 = (C26640 + (zAB * C26641)) + (xCD * C20914);
    const double cnst25717 =
        ((((cnst25689 - cnst25686) + cnst25685) + (0.75 * C296)) -
         (0.75 * C317)) +
        cnst25684;
    const double cnst25721 =
        (((cnst25717 - cnst25683) + cnst25682) - cnst25681) - (0.75 * C1052);
    gy[342] += cnst25721 + cnst25701;
    gx[343] += cnst25701 + cnst25721;
    const double C55712 = t[1658];
    const double C6770 = (C55712 + (yAB * C57324)) + (yAB * C102075);
    const double C1719 = (C38512 - C6770) + (zCD * C38494);
    const double C55587 = t[2679];
    const double C6741 = (C55587 + (yAB * C57263)) + (yAB * C102068);
    const double C1698 = (C38484 - C6741) + (zCD * C38466);
    const double C53543 = t[2491];
    const double C6604 =
        (C53543 + (xAB * C56908)) + (xAB * (C56908 + (xAB * C56923)));
    const double C1593 = (C38352 - C6604) + (zCD * C38334);
    const double C53416 = t[1825];
    const double C6575 =
        (C53416 + (xAB * C56788)) + (xAB * (C56788 + (xAB * C56803)));
    const double C1572 = (C38324 - C6575) + (zCD * C38306);
    const double cnst25744 = 0.375 * C963;
    const double cnst25745 = 0.375 * C942;
    const double cnst25746 = 0.375 * C837;
    const double cnst25747 = 0.375 * C816;
    const double cnst25748 = 0.375 * C207;
    const double cnst25749 = 0.375 * C186;
    const double cnst25752 = (0.375 * C81) - (0.375 * C60);
    const double cnst25757 =
        ((((cnst25752 + cnst25749) - cnst25748) - cnst25747) + cnst25746) +
        cnst25745;
    const double cnst25761 =
        (((cnst25757 - cnst25744) + (0.75 * C1572)) - (0.75 * C1593)) -
        (0.75 * C1698);
    gz[224] += cnst25761 + (0.75 * C1719);
    const double C101882 = t[2687];
    const double C101883 = t[829];
    const double C5940 = C101882 + (zAB * C101883);
    const double C1089 = (C37712 - C5940) + (zCD * C37694);
    const double C101875 = t[2680];
    const double C101876 = t[833];
    const double C5911 = C101875 + (zAB * C101876);
    const double C1068 = (C37684 - C5911) + (zCD * C37666);
    const double C101648 = t[2499];
    const double C101649 = t[835];
    const double C4944 = C101648 + (zAB * C101649);
    const double C333 = (C36752 - C4944) + (zCD * C36734);
    const double C101641 = t[2516];
    const double C101642 = t[837];
    const double C4915 = C101641 + (zAB * C101642);
    const double C312 = (C36724 - C4915) + (zCD * C36706);
    const double cnst25782 =
        ((((cnst25752 - cnst25749) + cnst25748) + (0.75 * C312)) -
         (0.75 * C333)) +
        cnst25747;
    gz[344] +=
        ((((cnst25782 - cnst25746) + cnst25745) - cnst25744) - (0.75 * C1068)) +
        (0.75 * C1089);
    const double C32848 = t[2693];
    const double C1710 =
        (((C32848 + (yAB * C33738)) + (yAB * C28183)) - C6770) + (yCD * C22702);
    const double C1689 = (C22683 - C6741) + (yCD * C22674);
    const double C31696 = t[78];
    const double cnst25799 =
        ((C31696 + (xAB * C33488)) + (xAB * (C33488 + (xAB * C33496)))) - C6604;
    const double C1584 = cnst25799 + (yCD * C22542);
    const double C1563 = (C22523 - C6575) + (yCD * C22514);
    const double cnst25804 = 0.375 * C954;
    const double cnst25805 = 0.375 * C933;
    const double cnst25806 = 0.375 * C828;
    const double cnst25807 = 0.375 * C807;
    const double cnst25808 = 0.375 * C198;
    const double cnst25809 = 0.375 * C177;
    const double cnst25812 = (0.375 * C72) - (0.375 * C51);
    const double cnst25817 =
        ((((cnst25812 + cnst25809) - cnst25808) - cnst25807) + cnst25806) +
        cnst25805;
    const double cnst25821 =
        (((cnst25817 - cnst25804) + (0.75 * C1563)) - (0.75 * C1584)) -
        (0.75 * C1689);
    gy[223] += cnst25821 + (0.75 * C1710);
    const double C27510 = t[2694];
    const double C27511 = t[864];
    const double C1080 = ((C27510 + (zAB * C27511)) - C5940) + (yCD * C21902);
    const double C1059 = (C21883 - C5911) + (yCD * C21874);
    const double C26694 = t[80];
    const double C26695 = t[877];
    const double C324 = ((C26694 + (zAB * C26695)) - C4944) + (yCD * C20942);
    const double C303 = (C20923 - C4915) + (yCD * C20914);
    const double cnst25840 =
        ((((cnst25812 - cnst25809) + cnst25808) + (0.75 * C303)) -
         (0.75 * C324)) +
        cnst25807;
    gy[343] +=
        ((((cnst25840 - cnst25806) + cnst25805) - cnst25804) - (0.75 * C1059)) +
        (0.75 * C1080);
    const double C12373 = t[141];
    const double C17024 = t[1678];
    const double C17040 = t[1666];
    const double C17916 = t[1432];
    const double C1701 =
        (((C17024 + (yAB * C17916)) + (yAB * C12373)) - C6770) +
        (xCD * ((C17040 + (yAB * C17931)) + (yAB * C12382)));
    const double C16960 = t[2829];
    const double C16976 = t[522];
    const double C1680 =
        (((C16960 + (yAB * C17856)) + (yAB * C12337)) - C6741) +
        (xCD * ((C16976 + (yAB * C17871)) + (yAB * C12346)));
    const double C15872 = t[2508];
    const double C17672 = t[2787];
    const double cnst25866 =
        ((C15872 + (xAB * C17664)) + (xAB * (C17664 + (xAB * C17672)))) - C6604;
    const double C15888 = t[1379];
    const double C1575 =
        cnst25866 +
        (xCD * ((C15888 + (xAB * C17680)) + (xAB * (C17680 + (xAB * C17688)))));
    const double C15808 = t[2531];
    const double cnst25875 =
        ((C15808 + (xAB * C17600)) + (xAB * (C17600 + (xAB * C17608)))) - C6575;
    const double C15824 = t[2626];
    const double C1554 =
        cnst25875 +
        (xCD * ((C15824 + (xAB * C17616)) + (xAB * (C17616 + (xAB * C17624)))));
    const double cnst25877 = 0.375 * C945;
    const double cnst25878 = 0.375 * C924;
    const double cnst25879 = 0.375 * C819;
    const double cnst25880 = 0.375 * C798;
    const double cnst25881 = 0.375 * C189;
    const double cnst25882 = 0.375 * C168;
    const double cnst25885 = (0.375 * C63) - (0.375 * C40);
    const double cnst25890 =
        ((((cnst25885 + cnst25882) - cnst25881) - cnst25880) + cnst25879) +
        cnst25878;
    const double cnst25894 =
        (((cnst25890 - cnst25877) + (0.75 * C1554)) - (0.75 * C1575)) -
        (0.75 * C1680);
    gx[222] += cnst25894 + (0.75 * C1701);
    const double C11700 = t[1679];
    const double C11701 = t[308];
    const double C11709 = t[395];
    const double C11710 = t[893];
    const double C1071 =
        ((C11700 + (zAB * C11701)) - C5940) + (xCD * (C11709 + (zAB * C11710)));
    const double C11664 = t[2830];
    const double C11665 = t[902];
    const double C11673 = t[393];
    const double C11674 = t[896];
    const double C1050 =
        ((C11664 + (zAB * C11665)) - C5911) + (xCD * (C11673 + (zAB * C11674)));
    const double C10884 = t[2509];
    const double C10885 = t[291];
    const double C10893 = t[2490];
    const double C10894 = t[906];
    const double C315 =
        ((C10884 + (zAB * C10885)) - C4944) + (xCD * (C10893 + (zAB * C10894)));
    const double C10848 = t[2532];
    const double C10849 = t[911];
    const double C10857 = t[2513];
    const double C10858 = t[909];
    const double C294 =
        ((C10848 + (zAB * C10849)) - C4915) + (xCD * (C10857 + (zAB * C10858)));
    const double cnst25919 =
        ((((cnst25885 - cnst25882) + cnst25881) + (0.75 * C294)) -
         (0.75 * C315)) +
        cnst25880;
    gx[342] +=
        ((((cnst25919 - cnst25879) + cnst25878) - cnst25877) - (0.75 * C1050)) +
        (0.75 * C1071);
    const double C21770 = (C32640 + (yAB * C32641)) + (yAB * C27394);
    const double C21769 =
        ((yAB * C32625) - (((C32640 * C88834) + C89209) * cnst3)) +
        (yAB * C27385);
    const double C968 = C21769 + (xCD * C21770);
    const double cnst25932 = 0.75 * C968;
    const double C31488 = t[1604];
    const double C21610 =
        (C31488 + (xAB * C32384)) + (xAB * (C32384 + (xAB * C32392)));
    const double C31472 = t[998];
    const double C842 =
        ((C31472 + (xAB * C32368)) + (xAB * (C32368 + (xAB * C32376)))) +
        (xCD * C21610);
    const double C26577 = t[785];
    const double C20810 = C26577 + (yAB * C26578);
    const double C20809 = t[1001];
    const double C212 = C20809 + (xCD * C20810);
    const double C31225 = t[710];
    const double C20650 =
        (C31225 + (xAB * C31226)) + (xAB * (C31226 + (xAB * C31234)));
    const double C20649 = t[1004];
    const double C86 = C20649 + (xCD * C20650);
    const double cnst25953 = ((-(0.125 * C44)) - (0.125 * C65)) + (0.25 * C86);
    const double cnst25958 =
        ((((3 * cnst25953) + cnst25686) + cnst25685) - (0.75 * C212)) +
        cnst25684;
    const double cnst25962 =
        (((cnst25958 + cnst25683) - (0.75 * C842)) - cnst25682) - cnst25681;
    gy[366] += cnst25962 + cnst25932;
    gx[367] += cnst25932 + cnst25962;
    const double C48432 = t[1717];
    const double C37562 = (C48432 + (yAB * C48433)) + (yAB * C43186);
    const double C37571 = t[814];
    const double C977 = C37571 + (yCD * C37562);
    const double cnst25966 = 0.75 * C977;
    const double C47280 = t[2357];
    const double C37402 =
        (C47280 + (xAB * C48176)) + (xAB * (C48176 + (xAB * C48184)));
    const double C37411 = t[819];
    const double C851 = C37411 + (yCD * C37402);
    const double C42369 = t[98];
    const double C36602 = C42369 + (yAB * C42370);
    const double C36611 = t[822];
    const double C221 = C36611 + (yCD * C36602);
    const double C89499 = t[715];
    const double cnst12304 = t[662];
    const double C20668 =
        (((cnst12304 - ((C31225 * C88836) * cnst3)) - C89499) +
         (xAB * C31260)) +
        (xAB * (C31260 + (xAB * C31268)));
    const double cnst25982 = 0.25 * (C20668 + (zCD * C20650));
    const double cnst25987 = ((-(0.125 * C53)) - (0.125 * C74)) + cnst25982;
    const double cnst25992 =
        ((((3 * cnst25987) + cnst25624) + cnst25623) - (0.75 * C221)) +
        cnst25622;
    const double cnst25996 =
        (((cnst25992 + cnst25621) - (0.75 * C851)) - cnst25620) - cnst25619;
    gz[367] += cnst25996 + cnst25966;
    gy[368] += cnst25966 + cnst25996;
    const double C37561 = t[1072];
    const double C970 = C37561 + (xCD * C37562);
    const double cnst25998 = 0.75 * C970;
    const double C37401 = t[1076];
    const double C844 = C37401 + (xCD * C37402);
    const double C36601 = t[1080];
    const double C214 = C36601 + (xCD * C36602);
    const double C47017 = t[1636];
    const double C36442 =
        (C47017 + (xAB * C47018)) + (xAB * (C47018 + (xAB * C47026)));
    const double C36441 = t[1084];
    const double C88 = C36441 + (xCD * C36442);
    const double cnst26012 = ((-(0.125 * C46)) - (0.125 * C67)) + (0.25 * C88);
    const double cnst26017 =
        ((((3 * cnst26012) + cnst25563) + cnst25562) - (0.75 * C214)) +
        cnst25561;
    const double cnst26021 =
        (((cnst26017 + cnst25560) - (0.75 * C844)) - cnst25559) - cnst25558;
    gz[366] += cnst26021 + cnst25998;
    gx[368] += cnst25998 + cnst26021;
    const double C107130 = t[1992];
    const double C107281 = t[454];
    const double C55527 = t[441];
    const double C55345 = (C107130 - ((C55527 * C88836) * cnst3)) - C107281;
    const double C5803 = (C55345 + (yAB * C55361)) + (yAB * C101848);
    const double cnst26032 = (C55345 * de) * cnst3;
    const double C67729 = t[1100];
    const double C73859 = t[2627];
    const double C89685 = t[2692];
    const double C67584 =
        (C89414 - ((C67729 * C88836) * cnst3)) -
        ((((C89414 - ((C73859 * C88836) * cnst3)) - C89685) * p) * cnst3);
    const double C32656 =
        ((cnst26032 - ((C32640 * C88835) * cnst3)) + (4 * C89250)) -
        ((C67584 * p) * cnst3);
    const double C975 =
        (((C32656 + (yAB * C32657)) + (yAB * C27403)) - C5803) + (yCD * C21770);
    const double C53170 = t[688];
    const double C5637 =
        (C53170 + (xAB * C54862)) + (xAB * (C54862 + (xAB * C54877)));
    const double C31504 = t[788];
    const double cnst26056 =
        ((C31504 + (xAB * C32400)) + (xAB * (C32400 + (xAB * C32408)))) - C5637;
    const double C849 = cnst26056 + (yCD * C21610);
    const double C101613 = t[689];
    const double C4807 = C101613 + (yAB * C101614);
    const double C26586 = t[790];
    const double C219 = ((C26586 + (yAB * C26587)) - C4807) + (yCD * C20810);
    const double C107057 = t[2125];
    const double C107251 = t[2553];
    const double C52832 = t[1611];
    const double C52557 = (C107057 - ((C52832 * C88836) * cnst3)) - C107251;
    const double C4641 =
        (C52557 + (xAB * C52573)) + (xAB * (C52573 + (xAB * C52588)));
    const double cnst26074 = (C52557 * de) * cnst3;
    const double C20659 =
        (((cnst26074 - ((C31225 * C88835) * cnst3)) - C89496) +
         (xAB * C31243)) +
        (xAB * (C31243 + (xAB * C31251)));
    const double C93 = (C20659 - C4641) + (yCD * C20650);
    const double cnst26084 = ((-(0.125 * C51)) - (0.125 * C72)) + (0.25 * C93);
    const double cnst26089 =
        ((((3 * cnst26084) + cnst25809) + cnst25808) - (0.75 * C219)) +
        cnst25807;
    gy[367] +=
        ((((cnst26089 + cnst25806) - (0.75 * C849)) - cnst25805) - cnst25804) +
        (0.75 * C975);
    const double C90209 = t[237];
    const double cnst8573 = t[1982];
    const double C43203 =
        (((cnst26032 - ((C48432 * C88836) * cnst3)) + cnst8573) - C90209) +
        (yAB * C48465);
    const double C984 = ((C43203 + (yAB * C43204)) - C5803) + (zCD * C37562);
    const double C47312 = t[691];
    const double cnst26107 =
        ((C47312 + (xAB * C48208)) + (xAB * (C48208 + (xAB * C48216)))) - C5637;
    const double C858 = cnst26107 + (zCD * C37402);
    const double C42387 = t[692];
    const double C228 = ((C42387 + (yAB * C42388)) - C4807) + (zCD * C36602);
    const double C90142 = t[296];
    const double cnst8931 = t[2118];
    const double C42243 =
        (((cnst26074 - ((C47017 * C88836) * cnst3)) + cnst8931) - C90142) +
        (xAB * C47052);
    const double C102 =
        ((C42243 + (xAB * (C47052 + (xAB * C47060)))) - C4641) + (zCD * C36442);
    const double cnst26127 = ((-(0.125 * C60)) - (0.125 * C81)) + (0.25 * C102);
    const double cnst26132 =
        ((((3 * cnst26127) + cnst25749) + cnst25748) - (0.75 * C228)) +
        cnst25747;
    gz[368] +=
        ((((cnst26132 + cnst25746) - (0.75 * C858)) - cnst25745) - cnst25744) +
        (0.75 * C984);
    const double C16848 = t[1025];
    const double C89004 = t[457];
    const double C16832 =
        (cnst26032 - ((C16848 * C88834) * cnst3)) -
        ((((C88763 - ((C55531 * C88836) * cnst3)) - C89004) * p) * cnst3);
    const double C966 = (((C16832 + (yAB * C16833)) + (yAB * C11593)) - C5803) +
                        (xCD * ((C16848 + (yAB * C16849)) + (yAB * C11602)));
    const double C15680 = t[733];
    const double cnst26157 =
        ((C15680 + (xAB * C16576)) + (xAB * (C16576 + (xAB * C16584)))) - C5637;
    const double C15696 = t[1927];
    const double C840 =
        cnst26157 +
        (xCD * ((C15696 + (xAB * C16592)) + (xAB * (C16592 + (xAB * C16600)))));
    const double C10776 = t[734];
    const double C10785 = t[135];
    const double C210 =
        ((C10776 + (yAB * C10777)) - C4807) + (xCD * (C10785 + (yAB * C10786)));
    const double C60124 = t[2433];
    const double C89025 = t[2526];
    const double C52561 =
        (C88689 - ((C52836 * C88836) * cnst3)) -
        ((((C88689 - ((C60124 * C88836) * cnst3)) - C89025) * p) * cnst3);
    const double C15416 =
        ((cnst26074 - ((C15433 * C88834) * cnst3)) + ((2 * C15434) * cnst3)) -
        ((C52561 * p) * cnst3);
    const double cnst26187 =
        ((C15416 + (xAB * C15417)) + (xAB * (C15417 + (xAB * C15425)))) - C4641;
    const double C84 =
        cnst26187 +
        (xCD * ((C15433 + (xAB * C15434)) + (xAB * (C15434 + (xAB * C15442)))));
    const double cnst26193 = ((-(0.125 * C40)) - (0.125 * C63)) + (0.25 * C84);
    const double cnst26198 =
        ((((3 * cnst26193) + cnst25882) + cnst25881) - (0.75 * C210)) +
        cnst25880;
    gx[366] +=
        ((((cnst26198 + cnst25879) - (0.75 * C840)) - cnst25878) - cnst25877) +
        (0.75 * C966);
    const double C38654 = (C49760 + (zAB * C49761)) + (zAB * C44110);
    const double C1831 = C38653 + (xCD * C38654);
    const double cnst26206 = cnst23487 * C1831;
    const double C49697 = t[1312];
    const double C38626 = (C49696 + (zAB * C49697)) + (zAB * C44074);
    const double C49681 = t[1051];
    const double C90237 = t[214];
    const double cnst16803 = t[199];
    const double C38625 =
        (((cnst16803 - ((C49696 * C88834) * cnst3)) - C90237) +
         (zAB * C49681)) +
        (zAB * C44065);
    const double C1810 = C38625 + (xCD * C38626);
    const double cnst26216 = cnst20824 * C1705;
    const double cnst26217 = cnst20824 * C1684;
    const double cnst26218 = cnst20824 * C1579;
    const double cnst26219 = cnst20824 * C1558;
    const double cnst26220 = cnst20824 * C1075;
    const double cnst26221 = cnst20824 * C1054;
    const double cnst26222 = cnst23752 * C949;
    const double cnst26223 = cnst23752 * C928;
    const double cnst26224 = cnst23752 * C823;
    const double cnst26225 = cnst23752 * C802;
    const double cnst26226 = cnst20824 * C319;
    const double cnst26227 = cnst20824 * C298;
    const double cnst26228 = cnst23752 * C193;
    const double cnst26229 = cnst23752 * C172;
    const double cnst26234 =
        ((((cnst23794 + cnst26229) - cnst26228) - cnst26227) + cnst26226) +
        cnst26225;
    const double cnst26239 =
        ((((cnst26234 - cnst26224) + cnst26223) - cnst26222) - cnst26221) +
        cnst26220;
    const double cnst26244 =
        ((((cnst26239 - cnst26219) + cnst26218) - cnst26217) + cnst26216) +
        (cnst23487 * C1810);
    gz[192] += cnst26244 - cnst26206;
    gx[194] += cnst26244 - cnst26206;
    const double C48688 = t[200];
    const double C38522 = (C48688 + (yAB * C49575)) + (yAB * C44002);
    const double C1726 = C38521 + (xCD * C38522);
    const double cnst26248 = cnst23487 * C1726;
    const double C47536 = t[232];
    const double C38362 =
        (C47536 + (xAB * C49328)) + (xAB * (C49328 + (xAB * C49336)));
    const double C1600 = C38361 + (xCD * C38362);
    const double cnst26254 = cnst20824 * C970;
    const double cnst26255 = cnst20824 * C844;
    const double cnst26256 = cnst20824 * C214;
    const double cnst26259 = (cnst23788 + cnst23793) - (cnst20824 * C88);
    const double cnst26264 =
        ((((cnst26259 - cnst26229) - cnst26228) + cnst26256) + cnst26225) +
        cnst26224;
    const double cnst26269 =
        ((((cnst26264 - cnst26255) - cnst26223) - cnst26222) + cnst26254) -
        cnst26219;
    const double cnst26273 =
        (((cnst26269 - cnst26218) + (cnst23487 * C1600)) + cnst26217) +
        cnst26216;
    gz[216] += cnst26273 - cnst26248;
    gx[218] += cnst26273 - cnst26248;
    const double C43329 = t[147];
    const double C37722 = C43329 + (zAB * C43330);
    const double C1096 = C37721 + (xCD * C37722);
    const double cnst26276 = cnst23487 * C1096;
    const double C42513 = t[194];
    const double C36762 = C42513 + (zAB * C42514);
    const double C340 = C36761 + (xCD * C36762);
    const double cnst26284 =
        ((((cnst26259 + cnst26229) + cnst26228) - cnst26256) - cnst26227) -
        cnst26226;
    const double cnst26289 =
        ((((cnst26284 + (cnst23487 * C340)) - cnst26225) - cnst26224) +
         cnst26255) -
        cnst26223;
    const double cnst26293 =
        (((cnst26289 - cnst26222) + cnst26254) + cnst26221) + cnst26220;
    gz[336] += cnst26293 - cnst26276;
    gx[338] += cnst26293 - cnst26276;
    const double C22862 = (C33968 + (zAB * C33969)) + (zAB * C28318);
    const double cnst26297 = 0.5 * (C22880 + (zCD * C22862));
    const double cnst26298 = cnst0 * cnst26297;
    const double C22834 = (C33904 + (zAB * C33905)) + (zAB * C28282);
    const double cnst26302 = 0.5 * (C22852 + (zCD * C22834));
    const double cnst26304 = cnst20824 * C1712;
    const double cnst26305 = cnst20824 * C1691;
    const double cnst26306 = cnst20824 * C1586;
    const double cnst26307 = cnst20824 * C1565;
    const double cnst26308 = cnst20824 * C1082;
    const double cnst26309 = cnst20824 * C1061;
    const double cnst26310 = cnst23752 * C956;
    const double cnst26311 = cnst23752 * C935;
    const double cnst26312 = cnst23752 * C830;
    const double cnst26313 = cnst23752 * C809;
    const double cnst26314 = cnst20824 * C326;
    const double cnst26315 = cnst20824 * C305;
    const double cnst26316 = cnst23752 * C200;
    const double cnst26317 = cnst23752 * C179;
    const double cnst26322 =
        ((((cnst23923 + cnst26317) - cnst26316) - cnst26315) + cnst26314) +
        cnst26313;
    const double cnst26327 =
        ((((cnst26322 - cnst26312) + cnst26311) - cnst26310) - cnst26309) +
        cnst26308;
    const double cnst26332 =
        ((((cnst26327 - cnst26307) + cnst26306) - cnst26305) + cnst26304) +
        (cnst0 * cnst26302);
    gz[193] += cnst26332 - cnst26298;
    gy[194] += cnst26332 - cnst26298;
    const double C32896 = t[1546];
    const double C22730 = (C32896 + (yAB * C33783)) + (yAB * C28210);
    const double C32928 =
        ((cnst4591 - ((C32896 * C88836) * cnst3)) + cnst4579) - C89574;
    const double C33813 = t[1580];
    const double C1738 =
        ((C32928 + (yAB * C33813)) + (yAB * (C33813 + (yAB * C33576)))) +
        (zCD * C22730);
    const double cnst26343 = 0.5 * C1738;
    const double cnst26344 = cnst0 * cnst26343;
    const double C31744 = t[1713];
    const double C22570 =
        (C31744 + (xAB * C33536)) + (xAB * (C33536 + (xAB * C33544)));
    const double C31776 = t[95];
    const double C1612 =
        ((C31776 + (xAB * C33568)) + (xAB * (C33568 + (xAB * C33576)))) +
        (zCD * C22570);
    const double cnst26352 = 0.5 * C1612;
    const double cnst26354 = cnst20824 * C977;
    const double cnst26355 = cnst20824 * C851;
    const double cnst26356 = cnst20824 * C221;
    const double cnst26359 = (cnst23914 + cnst23922) - (cnst0 * cnst25982);
    const double cnst26364 =
        ((((cnst26359 - cnst26317) - cnst26316) + cnst26356) + cnst26313) +
        cnst26312;
    const double cnst26369 =
        ((((cnst26364 - cnst26355) - cnst26311) - cnst26310) + cnst26354) -
        cnst26307;
    const double cnst26373 =
        (((cnst26369 - cnst26306) + (cnst0 * cnst26352)) + cnst26305) +
        cnst26304;
    gz[217] += cnst26373 - cnst26344;
    gy[218] += cnst26373 - cnst26344;
    const double C27537 = t[503];
    const double C21930 = C27537 + (zAB * C27538);
    const double cnst26378 =
        0.5 * (((C32928 + (zAB * C32929)) + (zAB * C27556)) + (zCD * C21930));
    const double cnst26379 = cnst0 * cnst26378;
    const double C26721 = t[45];
    const double C20970 = C26721 + (zAB * C26722);
    const double C26739 = t[96];
    const double cnst26383 = 0.5 * ((C26739 + (zAB * C26740)) + (zCD * C20970));
    const double cnst26389 =
        ((((cnst26359 + cnst26317) + cnst26316) - cnst26356) - cnst26315) -
        cnst26314;
    const double cnst26394 =
        ((((cnst26389 + (cnst0 * cnst26383)) - cnst26313) - cnst26312) +
         cnst26355) -
        cnst26311;
    const double cnst26398 =
        (((cnst26394 - cnst26310) + cnst26354) + cnst26309) + cnst26308;
    gz[337] += cnst26398 - cnst26379;
    gy[338] += cnst26398 - cnst26379;
    const double C1829 = C22861 + (xCD * C22862);
    const double cnst26400 = cnst23487 * C1829;
    const double C89597 = t[57];
    const double cnst16123 = t[51];
    const double C22833 =
        (((cnst16123 - ((C33904 * C88834) * cnst3)) - C89597) +
         (zAB * C33889)) +
        (zAB * C28273);
    const double C1808 = C22833 + (xCD * C22834);
    const double cnst26408 = cnst20824 * C1703;
    const double cnst26409 = cnst20824 * C1682;
    const double cnst26410 = cnst20824 * C1577;
    const double cnst26411 = cnst20824 * C1556;
    const double cnst26412 = cnst20824 * C1073;
    const double cnst26413 = cnst20824 * C1052;
    const double cnst26414 = cnst23752 * C947;
    const double cnst26415 = cnst23752 * C926;
    const double cnst26416 = cnst23752 * C821;
    const double cnst26417 = cnst23752 * C800;
    const double cnst26418 = cnst20824 * C317;
    const double cnst26419 = cnst20824 * C296;
    const double cnst26420 = cnst23752 * C191;
    const double cnst26421 = cnst23752 * C170;
    const double cnst26426 =
        ((((cnst24234 + cnst26421) - cnst26420) - cnst26419) + cnst26418) +
        cnst26417;
    const double cnst26431 =
        ((((cnst26426 - cnst26416) + cnst26415) - cnst26414) - cnst26413) +
        cnst26412;
    const double cnst26436 =
        ((((cnst26431 - cnst26411) + cnst26410) - cnst26409) + cnst26408) +
        (cnst23487 * C1808);
    gy[192] += cnst26436 - cnst26400;
    gx[193] += cnst26436 - cnst26400;
    const double C1724 = C22729 + (xCD * C22730);
    const double cnst26438 = cnst23487 * C1724;
    const double C1598 = C22569 + (xCD * C22570);
    const double cnst26441 = cnst20824 * C968;
    const double cnst26442 = cnst20824 * C842;
    const double cnst26443 = cnst20824 * C212;
    const double cnst26446 = (cnst24228 + cnst24233) - (cnst20824 * C86);
    const double cnst26451 =
        ((((cnst26446 - cnst26421) - cnst26420) + cnst26443) + cnst26417) +
        cnst26416;
    const double cnst26456 =
        ((((cnst26451 - cnst26442) - cnst26415) - cnst26414) + cnst26441) -
        cnst26411;
    const double cnst26460 =
        (((cnst26456 - cnst26410) + (cnst23487 * C1598)) + cnst26409) +
        cnst26408;
    gy[216] += cnst26460 - cnst26438;
    gx[217] += cnst26460 - cnst26438;
    const double C1094 = C21929 + (xCD * C21930);
    const double cnst26462 = cnst23487 * C1094;
    const double C338 = C20969 + (xCD * C20970);
    const double cnst26469 =
        ((((cnst26446 + cnst26421) + cnst26420) - cnst26443) - cnst26419) -
        cnst26418;
    const double cnst26474 =
        ((((cnst26469 + (cnst23487 * C338)) - cnst26417) - cnst26416) +
         cnst26442) -
        cnst26415;
    const double cnst26478 =
        (((cnst26474 - cnst26414) + cnst26441) + cnst26413) + cnst26412;
    gy[336] += cnst26478 - cnst26462;
    gx[337] += cnst26478 - cnst26462;
    const double C6936 = (C57623 + (zAB * C57639)) + (zAB * C102117);
    const double C1845 = (C38672 - C6936) + (zCD * C38654);
    const double C6907 = (C57498 + (zAB * C57515)) + (zAB * C102110);
    const double C1824 = (C38644 - C6907) + (zCD * C38626);
    const double cnst26489 = cnst20824 * C1719;
    const double cnst26490 = cnst20824 * C1698;
    const double cnst26491 = cnst20824 * C1593;
    const double cnst26492 = cnst20824 * C1572;
    const double cnst26493 = cnst20824 * C1089;
    const double cnst26494 = cnst20824 * C1068;
    const double cnst26495 = cnst23752 * C963;
    const double cnst26496 = cnst23752 * C942;
    const double cnst26497 = cnst23752 * C837;
    const double cnst26498 = cnst23752 * C816;
    const double cnst26499 = cnst20824 * C333;
    const double cnst26500 = cnst20824 * C312;
    const double cnst26501 = cnst23752 * C207;
    const double cnst26502 = cnst23752 * C186;
    const double cnst26507 =
        ((((cnst24947 + cnst26502) - cnst26501) - cnst26500) + cnst26499) +
        cnst26498;
    const double cnst26512 =
        ((((cnst26507 - cnst26497) + cnst26496) - cnst26495) - cnst26494) +
        cnst26493;
    const double cnst26517 =
        ((((cnst26512 - cnst26492) + cnst26491) - cnst26490) + cnst26489) +
        (cnst23487 * C1824);
    gz[194] += cnst26517 - (cnst23487 * C1845);
    const double C55835 = t[1277];
    const double C6799 = (C55835 + (yAB * C57381)) + (yAB * C102082);
    const double C48720 = t[810];
    const double C1740 =
        (((C48720 + (yAB * C49605)) + (yAB * C44020)) - C6799) + (zCD * C38522);
    const double C53664 = t[1789];
    const double C6633 =
        (C53664 + (xAB * C57025)) + (xAB * (C57025 + (xAB * C57040)));
    const double C47568 = t[850];
    const double cnst26532 =
        ((C47568 + (xAB * C49360)) + (xAB * (C49360 + (xAB * C49368)))) - C6633;
    const double C1614 = cnst26532 + (zCD * C38362);
    const double cnst26534 = cnst20824 * C984;
    const double cnst26535 = cnst20824 * C858;
    const double cnst26536 = cnst20824 * C228;
    const double cnst26539 = (cnst24940 + cnst24946) - (cnst20824 * C102);
    const double cnst26544 =
        ((((cnst26539 - cnst26502) - cnst26501) + cnst26536) + cnst26498) +
        cnst26497;
    const double cnst26549 =
        ((((cnst26544 - cnst26535) - cnst26496) - cnst26495) + cnst26534) -
        cnst26492;
    gz[218] += ((((cnst26549 - cnst26491) + (cnst23487 * C1614)) + cnst26490) +
                cnst26489) -
               (cnst23487 * C1740);
    const double C101889 = t[504];
    const double C5969 = C101889 + (zAB * C101890);
    const double C43347 = t[811];
    const double C1110 = ((C43347 + (zAB * C43348)) - C5969) + (zCD * C37722);
    const double C101655 = t[483];
    const double C4973 = C101655 + (zAB * C101656);
    const double C42531 = t[851];
    const double C354 = ((C42531 + (zAB * C42532)) - C4973) + (zCD * C36762);
    const double cnst26568 =
        ((((cnst26539 + cnst26502) + cnst26501) - cnst26536) - cnst26500) -
        cnst26499;
    const double cnst26573 =
        ((((cnst26568 + (cnst23487 * C354)) - cnst26498) - cnst26497) +
         cnst26535) -
        cnst26496;
    gz[338] +=
        ((((cnst26573 - cnst26495) + cnst26534) + cnst26494) + cnst26493) -
        (cnst23487 * C1110);
    const double C89599 = t[507];
    const double cnst17907 = t[436];
    const double C28326 =
        (((cnst24038 - ((C33968 * C88835) * cnst3)) + cnst17907) - C89599) +
        (zAB * C33985);
    const double C1836 = ((C28326 + (zAB * C28327)) - C6936) + (yCD * C22862);
    const double C1815 = (C22843 - C6907) + (yCD * C22834);
    const double cnst26590 = cnst20824 * C1710;
    const double cnst26591 = cnst20824 * C1689;
    const double cnst26592 = cnst20824 * C1584;
    const double cnst26593 = cnst20824 * C1563;
    const double cnst26594 = cnst20824 * C1080;
    const double cnst26595 = cnst20824 * C1059;
    const double cnst26596 = cnst23752 * C954;
    const double cnst26597 = cnst23752 * C933;
    const double cnst26598 = cnst23752 * C828;
    const double cnst26599 = cnst23752 * C807;
    const double cnst26600 = cnst20824 * C324;
    const double cnst26601 = cnst20824 * C303;
    const double cnst26602 = cnst23752 * C198;
    const double cnst26603 = cnst23752 * C177;
    const double cnst26608 =
        ((((cnst25235 + cnst26603) - cnst26602) - cnst26601) + cnst26600) +
        cnst26599;
    const double cnst26613 =
        ((((cnst26608 - cnst26598) + cnst26597) - cnst26596) - cnst26595) +
        cnst26594;
    const double cnst26618 =
        ((((cnst26613 - cnst26593) + cnst26592) - cnst26591) + cnst26590) +
        (cnst23487 * C1815);
    gy[193] += cnst26618 - (cnst23487 * C1836);
    const double C32912 = t[2266];
    const double C1731 =
        (((C32912 + (yAB * C33798)) + (yAB * C28219)) - C6799) + (yCD * C22730);
    const double C31760 = t[1801];
    const double cnst26628 =
        ((C31760 + (xAB * C33552)) + (xAB * (C33552 + (xAB * C33560)))) - C6633;
    const double C1605 = cnst26628 + (yCD * C22570);
    const double cnst26630 = cnst20824 * C975;
    const double cnst26631 = cnst20824 * C849;
    const double cnst26632 = cnst20824 * C219;
    const double cnst26635 = (cnst25224 + cnst25234) - (cnst20824 * C93);
    const double cnst26640 =
        ((((cnst26635 - cnst26603) - cnst26602) + cnst26632) + cnst26599) +
        cnst26598;
    const double cnst26645 =
        ((((cnst26640 - cnst26631) - cnst26597) - cnst26596) + cnst26630) -
        cnst26593;
    gy[217] += ((((cnst26645 - cnst26592) + (cnst23487 * C1605)) + cnst26591) +
                cnst26590) -
               (cnst23487 * C1731);
    const double C27546 = t[2267];
    const double C1101 = ((C27546 + (zAB * C27547)) - C5969) + (yCD * C21930);
    const double C26730 = t[1802];
    const double C345 = ((C26730 + (zAB * C26731)) - C4973) + (yCD * C20970);
    const double cnst26662 =
        ((((cnst26635 + cnst26603) + cnst26602) - cnst26632) - cnst26601) -
        cnst26600;
    const double cnst26667 =
        ((((cnst26662 + (cnst23487 * C345)) - cnst26599) - cnst26598) +
         cnst26631) -
        cnst26597;
    gy[337] +=
        ((((cnst26667 - cnst26596) + cnst26630) + cnst26595) + cnst26594) -
        (cnst23487 * C1101);
    const double C18161 = t[2791];
    const double C18176 = t[2813];
    const double C88958 = t[2836];
    const double C6939 = (((cnst24038 - ((C18176 * C88834) * cnst3)) - C88958) +
                          (zAB * C18161)) +
                         (zAB * C12517);
    const double C1827 =
        (C6939 - C6936) + (xCD * ((C18176 + (zAB * C18177)) + (zAB * C12526)));
    const double C88957 = t[485];
    const double cnst17664 = t[391];
    const double C12480 =
        (((cnst24087 - ((C18112 * C88834) * cnst3)) + cnst17664) - C88957) +
        (zAB * C18097);
    const double C1806 = ((C12480 + (zAB * C12481)) - C6907) +
                         (xCD * ((C18112 + (zAB * C18113)) + (zAB * C12490)));
    const double cnst26693 = cnst20824 * C1701;
    const double cnst26694 = cnst20824 * C1680;
    const double cnst26695 = cnst20824 * C1575;
    const double cnst26696 = cnst20824 * C1554;
    const double cnst26697 = cnst20824 * C1071;
    const double cnst26698 = cnst20824 * C1050;
    const double cnst26699 = cnst23752 * C945;
    const double cnst26700 = cnst23752 * C924;
    const double cnst26701 = cnst23752 * C819;
    const double cnst26702 = cnst23752 * C798;
    const double cnst26703 = cnst20824 * C315;
    const double cnst26704 = cnst20824 * C294;
    const double cnst26705 = cnst23752 * C189;
    const double cnst26706 = cnst23752 * C168;
    const double cnst26711 =
        ((((cnst25472 + cnst26706) - cnst26705) - cnst26704) + cnst26703) +
        cnst26702;
    const double cnst26716 =
        ((((cnst26711 - cnst26701) + cnst26700) - cnst26699) - cnst26698) +
        cnst26697;
    const double cnst26721 =
        ((((cnst26716 - cnst26696) + cnst26695) - cnst26694) + cnst26693) +
        (cnst23487 * C1806);
    gx[192] += cnst26721 - (cnst23487 * C1827);
    const double C17088 = t[1316];
    const double C17104 = t[1307];
    const double C1722 =
        (((C17088 + (yAB * C17976)) + (yAB * C12409)) - C6799) +
        (xCD * ((C17104 + (yAB * C17991)) + (yAB * C12418)));
    const double C15936 = t[2206];
    const double cnst26736 =
        ((C15936 + (xAB * C17728)) + (xAB * (C17728 + (xAB * C17736)))) - C6633;
    const double C15952 = t[899];
    const double C1596 =
        cnst26736 +
        (xCD * ((C15952 + (xAB * C17744)) + (xAB * (C17744 + (xAB * C17752)))));
    const double cnst26738 = cnst20824 * C966;
    const double cnst26739 = cnst20824 * C840;
    const double cnst26740 = cnst20824 * C210;
    const double cnst26743 = (cnst25471 + cnst25426) - (cnst20824 * C84);
    const double cnst26748 =
        ((((cnst26743 - cnst26706) - cnst26705) + cnst26740) + cnst26702) +
        cnst26701;
    const double cnst26753 =
        ((((cnst26748 - cnst26739) - cnst26700) - cnst26699) + cnst26738) -
        cnst26696;
    gx[216] += ((((cnst26753 - cnst26695) + (cnst23487 * C1596)) + cnst26694) +
                cnst26693) -
               (cnst23487 * C1722);
    const double C11736 = t[1318];
    const double C11745 = t[2805];
    const double C1092 =
        ((C11736 + (zAB * C11737)) - C5969) + (xCD * (C11745 + (zAB * C11746)));
    const double C10920 = t[2207];
    const double C10929 = t[482];
    const double C336 =
        ((C10920 + (zAB * C10921)) - C4973) + (xCD * (C10929 + (zAB * C10930)));
    const double cnst26772 =
        ((((cnst26743 + cnst26706) + cnst26705) - cnst26740) - cnst26704) -
        cnst26703;
    const double cnst26777 =
        ((((cnst26772 + (cnst23487 * C336)) - cnst26702) - cnst26701) +
         cnst26739) -
        cnst26700;
    gx[336] +=
        ((((cnst26777 - cnst26699) + cnst26738) + cnst26698) + cnst26697) -
        (cnst23487 * C1092);
    const double C22890 = (C34032 + (zAB * C34033)) + (zAB * C28354);
    const double C1850 = C22889 + (xCD * C22890);
    const double cnst26811 =
        (((cnst25953 - (0.125 * C170)) - (0.125 * C191)) + (0.25 * C212)) +
        (0.25 * C296);
    const double cnst26815 =
        (((cnst26811 + (0.25 * C317)) - (0.5 * C338)) - (0.125 * C800)) -
        (0.125 * C821);
    const double cnst26819 =
        (((cnst26815 + (0.25 * C842)) - (0.125 * C926)) - (0.125 * C947)) +
        (0.25 * C968);
    const double cnst26823 =
        (((cnst26819 + (0.25 * C1052)) + (0.25 * C1073)) - (0.5 * C1094)) +
        (0.25 * C1556);
    const double cnst26827 =
        (((cnst26823 + (0.25 * C1577)) - (0.5 * C1598)) + (0.25 * C1682)) +
        (0.25 * C1703);
    const double cnst26830 =
        ((cnst26827 - (0.5 * C1724)) - (0.5 * C1808)) - (0.5 * C1829);
    gy[186] += cnst26830 + C1850;
    gx[187] += C1850 + cnst26830;
    const double C101399 = t[85];
    const double C76396 =
        ((3 * C101399) * cnst4) -
        (((C74913 * C88407) * cnst4) + ((C95534 * C101134) * cnst50));
    const double C74943 =
        (((3 * C74762) * cnst3) - ((C74913 * C88836) * cnst3)) -
        ((C76396 * p) * cnst3);
    const double C69941 =
        (((2.5 * cnst13759) - ((C69883 * C88836) * cnst3)) + C89446) -
        ((C74943 * p) * cnst3);
    const double C34064 =
        (((4 * C89312) - ((C34032 * C88836) * cnst3)) + cnst13759) -
        ((C69941 * p) * cnst3);
    const double C1864 =
        ((C34064 + (zAB * C34065)) + (zAB * C28372)) + (zCD * C22890);
    const double cnst26882 =
        (((cnst25987 - (0.125 * C179)) - (0.125 * C200)) + (0.25 * C221)) +
        (0.25 * C310);
    const double cnst26886 =
        (((cnst26882 + (0.25 * C326)) - cnst26383) - (0.125 * C809)) -
        (0.125 * C830);
    const double cnst26890 =
        (((cnst26886 + (0.25 * C851)) - (0.125 * C935)) - (0.125 * C956)) +
        (0.25 * C977);
    const double cnst26894 =
        (((cnst26890 + (0.25 * C1061)) + (0.25 * C1082)) - cnst26378) +
        (0.25 * C1570);
    const double cnst26898 =
        (((cnst26894 + (0.25 * C1586)) - cnst26352) + (0.25 * C1691)) +
        (0.25 * C1712);
    const double cnst26901 = ((cnst26898 - cnst26343) - cnst26302) - cnst26297;
    gy[188] += cnst26901 + C1864;
    gz[187] += C1864 + cnst26901;
    const double C38682 = (C49824 + (zAB * C49825)) + (zAB * C44146);
    const double C1852 = C38681 + (xCD * C38682);
    const double cnst26931 =
        (((cnst26012 - (0.125 * C172)) - (0.125 * C193)) + (0.25 * C214)) +
        (0.25 * C298);
    const double cnst26935 =
        (((cnst26931 + (0.25 * C319)) - (0.5 * C340)) - (0.125 * C802)) -
        (0.125 * C823);
    const double cnst26939 =
        (((cnst26935 + (0.25 * C844)) - (0.125 * C928)) - (0.125 * C949)) +
        (0.25 * C970);
    const double cnst26943 =
        (((cnst26939 + (0.25 * C1054)) + (0.25 * C1075)) - (0.5 * C1096)) +
        (0.25 * C1558);
    const double cnst26947 =
        (((cnst26943 + (0.25 * C1579)) - (0.5 * C1600)) + (0.25 * C1684)) +
        (0.25 * C1705);
    const double cnst26950 =
        ((cnst26947 - (0.5 * C1726)) - (0.5 * C1810)) - (0.5 * C1831);
    gz[186] += cnst26950 + C1852;
    gx[188] += C1852 + cnst26950;
    const double C108687 = t[86];
    const double C108746 = t[1266];
    const double C88345 = (5 * C108746) - (((C64280 * C88407) * cnst4) +
                                           ((C91476 * C108687) * cnst29));
    const double C86904 =
        ((5 * C107177) - ((C64280 * C88836) * cnst3)) - ((C88345 * p) * cnst3);
    const double C107191 = t[1449];
    const double C57744 =
        (((4 * C107191) - ((C57926 * C88836) * cnst3)) + C107177) -
        ((C86904 * p) * cnst3);
    const double C6965 = (C57744 + (zAB * C57760)) + (zAB * C102124);
    const double cnst26976 = (C57744 * de) * cnst3;
    const double C108752 = t[1310];
    const double C91951 = (5 * C108752) - (((C91476 * C88407) * cnst4) +
                                           ((C92784 * C108687) * cnst29));
    const double C101334 = (C91951 * C101017) * cnst75;
    const double cnst27001 = ((C101334 - ((C74913 * C88402) * cnst4)) -
                              ((C95534 * C101132) * cnst50)) *
                             p;
    const double cnst4609 = t[1536];
    const double cnst27003 = (((2.5 * cnst4609) - ((C75018 * C88836) * cnst3)) -
                              (cnst27001 * cnst3)) *
                             p;
    const double C69514 = t[1538];
    const double C70058 = t[1497];
    const double C69912 =
        ((((2 * C69514) * cnst3) - ((C70058 * C88836) * cnst3)) + C89445) -
        (cnst27003 * cnst3);
    const double C34049 = t[1511];
    const double C28362 =
        ((cnst26976 - ((C34032 * C88835) * cnst3)) - ((C69912 * p) * cnst3)) +
        (zAB * C34049);
    const double cnst27032 =
        (((cnst26084 - (0.125 * C177)) - (0.125 * C198)) + (0.25 * C219)) +
        (0.25 * C303);
    const double cnst27036 =
        (((cnst27032 + (0.25 * C324)) - (0.5 * C345)) - (0.125 * C807)) -
        (0.125 * C828);
    const double cnst27040 =
        (((cnst27036 + (0.25 * C849)) - (0.125 * C933)) - (0.125 * C954)) +
        (0.25 * C975);
    const double cnst27044 =
        (((cnst27040 + (0.25 * C1059)) + (0.25 * C1080)) - (0.5 * C1101)) +
        (0.25 * C1563);
    const double cnst27048 =
        (((cnst27044 + (0.25 * C1584)) - (0.5 * C1605)) + (0.25 * C1689)) +
        (0.25 * C1710);
    gy[187] += (((cnst27048 - (0.5 * C1731)) - (0.5 * C1815)) - (0.5 * C1836)) +
               (((C28362 + (zAB * C28363)) - C6965) + (yCD * C22890));
    const double cnst27067 =
        (((C86904 * de) * cnst3) - ((C81879 * C88836) * cnst3)) +
        (2.5 * cnst18084);
    const double cnst27076 =
        (((C88345 * de) * cnst3) - ((C86878 * C88836) * cnst3)) +
        ((3 * C86730) * cnst3);
    const double C101430 = t[806];
    const double C88351 = ((C101334 - ((C86878 * C88407) * cnst4)) -
                           ((C99069 * C101134) * cnst50)) +
                          ((3 * C101430) * cnst4);
    const double C81937 = (cnst27067 + C90089) -
                          (((cnst27076 - ((C88351 * p) * cnst3)) * p) * cnst3);
    const double C49856 =
        (((cnst26976 - ((C49824 * C88836) * cnst3)) + (4 * C89955)) +
         cnst18084) -
        ((C81937 * p) * cnst3);
    const double C1866 =
        (((C49856 + (zAB * C49857)) + (zAB * C44164)) - C6965) + (zCD * C38682);
    const double cnst27118 =
        (((cnst26127 - (0.125 * C186)) - (0.125 * C207)) + (0.25 * C228)) +
        (0.25 * C312);
    const double cnst27122 =
        (((cnst27118 + (0.25 * C333)) - (0.5 * C354)) - (0.125 * C816)) -
        (0.125 * C837);
    const double cnst27126 =
        (((cnst27122 + (0.25 * C858)) - (0.125 * C942)) - (0.125 * C963)) +
        (0.25 * C984);
    const double cnst27130 =
        (((cnst27126 + (0.25 * C1068)) + (0.25 * C1089)) - (0.5 * C1110)) +
        (0.25 * C1572);
    const double cnst27134 =
        (((cnst27130 + (0.25 * C1593)) - (0.5 * C1614)) + (0.25 * C1698)) +
        (0.25 * C1719);
    gz[188] +=
        (((cnst27134 - (0.5 * C1740)) - (0.5 * C1824)) - (0.5 * C1845)) + C1866;
    const double C101171 = t[2726];
    const double C101457 = t[887];
    const double C62894 =
        (5 * C101457) - (((C62747 * C88407) * cnst4) + (C101028 * C101171));
    const double C88640 = t[858];
    const double cnst27156 = (((5 * C88640) - ((C62747 * C88836) * cnst3)) -
                              ((C62894 * p) * cnst3)) *
                             p;
    const double C88664 = t[860];
    const double C18240 =
        (((4 * C88664) - ((C57778 * C88836) * cnst3)) + C88640) -
        (cnst27156 * cnst3);
    const double C101470 = t[950];
    const double C91955 = (5 * C101470) - (((C91451 * C88407) * cnst4) +
                                           ((C92788 * C101134) * cnst50));
    const double cnst27184 = ((C101334 - ((C62894 * C88397) * cnst4)) -
                              ((C91955 * C101128) * cnst50)) *
                             p;
    const double cnst2899 = t[879];
    const double cnst27186 = (((2.5 * cnst2899) - ((C62983 * C88836) * cnst3)) -
                              (cnst27184 * cnst3)) *
                             p;
    const double C88794 = t[2834];
    const double cnst2900 = t[882];
    const double C57748 =
        (((4 * cnst2900) - ((C57930 * C88836) * cnst3)) + C88794) -
        (cnst27186 * cnst3);
    const double C18225 = t[2732];
    const double C12552 =
        ((cnst26976 - ((C18240 * C88834) * cnst3)) - ((C57748 * p) * cnst3)) +
        (zAB * C18225);
    const double C1848 = ((C12552 + (zAB * C12553)) - C6965) +
                         (xCD * ((C18240 + (zAB * C18241)) + (zAB * C12562)));
    const double cnst27215 =
        (((cnst26193 - (0.125 * C168)) - (0.125 * C189)) + (0.25 * C210)) +
        (0.25 * C294);
    const double cnst27219 =
        (((cnst27215 + (0.25 * C315)) - (0.5 * C336)) - (0.125 * C798)) -
        (0.125 * C819);
    t[0] = C945;
    t[1] = C924;
    t[2] = C1701;
    t[3] = C1680;
    t[4] = C1575;
    t[5] = C1554;
    t[6] = C1071;
    t[7] = C1050;
    t[8] = C966;
    t[9] = C840;
    t[10] = C1827;
    t[11] = C1806;
    t[12] = C1722;
    t[13] = C1596;
    t[14] = C1092;
    t[15] = C1848;
    t[16] = cnst27219;
}
