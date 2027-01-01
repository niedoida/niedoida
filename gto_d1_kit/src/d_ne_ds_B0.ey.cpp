/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_20_2(double ae,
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
    const double c16 = -((c10 * c11) / c1 + c13 * c15);
    const double c17 = c16 + c4 * c10;
    const double c18 = c12 - xB;
    const double c19 = c2 * c10;
    const double c20 = be * c13;
    const double c21 = c4 * c7;
    const double c22 = c8 * 4. * Pi;
    const double c23 = -((c14 * c20 - (c3 * c21) / c1) * c22) / c1;
    const double c24 = (c15 * be) / c1;
    const double c25 = bs[2];
    const double c26 = -((c25 * c20 - (c14 * c21) / c1) * c22) / c1;
    const double c27 = c19 + c18 * c23 - c24 - c13 * c26;
    const double c28 = 2. * c1;
    const double c29 = c23 / c28;
    const double c30 = (c25 * c9) / c1;
    const double c31 = c2 * c15;
    const double c32 = (c30 * be) / c1;
    const double c33 = bs[3];
    const double c34 = -((c33 * c20 - (c25 * c21) / c1) * c22) / c1;
    const double c35 = c26 / c28;
    const double c36 = (ae * yA + be * yB) / c1;
    const double c37 = c36 - yB;
    const double c38 = c36 - yC;
    const double c39 = c37 * c23 - c38 * c26;
    const double c40 = c37 * c26 - c38 * c34;
    const double c41 = c39 - c5 * c23;
    const double c42 = (ae * zA + be * zB) / c1;
    const double c43 = c42 - zB;
    const double c44 = c42 - zC;
    const double c45 = c43 * c23 - c44 * c26;
    const double c46 = c43 * c26 - c44 * c34;
    const double c47 = c45 - c6 * c23;
    const double c48 = be * c5;
    const double c49 = -((c10 * c48) / c1 + c38 * c15);
    const double c50 = c49 + c5 * c10;
    const double c51 = c2 * c50;
    const double c52 = ((-((c15 * c48) / c1 + c38 * c30) + c5 * c15) * be) / c1;
    const double c53 = be * c6;
    const double c54 = -((c10 * c53) / c1 + c44 * c15);
    const double c55 = c54 + c6 * c10;
    const double c56 = c2 * c55;
    const double c57 = ((-((c15 * c53) / c1 + c44 * c30) + c6 * c15) * be) / c1;
    const double gx200000 =
        c2 * c17 + c18 * c27 + c29 -
        ((-((c15 * c11) / c1 + c13 * c30) + c4 * c15) * be) / c1 -
        c13 * (c31 + c18 * c26 - c32 - c13 * c34) - c35 + c17 - c4 * c27 + c16 -
        c4 * (c27 + c10 - c4 * c23);
    const double gx020000 =
        c37 * c39 + c29 - c38 * c40 - c35 - c5 * c39 - c5 * c41;
    const double gx002000 =
        c43 * c45 + c29 - c44 * c46 - c35 - c6 * c45 - c6 * c47;
    const double gx110000 =
        c51 + c18 * c39 - c52 - c13 * c40 - c5 * c27 + c49 - c4 * c41;
    const double gx101000 =
        c56 + c18 * c45 - c57 - c13 * c46 - c6 * c27 + c54 - c4 * c47;
    const double gx011000 = c37 * c45 - c38 * c46 - c6 * c39 - c5 * c47;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx110000;
    gx[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx011000;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gx200000 - 0.5 * gx020000 + gx002000;
    gx[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx101000;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gx200000 - std::sqrt(0.75) * gx020000;
    const double c58 = be * c38;
    const double c59 = c5 * c7;
    const double c60 = -((c14 * c58 - (c3 * c59) / c1) * c22) / c1;
    const double c61 = -((c25 * c58 - (c14 * c59) / c1) * c22) / c1;
    const double c62 = c18 * c60 - c13 * c61;
    const double c63 = c60 / c28;
    const double c64 = -((c33 * c58 - (c25 * c59) / c1) * c22) / c1;
    const double c65 = c61 / c28;
    const double c66 = c19 + c37 * c60 - c24 - c38 * c61;
    const double c67 = c31 + c37 * c61 - c32 - c38 * c64;
    const double c68 = c66 + c10 - c5 * c60;
    const double c69 = c43 * c60 - c44 * c61;
    const double c70 = c43 * c61 - c44 * c64;
    const double c71 = c69 - c6 * c60;
    const double gy200000 = c18 * c62 + c63 - c13 * (c18 * c61 - c13 * c64) -
                            c65 - c4 * c62 - c4 * (c62 - c4 * c60);
    const double gy020000 = c51 + c37 * c66 + c63 - c52 - c38 * c67 - c65 +
                            c50 - c5 * c66 + c49 - c5 * c68;
    const double gy002000 =
        c43 * c69 + c63 - c44 * c70 - c65 - c6 * c69 - c6 * c71;
    const double gy110000 = c18 * c66 - c13 * c67 + c17 - c5 * c62 - c4 * c68;
    const double gy101000 = c18 * c69 - c13 * c70 - c6 * c62 - c4 * c71;
    const double gy011000 =
        c56 + c37 * c69 - c57 - c38 * c70 - c6 * c66 + c54 - c5 * c71;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy110000;
    gy[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy011000;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gy200000 - 0.5 * gy020000 + gy002000;
    gy[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy101000;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gy200000 - std::sqrt(0.75) * gy020000;
    const double c72 = be * c44;
    const double c73 = c6 * c7;
    const double c74 = -((c14 * c72 - (c3 * c73) / c1) * c22) / c1;
    const double c75 = -((c25 * c72 - (c14 * c73) / c1) * c22) / c1;
    const double c76 = c18 * c74 - c13 * c75;
    const double c77 = c74 / c28;
    const double c78 = -((c33 * c72 - (c25 * c73) / c1) * c22) / c1;
    const double c79 = c75 / c28;
    const double c80 = c37 * c74 - c38 * c75;
    const double c81 = c37 * c75 - c38 * c78;
    const double c82 = c80 - c5 * c74;
    const double c83 = c19 + c43 * c74 - c24 - c44 * c75;
    const double c84 = c31 + c43 * c75 - c32 - c44 * c78;
    const double c85 = c83 + c10 - c6 * c74;
    const double gz200000 = c18 * c76 + c77 - c13 * (c18 * c75 - c13 * c78) -
                            c79 - c4 * c76 - c4 * (c76 - c4 * c74);
    const double gz020000 =
        c37 * c80 + c77 - c38 * c81 - c79 - c5 * c80 - c5 * c82;
    const double gz002000 = c56 + c43 * c83 + c77 - c57 - c44 * c84 - c79 +
                            c55 - c6 * c83 + c54 - c6 * c85;
    const double gz110000 = c18 * c80 - c13 * c81 - c5 * c76 - c4 * c82;
    const double gz101000 = c18 * c83 - c13 * c84 + c17 - c6 * c76 - c4 * c85;
    const double gz011000 = c37 * c83 - c38 * c84 + c50 - c6 * c80 - c5 * c85;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz110000;
    gz[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz011000;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gz200000 - 0.5 * gz020000 + gz002000;
    gz[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz101000;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gz200000 - std::sqrt(0.75) * gz020000;
}
