/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_11_2(double ae,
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
    const double c16 = -((c10 * c11) / c1 + c13 * c15) + c4 * c10;
    const double c17 = c12 - xB;
    const double c18 = c2 * c10;
    const double c19 = be * c13;
    const double c20 = c4 * c7;
    const double c21 = c8 * 4. * Pi;
    const double c22 = -((c14 * c19 - (c3 * c20) / c1) * c21) / c1;
    const double c23 = (c15 * be) / c1;
    const double c24 = bs[2];
    const double c25 = -((c24 * c19 - (c14 * c20) / c1) * c21) / c1;
    const double c26 = c18 + c17 * c22 - c23 - c13 * c25;
    const double c27 = 2. * c1;
    const double c28 = c22 / c27;
    const double c29 = (c24 * c9) / c1;
    const double c30 = c2 * c15;
    const double c31 = (c29 * be) / c1;
    const double c32 = bs[3];
    const double c33 = -((c32 * c19 - (c24 * c20) / c1) * c21) / c1;
    const double c34 = c25 / c27;
    const double c35 = be * c5;
    const double c36 = (ae * yA + be * yB) / c1;
    const double c37 = c36 - yC;
    const double c38 = -((c10 * c35) / c1 + c37 * c15) + c5 * c10;
    const double c39 = c2 * c38;
    const double c40 = c36 - yB;
    const double c41 = c40 * c22 - c37 * c25;
    const double c42 = ((-((c15 * c35) / c1 + c37 * c29) + c5 * c15) * be) / c1;
    const double c43 = c40 * c25 - c37 * c33;
    const double c44 = c39 + c17 * c41 - c42 - c13 * c43;
    const double c45 = be * c6;
    const double c46 = (ae * zA + be * zB) / c1;
    const double c47 = c46 - zC;
    const double c48 = -((c10 * c45) / c1 + c47 * c15) + c6 * c10;
    const double c49 = c2 * c48;
    const double c50 = c46 - zB;
    const double c51 = c50 * c22 - c47 * c25;
    const double c52 = ((-((c15 * c45) / c1 + c47 * c29) + c6 * c15) * be) / c1;
    const double c53 = c50 * c25 - c47 * c33;
    const double c54 = c49 + c17 * c51 - c52 - c13 * c53;
    const double c55 = c40 * c51 - c37 * c53;
    const double gx100100 =
        c2 * c16 + c17 * c26 + c28 -
        ((-((c15 * c11) / c1 + c13 * c29) + c4 * c15) * be) / c1 -
        c13 * (c30 + c17 * c25 - c31 - c13 * c33) - c34 + c16 - c4 * c26;
    const double gx100010 = c44 + c38 - c4 * c41;
    const double gx100001 = c54 + c48 - c4 * c51;
    const double gx010100 = c44 - c5 * c26;
    const double gx010010 = c40 * c41 + c28 - c37 * c43 - c34 - c5 * c41;
    const double gx010001 = c55 - c5 * c51;
    const double gx001100 = c54 - c6 * c26;
    const double gx001010 = c55 - c6 * c41;
    const double gx001001 = c50 * c51 + c28 - c47 * c53 - c34 - c6 * c51;
    gx[(Ai + 0) * matrix_size + Bi + 0] += gx100100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += gx100010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += gx100001;
    gx[(Ai + 1) * matrix_size + Bi + 0] += gx010100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += gx010010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += gx010001;
    gx[(Ai + 2) * matrix_size + Bi + 0] += gx001100;
    gx[(Ai + 2) * matrix_size + Bi + 1] += gx001010;
    gx[(Ai + 2) * matrix_size + Bi + 2] += gx001001;
    const double c56 = be * c37;
    const double c57 = c5 * c7;
    const double c58 = -((c14 * c56 - (c3 * c57) / c1) * c21) / c1;
    const double c59 = -((c24 * c56 - (c14 * c57) / c1) * c21) / c1;
    const double c60 = c17 * c58 - c13 * c59;
    const double c61 = c58 / c27;
    const double c62 = -((c32 * c56 - (c24 * c57) / c1) * c21) / c1;
    const double c63 = c59 / c27;
    const double c64 = c18 + c40 * c58 - c23 - c37 * c59;
    const double c65 = c30 + c40 * c59 - c31 - c37 * c62;
    const double c66 = c17 * c64 - c13 * c65;
    const double c67 = c50 * c58 - c47 * c59;
    const double c68 = c50 * c59 - c47 * c62;
    const double c69 = c17 * c67 - c13 * c68;
    const double c70 = c49 + c40 * c67 - c52 - c37 * c68;
    const double gy100100 =
        c17 * c60 + c61 - c13 * (c17 * c59 - c13 * c62) - c63 - c4 * c60;
    const double gy100010 = c66 - c4 * c64;
    const double gy100001 = c69 - c4 * c67;
    const double gy010100 = c66 + c16 - c5 * c60;
    const double gy010010 =
        c39 + c40 * c64 + c61 - c42 - c37 * c65 - c63 + c38 - c5 * c64;
    const double gy010001 = c70 + c48 - c5 * c67;
    const double gy001100 = c69 - c6 * c60;
    const double gy001010 = c70 - c6 * c64;
    const double gy001001 = c50 * c67 + c61 - c47 * c68 - c63 - c6 * c67;
    gy[(Ai + 0) * matrix_size + Bi + 0] += gy100100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += gy100010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += gy100001;
    gy[(Ai + 1) * matrix_size + Bi + 0] += gy010100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += gy010010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += gy010001;
    gy[(Ai + 2) * matrix_size + Bi + 0] += gy001100;
    gy[(Ai + 2) * matrix_size + Bi + 1] += gy001010;
    gy[(Ai + 2) * matrix_size + Bi + 2] += gy001001;
    const double c71 = be * c47;
    const double c72 = c6 * c7;
    const double c73 = -((c14 * c71 - (c3 * c72) / c1) * c21) / c1;
    const double c74 = -((c24 * c71 - (c14 * c72) / c1) * c21) / c1;
    const double c75 = c17 * c73 - c13 * c74;
    const double c76 = c73 / c27;
    const double c77 = -((c32 * c71 - (c24 * c72) / c1) * c21) / c1;
    const double c78 = c74 / c27;
    const double c79 = c40 * c73 - c37 * c74;
    const double c80 = c40 * c74 - c37 * c77;
    const double c81 = c17 * c79 - c13 * c80;
    const double c82 = c18 + c50 * c73 - c23 - c47 * c74;
    const double c83 = c30 + c50 * c74 - c31 - c47 * c77;
    const double c84 = c17 * c82 - c13 * c83;
    const double c85 = c40 * c82 - c37 * c83;
    const double gz100100 =
        c17 * c75 + c76 - c13 * (c17 * c74 - c13 * c77) - c78 - c4 * c75;
    const double gz100010 = c81 - c4 * c79;
    const double gz100001 = c84 - c4 * c82;
    const double gz010100 = c81 - c5 * c75;
    const double gz010010 = c40 * c79 + c76 - c37 * c80 - c78 - c5 * c79;
    const double gz010001 = c85 - c5 * c82;
    const double gz001100 = c84 + c16 - c6 * c75;
    const double gz001010 = c85 + c38 - c6 * c79;
    const double gz001001 =
        c49 + c50 * c82 + c76 - c52 - c47 * c83 - c78 + c48 - c6 * c82;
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
