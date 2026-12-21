/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2120_1(const double ae,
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
    const double zAB = zA - zB;
    const double q = ce + de;
    const double cnst0 = 1 / (2 * q);
    const double p = ae + be;
    const double C12730 = p * q;
    const double C12731 = p + q;
    const double cnst1 = 1 / (C12730 * (std::sqrt(C12731)));
    const double C17406 = std::pow(Pi, 2.5);
    const double C17461 = 4 * C17406;
    const double cnst2 = 1 / p;
    const double yAB = yA - yB;
    const double C17401 = bs[0];
    const double cnst4 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst10 =
        -(((ce * de) * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst10);
    const double C17402 = ae * be;
    const double xAB = xA - xB;
    const double kab = std::exp(
        (-((C17402 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C17533 = kcd * (kab * C17402);
    const double C17614 = C17401 * C17533;
    const double C17405 = C12731 * p;
    const double cnst19 = 1 / C17405;
    const double C17397 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double C17403 = bs[1];
    const double C17460 = kcd * (kab * C12730);
    const double C17615 = (C17403 * C17460) * ae;
    const double cnst30 =
        ((((yAB * C17614) * cnst2) + ((C17397 * C17615) * cnst19)) * C17461) *
        cnst1;
    const double C8152 = -cnst30;
    const double C12515 = C8152 * cnst0;
    const double C12328 = be * zAB;
    const double C12431 = C12328 + (de * zCD);
    const double C17399 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C17450 = C17399 * C12730;
    const double C17621 = C17403 * C17533;
    const double C17413 = bs[2];
    const double C17622 = (C17413 * C17460) * ae;
    const double cnst43 =
        ((((yAB * C17621) * cnst2) + ((C17397 * C17622) * cnst19)) * C17461) *
        cnst1;
    const double C14330 = -cnst43;
    const double C11215 =
        -(((C8152 * C12328) * cnst2) + ((C14330 * C17450) * cnst19));
    const double cnst49 = C11215 * cnst4;
    const double C17395 = 2 * p;
    const double C12324 = be * yAB;
    const double cnst52 = 2 * ((C17406 * kab) * kcd);
    const double C12970 = (cnst52 * C17401) * cnst1;
    const double cnst56 = 1 / C12731;
    const double C12971 = (cnst52 * C17403) * cnst1;
    const double C19012 = (C12971 * q) * cnst56;
    const double cnst59 = ((C12970 * C12324) * cnst2) + (C17397 * C19012);
    const double C6531 = -cnst59;
    const double C13577 = (cnst52 * C17413) * cnst1;
    const double C19018 = (C13577 * q) * cnst56;
    const double C12910 = -(((C12971 * C12324) * cnst2) + (C17397 * C19018));
    const double cnst66 = (C12910 * q) * cnst56;
    const double cnst68 = (C6531 - cnst66) * cnst2;
    const double C17634 = ae * cnst68;
    const double C17624 = C17413 * C17533;
    const double C17416 = bs[3];
    const double C17625 = (C17416 * C17460) * ae;
    const double cnst77 =
        ((((yAB * C17624) * cnst2) + ((C17397 * C17625) * cnst19)) * C17461) *
        cnst1;
    const double C15123 = -cnst77;
    const double C15935 =
        -(((C14330 * C12328) * cnst2) + ((C15123 * C17450) * cnst19));
    const double cnst84 = (C15935 * C12730) * cnst19;
    const double C7413 =
        C17634 - (((C11215 * C12328) * cnst2) + (C17399 * cnst84));
    const double C12494 = C7413 * cnst0;
    const double C7476 = (C12515 - (C12431 * cnst49)) - (C17395 * C12494);
    const double C12513 = C7476 * cnst0;
    const double C12320 = be * xAB;
    const double C12427 = C12320 + (de * xCD);
    const double C17449 = C17397 * C12730;
    const double C17393 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double cnst100 =
        ((((xAB * C17621) * cnst2) + ((C17393 * C17622) * cnst19)) * C17461) *
        cnst1;
    const double C12752 = -cnst100;
    const double cnst109 =
        ((((xAB * C17614) * cnst2) + ((C17393 * C17615) * cnst19)) * C17461) *
        cnst1;
    const double C5289 = -cnst109;
    const double C8108 =
        -(((C5289 * C12324) * cnst2) + ((C12752 * C17449) * cnst19));
    const double C10950 =
        -(((C5289 * C12328) * cnst2) + ((C12752 * C17450) * cnst19));
    const double cnst126 =
        ((((xAB * C17624) * cnst2) + ((C17393 * C17625) * cnst19)) * C17461) *
        cnst1;
    const double C13565 = -cnst126;
    const double C15861 =
        -(((C12752 * C12328) * cnst2) + ((C13565 * C17450) * cnst19));
    const double cnst133 = (C15861 * C12730) * cnst19;
    const double C10603 = -(((C10950 * C12324) * cnst2) + (C17397 * cnst133));
    const double C12661 = C10603 * cnst4;
    const double cnst141 = ((C12970 * C12320) * cnst2) + (C17393 * C19012);
    const double C5285 = -cnst141;
    const double C12748 = -(((C12971 * C12320) * cnst2) + (C17393 * C19018));
    const double cnst147 = (C12748 * q) * cnst56;
    const double cnst149 = (C5285 - cnst147) * cnst2;
    const double C17613 = ae * cnst149;
    const double C4524 =
        C17613 - (((C10950 * C12328) * cnst2) + (C17399 * cnst133));
    const double cnst156 = 1 / (p * C17405);
    const double C17391 = ae * C12730;
    const double cnst157 = 1 / C17395;
    const double C19036 = (C12971 - C19018) * cnst157;
    const double C12941 = -(((C12971 * C12328) * cnst2) + (C17399 * C19018));
    const double C13968 = (cnst52 * C17416) * cnst1;
    const double C19023 = (C13968 * q) * cnst56;
    const double C15215 = -(((C13577 * C12328) * cnst2) + (C17399 * C19023));
    const double cnst170 = (C15215 * q) * cnst56;
    const double C12851 =
        C19036 - (((C12941 * C12328) * cnst2) + (C17399 * cnst170));
    const double C19038 = (C13577 - C19023) * cnst157;
    const double C17418 = bs[4];
    const double C14162 = (cnst52 * C17418) * cnst1;
    const double C19024 = (C14162 * q) * cnst56;
    const double C17155 = -(((C13968 * C12328) * cnst2) + (C17399 * C19024));
    const double cnst183 = (C17155 * q) * cnst56;
    const double C13747 =
        C19038 - (((C15215 * C12328) * cnst2) + (C17399 * cnst183));
    const double C19022 = (C13747 * q) * cnst56;
    const double C13099 = -(((C12851 * C12320) * cnst2) + (C17393 * C19022));
    const double cnst189 = (C13099 * C17391) * cnst156;
    const double C17464 = C17395 * cnst189;
    const double C7397 = -(((C4524 * C12324) * cnst2) + (C17397 * C17464));
    const double C12541 = C7397 * p;
    const double C12477 =
        (((C8108 * cnst0) - (C12431 * C12661)) - (C12541 * cnst4)) * cnst4;
    const double C14314 =
        -(((C12752 * C12324) * cnst2) + ((C13565 * C17449) * cnst19));
    const double cnst203 = (C14314 * C12730) * cnst19;
    const double C6671 =
        C17634 - (((C8108 * C12320) * cnst2) + (C17393 * cnst203));
    const double C12460 = C6671 * cnst0;
    const double C15156 = -(((C13577 * C12324) * cnst2) + (C17397 * C19023));
    const double cnst213 = (C15156 * q) * cnst56;
    const double cnst215 = (C12910 - cnst213) * cnst2;
    const double C17639 = ae * cnst215;
    const double C17627 = C17416 * C17533;
    const double C17628 = (C17418 * C17460) * ae;
    const double cnst224 =
        ((((xAB * C17627) * cnst2) + ((C17393 * C17628) * cnst19)) * C17461) *
        cnst1;
    const double C13972 = -cnst224;
    const double C15138 =
        -(((C13565 * C12324) * cnst2) + ((C13972 * C17449) * cnst19));
    const double cnst231 = (C15138 * C12730) * cnst19;
    const double C14315 =
        C17639 - (((C14314 * C12320) * cnst2) + (C17393 * cnst231));
    const double cnst235 = (C14315 * C12730) * cnst19;
    const double C9684 = -(((C6671 * C12328) * cnst2) + (C17399 * cnst235));
    const double cnst238 = C9684 * cnst4;
    const double C13443 = -(((C12851 * C12324) * cnst2) + (C17397 * C19022));
    const double C17546 = (C13443 * C17391) * cnst156;
    const double C17494 = C17395 * C17546;
    const double C17636 = (C7413 - C17494) * cnst157;
    const double C17447 = C17393 * C12730;
    const double C13560 = -(((C13577 * C12320) * cnst2) + (C17393 * C19023));
    const double cnst250 = (C13560 * q) * cnst56;
    const double cnst252 = (C12748 - cnst250) * cnst2;
    const double C17620 = ae * cnst252;
    const double C16682 =
        -(((C13565 * C12328) * cnst2) + ((C13972 * C17450) * cnst19));
    const double cnst261 = (C16682 * C12730) * cnst19;
    const double C12855 =
        C17620 - (((C15861 * C12328) * cnst2) + (C17399 * cnst261));
    const double C19013 = C17393 * q;
    const double C19039 = (C13968 - C19024) * cnst157;
    const double C19015 = C17399 * q;
    const double C17420 = bs[5];
    const double C14259 = (cnst52 * C17420) * cnst1;
    const double C17323 =
        -(((C14162 * C12328) * cnst2) + ((C14259 * C19015) * cnst56));
    const double C14096 =
        C19039 - (((C17155 * C12328) * cnst2) + ((C17323 * C19015) * cnst56));
    const double C13807 =
        -(((C13747 * C12320) * cnst2) + ((C14096 * C19013) * cnst56));
    const double cnst283 = (C13807 * C17391) * cnst156;
    const double C17481 = C17395 * cnst283;
    const double C14671 = -(((C12855 * C12324) * cnst2) + (C17397 * C17481));
    const double C8270 =
        C17636 - (((C7397 * C12320) * cnst2) + ((C14671 * C17447) * cnst19));
    const double C12576 = (C8270 * p) * cnst4;
    const double C6735 = (C12460 - (C12431 * cnst238)) - C12576;
    const double C12464 = C6735 * p;
    const double C12563 = C12464 * cnst4;
    const double C2497 = (C12513 - (C12427 * C12477)) - C12563;
    const double cnst296 = (C11215 - cnst84) * cnst2;
    const double C7669 =
        cnst296 - (((C7413 * C12328) * cnst2) + (C17399 * C17494));
    const double C7477 =
        (cnst49 - ((C7413 * C12431) * cnst4)) - ((C7669 * p) * cnst4);
    const double cnst303 = C7397 * cnst4;
    const double cnst307 = (C15215 - cnst183) * cnst2;
    const double C13839 =
        cnst307 - (((C13747 * C12328) * cnst2) + ((C14096 * C19015) * cnst56));
    const double cnst316 = (C12941 - cnst170) * cnst2;
    const double C13458 =
        cnst316 - (((C12851 * C12328) * cnst2) + (C17399 * C19022));
    const double cnst324 =
        (-(((C13458 * C12320) * cnst2) + ((C13839 * C19013) * cnst56))) *
        C17391;
    const double cnst325 = cnst324 * cnst156;
    const double C17466 = C17395 * cnst325;
    const double cnst328 = (C10950 - cnst133) * cnst2;
    const double C4788 =
        cnst328 - (((C4524 * C12328) * cnst2) + (C17399 * C17464));
    const double C9121 = -(((C4788 * C12324) * cnst2) + (C17397 * C17466));
    const double C12557 = C9121 * p;
    const double C7460 = (C12661 - (C12431 * cnst303)) - (C12557 * cnst4);
    const double C19014 = C17397 * q;
    const double C17473 =
        (-(((C13458 * C12324) * cnst2) + ((C13839 * C19014) * cnst56))) *
        C17391;
    const double C17552 = C17473 * cnst156;
    const double C17497 = C17395 * C17552;
    const double C17638 = (C7669 - C17497) * cnst157;
    const double C14178 =
        -(((C14162 * C12320) * cnst2) + ((C14259 * C19013) * cnst56));
    const double cnst356 = (C14178 * C17391) * cnst156;
    const double C17489 = C17395 * cnst356;
    const double C17115 = -(((C13972 * C12328) * cnst2) + (C17399 * C17489));
    const double cnst360 = (C17115 * C12730) * cnst19;
    const double cnst362 = (C16682 - cnst360) * cnst2;
    const double C17629 = (C13972 - C17489) * cnst157;
    const double C17632 = C17420 * C17533;
    const double C17633 = ((bs[6]) * C17460) * ae;
    const double cnst369 =
        ((((xAB * C17632) * cnst2) + ((C17393 * C17633) * cnst19)) * C17461) *
        cnst1;
    const double C14263 = -cnst369;
    const double C17630 = C17418 * C17533;
    const double C17631 = (C17420 * C17460) * ae;
    const double cnst378 =
        ((((xAB * C17630) * cnst2) + ((C17393 * C17631) * cnst19)) * C17461) *
        cnst1;
    const double C14166 = -cnst378;
    const double C17270 =
        -(((C14166 * C12328) * cnst2) + ((C14263 * C17450) * cnst19));
    const double C14100 =
        C17629 - (((C17115 * C12328) * cnst2) + ((C17270 * C17450) * cnst19));
    const double C14019 = -(((C13968 * C12320) * cnst2) + (C17393 * C19024));
    const double cnst394 = (C14019 * q) * cnst56;
    const double cnst396 = (C13560 - cnst394) * cnst2;
    const double C17626 = ae * cnst396;
    const double C13751 =
        C17626 - (((C16682 * C12328) * cnst2) + (C17399 * cnst360));
    const double C13843 =
        cnst362 - (((C13751 * C12328) * cnst2) + ((C14100 * C17450) * cnst19));
    const double cnst407 = (C15861 - cnst261) * cnst2;
    const double C13252 =
        cnst407 - (((C12855 * C12328) * cnst2) + (C17399 * C17481));
    const double C14821 =
        -(((C13252 * C12324) * cnst2) + ((C13843 * C17449) * cnst19));
    const double C12540 =
        (C17638 - (((C9121 * C12320) * cnst2) + ((C14821 * C17447) * cnst19))) *
        p;
    const double C12476 =
        ((cnst238 - ((C8270 * C12431) * cnst4)) - (C12540 * cnst4)) * p;
    const double C12568 = C12476 * cnst4;
    const double C2177 =
        ((C7477 * cnst0) - ((C7460 * C12427) * cnst4)) - C12568;
    const double C660 = C2177 + (zAB * C2497);
    gy[58] += 3 * C660;
    gz[13] += 3 * C660;
    gx[28] += 3 * C660;
    const double C12382 = C5289 * cnst0;
    const double cnst420 = C10950 * cnst4;
    const double C12361 = C4524 * cnst0;
    const double C4587 = (C12382 - (C12431 * cnst420)) - (C17395 * C12361);
    const double C12380 = C4587 * cnst0;
    const double C12428 = C12324 + (de * yCD);
    const double C4144 =
        C17613 - (((C8108 * C12324) * cnst2) + (C17397 * cnst203));
    const double C12346 = C4144 * cnst0;
    const double C12792 =
        C19036 - (((C12910 * C12324) * cnst2) + (C17397 * cnst213));
    const double C15600 = -(((C13968 * C12324) * cnst2) + (C17397 * C19024));
    const double cnst445 = (C15600 * q) * cnst56;
    const double C13717 =
        C19038 - (((C15156 * C12324) * cnst2) + (C17397 * cnst445));
    const double C19021 = (C13717 * q) * cnst56;
    const double C13054 = -(((C12792 * C12320) * cnst2) + (C17393 * C19021));
    const double cnst451 = (C13054 * C17391) * cnst156;
    const double C17463 = C17395 * cnst451;
    const double C9871 = -(((C4144 * C12328) * cnst2) + (C17399 * C17463));
    const double cnst454 = C9871 * cnst4;
    const double C17617 = (C4524 - C17464) * cnst157;
    const double C5921 =
        C17617 - (((C7397 * C12324) * cnst2) + ((C14671 * C17449) * cnst19));
    const double C12452 = (C5921 * p) * cnst4;
    const double C4209 = (C12346 - (C12431 * cnst454)) - C12452;
    const double C12349 = C4209 * p;
    const double C12440 = C12349 * cnst4;
    const double C1696 = (C12380 - (C12428 * C12477)) - C12440;
    const double C4588 =
        (cnst420 - ((C4524 * C12431) * cnst4)) - ((C4788 * p) * cnst4);
    const double C17619 = (C4788 - C17466) * cnst157;
    const double C12420 =
        (C17619 - (((C9121 * C12324) * cnst2) + ((C14821 * C17449) * cnst19))) *
        p;
    const double C12357 =
        ((cnst454 - ((C5921 * C12431) * cnst4)) - (C12420 * cnst4)) * p;
    const double C12442 = C12357 * cnst4;
    const double C1264 =
        ((C4588 * cnst0) - ((C7460 * C12428) * cnst4)) - C12442;
    const double C791 = C1264 + (zAB * C1696);
    gx[26] += 3 * C791;
    gz[11] += 3 * C791;
    gy[56] += 3 * C791;
    const double cnst485 =
        ((((zAB * C17614) * cnst2) + ((C17399 * C17615) * cnst19)) * C17461) *
        cnst1;
    const double C10994 = -cnst485;
    const double C12645 = C10994 * cnst0;
    const double cnst491 = ((C12970 * C12328) * cnst2) + (C17399 * C19012);
    const double C6619 = -cnst491;
    const double cnst493 = (C12941 * q) * cnst56;
    const double cnst495 = (C6619 - cnst493) * cnst2;
    const double C17643 = ae * cnst495;
    const double C9887 =
        C17643 - (((C11215 * C12324) * cnst2) + (C17397 * cnst84));
    const double C12609 = C9887 * cnst0;
    const double C9918 = (C12645 - (C12428 * cnst49)) - (C17395 * C12609);
    const double cnst501 = C9918 * cnst0;
    const double C12665 = C9871 * p;
    const double C12600 =
        (((C10950 * cnst0) - (C12428 * C12661)) - (C12665 * cnst4)) * cnst4;
    const double C9513 =
        C17643 - (((C10950 * C12320) * cnst2) + (C17393 * cnst133));
    const double C12590 = C9513 * cnst0;
    const double C17648 = ae * cnst316;
    const double cnst521 =
        ((((yAB * C17627) * cnst2) + ((C17397 * C17628) * cnst19)) * C17461) *
        cnst1;
    const double C15531 = -cnst521;
    const double C16704 =
        -(((C15123 * C12328) * cnst2) + ((C15531 * C17450) * cnst19));
    const double cnst528 = (C16704 * C12730) * cnst19;
    const double C15920 =
        C17648 - (((C15935 * C12324) * cnst2) + (C17397 * cnst528));
    const double C17506 = (C15920 * C12730) * cnst19;
    const double cnst531 = (C9887 - C17506) * cnst157;
    const double C12796 =
        C17620 - (((C14314 * C12324) * cnst2) + (C17397 * cnst231));
    const double C15768 =
        -(((C14162 * C12324) * cnst2) + ((C14259 * C19014) * cnst56));
    const double C14112 =
        C19039 - (((C15600 * C12324) * cnst2) + ((C15768 * C19014) * cnst56));
    const double C13823 =
        -(((C13717 * C12320) * cnst2) + ((C14112 * C19013) * cnst56));
    const double cnst554 = (C13823 * C17391) * cnst156;
    const double C17482 = C17395 * cnst554;
    const double C16173 = -(((C12796 * C12328) * cnst2) + (C17399 * C17482));
    const double C11053 =
        cnst531 - (((C9871 * C12320) * cnst2) + ((C16173 * C17447) * cnst19));
    const double C12704 = (C11053 * p) * cnst4;
    const double C9545 = (C12590 - (C12428 * cnst238)) - C12704;
    const double C12691 = (C9545 * p) * cnst4;
    const double C3292 = (cnst501 - (C12427 * C12600)) - C12691;
    const double C10054 =
        cnst296 - (((C9887 * C12324) * cnst2) + (C17397 * C17506));
    const double C12617 = C10054 * cnst0;
    const double C9919 =
        (cnst49 - ((C9887 * C12428) * cnst4)) - (C17395 * C12617);
    const double cnst575 = (C15156 - cnst445) * cnst2;
    const double C13777 =
        cnst575 - (((C13717 * C12324) * cnst2) + ((C14112 * C19014) * cnst56));
    const double C13264 =
        cnst215 - (((C12792 * C12324) * cnst2) + (C17397 * C19021));
    const double cnst590 =
        (-(((C13264 * C12320) * cnst2) + ((C13777 * C19013) * cnst56))) *
        C17391;
    const double cnst591 = cnst590 * cnst156;
    const double C17465 = C17395 * cnst591;
    const double cnst594 = (C8108 - cnst203) * cnst2;
    const double C4316 =
        cnst594 - (((C4144 * C12324) * cnst2) + (C17397 * C17463));
    const double C11501 = -(((C4316 * C12328) * cnst2) + (C17399 * C17465));
    const double C12672 = C11501 * p;
    const double C9902 = (C12661 - (C12428 * cnst454)) - (C12672 * cnst4);
    const double C17469 =
        (-(((C13264 * C12328) * cnst2) + ((C13777 * C19015) * cnst56))) *
        C17391;
    const double C17544 = C17469 * cnst156;
    const double C17508 = C17395 * C17544;
    const double C17646 = (C10054 - C17508) * cnst157;
    const double C15574 = -(((C13972 * C12324) * cnst2) + (C17397 * C17489));
    const double cnst619 = (C15574 * C12730) * cnst19;
    const double cnst621 = (C15138 - cnst619) * cnst2;
    const double C15729 =
        -(((C14166 * C12324) * cnst2) + ((C14263 * C17449) * cnst19));
    const double C14084 =
        C17629 - (((C15574 * C12324) * cnst2) + ((C15729 * C17449) * cnst19));
    const double C13721 =
        C17626 - (((C15138 * C12324) * cnst2) + (C17397 * cnst619));
    const double C13781 =
        cnst621 - (((C13721 * C12324) * cnst2) + ((C14084 * C17449) * cnst19));
    const double cnst644 = (C14314 - cnst231) * cnst2;
    const double C13191 =
        cnst644 - (((C12796 * C12324) * cnst2) + (C17397 * C17482));
    const double C16304 =
        -(((C13191 * C12328) * cnst2) + ((C13781 * C17450) * cnst19));
    const double C12662 = (C17646 - (((C11501 * C12320) * cnst2) +
                                     ((C16304 * C17447) * cnst19))) *
                          p;
    const double C12694 =
        (((cnst238 - ((C11053 * C12428) * cnst4)) - (C12662 * cnst4)) * p) *
        cnst4;
    const double C2959 =
        ((C9919 * cnst0) - ((C9902 * C12427) * cnst4)) - C12694;
    const double C487 = C2959 + (yAB * C3292);
    gz[5] += 3 * C487;
    gy[50] += 3 * C487;
    gx[20] += 3 * C487;
    const double C12354 = C4316 * cnst0;
    const double C17618 = (C4316 - C17465) * cnst157;
    const double C12417 = (C17618 - (((C11501 * C12328) * cnst2) +
                                     ((C16304 * C17450) * cnst19))) *
                          p;
    const double C12453 = C12417 * cnst4;
    const double C1144 =
        (C12477 - ((C4209 * C12428) * cnst4)) -
        ((((C12354 - ((C11501 * C12431) * cnst4)) - C12453) * p) * cnst4);
    const double C749 = C1144 + (yAB * C1696);
    gx[21] += 3 * C749;
    gy[51] += 3 * C749;
    gz[6] += 3 * C749;
    const double C15862 =
        C17648 - (((C15861 * C12320) * cnst2) + (C17393 * cnst261));
    const double cnst680 = (C15862 * C12730) * cnst19;
    const double C9496 =
        cnst328 - (((C9513 * C12320) * cnst2) + (C17393 * cnst680));
    const double C12589 = C9496 * cnst0;
    const double C6654 =
        cnst594 - (((C6671 * C12320) * cnst2) + (C17393 * cnst235));
    const double C14035 =
        C19039 - (((C14019 * C12320) * cnst2) + ((C14178 * C19013) * cnst56));
    const double C13671 =
        C19038 - (((C13560 * C12320) * cnst2) + (C17393 * cnst394));
    const double C13687 =
        cnst396 - (((C13671 * C12320) * cnst2) + ((C14035 * C19013) * cnst56));
    const double C12728 =
        C19036 - (((C12748 * C12320) * cnst2) + (C17393 * cnst250));
    const double cnst712 = (C13671 * q) * cnst56;
    const double C12986 =
        cnst252 - (((C12728 * C12320) * cnst2) + (C17393 * cnst712));
    const double cnst718 =
        (-(((C12986 * C12324) * cnst2) + ((C13687 * C19014) * cnst56))) *
        C17391;
    const double cnst719 = cnst718 * cnst156;
    const double C17492 = C17395 * cnst719;
    const double C11009 = -(((C6654 * C12328) * cnst2) + (C17399 * C17492));
    const double C17495 =
        (-(((C12986 * C12328) * cnst2) + ((C13687 * C19015) * cnst56))) *
        C17391;
    const double C17592 = C17495 * cnst156;
    const double C17505 = C17395 * C17592;
    const double C17644 = (C9496 - C17505) * cnst157;
    const double cnst731 = (C15768 * C17391) * cnst156;
    const double C17503 = C17395 * cnst731;
    const double C17642 = (C15531 - C17503) * cnst157;
    const double cnst737 = (C17642 - (((C15574 * C12320) * cnst2) +
                                      ((C15729 * C17447) * cnst19))) *
                           C17447;
    const double C17641 = ae * cnst575;
    const double C15234 =
        C17641 - (((C15138 * C12320) * cnst2) + (C17393 * cnst619));
    const double C15249 =
        cnst621 - (((C15234 * C12320) * cnst2) + (cnst737 * cnst19));
    const double cnst751 = (C15234 * C12730) * cnst19;
    const double C14560 =
        cnst644 - (((C14315 * C12320) * cnst2) + (C17393 * cnst751));
    const double C16158 =
        -(((C14560 * C12328) * cnst2) + ((C15249 * C17450) * cnst19));
    const double C12647 = (C17644 - (((C11009 * C12324) * cnst2) +
                                     ((C16158 * C17449) * cnst19))) *
                          p;
    const double C12703 = C12647 * cnst4;
    const double C2848 =
        (C12600 - ((C9545 * C12427) * cnst4)) -
        ((((C12589 - ((C11009 * C12428) * cnst4)) - C12703) * p) * cnst4);
    const double C445 = C2848 + (xAB * C3292);
    gz[0] += 3 * C445;
    gx[15] += 3 * C445;
    gy[45] += 3 * C445;
    const double C12459 = C6654 * cnst0;
    const double C17635 = (C6654 - C17492) * cnst157;
    const double C12521 = (C17635 - (((C11009 * C12328) * cnst2) +
                                     ((C16158 * C17450) * cnst19))) *
                          p;
    const double C12575 = C12521 * cnst4;
    const double C1951 =
        (C12477 - ((C6735 * C12427) * cnst4)) -
        ((((C12459 - ((C11009 * C12431) * cnst4)) - C12575) * p) * cnst4);
    const double C576 = C1951 + (xAB * C2497);
    gy[48] += 3 * C576;
    gx[18] += 3 * C576;
    gz[3] += 3 * C576;
    const double cnst781 =
        ((((zAB * C17621) * cnst2) + ((C17399 * C17622) * cnst19)) * C17461) *
        cnst1;
    const double C15877 = -cnst781;
    const double C17389 = ae * cnst2;
    const double C17527 = C17389 * C19012;
    const double C17444 = C17389 - 1;
    const double C17526 = C17444 * C12970;
    const double C11331 = ((C17526 - ((C10994 * C12328) * cnst2)) - C17527) -
                          ((C15877 * C17450) * cnst19);
    const double cnst798 =
        ((((zAB * C17624) * cnst2) + ((C17399 * C17625) * cnst19)) * C17461) *
        cnst1;
    const double C16667 = -cnst798;
    const double C17555 = C17389 * C19018;
    const double C17554 = C17444 * C12971;
    const double C15993 = ((C17554 - ((C15877 * C12328) * cnst2)) - C17555) -
                          ((C16667 * C17450) * cnst19);
    const double cnst806 = (C15993 * C12730) * cnst19;
    const double cnst812 = (((C17444 * C6619) - ((C11331 * C12328) * cnst2)) -
                            (C17389 * cnst493)) -
                           (C17399 * cnst806);
    const double C10255 = cnst812 + C17643;
    const double C12624 = C10255 * cnst0;
    const double C10318 =
        (C12645 - (((C6619 * be) + (C11331 * C12431)) * cnst4)) -
        (C17395 * C12624);
    const double C12643 = C10318 * cnst0;
    const double C5626 = -(((C6619 * C12320) * cnst2) + (C17393 * cnst493));
    const double C18475 = C5626 * p;
    const double cnst820 = ((C5285 * C12431) + C18475) * cnst4;
    const double C9840 = cnst820 + C4588;
    const double C12607 = C9840 * cnst4;
    const double C19034 = (C12970 - C19012) * cnst157;
    const double C5238 =
        C19034 - (((C5285 * C12320) * cnst2) + (C17393 * cnst147));
    const double cnst830 = (C12728 * q) * cnst56;
    const double cnst832 = ((C5238 * C12328) * cnst2) + (C17399 * cnst830);
    const double C5642 = -cnst832;
    const double cnst833 = C5642 * be;
    const double C17516 = C17389 * cnst830;
    const double C17515 = C17444 * C5238;
    const double C9777 =
        ((C17515 - ((C9513 * C12328) * cnst2)) - C17516) - (C17399 * cnst680);
    const double cnst849 =
        ((((zAB * C17627) * cnst2) + ((C17399 * C17628) * cnst19)) * C17461) *
        cnst1;
    const double C17072 = -cnst849;
    const double C17572 = C17389 * C19023;
    const double C17571 = C17444 * C13577;
    const double C16733 = ((C17571 - ((C16667 * C12328) * cnst2)) - C17572) -
                          ((C17072 * C17450) * cnst19);
    const double cnst857 = (C16733 * C12730) * cnst19;
    const double cnst863 = (((C17444 * C12941) - ((C15993 * C12328) * cnst2)) -
                            (C17389 * cnst170)) -
                           (C17399 * cnst857);
    const double C15978 = cnst863 + C17648;
    const double C17507 = (C15978 * C12730) * cnst19;
    const double C17645 = (C10255 - C17507) * cnst157;
    const double C17650 = ae * cnst307;
    const double cnst867 = (C17323 * C17391) * cnst156;
    const double C17514 = C17395 * cnst867;
    const double C17581 = C17389 * C19024;
    const double C17580 = C17444 * C13968;
    const double C17161 =
        ((C17580 - ((C17072 * C12328) * cnst2)) - C17581) - (C17399 * C17514);
    const double cnst874 = (C17161 * C12730) * cnst19;
    const double cnst882 = (((C17444 * C15215) - ((C16733 * C12328) * cnst2)) -
                            (C17389 * cnst183)) -
                           (C17399 * cnst874);
    const double C16849 = cnst882 + C17650;
    const double C17511 = (C16849 * C12730) * cnst19;
    const double C16217 = -(((C15978 * C12320) * cnst2) + (C17393 * C17511));
    const double C10239 = -(((C10255 * C12320) * cnst2) + (C17393 * C17507));
    const double C11112 =
        C17645 - (((C10239 * C12320) * cnst2) + ((C16217 * C17447) * cnst19));
    const double C12706 = (C11112 * p) * cnst4;
    const double C9577 =
        (C12590 - ((cnst833 + (C9777 * C12431)) * cnst4)) - C12706;
    const double C12693 = (C9577 * p) * cnst4;
    const double C3457 = (C12643 - (C12427 * C12607)) - C12693;
    const double C6560 = -(((C6619 * C12324) * cnst2) + (C17397 * cnst493));
    const double C18476 = C6560 * p;
    const double cnst901 = ((C6531 * C12431) + C18476) * cnst4;
    const double C17769 = -cnst901;
    const double C18441 = C17769 * cnst0;
    const double C5507 = -(((C6531 * C12320) * cnst2) + (C17393 * cnst66));
    const double cnst914 =
        ((-(((C12941 * C12324) * cnst2) + (C17397 * cnst170))) * C19013) *
        cnst56;
    const double C6575 = -(((C6560 * C12320) * cnst2) + cnst914);
    const double C18471 = C6575 * p;
    const double cnst917 = ((C5507 * C12431) + C18471) * cnst4;
    const double C4939 = -cnst917;
    const double cnst924 = ((C5238 * C12324) * cnst2) + (C17397 * cnst830);
    const double C5523 = -cnst924;
    const double cnst933 =
        ((-(((C12728 * C12328) * cnst2) + (C17399 * cnst712))) * C19014) *
        cnst56;
    const double C18454 = (-(((C5642 * C12324) * cnst2) + cnst933)) * p;
    const double C3993 = -(((C5523 * C12431) + C18454) * cnst4);
    const double C18431 = C3993 * p;
    const double C1365 =
        (C18441 - ((C4939 * C12427) * cnst4)) - (C18431 * cnst4);
    const double C3403 = C2177 - C1365;
    gz[53] += 3 * (C3403 + (yAB * C3457));
    const double C10222 = cnst901 + C7477;
    const double C12636 = (cnst917 + C7460) * p;
    const double C3607 = -(((C10222 * C12427) + C12636) * cnst4);
    gz[18] += 3 * (C3403 + (xAB * C3607));
    const double C3466 = -(((C9840 * C12428) + C12636) * cnst4);
    const double C17711 = -cnst820;
    const double C18442 = C17711 * cnst0;
    const double C5757 =
        C19034 - (((C6531 * C12324) * cnst2) + (C17397 * cnst66));
    const double C19016 = (C12792 * q) * cnst56;
    const double C5772 = -(((C5757 * C12320) * cnst2) + (C17393 * C19016));
    const double cnst961 = ((C5757 * C12328) * cnst2) + (C17399 * C19016);
    const double C6052 = -cnst961;
    const double cnst969 =
        ((-(((C12792 * C12328) * cnst2) + (C17399 * C19021))) * C19013) *
        cnst56;
    const double C6067 = -(((C6052 * C12320) * cnst2) + cnst969);
    const double C18459 = C6067 * p;
    const double C4251 = -(((C5772 * C12431) + C18459) * cnst4);
    const double C18435 = C4251 * p;
    const double C1375 =
        (C18442 - ((C4939 * C12428) * cnst4)) - (C18435 * cnst4);
    const double C3412 = C1264 - C1375;
    gz[51] += 3 * (C3412 + (yAB * C3466));
    const double C12622 = C10222 * cnst4;
    const double cnst976 = C6052 * be;
    const double C17519 = C17389 * C19016;
    const double C17518 = C17444 * C5757;
    const double C10144 =
        ((C17518 - ((C9887 * C12328) * cnst2)) - C17519) - (C17399 * C17506);
    const double C16453 = -(((C15978 * C12324) * cnst2) + (C17397 * C17511));
    const double C10422 = -(((C10255 * C12324) * cnst2) + (C17397 * C17507));
    const double C11617 =
        C17645 - (((C10422 * C12324) * cnst2) + ((C16453 * C17449) * cnst19));
    const double C12712 = (C11617 * p) * cnst4;
    const double C9952 =
        (C12609 - ((cnst976 + (C10144 * C12431)) * cnst4)) - C12712;
    const double C12700 = (C9952 * p) * cnst4;
    const double C3616 = (C12643 - (C12428 * C12622)) - C12700;
    gz[16] += 3 * (C3412 + (xAB * C3616));
    const double C8373 = ((C17526 - ((C8152 * C12324) * cnst2)) - C17527) -
                         ((C14330 * C17449) * cnst19);
    const double C8023 = cnst491 + C9887;
    const double C7196 = -(((C8373 * C12431) + (C8023 * p)) * cnst4);
    const double C12507 = C7196 * cnst0;
    const double C4208 = -(((C4144 * C12431) + C12665) * cnst4);
    const double C6903 = cnst820 + C4208;
    const double C12471 = C6903 * cnst4;
    const double C6842 =
        ((C17515 - ((C6671 * C12324) * cnst2)) - C17516) - (C17397 * cnst235);
    const double C8358 = cnst832 + C11053;
    const double C6825 = -(((C6842 * C12431) + (C8358 * p)) * cnst4);
    const double C12466 = C6825 * p;
    const double C2341 = (C12507 - (C12427 * C12471)) - (C12466 * cnst4);
    const double C12530 = C8373 * cnst0;
    const double C12552 = C8023 * cnst4;
    const double C19017 = (C12851 * q) * cnst56;
    const double C17521 = C17389 * C19017;
    const double C6167 =
        C19034 - (((C6619 * C12328) * cnst2) + (C17399 * cnst493));
    const double C17520 = C17444 * C6167;
    const double C7580 =
        ((C17520 - ((C7413 * C12324) * cnst2)) - C17521) - (C17397 * C17494);
    const double C12502 = C7580 * cnst0;
    const double C7380 = (C12530 - (C12431 * C12552)) - (C17395 * C12502);
    const double C18470 = C5285 * cnst0;
    const double C18455 = C5626 * cnst4;
    const double cnst1042 = ((C6167 * C12320) * cnst2) + (C17393 * C19017);
    const double C6182 = -cnst1042;
    const double C18464 = C6182 * p;
    const double C5121 = (C18470 - (C12431 * C18455)) - (C18464 * cnst4);
    const double C7790 = C4209 - C5121;
    const double C12467 = C6842 * cnst0;
    const double C14431 =
        C17639 - (((C15935 * C12328) * cnst2) + (C17399 * cnst528));
    const double C15448 =
        -(((C13747 * C12324) * cnst2) + ((C14096 * C19014) * cnst56));
    const double cnst1060 = (C15448 * C17391) * cnst156;
    const double C17500 = C17395 * cnst1060;
    const double C17640 = (C14431 - C17500) * cnst157;
    const double C15365 =
        -(((C13751 * C12324) * cnst2) + ((C14100 * C17449) * cnst19));
    const double cnst1071 = (C17640 - (((C14671 * C12320) * cnst2) +
                                       ((C15365 * C17447) * cnst19))) *
                            C17449;
    const double C19037 = (C12851 - C19022) * cnst157;
    const double cnst1078 = (C19037 - (((C13099 * C12320) * cnst2) +
                                       ((C13807 * C19013) * cnst56))) *
                            C17391;
    const double C19035 = (C6167 - C19017) * cnst157;
    const double C6197 =
        C19035 - (((C6182 * C12320) * cnst2) + ((C13099 * C19013) * cnst56));
    const double C8431 = (((C17444 * C6197) - ((C8270 * C12324) * cnst2)) -
                          (cnst1078 * cnst156)) -
                         (cnst1071 * cnst19);
    const double C12578 = (C8431 * p) * cnst4;
    const double C2443 =
        ((C7380 * cnst0) - ((C7790 * C12427) * cnst4)) -
        ((((C12467 - ((C8358 * C12431) * cnst4)) - C12578) * p) * cnst4);
    gy[13] += 3 * (C2443 + (zAB * C2341));
    const double C12506 = C7790 * p;
    const double C2647 = -(((C7380 * C12427) + C12506) * cnst4);
    gy[18] += 3 * (C2443 + (xAB * C2647));
    const double C5242 = ((C17526 - ((C5289 * C12320) * cnst2)) - C17527) -
                         ((C12752 * C17447) * cnst19);
    const double C5065 = cnst491 + C9513;
    const double C3886 = -(((C5242 * C12431) + (C5065 * p)) * cnst4);
    const double C12375 = C3886 * cnst0;
    const double C12648 = C9684 * p;
    const double C6734 = -(((C6671 * C12431) + C12648) * cnst4);
    const double C3997 = cnst901 + C6734;
    const double C12338 = C3997 * cnst4;
    const double C4127 =
        ((C17518 - ((C4144 * C12320) * cnst2)) - C17519) - (C17393 * C17463);
    const double C5877 = cnst961 + C11053;
    const double C4192 = -(((C4127 * C12431) + (C5877 * p)) * cnst4);
    const double C12352 = C4192 * p;
    const double C1378 = (C12375 - (C12428 * C12338)) - (C12352 * cnst4);
    const double C12401 = C5242 * cnst0;
    const double C12406 = C5065 * cnst4;
    const double C4507 =
        ((C17520 - ((C4524 * C12320) * cnst2)) - C17521) - (C17393 * C17464);
    const double C12360 = C4507 * cnst0;
    const double C4095 = (C12401 - (C12431 * C12406)) - (C17395 * C12360);
    const double C18469 = C6531 * cnst0;
    const double C18462 = C6560 * cnst4;
    const double cnst1132 = ((C6167 * C12324) * cnst2) + (C17397 * C19017);
    const double C6385 = -cnst1132;
    const double C18466 = C6385 * p;
    const double C5209 = (C18469 - (C12431 * C18462)) - (C18466 * cnst4);
    const double C4912 = C6735 - C5209;
    const double C12345 = C4127 * cnst0;
    const double C17623 = (C12855 - C17481) * cnst157;
    const double cnst1145 = (C17623 - (((C14671 * C12324) * cnst2) +
                                       ((C15365 * C17449) * cnst19))) *
                            C17447;
    const double cnst1152 = (C19037 - (((C13443 * C12324) * cnst2) +
                                       ((C15448 * C19014) * cnst56))) *
                            C17391;
    const double C9261 =
        C19035 - (((C6385 * C12324) * cnst2) + ((C13443 * C19014) * cnst56));
    const double C5892 = (((C17444 * C9261) - ((C5921 * C12320) * cnst2)) -
                          (cnst1152 * cnst156)) -
                         (cnst1145 * cnst19);
    const double C12451 = (C5892 * p) * cnst4;
    const double C12439 =
        (((C12345 - ((C5877 * C12431) * cnst4)) - C12451) * p) * cnst4;
    const double C1480 =
        ((C4095 * cnst0) - ((C4912 * C12428) * cnst4)) - C12439;
    gx[11] += 3 * (C1480 + (zAB * C1378));
    const double C12373 = C4912 * p;
    const double C1540 = -(((C4095 * C12428) + C12373) * cnst4);
    gx[51] += 3 * (C1480 + (yAB * C1540));
    const double C10865 = cnst59 + C7413;
    const double C12642 =
        (-(((C11331 * C12428) + (C10865 * p)) * cnst4)) * cnst0;
    const double C18474 = C5507 * p;
    const double cnst1173 = ((C5285 * C12428) + C18474) * cnst4;
    const double C4555 = -(((C4524 * C12428) + C12541) * cnst4);
    const double cnst1177 = (cnst1173 + C4555) * cnst4;
    const double C11200 = cnst924 + C8270;
    const double C9793 = -(((C9777 * C12428) + (C11200 * p)) * cnst4);
    const double C3448 = (C12642 - (C12427 * cnst1177)) - ((C9793 * p) * cnst4);
    const double C12668 = C11331 * cnst0;
    const double C12682 = C10865 * cnst4;
    const double cnst1188 = C10144 * cnst4;
    const double C10161 = (C12668 - (C12428 * C12682)) - (p * cnst1188);
    const double C18452 = C5507 * cnst4;
    const double C18457 = C5772 * p;
    const double C4924 = (C18470 - (C12428 * C18452)) - (C18457 * cnst4);
    const double C4556 = (C12361 - (C12428 * cnst303)) - C12452;
    const double C10707 = C4556 - C4924;
    const double C12604 = C9777 * cnst0;
    const double C17145 = -(((C15531 * C12328) * cnst2) + (C17399 * C17503));
    const double cnst1209 = (C17145 * C12730) * cnst19;
    const double C16820 =
        C17650 - (((C16704 * C12324) * cnst2) + (C17397 * cnst1209));
    const double C17512 = (C16820 * C12730) * cnst19;
    const double cnst1212 = (C15920 - C17512) * cnst157;
    const double C17651 = (C17072 - C17514) * cnst157;
    const double cnst1219 =
        ((((yAB * C17632) * cnst2) + ((C17397 * C17633) * cnst19)) * C17461) *
        cnst1;
    const double C15810 = -cnst1219;
    const double cnst1228 =
        ((((yAB * C17630) * cnst2) + ((C17397 * C17631) * cnst19)) * C17461) *
        cnst1;
    const double C15714 = -cnst1228;
    const double C17313 =
        -(((C15714 * C12328) * cnst2) + ((C15810 * C17450) * cnst19));
    const double C17176 =
        C17651 - (((C17145 * C12324) * cnst2) + ((C17313 * C17449) * cnst19));
    const double cnst1242 =
        (-(((C16820 * C12320) * cnst2) + ((C17176 * C17447) * cnst19))) *
        C17447;
    const double cnst1247 =
        (cnst1212 - (((C16173 * C12320) * cnst2) + (cnst1242 * cnst19))) *
        C17450;
    const double cnst1249 = (C12792 - C19021) * cnst157;
    const double cnst1255 = (cnst1249 - (((C13054 * C12320) * cnst2) +
                                         ((C13823 * C19013) * cnst56))) *
                            C17391;
    const double cnst1257 = (C5757 - C19016) * cnst157;
    const double C5787 =
        cnst1257 - (((C5772 * C12320) * cnst2) + ((C13054 * C19013) * cnst56));
    const double C11316 = (((C17444 * C5787) - ((C11053 * C12328) * cnst2)) -
                           (cnst1255 * cnst156)) -
                          (cnst1247 * cnst19);
    const double C12697 =
        (((C12604 - ((C11200 * C12428) * cnst4)) - ((C11316 * p) * cnst4)) *
         p) *
        cnst4;
    const double C3394 =
        ((C10161 * cnst0) - ((C10707 * C12427) * cnst4)) - C12697;
    gz[50] += 3 * (C3394 + (yAB * C3448));
    const double C12641 = C10707 * p;
    const double C3598 = -(((C10161 * C12427) + C12641) * cnst4);
    gz[15] += 3 * (C3394 + (xAB * C3598));
    const double C14388 = ((C17554 - ((C14330 * C12324) * cnst2)) - C17555) -
                          ((C15123 * C17449) * cnst19);
    const double cnst1284 = (C14388 * C12730) * cnst19;
    const double cnst1290 =
        (((C17444 * C6531) - ((C8373 * C12324) * cnst2)) - (C17389 * cnst66)) -
        (C17397 * cnst1284);
    const double C7045 = cnst1290 + C17634;
    const double C12479 = C7045 * cnst0;
    const double C7076 =
        (C12515 - (((C6531 * be) + (C8373 * C12428)) * cnst4)) -
        (C17395 * C12479);
    const double cnst1293 = C8108 * cnst4;
    const double C4176 =
        (cnst1293 - ((C4144 * C12428) * cnst4)) - (C17395 * C12354);
    const double C6888 = cnst1173 + C4176;
    const double C12470 = C6888 * cnst4;
    const double cnst1300 = C5523 * be;
    const double C15161 = ((C17571 - ((C15123 * C12324) * cnst2)) - C17572) -
                          ((C15531 * C17449) * cnst19);
    const double cnst1312 = (C15161 * C12730) * cnst19;
    const double cnst1320 = (((C17444 * C12910) - ((C14388 * C12324) * cnst2)) -
                             (C17389 * cnst213)) -
                            (C17397 * cnst1312);
    const double C14373 = cnst1320 + C17639;
    const double C17493 = (C14373 * C12730) * cnst19;
    const double cnst1321 = (C7045 - C17493) * cnst157;
    const double C15605 =
        ((C17580 - ((C15531 * C12324) * cnst2)) - C17581) - (C17397 * C17503);
    const double cnst1330 = (C15605 * C12730) * cnst19;
    const double cnst1338 = (((C17444 * C15156) - ((C15161 * C12324) * cnst2)) -
                             (C17389 * cnst445)) -
                            (C17397 * cnst1330);
    const double C15278 = cnst1338 + C17641;
    const double C17501 = (C15278 * C12730) * cnst19;
    const double C14627 = -(((C14373 * C12320) * cnst2) + (C17393 * C17501));
    const double C7029 = -(((C7045 * C12320) * cnst2) + (C17393 * C17493));
    const double C8211 =
        cnst1321 - (((C7029 * C12320) * cnst2) + ((C14627 * C17447) * cnst19));
    const double C12574 = (C8211 * p) * cnst4;
    const double C6703 =
        (C12460 - ((cnst1300 + (C6842 * C12428)) * cnst4)) - C12574;
    const double C12561 = (C6703 * p) * cnst4;
    const double C2332 = ((C7076 * cnst0) - (C12427 * C12470)) - C12561;
    const double cnst1353 = ((C6619 * C12428) + C18476) * cnst4;
    const double C18445 = (-cnst1353) * cnst0;
    const double cnst1356 = ((C5626 * C12428) + C18471) * cnst4;
    const double C5105 = -cnst1356;
    const double C4074 = -(((C5642 * C12428) + C18454) * cnst4);
    const double C1517 =
        (C18445 - ((C5105 * C12427) * cnst4)) - ((C4074 * p) * cnst4);
    const double C2434 = C2959 - C1517;
    gy[10] += 3 * (C2434 + (zAB * C2332));
    const double C7319 = cnst1353 + C9919;
    const double C2638 =
        -(((C7319 * C12427) + ((cnst1356 + C9902) * p)) * cnst4);
    gy[15] += 3 * (C2434 + (xAB * C2638));
    const double C12655 = C10603 * p;
    const double C6795 = -(((C8108 * C12431) + C12655) * cnst4);
    const double C12508 = C6795 * cnst0;
    const double cnst1372 = C4939 * be;
    const double cnst1383 =
        ((-(((C14373 * C12328) * cnst2) + (C17399 * C17501))) * C17447) *
        cnst19;
    const double C7302 = -(((C7045 * C12328) * cnst2) + (C17399 * C17493));
    const double C8731 = -(((C7302 * C12320) * cnst2) + cnst1383);
    const double C12543 = C8731 * p;
    const double C7093 = -(((C7029 * C12431) + C12543) * cnst4);
    const double C12485 = C7093 * p;
    const double C2350 =
        (C12508 - ((cnst1372 + (C6903 * C12428)) * cnst4)) - (C12485 * cnst4);
    const double C18439 = C5507 * cnst0;
    const double C6400 =
        -(((C6385 * C12320) * cnst2) + ((C13443 * C19013) * cnst56));
    const double C18465 = C6400 * p;
    const double C18440 =
        ((C18439 - ((C6575 * C12431) * cnst4)) - (C18465 * cnst4)) * p;
    const double cnst1406 = ((C5121 * C12428) + C18440) * cnst4;
    const double C2452 = cnst1406 + C1144;
    gy[11] += 3 * (C2452 + (zAB * C2350));
    const double cnst1407 = C5209 * be;
    const double cnst1412 = C7302 * cnst4;
    const double C17564 = C17389 * C19022;
    const double C17563 = C17444 * C12851;
    const double C14909 =
        ((C17563 - ((C14431 * C12324) * cnst2)) - C17564) - (C17397 * C17500);
    const double cnst1426 =
        (((C17444 * C6385) - ((C7580 * C12324) * cnst2)) - C17546) -
        ((C14909 * C17449) * cnst19);
    const double C8775 = cnst1426 + C17636;
    const double C12582 = (C8775 * p) * cnst4;
    const double C7110 = (C12479 - (C12431 * cnst1412)) - C12582;
    const double C12570 = (C7110 * p) * cnst4;
    const double C2656 =
        (C12513 - ((cnst1407 + (C7380 * C12428)) * cnst4)) - C12570;
    gy[16] += 3 * (C2452 + (xAB * C2656));
    const double C4175 = (C12382 - (C12428 * cnst1293)) - (C17395 * C12346);
    const double cnst1431 = C4175 * cnst0;
    const double cnst1432 = C4924 * be;
    const double C4883 = cnst59 + C6671;
    const double C12398 = C4883 * cnst4;
    const double C3981 = (C12401 - (C12428 * C12398)) - (C17395 * C12345);
    const double C12736 = ((C17554 - ((C12752 * C12320) * cnst2)) - C17555) -
                          ((C13565 * C17447) * cnst19);
    const double cnst1447 = (C12736 * C12730) * cnst19;
    const double cnst1455 =
        (((C17444 * C5285) - ((C5242 * C12320) * cnst2)) - (C17389 * cnst147)) -
        (C17393 * cnst1447);
    const double C3758 = cnst1455 + C17613;
    const double C12323 = C3758 * cnst0;
    const double C13564 = ((C17571 - ((C13565 * C12320) * cnst2)) - C17572) -
                          ((C13972 * C17447) * cnst19);
    const double cnst1465 = (C13564 * C12730) * cnst19;
    const double cnst1473 = (((C17444 * C12748) - ((C12736 * C12320) * cnst2)) -
                             (C17389 * cnst250)) -
                            (C17393 * cnst1465);
    const double C12735 = cnst1473 + C17620;
    const double cnst1475 = (C12735 * C12730) * cnst19;
    const double C3934 = -(((C3758 * C12324) * cnst2) + (C17397 * cnst1475));
    const double cnst1478 = C3934 * cnst4;
    const double cnst1481 = (C4144 - C17463) * cnst157;
    const double C17562 = C17389 * C19021;
    const double C17561 = C17444 * C12792;
    const double C13058 =
        ((C17561 - ((C12796 * C12320) * cnst2)) - C17562) - (C17393 * C17482);
    const double cnst1494 =
        (((C17444 * C5772) - ((C4127 * C12320) * cnst2)) - cnst451) -
        ((C13058 * C17447) * cnst19);
    const double C5348 = cnst1494 + cnst1481;
    const double C12444 = (C5348 * p) * cnst4;
    const double C3790 = (C12323 - (C12428 * cnst1478)) - C12444;
    const double C12430 = (C3790 * p) * cnst4;
    const double C1358 =
        (cnst1431 - ((cnst1432 + (C3981 * C12427)) * cnst4)) - C12430;
    const double C18472 = C6619 * cnst0;
    const double C18460 = C6052 * p;
    const double C5194 = (C18472 - (C12428 * C18462)) - (C18460 * cnst4);
    const double C18443 = C5626 * cnst0;
    const double C18444 =
        ((C18443 - ((C6575 * C12428) * cnst4)) - (C18459 * cnst4)) * p;
    const double cnst1505 = ((C5194 * C12427) + C18444) * cnst4;
    const double C1462 = cnst1505 + C2848;
    gx[10] += 3 * (C1462 + (zAB * C1358));
    const double C9607 = -(((C10950 * C12428) + C12655) * cnst4);
    const double cnst1509 = C9607 * cnst0;
    const double C9544 = -(((C9513 * C12428) + C12648) * cnst4);
    const double C4078 = cnst1353 + C9544;
    const double C4030 = -(((C3758 * C12328) * cnst2) + (C17399 * cnst1475));
    const double C14023 =
        ((C17580 - ((C13972 * C12320) * cnst2)) - C17581) - (C17393 * C17489);
    const double cnst1531 = (C14023 * C12730) * cnst19;
    const double cnst1539 = (((C17444 * C13560) - ((C13564 * C12320) * cnst2)) -
                             (C17389 * cnst394)) -
                            (C17393 * cnst1531);
    const double C13675 = cnst1539 + C17626;
    const double cnst1541 = (C13675 * C12730) * cnst19;
    const double cnst1545 =
        ((-(((C12735 * C12328) * cnst2) + (C17399 * cnst1541))) * C17449) *
        cnst19;
    const double C5495 = -(((C4030 * C12324) * cnst2) + cnst1545);
    const double C12396 = C5495 * p;
    const double C4046 = -(((C4030 * C12428) + C12396) * cnst4);
    const double C1520 =
        (cnst1509 - (((C5105 * be) + (C4078 * C12427)) * cnst4)) -
        ((C4046 * p) * cnst4);
    gx[50] += 3 * (C1462 + (yAB * C1520));
    const double C12635 = C10603 * cnst0;
    const double C12613 = C9902 * p;
    const double C3274 =
        ((cnst1509 - (C12428 * C12600)) + C12635) - (C12613 * cnst4);
    const double C12608 = C9871 * cnst0;
    const double cnst1567 = (C12796 - C17482) * cnst157;
    const double C13283 = (3 * cnst1567) - (((C13191 * C12324) * cnst2) +
                                            ((C13781 * C17449) * cnst19));
    const double C5862 =
        (3 * cnst1481) - (((C4316 * C12324) * cnst2) + (C17397 * C17465));
    const double cnst1585 =
        ((-(((C5862 * C12328) * cnst2) + ((C13283 * C17450) * cnst19))) * p) *
        cnst4;
    const double cnst1586 =
        ((((3 * C12608) - ((C11501 * C12428) * cnst4)) - cnst1585) * p) * cnst4;
    const double C2939 =
        ((C12600 - ((C9902 * C12428) * cnst4)) + C12608) - cnst1586;
    const double C473 = C2939 + (yAB * C3274);
    const double cnst1587 = 1.5 * C473;
    const double cnst1595 =
        (((C11215 * cnst0) - (C12427 * C12661)) - (C12648 * cnst4)) * cnst4;
    const double cnst1597 =
        ((-(((C11215 * C12427) + C12655) * cnst4)) * cnst0) -
        (C12427 * cnst1595);
    const double C12646 = C11009 * p;
    const double C9683 = (C12661 - (C12427 * cnst238)) - (C12646 * cnst4);
    const double C3265 = (cnst1597 + C12635) - ((C9683 * p) * cnst4);
    const double C9869 = -(((C9887 * C12427) + C12665) * cnst4);
    const double C9870 = (C12609 - (C12427 * cnst454)) - C12704;
    const double cnst1620 =
        (((C9869 * cnst0) - ((C9870 * C12427) * cnst4)) + C12608) -
        ((((cnst454 - ((C11053 * C12427) * cnst4)) - C12703) * p) * cnst4);
    const double C590 = cnst1620 + (yAB * C3265);
    const double cnst1621 = 1.5 * C590;
    gz[9] += cnst1621 - cnst1587;
    gy[54] += cnst1621 - cnst1587;
    gx[24] += cnst1621 - cnst1587;
    const double C3916 = -(((C3934 * C12431) + C12396) * cnst4);
    const double C12333 = C3916 * p;
    const double C1368 =
        (C12508 - ((cnst1372 + (C3997 * C12427)) * cnst4)) - (C12333 * cnst4);
    const double cnst1633 = ((C5209 * C12427) + C18440) * cnst4;
    const double C1471 = cnst1633 + C1951;
    gx[13] += 3 * (C1471 + (zAB * C1368));
    const double cnst1634 = C5121 * be;
    const double cnst1639 = C4030 * cnst4;
    const double C13103 =
        ((C17563 - ((C12855 * C12320) * cnst2)) - C17564) - (C17393 * C17481);
    const double cnst1654 =
        (((C17444 * C6182) - ((C4507 * C12320) * cnst2)) - cnst189) -
        ((C13103 * C17447) * cnst19);
    const double C5407 = cnst1654 + C17617;
    const double C12446 = (C5407 * p) * cnst4;
    const double C3822 = (C12323 - (C12431 * cnst1639)) - C12446;
    const double C12433 = (C3822 * p) * cnst4;
    const double C1530 =
        (C12380 - ((cnst1634 + (C4095 * C12427)) * cnst4)) - C12433;
    gx[53] += 3 * (C1471 + (yAB * C1530));
    const double C12493 = C7397 * cnst0;
    const double cnst1664 =
        ((cnst303 - ((C5921 * C12428) * cnst4)) - C12453) * p;
    const double cnst1666 =
        (((C4555 * cnst0) - ((C4556 * C12428) * cnst4)) + C12493) -
        (cnst1664 * cnst4);
    const double C515 = cnst1666 + (zAB * C3274);
    const double cnst1667 = 1.5 * C515;
    const double C7395 = -(((C7413 * C12427) + C12541) * cnst4);
    const double C7396 = (C12494 - (C12427 * cnst303)) - C12576;
    const double cnst1684 =
        (((C7395 * cnst0) - ((C7396 * C12427) * cnst4)) + C12493) -
        ((((cnst303 - ((C8270 * C12427) * cnst4)) - C12575) * p) * cnst4);
    const double C508 = cnst1684 + (zAB * C3265);
    const double cnst1685 = 1.5 * C508;
    gz[14] += cnst1685 - cnst1667;
    gy[59] += cnst1685 - cnst1667;
    gx[29] += cnst1685 - cnst1667;
    const double C12597 = C9684 * cnst0;
    const double cnst1692 =
        (((C9544 * cnst0) - ((C9545 * C12428) * cnst4)) + C12597) - C12694;
    const double C679 = cnst1692 + (xAB * C3274);
    const double cnst1693 = 1.5 * C679;
    const double C14575 =
        ((3 * (C14315 - cnst751)) * cnst157) -
        (((C14560 * C12320) * cnst2) + ((C15249 * C17447) * cnst19));
    const double C8123 = ((3 * (C6671 - cnst235)) * cnst157) -
                         (((C6654 * C12320) * cnst2) + (C17393 * C17492));
    const double cnst1723 =
        ((-(((C8123 * C12328) * cnst2) + ((C14575 * C17450) * cnst19))) * p) *
        cnst4;
    const double cnst1725 =
        ((((3 * C12597) - ((C11009 * C12427) * cnst4)) - cnst1723) * p) * cnst4;
    const double C2821 =
        ((cnst1595 - ((C9683 * C12427) * cnst4)) + C12597) - cnst1725;
    const double C424 = C2821 + (xAB * C3265);
    const double cnst1726 = 1.5 * C424;
    gz[4] += cnst1726 - cnst1693;
    gx[19] += cnst1726 - cnst1693;
    gy[49] += cnst1726 - cnst1693;
    const double C5254 =
        cnst149 - (((C5238 * C12320) * cnst2) + (C17393 * cnst830));
    const double C5538 =
        -(((C5254 * C12324) * cnst2) + ((C12986 * C19014) * cnst56));
    const double cnst1740 = C5538 * be;
    const double C17529 = (C12986 * C17391) * cnst156;
    const double C17528 = C17444 * C5254;
    const double C8167 =
        ((C17528 - ((C6654 * C12324) * cnst2)) - C17529) - (C17397 * C17492);
    const double C17560 = (C13687 * C17391) * cnst156;
    const double C17559 = C17444 * C12986;
    const double C14612 = ((C17559 - ((C14560 * C12324) * cnst2)) - C17560) -
                          ((C15249 * C17449) * cnst19);
    const double cnst1763 =
        (((C17444 * C5538) - ((C8167 * C12324) * cnst2)) - cnst719) -
        ((C14612 * C17449) * cnst19);
    const double C12573 = ((cnst1763 + C17635) * p) * cnst4;
    const double C12560 =
        (((C12459 - ((cnst1740 + (C8167 * C12428)) * cnst4)) - C12573) * p) *
        cnst4;
    const double C1888 = (C12470 - ((C6703 * C12427) * cnst4)) - C12560;
    gy[0] += 3 * (C1888 + (xAB * C2332));
    const double C5657 =
        -(((C5254 * C12328) * cnst2) + ((C12986 * C19015) * cnst56));
    const double cnst1773 = C5657 * be;
    const double C11068 =
        ((C17528 - ((C9496 * C12328) * cnst2)) - C17529) - (C17399 * C17505);
    const double cnst1788 = (C17651 - (((C17115 * C12320) * cnst2) +
                                       ((C17270 * C17447) * cnst19))) *
                            C17447;
    const double C16776 =
        C17650 - (((C16682 * C12320) * cnst2) + (C17393 * cnst360));
    const double C16791 =
        cnst362 - (((C16776 * C12320) * cnst2) + (cnst1788 * cnst19));
    const double cnst1802 = (C16776 * C12730) * cnst19;
    const double C16107 =
        cnst407 - (((C15862 * C12320) * cnst2) + (C17393 * cnst1802));
    const double C16202 = ((C17559 - ((C16107 * C12328) * cnst2)) - C17560) -
                          ((C16791 * C17450) * cnst19);
    const double cnst1815 =
        (((C17444 * C5657) - ((C11068 * C12328) * cnst2)) - C17592) -
        ((C16202 * C17450) * cnst19);
    const double C12705 = ((cnst1815 + C17644) * p) * cnst4;
    const double C12692 =
        (((C12589 - ((cnst1773 + (C11068 * C12431)) * cnst4)) - C12705) * p) *
        cnst4;
    const double C2911 = (C12607 - ((C9577 * C12427) * cnst4)) - C12692;
    gz[48] += 3 * (C2911 + (xAB * C3457));
    const double C5977 =
        cnst68 - (((C5757 * C12324) * cnst2) + (C17397 * C19016));
    const double C8960 =
        -(((C5977 * C12328) * cnst2) + ((C13264 * C19015) * cnst56));
    const double cnst1829 = C8960 * be;
    const double C17540 = (C13264 * C17391) * cnst156;
    const double C17539 = C17444 * C5977;
    const double C11661 =
        ((C17539 - ((C10054 * C12328) * cnst2)) - C17540) - (C17399 * C17508);
    const double cnst1840 = (C16704 - cnst1209) * cnst2;
    const double C16892 =
        cnst1840 - (((C16820 * C12324) * cnst2) + ((C17176 * C17449) * cnst19));
    const double C17566 = (C13777 * C17391) * cnst156;
    const double C17565 = C17444 * C13264;
    const double cnst1849 = (C15935 - cnst528) * cnst2;
    const double C16303 =
        cnst1849 - (((C15920 * C12324) * cnst2) + (C17397 * C17512));
    const double C16468 = ((C17565 - ((C16303 * C12328) * cnst2)) - C17566) -
                          ((C16892 * C17450) * cnst19);
    const double cnst1864 =
        (((C17444 * C8960) - ((C11661 * C12328) * cnst2)) - C17544) -
        ((C16468 * C17450) * cnst19);
    const double C12713 = ((cnst1864 + C17646) * p) * cnst4;
    const double C12701 =
        (((C12617 - ((cnst1829 + (C11661 * C12431)) * cnst4)) - C12713) * p) *
        cnst4;
    const double C3088 = (C12622 - ((C9952 * C12428) * cnst4)) - C12701;
    gz[21] += 3 * (C3088 + (yAB * C3616));
    const double C17548 = (C13458 * C17391) * cnst156;
    const double C6444 =
        cnst495 - (((C6167 * C12328) * cnst2) + (C17399 * C19017));
    const double C17547 = C17444 * C6444;
    const double C6272 =
        ((C17547 - ((C4788 * C12320) * cnst2)) - C17548) - (C17393 * C17466);
    const double C4571 =
        (C12406 - ((C4507 * C12431) * cnst4)) - ((C6272 * p) * cnst4);
    const double C9333 =
        -(((C6444 * C12324) * cnst2) + ((C13458 * C19014) * cnst56));
    const double C18468 = C9333 * p;
    const double C4755 =
        (C18462 - ((C6385 * C12431) * cnst4)) - (C18468 * cnst4);
    const double C18438 = C4755 * p;
    const double C1209 = -(((C4571 * C12428) + (C12476 - C18438)) * cnst4);
    gx[56] += 3 * (C1209 + (zAB * C1540));
    const double C9222 =
        ((C17547 - ((C7669 * C12324) * cnst2)) - C17548) - (C17397 * C17497);
    const double C7565 =
        (C12552 - ((C7580 * C12431) * cnst4)) - ((C9222 * p) * cnst4);
    const double C6459 =
        -(((C6444 * C12320) * cnst2) + ((C13458 * C19013) * cnst56));
    const double C4632 =
        (C18455 - ((C6182 * C12431) * cnst4)) - ((C6459 * p) * cnst4);
    const double C18437 = C4632 * p;
    const double C2233 = -(((C7565 * C12427) + (C12357 - C18437)) * cnst4);
    gy[28] += 3 * (C2233 + (zAB * C2647));
    const double C18473 = C12970 * cnst0;
    const double cnst1914 = C6619 * cnst4;
    const double C18436 = C6167 * cnst0;
    const double C17794 = (C18473 - (C12431 * cnst1914)) - (C17395 * C18436);
    const double C18446 = C17794 * cnst0;
    const double C18424 = C5238 * cnst0;
    const double C18484 = (C6197 * p) * cnst4;
    const double C4091 = (C18424 - ((C5642 * C12431) * cnst4)) - C18484;
    const double C18481 = (C4091 * p) * cnst4;
    const double C1527 = (C18446 - ((C5121 * C12427) * cnst4)) - C18481;
    const double cnst1924 = C2443 + C1527;
    const double C618 = cnst1924 + (yAB * C2497);
    gy[53] += 3 * C618;
    gx[23] += 3 * C618;
    gz[8] += 3 * C618;
    const double C18432 = C5757 * cnst0;
    const double C18485 = (C9261 * p) * cnst4;
    const double C4471 = (C18432 - ((C6052 * C12431) * cnst4)) - C18485;
    const double C18482 = (C4471 * p) * cnst4;
    const double C1693 = (C18446 - ((C5209 * C12428) * cnst4)) - C18482;
    const double C1960 = C1693 + C1480;
    const double C583 = C1960 + (xAB * C1696);
    gy[46] += 3 * C583;
    gx[16] += 3 * C583;
    gz[1] += 3 * C583;
    const double cnst1933 = C6531 * cnst4;
    const double C17736 = (C18473 - (C12428 * cnst1933)) - (C17395 * C18432);
    const double C18483 = (C5787 * p) * cnst4;
    const double C3977 = (C18424 - ((C5523 * C12428) * cnst4)) - C18483;
    const double C18479 = (C3977 * p) * cnst4;
    const double C1355 =
        ((C17736 * cnst0) - ((C4924 * C12427) * cnst4)) - C18479;
    const double C2167 = C1355 + C3394;
    const double C653 = C2167 + (zAB * C3292);
    gy[55] += 3 * C653;
    gx[25] += 3 * C653;
    gz[10] += 3 * C653;
    const double C5805 =
        ((C17539 - ((C4316 * C12320) * cnst2)) - C17540) - (C17393 * C17465);
    const double C18461 = C8960 * p;
    const double C12353 =
        (-(((C5805 * C12431) + (C12662 - C18461)) * cnst4)) * p;
    const double C1035 =
        (C12338 - ((C4192 * C12428) * cnst4)) - (C12353 * cnst4);
    gx[6] += 3 * (C1035 + (yAB * C1378));
    const double C12679 = C11661 * p;
    const double C10162 = (C12682 - (C12428 * cnst1188)) - (C12679 * cnst4);
    const double C5992 =
        -(((C5977 * C12320) * cnst2) + ((C13264 * C19013) * cnst56));
    const double C4221 =
        (C18452 - ((C5772 * C12428) * cnst4)) - ((C5992 * p) * cnst4);
    const double C18434 = C4221 * p;
    const double C3070 = -(((C10162 * C12427) + (cnst1664 - C18434)) * cnst4);
    gz[20] += 3 * (C3070 + (yAB * C3598));
    const double cnst1973 = std::sqrt(3);
    const double C12499 = C7460 * p;
    const double C2479 =
        ((C12508 - (C12431 * C12477)) + C12635) - (C12499 * cnst4);
    const double cnst1983 =
        (((C4208 * cnst0) - ((C4209 * C12431) * cnst4)) + C12608) - C12442;
    const double cnst1984 = cnst1973 * (cnst1983 + (yAB * C2479));
    const double cnst1985 = 0.5 * cnst1973;
    const double cnst1988 = (cnst1985 * C473) + (cnst1985 * C590);
    gy[52] += cnst1984 - cnst1988;
    gx[22] += cnst1984 - cnst1988;
    gz[7] += cnst1984 - cnst1988;
    const double C7761 = cnst141 + C4144;
    const double C12505 = C7761 * cnst0;
    const double C12531 = C7761 * cnst4;
    const double cnst1994 = C5772 * be;
    const double C7212 =
        (((C17518 - ((C7045 * C12324) * cnst2)) - C17519) - (C17397 * C17493)) +
        ((C8373 - cnst1284) * cnst2);
    const double C14759 = (((C17561 - ((C14373 * C12324) * cnst2)) - C17562) -
                           (C17397 * C17501)) +
                          ((C14388 - cnst1312) * cnst2);
    const double C17496 = (C14759 * C12730) * cnst19;
    const double C8659 = -(((C7212 * C12320) * cnst2) + (C17393 * C17496));
    const double C12542 = C8659 * p;
    const double C7060 =
        (C12531 - ((cnst1994 + (C7029 * C12428)) * cnst4)) - (C12542 * cnst4);
    const double C12483 = C7060 * p;
    const double C2314 =
        ((cnst1431 - ((cnst1432 + (C6888 * C12428)) * cnst4)) + C12505) -
        (C12483 * cnst4);
    const double C1497 =
        (C18443 - ((C5105 * C12428) * cnst4)) - (C18444 * cnst4);
    const double C2416 = C2939 - C1497;
    const double C513 = C2416 + (zAB * C2314);
    const double cnst2033 = C6842 * cnst4;
    const double C6840 = (C12530 - (C12427 * C12531)) - (p * cnst2033);
    const double cnst2035 = C6840 * cnst4;
    const double cnst2037 =
        ((-(((C8373 * C12427) + (C7761 * p)) * cnst4)) * cnst0) -
        (C12427 * cnst2035);
    const double C12516 = C8167 * p;
    const double C6841 = (C12531 - (C12427 * cnst2033)) - (C12516 * cnst4);
    const double C2305 = (cnst2037 + C12505) - ((C6841 * p) * cnst4);
    const double cnst2047 = ((C6619 * C12427) + C18475) * cnst4;
    const double C18451 = C5642 * p;
    const double C5060 = (C18472 - (C12427 * C18455)) - (C18451 * cnst4);
    const double C18450 = C5657 * p;
    const double C4024 =
        (C18455 - ((C5642 * C12427) * cnst4)) - (C18450 * cnst4);
    const double C1487 =
        ((((-cnst2047) * cnst0) - ((C5060 * C12427) * cnst4)) + C18443) -
        ((C4024 * p) * cnst4);
    const double C2407 = cnst1620 - C1487;
    const double C506 = C2407 + (zAB * C2305);
    gy[14] += (1.5 * C506) - (1.5 * C513);
    const double C12514 = C8023 * cnst0;
    const double C8819 = -(((C7212 * C12328) * cnst2) + (C17399 * C17496));
    const double C12549 = C8819 * p;
    const double C7320 =
        (C12552 - ((cnst976 + (C7302 * C12428)) * cnst4)) - (C12549 * cnst4);
    const double C2620 =
        ((cnst501 - (((C5194 * be) + (C7319 * C12428)) * cnst4)) + C12514) -
        ((C7320 * p) * cnst4);
    const double C681 = C2416 + (xAB * C2620);
    const double C2611 = (C12514 - (((cnst2047 + C9869) * C12427) * cnst4)) -
                         (((C9870 - C5060) * p) * cnst4);
    const double C674 = C2407 + (xAB * C2611);
    gy[19] += (1.5 * C674) - (1.5 * C681);
    const double C12465 =
        (-(((C8167 * C12431) + (C12647 - C18450)) * cnst4)) * p;
    const double C1897 =
        (C12471 - ((C6825 * C12427) * cnst4)) - (C12465 * cnst4);
    gy[3] += 3 * (C1897 + (xAB * C2341));
    const double C13477 = (3 * C17623) - (((C13252 * C12328) * cnst2) +
                                          ((C13843 * C17450) * cnst19));
    const double C6329 =
        (3 * C17617) - (((C4788 * C12328) * cnst2) + (C17399 * C17466));
    const double cnst2123 =
        ((-(((C6329 * C12324) * cnst2) + ((C13477 * C17449) * cnst19))) * p) *
        cnst4;
    const double C2157 =
        ((C12477 - ((C7460 * C12431) * cnst4)) + C12493) -
        (((((3 * C12493) - ((C9121 * C12431) * cnst4)) - cnst2123) * p) *
         cnst4);
    const double cnst2125 = cnst1973 * (C2157 + (zAB * C2479));
    const double cnst2128 = (cnst1985 * C515) + (cnst1985 * C508);
    gx[27] += cnst2125 - cnst2128;
    gz[12] += cnst2125 - cnst2128;
    gy[57] += cnst2125 - cnst2128;
    const double C10779 = cnst141 + C4524;
    const double C12640 = C10779 * cnst0;
    const double C3430 = (C12640 - (C12428 * cnst1177)) - (C12641 * cnst4);
    const double C17702 = -cnst1173;
    const double C1335 =
        (((C17702 * cnst0) - ((C4924 * C12428) * cnst4)) + C18439) -
        (C18434 * cnst4);
    const double C3376 = cnst1666 - C1335;
    const double C599 = C3376 + (yAB * C3430);
    const double C12669 = C10779 * cnst4;
    const double cnst2146 = C9777 * cnst4;
    const double C9775 = (C12668 - (C12427 * C12669)) - (p * cnst2146);
    const double cnst2148 = C9775 * cnst4;
    const double cnst2150 =
        ((-(((C11331 * C12427) + (C10779 * p)) * cnst4)) * cnst0) -
        (C12427 * cnst2148);
    const double C12650 = C11068 * p;
    const double C9776 = (C12669 - (C12427 * cnst2146)) - (C12650 * cnst4);
    const double C3421 = (cnst2150 + C12640) - ((C9776 * p) * cnst4);
    const double cnst2160 = ((C6531 * C12427) + C18474) * cnst4;
    const double C18449 = C5523 * p;
    const double C4878 = (C18469 - (C12427 * C18452)) - (C18449 * cnst4);
    const double C18448 = C5538 * p;
    const double C3928 =
        (C18452 - ((C5523 * C12427) * cnst4)) - (C18448 * cnst4);
    const double C1325 =
        ((((-cnst2160) * cnst0) - ((C4878 * C12427) * cnst4)) + C18439) -
        ((C3928 * p) * cnst4);
    const double C3367 = cnst1684 - C1325;
    const double C592 = C3367 + (yAB * C3421);
    gz[54] += (1.5 * C592) - (1.5 * C599);
    const double C12644 = C10865 * cnst0;
    const double cnst2176 = C10161 * cnst4;
    const double C3580 =
        ((C12642 - (C12428 * cnst2176)) + C12644) - ((C10162 * p) * cnst4);
    const double C683 = C3376 + (xAB * C3580);
    const double C3571 = (C12644 - (((cnst2160 + C7395) * C12427) * cnst4)) -
                         (((C7396 - C4878) * p) * cnst4);
    const double C676 = C3367 + (xAB * C3571);
    gz[19] += (1.5 * C676) - (1.5 * C683);
    const double C2902 =
        (cnst1177 - ((C9793 * C12427) * cnst4)) -
        (((-(((C11068 * C12428) + (C12521 - C18448)) * cnst4)) * p) * cnst4);
    gz[45] += 3 * (C2902 + (xAB * C3448));
    const double cnst2205 =
        (((C6734 * cnst0) - ((C6735 * C12431) * cnst4)) + C12597) - C12568;
    const double cnst2206 = cnst1973 * (cnst2205 + (xAB * C2479));
    const double cnst2209 = (cnst1985 * C679) + (cnst1985 * C424);
    gx[17] += cnst2206 - cnst2209;
    gy[47] += cnst2206 - cnst2209;
    gz[2] += cnst2206 - cnst2209;
    const double C12372 = C4883 * cnst0;
    const double C3854 = -(((C5242 * C12428) + (C4883 * p)) * cnst4);
    const double C12337 = C3981 * cnst4;
    const double C4159 =
        (C12398 - ((C4127 * C12428) * cnst4)) - ((C5805 * p) * cnst4);
    const double C12350 = C4159 * p;
    const double C1338 =
        (((C3854 * cnst0) - (C12428 * C12337)) + C12372) - (C12350 * cnst4);
    const double C18447 = C6560 * cnst0;
    const double C4455 =
        (C18462 - ((C6052 * C12428) * cnst4)) - (C18461 * cnst4);
    const double C1653 = ((C18445 - ((C5194 * C12428) * cnst4)) + C18447) -
                         ((C4455 * p) * cnst4);
    const double C1444 = cnst1692 - C1653;
    const double C511 = C1444 + (zAB * C1338);
    const double cnst2237 =
        ((C12515 - (C12427 * cnst1293)) - (C17395 * C12460)) * cnst4;
    const double C6652 =
        (cnst1293 - ((C6671 * C12427) * cnst4)) - (C17395 * C12459);
    const double C3932 = cnst2160 + C6652;
    const double cnst2248 =
        ((0.5 * cnst2237) - (((C4878 * be) + (C3932 * C12427)) * cnst4)) +
        C12372;
    const double C3740 = (((C17515 - ((C3758 * C12320) * cnst2)) - C17516) -
                          (C17393 * cnst1475)) +
                         ((C5242 - cnst1447) * cnst2);
    const double cnst2270 = (((C17444 * C12728) - ((C12735 * C12320) * cnst2)) -
                             (C17389 * cnst712)) -
                            (C17393 * cnst1541);
    const double C12990 = cnst2270 + ((C12736 - cnst1465) * cnst2);
    const double C17458 = (C12990 * C12730) * cnst19;
    const double C5304 = -(((C3740 * C12324) * cnst2) + (C17397 * C17458));
    const double C12383 = C5304 * p;
    const double C3933 =
        (C12398 - ((cnst1300 + (C3934 * C12427)) * cnst4)) - (C12383 * cnst4);
    const double C1328 = cnst2248 - ((C3933 * p) * cnst4);
    const double cnst2282 =
        C18447 - (((-(((C6560 * C12427) + C18471) * cnst4)) * C12427) * cnst4);
    const double cnst2288 =
        (((C18447 - ((C6575 * C12427) * cnst4)) - (C18454 * cnst4)) * p) *
        cnst4;
    const double C1643 = cnst2282 - cnst2288;
    const double C1435 = C2821 - C1643;
    const double C504 = C1435 + (zAB * C1328);
    gx[14] += (1.5 * C504) - (1.5 * C511);
    const double C12377 = C5065 * cnst0;
    const double cnst2290 = C4078 * cnst4;
    const double C1500 =
        (C12377 - (C12428 * cnst2290)) - (((C9545 - C5194) * p) * cnst4);
    const double C595 = C1444 + (yAB * C1500);
    const double cnst2299 =
        ((C12645 - (C12427 * cnst420)) - (C17395 * C12590)) * cnst4;
    const double C9494 =
        (cnst420 - ((C9513 * C12427) * cnst4)) - (C17395 * C12589);
    const double C4028 = cnst2047 + C9494;
    const double cnst2310 =
        ((0.5 * cnst2299) - (((C5060 * be) + (C4028 * C12427)) * cnst4)) +
        C12377;
    const double C5363 = -(((C3740 * C12328) * cnst2) + (C17399 * C17458));
    const double C12387 = C5363 * p;
    const double C4029 =
        (C12406 - ((cnst833 + (C4030 * C12427)) * cnst4)) - (C12387 * cnst4);
    const double C1490 = cnst2310 - ((C4029 * p) * cnst4);
    const double C588 = C1435 + (yAB * C1490);
    gx[54] += (1.5 * C588) - (1.5 * C595);
    const double C7109 = -(((C7045 * C12431) + (C7302 * p)) * cnst4);
    const double C12484 = C7109 * cnst0;
    const double cnst2332 = (C14373 - C17501) * cnst157;
    const double C17585 = (C14259 * C17391) * cnst156;
    const double C17584 = C17444 * C14162;
    const double C15773 = ((C17584 - ((C15714 * C12324) * cnst2)) - C17585) -
                          ((C15810 * C17449) * cnst19);
    const double cnst2346 =
        (((C17444 * C15600) - ((C15605 * C12324) * cnst2)) - cnst731) -
        ((C15773 * C17449) * cnst19);
    const double C15635 = cnst2346 + C17642;
    const double cnst2352 =
        (-(((C15278 * C12320) * cnst2) + ((C15635 * C17447) * cnst19))) *
        C17447;
    const double cnst2357 =
        (cnst2332 - (((C14627 * C12320) * cnst2) + (cnst2352 * cnst19))) *
        C17450;
    const double C12537 =
        (-(((C8211 * C12328) * cnst2) + (cnst2357 * cnst19))) * p;
    const double C2009 =
        (C12484 - ((C7093 * C12427) * cnst4)) -
        (((-(((C8211 * C12431) + C12537) * cnst4)) * p) * cnst4);
    gy[8] += 3 * ((C2009 + C1365) + (yAB * C2341));
    const double C1673 = -cnst1505;
    const double cnst2366 = C10422 * cnst4;
    const double C10287 = (C12624 - (C12428 * cnst2366)) - C12712;
    const double C12623 = C10239 * cnst0;
    const double C11904 =
        -(((C10422 * C12320) * cnst2) + ((C16453 * C17447) * cnst19));
    const double C17649 = (C15978 - C17511) * cnst157;
    const double cnst2384 =
        ((((zAB * C17632) * cnst2) + ((C17399 * C17633) * cnst19)) * C17461) *
        cnst1;
    const double cnst2393 =
        ((((zAB * C17630) * cnst2) + ((C17399 * C17631) * cnst19)) * C17461) *
        cnst1;
    const double C17329 =
        ((C17584 - (((-cnst2393) * C12328) * cnst2)) - C17585) -
        (((-cnst2384) * C17450) * cnst19);
    const double cnst2405 =
        (((C17444 * C17155) - ((C17161 * C12328) * cnst2)) - cnst867) -
        ((C17329 * C17450) * cnst19);
    const double C17191 = cnst2405 + C17651;
    const double cnst2411 =
        (-(((C16849 * C12324) * cnst2) + ((C17191 * C17449) * cnst19))) *
        C17449;
    const double cnst2417 =
        ((C17649 - (((C16453 * C12324) * cnst2) + (cnst2411 * cnst19))) *
         C17447) *
        cnst19;
    const double C10271 =
        (C12623 - ((C11904 * C12428) * cnst4)) -
        (((-(((C11617 * C12320) * cnst2) + cnst2417)) * p) * cnst4);
    const double C12625 = C10271 * p;
    const double C3184 = -(((C10287 * C12427) + C12625) * cnst4);
    const double cnst2423 = C3184 + C1673;
    gz[25] += 3 * (cnst2423 + (zAB * C3598));
    const double C10286 = -(((C10255 * C12428) + (C10422 * p)) * cnst4);
    const double C12627 = C10286 * cnst0;
    const double C12686 = C11904 * p;
    const double C10270 = -(((C10239 * C12428) + C12686) * cnst4);
    const double cnst2440 =
        (-(((C16849 * C12320) * cnst2) + ((C17191 * C17447) * cnst19))) *
        C17447;
    const double cnst2446 =
        ((C17649 - (((C16217 * C12320) * cnst2) + (cnst2440 * cnst19))) *
         C17449) *
        cnst19;
    const double C12663 = (-(((C11112 * C12324) * cnst2) + cnst2446)) * p;
    const double C3127 =
        (C12627 - ((C10270 * C12427) * cnst4)) -
        (((-(((C11112 * C12428) + C12663) * cnst4)) * p) * cnst4);
    gz[55] += 3 * ((C3127 + C1517) + (zAB * C3448));
    const double cnst2455 = C6795 * cnst4;
    const double C6718 = -(((C6654 * C12431) + C12646) * cnst4);
    const double C1842 =
        (cnst2455 - ((C6734 * C12427) * cnst4)) - ((C6718 * p) * cnst4);
    const double C156 = C1951 + (zAB * C1842);
    const double C2010 = -(((C7109 * C12427) + C12485) * cnst4);
    const double C12478 = C7029 * cnst0;
    const double C15650 =
        C17642 - (((C17145 * C12328) * cnst2) + ((C17313 * C17450) * cnst19));
    const double C17576 = (C14096 * C17391) * cnst156;
    const double C17575 = C17444 * C13747;
    const double C15307 =
        C17641 - (((C16704 * C12328) * cnst2) + (C17399 * cnst1209));
    const double C15453 = ((C17575 - ((C15307 * C12324) * cnst2)) - C17576) -
                          ((C15650 * C17449) * cnst19);
    const double cnst2496 =
        (((C17444 * C13443) - ((C14909 * C12324) * cnst2)) - cnst1060) -
        ((C15453 * C17449) * cnst19);
    const double C8746 = -(((C8775 * C12320) * cnst2) +
                           (((cnst2496 + C17640) * C17447) * cnst19));
    const double C12481 =
        ((C12478 - ((C8731 * C12431) * cnst4)) - ((C8746 * p) * cnst4)) * p;
    const double C2119 = -(((C7110 * C12427) + C12481) * cnst4);
    const double C282 = C2119 + (zAB * C2010);
    gy[73] += (1.5 * C156) - (1.5 * C282);
    const double C1683 = -cnst1633;
    const double cnst2506 = C2119 + C1683;
    gy[23] += 3 * (cnst2506 + (yAB * C2647));
    const double C4300 = -(((C4316 * C12431) + C12672) * cnst4);
    const double C1036 =
        (cnst2455 - ((C4208 * C12428) * cnst4)) - ((C4300 * p) * cnst4);
    const double C287 = C1144 + (zAB * C1036);
    const double C3821 = -(((C3758 * C12431) + (C4030 * p)) * cnst4);
    const double C862 = -(((C3821 * C12428) + C12333) * cnst4);
    const double C12334 = C3934 * cnst0;
    const double C13811 = ((C17575 - ((C13751 * C12320) * cnst2)) - C17576) -
                          ((C14100 * C17447) * cnst19);
    const double cnst2541 =
        (((C17444 * C13099) - ((C13103 * C12320) * cnst2)) - cnst283) -
        ((C13811 * C17447) * cnst19);
    const double C5571 = -(((C5407 * C12324) * cnst2) +
                           (((cnst2541 + C17623) * C17449) * cnst19));
    const double C12336 =
        ((C12334 - ((C5495 * C12431) * cnst4)) - ((C5571 * p) * cnst4)) * p;
    const double C970 = -(((C3822 * C12428) + C12336) * cnst4);
    const double C161 = C970 + (zAB * C862);
    gx[71] += (1.5 * C161) - (1.5 * C287);
    const double C1537 = -cnst1406;
    const double cnst2551 = C970 + C1537;
    gx[46] += 3 * (cnst2551 + (xAB * C1540));
    const double C12339 = C3821 * cnst0;
    const double C17578 = (C14112 * C17391) * cnst156;
    const double C17577 = C17444 * C13717;
    const double C13827 = ((C17577 - ((C13721 * C12320) * cnst2)) - C17578) -
                          ((C14084 * C17447) * cnst19);
    const double cnst2570 =
        (((C17444 * C13054) - ((C13058 * C12320) * cnst2)) - cnst554) -
        ((C13827 * C17447) * cnst19);
    const double C5614 = -(((C5348 * C12328) * cnst2) +
                           (((cnst2570 + cnst1567) * C17450) * cnst19));
    const double C12404 = C5614 * p;
    const double C916 =
        (C12339 - ((C3916 * C12428) * cnst4)) -
        (((-(((C5348 * C12431) + C12404) * cnst4)) * p) * cnst4);
    gx[1] += 3 * ((C916 + C1375) + (xAB * C1378));
    const double C2323 = (C12505 - (C12431 * C12471)) - (C12506 * cnst4);
    const double C1507 =
        ((C18442 - ((C5121 * C12431) * cnst4)) + C18443) - (C18437 * cnst4);
    const double C2425 = cnst1983 - C1507;
    gy[12] += (cnst1973 * (C2425 + (zAB * C2323))) -
              ((cnst1985 * C513) + (cnst1985 * C506));
    const double C12492 = C7380 * cnst4;
    const double C12501 = C7565 * p;
    const double C2629 =
        ((C12507 - (C12431 * C12492)) + C12514) - (C12501 * cnst4);
    gy[17] += (cnst1973 * (C2425 + (xAB * C2629))) -
              ((cnst1985 * C681) + (cnst1985 * C674));
    const double cnst2606 = C6182 * be;
    const double C10511 = (((C17520 - ((C10255 * C12328) * cnst2)) - C17521) -
                           (C17399 * C17507)) +
                          ((C11331 - cnst806) * cnst2);
    const double C16364 = (((C17563 - ((C15978 * C12328) * cnst2)) - C17564) -
                           (C17399 * C17511)) +
                          ((C15993 - cnst857) * cnst2);
    const double C17509 = (C16364 * C12730) * cnst19;
    const double C11961 = -(((C10511 * C12320) * cnst2) + (C17393 * C17509));
    const double C12687 = C11961 * p;
    const double C10302 =
        (C12669 - ((cnst2606 + (C10239 * C12431)) * cnst4)) - (C12687 * cnst4);
    const double C12629 = C10302 * p;
    const double C3439 =
        ((C12380 - ((cnst1634 + (C9840 * C12431)) * cnst4)) + C12640) -
        (C12629 * cnst4);
    const double C1345 =
        (C18439 - ((C4939 * C12431) * cnst4)) - (C18440 * cnst4);
    const double C3385 = C2157 - C1345;
    gz[52] += (cnst1973 * (C3385 + (yAB * C3439))) -
              ((cnst1985 * C599) + (cnst1985 * C592));
    const double cnst2647 = C6385 * be;
    const double C12062 = -(((C10511 * C12324) * cnst2) + (C17397 * C17509));
    const double C12689 = C12062 * p;
    const double C10407 =
        (C12682 - ((cnst2647 + (C10422 * C12431)) * cnst4)) - (C12689 * cnst4);
    const double C12631 = C10407 * p;
    const double C3589 =
        ((C12513 - ((cnst1407 + (C10222 * C12431)) * cnst4)) + C12644) -
        (C12631 * cnst4);
    gz[17] += (cnst1973 * (C3385 + (xAB * C3589))) -
              ((cnst1985 * C683) + (cnst1985 * C676));
    const double C1348 = (C12372 - (C12431 * C12338)) - (C12373 * cnst4);
    const double C1663 =
        ((C18441 - ((C5209 * C12431) * cnst4)) + C18447) - (C18438 * cnst4);
    const double C1453 = cnst2205 - C1663;
    gx[12] += (cnst1973 * (C1453 + (zAB * C1348))) -
              ((cnst1985 * C511) + (cnst1985 * C504));
    const double C12344 = C4095 * cnst4;
    const double C12366 = C4571 * p;
    const double C1510 =
        ((C12375 - (C12431 * C12344)) + C12377) - (C12366 * cnst4);
    gx[52] += (cnst1973 * (C1453 + (yAB * C1510))) -
              ((cnst1985 * C595) + (cnst1985 * C588));
    const double C4236 =
        (cnst1933 - ((C5757 * C12428) * cnst4)) - ((C5977 * p) * cnst4);
    const double cnst2693 = ((C4236 * C12427) + C18434) * cnst4;
    const double C3850 = -(((C5238 * C12428) + C18449) * cnst4);
    const double C3834 = -(((C5254 * C12428) + C18448) * cnst4);
    const double C836 =
        ((C17702 * cnst4) - ((C3850 * C12427) * cnst4)) - ((C3834 * p) * cnst4);
    const double cnst2706 = C1888 + C836;
    gx[5] += 3 * ((cnst2693 + cnst2706) + (yAB * C1358));
    const double C4647 =
        (cnst1914 - ((C6167 * C12431) * cnst4)) - ((C6444 * p) * cnst4);
    const double cnst2715 = ((C4647 * C12427) + C18437) * cnst4;
    const double C3882 = -(((C5238 * C12431) + C18451) * cnst4);
    const double C3866 = -(((C5254 * C12431) + C18450) * cnst4);
    const double C847 =
        ((C17711 * cnst4) - ((C3882 * C12427) * cnst4)) - ((C3866 * p) * cnst4);
    const double cnst2728 = C2911 + C847;
    gx[58] += 3 * ((cnst2715 + cnst2728) + (zAB * C1530));
    const double C3107 =
        (C12623 - ((C10270 * C12428) * cnst4)) - (C12625 * cnst4);
    const double cnst2734 = C3107 + C1497;
    const double C641 = cnst2734 + (zAB * C3430);
    const double C10237 = -(((C10255 * C12427) + (C10239 * p)) * cnst4);
    const double cnst2741 = C10239 * cnst4;
    const double C10238 = (C12624 - (C12427 * cnst2741)) - C12706;
    const double C3097 =
        (((C10237 * cnst0) - ((C10238 * C12427) * cnst4)) + C12623) -
        ((((cnst2741 - ((C11112 * C12427) * cnst4)) - C12705) * p) * cnst4);
    const double cnst2753 = C3097 + C1487;
    const double C634 = cnst2753 + (zAB * C3421);
    gz[59] += (1.5 * C634) - (1.5 * C641);
    const double cnst2758 = ((C4647 * C12428) + C18438) * cnst4;
    const double C4266 = -(((C5757 * C12431) + C18460) * cnst4);
    const double C4375 = -(((C5977 * C12431) + C18461) * cnst4);
    const double C1032 =
        ((C17769 * cnst4) - ((C4266 * C12428) * cnst4)) - ((C4375 * p) * cnst4);
    const double cnst2771 = C3088 + C1032;
    gy[26] += 3 * ((cnst2758 + cnst2771) + (zAB * C2656));
    const double C12632 = C10422 * cnst0;
    const double cnst2778 =
        C12632 - (((-(((C10422 * C12427) + C12686) * cnst4)) * C12427) * cnst4);
    const double cnst2783 =
        (((C12632 - ((C11904 * C12427) * cnst4)) - (C12663 * cnst4)) * p) *
        cnst4;
    const double C3157 = cnst2778 - cnst2783;
    const double cnst2784 = C3157 + C1643;
    const double C760 = cnst2784 + (zAB * C3571);
    const double C3166 =
        ((C12627 - ((C10287 * C12428) * cnst4)) + C12632) -
        ((((cnst2366 - ((C11617 * C12428) * cnst4)) - C12713) * p) * cnst4);
    const double cnst2796 = C3166 + C1653;
    const double C767 = cnst2796 + (zAB * C3580);
    gz[29] += (1.5 * C760) - (1.5 * C767);
    const double cnst2798 = C4266 * be;
    const double C1025 = -(((cnst2798 + (C4208 * C12427)) + C12352) * cnst4);
    const double C280 = (zAB * C1025) + cnst1924;
    const double cnst2806 = C3882 * be;
    const double C3805 = -(((C3740 * C12431) + C12387) * cnst4);
    const double C851 =
        ((C3886 * cnst4) - ((cnst2806 + (C3821 * C12427)) * cnst4)) -
        ((C3805 * p) * cnst4);
    const double C12322 = C3740 * cnst0;
    const double C17616 = (C3740 - C17458) * cnst157;
    const double C14182 = ((C17584 - ((C14166 * C12320) * cnst2)) - C17585) -
                          ((C14263 * C17447) * cnst19);
    const double cnst2840 =
        (((C17444 * C14019) - ((C14023 * C12320) * cnst2)) - cnst356) -
        ((C14182 * C17447) * cnst19);
    const double cnst2849 = ((C17444 * C13671) - ((C13675 * C12320) * cnst2)) -
                            ((C14035 * C17391) * cnst156);
    const double C13691 =
        (cnst2849 - (((cnst2840 + C17629) * C17447) * cnst19)) +
        ((C13564 - cnst1531) * cnst2);
    const double C13087 =
        -(((C12990 * C12328) * cnst2) + ((C13691 * C17450) * cnst19));
    const double C12388 =
        (C17616 - (((C5363 * C12328) * cnst2) + ((C13087 * C17450) * cnst19))) *
        p;
    const double C12432 =
        (((C12322 - ((C5363 * C12431) * cnst4)) - (C12388 * cnst4)) * p) *
        cnst4;
    const double C961 =
        (C12344 - (((C4091 * be) + (C3822 * C12427)) * cnst4)) - C12432;
    const double C154 = C961 + (zAB * C851);
    gx[73] += (1.5 * C154) - (1.5 * C280);
    const double cnst2863 = C961 + C1527;
    gx[48] += 3 * (cnst2863 + (xAB * C1530));
    const double cnst2864 = C4236 * be;
    const double C1014 = -(((cnst2864 + (C4176 * C12427)) + C12350) * cnst4);
    const double C8858 = (3 * cnst1257) - (((C5977 * C12324) * cnst2) +
                                           ((C13264 * C19014) * cnst56));
    const double C4360 =
        ((3 * C18432) - ((C5977 * C12428) * cnst4)) - ((C8858 * p) * cnst4);
    const double cnst2882 = C4360 * be;
    const double C4177 =
        ((3 * C12346) - ((C4316 * C12428) * cnst4)) - ((C5862 * p) * cnst4);
    const double C13279 = (3 * cnst1249) - (((C13264 * C12324) * cnst2) +
                                            ((C13777 * C19014) * cnst56));
    const double C17542 = (C13279 * C17391) * cnst156;
    const double C17541 = C17444 * C8858;
    const double C5820 = ((C17541 - ((C5862 * C12320) * cnst2)) - C17542) -
                         ((C13283 * C17447) * cnst19);
    const double C12347 =
        (((3 * C12345) - ((C5805 * C12428) * cnst4)) - ((C5820 * p) * cnst4)) *
        p;
    const double C231 =
        (yAB * C1014) - (((cnst2882 + (C4177 * C12427)) + C12347) * cnst4);
    const double cnst2913 = C3850 * be;
    const double C3789 = -(((C3758 * C12428) + (C3934 * p)) * cnst4);
    const double C3773 = -(((C3740 * C12428) + C12383) * cnst4);
    const double C840 =
        ((C3854 * cnst4) - ((cnst2913 + (C3789 * C12427)) * cnst4)) -
        ((C3773 * p) * cnst4);
    const double cnst2940 =
        (-(((C12990 * C12324) * cnst2) + ((C13691 * C17449) * cnst19))) *
        C17449;
    const double C12443 =
        ((C17616 - (((C5304 * C12324) * cnst2) + (cnst2940 * cnst19))) * p) *
        cnst4;
    const double C12429 =
        (((C12322 - ((C5304 * C12428) * cnst4)) - C12443) * p) * cnst4;
    const double C898 =
        (C12337 - (((C3977 * be) + (C3790 * C12427)) * cnst4)) - C12429;
    const double C105 = C898 + (yAB * C840);
    gx[65] += (1.5 * C105) - (1.5 * C231);
    const double cnst2947 = C898 + C1355;
    gx[0] += 3 * (cnst2947 + (xAB * C1358));
    const double C1852 = -(((cnst2806 + (C6734 * C12428)) + C12466) * cnst4);
    const double C163 = C1960 + (zAB * C1852);
    const double C7197 = -(((C7212 * C12431) + C12549) * cnst4);
    const double C2020 =
        ((C7196 * cnst4) - ((cnst2798 + (C7109 * C12428)) * cnst4)) -
        ((C7197 * p) * cnst4);
    const double C12487 = C7212 * cnst0;
    const double C17637 = (C7212 - C17496) * cnst157;
    const double cnst2981 = ((C17577 - ((C15278 * C12324) * cnst2)) - C17578) -
                            ((C15635 * C17449) * cnst19);
    const double C15350 = cnst2981 + ((C15161 - cnst1330) * cnst2);
    const double C14924 =
        -(((C14759 * C12328) * cnst2) + ((C15350 * C17450) * cnst19));
    const double C12550 =
        (C17637 - (((C8819 * C12328) * cnst2) + ((C14924 * C17450) * cnst19))) *
        p;
    const double C12571 =
        (((C12487 - ((C8819 * C12431) * cnst4)) - (C12550 * cnst4)) * p) *
        cnst4;
    const double C2128 =
        (C12492 - (((C4471 * be) + (C7110 * C12428)) * cnst4)) - C12571;
    const double C289 = C2128 + (zAB * C2020);
    gy[71] += (1.5 * C163) - (1.5 * C289);
    const double cnst2994 = C2128 + C1693;
    gy[21] += 3 * (cnst2994 + (yAB * C2656));
    const double C7077 =
        ((C8373 * cnst4) - (((C5757 * be) + (C7045 * C12428)) * cnst4)) -
        (C17395 * C12487);
    const double cnst3003 = C7077 * cnst0;
    const double cnst3017 =
        (-(((C14759 * C12320) * cnst2) + ((C15350 * C17447) * cnst19))) *
        C17447;
    const double C12577 =
        ((C17637 - (((C8659 * C12320) * cnst2) + (cnst3017 * cnst19))) * p) *
        cnst4;
    const double C12468 =
        ((cnst2033 - (((C5787 * be) + (C8211 * C12428)) * cnst4)) - C12577) * p;
    const double C1999 =
        (cnst3003 - ((C7060 * C12427) * cnst4)) - (C12468 * cnst4);
    gy[5] += 3 * ((C1999 + C1355) + (yAB * C2332));
    const double C12634 = C10511 * cnst0;
    const double C10319 =
        ((C11331 * cnst4) - (((C6167 * be) + (C10255 * C12431)) * cnst4)) -
        (C17395 * C12634);
    const double C12628 = C10319 * cnst0;
    const double C17647 = (C10511 - C17509) * cnst157;
    const double cnst3047 = ((C17575 - ((C16849 * C12328) * cnst2)) - C17576) -
                            ((C17191 * C17450) * cnst19);
    const double C16951 = cnst3047 + ((C16733 - cnst874) * cnst2);
    const double C16539 =
        -(((C16364 * C12324) * cnst2) + ((C16951 * C17449) * cnst19));
    const double C12683 = (C17647 - (((C12062 * C12324) * cnst2) +
                                     ((C16539 * C17449) * cnst19))) *
                          p;
    const double C12714 = C12683 * cnst4;
    const double C12620 =
        ((cnst1188 - (((C9261 * be) + (C11617 * C12431)) * cnst4)) - C12714) *
        p;
    const double C3202 =
        (C12628 - ((C10407 * C12428) * cnst4)) - (C12620 * cnst4);
    gz[26] += 3 * ((C3202 + C1693) + (zAB * C3616));
    const double cnst3073 =
        (-(((C16364 * C12320) * cnst2) + ((C16951 * C17447) * cnst19))) *
        C17447;
    const double C12710 =
        ((C17647 - (((C11961 * C12320) * cnst2) + (cnst3073 * cnst19))) * p) *
        cnst4;
    const double C12606 =
        ((cnst2146 - (((C6197 * be) + (C11112 * C12431)) * cnst4)) - C12710) *
        p;
    const double C3137 =
        (C12628 - ((C10302 * C12427) * cnst4)) - (C12606 * cnst4);
    gz[58] += 3 * ((C3137 + C1527) + (zAB * C3457));
    const double cnst3079 = C7476 * cnst4;
    const double C9951 = C17794 + C7380;
    const double cnst3083 = C5977 * be;
    const double C2980 =
        (cnst3079 - ((C9951 * C12428) * cnst4)) -
        (((-(((cnst3083 + (C10054 * C12431)) + C12679) * cnst4)) * p) * cnst4);
    const double C291 = cnst2771 + (zAB * C2980);
    const double C9576 = C17794 + C4095;
    const double C2812 = -(((C9576 * C12428) + C12464) * cnst4);
    const double C1206 = -cnst2758;
    const double cnst3096 = C1209 + C1206;
    const double C165 = (zAB * C2812) + cnst3096;
    gz[71] += (1.5 * C165) - (1.5 * C291);
    const double cnst3101 = ((C3882 * C12428) + C18431) * cnst4;
    const double C858 = -cnst3101;
    gz[46] += 3 * ((xAB * C3466) - (C858 - cnst3096));
    const double cnst3103 = C4587 * cnst4;
    const double cnst3107 = C5254 * be;
    const double C2802 =
        (cnst3103 - ((C9576 * C12427) * cnst4)) -
        (((-(((cnst3107 + (C9496 * C12431)) + C12650) * cnst4)) * p) * cnst4);
    const double C158 = cnst2728 + (zAB * C2802);
    const double C2970 = -(((C9951 * C12427) + C12349) * cnst4);
    const double C1195 = -cnst2715;
    const double cnst3120 = C2233 + C1195;
    const double C284 = (zAB * C2970) + cnst3120;
    gz[73] += (1.5 * C158) - (1.5 * C284);
    const double cnst3125 = ((C4266 * C12427) + C18435) * cnst4;
    const double C1021 = -cnst3125;
    gz[23] += 3 * ((yAB * C3607) - (C1021 - cnst3120));
    const double C12619 = C10144 * cnst0;
    const double C16394 = (3 * cnst1212) - (((C16303 * C12324) * cnst2) +
                                            ((C16892 * C17449) * cnst19));
    const double C11558 =
        (3 * cnst531) - (((C10054 * C12324) * cnst2) + (C17397 * C17508));
    const double C11734 = ((C17541 - ((C11558 * C12328) * cnst2)) - C17542) -
                          ((C16394 * C17450) * cnst19);
    const double cnst3154 = (((3 * C12619) - ((C11661 * C12428) * cnst4)) -
                             ((C11734 * p) * cnst4)) *
                            p;
    const double C3052 = ((cnst2176 - ((C10162 * C12428) * cnst4)) + C12619) -
                         (cnst3154 * cnst4);
    const double C725 = C3052 + (yAB * C3580);
    const double C4140 = -(((C5757 * C12427) + C18457) * cnst4);
    const double C977 =
        (C18432 - ((C4140 * C12427) * cnst4)) -
        ((((C18432 - ((C5772 * C12427) * cnst4)) - C18483) * p) * cnst4);
    const double C4520 = -(((C6167 * C12427) + C18464) * cnst4);
    const double C1151 =
        (C18436 - ((C4520 * C12427) * cnst4)) -
        ((((C18436 - ((C6182 * C12427) * cnst4)) - C18484) * p) * cnst4);
    const double C9064 = cnst1042 + C5921;
    const double cnst3185 =
        C12502 -
        (((-(((C7580 * C12427) + (C9064 * p)) * cnst4)) * C12427) * cnst4);
    const double C2197 =
        cnst3185 -
        ((((C12502 - ((C9064 * C12427) * cnst4)) - C12578) * p) * cnst4);
    const double cnst3191 = C2197 + C1151;
    const double C718 = (cnst3191 - C977) + (yAB * C3571);
    gz[24] += (1.5 * C718) - (1.5 * C725);
    const double C16122 =
        ((3 * (C15862 - cnst1802)) * cnst157) -
        (((C16107 * C12320) * cnst2) + ((C16791 * C17447) * cnst19));
    const double C13002 =
        ((3 * (C12728 - cnst712)) * cnst157) -
        (((C12986 * C12320) * cnst2) + ((C13687 * C19013) * cnst56));
    const double C17531 = (C13002 * C17391) * cnst156;
    const double C5270 =
        ((3 * (C5238 - cnst830)) * cnst157) -
        (((C5254 * C12320) * cnst2) + ((C12986 * C19013) * cnst56));
    const double C17530 = C17444 * C5270;
    const double C10965 = ((3 * (C9513 - cnst680)) * cnst157) -
                          (((C9496 * C12320) * cnst2) + (C17393 * C17505));
    const double C11156 = ((C17530 - ((C10965 * C12328) * cnst2)) - C17531) -
                          ((C16122 * C17450) * cnst19);
    const double cnst3240 = (((3 * C12604) - ((C11068 * C12427) * cnst4)) -
                             ((C11156 * p) * cnst4)) *
                            p;
    const double C2875 =
        ((cnst2148 - ((C9776 * C12427) * cnst4)) + C12604) - (cnst3240 * cnst4);
    const double C550 = C2875 + (xAB * C3421);
    const double C814 = (C18424 - ((C3850 * C12428) * cnst4)) - C18479;
    const double C4617 = -(((C6167 * C12428) + C18466) * cnst4);
    const double C1162 =
        (C18436 - ((C4617 * C12428) * cnst4)) -
        ((((C18436 - ((C6385 * C12428) * cnst4)) - C18485) * p) * cnst4);
    const double C6215 = cnst1132 + C8270;
    const double C4539 = -(((C4507 * C12428) + (C6215 * p)) * cnst4);
    const double C1165 =
        (C12360 - ((C4539 * C12428) * cnst4)) -
        ((((C12360 - ((C6215 * C12428) * cnst4)) - C12451) * p) * cnst4);
    const double cnst3268 = C1165 + C1162;
    const double C557 = (cnst3268 - C814) + (xAB * C3430);
    gz[49] += (1.5 * C550) - (1.5 * C557);
    const double C758 = C2197 + (zAB * C2611);
    const double C988 =
        (((C17736 * cnst4) - ((C4236 * C12428) * cnst4)) + C18432) -
        ((C4360 * p) * cnst4);
    const double cnst3280 = C3052 + C988;
    const double C765 = (cnst3280 - C1162) + (zAB * C2620);
    gy[29] += (1.5 * C758) - (1.5 * C765);
    const double cnst3283 = C1035 + C1032;
    gy[1] += 3 * ((cnst3101 + cnst3283) + (xAB * C2350));
    const double cnst3291 =
        ((C4617 * C12427) + ((-(((C6182 * C12428) + C18465) * cnst4)) * p)) *
        cnst4;
    const double C1184 = -cnst3291;
    const double C1010 = -cnst2693;
    const double cnst3292 = C3070 + C1010;
    gy[25] += 3 * ((zAB * C2638) - (C1184 - cnst3292));
    const double C8285 = ((C17530 - ((C8123 * C12324) * cnst2)) - C17531) -
                         ((C14575 * C17449) * cnst19);
    const double cnst3310 =
        (((3 * C12467) - ((C8167 * C12427) * cnst4)) - ((C8285 * p) * cnst4)) *
        p;
    const double C1861 =
        ((cnst2035 - ((C6841 * C12427) * cnst4)) + C12467) - (cnst3310 * cnst4);
    const double C422 = C1861 + (xAB * C2305);
    const double C991 =
        ((C12337 - ((C4159 * C12428) * cnst4)) + C12345) - (C12347 * cnst4);
    const double cnst3319 = C991 + C988;
    const double C429 = (cnst3319 - C814) + (xAB * C2314);
    gy[4] += (1.5 * C422) - (1.5 * C429);
    const double cnst3322 = C1897 + C847;
    gx[8] += 3 * ((cnst3125 + cnst3322) + (yAB * C1368));
    const double C2960 = -(((C9919 * C12427) + C12613) * cnst4);
    const double C277 = cnst3292 + (zAB * C2960);
    const double C2792 =
        ((C9607 * cnst4) - ((C9544 * C12427) * cnst4)) -
        (((-(((C9496 * C12428) + C12646) * cnst4)) * p) * cnst4);
    const double cnst3338 = C2902 + C836;
    const double C151 = cnst3338 + (zAB * C2792);
    gz[70] += (1.5 * C151) - (1.5 * C277);
    gx[55] += 3 * ((cnst3291 + cnst3338) + (zAB * C1520));
    const double C469 = C991 + (yAB * C1338);
    const double cnst3344 = C5285 * cnst4;
    const double C17677 = (C18473 - (C12427 * cnst3344)) - (C17395 * C18424);
    const double C3753 =
        (cnst3344 - ((C5238 * C12427) * cnst4)) - ((C5254 * p) * cnst4);
    const double C3733 =
        ((3 * C18424) - ((C5254 * C12427) * cnst4)) - ((C5270 * p) * cnst4);
    const double C803 =
        (((C17677 * cnst4) - ((C3753 * C12427) * cnst4)) + C18424) -
        ((C3733 * p) * cnst4);
    const double cnst3366 = C1861 + C803;
    const double C462 = (cnst3366 - C977) + (yAB * C1328);
    gx[9] += (1.5 * C462) - (1.5 * C469);
    const double C637 = C1165 + (zAB * C1500);
    const double cnst3371 = C2875 + C803;
    const double C630 = (cnst3371 - C1151) + (zAB * C1490);
    gx[59] += (1.5 * C630) - (1.5 * C637);
    const double cnst3374 = C4375 * be;
    const double C238 =
        (yAB * C1025) - (((cnst3374 + (C4300 * C12427)) + C12353) * cnst4);
    const double C12395 =
        (-(((C5363 * C12324) * cnst2) + ((C13087 * C17449) * cnst19))) * p;
    const double C12332 = (-(((C5304 * C12431) + C12395) * cnst4)) * p;
    const double C907 = (C12338 - (((C3993 * be) + (C3916 * C12427)) * cnst4)) -
                        (C12332 * cnst4);
    const double C112 = C907 + (yAB * C851);
    gx[68] += (1.5 * C112) - (1.5 * C238);
    const double cnst3397 = C907 + C1365;
    gx[3] += 3 * (cnst3397 + (xAB * C1368));
    const double C273 = (zAB * C1014) + C2959;
    const double C952 =
        (cnst2290 - (((C4074 * be) + (C4046 * C12427)) * cnst4)) -
        (((-(((C5363 * C12428) + C12395) * cnst4)) * p) * cnst4);
    const double C147 = C952 + (zAB * C840);
    gx[70] += (1.5 * C147) - (1.5 * C273);
    const double cnst3413 = C952 + C1517;
    gx[45] += 3 * (cnst3413 + (xAB * C1520));
    const double cnst3414 = C4647 * be;
    const double C1199 = -(((cnst3414 + (C4588 * C12427)) + C12366) * cnst4);
    const double C12185 = (3 * C19035) - (((C6444 * C12328) * cnst2) +
                                          ((C13458 * C19015) * cnst56));
    const double C4849 =
        ((3 * C18436) - ((C6444 * C12431) * cnst4)) - ((C12185 * p) * cnst4);
    const double cnst3432 = C4849 * be;
    const double C4589 =
        ((3 * C12361) - ((C4788 * C12431) * cnst4)) - ((C6329 * p) * cnst4);
    const double C13473 = (3 * C19037) - (((C13458 * C12328) * cnst2) +
                                          ((C13839 * C19015) * cnst56));
    const double C17550 = (C13473 * C17391) * cnst156;
    const double C17549 = C17444 * C12185;
    const double C6287 = ((C17549 - ((C6329 * C12320) * cnst2)) - C17550) -
                         ((C13477 * C17447) * cnst19);
    const double C12363 =
        (((3 * C12360) - ((C6272 * C12431) * cnst4)) - ((C6287 * p) * cnst4)) *
        p;
    const double cnst3461 =
        cnst1973 *
        ((zAB * C1199) - (((cnst3432 + (C4589 * C12427)) + C12363) * cnst4));
    gx[43] += cnst3461 - ((cnst1985 * C280) + (cnst1985 * C154));
    const double cnst3465 = C4617 * be;
    const double C1188 =
        -(((cnst3465 + (C4555 * C12427)) + (C4539 * p)) * cnst4);
    gx[35] += (cnst1973 * ((yAB * C1188) + C2167)) -
              ((cnst1985 * C231) + (cnst1985 * C105));
    const double cnst3477 = C3866 * be;
    const double C79 =
        (xAB * C1852) - (((cnst3477 + (C6718 * C12428)) + C12465) * cnst4);
    const double C12547 =
        (-(((C8819 * C12320) * cnst2) + ((C14924 * C17447) * cnst19))) * p;
    const double C12486 = (-(((C8659 * C12431) + C12547) * cnst4)) * p;
    const double C2019 =
        (C12471 - (((C4251 * be) + (C7093 * C12428)) * cnst4)) -
        (C12486 * cnst4);
    const double C205 = C2019 + (xAB * C2020);
    gy[61] += (1.5 * C79) - (1.5 * C205);
    const double cnst3500 = C2019 + C1375;
    gy[6] += 3 * (cnst3500 + (yAB * C2350));
    const double cnst3501 = C4175 * cnst4;
    const double C6702 = C17736 + C3981;
    const double C1832 =
        (cnst3501 - ((C6702 * C12427) * cnst4)) -
        (((-(((cnst3107 + (C6654 * C12428)) + C12516) * cnst4)) * p) * cnst4);
    const double C149 = (zAB * C1832) + C2848;
    const double C2000 = -(((C7077 * C12427) + C12483) * cnst4);
    const double C7351 =
        ((cnst454 - C18455) - (((C6067 * be) + (C8731 * C12428)) * cnst4)) -
        (C12547 * cnst4);
    const double C2110 = -(((C7320 * C12427) + (C7351 * p)) * cnst4);
    const double C275 = C2110 + (zAB * C2000);
    gy[70] += (1.5 * C149) - (1.5 * C275);
    const double cnst3528 = C2110 + C1673;
    gy[20] += 3 * (cnst3528 + (yAB * C2638));
    const double C2188 = -(((cnst3414 + (C7477 * C12428)) + C12501) * cnst4);
    const double C9178 =
        (3 * C17636) - (((C7669 * C12328) * cnst2) + (C17399 * C17497));
    const double C7478 =
        ((3 * C12494) - ((C7669 * C12431) * cnst4)) - ((C9178 * p) * cnst4);
    const double C15409 =
        cnst1840 - (((C15307 * C12328) * cnst2) + ((C15650 * C17450) * cnst19));
    const double C14820 =
        cnst1849 - (((C14431 * C12328) * cnst2) + (C17399 * C17500));
    const double C15038 = (3 * C17640) - (((C14820 * C12328) * cnst2) +
                                          ((C15409 * C17450) * cnst19));
    const double C9280 = ((C17549 - ((C9178 * C12324) * cnst2)) - C17550) -
                         ((C15038 * C17449) * cnst19);
    const double C12503 =
        (((3 * C12502) - ((C9222 * C12431) * cnst4)) - ((C9280 * p) * cnst4)) *
        p;
    const double cnst3576 =
        cnst1973 *
        ((zAB * C2188) - (((cnst3432 + (C7478 * C12428)) + C12503) * cnst4));
    gy[41] += cnst3576 - ((cnst1985 * C289) + (cnst1985 * C163));
    const double C12688 =
        (-(((C12062 * C12320) * cnst2) + ((C16539 * C17447) * cnst19))) * p;
    const double C10392 =
        ((cnst303 - C18452) - (((C6400 * be) + (C11904 * C12431)) * cnst4)) -
        (C12688 * cnst4);
    const double C12630 = C10392 * p;
    const double C3147 = -(((C10302 * C12428) + C12630) * cnst4);
    const double cnst3595 = C3147 + C1537;
    gz[56] += 3 * (cnst3595 + (zAB * C3466));
    const double C3193 = -(((C10407 * C12427) + C12630) * cnst4);
    const double cnst3600 = C3193 + C1683;
    gz[28] += 3 * (cnst3600 + (zAB * C3607));
    const double C7027 = -(((C7045 * C12427) + (C7029 * p)) * cnst4);
    const double cnst3607 = C7029 * cnst4;
    const double C7028 = (C12479 - (C12427 * cnst3607)) - C12574;
    const double C1970 =
        (C12479 - ((C7027 * C12427) * cnst4)) - ((C7028 * p) * cnst4);
    const double C12489 = C7302 * cnst0;
    const double cnst3618 =
        C12489 - (((-(((C7302 * C12427) + C12543) * cnst4)) * C12427) * cnst4);
    const double cnst3623 =
        (((C12489 - ((C8731 * C12427) * cnst4)) - (C12537 * cnst4)) * p) *
        cnst4;
    const double C2083 = cnst3618 - cnst3623;
    const double C254 = C2083 + (zAB * C1970);
    const double C1812 =
        (C12460 - ((cnst2913 + (C6702 * C12428)) * cnst4)) - C12561;
    const double C135 = (zAB * C1812) + cnst1692;
    const double cnst3641 =
        (((3 * C12460) - ((C6654 * C12427) * cnst4)) - ((C8123 * p) * cnst4)) *
        p;
    const double C1802 =
        ((cnst2237 - ((C6652 * C12427) * cnst4)) + C12460) - (cnst3641 * cnst4);
    const double C128 = C2821 + (zAB * C1802);
    const double C8716 =
        (((C17539 - ((C7212 * C12324) * cnst2)) - C17540) - (C17397 * C17496)) +
        (3 * cnst1321);
    const double C7078 =
        ((3 * C12479) - ((cnst3083 + (C7212 * C12428)) * cnst4)) -
        ((C8716 * p) * cnst4);
    const double C1980 =
        (((C7076 * cnst4) - ((cnst2864 + (C7077 * C12428)) * cnst4)) + C12479) -
        ((C7078 * p) * cnst4);
    const double cnst3676 =
        ((C7319 * cnst4) - (((C4455 * be) + (C7320 * C12428)) * cnst4)) +
        C12489;
    const double cnst3689 = ((C17565 - ((C14759 * C12324) * cnst2)) - C17566) -
                            ((C15350 * C17449) * cnst19);
    const double C14850 = cnst3689 + (3 * cnst2332);
    const double C12551 =
        (-(((C8716 * C12328) * cnst2) + ((C14850 * C17450) * cnst19))) * p;
    const double C7321 =
        ((3 * C12489) - ((cnst1829 + (C8819 * C12428)) * cnst4)) -
        (C12551 * cnst4);
    const double C2092 = cnst3676 - ((C7321 * p) * cnst4);
    const double C261 = C2092 + (zAB * C1980);
    gy[74] += (((0.75 * C128) - (0.75 * C135)) - (0.75 * C254)) + (0.75 * C261);
    const double C116 = (yAB * C2802) + C1951;
    const double C242 = (yAB * C2970) - (cnst1633 - cnst2506);
    gz[68] += (1.5 * C116) - (1.5 * C242);
    const double C999 = (C18432 - ((C4266 * C12431) * cnst4)) - C18482;
    const double C1173 =
        (((C17794 * cnst4) - ((C4647 * C12431) * cnst4)) + C18436) -
        ((C4849 * p) * cnst4);
    const double C2215 =
        ((C12492 - ((C7565 * C12431) * cnst4)) + C12502) - (C12503 * cnst4);
    const double cnst3720 = C2215 + C1173;
    gz[22] += (cnst1973 * ((cnst3720 - C999) + (yAB * C3589))) -
              ((cnst1985 * C725) + (cnst1985 * C718));
    const double C825 = (C18424 - ((C3882 * C12431) * cnst4)) - C18481;
    const double C1176 =
        ((C12344 - ((C4571 * C12431) * cnst4)) + C12360) - (C12363 * cnst4);
    const double cnst3734 = C1176 + C1173;
    gz[47] += (cnst1973 * ((cnst3734 - C825) + (xAB * C3439))) -
              ((cnst1985 * C557) + (cnst1985 * C550));
    const double C207 = (xAB * C2980) + C1144;
    const double C81 = (xAB * C2812) - (cnst1406 - cnst2551);
    gz[61] += (1.5 * C81) - (1.5 * C207);
    gy[27] += (cnst1973 * (C2215 + (zAB * C2629))) -
              ((cnst1985 * C765) + (cnst1985 * C758));
    const double C1002 = (C12345 - ((C4192 * C12431) * cnst4)) - C12439;
    const double cnst3753 = C1002 + C999;
    gy[2] += (cnst1973 * ((cnst3753 - C825) + (xAB * C2323))) -
             ((cnst1985 * C429) + (cnst1985 * C422));
    gx[7] += (cnst1973 * (C1002 + (yAB * C1348))) -
             ((cnst1985 * C469) + (cnst1985 * C462));
    const double cnst3774 = (((3 * C12609) - ((C10054 * C12428) * cnst4)) -
                             ((C11558 * p) * cnst4)) *
                            p;
    const double C2940 =
        (((C9918 * cnst4) - ((C9919 * C12428) * cnst4)) + C12609) -
        (cnst3774 * cnst4);
    const double C263 = cnst3280 + (zAB * C2940);
    const double C2930 =
        (C12609 - ((C9869 * C12427) * cnst4)) - ((C9870 * p) * cnst4);
    const double C256 = cnst3191 + (zAB * C2930);
    const double C2772 = (C12590 - ((C9544 * C12428) * cnst4)) - C12691;
    const double C137 = cnst3268 + (zAB * C2772);
    const double cnst3800 =
        (((3 * C12590) - ((C9496 * C12427) * cnst4)) - ((C10965 * p) * cnst4)) *
        p;
    const double C2762 =
        ((cnst2299 - ((C9494 * C12427) * cnst4)) + C12590) - (cnst3800 * cnst4);
    const double C130 = cnst3371 + (zAB * C2762);
    gz[74] += (((0.75 * C130) - (0.75 * C137)) - (0.75 * C256)) + (0.75 * C263);
    gx[57] += (cnst1973 * (C1176 + (zAB * C1510))) -
              ((cnst1985 * C637) + (cnst1985 * C630));
    const double C203 = cnst3283 + (xAB * C1036);
    const double C77 =
        (C858 - (((C3805 * C12428) + C12332) * cnst4)) + (xAB * C862);
    gx[61] += (1.5 * C77) - (1.5 * C203);
    gx[38] += (cnst1973 * ((yAB * C1199) + C2177)) -
              ((cnst1985 * C238) + (cnst1985 * C112));
    const double cnst3833 = ((-(((C6444 * C12428) + C18468) * cnst4)) * be) +
                            ((-(((C4788 * C12428) + C12557) * cnst4)) * C12427);
    const double cnst3839 =
        (cnst3833 + ((-(((C6272 * C12428) + (C12540 - C18468)) * cnst4)) * p)) *
        cnst4;
    gx[40] += (cnst1973 * ((zAB * C1188) - cnst3839)) -
              ((cnst1985 * C273) + (cnst1985 * C147));
    const double C200 = (xAB * C2970) + cnst1924;
    const double C74 = (C1527 + cnst2863) + (xAB * C2802);
    gz[63] += (1.5 * C74) - (1.5 * C200);
    const double C191 = C1999 + (xAB * C2000);
    const double C65 = (C1355 + cnst2947) + (xAB * C1832);
    gy[60] += (1.5 * C65) - (1.5 * C191);
    gy[31] += (cnst1973 * ((xAB * C2188) + C1264)) -
              ((cnst1985 * C205) + (cnst1985 * C79));
    const double C114 = cnst3322 + (yAB * C1842);
    const double C240 =
        (C1021 - (((C7197 * C12427) + C12486) * cnst4)) + (yAB * C2010);
    gy[68] += (1.5 * C114) - (1.5 * C240);
    const double C7444 = C17736 + C10161;
    const double cnst3866 = C4556 * p;
    const double C2168 = -(((C7444 * C12427) + cnst3866) * cnst4);
    gy[40] += (cnst1973 * ((zAB * C2168) - (cnst1505 - cnst2423))) -
              ((cnst1985 * C275) + (cnst1985 * C149));
    const double C123 = (yAB * C2812) + C1960;
    const double C249 = (C1693 + cnst2994) + (yAB * C2980);
    gz[66] += (1.5 * C123) - (1.5 * C249);
    const double C3128 = -(((C10286 * C12427) + (C10270 * p)) * cnst4);
    const double C10528 = -(((C10511 * C12428) + C12689) * cnst4);
    const double cnst3896 =
        ((C10528 * C12427) + ((-(((C11961 * C12428) + C12688) * cnst4)) * p)) *
        cnst4;
    gz[40] += (cnst1973 * ((C1184 - cnst3896) + (zAB * C3128))) -
              ((cnst1985 * C277) + (cnst1985 * C151));
    const double cnst3900 = C3789 * cnst0;
    const double C13190 = ((C17565 - ((C13191 * C12320) * cnst2)) - C17566) -
                          ((C13781 * C17447) * cnst19);
    const double cnst3921 =
        (((C17444 * C5992) - ((C5805 * C12320) * cnst2)) - cnst591) -
        ((C13190 * C17447) * cnst19);
    const double C3950 = (cnst1478 - ((C5348 * C12428) * cnst4)) -
                         (((cnst3921 + C17618) * p) * cnst4);
    const double C880 = ((cnst3900 - ((C3790 * C12428) * cnst4)) + C12334) -
                        ((C3950 * p) * cnst4);
    const double cnst3922 = C880 + C1335;
    const double C427 = cnst3922 + (xAB * C1338);
    const double cnst3931 =
        ((C3932 * cnst4) - (((C3928 * be) + (C3933 * C12427)) * cnst4)) +
        C12334;
    const double cnst3946 = ((C17559 - ((C12990 * C12320) * cnst2)) - C17560) -
                            ((C13691 * C17447) * cnst19);
    const double C13006 = cnst3946 + ((3 * (C12735 - cnst1541)) * cnst157);
    const double C5258 =
        (((C17528 - ((C3740 * C12320) * cnst2)) - C17529) - (C17393 * C17458)) +
        ((3 * (C3758 - cnst1475)) * cnst157);
    const double C12391 =
        (-(((C5258 * C12324) * cnst2) + ((C13006 * C17449) * cnst19))) * p;
    const double C3935 =
        ((3 * C12334) - ((cnst1740 + (C5304 * C12427)) * cnst4)) -
        (C12391 * cnst4);
    const double C871 = cnst3931 - ((C3935 * p) * cnst4);
    const double cnst3964 = C871 + C1325;
    const double C420 = cnst3964 + (xAB * C1328);
    gx[4] += (1.5 * C420) - (1.5 * C427);
    const double C12341 = C4030 * cnst0;
    const double C12437 =
        (((C12341 - ((C5495 * C12428) * cnst4)) - (C12404 * cnst4)) * p) *
        cnst4;
    const double C934 = (C12341 - ((C4046 * C12428) * cnst4)) - C12437;
    const double cnst3973 = C934 + C1497;
    const double C553 = cnst3973 + (xAB * C1500);
    const double cnst3982 =
        ((C4028 * cnst4) - (((C4024 * be) + (C4029 * C12427)) * cnst4)) +
        C12341;
    const double C12393 =
        (-(((C5258 * C12328) * cnst2) + ((C13006 * C17450) * cnst19))) * p;
    const double C4031 =
        ((3 * C12341) - ((cnst1773 + (C5363 * C12427)) * cnst4)) -
        (C12393 * cnst4);
    const double C925 = cnst3982 - ((C4031 * p) * cnst4);
    const double cnst3996 = C925 + C1487;
    const double C546 = cnst3996 + (xAB * C1490);
    gx[49] += (1.5 * C546) - (1.5 * C553);
    const double C1969 =
        (((C7027 * cnst0) - ((C7028 * C12427) * cnst4)) + C12478) -
        ((((cnst3607 - ((C8211 * C12427) * cnst4)) - C12573) * p) * cnst4);
    const double cnst4009 = C1969 + C1325;
    const double C464 = cnst4009 + (yAB * C2305);
    const double cnst4030 =
        ((-(((C8716 * C12320) * cnst2) + ((C14850 * C17447) * cnst19))) * p) *
        cnst4;
    const double C7061 =
        ((3 * C12478) - (((C5992 * be) + (C8659 * C12428)) * cnst4)) - cnst4030;
    const double C12480 = C7061 * p;
    const double C1979 =
        ((C12470 - (((C4221 * be) + (C7060 * C12428)) * cnst4)) + C12478) -
        (C12480 * cnst4);
    const double cnst4032 = C1979 + C1335;
    const double C471 = cnst4032 + (yAB * C2314);
    gy[9] += (1.5 * C464) - (1.5 * C471);
    const double C107 = cnst2706 + (yAB * C1832);
    const double C233 =
        (C1010 - (((C7078 * C12427) + C12480) * cnst4)) + (yAB * C2000);
    gy[65] += (1.5 * C107) - (1.5 * C233);
    const double C1990 = (C12479 - ((C7109 * C12431) * cnst4)) - C12570;
    const double C17570 = (C13839 * C17391) * cnst156;
    const double C17569 = C17444 * C13458;
    const double C14995 = ((C17569 - ((C14820 * C12324) * cnst2)) - C17570) -
                          ((C15409 * C17449) * cnst19);
    const double cnst4065 =
        (((C17444 * C9333) - ((C9222 * C12324) * cnst2)) - C17552) -
        ((C14995 * C17449) * cnst19);
    const double C7336 = (cnst1412 - ((C8775 * C12431) * cnst4)) -
                         (((cnst4065 + C17638) * p) * cnst4);
    const double C2101 = ((C12484 - ((C7110 * C12431) * cnst4)) + C12489) -
                         ((C7336 * p) * cnst4);
    const double C268 = C2101 + (zAB * C1990);
    const double cnst4067 = 0.25 * cnst1973;
    const double cnst4068 = cnst4067 * C254;
    const double C1822 = (C12460 - ((C6734 * C12431) * cnst4)) - C12563;
    const double C142 = cnst2205 + (zAB * C1822);
    const double cnst4074 = cnst4067 * C135;
    const double cnst4075 = cnst4067 * C128;
    const double cnst4079 = cnst4067 * C261;
    gy[72] +=
        ((((cnst1985 * C142) - (cnst4074 + cnst4075)) + cnst4068) + cnst4079) -
        (cnst1985 * C268);
    const double cnst4082 = C2083 + C1643;
    const double C716 = cnst4082 + (yAB * C2611);
    const double cnst4085 = C2092 + C1653;
    const double C723 = cnst4085 + (yAB * C2620);
    gy[24] += (1.5 * C716) - (1.5 * C723);
    const double cnst4110 = ((C17569 - ((C16364 * C12328) * cnst2)) - C17570) -
                            ((C16951 * C17450) * cnst19);
    const double C16582 = cnst4110 + (3 * C17649);
    const double C12018 = (((C17547 - ((C10511 * C12328) * cnst2)) - C17548) -
                           (C17399 * C17509)) +
                          (3 * C17645);
    const double cnst4124 =
        ((-(((C12018 * C12320) * cnst2) + ((C16582 * C17447) * cnst19))) * p) *
        cnst4;
    const double C10303 =
        ((3 * C12623) - (((C6459 * be) + (C11961 * C12431)) * cnst4)) -
        cnst4124;
    const double C12626 = C10303 * p;
    const double C3117 =
        ((C12607 - (((C4632 * be) + (C10302 * C12431)) * cnst4)) + C12623) -
        (C12626 * cnst4);
    const double cnst4126 = C3117 + C1507;
    gz[57] += (cnst1973 * (cnst4126 + (zAB * C3439))) -
              ((cnst1985 * C641) + (cnst1985 * C634));
    const double C3138 = -(((C10319 * C12427) + C12629) * cnst4);
    const double C10320 =
        ((3 * C12624) - (((C6444 * be) + (C10511 * C12431)) * cnst4)) -
        ((C12018 * p) * cnst4);
    const double cnst4147 =
        cnst1973 *
        ((C1195 - (((C10320 * C12427) + C12626) * cnst4)) + (zAB * C3138));
    gz[43] += cnst4147 - ((cnst1985 * C284) + (cnst1985 * C158));
    const double cnst4170 =
        ((-(((C12018 * C12324) * cnst2) + ((C16582 * C17449) * cnst19))) * p) *
        cnst4;
    const double C10454 =
        ((3 * C12632) - (((C9333 * be) + (C12062 * C12431)) * cnst4)) -
        cnst4170;
    const double C12633 = C10454 * p;
    const double C3175 =
        ((C12622 - (((C4755 * be) + (C10407 * C12431)) * cnst4)) + C12632) -
        (C12633 * cnst4);
    const double cnst4172 = C3175 + C1663;
    gz[27] += (cnst1973 * (cnst4172 + (zAB * C3589))) -
              ((cnst1985 * C767) + (cnst1985 * C760));
    const double C3148 = -(((C10319 * C12428) + C12631) * cnst4);
    const double cnst4185 =
        cnst1973 *
        ((C1206 - (((C10320 * C12428) + C12633) * cnst4)) + (zAB * C3148));
    gz[41] += cnst4185 - ((cnst1985 * C291) + (cnst1985 * C165));
    gz[38] += (cnst1973 * (C3193 + (yAB * C3138))) -
              ((cnst1985 * C242) + (cnst1985 * C116));
    gz[31] += (cnst1973 * (C3147 + (xAB * C3148))) -
              ((cnst1985 * C207) + (cnst1985 * C81));
    const double C1210 = -(((C4588 * C12428) + C12499) * cnst4);
    gx[31] += (cnst1973 * (cnst3096 + (xAB * C1210))) -
              ((cnst1985 * C203) + (cnst1985 * C77));
    const double C198 = C2009 + (xAB * C2010);
    const double C72 = (C1365 + cnst3397) + (xAB * C1842);
    gy[63] += (1.5 * C72) - (1.5 * C198);
    const double C193 = C2959 + (xAB * C2960);
    const double C67 = (C1517 + cnst3413) + (xAB * C2792);
    gz[60] += (1.5 * C67) - (1.5 * C193);
    gz[33] += (cnst1973 * (C3137 + (xAB * C3138))) -
              ((cnst1985 * C200) + (cnst1985 * C74));
    gy[30] += (cnst1973 * (C2167 + (xAB * C2168))) -
              ((cnst1985 * C191) + (cnst1985 * C65));
    const double C119 = C916 + (yAB * C862);
    const double C245 = (C1375 + cnst3500) + (yAB * C1036);
    gx[66] += (1.5 * C119) - (1.5 * C245);
    const double C2178 = -(((C7477 * C12427) + C12499) * cnst4);
    gy[38] += (cnst1973 * (cnst3120 + (yAB * C2178))) -
              ((cnst1985 * C240) + (cnst1985 * C114));
    const double C109 = C2848 + (yAB * C2792);
    const double C235 = (yAB * C2960) - (cnst1505 - cnst3528);
    gz[65] += (1.5 * C109) - (1.5 * C235);
    gz[36] += (cnst1973 * (C3202 + (yAB * C3148))) -
              ((cnst1985 * C249) + (cnst1985 * C123));
    gx[41] += (cnst1973 * ((zAB * C1210) - (cnst1406 - cnst3595))) -
              ((cnst1985 * C287) + (cnst1985 * C161));
    gy[43] += (cnst1973 * ((zAB * C2178) - (cnst1633 - cnst3600))) -
              ((cnst1985 * C282) + (cnst1985 * C156));
    const double C189 = (xAB * C1014) + cnst2706;
    const double C839 =
        ((3 * cnst3900) - (((C3834 * be) + (C3773 * C12427)) * cnst4)) -
        (((-(((C5258 * C12428) + C12391) * cnst4)) * p) * cnst4);
    const double C63 = (C839 + C836) + (xAB * C840);
    gx[60] += (1.5 * C63) - (1.5 * C189);
    const double C889 =
        (C12334 - ((C3916 * C12431) * cnst4)) - (C12336 * cnst4);
    const double cnst4276 = C889 + C1345;
    gx[2] += (cnst1973 * (cnst4276 + (xAB * C1348))) -
             ((cnst1985 * C427) + (cnst1985 * C420));
    const double C196 = (xAB * C1025) + cnst3322;
    const double C850 =
        ((3 * C12339) - ((cnst3477 + (C3805 * C12427)) * cnst4)) -
        (((-(((C5258 * C12431) + C12393) * cnst4)) * p) * cnst4);
    const double C70 = (C850 + C847) + (xAB * C851);
    gx[63] += (1.5 * C70) - (1.5 * C196);
    const double C992 = ((cnst3501 - ((C4176 * C12428) * cnst4)) + C12346) -
                        ((C4177 * p) * cnst4);
    const double C259 = C2939 + (zAB * C992);
    const double cnst4314 =
        (((C12346 - ((cnst1994 + (C4127 * C12427)) * cnst4)) - C12444) * p) *
        cnst4;
    const double C981 =
        (C12346 - (((C4140 * be) + ((C17677 + C6840) * C12427)) * cnst4)) -
        cnst4314;
    const double C252 = (zAB * C981) + cnst1620;
    const double C818 = (C12323 - ((C3789 * C12428) * cnst4)) - C12430;
    const double C133 = C934 + (zAB * C818);
    const double C3757 =
        (C12382 - (((C5285 * be) + (C5242 * C12427)) * cnst4)) -
        (C17395 * C12323);
    const double C3738 =
        ((C5242 * cnst4) - (((C5238 * be) + (C3758 * C12427)) * cnst4)) -
        (C17395 * C12322);
    const double cnst4341 =
        ((C3757 * cnst4) - (((C3753 * be) + (C3738 * C12427)) * cnst4)) +
        C12323;
    const double C3739 =
        ((3 * C12323) - ((cnst3107 + (C3740 * C12427)) * cnst4)) -
        ((C5258 * p) * cnst4);
    const double C807 = cnst4341 - ((C3739 * p) * cnst4);
    const double C126 = C925 + (zAB * C807);
    gx[74] += (((0.75 * C126) - (0.75 * C133)) - (0.75 * C252)) + (0.75 * C259);
    const double C13251 = ((C17569 - ((C13252 * C12320) * cnst2)) - C17570) -
                          ((C13843 * C17447) * cnst19);
    const double cnst4376 =
        (((C17444 * C6459) - ((C6272 * C12320) * cnst2)) - cnst325) -
        ((C13251 * C17447) * cnst19);
    const double C4062 = (cnst1639 - ((C5407 * C12431) * cnst4)) -
                         (((cnst4376 + C17619) * p) * cnst4);
    const double C943 = ((C12339 - ((C3822 * C12431) * cnst4)) + C12341) -
                        ((C4062 * p) * cnst4);
    const double cnst4377 = C943 + C1507;
    gx[47] += (cnst1973 * (cnst4377 + (xAB * C1510))) -
              ((cnst1985 * C553) + (cnst1985 * C546));
    const double C1989 =
        (C12478 - ((C7093 * C12431) * cnst4)) - (C12481 * cnst4);
    const double cnst4386 = C1989 + C1345;
    gy[7] += (cnst1973 * (cnst4386 + (yAB * C2323))) -
             ((cnst1985 * C471) + (cnst1985 * C464));
    const double C210 = (C1325 + cnst4009) + (yAB * C981);
    const double C91 = C880 + (yAB * C818);
    const double C84 = C871 + (yAB * C807);
    const double C217 = (C1335 + cnst4032) + (yAB * C992);
    gx[69] += (((0.75 * C84) - (0.75 * C91)) - (0.75 * C210)) + (0.75 * C217);
    gy[35] += (cnst1973 * ((yAB * C2168) + cnst3292)) -
              ((cnst1985 * C233) + (cnst1985 * C107));
    const double C121 = (yAB * C1852) + cnst3283;
    const double C2074 =
        ((3 * C12484) - ((cnst3374 + (C7197 * C12428)) * cnst4)) -
        (((-(((C8716 * C12431) + C12551) * cnst4)) * p) * cnst4);
    const double C247 = (C2074 + C1032) + (yAB * C2020);
    gy[66] += (1.5 * C121) - (1.5 * C247);
    const double cnst4430 =
        (((C12494 - ((cnst2647 + (C7580 * C12428)) * cnst4)) - C12582) * p) *
        cnst4;
    const double C2148 =
        (C12494 - ((cnst3465 + (C7444 * C12428)) * cnst4)) - cnst4430;
    const double C387 = (C1653 + cnst2796) + (zAB * C2148);
    const double C2138 =
        (C12494 - ((C7395 * C12427) * cnst4)) - ((C7396 * p) * cnst4);
    const double C380 = (C1643 + cnst2784) + (zAB * C2138);
    gy[44] +=
        ((((cnst4074 - cnst4075) - cnst4068) + cnst4079) + (cnst1985 * C380)) -
        (cnst1985 * C387);
    const double cnst4445 = C2101 + C1663;
    gy[22] += (cnst1973 * (cnst4445 + (yAB * C2629))) -
              ((cnst1985 * C723) + (cnst1985 * C716));
    const double C95 = cnst1692 + (yAB * C2772);
    const double C88 = C2821 + (yAB * C2762);
    const double C214 = (C1643 + cnst4082) + (yAB * C2930);
    const double C221 = (C1653 + cnst4085) + (yAB * C2940);
    gz[69] += (((0.75 * C88) - (0.75 * C95)) - (0.75 * C214)) + (0.75 * C221);
    const double C3108 =
        (C12624 - ((C10286 * C12428) * cnst4)) - ((C10287 * p) * cnst4);
    const double C3220 =
        (C12634 - ((C10528 * C12428) * cnst4)) -
        ((((C12634 - ((C12062 * C12428) * cnst4)) - C12714) * p) * cnst4);
    const double C389 = (C3220 + C1162) + (zAB * C3108);
    const double C3098 =
        (C12624 - ((C10237 * C12427) * cnst4)) - ((C10238 * p) * cnst4);
    const double cnst4487 =
        C12634 - (((-(((C10511 * C12427) + C12687) * cnst4)) * C12427) * cnst4);
    const double C3211 =
        cnst4487 -
        ((((C12634 - ((C11961 * C12427) * cnst4)) - C12710) * p) * cnst4);
    const double C382 = (C3211 + C1151) + (zAB * C3098);
    const double cnst4495 = cnst4067 * C263;
    const double cnst4496 = cnst4067 * C256;
    const double cnst4497 = cnst4067 * C137;
    const double cnst4498 = cnst4067 * C130;
    gz[44] +=
        ((((cnst4497 - cnst4498) - cnst4496) + cnst4495) + (cnst1985 * C382)) -
        (cnst1985 * C389);
    const double C2950 =
        (C12609 - ((cnst2798 + (C9951 * C12431)) * cnst4)) - C12700;
    const double C270 = (zAB * C2950) + cnst3720;
    const double C2782 =
        (C12590 - ((cnst2806 + (C9576 * C12431)) * cnst4)) - C12693;
    const double C144 = (zAB * C2782) + cnst3734;
    gz[72] +=
        ((((cnst1985 * C144) - (cnst4497 + cnst4498)) + cnst4496) + cnst4495) -
        (cnst1985 * C270);
    gy[33] += (cnst1973 * (C2177 + (xAB * C2178))) -
              ((cnst1985 * C198) + (cnst1985 * C72));
    gz[30] += (cnst1973 * (C3127 + (xAB * C3128))) -
              ((cnst1985 * C193) + (cnst1985 * C67));
    gx[36] += (cnst1973 * (C1264 + (yAB * C1210))) -
              ((cnst1985 * C245) + (cnst1985 * C119));
    gz[35] += (cnst1973 * (C3184 + (yAB * C3128))) -
              ((cnst1985 * C235) + (cnst1985 * C109));
    gx[30] += (cnst1973 * ((xAB * C1188) + cnst3338)) -
              ((cnst1985 * C189) + (cnst1985 * C63));
    gx[33] += (cnst1973 * ((xAB * C1199) + cnst2728)) -
              ((cnst1985 * C196) + (cnst1985 * C70));
    gy[36] += (cnst1973 * ((yAB * C2188) + cnst2771)) -
              ((cnst1985 * C247) + (cnst1985 * C121));
    const double C228 = (C1663 + cnst4445) + (yAB * C2950);
    const double C102 = cnst2205 + (yAB * C2782);
    const double cnst4558 = cnst4067 * C95;
    const double cnst4559 = cnst4067 * C88;
    const double cnst4562 = cnst4067 * C214;
    const double cnst4564 = cnst4067 * C221;
    gz[67] +=
        ((((cnst1985 * C102) - (cnst4558 + cnst4559)) + cnst4562) + cnst4564) -
        (cnst1985 * C228);
    const double C93 = (yAB * C1812) + cnst3319;
    const double C86 = cnst3366 + (yAB * C1802);
    const double cnst4577 =
        C12487 - (((-(((C7212 * C12427) + C12542) * cnst4)) * C12427) * cnst4);
    const double C2029 =
        cnst4577 -
        ((((C12487 - ((C8659 * C12427) * cnst4)) - C12577) * p) * cnst4);
    const double C212 = (C2029 + C977) + (yAB * C1970);
    const double cnst4606 = ((C17541 - ((C8716 * C12324) * cnst2)) - C17542) -
                            ((C14850 * C17449) * cnst19);
    const double C7229 =
        ((4 * C12487) - (((C8858 * be) + (C8716 * C12428)) * cnst4)) -
        (((cnst4606 + (4 * C17637)) * p) * cnst4);
    const double C2038 =
        (((3 * cnst3003) - ((cnst2882 + (C7078 * C12428)) * cnst4)) + C12487) -
        ((C7229 * p) * cnst4);
    const double C219 = (C2038 + C988) + (yAB * C1980);
    gy[69] += (((0.75 * C86) - (0.75 * C93)) - (0.75 * C212)) + (0.75 * C219);
    const double C1003 = (C12346 - ((C4208 * C12431) * cnst4)) - C12440;
    const double C224 = (C1345 + cnst4386) + (yAB * C1003);
    const double cnst4618 = cnst4067 * C217;
    const double cnst4619 = cnst4067 * C210;
    const double C829 = (C12323 - ((C3821 * C12431) * cnst4)) - C12433;
    const double C98 = C889 + (yAB * C829);
    const double cnst4625 = cnst4067 * C91;
    const double cnst4626 = cnst4067 * C84;
    gx[67] +=
        ((((cnst1985 * C98) - (cnst4625 + cnst4626)) + cnst4619) + cnst4618) -
        (cnst1985 * C224);
    const double C177 = C1979 + (xAB * C1980);
    const double C170 = C1969 + (xAB * C1970);
    const double C51 = (C1335 + cnst3922) + (xAB * C1812);
    const double C44 = (C1325 + cnst3964) + (xAB * C1802);
    gy[64] += (((0.75 * C44) - (0.75 * C51)) - (0.75 * C170)) + (0.75 * C177);
    const double C1166 =
        (C12361 - ((C4555 * C12428) * cnst4)) - (cnst3866 * cnst4);
    const double C385 = (C1497 + cnst2734) + (zAB * C1166);
    const double cnst4657 =
        (((C12361 - ((cnst2606 + (C4507 * C12427)) * cnst4)) - C12446) * p) *
        cnst4;
    const double C1155 =
        (C12361 - (((C4520 * be) + ((C17677 + C9775) * C12427)) * cnst4)) -
        cnst4657;
    const double C378 = (C1487 + cnst2753) + (zAB * C1155);
    const double cnst4660 = cnst4067 * C259;
    const double cnst4661 = cnst4067 * C252;
    const double cnst4662 = cnst4067 * C133;
    const double cnst4663 = cnst4067 * C126;
    gx[44] +=
        ((((cnst4662 - cnst4663) - cnst4661) + cnst4660) + (cnst1985 * C378)) -
        (cnst1985 * C385);
    const double C266 = cnst1983 + (zAB * C1003);
    const double C140 = C943 + (zAB * C829);
    gx[72] +=
        ((((cnst1985 * C140) - (cnst4662 + cnst4663)) + cnst4661) + cnst4660) -
        (cnst1985 * C266);
    const double C179 = C2939 + (xAB * C2940);
    const double C172 = cnst1620 + (xAB * C2930);
    const double C53 = (C1497 + cnst3973) + (xAB * C2772);
    const double C46 = (C1487 + cnst3996) + (xAB * C2762);
    gz[64] += (((0.75 * C46) - (0.75 * C53)) - (0.75 * C172)) + (0.75 * C179);
    const double C343 = cnst1666 + (yAB * C1166);
    const double C336 = (yAB * C1155) + cnst1684;
    gx[39] +=
        ((((cnst4625 - cnst4626) - cnst4619) + cnst4618) + (cnst1985 * C336)) -
        (cnst1985 * C343);
    const double C2158 = ((cnst3079 - ((C7477 * C12431) * cnst4)) + C12494) -
                         ((C7478 * p) * cnst4);
    const double cnst4712 =
        ((((0.25 * C128) + (0.25 * C135)) - (0.5 * C142)) + (0.25 * C254)) +
        (0.25 * C261);
    gy[42] += (((cnst4712 - (0.5 * C268)) - (0.5 * C380)) - (0.5 * C387)) +
              ((C1663 + cnst4172) + (zAB * C2158));
    const double C347 = C3166 + (yAB * C3108);
    const double C340 = C3157 + (yAB * C3098);
    gz[39] +=
        ((((cnst4558 - cnst4559) - cnst4562) + cnst4564) + (cnst1985 * C340)) -
        (cnst1985 * C347);
    const double C226 =
        (((C12487 - ((C7197 * C12431) * cnst4)) - C12571) + C999) +
        (yAB * C1990);
    const double cnst4730 = cnst4067 * C212;
    const double C100 = cnst3753 + (yAB * C1822);
    const double cnst4733 = cnst4067 * C93;
    const double cnst4734 = cnst4067 * C86;
    const double cnst4738 = cnst4067 * C219;
    gy[67] +=
        ((((cnst1985 * C100) - (cnst4733 + cnst4734)) + cnst4730) + cnst4738) -
        (cnst1985 * C226);
    const double C175 = cnst3319 + (xAB * C992);
    const double C168 = (xAB * C981) + cnst3366;
    const double C49 =
        (((C12322 - ((C3773 * C12428) * cnst4)) - C12429) + C814) +
        (xAB * C818);
    const double cnst4758 =
        (((3 * C3738) * cnst0) - (((C3733 * be) + (C3739 * C12427)) * cnst4)) +
        C12322;
    const double cnst4772 = ((C17530 - ((C5258 * C12320) * cnst2)) - C17531) -
                            ((C13006 * C17447) * cnst19);
    const double C3741 =
        ((4 * C12322) - (((C5270 * be) + (C5258 * C12427)) * cnst4)) -
        (((cnst4772 + (4 * C17616)) * p) * cnst4);
    const double C40 =
        ((cnst4758 - ((C3741 * p) * cnst4)) + C803) + (xAB * C807);
    gx[64] += (((0.75 * C40) - (0.75 * C49)) - (0.75 * C168)) + (0.75 * C175);
    const double C345 = (yAB * C2148) + cnst3280;
    const double C338 = cnst3191 + (yAB * C2138);
    gy[39] +=
        ((((cnst4733 - cnst4734) - cnst4730) + cnst4738) + (cnst1985 * C338)) -
        (cnst1985 * C345);
    const double C3118 =
        (((C10318 * cnst4) - ((cnst3414 + (C10319 * C12431)) * cnst4)) +
         C12624) -
        ((C10320 * p) * cnst4);
    const double cnst4817 = ((C17549 - ((C12018 * C12328) * cnst2)) - C17550) -
                            ((C16582 * C17450) * cnst19);
    const double C10544 =
        ((4 * C12634) - (((C12185 * be) + (C12018 * C12431)) * cnst4)) -
        (((cnst4817 + (4 * C17647)) * p) * cnst4);
    const double C3229 =
        (((3 * C12628) - ((cnst3432 + (C10320 * C12431)) * cnst4)) + C12634) -
        ((C10544 * p) * cnst4);
    const double cnst4834 =
        ((((0.25 * C130) + (0.25 * C137)) - (0.5 * C144)) + (0.25 * C256)) +
        (0.25 * C263);
    gz[42] += (((cnst4834 - (0.5 * C270)) - (0.5 * C382)) - (0.5 * C389)) +
              ((C3229 + C1173) + (zAB * C3118));
    const double C303 = cnst1666 + (xAB * C2148);
    const double C296 = cnst1684 + (xAB * C2138);
    const double cnst4842 = cnst4067 * C177;
    const double cnst4843 = cnst4067 * C170;
    const double cnst4844 = cnst4067 * C51;
    const double cnst4845 = cnst4067 * C44;
    gy[34] +=
        ((((cnst4844 - cnst4845) - cnst4843) + cnst4842) + (cnst1985 * C296)) -
        (cnst1985 * C303);
    const double C184 = C1989 + (xAB * C1990);
    const double C58 = (C1345 + cnst4276) + (xAB * C1822);
    gy[62] +=
        ((((cnst1985 * C58) - (cnst4844 + cnst4845)) + cnst4843) + cnst4842) -
        (cnst1985 * C184);
    const double C305 = C3107 + (xAB * C3108);
    const double C298 = C3097 + (xAB * C3098);
    const double cnst4862 = cnst4067 * C179;
    const double cnst4863 = cnst4067 * C172;
    const double cnst4864 = cnst4067 * C53;
    const double cnst4865 = cnst4067 * C46;
    gz[34] +=
        ((((cnst4864 - cnst4865) - cnst4863) + cnst4862) + (cnst1985 * C298)) -
        (cnst1985 * C305);
    const double C186 = cnst1983 + (xAB * C2950);
    const double C60 = (C1507 + cnst4377) + (xAB * C2782);
    gz[62] +=
        ((((cnst1985 * C60) - (cnst4864 + cnst4865)) + cnst4863) + cnst4862) -
        (cnst1985 * C186);
    const double cnst4890 =
        ((((0.25 * C88) + (0.25 * C95)) - (0.5 * C102)) + (0.25 * C214)) +
        (0.25 * C221);
    gz[37] += (((cnst4890 - (0.5 * C228)) - (0.5 * C340)) - (0.5 * C347)) +
              (C3175 + (yAB * C3118));
    const double C1177 = ((cnst3103 - ((C4588 * C12431) * cnst4)) + C12361) -
                         ((C4589 * p) * cnst4);
    const double cnst4912 =
        ((((0.25 * C84) + (0.25 * C91)) - (0.5 * C98)) + (0.25 * C210)) +
        (0.25 * C217);
    gx[37] += (((cnst4912 - (0.5 * C224)) - (0.5 * C336)) - (0.5 * C343)) +
              (C2157 + (yAB * C1177));
    const double cnst4928 =
        ((((0.25 * C126) + (0.25 * C133)) - (0.5 * C140)) + (0.25 * C252)) +
        (0.25 * C259);
    gx[42] += (((cnst4928 - (0.5 * C266)) - (0.5 * C378)) - (0.5 * C385)) +
              ((C1507 + cnst4126) + (zAB * C1177));
    const double C301 = cnst3268 + (xAB * C1166);
    const double C294 = (xAB * C1155) + cnst3371;
    const double cnst4936 = cnst4067 * C175;
    const double cnst4937 = cnst4067 * C168;
    const double cnst4938 = cnst4067 * C49;
    const double cnst4939 = cnst4067 * C40;
    gx[34] +=
        ((((cnst4938 - cnst4939) - cnst4937) + cnst4936) + (cnst1985 * C294)) -
        (cnst1985 * C301);
    const double C182 = cnst3753 + (xAB * C1003);
    const double C56 =
        (((C12322 - ((C3805 * C12431) * cnst4)) - C12432) + C825) +
        (xAB * C829);
    gx[62] +=
        ((((cnst1985 * C56) - (cnst4938 + cnst4939)) + cnst4937) + cnst4936) -
        (cnst1985 * C182);
    const double cnst4968 =
        ((((0.25 * C86) + (0.25 * C93)) - (0.5 * C100)) + (0.25 * C212)) +
        (0.25 * C219);
    gy[37] += (((cnst4968 - (0.5 * C226)) - (0.5 * C338)) - (0.5 * C345)) +
              (cnst3720 + (yAB * C2158));
    const double cnst4984 =
        ((((0.25 * C44) + (0.25 * C51)) - (0.5 * C58)) + (0.25 * C170)) +
        (0.25 * C177);
    gy[32] += (((cnst4984 - (0.5 * C184)) - (0.5 * C296)) - (0.5 * C303)) +
              (C2157 + (xAB * C2158));
    const double cnst5000 =
        ((((0.25 * C46) + (0.25 * C53)) - (0.5 * C60)) + (0.25 * C172)) +
        (0.25 * C179);
    gz[32] += (((cnst5000 - (0.5 * C186)) - (0.5 * C298)) - (0.5 * C305)) +
              (C3117 + (xAB * C3118));
    const double cnst5016 =
        ((((0.25 * C40) + (0.25 * C49)) - (0.5 * C56)) + (0.25 * C168)) +
        (0.25 * C175);
    gx[32] += (((cnst5016 - (0.5 * C182)) - (0.5 * C294)) - (0.5 * C301)) +
              (cnst3734 + (xAB * C1177));
}
