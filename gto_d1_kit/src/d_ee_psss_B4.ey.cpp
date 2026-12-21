/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1000_2(const double ae,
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
    const double p = ae + be;
    const double q = ce + de;
    const double C91 = p + q;
    const double C263 = p * C91;
    const double cnst0 = 1 / C263;
    const double C90 = p * q;
    const double cnst1 = 1 / p;
    const double cnst5 = 1 / q;
    const double C265 =
        (((ae * yA) + (be * yB)) * cnst1) - (((ce * yC) + (de * yD)) * cnst5);
    const double C280 = C265 * C90;
    const double cnst9 = 1 / (C90 * (std::sqrt(C91)));
    const double C273 = std::pow(Pi, 2.5);
    const double C284 = 4 * C273;
    const double xAB = xA - xB;
    const double C268 = bs[1];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst16 =
        -(((ce * de) * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst16);
    const double C272 = ae * be;
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C272 * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C288 = kcd * (kab * C272);
    const double C292 = C268 * C288;
    const double C262 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst5);
    const double C260 = C90 * be;
    const double C287 = kcd * (kab * C260);
    const double C291 = (bs[2]) * C287;
    const double C95 =
        -(((((C262 * C291) * cnst0) - ((xAB * C292) * cnst1)) * C284) * cnst9);
    const double C264 = be * yAB;
    const double C271 = bs[0];
    const double C290 = C271 * C288;
    const double C289 = C268 * C287;
    const double C94 =
        -(((((C262 * C289) * cnst0) - ((xAB * C290) * cnst1)) * C284) * cnst9);
    gx[1] += -(((C94 * C264) * cnst1) + ((C95 * C280) * cnst0));
    const double C267 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst5);
    const double C281 = C267 * C90;
    const double C266 = be * zAB;
    gx[2] += -(((C94 * C266) * cnst1) + ((C95 * C281) * cnst0));
    const double C279 = C262 * C90;
    const double C154 =
        -(((((C265 * C291) * cnst0) - ((yAB * C292) * cnst1)) * C284) * cnst9);
    const double C259 = be * xAB;
    const double C153 =
        -(((((C265 * C289) * cnst0) - ((yAB * C290) * cnst1)) * C284) * cnst9);
    gy[0] += -(((C153 * C259) * cnst1) + ((C154 * C279) * cnst0));
    gy[2] += -(((C153 * C266) * cnst1) + ((C154 * C281) * cnst0));
    const double C213 =
        -(((((C267 * C291) * cnst0) - ((zAB * C292) * cnst1)) * C284) * cnst9);
    const double C212 =
        -(((((C267 * C289) * cnst0) - ((zAB * C290) * cnst1)) * C284) * cnst9);
    gz[0] += -(((C212 * C259) * cnst1) + ((C213 * C279) * cnst0));
    gz[1] += -(((C212 * C264) * cnst1) + ((C213 * C280) * cnst0));
    const double cnst110 = 2 * ((C273 * kab) * kcd);
    const double C286 = (((cnst110 * C268) * cnst9) * C260) * (1 / (p * C263));
    const double C276 = (((cnst110 * C271) * cnst9) * be) * cnst1;
    gx[0] += ((C276 - ((C94 * C259) * cnst1)) - C286) - ((C95 * C279) * cnst0);
    gy[1] +=
        ((C276 - ((C153 * C264) * cnst1)) - C286) - ((C154 * C280) * cnst0);
    gz[2] +=
        ((C276 - ((C212 * C266) * cnst1)) - C286) - ((C213 * C281) * cnst0);
}
