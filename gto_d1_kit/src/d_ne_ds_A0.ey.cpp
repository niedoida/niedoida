/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_20_1(double ae,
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
    const double c15 = -((c9 * c10) / c6 + c12 * c14);
    const double c16 = c15 + c2 * c9;
    const double c17 = c11 - xB;
    const double c18 = (c9 * ae) / c6;
    const double c19 = c2 * c5;
    const double c20 = ae * c12;
    const double c21 = c7 * 4. * Pi;
    const double c22 = -(((c1 * c19) / c6 + c13 * c20) * c21) / c6;
    const double c23 = (c14 * ae) / c6;
    const double c24 = bs[2];
    const double c25 = -(((c13 * c19) / c6 + c24 * c20) * c21) / c6;
    const double c26 = c18 + c17 * c22 - c23 - c12 * c25;
    const double c27 = 2. * c6;
    const double c28 = c22 / c27;
    const double c29 = (c24 * c8) / c6;
    const double c30 = (c29 * ae) / c6;
    const double c31 = bs[3];
    const double c32 = -(((c24 * c19) / c6 + c31 * c20) * c21) / c6;
    const double c33 = c25 / c27;
    const double c34 = (ae * yA + be * yB) / c6;
    const double c35 = c34 - yB;
    const double c36 = c34 - yC;
    const double c37 = c35 * c22 - c36 * c25;
    const double c38 = c35 * c25 - c36 * c32;
    const double c39 = c37 - c3 * c22;
    const double c40 = (ae * zA + be * zB) / c6;
    const double c41 = c40 - zB;
    const double c42 = c40 - zC;
    const double c43 = c41 * c22 - c42 * c25;
    const double c44 = c41 * c25 - c42 * c32;
    const double c45 = c43 - c4 * c22;
    const double c46 = be * c3;
    const double c47 = -((c9 * c46) / c6 + c36 * c14);
    const double c48 = c47 + c3 * c9;
    const double c49 = (c48 * ae) / c6;
    const double c50 = ((-((c14 * c46) / c6 + c36 * c29) + c3 * c14) * ae) / c6;
    const double c51 = be * c4;
    const double c52 = -((c9 * c51) / c6 + c42 * c14);
    const double c53 = c52 + c4 * c9;
    const double c54 = (c53 * ae) / c6;
    const double c55 = ((-((c14 * c51) / c6 + c42 * c29) + c4 * c14) * ae) / c6;
    const double gx200000 =
        (c16 * ae) / c6 + c17 * c26 + c28 -
        ((-((c14 * c10) / c6 + c12 * c29) + c2 * c14) * ae) / c6 -
        c12 * (c23 + c17 * c25 - c30 - c12 * c32) - c33 - c16 - c2 * c26 - c15 -
        c2 * (c26 - c9 - c2 * c22);
    const double gx020000 =
        c35 * c37 + c28 - c36 * c38 - c33 - c3 * c37 - c3 * c39;
    const double gx002000 =
        c41 * c43 + c28 - c42 * c44 - c33 - c4 * c43 - c4 * c45;
    const double gx110000 =
        c49 + c17 * c37 - c50 - c12 * c38 - c3 * c26 - c47 - c2 * c39;
    const double gx101000 =
        c54 + c17 * c43 - c55 - c12 * c44 - c4 * c26 - c52 - c2 * c45;
    const double gx011000 = c35 * c43 - c36 * c44 - c4 * c37 - c3 * c45;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx110000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx011000;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gx200000 - 0.5 * gx020000 + gx002000;
    gx[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx101000;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gx200000 - std::sqrt(0.75) * gx020000;
    const double c56 = c3 * c5;
    const double c57 = ae * c36;
    const double c58 = -(((c1 * c56) / c6 + c13 * c57) * c21) / c6;
    const double c59 = -(((c13 * c56) / c6 + c24 * c57) * c21) / c6;
    const double c60 = c17 * c58 - c12 * c59;
    const double c61 = c58 / c27;
    const double c62 = -(((c24 * c56) / c6 + c31 * c57) * c21) / c6;
    const double c63 = c59 / c27;
    const double c64 = c18 + c35 * c58 - c23 - c36 * c59;
    const double c65 = c23 + c35 * c59 - c30 - c36 * c62;
    const double c66 = c64 - c9 - c3 * c58;
    const double c67 = c41 * c58 - c42 * c59;
    const double c68 = c41 * c59 - c42 * c62;
    const double c69 = c67 - c4 * c58;
    const double gy200000 = c17 * c60 + c61 - c12 * (c17 * c59 - c12 * c62) -
                            c63 - c2 * c60 - c2 * (c60 - c2 * c58);
    const double gy020000 = c49 + c35 * c64 + c61 - c50 - c36 * c65 - c63 -
                            c48 - c3 * c64 - c47 - c3 * c66;
    const double gy002000 =
        c41 * c67 + c61 - c42 * c68 - c63 - c4 * c67 - c4 * c69;
    const double gy110000 = c17 * c64 - c12 * c65 - c16 - c3 * c60 - c2 * c66;
    const double gy101000 = c17 * c67 - c12 * c68 - c4 * c60 - c2 * c69;
    const double gy011000 =
        c54 + c35 * c67 - c55 - c36 * c68 - c4 * c64 - c52 - c3 * c69;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy110000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy011000;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gy200000 - 0.5 * gy020000 + gy002000;
    gy[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy101000;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gy200000 - std::sqrt(0.75) * gy020000;
    const double c70 = c4 * c5;
    const double c71 = ae * c42;
    const double c72 = -(((c1 * c70) / c6 + c13 * c71) * c21) / c6;
    const double c73 = -(((c13 * c70) / c6 + c24 * c71) * c21) / c6;
    const double c74 = c17 * c72 - c12 * c73;
    const double c75 = c72 / c27;
    const double c76 = -(((c24 * c70) / c6 + c31 * c71) * c21) / c6;
    const double c77 = c73 / c27;
    const double c78 = c35 * c72 - c36 * c73;
    const double c79 = c35 * c73 - c36 * c76;
    const double c80 = c78 - c3 * c72;
    const double c81 = c18 + c41 * c72 - c23 - c42 * c73;
    const double c82 = c23 + c41 * c73 - c30 - c42 * c76;
    const double c83 = c81 - c9 - c4 * c72;
    const double gz200000 = c17 * c74 + c75 - c12 * (c17 * c73 - c12 * c76) -
                            c77 - c2 * c74 - c2 * (c74 - c2 * c72);
    const double gz020000 =
        c35 * c78 + c75 - c36 * c79 - c77 - c3 * c78 - c3 * c80;
    const double gz002000 = c54 + c41 * c81 + c75 - c55 - c42 * c82 - c77 -
                            c53 - c4 * c81 - c52 - c4 * c83;
    const double gz110000 = c17 * c78 - c12 * c79 - c3 * c74 - c2 * c80;
    const double gz101000 = c17 * c81 - c12 * c82 - c16 - c4 * c74 - c2 * c83;
    const double gz011000 = c35 * c81 - c36 * c82 - c48 - c4 * c78 - c3 * c83;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz110000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz011000;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gz200000 - 0.5 * gz020000 + gz002000;
    gz[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz101000;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gz200000 - std::sqrt(0.75) * gz020000;
}
