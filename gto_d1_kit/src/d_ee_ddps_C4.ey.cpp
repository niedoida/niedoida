/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2120_3(const double ae,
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
    const double zAB = zA - zB;
    const double q = ce + de;
    const double cnst0 = 1 / (2 * q);
    const double p = ae + be;
    const double C12369 = p * q;
    const double C12370 = p + q;
    const double cnst1 = 1 / (C12369 * (std::sqrt(C12370)));
    const double C16735 = std::pow(Pi, 2.5);
    const double C16788 = 4 * C16735;
    const double cnst2 = 1 / q;
    const double zCD = zC - zD;
    const double C16733 = bs[0];
    const double C16734 = ce * de;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C16734 * cnst2) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double cnst10 = 1 / p;
    const double xAB = xA - xB;
    const double yAB = yA - yB;
    const double cnst16 =
        -(((ae * be) * cnst10) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst16);
    const double C16853 = kcd * (kab * C16734);
    const double C16908 = C16733 * C16853;
    const double cnst19 = 1 / (q * C12370);
    const double C16728 =
        (((ae * zA) + (be * zB)) * cnst10) - (((ce * zC) + (de * zD)) * cnst2);
    const double C16730 = bs[1];
    const double C16719 = C12369 * ce;
    const double C16852 = kcd * (kab * C16719);
    const double C16907 = C16730 * C16852;
    const double C10634 =
        ((((C16728 * C16907) * cnst19) - ((zCD * C16908) * cnst2)) * C16788) *
        cnst1;
    const double C12285 = C10634 * cnst0;
    const double C11964 = be * yAB;
    const double C12068 = C11964 + (de * yCD);
    const double C16726 =
        (((ae * yA) + (be * yB)) * cnst10) - (((ce * yC) + (de * yD)) * cnst2);
    const double cnst38 = 1 / (C12370 * p);
    const double C16915 = C16730 * C16853;
    const double C16742 = bs[2];
    const double C16914 = C16742 * C16852;
    const double C15308 =
        ((((C16728 * C16914) * cnst19) - ((zCD * C16915) * cnst2)) * C16788) *
        cnst1;
    const double C16831 = (C15308 * C12369) * cnst38;
    const double C10855 = -(((C10634 * C11964) * cnst10) + (C16726 * C16831));
    const double cnst47 = C10855 * cnst2;
    const double C16724 = 2 * p;
    const double cnst50 = 1 / C16724;
    const double C16936 = (C10634 - C16831) * cnst50;
    const double C16918 = C16742 * C16853;
    const double C16745 = bs[3];
    const double C16917 = C16745 * C16852;
    const double C16044 =
        ((((C16728 * C16917) * cnst19) - ((zCD * C16918) * cnst2)) * C16788) *
        cnst1;
    const double C16837 = (C16044 * C12369) * cnst38;
    const double C15362 = -(((C15308 * C11964) * cnst10) + (C16726 * C16837));
    const double cnst64 = (C15362 * C12369) * cnst38;
    const double C9527 =
        C16936 - (((C10855 * C11964) * cnst10) + (C16726 * cnst64));
    const double C12249 = C9527 * cnst0;
    const double C6836 = (C12285 - (C12068 * cnst47)) - (C16724 * C12249);
    const double C12147 = C6836 * cnst0;
    const double C11960 = be * xAB;
    const double C12067 = C11960 + (de * xCD);
    const double C16722 =
        (((ae * xA) + (be * xB)) * cnst10) - (((ce * xC) + (de * xD)) * cnst2);
    const double C10590 = -(((C10634 * C11960) * cnst10) + (C16722 * C16831));
    const double C12304 = C10590 * cnst0;
    const double C10243 = -(((C10855 * C11960) * cnst10) + (C16722 * cnst64));
    const double C12301 = C10243 * cnst2;
    const double C16941 = (C15308 - C16837) * cnst50;
    const double C16921 = C16745 * C16853;
    const double C16747 = bs[4];
    const double C16920 = C16747 * C16852;
    const double C16422 =
        ((((C16728 * C16920) * cnst19) - ((zCD * C16921) * cnst2)) * C16788) *
        cnst1;
    const double C16840 = (C16422 * C12369) * cnst38;
    const double C16079 = -(((C16044 * C11964) * cnst10) + (C16726 * C16840));
    const double cnst99 = (C16079 * C12369) * cnst38;
    const double C15348 =
        C16941 - (((C15362 * C11964) * cnst10) + (C16726 * cnst99));
    const double C16833 = (C15348 * C12369) * cnst38;
    const double C9511 = -(((C9527 * C11960) * cnst10) + (C16722 * C16833));
    const double cnst104 = C9511 * cnst2;
    const double C6543 = (C12304 - (C12068 * C12301)) - (p * cnst104);
    const double C12111 = C6543 * cnst2;
    const double C15293 = -(((C15308 * C11960) * cnst10) + (C16722 * C16837));
    const double cnst115 = (C15293 * C12369) * cnst38;
    const double C9153 =
        C16936 - (((C10590 * C11960) * cnst10) + (C16722 * cnst115));
    const double C12230 = C9153 * cnst0;
    const double C16058 = -(((C16044 * C11960) * cnst10) + (C16722 * C16840));
    const double cnst127 = (C16058 * C12369) * cnst38;
    const double C15294 =
        C16941 - (((C15293 * C11960) * cnst10) + (C16722 * cnst127));
    const double cnst131 = (C15294 * C12369) * cnst38;
    const double C9324 = -(((C9153 * C11964) * cnst10) + (C16726 * cnst131));
    const double cnst134 = C9324 * cnst2;
    const double cnst137 = (C9527 - C16833) * cnst50;
    const double C16774 = C16722 * C12369;
    const double C16943 = (C16044 - C16840) * cnst50;
    const double C16924 = C16747 * C16853;
    const double C16749 = bs[5];
    const double C16923 = C16749 * C16852;
    const double C16593 =
        ((((C16728 * C16923) * cnst19) - ((zCD * C16924) * cnst2)) * C16788) *
        cnst1;
    const double C16841 = (C16593 * C12369) * cnst38;
    const double C16490 = -(((C16422 * C11964) * cnst10) + (C16726 * C16841));
    const double cnst153 = (C16490 * C12369) * cnst38;
    const double C16187 =
        C16943 - (((C16079 * C11964) * cnst10) + (C16726 * cnst153));
    const double C16839 = (C16187 * C12369) * cnst38;
    const double cnst159 =
        ((-(((C15348 * C11960) * cnst10) + (C16722 * C16839))) * C16774) *
        cnst38;
    const double C10693 = cnst137 - (((C9511 * C11960) * cnst10) + cnst159);
    const double C12344 = (C10693 * p) * cnst2;
    const double C6465 = (C12230 - (C12068 * cnst134)) - C12344;
    const double cnst163 = (C6465 * p) * cnst2;
    const double C2138 = (C12147 - (C12067 * C12111)) - cnst163;
    const double C12390 =
        ((((C16722 * C16914) * cnst19) - ((xCD * C16915) * cnst2)) * C16788) *
        cnst1;
    const double C16775 = (C12390 * C12369) * cnst38;
    const double cnst172 = 1 / (C12370 * C12369);
    const double cnst173 = 2 * ((C16735 * kab) * kcd);
    const double C12593 = (cnst173 * C16730) * cnst1;
    const double C16848 = (C12593 * C16719) * cnst172;
    const double C4929 =
        ((((C16722 * C16907) * cnst19) - ((xCD * C16908) * cnst2)) * C16788) *
        cnst1;
    const double C4882 =
        (C16848 - ((C4929 * C11960) * cnst10)) - (C16722 * C16775);
    const double C12041 = C4882 * cnst0;
    const double C11968 = be * zAB;
    const double C12071 = C11968 + (de * zCD);
    const double C13148 =
        ((((C16722 * C16917) * cnst19) - ((xCD * C16918) * cnst2)) * C16788) *
        cnst1;
    const double C16801 = (C13148 * C12369) * cnst38;
    const double C12500 = -(((C12390 * C11968) * cnst10) + (C16728 * C16801));
    const double cnst195 = (C12500 * C12369) * cnst38;
    const double cnst199 = 1 / C12370;
    const double C13159 = (cnst173 * C16742) * cnst1;
    const double C17922 = (C13159 * q) * cnst199;
    const double C12566 = -(((C12593 * C11968) * cnst10) + (C16728 * C17922));
    const double C16847 = (C12566 * C16719) * cnst172;
    const double C5270 = -(((C4929 * C11968) * cnst10) + (C16728 * C16775));
    const double C4705 =
        (C16847 - ((C5270 * C11960) * cnst10)) - (C16722 * cnst195);
    const double C12046 = C4705 * cnst2;
    const double C16913 = (C12390 - C16801) * cnst50;
    const double C13528 =
        ((((C16722 * C16920) * cnst19) - ((xCD * C16921) * cnst2)) * C16788) *
        cnst1;
    const double C16812 = (C13528 * C12369) * cnst38;
    const double C13210 = -(((C13148 * C11968) * cnst10) + (C16728 * C16812));
    const double cnst225 = (C13210 * C12369) * cnst38;
    const double C12486 =
        C16913 - (((C12500 * C11968) * cnst10) + (C16728 * cnst225));
    const double C16791 = (C12486 * C12369) * cnst38;
    const double C17940 = (C12593 - C17922) * cnst50;
    const double C13524 = (cnst173 * C16745) * cnst1;
    const double C17927 = (C13524 * q) * cnst199;
    const double C14689 = -(((C13159 * C11968) * cnst10) + (C16728 * C17927));
    const double cnst237 = (C14689 * q) * cnst199;
    const double C12482 =
        C17940 - (((C12566 * C11968) * cnst10) + (C16728 * cnst237));
    const double C16845 = (C12482 * C16719) * cnst172;
    const double C16906 = (C4929 - C16775) * cnst50;
    const double C4164 =
        C16906 - (((C5270 * C11968) * cnst10) + (C16728 * cnst195));
    const double C4147 =
        (C16845 - ((C4164 * C11960) * cnst10)) - (C16722 * C16791);
    const double C12048 = C4147 * p;
    const double C9415 = (C12041 - (C12071 * C12046)) - (C12048 * cnst2);
    const double C12445 = -(((C12390 * C11964) * cnst10) + (C16726 * C16801));
    const double cnst254 = (C12445 * C12369) * cnst38;
    const double C12537 = -(((C12593 * C11964) * cnst10) + (C16726 * C17922));
    const double C16846 = (C12537 * C16719) * cnst172;
    const double C5151 = -(((C4929 * C11964) * cnst10) + (C16726 * C16775));
    const double C4523 =
        (C16846 - ((C5151 * C11960) * cnst10)) - (C16722 * cnst254);
    const double C12012 = C4523 * cnst0;
    const double cnst272 =
        ((-(((C12500 * C11964) * cnst10) + (C16726 * cnst225))) * C16774) *
        cnst38;
    const double C12551 = -(((C12566 * C11964) * cnst10) + (C16726 * cnst237));
    const double C4794 = -(((C5270 * C11964) * cnst10) + (C16726 * cnst195));
    const double C4614 =
        (((C12551 * C16719) * cnst172) - ((C4794 * C11960) * cnst10)) - cnst272;
    const double C12061 = C4614 * cnst2;
    const double C16919 = (C13148 - C16812) * cnst50;
    const double C13710 =
        ((((C16722 * C16923) * cnst19) - ((xCD * C16924) * cnst2)) * C16788) *
        cnst1;
    const double C16816 = (C13710 * C12369) * cnst38;
    const double C13619 = -(((C13528 * C11968) * cnst10) + (C16728 * C16816));
    const double cnst303 = (C13619 * C12369) * cnst38;
    const double C13322 =
        C16919 - (((C13210 * C11968) * cnst10) + (C16728 * cnst303));
    const double C16808 = (C13322 * C12369) * cnst38;
    const double C12942 = -(((C12486 * C11964) * cnst10) + (C16726 * C16808));
    const double C17942 = (C13159 - C17927) * cnst50;
    const double C13706 = (cnst173 * C16747) * cnst1;
    const double C17928 = (C13706 * q) * cnst199;
    const double C16499 = -(((C13524 * C11968) * cnst10) + (C16728 * C17928));
    const double cnst320 = (C16499 * q) * cnst199;
    const double C13318 =
        C17942 - (((C14689 * C11968) * cnst10) + (C16728 * cnst320));
    const double C17926 = (C13318 * q) * cnst199;
    const double C13034 = -(((C12482 * C11964) * cnst10) + (C16726 * C17926));
    const double C16861 = (C13034 * C16719) * cnst172;
    const double C4336 = -(((C4164 * C11964) * cnst10) + (C16726 * C16791));
    const double C5855 =
        (C16861 - ((C4336 * C11960) * cnst10)) - ((C12942 * C16774) * cnst38);
    const double C12063 = C5855 * p;
    const double C10330 = (C12012 - (C12071 * C12061)) - (C12063 * cnst2);
    const double C13183 = -(((C13148 * C11964) * cnst10) + (C16726 * C16812));
    const double cnst343 = (C13183 * C12369) * cnst38;
    const double C12431 =
        C16913 - (((C12445 * C11964) * cnst10) + (C16726 * cnst343));
    const double C16790 = (C12431 * C12369) * cnst38;
    const double C14634 = -(((C13159 * C11964) * cnst10) + (C16726 * C17927));
    const double cnst354 = (C14634 * q) * cnst199;
    const double C12427 =
        C17940 - (((C12537 * C11964) * cnst10) + (C16726 * cnst354));
    const double C16844 = (C12427 * C16719) * cnst172;
    const double C3784 =
        C16906 - (((C5151 * C11964) * cnst10) + (C16726 * cnst254));
    const double C3767 =
        (C16844 - ((C3784 * C11960) * cnst10)) - (C16722 * C16790);
    const double C11985 = C3767 * cnst0;
    const double C13605 = -(((C13528 * C11964) * cnst10) + (C16726 * C16816));
    const double cnst373 = (C13605 * C12369) * cnst38;
    const double C13294 =
        C16919 - (((C13183 * C11964) * cnst10) + (C16726 * cnst373));
    const double C16809 = (C13294 * C12369) * cnst38;
    const double cnst379 =
        ((-(((C12431 * C11968) * cnst10) + (C16728 * C16809))) * C16774) *
        cnst38;
    const double C15048 = -(((C13524 * C11964) * cnst10) + (C16726 * C17928));
    const double cnst389 = (C15048 * q) * cnst199;
    const double C13290 =
        C17942 - (((C14634 * C11964) * cnst10) + (C16726 * cnst389));
    const double C17925 = (C13290 * q) * cnst199;
    const double C12909 = -(((C12427 * C11968) * cnst10) + (C16728 * C17925));
    const double C4049 = -(((C3784 * C11968) * cnst10) + (C16728 * C16790));
    const double C5517 =
        (((C12909 * C16719) * cnst172) - ((C4049 * C11960) * cnst10)) - cnst379;
    const double C16916 = (C12486 - C16808) * cnst50;
    const double C16776 = C16726 * C12369;
    const double C16922 = (C13528 - C16816) * cnst50;
    const double C16777 = C16728 * C12369;
    const double C16926 = C16749 * C16853;
    const double C16925 = (bs[6]) * C16852;
    const double C13801 =
        ((((C16722 * C16925) * cnst19) - ((xCD * C16926) * cnst2)) * C16788) *
        cnst1;
    const double cnst417 =
        (-(((C13710 * C11968) * cnst10) + ((C13801 * C16777) * cnst38))) *
        C16777;
    const double C13648 =
        C16922 - (((C13619 * C11968) * cnst10) + (cnst417 * cnst38));
    const double cnst427 =
        (-(((C13322 * C11964) * cnst10) + ((C13648 * C16776) * cnst38))) *
        C16776;
    const double cnst433 =
        ((C16916 - (((C12942 * C11964) * cnst10) + (cnst427 * cnst38))) *
         C16774) *
        cnst38;
    const double C17941 = (C12482 - C17926) * cnst50;
    const double C17918 = C16726 * q;
    const double C17943 = (C13524 - C17928) * cnst50;
    const double C17919 = C16728 * q;
    const double C13797 = (cnst173 * C16749) * cnst1;
    const double C16656 =
        -(((C13706 * C11968) * cnst10) + ((C13797 * C17919) * cnst199));
    const double C13644 =
        C17943 - (((C16499 * C11968) * cnst10) + ((C16656 * C17919) * cnst199));
    const double C14906 =
        -(((C13318 * C11964) * cnst10) + ((C13644 * C17918) * cnst199));
    const double cnst455 = (C17941 - (((C13034 * C11964) * cnst10) +
                                      ((C14906 * C17918) * cnst199))) *
                           C16719;
    const double C16910 = (C4164 - C16791) * cnst50;
    const double C5561 =
        C16910 - (((C4336 * C11964) * cnst10) + ((C12942 * C16776) * cnst38));
    const double C12091 =
        ((((cnst455 * cnst172) - ((C5561 * C11960) * cnst10)) - cnst433) * p) *
        cnst2;
    const double cnst466 =
        (((C11985 - ((C5517 * C12071) * cnst2)) - C12091) * p) * cnst2;
    const double C3072 =
        ((C9415 * cnst0) - ((C10330 * C12068) * cnst2)) - cnst466;
    const double res0 = 3 * (C3072 + (zAB * C2138));
    gx[11] += res0;
    gy[13] += res0;
    gz[10] += res0;
    const double C7792 =
        ((((C16726 * C16907) * cnst19) - ((yCD * C16908) * cnst2)) * C16788) *
        cnst1;
    const double C12155 = C7792 * cnst0;
    const double C13864 =
        ((((C16726 * C16914) * cnst19) - ((yCD * C16915) * cnst2)) * C16788) *
        cnst1;
    const double C16818 = (C13864 * C12369) * cnst38;
    const double C8129 = -(((C7792 * C11968) * cnst10) + (C16728 * C16818));
    const double cnst483 = C8129 * cnst2;
    const double C16927 = (C7792 - C16818) * cnst50;
    const double C14603 =
        ((((C16726 * C16917) * cnst19) - ((yCD * C16918) * cnst2)) * C16788) *
        cnst1;
    const double C16825 = (C14603 * C12369) * cnst38;
    const double C13972 = -(((C13864 * C11968) * cnst10) + (C16728 * C16825));
    const double cnst499 = (C13972 * C12369) * cnst38;
    const double C7053 =
        C16927 - (((C8129 * C11968) * cnst10) + (C16728 * cnst499));
    const double C12134 = C7053 * cnst0;
    const double C10462 = (C12155 - (C12071 * cnst483)) - (C16724 * C12134);
    const double C12282 = C10462 * cnst0;
    const double C7748 = -(((C7792 * C11960) * cnst10) + (C16722 * C16818));
    const double C12174 = C7748 * cnst0;
    const double C7577 = -(((C8129 * C11960) * cnst10) + (C16722 * cnst499));
    const double C12179 = C7577 * cnst2;
    const double C16932 = (C13864 - C16825) * cnst50;
    const double C14984 =
        ((((C16726 * C16920) * cnst19) - ((yCD * C16921) * cnst2)) * C16788) *
        cnst1;
    const double C16829 = (C14984 * C12369) * cnst38;
    const double C14666 = -(((C14603 * C11968) * cnst10) + (C16728 * C16829));
    const double cnst528 = (C14666 * C12369) * cnst38;
    const double C13958 =
        C16932 - (((C13972 * C11968) * cnst10) + (C16728 * cnst528));
    const double C16821 = (C13958 * C12369) * cnst38;
    const double C7037 = -(((C7053 * C11960) * cnst10) + (C16722 * C16821));
    const double cnst533 = C7037 * cnst2;
    const double C9464 = (C12174 - (C12071 * C12179)) - (p * cnst533);
    const double cnst535 = C9464 * cnst2;
    const double C13849 = -(((C13864 * C11960) * cnst10) + (C16722 * C16825));
    const double cnst545 = (C13849 * C12369) * cnst38;
    const double C6311 =
        C16927 - (((C7748 * C11960) * cnst10) + (C16722 * cnst545));
    const double C12100 = C6311 * cnst0;
    const double C14617 = -(((C14603 * C11960) * cnst10) + (C16722 * C16829));
    const double cnst557 = (C14617 * C12369) * cnst38;
    const double C13850 =
        C16932 - (((C13849 * C11960) * cnst10) + (C16722 * cnst557));
    const double cnst561 = (C13850 * C12369) * cnst38;
    const double C6575 = -(((C6311 * C11968) * cnst10) + (C16728 * cnst561));
    const double cnst564 = C6575 * cnst2;
    const double C16929 = (C7053 - C16821) * cnst50;
    const double C16934 = (C14603 - C16829) * cnst50;
    const double C15155 =
        ((((C16726 * C16923) * cnst19) - ((yCD * C16924) * cnst2)) * C16788) *
        cnst1;
    const double C16830 = (C15155 * C12369) * cnst38;
    const double C15067 = -(((C14984 * C11968) * cnst10) + (C16728 * C16830));
    const double cnst582 = (C15067 * C12369) * cnst38;
    const double C14775 =
        C16934 - (((C14666 * C11968) * cnst10) + (C16728 * cnst582));
    const double C16827 = (C14775 * C12369) * cnst38;
    const double C14182 = -(((C13958 * C11960) * cnst10) + (C16722 * C16827));
    const double C7910 =
        C16929 - (((C7037 * C11960) * cnst10) + ((C14182 * C16774) * cnst38));
    const double C12216 = (C7910 * p) * cnst2;
    const double C9433 = (C12100 - (C12071 * cnst564)) - C12216;
    const double cnst593 = (C9433 * p) * cnst2;
    const double C3120 = (C12282 - (C12067 * cnst535)) - cnst593;
    const double res1 = 3 * (C3072 + (yAB * C3120));
    gx[51] += res1;
    gy[53] += res1;
    gz[50] += res1;
    const double C12022 = C4929 * cnst0;
    const double cnst595 = C5270 * cnst2;
    const double C12001 = C4164 * cnst0;
    const double C10418 = (C12022 - (C12071 * cnst595)) - (C16724 * C12001);
    const double cnst599 = C10418 * cnst0;
    const double C12037 = C5151 * cnst0;
    const double C12059 = C4794 * cnst2;
    const double C12062 = C4336 * p;
    const double C10329 = (C12037 - (C12071 * C12059)) - (C12062 * cnst2);
    const double C11999 = C10329 * cnst2;
    const double C11986 = C3784 * cnst0;
    const double cnst605 = C4049 * cnst2;
    const double C12092 = (C5561 * p) * cnst2;
    const double C9785 = (C11986 - (C12071 * cnst605)) - C12092;
    const double C12080 = (C9785 * p) * cnst2;
    const double C3252 = (cnst599 - (C12068 * C11999)) - C12080;
    const double res2 = 3 * (C3072 + (xAB * C3252));
    gx[16] += res2;
    gy[18] += res2;
    gz[15] += res2;
    const double C4428 = ((C5270 - cnst195) * cnst10) -
                         (((C4164 * C11968) * cnst10) + (C16728 * C16791));
    const double C12011 = C4428 * cnst0;
    const double C9877 =
        (cnst595 - ((C4164 * C12071) * cnst2)) - (C16724 * C12011);
    const double cnst620 = C9877 * cnst0;
    const double cnst621 = C4336 * cnst2;
    const double C12856 = ((C12500 - cnst225) * cnst10) -
                          (((C12486 * C11968) * cnst10) + (C16728 * C16808));
    const double C16793 = (C12856 * C12369) * cnst38;
    const double C6013 = -(((C4428 * C11964) * cnst10) + (C16726 * C16793));
    const double C12066 = C6013 * p;
    const double C10063 = (C12059 - (C12071 * cnst621)) - (C12066 * cnst2);
    const double C16912 = (C4428 - C16793) * cnst50;
    const double C13408 =
        ((C13210 - cnst303) * cnst10) -
        (((C13322 * C11968) * cnst10) + ((C13648 * C16777) * cnst38));
    const double C13023 =
        -(((C12856 * C11964) * cnst10) + ((C13408 * C16776) * cnst38));
    const double C12060 = (C16912 - (((C6013 * C11964) * cnst10) +
                                     ((C13023 * C16776) * cnst38))) *
                          p;
    const double C12094 = C12060 * cnst2;
    const double C12082 =
        (((cnst605 - ((C5561 * C12071) * cnst2)) - C12094) * p) * cnst2;
    const double C2886 = (cnst620 - ((C10063 * C12068) * cnst2)) - C12082;
    const double res3 = 3 * (C2886 + (zAB * C3252));
    gx[26] += res3;
    gy[28] += res3;
    gz[25] += res3;
    const double C3956 = ((C5151 - cnst254) * cnst10) -
                         (((C3784 * C11964) * cnst10) + (C16726 * C16790));
    const double C11994 = C3956 * cnst0;
    const double C12799 = ((C12445 - cnst343) * cnst10) -
                          (((C12431 * C11964) * cnst10) + (C16726 * C16809));
    const double C16792 = (C12799 * C12369) * cnst38;
    const double C5605 = -(((C3956 * C11968) * cnst10) + (C16728 * C16792));
    const double C16911 = (C3956 - C16792) * cnst50;
    const double cnst688 =
        (-(((C13710 * C11964) * cnst10) + ((C13801 * C16776) * cnst38))) *
        C16776;
    const double C13633 =
        C16922 - (((C13605 * C11964) * cnst10) + (cnst688 * cnst38));
    const double C13350 =
        ((C13183 - cnst373) * cnst10) -
        (((C13294 * C11964) * cnst10) + ((C13633 * C16776) * cnst38));
    const double C12957 =
        -(((C12799 * C11968) * cnst10) + ((C13350 * C16777) * cnst38));
    const double C12057 = (C16911 - (((C5605 * C11968) * cnst10) +
                                     ((C12957 * C16777) * cnst38))) *
                          p;
    const double C12093 = C12057 * cnst2;
    const double C12081 =
        (((C11994 - ((C5605 * C12071) * cnst2)) - C12093) * p) * cnst2;
    const double C1940 = (C11999 - ((C9785 * C12068) * cnst2)) - C12081;
    const double res4 = 3 * (C1940 + (yAB * C3252));
    gx[21] += res4;
    gz[20] += res4;
    gy[23] += res4;
    const double C7309 = ((C8129 - cnst499) * cnst10) -
                         (((C7053 * C11968) * cnst10) + (C16728 * C16821));
    const double C12144 = C7309 * cnst0;
    const double C9926 =
        (cnst483 - ((C7053 * C12071) * cnst2)) - (C16724 * C12144);
    const double C12267 = C9926 * cnst0;
    const double C14321 = ((C13972 - cnst528) * cnst10) -
                          (((C13958 * C11968) * cnst10) + (C16728 * C16827));
    const double C16824 = (C14321 * C12369) * cnst38;
    const double C8761 = -(((C7309 * C11960) * cnst10) + (C16722 * C16824));
    const double C9910 = (C12179 - (C12071 * cnst533)) - ((C8761 * p) * cnst2);
    const double C16931 = (C7309 - C16824) * cnst50;
    const double C16935 = (C14984 - C16830) * cnst50;
    const double C15245 =
        ((((C16726 * C16925) * cnst19) - ((yCD * C16926) * cnst2)) * C16788) *
        cnst1;
    const double cnst751 =
        (-(((C15155 * C11968) * cnst10) + ((C15245 * C16777) * cnst38))) *
        C16777;
    const double C15095 =
        C16935 - (((C15067 * C11968) * cnst10) + (cnst751 * cnst38));
    const double C14870 =
        ((C14666 - cnst582) * cnst10) -
        (((C14775 * C11968) * cnst10) + ((C15095 * C16777) * cnst38));
    const double cnst766 =
        (-(((C14321 * C11960) * cnst10) + ((C14870 * C16774) * cnst38))) *
        C16774;
    const double C12220 =
        ((C16931 - (((C8761 * C11960) * cnst10) + (cnst766 * cnst38))) * p) *
        cnst2;
    const double cnst772 =
        (((cnst564 - ((C7910 * C12071) * cnst2)) - C12220) * p) * cnst2;
    const double C2835 = (C12267 - ((C9910 * C12067) * cnst2)) - cnst772;
    const double res5 = 3 * (C2835 + (zAB * C3120));
    gy[58] += res5;
    gx[56] += res5;
    gz[55] += res5;
    const double C6294 = ((C7748 - cnst545) * cnst10) -
                         (((C6311 * C11960) * cnst10) + (C16722 * cnst561));
    const double C12099 = C6294 * cnst0;
    const double C15024 = -(((C14984 * C11960) * cnst10) + (C16722 * C16830));
    const double cnst796 = (C15024 * C12369) * cnst38;
    const double C14707 =
        C16934 - (((C14617 * C11960) * cnst10) + (C16722 * cnst796));
    const double cnst800 = (C14707 * C12369) * cnst38;
    const double C14078 = ((C13849 - cnst557) * cnst10) -
                          (((C13850 * C11960) * cnst10) + (C16722 * cnst800));
    const double C16819 = (C14078 * C12369) * cnst38;
    const double C7866 = -(((C6294 * C11968) * cnst10) + (C16728 * C16819));
    const double C16928 = (C6294 - C16819) * cnst50;
    const double cnst815 =
        (-(((C15155 * C11960) * cnst10) + ((C15245 * C16774) * cnst38))) *
        C16774;
    const double cnst821 =
        ((C16935 - (((C15024 * C11960) * cnst10) + (cnst815 * cnst38))) *
         C16774) *
        cnst38;
    const double C14721 = ((C14617 - cnst796) * cnst10) -
                          (((C14707 * C11960) * cnst10) + cnst821);
    const double C14168 =
        -(((C14078 * C11968) * cnst10) + ((C14721 * C16777) * cnst38));
    const double C12161 = (C16928 - (((C7866 * C11968) * cnst10) +
                                     ((C14168 * C16777) * cnst38))) *
                          p;
    const double C12215 = C12161 * cnst2;
    const double cnst836 =
        (((C12099 - ((C7866 * C12071) * cnst2)) - C12215) * p) * cnst2;
    const double C946 = (cnst535 - ((C9433 * C12067) * cnst2)) - cnst836;
    const double res6 = 3 * (C946 + (xAB * C3120));
    gy[48] += res6;
    gz[45] += res6;
    gx[46] += res6;
    const double C9694 = ((C10855 - cnst64) * cnst10) -
                         (((C9527 * C11964) * cnst10) + (C16726 * C16833));
    const double C12257 = C9694 * cnst0;
    const double C6749 =
        (cnst47 - ((C9527 * C12068) * cnst2)) - (C16724 * C12257);
    const double C12124 = C6749 * cnst0;
    const double C15705 = ((C15362 - cnst99) * cnst10) -
                          (((C15348 * C11964) * cnst10) + (C16726 * C16839));
    const double C16835 = (C15705 * C12369) * cnst38;
    const double C11141 = -(((C9694 * C11960) * cnst10) + (C16722 * C16835));
    const double C6733 = (C12301 - (C12068 * cnst104)) - ((C11141 * p) * cnst2);
    const double C16939 = (C9694 - C16835) * cnst50;
    const double C16944 = (C16422 - C16841) * cnst50;
    const double C16683 =
        ((((C16728 * C16925) * cnst19) - ((zCD * C16926) * cnst2)) * C16788) *
        cnst1;
    const double cnst880 =
        (-(((C16593 * C11964) * cnst10) + ((C16683 * C16776) * cnst38))) *
        C16776;
    const double cnst886 =
        ((C16944 - (((C16490 * C11964) * cnst10) + (cnst880 * cnst38))) *
         C16776) *
        cnst38;
    const double C16254 = ((C16079 - cnst153) * cnst10) -
                          (((C16187 * C11964) * cnst10) + cnst886);
    const double cnst895 =
        (-(((C15705 * C11960) * cnst10) + ((C16254 * C16774) * cnst38))) *
        C16774;
    const double C12347 =
        ((C16939 - (((C11141 * C11960) * cnst10) + (cnst895 * cnst38))) * p) *
        cnst2;
    const double C12206 =
        (((cnst134 - ((C10693 * C12068) * cnst2)) - C12347) * p) * cnst2;
    const double C1842 = (C12124 - ((C6733 * C12067) * cnst2)) - C12206;
    const double res7 = 3 * (C1842 + (yAB * C2138));
    gz[5] += res7;
    gx[6] += res7;
    gy[8] += res7;
    const double C9136 = ((C10590 - cnst115) * cnst10) -
                         (((C9153 * C11960) * cnst10) + (C16722 * cnst131));
    const double C12229 = C9136 * cnst0;
    const double C16462 = -(((C16422 * C11960) * cnst10) + (C16722 * C16841));
    const double cnst923 = (C16462 * C12369) * cnst38;
    const double C16146 =
        C16943 - (((C16058 * C11960) * cnst10) + (C16722 * cnst923));
    const double cnst927 = (C16146 * C12369) * cnst38;
    const double C15522 = ((C15293 - cnst127) * cnst10) -
                          (((C15294 * C11960) * cnst10) + (C16722 * cnst927));
    const double C16832 = (C15522 * C12369) * cnst38;
    const double C10649 = -(((C9136 * C11964) * cnst10) + (C16726 * C16832));
    const double C16937 = (C9136 - C16832) * cnst50;
    const double cnst942 =
        (-(((C16593 * C11960) * cnst10) + ((C16683 * C16774) * cnst38))) *
        C16774;
    const double cnst948 =
        ((C16944 - (((C16462 * C11960) * cnst10) + (cnst942 * cnst38))) *
         C16774) *
        cnst38;
    const double C16160 = ((C16058 - cnst923) * cnst10) -
                          (((C16146 * C11960) * cnst10) + cnst948);
    const double cnst957 =
        (-(((C15522 * C11964) * cnst10) + ((C16160 * C16776) * cnst38))) *
        C16776;
    const double C12343 =
        ((C16937 - (((C10649 * C11964) * cnst10) + (cnst957 * cnst38))) * p) *
        cnst2;
    const double cnst962 =
        (((C12229 - ((C10649 * C12068) * cnst2)) - C12343) * p) * cnst2;
    const double C898 = (C12111 - ((C6465 * C12067) * cnst2)) - cnst962;
    const double res8 = 3 * (C898 + (xAB * C2138));
    gz[0] += res8;
    gy[3] += res8;
    gx[1] += res8;
    const double C17399 = (cnst173 * C16733) * cnst1;
    const double C17916 = (C12593 * q) * cnst199;
    const double C4925 = -(((C17399 * C11960) * cnst10) + (C16722 * C17916));
    const double C17387 = C4925 * cnst0;
    const double C6259 = -(((C17399 * C11968) * cnst10) + (C16728 * C17916));
    const double cnst975 = (C12566 * q) * cnst199;
    const double C5266 = -(((C6259 * C11960) * cnst10) + (C16722 * cnst975));
    const double C17362 = C5266 * cnst2;
    const double C17938 = (C17399 - C17916) * cnst50;
    const double C5807 =
        C17938 - (((C6259 * C11968) * cnst10) + (C16728 * cnst975));
    const double C17921 = (C12482 * q) * cnst199;
    const double C5822 = -(((C5807 * C11960) * cnst10) + (C16722 * C17921));
    const double C17371 = C5822 * p;
    const double C4761 = (C17387 - (C12071 * C17362)) - (C17371 * cnst2);
    const double C10971 =
        (C16848 - ((C10634 * C11968) * cnst10)) - (C16728 * C16831);
    const double C16866 = (C13159 * C16719) * cnst172;
    const double C15416 =
        (C16866 - ((C15308 * C11968) * cnst10)) - (C16728 * C16837);
    const double cnst1000 = (C15416 * C12369) * cnst38;
    const double C10419 = -(((C10971 * C11960) * cnst10) + (C16722 * cnst1000));
    const double C12280 = C10419 * cnst0;
    const double cnst1003 = C9415 * cnst2;
    const double C12309 = C10419 * cnst2;
    const double C12386 = -(((C12593 * C11960) * cnst10) + (C16722 * C17922));
    const double C13143 = -(((C13159 * C11960) * cnst10) + (C16722 * C17927));
    const double cnst1019 = (C13143 * q) * cnst199;
    const double C12367 =
        C17940 - (((C12386 * C11960) * cnst10) + (C16722 * cnst1019));
    const double C16842 = (C12367 * C16719) * cnst172;
    const double C9417 =
        (C16842 - ((C9153 * C11968) * cnst10)) - (C16728 * cnst131);
    const double cnst1025 = C9417 * cnst2;
    const double C13572 = -(((C13524 * C11960) * cnst10) + (C16722 * C17928));
    const double cnst1040 = (C13572 * q) * cnst199;
    const double C13247 =
        C17942 - (((C13143 * C11960) * cnst10) + (C16722 * cnst1040));
    const double cnst1044 = (C13247 * q) * cnst199;
    const double C12607 = ((C12386 - cnst1019) * cnst10) -
                          (((C12367 * C11960) * cnst10) + (C16722 * cnst1044));
    const double C16849 = (C12607 * C16719) * cnst172;
    const double C10708 =
        (C16849 - ((C9136 * C11968) * cnst10)) - (C16728 * C16832);
    const double C12290 = C10708 * p;
    const double C3462 = (C12309 - (C12067 * cnst1025)) - (C12290 * cnst2);
    const double C12073 = (C3462 * p) * cnst2;
    const double C3096 = ((cnst599 - (C12067 * cnst1003)) + C12280) - C12073;
    const double C1424 = C3096 - C4761;
    const double C6084 = ((C6259 - cnst975) * cnst10) -
                         (((C5807 * C11968) * cnst10) + (C16728 * C17921));
    const double C17917 = C16722 * q;
    const double C13048 = ((C12566 - cnst237) * cnst10) -
                          (((C12482 * C11968) * cnst10) + (C16728 * C17926));
    const double C6099 =
        -(((C6084 * C11960) * cnst10) + ((C13048 * C17917) * cnst199));
    const double C17374 = C6099 * p;
    const double C4272 =
        (C17362 - ((C5822 * C12071) * cnst2)) - (C17374 * cnst2);
    const double cnst1073 = C4272 * de;
    const double cnst1074 = C4147 * cnst2;
    const double C16862 = (C13048 * C16719) * cnst172;
    const double C5912 =
        (C16862 - ((C4428 * C11960) * cnst10)) - (C16722 * C16793);
    const double C12064 = C5912 * p;
    const double C9878 = (C12046 - (C12071 * cnst1074)) - (C12064 * cnst2);
    const double C12375 =
        (C16866 - ((C12390 * C11960) * cnst10)) - (C16722 * C16801);
    const double cnst1091 = (C12375 * C12369) * cnst38;
    const double cnst1098 =
        (((C12386 * C16719) * cnst172) - ((C4882 * C11960) * cnst10)) -
        (C16722 * cnst1091);
    const double C3398 = cnst1098 + C16906;
    const double C16875 = (C13524 * C16719) * cnst172;
    const double C13147 =
        (C16875 - ((C13148 * C11960) * cnst10)) - (C16722 * C16812);
    const double cnst1106 = (C13147 * C12369) * cnst38;
    const double cnst1113 =
        (((C13143 * C16719) * cnst172) - ((C12375 * C11960) * cnst10)) -
        (C16722 * cnst1106);
    const double C12374 = cnst1113 + C16913;
    const double cnst1115 = (C12374 * C12369) * cnst38;
    const double C3670 = -(((C3398 * C11968) * cnst10) + (C16728 * cnst1115));
    const double cnst1118 = C3670 * cnst2;
    const double C16870 = (C13318 * C16719) * cnst172;
    const double C12717 =
        (C16870 - ((C12486 * C11960) * cnst10)) - (C16722 * C16808);
    const double C12713 = -(((C12482 * C11960) * cnst10) + (C16722 * C17926));
    const double cnst1134 =
        (((C12713 * C16719) * cnst172) - ((C4147 * C11960) * cnst10)) -
        ((C12717 * C16774) * cnst38);
    const double C5047 = cnst1134 + C16910;
    const double C13404 =
        ((C14689 - cnst320) * cnst10) -
        (((C13318 * C11968) * cnst10) + ((C13644 * C17919) * cnst199));
    const double C16874 = (C13404 * C16719) * cnst172;
    const double cnst1150 = ((C16874 - ((C12856 * C11960) * cnst10)) -
                             ((C13408 * C16774) * cnst38)) *
                            C16774;
    const double cnst1157 =
        (-(((C13048 * C11960) * cnst10) + ((C13404 * C17917) * cnst199))) *
        C16719;
    const double cnst1162 =
        ((cnst1157 * cnst172) - ((C5912 * C11960) * cnst10)) -
        (cnst1150 * cnst38);
    const double C12090 = ((cnst1162 + C16912) * p) * cnst2;
    const double cnst1164 =
        (((cnst1118 - ((C5047 * C12071) * cnst2)) - C12090) * p) * cnst2;
    const double C1140 =
        (cnst620 - ((cnst1073 + (C9878 * C12067)) * cnst2)) - cnst1164;
    gx[58] += 3 * (C1140 + (zAB * C1424));
    const double C6171 = -(((C17399 * C11964) * cnst10) + (C16726 * C17916));
    const double C17386 = C6171 * cnst0;
    const double cnst1172 = (C12537 * q) * cnst199;
    const double C5147 = -(((C6171 * C11960) * cnst10) + (C16722 * cnst1172));
    const double C17359 = C5147 * cnst2;
    const double cnst1180 = (C12386 * q) * cnst199;
    const double C4878 =
        C17938 - (((C4925 * C11960) * cnst10) + (C16722 * cnst1180));
    const double cnst1186 = (C12367 * q) * cnst199;
    const double C5163 = -(((C4878 * C11964) * cnst10) + (C16726 * cnst1186));
    const double C17354 = C5163 * p;
    const double C4518 = (C17386 - (C12067 * C17359)) - (C17354 * cnst2);
    const double C12300 = C10855 * cnst0;
    const double C3637 = (C12300 - (C12067 * C12301)) - (p * cnst134);
    const double C11978 = C3637 * cnst2;
    const double cnst1196 = (C10330 * p) * cnst2;
    const double C1270 = (C12012 - (C12071 * C11978)) - cnst1196;
    const double C2990 = C1270 - C4518;
    const double C5397 =
        C17938 - (((C6171 * C11964) * cnst10) + (C16726 * cnst1172));
    const double C17383 = C5397 * cnst0;
    const double C17920 = (C12427 * q) * cnst199;
    const double C5412 = -(((C5397 * C11960) * cnst10) + (C16722 * C17920));
    const double cnst1209 = (C5397 - C17920) * cnst50;
    const double C12671 = -(((C12427 * C11960) * cnst10) + (C16722 * C17925));
    const double C5427 = cnst1209 - (((C5412 * C11960) * cnst10) +
                                     ((C12671 * C17917) * cnst199));
    const double C17381 = (C5427 * p) * cnst2;
    const double C3761 = (C17383 - ((C5412 * C12067) * cnst2)) - C17381;
    const double C3832 = (C12249 - (C12067 * cnst104)) - C12344;
    const double C972 = (C11985 - ((C3832 * C12071) * cnst2)) - cnst466;
    const double C2694 = C972 - C3761;
    gz[8] += 3 * (C2694 + (yAB * C2990));
    const double C6200 = -(((C6259 * C11964) * cnst10) + (C16726 * cnst975));
    const double C17369 = C6200 * cnst2;
    const double C6025 = -(((C5807 * C11964) * cnst10) + (C16726 * C17921));
    const double C17373 = C6025 * p;
    const double C4849 = (C17386 - (C12071 * C17369)) - (C17373 * cnst2);
    const double C10505 = -(((C10971 * C11964) * cnst10) + (C16726 * cnst1000));
    const double C12284 = C10505 * cnst0;
    const double C3228 = (C12284 - (C12067 * C11999)) - cnst1196;
    const double C1556 = C3228 - C4849;
    const double C5692 = -(((C5397 * C11968) * cnst10) + (C16728 * C17920));
    const double C17939 = (C5807 - C17921) * cnst50;
    const double C8901 =
        C17939 - (((C6025 * C11964) * cnst10) + ((C13034 * C17918) * cnst199));
    const double C17384 = (C8901 * p) * cnst2;
    const double C4111 = (C17383 - ((C5692 * C12071) * cnst2)) - C17384;
    const double C9784 =
        (C16844 - ((C9527 * C11968) * cnst10)) - (C16728 * C16833);
    const double C12259 = C9784 * cnst0;
    const double C2760 = (C12259 - ((C9785 * C12067) * cnst2)) - cnst466;
    const double C1088 = C2760 - C4111;
    gx[23] += 3 * (C1088 + (yAB * C1556));
    const double C17388 = C6259 * cnst0;
    const double C5282 = -(((C4878 * C11968) * cnst10) + (C16728 * cnst1186));
    const double C17358 = C5282 * p;
    const double C4700 = (C17388 - (C12067 * C17362)) - (C17358 * cnst2);
    const double C12017 = C4705 * cnst0;
    const double C12178 = C8129 * cnst0;
    const double C12162 = C6575 * p;
    const double C3718 = (C12178 - (C12067 * C12179)) - (C12162 * cnst2);
    const double cnst1271 = C3718 * cnst2;
    const double C12050 = C5517 * p;
    const double C7488 = (C12017 - (C12068 * C12061)) - (C12050 * cnst2);
    const double cnst1278 = (C7488 * p) * cnst2;
    const double C1400 = (C12017 - (C12068 * cnst1271)) - cnst1278;
    const double C2268 = C1400 - C4700;
    const double C17385 = C5807 * cnst0;
    const double C5837 =
        C17939 - (((C5822 * C11960) * cnst10) + ((C12713 * C17917) * cnst199));
    const double C17382 = (C5837 * p) * cnst2;
    const double C4141 = (C17385 - ((C5822 * C12067) * cnst2)) - C17382;
    const double C12000 = C4147 * cnst0;
    const double C4179 = (C12134 - (C12067 * cnst533)) - C12216;
    const double cnst1297 =
        (((C12000 - ((C5855 * C12068) * cnst2)) - C12091) * p) * cnst2;
    const double C1113 = (C12000 - ((C4179 * C12068) * cnst2)) - cnst1297;
    const double C1983 = C1113 - C4141;
    gy[55] += 3 * (C1983 + (zAB * C2268));
    const double C17367 = C5692 * p;
    const double C4834 = (C17388 - (C12068 * C17369)) - (C17367 * cnst2);
    const double C7663 =
        (C16847 - ((C8129 * C11964) * cnst10)) - (C16726 * cnst499);
    const double C12154 = C7663 * cnst0;
    const double C12045 = C5270 * cnst0;
    const double C12052 = C4049 * p;
    const double C7487 = (C12045 - (C12068 * C12059)) - (C12052 * cnst2);
    const double cnst1308 = C7487 * cnst2;
    const double C2376 = (C12154 - (C12067 * cnst1308)) - cnst1278;
    const double C1548 = C2376 - C4834;
    const double C4380 = (C17385 - ((C6025 * C12068) * cnst2)) - C17384;
    const double C7220 =
        (C16845 - ((C7053 * C11964) * cnst10)) - (C16726 * C16821);
    const double C12142 = C7220 * cnst0;
    const double C7221 = (C12001 - (C12068 * cnst621)) - C12092;
    const double C2010 = (C12142 - ((C7221 * C12067) * cnst2)) - cnst1297;
    const double C1182 = C2010 - C4380;
    gx[25] += 3 * (C1182 + (zAB * C1548));
    const double C17364 = C5412 * p;
    const double C4564 = (C17387 - (C12068 * C17359)) - (C17364 * cnst2);
    const double C8013 =
        (C16848 - ((C7792 * C11964) * cnst10)) - (C16726 * C16818);
    const double C13918 =
        (C16866 - ((C13864 * C11964) * cnst10)) - (C16726 * C16825);
    const double cnst1338 = (C13918 * C12369) * cnst38;
    const double C7401 = -(((C8013 * C11960) * cnst10) + (C16722 * cnst1338));
    const double C12145 = C7401 * cnst0;
    const double cnst1341 = C5151 * cnst2;
    const double C7400 = (C12022 - (C12068 * cnst1341)) - (C16724 * C11986);
    const double C12038 = C4523 * cnst2;
    const double C12042 = C3767 * p;
    const double cnst1349 =
        ((C12041 - (C12068 * C12038)) - (C12042 * cnst2)) * cnst2;
    const double C12171 = C7401 * cnst2;
    const double C6482 =
        (C16842 - ((C6311 * C11964) * cnst10)) - (C16726 * cnst561);
    const double cnst1357 = C6482 * cnst2;
    const double C7807 =
        (C16849 - ((C6294 * C11964) * cnst10)) - (C16726 * C16819);
    const double C12156 = C7807 * p;
    const double C3430 = (C12171 - (C12067 * cnst1357)) - (C12156 * cnst2);
    const double C12070 = (C3430 * p) * cnst2;
    const double C2106 =
        (((C7400 * cnst0) - (C12067 * cnst1349)) + C12145) - C12070;
    const double C1278 = C2106 - C4564;
    const double C6667 =
        (cnst1341 - ((C3784 * C12068) * cnst2)) - (C16724 * C11994);
    const double cnst1370 = C6667 * cnst0;
    const double C5617 = ((C6171 - cnst1172) * cnst10) -
                         (((C5397 * C11964) * cnst10) + (C16726 * C17920));
    const double C12867 = ((C12537 - cnst354) * cnst10) -
                          (((C12427 * C11964) * cnst10) + (C16726 * C17925));
    const double C5632 =
        -(((C5617 * C11960) * cnst10) + ((C12867 * C17917) * cnst199));
    const double C17365 = C5632 * p;
    const double C3861 =
        (C17359 - ((C5412 * C12068) * cnst2)) - (C17365 * cnst2);
    const double cnst1392 = C3861 * de;
    const double cnst1393 = C3767 * cnst2;
    const double C16858 = (C12867 * C16719) * cnst172;
    const double C5445 =
        (C16858 - ((C3956 * C11960) * cnst10)) - (C16722 * C16792);
    const double C12049 = C5445 * p;
    const double C6668 = (C12038 - (C12068 * cnst1393)) - (C12049 * cnst2);
    const double C3574 = -(((C3398 * C11964) * cnst10) + (C16726 * cnst1115));
    const double cnst1409 = C3574 * cnst2;
    const double cnst1410 = (C3784 - C16790) * cnst50;
    const double C16869 = (C13290 * C16719) * cnst172;
    const double C12675 =
        (C16869 - ((C12431 * C11960) * cnst10)) - (C16722 * C16809);
    const double cnst1422 =
        (((C12671 * C16719) * cnst172) - ((C3767 * C11960) * cnst10)) -
        ((C12675 * C16774) * cnst38);
    const double C4988 = cnst1422 + cnst1410;
    const double C15205 =
        -(((C13706 * C11964) * cnst10) + ((C13797 * C17918) * cnst199));
    const double C13659 =
        C17943 - (((C15048 * C11964) * cnst10) + ((C15205 * C17918) * cnst199));
    const double C13346 =
        ((C14634 - cnst389) * cnst10) -
        (((C13290 * C11964) * cnst10) + ((C13659 * C17918) * cnst199));
    const double C16871 = (C13346 * C16719) * cnst172;
    const double cnst1448 = ((C16871 - ((C12799 * C11960) * cnst10)) -
                             ((C13350 * C16774) * cnst38)) *
                            C16774;
    const double cnst1455 =
        (-(((C12867 * C11960) * cnst10) + ((C13346 * C17917) * cnst199))) *
        C16719;
    const double cnst1460 =
        ((cnst1455 * cnst172) - ((C5445 * C11960) * cnst10)) -
        (cnst1448 * cnst38);
    const double C12087 = ((cnst1460 + C16911) * p) * cnst2;
    const double cnst1462 =
        (((cnst1409 - ((C4988 * C12068) * cnst2)) - C12087) * p) * cnst2;
    const double C981 =
        (cnst1370 - ((cnst1392 + (C6668 * C12067)) * cnst2)) - cnst1462;
    gx[5] += 3 * (C981 + (yAB * C1278));
    const double C16890 = (C14689 * C16719) * cnst172;
    const double cnst1470 =
        (((C16890 - ((C13972 * C11964) * cnst10)) - (C16726 * cnst528)) *
         C16774) *
        cnst38;
    const double C7489 = -(((C7663 * C11960) * cnst10) + cnst1470);
    const double C12194 = C7489 * cnst2;
    const double C14404 =
        (C16870 - ((C13958 * C11964) * cnst10)) - (C16726 * C16827);
    const double C8704 =
        -(((C7220 * C11960) * cnst10) + ((C14404 * C16774) * cnst38));
    const double C12196 = C8704 * p;
    const double C10347 = (C12145 - (C12071 * C12194)) - (C12196 * cnst2);
    const double cnst1486 = (C10347 * p) * cnst2;
    const double C2122 = (C12145 - (C12071 * C12111)) - cnst1486;
    const double C2998 = C2122 - C4564;
    const double C6215 =
        -(((C6200 * C11960) * cnst10) + ((C12551 * C17917) * cnst199));
    const double C5707 =
        -(((C5692 * C11960) * cnst10) + ((C12909 * C17917) * cnst199));
    const double C17366 = C5707 * p;
    const double C4656 =
        ((C5266 * cnst0) - ((C6215 * C12068) * cnst2)) - (C17366 * cnst2);
    const double C12149 = C7489 * cnst0;
    const double C14484 =
        (C16874 - ((C14321 * C11964) * cnst10)) - ((C14870 * C16776) * cnst38);
    const double C8862 =
        (C16862 - ((C7309 * C11964) * cnst10)) - (C16726 * C16824);
    const double cnst1525 =
        ((-(((C8862 * C11960) * cnst10) + ((C14484 * C16774) * cnst38))) * p) *
        cnst2;
    const double cnst1526 =
        (((C12194 - ((C8704 * C12071) * cnst2)) - cnst1525) * p) * cnst2;
    const double C2212 =
        (((C6543 * cnst0) - ((C10347 * C12071) * cnst2)) + C12149) - cnst1526;
    const double C3088 = C2212 - C4656;
    gz[11] += 3 * (C3088 + (zAB * C2998));
    const double C17376 = C6215 * p;
    const double cnst1529 = ((C5266 * C12068) + C17376) * cnst2;
    const double C12150 = C7577 * cnst0;
    const double C9247 = -(((C7748 * C12071) + (C7577 * p)) * cnst2);
    const double cnst1533 = C9247 * cnst0;
    const double C2260 =
        ((cnst1533 - (C12071 * cnst535)) + C12150) - ((C9910 * p) * cnst2);
    const double C3136 = cnst1529 + C2260;
    gz[51] += 3 * (C3088 + (yAB * C3136));
    const double C12192 = C7663 * cnst2;
    const double C12195 = C7220 * p;
    const double cnst1543 =
        (((C8013 * cnst0) - (C12071 * C12192)) - (C12195 * cnst2)) * cnst2;
    const double cnst1547 = C7220 * cnst2;
    const double C12199 = C8862 * p;
    const double C9927 = (C12192 - (C12071 * cnst1547)) - (C12199 * cnst2);
    const double cnst1552 = (C9927 * p) * cnst2;
    const double C2392 = ((C12147 - (C12071 * cnst1543)) + C12154) - cnst1552;
    const double C3268 = C2392 - C4834;
    gz[16] += 3 * (C3088 + (xAB * C3268));
    const double C3104 = (C12280 - (C12068 * cnst535)) - cnst1486;
    const double C2284 = C3104 - C4761;
    const double C9895 =
        ((C16847 - ((C10971 * C11968) * cnst10)) - (C16728 * cnst1000)) +
        C16936;
    const double C16106 =
        (C16875 - ((C16044 * C11968) * cnst10)) - (C16728 * C16840);
    const double cnst1569 = (C16106 * C12369) * cnst38;
    const double C15402 =
        ((C16890 - ((C15416 * C11968) * cnst10)) - (C16728 * cnst1569)) +
        C16941;
    const double C16834 = (C15402 * C12369) * cnst38;
    const double C9879 = -(((C9895 * C11960) * cnst10) + (C16722 * C16834));
    const double C12263 = C9879 * cnst0;
    const double C2817 = (C12263 - ((C9910 * C12068) * cnst2)) - cnst1526;
    const double C2001 = C2817 - C4272;
    gy[56] += 3 * (C2001 + (zAB * C2284));
    const double C12322 = C10505 * cnst2;
    const double cnst1583 = C9784 * cnst2;
    const double C11301 =
        (C16858 - ((C9694 * C11968) * cnst10)) - (C16728 * C16835);
    const double C12319 = C11301 * p;
    const double C6750 = (C12322 - (C12068 * cnst1583)) - (C12319 * cnst2);
    const double C12210 = (C6750 * p) * cnst2;
    const double C3236 = ((C12282 - (C12068 * cnst1543)) + C12284) - C12210;
    const double C2416 = C3236 - C4849;
    const double C8973 =
        -(((C6084 * C11964) * cnst10) + ((C13048 * C17918) * cnst199));
    const double C17375 = C8973 * p;
    const double C4395 =
        (C17369 - ((C6025 * C12071) * cnst2)) - (C17375 * cnst2);
    const double cnst1601 = C4395 * de;
    const double C6685 =
        ((C16846 - ((C8013 * C11964) * cnst10)) - (C16726 * cnst1338)) + C16927;
    const double C14639 =
        (C16875 - ((C14603 * C11964) * cnst10)) - (C16726 * C16829);
    const double cnst1618 = (C14639 * C12369) * cnst38;
    const double cnst1625 =
        (((C14634 * C16719) * cnst172) - ((C13918 * C11964) * cnst10)) -
        (C16726 * cnst1618);
    const double C13904 = cnst1625 + C16932;
    const double C16820 = (C13904 * C12369) * cnst38;
    const double C6942 = -(((C6685 * C11968) * cnst10) + (C16728 * C16820));
    const double cnst1628 = C6942 * cnst2;
    const double C8415 = ((C16861 - ((C7220 * C11964) * cnst10)) -
                          ((C14404 * C16776) * cnst38)) +
                         C16929;
    const double C16800 =
        (-(((C13048 * C11964) * cnst10) + ((C13404 * C17918) * cnst199))) *
        C16719;
    const double C16864 = C16800 * cnst172;
    const double C8619 = ((C16864 - ((C8862 * C11964) * cnst10)) -
                          ((C14484 * C16776) * cnst38)) +
                         C16931;
    const double C12224 = (C8619 * p) * cnst2;
    const double cnst1650 =
        (((cnst1628 - ((C8415 * C12071) * cnst2)) - C12224) * p) * cnst2;
    const double C2050 =
        (C12267 - ((cnst1601 + (C9927 * C12068)) * cnst2)) - cnst1650;
    gy[26] += 3 * (C2050 + (zAB * C2416));
    const double C17380 = C4878 * cnst0;
    const double C3617 = (C17380 - ((C5163 * C12068) * cnst2)) - C17381;
    const double C12107 = C6482 * cnst0;
    const double cnst1663 =
        ((-(((C13850 * C11968) * cnst10) + (C16728 * cnst800))) * C16776) *
        cnst38;
    const double C14232 = -(((C12367 * C11968) * cnst10) + (C16728 * cnst1044));
    const double C7998 =
        (((C14232 * C16719) * cnst172) - ((C6575 * C11964) * cnst10)) -
        cnst1663;
    const double C16933 = (C13958 - C16827) * cnst50;
    const double cnst1681 =
        (-(((C14775 * C11960) * cnst10) + ((C15095 * C16774) * cnst38))) *
        C16774;
    const double cnst1687 =
        ((C16933 - (((C14182 * C11960) * cnst10) + (cnst1681 * cnst38))) *
         C16776) *
        cnst38;
    const double C13374 =
        -(((C13318 * C11960) * cnst10) + ((C13644 * C17917) * cnst199));
    const double cnst1698 = (C17941 - (((C12713 * C11960) * cnst10) +
                                       ((C13374 * C17917) * cnst199))) *
                            C16719;
    const double C12218 =
        ((((cnst1698 * cnst172) - ((C7910 * C11964) * cnst10)) - cnst1687) *
         p) *
        cnst2;
    const double C12337 =
        (((C12107 - ((C7998 * C12071) * cnst2)) - C12218) * p) * cnst2;
    const double C1726 = (C12107 - ((C6465 * C12071) * cnst2)) - C12337;
    const double C2602 = C1726 - C3617;
    gz[1] += 3 * (C2602 + (xAB * C2998));
    const double C3731 = (C17380 - ((C5282 * C12071) * cnst2)) - C17382;
    const double C12244 = C9417 * cnst0;
    const double C2618 = (C12244 - ((C9433 * C12068) * cnst2)) - C12337;
    const double C1798 = C2618 - C3731;
    gy[46] += 3 * (C1798 + (xAB * C2284));
    const double cnst1712 = ((C5147 * C12071) + C17376) * cnst2;
    const double C12275 = C10243 * cnst0;
    const double C2966 =
        ((cnst1533 - (C12068 * C12111)) + C12275) - ((C6733 * p) * cnst2);
    const double C2146 = cnst1712 + C2966;
    const double C6040 =
        -(((C6025 * C11960) * cnst10) + ((C13034 * C17917) * cnst199));
    const double C17372 = C6040 * p;
    const double C4671 =
        ((C5147 * cnst0) - ((C6215 * C12071) * cnst2)) - (C17372 * cnst2);
    const double cnst1733 =
        ((-(((C15416 * C11964) * cnst10) + (C16726 * cnst1569))) * C16774) *
        cnst38;
    const double C10331 = -(((C10505 * C11960) * cnst10) + cnst1733);
    const double C12279 = C10331 * cnst0;
    const double C12324 = C10331 * cnst2;
    const double cnst1747 =
        (((C16869 - ((C15348 * C11968) * cnst10)) - (C16728 * C16839)) *
         C16774) *
        cnst38;
    const double C11213 = -(((C9784 * C11960) * cnst10) + cnst1747);
    const double C15859 =
        (C16871 - ((C15705 * C11968) * cnst10)) - ((C16254 * C16777) * cnst38);
    const double cnst1764 =
        ((-(((C11301 * C11960) * cnst10) + ((C15859 * C16774) * cnst38))) * p) *
        cnst2;
    const double C12209 =
        (((C12324 - ((C11213 * C12068) * cnst2)) - cnst1764) * p) * cnst2;
    const double C3056 =
        (((C9464 * cnst0) - ((C10347 * C12068) * cnst2)) + C12279) - C12209;
    const double C2236 = C3056 - C4671;
    gy[11] += 3 * (C2236 + (zAB * C2146));
    gy[51] += 3 * (C2236 + (yAB * C2284));
    gy[16] += 3 * (C2236 + (xAB * C2416));
    const double C6669 = -(((C6685 * C11960) * cnst10) + (C16722 * C16820));
    const double C12118 = C6669 * cnst0;
    const double C1824 = (C12118 - ((C6733 * C12071) * cnst2)) - C12209;
    const double C2703 = C1824 - C3861;
    gz[6] += 3 * (C2703 + (yAB * C2998));
    const double C515 = C3056 + (zAB * C2966);
    const double C12055 = C4794 * p;
    const double C10242 = -(((C5151 * C12071) + C12055) * cnst2);
    const double cnst1780 = C10242 * cnst0;
    const double C3556 = (C12301 - (C12067 * cnst134)) - ((C10649 * p) * cnst2);
    const double C2958 =
        ((cnst1780 - (C12067 * C11978)) + C12275) - ((C3556 * p) * cnst2);
    const double C16867 = (C13247 * C16719) * cnst172;
    const double cnst1799 =
        (((C16867 - ((C15294 * C11968) * cnst10)) - (C16728 * cnst927)) *
         C16776) *
        cnst38;
    const double C10840 = -(((C9417 * C11964) * cnst10) + cnst1799);
    const double C13721 =
        -(((C13706 * C11960) * cnst10) + ((C13797 * C17917) * cnst199));
    const double C13587 =
        C17943 - (((C13572 * C11960) * cnst10) + ((C13721 * C17917) * cnst199));
    const double C13262 =
        ((C13143 - cnst1040) * cnst10) -
        (((C13247 * C11960) * cnst10) + ((C13587 * C17917) * cnst199));
    const double C16868 = (C13262 * C16719) * cnst172;
    const double C15611 =
        (C16868 - ((C15522 * C11968) * cnst10)) - ((C16160 * C16777) * cnst38);
    const double cnst1833 =
        ((-(((C10708 * C11964) * cnst10) + ((C15611 * C16776) * cnst38))) * p) *
        cnst2;
    const double C12075 =
        (((C12324 - ((C10840 * C12067) * cnst2)) - cnst1833) * p) * cnst2;
    const double C3048 =
        (((C10329 * cnst0) - ((C10330 * C12067) * cnst2)) + C12279) - C12075;
    const double C508 = C3048 + (zAB * C2958);
    gz[14] += (1.5 * C508) - (1.5 * C515);
    const double C599 = C3056 + (yAB * C3104);
    const double C592 = C3048 + (yAB * C3096);
    gz[54] += (1.5 * C592) - (1.5 * C599);
    const double C683 = C3056 + (xAB * C3236);
    const double C676 = C3048 + (xAB * C3228);
    gz[19] += (1.5 * C676) - (1.5 * C683);
    const double C1286 = cnst1712 + C2958;
    const double C1376 = C3048 - C4671;
    gx[13] += 3 * (C1376 + (zAB * C1286));
    gx[53] += 3 * (C1376 + (yAB * C1424));
    gx[18] += 3 * (C1376 + (xAB * C1556));
    const double C4894 = ((C4925 - cnst1180) * cnst10) -
                         (((C4878 * C11960) * cnst10) + (C16722 * cnst1186));
    const double C5178 =
        -(((C4894 * C11964) * cnst10) + ((C12607 * C17918) * cnst199));
    const double C17353 = C5178 * p;
    const double C3568 =
        (C17359 - ((C5163 * C12067) * cnst2)) - (C17353 * cnst2);
    const double C11974 = C3574 * cnst0;
    const double C874 = (C11974 - ((C3556 * C12071) * cnst2)) - C12075;
    const double C2594 = C874 - C3568;
    gz[3] += 3 * (C2594 + (xAB * C2990));
    const double C637 = C1113 + (zAB * C1400);
    const double cnst1867 = C6259 * de;
    const double cnst1874 = C5266 * de;
    const double C3668 =
        (C12045 - ((cnst1874 + (C4705 * C12067)) * cnst2)) - (p * cnst1118);
    const double cnst1883 =
        ((-(((cnst1867 + (C5270 * C12067)) + (C4705 * p)) * cnst2)) * cnst0) -
        (((C4700 * de) + (C3668 * C12067)) * cnst2);
    const double cnst1885 = C5282 * de;
    const double C3380 =
        ((C16842 - ((C3398 * C11960) * cnst10)) - (C16722 * cnst1115)) +
        ((C4882 - cnst1091) * cnst10);
    const double C16879 = (C13706 * C16719) * cnst172;
    const double C13576 =
        (C16879 - ((C13528 * C11960) * cnst10)) - (C16722 * C16816);
    const double cnst1906 = (C13576 * C12369) * cnst38;
    const double cnst1913 =
        (((C13572 * C16719) * cnst172) - ((C13147 * C11960) * cnst10)) -
        (C16722 * cnst1906);
    const double C13251 = cnst1913 + C16919;
    const double cnst1915 = (C13251 * C12369) * cnst38;
    const double C12611 =
        ((C16867 - ((C12374 * C11960) * cnst10)) - (C16722 * cnst1915)) +
        ((C12375 - cnst1106) * cnst10);
    const double C16785 = (C12611 * C12369) * cnst38;
    const double C5003 = -(((C3380 * C11968) * cnst10) + (C16728 * C16785));
    const double C3669 = (C12046 - ((cnst1885 + (C3670 * C12067)) * cnst2)) -
                         ((C5003 * p) * cnst2);
    const double C1392 = (cnst1883 + C12017) - ((C3669 * p) * cnst2);
    const double cnst1927 = C5807 * de;
    const double C4145 = -(((cnst1927 + (C4164 * C12067)) + C12048) * cnst2);
    const double cnst1934 = C5822 * de;
    const double C4146 = (C12001 - ((cnst1934 + (C4147 * C12067)) * cnst2)) -
                         ((C5047 * p) * cnst2);
    const double cnst1943 =
        ((C4145 * cnst0) - (((C4141 * de) + (C4146 * C12067)) * cnst2)) +
        C12000;
    const double cnst1944 = C5837 * de;
    const double C16909 = (C3380 - C16785) * cnst50;
    const double C16881 = (C13797 * C16719) * cnst172;
    const double cnst1956 = ((C16881 - ((C13710 * C11960) * cnst10)) -
                             ((C13801 * C16774) * cnst38)) *
                            C16774;
    const double cnst1963 =
        (((C13721 * C16719) * cnst172) - ((C13576 * C11960) * cnst10)) -
        (cnst1956 * cnst38);
    const double cnst1971 =
        (((C13587 * C16719) * cnst172) - ((C13251 * C11960) * cnst10)) -
        (((cnst1963 + C16922) * C16774) * cnst38);
    const double C13266 = cnst1971 + ((C13147 - cnst1906) * cnst10);
    const double C12702 =
        -(((C12611 * C11968) * cnst10) + ((C13266 * C16777) * cnst38));
    const double C12028 = (C16909 - (((C5003 * C11968) * cnst10) +
                                     ((C12702 * C16777) * cnst38))) *
                          p;
    const double cnst1982 =
        ((cnst1074 - ((cnst1944 + (C5047 * C12067)) * cnst2)) -
         (C12028 * cnst2)) *
        p;
    const double C1104 = cnst1943 - (cnst1982 * cnst2);
    const double C630 = C1104 + (zAB * C1392);
    gx[59] += (1.5 * C630) - (1.5 * C637);
    const double C758 = C2010 + (zAB * C2376);
    const double cnst1992 = C6200 * de;
    const double C6959 =
        (C12178 - ((cnst1992 + (C7663 * C12068)) * cnst2)) - (p * cnst1628);
    const double cnst2001 =
        ((-(((cnst1867 + (C8129 * C12068)) + (C7663 * p)) * cnst2)) * cnst0) -
        (((C4834 * de) + (C6959 * C12068)) * cnst2);
    const double cnst2003 = C5692 * de;
    const double C6852 =
        ((C16844 - ((C6685 * C11964) * cnst10)) - (C16726 * C16820)) +
        ((C8013 - cnst1338) * cnst10);
    const double C15053 =
        (C16879 - ((C14984 * C11964) * cnst10)) - (C16726 * C16830);
    const double cnst2024 = (C15053 * C12369) * cnst38;
    const double cnst2031 =
        (((C15048 * C16719) * cnst172) - ((C14639 * C11964) * cnst10)) -
        (C16726 * cnst2024);
    const double C14748 = cnst2031 + C16934;
    const double C16828 = (C14748 * C12369) * cnst38;
    const double C14264 =
        ((C16869 - ((C13904 * C11964) * cnst10)) - (C16726 * C16828)) +
        ((C13918 - cnst1618) * cnst10);
    const double C16823 = (C14264 * C12369) * cnst38;
    const double C8459 = -(((C6852 * C11968) * cnst10) + (C16728 * C16823));
    const double C6960 = (C12192 - ((cnst2003 + (C6942 * C12068)) * cnst2)) -
                         ((C8459 * p) * cnst2);
    const double C2384 = (cnst2001 + C12154) - ((C6960 * p) * cnst2);
    const double C7084 = -(((cnst1927 + (C7053 * C12068)) + C12195) * cnst2);
    const double cnst2048 = C6025 * de;
    const double C7085 = (C12134 - ((cnst2048 + (C7220 * C12068)) * cnst2)) -
                         ((C8415 * p) * cnst2);
    const double cnst2057 =
        ((C7084 * cnst0) - (((C4380 * de) + (C7085 * C12068)) * cnst2)) +
        C12142;
    const double cnst2058 = C8901 * de;
    const double C16930 = (C6852 - C16823) * cnst50;
    const double cnst2070 = ((C16881 - ((C15155 * C11964) * cnst10)) -
                             ((C15245 * C16776) * cnst38)) *
                            C16776;
    const double cnst2077 =
        (((C15205 * C16719) * cnst172) - ((C15053 * C11964) * cnst10)) -
        (cnst2070 * cnst38);
    const double C15081 = cnst2077 + C16935;
    const double C16878 = (C13659 * C16719) * cnst172;
    const double C14815 = ((C16878 - ((C14748 * C11964) * cnst10)) -
                           ((C15081 * C16776) * cnst38)) +
                          ((C14639 - cnst2024) * cnst10);
    const double C14418 =
        -(((C14264 * C11968) * cnst10) + ((C14815 * C16777) * cnst38));
    const double C12190 = (C16930 - (((C8459 * C11968) * cnst10) +
                                     ((C14418 * C16777) * cnst38))) *
                          p;
    const double cnst2094 =
        ((cnst1547 - ((cnst2058 + (C8415 * C12068)) * cnst2)) -
         (C12190 * cnst2)) *
        p;
    const double C2018 = cnst2057 - (cnst2094 * cnst2);
    const double C765 = C2018 + (zAB * C2384);
    gy[29] += (1.5 * C758) - (1.5 * C765);
    const double cnst2097 = C10590 * cnst2;
    const double C3526 = (C12285 - (C12067 * cnst2097)) - (C16724 * C12230);
    const double cnst2105 = (C9878 * p) * cnst2;
    const double C1408 =
        (((C3526 * cnst0) - (C12071 * cnst1003)) + C12017) - cnst2105;
    const double C3128 = C1408 - C4700;
    const double C13066 = (3 * C16916) - (((C12856 * C11968) * cnst10) +
                                          ((C13408 * C16777) * cnst38));
    const double C13062 = (3 * C17941) - (((C13048 * C11968) * cnst10) +
                                          ((C13404 * C17919) * cnst199));
    const double C16863 = (C13062 * C16719) * cnst172;
    const double C5969 =
        (3 * C16910) - (((C4428 * C11968) * cnst10) + (C16728 * C16793));
    const double cnst2137 = ((C16863 - ((C5969 * C11960) * cnst10)) -
                             ((C13066 * C16774) * cnst38)) *
                            p;
    const double cnst2140 =
        ((((3 * C12000) - ((C5912 * C12071) * cnst2)) - (cnst2137 * cnst2)) *
         p) *
        cnst2;
    const double C1122 =
        ((cnst1003 - ((C9878 * C12071) * cnst2)) + C12000) - cnst2140;
    const double C2844 = C1122 - C4141;
    gz[58] += 3 * (C2844 + (zAB * C3128));
    const double cnst2143 = ((C6200 * C12067) + C17376) * cnst2;
    const double C12021 = C4794 * cnst0;
    const double C12008 = C10063 * p;
    const double C1540 =
        ((cnst1780 - (C12071 * C11999)) + C12021) - (C12008 * cnst2);
    const double C3260 = cnst2143 + C1540;
    const double cnst2151 = ((C6025 * C12067) + C17372) * cnst2;
    const double C12009 = C4336 * cnst0;
    const double cnst2166 =
        ((-(((C5969 * C11964) * cnst10) + ((C13066 * C16776) * cnst38))) * p) *
        cnst2;
    const double C12010 =
        (((3 * C12009) - ((C6013 * C12071) * cnst2)) - cnst2166) * p;
    const double C1174 =
        ((C11999 - ((C10063 * C12071) * cnst2)) + C12009) - (C12010 * cnst2);
    const double C2894 = cnst2151 + C1174;
    gz[28] += 3 * (C2894 + (zAB * C3260));
    const double C6230 =
        -(((C5282 * C11964) * cnst10) + ((C14232 * C17918) * cnst199));
    const double C17361 = C6230 * p;
    const double C4608 =
        ((C6200 * cnst0) - ((C6215 * C12067) * cnst2)) - (C17361 * cnst2);
    const double C12016 = C4614 * cnst0;
    const double C12065 = ((C16864 - ((C6013 * C11960) * cnst10)) -
                           ((C13023 * C16774) * cnst38)) *
                          p;
    const double cnst2194 =
        (((C12061 - ((C5855 * C12071) * cnst2)) - (C12065 * cnst2)) * p) *
        cnst2;
    const double C1360 =
        (((C3637 * cnst0) - ((C10330 * C12071) * cnst2)) + C12016) - cnst2194;
    const double C3080 = C1360 - C4608;
    gz[13] += 3 * (C3080 + (zAB * C2990));
    gz[53] += 3 * (C3080 + (yAB * C3128));
    gz[18] += 3 * (C3080 + (xAB * C3260));
    const double C10062 = -(((C9895 * C11964) * cnst10) + (C16726 * C16834));
    const double C12272 = C10062 * cnst0;
    const double C2862 = (C12272 - ((C10063 * C12067) * cnst2)) - cnst2194;
    const double C1190 = C2862 - C4395;
    gx[28] += 3 * (C1190 + (zAB * C1556));
    const double cnst2208 = ((C5692 * C12067) + C17366) * cnst2;
    const double C11996 = C4049 * cnst0;
    const double C9509 = -(((C3784 * C12071) + C12052) * cnst2);
    const double cnst2212 = C9509 * cnst0;
    const double C1072 =
        ((cnst2212 - ((C9785 * C12071) * cnst2)) + C11996) - C12082;
    const double C2792 = cnst2208 + C1072;
    gz[23] += 3 * (C2792 + (yAB * C3260));
    const double cnst2217 = C6171 * de;
    const double cnst2224 = C5147 * de;
    const double C3572 =
        (C12037 - ((cnst2224 + (C4523 * C12067)) * cnst2)) - (p * cnst1409);
    const double cnst2233 =
        ((-(((cnst2217 + (C5151 * C12067)) + (C4523 * p)) * cnst2)) * cnst0) -
        (((C4518 * de) + (C3572 * C12067)) * cnst2);
    const double cnst2235 = C5163 * de;
    const double C4944 = -(((C3380 * C11964) * cnst10) + (C16726 * C16785));
    const double C3573 = (C12038 - ((cnst2235 + (C3574 * C12067)) * cnst2)) -
                         ((C4944 * p) * cnst2);
    const double C1254 = (cnst2233 + C12012) - ((C3573 * p) * cnst2);
    const double cnst2248 = C5397 * de;
    const double C3765 = -(((cnst2248 + (C3784 * C12067)) + C12042) * cnst2);
    const double cnst2255 = C5412 * de;
    const double C3766 = (C11986 - ((cnst2255 + (C3767 * C12067)) * cnst2)) -
                         ((C4988 * p) * cnst2);
    const double cnst2264 =
        ((C3765 * cnst0) - (((C3761 * de) + (C3766 * C12067)) * cnst2)) +
        C11985;
    const double cnst2265 = C5427 * de;
    const double cnst2275 =
        (-(((C12611 * C11964) * cnst10) + ((C13266 * C16776) * cnst38))) *
        C16776;
    const double C12083 =
        ((C16909 - (((C4944 * C11964) * cnst10) + (cnst2275 * cnst38))) * p) *
        cnst2;
    const double cnst2281 =
        (((cnst1393 - ((cnst2265 + (C4988 * C12067)) * cnst2)) - C12083) * p) *
        cnst2;
    const double C954 = cnst2264 - cnst2281;
    const double C462 = C954 + (yAB * C1254);
    const double cnst2283 = C7748 * cnst2;
    const double C3494 = (C12155 - (C12067 * cnst2283)) - (C16724 * C12100);
    const double cnst2292 = (C6668 * p) * cnst2;
    const double C1262 =
        (((C3494 * cnst0) - (C12068 * cnst1349)) + C12012) - cnst2292;
    const double cnst2302 = (C12431 - C16809) * cnst50;
    const double C12885 = (3 * cnst2302) - (((C12799 * C11964) * cnst10) +
                                            ((C13350 * C16776) * cnst38));
    const double C12881 =
        ((3 * (C12427 - C17925)) * cnst50) -
        (((C12867 * C11964) * cnst10) + ((C13346 * C17918) * cnst199));
    const double C16859 = (C12881 * C16719) * cnst172;
    const double C5502 =
        (3 * cnst1410) - (((C3956 * C11964) * cnst10) + (C16726 * C16792));
    const double cnst2326 = ((C16859 - ((C5502 * C11960) * cnst10)) -
                             ((C12885 * C16774) * cnst38)) *
                            p;
    const double cnst2329 =
        ((((3 * C11985) - ((C5445 * C12068) * cnst2)) - (cnst2326 * cnst2)) *
         p) *
        cnst2;
    const double C963 =
        ((cnst1349 - ((C6668 * C12068) * cnst2)) + C11985) - cnst2329;
    const double C469 = C963 + (yAB * C1262);
    gx[9] += (1.5 * C462) - (1.5 * C469);
    const double C2130 = C1262 - C4518;
    const double C1833 = C963 - C3761;
    gy[5] += 3 * (C1833 + (yAB * C2130));
    const double C4612 =
        -(((cnst1992 + (C4794 * C12067)) + (C4614 * p)) * cnst2);
    const double cnst2341 = C6215 * de;
    const double cnst2351 =
        ((-(((C12374 * C11968) * cnst10) + (C16728 * cnst1915))) * C16776) *
        cnst38;
    const double C5135 = -(((C3670 * C11964) * cnst10) + cnst2351);
    const double C4613 = (C12021 - ((cnst2341 + (C4614 * C12067)) * cnst2)) -
                         ((C5135 * p) * cnst2);
    const double C1524 =
        (C12021 - ((((-cnst2143) * de) + (C4612 * C12067)) * cnst2)) -
        ((C4613 * p) * cnst2);
    const double cnst2365 =
        ((-cnst2208) * de) +
        ((-(((cnst2003 + (C4049 * C12067)) + C12050) * cnst2)) * C12067);
    const double cnst2368 = C5707 * de;
    const double cnst2378 = ((C16878 - ((C13294 * C11960) * cnst10)) -
                             ((C13633 * C16774) * cnst38)) *
                            C16774;
    const double cnst2385 =
        (-(((C13290 * C11960) * cnst10) + ((C13659 * C17917) * cnst199))) *
        C16719;
    const double cnst2390 =
        ((cnst2385 * cnst172) - ((C12675 * C11960) * cnst10)) -
        (cnst2378 * cnst38);
    const double cnst2395 = ((C4988 * C11968) * cnst10) +
                            (((cnst2390 + cnst2302) * C16777) * cnst38);
    const double C4051 = (C11996 - ((cnst2368 + (C5517 * C12067)) * cnst2)) -
                         (((-cnst2395) * p) * cnst2);
    const double C1056 = (C11996 - (cnst2365 * cnst2)) - ((C4051 * p) * cnst2);
    const double C714 = C1056 + (yAB * C1524);
    const double cnst2402 = (-(((C5270 * C12068) + C12055) * cnst2)) * cnst0;
    const double C12056 = C5605 * p;
    const double C6943 = (C12059 - (C12068 * cnst605)) - (C12056 * cnst2);
    const double C1532 =
        ((cnst2402 - (C12068 * cnst1308)) + C12021) - ((C6943 * p) * cnst2);
    const double C12058 =
        (-(((C5502 * C11968) * cnst10) + ((C12885 * C16777) * cnst38))) * p;
    const double cnst2427 =
        ((((3 * C11996) - ((C5605 * C12068) * cnst2)) - (C12058 * cnst2)) * p) *
        cnst2;
    const double C1064 =
        ((cnst1308 - ((C6943 * C12068) * cnst2)) + C11996) - cnst2427;
    const double C721 = C1064 + (yAB * C1532);
    gx[24] += (1.5 * C714) - (1.5 * C721);
    const double C2400 = cnst2143 + C1532;
    const double C1932 = cnst2208 + C1064;
    gy[20] += 3 * (C1932 + (yAB * C2400));
    const double cnst2437 =
        ((C4612 * cnst0) - (((C4608 * de) + (C4613 * C12067)) * cnst2)) +
        C12016;
    const double cnst2438 = C6230 * de;
    const double cnst2448 =
        ((-(((C5003 * C11964) * cnst10) + ((C12702 * C16776) * cnst38))) * p) *
        cnst2;
    const double cnst2450 =
        (((C12061 - ((cnst2438 + (C5135 * C12067)) * cnst2)) - cnst2448) * p) *
        cnst2;
    const double C1344 = cnst2437 - cnst2450;
    const double C504 = C1344 + (zAB * C1254);
    const double C16796 =
        (-(((C12867 * C11968) * cnst10) + ((C13346 * C17919) * cnst199))) *
        C16719;
    const double C16860 = C16796 * cnst172;
    const double C12054 = ((C16860 - ((C5605 * C11960) * cnst10)) -
                           ((C12957 * C16774) * cnst38)) *
                          p;
    const double cnst2473 =
        (((C12061 - ((C5517 * C12068) * cnst2)) - (C12054 * cnst2)) * p) *
        cnst2;
    const double C1352 =
        (((C3718 * cnst0) - ((C7488 * C12068) * cnst2)) + C12016) - cnst2473;
    const double C511 = C1352 + (zAB * C1262);
    gx[14] += (1.5 * C504) - (1.5 * C511);
    const double C588 = C1344 + (yAB * C1392);
    const double C595 = C1352 + (yAB * C1400);
    gx[54] += (1.5 * C588) - (1.5 * C595);
    const double C672 = C1344 + (xAB * C1524);
    const double C679 = C1352 + (xAB * C1532);
    gx[19] += (1.5 * C672) - (1.5 * C679);
    const double C2220 = C1352 - C4608;
    gy[10] += 3 * (C2220 + (zAB * C2130));
    gy[50] += 3 * (C2220 + (yAB * C2268));
    gy[15] += 3 * (C2220 + (xAB * C2400));
    const double C12129 = C6942 * cnst0;
    const double C8600 =
        -(((C5617 * C11968) * cnst10) + ((C12867 * C17919) * cnst199));
    const double C17368 = C8600 * p;
    const double C4095 =
        (C17369 - ((C5692 * C12068) * cnst2)) - (C17368 * cnst2);
    const double cnst2502 =
        ((C6959 * cnst2) - (((C4095 * de) + (C6960 * C12068)) * cnst2)) +
        C12129;
    const double cnst2504 = C8600 * de;
    const double cnst2509 = (C13904 - C16828) * cnst50;
    const double C14349 = ((C16871 - ((C14264 * C11964) * cnst10)) -
                           ((C14815 * C16776) * cnst38)) +
                          (3 * cnst2509);
    const double cnst2519 = (C6685 - C16820) * cnst50;
    const double C8356 =
        ((C16858 - ((C6852 * C11964) * cnst10)) - (C16726 * C16823)) +
        (3 * cnst2519);
    const double cnst2529 =
        ((-(((C8356 * C11968) * cnst10) + ((C14349 * C16777) * cnst38))) * p) *
        cnst2;
    const double cnst2530 =
        (((3 * C12129) - ((cnst2504 + (C8459 * C12068)) * cnst2)) - cnst2529) *
        p;
    const double C1916 = cnst2502 - (cnst2530 * cnst2);
    const double C723 = C1916 + (yAB * C2384);
    const double C1908 = (C12129 - ((C6943 * C12067) * cnst2)) - cnst2473;
    const double C716 = C1908 + (yAB * C2376);
    gy[24] += (1.5 * C716) - (1.5 * C723);
    const double C1080 = C1908 - C4095;
    gx[20] += 3 * (C1080 + (yAB * C1548));
    const double cnst2546 =
        ((-cnst2151) * de) +
        ((-(((cnst2048 + (C4336 * C12067)) + C12063) * cnst2)) * C12067);
    const double cnst2549 = C6040 * de;
    const double C16877 = (C13644 * C16719) * cnst172;
    const double cnst2559 = ((C16877 - ((C13322 * C11960) * cnst10)) -
                             ((C13648 * C16774) * cnst38)) *
                            C16774;
    const double cnst2566 =
        (((C13374 * C16719) * cnst172) - ((C12717 * C11960) * cnst10)) -
        (cnst2559 * cnst38);
    const double C5211 = -(((C5047 * C11964) * cnst10) +
                           (((cnst2566 + C16916) * C16776) * cnst38));
    const double C4338 = (C12009 - ((cnst2549 + (C5855 * C12067)) * cnst2)) -
                         ((C5211 * p) * cnst2);
    const double C1158 = (C12009 - (cnst2546 * cnst2)) - ((C4338 * p) * cnst2);
    const double C756 = C1158 + (zAB * C1524);
    const double C7035 = -(((C4164 * C12068) + C12062) * cnst2);
    const double cnst2579 = C7035 * cnst0;
    const double C1166 =
        ((cnst2579 - ((C7221 * C12068) * cnst2)) + C12009) -
        ((((cnst621 - ((C5561 * C12068) * cnst2)) - C12093) * p) * cnst2);
    const double C763 = C1166 + (zAB * C1532);
    gx[29] += (1.5 * C756) - (1.5 * C763);
    const double C2034 = cnst2151 + C1166;
    gy[25] += 3 * (C2034 + (zAB * C2400));
    const double cnst2594 = ((C5822 * C12068) + C17372) * cnst2;
    const double C12133 = C7037 * cnst0;
    const double C14524 = (3 * C16933) - (((C14321 * C11968) * cnst10) +
                                          ((C14870 * C16777) * cnst38));
    const double C8818 =
        (3 * C16929) - (((C7309 * C11968) * cnst10) + (C16728 * C16824));
    const double cnst2620 =
        ((-(((C8818 * C11960) * cnst10) + ((C14524 * C16774) * cnst38))) * p) *
        cnst2;
    const double C1974 =
        ((cnst535 - ((C9910 * C12071) * cnst2)) + C12133) -
        (((((3 * C12133) - ((C8761 * C12071) * cnst2)) - cnst2620) * p) *
         cnst2);
    const double C2853 = cnst2594 + C1974;
    gz[56] += 3 * (C2853 + (zAB * C3136));
    const double cnst2637 = ((C16863 - ((C8818 * C11964) * cnst10)) -
                             ((C14524 * C16776) * cnst38)) *
                            p;
    const double cnst2640 =
        ((((3 * C12142) - ((C8862 * C12071) * cnst2)) - (cnst2637 * cnst2)) *
         p) *
        cnst2;
    const double C2026 =
        ((cnst1543 - ((C9927 * C12071) * cnst2)) + C12142) - cnst2640;
    const double C2902 = C2026 - C4380;
    gz[26] += 3 * (C2902 + (zAB * C3268));
    const double cnst2644 = ((C5282 * C12068) + C17361) * cnst2;
    const double C12114 = C6575 * cnst0;
    const double C9184 = -(((C6311 * C12071) + C12162) * cnst2);
    const double cnst2648 = C9184 * cnst0;
    const double C1774 =
        ((cnst2648 - ((C9433 * C12071) * cnst2)) + C12114) - cnst772;
    const double C2650 = cnst2644 + C1774;
    gz[46] += 3 * (C2650 + (xAB * C3136));
    const double cnst2653 = C4925 * de;
    const double C6528 =
        (C12174 - ((cnst2224 + (C7401 * C12068)) * cnst2)) - (C16724 * C12118);
    const double cnst2668 =
        ((-(((cnst2653 + (C7748 * C12068)) + (C7401 * p)) * cnst2)) * cnst0) -
        (((C4564 * de) + (C6528 * C12068)) * cnst2);
    const double C8299 = -(((C6852 * C11960) * cnst10) + (C16722 * C16823));
    const double C6700 = (C12171 - ((cnst2255 + (C6669 * C12068)) * cnst2)) -
                         ((C8299 * p) * cnst2);
    const double C2114 = (cnst2668 + C12145) - ((C6700 * p) * cnst2);
    const double C6622 =
        -(((cnst1874 + (C7577 * C12068)) + (C7489 * p)) * cnst2);
    const double cnst2696 =
        ((-(((C13904 * C11968) * cnst10) + (C16728 * C16828))) * C16774) *
        cnst38;
    const double C8371 = -(((C6942 * C11960) * cnst10) + cnst2696);
    const double C7505 = (C12150 - ((cnst2341 + (C7489 * C12068)) * cnst2)) -
                         ((C8371 * p) * cnst2);
    const double cnst2705 =
        ((C6622 * cnst0) - (((C4656 * de) + (C7505 * C12068)) * cnst2)) +
        C12149;
    const double cnst2715 =
        ((-(((C8459 * C11960) * cnst10) + ((C14418 * C16774) * cnst38))) * p) *
        cnst2;
    const double cnst2716 =
        (((C12194 - ((cnst2368 + (C8371 * C12068)) * cnst2)) - cnst2715) * p) *
        cnst2;
    const double C2204 = cnst2705 - cnst2716;
    const double C513 = C2204 + (zAB * C2114);
    const double C16822 =
        (-(((C12607 * C11968) * cnst10) + ((C13262 * C17919) * cnst199))) *
        C16719;
    const double C16886 = C16822 * cnst172;
    const double C12168 = ((C16886 - ((C7866 * C11964) * cnst10)) -
                           ((C14168 * C16776) * cnst38)) *
                          p;
    const double C12077 =
        (((C12194 - ((C7998 * C12067) * cnst2)) - (C12168 * cnst2)) * p) *
        cnst2;
    const double C2196 =
        (((C7487 * cnst0) - ((C7488 * C12067) * cnst2)) + C12149) - C12077;
    const double C506 = C2196 + (zAB * C2106);
    gy[14] += (1.5 * C506) - (1.5 * C513);
    const double C2252 =
        (C12150 - ((((-cnst1529) * de) + (C6622 * C12068)) * cnst2)) -
        ((C7505 * p) * cnst2);
    const double C597 = C2204 + (yAB * C2252);
    const double C12160 = C7866 * p;
    const double C3686 = (C12179 - (C12067 * cnst564)) - (C12160 * cnst2);
    const double C2244 =
        ((cnst2402 - (C12067 * cnst1271)) + C12150) - ((C3686 * p) * cnst2);
    const double C590 = C2196 + (yAB * C2244);
    gy[54] += (1.5 * C590) - (1.5 * C597);
    const double C681 = C2204 + (xAB * C2384);
    const double C674 = C2196 + (xAB * C2376);
    gy[19] += (1.5 * C674) - (1.5 * C681);
    const double C1368 = C2196 - C4656;
    gx[10] += 3 * (C1368 + (zAB * C1278));
    const double C1416 = cnst1529 + C2244;
    gx[50] += 3 * (C1368 + (yAB * C1416));
    gx[15] += 3 * (C1368 + (xAB * C1548));
    const double C11981 = C3670 * cnst0;
    const double C5297 =
        -(((C4894 * C11968) * cnst10) + ((C12607 * C17919) * cnst199));
    const double C17357 = C5297 * p;
    const double C3664 =
        (C17362 - ((C5282 * C12067) * cnst2)) - (C17357 * cnst2);
    const double cnst2780 =
        ((C3668 * cnst2) - (((C3664 * de) + (C3669 * C12067)) * cnst2)) +
        C11981;
    const double cnst2782 = C5297 * de;
    const double C12626 = ((C16868 - ((C12611 * C11960) * cnst10)) -
                           ((C13266 * C16774) * cnst38)) +
                          ((3 * (C12374 - cnst1915)) * cnst50);
    const double C4898 =
        ((C16849 - ((C3380 * C11960) * cnst10)) - (C16722 * C16785)) +
        ((3 * (C3398 - cnst1115)) * cnst50);
    const double cnst2809 =
        ((-(((C4898 * C11968) * cnst10) + ((C12626 * C16777) * cnst38))) * p) *
        cnst2;
    const double cnst2810 =
        (((3 * C11981) - ((cnst2782 + (C5003 * C12067)) * cnst2)) - cnst2809) *
        p;
    const double C906 = cnst2780 - (cnst2810 * cnst2);
    const double C546 = C906 + (xAB * C1392);
    const double C914 = (C11981 - ((C3686 * C12068) * cnst2)) - C12077;
    const double C553 = C914 + (xAB * C1400);
    gx[49] += (1.5 * C546) - (1.5 * C553);
    const double C1782 = C914 - C3664;
    gy[45] += 3 * (C1782 + (xAB * C2268));
    const double C9695 = -(((C3956 * C12071) + C12056) * cnst2);
    const double C1843 =
        ((C10242 * cnst2) - ((C9509 * C12068) * cnst2)) - ((C9695 * p) * cnst2);
    const double C282 = C1940 + (zAB * C1843);
    const double C9168 = -(((C6294 * C12071) + C12160) * cnst2);
    const double C850 =
        ((C9247 * cnst2) - ((C9184 * C12067) * cnst2)) - ((C9168 * p) * cnst2);
    const double C161 = C946 + (zAB * C850);
    const double res9 = (1.5 * C161) - (1.5 * C282);
    gz[70] += res9;
    gx[71] += res9;
    gy[73] += res9;
    const double cnst2848 =
        ((-cnst2594) * de) +
        ((-(((cnst1934 + (C7037 * C12068)) + C12196) * cnst2)) * C12068);
    const double cnst2860 = ((C16877 - ((C14775 * C11964) * cnst10)) -
                             ((C15095 * C16776) * cnst38)) *
                            C16776;
    const double cnst2867 =
        (((C14906 * C16719) * cnst172) - ((C14404 * C11964) * cnst10)) -
        (cnst2860 * cnst38);
    const double C8386 = -(((C8415 * C11960) * cnst10) +
                           (((cnst2867 + C16933) * C16774) * cnst38));
    const double C7069 = (C12133 - ((cnst2549 + (C8704 * C12068)) * cnst2)) -
                         ((C8386 * p) * cnst2);
    const double C1965 = (C12133 - (cnst2848 * cnst2)) - ((C7069 * p) * cnst2);
    const double C639 = C1965 + (zAB * C2252);
    const double C1956 =
        ((cnst2579 - ((C4179 * C12067) * cnst2)) + C12133) -
        ((((cnst533 - ((C7910 * C12067) * cnst2)) - C12215) * p) * cnst2);
    const double C632 = C1956 + (zAB * C2244);
    gy[59] += (1.5 * C632) - (1.5 * C639);
    const double C1131 = cnst2594 + C1956;
    gx[55] += 3 * (C1131 + (zAB * C1416));
    const double cnst2888 = C4878 * de;
    const double C6342 =
        -(((cnst2888 + (C6311 * C12068)) + (C6482 * p)) * cnst2);
    const double C14141 = -(((C13904 * C11960) * cnst10) + (C16722 * C16828));
    const double C7851 =
        cnst2519 - (((C6669 * C11960) * cnst10) + ((C14141 * C16774) * cnst38));
    const double C6343 = (C12100 - ((cnst2235 + (C6482 * C12068)) * cnst2)) -
                         ((C7851 * p) * cnst2);
    const double cnst2912 =
        ((C6342 * cnst0) - (((C3617 * de) + (C6343 * C12068)) * cnst2)) +
        C12107;
    const double cnst2922 =
        (-(((C14264 * C11960) * cnst10) + ((C14815 * C16774) * cnst38))) *
        C16774;
    const double C12217 =
        ((C16930 - (((C8299 * C11960) * cnst10) + (cnst2922 * cnst38))) * p) *
        cnst2;
    const double C12204 =
        (((cnst1357 - ((cnst2265 + (C7851 * C12068)) * cnst2)) - C12217) * p) *
        cnst2;
    const double C1718 = cnst2912 - C12204;
    const double C429 = C1718 + (xAB * C2114);
    const double C14092 =
        ((3 * (C13850 - cnst800)) * cnst50) -
        (((C14078 * C11960) * cnst10) + ((C14721 * C16774) * cnst38));
    const double C12622 =
        ((3 * (C12367 - cnst1044)) * cnst50) -
        (((C12607 * C11960) * cnst10) + ((C13262 * C17917) * cnst199));
    const double C16850 = (C12622 * C16719) * cnst172;
    const double C7763 = ((3 * (C6311 - cnst561)) * cnst50) -
                         (((C6294 * C11960) * cnst10) + (C16722 * C16819));
    const double C12164 = ((C16850 - ((C7763 * C11964) * cnst10)) -
                           ((C14092 * C16776) * cnst38)) *
                          p;
    const double C12069 =
        ((((3 * C12107) - ((C7807 * C12067) * cnst2)) - (C12164 * cnst2)) * p) *
        cnst2;
    const double C1710 =
        ((cnst1349 - ((C3430 * C12067) * cnst2)) + C12107) - C12069;
    const double C422 = C1710 + (xAB * C2106);
    gy[4] += (1.5 * C422) - (1.5 * C429);
    const double C882 = C1710 - C3617;
    gx[0] += 3 * (C882 + (xAB * C1278));
    const double cnst2975 =
        ((-cnst2644) * de) +
        ((-(((cnst1885 + (C6575 * C12068)) + (C7998 * p)) * cnst2)) * C12068);
    const double cnst2987 =
        (-(((C14748 * C11960) * cnst10) + ((C15081 * C16774) * cnst38))) *
        C16774;
    const double cnst2992 =
        (cnst2509 - (((C14141 * C11960) * cnst10) + (cnst2987 * cnst38))) *
        C16777;
    const double C6592 =
        (C12114 - ((cnst2438 + (C7998 * C12068)) * cnst2)) -
        (((-(((C7851 * C11968) * cnst10) + (cnst2992 * cnst38))) * p) * cnst2);
    const double C1766 = (C12114 - (cnst2975 * cnst2)) - ((C6592 * p) * cnst2);
    const double C555 = C1766 + (xAB * C2252);
    const double C12166 =
        (-(((C7763 * C11968) * cnst10) + ((C14092 * C16777) * cnst38))) * p;
    const double cnst3014 =
        ((((3 * C12114) - ((C7866 * C12067) * cnst2)) - (C12166 * cnst2)) * p) *
        cnst2;
    const double C1758 =
        ((cnst1271 - ((C3686 * C12067) * cnst2)) + C12114) - cnst3014;
    const double C548 = C1758 + (xAB * C2244);
    gy[49] += (1.5 * C548) - (1.5 * C555);
    const double C930 = cnst2644 + C1758;
    gx[45] += 3 * (C930 + (xAB * C1416));
    const double cnst3020 = ((C5412 * C12071) + C17366) * cnst2;
    const double C12248 = C9511 * cnst0;
    const double C15790 =
        ((3 * (C15348 - C16839)) * cnst50) -
        (((C15705 * C11964) * cnst10) + ((C16254 * C16776) * cnst38));
    const double C11198 =
        (3 * cnst137) - (((C9694 * C11964) * cnst10) + (C16726 * C16835));
    const double cnst3047 =
        ((-(((C11198 * C11960) * cnst10) + ((C15790 * C16774) * cnst38))) * p) *
        cnst2;
    const double cnst3048 =
        ((((3 * C12248) - ((C11141 * C12068) * cnst2)) - cnst3047) * p) * cnst2;
    const double C2667 =
        ((C12111 - ((C6733 * C12068) * cnst2)) + C12248) - cnst3048;
    const double C1851 = cnst3020 + C2667;
    gy[6] += 3 * (C1851 + (yAB * C2146));
    const double C718 = C2760 + (yAB * C3228);
    const double C12321 = ((C16859 - ((C11198 * C11968) * cnst10)) -
                           ((C15790 * C16777) * cnst38)) *
                          p;
    const double C12211 =
        ((((3 * C12259) - ((C11301 * C12068) * cnst2)) - (C12321 * cnst2)) *
         p) *
        cnst2;
    const double C2768 =
        ((cnst1543 - ((C6750 * C12068) * cnst2)) + C12259) - C12211;
    const double C725 = C2768 + (yAB * C3236);
    gz[24] += (1.5 * C718) - (1.5 * C725);
    const double C1948 = C2768 - C4111;
    gy[21] += 3 * (C1948 + (yAB * C2416));
    const double cnst3071 = ((C5163 * C12071) + C17361) * cnst2;
    const double C12237 = C9324 * cnst0;
    const double C2570 =
        ((cnst2648 - ((C6465 * C12068) * cnst2)) + C12237) - C12206;
    const double C1750 = cnst3071 + C2570;
    gy[1] += 3 * (C1750 + (xAB * C2146));
    const double C473 = C2667 + (yAB * C2966);
    const double C2658 =
        ((cnst2212 - ((C3832 * C12067) * cnst2)) + C12248) -
        ((((cnst104 - ((C10693 * C12067) * cnst2)) - C12343) * p) * cnst2);
    const double C466 = C2658 + (yAB * C2958);
    gz[9] += (1.5 * C466) - (1.5 * C473);
    const double C990 = cnst3020 + C2658;
    gx[8] += 3 * (C990 + (yAB * C1286));
    const double C431 = C2570 + (xAB * C2966);
    const double C15536 =
        ((3 * (C15294 - cnst927)) * cnst50) -
        (((C15522 * C11960) * cnst10) + ((C16160 * C16774) * cnst38));
    const double C10605 = ((3 * (C9153 - cnst131)) * cnst50) -
                          (((C9136 * C11960) * cnst10) + (C16722 * C16832));
    const double cnst3119 =
        ((-(((C10605 * C11964) * cnst10) + ((C15536 * C16776) * cnst38))) * p) *
        cnst2;
    const double cnst3120 =
        ((((3 * C12237) - ((C10649 * C12067) * cnst2)) - cnst3119) * p) * cnst2;
    const double C2562 =
        ((C11978 - ((C3556 * C12067) * cnst2)) + C12237) - cnst3120;
    const double C424 = C2562 + (xAB * C2958);
    gz[4] += (1.5 * C424) - (1.5 * C431);
    const double C890 = cnst3071 + C2562;
    gx[3] += 3 * (C890 + (xAB * C1286));
    const double C557 = C2618 + (xAB * C3104);
    const double C12296 = ((C16850 - ((C10605 * C11968) * cnst10)) -
                           ((C15536 * C16777) * cnst38)) *
                          p;
    const double C12072 =
        ((((3 * C12244) - ((C10708 * C12067) * cnst2)) - (C12296 * cnst2)) *
         p) *
        cnst2;
    const double C2610 =
        ((cnst1003 - ((C3462 * C12067) * cnst2)) + C12244) - C12072;
    const double C550 = C2610 + (xAB * C3096);
    gz[49] += (1.5 * C550) - (1.5 * C557);
    const double C938 = C2610 - C3731;
    gx[48] += 3 * (C938 + (xAB * C1424));
    const double C3461 =
        (cnst2097 - ((C9153 * C12067) * cnst2)) - (C16724 * C12229);
    const double C11979 = C3461 * cnst0;
    const double C922 =
        ((C11979 - ((C3462 * C12071) * cnst2)) + C11981) - cnst1164;
    const double C2642 = C922 - C3664;
    gz[48] += 3 * (C2642 + (xAB * C3128));
    const double cnst3158 =
        ((C3572 * cnst2) - (((C3568 * de) + (C3573 * C12067)) * cnst2)) +
        C11974;
    const double cnst3160 = C5178 * de;
    const double cnst3170 =
        ((-(((C4898 * C11964) * cnst10) + ((C12626 * C16776) * cnst38))) * p) *
        cnst2;
    const double cnst3171 =
        (((3 * C11974) - ((cnst3160 + (C4944 * C12067)) * cnst2)) - cnst3170) *
        p;
    const double C858 = cnst3158 - (cnst3171 * cnst2);
    const double C420 = C858 + (xAB * C1254);
    const double C3429 =
        (cnst2283 - ((C6311 * C12067) * cnst2)) - (C16724 * C12099);
    const double cnst3179 = C3429 * cnst0;
    const double C866 =
        ((cnst3179 - ((C3430 * C12068) * cnst2)) + C11974) - cnst1462;
    const double C427 = C866 + (xAB * C1262);
    gx[4] += (1.5 * C420) - (1.5 * C427);
    const double C1734 = C866 - C3568;
    gy[0] += 3 * (C1734 + (xAB * C2130));
    const double C1924 =
        ((C12124 - ((C6750 * C12071) * cnst2)) + C12129) - cnst1650;
    const double C2800 = C1924 - C4095;
    gz[21] += 3 * (C2800 + (yAB * C3268));
    const double cnst3191 = std::sqrt(3);
    const double C9385 =
        -(((cnst2224 + (C10243 * C12071)) + (C10331 * p)) * cnst2);
    const double C16505 =
        (C16879 - ((C16422 * C11968) * cnst10)) - (C16728 * C16841);
    const double cnst3212 = (C16505 * C12369) * cnst38;
    const double cnst3219 =
        (((C16499 * C16719) * cnst172) - ((C16106 * C11968) * cnst10)) -
        (C16728 * cnst3212);
    const double C16214 = cnst3219 + C16943;
    const double C16838 = (C16214 * C12369) * cnst38;
    const double C15845 = -(((C15402 * C11964) * cnst10) + (C16726 * C16838));
    const double C11544 =
        -(((C10062 * C11960) * cnst10) + ((C15845 * C16774) * cnst38));
    const double C10272 = (C12275 - ((cnst2341 + (C10331 * C12071)) * cnst2)) -
                          ((C11544 * p) * cnst2);
    const double C2974 =
        (C12275 - ((((-cnst1712) * de) + (C9385 * C12071)) * cnst2)) -
        ((C10272 * p) * cnst2);
    const double cnst3236 =
        ((C9385 * cnst0) - (((C4671 * de) + (C10272 * C12071)) * cnst2)) +
        C12279;
    const double cnst3248 = ((C16881 - ((C16593 * C11968) * cnst10)) -
                             ((C16683 * C16777) * cnst38)) *
                            C16777;
    const double cnst3255 =
        (((C16656 * C16719) * cnst172) - ((C16505 * C11968) * cnst10)) -
        (cnst3248 * cnst38);
    const double C16533 = cnst3255 + C16944;
    const double C16309 = ((C16877 - ((C16214 * C11968) * cnst10)) -
                           ((C16533 * C16777) * cnst38)) +
                          ((C16106 - cnst3212) * cnst10);
    const double C15762 =
        ((C16870 - ((C15402 * C11968) * cnst10)) - (C16728 * C16838)) +
        ((C15416 - cnst1569) * cnst10);
    const double C15925 =
        -(((C15762 * C11964) * cnst10) + ((C16309 * C16776) * cnst38));
    const double C10151 =
        ((C16845 - ((C9895 * C11968) * cnst10)) - (C16728 * C16834)) +
        ((C10971 - cnst1000) * cnst10);
    const double C16836 = (C15762 * C12369) * cnst38;
    const double C11702 = -(((C10151 * C11964) * cnst10) + (C16726 * C16836));
    const double cnst3290 =
        ((-(((C11702 * C11960) * cnst10) + ((C15925 * C16774) * cnst38))) * p) *
        cnst2;
    const double cnst3291 =
        (((C12324 - ((cnst2549 + (C11544 * C12071)) * cnst2)) - cnst3290) * p) *
        cnst2;
    const double C3064 = cnst3236 - cnst3291;
    const double cnst3293 = 0.5 * cnst3191;
    gz[12] += (cnst3191 * (C3064 + (zAB * C2974))) -
              ((cnst3293 * C515) + (cnst3293 * C508));
    const double C9480 =
        (C12304 - ((cnst1874 + (C10419 * C12071)) * cnst2)) - (C16724 * C12263);
    const double cnst3310 =
        ((-(((cnst2653 + (C10590 * C12071)) + (C10419 * p)) * cnst2)) * cnst0) -
        (((C4761 * de) + (C9480 * C12071)) * cnst2);
    const double C11601 = -(((C10151 * C11960) * cnst10) + (C16722 * C16836));
    const double C9942 = (C12309 - ((cnst1934 + (C9879 * C12071)) * cnst2)) -
                         ((C11601 * p) * cnst2);
    const double C3112 = (cnst3310 + C12280) - ((C9942 * p) * cnst2);
    gz[52] += (cnst3191 * (C3064 + (yAB * C3112))) -
              ((cnst3293 * C599) + (cnst3293 * C592));
    const double C9862 =
        (C12300 - ((cnst1992 + (C10505 * C12071)) * cnst2)) - (C16724 * C12272);
    const double cnst3340 =
        ((-(((cnst2217 + (C10855 * C12071)) + (C10505 * p)) * cnst2)) * cnst0) -
        (((C4849 * de) + (C9862 * C12071)) * cnst2);
    const double C10047 = (C12322 - ((cnst2048 + (C10062 * C12071)) * cnst2)) -
                          ((C11702 * p) * cnst2);
    const double C3244 = (cnst3340 + C12284) - ((C10047 * p) * cnst2);
    gz[17] += (cnst3191 * (C3064 + (xAB * C3244))) -
              ((cnst3293 * C683) + (cnst3293 * C676));
    gx[57] += (cnst3191 * (C1122 + (zAB * C1408))) -
              ((cnst3293 * C637) + (cnst3293 * C630));
    gy[27] += (cnst3191 * (C2026 + (zAB * C2392))) -
              ((cnst3293 * C765) + (cnst3293 * C758));
    gx[7] += (cnst3191 * (C972 + (yAB * C1270))) -
             ((cnst3293 * C469) + (cnst3293 * C462));
    const double C119 = C898 + (yAB * C850);
    const double C1892 =
        ((3 * cnst2212) - ((C9695 * C12068) * cnst2)) -
        (((-(((C5502 * C12071) + C12058) * cnst2)) * p) * cnst2);
    const double C240 = C1892 + (yAB * C1843);
    const double res10 = (1.5 * C119) - (1.5 * C240);
    gz[65] += res10;
    gx[66] += res10;
    gy[68] += res10;
    gx[22] += (cnst3191 * (C1072 + (yAB * C1540))) -
              ((cnst3293 * C721) + (cnst3293 * C714));
    gx[12] += (cnst3191 * (C1360 + (zAB * C1270))) -
              ((cnst3293 * C511) + (cnst3293 * C504));
    gx[52] += (cnst3191 * (C1360 + (yAB * C1408))) -
              ((cnst3293 * C595) + (cnst3293 * C588));
    gx[17] += (cnst3191 * (C1360 + (xAB * C1540))) -
              ((cnst3293 * C679) + (cnst3293 * C672));
    gy[22] += (cnst3191 * (C1924 + (yAB * C2392))) -
              ((cnst3293 * C723) + (cnst3293 * C716));
    const double C3393 =
        ((C4925 * cnst2) - ((C4878 * C12067) * cnst2)) - ((C4894 * p) * cnst2);
    const double C11963 = C3398 * cnst0;
    const double C823 = (C11963 - ((C3461 * C12071) * cnst2)) - C12073;
    const double C2545 = C823 - C3393;
    const double C116 = C2594 + (yAB * C2545);
    const double cnst3419 = ((C5397 * C12067) + C17364) * cnst2;
    const double C973 = (C11986 - ((C9509 * C12071) * cnst2)) - C12080;
    const double C2695 = cnst3419 + C973;
    const double C3952 = -(((C5617 * C12067) + C17365) * cnst2);
    const double C1024 = (C11994 - ((C9695 * C12071) * cnst2)) - C12081;
    const double C242 = (yAB * C2695) - (C3952 - C1024);
    gz[68] += (1.5 * C116) - (1.5 * C242);
    gx[27] += (cnst3191 * (C1174 + (zAB * C1540))) -
              ((cnst3293 * C763) + (cnst3293 * C756));
    gy[12] += (cnst3191 * (C2212 + (zAB * C2122))) -
              ((cnst3293 * C513) + (cnst3293 * C506));
    gy[52] += (cnst3191 * (C2212 + (yAB * C2260))) -
              ((cnst3293 * C597) + (cnst3293 * C590));
    gy[17] += (cnst3191 * (C2212 + (xAB * C2392))) -
              ((cnst3293 * C681) + (cnst3293 * C674));
    gx[47] += (cnst3191 * (C922 + (xAB * C1408))) -
              ((cnst3293 * C553) + (cnst3293 * C546));
    const double C6853 =
        ((3 * C11986) - ((C3956 * C12068) * cnst2)) - ((C5502 * p) * cnst2);
    const double C964 =
        (((C7400 * cnst2) - ((C6667 * C12068) * cnst2)) + C11986) -
        ((C6853 * p) * cnst2);
    const double C1834 = cnst3419 + C964;
    const double C275 = C1932 + (zAB * C1834);
    const double C814 = (C11963 - ((C3429 * C12068) * cnst2)) - C12070;
    const double C1684 = C814 - C3393;
    const double C149 = C1782 + (zAB * C1684);
    gy[70] += (1.5 * C149) - (1.5 * C275);
    const double C3876 =
        ((C6171 * cnst2) - ((C5397 * C12068) * cnst2)) - ((C5617 * p) * cnst2);
    const double C12119 = C6685 * cnst0;
    const double C1825 = (C12119 - ((C6749 * C12071) * cnst2)) - C12210;
    const double C2704 = C1825 - C3876;
    const double C207 = C2703 + (xAB * C2704);
    const double cnst3490 = ((C4878 * C12068) + C17354) * cnst2;
    const double C1675 = (C12100 - ((C9184 * C12071) * cnst2)) - cnst593;
    const double C2554 = cnst3490 + C1675;
    const double cnst3497 = ((C4894 * C12068) + C17353) * cnst2;
    const double C3474 = -cnst3497;
    const double C1674 = (C12099 - ((C9168 * C12071) * cnst2)) - cnst836;
    const double C81 = (xAB * C2554) - (C3474 - C1674);
    gz[61] += (1.5 * C81) - (1.5 * C207);
    const double C2836 = -(((C9877 * C12068) + C12008) * cnst2);
    const double C10152 =
        ((3 * C12001) - ((C4428 * C12071) * cnst2)) - ((C5969 * p) * cnst2);
    const double res11 =
        (cnst3191 * ((zAB * C2836) - (((C10152 * C12068) + C12010) * cnst2))) -
        ((cnst3293 * C282) + (cnst3293 * C161));
    gx[41] += res11;
    gy[43] += res11;
    gz[40] += res11;
    gy[57] += (cnst3191 * (C1974 + (zAB * C2260))) -
              ((cnst3293 * C639) + (cnst3293 * C632));
    gy[2] += (cnst3191 * (C1726 + (xAB * C2122))) -
             ((cnst3293 * C429) + (cnst3293 * C422));
    const double C1807 = (C12119 - ((C6667 * C12067) * cnst2)) - cnst2292;
    const double C982 = C1807 - C3876;
    const double C8498 = (3 * cnst1209) - (((C5617 * C11964) * cnst10) +
                                           ((C12867 * C17918) * cnst199));
    const double C4000 =
        ((3 * C17383) - ((C5617 * C12068) * cnst2)) - ((C8498 * p) * cnst2);
    const double C12127 = C6852 * cnst0;
    const double C1860 = (C12127 - ((C6853 * C12067) * cnst2)) - cnst2329;
    const double C231 = (yAB * C982) - (C4000 - C1860);
    const double C3413 =
        ((3 * C12100) - ((C6294 * C12067) * cnst2)) - ((C7763 * p) * cnst2);
    const double C1657 =
        (((C3494 * cnst2) - ((C3429 * C12067) * cnst2)) + C12100) -
        ((C3413 * p) * cnst2);
    const double C832 = cnst3490 + C1657;
    const double C105 = C882 + (yAB * C832);
    gx[65] += (1.5 * C105) - (1.5 * C231);
    const double C191 = C1833 + (xAB * C1834);
    const double C4910 =
        ((3 * (C4878 - cnst1186)) * cnst50) -
        (((C4894 * C11960) * cnst10) + ((C12607 * C17917) * cnst199));
    const double C3373 =
        ((3 * C17380) - ((C4894 * C12067) * cnst2)) - ((C4910 * p) * cnst2);
    const double C11962 = C3380 * cnst0;
    const double C813 = (C11962 - ((C3413 * C12068) * cnst2)) - C12069;
    const double C65 = (C813 - C3373) + (xAB * C1684);
    gy[60] += (1.5 * C65) - (1.5 * C191);
    const double C198 = C1842 + (xAB * C1843);
    const double C849 =
        ((3 * cnst2648) - ((C9168 * C12067) * cnst2)) -
        (((-(((C7763 * C12071) + C12166) * cnst2)) * p) * cnst2);
    const double C77 = C849 + (xAB * C850);
    const double res12 = (1.5 * C77) - (1.5 * C198);
    gz[60] += res12;
    gy[63] += res12;
    gx[61] += res12;
    gy[47] += (cnst3191 * (C1774 + (xAB * C2260))) -
              ((cnst3293 * C555) + (cnst3293 * C548));
    const double C273 = C1080 + (zAB * C982);
    const double C147 = C930 + (zAB * C832);
    gx[70] += (1.5 * C147) - (1.5 * C273);
    const double C189 = C981 + (xAB * C982);
    const double C7778 = (4 * C16928) - (((C7763 * C11960) * cnst10) +
                                         ((C14092 * C16774) * cnst38));
    const double cnst3629 =
        (((4 * C12099) - ((C7763 * C12067) * cnst2)) - ((C7778 * p) * cnst2)) *
        p;
    const double C1656 =
        (((3 * cnst3179) - ((C3413 * C12067) * cnst2)) + C12099) -
        (cnst3629 * cnst2);
    const double C63 = (cnst3497 + C1656) + (xAB * C832);
    gx[60] += (1.5 * C63) - (1.5 * C189);
    const double C9591 =
        -(((cnst2248 + (C9527 * C12071)) + (C9784 * p)) * cnst2);
    const double C16938 = (C9895 - C16834) * cnst50;
    const double C11257 =
        C16938 - (((C10062 * C11964) * cnst10) + ((C15845 * C16776) * cnst38));
    const double C9592 = (C12249 - ((cnst2003 + (C9784 * C12071)) * cnst2)) -
                         ((C11257 * p) * cnst2);
    const double cnst3651 =
        ((C9591 * cnst0) - (((C4111 * de) + (C9592 * C12071)) * cnst2)) +
        C12259;
    const double C16940 = (C10151 - C16836) * cnst50;
    const double C12323 = (C16940 - (((C11702 * C11964) * cnst10) +
                                     ((C15925 * C16776) * cnst38))) *
                          p;
    const double C12260 =
        ((cnst1583 - ((cnst2058 + (C11257 * C12071)) * cnst2)) -
         (C12323 * cnst2)) *
        p;
    const double C2776 = cnst3651 - (C12260 * cnst2);
    gz[22] += (cnst3191 * (C2776 + (yAB * C3244))) -
              ((cnst3293 * C725) + (cnst3293 * C718));
    const double cnst3667 = ((C4878 * C12071) + C17358) * cnst2;
    const double C2518 = (C12230 - ((C9184 * C12068) * cnst2)) - cnst163;
    const double C1702 = cnst3667 + C2518;
    const double C163 = C1798 + (zAB * C1702);
    const double cnst3675 = ((C5397 * C12071) + C17367) * cnst2;
    const double C6837 =
        ((3 * C12249) - ((C9694 * C12068) * cnst2)) - ((C11198 * p) * cnst2);
    const double C2668 =
        (((C6836 * cnst2) - ((C6749 * C12068) * cnst2)) + C12249) -
        ((C6837 * p) * cnst2);
    const double C1852 = cnst3675 + C2668;
    const double C289 = C1948 + (zAB * C1852);
    gy[71] += (1.5 * C163) - (1.5 * C289);
    const double C123 = C2602 + (yAB * C2554);
    const double C1876 = (C12127 - ((C6837 * C12071) * cnst2)) - C12211;
    const double C249 = (C1876 - C4000) + (yAB * C2704);
    gz[66] += (1.5 * C123) - (1.5 * C249);
    const double cnst3701 = ((C5617 * C12071) + C17368) * cnst2;
    const double C11344 = (4 * C16939) - (((C11198 * C11964) * cnst10) +
                                          ((C15790 * C16776) * cnst38));
    const double cnst3719 = (((4 * C12257) - ((C11198 * C12068) * cnst2)) -
                             ((C11344 * p) * cnst2)) *
                            p;
    const double C2720 =
        (((3 * C12124) - ((C6837 * C12068) * cnst2)) + C12257) -
        (cnst3719 * cnst2);
    const double C247 = (cnst3701 + C2720) + (yAB * C1852);
    const double C121 = C1750 + (yAB * C1702);
    gy[66] += (1.5 * C121) - (1.5 * C247);
    const double C205 = C1851 + (xAB * C1852);
    const double cnst3729 = ((C4894 * C12071) + C17357) * cnst2;
    const double C3506 = -cnst3729;
    const double C2517 = (C12229 - ((C9168 * C12068) * cnst2)) - cnst962;
    const double C79 = (xAB * C1702) - (C3506 - C2517);
    gy[61] += (1.5 * C79) - (1.5 * C205);
    const double cnst3742 =
        ((-cnst3020) * de) +
        ((-(((cnst2255 + (C9511 * C12071)) + (C11213 * p)) * cnst2)) * C12071);
    const double C16942 = (C15402 - C16838) * cnst50;
    const double cnst3754 =
        (-(((C16214 * C11964) * cnst10) + ((C16533 * C16776) * cnst38))) *
        C16776;
    const double cnst3760 =
        ((C16942 - (((C15845 * C11964) * cnst10) + (cnst3754 * cnst38))) *
         C16774) *
        cnst38;
    const double C9576 =
        (C12248 - ((cnst2368 + (C11213 * C12071)) * cnst2)) -
        (((-(((C11257 * C11960) * cnst10) + cnst3760)) * p) * cnst2);
    const double C2676 = (C12248 - (cnst3742 * cnst2)) - ((C9576 * p) * cnst2);
    gz[7] += (cnst3191 * (C2676 + (yAB * C2974))) -
             ((cnst3293 * C473) + (cnst3293 * C466));
    const double cnst3775 =
        ((-cnst3071) * de) +
        ((-(((cnst2235 + (C9324 * C12071)) + (C10840 * p)) * cnst2)) * C12071);
    const double cnst3787 =
        (-(((C16214 * C11960) * cnst10) + ((C16533 * C16774) * cnst38))) *
        C16774;
    const double C15625 = -(((C15402 * C11960) * cnst10) + (C16722 * C16838));
    const double cnst3797 =
        ((C16942 - (((C15625 * C11960) * cnst10) + (cnst3787 * cnst38))) *
         C16776) *
        cnst38;
    const double C10752 =
        C16938 - (((C9879 * C11960) * cnst10) + ((C15625 * C16774) * cnst38));
    const double C9355 =
        (C12237 - ((cnst2438 + (C10840 * C12071)) * cnst2)) -
        (((-(((C10752 * C11964) * cnst10) + cnst3797)) * p) * cnst2);
    const double C2578 = (C12237 - (cnst3775 * cnst2)) - ((C9355 * p) * cnst2);
    gz[2] += (cnst3191 * (C2578 + (xAB * C2974))) -
             ((cnst3293 * C431) + (cnst3293 * C424));
    const double C2659 =
        (C12249 - ((C9509 * C12067) * cnst2)) - ((C3832 * p) * cnst2);
    const double C991 = cnst3675 + C2659;
    const double C4015 = -cnst3701;
    const double C2712 =
        (C12257 - ((C9695 * C12067) * cnst2)) -
        ((((C12257 - ((C11141 * C12067) * cnst2)) - C12347) * p) * cnst2);
    const double C238 = (yAB * C991) - (C4015 - C2712);
    const double C3445 =
        ((3 * C12230) - ((C9136 * C12067) * cnst2)) - ((C10605 * p) * cnst2);
    const double C2509 =
        (((C3526 * cnst2) - ((C3461 * C12067) * cnst2)) + C12230) -
        ((C3445 * p) * cnst2);
    const double C841 = cnst3667 + C2509;
    const double C112 = C890 + (yAB * C841);
    gx[68] += (1.5 * C112) - (1.5 * C238);
    const double C9216 =
        -(((cnst2888 + (C9153 * C12071)) + (C9417 * p)) * cnst2);
    const double C9217 = (C12230 - ((cnst1885 + (C9417 * C12071)) * cnst2)) -
                         ((C10752 * p) * cnst2);
    const double cnst3853 =
        ((C9216 * cnst0) - (((C3731 * de) + (C9217 * C12071)) * cnst2)) +
        C12244;
    const double cnst3863 =
        (-(((C15762 * C11960) * cnst10) + ((C16309 * C16774) * cnst38))) *
        C16774;
    const double C12350 =
        ((C16940 - (((C11601 * C11960) * cnst10) + (cnst3863 * cnst38))) * p) *
        cnst2;
    const double C12338 =
        (((cnst1025 - ((cnst1944 + (C10752 * C12071)) * cnst2)) - C12350) * p) *
        cnst2;
    const double C2626 = cnst3853 - C12338;
    gz[47] += (cnst3191 * (C2626 + (xAB * C3112))) -
              ((cnst3293 * C557) + (cnst3293 * C550));
    const double C280 = C1088 + (zAB * C991);
    const double C154 = C938 + (zAB * C841);
    gx[73] += (1.5 * C154) - (1.5 * C280);
    const double C200 = C2694 + (xAB * C2695);
    const double C822 = (C11962 - ((C3445 * C12071) * cnst2)) - C12072;
    const double C74 = (C822 - C3373) + (xAB * C2545);
    gz[63] += (1.5 * C74) - (1.5 * C200);
    const double C196 = C990 + (xAB * C991);
    const double C10620 = (4 * C16937) - (((C10605 * C11960) * cnst10) +
                                          ((C15536 * C16774) * cnst38));
    const double cnst3903 = (((4 * C12229) - ((C10605 * C12067) * cnst2)) -
                             ((C10620 * p) * cnst2)) *
                            p;
    const double C2508 =
        (((3 * C11979) - ((C3445 * C12067) * cnst2)) + C12229) -
        (cnst3903 * cnst2);
    const double C70 = (cnst3729 + C2508) + (xAB * C841);
    gx[63] += (1.5 * C70) - (1.5 * C196);
    const double C284 = C2792 + (zAB * C2695);
    const double C158 = C2642 + (zAB * C2545);
    gz[73] += (1.5 * C158) - (1.5 * C284);
    const double C641 = C2817 + (zAB * C3104);
    const double C2808 = C4272 + C1140;
    const double C634 = C2808 + (zAB * C3096);
    gz[59] += (1.5 * C634) - (1.5 * C641);
    gx[2] += (cnst3191 * (C874 + (xAB * C1270))) -
             ((cnst3293 * C427) + (cnst3293 * C420));
    const double C5650 = (4 * C16911) - (((C5502 * C11964) * cnst10) +
                                         ((C12885 * C16776) * cnst38));
    const double cnst3937 =
        (((4 * C11994) - ((C5502 * C12068) * cnst2)) - ((C5650 * p) * cnst2)) *
        p;
    const double C1016 =
        (((3 * cnst1370) - ((C6853 * C12068) * cnst2)) + C11994) -
        (cnst3937 * cnst2);
    const double C233 = (yAB * C1834) - (C3952 - C1016);
    const double C107 = C1734 + (yAB * C1684);
    gy[65] += (1.5 * C107) - (1.5 * C233);
    const double cnst3950 = C5632 * de;
    const double cnst3961 =
        ((-(((C8356 * C11960) * cnst10) + ((C14349 * C16774) * cnst38))) * p) *
        cnst2;
    const double C12120 =
        (((3 * C12118) - ((cnst3950 + (C8299 * C12068)) * cnst2)) - cnst3961) *
        p;
    const double C1815 =
        (((C6528 * cnst2) - ((cnst1392 + (C6700 * C12068)) * cnst2)) + C12118) -
        (C12120 * cnst2);
    const double C471 = C1815 + (yAB * C2114);
    const double C1806 = C3861 + C981;
    const double C464 = C1806 + (yAB * C2106);
    gy[9] += (1.5 * C464) - (1.5 * C471);
    const double C165 = C2650 + (zAB * C2554);
    const double C291 = C2800 + (zAB * C2704);
    gz[71] += (1.5 * C165) - (1.5 * C291);
    const double C760 = C2862 + (zAB * C3228);
    const double C2870 = C4395 + C2050;
    const double C767 = C2870 + (zAB * C3236);
    gz[29] += (1.5 * C760) - (1.5 * C767);
    const double res13 = (cnst3191 * (C2886 + (yAB * C2836))) -
                         ((cnst3293 * C240) + (cnst3293 * C119));
    gz[35] += res13;
    gx[36] += res13;
    gy[38] += res13;
    const double cnst3981 = ((C5807 * C12067) + C17371) * cnst2;
    const double C1123 =
        (((C10418 * cnst2) - ((C9877 * C12071) * cnst2)) + C12001) -
        ((C10152 * p) * cnst2);
    const double C2845 = cnst3981 + C1123;
    gz[38] += (cnst3191 * (C2894 + (yAB * C2845))) -
              ((cnst3293 * C242) + (cnst3293 * C116));
    const double C259 = C1064 + (zAB * C964);
    const double C955 =
        (C11986 - ((((-cnst3419) * de) + (C3765 * C12067)) * cnst2)) -
        ((C3766 * p) * cnst2);
    const double C252 = C1056 + (zAB * C955);
    const double cnst4010 =
        ((C12022 - ((cnst2653 + (C4882 * C12067)) * cnst2)) -
         (C16724 * C11963)) *
        cnst2;
    const double C3378 =
        ((C4882 * cnst2) - ((cnst2888 + (C3398 * C12067)) * cnst2)) -
        (C16724 * C11962);
    const double cnst4024 = C4894 * de;
    const double C3379 =
        ((3 * C11963) - ((cnst4024 + (C3380 * C12067)) * cnst2)) -
        ((C4898 * p) * cnst2);
    const double C805 =
        ((cnst4010 - (((C3393 * de) + (C3378 * C12067)) * cnst2)) + C11963) -
        ((C3379 * p) * cnst2);
    const double C126 = C906 + (zAB * C805);
    const double C133 = C914 + (zAB * C814);
    gx[74] += (((0.75 * C126) - (0.75 * C133)) - (0.75 * C252)) + (0.75 * C259);
    const double C1114 =
        (C12001 - ((C7035 * C12068) * cnst2)) - ((C7221 * p) * cnst2);
    const double C1984 = cnst3981 + C1114;
    const double C4424 = -(((C6084 * C12067) + C17374) * cnst2);
    const double C7310 = -(((C4428 * C12068) + C12066) * cnst2);
    const double C1214 =
        (C12011 - ((C7310 * C12068) * cnst2)) -
        ((((C12011 - ((C6013 * C12068) * cnst2)) - C12094) * p) * cnst2);
    gy[40] += (cnst3191 * ((zAB * C1984) - (C4424 - C1214))) -
              ((cnst3293 * C275) + (cnst3293 * C149));
    const double cnst4066 = ((C5807 * C12068) + C17373) * cnst2;
    const double C10168 =
        ((3 * C12134) - ((C7309 * C12071) * cnst2)) - ((C8818 * p) * cnst2);
    const double C1975 =
        (((C10462 * cnst2) - ((C9926 * C12071) * cnst2)) + C12134) -
        ((C10168 * p) * cnst2);
    const double C2854 = cnst4066 + C1975;
    gz[31] += (cnst3191 * (C2853 + (xAB * C2854))) -
              ((cnst3293 * C207) + (cnst3293 * C81));
    const double cnst4090 =
        ((C12155 - ((cnst2217 + (C8013 * C12068)) * cnst2)) -
         (C16724 * C12119)) *
        cnst2;
    const double C6717 =
        ((C8013 * cnst2) - ((cnst2248 + (C6685 * C12068)) * cnst2)) -
        (C16724 * C12127);
    const double cnst4104 = C5617 * de;
    const double C6718 =
        ((3 * C12119) - ((cnst4104 + (C6852 * C12068)) * cnst2)) -
        ((C8356 * p) * cnst2);
    const double C1816 =
        ((cnst4090 - (((C3876 * de) + (C6717 * C12068)) * cnst2)) + C12119) -
        ((C6718 * p) * cnst2);
    const double cnst4121 =
        (((3 * C6717) * cnst0) - (((C4000 * de) + (C6718 * C12068)) * cnst2)) +
        C12127;
    const double C8503 = ((C16859 - ((C8356 * C11964) * cnst10)) -
                          ((C14349 * C16776) * cnst38)) +
                         (4 * C16930);
    const double C6869 =
        ((4 * C12127) - (((C8498 * de) + (C8356 * C12068)) * cnst2)) -
        ((C8503 * p) * cnst2);
    const double C219 = (cnst4121 - ((C6869 * p) * cnst2)) + (yAB * C1816);
    const double C212 = C1860 + (yAB * C1807);
    const double C1666 =
        (C12100 - ((((-cnst3490) * de) + (C6342 * C12068)) * cnst2)) -
        ((C6343 * p) * cnst2);
    const double C93 = C1718 + (yAB * C1666);
    const double C86 = C1710 + (yAB * C1657);
    gy[69] += (((0.75 * C86) - (0.75 * C93)) - (0.75 * C212)) + (0.75 * C219);
    const double C1957 =
        (C12134 - ((C7035 * C12067) * cnst2)) - ((C4179 * p) * cnst2);
    const double C1132 = cnst4066 + C1957;
    gx[35] += (cnst3191 * (C1182 + (yAB * C1132))) -
              ((cnst3293 * C231) + (cnst3293 * C105));
    gy[30] += (cnst3191 * (C1983 + (xAB * C1984))) -
              ((cnst3293 * C191) + (cnst3293 * C65));
    const double res14 = (cnst3191 * (C2835 + (xAB * C2836))) -
                         ((cnst3293 * C198) + (cnst3293 * C77));
    gz[30] += res14;
    gy[33] += res14;
    gx[31] += res14;
    const double C261 = C1916 + (zAB * C1816);
    const double C254 = C1908 + (zAB * C1807);
    const double C135 = C1766 + (zAB * C1666);
    const double C128 = C1758 + (zAB * C1657);
    gy[74] += (((0.75 * C128) - (0.75 * C135)) - (0.75 * C254)) + (0.75 * C261);
    const double C4473 = -(((C6084 * C12068) + C17375) * cnst2);
    const double C2058 =
        (C12144 - ((C7310 * C12067) * cnst2)) -
        ((((C12144 - ((C8761 * C12067) * cnst2)) - C12220) * p) * cnst2);
    gx[40] += (cnst3191 * ((zAB * C1132) - (C4473 - C2058))) -
              ((cnst3293 * C273) + (cnst3293 * C147));
    gx[30] += (cnst3191 * (C1131 + (xAB * C1132))) -
              ((cnst3293 * C189) + (cnst3293 * C63));
    const double C4287 =
        ((C6259 * cnst2) - ((C5807 * C12071) * cnst2)) - ((C6084 * p) * cnst2);
    const double C12264 = C9895 * cnst0;
    const double C2818 = (C12264 - ((C9926 * C12068) * cnst2)) - cnst1552;
    const double C2002 = C2818 - C4287;
    const double C11825 = (3 * C17939) - (((C6084 * C11968) * cnst10) +
                                          ((C13048 * C17919) * cnst199));
    const double C4489 =
        ((3 * C17385) - ((C6084 * C12071) * cnst2)) - ((C11825 * p) * cnst2);
    const double C12274 = C10151 * cnst0;
    const double C2918 = (C12274 - ((C10168 * C12068) * cnst2)) - cnst2640;
    gy[41] += (cnst3191 * ((zAB * C2002) - (C4489 - C2918))) -
              ((cnst3293 * C289) + (cnst3293 * C163));
    gz[36] += (cnst3191 * (C2902 + (yAB * C2854))) -
              ((cnst3293 * C249) + (cnst3293 * C123));
    gy[36] += (cnst3191 * (C2050 + (yAB * C2002))) -
              ((cnst3293 * C247) + (cnst3293 * C121));
    gy[31] += (cnst3191 * (C2001 + (xAB * C2002))) -
              ((cnst3293 * C205) + (cnst3293 * C79));
    const double C221 = C2720 + (yAB * C2668);
    const double C214 = C2712 + (yAB * C2659);
    const double C95 = C2570 + (yAB * C2518);
    const double C88 = C2562 + (yAB * C2509);
    gz[69] += (((0.75 * C88) - (0.75 * C95)) - (0.75 * C214)) + (0.75 * C221);
    const double C2809 = (C12264 - ((C9877 * C12067) * cnst2)) - cnst2105;
    const double C1141 = C2809 - C4287;
    gx[38] += (cnst3191 * (C1190 + (yAB * C1141))) -
              ((cnst3293 * C238) + (cnst3293 * C112));
    const double C263 = C2768 + (zAB * C2668);
    const double C256 = C2760 + (zAB * C2659);
    const double C137 = C2618 + (zAB * C2518);
    const double C130 = C2610 + (zAB * C2509);
    gz[74] += (((0.75 * C130) - (0.75 * C137)) - (0.75 * C256)) + (0.75 * C263);
    const double C2910 = (C12274 - ((C10152 * C12067) * cnst2)) - cnst2140;
    gx[43] += (cnst3191 * ((zAB * C1141) - (C4489 - C2910))) -
              ((cnst3293 * C280) + (cnst3293 * C154));
    gz[33] += (cnst3191 * (C2844 + (xAB * C2845))) -
              ((cnst3293 * C200) + (cnst3293 * C74));
    const double C179 = C2667 + (xAB * C2668);
    const double C172 = C2658 + (xAB * C2659);
    const double C53 = C2517 + (xAB * C2518);
    const double C46 = C2508 + (xAB * C2509);
    gz[64] += (((0.75 * C46) - (0.75 * C53)) - (0.75 * C172)) + (0.75 * C179);
    gx[33] += (cnst3191 * (C1140 + (xAB * C1141))) -
              ((cnst3293 * C196) + (cnst3293 * C70));
    const double C6145 = (4 * C16912) - (((C5969 * C11968) * cnst10) +
                                         ((C13066 * C16777) * cnst38));
    const double cnst4325 =
        (((4 * C12011) - ((C5969 * C12071) * cnst2)) - ((C6145 * p) * cnst2)) *
        p;
    const double C1222 =
        (((3 * cnst620) - ((C10152 * C12071) * cnst2)) + C12011) -
        (cnst4325 * cnst2);
    gz[43] += (cnst3191 * ((zAB * C2845) - (C4424 - C1222))) -
              ((cnst3293 * C284) + (cnst3293 * C158));
    const double cnst4339 = C6099 * de;
    const double C15965 = ((C16874 - ((C15762 * C11968) * cnst10)) -
                           ((C16309 * C16777) * cnst38)) +
                          (3 * C16942);
    const double C11658 =
        ((C16862 - ((C10151 * C11968) * cnst10)) - (C16728 * C16836)) +
        (3 * C16938);
    const double cnst4363 =
        ((-(((C11658 * C11960) * cnst10) + ((C15965 * C16774) * cnst38))) * p) *
        cnst2;
    const double C12266 =
        (((3 * C12263) - ((cnst4339 + (C11601 * C12071)) * cnst2)) - cnst4363) *
        p;
    const double C2826 =
        (((C9480 * cnst2) - ((cnst1073 + (C9942 * C12071)) * cnst2)) + C12263) -
        (C12266 * cnst2);
    gz[57] += (cnst3191 * (C2826 + (zAB * C3112))) -
              ((cnst3293 * C641) + (cnst3293 * C634));
    const double C217 = C1016 + (yAB * C964);
    const double cnst4378 =
        (C3952 * de) +
        ((-(((cnst4104 + (C3956 * C12067)) + C12049) * cnst2)) * C12067);
    const double cnst4386 =
        (((C11994 - ((cnst3950 + (C5445 * C12067)) * cnst2)) - C12087) * p) *
        cnst2;
    const double C210 =
        ((C11994 - (cnst4378 * cnst2)) - cnst4386) + (yAB * C955);
    const double C84 = C858 + (yAB * C805);
    const double C91 = C866 + (yAB * C814);
    gx[69] += (((0.75 * C84) - (0.75 * C91)) - (0.75 * C210)) + (0.75 * C217);
    gy[35] += (cnst3191 * (C2034 + (yAB * C1984))) -
              ((cnst3293 * C233) + (cnst3293 * C107));
    gy[7] += (cnst3191 * (C1824 + (yAB * C2122))) -
             ((cnst3293 * C471) + (cnst3293 * C464));
    const double C8992 = (4 * C16931) - (((C8818 * C11968) * cnst10) +
                                         ((C14524 * C16777) * cnst38));
    const double cnst4422 =
        (((4 * C12144) - ((C8818 * C12071) * cnst2)) - ((C8992 * p) * cnst2)) *
        p;
    const double C2074 =
        (((3 * C12267) - ((C10168 * C12071) * cnst2)) + C12144) -
        (cnst4422 * cnst2);
    gz[41] += (cnst3191 * ((zAB * C2854) - (C4473 - C2074))) -
              ((cnst3293 * C291) + (cnst3293 * C165));
    const double cnst4436 = C8973 * de;
    const double cnst4447 =
        ((-(((C11658 * C11964) * cnst10) + ((C15965 * C16776) * cnst38))) * p) *
        cnst2;
    const double C12273 =
        (((3 * C12272) - ((cnst4436 + (C11702 * C12071)) * cnst2)) - cnst4447) *
        p;
    const double C2878 =
        (((C9862 * cnst2) - ((cnst1601 + (C10047 * C12071)) * cnst2)) +
         C12272) -
        (C12273 * cnst2);
    gz[27] += (cnst3191 * (C2878 + (zAB * C3244))) -
              ((cnst3293 * C767) + (cnst3293 * C760));
    const double C177 = C1815 + (xAB * C1816);
    const double C170 = C1806 + (xAB * C1807);
    const double C44 = C1656 + (xAB * C1657);
    const double cnst4466 =
        (C3474 * de) +
        ((-(((cnst4024 + (C6294 * C12068)) + C12156) * cnst2)) * C12068);
    const double cnst4478 = ((C16868 - ((C14078 * C11964) * cnst10)) -
                             ((C14721 * C16776) * cnst38)) *
                            C16776;
    const double cnst4485 =
        (-(((C12607 * C11964) * cnst10) + ((C13262 * C17918) * cnst199))) *
        C16719;
    const double cnst4490 =
        ((cnst4485 * cnst172) - ((C7807 * C11964) * cnst10)) -
        (cnst4478 * cnst38);
    const double C6327 = (C12099 - ((cnst3160 + (C7807 * C12068)) * cnst2)) -
                         (((cnst4490 + C16928) * p) * cnst2);
    const double C51 =
        ((C12099 - (cnst4466 * cnst2)) - ((C6327 * p) * cnst2)) + (xAB * C1666);
    gy[64] += (((0.75 * C44) - (0.75 * C51)) - (0.75 * C170)) + (0.75 * C177);
    const double C175 = C963 + (xAB * C964);
    const double C168 = C954 + (xAB * C955);
    const double C49 = C813 + (xAB * C814);
    const double cnst4508 =
        (((3 * C3378) * cnst0) - (((C3373 * de) + (C3379 * C12067)) * cnst2)) +
        C11962;
    const double C4914 = ((C16850 - ((C4898 * C11960) * cnst10)) -
                          ((C12626 * C16774) * cnst38)) +
                         (4 * C16909);
    const double C3381 =
        ((4 * C11962) - (((C4910 * de) + (C4898 * C12067)) * cnst2)) -
        ((C4914 * p) * cnst2);
    const double C40 = (cnst4508 - ((C3381 * p) * cnst2)) + (xAB * C805);
    gx[64] += (((0.75 * C40) - (0.75 * C49)) - (0.75 * C168)) + (0.75 * C175);
    const double C385 = C1214 + (zAB * C1114);
    const double C1105 =
        (C12001 - ((((-cnst3981) * de) + (C4145 * C12067)) * cnst2)) -
        ((C4146 * p) * cnst2);
    const double cnst4540 = C6084 * de;
    const double cnst4546 =
        (C4424 * de) +
        ((-(((cnst4540 + (C4428 * C12067)) + C12064) * cnst2)) * C12067);
    const double cnst4554 =
        (((C12011 - ((cnst4339 + (C5912 * C12067)) * cnst2)) - C12090) * p) *
        cnst2;
    const double C378 =
        ((C12011 - (cnst4546 * cnst2)) - cnst4554) + (zAB * C1105);
    const double cnst4556 = 0.25 * cnst3191;
    const double cnst4557 = cnst4556 * C259;
    const double cnst4558 = cnst4556 * C252;
    const double cnst4559 = cnst4556 * C126;
    const double cnst4560 = cnst4556 * C133;
    gx[44] +=
        ((((cnst4560 - cnst4559) - cnst4558) + cnst4557) + (cnst3293 * C378)) -
        (cnst3293 * C385);
    const double C266 = C1072 + (zAB * C973);
    const double C140 = C922 + (zAB * C823);
    gx[72] +=
        ((((cnst3293 * C140) - (cnst4560 + cnst4559)) + cnst4558) + cnst4557) -
        (cnst3293 * C266);
    const double C1966 =
        (C12134 - ((((-cnst4066) * de) + (C7084 * C12068)) * cnst2)) -
        ((C7085 * p) * cnst2);
    const double C345 = C2018 + (yAB * C1966);
    const double C338 = C2010 + (yAB * C1957);
    const double cnst4584 = cnst4556 * C219;
    const double cnst4585 = cnst4556 * C212;
    const double cnst4586 = cnst4556 * C93;
    const double cnst4587 = cnst4556 * C86;
    gy[39] +=
        ((((cnst4586 - cnst4587) - cnst4585) + cnst4584) + (cnst3293 * C338)) -
        (cnst3293 * C345);
    const double C226 = C1876 + (yAB * C1825);
    const double C100 = C1726 + (yAB * C1675);
    gy[67] +=
        ((((cnst3293 * C100) - (cnst4586 + cnst4587)) + cnst4585) + cnst4584) -
        (cnst3293 * C226);
    const double cnst4607 =
        (C4473 * de) +
        ((-(((cnst4540 + (C7309 * C12068)) + C12199) * cnst2)) * C12068);
    const double cnst4615 =
        (((C12144 - ((cnst4436 + (C8862 * C12068)) * cnst2)) - C12224) * p) *
        cnst2;
    const double C387 =
        ((C12144 - (cnst4607 * cnst2)) - cnst4615) + (zAB * C1966);
    const double C380 = C2058 + (zAB * C1957);
    const double cnst4619 = cnst4556 * C261;
    const double cnst4620 = cnst4556 * C254;
    const double cnst4621 = cnst4556 * C135;
    const double cnst4622 = cnst4556 * C128;
    gy[44] +=
        ((((cnst4621 - cnst4622) - cnst4620) + cnst4619) + (cnst3293 * C380)) -
        (cnst3293 * C387);
    const double C268 = C1924 + (zAB * C1825);
    const double C142 = C1774 + (zAB * C1675);
    gy[72] +=
        ((((cnst3293 * C142) - (cnst4621 + cnst4622)) + cnst4620) + cnst4619) -
        (cnst3293 * C268);
    const double C347 = C2870 + (yAB * C2818);
    const double C340 = C2862 + (yAB * C2809);
    const double cnst4639 = cnst4556 * C221;
    const double cnst4640 = cnst4556 * C214;
    const double cnst4641 = cnst4556 * C95;
    const double cnst4642 = cnst4556 * C88;
    gz[39] +=
        ((((cnst4641 - cnst4642) - cnst4640) + cnst4639) + (cnst3293 * C340)) -
        (cnst3293 * C347);
    const double C2677 =
        (C12249 - ((((-cnst3675) * de) + (C9591 * C12071)) * cnst2)) -
        ((C9592 * p) * cnst2);
    const double cnst4659 =
        (C4015 * de) +
        ((-(((cnst4104 + (C9694 * C12071)) + C12319) * cnst2)) * C12071);
    const double C11359 = ((C16860 - ((C11301 * C11968) * cnst10)) -
                           ((C15859 * C16777) * cnst38)) +
                          C16939;
    const double C9726 = (C12257 - ((cnst2504 + (C11301 * C12071)) * cnst2)) -
                         ((C11359 * p) * cnst2);
    const double C228 =
        ((C12257 - (cnst4659 * cnst2)) - ((C9726 * p) * cnst2)) + (yAB * C2677);
    const double C2527 =
        (C12230 - ((((-cnst3667) * de) + (C9216 * C12071)) * cnst2)) -
        ((C9217 * p) * cnst2);
    const double C102 = C2578 + (yAB * C2527);
    gz[67] +=
        ((((cnst3293 * C102) - (cnst4641 + cnst4642)) + cnst4640) + cnst4639) -
        (cnst3293 * C228);
    const double C389 = C2918 + (zAB * C2818);
    const double C382 = C2910 + (zAB * C2809);
    const double cnst4688 = cnst4556 * C263;
    const double cnst4689 = cnst4556 * C256;
    const double cnst4690 = cnst4556 * C137;
    const double cnst4691 = cnst4556 * C130;
    gz[44] +=
        ((((cnst4690 - cnst4691) - cnst4689) + cnst4688) + (cnst3293 * C382)) -
        (cnst3293 * C389);
    const double C270 = C2776 + (zAB * C2677);
    const double C144 = C2626 + (zAB * C2527);
    gz[72] +=
        ((((cnst3293 * C144) - (cnst4690 + cnst4691)) + cnst4689) + cnst4688) -
        (cnst3293 * C270);
    const double C305 = C2817 + (xAB * C2818);
    const double C298 = C2808 + (xAB * C2809);
    const double cnst4708 = cnst4556 * C179;
    const double cnst4709 = cnst4556 * C172;
    const double cnst4710 = cnst4556 * C53;
    const double cnst4711 = cnst4556 * C46;
    gz[34] +=
        ((((cnst4710 - cnst4711) - cnst4709) + cnst4708) + (cnst3293 * C298)) -
        (cnst3293 * C305);
    const double C186 = C2676 + (xAB * C2677);
    const double cnst4725 =
        (C3506 * de) +
        ((-(((cnst4024 + (C9136 * C12071)) + C12290) * cnst2)) * C12071);
    const double C10723 = ((C16886 - ((C10708 * C11968) * cnst10)) -
                           ((C15611 * C16777) * cnst38)) +
                          C16937;
    const double C9201 = (C12229 - ((cnst2782 + (C10708 * C12071)) * cnst2)) -
                         ((C10723 * p) * cnst2);
    const double C60 =
        ((C12229 - (cnst4725 * cnst2)) - ((C9201 * p) * cnst2)) + (xAB * C2527);
    gz[62] +=
        ((((cnst3293 * C60) - (cnst4710 + cnst4711)) + cnst4709) + cnst4708) -
        (cnst3293 * C186);
    const double C343 = C1166 + (yAB * C1114);
    const double C336 = C1158 + (yAB * C1105);
    const double cnst4747 = cnst4556 * C217;
    const double cnst4748 = cnst4556 * C210;
    const double cnst4749 = cnst4556 * C84;
    const double cnst4750 = cnst4556 * C91;
    gx[39] +=
        ((((cnst4750 - cnst4749) - cnst4748) + cnst4747) + (cnst3293 * C336)) -
        (cnst3293 * C343);
    const double C224 = C1024 + (yAB * C973);
    const double C98 = C874 + (yAB * C823);
    gx[67] +=
        ((((cnst3293 * C98) - (cnst4750 + cnst4749)) + cnst4748) + cnst4747) -
        (cnst3293 * C224);
    const double C303 = C1965 + (xAB * C1966);
    const double C296 = C1956 + (xAB * C1957);
    const double cnst4767 = cnst4556 * C177;
    const double cnst4768 = cnst4556 * C170;
    const double cnst4769 = cnst4556 * C44;
    const double cnst4770 = cnst4556 * C51;
    gy[34] +=
        ((((cnst4770 - cnst4769) - cnst4768) + cnst4767) + (cnst3293 * C296)) -
        (cnst3293 * C303);
    const double C184 = C1824 + (xAB * C1825);
    const double C58 = C1674 + (xAB * C1675);
    gy[62] +=
        ((((cnst3293 * C58) - (cnst4770 + cnst4769)) + cnst4768) + cnst4767) -
        (cnst3293 * C184);
    const double C301 = C1113 + (xAB * C1114);
    const double C294 = C1104 + (xAB * C1105);
    const double cnst4787 = cnst4556 * C175;
    const double cnst4788 = cnst4556 * C168;
    const double cnst4789 = cnst4556 * C49;
    const double cnst4790 = cnst4556 * C40;
    gx[34] +=
        ((((cnst4789 - cnst4790) - cnst4788) + cnst4787) + (cnst3293 * C294)) -
        (cnst3293 * C301);
    const double C182 = C972 + (xAB * C973);
    const double C56 = C822 + (xAB * C823);
    gx[62] +=
        ((((cnst3293 * C56) - (cnst4789 + cnst4790)) + cnst4788) + cnst4787) -
        (cnst3293 * C182);
    const double cnst4815 =
        ((((0.25 * C126) + (0.25 * C133)) - (0.5 * C140)) + (0.25 * C252)) +
        (0.25 * C259);
    gx[42] += (((cnst4815 - (0.5 * C266)) - (0.5 * C378)) - (0.5 * C385)) +
              (C1222 + (zAB * C1123));
    const double cnst4831 =
        ((((0.25 * C86) + (0.25 * C93)) - (0.5 * C100)) + (0.25 * C212)) +
        (0.25 * C219);
    gy[37] += (((cnst4831 - (0.5 * C226)) - (0.5 * C338)) - (0.5 * C345)) +
              (C2026 + (yAB * C1975));
    const double cnst4847 =
        ((((0.25 * C128) + (0.25 * C135)) - (0.5 * C142)) + (0.25 * C254)) +
        (0.25 * C261);
    gy[42] += (((cnst4847 - (0.5 * C268)) - (0.5 * C380)) - (0.5 * C387)) +
              (C2074 + (zAB * C1975));
    const double cnst4856 =
        ((C12285 - ((cnst1867 + (C10971 * C12071)) * cnst2)) -
         (C16724 * C12264)) *
        cnst2;
    const double C9959 =
        ((C10971 * cnst2) - ((cnst1927 + (C9895 * C12071)) * cnst2)) -
        (C16724 * C12274);
    const double C9960 =
        ((3 * C12264) - ((cnst4540 + (C10151 * C12071)) * cnst2)) -
        ((C11658 * p) * cnst2);
    const double C2827 =
        ((cnst4856 - (((C4287 * de) + (C9959 * C12071)) * cnst2)) + C12264) -
        ((C9960 * p) * cnst2);
    const double cnst4890 =
        ((((0.25 * C88) + (0.25 * C95)) - (0.5 * C102)) + (0.25 * C214)) +
        (0.25 * C221);
    gz[37] += (((cnst4890 - (0.5 * C228)) - (0.5 * C340)) - (0.5 * C347)) +
              (C2878 + (yAB * C2827));
    const double cnst4902 =
        (((3 * C9959) * cnst0) - (((C4489 * de) + (C9960 * C12071)) * cnst2)) +
        C12274;
    const double C11831 = ((C16863 - ((C11658 * C11968) * cnst10)) -
                           ((C15965 * C16777) * cnst38)) +
                          (4 * C16940);
    const double C10184 =
        ((4 * C12274) - (((C11825 * de) + (C11658 * C12071)) * cnst2)) -
        ((C11831 * p) * cnst2);
    const double cnst4931 =
        ((((0.25 * C130) + (0.25 * C137)) - (0.5 * C144)) + (0.25 * C256)) +
        (0.25 * C263);
    gz[42] += (((cnst4931 - (0.5 * C270)) - (0.5 * C382)) - (0.5 * C389)) +
              ((cnst4902 - ((C10184 * p) * cnst2)) + (zAB * C2827));
    const double cnst4947 =
        ((((0.25 * C46) + (0.25 * C53)) - (0.5 * C60)) + (0.25 * C172)) +
        (0.25 * C179);
    gz[32] += (((cnst4947 - (0.5 * C186)) - (0.5 * C298)) - (0.5 * C305)) +
              (C2826 + (xAB * C2827));
    const double cnst4963 =
        ((((0.25 * C84) + (0.25 * C91)) - (0.5 * C98)) + (0.25 * C210)) +
        (0.25 * C217);
    gx[37] += (((cnst4963 - (0.5 * C224)) - (0.5 * C336)) - (0.5 * C343)) +
              (C1174 + (yAB * C1123));
    const double cnst4979 =
        ((((0.25 * C44) + (0.25 * C51)) - (0.5 * C58)) + (0.25 * C170)) +
        (0.25 * C177);
    gy[32] += (((cnst4979 - (0.5 * C184)) - (0.5 * C296)) - (0.5 * C303)) +
              (C1974 + (xAB * C1975));
    const double cnst4995 =
        ((((0.25 * C40) + (0.25 * C49)) - (0.5 * C56)) + (0.25 * C168)) +
        (0.25 * C175);
    gx[32] += (((cnst4995 - (0.5 * C182)) - (0.5 * C294)) - (0.5 * C301)) +
              (C1122 + (xAB * C1123));
}
