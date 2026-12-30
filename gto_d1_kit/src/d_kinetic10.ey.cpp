/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_22(double ae,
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
    const double c4 = c2 * c3;
    const double c5 = ae * c4;
    const double c6 = -2. * c5;
    const double c7 = be * c6;
    const double c8 = 2. * c1;
    const double c9 = (-2. * be * c2) / c8;
    const double c10 = std::pow(c1, 2);
    const double c11 = c9 - (-2. * c5 * c3) / c10;
    const double c12 = ae * c11;
    const double c13 = (-(4. * c7) / c1) / c8 - (2. * c12 * c3) / c1;
    const double c14 = ae * c13;
    const double c15 = 2. * c14;
    const double c16 = 2. * c12;
    const double c17 = (-6. * be * c16) / c8 - (2. * c14 * c3) / c1;
    const double c18 = (c15 - 6. * be * c13) / c8 - (c17 * c3) / c1;
    const double c19 = ae * xAB;
    const double c20 = (c16 - 4. * be * c11) / c8 - (c13 * c3) / c1;
    const double c21 = (c18 * c19) / c1 + (2. * c17 + 6. * ae * c20) / c8;
    const double c22 = (c17 * c19) / c1 + (8. * c14) / c8;
    const double c23 = (c6 / c1 - (-2. * be * c4) / c1) / c8 - (c11 * c3) / c1;
    const double c24 = c2 / c8;
    const double c25 = (c2 * std::pow(c3, 2)) / c10 + c24;
    const double c26 = 2. * ae * c25;
    const double c27 = (c23 * c19) / c1 + (2. * c11 + c26) / c8;
    const double c28 = 2. * c10;
    const double c29 = (c11 * c19) / c1 + (-4. * c5) / c28;
    const double c30 = (c25 * c19) / c1 + (-2. * c4) / c28;
    const double c31 = (c27 * c19) / c1 + (2. * c29 + c23 + 2. * ae * c30) / c8;
    const double c32 = std::pow(ae, 2);
    const double c33 = be * yAB;
    const double c34 = 2. * c1;
    const double c35 = 1. / c34;
    const double c36 = ae - 2. * c32 * (std::pow(c33 / c1, 2) + c35);
    const double c37 = c36 * c2;
    const double c38 = be * zAB;
    const double c39 = (ae - 2. * c32 * (std::pow(c38 / c1, 2) + c35)) * c2;
    const double c40 = ae * yAB;
    const double c41 = (c2 * std::pow(c40, 2)) / c10 + c24;
    const double c42 = c2 * c40;
    const double c43 = (c37 * c40) / c1 + (ae * 2. * be * c42) / c10;
    const double c44 = c37 / c34;
    const double c45 =
        (c43 * c40) / c1 + c44 + ((2. * be * c41 - c2) * ae) / c1;
    const double c46 = ae * zAB;
    const double c47 = (c2 * std::pow(c46, 2)) / c10 + c24;
    const double c48 = c2 * c46;
    const double c49 = (c39 * c46) / c1 + (ae * 2. * be * c48) / c10;
    const double c50 = c39 / c34;
    const double c51 =
        (c49 * c46) / c1 + c50 + ((2. * be * c47 - c2) * ae) / c1;
    const double c52 = (2. * c14 * c19) / c1 + (6. * ae * c16) / c8;
    const double c53 =
        (c52 * c19) / c1 +
        (c15 + 6. * ae * ((2. * c12 * c19) / c1 + (4. * ae * c6) / c28)) / c8;
    const double c54 = (c2 * std::pow(c33, 2)) / c10 + c24;
    const double c55 = (2. * ae * c2) / c8;
    const double c56 = (c19 * c6) / c10 + c55;
    const double c57 = c2 * c19;
    const double c58 = (c56 * c19) / c1 + (c6 + 2. * ae * c57) / c28;
    const double c59 = c2 * c33;
    const double c60 = ae * c59;
    const double c61 = -2. * c60;
    const double c62 = be * c61;
    const double c63 = c62 / c10 - (c37 * c33) / c1;
    const double c64 = 2. * ae * c54;
    const double c65 = c44 - (c63 * c33) / c1 + ((c64 - c2) * be) / c1;
    const double c66 = (c54 * c40) / c1 + (-2. * c59) / c28;
    const double c67 = c65 * c40 + c63 + 2. * be * c66 * ae;
    const double c68 = c24 - (c40 * c59) / c10;
    const double c69 = (c63 * c40) / c1 + c44 + (2. * be * c68 * ae) / c1;
    const double c70 = (c66 * c40) / c1 + (2. * c68 + c54) / c8;
    const double c71 = (c40 * c67) / c10 + (2. * c69 + c65) / c34 +
                       ((2. * be * c70 - c54) * ae) / c1;
    const double c72 = std::pow(c1, 3);
    const double c73 = (c2 * std::pow(c38, 2)) / c10 + c24;
    const double c74 = c2 * c38;
    const double c75 = ae * c74;
    const double c76 = -2. * c75;
    const double c77 = be * c76;
    const double c78 = c77 / c10 - (c39 * c38) / c1;
    const double c79 = 2. * ae * c73;
    const double c80 = c50 - (c78 * c38) / c1 + ((c79 - c2) * be) / c1;
    const double c81 = (c73 * c46) / c1 + (-2. * c74) / c28;
    const double c82 = c24 - (c46 * c74) / c10;
    const double c83 = (c81 * c46) / c1 + (2. * c82 + c73) / c8;
    const double c84 = c80 * c46 + c78 + 2. * be * c81 * ae;
    const double c85 = (c78 * c46) / c1 + c50 + (2. * be * c82 * ae) / c1;
    const double c86 = (c46 * c84) / c10 + (2. * c85 + c80) / c34 +
                       ((2. * be * c83 - c73) * ae) / c1;
    const double c87 =
        (c22 * c19) / c1 +
        (c52 + c17 + 6. * ae * ((c13 * c19) / c1 + (6. * c12) / c8)) / c8;
    const double c88 = c24 - (c19 * c4) / c10;
    const double c89 = (c29 * c19) / c1 + (c56 + c11 + 2. * ae * c88) / c8;
    const double c90 = c59 / c1;
    const double c91 = (c68 * c40) / c1 + (c42 / c1 - c90) / c8;
    const double c92 = (c69 * c40) / c1 + (c43 + c63) / c34 +
                       ((2. * be * c91 + c90) * ae) / c1;
    const double c93 = c74 / c1;
    const double c94 = (c82 * c46) / c1 + (c48 / c1 - c93) / c8;
    const double c95 = (c85 * c46) / c1 + (c49 + c78) / c34 +
                       ((2. * be * c94 + c93) * ae) / c1;
    const double gx200200 =
        (-0.5 *
         ((c21 * c19) / c1 +
          (2. * c22 + c18 +
           6. * ae * ((c20 * c19) / c1 + (2. * c13 + 4. * ae * c23) / c8)) /
              c8) *
         Pi) /
            c1 +
        c31 * c37 * c2 + c31 * c2 * c39;
    const double gx200020 =
        -0.5 * c18 * c41 * c2 + c23 * c45 * c2 + c23 * c41 * c39;
    const double gx200002 =
        -0.5 * c18 * c2 * c47 + c23 * c37 * c47 + c23 * c2 * c51;
    const double gx200110 =
        (c2 * -0.5 * c21 * c42) / c1 + c27 * c43 * c2 + (c39 * c27 * c42) / c1;
    const double gx200101 =
        (-0.5 * c21 * c2 * c48 + c27 * c37 * c48) / c1 + c27 * c2 * c49;
    const double gx200011 = (-0.5 * c18 * c42 * c48) / c10 +
                            (c23 * c43 * c48) / c1 + (c49 * c23 * c42) / c1;
    const double gx020200 =
        -0.5 * c53 * c54 * c2 + c58 * c65 * c2 + c58 * c54 * c39;
    const double gx020020 =
        (c2 * c71 * c6) / c1 - c14 * c70 * c2 + (c39 * c70 * c6) / c1;
    const double gx020002 =
        (c47 * c65 * c6) / c1 - c14 * c54 * c47 + (c51 * c54 * c6) / c1;
    const double gx020110 =
        -0.5 * c52 * c66 * c2 + (c2 * c56 * c67) / c1 + c56 * c66 * c39;
    const double gx020101 =
        (-0.5 * c52 * c54 * c48 + c56 * c65 * c48) / c1 + c56 * c54 * c49;
    const double gx020011 = (-2. * c5 * c67 * c48) / c72 -
                            (c14 * c66 * c48) / c1 + (c49 * c66 * c6) / c1;
    const double gx002200 =
        -0.5 * c53 * c2 * c73 + c58 * c37 * c73 + c58 * c2 * c80;
    const double gx002020 =
        (c73 * c45 * c6) / c1 - c14 * c41 * c73 + (c80 * c41 * c6) / c1;
    const double gx002002 =
        (c83 * c37 * c6) / c1 - c14 * c2 * c83 + (c86 * c2 * c6) / c1;
    const double gx002110 = (c73 * -0.5 * c52 * c42) / c1 + c56 * c43 * c73 +
                            (c80 * c56 * c42) / c1;
    const double gx002101 =
        -0.5 * c52 * c2 * c81 + c56 * c37 * c81 + (c56 * c2 * c84) / c1;
    const double gx002011 = (c81 * c43 * c6) / c1 - (c81 * c14 * c42) / c1 +
                            (-2. * c5 * c42 * c84) / c72;
    const double gx110200 =
        (c2 * 0.5 * c87 * c59) / c1 + c89 * c63 * c2 - (c39 * c89 * c59) / c1;
    const double gx110020 =
        -0.5 * c17 * c91 * c2 + c11 * c92 * c2 + c11 * c91 * c39;
    const double gx110002 =
        (c47 * 0.5 * c17 * c59) / c1 + c11 * c63 * c47 - (c51 * c11 * c59) / c1;
    const double gx110110 =
        -0.5 * c22 * c68 * c2 + c29 * c69 * c2 + c29 * c68 * c39;
    const double gx110101 = (0.5 * c22 * c59 * c48) / c10 +
                            (c29 * c63 * c48) / c1 - (c49 * c29 * c59) / c1;
    const double gx110011 =
        (-0.5 * c17 * c68 * c48 + c11 * c69 * c48) / c1 + c11 * c68 * c49;
    const double gx101200 =
        (0.5 * c87 * c2 * c74) / c1 - (c89 * c37 * c74) / c1 + c89 * c2 * c78;
    const double gx101020 =
        (0.5 * c17 * c41 * c74) / c1 - (c11 * c45 * c74) / c1 + c11 * c41 * c78;
    const double gx101002 =
        -0.5 * c17 * c2 * c94 + c11 * c37 * c94 + c11 * c2 * c95;
    const double gx101110 =
        (c78 * c29 * c42) / c1 -
        ((c29 * c43 * c74) / c1 + (-0.5 * c22 * c42 * c74) / c10);
    const double gx101101 =
        -0.5 * c22 * c2 * c82 + c29 * c37 * c82 + c29 * c2 * c85;
    const double gx101011 = (c82 * -0.5 * c17 * c42) / c1 + c11 * c43 * c82 +
                            (c85 * c11 * c42) / c1;
    const double gx011200 = -((c78 * c58 * c59) / c1 + (c58 * c63 * c74) / c1 +
                              (0.5 * c53 * c59 * c74) / c10);
    const double gx011020 =
        (c14 * c91 * c74) / c1 - (c92 * c6 * c74) / c10 + (c78 * c91 * c6) / c1;
    const double gx011002 =
        (c94 * c14 * c59 + c94 * c63 * c6) / c1 - (c95 * -2. * c5 * c59) / c10;
    const double gx011110 =
        (0.5 * c52 * c68 * c74) / c1 - (c56 * c69 * c74) / c1 + c56 * c68 * c78;
    const double gx011101 =
        (c82 * 0.5 * c52 * c59) / c1 + c56 * c63 * c82 - (c85 * c56 * c59) / c1;
    const double gx011011 =
        (c82 * c69 * c6) / c1 - c14 * c68 * c82 + (c85 * c68 * c6) / c1;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gx110110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gx110011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gx110002 -
              (std::sqrt(0.75) * gx110020 + std::sqrt(0.75) * gx110200));
    gx[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gx110101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gx110200 - std::sqrt(2.25) * gx110020);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gx011110;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gx011011;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gx011002 -
              (std::sqrt(0.75) * gx011020 + std::sqrt(0.75) * gx011200));
    gx[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gx011101;
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gx011200 - std::sqrt(2.25) * gx011020);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gx002110 -
              (std::sqrt(0.75) * gx020110 + std::sqrt(0.75) * gx200110));
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gx002011 -
              (std::sqrt(0.75) * gx020011 + std::sqrt(0.75) * gx200011));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (0.25 * gx200200 + 0.25 * gx200020 - 0.5 * gx200002 +
              0.25 * gx020200 + 0.25 * gx020020 - 0.5 * gx020002 -
              0.5 * gx002200 - 0.5 * gx002020 + gx002002);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx002101 -
              (std::sqrt(0.75) * gx020101 + std::sqrt(0.75) * gx200101));
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.1875) * gx200020 - std::sqrt(0.1875) * gx200200 -
              std::sqrt(0.1875) * gx020200 + std::sqrt(0.1875) * gx020020 +
              std::sqrt(0.75) * gx002200 - std::sqrt(0.75) * gx002020);
    gx[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gx101110;
    gx[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gx101011;
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gx101002 -
              (std::sqrt(0.75) * gx101020 + std::sqrt(0.75) * gx101200));
    gx[(Ai + 3) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gx101101;
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gx101200 - std::sqrt(2.25) * gx101020);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(2.25) * gx200110 - std::sqrt(2.25) * gx020110);
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(2.25) * gx200011 - std::sqrt(2.25) * gx020011);
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gx200002 -
              (std::sqrt(0.1875) * gx200020 + std::sqrt(0.1875) * gx200200) +
              std::sqrt(0.1875) * gx020200 + std::sqrt(0.1875) * gx020020 -
              std::sqrt(0.75) * gx020002);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(2.25) * gx200101 - std::sqrt(2.25) * gx020101);
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.5625) * gx200200 - std::sqrt(0.5625) * gx200020 -
              std::sqrt(0.5625) * gx020200 + std::sqrt(0.5625) * gx020020);
    const double c96 = ae - 2. * c32 * (std::pow(c3 / c1, 2) + c35);
    const double c97 = c96 * c2;
    const double c98 = c97 / c34;
    const double c99 = c7 / c10 - (c97 * c3) / c1;
    const double c100 = c98 - (c99 * c3) / c1 + ((c26 - c2) * be) / c1;
    const double c101 = c100 * c19 + c99 + 2. * be * c30 * ae;
    const double c102 = (c99 * c19) / c1 + c98 + (2. * be * c88 * ae) / c1;
    const double c103 = (c30 * c19) / c1 + (2. * c88 + c25) / c8;
    const double c104 = (c19 * c101) / c10 + (2. * c102 + c100) / c34 +
                        ((2. * be * c103 - c25) * ae) / c1;
    const double c105 = c9 - (-2. * c60 * c33) / c10;
    const double c106 = ae * c105;
    const double c107 = (-(4. * c62) / c1) / c8 - (2. * c106 * c33) / c1;
    const double c108 = ae * c107;
    const double c109 = (c40 * c61) / c10 + c55;
    const double c110 = (c109 * c40) / c1 + (c61 + 2. * ae * c42) / c28;
    const double c111 = 2. * c106;
    const double c112 = (2. * c108 * c40) / c1 + (6. * ae * c111) / c8;
    const double c113 = 2. * c108;
    const double c114 =
        (c112 * c40) / c1 +
        (c113 + 6. * ae * ((2. * c106 * c40) / c1 + (4. * ae * c61) / c28)) /
            c8;
    const double c115 = -0.5 * c114;
    const double c116 = -0.5 * c112;
    const double c117 = (c97 * c19) / c1 + (ae * 2. * be * c57) / c10;
    const double c118 = (c2 * std::pow(c19, 2)) / c10 + c24;
    const double c119 =
        (c117 * c19) / c1 + c98 + ((2. * be * c118 - c2) * ae) / c1;
    const double c120 =
        (c61 / c1 - (-2. * be * c59) / c1) / c8 - (c105 * c33) / c1;
    const double c121 = (-6. * be * c111) / c8 - (2. * c108 * c33) / c1;
    const double c122 = (c113 - 6. * be * c107) / c8 - (c121 * c33) / c1;
    const double c123 = -0.5 * c122;
    const double c124 = (c120 * c40) / c1 + (2. * c105 + c64) / c8;
    const double c125 = (c105 * c40) / c1 + (-4. * c60) / c28;
    const double c126 =
        (c124 * c40) / c1 + (2. * c125 + c120 + 2. * ae * c66) / c8;
    const double c127 = (c111 - 4. * be * c105) / c8 - (c107 * c33) / c1;
    const double c128 = (c122 * c40) / c1 + (2. * c121 + 6. * ae * c127) / c8;
    const double c129 = (c121 * c40) / c1 + (8. * c108) / c8;
    const double c130 = c4 / c1;
    const double c131 = (c88 * c19) / c1 + (c57 / c1 - c130) / c8;
    const double c132 = (c102 * c19) / c1 + (c117 + c99) / c34 +
                        ((2. * be * c131 + c130) * ae) / c1;
    const double c133 = -0.5 * c121;
    const double c134 = (c125 * c40) / c1 + (c109 + c105 + 2. * ae * c68) / c8;
    const double c135 =
        (c129 * c40) / c1 +
        (c112 + c121 + 6. * ae * ((c107 * c40) / c1 + (6. * c106) / c8)) / c8;
    const double c136 = -0.5 * c129;
    const double gy200200 =
        (c2 * c104 * c61) / c1 - c103 * c108 * c2 + (c39 * c103 * c61) / c1;
    const double gy200020 =
        c100 * c110 * c2 + c25 * c115 * c2 + c25 * c110 * c39;
    const double gy200002 =
        (c47 * c100 * c61) / c1 - c25 * c108 * c47 + (c51 * c25 * c61) / c1;
    const double gy200110 =
        (c2 * c109 * c101) / c1 + c30 * c116 * c2 + c30 * c109 * c39;
    const double gy200101 = (c101 * c61 * c48) / c72 - (c30 * c108 * c48) / c1 +
                            (c49 * c30 * c61) / c1;
    const double gy200011 =
        (c100 * c109 * c48 + c25 * c116 * c48) / c1 + c25 * c109 * c49;
    const double gy020200 =
        c119 * c120 * c2 + c118 * c123 * c2 + c118 * c120 * c39;
    const double gy020020 =
        c97 * c126 * c2 +
        (-0.5 *
         ((c128 * c40) / c1 +
          (2. * c129 + c122 +
           6. * ae * ((c127 * c40) / c1 + (2. * c107 + 4. * ae * c120) / c8)) /
              c8) *
         Pi) /
            c1 +
        c2 * c126 * c39;
    const double gy020002 =
        c97 * c120 * c47 + c2 * c123 * c47 + c2 * c120 * c51;
    const double gy020110 = c117 * c124 * c2 + (c2 * -0.5 * c128 * c57) / c1 +
                            (c39 * c124 * c57) / c1;
    const double gy020101 = (c117 * c120 * c48) / c1 +
                            (-0.5 * c122 * c57 * c48) / c10 +
                            (c49 * c120 * c57) / c1;
    const double gy020011 =
        (c97 * c124 * c48 + c2 * -0.5 * c128 * c48) / c1 + c2 * c124 * c49;
    const double gy002200 =
        (c73 * c119 * c61) / c1 - c118 * c108 * c73 + (c80 * c118 * c61) / c1;
    const double gy002020 =
        c97 * c110 * c73 + c2 * c115 * c73 + c2 * c110 * c80;
    const double gy002002 =
        (c83 * c97 * c61) / c1 - c2 * c108 * c83 + (c86 * c2 * c61) / c1;
    const double gy002110 = c117 * c109 * c73 + (c73 * -0.5 * c112 * c57) / c1 +
                            (c80 * c109 * c57) / c1;
    const double gy002101 = (c81 * c117 * c61) / c1 - (c81 * c108 * c57) / c1 +
                            (c57 * c61 * c84) / c72;
    const double gy002011 =
        c97 * c109 * c81 + c2 * c116 * c81 + (c2 * c109 * c84) / c1;
    const double gy110200 =
        c132 * c105 * c2 + c131 * c133 * c2 + c131 * c105 * c39;
    const double gy110020 =
        c99 * c134 * c2 - (c2 * -0.5 * c135 * c4) / c1 - (c39 * c134 * c4) / c1;
    const double gy110002 = c99 * c105 * c47 - (c47 * -0.5 * c121 * c4) / c1 -
                            (c51 * c105 * c4) / c1;
    const double gy110110 =
        c102 * c125 * c2 + c88 * c136 * c2 + c88 * c125 * c39;
    const double gy110101 =
        (c102 * c105 * c48 + c88 * c133 * c48) / c1 + c88 * c105 * c49;
    const double gy110011 = (c99 * c125 * c48) / c1 -
                            (c48 * -0.5 * c129 * c4) / c10 -
                            (c49 * c125 * c4) / c1;
    const double gy101200 = (c131 * c108 * c74) / c1 -
                            (c132 * c61 * c74) / c10 + (c78 * c131 * c61) / c1;
    const double gy101020 = (-0.5 * c114 * c4 * c74) / c10 -
                            (c99 * c110 * c74) / c1 - (c78 * c110 * c4) / c1;
    const double gy101002 =
        (c94 * c99 * c61 + c94 * c108 * c4) / c1 - (c95 * -2. * c60 * c4) / c10;
    const double gy101110 =
        c88 * c109 * c78 - (c88 * c116 * c74 + c102 * c109 * c74) / c1;
    const double gy101101 =
        (c82 * c102 * c61) / c1 - c88 * c108 * c82 + (c85 * c88 * c61) / c1;
    const double gy101011 = c99 * c109 * c82 - (c82 * -0.5 * c112 * c4) / c1 -
                            (c85 * c109 * c4) / c1;
    const double gy011200 =
        c118 * c105 * c78 - (c118 * c133 * c74 + c119 * c105 * c74) / c1;
    const double gy011020 =
        c2 * c134 * c78 - (c2 * -0.5 * c135 * c74 + c97 * c134 * c74) / c1;
    const double gy011002 =
        c97 * c105 * c94 + c2 * c133 * c94 + c2 * c105 * c95;
    const double gy011110 = (-(-0.5 * c129 * c57 * c74) / c1) / c1 -
                            (c117 * c125 * c74) / c1 + (c78 * c125 * c57) / c1;
    const double gy011101 = c117 * c105 * c82 + (c82 * -0.5 * c121 * c57) / c1 +
                            (c85 * c105 * c57) / c1;
    const double gy011011 =
        c97 * c125 * c82 + c2 * c136 * c82 + c2 * c125 * c85;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gy110110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gy110011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gy110002 -
              (std::sqrt(0.75) * gy110020 + std::sqrt(0.75) * gy110200));
    gy[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gy110101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gy110200 - std::sqrt(2.25) * gy110020);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gy011110;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gy011011;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gy011002 -
              (std::sqrt(0.75) * gy011020 + std::sqrt(0.75) * gy011200));
    gy[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gy011101;
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gy011200 - std::sqrt(2.25) * gy011020);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gy002110 -
              (std::sqrt(0.75) * gy020110 + std::sqrt(0.75) * gy200110));
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gy002011 -
              (std::sqrt(0.75) * gy020011 + std::sqrt(0.75) * gy200011));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (0.25 * gy200200 + 0.25 * gy200020 - 0.5 * gy200002 +
              0.25 * gy020200 + 0.25 * gy020020 - 0.5 * gy020002 -
              0.5 * gy002200 - 0.5 * gy002020 + gy002002);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy002101 -
              (std::sqrt(0.75) * gy020101 + std::sqrt(0.75) * gy200101));
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.1875) * gy200020 - std::sqrt(0.1875) * gy200200 -
              std::sqrt(0.1875) * gy020200 + std::sqrt(0.1875) * gy020020 +
              std::sqrt(0.75) * gy002200 - std::sqrt(0.75) * gy002020);
    gy[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gy101110;
    gy[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gy101011;
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gy101002 -
              (std::sqrt(0.75) * gy101020 + std::sqrt(0.75) * gy101200));
    gy[(Ai + 3) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gy101101;
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gy101200 - std::sqrt(2.25) * gy101020);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(2.25) * gy200110 - std::sqrt(2.25) * gy020110);
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(2.25) * gy200011 - std::sqrt(2.25) * gy020011);
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gy200002 -
              (std::sqrt(0.1875) * gy200020 + std::sqrt(0.1875) * gy200200) +
              std::sqrt(0.1875) * gy020200 + std::sqrt(0.1875) * gy020020 -
              std::sqrt(0.75) * gy020002);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(2.25) * gy200101 - std::sqrt(2.25) * gy020101);
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.5625) * gy200200 - std::sqrt(0.5625) * gy200020 -
              std::sqrt(0.5625) * gy020200 + std::sqrt(0.5625) * gy020020);
    const double c137 = c9 - (-2. * c75 * c38) / c10;
    const double c138 = ae * c137;
    const double c139 = (-(4. * c77) / c1) / c8 - (2. * c138 * c38) / c1;
    const double c140 = ae * c139;
    const double c141 = (c46 * c76) / c10 + c55;
    const double c142 = (c141 * c46) / c1 + (c76 + 2. * ae * c48) / c28;
    const double c143 = 2. * c138;
    const double c144 = (2. * c140 * c46) / c1 + (6. * ae * c143) / c8;
    const double c145 = 2. * c140;
    const double c146 =
        (c144 * c46) / c1 +
        (c145 + 6. * ae * ((2. * c138 * c46) / c1 + (4. * ae * c76) / c28)) /
            c8;
    const double c147 = -0.5 * c146;
    const double c148 = -0.5 * c144;
    const double c149 =
        (c76 / c1 - (-2. * be * c74) / c1) / c8 - (c137 * c38) / c1;
    const double c150 = (-6. * be * c143) / c8 - (2. * c140 * c38) / c1;
    const double c151 = (c145 - 6. * be * c139) / c8 - (c150 * c38) / c1;
    const double c152 = -0.5 * c151;
    const double c153 = (c149 * c46) / c1 + (2. * c137 + c79) / c8;
    const double c154 = (c137 * c46) / c1 + (-4. * c75) / c28;
    const double c155 =
        (c153 * c46) / c1 + (2. * c154 + c149 + 2. * ae * c81) / c8;
    const double c156 = (c143 - 4. * be * c137) / c8 - (c139 * c38) / c1;
    const double c157 = (c151 * c46) / c1 + (2. * c150 + 6. * ae * c156) / c8;
    const double c158 = (c150 * c46) / c1 + (8. * c140) / c8;
    const double c159 = -0.5 * c150;
    const double c160 = (c154 * c46) / c1 + (c141 + c137 + 2. * ae * c82) / c8;
    const double c161 =
        (c158 * c46) / c1 +
        (c144 + c150 + 6. * ae * ((c139 * c46) / c1 + (6. * c138) / c8)) / c8;
    const double c162 = -0.5 * c158;
    const double gz200200 =
        (c104 * c2 * c76 + c103 * c37 * c76) / c1 - c103 * c2 * c140;
    const double gz200020 =
        (c100 * c41 * c76 + c25 * c45 * c76) / c1 - c25 * c41 * c140;
    const double gz200002 =
        c100 * c2 * c142 + c25 * c37 * c142 + c25 * c2 * c147;
    const double gz200110 = (c101 * c42 * c76) / c72 + (c30 * c43 * c76) / c1 -
                            (c140 * c30 * c42) / c1;
    const double gz200101 =
        (c141 * c2 * c101) / c1 + c30 * c37 * c141 + c30 * c2 * c148;
    const double gz200011 = (c141 * c100 * c42) / c1 + c25 * c43 * c141 +
                            (-0.5 * c144 * c25 * c42) / c1;
    const double gz020200 =
        (c119 * c54 * c76 + c118 * c65 * c76) / c1 - c118 * c54 * c140;
    const double gz020020 =
        (c97 * c70 * c76 + c2 * c71 * c76) / c1 - c2 * c70 * c140;
    const double gz020002 =
        c97 * c54 * c142 + c2 * c65 * c142 + c2 * c54 * c147;
    const double gz020110 = (c117 * c66 * c76) / c1 + (c57 * c67 * c76) / c72 -
                            (c140 * c66 * c57) / c1;
    const double gz020101 = c117 * c54 * c141 + (c141 * c65 * c57) / c1 +
                            (-0.5 * c144 * c54 * c57) / c1;
    const double gz020011 =
        c97 * c66 * c141 + (c141 * c2 * c67) / c1 + c2 * c66 * c148;
    const double gz002200 =
        c119 * c2 * c149 + c118 * c37 * c149 + c118 * c2 * c152;
    const double gz002020 =
        c97 * c41 * c149 + c2 * c45 * c149 + c2 * c41 * c152;
    const double gz002002 =
        (c155 * c96 * Pi + c155 * c36 * Pi -
         0.5 *
             ((c157 * c46) / c1 +
              (2. * c158 + c151 +
               6. * ae *
                   ((c156 * c46) / c1 + (2. * c139 + 4. * ae * c149) / c8)) /
                  c8) *
             Pi) /
        c1;
    const double gz002110 = (c149 * c117 * c42 + c149 * c43 * c57) / c1 +
                            (-0.5 * c151 * c57 * c42) / c10;
    const double gz002101 = c117 * c2 * c153 + (c153 * c37 * c57) / c1 +
                            (-0.5 * c157 * c19 * Pi) / c10;
    const double gz002011 = (c153 * c97 * c42) / c1 + c2 * c43 * c153 +
                            (-0.5 * c157 * c40 * Pi) / c10;
    const double gz110200 = (c131 * c63 * c76) / c1 -
                            (-2. * c75 * c132 * c59) / c10 +
                            (c140 * c131 * c59) / c1;
    const double gz110020 = (c99 * c91 * c76) / c1 -
                            (-2. * c75 * c92 * c4) / c10 +
                            (c140 * c91 * c4) / c1;
    const double gz110002 = (-0.5 * c146 * c4 * c59) / c10 -
                            (c142 * c63 * c4 + c142 * c99 * c59) / c1;
    const double gz110110 =
        (c102 * c68 * c76 + c88 * c69 * c76) / c1 - c88 * c68 * c140;
    const double gz110101 = c88 * c63 * c141 - (c141 * c102 * c59) / c1 -
                            (-0.5 * c144 * c88 * c59) / c1;
    const double gz110011 = c99 * c68 * c141 - (c141 * c69 * c4) / c1 -
                            (-0.5 * c144 * c68 * c4) / c1;
    const double gz101200 =
        c132 * c2 * c137 + c131 * c37 * c137 + c131 * c2 * c159;
    const double gz101020 = c99 * c41 * c137 - (c137 * c45 * c4) / c1 -
                            (-0.5 * c150 * c41 * c4) / c1;
    const double gz101002 = c99 * c2 * c160 - (c160 * c37 * c4) / c1 -
                            (-0.5 * c161 * c3 * Pi) / c10;
    const double gz101110 = (c137 * c102 * c42) / c1 + c88 * c43 * c137 +
                            (-0.5 * c150 * c88 * c42) / c1;
    const double gz101101 =
        c102 * c2 * c154 + c88 * c37 * c154 + c88 * c2 * c162;
    const double gz101011 = (c154 * c99 * c42) / c1 - (c154 * c43 * c4) / c1 +
                            (0.5 * c158 * c42 * c4) / c10;
    const double gz011200 = c118 * c63 * c137 - (c137 * c119 * c59) / c1 -
                            (-0.5 * c150 * c118 * c59) / c1;
    const double gz011020 =
        c97 * c91 * c137 + c2 * c92 * c137 + c2 * c91 * c159;
    const double gz011002 = c2 * c63 * c160 - (c160 * c97 * c59) / c1 -
                            (-0.5 * c161 * c33 * Pi) / c10;
    const double gz011110 = c117 * c68 * c137 + (c137 * c69 * c57) / c1 +
                            (-0.5 * c150 * c68 * c57) / c1;
    const double gz011101 = (c154 * c63 * c57) / c1 - (c154 * c117 * c59) / c1 +
                            (0.5 * c158 * c57 * c59) / c10;
    const double gz011011 =
        c97 * c68 * c154 + c2 * c69 * c154 + c2 * c68 * c162;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gz110110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gz110011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gz110002 -
              (std::sqrt(0.75) * gz110020 + std::sqrt(0.75) * gz110200));
    gz[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gz110101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gz110200 - std::sqrt(2.25) * gz110020);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gz011110;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gz011011;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gz011002 -
              (std::sqrt(0.75) * gz011020 + std::sqrt(0.75) * gz011200));
    gz[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gz011101;
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gz011200 - std::sqrt(2.25) * gz011020);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gz002110 -
              (std::sqrt(0.75) * gz020110 + std::sqrt(0.75) * gz200110));
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gz002011 -
              (std::sqrt(0.75) * gz020011 + std::sqrt(0.75) * gz200011));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (0.25 * gz200200 + 0.25 * gz200020 - 0.5 * gz200002 +
              0.25 * gz020200 + 0.25 * gz020020 - 0.5 * gz020002 -
              0.5 * gz002200 - 0.5 * gz002020 + gz002002);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz002101 -
              (std::sqrt(0.75) * gz020101 + std::sqrt(0.75) * gz200101));
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.1875) * gz200020 - std::sqrt(0.1875) * gz200200 -
              std::sqrt(0.1875) * gz020200 + std::sqrt(0.1875) * gz020020 +
              std::sqrt(0.75) * gz002200 - std::sqrt(0.75) * gz002020);
    gz[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gz101110;
    gz[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gz101011;
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gz101002 -
              (std::sqrt(0.75) * gz101020 + std::sqrt(0.75) * gz101200));
    gz[(Ai + 3) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gz101101;
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gz101200 - std::sqrt(2.25) * gz101020);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(2.25) * gz200110 - std::sqrt(2.25) * gz020110);
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(2.25) * gz200011 - std::sqrt(2.25) * gz020011);
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gz200002 -
              (std::sqrt(0.1875) * gz200020 + std::sqrt(0.1875) * gz200200) +
              std::sqrt(0.1875) * gz020200 + std::sqrt(0.1875) * gz020020 -
              std::sqrt(0.75) * gz020002);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(2.25) * gz200101 - std::sqrt(2.25) * gz020101);
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.5625) * gz200200 - std::sqrt(0.5625) * gz200020 -
              std::sqrt(0.5625) * gz020200 + std::sqrt(0.5625) * gz020020);
}
