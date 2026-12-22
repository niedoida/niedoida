/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2111_2_1(const double ae,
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
    const double cnst0 = std::sqrt(3);
    const double zCD = zC - zD;
    const double zAB = zA - zB;
    const double q = ce + de;
    const double cnst1 = 1 / (2 * q);
    const double p = ae + be;
    const double cnst2 = 1 / p;
    const double yAB = yA - yB;
    const double C17724 = be * yAB;
    const double C18172 = p * q;
    const double C18173 = p + q;
    const double cnst3 = 1 / (C18172 * (std::sqrt(C18173)));
    const double C22860 = std::pow(Pi, 2.5);
    const double C22946 = 4 * C22860;
    const double xAB = xA - xB;
    const double C22858 = bs[0];
    const double cnst5 = 1 / q;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst11 =
        -(((ce * de) * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst11);
    const double C22859 = ae * be;
    const double kab = std::exp(
        (-((C22859 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C23029 = kcd * (kab * C22859);
    const double C23080 = C22858 * C23029;
    const double C22857 = C18173 * p;
    const double cnst20 = 1 / C22857;
    const double C22835 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst5);
    const double C22855 = bs[1];
    const double C22833 = C18172 * be;
    const double C23028 = kcd * (kab * C22833);
    const double C23079 = C22855 * C23028;
    const double cnst31 =
        ((((C22835 * C23079) * cnst20) - ((xAB * C23080) * cnst2)) * C22946) *
        cnst3;
    const double C11459 = -cnst31;
    const double C22841 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst5);
    const double C23086 = C22855 * C23029;
    const double C22870 = bs[2];
    const double C23085 = C22870 * C23028;
    const double cnst46 =
        ((((C22835 * C23085) * cnst20) - ((xAB * C23086) * cnst2)) * C22946) *
        cnst3;
    const double C18194 = -cnst46;
    const double C22918 = (C18194 * C18172) * cnst20;
    const double C9981 = -(((C11459 * C17724) * cnst2) + (C22841 * C22918));
    const double C17794 = C9981 * cnst1;
    const double C17732 = be * zAB;
    const double C17831 = C17732 + (de * zCD);
    const double C22843 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst5);
    const double C10612 = -(((C11459 * C17732) * cnst2) + (C22843 * C22918));
    const double C23089 = C22870 * C23029;
    const double C22880 = bs[3];
    const double C23088 = C22880 * C23028;
    const double cnst69 =
        ((((C22835 * C23088) * cnst20) - ((xAB * C23089) * cnst2)) * C22946) *
        cnst3;
    const double C19007 = -cnst69;
    const double C22958 = (C19007 * C18172) * cnst20;
    const double C18346 = -(((C18194 * C17732) * cnst2) + (C22843 * C22958));
    const double cnst73 = (C18346 * C18172) * cnst20;
    const double C10314 = -(((C10612 * C17724) * cnst2) + (C22841 * cnst73));
    const double C17772 = C10314 * cnst5;
    const double C22837 = 2 * p;
    const double cnst78 = 1 / C22837;
    const double C23077 = (C11459 - C22918) * cnst78;
    const double C10405 =
        C23077 - (((C10612 * C17732) * cnst2) + (C22843 * cnst73));
    const double C23084 = (C18194 - C22958) * cnst78;
    const double C23092 = C22880 * C23029;
    const double C22884 = bs[4];
    const double C23091 = C22884 * C23028;
    const double cnst95 =
        ((((C22835 * C23091) * cnst20) - ((xAB * C23092) * cnst2)) * C22946) *
        cnst3;
    const double C19414 = -cnst95;
    const double C22977 = (C19414 * C18172) * cnst20;
    const double C19149 = -(((C19007 * C17732) * cnst2) + (C22843 * C22977));
    const double cnst99 = (C19149 * C18172) * cnst20;
    const double C18363 =
        C23084 - (((C18346 * C17732) * cnst2) + (C22843 * cnst99));
    const double C22930 = (C18363 * C18172) * cnst20;
    const double C10524 = -(((C10405 * C17724) * cnst2) + (C22841 * C22930));
    const double C17783 = C10524 * p;
    const double C3756 = (C17794 - (C17831 * C17772)) - (C17783 * cnst5);
    const double cnst106 = C10524 * cnst5;
    const double C10613 = ((C10612 - cnst73) * cnst2) -
                          (((C10405 * C17732) * cnst2) + (C22843 * C22930));
    const double C23090 = (C19007 - C22977) * cnst78;
    const double C23095 = C22884 * C23029;
    const double C22887 = bs[5];
    const double C23094 = C22887 * C23028;
    const double cnst131 =
        ((((C22835 * C23094) * cnst20) - ((xAB * C23095) * cnst2)) * C22946) *
        cnst3;
    const double C19608 = -cnst131;
    const double C22984 = (C19608 * C18172) * cnst20;
    const double C19481 = -(((C19414 * C17732) * cnst2) + (C22843 * C22984));
    const double cnst135 = (C19481 * C18172) * cnst20;
    const double C19134 =
        C23090 - (((C19149 * C17732) * cnst2) + (C22843 * cnst135));
    const double C22972 = (C19134 * C18172) * cnst20;
    const double C18597 = ((C18346 - cnst99) * cnst2) -
                          (((C18363 * C17732) * cnst2) + (C22843 * C22972));
    const double C22949 = (C18597 * C18172) * cnst20;
    const double C10762 = -(((C10613 * C17724) * cnst2) + (C22841 * C22949));
    const double C3109 = (C17772 - (C17831 * cnst106)) - ((C10762 * p) * cnst5);
    const double C2402 = C3109 + (zAB * C3756);
    const double C17801 = C10314 * cnst1;
    const double C17820 = C10314 * p;
    const double C10042 = -(((C9981 * C17831) + C17820) * cnst5);
    const double C17795 = C10042 * cnst1;
    const double C17773 = C3756 * cnst5;
    const double C17786 = C3109 * p;
    const double C3766 =
        ((C17795 - (C17831 * C17773)) + C17801) - (C17786 * cnst5);
    const double C17789 = C10524 * cnst1;
    const double C22923 = C22841 * C18172;
    const double C23087 = (C18363 - C22972) * cnst78;
    const double C22924 = C22843 * C18172;
    const double C23093 = (C19414 - C22984) * cnst78;
    const double C23097 = C22887 * C23029;
    const double C23096 = (bs[6]) * C23028;
    const double cnst169 =
        ((((C22835 * C23096) * cnst20) - ((xAB * C23097) * cnst2)) * C22946) *
        cnst3;
    const double C19705 = -cnst169;
    const double cnst175 =
        (-(((C19608 * C17732) * cnst2) + ((C19705 * C22924) * cnst20))) *
        C22924;
    const double C19557 =
        C23093 - (((C19481 * C17732) * cnst2) + (cnst175 * cnst20));
    const double C19327 =
        ((C19149 - cnst135) * cnst2) -
        (((C19134 * C17732) * cnst2) + ((C19557 * C22924) * cnst20));
    const double C18962 = (3 * C23087) - (((C18597 * C17732) * cnst2) +
                                          ((C19327 * C22924) * cnst20));
    const double C23078 = (C10405 - C22930) * cnst78;
    const double C10897 =
        (3 * C23078) - (((C10613 * C17732) * cnst2) + (C22843 * C22949));
    const double cnst201 =
        ((-(((C10897 * C17724) * cnst2) + ((C18962 * C22923) * cnst20))) * p) *
        cnst5;
    const double C3118 =
        ((C17773 - ((C3109 * C17831) * cnst5)) + C17789) -
        (((((3 * C17789) - ((C10762 * C17831) * cnst5)) - cnst201) * p) *
         cnst5);
    const double C1169 = (C3118 + (zAB * C3766)) + (zCD * C2402);
    gx[53] += cnst0 * C1169;
    gz[35] += cnst0 * C1169;
    const double C18298 = -(((C18194 * C17724) * cnst2) + (C22841 * C22958));
    const double cnst211 = (C18298 * C18172) * cnst20;
    const double C9863 =
        C23077 - (((C9981 * C17724) * cnst2) + (C22841 * cnst211));
    const double C17755 = C9863 * cnst1;
    const double C19090 = -(((C19007 * C17724) * cnst2) + (C22841 * C22977));
    const double cnst223 = (C19090 * C18172) * cnst20;
    const double C18315 =
        C23084 - (((C18298 * C17724) * cnst2) + (C22841 * cnst223));
    const double C22927 = (C18315 * C18172) * cnst20;
    const double C10072 = -(((C9863 * C17732) * cnst2) + (C22843 * C22927));
    const double cnst228 = C10072 * cnst5;
    const double C18523 = -(((C18363 * C17724) * cnst2) + (C22841 * C22972));
    const double C10358 =
        C23078 - (((C10524 * C17724) * cnst2) + ((C18523 * C22923) * cnst20));
    const double C17852 = (C10358 * p) * cnst5;
    const double C2929 = (C17755 - (C17831 * cnst228)) - C17852;
    const double C2333 = C2929 + (yAB * C3756);
    const double C17770 = C10072 * cnst1;
    const double C17764 = C10072 * p;
    const double C2765 = -(((C9863 * C17831) + C17764) * cnst5);
    const double C17758 = C2765 * cnst1;
    const double C23083 = (C10613 - C22949) * cnst78;
    const double C18931 =
        -(((C18597 * C17724) * cnst2) + ((C19327 * C22923) * cnst20));
    const double C17825 = (C23083 - (((C10762 * C17724) * cnst2) +
                                     ((C18931 * C22923) * cnst20))) *
                          p;
    const double C17853 =
        (((cnst228 - ((C10358 * C17831) * cnst5)) - (C17825 * cnst5)) * p) *
        cnst5;
    const double C2938 =
        ((C17758 - ((C2929 * C17831) * cnst5)) + C17770) - C17853;
    const double C1106 = (C2938 + (yAB * C3766)) + (zCD * C2333);
    gx[44] += cnst0 * C1106;
    gy[35] += cnst0 * C1106;
    const double C17803 = C10612 * cnst1;
    const double C17828 = C17724 + (de * yCD);
    const double C3726 = (C17803 - (C17828 * C17772)) - (C17764 * cnst5);
    const double C17777 = C10405 * cnst1;
    const double C3082 = (C17777 - (C17828 * cnst106)) - C17852;
    const double C2379 = C3082 + (zAB * C3726);
    const double C17807 = C11459 * cnst1;
    const double cnst269 = C10612 * cnst5;
    const double C10643 = (C17807 - (C17831 * cnst269)) - (C22837 * C17777);
    const double C17805 = C10643 * cnst1;
    const double C17848 = (C2929 * p) * cnst5;
    const double C3746 = (C17805 - (C17828 * C17773)) - C17848;
    const double C17792 = C10613 * cnst1;
    const double C3026 =
        (cnst269 - ((C10405 * C17831) * cnst5)) - (C22837 * C17792);
    const double C17780 = C3026 * cnst1;
    const double C3100 = (C17780 - ((C3109 * C17828) * cnst5)) - C17853;
    const double C2394 = C3100 + (zAB * C3746);
    const double C1148 = C2394 + (zCD * C2379);
    gx[50] += cnst0 * C1148;
    gz[32] += cnst0 * C1148;
    const double C1162 = C2394 + (yCD * C2402);
    gx[52] += cnst0 * C1162;
    gz[34] += cnst0 * C1162;
    const double C9982 = ((C9981 - cnst211) * cnst2) -
                         (((C9863 * C17724) * cnst2) + (C22841 * C22927));
    const double C19452 = -(((C19414 * C17724) * cnst2) + (C22841 * C22984));
    const double cnst306 = (C19452 * C18172) * cnst20;
    const double C19075 =
        C23090 - (((C19090 * C17724) * cnst2) + (C22841 * cnst306));
    const double C22971 = (C19075 * C18172) * cnst20;
    const double C18408 = ((C18298 - cnst223) * cnst2) -
                          (((C18315 * C17724) * cnst2) + (C22841 * C22971));
    const double C22948 = (C18408 * C18172) * cnst20;
    const double C10222 = -(((C9982 * C17732) * cnst2) + (C22843 * C22948));
    const double C17768 = C10222 * p;
    const double C2902 = (C17772 - (C17828 * cnst228)) - (C17768 * cnst5);
    const double C2310 = C2902 + (yAB * C3726);
    const double C17804 = (-(((C10612 * C17828) + C17820) * cnst5)) * cnst1;
    const double cnst318 = C3726 * cnst5;
    const double C3736 =
        ((C17804 - (C17828 * cnst318)) + C17801) - ((C2902 * p) * cnst5);
    const double cnst333 = (C18315 - C22971) * cnst78;
    const double cnst342 =
        (-(((C19608 * C17724) * cnst2) + ((C19705 * C22923) * cnst20))) *
        C22923;
    const double C19526 =
        C23093 - (((C19452 * C17724) * cnst2) + (cnst342 * cnst20));
    const double C19279 =
        ((C19090 - cnst306) * cnst2) -
        (((C19075 * C17724) * cnst2) + ((C19526 * C22923) * cnst20));
    const double C18842 = (3 * cnst333) - (((C18408 * C17724) * cnst2) +
                                           ((C19279 * C22923) * cnst20));
    const double cnst359 = (C9863 - C22927) * cnst78;
    const double C10177 =
        (3 * cnst359) - (((C9982 * C17724) * cnst2) + (C22841 * C22948));
    const double C17822 =
        (-(((C10177 * C17732) * cnst2) + ((C18842 * C22924) * cnst20))) * p;
    const double cnst370 =
        ((((3 * C17770) - ((C10222 * C17828) * cnst5)) - (C17822 * cnst5)) *
         p) *
        cnst5;
    const double C2317 =
        (((cnst318 - ((C2902 * C17828) * cnst5)) + C17770) - cnst370) +
        (yAB * C3736);
    const double C1078 = C2317 + (yCD * C2310);
    gx[40] += cnst0 * C1078;
    gy[31] += cnst0 * C1078;
    const double C17767 = C9982 * cnst1;
    const double C23082 = (C9982 - C22948) * cnst78;
    const double C18858 =
        -(((C18408 * C17732) * cnst2) + ((C19279 * C22924) * cnst20));
    const double C17823 = (C23082 - (((C10222 * C17732) * cnst2) +
                                     ((C18858 * C22924) * cnst20))) *
                          p;
    const double C17870 = C17823 * cnst5;
    const double C17849 =
        (((C17767 - ((C10222 * C17831) * cnst5)) - C17870) * p) * cnst5;
    const double C2325 =
        ((C17773 - ((C2929 * C17828) * cnst5)) - C17849) + (yAB * C3746);
    const double C1085 = C2325 + (zCD * C2310);
    gx[41] += cnst0 * C1085;
    gy[32] += cnst0 * C1085;
    const double C1099 = C2325 + (yCD * C2333);
    gx[43] += cnst0 * C1099;
    gy[34] += cnst0 * C1099;
    const double C2993 = -(((C10405 * C17828) + C17783) * cnst5);
    const double C17779 = C2993 * cnst1;
    const double C3091 =
        ((C17779 - ((C3082 * C17828) * cnst5)) + C17789) -
        ((((cnst106 - ((C10358 * C17828) * cnst5)) - C17870) * p) * cnst5);
    const double C1141 = (C3091 + (zAB * C3736)) + (yCD * C2379);
    gx[49] += cnst0 * C1141;
    gz[31] += cnst0 * C1141;
    const double C17720 = be * xAB;
    const double cnst410 =
        ((((C22841 * C23079) * cnst20) - ((yAB * C23080) * cnst2)) * C22946) *
        cnst3;
    const double C14260 = -cnst410;
    const double cnst419 =
        ((((C22841 * C23085) * cnst20) - ((yAB * C23086) * cnst2)) * C22946) *
        cnst3;
    const double C19772 = -cnst419;
    const double C22987 = (C19772 * C18172) * cnst20;
    const double C12195 = -(((C14260 * C17720) * cnst2) + (C22835 * C22987));
    const double C17946 = C12195 * cnst1;
    const double C13430 = -(((C14260 * C17732) * cnst2) + (C22843 * C22987));
    const double cnst436 =
        ((((C22841 * C23088) * cnst20) - ((yAB * C23089) * cnst2)) * C22946) *
        cnst3;
    const double C20565 = -cnst436;
    const double C22995 = (C20565 * C18172) * cnst20;
    const double C19919 = -(((C19772 * C17732) * cnst2) + (C22843 * C22995));
    const double cnst440 = (C19919 * C18172) * cnst20;
    const double C12565 = -(((C13430 * C17720) * cnst2) + (C22835 * cnst440));
    const double C17899 = C12565 * cnst5;
    const double C23098 = (C14260 - C22987) * cnst78;
    const double C13227 =
        C23098 - (((C13430 * C17732) * cnst2) + (C22843 * cnst440));
    const double C23103 = (C19772 - C22995) * cnst78;
    const double cnst461 =
        ((((C22841 * C23091) * cnst20) - ((yAB * C23092) * cnst2)) * C22946) *
        cnst3;
    const double C20973 = -cnst461;
    const double C23000 = (C20973 * C18172) * cnst20;
    const double C20690 = -(((C20565 * C17732) * cnst2) + (C22843 * C23000));
    const double cnst465 = (C20690 * C18172) * cnst20;
    const double C19934 =
        C23103 - (((C19919 * C17732) * cnst2) + (C22843 * cnst465));
    const double C22989 = (C19934 * C18172) * cnst20;
    const double C13211 = -(((C13227 * C17720) * cnst2) + (C22835 * C22989));
    const double C17928 = C13211 * p;
    const double C6214 = (C17946 - (C17831 * C17899)) - (C17928 * cnst5);
    const double cnst472 = C13211 * cnst5;
    const double C13431 = ((C13430 - cnst440) * cnst2) -
                          (((C13227 * C17732) * cnst2) + (C22843 * C22989));
    const double C23105 = (C20565 - C23000) * cnst78;
    const double cnst497 =
        ((((C22841 * C23094) * cnst20) - ((yAB * C23095) * cnst2)) * C22946) *
        cnst3;
    const double C21156 = -cnst497;
    const double C23001 = (C21156 * C18172) * cnst20;
    const double C21047 = -(((C20973 * C17732) * cnst2) + (C22843 * C23001));
    const double cnst501 = (C21047 * C18172) * cnst20;
    const double C20705 =
        C23105 - (((C20690 * C17732) * cnst2) + (C22843 * cnst501));
    const double C22999 = (C20705 * C18172) * cnst20;
    const double C20163 = ((C19919 - cnst465) * cnst2) -
                          (((C19934 * C17732) * cnst2) + (C22843 * C22999));
    const double C22994 = (C20163 * C18172) * cnst20;
    const double C13415 = -(((C13431 * C17720) * cnst2) + (C22835 * C22994));
    const double C17937 = C13415 * p;
    const double C5735 = (C17899 - (C17831 * cnst472)) - (C17937 * cnst5);
    const double C4931 = C5735 + (zAB * C6214);
    const double C17952 = C12565 * cnst1;
    const double C17961 = C12565 * p;
    const double C12255 = -(((C12195 * C17831) + C17961) * cnst5);
    const double C17947 = C12255 * cnst1;
    const double C17900 = C6214 * cnst5;
    const double C17931 = C5735 * p;
    const double C6223 =
        ((C17947 - (C17831 * C17900)) + C17952) - (C17931 * cnst5);
    const double C17926 = C13211 * cnst1;
    const double C22917 = C22835 * C18172;
    const double C23104 = (C19934 - C22999) * cnst78;
    const double C23106 = (C20973 - C23001) * cnst78;
    const double cnst535 =
        ((((C22841 * C23096) * cnst20) - ((yAB * C23097) * cnst2)) * C22946) *
        cnst3;
    const double C21252 = -cnst535;
    const double cnst541 =
        (-(((C21156 * C17732) * cnst2) + ((C21252 * C22924) * cnst20))) *
        C22924;
    const double C21106 =
        C23106 - (((C21047 * C17732) * cnst2) + (cnst541 * cnst20));
    const double C20879 =
        ((C20690 - cnst501) * cnst2) -
        (((C20705 * C17732) * cnst2) + ((C21106 * C22924) * cnst20));
    const double C20522 = (3 * C23104) - (((C20163 * C17732) * cnst2) +
                                          ((C20879 * C22924) * cnst20));
    const double C23099 = (C13227 - C22989) * cnst78;
    const double C13707 =
        (3 * C23099) - (((C13431 * C17732) * cnst2) + (C22843 * C22994));
    const double cnst567 =
        ((-(((C13707 * C17720) * cnst2) + ((C20522 * C22917) * cnst20))) * p) *
        cnst5;
    const double C17938 =
        (((3 * C17926) - ((C13415 * C17831) * cnst5)) - cnst567) * p;
    const double C5745 =
        ((C17900 - ((C5735 * C17831) * cnst5)) + C17926) - (C17938 * cnst5);
    const double C982 = (C5745 + (zAB * C6223)) + (zCD * C4931);
    gy[107] += cnst0 * C982;
    gz[98] += cnst0 * C982;
    const double C19756 = -(((C19772 * C17720) * cnst2) + (C22835 * C22995));
    const double cnst577 = (C19756 * C18172) * cnst20;
    const double C12165 =
        C23098 - (((C12195 * C17720) * cnst2) + (C22835 * cnst577));
    const double C17877 = C12165 * cnst1;
    const double C20580 = -(((C20565 * C17720) * cnst2) + (C22835 * C23000));
    const double cnst589 = (C20580 * C18172) * cnst20;
    const double C19757 =
        C23103 - (((C19756 * C17720) * cnst2) + (C22835 * cnst589));
    const double cnst593 = (C19757 * C18172) * cnst20;
    const double C12373 = -(((C12165 * C17732) * cnst2) + (C22843 * cnst593));
    const double cnst596 = C12373 * cnst5;
    const double C19935 = -(((C19934 * C17720) * cnst2) + (C22835 * C22999));
    const double C12652 =
        C23099 - (((C13211 * C17720) * cnst2) + ((C19935 * C22917) * cnst20));
    const double C17991 = (C12652 * p) * cnst5;
    const double C5395 = (C17877 - (C17831 * cnst596)) - C17991;
    const double C4793 = C5395 + (xAB * C6214);
    const double C17898 = C12373 * cnst1;
    const double C17885 = C12373 * p;
    const double C5232 = -(((C12165 * C17831) + C17885) * cnst5);
    const double C17894 = C5232 * cnst1;
    const double C23102 = (C13431 - C22994) * cnst78;
    const double cnst625 =
        (-(((C20163 * C17720) * cnst2) + ((C20879 * C22917) * cnst20))) *
        C22917;
    const double C18012 =
        ((C23102 - (((C13415 * C17720) * cnst2) + (cnst625 * cnst20))) * p) *
        cnst5;
    const double C17992 =
        (((cnst596 - ((C12652 * C17831) * cnst5)) - C18012) * p) * cnst5;
    const double C5404 =
        ((C17894 - ((C5395 * C17831) * cnst5)) + C17898) - C17992;
    const double C856 = (C5404 + (xAB * C6223)) + (zCD * C4793);
    gy[89] += cnst0 * C856;
    gx[98] += cnst0 * C856;
    const double C17953 = C13430 * cnst1;
    const double C17827 = C17720 + (de * xCD);
    const double C6160 = (C17953 - (C17827 * C17899)) - (C17885 * cnst5);
    const double C17927 = C13227 * cnst1;
    const double C5675 = (C17927 - (C17827 * cnst472)) - C17991;
    const double C4884 = C5675 + (zAB * C6160);
    const double C17957 = C14260 * cnst1;
    const double cnst637 = C13430 * cnst5;
    const double C13461 = (C17957 - (C17831 * cnst637)) - (C22837 * C17927);
    t[0] = cnst0;
    t[1] = zCD;
    t[2] = zAB;
    t[3] = q;
    t[4] = cnst1;
    t[5] = p;
    t[6] = cnst2;
    t[7] = yAB;
    t[8] = C17724;
    t[9] = C18172;
    t[10] = C18173;
    t[11] = cnst3;
    t[12] = C22860;
    t[13] = C22946;
    t[14] = xAB;
    t[15] = C22858;
    t[16] = cnst5;
    t[17] = xCD;
    t[18] = yCD;
    t[19] = kcd;
    t[20] = kab;
    t[21] = C23080;
    t[22] = C22857;
    t[23] = cnst20;
    t[24] = C22835;
    t[25] = C22855;
    t[26] = C22833;
    t[27] = C23079;
    t[28] = C11459;
    t[29] = C22841;
    t[30] = C23086;
    t[31] = C22870;
    t[32] = C23085;
    t[33] = C18194;
    t[34] = C22918;
    t[35] = C9981;
    t[36] = C17794;
    t[37] = C17732;
    t[38] = C17831;
    t[39] = C22843;
    t[40] = C10612;
    t[41] = C23089;
    t[42] = C22880;
    t[43] = C23088;
    t[44] = C19007;
    t[45] = C22958;
    t[46] = C18346;
    t[47] = cnst73;
    t[48] = C10314;
    t[49] = C17772;
    t[50] = C22837;
    t[51] = cnst78;
    t[52] = C23077;
    t[53] = C10405;
    t[54] = C23084;
    t[55] = C23092;
    t[56] = C22884;
    t[57] = C23091;
    t[58] = C19414;
    t[59] = C22977;
    t[60] = cnst99;
    t[61] = C18363;
    t[62] = C22930;
    t[63] = C10524;
    t[64] = C3756;
    t[65] = cnst106;
    t[66] = C10613;
    t[67] = C23090;
    t[68] = C23095;
    t[69] = C22887;
    t[70] = C23094;
    t[71] = C19608;
    t[72] = C22984;
    t[73] = C19134;
    t[74] = C22972;
    t[75] = C18597;
    t[76] = C22949;
    t[77] = C10762;
    t[78] = C3109;
    t[79] = C2402;
    t[80] = C17801;
    t[81] = C10042;
    t[82] = C17795;
    t[83] = C17773;
    t[84] = C17786;
    t[85] = C3766;
    t[86] = C22923;
    t[87] = C23087;
    t[88] = C22924;
    t[89] = C23093;
    t[90] = C23097;
    t[91] = C23096;
    t[92] = C19705;
    t[93] = C19557;
    t[94] = C19327;
    t[95] = C18962;
    t[96] = C23078;
    t[97] = C10897;
    t[98] = cnst211;
    t[99] = C9863;
    t[100] = C17755;
    t[101] = C18315;
    t[102] = C22927;
    t[103] = C10072;
    t[104] = cnst228;
    t[105] = C18523;
    t[106] = C10358;
    t[107] = C2929;
    t[108] = C2333;
    t[109] = C2765;
    t[110] = C17758;
    t[111] = C23083;
    t[112] = C18931;
    t[113] = C2938;
    t[114] = C17803;
    t[115] = C17828;
    t[116] = C3726;
    t[117] = C17777;
    t[118] = C3082;
    t[119] = C2379;
    t[120] = C17807;
    t[121] = cnst269;
    t[122] = C10643;
    t[123] = C17805;
    t[124] = C17848;
    t[125] = C3746;
    t[126] = C17792;
    t[127] = C3026;
    t[128] = C17780;
    t[129] = C3100;
    t[130] = C9982;
    t[131] = C19075;
    t[132] = C22971;
    t[133] = C18408;
    t[134] = C22948;
    t[135] = C10222;
    t[136] = C17768;
    t[137] = C2902;
    t[138] = C2310;
    t[139] = C17804;
    t[140] = cnst318;
    t[141] = C3736;
    t[142] = cnst333;
    t[143] = C19526;
    t[144] = C19279;
    t[145] = C18842;
    t[146] = cnst359;
    t[147] = C10177;
    t[148] = C17822;
    t[149] = C17767;
    t[150] = C23082;
    t[151] = C18858;
    t[152] = C17849;
    t[153] = C2993;
    t[154] = C17779;
    t[155] = C3091;
    t[156] = C17720;
    t[157] = C14260;
    t[158] = C19772;
    t[159] = C22987;
    t[160] = C12195;
    t[161] = C17946;
    t[162] = C13430;
    t[163] = C20565;
    t[164] = C22995;
    t[165] = C19919;
    t[166] = cnst440;
    t[167] = C17899;
    t[168] = C23098;
    t[169] = C13227;
    t[170] = C23103;
    t[171] = C20973;
    t[172] = C23000;
    t[173] = cnst465;
    t[174] = C19934;
    t[175] = C22989;
    t[176] = C17928;
    t[177] = C6214;
    t[178] = cnst472;
    t[179] = C13431;
    t[180] = C23105;
    t[181] = C21156;
    t[182] = C23001;
    t[183] = C20705;
    t[184] = C22999;
    t[185] = C20163;
    t[186] = C22994;
    t[187] = C17937;
    t[188] = C5735;
    t[189] = C4931;
    t[190] = C17952;
    t[191] = C17961;
    t[192] = C12255;
    t[193] = C17947;
    t[194] = C17900;
    t[195] = C17931;
    t[196] = C6223;
    t[197] = C17926;
    t[198] = C22917;
    t[199] = C23104;
    t[200] = C23106;
    t[201] = C21252;
    t[202] = C21106;
    t[203] = C20879;
    t[204] = C20522;
    t[205] = C23099;
    t[206] = C13707;
    t[207] = C17938;
    t[208] = C5745;
    t[209] = C19756;
    t[210] = cnst577;
    t[211] = C12165;
    t[212] = C17877;
    t[213] = C20580;
    t[214] = cnst589;
    t[215] = C19757;
    t[216] = cnst593;
    t[217] = C12373;
    t[218] = cnst596;
    t[219] = C19935;
    t[220] = C12652;
    t[221] = C5395;
    t[222] = C4793;
    t[223] = C17898;
    t[224] = C5232;
    t[225] = C17894;
    t[226] = C23102;
    t[227] = C17992;
    t[228] = C5404;
    t[229] = C17953;
    t[230] = C17827;
    t[231] = C6160;
    t[232] = C17927;
    t[233] = C5675;
    t[234] = C4884;
    t[235] = C17957;
    t[236] = cnst637;
    t[237] = C13461;
}
