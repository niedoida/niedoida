/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1100_1(const double ae,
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
    const double xAB = xA - xB;
    const double p = ae + be;
    const double cnst0 = 1 / p;
    const double zAB = zA - zB;
    const double C965 = be * zAB;
    const double q = ce + de;
    const double C371 = p * q;
    const double C372 = p + q;
    const double cnst1 = 1 / (C371 * (std::sqrt(C372)));
    const double C972 = std::pow(Pi, 2.5);
    const double C990 = 4 * C972;
    const double C967 = bs[0];
    const double cnst3 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst9 =
        -(((ce * de) * cnst3) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst9);
    const double C968 = ae * be;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C968 * cnst0) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C1003 = kcd * (kab * C968);
    const double C1010 = C967 * C1003;
    const double C971 = C372 * p;
    const double cnst18 = 1 / C971;
    const double C960 =
        (((ae * xA) + (be * xB)) * cnst0) - (((ce * xC) + (de * xD)) * cnst3);
    const double C969 = bs[1];
    const double C989 = kcd * (kab * C371);
    const double C1011 = (C969 * C989) * ae;
    const double C377 = -(
        ((((xAB * C1010) * cnst0) + ((C960 * C1011) * cnst18)) * C990) * cnst1);
    const double C966 =
        (((ae * zA) + (be * zB)) * cnst0) - (((ce * zC) + (de * zD)) * cnst3);
    const double C962 = 2 * p;
    const double cnst38 = 1 / (p * C971);
    const double C958 = ae * C371;
    const double C957 = be * xAB;
    const double cnst39 = 2 * ((C972 * kab) * kcd);
    const double C391 = (cnst39 * C969) * cnst1;
    const double cnst43 = 1 / C372;
    const double C1092 = C960 * q;
    const double C974 = bs[2];
    const double C508 = (cnst39 * C974) * cnst1;
    const double cnst49 =
        ((-(((C391 * C957) * cnst0) + ((C508 * C1092) * cnst43))) * C958) *
        cnst38;
    const double C981 = C962 * cnst49;
    const double C271 = -(((C377 * C965) * cnst0) + (C966 * C981));
    const double cnst53 = 1 / C962;
    const double C773 = -(
        ((((zAB * C1010) * cnst0) + ((C966 * C1011) * cnst18)) * C990) * cnst1);
    const double C1094 = C966 * q;
    const double C1000 =
        ((-(((C391 * C965) * cnst0) + ((C508 * C1094) * cnst43))) * C958) *
        cnst38;
    const double C993 = C962 * C1000;
    const double C1017 = (C773 - C993) * cnst53;
    const double C980 = C960 * C371;
    const double C986 = C966 * C371;
    const double C1014 = C974 * C1003;
    const double C1015 = ((bs[3]) * C989) * ae;
    const double C512 = -(
        ((((xAB * C1014) * cnst0) + ((C960 * C1015) * cnst18)) * C990) * cnst1);
    const double C1012 = C969 * C1003;
    const double C1013 = (C974 * C989) * ae;
    const double C378 = -(
        ((((xAB * C1012) * cnst0) + ((C960 * C1013) * cnst18)) * C990) * cnst1);
    const double C775 = -(((C378 * C965) * cnst0) + ((C512 * C986) * cnst18));
    const double cnst90 =
        C1017 - (((C271 * C957) * cnst0) + ((C775 * C980) * cnst18));
    const double C84 = cnst90 + (xAB * C271);
    gz[0] += C84;
    gx[6] += C84;
    const double C963 = be * yAB;
    const double C964 =
        (((ae * yA) + (be * yB)) * cnst0) - (((ce * yC) + (de * yD)) * cnst3);
    const double C193 = -(((C377 * C963) * cnst0) + (C964 * C981));
    const double C985 = C964 * C371;
    const double C280 = -(((C271 * C963) * cnst0) + ((C775 * C985) * cnst18));
    const double C58 = C280 + (zAB * C193);
    gx[5] += C58;
    gy[2] += C58;
    const double C53 = C280 + (yAB * C271);
    gx[7] += C53;
    gz[1] += C53;
    const double C577 = -(
        ((((yAB * C1010) * cnst0) + ((C964 * C1011) * cnst18)) * C990) * cnst1);
    const double C1093 = C964 * q;
    const double C998 =
        ((-(((C391 * C963) * cnst0) + ((C508 * C1093) * cnst43))) * C958) *
        cnst38;
    const double C992 = C962 * C998;
    const double C298 = -(((C577 * C965) * cnst0) + (C966 * C992));
    const double C67 = C280 + (xAB * C298);
    gy[6] += C67;
    gz[3] += C67;
    const double C1009 = (C377 - C981) * cnst53;
    const double cnst131 =
        C1009 - (((C271 * C965) * cnst0) + ((C775 * C986) * cnst18));
    const double C60 = cnst131 + (zAB * C271);
    gx[8] += C60;
    gz[2] += C60;
    const double C1016 = (C577 - C992) * cnst53;
    const double C579 = -(((C378 * C963) * cnst0) + ((C512 * C985) * cnst18));
    const double cnst143 =
        C1016 - (((C193 * C957) * cnst0) + ((C579 * C980) * cnst18));
    const double C63 = cnst143 + (xAB * C193);
    gy[0] += C63;
    gx[3] += C63;
    const double cnst150 =
        C1009 - (((C193 * C963) * cnst0) + ((C579 * C985) * cnst18));
    const double C51 = cnst150 + (yAB * C193);
    gx[4] += C51;
    gy[1] += C51;
    const double C722 = -(
        ((((yAB * C1014) * cnst0) + ((C964 * C1015) * cnst18)) * C990) * cnst1);
    const double C578 = -(
        ((((yAB * C1012) * cnst0) + ((C964 * C1013) * cnst18)) * C990) * cnst1);
    const double C804 = -(((C578 * C965) * cnst0) + ((C722 * C986) * cnst18));
    const double cnst176 =
        C1017 - (((C298 * C963) * cnst0) + ((C804 * C985) * cnst18));
    const double C93 = cnst176 + (yAB * C298);
    gz[4] += C93;
    gy[7] += C93;
    const double cnst183 =
        C1016 - (((C298 * C965) * cnst0) + ((C804 * C986) * cnst18));
    const double C81 = cnst183 + (zAB * C298);
    gy[8] += C81;
    gz[5] += C81;
    const double C996 = (C391 * C958) * cnst38;
    const double C978 = (ae * cnst0) - 1;
    const double C390 = (cnst39 * C967) * cnst1;
    const double C995 = C978 * C390;
    const double C113 =
        ((C995 - ((C377 * C957) * cnst0)) - C996) - (C960 * C981);
    const double cnst195 = ((C390 * C965) * cnst0) + ((C391 * C1094) * cnst43);
    gx[2] += (cnst195 + cnst90) + (zAB * C113);
    const double C324 =
        ((C995 - ((C773 * C965) * cnst0)) - C996) - (C966 * C993);
    const double C109 = -(((C390 * C957) * cnst0) + ((C391 * C1092) * cnst43));
    gz[6] += (xAB * C324) - (C109 - cnst131);
    const double cnst213 = ((C390 * C963) * cnst0) + ((C391 * C1093) * cnst43);
    gx[1] += (cnst213 + cnst143) + (yAB * C113);
    const double C220 =
        ((C995 - ((C577 * C963) * cnst0)) - C996) - (C964 * C992);
    gy[3] += (xAB * C220) - (C109 - cnst150);
    gy[5] += (cnst195 + cnst176) + (zAB * C220);
    const double C138 = -cnst213;
    gz[7] += (yAB * C324) - (C138 - cnst183);
    const double C1002 = (C508 * C958) * cnst38;
    const double C1001 = C978 * C391;
    const double cnst231 = (((C1001 - ((C378 * C957) * cnst0)) - C1002) -
                            ((C512 * C980) * cnst18)) *
                           C980;
    const double cnst238 =
        (((C978 * C109) - ((C113 * C957) * cnst0)) - cnst49) -
        (cnst231 * cnst18);
    gx[0] += ((cnst238 + C1009) + C109) + (xAB * C113);
    const double cnst247 = (((C1001 - ((C578 * C963) * cnst0)) - C1002) -
                            ((C722 * C985) * cnst18)) *
                           C985;
    const double cnst253 =
        (((C978 * C138) - ((C220 * C963) * cnst0)) - C998) - (cnst247 * cnst18);
    gy[4] += ((cnst253 + C1016) + C138) + (yAB * C220);
    const double C165 = -cnst195;
    const double C918 = -(
        ((((zAB * C1014) * cnst0) + ((C966 * C1015) * cnst18)) * C990) * cnst1);
    const double C774 = -(
        ((((zAB * C1012) * cnst0) + ((C966 * C1013) * cnst18)) * C990) * cnst1);
    const double cnst276 = (((C1001 - ((C774 * C965) * cnst0)) - C1002) -
                            ((C918 * C986) * cnst18)) *
                           C986;
    const double cnst282 = (((C978 * C165) - ((C324 * C965) * cnst0)) - C1000) -
                           (cnst276 * cnst18);
    gz[8] += ((cnst282 + C1017) + C165) + (zAB * C324);
}
