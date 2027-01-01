/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void vne_gradient_21_2(double ae,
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
    const double c22 = c14 - ((c18 * c15) / c1 + c17 * c21) + c4 * c18;
    const double c23 = c18 + c4 * c10;
    const double c24 = c22 + c4 * c23;
    const double c25 = c16 - xB;
    const double c26 = c2 * c10;
    const double c27 = be * c17;
    const double c28 = c4 * c7;
    const double c29 = c8 * 4. * Pi;
    const double c30 = -((c11 * c27 - (c3 * c28) / c1) * c29) / c1;
    const double c31 = (c12 * be) / c1;
    const double c32 = -((c19 * c27 - (c11 * c28) / c1) * c29) / c1;
    const double c33 = c26 + c25 * c30 - c31 - c17 * c32;
    const double c34 = 2. * c1;
    const double c35 = c30 / c34;
    const double c36 = c21 + c4 * c12;
    const double c37 = c2 * c12;
    const double c38 = (c20 * be) / c1;
    const double c39 = bs[3];
    const double c40 = -((c39 * c27 - (c19 * c28) / c1) * c29) / c1;
    const double c41 = c37 + c25 * c32 - c38 - c17 * c40;
    const double c42 = c32 / c34;
    const double c43 =
        c2 * c23 + c25 * c33 + c35 - (c36 * be) / c1 - c17 * c41 - c42;
    const double c44 = (c12 - c20) / c13;
    const double c45 = (c39 * c9) / c1;
    const double c46 = -((c20 * c15) / c1 + c17 * c45);
    const double c47 = c46 + c4 * c20;
    const double c48 = c2 * c20;
    const double c49 = (c45 * be) / c1;
    const double c50 = bs[4];
    const double c51 = -((c50 * c27 - (c39 * c28) / c1) * c29) / c1;
    const double c52 = c40 / c34;
    const double c53 = be * c5;
    const double c54 = (ae * yA + be * yB) / c1;
    const double c55 = c54 - yC;
    const double c56 = -((c23 * c53) / c1 + c55 * c36);
    const double c57 = c56 + c5 * c23;
    const double c58 = -((c10 * c53) / c1 + c55 * c12);
    const double c59 = c58 + c5 * c10;
    const double c60 = c2 * c59;
    const double c61 = c54 - yB;
    const double c62 = c61 * c30 - c55 * c32;
    const double c63 = -((c12 * c53) / c1 + c55 * c20);
    const double c64 = c63 + c5 * c12;
    const double c65 = (c64 * be) / c1;
    const double c66 = c61 * c32 - c55 * c40;
    const double c67 = c60 + c25 * c62 - c65 - c17 * c66;
    const double c68 = c2 * c64;
    const double c69 = -((c20 * c53) / c1 + c55 * c45);
    const double c70 = c69 + c5 * c20;
    const double c71 = (c70 * be) / c1;
    const double c72 = c61 * c40 - c55 * c51;
    const double c73 =
        c2 * c57 + c25 * c67 + c62 / c34 -
        ((-((c36 * c53) / c1 + c55 * c47) + c5 * c36) * be) / c1 -
        c17 * (c68 + c25 * c66 - c71 - c17 * c72) - c66 / c34;
    const double c74 = be * c6;
    const double c75 = (ae * zA + be * zB) / c1;
    const double c76 = c75 - zC;
    const double c77 = -((c23 * c74) / c1 + c76 * c36);
    const double c78 = c77 + c6 * c23;
    const double c79 = -((c10 * c74) / c1 + c76 * c12);
    const double c80 = c79 + c6 * c10;
    const double c81 = c2 * c80;
    const double c82 = c75 - zB;
    const double c83 = c82 * c30 - c76 * c32;
    const double c84 = -((c12 * c74) / c1 + c76 * c20);
    const double c85 = c84 + c6 * c12;
    const double c86 = (c85 * be) / c1;
    const double c87 = c82 * c32 - c76 * c40;
    const double c88 = c81 + c25 * c83 - c86 - c17 * c87;
    const double c89 = c83 / c34;
    const double c90 = c2 * c85;
    const double c91 = -((c20 * c74) / c1 + c76 * c45);
    const double c92 = ((c91 + c6 * c20) * be) / c1;
    const double c93 = c82 * c40 - c76 * c51;
    const double c94 = c87 / c34;
    const double c95 =
        c2 * c78 + c25 * c88 + c89 -
        ((-((c36 * c74) / c1 + c76 * c47) + c6 * c36) * be) / c1 -
        c17 * (c90 + c25 * c87 - c92 - c17 * c93) - c94;
    const double c96 = c14 - ((c58 * c53) / c1 + c55 * c63) + c5 * c58;
    const double c97 = c96 + c5 * c59;
    const double c98 = c2 * c97;
    const double c99 = c61 * c62 + c35 - c55 * c66 - c42;
    const double c100 =
        ((c44 - ((c63 * c53) / c1 + c55 * c69) + c5 * c63 + c5 * c64) * be) /
        c1;
    const double c101 = c61 * c66 + c42 - c55 * c72 - c52;
    const double c102 = c98 + c25 * c99 - c100 - c17 * c101 - c5 * c67;
    const double c103 = c67 - c5 * c33;
    const double c104 = c99 - c5 * c62;
    const double c105 = c61 * c83 - c55 * c87;
    const double c106 = c61 * c87 - c55 * c93;
    const double c107 = c61 * c105 + c89 - c55 * c106 - c94;
    const double c108 = c105 - c5 * c83;
    const double c109 = c14 - ((c79 * c74) / c1 + c76 * c84) + c6 * c79;
    const double c110 = c109 + c6 * c80;
    const double c111 = c2 * c110;
    const double c112 = c82 * c83 + c35 - c76 * c87 - c42;
    const double c113 =
        ((c44 - ((c84 * c74) / c1 + c76 * c91) + c6 * c84 + c6 * c85) * be) /
        c1;
    const double c114 = c82 * c87 + c42 - c76 * c93 - c52;
    const double c115 = c111 + c25 * c112 - c113 - c17 * c114 - c6 * c88;
    const double c116 = c88 - c6 * c33;
    const double c117 = c61 * c112 - c55 * c114 - c6 * c105;
    const double c118 = c105 - c6 * c62;
    const double c119 = c112 - c6 * c83;
    const double c120 = -((c59 * c74) / c1 + c76 * c64);
    const double c121 = c120 + c6 * c59;
    const double c122 = c2 * c121;
    const double c123 =
        ((-((c64 * c74) / c1 + c76 * c70) + c6 * c64) * be) / c1;
    const double c124 = c122 + c25 * c105 - c123 - c17 * c106;
    const double c125 = -((c58 * c74) / c1 + c76 * c63) + c6 * c58;
    const double c126 = c124 - c6 * c67;
    const double gx200100 =
        c2 * c24 + c25 * c43 + c33 / c1 -
        ((c44 - ((c21 * c15) / c1 + c17 * c46) + c4 * c21 + c4 * c36) * be) /
            c1 -
        c17 * (c2 * c36 + c25 * c41 + c42 - (c47 * be) / c1 -
               c17 * (c48 + c25 * c40 - c49 - c17 * c51) - c52) -
        c41 / c1 + c24 - c4 * c43 + c22 - c4 * (c43 + c23 - c4 * c33);
    const double gx200010 = c73 + c57 - c4 * c67 +
                            -((c18 * c53) / c1 + c55 * c21) + c5 * c18 -
                            c4 * (c67 + c59 - c4 * c62);
    const double gx200001 = c95 + c78 - c4 * c88 +
                            -((c18 * c74) / c1 + c76 * c21) + c6 * c18 -
                            c4 * (c88 + c80 - c4 * c83);
    const double gx020100 = c102 - c5 * c103;
    const double gx020010 =
        c61 * c99 + c62 / c1 - c55 * c101 - c66 / c1 - c5 * c99 - c5 * c104;
    const double gx020001 = c107 - c5 * c105 - c5 * c108;
    const double gx002100 = c115 - c6 * c116;
    const double gx002010 = c117 - c6 * c118;
    const double gx002001 =
        c82 * c112 + c83 / c1 - c76 * c114 - c87 / c1 - c6 * c112 - c6 * c119;
    const double gx110100 = c73 - c5 * c43 + c56 - c4 * c103;
    const double gx110010 = c102 + c96 - c4 * c104;
    const double gx110001 = c124 - c5 * c88 + c125 - c4 * c108;
    const double gx101100 = c95 - c6 * c43 + c77 - c4 * c116;
    const double gx101010 = c126 + c120 - c4 * c118;
    const double gx101001 = c115 + c109 - c4 * c119;
    const double gx011100 = c126 - c5 * c116;
    const double gx011010 = c107 - c6 * c99 - c5 * c118;
    const double gx011001 = c117 - c5 * c119;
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
    const double c127 = be * c55;
    const double c128 = c5 * c7;
    const double c129 = -((c11 * c127 - (c3 * c128) / c1) * c29) / c1;
    const double c130 = -((c19 * c127 - (c11 * c128) / c1) * c29) / c1;
    const double c131 = c25 * c129 - c17 * c130;
    const double c132 = c129 / c34;
    const double c133 = -((c39 * c127 - (c19 * c128) / c1) * c29) / c1;
    const double c134 = c25 * c130 - c17 * c133;
    const double c135 = c130 / c34;
    const double c136 = c25 * c131 + c132 - c17 * c134 - c135;
    const double c137 = -((c50 * c127 - (c39 * c128) / c1) * c29) / c1;
    const double c138 = c133 / c34;
    const double c139 = c26 + c61 * c129 - c31 - c55 * c130;
    const double c140 = c37 + c61 * c130 - c38 - c55 * c133;
    const double c141 = c25 * c139 - c17 * c140;
    const double c142 = c48 + c61 * c133 - c49 - c55 * c137;
    const double c143 =
        c25 * c141 + c139 / c34 - c17 * (c25 * c140 - c17 * c142) - c140 / c34;
    const double c144 = c82 * c129 - c76 * c130;
    const double c145 = c82 * c130 - c76 * c133;
    const double c146 = c25 * c144 - c17 * c145;
    const double c147 = c144 / c34;
    const double c148 = c82 * c133 - c76 * c137;
    const double c149 = c145 / c34;
    const double c150 =
        c25 * c146 + c147 - c17 * (c25 * c145 - c17 * c148) - c149;
    const double c151 = c60 + c61 * c139 + c132 - c65 - c55 * c140 - c135;
    const double c152 = c68 + c61 * c140 + c135 - c71 - c55 * c142 - c138;
    const double c153 = c25 * c151 - c17 * c152 + c57 - c5 * c141;
    const double c154 = c141 + c23 - c5 * c131;
    const double c155 = c151 + c59 - c5 * c139;
    const double c156 = c81 + c61 * c144 - c86 - c55 * c145;
    const double c157 = c90 + c61 * c145 - c92 - c55 * c148;
    const double c158 = c122 + c61 * c156 + c147 - c123 - c55 * c157 - c149;
    const double c159 = c156 + c80 - c5 * c144;
    const double c160 = c82 * c144 + c132 - c76 * c145 - c135;
    const double c161 = c82 * c145 + c135 - c76 * c148 - c138;
    const double c162 = c25 * c160 - c17 * c161 - c6 * c146;
    const double c163 = c146 - c6 * c131;
    const double c164 = c111 + c61 * c160 - c113 - c55 * c161 - c6 * c156;
    const double c165 = c156 - c6 * c139;
    const double c166 = c160 - c6 * c144;
    const double c167 = c25 * c156 - c17 * c157;
    const double c168 = c167 - c6 * c141;
    const double gy200100 =
        c25 * c136 + c131 / c1 -
        c17 * (c25 * c134 + c135 - c17 * (c25 * c133 - c17 * c137) - c138) -
        c134 / c1 - c4 * c136 - c4 * (c136 - c4 * c131);
    const double gy200010 = c143 - c4 * c141 - c4 * (c141 - c4 * c139);
    const double gy200001 = c150 - c4 * c146 - c4 * (c146 - c4 * c144);
    const double gy020100 = c153 + c56 - c5 * c154;
    const double gy020010 = c98 + c61 * c151 + c139 / c1 - c100 - c55 * c152 -
                            c140 / c1 + c97 - c5 * c151 + c96 - c5 * c155;
    const double gy020001 = c158 + c121 - c5 * c156 + c125 - c5 * c159;
    const double gy002100 = c162 - c6 * c163;
    const double gy002010 = c164 - c6 * c165;
    const double gy002001 =
        c82 * c160 + c144 / c1 - c76 * c161 - c145 / c1 - c6 * c160 - c6 * c166;
    const double gy110100 = c143 + c24 - c5 * c136 - c4 * c154;
    const double gy110010 = c153 - c4 * c155;
    const double gy110001 = c167 + c78 - c5 * c146 - c4 * c159;
    const double gy101100 = c150 - c6 * c136 - c4 * c163;
    const double gy101010 = c168 - c4 * c165;
    const double gy101001 = c162 - c4 * c166;
    const double gy011100 = c168 + c77 - c5 * c163;
    const double gy011010 = c158 - c6 * c151 + c120 - c5 * c165;
    const double gy011001 = c164 + c109 - c5 * c166;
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
    const double c169 = be * c76;
    const double c170 = c6 * c7;
    const double c171 = -((c11 * c169 - (c3 * c170) / c1) * c29) / c1;
    const double c172 = -((c19 * c169 - (c11 * c170) / c1) * c29) / c1;
    const double c173 = c25 * c171 - c17 * c172;
    const double c174 = c171 / c34;
    const double c175 = -((c39 * c169 - (c19 * c170) / c1) * c29) / c1;
    const double c176 = c25 * c172 - c17 * c175;
    const double c177 = c172 / c34;
    const double c178 = c25 * c173 + c174 - c17 * c176 - c177;
    const double c179 = -((c50 * c169 - (c39 * c170) / c1) * c29) / c1;
    const double c180 = c175 / c34;
    const double c181 = c61 * c171 - c55 * c172;
    const double c182 = c61 * c172 - c55 * c175;
    const double c183 = c25 * c181 - c17 * c182;
    const double c184 = c61 * c175 - c55 * c179;
    const double c185 =
        c25 * c183 + c181 / c34 - c17 * (c25 * c182 - c17 * c184) - c182 / c34;
    const double c186 = c26 + c82 * c171 - c31 - c76 * c172;
    const double c187 = c37 + c82 * c172 - c38 - c76 * c175;
    const double c188 = c25 * c186 - c17 * c187;
    const double c189 = c186 / c34;
    const double c190 = c48 + c82 * c175 - c49 - c76 * c179;
    const double c191 = c187 / c34;
    const double c192 =
        c25 * c188 + c189 - c17 * (c25 * c187 - c17 * c190) - c191;
    const double c193 = c61 * c181 + c174 - c55 * c182 - c177;
    const double c194 = c61 * c182 + c177 - c55 * c184 - c180;
    const double c195 = c25 * c193 - c17 * c194 - c5 * c183;
    const double c196 = c183 - c5 * c173;
    const double c197 = c193 - c5 * c181;
    const double c198 = c61 * c186 - c55 * c187;
    const double c199 = c61 * c187 - c55 * c190;
    const double c200 = c61 * c198 + c189 - c55 * c199 - c191;
    const double c201 = c198 - c5 * c186;
    const double c202 = c81 + c82 * c186 + c174 - c86 - c76 * c187 - c177;
    const double c203 = c90 + c82 * c187 + c177 - c92 - c76 * c190 - c180;
    const double c204 = c25 * c202 - c17 * c203 + c78 - c6 * c188;
    const double c205 = c188 + c23 - c6 * c173;
    const double c206 = c61 * c202 - c55 * c203 + c121 - c6 * c198;
    const double c207 = c198 + c59 - c6 * c181;
    const double c208 = c202 + c80 - c6 * c186;
    const double c209 = c25 * c198 - c17 * c199;
    const double c210 = c209 + c57 - c6 * c183;
    const double gz200100 =
        c25 * c178 + c173 / c1 -
        c17 * (c25 * c176 + c177 - c17 * (c25 * c175 - c17 * c179) - c180) -
        c176 / c1 - c4 * c178 - c4 * (c178 - c4 * c173);
    const double gz200010 = c185 - c4 * c183 - c4 * (c183 - c4 * c181);
    const double gz200001 = c192 - c4 * c188 - c4 * (c188 - c4 * c186);
    const double gz020100 = c195 - c5 * c196;
    const double gz020010 =
        c61 * c193 + c181 / c1 - c55 * c194 - c182 / c1 - c5 * c193 - c5 * c197;
    const double gz020001 = c200 - c5 * c198 - c5 * c201;
    const double gz002100 = c204 + c77 - c6 * c205;
    const double gz002010 = c206 + c120 - c6 * c207;
    const double gz002001 = c111 + c82 * c202 + c186 / c1 - c113 - c76 * c203 -
                            c187 / c1 + c110 - c6 * c202 + c109 - c6 * c208;
    const double gz110100 = c185 - c5 * c178 - c4 * c196;
    const double gz110010 = c195 - c4 * c197;
    const double gz110001 = c209 - c5 * c188 - c4 * c201;
    const double gz101100 = c192 + c24 - c6 * c178 - c4 * c205;
    const double gz101010 = c210 - c4 * c207;
    const double gz101001 = c204 - c4 * c208;
    const double gz011100 = c210 - c5 * c205;
    const double gz011010 = c200 + c97 - c6 * c193 - c5 * c207;
    const double gz011001 = c206 - c5 * c208;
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
