/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1000_3(const double ae,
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
    const double C89 = p + q;
    const double cnst0 = 1 / (C89 * p);
    const double C88 = p * q;
    const double cnst1 = 1 / p;
    const double cnst5 = 1 / q;
    const double C251 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst5);
    const double C266 = C251 * C88;
    const double cnst9 = 1 / (C88 * (std::sqrt(C89)));
    const double C262 = std::pow(Pi, 2.5);
    const double C271 = 4 * C262;
    const double xCD = xC - xD;
    const double C257 = bs[1];
    const double C261 = ce * de;
    const double zCD = zC - zD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C261 * cnst5) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double zAB = zA - zB;
    const double xAB = xA - xB;
    const double yAB = yA - yB;
    const double cnst22 =
        -(((ae * be) * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst22);
    const double C275 = kcd * (kab * C261);
    const double C279 = C257 * C275;
    const double cnst25 = 1 / (q * C89);
    const double C248 = C88 * ce;
    const double C274 = kcd * (kab * C248);
    const double C278 = (bs[2]) * C274;
    const double C93 =
        ((((C251 * C278) * cnst25) - ((xCD * C279) * cnst5)) * C271) * cnst9;
    const double C273 = ((((((2 * C262) * kab) * kcd) * C257) * cnst9) * C248) *
                        (1 / (C89 * C88));
    const double C250 = be * xAB;
    const double C277 = (bs[0]) * C275;
    const double C276 = C257 * C274;
    const double C92 =
        ((((C251 * C276) * cnst25) - ((xCD * C277) * cnst5)) * C271) * cnst9;
    gx[0] += (C273 - ((C92 * C250) * cnst1)) - ((C93 * C266) * cnst0);
    const double C254 =
        (((ae * yA) + (be * yB)) * cnst1) - (((ce * yC) + (de * yD)) * cnst5);
    const double C267 = C254 * C88;
    const double C253 = be * yAB;
    gx[1] += -(((C92 * C253) * cnst1) + ((C93 * C267) * cnst0));
    const double C256 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst5);
    const double C268 = C256 * C88;
    const double C255 = be * zAB;
    gx[2] += -(((C92 * C255) * cnst1) + ((C93 * C268) * cnst0));
    const double C149 =
        ((((C254 * C278) * cnst25) - ((yCD * C279) * cnst5)) * C271) * cnst9;
    const double C148 =
        ((((C254 * C276) * cnst25) - ((yCD * C277) * cnst5)) * C271) * cnst9;
    gy[0] += -(((C148 * C250) * cnst1) + ((C149 * C266) * cnst0));
    gy[1] += (C273 - ((C148 * C253) * cnst1)) - ((C149 * C267) * cnst0);
    gy[2] += -(((C148 * C255) * cnst1) + ((C149 * C268) * cnst0));
    const double C205 =
        ((((C256 * C278) * cnst25) - ((zCD * C279) * cnst5)) * C271) * cnst9;
    const double C204 =
        ((((C256 * C276) * cnst25) - ((zCD * C277) * cnst5)) * C271) * cnst9;
    gz[0] += -(((C204 * C250) * cnst1) + ((C205 * C266) * cnst0));
    gz[1] += -(((C204 * C253) * cnst1) + ((C205 * C267) * cnst0));
    gz[2] += (C273 - ((C204 * C255) * cnst1)) - ((C205 * C268) * cnst0);
}
