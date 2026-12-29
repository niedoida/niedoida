/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_03(double ae,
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
    const double c12 = (c9 * c1) / c2 + (c5 + 2. * ae * c10) / c11;
    const double c13 = c3 / c7;
    const double c14 = (c3 * std::pow(c1, 2)) / c6 + c13;
    const double c15 = ae * yAB;
    const double c16 = (c3 * std::pow(c15, 2)) / c6 + c13;
    const double c17 = c3 * c15;
    const double c18 = (c16 * c15) / c2 + (2. * c17) / c11;
    const double c19 = ae * zAB;
    const double c20 = (c3 * std::pow(c19, 2)) / c6 + c13;
    const double c21 = c3 * c19;
    const double c22 = (c20 * c19) / c2 + (2. * c21) / c11;
    const double gx000300 =
        (((c12 * c1) / c2 + (2. * c9 + 2. * ae * c14) / c7) * Pi) / c2;
    const double gx000030 = (c3 * c18 * c5) / c2;
    const double gx000003 = (c22 * c3 * c5) / c2;
    const double gx000210 = (c3 * c12 * c17) / c2;
    const double gx000201 = (c12 * c3 * c21) / c2;
    const double gx000021 = (c16 * c5 * c21) / c6;
    const double gx000120 = c9 * c16 * c3;
    const double gx000102 = c9 * c3 * c20;
    const double gx000012 = (c20 * -2. * c4 * c17) / c6;
    const double gx000111 = (c9 * c17 * c21) / c6;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx000210 - std::sqrt(0.625) * gx000030);
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx000111;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx000012 -
              (std::sqrt(0.375) * gx000210 + std::sqrt(0.375) * gx000030));
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gx000003 - 1.5 * gx000201 - 1.5 * gx000021);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx000102 -
              (std::sqrt(0.375) * gx000120 + std::sqrt(0.375) * gx000300));
    gx[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gx000201 - std::sqrt(3.75) * gx000021);
    gx[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gx000300 - std::sqrt(5.625) * gx000120);
    const double c23 = (c14 * c1) / c2 + (2. * c10) / c11;
    const double c24 = -2. * ae * c3 * be * yAB;
    const double c25 = (c15 * c24) / c6 + c8;
    const double c26 = (c25 * c15) / c2 + (c24 + 2. * ae * c17) / c11;
    const double gy000300 = (c3 * c23 * c24) / c2;
    const double gy000030 =
        (((c26 * c15) / c2 + (2. * c25 + 2. * ae * c16) / c7) * Pi) / c2;
    const double gy000003 = (c22 * c3 * c24) / c2;
    const double gy000210 = c14 * c25 * c3;
    const double gy000201 = (c14 * c24 * c21) / c6;
    const double gy000021 = (c3 * c26 * c21) / c2;
    const double gy000120 = (c3 * c26 * c10) / c2;
    const double gy000102 = (c20 * c10 * c24) / c6;
    const double gy000012 = c3 * c25 * c20;
    const double gy000111 = (c25 * c10 * c21) / c6;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy000210 - std::sqrt(0.625) * gy000030);
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy000111;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy000012 -
              (std::sqrt(0.375) * gy000210 + std::sqrt(0.375) * gy000030));
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gy000003 - 1.5 * gy000201 - 1.5 * gy000021);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy000102 -
              (std::sqrt(0.375) * gy000120 + std::sqrt(0.375) * gy000300));
    gy[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gy000201 - std::sqrt(3.75) * gy000021);
    gy[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gy000300 - std::sqrt(5.625) * gy000120);
    const double c27 = -2. * ae * c3 * be * zAB;
    const double c28 = (c19 * c27) / c6 + c8;
    const double c29 = (c28 * c19) / c2 + (c27 + 2. * ae * c21) / c11;
    const double gz000300 = (c23 * c3 * c27) / c2;
    const double gz000030 = (c3 * c18 * c27) / c2;
    const double gz000003 =
        (((c29 * c19) / c2 + (2. * c28 + 2. * ae * c20) / c7) * Pi) / c2;
    const double gz000210 = (c14 * c17 * c27) / c6;
    const double gz000201 = c14 * c3 * c28;
    const double gz000021 = c3 * c16 * c28;
    const double gz000120 = (c16 * c10 * c27) / c6;
    const double gz000102 = (c29 * c1 * Pi) / c6;
    const double gz000012 = (c29 * c15 * Pi) / c6;
    const double gz000111 = (c28 * c10 * c17) / c6;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz000210 - std::sqrt(0.625) * gz000030);
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz000111;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz000012 -
              (std::sqrt(0.375) * gz000210 + std::sqrt(0.375) * gz000030));
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gz000003 - 1.5 * gz000201 - 1.5 * gz000021);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz000102 -
              (std::sqrt(0.375) * gz000120 + std::sqrt(0.375) * gz000300));
    gz[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gz000201 - std::sqrt(3.75) * gz000021);
    gz[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gz000300 - std::sqrt(5.625) * gz000120);
}
