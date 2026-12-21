/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2111_3(const double ae,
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
    const double cnst0 = std::sqrt(3);
    const double zCD = zC - zD;
    const double yAB = yA - yB;
    const double q = ce + de;
    const double cnst1 = 1 / (2 * q);
    const double p = ae + be;
    const double cnst2 = 1 / p;
    const double C17742 = be * yAB;
    const double C18147 = p * q;
    const double C18148 = p + q;
    const double cnst3 = 1 / (C18147 * (std::sqrt(C18148)));
    const double C22515 = std::pow(Pi, 2.5);
    const double C22571 = 4 * C22515;
    const double cnst4 = 1 / q;
    const double C22513 = bs[0];
    const double C22514 = ce * de;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C22514 * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double zAB = zA - zB;
    const double xAB = xA - xB;
    const double cnst17 =
        -(((ae * be) * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst17);
    const double C22636 = kcd * (kab * C22514);
    const double C22687 = C22513 * C22636;
    const double cnst20 = 1 / (q * C18148);
    const double C22506 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C22510 = bs[1];
    const double C22497 = C18147 * ce;
    const double C22635 = kcd * (kab * C22497);
    const double C22686 = C22510 * C22635;
    const double C17072 =
        ((((C22506 * C22686) * cnst20) - ((zCD * C22687) * cnst4)) * C22571) *
        cnst3;
    const double C22504 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double cnst39 = 1 / (C18148 * p);
    const double C22693 = C22510 * C22636;
    const double C22520 = bs[2];
    const double C22692 = C22520 * C22635;
    const double C21086 =
        ((((C22506 * C22692) * cnst20) - ((zCD * C22693) * cnst4)) * C22571) *
        cnst3;
    const double C22609 = (C21086 * C18147) * cnst39;
    const double C15624 = -(((C17072 * C17742) * cnst2) + (C22504 * C22609));
    const double C18075 = C15624 * cnst1;
    const double C17738 = be * xAB;
    const double C17845 = C17738 + (de * xCD);
    const double C22500 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double C22696 = C22520 * C22636;
    const double C22523 = bs[3];
    const double C22695 = C22523 * C22635;
    const double C21822 =
        ((((C22506 * C22695) * cnst20) - ((zCD * C22696) * cnst4)) * C22571) *
        cnst3;
    const double C22615 = (C21822 * C18147) * cnst39;
    const double C21179 = -(((C21086 * C17742) * cnst2) + (C22504 * C22615));
    const double cnst67 = (C21179 * C18147) * cnst39;
    const double C15244 = -(((C15624 * C17738) * cnst2) + (C22500 * cnst67));
    const double C18020 = C15244 * cnst4;
    const double C22502 = 2 * p;
    const double cnst72 = 1 / C22502;
    const double C22714 = (C17072 - C22609) * cnst72;
    const double C15007 = -(((C17072 * C17738) * cnst2) + (C22500 * C22609));
    const double C21071 = -(((C21086 * C17738) * cnst2) + (C22500 * C22615));
    const double cnst84 = (C21071 * C18147) * cnst39;
    const double C14977 =
        C22714 - (((C15007 * C17738) * cnst2) + (C22500 * cnst84));
    const double C22719 = (C21086 - C22615) * cnst72;
    const double C22699 = C22523 * C22636;
    const double C22525 = bs[4];
    const double C22698 = C22525 * C22635;
    const double C22200 =
        ((((C22506 * C22698) * cnst20) - ((zCD * C22699) * cnst4)) * C22571) *
        cnst3;
    const double C22618 = (C22200 * C18147) * cnst39;
    const double C21836 = -(((C21822 * C17738) * cnst2) + (C22500 * C22618));
    const double cnst102 = (C21836 * C18147) * cnst39;
    const double C21072 =
        C22719 - (((C21071 * C17738) * cnst2) + (C22500 * cnst102));
    const double cnst106 = (C21072 * C18147) * cnst39;
    const double C15097 = -(((C14977 * C17742) * cnst2) + (C22504 * cnst106));
    const double cnst109 = C15097 * cnst4;
    const double C3371 = (C18075 - (C17845 * C18020)) - (p * cnst109);
    const double C15510 =
        C22714 - (((C15624 * C17742) * cnst2) + (C22504 * cnst67));
    const double C18036 = C15510 * cnst1;
    const double C21884 = -(((C21822 * C17742) * cnst2) + (C22504 * C22618));
    const double cnst125 = (C21884 * C18147) * cnst39;
    const double C21193 =
        C22719 - (((C21179 * C17742) * cnst2) + (C22504 * cnst125));
    const double C22610 = (C21193 * C18147) * cnst39;
    const double C15494 = -(((C15510 * C17738) * cnst2) + (C22500 * C22610));
    const double cnst130 = C15494 * cnst4;
    const double cnst133 = (C15510 - C22610) * cnst72;
    const double C22552 = C22500 * C18147;
    const double C22721 = (C21822 - C22618) * cnst72;
    const double C22702 = C22525 * C22636;
    const double C22527 = bs[5];
    const double C22701 = C22527 * C22635;
    const double C22371 =
        ((((C22506 * C22701) * cnst20) - ((zCD * C22702) * cnst4)) * C22571) *
        cnst3;
    const double C22619 = (C22371 * C18147) * cnst39;
    const double C22241 = -(((C22200 * C17742) * cnst2) + (C22504 * C22619));
    const double cnst149 = (C22241 * C18147) * cnst39;
    const double C21898 =
        C22721 - (((C21884 * C17742) * cnst2) + (C22504 * cnst149));
    const double C22616 = (C21898 * C18147) * cnst39;
    const double cnst155 =
        ((-(((C21193 * C17738) * cnst2) + (C22500 * C22616))) * C22552) *
        cnst39;
    const double C15287 = cnst133 - (((C15494 * C17738) * cnst2) + cnst155);
    const double C18112 = (C15287 * p) * cnst4;
    const double C2928 = (C18036 - (C17845 * cnst130)) - C18112;
    const double C2049 = C2928 + (yAB * C3371);
    const double C18168 =
        ((((C22500 * C22692) * cnst20) - ((xCD * C22693) * cnst4)) * C22571) *
        cnst3;
    const double C18926 =
        ((((C22500 * C22695) * cnst20) - ((xCD * C22696) * cnst4)) * C22571) *
        cnst3;
    const double C22579 = (C18926 * C18147) * cnst39;
    const double C18264 = -(((C18168 * C17742) * cnst2) + (C22504 * C22579));
    const double cnst177 = (C18264 * C18147) * cnst39;
    const double cnst179 = 1 / (C18148 * C18147);
    const double cnst180 = 2 * ((C22515 * kab) * kcd);
    const double C18194 = (cnst180 * C22510) * cnst3;
    const double cnst184 = 1 / C18148;
    const double C18937 = (cnst180 * C22520) * cnst3;
    const double C23971 = (C18937 * q) * cnst184;
    const double C18260 = -(((C18194 * C17742) * cnst2) + (C22504 * C23971));
    const double C22624 = (C18260 * C22497) * cnst179;
    const double C11477 =
        ((((C22500 * C22686) * cnst20) - ((xCD * C22687) * cnst4)) * C22571) *
        cnst3;
    const double C22553 = (C18168 * C18147) * cnst39;
    const double C9987 = -(((C11477 * C17742) * cnst2) + (C22504 * C22553));
    const double C9593 =
        (C22624 - ((C9987 * C17738) * cnst2)) - (C22500 * cnst177);
    const double C17811 = C9593 * cnst1;
    const double C17750 = be * zAB;
    const double C17849 = C17750 + (de * zCD);
    const double C17759 = C3371 * cnst4;
    const double C18309 = -(((C18168 * C17750) * cnst2) + (C22506 * C22579));
    const double C19306 =
        ((((C22500 * C22698) * cnst20) - ((xCD * C22699) * cnst4)) * C22571) *
        cnst3;
    const double C22590 = (C19306 * C18147) * cnst39;
    const double C19059 = -(((C18926 * C17750) * cnst2) + (C22506 * C22590));
    const double cnst220 = (C19059 * C18147) * cnst39;
    const double cnst224 =
        ((-(((C18309 * C17742) * cnst2) + (C22504 * cnst220))) * C22552) *
        cnst39;
    const double C18305 = -(((C18194 * C17750) * cnst2) + (C22506 * C23971));
    const double C19302 = (cnst180 * C22523) * cnst3;
    const double C23976 = (C19302 * q) * cnst184;
    const double C20574 = -(((C18937 * C17750) * cnst2) + (C22506 * C23976));
    const double cnst237 = (C20574 * q) * cnst184;
    const double C18606 = -(((C18305 * C17742) * cnst2) + (C22504 * cnst237));
    const double C10621 = -(((C11477 * C17750) * cnst2) + (C22506 * C22553));
    const double cnst249 = (C18309 * C18147) * cnst39;
    const double C10320 = -(((C10621 * C17742) * cnst2) + (C22504 * cnst249));
    const double C11039 =
        (((C18606 * C22497) * cnst179) - ((C10320 * C17738) * cnst2)) - cnst224;
    const double C17842 = C11039 * cnst4;
    const double C22691 = (C18168 - C22579) * cnst72;
    const double C18325 =
        C22691 - (((C18309 * C17750) * cnst2) + (C22506 * cnst220));
    const double C22697 = (C18926 - C22590) * cnst72;
    const double C19488 =
        ((((C22500 * C22701) * cnst20) - ((xCD * C22702) * cnst4)) * C22571) *
        cnst3;
    const double C22594 = (C19488 * C18147) * cnst39;
    const double C19369 = -(((C19306 * C17750) * cnst2) + (C22506 * C22594));
    const double cnst276 = (C19369 * C18147) * cnst39;
    const double C19045 =
        C22697 - (((C19059 * C17750) * cnst2) + (C22506 * cnst276));
    const double C22587 = (C19045 * C18147) * cnst39;
    const double C18474 = -(((C18325 * C17742) * cnst2) + (C22504 * C22587));
    const double C23989 = (C18194 - C23971) * cnst72;
    const double C18485 =
        C23989 - (((C18305 * C17750) * cnst2) + (C22506 * cnst237));
    const double C23991 = (C18937 - C23976) * cnst72;
    const double C19484 = (cnst180 * C22525) * cnst3;
    const double C23977 = (C19484 * q) * cnst184;
    const double C22263 = -(((C19302 * C17750) * cnst2) + (C22506 * C23977));
    const double cnst297 = (C22263 * q) * cnst184;
    const double C19041 =
        C23991 - (((C20574 * C17750) * cnst2) + (C22506 * cnst297));
    const double C23975 = (C19041 * q) * cnst184;
    const double C18512 = -(((C18485 * C17742) * cnst2) + (C22504 * C23975));
    const double C22631 = (C18512 * C22497) * cnst179;
    const double C22684 = (C11477 - C22553) * cnst72;
    const double C10412 =
        C22684 - (((C10621 * C17750) * cnst2) + (C22506 * cnst249));
    const double C22561 = (C18325 * C18147) * cnst39;
    const double C10533 = -(((C10412 * C17742) * cnst2) + (C22504 * C22561));
    const double C10518 =
        (C22631 - ((C10533 * C17738) * cnst2)) - ((C18474 * C22552) * cnst39);
    const double C17800 = C10518 * p;
    const double C8822 = (C17811 - (C17849 * C17842)) - (C17800 * cnst4);
    const double cnst315 = (C8822 * p) * cnst4;
    const double C3379 = (C17811 - (C17849 * C17759)) - cnst315;
    const double C19004 = -(((C18926 * C17742) * cnst2) + (C22504 * C22590));
    const double cnst324 = (C19004 * C18147) * cnst39;
    const double C18280 =
        C22691 - (((C18264 * C17742) * cnst2) + (C22504 * cnst324));
    const double C22559 = (C18280 * C18147) * cnst39;
    const double C20439 = -(((C18937 * C17742) * cnst2) + (C22504 * C23976));
    const double cnst335 = (C20439 * q) * cnst184;
    const double C18336 =
        C23989 - (((C18260 * C17742) * cnst2) + (C22504 * cnst335));
    const double C22628 = (C18336 * C22497) * cnst179;
    const double C9867 =
        C22684 - (((C9987 * C17742) * cnst2) + (C22504 * cnst177));
    const double C9850 =
        (C22628 - ((C9867 * C17738) * cnst2)) - (C22500 * C22559);
    const double C17772 = C9850 * cnst1;
    const double C19342 = -(((C19306 * C17742) * cnst2) + (C22504 * C22594));
    const double cnst357 = (C19342 * C18147) * cnst39;
    const double C18990 =
        C22697 - (((C19004 * C17742) * cnst2) + (C22504 * cnst357));
    const double C22586 = (C18990 * C18147) * cnst39;
    const double cnst363 =
        ((-(((C18280 * C17750) * cnst2) + (C22506 * C22586))) * C22552) *
        cnst39;
    const double C20799 = -(((C19302 * C17742) * cnst2) + (C22504 * C23977));
    const double cnst373 = (C20799 * q) * cnst184;
    const double C18986 =
        C23991 - (((C20439 * C17742) * cnst2) + (C22504 * cnst373));
    const double C23974 = (C18986 * q) * cnst184;
    const double C18404 = -(((C18336 * C17750) * cnst2) + (C22506 * C23974));
    const double C10078 = -(((C9867 * C17750) * cnst2) + (C22506 * C22559));
    const double C10063 =
        (((C18404 * C22497) * cnst179) - ((C10078 * C17738) * cnst2)) - cnst363;
    const double C22694 = (C18325 - C22587) * cnst72;
    const double C22556 = C22504 * C18147;
    const double C22700 = (C19306 - C22594) * cnst72;
    const double C22557 = C22506 * C18147;
    const double C22704 = C22527 * C22636;
    const double C22703 = (bs[6]) * C22635;
    const double C19579 =
        ((((C22500 * C22703) * cnst20) - ((xCD * C22704) * cnst4)) * C22571) *
        cnst3;
    const double cnst401 =
        (-(((C19488 * C17750) * cnst2) + ((C19579 * C22557) * cnst39))) *
        C22557;
    const double C19440 =
        C22700 - (((C19369 * C17750) * cnst2) + (cnst401 * cnst39));
    const double cnst411 =
        (-(((C19045 * C17742) * cnst2) + ((C19440 * C22556) * cnst39))) *
        C22556;
    const double cnst417 =
        ((C22694 - (((C18474 * C17742) * cnst2) + (cnst411 * cnst39))) *
         C22552) *
        cnst39;
    const double C23990 = (C18485 - C23975) * cnst72;
    const double C23967 = C22504 * q;
    const double C23992 = (C19302 - C23977) * cnst72;
    const double C23968 = C22506 * q;
    const double C19575 = (cnst180 * C22527) * cnst3;
    const double C22434 =
        -(((C19484 * C17750) * cnst2) + ((C19575 * C23968) * cnst184));
    const double C19436 =
        C23992 - (((C22263 * C17750) * cnst2) + ((C22434 * C23968) * cnst184));
    const double C20710 =
        -(((C19041 * C17742) * cnst2) + ((C19436 * C23967) * cnst184));
    const double cnst439 = (C23990 - (((C18512 * C17742) * cnst2) +
                                      ((C20710 * C23967) * cnst184))) *
                           C22497;
    const double C22685 = (C10412 - C22561) * cnst72;
    const double C10364 =
        C22685 - (((C10533 * C17742) * cnst2) + ((C18474 * C22556) * cnst39));
    const double C17870 =
        ((((cnst439 * cnst179) - ((C10364 * C17738) * cnst2)) - cnst417) * p) *
        cnst4;
    const double cnst450 =
        (((C17772 - ((C10063 * C17849) * cnst4)) - C17870) * p) * cnst4;
    const double C2937 = (C17772 - ((C2928 * C17849) * cnst4)) - cnst450;
    const double C2065 = C2937 + (yAB * C3379);
    const double C728 = C2065 + (zCD * C2049);
    gx[17] += cnst0 * C728;
    gz[11] += cnst0 * C728;
    const double C22623 = (C18194 * C22497) * cnst179;
    const double C9350 =
        (C22623 - ((C11477 * C17738) * cnst2)) - (C22500 * C22553);
    const double C17814 = C9350 * cnst1;
    const double C17846 = C17742 + (de * yCD);
    const double C17757 = C9593 * cnst4;
    const double C17774 = C9850 * p;
    const double C6005 = (C17814 - (C17846 * C17757)) - (C17774 * cnst4);
    const double C22626 = (C18305 * C22497) * cnst179;
    const double C9730 =
        (C22626 - ((C10621 * C17738) * cnst2)) - (C22500 * cnst249);
    const double C17820 = C9730 * cnst1;
    const double C17781 = C10063 * p;
    const double C6140 = (C17820 - (C17846 * C17842)) - (C17781 * cnst4);
    const double C4777 = C6140 + (zAB * C6005);
    const double C18088 = C17072 * cnst1;
    const double cnst467 = C15624 * cnst4;
    const double C12891 = (C18088 - (C17846 * cnst467)) - (C22502 * C18036);
    const double C17946 = C12891 * cnst1;
    const double C18077 = C15007 * cnst1;
    const double C6053 = (C18077 - (C17846 * C18020)) - (p * cnst130);
    const double C17892 = C6053 * cnst4;
    const double C18008 = C14977 * cnst1;
    const double C5459 = (C18008 - (C17846 * cnst109)) - C18112;
    const double cnst478 = (C5459 * p) * cnst4;
    const double C6021 = (C17946 - (C17845 * C17892)) - cnst478;
    const double C17767 = C9730 * cnst4;
    const double C22630 = (C18485 * C22497) * cnst179;
    const double C10395 =
        (C22630 - ((C10412 * C17738) * cnst2)) - (C22500 * C22561);
    const double C17796 = C10395 * p;
    const double C8894 = (C17814 - (C17849 * C17767)) - (C17796 * cnst4);
    const double C8830 =
        ((C8894 * cnst1) - ((C8822 * C17846) * cnst4)) - cnst450;
    const double C7468 = C8830 + (zAB * C6021);
    const double res0 = cnst0 * (C7468 + (zCD * C4777));
    gx[23] += res0;
    gy[20] += res0;
    const double C7459 = C8822 + (zAB * C3371);
    const double res1 = cnst0 * (C7468 + (yCD * C7459));
    gx[25] += res1;
    gz[19] += res1;
    const double C19642 =
        ((((C22504 * C22692) * cnst20) - ((yCD * C22693) * cnst4)) * C22571) *
        cnst3;
    const double C22596 = (C19642 * C18147) * cnst39;
    const double C14278 =
        ((((C22504 * C22686) * cnst20) - ((yCD * C22687) * cnst4)) * C22571) *
        cnst3;
    const double C12830 =
        (C22623 - ((C14278 * C17742) * cnst2)) - (C22504 * C22596);
    const double C20381 =
        ((((C22504 * C22695) * cnst20) - ((yCD * C22696) * cnst4)) * C22571) *
        cnst3;
    const double C22603 = (C20381 * C18147) * cnst39;
    const double C22644 = (C18937 * C22497) * cnst179;
    const double C19735 =
        (C22644 - ((C19642 * C17742) * cnst2)) - (C22504 * C22603);
    const double cnst523 = (C19735 * C18147) * cnst39;
    const double C12450 = -(((C12830 * C17738) * cnst2) + (C22500 * cnst523));
    const double C17944 = C12450 * cnst1;
    const double C20762 =
        ((((C22504 * C22698) * cnst20) - ((yCD * C22699) * cnst4)) * C22571) *
        cnst3;
    const double C22607 = (C20762 * C18147) * cnst39;
    const double C20498 = -(((C20381 * C17750) * cnst2) + (C22506 * C22607));
    const double cnst537 = (C20498 * C18147) * cnst39;
    const double C22668 = (C20574 * C22497) * cnst179;
    const double C19779 = -(((C19642 * C17750) * cnst2) + (C22506 * C22603));
    const double cnst547 =
        (((C22668 - ((C19779 * C17742) * cnst2)) - (C22504 * cnst537)) *
         C22552) *
        cnst39;
    const double cnst549 = (C19779 * C18147) * cnst39;
    const double C13448 = -(((C14278 * C17750) * cnst2) + (C22506 * C22596));
    const double C13155 =
        (C22626 - ((C13448 * C17742) * cnst2)) - (C22504 * cnst549);
    const double C13854 = -(((C13155 * C17738) * cnst2) + cnst547);
    const double C17975 = C13854 * cnst4;
    const double C22712 = (C20381 - C22607) * cnst72;
    const double C20933 =
        ((((C22504 * C22701) * cnst20) - ((yCD * C22702) * cnst4)) * C22571) *
        cnst3;
    const double C22608 = (C20933 * C18147) * cnst39;
    const double C20831 = -(((C20762 * C17750) * cnst2) + (C22506 * C22608));
    const double cnst576 = (C20831 * C18147) * cnst39;
    const double C20512 =
        C22712 - (((C20498 * C17750) * cnst2) + (C22506 * cnst576));
    const double C22606 = (C20512 * C18147) * cnst39;
    const double C22647 = (C19041 * C22497) * cnst179;
    const double C22710 = (C19642 - C22603) * cnst72;
    const double C19793 =
        C22710 - (((C19779 * C17750) * cnst2) + (C22506 * cnst537));
    const double C19940 =
        (C22647 - ((C19793 * C17742) * cnst2)) - (C22504 * C22606);
    const double C22598 = (C19793 * C18147) * cnst39;
    const double C22705 = (C14278 - C22596) * cnst72;
    const double C13245 =
        C22705 - (((C13448 * C17750) * cnst2) + (C22506 * cnst549));
    const double C13360 =
        (C22630 - ((C13245 * C17742) * cnst2)) - (C22504 * C22598);
    const double C13345 =
        -(((C13360 * C17738) * cnst2) + ((C19940 * C22552) * cnst39));
    const double C17933 = C13345 * p;
    const double C8846 = (C17944 - (C17849 * C17975)) - (C17933 * cnst4);
    const double C7486 = C8846 + (zAB * C6053);
    const double res2 = cnst0 * (C7468 + (xCD * C7486));
    gy[24] += res2;
    gz[21] += res2;
    const double C17954 = C13448 * cnst1;
    const double C12583 = -(((C13448 * C17738) * cnst2) + (C22500 * cnst549));
    const double C17900 = C12583 * cnst4;
    const double C12213 = -(((C14278 * C17738) * cnst2) + (C22500 * C22596));
    const double C19627 = -(((C19642 * C17738) * cnst2) + (C22500 * C22603));
    const double cnst619 = (C19627 * C18147) * cnst39;
    const double C12183 =
        C22705 - (((C12213 * C17738) * cnst2) + (C22500 * cnst619));
    const double C20395 = -(((C20381 * C17738) * cnst2) + (C22500 * C22607));
    const double cnst631 = (C20395 * C18147) * cnst39;
    const double C19628 =
        C22710 - (((C19627 * C17738) * cnst2) + (C22500 * cnst631));
    const double cnst635 = (C19628 * C18147) * cnst39;
    const double C12391 = -(((C12183 * C17750) * cnst2) + (C22506 * cnst635));
    const double C17886 = C12391 * p;
    const double C3554 = (C17954 - (C17845 * C17900)) - (C17886 * cnst4);
    const double C4933 = C6140 + (yAB * C3554);
    const double C17958 = C14278 * cnst1;
    const double cnst641 = C13448 * cnst4;
    const double C17928 = C13245 * cnst1;
    const double C16833 = (C17958 - (C17849 * cnst641)) - (C22502 * C17928);
    const double C18085 = C16833 * cnst1;
    const double C17947 = C12213 * cnst1;
    const double C13229 = -(((C13245 * C17738) * cnst2) + (C22500 * C22598));
    const double cnst651 = C13229 * cnst4;
    const double C8918 = (C17947 - (C17849 * C17900)) - (p * cnst651);
    const double cnst653 = C8918 * cnst4;
    const double C17878 = C12183 * cnst1;
    const double cnst656 = C12391 * cnst4;
    const double C22706 = (C13245 - C22598) * cnst72;
    const double C19794 = -(((C19793 * C17738) * cnst2) + (C22500 * C22606));
    const double C12670 =
        C22706 - (((C13229 * C17738) * cnst2) + ((C19794 * C22552) * cnst39));
    const double C17987 = (C12670 * p) * cnst4;
    const double C8189 = (C17878 - (C17849 * cnst656)) - C17987;
    const double cnst669 = (C8189 * p) * cnst4;
    const double C8902 = (C18085 - (C17845 * cnst653)) - cnst669;
    const double C7624 = C8830 + (yAB * C8902);
    const double res3 = cnst0 * (C7624 + (zCD * C4933));
    gx[95] += res3;
    gy[92] += res3;
    const double C7615 = C8822 + (yAB * C8894);
    const double res4 = cnst0 * (C7624 + (yCD * C7615));
    gx[97] += res4;
    gz[91] += res4;
    const double C7642 = C8846 + (yAB * C8918);
    const double res5 = cnst0 * (C7624 + (xCD * C7642));
    gy[96] += res5;
    gz[93] += res5;
    const double C17821 = C10621 * cnst1;
    const double C17790 = C10320 * cnst4;
    const double C17782 = C10078 * p;
    const double C6410 = (C17821 - (C17846 * C17790)) - (C17782 * cnst4);
    const double C5089 = C6140 + (xAB * C6410);
    const double C17825 = C11477 * cnst1;
    const double cnst680 = C10621 * cnst4;
    const double C17795 = C10412 * cnst1;
    const double C16804 = (C17825 - (C17849 * cnst680)) - (C22502 * C17795);
    const double cnst684 = C16804 * cnst1;
    const double C17812 = C9987 * cnst1;
    const double C17801 = C10533 * p;
    const double C9092 = (C17812 - (C17849 * C17790)) - (C17801 * cnst4);
    const double C17791 = C9092 * cnst4;
    const double C17773 = C9867 * cnst1;
    const double cnst690 = C10078 * cnst4;
    const double C17862 = (C10364 * p) * cnst4;
    const double C8390 = (C17773 - (C17849 * cnst690)) - C17862;
    const double C17860 = (C8390 * p) * cnst4;
    const double C9100 = (cnst684 - (C17846 * C17791)) - C17860;
    const double C7780 = C8830 + (xAB * C9100);
    const double res6 = cnst0 * (C7780 + (zCD * C5089));
    gx[32] += res6;
    gy[29] += res6;
    const double C7771 = C8822 + (xAB * C9092);
    const double res7 = cnst0 * (C7780 + (yCD * C7771));
    gx[34] += res7;
    gz[28] += res7;
    const double C17923 = C13155 * cnst4;
    const double C17934 = C13360 * p;
    const double C9116 =
        ((C12830 * cnst1) - (C17849 * C17923)) - (C17934 * cnst4);
    const double C7798 = C8846 + (xAB * C9116);
    const double res8 = cnst0 * (C7780 + (xCD * C7798));
    gy[33] += res8;
    gz[30] += res8;
    const double C7849 = C8390 + (yAB * C9092);
    const double C16242 =
        (C22623 - ((C17072 * C17750) * cnst2)) - (C22506 * C22609);
    const double C21222 =
        (C22644 - ((C21086 * C17750) * cnst2)) - (C22506 * C22615);
    const double cnst714 = (C21222 * C18147) * cnst39;
    const double C15949 = -(((C16242 * C17742) * cnst2) + (C22504 * cnst714));
    const double C18082 = C15949 * cnst1;
    const double C9084 = (C18082 - (C17845 * C17791)) - cnst315;
    const double C15715 =
        (C22628 - ((C15510 * C17750) * cnst2)) - (C22506 * C22610);
    const double C18051 = C15715 * cnst1;
    const double C8382 = (C18051 - ((C8390 * C17845) * cnst4)) - cnst450;
    const double C7848 = C8382 + (yAB * C9084);
    const double C1054 = C7848 + (xCD * C7849);
    gz[36] += cnst0 * C1054;
    gx[42] += cnst0 * C1054;
    const double C3126 = (C17928 - (C17845 * cnst651)) - C17987;
    const double C2346 = C3126 + (zAB * C3554);
    const double cnst731 = C3554 * cnst4;
    const double cnst735 = (C6140 * p) * cnst4;
    const double C3562 = (C17820 - (C17846 * cnst731)) - cnst735;
    const double C17794 = C10395 * cnst1;
    const double cnst744 =
        (((C17794 - ((C10518 * C17846) * cnst4)) - C17870) * p) * cnst4;
    const double C3135 = (C17794 - ((C3126 * C17846) * cnst4)) - cnst744;
    const double C2354 = C3135 + (zAB * C3562);
    const double C952 = C2354 + (yCD * C2346);
    gx[103] += cnst0 * C952;
    gy[100] += cnst0 * C952;
    const double cnst746 = C10533 * cnst4;
    const double C5861 = (C17795 - (C17846 * cnst746)) - C17862;
    const double C5245 = C5861 + (zAB * C6410);
    const double C17952 = C13155 * cnst1;
    const double cnst750 = C6410 * cnst4;
    const double C6402 = (C17952 - (C17845 * cnst750)) - cnst735;
    const double C17940 = C13360 * cnst1;
    const double C5853 = (C17940 - ((C5861 * C17845) * cnst4)) - cnst744;
    const double C5244 = C5853 + (zAB * C6402);
    const double C1115 = C5244 + (xCD * C5245);
    gy[45] += cnst0 * C1115;
    gx[48] += cnst0 * C1115;
    const double cnst760 = (C8846 * p) * cnst4;
    const double C6061 = (C17944 - (C17849 * C17892)) - cnst760;
    const double C17951 = C13854 * cnst1;
    const double C22713 = (C20762 - C22608) * cnst72;
    const double C21023 =
        ((((C22504 * C22703) * cnst20) - ((yCD * C22704) * cnst4)) * C22571) *
        cnst3;
    const double cnst783 =
        (-(((C20933 * C17750) * cnst2) + ((C21023 * C22557) * cnst39))) *
        C22557;
    const double C20886 =
        C22713 - (((C20831 * C17750) * cnst2) + (cnst783 * cnst39));
    const double C20674 =
        ((C20498 - cnst576) * cnst2) -
        (((C20512 * C17750) * cnst2) + ((C20886 * C22557) * cnst39));
    const double C19221 =
        ((C20574 - cnst297) * cnst2) -
        (((C19041 * C17750) * cnst2) + ((C19436 * C23968) * cnst184));
    const double C22652 = (C19221 * C22497) * cnst179;
    const double C20006 = ((C19779 - cnst537) * cnst2) -
                          (((C19793 * C17750) * cnst2) + (C22506 * C22606));
    const double C20314 =
        (C22652 - ((C20006 * C17742) * cnst2)) - ((C20674 * C22556) * cnst39);
    const double C22602 = (C20006 * C18147) * cnst39;
    const double C18539 = ((C18305 - cnst237) * cnst2) -
                          (((C18485 * C17750) * cnst2) + (C22506 * C23975));
    const double C22632 = (C18539 * C22497) * cnst179;
    const double C13449 = ((C13448 - cnst549) * cnst2) -
                          (((C13245 * C17750) * cnst2) + (C22506 * C22598));
    const double C13594 =
        (C22632 - ((C13449 * C17742) * cnst2)) - (C22504 * C22602);
    const double cnst832 =
        ((-(((C13594 * C17738) * cnst2) + ((C20314 * C22552) * cnst39))) * p) *
        cnst4;
    const double cnst833 =
        (((C17975 - ((C13345 * C17849) * cnst4)) - cnst832) * p) * cnst4;
    const double C6196 =
        (((C6053 * cnst1) - ((C8846 * C17849) * cnst4)) + C17951) - cnst833;
    const double C4846 = C6196 + (zAB * C6061);
    const double C793 = C4846 + (zCD * C7486);
    gy[26] += cnst0 * C793;
    gz[23] += cnst0 * C793;
    const double C17953 = C12583 * cnst1;
    const double C15037 = -(((C12213 * C17849) + (C12583 * p)) * cnst4);
    const double cnst838 = C15037 * cnst1;
    const double C13433 = -(((C13449 * C17738) * cnst2) + (C22500 * C22602));
    const double C8490 = (C17900 - (C17849 * cnst651)) - ((C13433 * p) * cnst4);
    const double C6268 =
        ((cnst838 - (C17849 * cnst653)) + C17953) - ((C8490 * p) * cnst4);
    const double C5002 = C6196 + (yAB * C6268);
    const double C919 = C5002 + (zCD * C7642);
    gy[98] += cnst0 * C919;
    gz[95] += cnst0 * C919;
    const double cnst853 = C9116 * cnst4;
    const double cnst857 = C13360 * cnst4;
    const double C17941 = C13594 * p;
    const double C8567 = (C17923 - (C17849 * cnst857)) - (C17941 * cnst4);
    const double cnst862 = (C8567 * p) * cnst4;
    const double C6466 = ((C17946 - (C17849 * cnst853)) + C17952) - cnst862;
    const double C5158 = C6196 + (xAB * C6466);
    const double C1045 = C5158 + (zCD * C7798);
    gy[35] += cnst0 * C1045;
    gz[32] += cnst0 * C1045;
    const double C7720 = C8490 + (zAB * C8918);
    const double C15377 = -(((C16242 * C17738) * cnst2) + (C22500 * cnst714));
    const double C18083 = C15377 * cnst1;
    const double C8926 = (C18083 - (C17846 * cnst653)) - cnst760;
    const double C16039 =
        ((C22626 - ((C16242 * C17750) * cnst2)) - (C22506 * cnst714)) + C22714;
    const double C22653 = (C19302 * C22497) * cnst179;
    const double C21938 =
        (C22653 - ((C21822 * C17750) * cnst2)) - (C22506 * C22618);
    const double cnst885 = (C21938 * C18147) * cnst39;
    const double C21236 =
        ((C22668 - ((C21222 * C17750) * cnst2)) - (C22506 * cnst885)) + C22719;
    const double C22611 = (C21236 * C18147) * cnst39;
    const double C16023 = -(((C16039 * C17738) * cnst2) + (C22500 * C22611));
    const double C18057 = C16023 * cnst1;
    const double C8499 = (C18057 - ((C8490 * C17846) * cnst4)) - cnst833;
    const double C7728 = C8499 + (zAB * C8926);
    const double C956 = C7728 + (yCD * C7720);
    gz[103] += cnst0 * C956;
    gy[106] += cnst0 * C956;
    const double C4674 = C5459 + (xAB * C6053);
    const double C18164 = -(((C18194 * C17738) * cnst2) + (C22500 * C23971));
    const double C18921 = -(((C18937 * C17738) * cnst2) + (C22500 * C23976));
    const double cnst911 = (C18921 * q) * cnst184;
    const double C18145 =
        C23989 - (((C18164 * C17738) * cnst2) + (C22500 * cnst911));
    const double C22620 = (C18145 * C22497) * cnst179;
    const double C12303 =
        (C22620 - ((C12183 * C17742) * cnst2)) - (C22504 * cnst635);
    const double C17889 = C12303 * cnst1;
    const double C20776 = -(((C20762 * C17738) * cnst2) + (C22500 * C22608));
    const double cnst929 = (C20776 * C18147) * cnst39;
    const double C20416 =
        C22712 - (((C20395 * C17738) * cnst2) + (C22500 * cnst929));
    const double cnst933 = (C20416 * C18147) * cnst39;
    const double cnst937 =
        ((-(((C19628 * C17750) * cnst2) + (C22506 * cnst933))) * C22556) *
        cnst39;
    const double C19324 = -(((C19302 * C17738) * cnst2) + (C22500 * C23977));
    const double cnst947 = (C19324 * q) * cnst184;
    const double C18958 =
        C23991 - (((C18921 * C17738) * cnst2) + (C22500 * cnst947));
    const double cnst951 = (C18958 * q) * cnst184;
    const double C19760 = -(((C18145 * C17750) * cnst2) + (C22506 * cnst951));
    const double C12538 =
        (((C19760 * C22497) * cnst179) - ((C12391 * C17742) * cnst2)) - cnst937;
    const double C22711 = (C19793 - C22606) * cnst72;
    const double cnst967 =
        (-(((C20512 * C17738) * cnst2) + ((C20886 * C22552) * cnst39))) *
        C22552;
    const double cnst973 =
        ((C22711 - (((C19794 * C17738) * cnst2) + (cnst967 * cnst39))) *
         C22556) *
        cnst39;
    const double C23965 = C22500 * q;
    const double C19206 =
        -(((C19041 * C17738) * cnst2) + ((C19436 * C23965) * cnst184));
    const double C18320 = -(((C18485 * C17738) * cnst2) + (C22500 * C23975));
    const double cnst988 = (C23990 - (((C18320 * C17738) * cnst2) +
                                      ((C19206 * C23965) * cnst184))) *
                           C22497;
    const double C17997 =
        ((((cnst988 * cnst179) - ((C12670 * C17742) * cnst2)) - cnst973) * p) *
        cnst4;
    const double C18116 =
        (((C17889 - ((C12538 * C17849) * cnst4)) - C17997) * p) * cnst4;
    const double C5467 = (C17889 - ((C5459 * C17849) * cnst4)) - C18116;
    const double C4690 = C5467 + (xAB * C6061);
    const double C667 = C4690 + (zCD * C4674);
    gy[8] += cnst0 * C667;
    gz[5] += cnst0 * C667;
    const double C7564 = C8189 + (xAB * C8918);
    const double C15185 =
        (C22620 - ((C14977 * C17750) * cnst2)) - (C22506 * cnst106);
    const double C18029 = C15185 * cnst1;
    const double C8197 = (C18029 - ((C8189 * C17846) * cnst4)) - C18116;
    const double C7572 = C8197 + (xAB * C8926);
    const double C830 = C7572 + (yCD * C7564);
    gz[85] += cnst0 * C830;
    gy[88] += cnst0 * C830;
    const double C18074 = C15244 * cnst1;
    const double C15625 = ((C15624 - cnst67) * cnst2) -
                          (((C15510 * C17742) * cnst2) + (C22504 * C22610));
    const double C21277 = ((C21179 - cnst125) * cnst2) -
                          (((C21193 * C17742) * cnst2) + (C22504 * C22616));
    const double C22613 = (C21277 * C18147) * cnst39;
    const double C15609 = -(((C15625 * C17738) * cnst2) + (C22500 * C22613));
    const double C5610 = (C18020 - (C17846 * cnst130)) - ((C15609 * p) * cnst4);
    const double C8719 =
        ((cnst838 - (C17846 * C17892)) + C18074) - ((C5610 * p) * cnst4);
    const double cnst1033 =
        ((-(((C21222 * C17742) * cnst2) + (C22504 * cnst885))) * C22552) *
        cnst39;
    const double C16648 = -(((C15949 * C17738) * cnst2) + cnst1033);
    const double C18081 = C16648 * cnst1;
    const double C18105 = C16648 * cnst4;
    const double C22646 = (C18986 * C22497) * cnst179;
    const double cnst1047 =
        (((C22646 - ((C21193 * C17750) * cnst2)) - (C22506 * C22616)) *
         C22552) *
        cnst39;
    const double C15700 = -(((C15715 * C17738) * cnst2) + cnst1047);
    const double C22722 = (C22200 - C22619) * cnst72;
    const double C22461 =
        ((((C22506 * C22703) * cnst20) - ((zCD * C22704) * cnst4)) * C22571) *
        cnst3;
    const double cnst1067 =
        (-(((C22371 * C17742) * cnst2) + ((C22461 * C22556) * cnst39))) *
        C22556;
    const double cnst1073 =
        ((C22722 - (((C22241 * C17742) * cnst2) + (cnst1067 * cnst39))) *
         C22556) *
        cnst39;
    const double C22071 =
        ((C21884 - cnst149) * cnst2) - (((C21898 * C17742) * cnst2) + cnst1073);
    const double C20983 =
        -(((C19484 * C17742) * cnst2) + ((C19575 * C23967) * cnst184));
    const double C19422 =
        C23992 - (((C20799 * C17742) * cnst2) + ((C20983 * C23967) * cnst184));
    const double C19176 =
        ((C20439 - cnst373) * cnst2) -
        (((C18986 * C17742) * cnst2) + ((C19422 * C23967) * cnst184));
    const double C22649 = (C19176 * C22497) * cnst179;
    const double C21688 =
        (C22649 - ((C21277 * C17750) * cnst2)) - ((C22071 * C22557) * cnst39);
    const double C18363 = ((C18260 - cnst335) * cnst2) -
                          (((C18336 * C17742) * cnst2) + (C22504 * C23974));
    const double C22629 = (C18363 * C22497) * cnst179;
    const double C15861 =
        (C22629 - ((C15625 * C17750) * cnst2)) - (C22506 * C22613);
    const double cnst1114 =
        ((-(((C15861 * C17738) * cnst2) + ((C21688 * C22552) * cnst39))) * p) *
        cnst4;
    const double C17989 =
        (((C18105 - ((C15700 * C17846) * cnst4)) - cnst1114) * p) * cnst4;
    const double C8854 =
        (((C8918 * cnst1) - ((C8846 * C17846) * cnst4)) + C18081) - C17989;
    const double C7494 = C8854 + (zAB * C8719);
    const double C767 = C7494 + (yCD * C7486);
    gz[22] += cnst0 * C767;
    gy[25] += cnst0 * C767;
    const double C7650 = C8854 + (yAB * C8926);
    const double C893 = C7650 + (yCD * C7642);
    gz[94] += cnst0 * C893;
    gy[97] += cnst0 * C893;
    const double C18053 = C15949 * cnst4;
    const double cnst1121 = C15715 * cnst4;
    const double C18049 = C15861 * p;
    const double C5756 = (C18053 - (C17846 * cnst1121)) - (C18049 * cnst4);
    const double C17990 = (C5756 * p) * cnst4;
    const double C9124 = ((C18085 - (C17846 * cnst853)) + C18082) - C17990;
    const double C7806 = C8854 + (xAB * C9124);
    const double C1019 = C7806 + (yCD * C7798);
    gz[31] += cnst0 * C1019;
    gy[34] += cnst0 * C1019;
    const double C4752 = C5610 + (yAB * C6053);
    const double C12716 =
        ((C22624 - ((C12830 * C17742) * cnst2)) - (C22504 * cnst523)) + C22705;
    const double C20444 =
        (C22653 - ((C20381 * C17742) * cnst2)) - (C22504 * C22607);
    const double cnst1141 = (C20444 * C18147) * cnst39;
    const double cnst1148 =
        (((C20439 * C22497) * cnst179) - ((C19735 * C17742) * cnst2)) -
        (C22504 * cnst1141);
    const double C19749 = cnst1148 + C22710;
    const double C22597 = (C19749 * C18147) * cnst39;
    const double C12700 = -(((C12716 * C17738) * cnst2) + (C22500 * C22597));
    const double C17905 = C12700 * cnst1;
    const double C5619 = (C17905 - ((C5610 * C17849) * cnst4)) - C17989;
    const double C4768 = C5619 + (yAB * C6061);
    const double C730 = C4768 + (zCD * C4752);
    gy[17] += cnst0 * C730;
    gz[14] += cnst0 * C730;
    const double C17838 = C10320 * p;
    const double C16549 = -(((C9987 * C17849) + C17838) * cnst4);
    const double cnst1158 = C16549 * cnst1;
    const double C14960 = ((C15007 - cnst84) * cnst2) -
                          (((C14977 * C17738) * cnst2) + (C22500 * cnst106));
    const double C22214 = -(((C22200 * C17738) * cnst2) + (C22500 * C22619));
    const double cnst1183 = (C22214 * C18147) * cnst39;
    const double C21857 =
        C22721 - (((C21836 * C17738) * cnst2) + (C22500 * cnst1183));
    const double cnst1187 = (C21857 * C18147) * cnst39;
    const double C21100 = ((C21071 - cnst102) * cnst2) -
                          (((C21072 * C17738) * cnst2) + (C22500 * cnst1187));
    const double C22612 = (C21100 * C18147) * cnst39;
    const double C15082 = -(((C14960 * C17742) * cnst2) + (C22504 * C22612));
    const double C2777 = (C18020 - (C17845 * cnst109)) - ((C15082 * p) * cnst4);
    const double C8679 =
        ((cnst1158 - (C17845 * C17759)) + C18074) - ((C2777 * p) * cnst4);
    const double C22645 = (C18958 * C22497) * cnst179;
    const double cnst1205 =
        (((C22645 - ((C21072 * C17750) * cnst2)) - (C22506 * cnst1187)) *
         C22556) *
        cnst39;
    const double C15332 = -(((C15185 * C17742) * cnst2) + cnst1205);
    const double cnst1219 =
        (-(((C22371 * C17738) * cnst2) + ((C22461 * C22552) * cnst39))) *
        C22552;
    const double cnst1225 =
        ((C22722 - (((C22214 * C17738) * cnst2) + (cnst1219 * cnst39))) *
         C22552) *
        cnst39;
    const double C22031 = ((C21836 - cnst1183) * cnst2) -
                          (((C21857 * C17738) * cnst2) + cnst1225);
    const double C19525 =
        -(((C19484 * C17738) * cnst2) + ((C19575 * C23965) * cnst184));
    const double C19393 =
        C23992 - (((C19324 * C17738) * cnst2) + ((C19525 * C23965) * cnst184));
    const double C19135 =
        ((C18921 - cnst947) * cnst2) -
        (((C18958 * C17738) * cnst2) + ((C19393 * C23965) * cnst184));
    const double C22648 = (C19135 * C22497) * cnst179;
    const double C21590 =
        (C22648 - ((C21100 * C17750) * cnst2)) - ((C22031 * C22557) * cnst39);
    const double C18179 = ((C18164 - cnst911) * cnst2) -
                          (((C18145 * C17738) * cnst2) + (C22500 * cnst951));
    const double C22622 = (C18179 * C22497) * cnst179;
    const double C15170 =
        (C22622 - ((C14960 * C17750) * cnst2)) - (C22506 * C22612);
    const double cnst1266 =
        ((-(((C15170 * C17742) * cnst2) + ((C21590 * C22556) * cnst39))) * p) *
        cnst4;
    const double C17855 =
        (((C18105 - ((C15332 * C17845) * cnst4)) - cnst1266) * p) * cnst4;
    const double C8814 =
        (((C9092 * cnst1) - ((C8822 * C17845) * cnst4)) + C18081) - C17855;
    const double C7458 = C8814 + (zAB * C8679);
    const double C739 = C7458 + (xCD * C7459);
    gz[18] += cnst0 * C739;
    gx[24] += cnst0 * C739;
    const double cnst1268 = C8894 * cnst4;
    const double C18030 = C15377 * cnst4;
    const double cnst1272 = C15185 * cnst4;
    const double C18015 = C15170 * p;
    const double C2849 = (C18030 - (C17845 * cnst1272)) - (C18015 * cnst4);
    const double C17851 = (C2849 * p) * cnst4;
    const double C8886 = ((cnst684 - (C17845 * cnst1268)) + C18083) - C17851;
    const double C7614 = C8814 + (yAB * C8886);
    const double C865 = C7614 + (xCD * C7615);
    gz[90] += cnst0 * C865;
    gx[96] += cnst0 * C865;
    const double C7770 = C8814 + (xAB * C9084);
    const double C991 = C7770 + (xCD * C7771);
    gz[27] += cnst0 * C991;
    gx[33] += cnst0 * C991;
    const double C1968 = C2777 + (xAB * C3371);
    const double C18153 =
        (C22644 - ((C18168 * C17738) * cnst2)) - (C22500 * C22579);
    const double cnst1287 = (C18153 * C18147) * cnst39;
    const double cnst1294 =
        (((C18164 * C22497) * cnst179) - ((C9350 * C17738) * cnst2)) -
        (C22500 * cnst1287);
    const double C9318 = cnst1294 + C22684;
    const double C18925 =
        (C22653 - ((C18926 * C17738) * cnst2)) - (C22500 * C22590);
    const double cnst1302 = (C18925 * C18147) * cnst39;
    const double cnst1309 =
        (((C18921 * C22497) * cnst179) - ((C18153 * C17738) * cnst2)) -
        (C22500 * cnst1302);
    const double C18152 = cnst1309 + C22691;
    const double cnst1311 = (C18152 * C18147) * cnst39;
    const double C9444 = -(((C9318 * C17742) * cnst2) + (C22504 * cnst1311));
    const double C17756 = C9444 * cnst1;
    const double C2785 = (C17756 - ((C2777 * C17849) * cnst4)) - C17855;
    const double C1984 = C2785 + (xAB * C3379);
    const double C665 = C1984 + (zCD * C1968);
    gx[8] += cnst0 * C665;
    gz[2] += cnst0 * C665;
    const double C23455 = (cnst180 * C22513) * cnst3;
    const double C23966 = (C18194 * q) * cnst184;
    const double C12133 = -(((C23455 * C17750) * cnst2) + (C22506 * C23966));
    const double cnst1325 = (C18305 * q) * cnst184;
    const double C11212 = -(((C12133 * C17738) * cnst2) + (C22500 * cnst1325));
    const double cnst1328 = C11212 * de;
    const double C6236 =
        -(((cnst1328 + (C12583 * C17846)) + (C13854 * p)) * cnst4);
    const double C23987 = (C23455 - C23966) * cnst72;
    const double C11473 = -(((C23455 * C17738) * cnst2) + (C22500 * C23966));
    const double cnst1341 = (C18164 * q) * cnst184;
    const double C9346 =
        C23987 - (((C11473 * C17738) * cnst2) + (C22500 * cnst1341));
    const double cnst1347 = (C18145 * q) * cnst184;
    const double C9726 = -(((C9346 * C17750) * cnst2) + (C22506 * cnst1347));
    const double cnst1350 = C9726 * de;
    const double C5507 =
        -(((cnst1350 + (C12391 * C17846)) + (C12538 * p)) * cnst4);
    const double C4882 = C5507 + (xAB * C6236);
    const double C11343 = -(((C12133 * C17742) * cnst2) + (C22504 * cnst1325));
    const double C11081 =
        -(((C11343 * C17738) * cnst2) + ((C18606 * C23965) * cnst184));
    const double C23425 = C11081 * p;
    const double C11227 = -(((C11212 * C17846) + C23425) * cnst4);
    const double C12118 =
        -(((C9726 * C17742) * cnst2) + ((C19760 * C23967) * cnst184));
    const double C23410 = C12118 * p;
    const double C9742 = -(((C9726 * C17846) + C23410) * cnst4);
    const double C2181 = C9742 + (xAB * C11227);
    const double cnst1382 = C11081 * de;
    const double C22657 = (C19484 * C22497) * cnst179;
    const double C20804 =
        (C22657 - ((C20762 * C17742) * cnst2)) - (C22504 * C22608);
    const double cnst1394 = (C20804 * C18147) * cnst39;
    const double cnst1401 =
        (((C20799 * C22497) * cnst179) - ((C20444 * C17742) * cnst2)) -
        (C22504 * cnst1394);
    const double C20458 = cnst1401 + C22712;
    const double C22605 = (C20458 * C18147) * cnst39;
    const double cnst1405 =
        ((-(((C19749 * C17750) * cnst2) + (C22506 * C22605))) * C22552) *
        cnst39;
    const double C12921 = -(((C12716 * C17750) * cnst2) + (C22506 * C22597));
    const double C12906 = -(((C12921 * C17738) * cnst2) + cnst1405);
    const double C6164 = (C17953 - ((cnst1382 + (C13854 * C17846)) * cnst4)) -
                         ((C12906 * p) * cnst4);
    const double C6244 =
        (C17953 - (((C11227 * de) + (C6236 * C17846)) * cnst4)) -
        ((C6164 * p) * cnst4);
    const double C17899 = C12391 * cnst1;
    const double cnst1421 = C12118 * de;
    const double cnst1426 = (C19749 - C22605) * cnst72;
    const double C22659 = (C19575 * C22497) * cnst179;
    const double cnst1432 = ((C22659 - ((C20933 * C17742) * cnst2)) -
                             ((C21023 * C22556) * cnst39)) *
                            C22556;
    const double cnst1439 =
        (((C20983 * C22497) * cnst179) - ((C20804 * C17742) * cnst2)) -
        (cnst1432 * cnst39);
    const double C20859 = cnst1439 + C22713;
    const double cnst1445 =
        (-(((C20458 * C17738) * cnst2) + ((C20859 * C22552) * cnst39))) *
        C22552;
    const double C19750 = -(((C19749 * C17738) * cnst2) + (C22500 * C22605));
    const double cnst1454 =
        (cnst1426 - (((C19750 * C17738) * cnst2) + (cnst1445 * cnst39))) *
        C22557;
    const double cnst1456 = (C12716 - C22597) * cnst72;
    const double C12493 =
        cnst1456 - (((C12700 * C17738) * cnst2) + ((C19750 * C22552) * cnst39));
    const double C12641 =
        (C17899 - ((cnst1421 + (C12538 * C17846)) * cnst4)) -
        (((-(((C12493 * C17750) * cnst2) + (cnst1454 * cnst39))) * p) * cnst4);
    const double C5515 =
        (C17899 - (((C9742 * de) + (C5507 * C17846)) * cnst4)) -
        ((C12641 * p) * cnst4);
    gy[85] += cnst0 * (((C5515 + (xAB * C6244)) + C2181) + (yCD * C4882));
    const double C12103 = -(((C23455 * C17742) * cnst2) + (C22504 * C23966));
    const double cnst1473 = (C18260 * q) * cnst184;
    const double C10949 = -(((C12103 * C17738) * cnst2) + (C22500 * cnst1473));
    const double cnst1476 = C10949 * de;
    const double C8735 =
        -(((cnst1476 + (C15244 * C17849)) + (C16648 * p)) * cnst4);
    const double C9894 =
        C23987 - (((C12103 * C17742) * cnst2) + (C22504 * cnst1473));
    const double C23969 = (C18336 * q) * cnst184;
    const double C9879 = -(((C9894 * C17738) * cnst2) + (C22500 * C23969));
    const double cnst1490 = C9879 * de;
    const double C8292 =
        -(((cnst1490 + (C15494 * C17849)) + (C15700 * p)) * cnst4);
    const double C7434 = C8292 + (yAB * C8735);
    const double C10979 = -(((C10949 * C17849) + C23425) * cnst4);
    const double C10271 = -(((C9894 * C17750) * cnst2) + (C22506 * C23969));
    const double C11857 =
        -(((C10271 * C17738) * cnst2) + ((C18404 * C23965) * cnst184));
    const double C23415 = C11857 * p;
    const double C9939 = -(((C9879 * C17849) + C23415) * cnst4);
    const double C2046 = C9939 + (yAB * C10979);
    const double C22269 =
        (C22657 - ((C22200 * C17750) * cnst2)) - (C22506 * C22619);
    const double cnst1528 = (C22269 * C18147) * cnst39;
    const double cnst1535 =
        (((C22263 * C22497) * cnst179) - ((C21938 * C17750) * cnst2)) -
        (C22506 * cnst1528);
    const double C21952 = cnst1535 + C22721;
    const double C22617 = (C21952 * C18147) * cnst39;
    const double C21383 = -(((C21236 * C17742) * cnst2) + (C22504 * C22617));
    const double C16154 = -(((C16039 * C17742) * cnst2) + (C22504 * C22611));
    const double C16139 =
        -(((C16154 * C17738) * cnst2) + ((C21383 * C22552) * cnst39));
    const double C8870 = (C18074 - ((cnst1382 + (C16648 * C17849)) * cnst4)) -
                         ((C16139 * p) * cnst4);
    const double C8743 =
        (C18074 - (((C10979 * de) + (C8735 * C17849)) * cnst4)) -
        ((C8870 * p) * cnst4);
    const double C18035 = C15494 * cnst1;
    const double cnst1555 = C11857 * de;
    const double C22720 = (C21236 - C22617) * cnst72;
    const double cnst1565 = ((C22659 - ((C22371 * C17750) * cnst2)) -
                             ((C22461 * C22557) * cnst39)) *
                            C22557;
    const double cnst1572 =
        (((C22434 * C22497) * cnst179) - ((C22269 * C17750) * cnst2)) -
        (cnst1565 * cnst39);
    const double C22324 = cnst1572 + C22722;
    const double cnst1578 =
        (-(((C21952 * C17742) * cnst2) + ((C22324 * C22556) * cnst39))) *
        C22556;
    const double cnst1584 =
        ((C22720 - (((C21383 * C17742) * cnst2) + (cnst1578 * cnst39))) *
         C22552) *
        cnst39;
    const double C22715 = (C16039 - C22611) * cnst72;
    const double C15993 =
        C22715 - (((C16154 * C17742) * cnst2) + ((C21383 * C22556) * cnst39));
    const double C15730 =
        (C18035 - ((cnst1555 + (C15700 * C17849)) * cnst4)) -
        (((-(((C15993 * C17738) * cnst2) + cnst1584)) * p) * cnst4);
    const double C8301 =
        (C18035 - (((C9939 * de) + (C8292 * C17849)) * cnst4)) -
        ((C15730 * p) * cnst4);
    gz[17] += cnst0 * (((C8301 + (yAB * C8743)) + C2046) + (zCD * C7434));
    const double C9589 = -(((C9346 * C17742) * cnst2) + (C22504 * cnst1347));
    const double cnst1599 = C9589 * de;
    const double C8141 =
        -(((cnst1599 + (C15097 * C17849)) + (C15332 * p)) * cnst4);
    const double C7356 = C8141 + (xAB * C8735);
    const double C9620 = -(((C9589 * C17849) + C23410) * cnst4);
    const double C1965 = C9620 + (xAB * C10979);
    const double C18019 = C15097 * cnst1;
    const double cnst1624 =
        (-(((C21952 * C17738) * cnst2) + ((C22324 * C22552) * cnst39))) *
        C22552;
    const double C21237 = -(((C21236 * C17738) * cnst2) + (C22500 * C22617));
    const double cnst1634 =
        ((C22720 - (((C21237 * C17738) * cnst2) + (cnst1624 * cnst39))) *
         C22556) *
        cnst39;
    const double C15464 =
        C22715 - (((C16023 * C17738) * cnst2) + ((C21237 * C22552) * cnst39));
    const double C15347 =
        (C18019 - ((cnst1421 + (C15332 * C17849)) * cnst4)) -
        (((-(((C15464 * C17742) * cnst2) + cnst1634)) * p) * cnst4);
    const double C8149 =
        (C18019 - (((C9620 * de) + (C8141 * C17849)) * cnst4)) -
        ((C15347 * p) * cnst4);
    gz[8] += cnst0 * (((C8149 + (xAB * C8743)) + C1965) + (zCD * C7356));
    const double cnst1645 = C10395 * cnst4;
    const double C18543 = ((C18309 - cnst220) * cnst2) -
                          (((C18325 * C17750) * cnst2) + (C22506 * C22587));
    const double C22574 = (C18543 * C18147) * cnst39;
    const double C10622 = ((C10621 - cnst249) * cnst2) -
                          (((C10412 * C17750) * cnst2) + (C22506 * C22561));
    const double C10606 =
        (C22632 - ((C10622 * C17738) * cnst2)) - (C22500 * C22574);
    const double C17805 = C10606 * p;
    const double C8463 = (C17767 - (C17849 * cnst1645)) - (C17805 * cnst4);
    const double C7693 = C8463 + (zAB * C8894);
    const double cnst1666 = C15007 * cnst4;
    const double C9414 = (C18088 - (C17845 * cnst1666)) - (C22502 * C18008);
    const double cnst1674 = (C8463 * p) * cnst4;
    const double C3586 =
        (((C9414 * cnst1) - (C17849 * cnst1268)) + C17820) - cnst1674;
    const double C19225 =
        ((C19059 - cnst276) * cnst2) -
        (((C19045 * C17750) * cnst2) + ((C19440 * C22557) * cnst39));
    const double C18884 = (3 * C22694) - (((C18543 * C17750) * cnst2) +
                                          ((C19225 * C22557) * cnst39));
    const double C18880 = (3 * C23990) - (((C18539 * C17750) * cnst2) +
                                          ((C19221 * C23968) * cnst184));
    const double C22642 = (C18880 * C22497) * cnst179;
    const double C10906 =
        (3 * C22685) - (((C10622 * C17750) * cnst2) + (C22506 * C22574));
    const double cnst1713 = ((C22642 - ((C10906 * C17738) * cnst2)) -
                             ((C18884 * C22552) * cnst39)) *
                            p;
    const double cnst1715 =
        (((3 * C17794) - ((C10606 * C17849) * cnst4)) - (cnst1713 * cnst4)) * p;
    const double cnst1716 = cnst1715 * cnst4;
    const double C3162 =
        ((cnst1268 - ((C8463 * C17849) * cnst4)) + C17794) - cnst1716;
    const double C2389 = C3162 + (zAB * C3586);
    const double C980 = C2389 + (zCD * C7693);
    gx[107] += cnst0 * C980;
    gz[101] += cnst0 * C980;
    const double C10771 = -(((C10622 * C17742) * cnst2) + (C22504 * C22574));
    const double C17808 = C10771 * p;
    const double C8543 = (C17790 - (C17849 * cnst746)) - (C17808 * cnst4);
    const double C7927 = C8543 + (zAB * C9092);
    const double C17819 = C10320 * cnst1;
    const double C17804 = C8543 * p;
    const double C3784 =
        ((cnst1158 - (C17849 * C17791)) + C17819) - (C17804 * cnst4);
    const double C17807 = C10533 * cnst1;
    const double cnst1745 =
        ((-(((C10906 * C17742) * cnst2) + ((C18884 * C22556) * cnst39))) * p) *
        cnst4;
    const double C17809 =
        (((3 * C17807) - ((C10771 * C17849) * cnst4)) - cnst1745) * p;
    const double C3235 =
        ((C17791 - ((C8543 * C17849) * cnst4)) + C17807) - (C17809 * cnst4);
    const double C2632 = C3235 + (zAB * C3784);
    const double C1169 = C2632 + (zCD * C7927);
    gx[53] += cnst0 * C1169;
    gz[47] += cnst0 * C1169;
    const double C17818 = C11039 * cnst1;
    const double C18855 =
        -(((C18543 * C17742) * cnst2) + ((C19225 * C22556) * cnst39));
    const double C22577 =
        (-(((C18539 * C17742) * cnst2) + ((C19221 * C23967) * cnst184))) *
        C22497;
    const double C22641 = C22577 * cnst179;
    const double C17844 = ((C22641 - ((C10771 * C17738) * cnst2)) -
                           ((C18855 * C22552) * cnst39)) *
                          p;
    const double cnst1774 =
        (((C17842 - ((C10518 * C17849) * cnst4)) - (C17844 * cnst4)) * p) *
        cnst4;
    const double C3514 =
        (((C3371 * cnst1) - ((C8822 * C17849) * cnst4)) + C17818) - cnst1774;
    const double C2146 = C3514 + (zAB * C3379);
    const double C791 = C2146 + (zCD * C7459);
    gx[26] += cnst0 * C791;
    gz[20] += cnst0 * C791;
    const double C2308 = C3514 + (yAB * C3586);
    const double C917 = C2308 + (zCD * C7615);
    gx[98] += cnst0 * C917;
    gz[92] += cnst0 * C917;
    const double C2470 = C3514 + (xAB * C3784);
    const double C1043 = C2470 + (zCD * C7771);
    gx[35] += cnst0 * C1043;
    gz[29] += cnst0 * C1043;
    const double C18070 = C16154 * cnst1;
    const double C8535 = (C18070 - ((C8543 * C17845) * cnst4)) - cnst1774;
    const double C7926 = C8535 + (zAB * C9084);
    const double C1117 = C7926 + (xCD * C7927);
    gz[45] += cnst0 * C1117;
    gx[51] += cnst0 * C1117;
    const double C17788 = C10078 * cnst1;
    const double C8239 = -(((C9867 * C17849) + C17782) * cnst4);
    const double cnst1789 = C8239 * cnst1;
    const double C22690 = (C10622 - C22574) * cnst72;
    const double C17843 = (C22690 - (((C10771 * C17742) * cnst2) +
                                     ((C18855 * C22556) * cnst39))) *
                          p;
    const double C17872 = C17843 * cnst4;
    const double C17863 =
        (((cnst690 - ((C10364 * C17849) * cnst4)) - C17872) * p) * cnst4;
    const double C3082 =
        ((cnst1789 - ((C8390 * C17849) * cnst4)) + C17788) - C17863;
    const double C2551 = C3082 + (yAB * C3784);
    const double C1106 = C2551 + (zCD * C7849);
    gx[44] += cnst0 * C1106;
    gz[38] += cnst0 * C1106;
    const double C17810 = C10622 * cnst1;
    const double C8464 =
        (cnst680 - ((C10412 * C17849) * cnst4)) - (C22502 * C17810);
    const double cnst1808 = C8464 * cnst1;
    const double C8551 = (cnst1808 - ((C8543 * C17846) * cnst4)) - C17863;
    const double C7936 = C8551 + (zAB * C9100);
    const double res9 = cnst0 * (C7936 + (zCD * C5245));
    gx[50] += res9;
    gy[47] += res9;
    const double res10 = cnst0 * (C7936 + (yCD * C7927));
    gx[52] += res10;
    gz[46] += res10;
    const double C7954 = C8567 + (zAB * C9116);
    const double res11 = cnst0 * (C7936 + (xCD * C7954));
    gy[51] += res11;
    gz[48] += res11;
    const double cnst1816 = C9850 * cnst4;
    const double C18367 = ((C18264 - cnst324) * cnst2) -
                          (((C18280 * C17742) * cnst2) + (C22504 * C22586));
    const double C22573 = (C18367 * C18147) * cnst39;
    const double C9988 = ((C9987 - cnst177) * cnst2) -
                         (((C9867 * C17742) * cnst2) + (C22504 * C22559));
    const double C9972 =
        (C22629 - ((C9988 * C17738) * cnst2)) - (C22500 * C22573);
    const double C17778 = C9972 * p;
    const double C5556 = (C17757 - (C17846 * cnst1816)) - (C17778 * cnst4);
    const double C4699 = C5556 + (yAB * C6005);
    const double cnst1837 = C12213 * cnst4;
    const double C9382 = (C17958 - (C17845 * cnst1837)) - (C22502 * C17878);
    const double cnst1842 = C6005 * cnst4;
    const double cnst1847 = (C5556 * p) * cnst4;
    const double C3355 =
        (((C9382 * cnst1) - (C17846 * cnst1842)) + C17811) - cnst1847;
    const double cnst1857 = (C18280 - C22586) * cnst72;
    const double cnst1866 =
        (-(((C19488 * C17742) * cnst2) + ((C19579 * C22556) * cnst39))) *
        C22556;
    const double C19411 =
        C22700 - (((C19342 * C17742) * cnst2) + (cnst1866 * cnst39));
    const double C19180 =
        ((C19004 - cnst357) * cnst2) -
        (((C18990 * C17742) * cnst2) + ((C19411 * C22556) * cnst39));
    const double C18772 = (3 * cnst1857) - (((C18367 * C17742) * cnst2) +
                                            ((C19180 * C22556) * cnst39));
    const double C18768 =
        ((3 * (C18336 - C23974)) * cnst72) -
        (((C18363 * C17742) * cnst2) + ((C19176 * C23967) * cnst184));
    const double C22639 = (C18768 * C22497) * cnst179;
    const double cnst1890 = (C9867 - C22559) * cnst72;
    const double C10183 =
        (3 * cnst1890) - (((C9988 * C17742) * cnst2) + (C22504 * C22573));
    const double cnst1899 = ((C22639 - ((C10183 * C17738) * cnst2)) -
                             ((C18772 * C22552) * cnst39)) *
                            p;
    const double cnst1902 =
        ((((3 * C17772) - ((C9972 * C17846) * cnst4)) - (cnst1899 * cnst4)) *
         p) *
        cnst4;
    const double C2910 =
        ((cnst1842 - ((C5556 * C17846) * cnst4)) + C17772) - cnst1902;
    const double C2030 = C2910 + (yAB * C3355);
    const double C700 = C2030 + (yCD * C4699);
    gx[13] += cnst0 * C700;
    gy[10] += cnst0 * C700;
    const double C10228 = -(((C9988 * C17750) * cnst2) + (C22506 * C22573));
    const double C17786 = C10228 * p;
    const double C5708 = (C17790 - (C17846 * cnst690)) - (C17786 * cnst4);
    const double C5167 = C5708 + (yAB * C6410);
    const double cnst1915 = (-(((C10621 * C17846) + C17838) * cnst4)) * cnst1;
    const double C3760 =
        ((cnst1915 - (C17846 * cnst750)) + C17819) - ((C5708 * p) * cnst4);
    const double C17840 =
        (-(((C10183 * C17750) * cnst2) + ((C18772 * C22557) * cnst39))) * p;
    const double cnst1937 =
        ((((3 * C17788) - ((C10228 * C17846) * cnst4)) - (C17840 * cnst4)) *
         p) *
        cnst4;
    const double C3058 =
        ((cnst750 - ((C5708 * C17846) * cnst4)) + C17788) - cnst1937;
    const double C2516 = C3058 + (yAB * C3760);
    const double C1078 = C2516 + (yCD * C5167);
    gx[40] += cnst0 * C1078;
    gy[37] += cnst0 * C1078;
    const double C18787 =
        -(((C18367 * C17750) * cnst2) + ((C19180 * C22557) * cnst39));
    const double C22576 =
        (-(((C18363 * C17750) * cnst2) + ((C19176 * C23968) * cnst184))) *
        C22497;
    const double C22640 = C22576 * cnst179;
    const double C17837 = ((C22640 - ((C10228 * C17738) * cnst2)) -
                           ((C18787 * C22552) * cnst39)) *
                          p;
    const double cnst1965 =
        (((C17842 - ((C10063 * C17846) * cnst4)) - (C17837 * cnst4)) * p) *
        cnst4;
    const double C3490 =
        (((C3554 * cnst1) - ((C6140 * C17846) * cnst4)) + C17818) - cnst1965;
    const double C2111 = C3490 + (zAB * C3355);
    const double C763 = C2111 + (yCD * C4777);
    gx[22] += cnst0 * C763;
    gy[19] += cnst0 * C763;
    const double C2273 = C3490 + (yAB * C3562);
    const double C889 = C2273 + (yCD * C4933);
    gx[94] += cnst0 * C889;
    gy[91] += cnst0 * C889;
    const double C2435 = C3490 + (xAB * C3760);
    const double C1015 = C2435 + (yCD * C5089);
    gx[31] += cnst0 * C1015;
    gy[28] += cnst0 * C1015;
    const double C17921 = C12921 * cnst1;
    const double C5700 = (C17921 - ((C5708 * C17845) * cnst4)) - cnst1965;
    const double C5166 = C5700 + (yAB * C6402);
    const double C1052 = C5166 + (xCD * C5167);
    gy[36] += cnst0 * C1052;
    gx[39] += cnst0 * C1052;
    const double C17785 = C9988 * cnst1;
    const double C22689 = (C9988 - C22573) * cnst72;
    const double C17841 = (C22689 - (((C10228 * C17750) * cnst2) +
                                     ((C18787 * C22557) * cnst39))) *
                          p;
    const double C17871 = C17841 * cnst4;
    const double C17861 =
        (((C17785 - ((C10228 * C17849) * cnst4)) - C17871) * p) * cnst4;
    const double C5724 = (C17791 - ((C8390 * C17846) * cnst4)) - C17861;
    const double C5185 = C5724 + (yAB * C9100);
    const double res12 = cnst0 * (C5185 + (zCD * C5167));
    gx[41] += res12;
    gy[38] += res12;
    const double res13 = cnst0 * (C5185 + (yCD * C7849));
    gx[43] += res13;
    gz[37] += res13;
    const double C5220 = C5756 + (yAB * C9116);
    const double res14 = cnst0 * (C5185 + (xCD * C5220));
    gz[39] += res14;
    gy[42] += res14;
    const double C5782 = -(((C10412 * C17846) + C17801) * cnst4);
    const double cnst1996 = C5782 * cnst1;
    const double C3211 =
        ((cnst1996 - ((C5861 * C17846) * cnst4)) + C17807) -
        ((((cnst746 - ((C10364 * C17846) * cnst4)) - C17871) * p) * cnst4);
    const double C2597 = C3211 + (zAB * C3760);
    const double C1141 = C2597 + (yCD * C5245);
    gx[49] += cnst0 * C1141;
    gy[46] += cnst0 * C1141;
    const double C17927 = C13229 * cnst1;
    const double C20341 = (3 * C22711) - (((C20006 * C17750) * cnst2) +
                                          ((C20674 * C22557) * cnst39));
    const double C13725 =
        (3 * C22706) - (((C13449 * C17750) * cnst2) + (C22506 * C22602));
    const double cnst2033 =
        ((-(((C13725 * C17738) * cnst2) + ((C20341 * C22552) * cnst39))) * p) *
        cnst4;
    const double cnst2035 =
        ((((3 * C17927) - ((C13433 * C17849) * cnst4)) - cnst2033) * p) * cnst4;
    const double C5844 =
        ((cnst653 - ((C8490 * C17849) * cnst4)) + C17927) - cnst2035;
    const double C5080 = C5844 + (zAB * C6268);
    const double C982 = C5080 + (zCD * C7720);
    gy[107] += cnst0 * C982;
    gz[104] += cnst0 * C982;
    const double cnst2051 = ((C22642 - ((C13725 * C17742) * cnst2)) -
                             ((C20341 * C22556) * cnst39)) *
                            p;
    const double cnst2053 =
        (((3 * C17940) - ((C13594 * C17849) * cnst4)) - (cnst2051 * cnst4)) * p;
    const double cnst2054 = cnst2053 * cnst4;
    const double C5917 =
        ((cnst853 - ((C8567 * C17849) * cnst4)) + C17940) - cnst2054;
    const double C5314 = C5917 + (zAB * C6466);
    const double C1171 = C5314 + (zCD * C7954);
    gy[53] += cnst0 * C1171;
    gz[50] += cnst0 * C1171;
    const double C8041 = -(((C12183 * C17849) + C17886) * cnst4);
    const double cnst2060 = C8041 * cnst1;
    const double C22709 = (C13449 - C22602) * cnst72;
    const double cnst2073 =
        (-(((C20006 * C17738) * cnst2) + ((C20674 * C22552) * cnst39))) *
        C22552;
    const double C17999 =
        ((C22709 - (((C13433 * C17738) * cnst2) + (cnst2073 * cnst39))) * p) *
        cnst4;
    const double cnst2079 =
        (((cnst656 - ((C12670 * C17849) * cnst4)) - C17999) * p) * cnst4;
    const double C5539 =
        ((cnst2060 - ((C8189 * C17849) * cnst4)) + C17899) - cnst2079;
    const double C4924 = C5539 + (xAB * C6268);
    const double C856 = C4924 + (zCD * C7564);
    gy[89] += cnst0 * C856;
    gz[86] += cnst0 * C856;
    const double C17943 = C13449 * cnst1;
    const double C8491 =
        (cnst641 - ((C13245 * C17849) * cnst4)) - (C22502 * C17943);
    const double C18060 = C8491 * cnst1;
    const double C8472 = (C18060 - ((C8490 * C17845) * cnst4)) - cnst2079;
    const double C7702 = C8472 + (zAB * C8902);
    const double res15 = cnst0 * (C7702 + (zCD * C2346));
    gy[101] += res15;
    gx[104] += res15;
    const double res16 = cnst0 * (C7702 + (xCD * C7720));
    gy[105] += res16;
    gz[102] += res16;
    const double res17 = cnst0 * (C7702 + (yCD * C7693));
    gx[106] += res17;
    gz[100] += res17;
    const double cnst2092 = C9987 * cnst4;
    const double C13755 = (C17825 - (C17846 * cnst2092)) - (C22502 * C17773);
    const double C17890 = C12450 * cnst4;
    const double cnst2100 = C12303 * cnst4;
    const double C19656 = ((C19627 - cnst631) * cnst2) -
                          (((C19628 * C17738) * cnst2) + (C22500 * cnst933));
    const double C22599 = (C19656 * C18147) * cnst39;
    const double C12166 = ((C12213 - cnst619) * cnst2) -
                          (((C12183 * C17738) * cnst2) + (C22500 * cnst635));
    const double C12288 =
        (C22622 - ((C12166 * C17742) * cnst2)) - (C22504 * C22599);
    const double C17879 = C12288 * p;
    const double C2753 = (C17890 - (C17845 * cnst2100)) - (C17879 * cnst4);
    const double C17848 = (C2753 * p) * cnst4;
    const double C5997 =
        (((C13755 * cnst1) - (C17845 * cnst1842)) + C17944) - C17848;
    const double cnst2136 =
        (-(((C20933 * C17738) * cnst2) + ((C21023 * C22552) * cnst39))) *
        C22552;
    const double cnst2142 =
        ((C22713 - (((C20776 * C17738) * cnst2) + (cnst2136 * cnst39))) *
         C22552) *
        cnst39;
    const double C20592 =
        ((C20395 - cnst929) * cnst2) - (((C20416 * C17738) * cnst2) + cnst2142);
    const double C20149 =
        -(((C19656 * C17750) * cnst2) + ((C20592 * C22557) * cnst39));
    const double C22600 =
        (-(((C18179 * C17750) * cnst2) + ((C19135 * C23968) * cnst184))) *
        C22497;
    const double C22664 = C22600 * cnst179;
    const double C12376 = -(((C12166 * C17750) * cnst2) + (C22506 * C22599));
    const double C17964 = ((C22664 - ((C12376 * C17742) * cnst2)) -
                           ((C20149 * C22556) * cnst39)) *
                          p;
    const double C17856 =
        (((C17975 - ((C12538 * C17845) * cnst4)) - (C17964 * cnst4)) * p) *
        cnst4;
    const double C6132 =
        (((C6410 * cnst1) - ((C6140 * C17845) * cnst4)) + C17951) - C17856;
    const double C4776 = C6132 + (zAB * C5997);
    const double C737 = C4776 + (xCD * C4777);
    gy[18] += cnst0 * C737;
    gx[21] += cnst0 * C737;
    const double C17885 = C12376 * p;
    const double C2825 = (C17900 - (C17845 * cnst656)) - (C17885 * cnst4);
    const double C6204 =
        ((cnst1915 - (C17845 * cnst731)) + C17953) - ((C2825 * p) * cnst4);
    const double C4932 = C6132 + (yAB * C6204);
    const double C863 = C4932 + (xCD * C4933);
    gy[90] += cnst0 * C863;
    gx[93] += cnst0 * C863;
    const double C5088 = C6132 + (xAB * C6402);
    const double C989 = C5088 + (xCD * C5089);
    gy[27] += cnst0 * C989;
    gx[30] += cnst0 * C989;
    const double C2184 = C2825 + (xAB * C3554);
    const double C9532 = -(((C9318 * C17750) * cnst2) + (C22506 * cnst1311));
    const double C17766 = C9532 * cnst1;
    const double C2833 = (C17766 - ((C2825 * C17846) * cnst4)) - C17856;
    const double C2192 = C2833 + (xAB * C3562);
    const double C826 = C2192 + (yCD * C2184);
    gx[85] += cnst0 * C826;
    gy[82] += cnst0 * C826;
    const double C17877 = C12166 * cnst1;
    const double C22707 = (C12166 - C22599) * cnst72;
    const double C17965 = (C22707 - (((C12376 * C17750) * cnst2) +
                                     ((C20149 * C22557) * cnst39))) *
                          p;
    const double C17995 = C17965 * cnst4;
    const double cnst2202 =
        (((C17877 - ((C12376 * C17849) * cnst4)) - C17995) * p) * cnst4;
    const double C2841 = (cnst653 - ((C8189 * C17845) * cnst4)) - cnst2202;
    const double C2201 = C2841 + (xAB * C8902);
    const double res18 = cnst0 * (C2201 + (zCD * C2184));
    gy[83] += res18;
    gx[86] += res18;
    const double res19 = cnst0 * (C2201 + (xCD * C7564));
    gy[87] += res19;
    gz[84] += res19;
    const double C2211 = C2849 + (xAB * C8894);
    const double res20 = cnst0 * (C2201 + (yCD * C2211));
    gz[82] += res20;
    gx[88] += res20;
    const double C5772 =
        ((cnst1996 - ((C3126 * C17845) * cnst4)) + C17927) -
        ((((cnst651 - ((C12670 * C17845) * cnst4)) - C17995) * p) * cnst4);
    const double C5010 = C5772 + (zAB * C6204);
    const double C926 = C5010 + (xCD * C2346);
    gy[99] += cnst0 * C926;
    gx[102] += cnst0 * C926;
    const double C1941 = C2753 + (xAB * C6005);
    const double C20086 =
        ((3 * (C19628 - cnst933)) * cnst72) -
        (((C19656 * C17738) * cnst2) + ((C20592 * C22552) * cnst39));
    const double C18621 =
        ((3 * (C18145 - cnst951)) * cnst72) -
        (((C18179 * C17738) * cnst2) + ((C19135 * C23965) * cnst184));
    const double C22633 = (C18621 * C22497) * cnst179;
    const double C12198 = ((3 * (C12183 - cnst635)) * cnst72) -
                          (((C12166 * C17738) * cnst2) + (C22500 * C22599));
    const double C17959 = ((C22633 - ((C12198 * C17742) * cnst2)) -
                           ((C20086 * C22556) * cnst39)) *
                          p;
    const double C17847 =
        ((((3 * C17889) - ((C12288 * C17845) * cnst4)) - (C17959 * cnst4)) *
         p) *
        cnst4;
    const double C5403 =
        ((cnst1842 - ((C2753 * C17845) * cnst4)) + C17889) - C17847;
    const double C4620 = C5403 + (xAB * C5997);
    const double C611 = C4620 + (xCD * C1941);
    gy[0] += cnst0 * C611;
    gx[3] += cnst0 * C611;
    const double C17961 =
        (-(((C12198 * C17750) * cnst2) + ((C20086 * C22557) * cnst39))) * p;
    const double cnst2274 =
        ((((3 * C17899) - ((C12376 * C17845) * cnst4)) - (C17961 * cnst4)) *
         p) *
        cnst4;
    const double C5475 =
        ((cnst731 - ((C2825 * C17845) * cnst4)) + C17899) - cnst2274;
    const double C4854 = C5475 + (xAB * C6204);
    const double C800 = C4854 + (xCD * C2184);
    gy[81] += cnst0 * C800;
    gx[84] += cnst0 * C800;
    const double C21674 =
        ((3 * (C21193 - C22616)) * cnst72) -
        (((C21277 * C17742) * cnst2) + ((C22071 * C22556) * cnst39));
    const double C15816 =
        (3 * cnst133) - (((C15625 * C17742) * cnst2) + (C22504 * C22613));
    const double cnst2303 =
        ((-(((C15816 * C17738) * cnst2) + ((C21674 * C22552) * cnst39))) * p) *
        cnst4;
    const double cnst2304 =
        ((((3 * C18035) - ((C15609 * C17846) * cnst4)) - cnst2303) * p) * cnst4;
    const double C8274 =
        ((C17892 - ((C5610 * C17846) * cnst4)) + C18035) - cnst2304;
    const double C7416 = C8274 + (yAB * C8719);
    const double C704 = C7416 + (yCD * C4752);
    gz[13] += cnst0 * C704;
    gy[16] += cnst0 * C704;
    const double C18103 = ((C22639 - ((C15816 * C17750) * cnst2)) -
                           ((C21674 * C22557) * cnst39)) *
                          p;
    const double C17991 =
        ((((3 * C18051) - ((C15861 * C17846) * cnst4)) - (C18103 * cnst4)) *
         p) *
        cnst4;
    const double C8422 =
        ((cnst853 - ((C5756 * C17846) * cnst4)) + C18051) - C17991;
    const double C7884 = C8422 + (yAB * C9124);
    const double C1082 = C7884 + (yCD * C5220);
    gz[40] += cnst0 * C1082;
    gy[43] += cnst0 * C1082;
    const double C22717 = (C15625 - C22613) * cnst72;
    const double cnst2335 =
        (-(((C21277 * C17738) * cnst2) + ((C22071 * C22552) * cnst39))) *
        C22552;
    const double C18126 =
        ((C22717 - (((C15609 * C17738) * cnst2) + (cnst2335 * cnst39))) * p) *
        cnst4;
    const double C17984 =
        (((cnst109 - ((C15287 * C17846) * cnst4)) - C18126) * p) * cnst4;
    const double C8125 =
        ((cnst2060 - ((C5459 * C17846) * cnst4)) + C18019) - C17984;
    const double C7338 = C8125 + (xAB * C8719);
    const double C641 = C7338 + (yCD * C4674);
    gz[4] += cnst0 * C641;
    gy[7] += cnst0 * C641;
    const double C18048 = C15625 * cnst1;
    const double C5611 =
        (cnst467 - ((C15510 * C17846) * cnst4)) - (C22502 * C18048);
    const double C17909 = C5611 * cnst1;
    const double C5574 = (C17909 - ((C5610 * C17845) * cnst4)) - C17984;
    const double C4717 = C5574 + (yAB * C6021);
    const double res21 = cnst0 * (C4717 + (yCD * C2049));
    gz[10] += res21;
    gx[16] += res21;
    const double res22 = cnst0 * (C4717 + (xCD * C4752));
    gz[12] += res22;
    gy[15] += res22;
    const double res23 = cnst0 * (C4717 + (zCD * C4699));
    gx[14] += res23;
    gy[11] += res23;
    const double C18007 = C14960 * cnst1;
    const double C22716 = (C14960 - C22612) * cnst72;
    const double cnst2364 =
        (-(((C21100 * C17742) * cnst2) + ((C22031 * C22556) * cnst39))) *
        C22556;
    const double C18124 =
        ((C22716 - (((C15082 * C17742) * cnst2) + (cnst2364 * cnst39))) * p) *
        cnst4;
    const double cnst2369 =
        (((C18007 - ((C15082 * C17846) * cnst4)) - C18124) * p) * cnst4;
    const double C2769 = (C17892 - ((C5459 * C17845) * cnst4)) - cnst2369;
    const double C1958 = C2769 + (xAB * C6021);
    const double res24 = cnst0 * (C1958 + (yCD * C1968));
    gz[1] += res24;
    gx[7] += res24;
    const double res25 = cnst0 * (C1958 + (xCD * C4674));
    gz[3] += res25;
    gy[6] += res25;
    const double res26 = cnst0 * (C1958 + (zCD * C1941));
    gy[2] += res26;
    gx[5] += res26;
    const double C8229 =
        ((cnst1789 - ((C2928 * C17845) * cnst4)) + C18035) -
        ((((cnst130 - ((C15287 * C17845) * cnst4)) - C18124) * p) * cnst4);
    const double C7380 = C8229 + (yAB * C8679);
    const double C676 = C7380 + (xCD * C2049);
    gz[9] += cnst0 * C676;
    gx[15] += cnst0 * C676;
    const double C21529 =
        ((3 * (C21072 - cnst1187)) * cnst72) -
        (((C21100 * C17738) * cnst2) + ((C22031 * C22552) * cnst39));
    const double C14992 = ((3 * (C14977 - cnst106)) * cnst72) -
                          (((C14960 * C17738) * cnst2) + (C22500 * C22612));
    const double cnst2411 =
        ((-(((C14992 * C17742) * cnst2) + ((C21529 * C22556) * cnst39))) * p) *
        cnst4;
    const double cnst2412 =
        ((((3 * C18019) - ((C15082 * C17845) * cnst4)) - cnst2411) * p) * cnst4;
    const double C8085 =
        ((C17759 - ((C2777 * C17845) * cnst4)) + C18019) - cnst2412;
    const double C7302 = C8085 + (xAB * C8679);
    const double C613 = C7302 + (xCD * C1968);
    gz[0] += cnst0 * C613;
    gx[6] += cnst0 * C613;
    const double C18091 = ((C22633 - ((C14992 * C17750) * cnst2)) -
                           ((C21529 * C22557) * cnst39)) *
                          p;
    const double C17850 =
        ((((3 * C18029) - ((C15170 * C17845) * cnst4)) - (C18091 * cnst4)) *
         p) *
        cnst4;
    const double C8157 =
        ((cnst1268 - ((C2849 * C17845) * cnst4)) + C18029) - C17850;
    const double C7536 = C8157 + (xAB * C8886);
    const double C802 = C7536 + (xCD * C2211);
    gz[81] += cnst0 * C802;
    gx[87] += cnst0 * C802;
    const double C2704 =
        (cnst1666 - ((C14977 * C17845) * cnst4)) - (C22502 * C18007);
    const double C17762 = C2704 * cnst1;
    const double cnst2439 = C9532 * cnst4;
    const double C18324 =
        (C22647 - ((C18325 * C17738) * cnst2)) - (C22500 * C22587);
    const double cnst2451 =
        (((C18320 * C22497) * cnst179) - ((C10395 * C17738) * cnst2)) -
        ((C18324 * C22552) * cnst39);
    const double C9819 = cnst2451 + C22685;
    const double cnst2460 = ((C22652 - ((C18543 * C17738) * cnst2)) -
                             ((C19225 * C22552) * cnst39)) *
                            C22552;
    const double cnst2467 =
        (-(((C18539 * C17738) * cnst2) + ((C19221 * C23965) * cnst184))) *
        C22497;
    const double cnst2472 =
        ((cnst2467 * cnst179) - ((C10606 * C17738) * cnst2)) -
        (cnst2460 * cnst39);
    const double C17869 = ((cnst2472 + C22690) * p) * cnst4;
    const double cnst2474 =
        (((cnst2439 - ((C9819 * C17849) * cnst4)) - C17869) * p) * cnst4;
    const double C2857 =
        ((C17762 - ((C2849 * C17849) * cnst4)) + C17766) - cnst2474;
    const double C2227 = C2857 + (xAB * C3586);
    const double C854 = C2227 + (zCD * C2211);
    gx[89] += cnst0 * C854;
    gz[83] += cnst0 * C854;
    const double C3530 =
        (C17821 - ((cnst1328 + (C9730 * C17845)) * cnst4)) - (p * cnst2439);
    const double C10439 =
        C23987 - (((C12133 * C17750) * cnst2) + (C22506 * cnst1325));
    const double C23970 = (C18485 * q) * cnst184;
    const double C10424 = -(((C10439 * C17738) * cnst2) + (C22500 * C23970));
    const double cnst2489 = C10424 * de;
    const double C3099 = (C17795 - ((cnst2489 + (C10395 * C17845)) * cnst4)) -
                         ((C9819 * p) * cnst4);
    const double C2318 = C3099 + (zAB * C3530);
    const double C23436 = C11473 * cnst1;
    const double C23411 = C11212 * cnst4;
    const double C23420 = C10424 * p;
    const double C11243 = (C23436 - (C17849 * C23411)) - (C23420 * cnst4);
    const double C10814 = ((C12133 - cnst1325) * cnst2) -
                          (((C10439 * C17750) * cnst2) + (C22506 * C23970));
    const double C12045 =
        -(((C10814 * C17738) * cnst2) + ((C18539 * C23965) * cnst184));
    const double C23423 = C12045 * p;
    const double C10485 =
        (C23411 - ((C10424 * C17849) * cnst4)) - (C23423 * cnst4);
    const double cnst2514 = C10485 * de;
    const double C3117 =
        (cnst1808 - ((cnst2514 + (C8463 * C17845)) * cnst4)) - cnst2474;
    const double C2336 = C3117 + (zAB * (C8886 - C11243));
    gx[101] += cnst0 * (C2336 + (zCD * C2318));
    const double C23435 = C12103 * cnst1;
    const double C23408 = C10949 * cnst4;
    const double C23403 = C9589 * p;
    const double C10933 = (C23435 - (C17845 * C23408)) - (C23403 * cnst4);
    const double C23432 = C9894 * cnst1;
    const double cnst2527 = (C9894 - C23969) * cnst72;
    const double C18275 = -(((C18336 * C17738) * cnst2) + (C22500 * C23974));
    const double C11710 =
        cnst2527 - (((C9879 * C17738) * cnst2) + ((C18275 * C23965) * cnst184));
    const double C23430 = (C11710 * p) * cnst4;
    const double C9846 = (C23432 - ((C9879 * C17845) * cnst4)) - C23430;
    const double C1990 = C9846 + (yAB * C10933);
    gz[15] += cnst0 * ((C2065 - C1990) + (xCD * C7434));
    const double cnst2537 = C11343 * de;
    const double C3728 =
        -(((cnst2537 + (C10320 * C17845)) + (C11039 * p)) * cnst4);
    const double cnst2543 = C10271 * de;
    const double C3026 = -(((cnst2543 + (C10078 * C17845)) + C17781) * cnst4);
    const double C2480 = C3026 + (yAB * C3728);
    const double C23418 = C11343 * cnst4;
    const double C10680 = -(((C10439 * C17742) * cnst2) + (C22504 * C23970));
    const double C23422 = C10680 * p;
    const double C11373 = (C23435 - (C17849 * C23418)) - (C23422 * cnst4);
    const double C23988 = (C10439 - C23970) * cnst72;
    const double C14811 =
        C23988 - (((C10680 * C17742) * cnst2) + ((C18512 * C23967) * cnst184));
    const double C23433 = (C14811 * p) * cnst4;
    const double C10302 = (C23432 - ((C10271 * C17849) * cnst4)) - C23433;
    const double C2532 = C10302 + (yAB * C11373);
    gx[38] += cnst0 * ((C7848 - C2532) + (zCD * C2480));
    const double C5808 = -(((cnst2489 + (C13229 * C17846)) + C17933) * cnst4);
    const double C5038 = C5808 + (zAB * C6236);
    const double C23437 = C12133 * cnst1;
    const double C23407 = C9726 * p;
    const double C11196 = (C23437 - (C17845 * C23411)) - (C23407 * cnst4);
    const double C23434 = C10439 * cnst1;
    const double C11915 =
        C23988 - (((C10424 * C17738) * cnst2) + ((C18320 * C23965) * cnst184));
    const double C23431 = (C11915 * p) * cnst4;
    const double C10391 = (C23434 - ((C10424 * C17845) * cnst4)) - C23431;
    const double C2314 = C10391 + (zAB * C11196);
    gy[102] += cnst0 * ((C2354 - C2314) + (xCD * C5038));
    const double cnst2584 = C10680 * de;
    const double C3179 = -(((cnst2584 + (C10533 * C17845)) + C17800) * cnst4);
    const double C2561 = C3179 + (zAB * C3728);
    const double C23416 = C10271 * p;
    const double C11358 = (C23437 - (C17846 * C23418)) - (C23416 * cnst4);
    const double C10695 = (C23434 - ((C10680 * C17846) * cnst4)) - C23433;
    const double C2586 = C10695 + (zAB * C11358);
    gx[46] += cnst0 * ((C5244 - C2586) + (yCD * C2561));
    const double C2677 =
        (cnst1837 - ((C12183 * C17845) * cnst4)) - (C22502 * C17877);
    const double cnst2603 = C2677 * cnst1;
    const double cnst2608 = C9444 * cnst4;
    const double C18279 =
        (C22646 - ((C18280 * C17738) * cnst2)) - (C22500 * C22586);
    const double cnst2620 =
        (((C18275 * C22497) * cnst179) - ((C9850 * C17738) * cnst2)) -
        ((C18279 * C22552) * cnst39);
    const double C9638 = cnst2620 + cnst1890;
    const double cnst2629 = ((C22649 - ((C18367 * C17738) * cnst2)) -
                             ((C19180 * C22552) * cnst39)) *
                            C22552;
    const double cnst2636 =
        (-(((C18363 * C17738) * cnst2) + ((C19176 * C23965) * cnst184))) *
        C22497;
    const double cnst2641 =
        ((cnst2636 * cnst179) - ((C9972 * C17738) * cnst2)) -
        (cnst2629 * cnst39);
    const double C17866 = ((cnst2641 + C22689) * p) * cnst4;
    const double cnst2643 =
        (((cnst2608 - ((C9638 * C17846) * cnst4)) - C17866) * p) * cnst4;
    const double C2761 =
        ((cnst2603 - ((C2753 * C17846) * cnst4)) + C17756) - cnst2643;
    const double C1949 = C2761 + (xAB * C3355);
    const double C637 = C1949 + (yCD * C1941);
    gx[4] += cnst0 * C637;
    gy[1] += cnst0 * C637;
    const double C3323 =
        (C17812 - ((cnst1476 + (C9593 * C17845)) * cnst4)) - (p * cnst2608);
    const double C2874 = (C17773 - ((cnst1490 + (C9850 * C17845)) * cnst4)) -
                         ((C9638 * p) * cnst4);
    const double C1994 = C2874 + (yAB * C3323);
    const double C23413 = C9879 * p;
    const double C10964 = (C23436 - (C17846 * C23408)) - (C23413 * cnst4);
    const double C5557 =
        (cnst2092 - ((C9867 * C17846) * cnst4)) - (C22502 * C17785);
    const double cnst2663 = C5557 * cnst1;
    const double C10135 = ((C12103 - cnst1473) * cnst2) -
                          (((C9894 * C17742) * cnst2) + (C22504 * C23969));
    const double C11797 =
        -(((C10135 * C17738) * cnst2) + ((C18363 * C23965) * cnst184));
    const double C23414 = C11797 * p;
    const double C9909 =
        (C23408 - ((C9879 * C17846) * cnst4)) - (C23414 * cnst4);
    const double cnst2679 = C9909 * de;
    const double C2883 =
        (cnst2663 - ((cnst2679 + (C5556 * C17845)) * cnst4)) - cnst2643;
    const double C2003 = C2883 + (yAB * (C5997 - C10964));
    gx[10] += cnst0 * (C2003 + (yCD * C1994));
    const double C7512 = C8870 + (zAB * C8735);
    const double C11096 =
        ((C11212 * cnst1) - ((C11081 * C17846) * cnst4)) - (C23415 * cnst4);
    const double C2100 = C11096 + (zAB * C10964);
    gz[25] += cnst0 * ((C4846 - C2100) + (yCD * C7512));
    const double C8942 =
        (C18077 - ((cnst1328 + (C15377 * C17849)) * cnst4)) - (C22502 * C18057);
    const double C7668 = C8870 + (yAB * C8942);
    const double C2262 = C11096 + (yAB * C11227);
    gz[97] += cnst0 * ((C5002 - C2262) + (yCD * C7668));
    const double C9140 =
        (C18075 - ((cnst2537 + (C15949 * C17849)) * cnst4)) - (C22502 * C18070);
    const double C7824 = C8870 + (xAB * C9140);
    const double C2424 = C11096 + (xAB * C11358);
    gz[34] += cnst0 * ((C5158 - C2424) + (yCD * C7824));
    const double C2370 = C10485 + (zAB * C11243);
    gy[104] += cnst0 * ((C7728 - C2370) + (zCD * C5038));
    const double cnst2716 = C12921 * cnst4;
    const double C13199 = ((C22631 - ((C13360 * C17742) * cnst2)) -
                           ((C19940 * C22556) * cnst39)) +
                          C22706;
    const double C14701 = ((C22641 - ((C13594 * C17742) * cnst2)) -
                           ((C20314 * C22556) * cnst39)) +
                          C22709;
    const double C18002 = (C14701 * p) * cnst4;
    const double cnst2733 =
        (((cnst2716 - ((C13199 * C17849) * cnst4)) - C18002) * p) * cnst4;
    const double C5764 =
        ((C17909 - ((C5756 * C17849) * cnst4)) + C17921) - cnst2733;
    const double C5236 = C5764 + (yAB * C6466);
    const double C1108 = C5236 + (zCD * C5220);
    gy[44] += cnst0 * C1108;
    gz[41] += cnst0 * C1108;
    const double C6434 =
        (C17954 - ((cnst2537 + (C13155 * C17846)) * cnst4)) - (p * cnst2716);
    const double C5885 = (C17928 - ((cnst2584 + (C13360 * C17846)) * cnst4)) -
                         ((C13199 * p) * cnst4);
    const double C5272 = C5885 + (zAB * C6434);
    const double C14869 =
        -(((C10814 * C17742) * cnst2) + ((C18539 * C23967) * cnst184));
    const double C23424 = C14869 * p;
    const double C10710 =
        (C23418 - ((C10680 * C17849) * cnst4)) - (C23424 * cnst4);
    const double cnst2755 = C10710 * de;
    const double C5901 =
        (C18060 - ((cnst2755 + (C8567 * C17846)) * cnst4)) - cnst2733;
    const double C5289 = C5901 + (zAB * (C9124 - C11373));
    gy[50] += cnst0 * (C5289 + (zCD * C5272));
    const double C23429 = C9346 * cnst1;
    const double C9605 = (C23429 - ((C9589 * C17846) * cnst4)) - C23430;
    const double C1938 = C9605 + (xAB * C10964);
    gz[7] += cnst0 * ((C4690 - C1938) + (yCD * C7356));
    const double C9758 = (C23429 - ((C9726 * C17849) * cnst4)) - C23431;
    const double C2208 = C9758 + (xAB * C11243);
    gy[86] += cnst0 * ((C7572 - C2208) + (zCD * C4882));
    const double C6029 =
        (C17947 - ((cnst1476 + (C12450 * C17846)) * cnst4)) - (C22502 * C17905);
    const double C4804 = C6164 + (zAB * C6029);
    const double C12001 =
        -(((C10680 * C17738) * cnst2) + ((C18512 * C23965) * cnst184));
    const double C23421 = C12001 * p;
    const double C11111 =
        ((C10949 * cnst1) - ((C11081 * C17849) * cnst4)) - (C23421 * cnst4);
    const double C2127 = C11111 + (zAB * C10979);
    gy[23] += cnst0 * ((C7494 - C2127) + (zCD * C4804));
    const double C4960 = C6164 + (yAB * C6236);
    const double C2289 = C11111 + (yAB * C11243);
    gy[95] += cnst0 * ((C7650 - C2289) + (zCD * C4960));
    const double C5116 = C6164 + (xAB * C6434);
    const double C2451 = C11111 + (xAB * C11373);
    gy[32] += cnst0 * ((C7806 - C2451) + (zCD * C5116));
    const double C2019 = C9909 + (yAB * C10964);
    gz[16] += cnst0 * ((C4768 - C2019) + (yCD * C7434));
    const double C19328 =
        (C22657 - ((C19306 * C17738) * cnst2)) - (C22500 * C22594);
    const double cnst2808 = (C19328 * C18147) * cnst39;
    const double cnst2815 =
        (((C19324 * C22497) * cnst179) - ((C18925 * C17738) * cnst2)) -
        (C22500 * cnst2808);
    const double C18962 = cnst2815 + C22697;
    const double cnst2817 = (C18962 * C18147) * cnst39;
    const double cnst2821 =
        ((-(((C18152 * C17750) * cnst2) + (C22506 * cnst2817))) * C22556) *
        cnst39;
    const double C9683 = -(((C9532 * C17742) * cnst2) + cnst2821);
    const double C3458 = (C17819 - ((cnst1382 + (C11039 * C17845)) * cnst4)) -
                         ((C9683 * p) * cnst4);
    const double C2075 = C3458 + (zAB * C3323);
    gx[20] += cnst0 * ((C7458 - C2127) + (zCD * C2075));
    const double C2237 = C3458 + (yAB * C3530);
    gx[92] += cnst0 * ((C7614 - C2289) + (zCD * C2237));
    const double C2399 = C3458 + (xAB * C3728);
    gx[29] += cnst0 * ((C7770 - C2451) + (zCD * C2399));
    const double C9330 = ((C11473 - cnst1341) * cnst2) -
                         (((C9346 * C17738) * cnst2) + (C22500 * cnst1347));
    const double C11592 =
        -(((C9330 * C17742) * cnst2) + ((C18179 * C23967) * cnst184));
    const double C23402 = C11592 * p;
    const double C9573 =
        (C23408 - ((C9589 * C17845) * cnst4)) - (C23402 * cnst4);
    const double C1909 = C9573 + (xAB * C10933);
    gz[6] += cnst0 * ((C1984 - C1909) + (xCD * C7356));
    const double C11328 = -(((C11343 * C17845) + C23425) * cnst4);
    const double C10664 = -(((C10680 * C17845) + C23421) * cnst4);
    const double C2557 = C10664 + (zAB * C11328);
    const double C3720 =
        (C17819 - (((C11328 * de) + (C3728 * C17845)) * cnst4)) -
        ((C3458 * p) * cnst4);
    const double cnst2869 = C12001 * de;
    const double C22656 = (C19436 * C22497) * cnst179;
    const double cnst2879 = ((C22656 - ((C19045 * C17738) * cnst2)) -
                             ((C19440 * C22552) * cnst39)) *
                            C22552;
    const double cnst2886 =
        (((C19206 * C22497) * cnst179) - ((C18324 * C17738) * cnst2)) -
        (cnst2879 * cnst39);
    const double C11640 = -(((C9819 * C17742) * cnst2) +
                            (((cnst2886 + C22694) * C22556) * cnst39));
    const double C10668 = (C17807 - ((cnst2869 + (C10518 * C17845)) * cnst4)) -
                          ((C11640 * p) * cnst4);
    const double C3171 =
        (C17807 - (((C10664 * de) + (C3179 * C17845)) * cnst4)) -
        ((C10668 * p) * cnst4);
    gx[45] += cnst0 * (((C3171 + (zAB * C3720)) + C2557) + (xCD * C2561));
    const double C10255 = -(((C10271 * C17845) + C23415) * cnst4);
    const double C2476 = C10255 + (yAB * C11328);
    const double C22655 = (C19422 * C22497) * cnst179;
    const double cnst2915 = ((C22655 - ((C18990 * C17738) * cnst2)) -
                             ((C19411 * C22552) * cnst39)) *
                            C22552;
    const double cnst2922 =
        (-(((C18986 * C17738) * cnst2) + ((C19422 * C23965) * cnst184))) *
        C22497;
    const double cnst2927 =
        ((cnst2922 * cnst179) - ((C18279 * C17738) * cnst2)) -
        (cnst2915 * cnst39);
    const double C11625 = -(((C9638 * C17750) * cnst2) +
                            (((cnst2927 + cnst1857) * C22557) * cnst39));
    const double C10259 = (C17788 - ((cnst1555 + (C10063 * C17845)) * cnst4)) -
                          ((C11625 * p) * cnst4);
    const double C3018 =
        (C17788 - (((C10255 * de) + (C3026 * C17845)) * cnst4)) -
        ((C10259 * p) * cnst4);
    gx[36] += cnst0 * (((C3018 + (yAB * C3720)) + C2476) + (xCD * C2480));
    const double C10454 = -(((C10424 * C17846) + C23421) * cnst4);
    const double C2343 = C10454 + (zAB * C11227);
    const double cnst2956 = ((C22656 - ((C20512 * C17742) * cnst2)) -
                             ((C20886 * C22556) * cnst39)) *
                            C22556;
    const double cnst2963 =
        (((C20710 * C22497) * cnst179) - ((C19940 * C17742) * cnst2)) -
        (cnst2956 * cnst39);
    const double C14583 = -(((C13199 * C17738) * cnst2) +
                            (((cnst2963 + C22711) * C22552) * cnst39));
    const double C13375 = (C17927 - ((cnst2869 + (C13345 * C17846)) * cnst4)) -
                          ((C14583 * p) * cnst4);
    const double C5817 =
        (C17927 - (((C10454 * de) + (C5808 * C17846)) * cnst4)) -
        ((C13375 * p) * cnst4);
    gy[103] += cnst0 * (((C5817 + (zAB * C6244)) + C2343) + (yCD * C5038));
    const double C11065 =
        ((C11343 * cnst1) - ((C11081 * C17845) * cnst4)) - (C23410 * cnst4);
    const double C2071 = C11065 + (zAB * C10933);
    const double cnst2978 = C12103 * de;
    const double cnst2988 =
        ((-(((cnst2978 + (C9987 * C17845)) + (C9593 * p)) * cnst4)) * cnst1) -
        (((C10933 * de) + (C3323 * C17845)) * cnst4);
    const double C9300 =
        ((C22620 - ((C9318 * C17738) * cnst2)) - (C22500 * cnst1311)) +
        ((C9350 - cnst1287) * cnst2);
    const double C18183 =
        ((C22645 - ((C18152 * C17738) * cnst2)) - (C22500 * cnst2817)) +
        ((C18153 - cnst1302) * cnst2);
    const double C22568 = (C18183 * C18147) * cnst39;
    const double C9429 = -(((C9300 * C17742) * cnst2) + (C22504 * C22568));
    const double C2729 = (C17757 - ((cnst1599 + (C9444 * C17845)) * cnst4)) -
                         ((C9429 * p) * cnst4);
    const double C3315 = (cnst2988 + C17811) - ((C2729 * p) * cnst4);
    const double cnst3022 =
        ((C3728 * cnst1) - (((C11065 * de) + (C3458 * C17845)) * cnst4)) +
        C17818;
    const double cnst3034 = ((C22659 - ((C19488 * C17738) * cnst2)) -
                             ((C19579 * C22552) * cnst39)) *
                            C22552;
    const double cnst3041 =
        (((C19525 * C22497) * cnst179) - ((C19328 * C17738) * cnst2)) -
        (cnst3034 * cnst39);
    const double cnst3049 =
        (((C19393 * C22497) * cnst179) - ((C18962 * C17738) * cnst2)) -
        (((cnst3041 + C22700) * C22552) * cnst39);
    const double C19139 = cnst3049 + ((C18925 - cnst2808) * cnst2);
    const double C18686 =
        -(((C18183 * C17750) * cnst2) + ((C19139 * C22557) * cnst39));
    const double C9517 = -(((C9300 * C17750) * cnst2) + (C22506 * C22568));
    const double cnst3064 =
        ((-(((C9517 * C17742) * cnst2) + ((C18686 * C22556) * cnst39))) * p) *
        cnst4;
    const double cnst3066 =
        (((C17842 - ((cnst1421 + (C9683 * C17845)) * cnst4)) - cnst3064) * p) *
        cnst4;
    const double C3450 = cnst3022 - cnst3066;
    gx[18] += cnst0 * (((C3450 + (zAB * C3315)) + C2071) + (xCD * C2075));
    const double C2233 = C11065 + (yAB * C11196);
    const double cnst3070 = C12133 * de;
    const double cnst3080 =
        ((-(((cnst3070 + (C10621 * C17845)) + (C9730 * p)) * cnst4)) * cnst1) -
        (((C11196 * de) + (C3530 * C17845)) * cnst4);
    const double C2801 = (C17767 - ((cnst1350 + (C9532 * C17845)) * cnst4)) -
                         ((C9517 * p) * cnst4);
    const double C3522 = (cnst3080 + C17820) - ((C2801 * p) * cnst4);
    gx[90] += cnst0 * (((C3450 + (yAB * C3522)) + C2233) + (xCD * C2237));
    const double C2395 = C11065 + (xAB * C11328);
    gx[27] += cnst0 * (((C3450 + (xAB * C3720)) + C2395) + (xCD * C2399));
    const double cnst3097 = C10439 * de;
    const double C3100 = -(((cnst3097 + (C10412 * C17845)) + C17796) * cnst4);
    const double cnst3108 =
        ((C3100 * cnst1) - (((C10391 * de) + (C3099 * C17845)) * cnst4)) +
        C17794;
    const double cnst3109 = C11915 * de;
    const double C22688 = (C9300 - C22568) * cnst72;
    const double C17832 =
        (C22688 - (((C9517 * C17750) * cnst2) + ((C18686 * C22557) * cnst39))) *
        p;
    const double cnst3119 =
        ((cnst1645 - ((cnst3109 + (C9819 * C17845)) * cnst4)) -
         (C17832 * cnst4)) *
        p;
    const double C3090 = cnst3108 - (cnst3119 * cnst4);
    gx[99] += cnst0 * (((C3090 + (zAB * C3522)) + C2314) + (xCD * C2318));
    const double cnst3124 = C9894 * de;
    const double C2875 = -(((cnst3124 + (C9867 * C17845)) + C17774) * cnst4);
    const double cnst3135 =
        ((C2875 * cnst1) - (((C9846 * de) + (C2874 * C17845)) * cnst4)) +
        C17772;
    const double cnst3136 = C11710 * de;
    const double cnst3146 =
        (-(((C18183 * C17742) * cnst2) + ((C19139 * C22556) * cnst39))) *
        C22556;
    const double C17864 =
        ((C22688 - (((C9429 * C17742) * cnst2) + (cnst3146 * cnst39))) * p) *
        cnst4;
    const double cnst3152 =
        (((cnst1816 - ((cnst3136 + (C9638 * C17845)) * cnst4)) - C17864) * p) *
        cnst4;
    const double C2865 = cnst3135 - cnst3152;
    gx[9] += cnst0 * (((C2865 + (yAB * C3315)) + C1990) + (xCD * C1994));
    const double cnst3155 = C11473 * de;
    const double cnst3165 =
        ((-(((cnst3155 + (C12213 * C17846)) + (C12450 * p)) * cnst4)) * cnst1) -
        (((C10964 * de) + (C6029 * C17846)) * cnst4);
    const double C12831 =
        ((C22628 - ((C12716 * C17742) * cnst2)) - (C22504 * C22597)) +
        ((C12830 - cnst523) * cnst2);
    const double C19834 =
        ((C22646 - ((C19749 * C17742) * cnst2)) - (C22504 * C22605)) +
        ((C19735 - cnst1141) * cnst2);
    const double C22601 = (C19834 * C18147) * cnst39;
    const double C12815 = -(((C12831 * C17738) * cnst2) + (C22500 * C22601));
    const double C5583 = (C17890 - ((cnst1490 + (C12700 * C17846)) * cnst4)) -
                         ((C12815 * p) * cnst4);
    const double C6037 = (cnst3165 + C17944) - ((C5583 * p) * cnst4);
    const double cnst3198 =
        ((C6236 * cnst1) - (((C11096 * de) + (C6164 * C17846)) * cnst4)) +
        C17951;
    const double C20632 = ((C22655 - ((C20458 * C17742) * cnst2)) -
                           ((C20859 * C22556) * cnst39)) +
                          ((C20444 - cnst1394) * cnst2);
    const double C20247 =
        -(((C19834 * C17750) * cnst2) + ((C20632 * C22557) * cnst39));
    const double C13067 = -(((C12831 * C17750) * cnst2) + (C22506 * C22601));
    const double cnst3225 =
        ((-(((C13067 * C17738) * cnst2) + ((C20247 * C22552) * cnst39))) * p) *
        cnst4;
    const double cnst3226 =
        (((C17975 - ((cnst1555 + (C12906 * C17846)) * cnst4)) - cnst3225) * p) *
        cnst4;
    const double C6172 = cnst3198 - cnst3226;
    gy[22] += cnst0 * (((C6172 + (zAB * C6037)) + C2100) + (yCD * C4804));
    gy[94] += cnst0 * (((C6172 + (yAB * C6244)) + C2262) + (yCD * C4960));
    const double cnst3240 =
        ((-(((cnst3070 + (C13448 * C17846)) + (C13155 * p)) * cnst4)) * cnst1) -
        (((C11358 * de) + (C6434 * C17846)) * cnst4);
    const double C5732 = (C17923 - ((cnst2543 + (C12921 * C17846)) * cnst4)) -
                         ((C13067 * p) * cnst4);
    const double C6442 = (cnst3240 + C17952) - ((C5732 * p) * cnst4);
    gy[31] += cnst0 * (((C6172 + (xAB * C6442)) + C2424) + (yCD * C5116));
    const double C5809 = -(((cnst3097 + (C13245 * C17846)) + C17934) * cnst4);
    const double cnst3262 =
        ((C5809 * cnst1) - (((C10695 * de) + (C5885 * C17846)) * cnst4)) +
        C17940;
    const double cnst3263 = C14811 * de;
    const double C22708 = (C12831 - C22601) * cnst72;
    const double C17974 = (C22708 - (((C13067 * C17750) * cnst2) +
                                     ((C20247 * C22557) * cnst39))) *
                          p;
    const double cnst3273 =
        ((cnst857 - ((cnst3263 + (C13199 * C17846)) * cnst4)) -
         (C17974 * cnst4)) *
        p;
    const double C5893 = cnst3262 - (cnst3273 * cnst4);
    gy[49] += cnst0 * (((C5893 + (zAB * C6442)) + C2586) + (yCD * C5272));
    const double C5435 = (C17878 - ((cnst1599 + (C12303 * C17846)) * cnst4)) -
                         ((C12493 * p) * cnst4);
    const double C4648 = C5435 + (xAB * C6029);
    const double cnst3283 = C9346 * de;
    const double C5359 =
        -(((cnst3283 + (C12183 * C17846)) + (C12303 * p)) * cnst4);
    const double cnst3294 =
        ((C5359 * cnst1) - (((C9605 * de) + (C5435 * C17846)) * cnst4)) +
        C17889;
    const double cnst3304 =
        (-(((C19834 * C17738) * cnst2) + ((C20632 * C22552) * cnst39))) *
        C22552;
    const double C17996 =
        ((C22708 - (((C12815 * C17738) * cnst2) + (cnst3304 * cnst39))) * p) *
        cnst4;
    const double C17983 =
        (((cnst2100 - ((cnst3136 + (C12493 * C17846)) * cnst4)) - C17996) * p) *
        cnst4;
    const double C5443 = cnst3294 - C17983;
    gy[4] += cnst0 * (((C5443 + (xAB * C6037)) + C1938) + (yCD * C4648));
    const double cnst3318 =
        ((C8735 * cnst1) - (((C11111 * de) + (C8870 * C17849)) * cnst4)) +
        C18081;
    const double C22113 = ((C22656 - ((C21952 * C17750) * cnst2)) -
                           ((C22324 * C22557) * cnst39)) +
                          ((C21938 - cnst1528) * cnst2);
    const double C21449 =
        ((C22647 - ((C21236 * C17750) * cnst2)) - (C22506 * C22617)) +
        ((C21222 - cnst885) * cnst2);
    const double C21755 =
        -(((C21449 * C17742) * cnst2) + ((C22113 * C22556) * cnst39));
    const double C16243 =
        ((C22630 - ((C16039 * C17750) * cnst2)) - (C22506 * C22611)) +
        ((C16242 - cnst714) * cnst2);
    const double C22614 = (C21449 * C18147) * cnst39;
    const double C16388 = -(((C16243 * C17742) * cnst2) + (C22504 * C22614));
    const double cnst3359 =
        ((-(((C16388 * C17738) * cnst2) + ((C21755 * C22552) * cnst39))) * p) *
        cnst4;
    const double cnst3360 =
        (((C18105 - ((cnst2869 + (C16139 * C17849)) * cnst4)) - cnst3359) * p) *
        cnst4;
    const double C8878 = cnst3318 - cnst3360;
    gz[26] += cnst0 * (((C8878 + (zAB * C8743)) + C2127) + (zCD * C7512));
    const double cnst3371 =
        ((-(((cnst3155 + (C15007 * C17849)) + (C15377 * p)) * cnst4)) * cnst1) -
        (((C11243 * de) + (C8942 * C17849)) * cnst4);
    const double C16227 = -(((C16243 * C17738) * cnst2) + (C22500 * C22614));
    const double C8517 = (C18030 - ((cnst2489 + (C16023 * C17849)) * cnst4)) -
                         ((C16227 * p) * cnst4);
    const double C8950 = (cnst3371 + C18083) - ((C8517 * p) * cnst4);
    gz[98] += cnst0 * (((C8878 + (yAB * C8950)) + C2289) + (zCD * C7668));
    const double cnst3394 =
        ((-(((cnst2978 + (C15624 * C17849)) + (C15949 * p)) * cnst4)) * cnst1) -
        (((C11373 * de) + (C9140 * C17849)) * cnst4);
    const double C8591 = (C18053 - ((cnst2584 + (C16154 * C17849)) * cnst4)) -
                         ((C16388 * p) * cnst4);
    const double C9148 = (cnst3394 + C18082) - ((C8591 * p) * cnst4);
    gz[35] += cnst0 * (((C8878 + (xAB * C9148)) + C2451) + (zCD * C7824));
    const double C8438 = (C18036 - ((cnst2543 + (C15715 * C17849)) * cnst4)) -
                         ((C15993 * p) * cnst4);
    const double C7902 = C8438 + (yAB * C9140);
    const double C8293 =
        -(((cnst3124 + (C15510 * C17849)) + (C15715 * p)) * cnst4);
    const double cnst3420 =
        ((C8293 * cnst1) - (((C10302 * de) + (C8438 * C17849)) * cnst4)) +
        C18051;
    const double C22718 = (C16243 - C22614) * cnst72;
    const double C18106 = (C22718 - (((C16388 * C17742) * cnst2) +
                                     ((C21755 * C22556) * cnst39))) *
                          p;
    const double C18056 =
        ((cnst1121 - ((cnst3263 + (C15993 * C17849)) * cnst4)) -
         (C18106 * cnst4)) *
        p;
    const double C8446 = cnst3420 - (C18056 * cnst4);
    gz[44] += cnst0 * (((C8446 + (yAB * C9148)) + C2532) + (zCD * C7902));
    const double C8213 = (C18008 - ((cnst1350 + (C15185 * C17849)) * cnst4)) -
                         ((C15464 * p) * cnst4);
    const double C7590 = C8213 + (xAB * C8942);
    const double C8068 =
        -(((cnst3283 + (C14977 * C17849)) + (C15185 * p)) * cnst4);
    const double cnst3447 =
        ((C8068 * cnst1) - (((C9758 * de) + (C8213 * C17849)) * cnst4)) +
        C18029;
    const double cnst3457 =
        (-(((C21449 * C17738) * cnst2) + ((C22113 * C22552) * cnst39))) *
        C22552;
    const double C18129 =
        ((C22718 - (((C16227 * C17738) * cnst2) + (cnst3457 * cnst39))) * p) *
        cnst4;
    const double C18118 =
        (((cnst1272 - ((cnst3109 + (C15464 * C17849)) * cnst4)) - C18129) * p) *
        cnst4;
    const double C8221 = cnst3447 - C18118;
    gz[89] += cnst0 * (((C8221 + (xAB * C8950)) + C2208) + (zCD * C7590));
    const double C1913 = C2729 + (xAB * C3323);
    const double cnst3472 =
        ((C3323 * cnst4) - (((C9573 * de) + (C2729 * C17845)) * cnst4)) +
        C17756;
    const double cnst3474 = C11592 * de;
    const double C18625 = ((C22648 - ((C18183 * C17738) * cnst2)) -
                           ((C19139 * C22552) * cnst39)) +
                          ((3 * (C18152 - cnst2817)) * cnst72);
    const double C9334 =
        ((C22622 - ((C9300 * C17738) * cnst2)) - (C22500 * C22568)) +
        ((3 * (C9318 - cnst1311)) * cnst72);
    const double cnst3501 =
        ((-(((C9334 * C17742) * cnst2) + ((C18625 * C22556) * cnst39))) * p) *
        cnst4;
    const double cnst3502 =
        (((3 * C17756) - ((cnst3474 + (C9429 * C17845)) * cnst4)) - cnst3501) *
        p;
    const double C2721 = cnst3472 - (cnst3502 * cnst4);
    gx[0] += cnst0 * (((C2721 + (xAB * C3315)) + C1909) + (xCD * C1913));
    const double C2156 = C2801 + (xAB * C3530);
    const double C11652 =
        -(((C9330 * C17750) * cnst2) + ((C18179 * C23968) * cnst184));
    const double C23406 = C11652 * p;
    const double C9710 =
        (C23411 - ((C9726 * C17845) * cnst4)) - (C23406 * cnst4);
    const double C2152 = C9710 + (xAB * C11196);
    const double cnst3524 =
        ((C3530 * cnst4) - (((C9710 * de) + (C2801 * C17845)) * cnst4)) +
        C17766;
    const double cnst3526 = C11652 * de;
    const double cnst3536 =
        ((-(((C9334 * C17750) * cnst2) + ((C18625 * C22557) * cnst39))) * p) *
        cnst4;
    const double cnst3537 =
        (((3 * C17766) - ((cnst3526 + (C9517 * C17845)) * cnst4)) - cnst3536) *
        p;
    const double C2793 = cnst3524 - (cnst3537 * cnst4);
    gx[81] += cnst0 * (((C2793 + (xAB * C3522)) + C2152) + (xCD * C2156));
    const double C4726 = C5583 + (yAB * C6029);
    const double cnst3549 = C11797 * de;
    const double C20233 = ((C22649 - ((C19834 * C17742) * cnst2)) -
                           ((C20632 * C22556) * cnst39)) +
                          (3 * cnst1426);
    const double C13022 =
        ((C22629 - ((C12831 * C17742) * cnst2)) - (C22504 * C22601)) +
        (3 * cnst1456);
    const double cnst3573 =
        ((-(((C13022 * C17738) * cnst2) + ((C20233 * C22552) * cnst39))) * p) *
        cnst4;
    const double C17912 =
        (((3 * C17905) - ((cnst3549 + (C12815 * C17846)) * cnst4)) - cnst3573) *
        p;
    const double C5592 =
        (((C6029 * cnst4) - ((cnst2679 + (C5583 * C17846)) * cnst4)) + C17905) -
        (C17912 * cnst4);
    gy[13] += cnst0 * (((C5592 + (yAB * C6037)) + C2019) + (yCD * C4726));
    const double C5194 = C5732 + (yAB * C6434);
    const double C14682 =
        -(((C10135 * C17750) * cnst2) + ((C18363 * C23968) * cnst184));
    const double C23417 = C14682 * p;
    const double C10286 =
        (C23418 - ((C10271 * C17846) * cnst4)) - (C23417 * cnst4);
    const double C2505 = C10286 + (yAB * C11358);
    const double cnst3595 =
        ((C6434 * cnst4) - (((C10286 * de) + (C5732 * C17846)) * cnst4)) +
        C17921;
    const double cnst3597 = C14682 * de;
    const double cnst3607 =
        ((-(((C13022 * C17750) * cnst2) + ((C20233 * C22557) * cnst39))) * p) *
        cnst4;
    const double cnst3608 =
        (((3 * C17921) - ((cnst3597 + (C13067 * C17846)) * cnst4)) - cnst3607) *
        p;
    const double C5740 = cnst3595 - (cnst3608 * cnst4);
    gy[40] += cnst0 * (((C5740 + (yAB * C6442)) + C2505) + (yCD * C5194));
    const double C7746 = C8517 + (zAB * C8942);
    const double cnst3620 = C12045 * de;
    const double C21782 = ((C22652 - ((C21449 * C17750) * cnst2)) -
                           ((C22113 * C22557) * cnst39)) +
                          (3 * C22720);
    const double C16519 =
        ((C22632 - ((C16243 * C17750) * cnst2)) - (C22506 * C22614)) +
        (3 * C22715);
    const double cnst3644 =
        ((-(((C16519 * C17738) * cnst2) + ((C21782 * C22552) * cnst39))) * p) *
        cnst4;
    const double C18069 =
        (((3 * C18057) - ((cnst3620 + (C16227 * C17849)) * cnst4)) - cnst3644) *
        p;
    const double C8526 =
        (((C8942 * cnst4) - ((cnst2514 + (C8517 * C17849)) * cnst4)) + C18057) -
        (C18069 * cnst4);
    gz[107] += cnst0 * (((C8526 + (zAB * C8950)) + C2370) + (zCD * C7746));
    const double C7980 = C8591 + (zAB * C9140);
    const double C2613 = C10710 + (zAB * C11373);
    const double cnst3657 = C14869 * de;
    const double cnst3668 =
        ((-(((C16519 * C17742) * cnst2) + ((C21782 * C22556) * cnst39))) * p) *
        cnst4;
    const double C18072 =
        (((3 * C18070) - ((cnst3657 + (C16388 * C17849)) * cnst4)) - cnst3668) *
        p;
    const double C8599 =
        (((C9140 * cnst4) - ((cnst2755 + (C8591 * C17849)) * cnst4)) + C18070) -
        (C18072 * cnst4);
    gz[53] += cnst0 * (((C8599 + (zAB * C9148)) + C2613) + (zCD * C7980));
    gz[105] += cnst0 * ((C2389 - C2314) + (xCD * C7746));
    gz[51] += cnst0 * ((C2632 - C2557) + (xCD * C7980));
    gz[24] += cnst0 * ((C2146 - C2071) + (xCD * C7512));
    gz[96] += cnst0 * ((C2308 - C2233) + (xCD * C7668));
    gz[33] += cnst0 * ((C2470 - C2395) + (xCD * C7824));
    gx[47] += cnst0 * ((C7926 - C2613) + (zCD * C2561));
    gz[42] += cnst0 * ((C2551 - C2476) + (xCD * C7902));
    gy[12] += cnst0 * ((C2030 - C1990) + (xCD * C4726));
    gy[39] += cnst0 * ((C2516 - C2476) + (xCD * C5194));
    gy[21] += cnst0 * ((C2111 - C2071) + (xCD * C4804));
    gy[93] += cnst0 * ((C2273 - C2233) + (xCD * C4960));
    gy[30] += cnst0 * ((C2435 - C2395) + (xCD * C5116));
    gx[37] += cnst0 * ((C5166 - C2505) + (yCD * C2480));
    const double cnst3684 = 0.5 * cnst0;
    const double C1320 = C2777 + (yAB * C2704);
    const double C17741 = C9318 * cnst1;
    const double C2713 = (C17741 - ((C2704 * C17849) * cnst4)) - C17851;
    const double C1336 = C2785 + (yAB * C2713);
    const double C161 = C1336 + (zCD * C1320);
    const double cnst3691 = cnst3684 * C161;
    const double C8318 = -(((C9988 * C17849) + C17786) * cnst4);
    const double C6913 = C8318 + (yAB * C8239);
    const double C2938 = (C17773 - ((C8239 * C17849) * cnst4)) - C17860;
    const double C1579 =
        ((C17785 - ((C8318 * C17849) * cnst4)) - C17861) + (yAB * C2938);
    const double C350 = C1579 + (zCD * C6913);
    const double cnst3704 = cnst3684 * C350;
    gx[125] += cnst3691 - cnst3704;
    gz[119] += cnst3691 - cnst3704;
    gy[48] += cnst0 * ((C2597 - C2557) + (xCD * C5272));
    gz[106] += cnst0 * ((C5080 - C2343) + (yCD * C7746));
    gz[52] += cnst0 * ((C5314 - C2586) + (yCD * C7980));
    gz[88] += cnst0 * ((C4924 - C2181) + (yCD * C7590));
    gx[19] += cnst0 * ((C4776 - C2100) + (yCD * C2075));
    gx[91] += cnst0 * ((C4932 - C2262) + (yCD * C2237));
    gx[28] += cnst0 * ((C5088 - C2424) + (yCD * C2399));
    const double C4309 = C5708 + (zAB * C5557);
    const double C5636 =
        ((3 * C17773) - ((C9988 * C17846) * cnst4)) - ((C10183 * p) * cnst4);
    const double C2911 =
        (((C13755 * cnst4) - ((C5557 * C17846) * cnst4)) + C17773) -
        ((C5636 * p) * cnst4);
    const double C1625 = C3058 + (zAB * C2911);
    const double C385 = C1625 + (yCD * C4309);
    const double cnst3728 = cnst3684 * C385;
    const double C1374 = C2825 + (zAB * C2677);
    const double C2686 = (C17741 - ((C2677 * C17846) * cnst4)) - C17848;
    const double C1382 = C2833 + (zAB * C2686);
    const double C196 = C1382 + (yCD * C1374);
    const double cnst3735 = cnst3684 * C196;
    gx[130] += cnst3735 - cnst3728;
    gy[127] += cnst3735 - cnst3728;
    gy[84] += cnst0 * ((C2192 - C2152) + (xCD * C4882));
    const double C4206 = C5610 + (xAB * C5611);
    const double C17906 = C12716 * cnst1;
    const double C5620 = (C17906 - ((C5611 * C17849) * cnst4)) - C17990;
    const double C4222 = C5619 + (xAB * C5620);
    const double C289 = C4222 + (zCD * C4206);
    const double cnst3743 = cnst3684 * C289;
    const double C8040 = -(((C12166 * C17849) + C17885) * cnst4);
    const double C6628 = C8040 + (xAB * C8041);
    const double C5395 = (C17878 - ((C8041 * C17849) * cnst4)) - cnst669;
    const double C3988 =
        ((C17877 - ((C8040 * C17849) * cnst4)) - cnst2202) + (xAB * C5395);
    const double C100 = C3988 + (zCD * C6628);
    const double cnst3756 = cnst3684 * C100;
    gy[116] += cnst3756 - cnst3743;
    gz[113] += cnst3756 - cnst3743;
    const double C5575 =
        ((C16549 * cnst4) - ((C8239 * C17846) * cnst4)) - ((C8318 * p) * cnst4);
    const double C4327 = C5724 + (zAB * C5575);
    const double C373 = C4327 + (zCD * C4309);
    const double C2695 =
        ((C15037 * cnst4) - ((C8041 * C17845) * cnst4)) - ((C8040 * p) * cnst4);
    const double C1391 = C2841 + (zAB * C2695);
    const double C203 = C1391 + (zCD * C1374);
    const double res27 = (cnst3684 * C203) - (cnst3684 * C373);
    gx[131] += res27;
    gy[128] += res27;
    const double C4362 = C5756 + (zAB * C5611);
    const double C401 = C4327 + (xCD * C4362);
    const double C6784 = C8189 + (zAB * C8041);
    const double C193 = C1391 + (xCD * C6784);
    const double res28 = (cnst3684 * C193) - (cnst3684 * C401);
    gz[129] += res28;
    gy[132] += res28;
    const double C6991 = C8390 + (zAB * C8239);
    const double C368 = C4327 + (yCD * C6991);
    const double C1401 = C2849 + (zAB * C2704);
    const double C217 = C1391 + (yCD * C1401);
    const double res29 = (cnst3684 * C217) - (cnst3684 * C368);
    gz[127] += res29;
    gx[133] += res29;
    gx[100] += cnst0 * ((C5010 - C2343) + (yCD * C2318));
    const double C4231 = C5636 + (yAB * C5557);
    const double C5548 = (C17906 - ((C5557 * C17845) * cnst4)) - cnst1847;
    const double C17918 = C12831 * cnst1;
    const double C4230 =
        ((C17918 - ((C5636 * C17845) * cnst4)) - cnst1902) + (yAB * C5548);
    const double C296 = C4230 + (xCD * C4231);
    const double cnst3797 = cnst3684 * C296;
    const double C1293 = C2753 + (yAB * C2677);
    const double C2676 =
        ((3 * C17878) - ((C12166 * C17845) * cnst4)) - ((C12198 * p) * cnst4);
    const double C5323 =
        (((C9382 * cnst4) - ((C2677 * C17845) * cnst4)) + C17878) -
        ((C2676 * p) * cnst4);
    const double C3996 = C5403 + (yAB * C5323);
    const double C107 = C3996 + (xCD * C1293);
    const double cnst3814 = cnst3684 * C107;
    gy[117] += cnst3814 - cnst3797;
    gx[120] += cnst3814 - cnst3797;
    gx[1] += cnst0 * ((C4620 - C1938) + (yCD * C1913));
    const double C4153 = C5556 + (xAB * C5557);
    const double C1463 = C2910 + (xAB * C2911);
    const double C259 = C1463 + (yCD * C4153);
    const double cnst3819 = cnst3684 * C259;
    const double C1212 = C2676 + (xAB * C2677);
    const double C17740 = C9300 * cnst1;
    const double C1220 =
        ((C17740 - ((C2676 * C17846) * cnst4)) - C17847) + (xAB * C2686);
    const double C70 = C1220 + (yCD * C1212);
    const double cnst3826 = cnst3684 * C70;
    gx[112] += cnst3826 - cnst3819;
    gy[109] += cnst3826 - cnst3819;
    const double C4308 = C5700 + (zAB * C5548);
    const double C359 = C4308 + (xCD * C4309);
    const double cnst3829 = cnst3684 * C359;
    const double C4074 = C5475 + (zAB * C5323);
    const double C170 = C4074 + (xCD * C1374);
    const double cnst3832 = cnst3684 * C170;
    gy[126] += cnst3832 - cnst3829;
    gx[129] += cnst3832 - cnst3829;
    gx[82] += cnst0 * ((C4854 - C2181) + (yCD * C2156));
    gy[14] += cnst0 * ((C7416 - C2046) + (zCD * C4726));
    const double C8050 = (C18008 - ((C8041 * C17846) * cnst4)) - cnst478;
    const double C6792 = C8197 + (zAB * C8050);
    const double C200 = C6792 + (yCD * C6784);
    const double cnst3840 = cnst3684 * C200;
    const double C5684 =
        ((3 * C18036) - ((C15625 * C17846) * cnst4)) - ((C15816 * p) * cnst4);
    const double C8275 =
        (((C12891 * cnst4) - ((C5611 * C17846) * cnst4)) + C18036) -
        ((C5684 * p) * cnst4);
    const double C7026 = C8422 + (zAB * C8275);
    const double C389 = C7026 + (yCD * C4362);
    const double cnst3856 = cnst3684 * C389;
    gz[130] += cnst3840 - cnst3856;
    gy[133] += cnst3840 - cnst3856;
    gy[41] += cnst0 * ((C7884 - C2532) + (zCD * C5194));
    const double C4050 = C5459 + (yAB * C8041);
    const double C4066 = C5467 + (yAB * C5395);
    const double C163 = C4066 + (zCD * C4050);
    const double cnst3861 = cnst3684 * C163;
    const double C4284 = C5684 + (yAB * C5611);
    const double C4300 =
        ((C17918 - ((C5684 * C17849) * cnst4)) - C17991) + (yAB * C5620);
    const double C352 = C4300 + (zCD * C4284);
    const double cnst3868 = cnst3684 * C352;
    gy[125] += cnst3861 - cnst3868;
    gz[122] += cnst3861 - cnst3868;
    const double C17406 = (4 * C22717) - (((C15816 * C17742) * cnst2) +
                                          ((C21674 * C22556) * cnst39));
    const double cnst3888 = (((4 * C18048) - ((C15816 * C17846) * cnst4)) -
                             ((C17406 * p) * cnst4)) *
                            p;
    const double C8350 =
        (((3 * C17909) - ((C5684 * C17846) * cnst4)) + C18048) -
        (cnst3888 * cnst4);
    const double C6948 = C8350 + (yAB * C8275);
    const double C326 = C6948 + (yCD * C4284);
    const double cnst3890 = cnst3684 * C326;
    const double C6714 = C8125 + (yAB * C8050);
    const double C137 = C6714 + (yCD * C4050);
    const double cnst3893 = cnst3684 * C137;
    gz[121] += cnst3893 - cnst3890;
    gy[124] += cnst3893 - cnst3890;
    gy[5] += cnst0 * ((C7338 - C1965) + (zCD * C4648));
    const double C6870 = C8274 + (xAB * C8275);
    const double C263 = C6870 + (yCD * C4206);
    const double cnst3897 = cnst3684 * C263;
    const double C6636 =
        ((C18007 - ((C8040 * C17846) * cnst4)) - cnst2369) + (xAB * C8050);
    const double C74 = C6636 + (yCD * C6628);
    const double cnst3903 = cnst3684 * C74;
    gz[112] += cnst3903 - cnst3897;
    gy[115] += cnst3903 - cnst3897;
    gx[11] += cnst0 * ((C7380 - C2046) + (zCD * C1994));
    const double C8230 =
        (C18036 - ((C8239 * C17845) * cnst4)) - ((C2928 * p) * cnst4);
    const double C8310 =
        (C18048 - ((C8318 * C17845) * cnst4)) -
        ((((C18048 - ((C15609 * C17845) * cnst4)) - C18126) * p) * cnst4);
    const double C6912 = C8310 + (yAB * C8230);
    const double C298 = C6912 + (xCD * C6913);
    const double cnst3918 = cnst3684 * C298;
    const double C2703 =
        ((3 * C18008) - ((C14960 * C17845) * cnst4)) - ((C14992 * p) * cnst4);
    const double C8005 =
        (((C9414 * cnst4) - ((C2704 * C17845) * cnst4)) + C18008) -
        ((C2703 * p) * cnst4);
    const double C6678 = C8085 + (yAB * C8005);
    const double C109 = C6678 + (xCD * C1320);
    const double cnst3934 = cnst3684 * C109;
    gz[117] += cnst3934 - cnst3918;
    gx[123] += cnst3934 - cnst3918;
    gx[2] += cnst0 * ((C7302 - C1965) + (zCD * C1913));
    const double C6990 = C8382 + (zAB * C8230);
    const double C361 = C6990 + (xCD * C6991);
    const double cnst3938 = cnst3684 * C361;
    const double C6756 = C8157 + (zAB * C8005);
    const double C172 = C6756 + (xCD * C1401);
    const double cnst3941 = cnst3684 * C172;
    gz[126] += cnst3941 - cnst3938;
    gx[132] += cnst3941 - cnst3938;
    gx[83] += cnst0 * ((C7536 - C2208) + (zCD * C2156));
    const double C1482 = C2928 + (xAB * C8239);
    const double C1498 = C2937 + (xAB * C2938);
    const double C287 = C1498 + (zCD * C1482);
    const double cnst3946 = cnst3684 * C287;
    const double C1239 = C2703 + (xAB * C2704);
    const double C1255 =
        ((C17740 - ((C2703 * C17849) * cnst4)) - C17850) + (xAB * C2713);
    const double C98 = C1255 + (zCD * C1239);
    const double cnst3953 = cnst3684 * C98;
    gx[116] += cnst3953 - cnst3946;
    gz[110] += cnst3953 - cnst3946;
    const double C6834 = C8229 + (xAB * C8230);
    const double C235 = C6834 + (xCD * C1482);
    const double cnst3956 = cnst3684 * C235;
    const double C17058 = (4 * C22716) - (((C14992 * C17738) * cnst2) +
                                          ((C21529 * C22552) * cnst39));
    const double cnst3976 = (((4 * C18007) - ((C14992 * C17845) * cnst4)) -
                             ((C17058 * p) * cnst4)) *
                            p;
    const double C8004 =
        (((3 * C17762) - ((C2703 * C17845) * cnst4)) + C18007) -
        (cnst3976 * cnst4);
    const double C6600 = C8004 + (xAB * C8005);
    const double C46 = C6600 + (xCD * C1239);
    const double cnst3978 = cnst3684 * C46;
    gz[108] += cnst3978 - cnst3956;
    gx[114] += cnst3978 - cnst3956;
    const double C1660 = C3082 + (zAB * C2938);
    const double C413 = C1660 + (zCD * C6991);
    const double cnst3981 = cnst3684 * C413;
    const double C1417 = C2857 + (zAB * C2713);
    const double C224 = C1417 + (zCD * C1401);
    const double cnst3984 = cnst3684 * C224;
    gx[134] += cnst3984 - cnst3981;
    gz[128] += cnst3984 - cnst3981;
    gz[87] += cnst0 * ((C2227 - C2152) + (xCD * C7590));
    const double C928 = (C2370 + C2336) + (xCD * C7693);
    gz[99] += cnst0 * C928;
    gx[105] += cnst0 * C928;
    const double C11815 = (4 * C22689) - (((C10183 * C17742) * cnst2) +
                                          ((C18772 * C22556) * cnst39));
    const double cnst4006 = (((4 * C17785) - ((C10183 * C17846) * cnst4)) -
                             ((C11815 * p) * cnst4)) *
                            p;
    const double C2986 =
        (((3 * cnst2663) - ((C5636 * C17846) * cnst4)) + C17785) -
        (cnst4006 * cnst4);
    const double C1544 = C2986 + (yAB * C2911);
    const double C322 = C1544 + (yCD * C4231);
    const double cnst4008 = cnst3684 * C322;
    const double C1301 = C2761 + (yAB * C2686);
    const double C133 = C1301 + (yCD * C1293);
    const double cnst4011 = cnst3684 * C133;
    gx[121] += cnst4011 - cnst4008;
    gy[118] += cnst4011 - cnst4008;
    gy[3] += cnst0 * ((C1949 - C1909) + (xCD * C4648));
    const double C674 = (C2019 + C2003) + (xCD * C4699);
    gy[9] += cnst0 * C674;
    gx[12] += cnst0 * C674;
    const double C4144 = C5539 + (zAB * C5395);
    const double C226 = C4144 + (zCD * C6784);
    const double cnst4016 = cnst3684 * C226;
    const double C4378 = C5764 + (zAB * C5620);
    const double C415 = C4378 + (zCD * C4362);
    const double cnst4019 = cnst3684 * C415;
    gy[134] += cnst4016 - cnst4019;
    gz[131] += cnst4016 - cnst4019;
    gz[43] += cnst0 * ((C5236 - C2505) + (yCD * C7902));
    const double C1145 = (C2613 + C5289) + (yCD * C7954);
    gz[49] += cnst0 * C1145;
    gy[52] += cnst0 * C1145;
    const double C7044 = C8438 + (zAB * C8293);
    const double C9954 = -(((C9894 * C17849) + C23416) * cnst4);
    const double C1641 = C10302 + (zAB * C9954);
    const double C8302 =
        (C18036 - (((C9954 * de) + (C8293 * C17849)) * cnst4)) -
        ((C8438 * p) * cnst4);
    const double C417 = ((C8446 + (zAB * C8302)) + C1641) + (zCD * C7044);
    const double C6810 = C8213 + (zAB * C8068);
    const double C9410 = -(((C9346 * C17849) + C23407) * cnst4);
    const double C1398 = C9758 + (zAB * C9410);
    const double C8077 =
        (C18008 - (((C9410 * de) + (C8068 * C17849)) * cnst4)) -
        ((C8213 * p) * cnst4);
    const double C228 = ((C8221 + (zAB * C8077)) + C1398) + (zCD * C6810);
    gz[134] += (cnst3684 * C228) - (cnst3684 * C417);
    const double C1589 = C3026 + (zAB * C2875);
    const double C9863 = -(((C9894 * C17845) + C23413) * cnst4);
    const double C1585 = C10255 + (zAB * C9863);
    const double C2866 =
        (C17773 - (((C9863 * de) + (C2875 * C17845)) * cnst4)) -
        ((C2874 * p) * cnst4);
    const double C357 = ((C3018 + (zAB * C2866)) + C1585) + (xCD * C1589);
    const double C2650 =
        ((C9350 * cnst4) - ((cnst3283 + (C9318 * C17845)) * cnst4)) -
        (C22502 * C17740);
    const double C1346 = C2801 + (zAB * C2650);
    const double C9313 =
        ((C11473 * cnst4) - ((C9346 * C17845) * cnst4)) - ((C9330 * p) * cnst4);
    const double C1342 = C9710 + (zAB * C9313);
    const double cnst4086 =
        ((C17825 - ((cnst3155 + (C9350 * C17845)) * cnst4)) -
         (C22502 * C17741)) *
        cnst4;
    const double cnst4094 = C9330 * de;
    const double C2649 =
        ((3 * C17741) - ((cnst4094 + (C9300 * C17845)) * cnst4)) -
        ((C9334 * p) * cnst4);
    const double C2641 =
        ((cnst4086 - (((C9313 * de) + (C2650 * C17845)) * cnst4)) + C17741) -
        ((C2649 * p) * cnst4);
    const double C168 = ((C2793 + (zAB * C2641)) + C1342) + (xCD * C1346);
    gx[126] += (cnst3684 * C168) - (cnst3684 * C357);
    const double C4102 = C5507 + (zAB * C5359);
    const double C9378 = -(((C9346 * C17846) + C23403) * cnst4);
    const double C1371 = C9742 + (zAB * C9378);
    const double C5368 =
        (C17878 - (((C9378 * de) + (C5359 * C17846)) * cnst4)) -
        ((C5435 * p) * cnst4);
    const double C198 = ((C5515 + (zAB * C5368)) + C1371) + (yCD * C4102);
    const double C5584 =
        ((C12830 * cnst4) - ((cnst3124 + (C12716 * C17846)) * cnst4)) -
        (C22502 * C17918);
    const double C4336 = C5732 + (zAB * C5584);
    const double C9924 = ((C12103 * cnst4) - ((C9894 * C17846) * cnst4)) -
                         ((C10135 * p) * cnst4);
    const double C1614 = C10286 + (zAB * C9924);
    const double cnst4140 =
        ((C17958 - ((cnst2978 + (C12830 * C17846)) * cnst4)) -
         (C22502 * C17906)) *
        cnst4;
    const double cnst4148 = C10135 * de;
    const double C5660 =
        ((3 * C17906) - ((cnst4148 + (C12831 * C17846)) * cnst4)) -
        ((C13022 * p) * cnst4);
    const double C5593 =
        ((cnst4140 - (((C9924 * de) + (C5584 * C17846)) * cnst4)) + C17906) -
        ((C5660 * p) * cnst4);
    const double C387 = ((C5740 + (zAB * C5593)) + C1614) + (yCD * C4336);
    gy[130] += (cnst3684 * C198) - (cnst3684 * C387);
    const double C1310 = C2769 + (yAB * C2695);
    const double C140 = C1310 + (zCD * C1293);
    const double C5652 =
        ((3 * cnst1789) - ((C8318 * C17846) * cnst4)) -
        (((-(((C10183 * C17849) + C17840) * cnst4)) * p) * cnst4);
    const double C4249 = C5652 + (yAB * C5575);
    const double C310 = C4249 + (zCD * C4231);
    const double res30 = (cnst3684 * C140) - (cnst3684 * C310);
    gx[122] += res30;
    gy[119] += res30;
    const double C154 = C1310 + (yCD * C1320);
    const double C305 = C4249 + (yCD * C6913);
    const double res31 = (cnst3684 * C154) - (cnst3684 * C305);
    gz[118] += res31;
    gx[124] += res31;
    const double C149 = C1310 + (xCD * C4050);
    const double C338 = C4249 + (xCD * C4284);
    const double res32 = (cnst3684 * C149) - (cnst3684 * C338);
    gz[120] += res32;
    gy[123] += res32;
    const double C6732 = C8141 + (yAB * C8068);
    const double C1261 = C9573 + (yAB * C9313);
    const double C151 = (C1336 - C1261) + (xCD * C6732);
    const double C8366 = -(((cnst4148 + (C15625 * C17849)) + C18049) * cnst4);
    const double C6966 = C8366 + (yAB * C8293);
    const double C10119 = -(((C10135 * C17845) + C23414) * cnst4);
    const double C1504 = C10119 + (yAB * C9863);
    const double C340 = (C1579 - C1504) + (xCD * C6966);
    gz[123] += (cnst3684 * C151) - (cnst3684 * C340);
    const double C380 = (C1625 - C1585) + (xCD * C4336);
    const double C191 = (C1382 - C1342) + (xCD * C4102);
    gy[129] += (cnst3684 * C191) - (cnst3684 * C380);
    const double C6888 = C8292 + (xAB * C8293);
    const double C1452 = C9909 + (xAB * C9924);
    const double C284 = (C4222 - C1452) + (yCD * C6888);
    const double C8067 = -(((cnst4094 + (C14960 * C17849)) + C18015) * cnst4);
    const double C6654 = C8067 + (xAB * C8068);
    const double C9362 = -(((C9330 * C17846) + C23402) * cnst4);
    const double C1209 = C9362 + (xAB * C9378);
    const double C95 = (C3988 - C1209) + (yCD * C6654);
    gz[115] += (cnst3684 * C95) - (cnst3684 * C284);
    const double C2954 = -(((cnst4148 + (C9988 * C17845)) + C17778) * cnst4);
    const double C1508 = C2954 + (yAB * C2875);
    const double C14608 = (3 * cnst2527) - (((C10135 * C17742) * cnst2) +
                                            ((C18363 * C23967) * cnst184));
    const double C10150 =
        ((3 * C23432) - ((C10135 * C17846) * cnst4)) - ((C14608 * p) * cnst4);
    const double C1533 = C10150 + (yAB * C9924);
    const double C301 = (C4230 - C1533) + (yCD * C1508);
    const double C1265 = C2729 + (yAB * C2650);
    const double C1290 = C9605 + (yAB * C9378);
    const double C112 = (C3996 - C1290) + (yCD * C1265);
    gx[118] += (cnst3684 * C112) - (cnst3684 * C301);
    const double C4180 = C5583 + (xAB * C5584);
    const double C1423 = C9846 + (xAB * C9863);
    const double C254 = (C1463 - C1423) + (xCD * C4180);
    const double C5358 = -(((cnst4094 + (C12166 * C17846)) + C17879) * cnst4);
    const double C3946 = C5358 + (xAB * C5359);
    const double C11458 =
        ((3 * (C9346 - cnst1347)) * cnst72) -
        (((C9330 * C17738) * cnst2) + ((C18179 * C23965) * cnst184));
    const double C9295 =
        ((3 * C23429) - ((C9330 * C17845) * cnst4)) - ((C11458 * p) * cnst4);
    const double C1180 = C9295 + (xAB * C9313);
    const double C65 = (C1220 - C1180) + (xCD * C3946);
    gy[111] += (cnst3684 * C65) - (cnst3684 * C254);
    const double C4171 = C5574 + (xAB * C5575);
    const double C247 = C4171 + (zCD * C4153);
    const double C2694 =
        ((3 * cnst2060) - ((C8040 * C17845) * cnst4)) -
        (((-(((C12198 * C17849) + C17961) * cnst4)) * p) * cnst4);
    const double C1229 = C2694 + (xAB * C2695);
    const double C77 = C1229 + (zCD * C1212);
    const double res33 = (cnst3684 * C77) - (cnst3684 * C247);
    gy[110] += res33;
    gx[113] += res33;
    const double C275 = C4171 + (xCD * C4206);
    const double C67 = C1229 + (xCD * C6628);
    const double res34 = (cnst3684 * C67) - (cnst3684 * C275);
    gz[111] += res34;
    gy[114] += res34;
    const double C280 = C4171 + (yCD * C1482);
    const double C91 = C1229 + (yCD * C1239);
    const double res35 = (cnst3684 * C91) - (cnst3684 * C280);
    gz[109] += res35;
    gx[115] += res35;
    const double C364 = (C4308 - C1614) + (yCD * C1589);
    const double C175 = (C4074 - C1371) + (yCD * C1346);
    gx[127] += (cnst3684 * C175) - (cnst3684 * C364);
    const double C1427 = C2874 + (xAB * C2875);
    const double C1436 = C2883 + (xAB * (C5548 - C9924));
    const double C238 = C1436 + (yCD * C1427);
    const double C1184 = C2649 + (xAB * C2650);
    const double C14264 = (4 * C22707) - (((C12198 * C17738) * cnst2) +
                                          ((C20086 * C22552) * cnst39));
    const double cnst4318 = (((4 * C17877) - ((C12198 * C17845) * cnst4)) -
                             ((C14264 * p) * cnst4)) *
                            p;
    const double C5322 =
        (((3 * cnst2603) - ((C2676 * C17845) * cnst4)) + C17877) -
        (cnst4318 * cnst4);
    const double C3918 = C5322 + (xAB * C5323);
    const double C49 = (C3918 - C1209) + (yCD * C1184);
    gx[109] += (cnst3684 * C49) - (cnst3684 * C238);
    const double C205 = (C6792 - C1398) + (zCD * C4102);
    const double C394 = (C7026 - C1641) + (zCD * C4336);
    gy[131] += (cnst3684 * C205) - (cnst3684 * C394);
    const double C158 = (C4066 - C1290) + (yCD * C6732);
    const double C347 = (C4300 - C1533) + (yCD * C6966);
    gz[124] += (cnst3684 * C158) - (cnst3684 * C347);
    const double C4258 = C5660 + (yAB * C5584);
    const double C10165 = -(((C10135 * C17849) + C23417) * cnst4);
    const double C1560 = C10165 + (yAB * C9954);
    const double C331 = (C6948 - C1560) + (zCD * C4258);
    const double C4024 = C5435 + (yAB * C5359);
    const double C1317 = C9620 + (yAB * C9410);
    const double C142 = (C6714 - C1317) + (zCD * C4024);
    gy[122] += (cnst3684 * C142) - (cnst3684 * C331);
    const double C1479 = C9939 + (xAB * C9954);
    const double C268 = (C6870 - C1479) + (zCD * C4180);
    const double C9394 = -(((C9330 * C17849) + C23406) * cnst4);
    const double C1236 = C9394 + (xAB * C9410);
    const double C79 = (C6636 - C1236) + (zCD * C3946);
    gy[113] += (cnst3684 * C79) - (cnst3684 * C268);
    const double C308 = (C6912 - C1560) + (zCD * C1508);
    const double C119 = (C6678 - C1317) + (zCD * C1265);
    gx[119] += (cnst3684 * C119) - (cnst3684 * C308);
    const double C371 = (C6990 - C1641) + (zCD * C1589);
    const double C182 = (C6756 - C1398) + (zCD * C1346);
    gx[128] += (cnst3684 * C182) - (cnst3684 * C371);
    const double C277 = (C1498 - C1423) + (xCD * C6888);
    const double C88 = (C1255 - C1180) + (xCD * C6654);
    gz[114] += (cnst3684 * C88) - (cnst3684 * C277);
    const double C245 = (C6834 - C1479) + (zCD * C1427);
    const double C56 = (C6600 - C1236) + (zCD * C1184);
    gx[110] += (cnst3684 * C56) - (cnst3684 * C245);
    const double C403 = (C1660 - C1585) + (xCD * C7044);
    const double C214 = (C1417 - C1342) + (xCD * C6810);
    gz[132] += (cnst3684 * C214) - (cnst3684 * C403);
    const double C317 = (C1544 - C1504) + (xCD * C4258);
    const double C128 = (C1301 - C1261) + (xCD * C4024);
    gy[120] += (cnst3684 * C128) - (cnst3684 * C317);
    const double C44 = C3918 + (xCD * C1212);
    const double cnst4374 = cnst3684 * C44;
    const double C233 = (C1452 + C1436) + (xCD * C4153);
    const double cnst4376 = cnst3684 * C233;
    gy[108] += cnst4374 - cnst4376;
    gx[111] += cnst4374 - cnst4376;
    const double C105 = ((C2721 + (yAB * C2641)) + C1261) + (xCD * C1265);
    const double cnst4393 =
        (((C17785 - ((cnst3549 + (C9972 * C17845)) * cnst4)) - C17866) * p) *
        cnst4;
    const double C1507 =
        ((C17785 - (((C10119 * de) + (C2954 * C17845)) * cnst4)) - cnst4393) +
        (yAB * C2866);
    const double C294 = (C1507 + C1504) + (xCD * C1508);
    gx[117] += (cnst3684 * C105) - (cnst3684 * C294);
    const double C221 = (C4144 - C1371) + (yCD * C6810);
    const double C410 = (C4378 - C1614) + (yCD * C7044);
    gz[133] += (cnst3684 * C221) - (cnst3684 * C410);
    const double C7174 = C8567 + (yAB * C8491);
    const double C8639 =
        ((3 * C17928) - ((C13449 * C17849) * cnst4)) - ((C13725 * p) * cnst4);
    const double C5845 =
        (((C16833 * cnst4) - ((C8491 * C17849) * cnst4)) + C17928) -
        ((C8639 * p) * cnst4);
    const double C4534 = C5917 + (yAB * C5845);
    const double C541 = C4534 + (zCD * C7174);
    const double cnst4419 = (-(0.5 * C163)) - (0.5 * C352);
    gy[71] += cnst4419 + C541;
    gz[68] += C541 + cnst4419;
    const double C7252 = C8639 + (zAB * C8491);
    const double C18058 = C16039 * cnst1;
    const double C8500 = (C18058 - ((C8491 * C17846) * cnst4)) - cnst862;
    const double C18073 = C16243 * cnst1;
    const double C7260 =
        ((C18073 - ((C8639 * C17846) * cnst4)) - cnst2054) + (zAB * C8500);
    const double C578 = C7260 + (yCD * C7252);
    const double cnst4432 = (-(0.5 * C200)) - (0.5 * C389);
    gz[76] += cnst4432 + C578;
    gy[79] += C578 + cnst4432;
    const double C261 = ((C5592 + (xAB * C5593)) + C1452) + (yCD * C4180);
    const double cnst4453 = ((C22648 - ((C19656 * C17742) * cnst2)) -
                             ((C20592 * C22556) * cnst39)) *
                            C22556;
    const double cnst4460 =
        (-(((C18179 * C17742) * cnst2) + ((C19135 * C23967) * cnst184))) *
        C22497;
    const double cnst4465 =
        ((cnst4460 * cnst179) - ((C12288 * C17742) * cnst2)) -
        (cnst4453 * cnst39);
    const double C12318 = (C17877 - ((cnst3474 + (C12288 * C17846)) * cnst4)) -
                          (((cnst4465 + C22707) * p) * cnst4);
    const double C5367 =
        (C17877 - (((C9362 * de) + (C5358 * C17846)) * cnst4)) -
        ((C12318 * p) * cnst4);
    const double C72 = ((C5367 + (xAB * C5368)) + C1209) + (yCD * C3946);
    gy[112] += (cnst3684 * C72) - (cnst3684 * C261);
    const double C165 = ((C8149 + (yAB * C8077)) + C1317) + (zCD * C6732);
    const double C17436 = ((C22640 - ((C15861 * C17750) * cnst2)) -
                           ((C21688 * C22557) * cnst39)) +
                          C22717;
    const double C15876 = (C18048 - ((cnst3597 + (C15861 * C17849)) * cnst4)) -
                          ((C17436 * p) * cnst4);
    const double C8374 =
        (C18048 - (((C10165 * de) + (C8366 * C17849)) * cnst4)) -
        ((C15876 * p) * cnst4);
    const double C354 = ((C8374 + (yAB * C8302)) + C1560) + (zCD * C6966);
    gz[125] += (cnst3684 * C165) - (cnst3684 * C354);
    const double C7147 = C8543 + (yAB * C8464);
    const double C8615 =
        ((3 * C17795) - ((C10622 * C17849) * cnst4)) - ((C10906 * p) * cnst4);
    const double C3163 =
        (((C16804 * cnst4) - ((C8464 * C17849) * cnst4)) + C17795) -
        ((C8615 * p) * cnst4);
    const double C1822 = C3235 + (yAB * C3163);
    const double C539 = C1822 + (zCD * C7147);
    const double cnst4510 = (-(0.5 * C161)) - (0.5 * C350);
    gx[71] += cnst4510 + C539;
    gz[65] += C539 + cnst4510;
    const double C291 = ((C8301 + (xAB * C8302)) + C1479) + (zCD * C6888);
    const double C17175 = ((C22664 - ((C15170 * C17750) * cnst2)) -
                           ((C21590 * C22557) * cnst39)) +
                          C22716;
    const double C15200 = (C18007 - ((cnst3526 + (C15170 * C17849)) * cnst4)) -
                          ((C17175 * p) * cnst4);
    const double C8076 =
        (C18007 - (((C9394 * de) + (C8067 * C17849)) * cnst4)) -
        ((C15200 * p) * cnst4);
    const double C102 = ((C8076 + (xAB * C8077)) + C1236) + (zCD * C6654);
    gz[116] += (cnst3684 * C102) - (cnst3684 * C291);
    const double C231 = ((C2865 + (xAB * C2866)) + C1423) + (xCD * C1427);
    const double cnst4547 =
        (((3 * C2650) * cnst1) - (((C9295 * de) + (C2649 * C17845)) * cnst4)) +
        C17740;
    const double C11462 =
        ((C22633 - ((C9334 * C17738) * cnst2)) - ((C18625 * C22552) * cnst39)) +
        (4 * C22688);
    const double C9301 =
        ((4 * C17740) - (((C11458 * de) + (C9334 * C17845)) * cnst4)) -
        ((C11462 * p) * cnst4);
    const double C40 =
        (((cnst4547 - ((C9301 * p) * cnst4)) + (xAB * C2641)) + C1180) +
        (xCD * C1184);
    gx[108] += (cnst3684 * C40) - (cnst3684 * C231);
    const double cnst4568 = C10814 * de;
    const double C5957 = -(((cnst4568 + (C13449 * C17846)) + C17941) * cnst4);
    const double C4570 = C5957 + (zAB * C5809);
    const double C10470 = -(((C10439 * C17846) + C23422) * cnst4);
    const double C10829 = -(((C10814 * C17846) + C23424) * cnst4);
    const double C1857 = C10829 + (zAB * C10470);
    const double C5818 =
        (C17928 - (((C10470 * de) + (C5809 * C17846)) * cnst4)) -
        ((C5885 * p) * cnst4);
    const double cnst4599 =
        (((C17943 - ((cnst3657 + (C13594 * C17846)) * cnst4)) - C18002) * p) *
        cnst4;
    const double C4578 =
        ((C17943 - (((C10829 * de) + (C5957 * C17846)) * cnst4)) - cnst4599) +
        (zAB * C5818);
    gy[76] +=
        ((-(0.5 * C198)) - (0.5 * C387)) + ((C4578 + C1857) + (yCD * C4570));
    const double C135 = ((C5443 + (yAB * C5368)) + C1290) + (yCD * C4024);
    const double cnst4618 =
        (((3 * C5584) * cnst1) - (((C10150 * de) + (C5660 * C17846)) * cnst4)) +
        C17918;
    const double C14613 = ((C22639 - ((C13022 * C17742) * cnst2)) -
                           ((C20233 * C22556) * cnst39)) +
                          (4 * C22708);
    const double C13037 =
        ((4 * C17918) - (((C14608 * de) + (C13022 * C17846)) * cnst4)) -
        ((C14613 * p) * cnst4);
    const double C324 =
        (((cnst4618 - ((C13037 * p) * cnst4)) + (yAB * C5593)) + C1533) +
        (yCD * C4258);
    gy[121] += (cnst3684 * C135) - (cnst3684 * C324);
    const double C14888 = (4 * C22709) - (((C13725 * C17750) * cnst2) +
                                          ((C20341 * C22557) * cnst39));
    const double cnst4657 = (((4 * C17943) - ((C13725 * C17849) * cnst4)) -
                             ((C14888 * p) * cnst4)) *
                            p;
    const double C5989 =
        (((3 * C18060) - ((C8639 * C17849) * cnst4)) + C17943) -
        (cnst4657 * cnst4);
    const double C4612 = C5989 + (zAB * C5845);
    const double C604 = C4612 + (zCD * C7252);
    const double cnst4662 = (-(0.5 * C226)) - (0.5 * C415);
    gy[80] += cnst4662 + C604;
    gz[77] += C604 + cnst4662;
    const double C5933 = -(((C10622 * C17846) + C17808) * cnst4);
    const double C4543 = C5933 + (zAB * C5782);
    const double C3136 =
        (C17795 - ((C5782 * C17846) * cnst4)) - ((C5861 * p) * cnst4);
    const double C3283 =
        (C17810 - ((C5933 * C17846) * cnst4)) -
        ((((C17810 - ((C10771 * C17846) * cnst4)) - C17872) * p) * cnst4);
    const double C1868 = C3283 + (zAB * C3136);
    const double C574 = C1868 + (yCD * C4543);
    const double cnst4685 = (-(0.5 * C196)) - (0.5 * C385);
    gx[76] += cnst4685 + C574;
    gy[73] += C574 + cnst4685;
    const double C7096 = C8490 + (xAB * C8491);
    const double C4456 = C5844 + (xAB * C5845);
    const double C478 = C4456 + (zCD * C7096);
    const double cnst4692 = (-(0.5 * C100)) - (0.5 * C289);
    gy[62] += cnst4692 + C478;
    gz[59] += C478 + cnst4692;
    const double C8473 = -(((C8464 * C17846) + C17804) * cnst4);
    const double C7234 = (zAB * C8473) - (((C8615 * C17846) + C17809) * cnst4);
    const double res36 =
        ((-(0.5 * C203)) - (0.5 * C373)) + (C7234 + (zCD * C4543));
    gy[74] += res36;
    gx[77] += res36;
    const double res37 =
        ((-(0.5 * C193)) - (0.5 * C401)) + (C7234 + (xCD * C7252));
    gy[78] += res37;
    gz[75] += res37;
    const double C7225 = C8615 + (zAB * C8464);
    const double res38 =
        ((-(0.5 * C217)) - (0.5 * C368)) + (C7234 + (yCD * C7225));
    gz[73] += res38;
    gx[79] += res38;
    const double C4465 = C5861 + (yAB * C5782);
    const double C5773 =
        (C17928 - ((C5782 * C17845) * cnst4)) - ((C3126 * p) * cnst4);
    const double C4464 = C5853 + (yAB * C5773);
    const double C485 = C4464 + (xCD * C4465);
    const double cnst4727 = (-(0.5 * C107)) - (0.5 * C296);
    gy[63] += cnst4727 + C485;
    gx[66] += C485 + cnst4727;
    const double C1698 = C3126 + (xAB * C5782);
    const double C1706 = C3135 + (xAB * C3136);
    const double C448 = C1706 + (yCD * C1698);
    const double cnst4734 = (-(0.5 * C70)) - (0.5 * C259);
    gx[58] += cnst4734 + C448;
    gy[55] += C448 + cnst4734;
    const double C5925 =
        (C17943 - ((C5933 * C17845) * cnst4)) -
        ((((C17943 - ((C13433 * C17845) * cnst4)) - C17999) * p) * cnst4);
    const double C4542 = C5925 + (zAB * C5773);
    const double C548 = C4542 + (xCD * C4543);
    const double cnst4748 = (-(0.5 * C170)) - (0.5 * C359);
    gy[72] += cnst4748 + C548;
    gx[75] += C548 + cnst4748;
    const double C10500 = ((C12133 * cnst4) - ((C10439 * C17849) * cnst4)) -
                          ((C10814 * p) * cnst4);
    const double C1803 = C10710 + (yAB * C10500);
    const double C4509 = C5901 + (yAB * (C8500 - C10500));
    const double C515 = (C1803 + C4509) + (yCD * C7174);
    const double cnst4761 = (-(0.5 * C137)) - (0.5 * C326);
    gz[67] += cnst4761 + C515;
    gy[70] += C515 + cnst4761;
    const double C7104 = C8499 + (xAB * C8500);
    const double C452 = C7104 + (yCD * C7096);
    const double cnst4767 = (-(0.5 * C74)) - (0.5 * C263);
    gz[58] += cnst4767 + C452;
    gy[61] += C452 + cnst4767;
    const double C7156 = C8551 + (yAB * C8473);
    const double res39 =
        ((-(0.5 * C154)) - (0.5 * C305)) + (C7156 + (yCD * C7147));
    gz[64] += res39;
    gx[70] += res39;
    const double res40 =
        ((-(0.5 * C149)) - (0.5 * C338)) + (C7156 + (xCD * C7174));
    gz[66] += res40;
    gy[69] += res40;
    const double res41 =
        ((-(0.5 * C140)) - (0.5 * C310)) + (C7156 + (zCD * C4465));
    gx[68] += res41;
    gy[65] += res41;
    const double C8455 = (C18058 - ((C8464 * C17845) * cnst4)) - cnst1674;
    const double C7146 = C8535 + (yAB * C8455);
    const double C487 = C7146 + (xCD * C7147);
    const double cnst4792 = (-(0.5 * C109)) - (0.5 * C298);
    gz[63] += cnst4792 + C487;
    gx[69] += C487 + cnst4792;
    const double C7224 =
        ((C18073 - ((C8615 * C17845) * cnst4)) - cnst1716) + (zAB * C8455);
    const double C550 = C7224 + (xCD * C7225);
    const double cnst4801 = (-(0.5 * C172)) - (0.5 * C361);
    gz[72] += cnst4801 + C550;
    gx[78] += C550 + cnst4801;
    const double C7069 = C8463 + (xAB * C8464);
    const double C1741 = C3162 + (xAB * C3163);
    const double C476 = C1741 + (zCD * C7069);
    const double cnst4808 = (-(0.5 * C98)) - (0.5 * C287);
    gx[62] += cnst4808 + C476;
    gz[56] += C476 + cnst4808;
    const double C1722 = C10485 + (xAB * C10500);
    const double C1688 = C3117 + (xAB * (C8455 - C10500));
    const double C424 = (C1722 + C1688) + (xCD * C7069);
    const double cnst4815 = (-(0.5 * C46)) - (0.5 * C235);
    gz[54] += cnst4815 + C424;
    gx[60] += C424 + cnst4815;
    const double C12091 = (4 * C22690) - (((C10906 * C17750) * cnst2) +
                                          ((C18884 * C22557) * cnst39));
    const double cnst4835 = (((4 * C17810) - ((C10906 * C17849) * cnst4)) -
                             ((C12091 * p) * cnst4)) *
                            p;
    const double C3307 =
        (((3 * cnst1808) - ((C8615 * C17849) * cnst4)) + C17810) -
        (cnst4835 * cnst4);
    const double C1903 = C3307 + (zAB * C3163);
    const double C602 = C1903 + (zCD * C7225);
    const double cnst4840 = (-(0.5 * C224)) - (0.5 * C413);
    gx[80] += cnst4840 + C602;
    gz[74] += C602 + cnst4840;
    const double C1787 = C3211 + (yAB * C3136);
    const double C511 = C1787 + (yCD * C4465);
    const double cnst4846 = (-(0.5 * C133)) - (0.5 * C322);
    gx[67] += cnst4846 + C511;
    gy[64] += C511 + cnst4846;
    const double C4386 = C5772 + (xAB * C5773);
    const double C422 = C4386 + (xCD * C1698);
    const double cnst4852 = (-(0.5 * C44)) - (0.5 * C233);
    gy[54] += cnst4852 + C422;
    gx[57] += C422 + cnst4852;
    const double C8518 =
        ((C16242 * cnst4) - ((cnst3097 + (C16039 * C17849)) * cnst4)) -
        (C22502 * C18073);
    const double C7200 = C8591 + (yAB * C8518);
    const double C1776 = C10695 + (yAB * C10470);
    gz[70] +=
        ((-(0.5 * C158)) - (0.5 * C347)) + ((C4534 - C1776) + (yCD * C7200));
    const double C17673 = (3 * C23988) - (((C10814 * C17750) * cnst2) +
                                          ((C18539 * C23968) * cnst184));
    const double C10845 =
        ((3 * C23434) - ((C10814 * C17849) * cnst4)) - ((C17673 * p) * cnst4);
    const double C1884 = C10845 + (zAB * C10500);
    gy[77] +=
        ((-(0.5 * C205)) - (0.5 * C394)) + ((C7260 - C1884) + (zCD * C4570));
    const double cnst4890 =
        ((C18088 - ((cnst3070 + (C16242 * C17849)) * cnst4)) -
         (C22502 * C18058)) *
        cnst4;
    const double C8663 =
        ((3 * C18058) - ((cnst4568 + (C16243 * C17849)) * cnst4)) -
        ((C16519 * p) * cnst4);
    const double C8527 =
        ((cnst4890 - (((C10500 * de) + (C8518 * C17849)) * cnst4)) + C18058) -
        ((C8663 * p) * cnst4);
    gz[71] += ((-(0.5 * C165)) - (0.5 * C354)) +
              (((C8599 + (yAB * C8527)) + C1803) + (zCD * C7200));
    const double C10408 = -(((C10439 * C17845) + C23420) * cnst4);
    const double C1747 = C10664 + (yAB * C10408);
    gz[69] +=
        ((-(0.5 * C151)) - (0.5 * C340)) + ((C1822 - C1747) + (xCD * C7200));
    const double C7278 = C8663 + (zAB * C8518);
    const double cnst4931 =
        (((3 * C8518) * cnst1) - (((C10845 * de) + (C8663 * C17849)) * cnst4)) +
        C18073;
    const double C17679 = ((C22642 - ((C16519 * C17750) * cnst2)) -
                           ((C21782 * C22557) * cnst39)) +
                          (4 * C22718);
    const double C16534 =
        ((4 * C18073) - (((C17673 * de) + (C16519 * C17849)) * cnst4)) -
        ((C17679 * p) * cnst4);
    const double C606 =
        (((cnst4931 - ((C16534 * p) * cnst4)) + (zAB * C8527)) + C1884) +
        (zCD * C7278);
    gz[80] += ((-(0.5 * C228)) - (0.5 * C417)) + C606;
    const double C1751 = C3179 + (yAB * C3100);
    const double C3091 =
        (C17795 - (((C10408 * de) + (C3100 * C17845)) * cnst4)) -
        ((C3099 * p) * cnst4);
    gx[63] += ((-(0.5 * C105)) - (0.5 * C294)) +
              (((C3171 + (yAB * C3091)) + C1747) + (xCD * C1751));
    const double C3251 = -(((cnst4568 + (C10622 * C17845)) + C17805) * cnst4);
    const double C1832 = C3251 + (zAB * C3100);
    const double C10798 = -(((C10814 * C17845) + C23423) * cnst4);
    const double C1828 = C10798 + (zAB * C10408);
    const double cnst4990 =
        (((C17810 - ((cnst3620 + (C10606 * C17845)) * cnst4)) - C17869) * p) *
        cnst4;
    const double C1831 =
        ((C17810 - (((C10798 * de) + (C3251 * C17845)) * cnst4)) - cnst4990) +
        (zAB * C3091);
    gx[72] +=
        ((-(0.5 * C168)) - (0.5 * C357)) + ((C1831 + C1828) + (xCD * C1832));
    const double C4492 = C5885 + (yAB * C5809);
    gy[67] += ((-(0.5 * C135)) - (0.5 * C324)) +
              (((C5893 + (yAB * C5818)) + C1776) + (yCD * C4492));
    gz[79] +=
        ((-(0.5 * C221)) - (0.5 * C410)) + ((C4612 - C1857) + (yCD * C7278));
    gy[75] +=
        ((-(0.5 * C191)) - (0.5 * C380)) + ((C1868 - C1828) + (xCD * C4570));
    const double C7122 = C8517 + (xAB * C8518);
    const double C1695 = C10454 + (xAB * C10470);
    gz[61] +=
        ((-(0.5 * C95)) - (0.5 * C284)) + ((C4456 - C1695) + (yCD * C7122));
    gx[64] +=
        ((-(0.5 * C112)) - (0.5 * C301)) + ((C4464 - C1776) + (yCD * C1751));
    const double C4414 = C5808 + (xAB * C5809);
    const double C1666 = C10391 + (xAB * C10408);
    gy[57] +=
        ((-(0.5 * C65)) - (0.5 * C254)) + ((C1706 - C1666) + (xCD * C4414));
    const double C7078 = C8472 + (xAB * C8473);
    const double res42 =
        ((-(0.5 * C77)) - (0.5 * C247)) + (C7078 + (zCD * C1698));
    gy[56] += res42;
    gx[59] += res42;
    const double res43 =
        ((-(0.5 * C67)) - (0.5 * C275)) + (C7078 + (xCD * C7096));
    gy[60] += res43;
    gz[57] += res43;
    const double res44 =
        ((-(0.5 * C91)) - (0.5 * C280)) + (C7078 + (yCD * C7069));
    gz[55] += res44;
    gx[61] += res44;
    gx[73] +=
        ((-(0.5 * C175)) - (0.5 * C364)) + ((C4542 - C1857) + (yCD * C1832));
    const double C1670 = C3099 + (xAB * C3100);
    gx[55] +=
        ((-(0.5 * C49)) - (0.5 * C238)) + ((C4386 - C1695) + (yCD * C1670));
    gy[68] += ((-(0.5 * C142)) - (0.5 * C331)) + (C4509 + (zCD * C4492));
    gy[59] +=
        ((-(0.5 * C79)) - (0.5 * C268)) + ((C7104 - C1722) + (zCD * C4414));
    gx[65] +=
        ((-(0.5 * C119)) - (0.5 * C308)) + ((C7146 - C1803) + (zCD * C1751));
    gx[74] +=
        ((-(0.5 * C182)) - (0.5 * C371)) + ((C7224 - C1884) + (zCD * C1832));
    gz[60] +=
        ((-(0.5 * C88)) - (0.5 * C277)) + ((C1741 - C1666) + (xCD * C7122));
    gx[56] += ((-(0.5 * C56)) - (0.5 * C245)) + (C1688 + (zCD * C1670));
    gz[78] +=
        ((-(0.5 * C214)) - (0.5 * C403)) + ((C1903 - C1828) + (xCD * C7278));
    gy[66] +=
        ((-(0.5 * C128)) - (0.5 * C317)) + ((C1787 - C1747) + (xCD * C4492));
    gy[58] += ((-(0.5 * C72)) - (0.5 * C261)) +
              (((C5817 + (xAB * C5818)) + C1695) + (yCD * C4414));
    gz[62] += ((-(0.5 * C102)) - (0.5 * C291)) +
              (((C8526 + (xAB * C8527)) + C1722) + (zCD * C7122));
    gx[54] += ((-(0.5 * C40)) - (0.5 * C231)) +
              (((C3090 + (xAB * C3091)) + C1666) + (xCD * C1670));
}
