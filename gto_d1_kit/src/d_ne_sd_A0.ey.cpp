/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_02_1(double ae,
                       double be,
                       double xA,
                       double yA,
                       double zA,
                       double xB,
                       double yB,
                       double zB,
                       double xC,
                       double yC,
                       double zC,
                       const double* bs,
                       double* const gx,
                       double* const gy,
                       double* const gz,
                       std::size_t matrix_size,
                       std::size_t Ai,
                       std::size_t Bi)
{
    const double c1 = bs[0];
    const double c2 = xA - xB;
    const double c3 = yA - yB;
    const double c4 = zA - zB;
    const double c5 = ae * be;
    const double c6 = ae + be;
    const double c7 = std::exp(
        -((std::pow(c2, 2) + std::pow(c3, 2) + std::pow(c4, 2)) * c5) / c6);
    const double c8 = c7 * 2. * Pi;
    const double c9 = (c1 * c8) / c6;
    const double c10 = be * c2;
    const double c11 = (ae * xA + be * xB) / c6;
    const double c12 = c11 - xC;
    const double c13 = bs[1];
    const double c14 = (c13 * c8) / c6;
    const double c15 = c11 - xB;
    const double c16 = (c9 * ae) / c6;
    const double c17 = c2 * c5;
    const double c18 = ae * c12;
    const double c19 = c7 * 4. * Pi;
    const double c20 = -(((c1 * c17) / c6 + c13 * c18) * c19) / c6;
    const double c21 = (c14 * ae) / c6;
    const double c22 = bs[2];
    const double c23 = -(((c13 * c17) / c6 + c22 * c18) * c19) / c6;
    const double c24 = 2. * c6;
    const double c25 = c20 / c24;
    const double c26 = (c22 * c8) / c6;
    const double c27 = (c26 * ae) / c6;
    const double c28 = bs[3];
    const double c29 = -(((c22 * c17) / c6 + c28 * c18) * c19) / c6;
    const double c30 = c23 / c24;
    const double c31 = (ae * yA + be * yB) / c6;
    const double c32 = c31 - yB;
    const double c33 = c31 - yC;
    const double c34 = c32 * c20 - c33 * c23;
    const double c35 = c32 * c23 - c33 * c29;
    const double c36 = (ae * zA + be * zB) / c6;
    const double c37 = c36 - zB;
    const double c38 = c36 - zC;
    const double c39 = c37 * c20 - c38 * c23;
    const double c40 = c37 * c23 - c38 * c29;
    const double c41 = be * c3;
    const double c42 = ((-((c9 * c41) / c6 + c33 * c14) + c3 * c9) * ae) / c6;
    const double c43 = ((-((c14 * c41) / c6 + c33 * c26) + c3 * c14) * ae) / c6;
    const double c44 = be * c4;
    const double c45 = ((-((c9 * c44) / c6 + c38 * c14) + c4 * c9) * ae) / c6;
    const double c46 = ((-((c14 * c44) / c6 + c38 * c26) + c4 * c14) * ae) / c6;
    const double gx000200 =
        ((-((c9 * c10) / c6 + c12 * c14) + c2 * c9) * ae) / c6 +
        c15 * (c16 + c15 * c20 - c21 - c12 * c23) + c25 -
        ((-((c14 * c10) / c6 + c12 * c26) + c2 * c14) * ae) / c6 -
        c12 * (c21 + c15 * c23 - c27 - c12 * c29) - c30;
    const double gx000020 = c32 * c34 + c25 - c33 * c35 - c30;
    const double gx000002 = c37 * c39 + c25 - c38 * c40 - c30;
    const double gx000110 = c42 + c15 * c34 - c43 - c12 * c35;
    const double gx000101 = c45 + c15 * c39 - c46 - c12 * c40;
    const double gx000011 = c32 * c39 - c33 * c40;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx000110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx000011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gx000200 - 0.5 * gx000020 + gx000002;
    gx[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gx000101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gx000200 - std::sqrt(0.75) * gx000020;
    const double c47 = c3 * c5;
    const double c48 = ae * c33;
    const double c49 = -(((c1 * c47) / c6 + c13 * c48) * c19) / c6;
    const double c50 = -(((c13 * c47) / c6 + c22 * c48) * c19) / c6;
    const double c51 = c49 / c24;
    const double c52 = -(((c22 * c47) / c6 + c28 * c48) * c19) / c6;
    const double c53 = c50 / c24;
    const double c54 = c16 + c32 * c49 - c21 - c33 * c50;
    const double c55 = c21 + c32 * c50 - c27 - c33 * c52;
    const double c56 = c37 * c49 - c38 * c50;
    const double c57 = c37 * c50 - c38 * c52;
    const double gy000200 = c15 * (c15 * c49 - c12 * c50) + c51 -
                            c12 * (c15 * c50 - c12 * c52) - c53;
    const double gy000020 = c42 + c32 * c54 + c51 - c43 - c33 * c55 - c53;
    const double gy000002 = c37 * c56 + c51 - c38 * c57 - c53;
    const double gy000110 = c15 * c54 - c12 * c55;
    const double gy000101 = c15 * c56 - c12 * c57;
    const double gy000011 = c45 + c32 * c56 - c46 - c33 * c57;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy000110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy000011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gy000200 - 0.5 * gy000020 + gy000002;
    gy[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gy000101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gy000200 - std::sqrt(0.75) * gy000020;
    const double c58 = c4 * c5;
    const double c59 = ae * c38;
    const double c60 = -(((c1 * c58) / c6 + c13 * c59) * c19) / c6;
    const double c61 = -(((c13 * c58) / c6 + c22 * c59) * c19) / c6;
    const double c62 = c60 / c24;
    const double c63 = -(((c22 * c58) / c6 + c28 * c59) * c19) / c6;
    const double c64 = c61 / c24;
    const double c65 = c32 * c60 - c33 * c61;
    const double c66 = c32 * c61 - c33 * c63;
    const double c67 = c16 + c37 * c60 - c21 - c38 * c61;
    const double c68 = c21 + c37 * c61 - c27 - c38 * c63;
    const double gz000200 = c15 * (c15 * c60 - c12 * c61) + c62 -
                            c12 * (c15 * c61 - c12 * c63) - c64;
    const double gz000020 = c32 * c65 + c62 - c33 * c66 - c64;
    const double gz000002 = c45 + c37 * c67 + c62 - c46 - c38 * c68 - c64;
    const double gz000110 = c15 * c65 - c12 * c66;
    const double gz000101 = c15 * c67 - c12 * c68;
    const double gz000011 = c32 * c67 - c33 * c68;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz000110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz000011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gz000200 - 0.5 * gz000020 + gz000002;
    gz[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gz000101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gz000200 - std::sqrt(0.75) * gz000020;
}
