/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_12_1(double ae,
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
    const double c1 = bs[0];
    const double c2 = xA - xB;
    const double c3 = yA - yB;
    const double c4 = zA - zB;
    const double c5 = ae * be;
    const double c6 = ae + be;
    const double c7 = std::exp(
        -((std::pow(c2, 2) + std::pow(c3, 2) + std::pow(c4, 2)) * c5) / c6);
    const double c8 = c7 * 2. * Pi;
    const double c9 = (c1 * c8) / c6;
    const double c10 = bs[1];
    const double c11 = (c10 * c8) / c6;
    const double c12 = 2. * c6;
    const double c13 = (c9 - c11) / c12;
    const double c14 = be * c2;
    const double c15 = (ae * xA + be * xB) / c6;
    const double c16 = c15 - xC;
    const double c17 = -((c9 * c14) / c6 + c16 * c11);
    const double c18 = bs[2];
    const double c19 = (c18 * c8) / c6;
    const double c20 = -((c11 * c14) / c6 + c16 * c19);
    const double c21 = c17 + c2 * c9;
    const double c22 =
        c13 - ((c17 * c14) / c6 + c16 * c20) + c2 * c17 + c2 * c21;
    const double c23 = c15 - xB;
    const double c24 = (c9 * ae) / c6;
    const double c25 = c2 * c5;
    const double c26 = ae * c16;
    const double c27 = c7 * 4. * Pi;
    const double c28 = -(((c1 * c25) / c6 + c10 * c26) * c27) / c6;
    const double c29 = (c11 * ae) / c6;
    const double c30 = -(((c10 * c25) / c6 + c18 * c26) * c27) / c6;
    const double c31 = c24 + c23 * c28 - c29 - c16 * c30;
    const double c32 = 2. * c6;
    const double c33 = c28 / c32;
    const double c34 = c20 + c2 * c11;
    const double c35 = (c34 * ae) / c6;
    const double c36 = (c19 * ae) / c6;
    const double c37 = bs[3];
    const double c38 = -(((c18 * c25) / c6 + c37 * c26) * c27) / c6;
    const double c39 = c29 + c23 * c30 - c36 - c16 * c38;
    const double c40 = c30 / c32;
    const double c41 =
        (c21 * ae) / c6 + c23 * c31 + c33 - c35 - c16 * c39 - c40;
    const double c42 = (c11 - c19) / c12;
    const double c43 = (c37 * c8) / c6;
    const double c44 = -((c19 * c14) / c6 + c16 * c43);
    const double c45 = c44 + c2 * c19;
    const double c46 = (c43 * ae) / c6;
    const double c47 = bs[4];
    const double c48 = -(((c37 * c25) / c6 + c47 * c26) * c27) / c6;
    const double c49 = c38 / c32;
    const double c50 = be * c3;
    const double c51 = (ae * yA + be * yB) / c6;
    const double c52 = c51 - yC;
    const double c53 = -((c9 * c50) / c6 + c52 * c11);
    const double c54 = -((c11 * c50) / c6 + c52 * c19);
    const double c55 = c53 + c3 * c9;
    const double c56 =
        c13 - ((c53 * c50) / c6 + c52 * c54) + c3 * c53 + c3 * c55;
    const double c57 = (c56 * ae) / c6;
    const double c58 = c51 - yB;
    const double c59 = c58 * c28 - c52 * c30;
    const double c60 = c58 * c30 - c52 * c38;
    const double c61 = c58 * c59 + c33 - c52 * c60 - c40;
    const double c62 = -((c19 * c50) / c6 + c52 * c43);
    const double c63 = c54 + c3 * c11;
    const double c64 =
        ((c42 - ((c54 * c50) / c6 + c52 * c62) + c3 * c54 + c3 * c63) * ae) /
        c6;
    const double c65 = c58 * c38 - c52 * c48;
    const double c66 = c58 * c60 + c40 - c52 * c65 - c49;
    const double c67 = c57 + c23 * c61 - c64 - c16 * c66;
    const double c68 = be * c4;
    const double c69 = (ae * zA + be * zB) / c6;
    const double c70 = c69 - zC;
    const double c71 = -((c9 * c68) / c6 + c70 * c11);
    const double c72 = -((c11 * c68) / c6 + c70 * c19);
    const double c73 = c71 + c4 * c9;
    const double c74 =
        c13 - ((c71 * c68) / c6 + c70 * c72) + c4 * c71 + c4 * c73;
    const double c75 = (c74 * ae) / c6;
    const double c76 = c69 - zB;
    const double c77 = c76 * c28 - c70 * c30;
    const double c78 = c76 * c30 - c70 * c38;
    const double c79 = c76 * c77 + c33 - c70 * c78 - c40;
    const double c80 = -((c19 * c68) / c6 + c70 * c43);
    const double c81 = c72 + c4 * c11;
    const double c82 =
        ((c42 - ((c72 * c68) / c6 + c70 * c80) + c4 * c72 + c4 * c81) * ae) /
        c6;
    const double c83 = c76 * c38 - c70 * c48;
    const double c84 = c76 * c78 + c40 - c70 * c83 - c49;
    const double c85 = c75 + c23 * c79 - c82 - c16 * c84;
    const double c86 = -((c21 * c50) / c6 + c52 * c34) + c3 * c21;
    const double c87 = (c55 * ae) / c6;
    const double c88 = (c63 * ae) / c6;
    const double c89 = c87 + c23 * c59 - c88 - c16 * c60;
    const double c90 = c62 + c3 * c19;
    const double c91 = (c90 * ae) / c6;
    const double c92 =
        (c86 * ae) / c6 + c23 * c89 + c59 / c32 -
        ((-((c34 * c50) / c6 + c52 * c45) + c3 * c34) * ae) / c6 -
        c16 * (c88 + c23 * c60 - c91 - c16 * c65) - c60 / c32;
    const double c93 = -((c21 * c68) / c6 + c70 * c34) + c4 * c21;
    const double c94 = (c73 * ae) / c6;
    const double c95 = (c81 * ae) / c6;
    const double c96 = c94 + c23 * c77 - c95 - c16 * c78;
    const double c97 = c77 / c32;
    const double c98 = ((c80 + c4 * c19) * ae) / c6;
    const double c99 = c78 / c32;
    const double c100 =
        (c93 * ae) / c6 + c23 * c96 + c97 -
        ((-((c34 * c68) / c6 + c70 * c45) + c4 * c34) * ae) / c6 -
        c16 * (c95 + c23 * c78 - c98 - c16 * c83) - c99;
    const double c101 = -((c55 * c68) / c6 + c70 * c63) + c4 * c55;
    const double c102 = (c101 * ae) / c6;
    const double c103 = c58 * c77 - c52 * c78;
    const double c104 =
        ((-((c63 * c68) / c6 + c70 * c90) + c4 * c63) * ae) / c6;
    const double c105 = c58 * c78 - c52 * c83;
    const double c106 = c102 + c23 * c103 - c104 - c16 * c105;
    const double c107 = c58 * c79 - c52 * c84;
    const double c108 = c58 * c103 + c97 - c52 * c105 - c99;
    const double gx100200 =
        (c22 * ae) / c6 + c23 * c41 + c31 / c6 -
        ((c42 - ((c20 * c14) / c6 + c16 * c44) + c2 * c20 + c2 * c34) * ae) /
            c6 -
        c16 * (c35 + c23 * c39 + c40 - (c45 * ae) / c6 -
               c16 * (c36 + c23 * c38 - c46 - c16 * c48) - c49) -
        c39 / c6 - c22 - c2 * c41;
    const double gx100020 = c67 - c56 - c2 * c61;
    const double gx100002 = c85 - c74 - c2 * c79;
    const double gx100110 = c92 - c86 - c2 * c89;
    const double gx100101 = c100 - c93 - c2 * c96;
    const double gx100011 = c106 - c101 - c2 * c103;
    const double gx010200 = c92 - c3 * c41;
    const double gx010020 =
        c58 * c61 + c59 / c6 - c52 * c66 - c60 / c6 - c3 * c61;
    const double gx010002 = c107 - c3 * c79;
    const double gx010110 = c67 - c3 * c89;
    const double gx010101 = c106 - c3 * c96;
    const double gx010011 = c108 - c3 * c103;
    const double gx001200 = c100 - c4 * c41;
    const double gx001020 = c108 - c4 * c61;
    const double gx001002 =
        c76 * c79 + c77 / c6 - c70 * c84 - c78 / c6 - c4 * c79;
    const double gx001110 = c106 - c4 * c89;
    const double gx001101 = c85 - c4 * c96;
    const double gx001011 = c107 - c4 * c103;
    gx[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx100110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx100011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gx100200 - 0.5 * gx100020 + gx100002;
    gx[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gx100101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gx100200 - std::sqrt(0.75) * gx100020;
    gx[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx010110;
    gx[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx010011;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        -0.5 * gx010200 - 0.5 * gx010020 + gx010002;
    gx[(Ai + 1) * matrix_size + Bi + 3] += std::sqrt(3.0) * gx010101;
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gx010200 - std::sqrt(0.75) * gx010020;
    gx[(Ai + 2) * matrix_size + Bi + 0] += std::sqrt(3.0) * gx001110;
    gx[(Ai + 2) * matrix_size + Bi + 1] += std::sqrt(3.0) * gx001011;
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        -0.5 * gx001200 - 0.5 * gx001020 + gx001002;
    gx[(Ai + 2) * matrix_size + Bi + 3] += std::sqrt(3.0) * gx001101;
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gx001200 - std::sqrt(0.75) * gx001020;
    const double c109 = c3 * c5;
    const double c110 = ae * c52;
    const double c111 = -(((c1 * c109) / c6 + c10 * c110) * c27) / c6;
    const double c112 = -(((c10 * c109) / c6 + c18 * c110) * c27) / c6;
    const double c113 = c23 * c111 - c16 * c112;
    const double c114 = c111 / c32;
    const double c115 = -(((c18 * c109) / c6 + c37 * c110) * c27) / c6;
    const double c116 = c23 * c112 - c16 * c115;
    const double c117 = c112 / c32;
    const double c118 = c23 * c113 + c114 - c16 * c116 - c117;
    const double c119 = -(((c37 * c109) / c6 + c47 * c110) * c27) / c6;
    const double c120 = c115 / c32;
    const double c121 = c24 + c58 * c111 - c29 - c52 * c112;
    const double c122 = c29 + c58 * c112 - c36 - c52 * c115;
    const double c123 = c87 + c58 * c121 + c114 - c88 - c52 * c122 - c117;
    const double c124 = c36 + c58 * c115 - c46 - c52 * c119;
    const double c125 = c88 + c58 * c122 + c117 - c91 - c52 * c124 - c120;
    const double c126 = c23 * c123 - c16 * c125;
    const double c127 = c76 * c111 - c70 * c112;
    const double c128 = c76 * c112 - c70 * c115;
    const double c129 = c76 * c127 + c114 - c70 * c128 - c117;
    const double c130 = c76 * c115 - c70 * c119;
    const double c131 = c76 * c128 + c117 - c70 * c130 - c120;
    const double c132 = c23 * c129 - c16 * c131;
    const double c133 = c23 * c121 - c16 * c122;
    const double c134 =
        c23 * c133 + c121 / c32 - c16 * (c23 * c122 - c16 * c124) - c122 / c32;
    const double c135 = c23 * c127 - c16 * c128;
    const double c136 = c127 / c32;
    const double c137 = c128 / c32;
    const double c138 =
        c23 * c135 + c136 - c16 * (c23 * c128 - c16 * c130) - c137;
    const double c139 = c94 + c58 * c127 - c95 - c52 * c128;
    const double c140 = c95 + c58 * c128 - c98 - c52 * c130;
    const double c141 = c23 * c139 - c16 * c140;
    const double c142 = c75 + c58 * c129 - c82 - c52 * c131;
    const double c143 = c102 + c58 * c139 + c136 - c104 - c52 * c140 - c137;
    const double gy100200 =
        c23 * c118 + c113 / c6 -
        c16 * (c23 * c116 + c117 - c16 * (c23 * c115 - c16 * c119) - c120) -
        c116 / c6 - c2 * c118;
    const double gy100020 = c126 - c2 * c123;
    const double gy100002 = c132 - c2 * c129;
    const double gy100110 = c134 - c2 * c133;
    const double gy100101 = c138 - c2 * c135;
    const double gy100011 = c141 - c2 * c139;
    const double gy010200 = c134 - c22 - c3 * c118;
    const double gy010020 = c57 + c58 * c123 + c121 / c6 - c64 - c52 * c125 -
                            c122 / c6 - c56 - c3 * c123;
    const double gy010002 = c142 - c74 - c3 * c129;
    const double gy010110 = c126 - c86 - c3 * c133;
    const double gy010101 = c141 - c93 - c3 * c135;
    const double gy010011 = c143 - c101 - c3 * c139;
    const double gy001200 = c138 - c4 * c118;
    const double gy001020 = c143 - c4 * c123;
    const double gy001002 =
        c76 * c129 + c127 / c6 - c70 * c131 - c128 / c6 - c4 * c129;
    const double gy001110 = c141 - c4 * c133;
    const double gy001101 = c132 - c4 * c135;
    const double gy001011 = c142 - c4 * c139;
    gy[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy100110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy100011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gy100200 - 0.5 * gy100020 + gy100002;
    gy[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gy100101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gy100200 - std::sqrt(0.75) * gy100020;
    gy[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy010110;
    gy[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy010011;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        -0.5 * gy010200 - 0.5 * gy010020 + gy010002;
    gy[(Ai + 1) * matrix_size + Bi + 3] += std::sqrt(3.0) * gy010101;
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gy010200 - std::sqrt(0.75) * gy010020;
    gy[(Ai + 2) * matrix_size + Bi + 0] += std::sqrt(3.0) * gy001110;
    gy[(Ai + 2) * matrix_size + Bi + 1] += std::sqrt(3.0) * gy001011;
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        -0.5 * gy001200 - 0.5 * gy001020 + gy001002;
    gy[(Ai + 2) * matrix_size + Bi + 3] += std::sqrt(3.0) * gy001101;
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gy001200 - std::sqrt(0.75) * gy001020;
    const double c144 = c4 * c5;
    const double c145 = ae * c70;
    const double c146 = -(((c1 * c144) / c6 + c10 * c145) * c27) / c6;
    const double c147 = -(((c10 * c144) / c6 + c18 * c145) * c27) / c6;
    const double c148 = c23 * c146 - c16 * c147;
    const double c149 = c146 / c32;
    const double c150 = -(((c18 * c144) / c6 + c37 * c145) * c27) / c6;
    const double c151 = c23 * c147 - c16 * c150;
    const double c152 = c147 / c32;
    const double c153 = c23 * c148 + c149 - c16 * c151 - c152;
    const double c154 = -(((c37 * c144) / c6 + c47 * c145) * c27) / c6;
    const double c155 = c150 / c32;
    const double c156 = c58 * c146 - c52 * c147;
    const double c157 = c58 * c147 - c52 * c150;
    const double c158 = c58 * c156 + c149 - c52 * c157 - c152;
    const double c159 = c58 * c150 - c52 * c154;
    const double c160 = c58 * c157 + c152 - c52 * c159 - c155;
    const double c161 = c23 * c158 - c16 * c160;
    const double c162 = c24 + c76 * c146 - c29 - c70 * c147;
    const double c163 = c29 + c76 * c147 - c36 - c70 * c150;
    const double c164 = c94 + c76 * c162 + c149 - c95 - c70 * c163 - c152;
    const double c165 = c36 + c76 * c150 - c46 - c70 * c154;
    const double c166 = c95 + c76 * c163 + c152 - c98 - c70 * c165 - c155;
    const double c167 = c23 * c164 - c16 * c166;
    const double c168 = c23 * c156 - c16 * c157;
    const double c169 =
        c23 * c168 + c156 / c32 - c16 * (c23 * c157 - c16 * c159) - c157 / c32;
    const double c170 = c23 * c162 - c16 * c163;
    const double c171 = c162 / c32;
    const double c172 = c163 / c32;
    const double c173 =
        c23 * c170 + c171 - c16 * (c23 * c163 - c16 * c165) - c172;
    const double c174 = c58 * c162 - c52 * c163;
    const double c175 = c58 * c163 - c52 * c165;
    const double c176 = c23 * c174 - c16 * c175;
    const double c177 = c58 * c164 - c52 * c166;
    const double c178 = c58 * c174 + c171 - c52 * c175 - c172;
    const double gz100200 =
        c23 * c153 + c148 / c6 -
        c16 * (c23 * c151 + c152 - c16 * (c23 * c150 - c16 * c154) - c155) -
        c151 / c6 - c2 * c153;
    const double gz100020 = c161 - c2 * c158;
    const double gz100002 = c167 - c2 * c164;
    const double gz100110 = c169 - c2 * c168;
    const double gz100101 = c173 - c2 * c170;
    const double gz100011 = c176 - c2 * c174;
    const double gz010200 = c169 - c3 * c153;
    const double gz010020 =
        c58 * c158 + c156 / c6 - c52 * c160 - c157 / c6 - c3 * c158;
    const double gz010002 = c177 - c3 * c164;
    const double gz010110 = c161 - c3 * c168;
    const double gz010101 = c176 - c3 * c170;
    const double gz010011 = c178 - c3 * c174;
    const double gz001200 = c173 - c22 - c4 * c153;
    const double gz001020 = c178 - c56 - c4 * c158;
    const double gz001002 = c75 + c76 * c164 + c162 / c6 - c82 - c70 * c166 -
                            c163 / c6 - c74 - c4 * c164;
    const double gz001110 = c176 - c86 - c4 * c168;
    const double gz001101 = c167 - c93 - c4 * c170;
    const double gz001011 = c177 - c101 - c4 * c174;
    gz[(Ai + 0) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz100110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz100011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        -0.5 * gz100200 - 0.5 * gz100020 + gz100002;
    gz[(Ai + 0) * matrix_size + Bi + 3] += std::sqrt(3.0) * gz100101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gz100200 - std::sqrt(0.75) * gz100020;
    gz[(Ai + 1) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz010110;
    gz[(Ai + 1) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz010011;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        -0.5 * gz010200 - 0.5 * gz010020 + gz010002;
    gz[(Ai + 1) * matrix_size + Bi + 3] += std::sqrt(3.0) * gz010101;
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gz010200 - std::sqrt(0.75) * gz010020;
    gz[(Ai + 2) * matrix_size + Bi + 0] += std::sqrt(3.0) * gz001110;
    gz[(Ai + 2) * matrix_size + Bi + 1] += std::sqrt(3.0) * gz001011;
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        -0.5 * gz001200 - 0.5 * gz001020 + gz001002;
    gz[(Ai + 2) * matrix_size + Bi + 3] += std::sqrt(3.0) * gz001101;
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        std::sqrt(0.75) * gz001200 - std::sqrt(0.75) * gz001020;
}
