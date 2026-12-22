/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_1010_2(const double ae,
                         const double xA,
                         const double yA,
                         const double zA,
                         const double be,
                         const double xB,
                         const double yB,
                         const double zB,
                         const double ce,
                         const double xC,
                         const double yC,
                         const double zC,
                         const double de,
                         const double xD,
                         const double yD,
                         const double zD,
                         const double* const bs,
                         double* const gx,
                         double* const gy,
                         double* const gz)
{
    const double q = ce + de;
    const double cnst0 = 1 / (2 * q);
    const double p = ae + be;
    const double C562 = p * q;
    const double C563 = p + q;
    const double cnst1 = 1 / (C562 * (std::sqrt(C563)));
    const double C1153 = std::pow(Pi, 2.5);
    const double C1174 = 4 * C1153;
    const double cnst2 = 1 / p;
    const double xAB = xA - xB;
    const double C1151 = bs[0];
    const double cnst4 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst10 =
        -(((ce * de) * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst10);
    const double C1152 = ae * be;
    const double zAB = zA - zB;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C1152 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C1189 = kcd * (kab * C1152);
    const double C1197 = C1151 * C1189;
    const double C1150 = C563 * p;
    const double cnst19 = 1 / C1150;
    const double C1147 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double C1148 = bs[1];
    const double C1145 = C562 * be;
    const double C1188 = kcd * (kab * C1145);
    const double C1196 = C1148 * C1188;
    const double cnst30 =
        ((((C1147 * C1196) * cnst19) - ((xAB * C1197) * cnst2)) * C1174) *
        cnst1;
    const double C125 = -cnst30;
    const double C527 = C125 * cnst0;
    const double C522 = be * zAB;
    const double C529 = C522 + (de * zCD);
    const double C1162 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C1200 = C1148 * C1189;
    const double C1163 = bs[2];
    const double C1199 = C1163 * C1188;
    const double cnst45 =
        ((((C1147 * C1199) * cnst19) - ((xAB * C1200) * cnst2)) * C1174) *
        cnst1;
    const double C566 = -cnst45;
    const double C1176 = (C566 * C562) * cnst19;
    const double C217 = -(((C125 * C522) * cnst2) + (C1162 * C1176));
    const double cnst51 = 1 / (2 * p);
    const double C1198 = (C125 - C1176) * cnst51;
    const double C1182 = C1162 * C562;
    const double C1202 = C1163 * C1189;
    const double C1201 = (bs[3]) * C1188;
    const double cnst58 =
        ((((C1147 * C1201) * cnst19) - ((xAB * C1202) * cnst2)) * C1174) *
        cnst1;
    const double C715 = -cnst58;
    const double C622 = -(((C566 * C522) * cnst2) + ((C715 * C1182) * cnst19));
    const double cnst70 =
        ((C1198 - (((C217 * C522) * cnst2) + ((C622 * C1182) * cnst19))) * p) *
        cnst4;
    gx[8] += (C527 - ((C217 * C529) * cnst4)) - cnst70;
    const double C519 = be * yAB;
    const double C528 = C519 + (de * yCD);
    const double C1160 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double C172 = -(((C125 * C519) * cnst2) + (C1160 * C1176));
    const double C1181 = C1160 * C562;
    const double C606 = -(((C566 * C519) * cnst2) + ((C715 * C1181) * cnst19));
    const double cnst95 =
        ((C1198 - (((C172 * C519) * cnst2) + ((C606 * C1181) * cnst19))) * p) *
        cnst4;
    gx[4] += (C527 - ((C172 * C528) * cnst4)) - cnst95;
    const double cnst102 =
        ((((C1160 * C1196) * cnst19) - ((yAB * C1197) * cnst2)) * C1174) *
        cnst1;
    const double C260 = -cnst102;
    const double C534 = C260 * cnst0;
    const double cnst111 =
        ((((C1160 * C1199) * cnst19) - ((yAB * C1200) * cnst2)) * C1174) *
        cnst1;
    const double C773 = -cnst111;
    const double C1185 = (C773 * C562) * cnst19;
    const double C351 = -(((C260 * C522) * cnst2) + (C1162 * C1185));
    const double C1203 = (C260 - C1185) * cnst51;
    const double cnst123 =
        ((((C1160 * C1201) * cnst19) - ((yAB * C1202) * cnst2)) * C1174) *
        cnst1;
    const double C910 = -cnst123;
    const double C818 = -(((C773 * C522) * cnst2) + ((C910 * C1182) * cnst19));
    const double cnst135 =
        ((C1203 - (((C351 * C522) * cnst2) + ((C818 * C1182) * cnst19))) * p) *
        cnst4;
    gy[8] += (C534 - ((C351 * C529) * cnst4)) - cnst135;
    const double C516 = be * xAB;
    const double C526 = C516 + (de * xCD);
    const double C261 = -(((C260 * C516) * cnst2) + (C1147 * C1185));
    const double C1171 = C1147 * C562;
    const double cnst149 =
        ((-(((C773 * C516) * cnst2) + ((C910 * C1171) * cnst19))) * C1171) *
        cnst19;
    gy[0] += (C534 - ((C261 * C526) * cnst4)) -
             (((C1203 - (((C261 * C516) * cnst2) + cnst149)) * p) * cnst4);
    const double cnst161 =
        ((((C1162 * C1196) * cnst19) - ((zAB * C1197) * cnst2)) * C1174) *
        cnst1;
    const double C394 = -cnst161;
    const double C542 = C394 * cnst0;
    const double cnst170 =
        ((((C1162 * C1199) * cnst19) - ((zAB * C1200) * cnst2)) * C1174) *
        cnst1;
    const double C968 = -cnst170;
    const double C1186 = (C968 * C562) * cnst19;
    const double C441 = -(((C394 * C519) * cnst2) + (C1160 * C1186));
    const double C1204 = (C394 - C1186) * cnst51;
    const double cnst182 =
        ((((C1162 * C1201) * cnst19) - ((zAB * C1202) * cnst2)) * C1174) *
        cnst1;
    const double C1105 = -cnst182;
    const double C998 = -(((C968 * C519) * cnst2) + ((C1105 * C1181) * cnst19));
    const double cnst194 =
        ((C1204 - (((C441 * C519) * cnst2) + ((C998 * C1181) * cnst19))) * p) *
        cnst4;
    gz[4] += (C542 - ((C441 * C528) * cnst4)) - cnst194;
    const double C395 = -(((C394 * C516) * cnst2) + (C1147 * C1186));
    const double cnst208 =
        ((-(((C968 * C516) * cnst2) + ((C1105 * C1171) * cnst19))) * C1171) *
        cnst19;
    gz[0] += (C542 - ((C395 * C526) * cnst4)) -
             (((C1204 - (((C395 * C516) * cnst2) + cnst208)) * p) * cnst4);
    const double cnst214 = 1 / C563;
    const double C1279 = C1147 * q;
    const double cnst215 = 2 * ((C1153 * kab) * kcd);
    const double C560 = (cnst215 * C1148) * cnst1;
    const double C1168 = (((cnst215 * C1151) * cnst1) * be) * cnst2;
    const double cnst222 = (-((xAB * C1168) + ((C560 * C1279) * cnst214))) * be;
    const double cnst223 = cnst222 * cnst4;
    const double cnst229 = 1 / (p * C1150);
    const double C711 = (cnst215 * C1163) * cnst1;
    const double C1193 = (C711 * C1145) * cnst229;
    const double C1183 = (C560 * be) * cnst2;
    const double C803 =
        ((C1183 - ((C773 * C519) * cnst2)) - C1193) - ((C910 * C1181) * cnst19);
    const double C1187 = (C560 * C1145) * cnst229;
    const double C307 =
        ((C1168 - ((C260 * C519) * cnst2)) - C1187) - (C1160 * C1185);
    const double C535 =
        (-(((C307 * C516) * cnst2) + ((C803 * C1171) * cnst19))) * p;
    gy[1] += (cnst223 - ((C261 * C528) * cnst4)) - (C535 * cnst4);
    const double C1013 = ((C1183 - ((C968 * C522) * cnst2)) - C1193) -
                         ((C1105 * C1182) * cnst19);
    const double C485 =
        ((C1168 - ((C394 * C522) * cnst2)) - C1187) - (C1162 * C1186);
    const double C544 =
        (-(((C485 * C516) * cnst2) + ((C1013 * C1171) * cnst19))) * p;
    gz[2] += (cnst223 - ((C395 * C529) * cnst4)) - (C544 * cnst4);
    const double C1280 = C1160 * q;
    const double C1157 = (-((yAB * C1168) + ((C560 * C1280) * cnst214))) * be;
    const double cnst270 = C1157 * cnst4;
    const double C545 =
        (-(((C485 * C519) * cnst2) + ((C1013 * C1181) * cnst19))) * p;
    gz[5] += (cnst270 - ((C441 * C529) * cnst4)) - (C545 * cnst4);
    const double C1281 = C1162 * q;
    const double C1158 = (-((zAB * C1168) + ((C560 * C1281) * cnst214))) * be;
    const double cnst284 = C1158 * cnst4;
    const double C1192 =
        ((-((zAB * C1183) + ((C711 * C1281) * cnst214))) * C1145) * cnst229;
    const double C1179 = C1158 * cnst2;
    const double C156 =
        ((C1179 - ((C217 * C516) * cnst2)) - C1192) - ((C622 * C1171) * cnst19);
    const double C524 = C156 * p;
    gx[6] += (cnst284 - ((C217 * C526) * cnst4)) - (C524 * cnst4);
    const double C525 =
        (-(((C217 * C519) * cnst2) + ((C622 * C1181) * cnst19))) * p;
    gx[5] += -(((C172 * C529) + C525) * cnst4);
    gx[7] += -(((C217 * C528) + C525) * cnst4);
    const double C1191 =
        ((-((yAB * C1183) + ((C711 * C1280) * cnst214))) * C1145) * cnst229;
    const double C1177 = C1157 * cnst2;
    const double C141 =
        ((C1177 - ((C172 * C516) * cnst2)) - C1191) - ((C606 * C1171) * cnst19);
    const double C521 = C141 * p;
    gx[3] += (cnst270 - ((C172 * C526) * cnst4)) - (C521 * cnst4);
    const double C536 =
        (-(((C351 * C516) * cnst2) + ((C818 * C1171) * cnst19))) * p;
    gy[2] += -(((C261 * C529) + C536) * cnst4);
    gy[6] += -(((C351 * C526) + C536) * cnst4);
    const double C336 =
        ((C1179 - ((C351 * C519) * cnst2)) - C1192) - ((C818 * C1181) * cnst19);
    const double C537 = C336 * p;
    gy[7] += (cnst284 - ((C351 * C528) * cnst4)) - (C537 * cnst4);
    const double C543 =
        (-(((C441 * C516) * cnst2) + ((C998 * C1171) * cnst19))) * p;
    gz[1] += -(((C395 * C528) + C543) * cnst4);
    gz[3] += -(((C441 * C526) + C543) * cnst4);
    gy[3] += -(((C307 * C526) + C535) * cnst4);
    gz[6] += -(((C485 * C526) + C544) * cnst4);
    gz[7] += -(((C485 * C528) + C545) * cnst4);
    const double C124 =
        ((C1168 - ((C125 * C516) * cnst2)) - C1187) - (C1147 * C1176);
    gx[2] += -(((C124 * C529) + C524) * cnst4);
    gx[1] += -(((C124 * C528) + C521) * cnst4);
    gy[5] += -(((C307 * C529) + C537) * cnst4);
    const double C590 =
        ((C1183 - ((C566 * C516) * cnst2)) - C1193) - ((C715 * C1171) * cnst19);
    const double cnst401 =
        ((cnst222 * cnst2) - ((C124 * C516) * cnst2)) -
        (((-((xAB * C1183) + ((C711 * C1279) * cnst214))) * C1145) * cnst229);
    gx[0] += ((cnst223 - ((C124 * C526) * cnst4)) + C527) -
             ((((cnst401 - ((C590 * C1171) * cnst19)) + C1198) * p) * cnst4);
    const double cnst415 =
        ((C1177 - ((C307 * C519) * cnst2)) - C1191) - ((C803 * C1181) * cnst19);
    gy[4] += ((cnst270 - ((C307 * C528) * cnst4)) + C534) -
             (((cnst415 + C1203) * p) * cnst4);
    const double cnst428 = ((C1179 - ((C485 * C522) * cnst2)) - C1192) -
                           ((C1013 * C1182) * cnst19);
    gz[8] += ((cnst284 - ((C485 * C529) * cnst4)) + C542) -
             (((cnst428 + C1204) * p) * cnst4);
}
