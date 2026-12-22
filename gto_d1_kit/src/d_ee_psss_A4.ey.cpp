/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1000_1(const double ae,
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
    const double C270 = bs[1];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst16 =
        -(((ce * de) * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst16);
    const double C269 = ae * be;
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C269 * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C288 = kcd * (kab * C269);
    const double C293 = C270 * C288;
    const double C262 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst5);
    const double C283 = kcd * (kab * C90);
    const double C294 = ((bs[2]) * C283) * ae;
    const double C95 =
        -(((((xAB * C293) * cnst1) + ((C262 * C294) * cnst0)) * C284) * cnst9);
    const double C264 = be * yAB;
    const double C268 = bs[0];
    const double C291 = C268 * C288;
    const double C292 = (C270 * C283) * ae;
    const double C94 =
        -(((((xAB * C291) * cnst1) + ((C262 * C292) * cnst0)) * C284) * cnst9);
    const double C44 = -(((C94 * C264) * cnst1) + ((C95 * C280) * cnst0));
    gx[1] += C44;
    gy[0] += C44;
    const double C267 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst5);
    const double C281 = C267 * C90;
    const double C266 = be * zAB;
    const double C46 = -(((C94 * C266) * cnst1) + ((C95 * C281) * cnst0));
    gx[2] += C46;
    gz[0] += C46;
    const double C154 =
        -(((((yAB * C293) * cnst1) + ((C265 * C294) * cnst0)) * C284) * cnst9);
    const double C153 =
        -(((((yAB * C291) * cnst1) + ((C265 * C292) * cnst0)) * C284) * cnst9);
    const double C53 = -(((C153 * C266) * cnst1) + ((C154 * C281) * cnst0));
    gy[2] += C53;
    gz[1] += C53;
    const double cnst81 = 2 * ((C273 * kab) * kcd);
    const double C287 =
        (((cnst81 * C270) * cnst9) * (ae * C90)) * (1 / (p * C263));
    const double C286 = ((ae * cnst1) - 1) * ((cnst81 * C268) * cnst9);
    gx[0] += ((C286 - ((C94 * (be * xAB)) * cnst1)) - C287) -
             ((C95 * (C262 * C90)) * cnst0);
    gy[1] +=
        ((C286 - ((C153 * C264) * cnst1)) - C287) - ((C154 * C280) * cnst0);
    const double C213 =
        -(((((zAB * C293) * cnst1) + ((C267 * C294) * cnst0)) * C284) * cnst9);
    const double C212 =
        -(((((zAB * C291) * cnst1) + ((C267 * C292) * cnst0)) * C284) * cnst9);
    gz[2] +=
        ((C286 - ((C212 * C266) * cnst1)) - C287) - ((C213 * C281) * cnst0);
}
