/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2211_3_2(const double ae,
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
    const double C43581 = t[9];
    const double C43632 = t[1096];
    const double cnst9 = t[8];
    const double C50700 = (C43632 * C43581) * cnst9;
    const double C27794 = t[1095];
    const double C42823 = t[17];
    const double C50604 = t[19];
    const double cnst1 = t[5];
    const double C27985 = -(((C27794 * C42823) * cnst1) + (C50604 * C50700));
    const double C28000 = t[558];
    const double C42843 = t[279];
    const double C43005 = t[40];
    const double cnst5 = t[6];
    const double cnst5293 = t[1094];
    const double p = t[4];
    const double C8336 =
        ((3 * C42843) - ((cnst5293 + (C28000 * C43005)) * cnst5)) -
        ((C27985 * p) * cnst5);
    const double cnst5291 = t[1093];
    const double C8041 = cnst5291 - ((C8336 * p) * cnst5);
    const double C32326 = t[1007];
    const double cnst5329 = C32326 * de;
    const double C45527 = t[201];
    const double C50596 = t[13];
    const double cnst32 = t[14];
    const double C50839 = (C45527 * C50596) * cnst32;
    const double C42818 = t[15];
    const double C44751 = t[310];
    const double C44803 = t[529];
    const double C45531 = t[538];
    const double C50676 = t[26];
    const double cnst3238 = t[528];
    const double cnst78 = t[22];
    const double C45132 =
        ((C50839 - ((C44803 * C42818) * cnst1)) - ((C45531 * C50676) * cnst9)) +
        ((3 * (C44751 - cnst3238)) * cnst78);
    const double C42834 = t[24];
    const double C50683 = t[63];
    const double C44413 =
        -(((C43632 * C42834) * cnst1) + ((C45132 * C50683) * cnst9));
    const double C50606 = t[25];
    const double C28116 = -(((C27794 * C42834) * cnst1) + (C50606 * C50700));
    const double C50682 = t[45];
    const double cnst5357 =
        ((-(((C28116 * C42823) * cnst1) + ((C44413 * C50682) * cnst9))) * p) *
        cnst5;
    const double C28852 = t[534];
    const double C42881 = t[311];
    const double cnst5358 =
        (((3 * C42881) - ((cnst5329 + (C28852 * C43005)) * cnst5)) - cnst5357) *
        p;
    const double C29012 = t[1009];
    const double C8480 = t[535];
    const double cnst3343 = t[545];
    const double C8472 =
        ((cnst3343 - (((C29012 * de) + (C8480 * C43005)) * cnst5)) + C42881) -
        (cnst5358 * cnst5);
    const double zAB = t[2];
    const double C5619 = C8472 + (zAB * C8041);
    const double C4096 = t[1011];
    const double C4100 = t[959];
    const double C6763 = t[562];
    const double xAB = t[12];
    const double xCD = t[10];
    gx[27] += 3 * (((C5619 + (xAB * C6763)) + C4096) + (xCD * C4100));
    const double C10029 = t[536];
    const double C10171 = t[524];
    const double yAB = t[1];
    const double C7114 = C10029 + (yAB * C10171);
    const double C10186 = t[334];
    const double C28491 = t[846];
    const double C42862 = t[235];
    const double C8201 = t[523];
    const double cnst5370 =
        ((C10186 * cnst5) - (((C28491 * de) + (C8201 * C43005)) * cnst5)) +
        C42862;
    const double C28895 = t[844];
    const double cnst5372 = C28895 * de;
    const double C28131 = t[521];
    const double C8408 =
        ((3 * C42862) - ((cnst5372 + (C28131 * C43005)) * cnst5)) -
        ((C28116 * p) * cnst5);
    const double C8185 = cnst5370 - ((C8408 * p) * cnst5);
    const double C4501 = t[1016];
    const double C4505 = t[965];
    gx[135] += 3 * ((((C8472 + (yAB * C8185)) + (xAB * C7114)) + C4501) +
                    (xCD * C4505));
    const double C8200 = t[531];
    const double C5403 = C8200 + (zAB * C8201);
    const double C7202 = t[337];
    const double C4586 = C5403 + (xAB * C7202);
    const double C9208 = t[336];
    const double cnst5387 = C9208 * cnst5;
    const double C32165 = t[848];
    const double cnst5394 = C32165 * de;
    const double C50897 = (C27794 - C50700) * cnst78;
    const double C42980 =
        (C50897 - (((C28116 * C42834) * cnst1) + ((C44413 * C50683) * cnst9))) *
        p;
    const double C28511 = t[530];
    const double C43058 = t[788];
    const double cnst5404 =
        ((C43058 - ((cnst5394 + (C28511 * C43005)) * cnst5)) -
         (C42980 * cnst5)) *
        p;
    const double C28474 = t[850];
    const double C42861 = t[237];
    const double C8184 =
        ((cnst5387 - (((C28474 * de) + (C8200 * C43005)) * cnst5)) + C42861) -
        (cnst5404 * cnst5);
    const double C5394 = C8184 + (zAB * C8185);
    const double C4582 = t[852];
    const double C7194 = t[533];
    gx[162] += 3 * (((C5394 + (xAB * C7194)) + C4582) + (xCD * C4586));
    const double C8560 = t[402];
    const double C9853 = t[399];
    const double C6698 = C8560 + (yAB * C9853);
    const double C8056 = t[566];
    const double C8057 = t[560];
    const double C5322 = C8056 + (yAB * C8057);
    const double C4019 = C5322 + (xAB * C6698);
    const double C8544 = t[567];
    const double C9838 = t[561];
    const double C6690 = C8544 + (yAB * C9838);
    const double cnst5414 = C8560 * cnst5;
    const double C32075 = t[935];
    const double cnst5421 = C32075 * de;
    const double cnst5431 =
        (-(((C43632 * C42823) * cnst1) + ((C45132 * C50682) * cnst9))) * C50682;
    const double C43052 =
        ((C50897 - (((C27985 * C42823) * cnst1) + (cnst5431 * cnst9))) * p) *
        cnst5;
    const double C28238 = t[565];
    const double C43054 = t[795];
    const double cnst5437 =
        (((C43054 - ((cnst5421 + (C28238 * C43005)) * cnst5)) - C43052) * p) *
        cnst5;
    const double C28201 = t[937];
    const double C42842 = t[280];
    const double C8040 =
        ((cnst5414 - (((C28201 * de) + (C8056 * C43005)) * cnst5)) + C42842) -
        cnst5437;
    const double C5313 = C8040 + (yAB * C8041);
    const double C4015 = t[939];
    gx[0] += 3 * (((C5313 + (xAB * C6690)) + C4015) + (xCD * C4019));
    const double C29972 = t[416];
    const double cnst5447 = C29972 * de;
    const double C34342 = t[591];
    const double C50746 = t[592];
    const double C50799 = t[29];
    const double cnst4256 = t[777];
    const double C34473 =
        ((C50799 - ((C34342 * C42823) * cnst1)) - (C50604 * C50746)) +
        (3 * cnst4256);
    const double C46166 = t[587];
    const double C50759 = t[590];
    const double C50824 = t[76];
    const double cnst4956 = t[1026];
    const double C46416 =
        ((C50824 - ((C46166 * C42823) * cnst1)) - (C50604 * C50759)) +
        (3 * cnst4956);
    const double C50752 = (C46416 * C43581) * cnst9;
    const double C50599 = t[7];
    const double C34503 = -(((C34473 * C42818) * cnst1) + (C50599 * C50752));
    const double C34326 = t[882];
    const double C43006 = t[18];
    const double C43137 = t[438];
    const double C17459 =
        ((3 * C43137) - ((cnst5447 + (C34326 * C43006)) * cnst5)) -
        ((C34503 * p) * cnst5);
    const double C17059 = t[884];
    const double C18349 = t[880];
    const double cnst2702 = t[419];
    const double C17075 =
        (((C18349 * cnst5) - ((cnst2702 + (C17059 * C43006)) * cnst5)) +
         C43137) -
        ((C17459 * p) * cnst5);
    const double C32619 = t[422];
    const double cnst5477 = C32619 * de;
    const double C47176 = t[440];
    const double C47229 = t[589];
    const double C47877 = t[598];
    const double C50840 = t[393];
    const double cnst3542 = t[588];
    const double C47541 =
        ((C50840 - ((C47229 * C42823) * cnst1)) - ((C47877 * C50682) * cnst9)) +
        ((3 * (C47176 - cnst3542)) * cnst78);
    const double C46937 =
        -(((C46416 * C42834) * cnst1) + ((C47541 * C50683) * cnst9));
    const double C34677 = -(((C34473 * C42834) * cnst1) + (C50606 * C50752));
    const double cnst5505 =
        ((-(((C34677 * C42818) * cnst1) + ((C46937 * C50676) * cnst9))) * p) *
        cnst5;
    const double C35099 = t[594];
    const double C43177 = t[441];
    const double C43178 =
        (((3 * C43177) - ((cnst5477 + (C35099 * C43006)) * cnst5)) - cnst5505) *
        p;
    const double C17531 = t[595];
    const double C43134 = t[583];
    const double cnst2721 = t[424];
    const double C17539 =
        ((C43134 - ((cnst2721 + (C17531 * C43006)) * cnst5)) + C43177) -
        (C43178 * cnst5);
    const double C14497 = C17539 + (zAB * C17075);
    const double C12697 = t[886];
    const double C15259 = t[1056];
    const double C4206 = t[1033];
    const double yCD = t[11];
    gy[13] += 3 * (((C14497 + (yAB * C15259)) + C4206) + (yCD * C12697));
    const double C17348 = t[606];
    const double C19069 = t[467];
    const double C29763 = t[433];
    const double C43160 = t[128];
    const double cnst5516 =
        ((C19069 * cnst5) - (((C29763 * de) + (C17348 * C43006)) * cnst5)) +
        C43160;
    const double C30237 = t[421];
    const double cnst5518 = C30237 * de;
    const double C34692 = t[593];
    const double C17603 =
        ((3 * C43160) - ((cnst5518 + (C34692 * C43006)) * cnst5)) -
        ((C34677 * p) * cnst5);
    const double C17364 = cnst5516 - ((C17603 * p) * cnst5);
    const double C19084 = t[607];
    const double C16042 = C17364 + (yAB * C19084);
    const double C18555 = t[596];
    const double C15609 = C17539 + (yAB * C18555);
    const double C13477 = t[898];
    const double C5016 = t[1035];
    gy[49] += 3 * (((C15609 + (xAB * C16042)) + C5016) + (yCD * C13477));
    const double C17347 = t[609];
    const double C14340 = C17347 + (zAB * C17348);
    const double C16109 = t[469];
    const double C13633 = C14340 + (yAB * C16109);
    const double C17847 = t[468];
    const double cnst5534 = C17847 * cnst5;
    const double C37489 = t[805];
    const double cnst5541 = C37489 * de;
    const double C50926 = (C34473 - C50752) * cnst78;
    const double C43247 =
        (C50926 - (((C34677 * C42834) * cnst1) + ((C46937 * C50683) * cnst9))) *
        p;
    const double C34854 = t[600];
    const double C43316 = t[831];
    const double cnst5551 =
        ((C43316 - ((cnst5541 + (C34854 * C43006)) * cnst5)) -
         (C43247 * cnst5)) *
        p;
    const double C29747 = t[807];
    const double C43159 = t[130];
    const double C17363 =
        ((cnst5534 - (((C29747 * de) + (C17347 * C43006)) * cnst5)) + C43159) -
        (cnst5551 * cnst5);
    const double C14349 = C17363 + (zAB * C17364);
    const double C16117 = t[611];
    const double C5178 = t[809];
    gy[58] += 3 * (((C14349 + (yAB * C16117)) + C5178) + (yCD * C13633));
    const double C15173 = C17059 + (yAB * C18349);
    const double C16555 = t[1061];
    const double C16556 = t[1025];
    const double C13800 = C16555 + (yAB * C16556);
    const double C12541 = C13800 + (xAB * C15173);
    const double C43794 = t[388];
    const double C53981 = t[195];
    const double C54022 = t[804];
    const double cnst65 = t[20];
    const double C32561 =
        C54022 - (((C29972 * C42818) * cnst1) + ((C43794 * C53981) * cnst65));
    const double C53082 = (C32561 * p) * cnst5;
    const double C28233 = t[483];
    const double cnst4694 = t[931];
    const double C28266 = (cnst4694 - ((C28233 * C43006) * cnst5)) - C53082;
    const double C28282 = t[1049];
    const double C50998 = C28266 + (yAB * C28282);
    const double C51348 = t[853];
    const double C4044 = C50998 + (xAB * C51348);
    const double C18364 = t[1055];
    const double C15181 = C17075 + (yAB * C18364);
    const double cnst5571 = C16556 * cnst5;
    const double cnst5578 = C32561 * de;
    const double cnst5588 =
        (-(((C46416 * C42818) * cnst1) + ((C47541 * C50676) * cnst9))) * C50676;
    const double C43304 =
        ((C50926 - (((C34503 * C42818) * cnst1) + (cnst5588 * cnst9))) * p) *
        cnst5;
    const double C33416 = t[1060];
    const double C43302 = t[855];
    const double C43267 =
        (((C43302 - ((cnst5578 + (C33416 * C43006)) * cnst5)) - C43304) * p) *
        cnst5;
    const double C43093 = t[778];
    const double C16571 =
        ((cnst5571 - (((C28266 * de) + (C16555 * C43006)) * cnst5)) + C43093) -
        C43267;
    const double C16572 = t[1062];
    const double C13809 = C16571 + (yAB * C16572);
    gy[4] += 3 * (((C13809 + (xAB * C15181)) + C4044) + (yCD * C12541));
    const double C31169 = t[349];
    const double cnst5602 = C31169 * de;
    const double C40567 = t[811];
    const double C50771 = t[813];
    const double C50803 = t[138];
    const double C50939 = t[498];
    const double C40738 =
        ((C50803 - ((C40567 * C42834) * cnst1)) - (C50606 * C50771)) +
        (3 * C50939);
    const double C48608 = t[812];
    const double C50780 = t[820];
    const double C50828 = t[140];
    const double C50945 = t[499];
    const double C48981 =
        ((C50828 - ((C48608 * C42834) * cnst1)) - (C50606 * C50780)) +
        (3 * C50945);
    const double C50774 = (C48981 * C43581) * cnst9;
    const double C40768 = -(((C40738 * C42818) * cnst1) + (C50599 * C50774));
    const double C40551 = t[814];
    const double C43010 = t[43];
    const double C43428 = t[461];
    const double C26645 =
        ((3 * C43428) - ((cnst5602 + (C40551 * C43010)) * cnst5)) -
        ((C40768 * p) * cnst5);
    const double C26206 = t[816];
    const double C27178 = t[810];
    const double cnst2444 = t[352];
    const double C26222 =
        (((C27178 * cnst5) - ((cnst2444 + (C26206 * C43010)) * cnst5)) +
         C43428) -
        ((C26645 * p) * cnst5);
    const double C27193 = t[1088];
    const double C24160 = C26222 + (zAB * C27193);
    const double C32822 = t[361];
    const double cnst5633 = C32822 * de;
    const double C49674 = t[819];
    const double C50265 = t[1072];
    const double C50842 = t[313];
    const double cnst3102 = t[504];
    const double C49918 =
        ((C50842 - ((C49674 * C42834) * cnst1)) - ((C50265 * C50683) * cnst9)) +
        (3 * cnst3102);
    const double C49355 =
        -(((C48981 * C42823) * cnst1) + ((C49918 * C50682) * cnst9));
    const double C40855 = -(((C40738 * C42823) * cnst1) + (C50604 * C50774));
    const double cnst5659 =
        ((-(((C40855 * C42818) * cnst1) + ((C49355 * C50676) * cnst9))) * p) *
        cnst5;
    const double C41099 = t[822];
    const double C43450 = t[494];
    const double C43452 =
        (((3 * C43450) - ((cnst5633 + (C41099 * C43010)) * cnst5)) - cnst5659) *
        p;
    const double C26573 = t[823];
    const double C43383 = t[496];
    const double cnst2482 = t[364];
    const double C26581 =
        ((C43383 - ((cnst2482 + (C26573 * C43010)) * cnst5)) + C43450) -
        (C43452 * cnst5);
    const double C27051 = t[1069];
    const double C23736 = C26581 + (zAB * C27051);
    const double C21642 = t[825];
    const double C4719 = t[1018];
    const double zCD = t[0];
    gz[152] += 3 * (((C23736 + (yAB * C24160)) + C4719) + (zCD * C21642));
    const double C31302 = t[360];
    const double cnst5670 = C31302 * de;
    const double C40709 = t[818];
    const double C43441 = t[376];
    const double C26717 =
        ((3 * C43441) - ((cnst5670 + (C40709 * C43010)) * cnst5)) -
        ((C40855 * p) * cnst5);
    const double C26343 = t[828];
    const double C27565 = t[826];
    const double cnst2904 = t[473];
    const double C26358 =
        (((C27565 * cnst5) - ((cnst2904 + (C26343 * C43010)) * cnst5)) +
         C43441) -
        ((C26717 * p) * cnst5);
    const double C27580 = t[1077];
    const double C24592 = C26358 + (zAB * C27580);
    const double C22032 = t[830];
    const double C5124 = t[1019];
    gz[80] += 3 * (((C23736 + (xAB * C24592)) + C5124) + (zCD * C22032));
    const double C25846 = t[1079];
    const double C25847 = t[1038];
    const double C22818 = C25846 + (zAB * C25847);
    const double C24584 = t[829];
    const double C22110 = C22818 + (yAB * C24584);
    const double C30798 = t[347];
    const double C53989 = t[348];
    const double C54023 = (C30798 - C53989) * cnst78;
    const double C44334 = t[302];
    const double C53984 = t[46];
    const double C37805 =
        C54023 - (((C31302 * C42823) * cnst1) + ((C44334 * C53984) * cnst65));
    const double C53093 = (C37805 * p) * cnst5;
    const double C29716 = t[580];
    const double cnst2739 = t[431];
    const double C29778 = (cnst2739 - ((C29716 * C43010) * cnst5)) - C53093;
    const double C29794 = t[899];
    const double C51143 = C29778 + (zAB * C29794);
    const double C51588 = t[374];
    const double C5205 = C51143 + (yAB * C51588);
    const double cnst5694 = C25847 * cnst5;
    const double cnst5701 = C37805 * de;
    const double C50943 = (C40738 - C50774) * cnst78;
    const double C43502 =
        (C50943 - (((C40855 * C42823) * cnst1) + ((C49355 * C50682) * cnst9))) *
        p;
    const double C39910 = t[1075];
    const double C43564 = t[924];
    const double C43419 = ((C43564 - ((cnst5701 + (C39910 * C43010)) * cnst5)) -
                           (C43502 * cnst5)) *
                          p;
    const double C43407 = t[669];
    const double C25862 =
        ((cnst5694 - (((C29778 * de) + (C25846 * C43010)) * cnst5)) + C43407) -
        (C43419 * cnst5);
    const double C25863 = t[1080];
    const double C22827 = C25862 + (zAB * C25863);
    gz[62] += 3 * (((C22827 + (yAB * C24592)) + C5205) + (zCD * C22110));
    const double C25198 = t[1091];
    const double C25199 = t[1013];
    const double C22359 = C25198 + (zAB * C25199);
    const double C24152 = t[817];
    const double C21564 = C22359 + (xAB * C24152);
    const double C43911 = t[317];
    const double C32779 =
        C54023 - (((C31169 * C42818) * cnst1) + ((C43911 * C53981) * cnst65));
    const double C53086 = (C32779 * p) * cnst5;
    const double C28506 = t[511];
    const double cnst4473 = t[841];
    const double C28570 = (cnst4473 - ((C28506 * C43010) * cnst5)) - C53086;
    const double C28586 = t[968];
    const double C51026 = C28570 + (zAB * C28586);
    const double C51480 = t[460];
    const double C4638 = C51026 + (xAB * C51480);
    const double cnst5727 = C25199 * cnst5;
    const double cnst5734 = C32779 * de;
    const double cnst5744 =
        (-(((C48981 * C42818) * cnst1) + ((C49918 * C50676) * cnst9))) * C50676;
    const double C43557 =
        ((C50943 - (((C40768 * C42818) * cnst1) + (cnst5744 * cnst9))) * p) *
        cnst5;
    const double C38736 = t[1085];
    const double C43554 = t[998];
    const double C43527 =
        (((C43554 - ((cnst5734 + (C38736 * C43010)) * cnst5)) - C43557) * p) *
        cnst5;
    const double C43360 = t[725];
    const double C25214 =
        ((cnst5727 - (((C28570 * de) + (C25198 * C43010)) * cnst5)) + C43360) -
        C43527;
    const double C25215 = t[1092];
    const double C22368 = C25214 + (zAB * C25215);
    gz[170] += 3 * (((C22368 + (xAB * C24160)) + C4638) + (zCD * C21564));
    const double C4663 = t[518];
    const double C4738 = t[629];
    gz[150] += 3 * ((C4738 - C4663) + (xCD * C21642));
    const double C5068 = t[544];
    const double C5143 = t[639];
    gz[78] += 3 * ((C5143 - C5068) + (xCD * C22032));
    const double C5149 = t[1022];
    const double C5224 = t[650];
    gz[60] += 3 * ((C5224 - C5149) + (xCD * C22110));
    const double C21174 = t[1037];
    const double C4177 = t[556];
    const double C4252 = t[655];
    gz[15] += 3 * ((C4252 - C4177) + (xCD * C21174));
    const double C21954 = t[1041];
    const double C4987 = t[572];
    const double C5062 = t[658];
    gz[51] += 3 * ((C5062 - C4987) + (xCD * C21954));
    const double C22056 = t[672];
    const double C5153 = t[803];
    gx[56] += 3 * ((C22056 - C5205) + (zCD * C5153));
    const double C8032 = t[986];
    const double C8313 = t[332];
    const double C5467 = C8313 + (zAB * C8032);
    const double C5683 = t[322];
    const double C2794 = C5683 + (yAB * C5467);
    const double C2778 = t[951];
    const double C413 = C2794 + (zCD * C2778);
    const double cnst5759 = 1.5 * C413;
    const double C8680 = t[978];
    const double C8961 = t[644];
    const double C5926 = C8961 + (zAB * C8680);
    const double C29643 = t[34];
    const double cnst0 = t[3];
    const double C42928 = C29643 * cnst0;
    const double C25607 = t[941];
    const double cnst5764 = C25607 * cnst0;
    const double C26030 = t[92];
    const double C43044 = t[674];
    const double C9184 =
        ((cnst5764 - ((C26030 * C43010) * cnst5)) + C42928) - C43044;
    const double C8817 = t[979];
    const double C3280 = (C9184 + (zAB * C8817)) + (yAB * C5926);
    const double C20185 = t[942];
    const double C791 = C3280 + (zCD * C20185);
    const double cnst5769 = 1.5 * C791;
    gx[197] += cnst5759 - cnst5769;
    gz[191] += cnst5759 - cnst5769;
    const double C10149 = t[308];
    const double C10678 = t[632];
    const double C8536 = t[321];
    const double C4819 =
        (C8536 + (xAB * C10149)) + (xAB * (C10149 + (xAB * C10678)));
    const double C4803 = t[973];
    const double C1988 = C4819 + (zCD * C4803);
    const double cnst5774 = 1.5 * C1988;
    const double C7618 = t[656];
    const double C4900 = (C9184 + (yAB * C8961)) + (yAB * C7618);
    const double C21745 = t[970];
    const double C2051 = C4900 + (zCD * C21745);
    const double cnst5778 = 1.5 * C2051;
    gx[89] += cnst5774 - cnst5778;
    gz[83] += cnst5774 - cnst5778;
    const double C7964 = t[384];
    const double C8249 = t[212];
    const double C5431 = C8249 + (zAB * C7964);
    const double C5651 = t[186];
    const double C2751 = C5651 + (yAB * C5431);
    const double C42822 = t[985];
    const double C43009 = t[409];
    const double C7981 = (C42822 - ((C7964 * C43006) * cnst5)) - C43009;
    const double C8265 = t[236];
    const double C5440 = C8265 + (zAB * C7981);
    const double C5659 = t[397];
    const double C2759 = C5659 + (yAB * C5440);
    const double C385 = C2759 + (yCD * C2751);
    const double cnst5787 = 1.5 * C385;
    const double C17019 = t[412];
    const double C17300 = t[82];
    const double C14314 = C17300 + (zAB * C17019);
    const double C29417 = t[681];
    const double C42899 = C29417 * cnst0;
    const double C29285 = t[30];
    const double C42887 = t[88];
    const double C50600 = t[21];
    const double C17156 =
        ((3 * C42887) - ((C29285 * C43006) * cnst5)) - (C50600 * C42899);
    const double C17579 = t[693];
    const double C11734 = (C17579 + (zAB * C17156)) + (yAB * C14314);
    const double cnst5802 = C17156 * cnst0;
    const double C36418 = t[408];
    const double C8632 =
        (((C36418 * cnst5) - ((C17019 * C43006) * cnst5)) + C42887) -
        (C50600 * cnst5802);
    const double C8913 = t[694];
    const double C5899 = C8913 + (zAB * C8632);
    const double C50706 = t[680];
    const double C50892 = t[67];
    const double C29541 =
        (4 * C50892) - (((C29417 * C42823) * cnst1) + (C50604 * C50706));
    const double C42900 = t[90];
    const double C17155 =
        ((4 * C42900) - ((C29417 * C43006) * cnst5)) - ((C29541 * p) * cnst5);
    const double cnst2687 = t[413];
    const double C8769 =
        (((3 * cnst2687) - ((C17156 * C43006) * cnst5)) + C42900) -
        ((C17155 * p) * cnst5);
    const double C44053 = t[679];
    const double C45202 = t[687];
    const double C50904 = t[62];
    const double C44570 = (4 * C50904) - (((C44053 * C42823) * cnst1) +
                                          ((C45202 * C50682) * cnst9));
    const double C42995 =
        (-(((C29541 * C42834) * cnst1) + ((C44570 * C50683) * cnst9))) * p;
    const double C29628 = t[688];
    const double cnst910 = t[91];
    const double cnst5847 =
        ((((2 * cnst910) - ((C29628 * C43006) * cnst5)) - (C42995 * cnst5)) *
         p) *
        cnst5;
    const double cnst1032 = t[116];
    const double C9160 =
        (((3 * cnst1032) - ((C17579 * C43006) * cnst5)) + C42928) - cnst5847;
    const double C3245 = (C9160 + (zAB * C8769)) + (yAB * C5899);
    const double C763 = C3245 + (yCD * C11734);
    const double cnst5848 = 1.5 * C763;
    gx[193] += cnst5787 - cnst5848;
    gy[190] += cnst5787 - cnst5848;
    const double C18495 = t[27];
    const double C19024 = t[81];
    const double C8504 = t[185];
    const double C4776 =
        (C8504 + (xAB * C18495)) + (xAB * (C18495 + (xAB * C19024)));
    const double C10104 = t[111];
    const double C10633 = t[117];
    const double C8512 = t[396];
    const double C4784 =
        (C8512 + (xAB * C10104)) + (xAB * (C10104 + (xAB * C10633)));
    const double C1960 = C4784 + (yCD * C4776);
    const double cnst5856 = 1.5 * C1960;
    const double C16006 = t[83];
    const double C13294 = (C17579 + (yAB * C17300)) + (yAB * C16006);
    const double C7591 = t[695];
    const double C4865 = (C9160 + (yAB * C8913)) + (yAB * C7591);
    const double C2023 = C4865 + (yCD * C13294);
    const double cnst5862 = 1.5 * C2023;
    gx[85] += cnst5856 - cnst5862;
    gy[82] += cnst5856 - cnst5862;
    const double C4217 = t[691];
    gy[12] += 3 * ((C4217 - C4177) + (xCD * C12697));
    const double C5027 = t[697];
    gy[48] += 3 * ((C5027 - C4987) + (xCD * C13477));
    const double C24858 = t[863];
    const double cnst5870 = C24858 * cnst0;
    const double C24866 = t[704];
    const double C37987 = t[146];
    const double C7998 =
        ((C37987 * cnst5) - ((C24866 * C43005) * cnst5)) - (C50600 * cnst5870);
    const double C8281 = t[221];
    const double C5449 = C8281 + (zAB * C7998);
    const double C5667 = t[205];
    const double C2768 = C5667 + (yAB * C5449);
    const double C392 = C2768 + (zCD * C2751);
    const double C25470 = t[267];
    const double C41386 = t[263];
    const double C17051 =
        ((C41386 * cnst5) - ((C25470 * C43006) * cnst5)) - (C50600 * cnst5764);
    const double C17332 = t[93];
    const double C14332 = C17332 + (zAB * C17051);
    const double C42904 = t[692];
    const double C25606 = -(((C29417 * C43010) + C42904) * cnst5);
    const double cnst1934 = t[268];
    const double C17188 =
        ((3 * cnst1934) - ((C25607 * C43006) * cnst5)) - ((C25606 * p) * cnst5);
    const double C43065 = t[699];
    const double C43041 =
        (((C42899 - ((C29628 * C43010) * cnst5)) - C43065) * p) * cnst5;
    const double cnst1943 = t[271];
    const double C17595 =
        ((3 * cnst1943) - ((C26030 * C43006) * cnst5)) - C43041;
    const double C11752 = (C17595 + (zAB * C17188)) + (yAB * C14332);
    const double C751 = C11752 + (zCD * C11734);
    const double res27 = (1.5 * C392) - (1.5 * C751);
    gx[194] += res27;
    gy[191] += res27;
    const double C406 = C2768 + (yCD * C2778);
    const double C746 = C11752 + (yCD * C20185);
    const double res28 = (1.5 * C406) - (1.5 * C746);
    gx[196] += res28;
    gz[190] += res28;
    const double C22333 = t[862];
    const double C22553 = t[206];
    const double C19744 = C22553 + (yAB * C22333);
    const double C382 = C2768 + (xCD * C19744);
    const double C14368 = t[871];
    const double C17252 = t[874];
    const double C17627 = t[260];
    const double C11787 = (C17627 + (zAB * C17252)) + (yAB * C14368);
    const double C779 = C11752 + (xCD * C11787);
    const double res29 = (1.5 * C382) - (1.5 * C779);
    gz[192] += res29;
    gy[195] += res29;
    const double C26961 = t[47];
    const double C27490 = t[89];
    const double C8520 = t[204];
    const double C4793 =
        (C8520 + (xAB * C26961)) + (xAB * (C26961 + (xAB * C27490)));
    const double C1967 = C4793 + (zCD * C4776);
    const double C16024 = t[94];
    const double C13312 = (C17595 + (yAB * C17332)) + (yAB * C16024);
    const double C2011 = C13312 + (zCD * C13294);
    const double res30 = (1.5 * C1967) - (1.5 * C2011);
    gx[86] += res30;
    gy[83] += res30;
    const double C1981 = C4793 + (yCD * C4803);
    const double C2006 = C13312 + (yCD * C21745);
    const double res31 = (1.5 * C1981) - (1.5 * C2006);
    gx[88] += res31;
    gz[82] += res31;
    const double C25406 = t[196];
    const double C26991 = t[73];
    const double C27520 = t[97];
    const double C21694 =
        (C25406 + (xAB * C26991)) + (xAB * (C26991 + (xAB * C27520)));
    const double C1957 = C4793 + (xCD * C21694);
    const double C16060 = t[100];
    const double C17396 = t[99];
    const double C13347 = (C17627 + (yAB * C17396)) + (yAB * C16060);
    const double C2039 = C13312 + (xCD * C13347);
    const double res32 = (1.5 * C1957) - (1.5 * C2039);
    gz[84] += res32;
    gy[87] += res32;
    const double C5189 = t[702];
    gy[57] += 3 * ((C5189 - C5149) + (xCD * C13633));
    const double C13129 = t[712];
    const double C4611 = t[1045];
    gz[169] += 3 * ((C13129 - C4611) + (yCD * C21564));
    const double C17131 = t[912];
    const double C17412 = t[451];
    const double C14377 = C17412 + (zAB * C17131);
    const double C14521 = t[448];
    const double C11725 = C14521 + (xAB * C14377);
    const double C11709 = t[872];
    const double C730 = C11725 + (zCD * C11709);
    const double cnst5939 = 1.5 * C730;
    const double C16483 = t[904];
    const double C16764 = t[706];
    const double C13918 = C16764 + (zAB * C16483);
    const double C33224 = t[182];
    const double C43130 = C33224 * cnst0;
    const double C25334 = t[220];
    const double cnst4032 = t[714];
    const double C16915 =
        ((cnst5870 - ((C25334 * C43010) * cnst5)) + C43130) - cnst4032;
    const double C16475 = t[906];
    const double C11257 = (C16915 + (zAB * C16475)) + (xAB * C13918);
    const double C19666 = t[864];
    const double C352 = C11257 + (zCD * C19666);
    const double cnst5948 = 1.5 * C352;
    gy[215] += cnst5948 - cnst5939;
    gz[212] += cnst5948 - cnst5939;
    const double C15636 = t[453];
    const double C15637 = t[723];
    const double C12895 = C15636 + (yAB * C15637);
    const double C12879 = t[893];
    const double C1675 = C12895 + (zCD * C12879);
    const double cnst5951 = 1.5 * C1675;
    const double C18742 = t[147];
    const double C12817 =
        (C16915 + (xAB * C16764)) + (xAB * (C16764 + (xAB * C18742)));
    const double C21226 = t[890];
    const double C1612 = C12817 + (zCD * C21226);
    const double cnst5956 = 1.5 * C1612;
    gy[179] += cnst5956 - cnst5951;
    gz[176] += cnst5956 - cnst5951;
    const double C12661 = t[722];
    const double C21096 = t[1006];
    const double C4125 = t[1053];
    gz[34] += 3 * ((C12661 - C4125) + (yCD * C21096));
    const double C13051 = t[724];
    const double C21486 = t[1014];
    const double C4530 = t[1067];
    gz[142] += 3 * ((C13051 - C4530) + (yCD * C21486));
    const double C13087 = t[840];
    const double C21546 = t[728];
    gy[167] += 3 * ((C21546 - C4638) + (zCD * C13087));
    const double C43138 = t[911];
    const double cnst2538 = t[381];
    const double C17003 = (C43138 - ((C17019 * C43005) * cnst5)) - cnst2538;
    const double C17284 = t[129];
    const double C14305 = C17284 + (zAB * C17003);
    const double C43151 = t[913];
    const double cnst3903 = t[685];
    const double C17140 = (C43151 - ((C17156 * C43005) * cnst5)) - cnst3903;
    const double C43179 = t[605];
    const double cnst3942 = t[689];
    const double C17571 = (C43179 - ((C17579 * C43005) * cnst5)) - cnst3942;
    const double C11733 = (C17571 + (zAB * C17140)) + (yAB * C14305);
    const double C737 = C11733 + (xCD * C11734);
    const double cnst5973 = 1.5 * C737;
    const double C32899 = t[732];
    const double C43075 = C32899 * cnst0;
    const double C32915 = t[177];
    const double C43077 = t[215];
    const double C7956 =
        ((3 * C43077) - ((C32915 * C43005) * cnst5)) - (C50600 * C43075);
    const double C27923 = t[379];
    const double C16347 =
        (((C27923 * cnst5) - ((C7964 * C43005) * cnst5)) + C43077) -
        ((C7956 * p) * cnst5);
    const double C16636 = t[747];
    const double C13846 = C16636 + (zAB * C16347);
    const double C14070 = t[742];
    const double C11265 = C14070 + (yAB * C13846);
    const double C359 = C11265 + (xCD * C2751);
    const double cnst5989 = 1.5 * C359;
    gy[189] += cnst5989 - cnst5973;
    gx[192] += cnst5989 - cnst5973;
    const double C12591 = t[743];
    gx[28] += 3 * ((C12591 - C4125) + (yCD * C4100));
    const double C12981 = t[748];
    gx[136] += 3 * ((C12981 - C4530) + (yCD * C4505));
    const double C15997 = t[435];
    const double C13293 = (C17571 + (yAB * C17284)) + (yAB * C15997);
    const double C1997 = C13293 + (xCD * C13294);
    const double cnst5995 = 1.5 * C1997;
    const double C16923 = t[741];
    const double C18480 = t[230];
    const double C19009 = t[124];
    const double C13215 =
        (C16923 + (xAB * C18480)) + (xAB * (C18480 + (xAB * C19009)));
    const double C1934 = C13215 + (xCD * C4776);
    const double cnst6000 = 1.5 * C1934;
    gy[81] += cnst6000 - cnst5995;
    gx[84] += cnst6000 - cnst5995;
    const double C14465 = t[37];
    const double C11656 = C14465 + (xAB * C14314);
    const double C6046 = t[690];
    const double C3164 = C6046 + (xAB * C5899);
    const double C700 = C3164 + (yCD * C11656);
    const double cnst6004 = 1.5 * C700;
    const double C8432 = t[746];
    const double C2670 = (C8432 + (zAB * C7956)) + (xAB * C5431);
    const double C42821 = t[988];
    const double C43008 = t[736];
    const double C7973 = (C42821 - ((C7956 * C43006) * cnst5)) - C43008;
    const double C42879 = t[522];
    const double C43034 = t[740];
    const double C8440 = (C42879 - ((C8432 * C43006) * cnst5)) - C43034;
    const double C2678 = (C8440 + (zAB * C7973)) + (xAB * C5440);
    const double C322 = C2678 + (yCD * C2670);
    const double cnst6016 = 1.5 * C322;
    gx[211] += cnst6016 - cnst6004;
    gy[208] += cnst6016 - cnst6004;
    const double C15573 = t[84];
    const double C15574 = t[211];
    const double C12826 = C15573 + (yAB * C15574);
    const double C7158 = t[696];
    const double C7159 = t[398];
    const double C4379 = C7158 + (yAB * C7159);
    const double C1645 = C4379 + (yCD * C12826);
    const double cnst6020 = 1.5 * C1645;
    const double C10231 = t[101];
    const double C4290 =
        (C8432 + (xAB * C8249)) + (xAB * (C8249 + (xAB * C10231)));
    const double C10246 = t[107];
    const double C4298 =
        (C8440 + (xAB * C8265)) + (xAB * (C8265 + (xAB * C10246)));
    const double C1582 = C4298 + (yCD * C4290);
    const double cnst6028 = 1.5 * C1582;
    gx[175] += cnst6028 - cnst6020;
    gy[172] += cnst6028 - cnst6020;
    const double C14481 = t[68];
    const double C11674 = C14481 + (xAB * C14332);
    const double C688 = C11674 + (zCD * C11656);
    const double C43087 = t[745];
    const double C24857 = -(((C32899 * C43010) + C43087) * cnst5);
    const double cnst3981 = t[705];
    const double C7990 =
        ((3 * cnst3981) - ((C24858 * C43005) * cnst5)) - ((C24857 * p) * cnst5);
    const double C33209 = t[739];
    const double C43301 = t[750];
    const double cnst6052 =
        (((C43075 - ((C33209 * C43010) * cnst5)) - C43301) * p) * cnst5;
    const double cnst4230 = t[771];
    const double C8448 =
        ((3 * cnst4230) - ((C25334 * C43005) * cnst5)) - cnst6052;
    const double C2687 = (C8448 + (zAB * C7990)) + (xAB * C5449);
    const double C329 = C2687 + (zCD * C2670);
    const double res33 = (1.5 * C329) - (1.5 * C688);
    gy[209] += res33;
    gx[212] += res33;
    const double C716 = C11674 + (xCD * C11709);
    const double C319 = C2687 + (xCD * C19666);
    const double res34 = (1.5 * C319) - (1.5 * C716);
    gy[213] += res34;
    gz[210] += res34;
    const double C22765 = t[940];
    const double C22916 = t[71];
    const double C20107 = C22916 + (xAB * C22765);
    const double C683 = C11674 + (yCD * C20107);
    const double C5458 = t[950];
    const double C8007 = t[953];
    const double C8456 = t[300];
    const double C2697 = (C8456 + (zAB * C8007)) + (xAB * C5458);
    const double C343 = C2687 + (yCD * C2697);
    const double res35 = (1.5 * C343) - (1.5 * C683);
    gz[208] += res35;
    gx[214] += res35;
    const double C15591 = t[95];
    const double C24034 = t[217];
    const double C12844 = C15591 + (yAB * C24034);
    const double C1633 = C12844 + (zCD * C12826);
    const double C27103 = t[216];
    const double C4307 =
        (C8448 + (xAB * C8281)) + (xAB * (C8281 + (xAB * C27103)));
    const double C1589 = C4307 + (zCD * C4290);
    const double res36 = (1.5 * C1589) - (1.5 * C1633);
    gy[173] += res36;
    gx[176] += res36;
    const double C1661 = C12844 + (xCD * C12879);
    const double C1579 = C4307 + (xCD * C21226);
    const double res37 = (1.5 * C1579) - (1.5 * C1661);
    gy[177] += res37;
    gz[174] += res37;
    const double C24024 = t[96];
    const double C24025 = t[222];
    const double C21277 = C24024 + (yAB * C24025);
    const double C1628 = C12844 + (yCD * C21277);
    const double C27088 = t[44];
    const double C8297 = t[224];
    const double C4317 =
        (C8456 + (xAB * C8297)) + (xAB * (C8297 + (xAB * C27088)));
    const double C1603 = C4307 + (yCD * C4317);
    const double res38 = (1.5 * C1603) - (1.5 * C1628);
    gz[172] += res38;
    gx[178] += res38;
    const double C13059 = t[753];
    gx[163] += 3 * ((C13059 - C4611) + (yCD * C4586));
    const double C21000 = t[762];
    const double C4071 = t[493];
    gy[5] += 3 * ((C21000 - C4071) + (zCD * C12541));
    const double C39441 = t[243];
    const double C50773 = t[245];
    const double C50938 = t[56];
    const double C39558 =
        (4 * C50938) - (((C39441 * C42823) * cnst1) + (C50604 * C50773));
    const double C43399 = t[50];
    const double C17251 =
        ((4 * C43399) - ((C39441 * C43006) * cnst5)) - ((C39558 * p) * cnst5);
    const double C43141 = t[52];
    const double C25671 =
        (((3 * C43141) - ((C17252 * C43006) * cnst5)) + C43399) -
        ((C17251 * p) * cnst5);
    const double C25534 = t[876];
    const double C22720 = C25671 + (yAB * C25534);
    const double C39294 = t[53];
    const double C43421 = C39294 * cnst0;
    const double C48742 = t[244];
    const double C49861 = t[250];
    const double C50946 = t[764];
    const double C49247 = (4 * C50946) - (((C48742 * C42823) * cnst1) +
                                          ((C49861 * C50682) * cnst9));
    const double cnst6130 =
        ((-(((C39558 * C42818) * cnst1) + ((C49247 * C50676) * cnst9))) * p) *
        cnst5;
    const double C39471 = t[246];
    const double cnst581 = t[54];
    const double cnst6131 =
        ((((2 * cnst581) - ((C39471 * C43006) * cnst5)) - cnst6130) * p) *
        cnst5;
    const double C17483 = t[247];
    const double C25526 = t[248];
    const double cnst2781 = t[442];
    const double C22876 =
        ((((3 * cnst2781) - ((C17483 * C43006) * cnst5)) + C43421) - cnst6131) +
        (yAB * C25526);
    const double C20064 = C22876 + (xAB * C22720);
    const double C11631 = t[910];
    const double C641 = C20064 + (yCD * C11631);
    const double cnst6132 = 1.5 * C641;
    const double C24883 = t[865];
    const double C25023 = t[756];
    const double C22261 = C25023 + (yAB * C24883);
    const double C38061 = t[189];
    const double C43374 = C38061 * cnst0;
    const double C16835 = t[193];
    const double C43264 = t[766];
    const double C25270 =
        ((cnst5870 - ((C16835 * C43006) * cnst5)) + C43374) - C43264;
    const double C24875 = t[867];
    const double C19596 = (C25270 + (yAB * C24875)) + (xAB * C22261);
    const double C11163 = t[903];
    const double C263 = C19596 + (yCD * C11163);
    const double cnst6141 = 1.5 * C263;
    gz[184] += cnst6141 - cnst6132;
    gy[187] += cnst6141 - cnst6132;
    const double C23632 = t[755];
    const double C20844 = C22876 + (yAB * C23632);
    const double C12411 = t[921];
    const double C1271 = C20844 + (yCD * C12411);
    const double cnst6144 = 1.5 * C1271;
    const double C26815 = t[240];
    const double C20766 =
        (C25270 + (xAB * C25023)) + (xAB * (C25023 + (xAB * C26815)));
    const double C12333 = t[918];
    const double C1208 = C20766 + (yCD * C12333);
    const double cnst6149 = 1.5 * C1208;
    gz[40] += cnst6149 - cnst6144;
    gy[43] += cnst6149 - cnst6144;
    const double C44049 = t[253];
    const double C45198 = t[251];
    const double C54026 = t[64];
    const double C44566 = (4 * C54026) - (((C44049 * C42823) * cnst1) +
                                          ((C45198 * C53984) * cnst65));
    const double C50814 = (C44566 * C50596) * cnst32;
    const double C43494 =
        ((C50814 - ((C39558 * C42834) * cnst1)) - ((C49247 * C50683) * cnst9)) *
        p;
    const double C39645 = t[255];
    const double cnst1909 = t[258];
    const double C43157 =
        (((2 * cnst1909) - ((C39645 * C43006) * cnst5)) - (C43494 * cnst5)) * p;
    const double C43289 = C43157 * cnst5;
    const double C43427 = t[947];
    const double cnst1903 = t[256];
    const double C26062 =
        (((1.5 * cnst1903) - ((C17627 * C43006) * cnst5)) + C43427) - C43289;
    const double C22801 = t[877];
    const double C20220 = (C26062 + (zAB * C25671)) + (yAB * C22801);
    const double C767 = C20220 + (yCD * C11787);
    const double cnst6174 = 1.5 * C767;
    const double C22342 = t[866];
    const double C22561 = t[774];
    const double C19752 = C22561 + (yAB * C22342);
    const double C389 = C19752 + (yCD * C19744);
    const double cnst6177 = 1.5 * C389;
    gz[193] += cnst6177 - cnst6174;
    gy[196] += cnst6177 - cnst6174;
    const double C12619 = t[1029];
    const double C21078 = t[775];
    const double C4152 = t[963];
    gy[32] += 3 * ((C21078 - C4152) + (zCD * C12619));
    const double C13009 = t[1031];
    const double C21468 = t[776];
    const double C4557 = t[969];
    gy[140] += 3 * ((C21468 - C4557) + (zCD * C13009));
    const double C24493 = t[262];
    const double C25815 = t[261];
    const double C21780 = (C26062 + (yAB * C25815)) + (yAB * C24493);
    const double C2027 = C21780 + (yCD * C13347);
    const double cnst6183 = 1.5 * C2027;
    const double C25414 = t[773];
    const double C27006 = t[241];
    const double C27535 = t[257];
    const double C21702 =
        (C25414 + (xAB * C27006)) + (xAB * (C27006 + (xAB * C27535)));
    const double C1964 = C21702 + (yCD * C21694);
    const double cnst6188 = 1.5 * C1964;
    gz[85] += cnst6188 - cnst6183;
    gy[88] += cnst6188 - cnst6183;
    const double C12583 = t[781];
    const double C21018 = t[486];
    gz[7] += 3 * ((C12583 - C4044) + (yCD * C21018));
    const double C25454 = t[943];
    const double C25591 = t[946];
    const double C22675 = C25591 + (yAB * C25454);
    const double C38384 = t[58];
    const double C43551 = t[765];
    const double C9032 = t[945];
    const double C25878 =
        ((cnst5764 - ((C9032 * C43005) * cnst5)) + C43421) -
        ((((cnst581 - ((C38384 * C43005) * cnst5)) - C43551) * p) * cnst5);
    const double C25446 = t[270];
    const double C22836 = C25878 + (yAB * C25446);
    const double C20028 = C22836 + (xAB * C22675);
    const double C3102 = t[977];
    const double C613 = C20028 + (xCD * C3102);
    const double cnst6201 = 1.5 * C613;
    const double C24798 = t[954];
    const double C24943 = t[288];
    const double C22216 = C24943 + (yAB * C24798);
    const double C37867 = t[283];
    const double C50772 = t[285];
    const double C50937 = t[191];
    const double C37914 =
        (4 * C50937) - (((C37867 * C42818) * cnst1) + (C50599 * C50772));
    const double C43324 = t[188];
    const double C8006 =
        ((4 * C43324) - ((C37867 * C43005) * cnst5)) - ((C37914 * p) * cnst5);
    const double C42855 = t[329];
    const double C24790 =
        (((3 * C42855) - ((C8007 * C43005) * cnst5)) + C43324) -
        ((C8006 * p) * cnst5);
    const double C48333 = t[284];
    const double C49793 = t[289];
    const double C50947 = t[272];
    const double C49034 = (4 * C50947) - (((C48333 * C42818) * cnst1) +
                                          ((C49793 * C50676) * cnst9));
    const double cnst6244 =
        ((-(((C37914 * C42823) * cnst1) + ((C49034 * C50682) * cnst9))) * p) *
        cnst5;
    const double C38046 = t[286];
    const double cnst1493 = t[190];
    const double cnst6245 =
        ((((2 * cnst1493) - ((C38046 * C43005) * cnst5)) - cnst6244) * p) *
        cnst5;
    const double C8384 = t[287];
    const double cnst1923 = t[264];
    const double C25230 =
        (((3 * cnst1923) - ((C8384 * C43005) * cnst5)) + C43374) - cnst6245;
    const double C19560 = (C25230 + (yAB * C24790)) + (xAB * C22216);
    const double C2616 = t[984];
    const double C235 = C19560 + (xCD * C2616);
    const double cnst6246 = 1.5 * C235;
    gz[180] += cnst6246 - cnst6201;
    gx[186] += cnst6246 - cnst6201;
    const double C23592 = t[782];
    const double C20808 = C22836 + (yAB * C23592);
    const double C3912 = t[992];
    const double C1243 = C20808 + (xCD * C3912);
    const double cnst6249 = 1.5 * C1243;
    const double C26740 = t[265];
    const double C20730 =
        (C25230 + (xAB * C24943)) + (xAB * (C24943 + (xAB * C26740)));
    const double C3831 = t[995];
    const double C1180 = C20730 + (xCD * C3831);
    const double cnst6254 = 1.5 * C1180;
    gz[36] += cnst6254 - cnst6249;
    gx[42] += cnst6254 - cnst6249;
    const double C22756 = t[944];
    const double C22908 = t[275];
    const double C20106 = C22908 + (xAB * C22756);
    const double C676 = C20106 + (xCD * C20107);
    const double cnst6257 = 1.5 * C676;
    const double C43628 = t[292];
    const double C45128 = t[290];
    const double C54031 = t[200];
    const double C44348 = (4 * C54031) - (((C43628 * C42818) * cnst1) +
                                          ((C45128 * C53981) * cnst65));
    const double C50806 = (C44348 * C50596) * cnst32;
    const double C43475 =
        ((C50806 - ((C37914 * C42834) * cnst1)) - ((C49034 * C50683) * cnst9)) *
        p;
    const double C38177 = t[294];
    const double cnst2159 = t[298];
    const double C42839 =
        (((2 * cnst2159) - ((C38177 * C43005) * cnst5)) - (C43475 * cnst5)) * p;
    const double C43011 = C42839 * cnst5;
    const double C43378 = t[868];
    const double cnst2152 = t[295];
    const double C25302 =
        (((1.5 * cnst2152) - ((C8456 * C43005) * cnst5)) + C43378) - C43011;
    const double C22297 = t[955];
    const double C19638 = (C25302 + (zAB * C24790)) + (xAB * C22297);
    const double C298 = C19638 + (xCD * C2697);
    const double cnst6282 = 1.5 * C298;
    gz[207] += cnst6282 - cnst6257;
    gx[213] += cnst6282 - cnst6257;
    const double C24015 = t[276];
    const double C24016 = t[297];
    const double C21276 = C24015 + (yAB * C24016);
    const double C1621 = C21276 + (xCD * C21277);
    const double cnst6285 = 1.5 * C1621;
    const double C25087 = t[301];
    const double C27073 = t[296];
    const double C21198 =
        (C25302 + (xAB * C25087)) + (xAB * (C25087 + (xAB * C27073)));
    const double C1558 = C21198 + (xCD * C4317);
    const double cnst6290 = 1.5 * C1558;
    gz[171] += cnst6290 - cnst6285;
    gx[177] += cnst6290 - cnst6285;
    const double C14251 = C17188 + (yAB * C17051);
    const double C17043 = t[60];
    const double C43174 = t[875];
    const double C43269 = t[759];
    const double C14409 =
        ((C43174 - ((C17483 * C43005) * cnst5)) - C43269) + (yAB * C17043);
    const double C11596 = C14409 + (xAB * C14251);
    const double C658 = C11596 + (yCD * C3102);
    const double C8137 = t[194];
    const double C5368 = C8137 + (yAB * C7998);
    const double C43323 = t[952];
    const double C43548 = t[784];
    const double cnst6310 =
        (((C43323 - ((C38046 * C43006) * cnst5)) - C43548) * p) * cnst5;
    const double cnst4042 = t[718];
    const double C8376 =
        ((3 * cnst4042) - ((C16835 * C43005) * cnst5)) - cnst6310;
    const double C2606 = (C8376 + (yAB * C7990)) + (xAB * C5368);
    const double C280 = C2606 + (yCD * C2616);
    const double res39 = (1.5 * C280) - (1.5 * C658);
    gz[181] += res39;
    gx[187] += res39;
    const double C653 = C11596 + (xCD * C11631);
    const double C275 = C2606 + (xCD * C11163);
    const double res40 = (1.5 * C275) - (1.5 * C653);
    gz[183] += res40;
    gy[186] += res40;
    const double C14233 = C17156 + (yAB * C17019);
    const double C17011 = t[33];
    const double C17435 = t[684];
    const double C14393 = C17435 + (yAB * C17011);
    const double C11578 = C14393 + (xAB * C14233);
    const double C625 = C11596 + (zCD * C11578);
    const double C8105 = t[180];
    const double C5350 = C8105 + (yAB * C7964);
    const double C8360 = t[735];
    const double C2589 = (C8360 + (yAB * C7956)) + (xAB * C5350);
    const double C266 = C2606 + (zCD * C2589);
    const double res41 = (1.5 * C266) - (1.5 * C625);
    gx[185] += res41;
    gy[182] += res41;
    const double C15165 = t[763];
    const double C12376 = C14409 + (yAB * C15165);
    const double C1288 = C12376 + (yCD * C3912);
    const double C18334 = t[42];
    const double C3821 =
        (C8376 + (xAB * C8137)) + (xAB * (C8137 + (xAB * C18334)));
    const double C1225 = C3821 + (yCD * C3831);
    const double res42 = (1.5 * C1225) - (1.5 * C1288);
    gz[37] += res42;
    gx[43] += res42;
    const double C1283 = C12376 + (xCD * C12411);
    const double C1220 = C3821 + (xCD * C12333);
    const double res43 = (1.5 * C1220) - (1.5 * C1283);
    gz[39] += res43;
    gy[42] += res43;
    const double C15149 = t[769];
    const double C12358 = C14393 + (yAB * C15149);
    const double C1255 = C12376 + (zCD * C12358);
    const double C18304 = t[23];
    const double C3804 =
        (C8360 + (xAB * C8105)) + (xAB * (C8105 + (xAB * C18304)));
    const double C1211 = C3821 + (zCD * C3804);
    const double res44 = (1.5 * C1211) - (1.5 * C1255);
    gx[41] += res44;
    gy[38] += res44;
    const double C20964 = t[787];
    gx[2] += 3 * ((C20964 - C4071) + (zCD * C4019));
    const double C4657 = t[793];
    gz[168] += 3 * ((C4657 - C4582) + (xCD * C21564));
    const double C4055 = t[800];
    gy[3] += 3 * ((C4055 - C4015) + (xCD * C12541));
    const double C13675 = t[836];
    gz[61] += 3 * ((C13675 - C5178) + (yCD * C22110));
    const double C12513 = t[861];
    gx[1] += 3 * ((C12513 - C4044) + (yCD * C4019));
    const double cnst6351 = std::sqrt(3);
    const double C35770 = t[148];
    const double C43196 = C35770 * cnst0;
    const double C35599 = t[133];
    const double C43181 = t[102];
    const double C26438 =
        ((3 * C43181) - ((C35599 * C43010) * cnst5)) - (C50600 * C43196);
    const double C26166 = t[471];
    const double C23251 = C26438 + (zAB * C26166);
    const double C26158 = t[136];
    const double C26621 = t[152];
    const double C23399 = C26621 + (zAB * C26158);
    const double C20602 = C23399 + (xAB * C23251);
    const double C40367 = t[375];
    const double C43429 = C40367 * cnst0;
    const double cnst1307 = t[169];
    const double C26182 = (C43429 - ((C26166 * C43006) * cnst5)) - cnst1307;
    const double C43445 = C40567 * cnst0;
    const double cnst1318 = t[174];
    const double C26454 = (C43445 - ((C26438 * C43006) * cnst5)) - cnst1318;
    const double C23260 = C26454 + (zAB * C26182);
    const double C26174 = t[462];
    const double C43453 = t[815];
    const double cnst1294 = t[162];
    const double C23407 =
        ((C43453 - ((C26621 * C43006) * cnst5)) - cnst1294) + (zAB * C26174);
    const double C20610 = C23407 + (xAB * C23260);
    const double cnst6373 = cnst6351 * (C20610 + (yCD * C20602));
    const double cnst6374 = 0.5 * cnst6351;
    const double C326 = t[870];
    const double C704 = t[879];
    const double cnst6377 = (cnst6374 * C704) + (cnst6374 * C326);
    gz[121] += cnst6373 - cnst6377;
    gy[124] += cnst6373 - cnst6377;
    const double C16415 = t[1058];
    const double C16700 = t[837];
    const double C13882 = C16700 + (zAB * C16415);
    const double C27857 = t[842];
    const double cnst6380 = C27857 * de;
    const double C43079 = t[179];
    const double C16407 = -(((cnst6380 + (C32915 * C43006)) + C43079) * cnst5);
    const double C43128 = t[184];
    const double C16883 = -(((cnst5372 + (C33224 * C43006)) + C43128) * cnst5);
    const double C11215 = (C16883 + (zAB * C16407)) + (xAB * C13882);
    const double C27872 = t[479];
    const double C53042 = t[507];
    const double C27966 = -(((C27872 * C43010) + C53042) * cnst5);
    const double C51027 = C28586 + (zAB * C27966);
    const double C53041 = t[845];
    const double C27951 = -(((C27857 * C43010) + C53041) * cnst5);
    const double C53088 = C27857 * cnst0;
    const double C53085 = t[849];
    const double C28926 = (C53088 - ((C28895 * C43010) * cnst5)) - C53085;
    const double C2694 = (C28926 + (zAB * C27951)) + (xAB * C51027);
    const double C19674 = t[869];
    const double C331 = (C19674 - C2694) + (zCD * C11215);
    const double C34227 = t[127];
    const double C34341 = t[72];
    const double cnst3393 = t[563];
    const double C17067 =
        ((C34341 * cnst5) - ((cnst3393 + (C34227 * C43006)) * cnst5)) -
        (C50600 * C43151);
    const double C14341 = C17348 + (zAB * C17067);
    const double C14489 = t[885];
    const double C11683 = C14489 + (xAB * C14341);
    const double C29191 = t[401];
    const double C53059 = t[429];
    const double C29251 = -(((C29191 * C43010) + C53059) * cnst5);
    const double C51144 = C29794 + (zAB * C29251);
    const double C51180 = t[889];
    const double C3180 = C51180 + (xAB * C51144);
    const double C20142 = t[878];
    const double C709 = (C20142 - C3180) + (zCD * C11683);
    gy[212] += (1.5 * C331) - (1.5 * C709);
    const double C24128 = t[137];
    const double C21382 = C23399 + (zAB * C24128);
    const double C24136 = t[463];
    const double C21390 = C23407 + (zAB * C24136);
    const double cnst6422 = cnst6351 * (C21390 + (yCD * C21382));
    const double C1586 = t[892];
    const double C1649 = t[895];
    const double cnst6425 = (cnst6374 * C1649) + (cnst6374 * C1586);
    gz[157] += cnst6422 - cnst6425;
    gy[160] += cnst6422 - cnst6425;
    const double C18682 = t[454];
    const double C12775 =
        (C16883 + (xAB * C16700)) + (xAB * (C16700 + (xAB * C18682)));
    const double C31726 = t[343];
    const double C4314 =
        (C28926 + (xAB * C28586)) + (xAB * (C28586 + (xAB * C31726)));
    const double C21234 = t[891];
    const double C1591 = (C21234 - C4314) + (zCD * C12775);
    const double C15600 = t[897];
    const double C15601 = t[1030];
    const double C12853 = C15600 + (yAB * C15601);
    const double C51461 = t[901];
    const double C51462 = t[966];
    const double C4395 = C51461 + (yAB * C51462);
    const double C21312 = t[894];
    const double C1654 = (C21312 - C4395) + (zCD * C12853);
    gy[176] += (1.5 * C1591) - (1.5 * C1654);
    const double C26298 = t[166];
    const double C23170 = C26298 + (yAB * C26166);
    const double C26549 = t[144];
    const double C20524 = (C26549 + (yAB * C26158)) + (xAB * C23170);
    const double C43454 = C26438 * cnst0;
    const double C41668 = t[214];
    const double C17779 =
        (((C41668 * cnst5) - ((C26166 * C43010) * cnst5)) + C43181) -
        (C50600 * C43454);
    const double C17907 = t[175];
    const double C14755 = C17907 + (yAB * C17779);
    const double C17771 = t[153];
    const double C18130 = t[163];
    const double C12115 = (C18130 + (yAB * C17771)) + (xAB * C14755);
    const double cnst6451 = cnst6351 * (C12115 + (zCD * C20524));
    const double C289 = t[908];
    const double C667 = t[917];
    const double cnst6454 = (cnst6374 * C667) + (cnst6374 * C289);
    gy[98] += cnst6451 - cnst6454;
    gz[95] += cnst6451 - cnst6454;
    const double C24917 = t[1090];
    const double C25055 = t[481];
    const double C22279 = C25055 + (yAB * C24917);
    const double C37883 = t[187];
    const double C43336 = t[223];
    const double C24909 = -(((cnst6380 + (C37883 * C43010)) + C43336) * cnst5);
    const double C43376 = t[210];
    const double C25286 = -(((cnst5293 + (C38061 * C43010)) + C43376) * cnst5);
    const double C19614 = (C25286 + (yAB * C24909)) + (xAB * C22279);
    const double C53037 = t[549];
    const double C27919 = -(((C27872 * C43006) + C53037) * cnst5);
    const double C50999 = C28282 + (yAB * C27919);
    const double C53036 = t[933];
    const double C27904 = -(((C27857 * C43006) + C53036) * cnst5);
    const double C28762 = t[932];
    const double C53081 = t[936];
    const double C28777 = (C53088 - ((C28762 * C43006) * cnst5)) - C53081;
    const double C2586 = (C28777 + (yAB * C27904)) + (xAB * C50999);
    const double C11179 = t[907];
    const double C284 = (C11179 - C2586) + (yCD * C19614);
    const double C29461 = t[414];
    const double cnst6481 = C29461 * de;
    const double C39310 = t[49];
    const double C43404 = t[98];
    const double C25703 = -(((cnst6481 + (C39310 * C43010)) + C43404) * cnst5);
    const double C25566 = t[1078];
    const double C22738 = C25703 + (yAB * C25566);
    const double C43423 = t[80];
    const double C25934 = -(((cnst5447 + (C39294 * C43010)) + C43423) * cnst5);
    const double C25558 = t[477];
    const double C22892 = C25934 + (yAB * C25558);
    const double C20082 = C22892 + (xAB * C22738);
    const double C53095 = C29461 * cnst0;
    const double C32851 = t[355];
    const double C29221 =
        ((C32851 * cnst5) - ((C29191 * C43006) * cnst5)) - (C50600 * C53095);
    const double C53988 = t[415];
    const double cnst2938 = t[482];
    const double C29445 =
        (3 * cnst2938) - (((C29461 * C42823) * cnst1) + (C50604 * C53988));
    const double C53091 = t[552];
    const double C29492 =
        ((3 * C53091) - ((C29461 * C43006) * cnst5)) - ((C29445 * p) * cnst5);
    const double C51116 = C29492 + (yAB * C29221);
    const double C32382 =
        -(((C29445 * C42818) * cnst1) + ((C44049 * C53981) * cnst65));
    const double C53060 = C32382 * p;
    const double cnst4596 = t[888];
    const double C29987 =
        ((3 * cnst4596) - ((C29972 * C43006) * cnst5)) - (C53060 * cnst5);
    const double C29206 = t[418];
    const double C51156 = C29987 + (yAB * C29206);
    const double C3072 = C51156 + (xAB * C51116);
    const double C11647 = t[916];
    const double C662 = (C11647 - C3072) + (yCD * C20082);
    gz[187] += (1.5 * C284) - (1.5 * C662);
    const double C23700 = t[145];
    const double C23701 = t[74];
    const double C20914 = C23700 + (zAB * C23701);
    const double C15285 = t[164];
    const double C15286 = t[437];
    const double C12505 = C15285 + (zAB * C15286);
    const double cnst6526 = cnst6351 * (C12505 + (zCD * C20914));
    const double C1234 = t[920];
    const double C1297 = t[923];
    const double cnst6529 = (cnst6374 * C1297) + (cnst6374 * C1234);
    gy[26] += cnst6526 - cnst6529;
    gz[23] += cnst6526 - cnst6529;
    const double C26845 = t[476];
    const double C20784 =
        (C25286 + (xAB * C25055)) + (xAB * (C25055 + (xAB * C26845)));
    const double C31449 = t[405];
    const double C3801 =
        (C28777 + (xAB * C28282)) + (xAB * (C28282 + (xAB * C31449)));
    const double C12349 = t[919];
    const double C1229 = (C12349 - C3801) + (yCD * C20784);
    const double C23648 = t[478];
    const double C20862 = C22892 + (yAB * C23648);
    const double C3882 = C51156 + (yAB * C51348);
    const double C12427 = t[922];
    const double C1292 = (C12427 - C3882) + (yCD * C20862);
    gz[43] += (1.5 * C1229) - (1.5 * C1292);
    const double C22092 = t[929];
    gy[59] += 3 * ((C22092 - C5205) + (zCD * C13633));
    const double C30754 = t[617];
    const double C42945 = C30754 * cnst0;
    const double C30578 = t[303];
    const double C42930 = t[86];
    const double C26390 =
        ((3 * C42930) - ((C30578 * C43010) * cnst5)) - (C50600 * C42945);
    const double C26118 = t[345];
    const double C23224 = C26390 + (zAB * C26118);
    const double C26253 = t[358];
    const double C26669 = t[635];
    const double C23447 = C26669 + (zAB * C26253);
    const double C20653 = C23447 + (yAB * C23224);
    const double cnst2337 = t[325];
    const double C26102 = (C43429 - ((C26118 * C43005) * cnst5)) - cnst2337;
    const double cnst3696 = t[621];
    const double C26374 = (C43445 - ((C26390 * C43005) * cnst5)) - cnst3696;
    const double C23215 = C26374 + (zAB * C26102);
    const double C26238 = t[377];
    const double C43457 = t[827];
    const double cnst3735 = t[626];
    const double C23439 =
        ((C43457 - ((C26669 * C43005) * cnst5)) - cnst3735) + (zAB * C26238);
    const double C20652 = C23439 + (yAB * C23215);
    const double cnst6564 = cnst6351 * (C20652 + (xCD * C20653));
    const double C361 = t[957];
    const double C739 = t[949];
    const double cnst6567 = (cnst6374 * C739) + (cnst6374 * C361);
    gz[99] += cnst6564 - cnst6567;
    gx[105] += cnst6564 - cnst6567;
    const double C8568 = t[564];
    const double C8849 = t[426];
    const double C5863 = C8849 + (zAB * C8568);
    const double C42892 = t[32];
    const double C8705 = -(((cnst6481 + (C29285 * C43005)) + C42892) * cnst5);
    const double C42924 = t[36];
    const double C9128 = -(((cnst5518 + (C29643 * C43005)) + C42924) * cnst5);
    const double C3209 = (C9128 + (zAB * C8705)) + (yAB * C5863);
    const double C53062 = t[432];
    const double C29523 = -(((C29461 * C43010) + C53062) * cnst5);
    const double C53092 = t[806];
    const double C30267 = (C53095 - ((C30237 * C43010) * cnst5)) - C53092;
    const double C3261 = (C30267 + (zAB * C29523)) + (yAB * C51144);
    const double C20184 = t[948];
    const double C749 = (C20184 - C3261) + (zCD * C3209);
    const double C27829 = t[234];
    const double C27876 = t[16];
    const double cnst5070 = t[1057];
    const double C7913 =
        ((C27876 * cnst5) - ((cnst5070 + (C27829 * C43005)) * cnst5)) -
        (C50600 * C42821);
    const double C5404 = C8201 + (zAB * C7913);
    const double C5627 = t[958];
    const double C2723 = C5627 + (yAB * C5404);
    const double C51081 = t[962];
    const double C2775 = C51081 + (yAB * C51027);
    const double C19716 = t[956];
    const double C371 = (C19716 - C2775) + (zCD * C2723);
    gx[191] += (1.5 * C371) - (1.5 * C749);
    const double C24536 = t[630];
    const double C21823 = C23447 + (zAB * C24536);
    const double C24528 = t[378];
    const double C21822 = C23439 + (zAB * C24528);
    const double cnst6603 = cnst6351 * (C21822 + (xCD * C21823));
    const double C1936 = t[975];
    const double C1999 = t[972];
    const double cnst6606 = (cnst6374 * C1999) + (cnst6374 * C1936);
    gz[63] += cnst6603 - cnst6606;
    gx[69] += cnst6603 - cnst6606;
    const double C7555 = t[427];
    const double C4829 = (C9128 + (yAB * C8849)) + (yAB * C7555);
    const double C51570 = t[900];
    const double C4881 = (C30267 + (yAB * C29794)) + (yAB * C51570);
    const double C21744 = t[971];
    const double C2009 = (C21744 - C4881) + (zCD * C4829);
    const double C10044 = t[338];
    const double C10573 = t[367];
    const double C4748 =
        (C8480 + (xAB * C10044)) + (xAB * (C10044 + (xAB * C10573)));
    const double C29059 = t[961];
    const double C31594 = t[356];
    const double C31856 = t[371];
    const double C4800 =
        (C29059 + (xAB * C31594)) + (xAB * (C31594 + (xAB * C31856)));
    const double C21666 = t[974];
    const double C1946 = (C21666 - C4800) + (zCD * C4748);
    gx[83] += (1.5 * C1946) - (1.5 * C2009);
    const double C23143 = C26253 + (yAB * C26118);
    const double C26110 = t[324];
    const double C26525 = t[307];
    const double C20497 = (C26525 + (yAB * C26110)) + (xAB * C23143);
    const double cnst6630 = C26390 * cnst0;
    const double C41639 = t[87];
    const double C9328 =
        (((C41639 * cnst5) - ((C26118 * C43010) * cnst5)) + C42930) -
        (C50600 * cnst6630);
    const double C9456 = t[637];
    const double C6304 = C9456 + (yAB * C9328);
    const double C9320 = t[622];
    const double C9679 = t[627];
    const double C3604 = (C9679 + (yAB * C9320)) + (xAB * C6304);
    const double cnst6635 = cnst6351 * (C3604 + (zCD * C20497));
    const double C287 = t[991];
    const double C665 = t[982];
    const double cnst6638 = (cnst6374 * C665) + (cnst6374 * C287);
    gx[98] += cnst6635 - cnst6638;
    gz[92] += cnst6635 - cnst6638;
    const double C53056 = t[404];
    const double C29160 = -(((C29191 * C43005) + C53056) * cnst5);
    const double C53057 = t[417];
    const double C29430 = -(((C29461 * C43005) + C53057) * cnst5);
    const double C51109 = C29430 + (yAB * C29160);
    const double C29956 = (C53095 - ((C29972 * C43005) * cnst5)) - C53082;
    const double C29145 = t[553];
    const double C51150 = C29956 + (yAB * C29145);
    const double C3043 = C51150 + (xAB * C51109);
    const double C3118 = t[981];
    const double C655 = (C3118 - C3043) + (xCD * C20082);
    const double C31956 = t[341];
    const double C27824 =
        ((C31956 * cnst5) - ((C27872 * C43005) * cnst5)) - (C50600 * C53088);
    const double C28218 = t[934];
    const double C50992 = C28218 + (yAB * C27824);
    const double C53987 = t[843];
    const double cnst2929 = t[480];
    const double C27841 = ((3 * (C27872 - cnst2929)) * cnst78) -
                          (((C27857 * C42818) * cnst1) + (C50599 * C53987));
    const double C53083 = t[967];
    const double C27807 =
        ((3 * C53083) - ((C27857 * C43005) * cnst5)) - ((C27841 * p) * cnst5);
    const double C32254 =
        -(((C27841 * C42823) * cnst1) + ((C43628 * C53984) * cnst65));
    const double C53035 = C32254 * p;
    const double cnst4758 = t[960];
    const double C28746 =
        ((3 * cnst4758) - ((C28762 * C43005) * cnst5)) - (C53035 * cnst5);
    const double C2557 = (C28746 + (yAB * C27807)) + (xAB * C50992);
    const double C2632 = t[990];
    const double C277 = (C2632 - C2557) + (xCD * C19614);
    gz[186] += (1.5 * C277) - (1.5 * C655);
    const double C23673 = t[613];
    const double C23674 = t[69];
    const double C20887 = C23673 + (zAB * C23674);
    const double C6834 = t[628];
    const double C6835 = t[309];
    const double C4009 = C6834 + (zAB * C6835);
    const double cnst6689 = cnst6351 * (C4009 + (zCD * C20887));
    const double C1232 = t[997];
    const double C1295 = t[994];
    const double cnst6692 = (cnst6374 * C1295) + (cnst6374 * C1232);
    gx[26] += cnst6689 - cnst6692;
    gz[20] += cnst6689 - cnst6692;
    const double C51342 = t[930];
    const double C3853 = C51150 + (yAB * C51342);
    const double C3928 = t[993];
    const double C1285 = (C3928 - C3853) + (xCD * C20862);
    const double C31418 = t[550];
    const double C3772 =
        (C28746 + (xAB * C28218)) + (xAB * (C28218 + (xAB * C31418)));
    const double C3847 = t[996];
    const double C1222 = (C3847 - C3772) + (xCD * C20784);
    gz[42] += (1.5 * C1222) - (1.5 * C1285);
    const double C21510 = t[1003];
    gx[164] += 3 * ((C21510 - C4638) + (zCD * C4586));
    const double C50750 = t[731];
    const double C50921 = t[203];
    const double C32946 =
        (4 * C50921) - (((C32899 * C42818) * cnst1) + (C50599 * C50750));
    const double C43076 = t[218];
    const double C7955 =
        ((4 * C43076) - ((C32899 * C43005) * cnst5)) - ((C32946 * p) * cnst5);
    const double cnst2545 = t[385];
    const double C16339 =
        (((3 * cnst2545) - ((C7956 * C43005) * cnst5)) + C43076) -
        ((C7955 * p) * cnst5);
    const double C46004 = t[730];
    const double C47472 = t[738];
    const double C50931 = t[198];
    const double C46708 = (4 * C50931) - (((C46004 * C42818) * cnst1) +
                                          ((C47472 * C50676) * cnst9));
    const double C43227 =
        (-(((C32946 * C42834) * cnst1) + ((C46708 * C50683) * cnst9))) * p;
    const double cnst1688 = t[219];
    const double cnst6744 =
        (((2 * cnst1688) - ((C33209 * C43005) * cnst5)) - (C43227 * cnst5)) * p;
    const double cnst1714 = t[225];
    const double C16851 =
        (((3 * cnst1714) - ((C8432 * C43005) * cnst5)) + C43130) -
        (cnst6744 * cnst5);
    const double C11187 = (C16851 + (zAB * C16339)) + (xAB * C13846);
    const double C296 = C11187 + (xCD * C2670);
    const double cnst6746 = 1.5 * C296;
    const double C51137 = C29763 + (zAB * C29221);
    const double C51174 = t[1032];
    const double C3153 = C51174 + (xAB * C51137);
    const double C6022 = t[425];
    const double C3137 = C6022 + (xAB * (C14305 - C51137));
    const double C674 = (C3153 + C3137) + (xCD * C11656);
    const double cnst6751 = 1.5 * C674;
    gy[207] += cnst6746 - cnst6751;
    gx[210] += cnst6746 - cnst6751;
    const double C18622 = t[226];
    const double C12747 =
        (C16851 + (xAB * C16636)) + (xAB * (C16636 + (xAB * C18622)));
    const double C1556 = C12747 + (xCD * C4290);
    const double cnst6756 = 1.5 * C1556;
    const double C51454 = t[1034];
    const double C51455 = t[1066];
    const double C4368 = C51454 + (yAB * C51455);
    const double C15565 = t[744];
    const double C7131 = t[436];
    const double C4352 = C7131 + (yAB * (C15565 - C51455));
    const double C1619 = (C4368 + C4352) + (xCD * C12826);
    const double cnst6760 = 1.5 * C1619;
    gy[171] += cnst6756 - cnst6760;
    gx[174] += cnst6756 - cnst6760;
    const double C51123 = C29523 + (yAB * C29251);
    const double C53068 = t[423];
    const double C30002 = -(((C29972 * C43010) + C53068) * cnst5);
    const double C29236 = t[488];
    const double C51162 = C30002 + (yAB * C29236);
    const double C3099 = C51162 + (xAB * C51123);
    const double C43386 = t[39];
    const double C25582 =
        (C43386 - (((C29251 * de) + (C25566 * C43010)) * cnst5)) -
        (p * cnst5694);
    const double C39660 = t[78];
    const double C39822 = t[925];
    const double C26078 = (C43399 - ((cnst5518 + (C39660 * C43010)) * cnst5)) -
                          ((C39822 * p) * cnst5);
    const double C25719 =
        (C43399 - (((C29523 * de) + (C25703 * C43010)) * cnst5)) -
        ((C26078 * p) * cnst5);
    const double C22747 = C25719 + (yAB * C25582);
    const double C49552 = t[57];
    const double C50198 = t[249];
    const double cnst6799 =
        ((C50840 - ((C49552 * C42834) * cnst1)) - ((C50198 * C50683) * cnst9)) *
        C50683;
    const double C48836 = t[77];
    const double C49953 = t[66];
    const double cnst6806 =
        (((C49953 * C50596) * cnst32) - ((C48836 * C42834) * cnst1)) -
        (cnst6799 * cnst9);
    const double C42430 = -(((C39822 * C42818) * cnst1) +
                            (((cnst6806 + C50946) * C50676) * cnst9));
    const double C40067 = t[79];
    const double C40082 = (C43421 - ((cnst5477 + (C40067 * C43010)) * cnst5)) -
                          ((C42430 * p) * cnst5);
    const double C25942 =
        (C43421 - (((C30002 * de) + (C25934 * C43010)) * cnst5)) -
        ((C40082 * p) * cnst5);
    const double C25574 = t[500];
    const double C22900 = C25942 + (yAB * C25574);
    const double C669 = ((C22900 + (xAB * C22747)) + C3099) + (zCD * C20082);
    const double C28313 = t[490];
    const double C51006 = C28313 + (yAB * C27966);
    const double C53054 = t[1008];
    const double C28792 = -(((C28762 * C43010) + C53054) * cnst5);
    const double C2613 = (C28792 + (yAB * C27951)) + (xAB * C51006);
    const double C43325 = t[41];
    const double C24934 =
        (C43325 - (((C27966 * de) + (C24917 * C43010)) * cnst5)) -
        (p * cnst5727);
    const double C25071 = t[503];
    const double C22288 = C25071 + (yAB * C24934);
    const double C38192 = t[208];
    const double C38561 = t[999];
    const double C25358 = (C43324 - ((cnst5372 + (C38192 * C43010)) * cnst5)) -
                          ((C38561 * p) * cnst5);
    const double C24926 =
        (C43324 - (((C27951 * de) + (C24909 * C43010)) * cnst5)) -
        ((C25358 * p) * cnst5);
    const double C49471 = t[192];
    const double C50184 = t[273];
    const double cnst6852 =
        ((C50839 - ((C49471 * C42834) * cnst1)) - ((C50184 * C50683) * cnst9)) *
        C50683;
    const double C48566 = t[207];
    const double C49884 = t[202];
    const double cnst6859 =
        (((C49884 * C50596) * cnst32) - ((C48566 * C42834) * cnst1)) -
        (cnst6852 * cnst9);
    const double C42128 = -(((C38561 * C42823) * cnst1) +
                            (((cnst6859 + C50947) * C50682) * cnst9));
    const double C38893 = t[209];
    const double C38908 = (C43374 - ((cnst5329 + (C38893 * C43010)) * cnst5)) -
                          ((C42128 * p) * cnst5);
    const double C25294 =
        (C43374 - (((C28792 * de) + (C25286 * C43010)) * cnst5)) -
        ((C38908 * p) * cnst5);
    const double C291 =
        (((C25294 + (yAB * C24926)) + (xAB * C22288)) + C2613) + (zCD * C19614);
    gz[188] += (1.5 * C291) - (1.5 * C669);
    const double C51354 = t[489];
    const double C3909 = C51162 + (yAB * C51354);
    const double C23656 = t[501];
    const double C1299 = ((C22900 + (yAB * C23656)) + C3909) + (zCD * C20862);
    const double C31464 = t[487];
    const double C3828 =
        (C28792 + (xAB * C28313)) + (xAB * (C28313 + (xAB * C31464)));
    const double C26860 = t[497];
    const double cnst6879 =
        ((C25294 + (xAB * C25071)) + (xAB * (C25071 + (xAB * C26860)))) + C3828;
    const double C1236 = cnst6879 + (zCD * C20784);
    gz[44] += (1.5 * C1236) - (1.5 * C1299);
    const double C22819 = C25847 + (zAB * C25566);
    const double C22964 = t[1036];
    const double C20160 = C22964 + (xAB * C22819);
    const double C22828 = C25863 + (zAB * C25582);
    const double C22972 = t[1076];
    const double C732 = ((C22972 + (xAB * C22828)) + C3180) + (zCD * C20160);
    const double C22360 = C25199 + (zAB * C24917);
    const double C19692 = (C25358 + (zAB * C24909)) + (xAB * C22360);
    const double C22369 = C25215 + (zAB * C24934);
    const double cnst6900 =
        ((C24909 * cnst0) - (((C28926 * de) + (C25358 * C43010)) * cnst5)) +
        C43378;
    const double C49206 = t[1083];
    const double cnst5246 = t[1084];
    const double C42143 =
        ((C40551 - cnst5246) * cnst1) -
        (((C38736 * C42818) * cnst1) + ((C49206 * C50676) * cnst9));
    const double C38620 =
        (cnst2159 - ((cnst5394 + (C38561 * C43010)) * cnst5)) -
        ((C42143 * p) * cnst5);
    const double C25366 = cnst6900 - ((C38620 * p) * cnst5);
    const double C354 =
        (((C25366 + (zAB * C24926)) + (xAB * C22369)) + C2694) + (zCD * C19692);
    gz[215] += (1.5 * C354) - (1.5 * C732);
    const double C24078 = t[1040];
    const double C24079 = t[1012];
    const double C21330 = C24078 + (yAB * C24079);
    const double C24087 = t[1082];
    const double C24088 = t[1089];
    const double C1677 = ((C24087 + (yAB * C24088)) + C4395) + (zCD * C21330);
    const double C21252 =
        (C25358 + (xAB * C25199)) + (xAB * (C25199 + (xAB * C27178)));
    const double cnst6926 =
        ((C25366 + (xAB * C25215)) + (xAB * (C25215 + (xAB * C27193)))) + C4314;
    const double C1614 = cnst6926 + (zCD * C21252);
    gz[179] += (1.5 * C1614) - (1.5 * C1677);
    const double C20238 = (C26078 + (zAB * C25703)) + (yAB * C22819);
    const double cnst6938 =
        ((C25703 * cnst0) - (((C30267 * de) + (C26078 * C43010)) * cnst5)) +
        C43427;
    const double C49328 = t[1073];
    const double cnst4423 = t[821];
    const double C42474 =
        ((C40709 - cnst4423) * cnst1) -
        (((C39910 * C42823) * cnst1) + ((C49328 * C50682) * cnst9));
    const double C39881 =
        (cnst1909 - ((cnst5541 + (C39822 * C43010)) * cnst5)) -
        ((C42474 * p) * cnst5);
    const double C26086 = cnst6938 - ((C39881 * p) * cnst5);
    const double C795 =
        (((C26086 + (zAB * C25719)) + (yAB * C22828)) + C3261) + (zCD * C20238);
    const double C22577 = t[1005];
    const double C19770 = C22577 + (yAB * C22360);
    const double C22585 = t[1087];
    const double C417 = ((C22585 + (yAB * C22369)) + C2775) + (zCD * C19770);
    gz[197] += (1.5 * C417) - (1.5 * C795);
    const double C24511 = t[1039];
    const double C21798 = (C26078 + (yAB * C25847)) + (yAB * C24511);
    const double C24520 = t[1081];
    const double C2055 =
        (((C26086 + (yAB * C25863)) + (yAB * C24520)) + C4881) + (zCD * C21798);
    const double C25430 = t[502];
    const double C27036 = t[495];
    const double C21720 =
        (C25430 + (xAB * C27036)) + (xAB * (C27036 + (xAB * C27565)));
    const double C25438 = t[1086];
    const double cnst6971 =
        ((C25438 + (xAB * C27051)) + (xAB * (C27051 + (xAB * C27580)))) + C4800;
    const double C1992 = cnst6971 + (zCD * C21720);
    gz[89] += (1.5 * C1992) - (1.5 * C2055);
    const double C29701 = t[569];
    const double C51130 = C29701 + (zAB * C29160);
    const double C30221 = -(((C30237 * C43005) + C53068) * cnst5);
    const double C3205 = (C30221 + (zAB * C29430)) + (yAB * C51130);
    const double C8552 =
        (C42887 - (((C29160 * de) + (C8568 * C43005)) * cnst5)) -
        (p * cnst5414);
    const double C8833 = t[573];
    const double C5854 = C8833 + (zAB * C8552);
    const double C29269 = t[31];
    const double C43017 = t[390];
    const double C8984 =
        (C42900 - ((cnst5447 + (C29269 * C43005)) * cnst5)) - C43017;
    const double C8689 =
        (C42900 - (((C29430 * de) + (C8705 * C43005)) * cnst5)) -
        ((C8984 * p) * cnst5);
    const double C30062 = t[35];
    const double C43064 = t[395];
    const double cnst7010 =
        (((C42928 - ((cnst5477 + (C30062 * C43005)) * cnst5)) - C43064) * p) *
        cnst5;
    const double C9120 =
        (C42928 - (((C30221 * de) + (C9128 * C43005)) * cnst5)) - cnst7010;
    const double C735 =
        (((C9120 + (zAB * C8689)) + (yAB * C5854)) + C3205) + (xCD * C3209);
    const double C51013 = C28491 + (zAB * C27824);
    const double C51069 = t[1010];
    const double C2719 = C51069 + (yAB * C51013);
    const double C42973 = t[85];
    const double cnst5055 = t[1054];
    const double cnst7021 =
        ((C42973 - ((cnst5055 + (C27876 * C43005)) * cnst5)) -
         (C50600 * C42822)) *
        cnst5;
    const double C42820 = C27794 * cnst0;
    const double C27812 = t[520];
    const double C7905 =
        ((3 * C42822) - ((cnst6380 + (C27812 * C43005)) * cnst5)) -
        (C50600 * C42820);
    const double C7896 =
        ((cnst7021 - (((C27824 * de) + (C7913 * C43005)) * cnst5)) + C42822) -
        ((C7905 * p) * cnst5);
    const double C5395 = C8185 + (zAB * C7896);
    const double C357 = ((C5619 + (yAB * C5395)) + C2719) + (xCD * C2723);
    gx[189] += (1.5 * C357) - (1.5 * C735);
    const double C51556 = t[570];
    const double C4825 = (C30221 + (yAB * C29701)) + (yAB * C51556);
    const double C7546 = t[574];
    const double C1995 =
        (((C9120 + (yAB * C8833)) + (yAB * C7546)) + C4825) + (xCD * C4829);
    const double C31549 = t[514];
    const double C31811 = t[541];
    const double C4744 =
        (C29012 + (xAB * C31549)) + (xAB * (C31549 + (xAB * C31811)));
    const double C10558 = t[546];
    const double C1932 =
        (((C8472 + (xAB * C10029)) + (xAB * (C10029 + (xAB * C10558)))) +
         C4744) +
        (xCD * C4748);
    gx[81] += (1.5 * C1932) - (1.5 * C1995);
    const double C28555 = t[1042];
    const double C51020 = C28555 + (zAB * C27919);
    const double C28910 = -(((C28895 * C43006) + C53054) * cnst5);
    const double C2667 = (C28910 + (zAB * C27904)) + (xAB * C51020);
    const double C16432 =
        (C43077 - (((C27919 * de) + (C16415 * C43006)) * cnst5)) -
        (p * cnst5571);
    const double C16716 = t[1046];
    const double C13891 = C16716 + (zAB * C16432);
    const double C33093 = t[178];
    const double C33328 = t[857];
    const double C16811 = (C43076 - ((cnst5293 + (C33093 * C43006)) * cnst5)) -
                          ((C33328 * p) * cnst5);
    const double C16424 =
        (C43076 - (((C27904 * de) + (C16407 * C43006)) * cnst5)) -
        ((C16811 * p) * cnst5);
    const double C47147 = t[181];
    const double C47863 = t[199];
    const double cnst7094 =
        ((C50839 - ((C47147 * C42823) * cnst1)) - ((C47863 * C50682) * cnst9)) *
        C50682;
    const double C46138 = t[856];
    const double C47522 = t[274];
    const double cnst7101 =
        (((C47522 * C50596) * cnst32) - ((C46138 * C42823) * cnst1)) -
        (cnst7094 * cnst9);
    const double C37086 = -(((C33328 * C42834) * cnst1) +
                            (((cnst7101 + C50931) * C50683) * cnst9));
    const double C33925 = t[183];
    const double C34027 = (C43130 - ((cnst5329 + (C33925 * C43006)) * cnst5)) -
                          ((C37086 * p) * cnst5);
    const double C16891 =
        (C43130 - (((C28910 * de) + (C16883 * C43006)) * cnst5)) -
        ((C34027 * p) * cnst5);
    const double C324 =
        (((C16891 + (zAB * C16424)) + (xAB * C13891)) + C2667) + (yCD * C11215);
    const double C43224 = t[213];
    const double cnst3368 = t[557];
    const double cnst7115 =
        ((C43224 - ((cnst3368 + (C34341 * C43006)) * cnst5)) -
         (C50600 * C43138)) *
        cnst5;
    const double C43150 = C34473 * cnst0;
    const double C17204 =
        ((3 * C43138) - ((cnst6481 + (C34342 * C43006)) * cnst5)) -
        (C50600 * C43150);
    const double C17083 =
        ((cnst7115 - (((C29221 * de) + (C17067 * C43006)) * cnst5)) + C43138) -
        ((C17204 * p) * cnst5);
    const double C14350 = C17364 + (zAB * C17083);
    const double C702 = ((C14497 + (xAB * C14350)) + C3153) + (yCD * C11683);
    gy[211] += (1.5 * C324) - (1.5 * C702);
    const double C31710 = t[576];
    const double C4287 =
        (C28910 + (xAB * C28555)) + (xAB * (C28555 + (xAB * C31710)));
    const double C18697 = t[584];
    const double cnst7141 =
        ((C16891 + (xAB * C16716)) + (xAB * (C16716 + (xAB * C18697)))) + C4287;
    const double C1584 = cnst7141 + (yCD * C12775);
    const double C15610 = t[1068];
    const double C1647 = ((C15609 + (yAB * C15610)) + C4368) + (yCD * C12853);
    gy[175] += (1.5 * C1584) - (1.5 * C1647);
    const double C6014 = t[403];
    const double C3128 = C6014 + (xAB * C5863);
    const double C51168 = t[555];
    const double C3124 = C51168 + (xAB * C51130);
    const double C6006 = t[568];
    const double C672 = ((C6006 + (xAB * C5854)) + C3124) + (xCD * C3128);
    const double C2642 = (C8408 + (zAB * C7905)) + (xAB * C5404);
    const double C53986 = t[65];
    const double C32283 =
        -(((C27841 * C42834) * cnst1) + ((C43628 * C53986) * cnst65));
    const double C53040 = C32283 * p;
    const double cnst5051 = t[1050];
    const double C28879 =
        ((3 * cnst5051) - ((C28895 * C43005) * cnst5)) - (C53040 * cnst5);
    const double C2638 = (C28879 + (zAB * C27807)) + (xAB * C51013);
    const double cnst7176 =
        (((3 * C7913) * cnst0) - (((C27807 * de) + (C7905 * C43005)) * cnst5)) +
        C42821;
    const double cnst7178 = C27841 * de;
    const double C50788 = t[293];
    const double C50891 = t[527];
    const double C27845 =
        ((C50788 - ((C27794 * C42818) * cnst1)) - (C50599 * C50700)) +
        (4 * C50891);
    const double C7904 =
        ((4 * C42821) - ((cnst7178 + (C27794 * C43005)) * cnst5)) -
        ((C27845 * p) * cnst5);
    const double C7888 = cnst7176 - ((C7904 * p) * cnst5);
    const double cnst7201 =
        (((3 * C8201) * cnst0) - (((C28879 * de) + (C8408 * C43005)) * cnst5)) +
        C42879;
    const double cnst7203 = C32283 * de;
    const double C50829 = t[291];
    const double C50905 = t[537];
    const double C44352 =
        ((C50829 - ((C43632 * C42818) * cnst1)) - ((C45132 * C50676) * cnst9)) +
        (4 * C50905);
    const double cnst7220 =
        ((-(((C27845 * C42834) * cnst1) + ((C44352 * C50683) * cnst9))) * p) *
        cnst5;
    const double cnst7221 =
        (((4 * C42879) - ((cnst7203 + (C28116 * C43005)) * cnst5)) - cnst7220) *
        p;
    const double C8400 = cnst7201 - (cnst7221 * cnst5);
    const double C294 =
        (((C8400 + (zAB * C7888)) + (xAB * C5395)) + C2638) + (xCD * C2642);
    gx[207] += (1.5 * C294) - (1.5 * C672);
    const double C7122 = t[428];
    const double C7123 = t[964];
    const double C4343 = C7122 + (yAB * C7123);
    const double C51447 = t[571];
    const double C51448 = t[1015];
    const double C4339 = C51447 + (yAB * C51448);
    const double C7113 = t[575];
    const double C1617 = ((C7113 + (yAB * C7114)) + C4339) + (xCD * C4343);
    const double C4262 =
        (C8408 + (xAB * C8201)) + (xAB * (C8201 + (xAB * C10186)));
    const double C31679 = t[508];
    const double C4258 =
        (C28879 + (xAB * C28491)) + (xAB * (C28491 + (xAB * C31679)));
    const double C1554 =
        (((C8400 + (xAB * C8185)) + (xAB * (C8185 + (xAB * C10171)))) + C4258) +
        (xCD * C4262);
    gx[171] += (1.5 * C1554) - (1.5 * C1617);
    const double C13801 = C16556 + (yAB * C16415);
    const double C11137 = (C16811 + (yAB * C16407)) + (xAB * C13801);
    const double C13810 = C16572 + (yAB * C16432);
    const double C43126 = t[197];
    const double cnst7256 =
        ((C16407 * cnst0) - (((C28777 * de) + (C16811 * C43006)) * cnst5)) +
        C43126;
    const double C46798 = t[1063];
    const double cnst5093 = t[1059];
    const double C37071 =
        ((C34326 - cnst5093) * cnst1) -
        (((C33416 * C42818) * cnst1) + ((C46798 * C50676) * cnst9));
    const double cnst4078 = t[729];
    const double C33358 =
        (cnst4078 - ((cnst5421 + (C33328 * C43006)) * cnst5)) -
        ((C37071 * p) * cnst5);
    const double C16819 = cnst7256 - ((C33358 * p) * cnst5);
    const double C261 =
        (((C16819 + (yAB * C16424)) + (xAB * C13810)) + C2586) + (yCD * C11137);
    const double C14260 = C17204 + (yAB * C17067);
    const double C14417 = C17459 + (yAB * C17059);
    const double C11605 = C14417 + (xAB * C14260);
    const double cnst7282 = (((3 * C17067) * cnst0) -
                             (((C29492 * de) + (C17204 * C43006)) * cnst5)) +
                            C43151;
    const double cnst7284 = C29445 * de;
    const double C50800 = t[254];
    const double C50922 = t[599];
    const double C34590 =
        ((C50800 - ((C34473 * C42823) * cnst1)) - (C50604 * C50752)) +
        (4 * C50922);
    const double C17203 =
        ((4 * C43151) - ((cnst7284 + (C34473 * C43006)) * cnst5)) -
        ((C34590 * p) * cnst5);
    const double C17220 = cnst7282 - ((C17203 * p) * cnst5);
    const double C14269 = C17220 + (yAB * C17083);
    const double cnst7303 = C29987 * de;
    const double C43173 = t[883];
    const double cnst7308 =
        (((3 * C17059) * cnst0) - ((cnst7303 + (C17459 * C43006)) * cnst5)) +
        C43173;
    const double cnst7310 = C32382 * de;
    const double C50832 = t[252];
    const double C50930 = t[597];
    const double C46923 =
        ((C50832 - ((C46416 * C42823) * cnst1)) - ((C47541 * C50682) * cnst9)) +
        (4 * C50930);
    const double cnst7328 =
        ((-(((C34590 * C42818) * cnst1) + ((C46923 * C50676) * cnst9))) * p) *
        cnst5;
    const double C43153 =
        (((4 * C43173) - ((cnst7310 + (C34503 * C43006)) * cnst5)) - cnst7328) *
        p;
    const double C14425 = (cnst7308 - (C43153 * cnst5)) + (yAB * C17075);
    const double C639 = ((C14425 + (xAB * C14269)) + C3072) + (yCD * C11605);
    gy[184] += (1.5 * C261) - (1.5 * C639);
    const double C12307 =
        (C16811 + (xAB * C16556)) + (xAB * (C16556 + (xAB * C18349)));
    const double cnst7339 =
        ((C16819 + (xAB * C16572)) + (xAB * (C16572 + (xAB * C18364)))) + C3801;
    const double C1206 = cnst7339 + (yCD * C12307);
    const double C12385 = C14417 + (yAB * C15173);
    const double C1269 = ((C14425 + (yAB * C15181)) + C3882) + (yCD * C12385);
    gy[40] += (1.5 * C1206) - (1.5 * C1269);
    const double C14102 = t[1028];
    const double C11293 = C14102 + (yAB * C13882);
    const double C51075 = t[1052];
    const double C2748 = C51075 + (yAB * C51020);
    const double C14110 = t[1065];
    const double C387 = ((C14110 + (yAB * C13891)) + C2748) + (yCD * C11293);
    const double C11761 = (C17603 + (zAB * C17204)) + (yAB * C14341);
    const double C37604 =
        -(((C29445 * C42834) * cnst1) + ((C44049 * C53986) * cnst65));
    const double C53061 = C37604 * p;
    const double cnst3364 = t[554];
    const double C30252 =
        ((3 * cnst3364) - ((C30237 * C43006) * cnst5)) - (C53061 * cnst5);
    const double C3234 = (C30252 + (zAB * C29492)) + (yAB * C51137);
    const double cnst7376 = (((3 * C17348) * cnst0) -
                             (((C30252 * de) + (C17603 * C43006)) * cnst5)) +
                            C43179;
    const double cnst7378 = C37604 * de;
    const double cnst7388 =
        ((-(((C34590 * C42834) * cnst1) + ((C46923 * C50683) * cnst9))) * p) *
        cnst5;
    const double cnst7389 =
        (((4 * C43179) - ((cnst7378 + (C34677 * C43006)) * cnst5)) - cnst7388) *
        p;
    const double C17611 = cnst7376 - (cnst7389 * cnst5);
    const double C765 =
        (((C17611 + (zAB * C17220)) + (yAB * C14350)) + C3234) + (yCD * C11761);
    gy[193] += (1.5 * C387) - (1.5 * C765);
    const double C16955 = t[1027];
    const double C18540 = t[457];
    const double C13243 =
        (C16955 + (xAB * C18540)) + (xAB * (C18540 + (xAB * C19069)));
    const double C29044 = t[1051];
    const double C31579 = t[406];
    const double C31841 = t[430];
    const double C4773 =
        (C29044 + (xAB * C31579)) + (xAB * (C31579 + (xAB * C31841)));
    const double C16963 = t[1064];
    const double cnst7403 =
        ((C16963 + (xAB * C18555)) + (xAB * (C18555 + (xAB * C19084)))) + C4773;
    const double C1962 = cnst7403 + (yCD * C13243);
    const double C16033 = t[896];
    const double C13321 = (C17603 + (yAB * C17348)) + (yAB * C16033);
    const double C51563 = t[434];
    const double C4854 = (C30252 + (yAB * C29763)) + (yAB * C51563);
    const double C2025 =
        (((C17611 + (yAB * C17364)) + (yAB * C16042)) + C4854) + (yCD * C13321);
    gy[85] += (1.5 * C1962) - (1.5 * C2025);
    const double C43549 = t[1000];
    const double C43507 =
        (((C43323 - ((cnst7203 + (C38177 * C43010)) * cnst5)) - C43549) * p) *
        cnst5;
    const double C25326 =
        ((1.5 * cnst5727) - ((C25358 * C43005) * cnst5)) - C43507;
    const double C8024 = t[989];
    const double C19657 =
        (C25326 + (zAB * (C8024 - C27807))) + (xAB * (C5467 - C51013));
    const double C340 = C19657 + (xCD * C19692);
    const double C6070 = t[654];
    const double C3199 = C6070 + (xAB * C5926);
    const double C718 = (C3199 - C3124) + (xCD * C20160);
    gz[213] += (1.5 * C340) - (1.5 * C718);
    const double C25135 = C8313 - C28491;
    const double C10291 = t[326];
    const double C21217 = (C25326 + (xAB * C25135)) +
                          (xAB * (C25135 + (xAB * (C10291 - C31679))));
    const double C1600 = C21217 + (xCD * C21252);
    const double C7185 = t[657];
    const double C7186 = t[327];
    const double C4414 = C7185 + (yAB * C7186);
    const double C1663 = (C4414 - C4339) + (xCD * C21330);
    gz[177] += (1.5 * C1600) - (1.5 * C1663);
    const double C50708 = t[616];
    const double C50894 = t[315];
    const double C30965 =
        (4 * C50894) - (((C30754 * C42834) * cnst1) + (C50606 * C50708));
    const double C42946 = t[344];
    const double C26389 =
        ((4 * C42946) - ((C30754 * C43010) * cnst5)) - ((C30965 * p) * cnst5);
    const double cnst2429 = t[346];
    const double C9600 =
        (((3 * cnst2429) - ((C26390 * C43010) * cnst5)) + C42946) -
        ((C26389 * p) * cnst5);
    const double C6385 = C9600 + (zAB * C9328);
    const double C30724 = t[304];
    const double C42958 = C30724 * cnst0;
    const double C44297 = t[615];
    const double C45261 = t[624];
    const double C50906 = t[312];
    const double C44710 = (4 * C50906) - (((C44297 * C42834) * cnst1) +
                                          ((C45261 * C50683) * cnst9));
    const double cnst7480 =
        ((-(((C30965 * C42823) * cnst1) + ((C44710 * C50682) * cnst9))) * p) *
        cnst5;
    const double C30878 = t[625];
    const double cnst3748 = t[633];
    const double C42950 =
        (((2 * cnst3748) - ((C30878 * C43010) * cnst5)) - cnst7480) * p;
    const double cnst2468 = t[359];
    const double C9823 =
        (((3 * cnst2468) - ((C26669 * C43010) * cnst5)) + C42958) -
        (C42950 * cnst5);
    const double C6601 = C9823 + (zAB * C9456);
    const double C3766 = C6601 + (yAB * C6385);
    const double cnst7482 = cnst6351 * (C3766 + (zCD * C20653));
    const double cnst7485 = (cnst6374 * C791) + (cnst6374 * C413);
    gx[107] += cnst7482 - cnst7485;
    gz[101] += cnst7482 - cnst7485;
    const double C403 = (C2794 - C2719) + (xCD * C19770);
    const double C781 = (C3280 - C3205) + (xCD * C20238);
    gz[195] += (1.5 * C403) - (1.5 * C781);
    const double C7690 = t[638];
    const double C4981 = C6601 + (zAB * C7690);
    const double cnst7492 = cnst6351 * (C4981 + (zCD * C21823));
    const double cnst7495 = (cnst6374 * C2051) + (cnst6374 * C1988);
    gx[71] += cnst7492 - cnst7495;
    gz[65] += cnst7492 - cnst7495;
    const double C1978 = (C4819 - C4744) + (xCD * C21720);
    const double C2041 = (C4900 - C4825) + (xCD * C21798);
    gz[87] += (1.5 * C1978) - (1.5 * C2041);
    const double C8121 = t[392];
    const double C5359 = C8121 + (yAB * C7981);
    const double cnst7508 = C32254 * de;
    const double C33078 = t[733];
    const double C43300 = t[858];
    const double C43256 =
        (((C43075 - ((cnst7508 + (C33078 * C43006)) * cnst5)) - C43300) * p) *
        cnst5;
    const double C16795 =
        ((1.5 * cnst5571) - ((C16811 * C43005) * cnst5)) - C43256;
    const double C11119 =
        (C16795 + (yAB * (C7973 - C27807))) + (xAB * (C5359 - C50992));
    const double C254 = C11119 + (xCD * C11137);
    const double C5818 = C8769 + (yAB * C8632);
    const double cnst7532 =
        ((C50814 - ((C29541 * C42818) * cnst1)) - ((C44570 * C50676) * cnst9)) *
        p;
    const double C29449 = t[682];
    const double cnst3884 = t[678];
    const double cnst7534 =
        (((2 * cnst3884) - ((C29449 * C43006) * cnst5)) - (cnst7532 * cnst5)) *
        p;
    const double cnst7535 = cnst7534 * cnst5;
    const double C42922 = t[61];
    const double C8624 = t[686];
    const double cnst2537 = t[380];
    const double C5974 =
        ((((1.5 * cnst2537) - ((C17435 * C43006) * cnst5)) + C42922) -
         cnst7535) +
        (yAB * C8624);
    const double C3083 = C5974 + (xAB * C5818);
    const double C632 = (C3083 - C3043) + (xCD * C11605);
    gy[183] += (1.5 * C254) - (1.5 * C632);
    const double C16524 = C8121 - C28218;
    const double C9913 = t[382];
    const double C12289 =
        (C16795 + (xAB * C16524)) + (xAB * (C16524 + (xAB * (C9913 - C31418))));
    const double C1199 = C12289 + (xCD * C12307);
    const double C6730 = t[794];
    const double C3893 = C5974 + (yAB * C6730);
    const double C1262 = (C3893 - C3853) + (xCD * C12385);
    gy[39] += (1.5 * C1199) - (1.5 * C1262);
    const double C42943 = t[357];
    const double C17939 = -(((C30578 * C43006) + C42943) * cnst5);
    const double C17667 = t[118];
    const double C14773 = C17939 + (zAB * C17667);
    const double C43045 = t[641];
    const double C18218 = (C42946 - (C43006 * cnst3748)) - C43045;
    const double C17802 = t[114];
    const double C14996 = C18218 + (zAB * C17802);
    const double C12202 = C14996 + (yAB * C14773);
    const double cnst1039 = t[119];
    const double C9280 =
        (C42930 - ((C17667 * C43006) * cnst5)) - (p * cnst1039);
    const double C9552 =
        (C42946 - ((C17939 * C43006) * cnst5)) - ((C18218 * p) * cnst5);
    const double C6358 = C9552 + (zAB * C9280);
    const double cnst7566 = C17939 * cnst0;
    const double C29901 = t[640];
    const double C43069 = t[673];
    const double C9799 =
        ((cnst7566 - ((C18218 * C43006) * cnst5)) + C42958) -
        ((((cnst3748 - ((C29901 * C43006) * cnst5)) - C43069) * p) * cnst5);
    const double C9411 = t[121];
    const double C6577 = C9799 + (zAB * C9411);
    const double C3731 = C6577 + (yAB * C6358);
    const double cnst7576 = cnst6351 * (C3731 + (yCD * C12202));
    const double cnst7579 = (cnst6374 * C763) + (cnst6374 * C385);
    gx[103] += cnst7576 - cnst7579;
    gy[100] += cnst7576 - cnst7579;
    const double C380 = (C2759 - C2719) + (xCD * C11293);
    const double C758 = (C3245 - C3205) + (xCD * C11761);
    gy[192] += (1.5 * C380) - (1.5 * C758);
    const double C16085 = t[115];
    const double C13372 = C14996 + (zAB * C16085);
    const double C7666 = t[122];
    const double C4946 = C6577 + (zAB * C7666);
    const double cnst7587 = cnst6351 * (C4946 + (yCD * C13372));
    const double cnst7590 = (cnst6374 * C2023) + (cnst6374 * C1960);
    gx[67] += cnst7587 - cnst7590;
    gy[64] += cnst7587 - cnst7590;
    const double C1955 = (C4784 - C4744) + (xCD * C13243);
    const double C2018 = (C4865 - C4825) + (xCD * C13321);
    gy[84] += (1.5 * C1955) - (1.5 * C2018);
    const double C42939 = t[631];
    const double C26134 = -(((C26118 * C43006) + C42939) * cnst5);
    const double C42944 = t[636];
    const double C26406 = -(((C26390 * C43006) + C42944) * cnst5);
    const double C23233 = C26406 + (zAB * C26134);
    const double C26268 = t[667];
    const double C43047 = t[647];
    const double C23455 =
        ((cnst6630 - ((C26669 * C43006) * cnst5)) - C43047) + (zAB * C26268);
    const double C20662 = C23455 + (yAB * C23233);
    const double res45 = (cnst6351 * (C20662 + (zCD * C12202))) -
                         ((cnst6374 * C751) + (cnst6374 * C392));
    gx[104] += res45;
    gy[101] += res45;
    const double res46 = (cnst6351 * (C20662 + (yCD * C20653))) -
                         ((cnst6374 * C746) + (cnst6374 * C406));
    gx[106] += res46;
    gz[100] += res46;
    const double C26693 = t[173];
    const double C23471 = C26693 + (zAB * C26298);
    const double C20680 = C23471 + (yAB * C23251);
    const double res47 = (cnst6351 * (C20662 + (xCD * C20680))) -
                         ((cnst6374 * C779) + (cnst6374 * C382));
    gz[102] += res47;
    gy[105] += res47;
    const double C24544 = t[668];
    const double C21832 = C23455 + (zAB * C24544);
    const double res48 = (cnst6351 * (C21832 + (zCD * C13372))) -
                         ((cnst6374 * C2011) + (cnst6374 * C1967));
    gx[68] += res48;
    gy[65] += res48;
    const double res49 = (cnst6351 * (C21832 + (yCD * C21823))) -
                         ((cnst6374 * C2006) + (cnst6374 * C1981));
    gx[70] += res49;
    gz[64] += res49;
    const double C24560 = t[167];
    const double C21850 = C23471 + (zAB * C24560);
    const double res50 = (cnst6351 * (C21832 + (xCD * C21850))) -
                         ((cnst6374 * C2039) + (cnst6374 * C1957));
    gz[66] += res50;
    gy[69] += res50;
    const double C50753 = t[150];
    const double C50924 = t[445];
    const double C35974 =
        (4 * C50924) - (((C35770 * C42834) * cnst1) + (C50606 * C50753));
    const double C43197 = t[470];
    const double C26437 =
        ((4 * C43197) - ((C35770 * C43010) * cnst5)) - ((C35974 * p) * cnst5);
    const double C43431 = t[472];
    const double C18051 =
        (((3 * C43431) - ((C26438 * C43010) * cnst5)) + C43197) -
        ((C26437 * p) * cnst5);
    const double C14836 = C18051 + (zAB * C17779);
    const double C35583 = t[134];
    const double C43205 = C35583 * cnst0;
    const double C46655 = t[149];
    const double C47597 = t[156];
    const double C50932 = t[443];
    const double C47058 = (4 * C50932) - (((C46655 * C42834) * cnst1) +
                                          ((C47597 * C50683) * cnst9));
    const double cnst7684 =
        ((-(((C35974 * C42818) * cnst1) + ((C47058 * C50676) * cnst9))) * p) *
        cnst5;
    const double C35800 = t[151];
    const double cnst1115 = t[135];
    const double cnst7686 =
        ((((2 * cnst1115) - ((C35800 * C43010) * cnst5)) - cnst7684) * p) *
        cnst5;
    const double cnst2882 = t[464];
    const double C14980 =
        ((((3 * cnst2882) - ((C26621 * C43010) * cnst5)) + C43205) - cnst7686) +
        (zAB * C17771);
    const double C12193 = C14980 + (xAB * C14836);
    const double cnst7687 = cnst6351 * (C12193 + (zCD * C20602));
    const double cnst7690 = (cnst6374 * C730) + (cnst6374 * C352);
    gy[125] += cnst7687 - cnst7690;
    gz[122] += cnst7687 - cnst7690;
    const double C725 = (C11725 - C3153) + (yCD * C20160);
    const double C347 = (C11257 - C2667) + (yCD * C19692);
    gz[214] += (1.5 * C347) - (1.5 * C725);
    const double C15709 = t[154];
    const double C12973 = C14980 + (zAB * C15709);
    const double cnst7697 = cnst6351 * (C12973 + (zCD * C21382));
    const double cnst7700 = (cnst6374 * C1675) + (cnst6374 * C1612);
    gy[161] += cnst7697 - cnst7700;
    gz[158] += cnst7697 - cnst7700;
    const double C1670 = (C12895 - C4368) + (yCD * C21330);
    const double C1607 = (C12817 - C4287) + (yCD * C21252);
    gz[178] += (1.5 * C1607) - (1.5 * C1670);
    const double C43398 = t[873];
    const double C43561 = t[926];
    const double C43537 =
        (((C43398 - ((cnst7378 + (C39645 * C43010)) * cnst5)) - C43561) * p) *
        cnst5;
    const double C26070 =
        ((1.5 * cnst5694) - ((C26078 * C43006) * cnst5)) - C43537;
    const double C17268 = t[914];
    const double C20229 =
        (C26070 + (zAB * (C17268 - C29492))) + (yAB * (C14377 - C51137));
    const double C788 = C20229 + (yCD * C20238);
    const double C14134 = t[721];
    const double C11335 = C14134 + (yAB * C13918);
    const double C410 = (C11335 - C2748) + (yCD * C19770);
    gz[196] += (1.5 * C410) - (1.5 * C788);
    const double C16069 = t[452];
    const double C21789 =
        (C26070 + (yAB * (C17412 - C29763))) + (yAB * (C16069 - C51563));
    const double C2048 = C21789 + (yCD * C21798);
    const double C16987 = t[720];
    const double C18600 = t[155];
    const double C19129 = t[170];
    const double C13285 =
        (C16987 + (xAB * C18600)) + (xAB * (C18600 + (xAB * C19129)));
    const double C1985 = (C13285 - C4773) + (yCD * C21720);
    gz[88] += (1.5 * C1985) - (1.5 * C2048);
    const double C5782 = C8705 + (yAB * C8568);
    const double C5942 = C8984 + (yAB * C8560);
    const double C3047 = C5942 + (xAB * C5782);
    const double C14224 = C17140 + (yAB * C17003);
    const double C8576 = t[420];
    const double cnst4350 = t[797];
    const double C5950 =
        ((cnst5802 - ((cnst7303 + (C17435 * C43005)) * cnst5)) - cnst4350) +
        (yAB * C8576);
    const double C3056 = C5950 + (xAB * (C14224 - C51116));
    const double C616 = C3056 + (yCD * C3047);
    const double C5323 = C8057 + (yAB * C7913);
    const double C2561 = (C8336 + (yAB * C7905)) + (xAB * C5323);
    const double C16492 = t[737];
    const double C13765 = C16492 + (yAB * C16347);
    const double C43225 =
        ((C50806 - ((C32946 * C42823) * cnst1)) - ((C46708 * C50682) * cnst9)) *
        p;
    const double C42828 =
        (((2 * cnst4078) - ((C33078 * C43005) * cnst5)) - (C43225 * cnst5)) * p;
    const double C43007 = C42828 * cnst5;
    const double cnst2546 = t[386];
    const double C16779 =
        (((1.5 * cnst2546) - ((C8360 * C43005) * cnst5)) + C43126) - C43007;
    const double C11109 = (C16779 + (yAB * C16339)) + (xAB * C13765);
    const double C238 = (C11109 - C2586) + (yCD * C2561);
    gx[181] += (1.5 * C238) - (1.5 * C616);
    const double C3857 = C5942 + (yAB * C6698);
    const double C6706 = t[854];
    const double C3866 = C5950 + (yAB * C6706);
    const double C1246 = C3866 + (yCD * C3857);
    const double C3776 =
        (C8336 + (xAB * C8057)) + (xAB * (C8057 + (xAB * C9853)));
    const double C18289 = t[410];
    const double C12279 =
        (C16779 + (xAB * C16492)) + (xAB * (C16492 + (xAB * C18289)));
    const double C1183 = (C12279 - C3801) + (yCD * C3776);
    gx[37] += (1.5 * C1183) - (1.5 * C1246);
    const double C679 = C3137 + (yCD * C3128);
    const double C301 = (C11187 - C2667) + (yCD * C2642);
    gx[208] += (1.5 * C301) - (1.5 * C679);
    const double C1624 = C4352 + (yCD * C4343);
    const double C1561 = (C12747 - C4287) + (yCD * C4262);
    gx[172] += (1.5 * C1561) - (1.5 * C1624);
    const double cnst995 = t[108];
    const double C17651 =
        (C43181 - ((C17667 * C43005) * cnst5)) - (p * cnst995);
    const double C43277 = t[660];
    const double C9719 = (C43197 - (C43005 * cnst1115)) - C43277;
    const double C17923 =
        (C43197 - ((C17939 * C43005) * cnst5)) - ((C9719 * p) * cnst5);
    const double C14764 = C17923 + (zAB * C17651);
    const double C35741 = t[139];
    const double C43209 = C35741 * cnst0;
    const double C30562 = t[318];
    const double C42954 = C30562 * cnst0;
    const double C31126 = t[305];
    const double C43067 = t[653];
    const double cnst7806 =
        (((C42954 - ((C31126 * C43006) * cnst5)) - C43067) * p) * cnst5;
    const double C17787 = t[125];
    const double C14988 =
        ((C43209 - ((C18218 * C43005) * cnst5)) - cnst7806) + (zAB * C17787);
    const double C12201 = C14988 + (yAB * C14764);
    const double cnst7807 = cnst6351 * (C12201 + (xCD * C12202));
    const double cnst7810 = (cnst6374 * C737) + (cnst6374 * C359);
    gy[99] += cnst7807 - cnst7810;
    gx[102] += cnst7807 - cnst7810;
    const double C742 = (C11733 - C3234) + (yCD * C3209);
    const double C364 = (C11265 - C2748) + (yCD * C2723);
    gx[190] += (1.5 * C364) - (1.5 * C742);
    const double C16077 = t[126];
    const double C13371 = C14988 + (zAB * C16077);
    const double cnst7817 = cnst6351 * (C13371 + (xCD * C13372));
    const double cnst7820 = (cnst6374 * C1997) + (cnst6374 * C1934);
    gy[63] += cnst7817 - cnst7820;
    gx[66] += cnst7817 - cnst7820;
    const double C2002 = (C13293 - C4854) + (yCD * C4829);
    const double C1939 = (C13215 - C4773) + (yCD * C4748);
    gx[82] += (1.5 * C1939) - (1.5 * C2002);
    const double C9256 = t[103];
    const double C6497 = C9719 + (zAB * C9256);
    const double C3642 = C6497 + (xAB * C14773);
    const double C9272 = t[109];
    const double C6505 =
        ((C42954 - ((C9719 * C43006) * cnst5)) - cnst7806) + (zAB * C9272);
    const double C3650 = C6505 + (xAB * C6358);
    const double cnst7833 = cnst6351 * (C3650 + (yCD * C3642));
    const double cnst7836 = (cnst6374 * C700) + (cnst6374 * C322);
    gx[121] += cnst7833 - cnst7836;
    gy[118] += cnst7833 - cnst7836;
    const double C695 = (C3164 - C3124) + (xCD * C11683);
    const double C317 = (C2678 - C2638) + (xCD * C11215);
    gy[210] += (1.5 * C317) - (1.5 * C695);
    const double C7226 = t[104];
    const double C4452 = C6497 + (zAB * C7226);
    const double C7234 = t[110];
    const double C4460 = C6505 + (zAB * C7234);
    const double cnst7844 = cnst6351 * (C4460 + (yCD * C4452));
    const double cnst7847 = (cnst6374 * C1645) + (cnst6374 * C1582);
    gx[157] += cnst7844 - cnst7847;
    gy[154] += cnst7844 - cnst7847;
    const double C1640 = (C4379 - C4339) + (xCD * C12853);
    const double C1577 = (C4298 - C4258) + (xCD * C12775);
    gy[174] += (1.5 * C1577) - (1.5 * C1640);
    const double C26126 = t[662];
    const double cnst4004 = t[709];
    const double C23383 =
        ((C43454 - ((C26621 * C43005) * cnst5)) - cnst4004) + (zAB * C26126);
    const double C20584 = C23383 + (xAB * C23233);
    const double res51 = (cnst6351 * (C20584 + (zCD * C3642))) -
                         ((cnst6374 * C688) + (cnst6374 * C329));
    gy[119] += res51;
    gx[122] += res51;
    const double res52 = (cnst6351 * (C20584 + (xCD * C20602))) -
                         ((cnst6374 * C716) + (cnst6374 * C319));
    gy[123] += res52;
    gz[120] += res52;
    const double C26597 = t[620];
    const double C23375 = C26597 + (zAB * C26110);
    const double C20575 = C23375 + (xAB * C23224);
    const double res53 = (cnst6351 * (C20584 + (yCD * C20575))) -
                         ((cnst6374 * C683) + (cnst6374 * C343));
    gz[118] += res53;
    gx[124] += res53;
    const double C24112 = t[663];
    const double C21364 = C23383 + (zAB * C24112);
    const double res54 = (cnst6351 * (C21364 + (zCD * C4452))) -
                         ((cnst6374 * C1633) + (cnst6374 * C1589));
    gy[155] += res54;
    gx[158] += res54;
    const double res55 = (cnst6351 * (C21364 + (xCD * C21382))) -
                         ((cnst6374 * C1661) + (cnst6374 * C1579));
    gy[159] += res55;
    gz[156] += res55;
    const double C24104 = t[612];
    const double C21355 = C23375 + (zAB * C24104);
    const double res56 = (cnst6351 * (C21364 + (yCD * C21355))) -
                         ((cnst6374 * C1628) + (cnst6374 * C1603));
    gz[154] += res56;
    gx[160] += res56;
    const double C53098 = C30798 * cnst0;
    const double C30399 = t[335];
    const double C32866 = t[333];
    const double C30459 =
        ((C32866 * cnst5) - ((C30399 * C43010) * cnst5)) - (C50600 * C53098);
    const double C30664 = t[373];
    const double C51240 = C30664 + (yAB * C30459);
    const double C30444 = t[351];
    const double C31066 = t[363];
    const double C3585 = (C31066 + (yAB * C30444)) + (xAB * C51240);
    const double C17877 = t[474];
    const double C14737 = C17877 + (yAB * (C26182 - C30459));
    const double C18114 = t[465];
    const double C12090 = (C18114 + (yAB * (C26174 - C30444))) + (xAB * C14737);
    const double cnst7903 = cnst6351 * ((C3585 + C12090) + (yCD * C20524));
    const double cnst7906 = (cnst6374 * C641) + (cnst6374 * C263);
    gz[94] += cnst7903 - cnst7906;
    gy[97] += cnst7903 - cnst7906;
    const double C646 = (C20064 - C3099) + (zCD * C11605);
    const double C268 = (C19596 - C2613) + (zCD * C11137);
    gy[185] += (1.5 * C268) - (1.5 * C646);
    const double C51374 = t[1017];
    const double C51375 = t[887];
    const double C3990 = C51374 + (zAB * C51375);
    const double C15267 = t[466];
    const double C23710 = t[242];
    const double C12480 = C15267 + (zAB * (C23710 - C51375));
    const double cnst7914 = cnst6351 * ((C3990 + C12480) + (yCD * C20914));
    const double cnst7917 = (cnst6374 * C1271) + (cnst6374 * C1208);
    gz[22] += cnst7914 - cnst7917;
    gy[25] += cnst7914 - cnst7917;
    const double C1276 = (C20844 - C3909) + (zCD * C12385);
    const double C1213 = (C20766 - C3828) + (zCD * C12307);
    gy[41] += (1.5 * C1213) - (1.5 * C1276);
    const double C772 = (C20220 - C3261) + (zCD * C11761);
    const double C394 = (C19752 - C2775) + (zCD * C11293);
    gy[194] += (1.5 * C394) - (1.5 * C772);
    const double C2032 = (C21780 - C4881) + (zCD * C13321);
    const double C1969 = (C21702 - C4800) + (zCD * C13243);
    gy[86] += (1.5 * C1969) - (1.5 * C2032);
    const double C23134 = C26238 + (yAB * C26102);
    const double C9240 = t[353];
    const double C9639 = t[365];
    const double C3551 = (C9639 + (yAB * C9240)) + (xAB * (C23134 - C51240));
    const double cnst7934 = cnst6351 * ((C3585 + C3551) + (xCD * C20497));
    const double cnst7937 = (cnst6374 * C613) + (cnst6374 * C235);
    gz[90] += cnst7934 - cnst7937;
    gx[96] += cnst7934 - cnst7937;
    const double C623 = (C20028 - C3099) + (zCD * C3047);
    const double C245 = (C19560 - C2613) + (zCD * C2561);
    gx[182] += (1.5 * C245) - (1.5 * C623);
    const double C23665 = t[266];
    const double C6789 = t[366];
    const double C3956 = C6789 + (zAB * (C23665 - C51375));
    const double cnst7944 = cnst6351 * ((C3990 + C3956) + (xCD * C20887));
    const double cnst7947 = (cnst6374 * C1243) + (cnst6374 * C1180);
    gz[18] += cnst7944 - cnst7947;
    gx[24] += cnst7944 - cnst7947;
    const double C1253 = (C20808 - C3909) + (zCD * C3857);
    const double C1190 = (C20730 - C3828) + (zCD * C3776);
    gx[38] += (1.5 * C1190) - (1.5 * C1253);
    const double C686 = (C20106 - C3180) + (zCD * C3128);
    const double C308 = (C19638 - C2694) + (zCD * C2642);
    gx[209] += (1.5 * C308) - (1.5 * C686);
    const double C1631 = (C21276 - C4395) + (zCD * C4343);
    const double C1568 = (C21198 - C4314) + (zCD * C4262);
    gx[173] += (1.5 * C1568) - (1.5 * C1631);
    const double C23152 = C26268 + (yAB * C26134);
    const double C26533 = t[665];
    const double C20506 = (C26533 + (yAB * C26126)) + (xAB * C23152);
    const double res57 = (cnst6351 * (C20506 + (yCD * C20497))) -
                         ((cnst6374 * C658) + (cnst6374 * C280));
    gz[91] += res57;
    gx[97] += res57;
    const double res58 = (cnst6351 * (C20506 + (xCD * C20524))) -
                         ((cnst6374 * C653) + (cnst6374 * C275));
    gz[93] += res58;
    gy[96] += res58;
    const double C14692 = C17802 + (yAB * C17667);
    const double C18074 = t[105];
    const double C12046 = (C18074 + (yAB * C9256)) + (xAB * C14692);
    const double res59 = (cnst6351 * (C20506 + (zCD * C12046))) -
                         ((cnst6374 * C625) + (cnst6374 * C266));
    gx[95] += res59;
    gy[92] += res59;
    const double C23682 = t[666];
    const double C23683 = t[48];
    const double C20896 = C23682 + (zAB * C23683);
    const double res60 = (cnst6351 * (C20896 + (yCD * C20887))) -
                         ((cnst6374 * C1288) + (cnst6374 * C1225));
    gz[19] += res60;
    gx[25] += res60;
    const double res61 = (cnst6351 * (C20896 + (xCD * C20914))) -
                         ((cnst6374 * C1283) + (cnst6374 * C1220));
    gz[21] += res61;
    gy[24] += res61;
    const double C15222 = t[106];
    const double C15223 = t[28];
    const double C12436 = C15222 + (zAB * C15223);
    const double res62 = (cnst6351 * (C20896 + (zCD * C12436))) -
                         ((cnst6374 * C1255) + (cnst6374 * C1211));
    gx[23] += res62;
    gy[20] += res62;
    const double cnst8000 = (cnst6374 * C676) + (cnst6374 * C298);
    const double C54020 = t[510];
    const double C30782 =
        (3 * C54020) - (((C30798 * C42834) * cnst1) + (C50606 * C53989));
    const double C53097 = t[509];
    const double C30860 =
        ((3 * C53097) - ((C30798 * C43010) * cnst5)) - ((C30782 * p) * cnst5);
    const double C51261 = C30860 + (zAB * C30459);
    const double C44293 = t[159];
    const double C32661 =
        -(((C30782 * C42818) * cnst1) + ((C44293 * C53981) * cnst65));
    const double C53074 = C32661 * p;
    const double cnst3478 = t[579];
    const double C31200 =
        ((3 * cnst3478) - ((C31169 * C43010) * cnst5)) - (C53074 * cnst5);
    const double C51297 = C31200 + (zAB * C30444);
    const double C3666 = C51297 + (xAB * C51261);
    const double cnst8028 = C31200 * de;
    const double cnst4319 = t[790];
    const double C6489 =
        ((cnst6630 - ((cnst8028 + (C26597 * C43005)) * cnst5)) - cnst4319) +
        (zAB * C9240);
    const double C3632 = C6489 + (xAB * (C23215 - C51261));
    const double cnst8033 = cnst6351 * ((C3666 + C3632) + (xCD * C20575));
    gz[117] += cnst8033 - cnst8000;
    gx[123] += cnst8033 - cnst8000;
    const double cnst8036 = (cnst6374 * C1621) + (cnst6374 * C1558);
    const double C4476 = C51297 + (zAB * C51480);
    const double C7218 = t[354];
    const double C4442 = C6489 + (zAB * C7218);
    const double cnst8040 = cnst6351 * ((C4476 + C4442) + (xCD * C21355));
    gz[153] += cnst8040 - cnst8036;
    gx[159] += cnst8040 - cnst8036;
    const double C233 = C11109 + (xCD * C2589);
    const double cnst8042 = 1.5 * C233;
    const double C611 = (C3072 + C3056) + (xCD * C11578);
    const double cnst8044 = 1.5 * C611;
    gy[180] += cnst8042 - cnst8044;
    gx[183] += cnst8042 - cnst8044;
    const double C1178 = C12279 + (xCD * C3804);
    const double cnst8046 = 1.5 * C1178;
    const double C1241 = (C3882 + C3866) + (xCD * C12358);
    const double cnst8048 = 1.5 * C1241;
    gy[36] += cnst8046 - cnst8048;
    gx[39] += cnst8046 - cnst8048;
    const double cnst8051 = (cnst6374 * C767) + (cnst6374 * C389);
    const double C37676 =
        -(((C30782 * C42823) * cnst1) + ((C44293 * C53984) * cnst65));
    const double C53075 = C37676 * p;
    const double cnst3155 = t[515];
    const double C31332 =
        ((3 * cnst3155) - ((C31302 * C43010) * cnst5)) - (C53075 * cnst5);
    const double C51315 = C31332 + (zAB * C30664);
    const double C3747 = C51315 + (yAB * C51261);
    const double cnst8067 = C31332 * de;
    const double cnst4458 = t[833];
    const double C15036 =
        ((C43454 - ((cnst8067 + (C26693 * C43006)) * cnst5)) - cnst4458) +
        (zAB * C17877);
    const double C12246 = C15036 + (yAB * (C23260 - C51261));
    const double cnst8072 = cnst6351 * ((C3747 + C12246) + (yCD * C20680));
    gz[103] += cnst8072 - cnst8051;
    gy[106] += cnst8072 - cnst8051;
    const double cnst8075 = (cnst6374 * C2027) + (cnst6374 * C1964);
    const double C4962 = C51315 + (zAB * C51588);
    const double C16125 = t[475];
    const double C13416 = C15036 + (zAB * C16125);
    const double cnst8079 = cnst6351 * ((C4962 + C13416) + (yCD * C21850));
    gz[67] += cnst8079 - cnst8075;
    gy[70] += cnst8079 - cnst8075;
    const double C637 = C3083 + (yCD * C11578);
    const double cnst8081 = 1.5 * C637;
    const double C259 = (C2557 + C11119) + (yCD * C2589);
    const double cnst8083 = 1.5 * C259;
    gx[184] += cnst8083 - cnst8081;
    gy[181] += cnst8083 - cnst8081;
    const double C1267 = C3893 + (yCD * C12358);
    const double cnst8085 = 1.5 * C1267;
    const double C1204 = (C3772 + C12289) + (yCD * C3804);
    const double cnst8087 = 1.5 * C1204;
    gx[40] += cnst8087 - cnst8085;
    gy[37] += cnst8087 - cnst8085;
    const double cnst8089 = C30798 * de;
    const double C43194 = t[165];
    const double C17987 = -(((cnst8089 + (C35599 * C43006)) + C43194) * cnst5);
    const double C17715 = t[608];
    const double C14800 = C17987 + (zAB * C17715);
    const double C43203 = t[143];
    const double C18170 = -(((cnst5602 + (C35583 * C43006)) + C43203) * cnst5);
    const double C17707 = t[455];
    const double C14948 = C18170 + (zAB * C17707);
    const double C12151 = C14948 + (xAB * C14800);
    gy[122] += (cnst6351 * ((C20610 - C3666) + (zCD * C12151))) -
               ((cnst6374 * C709) + (cnst6374 * C331));
    const double C15677 = t[456];
    const double C12931 = C14948 + (zAB * C15677);
    gy[158] += (cnst6351 * ((C21390 - C4476) + (zCD * C12931))) -
               ((cnst6374 * C1654) + (cnst6374 * C1591));
    const double C40566 = t[75];
    const double cnst3203 = t[525];
    const double C26214 =
        ((C40566 * cnst5) - ((cnst3203 + (C40367 * C43010)) * cnst5)) -
        (C50600 * C43445);
    const double C23197 = C26343 + (yAB * C26214);
    const double C20550 = (C26573 + (yAB * C26206)) + (xAB * C23197);
    const double C53071 = t[370];
    const double C30429 = -(((C30399 * C43006) + C53071) * cnst5);
    const double C30649 = t[603];
    const double C51233 = C30649 + (yAB * C30429);
    const double C30414 = t[577];
    const double C31051 = t[581];
    const double C3558 = (C31051 + (yAB * C30414)) + (xAB * C51233);
    gz[97] += (cnst6351 * ((C12115 - C3558) + (yCD * C20550))) -
              ((cnst6374 * C662) + (cnst6374 * C284));
    const double C23727 = t[824];
    const double C23728 = t[1004];
    const double C20940 = C23727 + (zAB * C23728);
    const double C51367 = t[582];
    const double C51368 = t[407];
    const double C3963 = C51367 + (zAB * C51368);
    gz[25] += (cnst6351 * ((C12505 - C3963) + (yCD * C20940))) -
              ((cnst6374 * C1292) + (cnst6374 * C1229));
    const double C415 = C11335 + (zCD * C19744);
    const double cnst8139 = 1.5 * C415;
    const double C793 = (C3234 + C20229) + (zCD * C11787);
    const double cnst8141 = 1.5 * C793;
    gy[197] += cnst8139 - cnst8141;
    gz[194] += cnst8139 - cnst8141;
    const double C1990 = C13285 + (zCD * C21694);
    const double cnst8143 = 1.5 * C1990;
    const double C2053 = (C4854 + C21789) + (zCD * C13347);
    const double cnst8145 = 1.5 * C2053;
    gy[89] += cnst8143 - cnst8145;
    gz[86] += cnst8143 - cnst8145;
    const double C42940 = t[323];
    const double C9488 = -(((cnst8089 + (C30578 * C43005)) + C42940) * cnst5);
    const double C9216 = t[526];
    const double C6322 = C9488 + (zAB * C9216);
    const double C42952 = t[306];
    const double C9767 = -(((cnst5670 + (C30724 * C43005)) + C42952) * cnst5);
    const double C9351 = t[368];
    const double C6545 = C9767 + (zAB * C9351);
    const double C3695 = C6545 + (yAB * C6322);
    gx[101] += (cnst6351 * ((C20652 - C3747) + (zCD * C3695))) -
               ((cnst6374 * C749) + (cnst6374 * C371));
    const double C7634 = t[369];
    const double C4910 = C6545 + (zAB * C7634);
    gx[65] += (cnst6351 * ((C21822 - C4962) + (zCD * C4910))) -
              ((cnst6374 * C2009) + (cnst6374 * C1946));
    const double C53069 = t[342];
    const double C30368 = -(((C30399 * C43005) + C53069) * cnst5);
    const double C30619 = t[542];
    const double C51226 = C30619 + (yAB * C30368);
    const double C30353 = t[512];
    const double C31020 = t[516];
    const double C3529 = (C31020 + (yAB * C30353)) + (xAB * C51226);
    gz[96] += (cnst6351 * ((C3604 - C3529) + (xCD * C20550))) -
              ((cnst6374 * C655) + (cnst6374 * C277));
    const double C51360 = t[517];
    const double C51361 = t[551];
    const double C3934 = C51360 + (zAB * C51361);
    gz[24] += (cnst6351 * ((C4009 - C3934) + (xCD * C20940))) -
              ((cnst6374 * C1285) + (cnst6374 * C1222));
    const double C728 = C3199 + (zCD * C20107);
    const double cnst8186 = 1.5 * C728;
    const double C350 = (C2638 + C19657) + (zCD * C2697);
    const double cnst8188 = 1.5 * C350;
    gx[215] += cnst8188 - cnst8186;
    gz[209] += cnst8188 - cnst8186;
    const double C1673 = C4414 + (zCD * C21277);
    const double cnst8190 = 1.5 * C1673;
    const double C1610 = (C4258 + C21217) + (zCD * C4317);
    const double cnst8192 = 1.5 * C1610;
    gx[179] += cnst8192 - cnst8190;
    gz[173] += cnst8192 - cnst8190;
    const double C5314 = C8041 + (yAB * C7896);
    const double C42875 = t[559];
    const double cnst8204 =
        (((3 * C8057) * cnst0) - (((C28746 * de) + (C8336 * C43005)) * cnst5)) +
        C42875;
    const double cnst8215 =
        ((-(((C27845 * C42823) * cnst1) + ((C44352 * C50682) * cnst9))) * p) *
        cnst5;
    const double cnst8216 =
        (((4 * C42875) - ((cnst7508 + (C27985 * C43005)) * cnst5)) - cnst8215) *
        p;
    const double C8328 = cnst8204 - (cnst8216 * cnst5);
    const double C231 =
        (((C8328 + (yAB * C7888)) + (xAB * C5314)) + C2557) + (xCD * C2561);
    const double C5773 = C8689 + (yAB * C8552);
    const double cnst8230 =
        ((C8705 * cnst0) - (((C29956 * de) + (C8984 * C43005)) * cnst5)) +
        C42922;
    const double C28331 = t[389];
    const double C44441 = t[394];
    const double C50810 = t[772];
    const double cnst2559 = t[387];
    const double C32093 =
        ((C50810 - ((C28331 * C42818) * cnst1)) - ((C44441 * C50676) * cnst9)) +
        ((C29269 - cnst2559) * cnst1);
    const double C29960 =
        (cnst3884 - ((cnst5578 + (C28331 * C43005)) * cnst5)) -
        ((C32093 * p) * cnst5);
    const double C5934 = (cnst8230 - ((C29960 * p) * cnst5)) + (yAB * C8544);
    const double C609 = ((C5934 + (xAB * C5773)) + C3043) + (xCD * C3047);
    gx[180] += (1.5 * C231) - (1.5 * C609);
    const double C1176 =
        (((C8328 + (xAB * C8041)) + (xAB * (C8041 + (xAB * C9838)))) + C3772) +
        (xCD * C3776);
    const double C1239 = ((C5934 + (yAB * C6690)) + C3853) + (xCD * C3857);
    gx[36] += (1.5 * C1176) - (1.5 * C1239);
    const double C33768 = t[659];
    const double C43307 = t[713];
    const double C18138 =
        ((cnst7566 - ((C9719 * C43005) * cnst5)) + C43205) -
        ((((cnst1115 - ((C33768 * C43005) * cnst5)) - C43307) * p) * cnst5);
    const double C17643 = t[228];
    const double C14916 = C18138 + (zAB * C17643);
    const double C12123 = C14916 + (xAB * C14764);
    const double cnst8269 = cnst6351 * (C12123 + (xCD * C3642));
    const double cnst8272 = (cnst6374 * C674) + (cnst6374 * C296);
    gy[117] += cnst8269 - cnst8272;
    gx[120] += cnst8269 - cnst8272;
    const double C15645 = t[229];
    const double C12903 = C14916 + (zAB * C15645);
    const double cnst8275 = cnst6351 * (C12903 + (xCD * C4452));
    const double cnst8278 = (cnst6374 * C1619) + (cnst6374 * C1556);
    gy[153] += cnst8275 - cnst8278;
    gx[156] += cnst8275 - cnst8278;
    const double C43472 = t[38];
    const double cnst3164 = t[519];
    const double cnst8285 =
        ((C43472 - ((cnst3164 + (C40566 * C43010)) * cnst5)) -
         (C50600 * C43429)) *
        cnst5;
    const double C43444 = C40738 * cnst0;
    const double C26486 =
        ((3 * C43429) - ((cnst8089 + (C40567 * C43010)) * cnst5)) -
        (C50600 * C43444);
    const double C26230 =
        ((cnst8285 - (((C30459 * de) + (C26214 * C43010)) * cnst5)) + C43429) -
        ((C26486 * p) * cnst5);
    const double C23206 = C26358 + (yAB * C26230);
    const double C1047 =
        (((C26581 + (yAB * C26222)) + (xAB * C23206)) + C3585) + (zCD * C20550);
    gz[98] += (cnst6351 * C1047) - ((cnst6374 * C669) + (cnst6374 * C291));
    const double C23737 = t[1070];
    gz[26] +=
        (cnst6351 * (((C23736 + (zAB * C23737)) + C3990) + (zCD * C20940))) -
        ((cnst6374 * C1299) + (cnst6374 * C1236));
    const double C23278 = C26486 + (zAB * C26214);
    const double C23423 = C26645 + (zAB * C26206);
    const double C20628 = C23423 + (xAB * C23278);
    const double cnst8327 = (((3 * C26214) * cnst0) -
                             (((C30860 * de) + (C26486 * C43010)) * cnst5)) +
                            C43445;
    const double cnst8329 = C30782 * de;
    const double C50804 = t[160];
    const double C50940 = t[1074];
    const double C40942 =
        ((C50804 - ((C40738 * C42834) * cnst1)) - (C50606 * C50774)) +
        (4 * C50940);
    const double C26485 =
        ((4 * C43445) - ((cnst8329 + (C40738 * C43010)) * cnst5)) -
        ((C40942 * p) * cnst5);
    const double C26502 = cnst8327 - ((C26485 * p) * cnst5);
    const double C23287 = C26502 + (zAB * C26230);
    const double cnst8352 =
        (((3 * C26206) * cnst0) - ((cnst8028 + (C26645 * C43010)) * cnst5)) +
        C43453;
    const double cnst8354 = C32661 * de;
    const double C50834 = t[158];
    const double C50948 = t[1071];
    const double C49382 =
        ((C50834 - ((C48981 * C42834) * cnst1)) - ((C49918 * C50683) * cnst9)) +
        (4 * C50948);
    const double cnst8372 =
        ((-(((C40942 * C42818) * cnst1) + ((C49382 * C50676) * cnst9))) * p) *
        cnst5;
    const double C43447 =
        (((4 * C43453) - ((cnst8354 + (C40768 * C43010)) * cnst5)) - cnst8372) *
        p;
    const double C23431 = (cnst8352 - (C43447 * cnst5)) + (zAB * C26222);
    gz[125] +=
        (cnst6351 * (((C23431 + (xAB * C23287)) + C3666) + (zCD * C20628))) -
        ((cnst6374 * C732) + (cnst6374 * C354));
    const double C21408 = C23423 + (zAB * C24152);
    gz[161] +=
        (cnst6351 * (((C23431 + (zAB * C24160)) + C4476) + (zCD * C21408))) -
        ((cnst6374 * C1677) + (cnst6374 * C1614));
    const double C23495 = C26717 + (zAB * C26343);
    const double C20706 = C23495 + (yAB * C23278);
    const double cnst8398 =
        (((3 * C26343) * cnst0) - ((cnst8067 + (C26717 * C43010)) * cnst5)) +
        C43457;
    const double cnst8400 = C37676 * de;
    const double cnst8411 =
        ((-(((C40942 * C42823) * cnst1) + ((C49382 * C50682) * cnst9))) * p) *
        cnst5;
    const double C43449 =
        (((4 * C43457) - ((cnst8400 + (C40855 * C43010)) * cnst5)) - cnst8411) *
        p;
    const double C23503 = (cnst8398 - (C43449 * cnst5)) + (zAB * C26358);
    gz[107] +=
        (cnst6351 * (((C23503 + (yAB * C23287)) + C3747) + (zCD * C20706))) -
        ((cnst6374 * C795) + (cnst6374 * C417));
    const double C21876 = C23495 + (zAB * C24584);
    gz[71] +=
        (cnst6351 * (((C23503 + (zAB * C24592)) + C4962) + (zCD * C21876))) -
        ((cnst6374 * C2055) + (cnst6374 * C1992));
    const double C53072 = t[350];
    const double C30767 = -(((C30798 * C43005) + C53072) * cnst5);
    const double C51247 = C30767 + (zAB * C30368);
    const double C53076 = t[362];
    const double C31286 = -(((C31302 * C43005) + C53076) * cnst5);
    const double C51303 = C31286 + (zAB * C30619);
    const double C3691 = C51303 + (yAB * C51247);
    const double C9200 =
        (C42930 - (((C30368 * de) + (C9216 * C43005)) * cnst5)) -
        (p * cnst5387);
    const double C43029 = t[330];
    const double C9695 =
        (C42946 - ((cnst5602 + (C30562 * C43005)) * cnst5)) - C43029;
    const double C9472 =
        (C42946 - (((C30767 * de) + (C9488 * C43005)) * cnst5)) -
        ((C9695 * p) * cnst5);
    const double C6313 = C9472 + (zAB * C9200);
    const double C43060 = t[320];
    const double cnst8466 =
        (((C42958 - ((cnst5633 + (C31126 * C43005)) * cnst5)) - C43060) * p) *
        cnst5;
    const double C9336 = t[547];
    const double C6537 =
        ((C42958 - (((C31286 * de) + (C9767 * C43005)) * cnst5)) - cnst8466) +
        (zAB * C9336);
    gx[99] += (cnst6351 * (((C6537 + (yAB * C6313)) + C3691) + (xCD * C3695))) -
              ((cnst6374 * C735) + (cnst6374 * C357));
    const double C51576 = t[543];
    const double C4906 = C51303 + (zAB * C51576);
    const double C7626 = t[548];
    gx[63] += (cnst6351 * (((C6537 + (zAB * C7626)) + C4906) + (xCD * C4910))) -
              ((cnst6374 * C1995) + (cnst6374 * C1932));
    const double C53073 = t[372];
    const double C30829 = -(((C30798 * C43006) + C53073) * cnst5);
    const double C51254 = C30829 + (zAB * C30429);
    const double C31184 = -(((C31169 * C43006) + C53076) * cnst5);
    const double C51291 = C31184 + (zAB * C30414);
    const double C3639 = C51291 + (xAB * C51254);
    const double C17731 =
        (C43181 - (((C30429 * de) + (C17715 * C43006)) * cnst5)) -
        (p * cnst5534);
    const double C43293 = t[449];
    const double C18242 =
        (C43197 - ((cnst5670 + (C35741 * C43006)) * cnst5)) - C43293;
    const double C18003 =
        (C43197 - (((C30829 * de) + (C17987 * C43006)) * cnst5)) -
        ((C18242 * p) * cnst5);
    const double C14809 = C18003 + (zAB * C17731);
    const double C36131 = t[142];
    const double C43315 = t[447];
    const double cnst8519 =
        (((C43205 - ((cnst5633 + (C36131 * C43006)) * cnst5)) - C43315) * p) *
        cnst5;
    const double C17723 = t[585];
    const double C14956 =
        ((C43205 - (((C31184 * de) + (C18170 * C43006)) * cnst5)) - cnst8519) +
        (zAB * C17723);
    gy[121] +=
        (cnst6351 * (((C14956 + (xAB * C14809)) + C3639) + (yCD * C12151))) -
        ((cnst6374 * C702) + (cnst6374 * C324));
    const double C51474 = t[578];
    const double C4449 = C51291 + (zAB * C51474);
    const double C15685 = t[586];
    gy[157] +=
        (cnst6351 * (((C14956 + (zAB * C15685)) + C4449) + (yCD * C12931))) -
        ((cnst6374 * C1647) + (cnst6374 * C1584));
    const double C6473 = C9695 + (zAB * C9208);
    const double C3614 = C6473 + (xAB * C6322);
    const double C31153 = (C53098 - ((C31169 * C43005) * cnst5)) - C53086;
    const double C51285 = C31153 + (zAB * C30353);
    const double C3610 = C51285 + (xAB * C51247);
    const double cnst8549 =
        ((C9488 * cnst0) - (((C31153 * de) + (C9695 * C43005)) * cnst5)) +
        C42954;
    const double C28691 = t[319];
    const double C44527 = t[314];
    const double C50812 = t[719];
    const double cnst2303 = t[316];
    const double C32198 =
        ((C50812 - ((C28691 * C42818) * cnst1)) - ((C44527 * C50676) * cnst9)) +
        ((C30562 - cnst2303) * cnst1);
    const double cnst3677 = t[614];
    const double C31157 =
        (cnst3677 - ((cnst5734 + (C28691 * C43005)) * cnst5)) -
        ((C32198 * p) * cnst5);
    const double C9192 = t[532];
    const double C6465 = (cnst8549 - ((C31157 * p) * cnst5)) + (zAB * C9192);
    gx[117] +=
        (cnst6351 * (((C6465 + (xAB * C6313)) + C3610) + (xCD * C3614))) -
        ((cnst6374 * C672) + (cnst6374 * C294));
    const double C4424 = C6473 + (zAB * C7202);
    const double C51468 = t[513];
    const double C4420 = C51285 + (zAB * C51468);
    gx[153] +=
        (cnst6351 * (((C6465 + (zAB * C7194)) + C4420) + (xCD * C4424))) -
        ((cnst6374 * C1617) + (cnst6374 * C1554));
    const double C14719 = C17847 + (yAB * C17715);
    const double C18098 = t[458];
    const double C12073 = (C18098 + (yAB * C17707)) + (xAB * C14719);
    const double C17862 = t[610];
    const double C14728 = C17862 + (yAB * C17731);
    const double C18106 = t[601];
    const double C1017 =
        (((C18106 + (yAB * C17723)) + (xAB * C14728)) + C3558) + (yCD * C12073);
    gy[94] += (cnst6351 * C1017) - ((cnst6374 * C639) + (cnst6374 * C261));
    const double C15249 = t[459];
    const double C15250 = t[881];
    const double C12463 = C15249 + (zAB * C15250);
    const double C15258 = t[602];
    gy[22] +=
        (cnst6351 * (((C15258 + (zAB * C15259)) + C3963) + (yCD * C12463))) -
        ((cnst6374 * C1269) + (cnst6374 * C1206));
    const double C15020 = C18242 + (zAB * C17847);
    const double C12229 = C15020 + (yAB * C14800);
    const double C31317 = (C53098 - ((C31302 * C43006) * cnst5)) - C53093;
    const double C51309 = C31317 + (zAB * C30649);
    const double C3720 = C51309 + (yAB * C51254);
    const double cnst8613 =
        ((C17987 * cnst0) - (((C31317 * de) + (C18242 * C43006)) * cnst5)) +
        C43209;
    const double C34942 = t[446];
    const double C47004 = t[444];
    const double C50816 = t[652];
    const double cnst1166 = t[141];
    const double C37508 =
        ((C50816 - ((C34942 * C42823) * cnst1)) - ((C47004 * C50682) * cnst9)) +
        ((C35741 - cnst1166) * cnst1);
    const double cnst1313 = t[171];
    const double C36361 =
        (cnst1313 - ((cnst5701 + (C34942 * C43006)) * cnst5)) -
        ((C37508 * p) * cnst5);
    const double C15028 = (cnst8613 - ((C36361 * p) * cnst5)) + (zAB * C17862);
    gy[103] +=
        (cnst6351 * (((C15028 + (yAB * C14809)) + C3720) + (yCD * C12229))) -
        ((cnst6374 * C765) + (cnst6374 * C387));
    const double C13399 = C15020 + (zAB * C16109);
    const double C51582 = t[604];
    const double C4935 = C51309 + (zAB * C51582);
    gy[67] +=
        (cnst6351 * (((C15028 + (zAB * C16117)) + C4935) + (yCD * C13399))) -
        ((cnst6374 * C2025) + (cnst6374 * C1962));
    const double C45257 = t[157];
    const double C54027 = t[651];
    const double C44706 = (4 * C54027) - (((C44293 * C42834) * cnst1) +
                                          ((C45257 * C53986) * cnst65));
    const double C50818 = (C44706 * C50596) * cnst32;
    const double cnst8665 =
        ((C50818 - ((C30965 * C42818) * cnst1)) - ((C44710 * C50676) * cnst9)) *
        p;
    const double C30786 = t[618];
    const double cnst8667 =
        (((2 * cnst3677) - ((C30786 * C43010) * cnst5)) - (cnst8665 * cnst5)) *
        p;
    const double cnst8668 = cnst8667 * cnst5;
    const double cnst3839 = t[664];
    const double C6529 =
        ((((3 * cnst3839) - ((C26597 * C43010) * cnst5)) + C42954) - cnst8668) +
        (zAB * C9320);
    const double C3685 = C6529 + (xAB * C6385);
    gz[123] += (cnst6351 * ((C3685 - C3610) + (xCD * C20628))) -
               ((cnst6374 * C718) + (cnst6374 * C340));
    const double C7258 = t[623];
    const double C4495 = C6529 + (zAB * C7258);
    gz[159] += (cnst6351 * ((C4495 - C4420) + (xCD * C21408))) -
               ((cnst6374 * C1663) + (cnst6374 * C1600));
    gz[105] += (cnst6351 * ((C3766 - C3691) + (xCD * C20706))) -
               ((cnst6374 * C781) + (cnst6374 * C403));
    gz[69] += (cnst6351 * ((C4981 - C4906) + (xCD * C21876))) -
              ((cnst6374 * C2041) + (cnst6374 * C1978));
    const double C6277 = C9411 + (yAB * C9280);
    const double C9655 = t[112];
    const double C3569 = (C9655 + (yAB * C9272)) + (xAB * C6277);
    gy[93] += (cnst6351 * ((C3569 - C3529) + (xCD * C12073))) -
              ((cnst6374 * C632) + (cnst6374 * C254));
    const double C6807 = t[113];
    const double C6808 = t[383];
    const double C3974 = C6807 + (zAB * C6808);
    gy[21] += (cnst6351 * ((C3974 - C3934) + (xCD * C12463))) -
              ((cnst6374 * C1262) + (cnst6374 * C1199));
    gy[102] += (cnst6351 * ((C3731 - C3691) + (xCD * C12229))) -
               ((cnst6374 * C758) + (cnst6374 * C380));
    gy[66] += (cnst6351 * ((C4946 - C4906) + (xCD * C13399))) -
              ((cnst6374 * C2018) + (cnst6374 * C1955));
    gz[124] += (cnst6351 * ((C12193 - C3639) + (yCD * C20628))) -
               ((cnst6374 * C725) + (cnst6374 * C347));
    gz[160] += (cnst6351 * ((C12973 - C4449) + (yCD * C21408))) -
               ((cnst6374 * C1670) + (cnst6374 * C1607));
    const double cnst8740 =
        ((C50818 - ((C35974 * C42823) * cnst1)) - ((C47058 * C50682) * cnst9)) *
        p;
    const double C35887 = t[161];
    const double cnst8742 =
        (((2 * cnst1313) - ((C35887 * C43010) * cnst5)) - (cnst8740 * cnst5)) *
        p;
    const double cnst8743 = cnst8742 * cnst5;
    const double cnst1306 = t[168];
    const double C15052 =
        ((((1.5 * cnst1306) - ((C26693 * C43010) * cnst5)) + C43209) -
         cnst8743) +
        (zAB * C17907);
    const double C12271 = C15052 + (yAB * C14836);
    gz[106] += (cnst6351 * ((C12271 - C3720) + (yCD * C20706))) -
               ((cnst6374 * C788) + (cnst6374 * C410));
    const double C16141 = t[176];
    const double C13441 = C15052 + (zAB * C16141);
    gz[70] += (cnst6351 * ((C13441 - C4935) + (yCD * C21876))) -
              ((cnst6374 * C2048) + (cnst6374 * C1985));
    const double C6241 = C9351 + (yAB * C9216);
    const double C9623 = t[339];
    const double C3533 = (C9623 + (yAB * C9208)) + (xAB * C6241);
    const double C14683 = C17787 + (yAB * C17651);
    const double C18066 = t[231];
    const double C12045 = (C18066 + (yAB * C17643)) + (xAB * C14683);
    gx[91] += (cnst6351 * ((C12045 - C3558) + (yCD * C3533))) -
              ((cnst6374 * C616) + (cnst6374 * C238));
    const double C6771 = t[340];
    const double C6772 = t[400];
    const double C3938 = C6771 + (zAB * C6772);
    const double C15213 = t[232];
    const double C15214 = t[411];
    const double C12435 = C15213 + (zAB * C15214);
    gx[19] += (cnst6351 * ((C12435 - C3963) + (yCD * C3938))) -
              ((cnst6374 * C1246) + (cnst6374 * C1183));
    gx[118] += (cnst6351 * ((C12123 - C3639) + (yCD * C3614))) -
               ((cnst6374 * C679) + (cnst6374 * C301));
    gx[154] += (cnst6351 * ((C12903 - C4449) + (yCD * C4424))) -
               ((cnst6374 * C1624) + (cnst6374 * C1561));
    gx[100] += (cnst6351 * ((C12201 - C3720) + (yCD * C3695))) -
               ((cnst6374 * C742) + (cnst6374 * C364));
    gx[64] += (cnst6351 * ((C13371 - C4935) + (yCD * C4910))) -
              ((cnst6374 * C2002) + (cnst6374 * C1939));
    gy[120] += (cnst6351 * ((C3650 - C3610) + (xCD * C12151))) -
               ((cnst6374 * C695) + (cnst6374 * C317));
    gy[156] += (cnst6351 * ((C4460 - C4420) + (xCD * C12931))) -
               ((cnst6374 * C1640) + (cnst6374 * C1577));
    gy[95] += (cnst6351 * (C12090 + (zCD * C12073))) -
              ((cnst6374 * C646) + (cnst6374 * C268));
    gy[23] += (cnst6351 * (C12480 + (zCD * C12463))) -
              ((cnst6374 * C1276) + (cnst6374 * C1213));
    gy[104] += (cnst6351 * (C12246 + (zCD * C12229))) -
               ((cnst6374 * C772) + (cnst6374 * C394));
    gy[68] += (cnst6351 * (C13416 + (zCD * C13399))) -
              ((cnst6374 * C2032) + (cnst6374 * C1969));
    const double C14287 = t[909];
    const double C11475 = (C17251 + (yAB * C17252)) + (yAB * C14287);
    const double C14296 = t[915];
    const double C11491 =
        (((C43150 - ((C17251 * C43010) * cnst5)) - C43289) + (yAB * C17268)) +
        (yAB * C14296);
    const double C541 = C11491 + (zCD * C11475);
    const double cnst8830 = 0.75 * C541;
    const double C16603 = t[59];
    const double C17107 = t[55];
    const double C17115 = t[51];
    const double C11397 =
        (C16603 + (xAB * C17107)) + (xAB * (C17107 + (xAB * C17115)));
    const double C16619 = t[779];
    const double C17123 = t[439];
    const double C11413 =
        (C16619 + (xAB * C17123)) + (xAB * (C17123 + (xAB * C17131)));
    const double C478 = C11413 + (zCD * C11397);
    const double C19354 =
        (C24857 + (xAB * C24858)) + (xAB * (C24858 + (xAB * C24866)));
    const double C10945 =
        (((C43075 - ((C24857 * C43010) * cnst5)) - cnst6052) + (xAB * C16475)) +
        (xAB * (C16475 + (xAB * C16483)));
    const double C100 = C10945 + (zCD * C19354);
    const double C13827 = t[754];
    const double C13828 = t[902];
    const double C11007 = C13827 + (yAB * C13828);
    const double C13836 = t[780];
    const double C13837 = t[905];
    const double C11023 = C13836 + (yAB * C13837);
    const double C163 = C11023 + (zCD * C11007);
    const double cnst8855 = ((0.75 * C100) - (0.75 * C163)) - (0.75 * C478);
    gy[224] += cnst8855 + cnst8830;
    gz[221] += cnst8830 + cnst8855;
    gx[92] += (cnst6351 * (C3551 + (zCD * C3533))) -
              ((cnst6374 * C623) + (cnst6374 * C245));
    gx[20] += (cnst6351 * (C3956 + (zCD * C3938))) -
              ((cnst6374 * C1253) + (cnst6374 * C1190));
    gx[119] += (cnst6351 * (C3632 + (zCD * C3614))) -
               ((cnst6374 * C686) + (cnst6374 * C308));
    gx[155] += (cnst6351 * (C4442 + (zCD * C4424))) -
               ((cnst6374 * C1631) + (cnst6374 * C1568));
    const double C22684 = t[976];
    const double C19873 = (C25606 + (yAB * C25607)) + (yAB * C22684);
    const double C5845 = t[980];
    const double C2956 =
        (((C42899 - ((C25606 * C43010) * cnst5)) - C43041) + (yAB * C8817)) +
        (yAB * C5845);
    const double C539 = C2956 + (zCD * C19873);
    const double cnst8884 = 0.75 * C539;
    const double C8152 = t[269];
    const double C8656 = t[70];
    const double C2859 =
        (C8152 + (xAB * C8656)) + (xAB * (C8656 + (xAB * C25470)));
    const double C8168 = t[281];
    const double C8672 = t[278];
    const double C2875 =
        (C8168 + (xAB * C8672)) + (xAB * (C8672 + (xAB * C8680)));
    const double C476 = C2875 + (zCD * C2859);
    const double C5376 = t[277];
    const double C5377 = t[983];
    const double C2454 = C5376 + (yAB * C5377);
    const double C5385 = t[282];
    const double C5386 = t[987];
    const double C2470 = C5385 + (yAB * C5386);
    const double C161 = C2470 + (zCD * C2454);
    const double C8015 = t[328];
    const double C2373 =
        (C8006 + (xAB * C8007)) + (xAB * (C8007 + (xAB * C8015)));
    const double C2389 =
        (((C42820 - ((C8006 * C43010) * cnst5)) - C43011) + (xAB * C8024)) +
        (xAB * (C8024 + (xAB * C8032)));
    const double C98 = C2389 + (zCD * C2373);
    const double cnst8909 = ((0.75 * C98) - (0.75 * C161)) - (0.75 * C476);
    gx[224] += cnst8909 + cnst8884;
    gz[218] += cnst8884 + cnst8909;
    const double C50942 = t[757];
    const double C42371 = (5 * C50942) - (((C39558 * C42823) * cnst1) +
                                          ((C49247 * C50682) * cnst9));
    const double cnst8930 = (((5 * C43398) - ((C39558 * C43006) * cnst5)) -
                             ((C42371 * p) * cnst5)) *
                            p;
    const double C25670 =
        (((4 * C43174) - ((C17251 * C43006) * cnst5)) + C43398) -
        (cnst8930 * cnst5);
    const double C19908 = (C25670 + (yAB * C25671)) + (yAB * C22720);
    const double C515 = C19908 + (yCD * C11475);
    const double cnst8932 = 0.75 * C515;
    const double C25022 = t[760];
    const double C19830 =
        (C25022 + (xAB * C25526)) + (xAB * (C25526 + (xAB * C25534)));
    const double C452 = C19830 + (yCD * C11397);
    const double C22260 = t[761];
    const double C19440 = C22260 + (yAB * C22261);
    const double C137 = C19440 + (yCD * C11007);
    const double C19362 =
        (((C43323 - ((C24857 * C43006) * cnst5)) - cnst6310) + (xAB * C24875)) +
        (xAB * (C24875 + (xAB * C24883)));
    const double C74 = C19362 + (yCD * C19354);
    const double cnst8950 = ((0.75 * C74) - (0.75 * C137)) - (0.75 * C452);
    gz[220] += cnst8950 + cnst8932;
    gy[223] += cnst8932 + cnst8950;
    const double C43552 = t[758];
    const double C25590 =
        (C43398 - ((C25606 * C43005) * cnst5)) -
        ((((C43398 - ((C39471 * C43005) * cnst5)) - C43552) * p) * cnst5);
    const double C19872 = (C25590 + (yAB * C25591)) + (yAB * C22675);
    const double C487 = C19872 + (xCD * C19873);
    const double cnst8961 = 0.75 * C487;
    const double C24942 = t[785];
    const double C19794 =
        (C24942 + (xAB * C25446)) + (xAB * (C25446 + (xAB * C25454)));
    const double C424 = C19794 + (xCD * C2859);
    const double C50941 = t[783];
    const double C41893 = (5 * C50941) - (((C37914 * C42818) * cnst1) +
                                          ((C49034 * C50676) * cnst9));
    const double cnst8989 = (((5 * C43323) - ((C37914 * C43005) * cnst5)) -
                             ((C41893 * p) * cnst5)) *
                            p;
    const double C24789 =
        ((((2 * C8007) * cnst5) - ((C8006 * C43005) * cnst5)) + C43323) -
        (cnst8989 * cnst5);
    const double C19326 =
        (C24789 + (xAB * C24790)) + (xAB * (C24790 + (xAB * C24798)));
    const double C46 = C19326 + (xCD * C2373);
    const double C22215 = t[786];
    const double C19404 = C22215 + (yAB * C22216);
    const double C109 = C19404 + (xCD * C2454);
    const double cnst8996 = ((0.75 * C46) - (0.75 * C109)) - (0.75 * C424);
    gz[216] += cnst8996 + cnst8961;
    gx[222] += cnst8961 + cnst8996;
    const double C11422 = (C17155 + (yAB * C17156)) + (yAB * C14233);
    const double C50898 = t[698];
    const double C32430 = (5 * C50898) - (((C29541 * C42823) * cnst1) +
                                          ((C44570 * C50682) * cnst9));
    const double cnst9019 = (((5 * C42899) - ((C29541 * C43006) * cnst5)) -
                             ((C32430 * p) * cnst5)) *
                            p;
    const double C8768 =
        (((4 * cnst5802) - ((C17155 * C43006) * cnst5)) + C42899) -
        (cnst9019 * cnst5);
    const double C2921 = (C8768 + (yAB * C8769)) + (yAB * C5818);
    const double C511 = C2921 + (yCD * C11422);
    const double cnst9021 = 0.75 * C511;
    const double C16507 = t[391];
    const double C11344 =
        (C16507 + (xAB * C17011)) + (xAB * (C17011 + (xAB * C17019)));
    const double C8120 = t[798];
    const double C2840 =
        (C8120 + (xAB * C8624)) + (xAB * (C8624 + (xAB * C8632)));
    const double C448 = C2840 + (yCD * C11344);
    const double C2346 =
        (C7955 + (xAB * C7956)) + (xAB * (C7956 + (xAB * C7964)));
    const double C2354 =
        (((C42820 - ((C7955 * C43006) * cnst5)) - C43007) + (xAB * C7973)) +
        (xAB * (C7973 + (xAB * C7981)));
    const double C70 = C2354 + (yCD * C2346);
    const double C13773 = t[770];
    const double C10954 = C13773 + (yAB * C5350);
    const double C5358 = t[799];
    const double C2435 = C5358 + (yAB * C5359);
    const double C133 = C2435 + (yCD * C10954);
    const double cnst9046 = ((0.75 * C70) - (0.75 * C133)) - (0.75 * C448);
    gx[220] += cnst9046 + cnst9021;
    gy[217] += cnst9021 + cnst9046;
    const double cnst9048 = cnst6351 * (C12045 + (xCD * C12046));
    const double cnst9051 = (cnst6374 * C611) + (cnst6374 * C233);
    gy[90] += cnst9048 - cnst9051;
    gx[93] += cnst9048 - cnst9051;
    const double cnst9053 = cnst6351 * (C12435 + (xCD * C12436));
    const double cnst9056 = (cnst6374 * C1241) + (cnst6374 * C1178);
    gy[18] += cnst9053 - cnst9056;
    gx[21] += cnst9053 - cnst9056;
    const double cnst9058 = cnst6351 * (C3569 + (yCD * C12046));
    const double cnst9061 = (cnst6374 * C637) + (cnst6374 * C259);
    gx[94] += cnst9058 - cnst9061;
    gy[91] += cnst9058 - cnst9061;
    const double cnst9063 = cnst6351 * (C3974 + (yCD * C12436));
    const double cnst9066 = (cnst6374 * C1267) + (cnst6374 * C1204);
    gx[22] += cnst9063 - cnst9066;
    gy[19] += cnst9063 - cnst9066;
    const double C11421 =
        (((C43150 - ((C17155 * C43005) * cnst5)) - cnst7535) + (yAB * C17140)) +
        (yAB * C14224);
    const double C485 = C11421 + (xCD * C11422);
    const double cnst9073 = 0.75 * C485;
    const double C16995 = C29206 + C8576;
    const double C16491 = t[859];
    const double C11343 =
        (C16491 + (xAB * C16995)) + (xAB * (C16995 + (xAB * C17003)));
    const double C422 = C11343 + (xCD * C11344);
    const double C50925 = t[749];
    const double C36925 = (5 * C50925) - (((C32946 * C42818) * cnst1) +
                                          ((C46708 * C50676) * cnst9));
    const double cnst9101 = (((5 * C43075) - ((C32946 * C43005) * cnst5)) -
                             ((C36925 * p) * cnst5)) *
                            p;
    const double C16338 =
        ((((2 * C7956) * cnst5) - ((C7955 * C43005) * cnst5)) + C43075) -
        (cnst9101 * cnst5);
    const double C10875 =
        (C16338 + (xAB * C16339)) + (xAB * (C16339 + (xAB * C16347)));
    const double C44 = C10875 + (xCD * C2346);
    const double C13764 = t[860];
    const double C10953 = C13764 + (yAB * C13765);
    const double C107 = C10953 + (xCD * C10954);
    const double cnst9108 = ((0.75 * C44) - (0.75 * C107)) - (0.75 * C422);
    gy[216] += cnst9108 + cnst9073;
    gx[219] += cnst9108 + cnst9073;
    const double cnst9110 = cnst6351 * (C12271 + (zCD * C20680));
    const double cnst9113 = (cnst6374 * C793) + (cnst6374 * C415);
    gy[107] += cnst9110 - cnst9113;
    gz[104] += cnst9110 - cnst9113;
    const double cnst9115 = cnst6351 * (C13441 + (zCD * C21850));
    const double cnst9118 = (cnst6374 * C2053) + (cnst6374 * C1990);
    gy[71] += cnst9115 - cnst9118;
    gz[68] += cnst9115 - cnst9118;
    const double cnst9120 = cnst6351 * (C3685 + (zCD * C20575));
    const double cnst9123 = (cnst6374 * C728) + (cnst6374 * C350);
    gx[125] += cnst9120 - cnst9123;
    gz[119] += cnst9120 - cnst9123;
    const double cnst9125 = cnst6351 * (C4495 + (zCD * C21355));
    const double cnst9128 = (cnst6374 * C1673) + (cnst6374 * C1610);
    gx[161] += cnst9125 - cnst9128;
    gz[155] += cnst9125 - cnst9128;
    const double C6232 = C9336 + (yAB * C9200);
    const double C9615 = t[539];
    const double cnst9134 =
        cnst6351 *
        ((((C9615 + (yAB * C9192)) + (xAB * C6232)) + C3529) + (xCD * C3533));
    gx[90] += cnst9134 - ((cnst6374 * C609) + (cnst6374 * C231));
    const double C6762 = t[540];
    gx[18] += (cnst6351 * (((C6762 + (zAB * C6763)) + C3934) + (xCD * C3938))) -
              ((cnst6374 * C1239) + (cnst6374 * C1176));
    const double C17187 =
        ((4 * cnst5764) - ((C25606 * C43006) * cnst5)) -
        (((-(((C29541 * C43010) + C42995) * cnst5)) * p) * cnst5);
    const double C11440 = (C17187 + (yAB * C17188)) + (yAB * C14251);
    const double C499 = C11440 + (zCD * C11422);
    const double C16539 = t[767];
    const double C11362 =
        (C16539 + (xAB * C17043)) + (xAB * (C17043 + (xAB * C17051)));
    const double C436 = C11362 + (zCD * C11344);
    const double C13791 = t[768];
    const double C10972 = C13791 + (yAB * C5368);
    const double C121 = C10972 + (zCD * C10954);
    const double C7989 =
        ((4 * cnst5870) - ((C24857 * C43005) * cnst5)) -
        (((-(((C32946 * C43010) + C43227) * cnst5)) * p) * cnst5);
    const double C2363 =
        (C7989 + (xAB * C7990)) + (xAB * (C7990 + (xAB * C7998)));
    const double C77 = C2363 + (zCD * C2346);
    const double res63 =
        (((0.75 * C77) - (0.75 * C121)) - (0.75 * C436)) + (0.75 * C499);
    gy[218] += res63;
    gx[221] += res63;
    const double C527 = C11440 + (xCD * C11475);
    const double C464 = C11362 + (xCD * C11397);
    const double C149 = C10972 + (xCD * C11007);
    const double C67 = C2363 + (xCD * C19354);
    const double res64 =
        (((0.75 * C67) - (0.75 * C149)) - (0.75 * C464)) + (0.75 * C527);
    gz[219] += res64;
    gy[222] += res64;
    const double C494 = C11440 + (yCD * C19873);
    const double C469 = C11362 + (yCD * C2859);
    const double C154 = C10972 + (yCD * C2454);
    const double C91 = C2363 + (yCD * C2373);
    const double res65 =
        (((0.75 * C91) - (0.75 * C154)) - (0.75 * C469)) + (0.75 * C494);
    gz[217] += res65;
    gx[223] += res65;
    const double C43403 = t[259];
    const double C25702 = -(((cnst7284 + (C39441 * C43010)) + C43403) * cnst5);
    const double C19926 = (C25702 + (yAB * C25703)) + (yAB * C22738);
    const double C37399 = (4 * C54022) - (((C29445 * C42823) * cnst1) +
                                          ((C44049 * C53984) * cnst65));
    const double C29476 =
        ((4 * C53095) - ((C29445 * C43006) * cnst5)) - ((C37399 * p) * cnst5);
    const double C2910 = (C29476 + (yAB * C29492)) + (yAB * C51116);
    const double C536 = (C11491 - C2910) + (yCD * C19926);
    const double C25054 = t[484];
    const double C19848 =
        (C25054 + (xAB * C25558)) + (xAB * (C25558 + (xAB * C25566)));
    const double C2829 =
        (C28266 + (xAB * C29206)) + (xAB * (C29206 + (xAB * C29221)));
    const double C473 = (C11413 - C2829) + (yCD * C19848);
    const double C43335 = t[299];
    const double C24908 = -(((cnst7178 + (C37867 * C43010)) + C43335) * cnst5);
    const double C19380 =
        (C24908 + (xAB * C24909)) + (xAB * (C24909 + (xAB * C24917)));
    const double C27888 = -(((C27841 * C43006) + C53035) * cnst5);
    const double C2343 =
        (C27888 + (xAB * C27904)) + (xAB * (C27904 + (xAB * C27919)));
    const double C95 = (C10945 - C2343) + (yCD * C19380);
    const double C22278 = t[485];
    const double C19458 = C22278 + (yAB * C22279);
    const double C2424 = C50998 + (yAB * C50999);
    const double C158 = (C11023 - C2424) + (yCD * C19458);
    gz[223] += (((0.75 * C95) - (0.75 * C158)) - (0.75 * C473)) + (0.75 * C536);
    const double C29413 = -(((C29445 * C43005) + C53060) * cnst5);
    const double C2881 = (C29413 + (yAB * C29430)) + (yAB * C51109);
    const double C529 = (C2956 - C2881) + (xCD * C19926);
    const double C2800 =
        (C28201 + (xAB * C29145)) + (xAB * (C29145 + (xAB * C29160)));
    const double C466 = (C2875 - C2800) + (xCD * C19848);
    const double C50991 = t[938];
    const double C2395 = C50991 + (yAB * C50992);
    const double C151 = (C2470 - C2395) + (xCD * C19458);
    const double C54021 = t[847];
    const double C31941 = (4 * C54021) - (((C27841 * C42818) * cnst1) +
                                          ((C43628 * C53981) * cnst65));
    const double C27790 =
        ((4 * C53088) - ((C27841 * C43005) * cnst5)) - ((C31941 * p) * cnst5);
    const double C2314 =
        (C27790 + (xAB * C27807)) + (xAB * (C27807 + (xAB * C27824)));
    const double C88 = (C2389 - C2314) + (xCD * C19380);
    gz[222] += (((0.75 * C88) - (0.75 * C151)) - (0.75 * C466)) + (0.75 * C529);
    const double C11449 = (C17203 + (yAB * C17204)) + (yAB * C14260);
    const double C29507 = -(((C29445 * C43010) + C53061) * cnst5);
    const double C2937 = (C29507 + (yAB * C29523)) + (yAB * C51123);
    const double C520 = (C19908 - C2937) + (zCD * C11449);
    const double C11371 =
        (C16555 + (xAB * C17059)) + (xAB * (C17059 + (xAB * C17067)));
    const double C28297 = t[491];
    const double C2856 =
        (C28297 + (xAB * C29236)) + (xAB * (C29236 + (xAB * C29251)));
    const double C457 = (C19830 - C2856) + (zCD * C11371);
    const double C10981 = C13800 + (yAB * C13801);
    const double C51005 = t[492];
    const double C2451 = C51005 + (yAB * C51006);
    const double C142 = (C19440 - C2451) + (zCD * C10981);
    const double C43078 = t[734];
    const double C16406 = -(((cnst7178 + (C32899 * C43006)) + C43078) * cnst5);
    const double C10903 =
        (C16406 + (xAB * C16407)) + (xAB * (C16407 + (xAB * C16415)));
    const double C27935 = -(((C27841 * C43010) + C53040) * cnst5);
    const double C2370 =
        (C27935 + (xAB * C27951)) + (xAB * (C27951 + (xAB * C27966)));
    const double C79 = (C19362 - C2370) + (zCD * C10903);
    gy[221] += (((0.75 * C79) - (0.75 * C142)) - (0.75 * C457)) + (0.75 * C520);
    const double C42901 = t[683];
    const double C8704 = -(((cnst7284 + (C29417 * C43005)) + C42901) * cnst5);
    const double C2885 = (C8704 + (yAB * C8705)) + (yAB * C5782);
    const double C497 = (C19872 - C2937) + (zCD * C2885);
    const double C2804 =
        (C8056 + (xAB * C8560)) + (xAB * (C8560 + (xAB * C8568)));
    const double C434 = (C19794 - C2856) + (zCD * C2804);
    const double C2318 =
        (C7904 + (xAB * C7905)) + (xAB * (C7905 + (xAB * C7913)));
    const double C56 = (C19326 - C2370) + (zCD * C2318);
    const double C2399 = C5322 + (yAB * C5323);
    const double C119 = (C19404 - C2451) + (zCD * C2399);
    gx[218] += (((0.75 * C56) - (0.75 * C119)) - (0.75 * C434)) + (0.75 * C497);
    const double C506 = (C2921 - C2881) + (xCD * C11449);
    const double C443 = (C2840 - C2800) + (xCD * C11371);
    const double C65 = (C2354 - C2314) + (xCD * C10903);
    const double C128 = (C2435 - C2395) + (xCD * C10981);
    gy[219] += (((0.75 * C65) - (0.75 * C128)) - (0.75 * C443)) + (0.75 * C506);
    const double cnst9368 = (((2 * C17204) * cnst5) -
                             (((C29476 * de) + (C17203 * C43006)) * cnst5)) +
                            C43150;
    const double C37404 =
        ((C50814 - ((C34590 * C42823) * cnst1)) - ((C46923 * C50682) * cnst9)) +
        (5 * C50926);
    const double C34619 =
        ((5 * C43150) - (((C37399 * de) + (C34590 * C43006)) * cnst5)) -
        ((C37404 * p) * cnst5);
    const double C11457 =
        ((cnst9368 - ((C34619 * p) * cnst5)) + (yAB * C17220)) + (yAB * C14269);
    const double C513 = (C11457 + C2910) + (yCD * C11449);
    const double cnst9392 =
        ((C16571 + (xAB * C17075)) + (xAB * (C17075 + (xAB * C17083)))) + C2829;
    const double C450 = cnst9392 + (yCD * C11371);
    const double C135 = ((C13809 + (yAB * C13810)) + C2424) + (yCD * C10981);
    const double C13728 =
        ((C43075 - (((C27888 * de) + (C16406 * C43006)) * cnst5)) - C43256) +
        (xAB * C16424);
    const double C72 =
        ((C13728 + (xAB * (C16424 + (xAB * C16432)))) + C2343) + (yCD * C10903);
    gy[220] += (((0.75 * C72) - (0.75 * C135)) - (0.75 * C450)) + (0.75 * C513);
    const double C490 = (C11421 - C2910) + (yCD * C2885);
    const double C427 = (C11343 - C2829) + (yCD * C2804);
    const double C49 = (C10875 - C2343) + (yCD * C2318);
    const double C112 = (C10953 - C2424) + (yCD * C2399);
    gx[217] += (((0.75 * C49) - (0.75 * C112)) - (0.75 * C427)) + (0.75 * C490);
    const double C22746 =
        ((C43398 - (((C29507 * de) + (C25702 * C43010)) * cnst5)) - C43537) +
        (yAB * C25719);
    const double C543 = ((C22746 + (yAB * C22747)) + C2937) + (zCD * C19926);
    const double C25070 = t[505];
    const double cnst9435 =
        ((C25070 + (xAB * C25574)) + (xAB * (C25574 + (xAB * C25582)))) + C2856;
    const double C480 = cnst9435 + (zCD * C19848);
    const double C22287 = t[506];
    const double C165 = ((C22287 + (yAB * C22288)) + C2451) + (zCD * C19458);
    const double C22206 =
        ((C43323 - (((C27935 * de) + (C24908 * C43010)) * cnst5)) - C43507) +
        (xAB * C24926);
    const double C102 =
        ((C22206 + (xAB * (C24926 + (xAB * C24934)))) + C2370) + (zCD * C19380);
    gz[224] +=
        (((0.75 * C102) - (0.75 * C165)) - (0.75 * C480)) + (0.75 * C543);
    const double C43056 = t[796];
    const double cnst9467 =
        (((C42899 - ((cnst7310 + (C29449 * C43005)) * cnst5)) - C43056) * p) *
        cnst5;
    const double C5772 =
        ((C42899 - (((C29413 * de) + (C8704 * C43005)) * cnst5)) - cnst9467) +
        (yAB * C8689);
    const double C483 = ((C5772 + (yAB * C5773)) + C2881) + (xCD * C2885);
    const double C420 =
        (((C8040 + (xAB * C8544)) + (xAB * (C8544 + (xAB * C8552)))) + C2800) +
        (xCD * C2804);
    const double C105 = ((C5313 + (yAB * C5314)) + C2395) + (xCD * C2399);
    const double cnst9491 =
        (((2 * C7905) * cnst5) - (((C27790 * de) + (C7904 * C43005)) * cnst5)) +
        C42820;
    const double C31945 =
        ((C50806 - ((C27845 * C42818) * cnst1)) - ((C44352 * C50676) * cnst9)) +
        (5 * C50897);
    const double C27795 =
        ((5 * C42820) - (((C31941 * de) + (C27845 * C43005)) * cnst5)) -
        ((C31945 * p) * cnst5);
    const double C2317 = ((cnst9491 - ((C27795 * p) * cnst5)) + (xAB * C7888)) +
                         (xAB * (C7888 + (xAB * C7896)));
    const double C40 = (C2317 + C2314) + (xCD * C2318);
    gx[216] += (((0.75 * C40) - (0.75 * C105)) - (0.75 * C420)) + (0.75 * C483);
    const double C25798 = t[450];
    const double C20368 = (C25798 + (yAB * C26298)) + (yAB * C23170);
    const double C17411 = t[834];
    const double C11959 = (C17411 + (yAB * C17907)) + (yAB * C14755);
    const double C919 = C11959 + (zCD * C20368);
    const double cnst9518 = cnst6374 * C919;
    const double C25150 = t[661];
    const double C20290 =
        (C25150 + (xAB * C26158)) + (xAB * (C26158 + (xAB * C26166)));
    const double C16763 = t[710];
    const double C11881 =
        (C16763 + (xAB * C17771)) + (xAB * (C17771 + (xAB * C17779)));
    const double C856 = C11881 + (zCD * C20290);
    const double cnst9527 = 0.25 * cnst6351;
    const double cnst9528 = cnst9527 * C541;
    const double cnst9529 = cnst9527 * C478;
    const double cnst9530 = cnst9527 * C100;
    const double cnst9531 = cnst9527 * C163;
    const double cnst9535 =
        (((cnst9531 - cnst9530) - cnst9529) + cnst9528) + (cnst6374 * C856);
    gy[134] += cnst9535 - cnst9518;
    gz[131] += cnst9535 - cnst9518;
    const double C22791 = t[677];
    const double C19978 = C22791 + (zAB * C14368);
    const double C14376 = t[835];
    const double C11569 = C14376 + (zAB * C14377);
    const double C604 = C11569 + (zCD * C19978);
    const double cnst9539 = cnst6374 * C604;
    const double C22332 = t[703];
    const double C19510 = C22332 + (zAB * C22333);
    const double C13917 = t[711];
    const double C11101 = C13917 + (zAB * C13918);
    const double C226 = C11101 + (zCD * C19510);
    const double cnst9547 =
        (((cnst6374 * C226) - (cnst9531 + cnst9530)) + cnst9529) + cnst9528;
    gy[206] += cnst9547 - cnst9539;
    gz[203] += cnst9547 - cnst9539;
    const double C25750 = t[642];
    const double C20341 = (C25750 + (yAB * C26253)) + (yAB * C23143);
    const double C8960 = t[648];
    const double C3442 = (C8960 + (yAB * C9456)) + (yAB * C6304);
    const double C917 = C3442 + (zCD * C20341);
    const double cnst9553 = cnst6374 * C917;
    const double C25102 = t[331];
    const double C20263 =
        (C25102 + (xAB * C26110)) + (xAB * (C26110 + (xAB * C26118)));
    const double C8312 = t[791];
    const double C3361 =
        (C8312 + (xAB * C9320)) + (xAB * (C9320 + (xAB * C9328)));
    const double C854 = C3361 + (zCD * C20263);
    const double cnst9562 = cnst9527 * C539;
    const double cnst9563 = cnst9527 * C476;
    const double cnst9564 = cnst9527 * C161;
    const double cnst9565 = cnst9527 * C98;
    const double cnst9569 =
        (((cnst9564 - cnst9565) - cnst9563) + cnst9562) + (cnst6374 * C854);
    gx[134] += cnst9569 - cnst9553;
    gz[128] += cnst9569 - cnst9553;
    const double C22764 = t[643];
    const double C19951 = C22764 + (zAB * C22765);
    const double C5925 = t[649];
    const double C3037 = C5925 + (zAB * C5926);
    const double C602 = C3037 + (zCD * C19951);
    const double cnst9573 = cnst6374 * C602;
    const double C22305 = t[717];
    const double C19483 = C22305 + (zAB * C5458);
    const double C5466 = t[792];
    const double C2551 = C5466 + (zAB * C5467);
    const double C224 = C2551 + (zCD * C19483);
    const double cnst9581 =
        (((cnst6374 * C224) - (cnst9564 + cnst9565)) + cnst9563) + cnst9562;
    gx[206] += cnst9581 - cnst9573;
    gz[200] += cnst9581 - cnst9573;
    const double C25814 = t[927];
    const double C20376 =
        (C25814 + (yAB * (C30664 + C17877))) + (yAB * (C51240 + C14737));
    const double C893 = C20376 + (yCD * C20368);
    const double cnst9585 = cnst6374 * C893;
    const double C25166 = t[726];
    const double C20298 =
        (C25166 + (xAB * C26174)) + (xAB * (C26174 + (xAB * C26182)));
    const double C830 = C20298 + (yCD * C20290);
    const double cnst9591 = cnst9527 * C515;
    const double cnst9592 = cnst9527 * C452;
    const double cnst9593 = cnst9527 * C137;
    const double cnst9594 = cnst9527 * C74;
    const double cnst9598 =
        (((cnst9593 - cnst9594) - cnst9592) + cnst9591) + (cnst6374 * C830);
    gz[130] += cnst9598 - cnst9585;
    gy[133] += cnst9598 - cnst9585;
    const double C22800 = t[928];
    const double C19986 = C22800 + (zAB * C22801);
    const double C578 = C19986 + (yCD * C19978);
    const double cnst9601 = cnst6374 * C578;
    const double C22341 = t[727];
    const double C19518 = C22341 + (zAB * C22342);
    const double C200 = C19518 + (yCD * C19510);
    const double cnst9608 =
        (((cnst6374 * C200) - (cnst9593 + cnst9594)) + cnst9592) + cnst9591;
    gz[202] += cnst9608 - cnst9601;
    gy[205] += cnst9608 - cnst9601;
    const double C25734 = t[670];
    const double C20340 = (C25734 + (yAB * C26238)) + (yAB * C23134);
    const double C865 = C20340 + (xCD * C20341);
    const double cnst9612 = cnst6374 * C865;
    const double C26094 = C30444 + C9240;
    const double C25086 = t[1001];
    const double C20262 =
        (C25086 + (xAB * C26094)) + (xAB * (C26094 + (xAB * C26102)));
    const double C802 = C20262 + (xCD * C20263);
    const double cnst9618 = cnst9527 * C487;
    const double cnst9619 = cnst9527 * C424;
    const double cnst9620 = cnst9527 * C46;
    const double cnst9621 = cnst9527 * C109;
    const double cnst9625 =
        (((cnst9621 - cnst9620) - cnst9619) + cnst9618) + (cnst6374 * C802);
    gz[126] += cnst9625 - cnst9612;
    gx[132] += cnst9625 - cnst9612;
    const double C22755 = t[671];
    const double C19950 = C22755 + (zAB * C22756);
    const double C550 = C19950 + (xCD * C19951);
    const double cnst9628 = cnst6374 * C550;
    const double C22296 = t[1002];
    const double C19482 = C22296 + (zAB * C22297);
    const double C172 = C19482 + (xCD * C19483);
    const double cnst9635 =
        (((cnst6374 * C172) - (cnst9621 + cnst9620)) + cnst9619) + cnst9618;
    gz[198] += cnst9635 - cnst9628;
    gx[204] += cnst9635 - cnst9628;
    const double C17299 = t[120];
    const double C11890 = (C17299 + (yAB * C17802)) + (yAB * C14692);
    const double C8912 = t[700];
    const double C3407 = (C8912 + (yAB * C9411)) + (yAB * C6277);
    const double C889 = C3407 + (yCD * C11890);
    const double cnst9641 = cnst6374 * C889;
    const double C8248 = t[227];
    const double C3318 =
        (C8248 + (xAB * C9256)) + (xAB * (C9256 + (xAB * C17667)));
    const double C8264 = t[238];
    const double C3326 =
        (C8264 + (xAB * C9272)) + (xAB * (C9272 + (xAB * C9280)));
    const double C826 = C3326 + (yCD * C3318);
    const double cnst9650 = cnst9527 * C511;
    const double cnst9651 = cnst9527 * C448;
    const double cnst9652 = cnst9527 * C70;
    const double cnst9653 = cnst9527 * C133;
    const double cnst9657 =
        (((cnst9653 - cnst9652) - cnst9651) + cnst9650) + (cnst6374 * C826);
    gx[130] += cnst9657 - cnst9641;
    gy[127] += cnst9657 - cnst9641;
    const double C14313 = t[123];
    const double C11500 = C14313 + (zAB * C14314);
    const double C5898 = t[701];
    const double C3002 = C5898 + (zAB * C5899);
    const double C574 = C3002 + (yCD * C11500);
    const double cnst9661 = cnst6374 * C574;
    const double C5430 = t[233];
    const double C2508 = C5430 + (zAB * C5431);
    const double C5439 = t[239];
    const double C2516 = C5439 + (zAB * C5440);
    const double C196 = C2516 + (yCD * C2508);
    const double cnst9669 =
        (((cnst6374 * C196) - (cnst9653 + cnst9652)) + cnst9651) + cnst9650;
    gx[202] += cnst9669 - cnst9661;
    gy[199] += cnst9669 - cnst9661;
    const double C17283 = t[131];
    const double C11889 = (C17283 + (yAB * C17787)) + (yAB * C14683);
    const double C863 = C11889 + (xCD * C11890);
    const double cnst9673 = cnst6374 * C863;
    const double C16635 = t[751];
    const double C11811 =
        (C16635 + (xAB * C17643)) + (xAB * (C17643 + (xAB * C17651)));
    const double C800 = C11811 + (xCD * C3318);
    const double cnst9679 = cnst9527 * C485;
    const double cnst9680 = cnst9527 * C422;
    const double cnst9681 = cnst9527 * C44;
    const double cnst9682 = cnst9527 * C107;
    const double cnst9686 =
        (((cnst9682 - cnst9681) - cnst9680) + cnst9679) + (cnst6374 * C800);
    gy[126] += cnst9686 - cnst9673;
    gx[129] += cnst9686 - cnst9673;
    const double C14304 = t[132];
    const double C11499 = C14304 + (zAB * C14305);
    const double C548 = C11499 + (xCD * C11500);
    const double cnst9689 = cnst6374 * C548;
    const double C13845 = t[752];
    const double C11031 = C13845 + (zAB * C13846);
    const double C170 = C11031 + (xCD * C2508);
    const double cnst9696 =
        (((cnst6374 * C170) - (cnst9682 + cnst9681)) + cnst9680) + cnst9679;
    gy[198] += cnst9696 - cnst9689;
    gx[201] += cnst9696 - cnst9689;
    const double C25766 = t[675];
    const double C20350 = (C25766 + (yAB * C26268)) + (yAB * C23152);
    const double C877 = C20350 + (zCD * C11890);
    const double C25118 = t[715];
    const double C20272 =
        (C25118 + (xAB * C26126)) + (xAB * (C26126 + (xAB * C26134)));
    const double C833 = C20272 + (zCD * C3318);
    const double cnst9706 = cnst9527 * C499;
    const double cnst9707 = cnst9527 * C436;
    const double cnst9708 = cnst9527 * C121;
    const double cnst9709 = cnst9527 * C77;
    const double res66 =
        ((((cnst9708 - cnst9709) - cnst9707) + cnst9706) + (cnst6374 * C833)) -
        (cnst6374 * C877);
    gy[128] += res66;
    gx[131] += res66;
    const double C22773 = t[676];
    const double C19960 = C22773 + (zAB * C14332);
    const double C562 = C19960 + (zCD * C11500);
    const double C22314 = t[716];
    const double C19492 = C22314 + (zAB * C5449);
    const double C203 = C19492 + (zCD * C2508);
    const double res67 =
        ((((cnst6374 * C203) - (cnst9708 + cnst9709)) + cnst9707) + cnst9706) -
        (cnst6374 * C562);
    gy[200] += res67;
    gx[203] += res67;
    const double C886 = C20350 + (xCD * C20368);
    const double C823 = C20272 + (xCD * C20290);
    const double cnst9728 = cnst9527 * C527;
    const double cnst9729 = cnst9527 * C464;
    const double cnst9730 = cnst9527 * C149;
    const double cnst9731 = cnst9527 * C67;
    const double res68 =
        ((((cnst9730 - cnst9731) - cnst9729) + cnst9728) + (cnst6374 * C823)) -
        (cnst6374 * C886);
    gz[129] += res68;
    gy[132] += res68;
    const double C571 = C19960 + (xCD * C19978);
    const double C193 = C19492 + (xCD * C19510);
    const double res69 =
        ((((cnst6374 * C193) - (cnst9730 + cnst9731)) + cnst9729) + cnst9728) -
        (cnst6374 * C571);
    gz[201] += res69;
    gy[204] += res69;
    const double C872 = C20350 + (yCD * C20341);
    const double C809 = C20272 + (yCD * C20263);
    const double cnst9748 = cnst9527 * C494;
    const double cnst9749 = cnst9527 * C469;
    const double cnst9750 = cnst9527 * C154;
    const double cnst9751 = cnst9527 * C91;
    const double res70 =
        ((((cnst9750 - cnst9751) - cnst9749) + cnst9748) + (cnst6374 * C809)) -
        (cnst6374 * C872);
    gz[127] += res70;
    gx[133] += res70;
    const double C557 = C19960 + (yCD * C19951);
    const double C179 = C19492 + (yCD * C19483);
    const double res71 =
        ((((cnst6374 * C179) - (cnst9750 + cnst9751)) + cnst9749) + cnst9748) -
        (cnst6374 * C557);
    gz[199] += res71;
    gx[205] += res71;
    const double C20394 = (C25846 + (yAB * C26343)) + (yAB * C23197);
    const double C3396 = (C29747 + (yAB * C30649)) + (yAB * C51233);
    const double C914 = (C11959 - C3396) + (yCD * C20394);
    const double C20316 =
        (C25198 + (xAB * C26206)) + (xAB * (C26206 + (xAB * C26214)));
    const double C28539 = t[1043];
    const double C3315 =
        (C28539 + (xAB * C30414)) + (xAB * (C30414 + (xAB * C30429)));
    const double C851 = (C11881 - C3315) + (yCD * C20316);
    const double cnst9778 = cnst9527 * C536;
    const double cnst9779 = cnst9527 * C473;
    const double cnst9780 = cnst9527 * C95;
    const double cnst9781 = cnst9527 * C158;
    gz[133] +=
        ((((cnst9781 - cnst9780) - cnst9779) + cnst9778) + (cnst6374 * C851)) -
        (cnst6374 * C914);
    const double C20004 = C22818 + (zAB * C22819);
    const double C51136 = t[808];
    const double C2991 = C51136 + (zAB * C51137);
    const double C599 = (C11569 - C2991) + (yCD * C20004);
    const double C19536 = C22359 + (zAB * C22360);
    const double C51019 = t[1044];
    const double C2505 = C51019 + (zAB * C51020);
    const double C221 = (C11101 - C2505) + (yCD * C19536);
    gz[205] +=
        ((((cnst6374 * C221) - (cnst9781 + cnst9780)) + cnst9779) + cnst9778) -
        (cnst6374 * C599);
    const double C29684 = t[1020];
    const double C3367 = (C29684 + (yAB * C30619)) + (yAB * C51226);
    const double C907 = (C3442 - C3367) + (xCD * C20394);
    const double C3286 =
        (C28474 + (xAB * C30353)) + (xAB * (C30353 + (xAB * C30368)));
    const double C844 = (C3361 - C3286) + (xCD * C20316);
    const double cnst9807 = cnst9527 * C529;
    const double cnst9808 = cnst9527 * C466;
    const double cnst9809 = cnst9527 * C151;
    const double cnst9810 = cnst9527 * C88;
    gz[132] +=
        ((((cnst9809 - cnst9810) - cnst9808) + cnst9807) + (cnst6374 * C844)) -
        (cnst6374 * C907);
    const double C51129 = t[1021];
    const double C2962 = C51129 + (zAB * C51130);
    const double C592 = (C3037 - C2962) + (xCD * C20004);
    const double C51012 = t[851];
    const double C2476 = C51012 + (zAB * C51013);
    const double C214 = (C2551 - C2476) + (xCD * C19536);
    gz[204] +=
        ((((cnst6374 * C214) - (cnst9809 + cnst9810)) + cnst9808) + cnst9807) -
        (cnst6374 * C592);
    const double C11917 = (C17347 + (yAB * C17847)) + (yAB * C14719);
    const double C3423 = (C29778 + (yAB * C30664)) + (yAB * C51240);
    const double C898 = (C20376 - C3423) + (zCD * C11917);
    const double C16699 = t[838];
    const double C11839 =
        (C16699 + (xAB * C17707)) + (xAB * (C17707 + (xAB * C17715)));
    const double C3342 =
        (C28570 + (xAB * C30444)) + (xAB * (C30444 + (xAB * C30459)));
    const double C835 = (C20298 - C3342) + (zCD * C11839);
    const double cnst9839 = cnst9527 * C520;
    const double cnst9840 = cnst9527 * C457;
    const double cnst9841 = cnst9527 * C142;
    const double cnst9842 = cnst9527 * C79;
    gy[131] +=
        ((((cnst9841 - cnst9842) - cnst9840) + cnst9839) + (cnst6374 * C835)) -
        (cnst6374 * C898);
    const double C11527 = C14340 + (zAB * C14341);
    const double C3018 = C51143 + (zAB * C51144);
    const double C583 = (C19986 - C3018) + (zCD * C11527);
    const double C13881 = t[839];
    const double C11059 = C13881 + (zAB * C13882);
    const double C2532 = C51026 + (zAB * C51027);
    const double C205 = (C19518 - C2532) + (zCD * C11059);
    gy[203] +=
        ((((cnst6374 * C205) - (cnst9841 + cnst9842)) + cnst9840) + cnst9839) -
        (cnst6374 * C583);
    const double C8848 = t[801];
    const double C3371 = (C8848 + (yAB * C9351)) + (yAB * C6241);
    const double C875 = (C20340 - C3423) + (zCD * C3371);
    const double C3290 =
        (C8200 + (xAB * C9208)) + (xAB * (C9208 + (xAB * C9216)));
    const double C812 = (C20262 - C3342) + (zCD * C3290);
    const double cnst9868 = cnst9527 * C497;
    const double cnst9869 = cnst9527 * C434;
    const double cnst9870 = cnst9527 * C56;
    const double cnst9871 = cnst9527 * C119;
    gx[128] +=
        ((((cnst9871 - cnst9870) - cnst9869) + cnst9868) + (cnst6374 * C812)) -
        (cnst6374 * C875);
    const double C5862 = t[802];
    const double C2966 = C5862 + (zAB * C5863);
    const double C560 = (C19950 - C3018) + (zCD * C2966);
    const double C2480 = C5403 + (zAB * C5404);
    const double C182 = (C19482 - C2532) + (zCD * C2480);
    gx[200] +=
        ((((cnst6374 * C182) - (cnst9871 + cnst9870)) + cnst9869) + cnst9868) -
        (cnst6374 * C560);
    const double C884 = (C3407 - C3367) + (xCD * C11917);
    const double C821 = (C3326 - C3286) + (xCD * C11839);
    const double cnst9890 = cnst9527 * C506;
    const double cnst9891 = cnst9527 * C443;
    const double cnst9892 = cnst9527 * C65;
    const double cnst9893 = cnst9527 * C128;
    gy[129] +=
        ((((cnst9893 - cnst9892) - cnst9891) + cnst9890) + (cnst6374 * C821)) -
        (cnst6374 * C884);
    const double C569 = (C3002 - C2962) + (xCD * C11527);
    const double C191 = (C2516 - C2476) + (xCD * C11059);
    gy[201] +=
        ((((cnst6374 * C191) - (cnst9893 + cnst9892)) + cnst9891) + cnst9890) -
        (cnst6374 * C569);
    const double C891 =
        (((C17363 + (yAB * C17862)) + (yAB * C14728)) + C3396) + (yCD * C11917);
    const double C16715 = t[1047];
    const double cnst9915 =
        ((C16715 + (xAB * C17723)) + (xAB * (C17723 + (xAB * C17731)))) + C3315;
    const double C828 = cnst9915 + (yCD * C11839);
    const double cnst9917 = cnst9527 * C513;
    const double cnst9918 = cnst9527 * C450;
    const double cnst9919 = cnst9527 * C135;
    const double cnst9920 = cnst9527 * C72;
    gy[130] +=
        ((((cnst9919 - cnst9920) - cnst9918) + cnst9917) + (cnst6374 * C828)) -
        (cnst6374 * C891);
    const double C576 = ((C14349 + (zAB * C14350)) + C2991) + (yCD * C11527);
    const double C13890 = t[1048];
    const double C198 = ((C13890 + (zAB * C13891)) + C2505) + (yCD * C11059);
    gy[202] +=
        ((((cnst6374 * C198) - (cnst9919 + cnst9920)) + cnst9918) + cnst9917) -
        (cnst6374 * C576);
    const double C868 = (C11889 - C3396) + (yCD * C3371);
    const double C805 = (C11811 - C3315) + (yCD * C3290);
    const double cnst9941 = cnst9527 * C490;
    const double cnst9942 = cnst9527 * C427;
    const double cnst9943 = cnst9527 * C49;
    const double cnst9944 = cnst9527 * C112;
    gx[127] +=
        ((((cnst9944 - cnst9943) - cnst9942) + cnst9941) + (cnst6374 * C805)) -
        (cnst6374 * C868);
    const double C553 = (C11499 - C2991) + (yCD * C2966);
    const double C175 = (C11031 - C2505) + (yCD * C2480);
    gx[199] +=
        ((((cnst6374 * C175) - (cnst9944 + cnst9943)) + cnst9942) + cnst9941) -
        (cnst6374 * C553);
    const double C921 =
        (((C25862 + (yAB * C26358)) + (yAB * C23206)) + C3423) + (zCD * C20394);
    const double cnst9966 =
        ((C25214 + (xAB * C26222)) + (xAB * (C26222 + (xAB * C26230)))) + C3342;
    const double C858 = cnst9966 + (zCD * C20316);
    const double cnst9968 = cnst9527 * C543;
    const double cnst9969 = cnst9527 * C480;
    const double cnst9970 = cnst9527 * C165;
    const double cnst9971 = cnst9527 * C102;
    gz[134] +=
        ((((cnst9970 - cnst9971) - cnst9969) + cnst9968) + (cnst6374 * C858)) -
        (cnst6374 * C921);
    const double C606 = ((C22827 + (zAB * C22828)) + C3018) + (zCD * C20004);
    const double C228 = ((C22368 + (zAB * C22369)) + C2532) + (zCD * C19536);
    gz[206] +=
        ((((cnst6374 * C228) - (cnst9970 + cnst9971)) + cnst9969) + cnst9968) -
        (cnst6374 * C606);
    const double C8832 = t[1023];
    const double C861 =
        (((C8832 + (yAB * C9336)) + (yAB * C6232)) + C3367) + (xCD * C3371);
    const double C798 =
        (((C8184 + (xAB * C9192)) + (xAB * (C9192 + (xAB * C9200)))) + C3286) +
        (xCD * C3290);
    const double cnst9999 = cnst9527 * C483;
    const double cnst10000 = cnst9527 * C420;
    const double cnst10001 = cnst9527 * C105;
    const double cnst10002 = cnst9527 * C40;
    gx[126] += ((((cnst10001 - cnst10002) - cnst10000) + cnst9999) +
                (cnst6374 * C798)) -
               (cnst6374 * C861);
    const double C5853 = t[1024];
    const double C546 = ((C5853 + (zAB * C5854)) + C2962) + (xCD * C2966);
    const double C168 = ((C5394 + (zAB * C5395)) + C2476) + (xCD * C2480);
    gx[198] += ((((cnst6374 * C168) - (cnst10001 + cnst10002)) + cnst10000) +
                cnst9999) -
               (cnst6374 * C546);
    const double C20446 = (C26437 + (zAB * C26438)) + (zAB * C23251);
    const double C50927 = t[707];
    const double C37710 = (5 * C50927) - (((C35974 * C42834) * cnst1) +
                                          ((C47058 * C50683) * cnst9));
    const double cnst10041 = (((5 * C43196) - ((C35974 * C43010) * cnst5)) -
                              ((C37710 * p) * cnst5)) *
                             p;
    const double C18050 =
        (((4 * C43454) - ((C26437 * C43010) * cnst5)) + C43196) -
        (cnst10041 * cnst5);
    const double C12037 = (C18050 + (zAB * C18051)) + (zAB * C14836);
    const double C982 = C12037 + (zCD * C20446);
    const double cnst10054 =
        ((((0.25 * C100) + (0.25 * C163)) - (0.5 * C226)) + (0.25 * C478)) +
        (0.25 * C541);
    const double cnst10057 =
        ((cnst10054 - (0.5 * C604)) - (0.5 * C856)) - (0.5 * C919);
    gy[116] += cnst10057 + C982;
    gz[113] += C982 + cnst10057;
    const double C20419 = (C26389 + (zAB * C26390)) + (zAB * C23224);
    const double C50899 = t[645];
    const double C32738 = (5 * C50899) - (((C30965 * C42834) * cnst1) +
                                          ((C44710 * C50683) * cnst9));
    const double cnst10080 = (((5 * C42945) - ((C30965 * C43010) * cnst5)) -
                              ((C32738 * p) * cnst5)) *
                             p;
    const double C9599 =
        (((4 * cnst6630) - ((C26389 * C43010) * cnst5)) + C42945) -
        (cnst10080 * cnst5);
    const double C3523 = (C9599 + (zAB * C9600)) + (zAB * C6385);
    const double C980 = C3523 + (zCD * C20419);
    const double cnst10093 =
        ((((0.25 * C98) + (0.25 * C161)) - (0.5 * C224)) + (0.25 * C476)) +
        (0.25 * C539);
    const double cnst10096 =
        ((cnst10093 - (0.5 * C602)) - (0.5 * C854)) - (0.5 * C917);
    gx[116] += cnst10096 + C980;
    gz[110] += C980 + cnst10096;
    const double C20454 =
        (((C43444 - ((C26437 * C43006) * cnst5)) - cnst8743) + (zAB * C26454)) +
        (zAB * C23260);
    const double C956 = C20454 + (yCD * C20446);
    const double cnst10114 =
        ((((0.25 * C74) + (0.25 * C137)) - (0.5 * C200)) + (0.25 * C452)) +
        (0.25 * C515);
    const double cnst10117 =
        ((cnst10114 - (0.5 * C578)) - (0.5 * C830)) - (0.5 * C893);
    gz[112] += cnst10117 + C956;
    gy[115] += C956 + cnst10117;
    const double C20418 =
        (((C43444 - ((C26389 * C43005) * cnst5)) - cnst8668) + (zAB * C26374)) +
        (zAB * C23215);
    const double C928 = C20418 + (xCD * C20419);
    const double cnst10135 =
        ((((0.25 * C46) + (0.25 * C109)) - (0.5 * C172)) + (0.25 * C424)) +
        (0.25 * C487);
    const double cnst10138 =
        ((cnst10135 - (0.5 * C550)) - (0.5 * C802)) - (0.5 * C865);
    gz[108] += cnst10138 + C928;
    gx[114] += C928 + cnst10138;
    const double C42949 = t[634];
    const double C17938 = -(((C30754 * C43006) + C42949) * cnst5);
    const double C11968 = (C17938 + (zAB * C17939)) + (zAB * C14773);
    const double C43070 = t[646];
    const double C9551 =
        (C42945 - ((C17938 * C43006) * cnst5)) -
        ((((C42945 - ((C30878 * C43006) * cnst5)) - C43070) * p) * cnst5);
    const double C3488 = (C9551 + (zAB * C9552)) + (zAB * C6358);
    const double C952 = C3488 + (yCD * C11968);
    const double cnst10166 =
        ((((0.25 * C70) + (0.25 * C133)) - (0.5 * C196)) + (0.25 * C448)) +
        (0.25 * C511);
    const double cnst10169 =
        ((cnst10166 - (0.5 * C574)) - (0.5 * C826)) - (0.5 * C889);
    gx[112] += cnst10169 + C952;
    gy[109] += C952 + cnst10169;
    const double C43309 = t[708];
    const double C17922 =
        (C43196 - ((C17938 * C43005) * cnst5)) -
        ((((C43196 - ((C35800 * C43005) * cnst5)) - C43309) * p) * cnst5);
    const double C11967 = (C17922 + (zAB * C17923)) + (zAB * C14764);
    const double C926 = C11967 + (xCD * C11968);
    const double cnst10192 =
        ((((0.25 * C44) + (0.25 * C107)) - (0.5 * C170)) + (0.25 * C422)) +
        (0.25 * C485);
    const double cnst10195 =
        ((cnst10192 - (0.5 * C548)) - (0.5 * C800)) - (0.5 * C863);
    gy[108] += cnst10195 + C926;
    gx[111] += C926 + cnst10195;
    const double C20428 =
        ((zAB * C26406) - (((C26389 * C43006) + C42950) * cnst5)) +
        (zAB * C23233);
    const double cnst10213 =
        ((((0.25 * C77) + (0.25 * C121)) - (0.5 * C203)) + (0.25 * C436)) +
        (0.25 * C499);
    const double res72 =
        (((cnst10213 - (0.5 * C562)) - (0.5 * C833)) - (0.5 * C877)) +
        (C20428 + (zCD * C11968));
    gy[110] += res72;
    gx[113] += res72;
    const double cnst10229 =
        ((((0.25 * C67) + (0.25 * C149)) - (0.5 * C193)) + (0.25 * C464)) +
        (0.25 * C527);
    const double res73 =
        (((cnst10229 - (0.5 * C571)) - (0.5 * C823)) - (0.5 * C886)) +
        (C20428 + (xCD * C20446));
    gz[111] += res73;
    gy[114] += res73;
    const double cnst10245 =
        ((((0.25 * C91) + (0.25 * C154)) - (0.5 * C179)) + (0.25 * C469)) +
        (0.25 * C494);
    const double res74 =
        (((cnst10245 - (0.5 * C557)) - (0.5 * C809)) - (0.5 * C872)) +
        (C20428 + (yCD * C20419));
    gz[109] += res74;
    gx[115] += res74;
    const double C20472 = (C26485 + (zAB * C26486)) + (zAB * C23278);
    const double C30813 = -(((C30782 * C43006) + C53075) * cnst5);
    const double C3477 = (C30813 + (zAB * C30829)) + (zAB * C51254);
    const double cnst10268 =
        ((((0.25 * C95) + (0.25 * C158)) - (0.5 * C221)) + (0.25 * C473)) +
        (0.25 * C536);
    gz[115] += (((cnst10268 - (0.5 * C599)) - (0.5 * C851)) - (0.5 * C914)) +
               ((C12037 - C3477) + (yCD * C20472));
    const double C30750 = -(((C30782 * C43005) + C53074) * cnst5);
    const double C3448 = (C30750 + (zAB * C30767)) + (zAB * C51247);
    const double cnst10289 =
        ((((0.25 * C88) + (0.25 * C151)) - (0.5 * C214)) + (0.25 * C466)) +
        (0.25 * C529);
    gz[114] += (((cnst10289 - (0.5 * C592)) - (0.5 * C844)) - (0.5 * C907)) +
               ((C3523 - C3448) + (xCD * C20472));
    const double C43200 = t[172];
    const double C17986 = -(((cnst8329 + (C35770 * C43006)) + C43200) * cnst5);
    const double C11995 = (C17986 + (zAB * C17987)) + (zAB * C14800);
    const double C42669 = (4 * C54023) - (((C30782 * C42834) * cnst1) +
                                          ((C44293 * C53986) * cnst65));
    const double C30844 =
        ((4 * C53098) - ((C30782 * C43010) * cnst5)) - ((C42669 * p) * cnst5);
    const double C3504 = (C30844 + (zAB * C30860)) + (zAB * C51261);
    const double cnst10325 =
        ((((0.25 * C79) + (0.25 * C142)) - (0.5 * C205)) + (0.25 * C457)) +
        (0.25 * C520);
    gy[113] += (((cnst10325 - (0.5 * C583)) - (0.5 * C835)) - (0.5 * C898)) +
               ((C20454 - C3504) + (zCD * C11995));
    const double C42947 = t[619];
    const double C9487 = -(((cnst8329 + (C30754 * C43005)) + C42947) * cnst5);
    const double C3452 = (C9487 + (zAB * C9488)) + (zAB * C6322);
    const double cnst10347 =
        ((((0.25 * C56) + (0.25 * C119)) - (0.5 * C182)) + (0.25 * C434)) +
        (0.25 * C497);
    gx[110] += (((cnst10347 - (0.5 * C560)) - (0.5 * C812)) - (0.5 * C875)) +
               ((C20418 - C3504) + (zCD * C3452));
    const double cnst10363 =
        ((((0.25 * C65) + (0.25 * C128)) - (0.5 * C191)) + (0.25 * C443)) +
        (0.25 * C506);
    gy[111] += (((cnst10363 - (0.5 * C569)) - (0.5 * C821)) - (0.5 * C884)) +
               ((C3488 - C3448) + (xCD * C11995));
    const double C43318 = t[832];
    const double cnst10380 =
        (((C43196 - ((cnst8400 + (C35887 * C43006)) * cnst5)) - C43318) * p) *
        cnst5;
    const double C14808 =
        ((C43196 - (((C30813 * de) + (C17986 * C43006)) * cnst5)) - cnst10380) +
        (zAB * C18003);
    const double cnst10393 =
        ((((0.25 * C72) + (0.25 * C135)) - (0.5 * C198)) + (0.25 * C450)) +
        (0.25 * C513);
    gy[112] += (((cnst10393 - (0.5 * C576)) - (0.5 * C828)) - (0.5 * C891)) +
               (((C14808 + (zAB * C14809)) + C3477) + (yCD * C11995));
    const double cnst10409 =
        ((((0.25 * C49) + (0.25 * C112)) - (0.5 * C175)) + (0.25 * C427)) +
        (0.25 * C490);
    gx[109] += (((cnst10409 - (0.5 * C553)) - (0.5 * C805)) - (0.5 * C868)) +
               ((C11967 - C3477) + (yCD * C3452));
    const double cnst10423 = (((2 * C26486) * cnst5) -
                              (((C30844 * de) + (C26485 * C43010)) * cnst5)) +
                             C43444;
    const double C42675 =
        ((C50818 - ((C40942 * C42834) * cnst1)) - ((C49382 * C50683) * cnst9)) +
        (5 * C50943);
    const double C40971 =
        ((5 * C43444) - (((C42669 * de) + (C40942 * C43010)) * cnst5)) -
        ((C42675 * p) * cnst5);
    const double C20488 =
        ((cnst10423 - ((C40971 * p) * cnst5)) + (zAB * C26502)) +
        (zAB * C23287);
    const double cnst10453 =
        ((((0.25 * C102) + (0.25 * C165)) - (0.5 * C228)) + (0.25 * C480)) +
        (0.25 * C543);
    gz[116] += (((cnst10453 - (0.5 * C606)) - (0.5 * C858)) - (0.5 * C921)) +
               ((C20488 + C3504) + (zCD * C20472));
    const double C43061 = t[789];
    const double cnst10470 =
        (((C42945 - ((cnst8354 + (C30786 * C43005)) * cnst5)) - C43061) * p) *
        cnst5;
    const double C6312 =
        ((C42945 - (((C30750 * de) + (C9487 * C43005)) * cnst5)) - cnst10470) +
        (zAB * C9472);
    const double cnst10483 =
        ((((0.25 * C40) + (0.25 * C105)) - (0.5 * C168)) + (0.25 * C420)) +
        (0.25 * C483);
    gx[108] += (((cnst10483 - (0.5 * C546)) - (0.5 * C798)) - (0.5 * C861)) +
               (((C6312 + (zAB * C6313)) + C3448) + (xCD * C3452));
}
