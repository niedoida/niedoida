/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_0000_1(const double ae,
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
    const double C67 = p * q;
    const double C68 = p + q;
    const double cnst0 = 1 / (C67 * (std::sqrt(C68)));
    const double C98 = 4 * (std::pow(Pi, 2.5));
    const double cnst1 = 1 / p;
    const double xAB = xA - xB;
    const double cnst3 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst9 =
        -(((ce * de) * cnst3) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst9);
    const double C90 = ae * be;
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C90 * cnst1) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C102 = (bs[0]) * (kcd * (kab * C90));
    const double cnst18 = 1 / (p * C68);
    const double cnst25 =
        (((ae * xA) + (be * xB)) * cnst1) - (((ce * xC) + (de * xD)) * cnst3);
    const double C103 = ((bs[1]) * (kcd * (kab * C67))) * ae;
    gx[0] += -(((((xAB * C102) * cnst1) + ((cnst25 * C103) * cnst18)) * C98) *
               cnst0);
    const double cnst39 =
        (((ae * yA) + (be * yB)) * cnst1) - (((ce * yC) + (de * yD)) * cnst3);
    gy[0] += -(((((yAB * C102) * cnst1) + ((cnst39 * C103) * cnst18)) * C98) *
               cnst0);
    const double cnst53 =
        (((ae * zA) + (be * zB)) * cnst1) - (((ce * zC) + (de * zD)) * cnst3);
    gz[0] += -(((((zAB * C102) * cnst1) + ((cnst53 * C103) * cnst18)) * C98) *
               cnst0);
}
