/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2111_1_1(const double ae,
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
    const double xAB = xA - xB;
    const double q = ce + de;
    const double cnst1 = 1 / (2 * q);
    const double p = ae + be;
    const double C18131 = p + q;
    const double C22807 = C18131 * p;
    const double cnst2 = 1 / C22807;
    const double C18130 = p * q;
    const double cnst3 = 1 / p;
    const double cnst7 = 1 / q;
    const double C22797 =
        (((ae * yA) + (be * yB)) * cnst3) - (((ce * yC) + (de * yD)) * cnst7);
    const double C22851 = C22797 * C18130;
    const double cnst11 = 1 / (C18130 * (std::sqrt(C18131)));
    const double C22808 = std::pow(Pi, 2.5);
    const double C22866 = 4 * C22808;
    const double C22805 = bs[1];
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst18 =
        -(((ce * de) * cnst7) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst18);
    const double C22804 = ae * be;
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C22804 * cnst3) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C22941 = kcd * (kab * C22804);
    const double C23021 = C22805 * C22941;
    const double C22793 =
        (((ae * xA) + (be * xB)) * cnst3) - (((ce * xC) + (de * xD)) * cnst7);
    const double C22813 = bs[2];
    const double C22865 = kcd * (kab * C18130);
    const double C23022 = (C22813 * C22865) * ae;
    const double cnst37 =
        ((((xAB * C23021) * cnst3) + ((C22793 * C23022) * cnst2)) * C22866) *
        cnst11;
    const double C18152 = -cnst37;
    const double C17724 = be * yAB;
    const double C22803 = bs[0];
    const double C23015 = C22803 * C22941;
    const double C23016 = (C22805 * C22865) * ae;
    const double cnst46 =
        ((((xAB * C23015) * cnst3) + ((C22793 * C23016) * cnst2)) * C22866) *
        cnst11;
    const double C11459 = -cnst46;
    const double C12195 =
        -(((C11459 * C17724) * cnst3) + ((C18152 * C22851) * cnst2));
    const double C17732 = be * zAB;
    const double C17831 = C17732 + (de * zCD);
    const double C22799 =
        (((ae * zA) + (be * zB)) * cnst3) - (((ce * zC) + (de * zD)) * cnst7);
    const double C22852 = C22799 * C18130;
    const double C14989 =
        -(((C11459 * C17732) * cnst3) + ((C18152 * C22852) * cnst2));
    const double C23024 = C22813 * C22941;
    const double C22816 = bs[3];
    const double C23025 = (C22816 * C22865) * ae;
    const double cnst69 =
        ((((xAB * C23024) * cnst3) + ((C22793 * C23025) * cnst2)) * C22866) *
        cnst11;
    const double C18965 = -cnst69;
    const double C21261 =
        -(((C18152 * C17732) * cnst3) + ((C18965 * C22852) * cnst2));
    const double cnst76 = (C21261 * C18130) * cnst2;
    const double C15226 = -(((C14989 * C17724) * cnst3) + (C22797 * cnst76));
    const double C18002 = C15226 * cnst7;
    const double C17720 = be * xAB;
    const double cnst81 = 2 * ((C22808 * kab) * kcd);
    const double C18180 = (cnst81 * C22803) * cnst11;
    const double cnst85 = 1 / C18131;
    const double C18181 = (cnst81 * C22805) * cnst11;
    const double C24413 = (C18181 * q) * cnst85;
    const double cnst88 = ((C18180 * C17720) * cnst3) + (C22793 * C24413);
    const double C11455 = -cnst88;
    const double C18977 = (cnst81 * C22813) * cnst11;
    const double C24418 = (C18977 * q) * cnst85;
    const double C18148 = -(((C18181 * C17720) * cnst3) + (C22793 * C24418));
    const double cnst95 = (C18148 * q) * cnst85;
    const double cnst97 = (C11455 - cnst95) * cnst3;
    const double C23013 = ae * cnst97;
    const double C10405 =
        C23013 - (((C14989 * C17732) * cnst3) + (C22799 * cnst76));
    const double C22795 = 2 * p;
    const double cnst104 = 1 / (p * C22807);
    const double C22791 = ae * C18130;
    const double cnst105 = 1 / C22795;
    const double C24436 = (C18181 - C24418) * cnst105;
    const double C18300 = -(((C18181 * C17732) * cnst3) + (C22799 * C24418));
    const double C19368 = (cnst81 * C22816) * cnst11;
    const double C24423 = (C19368 * q) * cnst85;
    const double C20730 = -(((C18977 * C17732) * cnst3) + (C22799 * C24423));
    const double cnst118 = (C20730 * q) * cnst85;
    const double C18493 =
        C24436 - (((C18300 * C17732) * cnst3) + (C22799 * cnst118));
    const double C24438 = (C18977 - C24423) * cnst105;
    const double C22818 = bs[4];
    const double C19562 = (cnst81 * C22818) * cnst11;
    t[0] = cnst0;
    t[1] = zCD;
    t[2] = xAB;
    t[3] = q;
    t[4] = cnst1;
    t[5] = p;
    t[6] = cnst2;
    t[7] = C18130;
    t[8] = cnst3;
    t[9] = cnst7;
    t[10] = C22797;
    t[11] = C22851;
    t[12] = cnst11;
    t[13] = C22866;
    t[14] = xCD;
    t[15] = yCD;
    t[16] = zAB;
    t[17] = yAB;
    t[18] = C22941;
    t[19] = C23021;
    t[20] = C22793;
    t[21] = C22865;
    t[22] = C23022;
    t[23] = C18152;
    t[24] = C17724;
    t[25] = C23015;
    t[26] = C23016;
    t[27] = C11459;
    t[28] = C12195;
    t[29] = C17732;
    t[30] = C17831;
    t[31] = C22799;
    t[32] = C22852;
    t[33] = C14989;
    t[34] = C23024;
    t[35] = C22816;
    t[36] = C23025;
    t[37] = C18965;
    t[38] = C21261;
    t[39] = cnst76;
    t[40] = C15226;
    t[41] = C18002;
    t[42] = C17720;
    t[43] = cnst81;
    t[44] = C18180;
    t[45] = cnst85;
    t[46] = C18181;
    t[47] = C24413;
    t[48] = cnst88;
    t[49] = C11455;
    t[50] = C18977;
    t[51] = C24418;
    t[52] = C18148;
    t[53] = cnst95;
    t[54] = cnst97;
    t[55] = C23013;
    t[56] = C10405;
    t[57] = C22795;
    t[58] = cnst104;
    t[59] = C22791;
    t[60] = cnst105;
    t[61] = C24436;
    t[62] = C18300;
    t[63] = C19368;
    t[64] = C24423;
    t[65] = C20730;
    t[66] = cnst118;
    t[67] = C18493;
    t[68] = C24438;
    t[69] = C22818;
    t[70] = C19562;
}
