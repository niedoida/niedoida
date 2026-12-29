/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_02(double ae,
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
    const double c7 = 2. * c2;
    const double c8 = (2. * ae * c3) / c7;
    const double c9 = (c1 * c5) / c6 + c8;
    const double c10 = c3 * c1;
    const double c11 = 2. * c6;
    const double c12 = ae * yAB;
    const double c13 = c3 / c7;
    const double c14 = (c3 * std::pow(c12, 2)) / c6 + c13;
    const double c15 = ae * zAB;
    const double c16 = (c3 * std::pow(c15, 2)) / c6 + c13;
    const double c17 = c3 * c12;
    const double c18 = c3 * c15;
    const double c19 = std::pow(c2, 3);
    const double gx000200 =
        (((c9 * c1) / c2 + (c5 + 2. * ae * c10) / c11) * Pi) / c2;
    const double gx000020 = (c3 * c14 * c5) / c2;
    const double gx000002 = (c16 * c3 * c5) / c2;
    const double gx000110 = (c3 * c9 * c17) / c2;
    const double gx000101 = (c9 * c3 * c18) / c2;
    const double gx000011 = (-2. * c4 * c17 * c18) / c19;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx000110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx000011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx000200 - 0.5 * gx000020 + gx000002);
    gx[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gx000101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gx000200 - std::sqrt(0.75) * gx000020);
    const double c20 = (c3 * std::pow(c1, 2)) / c6 + c13;
    const double c21 = -2. * ae * c3 * be * yAB;
    const double c22 = (c12 * c21) / c6 + c8;
    const double gy000200 = (c3 * c20 * c21) / c2;
    const double gy000020 =
        (((c22 * c12) / c2 + (c21 + 2. * ae * c17) / c11) * Pi) / c2;
    const double gy000002 = (c16 * c3 * c21) / c2;
    const double gy000110 = (c3 * c22 * c10) / c2;
    const double gy000101 = (c10 * c21 * c18) / c19;
    const double gy000011 = (c3 * c22 * c18) / c2;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy000110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy000011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy000200 - 0.5 * gy000020 + gy000002);
    gy[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gy000101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gy000200 - std::sqrt(0.75) * gy000020);
    const double c23 = -2. * ae * c3 * be * zAB;
    const double c24 = (c15 * c23) / c6 + c8;
    const double gz000200 = (c20 * c3 * c23) / c2;
    const double gz000020 = (c3 * c14 * c23) / c2;
    const double gz000002 =
        (((c24 * c15) / c2 + (c23 + 2. * ae * c18) / c11) * Pi) / c2;
    const double gz000110 = (c10 * c17 * c23) / c19;
    const double gz000101 = (c24 * c1 * Pi) / c6;
    const double gz000011 = (c24 * c12 * Pi) / c6;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz000110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz000011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz000200 - 0.5 * gz000020 + gz000002);
    gz[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gz000101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gz000200 - std::sqrt(0.75) * gz000020);
}
