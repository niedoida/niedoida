/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_12_3(double ae,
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
    const double c40 = c37 * c16 - c38 * c25;
    const double c41 = c37 * c39 + c19 - c38 * c40 - c27;
    const double c42 = be * c6;
    const double c43 = -((c14 * c42) / c1 + c38 * c21);
    const double c44 = -((c21 * c42) / c1 + c38 * c30);
    const double c45 = c43 + c6 * c14;
    const double c46 =
        c29 - ((c43 * c42) / c1 + c38 * c44) + c6 * c43 + c6 * c45;
    const double c47 = c37 * c25 - c38 * c34;
    const double c48 = c37 * c40 + c27 - c38 * c47 - c35;
    const double c49 = c3 * c41 + c46 - c10 * c48;
    const double c50 = (ae * zA + be * zB) / c1;
    const double c51 = c50 - zB;
    const double c52 = c50 - zC;
    const double c53 = c51 * c12 - c52 * c16;
    const double c54 = c51 * c16 - c52 * c25;
    const double c55 = c51 * c53 + c19 - c52 * c54 - c27;
    const double c56 = be * c7;
    const double c57 = -((c14 * c56) / c1 + c52 * c21);
    const double c58 = -((c21 * c56) / c1 + c52 * c30);
    const double c59 = c57 + c7 * c14;
    const double c60 =
        c29 - ((c57 * c56) / c1 + c52 * c58) + c7 * c57 + c7 * c59;
    const double c61 = c51 * c25 - c52 * c34;
    const double c62 = c51 * c54 + c27 - c52 * c61 - c35;
    const double c63 = c3 * c55 + c60 - c10 * c62;
    const double c64 = c3 * c39 + c45 - c10 * c40;
    const double c65 = c44 + c6 * c21;
    const double c66 = c3 * c64 + c39 / c18 + -((c23 * c42) / c1 + c38 * c32) +
                       c6 * c23 - c10 * (c3 * c40 + c65 - c10 * c47) -
                       c40 / c18;
    const double c67 = c3 * c53 + c59 - c10 * c54;
    const double c68 = c53 / c18;
    const double c69 = c58 + c7 * c21;
    const double c70 = c54 / c18;
    const double c71 = c3 * c67 + c68 + -((c23 * c56) / c1 + c52 * c32) +
                       c7 * c23 - c10 * (c3 * c54 + c69 - c10 * c61) - c70;
    const double c72 = c37 * c53 - c38 * c54;
    const double c73 = -((c45 * c56) / c1 + c52 * c65) + c7 * c45;
    const double c74 = c37 * c54 - c38 * c61;
    const double c75 = c3 * c72 + c73 - c10 * c74;
    const double c76 = c37 * c55 - c38 * c62;
    const double c77 = c37 * c72 + c68 - c38 * c74 - c70;
    const double gx100200 =
        c3 * c28 + c17 / c1 + c29 - ((c22 * c20) / c1 + c10 * c31) + c5 * c22 +
        c5 * c23 -
        c10 *
            (c3 * c26 + c27 + c32 - c10 * (c3 * c25 + c30 - c10 * c34) - c35) -
        c26 / c1 - c5 * c28;
    const double gx100020 = c49 - c5 * c41;
    const double gx100002 = c63 - c5 * c55;
    const double gx100110 = c66 - c5 * c64;
    const double gx100101 = c71 - c5 * c67;
    const double gx100011 = c75 - c5 * c72;
    const double gx010200 = c66 - c6 * c28;
    const double gx010020 =
        c37 * c41 + c39 / c1 - c38 * c48 - c40 / c1 - c6 * c41;
    const double gx010002 = c76 - c6 * c55;
    const double gx010110 = c49 - c6 * c64;
    const double gx010101 = c75 - c6 * c67;
    const double gx010011 = c77 - c6 * c72;
    const double gx001200 = c71 - c7 * c28;
    const double gx001020 = c77 - c7 * c41;
    const double gx001002 =
        c51 * c55 + c53 / c1 - c52 * c62 - c54 / c1 - c7 * c55;
    const double gx001110 = c75 - c7 * c64;
    const double gx001101 = c63 - c7 * c67;
    const double gx001011 = c76 - c7 * c72;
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
    const double c78 = 4. * c9 * c38;
    const double c79 = c4 * c78;
    const double c80 = c15 * c78;
    const double c81 = c3 * c79 - c10 * c80;
    const double c82 = c79 / c18;
    const double c83 = c24 * c78;
    const double c84 = c3 * c80 - c10 * c83;
    const double c85 = c80 / c18;
    const double c86 = c3 * c81 + c82 - c10 * c84 - c85;
    const double c87 = c33 * c78;
    const double c88 = c83 / c18;
    const double c89 = c37 * c79 + c14 - c38 * c80;
    const double c90 = c37 * c80 + c21 - c38 * c83;
    const double c91 = c37 * c89 + c82 + c45 - c38 * c90 - c85;
    const double c92 = c37 * c83 + c30 - c38 * c87;
    const double c93 = c37 * c90 + c85 + c65 - c38 * c92 - c88;
    const double c94 = c3 * c91 - c10 * c93;
    const double c95 = c51 * c79 - c52 * c80;
    const double c96 = c51 * c80 - c52 * c83;
    const double c97 = c51 * c95 + c82 - c52 * c96 - c85;
    const double c98 = c51 * c83 - c52 * c87;
    const double c99 = c51 * c96 + c85 - c52 * c98 - c88;
    const double c100 = c3 * c97 - c10 * c99;
    const double c101 = c3 * c89 - c10 * c90;
    const double c102 =
        c3 * c101 + c89 / c18 - c10 * (c3 * c90 - c10 * c92) - c90 / c18;
    const double c103 = c3 * c95 - c10 * c96;
    const double c104 = c95 / c18;
    const double c105 = c96 / c18;
    const double c106 = c3 * c103 + c104 - c10 * (c3 * c96 - c10 * c98) - c105;
    const double c107 = c37 * c95 + c59 - c38 * c96;
    const double c108 = c37 * c96 + c69 - c38 * c98;
    const double c109 = c3 * c107 - c10 * c108;
    const double c110 = c37 * c97 + c60 - c38 * c99;
    const double c111 = c37 * c107 + c104 + c73 - c38 * c108 - c105;
    const double gy100200 =
        c3 * c86 + c81 / c1 -
        c10 * (c3 * c84 + c85 - c10 * (c3 * c83 - c10 * c87) - c88) - c84 / c1 -
        c5 * c86;
    const double gy100020 = c94 - c5 * c91;
    const double gy100002 = c100 - c5 * c97;
    const double gy100110 = c102 - c5 * c101;
    const double gy100101 = c106 - c5 * c103;
    const double gy100011 = c109 - c5 * c107;
    const double gy010200 = c102 - c6 * c86;
    const double gy010020 =
        c37 * c91 + c89 / c1 + c46 - c38 * c93 - c90 / c1 - c6 * c91;
    const double gy010002 = c110 - c6 * c97;
    const double gy010110 = c94 - c6 * c101;
    const double gy010101 = c109 - c6 * c103;
    const double gy010011 = c111 - c6 * c107;
    const double gy001200 = c106 - c7 * c86;
    const double gy001020 = c111 - c7 * c91;
    const double gy001002 =
        c51 * c97 + c95 / c1 - c52 * c99 - c96 / c1 - c7 * c97;
    const double gy001110 = c109 - c7 * c101;
    const double gy001101 = c100 - c7 * c103;
    const double gy001011 = c110 - c7 * c107;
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
    const double c112 = 4. * c9 * c52;
    const double c113 = c4 * c112;
    const double c114 = c15 * c112;
    const double c115 = c3 * c113 - c10 * c114;
    const double c116 = c113 / c18;
    const double c117 = c24 * c112;
    const double c118 = c3 * c114 - c10 * c117;
    const double c119 = c114 / c18;
    const double c120 = c3 * c115 + c116 - c10 * c118 - c119;
    const double c121 = c33 * c112;
    const double c122 = c117 / c18;
    const double c123 = c37 * c113 - c38 * c114;
    const double c124 = c37 * c114 - c38 * c117;
    const double c125 = c37 * c123 + c116 - c38 * c124 - c119;
    const double c126 = c37 * c117 - c38 * c121;
    const double c127 = c37 * c124 + c119 - c38 * c126 - c122;
    const double c128 = c3 * c125 - c10 * c127;
    const double c129 = c51 * c113 + c14 - c52 * c114;
    const double c130 = c51 * c114 + c21 - c52 * c117;
    const double c131 = c51 * c129 + c116 + c59 - c52 * c130 - c119;
    const double c132 = c51 * c117 + c30 - c52 * c121;
    const double c133 = c51 * c130 + c119 + c69 - c52 * c132 - c122;
    const double c134 = c3 * c131 - c10 * c133;
    const double c135 = c3 * c123 - c10 * c124;
    const double c136 =
        c3 * c135 + c123 / c18 - c10 * (c3 * c124 - c10 * c126) - c124 / c18;
    const double c137 = c3 * c129 - c10 * c130;
    const double c138 = c129 / c18;
    const double c139 = c130 / c18;
    const double c140 =
        c3 * c137 + c138 - c10 * (c3 * c130 - c10 * c132) - c139;
    const double c141 = c37 * c129 - c38 * c130;
    const double c142 = c37 * c130 - c38 * c132;
    const double c143 = c3 * c141 - c10 * c142;
    const double c144 = c37 * c131 - c38 * c133;
    const double c145 = c37 * c141 + c138 - c38 * c142 - c139;
    const double gz100200 =
        c3 * c120 + c115 / c1 -
        c10 * (c3 * c118 + c119 - c10 * (c3 * c117 - c10 * c121) - c122) -
        c118 / c1 - c5 * c120;
    const double gz100020 = c128 - c5 * c125;
    const double gz100002 = c134 - c5 * c131;
    const double gz100110 = c136 - c5 * c135;
    const double gz100101 = c140 - c5 * c137;
    const double gz100011 = c143 - c5 * c141;
    const double gz010200 = c136 - c6 * c120;
    const double gz010020 =
        c37 * c125 + c123 / c1 - c38 * c127 - c124 / c1 - c6 * c125;
    const double gz010002 = c144 - c6 * c131;
    const double gz010110 = c128 - c6 * c135;
    const double gz010101 = c143 - c6 * c137;
    const double gz010011 = c145 - c6 * c141;
    const double gz001200 = c140 - c7 * c120;
    const double gz001020 = c145 - c7 * c125;
    const double gz001002 =
        c51 * c131 + c129 / c1 + c60 - c52 * c133 - c130 / c1 - c7 * c131;
    const double gz001110 = c143 - c7 * c135;
    const double gz001101 = c134 - c7 * c137;
    const double gz001011 = c144 - c7 * c141;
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
