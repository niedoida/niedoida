/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2100_2(const double ae,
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
    const double p = ae + be;
    const double q = ce + de;
    const double C9046 = p + q;
    const double C10429 = C9046 * p;
    const double cnst1 = 1 / C10429;
    const double C9045 = p * q;
    const double cnst2 = 1 / p;
    const double cnst6 = 1 / q;
    const double C10417 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst6);
    const double C10448 = C10417 * C9045;
    const double C10418 = be * zAB;
    const double cnst10 = 1 / (C9045 * (std::sqrt(C9046)));
    const double C10432 = std::pow(Pi, 2.5);
    const double C10465 = 4 * C10432;
    const double xAB = xA - xB;
    const double C10427 = bs[1];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst17 =
        -(((ce * de) * cnst6) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst17);
    const double C10431 = ae * be;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C10431 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C10485 = kcd * (kab * C10431);
    const double C10497 = C10427 * C10485;
    const double C10413 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst6);
    const double C10434 = bs[2];
    const double C10411 = C9045 * be;
    const double C10484 = kcd * (kab * C10411);
    const double C10496 = C10434 * C10484;
    const double cnst36 =
        ((((C10413 * C10496) * cnst1) - ((xAB * C10497) * cnst2)) * C10465) *
        cnst10;
    const double C9070 = -cnst36;
    const double C10419 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst6);
    const double C10499 = C10434 * C10485;
    const double C10436 = bs[3];
    const double C10498 = C10436 * C10484;
    const double cnst51 =
        ((((C10413 * C10498) * cnst1) - ((xAB * C10499) * cnst2)) * C10465) *
        cnst10;
    const double C9297 = -cnst51;
    const double C10458 = (C9297 * C9045) * cnst1;
    const double C9190 = -(((C9070 * C10418) * cnst2) + (C10419 * C10458));
    const double C10416 = be * yAB;
    const double C10430 = bs[0];
    const double C10495 = C10430 * C10485;
    const double C10494 = C10427 * C10484;
    const double cnst62 =
        ((((C10413 * C10494) * cnst1) - ((xAB * C10495) * cnst2)) * C10465) *
        cnst10;
    const double C9069 = -cnst62;
    const double C10447 = (C9070 * C9045) * cnst1;
    const double C9189 = -(((C9069 * C10418) * cnst2) + (C10419 * C10447));
    const double C8678 =
        -(((C9189 * C10416) * cnst2) + ((C9190 * C10448) * cnst1));
    const double cnst71 = 1 / (2 * p);
    const double C10493 = (C9070 - C10458) * cnst71;
    const double C10449 = C10419 * C9045;
    const double C10501 = C10436 * C10485;
    const double C10500 = (bs[4]) * C10484;
    const double cnst78 =
        ((((C10413 * C10500) * cnst1) - ((xAB * C10501) * cnst2)) * C10465) *
        cnst10;
    const double C9458 = -cnst78;
    const double C9400 =
        -(((C9297 * C10418) * cnst2) + ((C9458 * C10449) * cnst1));
    const double C9174 =
        C10493 - (((C9190 * C10418) * cnst2) + ((C9400 * C10449) * cnst1));
    const double C10492 = (C9069 - C10447) * cnst71;
    const double C8597 =
        C10492 - (((C9189 * C10418) * cnst2) + ((C9190 * C10449) * cnst1));
    const double C8208 = (zAB * C8678) - (((C8597 * C10416) * cnst2) +
                                          ((C9174 * C10448) * cnst1));
    gx[5] += cnst0 * C8208;
    gz[3] += cnst0 * C8208;
    const double cnst105 =
        (-(((C9297 * C10416) * cnst2) + ((C9458 * C10448) * cnst1))) * C10448;
    const double C9130 = -(((C9070 * C10416) * cnst2) + (C10417 * C10458));
    const double C9114 =
        C10493 - (((C9130 * C10416) * cnst2) + (cnst105 * cnst1));
    const double C9129 = -(((C9069 * C10416) * cnst2) + (C10417 * C10447));
    const double cnst123 = (C9130 * C9045) * cnst1;
    const double C8568 =
        C10492 - (((C9129 * C10416) * cnst2) + (C10417 * cnst123));
    const double C7886 = (yAB * C8678) - (((C8568 * C10418) * cnst2) +
                                          ((C9114 * C10449) * cnst1));
    gx[4] += cnst0 * C7886;
    gy[3] += cnst0 * C7886;
    const double C10446 = C10413 * C9045;
    const double cnst135 =
        ((((C10417 * C10496) * cnst1) - ((yAB * C10497) * cnst2)) * C10465) *
        cnst10;
    const double C9534 = -cnst135;
    const double cnst144 =
        ((((C10417 * C10498) * cnst1) - ((yAB * C10499) * cnst2)) * C10465) *
        cnst10;
    const double C9766 = -cnst144;
    const double C10470 = (C9766 * C9045) * cnst1;
    const double C9652 = -(((C9534 * C10418) * cnst2) + (C10419 * C10470));
    const double C10410 = be * xAB;
    const double cnst155 =
        ((((C10417 * C10494) * cnst1) - ((yAB * C10495) * cnst2)) * C10465) *
        cnst10;
    const double C9533 = -cnst155;
    const double C10469 = (C9534 * C9045) * cnst1;
    const double C9651 = -(((C9533 * C10418) * cnst2) + (C10419 * C10469));
    const double C8813 =
        -(((C9651 * C10410) * cnst2) + ((C9652 * C10446) * cnst1));
    const double C10503 = (C9534 - C10470) * cnst71;
    const double cnst170 =
        ((((C10417 * C10500) * cnst1) - ((yAB * C10501) * cnst2)) * C10465) *
        cnst10;
    const double C9919 = -cnst170;
    const double cnst176 =
        (-(((C9766 * C10410) * cnst2) + ((C9919 * C10446) * cnst1))) * C10446;
    const double C9517 = -(((C9534 * C10410) * cnst2) + (C10413 * C10470));
    const double C9518 =
        C10503 - (((C9517 * C10410) * cnst2) + (cnst176 * cnst1));
    const double C10502 = (C9533 - C10469) * cnst71;
    const double C9516 = -(((C9533 * C10410) * cnst2) + (C10413 * C10469));
    const double cnst194 = (C9517 * C9045) * cnst1;
    const double C8704 =
        C10502 - (((C9516 * C10410) * cnst2) + (C10413 * cnst194));
    const double C6705 = (xAB * C8813) - (((C8704 * C10418) * cnst2) +
                                          ((C9518 * C10449) * cnst1));
    gy[9] += cnst0 * C6705;
    gx[10] += cnst0 * C6705;
    const double C9854 =
        -(((C9766 * C10418) * cnst2) + ((C9919 * C10449) * cnst1));
    const double C9636 =
        C10503 - (((C9652 * C10418) * cnst2) + ((C9854 * C10449) * cnst1));
    const double C8760 =
        C10502 - (((C9651 * C10418) * cnst2) + ((C9652 * C10449) * cnst1));
    const double C8759 =
        -(((C8760 * C10410) * cnst2) + ((C9636 * C10446) * cnst1));
    const double C7349 = C8759 + (zAB * C8813);
    gy[11] += cnst0 * C7349;
    gz[10] += cnst0 * C7349;
    const double cnst227 =
        ((((C10419 * C10494) * cnst1) - ((zAB * C10495) * cnst2)) * C10465) *
        cnst10;
    const double C9987 = -cnst227;
    const double cnst236 =
        ((((C10419 * C10496) * cnst1) - ((zAB * C10497) * cnst2)) * C10465) *
        cnst10;
    const double C9988 = -cnst236;
    const double C10473 = (C9988 * C9045) * cnst1;
    const double C10046 = -(((C9987 * C10416) * cnst2) + (C10417 * C10473));
    const double cnst249 =
        ((((C10419 * C10498) * cnst1) - ((zAB * C10499) * cnst2)) * C10465) *
        cnst10;
    const double C10220 = -cnst249;
    const double C10474 = (C10220 * C9045) * cnst1;
    const double C10047 = -(((C9988 * C10416) * cnst2) + (C10417 * C10474));
    const double cnst253 = (C10047 * C9045) * cnst1;
    const double C8947 = -(((C10046 * C10410) * cnst2) + (C10413 * cnst253));
    const double C10505 = (C9988 - C10474) * cnst71;
    const double cnst263 =
        ((((C10419 * C10500) * cnst1) - ((zAB * C10501) * cnst2)) * C10465) *
        cnst10;
    const double C10371 = -cnst263;
    const double cnst269 =
        (-(((C10220 * C10416) * cnst2) + ((C10371 * C10448) * cnst1))) * C10448;
    const double C10031 =
        C10505 - (((C10047 * C10416) * cnst2) + (cnst269 * cnst1));
    const double C10504 = (C9987 - C10473) * cnst71;
    const double C8892 =
        C10504 - (((C10046 * C10416) * cnst2) + (C10417 * cnst253));
    const double C8891 =
        -(((C8892 * C10410) * cnst2) + ((C10031 * C10446) * cnst1));
    const double C6168 = C8891 + (yAB * C8947);
    gz[1] += cnst0 * C6168;
    gy[2] += cnst0 * C6168;
    const double cnst289 =
        (-(((C10220 * C10410) * cnst2) + ((C10371 * C10446) * cnst1))) * C10446;
    const double C9971 = -(((C9988 * C10410) * cnst2) + (C10413 * C10474));
    const double C9972 =
        C10505 - (((C9971 * C10410) * cnst2) + (cnst289 * cnst1));
    const double C9970 = -(((C9987 * C10410) * cnst2) + (C10413 * C10473));
    const double cnst307 = (C9971 * C9045) * cnst1;
    const double C8864 =
        C10504 - (((C9970 * C10410) * cnst2) + (C10413 * cnst307));
    const double C8873 =
        -(((C8864 * C10416) * cnst2) + ((C9972 * C10448) * cnst1));
    const double C5846 = C8873 + (xAB * C8947);
    gz[0] += cnst0 * C5846;
    gx[2] += cnst0 * C5846;
    const double cnst315 = 1 / (p * C10429);
    const double cnst316 = 2 * ((C10432 * kab) * kcd);
    const double C9310 = (cnst316 * C10427) * cnst10;
    const double C10461 = (C9310 * be) * cnst2;
    const double cnst319 = 1 / C9046;
    const double C9325 = (cnst316 * C10434) * cnst10;
    const double C10668 = (C9325 * q) * cnst319;
    const double C9263 = -((zAB * C10461) + (C10419 * C10668));
    const double C10480 = (C9263 * C10411) * cnst315;
    const double C9309 = (cnst316 * C10430) * cnst10;
    const double C10459 = (C9309 * be) * cnst2;
    const double C10664 = (C9310 * q) * cnst319;
    const double C10456 =
        ((-((zAB * C10459) + (C10419 * C10664))) * be) * cnst2;
    const double C8652 = ((C10456 - ((C9189 * C10410) * cnst2)) - C10480) -
                         ((C9190 * C10446) * cnst1);
    const double C10675 = (C9310 - C10668) * cnst71;
    const double C10667 = C10419 * q;
    const double C9454 = (cnst316 * C10436) * cnst10;
    const double C10467 = (C9325 * be) * cnst2;
    const double C9893 = -((zAB * C10467) + ((C9454 * C10667) * cnst319));
    const double C10471 = (C9263 * be) * cnst2;
    const double C10478 =
        ((C10675 - ((zAB * C10471) + ((C9893 * C10667) * cnst319))) * C10411) *
        cnst315;
    const double C10674 = (C9309 - C10664) * cnst71;
    const double C8593 =
        C10674 - ((zAB * C10456) + ((C9263 * C10667) * cnst319));
    const double C10452 = (C8593 * be) * cnst2;
    const double C8596 = ((C10452 - ((C8597 * C10410) * cnst2)) - C10478) -
                         ((C9174 * C10446) * cnst1);
    const double C7242 = C8596 + (zAB * C8652);
    gx[11] += cnst0 * C7242;
    gz[9] += cnst0 * C7242;
    const double C10665 = C10413 * q;
    const double cnst355 = (xAB * C10456) + ((C9263 * C10665) * cnst319);
    const double C10489 = (C9893 * C10411) * cnst315;
    const double C9709 = ((C10471 - ((C9652 * C10416) * cnst2)) - C10489) -
                         ((C9854 * C10448) * cnst1);
    const double C8838 = ((C10456 - ((C9651 * C10416) * cnst2)) - C10480) -
                         ((C9652 * C10448) * cnst1);
    const double C7027 =
        (cnst355 - (((C8838 * C10410) * cnst2) + ((C9709 * C10446) * cnst1))) +
        (yAB * C8813);
    gy[10] += cnst0 * C7027;
    const double C8769 = ((C10452 - ((C8760 * C10416) * cnst2)) - C10478) -
                         ((C9636 * C10448) * cnst1);
    const double C8315 = C8769 + (zAB * C8838);
    gy[5] += cnst0 * C8315;
    gz[4] += cnst0 * C8315;
    const double C9231 = -((yAB * C10461) + (C10417 * C10668));
    const double C10454 =
        ((-((yAB * C10459) + (C10417 * C10664))) * be) * cnst2;
    const double cnst391 = (xAB * C10454) + ((C9231 * C10665) * cnst319);
    const double C10486 = (C9454 * C10411) * cnst315;
    const double C10307 = ((C10467 - ((C10220 * C10418) * cnst2)) - C10486) -
                          ((C10371 * C10449) * cnst1);
    const double C10483 = (C9325 * C10411) * cnst315;
    const double C10106 =
        ((C10461 - ((C9988 * C10418) * cnst2)) - C10483) - (C10419 * C10474);
    const double cnst408 =
        (-(((C10106 * C10416) * cnst2) + ((C10307 * C10448) * cnst1))) * C10446;
    const double C10482 = (C9310 * C10411) * cnst315;
    const double C10105 =
        ((C10459 - ((C9987 * C10418) * cnst2)) - C10482) - (C10419 * C10473);
    const double cnst418 = (C10106 * C9045) * cnst1;
    const double C8998 = -(((C10105 * C10416) * cnst2) + (C10417 * cnst418));
    const double C6490 =
        (cnst391 - (((C8998 * C10410) * cnst2) + (cnst408 * cnst1))) +
        (zAB * C8947);
    gz[2] += cnst0 * C6490;
    const double C10479 = (C9231 * C10411) * cnst315;
    const double C8625 =
        ((C10454 - ((C9129 * C10410) * cnst2)) - C10479) - (C10413 * cnst123);
    const double C10666 = C10417 * q;
    const double C9806 = -((yAB * C10467) + ((C9454 * C10666) * cnst319));
    const double cnst440 = (C9231 * be) * cnst2;
    const double C10477 =
        ((C10675 - ((yAB * cnst440) + ((C9806 * C10666) * cnst319))) * C10411) *
        cnst315;
    const double C8564 =
        C10674 - ((yAB * C10454) + ((C9231 * C10666) * cnst319));
    const double C10450 = (C8564 * be) * cnst2;
    const double C8567 = ((C10450 - ((C8568 * C10410) * cnst2)) - C10477) -
                         ((C9114 * C10446) * cnst1);
    const double C5954 = C8567 + (yAB * C8625);
    gx[1] += cnst0 * C5954;
    gy[0] += cnst0 * C5954;
    const double cnst451 = 0.5 * cnst0;
    const double C3914 = C8891 + (xAB * C8892);
    const double cnst453 = cnst451 * C3914;
    const double C8863 =
        ((C9970 - cnst307) * cnst2) -
        (((C8864 * C10410) * cnst2) + ((C9972 * C10446) * cnst1));
    const double C2948 = C8863 + (xAB * C8864);
    const double cnst462 = cnst451 * C2948;
    gz[12] += cnst462 - cnst453;
    gx[14] += cnst462 - cnst453;
    const double C8901 =
        ((C10046 - cnst253) * cnst2) -
        (((C8892 * C10416) * cnst2) + ((C10031 * C10448) * cnst1));
    const double C4236 = C8901 + (yAB * C8892);
    const double cnst471 = cnst451 * C4236;
    const double C3270 = C8873 + (yAB * C8864);
    const double cnst473 = cnst451 * C3270;
    gz[13] += cnst473 - cnst471;
    gy[14] += cnst473 - cnst471;
    const double cnst478 = (yAB * C10456) + ((C9263 * C10666) * cnst319);
    const double C8675 = -cnst478;
    const double cnst484 =
        (-(((C9190 * C10416) * cnst2) + ((C9400 * C10448) * cnst1))) * C10446;
    const double cnst491 =
        ((-((yAB * C10471) + ((C9893 * C10666) * cnst319))) * C10411) * cnst315;
    const double C8642 =
        ((((C8675 * be) * cnst2) - ((C8678 * C10410) * cnst2)) - cnst491) -
        (cnst484 * cnst1);
    gx[3] += cnst0 * ((C8642 - C8675) + (xAB * C8678));
    const double C9296 = ((C10467 - ((C9297 * C10410) * cnst2)) - C10486) -
                         ((C9458 * C10446) * cnst1);
    const double C9292 = -((xAB * C10467) + ((C9454 * C10665) * cnst319));
    const double C9065 = -((xAB * C10461) + (C10413 * C10668));
    const double cnst518 = (C9065 * be) * cnst2;
    const double C9052 =
        ((C10461 - ((C9070 * C10410) * cnst2)) - C10483) - (C10413 * C10458);
    const double cnst528 = ((cnst518 - ((C9052 * C10410) * cnst2)) -
                            ((C9292 * C10411) * cnst315)) -
                           ((C9296 * C10446) * cnst1);
    const double C9050 = cnst528 + C10493;
    const double cnst532 = (C9052 * C9045) * cnst1;
    const double cnst540 =
        ((-((xAB * C10459) + (C10413 * C10664))) * be) * cnst2;
    const double C9051 =
        ((C10459 - ((C9069 * C10410) * cnst2)) - C10482) - (C10413 * C10447);
    const double cnst550 = ((cnst540 - ((C9051 * C10410) * cnst2)) -
                            ((C9065 * C10411) * cnst315)) -
                           (C10413 * cnst532);
    const double C8539 = cnst550 + C10492;
    const double C5632 =
        (cnst391 - (((C8539 * C10416) * cnst2) + ((C9050 * C10448) * cnst1))) +
        (xAB * C8625);
    gx[0] += cnst0 * C5632;
    const double C6598 =
        (cnst355 - (((C8539 * C10418) * cnst2) + ((C9050 * C10449) * cnst1))) +
        (xAB * C8652);
    gx[9] += cnst0 * C6598;
    const double C9592 =
        ((C10459 - ((C9533 * C10416) * cnst2)) - C10482) - (C10417 * C10469);
    const double C9593 =
        ((C10461 - ((C9534 * C10416) * cnst2)) - C10483) - (C10417 * C10470);
    const double cnst575 = (C9593 * C9045) * cnst1;
    const double C9811 = ((C10467 - ((C9766 * C10416) * cnst2)) - C10486) -
                         ((C9919 * C10448) * cnst1);
    const double cnst593 = ((cnst440 - ((C9593 * C10416) * cnst2)) -
                            ((C9806 * C10411) * cnst315)) -
                           ((C9811 * C10448) * cnst1);
    const double C9577 = cnst593 + C10503;
    const double C8732 = (((C10454 - ((C9592 * C10416) * cnst2)) - C10479) -
                          (C10417 * cnst575)) +
                         C10502;
    const double C6061 =
        (cnst391 - (((C8732 * C10410) * cnst2) + ((C9577 * C10446) * cnst1))) +
        (yAB * (-(((C9592 * C10410) * cnst2) + (C10413 * cnst575))));
    gy[1] += cnst0 * C6061;
    const double C7993 =
        (cnst478 - (((C8732 * C10418) * cnst2) + ((C9577 * C10449) * cnst1))) +
        (yAB * C8838);
    gy[4] += cnst0 * C7993;
    const double C8577 =
        ((C9129 - cnst123) * cnst2) -
        (((C8568 * C10416) * cnst2) + ((C9114 * C10448) * cnst1));
    const double C4022 = C8577 + (yAB * C8568);
    const double cnst621 = cnst451 * C4022;
    const double C8703 =
        ((C9516 - cnst194) * cnst2) -
        (((C8704 * C10410) * cnst2) + ((C9518 * C10446) * cnst1));
    const double cnst630 = 0.5 * (C8703 + (xAB * C8704));
    const double cnst631 = cnst0 * cnst630;
    gx[13] += cnst631 - cnst621;
    gy[12] += cnst631 - cnst621;
    const double cnst643 = ((C10471 - ((C10106 * C10418) * cnst2)) - C10489) -
                           ((C10307 * C10449) * cnst1);
    const double C10090 = cnst643 + C10505;
    const double C8920 = (((C10456 - ((C10105 * C10418) * cnst2)) - C10480) -
                          (C10419 * cnst418)) +
                         C10504;
    const double C8919 =
        -(((C8920 * C10410) * cnst2) + ((C10090 * C10446) * cnst1));
    const double C7456 =
        (cnst355 + C8919) +
        (zAB * (-(((C10105 * C10410) * cnst2) + (C10413 * cnst418))));
    gz[11] += cnst0 * C7456;
    const double C8929 =
        -(((C8920 * C10416) * cnst2) + ((C10090 * C10448) * cnst1));
    gz[5] += cnst0 * ((C8929 - C8675) + (zAB * C8998));
    const double C4773 = C8759 + (xAB * C8760);
    const double cnst666 = (-cnst630) - (0.5 * C4022);
    gy[6] += cnst666 + C4773;
    gx[7] += C4773 + cnst666;
    const double C4880 = C8919 + (xAB * C8920);
    const double cnst671 = (-(0.5 * C2948)) - (0.5 * C3914);
    gz[6] += cnst671 + C4880;
    gx[8] += cnst671 + C4880;
    const double C5202 = C8929 + (yAB * C8920);
    const double cnst676 = (-(0.5 * C3270)) - (0.5 * C4236);
    gz[7] += cnst676 + C5202;
    gy[8] += cnst676 + C5202;
    const double C8910 = ((C10450 - ((C8892 * C10418) * cnst2)) - C10477) -
                         ((C10031 * C10449) * cnst1);
    const double C4558 = (C8910 - C8564) + (zAB * C8892);
    const double C8535 =
        C10674 - ((xAB * cnst540) + ((C9065 * C10665) * cnst319));
    const double C10475 =
        ((C10675 - ((xAB * cnst518) + ((C9292 * C10665) * cnst319))) * C10411) *
        cnst315;
    const double C10443 = (C8535 * be) * cnst2;
    const double C8882 = ((C10443 - ((C8864 * C10418) * cnst2)) - C10475) -
                         ((C9972 * C10449) * cnst1);
    const double C3592 = (C8882 - C8535) + (zAB * C8864);
    gz[14] += (cnst451 * C3592) - (cnst451 * C4558);
    const double cnst712 = ((C10452 - ((C8920 * C10418) * cnst2)) - C10478) -
                           ((C10090 * C10449) * cnst1);
    gz[8] +=
        ((-(0.5 * C3592)) - (0.5 * C4558)) +
        (((cnst712 + ((C10105 - cnst418) * cnst2)) - C8593) + (zAB * C8920));
    const double C3700 = (C8567 - C8564) + (xAB * C8568);
    const double cnst730 = ((C10443 - ((C8539 * C10410) * cnst2)) - C10475) -
                           ((C9050 * C10446) * cnst1);
    const double C2735 =
        ((cnst730 + ((C9051 - cnst532) * cnst2)) - C8535) + (xAB * C8539);
    gx[12] += (cnst451 * C2735) - (cnst451 * C3700);
    const double C8713 = ((C10443 - ((C8704 * C10416) * cnst2)) - C10475) -
                         ((C9518 * C10448) * cnst1);
    const double C3163 = (C8713 - C8535) + (yAB * C8704);
    const double cnst751 = ((C10450 - ((C8732 * C10416) * cnst2)) - C10477) -
                           ((C9577 * C10448) * cnst1);
    const double C4129 =
        ((cnst751 + ((C9592 - cnst575) * cnst2)) - C8564) + (yAB * C8732);
    gy[13] += (cnst451 * C3163) - (cnst451 * C4129);
    gy[7] +=
        ((-(0.5 * C3163)) - (0.5 * C4129)) + ((C8769 - C8593) + (yAB * C8760));
    gx[6] +=
        ((-(0.5 * C2735)) - (0.5 * C3700)) + ((C8596 - C8593) + (xAB * C8597));
}
