/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_20_3(double ae,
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
    const double c2 = (ae * xA + be * xB) / c1;
    const double c3 = c2 - xB;
    const double c4 = bs[1];
    const double c5 = xA - xB;
    const double c6 = yA - yB;
    const double c7 = zA - zB;
    const double c8 = std::exp(
        -((std::pow(c5, 2) + std::pow(c6, 2) + std::pow(c7, 2)) * ae * be) /
        c1);
    const double c9 = Pi * c8;
    const double c10 = c2 - xC;
    const double c11 = 4. * c9 * c10;
    const double c12 = c4 * c11;
    const double c13 = c8 * 2. * Pi;
    const double c14 = (c4 * c13) / c1;
    const double c15 = bs[2];
    const double c16 = c15 * c11;
    const double c17 = c3 * c12 + c14 - c10 * c16;
    const double c18 = 2. * c1;
    const double c19 = c12 / c18;
    const double c20 = (c15 * c13) / c1;
    const double c21 = bs[3];
    const double c22 = c21 * c11;
    const double c23 = c16 / c18;
    const double c24 = (ae * yA + be * yB) / c1;
    const double c25 = c24 - yB;
    const double c26 = c24 - yC;
    const double c27 = c25 * c12 - c26 * c16;
    const double c28 = c25 * c16 - c26 * c22;
    const double c29 = c27 - c6 * c12;
    const double c30 = (ae * zA + be * zB) / c1;
    const double c31 = c30 - zB;
    const double c32 = c30 - zC;
    const double c33 = c31 * c12 - c32 * c16;
    const double c34 = c31 * c16 - c32 * c22;
    const double c35 = c33 - c7 * c12;
    const double c36 = -((c14 * be * c6) / c1 + c26 * c20) + c6 * c14;
    const double c37 = -((c14 * be * c7) / c1 + c32 * c20) + c7 * c14;
    const double gx200000 = c3 * c17 + c19 +
                            -((c14 * be * c5) / c1 + c10 * c20) + c5 * c14 -
                            c10 * (c3 * c16 + c20 - c10 * c22) - c23 -
                            c5 * c17 - c5 * (c17 - c5 * c12);
    const double gx020000 =
        c25 * c27 + c19 - c26 * c28 - c23 - c6 * c27 - c6 * c29;
    const double gx002000 =
        c31 * c33 + c19 - c32 * c34 - c23 - c7 * c33 - c7 * c35;
    const double gx110000 = c3 * c27 + c36 - c10 * c28 - c6 * c17 - c5 * c29;
    const double gx101000 = c3 * c33 + c37 - c10 * c34 - c7 * c17 - c5 * c35;
    const double gx011000 = c25 * c33 - c26 * c34 - c7 * c27 - c6 * c35;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx110000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx011000;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gx200000 - 0.5 * gx020000 + gx002000;
    gx[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx101000;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gx200000 - std::sqrt(0.75) * gx020000;
    const double c38 = 4. * c9 * c26;
    const double c39 = c4 * c38;
    const double c40 = c15 * c38;
    const double c41 = c3 * c39 - c10 * c40;
    const double c42 = c39 / c18;
    const double c43 = c21 * c38;
    const double c44 = c40 / c18;
    const double c45 = c25 * c39 + c14 - c26 * c40;
    const double c46 = c25 * c40 + c20 - c26 * c43;
    const double c47 = c45 - c6 * c39;
    const double c48 = c31 * c39 - c32 * c40;
    const double c49 = c31 * c40 - c32 * c43;
    const double c50 = c48 - c7 * c39;
    const double gy200000 = c3 * c41 + c42 - c10 * (c3 * c40 - c10 * c43) -
                            c44 - c5 * c41 - c5 * (c41 - c5 * c39);
    const double gy020000 =
        c25 * c45 + c42 + c36 - c26 * c46 - c44 - c6 * c45 - c6 * c47;
    const double gy002000 =
        c31 * c48 + c42 - c32 * c49 - c44 - c7 * c48 - c7 * c50;
    const double gy110000 = c3 * c45 - c10 * c46 - c6 * c41 - c5 * c47;
    const double gy101000 = c3 * c48 - c10 * c49 - c7 * c41 - c5 * c50;
    const double gy011000 = c25 * c48 + c37 - c26 * c49 - c7 * c45 - c6 * c50;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy110000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy011000;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gy200000 - 0.5 * gy020000 + gy002000;
    gy[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy101000;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gy200000 - std::sqrt(0.75) * gy020000;
    const double c51 = 4. * c9 * c32;
    const double c52 = c4 * c51;
    const double c53 = c15 * c51;
    const double c54 = c3 * c52 - c10 * c53;
    const double c55 = c52 / c18;
    const double c56 = c21 * c51;
    const double c57 = c53 / c18;
    const double c58 = c25 * c52 - c26 * c53;
    const double c59 = c25 * c53 - c26 * c56;
    const double c60 = c58 - c6 * c52;
    const double c61 = c31 * c52 + c14 - c32 * c53;
    const double c62 = c31 * c53 + c20 - c32 * c56;
    const double c63 = c61 - c7 * c52;
    const double gz200000 = c3 * c54 + c55 - c10 * (c3 * c53 - c10 * c56) -
                            c57 - c5 * c54 - c5 * (c54 - c5 * c52);
    const double gz020000 =
        c25 * c58 + c55 - c26 * c59 - c57 - c6 * c58 - c6 * c60;
    const double gz002000 =
        c31 * c61 + c55 + c37 - c32 * c62 - c57 - c7 * c61 - c7 * c63;
    const double gz110000 = c3 * c58 - c10 * c59 - c6 * c54 - c5 * c60;
    const double gz101000 = c3 * c61 - c10 * c62 - c7 * c54 - c5 * c63;
    const double gz011000 = c25 * c61 - c26 * c62 - c7 * c58 - c6 * c63;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz110000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz011000;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gz200000 - 0.5 * gz020000 + gz002000;
    gz[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz101000;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gz200000 - std::sqrt(0.75) * gz020000;
}
