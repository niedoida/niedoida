/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

void eri_gradient_2221_4_6(const double ae,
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
    const double C840 = t[9];
    const double C924 = t[1];
    const double C945 = t[0];
    const double C966 = t[8];
    const double cnst27219 = t[16];
    const double cnst27223 =
        (((cnst27219 + (0.25 * C840)) - (0.125 * C924)) - (0.125 * C945)) +
        (0.25 * C966);
    const double C1050 = t[7];
    const double C1071 = t[6];
    const double C1092 = t[14];
    const double C1554 = t[5];
    const double cnst27227 =
        (((cnst27223 + (0.25 * C1050)) + (0.25 * C1071)) - (0.5 * C1092)) +
        (0.25 * C1554);
    const double C1575 = t[4];
    const double C1596 = t[13];
    const double C1680 = t[3];
    const double C1701 = t[2];
    const double cnst27231 =
        (((cnst27227 + (0.25 * C1575)) - (0.5 * C1596)) + (0.25 * C1680)) +
        (0.25 * C1701);
    const double C1722 = t[12];
    const double C1806 = t[11];
    const double C1827 = t[10];
    const double C1848 = t[15];
    gx[186] +=
        (((cnst27231 - (0.5 * C1722)) - (0.5 * C1806)) - (0.5 * C1827)) + C1848;
}
