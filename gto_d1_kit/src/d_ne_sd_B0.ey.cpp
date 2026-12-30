/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_02_2(double ae,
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
    const double c1 = ae + be;
    const double c2 = be / c1 - 1.;
    const double c3 = bs[0];
    const double c4 = xA - xB;
    const double c5 = yA - yB;
    const double c6 = zA - zB;
    const double c7 = ae * be;
    const double c8 = std::exp(
        -((std::pow(c4, 2) + std::pow(c5, 2) + std::pow(c6, 2)) * c7) / c1);
    const double c9 = c8 * 2. * Pi;
    const double c10 = (c3 * c9) / c1;
    const double c11 = be * c4;
    const double c12 = (ae * xA + be * xB) / c1;
    const double c13 = c12 - xC;
    const double c14 = bs[1];
    const double c15 = (c14 * c9) / c1;
    const double c16 = c12 - xB;
    const double c17 = c2 * c10;
    const double c18 = be * c13;
    const double c19 = c4 * c7;
    const double c20 = c8 * 4. * Pi;
    const double c21 = -((c14 * c18 - (c3 * c19) / c1) * c20) / c1;
    const double c22 = (c15 * be) / c1;
    const double c23 = bs[2];
    const double c24 = -((c23 * c18 - (c14 * c19) / c1) * c20) / c1;
    const double c25 = 2. * c1;
    const double c26 = c21 / c25;
    const double c27 = (c23 * c9) / c1;
    const double c28 = c2 * c15;
    const double c29 = (c27 * be) / c1;
    const double c30 = bs[3];
    const double c31 = -((c30 * c18 - (c23 * c19) / c1) * c20) / c1;
    const double c32 = c24 / c25;
    const double c33 = (ae * yA + be * yB) / c1;
    const double c34 = c33 - yB;
    const double c35 = c33 - yC;
    const double c36 = c34 * c21 - c35 * c24;
    const double c37 = c34 * c24 - c35 * c31;
    const double c38 = (ae * zA + be * zB) / c1;
    const double c39 = c38 - zB;
    const double c40 = c38 - zC;
    const double c41 = c39 * c21 - c40 * c24;
    const double c42 = c39 * c24 - c40 * c31;
    const double c43 = be * c5;
    const double c44 = c2 * (-((c10 * c43) / c1 + c35 * c15) + c5 * c10);
    const double c45 = ((-((c15 * c43) / c1 + c35 * c27) + c5 * c15) * be) / c1;
    const double c46 = be * c6;
    const double c47 = c2 * (-((c10 * c46) / c1 + c40 * c15) + c6 * c10);
    const double c48 = ((-((c15 * c46) / c1 + c40 * c27) + c6 * c15) * be) / c1;
    const double gx000200 =
        c2 * (-((c10 * c11) / c1 + c13 * c15) + c4 * c10) +
        c16 * (c17 + c16 * c21 - c22 - c13 * c24) + c26 -
        ((-((c15 * c11) / c1 + c13 * c27) + c4 * c15) * be) / c1 -
        c13 * (c28 + c16 * c24 - c29 - c13 * c31) - c32;
    const double gx000020 = c34 * c36 + c26 - c35 * c37 - c32;
    const double gx000002 = c39 * c41 + c26 - c40 * c42 - c32;
    const double gx000110 = c44 + c16 * c36 - c45 - c13 * c37;
    const double gx000101 = c47 + c16 * c41 - c48 - c13 * c42;
    const double gx000011 = c34 * c41 - c35 * c42;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx000110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx000011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gx000200 - 0.5 * gx000020 + gx000002;
    gx[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gx000101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gx000200 - std::sqrt(0.75) * gx000020;
    const double c49 = be * c35;
    const double c50 = c5 * c7;
    const double c51 = -((c14 * c49 - (c3 * c50) / c1) * c20) / c1;
    const double c52 = -((c23 * c49 - (c14 * c50) / c1) * c20) / c1;
    const double c53 = c51 / c25;
    const double c54 = -((c30 * c49 - (c23 * c50) / c1) * c20) / c1;
    const double c55 = c52 / c25;
    const double c56 = c17 + c34 * c51 - c22 - c35 * c52;
    const double c57 = c28 + c34 * c52 - c29 - c35 * c54;
    const double c58 = c39 * c51 - c40 * c52;
    const double c59 = c39 * c52 - c40 * c54;
    const double gy000200 = c16 * (c16 * c51 - c13 * c52) + c53 -
                            c13 * (c16 * c52 - c13 * c54) - c55;
    const double gy000020 = c44 + c34 * c56 + c53 - c45 - c35 * c57 - c55;
    const double gy000002 = c39 * c58 + c53 - c40 * c59 - c55;
    const double gy000110 = c16 * c56 - c13 * c57;
    const double gy000101 = c16 * c58 - c13 * c59;
    const double gy000011 = c47 + c34 * c58 - c48 - c35 * c59;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy000110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy000011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gy000200 - 0.5 * gy000020 + gy000002;
    gy[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gy000101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gy000200 - std::sqrt(0.75) * gy000020;
    const double c60 = be * c40;
    const double c61 = c6 * c7;
    const double c62 = -((c14 * c60 - (c3 * c61) / c1) * c20) / c1;
    const double c63 = -((c23 * c60 - (c14 * c61) / c1) * c20) / c1;
    const double c64 = c62 / c25;
    const double c65 = -((c30 * c60 - (c23 * c61) / c1) * c20) / c1;
    const double c66 = c63 / c25;
    const double c67 = c34 * c62 - c35 * c63;
    const double c68 = c34 * c63 - c35 * c65;
    const double c69 = c17 + c39 * c62 - c22 - c40 * c63;
    const double c70 = c28 + c39 * c63 - c29 - c40 * c65;
    const double gz000200 = c16 * (c16 * c62 - c13 * c63) + c64 -
                            c13 * (c16 * c63 - c13 * c65) - c66;
    const double gz000020 = c34 * c67 + c64 - c35 * c68 - c66;
    const double gz000002 = c47 + c39 * c69 + c64 - c48 - c40 * c70 - c66;
    const double gz000110 = c16 * c67 - c13 * c68;
    const double gz000101 = c16 * c69 - c13 * c70;
    const double gz000011 = c34 * c69 - c35 * c70;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz000110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz000011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gz000200 - 0.5 * gz000020 + gz000002;
    gz[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gz000101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gz000200 - std::sqrt(0.75) * gz000020;
}
