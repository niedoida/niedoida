/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_11(double ae,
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
    const double c10 = ae * c9;
    const double c11 = 2. * c10;
    const double c12 = -2. * c7;
    const double c13 = be * c12;
    const double c14 = ae * ((-(4. * c13) / c1) / c3 - (2. * c10 * c5) / c1);
    const double c15 = (-6. * be * c11) / c3 - (2. * c14 * c5) / c1;
    const double c16 = ae * xAB;
    const double c17 = 2. * c8;
    const double c18 = (c9 * c16) / c1 + (-4. * c7) / c17;
    const double c19 = std::pow(ae, 2);
    const double c20 = be * yAB;
    const double c21 = 2. * c1;
    const double c22 = 1. / c21;
    const double c23 = ae - 2. * c19 * (std::pow(c20 / c1, 2) + c22);
    const double c24 = c23 * c2;
    const double c25 = be * zAB;
    const double c26 = (ae - 2. * c19 * (std::pow(c25 / c1, 2) + c22)) * c2;
    const double c27 = ae * yAB;
    const double c28 = c2 * c27;
    const double c29 = (c24 * c27) / c1 + (ae * 2. * be * c28) / c8;
    const double c30 = ae * zAB;
    const double c31 = c2 * c30;
    const double c32 = (c26 * c30) / c1 + (ae * 2. * be * c31) / c8;
    const double c33 = (2. * c14 * c16) / c1 + (6. * ae * c11) / c3;
    const double c34 = c2 * c20;
    const double c35 = (2. * ae * c2) / c3;
    const double c36 = (c16 * c12) / c8 + c35;
    const double c37 = ae * c34;
    const double c38 = -2. * c37;
    const double c39 = be * c38;
    const double c40 = c39 / c8 - (c24 * c20) / c1;
    const double c41 = c2 / c3;
    const double c42 = c41 - (c27 * c34) / c8;
    const double c43 = (c40 * c27) / c1 + c24 / c21 + (2. * be * c42 * ae) / c1;
    const double c44 = c2 * c25;
    const double c45 = ae * c44;
    const double c46 = -2. * c45;
    const double c47 = be * c46;
    const double c48 = c47 / c8 - (c26 * c25) / c1;
    const double c49 = c41 - (c30 * c44) / c8;
    const double c50 = (c48 * c30) / c1 + c26 / c21 + (2. * be * c49 * ae) / c1;
    const double gx100100 =
        (-0.5 * ((c15 * c16) / c1 + (8. * c14) / c3) * Pi) / c1 +
        c18 * c24 * c2 + c18 * c2 * c26;
    const double gx100010 =
        (c2 * -0.5 * c15 * c28) / c1 + c9 * c29 * c2 + (c26 * c9 * c28) / c1;
    const double gx100001 =
        (-0.5 * c15 * c2 * c31 + c9 * c24 * c31) / c1 + c9 * c2 * c32;
    const double gx010100 =
        (c2 * 0.5 * c33 * c34) / c1 + c36 * c40 * c2 - (c26 * c36 * c34) / c1;
    const double gx010010 =
        (c2 * c43 * c12) / c1 - c14 * c42 * c2 + (c26 * c42 * c12) / c1;
    const double gx010001 =
        (c14 * c34 * c31 + c40 * c12 * c31) / c8 - (c32 * -2. * c7 * c34) / c8;
    const double gx001100 =
        (0.5 * c33 * c2 * c44) / c1 - (c36 * c24 * c44) / c1 + c36 * c2 * c48;
    const double gx001010 = (c14 * c28 * c44) / c8 - (c29 * c12 * c44) / c8 +
                            (c48 * -2. * c7 * c28) / c8;
    const double gx001001 =
        (c49 * c24 * c12) / c1 - c14 * c2 * c49 + (c50 * c2 * c12) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * gx100100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * gx100010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += cc * gx100001;
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * gx010100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * gx010010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += cc * gx010001;
    gx[(Ai + 2) * matrix_size + Bi + 0] += cc * gx001100;
    gx[(Ai + 2) * matrix_size + Bi + 1] += cc * gx001010;
    gx[(Ai + 2) * matrix_size + Bi + 2] += cc * gx001001;
    const double c51 = ae - 2. * c19 * (std::pow(c5 / c1, 2) + c22);
    const double c52 = c51 * c2;
    const double c53 = c13 / c8 - (c52 * c5) / c1;
    const double c54 = c41 - (c16 * c6) / c8;
    const double c55 = (c53 * c16) / c1 + c52 / c21 + (2. * be * c54 * ae) / c1;
    const double c56 = c4 - (-2. * c37 * c20) / c8;
    const double c57 = ae * c56;
    const double c58 = ae * ((-(4. * c39) / c1) / c3 - (2. * c57 * c20) / c1);
    const double c59 = (c27 * c38) / c8 + c35;
    const double c60 = 2. * c57;
    const double c61 = (2. * c58 * c27) / c1 + (6. * ae * c60) / c3;
    const double c62 = c2 * c16;
    const double c63 = (c52 * c16) / c1 + (ae * 2. * be * c62) / c8;
    const double c64 = (-6. * be * c60) / c3 - (2. * c58 * c20) / c1;
    const double c65 = (c56 * c27) / c1 + (-4. * c37) / c17;
    const double gy100100 =
        (c2 * c55 * c38) / c1 - c54 * c58 * c2 + (c26 * c54 * c38) / c1;
    const double gy100010 =
        c53 * c59 * c2 - (c2 * -0.5 * c61 * c6) / c1 - (c26 * c59 * c6) / c1;
    const double gy100001 =
        (c53 * c38 * c31 + c58 * c6 * c31) / c8 - (c32 * -2. * c37 * c6) / c8;
    const double gy010100 =
        c63 * c56 * c2 + (c2 * -0.5 * c64 * c62) / c1 + (c26 * c56 * c62) / c1;
    const double gy010010 =
        c52 * c65 * c2 +
        (-0.5 * ((c64 * c27) / c1 + (8. * c58) / c3) * Pi) / c1 +
        c2 * c65 * c26;
    const double gy010001 =
        (c52 * c56 * c31 + c2 * -0.5 * c64 * c31) / c1 + c2 * c56 * c32;
    const double gy001100 = (c58 * c62 * c44) / c8 - (c63 * c38 * c44) / c8 +
                            (c48 * c62 * c38) / c8;
    const double gy001010 =
        c2 * c59 * c48 - (c2 * -0.5 * c61 * c44 + c52 * c59 * c44) / c1;
    const double gy001001 =
        (c49 * c52 * c38) / c1 - c2 * c58 * c49 + (c50 * c2 * c38) / c1;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * gy100100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * gy100010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += cc * gy100001;
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * gy010100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * gy010010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += cc * gy010001;
    gy[(Ai + 2) * matrix_size + Bi + 0] += cc * gy001100;
    gy[(Ai + 2) * matrix_size + Bi + 1] += cc * gy001010;
    gy[(Ai + 2) * matrix_size + Bi + 2] += cc * gy001001;
    const double c66 = c4 - (-2. * c45 * c25) / c8;
    const double c67 = ae * c66;
    const double c68 = ae * ((-(4. * c47) / c1) / c3 - (2. * c67 * c25) / c1);
    const double c69 = (c30 * c46) / c8 + c35;
    const double c70 = 2. * c67;
    const double c71 = (2. * c68 * c30) / c1 + (6. * ae * c70) / c3;
    const double c72 = (-6. * be * c70) / c3 - (2. * c68 * c25) / c1;
    const double c73 = (c66 * c30) / c1 + (-4. * c45) / c17;
    const double gz100100 =
        (c55 * c2 * c46 + c54 * c24 * c46) / c1 - c54 * c2 * c68;
    const double gz100010 = (c53 * c28 * c46) / c8 -
                            (-2. * c45 * c29 * c6) / c8 + (c68 * c28 * c6) / c8;
    const double gz100001 =
        c53 * c2 * c69 - (c69 * c24 * c6) / c1 - (-0.5 * c71 * c5 * Pi) / c8;
    const double gz010100 = (c40 * c62 * c46) / c8 -
                            (-2. * c45 * c63 * c34) / c8 +
                            (c68 * c62 * c34) / c8;
    const double gz010010 =
        (c52 * c42 * c46 + c2 * c43 * c46) / c1 - c2 * c42 * c68;
    const double gz010001 =
        c2 * c40 * c69 - (c69 * c52 * c34) / c1 - (-0.5 * c71 * c20 * Pi) / c8;
    const double gz001100 =
        c63 * c2 * c66 + (c66 * c24 * c62) / c1 + (-0.5 * c72 * c16 * Pi) / c8;
    const double gz001010 =
        (c66 * c52 * c28) / c1 + c2 * c29 * c66 + (-0.5 * c72 * c27 * Pi) / c8;
    const double gz001001 = (c73 * c51 * Pi + c73 * c23 * Pi -
                             0.5 * ((c72 * c30) / c1 + (8. * c68) / c3) * Pi) /
                            c1;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * gz100100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * gz100010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += cc * gz100001;
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * gz010100;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * gz010010;
    gz[(Ai + 1) * matrix_size + Bi + 2] += cc * gz010001;
    gz[(Ai + 2) * matrix_size + Bi + 0] += cc * gz001100;
    gz[(Ai + 2) * matrix_size + Bi + 1] += cc * gz001010;
    gz[(Ai + 2) * matrix_size + Bi + 2] += cc * gz001001;
}
