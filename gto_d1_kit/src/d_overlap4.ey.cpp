/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_10(double ae,
                         double be,
                         double cc,
                         double xAB,
                         double yAB,
                         double zAB,
                         double* const gx,
                         double* const gy,
                         double* const gz,
                         std::size_t matrix_size,
                         std::size_t Ai,
                         std::size_t Bi)
{
    const double c1 = ae + be;
    const double c2 = std::sqrt(Pi / c1);
    const double c3 = (-2. * be * c2) / (2. * c1);
    const double c4 = be * xAB;
    const double c5 = c2 * c4;
    const double c6 = ae * c5;
    const double c7 = std::pow(c1, 2);
    const double c8 = be * yAB;
    const double c9 = c2 * c8;
    const double c10 = be * zAB;
    const double c11 = c2 * c10;
    const double gx100000 = ((c3 - (-2. * c6 * c4) / c7) * Pi) / c1;
    const double gx010000 = (-(c2 * -2. * c6 * c9) / c1) / c1;
    const double gx001000 = (-(c2 * -2. * c6 * c11) / c1) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * gx100000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * gx010000;
    gx[(Ai + 2) * matrix_size + Bi + 0] += cc * gx001000;
    const double c12 = ae * c9;
    const double gy100000 = (-(c2 * -2. * c12 * c5) / c1) / c1;
    const double gy010000 = ((c3 - (-2. * c12 * c8) / c7) * Pi) / c1;
    const double gy001000 = (-(c2 * -2. * c12 * c11) / c1) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * gy100000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * gy010000;
    gy[(Ai + 2) * matrix_size + Bi + 0] += cc * gy001000;
    const double c13 = ae * c11;
    const double gz100000 = (-(-2. * c13 * c4 * Pi) / c7) / c1;
    const double gz010000 = (-(-2. * c13 * c8 * Pi) / c7) / c1;
    const double gz001000 = ((c3 - (-2. * c13 * c10) / c7) * Pi) / c1;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * gz100000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * gz010000;
    gz[(Ai + 2) * matrix_size + Bi + 0] += cc * gz001000;
}
