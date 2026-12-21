/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2000_1(const double ae,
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
    const double p = ae + be;
    const double q = ce + de;
    const double C112 = p + q;
    const double C722 = C112 * p;
    const double cnst1 = 1 / C722;
    const double C111 = p * q;
    const double cnst2 = 1 / p;
    const double cnst6 = 1 / q;
    const double C715 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst6);
    const double C733 = C715 * C111;
    const double C717 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst6);
    const double C734 = C717 * C111;
    const double cnst16 = 1 / (C111 * (std::sqrt(C112)));
    const double C723 = std::pow(Pi, 2.5);
    const double C741 = 4 * C723;
    const double xAB = xA - xB;
    const double C725 = bs[2];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst23 =
        -(((ce * de) * cnst6) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst23);
    const double C719 = ae * be;
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C719 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C754 = kcd * (kab * C719);
    const double C765 = C725 * C754;
    const double C711 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst6);
    const double C740 = kcd * (kab * C111);
    const double C766 = ((bs[3]) * C740) * ae;
    const double C229 =
        -(((((xAB * C765) * cnst2) + ((C711 * C766) * cnst1)) * C741) * cnst16);
    const double C716 = be * zAB;
    const double C720 = bs[1];
    const double C763 = C720 * C754;
    const double C764 = (C725 * C740) * ae;
    const double C119 =
        -(((((xAB * C763) * cnst2) + ((C711 * C764) * cnst1)) * C741) * cnst16);
    const double C524 = -(((C119 * C716) * cnst2) + ((C229 * C734) * cnst1));
    const double C714 = be * yAB;
    const double C718 = bs[0];
    const double C761 = C718 * C754;
    const double C762 = (C720 * C740) * ae;
    const double C118 =
        -(((((xAB * C761) * cnst2) + ((C711 * C762) * cnst1)) * C741) * cnst16);
    const double C713 = 2 * p;
    const double cnst66 = 1 / (p * C722);
    const double C709 = ae * C111;
    const double C708 = be * xAB;
    const double cnst67 = 2 * ((C723 * kab) * kcd);
    const double C210 = (cnst67 * C720) * cnst16;
    const double cnst71 = 1 / C112;
    const double C843 = C711 * q;
    const double C225 = (cnst67 * C725) * cnst16;
    const double cnst77 =
        ((-(((C210 * C708) * cnst2) + ((C225 * C843) * cnst71))) * C709) *
        cnst66;
    const double C732 = C713 * cnst77;
    const double C523 = -(((C118 * C716) * cnst2) + (C717 * C732));
    const double res0 =
        cnst0 * (-(((C523 * C714) * cnst2) + ((C524 * C733) * cnst1)));
    gx[1] += res0;
    gy[3] += res0;
    gz[0] += res0;
    const double C209 = (cnst67 * C718) * cnst16;
    const double C845 = C717 * q;
    const double cnst88 = ((C209 * C716) * cnst2) + ((C210 * C845) * cnst71);
    const double cnst89 = 1 / C713;
    const double C521 =
        -(((((zAB * C761) * cnst2) + ((C717 * C762) * cnst1)) * C741) * cnst16);
    const double C749 =
        ((-(((C210 * C716) * cnst2) + ((C225 * C845) * cnst71))) * C709) *
        cnst66;
    const double C744 = C713 * C749;
    const double C768 = (C521 - C744) * cnst89;
    const double C731 = C711 * C111;
    const double C46 =
        C768 - (((C523 * C708) * cnst2) + ((C524 * C731) * cnst1));
    gx[3] += cnst0 * (cnst88 + C46);
    const double cnst111 = ((C209 * C708) * cnst2) + ((C210 * C843) * cnst71);
    const double C760 = (C118 - C732) * cnst89;
    const double C56 =
        C760 - (((C523 * C716) * cnst2) + ((C524 * C734) * cnst1));
    gz[3] += cnst0 * (cnst111 + C56);
    const double C844 = C715 * q;
    const double cnst121 = ((C209 * C714) * cnst2) + ((C210 * C844) * cnst71);
    const double C322 =
        -(((((yAB * C761) * cnst2) + ((C715 * C762) * cnst1)) * C741) * cnst16);
    const double C747 =
        ((-(((C210 * C714) * cnst2) + ((C225 * C844) * cnst71))) * C709) *
        cnst66;
    const double C743 = C713 * C747;
    const double C767 = (C322 - C743) * cnst89;
    const double C325 = -(((C119 * C714) * cnst2) + ((C229 * C733) * cnst1));
    const double C324 = -(((C118 * C714) * cnst2) + (C715 * C732));
    const double C44 =
        C767 - (((C324 * C708) * cnst2) + ((C325 * C731) * cnst1));
    gx[0] += cnst0 * (cnst121 + C44);
    const double C49 =
        C760 - (((C324 * C714) * cnst2) + ((C325 * C733) * cnst1));
    gy[0] += cnst0 * (cnst111 + C49);
    const double cnst153 = 0.5 * cnst0;
    const double C442 =
        -(((((yAB * C765) * cnst2) + ((C715 * C766) * cnst1)) * C741) * cnst16);
    const double C323 =
        -(((((yAB * C763) * cnst2) + ((C715 * C764) * cnst1)) * C741) * cnst16);
    const double C540 = -(((C323 * C716) * cnst2) + ((C442 * C734) * cnst1));
    const double C539 = -(((C322 * C716) * cnst2) + (C717 * C743));
    const double C53 =
        C768 - (((C539 * C714) * cnst2) + ((C540 * C733) * cnst1));
    gz[4] += (cnst153 * C46) - (cnst153 * C53);
    gy[1] += cnst0 * (cnst88 + C53);
    const double C58 =
        C767 - (((C539 * C716) * cnst2) + ((C540 * C734) * cnst1));
    gz[1] += cnst0 * (cnst121 + C58);
    const double C641 =
        -(((((zAB * C765) * cnst2) + ((C717 * C766) * cnst1)) * C741) * cnst16);
    const double C753 = (C225 * C709) * cnst66;
    const double C729 = (ae * cnst2) - 1;
    const double C752 = C729 * C210;
    const double C522 =
        -(((((zAB * C763) * cnst2) + ((C717 * C764) * cnst1)) * C741) * cnst16);
    const double cnst209 =
        (((C752 - ((C522 * C716) * cnst2)) - C753) - ((C641 * C734) * cnst1)) *
        C734;
    const double C751 = (C210 * C709) * cnst66;
    const double C750 = C729 * C209;
    const double cnst217 =
        ((((C750 - ((C521 * C716) * cnst2)) - C751) - (C717 * C744)) * C716) *
        cnst2;
    gz[2] +=
        ((-(0.5 * C46)) - (0.5 * C53)) +
        (((((C729 * (-cnst88)) - cnst217) - C749) - (cnst209 * cnst1)) + C768);
    const double cnst232 =
        (((C752 - ((C119 * C708) * cnst2)) - C753) - ((C229 * C731) * cnst1)) *
        C731;
    const double cnst241 =
        ((((C750 - ((C118 * C708) * cnst2)) - C751) - (C711 * C732)) * C708) *
        cnst2;
    const double C40 =
        ((((C729 * (-cnst111)) - cnst241) - cnst77) - (cnst232 * cnst1)) + C760;
    gx[4] += (cnst153 * C40) - (cnst153 * C49);
    const double cnst253 =
        (((C752 - ((C323 * C714) * cnst2)) - C753) - ((C442 * C733) * cnst1)) *
        C733;
    const double cnst261 =
        ((((C750 - ((C322 * C714) * cnst2)) - C751) - (C715 * C743)) * C714) *
        cnst2;
    const double C51 =
        ((((C729 * (-cnst121)) - cnst261) - C747) - (cnst253 * cnst1)) + C767;
    gy[4] += (cnst153 * C44) - (cnst153 * C51);
    gy[2] += ((-(0.5 * C44)) - (0.5 * C51)) + C58;
    gx[2] += ((-(0.5 * C40)) - (0.5 * C49)) + C56;
}
