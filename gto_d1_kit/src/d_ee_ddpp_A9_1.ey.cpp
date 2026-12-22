/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2121_1_1(const double ae,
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
                           double* const t,
                           double* const gx,
                           double* const gy,
                           double* const gz)
{
    const double zCD = zC - zD;
    const double zAB = zA - zB;
    const double q = ce + de;
    const double cnst0 = 1 / (2 * q);
    const double p = ae + be;
    const double C393226 = p * q;
    const double C393227 = p + q;
    const double cnst1 = 1 / (C393226 * (std::sqrt(C393227)));
    const double C400758 = std::pow(Pi, 2.5);
    const double C400838 = 4 * C400758;
    const double cnst2 = 1 / p;
    const double yAB = yA - yB;
    const double C400753 = bs[0];
    const double cnst4 = 1 / q;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst10 =
        -(((ce * de) * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst10);
    const double C400754 = ae * be;
    const double xAB = xA - xB;
    const double kab = std::exp(
        (-((C400754 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C400951 = kcd * (kab * C400754);
    const double C401091 = C400753 * C400951;
    const double C400757 = C393227 * p;
    const double cnst19 = 1 / C400757;
    const double C400749 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double C400755 = bs[1];
    const double C400837 = kcd * (kab * C393226);
    const double C401092 = (C400755 * C400837) * ae;
    const double cnst30 =
        ((((yAB * C401091) * cnst2) + ((C400749 * C401092) * cnst19)) *
         C400838) *
        cnst1;
    const double C382075 = -cnst30;
    const double C392715 = C382075 * cnst0;
    const double C392230 = be * zAB;
    const double C392480 = C392230 + (de * zCD);
    const double C400751 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C400827 = C400751 * C393226;
    const double C401101 = C400755 * C400951;
    const double C400768 = bs[2];
    const double C401102 = (C400768 * C400837) * ae;
    const double cnst43 =
        ((((yAB * C401101) * cnst2) + ((C400749 * C401102) * cnst19)) *
         C400838) *
        cnst1;
    const double C395789 = -cnst43;
    const double C389500 =
        -(((C382075 * C392230) * cnst2) + ((C395789 * C400827) * cnst19));
    const double cnst49 = C389500 * cnst4;
    const double C400747 = 2 * p;
    const double C392226 = be * yAB;
    const double cnst52 = 2 * ((C400758 * kab) * kcd);
    const double C377390 = (cnst52 * C400753) * cnst1;
    const double cnst56 = 1 / C393227;
    const double C393482 = (cnst52 * C400755) * cnst1;
    const double C404240 = (C393482 * q) * cnst56;
    const double cnst59 = ((C377390 * C392226) * cnst2) + (C400749 * C404240);
    const double C377216 = -cnst59;
    const double C394492 = (cnst52 * C400768) * cnst1;
    const double C404250 = (C394492 * q) * cnst56;
    const double C393406 =
        -(((C393482 * C392226) * cnst2) + (C400749 * C404250));
    const double cnst66 = (C393406 * q) * cnst56;
    const double cnst68 = (C377216 - cnst66) * cnst2;
    const double C401120 = ae * cnst68;
    const double C401107 = C400768 * C400951;
    const double C400774 = bs[3];
    const double C401108 = (C400774 * C400837) * ae;
    const double cnst77 =
        ((((yAB * C401107) * cnst2) + ((C400749 * C401108) * cnst19)) *
         C400838) *
        cnst1;
    const double C396993 = -cnst77;
    const double C398343 =
        -(((C395789 * C392230) * cnst2) + ((C396993 * C400827) * cnst19));
    const double cnst84 = (C398343 * C393226) * cnst19;
    const double C380194 =
        C401120 - (((C389500 * C392230) * cnst2) + (C400751 * cnst84));
    const double C392660 = C380194 * cnst0;
    const double C380431 = (C392715 - (C392480 * cnst49)) - (C400747 * C392660);
    const double C392222 = be * xAB;
    const double C392478 = C392222 + (de * xCD);
    const double C400826 = C400749 * C393226;
    const double C400745 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double cnst100 =
        ((((xAB * C401101) * cnst2) + ((C400745 * C401102) * cnst19)) *
         C400838) *
        cnst1;
    const double C393248 = -cnst100;
    const double cnst109 =
        ((((xAB * C401091) * cnst2) + ((C400745 * C401092) * cnst19)) *
         C400838) *
        cnst1;
    const double C375036 = -cnst109;
    const double C382032 =
        -(((C375036 * C392226) * cnst2) + ((C393248 * C400826) * cnst19));
    const double C392714 = C382032 * cnst0;
    const double C389045 =
        -(((C375036 * C392230) * cnst2) + ((C393248 * C400827) * cnst19));
    const double cnst126 =
        ((((xAB * C401107) * cnst2) + ((C400745 * C401108) * cnst19)) *
         C400838) *
        cnst1;
    const double C394480 = -cnst126;
    const double C398269 =
        -(((C393248 * C392230) * cnst2) + ((C394480 * C400827) * cnst19));
    const double cnst133 = (C398269 * C393226) * cnst19;
    const double C388119 =
        -(((C389045 * C392226) * cnst2) + (C400749 * cnst133));
    const double C393062 = C388119 * cnst4;
    const double cnst141 = ((C377390 * C392222) * cnst2) + (C400745 * C404240);
    const double C375032 = -cnst141;
    const double C393244 =
        -(((C393482 * C392222) * cnst2) + (C400745 * C404250));
    const double cnst147 = (C393244 * q) * cnst56;
    const double cnst149 = (C375032 - cnst147) * cnst2;
    const double C401090 = ae * cnst149;
    const double C373112 =
        C401090 - (((C389045 * C392230) * cnst2) + (C400751 * cnst133));
    const double cnst156 = 1 / (p * C400757);
    const double C400743 = ae * C393226;
    const double cnst157 = 1 / C400747;
    const double C404282 = (C393482 - C404250) * cnst157;
    const double C393437 =
        -(((C393482 * C392230) * cnst2) + (C400751 * C404250));
    const double C395123 = (cnst52 * C400774) * cnst1;
    const double C404256 = (C395123 * q) * cnst56;
    const double C397085 =
        -(((C394492 * C392230) * cnst2) + (C400751 * C404256));
    const double cnst170 = (C397085 * q) * cnst56;
    const double C393347 =
        C404282 - (((C393437 * C392230) * cnst2) + (C400751 * cnst170));
    const double C404286 = (C394492 - C404256) * cnst157;
    const double C400777 = bs[4];
    const double C395464 = (cnst52 * C400777) * cnst1;
    const double C404258 = (C395464 * q) * cnst56;
    const double C400208 =
        -(((C395123 * C392230) * cnst2) + (C400751 * C404258));
    const double cnst183 = (C400208 * q) * cnst56;
    const double C394662 =
        C404286 - (((C397085 * C392230) * cnst2) + (C400751 * cnst183));
    const double C404252 = (C394662 * q) * cnst56;
    const double C393594 =
        -(((C393347 * C392222) * cnst2) + (C400745 * C404252));
    const double cnst189 = (C393594 * C400743) * cnst156;
    const double C400841 = C400747 * cnst189;
    const double C380178 =
        -(((C373112 * C392226) * cnst2) + (C400749 * C400841));
    const double C392749 = C380178 * p;
    const double C379170 = (C392714 - (C392480 * C393062)) - (C392749 * cnst4);
    const double C392613 = C379170 * cnst4;
    const double C403304 = C377216 * cnst0;
    const double cnst198 = ((C377390 * C392230) * cnst2) + (C400751 * C404240);
    const double C377331 = -cnst198;
    const double cnst202 = (C393437 * q) * cnst56;
    const double C377273 =
        -(((C377331 * C392226) * cnst2) + (C400749 * cnst202));
    const double C403292 = C377273 * cnst4;
    const double C404277 = (C377390 - C404240) * cnst157;
    const double C376595 =
        C404277 - (((C377331 * C392230) * cnst2) + (C400751 * cnst202));
    const double C404244 = (C393347 * q) * cnst56;
    const double cnst214 = ((C376595 * C392226) * cnst2) + (C400749 * C404244);
    const double C376947 = -cnst214;
    const double C403297 = C376947 * p;
    const double C374925 = (C403304 - (C392480 * C403292)) - (C403297 * cnst4);
    const double C403266 = C374925 * cnst4;
    const double C395773 =
        -(((C393248 * C392226) * cnst2) + ((C394480 * C400826) * cnst19));
    const double cnst224 = (C395773 * C393226) * cnst19;
    const double C378288 =
        C401120 - (((C382032 * C392222) * cnst2) + (C400745 * cnst224));
    const double C374046 = cnst59 + C378288;
    const double C392358 = C374046 * cnst0;
    const double C397026 =
        -(((C394492 * C392226) * cnst2) + (C400749 * C404256));
    const double cnst234 = (C397026 * q) * cnst56;
    const double cnst236 = (C393406 - cnst234) * cnst2;
    const double C401128 = ae * cnst236;
    const double C401110 = C400774 * C400951;
    const double C401111 = (C400777 * C400837) * ae;
    const double cnst245 =
        ((((xAB * C401110) * cnst2) + ((C400745 * C401111) * cnst19)) *
         C400838) *
        cnst1;
    const double C395127 = -cnst245;
    const double C397008 =
        -(((C394480 * C392226) * cnst2) + ((C395127 * C400826) * cnst19));
    const double cnst252 = (C397008 * C393226) * cnst19;
    const double C395774 =
        C401128 - (((C395773 * C392222) * cnst2) + (C400745 * cnst252));
    const double cnst256 = (C395774 * C393226) * cnst19;
    const double C385750 =
        -(((C378288 * C392230) * cnst2) + (C400751 * cnst256));
    const double cnst259 = C385750 * cnst4;
    const double C392440 = cnst259 - C403292;
    const double C393938 =
        -(((C393347 * C392226) * cnst2) + (C400749 * C404252));
    const double C400964 = (C393938 * C400743) * cnst156;
    const double C400894 = C400747 * C400964;
    const double C401122 = (C380194 - C400894) * cnst157;
    const double C400824 = C400745 * C393226;
    const double C394475 =
        -(((C394492 * C392222) * cnst2) + (C400745 * C404256));
    const double cnst273 = (C394475 * q) * cnst56;
    const double cnst275 = (C393244 - cnst273) * cnst2;
    const double C401100 = ae * cnst275;
    const double C399499 =
        -(((C394480 * C392230) * cnst2) + ((C395127 * C400827) * cnst19));
    const double cnst284 = (C399499 * C393226) * cnst19;
    const double C393351 =
        C401100 - (((C398269 * C392230) * cnst2) + (C400751 * cnst284));
    const double C404287 = (C395123 - C404258) * cnst157;
    const double C400779 = bs[5];
    const double C395621 = (cnst52 * C400779) * cnst1;
    const double C404259 = (C395621 * q) * cnst56;
    const double C400520 =
        -(((C395464 * C392230) * cnst2) + (C400751 * C404259));
    const double cnst299 = (C400520 * q) * cnst56;
    const double C395251 =
        C404287 - (((C400208 * C392230) * cnst2) + (C400751 * cnst299));
    const double C404257 = (C395251 * q) * cnst56;
    const double C394722 =
        -(((C394662 * C392222) * cnst2) + (C400745 * C404257));
    const double cnst305 = (C394722 * C400743) * cnst156;
    const double C400869 = C400747 * cnst305;
    const double C396130 =
        -(((C393351 * C392226) * cnst2) + (C400749 * C400869));
    const double C382315 = C401122 - (((C380178 * C392222) * cnst2) +
                                      ((C396130 * C400824) * cnst19));
    const double C376629 = cnst214 + C382315;
    const double C392444 = C376629 * p;
    const double C374159 = (C392358 - (C392480 * C392440)) - (C392444 * cnst4);
    const double C392373 = C374159 * cnst4;
    const double C392610 = C403266 + C392373;
    const double C392814 = p * C392610;
    const double C365300 = ((C380431 * cnst0) - (C392478 * C392613)) - C392814;
    const double cnst317 = (C389500 - cnst84) * cnst2;
    const double C380871 =
        cnst317 - (((C380194 * C392230) * cnst2) + (C400751 * C400894));
    const double C392687 = C380871 * cnst0;
    const double C380432 =
        (cnst49 - ((C380194 * C392480) * cnst4)) - (C400747 * C392687);
    const double cnst323 = C380178 * cnst4;
    const double cnst327 = (C389045 - cnst133) * cnst2;
    const double C373805 =
        cnst327 - (((C373112 * C392230) * cnst2) + (C400751 * C400841));
    const double cnst335 = (C393437 - cnst170) * cnst2;
    const double C393953 =
        cnst335 - (((C393347 * C392230) * cnst2) + (C400751 * C404252));
    const double cnst343 = (C397085 - cnst183) * cnst2;
    const double C394754 =
        cnst343 - (((C394662 * C392230) * cnst2) + (C400751 * C404257));
    const double C404255 = (C394754 * q) * cnst56;
    const double C393742 =
        -(((C393953 * C392222) * cnst2) + (C400745 * C404255));
    const double cnst351 = (C393742 * C400743) * cnst156;
    const double C400843 = C400747 * cnst351;
    const double C383676 =
        -(((C373805 * C392226) * cnst2) + (C400749 * C400843));
    const double C392776 = C383676 * p;
    const double C380415 = (C393062 - (C392480 * cnst323)) - (C392776 * cnst4);
    const double cnst355 = C380415 * cnst4;
    const double C393998 =
        -(((C393953 * C392226) * cnst2) + (C400749 * C404255));
    const double C400970 = (C393998 * C400743) * cnst156;
    const double C400897 = C400747 * C400970;
    const double C401124 = (C380871 - C400897) * cnst157;
    const double C404239 = C400745 * q;
    const double cnst368 = (C400208 - cnst299) * cnst2;
    const double C404242 = C400751 * q;
    const double C404288 = (C395464 - C404259) * cnst157;
    const double C400781 = bs[6];
    const double C395718 = (cnst52 * C400781) * cnst1;
    const double C400675 =
        -(((C395621 * C392230) * cnst2) + ((C395718 * C404242) * cnst56));
    const double C398096 = C404288 - (((C400520 * C392230) * cnst2) +
                                      ((C400675 * C404242) * cnst56));
    const double C395370 = cnst368 - (((C395251 * C392230) * cnst2) +
                                      ((C398096 * C404242) * cnst56));
    const double C394973 =
        -(((C394754 * C392222) * cnst2) + ((C395370 * C404239) * cnst56));
    const double cnst391 = (C394973 * C400743) * cnst156;
    const double C400875 = C400747 * cnst391;
    const double cnst394 = (C398269 - cnst284) * cnst2;
    const double C393747 =
        cnst394 - (((C393351 * C392230) * cnst2) + (C400751 * C400869));
    const double C396280 =
        -(((C393747 * C392226) * cnst2) + (C400749 * C400875));
    const double cnst403 = (C396280 * C393226) * cnst19;
    const double C382805 =
        C401124 - (((C383676 * C392222) * cnst2) + (C400745 * cnst403));
    const double C392857 = (C382805 * p) * cnst4;
    const double C379095 = (cnst259 - ((C382315 * C392480) * cnst4)) - C392857;
    const double C392828 = (C379095 * p) * cnst4;
    const double C364450 = ((C380432 * cnst0) - (C392478 * cnst355)) - C392828;
    const double C362943 = C364450 + (zAB * C365300);
    const double C393063 = C389500 * cnst0;
    const double C403329 = C377273 * p;
    const double cnst409 = ((C377216 * C392480) + C403329) * cnst4;
    const double C384273 = -cnst409;
    const double cnst410 = C384273 * cnst4;
    const double C392779 = ae * cnst410;
    const double cnst411 = C380431 * cnst4;
    const double cnst415 = C380432 * cnst4;
    const double C380492 =
        ((C392779 - (C392480 * cnst411)) + C393063) - (p * cnst415);
    const double C392709 = C380492 * cnst0;
    const double C393017 = C388119 * cnst0;
    const double C393057 = C388119 * p;
    const double C378676 = -(((C382032 * C392480) + C393057) * cnst4);
    const double C392700 = C378676 * cnst0;
    const double C392678 = C380415 * p;
    const double C365255 =
        ((C392700 - (C392480 * C392613)) + C393017) - (C392678 * cnst4);
    const double C392608 = C365255 * cnst4;
    const double C392909 = C385750 * cnst0;
    const double C393048 = C385750 * p;
    const double C378527 = -(((C378288 * C392480) + C393048) * cnst4);
    const double cnst432 =
        (((C378527 * cnst0) - (C392480 * C392610)) + C392909) - C392828;
    const double C392576 = cnst432 * p;
    const double C392816 = C392576 * cnst4;
    const double C365246 = (C392709 - (C392478 * C392608)) - C392816;
    const double C383865 =
        (3 * C401122) - (((C380871 * C392230) * cnst2) + (C400751 * C400897));
    const double C380433 = ((3 * C392660) - ((C380871 * C392480) * cnst4)) -
                           ((C383865 * p) * cnst4);
    const double C364401 =
        ((cnst411 - (C392480 * cnst415)) + C392660) - ((C380433 * p) * cnst4);
    const double C392670 = C364401 * cnst0;
    const double C392659 = C380178 * cnst0;
    const double cnst454 = C383676 * cnst4;
    const double cnst457 = (C394662 - C404257) * cnst157;
    const double C395021 = (3 * cnst457) - (((C394754 * C392230) * cnst2) +
                                            ((C395370 * C404242) * cnst56));
    const double C404283 = (C393347 - C404252) * cnst157;
    const double C393968 =
        (3 * C404283) - (((C393953 * C392230) * cnst2) + (C400751 * C404255));
    const double cnst474 =
        (-(((C393968 * C392222) * cnst2) + ((C395021 * C404239) * cnst56))) *
        C400743;
    const double cnst475 = cnst474 * cnst156;
    const double C400856 = C400747 * cnst475;
    const double C401094 = (C373112 - C400841) * cnst157;
    const double C376833 =
        (3 * C401094) - (((C373805 * C392230) * cnst2) + (C400751 * C400843));
    const double C383823 =
        -(((C376833 * C392226) * cnst2) + (C400749 * C400856));
    const double C380416 =
        ((3 * C392659) - (C392480 * cnst454)) - ((C383823 * p) * cnst4);
    const double C364400 =
        ((C392613 - (C392480 * cnst355)) + C392659) - ((C380416 * p) * cnst4);
    const double C392747 = C382315 * cnst0;
    const double C392875 = 3 * C392747;
    const double C404241 = C400749 * q;
    const double C400860 =
        (-(((C393968 * C392226) * cnst2) + ((C395021 * C404241) * cnst56))) *
        C400743;
    const double C400987 = C400860 * cnst156;
    const double C400901 = C400747 * C400987;
    const double C401127 = (C383865 - C400901) * cnst157;
    const double C395174 =
        -(((C395123 * C392222) * cnst2) + (C400745 * C404258));
    const double cnst507 = (C395174 * q) * cnst56;
    const double cnst509 = (C394475 - cnst507) * cnst2;
    const double C401109 = ae * cnst509;
    const double C401113 = C400777 * C400951;
    const double C401114 = (C400779 * C400837) * ae;
    const double cnst518 =
        ((((xAB * C401113) * cnst2) + ((C400745 * C401114) * cnst19)) *
         C400838) *
        cnst1;
    const double C395468 = -cnst518;
    const double C400168 =
        -(((C395127 * C392230) * cnst2) + ((C395468 * C400827) * cnst19));
    const double cnst525 = (C400168 * C393226) * cnst19;
    const double C394666 =
        C401109 - (((C399499 * C392230) * cnst2) + (C400751 * cnst525));
    const double C395480 =
        -(((C395464 * C392222) * cnst2) + (C400745 * C404259));
    const double cnst533 = (C395480 * q) * cnst56;
    const double cnst535 = (C395174 - cnst533) * cnst2;
    const double C401112 = ae * cnst535;
    const double C395665 =
        -(((C395621 * C392222) * cnst2) + ((C395718 * C404239) * cnst56));
    const double cnst546 = (C395665 * C400743) * cnst156;
    const double C400889 = C400747 * cnst546;
    const double C400467 =
        -(((C395468 * C392230) * cnst2) + (C400751 * C400889));
    const double cnst550 = (C400467 * C393226) * cnst19;
    const double C395255 =
        C401112 - (((C400168 * C392230) * cnst2) + (C400751 * cnst550));
    const double C400885 = (C395255 * C393226) * cnst19;
    const double cnst553 = (C394666 - C400885) * cnst157;
    const double cnst556 = (C400168 - cnst550) * cnst2;
    const double C401115 = (C395468 - C400889) * cnst157;
    const double C401118 = C400781 * C400951;
    const double C401119 = ((bs[7]) * C400837) * ae;
    const double cnst563 =
        ((((xAB * C401118) * cnst2) + ((C400745 * C401119) * cnst19)) *
         C400838) *
        cnst1;
    const double C395722 = -cnst563;
    const double C401116 = C400779 * C400951;
    const double C401117 = (C400781 * C400837) * ae;
    const double cnst572 =
        ((((xAB * C401116) * cnst2) + ((C400745 * C401117) * cnst19)) *
         C400838) *
        cnst1;
    const double C395625 = -cnst572;
    const double C400650 =
        -(((C395625 * C392230) * cnst2) + ((C395722 * C400827) * cnst19));
    const double C395588 = C401115 - (((C400467 * C392230) * cnst2) +
                                      ((C400650 * C400827) * cnst19));
    const double C395374 = cnst556 - (((C395255 * C392230) * cnst2) +
                                      ((C395588 * C400827) * cnst19));
    const double cnst589 = (C399499 - cnst525) * cnst2;
    const double C394758 =
        cnst589 - (((C394666 * C392230) * cnst2) + (C400751 * C400885));
    const double C395025 = (3 * cnst553) - (((C394758 * C392230) * cnst2) +
                                            ((C395374 * C400827) * cnst19));
    const double C401103 = (C393351 - C400869) * cnst157;
    const double C393972 =
        (3 * C401103) - (((C393747 * C392230) * cnst2) + (C400751 * C400875));
    const double C396790 =
        -(((C393972 * C392226) * cnst2) + ((C395025 * C400826) * cnst19));
    const double C384700 = C401127 - (((C383823 * C392222) * cnst2) +
                                      ((C396790 * C400824) * cnst19));
    const double cnst612 =
        ((C392875 - ((C382805 * C392480) * cnst4)) - ((C384700 * p) * cnst4)) *
        p;
    const double C379124 =
        ((C392610 - ((C379095 * C392480) * cnst4)) + C392747) -
        (cnst612 * cnst4);
    const double C392611 = C379124 * p;
    const double C392829 = C392611 * cnst4;
    const double C364390 = (C392670 - ((C364400 * C392478) * cnst4)) - C392829;
    const double C362895 = C364390 + (zAB * C365246);
    const double C302470 = C362895 + (zCD * C362943);
    gy[176] += 3 * C302470;
    gz[41] += 3 * C302470;
    gx[86] += 3 * C302470;
    const double C392384 = C375036 * cnst0;
    const double cnst614 = C389045 * cnst4;
    const double C392329 = C373112 * cnst0;
    const double C373351 =
        (C392384 - (C392480 * cnst614)) - (C400747 * C392329);
    const double C392380 = C373351 * cnst0;
    const double C392479 = C392226 + (de * yCD);
    const double C372139 =
        C401090 - (((C382032 * C392226) * cnst2) + (C400749 * cnst224));
    const double C392287 = C372139 * cnst0;
    const double C393288 =
        C404282 - (((C393406 * C392226) * cnst2) + (C400749 * cnst234));
    const double C397706 =
        -(((C395123 * C392226) * cnst2) + (C400749 * C404258));
    const double cnst639 = (C397706 * q) * cnst56;
    const double C394632 =
        C404286 - (((C397026 * C392226) * cnst2) + (C400749 * cnst639));
    const double C404251 = (C394632 * q) * cnst56;
    const double C393563 =
        -(((C393288 * C392222) * cnst2) + (C400745 * C404251));
    const double cnst645 = (C393563 * C400743) * cnst156;
    const double C400840 = C400747 * cnst645;
    const double C386242 =
        -(((C372139 * C392230) * cnst2) + (C400751 * C400840));
    const double cnst648 = C386242 * cnst4;
    const double C376105 = C401094 - (((C380178 * C392226) * cnst2) +
                                      ((C396130 * C400826) * cnst19));
    const double C392437 = C376105 * cnst0;
    const double C392531 = C400747 * C392437;
    const double C372380 = (C392287 - (C392480 * cnst648)) - C392531;
    const double C392300 = C372380 * p;
    const double C392505 = C392300 * cnst4;
    const double C360593 = (C392380 - (C392479 * C392613)) - C392505;
    const double C392356 = C373805 * cnst0;
    const double C373352 =
        (cnst614 - ((C373112 * C392480) * cnst4)) - (C400747 * C392356);
    const double C401096 = (C373805 - C400843) * cnst157;
    const double C376511 =
        C401096 - (((C383676 * C392226) * cnst2) + (C400749 * cnst403));
    const double C392535 = (C376511 * p) * cnst4;
    const double C372957 = (cnst648 - ((C376105 * C392480) * cnst4)) - C392535;
    const double C392319 = C372957 * p;
    const double C392513 = C392319 * cnst4;
    const double C359441 = ((C373352 * cnst0) - (C392479 * cnst355)) - C392513;
    const double C358179 = C359441 + (zAB * C360593);
    const double C393042 = C389045 * cnst0;
    const double C375674 =
        -(((C377331 * C392222) * cnst2) + (C400745 * cnst202));
    const double C403324 = C375674 * p;
    const double C382401 = -(((C375032 * C392480) + C403324) * cnst4);
    const double cnst678 = C382401 * cnst4;
    const double C392448 = ae * cnst678;
    const double cnst679 = C373351 * cnst4;
    const double cnst683 = C373352 * cnst4;
    const double C373412 =
        ((C392448 - (C392480 * cnst679)) + C393042) - (p * cnst683);
    const double C392378 = C373412 * cnst0;
    const double C392945 = C386242 * cnst0;
    const double C393070 = C386242 * p;
    const double C372379 = -(((C372139 * C392480) + C393070) * cnst4);
    const double C392321 = C372380 * cnst4;
    const double cnst693 =
        (((C372379 * cnst0) - (C392480 * C392321)) + C392945) - C392513;
    const double C392303 = cnst693 * p;
    const double C392507 = C392303 * cnst4;
    const double C360543 = (C392378 - (C392479 * C392608)) - C392507;
    const double C373353 = ((3 * C392329) - ((C373805 * C392480) * cnst4)) -
                           ((C376833 * p) * cnst4);
    const double C359231 =
        ((cnst679 - (C392480 * cnst683)) + C392329) - ((C373353 * p) * cnst4);
    const double C392339 = C359231 * cnst0;
    const double C392553 = 3 * C392437;
    const double C401099 = (C376833 - C400856) * cnst157;
    const double C377989 = C401099 - (((C383823 * C392226) * cnst2) +
                                      ((C396790 * C400826) * cnst19));
    const double cnst721 =
        ((C392553 - ((C376511 * C392480) * cnst4)) - ((C377989 * p) * cnst4)) *
        p;
    const double C372986 =
        ((C392321 - ((C372957 * C392480) * cnst4)) + C392437) -
        (cnst721 * cnst4);
    const double C392322 = C372986 * p;
    const double C392514 = C392322 * cnst4;
    const double C359396 = (C392339 - ((C364400 * C392479) * cnst4)) - C392514;
    const double C358118 = C359396 + (zAB * C360543);
    const double C354717 = C358118 + (zCD * C358179);
    gx[80] += 3 * C354717;
    gz[35] += 3 * C354717;
    gy[170] += 3 * C354717;
    const double cnst727 = (C382032 - cnst224) * cnst2;
    const double C372592 =
        cnst727 - (((C372139 * C392226) * cnst2) + (C400749 * C400840));
    const double C392308 = C372592 * cnst0;
    const double C393759 =
        cnst236 - (((C393288 * C392226) * cnst2) + (C400749 * C404251));
    const double cnst741 = (C397026 - cnst639) * cnst2;
    const double C398019 =
        -(((C395464 * C392226) * cnst2) + (C400749 * C404259));
    const double cnst751 = (C398019 * q) * cnst56;
    const double C395267 =
        C404287 - (((C397706 * C392226) * cnst2) + (C400749 * cnst751));
    const double cnst755 = (C395267 * q) * cnst56;
    const double C394692 =
        cnst741 - (((C394632 * C392226) * cnst2) + (C400749 * cnst755));
    const double C404254 = (C394692 * q) * cnst56;
    const double C393681 =
        -(((C393759 * C392222) * cnst2) + (C400745 * C404254));
    const double cnst761 = (C393681 * C400743) * cnst156;
    const double C400842 = C400747 * cnst761;
    const double C389936 =
        -(((C372592 * C392230) * cnst2) + (C400751 * C400842));
    const double cnst764 = C389936 * cnst4;
    const double C401095 = (C372592 - C400842) * cnst157;
    const double cnst770 = (C395773 - cnst252) * cnst2;
    const double C393292 =
        C401100 - (((C395773 * C392226) * cnst2) + (C400749 * cnst252));
    const double C394738 =
        -(((C394632 * C392222) * cnst2) + (C400745 * cnst755));
    const double cnst782 = (C394738 * C400743) * cnst156;
    const double C400870 = C400747 * cnst782;
    const double C393686 =
        cnst770 - (((C393292 * C392226) * cnst2) + (C400749 * C400870));
    const double cnst788 = (C397706 - cnst751) * cnst2;
    const double C398176 =
        -(((C395621 * C392226) * cnst2) + ((C395718 * C404241) * cnst56));
    const double C398065 = C404288 - (((C398019 * C392226) * cnst2) +
                                      ((C398176 * C404241) * cnst56));
    const double C395326 = cnst788 - (((C395267 * C392226) * cnst2) +
                                      ((C398065 * C404241) * cnst56));
    const double C394913 =
        -(((C394692 * C392222) * cnst2) + ((C395326 * C404239) * cnst56));
    const double cnst810 = (C394913 * C400743) * cnst156;
    const double C400874 = C400747 * cnst810;
    const double C398712 =
        -(((C393686 * C392230) * cnst2) + (C400751 * C400874));
    const double cnst814 = (C398712 * C393226) * cnst19;
    const double C376332 =
        C401095 - (((C389936 * C392230) * cnst2) + (C400751 * cnst814));
    const double C392534 = (C376332 * p) * cnst4;
    const double C372713 = (C392308 - (C392480 * cnst764)) - C392534;
    const double C359121 =
        (C392613 - (C392479 * C392321)) - ((C372713 * p) * cnst4);
    const double C358037 = C359121 + (yAB * C360593);
    const double C393078 = C389936 * cnst0;
    const double C393080 = C389936 * p;
    const double C372560 = -(((C372592 * C392480) + C393080) * cnst4);
    const double cnst825 = C372560 * cnst0;
    const double cnst834 = (C383676 - cnst403) * cnst2;
    const double C401106 = (C393747 - C400875) * cnst157;
    const double C397483 =
        -(((C394758 * C392226) * cnst2) + ((C395374 * C400826) * cnst19));
    const double C394333 = C401106 - (((C396280 * C392226) * cnst2) +
                                      ((C397483 * C400826) * cnst19));
    const double C377916 = cnst834 - (((C376511 * C392226) * cnst2) +
                                      ((C394333 * C400826) * cnst19));
    const double C392552 = (C377916 * p) * cnst4;
    const double cnst851 =
        (((cnst764 - ((C376332 * C392480) * cnst4)) - C392552) * p) * cnst4;
    const double C392509 =
        ((((cnst825 - ((C372713 * C392480) * cnst4)) + C393078) - cnst851) *
         p) *
        cnst4;
    const double C359076 = (C392608 - ((cnst693 * C392479) * cnst4)) - C392509;
    const double C357976 = C359076 + (yAB * C360543);
    const double C338121 = C357976 + (zCD * C358037);
    gx[65] += 3 * C338121;
    gy[155] += 3 * C338121;
    gz[20] += 3 * C338121;
    const double C375448 =
        -(((C377216 * C392222) * cnst2) + (C400745 * cnst66));
    const double C403317 = C375448 * p;
    const double C382134 = -(((C375032 * C392479) + C403317) * cnst4);
    const double cnst860 = C382134 * cnst4;
    const double cnst862 = C382032 * cnst4;
    const double C372258 =
        (C392384 - (C392479 * cnst862)) - (C400747 * C392287);
    const double cnst866 = C372258 * cnst4;
    const double C372259 =
        (cnst862 - ((C372139 * C392479) * cnst4)) - (C400747 * C392308);
    const double cnst874 = C372259 * cnst4;
    const double C372290 =
        (((ae * cnst860) - (C392479 * cnst866)) + C392714) - (p * cnst874);
    const double C392361 = C372290 * cnst0;
    const double C385629 = -(((C389045 * C392479) + C393057) * cnst4);
    const double cnst879 = C385629 * cnst0;
    const double C392925 =
        ((C393042 - (C392479 * C393062)) - (C393070 * cnst4)) * cnst4;
    const double C386360 = (C393062 - (C392479 * cnst648)) - (C393080 * cnst4);
    const double C392963 = C386360 * p;
    const double C369919 =
        ((cnst879 - (C392479 * C392925)) + C393017) - (C392963 * cnst4);
    const double C392913 = C369919 * cnst4;
    const double C373231 = -(((C373112 * C392479) + C392749) * cnst4);
    const double C373232 = (C392329 - (C392479 * cnst323)) - C392531;
    const double C392352 = C373232 * cnst4;
    const double C373625 = (cnst323 - ((C376105 * C392479) * cnst4)) - C392534;
    const double cnst903 = C373625 * p;
    const double cnst905 =
        (((C373231 * cnst0) - (C392479 * C392352)) + C392659) -
        (cnst903 * cnst4);
    const double C392337 = cnst905 * p;
    const double C392518 = C392337 * cnst4;
    const double C360513 = (C392361 - (C392480 * C392913)) - C392518;
    const double C392774 = C383676 * cnst0;
    const double C373865 = -(((C373805 * C392479) + C392776) * cnst4);
    const double cnst918 =
        (C373865 * cnst0) -
        ((((C392356 - (C392479 * cnst454)) - C392535) * C392479) * cnst4);
    const double C373654 =
        (cnst918 + C392774) -
        ((((cnst454 - ((C376511 * C392479) * cnst4)) - C392552) * p) * cnst4);
    const double C359369 =
        (C392913 - ((cnst905 * C392480) * cnst4)) - ((C373654 * p) * cnst4);
    const double C358101 = C359369 + (zAB * C360513);
    const double C353795 = C358101 + (yCD * C358179);
    gx[79] += 3 * C353795;
    gz[34] += 3 * C353795;
    gy[169] += 3 * C353795;
    const double C378271 =
        cnst727 - (((C378288 * C392222) * cnst2) + (C400745 * cnst256));
    const double C392559 = C378271 * cnst0;
    const double C393224 =
        C404282 - (((C393244 * C392222) * cnst2) + (C400745 * cnst273));
    const double C394586 =
        C404286 - (((C394475 * C392222) * cnst2) + (C400745 * cnst507));
    const double cnst945 = (C394586 * q) * cnst56;
    const double C393466 =
        cnst275 - (((C393224 * C392222) * cnst2) + (C400745 * cnst945));
    const double C395190 =
        C404287 - (((C395174 * C392222) * cnst2) + (C400745 * cnst533));
    const double cnst957 = (C395190 * q) * cnst56;
    const double C394602 =
        cnst509 - (((C394586 * C392222) * cnst2) + (C400745 * cnst957));
    const double C404253 = (C394602 * q) * cnst56;
    const double C396080 =
        -(((C393466 * C392226) * cnst2) + (C400749 * C404253));
    const double cnst963 = (C396080 * C400743) * cnst156;
    const double C400892 = C400747 * cnst963;
    const double C389103 =
        -(((C378271 * C392230) * cnst2) + (C400751 * C400892));
    const double cnst966 = C389103 * cnst4;
    const double C401121 = (C378271 - C400892) * cnst157;
    const double C401133 = ae * cnst741;
    const double C397680 =
        -(((C395127 * C392226) * cnst2) + ((C395468 * C400826) * cnst19));
    const double cnst979 = (C397680 * C393226) * cnst19;
    const double C397104 =
        C401133 - (((C397008 * C392222) * cnst2) + (C400745 * cnst979));
    const double cnst983 = (C397104 * C393226) * cnst19;
    const double C396005 =
        cnst770 - (((C395774 * C392222) * cnst2) + (C400745 * cnst983));
    const double C395554 = C404288 - (((C395480 * C392222) * cnst2) +
                                      ((C395665 * C404239) * cnst56));
    const double C395310 = cnst535 - (((C395190 * C392222) * cnst2) +
                                      ((C395554 * C404239) * cnst56));
    const double C397434 =
        -(((C394602 * C392226) * cnst2) + ((C395310 * C404241) * cnst56));
    const double cnst1004 = (C397434 * C400743) * cnst156;
    const double C400906 = C400747 * cnst1004;
    const double C398580 =
        -(((C396005 * C392230) * cnst2) + (C400751 * C400906));
    const double C382286 = C401121 - (((C389103 * C392230) * cnst2) +
                                      ((C398580 * C400827) * cnst19));
    const double C392851 = (C382286 * p) * cnst4;
    const double C378512 = (C392559 - (C392480 * cnst966)) - C392851;
    const double C363844 =
        (C392613 - (C392478 * C392610)) - ((C378512 * p) * cnst4);
    const double C362659 = C363844 + (xAB * C365300);
    const double C393044 = C389103 * cnst0;
    const double cnst1025 =
        ((-(((C393437 * C392226) * cnst2) + (C400749 * cnst170))) * C404239) *
        cnst56;
    const double C377258 = -(((C377273 * C392222) * cnst2) + cnst1025);
    const double C403306 = C377258 * p;
    const double cnst1028 = ((C375448 * C392480) + C403306) * cnst4;
    const double C374229 = -cnst1028;
    const double C403251 = C374229 * cnst4;
    const double C400741 = ae * cnst2;
    const double C400992 = C400741 * C404250;
    const double C400821 = C400741 - 1;
    const double C400991 = C400821 * C393482;
    const double C393232 =
        ((C400991 - ((C393248 * C392222) * cnst2)) - C400992) -
        ((C394480 * C400824) * cnst19);
    const double cnst1036 = (C393232 * C393226) * cnst19;
    const double C400947 = C400741 * C404240;
    const double C400946 = C400821 * C377390;
    const double C374990 =
        ((C400946 - ((C375036 * C392222) * cnst2)) - C400947) -
        ((C393248 * C400824) * cnst19);
    const double cnst1049 =
        ((C400821 * C375032) - ((C374990 * C392222) * cnst2)) -
        (C400741 * cnst147);
    const double C371158 = (cnst1049 - (C400745 * cnst1036)) + C401090;
    const double C401018 = C400741 * C404256;
    const double C401017 = C400821 * C394492;
    const double C394479 =
        ((C401017 - ((C394480 * C392222) * cnst2)) - C401018) -
        ((C395127 * C400824) * cnst19);
    const double cnst1060 = (C394479 * C393226) * cnst19;
    const double cnst1067 =
        ((C400821 * C393244) - ((C393232 * C392222) * cnst2)) -
        (C400741 * cnst273);
    const double C393231 = (cnst1067 - (C400745 * cnst1060)) + C401100;
    const double cnst1070 = (C393231 * C393226) * cnst19;
    const double C371616 =
        -(((C371158 * C392226) * cnst2) + (C400749 * cnst1070));
    const double C401034 = C400741 * C404258;
    const double C401033 = C400821 * C395123;
    const double C395178 =
        ((C401033 - ((C395127 * C392222) * cnst2)) - C401034) -
        ((C395468 * C400824) * cnst19);
    const double cnst1083 = (C395178 * C393226) * cnst19;
    const double cnst1090 =
        ((C400821 * C394475) - ((C394479 * C392222) * cnst2)) -
        (C400741 * cnst507);
    const double C394590 = (cnst1090 - (C400745 * cnst1083)) + C401109;
    const double cnst1093 = (C394590 * C393226) * cnst19;
    const double cnst1097 =
        ((-(((C393231 * C392230) * cnst2) + (C400751 * cnst1093))) * C400826) *
        cnst19;
    const double C371863 =
        -(((C371158 * C392230) * cnst2) + (C400751 * cnst1070));
    const double C375421 = -(((C371863 * C392226) * cnst2) + cnst1097);
    const double C392402 = C375421 * p;
    const double C371583 = -(((C371616 * C392480) + C392402) * cnst4);
    const double cnst1107 = C371583 * cnst0;
    const double C392727 = C403251 + cnst1107;
    const double cnst1121 =
        ((((yAB * C401110) * cnst2) + ((C400749 * C401111) * cnst19)) *
         C400838) *
        cnst1;
    const double C397637 = -cnst1121;
    const double C399521 =
        -(((C396993 * C392230) * cnst2) + ((C397637 * C400827) * cnst19));
    const double cnst1128 = (C399521 * C393226) * cnst19;
    const double cnst1130 = (C398343 - cnst1128) * cnst2;
    const double C395890 =
        C401128 - (((C398343 * C392230) * cnst2) + (C400751 * cnst1128));
    const double C397318 =
        -(((C394662 * C392226) * cnst2) + (C400749 * C404257));
    const double cnst1142 = (C397318 * C400743) * cnst156;
    const double C400904 = C400747 * cnst1142;
    const double C396279 =
        cnst1130 - (((C395890 * C392230) * cnst2) + (C400751 * C400904));
    const double C397582 =
        -(((C394754 * C392226) * cnst2) + ((C395370 * C404241) * cnst56));
    const double cnst1151 = (C397582 * C400743) * cnst156;
    const double C400908 = C400747 * cnst1151;
    const double C401132 = (C396279 - C400908) * cnst157;
    const double C396702 = C401132 - (((C396280 * C392222) * cnst2) +
                                      ((C397483 * C400824) * cnst19));
    const double C384540 = cnst834 - (((C382805 * C392222) * cnst2) +
                                      ((C396702 * C400824) * cnst19));
    const double C392869 = (C384540 * p) * cnst4;
    const double cnst1162 =
        ((cnst966 - ((C382286 * C392480) * cnst4)) - C392869) * p;
    const double C378572 =
        ((C392727 - ((C378512 * C392480) * cnst4)) + C393044) -
        (cnst1162 * cnst4);
    const double C363790 =
        (C392608 - ((cnst432 * C392478) * cnst4)) - ((C378572 * p) * cnst4);
    const double C362611 = C363790 + (xAB * C365246);
    const double C269278 = C362611 + (zCD * C362659);
    gy[146] += 3 * C269278;
    gx[56] += 3 * C269278;
    gz[11] += 3 * C269278;
    const double C392560 = C378288 * cnst0;
    const double cnst1173 =
        ((C392715 - (C392478 * cnst862)) - (C400747 * C392560)) * cnst4;
    const double cnst1175 =
        ((-(((C382075 * C392478) + (C382032 * p)) * cnst4)) * cnst0) -
        (C392478 * cnst1173);
    const double C378256 =
        (cnst862 - ((C378288 * C392478) * cnst4)) - (C400747 * C392559);
    const double cnst1181 = C378256 * cnst4;
    const double C378255 = (cnst1175 + C392714) - (p * cnst1181);
    const double C392690 = C378255 * cnst0;
    const double C388118 = -(((C389500 * C392478) + C393057) * cnst4);
    const double C392908 =
        ((C393063 - (C392478 * C393062)) - (C393048 * cnst4)) * cnst4;
    const double cnst1196 =
        ((C393062 - (C392478 * cnst259)) - (p * cnst966)) * cnst4;
    const double C369883 =
        (((C388118 * cnst0) - (C392478 * C392908)) + C393017) - (p * cnst1196);
    const double C392907 = C369883 * cnst4;
    const double C380163 = -(((C380194 * C392478) + C392749) * cnst4);
    const double C392657 =
        ((C392660 - (C392478 * cnst323)) - (C400747 * C392747)) * cnst4;
    const double C380179 = (cnst323 - ((C382315 * C392478) * cnst4)) - C392851;
    const double cnst1214 =
        (((C380163 * cnst0) - (C392478 * C392657)) + C392659) -
        ((C380179 * p) * cnst4);
    const double C392658 = cnst1214 * p;
    const double C392843 = C392658 * cnst4;
    const double C365201 = (C392690 - (C392480 * C392907)) - C392843;
    const double C374740 = -(((C377273 * C392478) + C403306) * cnst4);
    const double cnst1222 = C374740 * cnst4;
    const double cnst1224 = (C377331 - cnst202) * cnst2;
    const double C401136 = ae * cnst1224;
    const double cnst1231 =
        ((((zAB * C401107) * cnst2) + ((C400751 * C401108) * cnst19)) *
         C400838) *
        cnst1;
    const double C399484 = -cnst1231;
    const double cnst1240 =
        ((((zAB * C401101) * cnst2) + ((C400751 * C401102) * cnst19)) *
         C400838) *
        cnst1;
    const double C398285 = -cnst1240;
    const double C398401 =
        ((C400991 - ((C398285 * C392230) * cnst2)) - C400992) -
        ((C399484 * C400827) * cnst19);
    const double cnst1246 = (C398401 * C393226) * cnst19;
    const double cnst1256 =
        ((((zAB * C401091) * cnst2) + ((C400751 * C401092) * cnst19)) *
         C400838) *
        cnst1;
    const double C389088 = -cnst1256;
    const double C389721 =
        ((C400946 - ((C389088 * C392230) * cnst2)) - C400947) -
        ((C398285 * C400827) * cnst19);
    const double cnst1264 =
        ((C400821 * C377331) - ((C389721 * C392230) * cnst2)) -
        (C400741 * cnst202);
    const double C387207 = (cnst1264 - (C400751 * cnst1246)) + C401136;
    const double C401144 = ae * cnst335;
    const double cnst1274 =
        ((((zAB * C401110) * cnst2) + ((C400751 * C401111) * cnst19)) *
         C400838) *
        cnst1;
    const double C400125 = -cnst1274;
    const double C399550 =
        ((C401017 - ((C399484 * C392230) * cnst2)) - C401018) -
        ((C400125 * C400827) * cnst19);
    const double cnst1282 = (C399550 * C393226) * cnst19;
    const double cnst1287 =
        ((C400821 * C393437) - ((C398401 * C392230) * cnst2)) -
        (C400741 * cnst170);
    const double C398386 = (cnst1287 - (C400751 * cnst1282)) + C401144;
    const double C400917 = (C398386 * C393226) * cnst19;
    const double C387651 =
        -(((C387207 * C392226) * cnst2) + (C400749 * C400917));
    const double C401149 = ae * cnst343;
    const double cnst1300 =
        ((((zAB * C401113) * cnst2) + ((C400751 * C401114) * cnst19)) *
         C400838) *
        cnst1;
    const double C400452 = -cnst1300;
    const double C400214 =
        ((C401033 - ((C400125 * C392230) * cnst2)) - C401034) -
        ((C400452 * C400827) * cnst19);
    const double cnst1308 = (C400214 * C393226) * cnst19;
    const double cnst1315 =
        ((C400821 * C397085) - ((C399550 * C392230) * cnst2)) -
        (C400741 * cnst183);
    const double C399666 = (cnst1315 - (C400751 * cnst1308)) + C401149;
    const double C400924 = (C399666 * C393226) * cnst19;
    const double C398861 =
        -(((C398386 * C392226) * cnst2) + (C400749 * C400924));
    const double C390656 =
        -(((C387651 * C392222) * cnst2) + ((C398861 * C400824) * cnst19));
    const double C393103 = C390656 * p;
    const double C387636 = -(((C387651 * C392478) + C393103) * cnst4);
    const double cnst1326 = C387636 * cnst0;
    const double cnst1332 =
        (cnst1222 + cnst1326) -
        ((((C392687 - (C392478 * cnst454)) - C392857) * C392478) * cnst4);
    const double C380238 =
        (cnst1332 + C392774) -
        ((((cnst454 - ((C382805 * C392478) * cnst4)) - C392869) * p) * cnst4);
    const double C364340 =
        (C392907 - ((cnst1214 * C392480) * cnst4)) - ((C380238 * p) * cnst4);
    const double C362862 = C364340 + (zAB * C365201);
    const double C300626 = C362862 + (xCD * C362943);
    gy[174] += 3 * C300626;
    gz[39] += 3 * C300626;
    gx[84] += 3 * C300626;
    const double C393043 = C389088 * cnst0;
    const double C386258 =
        C401136 - (((C389500 * C392226) * cnst2) + (C400749 * cnst84));
    const double C392946 = C386258 * cnst0;
    const double C386376 = (C393043 - (C392479 * cnst49)) - (C400747 * C392946);
    const double C385301 =
        C401136 - (((C389045 * C392222) * cnst2) + (C400745 * cnst133));
    const double C392888 = C385301 * cnst0;
    const double C398328 =
        C401144 - (((C398343 * C392226) * cnst2) + (C400749 * cnst1128));
    const double C400916 = (C398328 * C393226) * cnst19;
    const double cnst1359 = (C386258 - C400916) * cnst157;
    const double C398595 =
        -(((C393292 * C392230) * cnst2) + (C400751 * C400870));
    const double C389207 = cnst1359 - (((C386242 * C392222) * cnst2) +
                                       ((C398595 * C400824) * cnst19));
    const double C393064 = C389207 * cnst0;
    const double C393178 = C400747 * C393064;
    const double C392916 = ((C392888 - (C392479 * cnst259)) - C393178) * cnst4;
    const double C393138 = p * C392916;
    const double C369982 = ((C386376 * cnst0) - (C392478 * C392925)) - C393138;
    const double C386702 =
        cnst317 - (((C386258 * C392226) * cnst2) + (C400749 * C400916));
    const double C392967 = C386702 * cnst0;
    const double C386377 =
        (cnst49 - ((C386258 * C392479) * cnst4)) - (C400747 * C392967);
    const double cnst1379 = C386360 * cnst4;
    const double C393851 =
        -(((C393759 * C392230) * cnst2) + (C400751 * C404254));
    const double C400962 = (C393851 * C400743) * cnst156;
    const double C400918 = C400747 * C400962;
    const double C401139 = (C386702 - C400918) * cnst157;
    const double C389559 =
        C401139 - (((C389936 * C392222) * cnst2) + (C400745 * cnst814));
    const double C393181 = (C389559 * p) * cnst4;
    const double C385810 = (cnst259 - ((C389207 * C392479) * cnst4)) - C393181;
    const double C393146 = (C385810 * p) * cnst4;
    const double C369098 = ((C386377 * cnst0) - (C392478 * cnst1379)) - C393146;
    const double C367468 = C369098 + (yAB * C369982);
    const double cnst1399 = C386376 * cnst4;
    const double cnst1401 =
        ((-(((C389088 * C392479) + (C389500 * p)) * cnst4)) * cnst0) -
        (C392479 * cnst1399);
    const double cnst1403 = C386377 * cnst4;
    const double C386408 = (cnst1401 + C393063) - (p * cnst1403);
    const double C393020 = C386408 * cnst0;
    const double C385420 = -(((C385301 * C392479) + C393048) * cnst4);
    const double cnst1414 =
        (((C385420 * cnst0) - (C392479 * C392916)) + C392909) - C393146;
    const double C392896 = cnst1414 * p;
    const double C393140 = C392896 * cnst4;
    const double C369910 = (C393020 - (C392478 * C392913)) - C393140;
    const double C390038 =
        (3 * cnst1359) - (((C386702 * C392226) * cnst2) + (C400749 * C400918));
    const double C386378 = ((3 * C392946) - ((C386702 * C392479) * cnst4)) -
                           ((C390038 * p) * cnst4);
    const double C369029 =
        ((cnst1399 - (C392479 * cnst1403)) + C392946) - ((C386378 * p) * cnst4);
    t[0] = zCD;
    t[1] = zAB;
    t[2] = q;
    t[3] = cnst0;
    t[4] = p;
    t[5] = C393226;
    t[6] = cnst1;
    t[7] = C400838;
    t[8] = cnst2;
    t[9] = yAB;
    t[10] = cnst4;
    t[11] = xCD;
    t[12] = yCD;
    t[13] = xAB;
    t[14] = cnst19;
    t[15] = C400749;
    t[16] = C382075;
    t[17] = C392715;
    t[18] = C392230;
    t[19] = C392480;
    t[20] = C400751;
    t[21] = C400827;
    t[22] = C395789;
    t[23] = C400747;
    t[24] = C392226;
    t[25] = C377390;
    t[26] = cnst56;
    t[27] = cnst59;
    t[28] = C377216;
    t[29] = C393406;
    t[30] = cnst66;
    t[31] = cnst68;
    t[32] = C401120;
    t[33] = C396993;
    t[34] = C380194;
    t[35] = C392660;
    t[36] = C392222;
    t[37] = C392478;
    t[38] = C400826;
    t[39] = C400745;
    t[40] = C392714;
    t[41] = C389045;
    t[42] = C398269;
    t[43] = cnst141;
    t[44] = C375032;
    t[45] = cnst147;
    t[46] = cnst149;
    t[47] = C373112;
    t[48] = cnst156;
    t[49] = C400743;
    t[50] = cnst157;
    t[51] = C393347;
    t[52] = C395464;
    t[53] = C400208;
    t[54] = C394662;
    t[55] = C404252;
    t[56] = C393594;
    t[57] = cnst189;
    t[58] = C400841;
    t[59] = C379170;
    t[60] = C392613;
    t[61] = C403304;
    t[62] = cnst198;
    t[63] = C377331;
    t[64] = C377273;
    t[65] = C403292;
    t[66] = C404277;
    t[67] = C376595;
    t[68] = C404244;
    t[69] = C376947;
    t[70] = C403297;
    t[71] = C374925;
    t[72] = C403266;
    t[73] = C378288;
    t[74] = C374046;
    t[75] = C392358;
    t[76] = C397026;
    t[77] = cnst234;
    t[78] = C401128;
    t[79] = C397008;
    t[80] = C395774;
    t[81] = cnst256;
    t[82] = C392440;
    t[83] = C393938;
    t[84] = C400964;
    t[85] = C400894;
    t[86] = C401122;
    t[87] = C400824;
    t[88] = C399499;
    t[89] = cnst284;
    t[90] = C393351;
    t[91] = C395621;
    t[92] = C404259;
    t[93] = C400520;
    t[94] = cnst299;
    t[95] = C395251;
    t[96] = C404257;
    t[97] = C394722;
    t[98] = cnst305;
    t[99] = C400869;
    t[100] = C396130;
    t[101] = C382315;
    t[102] = C376629;
    t[103] = C392444;
    t[104] = C374159;
    t[105] = C392373;
    t[106] = C392610;
    t[107] = C392814;
    t[108] = C365300;
    t[109] = C380871;
    t[110] = C380432;
    t[111] = cnst323;
    t[112] = cnst327;
    t[113] = C373805;
    t[114] = C393953;
    t[115] = C394754;
    t[116] = C404255;
    t[117] = C393742;
    t[118] = cnst351;
    t[119] = C400843;
    t[120] = C380415;
    t[121] = cnst355;
    t[122] = C393998;
    t[123] = C400970;
    t[124] = C400897;
    t[125] = C401124;
    t[126] = C404239;
    t[127] = cnst368;
    t[128] = C404242;
    t[129] = C395718;
    t[130] = C400675;
    t[131] = C398096;
    t[132] = C395370;
    t[133] = C394973;
    t[134] = cnst391;
    t[135] = C400875;
    t[136] = cnst394;
    t[137] = C393747;
    t[138] = C382805;
    t[139] = C379095;
    t[140] = C364450;
    t[141] = C362943;
    t[142] = C393063;
    t[143] = C403329;
    t[144] = cnst409;
    t[145] = C384273;
    t[146] = cnst410;
    t[147] = C392779;
    t[148] = cnst411;
    t[149] = cnst415;
    t[150] = C380492;
    t[151] = C392709;
    t[152] = C378676;
    t[153] = C392700;
    t[154] = C392678;
    t[155] = C365255;
    t[156] = C392608;
    t[157] = C392909;
    t[158] = C378527;
    t[159] = cnst432;
    t[160] = C392576;
    t[161] = C392816;
    t[162] = C365246;
    t[163] = C383865;
    t[164] = C380433;
    t[165] = C364401;
    t[166] = C392670;
    t[167] = cnst454;
    t[168] = cnst457;
    t[169] = C395021;
    t[170] = C404283;
    t[171] = C393968;
    t[172] = cnst475;
    t[173] = C400856;
    t[174] = C401094;
    t[175] = C376833;
    t[176] = C383823;
    t[177] = C380416;
    t[178] = C364400;
    t[179] = C392747;
    t[180] = C392875;
    t[181] = C404241;
    t[182] = C400987;
    t[183] = C400901;
    t[184] = C401127;
    t[185] = C395174;
    t[186] = C401109;
    t[187] = C401113;
    t[188] = C401114;
    t[189] = C395468;
    t[190] = C400168;
    t[191] = cnst525;
    t[192] = C394666;
    t[193] = C395480;
    t[194] = cnst533;
    t[195] = C401112;
    t[196] = cnst546;
    t[197] = C400889;
    t[198] = C400467;
    t[199] = cnst550;
    t[200] = C395255;
    t[201] = C400885;
    t[202] = cnst553;
    t[203] = cnst556;
    t[204] = C401115;
    t[205] = C401118;
    t[206] = C401119;
    t[207] = C395722;
    t[208] = C401116;
    t[209] = C401117;
    t[210] = C395625;
    t[211] = C400650;
    t[212] = C395588;
    t[213] = C395374;
    t[214] = cnst589;
    t[215] = C394758;
    t[216] = C395025;
    t[217] = C401103;
    t[218] = C393972;
    t[219] = cnst612;
    t[220] = C392611;
    t[221] = C392829;
    t[222] = C364390;
    t[223] = C362895;
    t[224] = C392384;
    t[225] = cnst614;
    t[226] = C392329;
    t[227] = C373351;
    t[228] = C392380;
    t[229] = C392479;
    t[230] = C372139;
    t[231] = C392287;
    t[232] = C393288;
    t[233] = C397706;
    t[234] = cnst639;
    t[235] = C394632;
    t[236] = C404251;
    t[237] = C393563;
    t[238] = cnst645;
    t[239] = C400840;
    t[240] = cnst648;
    t[241] = C376105;
    t[242] = C392437;
    t[243] = C372380;
    t[244] = C392300;
    t[245] = C392505;
    t[246] = C360593;
    t[247] = C373352;
    t[248] = C401096;
    t[249] = C376511;
    t[250] = C372957;
    t[251] = C392319;
    t[252] = C359441;
    t[253] = C358179;
    t[254] = C393042;
    t[255] = C375674;
    t[256] = C403324;
    t[257] = C382401;
    t[258] = cnst678;
    t[259] = C392448;
    t[260] = cnst679;
    t[261] = cnst683;
    t[262] = C373412;
    t[263] = C392378;
    t[264] = C392945;
    t[265] = C393070;
    t[266] = C372379;
    t[267] = C392321;
    t[268] = cnst693;
    t[269] = C392303;
    t[270] = C392507;
    t[271] = C360543;
    t[272] = C373353;
    t[273] = C359231;
    t[274] = C392339;
    t[275] = C392553;
    t[276] = C401099;
    t[277] = C392322;
    t[278] = C392514;
    t[279] = C359396;
    t[280] = C358118;
    t[281] = C372592;
    t[282] = C393759;
    t[283] = C398019;
    t[284] = cnst751;
    t[285] = C395267;
    t[286] = cnst755;
    t[287] = C394692;
    t[288] = C404254;
    t[289] = C393681;
    t[290] = cnst761;
    t[291] = C400842;
    t[292] = C389936;
    t[293] = cnst764;
    t[294] = C401095;
    t[295] = C393292;
    t[296] = C394738;
    t[297] = cnst782;
    t[298] = C400870;
    t[299] = C393686;
    t[300] = cnst788;
    t[301] = C398176;
    t[302] = C398065;
    t[303] = C395326;
    t[304] = C394913;
    t[305] = cnst810;
    t[306] = C400874;
    t[307] = C398712;
    t[308] = cnst814;
    t[309] = C376332;
    t[310] = C359121;
    t[311] = C358037;
    t[312] = C393078;
    t[313] = C372560;
    t[314] = cnst825;
    t[315] = C401106;
    t[316] = C394333;
    t[317] = cnst851;
    t[318] = C359076;
    t[319] = C357976;
    t[320] = C375448;
    t[321] = C403317;
    t[322] = C382134;
    t[323] = cnst860;
    t[324] = C372258;
    t[325] = cnst866;
    t[326] = C372259;
    t[327] = cnst874;
    t[328] = C372290;
    t[329] = C392361;
    t[330] = C385629;
    t[331] = cnst879;
    t[332] = C392925;
    t[333] = C386360;
    t[334] = C392963;
    t[335] = C369919;
    t[336] = C392913;
    t[337] = C373231;
    t[338] = C373232;
    t[339] = C392352;
    t[340] = C373625;
    t[341] = cnst903;
    t[342] = cnst905;
    t[343] = C392337;
    t[344] = C392518;
    t[345] = C360513;
    t[346] = C392774;
    t[347] = C373865;
    t[348] = C359369;
    t[349] = C358101;
    t[350] = C378271;
    t[351] = C392559;
    t[352] = C393224;
    t[353] = C394586;
    t[354] = cnst945;
    t[355] = C393466;
    t[356] = C395190;
    t[357] = cnst957;
    t[358] = C394602;
    t[359] = C404253;
    t[360] = C396080;
    t[361] = cnst963;
    t[362] = C400892;
    t[363] = C389103;
    t[364] = cnst966;
    t[365] = C401121;
    t[366] = C401133;
    t[367] = C397680;
    t[368] = cnst979;
    t[369] = C397104;
    t[370] = cnst983;
    t[371] = C396005;
    t[372] = C395554;
    t[373] = C395310;
    t[374] = C397434;
    t[375] = cnst1004;
    t[376] = C400906;
    t[377] = C398580;
    t[378] = C382286;
    t[379] = C378512;
    t[380] = C363844;
    t[381] = C362659;
    t[382] = C393044;
    t[383] = C377258;
    t[384] = C403306;
    t[385] = cnst1028;
    t[386] = C374229;
    t[387] = C403251;
    t[388] = C400741;
    t[389] = C400992;
    t[390] = C400821;
    t[391] = C400991;
    t[392] = C393232;
    t[393] = cnst1036;
    t[394] = C400947;
    t[395] = C400946;
    t[396] = C374990;
    t[397] = C371158;
    t[398] = C401018;
    t[399] = C401017;
    t[400] = C394479;
    t[401] = cnst1060;
    t[402] = C393231;
    t[403] = cnst1070;
    t[404] = C371616;
    t[405] = C401034;
    t[406] = C401033;
    t[407] = C395178;
    t[408] = cnst1083;
    t[409] = C394590;
    t[410] = cnst1093;
    t[411] = C371863;
    t[412] = C375421;
    t[413] = C392402;
    t[414] = C371583;
    t[415] = cnst1107;
    t[416] = C392727;
    t[417] = C397637;
    t[418] = C399521;
    t[419] = cnst1130;
    t[420] = C395890;
    t[421] = C397318;
    t[422] = cnst1142;
    t[423] = C400904;
    t[424] = C396279;
    t[425] = C397582;
    t[426] = cnst1151;
    t[427] = C400908;
    t[428] = C401132;
    t[429] = C396702;
    t[430] = cnst1162;
    t[431] = C363790;
    t[432] = C362611;
    t[433] = C392560;
    t[434] = cnst1173;
    t[435] = C378256;
    t[436] = cnst1181;
    t[437] = C378255;
    t[438] = C392690;
    t[439] = C388118;
    t[440] = C392908;
    t[441] = cnst1196;
    t[442] = C369883;
    t[443] = C392907;
    t[444] = C380163;
    t[445] = C392657;
    t[446] = C380179;
    t[447] = cnst1214;
    t[448] = C392658;
    t[449] = C392843;
    t[450] = C365201;
    t[451] = C374740;
    t[452] = cnst1222;
    t[453] = cnst1224;
    t[454] = C398401;
    t[455] = cnst1246;
    t[456] = C389088;
    t[457] = C389721;
    t[458] = C387207;
    t[459] = C401144;
    t[460] = C399550;
    t[461] = cnst1282;
    t[462] = C398386;
    t[463] = C400917;
    t[464] = C387651;
    t[465] = C401149;
    t[466] = C400452;
    t[467] = C400214;
    t[468] = cnst1308;
    t[469] = C399666;
    t[470] = C400924;
    t[471] = C398861;
    t[472] = C390656;
    t[473] = C393103;
    t[474] = C387636;
    t[475] = cnst1326;
    t[476] = C364340;
    t[477] = C362862;
    t[478] = C393043;
    t[479] = C386258;
    t[480] = C392946;
    t[481] = C385301;
    t[482] = C392888;
    t[483] = C398328;
    t[484] = C400916;
    t[485] = C398595;
    t[486] = C389207;
    t[487] = C393064;
    t[488] = C393178;
    t[489] = C392916;
    t[490] = C393138;
    t[491] = C369982;
    t[492] = C386702;
    t[493] = C392967;
    t[494] = C386377;
    t[495] = cnst1379;
    t[496] = C393851;
    t[497] = C400962;
    t[498] = C400918;
    t[499] = C401139;
    t[500] = C389559;
    t[501] = C393181;
    t[502] = C385810;
    t[503] = C369098;
    t[504] = C367468;
    t[505] = cnst1403;
    t[506] = C386408;
    t[507] = C393020;
    t[508] = C385420;
    t[509] = cnst1414;
    t[510] = C392896;
    t[511] = C393140;
    t[512] = C369910;
    t[513] = C390038;
    t[514] = C369029;
}
