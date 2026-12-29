/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_11_3(double ae,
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
    const double c28 = -((c14 * be * c6) / c1 + c26 * c20) + c6 * c14;
    const double c29 = c25 * c16 - c26 * c22;
    const double c30 = c3 * c27 + c28 - c10 * c29;
    const double c31 = (ae * zA + be * zB) / c1;
    const double c32 = c31 - zB;
    const double c33 = c31 - zC;
    const double c34 = c32 * c12 - c33 * c16;
    const double c35 = -((c14 * be * c7) / c1 + c33 * c20) + c7 * c14;
    const double c36 = c32 * c16 - c33 * c22;
    const double c37 = c3 * c34 + c35 - c10 * c36;
    const double c38 = c25 * c34 - c26 * c36;
    const double gx100100 = c3 * c17 + c19 +
                            -((c14 * be * c5) / c1 + c10 * c20) + c5 * c14 -
                            c10 * (c3 * c16 + c20 - c10 * c22) - c23 - c5 * c17;
    const double gx100010 = c30 - c5 * c27;
    const double gx100001 = c37 - c5 * c34;
    const double gx010100 = c30 - c6 * c17;
    const double gx010010 = c25 * c27 + c19 - c26 * c29 - c23 - c6 * c27;
    const double gx010001 = c38 - c6 * c34;
    const double gx001100 = c37 - c7 * c17;
    const double gx001010 = c38 - c7 * c27;
    const double gx001001 = c32 * c34 + c19 - c33 * c36 - c23 - c7 * c34;
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx100100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += gx100010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += gx100001;
    gx[(Ai + 1) * matrix_size + Bi + 0] += gx010100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += gx010010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += gx010001;
    gx[(Ai + 2) * matrix_size + Bi + 0] += gx001100;
    gx[(Ai + 2) * matrix_size + Bi + 1] += gx001010;
    gx[(Ai + 2) * matrix_size + Bi + 2] += gx001001;
    const double c39 = 4. * c9 * c26;
    const double c40 = c4 * c39;
    const double c41 = c15 * c39;
    const double c42 = c3 * c40 - c10 * c41;
    const double c43 = c40 / c18;
    const double c44 = c21 * c39;
    const double c45 = c41 / c18;
    const double c46 = c25 * c40 + c14 - c26 * c41;
    const double c47 = c25 * c41 + c20 - c26 * c44;
    const double c48 = c3 * c46 - c10 * c47;
    const double c49 = c32 * c40 - c33 * c41;
    const double c50 = c32 * c41 - c33 * c44;
    const double c51 = c3 * c49 - c10 * c50;
    const double c52 = c25 * c49 + c35 - c26 * c50;
    const double gy100100 =
        c3 * c42 + c43 - c10 * (c3 * c41 - c10 * c44) - c45 - c5 * c42;
    const double gy100010 = c48 - c5 * c46;
    const double gy100001 = c51 - c5 * c49;
    const double gy010100 = c48 - c6 * c42;
    const double gy010010 = c25 * c46 + c43 + c28 - c26 * c47 - c45 - c6 * c46;
    const double gy010001 = c52 - c6 * c49;
    const double gy001100 = c51 - c7 * c42;
    const double gy001010 = c52 - c7 * c46;
    const double gy001001 = c32 * c49 + c43 - c33 * c50 - c45 - c7 * c49;
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy100100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += gy100010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += gy100001;
    gy[(Ai + 1) * matrix_size + Bi + 0] += gy010100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += gy010010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += gy010001;
    gy[(Ai + 2) * matrix_size + Bi + 0] += gy001100;
    gy[(Ai + 2) * matrix_size + Bi + 1] += gy001010;
    gy[(Ai + 2) * matrix_size + Bi + 2] += gy001001;
    const double c53 = 4. * c9 * c33;
    const double c54 = c4 * c53;
    const double c55 = c15 * c53;
    const double c56 = c3 * c54 - c10 * c55;
    const double c57 = c54 / c18;
    const double c58 = c21 * c53;
    const double c59 = c55 / c18;
    const double c60 = c25 * c54 - c26 * c55;
    const double c61 = c25 * c55 - c26 * c58;
    const double c62 = c3 * c60 - c10 * c61;
    const double c63 = c32 * c54 + c14 - c33 * c55;
    const double c64 = c32 * c55 + c20 - c33 * c58;
    const double c65 = c3 * c63 - c10 * c64;
    const double c66 = c25 * c63 - c26 * c64;
    const double gz100100 =
        c3 * c56 + c57 - c10 * (c3 * c55 - c10 * c58) - c59 - c5 * c56;
    const double gz100010 = c62 - c5 * c60;
    const double gz100001 = c65 - c5 * c63;
    const double gz010100 = c62 - c6 * c56;
    const double gz010010 = c25 * c60 + c57 - c26 * c61 - c59 - c6 * c60;
    const double gz010001 = c66 - c6 * c63;
    const double gz001100 = c65 - c7 * c56;
    const double gz001010 = c66 - c7 * c60;
    const double gz001001 = c32 * c63 + c57 + c35 - c33 * c64 - c59 - c7 * c63;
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
