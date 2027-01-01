/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_13(double ae,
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
    const double c1 = ae + be;
    const double c2 = std::sqrt(Pi / c1);
    const double c3 = 2. * c1;
    const double c4 = (-2. * be * c2) / c3;
    const double c5 = be * xAB;
    const double c6 = c2 * c5;
    const double c7 = ae * c6;
    const double c8 = std::pow(c1, 2);
    const double c9 = c4 - (-2. * c7 * c5) / c8;
    const double c10 = ae * xAB;
    const double c11 = 2. * c8;
    const double c12 = (c9 * c10) / c1 + (-4. * c7) / c11;
    const double c13 = -2. * c7;
    const double c14 = (2. * ae * c2) / c3;
    const double c15 = (c10 * c13) / c8 + c14;
    const double c16 = c2 / c3;
    const double c17 = c16 - (c10 * c6) / c8;
    const double c18 = (c12 * c10) / c1 + (c15 + c9 + 2. * ae * c17) / c3;
    const double c19 = c2 * c10;
    const double c20 = (c15 * c10) / c1 + (c13 + 2. * ae * c19) / c11;
    const double c21 = (c17 * c10) / c1 + (c19 / c1 - c6 / c1) / c3;
    const double c22 = ae * yAB;
    const double c23 = (c2 * std::pow(c22, 2)) / c8 + c16;
    const double c24 = c2 * c22;
    const double c25 = (c23 * c22) / c1 + (2. * c24) / c11;
    const double c26 = ae * zAB;
    const double c27 = (c2 * std::pow(c26, 2)) / c8 + c16;
    const double c28 = c2 * c26;
    const double c29 = (c27 * c26) / c1 + (2. * c28) / c11;
    const double c30 = (c2 * std::pow(c10, 2)) / c8 + c16;
    const double c31 = (c20 * c10) / c1 + (2. * c15 + 2. * ae * c30) / c3;
    const double c32 = be * yAB;
    const double c33 = c2 * c32;
    const double c34 = c16 - (c22 * c33) / c8;
    const double c35 = (c34 * c22) / c1 + (c24 / c1 - c33 / c1) / c3;
    const double c36 = (c35 * c22) / c1 + (c23 + 2. * c34) / c3;
    const double c37 = be * zAB;
    const double c38 = c2 * c37;
    const double c39 = c16 - (c26 * c38) / c8;
    const double c40 = (c39 * c26) / c1 + (c28 / c1 - c38 / c1) / c3;
    const double c41 = (c40 * c26) / c1 + (c27 + 2. * c39) / c3;
    const double gx100300 =
        (((c18 * c10) / c1 + (c20 + 2. * c12 + 2. * ae * c21) / c3) * Pi) / c1;
    const double gx100030 = c9 * c25 * c2;
    const double gx100003 = c9 * c2 * c29;
    const double gx100210 = (c2 * c18 * c24) / c1;
    const double gx100201 = (c18 * c2 * c28) / c1;
    const double gx100021 = (c9 * c23 * c28) / c1;
    const double gx100120 = c12 * c23 * c2;
    const double gx100102 = c12 * c2 * c27;
    const double gx100012 = (c27 * c9 * c24) / c1;
    const double gx100111 = (c12 * c24 * c28) / c8;
    const double gx010300 = -(c2 * c31 * c33) / c1;
    const double gx010030 = (c2 * c36 * c13) / c1;
    const double gx010003 = (-(c29 * -2. * c7 * c33) / c1) / c1;
    const double gx010210 = c20 * c34 * c2;
    const double gx010201 = (-(c28 * c20 * c33) / c1) / c1;
    const double gx010021 = (c35 * c13 * c28) / c8;
    const double gx010120 = c15 * c35 * c2;
    const double gx010102 = -(c27 * c15 * c33) / c1;
    const double gx010012 = (c27 * c34 * c13) / c1;
    const double gx010111 = (c15 * c34 * c28) / c1;
    const double gx001300 = -(c31 * c2 * c38) / c1;
    const double gx001030 = (-(c25 * c13 * c38) / c1) / c1;
    const double gx001003 = (c41 * c2 * c13) / c1;
    const double gx001210 = (-(c20 * c24 * c38) / c1) / c1;
    const double gx001201 = c20 * c2 * c39;
    const double gx001021 = (c39 * c23 * c13) / c1;
    const double gx001120 = -(c15 * c23 * c38) / c1;
    const double gx001102 = c15 * c2 * c40;
    const double gx001012 = (c40 * -2. * c7 * c24) / c8;
    const double gx001111 = (c39 * c15 * c24) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx100210 - std::sqrt(0.625) * gx100030);
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx100111;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx100012 -
              (std::sqrt(0.375) * gx100210 + std::sqrt(0.375) * gx100030));
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gx100003 - 1.5 * gx100201 - 1.5 * gx100021);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx100102 -
              (std::sqrt(0.375) * gx100120 + std::sqrt(0.375) * gx100300));
    gx[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gx100201 - std::sqrt(3.75) * gx100021);
    gx[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gx100300 - std::sqrt(5.625) * gx100120);
    gx[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx010210 - std::sqrt(0.625) * gx010030);
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx010111;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx010012 -
              (std::sqrt(0.375) * gx010210 + std::sqrt(0.375) * gx010030));
    gx[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (gx010003 - 1.5 * gx010201 - 1.5 * gx010021);
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx010102 -
              (std::sqrt(0.375) * gx010120 + std::sqrt(0.375) * gx010300));
    gx[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gx010201 - std::sqrt(3.75) * gx010021);
    gx[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gx010300 - std::sqrt(5.625) * gx010120);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx001210 - std::sqrt(0.625) * gx001030);
    gx[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx001111;
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx001012 -
              (std::sqrt(0.375) * gx001210 + std::sqrt(0.375) * gx001030));
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (gx001003 - 1.5 * gx001201 - 1.5 * gx001021);
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx001102 -
              (std::sqrt(0.375) * gx001120 + std::sqrt(0.375) * gx001300));
    gx[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gx001201 - std::sqrt(3.75) * gx001021);
    gx[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gx001300 - std::sqrt(5.625) * gx001120);
    const double c42 = (c21 * c10) / c1 + (c30 + 2. * c17) / c3;
    const double c43 = ae * c33;
    const double c44 = -2. * c43;
    const double c45 = (c22 * c44) / c8 + c14;
    const double c46 = (c45 * c22) / c1 + (c44 + 2. * ae * c24) / c11;
    const double c47 = (c46 * c22) / c1 + (2. * c45 + 2. * ae * c23) / c3;
    const double c48 = (c30 * c10) / c1 + (2. * c19) / c11;
    const double c49 = c4 - (-2. * c43 * c32) / c8;
    const double c50 = (c49 * c22) / c1 + (-4. * c43) / c11;
    const double c51 = (c50 * c22) / c1 + (c45 + c49 + 2. * ae * c34) / c3;
    const double gy100300 = (c2 * c42 * c44) / c1;
    const double gy100030 = -(c2 * c47 * c6) / c1;
    const double gy100003 = (-(c29 * -2. * c43 * c6) / c1) / c1;
    const double gy100210 = c21 * c45 * c2;
    const double gy100201 = (c21 * c44 * c28) / c8;
    const double gy100021 = (-(c28 * c46 * c6) / c1) / c1;
    const double gy100120 = c17 * c46 * c2;
    const double gy100102 = (c27 * c17 * c44) / c1;
    const double gy100012 = -(c27 * c45 * c6) / c1;
    const double gy100111 = (c17 * c45 * c28) / c1;
    const double gy010300 = c48 * c49 * c2;
    const double gy010030 =
        (((c51 * c22) / c1 + (c46 + 2. * c50 + 2. * ae * c35) / c3) * Pi) / c1;
    const double gy010003 = c2 * c49 * c29;
    const double gy010210 = c30 * c50 * c2;
    const double gy010201 = (c30 * c49 * c28) / c1;
    const double gy010021 = (c2 * c51 * c28) / c1;
    const double gy010120 = (c2 * c51 * c19) / c1;
    const double gy010102 = (c27 * c49 * c19) / c1;
    const double gy010012 = c2 * c50 * c27;
    const double gy010111 = (c50 * c19 * c28) / c8;
    const double gy001300 = (-(c48 * c44 * c38) / c1) / c1;
    const double gy001030 = -(c2 * c47 * c38) / c1;
    const double gy001003 = (c41 * c2 * c44) / c1;
    const double gy001210 = -(c30 * c45 * c38) / c1;
    const double gy001201 = (c39 * c30 * c44) / c1;
    const double gy001021 = c2 * c46 * c39;
    const double gy001120 = (-(c46 * c19 * c38) / c1) / c1;
    const double gy001102 = (c40 * c19 * c44) / c8;
    const double gy001012 = c2 * c45 * c40;
    const double gy001111 = (c39 * c45 * c19) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy100210 - std::sqrt(0.625) * gy100030);
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy100111;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy100012 -
              (std::sqrt(0.375) * gy100210 + std::sqrt(0.375) * gy100030));
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gy100003 - 1.5 * gy100201 - 1.5 * gy100021);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy100102 -
              (std::sqrt(0.375) * gy100120 + std::sqrt(0.375) * gy100300));
    gy[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gy100201 - std::sqrt(3.75) * gy100021);
    gy[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gy100300 - std::sqrt(5.625) * gy100120);
    gy[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy010210 - std::sqrt(0.625) * gy010030);
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy010111;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy010012 -
              (std::sqrt(0.375) * gy010210 + std::sqrt(0.375) * gy010030));
    gy[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (gy010003 - 1.5 * gy010201 - 1.5 * gy010021);
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy010102 -
              (std::sqrt(0.375) * gy010120 + std::sqrt(0.375) * gy010300));
    gy[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gy010201 - std::sqrt(3.75) * gy010021);
    gy[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gy010300 - std::sqrt(5.625) * gy010120);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy001210 - std::sqrt(0.625) * gy001030);
    gy[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy001111;
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy001012 -
              (std::sqrt(0.375) * gy001210 + std::sqrt(0.375) * gy001030));
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (gy001003 - 1.5 * gy001201 - 1.5 * gy001021);
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy001102 -
              (std::sqrt(0.375) * gy001120 + std::sqrt(0.375) * gy001300));
    gy[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gy001201 - std::sqrt(3.75) * gy001021);
    gy[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gy001300 - std::sqrt(5.625) * gy001120);
    const double c52 = ae * c38;
    const double c53 = -2. * c52;
    const double c54 = (c26 * c53) / c8 + c14;
    const double c55 = (c54 * c26) / c1 + (c53 + 2. * ae * c28) / c11;
    const double c56 = (c55 * c26) / c1 + (2. * c54 + 2. * ae * c27) / c3;
    const double c57 = c4 - (-2. * c52 * c37) / c8;
    const double c58 = (c57 * c26) / c1 + (-4. * c52) / c11;
    const double c59 = (c58 * c26) / c1 + (c54 + c57 + 2. * ae * c39) / c3;
    const double gz100300 = (c42 * c2 * c53) / c1;
    const double gz100030 = (-(-2. * c52 * c25 * c6) / c1) / c1;
    const double gz100003 = -(c56 * c5 * Pi) / c8;
    const double gz100210 = (c21 * c24 * c53) / c8;
    const double gz100201 = c21 * c2 * c54;
    const double gz100021 = -(c54 * c23 * c6) / c1;
    const double gz100120 = (c17 * c23 * c53) / c1;
    const double gz100102 = c17 * c2 * c55;
    const double gz100012 = (-(c55 * c24 * c6) / c1) / c1;
    const double gz100111 = (c54 * c17 * c24) / c1;
    const double gz010300 = (-(-2. * c52 * c48 * c33) / c1) / c1;
    const double gz010030 = (c2 * c36 * c53) / c1;
    const double gz010003 = -(c56 * c32 * Pi) / c8;
    const double gz010210 = (c30 * c34 * c53) / c1;
    const double gz010201 = -(c54 * c30 * c33) / c1;
    const double gz010021 = c2 * c35 * c54;
    const double gz010120 = (c35 * c19 * c53) / c8;
    const double gz010102 = (-(c55 * c19 * c33) / c1) / c1;
    const double gz010012 = c2 * c34 * c55;
    const double gz010111 = (c54 * c34 * c19) / c1;
    const double gz001300 = c48 * c2 * c57;
    const double gz001030 = c2 * c25 * c57;
    const double gz001003 =
        (((c59 * c26) / c1 + (c55 + 2. * c58 + 2. * ae * c40) / c3) * Pi) / c1;
    const double gz001210 = (c57 * c30 * c24) / c1;
    const double gz001201 = c30 * c2 * c58;
    const double gz001021 = c2 * c23 * c58;
    const double gz001120 = (c57 * c23 * c19) / c1;
    const double gz001102 = (c59 * c10 * Pi) / c8;
    const double gz001012 = (c59 * c22 * Pi) / c8;
    const double gz001111 = (c58 * c19 * c24) / c8;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz100210 - std::sqrt(0.625) * gz100030);
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz100111;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz100012 -
              (std::sqrt(0.375) * gz100210 + std::sqrt(0.375) * gz100030));
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gz100003 - 1.5 * gz100201 - 1.5 * gz100021);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz100102 -
              (std::sqrt(0.375) * gz100120 + std::sqrt(0.375) * gz100300));
    gz[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gz100201 - std::sqrt(3.75) * gz100021);
    gz[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gz100300 - std::sqrt(5.625) * gz100120);
    gz[(Ai + 1) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz010210 - std::sqrt(0.625) * gz010030);
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz010111;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz010012 -
              (std::sqrt(0.375) * gz010210 + std::sqrt(0.375) * gz010030));
    gz[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (gz010003 - 1.5 * gz010201 - 1.5 * gz010021);
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz010102 -
              (std::sqrt(0.375) * gz010120 + std::sqrt(0.375) * gz010300));
    gz[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gz010201 - std::sqrt(3.75) * gz010021);
    gz[(Ai + 1) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gz010300 - std::sqrt(5.625) * gz010120);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz001210 - std::sqrt(0.625) * gz001030);
    gz[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz001111;
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz001012 -
              (std::sqrt(0.375) * gz001210 + std::sqrt(0.375) * gz001030));
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (gz001003 - 1.5 * gz001201 - 1.5 * gz001021);
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz001102 -
              (std::sqrt(0.375) * gz001120 + std::sqrt(0.375) * gz001300));
    gz[(Ai + 2) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gz001201 - std::sqrt(3.75) * gz001021);
    gz[(Ai + 2) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gz001300 - std::sqrt(5.625) * gz001120);
}
