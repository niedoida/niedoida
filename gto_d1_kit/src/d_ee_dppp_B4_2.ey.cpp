/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2111_2_2(const double ae,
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
    const double C13461 = t[237];
    const double cnst1 = t[4];
    const double C17955 = C13461 * cnst1;
    const double C5395 = t[221];
    const double cnst5 = t[16];
    const double p = t[5];
    const double C17984 = (C5395 * p) * cnst5;
    const double C17827 = t[230];
    const double C17900 = t[194];
    const double C6178 = (C17955 - (C17827 * C17900)) - C17984;
    const double C13431 = t[179];
    const double C17942 = C13431 * cnst1;
    const double C13227 = t[169];
    const double C17831 = t[38];
    const double C22837 = t[50];
    const double cnst637 = t[236];
    const double C5736 =
        (cnst637 - ((C13227 * C17831) * cnst5)) - (C22837 * C17942);
    const double C17930 = C5736 * cnst1;
    const double C17992 = t[227];
    const double C5735 = t[188];
    const double C5695 = (C17930 - ((C5735 * C17827) * cnst5)) - C17992;
    const double zAB = t[2];
    const double C4900 = C5695 + (zAB * C6178);
    const double C4884 = t[234];
    const double zCD = t[1];
    const double C940 = C4900 + (zCD * C4884);
    const double cnst0 = t[0];
    gy[101] += cnst0 * C940;
    gz[92] += cnst0 * C940;
    const double C4931 = t[189];
    const double xCD = t[17];
    const double C968 = C4900 + (xCD * C4931);
    gy[105] += cnst0 * C968;
    gz[96] += cnst0 * C968;
    const double C12165 = t[211];
    const double C12195 = t[160];
    const double C17720 = t[156];
    const double C22835 = t[24];
    const double cnst2 = t[6];
    const double cnst577 = t[210];
    const double cnst593 = t[216];
    const double C12148 = ((C12195 - cnst577) * cnst2) -
                          (((C12165 * C17720) * cnst2) + (C22835 * cnst593));
    const double C20973 = t[171];
    const double C23001 = t[182];
    const double C20988 = -(((C20973 * C17720) * cnst2) + (C22835 * C23001));
    const double C18172 = t[9];
    const double cnst20 = t[23];
    const double cnst674 = (C20988 * C18172) * cnst20;
    const double C20580 = t[213];
    const double C23105 = t[180];
    const double C20602 =
        C23105 - (((C20580 * C17720) * cnst2) + (C22835 * cnst674));
    const double cnst678 = (C20602 * C18172) * cnst20;
    const double C19756 = t[209];
    const double C19757 = t[215];
    const double cnst589 = t[214];
    const double C19787 = ((C19756 - cnst589) * cnst2) -
                          (((C19757 * C17720) * cnst2) + (C22835 * cnst678));
    const double C22990 = (C19787 * C18172) * cnst20;
    const double C17732 = t[37];
    const double C22843 = t[39];
    const double C12358 = -(((C12148 * C17732) * cnst2) + (C22843 * C22990));
    const double C17884 = C12358 * p;
    const double C17899 = t[167];
    const double cnst596 = t[218];
    const double C5341 = (C17899 - (C17827 * cnst596)) - (C17884 * cnst5);
    const double C6160 = t[231];
    const double xAB = t[14];
    const double C4746 = C5341 + (xAB * C6160);
    const double C17876 = C12148 * cnst1;
    const double cnst78 = t[51];
    const double C23100 = (C12148 - C22990) * cnst78;
    const double C21156 = t[181];
    const double C21252 = t[201];
    const double C22917 = t[198];
    const double cnst699 =
        (-(((C21156 * C17720) * cnst2) + ((C21252 * C22917) * cnst20))) *
        C22917;
    const double C23106 = t[200];
    const double cnst705 =
        ((C23106 - (((C20988 * C17720) * cnst2) + (cnst699 * cnst20))) *
         C22917) *
        cnst20;
    const double C20791 =
        ((C20580 - cnst674) * cnst2) - (((C20602 * C17720) * cnst2) + cnst705);
    const double C22924 = t[88];
    const double C20316 =
        -(((C19787 * C17732) * cnst2) + ((C20791 * C22924) * cnst20));
    const double C17964 = (C23100 - (((C12358 * C17732) * cnst2) +
                                     ((C20316 * C22924) * cnst20))) *
                          p;
    const double C18007 = C17964 * cnst5;
    const double C17983 =
        (((C17876 - ((C12358 * C17831) * cnst5)) - C18007) * p) * cnst5;
    const double C5359 = (C17900 - ((C5395 * C17827) * cnst5)) - C17983;
    const double C4762 = C5359 + (xAB * C6178);
    const double C814 = C4762 + (zCD * C4746);
    gy[83] += cnst0 * C814;
    gx[92] += cnst0 * C814;
    const double C4793 = t[222];
    const double C842 = C4762 + (xCD * C4793);
    gy[87] += cnst0 * C842;
    gx[96] += cnst0 * C842;
    const double cnst725 = C6160 * cnst5;
    const double C13430 = t[162];
    const double C17961 = t[191];
    const double cnst727 = ((-(((C13430 * C17827) + C17961) * cnst5)) * cnst1) -
                           (C17827 * cnst725);
    const double C17952 = t[190];
    const double C6151 = (cnst727 + C17952) - ((C5341 * p) * cnst5);
    const double C17928 = t[176];
    const double C5676 = -(((C13227 * C17827) + C17928) * cnst5);
    const double C12652 = t[220];
    const double C17926 = t[197];
    const double C5675 = t[233];
    const double cnst472 = t[178];
    const double C5665 =
        (((C5676 * cnst1) - ((C5675 * C17827) * cnst5)) + C17926) -
        ((((cnst472 - ((C12652 * C17827) * cnst5)) - C18007) * p) * cnst5);
    const double C926 = (C5665 + (zAB * C6151)) + (xCD * C4884);
    gy[99] += cnst0 * C926;
    gz[90] += cnst0 * C926;
    const double C20249 =
        ((3 * (C19757 - cnst678)) * cnst78) -
        (((C19787 * C17720) * cnst2) + ((C20791 * C22917) * cnst20));
    const double C12180 = ((3 * (C12165 - cnst593)) * cnst78) -
                          (((C12148 * C17720) * cnst2) + (C22835 * C22990));
    const double C17960 =
        (-(((C12180 * C17732) * cnst2) + ((C20249 * C22924) * cnst20))) * p;
    const double C17898 = t[223];
    const double cnst777 =
        ((((3 * C17898) - ((C12358 * C17827) * cnst5)) - (C17960 * cnst5)) *
         p) *
        cnst5;
    const double C4745 =
        (((cnst725 - ((C5341 * C17827) * cnst5)) + C17898) - cnst777) +
        (xAB * C6151);
    const double C800 = C4745 + (xCD * C4746);
    gy[81] += cnst0 * C800;
    gx[90] += cnst0 * C800;
    const double C22946 = t[13];
    const double C23079 = t[27];
    const double C23080 = t[21];
    const double cnst3 = t[11];
    const double cnst784 =
        ((((C22843 * C23079) * cnst20) - ((zAB * C23080) * cnst2)) * C22946) *
        cnst3;
    const double C17054 = -cnst784;
    const double C23085 = t[32];
    const double C23086 = t[30];
    const double cnst793 =
        ((((C22843 * C23085) * cnst20) - ((zAB * C23086) * cnst2)) * C22946) *
        cnst3;
    const double C21319 = -cnst793;
    const double C23002 = (C21319 * C18172) * cnst20;
    const double C14989 = -(((C17054 * C17720) * cnst2) + (C22835 * C23002));
    const double C18091 = C14989 * cnst1;
    const double C17724 = t[8];
    const double C22841 = t[29];
    const double C15606 = -(((C17054 * C17724) * cnst2) + (C22841 * C23002));
    const double C23088 = t[43];
    const double C23089 = t[41];
    const double cnst810 =
        ((((C22843 * C23088) * cnst20) - ((zAB * C23089) * cnst2)) * C22946) *
        cnst3;
    const double C22109 = -cnst810;
    const double C23008 = (C22109 * C18172) * cnst20;
    const double C21419 = -(((C21319 * C17724) * cnst2) + (C22841 * C23008));
    const double cnst814 = (C21419 * C18172) * cnst20;
    const double C15226 = -(((C15606 * C17720) * cnst2) + (C22835 * cnst814));
    const double C18034 = C15226 * cnst5;
    const double C23107 = (C17054 - C23002) * cnst78;
    const double C15492 =
        C23107 - (((C15606 * C17724) * cnst2) + (C22841 * cnst814));
    const double C23112 = (C21319 - C23008) * cnst78;
    const double C23091 = t[57];
    const double C23092 = t[55];
    const double cnst835 =
        ((((C22843 * C23091) * cnst20) - ((zAB * C23092) * cnst2)) * C22946) *
        cnst3;
    const double C22514 = -cnst835;
    const double C23011 = (C22514 * C18172) * cnst20;
    const double C22175 = -(((C22109 * C17724) * cnst2) + (C22841 * C23011));
    const double cnst839 = (C22175 * C18172) * cnst20;
    const double C21434 =
        C23112 - (((C21419 * C17724) * cnst2) + (C22841 * cnst839));
    const double C23003 = (C21434 * C18172) * cnst20;
    const double C15476 = -(((C15492 * C17720) * cnst2) + (C22835 * C23003));
    const double C18051 = C15476 * p;
    const double C17828 = t[115];
    const double C8635 = (C18091 - (C17828 * C18034)) - (C18051 * cnst5);
    const double cnst846 = C15476 * cnst5;
    const double C15607 = ((C15606 - cnst814) * cnst2) -
                          (((C15492 * C17724) * cnst2) + (C22841 * C23003));
    const double C23114 = (C22109 - C23011) * cnst78;
    const double C23094 = t[70];
    const double C23095 = t[68];
    const double cnst871 =
        ((((C22843 * C23094) * cnst20) - ((zAB * C23095) * cnst2)) * C22946) *
        cnst3;
    const double C22697 = -cnst871;
    const double C23012 = (C22697 * C18172) * cnst20;
    const double C22558 = -(((C22514 * C17724) * cnst2) + (C22841 * C23012));
    const double cnst875 = (C22558 * C18172) * cnst20;
    const double C22190 =
        C23114 - (((C22175 * C17724) * cnst2) + (C22841 * cnst875));
    const double C23009 = (C22190 * C18172) * cnst20;
    const double C21524 = ((C21419 - cnst839) * cnst2) -
                          (((C21434 * C17724) * cnst2) + (C22841 * C23009));
    const double C23006 = (C21524 * C18172) * cnst20;
    const double C15591 = -(((C15607 * C17720) * cnst2) + (C22835 * C23006));
    const double C18055 = C15591 * p;
    const double C8135 = (C18034 - (C17828 * cnst846)) - (C18055 * cnst5);
    const double yAB = t[7];
    const double C7314 = C8135 + (yAB * C8635);
    const double C18088 = C15226 * cnst1;
    const double C18104 = C15226 * p;
    const double C15019 = -(((C14989 * C17828) + C18104) * cnst5);
    const double C18035 = C8635 * cnst5;
    const double C18052 = C8135 * p;
    const double C8644 =
        (((C15019 * cnst1) - (C17828 * C18035)) + C18088) - (C18052 * cnst5);
    const double C18049 = C15476 * cnst1;
    const double cnst901 = (C21434 - C23009) * cnst78;
    const double C23115 = (C22514 - C23012) * cnst78;
    const double C23096 = t[91];
    const double C23097 = t[90];
    const double cnst911 =
        ((((C22843 * C23096) * cnst20) - ((zAB * C23097) * cnst2)) * C22946) *
        cnst3;
    const double C22793 = -cnst911;
    const double C22923 = t[86];
    const double cnst917 =
        (-(((C22697 * C17724) * cnst2) + ((C22793 * C22923) * cnst20))) *
        C22923;
    const double C22618 =
        C23115 - (((C22558 * C17724) * cnst2) + (cnst917 * cnst20));
    const double C22376 =
        ((C22175 - cnst875) * cnst2) -
        (((C22190 * C17724) * cnst2) + ((C22618 * C22923) * cnst20));
    const double C21950 = (3 * cnst901) - (((C21524 * C17724) * cnst2) +
                                           ((C22376 * C22923) * cnst20));
    const double cnst934 = (C15492 - C23003) * cnst78;
    const double C15798 =
        (3 * cnst934) - (((C15607 * C17724) * cnst2) + (C22841 * C23006));
    const double cnst944 =
        ((-(((C15798 * C17720) * cnst2) + ((C21950 * C22917) * cnst20))) * p) *
        cnst5;
    const double C18056 =
        (((3 * C18049) - ((C15591 * C17828) * cnst5)) - cnst944) * p;
    const double C8145 =
        ((C18035 - ((C8135 * C17828) * cnst5)) + C18049) - (C18056 * cnst5);
    const double yCD = t[18];
    const double C704 = (C8145 + (yAB * C8644)) + (yCD * C7314);
    gz[13] += cnst0 * C704;
    gy[22] += cnst0 * C704;
    const double C21303 = -(((C21319 * C17720) * cnst2) + (C22835 * C23008));
    const double cnst954 = (C21303 * C18172) * cnst20;
    const double C14959 =
        C23107 - (((C14989 * C17720) * cnst2) + (C22835 * cnst954));
    const double C18022 = C14959 * cnst1;
    const double C22124 = -(((C22109 * C17720) * cnst2) + (C22835 * C23011));
    const double cnst966 = (C22124 * C18172) * cnst20;
    const double C21304 =
        C23112 - (((C21303 * C17720) * cnst2) + (C22835 * cnst966));
    const double cnst970 = (C21304 * C18172) * cnst20;
    const double C15079 = -(((C14959 * C17724) * cnst2) + (C22841 * cnst970));
    const double cnst973 = C15079 * cnst5;
    const double C21435 = -(((C21434 * C17720) * cnst2) + (C22835 * C23009));
    const double C15269 =
        cnst934 - (((C15476 * C17720) * cnst2) + ((C21435 * C22917) * cnst20));
    const double C18128 = (C15269 * p) * cnst5;
    const double C7969 = (C18022 - (C17828 * cnst973)) - C18128;
    const double C7245 = C7969 + (xAB * C8635);
    const double C18033 = C15079 * cnst1;
    const double C18024 = C15079 * p;
    const double C7884 = -(((C14959 * C17828) + C18024) * cnst5);
    const double cnst990 = C7884 * cnst1;
    const double C23110 = (C15607 - C23006) * cnst78;
    const double cnst1003 =
        (-(((C21524 * C17720) * cnst2) + ((C22376 * C22917) * cnst20))) *
        C22917;
    const double C18148 =
        ((C23110 - (((C15591 * C17720) * cnst2) + (cnst1003 * cnst20))) * p) *
        cnst5;
    const double C18129 =
        (((cnst973 - ((C15269 * C17828) * cnst5)) - C18148) * p) * cnst5;
    const double C7978 =
        ((cnst990 - ((C7969 * C17828) * cnst5)) + C18033) - C18129;
    const double C641 = (C7978 + (xAB * C8644)) + (yCD * C7245);
    gz[4] += cnst0 * C641;
    gx[22] += cnst0 * C641;
    const double C18089 = C15606 * cnst1;
    const double C8608 = (C18089 - (C17827 * C18034)) - (C18024 * cnst5);
    const double C18050 = C15492 * cnst1;
    const double C8105 = (C18050 - (C17827 * cnst846)) - C18128;
    const double C7290 = C8105 + (yAB * C8608);
    const double C18102 = C17054 * cnst1;
    const double cnst1015 = C15606 * cnst5;
    const double C15637 = (C18102 - (C17828 * cnst1015)) - (C22837 * C18050);
    const double C18123 = (C7969 * p) * cnst5;
    const double C8617 = ((C15637 * cnst1) - (C17827 * C18035)) - C18123;
    const double C18062 = C15607 * cnst1;
    const double C8136 =
        (cnst1015 - ((C15492 * C17828) * cnst5)) - (C22837 * C18062);
    const double cnst1027 = C8136 * cnst1;
    const double C8115 = (cnst1027 - ((C8135 * C17827) * cnst5)) - C18129;
    const double C7298 = C8115 + (yAB * C8617);
    const double C683 = C7298 + (yCD * C7290);
    gz[10] += cnst0 * C683;
    gy[19] += cnst0 * C683;
    const double C697 = C7298 + (xCD * C7314);
    gz[12] += cnst0 * C697;
    gy[21] += cnst0 * C697;
    const double C14942 = ((C14989 - cnst954) * cnst2) -
                          (((C14959 * C17720) * cnst2) + (C22835 * cnst970));
    const double C22529 = -(((C22514 * C17720) * cnst2) + (C22835 * C23012));
    const double cnst1054 = (C22529 * C18172) * cnst20;
    const double C22146 =
        C23114 - (((C22124 * C17720) * cnst2) + (C22835 * cnst1054));
    const double cnst1058 = (C22146 * C18172) * cnst20;
    const double C21334 = ((C21303 - cnst966) * cnst2) -
                          (((C21304 * C17720) * cnst2) + (C22835 * cnst1058));
    const double C23005 = (C21334 * C18172) * cnst20;
    const double C15064 = -(((C14942 * C17724) * cnst2) + (C22841 * C23005));
    const double C18023 = C15064 * p;
    const double C7942 = (C18034 - (C17827 * cnst973)) - (C18023 * cnst5);
    const double C7221 = C7942 + (xAB * C8608);
    const double C18021 = C14942 * cnst1;
    const double C23109 = (C14942 - C23005) * cnst78;
    const double cnst1079 =
        (-(((C22697 * C17720) * cnst2) + ((C22793 * C22917) * cnst20))) *
        C22917;
    const double cnst1085 =
        ((C23115 - (((C22529 * C17720) * cnst2) + (cnst1079 * cnst20))) *
         C22917) *
        cnst20;
    const double C22333 = ((C22124 - cnst1054) * cnst2) -
                          (((C22146 * C17720) * cnst2) + cnst1085);
    const double cnst1094 =
        (-(((C21334 * C17724) * cnst2) + ((C22333 * C22923) * cnst20))) *
        C22923;
    const double C18145 =
        ((C23109 - (((C15064 * C17724) * cnst2) + (cnst1094 * cnst20))) * p) *
        cnst5;
    const double C18122 =
        (((C18021 - ((C15064 * C17828) * cnst5)) - C18145) * p) * cnst5;
    const double C7951 = (C18035 - ((C7969 * C17827) * cnst5)) - C18122;
    const double C7229 = C7951 + (xAB * C8617);
    const double C620 = C7229 + (yCD * C7221);
    gz[1] += cnst0 * C620;
    gx[19] += cnst0 * C620;
    const double C634 = C7229 + (xCD * C7245);
    gz[3] += cnst0 * C634;
    gx[21] += cnst0 * C634;
    const double cnst1105 = C8608 * cnst5;
    const double cnst1107 =
        ((-(((C15606 * C17827) + C18104) * cnst5)) * cnst1) -
        (C17827 * cnst1105);
    const double C8599 = (cnst1107 + C18088) - ((C7942 * p) * cnst5);
    const double C8106 = -(((C15492 * C17827) + C18051) * cnst5);
    const double C8095 =
        (((C8106 * cnst1) - ((C8105 * C17827) * cnst5)) + C18049) -
        ((((cnst846 - ((C15269 * C17827) * cnst5)) - C18145) * p) * cnst5);
    const double C676 = (C8095 + (yAB * C8599)) + (xCD * C7290);
    gz[9] += cnst0 * C676;
    gy[18] += cnst0 * C676;
    const double C21795 =
        ((3 * (C21304 - cnst1058)) * cnst78) -
        (((C21334 * C17720) * cnst2) + ((C22333 * C22917) * cnst20));
    const double C14974 = ((3 * (C14959 - cnst970)) * cnst78) -
                          (((C14942 * C17720) * cnst2) + (C22835 * C23005));
    const double C18103 =
        (-(((C14974 * C17724) * cnst2) + ((C21795 * C22923) * cnst20))) * p;
    const double cnst1157 =
        ((((3 * C18033) - ((C15064 * C17827) * cnst5)) - (C18103 * cnst5)) *
         p) *
        cnst5;
    const double C7933 =
        ((cnst1105 - ((C7942 * C17827) * cnst5)) + C18033) - cnst1157;
    const double C613 = (C7933 + (xAB * C8599)) + (xCD * C7221);
    gz[0] += cnst0 * C613;
    gx[18] += cnst0 * C613;
    const double C22857 = t[22];
    const double cnst1159 = 1 / (p * C22857);
    const double C22860 = t[12];
    const double kab = t[20];
    const double kcd = t[19];
    const double cnst1160 = 2 * ((C22860 * kab) * kcd);
    const double C22855 = t[25];
    const double C18223 = (cnst1160 * C22855) * cnst3;
    const double C22959 = (C18223 * be) * cnst2;
    const double C18173 = t[10];
    const double cnst1163 = 1 / C18173;
    const double C22870 = t[31];
    const double C19019 = (cnst1160 * C22870) * cnst3;
    const double q = t[3];
    const double C24482 = (C19019 * q) * cnst1163;
    const double C18294 = -((yAB * C22959) + (C22841 * C24482));
    const double C22833 = t[26];
    const double C23017 = (C18294 * C22833) * cnst1159;
    const double C22858 = t[15];
    const double C18222 = (cnst1160 * C22858) * cnst3;
    const double C22921 = (C18222 * be) * cnst2;
    const double C24477 = (C18223 * q) * cnst1163;
    const double C12085 = -((yAB * C22921) + (C22841 * C24477));
    const double C22844 = C12085 * be;
    const double C22925 = C22844 * cnst2;
    const double C9981 = t[35];
    const double cnst211 = t[98];
    const double C9590 =
        ((C22925 - ((C9981 * C17720) * cnst2)) - C23017) - (C22835 * cnst211);
    const double C18346 = t[46];
    const double cnst99 = t[60];
    const double cnst1181 =
        ((-(((C18346 * C17724) * cnst2) + (C22841 * cnst99))) * C22917) *
        cnst20;
    const double C18342 = -((zAB * C22959) + (C22843 * C24482));
    const double C22996 = (C18342 * be) * cnst2;
    const double C22975 = (C19019 * be) * cnst2;
    const double C22880 = t[42];
    const double C19410 = (cnst1160 * C22880) * cnst3;
    const double C24487 = (C19410 * q) * cnst1163;
    const double C20772 = -((zAB * C22975) + (C22843 * C24487));
    const double cnst1191 = (C20772 * q) * cnst1163;
    const double C18665 = -((yAB * C22996) + (C22841 * cnst1191));
    const double C12115 = -((zAB * C22921) + (C22843 * C24477));
    const double C22846 = C12115 * be;
    const double C22928 = C22846 * cnst2;
    const double cnst1201 = (C18342 * q) * cnst1163;
    const double C11327 = -((yAB * C22928) + (C22841 * cnst1201));
    const double cnst1204 = C11327 * be;
    const double cnst1205 = cnst1204 * cnst2;
    const double C10314 = t[48];
    const double cnst1209 = (cnst1205 - ((C10314 * C17720) * cnst2)) -
                            ((C18665 * C22833) * cnst1159);
    const double C11027 = cnst1209 - cnst1181;
    const double C17798 = C11027 * p;
    const double C3279 = -(((C9590 * C17831) + C17798) * cnst5);
    const double C24500 = (C18223 - C24482) * cnst78;
    const double cnst1215 = (C18294 * be) * cnst2;
    const double C20627 = -((yAB * C22975) + (C22841 * C24487));
    const double cnst1221 = (C20627 * q) * cnst1163;
    const double C18375 = C24500 - ((yAB * cnst1215) + (C22841 * cnst1221));
    const double C23021 = (C18375 * C22833) * cnst1159;
    const double C24498 = (C18222 - C24477) * cnst78;
    const double cnst1226 = (C18294 * q) * cnst1163;
    const double C9890 = C24498 - ((yAB * C22925) + (C22841 * cnst1226));
    const double C22848 = C9890 * be;
    const double C22931 = C22848 * cnst2;
    const double C22927 = t[102];
    const double C9863 = t[99];
    const double C9847 =
        ((C22931 - ((C9863 * C17720) * cnst2)) - C23021) - (C22835 * C22927);
    const double C18315 = t[101];
    const double C22971 = t[132];
    const double cnst1239 =
        ((-(((C18315 * C17732) * cnst2) + (C22843 * C22971))) * C22917) *
        cnst20;
    const double C22963 = (C18375 * be) * cnst2;
    const double C24502 = (C19019 - C24487) * cnst78;
    const double cnst1242 = (C20627 * be) * cnst2;
    const double C22982 = (C19410 * be) * cnst2;
    const double C22884 = t[56];
    const double C19604 = (cnst1160 * C22884) * cnst3;
    const double C24488 = (C19604 * q) * cnst1163;
    const double C21013 = -((yAB * C22982) + (C22841 * C24488));
    const double cnst1249 = (C21013 * q) * cnst1163;
    const double C19071 = C24502 - ((yAB * cnst1242) + (C22841 * cnst1249));
    const double C24485 = (C19071 * q) * cnst1163;
    const double C18448 = -((zAB * C22963) + (C22843 * C24485));
    const double C24480 = (C18375 * q) * cnst1163;
    const double C10265 = -((zAB * C22931) + (C22843 * C24480));
    const double cnst1259 = C10265 * be;
    const double cnst1260 = cnst1259 * cnst2;
    const double C10072 = t[103];
    const double cnst1264 = (cnst1260 - ((C10072 * C17720) * cnst2)) -
                            ((C18448 * C22833) * cnst1159);
    const double C10057 = cnst1264 - cnst1239;
    const double C17763 = C10057 * p;
    const double C2764 = -(((C9847 * C17831) + C17763) * cnst5);
    const double C1919 = C2764 + (yAB * C3279);
    const double C17793 = C9590 * cnst1;
    const double C17741 = C3279 * cnst5;
    const double C17824 = C11027 * cnst5;
    const double C18535 = C24500 - ((zAB * C22996) + (C22843 * cnst1191));
    const double C22965 = (C18535 * be) * cnst2;
    const double cnst1279 = (C20772 * be) * cnst2;
    const double C22582 = -((zAB * C22982) + (C22843 * C24488));
    const double cnst1285 = (C22582 * q) * cnst1163;
    const double C19130 = C24502 - ((zAB * cnst1279) + (C22843 * cnst1285));
    const double C24486 = (C19130 * q) * cnst1163;
    const double C18564 = -((yAB * C22965) + (C22841 * C24486));
    const double C23024 = (C18564 * C22833) * cnst1159;
    const double C10432 = C24498 - ((zAB * C22928) + (C22843 * cnst1201));
    const double C22850 = C10432 * be;
    const double C22935 = C22850 * cnst2;
    const double C24481 = (C18535 * q) * cnst1163;
    const double C10671 = -((yAB * C22935) + (C22841 * C24481));
    const double C22851 = C10671 * be;
    const double C22937 = C22851 * cnst2;
    const double C10524 = t[63];
    const double C18523 = t[105];
    const double C10509 = ((C22937 - ((C10524 * C17720) * cnst2)) - C23024) -
                          ((C18523 * C22917) * cnst20);
    const double C17782 = C10509 * p;
    const double C17859 = C17782 * cnst5;
    const double C3433 = (C17793 - (C17831 * C17824)) - C17859;
    const double C17799 = C3433 * p;
    const double C17861 = C17799 * cnst5;
    const double C3289 = (C17793 - (C17831 * C17741)) - C17861;
    const double C17754 = C9847 * cnst1;
    const double C19134 = t[73];
    const double C19557 = t[93];
    const double cnst1312 =
        (-(((C19134 * C17724) * cnst2) + ((C19557 * C22923) * cnst20))) *
        C22923;
    const double C23087 = t[87];
    const double cnst1318 =
        ((C23087 - (((C18523 * C17724) * cnst2) + (cnst1312 * cnst20))) *
         C22917) *
        cnst20;
    const double C24501 = (C18535 - C24486) * cnst78;
    const double C24478 = C22841 * q;
    const double C24503 = (C19410 - C24488) * cnst78;
    const double C24479 = C22843 * q;
    const double C22887 = t[69];
    const double C19701 = (cnst1160 * C22887) * cnst3;
    const double C22985 = (C19604 * be) * cnst2;
    const double C22765 = -((zAB * C22985) + ((C19701 * C24479) * cnst1163));
    const double cnst1327 = (C22582 * be) * cnst2;
    const double C19553 =
        C24503 - ((zAB * cnst1327) + ((C22765 * C24479) * cnst1163));
    const double C22980 = (C19130 * be) * cnst2;
    const double C20918 = -((yAB * C22980) + ((C19553 * C24478) * cnst1163));
    const double cnst1337 = (C18564 * be) * cnst2;
    const double cnst1341 =
        ((C24501 - ((yAB * cnst1337) + ((C20918 * C24478) * cnst1163))) *
         C22833) *
        cnst1159;
    const double C24499 = (C10432 - C24481) * cnst78;
    const double C14793 =
        C24499 - ((yAB * C22937) + ((C18564 * C24478) * cnst1163));
    const double cnst1346 = C14793 * be;
    const double C10358 = t[106];
    const double C11767 =
        (((cnst1346 * cnst2) - ((C10358 * C17720) * cnst2)) - cnst1341) -
        cnst1318;
    const double C17869 = (C11767 * p) * cnst5;
    const double C17847 =
        (((C17754 - ((C10057 * C17831) * cnst5)) - C17869) * p) * cnst5;
    const double C2775 = (C17754 - ((C2764 * C17831) * cnst5)) - C17847;
    const double C728 = (C2775 + (yAB * C3289)) + (zCD * C1919);
    gx[17] += cnst0 * C728;
    gy[8] += cnst0 * C728;
    const double cnst1352 = cnst1204 * cnst5;
    const double C17772 = t[49];
    const double C3696 = (cnst1352 - (C17827 * C17772)) - (C17798 * cnst5);
    const double cnst1357 = cnst1259 * cnst5;
    const double C17850 = C17763 * cnst5;
    const double cnst228 = t[104];
    const double C2286 =
        ((cnst1357 - (C17827 * cnst228)) - C17850) + (yAB * C3696);
    const double C23910 = C12085 * cnst1;
    const double C23932 = C11327 * cnst5;
    const double C23907 = C10671 * p;
    const double C3753 = (C23910 - (C17831 * C23932)) - (C23907 * cnst5);
    const double cnst1365 = (C3753 * be) * cnst5;
    const double C17773 = t[83];
    const double C3716 = (cnst1365 - (C17827 * C17773)) - C17861;
    const double C23898 = C9890 * cnst1;
    const double C23949 = (C14793 * p) * cnst5;
    const double C10296 = (C23898 - ((C10265 * C17831) * cnst5)) - C23949;
    const double cnst1373 = (C10296 * be) * cnst5;
    const double C2929 = t[107];
    const double C2302 =
        ((cnst1373 - ((C2929 * C17827) * cnst5)) - C17847) + (yAB * C3716);
    const double C1064 = C2302 + (zCD * C2286);
    gx[38] += cnst0 * C1064;
    gy[29] += cnst0 * C1064;
    const double C2333 = t[108];
    const double C1092 = C2302 + (xCD * C2333);
    gx[42] += cnst0 * C1092;
    gy[33] += cnst0 * C1092;
    const double C23016 = (C18223 * C22833) * cnst1159;
    const double C11459 = t[28];
    const double C22918 = t[34];
    const double C9349 =
        ((C22921 - ((C11459 * C17720) * cnst2)) - C23016) - (C22835 * C22918);
    const double C23019 = (C18342 * C22833) * cnst1159;
    const double C10612 = t[40];
    const double cnst73 = t[47];
    const double C9727 =
        ((C22928 - ((C10612 * C17720) * cnst2)) - C23019) - (C22835 * cnst73);
    const double C17811 = C9727 * p;
    const double C9411 = -(((C9349 * C17831) + C17811) * cnst5);
    const double C17797 = C9411 * cnst1;
    const double C17843 = (C2764 * p) * cnst5;
    const double C3269 = (C17797 - (C17828 * C17741)) - C17843;
    const double C17796 = C9349 * cnst1;
    const double C17749 = C9727 * cnst5;
    const double C23023 = (C18535 * C22833) * cnst1159;
    const double C10405 = t[53];
    const double C22930 = t[62];
    const double C10389 =
        ((C22935 - ((C10405 * C17720) * cnst2)) - C23023) - (C22835 * C22930);
    const double cnst1402 = C10389 * cnst5;
    const double C17854 = p * cnst1402;
    const double C3522 = (C17796 - (C17831 * C17749)) - C17854;
    const double C3424 =
        ((C3522 * cnst1) - ((C3433 * C17828) * cnst5)) - C17847;
    const double C1980 = C3424 + (zAB * C3269);
    const double C770 = C1980 + (zCD * C7245);
    gx[23] += cnst0 * C770;
    gz[5] += cnst0 * C770;
    const double C1988 = C3433 + (zAB * C3279);
    const double C784 = C1980 + (yCD * C1988);
    gx[25] += cnst0 * C784;
    gz[7] += cnst0 * C784;
    const double C3492 = -(((C9727 * C17828) + C17798) * cnst5);
    const double C17802 = C9727 * cnst1;
    const double C3406 = (C17802 - (C17828 * C17824)) - C17850;
    const double C2103 = C3406 + (yAB * C3492);
    const double C3512 = -(((C3522 * C17828) + C17799) * cnst5);
    const double C2118 = C3424 + (yAB * C3512);
    const double C896 = C2118 + (zCD * C2103);
    gx[95] += cnst0 * C896;
    gy[86] += cnst0 * C896;
    const double C910 = C2118 + (yCD * C4793);
    gx[97] += cnst0 * C910;
    gy[88] += cnst0 * C910;
    const double C2992 = -(((C10389 * C17828) + C17782) * cnst5);
    const double C2172 = C2992 + (zAB * C3492);
    const double cnst1426 = C3492 * cnst5;
    const double C17862 = (C3406 * p) * cnst5;
    const double C3502 = (C17802 - (C17828 * cnst1426)) - C17862;
    const double C17776 = C10389 * cnst1;
    const double C17856 =
        (((C17776 - ((C10509 * C17828) * cnst5)) - C17869) * p) * cnst5;
    const double C3003 = (C17776 - ((C2992 * C17828) * cnst5)) - C17856;
    const double C952 = (C3003 + (zAB * C3502)) + (yCD * C2172);
    gx[103] += cnst0 * C952;
    gz[85] += cnst0 * C952;
    const double cnst1437 = C22851 * cnst5;
    const double cnst106 = t[65];
    const double C2355 =
        ((cnst1437 - (C17827 * cnst106)) - C17859) + (zAB * C3696);
    const double C23917 = C12115 * cnst1;
    const double C23902 = C10265 * p;
    const double C3723 = (C23917 - (C17828 * C23932)) - (C23902 * cnst5);
    const double cnst1445 = (C3723 * be) * cnst5;
    const double cnst318 = t[140];
    const double C3706 = (cnst1445 - (C17827 * cnst318)) - C17862;
    const double C23904 = C10432 * cnst1;
    const double C10686 = (C23904 - ((C10671 * C17828) * cnst5)) - C23949;
    const double cnst1453 = (C10686 * be) * cnst5;
    const double C3082 = t[118];
    const double C2363 =
        ((cnst1453 - ((C3082 * C17827) * cnst5)) - C17856) + (zAB * C3706);
    const double C1120 = C2363 + (yCD * C2355);
    gx[46] += cnst0 * C1120;
    gz[28] += cnst0 * C1120;
    const double C2379 = t[119];
    const double C1134 = C2363 + (xCD * C2379);
    gx[48] += cnst0 * C1134;
    gz[30] += cnst0 * C1134;
    const double C11199 = -((xAB * C22928) + (C22835 * cnst1201));
    const double C23927 = C11199 * cnst5;
    const double cnst1461 = be * C23927;
    const double C23061 = (C20772 * C22833) * cnst1159;
    const double C19919 = t[165];
    const double cnst465 = t[173];
    const double cnst1469 = (((C22996 - ((C19919 * C17724) * cnst2)) - C23061) -
                             (C22841 * cnst465)) *
                            C22917;
    const double cnst440 = t[166];
    const double C13137 =
        ((C22928 - ((C13430 * C17724) * cnst2)) - C23019) - (C22841 * cnst440);
    const double C13836 = -(((C13137 * C17720) * cnst2) + (cnst1469 * cnst20));
    const double C17948 = C13836 * p;
    const double C6187 = (cnst1461 - (C17828 * C17899)) - (C17948 * cnst5);
    const double C10417 = -((xAB * C22935) + (C22835 * C24481));
    const double cnst1484 = C10417 * be;
    const double cnst1485 = cnst1484 * cnst5;
    const double C23040 = (C19130 * C22833) * cnst1159;
    const double C19934 = t[174];
    const double C22999 = t[184];
    const double C20092 =
        ((C22965 - ((C19934 * C17724) * cnst2)) - C23040) - (C22841 * C22999);
    const double C22989 = t[175];
    const double C13342 =
        ((C22935 - ((C13227 * C17724) * cnst2)) - C23023) - (C22841 * C22989);
    const double C13327 =
        -(((C13342 * C17720) * cnst2) + ((C20092 * C22917) * cnst20));
    const double C17932 = C13327 * p;
    const double C17998 = C17932 * cnst5;
    const double C5705 = (cnst1485 - (C17828 * cnst472)) - C17998;
    const double C4908 = C5705 + (zAB * C6187);
    const double C11455 = -((xAB * C22921) + (C22835 * C24477));
    const double C23912 = C11455 * cnst1;
    const double C23905 = C10417 * p;
    const double C3519 = (C23912 - (C17831 * C23927)) - (C23905 * cnst5);
    const double cnst1511 = (C3519 * be) * cnst5;
    const double C14260 = t[157];
    const double C22987 = t[159];
    const double C12812 =
        ((C22921 - ((C14260 * C17724) * cnst2)) - C23016) - (C22841 * C22987);
    const double C23037 = (C19019 * C22833) * cnst1159;
    const double C19772 = t[158];
    const double C22995 = t[164];
    const double C19872 =
        ((C22959 - ((C19772 * C17724) * cnst2)) - C23037) - (C22841 * C22995);
    const double cnst1527 = (C19872 * C18172) * cnst20;
    const double C12432 = -(((C12812 * C17720) * cnst2) + (C22835 * cnst1527));
    const double C17943 = C12432 * cnst1;
    const double C17974 = C13836 * cnst5;
    const double C6133 = (C17943 - (C17831 * C17974)) - C17998;
    const double C17949 = C6133 * p;
    const double C18004 = C17949 * cnst5;
    const double C6205 = (cnst1511 - (C17828 * C17900)) - C18004;
    const double C24476 = C22835 * q;
    const double C18593 =
        ((C18342 - cnst1191) * cnst2) - ((zAB * C22965) + (C22843 * C24486));
    const double C10805 =
        ((C12115 - cnst1201) * cnst2) - ((zAB * C22935) + (C22843 * C24481));
    const double C22852 = C10805 * be;
    const double C22939 = C22852 * cnst2;
    const double C12027 = -((xAB * C22939) + ((C18593 * C24476) * cnst1163));
    const double C10477 =
        (C23927 - ((C10417 * C17831) * cnst5)) - ((C12027 * p) * cnst5);
    const double cnst1552 = (C10477 * be) * cnst5;
    const double C19323 = ((C20772 - cnst1285) * cnst2) -
                          ((zAB * C22980) + ((C19553 * C24479) * cnst1163));
    const double C23045 = (C19323 * C22833) * cnst1159;
    const double C22973 = (C18593 * be) * cnst2;
    const double C20163 = t[185];
    const double C20879 = t[203];
    const double C20493 = ((C22973 - ((C20163 * C17724) * cnst2)) - C23045) -
                          ((C20879 * C22923) * cnst20);
    const double C23025 = (C18593 * C22833) * cnst1159;
    const double C22994 = t[186];
    const double C13576 =
        ((C22939 - ((C13431 * C17724) * cnst2)) - C23025) - (C22841 * C22994);
    const double C18016 =
        ((-(((C13576 * C17720) * cnst2) + ((C20493 * C22917) * cnst20))) * p) *
        cnst5;
    const double C17935 = ((C17974 - ((C13327 * C17831) * cnst5)) - C18016) * p;
    const double C18000 = C17935 * cnst5;
    const double C4923 =
        ((cnst1552 - ((C5735 * C17828) * cnst5)) - C18000) + (zAB * C6205);
    const double C961 = C4923 + (zCD * C4908);
    gy[104] += cnst0 * C961;
    gz[95] += cnst0 * C961;
    const double C975 = C4923 + (yCD * C4931);
    gy[106] += cnst0 * C975;
    gz[97] += cnst0 * C975;
    const double C5980 = -(((C12432 * C17831) + C17948) * cnst5);
    const double C4724 = C6133 + (zAB * C5980);
    const double C17891 = C5980 * cnst5;
    const double C5989 = (C17943 - (C17831 * C17891)) - C18004;
    const double C17950 = C13836 * cnst1;
    const double C6142 =
        (((C5980 * cnst1) - ((C6133 * C17831) * cnst5)) + C17950) - C18000;
    const double C793 = (C6142 + (zAB * C5989)) + (zCD * C4724);
    gy[26] += cnst0 * C793;
    gz[17] += cnst0 * C793;
    const double C17970 = C13137 * p;
    const double C12873 = -(((C12812 * C17831) + C17970) * cnst5);
    const double C17945 = C12873 * cnst1;
    const double C18190 = -((xAB * C22959) + (C22835 * C24482));
    const double cnst1606 = (C18190 * be) * cnst2;
    const double C19002 = -((xAB * C22975) + (C22835 * C24487));
    const double cnst1612 = (C19002 * q) * cnst1163;
    const double C18170 = C24500 - ((xAB * cnst1606) + (C22835 * cnst1612));
    const double C23013 = (C18170 * C22833) * cnst1159;
    const double cnst1615 = C11455 * be;
    const double cnst1616 = cnst1615 * cnst2;
    const double cnst1619 = (C18190 * q) * cnst1163;
    const double C9345 = C24498 - ((xAB * cnst1616) + (C22835 * cnst1619));
    const double C22831 = C9345 * be;
    const double C22914 = C22831 * cnst2;
    const double C12285 =
        ((C22914 - ((C12165 * C17724) * cnst2)) - C23013) - (C22841 * cnst593);
    const double cnst1632 =
        ((-(((C19757 * C17732) * cnst2) + (C22843 * cnst678))) * C22923) *
        cnst20;
    const double C22961 = (C18170 * be) * cnst2;
    const double cnst1635 = (C19002 * be) * cnst2;
    const double C19433 = -((xAB * C22982) + (C22835 * C24488));
    const double cnst1641 = (C19433 * q) * cnst1163;
    const double C19041 = C24502 - ((xAB * cnst1635) + (C22835 * cnst1641));
    const double cnst1645 = (C19041 * q) * cnst1163;
    const double C19899 = -((zAB * C22961) + (C22843 * cnst1645));
    const double cnst1652 = (C18170 * q) * cnst1163;
    const double C9723 = -((zAB * C22914) + (C22843 * cnst1652));
    const double cnst1655 = C9723 * be;
    const double cnst1656 = cnst1655 * cnst2;
    const double C12373 = t[217];
    const double cnst1660 = (cnst1656 - ((C12373 * C17724) * cnst2)) -
                            ((C19899 * C22833) * cnst1159);
    const double C12520 = cnst1660 - cnst1632;
    const double C17896 = C12520 * p;
    const double C5314 = -(((C12285 * C17831) + C17896) * cnst5);
    const double C17982 = (C5314 * p) * cnst5;
    const double C5944 = (C17945 - (C17827 * C17891)) - C17982;
    const double C17944 = C12812 * cnst1;
    const double C17922 = C13137 * cnst5;
    const double cnst1666 = C13342 * cnst5;
    const double C17999 = p * cnst1666;
    const double C6439 = (C17944 - (C17831 * C17922)) - C17999;
    const double C17888 = C12285 * cnst1;
    const double C20705 = t[183];
    const double C21106 = t[202];
    const double cnst1679 =
        (-(((C20705 * C17720) * cnst2) + ((C21106 * C22917) * cnst20))) *
        C22917;
    const double C19935 = t[219];
    const double C23104 = t[199];
    const double cnst1685 =
        ((C23104 - (((C19935 * C17720) * cnst2) + (cnst1679 * cnst20))) *
         C22923) *
        cnst20;
    const double C19307 = -((xAB * C22980) + ((C19553 * C24476) * cnst1163));
    const double C18358 = -((xAB * C22965) + (C22835 * C24486));
    const double cnst1696 = (C18358 * be) * cnst2;
    const double cnst1700 =
        ((C24501 - ((xAB * cnst1696) + ((C19307 * C24476) * cnst1163))) *
         C22833) *
        cnst1159;
    const double cnst1703 = cnst1484 * cnst2;
    const double C11897 =
        C24499 - ((xAB * cnst1703) + ((C18358 * C24476) * cnst1163));
    const double cnst1706 = C11897 * be;
    const double C14422 =
        (((cnst1706 * cnst2) - ((C12652 * C17724) * cnst2)) - cnst1700) -
        cnst1685;
    const double C18009 = (C14422 * p) * cnst5;
    const double C17988 =
        (((C17888 - ((C12520 * C17831) * cnst5)) - C18009) * p) * cnst5;
    const double C6097 =
        ((C6439 * cnst1) - ((C6133 * C17827) * cnst5)) - C17988;
    const double C4693 = C6097 + (zAB * C5944);
    const double C751 = C4693 + (zCD * C7290);
    gy[20] += cnst0 * C751;
    gz[11] += cnst0 * C751;
    const double C779 = C4693 + (xCD * C4724);
    gy[24] += cnst0 * C779;
    gz[15] += cnst0 * C779;
    const double cnst1714 = C22846 * cnst5;
    const double C17954 =
        ((cnst1714 - (C17828 * cnst637)) - (C17970 * cnst5)) * cnst1;
    const double cnst1718 = C6187 * cnst5;
    const double cnst1721 = cnst1655 * cnst5;
    const double C17989 = C17896 * cnst5;
    const double C5368 = (cnst1721 - (C17828 * cnst596)) - C17989;
    const double C6169 = (C17954 - (C17827 * cnst1718)) - ((C5368 * p) * cnst5);
    const double cnst1727 = C22850 * cnst5;
    const double C5706 = (cnst1727 - ((C13227 * C17828) * cnst5)) - C17999;
    const double C17929 = C5706 * cnst1;
    const double cnst1734 = cnst1706 * cnst5;
    const double C5685 =
        (C17929 - ((C5705 * C17827) * cnst5)) -
        ((((cnst1734 - ((C12652 * C17828) * cnst5)) - C18009) * p) * cnst5);
    const double C4892 = C5685 + (zAB * C6169);
    const double C933 = C4892 + (yCD * C4884);
    gy[100] += cnst0 * C933;
    gz[91] += cnst0 * C933;
    const double C947 = C4892 + (xCD * C4908);
    gy[102] += cnst0 * C947;
    gz[93] += cnst0 * C947;
    const double C6385 = -(((C13137 * C17827) + C17948) * cnst5);
    const double C5764 = -(((C13342 * C17827) + C17932) * cnst5);
    const double C5091 = C5764 + (zAB * C6385);
    const double C17951 = C13137 * cnst1;
    const double C6079 = (C17951 - (C17827 * C17974)) - C17989;
    const double C6376 =
        (C17951 - ((C6385 * C17827) * cnst5)) - ((C6079 * p) * cnst5);
    const double C17939 = C13342 * cnst1;
    const double C5755 =
        (C17939 - ((C5764 * C17827) * cnst5)) -
        ((((C17939 - ((C13327 * C17827) * cnst5)) - C18009) * p) * cnst5);
    const double C1115 = (C5755 + (zAB * C6376)) + (xCD * C5091);
    gy[45] += cnst0 * C1115;
    gz[36] += cnst0 * C1115;
    const double cnst1766 = cnst1615 * cnst5;
    const double cnst1767 = C14989 * cnst5;
    const double C16224 =
        ((C22921 - ((C17054 * C17732) * cnst2)) - C23016) - (C22843 * C23002);
    const double C21465 =
        ((C22959 - ((C21319 * C17732) * cnst2)) - C23037) - (C22843 * C23008);
    const double cnst1783 = (C21465 * C18172) * cnst20;
    const double C15359 = -(((C16224 * C17720) * cnst2) + (C22835 * cnst1783));
    const double C18106 = C15359 * p;
    const double C15049 = (cnst1766 - (C17831 * cnst1767)) - (C18106 * cnst5);
    const double C18092 = C15049 * cnst1;
    const double C10939 = -((xAB * C22925) + (C22835 * cnst1226));
    const double C23924 = C10939 * cnst5;
    const double cnst1790 = be * C23924;
    const double C23046 = (C19410 * C22833) * cnst1159;
    const double C22233 =
        ((C22975 - ((C22109 * C17732) * cnst2)) - C23046) - (C22843 * C23011);
    const double cnst1801 = (C22233 * C18172) * cnst20;
    const double cnst1805 =
        ((-(((C21465 * C17724) * cnst2) + (C22841 * cnst1801))) * C22917) *
        cnst20;
    const double C15931 = -(((C16224 * C17724) * cnst2) + (C22841 * cnst1783));
    const double C16630 = -(((C15931 * C17720) * cnst2) + cnst1805);
    const double C18093 = C16630 * p;
    const double C8662 = (cnst1790 - (C17831 * C18034)) - (C18093 * cnst5);
    const double C18036 = C8662 * cnst5;
    const double C9875 = -((xAB * C22931) + (C22835 * C24480));
    const double cnst1819 = C9875 * be;
    const double cnst1820 = cnst1819 * cnst5;
    const double C23039 = (C19071 * C22833) * cnst1159;
    const double cnst1828 = (((C22963 - ((C21434 * C17732) * cnst2)) - C23039) -
                             (C22843 * C23009)) *
                            C22917;
    const double C15697 =
        ((C22931 - ((C15492 * C17732) * cnst2)) - C23021) - (C22843 * C23003);
    const double C15682 = -(((C15697 * C17720) * cnst2) + (cnst1828 * cnst20));
    const double C18058 = C15682 * p;
    const double C18136 = C18058 * cnst5;
    const double C8165 = (cnst1820 - (C17831 * cnst846)) - C18136;
    const double C18054 = C8165 * p;
    const double C8653 = (C18092 - (C17828 * C18036)) - (C18054 * cnst5);
    const double C18404 =
        ((C18294 - cnst1221) * cnst2) - ((yAB * C22963) + (C22841 * C24485));
    const double C10129 =
        ((C12085 - cnst1226) * cnst2) - ((yAB * C22931) + (C22841 * C24480));
    const double C22849 = C10129 * be;
    const double C22933 = C22849 * cnst2;
    const double C11779 = -((xAB * C22933) + ((C18404 * C24476) * cnst1163));
    const double cnst1857 = C11779 * be;
    const double cnst1858 = cnst1857 * cnst5;
    const double C21210 = -((yAB * C22985) + ((C19701 * C24478) * cnst1163));
    const double cnst1873 = (C21013 * be) * cnst2;
    const double C19538 =
        C24503 - ((yAB * cnst1873) + ((C21210 * C24478) * cnst1163));
    const double C22978 = (C19071 * be) * cnst2;
    const double C19275 = ((C20627 - cnst1249) * cnst2) -
                          ((yAB * C22978) + ((C19538 * C24478) * cnst1163));
    const double C23042 = (C19275 * C22833) * cnst1159;
    const double C22969 = (C18404 * be) * cnst2;
    const double C21965 = ((C22969 - ((C21524 * C17732) * cnst2)) - C23042) -
                          ((C22376 * C22924) * cnst20);
    const double C23022 = (C18404 * C22833) * cnst1159;
    const double C15843 =
        ((C22933 - ((C15607 * C17732) * cnst2)) - C23022) - (C22843 * C23006);
    const double C18152 =
        ((-(((C15843 * C17720) * cnst2) + ((C21965 * C22917) * cnst20))) * p) *
        cnst5;
    const double C18057 =
        ((cnst1858 - ((C15591 * C17831) * cnst5)) - C18152) * p;
    const double C8155 =
        (C18036 - ((C8165 * C17828) * cnst5)) - (C18057 * cnst5);
    const double C7329 = C8155 + (yAB * C8653);
    const double C711 = C7329 + (zCD * C7314);
    gz[14] += cnst0 * C711;
    gy[23] += cnst0 * C711;
    const double C725 = C7329 + (yCD * C4724);
    gz[16] += cnst0 * C725;
    gy[25] += cnst0 * C725;
    const double C18097 = C15359 * cnst1;
    const double C8869 = -(((C15359 * C17828) + C18093) * cnst5);
    const double cnst1900 = C8869 * cnst5;
    const double C18119 = C16630 * cnst5;
    const double C8788 = (C18097 - (C17828 * C18119)) - C18136;
    const double C18101 = C8788 * p;
    const double C8878 = (C18097 - (C17828 * cnst1900)) - (C18101 * cnst5);
    const double C18095 = C16630 * cnst1;
    const double C18066 = ((C18119 - ((C15682 * C17828) * cnst5)) - C18152) * p;
    const double C8797 =
        (((C8869 * cnst1) - ((C8788 * C17828) * cnst5)) + C18095) -
        (C18066 * cnst5);
    const double C893 = (C8797 + (yAB * C8878)) + (yCD * C4908);
    gz[94] += cnst0 * C893;
    gy[103] += cnst0 * C893;
    const double cnst1917 = C22844 * cnst5;
    const double C18115 = C15931 * p;
    const double C15667 = (cnst1917 - (C17831 * cnst1015)) - (C18115 * cnst5);
    const double C18090 = C15667 * cnst1;
    const double C9586 = -((yAB * C22914) + (C22841 * cnst1652));
    const double cnst1927 = (C9586 * be) * cnst5;
    const double C23038 = (C19041 * C22833) * cnst1159;
    const double cnst1935 = (((C22961 - ((C21304 * C17732) * cnst2)) - C23038) -
                             (C22843 * cnst1058)) *
                            C22923;
    const double C15167 =
        ((C22914 - ((C14959 * C17732) * cnst2)) - C23013) - (C22843 * cnst970);
    const double C15314 = -(((C15167 * C17724) * cnst2) + (cnst1935 * cnst20));
    const double C18041 = C15314 * p;
    const double C18131 = C18041 * cnst5;
    const double C7996 = (cnst1927 - (C17831 * cnst973)) - C18131;
    const double C18028 = C7996 * p;
    const double C8626 = (C18090 - (C17827 * C18036)) - (C18028 * cnst5);
    const double C18206 =
        ((C18190 - cnst1612) * cnst2) - ((xAB * C22961) + (C22835 * cnst1645));
    const double C9329 =
        ((C11455 - cnst1619) * cnst2) - ((xAB * C22914) + (C22835 * cnst1652));
    const double C22838 = C9329 * be;
    const double C22919 = C22838 * cnst2;
    const double C11574 = -((yAB * C22919) + ((C18206 * C24478) * cnst1163));
    const double cnst1964 = C11574 * be;
    const double cnst1965 = cnst1964 * cnst5;
    const double C19648 = -((xAB * C22985) + ((C19701 * C24476) * cnst1163));
    const double cnst1980 = (C19433 * be) * cnst2;
    const double C19507 =
        C24503 - ((xAB * cnst1980) + ((C19648 * C24476) * cnst1163));
    const double cnst1986 = (C19041 * be) * cnst2;
    const double C19231 = ((C19002 - cnst1641) * cnst2) -
                          ((xAB * cnst1986) + ((C19507 * C24476) * cnst1163));
    const double C23041 = (C19231 * C22833) * cnst1159;
    const double C22967 = (C18206 * be) * cnst2;
    const double C21860 = ((C22967 - ((C21334 * C17732) * cnst2)) - C23041) -
                          ((C22333 * C22924) * cnst20);
    const double C23015 = (C18206 * C22833) * cnst1159;
    const double C15152 =
        ((C22919 - ((C14942 * C17732) * cnst2)) - C23015) - (C22843 * C23005);
    const double C18108 =
        (-(((C15152 * C17724) * cnst2) + ((C21860 * C22923) * cnst20))) * p;
    const double C18146 = C18108 * cnst5;
    const double C18027 =
        ((cnst1965 - ((C15064 * C17831) * cnst5)) - C18146) * p;
    const double C7237 =
        ((C18036 - ((C7996 * C17827) * cnst5)) - (C18027 * cnst5)) +
        (xAB * C8626);
    const double C627 = C7237 + (zCD * C7221);
    gz[2] += cnst0 * C627;
    gx[20] += cnst0 * C627;
    const double C655 = C7237 + (xCD * C1988);
    gz[6] += cnst0 * C655;
    gx[24] += cnst0 * C655;
    const double C18096 = C15931 * cnst1;
    const double C9067 = -(((C15931 * C17827) + C18093) * cnst5);
    const double C8761 = (C18096 - (C17827 * C18119)) - C18131;
    const double C9058 =
        (C18096 - ((C9067 * C17827) * cnst5)) - ((C8761 * p) * cnst5);
    const double C8752 =
        (((C9067 * cnst1) - ((C8761 * C17827) * cnst5)) + C18095) -
        ((((C18119 - ((C15314 * C17827) * cnst5)) - C18146) * p) * cnst5);
    const double C991 = (C8752 + (xAB * C9058)) + (xCD * C2355);
    gz[27] += cnst0 * C991;
    gx[45] += cnst0 * C991;
    const double C10613 = t[66];
    const double C22949 = t[76];
    const double C10597 =
        ((C22939 - ((C10613 * C17720) * cnst2)) - C23025) - (C22835 * C22949);
    const double C3025 =
        (C17749 - (C17831 * cnst1402)) - ((C10597 * p) * cnst5);
    const double C2195 = C3025 + (zAB * C3522);
    const double C17750 = C3522 * cnst5;
    const double C17855 = (C3025 * p) * cnst5;
    const double C3532 = ((C17797 - (C17831 * C17750)) + C17802) - C17855;
    const double C22957 =
        ((3 * C24501) - ((zAB * C22973) + ((C19323 * C24479) * cnst1163))) *
        C22833;
    const double C23035 = C22957 * cnst1159;
    const double C17655 =
        (3 * C24499) - ((zAB * C22939) + ((C18593 * C24479) * cnst1163));
    const double C22867 = C17655 * be;
    const double C22956 = C22867 * cnst2;
    const double C10897 = t[97];
    const double C18962 = t[95];
    const double C11958 = ((C22956 - ((C10897 * C17720) * cnst2)) - C23035) -
                          ((C18962 * C22917) * cnst20);
    const double C17788 = (((3 * C17776) - ((C10597 * C17831) * cnst5)) -
                           ((C11958 * p) * cnst5)) *
                          p;
    const double C3036 =
        ((C17750 - ((C3025 * C17831) * cnst5)) + C17776) - (C17788 * cnst5);
    const double C980 = (C3036 + (zAB * C3532)) + (zCD * C2195);
    gx[107] += cnst0 * C980;
    gz[89] += cnst0 * C980;
    const double C14851 = -((yAB * C22939) + ((C18593 * C24478) * cnst1163));
    const double C10701 =
        (C23932 - ((C10671 * C17831) * cnst5)) - ((C14851 * p) * cnst5);
    const double cnst2077 = (C10701 * be) * cnst5;
    const double C23034 =
        ((-((yAB * C22973) + ((C19323 * C24478) * cnst1163))) * C22833) *
        cnst1159;
    const double C22866 = C14851 * be;
    const double C22954 = C22866 * cnst2;
    const double C10762 = t[77];
    const double C18931 = t[112];
    const double C11943 = ((C22954 - ((C10762 * C17720) * cnst2)) - C23034) -
                          ((C18931 * C22917) * cnst20);
    const double C17785 =
        ((C17824 - ((C10509 * C17831) * cnst5)) - ((C11943 * p) * cnst5)) * p;
    const double C17860 = C17785 * cnst5;
    const double C3109 = t[78];
    const double C2371 =
        ((cnst2077 - ((C3109 * C17827) * cnst5)) - C17860) + (zAB * C3716);
    const double C1127 = C2371 + (zCD * C2355);
    gx[47] += cnst0 * C1127;
    gz[29] += cnst0 * C1127;
    const double C2402 = t[79];
    const double C1155 = C2371 + (xCD * C2402);
    gx[51] += cnst0 * C1155;
    gz[33] += cnst0 * C1155;
    const double C17800 = C11027 * cnst1;
    const double C3442 =
        (((C3279 * cnst1) - ((C3433 * C17831) * cnst5)) + C17800) - C17860;
    const double C791 = (C3442 + (zAB * C3289)) + (zCD * C1988);
    gx[26] += cnst0 * C791;
    gz[8] += cnst0 * C791;
    const double C17739 = C9590 * cnst5;
    const double cnst2105 = C9847 * cnst5;
    const double C17841 = p * cnst2105;
    const double C3249 = (C17796 - (C17828 * C17739)) - C17841;
    const double C22948 = t[134];
    const double C9982 = t[130];
    const double C9966 =
        ((C22933 - ((C9982 * C17720) * cnst2)) - C23022) - (C22835 * C22948);
    const double C17844 = (C9966 * p) * cnst5;
    const double C2731 = (C17739 - (C17828 * cnst2105)) - C17844;
    const double C1896 = C2731 + (yAB * C3249);
    const double C17809 = C9590 * p;
    const double C9380 = -(((C9349 * C17828) + C17809) * cnst5);
    const double C17740 = C3249 * cnst5;
    const double C17842 = (C2731 * p) * cnst5;
    const double C3259 =
        (((C9380 * cnst1) - (C17828 * C17740)) + C17793) - C17842;
    const double cnst2133 = (C18375 - C24485) * cnst78;
    const double C22951 =
        ((3 * cnst2133) - ((yAB * C22969) + ((C19275 * C24478) * cnst1163))) *
        C22833;
    const double C23032 = C22951 * cnst1159;
    const double cnst2139 = (C9890 - C24480) * cnst78;
    const double C14590 =
        (3 * cnst2139) - ((yAB * C22933) + ((C18404 * C24478) * cnst1163));
    const double C22864 = C14590 * be;
    const double C22950 = C22864 * cnst2;
    const double C10177 = t[147];
    const double C18842 = t[145];
    const double C11710 = ((C22950 - ((C10177 * C17720) * cnst2)) - C23032) -
                          ((C18842 * C22917) * cnst20);
    const double C17761 =
        (((3 * C17754) - ((C9966 * C17828) * cnst5)) - ((C11710 * p) * cnst5)) *
        p;
    const double C17845 = C17761 * cnst5;
    const double C2742 =
        ((C17740 - ((C2731 * C17828) * cnst5)) + C17754) - C17845;
    const double C700 = (C2742 + (yAB * C3259)) + (yCD * C1896);
    gx[13] += cnst0 * C700;
    gy[4] += cnst0 * C700;
    const double C14664 = -((zAB * C22933) + ((C18404 * C24479) * cnst1163));
    const double C23931 = C14664 * p;
    const double C10280 =
        (C23932 - ((C10265 * C17828) * cnst5)) - (C23931 * cnst5);
    const double cnst2162 = (C10280 * be) * cnst5;
    const double C23033 =
        ((-((zAB * C22969) + ((C19275 * C24479) * cnst1163))) * C22833) *
        cnst1159;
    const double C22865 = C14664 * be;
    const double C22952 = C22865 * cnst2;
    const double C10222 = t[135];
    const double C18858 = t[151];
    const double C11738 = ((C22952 - ((C10222 * C17720) * cnst2)) - C23033) -
                          ((C18858 * C22917) * cnst20);
    const double C17819 = C11738 * p;
    const double C17851 =
        (((C17824 - ((C10057 * C17828) * cnst5)) - (C17819 * cnst5)) * p) *
        cnst5;
    const double C2902 = t[137];
    const double C2294 =
        ((cnst2162 - ((C2902 * C17827) * cnst5)) - C17851) + (yAB * C3706);
    const double C1057 = C2294 + (yCD * C2286);
    gx[37] += cnst0 * C1057;
    gy[28] += cnst0 * C1057;
    const double C2310 = t[138];
    const double C1071 = C2294 + (xCD * C2310);
    gx[39] += cnst0 * C1071;
    gy[30] += cnst0 * C1071;
    const double C3415 =
        (((C3492 * cnst1) - ((C3406 * C17828) * cnst5)) + C17800) - C17851;
    const double C889 = (C3415 + (yAB * C3502)) + (yCD * C2103);
    gx[94] += cnst0 * C889;
    gy[85] += cnst0 * C889;
    const double C5818 =
        (C17922 - (C17831 * cnst1666)) - ((C13576 * p) * cnst5);
    const double C5138 = C5818 + (zAB * C6439);
    const double C17923 = C6439 * cnst5;
    const double C18001 = (C5818 * p) * cnst5;
    const double C6448 = ((C17945 - (C17831 * C17923)) + C17951) - C18001;
    const double C13707 = t[206];
    const double C20522 = t[204];
    const double C14812 = ((C22956 - ((C13707 * C17724) * cnst2)) - C23035) -
                          ((C20522 * C22923) * cnst20);
    const double C17941 = (((3 * C17939) - ((C13576 * C17831) * cnst5)) -
                           ((C14812 * p) * cnst5)) *
                          p;
    const double C5827 =
        ((C17923 - ((C5818 * C17831) * cnst5)) + C17939) - (C17941 * cnst5);
    const double C1171 = (C5827 + (zAB * C6448)) + (zCD * C5138);
    gy[53] += cnst0 * C1171;
    gz[44] += cnst0 * C1171;
    const double C11634 = -((zAB * C22919) + ((C18206 * C24479) * cnst1163));
    const double C22894 = C11634 * be;
    const double cnst2221 = C22894 * cnst5;
    const double C23057 =
        ((-((zAB * C22967) + ((C19231 * C24479) * cnst1163))) * C22833) *
        cnst1159;
    const double C22991 = C22894 * cnst2;
    const double C14348 = ((C22991 - ((C12358 * C17724) * cnst2)) - C23057) -
                          ((C20316 * C22923) * cnst20);
    const double C17963 = C14348 * p;
    const double C18010 = C17963 * cnst5;
    const double C5350 =
        (cnst1718 - ((C5368 * C17827) * cnst5)) -
        ((((cnst2221 - ((C12358 * C17828) * cnst5)) - C18010) * p) * cnst5);
    const double C4754 = C5350 + (xAB * C6169);
    const double C807 = C4754 + (yCD * C4746);
    gy[82] += cnst0 * C807;
    gx[91] += cnst0 * C807;
    const double C821 = C4754 + (xCD * C2103);
    gy[84] += cnst0 * C821;
    gx[93] += cnst0 * C821;
    const double C6070 =
        (((C6385 * cnst1) - ((C6079 * C17827) * cnst5)) + C17950) -
        ((((C17974 - ((C12520 * C17827) * cnst5)) - C18010) * p) * cnst5);
    const double C989 = (C6070 + (xAB * C6376)) + (xCD * C2286);
    gy[27] += cnst0 * C989;
    gx[36] += cnst0 * C989;
    const double C17889 = C12432 * cnst5;
    const double cnst2252 = C12285 * cnst5;
    const double C17978 = p * cnst2252;
    const double C5926 = (C17944 - (C17827 * C17889)) - C17978;
    const double C12270 =
        ((C22919 - ((C12148 * C17724) * cnst2)) - C23015) - (C22841 * C22990);
    const double C17977 = (C12270 * p) * cnst5;
    const double C5260 = (C17889 - (C17827 * cnst2252)) - C17977;
    const double C4539 = C5260 + (xAB * C5926);
    const double C17959 = C12432 * p;
    const double cnst2266 = C5926 * cnst5;
    const double cnst2268 =
        ((-(((C12812 * C17827) + C17959) * cnst5)) * cnst1) -
        (C17827 * cnst2266);
    const double C5917 = (cnst2268 + C17943) - ((C5260 * p) * cnst5);
    const double C18681 = ((3 * (C18170 - cnst1645)) * cnst78) -
                          ((xAB * C22967) + ((C19231 * C24476) * cnst1163));
    const double C23026 = (C18681 * C22833) * cnst1159;
    const double C11440 = ((3 * (C9345 - cnst1652)) * cnst78) -
                          ((xAB * C22919) + ((C18206 * C24476) * cnst1163));
    const double C22853 = C11440 * be;
    const double C22941 = C22853 * cnst2;
    const double C14275 = ((C22941 - ((C12180 * C17724) * cnst2)) - C23026) -
                          ((C20249 * C22923) * cnst20);
    const double C18005 = (C14275 * p) * cnst5;
    const double C5251 =
        ((cnst2266 - ((C5260 * C17827) * cnst5)) + C17888) -
        (((((3 * C17888) - ((C12270 * C17827) * cnst5)) - C18005) * p) * cnst5);
    const double C611 = (C5251 + (xAB * C5917)) + (xCD * C4539);
    gy[0] += cnst0 * C611;
    gx[9] += cnst0 * C611;
    const double C18098 = C16224 * cnst1;
    const double C18067 = C15931 * cnst5;
    const double cnst2305 = C15697 * cnst5;
    const double C18137 = p * cnst2305;
    const double C9094 = (C18098 - (C17828 * C18067)) - C18137;
    const double C18140 = (C15843 * p) * cnst5;
    const double C8302 = (C18067 - (C17828 * cnst2305)) - C18140;
    const double C7728 = C8302 + (yAB * C9094);
    const double C18099 = (-(((C16224 * C17828) + C18115) * cnst5)) * cnst1;
    const double cnst2313 = C9094 * cnst5;
    const double C9103 =
        ((C18099 - (C17828 * cnst2313)) + C18096) - ((C8302 * p) * cnst5);
    const double C18065 = C15697 * cnst1;
    const double C17403 = ((C22950 - ((C15798 * C17732) * cnst2)) - C23032) -
                          ((C21950 * C22924) * cnst20);
    const double C18154 = (C17403 * p) * cnst5;
    const double C8311 =
        ((cnst2313 - ((C8302 * C17828) * cnst5)) + C18065) -
        (((((3 * C18065) - ((C15843 * C17828) * cnst5)) - C18154) * p) * cnst5);
    const double C1082 = (C8311 + (yAB * C9103)) + (yCD * C7728);
    gz[40] += cnst0 * C1082;
    gy[49] += cnst0 * C1082;
    const double cnst2336 = 0.5 * cnst0;
    const double C8221 =
        ((3 * C18050) - ((C15607 * C17828) * cnst5)) - ((C15798 * p) * cnst5);
    const double C6900 = C8221 + (yAB * C8136);
    const double C8146 =
        (((C15637 * cnst5) - ((C8136 * C17828) * cnst5)) + C18050) -
        ((C8221 * p) * cnst5);
    const double C17388 = (4 * C23110) - (((C15798 * C17724) * cnst2) +
                                          ((C21950 * C22923) * cnst20));
    const double cnst2370 = (((4 * C18062) - ((C15798 * C17828) * cnst5)) -
                             ((C17388 * p) * cnst5)) *
                            p;
    const double C8230 =
        (((3 * cnst1027) - ((C8221 * C17828) * cnst5)) + C18062) -
        (cnst2370 * cnst5);
    const double C326 = (C8230 + (yAB * C8146)) + (yCD * C6900);
    const double cnst2372 = cnst2336 * C326;
    const double C6693 = C7969 + (yAB * C7884);
    const double C7894 = (C18022 - ((C7884 * C17828) * cnst5)) - C18123;
    const double C137 = (C7978 + (yAB * C7894)) + (yCD * C6693);
    const double cnst2379 = cnst2336 * C137;
    gz[121] += cnst2379 - cnst2372;
    gy[130] += cnst2379 - cnst2372;
    const double C6831 = C8135 + (xAB * C8136);
    const double C263 = (C8145 + (xAB * C8146)) + (yCD * C6831);
    const double cnst2383 = cnst2336 * C263;
    const double C7883 = -(((C14942 * C17828) + C18023) * cnst5);
    const double C6624 = C7883 + (xAB * C7884);
    const double C74 =
        (((C18021 - ((C7883 * C17828) * cnst5)) - C18122) + (xAB * C7894)) +
        (yCD * C6624);
    const double cnst2393 = cnst2336 * C74;
    gz[112] += cnst2393 - cnst2383;
    gx[130] += cnst2393 - cnst2383;
    const double C8194 = -(((C15607 * C17827) + C18055) * cnst5);
    const double C6876 = C8194 + (yAB * C8106);
    const double C8116 = -(((C8136 * C17827) + C18052) * cnst5);
    const double C6884 = (yAB * C8116) - (((C8221 * C17827) + C18056) * cnst5);
    const double C305 = C6884 + (yCD * C6876);
    const double cnst2406 = cnst2336 * C305;
    const double C7854 =
        (cnst1767 - ((C14959 * C17827) * cnst5)) - (C22837 * C18021);
    const double C6669 = C7942 + (yAB * C7854);
    const double C7864 =
        ((C15019 * cnst5) - ((C7884 * C17827) * cnst5)) - ((C7883 * p) * cnst5);
    const double C6677 = C7951 + (yAB * C7864);
    const double C116 = C6677 + (yCD * C6669);
    const double cnst2420 = cnst2336 * C116;
    gz[118] += cnst2420 - cnst2406;
    gy[127] += cnst2420 - cnst2406;
    const double C319 = C6884 + (xCD * C6900);
    const double cnst2422 = cnst2336 * C319;
    const double C130 = C6677 + (xCD * C6693);
    const double cnst2424 = cnst2336 * C130;
    gz[120] += cnst2424 - cnst2422;
    gy[129] += cnst2424 - cnst2422;
    const double C8096 =
        (C18050 - ((C8106 * C17827) * cnst5)) - ((C8105 * p) * cnst5);
    const double C8185 =
        (C18062 - ((C8194 * C17827) * cnst5)) -
        ((((C18062 - ((C15591 * C17827) * cnst5)) - C18148) * p) * cnst5);
    const double C298 = (C8185 + (yAB * C8096)) + (xCD * C6876);
    const double cnst2440 = cnst2336 * C298;
    const double cnst2448 =
        (((C18102 - (C17827 * cnst1767)) - (C22837 * C18022)) * cnst5) -
        ((C7854 * C17827) * cnst5);
    const double C7853 =
        ((3 * C18022) - ((C14942 * C17827) * cnst5)) - ((C14974 * p) * cnst5);
    const double C7844 = (cnst2448 + C18022) - ((C7853 * p) * cnst5);
    const double C109 = (C7933 + (yAB * C7844)) + (xCD * C6669);
    const double cnst2459 = cnst2336 * C109;
    gz[117] += cnst2459 - cnst2440;
    gy[126] += cnst2459 - cnst2440;
    const double C18044 = C15359 * cnst5;
    const double cnst2462 = C15167 * cnst5;
    const double C18125 = p * cnst2462;
    const double C8842 = (C18098 - (C17827 * C18044)) - C18125;
    const double C18124 = (C15152 * p) * cnst5;
    const double C8023 = (C18044 - (C17827 * cnst2462)) - C18124;
    const double C7428 = C8023 + (xAB * C8842);
    const double cnst2471 = C8842 * cnst5;
    const double cnst2473 =
        ((-(((C16224 * C17827) + C18106) * cnst5)) * cnst1) -
        (C17827 * cnst2471);
    const double C8833 = (cnst2473 + C18097) - ((C8023 * p) * cnst5);
    const double C18043 = C15167 * cnst1;
    const double C17098 = ((C22941 - ((C14974 * C17732) * cnst2)) - C23026) -
                          ((C21795 * C22924) * cnst20);
    const double C18144 = (C17098 * p) * cnst5;
    const double C8014 =
        ((cnst2471 - ((C8023 * C17827) * cnst5)) + C18043) -
        (((((3 * C18043) - ((C15152 * C17827) * cnst5)) - C18144) * p) * cnst5);
    const double C802 = (C8014 + (xAB * C8833)) + (xCD * C7428);
    gz[81] += cnst0 * C802;
    gx[99] += cnst0 * C802;
    const double C6807 = C8105 + (xAB * C8106);
    const double C235 = (C8095 + (xAB * C8096)) + (xCD * C6807);
    const double cnst2497 = cnst2336 * C235;
    const double C6600 = C7853 + (xAB * C7854);
    const double C17040 = (4 * C23109) - (((C14974 * C17720) * cnst2) +
                                          ((C21795 * C22917) * cnst20));
    const double cnst2519 = (((4 * C18021) - ((C14974 * C17827) * cnst5)) -
                             ((C17040 * p) * cnst5)) *
                            p;
    const double C7843 =
        ((((3 * C7854) * cnst1) - ((C7853 * C17827) * cnst5)) + C18021) -
        (cnst2519 * cnst5);
    const double C46 = (C7843 + (xAB * C7844)) + (xCD * C6600);
    const double cnst2521 = cnst2336 * C46;
    gz[108] += cnst2521 - cnst2497;
    gx[126] += cnst2521 - cnst2497;
    const double C3726 = t[116];
    const double C2241 = (C3406 - C3723) + (xAB * C3726);
    const double C23937 = C18222 * cnst1;
    const double cnst2526 = C12115 * cnst5;
    const double C23354 = (C23937 - (C17831 * cnst2526)) - (C22837 * C23904);
    const double C23919 = C23354 * cnst1;
    const double C23946 = (C10296 * p) * cnst5;
    const double C3743 = (C23919 - ((C3753 * C17828) * cnst5)) - C23946;
    const double C3746 = t[125];
    const double C2256 = (C3424 - C3743) + (xAB * C3746);
    gx[32] += cnst0 * (C2256 + (zCD * C2241));
    const double C3756 = t[64];
    const double C2264 = (C3433 - C3753) + (xAB * C3756);
    gx[34] += cnst0 * (C2256 + (yCD * C2264));
    const double C6214 = t[177];
    const double C4862 = (C6133 - C3519) + (yAB * C6214);
    const double C23916 = C11199 * cnst1;
    const double C23939 = C11199 * p;
    const double C23167 = -(((C11455 * C17831) + C23939) * cnst5);
    const double C23913 = C23167 * cnst1;
    const double C23906 = C10477 * p;
    const double C3529 =
        ((C23913 - ((C3519 * C17831) * cnst5)) + C23916) - (C23906 * cnst5);
    const double C6223 = t[196];
    gy[98] += cnst0 * (((C6142 - C3529) + (yAB * C6223)) + (zCD * C4862));
    const double C6403 = -(((C6439 * C17827) + C17949) * cnst5);
    const double C5782 = -(((C5818 * C17827) + C17935) * cnst5);
    const double C5107 = C5782 + (zAB * C6403);
    const double C1129 = C5107 + (zCD * C5091);
    gy[47] += cnst0 * C1129;
    gz[38] += cnst0 * C1129;
    const double C1157 = C5107 + (xCD * C5138);
    gy[51] += cnst0 * C1157;
    gz[42] += cnst0 * C1157;
    const double C23896 = C9723 * p;
    const double C3459 = (C23917 - (C17827 * C23927)) - (C23896 * cnst5);
    const double C4815 = (C6079 - C3459) + (yAB * C6160);
    const double C23888 = C9345 * cnst1;
    const double C23948 = (C11897 * p) * cnst5;
    const double C9755 = (C23888 - ((C9723 * C17831) * cnst5)) - C23948;
    const double C23945 = (C9755 * p) * cnst5;
    const double C3479 = (C23919 - ((C3519 * C17827) * cnst5)) - C23945;
    const double C4831 = (C6097 - C3479) + (yAB * C6178);
    gy[92] += cnst0 * (C4831 + (zCD * C4815));
    gy[96] += cnst0 * (C4831 + (xCD * C4862));
    const double C9076 = -(((C9094 * C17827) + C18101) * cnst5);
    const double C8284 = -(((C8302 * C17827) + C18066) * cnst5);
    const double C7712 = C8284 + (yAB * C9076);
    const double C1061 = C7712 + (yCD * C5091);
    gz[37] += cnst0 * C1061;
    gy[46] += cnst0 * C1061;
    const double C1075 = C7712 + (xCD * C7728);
    gz[39] += cnst0 * C1075;
    gy[48] += cnst0 * C1075;
    const double C23899 = C9875 * p;
    const double C3246 = (C23912 - (C17828 * C23924)) - (C23899 * cnst5);
    const double C7383 = (C8788 - C3246) + (zAB * C8635);
    const double C23909 = C10939 * cnst1;
    const double C23938 = C10939 * p;
    const double C23158 = -(((C11455 * C17828) + C23938) * cnst5);
    const double C9905 =
        (C23924 - ((C9875 * C17828) * cnst5)) - ((C11779 * p) * cnst5);
    const double C23900 = C9905 * p;
    const double C3256 =
        (((C23158 * cnst1) - ((C3246 * C17828) * cnst5)) + C23909) -
        (C23900 * cnst5);
    gz[22] += cnst0 * (((C8797 - C3256) + (zAB * C8644)) + (yCD * C7383));
    const double C23891 = C9586 * p;
    const double C3216 = (C23910 - (C17827 * C23924)) - (C23891 * cnst5);
    const double C7359 = (C8761 - C3216) + (zAB * C8608);
    const double cnst2611 = C12085 * cnst5;
    const double C23256 = (C23937 - (C17828 * cnst2611)) - (C22837 * C23898);
    const double C18310 = -((xAB * C22963) + (C22835 * C24485));
    const double cnst2627 = cnst1819 * cnst2;
    const double C11692 =
        cnst2139 - ((xAB * cnst2627) + ((C18310 * C24476) * cnst1163));
    const double C23947 = (C11692 * p) * cnst5;
    const double C9602 = (C23888 - ((C9586 * C17828) * cnst5)) - C23947;
    const double C23943 = (C9602 * p) * cnst5;
    const double C3226 =
        ((C23256 * cnst1) - ((C3246 * C17827) * cnst5)) - C23943;
    const double cnst2642 =
        (-(((C22190 * C17720) * cnst2) + ((C22618 * C22917) * cnst20))) *
        C22917;
    const double cnst2648 =
        ((cnst901 - (((C21435 * C17720) * cnst2) + (cnst2642 * cnst20))) *
         C22924) *
        cnst20;
    const double C19291 = -((xAB * C22978) + ((C19538 * C24476) * cnst1163));
    const double cnst2656 = (C18310 * be) * cnst2;
    const double cnst2659 =
        (cnst2133 - ((xAB * cnst2656) + ((C19291 * C24476) * cnst1163))) *
        C22833;
    const double cnst2661 = C11692 * be;
    const double cnst2666 = ((cnst2661 * cnst2) - ((C15269 * C17732) * cnst2)) -
                            (cnst2659 * cnst1159);
    const double C18149 = ((cnst2666 - cnst2648) * p) * cnst5;
    const double C18133 =
        (((C18043 - ((C15314 * C17828) * cnst5)) - C18149) * p) * cnst5;
    const double C7367 =
        ((((C9094 * cnst1) - ((C8788 * C17827) * cnst5)) - C18133) - C3226) +
        (zAB * C8617);
    gz[19] += cnst0 * (C7367 + (yCD * C7359));
    gz[21] += cnst0 * (C7367 + (xCD * C7383));
    const double cnst2671 = C22848 * cnst5;
    const double C8166 = (cnst2671 - ((C15492 * C17831) * cnst5)) - C18137;
    const double cnst2678 = C22849 * cnst5;
    const double C8248 = (cnst2678 - ((C15607 * C17831) * cnst5)) - C18140;
    const double C8156 =
        ((C15667 * cnst5) - ((C8166 * C17828) * cnst5)) - ((C8248 * p) * cnst5);
    const double C6846 = C8155 + (xAB * C8156);
    const double C270 = C6846 + (zCD * C6831);
    const double cnst2685 = cnst2336 * C270;
    const double cnst2687 = C22831 * cnst5;
    const double C7914 = (cnst2687 - ((C14959 * C17831) * cnst5)) - C18125;
    const double C7904 = -(((C7914 * C17828) + C18028) * cnst5);
    const double cnst2695 = C22838 * cnst5;
    const double C7913 = (cnst2695 - ((C14942 * C17831) * cnst5)) - C18124;
    const double C6639 = (xAB * C7904) - (((C7913 * C17828) + C18027) * cnst5);
    const double C81 = C6639 + (zCD * C6624);
    const double cnst2702 = cnst2336 * C81;
    gz[113] += cnst2702 - cnst2685;
    gx[131] += cnst2702 - cnst2685;
    const double C2765 = t[109];
    const double C1574 = C2929 + (zAB * C2765);
    const double C6854 = 1 * C1574;
    const double C284 = C6846 + (yCD * C6854);
    const double cnst2705 = cnst2336 * C284;
    const double C6647 = C7913 + (xAB * C7914);
    const double C95 = C6639 + (yCD * C6647);
    const double cnst2708 = cnst2336 * C95;
    gz[115] += cnst2708 - cnst2705;
    gx[133] += cnst2708 - cnst2705;
    const double cnst2717 =
        ((-(((C12085 * C17827) + C23938) * cnst5)) * cnst1) -
        ((C3216 * C17827) * cnst5);
    const double C23922 = C11574 * p;
    const double C9570 =
        (C23924 - ((C9586 * C17827) * cnst5)) - (C23922 * cnst5);
    const double C3206 = (cnst2717 + C23909) - ((C9570 * p) * cnst5);
    gz[18] += cnst0 * (((C8752 - C3206) + (zAB * C8599)) + (xCD * C7359));
    const double C8050 = -(((C15167 * C17828) + C18041) * cnst5);
    const double C8851 = (C18099 - (C17827 * cnst1900)) - ((C8050 * p) * cnst5);
    const double C8032 =
        (cnst1900 - ((C8050 * C17827) * cnst5)) -
        (((-(((C15152 * C17828) + C18108) * cnst5)) * p) * cnst5);
    const double C7436 = C8032 + (xAB * C8851);
    const double C809 = C7436 + (yCD * C7428);
    gz[82] += cnst0 * C809;
    gx[100] += cnst0 * C809;
    const double C823 = C7436 + (xCD * C2172);
    gz[84] += cnst0 * C823;
    gx[102] += cnst0 * C823;
    const double C23940 = C11327 * p;
    const double C23918 = (-(((C12115 * C17828) + C23940) * cnst5)) * cnst1;
    const double C11069 = -((xAB * cnst1205) + ((C18665 * C24476) * cnst1163));
    const double C23914 = C11069 * p;
    const double C3489 = -(((C11199 * C17828) + C23914) * cnst5);
    const double C12100 = -((yAB * cnst1656) + ((C19899 * C24478) * cnst1163));
    const double C23926 = C12100 * p;
    const double C9739 = -(((C9723 * C17828) + C23926) * cnst5);
    const double C3469 =
        (C23918 - ((C3489 * C17827) * cnst5)) - ((C9739 * p) * cnst5);
    const double C23098 = t[168];
    const double C12698 = (((C22925 - ((C12812 * C17724) * cnst2)) - C23017) -
                           (C22841 * cnst1527)) +
                          C23098;
    const double C20565 = t[163];
    const double C23000 = t[172];
    const double C20632 =
        ((C22975 - ((C20565 * C17724) * cnst2)) - C23046) - (C22841 * C23000);
    const double cnst2785 = (C20632 * C18172) * cnst20;
    const double cnst2792 = (cnst1215 - ((C19872 * C17724) * cnst2)) -
                            ((C20627 * C22833) * cnst1159);
    const double C23103 = t[170];
    const double C19887 = (cnst2792 - (C22841 * cnst2785)) + C23103;
    const double C22988 = (C19887 * C18172) * cnst20;
    const double C12903 = -(((C12698 * C17732) * cnst2) + (C22843 * C22988));
    const double C17914 = C12903 * p;
    const double C17953 = t[229];
    const double C6412 =
        ((cnst1352 - (C17828 * C17922)) + C17953) - (C17914 * cnst5);
    const double cnst2799 = (C11069 * be) * cnst5;
    const double C23050 = (C19604 * C22833) * cnst1159;
    const double C21018 =
        ((C22982 - ((C20973 * C17724) * cnst2)) - C23050) - (C22841 * C23001);
    const double cnst2811 = (C21018 * C18172) * cnst20;
    const double cnst2818 = (cnst1242 - ((C20632 * C17724) * cnst2)) -
                            ((C21013 * C22833) * cnst1159);
    const double C20647 = (cnst2818 - (C22841 * cnst2811)) + C23105;
    const double C22998 = (C20647 * C18172) * cnst20;
    const double cnst2823 =
        ((-(((C19887 * C17732) * cnst2) + (C22843 * C22998))) * C22917) *
        cnst20;
    const double C12888 = -(((C12903 * C17720) * cnst2) + cnst2823);
    const double C17913 = C12888 * p;
    const double C6106 =
        ((cnst2799 - (C17828 * C17974)) + C17952) - (C17913 * cnst5);
    const double cnst2832 = (C12100 * be) * cnst5;
    const double cnst2837 = (C19887 - C22998) * cnst78;
    const double C23052 = (C19701 * C22833) * cnst1159;
    const double C21215 = ((C22985 - ((C21156 * C17724) * cnst2)) - C23052) -
                          ((C21252 * C22923) * cnst20);
    const double cnst2851 = (cnst1873 - ((C21018 * C17724) * cnst2)) -
                            ((C21210 * C22833) * cnst1159);
    const double C21077 = (cnst2851 - ((C21215 * C22923) * cnst20)) + C23106;
    const double cnst2858 =
        (-(((C20647 * C17720) * cnst2) + ((C21077 * C22917) * cnst20))) *
        C22917;
    const double C19888 = -(((C19887 * C17720) * cnst2) + (C22835 * C22998));
    const double cnst2867 =
        (cnst2837 - (((C19888 * C17720) * cnst2) + (cnst2858 * cnst20))) *
        C22924;
    const double cnst2869 = (C12698 - C22988) * cnst78;
    const double C12682 = -(((C12698 * C17720) * cnst2) + (C22835 * C22988));
    const double C12475 =
        cnst2869 - (((C12682 * C17720) * cnst2) + ((C19888 * C22917) * cnst20));
    const double C17966 =
        (-(((C12475 * C17732) * cnst2) + (cnst2867 * cnst20))) * p;
    const double C18011 = C17966 * cnst5;
    const double C17990 =
        ((((cnst2832 - ((C12520 * C17828) * cnst5)) + C17898) - C18011) * p) *
        cnst5;
    const double C4823 =
        ((((C6412 * cnst1) - ((C6106 * C17827) * cnst5)) - C17990) - C3469) +
        (yAB * C6169);
    gy[91] += cnst0 * (C4823 + (yCD * C4815));
    const double C4839 = (C6106 - C3489) + (yAB * C6187);
    gy[93] += cnst0 * (C4823 + (xCD * C4839));
    const double C3693 = -(((C11327 * C17827) + C23914) * cnst5);
    const double C5593 = -(((C12903 * C17827) + C17913) * cnst5);
    const double C5022 = (C5593 - C3693) + (yAB * C6385);
    const double C23921 = C11327 * cnst1;
    const double C11053 =
        (C23921 - ((C11069 * C17827) * cnst5)) - (C23926 * cnst5);
    const double C3683 =
        (C23921 - ((C3693 * C17827) * cnst5)) - ((C11053 * p) * cnst5);
    const double C17920 = C12903 * cnst1;
    const double C5584 =
        (C17920 - ((C5593 * C17827) * cnst5)) -
        ((((C17920 - ((C12888 * C17827) * cnst5)) - C18011) * p) * cnst5);
    gy[36] += cnst0 * (((C5584 - C3683) + (yAB * C6376)) + (xCD * C5022));
    const double C3276 = -(((C10939 * C17831) + C23914) * cnst5);
    const double C11839 = -((xAB * cnst1260) + ((C18448 * C24476) * cnst1163));
    const double C23930 = C11839 * p;
    const double C9934 = -(((C9875 * C17831) + C23930) * cnst5);
    const double C23901 = C9934 * p;
    const double C3266 =
        (C23913 - ((C3276 * C17828) * cnst5)) - (C23901 * cnst5);
    const double C16021 = (((C22928 - ((C16224 * C17732) * cnst2)) - C23019) -
                           (C22843 * cnst1783)) +
                          C23107;
    const double C21480 = (((C22996 - ((C21465 * C17732) * cnst2)) - C23061) -
                           (C22843 * cnst1801)) +
                          C23112;
    const double C23004 = (C21480 * C18172) * cnst20;
    const double C16005 = -(((C16021 * C17720) * cnst2) + (C22835 * C23004));
    const double C18073 = C16005 * p;
    const double C8896 =
        ((cnst1461 - (C17831 * C18044)) + C18091) - (C18073 * cnst5);
    const double C22588 =
        ((C22982 - ((C22514 * C17732) * cnst2)) - C23050) - (C22843 * C23012);
    const double cnst2962 = (C22588 * C18172) * cnst20;
    const double cnst2969 = (cnst1279 - ((C22233 * C17732) * cnst2)) -
                            ((C22582 * C22833) * cnst1159);
    const double C22248 = (cnst2969 - (C22843 * cnst2962)) + C23114;
    const double C23010 = (C22248 * C18172) * cnst20;
    const double C21638 = -(((C21480 * C17724) * cnst2) + (C22841 * C23010));
    const double C16136 = -(((C16021 * C17724) * cnst2) + (C22841 * C23004));
    const double C16121 =
        -(((C16136 * C17720) * cnst2) + ((C21638 * C22917) * cnst20));
    const double C18077 = C16121 * p;
    const double C8815 =
        ((cnst2799 - (C17831 * C18119)) + C18088) - (C18077 * cnst5);
    const double cnst2987 = (C11839 * be) * cnst5;
    const double C23113 = (C21480 - C23010) * cnst78;
    const double C22771 = ((C22985 - ((C22697 * C17732) * cnst2)) - C23052) -
                          ((C22793 * C22924) * cnst20);
    const double cnst3005 = (cnst1327 - ((C22588 * C17732) * cnst2)) -
                            ((C22765 * C22833) * cnst1159);
    const double C22647 = (cnst3005 - ((C22771 * C22924) * cnst20)) + C23115;
    const double cnst3012 =
        (-(((C22248 * C17724) * cnst2) + ((C22647 * C22923) * cnst20))) *
        C22923;
    const double cnst3018 =
        ((C23113 - (((C21638 * C17724) * cnst2) + (cnst3012 * cnst20))) *
         C22917) *
        cnst20;
    const double C23108 = (C16021 - C23004) * cnst78;
    const double C15975 =
        C23108 - (((C16136 * C17724) * cnst2) + ((C21638 * C22923) * cnst20));
    const double C18153 =
        ((-(((C15975 * C17720) * cnst2) + cnst3018)) * p) * cnst5;
    const double C18060 =
        (((cnst2987 - ((C15682 * C17831) * cnst5)) + C18049) - C18153) * p;
    const double cnst3027 =
        (((C8896 * cnst1) - ((C8815 * C17828) * cnst5)) - (C18060 * cnst5)) -
        C3266;
    const double C7398 = cnst3027 + (zAB * C8653);
    gz[23] += cnst0 * (C7398 + (zCD * C7383));
    const double C7406 = (C8815 - C3276) + (zAB * C8662);
    gz[25] += cnst0 * (C7398 + (yCD * C7406));
    const double C8387 = -(((C16005 * C17828) + C18077) * cnst5);
    const double C7590 = (C8387 - C3489) + (zAB * C8869);
    const double C11084 =
        (C23916 - ((C11069 * C17828) * cnst5)) - (C23930 * cnst5);
    const double C23920 = C11084 * p;
    const double C3499 =
        (C23916 - ((C3489 * C17828) * cnst5)) - (C23920 * cnst5);
    const double C18071 = C16005 * cnst1;
    const double C18079 = ((C18071 - ((C16121 * C17828) * cnst5)) - C18153) * p;
    const double C8397 =
        (C18071 - ((C8387 * C17828) * cnst5)) - (C18079 * cnst5);
    gz[103] += cnst0 * (((C8397 - C3499) + (zAB * C8878)) + (yCD * C7590));
    const double C23265 = -(((C12085 * C17831) + C23940) * cnst5);
    const double C23911 = C23265 * cnst1;
    const double C9617 = -(((C9586 * C17831) + C23926) * cnst5);
    const double C23893 = C9617 * p;
    const double C3236 =
        (C23911 - ((C3276 * C17827) * cnst5)) - (C23893 * cnst5);
    const double C18078 = C16136 * p;
    const double C9121 =
        ((cnst1352 - (C17831 * C18067)) + C18089) - (C18078 * cnst5);
    const double cnst3083 =
        (-(((C22248 * C17720) * cnst2) + ((C22647 * C22917) * cnst20))) *
        C22917;
    const double C21481 = -(((C21480 * C17720) * cnst2) + (C22835 * C23010));
    const double cnst3093 =
        ((C23113 - (((C21481 * C17720) * cnst2) + (cnst3083 * cnst20))) *
         C22923) *
        cnst20;
    const double C15446 =
        C23108 - (((C16005 * C17720) * cnst2) + ((C21481 * C22917) * cnst20));
    const double C18112 = (-(((C15446 * C17724) * cnst2) + cnst3093)) * p;
    const double C18150 = C18112 * cnst5;
    const double C18042 =
        (((cnst2832 - ((C15314 * C17831) * cnst5)) + C18033) - C18150) * p;
    const double cnst3102 =
        (((C9121 * cnst1) - ((C8815 * C17827) * cnst5)) - (C18042 * cnst5)) -
        C3236;
    const double C7375 = cnst3102 + (zAB * C8626);
    gz[20] += cnst0 * (C7375 + (zCD * C7359));
    gz[24] += cnst0 * (C7375 + (xCD * C7406));
    const double C8446 = -(((C16136 * C17827) + C18077) * cnst5);
    const double C7773 = (C8446 - C3693) + (zAB * C9067);
    const double C18084 = C16136 * cnst1;
    const double C8437 =
        (C18084 - ((C8446 * C17827) * cnst5)) -
        ((((C18084 - ((C16121 * C17827) * cnst5)) - C18150) * p) * cnst5);
    gz[45] += cnst0 * (((C8437 - C3683) + (zAB * C9058)) + (xCD * C7773));
    const double C23908 = C10701 * p;
    const double C3763 =
        ((C23911 - ((C3753 * C17831) * cnst5)) + C23921) - (C23908 * cnst5);
    const double C3766 = t[85];
    gx[35] += cnst0 * (((C3442 - C3763) + (xAB * C3766)) + (zCD * C2264));
    const double C3014 = -(((C3025 * C17828) + C17785) * cnst5);
    const double C2187 = C3014 + (zAB * C3512);
    const double C959 = C2187 + (zCD * C2172);
    gx[104] += cnst0 * C959;
    gz[86] += cnst0 * C959;
    const double C973 = C2187 + (yCD * C2195);
    gx[106] += cnst0 * C973;
    gz[88] += cnst0 * C973;
    const double C2753 =
        (C17741 - ((C2764 * C17828) * cnst5)) -
        (((-(((C9966 * C17831) + C17819) * cnst5)) * p) * cnst5);
    const double C1911 = C2753 + (yAB * C3269);
    const double C707 = C1911 + (zCD * C1896);
    gx[14] += cnst0 * C707;
    gy[5] += cnst0 * C707;
    const double C721 = C1911 + (yCD * C1919);
    gx[16] += cnst0 * C721;
    gy[7] += cnst0 * C721;
    const double C3733 = ((C23918 - ((C3723 * C17828) * cnst5)) + C23921) -
                         ((C10280 * p) * cnst5);
    const double C3736 = t[141];
    gx[31] += cnst0 * (((C3415 - C3733) + (xAB * C3736)) + (yCD * C2241));
    const double cnst3160 =
        ((-(((C12115 * C17827) + C23939) * cnst5)) * cnst1) -
        ((C3459 * C17827) * cnst5);
    const double C23923 = C11634 * p;
    const double C9707 =
        (C23927 - ((C9723 * C17827) * cnst5)) - (C23923 * cnst5);
    const double C3449 = (cnst3160 + C23916) - ((C9707 * p) * cnst5);
    gy[90] += cnst0 * (((C6070 - C3449) + (yAB * C6151)) + (xCD * C4815));
    const double C5278 =
        (C17891 - ((C5314 * C17827) * cnst5)) -
        (((-(((C12270 * C17831) + C17963) * cnst5)) * p) * cnst5);
    const double C4555 = C5278 + (xAB * C5944);
    const double C625 = C4555 + (zCD * C4539);
    gy[2] += cnst0 * C625;
    gx[11] += cnst0 * C625;
    const double C653 = C4555 + (xCD * C1919);
    gy[6] += cnst0 * C653;
    gx[15] += cnst0 * C653;
    const double C17768 = t[136];
    const double C2848 = -(((C9982 * C17831) + C17768) * cnst5);
    const double C1505 = C2848 + (yAB * C2765);
    const double C17755 = t[100];
    const double C17848 = t[124];
    const double C2776 = (C17755 - ((C2765 * C17831) * cnst5)) - C17848;
    const double C17767 = t[149];
    const double C17849 = t[152];
    const double C350 =
        (((C17767 - ((C2848 * C17831) * cnst5)) - C17849) + (yAB * C2776)) +
        (zCD * C1505);
    const double cnst3190 = cnst2336 * C350;
    const double C5231 = -(((C12148 * C17831) + C17884) * cnst5);
    const double C5232 = t[224];
    const double C3965 = C5231 + (xAB * C5232);
    const double C17877 = t[212];
    const double C5242 = (C17877 - ((C5232 * C17831) * cnst5)) - C17984;
    const double C100 =
        (((C17876 - ((C5231 * C17831) * cnst5)) - C17983) + (xAB * C5242)) +
        (zCD * C3965);
    const double cnst3203 = 0.5 * C100;
    const double cnst3204 = cnst0 * cnst3203;
    gx[125] += cnst3204 - cnst3190;
    gy[116] += cnst3204 - cnst3190;
    const double C8126 = -(((C8166 * C17827) + C18054) * cnst5);
    const double C6892 = (yAB * C8126) - (((C8248 * C17827) + C18057) * cnst5);
    const double C312 = C6892 + (zCD * C6876);
    const double cnst3213 = cnst2336 * C312;
    const double C12255 = t[192];
    const double C5192 =
        ((C12255 * cnst5) - ((C5232 * C17827) * cnst5)) - ((C5231 * p) * cnst5);
    const double C4072 = C5359 + (zAB * C5192);
    const double cnst3222 = 0.5 * (C4072 + (zCD * C6669));
    const double cnst3223 = cnst0 * cnst3222;
    gz[119] += cnst3223 - cnst3213;
    gy[128] += cnst3223 - cnst3213;
    const double C6923 = C8248 + (yAB * C8166);
    const double C340 = C6892 + (xCD * C6923);
    const double cnst3226 = cnst2336 * C340;
    const double C4103 = C5395 + (zAB * C5232);
    const double cnst3229 = 0.5 * (C4072 + (xCD * C4103));
    const double cnst3230 = cnst0 * cnst3229;
    gz[123] += cnst3230 - cnst3226;
    gy[132] += cnst3230 - cnst3226;
    const double C18039 = C7914 * cnst1;
    const double cnst3236 = cnst2661 * cnst5;
    const double C18130 =
        (((cnst3236 - ((C15269 * C17831) * cnst5)) - C18149) * p) * cnst5;
    const double C6708 =
        ((C18039 - ((C7996 * C17828) * cnst5)) - C18130) + (yAB * C7904);
    const double C144 = C6708 + (zCD * C6693);
    const double cnst3240 = cnst2336 * C144;
    const double C18053 = C8166 * cnst1;
    const double cnst3247 = C22864 * cnst5;
    const double C8239 =
        ((3 * C18053) - ((C8248 * C17828) * cnst5)) -
        ((((cnst3247 - ((C15798 * C17831) * cnst5)) - C18154) * p) * cnst5);
    const double C6915 = C8239 + (yAB * C8156);
    const double C333 = C6915 + (zCD * C6900);
    const double cnst3253 = cnst2336 * C333;
    gz[122] += cnst3240 - cnst3253;
    gy[131] += cnst3240 - cnst3253;
    const double C158 = C6708 + (yCD * C4103);
    const double cnst3255 = cnst2336 * C158;
    const double C347 = C6915 + (yCD * C6923);
    const double cnst3257 = cnst2336 * C347;
    gz[124] += cnst3255 - cnst3257;
    gy[133] += cnst3255 - cnst3257;
    const double C6815 = C8115 + (xAB * C8116);
    const double C242 = C6815 + (yCD * C6807);
    const double cnst3260 = cnst2336 * C242;
    const double C7863 =
        ((3 * cnst990) - ((C7883 * C17827) * cnst5)) -
        (((-(((C14974 * C17828) + C18103) * cnst5)) * p) * cnst5);
    const double C6608 = C7863 + (xAB * C7864);
    const double C53 = C6608 + (yCD * C6600);
    const double cnst3272 = cnst2336 * C53;
    gz[109] += cnst3272 - cnst3260;
    gx[127] += cnst3272 - cnst3260;
    const double C256 = C6815 + (xCD * C6831);
    const double cnst3274 = cnst2336 * C256;
    const double C67 = C6608 + (xCD * C6624);
    const double cnst3276 = cnst2336 * C67;
    gz[111] += cnst3276 - cnst3274;
    gx[129] += cnst3276 - cnst3274;
    const double C6823 =
        ((C18053 - ((C8165 * C17827) * cnst5)) - C18130) + (xAB * C8126);
    const double C249 = C6823 + (zCD * C6807);
    const double cnst3282 = cnst2336 * C249;
    const double C7874 =
        ((C15049 * cnst5) - ((C7914 * C17827) * cnst5)) - ((C7913 * p) * cnst5);
    const double cnst3295 = C22853 * cnst5;
    const double C7873 =
        ((3 * C18039) - ((C7913 * C17827) * cnst5)) -
        ((((cnst3295 - ((C14974 * C17831) * cnst5)) - C18144) * p) * cnst5);
    const double C6616 = C7873 + (xAB * C7874);
    const double C60 = C6616 + (zCD * C6600);
    const double cnst3301 = cnst2336 * C60;
    gz[110] += cnst3301 - cnst3282;
    gx[128] += cnst3301 - cnst3282;
    const double C277 = C6823 + (xCD * C6854);
    const double cnst3303 = cnst2336 * C277;
    const double C88 = C6616 + (xCD * C6647);
    const double cnst3305 = cnst2336 * C88;
    gz[114] += cnst3305 - cnst3303;
    gx[132] += cnst3305 - cnst3303;
    const double C18194 = t[33];
    const double C22958 = t[45];
    const double C18178 =
        ((C22959 - ((C18194 * C17720) * cnst2)) - C23037) - (C22835 * C22958);
    const double cnst3316 = (C18178 * C18172) * cnst20;
    const double cnst3324 = ((cnst1616 - ((C9349 * C17720) * cnst2)) -
                             ((C18190 * C22833) * cnst1159)) -
                            (C22835 * cnst3316);
    const double C23077 = t[52];
    const double C9317 = cnst3324 + C23077;
    const double C17723 = C9317 * cnst1;
    const double C19007 = t[44];
    const double C22977 = t[59];
    const double C19006 =
        ((C22975 - ((C19007 * C17720) * cnst2)) - C23046) - (C22835 * C22977);
    const double cnst3333 = (C19006 * C18172) * cnst20;
    const double cnst3340 = (cnst1606 - ((C18178 * C17720) * cnst2)) -
                            ((C19002 * C22833) * cnst1159);
    const double C23084 = t[54];
    const double C18177 = (cnst3340 - (C22835 * cnst3333)) + C23084;
    const double cnst3343 = (C18177 * C18172) * cnst20;
    const double C9529 = -(((C9317 * C17732) * cnst2) + (C22843 * cnst3343));
    const double cnst3346 = C9529 * cnst5;
    const double C18363 = t[61];
    const double C22972 = t[74];
    const double C18362 =
        ((C22965 - ((C18363 * C17720) * cnst2)) - C23040) - (C22835 * C22972);
    const double cnst3361 = (cnst1703 - ((C10389 * C17720) * cnst2)) -
                            ((C18358 * C22833) * cnst1159);
    const double C23078 = t[96];
    const double C9816 = (cnst3361 - ((C18362 * C22917) * cnst20)) + C23078;
    const double C17839 = (C9816 * p) * cnst5;
    const double C2668 = (C17723 - (C17831 * cnst3346)) - C17839;
    const double C17833 = (C2668 * p) * cnst5;
    const double C17805 = t[123];
    const double C3482 = ((cnst1511 - (C17827 * C17750)) + C17805) - C17833;
    const double C18597 = t[75];
    const double C19327 = t[94];
    const double C18826 = ((C22973 - ((C18597 * C17720) * cnst2)) - C23045) -
                          ((C19327 * C22917) * cnst20);
    const double cnst3384 =
        ((-((xAB * C22973) + ((C19323 * C24476) * cnst1163))) * C22833) *
        cnst1159;
    const double cnst3385 = C12027 * be;
    const double cnst3391 =
        (((cnst3385 * cnst2) - ((C10597 * C17720) * cnst2)) - cnst3384) -
        ((C18826 * C22917) * cnst20);
    const double C23083 = t[111];
    const double C9831 = (cnst3346 - ((C9816 * C17831) * cnst5)) -
                         (((cnst3391 + C23083) * p) * cnst5);
    const double C17840 = (C9831 * p) * cnst5;
    const double C17780 = t[128];
    const double C2981 =
        ((cnst1552 - ((C3025 * C17827) * cnst5)) + C17780) - C17840;
    const double C2164 = C2981 + (zAB * C3482);
    const double C938 = C2164 + (zCD * C7428);
    gx[101] += cnst0 * C938;
    gz[83] += cnst0 * C938;
    const double C966 = C2164 + (xCD * C2195);
    gx[105] += cnst0 * C966;
    gz[87] += cnst0 * C966;
    const double cnst3394 = C9981 * cnst5;
    const double C17807 = t[120];
    const double C10012 = (C17807 - (C17828 * cnst3394)) - (C22837 * C17755);
    const double cnst3400 = (C3246 * be) * cnst5;
    const double C9441 = -(((C9317 * C17724) * cnst2) + (C22841 * cnst3343));
    const double cnst3408 = C9441 * cnst5;
    const double C18314 =
        ((C22963 - ((C18315 * C17720) * cnst2)) - C23039) - (C22835 * C22971);
    const double cnst3424 = ((cnst2627 - ((C9847 * C17720) * cnst2)) -
                             ((C18310 * C22833) * cnst1159)) -
                            ((C18314 * C22917) * cnst20);
    const double cnst359 = t[146];
    const double C9635 = cnst3424 + cnst359;
    const double C17834 = (C9635 * p) * cnst5;
    const double C2560 = (C17723 - (C17828 * cnst3408)) - C17834;
    const double C17830 = (C2560 * p) * cnst5;
    const double C3229 =
        ((cnst3400 - (C17827 * C17740)) + (C10012 * cnst1)) - C17830;
    const double C2732 =
        (cnst3394 - ((C9863 * C17828) * cnst5)) - (C22837 * C17767);
    const double cnst3430 = C2732 * cnst1;
    const double cnst3432 = (C9905 * be) * cnst5;
    const double C18408 = t[133];
    const double C19279 = t[144];
    const double C18780 = ((C22969 - ((C18408 * C17720) * cnst2)) - C23042) -
                          ((C19279 * C22917) * cnst20);
    const double cnst3453 =
        ((-((xAB * C22969) + ((C19275 * C24476) * cnst1163))) * C22833) *
        cnst1159;
    const double cnst3459 =
        (((cnst1857 * cnst2) - ((C9966 * C17720) * cnst2)) - cnst3453) -
        ((C18780 * C22917) * cnst20);
    const double C23082 = t[150];
    const double C9650 = (cnst3408 - ((C9635 * C17828) * cnst5)) -
                         (((cnst3459 + C23082) * p) * cnst5);
    const double C17835 = (C9650 * p) * cnst5;
    const double C2709 =
        ((cnst3432 - ((C2731 * C17827) * cnst5)) + cnst3430) - C17835;
    const double C1880 = C2709 + (yAB * C3229);
    const double C679 = C1880 + (yCD * C4539);
    gx[10] += cnst0 * C679;
    gy[1] += cnst0 * C679;
    const double C693 = C1880 + (xCD * C1896);
    gx[12] += cnst0 * C693;
    gy[3] += cnst0 * C693;
    const double C17905 = C12698 * cnst1;
    const double cnst3465 = C12903 * cnst5;
    const double cnst3474 = ((C22937 - ((C13342 * C17724) * cnst2)) - C23024) -
                            ((C20092 * C22923) * cnst20);
    const double C23099 = t[205];
    const double C13181 = cnst3474 + C23099;
    const double C17996 = (C13181 * p) * cnst5;
    const double C5647 = (C17905 - (C17831 * cnst3465)) - C17996;
    const double C17994 = (C5647 * p) * cnst5;
    const double C6430 = ((cnst1365 - (C17828 * C17923)) + C17955) - C17994;
    const double cnst3489 = ((C22954 - ((C13576 * C17724) * cnst2)) - C23034) -
                            ((C20493 * C22923) * cnst20);
    const double C23102 = t[226];
    const double C13196 = (cnst3465 - ((C13181 * C17831) * cnst5)) -
                          (((cnst3489 + C23102) * p) * cnst5);
    const double C17997 = (C13196 * p) * cnst5;
    const double C5809 =
        ((cnst2077 - ((C5818 * C17828) * cnst5)) + C17930) - C17997;
    const double C5130 = C5809 + (zAB * C6430);
    const double C1150 = C5130 + (zCD * C7728);
    gy[50] += cnst0 * C1150;
    gz[41] += cnst0 * C1150;
    const double C1164 = C5130 + (yCD * C5138);
    gy[52] += cnst0 * C1164;
    gz[43] += cnst0 * C1164;
    const double C19414 = t[58];
    const double C22984 = t[72];
    const double C19437 =
        ((C22982 - ((C19414 * C17720) * cnst2)) - C23050) - (C22835 * C22984);
    const double cnst3501 = (C19437 * C18172) * cnst20;
    const double cnst3508 = (cnst1635 - ((C19006 * C17720) * cnst2)) -
                            ((C19433 * C22833) * cnst1159);
    const double C23090 = t[67];
    const double C19045 = (cnst3508 - (C22835 * cnst3501)) + C23090;
    const double cnst3511 = (C19045 * C18172) * cnst20;
    const double cnst3515 =
        ((-(((C18177 * C17732) * cnst2) + (C22843 * cnst3511))) * C22923) *
        cnst20;
    const double C9680 = -(((C9529 * C17724) * cnst2) + cnst3515);
    const double C17746 = C9680 * p;
    const double C2587 = -(((C9441 * C17831) + C17746) * cnst5);
    const double C1850 = (C2587 - C3276) + (xAB * C3279);
    const double C11983 = -((xAB * C22937) + ((C18564 * C24476) * cnst1163));
    const double C23934 = C11983 * p;
    const double C11099 =
        (C23909 - ((C11069 * C17831) * cnst5)) - (C23934 * cnst5);
    const double C23915 = C11099 * p;
    const double C3286 =
        (C23909 - ((C3276 * C17831) * cnst5)) - (C23915 * cnst5);
    const double C17738 = C9441 * cnst1;
    const double C23049 = (C19553 * C22833) * cnst1159;
    const double C19311 = ((C22980 - ((C19134 * C17720) * cnst2)) - C23049) -
                          ((C19557 * C22917) * cnst20);
    const double cnst3555 = (cnst1696 - ((C18362 * C17720) * cnst2)) -
                            ((C19307 * C22833) * cnst1159);
    const double cnst3561 =
        ((C9816 * C17724) * cnst2) +
        ((((cnst3555 - ((C19311 * C22917) * cnst20)) + C23087) * C22923) *
         cnst20);
    const double C17817 = (-cnst3561) * p;
    const double C17747 =
        ((C17738 - ((C9680 * C17831) * cnst5)) - (C17817 * cnst5)) * p;
    const double C17837 = C17747 * cnst5;
    const double C1864 =
        (((C17738 - ((C2587 * C17831) * cnst5)) - C17837) - C3286) +
        (xAB * C3289);
    gx[8] += cnst0 * (C1864 + (zCD * C1850));
    const double C17801 = t[80];
    const double C3379 =
        ((cnst2799 - (C17827 * C17824)) + C17801) - (C17746 * cnst5);
    const double C2217 = (C3379 - C3693) + (xAB * C3696);
    const double cnst3573 = ((C3753 * C17827) + C23915) * cnst5;
    const double cnst3576 = (C11099 * be) * cnst5;
    const double cnst3581 =
        cnst3573 +
        (((cnst3576 - ((C3433 * C17827) * cnst5)) + (C3756 * cnst1)) - C17837);
    const double C2233 = cnst3581 + (xAB * C3716);
    gx[29] += cnst0 * (C2233 + (zCD * C2217));
    gx[33] += cnst0 * (C2233 + (xCD * C2264));
    const double C2641 = -(((C9529 * C17828) + C17746) * cnst5);
    const double C2034 = (C2641 - C3489) + (xAB * C3492);
    const double cnst3592 = ((C3519 * C17828) + C23915) * cnst5;
    const double C2049 =
        (cnst3592 - (((C2668 * C17828) + C17747) * cnst5)) + (xAB * C3512);
    gx[86] += cnst0 * (C2049 + (zCD * C2034));
    const double C2057 = (C2668 - C3519) + (xAB * C3522);
    gx[88] += cnst0 * (C2049 + (yCD * C2057));
    const double C17748 = C9529 * cnst1;
    const double C23048 = (C19538 * C22833) * cnst1159;
    const double C19075 = t[131];
    const double C19526 = t[143];
    const double C19295 = ((C22978 - ((C19075 * C17720) * cnst2)) - C23048) -
                          ((C19526 * C22917) * cnst20);
    const double cnst3621 = (cnst2656 - ((C18314 * C17720) * cnst2)) -
                            ((C19291 * C22833) * cnst1159);
    const double cnst333 = t[142];
    const double cnst3624 =
        (((cnst3621 - ((C19295 * C22917) * cnst20)) + cnst333) * C22924) *
        cnst20;
    const double C17816 = (-(((C9635 * C17732) * cnst2) + cnst3624)) * p;
    const double C17838 =
        (((C17748 - ((C9680 * C17828) * cnst5)) - (C17816 * cnst5)) * p) *
        cnst5;
    const double C2041 =
        (((C17748 - ((C2641 * C17828) * cnst5)) - C17838) - C3499) +
        (xAB * C3502);
    gx[85] += cnst0 * (C2041 + (yCD * C2034));
    const double cnst3633 = ((C3723 * C17827) + C23920) * cnst5;
    const double C3703 = -cnst3633;
    const double cnst3636 = (C11084 * be) * cnst5;
    const double cnst3641 =
        (((cnst3636 - ((C3406 * C17827) * cnst5)) + (C3726 * cnst1)) - C17838) -
        C3703;
    const double C2225 = cnst3641 + (xAB * C3706);
    gx[28] += cnst0 * (C2225 + (yCD * C2217));
    gx[30] += cnst0 * (C2225 + (xCD * C2241));
    const double C5483 = -(((C12682 * C17831) + C17913) * cnst5);
    const double C4655 = (C5483 - C3276) + (yAB * C5980);
    const double C17904 = C12682 * cnst1;
    const double C20923 = ((C22980 - ((C20705 * C17724) * cnst2)) - C23049) -
                          ((C21106 * C22923) * cnst20);
    const double cnst3669 = (cnst1337 - ((C20092 * C17724) * cnst2)) -
                            ((C20918 * C22833) * cnst1159);
    const double cnst3675 =
        ((C13181 * C17720) * cnst2) +
        ((((cnst3669 - ((C20923 * C22923) * cnst20)) + C23104) * C22917) *
         cnst20);
    const double C18013 = ((-cnst3675) * p) * cnst5;
    const double C17915 = ((C17904 - ((C12888 * C17831) * cnst5)) - C18013) * p;
    const double C17993 = C17915 * cnst5;
    const double C4669 =
        (((C17904 - ((C5483 * C17831) * cnst5)) - C17993) - C3286) +
        (yAB * C5989);
    gy[17] += cnst0 * (C4669 + (zCD * C4655));
    const double C3509 = -cnst3592;
    const double cnst3684 =
        (((cnst3576 - ((C6133 * C17828) * cnst5)) + (C6214 * cnst1)) - C17993) -
        C3509;
    const double C4854 = cnst3684 + (yAB * C6205);
    gy[95] += cnst0 * (C4854 + (zCD * C4839));
    gy[97] += cnst0 * (C4854 + (yCD * C4862));
    const double C5038 =
        (cnst3573 - (((C5647 * C17827) + C17915) * cnst5)) + (yAB * C6403);
    gy[38] += cnst0 * (C5038 + (zCD * C5022));
    const double C5069 = (C5647 - C3753) + (yAB * C6439);
    gy[42] += cnst0 * (C5038 + (xCD * C5069));
    const double cnst3695 = C12195 * cnst5;
    const double C5172 =
        (cnst3695 - ((C12165 * C17827) * cnst5)) - (C22837 * C17876);
    const double C5171 =
        ((3 * C17877) - ((C12148 * C17827) * cnst5)) - ((C12180 * p) * cnst5);
    const double C3918 = C5171 + (xAB * C5172);
    const double C17894 = t[225];
    const double C5191 =
        ((3 * C17894) - ((C5231 * C17827) * cnst5)) -
        (((-(((C12180 * C17831) + C17960) * cnst5)) * p) * cnst5);
    const double C3934 = C5191 + (xAB * C5192);
    const double C58 = C3934 + (zCD * C3918);
    const double cnst3718 = cnst2336 * C58;
    const double C2699 = (cnst2671 - ((C9863 * C17827) * cnst5)) - C17841;
    const double C1458 =
        ((cnst2678 - ((C9982 * C17827) * cnst5)) - C17844) + (yAB * C2699);
    const double C4125 = 1 * C1458;
    const double C5484 = -(((C12698 * C17831) + C17914) * cnst5);
    const double C17909 = C5483 * p;
    const double C5444 = -(((C5484 * C17827) + C17909) * cnst5);
    const double C17908 = C5484 * cnst1;
    const double C17987 =
        ((-(((C12475 * C17831) + C17966) * cnst5)) * p) * cnst5;
    const double C5443 = (C17908 - ((C5483 * C17827) * cnst5)) - C17987;
    const double C4141 = C5443 + (xAB * C5444);
    const double C247 = C4141 + (zCD * C4125);
    const double cnst3740 = cnst2336 * C247;
    gy[110] += cnst3718 - cnst3740;
    gx[119] += cnst3718 - cnst3740;
    const double C86 = C3934 + (xCD * C3965);
    const double cnst3742 = cnst2336 * C86;
    const double C275 = C4141 + (xCD * C1505);
    const double cnst3744 = cnst2336 * C275;
    gy[114] += cnst3742 - cnst3744;
    gx[123] += cnst3742 - cnst3744;
    const double cnst3746 = C12682 * cnst5;
    const double C17985 = (C12475 * p) * cnst5;
    const double C5423 = (C17905 - (C17827 * cnst3746)) - C17985;
    const double C4608 = (C5423 - C3216) + (yAB * C5926);
    const double C4624 = (C5443 - C3236) + (yAB * C5944);
    gy[11] += cnst0 * (C4624 + (zCD * C4608));
    gy[15] += cnst0 * (C4624 + (xCD * C4655));
    const double C18072 = C16021 * cnst1;
    const double cnst3756 = C16136 * cnst5;
    const double C18142 = (C15975 * p) * cnst5;
    const double C8473 = (C18072 - (C17828 * cnst3756)) - C18142;
    const double C8455 = -(((C8473 * C17827) + C18079) * cnst5);
    const double C7781 = (C8455 - C3703) + (zAB * C9076);
    gz[46] += cnst0 * (C7781 + (yCD * C7773));
    const double C7797 = (C8473 - C3723) + (zAB * C9094);
    gz[48] += cnst0 * (C7781 + (xCD * C7797));
    const double cnst3767 = C16005 * cnst5;
    const double C18134 = (C15446 * p) * cnst5;
    const double C8357 = (C18072 - (C17827 * cnst3767)) - C18134;
    const double C7566 = (C8357 - C3459) + (zAB * C8842);
    const double C8388 = -(((C16021 * C17828) + C18078) * cnst5);
    const double C18074 = C8388 * cnst1;
    const double C8367 =
        (C18074 - ((C8387 * C17827) * cnst5)) -
        (((-(((C15446 * C17828) + C18112) * cnst5)) * p) * cnst5);
    const double C7574 = (C8367 - C3469) + (zAB * C8851);
    gz[100] += cnst0 * (C7574 + (yCD * C7566));
    gz[102] += cnst0 * (C7574 + (xCD * C7590));
    const double C4379 = C5735 + (xAB * C5736);
    const double C17927 = t[232];
    const double C5899 =
        ((3 * C17927) - ((C13431 * C17831) * cnst5)) - ((C13707 * p) * cnst5);
    const double C5746 =
        (((C13461 * cnst5) - ((C5736 * C17831) * cnst5)) + C17927) -
        ((C5899 * p) * cnst5);
    const double C5745 = t[208];
    const double C478 = (C5745 + (xAB * C5746)) + (zCD * C4379);
    const double cnst3804 = (-cnst3203) - (0.5 * C350);
    gy[62] += cnst3804 + C478;
    gx[71] += C478 + cnst3804;
    const double C17937 = t[187];
    const double C4470 = (zAB * C5676) - (((C13431 * C17827) + C17937) * cnst5);
    const double C17931 = t[195];
    const double C5696 = -(((C5736 * C17827) + C17931) * cnst5);
    const double C17938 = t[207];
    const double C4486 = (zAB * C5696) - (((C5899 * C17827) + C17938) * cnst5);
    const double C562 = C4486 + (zCD * C4470);
    const double cnst3819 = (-cnst3222) - (0.5 * C312);
    gy[74] += cnst3819 + C562;
    gz[65] += C562 + cnst3819;
    const double C4517 = C5899 + (zAB * C5736);
    const double C590 = C4486 + (xCD * C4517);
    const double cnst3824 = (-cnst3229) - (0.5 * C340);
    gy[78] += cnst3824 + C590;
    gz[69] += C590 + cnst3824;
    const double C2728 =
        (cnst2611 - ((C9890 * C17828) * cnst5)) - ((C10129 * p) * cnst5);
    const double cnst3832 = (C2728 * be) * cnst5;
    const double C2710 = (cnst3832 - ((C2732 * C17827) * cnst5)) - C17842;
    const double C10144 =
        ((3 * C23898) - ((C10129 * C17828) * cnst5)) - ((C14590 * p) * cnst5);
    const double cnst3844 = (C10144 * be) * cnst5;
    const double C2821 =
        ((3 * C17755) - ((C9982 * C17828) * cnst5)) - ((C10177 * p) * cnst5);
    const double C1466 =
        ((cnst3844 - ((C2821 * C17827) * cnst5)) - C17845) + (yAB * C2710);
    const double C301 = C1466 + (yCD * C1458);
    const double cnst3854 = cnst2336 * C301;
    const double C12225 = (cnst1766 - (C17828 * cnst3695)) - (C17959 * cnst5);
    const double C5202 = (cnst2687 - ((C12165 * C17828) * cnst5)) - C17978;
    const double C5201 = (cnst2695 - ((C12148 * C17828) * cnst5)) - C17977;
    const double C5182 =
        ((C12225 * cnst5) - ((C5202 * C17827) * cnst5)) - ((C5201 * p) * cnst5);
    const double cnst3872 = C5202 * cnst1;
    const double C5181 =
        ((3 * cnst3872) - ((C5201 * C17827) * cnst5)) -
        ((((cnst3295 - ((C12180 * C17828) * cnst5)) - C18005) * p) * cnst5);
    const double C3926 = C5181 + (xAB * C5182);
    const double cnst3882 = 0.5 * (C3926 + (yCD * C3918));
    const double cnst3883 = cnst0 * cnst3882;
    gx[118] += cnst3883 - cnst3854;
    gy[109] += cnst3883 - cnst3854;
    const double C1482 = C2821 + (yAB * C2732);
    const double C315 = C1466 + (xCD * C1482);
    const double cnst3886 = cnst2336 * C315;
    const double C3942 = C5201 + (xAB * C5202);
    const double cnst3889 = 0.5 * (C3926 + (xCD * C3942));
    const double cnst3890 = cnst0 * cnst3889;
    gx[120] += cnst3890 - cnst3886;
    gy[111] += cnst3890 - cnst3886;
    const double C2467 = -(((C9345 * C17828) + C23891) * cnst5);
    const double C6762 = (C8050 - C2467) + (zAB * C7884);
    const double C2478 = (C23888 - ((C2467 * C17828) * cnst5)) - C23943;
    const double C6769 =
        (((C18043 - ((C8050 * C17828) * cnst5)) - C18133) - C2478) +
        (zAB * C7894);
    const double C200 = C6769 + (yCD * C6762);
    const double C6969 = (C8302 - C2728) + (zAB * C8136);
    const double C2739 =
        (((C23256 * cnst5) - ((C2728 * C17828) * cnst5)) + C23898) -
        ((C10144 * p) * cnst5);
    const double C389 = ((C8311 - C2739) + (zAB * C8146)) + (yCD * C6969);
    gz[130] += (cnst2336 * C200) - (cnst2336 * C389);
    const double C7107 = C8473 + (yAB * C8388);
    const double C8398 =
        (C18072 - ((C8388 * C17828) * cnst5)) - ((C8473 * p) * cnst5);
    const double cnst3940 = ((C22952 - ((C15843 * C17732) * cnst2)) - C23033) -
                            ((C21965 * C22924) * cnst20);
    const double C18155 = ((cnst3940 + C23110) * p) * cnst5;
    const double C8482 =
        ((C18074 - ((C8473 * C17828) * cnst5)) + C18084) -
        ((((cnst3756 - ((C15975 * C17828) * cnst5)) - C18155) * p) * cnst5);
    const double C515 = (C8482 + (yAB * C8398)) + (yCD * C7107);
    const double cnst3946 = (-(0.5 * C137)) - (0.5 * C326);
    gz[67] += cnst3946 + C515;
    gy[76] += cnst3946 + C515;
    const double C7038 = C8387 + (xAB * C8388);
    const double C452 = (C8397 + (xAB * C8398)) + (yCD * C7038);
    const double cnst3953 = (-(0.5 * C74)) - (0.5 * C263);
    gz[58] += cnst3953 + C452;
    gx[76] += cnst3953 + C452;
    const double C7083 = 1 * C4470;
    const double C8368 = -(((C8388 * C17827) + (C8387 * p)) * cnst5);
    const double C7091 = C8455 + (yAB * C8368);
    const double C494 = C7091 + (yCD * C7083);
    const double cnst3963 = (-(0.5 * C116)) - (0.5 * C305);
    gz[64] += cnst3963 + C494;
    gy[73] += cnst3963 + C494;
    const double C508 = C7091 + (xCD * C7107);
    const double cnst3968 = (-(0.5 * C130)) - (0.5 * C319);
    gz[66] += cnst3968 + C508;
    gy[75] += cnst3968 + C508;
    const double C8358 = -(((C16021 * C17827) + C18073) * cnst5);
    const double C8348 =
        (C18072 - ((C8358 * C17827) * cnst5)) - ((C8357 * p) * cnst5);
    const double C487 = (C8437 + (yAB * C8348)) + (xCD * C7083);
    const double cnst3982 = (-(0.5 * C109)) - (0.5 * C298);
    gz[63] += cnst3982 + C487;
    gy[72] += cnst3982 + C487;
    const double C2695 = -(((C9890 * C17827) + C23899) * cnst5);
    const double C8275 = -(((C15697 * C17827) + C18058) * cnst5);
    const double C6945 = (C8275 - C2695) + (zAB * C8106);
    const double C9843 = (C23898 - ((C9875 * C17827) * cnst5)) - C23947;
    const double C2684 =
        (C23898 - ((C2695 * C17827) * cnst5)) - ((C9843 * p) * cnst5);
    const double C8266 =
        (C18065 - ((C8275 * C17827) * cnst5)) -
        ((((C18065 - ((C15682 * C17827) * cnst5)) - C18149) * p) * cnst5);
    const double C361 = ((C8266 - C2684) + (zAB * C8096)) + (xCD * C6945);
    const double cnst4012 = C11455 * cnst5;
    const double C2434 =
        (cnst4012 - ((C9345 * C17827) * cnst5)) - ((C9329 * p) * cnst5);
    const double C6738 = (C8023 - C2434) + (zAB * C7854);
    const double cnst4027 =
        (((C23937 - (C17827 * cnst4012)) - (C22837 * C23888)) * cnst5) -
        ((C2434 * C17827) * cnst5);
    const double C9295 =
        ((3 * C23888) - ((C9329 * C17827) * cnst5)) - ((C11440 * p) * cnst5);
    const double C2423 = (cnst4027 + C23888) - ((C9295 * p) * cnst5);
    const double C172 = ((C8014 - C2423) + (zAB * C7844)) + (xCD * C6738);
    gz[126] += (cnst2336 * C172) - (cnst2336 * C361);
    const double C7014 = C8357 + (xAB * C8358);
    const double cnst4056 = ((C22991 - ((C15152 * C17732) * cnst2)) - C23057) -
                            ((C21860 * C22924) * cnst20);
    const double C18147 = ((cnst4056 + C23109) * p) * cnst5;
    const double C8347 =
        (((C8358 * cnst1) - ((C8357 * C17827) * cnst5)) + C18071) -
        ((((cnst3767 - ((C15446 * C17827) * cnst5)) - C18147) * p) * cnst5);
    const double C424 = (C8347 + (xAB * C8348)) + (xCD * C7014);
    const double cnst4062 = (-(0.5 * C46)) - (0.5 * C235);
    gz[54] += cnst4062 + C424;
    gx[72] += cnst4062 + C424;
    const double C2938 = t[113];
    const double C413 = (C2938 + (zAB * C2776)) + (zCD * C1574);
    const double cnst4065 = cnst2336 * C413;
    const double C17735 = C9529 * p;
    const double C2504 = -(((C9317 * C17831) + C17735) * cnst5);
    const double C2515 = (C17723 - ((C2504 * C17831) * cnst5)) - C17833;
    const double C17744 = C2504 * cnst1;
    const double C2677 =
        ((C17744 - ((C2668 * C17831) * cnst5)) + C17748) - C17840;
    const double C224 = (C2677 + (zAB * C2515)) + (zCD * C6647);
    const double cnst4078 = cnst2336 * C224;
    gx[134] += cnst4078 - cnst4065;
    gz[116] += cnst4078 - cnst4065;
    gx[89] += cnst0 * (((C2677 - C3529) + (xAB * C3532)) + (zCD * C2057));
    const double C2743 =
        (((C10012 * cnst5) - ((C2732 * C17828) * cnst5)) + C17755) -
        ((C2821 * p) * cnst5);
    const double C11797 = (4 * C23082) - (((C10177 * C17724) * cnst2) +
                                          ((C18842 * C22923) * cnst20));
    const double cnst4108 = (((4 * C17767) - ((C10177 * C17828) * cnst5)) -
                             ((C11797 * p) * cnst5)) *
                            p;
    const double C2830 =
        (((3 * cnst3430) - ((C2821 * C17828) * cnst5)) + C17767) -
        (cnst4108 * cnst5);
    const double C322 = (C2830 + (yAB * C2743)) + (yCD * C1482);
    const double cnst4110 = cnst2336 * C322;
    const double C1275 = 1 * C3942;
    const double C17727 = C9441 * p;
    const double C2471 = -(((C9317 * C17828) + C17727) * cnst5);
    const double C2482 = (C17723 - ((C2471 * C17828) * cnst5)) - C17830;
    const double cnst4119 = C2471 * cnst1;
    const double C2569 =
        ((cnst4119 - ((C2560 * C17828) * cnst5)) + C17738) - C17835;
    const double C133 = (C2569 + (yAB * C2482)) + (yCD * C1275);
    const double cnst4124 = cnst2336 * C133;
    gx[121] += cnst4124 - cnst4110;
    gy[112] += cnst4124 - cnst4110;
    const double C1827 = (C2560 - C3246) + (xAB * C3249);
    gx[4] += cnst0 * (((C2569 - C3256) + (xAB * C3259)) + (yCD * C1827));
    const double C5404 = t[228];
    const double C226 = (C5404 + (zAB * C5242)) + (zCD * C4103);
    const double cnst4132 = cnst2336 * C226;
    const double C5494 = (C17905 - ((C5484 * C17831) * cnst5)) - C17994;
    const double C5656 =
        ((C17908 - ((C5647 * C17831) * cnst5)) + C17920) - C17997;
    const double C415 = (C5656 + (zAB * C5494)) + (zCD * C6923);
    const double cnst4142 = cnst2336 * C415;
    gy[134] += cnst4132 - cnst4142;
    gz[125] += cnst4132 - cnst4142;
    gy[44] += cnst0 * (((C5656 - C3763) + (yAB * C6448)) + (zCD * C5069));
    const double C17957 = t[235];
    const double cnst4153 =
        (((C17957 - (C17827 * cnst3695)) - (C22837 * C17877)) * cnst5) -
        ((C5172 * C17827) * cnst5);
    const double C5162 = (cnst4153 + C17877) - ((C5171 * p) * cnst5);
    const double C14246 = (4 * C23100) - (((C12180 * C17720) * cnst2) +
                                          ((C20249 * C22917) * cnst20));
    const double cnst4176 = (((4 * C17876) - ((C12180 * C17827) * cnst5)) -
                             ((C14246 * p) * cnst5)) *
                            p;
    const double C5161 =
        ((((3 * C5172) * cnst1) - ((C5171 * C17827) * cnst5)) + C17876) -
        (cnst4176 * cnst5);
    const double C44 = (C5161 + (xAB * C5162)) + (xCD * C3918);
    const double cnst4178 = cnst2336 * C44;
    const double C17906 = C12682 * p;
    const double C5424 = -(((C12698 * C17827) + C17906) * cnst5);
    const double C5414 =
        (C17905 - ((C5424 * C17827) * cnst5)) - ((C5423 * p) * cnst5);
    const double C20300 = ((C22967 - ((C19787 * C17724) * cnst2)) - C23041) -
                          ((C20791 * C22923) * cnst20);
    const double cnst4210 =
        ((-((yAB * C22967) + ((C19231 * C24478) * cnst1163))) * C22833) *
        cnst1159;
    const double cnst4216 =
        (((cnst1964 * cnst2) - ((C12270 * C17724) * cnst2)) - cnst4210) -
        ((C20300 * C22923) * cnst20);
    const double C18006 = ((cnst4216 + C23100) * p) * cnst5;
    const double C5413 =
        (((C5424 * cnst1) - ((C5423 * C17827) * cnst5)) + C17904) -
        ((((cnst3746 - ((C12475 * C17827) * cnst5)) - C18006) * p) * cnst5);
    const double C233 = (C5413 + (xAB * C5414)) + (xCD * C4125);
    const double cnst4219 = cnst2336 * C233;
    gy[108] += cnst4178 - cnst4219;
    gx[117] += cnst4178 - cnst4219;
    gy[9] += cnst0 * (((C5413 - C3206) + (yAB * C5917)) + (xCD * C4608));
    gz[49] += cnst0 * (((C8482 - C3733) + (zAB * C9103)) + (yCD * C7797));
    const double cnst4227 = C16224 * cnst5;
    const double C16225 = (((C22935 - ((C16021 * C17732) * cnst2)) - C23023) -
                           (C22843 * C23004)) +
                          ((C16224 - cnst1783) * cnst2);
    const double C18087 = C16225 * cnst1;
    const double C8418 = ((cnst1727 - ((C16021 * C17831) * cnst5)) + cnst4227) -
                         (C22837 * C18087);
    const double C21709 = (((C22965 - ((C21480 * C17732) * cnst2)) - C23040) -
                           (C22843 * C23010)) +
                          ((C21465 - cnst1801) * cnst2);
    const double C23007 = (C21709 * C18172) * cnst20;
    const double C16370 = -(((C16225 * C17724) * cnst2) + (C22841 * C23007));
    const double C18085 = C16370 * p;
    const double C8500 =
        ((cnst1437 - (C17831 * cnst3756)) + C18067) - (C18085 * cnst5);
    const double C18081 = C8500 * p;
    const double C8408 = -(((C8418 * C17828) + C18081) * cnst5);
    const double C18075 = C8418 * cnst1;
    const double cnst4264 = cnst1346 * cnst5;
    const double C23111 = (C16225 - C23007) * cnst78;
    const double cnst4277 = ((C22980 - ((C22248 * C17732) * cnst2)) - C23049) -
                            ((C22647 * C22924) * cnst20);
    const double C22421 = cnst4277 + ((C22233 - cnst2962) * cnst2);
    const double C22037 =
        -(((C21709 * C17724) * cnst2) + ((C22421 * C22923) * cnst20));
    const double C18120 = (C23111 - (((C16370 * C17724) * cnst2) +
                                     ((C22037 * C22923) * cnst20))) *
                          p;
    const double C18156 = C18120 * cnst5;
    const double C18143 =
        ((((cnst4264 - ((C15975 * C17831) * cnst5)) + cnst2305) - C18156) * p) *
        cnst5;
    const double C8491 = (C18075 - ((C8500 * C17828) * cnst5)) - C18143;
    const double C7122 = C8491 + (yAB * C8408);
    const double C522 = C7122 + (zCD * C7107);
    const double cnst4291 = (-(0.5 * C144)) - (0.5 * C333);
    gz[68] += cnst4291 + C522;
    gy[77] += cnst4291 + C522;
    const double C536 = C7122 + (yCD * C4517);
    const double cnst4296 = (-(0.5 * C158)) - (0.5 * C347);
    gz[70] += cnst4296 + C536;
    gy[79] += cnst4296 + C536;
    const double cnst4301 = ((C2728 * C17827) + C23900) * cnst5;
    const double C2706 = -cnst4301;
    const double C6953 = (C8284 - C2706) + (zAB * C8116);
    const double C368 = C6953 + (yCD * C6945);
    const double C9361 = -(((C9329 * C17828) + C23922) * cnst5);
    const double C2445 =
        ((C23158 * cnst5) - ((C2467 * C17827) * cnst5)) - ((C9361 * p) * cnst5);
    const double C6746 = (C8032 - C2445) + (zAB * C7864);
    const double C179 = C6746 + (yCD * C6738);
    gz[127] += (cnst2336 * C179) - (cnst2336 * C368);
    const double C382 = C6953 + (xCD * C6969);
    const double C193 = C6746 + (xCD * C6762);
    gz[129] += (cnst2336 * C193) - (cnst2336 * C382);
    gz[99] += cnst0 * (((C8347 - C3449) + (zAB * C8833)) + (xCD * C7566));
    const double C10042 = t[81];
    const double C2754 =
        ((C10042 * cnst5) - ((C2765 * C17828) * cnst5)) - ((C2848 * p) * cnst5);
    const double C17758 = t[110];
    const double C17822 = t[148];
    const double C2839 =
        ((3 * C17758) - ((C2848 * C17828) * cnst5)) -
        (((-(((C10177 * C17831) + C17822) * cnst5)) * p) * cnst5);
    const double C1497 = C2839 + (yAB * C2754);
    const double C329 = C1497 + (zCD * C1482);
    const double cnst4341 = cnst2336 * C329;
    const double C17731 = C2587 * p;
    const double C2493 = -(((C2504 * C17828) + C17731) * cnst5);
    const double C17836 =
        ((-(((C9635 * C17831) + C17816) * cnst5)) * p) * cnst5;
    const double C2578 = (C17744 - ((C2587 * C17828) * cnst5)) - C17836;
    const double C1290 = C2578 + (yAB * C2493);
    const double C140 = C1290 + (zCD * C1275);
    const double cnst4353 = cnst2336 * C140;
    gx[122] += cnst4353 - cnst4341;
    gy[113] += cnst4353 - cnst4341;
    const double C343 = C1497 + (yCD * C1505);
    const double cnst4355 = cnst2336 * C343;
    const double C154 = C1290 + (yCD * C3965);
    const double cnst4357 = cnst2336 * C154;
    gx[124] += cnst4357 - cnst4355;
    gy[115] += cnst4357 - cnst4355;
    const double C1842 = (C2578 - C3266) + (xAB * C3269);
    gx[5] += cnst0 * (C1842 + (zCD * C1827));
    gx[7] += cnst0 * (C1842 + (yCD * C1850));
    const double C3686 =
        ((((C3693 * be) * cnst5) - ((C3696 * C17827) * cnst5)) + C17801) -
        ((C3379 * p) * cnst5);
    const double cnst4378 =
        (((C11053 * be) * cnst5) - ((C3379 * C17827) * cnst5)) +
        (C3696 * cnst1);
    const double C19608 = t[71];
    const double C19705 = t[92];
    const double C19652 = ((C22985 - ((C19608 * C17720) * cnst2)) - C23052) -
                          ((C19705 * C22917) * cnst20);
    const double cnst4399 = (cnst1980 - ((C19437 * C17720) * cnst2)) -
                            ((C19648 * C22833) * cnst1159);
    const double cnst4408 = (cnst1986 - ((C19045 * C17720) * cnst2)) -
                            ((C19507 * C22833) * cnst1159);
    const double C23093 = t[89];
    const double cnst4409 =
        cnst4408 -
        ((((cnst4399 - ((C19652 * C22917) * cnst20)) + C23093) * C22917) *
         cnst20);
    const double C19235 = cnst4409 + ((C19006 - cnst3501) * cnst2);
    const double C18210 = (((C22961 - ((C18177 * C17720) * cnst2)) - C23038) -
                           (C22835 * cnst3511)) +
                          ((C18178 - cnst3333) * cnst2);
    const double C18750 =
        -(((C18210 * C17732) * cnst2) + ((C19235 * C22924) * cnst20));
    const double C9300 = (((C22914 - ((C9317 * C17720) * cnst2)) - C23013) -
                          (C22835 * cnst3343)) +
                         ((C9349 - cnst3316) * cnst2);
    const double C22943 = (C18210 * C18172) * cnst20;
    const double C9514 = -(((C9300 * C17732) * cnst2) + (C22843 * C22943));
    const double C17813 =
        (-(((C9514 * C17724) * cnst2) + ((C18750 * C22923) * cnst20))) * p;
    const double cnst4441 =
        (((cnst2832 - ((C9680 * C17827) * cnst5)) + C17824) -
         (C17813 * cnst5)) *
        p;
    const double C987 =
        ((((cnst4378 + C17800) - (cnst4441 * cnst5)) - C3683) + (xAB * C3686)) +
        (xCD * C2217);
    gx[27] += cnst0 * C987;
    const double C17803 = t[114];
    const double C3462 =
        ((cnst1461 - (C17827 * C17749)) + C17803) - (C17735 * cnst5);
    const double C17734 = C9514 * p;
    const double C2614 =
        ((cnst1721 - (C17827 * cnst3346)) + C17749) - (C17734 * cnst5);
    const double C2010 = (C2614 - C3459) + (xAB * C3462);
    const double cnst4457 = (C9755 * be) * cnst5;
    const double C17722 = C9300 * cnst1;
    const double C23081 = (C9300 - C22943) * cnst78;
    const double C17814 =
        (C23081 - (((C9514 * C17732) * cnst2) + ((C18750 * C22924) * cnst20))) *
        p;
    const double C17864 = C17814 * cnst5;
    const double C17832 =
        (((C17722 - ((C9514 * C17831) * cnst5)) - C17864) * p) * cnst5;
    const double C2026 =
        ((((cnst4457 - ((C2668 * C17827) * cnst5)) + C17750) - C17832) -
         C3479) +
        (xAB * C3482);
    gx[83] += cnst0 * (C2026 + (zCD * C2010));
    gx[87] += cnst0 * (C2026 + (xCD * C2057));
    const double C17794 = t[36];
    const double C3219 =
        ((cnst1790 - (C17827 * C17739)) + C17794) - (C17727 * cnst5);
    const double C9426 = -(((C9300 * C17724) * cnst2) + (C22841 * C22943));
    const double C17726 = C9426 * p;
    const double C2533 =
        ((cnst1927 - (C17827 * cnst3408)) + C17739) - (C17726 * cnst5);
    const double C1803 = (C2533 - C3216) + (xAB * C3219);
    const double cnst4489 = (C9602 * be) * cnst5;
    const double cnst4502 =
        (-(((C18210 * C17724) * cnst2) + ((C19235 * C22923) * cnst20))) *
        C22923;
    const double C17863 =
        ((C23081 - (((C9426 * C17724) * cnst2) + (cnst4502 * cnst20))) * p) *
        cnst5;
    const double C17829 =
        (((C17722 - ((C9426 * C17828) * cnst5)) - C17863) * p) * cnst5;
    const double C1811 =
        ((((cnst4489 - ((C2560 * C17827) * cnst5)) + C17740) - C17829) -
         C3226) +
        (xAB * C3229);
    gx[1] += cnst0 * (C1811 + (yCD * C1803));
    gx[3] += cnst0 * (C1811 + (xCD * C1827));
    const double C17956 = C6106 * p;
    const double C12813 = (((C22931 - ((C12698 * C17724) * cnst2)) - C23021) -
                           (C22841 * C22988)) +
                          ((C12812 - cnst1527) * cnst2);
    const double C19978 = (((C22963 - ((C19887 * C17724) * cnst2)) - C23039) -
                           (C22841 * C22998)) +
                          ((C19872 - cnst2785) * cnst2);
    const double C22993 = (C19978 * C18172) * cnst20;
    const double C13049 = -(((C12813 * C17732) * cnst2) + (C22843 * C22993));
    const double C17918 = C13049 * p;
    const double C5620 =
        ((cnst1357 - (C17828 * cnst3465)) + C17922) - (C17918 * cnst5);
    const double cnst4551 = ((C22978 - ((C20647 * C17724) * cnst2)) - C23048) -
                            ((C21077 * C22923) * cnst20);
    const double C20834 = cnst4551 + ((C20632 - cnst2811) * cnst2);
    const double C20421 =
        -(((C19978 * C17732) * cnst2) + ((C20834 * C22924) * cnst20));
    const double C17969 =
        (-(((C13049 * C17720) * cnst2) + ((C20421 * C22917) * cnst20))) * p;
    const double C17921 = (((cnst2987 - ((C12888 * C17828) * cnst5)) + C17974) -
                           (C17969 * cnst5)) *
                          p;
    const double C5030 = (cnst3633 - (((C5620 * C17827) + C17921) * cnst5)) +
                         (yAB * (-(((C6412 * C17827) + C17956) * cnst5)));
    gy[37] += cnst0 * (C5030 + (yCD * C5022));
    const double C5046 = (C5620 - C3723) + (yAB * C6412);
    gy[39] += cnst0 * (C5030 + (xCD * C5046));
    const double cnst4571 = (C3489 * be) * cnst5;
    const double C6115 =
        (((cnst3636 - ((C6106 * C17828) * cnst5)) + (C6187 * cnst1)) + C17950) -
        (C17921 * cnst5);
    const double C4846 =
        (C6115 - C3499) + (yAB * (((cnst4571 - (C17828 * cnst1718)) + C17952) -
                                  (C17956 * cnst5)));
    gy[94] += cnst0 * (C4846 + (yCD * C4839));
    const double C17917 = C12813 * cnst1;
    const double C23101 = (C12813 - C22993) * cnst78;
    const double C17973 = (C23101 - (((C13049 * C17732) * cnst2) +
                                     ((C20421 * C22924) * cnst20))) *
                          p;
    const double C18014 = C17973 * cnst5;
    const double C17995 =
        (((C17917 - ((C13049 * C17831) * cnst5)) - C18014) * p) * cnst5;
    const double C5061 =
        ((((cnst1373 - ((C5647 * C17828) * cnst5)) + C17923) - C17995) -
         C3743) +
        (yAB * C6430);
    gy[41] += cnst0 * (C5061 + (zCD * C5046));
    gy[43] += cnst0 * (C5061 + (yCD * C5069));
    const double cnst4602 = C12812 * cnst5;
    const double C12843 =
        ((cnst1917 - (C17828 * cnst4602)) + C17957) - (C22837 * C17905);
    const double C17946 = t[161];
    const double C5953 =
        ((cnst1790 - (C17828 * C17889)) + C17946) - (C17906 * cnst5);
    const double C17890 = C5953 * cnst5;
    const double C5287 = ((cnst1927 - (C17828 * cnst2252)) + C17877) - C17985;
    const double C17980 = (C5287 * p) * cnst5;
    const double C5454 = ((cnst2671 - ((C12698 * C17828) * cnst5)) + cnst4602) -
                         (C22837 * C17917);
    const double cnst4623 = C5454 * cnst1;
    const double C12797 = -(((C12813 * C17720) * cnst2) + (C22835 * C22993));
    const double C17910 = C12797 * p;
    const double C5453 =
        ((cnst1820 - (C17828 * cnst3746)) + C17889) - (C17910 * cnst5);
    const double cnst4644 =
        (-(((C19978 * C17720) * cnst2) + ((C20834 * C22917) * cnst20))) *
        C22917;
    const double C18008 =
        ((C23101 - (((C12797 * C17720) * cnst2) + (cnst4644 * cnst20))) * p) *
        cnst5;
    const double C17986 =
        ((((cnst3236 - ((C12475 * C17828) * cnst5)) + cnst2252) - C18008) * p) *
        cnst5;
    const double C4616 =
        (((cnst4623 - ((C5453 * C17827) * cnst5)) - C17986) - C3226) +
        (yAB * (((C12843 * cnst1) - (C17827 * C17890)) - C17980));
    gy[10] += cnst0 * (C4616 + (yCD * C4608));
    const double C4632 = (C5453 - C3246) + (yAB * C5953);
    gy[12] += cnst0 * (C4616 + (xCD * C4632));
    const double cnst4656 = (-(0.5 * C81)) - (0.5 * C270);
    const double C16209 = -(((C16225 * C17720) * cnst2) + (C22835 * C23007));
    const double C18082 = C16209 * p;
    const double C8417 =
        ((cnst1485 - (C17831 * cnst3767)) + C18044) - (C18082 * cnst5);
    const double cnst4669 = (C11983 * be) * cnst5;
    const double C18121 =
        (-(((C16370 * C17720) * cnst2) + ((C22037 * C22917) * cnst20))) * p;
    const double C18080 = (((cnst4669 - ((C16121 * C17831) * cnst5)) + C18119) -
                           (C18121 * cnst5)) *
                          p;
    const double C8407 = -(((C8417 * C17828) + C18080) * cnst5);
    const double C7053 = C8407 + (xAB * C8408);
    const double C459 = C7053 + (zCD * C7038);
    gz[59] += cnst4656 + C459;
    gx[77] += cnst4656 + C459;
    const double cnst4685 = (-(0.5 * C95)) - (0.5 * C284);
    const double C17777 = t[117];
    const double C3190 =
        ((3 * C17777) - ((C10613 * C17831) * cnst5)) - ((C10897 * p) * cnst5);
    const double C3026 = t[127];
    const double C1781 = C3190 + (zAB * C3026);
    const double C7061 = 1 * C1781;
    const double C473 = C7053 + (yCD * C7061);
    gz[61] += cnst4685 + C473;
    gx[79] += cnst4685 + C473;
    const double C18094 = C8815 * p;
    const double C7789 = (cnst3573 - (((C8500 * C17827) + C18080) * cnst5)) +
                         (zAB * (-(((C9121 * C17827) + C18094) * cnst5)));
    gz[47] += cnst0 * (C7789 + (zCD * C7773));
    const double C7820 = (C8500 - C3753) + (zAB * C9121);
    gz[51] += cnst0 * (C7789 + (xCD * C7820));
    const double cnst4708 = (C3276 * be) * cnst5;
    const double C8824 =
        (((cnst3576 - ((C8815 * C17831) * cnst5)) + (C8662 * cnst1)) + C18095) -
        (C18080 * cnst5);
    const double C7420 =
        (C8824 - C3286) +
        (zAB * (((cnst4708 - (C17831 * C18036)) + C18088) - (C18094 * cnst5)));
    gz[26] += cnst0 * (C7420 + (zCD * C7406));
    const double C16255 =
        ((cnst1714 - (C17831 * cnst4227)) + C18102) - (C22837 * C18072);
    const double C18100 = C16255 * cnst1;
    const double C18068 = C9121 * cnst5;
    const double C8329 = ((cnst1357 - (C17831 * cnst2305)) + C18050) - C18142;
    const double C18139 = (C8329 * p) * cnst5;
    const double C7812 =
        (C8491 - C3743) + (zAB * ((C18100 - (C17828 * C18068)) - C18139));
    gz[50] += cnst0 * (C7812 + (zCD * C7797));
    gz[52] += cnst0 * (C7812 + (yCD * C7820));
    const double C18045 = C8896 * cnst5;
    const double C8077 = ((cnst1721 - (C17831 * cnst2462)) + C18022) - C18134;
    const double C18127 = (C8077 * p) * cnst5;
    const double cnst4754 =
        (-(((C21709 * C17720) * cnst2) + ((C22421 * C22917) * cnst20))) *
        C22917;
    const double C18151 =
        ((C23111 - (((C16209 * C17720) * cnst2) + (cnst4754 * cnst20))) * p) *
        cnst5;
    const double C18135 =
        ((((cnst1734 - ((C15446 * C17831) * cnst5)) + cnst2462) - C18151) * p) *
        cnst5;
    const double C8377 = (C18075 - ((C8417 * C17827) * cnst5)) - C18135;
    const double C7582 =
        (C8377 - C3479) + (zAB * ((C18100 - (C17827 * C18045)) - C18127));
    gz[101] += cnst0 * (C7582 + (zCD * C7566));
    const double C7613 = (C8417 - C3519) + (zAB * C8896);
    gz[105] += cnst0 * (C7582 + (xCD * C7613));
    const double C4332 = C5675 + (xAB * C5676);
    const double C5686 = -(((C5706 * C17827) + (C5705 * p)) * cnst5);
    const double C4340 = C5685 + (xAB * C5686);
    const double C429 = C4340 + (yCD * C4332);
    const double cnst4772 = (-cnst3882) - (0.5 * C301);
    gy[55] += cnst4772 + C429;
    gx[64] += C429 + cnst4772;
    const double C2993 = t[153];
    const double C1689 = C3082 + (yAB * C2993);
    const double C443 = C4340 + (xCD * C1689);
    const double cnst4777 = (-cnst3889) - (0.5 * C315);
    gy[57] += cnst4777 + C443;
    gx[66] += C443 + cnst4777;
    const double C4348 = C5695 + (xAB * C5696);
    const double C436 = C4348 + (zCD * C4332);
    const double cnst4783 = (-(0.5 * C58)) - (0.5 * C247);
    gy[56] += cnst4783 + C436;
    gx[65] += C436 + cnst4783;
    const double C464 = C4348 + (xCD * C4379);
    const double cnst4788 = (-(0.5 * C86)) - (0.5 * C275);
    gy[60] += cnst4788 + C464;
    gx[69] += C464 + cnst4788;
    const double C7022 = C8367 + (xAB * C8368);
    const double C431 = C7022 + (yCD * C7014);
    const double cnst4794 = (-(0.5 * C53)) - (0.5 * C242);
    gz[55] += cnst4794 + C431;
    gx[73] += cnst4794 + C431;
    const double C445 = C7022 + (xCD * C7038);
    const double cnst4799 = (-(0.5 * C67)) - (0.5 * C256);
    gz[57] += cnst4799 + C445;
    gx[75] += cnst4799 + C445;
    const double C18076 = C8417 * p;
    const double C8378 = -(((C8418 * C17827) + C18076) * cnst5);
    const double C7030 = C8377 + (xAB * C8378);
    const double C438 = C7030 + (zCD * C7014);
    const double cnst4808 = (-(0.5 * C60)) - (0.5 * C249);
    gz[56] += cnst4808 + C438;
    gx[74] += cnst4808 + C438;
    const double C466 = C7030 + (xCD * C7061);
    const double cnst4813 = (-(0.5 * C88)) - (0.5 * C277);
    gz[60] += cnst4813 + C466;
    gx[78] += cnst4813 + C466;
    const double C14870 = (4 * C23102) - (((C13707 * C17732) * cnst2) +
                                          ((C20522 * C22924) * cnst20));
    const double cnst4833 = (((4 * C17942) - ((C13707 * C17831) * cnst5)) -
                             ((C14870 * p) * cnst5)) *
                            p;
    const double C5908 =
        (((3 * C17930) - ((C5899 * C17831) * cnst5)) + C17942) -
        (cnst4833 * cnst5);
    const double C604 = (C5908 + (zAB * C5746)) + (zCD * C4517);
    const double cnst4838 = (-(0.5 * C226)) - (0.5 * C415);
    gy[80] += cnst4838 + C604;
    gz[71] += C604 + cnst4838;
    const double C5666 =
        (C17927 - ((C5676 * C17827) * cnst5)) - ((C5675 * p) * cnst5);
    const double C422 = (C5665 + (xAB * C5666)) + (xCD * C4332);
    const double cnst4849 = (-(0.5 * C44)) - (0.5 * C233);
    gy[54] += cnst4849 + C422;
    gx[63] += C422 + cnst4849;
    const double C2500 = -(((C9345 * C17831) + C23896) * cnst5);
    const double cnst4857 = ((C2500 * C17828) + C23893) * cnst5;
    const double C6777 =
        (cnst4857 - (((C8077 * C17828) + C18042) * cnst5)) + (zAB * C7904);
    const double C207 = C6777 + (zCD * C6762);
    const double C2761 = -(((C9890 * C17831) + C23902) * cnst5);
    const double C10159 = -(((C10129 * C17831) + C23931) * cnst5);
    const double C2750 = ((C23265 * cnst5) - ((C2761 * C17828) * cnst5)) -
                         ((C10159 * p) * cnst5);
    const double cnst4880 = C22865 * cnst5;
    const double C18141 =
        ((((cnst4880 - ((C15843 * C17831) * cnst5)) + C18062) - C18155) * p) *
        cnst5;
    const double C6984 =
        (((C18068 - ((C8329 * C17828) * cnst5)) - C18141) - C2750) +
        (zAB * C8156);
    const double C396 = C6984 + (zCD * C6969);
    gz[131] += (cnst2336 * C207) - (cnst2336 * C396);
    const double C6785 = (C8077 - C2500) + (zAB * C7914);
    const double C221 = C6777 + (yCD * C6785);
    const double C6992 = (C8329 - C2761) + (zAB * C8166);
    const double C410 = C6984 + (yCD * C6992);
    gz[133] += (cnst2336 * C221) - (cnst2336 * C410);
    const double C2989 = -(((C10432 * C17828) + C23907) * cnst5);
    const double C8554 = -(((C16225 * C17828) + C18085) * cnst5);
    const double C7176 = (C8554 - C2989) + (zAB * C8388);
    const double C3000 =
        (C23904 - ((C2989 * C17828) * cnst5)) - ((C10686 * p) * cnst5);
    const double C8563 =
        (C18087 - ((C8554 * C17828) * cnst5)) -
        ((((C18087 - ((C16370 * C17828) * cnst5)) - C18156) * p) * cnst5);
    gz[76] += ((-(0.5 * C200)) - (0.5 * C389)) +
              (((C8563 - C3000) + (zAB * C8398)) + (yCD * C7176));
    const double cnst4927 = ((C2761 * C17827) + C23901) * cnst5;
    const double C6961 =
        (cnst4927 - (((C8329 * C17827) + C18060) * cnst5)) + (zAB * C8126);
    const double C375 = C6961 + (zCD * C6945);
    const double C9392 = -(((C9329 * C17831) + C23923) * cnst5);
    const double C2456 =
        ((C23167 * cnst5) - ((C2500 * C17827) * cnst5)) - ((C9392 * p) * cnst5);
    const double C18126 =
        ((((cnst2221 - ((C15152 * C17831) * cnst5)) + C18021) - C18147) * p) *
        cnst5;
    const double C6754 =
        (((C18045 - ((C8077 * C17827) * cnst5)) - C18126) - C2456) +
        (zAB * C7874);
    const double C186 = C6754 + (zCD * C6738);
    gz[128] += (cnst2336 * C186) - (cnst2336 * C375);
    const double C403 = C6961 + (xCD * C6992);
    const double C214 = C6754 + (xCD * C6785);
    gz[132] += (cnst2336 * C214) - (cnst2336 * C403);
    const double cnst4964 = (C9617 * be) * cnst5;
    const double C17730 = (-(((C9426 * C17831) + C17813) * cnst5)) * p;
    const double cnst4973 =
        (((cnst4964 - ((C2587 * C17827) * cnst5)) + C17741) -
         (C17730 * cnst5)) -
        C3236;
    const double C17795 = t[82];
    const double C1819 =
        cnst4973 +
        (xAB * (((cnst4708 - (C17827 * C17741)) + C17795) - (C17731 * cnst5)));
    gx[2] += cnst0 * (C1819 + (zCD * C1803));
    gx[6] += cnst0 * (C1819 + (xCD * C1850));
    const double C17804 = t[139];
    const double cnst4981 = xAB * (((cnst4571 - (C17827 * cnst1426)) + C17804) -
                                   ((C2641 * p) * cnst5));
    const double C2623 =
        ((((C9739 * be) * cnst5) - ((C2641 * C17827) * cnst5)) + cnst1426) -
        (((-(((C9514 * C17828) + C17813) * cnst5)) * p) * cnst5);
    const double C2018 = (C2623 - C3469) + cnst4981;
    gx[82] += cnst0 * (C2018 + (yCD * C2010));
    gx[84] += cnst0 * (C2018 + (xCD * C2034));
    const double C1436 = (C2764 - C2761) + (xAB * C2765);
    const double C2772 = (C23898 - ((C2761 * C17831) * cnst5)) - C23946;
    const double C287 = ((C2775 - C2772) + (xAB * C2776)) + (zCD * C1436);
    const double C2503 = -(((C9300 * C17831) + C17734) * cnst5);
    const double C1229 = (C2503 - C2500) + (xAB * C2504);
    const double C2511 = (C23888 - ((C2500 * C17831) * cnst5)) - C23945;
    const double C1243 =
        (((C17722 - ((C2503 * C17831) * cnst5)) - C17832) - C2511) +
        (xAB * C2515);
    const double C98 = C1243 + (zCD * C1229);
    gx[116] += (cnst2336 * C98) - (cnst2336 * C287);
    const double C1413 = (C2731 - C2728) + (xAB * C2732);
    const double C259 = ((C2742 - C2739) + (xAB * C2743)) + (yCD * C1413);
    const double C2470 = -(((C9300 * C17828) + C17726) * cnst5);
    const double C1206 = (C2470 - C2467) + (xAB * C2471);
    const double C1213 =
        (((C17722 - ((C2470 * C17828) * cnst5)) - C17829) - C2478) +
        (xAB * C2482);
    const double C70 = C1213 + (yCD * C1206);
    gx[112] += (cnst2336 * C70) - (cnst2336 * C259);
    const double cnst5044 = (C9934 * be) * cnst5;
    const double C17912 = (-(((C12797 * C17831) + C17969) * cnst5)) * p;
    const double cnst5053 =
        (((cnst5044 - ((C5483 * C17828) * cnst5)) + C17891) -
         (C17912 * cnst5)) -
        C3266;
    const double C17947 = t[193];
    const double C4647 =
        cnst5053 +
        (yAB * (((cnst4708 - (C17828 * C17891)) + C17947) - (C17909 * cnst5)));
    gy[14] += cnst0 * (C4647 + (zCD * C4632));
    gy[16] += cnst0 * (C4647 + (yCD * C4655));
    const double C4034 = (C5314 - C2500) + (yAB * C5232);
    const double C4048 =
        (((C17888 - ((C5314 * C17831) * cnst5)) - C17988) - C2511) +
        (yAB * C5242);
    const double C163 = C4048 + (zCD * C4034);
    const double C5566 = -(((C12813 * C17831) + C17918) * cnst5);
    const double C4241 = (C5566 - C2761) + (yAB * C5484);
    const double C4255 =
        (((C17917 - ((C5566 * C17831) * cnst5)) - C17995) - C2772) +
        (yAB * C5494);
    const double C352 = C4255 + (zCD * C4241);
    gy[125] += (cnst2336 * C163) - (cnst2336 * C352);
    const double C3987 = (C5260 - C2434) + (yAB * C5172);
    const double C107 = ((C5251 - C2423) + (yAB * C5162)) + (xCD * C3987);
    const double C5512 = -(((C12813 * C17827) + C17910) * cnst5);
    const double C4194 = (C5512 - C2695) + (yAB * C5424);
    const double C5503 =
        (C17917 - ((C5512 * C17827) * cnst5)) -
        ((((C17917 - ((C12797 * C17827) * cnst5)) - C18008) * p) * cnst5);
    const double C296 = ((C5503 - C2684) + (yAB * C5414)) + (xCD * C4194);
    gy[117] += (cnst2336 * C107) - (cnst2336 * C296);
    const double C7605 =
        (C8407 - C3509) + (zAB * (-(((C8896 * C17828) + C18094) * cnst5)));
    gz[104] += cnst0 * (C7605 + (zCD * C7590));
    gz[106] += cnst0 * (C7605 + (yCD * C7613));
    const double cnst5108 = (C2761 * be) * cnst5;
    const double cnst5119 =
        ((((cnst1373 - ((C8329 * C17831) * cnst5)) + C18053) + C18065) -
         C18143) -
        C2772;
    const double C7006 =
        cnst5119 +
        (zAB * (((cnst5108 - ((C8166 * C17831) * cnst5)) + C18050) - C18139));
    const double C417 = C7006 + (zCD * C6992);
    const double cnst5123 = (C2500 * be) * cnst5;
    const double cnst5134 =
        ((((cnst4457 - ((C8077 * C17831) * cnst5)) + C18039) + C18043) -
         C18135) -
        C2511;
    const double C6799 =
        cnst5134 +
        (zAB * (((cnst5123 - ((C7914 * C17831) * cnst5)) + C18022) - C18127));
    const double C228 = C6799 + (zCD * C6785);
    gz[134] += (cnst2336 * C228) - (cnst2336 * C417);
    const double cnst5143 = C3219 * cnst5;
    const double cnst5146 =
        (((C3216 * be) * cnst5) - (C17827 * cnst5143)) +
        (((cnst1917 - (C17827 * cnst3394)) - (C17809 * cnst5)) * cnst1);
    const double cnst5157 =
        ((((C9570 * be) * cnst5) - ((C2533 * C17827) * cnst5)) + cnst5143) +
        C17738;
    const double cnst5172 = ((C22967 - ((C18210 * C17720) * cnst2)) - C23041) -
                            ((C19235 * C22917) * cnst20);
    const double C18685 = cnst5172 + ((3 * (C18177 - cnst3511)) * cnst78);
    const double C9333 =
        (((C22919 - ((C9300 * C17720) * cnst2)) - C23015) - (C22835 * C22943)) +
        ((3 * (C9317 - cnst3343)) * cnst78);
    const double C17808 =
        (-(((C9333 * C17724) * cnst2) + ((C18685 * C22923) * cnst20))) * p;
    const double C9574 =
        ((cnst1965 - ((C9426 * C17827) * cnst5)) + (3 * C17738)) -
        (C17808 * cnst5);
    const double C1802 = ((cnst5157 - ((C9574 * p) * cnst5)) - C3206) +
                         (xAB * ((cnst5146 + C17793) - ((C2533 * p) * cnst5)));
    gx[0] += cnst0 * (C1802 + (xCD * C1803));
    const double cnst5198 = C3462 * cnst5;
    const double cnst269 = t[121];
    const double cnst5201 =
        (((C3459 * be) * cnst5) - (C17827 * cnst5198)) +
        (((cnst1714 - (C17827 * cnst269)) - (C17811 * cnst5)) * cnst1);
    const double cnst5212 =
        ((((C9707 * be) * cnst5) - ((C2614 * C17827) * cnst5)) + cnst5198) +
        C17748;
    const double C17810 =
        (-(((C9333 * C17732) * cnst2) + ((C18685 * C22924) * cnst20))) * p;
    const double C9711 =
        ((cnst2221 - ((C9514 * C17827) * cnst5)) + (3 * C17748)) -
        (C17810 * cnst5);
    const double C2009 = ((cnst5212 - ((C9711 * p) * cnst5)) - C3449) +
                         (xAB * ((cnst5201 + C17802) - ((C2614 * p) * cnst5)));
    gx[81] += cnst0 * (C2009 + (xCD * C2010));
    const double C17907 = C5453 * p;
    const double C5962 =
        (((cnst3400 - (C17828 * C17890)) + (C12225 * cnst1)) + C17943) -
        (C17907 * cnst5);
    const double cnst5252 = ((C22969 - ((C19978 * C17724) * cnst2)) - C23042) -
                            ((C20834 * C22923) * cnst20);
    const double C20406 = cnst5252 + (3 * cnst2837);
    const double C13004 = (((C22933 - ((C12813 * C17724) * cnst2)) - C23022) -
                           (C22841 * C22993)) +
                          (3 * cnst2869);
    const double cnst5266 =
        ((-(((C13004 * C17720) * cnst2) + ((C20406 * C22917) * cnst20))) * p) *
        cnst5;
    const double C17911 =
        (((cnst1858 - ((C12797 * C17828) * cnst5)) + (3 * C17904)) - cnst5266) *
        p;
    const double C5463 =
        (((cnst3432 - ((C5453 * C17828) * cnst5)) + C17890) + C17904) -
        (C17911 * cnst5);
    gy[13] += cnst0 * (((C5463 - C3256) + (yAB * C5962)) + (yCD * C4632));
    const double cnst5270 = C6412 * cnst5;
    const double C6421 =
        (((cnst1445 - (C17828 * cnst5270)) + C17954) + C17951) -
        ((C5620 * p) * cnst5);
    const double C17972 =
        (-(((C13004 * C17732) * cnst2) + ((C20406 * C22924) * cnst20))) * p;
    const double C13152 =
        ((cnst4880 - ((C13049 * C17828) * cnst5)) + (3 * C17920)) -
        (C17972 * cnst5);
    const double C5629 =
        (((cnst2162 - ((C5620 * C17828) * cnst5)) + cnst5270) + C17920) -
        ((C13152 * p) * cnst5);
    gy[40] += cnst0 * (((C5629 - C3733) + (yAB * C6421)) + (yCD * C5046));
    const double cnst5303 =
        zAB * ((((cnst1511 - (C17831 * C18045)) + C18092) + C18097) -
               (C18076 * cnst5));
    const double cnst5322 = ((C22973 - ((C21709 * C17732) * cnst2)) - C23045) -
                            ((C22421 * C22924) * cnst20);
    const double C22066 = cnst5322 + (3 * C23113);
    const double C16501 = (((C22939 - ((C16225 * C17732) * cnst2)) - C23025) -
                           (C22843 * C23007)) +
                          (3 * C23108);
    const double cnst5336 =
        ((-(((C16501 * C17720) * cnst2) + ((C22066 * C22917) * cnst20))) * p) *
        cnst5;
    const double C16240 =
        (((cnst3385 * cnst5) - ((C16209 * C17831) * cnst5)) + (3 * C18071)) -
        cnst5336;
    const double C18083 = C16240 * p;
    const double C8427 =
        (((cnst1552 - ((C8417 * C17831) * cnst5)) + C18045) + C18071) -
        (C18083 * cnst5);
    gz[107] += cnst0 * (((C8427 - C3529) + cnst5303) + (zCD * C7613));
    const double cnst5345 =
        zAB * ((((cnst1365 - (C17831 * C18068)) + C18090) + C18096) -
               (C18081 * cnst5));
    const double cnst5363 =
        ((-(((C16501 * C17724) * cnst2) + ((C22066 * C22923) * cnst20))) * p) *
        cnst5;
    const double C16385 =
        (((C22866 * cnst5) - ((C16370 * C17831) * cnst5)) + (3 * C18084)) -
        cnst5363;
    const double C18086 = C16385 * p;
    const double C8509 =
        (((cnst2077 - ((C8500 * C17831) * cnst5)) + C18068) + C18084) -
        (C18086 * cnst5);
    gz[53] += cnst0 * (((C8509 - C3763) + cnst5345) + (zCD * C7820));
    const double C2956 = -(((C10432 * C17827) + C23905) * cnst5);
    const double C8527 = -(((C16225 * C17827) + C18082) * cnst5);
    const double C7152 = (C8527 - C2956) + (zAB * C8358);
    const double C10385 = (C23904 - ((C10417 * C17827) * cnst5)) - C23948;
    const double C2945 =
        (C23904 - ((C2956 * C17827) * cnst5)) - ((C10385 * p) * cnst5);
    const double C8518 =
        (C18087 - ((C8527 * C17827) * cnst5)) -
        ((((C18087 - ((C16209 * C17827) * cnst5)) - C18151) * p) * cnst5);
    gz[72] += ((-(0.5 * C172)) - (0.5 * C361)) +
              (((C8518 - C2945) + (zAB * C8348)) + (xCD * C7152));
    const double C10643 = t[122];
    const double C3037 =
        (((C10643 * cnst5) - ((C3026 * C17831) * cnst5)) + C17777) -
        ((C3190 * p) * cnst5);
    const double C12073 = (4 * C23083) - (((C10897 * C17732) * cnst2) +
                                          ((C18962 * C22924) * cnst20));
    const double C17792 = t[126];
    const double cnst5423 = (((4 * C17792) - ((C10897 * C17831) * cnst5)) -
                             ((C12073 * p) * cnst5)) *
                            p;
    const double C3199 =
        (((3 * C17780) - ((C3190 * C17831) * cnst5)) + C17792) -
        (cnst5423 * cnst5);
    const double C602 = (C3199 + (zAB * C3037)) + (zCD * C1781);
    const double cnst5428 = (-(0.5 * C224)) - (0.5 * C413);
    gx[80] += cnst5428 + C602;
    gz[62] += C602 + cnst5428;
    const double C3004 =
        (C17777 - ((C2993 * C17828) * cnst5)) - ((C3082 * p) * cnst5);
    const double C3091 = t[155];
    const double C511 = (C3091 + (yAB * C3004)) + (yCD * C1689);
    const double cnst5439 = (-(0.5 * C133)) - (0.5 * C322);
    gx[67] += cnst5439 + C511;
    gy[58] += C511 + cnst5439;
    const double C3022 =
        (cnst2526 - ((C10432 * C17831) * cnst5)) - ((C10805 * p) * cnst5);
    const double cnst5449 = ((C3022 * C17828) + C23908) * cnst5;
    const double C8581 =
        (((C22852 * cnst5) - ((C16225 * C17831) * cnst5)) + (3 * C18072)) -
        ((C16501 * p) * cnst5);
    const double C7191 =
        (cnst5449 - (((C8581 * C17828) + C18086) * cnst5)) + (zAB * C8408);
    gz[77] += ((-(0.5 * C207)) - (0.5 * C396)) + (C7191 + (zCD * C7176));
    const double C7199 = (C8581 - C3022) + (zAB * C8418);
    gz[79] += ((-(0.5 * C221)) - (0.5 * C410)) + (C7191 + (yCD * C7199));
    const double C10447 = -(((C10417 * C17828) + C23934) * cnst5);
    const double cnst5481 = ((C2989 * C17827) + (C10447 * p)) * cnst5;
    const double cnst5488 =
        ((C8554 * C17827) + ((-(((C16209 * C17828) + C18121) * cnst5)) * p)) *
        cnst5;
    const double C7160 = (cnst5481 - cnst5488) + (zAB * C8368);
    gz[73] += ((-(0.5 * C179)) - (0.5 * C368)) + (C7160 + (yCD * C7152));
    gz[75] += ((-(0.5 * C193)) - (0.5 * C382)) + (C7160 + (xCD * C7176));
    const double C17786 = t[84];
    const double C3015 = -(((C3026 * C17828) + C17786) * cnst5);
    const double C3100 = t[129];
    const double C1704 = C3100 + (yAB * C3015);
    const double C518 = C1704 + (zCD * C1689);
    const double cnst5507 = (-(0.5 * C140)) - (0.5 * C329);
    gx[68] += cnst5507 + C518;
    gy[59] += C518 + cnst5507;
    const double C532 = C1704 + (yCD * C4379);
    const double cnst5512 = (-(0.5 * C154)) - (0.5 * C343);
    gx[70] += cnst5512 + C532;
    gy[61] += C532 + cnst5512;
    const double C1428 = (C2753 - C2750) + (xAB * C2754);
    const double C266 = C1428 + (zCD * C1413);
    const double C1221 =
        (cnst4857 - (((C2503 * C17828) + C17730) * cnst5)) + (xAB * C2493);
    const double C77 = C1221 + (zCD * C1206);
    gx[113] += (cnst2336 * C77) - (cnst2336 * C266);
    const double C280 = C1428 + (yCD * C1436);
    const double C91 = C1221 + (yCD * C1229);
    gx[115] += (cnst2336 * C91) - (cnst2336 * C280);
    const double C4003 = (C5278 - C2456) + (yAB * C5192);
    const double C121 = C4003 + (zCD * C3987);
    const double C4210 =
        (cnst4927 - (((C5566 * C17827) + C17912) * cnst5)) + (yAB * C5444);
    const double C310 = C4210 + (zCD * C4194);
    gy[119] += (cnst2336 * C121) - (cnst2336 * C310);
    const double C149 = C4003 + (xCD * C4034);
    const double C338 = C4210 + (xCD * C4241);
    gy[123] += (cnst2336 * C149) - (cnst2336 * C338);
    const double C4448 = (C5818 - C3022) + (yAB * C5736);
    const double C10836 =
        ((3 * C23904) - ((C10805 * C17831) * cnst5)) - ((C17655 * p) * cnst5);
    const double C3033 =
        (((C23354 * cnst5) - ((C3022 * C17831) * cnst5)) + C23904) -
        ((C10836 * p) * cnst5);
    gy[71] += ((-(0.5 * C163)) - (0.5 * C352)) +
              (((C5827 - C3033) + (yAB * C5746)) + (zCD * C4448));
    const double C4401 = (C5764 - C2956) + (yAB * C5676);
    gy[63] += ((-(0.5 * C107)) - (0.5 * C296)) +
              (((C5755 - C2945) + (yAB * C5666)) + (xCD * C4401));
    const double C17979 =
        ((((cnst1965 - ((C12270 * C17828) * cnst5)) + C17876) - C18006) * p) *
        cnst5;
    const double C3995 =
        (((C17890 - ((C5287 * C17827) * cnst5)) - C17979) - C2445) +
        (yAB * C5182);
    const double C114 = C3995 + (yCD * C3987);
    const double C5539 =
        ((cnst2678 - ((C12813 * C17828) * cnst5)) + (3 * C17905)) -
        ((C13004 * p) * cnst5);
    const double C4202 = (cnst4301 - (((C5539 * C17827) + C17911) * cnst5)) +
                         (yAB * (-(((C5454 * C17827) + C17907) * cnst5)));
    const double C303 = C4202 + (yCD * C4194);
    gy[118] += (cnst2336 * C114) - (cnst2336 * C303);
    const double C4011 = (C5287 - C2467) + (yAB * C5202);
    const double C128 = C3995 + (xCD * C4011);
    const double C4218 = (C5539 - C2728) + (yAB * C5454);
    const double C317 = C4202 + (xCD * C4218);
    gy[120] += (cnst2336 * C128) - (cnst2336 * C317);
    const double cnst5614 = ((C3022 * C17827) + C23906) * cnst5;
    const double C7168 =
        (cnst5614 - (((C8581 * C17827) + C18083) * cnst5)) + (zAB * C8378);
    gz[74] += ((-(0.5 * C186)) - (0.5 * C375)) + (C7168 + (zCD * C7152));
    gz[78] += ((-(0.5 * C214)) - (0.5 * C403)) + (C7168 + (xCD * C7199));
    const double C1643 = (C3025 - C3022) + (xAB * C3026);
    gx[62] += ((-(0.5 * C98)) - (0.5 * C287)) +
              (((C3036 - C3033) + (xAB * C3037)) + (zCD * C1643));
    const double C1620 = (C2992 - C2989) + (xAB * C2993);
    gx[58] += ((-(0.5 * C70)) - (0.5 * C259)) +
              (((C3003 - C3000) + (xAB * C3004)) + (yCD * C1620));
    const double C2978 = -cnst5614;
    const double C4417 = (C5782 - C2978) + (yAB * C5696);
    gy[65] += ((-(0.5 * C121)) - (0.5 * C310)) + (C4417 + (zCD * C4401));
    gy[69] += ((-(0.5 * C149)) - (0.5 * C338)) + (C4417 + (xCD * C4448));
    const double C2698 = ((cnst1820 - (C17827 * cnst2105)) + C17755) - C17834;
    const double C1389 = (C2698 - C2695) + (xAB * C2699);
    const double C1397 = (C2709 - C2706) + (xAB * C2710);
    const double C238 = C1397 + (yCD * C1389);
    const double cnst5667 = C9349 * cnst5;
    const double C2438 = ((cnst2687 - ((C9317 * C17827) * cnst5)) + cnst5667) -
                         (C22837 * C17722);
    const double C2437 =
        ((cnst2695 - ((C9300 * C17827) * cnst5)) + (3 * C17723)) -
        ((C9333 * p) * cnst5);
    const double C1182 = (C2437 - C2434) + (xAB * C2438);
    const double cnst5685 = (C2467 * be) * cnst5;
    const double C2449 =
        ((cnst5685 - ((C2471 * C17827) * cnst5)) + (C9380 * cnst5)) -
        ((C2470 * p) * cnst5);
    const double C2448 =
        ((((C9361 * be) * cnst5) - ((C2470 * C17827) * cnst5)) +
         (3 * cnst4119)) -
        (((-(((C9333 * C17828) + C17808) * cnst5)) * p) * cnst5);
    const double C1190 = (C2448 - C2445) + (xAB * C2449);
    const double C49 = C1190 + (yCD * C1182);
    gx[109] += (cnst2336 * C49) - (cnst2336 * C238);
    const double C252 = C1397 + (xCD * C1413);
    const double C63 = C1190 + (xCD * C1206);
    gx[111] += (cnst2336 * C63) - (cnst2336 * C252);
    const double C1405 =
        (cnst4927 +
         (((cnst5044 - ((C2764 * C17827) * cnst5)) + C17758) - C17836)) +
        (xAB * ((cnst5108 - ((C2765 * C17827) * cnst5)) - C17843));
    const double C245 = C1405 + (zCD * C1389);
    const double C2460 =
        ((cnst5123 - ((C2504 * C17827) * cnst5)) + (C9411 * cnst5)) -
        ((C2503 * p) * cnst5);
    const double C2459 =
        ((((C9392 * be) * cnst5) - ((C2503 * C17827) * cnst5)) + (3 * C17744)) -
        (((-(((C9333 * C17831) + C17810) * cnst5)) * p) * cnst5);
    const double C1198 = (C2459 - C2456) + (xAB * C2460);
    const double C56 = C1198 + (zCD * C1182);
    gx[110] += (cnst2336 * C56) - (cnst2336 * C245);
    const double C273 = C1405 + (xCD * C1436);
    const double C84 = C1198 + (xCD * C1229);
    gx[114] += (cnst2336 * C84) - (cnst2336 * C273);
    const double C5791 = ((cnst1437 - (C17828 * cnst1666)) + C17927) - C17996;
    const double cnst5759 =
        (C5791 * C17827) +
        ((((cnst4669 - ((C13327 * C17828) * cnst5)) + C17926) - C18013) * p);
    const double C4409 = (cnst5481 - (cnst5759 * cnst5)) + (yAB * C5686);
    gy[64] += ((-(0.5 * C114)) - (0.5 * C303)) + (C4409 + (yCD * C4401));
    const double C4425 = (C5791 - C2989) + (yAB * C5706);
    gy[66] += ((-(0.5 * C128)) - (0.5 * C317)) + (C4409 + (xCD * C4425));
    const double C4026 =
        (cnst4857 +
         (((cnst4964 - ((C5314 * C17828) * cnst5)) + C17894) - C17987)) +
        (yAB * ((cnst5123 - ((C5232 * C17828) * cnst5)) - C17982));
    const double C142 = C4026 + (zCD * C4011);
    const double C5474 =
        ((cnst5108 - ((C5484 * C17828) * cnst5)) + (C12873 * cnst5)) -
        ((C5566 * p) * cnst5);
    const double C5557 =
        ((((C10159 * be) * cnst5) - ((C5566 * C17828) * cnst5)) +
         (3 * C17908)) -
        (((-(((C13004 * C17831) + C17972) * cnst5)) * p) * cnst5);
    const double C4233 = (C5557 - C2750) + (yAB * C5474);
    const double C331 = C4233 + (zCD * C4218);
    gy[122] += (cnst2336 * C142) - (cnst2336 * C331);
    const double C156 = C4026 + (yCD * C4034);
    const double C345 = C4233 + (yCD * C4241);
    gy[124] += (cnst2336 * C156) - (cnst2336 * C345);
    const double cnst5818 = (C3022 * be) * cnst5;
    const double C8428 =
        (((cnst5818 - ((C8418 * C17831) * cnst5)) + (C16255 * cnst5)) +
         C18072) -
        ((C8581 * p) * cnst5);
    const double cnst5834 =
        ((((C10836 * be) * cnst5) - ((C8581 * C17831) * cnst5)) +
         (3 * C18075)) +
        C18087;
    const double cnst5848 = ((C22956 - ((C16501 * C17732) * cnst2)) - C23035) -
                            ((C22066 * C22924) * cnst20);
    const double C16516 =
        (((C22867 * cnst5) - ((C16501 * C17831) * cnst5)) + (4 * C18087)) -
        (((cnst5848 + (4 * C23111)) * p) * cnst5);
    const double C606 =
        (((cnst5834 - ((C16516 * p) * cnst5)) - C3033) + (zAB * C8428)) +
        (zCD * C7199);
    gz[80] += ((-(0.5 * C228)) - (0.5 * C417)) + C606;
    const double C3011 = -cnst5449;
    const double C1635 = (C3014 - C3011) + (xAB * C3015);
    gx[59] += ((-(0.5 * C77)) - (0.5 * C266)) + (C1635 + (zCD * C1620));
    gx[61] += ((-(0.5 * C91)) - (0.5 * C280)) + (C1635 + (yCD * C1643));
    const double C2688 =
        ((((C2695 * be) * cnst5) - ((C2699 * C17827) * cnst5)) + C17755) -
        ((C2698 * p) * cnst5);
    const double cnst5882 =
        (((C9843 * be) * cnst5) - ((C2698 * C17827) * cnst5)) + (C2699 * cnst1);
    const double cnst5889 =
        ((((cnst3236 - ((C9635 * C17827) * cnst5)) + cnst2105) - C17863) * p) *
        cnst5;
    const double C231 =
        ((((cnst5882 + C17754) - cnst5889) - C2684) + (xAB * C2688)) +
        (xCD * C1389);
    const double cnst5897 =
        (((cnst1766 - (C17827 * cnst5667)) + C17807) - (C22837 * C17723)) *
        cnst5;
    const double cnst5904 =
        ((((C2434 * be) * cnst5) - ((C2438 * C17827) * cnst5)) + cnst5897) +
        C17723;
    const double cnst5915 =
        (((C9295 * be) * cnst5) - ((C2437 * C17827) * cnst5)) +
        ((3 * C2438) * cnst1);
    const double cnst5929 = ((C22941 - ((C9333 * C17720) * cnst2)) - C23026) -
                            ((C18685 * C22917) * cnst20);
    const double C9301 =
        ((cnst3295 - ((C9333 * C17827) * cnst5)) + (4 * C17722)) -
        (((cnst5929 + (4 * C23081)) * p) * cnst5);
    const double C1181 =
        (((cnst5915 + C17722) - ((C9301 * p) * cnst5)) - C2423) +
        (xAB * (cnst5904 - ((C2437 * p) * cnst5)));
    const double C40 = C1181 + (xCD * C1182);
    gx[108] += (cnst2336 * C40) - (cnst2336 * C231);
    const double C4440 =
        (C5809 - C3011) +
        (yAB * ((cnst5818 - ((C5736 * C17828) * cnst5)) - C18001));
    gy[68] += ((-(0.5 * C142)) - (0.5 * C331)) + (C4440 + (zCD * C4425));
    gy[70] += ((-(0.5 * C156)) - (0.5 * C345)) + (C4440 + (yCD * C4448));
    const double cnst5962 =
        ((((cnst4489 - ((C5287 * C17828) * cnst5)) + cnst3872) + C17888) -
         C17986) -
        C2478;
    const double C4018 =
        cnst5962 +
        (yAB * (((cnst5685 - ((C5202 * C17828) * cnst5)) + C17877) - C17980));
    const double C135 = C4018 + (yCD * C4011);
    const double C5464 =
        (((cnst3832 - ((C5454 * C17828) * cnst5)) + (C12843 * cnst5)) +
         C17905) -
        ((C5539 * p) * cnst5);
    const double cnst5992 = ((C22950 - ((C13004 * C17724) * cnst2)) - C23032) -
                            ((C20406 * C22923) * cnst20);
    const double C13019 =
        ((cnst3247 - ((C13004 * C17828) * cnst5)) + (4 * C17917)) -
        (((cnst5992 + (4 * C23101)) * p) * cnst5);
    const double C5548 =
        (((cnst3844 - ((C5539 * C17828) * cnst5)) + (3 * cnst4623)) + C17917) -
        ((C13019 * p) * cnst5);
    const double C324 = ((C5548 - C2739) + (yAB * C5464)) + (yCD * C4218);
    gy[121] += (cnst2336 * C135) - (cnst2336 * C324);
    const double C2960 = (cnst1727 - ((C10405 * C17827) * cnst5)) - C17854;
    const double C2959 = ((cnst1485 - (C17827 * cnst1402)) + C17777) - C17839;
    const double C1596 = (C2959 - C2956) + (xAB * C2960);
    const double cnst6009 = (C2989 * be) * cnst5;
    const double cnst6015 =
        xAB * ((cnst6009 - ((C2993 * C17827) * cnst5)) - ((C2992 * p) * cnst5));
    const double C17779 = t[154];
    const double C2970 =
        ((((C10447 * be) * cnst5) - ((C2992 * C17827) * cnst5)) + C17779) -
        (((-(((C9816 * C17828) + C17817) * cnst5)) * p) * cnst5);
    const double C1604 = (cnst5481 + C2970) + cnst6015;
    gx[55] += ((-(0.5 * C49)) - (0.5 * C238)) + (C1604 + (yCD * C1596));
    gx[57] += ((-(0.5 * C63)) - (0.5 * C252)) + (C1604 + (xCD * C1620));
    const double C1612 =
        (C2981 - C2978) +
        (xAB * ((cnst5818 - ((C3026 * C17827) * cnst5)) - C17855));
    gx[56] += ((-(0.5 * C56)) - (0.5 * C245)) + (C1612 + (zCD * C1596));
    gx[60] += ((-(0.5 * C84)) - (0.5 * C273)) + (C1612 + (xCD * C1643));
    const double C5716 = ((cnst6009 - ((C5706 * C17828) * cnst5)) + C17927) -
                         ((C5791 * p) * cnst5);
    const double cnst6070 =
        ((((cnst4264 - ((C13181 * C17828) * cnst5)) + cnst1666) - C18014) * p) *
        cnst5;
    const double cnst6071 =
        ((((cnst1453 - ((C5791 * C17828) * cnst5)) + C17929) + C17939) -
         cnst6070) -
        C3000;
    gy[67] += ((-(0.5 * C135)) - (0.5 * C324)) +
              ((cnst6071 + (yAB * C5716)) + (yCD * C4425));
    const double C2949 =
        ((((C2956 * be) * cnst5) - ((C2960 * C17827) * cnst5)) + C17777) -
        ((C2959 * p) * cnst5);
    const double cnst6092 =
        (((C10385 * be) * cnst5) - ((C2959 * C17827) * cnst5)) +
        (C2960 * cnst1);
    const double cnst6099 =
        ((((cnst1734 - ((C9816 * C17827) * cnst5)) + cnst1402) - C17864) * p) *
        cnst5;
    const double C420 =
        ((((cnst6092 + C17776) - cnst6099) - C2945) + (xAB * C2949)) +
        (xCD * C1596);
    gx[54] += ((-(0.5 * C40)) - (0.5 * C231)) + C420;
}
