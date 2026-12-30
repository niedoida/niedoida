/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_12_2(double ae,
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
    const double c2 = be / c1 - 1.;
    const double c3 = bs[0];
    const double c4 = xA - xB;
    const double c5 = yA - yB;
    const double c6 = zA - zB;
    const double c7 = ae * be;
    const double c8 = std::exp(
        -((std::pow(c4, 2) + std::pow(c5, 2) + std::pow(c6, 2)) * c7) / c1);
    const double c9 = c8 * 2. * Pi;
    const double c10 = (c3 * c9) / c1;
    const double c11 = bs[1];
    const double c12 = (c11 * c9) / c1;
    const double c13 = 2. * c1;
    const double c14 = (c10 - c12) / c13;
    const double c15 = be * c4;
    const double c16 = (ae * xA + be * xB) / c1;
    const double c17 = c16 - xC;
    const double c18 = -((c10 * c15) / c1 + c17 * c12);
    const double c19 = bs[2];
    const double c20 = (c19 * c9) / c1;
    const double c21 = -((c12 * c15) / c1 + c17 * c20);
    const double c22 = c18 + c4 * c10;
    const double c23 =
        c14 - ((c18 * c15) / c1 + c17 * c21) + c4 * c18 + c4 * c22;
    const double c24 = c16 - xB;
    const double c25 = c2 * c10;
    const double c26 = be * c17;
    const double c27 = c4 * c7;
    const double c28 = c8 * 4. * Pi;
    const double c29 = -((c11 * c26 - (c3 * c27) / c1) * c28) / c1;
    const double c30 = (c12 * be) / c1;
    const double c31 = -((c19 * c26 - (c11 * c27) / c1) * c28) / c1;
    const double c32 = c25 + c24 * c29 - c30 - c17 * c31;
    const double c33 = 2. * c1;
    const double c34 = c29 / c33;
    const double c35 = c21 + c4 * c12;
    const double c36 = c2 * c12;
    const double c37 = (c20 * be) / c1;
    const double c38 = bs[3];
    const double c39 = -((c38 * c26 - (c19 * c27) / c1) * c28) / c1;
    const double c40 = c36 + c24 * c31 - c37 - c17 * c39;
    const double c41 = c31 / c33;
    const double c42 =
        c2 * c22 + c24 * c32 + c34 - (c35 * be) / c1 - c17 * c40 - c41;
    const double c43 = (c12 - c20) / c13;
    const double c44 = (c38 * c9) / c1;
    const double c45 = -((c20 * c15) / c1 + c17 * c44);
    const double c46 = c45 + c4 * c20;
    const double c47 = c2 * c20;
    const double c48 = (c44 * be) / c1;
    const double c49 = bs[4];
    const double c50 = -((c49 * c26 - (c38 * c27) / c1) * c28) / c1;
    const double c51 = c39 / c33;
    const double c52 = be * c5;
    const double c53 = (ae * yA + be * yB) / c1;
    const double c54 = c53 - yC;
    const double c55 = -((c10 * c52) / c1 + c54 * c12);
    const double c56 = -((c12 * c52) / c1 + c54 * c20);
    const double c57 = c55 + c5 * c10;
    const double c58 =
        c14 - ((c55 * c52) / c1 + c54 * c56) + c5 * c55 + c5 * c57;
    const double c59 = c2 * c58;
    const double c60 = c53 - yB;
    const double c61 = c60 * c29 - c54 * c31;
    const double c62 = c60 * c31 - c54 * c39;
    const double c63 = c60 * c61 + c34 - c54 * c62 - c41;
    const double c64 = -((c20 * c52) / c1 + c54 * c44);
    const double c65 = c56 + c5 * c12;
    const double c66 =
        ((c43 - ((c56 * c52) / c1 + c54 * c64) + c5 * c56 + c5 * c65) * be) /
        c1;
    const double c67 = c60 * c39 - c54 * c50;
    const double c68 = c60 * c62 + c41 - c54 * c67 - c51;
    const double c69 = c59 + c24 * c63 - c66 - c17 * c68;
    const double c70 = be * c6;
    const double c71 = (ae * zA + be * zB) / c1;
    const double c72 = c71 - zC;
    const double c73 = -((c10 * c70) / c1 + c72 * c12);
    const double c74 = -((c12 * c70) / c1 + c72 * c20);
    const double c75 = c73 + c6 * c10;
    const double c76 =
        c14 - ((c73 * c70) / c1 + c72 * c74) + c6 * c73 + c6 * c75;
    const double c77 = c2 * c76;
    const double c78 = c71 - zB;
    const double c79 = c78 * c29 - c72 * c31;
    const double c80 = c78 * c31 - c72 * c39;
    const double c81 = c78 * c79 + c34 - c72 * c80 - c41;
    const double c82 = -((c20 * c70) / c1 + c72 * c44);
    const double c83 = c74 + c6 * c12;
    const double c84 =
        ((c43 - ((c74 * c70) / c1 + c72 * c82) + c6 * c74 + c6 * c83) * be) /
        c1;
    const double c85 = c78 * c39 - c72 * c50;
    const double c86 = c78 * c80 + c41 - c72 * c85 - c51;
    const double c87 = c77 + c24 * c81 - c84 - c17 * c86;
    const double c88 = -((c22 * c52) / c1 + c54 * c35) + c5 * c22;
    const double c89 = c2 * c57;
    const double c90 = (c65 * be) / c1;
    const double c91 = c89 + c24 * c61 - c90 - c17 * c62;
    const double c92 = c2 * c65;
    const double c93 = c64 + c5 * c20;
    const double c94 = (c93 * be) / c1;
    const double c95 =
        c2 * c88 + c24 * c91 + c61 / c33 -
        ((-((c35 * c52) / c1 + c54 * c46) + c5 * c35) * be) / c1 -
        c17 * (c92 + c24 * c62 - c94 - c17 * c67) - c62 / c33;
    const double c96 = -((c22 * c70) / c1 + c72 * c35) + c6 * c22;
    const double c97 = c2 * c75;
    const double c98 = (c83 * be) / c1;
    const double c99 = c97 + c24 * c79 - c98 - c17 * c80;
    const double c100 = c79 / c33;
    const double c101 = c2 * c83;
    const double c102 = ((c82 + c6 * c20) * be) / c1;
    const double c103 = c80 / c33;
    const double c104 =
        c2 * c96 + c24 * c99 + c100 -
        ((-((c35 * c70) / c1 + c72 * c46) + c6 * c35) * be) / c1 -
        c17 * (c101 + c24 * c80 - c102 - c17 * c85) - c103;
    const double c105 = -((c57 * c70) / c1 + c72 * c65) + c6 * c57;
    const double c106 = c2 * c105;
    const double c107 = c60 * c79 - c54 * c80;
    const double c108 =
        ((-((c65 * c70) / c1 + c72 * c93) + c6 * c65) * be) / c1;
    const double c109 = c60 * c80 - c54 * c85;
    const double c110 = c106 + c24 * c107 - c108 - c17 * c109;
    const double c111 = c60 * c81 - c54 * c86;
    const double c112 = c60 * c107 + c100 - c54 * c109 - c103;
    const double gx100200 =
        c2 * c23 + c24 * c42 + c32 / c1 -
        ((c43 - ((c21 * c15) / c1 + c17 * c45) + c4 * c21 + c4 * c35) * be) /
            c1 -
        c17 * (c2 * c35 + c24 * c40 + c41 - (c46 * be) / c1 -
               c17 * (c47 + c24 * c39 - c48 - c17 * c50) - c51) -
        c40 / c1 + c23 - c4 * c42;
    const double gx100020 = c69 + c58 - c4 * c63;
    const double gx100002 = c87 + c76 - c4 * c81;
    const double gx100110 = c95 + c88 - c4 * c91;
    const double gx100101 = c104 + c96 - c4 * c99;
    const double gx100011 = c110 + c105 - c4 * c107;
    const double gx010200 = c95 - c5 * c42;
    const double gx010020 =
        c60 * c63 + c61 / c1 - c54 * c68 - c62 / c1 - c5 * c63;
    const double gx010002 = c111 - c5 * c81;
    const double gx010110 = c69 - c5 * c91;
    const double gx010101 = c110 - c5 * c99;
    const double gx010011 = c112 - c5 * c107;
    const double gx001200 = c104 - c6 * c42;
    const double gx001020 = c112 - c6 * c63;
    const double gx001002 =
        c78 * c81 + c79 / c1 - c72 * c86 - c80 / c1 - c6 * c81;
    const double gx001110 = c110 - c6 * c91;
    const double gx001101 = c87 - c6 * c99;
    const double gx001011 = c111 - c6 * c107;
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
    const double c113 = be * c54;
    const double c114 = c5 * c7;
    const double c115 = -((c11 * c113 - (c3 * c114) / c1) * c28) / c1;
    const double c116 = -((c19 * c113 - (c11 * c114) / c1) * c28) / c1;
    const double c117 = c24 * c115 - c17 * c116;
    const double c118 = c115 / c33;
    const double c119 = -((c38 * c113 - (c19 * c114) / c1) * c28) / c1;
    const double c120 = c24 * c116 - c17 * c119;
    const double c121 = c116 / c33;
    const double c122 = c24 * c117 + c118 - c17 * c120 - c121;
    const double c123 = -((c49 * c113 - (c38 * c114) / c1) * c28) / c1;
    const double c124 = c119 / c33;
    const double c125 = c25 + c60 * c115 - c30 - c54 * c116;
    const double c126 = c36 + c60 * c116 - c37 - c54 * c119;
    const double c127 = c89 + c60 * c125 + c118 - c90 - c54 * c126 - c121;
    const double c128 = c47 + c60 * c119 - c48 - c54 * c123;
    const double c129 = c92 + c60 * c126 + c121 - c94 - c54 * c128 - c124;
    const double c130 = c24 * c127 - c17 * c129;
    const double c131 = c78 * c115 - c72 * c116;
    const double c132 = c78 * c116 - c72 * c119;
    const double c133 = c78 * c131 + c118 - c72 * c132 - c121;
    const double c134 = c78 * c119 - c72 * c123;
    const double c135 = c78 * c132 + c121 - c72 * c134 - c124;
    const double c136 = c24 * c133 - c17 * c135;
    const double c137 = c24 * c125 - c17 * c126;
    const double c138 =
        c24 * c137 + c125 / c33 - c17 * (c24 * c126 - c17 * c128) - c126 / c33;
    const double c139 = c24 * c131 - c17 * c132;
    const double c140 = c131 / c33;
    const double c141 = c132 / c33;
    const double c142 =
        c24 * c139 + c140 - c17 * (c24 * c132 - c17 * c134) - c141;
    const double c143 = c97 + c60 * c131 - c98 - c54 * c132;
    const double c144 = c101 + c60 * c132 - c102 - c54 * c134;
    const double c145 = c24 * c143 - c17 * c144;
    const double c146 = c77 + c60 * c133 - c84 - c54 * c135;
    const double c147 = c106 + c60 * c143 + c140 - c108 - c54 * c144 - c141;
    const double gy100200 =
        c24 * c122 + c117 / c1 -
        c17 * (c24 * c120 + c121 - c17 * (c24 * c119 - c17 * c123) - c124) -
        c120 / c1 - c4 * c122;
    const double gy100020 = c130 - c4 * c127;
    const double gy100002 = c136 - c4 * c133;
    const double gy100110 = c138 - c4 * c137;
    const double gy100101 = c142 - c4 * c139;
    const double gy100011 = c145 - c4 * c143;
    const double gy010200 = c138 + c23 - c5 * c122;
    const double gy010020 = c59 + c60 * c127 + c125 / c1 - c66 - c54 * c129 -
                            c126 / c1 + c58 - c5 * c127;
    const double gy010002 = c146 + c76 - c5 * c133;
    const double gy010110 = c130 + c88 - c5 * c137;
    const double gy010101 = c145 + c96 - c5 * c139;
    const double gy010011 = c147 + c105 - c5 * c143;
    const double gy001200 = c142 - c6 * c122;
    const double gy001020 = c147 - c6 * c127;
    const double gy001002 =
        c78 * c133 + c131 / c1 - c72 * c135 - c132 / c1 - c6 * c133;
    const double gy001110 = c145 - c6 * c137;
    const double gy001101 = c136 - c6 * c139;
    const double gy001011 = c146 - c6 * c143;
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
    const double c148 = be * c72;
    const double c149 = c6 * c7;
    const double c150 = -((c11 * c148 - (c3 * c149) / c1) * c28) / c1;
    const double c151 = -((c19 * c148 - (c11 * c149) / c1) * c28) / c1;
    const double c152 = c24 * c150 - c17 * c151;
    const double c153 = c150 / c33;
    const double c154 = -((c38 * c148 - (c19 * c149) / c1) * c28) / c1;
    const double c155 = c24 * c151 - c17 * c154;
    const double c156 = c151 / c33;
    const double c157 = c24 * c152 + c153 - c17 * c155 - c156;
    const double c158 = -((c49 * c148 - (c38 * c149) / c1) * c28) / c1;
    const double c159 = c154 / c33;
    const double c160 = c60 * c150 - c54 * c151;
    const double c161 = c60 * c151 - c54 * c154;
    const double c162 = c60 * c160 + c153 - c54 * c161 - c156;
    const double c163 = c60 * c154 - c54 * c158;
    const double c164 = c60 * c161 + c156 - c54 * c163 - c159;
    const double c165 = c24 * c162 - c17 * c164;
    const double c166 = c25 + c78 * c150 - c30 - c72 * c151;
    const double c167 = c36 + c78 * c151 - c37 - c72 * c154;
    const double c168 = c97 + c78 * c166 + c153 - c98 - c72 * c167 - c156;
    const double c169 = c47 + c78 * c154 - c48 - c72 * c158;
    const double c170 = c101 + c78 * c167 + c156 - c102 - c72 * c169 - c159;
    const double c171 = c24 * c168 - c17 * c170;
    const double c172 = c24 * c160 - c17 * c161;
    const double c173 =
        c24 * c172 + c160 / c33 - c17 * (c24 * c161 - c17 * c163) - c161 / c33;
    const double c174 = c24 * c166 - c17 * c167;
    const double c175 = c166 / c33;
    const double c176 = c167 / c33;
    const double c177 =
        c24 * c174 + c175 - c17 * (c24 * c167 - c17 * c169) - c176;
    const double c178 = c60 * c166 - c54 * c167;
    const double c179 = c60 * c167 - c54 * c169;
    const double c180 = c24 * c178 - c17 * c179;
    const double c181 = c60 * c168 - c54 * c170;
    const double c182 = c60 * c178 + c175 - c54 * c179 - c176;
    const double gz100200 =
        c24 * c157 + c152 / c1 -
        c17 * (c24 * c155 + c156 - c17 * (c24 * c154 - c17 * c158) - c159) -
        c155 / c1 - c4 * c157;
    const double gz100020 = c165 - c4 * c162;
    const double gz100002 = c171 - c4 * c168;
    const double gz100110 = c173 - c4 * c172;
    const double gz100101 = c177 - c4 * c174;
    const double gz100011 = c180 - c4 * c178;
    const double gz010200 = c173 - c5 * c157;
    const double gz010020 =
        c60 * c162 + c160 / c1 - c54 * c164 - c161 / c1 - c5 * c162;
    const double gz010002 = c181 - c5 * c168;
    const double gz010110 = c165 - c5 * c172;
    const double gz010101 = c180 - c5 * c174;
    const double gz010011 = c182 - c5 * c178;
    const double gz001200 = c177 + c23 - c6 * c157;
    const double gz001020 = c182 + c58 - c6 * c162;
    const double gz001002 = c77 + c78 * c168 + c166 / c1 - c84 - c72 * c170 -
                            c167 / c1 + c76 - c6 * c168;
    const double gz001110 = c180 + c88 - c6 * c172;
    const double gz001101 = c171 + c96 - c6 * c174;
    const double gz001011 = c181 + c105 - c6 * c178;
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
