/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2111_1_2(const double ae,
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
    const double C19562 = t[70];
    const double cnst85 = t[45];
    const double q = t[3];
    const double C24424 = (C19562 * q) * cnst85;
    const double C17732 = t[29];
    const double C19368 = t[63];
    const double C22799 = t[31];
    const double cnst3 = t[8];
    const double C22540 = -(((C19368 * C17732) * cnst3) + (C22799 * C24424));
    const double cnst131 = (C22540 * q) * cnst85;
    const double C20730 = t[65];
    const double C24438 = t[68];
    const double C19088 =
        C24438 - (((C20730 * C17732) * cnst3) + (C22799 * cnst131));
    const double C24422 = (C19088 * q) * cnst85;
    const double C17720 = t[42];
    const double C18493 = t[67];
    const double C22793 = t[20];
    const double C18316 = -(((C18493 * C17720) * cnst3) + (C22793 * C24422));
    const double C22791 = t[59];
    const double cnst104 = t[58];
    const double cnst137 = (C18316 * C22791) * cnst104;
    const double C22795 = t[57];
    const double C22856 = C22795 * cnst137;
    const double C10405 = t[56];
    const double C17724 = t[24];
    const double C22797 = t[10];
    const double C13211 = -(((C10405 * C17724) * cnst3) + (C22797 * C22856));
    const double p = t[5];
    const double C17911 = C13211 * p;
    const double C12195 = t[28];
    const double C17831 = t[30];
    const double C18002 = t[41];
    const double cnst1 = t[4];
    const double cnst7 = t[9];
    const double C6214 =
        ((C12195 * cnst1) - (C17831 * C18002)) - (C17911 * cnst7);
    const double C18180 = t[44];
    const double C24413 = t[47];
    const double cnst145 = ((C18180 * C17724) * cnst3) + (C22797 * C24413);
    const double C12085 = -cnst145;
    const double C18181 = t[46];
    const double C24418 = t[51];
    const double C18252 = -(((C18181 * C17724) * cnst3) + (C22797 * C24418));
    const double cnst151 = (C18252 * q) * cnst85;
    const double cnst153 = (C12085 - cnst151) * cnst3;
    const double C23034 = ae * cnst153;
    const double C18152 = t[23];
    const double C18965 = t[37];
    const double C22851 = t[11];
    const double cnst2 = t[6];
    const double C19714 =
        -(((C18152 * C17724) * cnst3) + ((C18965 * C22851) * cnst2));
    const double C18130 = t[7];
    const double cnst162 = (C19714 * C18130) * cnst2;
    const double C12165 =
        C23034 - (((C12195 * C17720) * cnst3) + (C22793 * cnst162));
    const double C17860 = C12165 * cnst1;
    const double C18977 = t[50];
    const double C24423 = t[64];
    const double C20585 = -(((C18977 * C17724) * cnst3) + (C22797 * C24423));
    const double cnst172 = (C20585 * q) * cnst85;
    const double cnst174 = (C18252 - cnst172) * cnst3;
    const double C23039 = ae * cnst174;
    const double C22816 = t[35];
    const double C22941 = t[18];
    const double C23027 = C22816 * C22941;
    const double C22818 = t[69];
    const double C22865 = t[21];
    const double C23028 = (C22818 * C22865) * ae;
    const double C22866 = t[13];
    const double cnst11 = t[12];
    const double xAB = t[2];
    const double cnst183 =
        ((((xAB * C23027) * cnst3) + ((C22793 * C23028) * cnst2)) * C22866) *
        cnst11;
    const double C19372 = -cnst183;
    const double C20538 =
        -(((C18965 * C17724) * cnst3) + ((C19372 * C22851) * cnst2));
    const double cnst190 = (C20538 * C18130) * cnst2;
    const double C19715 =
        C23039 - (((C19714 * C17720) * cnst3) + (C22793 * cnst190));
    const double cnst194 = (C19715 * C18130) * cnst2;
    const double C15079 = -(((C12165 * C17732) * cnst3) + (C22799 * cnst194));
    const double cnst197 = C15079 * cnst7;
    const double C23021 = t[19];
    const double C23022 = t[22];
    const double yAB = t[17];
    const double cnst206 =
        ((((yAB * C23021) * cnst3) + ((C22797 * C23022) * cnst2)) * C22866) *
        cnst11;
    const double C19730 = -cnst206;
    const double C23015 = t[25];
    const double C23016 = t[26];
    const double cnst215 =
        ((((yAB * C23015) * cnst3) + ((C22797 * C23016) * cnst2)) * C22866) *
        cnst11;
    const double C14260 = -cnst215;
    const double C22852 = t[32];
    const double C15606 =
        -(((C14260 * C17732) * cnst3) + ((C19730 * C22852) * cnst2));
    const double C23024 = t[34];
    const double C23025 = t[36];
    const double cnst227 =
        ((((yAB * C23024) * cnst3) + ((C22797 * C23025) * cnst2)) * C22866) *
        cnst11;
    const double C20523 = -cnst227;
    const double C21377 =
        -(((C19730 * C17732) * cnst3) + ((C20523 * C22852) * cnst2));
    const double cnst234 = (C21377 * C18130) * cnst2;
    const double C13227 =
        C23034 - (((C15606 * C17732) * cnst3) + (C22799 * cnst234));
    const double C18522 = -(((C18493 * C17724) * cnst3) + (C22797 * C24422));
    const double C22935 = (C18522 * C22791) * cnst104;
    const double C22893 = C22795 * C22935;
    const double cnst105 = t[60];
    const double C23035 = (C13227 - C22893) * cnst105;
    const double C22847 = C22793 * C18130;
    const double C18960 = -(((C18977 * C17720) * cnst3) + (C22793 * C24423));
    const double cnst246 = (C18960 * q) * cnst85;
    const double C18148 = t[52];
    const double cnst248 = (C18148 - cnst246) * cnst3;
    const double C23020 = ae * cnst248;
    const double C22082 =
        -(((C18965 * C17732) * cnst3) + ((C19372 * C22852) * cnst2));
    const double cnst257 = (C22082 * C18130) * cnst2;
    const double C21261 = t[38];
    const double C18321 =
        C23020 - (((C21261 * C17732) * cnst3) + (C22799 * cnst257));
    const double C24412 = C22793 * q;
    const double C24439 = (C19368 - C24424) * cnst105;
    const double C24415 = C22799 * q;
    const double C22820 = bs[5];
    const double cnst81 = t[43];
    const double C19659 = (cnst81 * C22820) * cnst11;
    const double C22723 =
        -(((C19562 * C17732) * cnst3) + ((C19659 * C24415) * cnst85));
    const double C19511 =
        C24439 - (((C22540 * C17732) * cnst3) + ((C22723 * C24415) * cnst85));
    const double C19265 =
        -(((C19088 * C17720) * cnst3) + ((C19511 * C24412) * cnst85));
    const double cnst279 = (C19265 * C22791) * cnst104;
    const double C22882 = C22795 * cnst279;
    const double C19893 = -(((C18321 * C17724) * cnst3) + (C22797 * C22882));
    const double C12652 =
        C23035 - (((C13211 * C17720) * cnst3) + ((C19893 * C22847) * cnst2));
    const double C17969 = (C12652 * p) * cnst7;
    const double cnst287 = (C17860 - (C17831 * cnst197)) - C17969;
    const double C2264 = cnst287 + (xAB * C6214);
    const double C15226 = t[40];
    const double C18056 = C15226 * cnst1;
    const double C18072 = C15226 * p;
    const double C12255 = -(((C12195 * C17831) + C18072) * cnst7);
    const double C17930 = C12255 * cnst1;
    const double C17883 = C6214 * cnst7;
    const double cnst295 = C13211 * cnst7;
    const double cnst299 = (C20730 - cnst131) * cnst3;
    const double C19281 =
        cnst299 - (((C19088 * C17732) * cnst3) + ((C19511 * C24415) * cnst85));
    const double C18300 = t[62];
    const double cnst118 = t[66];
    const double cnst308 = (C18300 - cnst118) * cnst3;
    const double C18551 =
        cnst308 - (((C18493 * C17732) * cnst3) + (C22799 * C24422));
    const double cnst316 =
        (-(((C18551 * C17720) * cnst3) + ((C19281 * C24412) * cnst85))) *
        C22791;
    const double cnst317 = cnst316 * cnst104;
    const double C22869 = C22795 * cnst317;
    const double C14989 = t[33];
    const double cnst76 = t[39];
    const double cnst320 = (C14989 - cnst76) * cnst3;
    const double C10613 =
        cnst320 - (((C10405 * C17732) * cnst3) + (C22799 * C22856));
    const double C13415 = -(((C10613 * C17724) * cnst3) + (C22797 * C22869));
    const double C5735 = (C18002 - (C17831 * cnst295)) - ((C13415 * p) * cnst7);
    const double C17914 = C5735 * p;
    const double C6223 =
        ((C17930 - (C17831 * C17883)) + C18056) - (C17914 * cnst7);
    const double C18001 = C15079 * cnst1;
    const double C17992 = C15079 * p;
    const double C5232 = -(((C12165 * C17831) + C17992) * cnst7);
    const double cnst342 = (C15606 - cnst234) * cnst3;
    const double C13431 =
        cnst342 - (((C13227 * C17732) * cnst3) + (C22799 * C22893));
    const double C24414 = C22797 * q;
    const double C22872 =
        (-(((C18551 * C17724) * cnst3) + ((C19281 * C24414) * cnst85))) *
        C22791;
    const double C22950 = C22872 * cnst104;
    const double C22897 = C22795 * C22950;
    const double C23038 = (C13431 - C22897) * cnst105;
    const double C19606 =
        -(((C19562 * C17720) * cnst3) + ((C19659 * C24412) * cnst85));
    const double cnst360 = (C19606 * C22791) * cnst104;
    const double C22889 = C22795 * cnst360;
    const double C22487 = -(((C19372 * C17732) * cnst3) + (C22799 * C22889));
    const double cnst364 = (C22487 * C18130) * cnst2;
    const double cnst366 = (C22082 - cnst364) * cnst3;
    const double C23029 = (C19372 - C22889) * cnst105;
    const double C23032 = C22820 * C22941;
    const double C23033 = ((bs[6]) * C22865) * ae;
    const double cnst373 =
        ((((xAB * C23032) * cnst3) + ((C22793 * C23033) * cnst2)) * C22866) *
        cnst11;
    const double C19663 = -cnst373;
    const double C23030 = C22818 * C22941;
    const double C23031 = (C22820 * C22865) * ae;
    const double cnst382 =
        ((((xAB * C23030) * cnst3) + ((C22793 * C23031) * cnst2)) * C22866) *
        cnst11;
    const double C19566 = -cnst382;
    const double C22698 =
        -(((C19566 * C17732) * cnst3) + ((C19663 * C22852) * cnst2));
    const double C19515 =
        C23029 - (((C22487 * C17732) * cnst3) + ((C22698 * C22852) * cnst2));
    const double C19391 = -(((C19368 * C17720) * cnst3) + (C22793 * C24424));
    const double cnst398 = (C19391 * q) * cnst85;
    const double cnst400 = (C18960 - cnst398) * cnst3;
    const double C23026 = ae * cnst400;
    const double C19092 =
        C23026 - (((C22082 * C17732) * cnst3) + (C22799 * cnst364));
    const double C19285 =
        cnst366 - (((C19092 * C17732) * cnst3) + ((C19515 * C22852) * cnst2));
    const double cnst411 = (C21261 - cnst257) * cnst3;
    const double C18555 =
        cnst411 - (((C18321 * C17732) * cnst3) + (C22799 * C22882));
    const double C20349 =
        -(((C18555 * C17724) * cnst3) + ((C19285 * C22851) * cnst2));
    const double C17951 =
        (C23038 - (((C13415 * C17720) * cnst3) + ((C20349 * C22847) * cnst2))) *
        p;
    const double C17886 =
        ((cnst197 - ((C12652 * C17831) * cnst7)) - (C17951 * cnst7)) * p;
    const double C17970 = C17886 * cnst7;
    const double cnst424 =
        (((C5232 * cnst1) - ((cnst287 * C17831) * cnst7)) + C18001) - C17970;
    const double zCD = t[1];
    const double C1043 = (cnst424 + (xAB * C6223)) + (zCD * C2264);
    const double cnst0 = t[0];
    const double res0 = cnst0 * C1043;
    gy[89] += res0;
    gx[35] += res0;
    gz[8] += cnst0 * C1043;
    const double xCD = t[14];
    const double C17827 = C17720 + (de * xCD);
    const double C8608 =
        ((C15606 * cnst1) - (C17827 * C18002)) - (C17992 * cnst7);
    const double C17910 = C13227 * cnst1;
    const double cnst431 = (C17910 - (C17827 * cnst295)) - C17969;
    const double zAB = t[16];
    const double C7359 = cnst431 + (zAB * C8608);
    const double C17940 = C14260 * cnst1;
    const double cnst433 = C15606 * cnst7;
    const double C13461 = (C17940 - (C17831 * cnst433)) - (C22795 * C17910);
    const double C17938 = C13461 * cnst1;
    const double C17870 = cnst287 * p;
    const double C17963 = C17870 * cnst7;
    const double C6178 = (C17938 - (C17827 * C17883)) - C17963;
    const double C5736 =
        (cnst433 - ((C13227 * C17831) * cnst7)) - ((C13431 * p) * cnst7);
    const double C5695 =
        ((C5736 * cnst1) - ((C5735 * C17827) * cnst7)) - C17970;
    const double C4900 = C5695 + (zAB * C6178);
    const double C940 = C4900 + (zCD * C7359);
    gy[101] += cnst0 * C940;
    gz[20] += cnst0 * C940;
    gx[47] += cnst0 * C940;
    const double C4931 = C5735 + (zAB * C6214);
    const double C968 = C4900 + (xCD * C4931);
    gy[105] += cnst0 * C968;
    gz[24] += cnst0 * C968;
    gx[51] += cnst0 * C968;
    const double C23013 = t[55];
    const double C9863 =
        C23013 - (((C12195 * C17724) * cnst3) + (C22797 * cnst162));
    const double C17755 = C9863 * cnst1;
    const double C24436 = t[61];
    const double C18333 =
        C24436 - (((C18252 * C17724) * cnst3) + (C22797 * cnst172));
    const double C20971 = -(((C19368 * C17724) * cnst3) + (C22797 * C24424));
    const double cnst470 = (C20971 * q) * cnst85;
    const double C19029 =
        C24438 - (((C20585 * C17724) * cnst3) + (C22797 * cnst470));
    const double C24421 = (C19029 * q) * cnst85;
    const double C18268 = -(((C18333 * C17720) * cnst3) + (C22793 * C24421));
    const double cnst476 = (C18268 * C22791) * cnst104;
    const double C22854 = C22795 * cnst476;
    const double C15476 = -(((C9863 * C17732) * cnst3) + (C22799 * C22854));
    const double cnst479 = C15476 * cnst7;
    const double C23014 = (C10405 - C22856) * cnst105;
    const double C10358 =
        C23014 - (((C13211 * C17724) * cnst3) + ((C19893 * C22851) * cnst2));
    const double C17844 = (C10358 * p) * cnst7;
    const double cnst487 = (C17755 - (C17831 * cnst479)) - C17844;
    const double C4862 = cnst487 + (yAB * C6214);
    const double C18017 = C15476 * cnst1;
    const double C18019 = C15476 * p;
    const double C2765 = -(((C9863 * C17831) + C18019) * cnst7);
    const double C23019 = (C10613 - C22869) * cnst105;
    const double C17825 =
        (C23019 - (((C13415 * C17724) * cnst3) + ((C20349 * C22851) * cnst2))) *
        p;
    const double C17775 =
        ((cnst479 - ((C10358 * C17831) * cnst7)) - (C17825 * cnst7)) * p;
    const double C17845 = C17775 * cnst7;
    const double cnst505 =
        (((C2765 * cnst1) - ((cnst487 * C17831) * cnst7)) + C18017) - C17845;
    const double C919 = (cnst505 + (yAB * C6223)) + (zCD * C4862);
    const double res1 = cnst0 * C919;
    gx[44] += res1;
    gy[98] += res1;
    gz[17] += cnst0 * C919;
    const double yCD = t[15];
    const double C17828 = C17724 + (de * yCD);
    const double C8635 =
        ((C14989 * cnst1) - (C17828 * C18002)) - (C18019 * cnst7);
    const double C17777 = C10405 * cnst1;
    const double cnst512 = (C17777 - (C17828 * cnst295)) - C17844;
    const double C7383 = cnst512 + (zAB * C8635);
    const double C11459 = t[27];
    const double C17807 = C11459 * cnst1;
    const double cnst514 = C14989 * cnst7;
    const double C10643 = (C17807 - (C17831 * cnst514)) - (C22795 * C17777);
    const double C17805 = C10643 * cnst1;
    const double C17766 = cnst487 * p;
    const double C17842 = C17766 * cnst7;
    const double C3746 = (C17805 - (C17828 * C17883)) - C17842;
    const double C3026 =
        (cnst514 - ((C10405 * C17831) * cnst7)) - ((C10613 * p) * cnst7);
    const double C3100 =
        ((C3026 * cnst1) - ((C5735 * C17828) * cnst7)) - C17845;
    const double C2394 = C3100 + (zAB * C3746);
    const double C1148 = C2394 + (zCD * C7383);
    gx[50] += cnst0 * C1148;
    gz[23] += cnst0 * C1148;
    gy[104] += cnst0 * C1148;
    const double C1162 = C2394 + (yCD * C4931);
    gx[52] += cnst0 * C1162;
    gz[25] += cnst0 * C1162;
    gy[106] += cnst0 * C1162;
    const double C17909 = C13211 * cnst1;
    const double C23023 = (C18321 - C22882) * cnst105;
    const double C18920 = (3 * C23023) - (((C18555 * C17732) * cnst3) +
                                          ((C19285 * C22852) * cnst2));
    const double C10897 =
        (3 * C23014) - (((C10613 * C17732) * cnst3) + (C22799 * C22869));
    const double cnst557 =
        ((-(((C10897 * C17724) * cnst3) + ((C18920 * C22851) * cnst2))) * p) *
        cnst7;
    const double C5745 =
        ((C17883 - ((C5735 * C17831) * cnst7)) + C17909) -
        (((((3 * C17909) - ((C13415 * C17831) * cnst7)) - cnst557) * p) *
         cnst7);
    const double C982 = (C5745 + (zAB * C6223)) + (zCD * C4931);
    const double res2 = cnst0 * C982;
    gx[53] += res2;
    gy[107] += res2;
    gz[26] += cnst0 * C982;
    const double cnst563 = ((C18180 * C17732) * cnst3) + (C22799 * C24413);
    const double C12115 = -cnst563;
    const double cnst565 = (C18300 * q) * cnst85;
    const double cnst567 = (C12115 - cnst565) * cnst3;
    const double C23043 = ae * cnst567;
    const double C14959 =
        C23043 - (((C14989 * C17720) * cnst3) + (C22793 * cnst76));
    const double C17990 = C14959 * cnst1;
    const double C15492 =
        C23043 - (((C15606 * C17724) * cnst3) + (C22797 * cnst234));
    const double C23048 = ae * cnst308;
    const double cnst586 =
        ((((yAB * C23027) * cnst3) + ((C22797 * C23028) * cnst2)) * C22866) *
        cnst11;
    const double C20931 = -cnst586;
    const double C22133 =
        -(((C20523 * C17732) * cnst3) + ((C20931 * C22852) * cnst2));
    const double cnst593 = (C22133 * C18130) * cnst2;
    const double C21392 =
        C23048 - (((C21377 * C17724) * cnst3) + (C22797 * cnst593));
    const double C22905 = (C21392 * C18130) * cnst2;
    const double cnst596 = (C15492 - C22905) * cnst105;
    const double C18273 =
        C23020 - (((C19714 * C17724) * cnst3) + (C22797 * cnst190));
    const double C21168 =
        -(((C19562 * C17724) * cnst3) + ((C19659 * C24414) * cnst85));
    const double C19496 =
        C24439 - (((C20971 * C17724) * cnst3) + ((C21168 * C24414) * cnst85));
    const double C19249 =
        -(((C19029 * C17720) * cnst3) + ((C19496 * C24412) * cnst85));
    const double cnst619 = (C19249 * C22791) * cnst104;
    const double C22881 = C22795 * cnst619;
    const double C21393 = -(((C18273 * C17732) * cnst3) + (C22799 * C22881));
    const double C15269 =
        cnst596 - (((C15476 * C17720) * cnst3) + ((C21393 * C22847) * cnst2));
    const double C18094 = (C15269 * p) * cnst7;
    const double cnst627 = (C17990 - (C17828 * cnst197)) - C18094;
    const double C2241 = cnst627 + (xAB * C8635);
    const double C15019 = -(((C14989 * C17828) + C18072) * cnst7);
    const double cnst632 = C15019 * cnst1;
    const double C18003 = C8635 * cnst7;
    const double cnst639 = (C20585 - cnst470) * cnst3;
    const double C19233 =
        cnst639 - (((C19029 * C17724) * cnst3) + ((C19496 * C24414) * cnst85));
    const double C18362 =
        cnst174 - (((C18333 * C17724) * cnst3) + (C22797 * C24421));
    const double cnst654 =
        (-(((C18362 * C17720) * cnst3) + ((C19233 * C24412) * cnst85))) *
        C22791;
    const double cnst655 = cnst654 * cnst104;
    const double C22868 = C22795 * cnst655;
    const double cnst658 = (C12195 - cnst162) * cnst3;
    const double C9982 =
        cnst658 - (((C9863 * C17724) * cnst3) + (C22797 * C22854));
    const double C15591 = -(((C9982 * C17732) * cnst3) + (C22799 * C22868));
    const double C8135 = (C18002 - (C17828 * cnst479)) - ((C15591 * p) * cnst7);
    const double C18020 = C8135 * p;
    const double C8644 =
        ((cnst632 - (C17828 * C18003)) + C18056) - (C18020 * cnst7);
    const double C7884 = -(((C14959 * C17828) + C17992) * cnst7);
    const double C15607 =
        cnst342 - (((C15492 * C17724) * cnst3) + (C22797 * C22905));
    const double C22871 =
        (-(((C18362 * C17732) * cnst3) + ((C19233 * C24415) * cnst85))) *
        C22791;
    const double C22948 = C22871 * cnst104;
    const double C22908 = C22795 * C22948;
    const double C23046 = (C15607 - C22908) * cnst105;
    const double C20946 = -(((C19372 * C17724) * cnst3) + (C22797 * C22889));
    const double cnst694 = (C20946 * C18130) * cnst2;
    const double cnst696 = (C20538 - cnst694) * cnst3;
    const double C21157 =
        -(((C19566 * C17724) * cnst3) + ((C19663 * C22851) * cnst2));
    const double C19484 =
        C23029 - (((C20946 * C17724) * cnst3) + ((C21157 * C22851) * cnst2));
    const double C19033 =
        C23026 - (((C20538 * C17724) * cnst3) + (C22797 * cnst694));
    const double C19237 =
        cnst696 - (((C19033 * C17724) * cnst3) + ((C19484 * C22851) * cnst2));
    const double cnst719 = (C19714 - cnst190) * cnst3;
    const double C18366 =
        cnst719 - (((C18273 * C17724) * cnst3) + (C22797 * C22881));
    const double C21847 =
        -(((C18366 * C17732) * cnst3) + ((C19237 * C22852) * cnst2));
    const double C18078 =
        (C23046 - (((C15591 * C17720) * cnst3) + ((C21847 * C22847) * cnst2))) *
        p;
    const double C18095 =
        (((cnst197 - ((C15269 * C17828) * cnst7)) - (C18078 * cnst7)) * p) *
        cnst7;
    const double cnst732 =
        (((C7884 * cnst1) - ((cnst627 * C17828) * cnst7)) + C18001) - C18095;
    const double C1015 = (cnst732 + (xAB * C8644)) + (yCD * C2241);
    const double res3 = cnst0 * C1015;
    gz[4] += res3;
    gx[31] += res3;
    gy[85] += cnst0 * C1015;
    const double C18018 = C15492 * cnst1;
    const double cnst736 = (C18018 - (C17827 * cnst479)) - C18094;
    const double C4815 = cnst736 + (yAB * C8608);
    const double cnst744 =
        ((((zAB * C23015) * cnst3) + ((C22799 * C23016) * cnst2)) * C22866) *
        cnst11;
    const double C17054 = -cnst744;
    const double C18070 = C17054 * cnst1;
    const double C15637 = (C18070 - (C17828 * cnst433)) - (C22795 * C18018);
    const double cnst748 = C15637 * cnst1;
    const double C18091 = (cnst627 * p) * cnst7;
    const double C8617 = (cnst748 - (C17827 * C18003)) - C18091;
    const double C18030 = C15607 * cnst1;
    const double C8136 =
        (cnst433 - ((C15492 * C17828) * cnst7)) - (C22795 * C18030);
    const double C8115 =
        ((C8136 * cnst1) - ((C8135 * C17827) * cnst7)) - C18095;
    const double C7298 = C8115 + (yAB * C8617);
    const double C683 = C7298 + (yCD * C4815);
    gz[10] += cnst0 * C683;
    gy[91] += cnst0 * C683;
    gx[37] += cnst0 * C683;
    const double C7314 = C8135 + (yAB * C8635);
    const double C697 = C7298 + (xCD * C7314);
    gz[12] += cnst0 * C697;
    gy[93] += cnst0 * C697;
    gx[39] += cnst0 * C697;
    const double C17767 = C9982 * cnst1;
    const double C23018 = (C9982 - C22868) * cnst105;
    const double C17823 =
        (C23018 - (((C15591 * C17732) * cnst3) + ((C21847 * C22852) * cnst2))) *
        p;
    const double C17853 = C17823 * cnst7;
    const double C2920 =
        (C17883 - ((cnst487 * C17828) * cnst7)) -
        ((((C17767 - ((C15591 * C17831) * cnst7)) - C17853) * p) * cnst7);
    const double C2325 = C2920 + (yAB * C3746);
    const double C1085 = C2325 + (zCD * C7314);
    gx[41] += cnst0 * C1085;
    gy[95] += cnst0 * C1085;
    gz[14] += cnst0 * C1085;
    const double C1099 = C2325 + (yCD * C4862);
    gx[43] += cnst0 * C1099;
    gy[97] += cnst0 * C1099;
    gz[16] += cnst0 * C1099;
    const double C2993 = -(((C10405 * C17828) + C17911) * cnst7);
    const double cnst788 =
        ((cnst295 - ((C10358 * C17828) * cnst7)) - C17853) * p;
    const double cnst790 =
        (((C2993 * cnst1) - ((cnst512 * C17828) * cnst7)) + C17909) -
        (cnst788 * cnst7);
    const double C767 = (cnst790 + (zAB * C8644)) + (yCD * C7383);
    const double res4 = cnst0 * C767;
    gx[49] += res4;
    gz[22] += res4;
    gy[103] += cnst0 * C767;
    const double cnst801 = (C18273 - C22881) * cnst105;
    const double C18800 = (3 * cnst801) - (((C18366 * C17724) * cnst3) +
                                           ((C19237 * C22851) * cnst2));
    const double cnst810 = (C9863 - C22854) * cnst105;
    const double C10177 =
        (3 * cnst810) - (((C9982 * C17724) * cnst3) + (C22797 * C22868));
    const double cnst820 =
        ((-(((C10177 * C17732) * cnst3) + ((C18800 * C22852) * cnst2))) * p) *
        cnst7;
    const double C8145 =
        ((C18003 - ((C8135 * C17828) * cnst7)) + C18017) -
        (((((3 * C18017) - ((C15591 * C17828) * cnst7)) - cnst820) * p) *
         cnst7);
    const double C704 = (C8145 + (yAB * C8644)) + (yCD * C7314);
    const double res5 = cnst0 * C704;
    gx[40] += res5;
    gz[13] += res5;
    gy[94] += cnst0 * C704;
    const double C12148 =
        cnst658 - (((C12165 * C17720) * cnst3) + (C22793 * cnst194));
    const double C19465 =
        C24439 - (((C19391 * C17720) * cnst3) + ((C19606 * C24412) * cnst85));
    const double C18999 =
        C24438 - (((C18960 * C17720) * cnst3) + (C22793 * cnst398));
    const double C19189 =
        cnst400 - (((C18999 * C17720) * cnst3) + ((C19465 * C24412) * cnst85));
    const double C18128 =
        C24436 - (((C18148 * C17720) * cnst3) + (C22793 * cnst246));
    const double cnst854 = (C18999 * q) * cnst85;
    const double C18164 =
        cnst248 - (((C18128 * C17720) * cnst3) + (C22793 * cnst854));
    const double cnst860 =
        (-(((C18164 * C17724) * cnst3) + ((C19189 * C24414) * cnst85))) *
        C22791;
    const double cnst861 = cnst860 * cnst104;
    const double C22894 = C22795 * cnst861;
    const double C15064 = -(((C12148 * C17732) * cnst3) + (C22799 * C22894));
    const double C7942 = (C18002 - (C17827 * cnst197)) - ((C15064 * p) * cnst7);
    const double C7221 = C7942 + (xAB * C8608);
    const double C21262 =
        C23048 - (((C21261 * C17720) * cnst3) + (C22793 * cnst257));
    const double cnst877 = (C21262 * C18130) * cnst2;
    const double C14942 =
        cnst320 - (((C14959 * C17720) * cnst3) + (C22793 * cnst877));
    const double C17989 = C14942 * cnst1;
    const double C22895 =
        (-(((C18164 * C17732) * cnst3) + ((C19189 * C24415) * cnst85))) *
        C22791;
    const double C22992 = C22895 * cnst104;
    const double C22907 = C22795 * C22992;
    const double C23045 = (C14942 - C22907) * cnst105;
    const double cnst889 = (C21168 * C22791) * cnst104;
    const double C22903 = C22795 * cnst889;
    const double C23042 = (C20931 - C22903) * cnst105;
    const double cnst895 =
        (C23042 - (((C20946 * C17720) * cnst3) + ((C21157 * C22847) * cnst2))) *
        C22847;
    const double C23041 = ae * cnst639;
    const double C20560 =
        C23041 - (((C20538 * C17720) * cnst3) + (C22793 * cnst694));
    const double C20749 =
        cnst696 - (((C20560 * C17720) * cnst3) + (cnst895 * cnst2));
    const double cnst909 = (C20560 * C18130) * cnst2;
    const double C19745 =
        cnst719 - (((C19715 * C17720) * cnst3) + (C22793 * cnst909));
    const double C21803 =
        -(((C19745 * C17732) * cnst3) + ((C20749 * C22852) * cnst2));
    const double C18075 =
        (C23045 - (((C15064 * C17724) * cnst3) + ((C21803 * C22851) * cnst2))) *
        p;
    const double C18106 = C18075 * cnst7;
    const double C7951 =
        (C18003 - ((cnst627 * C17827) * cnst7)) -
        ((((C17989 - ((C15064 * C17828) * cnst7)) - C18106) * p) * cnst7);
    const double C7229 = C7951 + (xAB * C8617);
    const double C620 = C7229 + (yCD * C7221);
    gz[1] += cnst0 * C620;
    gx[28] += cnst0 * C620;
    gy[82] += cnst0 * C620;
    const double C634 = C7229 + (xCD * C2241);
    gz[3] += cnst0 * C634;
    gx[30] += cnst0 * C634;
    gy[84] += cnst0 * C634;
    const double cnst926 = C8608 * cnst7;
    const double cnst928 = ((-(((C15606 * C17827) + C18072) * cnst7)) * cnst1) -
                           (C17827 * cnst926);
    const double C8599 = (cnst928 + C18056) - ((C7942 * p) * cnst7);
    const double C8106 = -(((C15492 * C17827) + C18019) * cnst7);
    const double cnst946 =
        (((C8106 * cnst1) - ((cnst736 * C17827) * cnst7)) + C18017) -
        ((((cnst479 - ((C15269 * C17827) * cnst7)) - C18106) * p) * cnst7);
    const double C863 = (cnst946 + (yAB * C8599)) + (xCD * C4815);
    const double res6 = cnst0 * C863;
    gz[9] += res6;
    gy[90] += res6;
    gx[36] += cnst0 * C863;
    const double C17859 = C12148 * cnst1;
    const double C23036 = (C12148 - C22894) * cnst105;
    const double C17947 =
        (C23036 - (((C15064 * C17732) * cnst3) + ((C21803 * C22852) * cnst2))) *
        p;
    const double C17977 = C17947 * cnst7;
    const double C5359 =
        (C17883 - ((cnst287 * C17827) * cnst7)) -
        ((((C17859 - ((C15064 * C17831) * cnst7)) - C17977) * p) * cnst7);
    const double C4762 = C5359 + (xAB * C6178);
    const double C814 = C4762 + (zCD * C7221);
    gy[83] += cnst0 * C814;
    gx[29] += cnst0 * C814;
    gz[2] += cnst0 * C814;
    const double C842 = C4762 + (xCD * C2264);
    gy[87] += cnst0 * C842;
    gx[33] += cnst0 * C842;
    gz[6] += cnst0 * C842;
    const double C5676 = -(((C13227 * C17827) + C17911) * cnst7);
    const double cnst976 =
        (((C5676 * cnst1) - ((cnst431 * C17827) * cnst7)) + C17909) -
        ((((cnst295 - ((C12652 * C17827) * cnst7)) - C17977) * p) * cnst7);
    const double C739 = (cnst976 + (zAB * C8599)) + (xCD * C7359);
    const double res7 = cnst0 * C739;
    gy[99] += res7;
    gz[18] += res7;
    gx[45] += cnst0 * C739;
    const double C20207 =
        ((3 * (C19715 - cnst909)) * cnst105) -
        (((C19745 * C17720) * cnst3) + ((C20749 * C22847) * cnst2));
    const double C12180 = ((3 * (C12165 - cnst194)) * cnst105) -
                          (((C12148 * C17720) * cnst3) + (C22793 * C22894));
    const double cnst1007 =
        ((-(((C12180 * C17732) * cnst3) + ((C20207 * C22852) * cnst2))) * p) *
        cnst7;
    const double cnst1009 =
        ((((3 * C18001) - ((C15064 * C17827) * cnst7)) - cnst1007) * p) * cnst7;
    const double C7933 =
        ((cnst926 - ((C7942 * C17827) * cnst7)) + C18001) - cnst1009;
    const double C613 = (C7933 + (xAB * C8599)) + (xCD * C7221);
    const double res8 = cnst0 * C613;
    gy[81] += res8;
    gz[0] += res8;
    gx[27] += cnst0 * C613;
    const double C22789 = ae * cnst3;
    const double C22921 = C22789 * C24413;
    const double C22844 = C22789 - 1;
    const double C22920 = C22844 * C18180;
    const double C12812 = ((C22920 - ((C14260 * C17724) * cnst3)) - C22921) -
                          ((C19730 * C22851) * cnst2);
    const double C17927 = C12812 * cnst1;
    const double C13137 = cnst563 + C15492;
    const double C17905 = C13137 * cnst7;
    const double C24417 = (C18493 * q) * cnst85;
    const double C22933 = C22789 * C24417;
    const double C24434 = (C18180 - C24413) * cnst105;
    const double C10432 =
        C24434 - (((C12115 * C17732) * cnst3) + (C22799 * cnst565));
    const double C22932 = C22844 * C10432;
    const double C13342 =
        ((C22932 - ((C13227 * C17724) * cnst3)) - C22933) - (C22797 * C22893);
    const double C17922 = C13342 * cnst1;
    const double C6439 = (C17927 - (C17831 * C17905)) - (C22795 * C17922);
    const double C22937 = (C18551 * C22791) * cnst104;
    const double C10805 =
        cnst567 - (((C10432 * C17732) * cnst3) + (C22799 * C24417));
    const double C22936 = C22844 * C10805;
    const double C13576 =
        ((C22936 - ((C13431 * C17724) * cnst3)) - C22937) - (C22797 * C22897);
    const double C17923 = C13576 * p;
    const double C5818 =
        (C17905 - ((C13342 * C17831) * cnst7)) - (C17923 * cnst7);
    const double C5138 = C5818 + (zAB * C6439);
    const double C17934 = C13137 * cnst1;
    const double C12873 = -(((C12812 * C17831) + (C13137 * p)) * cnst7);
    const double C17928 = C12873 * cnst1;
    const double C17906 = C6439 * cnst7;
    const double C17919 = C5818 * p;
    const double C6448 =
        ((C17928 - (C17831 * C17906)) + C17934) - (C17919 * cnst7);
    const double C19892 =
        C23039 - (((C21377 * C17732) * cnst3) + (C22799 * cnst593));
    const double C20876 =
        -(((C19088 * C17724) * cnst3) + ((C19511 * C24414) * cnst85));
    const double cnst1069 = (C20876 * C22791) * cnst104;
    const double C22901 = C22795 * cnst1069;
    const double C23040 = (C19892 - C22901) * cnst105;
    const double C22516 = -(((C20931 * C17732) * cnst3) + (C22799 * C22903));
    const double cnst1076 = (C22516 * C18130) * cnst2;
    const double cnst1078 = (C22133 - cnst1076) * cnst3;
    const double cnst1085 =
        ((((yAB * C23032) * cnst3) + ((C22797 * C23033) * cnst2)) * C22866) *
        cnst11;
    const double C21210 = -cnst1085;
    const double cnst1094 =
        ((((yAB * C23030) * cnst3) + ((C22797 * C23031) * cnst2)) * C22866) *
        cnst11;
    const double C21114 = -cnst1094;
    const double C22713 =
        -(((C21114 * C17732) * cnst3) + ((C21210 * C22852) * cnst2));
    const double C21064 =
        C23042 - (((C22516 * C17732) * cnst3) + ((C22713 * C22852) * cnst2));
    const double C20663 =
        C23041 - (((C22133 * C17732) * cnst3) + (C22799 * cnst1076));
    const double C20837 =
        cnst1078 - (((C20663 * C17732) * cnst3) + ((C21064 * C22852) * cnst2));
    const double cnst1115 = (C21377 - cnst593) * cnst3;
    const double C20121 =
        cnst1115 - (((C19892 * C17732) * cnst3) + (C22799 * C22901));
    const double C20480 = (3 * C23040) - (((C20121 * C17732) * cnst3) +
                                          ((C20837 * C22852) * cnst2));
    const double C24437 = (C18493 - C24422) * cnst105;
    const double C18916 = (3 * C24437) - (((C18551 * C17732) * cnst3) +
                                          ((C19281 * C24415) * cnst85));
    const double C22952 = (C18916 * C22791) * cnst104;
    const double C24435 = (C10432 - C24417) * cnst105;
    const double C17655 = (3 * C24435) - (((C10805 * C17732) * cnst3) +
                                          ((C18551 * C24415) * cnst85));
    const double C22951 = C22844 * C17655;
    const double cnst1142 =
        ((3 * C23035) - (((C13431 * C17732) * cnst3) + (C22799 * C22897))) *
        C17724;
    const double cnst1146 = (((C22951 - (cnst1142 * cnst3)) - C22952) -
                             ((C20480 * C22851) * cnst2)) *
                            p;
    const double C17924 =
        (((3 * C17922) - ((C13576 * C17831) * cnst7)) - (cnst1146 * cnst7)) * p;
    const double C5827 =
        ((C17906 - ((C5818 * C17831) * cnst7)) + C17922) - (C17924 * cnst7);
    gy[53] += cnst0 * ((C5827 + (zAB * C6448)) + (zCD * C5138));
    const double C11327 = -(((C12115 * C17724) * cnst3) + (C22797 * cnst565));
    const double C23876 = C11327 * p;
    const double cnst1155 = ((C12085 * C17831) + C23876) * cnst7;
    const double C3279 = cnst1155 + C5232;
    const double C23846 = C12085 * cnst1;
    const double C23868 = C11327 * cnst7;
    const double cnst1162 = ((C10432 * C17724) * cnst3) + (C22797 * C24417);
    const double C10671 = -cnst1162;
    const double C23843 = C10671 * p;
    const double C3753 = (C23846 - (C17831 * C23868)) - (C23843 * cnst7);
    const double C3433 = cnst287 - C3753;
    const double C1988 = C3433 + (zAB * C3279);
    const double C9590 = cnst145 + C12165;
    const double C17793 = C9590 * cnst1;
    const double C17741 = C3279 * cnst7;
    const double C17799 = C3433 * p;
    const double C3289 = (C17793 - (C17831 * C17741)) - (C17799 * cnst7);
    const double C23857 = C11327 * cnst1;
    const double C23201 = -cnst1155;
    const double C23847 = C23201 * cnst1;
    const double C14851 =
        -(((C10805 * C17724) * cnst3) + ((C18551 * C24414) * cnst85));
    const double C23872 = C14851 * p;
    const double C10701 =
        (C23868 - ((C10671 * C17831) * cnst7)) - (C23872 * cnst7);
    const double C23844 = C10701 * p;
    const double C3763 =
        ((C23847 - ((C3753 * C17831) * cnst7)) + C23857) - (C23844 * cnst7);
    const double C3442 = cnst424 - C3763;
    gx[26] += cnst0 * ((C3442 + (zAB * C3289)) + (zCD * C1988));
    const double C9349 = ((C22920 - ((C11459 * C17720) * cnst3)) - C22921) -
                         ((C18152 * C22847) * cnst2);
    const double C17796 = C9349 * cnst1;
    const double C9727 = cnst563 + C14959;
    const double C17749 = C9727 * cnst7;
    const double C10389 =
        ((C22932 - ((C10405 * C17720) * cnst3)) - C22933) - (C22793 * C22856);
    const double C17776 = C10389 * cnst1;
    const double C3522 = (C17796 - (C17831 * C17749)) - (C22795 * C17776);
    const double C2126 = C3433 + (yAB * C3522);
    const double C17802 = C9727 * cnst1;
    const double C9411 = -(((C9349 * C17831) + (C9727 * p)) * cnst7);
    const double C17797 = C9411 * cnst1;
    const double C17750 = C3522 * cnst7;
    const double C10597 =
        ((C22936 - ((C10613 * C17720) * cnst3)) - C22937) - (C22793 * C22869);
    const double C17787 = C10597 * p;
    const double C3025 =
        (C17749 - ((C10389 * C17831) * cnst7)) - (C17787 * cnst7);
    const double C17781 = C3025 * p;
    const double C3532 =
        ((C17797 - (C17831 * C17750)) + C17802) - (C17781 * cnst7);
    gx[98] += cnst0 * ((C3442 + (yAB * C3532)) + (zCD * C2126));
    const double cnst1222 =
        ((((zAB * C23021) * cnst3) + ((C22799 * C23022) * cnst2)) * C22866) *
        cnst11;
    const double C21277 = -cnst1222;
    const double C16224 = ((C22920 - ((C17054 * C17732) * cnst3)) - C22921) -
                          ((C21277 * C22852) * cnst2);
    const double C18066 = C16224 * cnst1;
    const double cnst88 = t[48];
    const double C15359 = cnst88 + C10405;
    const double C18012 = C15359 * cnst7;
    const double cnst1233 = (C18128 * q) * cnst85;
    const double C22916 = C22789 * cnst1233;
    const double C11455 = t[49];
    const double cnst95 = t[53];
    const double C9345 =
        C24434 - (((C11455 * C17720) * cnst3) + (C22793 * cnst95));
    const double C22915 = C22844 * C9345;
    const double C15167 =
        ((C22915 - ((C14959 * C17732) * cnst3)) - C22916) - (C22799 * cnst877);
    const double cnst1242 = C15167 * cnst7;
    const double C8842 = (C18066 - (C17827 * C18012)) - (p * cnst1242);
    const double C10939 = -(((C12085 * C17720) * cnst3) + (C22793 * cnst151));
    const double C23860 = C10939 * cnst7;
    const double cnst1254 = ((C9345 * C17724) * cnst3) + (C22797 * cnst1233);
    const double C9586 = -cnst1254;
    const double C23827 = C9586 * p;
    const double C3216 = (C23846 - (C17827 * C23860)) - (C23827 * cnst7);
    const double C8761 = cnst431 - C3216;
    const double C7497 = C8761 + (yAB * C8842);
    const double cnst1268 =
        ((((zAB * C23024) * cnst3) + ((C22799 * C23025) * cnst2)) * C22866) *
        cnst11;
    const double C22067 = -cnst1268;
    const double C22955 = C22789 * C24418;
    const double C22954 = C22844 * C18181;
    const double C21423 = ((C22954 - ((C21277 * C17732) * cnst3)) - C22955) -
                          ((C22067 * C22852) * cnst2);
    const double cnst1276 = (C21423 * C18130) * cnst2;
    const double cnst1282 = (((C22844 * C12115) - ((C16224 * C17732) * cnst3)) -
                             (C22789 * cnst565)) -
                            (C22799 * cnst1276);
    const double C16021 = cnst1282 + C23043;
    const double C18040 = C16021 * cnst1;
    const double C16255 =
        (C18070 - (((C12115 * be) + (C16224 * C17831)) * cnst7)) -
        (C22795 * C18040);
    const double C18068 = C16255 * cnst1;
    const double C11199 = -(((C12115 * C17720) * cnst3) + (C22793 * cnst565));
    const double C23875 = C11199 * p;
    const double cnst1290 = ((C11455 * C17831) + C23875) * cnst7;
    const double C8896 = cnst1290 + C3026;
    const double C18013 = C8896 * cnst7;
    const double cnst1297 = ((C9345 * C17732) * cnst3) + (C22799 * cnst1233);
    const double C9723 = -cnst1297;
    const double C23832 = C9723 * p;
    const double cnst1299 = ((C9345 * C17831) + C23832) * cnst7;
    const double cnst1300 = C12115 * cnst7;
    const double C3022 =
        (cnst1300 - ((C10432 * C17831) * cnst7)) - ((C10805 * p) * cnst7);
    const double cnst1306 = C3025 + C3022;
    const double C8077 = cnst1299 + cnst1306;
    const double C18093 = (C8077 * p) * cnst7;
    const double C8860 = (C18068 - (C17827 * C18013)) - C18093;
    const double cnst1316 =
        ((-(((C18300 * C17724) * cnst3) + (C22797 * cnst118))) * C24412) *
        cnst85;
    const double C11069 = -(((C11327 * C17720) * cnst3) + cnst1316);
    const double C23850 = C11069 * p;
    const double cnst1319 = ((C10939 * C17831) + C23850) * cnst7;
    const double C3276 = -cnst1319;
    const double cnst1331 =
        ((-(((C18128 * C17732) * cnst3) + (C22799 * cnst854))) * C24414) *
        cnst85;
    const double C23862 = (-(((C9723 * C17724) * cnst3) + cnst1331)) * p;
    const double C9617 = -(((C9586 * C17831) + C23862) * cnst7);
    const double C23829 = C9617 * p;
    const double C3236 =
        (C23847 - ((C3276 * C17827) * cnst7)) - (C23829 * cnst7);
    const double C8779 = C5695 - C3236;
    const double C7513 = C8779 + (yAB * C8860);
    gz[92] += cnst0 * (C7513 + (zCD * C7497));
    const double C8815 = cnst1319 + C5735;
    const double C7544 = C8815 + (yAB * C8896);
    gz[96] += cnst0 * (C7513 + (xCD * C7544));
    const double C23874 = C10939 * p;
    const double cnst1340 = ((C12085 * C17827) + C23874) * cnst7;
    const double C9067 = cnst1340 + C5676;
    const double C7635 = C8761 + (xAB * C9067);
    const double C9121 = cnst1155 + C5736;
    const double C18062 = C8815 * p;
    const double C9085 = -(((C9121 * C17827) + C18062) * cnst7);
    const double C7651 = C8779 + (xAB * C9085);
    gz[29] += cnst0 * (C7651 + (zCD * C7635));
    const double C7682 = C8815 + (xAB * C9121);
    gz[33] += cnst0 * (C7651 + (xCD * C7682));
    const double C5980 = cnst1290 + C2765;
    const double C23848 = C11455 * cnst1;
    const double C23863 = C11199 * cnst7;
    const double cnst1355 = ((C10432 * C17720) * cnst3) + (C22793 * C24417);
    const double C10417 = -cnst1355;
    const double C23841 = C10417 * p;
    const double C3519 = (C23848 - (C17831 * C23863)) - (C23841 * cnst7);
    const double C6133 = cnst487 - C3519;
    const double C4724 = C6133 + (zAB * C5980);
    const double C12432 = cnst88 + C9863;
    const double C17926 = C12432 * cnst1;
    const double C17874 = C5980 * cnst7;
    const double C17932 = C6133 * p;
    const double C5989 = (C17926 - (C17831 * C17874)) - (C17932 * cnst7);
    const double C23852 = C11199 * cnst1;
    const double C23103 = -cnst1290;
    const double C23849 = C23103 * cnst1;
    const double C12027 =
        -(((C10805 * C17720) * cnst3) + ((C18551 * C24412) * cnst85));
    const double C10477 =
        (C23863 - ((C10417 * C17831) * cnst7)) - ((C12027 * p) * cnst7);
    const double C23842 = C10477 * p;
    const double C3529 =
        ((C23849 - ((C3519 * C17831) * cnst7)) + C23852) - (C23842 * cnst7);
    const double C6142 = cnst505 - C3529;
    gy[26] += cnst0 * ((C6142 + (zAB * C5989)) + (zCD * C4724));
    const double C5000 = C6133 + (xAB * C6439);
    gy[35] += cnst0 * ((C6142 + (xAB * C6448)) + (zCD * C5000));
    const double cnst1381 = ((C11455 * C17828) + C23874) * cnst7;
    const double C8869 = cnst1381 + C2993;
    const double C9890 =
        C24434 - (((C12085 * C17724) * cnst3) + (C22797 * cnst151));
    const double C24416 = (C18333 * q) * cnst85;
    const double C9875 = -(((C9890 * C17720) * cnst3) + (C22793 * C24416));
    const double C23835 = C9875 * p;
    const double C3246 = (C23848 - (C17828 * C23860)) - (C23835 * cnst7);
    const double C8788 = cnst512 - C3246;
    const double C7521 = C8788 + (yAB * C8869);
    const double C8887 = -(((C8896 * C17828) + C18062) * cnst7);
    const double cnst1406 = ((C9890 * C17732) * cnst3) + (C22799 * C24416);
    const double C10265 = -cnst1406;
    const double cnst1414 =
        ((-(((C18333 * C17732) * cnst3) + (C22799 * C24421))) * C24412) *
        cnst85;
    const double C11839 = -(((C10265 * C17720) * cnst3) + cnst1414);
    const double C23866 = C11839 * p;
    const double C9934 = -(((C9875 * C17831) + C23866) * cnst7);
    const double C23837 = C9934 * p;
    const double C3266 =
        (C23849 - ((C3276 * C17828) * cnst7)) - (C23837 * cnst7);
    const double C8806 = C3100 - C3266;
    const double C7536 = C8806 + (yAB * C8887);
    gz[95] += cnst0 * (C7536 + (zCD * C7521));
    gz[97] += cnst0 * (C7536 + (yCD * C7544));
    const double C15931 = cnst145 + C13227;
    const double C18035 = C15931 * cnst7;
    const double C22929 = C22789 * C24416;
    const double C22928 = C22844 * C9890;
    const double C15697 =
        ((C22928 - ((C15492 * C17732) * cnst3)) - C22929) - (C22799 * C22905);
    const double cnst1427 = C15697 * cnst7;
    const double C9094 = (C18066 - (C17828 * C18035)) - (p * cnst1427);
    const double C7659 = C8788 + (xAB * C9094);
    const double C18036 = C9121 * cnst7;
    const double C23838 = C10265 * p;
    const double cnst1435 = ((C9890 * C17831) + C23838) * cnst7;
    const double cnst1436 = C5818 + C3022;
    const double C8329 = cnst1435 + cnst1436;
    const double C18102 = (C8329 * p) * cnst7;
    const double C9112 = (C18068 - (C17828 * C18036)) - C18102;
    const double C7674 = C8806 + (xAB * C9112);
    gz[32] += cnst0 * (C7674 + (zCD * C7659));
    gz[34] += cnst0 * (C7674 + (yCD * C7682));
    const double C2195 = C3025 + (zAB * C3522);
    const double C11958 = ((C22951 - ((C10897 * C17720) * cnst3)) - C22952) -
                          ((C18920 * C22847) * cnst2);
    const double C17788 = (((3 * C17776) - ((C10597 * C17831) * cnst7)) -
                           ((C11958 * p) * cnst7)) *
                          p;
    const double C3036 =
        ((C17750 - ((C3025 * C17831) * cnst7)) + C17776) - (C17788 * cnst7);
    gx[107] += cnst0 * ((C3036 + (zAB * C3532)) + (zCD * C2195));
    const double C18065 = C15359 * cnst1;
    const double cnst1460 = C3519 * be;
    const double cnst1475 =
        ((((zAB * C23027) * cnst3) + ((C22799 * C23028) * cnst2)) * C22866) *
        cnst11;
    const double C22472 = -cnst1475;
    const double C22972 = C22789 * C24423;
    const double C22971 = C22844 * C18977;
    const double C22191 = ((C22971 - ((C22067 * C17732) * cnst3)) - C22972) -
                          ((C22472 * C22852) * cnst2);
    const double cnst1483 = (C22191 * C18130) * cnst2;
    const double cnst1489 = (((C22844 * C18300) - ((C21423 * C17732) * cnst3)) -
                             (C22789 * cnst118)) -
                            (C22799 * cnst1483);
    const double C21438 = cnst1489 + C23048;
    const double C22906 = (C21438 * C18130) * cnst2;
    const double C16005 = -(((C16021 * C17720) * cnst3) + (C22793 * C22906));
    const double C16225 = (((C22932 - ((C16021 * C17732) * cnst3)) - C22933) -
                           (C22799 * C22906)) +
                          ((C16224 - cnst1276) * cnst3);
    const double C23050 = ae * cnst299;
    const double cnst1509 = (C22723 * C22791) * cnst104;
    const double C22914 = C22795 * cnst1509;
    const double C22981 = C22789 * C24424;
    const double C22980 = C22844 * C19368;
    const double C22546 =
        ((C22980 - ((C22472 * C17732) * cnst3)) - C22981) - (C22799 * C22914);
    const double cnst1516 = (C22546 * C18130) * cnst2;
    const double cnst1524 = (((C22844 * C20730) - ((C22191 * C17732) * cnst3)) -
                             (C22789 * cnst131)) -
                            (C22799 * cnst1516);
    const double C22206 = cnst1524 + C23050;
    const double C22912 = (C22206 * C18130) * cnst2;
    const double C22962 = C22789 * C24422;
    const double C22961 = C22844 * C18493;
    const double C21667 = (((C22961 - ((C21438 * C17732) * cnst3)) - C22962) -
                           (C22799 * C22912)) +
                          ((C21423 - cnst1483) * cnst3);
    const double C22909 = (C21667 * C18130) * cnst2;
    const double C16209 = -(((C16225 * C17720) * cnst3) + (C22793 * C22909));
    const double C18050 = C16209 * p;
    const double C8417 =
        (C18012 - (((C10417 * be) + (C16005 * C17831)) * cnst7)) -
        (C18050 * cnst7);
    const double C18044 = C8417 * p;
    const double C8905 =
        ((C17805 - ((cnst1460 + (C8896 * C17831)) * cnst7)) + C18065) -
        (C18044 * cnst7);
    const double C23845 = C10939 * cnst1;
    const double C11983 =
        -(((C10671 * C17720) * cnst3) + ((C18522 * C24412) * cnst85));
    const double C23870 = C11983 * p;
    const double C23851 =
        ((C23845 - ((C11069 * C17831) * cnst7)) - (C23870 * cnst7)) * p;
    const double C3286 =
        (C23845 - ((C3276 * C17831) * cnst7)) - (C23851 * cnst7);
    const double C8824 = C5745 - C3286;
    gz[98] += cnst0 * ((C8824 + (yAB * C8905)) + (zCD * C7544));
    const double C18064 = C15931 * cnst1;
    const double cnst1550 = C3753 * be;
    const double C16136 = -(((C16021 * C17724) * cnst3) + (C22797 * C22906));
    const double C16370 = -(((C16225 * C17724) * cnst3) + (C22797 * C22909));
    const double C18053 = C16370 * p;
    const double C8500 =
        (C18035 - (((C10671 * be) + (C16136 * C17831)) * cnst7)) -
        (C18053 * cnst7);
    const double C18049 = C8500 * p;
    const double C9130 =
        ((C17938 - ((cnst1550 + (C9121 * C17831)) * cnst7)) + C18064) -
        (C18049 * cnst7);
    gz[35] += cnst0 * ((C8824 + (xAB * C9130)) + (zCD * C7682));
    const double cnst1574 = ((C12115 * C17827) + C23875) * cnst7;
    const double C6385 = cnst1574 + C8106;
    const double C23853 = C12115 * cnst1;
    const double C3459 = (C23853 - (C17827 * C23863)) - (C23832 * cnst7);
    const double C6079 = cnst736 - C3459;
    const double C4953 = C6079 + (xAB * C6385);
    const double C6403 = -(((C6439 * C17827) + C17932) * cnst7);
    const double C12285 =
        ((C22915 - ((C12165 * C17724) * cnst3)) - C22916) - (C22797 * cnst194);
    const double C17871 = C12285 * cnst1;
    const double C20822 =
        -(((C19092 * C17724) * cnst3) + ((C19515 * C22851) * cnst2));
    const double cnst1606 =
        (C23040 - (((C19893 * C17720) * cnst3) + ((C20822 * C22847) * cnst2))) *
        C22851;
    const double cnst1613 = (C24437 - (((C18316 * C17720) * cnst3) +
                                       ((C19265 * C24412) * cnst85))) *
                            C22791;
    const double C11897 =
        C24435 - (((C10417 * C17720) * cnst3) + ((C18316 * C24412) * cnst85));
    const double C14422 = (((C22844 * C11897) - ((C12652 * C17724) * cnst3)) -
                           (cnst1613 * cnst104)) -
                          (cnst1606 * cnst2);
    const double C17979 = (C14422 * p) * cnst7;
    const double C17967 =
        (((C17871 - (((cnst1297 + C15269) * C17831) * cnst7)) - C17979) * p) *
        cnst7;
    const double C6097 =
        ((C6439 * cnst1) - ((C6133 * C17827) * cnst7)) - C17967;
    const double C4969 = C6097 + (xAB * C6403);
    gy[29] += cnst0 * (C4969 + (zCD * C4953));
    gy[33] += cnst0 * (C4969 + (xCD * C5000));
    const double C13327 = cnst1355 + C10358;
    const double C5764 = -(((C13342 * C17827) + (C13327 * p)) * cnst7);
    const double C5091 = C5764 + (zAB * C6385);
    const double C6376 =
        (C17934 - ((C6385 * C17827) * cnst7)) - ((C6079 * p) * cnst7);
    const double C5755 =
        (C17922 - ((C5764 * C17827) * cnst7)) -
        ((((C17922 - ((C13327 * C17827) * cnst7)) - C17979) * p) * cnst7);
    gy[45] += cnst0 * ((C5755 + (zAB * C6376)) + (xCD * C5091));
    const double C9847 =
        ((C22928 - ((C9863 * C17720) * cnst3)) - C22929) - (C22793 * C22854);
    const double C10057 = cnst1406 + C15269;
    const double C2764 = -(((C9847 * C17831) + (C10057 * p)) * cnst7);
    const double C1919 = C2764 + (yAB * C3279);
    const double C17754 = C9847 * cnst1;
    const double cnst1667 =
        (C23023 - (((C19893 * C17724) * cnst3) + ((C20822 * C22851) * cnst2))) *
        C22847;
    const double cnst1674 = (C24437 - (((C18522 * C17724) * cnst3) +
                                       ((C20876 * C24414) * cnst85))) *
                            C22791;
    const double C14793 =
        C24435 - (((C10671 * C17724) * cnst3) + ((C18522 * C24414) * cnst85));
    const double C11767 = (((C22844 * C14793) - ((C10358 * C17720) * cnst3)) -
                           (cnst1674 * cnst104)) -
                          (cnst1667 * cnst2);
    const double C17852 = (C11767 * p) * cnst7;
    const double C17841 =
        (((C17754 - ((C10057 * C17831) * cnst7)) - C17852) * p) * cnst7;
    const double C2775 = (C17754 - ((C2764 * C17831) * cnst7)) - C17841;
    gx[17] += cnst0 * ((C2775 + (yAB * C3289)) + (zCD * C1919));
    const double C17739 = C9590 * cnst7;
    const double C3249 = (C17796 - (C17828 * C17739)) - (C22795 * C17754);
    const double C3723 = (C23853 - (C17828 * C23868)) - (C23838 * cnst7);
    const double C3406 = cnst627 - C3723;
    const double C1965 = C3406 + (zAB * C3249);
    const double C17759 = C2764 * p;
    const double C3269 = (C17797 - (C17828 * C17741)) - (C17759 * cnst7);
    const double C3424 =
        ((C3522 * cnst1) - ((C3433 * C17828) * cnst7)) - C17841;
    const double C1980 = C3424 + (zAB * C3269);
    gx[23] += cnst0 * (C1980 + (zCD * C1965));
    gx[25] += cnst0 * (C1980 + (yCD * C1988));
    const double cnst1705 = ((C12115 * C17828) + C23876) * cnst7;
    const double C3492 = cnst1705 + C7884;
    const double C2103 = C3406 + (yAB * C3492);
    const double C3512 = -(((C3522 * C17828) + C17799) * cnst7);
    const double C2118 = C3424 + (yAB * C3512);
    gx[95] += cnst0 * (C2118 + (zCD * C2103));
    gx[97] += cnst0 * (C2118 + (yCD * C2126));
    const double C10509 = cnst1162 + C12652;
    const double C2992 = -(((C10389 * C17828) + (C10509 * p)) * cnst7);
    const double C2172 = C2992 + (zAB * C3492);
    const double cnst1718 = C3492 * cnst7;
    const double C3502 = (C17802 - (C17828 * cnst1718)) - ((C3406 * p) * cnst7);
    const double C3003 =
        (C17776 - ((C2992 * C17828) * cnst7)) -
        ((((C17776 - ((C10509 * C17828) * cnst7)) - C17852) * p) * cnst7);
    gx[103] += cnst0 * ((C3003 + (zAB * C3502)) + (yCD * C2172));
    const double C22931 = (C18362 * C22791) * cnst104;
    const double C10129 =
        cnst153 - (((C9890 * C17724) * cnst3) + (C22797 * C24416));
    const double C22930 = C22844 * C10129;
    const double C15843 =
        ((C22930 - ((C15607 * C17732) * cnst3)) - C22931) - (C22799 * C22908);
    const double C8302 =
        (C18035 - (C17828 * cnst1427)) - ((C15843 * p) * cnst7);
    const double C7728 = C8302 + (yAB * C9094);
    const double C18067 =
        (-(((C16224 * C17828) + (C15931 * p)) * cnst7)) * cnst1;
    const double cnst1747 = C9094 * cnst7;
    const double C9103 =
        ((C18067 - (C17828 * cnst1747)) + C18064) - ((C8302 * p) * cnst7);
    const double C18033 = C15697 * cnst1;
    const double C22148 =
        C23050 - (((C22133 * C17724) * cnst3) + (C22797 * cnst1076));
    const double C22911 = (C22148 * C18130) * cnst2;
    const double cnst1766 = (C21392 - C22911) * cnst105;
    const double C23051 = (C22472 - C22914) * cnst105;
    const double C22576 =
        C23051 - (((C22516 * C17724) * cnst3) + ((C22713 * C22851) * cnst2));
    const double C22334 =
        cnst1078 - (((C22148 * C17724) * cnst3) + ((C22576 * C22851) * cnst2));
    const double C21482 =
        cnst1115 - (((C21392 * C17724) * cnst3) + (C22797 * C22911));
    const double C21908 = (3 * cnst1766) - (((C21482 * C17724) * cnst3) +
                                            ((C22334 * C22851) * cnst2));
    const double cnst1789 = (C18333 - C24421) * cnst105;
    const double C18796 = (3 * cnst1789) - (((C18362 * C17724) * cnst3) +
                                            ((C19233 * C24414) * cnst85));
    const double C22946 = (C18796 * C22791) * cnst104;
    const double cnst1796 = (C9890 - C24416) * cnst105;
    const double C14590 = (3 * cnst1796) - (((C10129 * C17724) * cnst3) +
                                            ((C18362 * C24414) * cnst85));
    const double C22945 = C22844 * C14590;
    const double cnst1808 =
        ((3 * cnst596) - (((C15607 * C17724) * cnst3) + (C22797 * C22908))) *
        C17732;
    const double C18085 = (((C22945 - (cnst1808 * cnst3)) - C22946) -
                           ((C21908 * C22852) * cnst2)) *
                          p;
    const double cnst1814 =
        ((((3 * C18033) - ((C15843 * C17828) * cnst7)) - (C18085 * cnst7)) *
         p) *
        cnst7;
    const double C8311 =
        ((cnst1747 - ((C8302 * C17828) * cnst7)) + C18033) - cnst1814;
    gz[40] += cnst0 * ((C8311 + (yAB * C9103)) + (yCD * C7728));
    const double cnst1816 = C8869 * cnst7;
    const double cnst1821 = ((C9345 * C17828) + C23827) * cnst7;
    const double cnst1824 = ((C10432 * C17828) + C23843) * cnst7;
    const double C2989 = -cnst1824;
    const double cnst1825 = C2992 + C2989;
    const double C8050 = cnst1821 + cnst1825;
    const double C8851 = (C18067 - (C17827 * cnst1816)) - ((C8050 * p) * cnst7);
    const double C18011 = C15167 * cnst1;
    const double cnst1841 =
        (-(((C22148 * C17720) * cnst3) + ((C22576 * C22847) * cnst2))) * C22847;
    const double cnst1847 =
        ((cnst1766 - (((C21393 * C17720) * cnst3) + (cnst1841 * cnst2))) *
         C22852) *
        cnst2;
    const double cnst1853 = (cnst1789 - (((C18268 * C17720) * cnst3) +
                                         ((C19249 * C24412) * cnst85))) *
                            C22791;
    const double C11692 =
        cnst1796 - (((C9875 * C17720) * cnst3) + ((C18268 * C24412) * cnst85));
    const double C17201 = (((C22844 * C11692) - ((C15269 * C17732) * cnst3)) -
                           (cnst1853 * cnst104)) -
                          cnst1847;
    const double C15417 = (C18011 - (((cnst1254 + C12652) * C17828) * cnst7)) -
                          ((C17201 * p) * cnst7);
    const double C8770 =
        ((C9094 * cnst1) - ((C8788 * C17827) * cnst7)) - ((C15417 * p) * cnst7);
    const double C7505 = C8770 + (yAB * C8851);
    gz[91] += cnst0 * (C7505 + (yCD * C7497));
    gz[93] += cnst0 * (C7505 + (xCD * C7521));
    const double C18069 = C8788 * p;
    const double C9076 = -(((C9094 * C17827) + C18069) * cnst7);
    const double C7643 = C8770 + (xAB * C9076);
    gz[28] += cnst0 * (C7643 + (yCD * C7635));
    gz[30] += cnst0 * (C7643 + (xCD * C7659));
    const double C17872 = C12432 * cnst7;
    const double cnst1874 = C12285 * cnst7;
    const double C5926 = (C17927 - (C17827 * C17872)) - (p * cnst1874);
    const double C4677 = C6079 + (zAB * C5926);
    const double C2761 = -cnst1435;
    const double cnst1880 = C2764 + C2761;
    const double C5314 = cnst1299 + cnst1880;
    const double C17866 = C5314 * p;
    const double C5944 = (C17928 - (C17827 * C17874)) - (C17866 * cnst7);
    const double C4693 = C6097 + (zAB * C5944);
    gy[20] += cnst0 * (C4693 + (zCD * C4677));
    gy[24] += cnst0 * (C4693 + (xCD * C4724));
    const double C9380 = -(((C9349 * C17828) + (C9590 * p)) * cnst7);
    const double C17740 = C3249 * cnst7;
    const double C9966 =
        ((C22930 - ((C9982 * C17720) * cnst3)) - C22931) - (C22793 * C22868);
    const double C17760 = C9966 * p;
    const double C2731 =
        (C17739 - ((C9847 * C17828) * cnst7)) - (C17760 * cnst7);
    const double C17757 = C2731 * p;
    const double C3259 =
        (((C9380 * cnst1) - (C17828 * C17740)) + C17793) - (C17757 * cnst7);
    const double C23854 = (-cnst1705) * cnst1;
    const double C14664 =
        -(((C10129 * C17732) * cnst3) + ((C18362 * C24415) * cnst85));
    const double C23867 = C14664 * p;
    const double C10280 =
        (C23868 - ((C10265 * C17828) * cnst7)) - (C23867 * cnst7);
    const double C3733 = ((C23854 - ((C3723 * C17828) * cnst7)) + C23857) -
                         ((C10280 * p) * cnst7);
    const double C3415 = cnst732 - C3733;
    gx[22] += cnst0 * ((C3415 + (zAB * C3259)) + (yCD * C1965));
    gx[94] += cnst0 * ((C3415 + (yAB * C3502)) + (yCD * C2103));
    const double C19830 = ((C22954 - ((C19730 * C17724) * cnst3)) - C22955) -
                          ((C20523 * C22851) * cnst2);
    const double cnst1933 = (C19830 * C18130) * cnst2;
    const double cnst1939 = (((C22844 * C12085) - ((C12812 * C17724) * cnst3)) -
                             (C22789 * cnst151)) -
                            (C22797 * cnst1933);
    const double C12698 = cnst1939 + C23034;
    const double C17888 = C12698 * cnst1;
    const double C12843 =
        (C17940 - (((C12085 * be) + (C12812 * C17828)) * cnst7)) -
        (C22795 * C17888);
    const double cnst1942 = C12195 * cnst7;
    const double C2732 =
        (cnst1942 - ((C9863 * C17828) * cnst7)) - (C22795 * C17767);
    const double C5953 = cnst1381 + C2732;
    const double C17873 = C5953 * cnst7;
    const double cnst1949 = C12085 * cnst7;
    const double C2728 =
        (cnst1949 - ((C9890 * C17828) * cnst7)) - ((C10129 * p) * cnst7);
    const double cnst1955 = C2731 + C2728;
    const double C5287 = cnst1821 + cnst1955;
    const double C17961 = (C5287 * p) * cnst7;
    const double C5935 = ((C12843 * cnst1) - (C17827 * C17873)) - C17961;
    const double cnst1959 = ((C11199 * C17828) + C23850) * cnst7;
    const double C3489 = -cnst1959;
    const double C9739 = -(((C9723 * C17828) + C23862) * cnst7);
    const double C3469 =
        (C23854 - ((C3489 * C17827) * cnst7)) - ((C9739 * p) * cnst7);
    const double C6088 = C8115 - C3469;
    const double C4685 = C6088 + (zAB * C5935);
    gy[19] += cnst0 * (C4685 + (yCD * C4677));
    const double C6106 = cnst1959 + C8135;
    const double C4701 = C6106 + (zAB * C5953);
    gy[21] += cnst0 * (C4685 + (xCD * C4701));
    const double C6412 = cnst1705 + C8136;
    const double C6394 = -(((C6412 * C17827) + (C6106 * p)) * cnst7);
    const double C4961 = C6088 + (xAB * C6394);
    gy[28] += cnst0 * (C4961 + (yCD * C4953));
    const double C4977 = C6106 + (xAB * C6412);
    gy[30] += cnst0 * (C4961 + (xCD * C4977));
    const double cnst1978 = C3276 * be;
    const double C20590 = ((C22971 - ((C20523 * C17724) * cnst3)) - C22972) -
                          ((C20931 * C22851) * cnst2);
    const double cnst1992 = (C20590 * C18130) * cnst2;
    const double cnst2000 = (((C22844 * C18252) - ((C19830 * C17724) * cnst3)) -
                             (C22789 * cnst172)) -
                            (C22797 * cnst1992);
    const double C19845 = cnst2000 + C23039;
    const double C22892 = (C19845 * C18130) * cnst2;
    const double C12682 = -(((C12698 * C17720) * cnst3) + (C22793 * C22892));
    const double C20976 =
        ((C22980 - ((C20931 * C17724) * cnst3)) - C22981) - (C22797 * C22903);
    const double cnst2012 = (C20976 * C18130) * cnst2;
    const double cnst2020 = (((C22844 * C20585) - ((C20590 * C17724) * cnst3)) -
                             (C22789 * cnst470)) -
                            (C22797 * cnst2012);
    const double C20605 = cnst2020 + C23041;
    const double C22900 = (C20605 * C18130) * cnst2;
    const double cnst2024 =
        ((-(((C19845 * C17732) * cnst3) + (C22799 * C22900))) * C22847) * cnst2;
    const double C12903 = -(((C12698 * C17732) * cnst3) + (C22799 * C22892));
    const double C12888 = -(((C12903 * C17720) * cnst3) + cnst2024);
    const double C17896 = C12888 * p;
    const double C5483 = -(((C12682 * C17831) + C17896) * cnst7);
    const double C17892 = C5483 * p;
    const double C5971 =
        (C17930 - ((cnst1978 + (C5980 * C17828)) * cnst7)) - (C17892 * cnst7);
    const double cnst2038 = ((C3519 * C17828) + C23851) * cnst7;
    const double C6124 = cnst2038 + C2920;
    const double C4716 = C6124 + (zAB * C5971);
    gy[23] += cnst0 * (C4716 + (zCD * C4701));
    gy[25] += cnst0 * (C4716 + (yCD * C4724));
    const double cnst2045 = C12903 * cnst7;
    const double C20050 =
        ((C22961 - ((C19892 * C17724) * cnst3)) - C22962) - (C22797 * C22901);
    const double cnst2059 =
        (((C22844 * C10671) - ((C13342 * C17724) * cnst3)) - C22935) -
        ((C20050 * C22851) * cnst2);
    const double C13181 = cnst2059 + C23035;
    const double C5647 =
        (C17888 - (C17831 * cnst2045)) - ((C13181 * p) * cnst7);
    const double C17972 = (C5647 * p) * cnst7;
    const double C6430 =
        (C17938 - ((cnst1550 + (C6439 * C17828)) * cnst7)) - C17972;
    const double C4992 = C6124 + (xAB * C6430);
    gy[32] += cnst0 * (C4992 + (zCD * C4977));
    gy[34] += cnst0 * (C4992 + (yCD * C5000));
    const double C8878 = (C18065 - (C17828 * cnst1816)) - (C18069 * cnst7);
    const double C23094 = -cnst1381;
    const double C11779 =
        -(((C10129 * C17720) * cnst3) + ((C18362 * C24412) * cnst85));
    const double C9905 =
        (C23860 - ((C9875 * C17828) * cnst7)) - ((C11779 * p) * cnst7);
    const double C23836 = C9905 * p;
    const double C3256 =
        (((C23094 * cnst1) - ((C3246 * C17828) * cnst7)) + C23845) -
        (C23836 * cnst7);
    const double C8797 = cnst790 - C3256;
    gz[94] += cnst0 * ((C8797 + (yAB * C8878)) + (yCD * C7521));
    gz[31] += cnst0 * ((C8797 + (xAB * C9103)) + (yCD * C7659));
    const double C1896 = C2731 + (yAB * C3249);
    const double C11710 = ((C22945 - ((C10177 * C17720) * cnst3)) - C22946) -
                          ((C18800 * C22847) * cnst2);
    const double C17761 =
        (((3 * C17754) - ((C9966 * C17828) * cnst7)) - ((C11710 * p) * cnst7)) *
        p;
    const double C2742 =
        ((C17740 - ((C2731 * C17828) * cnst7)) + C17754) - (C17761 * cnst7);
    gx[13] += cnst0 * ((C2742 + (yAB * C3259)) + (yCD * C1896));
    const double C10012 = (C17807 - (C17828 * cnst1942)) - (C22795 * C17755);
    const double cnst2108 = C10012 * cnst1;
    const double cnst2109 = C3246 * be;
    const double C12813 = (((C22928 - ((C12698 * C17724) * cnst3)) - C22929) -
                           (C22797 * C22892)) +
                          ((C12812 - cnst1933) * cnst3);
    const double C22960 = C22789 * C24421;
    const double C22959 = C22844 * C18333;
    const double C19936 = (((C22959 - ((C19845 * C17724) * cnst3)) - C22960) -
                           (C22797 * C22900)) +
                          ((C19830 - cnst1992) * cnst3);
    const double C22896 = (C19936 * C18130) * cnst2;
    const double C12797 = -(((C12813 * C17720) * cnst3) + (C22793 * C22896));
    const double C17893 = C12797 * p;
    const double C5453 =
        (C17872 - (((C9875 * be) + (C12682 * C17828)) * cnst7)) -
        (C17893 * cnst7);
    const double C17890 = C5453 * p;
    const double C5962 =
        ((cnst2108 - ((cnst2109 + (C5953 * C17828)) * cnst7)) + C17926) -
        (C17890 * cnst7);
    const double C23856 =
        ((C23852 - ((C11069 * C17828) * cnst7)) - (C23866 * cnst7)) * p;
    const double C3499 =
        (C23852 - ((C3489 * C17828) * cnst7)) - (C23856 * cnst7);
    const double C6115 = C8145 - C3499;
    gy[22] += cnst0 * ((C6115 + (zAB * C5962)) + (yCD * C4701));
    const double C13049 = -(((C12813 * C17732) * cnst3) + (C22799 * C22896));
    const double C17901 = C13049 * p;
    const double C5620 =
        (C17905 - (((C10265 * be) + (C12903 * C17828)) * cnst7)) -
        (C17901 * cnst7);
    const double C6421 =
        ((cnst748 - (((C3723 * be) + (C6412 * C17828)) * cnst7)) + C17934) -
        ((C5620 * p) * cnst7);
    gy[31] += cnst0 * ((C6115 + (xAB * C6421)) + (yCD * C4977));
    const double C5172 =
        (cnst1942 - ((C12165 * C17827) * cnst7)) - (C22795 * C17859);
    const double C3219 = cnst1340 + C5172;
    const double cnst2178 = ((C11327 * C17827) + C23850) * cnst7;
    const double C3379 = cnst2178 + C7942;
    const double C1941 = C3379 + (zAB * C3219);
    const double C18136 = ((C22954 - ((C18152 * C17720) * cnst3)) - C22955) -
                          ((C18965 * C22847) * cnst2);
    const double cnst2191 = (C18136 * C18130) * cnst2;
    const double cnst2199 =
        (((C22844 * C11455) - ((C9349 * C17720) * cnst3)) - (C22789 * cnst95)) -
        (C22793 * cnst2191);
    const double C9317 = cnst2199 + C23013;
    const double C17723 = C9317 * cnst1;
    const double C18964 = ((C22971 - ((C18965 * C17720) * cnst3)) - C22972) -
                          ((C19372 * C22847) * cnst2);
    const double cnst2209 = (C18964 * C18130) * cnst2;
    const double cnst2217 = (((C22844 * C18148) - ((C18136 * C17720) * cnst3)) -
                             (C22789 * cnst246)) -
                            (C22793 * cnst2209);
    const double C18135 = cnst2217 + C23020;
    const double cnst2219 = (C18135 * C18130) * cnst2;
    const double C9441 = -(((C9317 * C17724) * cnst3) + (C22797 * cnst2219));
    const double cnst2222 = C9441 * cnst7;
    const double C18272 =
        ((C22959 - ((C18273 * C17720) * cnst3)) - C22960) - (C22793 * C22881);
    const double cnst2237 =
        (((C22844 * C9875) - ((C9847 * C17720) * cnst3)) - cnst476) -
        ((C18272 * C22847) * cnst2);
    const double C9635 = cnst2237 + cnst810;
    const double C2560 = (C17723 - (C17828 * cnst2222)) - ((C9635 * p) * cnst7);
    const double C17830 = (C2560 * p) * cnst7;
    const double C3229 =
        (cnst2108 - ((cnst2109 + (C3249 * C17827)) * cnst7)) - C17830;
    const double cnst2241 = ((C3723 * C17827) + C23856) * cnst7;
    const double C3388 = cnst2241 + C7951;
    const double C1949 = C3388 + (zAB * C3229);
    gx[19] += cnst0 * (C1949 + (yCD * C1941));
    gx[21] += cnst0 * (C1949 + (xCD * C1965));
    const double C7854 =
        (cnst514 - ((C14959 * C17827) * cnst7)) - (C22795 * C17989);
    const double C3462 = cnst1574 + C7854;
    const double C2079 = C3379 + (yAB * C3462);
    const double C9529 = -(((C9317 * C17732) * cnst3) + (C22799 * cnst2219));
    const double C19395 =
        ((C22980 - ((C19372 * C17720) * cnst3)) - C22981) - (C22793 * C22889);
    const double cnst2267 = (C19395 * C18130) * cnst2;
    const double cnst2275 = (((C22844 * C18960) - ((C18964 * C17720) * cnst3)) -
                             (C22789 * cnst398)) -
                            (C22793 * cnst2267);
    const double C19003 = cnst2275 + C23026;
    const double cnst2277 = (C19003 * C18130) * cnst2;
    const double cnst2281 =
        ((-(((C18135 * C17732) * cnst3) + (C22799 * cnst2277))) * C22851) *
        cnst2;
    const double C9680 = -(((C9529 * C17724) * cnst3) + cnst2281);
    const double C17746 = C9680 * p;
    const double C2641 = -(((C9529 * C17828) + C17746) * cnst7);
    const double C3472 =
        (cnst632 - (((C3489 * be) + (C3492 * C17827)) * cnst7)) -
        ((C2641 * p) * cnst7);
    const double C2087 = C3388 + (yAB * C3472);
    gx[91] += cnst0 * (C2087 + (yCD * C2079));
    gx[93] += cnst0 * (C2087 + (xCD * C2103));
    const double cnst2296 = C5926 * cnst7;
    const double cnst2298 =
        ((-(((C12812 * C17827) + (C12432 * p)) * cnst7)) * cnst1) -
        (C17827 * cnst2296);
    const double C22919 = (C18164 * C22791) * cnst104;
    const double cnst97 = t[54];
    const double C9329 =
        cnst97 - (((C9345 * C17720) * cnst3) + (C22793 * cnst1233));
    const double C22918 = C22844 * C9329;
    const double C12270 =
        ((C22918 - ((C12148 * C17724) * cnst3)) - C22919) - (C22797 * C22894);
    const double C5260 =
        (C17872 - (C17827 * cnst1874)) - ((C12270 * p) * cnst7);
    const double C5917 = (cnst2298 + C17926) - ((C5260 * p) * cnst7);
    const double C11634 =
        -(((C9329 * C17732) * cnst3) + ((C18164 * C24415) * cnst85));
    const double C23859 = C11634 * p;
    const double C9707 =
        (C23863 - ((C9723 * C17827) * cnst7)) - (C23859 * cnst7);
    const double C3449 =
        ((((-cnst1574) * cnst1) - ((C3459 * C17827) * cnst7)) + C23852) -
        ((C9707 * p) * cnst7);
    const double C6070 = cnst946 - C3449;
    gy[18] += cnst0 * ((C6070 + (zAB * C5917)) + (xCD * C4677));
    gy[27] += cnst0 * ((C6070 + (xAB * C6376)) + (xCD * C4953));
    const double C2587 = -(((C9441 * C17831) + C17746) * cnst7);
    const double C17731 = C2587 * p;
    const double C3239 =
        (C17930 - ((cnst1978 + (C3279 * C17827)) * cnst7)) - (C17731 * cnst7);
    const double cnst2345 = ((C3753 * C17827) + C23851) * cnst7;
    const double C3397 = cnst2345 + C5359;
    const double C1957 = C3397 + (zAB * C3239);
    gx[20] += cnst0 * (C1957 + (zCD * C1941));
    gx[24] += cnst0 * (C1957 + (xCD * C1988));
    const double cnst2352 = C9529 * cnst7;
    const double C18320 =
        ((C22961 - ((C18321 * C17720) * cnst3)) - C22962) - (C22793 * C22882);
    const double cnst2367 =
        (((C22844 * C10417) - ((C10389 * C17720) * cnst3)) - cnst137) -
        ((C18320 * C22847) * cnst2);
    const double C9816 = cnst2367 + C23014;
    const double C2668 = (C17723 - (C17831 * cnst2352)) - ((C9816 * p) * cnst7);
    const double C17833 = (C2668 * p) * cnst7;
    const double C3482 =
        (C17805 - ((cnst1460 + (C3522 * C17827)) * cnst7)) - C17833;
    const double C2095 = C3397 + (yAB * C3482);
    gx[92] += cnst0 * (C2095 + (zCD * C2079));
    gx[96] += cnst0 * (C2095 + (xCD * C2126));
    const double cnst2375 = C8842 * cnst7;
    const double cnst2377 =
        ((-(((C16224 * C17827) + (C15359 * p)) * cnst7)) * cnst1) -
        (C17827 * cnst2375);
    const double C15152 =
        ((C22918 - ((C14942 * C17732) * cnst3)) - C22919) - (C22799 * C22907);
    const double C8023 =
        (C18012 - (C17827 * cnst1242)) - ((C15152 * p) * cnst7);
    const double C8833 = (cnst2377 + C18065) - ((C8023 * p) * cnst7);
    const double C11574 =
        -(((C9329 * C17724) * cnst3) + ((C18164 * C24414) * cnst85));
    const double C23858 = C11574 * p;
    const double C9570 =
        (C23860 - ((C9586 * C17827) * cnst7)) - (C23858 * cnst7);
    const double C3206 =
        ((((-cnst1340) * cnst1) - ((C3216 * C17827) * cnst7)) + C23845) -
        ((C9570 * p) * cnst7);
    const double C8752 = cnst976 - C3206;
    gz[90] += cnst0 * ((C8752 + (yAB * C8833)) + (xCD * C7497));
    const double C9058 =
        (C18064 - ((C9067 * C17827) * cnst7)) - ((C8761 * p) * cnst7);
    gz[27] += cnst0 * ((C8752 + (xAB * C9058)) + (xCD * C7635));
    const double C4539 = C5260 + (xAB * C5926);
    const double C18639 =
        ((3 * (C18128 - cnst854)) * cnst105) -
        (((C18164 * C17720) * cnst3) + ((C19189 * C24412) * cnst85));
    const double C22939 = (C18639 * C22791) * cnst104;
    const double C11440 =
        ((3 * (C9345 - cnst1233)) * cnst105) -
        (((C9329 * C17720) * cnst3) + ((C18164 * C24412) * cnst85));
    const double C22938 = C22844 * C11440;
    const double C14275 = ((C22938 - ((C12180 * C17724) * cnst3)) - C22939) -
                          ((C20207 * C22851) * cnst2);
    const double cnst2447 = (((3 * C17871) - ((C12270 * C17827) * cnst7)) -
                             ((C14275 * p) * cnst7)) *
                            p;
    const double C5251 =
        ((cnst2296 - ((C5260 * C17827) * cnst7)) + C17871) - (cnst2447 * cnst7);
    gy[0] += cnst0 * ((C5251 + (xAB * C5917)) + (xCD * C4539));
    const double cnst2453 =
        ((C17940 - (C17827 * cnst1942)) - (C22795 * C17860)) * cnst7;
    const double cnst2460 =
        ((0.5 * cnst2453) - (((C3216 * be) + (C3219 * C17827)) * cnst7)) +
        C17793;
    const double C9300 = (((C22915 - ((C9317 * C17720) * cnst3)) - C22916) -
                          (C22793 * cnst2219)) +
                         ((C9349 - cnst2191) * cnst3);
    const double cnst2483 = (((C22844 * C18128) - ((C18135 * C17720) * cnst3)) -
                             (C22789 * cnst854)) -
                            (C22793 * cnst2277);
    const double C18168 = cnst2483 + ((C18136 - cnst2209) * cnst3);
    const double C22863 = (C18168 * C18130) * cnst2;
    const double C9426 = -(((C9300 * C17724) * cnst3) + (C22797 * C22863));
    const double C17726 = C9426 * p;
    const double C2533 =
        (C17739 - (((C9586 * be) + (C9441 * C17827)) * cnst7)) -
        (C17726 * cnst7);
    const double C3209 = cnst2460 - ((C2533 * p) * cnst7);
    const double C3693 = -cnst2178;
    const double cnst2498 =
        (((C23857 - ((C11069 * C17827) * cnst7)) - (C23862 * cnst7)) * p) *
        cnst7;
    const double C3683 = (C23857 - ((C3693 * C17827) * cnst7)) - cnst2498;
    const double C3370 = C7933 - C3683;
    gx[18] += cnst0 * ((C3370 + (zAB * C3209)) + (xCD * C1941));
    const double cnst2503 =
        ((C18070 - (C17827 * cnst514)) - (C22795 * C17990)) * cnst7;
    const double cnst2510 =
        ((0.5 * cnst2503) - (((C3459 * be) + (C3462 * C17827)) * cnst7)) +
        C17802;
    const double C9514 = -(((C9300 * C17732) * cnst3) + (C22799 * C22863));
    const double C17734 = C9514 * p;
    const double C2614 =
        (C17749 - (((C9723 * be) + (C9529 * C17827)) * cnst7)) -
        (C17734 * cnst7);
    const double C3452 = cnst2510 - ((C2614 * p) * cnst7);
    gx[90] += cnst0 * ((C3370 + (yAB * C3452)) + (xCD * C2079));
    const double C7428 = C8023 + (xAB * C8842);
    const double C22104 =
        C23050 - (((C22082 * C17720) * cnst3) + (C22793 * cnst364));
    const double cnst2540 = (C22104 * C18130) * cnst2;
    const double cnst2549 =
        (C23051 - (((C22487 * C17720) * cnst3) + ((C22698 * C22847) * cnst2))) *
        C22847;
    const double C22291 =
        cnst366 - (((C22104 * C17720) * cnst3) + (cnst2549 * cnst2));
    const double C21292 =
        cnst411 - (((C21262 * C17720) * cnst3) + (C22793 * cnst2540));
    const double C21753 =
        ((3 * (C21262 - cnst2540)) * cnst105) -
        (((C21292 * C17720) * cnst3) + ((C22291 * C22847) * cnst2));
    const double C14974 = ((3 * (C14959 - cnst877)) * cnst105) -
                          (((C14942 * C17720) * cnst3) + (C22793 * C22907));
    const double C17098 = ((C22938 - ((C14974 * C17732) * cnst3)) - C22939) -
                          ((C21753 * C22852) * cnst2);
    const double cnst2577 = (((3 * C18011) - ((C15152 * C17827) * cnst7)) -
                             ((C17098 * p) * cnst7)) *
                            p;
    const double C8014 =
        ((cnst2375 - ((C8023 * C17827) * cnst7)) + C18011) - (cnst2577 * cnst7);
    gz[81] += cnst0 * ((C8014 + (xAB * C8833)) + (xCD * C7428));
    const double cnst2584 = C11574 * be;
    const double C22964 = (C19189 * C22791) * cnst104;
    const double C22963 = C22844 * C18164;
    const double C20258 = ((C22963 - ((C19745 * C17724) * cnst3)) - C22964) -
                          ((C20749 * C22851) * cnst2);
    const double cnst2602 =
        (((C22844 * C11574) - ((C12270 * C17724) * cnst3)) - cnst861) -
        ((C20258 * C22851) * cnst2);
    const double C17976 = ((cnst2602 + C23036) * p) * cnst7;
    const double C17960 =
        (((C17859 - ((cnst2584 + (C12270 * C17828)) * cnst7)) - C17976) * p) *
        cnst7;
    const double C5269 = (C17873 - ((C5287 * C17827) * cnst7)) - C17960;
    const double C4547 = C5269 + (xAB * C5935);
    gy[1] += cnst0 * (C4547 + (yCD * C4539));
    const double C4563 = C5287 + (xAB * C5953);
    gy[3] += cnst0 * (C4547 + (xCD * C4563));
    const double cnst2610 = C11634 * be;
    const double C21818 = ((C22963 - ((C21292 * C17732) * cnst3)) - C22964) -
                          ((C22291 * C22852) * cnst2);
    const double cnst2627 =
        (((C22844 * C11634) - ((C15152 * C17732) * cnst3)) - C22992) -
        ((C21818 * C22852) * cnst2);
    const double C18107 = ((cnst2627 + C23045) * p) * cnst7;
    const double C18092 =
        (((C17989 - ((cnst2610 + (C15152 * C17831)) * cnst7)) - C18107) * p) *
        cnst7;
    const double C8041 = (C18013 - ((C8077 * C17827) * cnst7)) - C18092;
    const double C7444 = C8041 + (xAB * C8860);
    gz[83] += cnst0 * (C7444 + (zCD * C7428));
    const double C7475 = C8077 + (xAB * C8896);
    gz[87] += cnst0 * (C7444 + (xCD * C7475));
    const double cnst2635 = C14664 * be;
    const double C22966 = (C19233 * C22791) * cnst104;
    const double C22965 = C22844 * C18362;
    const double C21923 = ((C22965 - ((C21482 * C17732) * cnst3)) - C22966) -
                          ((C22334 * C22852) * cnst2);
    const double cnst2652 =
        (((C22844 * C14664) - ((C15843 * C17732) * cnst3)) - C22948) -
        ((C21923 * C22852) * cnst2);
    const double C18113 = ((cnst2652 + C23046) * p) * cnst7;
    const double C18103 =
        (((C18030 - ((cnst2635 + (C15843 * C17831)) * cnst7)) - C18113) * p) *
        cnst7;
    const double C8320 = (C18036 - ((C8329 * C17828) * cnst7)) - C18103;
    const double C7743 = C8320 + (yAB * C9112);
    gz[41] += cnst0 * (C7743 + (zCD * C7728));
    const double C7751 = C8329 + (yAB * C9121);
    gz[43] += cnst0 * (C7743 + (yCD * C7751));
    const double C5593 = -(((C12903 * C17827) + C17896) * cnst7);
    const double cnst2659 = C5593 + C3693;
    const double C5022 = cnst2659 + (yAB * C6385);
    const double C17903 = C12903 * cnst1;
    const double cnst2668 = (C19845 - C22900) * cnst105;
    const double C22985 = (C19659 * C22791) * cnst104;
    const double C22984 = C22844 * C19562;
    const double C21173 = ((C22984 - ((C21114 * C17724) * cnst3)) - C22985) -
                          ((C21210 * C22851) * cnst2);
    const double cnst2682 =
        (((C22844 * C20971) - ((C20976 * C17724) * cnst3)) - cnst889) -
        ((C21173 * C22851) * cnst2);
    const double C21035 = cnst2682 + C23042;
    const double cnst2688 =
        (-(((C20605 * C17720) * cnst3) + ((C21035 * C22847) * cnst2))) * C22847;
    const double C19846 = -(((C19845 * C17720) * cnst3) + (C22793 * C22900));
    const double cnst2698 =
        ((cnst2668 - (((C19846 * C17720) * cnst3) + (cnst2688 * cnst2))) *
         C22852) *
        cnst2;
    const double cnst2699 = (C12698 - C22892) * cnst105;
    const double C12475 =
        cnst2699 - (((C12682 * C17720) * cnst3) + ((C19846 * C22847) * cnst2));
    const double C17949 = (-(((C12475 * C17732) * cnst3) + cnst2698)) * p;
    const double cnst2709 =
        (((C17903 - ((C12888 * C17827) * cnst7)) - (C17949 * cnst7)) * p) *
        cnst7;
    const double C5584 = (C17903 - ((C5593 * C17827) * cnst7)) - cnst2709;
    const double cnst2710 = C5584 + C3683;
    gy[36] += cnst0 * ((cnst2710 + (yAB * C6376)) + (xCD * C5022));
    const double C21596 = -(((C21438 * C17724) * cnst3) + (C22797 * C22912));
    const double C16121 =
        -(((C16136 * C17720) * cnst3) + ((C21596 * C22847) * cnst2));
    const double C18045 = C16121 * p;
    const double C8387 = -(((C16005 * C17828) + C18045) * cnst7);
    const double cnst2724 = C8387 + C3489;
    const double C7590 = cnst2724 + (zAB * C8869);
    const double C18039 = C16005 * cnst1;
    const double C23049 = (C21438 - C22912) * cnst105;
    const double cnst2739 =
        ((((zAB * C23032) * cnst3) + ((C22799 * C23033) * cnst2)) * C22866) *
        cnst11;
    const double cnst2748 =
        ((((zAB * C23030) * cnst3) + ((C22799 * C23031) * cnst2)) * C22866) *
        cnst11;
    const double C22729 =
        ((C22984 - (((-cnst2748) * C17732) * cnst3)) - C22985) -
        (((-cnst2739) * C22852) * cnst2);
    const double cnst2760 =
        (((C22844 * C22540) - ((C22546 * C17732) * cnst3)) - cnst1509) -
        ((C22729 * C22852) * cnst2);
    const double C22605 = cnst2760 + C23051;
    const double cnst2766 =
        (-(((C22206 * C17724) * cnst3) + ((C22605 * C22851) * cnst2))) * C22851;
    const double cnst2772 =
        ((C23049 - (((C21596 * C17724) * cnst3) + (cnst2766 * cnst2))) *
         C22847) *
        cnst2;
    const double C23044 = (C16021 - C22906) * cnst105;
    const double C15975 =
        C23044 - (((C16136 * C17724) * cnst3) + ((C21596 * C22851) * cnst2));
    const double C16151 =
        (C18039 - ((C16121 * C17828) * cnst7)) -
        (((-(((C15975 * C17720) * cnst3) + cnst2772)) * p) * cnst7);
    const double C18047 = C16151 * p;
    const double C8397 =
        (C18039 - ((C8387 * C17828) * cnst7)) - (C18047 * cnst7);
    const double cnst2782 = C8397 + C3499;
    gz[103] += cnst0 * ((cnst2782 + (zAB * C8878)) + (yCD * C7590));
    const double C8446 = -(((C16136 * C17827) + C18045) * cnst7);
    const double cnst2787 = C8446 + C3693;
    const double C7773 = cnst2787 + (zAB * C9067);
    const double C18052 = C16136 * cnst1;
    const double cnst2801 =
        (-(((C22206 * C17720) * cnst3) + ((C22605 * C22847) * cnst2))) * C22847;
    const double C21439 = -(((C21438 * C17720) * cnst3) + (C22793 * C22912));
    const double cnst2811 =
        ((C23049 - (((C21439 * C17720) * cnst3) + (cnst2801 * cnst2))) *
         C22851) *
        cnst2;
    const double C15446 =
        C23044 - (((C16005 * C17720) * cnst3) + ((C21439 * C22847) * cnst2));
    const double C18080 = (-(((C15446 * C17724) * cnst3) + cnst2811)) * p;
    const double cnst2821 =
        (((C18052 - ((C16121 * C17827) * cnst7)) - (C18080 * cnst7)) * p) *
        cnst7;
    const double C8437 = (C18052 - ((C8446 * C17827) * cnst7)) - cnst2821;
    const double cnst2822 = C8437 + C3683;
    gz[45] += cnst0 * ((cnst2822 + (zAB * C9058)) + (xCD * C7773));
    const double cnst2824 = C5483 + C3276;
    const double C4655 = cnst2824 + (yAB * C5980);
    const double C17887 = C12682 * cnst1;
    const double C22978 = (C19511 * C22791) * cnst104;
    const double C22977 = C22844 * C19088;
    const double C20881 = ((C22977 - ((C20663 * C17724) * cnst3)) - C22978) -
                          ((C21064 * C22851) * cnst2);
    const double cnst2846 =
        (((C22844 * C18522) - ((C20050 * C17724) * cnst3)) - cnst1069) -
        ((C20881 * C22851) * cnst2);
    const double C14565 = -(((C13181 * C17720) * cnst3) +
                            (((cnst2846 + C23040) * C22847) * cnst2));
    const double C17898 =
        ((C17887 - ((C12888 * C17831) * cnst7)) - ((C14565 * p) * cnst7)) * p;
    const double C5493 =
        (C17887 - ((C5483 * C17831) * cnst7)) - (C17898 * cnst7);
    const double cnst2852 = C5493 + C3286;
    gy[17] += cnst0 * ((cnst2852 + (yAB * C5989)) + (zCD * C4655));
    const double C3014 = -(((C3025 * C17828) + (C17886 - C23844)) * cnst7);
    const double C2187 = C3014 + (zAB * C3512);
    gx[104] += cnst0 * (C2187 + (zCD * C2172));
    gx[106] += cnst0 * (C2187 + (yCD * C2195));
    const double C5782 = -(((C5818 * C17827) + (C17775 - C23842)) * cnst7);
    const double C5107 = C5782 + (zAB * C6403);
    gy[47] += cnst0 * (C5107 + (zCD * C5091));
    gy[51] += cnst0 * (C5107 + (xCD * C5138));
    const double C23873 = C18180 * cnst1;
    const double C23840 = C10432 * cnst1;
    const double C23290 = (C23873 - (C17831 * cnst1300)) - (C22795 * C23840);
    const double C23855 = C23290 * cnst1;
    const double C23824 = C9345 * cnst1;
    const double C23884 = (C11897 * p) * cnst7;
    const double C9755 = (C23824 - ((C9723 * C17831) * cnst7)) - C23884;
    const double C23881 = (C9755 * p) * cnst7;
    const double C3479 = (C23855 - ((C3519 * C17827) * cnst7)) - C23881;
    const double cnst2876 = C6097 + C3479;
    const double C4831 = cnst2876 + (yAB * C6178);
    const double C877 = C4831 + (zCD * C4815);
    gy[92] += cnst0 * C877;
    gx[38] += cnst0 * C877;
    gz[11] += cnst0 * C877;
    const double C905 = C4831 + (xCD * C4862);
    gy[96] += cnst0 * C905;
    gx[42] += cnst0 * C905;
    gz[15] += cnst0 * C905;
    const double C23834 = C9890 * cnst1;
    const double C23885 = (C14793 * p) * cnst7;
    const double C10296 = (C23834 - ((C10265 * C17831) * cnst7)) - C23885;
    const double C23882 = (C10296 * p) * cnst7;
    const double C3743 = (C23855 - ((C3753 * C17828) * cnst7)) - C23882;
    const double C5386 = C3743 + C3424;
    const double C4785 = C5386 + (xAB * C3746);
    const double C835 = C4785 + (zCD * C2241);
    gy[86] += cnst0 * C835;
    gx[32] += cnst0 * C835;
    gz[5] += cnst0 * C835;
    const double C849 = C4785 + (yCD * C2264);
    gy[88] += cnst0 * C849;
    gx[34] += cnst0 * C849;
    gz[7] += cnst0 * C849;
    const double cnst2888 = C2587 + C3276;
    const double C1850 = cnst2888 + (xAB * C3279);
    const double C17738 = C9441 * cnst1;
    const double C19269 = ((C22977 - ((C19092 * C17720) * cnst3)) - C22978) -
                          ((C19515 * C22847) * cnst2);
    const double cnst2910 =
        (((C22844 * C18316) - ((C18320 * C17720) * cnst3)) - cnst279) -
        ((C19269 * C22847) * cnst2);
    const double C11622 = -(((C9816 * C17724) * cnst3) +
                            (((cnst2910 + C23023) * C22851) * cnst2));
    const double C17747 =
        ((C17738 - ((C9680 * C17831) * cnst7)) - ((C11622 * p) * cnst7)) * p;
    const double C2596 =
        (C17738 - ((C2587 * C17831) * cnst7)) - (C17747 * cnst7);
    const double cnst2916 = C2596 + C3286;
    gx[8] += cnst0 * ((cnst2916 + (xAB * C3289)) + (zCD * C1850));
    const double C23192 = (C23873 - (C17828 * cnst1949)) - (C22795 * C23834);
    const double C23883 = (C11692 * p) * cnst7;
    const double C9602 = (C23824 - ((C9586 * C17828) * cnst7)) - C23883;
    const double C23879 = (C9602 * p) * cnst7;
    const double C3226 =
        ((C23192 * cnst1) - ((C3246 * C17827) * cnst7)) - C23879;
    const double C5685 = C3226 + C8770;
    const double C4892 = C5685 + (zAB * C8617);
    const double C933 = C4892 + (yCD * C7359);
    gy[100] += cnst0 * C933;
    gx[46] += cnst0 * C933;
    gz[19] += cnst0 * C933;
    const double C947 = C4892 + (xCD * C7383);
    gy[102] += cnst0 * C947;
    gx[48] += cnst0 * C947;
    gz[21] += cnst0 * C947;
    const double C17762 =
        (-(((C9966 * C17831) + (C18078 - C23867)) * cnst7)) * p;
    const double C2753 =
        (C17741 - ((C2764 * C17828) * cnst7)) - (C17762 * cnst7);
    const double C1911 = C2753 + (yAB * C3269);
    gx[14] += cnst0 * (C1911 + (zCD * C1896));
    gx[16] += cnst0 * (C1911 + (yCD * C1919));
    const double cnst2943 = ((C9890 * C17827) + C23835) * cnst7;
    const double C2695 = -cnst2943;
    const double cnst2946 = ((C10432 * C17827) + C23841) * cnst7;
    const double C2956 = -cnst2946;
    const double cnst2947 = C5764 + C2956;
    const double C7704 = (yAB * C9067) - (C2695 - cnst2947);
    const double C8284 = -(((C8302 * C17827) + (cnst788 - C23836)) * cnst7);
    const double C7712 = C8284 + (yAB * C9076);
    gz[37] += cnst0 * (C7712 + (yCD * C7704));
    gz[39] += cnst0 * (C7712 + (xCD * C7728));
    const double cnst2956 = C2641 + C3489;
    const double C2034 = cnst2956 + (xAB * C3492);
    const double C17748 = C9529 * cnst1;
    const double C22976 = (C19496 * C22791) * cnst104;
    const double C22975 = C22844 * C19029;
    const double C19253 = ((C22975 - ((C19033 * C17720) * cnst3)) - C22976) -
                          ((C19484 * C22847) * cnst2);
    const double cnst2978 =
        (((C22844 * C18268) - ((C18272 * C17720) * cnst3)) - cnst619) -
        ((C19253 * C22847) * cnst2);
    const double C11607 = -(((C9635 * C17732) * cnst3) +
                            (((cnst2978 + cnst801) * C22852) * cnst2));
    const double C17816 = C11607 * p;
    const double C17838 =
        (((C17748 - ((C9680 * C17828) * cnst7)) - (C17816 * cnst7)) * p) *
        cnst7;
    const double C2650 = (C17748 - ((C2641 * C17828) * cnst7)) - C17838;
    const double cnst2984 = C2650 + C3499;
    gx[85] += cnst0 * ((cnst2984 + (xAB * C3502)) + (yCD * C2034));
    const double C17865 =
        (-(((C12270 * C17831) + (C18075 - C23859)) * cnst7)) * p;
    const double C5278 =
        (C17874 - ((C5314 * C17827) * cnst7)) - (C17865 * cnst7);
    const double C4555 = C5278 + (xAB * C5944);
    gy[2] += cnst0 * (C4555 + (zCD * C4539));
    const double C4586 = C5314 + (xAB * C5980);
    gy[6] += cnst0 * (C4555 + (xCD * C4586));
    const double C8032 =
        (cnst1816 - ((C8050 * C17827) * cnst7)) -
        (((-(((C15152 * C17828) + (C17947 - C23858)) * cnst7)) * p) * cnst7);
    const double C7436 = C8032 + (xAB * C8851);
    gz[82] += cnst0 * (C7436 + (yCD * C7428));
    const double C7452 = C8050 + (xAB * C8869);
    gz[84] += cnst0 * (C7436 + (xCD * C7452));
    const double cnst3009 = C12682 * cnst7;
    const double C5423 =
        (C17888 - (C17827 * cnst3009)) - ((C12475 * p) * cnst7);
    const double C4608 = (C5423 + C3216) + (yAB * C5926);
    const double C5424 = -(((C12698 * C17827) + (C12682 * p)) * cnst7);
    const double C5413 =
        (((C5424 * cnst1) - ((C5423 * C17827) * cnst7)) + C17887) -
        ((((cnst3009 - ((C12475 * C17827) * cnst7)) - C17976) * p) * cnst7);
    const double cnst3028 = C5413 + C3206;
    gy[9] += cnst0 * ((cnst3028 + (yAB * C5917)) + (xCD * C4608));
    const double cnst3030 = C16005 * cnst7;
    const double C8357 =
        (C18040 - (C17827 * cnst3030)) - ((C15446 * p) * cnst7);
    const double C7566 = (C8357 + C3459) + (zAB * C8842);
    const double C8358 = -(((C16021 * C17827) + (C16005 * p)) * cnst7);
    const double C8347 =
        (((C8358 * cnst1) - ((C8357 * C17827) * cnst7)) + C18039) -
        ((((cnst3030 - ((C15446 * C17827) * cnst7)) - C18107) * p) * cnst7);
    const double cnst3049 = C8347 + C3449;
    gz[99] += cnst0 * ((cnst3049 + (zAB * C8833)) + (xCD * C7566));
    const double cnst3051 = C16136 * cnst7;
    const double C8473 =
        (C18040 - (C17828 * cnst3051)) - ((C15975 * p) * cnst7);
    const double C7797 = (C8473 + C3723) + (zAB * C9094);
    const double C8388 = -(((C16021 * C17828) + (C16136 * p)) * cnst7);
    const double C18042 = C8388 * cnst1;
    const double C8482 =
        ((C18042 - ((C8473 * C17828) * cnst7)) + C18052) -
        ((((cnst3051 - ((C15975 * C17828) * cnst7)) - C18113) * p) * cnst7);
    const double cnst3069 = C8482 + C3733;
    gz[49] += cnst0 * ((cnst3069 + (zAB * C9103)) + (yCD * C7797));
    const double cnst3070 = 0.5 * cnst0;
    const double C4263 = C5593 + (zAB * C5424);
    const double C5414 =
        (C17888 - ((C5424 * C17827) * cnst7)) - ((C5423 * p) * cnst7);
    const double C359 = (C5584 + (zAB * C5414)) + (xCD * C4263);
    const double C4056 = C7942 + (zAB * C5172);
    const double cnst3086 = C2533 + C3216;
    const double C5171 = C3216 + cnst3086;
    const double C5162 = ((cnst2453 - ((C5172 * C17827) * cnst7)) + C17860) -
                         ((C5171 * p) * cnst7);
    const double C170 = (C7933 + (zAB * C5162)) + (xCD * C4056);
    gy[126] += (cnst3070 * C170) - (cnst3070 * C359);
    const double C5484 = -(((C12698 * C17831) + (C12903 * p)) * cnst7);
    const double C17891 = C5484 * cnst1;
    const double C5443 =
        (C17891 - ((C5483 * C17827) * cnst7)) -
        (((-(((C12475 * C17831) + C17949) * cnst7)) * p) * cnst7);
    const double C4624 = (C5443 + C3236) + (yAB * C5944);
    gy[11] += cnst0 * (C4624 + (zCD * C4608));
    gy[15] += cnst0 * (C4624 + (xCD * C4655));
    const double C2471 = -(((C9317 * C17828) + (C9441 * p)) * cnst7);
    const double C1344 = C2641 + (zAB * C2471);
    const double C2482 = (C17723 - ((C2471 * C17828) * cnst7)) - C17830;
    const double C196 = (C2650 + (zAB * C2482)) + (yCD * C1344);
    const double C1551 = C8135 + (zAB * C2732);
    const double cnst3116 = C10012 * cnst7;
    const double cnst3121 = C5453 + C3246;
    const double C2821 = C3246 + cnst3121;
    const double C2743 = ((cnst3116 - ((C2732 * C17828) * cnst7)) + C17755) -
                         ((C2821 * p) * cnst7);
    const double C385 = (C8145 + (zAB * C2743)) + (yCD * C1551);
    gx[130] += (cnst3070 * C196) - (cnst3070 * C385);
    const double C3703 = -cnst2241;
    const double C8455 = -(((C8473 * C17827) + C18047) * cnst7);
    const double cnst3131 = C8455 + C3703;
    const double C7781 = cnst3131 + (zAB * C9076);
    gz[46] += cnst0 * (C7781 + (yCD * C7773));
    gz[48] += cnst0 * (C7781 + (xCD * C7797));
    const double C8367 =
        (C18042 - ((C8387 * C17827) * cnst7)) -
        (((-(((C15446 * C17828) + C18080) * cnst7)) * p) * cnst7);
    const double C7574 = (C8367 + C3469) + (zAB * C8851);
    gz[100] += cnst0 * (C7574 + (yCD * C7566));
    gz[102] += cnst0 * (C7574 + (xCD * C7590));
    const double C2772 = (C23834 - ((C2761 * C17831) * cnst7)) - C23882;
    const double C10836 =
        ((3 * C23840) - ((C10805 * C17831) * cnst7)) - ((C17655 * p) * cnst7);
    const double C3033 =
        (((C23290 * cnst7) - ((C3022 * C17831) * cnst7)) + C23840) -
        ((C10836 * p) * cnst7);
    const double cnst3163 = C5827 + C3033;
    gz[44] += cnst0 * (((cnst3163 - C2772) + (yAB * C9130)) + (zCD * C7751));
    const double cnst3165 = C12255 * cnst7;
    const double C5231 = C3276 + cnst2888;
    const double C5192 =
        (cnst3165 - ((C5232 * C17827) * cnst7)) - ((C5231 * p) * cnst7);
    const double C4072 = C5359 + (zAB * C5192);
    const double C184 = C4072 + (zCD * C4056);
    const double C5444 = -(((C5484 * C17827) + C17892) * cnst7);
    const double C5611 = -(((C5647 * C17827) + C17898) * cnst7);
    const double C4279 = C5611 + (zAB * C5444);
    const double C373 = C4279 + (zCD * C4263);
    gy[128] += (cnst3070 * C184) - (cnst3070 * C373);
    const double C4103 = cnst287 + (zAB * C5232);
    const double C212 = C4072 + (xCD * C4103);
    const double C4310 = C5647 + (zAB * C5484);
    const double C401 = C4279 + (xCD * C4310);
    gy[132] += (cnst3070 * C212) - (cnst3070 * C401);
    const double C3713 = -cnst2345;
    const double cnst3190 = C5611 + C3713;
    const double C5038 = cnst3190 + (yAB * C6403);
    gy[38] += cnst0 * (C5038 + (zCD * C5022));
    const double cnst3192 = C5647 + C3753;
    const double C5069 = cnst3192 + (yAB * C6439);
    gy[42] += cnst0 * (C5038 + (xCD * C5069));
    const double C8166 = C23290 + C6439;
    const double C6992 = (zAB * C8166) + cnst1436;
    const double cnst3196 = C2761 * be;
    const double C8176 =
        (C18018 - ((cnst3196 + (C8166 * C17831)) * cnst7)) - C18102;
    const double C417 = ((zAB * C8176) + cnst3163) + (zCD * C6992);
    const double C7914 = C23290 + C3522;
    const double C6785 = (zAB * C7914) + cnst1306;
    const double C2500 = -cnst1299;
    const double cnst3205 = C2500 * be;
    const double C7924 =
        (C17990 - ((cnst3205 + (C7914 * C17831)) * cnst7)) - C18093;
    const double cnst3211 = C3036 + C3033;
    const double C228 = ((zAB * C7924) + cnst3211) + (zCD * C6785);
    gz[134] += (cnst3070 * C228) - (cnst3070 * C417);
    const double C2511 = (C23824 - ((C2500 * C17831) * cnst7)) - C23881;
    gz[89] += cnst0 * (((cnst3211 - C2511) + (xAB * C8905)) + (zCD * C7475));
    const double C2684 =
        (C23834 - ((C2695 * C17827) * cnst7)) -
        ((((C23834 - ((C9875 * C17827) * cnst7)) - C23883) * p) * cnst7);
    const double C2945 =
        (C23840 - ((C2956 * C17827) * cnst7)) -
        ((((C23840 - ((C10417 * C17827) * cnst7)) - C23884) * p) * cnst7);
    const double cnst3236 = C5755 + C2945;
    gz[36] += cnst0 * (((cnst3236 - C2684) + (yAB * C9058)) + (xCD * C7704));
    const double cnst3239 = C2775 + C2772;
    gy[8] += cnst0 * (((cnst3239 - C2511) + (xAB * C5989)) + (zCD * C4586));
    const double C2467 = -cnst1821;
    const double C2478 = (C23824 - ((C2467 * C17828) * cnst7)) - C23879;
    const double C3000 =
        (C23840 - ((C2989 * C17828) * cnst7)) -
        ((((C23840 - ((C10671 * C17828) * cnst7)) - C23885) * p) * cnst7);
    const double cnst3253 = C3003 + C3000;
    gz[85] += cnst0 * (((cnst3253 - C2478) + (xAB * C8878)) + (yCD * C7452));
    const double C2848 = C3276 + cnst2824;
    const double C2754 =
        (cnst3165 - ((C2765 * C17828) * cnst7)) - ((C2848 * p) * cnst7);
    const double C1566 = C2920 + (zAB * C2754);
    const double C392 = C1566 + (zCD * C1551);
    const double C2504 = -(((C9317 * C17831) + (C9529 * p)) * cnst7);
    const double C2493 = -(((C2504 * C17828) + C17731) * cnst7);
    const double C2659 = -(((C2668 * C17828) + C17747) * cnst7);
    const double C1359 = C2659 + (zAB * C2493);
    const double C203 = C1359 + (zCD * C1344);
    gx[131] += (cnst3070 * C203) - (cnst3070 * C392);
    const double C1574 = cnst487 + (zAB * C2765);
    const double C406 = C1566 + (yCD * C1574);
    const double C1367 = C2668 + (zAB * C2504);
    const double C217 = C1359 + (yCD * C1367);
    gx[133] += (cnst3070 * C217) - (cnst3070 * C406);
    const double C3509 = -cnst2038;
    const double cnst3282 = C2659 + C3509;
    const double C2049 = cnst3282 + (xAB * C3512);
    gx[86] += cnst0 * (C2049 + (zCD * C2034));
    const double cnst3284 = C2668 + C3519;
    const double C2057 = cnst3284 + (xAB * C3522);
    gx[88] += cnst0 * (C2049 + (yCD * C2057));
    const double C6762 = cnst1825 + (zAB * C7884);
    const double C7894 = (C17990 - ((C7884 * C17828) * cnst7)) - C18091;
    const double C200 = (cnst3253 + (zAB * C7894)) + (yCD * C6762);
    const double cnst3294 = C8302 + C2728;
    const double C6969 = cnst3294 + (zAB * C8136);
    const double cnst3301 = C5620 + C3723;
    const double C8221 = C3723 + cnst3301;
    const double C8146 =
        (((C15637 * cnst7) - ((C8136 * C17828) * cnst7)) + C18018) -
        ((C8221 * p) * cnst7);
    const double C10144 =
        ((3 * C23834) - ((C10129 * C17828) * cnst7)) - ((C14590 * p) * cnst7);
    const double C2739 =
        (((C23192 * cnst7) - ((C2728 * C17828) * cnst7)) + C23834) -
        ((C10144 * p) * cnst7);
    const double cnst3318 = C8311 + C2739;
    const double C389 = (cnst3318 + (zAB * C8146)) + (yCD * C6969);
    gz[130] += (cnst3070 * C200) - (cnst3070 * C389);
    const double C5791 = cnst1824 + cnst3294;
    const double C5115 = C5791 + (zAB * C6412);
    gy[49] += cnst0 * (((cnst3318 - C3000) + (zAB * C6421)) + (yCD * C5115));
    const double cnst3325 = C2742 + C2739;
    gy[4] += cnst0 * (((cnst3325 - C2478) + (xAB * C5962)) + (yCD * C4563));
    const double cnst3327 = C2560 + C3246;
    const double C1827 = cnst3327 + (xAB * C3249);
    const double C17744 = C2504 * cnst1;
    const double C2578 =
        (C17744 - ((C2587 * C17828) * cnst7)) -
        (((-(((C9635 * C17831) + C17816) * cnst7)) * p) * cnst7);
    const double C1842 = (C2578 + C3266) + (xAB * C3269);
    gx[5] += cnst0 * (C1842 + (zCD * C1827));
    gx[7] += cnst0 * (C1842 + (yCD * C1850));
    const double cnst3339 = C11455 * cnst7;
    const double C2434 =
        (cnst3339 - ((C9345 * C17827) * cnst7)) - ((C9329 * p) * cnst7);
    const double cnst3345 = C5260 + C2434;
    const double C2698 = cnst2943 + cnst3345;
    const double C1872 = C2698 + (yAB * C3219);
    const double C23077 = (C23873 - (C17827 * cnst3339)) - (C22795 * C23824);
    const double C9295 =
        ((3 * C23824) - ((C9329 * C17827) * cnst7)) - ((C11440 * p) * cnst7);
    const double C2423 =
        (((C23077 * cnst7) - ((C2434 * C17827) * cnst7)) + C23824) -
        ((C9295 * p) * cnst7);
    const double cnst3364 = C5251 + C2423;
    gx[9] += cnst0 * (((cnst3364 - C2684) + (yAB * C3209)) + (xCD * C1872));
    const double C6945 = cnst2947 + (zAB * C8106);
    const double C8096 =
        (C18018 - ((C8106 * C17827) * cnst7)) - ((cnst736 * p) * cnst7);
    const double C361 = (cnst3236 + (zAB * C8096)) + (xCD * C6945);
    const double cnst3375 = C8023 + C2434;
    const double C6738 = cnst3375 + (zAB * C7854);
    const double cnst3381 = C2614 + C3459;
    const double C7853 = C3459 + cnst3381;
    const double C7844 = ((cnst2503 - ((C7854 * C17827) * cnst7)) + C17990) -
                         ((C7853 * p) * cnst7);
    const double cnst3385 = C8014 + C2423;
    const double C172 = (cnst3385 + (zAB * C7844)) + (xCD * C6738);
    gz[126] += (cnst3070 * C172) - (cnst3070 * C361);
    const double C2959 = cnst2946 + cnst3375;
    const double C2148 = C2959 + (zAB * C3462);
    gx[99] += cnst0 * (((cnst3385 - C2945) + (zAB * C3452)) + (xCD * C2148));
    const double cnst3394 = ((C2728 * C17827) + C23836) * cnst7;
    const double C9361 = -(((C9329 * C17828) + C23858) * cnst7);
    const double C2445 =
        ((C23094 * cnst7) - ((C2467 * C17827) * cnst7)) - ((C9361 * p) * cnst7);
    const double cnst3404 = C5269 + C2445;
    const double C1880 = (cnst3394 + cnst3404) + (yAB * C3229);
    gx[10] += cnst0 * (C1880 + (yCD * C1872));
    gx[12] += cnst0 * (C1880 + (xCD * C1896));
    const double cnst3410 = ((C3022 * C17827) + C23842) * cnst7;
    const double C9392 = -(((C9329 * C17831) + C23859) * cnst7);
    const double C2456 =
        ((C23103 * cnst7) - ((C2500 * C17827) * cnst7)) - ((C9392 * p) * cnst7);
    const double cnst3420 = C8041 + C2456;
    const double C2164 = (cnst3410 + cnst3420) + (zAB * C3482);
    gx[101] += cnst0 * (C2164 + (zCD * C2148));
    gx[105] += cnst0 * (C2164 + (xCD * C2195));
    const double cnst3426 = ((C3022 * C17828) + C23844) * cnst7;
    const double C10159 = -(((C10129 * C17831) + C23867) * cnst7);
    const double C2750 = ((C23201 * cnst7) - ((C2761 * C17828) * cnst7)) -
                         ((C10159 * p) * cnst7);
    const double cnst3436 = C8320 + C2750;
    const double C5130 = (cnst3426 + cnst3436) + (zAB * C6430);
    gy[50] += cnst0 * (C5130 + (zCD * C5115));
    gy[52] += cnst0 * (C5130 + (yCD * C5138));
    const double C2699 = C23077 + C5926;
    const double C1527 = (zAB * C2699) + cnst736;
    const double C2721 = -(((cnst3196 + (C2765 * C17827)) + C17759) * cnst7);
    const double C1543 = (zAB * C2721) + cnst2876;
    const double C371 = C1543 + (zCD * C1527);
    const double C17722 = C9300 * cnst1;
    const double C2438 =
        ((C9349 * cnst7) - (((C9345 * be) + (C9317 * C17827)) * cnst7)) -
        (C22795 * C17722);
    const double C1320 = C2614 + (zAB * C2438);
    const double C2503 = -(((C9300 * C17831) + C17734) * cnst7);
    const double C2460 =
        ((C9411 * cnst7) - ((cnst3205 + (C2504 * C17827)) * cnst7)) -
        ((C2503 * p) * cnst7);
    const double C23017 = (C9300 - C22863) * cnst105;
    const double C19610 = ((C22984 - ((C19566 * C17720) * cnst3)) - C22985) -
                          ((C19663 * C22847) * cnst2);
    const double cnst3489 =
        (((C22844 * C19391) - ((C19395 * C17720) * cnst3)) - cnst360) -
        ((C19610 * C22847) * cnst2);
    const double cnst3498 = ((C22844 * C18999) - ((C19003 * C17720) * cnst3)) -
                            ((C19465 * C22791) * cnst104);
    const double C19193 =
        (cnst3498 - (((cnst3489 + C23029) * C22847) * cnst2)) +
        ((C18964 - cnst2267) * cnst3);
    const double C18708 =
        -(((C18168 * C17732) * cnst3) + ((C19193 * C22852) * cnst2));
    const double C17814 =
        (C23017 - (((C9514 * C17732) * cnst3) + ((C18708 * C22852) * cnst2))) *
        p;
    const double C17832 =
        (((C17722 - ((C9514 * C17831) * cnst7)) - (C17814 * cnst7)) * p) *
        cnst7;
    const double C2632 =
        (C17750 - (((C9755 * be) + (C2668 * C17827)) * cnst7)) - C17832;
    const double C1336 = C2632 + (zAB * C2460);
    const double C182 = C1336 + (zCD * C1320);
    gx[128] += (cnst3070 * C182) - (cnst3070 * C371);
    const double C399 = C1543 + (xCD * C1574);
    const double C210 = C1336 + (xCD * C1367);
    gx[132] += (cnst3070 * C210) - (cnst3070 * C399);
    const double C2010 = cnst3381 + (xAB * C3462);
    const double cnst3518 = C2632 + C3479;
    const double C2026 = cnst3518 + (xAB * C3482);
    gx[83] += cnst0 * (C2026 + (zCD * C2010));
    gx[87] += cnst0 * (C2026 + (xCD * C2057));
    const double cnst3521 = C10129 * be;
    const double C1458 =
        (yAB * C2699) - (((cnst3521 + (C9982 * C17827)) + C17760) * cnst7);
    const double cnst3527 = C2728 * be;
    const double C2710 = -(((cnst3527 + (C2732 * C17827)) + C17757) * cnst7);
    const double cnst3533 = C10144 * be;
    const double C1466 =
        (yAB * C2710) - (((cnst3533 + (C2821 * C17827)) + C17761) * cnst7);
    const double C301 = C1466 + (yCD * C1458);
    const double C1251 = C2533 + (yAB * C2438);
    const double cnst3542 = C2467 * be;
    const double C2470 = -(((C9300 * C17828) + C17726) * cnst7);
    const double C2449 =
        ((C9380 * cnst7) - ((cnst3542 + (C2471 * C17827)) * cnst7)) -
        ((C2470 * p) * cnst7);
    const double cnst3566 =
        (-(((C18168 * C17724) * cnst3) + ((C19193 * C22851) * cnst2))) * C22851;
    const double C17846 =
        ((C23017 - (((C9426 * C17724) * cnst3) + (cnst3566 * cnst2))) * p) *
        cnst7;
    const double C17829 =
        (((C17722 - ((C9426 * C17828) * cnst7)) - C17846) * p) * cnst7;
    const double C2542 =
        (C17740 - (((C9602 * be) + (C2560 * C17827)) * cnst7)) - C17829;
    const double C1259 = C2542 + (yAB * C2449);
    const double C112 = C1259 + (yCD * C1251);
    gx[118] += (cnst3070 * C112) - (cnst3070 * C301);
    const double C1482 = C2821 + (yAB * C2732);
    const double C315 = C1466 + (xCD * C1482);
    const double C1275 = C2560 + (yAB * C2471);
    const double C126 = C1259 + (xCD * C1275);
    gx[120] += (cnst3070 * C126) - (cnst3070 * C315);
    const double C1803 = cnst3086 + (xAB * C3219);
    const double cnst3581 = C2542 + C3226;
    const double C1811 = cnst3581 + (xAB * C3229);
    gx[1] += cnst0 * (C1811 + (yCD * C1803));
    gx[3] += cnst0 * (C1811 + (xCD * C1827));
    const double C6669 = C7942 + (yAB * C7854);
    const double C109 = (C7933 + (yAB * C7844)) + (xCD * C6669);
    const double C6876 = (yAB * C8106) - (cnst2178 - cnst2659);
    const double C298 = ((C3683 + cnst2710) + (yAB * C8096)) + (xCD * C6876);
    gz[117] += (cnst3070 * C109) - (cnst3070 * C298);
    const double C5202 = C23192 + C3249;
    const double C4080 = (zAB * C5202) + cnst627;
    const double C5222 = -(((cnst3205 + (C5232 * C17828)) + C17866) * cnst7);
    const double C4095 = C5386 + (zAB * C5222);
    const double C205 = C4095 + (zCD * C4080);
    const double C17900 = C12813 * cnst1;
    const double C5454 =
        ((C12812 * cnst7) - (((C9890 * be) + (C12698 * C17828)) * cnst7)) -
        (C22795 * C17900);
    const double C4287 = C5620 + (zAB * C5454);
    const double C5566 = -(((C12813 * C17831) + C17901) * cnst7);
    const double C5474 =
        ((C12873 * cnst7) - ((cnst3196 + (C5484 * C17828)) * cnst7)) -
        ((C5566 * p) * cnst7);
    const double C23037 = (C12813 - C22896) * cnst105;
    const double cnst3636 = ((C22975 - ((C20605 * C17724) * cnst3)) - C22976) -
                            ((C21035 * C22851) * cnst2);
    const double C20792 = cnst3636 + ((C20590 - cnst2012) * cnst3);
    const double C20379 =
        -(((C19936 * C17732) * cnst3) + ((C20792 * C22852) * cnst2));
    const double C17956 =
        (C23037 - (((C13049 * C17732) * cnst3) + ((C20379 * C22852) * cnst2))) *
        p;
    const double C17973 =
        (((C17900 - ((C13049 * C17831) * cnst7)) - (C17956 * cnst7)) * p) *
        cnst7;
    const double C5638 =
        (C17906 - (((C10296 * be) + (C5647 * C17828)) * cnst7)) - C17973;
    const double C4302 = C5638 + (zAB * C5474);
    const double C394 = C4302 + (zCD * C4287);
    gy[131] += (cnst3070 * C205) - (cnst3070 * C394);
    const double C219 = C4095 + (yCD * C4103);
    const double C408 = C4302 + (yCD * C4310);
    gy[133] += (cnst3070 * C219) - (cnst3070 * C408);
    const double C5046 = cnst3301 + (yAB * C6412);
    const double cnst3655 = C5638 + C3743;
    const double C5061 = cnst3655 + (yAB * C6430);
    gy[41] += cnst0 * (C5061 + (zCD * C5046));
    gy[43] += cnst0 * (C5061 + (yCD * C5069));
    const double cnst3659 = C5454 * cnst1;
    const double cnst3673 =
        (-(((C19936 * C17720) * cnst3) + ((C20792 * C22847) * cnst2))) * C22847;
    const double C17978 =
        ((C23037 - (((C12797 * C17720) * cnst3) + (cnst3673 * cnst2))) * p) *
        cnst7;
    const double C17876 =
        ((cnst1874 - (((C11692 * be) + (C12475 * C17828)) * cnst7)) - C17978) *
        p;
    const double C5433 =
        (cnst3659 - ((C5453 * C17827) * cnst7)) - (C17876 * cnst7);
    const double C4616 = (C5433 + C3226) + (yAB * C5935);
    gy[10] += cnst0 * (C4616 + (yCD * C4608));
    const double C4632 = cnst3121 + (yAB * C5953);
    gy[12] += cnst0 * (C4616 + (xCD * C4632));
    const double C18055 = C16225 * cnst1;
    const double C8418 =
        ((C16224 * cnst7) - (((C10432 * be) + (C16021 * C17831)) * cnst7)) -
        (C22795 * C18055);
    const double C18043 = C8418 * cnst1;
    const double C23047 = (C16225 - C22909) * cnst105;
    const double cnst3706 = ((C22977 - ((C22206 * C17732) * cnst3)) - C22978) -
                            ((C22605 * C22852) * cnst2);
    const double C22379 = cnst3706 + ((C22191 - cnst1516) * cnst3);
    const double C21995 =
        -(((C21667 * C17724) * cnst3) + ((C22379 * C22851) * cnst2));
    const double C18088 =
        (C23047 - (((C16370 * C17724) * cnst3) + ((C21995 * C22851) * cnst2))) *
        p;
    const double C18114 = C18088 * cnst7;
    const double C18038 =
        ((cnst1427 - (((C14793 * be) + (C15975 * C17831)) * cnst7)) - C18114) *
        p;
    const double C8491 =
        (C18043 - ((C8500 * C17828) * cnst7)) - (C18038 * cnst7);
    const double C7812 = (C8491 + C3743) + (zAB * C9112);
    gz[50] += cnst0 * (C7812 + (zCD * C7797));
    const double cnst3719 = C8500 + C3753;
    const double C7820 = cnst3719 + (zAB * C9121);
    gz[52] += cnst0 * (C7812 + (yCD * C7820));
    const double cnst3736 =
        (-(((C21667 * C17720) * cnst3) + ((C22379 * C22847) * cnst2))) * C22847;
    const double C18111 =
        ((C23047 - (((C16209 * C17720) * cnst3) + (cnst3736 * cnst2))) * p) *
        cnst7;
    const double C18016 =
        ((cnst1242 - (((C11897 * be) + (C15446 * C17831)) * cnst7)) - C18111) *
        p;
    const double C8377 =
        (C18043 - ((C8417 * C17827) * cnst7)) - (C18016 * cnst7);
    const double C7582 = (C8377 + C3479) + (zAB * C8860);
    gz[101] += cnst0 * (C7582 + (zCD * C7566));
    const double cnst3743 = C8417 + C3519;
    const double C7613 = cnst3743 + (zAB * C8896);
    gz[105] += cnst0 * (C7582 + (xCD * C7613));
    const double C5242 = (C17860 - ((C5232 * C17831) * cnst7)) - C17963;
    const double C226 = (cnst424 + (zAB * C5242)) + (zCD * C4103);
    const double C5494 = (C17888 - ((C5484 * C17831) * cnst7)) - C17972;
    const double C22970 = (C19281 * C22791) * cnst104;
    const double C22969 = C22844 * C18551;
    const double C20451 = ((C22969 - ((C20121 * C17724) * cnst3)) - C22970) -
                          ((C20837 * C22851) * cnst2);
    const double cnst3775 =
        (((C22844 * C14851) - ((C13576 * C17724) * cnst3)) - C22950) -
        ((C20451 * C22851) * cnst2);
    const double C13196 = (cnst2045 - ((C13181 * C17831) * cnst7)) -
                          (((cnst3775 + C23038) * p) * cnst7);
    const double C5656 = ((C17891 - ((C5647 * C17831) * cnst7)) + C17903) -
                         ((C13196 * p) * cnst7);
    const double C415 = (C5656 + (zAB * C5494)) + (zCD * C4310);
    gy[134] += (cnst3070 * C226) - (cnst3070 * C415);
    const double cnst3779 = C5656 + C3763;
    gy[44] += cnst0 * ((cnst3779 + (yAB * C6448)) + (zCD * C5069));
    const double C1298 = C2587 + (yAB * C2504);
    const double C2515 = (C17723 - ((C2504 * C17831) * cnst7)) - C17833;
    const double C161 = (C2596 + (yAB * C2515)) + (zCD * C1298);
    const double C1505 = C2848 + (yAB * C2765);
    const double C2776 = (C17755 - ((C2765 * C17831) * cnst7)) - C17842;
    const double C350 = ((C3286 + cnst2852) + (yAB * C2776)) + (zCD * C1505);
    gx[125] += (cnst3070 * C161) - (cnst3070 * C350);
    const double C413 = (cnst505 + (zAB * C2776)) + (zCD * C1574);
    const double C18784 = ((C22969 - ((C18555 * C17720) * cnst3)) - C22970) -
                          ((C19285 * C22847) * cnst2);
    const double cnst3819 =
        (((C22844 * C12027) - ((C10597 * C17720) * cnst3)) - cnst317) -
        ((C18784 * C22847) * cnst2);
    const double C9831 = (cnst2352 - ((C9816 * C17831) * cnst7)) -
                         (((cnst3819 + C23019) * p) * cnst7);
    const double C2677 = ((C17744 - ((C2668 * C17831) * cnst7)) + C17748) -
                         ((C9831 * p) * cnst7);
    const double C224 = (C2677 + (zAB * C2515)) + (zCD * C1367);
    gx[134] += (cnst3070 * C224) - (cnst3070 * C413);
    const double cnst3823 = C2677 + C3529;
    gx[89] += cnst0 * ((cnst3823 + (xAB * C3532)) + (zCD * C2057));
    const double cnst3825 = C13461 * cnst7;
    const double C8248 = C3753 + cnst3192;
    const double C8156 =
        (cnst3825 - ((C8166 * C17828) * cnst7)) - ((C8248 * p) * cnst7);
    const double C6984 = cnst3436 + (zAB * C8156);
    const double C396 = C6984 + (zCD * C6969);
    const double C7904 = -(((C7914 * C17828) + C17870) * cnst7);
    const double C3011 = -cnst3426;
    const double cnst3838 = C3014 + C3011;
    const double C6777 = (zAB * C7904) + cnst3838;
    const double C207 = C6777 + (zCD * C6762);
    gz[131] += (cnst3070 * C207) - (cnst3070 * C396);
    const double C410 = C6984 + (yCD * C6992);
    const double C221 = C6777 + (yCD * C6785);
    gz[133] += (cnst3070 * C221) - (cnst3070 * C410);
    const double cnst3848 = ((C2500 * C17828) + C23829) * cnst7;
    const double C2489 = -cnst3848;
    const double C7467 = (xAB * C8887) - (C2489 - cnst3838);
    gz[86] += cnst0 * (C7467 + (zCD * C7452));
    gz[88] += cnst0 * (C7467 + (yCD * C7475));
    const double cnst3852 = C10643 * cnst7;
    const double C7913 = C3519 + cnst3284;
    const double C7874 =
        (cnst3852 - ((C7914 * C17827) * cnst7)) - ((C7913 * p) * cnst7);
    const double C6754 = cnst3420 + (zAB * C7874);
    const double C186 = C6754 + (zCD * C6738);
    const double C8126 = -(((C8166 * C17827) + C17766) * cnst7);
    const double C2978 = -cnst3410;
    const double cnst3865 = C5782 + C2978;
    const double C6961 = (zAB * C8126) + cnst3865;
    const double C375 = C6961 + (zCD * C6945);
    gz[128] += (cnst3070 * C186) - (cnst3070 * C375);
    const double C214 = C6754 + (xCD * C6785);
    const double C403 = C6961 + (xCD * C6992);
    gz[132] += (cnst3070 * C214) - (cnst3070 * C403);
    const double cnst3875 = ((C2761 * C17827) + C23837) * cnst7;
    const double C2717 = -cnst3875;
    const double C7720 = (yAB * C9085) - (C2717 - cnst3865);
    gz[38] += cnst0 * (C7720 + (zCD * C7704));
    gz[42] += cnst0 * (C7720 + (xCD * C7751));
    const double C4172 = C5483 + (xAB * C5484);
    const double C289 = (C5493 + (xAB * C5494)) + (zCD * C4172);
    const double C3965 = C5231 + (xAB * C5232);
    const double C100 = ((C3286 + cnst2916) + (xAB * C5242)) + (zCD * C3965);
    gy[116] += (cnst3070 * C100) - (cnst3070 * C289);
    const double cnst3888 = C2471 * cnst1;
    const double C18738 = ((C22965 - ((C18366 * C17720) * cnst3)) - C22966) -
                          ((C19237 * C22847) * cnst2);
    const double cnst3909 =
        (((C22844 * C11779) - ((C9966 * C17720) * cnst3)) - cnst655) -
        ((C18738 * C22847) * cnst2);
    const double C9650 = (cnst2222 - ((C9635 * C17828) * cnst7)) -
                         (((cnst3909 + C23018) * p) * cnst7);
    const double C2569 = ((cnst3888 - ((C2560 * C17828) * cnst7)) + C17738) -
                         ((C9650 * p) * cnst7);
    const double cnst3910 = C2569 + C3256;
    gx[4] += cnst0 * ((cnst3910 + (xAB * C3259)) + (yCD * C1827));
    const double cnst3913 = C2753 + C2750;
    const double C4578 = (cnst3848 + cnst3913) + (xAB * C5971);
    gy[5] += cnst0 * (C4578 + (zCD * C4563));
    gy[7] += cnst0 * (C4578 + (yCD * C4586));
    const double cnst3923 =
        ((C2989 * C17827) + ((-(((C10417 * C17828) + C23870) * cnst7)) * p)) *
        cnst7;
    const double C2967 = -cnst3923;
    const double C2706 = -cnst3394;
    const double cnst3924 = C8284 + C2706;
    const double C5099 = (zAB * C6394) - (C2967 - cnst3924);
    gy[46] += cnst0 * (C5099 + (yCD * C5091));
    gy[48] += cnst0 * (C5099 + (xCD * C5115));
    const double C3163 = C3489 + cnst2724;
    const double C1758 = C3163 + (zAB * C2993);
    const double cnst3932 = cnst512 * p;
    const double C3004 =
        (C17777 - ((C2993 * C17828) * cnst7)) - (cnst3932 * cnst7);
    gx[76] += ((-(0.5 * C196)) - (0.5 * C385)) +
              (((C3499 + cnst2782) + (zAB * C3004)) + (yCD * C1758));
    const double C6831 = C8135 + (xAB * C8136);
    const double C263 = (C8145 + (xAB * C8146)) + (yCD * C6831);
    const double C7883 = C3489 + cnst2956;
    const double C6624 = C7883 + (xAB * C7884);
    const double C74 = ((C3499 + cnst2984) + (xAB * C7894)) + (yCD * C6624);
    gz[112] += (cnst3070 * C74) - (cnst3070 * C263);
    const double cnst3949 = C5278 + C2456;
    const double C1888 = (cnst3875 + cnst3949) + (yAB * C3239);
    gx[11] += cnst0 * (C1888 + (zCD * C1872));
    gx[15] += cnst0 * (C1888 + (xCD * C1919));
    const double C8116 = -(((C8136 * C17827) + C18020) * cnst7);
    const double C6953 = cnst3924 + (zAB * C8116);
    const double C368 = C6953 + (yCD * C6945);
    const double C7864 =
        ((C15019 * cnst7) - ((C7884 * C17827) * cnst7)) - ((C7883 * p) * cnst7);
    const double cnst3965 = C8032 + C2445;
    const double C6746 = cnst3965 + (zAB * C7864);
    const double C179 = C6746 + (yCD * C6738);
    gz[127] += (cnst3070 * C179) - (cnst3070 * C368);
    const double C382 = C6953 + (xCD * C6969);
    const double C193 = C6746 + (xCD * C6762);
    gz[129] += (cnst3070 * C193) - (cnst3070 * C382);
    const double C2156 = (cnst3923 + cnst3965) + (zAB * C3472);
    gx[100] += cnst0 * (C2156 + (yCD * C2148));
    gx[102] += cnst0 * (C2156 + (xCD * C2172));
    const double cnst3976 = C10159 * be;
    const double C1474 =
        (yAB * C2721) - (((cnst3976 + (C2848 * C17827)) + C17762) * cnst7);
    const double C308 = C1474 + (zCD * C1458);
    const double C17813 =
        (-(((C9514 * C17724) * cnst3) + ((C18708 * C22851) * cnst2))) * p;
    const double C17730 = (-(((C9426 * C17831) + C17813) * cnst7)) * p;
    const double C2551 =
        (C17741 - (((C9617 * be) + (C2587 * C17827)) * cnst7)) -
        (C17730 * cnst7);
    const double C1267 = C2551 + (yAB * C2460);
    const double C119 = C1267 + (zCD * C1251);
    gx[119] += (cnst3070 * C119) - (cnst3070 * C308);
    const double C336 = C1474 + (xCD * C1505);
    const double C147 = C1267 + (xCD * C1298);
    gx[123] += (cnst3070 * C147) - (cnst3070 * C336);
    const double cnst4005 = C2551 + C3236;
    const double C1819 = cnst4005 + (xAB * C3239);
    gx[2] += cnst0 * (C1819 + (zCD * C1803));
    gx[6] += cnst0 * (C1819 + (xCD * C1850));
    const double C1535 = (zAB * C2710) + C8115;
    const double C364 = C1535 + (yCD * C1527);
    const double C2623 =
        (cnst1718 - (((C9739 * be) + (C2641 * C17827)) * cnst7)) -
        (((-(((C9514 * C17828) + C17813) * cnst7)) * p) * cnst7);
    const double C1328 = C2623 + (zAB * C2449);
    const double C175 = C1328 + (yCD * C1320);
    gx[127] += (cnst3070 * C175) - (cnst3070 * C364);
    const double C378 = C1535 + (xCD * C1551);
    const double C189 = C1328 + (xCD * C1344);
    gx[129] += (cnst3070 * C189) - (cnst3070 * C378);
    const double cnst4029 = C2623 + C3469;
    const double C2018 = cnst4029 + (xAB * C3472);
    gx[82] += cnst0 * (C2018 + (yCD * C2010));
    gx[84] += cnst0 * (C2018 + (xCD * C2034));
    const double C1436 = cnst1880 + (xAB * C2765);
    const double C287 = (cnst3239 + (xAB * C2776)) + (zCD * C1436);
    const double C1229 = (C2503 + C2500) + (xAB * C2504);
    const double C1243 =
        (((C17722 - ((C2503 * C17831) * cnst7)) - C17832) + C2511) +
        (xAB * C2515);
    const double C98 = C1243 + (zCD * C1229);
    gx[116] += (cnst3070 * C98) - (cnst3070 * C287);
    const double C1413 = cnst1955 + (xAB * C2732);
    const double C259 = (cnst3325 + (xAB * C2743)) + (yCD * C1413);
    const double C1206 = (C2470 + C2467) + (xAB * C2471);
    const double C1213 =
        (((C17722 - ((C2470 * C17828) * cnst7)) - C17829) + C2478) +
        (xAB * C2482);
    const double C70 = C1213 + (yCD * C1206);
    gx[112] += (cnst3070 * C70) - (cnst3070 * C259);
    const double C4470 = (zAB * C5676) - (cnst2178 - cnst2787);
    const double C5666 =
        (C17910 - ((C5676 * C17827) * cnst7)) - ((cnst431 * p) * cnst7);
    gy[72] += ((-(0.5 * C170)) - (0.5 * C359)) +
              (((C3683 + cnst2822) + (zAB * C5666)) + (xCD * C4470));
    const double C7083 = C8446 + (yAB * C8358);
    const double C8348 =
        (C18040 - ((C8358 * C17827) * cnst7)) - ((C8357 * p) * cnst7);
    gz[63] += ((-(0.5 * C109)) - (0.5 * C298)) +
              ((C8437 + (yAB * C8348)) + (xCD * C7083));
    const double C5201 = C3246 + cnst3327;
    const double C3942 = C5201 + (xAB * C5202);
    const double cnst4085 = C9392 * be;
    const double C3957 =
        (xAB * C5222) - (((cnst4085 + (C5231 * C17828)) + C17865) * cnst7);
    const double C79 = C3957 + (zCD * C3942);
    const double C4149 = C5453 + (xAB * C5454);
    const double C17952 =
        (-(((C13049 * C17720) * cnst3) + ((C20379 * C22847) * cnst2))) * p;
    const double C17895 = (-(((C12797 * C17831) + C17952) * cnst7)) * p;
    const double C5473 =
        (C17874 - (((C9934 * be) + (C5483 * C17828)) * cnst7)) -
        (C17895 * cnst7);
    const double C4164 = C5473 + (xAB * C5474);
    const double C268 = C4164 + (zCD * C4149);
    gy[113] += (cnst3070 * C79) - (cnst3070 * C268);
    const double C93 = C3957 + (yCD * C3965);
    const double C282 = C4164 + (yCD * C4172);
    gy[115] += (cnst3070 * C93) - (cnst3070 * C282);
    const double cnst4115 = C5473 + C3266;
    const double C4647 = cnst4115 + (yAB * C5971);
    gy[14] += cnst0 * (C4647 + (zCD * C4632));
    gy[16] += cnst0 * (C4647 + (yCD * C4655));
    const double C5182 =
        (cnst3116 - ((C5202 * C17827) * cnst7)) - ((C5201 * p) * cnst7);
    const double C4064 = (zAB * C5182) + C7951;
    const double C177 = C4064 + (yCD * C4056);
    const double C5434 = -(((C5454 * C17827) + C17890) * cnst7);
    const double C13108 =
        ((cnst479 - C23863) - (((C11839 * be) + (C12888 * C17828)) * cnst7)) -
        (C17952 * cnst7);
    const double C5602 = -(((C5620 * C17827) + (C13108 * p)) * cnst7);
    const double C4271 = C5602 + (zAB * C5434);
    const double C366 = C4271 + (yCD * C4263);
    gy[127] += (cnst3070 * C177) - (cnst3070 * C366);
    const double C191 = C4064 + (xCD * C4080);
    const double C380 = C4271 + (xCD * C4287);
    gy[129] += (cnst3070 * C191) - (cnst3070 * C380);
    const double cnst4146 = C5602 + C3703;
    const double C5030 = cnst4146 + (yAB * C6394);
    gy[37] += cnst0 * (C5030 + (yCD * C5022));
    gy[39] += cnst0 * (C5030 + (xCD * C5046));
    const double C4034 = cnst1880 + (yAB * C5232);
    const double C163 = (cnst3239 + (yAB * C5242)) + (zCD * C4034);
    const double C4241 = (C5566 + C2761) + (yAB * C5484);
    const double C4255 =
        (((C17900 - ((C5566 * C17831) * cnst7)) - C17973) + C2772) +
        (yAB * C5494);
    const double C352 = C4255 + (zCD * C4241);
    gy[125] += (cnst3070 * C163) - (cnst3070 * C352);
    const double C3987 = cnst3345 + (yAB * C5172);
    const double C107 = (cnst3364 + (yAB * C5162)) + (xCD * C3987);
    const double C5512 = -(((C12813 * C17827) + C17893) * cnst7);
    const double C4194 = (C5512 + C2695) + (yAB * C5424);
    const double C5503 =
        (C17900 - ((C5512 * C17827) * cnst7)) -
        ((((C17900 - ((C12797 * C17827) * cnst7)) - C17978) * p) * cnst7);
    const double C296 = ((C5503 + C2684) + (yAB * C5414)) + (xCD * C4194);
    gy[117] += (cnst3070 * C107) - (cnst3070 * C296);
    const double C18089 =
        (-(((C16370 * C17720) * cnst3) + ((C21995 * C22847) * cnst2))) * p;
    const double C16180 =
        ((cnst295 - C23860) - (((C11983 * be) + (C16121 * C17831)) * cnst7)) -
        (C18089 * cnst7);
    const double C18048 = C16180 * p;
    const double C8407 = -(((C8417 * C17828) + C18048) * cnst7);
    const double cnst4198 = C8407 + C3509;
    const double C7605 = cnst4198 + (zAB * C8887);
    gz[104] += cnst0 * (C7605 + (zCD * C7590));
    gz[106] += cnst0 * (C7605 + (yCD * C7613));
    const double C8464 = -(((C8500 * C17827) + C18048) * cnst7);
    const double cnst4205 = C8464 + C3713;
    const double C7789 = cnst4205 + (zAB * C9085);
    gz[47] += cnst0 * (C7789 + (zCD * C7773));
    gz[51] += cnst0 * (C7789 + (xCD * C7820));
    const double C2688 =
        (C17755 - (((C2695 * be) + (C2699 * C17827)) * cnst7)) -
        ((C2698 * p) * cnst7);
    const double C294 = ((C3206 + cnst3028) + (yAB * C2688)) + (xCD * C1458);
    const double C9316 =
        (C17807 - (((C11455 * be) + (C9349 * C17827)) * cnst7)) -
        (C22795 * C17723);
    const double cnst4230 =
        ((C9316 * cnst7) - (((C2434 * be) + (C2438 * C17827)) * cnst7)) +
        C17723;
    const double C9333 =
        (((C22918 - ((C9300 * C17720) * cnst3)) - C22919) - (C22793 * C22863)) +
        ((3 * (C9317 - cnst2219)) * cnst105);
    const double C2437 =
        ((3 * C17723) - (((C9329 * be) + (C9300 * C17827)) * cnst7)) -
        ((C9333 * p) * cnst7);
    const double C2427 = cnst4230 - ((C2437 * p) * cnst7);
    const double cnst4257 =
        ((C3219 * cnst7) - (((C9570 * be) + (C2533 * C17827)) * cnst7)) +
        C17738;
    const double cnst4272 = ((C22963 - ((C18168 * C17720) * cnst3)) - C22964) -
                            ((C19193 * C22847) * cnst2);
    const double C18643 = cnst4272 + ((3 * (C18135 - cnst2277)) * cnst105);
    const double C17808 =
        (-(((C9333 * C17724) * cnst3) + ((C18643 * C22851) * cnst2))) * p;
    const double C9574 =
        ((3 * C17738) - ((cnst2584 + (C9426 * C17827)) * cnst7)) -
        (C17808 * cnst7);
    const double C2524 = cnst4257 - ((C9574 * p) * cnst7);
    const double C105 = (C2524 + (yAB * C2427)) + (xCD * C1251);
    gx[117] += (cnst3070 * C105) - (cnst3070 * C294);
    const double cnst4284 = C2524 + C3206;
    gx[0] += cnst0 * ((cnst4284 + (xAB * C3209)) + (xCD * C1803));
    const double C357 = ((zAB * C2688) + cnst946) + (xCD * C1527);
    const double cnst4296 =
        ((C3462 * cnst7) - (((C9707 * be) + (C2614 * C17827)) * cnst7)) +
        C17748;
    const double C17810 =
        (-(((C9333 * C17732) * cnst3) + ((C18643 * C22852) * cnst2))) * p;
    const double C9711 =
        ((3 * C17748) - ((cnst2610 + (C9514 * C17827)) * cnst7)) -
        (C17810 * cnst7);
    const double C2605 = cnst4296 - ((C9711 * p) * cnst7);
    const double C168 = (C2605 + (zAB * C2427)) + (xCD * C1320);
    gx[126] += (cnst3070 * C168) - (cnst3070 * C357);
    const double cnst4313 = C2605 + C3449;
    gx[81] += cnst0 * ((cnst4313 + (xAB * C3452)) + (xCD * C2010));
    const double cnst4335 = ((C22965 - ((C19936 * C17724) * cnst3)) - C22966) -
                            ((C20792 * C22851) * cnst2);
    const double C20364 = cnst4335 + (3 * cnst2668);
    const double C13004 = (((C22930 - ((C12813 * C17724) * cnst3)) - C22931) -
                           (C22797 * C22896)) +
                          (3 * cnst2699);
    const double cnst4349 =
        ((-(((C13004 * C17720) * cnst3) + ((C20364 * C22847) * cnst2))) * p) *
        cnst7;
    const double C12828 =
        ((3 * C17887) - (((C11779 * be) + (C12797 * C17828)) * cnst7)) -
        cnst4349;
    const double C17894 = C12828 * p;
    const double C5463 =
        ((C17873 - (((C9905 * be) + (C5453 * C17828)) * cnst7)) + C17887) -
        (C17894 * cnst7);
    const double cnst4351 = C5463 + C3256;
    gy[13] += cnst0 * ((cnst4351 + (yAB * C5962)) + (yCD * C4632));
    const double C5212 =
        (C17860 - ((cnst3542 + (C5202 * C17828)) * cnst7)) - C17961;
    const double C198 = ((zAB * C5212) + cnst732) + (yCD * C4080);
    const double C5539 =
        ((3 * C17888) - ((cnst3521 + (C12813 * C17828)) * cnst7)) -
        ((C13004 * p) * cnst7);
    const double C5464 =
        (((C12843 * cnst7) - ((cnst3527 + (C5454 * C17828)) * cnst7)) +
         C17888) -
        ((C5539 * p) * cnst7);
    const double cnst4382 =
        ((C6412 * cnst7) - (((C10280 * be) + (C5620 * C17828)) * cnst7)) +
        C17903;
    const double C17955 =
        (-(((C13004 * C17732) * cnst3) + ((C20364 * C22852) * cnst2))) * p;
    const double C13152 =
        ((3 * C17903) - ((cnst2635 + (C13049 * C17828)) * cnst7)) -
        (C17955 * cnst7);
    const double C5629 = cnst4382 - ((C13152 * p) * cnst7);
    const double C387 = (C5629 + (zAB * C5464)) + (yCD * C4287);
    gy[130] += (cnst3070 * C198) - (cnst3070 * C387);
    const double cnst4399 = C5629 + C3733;
    gy[40] += cnst0 * ((cnst4399 + (yAB * C6421)) + (yCD * C5046));
    const double cnst4421 = ((C22969 - ((C21667 * C17732) * cnst3)) - C22970) -
                            ((C22379 * C22852) * cnst2);
    const double C22024 = cnst4421 + (3 * C23049);
    const double C16501 = (((C22936 - ((C16225 * C17732) * cnst3)) - C22937) -
                           (C22799 * C22909)) +
                          (3 * C23044);
    const double cnst4435 =
        ((-(((C16501 * C17720) * cnst3) + ((C22024 * C22847) * cnst2))) * p) *
        cnst7;
    const double C16240 =
        ((3 * C18039) - (((C12027 * be) + (C16209 * C17831)) * cnst7)) -
        cnst4435;
    const double C18051 = C16240 * p;
    const double C8427 =
        ((C18013 - (((C10477 * be) + (C8417 * C17831)) * cnst7)) + C18039) -
        (C18051 * cnst7);
    const double cnst4437 = C8427 + C3529;
    gz[107] += cnst0 * ((cnst4437 + (zAB * C8905)) + (zCD * C7613));
    const double cnst4458 =
        ((-(((C16501 * C17724) * cnst3) + ((C22024 * C22851) * cnst2))) * p) *
        cnst7;
    const double C16385 =
        ((3 * C18052) - (((C14851 * be) + (C16370 * C17831)) * cnst7)) -
        cnst4458;
    const double C18054 = C16385 * p;
    const double C8509 =
        ((C18036 - (((C10701 * be) + (C8500 * C17831)) * cnst7)) + C18052) -
        (C18054 * cnst7);
    const double cnst4460 = C8509 + C3763;
    gz[53] += cnst0 * ((cnst4460 + (zAB * C9130)) + (zCD * C7820));
    const double C1712 = C5735 + (yAB * C3026);
    const double C3190 = C3519 + cnst3743;
    const double C3037 = ((cnst3852 - ((C3026 * C17831) * cnst7)) + C17777) -
                         ((C3190 * p) * cnst7);
    gx[71] += ((-(0.5 * C161)) - (0.5 * C350)) +
              ((C5745 + (yAB * C3037)) + (zCD * C1712));
    const double C6685 = (yAB * C7874) + C5359;
    const double C123 = C6685 + (zCD * C6669);
    const double C6892 = (yAB * C8126) - (cnst2345 - cnst3190);
    const double C312 = C6892 + (zCD * C6876);
    gz[119] += (cnst3070 * C123) - (cnst3070 * C312);
    const double C6716 = (yAB * C7914) + cnst287;
    const double C151 = C6685 + (xCD * C6716);
    const double C6923 = C8248 + (yAB * C8166);
    const double C340 = C6892 + (xCD * C6923);
    gz[123] += (cnst3070 * C151) - (cnst3070 * C340);
    const double C8554 = -(((C16225 * C17828) + C18053) * cnst7);
    const double C7176 = (C8554 + C2989) + (zAB * C8388);
    const double C8398 =
        (C18040 - ((C8388 * C17828) * cnst7)) - ((C8473 * p) * cnst7);
    const double C8563 =
        (C18055 - ((C8554 * C17828) * cnst7)) -
        ((((C18055 - ((C16370 * C17828) * cnst7)) - C18114) * p) * cnst7);
    gz[76] += ((-(0.5 * C200)) - (0.5 * C389)) +
              (((C8563 + C3000) + (zAB * C8398)) + (yCD * C7176));
    const double C6846 = (xAB * C8156) + C2920;
    const double C270 = C6846 + (zCD * C6831);
    const double C6639 = (xAB * C7904) - (cnst2038 - cnst3282);
    const double C81 = C6639 + (zCD * C6624);
    gz[113] += (cnst3070 * C81) - (cnst3070 * C270);
    const double C6854 = (xAB * C8166) + cnst487;
    const double C284 = C6846 + (yCD * C6854);
    const double C6647 = C7913 + (xAB * C7914);
    const double C95 = C6639 + (yCD * C6647);
    gz[115] += (cnst3070 * C95) - (cnst3070 * C284);
    const double C5706 = C23192 + C9094;
    const double cnst4526 = C10805 * be;
    const double C4494 =
        (zAB * C5706) - (((cnst4526 + (C13431 * C17828)) + C17923) * cnst7);
    const double cnst4532 = C3022 * be;
    const double C5726 = -(((cnst4532 + (C5736 * C17828)) + C17919) * cnst7);
    const double cnst4538 = C10836 * be;
    const double C5899 = C3753 + cnst3719;
    const double C4509 =
        (zAB * C5726) - (((cnst4538 + (C5899 * C17828)) + C17924) * cnst7);
    gy[77] += ((-(0.5 * C205)) - (0.5 * C394)) + (C4509 + (zCD * C4494));
    const double C4517 = C5899 + (zAB * C5736);
    gy[79] += ((-(0.5 * C219)) - (0.5 * C408)) + (C4509 + (yCD * C4517));
    const double C8527 = -(((C16225 * C17827) + C18050) * cnst7);
    const double C7152 = (C8527 + C2956) + (zAB * C8358);
    const double C8518 =
        (C18055 - ((C8527 * C17827) * cnst7)) -
        ((((C18055 - ((C16209 * C17827) * cnst7)) - C18111) * p) * cnst7);
    gz[72] += ((-(0.5 * C172)) - (0.5 * C361)) +
              (((C8518 + C2945) + (zAB * C8348)) + (xCD * C7152));
    const double C8378 = -(((C8418 * C17827) + C18044) * cnst7);
    const double C8581 =
        ((3 * C18040) - ((cnst4526 + (C16225 * C17831)) * cnst7)) -
        ((C16501 * p) * cnst7);
    const double C7168 =
        (C2978 - (((C8581 * C17827) + C18051) * cnst7)) + (zAB * C8378);
    gz[74] += ((-(0.5 * C186)) - (0.5 * C375)) + (C7168 + (zCD * C7152));
    const double C7199 = (C8581 + C3022) + (zAB * C8418);
    gz[78] += ((-(0.5 * C214)) - (0.5 * C403)) + (C7168 + (xCD * C7199));
    const double C1428 = cnst3913 + (xAB * C2754);
    const double C266 = C1428 + (zCD * C1413);
    const double C1221 =
        (C2489 - (((C2503 * C17828) + C17730) * cnst7)) + (xAB * C2493);
    const double C77 = C1221 + (zCD * C1206);
    gx[113] += (cnst3070 * C77) - (cnst3070 * C266);
    const double C280 = C1428 + (yCD * C1436);
    const double C91 = C1221 + (yCD * C1229);
    gx[115] += (cnst3070 * C91) - (cnst3070 * C280);
    const double C2960 = C23077 + C8842;
    const double C1734 =
        (zAB * C2960) - (((cnst4526 + (C10613 * C17827)) + C17787) * cnst7);
    const double C2982 = -(((cnst4532 + (C3026 * C17827)) + C17781) * cnst7);
    const double C1750 =
        (zAB * C2982) - (((cnst4538 + (C3190 * C17827)) + C17788) * cnst7);
    gx[74] += ((-(0.5 * C182)) - (0.5 * C371)) + (C1750 + (zCD * C1734));
    const double C1781 = C3190 + (zAB * C3026);
    gx[78] += ((-(0.5 * C210)) - (0.5 * C399)) + (C1750 + (xCD * C1781));
    const double C6807 = cnst736 + (xAB * C8106);
    const double C6823 = (xAB * C8126) + cnst2876;
    const double C249 = C6823 + (zCD * C6807);
    const double C6600 = C7853 + (xAB * C7854);
    const double C6616 = (C3479 + cnst3518) + (xAB * C7874);
    const double C60 = C6616 + (zCD * C6600);
    gz[110] += (cnst3070 * C60) - (cnst3070 * C249);
    const double C277 = C6823 + (xCD * C6854);
    const double C88 = C6616 + (xCD * C6647);
    gz[114] += (cnst3070 * C88) - (cnst3070 * C277);
    const double C1665 = (yAB * C2960) + cnst431;
    const double cnst4653 = C2989 * be;
    const double C2971 =
        -(((cnst4653 + (C2993 * C17827)) + (C2992 * p)) * cnst7);
    const double C1673 = (yAB * C2971) + C5685;
    gx[64] += ((-(0.5 * C112)) - (0.5 * C301)) + (C1673 + (yCD * C1665));
    const double C1689 = cnst512 + (yAB * C2993);
    gx[66] += ((-(0.5 * C126)) - (0.5 * C315)) + (C1673 + (xCD * C1689));
    const double C4125 = C5423 + (xAB * C5424);
    const double C4133 = C5433 + (xAB * C5434);
    const double C240 = C4133 + (yCD * C4125);
    const double C3918 = C5171 + (xAB * C5172);
    const double C3926 = (C3226 + cnst3581) + (xAB * C5182);
    const double C51 = C3926 + (yCD * C3918);
    gy[109] += (cnst3070 * C51) - (cnst3070 * C240);
    const double C254 = C4133 + (xCD * C4149);
    const double C65 = C3926 + (xCD * C3942);
    gy[111] += (cnst3070 * C65) - (cnst3070 * C254);
    const double C4356 = (xAB * C5706) + cnst512;
    const double C4371 = (xAB * C5726) + C3100;
    gy[59] += ((-(0.5 * C79)) - (0.5 * C268)) + (C4371 + (zCD * C4356));
    const double C4379 = C5735 + (xAB * C5736);
    gy[61] += ((-(0.5 * C93)) - (0.5 * C282)) + (C4371 + (yCD * C4379));
    const double C4003 = cnst3949 + (yAB * C5192);
    const double C121 = C4003 + (zCD * C3987);
    const double C4210 =
        (C2717 - (((C5566 * C17827) + C17895) * cnst7)) + (yAB * C5444);
    const double C310 = C4210 + (zCD * C4194);
    gy[119] += (cnst3070 * C121) - (cnst3070 * C310);
    const double C149 = C4003 + (xCD * C4034);
    const double C338 = C4210 + (xCD * C4241);
    gy[123] += (cnst3070 * C149) - (cnst3070 * C338);
    const double C5686 = -(((C5706 * C17827) + cnst3932) * cnst7);
    const double C4478 = (zAB * C5686) - (cnst2241 - cnst3131);
    gy[73] += ((-(0.5 * C177)) - (0.5 * C366)) + (C4478 + (yCD * C4470));
    gy[75] += ((-(0.5 * C191)) - (0.5 * C380)) + (C4478 + (xCD * C4494));
    const double C4448 = cnst1436 + (yAB * C5736);
    const double C5746 = ((cnst3825 - ((C5736 * C17831) * cnst7)) + C17910) -
                         ((C5899 * p) * cnst7);
    gy[71] += ((-(0.5 * C163)) - (0.5 * C352)) +
              ((cnst3163 + (yAB * C5746)) + (zCD * C4448));
    const double C6693 = cnst627 + (yAB * C7884);
    const double C6708 = (yAB * C7904) + C5386;
    const double C144 = C6708 + (zCD * C6693);
    const double C6900 = C8221 + (yAB * C8136);
    const double C6915 = (C3743 + cnst3655) + (yAB * C8156);
    const double C333 = C6915 + (zCD * C6900);
    gz[122] += (cnst3070 * C144) - (cnst3070 * C333);
    const double C158 = C6708 + (yCD * C6716);
    const double C347 = C6915 + (yCD * C6923);
    gz[124] += (cnst3070 * C158) - (cnst3070 * C347);
    const double C4401 = cnst2947 + (yAB * C5676);
    gy[63] += ((-(0.5 * C107)) - (0.5 * C296)) +
              ((cnst3236 + (yAB * C5666)) + (xCD * C4401));
    const double C3015 = -(((C3026 * C17828) + C17914) * cnst7);
    const double C1773 = (zAB * C3015) - (cnst2038 - cnst4198);
    gx[77] += ((-(0.5 * C203)) - (0.5 * C392)) + (C1773 + (zCD * C1758));
    gx[79] += ((-(0.5 * C217)) - (0.5 * C406)) + (C1773 + (yCD * C1781));
    const double C5696 = -(((C5736 * C17827) + C17914) * cnst7);
    const double C4486 = (zAB * C5696) - (cnst2345 - cnst4205);
    gy[74] += ((-(0.5 * C184)) - (0.5 * C373)) + (C4486 + (zCD * C4470));
    gy[78] += ((-(0.5 * C212)) - (0.5 * C401)) + (C4486 + (xCD * C4517));
    const double C3995 = cnst3404 + (yAB * C5182);
    const double C114 = C3995 + (yCD * C3987);
    const double C4202 =
        (C2706 - (((C5539 * C17827) + C17894) * cnst7)) + (yAB * C5434);
    const double C303 = C4202 + (yCD * C4194);
    gy[118] += (cnst3070 * C114) - (cnst3070 * C303);
    const double C4011 = (yAB * C5202) + cnst1955;
    const double C128 = C3995 + (xCD * C4011);
    const double C4218 = (C5539 + C2728) + (yAB * C5454);
    const double C317 = C4202 + (xCD * C4218);
    gy[120] += (cnst3070 * C128) - (cnst3070 * C317);
    const double C5716 = (C17910 - ((cnst4653 + (C5706 * C17828)) * cnst7)) -
                         ((C5791 * p) * cnst7);
    gy[76] += ((-(0.5 * C198)) - (0.5 * C387)) +
              (((C3733 + cnst3069) + (zAB * C5716)) + (yCD * C4494));
    gy[80] += ((-(0.5 * C226)) - (0.5 * C415)) +
              (((C3763 + cnst4460) + (zAB * C5746)) + (zCD * C4517));
    const double C165 = (cnst424 + (yAB * C7924)) + (zCD * C6716);
    const double C354 = ((C3763 + cnst3779) + (yAB * C8176)) + (zCD * C6923);
    gz[125] += (cnst3070 * C165) - (cnst3070 * C354);
    const double C7099 = C8464 + (yAB * C8378);
    gz[65] += ((-(0.5 * C123)) - (0.5 * C312)) + (C7099 + (zCD * C7083));
    const double C7130 = C8500 + (yAB * C8418);
    gz[69] += ((-(0.5 * C151)) - (0.5 * C340)) + (C7099 + (xCD * C7130));
    gx[80] += ((-(0.5 * C224)) - (0.5 * C413)) +
              (((C3529 + cnst4437) + (zAB * C3037)) + (zCD * C1781));
    const double C291 = (cnst505 + (xAB * C8176)) + (zCD * C6854);
    const double C102 = ((C3529 + cnst3823) + (xAB * C7924)) + (zCD * C6647);
    gz[116] += (cnst3070 * C102) - (cnst3070 * C291);
    const double C8408 = -(((C8418 * C17828) + C18049) * cnst7);
    const double C7191 =
        (C3011 - (((C8581 * C17828) + C18054) * cnst7)) + (zAB * C8408);
    gz[77] += ((-(0.5 * C207)) - (0.5 * C396)) + (C7191 + (zCD * C7176));
    gz[79] += ((-(0.5 * C221)) - (0.5 * C410)) + (C7191 + (yCD * C7199));
    gy[62] += ((-(0.5 * C100)) - (0.5 * C289)) +
              ((C5745 + (xAB * C5746)) + (zCD * C4379));
    const double C261 = (C5463 + (xAB * C5464)) + (yCD * C4149);
    const double C72 = ((C3256 + cnst3910) + (xAB * C5212)) + (yCD * C3942);
    gy[112] += (cnst3070 * C72) - (cnst3070 * C261);
    const double C7038 = C8387 + (xAB * C8388);
    gz[58] += ((-(0.5 * C74)) - (0.5 * C263)) +
              ((C8397 + (xAB * C8398)) + (yCD * C7038));
    const double C8368 = -(((C8388 * C17827) + (C8387 * p)) * cnst7);
    const double cnst4900 =
        ((C8554 * C17827) + ((-(((C16209 * C17828) + C18089) * cnst7)) * p)) *
        cnst7;
    const double C7160 = (C2967 - cnst4900) + (zAB * C8368);
    gz[73] += ((-(0.5 * C179)) - (0.5 * C368)) + (C7160 + (yCD * C7152));
    gz[75] += ((-(0.5 * C193)) - (0.5 * C382)) + (C7160 + (xCD * C7176));
    const double C1681 = (yAB * C2982) + C5695;
    gx[65] += ((-(0.5 * C119)) - (0.5 * C308)) + (C1681 + (zCD * C1665));
    gx[69] += ((-(0.5 * C147)) - (0.5 * C336)) + (C1681 + (xCD * C1712));
    const double C4141 = C5443 + (xAB * C5444);
    const double C247 = C4141 + (zCD * C4125);
    const double C3934 = (C3236 + cnst4005) + (xAB * C5192);
    const double C58 = C3934 + (zCD * C3918);
    gy[110] += (cnst3070 * C58) - (cnst3070 * C247);
    const double C275 = C4141 + (xCD * C4172);
    const double C86 = C3934 + (xCD * C3965);
    gy[114] += (cnst3070 * C86) - (cnst3070 * C275);
    const double cnst4944 =
        (((-(((C10805 * C17828) + C23872) * cnst7)) * be) + (C3163 * C17827)) +
        ((-(((C10597 * C17828) + (C17951 - C23872)) * cnst7)) * p);
    const double C1742 = (zAB * C2971) - (cnst4944 * cnst7);
    gx[73] += ((-(0.5 * C175)) - (0.5 * C364)) + (C1742 + (yCD * C1734));
    gx[75] += ((-(0.5 * C189)) - (0.5 * C378)) + (C1742 + (xCD * C1758));
    const double C6815 = C8115 + (xAB * C8116);
    const double C242 = C6815 + (yCD * C6807);
    const double C6608 = (C3469 + cnst4029) + (xAB * C7864);
    const double C53 = C6608 + (yCD * C6600);
    gz[109] += (cnst3070 * C53) - (cnst3070 * C242);
    const double C256 = C6815 + (xCD * C6831);
    const double C67 = C6608 + (xCD * C6624);
    gz[111] += (cnst3070 * C67) - (cnst3070 * C256);
    const double C1643 = cnst1306 + (xAB * C3026);
    gx[62] += ((-(0.5 * C98)) - (0.5 * C287)) +
              ((cnst3211 + (xAB * C3037)) + (zCD * C1643));
    const double C1620 = cnst1825 + (xAB * C2993);
    gx[58] += ((-(0.5 * C70)) - (0.5 * C259)) +
              ((cnst3253 + (xAB * C3004)) + (yCD * C1620));
    const double C1290 = C2578 + (yAB * C2493);
    const double C140 = C1290 + (zCD * C1275);
    const double C1497 = (C3266 + cnst4115) + (yAB * C2754);
    const double C329 = C1497 + (zCD * C1482);
    gx[122] += (cnst3070 * C140) - (cnst3070 * C329);
    const double C154 = C1290 + (yCD * C1298);
    const double C343 = C1497 + (yCD * C1505);
    gx[124] += (cnst3070 * C154) - (cnst3070 * C343);
    const double C4417 = cnst3865 + (yAB * C5696);
    gy[65] += ((-(0.5 * C121)) - (0.5 * C310)) + (C4417 + (zCD * C4401));
    gy[69] += ((-(0.5 * C149)) - (0.5 * C338)) + (C4417 + (xCD * C4448));
    const double C6677 = C7951 + (yAB * C7864);
    const double C116 = C6677 + (yCD * C6669);
    const double C6884 = (yAB * C8116) - (cnst2241 - cnst4146);
    const double C305 = C6884 + (yCD * C6876);
    gz[118] += (cnst3070 * C116) - (cnst3070 * C305);
    const double C130 = C6677 + (xCD * C6693);
    const double C319 = C6884 + (xCD * C6900);
    gz[120] += (cnst3070 * C130) - (cnst3070 * C319);
    const double C7107 = C8473 + (yAB * C8388);
    const double C7122 = C8491 + (yAB * C8408);
    gz[68] += ((-(0.5 * C144)) - (0.5 * C333)) + (C7122 + (zCD * C7107));
    gz[70] += ((-(0.5 * C158)) - (0.5 * C347)) + (C7122 + (yCD * C7130));
    const double C1389 = (xAB * C2699) + cnst3345;
    const double C1397 = (xAB * C2710) + cnst3404;
    const double C238 = C1397 + (yCD * C1389);
    const double C1182 = (C2437 + C2434) + (xAB * C2438);
    const double C2448 =
        ((3 * cnst3888) - (((C9361 * be) + (C2470 * C17827)) * cnst7)) -
        (((-(((C9333 * C17828) + C17808) * cnst7)) * p) * cnst7);
    const double C1190 = (C2448 + C2445) + (xAB * C2449);
    const double C49 = C1190 + (yCD * C1182);
    gx[109] += (cnst3070 * C49) - (cnst3070 * C238);
    const double C252 = C1397 + (xCD * C1413);
    const double C63 = C1190 + (xCD * C1206);
    gx[111] += (cnst3070 * C63) - (cnst3070 * C252);
    const double C2949 =
        (C17777 - (((C2956 * be) + (C2960 * C17827)) * cnst7)) -
        ((C2959 * p) * cnst7);
    gx[63] += ((-(0.5 * C105)) - (0.5 * C294)) +
              (((yAB * C2949) + cnst976) + (xCD * C1665));
    const double C233 = (C5413 + (xAB * C5414)) + (xCD * C4125);
    const double C44 = ((C3206 + cnst4284) + (xAB * C5162)) + (xCD * C3918);
    gy[108] += (cnst3070 * C44) - (cnst3070 * C233);
    const double C1405 = (xAB * C2721) + cnst3949;
    const double C245 = C1405 + (zCD * C1389);
    const double C2459 =
        ((3 * C17744) - ((cnst4085 + (C2503 * C17827)) * cnst7)) -
        (((-(((C9333 * C17831) + C17810) * cnst7)) * p) * cnst7);
    const double C1198 = (C2459 + C2456) + (xAB * C2460);
    const double C56 = C1198 + (zCD * C1182);
    gx[110] += (cnst3070 * C56) - (cnst3070 * C245);
    const double C273 = C1405 + (xCD * C1436);
    const double C84 = C1198 + (xCD * C1229);
    gx[114] += (cnst3070 * C84) - (cnst3070 * C273);
    gx[72] += ((-(0.5 * C168)) - (0.5 * C357)) +
              (((C3449 + cnst3049) + (zAB * C2949)) + (xCD * C1734));
    const double C235 = (cnst946 + (xAB * C8096)) + (xCD * C6807);
    const double C46 = ((C3449 + cnst4313) + (xAB * C7844)) + (xCD * C6600);
    gz[108] += (cnst3070 * C46) - (cnst3070 * C235);
    const double C133 = (C2569 + (yAB * C2482)) + (yCD * C1275);
    const double C322 = ((C3256 + cnst4351) + (yAB * C2743)) + (yCD * C1482);
    gx[121] += (cnst3070 * C133) - (cnst3070 * C322);
    const double C4409 = (yAB * C5686) + cnst3924;
    gy[64] += ((-(0.5 * C114)) - (0.5 * C303)) + (C4409 + (yCD * C4401));
    const double C4425 = (yAB * C5706) + cnst3294;
    gy[66] += ((-(0.5 * C128)) - (0.5 * C317)) + (C4409 + (xCD * C4425));
    const double C4026 = (yAB * C5222) + cnst3913;
    const double C142 = C4026 + (zCD * C4011);
    const double C5557 =
        ((3 * C17891) - ((cnst3976 + (C5566 * C17828)) * cnst7)) -
        (((-(((C13004 * C17831) + C17955) * cnst7)) * p) * cnst7);
    const double C4233 = (C5557 + C2750) + (yAB * C5474);
    const double C331 = C4233 + (zCD * C4218);
    gy[122] += (cnst3070 * C142) - (cnst3070 * C331);
    const double C156 = C4026 + (yCD * C4034);
    const double C345 = C4233 + (yCD * C4241);
    gy[124] += (cnst3070 * C156) - (cnst3070 * C345);
    const double C137 = (cnst732 + (yAB * C7894)) + (yCD * C6693);
    const double C326 = ((C3733 + cnst4399) + (yAB * C8146)) + (yCD * C6900);
    gz[121] += (cnst3070 * C137) - (cnst3070 * C326);
    const double C8428 =
        (((C16255 * cnst7) - ((cnst4532 + (C8418 * C17831)) * cnst7)) +
         C18040) -
        ((C8581 * p) * cnst7);
    const double cnst5178 = ((C22951 - ((C16501 * C17732) * cnst3)) - C22952) -
                            ((C22024 * C22852) * cnst2);
    const double C16516 =
        ((4 * C18055) - (((C17655 * be) + (C16501 * C17831)) * cnst7)) -
        (((cnst5178 + (4 * C23047)) * p) * cnst7);
    const double C8590 =
        (((3 * C18043) - ((cnst4538 + (C8581 * C17831)) * cnst7)) + C18055) -
        ((C16516 * p) * cnst7);
    gz[80] += ((-(0.5 * C228)) - (0.5 * C417)) +
              (((C8590 + C3033) + (zAB * C8428)) + (zCD * C7199));
    gz[71] += ((-(0.5 * C165)) - (0.5 * C354)) +
              ((C8509 + (yAB * C8428)) + (zCD * C7130));
    const double C7053 = C8407 + (xAB * C8408);
    gz[59] += ((-(0.5 * C81)) - (0.5 * C270)) + (C7053 + (zCD * C7038));
    const double C7061 = C8417 + (xAB * C8418);
    gz[61] += ((-(0.5 * C95)) - (0.5 * C284)) + (C7053 + (yCD * C7061));
    const double C1635 = cnst3838 + (xAB * C3015);
    gx[59] += ((-(0.5 * C77)) - (0.5 * C266)) + (C1635 + (zCD * C1620));
    gx[61] += ((-(0.5 * C91)) - (0.5 * C280)) + (C1635 + (yCD * C1643));
    const double C7014 = C8357 + (xAB * C8358);
    const double C7030 = C8377 + (xAB * C8378);
    gz[56] += ((-(0.5 * C60)) - (0.5 * C249)) + (C7030 + (zCD * C7014));
    gz[60] += ((-(0.5 * C88)) - (0.5 * C277)) + (C7030 + (xCD * C7061));
    const double C4332 = cnst431 + (xAB * C5676);
    const double C4340 = C5685 + (xAB * C5686);
    gy[55] += ((-(0.5 * C51)) - (0.5 * C240)) + (C4340 + (yCD * C4332));
    gy[57] += ((-(0.5 * C65)) - (0.5 * C254)) + (C4340 + (xCD * C4356));
    const double C1704 = C3100 + (yAB * C3015);
    gx[68] += ((-(0.5 * C140)) - (0.5 * C329)) + (C1704 + (zCD * C1689));
    gx[70] += ((-(0.5 * C154)) - (0.5 * C343)) + (C1704 + (yCD * C1712));
    const double C7091 = C8455 + (yAB * C8368);
    gz[64] += ((-(0.5 * C116)) - (0.5 * C305)) + (C7091 + (yCD * C7083));
    gz[66] += ((-(0.5 * C130)) - (0.5 * C319)) + (C7091 + (xCD * C7107));
    const double C231 = ((xAB * C2688) + cnst3364) + (xCD * C1389);
    const double cnst5271 =
        (((3 * C2438) * cnst1) - (((C9295 * be) + (C2437 * C17827)) * cnst7)) +
        C17722;
    const double cnst5285 = ((C22938 - ((C9333 * C17720) * cnst3)) - C22939) -
                            ((C18643 * C22847) * cnst2);
    const double C9301 =
        ((4 * C17722) - (((C11440 * be) + (C9333 * C17827)) * cnst7)) -
        (((cnst5285 + (4 * C23017)) * p) * cnst7);
    const double C40 =
        (((cnst5271 - ((C9301 * p) * cnst7)) + C2423) + (xAB * C2427)) +
        (xCD * C1182);
    gx[108] += (cnst3070 * C40) - (cnst3070 * C231);
    gx[67] += ((-(0.5 * C133)) - (0.5 * C322)) +
              ((cnst790 + (yAB * C3004)) + (yCD * C1689));
    const double C4440 = (yAB * C5726) + cnst3436;
    gy[68] += ((-(0.5 * C142)) - (0.5 * C331)) + (C4440 + (zCD * C4425));
    gy[70] += ((-(0.5 * C156)) - (0.5 * C345)) + (C4440 + (yCD * C4448));
    gz[67] += ((-(0.5 * C137)) - (0.5 * C326)) +
              ((C8482 + (yAB * C8398)) + (yCD * C7107));
    const double C135 = ((yAB * C5212) + cnst3325) + (yCD * C4011);
    const double cnst5339 = ((C22945 - ((C13004 * C17724) * cnst3)) - C22946) -
                            ((C20364 * C22851) * cnst2);
    const double C13019 =
        ((4 * C17900) - (((C14590 * be) + (C13004 * C17828)) * cnst7)) -
        (((cnst5339 + (4 * C23037)) * p) * cnst7);
    const double C5548 =
        (((3 * cnst3659) - ((cnst3533 + (C5539 * C17828)) * cnst7)) + C17900) -
        ((C13019 * p) * cnst7);
    const double C324 = ((C5548 + C2739) + (yAB * C5464)) + (yCD * C4218);
    gy[121] += (cnst3070 * C135) - (cnst3070 * C324);
    gz[62] += ((-(0.5 * C102)) - (0.5 * C291)) +
              ((C8427 + (xAB * C8428)) + (zCD * C7061));
    gy[58] += ((-(0.5 * C72)) - (0.5 * C261)) +
              ((cnst790 + (xAB * C5716)) + (yCD * C4356));
    const double C4348 = C5695 + (xAB * C5696);
    gy[56] += ((-(0.5 * C58)) - (0.5 * C247)) + (C4348 + (zCD * C4332));
    gy[60] += ((-(0.5 * C86)) - (0.5 * C275)) + (C4348 + (xCD * C4379));
    const double C7022 = C8367 + (xAB * C8368);
    gz[55] += ((-(0.5 * C53)) - (0.5 * C242)) + (C7022 + (yCD * C7014));
    gz[57] += ((-(0.5 * C67)) - (0.5 * C256)) + (C7022 + (xCD * C7038));
    const double C1596 = (xAB * C2960) + cnst3375;
    const double C1604 = (xAB * C2971) + cnst3965;
    gx[55] += ((-(0.5 * C49)) - (0.5 * C238)) + (C1604 + (yCD * C1596));
    gx[57] += ((-(0.5 * C63)) - (0.5 * C252)) + (C1604 + (xCD * C1620));
    gy[54] += ((-(0.5 * C44)) - (0.5 * C233)) +
              ((cnst976 + (xAB * C5666)) + (xCD * C4332));
    const double C1612 = (xAB * C2982) + cnst3420;
    gx[56] += ((-(0.5 * C56)) - (0.5 * C245)) + (C1612 + (zCD * C1596));
    gx[60] += ((-(0.5 * C84)) - (0.5 * C273)) + (C1612 + (xCD * C1643));
    gz[54] += ((-(0.5 * C46)) - (0.5 * C235)) +
              ((C8347 + (xAB * C8348)) + (xCD * C7014));
    gy[67] += ((-(0.5 * C135)) - (0.5 * C324)) +
              (((yAB * C5716) + cnst3318) + (yCD * C4425));
    gx[54] += ((-(0.5 * C40)) - (0.5 * C231)) +
              (((xAB * C2949) + cnst3385) + (xCD * C1596));
}
