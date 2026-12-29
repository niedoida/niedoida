/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_03(double ae,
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
    const double c3 = be * xAB;
    const double c4 = ae * c2 * c3;
    const double c5 = -2. * c4;
    const double c6 = 2. * c1;
    const double c7 = (-2. * be * c2) / c6;
    const double c8 = std::pow(c1, 2);
    const double c9 = ae * (c7 - (-2. * c4 * c3) / c8);
    const double c10 = ae * ((-(4. * be * c5) / c1) / c6 - (2. * c9 * c3) / c1);
    const double c11 = ae * xAB;
    const double c12 = 2. * c9;
    const double c13 = (2. * c10 * c11) / c1 + (6. * ae * c12) / c6;
    const double c14 = 2. * c8;
    const double c15 = (2. * c9 * c11) / c1 + (4. * ae * c5) / c14;
    const double c16 = (c13 * c11) / c1 + (2. * c10 + 6. * ae * c15) / c6;
    const double c17 = (2. * ae * c2) / c6;
    const double c18 = (c11 * c5) / c8 + c17;
    const double c19 = c2 * c11;
    const double c20 = (c18 * c11) / c1 + (c5 + 2. * ae * c19) / c14;
    const double c21 = c2 / c6;
    const double c22 = (c2 * std::pow(c11, 2)) / c8 + c21;
    const double c23 = (c20 * c11) / c1 + (2. * c18 + 2. * ae * c22) / c6;
    const double c24 = std::pow(ae, 2);
    const double c25 = be * yAB;
    const double c26 = 2. * c1;
    const double c27 = 1. / c26;
    const double c28 = ae - 2. * c24 * (std::pow(c25 / c1, 2) + c27);
    const double c29 = c28 * c2;
    const double c30 = be * zAB;
    const double c31 = (ae - 2. * c24 * (std::pow(c30 / c1, 2) + c27)) * c2;
    const double c32 = ae * yAB;
    const double c33 = c2 * c32;
    const double c34 = (c29 * c32) / c1 + (ae * 2. * be * c33) / c8;
    const double c35 = (c2 * std::pow(c32, 2)) / c8 + c21;
    const double c36 =
        (c34 * c32) / c1 + c29 / c26 + ((2. * be * c35 - c2) * ae) / c1;
    const double c37 = (c35 * c32) / c1 + (2. * c33) / c14;
    const double c38 = c36 * c32 + c34 + (2. * be * c37 - (2. * c33) / c1) * ae;
    const double c39 = ae * zAB;
    const double c40 = (c2 * std::pow(c39, 2)) / c8 + c21;
    const double c41 = c2 * c39;
    const double c42 = (c40 * c39) / c1 + (2. * c41) / c14;
    const double c43 = (c31 * c39) / c1 + (ae * 2. * be * c41) / c8;
    const double c44 =
        (c43 * c39) / c1 + c31 / c26 + ((2. * be * c40 - c2) * ae) / c1;
    const double c45 = c44 * c39 + c43 + (2. * be * c42 - (2. * c41) / c1) * ae;
    const double gx000300 =
        (-0.5 *
         ((c16 * c11) / c1 +
          (2. * c13 +
           6. * ae * ((c15 * c11) / c1 + (c12 + 4. * ae * c18) / c6)) /
              c6) *
         Pi) /
            c1 +
        c23 * c29 * c2 + c23 * c2 * c31;
    const double gx000030 =
        (c2 * -2. * c4 * c38) / c8 - c10 * c37 * c2 + (c31 * c37 * c5) / c1;
    const double gx000003 =
        (c42 * c29 * c5) / c1 - c10 * c2 * c42 + (c2 * c5 * c45) / c8;
    const double gx000210 =
        (c2 * -0.5 * c16 * c33) / c1 + c20 * c34 * c2 + (c31 * c20 * c33) / c1;
    const double gx000201 =
        (-0.5 * c16 * c2 * c41 + c20 * c29 * c41) / c1 + c20 * c2 * c43;
    const double gx000021 =
        (c36 * c5 * c41) / c8 - (c10 * c35 * c41) / c1 + (c43 * c35 * c5) / c1;
    const double gx000120 =
        -0.5 * c13 * c35 * c2 + c18 * c36 * c2 + c18 * c35 * c31;
    const double gx000102 =
        -0.5 * c13 * c2 * c40 + c18 * c29 * c40 + c18 * c2 * c44;
    const double gx000012 = (c40 * c34 * c5) / c1 - (c40 * c10 * c33) / c1 +
                            (c44 * -2. * c4 * c33) / c8;
    const double gx000111 = (-0.5 * c13 * c33 * c41) / c8 +
                            (c18 * c34 * c41) / c1 + (c43 * c18 * c33) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gx000210 - std::sqrt(0.625) * gx000030);
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx000111;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx000012 -
              (std::sqrt(0.375) * gx000210 + std::sqrt(0.375) * gx000030));
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gx000003 - 1.5 * gx000201 - 1.5 * gx000021);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx000102 -
              (std::sqrt(0.375) * gx000120 + std::sqrt(0.375) * gx000300));
    gx[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gx000201 - std::sqrt(3.75) * gx000021);
    gx[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gx000300 - std::sqrt(5.625) * gx000120);
    const double c46 = ae - 2. * c24 * (std::pow(c3 / c1, 2) + c27);
    const double c47 = c46 * c2;
    const double c48 = (c47 * c11) / c1 + (ae * 2. * be * c19) / c8;
    const double c49 =
        (c48 * c11) / c1 + c47 / c26 + ((2. * be * c22 - c2) * ae) / c1;
    const double c50 = (c22 * c11) / c1 + (2. * c19) / c14;
    const double c51 = c49 * c11 + c48 + (2. * be * c50 - (2. * c19) / c1) * ae;
    const double c52 = ae * c2 * c25;
    const double c53 = -2. * c52;
    const double c54 = ae * (c7 - (-2. * c52 * c25) / c8);
    const double c55 =
        ae * ((-(4. * be * c53) / c1) / c6 - (2. * c54 * c25) / c1);
    const double c56 = (c32 * c53) / c8 + c17;
    const double c57 = (c56 * c32) / c1 + (c53 + 2. * ae * c33) / c14;
    const double c58 = (c57 * c32) / c1 + (2. * c56 + 2. * ae * c35) / c6;
    const double c59 = 2. * c54;
    const double c60 = (2. * c55 * c32) / c1 + (6. * ae * c59) / c6;
    const double c61 = (2. * c54 * c32) / c1 + (4. * ae * c53) / c14;
    const double c62 = (c60 * c32) / c1 + (2. * c55 + 6. * ae * c61) / c6;
    const double c63 = -0.5 * c60;
    const double gy000300 =
        (c2 * c51 * c53) / c8 - c50 * c55 * c2 + (c31 * c50 * c53) / c1;
    const double gy000030 =
        c47 * c58 * c2 +
        (-0.5 *
         ((c62 * c32) / c1 +
          (2. * c60 +
           6. * ae * ((c61 * c32) / c1 + (c59 + 4. * ae * c56) / c6)) /
              c6) *
         Pi) /
            c1 +
        c2 * c58 * c31;
    const double gy000003 =
        (c42 * c47 * c53) / c1 - c2 * c55 * c42 + (c2 * c53 * c45) / c8;
    const double gy000210 = c49 * c56 * c2 + c22 * c63 * c2 + c22 * c56 * c31;
    const double gy000201 = (c49 * c53 * c41) / c8 - (c22 * c55 * c41) / c1 +
                            (c43 * c22 * c53) / c1;
    const double gy000021 =
        (c47 * c57 * c41 + c2 * -0.5 * c62 * c41) / c1 + c2 * c57 * c43;
    const double gy000120 =
        c48 * c57 * c2 + (c2 * -0.5 * c62 * c19) / c1 + (c31 * c57 * c19) / c1;
    const double gy000102 = (c40 * c48 * c53) / c1 - (c40 * c55 * c19) / c1 +
                            (c44 * c19 * c53) / c8;
    const double gy000012 = c47 * c56 * c40 + c2 * c63 * c40 + c2 * c56 * c44;
    const double gy000111 = (c48 * c56 * c41) / c1 +
                            (-0.5 * c60 * c19 * c41) / c8 +
                            (c43 * c56 * c19) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gy000210 - std::sqrt(0.625) * gy000030);
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy000111;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy000012 -
              (std::sqrt(0.375) * gy000210 + std::sqrt(0.375) * gy000030));
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gy000003 - 1.5 * gy000201 - 1.5 * gy000021);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy000102 -
              (std::sqrt(0.375) * gy000120 + std::sqrt(0.375) * gy000300));
    gy[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gy000201 - std::sqrt(3.75) * gy000021);
    gy[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gy000300 - std::sqrt(5.625) * gy000120);
    const double c64 = ae * c2 * c30;
    const double c65 = -2. * c64;
    const double c66 = ae * (c7 - (-2. * c64 * c30) / c8);
    const double c67 =
        ae * ((-(4. * be * c65) / c1) / c6 - (2. * c66 * c30) / c1);
    const double c68 = (c39 * c65) / c8 + c17;
    const double c69 = (c68 * c39) / c1 + (c65 + 2. * ae * c41) / c14;
    const double c70 = (c69 * c39) / c1 + (2. * c68 + 2. * ae * c40) / c6;
    const double c71 = 2. * c66;
    const double c72 = (2. * c67 * c39) / c1 + (6. * ae * c71) / c6;
    const double c73 = (2. * c66 * c39) / c1 + (4. * ae * c65) / c14;
    const double c74 = (c72 * c39) / c1 + (2. * c67 + 6. * ae * c73) / c6;
    const double c75 = -0.5 * c72;
    const double gz000300 =
        (c2 * c51 * c65) / c8 + (c50 * c29 * c65) / c1 - c50 * c2 * c67;
    const double gz000030 =
        (c47 * c37 * c65) / c1 + (c2 * c38 * c65) / c8 - c2 * c37 * c67;
    const double gz000003 =
        (c70 * c46 * Pi + c70 * c28 * Pi -
         0.5 *
             ((c74 * c39) / c1 +
              (2. * c72 +
               6. * ae * ((c73 * c39) / c1 + (c71 + 4. * ae * c68) / c6)) /
                  c6) *
             Pi) /
        c1;
    const double gz000210 = (c49 * c33 * c65) / c8 + (c22 * c34 * c65) / c1 -
                            (c67 * c22 * c33) / c1;
    const double gz000201 = c49 * c2 * c68 + c22 * c29 * c68 + c22 * c2 * c75;
    const double gz000021 = c47 * c35 * c68 + c2 * c36 * c68 + c2 * c35 * c75;
    const double gz000120 = (c48 * c35 * c65) / c1 + (c36 * c19 * c65) / c8 -
                            (c67 * c35 * c19) / c1;
    const double gz000102 =
        c48 * c2 * c69 + (c69 * c29 * c19) / c1 + (-0.5 * c74 * c11 * Pi) / c8;
    const double gz000012 =
        (c69 * c47 * c33) / c1 + c2 * c34 * c69 + (-0.5 * c74 * c32 * Pi) / c8;
    const double gz000111 = (c68 * c48 * c33 + c68 * c34 * c19) / c1 +
                            (-0.5 * c72 * c19 * c33) / c8;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(5.625) * gz000210 - std::sqrt(0.625) * gz000030);
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz000111;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz000012 -
              (std::sqrt(0.375) * gz000210 + std::sqrt(0.375) * gz000030));
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gz000003 - 1.5 * gz000201 - 1.5 * gz000021);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz000102 -
              (std::sqrt(0.375) * gz000120 + std::sqrt(0.375) * gz000300));
    gz[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(3.75) * gz000201 - std::sqrt(3.75) * gz000021);
    gz[(Ai + 0) * matrix_size + Bi + 6] +=
        cc * (std::sqrt(0.625) * gz000300 - std::sqrt(5.625) * gz000120);
}
