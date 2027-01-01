/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_01(double ae,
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
    const double c1 = ae * xAB;
    const double c2 = ae + be;
    const double c3 = std::sqrt(Pi / c2);
    const double c4 = ae * c3 * be * xAB;
    const double c5 = -2. * c4;
    const double c6 = std::pow(c2, 2);
    const double c7 = (2. * ae * c3) / (2. * c2);
    const double c8 = ae * yAB;
    const double c9 = ae * zAB;
    const double c10 = c3 * c9;
    const double gx000100 = (((c1 * c5) / c6 + c7) * Pi) / c2;
    const double gx000010 = (c3 * -2. * c4 * c3 * c8) / c6;
    const double gx000001 = (c3 * c5 * c10) / c6;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * gx000100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * gx000010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += cc * gx000001;
    const double c11 = -2. * ae * c3 * be * yAB;
    const double gy000100 = (c3 * c3 * c1 * c11) / c6;
    const double gy000010 = (((c8 * c11) / c6 + c7) * Pi) / c2;
    const double gy000001 = (c3 * c11 * c10) / c6;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * gy000100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * gy000010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += cc * gy000001;
    const double c12 = -2. * ae * c3 * be * zAB;
    const double c13 = std::pow(c2, 3);
    const double gz000100 = (c1 * Pi * c12) / c13;
    const double gz000010 = (c8 * Pi * c12) / c13;
    const double gz000001 = (((c9 * c12) / c6 + c7) * Pi) / c2;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * gz000100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * gz000010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += cc * gz000001;
}
