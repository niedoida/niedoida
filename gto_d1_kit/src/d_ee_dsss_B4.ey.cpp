/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2000_2(const double ae,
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
    const double C723 = C112 * p;
    const double cnst1 = 1 / C723;
    const double C111 = p * q;
    const double cnst2 = 1 / p;
    const double cnst6 = 1 / q;
    const double C714 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst6);
    const double C735 = C714 * C111;
    const double C716 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst6);
    const double C736 = C716 * C111;
    const double cnst16 = 1 / (C111 * (std::sqrt(C112)));
    const double C726 = std::pow(Pi, 2.5);
    const double C747 = 4 * C726;
    const double xAB = xA - xB;
    const double C728 = bs[2];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst23 =
        -(((ce * de) * cnst6) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst23);
    const double C725 = ae * be;
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C725 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C757 = kcd * (kab * C725);
    const double C766 = C728 * C757;
    const double C710 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst6);
    const double C708 = C111 * be;
    const double C756 = kcd * (kab * C708);
    const double C765 = (bs[3]) * C756;
    const double C229 =
        -(((((C710 * C765) * cnst1) - ((xAB * C766) * cnst2)) * C747) * cnst16);
    const double C715 = be * zAB;
    const double C721 = bs[1];
    const double C764 = C721 * C757;
    const double C763 = C728 * C756;
    const double C119 =
        -(((((C710 * C763) * cnst1) - ((xAB * C764) * cnst2)) * C747) * cnst16);
    const double C151 = -(((C119 * C715) * cnst2) + ((C229 * C736) * cnst1));
    const double C713 = be * yAB;
    const double C724 = bs[0];
    const double C762 = C724 * C757;
    const double C761 = C721 * C756;
    const double C118 =
        -(((((C710 * C761) * cnst1) - ((xAB * C762) * cnst2)) * C747) * cnst16);
    const double C734 = (C119 * C111) * cnst1;
    const double C150 = -(((C118 * C715) * cnst2) + (C716 * C734));
    gx[1] += cnst0 * (-(((C150 * C713) * cnst2) + ((C151 * C735) * cnst1)));
    const double C733 = C710 * C111;
    const double C442 =
        -(((((C714 * C765) * cnst1) - ((yAB * C766) * cnst2)) * C747) * cnst16);
    const double C323 =
        -(((((C714 * C763) * cnst1) - ((yAB * C764) * cnst2)) * C747) * cnst16);
    const double C357 = -(((C323 * C715) * cnst2) + ((C442 * C736) * cnst1));
    const double C707 = be * xAB;
    const double C322 =
        -(((((C714 * C761) * cnst1) - ((yAB * C762) * cnst2)) * C747) * cnst16);
    const double C749 = (C323 * C111) * cnst1;
    const double C356 = -(((C322 * C715) * cnst2) + (C716 * C749));
    gy[3] += cnst0 * (-(((C356 * C707) * cnst2) + ((C357 * C733) * cnst1)));
    const double C641 =
        -(((((C716 * C765) * cnst1) - ((zAB * C766) * cnst2)) * C747) * cnst16);
    const double C522 =
        -(((((C716 * C763) * cnst1) - ((zAB * C764) * cnst2)) * C747) * cnst16);
    const double C540 = -(((C522 * C713) * cnst2) + ((C641 * C735) * cnst1));
    const double C521 =
        -(((((C716 * C761) * cnst1) - ((zAB * C762) * cnst2)) * C747) * cnst16);
    const double C750 = (C522 * C111) * cnst1;
    const double C539 = -(((C521 * C713) * cnst2) + (C714 * C750));
    gz[0] += cnst0 * (-(((C539 * C707) * cnst2) + ((C540 * C733) * cnst1)));
    const double cnst143 = 1 / (p * C723);
    const double cnst144 = 2 * ((C726 * kab) * kcd);
    const double C225 = (cnst144 * C728) * cnst16;
    const double C755 = (C225 * C708) * cnst143;
    const double C210 = (cnst144 * C721) * cnst16;
    const double C743 = (C210 * be) * cnst2;
    const double C341 =
        ((C743 - ((C323 * C713) * cnst2)) - C755) - ((C442 * C735) * cnst1);
    const double C754 = (C210 * C708) * cnst143;
    const double C741 = (((cnst144 * C724) * cnst16) * be) * cnst2;
    const double C340 =
        ((C741 - ((C322 * C713) * cnst2)) - C754) - (C714 * C749);
    gy[0] += cnst0 * (-(((C340 * C707) * cnst2) + ((C341 * C733) * cnst1)));
    const double C556 =
        ((C743 - ((C522 * C715) * cnst2)) - C755) - ((C641 * C736) * cnst1);
    const double C555 =
        ((C741 - ((C521 * C715) * cnst2)) - C754) - (C716 * C750);
    gz[3] += cnst0 * (-(((C555 * C707) * cnst2) + ((C556 * C733) * cnst1)));
    gz[1] += cnst0 * (-(((C555 * C713) * cnst2) + ((C556 * C735) * cnst1)));
    const double cnst185 = 1 / C112;
    const double C845 = C716 * q;
    const double C753 =
        ((-((zAB * C743) + ((C225 * C845) * cnst185))) * C708) * cnst143;
    const double C739 =
        ((-((zAB * C741) + ((C210 * C845) * cnst185))) * be) * cnst2;
    gx[3] += cnst0 * (((C739 - ((C150 * C707) * cnst2)) - C753) -
                      ((C151 * C733) * cnst1));
    const double C135 = -(((C119 * C713) * cnst2) + ((C229 * C735) * cnst1));
    const double C844 = C714 * q;
    const double C752 =
        ((-((yAB * C743) + ((C225 * C844) * cnst185))) * C708) * cnst143;
    const double C737 =
        ((-((yAB * C741) + ((C210 * C844) * cnst185))) * be) * cnst2;
    const double C134 = -(((C118 * C713) * cnst2) + (C714 * C734));
    gx[0] += cnst0 * (((C737 - ((C134 * C707) * cnst2)) - C752) -
                      ((C135 * C733) * cnst1));
    gy[1] += cnst0 * (((C739 - ((C356 * C713) * cnst2)) - C753) -
                      ((C357 * C735) * cnst1));
    const double cnst227 = 0.5 * cnst0;
    const double cnst228 = 1 / (2 * p);
    const double C768 = (C521 - C750) * cnst228;
    const double C53 =
        C768 - (((C539 * C713) * cnst2) + ((C540 * C735) * cnst1));
    const double cnst241 =
        ((-(((C522 * C707) * cnst2) + ((C641 * C733) * cnst1))) * C733) * cnst1;
    const double cnst248 =
        (((-(((C521 * C707) * cnst2) + (C710 * C750))) * C707) * cnst2) +
        cnst241;
    const double C46 = C768 - cnst248;
    gz[4] += (cnst227 * C46) - (cnst227 * C53);
    const double C60 =
        (((C739 - ((C555 * C715) * cnst2)) - C753) - ((C556 * C736) * cnst1)) +
        C768;
    gz[2] += ((-(0.5 * C46)) - (0.5 * C53)) + C60;
    const double C760 = (C118 - C734) * cnst228;
    const double C49 =
        C760 - (((C134 * C713) * cnst2) + ((C135 * C735) * cnst1));
    const double cnst273 =
        (((C743 - ((C119 * C707) * cnst2)) - C755) - ((C229 * C733) * cnst1)) *
        C733;
    const double C843 = C710 * q;
    const double cnst293 =
        ((((C741 - ((C118 * C707) * cnst2)) - C754) - (C710 * C734)) * C707) *
        cnst2;
    const double cnst294 =
        (((-((xAB * C741) + ((C210 * C843) * cnst185))) * be) * cnst2) -
        cnst293;
    const double cnst295 =
        cnst294 -
        (((-((xAB * C743) + ((C225 * C843) * cnst185))) * C708) * cnst143);
    const double C40 = (cnst295 - (cnst273 * cnst1)) + C760;
    gx[4] += (cnst227 * C40) - (cnst227 * C49);
    const double C767 = (C322 - C749) * cnst228;
    const double cnst304 =
        ((-(((C323 * C707) * cnst2) + ((C442 * C733) * cnst1))) * C733) * cnst1;
    const double cnst311 =
        (((-(((C322 * C707) * cnst2) + (C710 * C749))) * C707) * cnst2) +
        cnst304;
    const double C44 = C767 - cnst311;
    const double C51 =
        (((C737 - ((C340 * C713) * cnst2)) - C752) - ((C341 * C735) * cnst1)) +
        C767;
    gy[4] += (cnst227 * C44) - (cnst227 * C51);
    gy[2] += ((-(0.5 * C44)) - (0.5 * C51)) +
             (C767 - (((C356 * C715) * cnst2) + ((C357 * C736) * cnst1)));
    gx[2] += ((-(0.5 * C40)) - (0.5 * C49)) +
             (C760 - (((C150 * C715) * cnst2) + ((C151 * C736) * cnst1)));
}
