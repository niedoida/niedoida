/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2120_2(const double ae,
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
    const double C12772 = p * q;
    const double C12773 = p + q;
    const double cnst1 = 1 / (C12772 * (std::sqrt(C12773)));
    const double C17455 = std::pow(Pi, 2.5);
    const double C17538 = 4 * C17455;
    const double cnst2 = 1 / p;
    const double xAB = xA - xB;
    const double C17453 = bs[0];
    const double cnst4 = 1 / q;
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst10 =
        -(((ce * de) * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst10);
    const double C17454 = ae * be;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C17454 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C17624 = kcd * (kab * C17454);
    const double C17679 = C17453 * C17624;
    const double C17452 = C12773 * p;
    const double cnst19 = 1 / C17452;
    const double C17435 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double C17450 = bs[1];
    const double C17433 = C12772 * be;
    const double C17623 = kcd * (kab * C17433);
    const double C17678 = C17450 * C17623;
    const double cnst30 =
        ((((C17435 * C17678) * cnst19) - ((xAB * C17679) * cnst2)) * C17538) *
        cnst1;
    const double C5289 = -cnst30;
    const double C12382 = C5289 * cnst0;
    const double C12328 = be * zAB;
    const double C12431 = C12328 + (de * zCD);
    const double C17441 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C17686 = C17450 * C17624;
    const double C17470 = bs[2];
    const double C17685 = C17470 * C17623;
    const double cnst45 =
        ((((C17435 * C17685) * cnst19) - ((xAB * C17686) * cnst2)) * C17538) *
        cnst1;
    const double C12794 = -cnst45;
    const double C17518 = (C12794 * C12772) * cnst19;
    const double C5645 = -(((C5289 * C12328) * cnst2) + (C17441 * C17518));
    const double cnst48 = C5645 * cnst4;
    const double C17437 = 2 * p;
    const double cnst51 = 1 / C17437;
    const double C17677 = (C5289 - C17518) * cnst51;
    const double C17689 = C17470 * C17624;
    const double C17480 = bs[3];
    const double C17688 = C17480 * C17623;
    const double cnst62 =
        ((((C17435 * C17688) * cnst19) - ((xAB * C17689) * cnst2)) * C17538) *
        cnst1;
    const double C13607 = -cnst62;
    const double C17558 = (C13607 * C12772) * cnst19;
    const double C12912 = -(((C12794 * C12328) * cnst2) + (C17441 * C17558));
    const double cnst66 = (C12912 * C12772) * cnst19;
    const double C4524 =
        C17677 - (((C5645 * C12328) * cnst2) + (C17441 * cnst66));
    const double C12361 = C4524 * cnst0;
    const double C4587 = (C12382 - (C12431 * cnst48)) - (C17437 * C12361);
    const double C12380 = C4587 * cnst0;
    const double C12324 = be * yAB;
    const double C12428 = C12324 + (de * yCD);
    const double C17439 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double C5526 = -(((C5289 * C12324) * cnst2) + (C17439 * C17518));
    const double C12398 = C5526 * cnst0;
    const double C5154 = -(((C5645 * C12324) * cnst2) + (C17439 * cnst66));
    const double C12419 = C5154 * cnst4;
    const double C17684 = (C12794 - C17558) * cnst51;
    const double C17692 = C17480 * C17624;
    const double C17484 = bs[4];
    const double C17691 = C17484 * C17623;
    const double cnst98 =
        ((((C17435 * C17691) * cnst19) - ((xAB * C17692) * cnst2)) * C17538) *
        cnst1;
    const double C14014 = -cnst98;
    const double C17577 = (C14014 * C12772) * cnst19;
    const double C13673 = -(((C13607 * C12328) * cnst2) + (C17441 * C17577));
    const double cnst102 = (C13673 * C12772) * cnst19;
    const double C12897 =
        C17684 - (((C12912 * C12328) * cnst2) + (C17441 * cnst102));
    const double C17541 = (C12897 * C12772) * cnst19;
    const double C4697 = -(((C4524 * C12324) * cnst2) + (C17439 * C17541));
    const double C12422 = C4697 * p;
    const double C4489 = (C12398 - (C12431 * C12419)) - (C12422 * cnst4);
    const double C12359 = C4489 * cnst4;
    const double C12853 = -(((C12794 * C12324) * cnst2) + (C17439 * C17558));
    const double cnst117 = (C12853 * C12772) * cnst19;
    const double C4144 =
        C17677 - (((C5526 * C12324) * cnst2) + (C17439 * cnst117));
    const double C12346 = C4144 * cnst0;
    const double C13644 = -(((C13607 * C12324) * cnst2) + (C17439 * C17577));
    const double cnst129 = (C13644 * C12772) * cnst19;
    const double C12838 =
        C17684 - (((C12853 * C12324) * cnst2) + (C17439 * cnst129));
    const double C17540 = (C12838 * C12772) * cnst19;
    const double C4410 = -(((C4144 * C12328) * cnst2) + (C17441 * C17540));
    const double cnst134 = C4410 * cnst4;
    const double C17681 = (C4524 - C17541) * cnst51;
    const double C17519 = C17439 * C12772;
    const double C17690 = (C13607 - C17577) * cnst51;
    const double C17695 = C17484 * C17624;
    const double C17487 = bs[5];
    const double C17694 = C17487 * C17623;
    const double cnst149 =
        ((((C17435 * C17694) * cnst19) - ((xAB * C17695) * cnst2)) * C17538) *
        cnst1;
    const double C14208 = -cnst149;
    const double C17584 = (C14208 * C12772) * cnst19;
    const double C14111 = -(((C14014 * C12328) * cnst2) + (C17441 * C17584));
    const double cnst153 = (C14111 * C12772) * cnst19;
    const double C13793 =
        C17690 - (((C13673 * C12328) * cnst2) + (C17441 * cnst153));
    const double C17571 = (C13793 * C12772) * cnst19;
    const double C13386 = -(((C12897 * C12324) * cnst2) + (C17439 * C17571));
    const double C5921 =
        C17681 - (((C4697 * C12324) * cnst2) + ((C13386 * C17519) * cnst19));
    const double C12466 = (C5921 * p) * cnst4;
    const double C4209 = (C12346 - (C12431 * cnst134)) - C12466;
    const double C12441 = (C4209 * p) * cnst4;
    const double C1696 = (C12380 - (C12428 * C12359)) - C12441;
    const double C4789 = ((C5645 - cnst66) * cnst2) -
                         (((C4524 * C12328) * cnst2) + (C17441 * C17541));
    const double C4588 =
        (cnst48 - ((C4524 * C12431) * cnst4)) - ((C4789 * p) * cnst4);
    const double C12365 = C4588 * cnst0;
    const double cnst175 = C4697 * cnst4;
    const double C13294 = ((C12912 - cnst102) * cnst2) -
                          (((C12897 * C12328) * cnst2) + (C17441 * C17571));
    const double C17543 = (C13294 * C12772) * cnst19;
    const double C6373 = -(((C4789 * C12324) * cnst2) + (C17439 * C17543));
    const double C4680 = (C12419 - (C12431 * cnst175)) - ((C6373 * p) * cnst4);
    const double C17683 = (C4789 - C17543) * cnst51;
    const double C17520 = C17441 * C12772;
    const double C17693 = (C14014 - C17584) * cnst51;
    const double C17697 = C17487 * C17624;
    const double C17696 = (bs[6]) * C17623;
    const double cnst203 =
        ((((C17435 * C17696) * cnst19) - ((xAB * C17697) * cnst2)) * C17538) *
        cnst1;
    const double C14305 = -cnst203;
    const double cnst209 =
        (-(((C14208 * C12328) * cnst2) + ((C14305 * C17520) * cnst19))) *
        C17520;
    const double C14142 =
        C17693 - (((C14111 * C12328) * cnst2) + (cnst209 * cnst19));
    const double C13885 =
        ((C13673 - cnst153) * cnst2) -
        (((C13793 * C12328) * cnst2) + ((C14142 * C17520) * cnst19));
    const double C13473 =
        -(((C13294 * C12324) * cnst2) + ((C13885 * C17519) * cnst19));
    const double C12420 =
        (C17683 - (((C6373 * C12324) * cnst2) + ((C13473 * C17519) * cnst19))) *
        p;
    const double C12446 =
        (((cnst134 - ((C5921 * C12431) * cnst4)) - (C12420 * cnst4)) * p) *
        cnst4;
    const double C1264 = (C12365 - ((C4680 * C12428) * cnst4)) - C12446;
    const double C791 = C1264 + (zAB * C1696);
    gx[26] += 3 * C791;
    gz[16] += 3 * C791;
    const double C4317 = ((C5526 - cnst117) * cnst2) -
                         (((C4144 * C12324) * cnst2) + (C17439 * C17540));
    const double C12354 = C4317 * cnst0;
    const double C14096 = -(((C14014 * C12324) * cnst2) + (C17439 * C17584));
    const double cnst252 = (C14096 * C12772) * cnst19;
    const double C13763 =
        C17690 - (((C13644 * C12324) * cnst2) + (C17439 * cnst252));
    const double C17572 = (C13763 * C12772) * cnst19;
    const double C13233 = ((C12853 - cnst129) * cnst2) -
                          (((C12838 * C12324) * cnst2) + (C17439 * C17572));
    const double C17542 = (C13233 * C12772) * cnst19;
    const double C5965 = -(((C4317 * C12328) * cnst2) + (C17441 * C17542));
    const double C17682 = (C4317 - C17542) * cnst51;
    const double cnst269 =
        (-(((C14208 * C12324) * cnst2) + ((C14305 * C17519) * cnst19))) *
        C17519;
    const double C14126 =
        C17693 - (((C14096 * C12324) * cnst2) + (cnst269 * cnst19));
    const double C13823 =
        ((C13644 - cnst252) * cnst2) -
        (((C13763 * C12324) * cnst2) + ((C14126 * C17519) * cnst19));
    const double C13402 =
        -(((C13233 * C12328) * cnst2) + ((C13823 * C17520) * cnst19));
    const double C12417 =
        (C17682 - (((C5965 * C12328) * cnst2) + ((C13402 * C17520) * cnst19))) *
        p;
    const double C12467 = C12417 * cnst4;
    const double C1144 =
        (C12359 - ((C4209 * C12428) * cnst4)) -
        ((((C12354 - ((C5965 * C12431) * cnst4)) - C12467) * p) * cnst4);
    const double C749 = C1144 + (yAB * C1696);
    gx[21] += 3 * C749;
    gy[16] += 3 * C749;
    const double cnst295 =
        ((((C17439 * C17678) * cnst19) - ((yAB * C17679) * cnst2)) * C17538) *
        cnst1;
    const double C8152 = -cnst295;
    const double C12532 = C8152 * cnst0;
    const double cnst304 =
        ((((C17439 * C17685) * cnst19) - ((yAB * C17686) * cnst2)) * C17538) *
        cnst1;
    const double C14372 = -cnst304;
    const double C17587 = (C14372 * C12772) * cnst19;
    const double C8489 = -(((C8152 * C12328) * cnst2) + (C17441 * C17587));
    const double cnst307 = C8489 * cnst4;
    const double C17698 = (C8152 - C17587) * cnst51;
    const double cnst320 =
        ((((C17439 * C17688) * cnst19) - ((yAB * C17689) * cnst2)) * C17538) *
        cnst1;
    const double C15165 = -cnst320;
    const double C17595 = (C15165 * C12772) * cnst19;
    const double C14488 = -(((C14372 * C12328) * cnst2) + (C17441 * C17595));
    const double cnst324 = (C14488 * C12772) * cnst19;
    const double C7413 =
        C17698 - (((C8489 * C12328) * cnst2) + (C17441 * cnst324));
    const double C12511 = C7413 * cnst0;
    const double C7476 = (C12532 - (C12431 * cnst307)) - (C17437 * C12511);
    const double C12530 = C7476 * cnst0;
    const double C12320 = be * xAB;
    const double C12427 = C12320 + (de * xCD);
    const double C8108 = -(((C8152 * C12320) * cnst2) + (C17435 * C17587));
    const double C12551 = C8108 * cnst0;
    const double C7937 = -(((C8489 * C12320) * cnst2) + (C17435 * cnst324));
    const double C12556 = C7937 * cnst4;
    const double C17703 = (C14372 - C17595) * cnst51;
    const double cnst350 =
        ((((C17439 * C17691) * cnst19) - ((yAB * C17692) * cnst2)) * C17538) *
        cnst1;
    const double C15573 = -cnst350;
    const double C17600 = (C15573 * C12772) * cnst19;
    const double C15232 = -(((C15165 * C12328) * cnst2) + (C17441 * C17600));
    const double cnst354 = (C15232 * C12772) * cnst19;
    const double C14473 =
        C17703 - (((C14488 * C12328) * cnst2) + (C17441 * cnst354));
    const double C17590 = (C14473 * C12772) * cnst19;
    const double C7397 = -(((C7413 * C12320) * cnst2) + (C17435 * C17590));
    const double C12558 = C7397 * p;
    const double C6998 = (C12551 - (C12431 * C12556)) - (C12558 * cnst4);
    const double C12494 = C6998 * cnst4;
    const double C14356 = -(((C14372 * C12320) * cnst2) + (C17435 * C17595));
    const double cnst369 = (C14356 * C12772) * cnst19;
    const double C6671 =
        C17698 - (((C8108 * C12320) * cnst2) + (C17435 * cnst369));
    const double C12477 = C6671 * cnst0;
    const double C15180 = -(((C15165 * C12320) * cnst2) + (C17435 * C17600));
    const double cnst381 = (C15180 * C12772) * cnst19;
    const double C14357 =
        C17703 - (((C14356 * C12320) * cnst2) + (C17435 * cnst381));
    const double cnst385 = (C14357 * C12772) * cnst19;
    const double C6935 = -(((C6671 * C12328) * cnst2) + (C17441 * cnst385));
    const double cnst388 = C6935 * cnst4;
    const double C17700 = (C7413 - C17590) * cnst51;
    const double C17517 = C17435 * C12772;
    const double C17705 = (C15165 - C17600) * cnst51;
    const double cnst403 =
        ((((C17439 * C17694) * cnst19) - ((yAB * C17695) * cnst2)) * C17538) *
        cnst1;
    const double C15756 = -cnst403;
    const double C17601 = (C15756 * C12772) * cnst19;
    const double C15662 = -(((C15573 * C12328) * cnst2) + (C17441 * C17601));
    const double cnst407 = (C15662 * C12772) * cnst19;
    const double C15349 =
        C17705 - (((C15232 * C12328) * cnst2) + (C17441 * cnst407));
    const double C17598 = (C15349 * C12772) * cnst19;
    const double C14713 = -(((C14473 * C12320) * cnst2) + (C17435 * C17598));
    const double C8270 =
        C17700 - (((C7397 * C12320) * cnst2) + ((C14713 * C17517) * cnst19));
    const double C12601 = (C8270 * p) * cnst4;
    const double C6735 = (C12477 - (C12431 * cnst388)) - C12601;
    const double C12580 = (C6735 * p) * cnst4;
    const double C2497 = (C12530 - (C12427 * C12494)) - C12580;
    const double C7669 = ((C8489 - cnst324) * cnst2) -
                         (((C7413 * C12328) * cnst2) + (C17441 * C17590));
    const double C7477 =
        (cnst307 - ((C7413 * C12431) * cnst4)) - ((C7669 * p) * cnst4);
    const double C12515 = C7477 * cnst0;
    const double cnst429 = C7397 * cnst4;
    const double C14862 = ((C14488 - cnst354) * cnst2) -
                          (((C14473 * C12328) * cnst2) + (C17441 * C17598));
    const double C17594 = (C14862 * C12772) * cnst19;
    const double C9121 = -(((C7669 * C12320) * cnst2) + (C17435 * C17594));
    const double C7460 = (C12556 - (C12431 * cnst429)) - ((C9121 * p) * cnst4);
    const double C17702 = (C7669 - C17594) * cnst51;
    const double C17706 = (C15573 - C17601) * cnst51;
    const double cnst457 =
        ((((C17439 * C17696) * cnst19) - ((yAB * C17697) * cnst2)) * C17538) *
        cnst1;
    const double C15852 = -cnst457;
    const double cnst463 =
        (-(((C15756 * C12328) * cnst2) + ((C15852 * C17520) * cnst19))) *
        C17520;
    const double C15692 =
        C17706 - (((C15662 * C12328) * cnst2) + (cnst463 * cnst19));
    const double C15451 =
        ((C15232 - cnst407) * cnst2) -
        (((C15349 * C12328) * cnst2) + ((C15692 * C17520) * cnst19));
    const double cnst478 =
        (-(((C14862 * C12320) * cnst2) + ((C15451 * C17517) * cnst19))) *
        C17517;
    const double C12607 =
        ((C17702 - (((C9121 * C12320) * cnst2) + (cnst478 * cnst19))) * p) *
        cnst4;
    const double C12587 =
        (((cnst388 - ((C8270 * C12431) * cnst4)) - C12607) * p) * cnst4;
    const double C2177 = (C12515 - ((C7460 * C12427) * cnst4)) - C12587;
    const double C660 = C2177 + (zAB * C2497);
    gy[58] += 3 * C660;
    gz[53] += 3 * C660;
    const double C6654 = ((C8108 - cnst369) * cnst2) -
                         (((C6671 * C12320) * cnst2) + (C17435 * cnst385));
    const double C12476 = C6654 * cnst0;
    const double C15616 = -(((C15573 * C12320) * cnst2) + (C17435 * C17601));
    const double cnst506 = (C15616 * C12772) * cnst19;
    const double C15276 =
        C17705 - (((C15180 * C12320) * cnst2) + (C17435 * cnst506));
    const double cnst510 = (C15276 * C12772) * cnst19;
    const double C14602 = ((C14356 - cnst381) * cnst2) -
                          (((C14357 * C12320) * cnst2) + (C17435 * cnst510));
    const double C17588 = (C14602 * C12772) * cnst19;
    const double C8226 = -(((C6654 * C12328) * cnst2) + (C17441 * C17588));
    const double C17699 = (C6654 - C17588) * cnst51;
    const double cnst525 =
        (-(((C15756 * C12320) * cnst2) + ((C15852 * C17517) * cnst19))) *
        C17517;
    const double cnst531 =
        ((C17706 - (((C15616 * C12320) * cnst2) + (cnst525 * cnst19))) *
         C17517) *
        cnst19;
    const double C15291 =
        ((C15180 - cnst506) * cnst2) - (((C15276 * C12320) * cnst2) + cnst531);
    const double C14698 =
        -(((C14602 * C12328) * cnst2) + ((C15291 * C17520) * cnst19));
    const double C12538 =
        (C17699 - (((C8226 * C12328) * cnst2) + ((C14698 * C17520) * cnst19))) *
        p;
    const double C12600 = C12538 * cnst4;
    const double C12579 =
        (((C12476 - ((C8226 * C12431) * cnst4)) - C12600) * p) * cnst4;
    const double C1951 = (C12494 - ((C6735 * C12427) * cnst4)) - C12579;
    const double C576 = C1951 + (xAB * C2497);
    gy[48] += 3 * C576;
    gx[53] += 3 * C576;
    const double cnst551 =
        ((((C17441 * C17678) * cnst19) - ((zAB * C17679) * cnst2)) * C17538) *
        cnst1;
    const double C10994 = -cnst551;
    const double C12677 = C10994 * cnst0;
    const double cnst560 =
        ((((C17441 * C17685) * cnst19) - ((zAB * C17686) * cnst2)) * C17538) *
        cnst1;
    const double C15919 = -cnst560;
    const double C17602 = (C15919 * C12772) * cnst19;
    const double C11215 = -(((C10994 * C12324) * cnst2) + (C17439 * C17602));
    const double cnst563 = C11215 * cnst4;
    const double C17707 = (C10994 - C17602) * cnst51;
    const double cnst576 =
        ((((C17441 * C17688) * cnst19) - ((zAB * C17689) * cnst2)) * C17538) *
        cnst1;
    const double C16709 = -cnst576;
    const double C17608 = (C16709 * C12772) * cnst19;
    const double C15977 = -(((C15919 * C12324) * cnst2) + (C17439 * C17608));
    const double cnst580 = (C15977 * C12772) * cnst19;
    const double C9887 =
        C17707 - (((C11215 * C12324) * cnst2) + (C17439 * cnst580));
    const double C12641 = C9887 * cnst0;
    const double C9918 = (C12677 - (C12428 * cnst563)) - (C17437 * C12641);
    const double C10950 = -(((C10994 * C12320) * cnst2) + (C17435 * C17602));
    const double C12696 = C10950 * cnst0;
    const double C10603 = -(((C11215 * C12320) * cnst2) + (C17435 * cnst580));
    const double C12693 = C10603 * cnst4;
    const double C17712 = (C15919 - C17608) * cnst51;
    const double cnst607 =
        ((((C17441 * C17691) * cnst19) - ((zAB * C17692) * cnst2)) * C17538) *
        cnst1;
    const double C17114 = -cnst607;
    const double C17611 = (C17114 * C12772) * cnst19;
    const double C16746 = -(((C16709 * C12324) * cnst2) + (C17439 * C17611));
    const double cnst611 = (C16746 * C12772) * cnst19;
    const double C15962 =
        C17712 - (((C15977 * C12324) * cnst2) + (C17439 * cnst611));
    const double C17604 = (C15962 * C12772) * cnst19;
    const double C9871 = -(((C9887 * C12320) * cnst2) + (C17435 * C17604));
    const double C12697 = C9871 * p;
    const double C12632 =
        ((C12696 - (C12428 * C12693)) - (C12697 * cnst4)) * cnst4;
    const double C15903 = -(((C15919 * C12320) * cnst2) + (C17435 * C17608));
    const double cnst626 = (C15903 * C12772) * cnst19;
    const double C9513 =
        C17707 - (((C10950 * C12320) * cnst2) + (C17435 * cnst626));
    const double C12622 = C9513 * cnst0;
    const double C16724 = -(((C16709 * C12320) * cnst2) + (C17435 * C17611));
    const double cnst638 = (C16724 * C12772) * cnst19;
    const double C15904 =
        C17712 - (((C15903 * C12320) * cnst2) + (C17435 * cnst638));
    const double cnst642 = (C15904 * C12772) * cnst19;
    const double C9684 = -(((C9513 * C12324) * cnst2) + (C17439 * cnst642));
    const double cnst645 = C9684 * cnst4;
    const double cnst648 = (C9887 - C17604) * cnst51;
    const double C17714 = (C16709 - C17611) * cnst51;
    const double cnst661 =
        ((((C17441 * C17694) * cnst19) - ((zAB * C17695) * cnst2)) * C17538) *
        cnst1;
    const double C17297 = -cnst661;
    const double C17612 = (C17297 * C12772) * cnst19;
    const double C17187 = -(((C17114 * C12324) * cnst2) + (C17439 * C17612));
    const double cnst665 = (C17187 * C12772) * cnst19;
    const double C16862 =
        C17714 - (((C16746 * C12324) * cnst2) + (C17439 * cnst665));
    const double C17610 = (C16862 * C12772) * cnst19;
    const double C16215 = -(((C15962 * C12320) * cnst2) + (C17435 * C17610));
    const double C11053 =
        cnst648 - (((C9871 * C12320) * cnst2) + ((C16215 * C17517) * cnst19));
    const double C12736 = (C11053 * p) * cnst4;
    const double C9545 = (C12622 - (C12428 * cnst645)) - C12736;
    const double C12723 = (C9545 * p) * cnst4;
    const double C3292 = ((C9918 * cnst0) - (C12427 * C12632)) - C12723;
    const double C10054 = ((C11215 - cnst580) * cnst2) -
                          (((C9887 * C12324) * cnst2) + (C17439 * C17604));
    const double C12649 = C10054 * cnst0;
    const double C9919 =
        (cnst563 - ((C9887 * C12428) * cnst4)) - (C17437 * C12649);
    const double cnst686 = C9919 * cnst0;
    const double cnst687 = C9871 * cnst4;
    const double C16345 = ((C15977 - cnst611) * cnst2) -
                          (((C15962 * C12324) * cnst2) + (C17439 * C17610));
    const double C17606 = (C16345 * C12772) * cnst19;
    const double C11501 = -(((C10054 * C12320) * cnst2) + (C17435 * C17606));
    const double C12704 = C11501 * p;
    const double C9902 = (C12693 - (C12428 * cnst687)) - (C12704 * cnst4);
    const double C17710 = (C10054 - C17606) * cnst51;
    const double C17715 = (C17114 - C17612) * cnst51;
    const double cnst715 =
        ((((C17441 * C17696) * cnst19) - ((zAB * C17697) * cnst2)) * C17538) *
        cnst1;
    const double C17393 = -cnst715;
    const double cnst721 =
        (-(((C17297 * C12324) * cnst2) + ((C17393 * C17519) * cnst19))) *
        C17519;
    const double C17218 =
        C17715 - (((C17187 * C12324) * cnst2) + (cnst721 * cnst19));
    const double C16934 =
        ((C16746 - cnst665) * cnst2) -
        (((C16862 * C12324) * cnst2) + ((C17218 * C17519) * cnst19));
    const double cnst736 =
        (-(((C16345 * C12320) * cnst2) + ((C16934 * C17517) * cnst19))) *
        C17517;
    const double C12744 =
        ((C17710 - (((C11501 * C12320) * cnst2) + (cnst736 * cnst19))) * p) *
        cnst4;
    const double C12726 =
        (((cnst645 - ((C11053 * C12428) * cnst4)) - C12744) * p) * cnst4;
    const double C2959 = (cnst686 - ((C9902 * C12427) * cnst4)) - C12726;
    const double C487 = C2959 + (yAB * C3292);
    gz[5] += 3 * C487;
    gy[10] += 3 * C487;
    const double C9496 = ((C10950 - cnst626) * cnst2) -
                         (((C9513 * C12320) * cnst2) + (C17435 * cnst642));
    const double C12621 = C9496 * cnst0;
    const double C17157 = -(((C17114 * C12320) * cnst2) + (C17435 * C17612));
    const double cnst764 = (C17157 * C12772) * cnst19;
    const double C16818 =
        C17714 - (((C16724 * C12320) * cnst2) + (C17435 * cnst764));
    const double cnst768 = (C16818 * C12772) * cnst19;
    const double C16149 = ((C15903 - cnst638) * cnst2) -
                          (((C15904 * C12320) * cnst2) + (C17435 * cnst768));
    const double C17603 = (C16149 * C12772) * cnst19;
    const double C11009 = -(((C9496 * C12324) * cnst2) + (C17439 * C17603));
    const double C17708 = (C9496 - C17603) * cnst51;
    const double cnst783 =
        (-(((C17297 * C12320) * cnst2) + ((C17393 * C17517) * cnst19))) *
        C17517;
    const double cnst789 =
        ((C17715 - (((C17157 * C12320) * cnst2) + (cnst783 * cnst19))) *
         C17517) *
        cnst19;
    const double C16833 =
        ((C16724 - cnst764) * cnst2) - (((C16818 * C12320) * cnst2) + cnst789);
    const double cnst798 =
        (-(((C16149 * C12324) * cnst2) + ((C16833 * C17519) * cnst19))) *
        C17519;
    const double C12735 =
        ((C17708 - (((C11009 * C12324) * cnst2) + (cnst798 * cnst19))) * p) *
        cnst4;
    const double C12722 =
        (((C12621 - ((C11009 * C12428) * cnst4)) - C12735) * p) * cnst4;
    const double C2848 = (C12632 - ((C9545 * C12427) * cnst4)) - C12722;
    const double C445 = C2848 + (xAB * C3292);
    gz[0] += 3 * C445;
    gx[10] += 3 * C445;
    const double cnst803 = 2 * ((C17455 * kab) * kcd);
    const double C13028 = (cnst803 * C17453) * cnst1;
    const double C17531 = (C13028 * be) * cnst2;
    const double cnst806 = 1 / C12773;
    const double C13029 = (cnst803 * C17450) * cnst1;
    const double C19077 = (C13029 * q) * cnst806;
    const double C6531 = -((yAB * C17531) + (C17439 * C19077));
    const double C18533 = C6531 * cnst0;
    const double C6619 = -((zAB * C17531) + (C17441 * C19077));
    const double C17445 = C6619 * be;
    const double C17527 = C17445 * cnst2;
    const double C17559 = (C13029 * be) * cnst2;
    const double C13619 = (cnst803 * C17470) * cnst1;
    const double C19082 = (C13619 * q) * cnst806;
    const double C12983 = -((zAB * C17559) + (C17441 * C19082));
    const double cnst819 = (C12983 * q) * cnst806;
    const double C6575 = -((yAB * C17527) + (C17439 * cnst819));
    const double C18526 = C6575 * cnst4;
    const double C19098 = (C13028 - C19077) * cnst51;
    const double C6182 = C19098 - ((zAB * C17527) + (C17441 * cnst819));
    const double C17443 = C6182 * be;
    const double C17523 = C17443 * cnst2;
    const double C19100 = (C13029 - C19082) * cnst51;
    const double C17596 = (C12983 * be) * cnst2;
    const double C17575 = (C13619 * be) * cnst2;
    const double C14010 = (cnst803 * C17480) * cnst1;
    const double C19087 = (C14010 * q) * cnst806;
    const double C15257 = -((zAB * C17575) + (C17441 * C19087));
    const double cnst834 = (C15257 * q) * cnst806;
    const double C12893 = C19100 - ((zAB * C17596) + (C17441 * cnst834));
    const double C19081 = (C12893 * q) * cnst806;
    const double C6385 = -((yAB * C17523) + (C17439 * C19081));
    const double C18530 = C6385 * p;
    const double C5209 = (C18533 - (C12431 * C18526)) - (C18530 * cnst4);
    const double cnst841 = (C5209 * be) * cnst4;
    const double cnst845 = 1 / (p * C17452);
    const double C12952 = -((yAB * C17559) + (C17439 * C19082));
    const double C17617 = (C12952 * C17433) * cnst845;
    const double C17444 = C6531 * be;
    const double C17525 = C17444 * cnst2;
    const double C4883 =
        ((C17525 - ((C5526 * C12320) * cnst2)) - C17617) - (C17435 * cnst117);
    const double C12372 = C4883 * cnst0;
    const double cnst858 =
        ((-(((C12912 * C12324) * cnst2) + (C17439 * cnst102))) * C17517) *
        cnst19;
    const double C12967 = -((yAB * C17596) + (C17439 * cnst834));
    const double cnst864 = C6575 * be;
    const double cnst865 = cnst864 * cnst2;
    const double C4974 = ((cnst865 - ((C5154 * C12320) * cnst2)) -
                          ((C12967 * C17433) * cnst845)) -
                         cnst858;
    const double C12421 = C4974 * cnst4;
    const double C17567 = (C12893 * be) * cnst2;
    const double C19102 = (C13619 - C19087) * cnst51;
    const double cnst876 = (C15257 * be) * cnst2;
    const double C17582 = (C14010 * be) * cnst2;
    const double C14204 = (cnst803 * C17484) * cnst1;
    const double C19088 = (C14204 * q) * cnst806;
    const double C17197 = -((zAB * C17582) + (C17441 * C19088));
    const double cnst883 = (C17197 * q) * cnst806;
    const double C13789 = C19102 - ((zAB * cnst876) + (C17441 * cnst883));
    const double C19086 = (C13789 * q) * cnst806;
    const double C13485 = -((yAB * C17567) + (C17439 * C19086));
    const double C17632 = (C13485 * C17433) * cnst845;
    const double C17464 = C6385 * be;
    const double C17550 = C17464 * cnst2;
    const double C6215 = ((C17550 - ((C4697 * C12320) * cnst2)) - C17632) -
                         ((C13386 * C17517) * cnst19);
    const double C12423 = C6215 * p;
    const double C4912 = (C12372 - (C12431 * C12421)) - (C12423 * cnst4);
    const double C12373 = C4912 * p;
    const double C12452 = C12373 * cnst4;
    const double C1686 = (cnst841 - (C12427 * C12359)) - C12452;
    const double cnst895 = (C12952 * q) * cnst806;
    const double C5772 = C19098 - ((yAB * C17525) + (C17439 * cnst895));
    const double C18496 = C5772 * cnst0;
    const double C17442 = C5772 * be;
    const double C17521 = C17442 * cnst2;
    const double cnst900 = (C12952 * be) * cnst2;
    const double C15198 = -((yAB * C17575) + (C17439 * C19087));
    const double cnst906 = (C15198 * q) * cnst806;
    const double C12834 = C19100 - ((yAB * cnst900) + (C17439 * cnst906));
    const double C19080 = (C12834 * q) * cnst806;
    const double C6052 = -((zAB * C17521) + (C17441 * C19080));
    const double C19099 = (C6182 - C19081) * cnst51;
    const double C19078 = C17439 * q;
    const double C9261 =
        C19099 - ((yAB * C17550) + ((C13485 * C19078) * cnst806));
    const double C18549 = (C9261 * p) * cnst4;
    const double C4471 = (C18496 - ((C6052 * C12431) * cnst4)) - C18549;
    const double cnst919 = (C4471 * be) * cnst4;
    const double C17615 = (C12834 * C17433) * cnst845;
    const double C4127 =
        ((C17521 - ((C4144 * C12320) * cnst2)) - C17615) - (C17435 * C17540);
    const double C12345 = C4127 * cnst0;
    const double cnst933 =
        ((-(((C12838 * C12328) * cnst2) + (C17441 * C17572))) * C17517) *
        cnst19;
    const double C17565 = (C12834 * be) * cnst2;
    const double cnst936 = (C15198 * be) * cnst2;
    const double C15642 = -((yAB * C17582) + (C17439 * C19088));
    const double cnst942 = (C15642 * q) * cnst806;
    const double C13759 = C19102 - ((yAB * cnst936) + (C17439 * cnst942));
    const double C19085 = (C13759 * q) * cnst806;
    const double C13351 = -((zAB * C17565) + (C17441 * C19085));
    const double cnst949 = C6052 * be;
    const double cnst950 = cnst949 * cnst2;
    const double C5877 = ((cnst950 - ((C4410 * C12320) * cnst2)) -
                          ((C13351 * C17433) * cnst845)) -
                         cnst933;
    const double C17687 = (C12897 - C17571) * cnst51;
    const double cnst963 =
        (-(((C13793 * C12324) * cnst2) + ((C14142 * C17519) * cnst19))) *
        C17519;
    const double cnst969 =
        ((C17687 - (((C13386 * C12324) * cnst2) + (cnst963 * cnst19))) *
         C17517) *
        cnst19;
    const double C19101 = (C12893 - C19086) * cnst51;
    const double C19103 = (C14010 - C19088) * cnst51;
    const double C19079 = C17441 * q;
    const double C14301 = (cnst803 * C17487) * cnst1;
    const double C17585 = (C14204 * be) * cnst2;
    const double C17365 = -((zAB * C17585) + ((C14301 * C19079) * cnst806));
    const double cnst978 = (C17197 * be) * cnst2;
    const double C14138 =
        C19103 - ((zAB * cnst978) + ((C17365 * C19079) * cnst806));
    const double C17578 = (C13789 * be) * cnst2;
    const double C15490 = -((yAB * C17578) + ((C14138 * C19078) * cnst806));
    const double cnst988 = (C13485 * be) * cnst2;
    const double cnst992 =
        ((C19101 - ((yAB * cnst988) + ((C15490 * C19078) * cnst806))) *
         C17433) *
        cnst845;
    const double cnst993 = C9261 * be;
    const double C12411 =
        ((((cnst993 * cnst2) - ((C5921 * C12320) * cnst2)) - cnst992) -
         cnst969) *
        p;
    const double C12465 = C12411 * cnst4;
    const double C12440 =
        (((C12345 - ((C5877 * C12431) * cnst4)) - C12465) * p) * cnst4;
    const double C742 =
        ((cnst919 - ((C4209 * C12427) * cnst4)) - C12440) + (yAB * C1686);
    gx[23] += 3 * C742;
    gy[18] += 3 * C742;
    const double C17620 = (C13029 * C17433) * cnst845;
    const double C5258 =
        ((C17531 - ((C5289 * C12320) * cnst2)) - C17620) - (C17435 * C17518);
    const double C17618 = (C12983 * C17433) * cnst845;
    const double C5065 =
        ((C17527 - ((C5645 * C12320) * cnst2)) - C17618) - (C17435 * cnst66);
    const double C12394 = C5065 * p;
    const double C3886 = -(((C5258 * C12431) + C12394) * cnst4);
    const double C12375 = C3886 * cnst0;
    const double C12403 = C4974 * p;
    const double C3997 = -(((C4883 * C12431) + C12403) * cnst4);
    const double C12338 = C3997 * cnst4;
    const double C12410 = C5877 * p;
    const double C4192 = -(((C4127 * C12431) + C12410) * cnst4);
    const double C12443 = (C4192 * p) * cnst4;
    const double C1378 = (C12375 - (C12428 * C12338)) - C12443;
    const double C12401 = C5258 * cnst0;
    const double C12405 = C5065 * cnst4;
    const double C17616 = (C12893 * C17433) * cnst845;
    const double C4507 =
        ((C17523 - ((C4524 * C12320) * cnst2)) - C17616) - (C17435 * C17541);
    const double cnst1028 = C4507 * cnst4;
    const double C12463 = p * cnst1028;
    const double C4095 = (C12401 - (C12431 * C12405)) - C12463;
    const double C1480 =
        ((C4095 * cnst0) - ((C4912 * C12428) * cnst4)) - C12440;
    const double C539 = C1480 + (zAB * C1378);
    gx[11] += 3 * C539;
    gz[1] += 3 * C539;
    const double C1540 = -(((C4095 * C12428) + C12373) * cnst4);
    const double C623 = C1480 + (yAB * C1540);
    gx[51] += 3 * C623;
    gy[46] += 3 * C623;
    const double C18536 = C6619 * cnst0;
    const double C18524 = C6052 * p;
    const double C5194 = (C18536 - (C12428 * C18526)) - (C18524 * cnst4);
    const double cnst1041 = (C5194 * be) * cnst4;
    const double C12406 = C5645 * cnst0;
    const double C12412 = C4410 * p;
    const double C4426 = (C12406 - (C12428 * C12419)) - (C12412 * cnst4);
    const double cnst1045 = C4426 * cnst4;
    const double C12377 = C5065 * cnst0;
    const double C12468 = C12410 * cnst4;
    const double C4990 = (C12377 - (C12428 * C12421)) - C12468;
    const double C12453 = (C4990 * p) * cnst4;
    const double C1676 = (cnst1041 - (C12427 * cnst1045)) - C12453;
    const double C18500 = C6182 * cnst0;
    const double C4740 = (C18500 - ((C6385 * C12428) * cnst4)) - C18549;
    const double cnst1055 = (C4740 * be) * cnst4;
    const double C4556 = (C12361 - (C12428 * cnst175)) - C12466;
    const double C12360 = C4507 * cnst0;
    const double C12448 =
        (((C12360 - ((C6215 * C12428) * cnst4)) - C12465) * p) * cnst4;
    const double C1246 = (cnst1055 - ((C4556 * C12427) * cnst4)) - C12448;
    const double C777 = C1246 + (zAB * C1676);
    gx[25] += 3 * C777;
    gz[15] += 3 * C777;
    const double C5285 = -((xAB * C17531) + (C17435 * C19077));
    const double C18534 = C5285 * cnst0;
    const double C5641 = -((xAB * C17527) + (C17435 * cnst819));
    const double C18519 = C5641 * cnst4;
    const double C6167 = -((xAB * C17523) + (C17435 * C19081));
    const double C18528 = C6167 * p;
    const double C5121 = (C18534 - (C12431 * C18519)) - (C18528 * cnst4);
    const double cnst1077 = (C5121 * be) * cnst4;
    const double C8373 =
        ((C17531 - ((C8152 * C12324) * cnst2)) - C17620) - (C17439 * C17587);
    const double C17637 = (C13619 * C17433) * cnst845;
    const double C14430 =
        ((C17559 - ((C14372 * C12324) * cnst2)) - C17637) - (C17439 * C17595);
    const double cnst1093 = (C14430 * C12772) * cnst19;
    const double C7761 = -(((C8373 * C12320) * cnst2) + (C17435 * cnst1093));
    const double C12522 = C7761 * cnst0;
    const double C17661 = (C15257 * C17433) * cnst845;
    const double cnst1101 = (((C17596 - ((C14488 * C12324) * cnst2)) - C17661) -
                             (C17439 * cnst354)) *
                            C17517;
    const double C8023 =
        ((C17527 - ((C8489 * C12324) * cnst2)) - C17618) - (C17439 * cnst324);
    const double C7849 = -(((C8023 * C12320) * cnst2) + (cnst1101 * cnst19));
    const double C12571 = C7849 * cnst4;
    const double C17641 = (C13789 * C17433) * cnst845;
    const double C14951 =
        ((C17567 - ((C14473 * C12324) * cnst2)) - C17641) - (C17439 * C17598);
    const double C7580 =
        ((C17523 - ((C7413 * C12324) * cnst2)) - C17616) - (C17439 * C17590);
    const double C9064 =
        -(((C7580 * C12320) * cnst2) + ((C14951 * C17517) * cnst19));
    const double C12573 = C9064 * p;
    const double C12614 = C12573 * cnst4;
    const double C7790 = (C12522 - (C12431 * C12571)) - C12614;
    const double C12523 = C7790 * p;
    const double C12595 = C12523 * cnst4;
    const double C2506 = (cnst1077 - (C12428 * C12494)) - C12595;
    const double C19076 = C17435 * q;
    const double C13500 =
        ((C12983 - cnst834) * cnst2) - ((zAB * C17567) + (C17441 * C19086));
    const double C6444 =
        ((C6619 - cnst819) * cnst2) - ((zAB * C17523) + (C17441 * C19081));
    const double C17465 = C6444 * be;
    const double C17552 = C17465 * cnst2;
    const double C6459 = -((xAB * C17552) + ((C13500 * C19076) * cnst806));
    const double C4632 =
        (C18519 - ((C6167 * C12431) * cnst4)) - ((C6459 * p) * cnst4);
    const double cnst1148 = (C4632 * be) * cnst4;
    const double C13881 = ((C15257 - cnst883) * cnst2) -
                          ((zAB * C17578) + ((C14138 * C19079) * cnst806));
    const double C17645 = (C13881 * C17433) * cnst845;
    const double C17573 = (C13500 * be) * cnst2;
    const double C15037 = ((C17573 - ((C14862 * C12324) * cnst2)) - C17645) -
                          ((C15451 * C17519) * cnst19);
    const double C17633 = (C13500 * C17433) * cnst845;
    const double C9222 =
        ((C17552 - ((C7669 * C12324) * cnst2)) - C17633) - (C17439 * C17594);
    const double C12615 =
        ((-(((C9222 * C12320) * cnst2) + ((C15037 * C17517) * cnst19))) * p) *
        cnst4;
    const double C12517 = ((C12571 - ((C9064 * C12431) * cnst4)) - C12615) * p;
    const double C12592 = C12517 * cnst4;
    const double C667 =
        ((cnst1148 - ((C7460 * C12428) * cnst4)) - C12592) + (zAB * C2506);
    gy[56] += 3 * C667;
    gz[51] += 3 * C667;
    const double C12565 = C8023 * p;
    const double C7196 = -(((C8373 * C12431) + C12565) * cnst4);
    const double C12524 = C7196 * cnst0;
    const double C12553 = C7849 * p;
    const double C6903 = -(((C7761 * C12431) + C12553) * cnst4);
    const double C12488 = C6903 * cnst4;
    const double C12790 = -((xAB * C17559) + (C17435 * C19082));
    const double cnst1190 = (C12790 * be) * cnst2;
    const double C13602 = -((xAB * C17575) + (C17435 * C19087));
    const double cnst1196 = (C13602 * q) * cnst806;
    const double C12770 = C19100 - ((xAB * cnst1190) + (C17435 * cnst1196));
    const double C17613 = (C12770 * C17433) * cnst845;
    const double cnst1199 = C5285 * be;
    const double cnst1200 = cnst1199 * cnst2;
    const double cnst1203 = (C12790 * q) * cnst806;
    const double C5254 = C19098 - ((xAB * cnst1200) + (C17435 * cnst1203));
    const double C17431 = C5254 * be;
    const double C17514 = C17431 * cnst2;
    const double C6842 =
        ((C17514 - ((C6671 * C12324) * cnst2)) - C17613) - (C17439 * cnst385);
    const double cnst1216 =
        ((-(((C14357 * C12328) * cnst2) + (C17441 * cnst510))) * C17519) *
        cnst19;
    const double C17561 = (C12770 * be) * cnst2;
    const double cnst1219 = (C13602 * be) * cnst2;
    const double C14061 = -((xAB * C17582) + (C17435 * C19088));
    const double cnst1225 = (C14061 * q) * cnst806;
    const double C13713 = C19102 - ((xAB * cnst1219) + (C17435 * cnst1225));
    const double cnst1229 = (C13713 * q) * cnst806;
    const double C14767 = -((zAB * C17561) + (C17441 * cnst1229));
    const double cnst1236 = (C12770 * q) * cnst806;
    const double C5626 = -((zAB * C17514) + (C17441 * cnst1236));
    const double cnst1239 = C5626 * be;
    const double cnst1240 = cnst1239 * cnst2;
    const double C8358 = ((cnst1240 - ((C6935 * C12324) * cnst2)) -
                          ((C14767 * C17433) * cnst845)) -
                         cnst1216;
    const double C12546 = C8358 * p;
    const double C6825 = -(((C6842 * C12431) + C12546) * cnst4);
    const double C12582 = (C6825 * p) * cnst4;
    const double C2341 = (C12524 - (C12427 * C12488)) - C12582;
    const double C12547 = C8373 * cnst0;
    const double C12569 = C8023 * cnst4;
    const double cnst1250 = C7580 * cnst4;
    const double C12613 = p * cnst1250;
    const double C7380 = (C12547 - (C12431 * C12569)) - C12613;
    const double C12484 = C6842 * cnst0;
    const double C17704 = (C14473 - C17598) * cnst51;
    const double cnst1263 =
        (-(((C15349 * C12320) * cnst2) + ((C15692 * C17517) * cnst19))) *
        C17517;
    const double cnst1269 =
        ((C17704 - (((C14713 * C12320) * cnst2) + (cnst1263 * cnst19))) *
         C17519) *
        cnst19;
    const double C13849 = -((xAB * C17578) + ((C14138 * C19076) * cnst806));
    const double C13141 = -((xAB * C17567) + (C17435 * C19086));
    const double cnst1280 = (C13141 * be) * cnst2;
    const double cnst1284 =
        ((C19101 - ((xAB * cnst1280) + ((C13849 * C19076) * cnst806))) *
         C17433) *
        cnst845;
    const double cnst1287 = C6167 * be;
    const double cnst1288 = cnst1287 * cnst2;
    const double C6197 =
        C19099 - ((xAB * cnst1288) + ((C13141 * C19076) * cnst806));
    const double cnst1291 = C6197 * be;
    const double C8431 =
        (((cnst1291 * cnst2) - ((C8270 * C12324) * cnst2)) - cnst1284) -
        cnst1269;
    const double C12604 = (C8431 * p) * cnst4;
    const double C12584 =
        (((C12484 - ((C8358 * C12431) * cnst4)) - C12604) * p) * cnst4;
    const double C2443 =
        ((C7380 * cnst0) - ((C7790 * C12427) * cnst4)) - C12584;
    const double C534 = C2443 + (zAB * C2341);
    gy[13] += 3 * C534;
    gz[8] += 3 * C534;
    const double cnst1297 = C17445 * cnst4;
    const double C12529 =
        ((cnst1297 - (C12428 * cnst307)) - (C12565 * cnst4)) * cnst0;
    const double cnst1301 = be * C18519;
    const double C6982 = (cnst1301 - (C12428 * C12556)) - (C12553 * cnst4);
    const double cnst1305 = C6982 * cnst4;
    const double cnst1308 = cnst1239 * cnst4;
    const double C12605 = C12546 * cnst4;
    const double C6951 = (cnst1308 - (C12428 * cnst388)) - C12605;
    const double C2488 = (C12529 - (C12427 * cnst1305)) - ((C6951 * p) * cnst4);
    const double cnst1314 = C17443 * cnst4;
    const double C7444 = (cnst1314 - ((C7413 * C12428) * cnst4)) - C12613;
    const double C12514 = C7444 * cnst0;
    const double cnst1318 = cnst1287 * cnst4;
    const double C7428 = (cnst1318 - (C12428 * cnst429)) - C12614;
    const double cnst1324 = cnst1291 * cnst4;
    const double C2167 =
        (C12514 - ((C7428 * C12427) * cnst4)) -
        ((((cnst1324 - ((C8270 * C12428) * cnst4)) - C12604) * p) * cnst4);
    const double C653 = C2167 + (zAB * C2488);
    gy[55] += 3 * C653;
    gz[50] += 3 * C653;
    const double cnst1330 = cnst1199 * cnst4;
    const double cnst1331 = C10950 * cnst4;
    const double C11331 =
        ((C17531 - ((C10994 * C12328) * cnst2)) - C17620) - (C17441 * C17602);
    const double C16035 =
        ((C17559 - ((C15919 * C12328) * cnst2)) - C17637) - (C17441 * C17608);
    const double cnst1347 = (C16035 * C12772) * cnst19;
    const double C10779 = -(((C11331 * C12320) * cnst2) + (C17435 * cnst1347));
    const double C12689 = C10779 * p;
    const double C9637 = (cnst1330 - (C12431 * cnst1331)) - (C12689 * cnst4);
    const double C12670 = C9637 * cnst0;
    const double C5522 = -((xAB * C17525) + (C17435 * cnst895));
    const double C18516 = C5522 * cnst4;
    const double cnst1354 = be * C18516;
    const double C17646 = (C14010 * C17433) * cnst845;
    const double C16775 =
        ((C17575 - ((C16709 * C12328) * cnst2)) - C17646) - (C17441 * C17611);
    const double cnst1365 = (C16775 * C12772) * cnst19;
    const double cnst1369 =
        ((-(((C16035 * C12324) * cnst2) + (C17439 * cnst1365))) * C17517) *
        cnst19;
    const double C10865 = -(((C11331 * C12324) * cnst2) + (C17439 * cnst1347));
    const double C10691 = -(((C10865 * C12320) * cnst2) + cnst1369);
    const double C12698 = C10691 * p;
    const double C9745 = (cnst1354 - (C12431 * C12693)) - (C12698 * cnst4);
    const double C12633 = C9745 * cnst4;
    const double C5757 = -((xAB * C17521) + (C17435 * C19080));
    const double cnst1383 = C5757 * be;
    const double cnst1384 = cnst1383 * cnst4;
    const double C17640 = (C13759 * C17433) * cnst845;
    const double cnst1392 = (((C17565 - ((C15962 * C12328) * cnst2)) - C17640) -
                             (C17441 * C17610)) *
                            C17517;
    const double C10144 =
        ((C17521 - ((C9887 * C12328) * cnst2)) - C17615) - (C17441 * C17604);
    const double C11573 = -(((C10144 * C12320) * cnst2) + (cnst1392 * cnst19));
    const double C12705 = C11573 * p;
    const double C12748 = C12705 * cnst4;
    const double C9935 = (cnst1384 - (C12431 * cnst687)) - C12748;
    const double C12647 = C9935 * p;
    const double C3310 = (C12670 - (C12428 * C12633)) - (C12647 * cnst4);
    const double C13306 =
        ((C12952 - cnst906) * cnst2) - ((yAB * C17565) + (C17439 * C19085));
    const double C5977 =
        ((C6531 - cnst895) * cnst2) - ((yAB * C17521) + (C17439 * C19080));
    const double C17461 = C5977 * be;
    const double C17544 = C17461 * cnst2;
    const double C5992 = -((xAB * C17544) + ((C13306 * C19076) * cnst806));
    const double cnst1421 = C5992 * be;
    const double cnst1422 = cnst1421 * cnst4;
    const double C15810 = -((yAB * C17585) + ((C14301 * C19078) * cnst806));
    const double cnst1437 = (C15642 * be) * cnst2;
    const double C14154 =
        C19103 - ((yAB * cnst1437) + ((C15810 * C19078) * cnst806));
    const double C17580 = (C13759 * be) * cnst2;
    const double C13819 = ((C15198 - cnst942) * cnst2) -
                          ((yAB * C17580) + ((C14154 * C19078) * cnst806));
    const double C17642 = (C13819 * C17433) * cnst845;
    const double C17569 = (C13306 * be) * cnst2;
    const double C16510 = ((C17569 - ((C16345 * C12328) * cnst2)) - C17642) -
                          ((C16934 * C17520) * cnst19);
    const double C17629 = (C13306 * C17433) * cnst845;
    const double C11661 =
        ((C17544 - ((C10054 * C12328) * cnst2)) - C17629) - (C17441 * C17606);
    const double C12752 =
        ((-(((C11661 * C12320) * cnst2) + ((C16510 * C17517) * cnst19))) * p) *
        cnst4;
    const double C12648 =
        ((cnst1422 - ((C11501 * C12431) * cnst4)) - C12752) * p;
    const double C501 =
        ((C12633 - ((C9935 * C12428) * cnst4)) - (C12648 * cnst4)) +
        (yAB * C3310);
    gz[6] += 3 * C501;
    gy[11] += 3 * C501;
    const double cnst1459 = C17444 * cnst4;
    const double C12710 = C10865 * p;
    const double C10038 = (cnst1459 - (C12431 * cnst563)) - (C12710 * cnst4);
    const double C12669 = C10038 * cnst0;
    const double C5507 = -((yAB * C17514) + (C17439 * cnst1236));
    const double cnst1469 = (C5507 * be) * cnst4;
    const double C17638 = (C13713 * C17433) * cnst845;
    const double cnst1477 = (((C17561 - ((C15904 * C12328) * cnst2)) - C17638) -
                             (C17441 * cnst768)) *
                            C17519;
    const double C9777 =
        ((C17514 - ((C9513 * C12328) * cnst2)) - C17613) - (C17441 * cnst642);
    const double C11200 = -(((C9777 * C12324) * cnst2) + (cnst1477 * cnst19));
    const double C12691 = C11200 * p;
    const double C12743 = C12691 * cnst4;
    const double C9667 = (cnst1469 - (C12431 * cnst645)) - C12743;
    const double C12628 = C9667 * p;
    const double C3301 = (C12669 - (C12427 * C12633)) - (C12628 * cnst4);
    const double C13012 =
        ((C12790 - cnst1196) * cnst2) - ((xAB * C17561) + (C17435 * cnst1229));
    const double C5238 =
        ((C5285 - cnst1203) * cnst2) - ((xAB * C17514) + (C17435 * cnst1236));
    const double C17446 = C5238 * be;
    const double C17529 = C17446 * cnst2;
    const double C5538 = -((yAB * C17529) + ((C13012 * C19078) * cnst806));
    const double cnst1506 = C5538 * be;
    const double cnst1507 = cnst1506 * cnst4;
    const double C14220 = -((xAB * C17585) + ((C14301 * C19076) * cnst806));
    const double cnst1522 = (C14061 * be) * cnst2;
    const double C14077 =
        C19103 - ((xAB * cnst1522) + ((C14220 * C19076) * cnst806));
    const double cnst1528 = (C13713 * be) * cnst2;
    const double C13729 = ((C13602 - cnst1225) * cnst2) -
                          ((xAB * cnst1528) + ((C14077 * C19076) * cnst806));
    const double C17639 = (C13729 * C17433) * cnst845;
    const double C17563 = (C13012 * be) * cnst2;
    const double C16244 = ((C17563 - ((C16149 * C12328) * cnst2)) - C17639) -
                          ((C16833 * C17520) * cnst19);
    const double C17619 = (C13012 * C17433) * cnst845;
    const double C11068 =
        ((C17529 - ((C9496 * C12328) * cnst2)) - C17619) - (C17441 * C17603);
    const double C12690 =
        (-(((C11068 * C12324) * cnst2) + ((C16244 * C17519) * cnst19))) * p;
    const double C12742 = C12690 * cnst4;
    const double C12627 =
        ((cnst1507 - ((C11009 * C12431) * cnst4)) - C12742) * p;
    const double C452 =
        ((C12633 - ((C9667 * C12427) * cnst4)) - (C12627 * cnst4)) +
        (xAB * C3301);
    gz[3] += 3 * C452;
    gx[13] += 3 * C452;
    const double C9333 = -((yAB * C17552) + ((C13500 * C19078) * cnst806));
    const double C4755 =
        (C18526 - ((C6385 * C12431) * cnst4)) - ((C9333 * p) * cnst4);
    const double cnst1556 = (C4755 * be) * cnst4;
    const double C17635 =
        ((-((yAB * C17573) + ((C13881 * C19078) * cnst806))) * C17433) *
        cnst845;
    const double C17467 = C9333 * be;
    const double C17556 = C17467 * cnst2;
    const double C6358 = ((C17556 - ((C6373 * C12320) * cnst2)) - C17635) -
                         ((C13473 * C17517) * cnst19);
    const double C12367 =
        ((C12421 - ((C6215 * C12431) * cnst4)) - ((C6358 * p) * cnst4)) * p;
    const double C12451 = C12367 * cnst4;
    const double C784 =
        ((cnst1556 - ((C4680 * C12427) * cnst4)) - C12451) + (zAB * C1686);
    gx[28] += 3 * C784;
    gz[18] += 3 * C784;
    const double C8960 = -((zAB * C17544) + ((C13306 * C19079) * cnst806));
    const double C18525 = C8960 * p;
    const double C4455 =
        (C18526 - ((C6052 * C12428) * cnst4)) - (C18525 * cnst4);
    const double cnst1584 = (C4455 * be) * cnst4;
    const double C12416 = C5965 * p;
    const double C4427 = (C12419 - (C12428 * cnst134)) - (C12416 * cnst4);
    const double C17631 =
        ((-((zAB * C17569) + ((C13819 * C19079) * cnst806))) * C17433) *
        cnst845;
    const double C17463 = C8960 * be;
    const double C17548 = C17463 * cnst2;
    const double C5936 = ((C17548 - ((C5965 * C12320) * cnst2)) - C17631) -
                         ((C13402 * C17517) * cnst19);
    const double C12414 = C5936 * p;
    const double C12447 =
        (((C12421 - ((C5877 * C12428) * cnst4)) - (C12414 * cnst4)) * p) *
        cnst4;
    const double C735 =
        ((cnst1584 - ((C4427 * C12427) * cnst4)) - C12447) + (yAB * C1676);
    gx[20] += 3 * C735;
    gy[15] += 3 * C735;
    const double C5657 = -((zAB * C17529) + ((C13012 * C19079) * cnst806));
    const double C17494 = C5657 * be;
    const double cnst1613 = C17494 * cnst4;
    const double C17657 =
        ((-((zAB * C17563) + ((C13729 * C19079) * cnst806))) * C17433) *
        cnst845;
    const double C17591 = C17494 * cnst2;
    const double C8343 = ((C17591 - ((C8226 * C12324) * cnst2)) - C17657) -
                         ((C14698 * C17519) * cnst19);
    const double C12545 = C8343 * p;
    const double C12608 = C12545 * cnst4;
    const double C1942 =
        (cnst1305 - ((C6951 * C12427) * cnst4)) -
        ((((cnst1613 - ((C8226 * C12428) * cnst4)) - C12608) * p) * cnst4);
    const double C569 = C1942 + (xAB * C2488);
    gy[45] += 3 * C569;
    gx[50] += 3 * C569;
    const double C12645 = C9902 * p;
    const double C2960 = -(((C9919 * C12427) + C12645) * cnst4);
    const double C11558 =
        (3 * cnst648) - (((C10054 * C12324) * cnst2) + (C17439 * C17606));
    const double C9920 =
        ((3 * C12641) - ((C10054 * C12428) * cnst4)) - ((C11558 * p) * cnst4);
    const double C12640 = C9871 * cnst0;
    const double cnst1649 = (C15962 - C17610) * cnst51;
    const double C16436 = (3 * cnst1649) - (((C16345 * C12324) * cnst2) +
                                            ((C16934 * C17519) * cnst19));
    const double cnst1662 =
        ((-(((C11558 * C12320) * cnst2) + ((C16436 * C17517) * cnst19))) * p) *
        cnst4;
    const double C12642 =
        (((3 * C12640) - ((C11501 * C12428) * cnst4)) - cnst1662) * p;
    const double C235 = (yAB * C2960) - (((C9920 * C12427) + C12642) * cnst4);
    const double cnst1665 = 1.5 * C235;
    const double C12687 = C10603 * p;
    const double C9607 = -(((C10950 * C12428) + C12687) * cnst4);
    const double C12680 = C9684 * p;
    const double C9544 = -(((C9513 * C12428) + C12680) * cnst4);
    const double C12678 = C11009 * p;
    const double C9528 = -(((C9496 * C12428) + C12678) * cnst4);
    const double C2792 =
        ((C9607 * cnst4) - ((C9544 * C12427) * cnst4)) - ((C9528 * p) * cnst4);
    const double C109 = C2848 + (yAB * C2792);
    const double cnst1682 = 1.5 * C109;
    gz[65] += cnst1682 - cnst1665;
    gy[70] += cnst1682 - cnst1665;
    const double C12667 = C10603 * cnst0;
    const double C3274 =
        (((C9607 * cnst0) - (C12428 * C12632)) + C12667) - (C12645 * cnst4);
    const double C2939 =
        ((C12632 - ((C9902 * C12428) * cnst4)) + C12640) - (C12642 * cnst4);
    const double C473 = C2939 + (yAB * C3274);
    const double cnst1694 = 1.5 * C473;
    const double C12692 = C11215 * cnst0;
    const double cnst1702 =
        ((C12692 - (C12427 * C12693)) - (C12680 * cnst4)) * cnst4;
    const double cnst1704 =
        ((-(((C11215 * C12427) + C12687) * cnst4)) * cnst0) -
        (C12427 * cnst1702);
    const double C9683 = (C12693 - (C12427 * cnst645)) - (C12678 * cnst4);
    const double C3265 = (cnst1704 + C12667) - ((C9683 * p) * cnst4);
    const double C9869 = -(((C9887 * C12427) + C12697) * cnst4);
    const double C9870 = (C12641 - (C12427 * cnst687)) - C12736;
    const double C2929 =
        (((C9869 * cnst0) - ((C9870 * C12427) * cnst4)) + C12640) -
        ((((cnst687 - ((C11053 * C12427) * cnst4)) - C12735) * p) * cnst4);
    const double C466 = C2929 + (yAB * C3265);
    const double cnst1727 = 1.5 * C466;
    gz[9] += cnst1727 - cnst1694;
    gy[14] += cnst1727 - cnst1694;
    const double C12629 = C9684 * cnst0;
    const double cnst1729 = C9544 * cnst0;
    const double C2830 =
        ((cnst1729 - ((C9545 * C12428) * cnst4)) + C12629) - C12726;
    const double C431 = C2830 + (xAB * C3274);
    const double cnst1734 = 1.5 * C431;
    const double C16164 =
        ((3 * (C15904 - cnst768)) * cnst51) -
        (((C16149 * C12320) * cnst2) + ((C16833 * C17517) * cnst19));
    const double C10965 = ((3 * (C9513 - cnst642)) * cnst51) -
                          (((C9496 * C12320) * cnst2) + (C17435 * C17603));
    const double C12686 =
        (-(((C10965 * C12324) * cnst2) + ((C16164 * C17519) * cnst19))) * p;
    const double cnst1766 =
        ((((3 * C12629) - ((C11009 * C12427) * cnst4)) - (C12686 * cnst4)) *
         p) *
        cnst4;
    const double C2821 =
        ((cnst1702 - ((C9683 * C12427) * cnst4)) + C12629) - cnst1766;
    const double C424 = C2821 + (xAB * C3265);
    const double cnst1767 = 1.5 * C424;
    gz[4] += cnst1767 - cnst1734;
    gx[14] += cnst1767 - cnst1734;
    const double C18537 = C13028 * cnst0;
    const double cnst1769 = C6619 * cnst4;
    const double C17858 = (C18537 - (C12431 * cnst1769)) - (C17437 * C18500);
    const double C18510 = C17858 * cnst0;
    const double C18546 = (C4471 * p) * cnst4;
    const double C1693 = (C18510 - ((C5209 * C12428) * cnst4)) - C18546;
    gx[16] += 3 * ((C1480 - C1693) + (xAB * C1696));
    const double C2647 = -(((C7380 * C12427) + C12523) * cnst4);
    const double C7565 = (C12569 - (C12431 * cnst1250)) - ((C9222 * p) * cnst4);
    const double C2233 = -(((C7565 * C12427) + C12517) * cnst4);
    const double C786 = C2233 + (zAB * C2647);
    gy[28] += 3 * C786;
    gz[23] += 3 * C786;
    const double C18488 = C5254 * cnst0;
    const double C18548 = (C6197 * p) * cnst4;
    const double C4091 = (C18488 - ((C5626 * C12431) * cnst4)) - C18548;
    const double C18545 = (C4091 * p) * cnst4;
    const double C1527 = (C18510 - ((C5121 * C12427) * cnst4)) - C18545;
    gy[53] += 3 * ((C2443 - C1527) + (yAB * C2497));
    const double C12544 = C7937 * p;
    const double C6795 = -(((C8108 * C12431) + C12544) * cnst4);
    const double C12539 = C6935 * p;
    const double C6734 = -(((C6671 * C12431) + C12539) * cnst4);
    const double C12537 = C8226 * p;
    const double C6718 = -(((C6654 * C12431) + C12537) * cnst4);
    const double C1842 =
        ((C6795 * cnst4) - ((C6734 * C12427) * cnst4)) - ((C6718 * p) * cnst4);
    const double C156 = C1951 + (zAB * C1842);
    const double cnst1810 = 1.5 * C156;
    const double cnst1811 = C17442 * cnst4;
    const double cnst1815 = C10144 * cnst4;
    const double C12750 = p * cnst1815;
    const double C9951 = (cnst1811 - ((C9887 * C12431) * cnst4)) - C12750;
    const double C2970 = -(((C9951 * C12427) + C12647) * cnst4);
    const double cnst1820 = C17461 * cnst4;
    const double C12753 = (C11661 * p) * cnst4;
    const double C10039 = (cnst1820 - ((C10054 * C12431) * cnst4)) - C12753;
    const double C242 = (yAB * C2970) - (((C10039 * C12427) + C12648) * cnst4);
    const double cnst1827 = 1.5 * C242;
    gz[68] += cnst1810 - cnst1827;
    gy[73] += cnst1810 - cnst1827;
    const double C12700 = C11331 * cnst0;
    const double C12714 = C10865 * cnst4;
    const double C10161 = (C12700 - (C12428 * C12714)) - C12750;
    const double C12672 = C10779 * cnst0;
    const double C12716 = C10691 * cnst4;
    const double C10707 = (C12672 - (C12428 * C12716)) - C12748;
    const double C12673 = C10707 * p;
    const double C3598 = -(((C10161 * C12427) + C12673) * cnst4);
    const double C10162 = (C12714 - (C12428 * cnst1815)) - C12753;
    const double C12653 = ((C12716 - ((C11573 * C12428) * cnst4)) - C12752) * p;
    const double C3070 = -(((C10162 * C12427) + C12653) * cnst4);
    const double C739 = C3070 + (yAB * C3598);
    gz[20] += 3 * C739;
    gy[25] += 3 * C739;
    const double C12527 = C7937 * cnst0;
    const double C12555 = C8489 * cnst0;
    const double cnst1851 =
        ((C12555 - (C12427 * C12556)) - (C12539 * cnst4)) * cnst4;
    const double cnst1853 = ((-(((C8489 * C12427) + C12544) * cnst4)) * cnst0) -
                            (C12427 * cnst1851);
    const double C6934 = (C12556 - (C12427 * cnst388)) - (C12537 * cnst4);
    const double C2461 = (cnst1853 + C12527) - ((C6934 * p) * cnst4);
    const double C12510 = C7397 * cnst0;
    const double C7395 = -(((C7413 * C12427) + C12558) * cnst4);
    const double C7396 = (C12511 - (C12427 * cnst429)) - C12601;
    const double C2137 =
        (((C7395 * cnst0) - ((C7396 * C12427) * cnst4)) + C12510) -
        ((((cnst429 - ((C8270 * C12427) * cnst4)) - C12600) * p) * cnst4);
    const double C632 = C2137 + (zAB * C2461);
    const double cnst1876 = 1.5 * C632;
    const double C9824 = -(((C10779 * C12428) + C12698) * cnst4);
    const double cnst1880 = C9824 * cnst4;
    const double C3430 = (C12672 - (C12428 * cnst1880)) - (C12673 * cnst4);
    const double C12671 = C10691 * cnst0;
    const double C3376 =
        (((C9824 * cnst0) - ((C10707 * C12428) * cnst4)) + C12671) -
        (C12653 * cnst4);
    const double C599 = C3376 + (yAB * C3430);
    const double cnst1891 = 1.5 * C599;
    gz[54] += cnst1876 - cnst1891;
    gy[59] += cnst1876 - cnst1891;
    const double cnst1893 = C6531 * cnst4;
    const double C17800 = (C18537 - (C12428 * cnst1893)) - (C17437 * C18496);
    const double C18521 = C5757 * p;
    const double C4924 = (C18534 - (C12428 * C18516)) - (C18521 * cnst4);
    const double cnst1907 = (C5772 - C19080) * cnst51;
    const double C13096 = -((xAB * C17565) + (C17435 * C19085));
    const double cnst1913 = cnst1383 * cnst2;
    const double C5787 =
        cnst1907 - ((xAB * cnst1913) + ((C13096 * C19076) * cnst806));
    const double C18547 = (C5787 * p) * cnst4;
    const double C3977 = (C18488 - ((C5507 * C12428) * cnst4)) - C18547;
    const double C18543 = (C3977 * p) * cnst4;
    const double C1355 =
        ((C17800 * cnst0) - ((C4924 * C12427) * cnst4)) - C18543;
    const double C12636 = C9777 * cnst0;
    const double cnst1928 =
        (-(((C16862 * C12320) * cnst2) + ((C17218 * C17517) * cnst19))) *
        C17517;
    const double cnst1933 =
        (cnst1649 - (((C16215 * C12320) * cnst2) + (cnst1928 * cnst19))) *
        C17520;
    const double cnst1935 = (C12834 - C19085) * cnst51;
    const double C13865 = -((xAB * C17580) + ((C14154 * C19076) * cnst806));
    const double cnst1943 = (C13096 * be) * cnst2;
    const double cnst1947 =
        ((cnst1935 - ((xAB * cnst1943) + ((C13865 * C19076) * cnst806))) *
         C17433) *
        cnst845;
    const double cnst1948 = C5787 * be;
    const double C11316 =
        (((cnst1948 * cnst2) - ((C11053 * C12328) * cnst2)) - cnst1947) -
        (cnst1933 * cnst19);
    const double C12746 = (C11316 * p) * cnst4;
    const double C12729 =
        (((C12636 - ((C11200 * C12428) * cnst4)) - C12746) * p) * cnst4;
    const double C529 =
        ((((C10161 * cnst0) - ((C10707 * C12427) * cnst4)) - C12729) - C1355) +
        (zAB * C3292);
    gz[10] += 3 * C529;
    const double C12415 = C5154 * p;
    const double C4299 = -(((C5526 * C12431) + C12415) * cnst4);
    const double C4208 = -(((C4144 * C12431) + C12412) * cnst4);
    const double C4300 = -(((C4317 * C12431) + C12416) * cnst4);
    const double C1036 =
        ((C4299 * cnst4) - ((C4208 * C12428) * cnst4)) - ((C4300 * p) * cnst4);
    const double C287 = C1144 + (zAB * C1036);
    const double cnst1971 = 1.5 * C287;
    const double cnst1972 = C17431 * cnst4;
    const double cnst1976 = C9777 * cnst4;
    const double C12739 = p * cnst1976;
    const double C9576 = (cnst1972 - ((C9513 * C12431) * cnst4)) - C12739;
    const double C2812 = -(((C9576 * C12428) + C12628) * cnst4);
    const double cnst1981 = C17446 * cnst4;
    const double C12737 = (C11068 * p) * cnst4;
    const double C9560 = (cnst1981 - ((C9496 * C12431) * cnst4)) - C12737;
    const double C81 = (xAB * C2812) - (((C9560 * C12428) + C12627) * cnst4);
    const double cnst1988 = 1.5 * C81;
    gz[61] += cnst1988 - cnst1971;
    gx[71] += cnst1988 - cnst1971;
    const double C12381 = C5154 * cnst0;
    const double C12379 = (-(((C5645 * C12428) + C12415) * cnst4)) * cnst0;
    const double C1656 =
        ((C12379 - (C12428 * cnst1045)) + C12381) - ((C4427 * p) * cnst4);
    const double C12369 = C4697 * cnst0;
    const double C4555 = -(((C4524 * C12428) + C12422) * cnst4);
    const double C12364 = C4555 * cnst0;
    const double C1228 =
        ((C12364 - ((C4556 * C12428) * cnst4)) + C12369) -
        ((((cnst175 - ((C5921 * C12428) * cnst4)) - C12467) * p) * cnst4);
    const double C763 = C1228 + (zAB * C1656);
    const double cnst2010 = 1.5 * C763;
    const double C12676 = C10865 * cnst0;
    const double C10689 = -(((C10865 * C12427) + C12698) * cnst4);
    const double C10690 = (C12676 - (C12427 * C12716)) - C12743;
    const double C3571 =
        (C12676 - ((C10689 * C12427) * cnst4)) - ((C10690 * p) * cnst4);
    const double C3367 =
        (((C10689 * cnst0) - ((C10690 * C12427) * cnst4)) + C12671) -
        ((((C12716 - ((C11200 * C12427) * cnst4)) - C12742) * p) * cnst4);
    const double C676 = C3367 + (xAB * C3571);
    const double cnst2032 = 1.5 * C676;
    gz[19] += cnst2032 - cnst2010;
    gx[29] += cnst2032 - cnst2010;
    const double C12674 = (-(((C11331 * C12428) + C12710) * cnst4)) * cnst0;
    const double C9793 = -(((C9777 * C12428) + C12691) * cnst4);
    const double C3448 = (C12674 - (C12427 * cnst1880)) - ((C9793 * p) * cnst4);
    const double C2902 =
        (cnst1880 - ((C9793 * C12427) * cnst4)) -
        (((-(((C11068 * C12428) + C12690) * cnst4)) * p) * cnst4);
    const double C571 = C2902 + (xAB * C3448);
    gz[45] += 3 * C571;
    gx[55] += 3 * C571;
    const double C12491 = C6935 * cnst0;
    const double C14617 =
        ((3 * (C14357 - cnst510)) * cnst51) -
        (((C14602 * C12320) * cnst2) + ((C15291 * C17517) * cnst19));
    const double C8123 = ((3 * (C6671 - cnst385)) * cnst51) -
                         (((C6654 * C12320) * cnst2) + (C17435 * C17588));
    const double C12543 =
        (-(((C8123 * C12328) * cnst2) + ((C14617 * C17520) * cnst19))) * p;
    const double cnst2083 =
        ((((3 * C12491) - ((C8226 * C12427) * cnst4)) - (C12543 * cnst4)) * p) *
        cnst4;
    const double C548 =
        (((cnst1851 - ((C6934 * C12427) * cnst4)) + C12491) - cnst2083) +
        (xAB * C2461);
    const double cnst2084 = 1.5 * C548;
    const double C6560 = -((xAB * cnst865) + ((C12967 * C19076) * cnst806));
    const double C18535 = C6560 * p;
    const double C5105 = -(((C5641 * C12428) + C18535) * cnst4);
    const double cnst2093 = (C5105 * be) * cnst4;
    const double cnst2098 = (C6560 * be) * cnst4;
    const double C15203 =
        ((C17575 - ((C15165 * C12324) * cnst2)) - C17646) - (C17439 * C17600);
    const double cnst2108 = (C15203 * C12772) * cnst19;
    const double cnst2116 = ((cnst900 - ((C14430 * C12324) * cnst2)) -
                             ((C15198 * C17433) * cnst845)) -
                            (C17439 * cnst2108);
    const double C14415 = cnst2116 + C17703;
    const double C17650 = (C14204 * C17433) * cnst845;
    const double C15647 =
        ((C17582 - ((C15573 * C12324) * cnst2)) - C17650) - (C17439 * C17601);
    const double cnst2125 = (C15647 * C12772) * cnst19;
    const double cnst2133 = ((cnst936 - ((C15203 * C12324) * cnst2)) -
                             ((C15642 * C17433) * cnst845)) -
                            (C17439 * cnst2125);
    const double C15320 = cnst2133 + C17705;
    const double C17599 = (C15320 * C12772) * cnst19;
    const double cnst2137 =
        ((-(((C14415 * C12328) * cnst2) + (C17441 * C17599))) * C17517) *
        cnst19;
    const double C7045 = (((C17525 - ((C8373 * C12324) * cnst2)) - C17617) -
                          (C17439 * cnst1093)) +
                         C17698;
    const double C17589 = (C14415 * C12772) * cnst19;
    const double C7302 = -(((C7045 * C12328) * cnst2) + (C17441 * C17589));
    const double C8731 = -(((C7302 * C12320) * cnst2) + cnst2137);
    const double C12560 = C8731 * p;
    const double C7865 =
        ((cnst2098 - (C12428 * C12571)) + C12527) - (C12560 * cnst4);
    const double C12528 = C7865 * p;
    const double C2470 =
        ((cnst2093 - (C12428 * cnst1305)) + C12527) - (C12528 * cnst4);
    const double C6590 = -((yAB * cnst1240) + ((C14767 * C19078) * cnst806));
    const double C18518 = C6590 * p;
    const double C4074 = -(((C5626 * C12428) + C18518) * cnst4);
    const double cnst2162 = (C4074 * be) * cnst4;
    const double cnst2168 = (C6590 * be) * cnst4;
    const double cnst2173 = (C14415 - C17599) * cnst51;
    const double C17652 = (C14301 * C17433) * cnst845;
    const double C15815 = ((C17585 - ((C15756 * C12324) * cnst2)) - C17652) -
                          ((C15852 * C17519) * cnst19);
    const double cnst2188 = ((cnst1437 - ((C15647 * C12324) * cnst2)) -
                             ((C15810 * C17433) * cnst845)) -
                            ((C15815 * C17519) * cnst19);
    const double C15677 = cnst2188 + C17706;
    const double cnst2194 =
        (-(((C15320 * C12320) * cnst2) + ((C15677 * C17517) * cnst19))) *
        C17517;
    const double C14669 = -(((C14415 * C12320) * cnst2) + (C17435 * C17599));
    const double cnst2203 =
        (cnst2173 - (((C14669 * C12320) * cnst2) + (cnst2194 * cnst19))) *
        C17520;
    const double cnst2205 = (C7045 - C17589) * cnst51;
    const double C7029 = -(((C7045 * C12320) * cnst2) + (C17435 * C17589));
    const double C8211 =
        cnst2205 - (((C7029 * C12320) * cnst2) + ((C14669 * C17517) * cnst19));
    const double C12554 =
        (-(((C8211 * C12328) * cnst2) + (cnst2203 * cnst19))) * p;
    const double C12606 = C12554 * cnst4;
    const double C12586 =
        ((((cnst2168 - ((C8358 * C12428) * cnst4)) + C12491) - C12606) * p) *
        cnst4;
    const double C555 =
        (((cnst2162 - ((C6951 * C12428) * cnst4)) + C12491) - C12586) +
        (xAB * C2470);
    const double cnst2218 = 1.5 * C555;
    gy[49] += cnst2084 - cnst2218;
    gx[54] += cnst2084 - cnst2218;
    const double C18540 = C6575 * p;
    const double C18509 = (-(((C6619 * C12428) + C18540) * cnst4)) * cnst0;
    const double C1517 =
        (C18509 - ((C5105 * C12427) * cnst4)) - ((C4074 * p) * cnst4);
    const double cnst2228 = cnst864 * cnst4;
    const double C12562 = C7302 * p;
    const double C7320 =
        ((cnst2228 - (C12428 * C12569)) + C12555) - (C12562 * cnst4);
    const double C611 =
        ((((C7320 * cnst0) - ((C7865 * C12427) * cnst4)) - C12586) - C1517) +
        (yAB * C2488);
    gy[50] += 3 * C611;
    const double C18539 = C5641 * p;
    const double C17775 = -(((C5285 * C12431) + C18539) * cnst4);
    const double C18506 = C17775 * cnst0;
    const double C4939 = -(((C5522 * C12431) + C18535) * cnst4);
    const double C6067 = -((xAB * cnst950) + ((C13351 * C19076) * cnst806));
    const double C18523 = C6067 * p;
    const double C4251 = -(((C5757 * C12431) + C18523) * cnst4);
    const double C18499 = C4251 * p;
    const double C1375 =
        (C18506 - ((C4939 * C12428) * cnst4)) - (C18499 * cnst4);
    const double C12701 = C10779 * cnst4;
    const double C10255 = (((C17527 - ((C11331 * C12328) * cnst2)) - C17618) -
                           (C17441 * cnst1347)) +
                          C17707;
    const double C16020 = (((C17596 - ((C16035 * C12328) * cnst2)) - C17661) -
                           (C17441 * cnst1365)) +
                          C17712;
    const double C17605 = (C16020 * C12772) * cnst19;
    const double C10239 = -(((C10255 * C12320) * cnst2) + (C17435 * C17605));
    const double C12703 = C10239 * p;
    const double C9840 =
        ((cnst1301 - (C12431 * C12701)) + C12696) - (C12703 * cnst4);
    const double C17203 =
        ((C17582 - ((C17114 * C12328) * cnst2)) - C17650) - (C17441 * C17612);
    const double cnst2288 = (C17203 * C12772) * cnst19;
    const double cnst2296 = ((cnst876 - ((C16775 * C12328) * cnst2)) -
                             ((C17197 * C17433) * cnst845)) -
                            (C17441 * cnst2288);
    const double C16891 = cnst2296 + C17714;
    const double C17609 = (C16891 * C12772) * cnst19;
    const double C16495 = -(((C16020 * C12324) * cnst2) + (C17439 * C17609));
    const double C10422 = -(((C10255 * C12324) * cnst2) + (C17439 * C17605));
    const double C11904 =
        -(((C10422 * C12320) * cnst2) + ((C16495 * C17517) * cnst19));
    const double C12718 = C11904 * p;
    const double C10632 =
        ((cnst2098 - (C12431 * C12716)) + C12667) - (C12718 * cnst4);
    const double cnst2313 = (C6067 * be) * cnst4;
    const double C17713 = (C16020 - C17609) * cnst51;
    const double C17371 = ((C17585 - ((C17297 * C12328) * cnst2)) - C17652) -
                          ((C17393 * C17520) * cnst19);
    const double cnst2332 = ((cnst978 - ((C17203 * C12328) * cnst2)) -
                             ((C17365 * C17433) * cnst845)) -
                            ((C17371 * C17520) * cnst19);
    const double C17233 = cnst2332 + C17715;
    const double cnst2338 =
        (-(((C16891 * C12324) * cnst2) + ((C17233 * C17519) * cnst19))) *
        C17519;
    const double cnst2344 =
        ((C17713 - (((C16495 * C12324) * cnst2) + (cnst2338 * cnst19))) *
         C17517) *
        cnst19;
    const double C17709 = (C10255 - C17605) * cnst51;
    const double C11617 =
        C17709 - (((C10422 * C12324) * cnst2) + ((C16495 * C17519) * cnst19));
    const double C12749 =
        ((-(((C11617 * C12320) * cnst2) + cnst2344)) * p) * cnst4;
    const double C12643 =
        (((cnst2313 - ((C11573 * C12431) * cnst4)) + C12640) - C12749) * p;
    const double C12731 = C12643 * cnst4;
    const double C543 =
        ((((C9840 * cnst0) - ((C10632 * C12428) * cnst4)) - C12731) - C1375) +
        (zAB * C3310);
    gz[11] += 3 * C543;
    const double C17833 = -(((C6531 * C12431) + C18540) * cnst4);
    const double C18505 = C17833 * cnst0;
    const double C3993 = -(((C5507 * C12431) + C18518) * cnst4);
    const double C18495 = C3993 * p;
    const double C1365 =
        (C18505 - ((C4939 * C12427) * cnst4)) - (C18495 * cnst4);
    const double C12717 = C10422 * p;
    const double C10222 =
        ((cnst2228 - (C12431 * C12714)) + C12692) - (C12717 * cnst4);
    const double cnst2382 =
        (-(((C16891 * C12320) * cnst2) + ((C17233 * C17517) * cnst19))) *
        C17517;
    const double C16259 = -(((C16020 * C12320) * cnst2) + (C17435 * C17609));
    const double cnst2392 =
        ((C17713 - (((C16259 * C12320) * cnst2) + (cnst2382 * cnst19))) *
         C17519) *
        cnst19;
    const double C11112 =
        C17709 - (((C10239 * C12320) * cnst2) + ((C16259 * C17517) * cnst19));
    const double C12695 = (-(((C11112 * C12324) * cnst2) + cnst2392)) * p;
    const double C12745 = C12695 * cnst4;
    const double C12631 =
        (((cnst2168 - ((C11200 * C12431) * cnst4)) + C12629) - C12745) * p;
    const double C12727 = C12631 * cnst4;
    const double C536 =
        ((((C10222 * cnst0) - ((C10632 * C12427) * cnst4)) - C12727) - C1365) +
        (zAB * C3301);
    gz[13] += 3 * C536;
    const double C6272 =
        ((C17552 - ((C4789 * C12320) * cnst2)) - C17633) - (C17435 * C17543);
    const double C4571 = (C12405 - (C12431 * cnst1028)) - ((C6272 * p) * cnst4);
    const double C1209 = -(((C4571 * C12428) + C12367) * cnst4);
    const double C665 = C1209 + (zAB * C1540);
    gx[56] += 3 * C665;
    gz[46] += 3 * C665;
    const double C5805 =
        ((C17544 - ((C4317 * C12320) * cnst2)) - C17629) - (C17435 * C17542);
    const double C1035 =
        (C12338 - ((C4192 * C12428) * cnst4)) -
        (((-(((C5805 * C12431) + C12414) * cnst4)) * p) * cnst4);
    const double C497 = C1035 + (yAB * C1378);
    gx[6] += 3 * C497;
    gy[1] += 3 * C497;
    const double C8167 =
        ((C17529 - ((C6654 * C12324) * cnst2)) - C17619) - (C17439 * C17588);
    const double C1897 =
        (C12488 - ((C6825 * C12427) * cnst4)) -
        (((-(((C8167 * C12431) + C12545) * cnst4)) * p) * cnst4);
    const double C450 = C1897 + (xAB * C2341);
    gy[3] += 3 * C450;
    gx[8] += 3 * C450;
    const double C12634 = C9576 * cnst0;
    const double cnst2441 = cnst1948 * cnst4;
    const double C12728 =
        (((cnst2441 - ((C11053 * C12431) * cnst4)) - C12746) * p) * cnst4;
    const double C123 =
        ((C12634 - ((C9667 * C12428) * cnst4)) - C12728) + (yAB * C2812);
    const double cnst2445 = 1.5 * C123;
    const double C2980 = ((C10038 * cnst4) - ((C9951 * C12428) * cnst4)) -
                         ((C10039 * p) * cnst4);
    const double C12646 = C9951 * cnst0;
    const double C8858 =
        (3 * cnst1907) - ((yAB * C17544) + ((C13306 * C19078) * cnst806));
    const double C17462 = C8858 * be;
    const double cnst2462 = C17462 * cnst4;
    const double C17547 =
        ((3 * cnst1935) - ((yAB * C17569) + ((C13819 * C19078) * cnst806))) *
        C17433;
    const double C17630 = C17547 * cnst845;
    const double C17546 = C17462 * cnst2;
    const double C11734 = ((C17546 - ((C11558 * C12328) * cnst2)) - C17630) -
                          ((C16436 * C17520) * cnst19);
    const double C12755 = (C11734 * p) * cnst4;
    const double C3034 =
        ((3 * C12646) - ((C10039 * C12428) * cnst4)) -
        ((((cnst2462 - ((C11558 * C12431) * cnst4)) - C12755) * p) * cnst4);
    const double C249 = C3034 + (yAB * C2980);
    const double cnst2479 = 1.5 * C249;
    gz[66] += cnst2445 - cnst2479;
    gy[71] += cnst2445 - cnst2479;
    const double C12651 = C10144 * cnst0;
    const double cnst2486 =
        C12651 - (((-(((C10144 * C12427) + C12705) * cnst4)) * C12427) * cnst4);
    const double C3043 =
        cnst2486 -
        ((((C12651 - ((C11573 * C12427) * cnst4)) - C12746) * p) * cnst4);
    const double C718 = C3043 + (yAB * C3571);
    const double cnst2492 = 1.5 * C718;
    const double cnst2493 = C10161 * cnst4;
    const double C3580 =
        ((C12674 - (C12428 * cnst2493)) + C12676) - ((C10162 * p) * cnst4);
    const double C3052 =
        ((cnst2493 - ((C10162 * C12428) * cnst4)) + C12651) -
        (((((3 * C12651) - ((C11661 * C12428) * cnst4)) - C12755) * p) * cnst4);
    const double C725 = C3052 + (yAB * C3580);
    const double cnst2510 = 1.5 * C725;
    gz[24] += cnst2492 - cnst2510;
    gy[29] += cnst2492 - cnst2510;
    const double cnst2511 = std::sqrt(3);
    const double cnst2513 = (C4939 * be) * cnst4;
    const double C12668 = C10632 * p;
    const double C3283 =
        ((cnst2513 - (C12431 * C12633)) + C12667) - (C12668 * cnst4);
    const double cnst2520 = (C4251 * be) * cnst4;
    const double C2949 =
        ((cnst2520 - ((C9935 * C12431) * cnst4)) + C12640) - C12731;
    const double cnst2525 = cnst2511 * (C2949 + (yAB * C3283));
    const double cnst2526 = 0.5 * cnst2511;
    const double cnst2529 = (cnst2526 * C473) + (cnst2526 * C466);
    gz[7] += cnst2525 - cnst2529;
    gy[12] += cnst2525 - cnst2529;
    const double C193 = C2959 + (xAB * C2960);
    const double cnst2531 = 1.5 * C193;
    const double C2791 =
        ((3 * cnst1729) - ((C9528 * C12427) * cnst4)) -
        (((-(((C10965 * C12428) + C12686) * cnst4)) * p) * cnst4);
    const double C67 = C2791 + (xAB * C2792);
    const double cnst2542 = 1.5 * C67;
    gz[60] += cnst2542 - cnst2531;
    gx[70] += cnst2542 - cnst2531;
    const double cnst2545 = (C3993 * be) * cnst4;
    const double C2839 =
        ((cnst2545 - ((C9667 * C12431) * cnst4)) + C12629) - C12727;
    const double cnst2550 = cnst2511 * (C2839 + (xAB * C3283));
    const double cnst2553 = (cnst2526 * C431) + (cnst2526 * C424);
    gz[2] += cnst2550 - cnst2553;
    gx[12] += cnst2550 - cnst2553;
    const double C200 =
        ((C12646 - ((C9935 * C12427) * cnst4)) - C12728) + (xAB * C2970);
    const double cnst2558 = 1.5 * C200;
    const double C2802 =
        ((C9637 * cnst4) - ((C9576 * C12427) * cnst4)) - ((C9560 * p) * cnst4);
    const double C5270 = ((3 * (C5254 - cnst1236)) * cnst51) -
                         ((xAB * C17529) + ((C13012 * C19076) * cnst806));
    const double C17448 = C5270 * be;
    const double cnst2577 = C17448 * cnst4;
    const double C13044 = ((3 * (C12770 - cnst1229)) * cnst51) -
                          ((xAB * C17563) + ((C13729 * C19076) * cnst806));
    const double C17621 = (C13044 * C17433) * cnst845;
    const double C17533 = C17448 * cnst2;
    const double C11156 = ((C17533 - ((C10965 * C12328) * cnst2)) - C17621) -
                          ((C16164 * C17520) * cnst19);
    const double C12741 = (C11156 * p) * cnst4;
    const double C2801 =
        ((3 * C12634) - ((C9560 * C12427) * cnst4)) -
        ((((cnst2577 - ((C10965 * C12431) * cnst4)) - C12741) * p) * cnst4);
    const double C74 = C2801 + (xAB * C2802);
    const double cnst2596 = 1.5 * C74;
    gz[63] += cnst2596 - cnst2558;
    gx[73] += cnst2596 - cnst2558;
    const double C2884 = (C12636 - ((C9793 * C12428) * cnst4)) - C12729;
    const double C557 = C2884 + (xAB * C3430);
    const double cnst2601 = 1.5 * C557;
    const double cnst2608 = ((C12700 - (C12427 * C12701)) - C12739) * cnst4;
    const double cnst2610 =
        ((-(((C11331 * C12427) + C12689) * cnst4)) * cnst0) -
        (C12427 * cnst2608);
    const double C9776 = (C12701 - (C12427 * cnst1976)) - C12737;
    const double C3421 = (cnst2610 + C12672) - ((C9776 * p) * cnst4);
    const double C2875 =
        ((cnst2608 - ((C9776 * C12427) * cnst4)) + C12636) -
        (((((3 * C12636) - ((C11068 * C12427) * cnst4)) - C12741) * p) * cnst4);
    const double C550 = C2875 + (xAB * C3421);
    const double cnst2627 = 1.5 * C550;
    gz[49] += cnst2627 - cnst2601;
    gx[59] += cnst2627 - cnst2601;
    const double C12344 = C4095 * cnst4;
    const double C12778 =
        ((C17559 - ((C12794 * C12320) * cnst2)) - C17637) - (C17435 * C17558);
    const double cnst2637 = (C12778 * C12772) * cnst19;
    const double cnst2645 = ((cnst1200 - ((C5258 * C12320) * cnst2)) -
                             ((C12790 * C17433) * cnst845)) -
                            (C17435 * cnst2637);
    const double C3758 = cnst2645 + C17677;
    const double C12323 = C3758 * cnst0;
    const double C13606 =
        ((C17575 - ((C13607 * C12320) * cnst2)) - C17646) - (C17435 * C17577);
    const double cnst2654 = (C13606 * C12772) * cnst19;
    const double cnst2662 = ((cnst1190 - ((C12778 * C12320) * cnst2)) -
                             ((C13602 * C17433) * cnst845)) -
                            (C17435 * cnst2654);
    const double C12777 = cnst2662 + C17684;
    const double cnst2664 = (C12777 * C12772) * cnst19;
    const double C4030 = -(((C3758 * C12328) * cnst2) + (C17441 * cnst2664));
    const double cnst2667 = C4030 * cnst4;
    const double C13145 =
        ((C17567 - ((C12897 * C12320) * cnst2)) - C17641) - (C17435 * C17571);
    const double cnst2683 = ((cnst1288 - ((C4507 * C12320) * cnst2)) -
                             ((C13141 * C17433) * cnst845)) -
                            ((C13145 * C17517) * cnst19);
    const double C5407 = cnst2683 + C17681;
    const double C12457 = (C5407 * p) * cnst4;
    const double C3822 = (C12323 - (C12431 * cnst2667)) - C12457;
    const double C12433 = (C3822 * p) * cnst4;
    const double C1530 = ((cnst1077 - (C12427 * C12344)) + C12380) - C12433;
    const double C13293 = ((C17573 - ((C13294 * C12320) * cnst2)) - C17645) -
                          ((C13885 * C17517) * cnst19);
    const double cnst2705 =
        ((-((xAB * C17573) + ((C13881 * C19076) * cnst806))) * C17433) *
        cnst845;
    const double cnst2706 = C6459 * be;
    const double cnst2712 =
        (((cnst2706 * cnst2) - ((C6272 * C12320) * cnst2)) - cnst2705) -
        ((C13293 * C17517) * cnst19);
    const double C4062 = (cnst2667 - ((C5407 * C12431) * cnst4)) -
                         (((cnst2712 + C17683) * p) * cnst4);
    const double C12438 = (C4062 * p) * cnst4;
    const double C1198 =
        ((cnst1148 - ((C4571 * C12427) * cnst4)) + C12365) - C12438;
    const double C658 = C1198 + (zAB * C1530);
    gx[58] += 3 * C658;
    gz[48] += 3 * C658;
    const double cnst2713 = C5526 * cnst4;
    const double C4175 = (C12382 - (C12428 * cnst2713)) - (C17437 * C12346);
    const double cnst2719 = (C4924 * be) * cnst4;
    const double C12397 = C4883 * cnst4;
    const double cnst2722 = C4127 * cnst4;
    const double C12460 = p * cnst2722;
    const double C12337 = ((C12401 - (C12428 * C12397)) - C12460) * cnst4;
    const double C3934 = -(((C3758 * C12324) * cnst2) + (C17439 * cnst2664));
    const double cnst2730 = C3934 * cnst4;
    const double cnst2733 = (C4144 - C17540) * cnst51;
    const double C13100 =
        ((C17565 - ((C12838 * C12320) * cnst2)) - C17640) - (C17435 * C17572);
    const double cnst2747 = ((cnst1913 - ((C4127 * C12320) * cnst2)) -
                             ((C13096 * C17433) * cnst845)) -
                            ((C13100 * C17517) * cnst19);
    const double C5348 = cnst2747 + cnst2733;
    const double C12455 = (C5348 * p) * cnst4;
    const double C3790 = (C12323 - (C12428 * cnst2730)) - C12455;
    const double C12430 = (C3790 * p) * cnst4;
    const double C1358 =
        ((cnst2719 - (C12427 * C12337)) + (C4175 * cnst0)) - C12430;
    const double C4176 =
        (cnst2713 - ((C4144 * C12428) * cnst4)) - (C17437 * C12354);
    const double C4221 =
        (C18516 - ((C5757 * C12428) * cnst4)) - ((C5992 * p) * cnst4);
    const double cnst2759 = (C4221 * be) * cnst4;
    const double C4159 = (C12397 - (C12428 * cnst2722)) - ((C5805 * p) * cnst4);
    const double C13232 = ((C17569 - ((C13233 * C12320) * cnst2)) - C17642) -
                          ((C13823 * C17517) * cnst19);
    const double cnst2782 =
        ((-((xAB * C17569) + ((C13819 * C19076) * cnst806))) * C17433) *
        cnst845;
    const double cnst2788 =
        (((cnst1421 * cnst2) - ((C5805 * C12320) * cnst2)) - cnst2782) -
        ((C13232 * C17517) * cnst19);
    const double C3950 = (cnst2730 - ((C5348 * C12428) * cnst4)) -
                         (((cnst2788 + C17682) * p) * cnst4);
    const double C12434 = (C3950 * p) * cnst4;
    const double C1013 =
        ((cnst2759 - ((C4159 * C12427) * cnst4)) + (C4176 * cnst0)) - C12434;
    const double C483 = C1013 + (yAB * C1358);
    gx[5] += 3 * C483;
    gy[0] += 3 * C483;
    const double C12509 = C7380 * cnst4;
    const double C12496 = C7045 * cnst0;
    const double cnst2792 = C7302 * cnst4;
    const double cnst2801 = ((C17550 - ((C7580 * C12324) * cnst2)) - C17632) -
                            ((C14951 * C17519) * cnst19);
    const double C8775 = cnst2801 + C17700;
    const double C12610 = (C8775 * p) * cnst4;
    const double C7110 = (C12496 - (C12431 * cnst2792)) - C12610;
    const double C12589 = (C7110 * p) * cnst4;
    const double C2656 = ((cnst841 - (C12428 * C12509)) + C12530) - C12589;
    const double cnst2816 = ((C17556 - ((C9222 * C12324) * cnst2)) - C17635) -
                            ((C15037 * C17519) * cnst19);
    const double C7336 = (cnst2792 - ((C8775 * C12431) * cnst4)) -
                         (((cnst2816 + C17702) * p) * cnst4);
    const double C12591 = (C7336 * p) * cnst4;
    const double C2242 =
        ((cnst1556 - ((C7565 * C12428) * cnst4)) + C12515) - C12591;
    const double C793 = C2242 + (zAB * C2656);
    gy[26] += 3 * C793;
    gz[21] += 3 * C793;
    const double C12516 = C7460 * p;
    const double C2178 = -(((C7477 * C12427) + C12516) * cnst4);
    const double C9178 =
        (3 * C17700) - (((C7669 * C12328) * cnst2) + (C17441 * C17594));
    const double C7478 =
        ((3 * C12511) - ((C7669 * C12431) * cnst4)) - ((C9178 * p) * cnst4);
    const double C15080 = (3 * C17704) - (((C14862 * C12328) * cnst2) +
                                          ((C15451 * C17520) * cnst19));
    const double cnst2849 =
        ((-(((C9178 * C12320) * cnst2) + ((C15080 * C17517) * cnst19))) * p) *
        cnst4;
    const double C12513 =
        (((3 * C12510) - ((C9121 * C12431) * cnst4)) - cnst2849) * p;
    const double cnst2852 =
        cnst2511 * ((zAB * C2178) - (((C7478 * C12427) + C12513) * cnst4));
    const double cnst2855 = (cnst2526 * C242) + (cnst2526 * C156);
    gy[43] += cnst2852 - cnst2855;
    gz[38] += cnst2852 - cnst2855;
    const double C12525 = C6795 * cnst0;
    const double C2479 =
        ((C12525 - (C12431 * C12494)) + C12527) - (C12516 * cnst4);
    const double C2157 =
        ((C12494 - ((C7460 * C12431) * cnst4)) + C12510) - (C12513 * cnst4);
    const double cnst2866 = cnst2511 * (C2157 + (zAB * C2479));
    const double cnst2869 = (cnst2526 * C599) + (cnst2526 * C632);
    gy[57] += cnst2866 - cnst2869;
    gz[52] += cnst2866 - cnst2869;
    const double C12368 = C4680 * p;
    const double C1210 = -(((C4588 * C12428) + C12368) * cnst4);
    const double C6329 =
        (3 * C17681) - (((C4789 * C12328) * cnst2) + (C17441 * C17543));
    const double C4589 =
        ((3 * C12361) - ((C4789 * C12431) * cnst4)) - ((C6329 * p) * cnst4);
    const double C13519 = (3 * C17687) - (((C13294 * C12328) * cnst2) +
                                          ((C13885 * C17520) * cnst19));
    const double cnst2902 =
        ((-(((C6329 * C12324) * cnst2) + ((C13519 * C17519) * cnst19))) * p) *
        cnst4;
    const double C12370 =
        (((3 * C12369) - ((C6373 * C12431) * cnst4)) - cnst2902) * p;
    const double cnst2905 =
        cnst2511 * ((zAB * C1210) - (((C4589 * C12428) + C12370) * cnst4));
    const double cnst2908 = (cnst2526 * C287) + (cnst2526 * C81);
    gx[41] += cnst2905 - cnst2908;
    gz[31] += cnst2905 - cnst2908;
    const double C18503 = C5522 * cnst0;
    const double C18538 = C5522 * p;
    const double C17766 = -(((C5285 * C12428) + C18538) * cnst4);
    const double C18498 = C4221 * p;
    const double C1335 =
        (((C17766 * cnst0) - ((C4924 * C12428) * cnst4)) + C18503) -
        (C18498 * cnst4);
    const double C515 = (C3376 - C1335) + (zAB * C3274);
    const double C18513 = C5507 * p;
    const double C4878 = (C18533 - (C12427 * C18516)) - (C18513 * cnst4);
    const double cnst2931 = ((-(((C6531 * C12427) + C18538) * cnst4)) * cnst0) -
                            ((C4878 * C12427) * cnst4);
    const double C18512 = C5538 * p;
    const double C3928 =
        (C18516 - ((C5507 * C12427) * cnst4)) - (C18512 * cnst4);
    const double C1325 = (cnst2931 + C18503) - ((C3928 * p) * cnst4);
    const double C508 = (C3367 - C1325) + (zAB * C3265);
    gz[14] += (1.5 * C508) - (1.5 * C515);
    const double C12374 = C4299 * cnst0;
    const double C1666 =
        ((C12374 - (C12431 * C12359)) + C12381) - (C12368 * cnst4);
    const double C770 =
        (((C12359 - ((C4680 * C12431) * cnst4)) + C12369) - (C12370 * cnst4)) +
        (zAB * C1666);
    const double cnst2951 = cnst2511 * C770;
    const double cnst2954 = (cnst2526 * C763) + (cnst2526 * C676);
    gx[27] += cnst2951 - cnst2954;
    gz[17] += cnst2951 - cnst2954;
    const double C6400 = -((xAB * C17550) + ((C13485 * C19076) * cnst806));
    const double C18529 = C6400 * p;
    const double C5031 =
        (C18503 - ((C6560 * C12431) * cnst4)) - (C18529 * cnst4);
    const double C18504 = C5031 * p;
    const double cnst2966 = ((C5209 * C12427) + C18504) * cnst4;
    const double cnst2969 = (C5031 * be) * cnst4;
    const double C12334 = C3934 * cnst0;
    const double C14065 =
        ((C17582 - ((C14014 * C12320) * cnst2)) - C17650) - (C17435 * C17584);
    const double cnst2982 = (C14065 * C12772) * cnst19;
    const double cnst2990 = ((cnst1219 - ((C13606 * C12320) * cnst2)) -
                             ((C14061 * C17433) * cnst845)) -
                            (C17435 * cnst2982);
    const double C13717 = cnst2990 + C17690;
    const double cnst2992 = (C13717 * C12772) * cnst19;
    const double cnst2996 =
        ((-(((C12777 * C12328) * cnst2) + (C17441 * cnst2992))) * C17519) *
        cnst19;
    const double C5495 = -(((C4030 * C12324) * cnst2) + cnst2996);
    const double C17648 = (C14138 * C17433) * cnst845;
    const double C13853 = ((C17578 - ((C13793 * C12320) * cnst2)) - C17648) -
                          ((C14142 * C17517) * cnst19);
    const double cnst3017 = ((cnst1280 - ((C13145 * C12320) * cnst2)) -
                             ((C13849 * C17433) * cnst845)) -
                            ((C13853 * C17517) * cnst19);
    const double C5571 = -(((C5407 * C12324) * cnst2) +
                           (((cnst3017 + C17687) * C17519) * cnst19));
    const double C12400 = C5571 * p;
    const double C12336 =
        ((C12334 - ((C5495 * C12431) * cnst4)) - (C12400 * cnst4)) * p;
    const double C12435 = C12336 * cnst4;
    const double cnst3023 =
        cnst2966 +
        (((cnst2969 - ((C4912 * C12427) * cnst4)) + (C4489 * cnst0)) - C12435);
    gx[18] += 3 * (cnst3023 + (xAB * C1686));
    const double cnst3027 = ((C5121 * C12428) + C18504) * cnst4;
    gx[46] += 3 * ((cnst3027 - (((C3822 * C12428) + C12336) * cnst4)) +
                   (xAB * C1540));
    const double C18507 = C5641 * cnst0;
    const double C5016 =
        (C18507 - ((C6560 * C12428) * cnst4)) - (C18523 * cnst4);
    const double C18508 = C5016 * p;
    const double cnst3039 = ((C5194 * C12427) + C18508) * cnst4;
    const double C1673 = -cnst3039;
    const double cnst3042 = (C5016 * be) * cnst4;
    const double C12341 = C4030 * cnst0;
    const double cnst3050 = (C12838 - C17572) * cnst51;
    const double C17649 = (C14154 * C17433) * cnst845;
    const double C13869 = ((C17580 - ((C13763 * C12320) * cnst2)) - C17649) -
                          ((C14126 * C17517) * cnst19);
    const double cnst3065 = ((cnst1943 - ((C13100 * C12320) * cnst2)) -
                             ((C13865 * C17433) * cnst845)) -
                            ((C13869 * C17517) * cnst19);
    const double C5614 = -(((C5348 * C12328) * cnst2) +
                           (((cnst3065 + cnst3050) * C17520) * cnst19));
    const double C12404 = C5614 * p;
    const double C12461 = C12404 * cnst4;
    const double C12437 =
        (((C12341 - ((C5495 * C12428) * cnst4)) - C12461) * p) * cnst4;
    const double cnst3071 =
        (((cnst3042 - ((C4990 * C12427) * cnst4)) + (C4426 * cnst0)) - C12437) -
        C1673;
    gx[15] += 3 * (cnst3071 + (xAB * C1676));
    const double C12356 = C4410 * cnst0;
    const double C13325 = (3 * cnst3050) - (((C13233 * C12324) * cnst2) +
                                            ((C13823 * C17519) * cnst19));
    const double C5862 =
        (3 * cnst2733) - (((C4317 * C12324) * cnst2) + (C17439 * C17542));
    const double C12418 =
        (-(((C5862 * C12328) * cnst2) + ((C13325 * C17520) * cnst19))) * p;
    const double cnst3099 =
        ((((3 * C12356) - ((C5965 * C12428) * cnst4)) - (C12418 * cnst4)) * p) *
        cnst4;
    const double C721 =
        (((cnst1045 - ((C4427 * C12428) * cnst4)) + C12356) - cnst3099) +
        (yAB * C1656);
    const double cnst3100 = 1.5 * C721;
    const double C5150 = -(((C6575 * C12427) + C18535) * cnst4);
    const double C4973 = (cnst2228 - (C12427 * C12419)) - (C12403 * cnst4);
    const double C12396 = C5495 * p;
    const double C4972 =
        ((cnst2098 - (C12427 * C12421)) + C12381) - (C12396 * cnst4);
    const double C1646 =
        ((((C5150 * be) * cnst4) - ((C4973 * C12427) * cnst4)) + C12381) -
        ((C4972 * p) * cnst4);
    const double cnst3125 = cnst949 * cnst4;
    const double cnst3130 =
        (((-(((C6052 * C12427) + C18523) * cnst4)) * be) * cnst4) -
        ((((cnst3125 - (C12427 * cnst134)) - C12468) * C12427) * cnst4);
    const double cnst3137 =
        ((((cnst2313 - ((C5877 * C12427) * cnst4)) + C12356) - C12461) * p) *
        cnst4;
    const double C714 = ((cnst3130 + C12356) - cnst3137) + (yAB * C1646);
    const double cnst3138 = 1.5 * C714;
    gx[24] += cnst3138 - cnst3100;
    gy[19] += cnst3138 - cnst3100;
    const double C12495 = C7029 * cnst0;
    const double C15495 = ((C17578 - ((C15349 * C12324) * cnst2)) - C17648) -
                          ((C15692 * C17519) * cnst19);
    const double cnst3162 = ((cnst988 - ((C14951 * C12324) * cnst2)) -
                             ((C15490 * C17433) * cnst845)) -
                            ((C15495 * C17519) * cnst19);
    const double C8746 = -(((C8775 * C12320) * cnst2) +
                           (((cnst3162 + C17704) * C17517) * cnst19));
    const double C12609 = (C8746 * p) * cnst4;
    const double C12498 = ((C12495 - ((C8731 * C12431) * cnst4)) - C12609) * p;
    const double C12588 = C12498 * cnst4;
    const double cnst3168 =
        cnst3027 +
        (((cnst2969 - ((C7790 * C12428) * cnst4)) + (C6998 * cnst0)) - C12588);
    gy[51] += 3 * (cnst3168 + (yAB * C2506));
    gy[23] += 3 * ((cnst2966 - (((C7110 * C12427) + C12498) * cnst4)) +
                   (yAB * C2647));
    const double C12489 = C6734 * cnst0;
    const double C562 =
        (((C12489 - ((C6735 * C12431) * cnst4)) + C12491) - C12587) +
        (xAB * C2479);
    const double cnst3179 = cnst2511 * C562;
    const double cnst3182 = (cnst2526 * C555) + (cnst2526 * C548);
    gy[47] += cnst3179 - cnst3182;
    gx[52] += cnst3179 - cnst3182;
    const double C1841 =
        ((3 * C12489) - ((C6718 * C12427) * cnst4)) -
        (((-(((C8123 * C12431) + C12543) * cnst4)) * p) * cnst4);
    const double C72 = C1841 + (xAB * C1842);
    const double cnst3193 = 1.5 * C72;
    const double C7109 = -(((C7045 * C12431) + C12562) * cnst4);
    const double C7093 = -(((C7029 * C12431) + C12560) * cnst4);
    const double C12502 = C7093 * p;
    const double C2010 = -(((C7109 * C12427) + C12502) * cnst4);
    const double C12501 = C7109 * cnst0;
    const double C12585 =
        ((-(((C8211 * C12431) + C12554) * cnst4)) * p) * cnst4;
    const double C2009 = (C12501 - ((C7093 * C12427) * cnst4)) - C12585;
    const double C198 = C2009 + (xAB * C2010);
    const double cnst3210 = 1.5 * C198;
    gy[63] += cnst3193 - cnst3210;
    gx[68] += cnst3193 - cnst3210;
    gy[8] += 3 * ((C2009 - C1365) + (yAB * C2341));
    const double cnst3215 = (cnst2526 * C235) + (cnst2526 * C109);
    const double C10286 = -(((C10255 * C12428) + C12717) * cnst4);
    const double C10270 = -(((C10239 * C12428) + C12718) * cnst4);
    const double C3128 = -(((C10286 * C12427) + (C10270 * p)) * cnst4);
    const double C12656 = C10255 * cnst0;
    const double cnst3227 = C10422 * cnst4;
    const double C12751 = (C11617 * p) * cnst4;
    const double C10287 = (C12656 - (C12428 * cnst3227)) - C12751;
    const double C12655 = C10239 * cnst0;
    const double C12657 = ((C12655 - ((C11904 * C12428) * cnst4)) - C12749) * p;
    const double C3184 = -(((C10287 * C12427) + C12657) * cnst4);
    const double cnst3236 = cnst2511 * (C3184 + (yAB * C3128));
    gz[35] += cnst3236 - cnst3215;
    gy[40] += cnst3236 - cnst3215;
    gz[25] += 3 * ((C3184 - C1673) + (zAB * C3598));
    const double C12659 = C10286 * cnst0;
    const double C3127 =
        (C12659 - ((C10270 * C12427) * cnst4)) -
        (((-(((C11112 * C12428) + C12695) * cnst4)) * p) * cnst4);
    gz[55] += 3 * ((C3127 - C1517) + (zAB * C3448));
    const double cnst3250 = cnst2511 * (C3127 + (xAB * C3128));
    const double cnst3253 = (cnst2526 * C193) + (cnst2526 * C67);
    gz[30] += cnst3250 - cnst3253;
    gx[40] += cnst3250 - cnst3253;
    const double C2940 =
        (((C9918 * cnst4) - ((C9919 * C12428) * cnst4)) + C12641) -
        ((C9920 * p) * cnst4);
    const double C11704 = (4 * C17710) - (((C11558 * C12324) * cnst2) +
                                          ((C16436 * C17519) * cnst19));
    const double cnst3279 = (((4 * C12649) - ((C11558 * C12428) * cnst4)) -
                             ((C11704 * p) * cnst4)) *
                            p;
    const double C2998 =
        (((3 * cnst686) - ((C9920 * C12428) * cnst4)) + C12649) -
        (cnst3279 * cnst4);
    const double C221 = C2998 + (yAB * C2940);
    const double cnst3281 = 0.75 * C221;
    const double C2930 =
        (C12641 - ((C9869 * C12427) * cnst4)) - ((C9870 * p) * cnst4);
    const double cnst3293 =
        C12649 - (((-(((C10054 * C12427) + C12704) * cnst4)) * C12427) * cnst4);
    const double C2989 =
        cnst3293 -
        ((((C12649 - ((C11501 * C12427) * cnst4)) - C12744) * p) * cnst4);
    const double C214 = C2989 + (yAB * C2930);
    const double C2772 = (C12622 - ((C9544 * C12428) * cnst4)) - C12723;
    const double C95 = C2830 + (yAB * C2772);
    const double C9494 =
        (cnst1331 - ((C9513 * C12427) * cnst4)) - (C17437 * C12621);
    const double cnst3315 =
        (((C12677 - (C12427 * cnst1331)) - (C17437 * C12622)) * cnst4) -
        ((C9494 * C12427) * cnst4);
    const double C9495 =
        ((3 * C12622) - ((C9496 * C12427) * cnst4)) - ((C10965 * p) * cnst4);
    const double C2762 = (cnst3315 + C12622) - ((C9495 * p) * cnst4);
    const double C88 = C2821 + (yAB * C2762);
    const double cnst3328 = ((0.75 * C88) - (0.75 * C95)) - (0.75 * C214);
    gz[69] += cnst3328 + cnst3281;
    gy[74] += cnst3281 + cnst3328;
    const double C179 = C2939 + (xAB * C2940);
    const double cnst3330 = 0.75 * C179;
    const double C172 = C2929 + (xAB * C2930);
    const double C53 =
        ((C12621 - ((C9528 * C12428) * cnst4)) - C12722) + (xAB * C2772);
    const double C10980 = (4 * C17708) - (((C10965 * C12320) * cnst2) +
                                          ((C16164 * C17517) * cnst19));
    const double cnst3357 = (((4 * C12621) - ((C10965 * C12427) * cnst4)) -
                             ((C10980 * p) * cnst4)) *
                            p;
    const double C2761 =
        ((((3 * C9494) * cnst0) - ((C9495 * C12427) * cnst4)) + C12621) -
        (cnst3357 * cnst4);
    const double C46 = C2761 + (xAB * C2762);
    const double cnst3361 = ((0.75 * C46) - (0.75 * C53)) - (0.75 * C172);
    gz[64] += cnst3361 + cnst3330;
    gx[74] += cnst3330 + cnst3361;
    const double C4236 =
        (cnst1893 - ((C5772 * C12428) * cnst4)) - ((C5977 * p) * cnst4);
    const double cnst3370 = ((C4236 * C12427) + C18498) * cnst4;
    const double C1010 = -cnst3370;
    const double C277 = (C3070 - C1010) + (zAB * C2960);
    const double C3850 = -(((C5254 * C12428) + C18513) * cnst4);
    const double C3834 = -(((C5238 * C12428) + C18512) * cnst4);
    const double C836 =
        ((C17766 * cnst4) - ((C3850 * C12427) * cnst4)) - ((C3834 * p) * cnst4);
    const double C151 = (C2902 - C836) + (zAB * C2792);
    gz[70] += (1.5 * C151) - (1.5 * C277);
    const double C12351 = C4208 * cnst0;
    const double C728 =
        (((C12351 - ((C4209 * C12431) * cnst4)) + C12356) - C12446) +
        (yAB * C1666);
    const double cnst3393 = cnst2511 * C728;
    const double cnst3396 = (cnst2526 * C721) + (cnst2526 * C714);
    gx[22] += cnst3393 - cnst3396;
    gy[17] += cnst3393 - cnst3396;
    const double C1090 =
        ((3 * C12351) - ((C4300 * C12428) * cnst4)) -
        (((-(((C5862 * C12431) + C12418) * cnst4)) * p) * cnst4);
    const double C245 = C1090 + (yAB * C1036);
    const double cnst3407 = 1.5 * C245;
    const double C12389 = C4030 * p;
    const double C3821 = -(((C3758 * C12431) + C12389) * cnst4);
    const double C3916 = -(((C3934 * C12431) + C12396) * cnst4);
    const double C12333 = C3916 * p;
    const double C862 = -(((C3821 * C12428) + C12333) * cnst4);
    const double C12339 = C3821 * cnst0;
    const double C12436 =
        ((-(((C5348 * C12431) + C12404) * cnst4)) * p) * cnst4;
    const double C916 = (C12339 - ((C3916 * C12428) * cnst4)) - C12436;
    const double C119 = C916 + (yAB * C862);
    const double cnst3424 = 1.5 * C119;
    gx[66] += cnst3424 - cnst3407;
    gy[61] += cnst3424 - cnst3407;
    gx[1] += 3 * ((C916 - C1375) + (xAB * C1378));
    const double cnst3429 = (C4091 * be) * cnst4;
    const double C3740 = (((C17514 - ((C3758 * C12320) * cnst2)) - C17613) -
                          (C17435 * cnst2664)) +
                         ((C5258 - cnst2637) * cnst2);
    const double C12322 = C3740 * cnst0;
    const double C13016 = (((C17561 - ((C12777 * C12320) * cnst2)) - C17638) -
                           (C17435 * cnst2992)) +
                          ((C12778 - cnst2654) * cnst2);
    const double C17535 = (C13016 * C12772) * cnst19;
    const double C5363 = -(((C3740 * C12328) * cnst2) + (C17441 * C17535));
    const double C17680 = (C3740 - C17535) * cnst51;
    const double C14224 = ((C17585 - ((C14208 * C12320) * cnst2)) - C17652) -
                          ((C14305 * C17517) * cnst19);
    const double cnst3473 = ((cnst1522 - ((C14065 * C12320) * cnst2)) -
                             ((C14220 * C17433) * cnst845)) -
                            ((C14224 * C17517) * cnst19);
    const double cnst3482 = ((cnst1528 - ((C13717 * C12320) * cnst2)) -
                             ((C14077 * C17433) * cnst845)) -
                            (((cnst3473 + C17693) * C17517) * cnst19);
    const double C13733 = cnst3482 + ((C13606 - cnst2982) * cnst2);
    const double C13129 =
        -(((C13016 * C12328) * cnst2) + ((C13733 * C17520) * cnst19));
    const double C12388 =
        (C17680 - (((C5363 * C12328) * cnst2) + ((C13129 * C17520) * cnst19))) *
        p;
    const double C12456 = C12388 * cnst4;
    const double C12432 =
        (((C12322 - ((C5363 * C12431) * cnst4)) - C12456) * p) * cnst4;
    const double C574 =
        ((((cnst3429 - ((C3822 * C12427) * cnst4)) + C12344) - C12432) -
         C1527) +
        (xAB * C1530);
    gx[48] += 3 * C574;
    const double cnst3495 = (C4236 * be) * cnst4;
    const double C12442 = (C4159 * p) * cnst4;
    const double C1014 = (cnst3495 - ((C4176 * C12427) * cnst4)) - C12442;
    const double C4360 =
        ((3 * C18496) - ((C5977 * C12428) * cnst4)) - ((C8858 * p) * cnst4);
    const double cnst3507 = (C4360 * be) * cnst4;
    const double C4177 =
        ((3 * C12346) - ((C4317 * C12428) * cnst4)) - ((C5862 * p) * cnst4);
    const double C5820 = ((C17546 - ((C5862 * C12320) * cnst2)) - C17630) -
                         ((C13325 * C17517) * cnst19);
    const double C12347 =
        (((3 * C12345) - ((C5805 * C12428) * cnst4)) - ((C5820 * p) * cnst4)) *
        p;
    const double C12439 = C12347 * cnst4;
    const double C231 =
        ((cnst3507 - ((C4177 * C12427) * cnst4)) - C12439) + (yAB * C1014);
    const double cnst3529 = 1.5 * C231;
    const double C12392 = C4883 * p;
    const double C3854 = -(((C5258 * C12428) + C12392) * cnst4);
    const double cnst3535 = (C3850 * be) * cnst4;
    const double C12385 = C3934 * p;
    const double C3789 = -(((C3758 * C12428) + C12385) * cnst4);
    const double C5304 = -(((C3740 * C12324) * cnst2) + (C17439 * C17535));
    const double C12383 = C5304 * p;
    const double C3773 = -(((C3740 * C12428) + C12383) * cnst4);
    const double C840 =
        ((cnst3535 - ((C3789 * C12427) * cnst4)) + (C3854 * cnst4)) -
        ((C3773 * p) * cnst4);
    const double cnst3554 = (C3977 * be) * cnst4;
    const double cnst3567 =
        (-(((C13016 * C12324) * cnst2) + ((C13733 * C17519) * cnst19))) *
        C17519;
    const double C12454 =
        ((C17680 - (((C5304 * C12324) * cnst2) + (cnst3567 * cnst19))) * p) *
        cnst4;
    const double C12429 =
        (((C12322 - ((C5304 * C12428) * cnst4)) - C12454) * p) * cnst4;
    const double C898 =
        ((cnst3554 - ((C3790 * C12427) * cnst4)) + C12337) - C12429;
    const double C105 = C898 + (yAB * C840);
    const double cnst3572 = 1.5 * C105;
    gx[65] += cnst3572 - cnst3529;
    gy[60] += cnst3572 - cnst3529;
    gx[0] += 3 * ((C898 - C1355) + (xAB * C1358));
    const double C1338 =
        (((C3854 * cnst0) - (C12428 * C12337)) + C12372) - C12442;
    const double C991 =
        ((C12337 - ((C4159 * C12428) * cnst4)) + C12345) - C12439;
    const double C469 = C991 + (yAB * C1338);
    const double cnst3584 = 1.5 * C469;
    const double cnst3595 =
        (((cnst1354 - (C12427 * C12397)) + C12398) - (C12385 * cnst4)) * cnst4;
    const double cnst3598 =
        (((C4878 * be) * cnst4) - (C12427 * cnst3595)) +
        (((cnst1459 - (C12427 * cnst2713)) - (C12392 * cnst4)) * cnst0);
    const double C3932 =
        ((cnst1469 - (C12427 * cnst2730)) + C12397) - (C12383 * cnst4);
    const double C1328 = (cnst3598 + C12372) - ((C3932 * p) * cnst4);
    const double C4126 = (cnst1811 - ((C4144 * C12427) * cnst4)) - C12460;
    const double C4121 = (C18496 - ((C5757 * C12427) * cnst4)) - C18547;
    const double C4125 = ((cnst1384 - (C12427 * cnst2722)) + C12346) - C12455;
    const double cnst3622 =
        (((C4121 * be) * cnst4) - ((C4125 * C12427) * cnst4)) + (C4126 * cnst0);
    const double cnst3629 =
        ((((cnst2441 - ((C5348 * C12427) * cnst4)) + cnst2722) - C12454) * p) *
        cnst4;
    const double C980 = (cnst3622 + C12345) - cnst3629;
    const double C462 = C980 + (yAB * C1328);
    const double cnst3630 = 1.5 * C462;
    gx[9] += cnst3630 - cnst3584;
    gy[4] += cnst3630 - cnst3584;
    const double cnst3632 = cnst2511 * (C2177 + (xAB * C2178));
    const double cnst3635 = (cnst2526 * C198) + (cnst2526 * C72);
    gy[33] += cnst3632 - cnst3635;
    gx[38] += cnst3632 - cnst3635;
    const double C7212 =
        (((C17521 - ((C7045 * C12324) * cnst2)) - C17615) - (C17439 * C17589)) +
        ((C8373 - cnst1093) * cnst2);
    const double C14801 = (((C17565 - ((C14415 * C12324) * cnst2)) - C17640) -
                           (C17439 * C17599)) +
                          ((C14430 - cnst2108) * cnst2);
    const double C17593 = (C14801 * C12772) * cnst19;
    const double C8819 = -(((C7212 * C12328) * cnst2) + (C17441 * C17593));
    const double C12566 = C8819 * p;
    const double C7319 =
        ((cnst3125 - (C12428 * cnst2792)) + C12569) - (C12566 * cnst4);
    const double cnst3677 = ((C17580 - ((C15320 * C12324) * cnst2)) - C17649) -
                            ((C15677 * C17519) * cnst19);
    const double C15392 = cnst3677 + ((C15203 - cnst2125) * cnst2);
    const double C14966 =
        -(((C14801 * C12328) * cnst2) + ((C15392 * C17520) * cnst19));
    const double C12564 =
        (-(((C8819 * C12320) * cnst2) + ((C14966 * C17517) * cnst19))) * p;
    const double C12508 = (((cnst2313 - ((C8731 * C12428) * cnst4)) + C12571) -
                           (C12564 * cnst4)) *
                          p;
    const double C737 = (cnst3039 - (((C7319 * C12427) + C12508) * cnst4)) +
                        (yAB * (-(((C7320 * C12427) + C12528) * cnst4)));
    gy[20] += 3 * C737;
    const double C12504 = C7212 * cnst0;
    const double C17701 = (C7212 - C17593) * cnst51;
    const double C12567 =
        (C17701 - (((C8819 * C12328) * cnst2) + ((C14966 * C17520) * cnst19))) *
        p;
    const double C12611 = C12567 * cnst4;
    const double C12590 =
        (((C12504 - ((C8819 * C12431) * cnst4)) - C12611) * p) * cnst4;
    const double C751 =
        ((((cnst919 - ((C7110 * C12428) * cnst4)) + C12509) - C12590) - C1693) +
        (yAB * C2656);
    gy[21] += 3 * C751;
    const double cnst3706 = C8373 * cnst4;
    const double C7077 =
        ((cnst1459 - (C12428 * cnst3706)) + C12532) - (C17437 * C12496);
    const double C12548 = C7761 * cnst4;
    const double C12552 = C7029 * p;
    const double C12487 =
        (((cnst1354 - (C12428 * C12548)) + C12551) - (C12552 * cnst4)) * cnst4;
    const double cnst3718 = C6842 * cnst4;
    const double C12599 = (C8211 * p) * cnst4;
    const double C6703 = ((cnst1469 - (C12428 * cnst3718)) + C12477) - C12599;
    const double C12578 = (C6703 * p) * cnst4;
    const double C7076 = ((cnst1811 - ((C7045 * C12428) * cnst4)) + cnst3706) -
                         (C17437 * C12504);
    const double cnst3728 = C7076 * cnst0;
    const double cnst3729 = C7029 * cnst4;
    const double C8659 = -(((C7212 * C12320) * cnst2) + (C17435 * C17593));
    const double C12559 = C8659 * p;
    const double C7060 =
        ((cnst1384 - (C12428 * cnst3729)) + C12548) - (C12559 * cnst4);
    const double cnst3750 =
        (-(((C14801 * C12320) * cnst2) + ((C15392 * C17517) * cnst19))) *
        C17517;
    const double C12603 =
        ((C17701 - (((C8659 * C12320) * cnst2) + (cnst3750 * cnst19))) * p) *
        cnst4;
    const double C12583 =
        ((((cnst2441 - ((C8211 * C12428) * cnst4)) + cnst3718) - C12603) * p) *
        cnst4;
    const double C485 =
        (((cnst3728 - ((C7060 * C12427) * cnst4)) - C12583) - C1355) +
        (yAB * (((C7077 * cnst0) - (C12427 * C12487)) - C12578));
    gy[5] += 3 * C485;
    const double cnst3760 = C10239 * cnst4;
    const double C10511 = (((C17523 - ((C10255 * C12328) * cnst2)) - C17616) -
                           (C17441 * C17605)) +
                          ((C11331 - cnst1347) * cnst2);
    const double C16406 = (((C17567 - ((C16020 * C12328) * cnst2)) - C17641) -
                           (C17441 * C17609)) +
                          ((C16035 - cnst1365) * cnst2);
    const double C17607 = (C16406 * C12772) * cnst19;
    const double C11961 = -(((C10511 * C12320) * cnst2) + (C17435 * C17607));
    const double C12719 = C11961 * p;
    const double C10302 =
        ((cnst1318 - (C12431 * cnst3760)) + C12701) - (C12719 * cnst4);
    const double cnst3787 = (C6400 * be) * cnst4;
    const double cnst3800 = ((C17578 - ((C16891 * C12328) * cnst2)) - C17648) -
                            ((C17233 * C17520) * cnst19);
    const double C16993 = cnst3800 + ((C16775 - cnst2288) * cnst2);
    const double C16581 =
        -(((C16406 * C12324) * cnst2) + ((C16993 * C17519) * cnst19));
    const double C12062 = -(((C10511 * C12324) * cnst2) + (C17439 * C17607));
    const double C12720 =
        (-(((C12062 * C12320) * cnst2) + ((C16581 * C17517) * cnst19))) * p;
    const double C12662 = (((cnst3787 - ((C11904 * C12431) * cnst4)) + C12716) -
                           (C12720 * cnst4)) *
                          p;
    const double C669 = (cnst3027 - (((C10302 * C12428) + C12662) * cnst4)) +
                        (zAB * (-(((C9840 * C12428) + C12668) * cnst4)));
    gz[56] += 3 * C669;
    const double cnst3823 = C17464 * cnst4;
    const double C12721 = C12062 * p;
    const double C10407 =
        ((cnst3823 - (C12431 * cnst3227)) + C12714) - (C12721 * cnst4);
    const double C788 = (cnst2966 - (((C10407 * C12427) + C12662) * cnst4)) +
                        (zAB * (-(((C10222 * C12427) + C12668) * cnst4)));
    gz[28] += 3 * C788;
    const double cnst3834 = (cnst2526 * C725) + (cnst2526 * C718);
    const double C12654 = C10222 * cnst4;
    const double C12663 = C10407 * p;
    const double C3589 =
        (((cnst841 - (C12431 * C12654)) + C12669) + C12676) - (C12663 * cnst4);
    const double C9952 = ((cnst3125 - (C12431 * cnst1815)) + C12641) - C12751;
    const double cnst3849 = cnst993 * cnst4;
    const double C17711 = (C10511 - C17607) * cnst51;
    const double C12715 = (C17711 - (((C12062 * C12324) * cnst2) +
                                     ((C16581 * C17519) * cnst19))) *
                          p;
    const double C12756 = C12715 * cnst4;
    const double C12734 =
        ((((cnst3849 - ((C11617 * C12431) * cnst4)) + cnst1815) - C12756) * p) *
        cnst4;
    const double C3061 =
        (((cnst919 - ((C9952 * C12431) * cnst4)) + C12646) + C12651) - C12734;
    const double cnst3859 = cnst2511 * (C3061 + (yAB * C3589));
    gz[22] += cnst3859 - cnst3834;
    gy[27] += cnst3859 - cnst3834;
    const double cnst3862 = (cnst2526 * C249) + (cnst2526 * C123);
    const double cnst3863 = C11331 * cnst4;
    const double C12666 = C10511 * cnst0;
    const double C10318 =
        ((cnst1314 - ((C10255 * C12431) * cnst4)) + cnst3863) -
        (C17437 * C12666);
    const double C3148 = -(((C10318 * C12428) + C12663) * cnst4);
    const double C12660 = C10318 * cnst0;
    const double C3202 = (C12660 - ((C10407 * C12428) * cnst4)) - C12734;
    const double cnst3876 = cnst2511 * (C3202 + (yAB * C3148));
    gz[36] += cnst3876 - cnst3862;
    gy[41] += cnst3876 - cnst3862;
    const double C10319 =
        ((cnst1297 - (C12431 * cnst3863)) + C12677) - (C17437 * C12656);
    const double C12675 = C10319 * cnst0;
    const double C12732 = (C9952 * p) * cnst4;
    gz[26] +=
        3 * ((C3202 - C1693) + (zAB * ((C12675 - (C12428 * C12654)) - C12732)));
    const double cnst3887 = (cnst2526 * C557) + (cnst2526 * C550);
    const double C12639 = C9840 * cnst4;
    const double C12661 = C10302 * p;
    const double C3439 =
        (((cnst1077 - (C12431 * C12639)) + C12670) + C12672) - (C12661 * cnst4);
    const double C12740 = (C11112 * p) * cnst4;
    const double C9577 = ((cnst1308 - (C12431 * cnst1976)) + C12622) - C12740;
    const double cnst3911 =
        (-(((C16406 * C12320) * cnst2) + ((C16993 * C17517) * cnst19))) *
        C17517;
    const double C12747 =
        ((C17711 - (((C11961 * C12320) * cnst2) + (cnst3911 * cnst19))) * p) *
        cnst4;
    const double C12730 =
        ((((cnst1324 - ((C11112 * C12431) * cnst4)) + cnst1976) - C12747) * p) *
        cnst4;
    const double C2893 =
        (((cnst3429 - ((C9577 * C12431) * cnst4)) + C12634) + C12636) - C12730;
    const double cnst3916 = cnst2511 * (C2893 + (xAB * C3439));
    gz[47] += cnst3916 - cnst3887;
    gx[57] += cnst3916 - cnst3887;
    const double cnst3919 = (cnst2526 * C200) + (cnst2526 * C74);
    const double C3138 = -(((C10318 * C12427) + C12661) * cnst4);
    const double C3137 = (C12660 - ((C10302 * C12427) * cnst4)) - C12730;
    const double cnst3927 = cnst2511 * (C3137 + (xAB * C3138));
    gz[33] += cnst3927 - cnst3919;
    gx[43] += cnst3927 - cnst3919;
    const double C12725 = (C9577 * p) * cnst4;
    gz[58] +=
        3 * ((C3137 - C1527) + (zAB * ((C12675 - (C12427 * C12639)) - C12725)));
    const double C18515 = C5626 * p;
    const double C3882 = -(((C5254 * C12431) + C18515) * cnst4);
    const double cnst3938 = ((C3882 * C12428) + C18495) * cnst4;
    const double C165 =
        (cnst3938 - (((C9577 * C12428) + C12631) * cnst4)) + (zAB * C2812);
    const double C4266 = -(((C5772 * C12431) + C18524) * cnst4);
    const double C4375 = -(((C5977 * C12431) + C18525) * cnst4);
    const double C1032 =
        ((C17833 * cnst4) - ((C4266 * C12428) * cnst4)) - ((C4375 * p) * cnst4);
    const double cnst3960 = C17463 * cnst4;
    const double cnst3971 = ((C17548 - ((C11661 * C12328) * cnst2)) - C17631) -
                            ((C16510 * C17520) * cnst19);
    const double C12754 = ((cnst3971 + C17710) * p) * cnst4;
    const double C12733 =
        ((((cnst3960 - ((C11661 * C12431) * cnst4)) + C12649) - C12754) * p) *
        cnst4;
    const double C291 =
        (((C12654 - ((C9952 * C12428) * cnst4)) - C12733) - C1032) +
        (zAB * C2980);
    gz[71] += (1.5 * C165) - (1.5 * C291);
    const double C18511 = C6575 * cnst0;
    const double C4968 =
        (C18511 - ((C6560 * C12427) * cnst4)) - (C18518 * cnst4);
    const double C1643 =
        (C18511 - ((C5150 * C12427) * cnst4)) - ((C4968 * p) * cnst4);
    const double C12664 = C10422 * cnst0;
    const double cnst3989 =
        C12664 - (((-(((C10422 * C12427) + C12718) * cnst4)) * C12427) * cnst4);
    const double C3157 =
        cnst3989 -
        ((((C12664 - ((C11904 * C12427) * cnst4)) - C12745) * p) * cnst4);
    const double C760 = (C3157 - C1643) + (zAB * C3571);
    const double C1653 = ((C18509 - ((C5194 * C12428) * cnst4)) + C18511) -
                         ((C4455 * p) * cnst4);
    const double C3166 =
        ((C12659 - ((C10287 * C12428) * cnst4)) + C12664) -
        ((((cnst3227 - ((C11617 * C12428) * cnst4)) - C12754) * p) * cnst4);
    const double C767 = (C3166 - C1653) + (zAB * C3580);
    gz[29] += (1.5 * C760) - (1.5 * C767);
    const double cnst4018 = ((C4266 * C12427) + C18499) * cnst4;
    const double C284 =
        (cnst4018 - (((C9952 * C12427) + C12643) * cnst4)) + (zAB * C2970);
    const double C18514 = C5657 * p;
    const double C3866 = -(((C5238 * C12431) + C18514) * cnst4);
    const double C847 =
        ((C17775 * cnst4) - ((C3882 * C12427) * cnst4)) - ((C3866 * p) * cnst4);
    const double cnst4047 = ((C17591 - ((C11068 * C12328) * cnst2)) - C17657) -
                            ((C16244 * C17520) * cnst19);
    const double C12738 = ((cnst4047 + C17708) * p) * cnst4;
    const double C12724 =
        ((((cnst1613 - ((C11068 * C12431) * cnst4)) + C12621) - C12738) * p) *
        cnst4;
    const double C158 =
        (((C12639 - ((C9577 * C12427) * cnst4)) - C12724) - C847) +
        (zAB * C2802);
    gz[73] += (1.5 * C158) - (1.5 * C284);
    const double C1497 =
        (C18507 - ((C5105 * C12428) * cnst4)) - (C18508 * cnst4);
    const double C3107 =
        (C12655 - ((C10270 * C12428) * cnst4)) - (C12657 * cnst4);
    const double C641 = (C3107 - C1497) + (zAB * C3430);
    const double C5060 = (C18536 - (C12427 * C18519)) - (C18515 * cnst4);
    const double cnst4071 = ((-(((C6619 * C12427) + C18539) * cnst4)) * cnst0) -
                            ((C5060 * C12427) * cnst4);
    const double C4024 =
        (C18519 - ((C5626 * C12427) * cnst4)) - (C18514 * cnst4);
    const double C1487 = (cnst4071 + C18507) - ((C4024 * p) * cnst4);
    const double C10237 = -(((C10255 * C12427) + C12703) * cnst4);
    const double C10238 = (C12656 - (C12427 * cnst3760)) - C12740;
    const double C3097 =
        (((C10237 * cnst0) - ((C10238 * C12427) * cnst4)) + C12655) -
        ((((cnst3760 - ((C11112 * C12427) * cnst4)) - C12738) * p) * cnst4);
    const double C634 = (C3097 - C1487) + (zAB * C3421);
    gz[59] += (1.5 * C634) - (1.5 * C641);
    const double cnst4097 = cnst2511 * (C1264 + (yAB * C1210));
    const double cnst4100 = (cnst2526 * C245) + (cnst2526 * C119);
    gx[36] += cnst4097 - cnst4100;
    gy[31] += cnst4097 - cnst4100;
    const double C12395 =
        (-(((C5363 * C12324) * cnst2) + ((C13129 * C17519) * cnst19))) * p;
    const double C12332 = (-(((C5304 * C12431) + C12395) * cnst4)) * p;
    const double cnst4119 =
        (((cnst2545 - ((C3916 * C12427) * cnst4)) + C12338) -
         (C12332 * cnst4)) -
        C1365;
    const double C448 =
        cnst4119 +
        (xAB * (((cnst2513 - (C12427 * C12338)) + C12374) - (C12333 * cnst4)));
    gx[3] += 3 * C448;
    const double C4078 = -(((C5065 * C12428) + C12403) * cnst4);
    const double cnst4123 = C4078 * cnst4;
    const double C4046 = -(((C4030 * C12428) + C12396) * cnst4);
    const double cnst4132 = xAB * (((cnst2093 - (C12427 * cnst4123)) + C12379) -
                                   ((C4046 * p) * cnst4));
    const double C952 =
        ((cnst2162 - ((C4046 * C12427) * cnst4)) + cnst4123) -
        (((-(((C5363 * C12428) + C12395) * cnst4)) * p) * cnst4);
    gx[45] += 3 * ((C952 - C1517) + cnst4132);
    const double C12376 = C4974 * cnst0;
    const double cnst4149 =
        ((((C4078 * cnst0) - ((C4990 * C12428) * cnst4)) + C12376) - C12447) -
        C1653;
    const double C679 = cnst4149 + (xAB * C1656);
    const double cnst4158 =
        (((C4968 * be) * cnst4) - ((C4972 * C12427) * cnst4)) + (C4973 * cnst0);
    const double cnst4165 =
        (((cnst2168 - ((C5495 * C12427) * cnst4)) + C12421) -
         (C12395 * cnst4)) *
        p;
    const double C672 =
        (((cnst4158 + C12376) - (cnst4165 * cnst4)) - C1643) + (xAB * C1646);
    gx[19] += (1.5 * C672) - (1.5 * C679);
    const double C4617 = -(((C6182 * C12428) + C18530) * cnst4);
    const double cnst4173 = (C4617 * be) * cnst4;
    const double C4539 = -(((C4507 * C12428) + C12423) * cnst4);
    const double C1188 =
        (cnst4173 - ((C4555 * C12427) * cnst4)) - ((C4539 * p) * cnst4);
    const double cnst4183 = cnst2511 * (C1246 + (yAB * C1188));
    const double cnst4186 = (cnst2526 * C231) + (cnst2526 * C105);
    gx[35] += cnst4183 - cnst4186;
    gy[30] += cnst4183 - cnst4186;
    const double C1348 = (C12372 - (C12431 * C12338)) - C12452;
    const double C1002 = (C12345 - ((C4192 * C12431) * cnst4)) - C12440;
    const double cnst4193 = cnst2511 * (C1002 + (yAB * C1348));
    const double cnst4196 = (cnst2526 * C469) + (cnst2526 * C462);
    gx[7] += cnst4193 - cnst4196;
    gy[2] += cnst4193 - cnst4196;
    const double C12503 = (-(((C8659 * C12431) + C12564) * cnst4)) * p;
    const double cnst4210 =
        (((cnst2520 - ((C7093 * C12428) * cnst4)) + C12488) -
         (C12503 * cnst4)) -
        C1375;
    const double C499 =
        cnst4210 +
        (yAB * (((cnst2513 - (C12428 * C12488)) + C12525) - (C12502 * cnst4)));
    gy[6] += 3 * C499;
    const double C12526 = C7849 * cnst0;
    const double C7847 = -(((C8023 * C12427) + C12553) * cnst4);
    const double C12531 = C8023 * cnst0;
    const double C7848 = (C12531 - (C12427 * C12571)) - C12605;
    const double C2407 =
        (((C7847 * cnst0) - ((C7848 * C12427) * cnst4)) + C12526) -
        ((((C12571 - ((C8358 * C12427) * cnst4)) - C12608) * p) * cnst4);
    const double C590 = (C2407 - C1487) + (yAB * C2461);
    const double C2416 =
        (((cnst3042 - ((C7865 * C12428) * cnst4)) + (C6982 * cnst0)) + C12526) -
        (C12508 * cnst4);
    const double C597 = (C2416 - C1497) + (yAB * C2470);
    gy[54] += (1.5 * C590) - (1.5 * C597);
    const double C1345 =
        (C18503 - ((C4939 * C12431) * cnst4)) - (C18504 * cnst4);
    const double C3385 =
        (((cnst2969 - ((C10632 * C12431) * cnst4)) + (C9745 * cnst0)) +
         C12671) -
        (C12662 * cnst4);
    gz[12] += (cnst2511 * ((C3385 - C1345) + (zAB * C3283))) -
              ((cnst2526 * C515) + (cnst2526 * C508));
    const double C3108 =
        (C12656 - ((C10286 * C12428) * cnst4)) - ((C10287 * p) * cnst4);
    const double C347 = C3166 + (yAB * C3108);
    const double cnst4262 = cnst2526 * C347;
    const double C3098 =
        (C12656 - ((C10237 * C12427) * cnst4)) - ((C10238 * p) * cnst4);
    const double C340 = C3157 + (yAB * C3098);
    const double cnst4270 = 0.25 * cnst2511;
    const double cnst4271 = cnst4270 * C221;
    const double cnst4272 = cnst4270 * C214;
    const double cnst4273 = cnst4270 * C95;
    const double cnst4274 = cnst4270 * C88;
    const double cnst4278 =
        (((cnst4273 - cnst4274) - cnst4272) + cnst4271) + (cnst2526 * C340);
    gz[39] += cnst4278 - cnst4262;
    gy[44] += cnst4278 - cnst4262;
    const double cnst4280 = (C4266 * be) * cnst4;
    const double C2950 =
        ((cnst4280 - ((C9951 * C12431) * cnst4)) + C12641) - C12732;
    const double cnst4287 = (C4375 * be) * cnst4;
    const double C228 =
        (((cnst4287 - ((C10039 * C12431) * cnst4)) + C12649) - C12733) +
        (yAB * C2950);
    const double cnst4292 = cnst2526 * C228;
    const double cnst4294 = (C3882 * be) * cnst4;
    const double C2782 =
        ((cnst4294 - ((C9576 * C12431) * cnst4)) + C12622) - C12725;
    const double C102 = C2839 + (yAB * C2782);
    const double cnst4304 =
        (((cnst2526 * C102) - (cnst4273 + cnst4274)) + cnst4272) + cnst4271;
    gz[67] += cnst4304 - cnst4292;
    gy[72] += cnst4304 - cnst4292;
    const double C988 =
        (((C17800 * cnst4) - ((C4236 * C12428) * cnst4)) + C18496) -
        ((C4360 * p) * cnst4);
    const double C263 = (C3052 - C988) + (zAB * C2940);
    const double C4140 = -(((C5772 * C12427) + C18521) * cnst4);
    const double C977 =
        (C18496 - ((C4140 * C12427) * cnst4)) - ((C4121 * p) * cnst4);
    const double C256 = (C3043 - C977) + (zAB * C2930);
    const double C814 = (C18488 - ((C3850 * C12428) * cnst4)) - C18543;
    const double C137 = (C2884 - C814) + (zAB * C2772);
    const double cnst4333 = C5285 * cnst4;
    const double C3753 =
        (cnst4333 - ((C5254 * C12427) * cnst4)) - ((C5238 * p) * cnst4);
    const double cnst4345 =
        (((C18537 - (C12427 * cnst4333)) - (C17437 * C18488)) * cnst4) -
        ((C3753 * C12427) * cnst4);
    const double C3733 =
        ((3 * C18488) - ((C5238 * C12427) * cnst4)) - ((C5270 * p) * cnst4);
    const double C803 = (cnst4345 + C18488) - ((C3733 * p) * cnst4);
    const double C130 = (C2875 - C803) + (zAB * C2762);
    gz[74] += (((0.75 * C130) - (0.75 * C137)) - (0.75 * C256)) + (0.75 * C263);
    const double C305 = C3107 + (xAB * C3108);
    const double cnst4360 = cnst2526 * C305;
    const double C298 = C3097 + (xAB * C3098);
    const double cnst4363 = cnst4270 * C179;
    const double cnst4364 = cnst4270 * C172;
    const double cnst4365 = cnst4270 * C53;
    const double cnst4366 = cnst4270 * C46;
    const double cnst4370 =
        (((cnst4365 - cnst4366) - cnst4364) + cnst4363) + (cnst2526 * C298);
    gz[34] += cnst4370 - cnst4360;
    gx[44] += cnst4370 - cnst4360;
    const double C8716 =
        (((C17544 - ((C7212 * C12324) * cnst2)) - C17629) - (C17439 * C17593)) +
        (3 * cnst2205);
    const double C7078 =
        ((cnst1820 - ((C7212 * C12428) * cnst4)) + (3 * C12496)) -
        ((C8716 * p) * cnst4);
    const double C1980 =
        (((cnst3495 - ((C7076 * C12428) * cnst4)) + (C7077 * cnst4)) + C12496) -
        ((C7078 * p) * cnst4);
    const double cnst4411 = ((C17569 - ((C14801 * C12324) * cnst2)) - C17642) -
                            ((C15392 * C17519) * cnst19);
    const double C14892 = cnst4411 + (3 * cnst2173);
    const double cnst4418 =
        ((-(((C8716 * C12320) * cnst2) + ((C14892 * C17517) * cnst19))) * p) *
        cnst4;
    const double C12497 =
        (((cnst1422 - ((C8659 * C12428) * cnst4)) + (3 * C12495)) - cnst4418) *
        p;
    const double C1979 =
        (((cnst2759 - ((C7060 * C12428) * cnst4)) + C12487) + C12495) -
        (C12497 * cnst4);
    const double C177 = C1979 + (xAB * C1980);
    const double cnst4420 = 0.75 * C177;
    const double C7027 = -(((C7045 * C12427) + C12552) * cnst4);
    const double C7028 = (C12496 - (C12427 * cnst3729)) - C12599;
    const double C1970 =
        (C12496 - ((C7027 * C12427) * cnst4)) - ((C7028 * p) * cnst4);
    const double C14654 = ((C17563 - ((C14602 * C12324) * cnst2)) - C17639) -
                          ((C15291 * C17519) * cnst19);
    const double cnst4453 =
        ((-((yAB * C17563) + ((C13729 * C19078) * cnst806))) * C17433) *
        cnst845;
    const double cnst4459 =
        (((cnst1506 * cnst2) - ((C8167 * C12324) * cnst2)) - cnst4453) -
        ((C14654 * C17519) * cnst19);
    const double C12597 = ((cnst4459 + C17699) * p) * cnst4;
    const double C1969 =
        (((C7027 * cnst0) - ((C7028 * C12427) * cnst4)) + C12495) -
        ((((cnst3729 - ((C8211 * C12427) * cnst4)) - C12597) * p) * cnst4);
    const double C170 = C1969 + (xAB * C1970);
    const double cnst4463 = C8108 * cnst4;
    const double C6652 =
        (cnst4463 - ((C6671 * C12427) * cnst4)) - (C17437 * C12476);
    const double cnst4474 =
        (((C12532 - (C12427 * cnst4463)) - (C17437 * C12477)) * cnst4) -
        ((C6652 * C12427) * cnst4);
    const double C6653 =
        ((3 * C12477) - ((C6654 * C12427) * cnst4)) - ((C8123 * p) * cnst4);
    const double C1802 = (cnst4474 + C12477) - ((C6653 * p) * cnst4);
    const double C8138 = (4 * C17699) - (((C8123 * C12320) * cnst2) +
                                         ((C14617 * C17517) * cnst19));
    const double cnst4503 =
        (((4 * C12476) - ((C8123 * C12427) * cnst4)) - ((C8138 * p) * cnst4)) *
        p;
    const double C1801 =
        ((((3 * C6652) * cnst0) - ((C6653 * C12427) * cnst4)) + C12476) -
        (cnst4503 * cnst4);
    const double C44 = C1801 + (xAB * C1802);
    const double C12598 = p * cnst3718;
    const double C6702 = (cnst1972 - ((C6671 * C12428) * cnst4)) - C12598;
    const double C1812 =
        ((cnst3535 - ((C6702 * C12428) * cnst4)) + C12477) - C12578;
    const double cnst4515 = (C3834 * be) * cnst4;
    const double C12596 = (C8167 * p) * cnst4;
    const double C6686 = (cnst1981 - ((C6654 * C12428) * cnst4)) - C12596;
    const double C12577 =
        ((((cnst1507 - ((C8167 * C12428) * cnst4)) + C12476) - C12597) * p) *
        cnst4;
    const double C51 =
        (((cnst4515 - ((C6686 * C12428) * cnst4)) + C12476) - C12577) +
        (xAB * C1812);
    const double cnst4529 = ((0.75 * C44) - (0.75 * C51)) - (0.75 * C170);
    gy[64] += cnst4529 + cnst4420;
    gx[69] += cnst4529 + cnst4420;
    const double C203 = (C1035 - C1032) + (xAB * C1036);
    const double C12387 = C5363 * p;
    const double C3805 = -(((C3740 * C12431) + C12387) * cnst4);
    const double C77 =
        (cnst3938 - (((C3805 * C12428) + C12332) * cnst4)) + (xAB * C862);
    gx[61] += (1.5 * C77) - (1.5 * C203);
    const double C18502 = C4755 * p;
    const double C1663 =
        ((C18505 - ((C5209 * C12431) * cnst4)) + C18511) - (C18502 * cnst4);
    const double cnst4553 =
        ((((C3997 * cnst0) - ((C4912 * C12431) * cnst4)) + C12376) - C12451) -
        C1663;
    gx[17] += (cnst2511 * (cnst4553 + (xAB * C1666))) -
              ((cnst2526 * C679) + (cnst2526 * C672));
    const double C114 = (C1897 - C847) + (yAB * C1842);
    const double C7197 = -(((C7212 * C12431) + C12566) * cnst4);
    const double C240 =
        (cnst4018 - (((C7197 * C12427) + C12503) * cnst4)) + (yAB * C2010);
    gy[68] += (1.5 * C114) - (1.5 * C240);
    const double C18501 = C4632 * p;
    const double C1507 =
        ((C18506 - ((C5121 * C12431) * cnst4)) + C18507) - (C18501 * cnst4);
    const double cnst4581 =
        ((((C6903 * cnst0) - ((C7790 * C12431) * cnst4)) + C12526) - C12592) -
        C1507;
    gy[52] += (cnst2511 * (cnst4581 + (yAB * C2479))) -
              ((cnst2526 * C597) + (cnst2526 * C590));
    const double C4601 = -(((C6167 * C12428) + C18529) * cnst4);
    const double cnst4596 = ((C4617 * C12427) + (C4601 * p)) * cnst4;
    const double C10528 = -(((C10511 * C12428) + C12721) * cnst4);
    const double cnst4606 =
        ((C10528 * C12427) + ((-(((C11961 * C12428) + C12720) * cnst4)) * p)) *
        cnst4;
    gz[40] += (cnst2511 * ((cnst4596 - cnst4606) + (zAB * C3128))) -
              ((cnst2526 * C277) + (cnst2526 * C151));
    const double cnst4610 = C3789 * cnst0;
    const double C427 =
        ((((cnst4610 - ((C3790 * C12428) * cnst4)) + C12334) - C12434) -
         C1335) +
        (xAB * C1338);
    const double cnst4624 =
        ((((C3928 * be) * cnst4) - ((C3932 * C12427) * cnst4)) + cnst3595) +
        C12334;
    const double cnst4639 = ((C17563 - ((C13016 * C12320) * cnst2)) - C17639) -
                            ((C13733 * C17517) * cnst19);
    const double C13048 = cnst4639 + ((3 * (C12777 - cnst2992)) * cnst51);
    const double C5242 =
        (((C17529 - ((C3740 * C12320) * cnst2)) - C17619) - (C17435 * C17535)) +
        ((3 * (C3758 - cnst2664)) * cnst51);
    const double C12391 =
        (-(((C5242 * C12324) * cnst2) + ((C13048 * C17519) * cnst19))) * p;
    const double C3935 =
        ((cnst1507 - ((C5304 * C12427) * cnst4)) + (3 * C12334)) -
        (C12391 * cnst4);
    const double C420 =
        ((cnst4624 - ((C3935 * p) * cnst4)) - C1325) + (xAB * C1328);
    gx[4] += (1.5 * C420) - (1.5 * C427);
    const double C553 =
        (((C12341 - ((C4046 * C12428) * cnst4)) - C12437) - C1497) +
        (xAB * ((C12377 - (C12428 * cnst4123)) - C12453));
    const double cnst4677 =
        (((cnst1301 - (C12427 * C12405)) + C12406) - (C12389 * cnst4)) * cnst4;
    const double cnst4680 =
        (((C5060 * be) * cnst4) - (C12427 * cnst4677)) +
        (((cnst1297 - (C12427 * cnst48)) - (C12394 * cnst4)) * cnst0);
    const double C4028 =
        ((cnst1308 - (C12427 * cnst2667)) + C12405) - (C12387 * cnst4);
    const double cnst4695 =
        ((((C4024 * be) * cnst4) - ((C4028 * C12427) * cnst4)) + cnst4677) +
        C12341;
    const double C12393 =
        (-(((C5242 * C12328) * cnst2) + ((C13048 * C17520) * cnst19))) * p;
    const double C4031 =
        ((cnst1613 - ((C5363 * C12427) * cnst4)) + (3 * C12341)) -
        (C12393 * cnst4);
    const double C546 = ((cnst4695 - ((C4031 * p) * cnst4)) - C1487) +
                        (xAB * ((cnst4680 + C12377) - ((C4028 * p) * cnst4)));
    gx[49] += (1.5 * C546) - (1.5 * C553);
    const double C12542 = C7761 * p;
    const double cnst4717 = ((C12547 - (C12427 * C12548)) - C12598) * cnst4;
    const double cnst4719 = ((-(((C8373 * C12427) + C12542) * cnst4)) * cnst0) -
                            (C12427 * cnst4717);
    const double C6841 = (C12548 - (C12427 * cnst3718)) - C12596;
    const double C464 =
        (C1969 - C1325) + (yAB * ((cnst4719 + C12522) - ((C6841 * p) * cnst4)));
    const double C6765 = (cnst1330 - (C12428 * cnst4463)) - (C12542 * cnst4);
    const double C12500 = C7060 * p;
    const double C2314 =
        (((cnst2719 - (C12428 * C12487)) + (C6765 * cnst0)) + C12522) -
        (C12500 * cnst4);
    const double C471 = (C1979 - C1335) + (yAB * C2314);
    gy[9] += (1.5 * C464) - (1.5 * C471);
    const double cnst4746 =
        yAB * (((C6765 * cnst4) - ((C6702 * C12427) * cnst4)) -
               ((C6686 * p) * cnst4));
    const double C107 =
        (((C12487 - ((C6703 * C12427) * cnst4)) - C12577) - C836) + cnst4746;
    const double C233 = (cnst3370 - (((C7078 * C12427) + C12497) * cnst4)) +
                        (yAB * (-(((C7076 * C12427) + C12500) * cnst4)));
    gy[65] += (1.5 * C107) - (1.5 * C233);
    const double C12506 = C7302 * cnst0;
    const double cnst4772 =
        C12506 - (((-(((C7302 * C12427) + C12560) * cnst4)) * C12427) * cnst4);
    const double C2083 =
        cnst4772 -
        ((((C12506 - ((C8731 * C12427) * cnst4)) - C12606) * p) * cnst4);
    const double C716 =
        (C2083 - C1643) +
        (yAB * ((C12531 - ((C7847 * C12427) * cnst4)) - ((C7848 * p) * cnst4)));
    const double cnst4780 = C7320 * cnst4;
    const double C2620 =
        (((cnst1041 - (C12428 * cnst4780)) + C12529) + C12531) -
        ((C7319 * p) * cnst4);
    const double C12568 =
        (-(((C8716 * C12328) * cnst2) + ((C14892 * C17520) * cnst19))) * p;
    const double C7321 =
        ((cnst3960 - ((C8819 * C12428) * cnst4)) + (3 * C12506)) -
        (C12568 * cnst4);
    const double C2092 =
        (((cnst1584 - ((C7319 * C12428) * cnst4)) + cnst4780) + C12506) -
        ((C7321 * p) * cnst4);
    const double C723 = (C2092 - C1653) + (yAB * C2620);
    gy[24] += (1.5 * C716) - (1.5 * C723);
    const double cnst4830 = ((C17573 - ((C16406 * C12328) * cnst2)) - C17645) -
                            ((C16993 * C17520) * cnst19);
    const double C16624 = cnst4830 + (3 * C17713);
    const double C12018 = (((C17552 - ((C10511 * C12328) * cnst2)) - C17633) -
                           (C17441 * C17607)) +
                          (3 * C17709);
    const double cnst4844 =
        ((-(((C12018 * C12320) * cnst2) + ((C16624 * C17517) * cnst19))) * p) *
        cnst4;
    const double C10303 =
        (((cnst2706 * cnst4) - ((C11961 * C12431) * cnst4)) + (3 * C12655)) -
        cnst4844;
    const double C12658 = C10303 * p;
    const double C3117 =
        (((cnst1148 - ((C10302 * C12431) * cnst4)) + C12639) + C12655) -
        (C12658 * cnst4);
    gz[57] += (cnst2511 * ((C3117 - C1507) + (zAB * C3439))) -
              ((cnst2526 * C641) + (cnst2526 * C634));
    const double C4647 =
        (cnst1769 - ((C6182 * C12431) * cnst4)) - ((C6444 * p) * cnst4);
    const double cnst4859 = ((C4647 * C12427) + C18501) * cnst4;
    const double C10320 =
        (((C17465 * cnst4) - ((C10511 * C12431) * cnst4)) + (3 * C12656)) -
        ((C12018 * p) * cnst4);
    const double cnst4872 =
        cnst2511 *
        ((cnst4859 - (((C10320 * C12427) + C12658) * cnst4)) + (zAB * C3138));
    gz[43] += cnst4872 - ((cnst2526 * C284) + (cnst2526 * C158));
    const double cnst4894 =
        ((-(((C12018 * C12324) * cnst2) + ((C16624 * C17519) * cnst19))) * p) *
        cnst4;
    const double C10454 =
        (((C17467 * cnst4) - ((C12062 * C12431) * cnst4)) + (3 * C12664)) -
        cnst4894;
    const double C12665 = C10454 * p;
    const double C3175 =
        (((cnst1556 - ((C10407 * C12431) * cnst4)) + C12654) + C12664) -
        (C12665 * cnst4);
    gz[27] += (cnst2511 * ((C3175 - C1663) + (zAB * C3589))) -
              ((cnst2526 * C767) + (cnst2526 * C760));
    const double cnst4904 = ((C4647 * C12428) + C18502) * cnst4;
    const double cnst4909 =
        cnst2511 *
        ((cnst4904 - (((C10320 * C12428) + C12665) * cnst4)) + (zAB * C3148));
    gz[41] += cnst4909 - ((cnst2526 * C291) + (cnst2526 * C165));
    const double C186 = C2949 + (xAB * C2950);
    const double cnst4911 = cnst2526 * C186;
    const double cnst4915 = (C3866 * be) * cnst4;
    const double C60 =
        (((cnst4915 - ((C9560 * C12431) * cnst4)) + C12621) - C12724) +
        (xAB * C2782);
    const double cnst4923 =
        (((cnst2526 * C60) - (cnst4365 + cnst4366)) + cnst4364) + cnst4363;
    gz[62] += cnst4923 - cnst4911;
    gx[72] += cnst4923 - cnst4911;
    const double C1206 = -cnst4904;
    gx[31] += (cnst2511 * ((C1209 - C1206) + (xAB * C1210))) -
              ((cnst2526 * C203) + (cnst2526 * C77));
    const double C1195 = -cnst4859;
    gy[38] += (cnst2511 * ((C2233 - C1195) + (yAB * C2178))) -
              ((cnst2526 * C240) + (cnst2526 * C114));
    const double C189 = (C1013 - C1010) + (xAB * C1014);
    const double C839 =
        ((cnst4515 - ((C3773 * C12427) * cnst4)) + (3 * cnst4610)) -
        (((-(((C5242 * C12428) + C12391) * cnst4)) * p) * cnst4);
    const double C63 = (C839 - C836) + (xAB * C840);
    gx[60] += (1.5 * C63) - (1.5 * C189);
    const double C434 =
        (((C12334 - ((C3916 * C12431) * cnst4)) - C12435) - C1345) +
        (xAB * C1348);
    gx[2] += (cnst2511 * C434) - ((cnst2526 * C427) + (cnst2526 * C420));
    const double C196 =
        (cnst4018 +
         (((cnst2520 - ((C4192 * C12427) * cnst4)) + C12351) - C12436)) +
        (xAB * ((cnst4280 - ((C4208 * C12427) * cnst4)) - C12443));
    const double C851 =
        ((cnst4294 - ((C3821 * C12427) * cnst4)) + (C3886 * cnst4)) -
        ((C3805 * p) * cnst4);
    const double C850 =
        ((cnst4915 - ((C3805 * C12427) * cnst4)) + (3 * C12339)) -
        (((-(((C5242 * C12431) + C12393) * cnst4)) * p) * cnst4);
    const double C70 = (C850 - C847) + (xAB * C851);
    gx[63] += (1.5 * C70) - (1.5 * C196);
    const double C12450 = (C4571 * p) * cnst4;
    const double C560 =
        ((((C12339 - ((C3822 * C12431) * cnst4)) + C12341) - C12438) - C1507) +
        (xAB * (((C12375 - (C12431 * C12344)) + C12377) - C12450));
    gx[47] += (cnst2511 * C560) - ((cnst2526 * C553) + (cnst2526 * C546));
    const double C1989 = (C12495 - ((C7093 * C12431) * cnst4)) - C12588;
    const double cnst5011 =
        cnst2511 *
        ((C1989 - C1345) + (yAB * ((C12522 - (C12431 * C12488)) - C12595)));
    gy[7] += cnst5011 - ((cnst2526 * C471) + (cnst2526 * C464));
    const double C7445 = ((cnst3823 - (C12428 * cnst1250)) + C12511) - C12610;
    const double C12512 =
        (((cnst3787 - ((C9064 * C12428) * cnst4)) + C12510) - C12609) * p;
    const double C359 = (cnst4596 - (((C7445 * C12427) + C12512) * cnst4)) +
                        (yAB * (-(((C7444 * C12427) + (C7428 * p)) * cnst4)));
    gy[35] += (cnst2511 * C359) - ((cnst2526 * C233) + (cnst2526 * C107));
    const double C121 =
        (cnst3938 +
         (((cnst2545 - ((C6825 * C12428) * cnst4)) + C12489) - C12585)) +
        (yAB * ((cnst4294 - ((C6734 * C12428) * cnst4)) - C12582));
    const double C2020 =
        ((cnst4280 - ((C7109 * C12428) * cnst4)) + (C7196 * cnst4)) -
        ((C7197 * p) * cnst4);
    const double C2074 =
        ((cnst4287 - ((C7197 * C12428) * cnst4)) + (3 * C12501)) -
        (((-(((C8716 * C12431) + C12568) * cnst4)) * p) * cnst4);
    const double C247 = (C2074 - C1032) + (yAB * C2020);
    gy[66] += (1.5 * C121) - (1.5 * C247);
    const double C12593 = (C7565 * p) * cnst4;
    const double C730 =
        ((((C12501 - ((C7110 * C12431) * cnst4)) + C12506) - C12591) - C1663) +
        (yAB * (((C12524 - (C12431 * C12509)) + C12531) - C12593));
    gy[22] += (cnst2511 * C730) - ((cnst2526 * C723) + (cnst2526 * C716));
    const double C1162 =
        (C18500 - ((C4617 * C12428) * cnst4)) - ((C4740 * p) * cnst4);
    const double C3220 =
        (C12666 - ((C10528 * C12428) * cnst4)) -
        ((((C12666 - ((C12062 * C12428) * cnst4)) - C12756) * p) * cnst4);
    const double C389 = (C3220 - C1162) + (zAB * C3108);
    const double C4520 = -(((C6182 * C12427) + C18528) * cnst4);
    const double C4501 = (C18500 - ((C6167 * C12427) * cnst4)) - C18548;
    const double C1151 =
        (C18500 - ((C4520 * C12427) * cnst4)) - ((C4501 * p) * cnst4);
    const double cnst5111 =
        C12666 - (((-(((C10511 * C12427) + C12719) * cnst4)) * C12427) * cnst4);
    const double C3211 =
        cnst5111 -
        ((((C12666 - ((C11961 * C12427) * cnst4)) - C12747) * p) * cnst4);
    const double C382 = (C3211 - C1151) + (zAB * C3098);
    const double cnst5119 = cnst4270 * C263;
    const double cnst5120 = cnst4270 * C256;
    const double cnst5121 = cnst4270 * C137;
    const double cnst5122 = cnst4270 * C130;
    gz[44] +=
        ((((cnst5121 - cnst5122) - cnst5120) + cnst5119) + (cnst2526 * C382)) -
        (cnst2526 * C389);
    const double C2148 = ((cnst4173 - ((C7444 * C12428) * cnst4)) + C12511) -
                         ((C7445 * p) * cnst4);
    const double cnst5135 = (C4601 * be) * cnst4;
    const double C303 = (((cnst5135 - ((C7428 * C12428) * cnst4)) + C12510) -
                         (C12512 * cnst4)) +
                        (xAB * C2148);
    const double cnst5141 = cnst2526 * C303;
    const double C2138 =
        (C12511 - ((C7395 * C12427) * cnst4)) - ((C7396 * p) * cnst4);
    const double C296 = C2137 + (xAB * C2138);
    const double cnst5149 = cnst4270 * C177;
    const double cnst5150 = cnst4270 * C170;
    const double cnst5151 = cnst4270 * C44;
    const double cnst5152 = cnst4270 * C51;
    const double cnst5156 =
        (((cnst5152 - cnst5151) - cnst5150) + cnst5149) + (cnst2526 * C296);
    gy[34] += cnst5156 - cnst5141;
    gx[39] += cnst5156 - cnst5141;
    const double C1990 = (C12496 - ((C7109 * C12431) * cnst4)) - C12589;
    const double C184 = C1989 + (xAB * C1990);
    const double cnst5161 = cnst2526 * C184;
    const double C1822 = (C12477 - ((C6734 * C12431) * cnst4)) - C12580;
    const double C58 =
        ((C12476 - ((C6718 * C12431) * cnst4)) - C12579) + (xAB * C1822);
    const double cnst5173 =
        (((cnst2526 * C58) - (cnst5152 + cnst5151)) + cnst5150) + cnst5149;
    gy[62] += cnst5173 - cnst5161;
    gx[67] += cnst5173 - cnst5161;
    const double C999 = (C18496 - ((C4266 * C12431) * cnst4)) - C18546;
    const double C270 = (C3061 - C999) + (zAB * C2950);
    const double C825 = (C18488 - ((C3882 * C12431) * cnst4)) - C18545;
    const double C144 = (C2893 - C825) + (zAB * C2782);
    gz[72] +=
        ((((cnst2526 * C144) - (cnst5121 + cnst5122)) + cnst5120) + cnst5119) -
        (cnst2526 * C270);
    const double C1187 =
        ((cnst5135 - ((C4539 * C12427) * cnst4)) + C12364) -
        (((-(((C5407 * C12428) + C12400) * cnst4)) * p) * cnst4);
    gx[30] += (cnst2511 * ((cnst4596 + C1187) + (xAB * C1188))) -
              ((cnst2526 * C189) + (cnst2526 * C63));
    const double cnst5206 = (C4647 * be) * cnst4;
    const double C322 =
        (C1198 - C1195) +
        (xAB * ((cnst5206 - ((C4588 * C12427) * cnst4)) - C12450));
    gx[33] += (cnst2511 * C322) - ((cnst2526 * C196) + (cnst2526 * C70));
    const double C373 =
        (C2242 - C1206) +
        (yAB * ((cnst5206 - ((C7477 * C12428) * cnst4)) - C12593));
    gy[36] += (cnst2511 * C373) - ((cnst2526 * C247) + (cnst2526 * C121));
    const double cnst5231 =
        C12504 - (((-(((C7212 * C12427) + C12559) * cnst4)) * C12427) * cnst4);
    const double C2029 =
        cnst5231 -
        ((((C12504 - ((C8659 * C12427) * cnst4)) - C12603) * p) * cnst4);
    const double C212 = (C2029 - C977) + (yAB * C1970);
    const double C8285 = ((C17533 - ((C8123 * C12324) * cnst2)) - C17621) -
                         ((C14617 * C17519) * cnst19);
    const double cnst5254 =
        (((3 * C12484) - ((C8167 * C12427) * cnst4)) - ((C8285 * p) * cnst4)) *
        p;
    const double cnst5256 =
        (((cnst4717 - ((C6841 * C12427) * cnst4)) + C12484) -
         (cnst5254 * cnst4)) -
        C803;
    const double C86 = cnst5256 + (yAB * C1802);
    const double C1870 =
        (((cnst3554 - ((C6703 * C12428) * cnst4)) + (C6702 * cnst0)) + C12484) -
        C12583;
    const double C93 = (C1870 - C814) + (yAB * C1812);
    const double cnst5288 = ((C17546 - ((C8716 * C12324) * cnst2)) - C17630) -
                            ((C14892 * C17519) * cnst19);
    const double C7229 =
        ((cnst2462 - ((C8716 * C12428) * cnst4)) + (4 * C12504)) -
        (((cnst5288 + (4 * C17701)) * p) * cnst4);
    const double C2038 =
        (((cnst3507 - ((C7078 * C12428) * cnst4)) + (3 * cnst3728)) + C12504) -
        ((C7229 * p) * cnst4);
    const double C219 = (C2038 - C988) + (yAB * C1980);
    gy[69] += (((0.75 * C86) - (0.75 * C93)) - (0.75 * C212)) + (0.75 * C219);
    const double C3118 =
        (((cnst5206 - ((C10318 * C12431) * cnst4)) + (C10319 * cnst4)) +
         C12656) -
        ((C10320 * p) * cnst4);
    const double C354 = C3175 + (yAB * C3118);
    const double cnst5315 =
        ((((0.25 * C88) + (0.25 * C95)) - (0.5 * C102)) + (0.25 * C214)) +
        (0.25 * C221);
    const double cnst5318 =
        ((cnst5315 - (0.5 * C228)) - (0.5 * C340)) - (0.5 * C347);
    gz[37] += cnst5318 + C354;
    gy[42] += C354 + cnst5318;
    const double C226 =
        (((C12504 - ((C7197 * C12431) * cnst4)) - C12590) - C999) +
        (yAB * C1990);
    const double cnst5325 = cnst4270 * C212;
    const double C100 =
        (((C12484 - ((C6825 * C12431) * cnst4)) - C12584) - C825) +
        (yAB * C1822);
    const double cnst5332 = cnst4270 * C86;
    const double cnst5333 = cnst4270 * C93;
    const double cnst5337 = cnst4270 * C219;
    gy[67] +=
        ((((cnst2526 * C100) - (cnst5333 + cnst5332)) + cnst5325) + cnst5337) -
        (cnst2526 * C226);
    const double C312 = C3117 + (xAB * C3118);
    const double cnst5351 =
        ((((0.25 * C46) + (0.25 * C53)) - (0.5 * C60)) + (0.25 * C172)) +
        (0.25 * C179);
    const double cnst5354 =
        ((cnst5351 - (0.5 * C186)) - (0.5 * C298)) - (0.5 * C305);
    gz[32] += cnst5354 + C312;
    gx[42] += C312 + cnst5354;
    const double C992 =
        (((C4175 * cnst4) - ((C4176 * C12428) * cnst4)) + C12346) -
        ((C4177 * p) * cnst4);
    const double C175 = (C991 - C988) + (xAB * C992);
    const double C981 =
        ((((C4140 * be) * cnst4) - ((C4126 * C12427) * cnst4)) + C12346) -
        ((C4125 * p) * cnst4);
    const double C168 = (C980 - C977) + (xAB * C981);
    const double C49 =
        (((C12322 - ((C3773 * C12428) * cnst4)) - C12429) - C814) +
        (xAB * ((C12323 - ((C3789 * C12428) * cnst4)) - C12430));
    const double cnst5385 = C5258 * cnst4;
    const double cnst5390 =
        (((cnst1330 - (C12427 * cnst5385)) + C12382) - (C17437 * C12323)) *
        cnst4;
    const double C3739 = ((cnst1972 - ((C3758 * C12427) * cnst4)) + cnst5385) -
                         (C17437 * C12322);
    const double cnst5402 =
        ((((C3753 * be) * cnst4) - ((C3739 * C12427) * cnst4)) + cnst5390) +
        C12323;
    const double C3738 =
        ((cnst1981 - ((C3740 * C12427) * cnst4)) + (3 * C12323)) -
        ((C5242 * p) * cnst4);
    const double cnst5420 =
        (((C3733 * be) * cnst4) - ((C3738 * C12427) * cnst4)) +
        ((3 * C3739) * cnst0);
    const double cnst5434 = ((C17533 - ((C5242 * C12320) * cnst2)) - C17621) -
                            ((C13048 * C17517) * cnst19);
    const double C3741 =
        ((cnst2577 - ((C5242 * C12427) * cnst4)) + (4 * C12322)) -
        (((cnst5434 + (4 * C17680)) * p) * cnst4);
    const double C40 = (((cnst5420 + C12322) - ((C3741 * p) * cnst4)) - C803) +
                       (xAB * (cnst5402 - ((C3738 * p) * cnst4)));
    gx[64] += (((0.75 * C40) - (0.75 * C49)) - (0.75 * C168)) + (0.75 * C175);
    const double C12519 = C7580 * cnst0;
    const double cnst5454 =
        ((((cnst3849 - ((C8775 * C12428) * cnst4)) + cnst1250) - C12611) * p) *
        cnst4;
    const double cnst5455 =
        ((((cnst1055 - ((C7445 * C12428) * cnst4)) + C12514) + C12519) -
         cnst5454) -
        C1162;
    const double C345 = cnst5455 + (yAB * C2148);
    const double cnst5463 =
        C12519 - (((-(((C7580 * C12427) + C12573) * cnst4)) * C12427) * cnst4);
    const double C2197 =
        cnst5463 -
        ((((C12519 - ((C9064 * C12427) * cnst4)) - C12604) * p) * cnst4);
    const double C338 = (C2197 - C1151) + (yAB * C2138);
    gy[39] +=
        ((((cnst5333 - cnst5332) - cnst5325) + cnst5337) + (cnst2526 * C338)) -
        (cnst2526 * C345);
    const double C2158 =
        (((C7476 * cnst4) - ((C7477 * C12431) * cnst4)) + C12511) -
        ((C7478 * p) * cnst4);
    const double C310 = C2157 + (xAB * C2158);
    const double cnst5494 =
        ((((0.25 * C44) + (0.25 * C51)) - (0.5 * C58)) + (0.25 * C170)) +
        (0.25 * C177);
    const double cnst5497 =
        ((cnst5494 - (0.5 * C184)) - (0.5 * C296)) - (0.5 * C303);
    gy[32] += cnst5497 + C310;
    gx[37] += C310 + cnst5497;
    const double C12185 =
        (3 * C19099) - ((zAB * C17552) + ((C13500 * C19079) * cnst806));
    const double C4849 =
        ((3 * C18500) - ((C6444 * C12431) * cnst4)) - ((C12185 * p) * cnst4);
    const double C1173 =
        (((C17858 * cnst4) - ((C4647 * C12431) * cnst4)) + C18500) -
        ((C4849 * p) * cnst4);
    const double cnst5524 =
        ((((C4849 * be) * cnst4) - ((C10320 * C12431) * cnst4)) +
         (3 * C12660)) +
        C12666;
    const double C17466 = C12185 * be;
    const double C17555 =
        ((3 * C19101) - ((zAB * C17573) + ((C13881 * C19079) * cnst806))) *
        C17433;
    const double C17634 = C17555 * cnst845;
    const double C17554 = C17466 * cnst2;
    const double cnst5543 = ((C17554 - ((C12018 * C12328) * cnst2)) - C17634) -
                            ((C16624 * C17520) * cnst19);
    const double C10544 =
        (((C17466 * cnst4) - ((C12018 * C12431) * cnst4)) + (4 * C12666)) -
        (((cnst5543 + (4 * C17711)) * p) * cnst4);
    const double cnst5560 =
        ((((0.25 * C130) + (0.25 * C137)) - (0.5 * C144)) + (0.25 * C256)) +
        (0.25 * C263);
    gz[42] += (((cnst5560 - (0.5 * C270)) - (0.5 * C382)) - (0.5 * C389)) +
              (((cnst5524 - ((C10544 * p) * cnst4)) - C1173) + (zAB * C3118));
    const double C301 =
        (((C12360 - ((C4539 * C12428) * cnst4)) - C12448) - C1162) +
        (xAB * ((C12361 - ((C4555 * C12428) * cnst4)) - ((C4556 * p) * cnst4)));
    const double C4506 = (cnst1314 - ((C4524 * C12427) * cnst4)) - C12463;
    const double C4505 = ((cnst1318 - (C12427 * cnst1028)) + C12361) - C12457;
    const double C1155 =
        ((((C4520 * be) * cnst4) - ((C4506 * C12427) * cnst4)) + C12361) -
        ((C4505 * p) * cnst4);
    const double cnst5596 =
        (((C4501 * be) * cnst4) - ((C4505 * C12427) * cnst4)) + (C4506 * cnst0);
    const double cnst5603 =
        ((((cnst1324 - ((C5407 * C12427) * cnst4)) + cnst1028) - C12456) * p) *
        cnst4;
    const double C294 =
        (((cnst5596 + C12360) - cnst5603) - C1151) + (xAB * C1155);
    const double cnst5606 = cnst4270 * C175;
    const double cnst5607 = cnst4270 * C168;
    const double cnst5608 = cnst4270 * C49;
    const double cnst5609 = cnst4270 * C40;
    gx[34] +=
        ((((cnst5608 - cnst5609) - cnst5607) + cnst5606) + (cnst2526 * C294)) -
        (cnst2526 * C301);
    const double C182 =
        (C1002 - C999) +
        (xAB * ((C12346 - ((C4208 * C12431) * cnst4)) - C12441));
    const double C56 =
        (((C12322 - ((C3805 * C12431) * cnst4)) - C12432) - C825) +
        (xAB * ((C12323 - ((C3821 * C12431) * cnst4)) - C12433));
    gx[62] +=
        ((((cnst2526 * C56) - (cnst5608 + cnst5609)) + cnst5607) + cnst5606) -
        (cnst2526 * C182);
    const double C9280 = ((C17554 - ((C9178 * C12324) * cnst2)) - C17634) -
                         ((C15080 * C17519) * cnst19);
    const double C12520 =
        (((3 * C12519) - ((C9222 * C12431) * cnst4)) - ((C9280 * p) * cnst4)) *
        p;
    const double cnst5650 =
        (((C12509 - ((C7565 * C12431) * cnst4)) + C12519) - (C12520 * cnst4)) -
        C1173;
    const double cnst5662 =
        ((((0.25 * C86) + (0.25 * C93)) - (0.5 * C100)) + (0.25 * C212)) +
        (0.25 * C219);
    gy[37] += (((cnst5662 - (0.5 * C226)) - (0.5 * C338)) - (0.5 * C345)) +
              (cnst5650 + (yAB * C2158));
    const double C1177 =
        (((C4587 * cnst4) - ((C4588 * C12431) * cnst4)) + C12361) -
        ((C4589 * p) * cnst4);
    const double C6287 = ((C17554 - ((C6329 * C12320) * cnst2)) - C17634) -
                         ((C13519 * C17517) * cnst19);
    const double C12363 =
        (((3 * C12360) - ((C6272 * C12431) * cnst4)) - ((C6287 * p) * cnst4)) *
        p;
    const double cnst5690 =
        (((C12344 - ((C4571 * C12431) * cnst4)) + C12360) - (C12363 * cnst4)) -
        C1173;
    const double cnst5702 =
        ((((0.25 * C40) + (0.25 * C49)) - (0.5 * C56)) + (0.25 * C168)) +
        (0.25 * C175);
    gx[32] += (((cnst5702 - (0.5 * C182)) - (0.5 * C294)) - (0.5 * C301)) +
              (cnst5690 + (xAB * C1177));
}
