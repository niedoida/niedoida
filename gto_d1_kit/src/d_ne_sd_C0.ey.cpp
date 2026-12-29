/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_02_3(double ae,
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
    const double c17 = 2. * c1;
    const double c18 = c12 / c17;
    const double c19 = (c15 * c13) / c1;
    const double c20 = bs[3];
    const double c21 = c20 * c11;
    const double c22 = c16 / c17;
    const double c23 = (ae * yA + be * yB) / c1;
    const double c24 = c23 - yB;
    const double c25 = c23 - yC;
    const double c26 = c24 * c12 - c25 * c16;
    const double c27 = c24 * c16 - c25 * c21;
    const double c28 = (ae * zA + be * zB) / c1;
    const double c29 = c28 - zB;
    const double c30 = c28 - zC;
    const double c31 = c29 * c12 - c30 * c16;
    const double c32 = c29 * c16 - c30 * c21;
    const double c33 = -((c14 * be * c6) / c1 + c25 * c19) + c6 * c14;
    const double c34 = -((c14 * be * c7) / c1 + c30 * c19) + c7 * c14;
    const double gx000200 = c3 * (c3 * c12 + c14 - c10 * c16) + c18 +
                            -((c14 * be * c5) / c1 + c10 * c19) + c5 * c14 -
                            c10 * (c3 * c16 + c19 - c10 * c21) - c22;
    const double gx000020 = c24 * c26 + c18 - c25 * c27 - c22;
    const double gx000002 = c29 * c31 + c18 - c30 * c32 - c22;
    const double gx000110 = c3 * c26 + c33 - c10 * c27;
    const double gx000101 = c3 * c31 + c34 - c10 * c32;
    const double gx000011 = c24 * c31 - c25 * c32;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx000110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx000011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gx000200 - 0.5 * gx000020 + gx000002;
    gx[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gx000101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gx000200 - std::sqrt(0.75) * gx000020;
    const double c35 = 4. * c9 * c25;
    const double c36 = c4 * c35;
    const double c37 = c15 * c35;
    const double c38 = c36 / c17;
    const double c39 = c20 * c35;
    const double c40 = c37 / c17;
    const double c41 = c24 * c36 + c14 - c25 * c37;
    const double c42 = c24 * c37 + c19 - c25 * c39;
    const double c43 = c29 * c36 - c30 * c37;
    const double c44 = c29 * c37 - c30 * c39;
    const double gy000200 =
        c3 * (c3 * c36 - c10 * c37) + c38 - c10 * (c3 * c37 - c10 * c39) - c40;
    const double gy000020 = c24 * c41 + c38 + c33 - c25 * c42 - c40;
    const double gy000002 = c29 * c43 + c38 - c30 * c44 - c40;
    const double gy000110 = c3 * c41 - c10 * c42;
    const double gy000101 = c3 * c43 - c10 * c44;
    const double gy000011 = c24 * c43 + c34 - c25 * c44;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy000110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy000011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gy000200 - 0.5 * gy000020 + gy000002;
    gy[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gy000101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gy000200 - std::sqrt(0.75) * gy000020;
    const double c45 = 4. * c9 * c30;
    const double c46 = c4 * c45;
    const double c47 = c15 * c45;
    const double c48 = c46 / c17;
    const double c49 = c20 * c45;
    const double c50 = c47 / c17;
    const double c51 = c24 * c46 - c25 * c47;
    const double c52 = c24 * c47 - c25 * c49;
    const double c53 = c29 * c46 + c14 - c30 * c47;
    const double c54 = c29 * c47 + c19 - c30 * c49;
    const double gz000200 =
        c3 * (c3 * c46 - c10 * c47) + c48 - c10 * (c3 * c47 - c10 * c49) - c50;
    const double gz000020 = c24 * c51 + c48 - c25 * c52 - c50;
    const double gz000002 = c29 * c53 + c48 + c34 - c30 * c54 - c50;
    const double gz000110 = c3 * c51 - c10 * c52;
    const double gz000101 = c3 * c53 - c10 * c54;
    const double gz000011 = c24 * c53 - c25 * c54;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz000110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz000011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gz000200 - 0.5 * gz000020 + gz000002;
    gz[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gz000101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gz000200 - std::sqrt(0.75) * gz000020;
}
