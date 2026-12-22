/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2000_3(const double ae,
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
    const double C110 = p + q;
    const double cnst1 = 1 / (C110 * p);
    const double C109 = p * q;
    const double cnst2 = 1 / p;
    const double cnst6 = 1 / q;
    const double C670 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst6);
    const double C688 = C670 * C109;
    const double C674 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst6);
    const double C690 = C674 * C109;
    const double cnst16 = 1 / (C109 * (std::sqrt(C110)));
    const double C682 = std::pow(Pi, 2.5);
    const double C698 = 4 * C682;
    const double yCD = yC - yD;
    const double C684 = bs[2];
    const double C681 = ce * de;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double kcd = std::exp(
        (-((C681 * cnst6) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double zAB = zA - zB;
    const double xAB = xA - xB;
    const double yAB = yA - yB;
    const double cnst29 =
        -(((ae * be) * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst29);
    const double C708 = kcd * (kab * C681);
    const double C717 = C684 * C708;
    const double cnst32 = 1 / (q * C110);
    const double C667 = C109 * ce;
    const double C707 = kcd * (kab * C667);
    const double C716 = (bs[3]) * C707;
    const double C418 =
        ((((C674 * C716) * cnst32) - ((yCD * C717) * cnst6)) * C698) * cnst16;
    const double cnst39 = 1 / (C110 * C109);
    const double cnst40 = 2 * ((C682 * kab) * kcd);
    const double C213 = (cnst40 * C684) * cnst16;
    const double C706 = (C213 * C667) * cnst39;
    const double C673 = be * yAB;
    const double C677 = bs[1];
    const double C715 = C677 * C708;
    const double C714 = C684 * C707;
    const double C306 =
        ((((C674 * C714) * cnst32) - ((yCD * C715) * cnst6)) * C698) * cnst16;
    const double C323 =
        (C706 - ((C306 * C673) * cnst2)) - ((C418 * C690) * cnst1);
    const double C669 = be * xAB;
    const double C700 = (C306 * C109) * cnst1;
    const double C199 = (cnst40 * C677) * cnst16;
    const double C705 = (C199 * C667) * cnst39;
    const double C713 = (bs[0]) * C708;
    const double C712 = C677 * C707;
    const double C305 =
        ((((C674 * C712) * cnst32) - ((yCD * C713) * cnst6)) * C698) * cnst16;
    const double C322 = (C705 - ((C305 * C673) * cnst2)) - (C674 * C700);
    gy[0] += cnst0 * (-(((C322 * C669) * cnst2) + ((C323 * C688) * cnst1)));
    const double C676 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst6);
    const double C691 = C676 * C109;
    const double C605 =
        ((((C676 * C716) * cnst32) - ((zCD * C717) * cnst6)) * C698) * cnst16;
    const double C675 = be * zAB;
    const double C493 =
        ((((C676 * C714) * cnst32) - ((zCD * C715) * cnst6)) * C698) * cnst16;
    const double C525 =
        (C706 - ((C493 * C675) * cnst2)) - ((C605 * C691) * cnst1);
    const double C701 = (C493 * C109) * cnst1;
    const double C492 =
        ((((C676 * C712) * cnst32) - ((zCD * C713) * cnst6)) * C698) * cnst16;
    const double C524 = (C705 - ((C492 * C675) * cnst2)) - (C676 * C701);
    gz[3] += cnst0 * (-(((C524 * C669) * cnst2) + ((C525 * C688) * cnst1)));
    gz[1] += cnst0 * (-(((C524 * C673) * cnst2) + ((C525 * C690) * cnst1)));
    const double C217 =
        ((((C670 * C716) * cnst32) - ((xCD * C717) * cnst6)) * C698) * cnst16;
    const double C117 =
        ((((C670 * C714) * cnst32) - ((xCD * C715) * cnst6)) * C698) * cnst16;
    const double C147 = -(((C117 * C675) * cnst2) + ((C217 * C691) * cnst1));
    const double cnst129 = C199 * be;
    const double cnst132 = 1 / C110;
    const double C693 =
        (-(((cnst129 * zAB) * cnst2) + (((C213 * C676) * q) * cnst132))) * C667;
    const double C704 = C693 * cnst39;
    const double C116 =
        ((((C670 * C712) * cnst32) - ((xCD * C713) * cnst6)) * C698) * cnst16;
    const double C689 = (C117 * C109) * cnst1;
    const double C146 = -(((C116 * C675) * cnst2) + (C676 * C689));
    gx[3] +=
        cnst0 * ((C704 - ((C146 * C669) * cnst2)) - ((C147 * C688) * cnst1));
    gx[1] += cnst0 * (-(((C146 * C673) * cnst2) + ((C147 * C690) * cnst1)));
    const double C132 = -(((C117 * C673) * cnst2) + ((C217 * C690) * cnst1));
    const double C692 =
        (-(((cnst129 * yAB) * cnst2) + (((C213 * C674) * q) * cnst132))) * C667;
    const double C703 = C692 * cnst39;
    const double C131 = -(((C116 * C673) * cnst2) + (C674 * C689));
    gx[0] +=
        cnst0 * ((C703 - ((C131 * C669) * cnst2)) - ((C132 * C688) * cnst1));
    const double C338 = -(((C306 * C675) * cnst2) + ((C418 * C691) * cnst1));
    const double C337 = -(((C305 * C675) * cnst2) + (C676 * C700));
    gy[3] += cnst0 * (-(((C337 * C669) * cnst2) + ((C338 * C688) * cnst1)));
    gy[1] +=
        cnst0 * ((C704 - ((C337 * C673) * cnst2)) - ((C338 * C690) * cnst1));
    const double C510 = -(((C493 * C673) * cnst2) + ((C605 * C690) * cnst1));
    const double C509 = -(((C492 * C673) * cnst2) + (C674 * C701));
    gz[0] += cnst0 * (-(((C509 * C669) * cnst2) + ((C510 * C688) * cnst1)));
    const double cnst208 = 0.5 * cnst0;
    const double cnst209 = 1 / (2 * p);
    const double C719 = (C492 - C701) * cnst209;
    const double C53 =
        C719 - (((C509 * C673) * cnst2) + ((C510 * C690) * cnst1));
    const double cnst222 =
        ((-(((C493 * C669) * cnst2) + ((C605 * C688) * cnst1))) * C688) * cnst1;
    const double cnst229 =
        (((-(((C492 * C669) * cnst2) + (C670 * C701))) * C669) * cnst2) +
        cnst222;
    const double C46 = C719 - cnst229;
    gz[4] += (cnst208 * C46) - (cnst208 * C53);
    const double C711 = (C116 - C689) * cnst209;
    const double C49 =
        C711 - (((C131 * C673) * cnst2) + ((C132 * C690) * cnst1));
    const double cnst243 =
        (((C706 - ((C117 * C669) * cnst2)) - ((C217 * C688) * cnst1)) * C688) *
        cnst1;
    const double cnst250 =
        (-(((cnst129 * xAB) * cnst2) + (((C213 * C670) * q) * cnst132))) * C667;
    const double cnst258 =
        (cnst250 * cnst39) -
        ((((C705 - ((C116 * C669) * cnst2)) - (C670 * C689)) * C669) * cnst2);
    const double C40 = (cnst258 - cnst243) + C711;
    gx[4] += (cnst208 * C40) - (cnst208 * C49);
    const double C718 = (C305 - C700) * cnst209;
    const double cnst267 =
        ((-(((C306 * C669) * cnst2) + ((C418 * C688) * cnst1))) * C688) * cnst1;
    const double cnst274 =
        (((-(((C305 * C669) * cnst2) + (C670 * C700))) * C669) * cnst2) +
        cnst267;
    const double C44 = C718 - cnst274;
    const double C51 =
        ((C703 - ((C322 * C673) * cnst2)) - ((C323 * C690) * cnst1)) + C718;
    gy[4] += (cnst208 * C44) - (cnst208 * C51);
    gy[2] += ((-(0.5 * C44)) - (0.5 * C51)) +
             (C718 - (((C337 * C675) * cnst2) + ((C338 * C691) * cnst1)));
    gz[2] +=
        ((-(0.5 * C46)) - (0.5 * C53)) +
        (((C704 - ((C524 * C675) * cnst2)) - ((C525 * C691) * cnst1)) + C719);
    gx[2] += ((-(0.5 * C40)) - (0.5 * C49)) +
             (C711 - (((C146 * C675) * cnst2) + ((C147 * C691) * cnst1)));
}
