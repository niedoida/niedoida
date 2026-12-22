/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2020_1(const double ae,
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
    const double C23293 = p * q;
    const double C23294 = p + q;
    const double cnst1 = 1 / (C23293 * (std::sqrt(C23294)));
    const double C25957 = std::pow(Pi, 2.5);
    const double C25987 = 4 * C25957;
    const double cnst2 = 1 / p;
    const double yAB = yA - yB;
    const double C25952 = bs[0];
    const double cnst4 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst10 =
        -(((ce * de) * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst10);
    const double C25953 = ae * be;
    const double zAB = zA - zB;
    const double xAB = xA - xB;
    const double kab = std::exp(
        (-((C25953 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C26023 = kcd * (kab * C25953);
    const double C26074 = C25952 * C26023;
    const double C25956 = C23294 * p;
    const double cnst19 = 1 / C25956;
    const double C25949 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double C25954 = bs[1];
    const double C25986 = kcd * (kab * C23293);
    const double C26075 = (C25954 * C25986) * ae;
    const double cnst30 =
        ((((yAB * C26074) * cnst2) + ((C25949 * C26075) * cnst19)) * C25987) *
        cnst1;
    const double C21041 = -cnst30;
    const double C23190 = C21041 * cnst0;
    const double C23111 = be * zAB;
    const double C23160 = C23111 + (de * zCD);
    const double C25951 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C25982 = C25951 * C23293;
    const double C26077 = C25954 * C26023;
    const double C25961 = bs[2];
    const double C26078 = (C25961 * C25986) * ae;
    const double cnst43 =
        ((((yAB * C26077) * cnst2) + ((C25949 * C26078) * cnst19)) * C25987) *
        cnst1;
    const double C24197 = -cnst43;
    const double C22568 =
        -(((C21041 * C23111) * cnst2) + ((C24197 * C25982) * cnst19));
    const double cnst49 = C22568 * cnst4;
    const double C25947 = 2 * p;
    const double C23108 = be * yAB;
    const double cnst52 = 2 * ((C25957 * kab) * kcd);
    const double C23392 = (cnst52 * C25952) * cnst1;
    const double cnst56 = 1 / C23294;
    const double C23393 = (cnst52 * C25954) * cnst1;
    const double C26564 = (C23393 * q) * cnst56;
    const double cnst59 = ((C23392 * C23108) * cnst2) + (C25949 * C26564);
    const double C20201 = -cnst59;
    const double C23809 = (cnst52 * C25961) * cnst1;
    const double C26569 = (C23809 * q) * cnst56;
    const double C23341 = -(((C23393 * C23108) * cnst2) + (C25949 * C26569));
    const double cnst66 = (C23341 * q) * cnst56;
    const double cnst68 = (C20201 - cnst66) * cnst2;
    const double C26087 = ae * cnst68;
    const double C26080 = C25961 * C26023;
    const double C25963 = bs[3];
    const double C26081 = (C25963 * C25986) * ae;
    const double cnst77 =
        ((((yAB * C26080) * cnst2) + ((C25949 * C26081) * cnst19)) * C25987) *
        cnst1;
    const double C24704 = -cnst77;
    const double C25093 =
        -(((C24197 * C23111) * cnst2) + ((C24704 * C25982) * cnst19));
    const double cnst84 = (C25093 * C23293) * cnst19;
    const double C20673 =
        C26087 - (((C22568 * C23111) * cnst2) + (C25951 * cnst84));
    const double C23178 = C20673 * cnst0;
    const double C20706 = (C23190 - (C23160 * cnst49)) - (C25947 * C23178);
    const double C23188 = C20706 * cnst0;
    const double C23105 = be * xAB;
    const double C23157 = C23105 + (de * xCD);
    const double C25981 = C25949 * C23293;
    const double C25945 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double cnst100 =
        ((((xAB * C26077) * cnst2) + ((C25945 * C26078) * cnst19)) * C25987) *
        cnst1;
    const double C23299 = -cnst100;
    const double cnst109 =
        ((((xAB * C26074) * cnst2) + ((C25945 * C26075) * cnst19)) * C25987) *
        cnst1;
    const double C19710 = -cnst109;
    const double C21042 =
        -(((C19710 * C23108) * cnst2) + ((C23299 * C25981) * cnst19));
    const double C23213 = C21042 * cnst0;
    const double C22362 =
        -(((C19710 * C23111) * cnst2) + ((C23299 * C25982) * cnst19));
    const double cnst126 =
        ((((xAB * C26080) * cnst2) + ((C25945 * C26081) * cnst19)) * C25987) *
        cnst1;
    const double C23813 = -cnst126;
    const double C25078 =
        -(((C23299 * C23111) * cnst2) + ((C23813 * C25982) * cnst19));
    const double cnst133 = (C25078 * C23293) * cnst19;
    const double C22090 = -(((C22362 * C23108) * cnst2) + (C25949 * cnst133));
    const double C23259 = C22090 * cnst4;
    const double cnst141 = ((C23392 * C23105) * cnst2) + (C25945 * C26564);
    const double C19706 = -cnst141;
    const double C23291 = -(((C23393 * C23105) * cnst2) + (C25945 * C26569));
    const double cnst147 = (C23291 * q) * cnst56;
    const double cnst149 = (C19706 - cnst147) * cnst2;
    const double C26073 = ae * cnst149;
    const double C19329 =
        C26073 - (((C22362 * C23111) * cnst2) + (C25951 * cnst133));
    const double cnst156 = 1 / (p * C25956);
    const double C25943 = ae * C23293;
    const double C26563 = C25945 * q;
    const double cnst157 = 1 / C25947;
    const double C24045 = (cnst52 * C25963) * cnst1;
    const double C26570 = (C24045 * q) * cnst56;
    const double C26577 = (C23809 - C26570) * cnst157;
    const double C26566 = C25951 * q;
    const double C25965 = bs[4];
    const double C24142 = (cnst52 * C25965) * cnst1;
    const double C25875 =
        -(((C24045 * C23111) * cnst2) + ((C24142 * C26566) * cnst56));
    const double C24904 = -(((C23809 * C23111) * cnst2) + (C25951 * C26570));
    const double C23923 =
        C26577 - (((C24904 * C23111) * cnst2) + ((C25875 * C26566) * cnst56));
    const double C26576 = (C23393 - C26569) * cnst157;
    const double C23356 = -(((C23393 * C23111) * cnst2) + (C25951 * C26569));
    const double cnst183 = (C24904 * q) * cnst56;
    const double C23677 =
        C26576 - (((C23356 * C23111) * cnst2) + (C25951 * cnst183));
    const double cnst189 =
        (-(((C23677 * C23105) * cnst2) + ((C23923 * C26563) * cnst56))) *
        C25943;
    const double cnst190 = cnst189 * cnst156;
    const double C25993 = C25947 * cnst190;
    const double C21383 = -(((C19329 * C23108) * cnst2) + (C25949 * C25993));
    const double C23207 = C21383 * p;
    const double C20893 = (C23213 - (C23160 * C23259)) - (C23207 * cnst4);
    const double C24198 =
        -(((C23299 * C23108) * cnst2) + ((C23813 * C25981) * cnst19));
    const double cnst205 = (C24198 * C23293) * cnst19;
    const double C20482 =
        C26087 - (((C21042 * C23105) * cnst2) + (C25945 * cnst205));
    const double C23170 = C20482 * cnst0;
    const double C24773 = -(((C23809 * C23108) * cnst2) + (C25949 * C26570));
    const double cnst215 = (C24773 * q) * cnst56;
    const double cnst217 = (C23341 - cnst215) * cnst2;
    const double C26089 = ae * cnst217;
    const double C24061 =
        -(((C24045 * C23105) * cnst2) + ((C24142 * C26563) * cnst56));
    const double cnst228 = (C24061 * C25943) * cnst156;
    const double C26005 = C25947 * cnst228;
    const double C24747 = -(((C23813 * C23108) * cnst2) + (C25949 * C26005));
    const double cnst232 = (C24747 * C23293) * cnst19;
    const double C24306 =
        C26089 - (((C24198 * C23105) * cnst2) + (C25945 * cnst232));
    const double cnst236 = (C24306 * C23293) * cnst19;
    const double C22407 = -(((C20482 * C23111) * cnst2) + (C25951 * cnst236));
    const double C26565 = C25949 * q;
    const double C25997 =
        (-(((C23677 * C23108) * cnst2) + ((C23923 * C26565) * cnst56))) *
        C25943;
    const double C26040 = C25997 * cnst156;
    const double C26009 = C25947 * C26040;
    const double C26088 = (C20673 - C26009) * cnst157;
    const double C25979 = C25945 * C23293;
    const double C26082 = (C23813 - C26005) * cnst157;
    const double C26085 = C25965 * C26023;
    const double C26086 = ((bs[5]) * C25986) * ae;
    const double cnst253 =
        ((((xAB * C26085) * cnst2) + ((C25945 * C26086) * cnst19)) * C25987) *
        cnst1;
    const double C24146 = -cnst253;
    const double C26083 = C25963 * C26023;
    const double C26084 = (C25965 * C25986) * ae;
    const double cnst262 =
        ((((xAB * C26083) * cnst2) + ((C25945 * C26084) * cnst19)) * C25987) *
        cnst1;
    const double C24049 = -cnst262;
    const double C25822 =
        -(((C24049 * C23111) * cnst2) + ((C24146 * C25982) * cnst19));
    const double C25626 = -(((C23813 * C23111) * cnst2) + (C25951 * C26005));
    const double C23927 =
        C26082 - (((C25626 * C23111) * cnst2) + ((C25822 * C25982) * cnst19));
    const double C23860 = -(((C23809 * C23105) * cnst2) + (C25945 * C26570));
    const double cnst282 = (C23860 * q) * cnst56;
    const double cnst284 = (C23291 - cnst282) * cnst2;
    const double C26079 = ae * cnst284;
    const double cnst288 = (C25626 * C23293) * cnst19;
    const double C23490 =
        C26079 - (((C25078 * C23111) * cnst2) + (C25951 * cnst288));
    const double C24381 =
        -(((C23490 * C23108) * cnst2) + ((C23927 * C25981) * cnst19));
    const double C23194 = (C26088 - (((C21383 * C23105) * cnst2) +
                                     ((C24381 * C25979) * cnst19))) *
                          p;
    const double C23220 = C23194 * cnst4;
    const double C20515 = (C23170 - ((C22407 * C23160) * cnst4)) - C23220;
    const double C23172 = C20515 * p;
    const double C23217 = C23172 * cnst4;
    const double C16273 = (C23188 - ((C20893 * C23157) * cnst4)) - C23217;
    gy[18] += 3 * C16273;
    gx[8] += 3 * C16273;
    gz[3] += 3 * C16273;
    const double C23131 = C19710 * cnst0;
    const double cnst299 = C22362 * cnst4;
    const double C23119 = C19329 * cnst0;
    const double C19362 = (C23131 - (C23160 * cnst299)) - (C25947 * C23119);
    const double C23129 = C19362 * cnst0;
    const double C23158 = C23108 + (de * yCD);
    const double C19230 =
        C26073 - (((C21042 * C23108) * cnst2) + (C25949 * cnst205));
    const double C23115 = C19230 * cnst0;
    const double C24970 =
        -(((C24045 * C23108) * cnst2) + ((C24142 * C26565) * cnst56));
    const double C23892 =
        C26577 - (((C24773 * C23108) * cnst2) + ((C24970 * C26565) * cnst56));
    const double C23545 =
        C26576 - (((C23341 * C23108) * cnst2) + (C25949 * cnst215));
    const double cnst331 =
        (-(((C23545 * C23105) * cnst2) + ((C23892 * C26563) * cnst56))) *
        C25943;
    const double cnst332 = cnst331 * cnst156;
    const double C25992 = C25947 * cnst332;
    const double C22540 = -(((C19230 * C23111) * cnst2) + (C25951 * C25992));
    const double C26076 = (C19329 - C25993) * cnst157;
    const double C23143 = (C26076 - (((C21383 * C23108) * cnst2) +
                                     ((C24381 * C25981) * cnst19))) *
                          p;
    const double C23165 = C23143 * cnst4;
    const double C19265 = (C23115 - ((C22540 * C23160) * cnst4)) - C23165;
    const double C23116 = C19265 * p;
    const double C23162 = C23116 * cnst4;
    const double C18740 = (C23129 - ((C20893 * C23158) * cnst4)) - C23162;
    gx[6] += 3 * C18740;
    gy[16] += 3 * C18740;
    gz[1] += 3 * C18740;
    const double cnst349 =
        ((((zAB * C26074) * cnst2) + ((C25951 * C26075) * cnst19)) * C25987) *
        cnst1;
    const double C22361 = -cnst349;
    const double C23246 = C22361 * cnst0;
    const double cnst355 = ((C23392 * C23111) * cnst2) + (C25951 * C26564);
    const double C20289 = -cnst355;
    const double cnst357 = (C23356 * q) * cnst56;
    const double cnst359 = (C20289 - cnst357) * cnst2;
    const double C26091 = ae * cnst359;
    const double C21897 =
        C26091 - (((C22568 * C23108) * cnst2) + (C25949 * cnst84));
    const double C23230 = C21897 * cnst0;
    const double C21914 = (C23246 - (C23158 * cnst49)) - (C25947 * C23230);
    const double cnst365 = C21914 * cnst0;
    const double C23269 = C22362 * cnst0;
    const double C23256 = C22540 * p;
    const double C22106 = (C23269 - (C23158 * C23259)) - (C23256 * cnst4);
    const double C21802 =
        C26091 - (((C22362 * C23105) * cnst2) + (C25945 * cnst133));
    const double C23226 = C21802 * cnst0;
    const double cnst380 = (C23356 - cnst183) * cnst2;
    const double C26093 = ae * cnst380;
    const double cnst386 = (C24970 * C25943) * cnst156;
    const double C26012 = C25947 * cnst386;
    const double C25656 = -(((C24704 * C23111) * cnst2) + (C25951 * C26012));
    const double cnst390 = (C25656 * C23293) * cnst19;
    const double C25230 =
        C26093 - (((C25093 * C23108) * cnst2) + (C25949 * cnst390));
    const double C26014 = (C25230 * C23293) * cnst19;
    const double cnst393 = (C21897 - C26014) * cnst157;
    const double C24945 =
        -(((C24049 * C23108) * cnst2) + ((C24146 * C25981) * cnst19));
    const double C23896 =
        C26082 - (((C24747 * C23108) * cnst2) + ((C24945 * C25981) * cnst19));
    const double C23459 =
        C26079 - (((C24198 * C23108) * cnst2) + (C25949 * cnst232));
    const double cnst413 =
        (-(((C23459 * C23111) * cnst2) + ((C23896 * C25982) * cnst19))) *
        C25979;
    const double C23248 =
        (cnst393 - (((C22540 * C23105) * cnst2) + (cnst413 * cnst19))) * p;
    const double C23275 = C23248 * cnst4;
    const double C21819 = (C23226 - ((C22407 * C23158) * cnst4)) - C23275;
    const double C23272 = (C21819 * p) * cnst4;
    const double C13806 = (cnst365 - ((C22106 * C23157) * cnst4)) - C23272;
    gz[0] += 3 * C13806;
    gx[5] += 3 * C13806;
    gy[15] += 3 * C13806;
    const double C23237 = C22090 * cnst0;
    const double C23251 = C22090 * p;
    const double C21850 = -(((C22362 * C23158) + C23251) * cnst4);
    const double cnst421 = C21850 * cnst0;
    const double cnst430 = (C24198 - cnst232) * cnst2;
    const double C23591 =
        cnst430 - (((C23459 * C23108) * cnst2) + ((C23896 * C25981) * cnst19));
    const double cnst439 = (C21042 - cnst205) * cnst2;
    const double C19936 =
        cnst439 - (((C19230 * C23108) * cnst2) + (C25949 * C25992));
    const double cnst447 =
        (-(((C19936 * C23111) * cnst2) + ((C23591 * C25982) * cnst19))) * p;
    const double C21947 =
        (C23259 - ((C22540 * C23158) * cnst4)) - (cnst447 * cnst4);
    const double C23232 = C21947 * p;
    const double C13066 =
        ((cnst421 - ((C22106 * C23158) * cnst4)) + C23237) - (C23232 * cnst4);
    const double cnst450 = 1.5 * C13066;
    const double C23268 = C22568 * cnst0;
    const double C23247 = C22407 * p;
    const double cnst460 =
        ((-(((C22568 * C23157) + C23251) * cnst4)) * cnst0) -
        ((((C23268 - (C23157 * C23259)) - (C23247 * cnst4)) * C23157) * cnst4);
    const double C26090 = (C24704 - C26012) * cnst157;
    const double cnst470 = (C26090 - (((C24747 * C23105) * cnst2) +
                                      ((C24945 * C25979) * cnst19))) *
                           C25979;
    const double C24321 =
        cnst430 - (((C24306 * C23105) * cnst2) + (cnst470 * cnst19));
    const double C21057 =
        cnst439 - (((C20482 * C23105) * cnst2) + (C25945 * cnst236));
    const double C23252 =
        (-(((C21057 * C23111) * cnst2) + ((C24321 * C25982) * cnst19))) * p;
    const double cnst486 =
        (((C23259 - ((C22407 * C23157) * cnst4)) - (C23252 * cnst4)) * p) *
        cnst4;
    const double C12696 = (cnst460 + C23237) - cnst486;
    const double cnst487 = 1.5 * C12696;
    gz[4] += cnst487 - cnst450;
    gy[19] += cnst487 - cnst450;
    gx[9] += cnst487 - cnst450;
    const double cnst488 = C21042 * cnst4;
    const double C19247 = (C23131 - (C23158 * cnst488)) - (C25947 * C23115);
    const double cnst492 = C19247 * cnst0;
    const double C26276 = C19706 * cnst0;
    const double cnst496 = ((C20201 * C23105) * cnst2) + (C25945 * cnst66);
    const double C20216 = -cnst496;
    const double C26575 = (C23392 - C26564) * cnst157;
    const double C19888 =
        C26575 - (((C20201 * C23108) * cnst2) + (C25949 * cnst66));
    const double C19904 =
        -(((C19888 * C23105) * cnst2) + ((C23545 * C26563) * cnst56));
    const double C26266 = C19904 * p;
    const double C19474 =
        (C26276 - ((C20216 * C23158) * cnst4)) - (C26266 * cnst4);
    const double cnst510 = C19474 * be;
    const double C25941 = ae * cnst2;
    const double C26026 = C25941 * C26564;
    const double C25977 = C25941 - 1;
    const double C26025 = C25977 * C23392;
    const double C19711 = ((C26025 - ((C19710 * C23105) * cnst2)) - C26026) -
                          ((C23299 * C25979) * cnst19);
    const double C23154 = C19711 * cnst0;
    const double C19430 = cnst59 + C20482;
    const double C23144 = C19430 * cnst4;
    const double C26034 = (C23545 * C25943) * cnst156;
    const double C26033 = C25977 * C19888;
    const double C19892 =
        ((C26033 - ((C19230 * C23105) * cnst2)) - C26034) - (C25945 * C25992);
    const double C23141 = C19892 * p;
    const double C19446 = (C23154 - (C23158 * C23144)) - (C23141 * cnst4);
    const double C26044 = C25941 * C26569;
    const double C26043 = C25977 * C23393;
    const double C23298 = ((C26043 - ((C23299 * C23105) * cnst2)) - C26044) -
                          ((C23813 * C25979) * cnst19);
    const double cnst536 = (C23298 * C23293) * cnst19;
    const double cnst544 = (((C25977 * C19706) - ((C19711 * C23105) * cnst2)) -
                            (C25941 * cnst147)) -
                           (C25945 * cnst536);
    const double C19132 = cnst544 + C26073;
    const double C23107 = C19132 * cnst0;
    const double C26055 = C25941 * C26570;
    const double C26054 = C25977 * C23809;
    const double C23864 =
        ((C26054 - ((C23813 * C23105) * cnst2)) - C26055) - (C25945 * C26005);
    const double cnst553 = (C23864 * C23293) * cnst19;
    const double cnst561 = (((C25977 * C23291) - ((C23298 * C23105) * cnst2)) -
                            (C25941 * cnst282)) -
                           (C25945 * cnst553);
    const double C23412 = cnst561 + C26079;
    const double cnst563 = (C23412 * C23293) * cnst19;
    const double C19758 = -(((C19132 * C23108) * cnst2) + (C25949 * cnst563));
    const double cnst569 = (C19230 - C25992) * cnst157;
    const double C26050 = (C23892 * C25943) * cnst156;
    const double C26049 = C25977 * C23545;
    const double C23458 = ((C26049 - ((C23459 * C23105) * cnst2)) - C26050) -
                          ((C23896 * C25979) * cnst19);
    const double cnst583 =
        (((C25977 * C19904) - ((C19892 * C23105) * cnst2)) - cnst332) -
        ((C23458 * C25979) * cnst19);
    const double C23163 = ((cnst583 + cnst569) * p) * cnst4;
    const double C23159 =
        (((C23107 - ((C19758 * C23158) * cnst4)) - C23163) * p) * cnst4;
    gx[0] += 3 * ((cnst492 - ((cnst510 + (C19446 * C23157)) * cnst4)) - C23159);
    const double cnst587 = ((C20289 * C23105) * cnst2) + (C25945 * cnst357);
    const double C20304 = -cnst587;
    const double C20052 =
        C26575 - (((C20289 * C23111) * cnst2) + (C25951 * cnst357));
    const double C20068 =
        -(((C20052 * C23105) * cnst2) + ((C23677 * C26563) * cnst56));
    const double C26268 = C20068 * p;
    const double C19585 =
        (C26276 - ((C20304 * C23160) * cnst4)) - (C26268 * cnst4);
    const double cnst601 = C19585 * be;
    const double C19524 = cnst355 + C21802;
    const double C23151 = C19524 * cnst4;
    const double C26038 = (C23677 * C25943) * cnst156;
    const double C26037 = C25977 * C20052;
    const double C20056 =
        ((C26037 - ((C19329 * C23105) * cnst2)) - C26038) - (C25945 * C25993);
    const double C23148 = C20056 * p;
    const double C19556 = (C23154 - (C23160 * C23151)) - (C23148 * cnst4);
    const double C19788 = -(((C19132 * C23111) * cnst2) + (C25951 * cnst563));
    const double C26052 = (C23923 * C25943) * cnst156;
    const double C26051 = C25977 * C23677;
    const double C23489 = ((C26051 - ((C23490 * C23105) * cnst2)) - C26052) -
                          ((C23927 * C25979) * cnst19);
    const double cnst634 =
        (((C25977 * C20068) - ((C20056 * C23105) * cnst2)) - cnst190) -
        ((C23489 * C25979) * cnst19);
    const double C23164 = ((cnst634 + C26076) * p) * cnst4;
    const double C23161 =
        (((C23107 - ((C19788 * C23160) * cnst4)) - C23164) * p) * cnst4;
    gx[18] += 3 * ((C23129 - ((cnst601 + (C19556 * C23157)) * cnst4)) - C23161);
    const double C21248 = ((C26025 - ((C21041 * C23108) * cnst2)) - C26026) -
                          ((C24197 * C25981) * cnst19);
    const double C24213 = ((C26043 - ((C24197 * C23108) * cnst2)) - C26044) -
                          ((C24704 * C25981) * cnst19);
    const double cnst653 = (C24213 * C23293) * cnst19;
    const double cnst659 = (((C25977 * C20201) - ((C21248 * C23108) * cnst2)) -
                            (C25941 * cnst66)) -
                           (C25949 * cnst653);
    const double C20577 = cnst659 + C26087;
    const double C23174 = C20577 * cnst0;
    const double C20594 =
        (C23190 - (((C20201 * be) + (C21248 * C23158)) * cnst4)) -
        (C25947 * C23174);
    const double cnst662 = C20216 * be;
    const double C20770 = cnst141 + C19230;
    const double C24778 =
        ((C26054 - ((C24704 * C23108) * cnst2)) - C26055) - (C25949 * C26012);
    const double cnst675 = (C24778 * C23293) * cnst19;
    const double cnst683 = (((C25977 * C23341) - ((C24213 * C23108) * cnst2)) -
                            (C25941 * cnst215)) -
                           (C25949 * cnst675);
    const double C24350 = cnst683 + C26089;
    const double C26008 = (C24350 * C23293) * cnst19;
    const double C21220 = -(((C20577 * C23105) * cnst2) + (C25945 * C26008));
    const double C23200 = C21220 * p;
    const double C20786 =
        (C23213 - ((cnst662 + (C20770 * C23158)) * cnst4)) - (C23200 * cnst4);
    const double C19723 =
        C26575 - (((C19706 * C23105) * cnst2) + (C25945 * cnst147));
    const double C23408 =
        C26576 - (((C23291 * C23105) * cnst2) + (C25945 * cnst282));
    const double C20231 =
        -(((C19723 * C23108) * cnst2) + ((C23408 * C26565) * cnst56));
    const double cnst703 = C20231 * be;
    const double C26028 = (C23408 * C25943) * cnst156;
    const double C26027 = C25977 * C19723;
    const double C21087 =
        ((C26027 - ((C20482 * C23108) * cnst2)) - C26028) - (C25949 * cnst236);
    const double cnst713 = (C20577 - C26008) * cnst157;
    const double cnst720 =
        ((((yAB * C26085) * cnst2) + ((C25949 * C26086) * cnst19)) * C25987) *
        cnst1;
    const double C25026 = -cnst720;
    const double C26059 = (C24142 * C25943) * cnst156;
    const double C26058 = C25977 * C24045;
    const double cnst729 =
        ((((yAB * C26083) * cnst2) + ((C25949 * C26084) * cnst19)) * C25987) *
        cnst1;
    const double C24930 = -cnst729;
    const double C24975 = ((C26058 - ((C24930 * C23108) * cnst2)) - C26059) -
                          ((C25026 * C25981) * cnst19);
    const double cnst741 =
        (((C25977 * C24773) - ((C24778 * C23108) * cnst2)) - cnst386) -
        ((C24975 * C25981) * cnst19);
    const double C24793 = cnst741 + C26090;
    const double cnst747 =
        (-(((C24350 * C23105) * cnst2) + ((C24793 * C25979) * cnst19))) *
        C25979;
    const double C23219 =
        ((cnst713 - (((C21220 * C23105) * cnst2) + (cnst747 * cnst19))) * p) *
        cnst4;
    const double C23216 =
        (((C23170 - ((cnst703 + (C21087 * C23158)) * cnst4)) - C23219) * p) *
        cnst4;
    gy[0] += 3 * (((C20594 * cnst0) - ((C20786 * C23157) * cnst4)) - C23216);
    const double C26275 = C20201 * cnst0;
    const double cnst755 = ((C20289 * C23108) * cnst2) + (C25949 * cnst357);
    const double C20404 = -cnst755;
    const double C21423 =
        -(((C20052 * C23108) * cnst2) + ((C23677 * C26565) * cnst56));
    const double C26269 = C21423 * p;
    const double C19678 =
        (C26275 - ((C20404 * C23160) * cnst4)) - (C26269 * cnst4);
    const double cnst765 = C19678 * be;
    const double C23212 = C21248 * cnst0;
    const double C20952 = cnst355 + C21897;
    const double C23211 = C20952 * cnst4;
    const double C21412 =
        ((C26037 - ((C20673 * C23108) * cnst2)) - C26038) - (C25949 * C26009);
    const double C23208 = C21412 * p;
    const double C20985 = (C23212 - (C23160 * C23211)) - (C23208 * cnst4);
    const double C21294 = -(((C20577 * C23111) * cnst2) + (C25951 * C26008));
    const double C25851 =
        -(((C24930 * C23111) * cnst2) + ((C25026 * C25982) * cnst19));
    const double C24823 =
        C26090 - (((C25656 * C23111) * cnst2) + ((C25851 * C25982) * cnst19));
    const double C24380 =
        C26089 - (((C25093 * C23111) * cnst2) + (C25951 * cnst390));
    const double C24511 = ((C26051 - ((C24380 * C23108) * cnst2)) - C26052) -
                          ((C24823 * C25981) * cnst19);
    const double cnst811 =
        (((C25977 * C21423) - ((C21412 * C23108) * cnst2)) - C26040) -
        ((C24511 * C25981) * cnst19);
    const double C23221 = ((cnst811 + C26088) * p) * cnst4;
    const double C23218 =
        (((C23174 - ((C21294 * C23160) * cnst4)) - C23221) * p) * cnst4;
    gy[6] += 3 * ((C23188 - ((cnst765 + (C20985 * C23158)) * cnst4)) - C23218);
    const double cnst819 =
        ((((zAB * C26077) * cnst2) + ((C25951 * C26078) * cnst19)) * C25987) *
        cnst1;
    const double C25077 = -cnst819;
    const double C22759 = ((C26025 - ((C22361 * C23111) * cnst2)) - C26026) -
                          ((C25077 * C25982) * cnst19);
    const double cnst836 =
        ((((zAB * C26080) * cnst2) + ((C25951 * C26081) * cnst19)) * C25987) *
        cnst1;
    const double C25583 = -cnst836;
    const double C25108 = ((C26043 - ((C25077 * C23111) * cnst2)) - C26044) -
                          ((C25583 * C25982) * cnst19);
    const double cnst844 = (C25108 * C23293) * cnst19;
    const double cnst850 = (((C25977 * C20289) - ((C22759 * C23111) * cnst2)) -
                            (C25941 * cnst357)) -
                           (C25951 * cnst844);
    const double C21993 = cnst850 + C26091;
    const double C23234 = C21993 * cnst0;
    const double C22026 =
        (C23246 - (((C20289 * be) + (C22759 * C23160)) * cnst4)) -
        (C25947 * C23234);
    const double C23244 = C22026 * cnst0;
    const double cnst852 = C20404 * be;
    const double C22272 = cnst59 + C20673;
    const double cnst860 = (C25875 * C25943) * cnst156;
    const double C26017 = C25947 * cnst860;
    const double C25686 =
        ((C26054 - ((C25583 * C23111) * cnst2)) - C26055) - (C25951 * C26017);
    const double cnst867 = (C25686 * C23293) * cnst19;
    const double cnst873 = (((C25977 * C23356) - ((C25108 * C23111) * cnst2)) -
                            (C25941 * cnst183)) -
                           (C25951 * cnst867);
    const double C25260 = cnst873 + C26093;
    const double C26015 = (C25260 * C23293) * cnst19;
    const double C22731 = -(((C21993 * C23108) * cnst2) + (C25949 * C26015));
    const double C23264 = C22731 * p;
    const double C22305 =
        (C23268 - ((cnst852 + (C22272 * C23160)) * cnst4)) - (C23264 * cnst4);
    const double C21766 =
        -(((C19888 * C23111) * cnst2) + ((C23545 * C26566) * cnst56));
    const double cnst885 = C21766 * be;
    const double C22613 =
        ((C26033 - ((C21897 * C23111) * cnst2)) - C26034) - (C25951 * C26014);
    const double C26092 = (C21993 - C26015) * cnst157;
    const double C26094 = (C25583 - C26017) * cnst157;
    const double cnst901 =
        ((((zAB * C26085) * cnst2) + ((C25951 * C26086) * cnst19)) * C25987) *
        cnst1;
    const double cnst910 =
        ((((zAB * C26083) * cnst2) + ((C25951 * C26084) * cnst19)) * C25987) *
        cnst1;
    const double C25881 =
        ((C26058 - (((-cnst910) * C23111) * cnst2)) - C26059) -
        (((-cnst901) * C25982) * cnst19);
    const double cnst922 =
        (((C25977 * C24904) - ((C25686 * C23111) * cnst2)) - cnst860) -
        ((C25881 * C25982) * cnst19);
    const double C25701 = cnst922 + C26094;
    const double C25390 =
        -(((C25260 * C23108) * cnst2) + ((C25701 * C25981) * cnst19));
    const double C23258 = (C26092 - (((C22731 * C23108) * cnst2) +
                                     ((C25390 * C25981) * cnst19))) *
                          p;
    const double C23277 = C23258 * cnst4;
    const double C23274 =
        (((C23230 - ((cnst885 + (C22613 * C23160)) * cnst4)) - C23277) * p) *
        cnst4;
    gz[6] += 3 * ((C23244 - ((C22305 * C23158) * cnst4)) - C23274);
    const double cnst933 = C20304 * be;
    const double C22181 = cnst141 + C19329;
    const double C22702 = -(((C21993 * C23105) * cnst2) + (C25945 * C26015));
    const double C23263 = C22702 * p;
    const double C22213 =
        (C23269 - ((cnst933 + (C22181 * C23160)) * cnst4)) - (C23263 * cnst4);
    const double C20319 =
        -(((C19723 * C23111) * cnst2) + ((C23408 * C26566) * cnst56));
    const double cnst951 = C20319 * be;
    const double C25186 =
        C26093 - (((C25078 * C23105) * cnst2) + (C25945 * cnst288));
    const double cnst957 = (C25186 * C23293) * cnst19;
    const double C22437 =
        ((C26027 - ((C21802 * C23111) * cnst2)) - C26028) - (C25951 * cnst957);
    const double cnst972 =
        (-(((C25260 * C23105) * cnst2) + ((C25701 * C25979) * cnst19))) *
        C25979;
    const double C23276 =
        ((C26092 - (((C22702 * C23105) * cnst2) + (cnst972 * cnst19))) * p) *
        cnst4;
    const double C23273 =
        (((C23226 - ((cnst951 + (C22437 * C23160)) * cnst4)) - C23276) * p) *
        cnst4;
    gz[18] += 3 * ((C23244 - ((C22213 * C23157) * cnst4)) - C23273);
    const double cnst986 =
        ((-(((C23356 * C23108) * cnst2) + (C25949 * cnst183))) * C26563) *
        cnst56;
    const double C26271 = (-(((C20404 * C23105) * cnst2) + cnst986)) * p;
    const double cnst989 = ((C20216 * C23160) + C26271) * cnst4;
    const double cnst994 = (C25078 - cnst288) * cnst2;
    const double C23737 =
        cnst994 - (((C23490 * C23111) * cnst2) + ((C23927 * C25982) * cnst19));
    const double cnst1003 = (C22362 - cnst133) * cnst2;
    const double C20129 =
        cnst1003 - (((C19329 * C23111) * cnst2) + (C25951 * C25993));
    const double cnst1012 =
        ((-(((C20129 * C23108) * cnst2) + ((C23737 * C25981) * cnst19))) * p) *
        cnst4;
    const double C20738 = (C23259 - ((C21383 * C23160) * cnst4)) - cnst1012;
    const double C23238 = (cnst989 + C20738) * p;
    gz[16] += 3 * (-(((C22213 * C23158) + C23238) * cnst4));
    gz[8] += 3 * (-(((C22305 * C23157) + C23238) * cnst4));
    const double C23123 = (C20515 - C19678) * p;
    gx[16] += 3 * (-(((C19556 * C23158) + C23123) * cnst4));
    const double C23243 =
        (-(((C22759 * C23158) + (C22272 * p)) * cnst4)) * cnst0;
    const double C23270 = (cnst496 + C21383) * p;
    const double C22197 = -(((C22181 * C23158) + C23270) * cnst4);
    const double C26262 = C20231 * p;
    const double C16026 =
        (C23243 - ((C22197 * C23157) * cnst4)) -
        (((-(((C22437 * C23158) + (C23194 - C26262)) * cnst4)) * p) * cnst4);
    gz[15] += 3 * C16026;
    const double C23182 = (C19265 - C19585) * p;
    gy[8] += 3 * (-(((C20985 * C23157) + C23182) * cnst4));
    const double C23271 = C22759 * cnst0;
    const double C23267 = C22272 * cnst4;
    const double C23257 = C22613 * p;
    const double C22289 = (C23271 - (C23158 * C23267)) - (C23257 * cnst4);
    const double C19347 = (C23119 - ((C21383 * C23158) * cnst4)) - C23165;
    const double C23242 = (C19347 - C19474) * p;
    gz[5] += 3 * (-(((C22289 * C23157) + C23242) * cnst4));
    const double C19198 = -(((C19711 * C23160) + (C19524 * p)) * cnst4);
    const double C23125 = C19198 * cnst0;
    const double C23155 = (cnst755 + C22407) * p;
    const double C19461 = -(((C19430 * C23160) + C23155) * cnst4);
    const double C26267 = C21766 * p;
    const double C23118 =
        (-(((C19892 * C23160) + (C23248 - C26267)) * cnst4)) * p;
    gx[1] += 3 * ((C23125 - ((C19461 * C23158) * cnst4)) - (C23118 * cnst4));
    const double C20657 = -(((C21248 * C23160) + (C20952 * p)) * cnst4);
    const double C23183 = C20657 * cnst0;
    const double C23214 = (cnst587 + C22540) * p;
    const double C20801 = -(((C20770 * C23160) + C23214) * cnst4);
    const double C26265 = C20319 * p;
    const double C23173 =
        (-(((C21087 * C23160) + (C23248 - C26265)) * cnst4)) * p;
    gy[3] += 3 * ((C23183 - ((C20801 * C23157) * cnst4)) - (C23173 * cnst4));
    const double C23201 = C21294 * p;
    const double C20969 =
        (C23268 - ((cnst852 + (C20952 * C23158)) * cnst4)) - (C23201 * cnst4);
    const double cnst1081 = ((C20304 * C23158) + C26271) * cnst4;
    gy[5] += 3 * (-(((C20969 * C23157) + ((cnst1081 + C21947) * p)) * cnst4));
    const double C23241 = C22181 * cnst0;
    const double C15286 =
        (C23241 - ((C22197 * C23158) * cnst4)) - (C23242 * cnst4);
    const double C23266 = C22181 * cnst4;
    const double C23249 = C22437 * p;
    const double cnst1098 =
        ((-(((C22759 * C23157) + (C22181 * p)) * cnst4)) * cnst0) -
        ((((C23271 - (C23157 * C23266)) - (C23249 * cnst4)) * C23157) * cnst4);
    const double cnst1108 = (C26094 - (((C25626 * C23105) * cnst2) +
                                       ((C25822 * C25979) * cnst19))) *
                            C25979;
    const double C25201 =
        cnst994 - (((C25186 * C23105) * cnst2) + (cnst1108 * cnst19));
    const double C23876 =
        C26577 - (((C23860 * C23105) * cnst2) + ((C24061 * C26563) * cnst56));
    const double C25991 = (cnst284 - (((C23408 * C23105) * cnst2) +
                                      ((C23876 * C26563) * cnst56))) *
                          C25943;
    const double C26030 = C25991 * cnst156;
    const double C19739 =
        cnst149 - (((C19723 * C23105) * cnst2) + ((C23408 * C26563) * cnst56));
    const double C26029 = C25977 * C19739;
    const double C22377 =
        cnst1003 - (((C21802 * C23105) * cnst2) + (C25945 * cnst957));
    const double C22510 = ((C26029 - ((C22377 * C23111) * cnst2)) - C26030) -
                          ((C25201 * C25982) * cnst19);
    const double C23254 = C22510 * p;
    const double cnst1140 =
        (((C23266 - ((C22437 * C23157) * cnst4)) - (C23254 * cnst4)) * p) *
        cnst4;
    const double C14916 = (cnst1098 + C23241) - cnst1140;
    gz[19] += (1.5 * C14916) - (1.5 * C15286);
    const double cnst1142 = std::sqrt(3);
    const double C20546 = -(((C21042 * C23160) + C23251) * cnst4);
    const double C23184 = C20546 * cnst0;
    const double C23179 = C20738 * p;
    const double cnst1151 =
        cnst1142 *
        (((C23184 - ((C20893 * C23160) * cnst4)) + C23237) - (C23179 * cnst4));
    const double cnst1152 = 0.5 * cnst1142;
    const double cnst1155 = (cnst1152 * C13066) + (cnst1152 * C12696);
    gy[17] += cnst1151 - cnst1155;
    gx[7] += cnst1151 - cnst1155;
    gz[2] += cnst1151 - cnst1155;
    const double cnst1160 = (C22568 - cnst84) * cnst2;
    const double C22583 =
        cnst1160 - (((C21897 * C23108) * cnst2) + (C25949 * C26014));
    const double C21915 =
        (cnst49 - ((C21897 * C23158) * cnst4)) - ((C22583 * p) * cnst4);
    const double C9366 = -(((C21915 * C23157) + C23232) * cnst4);
    const double C21818 = -(((C21802 * C23158) + C23247) * cnst4);
    const double C7146 =
        ((C21850 * cnst4) - ((C21818 * C23157) * cnst4)) -
        (((-(((C22377 * C23158) + C23252) * cnst4)) * p) * cnst4);
    gz[20] += (1.5 * C7146) - (1.5 * C9366);
    const double C23245 = C22272 * cnst0;
    const double cnst1189 =
        C23245 - (((-(((C22272 * C23157) + C23270) * cnst4)) * C23157) * cnst4);
    const double C19423 =
        (C26275 - ((C20216 * C23157) * cnst4)) - (C26262 * cnst4);
    const double C20675 = (C23178 - ((C21383 * C23157) * cnst4)) - C23220;
    const double C17136 = cnst1189 - (((C20675 - C19423) * p) * cnst4);
    const double cnst1208 = (C25093 - cnst390) * cnst2;
    const double cnst1214 = (C26094 - (((C25656 * C23108) * cnst2) +
                                       ((C25851 * C25981) * cnst19))) *
                            C25981;
    const double C25361 =
        cnst1208 - (((C25230 * C23108) * cnst2) + (cnst1214 * cnst19));
    const double C25995 = (cnst217 - (((C23545 * C23108) * cnst2) +
                                      ((C23892 * C26565) * cnst56))) *
                          C25943;
    const double C26036 = C25995 * cnst156;
    const double C21274 =
        cnst68 - (((C19888 * C23108) * cnst2) + ((C23545 * C26565) * cnst56));
    const double C26035 = C25977 * C21274;
    const double C22687 = ((C26035 - ((C22583 * C23111) * cnst2)) - C26036) -
                          ((C25361 * C25982) * cnst19);
    const double C23262 = C22687 * p;
    const double cnst1237 =
        (((C23267 - ((C22613 * C23158) * cnst4)) - (C23262 * cnst4)) * p) *
        cnst4;
    const double C17506 =
        ((C23243 - ((C22289 * C23158) * cnst4)) + C23245) - cnst1237;
    gz[9] += (1.5 * C17136) - (1.5 * C17506);
    const double cnst1239 = (-cnst989) * be;
    const double C24065 = ((C26058 - ((C24049 * C23105) * cnst2)) - C26059) -
                          ((C24146 * C25979) * cnst19);
    const double cnst1258 =
        (((C25977 * C23860) - ((C23864 * C23105) * cnst2)) - cnst228) -
        ((C24065 * C25979) * cnst19);
    const double C23880 = cnst1258 + C26082;
    const double cnst1264 =
        (-(((C23412 * C23111) * cnst2) + ((C23880 * C25982) * cnst19))) *
        C25981;
    const double C23140 =
        (-(((C19788 * C23108) * cnst2) + (cnst1264 * cnst19))) * p;
    const double C23114 = (-(((C19758 * C23160) + C23140) * cnst4)) * p;
    gx[3] += 3 * ((C23184 - ((cnst1239 + (C19461 * C23157)) * cnst4)) -
                  (C23114 * cnst4));
    const double C19540 = -(((C19524 * C23158) + C23155) * cnst4);
    const double C15780 =
        (cnst421 - ((((-cnst1081) * be) + (C19540 * C23157)) * cnst4)) -
        (((-(((C19788 * C23158) + C23140) * cnst4)) * p) * cnst4);
    gx[15] += 3 * C15780;
    const double cnst1295 =
        (-(((C24350 * C23111) * cnst2) + ((C24793 * C25982) * cnst19))) *
        C25979;
    const double cnst1300 =
        (C21220 * C23160) +
        ((-(((C21294 * C23105) * cnst2) + (cnst1295 * cnst19))) * p);
    const double C23177 = (-(cnst1300 * cnst4)) * p;
    gy[1] += 3 * ((C23184 - ((cnst1239 + (C20801 * C23158)) * cnst4)) -
                  (C23177 * cnst4));
    const double C22598 = (3 * cnst393) - (((C22583 * C23108) * cnst2) +
                                           ((C25361 * C25981) * cnst19));
    const double cnst1320 = (((3 * C23230) - ((C22583 * C23158) * cnst4)) -
                             ((C22598 * p) * cnst4)) *
                            p;
    const double C8626 =
        (((C21914 * cnst4) - ((C21915 * C23158) * cnst4)) + C23230) -
        (cnst1320 * cnst4);
    const double cnst1328 =
        C23230 - (((-(((C21897 * C23157) + C23256) * cnst4)) * C23157) * cnst4);
    const double C21899 = (C23230 - ((C22540 * C23157) * cnst4)) - C23275;
    const double C8256 = cnst1328 - ((C21899 * p) * cnst4);
    const double C6406 = (C23226 - ((C21818 * C23158) * cnst4)) - C23272;
    const double cnst1342 =
        ((C23246 - (C23157 * cnst299)) - (C25947 * C23226)) * cnst4;
    const double cnst1348 =
        ((cnst299 - ((C21802 * C23157) * cnst4)) - ((C22377 * p) * cnst4)) *
        C23157;
    const double C22392 =
        ((3 * (C21802 - cnst957)) * cnst157) -
        (((C22377 * C23105) * cnst2) + ((C25201 * C25979) * cnst19));
    const double cnst1366 = (((3 * C23226) - ((C22377 * C23157) * cnst4)) -
                             ((C22392 * p) * cnst4)) *
                            p;
    const double C6036 =
        ((cnst1342 - (cnst1348 * cnst4)) + C23226) - (cnst1366 * cnst4);
    gz[24] +=
        (((0.75 * C6036) - (0.75 * C6406)) - (0.75 * C8256)) + (0.75 * C8626);
    const double cnst1371 = C19888 * be;
    const double C21931 = -(((cnst1371 + (C21897 * C23160)) + C23257) * cnst4);
    const double C9736 = -(((C21931 * C23157) + C23116) * cnst4);
    const double cnst1380 = C19362 * cnst4;
    const double cnst1381 = C19723 * be;
    const double C21834 = -(((cnst1381 + (C21802 * C23160)) + C23249) * cnst4);
    const double cnst1389 = C19739 * be;
    const double C7516 =
        (cnst1380 - ((C21834 * C23157) * cnst4)) -
        (((-(((cnst1389 + (C22377 * C23160)) + C23254) * cnst4)) * p) * cnst4);
    gz[23] += (1.5 * C7516) - (1.5 * C9736);
    const double C7886 = -(((C21834 * C23158) + C23172) * cnst4);
    const double cnst1401 = C20706 * cnst4;
    const double cnst1405 = C21274 * be;
    const double C10106 =
        (cnst1401 - ((C21931 * C23158) * cnst4)) -
        (((-(((cnst1405 + (C22583 * C23160)) + C23262) * cnst4)) * p) * cnst4);
    gz[21] += (1.5 * C7886) - (1.5 * C10106);
    const double C23122 = C19430 * cnst0;
    const double C19181 = -(((C19711 * C23158) + (C19430 * p)) * cnst4);
    const double C19996 = ((C26035 - ((C19936 * C23105) * cnst2)) - C26036) -
                          ((C23591 * C25979) * cnst19);
    const double C23117 =
        ((C23144 - ((C19892 * C23158) * cnst4)) - ((C19996 * p) * cnst4)) * p;
    const double C12820 =
        (((C19181 * cnst0) - ((C19446 * C23158) * cnst4)) + C23122) -
        (C23117 * cnst4);
    const double cnst1437 =
        ((C23190 - (C23157 * cnst488)) - (C25947 * C23170)) * cnst4;
    const double C23132 = C19758 * p;
    const double cnst1445 =
        ((C23213 - ((cnst662 + (C19430 * C23157)) * cnst4)) -
         (C23132 * cnst4)) *
        C23157;
    const double cnst1461 = ((C25977 * C23408) - ((C23412 * C23105) * cnst2)) -
                            ((C23876 * C25943) * cnst156);
    const double C23428 = (cnst1461 - ((C23880 * C25979) * cnst19)) +
                          ((C23298 - cnst553) * cnst2);
    const double C19727 = (((C26027 - ((C19132 * C23105) * cnst2)) - C26028) -
                           (C25945 * cnst563)) +
                          ((C19711 - cnst536) * cnst2);
    const double C23137 =
        (-(((C19727 * C23108) * cnst2) + ((C23428 * C25981) * cnst19))) * p;
    const double cnst1477 =
        ((C23144 - ((cnst703 + (C19758 * C23157)) * cnst4)) -
         (C23137 * cnst4)) *
        p;
    const double C12450 =
        (((0.5 * cnst1437) - (((C19423 * be) + cnst1445) * cnst4)) + C23122) -
        (cnst1477 * cnst4);
    gx[4] += (1.5 * C12450) - (1.5 * C12820);
    const double C23126 = C19524 * cnst0;
    const double C26277 = C20289 * cnst0;
    const double C19663 =
        (C26277 - ((C20404 * C23158) * cnst4)) - (C26267 * cnst4);
    const double C15040 = (C23126 - ((C19540 * C23158) * cnst4)) -
                          (((C21819 - C19663) * p) * cnst4);
    const double C19518 =
        (C26277 - ((C20304 * C23157) * cnst4)) - (C26265 * cnst4);
    const double C23134 = C19788 * p;
    const double cnst1500 =
        ((C23269 - ((cnst933 + (C19524 * C23157)) * cnst4)) -
         (C23134 * cnst4)) *
        C23157;
    const double C23139 =
        (-(((C19727 * C23111) * cnst2) + ((C23428 * C25982) * cnst19))) * p;
    const double cnst1515 =
        ((C23151 - ((cnst951 + (C19788 * C23157)) * cnst4)) -
         (C23139 * cnst4)) *
        p;
    const double C14670 =
        (((0.5 * cnst1342) - (((C19518 * be) + cnst1500) * cnst4)) + C23126) -
        (cnst1515 * cnst4);
    gx[19] += (1.5 * C14670) - (1.5 * C15040);
    const double C23181 = C20770 * cnst0;
    const double C23203 = C20770 * cnst4;
    const double C23191 = C21087 * p;
    const double cnst1527 =
        ((-(((C21248 * C23157) + (C20770 * p)) * cnst4)) * cnst0) -
        ((((C23212 - (C23157 * C23203)) - (C23191 * cnst4)) * C23157) * cnst4);
    const double C21161 = ((C26029 - ((C21057 * C23108) * cnst2)) - C26030) -
                          ((C24321 * C25981) * cnst19);
    const double C23196 = C21161 * p;
    const double cnst1540 =
        (((C23203 - ((C21087 * C23157) * cnst4)) - (C23196 * cnst4)) * p) *
        cnst4;
    const double C12573 = (cnst1527 + C23181) - cnst1540;
    const double cnst1547 = C19904 * be;
    const double cnst1560 = ((C26049 - ((C24350 * C23108) * cnst2)) - C26050) -
                            ((C24793 * C25981) * cnst19);
    const double C24482 = cnst1560 + ((C24213 - cnst675) * cnst2);
    const double C21263 = (((C26033 - ((C20577 * C23108) * cnst2)) - C26034) -
                           (C25949 * C26008)) +
                          ((C21248 - cnst653) * cnst2);
    const double cnst1575 =
        ((-(((C21263 * C23105) * cnst2) + ((C24482 * C25979) * cnst19))) * p) *
        cnst4;
    const double C23176 =
        ((C23203 - ((cnst1547 + (C21220 * C23158)) * cnst4)) - cnst1575) * p;
    const double C12943 =
        ((cnst492 - ((cnst510 + (C20786 * C23158)) * cnst4)) + C23181) -
        (C23176 * cnst4);
    gy[4] += (1.5 * C12573) - (1.5 * C12943);
    const double C23189 = C20952 * cnst0;
    const double cnst1583 =
        C23189 - (((-(((C20952 * C23157) + C23214) * cnst4)) * C23157) * cnst4);
    const double C17013 = cnst1583 - (((C21899 - C19518) * p) * cnst4);
    const double C23206 =
        (-(((C21263 * C23111) * cnst2) + ((C24482 * C25982) * cnst19))) * p;
    const double cnst1603 =
        ((C23211 - ((cnst885 + (C21294 * C23158)) * cnst4)) -
         (C23206 * cnst4)) *
        p;
    const double C17383 =
        ((cnst365 - (((C19663 * be) + (C20969 * C23158)) * cnst4)) + C23189) -
        (cnst1603 * cnst4);
    gy[9] += (1.5 * C17013) - (1.5 * C17383);
    const double cnst1614 = C20068 * be;
    const double cnst1627 = ((C26051 - ((C25260 * C23111) * cnst2)) - C26052) -
                            ((C25701 * C25982) * cnst19);
    const double C25504 = cnst1627 + ((C25108 - cnst867) * cnst2);
    const double C22774 = (((C26037 - ((C21993 * C23111) * cnst2)) - C26038) -
                           (C25951 * C26015)) +
                          ((C22759 - cnst844) * cnst2);
    const double cnst1642 =
        ((-(((C22774 * C23105) * cnst2) + ((C25504 * C25979) * cnst19))) * p) *
        cnst4;
    const double C23235 =
        ((C23266 - ((cnst1614 + (C22702 * C23160)) * cnst4)) - cnst1642) * p;
    const double C15656 =
        ((C23129 - ((cnst601 + (C22213 * C23160)) * cnst4)) + C23241) -
        (C23235 * cnst4);
    gz[17] += (cnst1142 * C15656) - ((cnst1152 * C15286) + (cnst1152 * C14916));
    const double cnst1653 = C21423 * be;
    const double cnst1664 =
        ((-(((C22774 * C23108) * cnst2) + ((C25504 * C25981) * cnst19))) * p) *
        cnst4;
    const double C23236 =
        ((C23267 - ((cnst1653 + (C22731 * C23160)) * cnst4)) - cnst1664) * p;
    const double C17876 =
        ((C23188 - ((cnst765 + (C22305 * C23160)) * cnst4)) + C23245) -
        (C23236 * cnst4);
    gz[7] += (cnst1142 * C17876) - ((cnst1152 * C17506) + (cnst1152 * C17136));
    const double cnst1667 = C20546 * cnst4;
    const double C19264 = -(((C19230 * C23160) + C23256) * cnst4);
    const double C9860 =
        (cnst1667 - ((C19264 * C23158) * cnst4)) -
        (((-(((C19936 * C23160) + cnst447) * cnst4)) * p) * cnst4);
    const double C19164 = -(((C19132 * C23160) + C23134) * cnst4);
    const double C7640 = -(((C19164 * C23158) + C23114) * cnst4);
    gx[21] += (1.5 * C7640) - (1.5 * C9860);
    const double C20514 = -(((C20482 * C23160) + C23247) * cnst4);
    const double C7393 =
        (cnst1667 - ((C20514 * C23157) * cnst4)) -
        (((-(((C21057 * C23160) + C23252) * cnst4)) * p) * cnst4);
    const double C20611 = -(((C20577 * C23160) + C23201) * cnst4);
    const double C9613 = -(((C20611 * C23157) + C23177) * cnst4);
    gy[23] += (1.5 * C7393) - (1.5 * C9613);
    const double C22010 = -(((C21993 * C23158) + C23264) * cnst4);
    const double cnst1719 =
        (C22702 * C23158) +
        ((-(((C22731 * C23105) * cnst2) + ((C25390 * C25979) * cnst19))) * p);
    const double cnst1724 =
        cnst1142 *
        (-(((C22010 * C23157) + ((-(cnst1719 * cnst4)) * p)) * cnst4));
    gz[10] += cnst1724 - ((cnst1152 * C9366) + (cnst1152 * C7146));
    const double C19277 = ((C20201 * cnst4) - ((C19888 * C23158) * cnst4)) -
                          ((C21274 * p) * cnst4);
    const double cnst1731 = C19277 * be;
    const double C19248 =
        (cnst488 - ((C19230 * C23158) * cnst4)) - ((C19936 * p) * cnst4);
    const double C9120 = -(((cnst1731 + (C19248 * C23157)) + C23117) * cnst4);
    const double cnst1746 = (-(((C19723 * C23158) + C26262) * cnst4)) * be;
    const double C19148 = -(((C19132 * C23158) + C23132) * cnst4);
    const double C6900 =
        ((C19181 * cnst4) - ((cnst1746 + (C19148 * C23157)) * cnst4)) -
        (((-(((C19727 * C23158) + C23137) * cnst4)) * p) * cnst4);
    gx[20] += (1.5 * C6900) - (1.5 * C9120);
    gx[2] += (cnst1142 *
              ((C23122 - ((C19461 * C23160) * cnst4)) - (C23123 * cnst4))) -
             ((cnst1152 * C12820) + (cnst1152 * C12450));
    const double cnst1771 = (-(((C19888 * C23160) + C26267) * cnst4)) * be;
    const double C9490 = -(((cnst1771 + (C19264 * C23157)) + C23118) * cnst4);
    const double cnst1781 = (-(((C19723 * C23160) + C26265) * cnst4)) * be;
    const double C7270 =
        ((C19198 * cnst4) - ((cnst1781 + (C19164 * C23157)) * cnst4)) -
        (((-(((C19727 * C23160) + C23139) * cnst4)) * p) * cnst4);
    gx[23] += (1.5 * C7270) - (1.5 * C9490);
    const double C25998 = (cnst380 - (((C23677 * C23111) * cnst2) +
                                      ((C23923 * C26566) * cnst56))) *
                          C25943;
    const double C26042 = C25998 * cnst156;
    const double C22784 =
        cnst359 - (((C20052 * C23111) * cnst2) + ((C23677 * C26566) * cnst56));
    const double C26041 = C25977 * C22784;
    const double C20174 = ((C26041 - ((C20129 * C23105) * cnst2)) - C26042) -
                          ((C23737 * C25979) * cnst19);
    const double C23120 =
        ((C23151 - ((C20056 * C23160) * cnst4)) - ((C20174 * p) * cnst4)) * p;
    const double cnst1818 =
        cnst1142 *
        (((C23125 - ((C19556 * C23160) * cnst4)) + C23126) - (C23120 * cnst4));
    gx[17] += cnst1818 - ((cnst1152 * C15040) + (cnst1152 * C14670));
    const double cnst1822 = C19247 * cnst4;
    const double C20498 = -(((cnst1381 + (C20482 * C23158)) + C23191) * cnst4);
    const double C7023 =
        (cnst1822 - ((C20498 * C23157) * cnst4)) -
        (((-(((cnst1389 + (C21057 * C23158)) + C23196) * cnst4)) * p) * cnst4);
    const double C20595 =
        ((C21248 * cnst4) - ((cnst1371 + (C20577 * C23158)) * cnst4)) -
        ((C21263 * p) * cnst4);
    const double C9243 = -(((C20595 * C23157) + C23176) * cnst4);
    gy[20] += (1.5 * C7023) - (1.5 * C9243);
    gy[2] += (cnst1142 *
              ((C23181 - ((C20801 * C23160) * cnst4)) - (C23182 * cnst4))) -
             ((cnst1152 * C12943) + (cnst1152 * C12573));
    const double C7763 = -(((cnst1781 + (C20514 * C23158)) + C23173) * cnst4);
    const double C9983 =
        ((C20657 * cnst4) - ((cnst1771 + (C20611 * C23158)) * cnst4)) -
        (((-(((C21263 * C23160) + C23206) * cnst4)) * p) * cnst4);
    gy[21] += (1.5 * C7763) - (1.5 * C9983);
    const double C24625 =
        cnst1208 - (((C24380 * C23111) * cnst2) + ((C24823 * C25982) * cnst19));
    const double C21456 =
        cnst1160 - (((C20673 * C23111) * cnst2) + (C25951 * C26009));
    const double C21516 = ((C26041 - ((C21456 * C23108) * cnst2)) - C26042) -
                          ((C24625 * C25981) * cnst19);
    const double C23180 =
        ((C23211 - ((C21412 * C23160) * cnst4)) - ((C21516 * p) * cnst4)) * p;
    const double cnst1897 =
        cnst1142 *
        (((C23183 - ((C20985 * C23160) * cnst4)) + C23189) - (C23180 * cnst4));
    gy[7] += cnst1897 - ((cnst1152 * C17383) + (cnst1152 * C17013));
    const double cnst1905 = C20052 * be;
    const double C22027 =
        ((C22759 * cnst4) - ((cnst1905 + (C21993 * C23160)) * cnst4)) -
        ((C22774 * p) * cnst4);
    gz[13] += (cnst1142 * (-(((C22027 * C23157) + C23235) * cnst4))) -
              ((cnst1152 * C9736) + (cnst1152 * C7516));
    gz[11] += (cnst1142 * (-(((C22027 * C23158) + C23236) * cnst4))) -
              ((cnst1152 * C10106) + (cnst1152 * C7886));
    const double C10846 =
        (C23234 - ((C22010 * C23158) * cnst4)) -
        ((((C23234 - ((C22731 * C23158) * cnst4)) - C23277) * p) * cnst4);
    const double cnst1937 =
        C23234 - (((-(((C21993 * C23157) + C23263) * cnst4)) * C23157) * cnst4);
    const double C10476 =
        cnst1937 -
        ((((C23234 - ((C22702 * C23157) * cnst4)) - C23276) * p) * cnst4);
    const double cnst1944 = 0.25 * cnst1142;
    const double cnst1945 = cnst1944 * C8626;
    const double cnst1946 = cnst1944 * C8256;
    const double cnst1947 = cnst1944 * C6406;
    const double cnst1948 = cnst1944 * C6036;
    gz[14] += ((((cnst1947 - cnst1948) - cnst1946) + cnst1945) +
               (cnst1152 * C10476)) -
              (cnst1152 * C10846);
    const double C19363 =
        (cnst299 - ((C19329 * C23160) * cnst4)) - ((C20129 * p) * cnst4);
    gx[11] += (cnst1142 * (-(((C19363 * C23158) + C23179) * cnst4))) -
              ((cnst1152 * C9860) + (cnst1152 * C7640));
    const double C20707 =
        (cnst49 - ((C20673 * C23160) * cnst4)) - ((C21456 * p) * cnst4);
    gy[13] += (cnst1142 * (-(((C20707 * C23157) + C23179) * cnst4))) -
              ((cnst1152 * C9613) + (cnst1152 * C7393));
    const double C8996 =
        (C23230 - ((cnst1771 + (C21931 * C23160)) * cnst4)) - C23274;
    const double C6776 =
        (C23226 - ((cnst1781 + (C21834 * C23160)) * cnst4)) - C23273;
    gz[22] +=
        ((((cnst1152 * C6776) - (cnst1947 + cnst1948)) + cnst1946) + cnst1945) -
        (cnst1152 * C8996);
    const double cnst1994 = (-(((C20052 * C23158) + C26269) * cnst4)) * be;
    const double C19346 = -(((C19329 * C23158) + C23207) * cnst4);
    const double cnst2004 =
        (cnst1994 + (C19346 * C23157)) +
        ((-(((C20056 * C23158) + (C23194 - C26269)) * cnst4)) * p);
    gx[10] += (cnst1142 * (-(cnst2004 * cnst4))) -
              ((cnst1152 * C9120) + (cnst1152 * C6900));
    const double C19392 = ((C20289 * cnst4) - ((C20052 * C23160) * cnst4)) -
                          ((C22784 * p) * cnst4);
    const double cnst2016 = C19392 * be;
    gx[13] +=
        (cnst1142 * (-(((cnst2016 + (C19363 * C23157)) + C23120) * cnst4))) -
        ((cnst1152 * C9490) + (cnst1152 * C7270));
    const double C20690 = -(((cnst1905 + (C20673 * C23158)) + C23208) * cnst4);
    const double cnst2030 = C19347 * p;
    gy[10] += (cnst1142 * (-(((C20690 * C23157) + cnst2030) * cnst4))) -
              ((cnst1152 * C9243) + (cnst1152 * C7023));
    gy[11] +=
        (cnst1142 * (-(((cnst2016 + (C20707 * C23158)) + C23180) * cnst4))) -
        ((cnst1152 * C9983) + (cnst1152 * C7763));
    const double cnst2050 =
        C23174 - (((-(((C20577 * C23157) + C23200) * cnst4)) * C23157) * cnst4);
    const double C8133 =
        cnst2050 -
        ((((C23174 - ((C21220 * C23157) * cnst4)) - C23219) * p) * cnst4);
    const double cnst2062 =
        ((cnst488 - ((C20482 * C23157) * cnst4)) - ((C21057 * p) * cnst4)) *
        C23157;
    const double C21072 =
        ((3 * (C20482 - cnst236)) * cnst157) -
        (((C21057 * C23105) * cnst2) + ((C24321 * C25979) * cnst19));
    const double cnst2080 = (((3 * C23170) - ((C21057 * C23157) * cnst4)) -
                             ((C21072 * p) * cnst4)) *
                            p;
    const double C5913 =
        ((cnst1437 - (cnst2062 * cnst4)) + C23170) - (cnst2080 * cnst4);
    const double C6283 =
        (C23170 - ((cnst1746 + (C20498 * C23158)) * cnst4)) - C23216;
    const double cnst2108 = ((C26035 - ((C21263 * C23108) * cnst2)) - C26036) -
                            ((C24482 * C25981) * cnst19);
    const double C20596 =
        ((3 * C23174) - ((cnst1405 + (C21263 * C23158)) * cnst4)) -
        (((cnst2108 + (3 * cnst713)) * p) * cnst4);
    const double C8503 =
        (((C20594 * cnst4) - ((cnst1731 + (C20595 * C23158)) * cnst4)) +
         C23174) -
        ((C20596 * p) * cnst4);
    gy[24] +=
        (((0.75 * C5913) - (0.75 * C6283)) - (0.75 * C8133)) + (0.75 * C8503);
    const double C8873 = (C23174 - ((C20611 * C23160) * cnst4)) - C23218;
    const double cnst2118 = cnst1944 * C8133;
    const double C6653 = (C23170 - ((C20514 * C23160) * cnst4)) - C23217;
    const double cnst2123 = cnst1944 * C5913;
    const double cnst2124 = cnst1944 * C6283;
    const double cnst2128 = cnst1944 * C8503;
    gy[22] +=
        ((((cnst1152 * C6653) - (cnst2124 + cnst2123)) + cnst2118) + cnst2128) -
        (cnst1152 * C8873);
    const double C19951 = (3 * cnst569) - (((C19936 * C23108) * cnst2) +
                                           ((C23591 * C25981) * cnst19));
    const double cnst2146 = (((3 * C23115) - ((C19936 * C23158) * cnst4)) -
                             ((C19951 * p) * cnst4)) *
                            p;
    const double C8380 = ((cnst1822 - ((C19248 * C23158) * cnst4)) + C23115) -
                         (cnst2146 * cnst4);
    const double cnst2158 =
        ((-(((C19888 * C23157) + C26266) * cnst4)) * be) +
        ((-(((cnst1371 + (C19230 * C23157)) + C23141) * cnst4)) * C23157);
    const double cnst2166 =
        (((C23115 - ((cnst1547 + (C19892 * C23157)) * cnst4)) - C23163) * p) *
        cnst4;
    const double C8010 = (C23115 - (cnst2158 * cnst4)) - cnst2166;
    const double C6160 = (C23107 - ((C19148 * C23158) * cnst4)) - C23159;
    const double C19130 =
        (C23131 - (((C19706 * be) + (C19711 * C23157)) * cnst4)) -
        (C25947 * C23107);
    const double C19126 = ((C19706 * cnst4) - ((C19723 * C23157) * cnst4)) -
                          ((C19739 * p) * cnst4);
    const double C19131 =
        ((C19711 * cnst4) - ((cnst1381 + (C19132 * C23157)) * cnst4)) -
        ((C19727 * p) * cnst4);
    const double cnst2197 =
        ((C19130 * cnst4) - (((C19126 * be) + (C19131 * C23157)) * cnst4)) +
        C23107;
    const double cnst2212 = ((C26029 - ((C19727 * C23105) * cnst2)) - C26030) -
                            ((C23428 * C25979) * cnst19);
    const double C19133 =
        ((3 * C23107) - ((cnst1389 + (C19727 * C23157)) * cnst4)) -
        (((cnst2212 + ((3 * (C19132 - cnst563)) * cnst157)) * p) * cnst4);
    const double C5791 = cnst2197 - ((C19133 * p) * cnst4);
    gx[24] +=
        (((0.75 * C5791) - (0.75 * C6160)) - (0.75 * C8010)) + (0.75 * C8380);
    const double cnst2229 =
        (((C23178 - ((cnst1653 + (C21412 * C23158)) * cnst4)) - C23221) * p) *
        cnst4;
    const double C10723 =
        (C23178 - ((cnst1994 + (C20690 * C23158)) * cnst4)) - cnst2229;
    const double cnst2236 =
        C23178 - (((-(((C20673 * C23157) + C23207) * cnst4)) * C23157) * cnst4);
    const double C10353 = cnst2236 - ((C20675 * p) * cnst4);
    gy[14] += ((((cnst2124 - cnst2123) - cnst2118) + cnst2128) +
               (cnst1152 * C10353)) -
              (cnst1152 * C10723);
    const double cnst2263 = ((C26041 - ((C22774 * C23111) * cnst2)) - C26042) -
                            ((C25504 * C25982) * cnst19);
    const double C22028 =
        ((3 * C23234) - (((C22784 * be) + (C22774 * C23160)) * cnst4)) -
        (((cnst2263 + (3 * C26092)) * p) * cnst4);
    const double C11216 =
        (((C22026 * cnst4) - ((cnst2016 + (C22027 * C23160)) * cnst4)) +
         C23234) -
        ((C22028 * p) * cnst4);
    const double cnst2279 =
        ((((0.25 * C6036) + (0.25 * C6406)) - (0.5 * C6776)) + (0.25 * C8256)) +
        (0.25 * C8626);
    gz[12] += (((cnst2279 - (0.5 * C8996)) - (0.5 * C10476)) - (0.5 * C10846)) +
              C11216;
    const double C10600 =
        (C23119 - ((C19346 * C23158) * cnst4)) - (cnst2030 * cnst4);
    const double cnst2297 =
        ((-(((C20052 * C23157) + C26268) * cnst4)) * be) +
        ((-(((cnst1905 + (C19329 * C23157)) + C23148) * cnst4)) * C23157);
    const double cnst2305 =
        (((C23119 - ((cnst1614 + (C20056 * C23157)) * cnst4)) - C23164) * p) *
        cnst4;
    const double C10230 = (C23119 - (cnst2297 * cnst4)) - cnst2305;
    const double cnst2307 = cnst1944 * C8380;
    const double cnst2308 = cnst1944 * C8010;
    const double cnst2309 = cnst1944 * C6160;
    const double cnst2310 = cnst1944 * C5791;
    gx[14] += ((((cnst2309 - cnst2310) - cnst2308) + cnst2307) +
               (cnst1152 * C10230)) -
              (cnst1152 * C10600);
    const double C8750 = (C23115 - ((C19264 * C23160) * cnst4)) - C23162;
    const double C6530 = (C23107 - ((C19164 * C23160) * cnst4)) - C23161;
    gx[22] +=
        ((((cnst1152 * C6530) - (cnst2309 + cnst2310)) + cnst2308) + cnst2307) -
        (cnst1152 * C8750);
    const double C21471 = (3 * C26088) - (((C21456 * C23111) * cnst2) +
                                          ((C24625 * C25982) * cnst19));
    const double cnst2343 = (((3 * C23178) - ((C21456 * C23160) * cnst4)) -
                             ((C21471 * p) * cnst4)) *
                            p;
    const double cnst2356 =
        ((((0.25 * C5913) + (0.25 * C6283)) - (0.5 * C6653)) + (0.25 * C8133)) +
        (0.25 * C8503);
    gy[12] += (((cnst2356 - (0.5 * C8873)) - (0.5 * C10353)) - (0.5 * C10723)) +
              (((cnst1401 - ((C20707 * C23160) * cnst4)) + C23178) -
               (cnst2343 * cnst4));
    const double C20144 = (3 * C26076) - (((C20129 * C23111) * cnst2) +
                                          ((C23737 * C25982) * cnst19));
    const double cnst2376 = (((3 * C23119) - ((C20129 * C23160) * cnst4)) -
                             ((C20144 * p) * cnst4)) *
                            p;
    const double cnst2389 =
        ((((0.25 * C5791) + (0.25 * C6160)) - (0.5 * C6530)) + (0.25 * C8010)) +
        (0.25 * C8380);
    gx[12] += (((cnst2389 - (0.5 * C8750)) - (0.5 * C10230)) - (0.5 * C10600)) +
              (((cnst1380 - ((C19363 * C23160) * cnst4)) + C23119) -
               (cnst2376 * cnst4));
}
