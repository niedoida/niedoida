/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2110_3(const double ae,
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
    const double cnst0 = std::sqrt(3);
    const double zAB = zA - zB;
    const double q = ce + de;
    const double cnst1 = 1 / (2 * q);
    const double p = ae + be;
    const double cnst2 = 1 / p;
    const double xAB = xA - xB;
    const double C3845 = be * xAB;
    const double C3969 = p * q;
    const double C3970 = p + q;
    const double cnst3 = 1 / (C3969 * (std::sqrt(C3970)));
    const double C6463 = std::pow(Pi, 2.5);
    const double C6500 = 4 * C6463;
    const double cnst4 = 1 / q;
    const double zCD = zC - zD;
    const double C6461 = bs[0];
    const double C6462 = ce * de;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double kcd = std::exp(
        (-((C6462 * cnst4) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)))));
    const double yAB = yA - yB;
    const double cnst17 =
        -(((ae * be) * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)));
    const double kab = std::exp(cnst17);
    const double C6535 = kcd * (kab * C6462);
    const double C6557 = C6461 * C6535;
    const double cnst20 = 1 / (q * C3970);
    const double C6455 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst4);
    const double C6458 = bs[1];
    const double C6446 = C3969 * ce;
    const double C6534 = kcd * (kab * C6446);
    const double C6556 = C6458 * C6534;
    const double C5638 =
        ((((C6455 * C6556) * cnst20) - ((zCD * C6557) * cnst4)) * C6500) *
        cnst3;
    const double C6449 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst4);
    const double cnst39 = 1 / (C3970 * p);
    const double C6559 = C6458 * C6535;
    const double C6465 = bs[2];
    const double C6558 = C6465 * C6534;
    const double C5639 =
        ((((C6455 * C6558) * cnst20) - ((zCD * C6559) * cnst4)) * C6500) *
        cnst3;
    const double C6515 = (C5639 * C3969) * cnst39;
    const double C3167 = -(((C5638 * C3845) * cnst2) + (C6449 * C6515));
    const double C3949 = C3167 * cnst1;
    const double C3847 = be * yAB;
    const double C3874 = C3847 + (de * yCD);
    const double C6453 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst4);
    const double C3376 = -(((C5638 * C3847) * cnst2) + (C6453 * C6515));
    const double C6562 = C6465 * C6535;
    const double C6467 = bs[3];
    const double C6561 = C6467 * C6534;
    const double C6111 =
        ((((C6455 * C6561) * cnst20) - ((zCD * C6562) * cnst4)) * C6500) *
        cnst3;
    const double C6518 = (C6111 * C3969) * cnst39;
    const double C5747 = -(((C5639 * C3847) * cnst2) + (C6453 * C6518));
    const double cnst71 = (C5747 * C3969) * cnst39;
    const double C3242 = -(((C3376 * C3845) * cnst2) + (C6449 * cnst71));
    const double C3928 = C3242 * cnst4;
    const double cnst76 = 1 / (2 * p);
    const double C6572 = (C5638 - C6515) * cnst76;
    const double C3331 = C6572 - (((C3376 * C3847) * cnst2) + (C6453 * cnst71));
    const double C6574 = (C5639 - C6518) * cnst76;
    const double C6565 = C6467 * C6535;
    const double C6469 = bs[4];
    const double C6564 = C6469 * C6534;
    const double C6320 =
        ((((C6455 * C6564) * cnst20) - ((zCD * C6565) * cnst4)) * C6500) *
        cnst3;
    const double C6519 = (C6320 * C3969) * cnst39;
    const double C6166 = -(((C6111 * C3847) * cnst2) + (C6453 * C6519));
    const double cnst96 = (C6166 * C3969) * cnst39;
    const double C5761 = C6574 - (((C5747 * C3847) * cnst2) + (C6453 * cnst96));
    const double C6516 = (C5761 * C3969) * cnst39;
    const double C3332 = -(((C3331 * C3845) * cnst2) + (C6449 * C6516));
    const double C1093 = (C3949 - (C3874 * C3928)) - ((C3332 * p) * cnst4);
    const double C4816 =
        ((((C6453 * C6558) * cnst20) - ((yCD * C6559) * cnst4)) * C6500) *
        cnst3;
    const double C6509 = (C4816 * C3969) * cnst39;
    const double cnst110 = 1 / (C3970 * C3969);
    const double cnst111 = 2 * ((C6463 * kab) * kcd);
    const double C4017 = (cnst111 * C6458) * cnst3;
    const double C6523 = (C4017 * C6446) * cnst110;
    const double C4815 =
        ((((C6453 * C6556) * cnst20) - ((yCD * C6557) * cnst4)) * C6500) *
        cnst3;
    const double C2669 = (C6523 - ((C4815 * C3847) * cnst2)) - (C6453 * C6509);
    const double C5289 =
        ((((C6453 * C6561) * cnst20) - ((yCD * C6562) * cnst4)) * C6500) *
        cnst3;
    const double C6512 = (C5289 * C3969) * cnst39;
    const double C4444 = (cnst111 * C6465) * cnst3;
    const double C6533 = (C4444 * C6446) * cnst110;
    const double C4924 = (C6533 - ((C4816 * C3847) * cnst2)) - (C6453 * C6512);
    const double cnst136 = (C4924 * C3969) * cnst39;
    const double C2535 = -(((C2669 * C3845) * cnst2) + (C6449 * cnst136));
    const double C3851 = be * zAB;
    const double C3875 = C3851 + (de * zCD);
    const double C6481 = C6449 * C3969;
    const double C5500 =
        ((((C6453 * C6564) * cnst20) - ((yCD * C6565) * cnst4)) * C6500) *
        cnst3;
    const double C6514 = (C5500 * C3969) * cnst39;
    const double C5399 = -(((C5289 * C3851) * cnst2) + (C6455 * C6514));
    const double cnst151 = (C5399 * C3969) * cnst39;
    const double cnst155 = 1 / C3970;
    const double C4672 = (cnst111 * C6467) * cnst3;
    const double C6892 = (C4672 * q) * cnst155;
    const double C5475 = -(((C4444 * C3851) * cnst2) + (C6455 * C6892));
    const double C6547 = (C5475 * C6446) * cnst110;
    const double C4968 = -(((C4816 * C3851) * cnst2) + (C6455 * C6512));
    const double cnst167 =
        (((C6547 - ((C4968 * C3847) * cnst2)) - (C6453 * cnst151)) * C6481) *
        cnst39;
    const double cnst169 = (C4968 * C3969) * cnst39;
    const double C6889 = (C4444 * q) * cnst155;
    const double C4128 = -(((C4017 * C3851) * cnst2) + (C6455 * C6889));
    const double C6526 = (C4128 * C6446) * cnst110;
    const double C2878 = -(((C4815 * C3851) * cnst2) + (C6455 * C6509));
    const double C2773 =
        (C6526 - ((C2878 * C3847) * cnst2)) - (C6453 * cnst169);
    const double C3008 = -(((C2773 * C3845) * cnst2) + cnst167);
    const double C6486 = C6453 * C3969;
    const double C6571 = (C5289 - C6514) * cnst76;
    const double C6487 = C6455 * C3969;
    const double C6567 = C6469 * C6535;
    const double C6566 = (bs[5]) * C6534;
    const double C5590 =
        ((((C6453 * C6566) * cnst20) - ((yCD * C6567) * cnst4)) * C6500) *
        cnst3;
    const double cnst200 =
        ((-(((C5500 * C3851) * cnst2) + ((C5590 * C6487) * cnst39))) * C6487) *
        cnst39;
    const double C5413 = C6571 - (((C5399 * C3851) * cnst2) + cnst200);
    const double C6899 = (C4444 - C6892) * cnst76;
    const double C6888 = C6455 * q;
    const double C4763 = (cnst111 * C6469) * cnst3;
    const double C6383 =
        -(((C4672 * C3851) * cnst2) + ((C4763 * C6888) * cnst155));
    const double C4571 =
        C6899 - (((C5475 * C3851) * cnst2) + ((C6383 * C6888) * cnst155));
    const double C6539 = (C4571 * C6446) * cnst110;
    const double C6570 = (C4816 - C6512) * cnst76;
    const double C4982 =
        C6570 - (((C4968 * C3851) * cnst2) + (C6455 * cnst151));
    const double C5129 =
        (C6539 - ((C4982 * C3847) * cnst2)) - ((C5413 * C6486) * cnst39);
    const double C6511 = (C4982 * C3969) * cnst39;
    const double C6898 = (C4017 - C6889) * cnst76;
    const double cnst230 = (C5475 * q) * cnst155;
    const double C4321 =
        C6898 - (((C4128 * C3851) * cnst2) + (C6455 * cnst230));
    const double C6530 = (C4321 * C6446) * cnst110;
    const double C6568 = (C4815 - C6509) * cnst76;
    const double C2803 =
        C6568 - (((C2878 * C3851) * cnst2) + (C6455 * cnst169));
    const double C2848 = (C6530 - ((C2803 * C3847) * cnst2)) - (C6453 * C6511);
    const double C3909 =
        (-(((C2848 * C3845) * cnst2) + ((C5129 * C6481) * cnst39))) * p;
    const double C1556 =
        ((C2535 * cnst1) - ((C3008 * C3875) * cnst4)) - (C3909 * cnst4);
    const double res0 = cnst0 * (C1556 + (zAB * C1093));
    gy[8] += res0;
    gz[7] += res0;
    const double C2460 = -(((C4815 * C3845) * cnst2) + (C6449 * C6509));
    const double C3914 = C2460 * cnst1;
    const double C2580 = -(((C2878 * C3845) * cnst2) + (C6449 * cnst169));
    const double C3897 = C2580 * cnst4;
    const double C2804 = -(((C2803 * C3845) * cnst2) + (C6449 * C6511));
    const double C1580 = (C3914 - (C3875 * C3897)) - ((C2804 * p) * cnst4);
    const double res1 = cnst0 * (C1556 + (yAB * C1580));
    gy[32] += res1;
    gz[31] += res1;
    const double C3905 = C2773 * cnst4;
    const double C3910 = C2848 * p;
    const double C1646 = ((C2669 * cnst1) - (C3875 * C3905)) - (C3910 * cnst4);
    const double res2 = cnst0 * (C1556 + (xAB * C1646));
    gy[11] += res2;
    gz[10] += res2;
    const double C3975 =
        ((((C6449 * C6556) * cnst20) - ((xCD * C6557) * cnst4)) * C6500) *
        cnst3;
    const double C3976 =
        ((((C6449 * C6558) * cnst20) - ((xCD * C6559) * cnst4)) * C6500) *
        cnst3;
    const double C6482 = (C3976 * C3969) * cnst39;
    const double C1952 = -(((C3975 * C3847) * cnst2) + (C6453 * C6482));
    const double C3882 = C1952 * cnst1;
    const double C6611 = (cnst111 * C6461) * cnst3;
    const double C6886 = (C4017 * q) * cnst155;
    const double C6636 = -(((C6611 * C3847) * cnst2) + (C6453 * C6886));
    const double C4083 = -(((C4017 * C3847) * cnst2) + (C6453 * C6889));
    const double cnst292 = (C4083 * q) * cnst155;
    const double cnst295 =
        (-(((C6636 * C3845) * cnst2) + (C6449 * cnst292))) * de;
    const double C3873 = C3845 + (de * xCD);
    const double C4448 =
        ((((C6449 * C6561) * cnst20) - ((xCD * C6562) * cnst4)) * C6500) *
        cnst3;
    const double C6502 = (C4448 * C3969) * cnst39;
    const double C4087 = -(((C3976 * C3847) * cnst2) + (C6453 * C6502));
    const double cnst307 = (C4087 * C3969) * cnst39;
    const double C6524 = (C4083 * C6446) * cnst110;
    const double C1815 =
        (C6524 - ((C1952 * C3845) * cnst2)) - (C6449 * cnst307);
    const double C6554 = (C3975 - C6482) * cnst76;
    const double C3974 = (C6533 - ((C3976 * C3845) * cnst2)) - (C6449 * C6502);
    const double cnst321 = (C3974 * C3969) * cnst39;
    const double C3967 = -(((C4017 * C3845) * cnst2) + (C6449 * C6889));
    const double C1739 = (C6523 - ((C3975 * C3845) * cnst2)) - (C6449 * C6482);
    const double cnst336 =
        (((C3967 * C6446) * cnst110) - ((C1739 * C3845) * cnst2)) -
        (C6449 * cnst321);
    const double C1721 = cnst336 + C6554;
    const double C6560 = (C3976 - C6502) * cnst76;
    const double C4676 =
        ((((C6449 * C6564) * cnst20) - ((xCD * C6565) * cnst4)) * C6500) *
        cnst3;
    const double C6507 = (C4676 * C3969) * cnst39;
    const double C6540 = (C4672 * C6446) * cnst110;
    const double C4477 = (C6540 - ((C4448 * C3845) * cnst2)) - (C6449 * C6507);
    const double cnst350 = (C4477 * C3969) * cnst39;
    const double C4473 = -(((C4444 * C3845) * cnst2) + (C6449 * C6892));
    const double cnst361 =
        (((C4473 * C6446) * cnst110) - ((C3974 * C3845) * cnst2)) -
        (C6449 * cnst350);
    const double C3991 = cnst361 + C6560;
    const double cnst363 = (C3991 * C3969) * cnst39;
    const double C1769 = -(((C1721 * C3847) * cnst2) + (C6453 * cnst363));
    const double C651 =
        (C3882 - ((cnst295 + (C1815 * C3873)) * cnst4)) - ((C1769 * p) * cnst4);
    const double C2165 = -(((C3975 * C3851) * cnst2) + (C6455 * C6482));
    const double C4132 = -(((C3976 * C3851) * cnst2) + (C6455 * C6502));
    const double cnst379 = (C4132 * C3969) * cnst39;
    const double C2058 = -(((C2165 * C3847) * cnst2) + (C6453 * cnst379));
    const double C6661 = -(((C6611 * C3851) * cnst2) + (C6455 * C6886));
    const double cnst390 = (C4128 * q) * cnst155;
    const double C2396 = -(((C6661 * C3847) * cnst2) + (C6453 * cnst390));
    const double C6885 = C6449 * q;
    const double C4429 = -(((C4128 * C3847) * cnst2) + (C6453 * cnst230));
    const double cnst402 =
        (-(((C2396 * C3845) * cnst2) + ((C4429 * C6885) * cnst155))) * de;
    const double C4589 = -(((C4448 * C3851) * cnst2) + (C6455 * C6507));
    const double cnst410 = (C4589 * C3969) * cnst39;
    const double cnst414 =
        ((-(((C4132 * C3847) * cnst2) + (C6453 * cnst410))) * C6481) * cnst39;
    const double C2298 =
        (((C4429 * C6446) * cnst110) - ((C2058 * C3845) * cnst2)) - cnst414;
    const double C6563 = (C4448 - C6507) * cnst76;
    const double C4767 =
        ((((C6449 * C6566) * cnst20) - ((xCD * C6567) * cnst4)) * C6500) *
        cnst3;
    const double C6542 = (C4763 * C6446) * cnst110;
    const double cnst435 =
        ((C6542 - ((C4676 * C3845) * cnst2)) - ((C4767 * C6481) * cnst39)) *
        C6481;
    const double C4687 =
        -(((C4672 * C3845) * cnst2) + ((C4763 * C6885) * cnst155));
    const double cnst447 =
        (((C4687 * C6446) * cnst110) - ((C4477 * C3845) * cnst2)) -
        (cnst435 * cnst39);
    const double C4492 = cnst447 + C6563;
    const double cnst454 =
        ((-(((C3991 * C3851) * cnst2) + ((C4492 * C6487) * cnst39))) * C6486) *
        cnst39;
    const double C1799 = -(((C1721 * C3851) * cnst2) + (C6455 * cnst363));
    const double C696 =
        ((C2058 * cnst1) - ((cnst402 + (C2298 * C3873)) * cnst4)) -
        (((-(((C1799 * C3847) * cnst2) + cnst454)) * p) * cnst4);
    gx[6] += cnst0 * (C696 + (zAB * C651));
    const double C3884 = C2165 * cnst1;
    const double cnst467 =
        (-(((C6661 * C3845) * cnst2) + (C6449 * cnst390))) * de;
    const double C1861 =
        (C6526 - ((C2165 * C3845) * cnst2)) - (C6449 * cnst379);
    const double C720 =
        (C3884 - ((cnst467 + (C1861 * C3873)) * cnst4)) - ((C1799 * p) * cnst4);
    gx[30] += cnst0 * (C696 + (yAB * C720));
    const double cnst478 = C2396 * de;
    const double C786 = -(((cnst478 + (C2058 * C3873)) + (C2298 * p)) * cnst4);
    gx[9] += cnst0 * (C696 + (xAB * C786));
    const double C2624 =
        ((C6524 - ((C2669 * C3847) * cnst2)) - (C6453 * cnst136)) + C6568;
    const double C5345 = (C6540 - ((C5289 * C3847) * cnst2)) - (C6453 * C6514);
    const double cnst500 = (C5345 * C3969) * cnst39;
    const double C5340 = -(((C4444 * C3847) * cnst2) + (C6453 * C6892));
    const double cnst511 =
        (((C5340 * C6446) * cnst110) - ((C4924 * C3847) * cnst2)) -
        (C6453 * cnst500);
    const double C4938 = cnst511 + C6570;
    const double C6510 = (C4938 * C3969) * cnst39;
    const double C2625 = -(((C2624 * C3845) * cnst2) + (C6449 * C6510));
    const double C1085 =
        (C3914 - ((cnst295 + (C2535 * C3874)) * cnst4)) - ((C2625 * p) * cnst4);
    const double cnst526 =
        ((C6542 - ((C5500 * C3847) * cnst2)) - ((C5590 * C6486) * cnst39)) *
        C6486;
    const double C6887 = C6453 * q;
    const double C5537 =
        -(((C4672 * C3847) * cnst2) + ((C4763 * C6887) * cnst155));
    const double cnst538 =
        (((C5537 * C6446) * cnst110) - ((C5345 * C3847) * cnst2)) -
        (cnst526 * cnst39);
    const double C5359 = cnst538 + C6571;
    const double cnst545 =
        ((-(((C4938 * C3851) * cnst2) + ((C5359 * C6487) * cnst39))) * C6481) *
        cnst39;
    const double C2700 = -(((C2624 * C3851) * cnst2) + (C6455 * C6510));
    const double C1130 =
        ((C2580 * cnst1) - ((cnst402 + (C3008 * C3874)) * cnst4)) -
        (((-(((C2700 * C3845) * cnst2) + cnst545)) * p) * cnst4);
    gy[7] += cnst0 * (C1130 + (zAB * C1085));
    const double C1154 = -(((cnst467 + (C2580 * C3874)) + (C3008 * p)) * cnst4);
    gy[31] += cnst0 * (C1130 + (yAB * C1154));
    const double C3916 = C2878 * cnst1;
    const double C1220 =
        (C3916 - ((cnst478 + (C2773 * C3874)) * cnst4)) - ((C2700 * p) * cnst4);
    gy[10] += cnst0 * (C1130 + (xAB * C1220));
    const double C4817 = -(((C4816 * C3845) * cnst2) + (C6449 * C6512));
    const double cnst573 = (C4817 * C3969) * cnst39;
    const double C2443 =
        C6568 - (((C2460 * C3845) * cnst2) + (C6449 * cnst573));
    const double C3894 = C2443 * cnst1;
    const double C6897 = (C6611 - C6886) * cnst76;
    const double C6603 = -(((C6611 * C3845) * cnst2) + (C6449 * C6886));
    const double cnst583 = (C3967 * q) * cnst155;
    const double C1735 =
        C6897 - (((C6603 * C3845) * cnst2) + (C6449 * cnst583));
    const double cnst591 = (C4473 * q) * cnst155;
    const double C3987 =
        C6898 - (((C3967 * C3845) * cnst2) + (C6449 * cnst591));
    const double cnst597 =
        (-(((C1735 * C3847) * cnst2) + ((C3987 * C6887) * cnst155))) * de;
    const double C5303 = -(((C5289 * C3845) * cnst2) + (C6449 * C6514));
    const double cnst605 = (C5303 * C3969) * cnst39;
    const double C4831 =
        C6570 - (((C4817 * C3845) * cnst2) + (C6449 * cnst605));
    const double cnst609 = (C4831 * C3969) * cnst39;
    const double C6521 = (C3987 * C6446) * cnst110;
    const double C2490 =
        (C6521 - ((C2443 * C3847) * cnst2)) - (C6453 * cnst609);
    const double cnst618 = (C2624 - C6510) * cnst76;
    const double cnst625 =
        ((-(((C4938 * C3845) * cnst2) + ((C5359 * C6481) * cnst39))) * C6481) *
        cnst39;
    const double C887 =
        (C3894 - ((cnst597 + (C2490 * C3874)) * cnst4)) -
        (((cnst618 - (((C2625 * C3845) * cnst2) + cnst625)) * p) * cnst4);
    gy[1] += cnst0 * (C887 + (xAB * C1085));
    const double C5790 = (C6533 - ((C5639 * C3851) * cnst2)) - (C6455 * C6518);
    const double C6220 = (C6540 - ((C6111 * C3851) * cnst2)) - (C6455 * C6519);
    const double cnst642 = (C6220 * C3969) * cnst39;
    const double cnst646 =
        ((-(((C5790 * C3847) * cnst2) + (C6453 * cnst642))) * C6481) * cnst39;
    const double C3585 = (C6523 - ((C5638 * C3851) * cnst2)) - (C6455 * C6515);
    const double cnst654 = (C5790 * C3969) * cnst39;
    const double C3480 = -(((C3585 * C3847) * cnst2) + (C6453 * cnst654));
    const double C3715 = -(((C3480 * C3845) * cnst2) + cnst646);
    const double C1519 = -(((cnst295 + (C3242 * C3875)) + (C3715 * p)) * cnst4);
    const double C6575 = (C6111 - C6519) * cnst76;
    const double C6410 =
        ((((C6455 * C6566) * cnst20) - ((zCD * C6567) * cnst4)) * C6500) *
        cnst3;
    const double cnst679 =
        ((C6542 - ((C6320 * C3851) * cnst2)) - ((C6410 * C6487) * cnst39)) *
        C6487;
    const double cnst686 =
        (((C6383 * C6446) * cnst110) - ((C6220 * C3851) * cnst2)) -
        (cnst679 * cnst39);
    const double C6234 = cnst686 + C6575;
    const double C5804 =
        ((C6547 - ((C5790 * C3851) * cnst2)) - (C6455 * cnst642)) + C6574;
    const double C5951 =
        -(((C5804 * C3847) * cnst2) + ((C6234 * C6486) * cnst39));
    const double C3510 =
        ((C6526 - ((C3585 * C3851) * cnst2)) - (C6455 * cnst654)) + C6572;
    const double C6517 = (C5804 * C3969) * cnst39;
    const double C3555 = -(((C3510 * C3847) * cnst2) + (C6453 * C6517));
    const double cnst711 =
        ((-(((C3555 * C3845) * cnst2) + ((C5951 * C6481) * cnst39))) * p) *
        cnst4;
    const double C1564 =
        ((C3242 * cnst1) - ((cnst402 + (C3715 * C3875)) * cnst4)) - cnst711;
    gz[8] += cnst0 * (C1564 + (zAB * C1519));
    const double C3287 = -(((C3585 * C3845) * cnst2) + (C6449 * cnst654));
    const double C3511 = -(((C3510 * C3845) * cnst2) + (C6449 * C6517));
    const double C1588 =
        (C3949 - ((cnst467 + (C3287 * C3875)) * cnst4)) - ((C3511 * p) * cnst4);
    gz[32] += cnst0 * (C1564 + (yAB * C1588));
    const double C3948 = C3376 * cnst1;
    const double C1654 =
        (C3948 - ((cnst478 + (C3480 * C3875)) * cnst4)) - ((C3555 * p) * cnst4);
    gz[11] += cnst0 * (C1564 + (xAB * C1654));
    const double C3934 = C3331 * cnst1;
    const double C1919 =
        C6897 - (((C6636 * C3847) * cnst2) + (C6453 * cnst292));
    const double cnst742 = (C5340 * q) * cnst155;
    const double C4172 =
        C6898 - (((C4083 * C3847) * cnst2) + (C6453 * cnst742));
    const double cnst748 =
        (-(((C1919 * C3851) * cnst2) + ((C4172 * C6888) * cnst155))) * de;
    const double C6528 = (C4172 * C6446) * cnst110;
    const double C3407 = (C6528 - ((C3331 * C3851) * cnst2)) - (C6455 * C6516);
    const double C6573 = (C3510 - C6517) * cnst76;
    const double C3954 =
        ((C6573 - (((C3555 * C3847) * cnst2) + ((C5951 * C6486) * cnst39))) *
         p) *
        cnst4;
    const double C1420 =
        (C3934 - ((cnst748 + (C3407 * C3875)) * cnst4)) - C3954;
    gz[14] += cnst0 * (C1420 + (yAB * C1654));
    const double C5640 = -(((C5639 * C3845) * cnst2) + (C6449 * C6518));
    const double cnst770 = (C5640 * C3969) * cnst39;
    const double C3150 =
        C6572 - (((C3167 * C3845) * cnst2) + (C6449 * cnst770));
    const double C3929 = C3150 * cnst1;
    const double cnst778 =
        (-(((C1735 * C3851) * cnst2) + ((C3987 * C6888) * cnst155))) * de;
    const double C6125 = -(((C6111 * C3845) * cnst2) + (C6449 * C6519));
    const double cnst786 = (C6125 * C3969) * cnst39;
    const double C5654 =
        C6574 - (((C5640 * C3845) * cnst2) + (C6449 * cnst786));
    const double cnst790 = (C5654 * C3969) * cnst39;
    const double C3227 =
        (C6521 - ((C3150 * C3851) * cnst2)) - (C6455 * cnst790);
    const double cnst805 =
        ((-(((C5804 * C3845) * cnst2) + ((C6234 * C6481) * cnst39))) * C6481) *
        cnst39;
    const double C1345 =
        (C3929 - ((cnst778 + (C3227 * C3875)) * cnst4)) -
        (((C6573 - (((C3511 * C3845) * cnst2) + cnst805)) * p) * cnst4);
    gz[29] += cnst0 * (C1345 + (xAB * C1588));
    const double C3855 = C1815 * cnst4;
    const double C4488 =
        C6899 - (((C4473 * C3845) * cnst2) + ((C4687 * C6885) * cnst155));
    const double C6537 = (C4488 * C6446) * cnst110;
    const double C4006 =
        ((C6537 - ((C3991 * C3845) * cnst2)) - ((C4492 * C6481) * cnst39)) +
        ((C3974 - cnst350) * cnst2);
    const double C1722 =
        ((C6521 - ((C1721 * C3845) * cnst2)) - (C6449 * cnst363)) +
        ((C1739 - cnst321) * cnst2);
    const double cnst839 =
        ((-(((C1722 * C3847) * cnst2) + ((C4006 * C6486) * cnst39))) * p) *
        cnst4;
    const double C453 =
        (C3855 - ((cnst597 + (C1769 * C3873)) * cnst4)) - cnst839;
    gx[0] += cnst0 * (C453 + (xAB * C651));
    const double C3858 = C1861 * cnst4;
    const double cnst850 =
        ((-(((C1722 * C3851) * cnst2) + ((C4006 * C6487) * cnst39))) * p) *
        cnst4;
    const double C477 =
        (C3858 - ((cnst778 + (C1799 * C3873)) * cnst4)) - cnst850;
    gx[27] += cnst0 * (C477 + (xAB * C720));
    const double C3893 = C2535 * cnst4;
    const double cnst857 =
        (-(((C1919 * C3845) * cnst2) + ((C4172 * C6885) * cnst155))) * de;
    const double C4516 =
        C6899 - (((C5340 * C3847) * cnst2) + ((C5537 * C6887) * cnst155));
    const double C6538 = (C4516 * C6446) * cnst110;
    const double C5023 =
        ((C6538 - ((C4938 * C3847) * cnst2)) - ((C5359 * C6486) * cnst39)) +
        ((C4924 - cnst500) * cnst2);
    const double C2670 =
        ((C6528 - ((C2624 * C3847) * cnst2)) - (C6453 * C6510)) +
        ((C2669 - cnst136) * cnst2);
    const double cnst887 =
        ((-(((C2670 * C3845) * cnst2) + ((C5023 * C6481) * cnst39))) * p) *
        cnst4;
    const double C936 =
        (C3893 - ((cnst857 + (C2625 * C3874)) * cnst4)) - cnst887;
    gy[4] += cnst0 * (C936 + (yAB * C1085));
    const double cnst898 =
        ((-(((C2670 * C3851) * cnst2) + ((C5023 * C6487) * cnst39))) * p) *
        cnst4;
    const double C986 =
        (C3905 - ((cnst748 + (C2700 * C3874)) * cnst4)) - cnst898;
    gy[13] += cnst0 * (C986 + (yAB * C1220));
    const double C3932 = C3287 * cnst4;
    const double C2102 =
        C6897 - (((C6661 * C3851) * cnst2) + (C6455 * cnst390));
    const double cnst909 =
        (-(((C2102 * C3845) * cnst2) + ((C4321 * C6885) * cnst155))) * de;
    const double C6017 =
        ((C6539 - ((C5804 * C3851) * cnst2)) - ((C6234 * C6487) * cnst39)) +
        ((C5790 - cnst642) * cnst2);
    const double C3586 =
        ((C6530 - ((C3510 * C3851) * cnst2)) - (C6455 * C6517)) +
        ((C3585 - cnst654) * cnst2);
    const double cnst934 =
        ((-(((C3586 * C3845) * cnst2) + ((C6017 * C6481) * cnst39))) * p) *
        cnst4;
    const double C1446 =
        (C3932 - ((cnst909 + (C3511 * C3875)) * cnst4)) - cnst934;
    gz[35] += cnst0 * (C1446 + (zAB * C1588));
    const double C3940 = C3480 * cnst4;
    const double cnst941 =
        (-(((C2102 * C3847) * cnst2) + ((C4321 * C6887) * cnst155))) * de;
    const double cnst951 =
        ((-(((C3586 * C3847) * cnst2) + ((C6017 * C6486) * cnst39))) * p) *
        cnst4;
    const double C1471 =
        (C3940 - ((cnst941 + (C3555 * C3875)) * cnst4)) - cnst951;
    gz[17] += cnst0 * (C1471 + (zAB * C1654));
    const double C3883 = C1739 * cnst1;
    const double C4148 =
        C6560 - (((C4132 * C3851) * cnst2) + (C6455 * cnst410));
    const double C6491 = (C4148 * C3969) * cnst39;
    const double C2089 =
        C6554 - (((C2165 * C3851) * cnst2) + (C6455 * cnst379));
    const double C2090 = (C6530 - ((C2089 * C3845) * cnst2)) - (C6449 * C6491);
    const double C3867 = C2090 * p;
    const double C1572 = (C3883 - (C3875 * C3858)) - (C3867 * cnst4);
    const double cnst979 =
        ((-(((C4676 * C3851) * cnst2) + ((C4767 * C6487) * cnst39))) * C6487) *
        cnst39;
    const double C4575 = C6563 - (((C4589 * C3851) * cnst2) + cnst979);
    const double C4366 =
        ((C4132 - cnst410) * cnst2) -
        (((C4148 * C3851) * cnst2) + ((C4575 * C6487) * cnst39));
    const double C4362 =
        ((C4128 - cnst230) * cnst2) -
        (((C4321 * C3851) * cnst2) + ((C4571 * C6888) * cnst155));
    const double C6532 = (C4362 * C6446) * cnst110;
    const double C2166 = ((C2165 - cnst379) * cnst2) -
                         (((C2089 * C3851) * cnst2) + (C6455 * C6491));
    const double C3870 =
        ((C6532 - ((C2166 * C3845) * cnst2)) - ((C4366 * C6481) * cnst39)) * p;
    const double C1428 = (C3858 - ((C2090 * C3875) * cnst4)) - (C3870 * cnst4);
    const double res3 = cnst0 * (C1428 + (zAB * C1572));
    gx[35] += res3;
    gz[33] += res3;
    const double C3865 = C2058 * cnst4;
    const double C2135 = -(((C2089 * C3847) * cnst2) + (C6453 * C6491));
    const double C3869 = C2135 * p;
    const double C1638 = (C3882 - (C3875 * C3865)) - (C3869 * cnst4);
    const double C3871 =
        (-(((C2166 * C3847) * cnst2) + ((C4366 * C6486) * cnst39))) * p;
    const double C1455 = (C3865 - ((C2135 * C3875) * cnst4)) - (C3871 * cnst4);
    const double res4 = cnst0 * (C1455 + (zAB * C1638));
    gx[17] += res4;
    gz[15] += res4;
    const double C3197 = -(((C3150 * C3847) * cnst2) + (C6453 * cnst790));
    const double C667 = (C3948 - (C3873 * C3928)) - ((C3197 * p) * cnst4);
    const double C4297 =
        -(((C4148 * C3847) * cnst2) + ((C4575 * C6486) * cnst39));
    const double C6531 =
        ((-(((C4321 * C3847) * cnst2) + ((C4571 * C6887) * cnst155))) * C6446) *
        cnst110;
    const double C3868 =
        ((C6531 - ((C2135 * C3845) * cnst2)) - ((C4297 * C6481) * cnst39)) * p;
    const double C1548 =
        ((C1815 * cnst1) - ((C2298 * C3875) * cnst4)) - (C3868 * cnst4);
    const double res5 = cnst0 * (C1548 + (zAB * C667));
    gx[8] += res5;
    gz[6] += res5;
    const double res6 = cnst0 * (C1548 + (yAB * C1572));
    gx[32] += res6;
    gz[30] += res6;
    const double res7 = cnst0 * (C1548 + (xAB * C1638));
    gx[11] += res7;
    gz[9] += res7;
    const double C1906 =
        C6554 - (((C1952 * C3847) * cnst2) + (C6453 * cnst307));
    const double C4534 = -(((C4448 * C3847) * cnst2) + (C6453 * C6507));
    const double cnst1069 = (C4534 * C3969) * cnst39;
    const double C4103 =
        C6560 - (((C4087 * C3847) * cnst2) + (C6453 * cnst1069));
    const double C6489 = (C4103 * C3969) * cnst39;
    const double C1983 = -(((C1906 * C3851) * cnst2) + (C6455 * C6489));
    const double C3863 = C1983 * p;
    const double C1212 = (C3884 - (C3874 * C3865)) - (C3863 * cnst4);
    const double C3881 = C2089 * cnst1;
    const double C6555 = (C2089 - C6491) * cnst76;
    const double C3880 =
        ((C6555 - (((C2135 * C3847) * cnst2) + ((C4297 * C6486) * cnst39))) *
         p) *
        cnst4;
    const double C1029 = (C3881 - ((C2135 * C3874) * cnst4)) - C3880;
    const double res8 = cnst0 * (C1029 + (zAB * C1212));
    gx[16] += res8;
    gy[15] += res8;
    const double C3879 = C1906 * cnst1;
    const double C1404 = (C3879 - ((C1983 * C3875) * cnst4)) - C3880;
    const double res9 = cnst0 * (C1404 + (yAB * C1638));
    gx[14] += res9;
    gz[12] += res9;
    const double C1907 = (C6528 - ((C1906 * C3845) * cnst2)) - (C6449 * C6489);
    const double C3860 = C1907 * p;
    const double C1077 = (C3883 - (C3874 * C3855)) - (C3860 * cnst4);
    const double cnst1106 =
        ((-(((C4676 * C3847) * cnst2) + ((C4767 * C6486) * cnst39))) * C6486) *
        cnst39;
    const double C4520 = C6563 - (((C4534 * C3847) * cnst2) + cnst1106);
    const double cnst1116 =
        ((-(((C4103 * C3851) * cnst2) + ((C4520 * C6487) * cnst39))) * C6481) *
        cnst39;
    const double cnst1123 =
        ((-(((C4172 * C3851) * cnst2) + ((C4516 * C6888) * cnst155))) * C6446) *
        cnst110;
    const double C3862 =
        ((cnst1123 - ((C1983 * C3845) * cnst2)) - cnst1116) * p;
    const double C1122 =
        ((C1861 * cnst1) - ((C2298 * C3874) * cnst4)) - (C3862 * cnst4);
    const double res10 = cnst0 * (C1122 + (zAB * C1077));
    gx[7] += res10;
    gy[6] += res10;
    const double C2520 = -(((C2443 * C3851) * cnst2) + (C6455 * cnst609));
    const double C3892 = C2520 * p;
    const double C728 = (C3916 - (C3873 * C3897)) - (C3892 * cnst4);
    const double res11 = cnst0 * (C1122 + (yAB * C728));
    gx[31] += res11;
    gy[30] += res11;
    const double res12 = cnst0 * (C1122 + (xAB * C1212));
    gx[10] += res12;
    gy[9] += res12;
    const double C4190 =
        ((C4087 - cnst1069) * cnst2) -
        (((C4103 * C3847) * cnst2) + ((C4520 * C6486) * cnst39));
    const double C4186 =
        ((C4083 - cnst742) * cnst2) -
        (((C4172 * C3847) * cnst2) + ((C4516 * C6887) * cnst155));
    const double C6529 = (C4186 * C6446) * cnst110;
    const double C1953 = ((C1952 - cnst307) * cnst2) -
                         (((C1906 * C3847) * cnst2) + (C6453 * C6489));
    const double C3861 =
        ((C6529 - ((C1953 * C3845) * cnst2)) - ((C4190 * C6481) * cnst39)) * p;
    const double C927 = (C3855 - ((C1907 * C3874) * cnst4)) - (C3861 * cnst4);
    const double res13 = cnst0 * (C927 + (yAB * C1077));
    gx[4] += res13;
    gy[3] += res13;
    const double C3864 =
        (-(((C1953 * C3851) * cnst2) + ((C4190 * C6487) * cnst39))) * p;
    const double C978 = (C3865 - ((C1983 * C3874) * cnst4)) - (C3864 * cnst4);
    const double res14 = cnst0 * (C978 + (yAB * C1212));
    gx[13] += res14;
    gy[12] += res14;
    const double C5195 =
        ((C4968 - cnst151) * cnst2) -
        (((C4982 * C3851) * cnst2) + ((C5413 * C6487) * cnst39));
    const double C2879 = ((C2878 - cnst169) * cnst2) -
                         (((C2803 * C3851) * cnst2) + (C6455 * C6511));
    const double cnst1199 =
        ((-(((C2879 * C3845) * cnst2) + ((C5195 * C6481) * cnst39))) * p) *
        cnst4;
    const double C1437 = (C3897 - ((C2804 * C3875) * cnst4)) - cnst1199;
    const double res15 = cnst0 * (C1437 + (zAB * C1580));
    gy[35] += res15;
    gz[34] += res15;
    const double C3912 =
        ((C6532 - ((C2879 * C3847) * cnst2)) - ((C5195 * C6486) * cnst39)) * p;
    const double C1463 = (C3905 - ((C2848 * C3875) * cnst4)) - (C3912 * cnst4);
    const double res16 = cnst0 * (C1463 + (zAB * C1646));
    gy[17] += res16;
    gz[16] += res16;
    const double C6569 = (C2803 - C6511) * cnst76;
    const double cnst1220 =
        ((-(((C4982 * C3845) * cnst2) + ((C5413 * C6481) * cnst39))) * C6481) *
        cnst39;
    const double C3918 =
        ((C6569 - (((C2804 * C3845) * cnst2) + cnst1220)) * p) * cnst4;
    const double C1337 = (C3894 - ((C2520 * C3875) * cnst4)) - C3918;
    const double res17 = cnst0 * (C1337 + (xAB * C1580));
    gy[29] += res17;
    gz[28] += res17;
    const double C3907 = C2803 * cnst1;
    const double C585 = (C3907 - ((C2804 * C3873) * cnst4)) - C3918;
    const double res18 = cnst0 * (C585 + (zAB * C728));
    gy[33] += res18;
    gx[34] += res18;
    const double cnst1240 =
        ((-(((C5500 * C3845) * cnst2) + ((C5590 * C6481) * cnst39))) * C6481) *
        cnst39;
    const double C5317 = C6571 - (((C5303 * C3845) * cnst2) + cnst1240);
    const double C4845 =
        ((C4817 - cnst605) * cnst2) -
        (((C4831 * C3845) * cnst2) + ((C5317 * C6481) * cnst39));
    const double C4002 =
        ((C3967 - cnst591) * cnst2) -
        (((C3987 * C3845) * cnst2) + ((C4488 * C6885) * cnst155));
    const double C6522 = (C4002 * C6446) * cnst110;
    const double C2444 = ((C2460 - cnst573) * cnst2) -
                         (((C2443 * C3845) * cnst2) + (C6449 * cnst609));
    const double C3889 =
        ((C6522 - ((C2444 * C3847) * cnst2)) - ((C4845 * C6486) * cnst39)) * p;
    const double C461 = (C3893 - ((C2490 * C3873) * cnst4)) - (C3889 * cnst4);
    const double res19 = cnst0 * (C461 + (xAB * C1077));
    gy[0] += res19;
    gx[1] += res19;
    const double C3891 =
        (-(((C2444 * C3851) * cnst2) + ((C4845 * C6487) * cnst39))) * p;
    const double C485 = (C3897 - ((C2520 * C3873) * cnst4)) - (C3891 * cnst4);
    const double res20 = cnst0 * (C485 + (xAB * C728));
    gy[27] += res20;
    gx[28] += res20;
    const double cnst1290 =
        ((-(((C6320 * C3847) * cnst2) + ((C6410 * C6486) * cnst39))) * C6486) *
        cnst39;
    const double C6180 = C6575 - (((C6166 * C3847) * cnst2) + cnst1290);
    const double C5845 =
        ((C5747 - cnst96) * cnst2) -
        (((C5761 * C3847) * cnst2) + ((C6180 * C6486) * cnst39));
    const double C3377 = ((C3376 - cnst71) * cnst2) -
                         (((C3331 * C3847) * cnst2) + (C6453 * C6516));
    const double cnst1310 =
        ((-(((C3377 * C3845) * cnst2) + ((C5845 * C6481) * cnst39))) * p) *
        cnst4;
    const double C945 = (C3928 - ((C3332 * C3874) * cnst4)) - cnst1310;
    const double res21 = cnst0 * (C945 + (yAB * C1093));
    gz[4] += res21;
    gy[5] += res21;
    const double C3939 =
        ((C6529 - ((C3377 * C3851) * cnst2)) - ((C5845 * C6487) * cnst39)) * p;
    const double C994 = (C3940 - ((C3407 * C3874) * cnst4)) - (C3939 * cnst4);
    const double res22 = cnst0 * (C994 + (yAB * C1646));
    gz[13] += res22;
    gy[14] += res22;
    const double cnst1325 = (C3331 - C6516) * cnst76;
    const double cnst1332 =
        ((-(((C5761 * C3845) * cnst2) + ((C6180 * C6481) * cnst39))) * C6481) *
        cnst39;
    const double C3952 =
        ((cnst1325 - (((C3332 * C3845) * cnst2) + cnst1332)) * p) * cnst4;
    const double C895 = (C3929 - ((C3197 * C3874) * cnst4)) - C3952;
    const double res23 = cnst0 * (C895 + (xAB * C1093));
    gz[1] += res23;
    gy[2] += res23;
    const double C519 = (C3934 - ((C3332 * C3873) * cnst4)) - C3952;
    const double res24 = cnst0 * (C519 + (yAB * C667));
    gz[3] += res24;
    gx[5] += res24;
    const double cnst1352 =
        ((-(((C6320 * C3845) * cnst2) + ((C6410 * C6481) * cnst39))) * C6481) *
        cnst39;
    const double C6139 = C6575 - (((C6125 * C3845) * cnst2) + cnst1352);
    const double C5668 =
        ((C5640 - cnst786) * cnst2) -
        (((C5654 * C3845) * cnst2) + ((C6139 * C6481) * cnst39));
    const double C3151 = ((C3167 - cnst770) * cnst2) -
                         (((C3150 * C3845) * cnst2) + (C6449 * cnst790));
    const double cnst1372 =
        ((-(((C3151 * C3847) * cnst2) + ((C5668 * C6486) * cnst39))) * p) *
        cnst4;
    const double C469 = (C3928 - ((C3197 * C3873) * cnst4)) - cnst1372;
    const double res25 = cnst0 * (C469 + (xAB * C667));
    gz[0] += res25;
    gx[2] += res25;
    const double C3926 =
        ((C6522 - ((C3151 * C3851) * cnst2)) - ((C5668 * C6487) * cnst39)) * p;
    const double C493 = (C3932 - ((C3227 * C3873) * cnst4)) - (C3926 * cnst4);
    const double res26 = cnst0 * (C493 + (xAB * C1572));
    gz[27] += res26;
    gx[29] += res26;
    const double cnst1393 =
        ((C6539 - ((C4148 * C3845) * cnst2)) - ((C4575 * C6481) * cnst39)) *
        C6481;
    const double cnst1401 =
        ((-(((C4321 * C3845) * cnst2) + ((C4571 * C6885) * cnst155))) * C6446) *
        cnst110;
    const double C3859 =
        (((cnst1401 - ((C2090 * C3845) * cnst2)) - (cnst1393 * cnst39)) +
         C6555) *
        p;
    const double C576 =
        (C3881 - ((cnst909 + (C2090 * C3873)) * cnst4)) - (C3859 * cnst4);
    gx[33] += cnst0 * (C576 + (zAB * C720));
    const double cnst1411 = (C1906 - C6489) * cnst76;
    const double cnst1417 =
        ((C6538 - ((C4103 * C3845) * cnst2)) - ((C4520 * C6481) * cnst39)) *
        C6481;
    const double cnst1425 =
        ((-(((C4172 * C3845) * cnst2) + ((C4516 * C6885) * cnst155))) * C6446) *
        cnst110;
    const double C1830 =
        ((cnst1425 - ((C1907 * C3845) * cnst2)) - (cnst1417 * cnst39)) +
        cnst1411;
    const double C501 =
        (C3879 - ((cnst857 + (C1907 * C3873)) * cnst4)) - ((C1830 * p) * cnst4);
    gx[3] += cnst0 * (C501 + (yAB * C651));
    const double C1011 = -(((cnst909 + (C2804 * C3874)) + C3909) * cnst4);
    gy[34] += cnst0 * (C1011 + (zAB * C1154));
    const double C2788 =
        ((C6531 - ((C2848 * C3847) * cnst2)) - ((C5129 * C6486) * cnst39)) +
        C6569;
    const double C1037 =
        (C3907 - ((cnst941 + (C2848 * C3874)) * cnst4)) - ((C2788 * p) * cnst4);
    gy[16] += cnst0 * (C1037 + (zAB * C1220));
    const double cnst1454 =
        ((C6538 - ((C5761 * C3851) * cnst2)) - ((C6180 * C6487) * cnst39)) *
        C6481;
    const double cnst1459 =
        (cnst857 + (C3332 * C3875)) +
        ((-(((C3407 * C3845) * cnst2) + (cnst1454 * cnst39))) * p);
    const double C1371 = -(cnst1459 * cnst4);
    gz[5] += cnst0 * (C1371 + (yAB * C1519));
    const double cnst1469 =
        ((C6537 - ((C5654 * C3851) * cnst2)) - ((C6139 * C6487) * cnst39)) *
        C6486;
    const double cnst1474 =
        (cnst597 + (C3197 * C3875)) +
        ((-(((C3227 * C3847) * cnst2) + (cnst1469 * cnst39))) * p);
    const double C1321 = -(cnst1474 * cnst4);
    gz[2] += cnst0 * (C1321 + (xAB * C1519));
    const double cnst1476 = 0.5 * cnst0;
    const double cnst1477 = C1919 * de;
    const double C1372 =
        -(((cnst1477 + (C3331 * C3875)) + (C3407 * p)) * cnst4);
    const double C165 = C1420 + (zAB * C1372);
    const double cnst1484 = C1735 * de;
    const double C1297 =
        -(((cnst1484 + (C3150 * C3875)) + (C3227 * p)) * cnst4);
    const double C102 = C1345 + (zAB * C1297);
    gz[44] += (cnst1476 * C102) - (cnst1476 * C165);
    const double C603 = -(((cnst941 + (C2135 * C3873)) + C3868) * cnst4);
    gx[15] += cnst0 * (C603 + (zAB * C786));
    const double C552 = -(((cnst748 + (C1983 * C3873)) + C3862) * cnst4);
    gx[12] += cnst0 * (C552 + (yAB * C786));
    const double C427 =
        ((C1739 * cnst4) - ((cnst1484 + (C1721 * C3873)) * cnst4)) -
        ((C1722 * p) * cnst4);
    const double C63 = C453 + (yAB * C427);
    const double C502 = -(((cnst1477 + (C1906 * C3873)) + C3860) * cnst4);
    const double C1995 =
        ((C6636 - cnst292) * cnst2) -
        (((C1919 * C3847) * cnst2) + ((C4172 * C6887) * cnst155));
    const double cnst1522 = C1995 * de;
    const double C126 =
        (yAB * C502) - (((cnst1522 + (C1953 * C3873)) + C3861) * cnst4);
    gx[39] += (cnst1476 * C63) - (cnst1476 * C126);
    const double cnst1537 =
        ((-(((C4831 * C3851) * cnst2) + ((C5317 * C6487) * cnst39))) * C6486) *
        cnst39;
    const double cnst1544 =
        ((-(((C3987 * C3851) * cnst2) + ((C4488 * C6888) * cnst155))) * C6446) *
        cnst110;
    const double cnst1548 =
        (cnst778 + (C2520 * C3874)) +
        (((cnst1544 - ((C2520 * C3847) * cnst2)) - cnst1537) * p);
    const double C911 = -(cnst1548 * cnst4);
    gy[28] += cnst0 * (C911 + (xAB * C1154));
    const double C928 =
        ((C1952 * cnst4) - ((C1906 * C3874) * cnst4)) - ((C1953 * p) * cnst4);
    const double C107 = C927 + (xAB * C928);
    const double C436 =
        ((C2460 * cnst4) - ((C2443 * C3873) * cnst4)) - ((C2444 * p) * cnst4);
    const double C2445 =
        ((3 * (C2443 - cnst609)) * cnst76) -
        (((C2444 * C3845) * cnst2) + ((C4845 * C6481) * cnst39));
    const double C49 =
        (((3 * C3894) - ((C2444 * C3873) * cnst4)) - ((C2445 * p) * cnst4)) +
        (xAB * C436);
    const double res27 = (cnst1476 * C49) - (cnst1476 * C107);
    gy[36] += res27;
    gx[37] += res27;
    const double C937 =
        ((C2669 * cnst4) - ((cnst1477 + (C2624 * C3874)) * cnst4)) -
        ((C2670 * p) * cnst4);
    const double C114 = C936 + (xAB * C937);
    const double C862 = -(((cnst1484 + (C2443 * C3874)) + (C2490 * p)) * cnst4);
    const double C1717 =
        ((C6603 - cnst583) * cnst2) -
        (((C1735 * C3845) * cnst2) + ((C3987 * C6885) * cnst155));
    const double cnst1601 = C1717 * de;
    const double C51 =
        (xAB * C862) - (((cnst1601 + (C2444 * C3874)) + C3889) * cnst4);
    gy[37] += (cnst1476 * C51) - (cnst1476 * C114);
    const double C2013 = (3 * cnst1411) - (((C1953 * C3847) * cnst2) +
                                           ((C4190 * C6486) * cnst39));
    const double C128 =
        (((3 * C3879) - ((C1953 * C3874) * cnst4)) - ((C2013 * p) * cnst4)) +
        (yAB * C928);
    const double C70 = C461 + (yAB * C436);
    const double res28 = (cnst1476 * C70) - (cnst1476 * C128);
    gx[40] += res28;
    gy[39] += res28;
    const double C149 = C978 + (zAB * C928);
    const double C91 = C485 + (zAB * C436);
    const double res29 = (cnst1476 * C91) - (cnst1476 * C149);
    gx[43] += res29;
    gy[42] += res29;
    const double C1288 = -(((C2443 * C3875) + C3892) * cnst4);
    const double C53 = (xAB * C1288) - (((C2444 * C3875) + C3891) * cnst4);
    const double C946 =
        ((C3376 * cnst4) - ((C3331 * C3874) * cnst4)) - ((C3377 * p) * cnst4);
    const double C121 = C945 + (xAB * C946);
    const double res30 = (cnst1476 * C53) - (cnst1476 * C121);
    gz[37] += res30;
    gy[38] += res30;
    const double C95 = C1337 + (zAB * C1288);
    const double C163 = C994 + (zAB * C946);
    const double res31 = (cnst1476 * C95) - (cnst1476 * C163);
    gy[44] += res31;
    gz[43] += res31;
    const double C3436 = (3 * cnst1325) - (((C3377 * C3847) * cnst2) +
                                           ((C5845 * C6486) * cnst39));
    const double C142 =
        (((3 * C3934) - ((C3377 * C3874) * cnst4)) - ((C3436 * p) * cnst4)) +
        (yAB * C946);
    const double C79 = C895 + (yAB * C1288);
    const double res32 = (cnst1476 * C79) - (cnst1476 * C142);
    gz[40] += res32;
    gy[41] += res32;
    const double C1354 = -(((C1906 * C3875) + C3863) * cnst4);
    const double C119 = C519 + (xAB * C1354);
    const double C445 =
        ((C3167 * cnst4) - ((C3150 * C3873) * cnst4)) - ((C3151 * p) * cnst4);
    const double C3152 =
        ((3 * (C3150 - cnst790)) * cnst76) -
        (((C3151 * C3845) * cnst2) + ((C5668 * C6481) * cnst39));
    const double C56 =
        (((3 * C3929) - ((C3151 * C3873) * cnst4)) - ((C3152 * p) * cnst4)) +
        (xAB * C445);
    const double res33 = (cnst1476 * C56) - (cnst1476 * C119);
    gz[36] += res33;
    gx[38] += res33;
    const double C130 = (yAB * C1354) - (((C1953 * C3875) + C3864) * cnst4);
    const double C77 = C469 + (yAB * C445);
    const double res34 = (cnst1476 * C77) - (cnst1476 * C130);
    gz[39] += res34;
    gx[41] += res34;
    const double C151 = C1404 + (zAB * C1354);
    const double C98 = C493 + (zAB * C445);
    const double res35 = (cnst1476 * C98) - (cnst1476 * C151);
    gx[44] += res35;
    gz[42] += res35;
    const double C60 =
        (xAB * C1297) - (((cnst1601 + (C3151 * C3875)) + C3926) * cnst4);
    const double C123 = C1371 + (xAB * C1372);
    gz[38] += (cnst1476 * C60) - (cnst1476 * C123);
    const double C144 =
        (yAB * C1372) - (((cnst1522 + (C3377 * C3875)) + C3939) * cnst4);
    const double C81 = C1321 + (yAB * C1297);
    gz[41] += (cnst1476 * C81) - (cnst1476 * C144);
    const double C105 = C501 + (xAB * C502);
    const double C1723 =
        ((C6522 - ((C1722 * C3845) * cnst2)) - ((C4006 * C6481) * cnst39)) +
        ((3 * (C1721 - cnst363)) * cnst76);
    const double C426 =
        (((3 * C1721) * cnst1) - ((cnst1601 + (C1722 * C3873)) * cnst4)) -
        ((C1723 * p) * cnst4);
    const double C40 = C426 + (xAB * C427);
    gx[36] += (cnst1476 * C40) - (cnst1476 * C105);
    const double C72 = C887 + (yAB * C862);
    const double C2729 =
        ((C6529 - ((C2670 * C3847) * cnst2)) - ((C5023 * C6486) * cnst39)) +
        (3 * cnst618);
    const double C962 =
        (((3 * C2624) * cnst1) - ((cnst1522 + (C2670 * C3874)) * cnst4)) -
        ((C2729 * p) * cnst4);
    const double C135 = C962 + (yAB * C937);
    gy[40] += (cnst1476 * C72) - (cnst1476 * C135);
    const double C84 = C477 + (zAB * C427);
    const double C147 = C552 + (zAB * C502);
    gx[42] += (cnst1476 * C84) - (cnst1476 * C147);
    const double C156 = C986 + (zAB * C937);
    const double C93 = C911 + (zAB * C862);
    gy[43] += (cnst1476 * C93) - (cnst1476 * C156);
    const double cnst1766 = C2102 * de;
    const double C1447 =
        ((C3585 * cnst4) - ((cnst1766 + (C3510 * C3875)) * cnst4)) -
        ((C3586 * p) * cnst4);
    const double C2222 =
        ((C6661 - cnst390) * cnst2) -
        (((C2102 * C3851) * cnst2) + ((C4321 * C6888) * cnst155));
    const double cnst1783 = C2222 * de;
    const double C3672 =
        ((C6532 - ((C3586 * C3851) * cnst2)) - ((C6017 * C6487) * cnst39)) +
        (3 * C6573);
    const double C1495 =
        (((3 * C3510) * cnst1) - ((cnst1783 + (C3586 * C3875)) * cnst4)) -
        ((C3672 * p) * cnst4);
    gz[26] += ((-(0.5 * C102)) - (0.5 * C165)) + (C1495 + (zAB * C1447));
    const double C577 = -(((cnst1766 + (C2089 * C3873)) + C3867) * cnst4);
    gx[21] += ((-(0.5 * C63)) - (0.5 * C126)) + (C603 + (yAB * C577));
    const double C1012 = -(((cnst1766 + (C2803 * C3874)) + C3910) * cnst4);
    gy[22] += ((-(0.5 * C72)) - (0.5 * C135)) + (C1037 + (yAB * C1012));
    gx[24] += ((-(0.5 * C84)) - (0.5 * C147)) +
              ((zAB * C577) - (((cnst1783 + (C2166 * C3873)) + C3870) * cnst4));
    const double C1438 =
        ((C2878 * cnst4) - ((C2803 * C3875) * cnst4)) - ((C2879 * p) * cnst4);
    const double cnst1845 = ((3 * C6569) - (((C2879 * C3851) * cnst2) +
                                            ((C5195 * C6487) * cnst39))) *
                            p;
    const double C221 =
        (((3 * C3907) - ((C2879 * C3875) * cnst4)) - (cnst1845 * cnst4)) +
        (zAB * C1438);
    const double res36 = ((-(0.5 * C95)) - (0.5 * C163)) + C221;
    gy[26] += res36;
    gz[25] += res36;
    const double C1003 = -(((C2089 * C3874) + C3869) * cnst4);
    const double res37 =
        ((-(0.5 * C49)) - (0.5 * C107)) + (C585 + (xAB * C1003));
    gy[18] += res37;
    gx[19] += res37;
    gy[19] += ((-(0.5 * C51)) - (0.5 * C114)) + (C1011 + (xAB * C1012));
    const double res38 =
        ((-(0.5 * C70)) - (0.5 * C128)) + (C1029 + (yAB * C1003));
    gx[22] += res38;
    gy[21] += res38;
    const double res39 =
        ((-(0.5 * C53)) - (0.5 * C121)) + (C1437 + (xAB * C1438));
    gy[20] += res39;
    gz[19] += res39;
    const double res40 = ((-(0.5 * C91)) - (0.5 * C149)) +
                         ((zAB * C1003) - (((C2166 * C3874) + C3871) * cnst4));
    gy[24] += res40;
    gx[25] += res40;
    const double res41 =
        ((-(0.5 * C79)) - (0.5 * C142)) + (C1463 + (yAB * C1438));
    gz[22] += res41;
    gy[23] += res41;
    const double C1429 =
        ((C2165 * cnst4) - ((C2089 * C3875) * cnst4)) - ((C2166 * p) * cnst4);
    const double res42 =
        ((-(0.5 * C56)) - (0.5 * C119)) + (C1428 + (xAB * C1429));
    gz[18] += res42;
    gx[20] += res42;
    const double res43 =
        ((-(0.5 * C77)) - (0.5 * C130)) + (C1455 + (yAB * C1429));
    gz[21] += res43;
    gx[23] += res43;
    gz[20] += ((-(0.5 * C60)) - (0.5 * C123)) + (C1446 + (xAB * C1447));
    const double cnst1919 = ((3 * C6555) - (((C2166 * C3851) * cnst2) +
                                            ((C4366 * C6487) * cnst39))) *
                            p;
    const double C214 =
        (((3 * C3881) - ((C2166 * C3875) * cnst4)) - (cnst1919 * cnst4)) +
        (zAB * C1429);
    const double res44 = ((-(0.5 * C98)) - (0.5 * C151)) + C214;
    gz[24] += res44;
    gx[26] += res44;
    gz[23] += ((-(0.5 * C81)) - (0.5 * C144)) + (C1471 + (yAB * C1447));
    gx[18] += ((-(0.5 * C40)) - (0.5 * C105)) + (C576 + (xAB * C577));
    gy[25] +=
        ((-(0.5 * C93)) - (0.5 * C156)) +
        ((zAB * C1012) - (((cnst1783 + (C2879 * C3874)) + C3912) * cnst4));
}
