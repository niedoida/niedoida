/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void overlap_gradient_32(double ae,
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
    const double c10 = 2. * c9;
    const double c11 = c2 / c3;
    const double c12 = (c2 * std::pow(c5, 2)) / c8 + c11;
    const double c13 = -2. * c7;
    const double c14 = (c13 / c1 - (-2. * be * c6) / c1) / c3 - (c9 * c5) / c1;
    const double c15 = (c10 - 2. * be * c12) / c3 - (c14 * c5) / c1;
    const double c16 = ae * xAB;
    const double c17 = 2. * c8;
    const double c18 = (-2. * c6) / c17;
    const double c19 = c18 - (c12 * c5) / c1;
    const double c20 = (c15 * c16) / c1 + (3. * c14 + 2. * ae * c19) / c3;
    const double c21 = (c14 * c16) / c1 + (c10 + 2. * ae * c12) / c3;
    const double c22 = (c19 * c16) / c1 + (3. * c12) / c3;
    const double c23 = ae * yAB;
    const double c24 = (c2 * std::pow(c23, 2)) / c8 + c11;
    const double c25 = ae * zAB;
    const double c26 = (c2 * std::pow(c25, 2)) / c8 + c11;
    const double c27 = c2 * c23;
    const double c28 = c2 * c25;
    const double c29 = (2. * ae * c2) / c3;
    const double c30 = (c16 * c13) / c8 + c29;
    const double c31 = c2 * c16;
    const double c32 = (c30 * c16) / c1 + (c13 + 2. * ae * c31) / c17;
    const double c33 = be * yAB;
    const double c34 = c2 * c33;
    const double c35 = (-2. * c34) / c17;
    const double c36 = (c2 * std::pow(c33, 2)) / c8 + c11;
    const double c37 = c35 - (c36 * c33) / c1;
    const double c38 = (c37 * c23) / c1 + (3. * c36) / c3;
    const double c39 = (c36 * c23) / c1 + c35;
    const double c40 = (c38 * c23) / c1 + (3. * c39 + c37) / c3;
    const double c41 = be * zAB;
    const double c42 = c2 * c41;
    const double c43 = (-2. * c42) / c17;
    const double c44 = (c2 * std::pow(c41, 2)) / c8 + c11;
    const double c45 = c43 - (c44 * c41) / c1;
    const double c46 = (c45 * c25) / c1 + (3. * c44) / c3;
    const double c47 = (c44 * c25) / c1 + c43;
    const double c48 = (c46 * c25) / c1 + (3. * c47 + c45) / c3;
    const double c49 = (c9 * c16) / c1 + (-4. * c7) / c17;
    const double c50 = (c12 * c16) / c1 + c18;
    const double c51 = (c21 * c16) / c1 + (2. * c49 + c14 + 2. * ae * c50) / c3;
    const double c52 = c11 - (c23 * c34) / c8;
    const double c53 = (c52 * c23) / c1 + (c27 / c1 - c34 / c1) / c3;
    const double c54 = c11 - (c25 * c42) / c8;
    const double c55 = (c54 * c25) / c1 + (c28 / c1 - c42 / c1) / c3;
    const double c56 = (c39 * c23) / c1 + (2. * c52 + c36) / c3;
    const double c57 = c11 - (c16 * c6) / c8;
    const double c58 = (c49 * c16) / c1 + (c30 + c9 + 2. * ae * c57) / c3;
    const double c59 = (c47 * c25) / c1 + (2. * c54 + c44) / c3;
    const double gx300200 =
        (((c20 * c16) / c1 + (3. * c21 + c15 + 2. * ae * c22) / c3) * Pi) / c1;
    const double gx300020 = c15 * c24 * c2;
    const double gx300002 = c15 * c2 * c26;
    const double gx300110 = (c2 * c20 * c27) / c1;
    const double gx300101 = (c20 * c2 * c28) / c1;
    const double gx300011 = (c15 * c27 * c28) / c8;
    const double gx030200 = c32 * c37 * c2;
    const double gx030020 = (c2 * c40 * c13) / c1;
    const double gx030002 = (c26 * c37 * c13) / c1;
    const double gx030110 = c30 * c38 * c2;
    const double gx030101 = (c30 * c37 * c28) / c1;
    const double gx030011 = (c38 * c13 * c28) / c8;
    const double gx003200 = c32 * c2 * c45;
    const double gx003020 = (c45 * c24 * c13) / c1;
    const double gx003002 = (c48 * c2 * c13) / c1;
    const double gx003110 = (c45 * c30 * c27) / c1;
    const double gx003101 = c30 * c2 * c46;
    const double gx003011 = (c46 * -2. * c7 * c27) / c8;
    const double gx210200 = -(c2 * c51 * c34) / c1;
    const double gx210020 = c14 * c53 * c2;
    const double gx210002 = -(c26 * c14 * c34) / c1;
    const double gx210110 = c21 * c52 * c2;
    const double gx210101 = (-(c28 * c21 * c34) / c1) / c1;
    const double gx210011 = (c14 * c52 * c28) / c1;
    const double gx201200 = -(c51 * c2 * c42) / c1;
    const double gx201020 = -(c14 * c24 * c42) / c1;
    const double gx201002 = c14 * c2 * c55;
    const double gx201110 = (-(c21 * c27 * c42) / c1) / c1;
    const double gx201101 = c21 * c2 * c54;
    const double gx201011 = (c54 * c14 * c27) / c1;
    const double gx021200 = -(c32 * c36 * c42) / c1;
    const double gx021020 = (-(c56 * c13 * c42) / c1) / c1;
    const double gx021002 = (c55 * c36 * c13) / c1;
    const double gx021110 = -(c30 * c39 * c42) / c1;
    const double gx021101 = c30 * c36 * c54;
    const double gx021011 = (c54 * c39 * c13) / c1;
    const double gx120200 = c58 * c36 * c2;
    const double gx120020 = c9 * c56 * c2;
    const double gx120002 = c9 * c36 * c26;
    const double gx120110 = c49 * c39 * c2;
    const double gx120101 = (c49 * c36 * c28) / c1;
    const double gx120011 = (c9 * c39 * c28) / c1;
    const double gx102200 = c58 * c2 * c44;
    const double gx102020 = c9 * c24 * c44;
    const double gx102002 = c9 * c2 * c59;
    const double gx102110 = (c44 * c49 * c27) / c1;
    const double gx102101 = c49 * c2 * c47;
    const double gx102011 = (c47 * c9 * c27) / c1;
    const double gx012200 = -(c44 * c32 * c34) / c1;
    const double gx012020 = (c44 * c53 * c13) / c1;
    const double gx012002 = (-(c59 * -2. * c7 * c34) / c1) / c1;
    const double gx012110 = c30 * c52 * c44;
    const double gx012101 = -(c47 * c30 * c34) / c1;
    const double gx012011 = (c47 * c52 * c13) / c1;
    const double gx111200 = (c58 * c34 * c42) / c8;
    const double gx111020 = -(c9 * c53 * c42) / c1;
    const double gx111002 = -(c55 * c9 * c34) / c1;
    const double gx111110 = -(c49 * c52 * c42) / c1;
    const double gx111101 = -(c54 * c49 * c34) / c1;
    const double gx111011 = c9 * c52 * c54;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gx210110 - std::sqrt(1.875) * gx030110);
    gx[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(16.875) * gx210011 - std::sqrt(1.875) * gx030011);
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.15625) * gx030200 + std::sqrt(0.15625) * gx030020 -
              std::sqrt(0.625) * gx030002 - std::sqrt(1.40625) * gx210200 -
              std::sqrt(1.40625) * gx210020 + std::sqrt(5.625) * gx210002);
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(16.875) * gx210101 - std::sqrt(1.875) * gx030101);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gx030020 - std::sqrt(0.46875) * gx030200 +
              std::sqrt(4.21875) * gx210200 - std::sqrt(4.21875) * gx210020);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(45.) * gx111110;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gx111011;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(15.0) * gx111002 -
              (std::sqrt(3.75) * gx111020 + std::sqrt(3.75) * gx111200));
    gx[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(45.) * gx111101;
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(11.25) * gx111200 - std::sqrt(11.25) * gx111020);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gx012110 -
              (std::sqrt(1.125) * gx210110 + std::sqrt(1.125) * gx030110));
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gx012011 -
              (std::sqrt(1.125) * gx210011 + std::sqrt(1.125) * gx030011));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gx030200 + std::sqrt(0.09375) * gx030020 -
              std::sqrt(0.375) * gx030002 + std::sqrt(0.09375) * gx210200 +
              std::sqrt(0.09375) * gx210020 - std::sqrt(0.375) * gx210002 -
              std::sqrt(1.5) * gx012200 - std::sqrt(1.5) * gx012020 +
              std::sqrt(6.0) * gx012002);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gx012101 -
              (std::sqrt(1.125) * gx210101 + std::sqrt(1.125) * gx030101));
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gx030020 - std::sqrt(0.28125) * gx030200 -
              std::sqrt(0.28125) * gx210200 + std::sqrt(0.28125) * gx210020 +
              std::sqrt(4.5) * gx012200 - std::sqrt(4.5) * gx012020);
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gx003110 - std::sqrt(6.75) * gx201110 -
              std::sqrt(6.75) * gx021110);
    gx[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gx003011 - std::sqrt(6.75) * gx201011 -
              std::sqrt(6.75) * gx021011);
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx003200 - 0.5 * gx003020 + gx003002 + 0.75 * gx201200 +
              0.75 * gx201020 - 1.5 * gx201002 + 0.75 * gx021200 +
              0.75 * gx021020 - 1.5 * gx021002);
    gx[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx003101 - std::sqrt(6.75) * gx201101 -
              std::sqrt(6.75) * gx021101);
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gx003200 - std::sqrt(0.75) * gx003020 -
              std::sqrt(1.6875) * gx201200 + std::sqrt(1.6875) * gx201020 -
              std::sqrt(1.6875) * gx021200 + std::sqrt(1.6875) * gx021020);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gx102110 -
              (std::sqrt(1.125) * gx120110 + std::sqrt(1.125) * gx300110));
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gx102011 -
              (std::sqrt(1.125) * gx120011 + std::sqrt(1.125) * gx300011));
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gx300200 + std::sqrt(0.09375) * gx300020 -
              std::sqrt(0.375) * gx300002 + std::sqrt(0.09375) * gx120200 +
              std::sqrt(0.09375) * gx120020 - std::sqrt(0.375) * gx120002 -
              std::sqrt(1.5) * gx102200 - std::sqrt(1.5) * gx102020 +
              std::sqrt(6.0) * gx102002);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gx102101 -
              (std::sqrt(1.125) * gx120101 + std::sqrt(1.125) * gx300101));
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gx300020 - std::sqrt(0.28125) * gx300200 -
              std::sqrt(0.28125) * gx120200 + std::sqrt(0.28125) * gx120020 +
              std::sqrt(4.5) * gx102200 - std::sqrt(4.5) * gx102020);
    gx[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(11.25) * gx201110 - std::sqrt(11.25) * gx021110);
    gx[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gx201011 - std::sqrt(11.25) * gx021011);
    gx[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.75) * gx201002 -
              (std::sqrt(0.9375) * gx201020 + std::sqrt(0.9375) * gx201200) +
              std::sqrt(0.9375) * gx021200 + std::sqrt(0.9375) * gx021020 -
              std::sqrt(3.75) * gx021002);
    gx[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(11.25) * gx201101 - std::sqrt(11.25) * gx021101);
    gx[(Ai + 5) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.8125) * gx201200 - std::sqrt(2.8125) * gx201020 -
              std::sqrt(2.8125) * gx021200 + std::sqrt(2.8125) * gx021020);
    gx[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(1.875) * gx300110 - std::sqrt(16.875) * gx120110);
    gx[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(1.875) * gx300011 - std::sqrt(16.875) * gx120011);
    gx[(Ai + 6) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.625) * gx300002 -
              (std::sqrt(0.15625) * gx300020 + std::sqrt(0.15625) * gx300200) +
              std::sqrt(1.40625) * gx120200 + std::sqrt(1.40625) * gx120020 -
              std::sqrt(5.625) * gx120002);
    gx[(Ai + 6) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(1.875) * gx300101 - std::sqrt(16.875) * gx120101);
    gx[(Ai + 6) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gx300200 - std::sqrt(0.46875) * gx300020 -
              std::sqrt(4.21875) * gx120200 + std::sqrt(4.21875) * gx120020);
    const double c60 = (c22 * c16) / c1 + (3. * c50 + c19) / c3;
    const double c61 = ae * c34;
    const double c62 = -2. * c61;
    const double c63 = (c23 * c62) / c8 + c29;
    const double c64 = (c63 * c23) / c1 + (c62 + 2. * ae * c27) / c17;
    const double c65 = (c2 * std::pow(c16, 2)) / c8 + c11;
    const double c66 = c4 - (-2. * c61 * c33) / c8;
    const double c67 = 2. * c66;
    const double c68 =
        (c62 / c1 - (-2. * be * c34) / c1) / c3 - (c66 * c33) / c1;
    const double c69 = (c67 - 2. * be * c36) / c3 - (c68 * c33) / c1;
    const double c70 = (c69 * c23) / c1 + (3. * c68 + 2. * ae * c37) / c3;
    const double c71 = (c68 * c23) / c1 + (c67 + 2. * ae * c36) / c3;
    const double c72 = (c50 * c16) / c1 + (2. * c57 + c12) / c3;
    const double c73 = (c66 * c23) / c1 + (-4. * c61) / c17;
    const double c74 = (c73 * c23) / c1 + (c63 + c66 + 2. * ae * c52) / c3;
    const double c75 = (c71 * c23) / c1 + (2. * c73 + c68 + 2. * ae * c39) / c3;
    const double c76 = (c57 * c16) / c1 + (c31 / c1 - c6 / c1) / c3;
    const double gy300200 = (c2 * c60 * c62) / c1;
    const double gy300020 = c19 * c64 * c2;
    const double gy300002 = (c26 * c19 * c62) / c1;
    const double gy300110 = c22 * c63 * c2;
    const double gy300101 = (c22 * c62 * c28) / c8;
    const double gy300011 = (c19 * c63 * c28) / c1;
    const double gy030200 = c65 * c69 * c2;
    const double gy030020 =
        (((c70 * c23) / c1 + (3. * c71 + c69 + 2. * ae * c38) / c3) * Pi) / c1;
    const double gy030002 = c2 * c69 * c26;
    const double gy030110 = (c2 * c70 * c31) / c1;
    const double gy030101 = (c69 * c31 * c28) / c8;
    const double gy030011 = (c2 * c70 * c28) / c1;
    const double gy003200 = (c45 * c65 * c62) / c1;
    const double gy003020 = c2 * c64 * c45;
    const double gy003002 = (c48 * c2 * c62) / c1;
    const double gy003110 = (c45 * c63 * c31) / c1;
    const double gy003101 = (c46 * c31 * c62) / c8;
    const double gy003011 = c2 * c63 * c46;
    const double gy210200 = c72 * c66 * c2;
    const double gy210020 = c12 * c74 * c2;
    const double gy210002 = c12 * c66 * c26;
    const double gy210110 = c50 * c73 * c2;
    const double gy210101 = (c50 * c66 * c28) / c1;
    const double gy210011 = (c12 * c73 * c28) / c1;
    const double gy201200 = (-(c72 * c62 * c42) / c1) / c1;
    const double gy201020 = -(c12 * c64 * c42) / c1;
    const double gy201002 = (c55 * c12 * c62) / c1;
    const double gy201110 = -(c50 * c63 * c42) / c1;
    const double gy201101 = (c54 * c50 * c62) / c1;
    const double gy201011 = c12 * c63 * c54;
    const double gy021200 = -(c65 * c68 * c42) / c1;
    const double gy021020 = -(c2 * c75 * c42) / c1;
    const double gy021002 = c2 * c68 * c55;
    const double gy021110 = (-(c71 * c31 * c42) / c1) / c1;
    const double gy021101 = (c54 * c68 * c31) / c1;
    const double gy021011 = c2 * c71 * c54;
    const double gy120200 = c76 * c68 * c2;
    const double gy120020 = -(c2 * c75 * c6) / c1;
    const double gy120002 = -(c26 * c68 * c6) / c1;
    const double gy120110 = c57 * c71 * c2;
    const double gy120101 = (c57 * c68 * c28) / c1;
    const double gy120011 = (-(c28 * c71 * c6) / c1) / c1;
    const double gy102200 = (c44 * c76 * c62) / c1;
    const double gy102020 = -(c44 * c64 * c6) / c1;
    const double gy102002 = (-(c59 * -2. * c61 * c6) / c1) / c1;
    const double gy102110 = c57 * c63 * c44;
    const double gy102101 = (c47 * c57 * c62) / c1;
    const double gy102011 = -(c47 * c63 * c6) / c1;
    const double gy012200 = c65 * c66 * c44;
    const double gy012020 = c2 * c74 * c44;
    const double gy012002 = c2 * c66 * c59;
    const double gy012110 = (c44 * c73 * c31) / c1;
    const double gy012101 = (c47 * c66 * c31) / c1;
    const double gy012011 = c2 * c73 * c47;
    const double gy111200 = -(c76 * c66 * c42) / c1;
    const double gy111020 = (c74 * c6 * c42) / c8;
    const double gy111002 = -(c55 * c66 * c6) / c1;
    const double gy111110 = -(c57 * c73 * c42) / c1;
    const double gy111101 = c57 * c66 * c54;
    const double gy111011 = -(c54 * c73 * c6) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gy210110 - std::sqrt(1.875) * gy030110);
    gy[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(16.875) * gy210011 - std::sqrt(1.875) * gy030011);
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.15625) * gy030200 + std::sqrt(0.15625) * gy030020 -
              std::sqrt(0.625) * gy030002 - std::sqrt(1.40625) * gy210200 -
              std::sqrt(1.40625) * gy210020 + std::sqrt(5.625) * gy210002);
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(16.875) * gy210101 - std::sqrt(1.875) * gy030101);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gy030020 - std::sqrt(0.46875) * gy030200 +
              std::sqrt(4.21875) * gy210200 - std::sqrt(4.21875) * gy210020);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(45.) * gy111110;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gy111011;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(15.0) * gy111002 -
              (std::sqrt(3.75) * gy111020 + std::sqrt(3.75) * gy111200));
    gy[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(45.) * gy111101;
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(11.25) * gy111200 - std::sqrt(11.25) * gy111020);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gy012110 -
              (std::sqrt(1.125) * gy210110 + std::sqrt(1.125) * gy030110));
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gy012011 -
              (std::sqrt(1.125) * gy210011 + std::sqrt(1.125) * gy030011));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gy030200 + std::sqrt(0.09375) * gy030020 -
              std::sqrt(0.375) * gy030002 + std::sqrt(0.09375) * gy210200 +
              std::sqrt(0.09375) * gy210020 - std::sqrt(0.375) * gy210002 -
              std::sqrt(1.5) * gy012200 - std::sqrt(1.5) * gy012020 +
              std::sqrt(6.0) * gy012002);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gy012101 -
              (std::sqrt(1.125) * gy210101 + std::sqrt(1.125) * gy030101));
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gy030020 - std::sqrt(0.28125) * gy030200 -
              std::sqrt(0.28125) * gy210200 + std::sqrt(0.28125) * gy210020 +
              std::sqrt(4.5) * gy012200 - std::sqrt(4.5) * gy012020);
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gy003110 - std::sqrt(6.75) * gy201110 -
              std::sqrt(6.75) * gy021110);
    gy[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gy003011 - std::sqrt(6.75) * gy201011 -
              std::sqrt(6.75) * gy021011);
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy003200 - 0.5 * gy003020 + gy003002 + 0.75 * gy201200 +
              0.75 * gy201020 - 1.5 * gy201002 + 0.75 * gy021200 +
              0.75 * gy021020 - 1.5 * gy021002);
    gy[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy003101 - std::sqrt(6.75) * gy201101 -
              std::sqrt(6.75) * gy021101);
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gy003200 - std::sqrt(0.75) * gy003020 -
              std::sqrt(1.6875) * gy201200 + std::sqrt(1.6875) * gy201020 -
              std::sqrt(1.6875) * gy021200 + std::sqrt(1.6875) * gy021020);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gy102110 -
              (std::sqrt(1.125) * gy120110 + std::sqrt(1.125) * gy300110));
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gy102011 -
              (std::sqrt(1.125) * gy120011 + std::sqrt(1.125) * gy300011));
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gy300200 + std::sqrt(0.09375) * gy300020 -
              std::sqrt(0.375) * gy300002 + std::sqrt(0.09375) * gy120200 +
              std::sqrt(0.09375) * gy120020 - std::sqrt(0.375) * gy120002 -
              std::sqrt(1.5) * gy102200 - std::sqrt(1.5) * gy102020 +
              std::sqrt(6.0) * gy102002);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gy102101 -
              (std::sqrt(1.125) * gy120101 + std::sqrt(1.125) * gy300101));
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gy300020 - std::sqrt(0.28125) * gy300200 -
              std::sqrt(0.28125) * gy120200 + std::sqrt(0.28125) * gy120020 +
              std::sqrt(4.5) * gy102200 - std::sqrt(4.5) * gy102020);
    gy[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(11.25) * gy201110 - std::sqrt(11.25) * gy021110);
    gy[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gy201011 - std::sqrt(11.25) * gy021011);
    gy[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.75) * gy201002 -
              (std::sqrt(0.9375) * gy201020 + std::sqrt(0.9375) * gy201200) +
              std::sqrt(0.9375) * gy021200 + std::sqrt(0.9375) * gy021020 -
              std::sqrt(3.75) * gy021002);
    gy[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(11.25) * gy201101 - std::sqrt(11.25) * gy021101);
    gy[(Ai + 5) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.8125) * gy201200 - std::sqrt(2.8125) * gy201020 -
              std::sqrt(2.8125) * gy021200 + std::sqrt(2.8125) * gy021020);
    gy[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(1.875) * gy300110 - std::sqrt(16.875) * gy120110);
    gy[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(1.875) * gy300011 - std::sqrt(16.875) * gy120011);
    gy[(Ai + 6) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.625) * gy300002 -
              (std::sqrt(0.15625) * gy300020 + std::sqrt(0.15625) * gy300200) +
              std::sqrt(1.40625) * gy120200 + std::sqrt(1.40625) * gy120020 -
              std::sqrt(5.625) * gy120002);
    gy[(Ai + 6) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(1.875) * gy300101 - std::sqrt(16.875) * gy120101);
    gy[(Ai + 6) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gy300200 - std::sqrt(0.46875) * gy300020 -
              std::sqrt(4.21875) * gy120200 + std::sqrt(4.21875) * gy120020);
    const double c77 = ae * c42;
    const double c78 = -2. * c77;
    const double c79 = (c25 * c78) / c8 + c29;
    const double c80 = (c79 * c25) / c1 + (c78 + 2. * ae * c28) / c17;
    const double c81 = c4 - (-2. * c77 * c41) / c8;
    const double c82 = 2. * c81;
    const double c83 =
        (c78 / c1 - (-2. * be * c42) / c1) / c3 - (c81 * c41) / c1;
    const double c84 = (c82 - 2. * be * c44) / c3 - (c83 * c41) / c1;
    const double c85 = (c84 * c25) / c1 + (3. * c83 + 2. * ae * c45) / c3;
    const double c86 = (c83 * c25) / c1 + (c82 + 2. * ae * c44) / c3;
    const double c87 = (c81 * c25) / c1 + (-4. * c77) / c17;
    const double c88 = (c87 * c25) / c1 + (c79 + c81 + 2. * ae * c54) / c3;
    const double c89 = (c86 * c25) / c1 + (2. * c87 + c83 + 2. * ae * c47) / c3;
    const double gz300200 = (c60 * c2 * c78) / c1;
    const double gz300020 = (c19 * c24 * c78) / c1;
    const double gz300002 = c19 * c2 * c80;
    const double gz300110 = (c22 * c27 * c78) / c8;
    const double gz300101 = c22 * c2 * c79;
    const double gz300011 = (c79 * c19 * c27) / c1;
    const double gz030200 = (c65 * c37 * c78) / c1;
    const double gz030020 = (c2 * c40 * c78) / c1;
    const double gz030002 = c2 * c37 * c80;
    const double gz030110 = (c38 * c31 * c78) / c8;
    const double gz030101 = (c79 * c37 * c31) / c1;
    const double gz030011 = c2 * c38 * c79;
    const double gz003200 = c65 * c2 * c84;
    const double gz003020 = c2 * c24 * c84;
    const double gz003002 =
        (((c85 * c25) / c1 + (3. * c86 + c84 + 2. * ae * c46) / c3) * Pi) / c1;
    const double gz003110 = (c84 * c31 * c27) / c8;
    const double gz003101 = (c85 * c16 * Pi) / c8;
    const double gz003011 = (c85 * c23 * Pi) / c8;
    const double gz210200 = (-(-2. * c77 * c72 * c34) / c1) / c1;
    const double gz210020 = (c12 * c53 * c78) / c1;
    const double gz210002 = -(c80 * c12 * c34) / c1;
    const double gz210110 = (c50 * c52 * c78) / c1;
    const double gz210101 = -(c79 * c50 * c34) / c1;
    const double gz210011 = c12 * c52 * c79;
    const double gz201200 = c72 * c2 * c81;
    const double gz201020 = c12 * c24 * c81;
    const double gz201002 = c12 * c2 * c88;
    const double gz201110 = (c81 * c50 * c27) / c1;
    const double gz201101 = c50 * c2 * c87;
    const double gz201011 = (c87 * c12 * c27) / c1;
    const double gz021200 = c65 * c36 * c81;
    const double gz021020 = c2 * c56 * c81;
    const double gz021002 = c2 * c36 * c88;
    const double gz021110 = (c81 * c39 * c31) / c1;
    const double gz021101 = (c87 * c36 * c31) / c1;
    const double gz021011 = c2 * c39 * c87;
    const double gz120200 = (c76 * c36 * c78) / c1;
    const double gz120020 = (-(-2. * c77 * c56 * c6) / c1) / c1;
    const double gz120002 = -(c80 * c36 * c6) / c1;
    const double gz120110 = (c57 * c39 * c78) / c1;
    const double gz120101 = c57 * c36 * c79;
    const double gz120011 = -(c79 * c39 * c6) / c1;
    const double gz102200 = c76 * c2 * c83;
    const double gz102020 = -(c83 * c24 * c6) / c1;
    const double gz102002 = -(c89 * c5 * Pi) / c8;
    const double gz102110 = (c83 * c57 * c27) / c1;
    const double gz102101 = c57 * c2 * c86;
    const double gz102011 = (-(c86 * c27 * c6) / c1) / c1;
    const double gz012200 = -(c83 * c65 * c34) / c1;
    const double gz012020 = c2 * c53 * c83;
    const double gz012002 = -(c89 * c33 * Pi) / c8;
    const double gz012110 = (c83 * c52 * c31) / c1;
    const double gz012101 = (-(c86 * c31 * c34) / c1) / c1;
    const double gz012011 = c2 * c52 * c86;
    const double gz111200 = -(c81 * c76 * c34) / c1;
    const double gz111020 = -(c81 * c53 * c6) / c1;
    const double gz111002 = (c88 * c6 * c34) / c8;
    const double gz111110 = c57 * c52 * c81;
    const double gz111101 = -(c87 * c57 * c34) / c1;
    const double gz111011 = -(c87 * c52 * c6) / c1;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(16.875) * gz210110 - std::sqrt(1.875) * gz030110);
    gz[(Ai + 0) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(16.875) * gz210011 - std::sqrt(1.875) * gz030011);
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.15625) * gz030200 + std::sqrt(0.15625) * gz030020 -
              std::sqrt(0.625) * gz030002 - std::sqrt(1.40625) * gz210200 -
              std::sqrt(1.40625) * gz210020 + std::sqrt(5.625) * gz210002);
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(16.875) * gz210101 - std::sqrt(1.875) * gz030101);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gz030020 - std::sqrt(0.46875) * gz030200 +
              std::sqrt(4.21875) * gz210200 - std::sqrt(4.21875) * gz210020);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(45.) * gz111110;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gz111011;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(15.0) * gz111002 -
              (std::sqrt(3.75) * gz111020 + std::sqrt(3.75) * gz111200));
    gz[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(45.) * gz111101;
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(11.25) * gz111200 - std::sqrt(11.25) * gz111020);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gz012110 -
              (std::sqrt(1.125) * gz210110 + std::sqrt(1.125) * gz030110));
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gz012011 -
              (std::sqrt(1.125) * gz210011 + std::sqrt(1.125) * gz030011));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gz030200 + std::sqrt(0.09375) * gz030020 -
              std::sqrt(0.375) * gz030002 + std::sqrt(0.09375) * gz210200 +
              std::sqrt(0.09375) * gz210020 - std::sqrt(0.375) * gz210002 -
              std::sqrt(1.5) * gz012200 - std::sqrt(1.5) * gz012020 +
              std::sqrt(6.0) * gz012002);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gz012101 -
              (std::sqrt(1.125) * gz210101 + std::sqrt(1.125) * gz030101));
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gz030020 - std::sqrt(0.28125) * gz030200 -
              std::sqrt(0.28125) * gz210200 + std::sqrt(0.28125) * gz210020 +
              std::sqrt(4.5) * gz012200 - std::sqrt(4.5) * gz012020);
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gz003110 - std::sqrt(6.75) * gz201110 -
              std::sqrt(6.75) * gz021110);
    gz[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gz003011 - std::sqrt(6.75) * gz201011 -
              std::sqrt(6.75) * gz021011);
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz003200 - 0.5 * gz003020 + gz003002 + 0.75 * gz201200 +
              0.75 * gz201020 - 1.5 * gz201002 + 0.75 * gz021200 +
              0.75 * gz021020 - 1.5 * gz021002);
    gz[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz003101 - std::sqrt(6.75) * gz201101 -
              std::sqrt(6.75) * gz021101);
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gz003200 - std::sqrt(0.75) * gz003020 -
              std::sqrt(1.6875) * gz201200 + std::sqrt(1.6875) * gz201020 -
              std::sqrt(1.6875) * gz021200 + std::sqrt(1.6875) * gz021020);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(18.) * gz102110 -
              (std::sqrt(1.125) * gz120110 + std::sqrt(1.125) * gz300110));
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(18.) * gz102011 -
              (std::sqrt(1.125) * gz120011 + std::sqrt(1.125) * gz300011));
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.09375) * gz300200 + std::sqrt(0.09375) * gz300020 -
              std::sqrt(0.375) * gz300002 + std::sqrt(0.09375) * gz120200 +
              std::sqrt(0.09375) * gz120020 - std::sqrt(0.375) * gz120002 -
              std::sqrt(1.5) * gz102200 - std::sqrt(1.5) * gz102020 +
              std::sqrt(6.0) * gz102002);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(18.) * gz102101 -
              (std::sqrt(1.125) * gz120101 + std::sqrt(1.125) * gz300101));
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.28125) * gz300020 - std::sqrt(0.28125) * gz300200 -
              std::sqrt(0.28125) * gz120200 + std::sqrt(0.28125) * gz120020 +
              std::sqrt(4.5) * gz102200 - std::sqrt(4.5) * gz102020);
    gz[(Ai + 5) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(11.25) * gz201110 - std::sqrt(11.25) * gz021110);
    gz[(Ai + 5) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gz201011 - std::sqrt(11.25) * gz021011);
    gz[(Ai + 5) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.75) * gz201002 -
              (std::sqrt(0.9375) * gz201020 + std::sqrt(0.9375) * gz201200) +
              std::sqrt(0.9375) * gz021200 + std::sqrt(0.9375) * gz021020 -
              std::sqrt(3.75) * gz021002);
    gz[(Ai + 5) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(11.25) * gz201101 - std::sqrt(11.25) * gz021101);
    gz[(Ai + 5) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.8125) * gz201200 - std::sqrt(2.8125) * gz201020 -
              std::sqrt(2.8125) * gz021200 + std::sqrt(2.8125) * gz021020);
    gz[(Ai + 6) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(1.875) * gz300110 - std::sqrt(16.875) * gz120110);
    gz[(Ai + 6) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(1.875) * gz300011 - std::sqrt(16.875) * gz120011);
    gz[(Ai + 6) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.625) * gz300002 -
              (std::sqrt(0.15625) * gz300020 + std::sqrt(0.15625) * gz300200) +
              std::sqrt(1.40625) * gz120200 + std::sqrt(1.40625) * gz120020 -
              std::sqrt(5.625) * gz120002);
    gz[(Ai + 6) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(1.875) * gz300101 - std::sqrt(16.875) * gz120101);
    gz[(Ai + 6) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.46875) * gz300200 - std::sqrt(0.46875) * gz300020 -
              std::sqrt(4.21875) * gz120200 + std::sqrt(4.21875) * gz120020);
}
