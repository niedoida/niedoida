/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_11_1(double ae,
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
    const double c15 = -((c9 * c10) / c6 + c12 * c14) + c2 * c9;
    const double c16 = c11 - xB;
    const double c17 = (c9 * ae) / c6;
    const double c18 = c2 * c5;
    const double c19 = ae * c12;
    const double c20 = c7 * 4. * Pi;
    const double c21 = -(((c1 * c18) / c6 + c13 * c19) * c20) / c6;
    const double c22 = (c14 * ae) / c6;
    const double c23 = bs[2];
    const double c24 = -(((c13 * c18) / c6 + c23 * c19) * c20) / c6;
    const double c25 = c17 + c16 * c21 - c22 - c12 * c24;
    const double c26 = 2. * c6;
    const double c27 = c21 / c26;
    const double c28 = (c23 * c8) / c6;
    const double c29 = (c28 * ae) / c6;
    const double c30 = bs[3];
    const double c31 = -(((c23 * c18) / c6 + c30 * c19) * c20) / c6;
    const double c32 = c24 / c26;
    const double c33 = be * c3;
    const double c34 = (ae * yA + be * yB) / c6;
    const double c35 = c34 - yC;
    const double c36 = -((c9 * c33) / c6 + c35 * c14) + c3 * c9;
    const double c37 = (c36 * ae) / c6;
    const double c38 = c34 - yB;
    const double c39 = c38 * c21 - c35 * c24;
    const double c40 = ((-((c14 * c33) / c6 + c35 * c28) + c3 * c14) * ae) / c6;
    const double c41 = c38 * c24 - c35 * c31;
    const double c42 = c37 + c16 * c39 - c40 - c12 * c41;
    const double c43 = be * c4;
    const double c44 = (ae * zA + be * zB) / c6;
    const double c45 = c44 - zC;
    const double c46 = -((c9 * c43) / c6 + c45 * c14) + c4 * c9;
    const double c47 = (c46 * ae) / c6;
    const double c48 = c44 - zB;
    const double c49 = c48 * c21 - c45 * c24;
    const double c50 = ((-((c14 * c43) / c6 + c45 * c28) + c4 * c14) * ae) / c6;
    const double c51 = c48 * c24 - c45 * c31;
    const double c52 = c47 + c16 * c49 - c50 - c12 * c51;
    const double c53 = c38 * c49 - c35 * c51;
    const double gx100100 =
        (c15 * ae) / c6 + c16 * c25 + c27 -
        ((-((c14 * c10) / c6 + c12 * c28) + c2 * c14) * ae) / c6 -
        c12 * (c22 + c16 * c24 - c29 - c12 * c31) - c32 - c15 - c2 * c25;
    const double gx100010 = c42 - c36 - c2 * c39;
    const double gx100001 = c52 - c46 - c2 * c49;
    const double gx010100 = c42 - c3 * c25;
    const double gx010010 = c38 * c39 + c27 - c35 * c41 - c32 - c3 * c39;
    const double gx010001 = c53 - c3 * c49;
    const double gx001100 = c52 - c4 * c25;
    const double gx001010 = c53 - c4 * c39;
    const double gx001001 = c48 * c49 + c27 - c45 * c51 - c32 - c4 * c49;
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx100100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += gx100010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += gx100001;
    gx[(Ai + 1) * matrix_size + Bi + 0] += gx010100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += gx010010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += gx010001;
    gx[(Ai + 2) * matrix_size + Bi + 0] += gx001100;
    gx[(Ai + 2) * matrix_size + Bi + 1] += gx001010;
    gx[(Ai + 2) * matrix_size + Bi + 2] += gx001001;
    const double c54 = c3 * c5;
    const double c55 = ae * c35;
    const double c56 = -(((c1 * c54) / c6 + c13 * c55) * c20) / c6;
    const double c57 = -(((c13 * c54) / c6 + c23 * c55) * c20) / c6;
    const double c58 = c16 * c56 - c12 * c57;
    const double c59 = c56 / c26;
    const double c60 = -(((c23 * c54) / c6 + c30 * c55) * c20) / c6;
    const double c61 = c57 / c26;
    const double c62 = c17 + c38 * c56 - c22 - c35 * c57;
    const double c63 = c22 + c38 * c57 - c29 - c35 * c60;
    const double c64 = c16 * c62 - c12 * c63;
    const double c65 = c48 * c56 - c45 * c57;
    const double c66 = c48 * c57 - c45 * c60;
    const double c67 = c16 * c65 - c12 * c66;
    const double c68 = c47 + c38 * c65 - c50 - c35 * c66;
    const double gy100100 =
        c16 * c58 + c59 - c12 * (c16 * c57 - c12 * c60) - c61 - c2 * c58;
    const double gy100010 = c64 - c2 * c62;
    const double gy100001 = c67 - c2 * c65;
    const double gy010100 = c64 - c15 - c3 * c58;
    const double gy010010 =
        c37 + c38 * c62 + c59 - c40 - c35 * c63 - c61 - c36 - c3 * c62;
    const double gy010001 = c68 - c46 - c3 * c65;
    const double gy001100 = c67 - c4 * c58;
    const double gy001010 = c68 - c4 * c62;
    const double gy001001 = c48 * c65 + c59 - c45 * c66 - c61 - c4 * c65;
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy100100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += gy100010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += gy100001;
    gy[(Ai + 1) * matrix_size + Bi + 0] += gy010100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += gy010010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += gy010001;
    gy[(Ai + 2) * matrix_size + Bi + 0] += gy001100;
    gy[(Ai + 2) * matrix_size + Bi + 1] += gy001010;
    gy[(Ai + 2) * matrix_size + Bi + 2] += gy001001;
    const double c69 = c4 * c5;
    const double c70 = ae * c45;
    const double c71 = -(((c1 * c69) / c6 + c13 * c70) * c20) / c6;
    const double c72 = -(((c13 * c69) / c6 + c23 * c70) * c20) / c6;
    const double c73 = c16 * c71 - c12 * c72;
    const double c74 = c71 / c26;
    const double c75 = -(((c23 * c69) / c6 + c30 * c70) * c20) / c6;
    const double c76 = c72 / c26;
    const double c77 = c38 * c71 - c35 * c72;
    const double c78 = c38 * c72 - c35 * c75;
    const double c79 = c16 * c77 - c12 * c78;
    const double c80 = c17 + c48 * c71 - c22 - c45 * c72;
    const double c81 = c22 + c48 * c72 - c29 - c45 * c75;
    const double c82 = c16 * c80 - c12 * c81;
    const double c83 = c38 * c80 - c35 * c81;
    const double gz100100 =
        c16 * c73 + c74 - c12 * (c16 * c72 - c12 * c75) - c76 - c2 * c73;
    const double gz100010 = c79 - c2 * c77;
    const double gz100001 = c82 - c2 * c80;
    const double gz010100 = c79 - c3 * c73;
    const double gz010010 = c38 * c77 + c74 - c35 * c78 - c76 - c3 * c77;
    const double gz010001 = c83 - c3 * c80;
    const double gz001100 = c82 - c15 - c4 * c73;
    const double gz001010 = c83 - c36 - c4 * c77;
    const double gz001001 =
        c47 + c48 * c80 + c74 - c50 - c45 * c81 - c76 - c46 - c4 * c80;
    gz[(Ai + 0) * matrix_size + Bi + 0] += gz100100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += gz100010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += gz100001;
    gz[(Ai + 1) * matrix_size + Bi + 0] += gz010100;
    gz[(Ai + 1) * matrix_size + Bi + 1] += gz010010;
    gz[(Ai + 1) * matrix_size + Bi + 2] += gz010001;
    gz[(Ai + 2) * matrix_size + Bi + 0] += gz001100;
    gz[(Ai + 2) * matrix_size + Bi + 1] += gz001010;
    gz[(Ai + 2) * matrix_size + Bi + 2] += gz001001;
}
