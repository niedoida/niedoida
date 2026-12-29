/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_02(double ae,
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
    const double c12 = (2. * c10 * c11) / c1 + (6. * ae * 2. * c9) / c6;
    const double c13 = 2. * c8;
    const double c14 = (2. * ae * c2) / c6;
    const double c15 = (c11 * c5) / c8 + c14;
    const double c16 = c2 * c11;
    const double c17 = (c15 * c11) / c1 + (c5 + 2. * ae * c16) / c13;
    const double c18 = std::pow(ae, 2);
    const double c19 = be * yAB;
    const double c20 = 2. * c1;
    const double c21 = 1. / c20;
    const double c22 = ae - 2. * c18 * (std::pow(c19 / c1, 2) + c21);
    const double c23 = c22 * c2;
    const double c24 = be * zAB;
    const double c25 = (ae - 2. * c18 * (std::pow(c24 / c1, 2) + c21)) * c2;
    const double c26 = ae * yAB;
    const double c27 = c2 * c26;
    const double c28 = (c23 * c26) / c1 + (ae * 2. * be * c27) / c8;
    const double c29 = c2 / c6;
    const double c30 = (c2 * std::pow(c26, 2)) / c8 + c29;
    const double c31 =
        (c28 * c26) / c1 + c23 / c20 + ((2. * be * c30 - c2) * ae) / c1;
    const double c32 = ae * zAB;
    const double c33 = (c2 * std::pow(c32, 2)) / c8 + c29;
    const double c34 = c2 * c32;
    const double c35 = (c25 * c32) / c1 + (ae * 2. * be * c34) / c8;
    const double c36 =
        (c35 * c32) / c1 + c25 / c20 + ((2. * be * c33 - c2) * ae) / c1;
    const double gx000200 =
        (-0.5 *
         ((c12 * c11) / c1 +
          (2. * c10 + 6. * ae * ((2. * c9 * c11) / c1 + (4. * ae * c5) / c13)) /
              c6) *
         Pi) /
            c1 +
        c17 * c23 * c2 + c17 * c2 * c25;
    const double gx000020 =
        (c2 * c31 * c5) / c1 - c10 * c30 * c2 + (c25 * c30 * c5) / c1;
    const double gx000002 =
        (c33 * c23 * c5) / c1 - c10 * c2 * c33 + (c36 * c2 * c5) / c1;
    const double gx000110 =
        (c2 * -0.5 * c12 * c27) / c1 + c15 * c28 * c2 + (c25 * c15 * c27) / c1;
    const double gx000101 =
        (-0.5 * c12 * c2 * c34 + c15 * c23 * c34) / c1 + c15 * c2 * c35;
    const double gx000011 = (c28 * c5 * c34) / c8 - (c10 * c27 * c34) / c8 +
                            (c35 * -2. * c4 * c27) / c8;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx000110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx000011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx000200 - 0.5 * gx000020 + gx000002);
    gx[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gx000101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gx000200 - std::sqrt(0.75) * gx000020);
    const double c37 = ae - 2. * c18 * (std::pow(c3 / c1, 2) + c21);
    const double c38 = c37 * c2;
    const double c39 = (c38 * c11) / c1 + (ae * 2. * be * c16) / c8;
    const double c40 = (c2 * std::pow(c11, 2)) / c8 + c29;
    const double c41 =
        (c39 * c11) / c1 + c38 / c20 + ((2. * be * c40 - c2) * ae) / c1;
    const double c42 = ae * c2 * c19;
    const double c43 = -2. * c42;
    const double c44 = ae * (c7 - (-2. * c42 * c19) / c8);
    const double c45 =
        ae * ((-(4. * be * c43) / c1) / c6 - (2. * c44 * c19) / c1);
    const double c46 = (c26 * c43) / c8 + c14;
    const double c47 = (c46 * c26) / c1 + (c43 + 2. * ae * c27) / c13;
    const double c48 = (2. * c45 * c26) / c1 + (6. * ae * 2. * c44) / c6;
    const double gy000200 =
        (c2 * c41 * c43) / c1 - c40 * c45 * c2 + (c25 * c40 * c43) / c1;
    const double gy000020 =
        c38 * c47 * c2 +
        (-0.5 *
         ((c48 * c26) / c1 +
          (2. * c45 +
           6. * ae * ((2. * c44 * c26) / c1 + (4. * ae * c43) / c13)) /
              c6) *
         Pi) /
            c1 +
        c2 * c47 * c25;
    const double gy000002 =
        (c33 * c38 * c43) / c1 - c2 * c45 * c33 + (c36 * c2 * c43) / c1;
    const double gy000110 =
        c39 * c46 * c2 + (c2 * -0.5 * c48 * c16) / c1 + (c25 * c46 * c16) / c1;
    const double gy000101 = (c39 * c43 * c34) / c8 - (c45 * c16 * c34) / c8 +
                            (c35 * c16 * c43) / c8;
    const double gy000011 =
        (c38 * c46 * c34 + c2 * -0.5 * c48 * c34) / c1 + c2 * c46 * c35;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy000110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy000011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy000200 - 0.5 * gy000020 + gy000002);
    gy[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gy000101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gy000200 - std::sqrt(0.75) * gy000020);
    const double c49 = ae * c2 * c24;
    const double c50 = -2. * c49;
    const double c51 = ae * (c7 - (-2. * c49 * c24) / c8);
    const double c52 =
        ae * ((-(4. * be * c50) / c1) / c6 - (2. * c51 * c24) / c1);
    const double c53 = (c32 * c50) / c8 + c14;
    const double c54 = (c53 * c32) / c1 + (c50 + 2. * ae * c34) / c13;
    const double c55 = (2. * c52 * c32) / c1 + (6. * ae * 2. * c51) / c6;
    const double gz000200 =
        (c41 * c2 * c50 + c40 * c23 * c50) / c1 - c40 * c2 * c52;
    const double gz000020 =
        (c38 * c30 * c50 + c2 * c31 * c50) / c1 - c2 * c30 * c52;
    const double gz000002 =
        (c54 * c37 * Pi + c54 * c22 * Pi -
         0.5 *
             ((c55 * c32) / c1 +
              (2. * c52 +
               6. * ae * ((2. * c51 * c32) / c1 + (4. * ae * c50) / c13)) /
                  c6) *
             Pi) /
        c1;
    const double gz000110 =
        (c39 * c27 * c50 + c28 * c16 * c50) / c8 - (c52 * c16 * c27) / c8;
    const double gz000101 =
        c39 * c2 * c53 + (c53 * c23 * c16) / c1 + (-0.5 * c55 * c11 * Pi) / c8;
    const double gz000011 =
        (c53 * c38 * c27) / c1 + c2 * c28 * c53 + (-0.5 * c55 * c26 * Pi) / c8;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz000110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz000011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz000200 - 0.5 * gz000020 + gz000002);
    gz[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(3.0) * gz000101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.75) * gz000200 - std::sqrt(0.75) * gz000020);
}
