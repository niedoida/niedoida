/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_21_3(double ae,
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
    const double c20 = be * c5;
    const double c21 = (c15 * c13) / c1;
    const double c22 = -((c14 * c20) / c1 + c10 * c21);
    const double c23 = c22 + c5 * c14;
    const double c24 = bs[3];
    const double c25 = c24 * c11;
    const double c26 = c3 * c16 + c21 - c10 * c25;
    const double c27 = c16 / c18;
    const double c28 = c3 * c17 + c19 + c23 - c10 * c26 - c27;
    const double c29 = (c14 - c21) / (2. * c1);
    const double c30 = (c24 * c13) / c1;
    const double c31 = -((c21 * c20) / c1 + c10 * c30);
    const double c32 = c31 + c5 * c21;
    const double c33 = bs[4];
    const double c34 = c33 * c11;
    const double c35 = c25 / c18;
    const double c36 = (ae * yA + be * yB) / c1;
    const double c37 = c36 - yB;
    const double c38 = c36 - yC;
    const double c39 = c37 * c12 - c38 * c16;
    const double c40 = be * c6;
    const double c41 = -((c14 * c40) / c1 + c38 * c21);
    const double c42 = c41 + c6 * c14;
    const double c43 = c37 * c16 - c38 * c25;
    const double c44 = c3 * c39 + c42 - c10 * c43;
    const double c45 = -((c21 * c40) / c1 + c38 * c30);
    const double c46 = c45 + c6 * c21;
    const double c47 = c37 * c25 - c38 * c34;
    const double c48 = c3 * c44 + c39 / c18 + -((c23 * c40) / c1 + c38 * c32) +
                       c6 * c23 - c10 * (c3 * c43 + c46 - c10 * c47) -
                       c43 / c18;
    const double c49 = (ae * zA + be * zB) / c1;
    const double c50 = c49 - zB;
    const double c51 = c49 - zC;
    const double c52 = c50 * c12 - c51 * c16;
    const double c53 = be * c7;
    const double c54 = -((c14 * c53) / c1 + c51 * c21);
    const double c55 = c54 + c7 * c14;
    const double c56 = c50 * c16 - c51 * c25;
    const double c57 = c3 * c52 + c55 - c10 * c56;
    const double c58 = c52 / c18;
    const double c59 = -((c21 * c53) / c1 + c51 * c30);
    const double c60 = c59 + c7 * c21;
    const double c61 = c50 * c25 - c51 * c34;
    const double c62 = c56 / c18;
    const double c63 = c3 * c57 + c58 + -((c23 * c53) / c1 + c51 * c32) +
                       c7 * c23 - c10 * (c3 * c56 + c60 - c10 * c61) - c62;
    const double c64 = c37 * c39 + c19 - c38 * c43 - c27;
    const double c65 =
        c29 - ((c41 * c40) / c1 + c38 * c45) + c6 * c41 + c6 * c42;
    const double c66 = c37 * c43 + c27 - c38 * c47 - c35;
    const double c67 = c3 * c64 + c65 - c10 * c66 - c6 * c44;
    const double c68 = c44 - c6 * c17;
    const double c69 = c64 - c6 * c39;
    const double c70 = c37 * c52 - c38 * c56;
    const double c71 = c37 * c56 - c38 * c61;
    const double c72 = c37 * c70 + c58 - c38 * c71 - c62;
    const double c73 = c70 - c6 * c52;
    const double c74 = c50 * c52 + c19 - c51 * c56 - c27;
    const double c75 =
        c29 - ((c54 * c53) / c1 + c51 * c59) + c7 * c54 + c7 * c55;
    const double c76 = c50 * c56 + c27 - c51 * c61 - c35;
    const double c77 = c3 * c74 + c75 - c10 * c76 - c7 * c57;
    const double c78 = c57 - c7 * c17;
    const double c79 = c37 * c74 - c38 * c76 - c7 * c70;
    const double c80 = c70 - c7 * c39;
    const double c81 = c74 - c7 * c52;
    const double c82 = -((c42 * c53) / c1 + c51 * c46) + c7 * c42;
    const double c83 = c3 * c70 + c82 - c10 * c71;
    const double c84 = c83 - c7 * c44;
    const double gx200100 =
        c3 * c28 + c17 / c1 + c29 - ((c22 * c20) / c1 + c10 * c31) + c5 * c22 +
        c5 * c23 -
        c10 *
            (c3 * c26 + c27 + c32 - c10 * (c3 * c25 + c30 - c10 * c34) - c35) -
        c26 / c1 - c5 * c28 - c5 * (c28 - c5 * c17);
    const double gx200010 = c48 - c5 * c44 - c5 * (c44 - c5 * c39);
    const double gx200001 = c63 - c5 * c57 - c5 * (c57 - c5 * c52);
    const double gx020100 = c67 - c6 * c68;
    const double gx020010 =
        c37 * c64 + c39 / c1 - c38 * c66 - c43 / c1 - c6 * c64 - c6 * c69;
    const double gx020001 = c72 - c6 * c70 - c6 * c73;
    const double gx002100 = c77 - c7 * c78;
    const double gx002010 = c79 - c7 * c80;
    const double gx002001 =
        c50 * c74 + c52 / c1 - c51 * c76 - c56 / c1 - c7 * c74 - c7 * c81;
    const double gx110100 = c48 - c6 * c28 - c5 * c68;
    const double gx110010 = c67 - c5 * c69;
    const double gx110001 = c83 - c6 * c57 - c5 * c73;
    const double gx101100 = c63 - c7 * c28 - c5 * c78;
    const double gx101010 = c84 - c5 * c80;
    const double gx101001 = c77 - c5 * c81;
    const double gx011100 = c84 - c6 * c78;
    const double gx011010 = c72 - c7 * c64 - c6 * c80;
    const double gx011001 = c79 - c6 * c81;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx110100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx110010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += std::sqrt(3.0) * gx110001;
    gx[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx011100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx011010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += std::sqrt(3.0) * gx011001;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gx200100 - 0.5 * gx020100 + gx002100;
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        -0.5 * gx200010 - 0.5 * gx020010 + gx002010;
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        -0.5 * gx200001 - 0.5 * gx020001 + gx002001;
    gx[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx101100;
    gx[(Ai + 3) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx101010;
    gx[(Ai + 3) * matrix_size + Bi + 2] += std::sqrt(3.0) * gx101001;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gx200100 - std::sqrt(0.75) * gx020100;
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        std::sqrt(0.75) * gx200010 - std::sqrt(0.75) * gx020010;
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        std::sqrt(0.75) * gx200001 - std::sqrt(0.75) * gx020001;
    const double c85 = 4. * c9 * c38;
    const double c86 = c4 * c85;
    const double c87 = c15 * c85;
    const double c88 = c3 * c86 - c10 * c87;
    const double c89 = c86 / c18;
    const double c90 = c24 * c85;
    const double c91 = c3 * c87 - c10 * c90;
    const double c92 = c87 / c18;
    const double c93 = c3 * c88 + c89 - c10 * c91 - c92;
    const double c94 = c33 * c85;
    const double c95 = c90 / c18;
    const double c96 = c37 * c86 + c14 - c38 * c87;
    const double c97 = c37 * c87 + c21 - c38 * c90;
    const double c98 = c3 * c96 - c10 * c97;
    const double c99 = c37 * c90 + c30 - c38 * c94;
    const double c100 =
        c3 * c98 + c96 / c18 - c10 * (c3 * c97 - c10 * c99) - c97 / c18;
    const double c101 = c50 * c86 - c51 * c87;
    const double c102 = c50 * c87 - c51 * c90;
    const double c103 = c3 * c101 - c10 * c102;
    const double c104 = c101 / c18;
    const double c105 = c50 * c90 - c51 * c94;
    const double c106 = c102 / c18;
    const double c107 =
        c3 * c103 + c104 - c10 * (c3 * c102 - c10 * c105) - c106;
    const double c108 = c37 * c96 + c89 + c42 - c38 * c97 - c92;
    const double c109 = c37 * c97 + c92 + c46 - c38 * c99 - c95;
    const double c110 = c3 * c108 - c10 * c109 - c6 * c98;
    const double c111 = c98 - c6 * c88;
    const double c112 = c108 - c6 * c96;
    const double c113 = c37 * c101 + c55 - c38 * c102;
    const double c114 = c37 * c102 + c60 - c38 * c105;
    const double c115 = c37 * c113 + c104 + c82 - c38 * c114 - c106;
    const double c116 = c113 - c6 * c101;
    const double c117 = c50 * c101 + c89 - c51 * c102 - c92;
    const double c118 = c50 * c102 + c92 - c51 * c105 - c95;
    const double c119 = c3 * c117 - c10 * c118 - c7 * c103;
    const double c120 = c103 - c7 * c88;
    const double c121 = c37 * c117 + c75 - c38 * c118 - c7 * c113;
    const double c122 = c113 - c7 * c96;
    const double c123 = c117 - c7 * c101;
    const double c124 = c3 * c113 - c10 * c114;
    const double c125 = c124 - c7 * c98;
    const double gy200100 =
        c3 * c93 + c88 / c1 -
        c10 * (c3 * c91 + c92 - c10 * (c3 * c90 - c10 * c94) - c95) - c91 / c1 -
        c5 * c93 - c5 * (c93 - c5 * c88);
    const double gy200010 = c100 - c5 * c98 - c5 * (c98 - c5 * c96);
    const double gy200001 = c107 - c5 * c103 - c5 * (c103 - c5 * c101);
    const double gy020100 = c110 - c6 * c111;
    const double gy020010 = c37 * c108 + c96 / c1 + c65 - c38 * c109 -
                            c97 / c1 - c6 * c108 - c6 * c112;
    const double gy020001 = c115 - c6 * c113 - c6 * c116;
    const double gy002100 = c119 - c7 * c120;
    const double gy002010 = c121 - c7 * c122;
    const double gy002001 =
        c50 * c117 + c101 / c1 - c51 * c118 - c102 / c1 - c7 * c117 - c7 * c123;
    const double gy110100 = c100 - c6 * c93 - c5 * c111;
    const double gy110010 = c110 - c5 * c112;
    const double gy110001 = c124 - c6 * c103 - c5 * c116;
    const double gy101100 = c107 - c7 * c93 - c5 * c120;
    const double gy101010 = c125 - c5 * c122;
    const double gy101001 = c119 - c5 * c123;
    const double gy011100 = c125 - c6 * c120;
    const double gy011010 = c115 - c7 * c108 - c6 * c122;
    const double gy011001 = c121 - c6 * c123;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy110100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy110010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += std::sqrt(3.0) * gy110001;
    gy[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy011100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy011010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += std::sqrt(3.0) * gy011001;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gy200100 - 0.5 * gy020100 + gy002100;
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        -0.5 * gy200010 - 0.5 * gy020010 + gy002010;
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        -0.5 * gy200001 - 0.5 * gy020001 + gy002001;
    gy[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy101100;
    gy[(Ai + 3) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy101010;
    gy[(Ai + 3) * matrix_size + Bi + 2] += std::sqrt(3.0) * gy101001;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gy200100 - std::sqrt(0.75) * gy020100;
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        std::sqrt(0.75) * gy200010 - std::sqrt(0.75) * gy020010;
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        std::sqrt(0.75) * gy200001 - std::sqrt(0.75) * gy020001;
    const double c126 = 4. * c9 * c51;
    const double c127 = c4 * c126;
    const double c128 = c15 * c126;
    const double c129 = c3 * c127 - c10 * c128;
    const double c130 = c127 / c18;
    const double c131 = c24 * c126;
    const double c132 = c3 * c128 - c10 * c131;
    const double c133 = c128 / c18;
    const double c134 = c3 * c129 + c130 - c10 * c132 - c133;
    const double c135 = c33 * c126;
    const double c136 = c131 / c18;
    const double c137 = c37 * c127 - c38 * c128;
    const double c138 = c37 * c128 - c38 * c131;
    const double c139 = c3 * c137 - c10 * c138;
    const double c140 = c37 * c131 - c38 * c135;
    const double c141 =
        c3 * c139 + c137 / c18 - c10 * (c3 * c138 - c10 * c140) - c138 / c18;
    const double c142 = c50 * c127 + c14 - c51 * c128;
    const double c143 = c50 * c128 + c21 - c51 * c131;
    const double c144 = c3 * c142 - c10 * c143;
    const double c145 = c142 / c18;
    const double c146 = c50 * c131 + c30 - c51 * c135;
    const double c147 = c143 / c18;
    const double c148 =
        c3 * c144 + c145 - c10 * (c3 * c143 - c10 * c146) - c147;
    const double c149 = c37 * c137 + c130 - c38 * c138 - c133;
    const double c150 = c37 * c138 + c133 - c38 * c140 - c136;
    const double c151 = c3 * c149 - c10 * c150 - c6 * c139;
    const double c152 = c139 - c6 * c129;
    const double c153 = c149 - c6 * c137;
    const double c154 = c37 * c142 - c38 * c143;
    const double c155 = c37 * c143 - c38 * c146;
    const double c156 = c37 * c154 + c145 - c38 * c155 - c147;
    const double c157 = c154 - c6 * c142;
    const double c158 = c50 * c142 + c130 + c55 - c51 * c143 - c133;
    const double c159 = c50 * c143 + c133 + c60 - c51 * c146 - c136;
    const double c160 = c3 * c158 - c10 * c159 - c7 * c144;
    const double c161 = c144 - c7 * c129;
    const double c162 = c37 * c158 - c38 * c159 - c7 * c154;
    const double c163 = c154 - c7 * c137;
    const double c164 = c158 - c7 * c142;
    const double c165 = c3 * c154 - c10 * c155;
    const double c166 = c165 - c7 * c139;
    const double gz200100 =
        c3 * c134 + c129 / c1 -
        c10 * (c3 * c132 + c133 - c10 * (c3 * c131 - c10 * c135) - c136) -
        c132 / c1 - c5 * c134 - c5 * (c134 - c5 * c129);
    const double gz200010 = c141 - c5 * c139 - c5 * (c139 - c5 * c137);
    const double gz200001 = c148 - c5 * c144 - c5 * (c144 - c5 * c142);
    const double gz020100 = c151 - c6 * c152;
    const double gz020010 =
        c37 * c149 + c137 / c1 - c38 * c150 - c138 / c1 - c6 * c149 - c6 * c153;
    const double gz020001 = c156 - c6 * c154 - c6 * c157;
    const double gz002100 = c160 - c7 * c161;
    const double gz002010 = c162 - c7 * c163;
    const double gz002001 = c50 * c158 + c142 / c1 + c75 - c51 * c159 -
                            c143 / c1 - c7 * c158 - c7 * c164;
    const double gz110100 = c141 - c6 * c134 - c5 * c152;
    const double gz110010 = c151 - c5 * c153;
    const double gz110001 = c165 - c6 * c144 - c5 * c157;
    const double gz101100 = c148 - c7 * c134 - c5 * c161;
    const double gz101010 = c166 - c5 * c163;
    const double gz101001 = c160 - c5 * c164;
    const double gz011100 = c166 - c6 * c161;
    const double gz011010 = c156 - c7 * c149 - c6 * c163;
    const double gz011001 = c162 - c6 * c164;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz110100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz110010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += std::sqrt(3.0) * gz110001;
    gz[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz011100;
    gz[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz011010;
    gz[(Ai + 1) * matrix_size + Bi + 2] += std::sqrt(3.0) * gz011001;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        -0.5 * gz200100 - 0.5 * gz020100 + gz002100;
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        -0.5 * gz200010 - 0.5 * gz020010 + gz002010;
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        -0.5 * gz200001 - 0.5 * gz020001 + gz002001;
    gz[(Ai + 3) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz101100;
    gz[(Ai + 3) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz101010;
    gz[(Ai + 3) * matrix_size + Bi + 2] += std::sqrt(3.0) * gz101001;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        std::sqrt(0.75) * gz200100 - std::sqrt(0.75) * gz020100;
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        std::sqrt(0.75) * gz200010 - std::sqrt(0.75) * gz020010;
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        std::sqrt(0.75) * gz200001 - std::sqrt(0.75) * gz020001;
}
