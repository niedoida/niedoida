/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void eri_gradient_2100_1(const double ae,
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
    const double C9036 = p + q;
    const double C10415 = C9036 * p;
    const double cnst1 = 1 / C10415;
    const double C9035 = p * q;
    const double cnst2 = 1 / p;
    const double cnst6 = 1 / q;
    const double C10407 =
        (((ae * yA) + (be * yB)) * cnst2) - (((ce * yC) + (de * yD)) * cnst6);
    const double C10430 = C10407 * C9035;
    const double C10408 = be * zAB;
    const double cnst10 = 1 / (C9035 * (std::sqrt(C9036)));
    const double C10416 = std::pow(Pi, 2.5);
    const double C10441 = 4 * C10416;
    const double xAB = xA - xB;
    const double C10413 = bs[1];
    const double zCD = zC - zD;
    const double xCD = xC - xD;
    const double yCD = yC - yD;
    const double cnst17 =
        -(((ce * de) * cnst6) * (((xCD * xCD) + (yCD * yCD)) + (zCD * zCD)));
    const double kcd = std::exp(cnst17);
    const double C10412 = ae * be;
    const double yAB = yA - yB;
    const double kab = std::exp(
        (-((C10412 * cnst2) * (((xAB * xAB) + (yAB * yAB)) + (zAB * zAB)))));
    const double C10465 = kcd * (kab * C10412);
    const double C10482 = C10413 * C10465;
    const double C10403 =
        (((ae * xA) + (be * xB)) * cnst2) - (((ce * xC) + (de * xD)) * cnst6);
    const double C10418 = bs[2];
    const double C10440 = kcd * (kab * C9035);
    const double C10483 = (C10418 * C10440) * ae;
    const double cnst36 =
        ((((xAB * C10482) * cnst2) + ((C10403 * C10483) * cnst1)) * C10441) *
        cnst10;
    const double C9060 = -cnst36;
    const double C10409 =
        (((ae * zA) + (be * zB)) * cnst2) - (((ce * zC) + (de * zD)) * cnst6);
    const double C10405 = 2 * p;
    const double cnst45 = 1 / (p * C10415);
    const double C10401 = ae * C9035;
    const double C10400 = be * xAB;
    const double cnst46 = 2 * ((C10416 * kab) * kcd);
    const double C9315 = (cnst46 * C10418) * cnst10;
    const double cnst50 = 1 / C9036;
    const double C10651 = C10403 * q;
    const double C10419 = bs[3];
    const double C9444 = (cnst46 * C10419) * cnst10;
    const double C9282 =
        -(((C9315 * C10400) * cnst2) + ((C9444 * C10651) * cnst50));
    const double cnst56 = (C9282 * C10401) * cnst45;
    const double C10436 = C10405 * cnst56;
    const double C9961 = -(((C9060 * C10408) * cnst2) + (C10409 * C10436));
    const double C10406 = be * yAB;
    const double C10411 = bs[0];
    const double C10480 = C10411 * C10465;
    const double C10481 = (C10413 * C10440) * ae;
    const double cnst67 =
        ((((xAB * C10480) * cnst2) + ((C10403 * C10481) * cnst1)) * C10441) *
        cnst10;
    const double C9059 = -cnst67;
    const double C9300 = (cnst46 * C10413) * cnst10;
    const double C10654 = (C9315 * q) * cnst50;
    const double C9055 = -(((C9300 * C10400) * cnst2) + (C10403 * C10654));
    const double cnst76 = (C9055 * C10401) * cnst45;
    const double C10429 = C10405 * cnst76;
    const double C9960 = -(((C9059 * C10408) * cnst2) + (C10409 * C10429));
    const double C8937 =
        -(((C9960 * C10406) * cnst2) + ((C9961 * C10430) * cnst1));
    const double cnst83 = 1 / C10405;
    const double C10479 = (C9060 - C10436) * cnst83;
    const double C10431 = C10409 * C9035;
    const double C10486 = C10419 * C10465;
    const double C10487 = ((bs[4]) * C10440) * ae;
    const double cnst90 =
        ((((xAB * C10486) * cnst2) + ((C10403 * C10487) * cnst1)) * C10441) *
        cnst10;
    const double C9448 = -cnst90;
    const double C10484 = C10418 * C10465;
    const double C10485 = (C10419 * C10440) * ae;
    const double cnst99 =
        ((((xAB * C10484) * cnst2) + ((C10403 * C10485) * cnst1)) * C10441) *
        cnst10;
    const double C9287 = -cnst99;
    const double cnst103 =
        (-(((C9287 * C10408) * cnst2) + ((C9448 * C10431) * cnst1))) * C10431;
    const double C9164 =
        C10479 - (((C9961 * C10408) * cnst2) + (cnst103 * cnst1));
    const double C10478 = (C9059 - C10429) * cnst83;
    const double C8587 =
        C10478 - (((C9960 * C10408) * cnst2) + ((C9961 * C10431) * cnst1));
    const double cnst118 =
        -(((C8587 * C10406) * cnst2) + ((C9164 * C10430) * cnst1));
    const double res0 = cnst0 * (cnst118 + (zAB * C8937));
    gx[5] += res0;
    gy[11] += res0;
    gz[2] += res0;
    const double cnst126 =
        ((((yAB * C10482) * cnst2) + ((C10407 * C10483) * cnst1)) * C10441) *
        cnst10;
    const double C9524 = -cnst126;
    const double C10652 = C10407 * q;
    const double C9796 =
        -(((C9315 * C10406) * cnst2) + ((C9444 * C10652) * cnst50));
    const double cnst133 = (C9796 * C10401) * cnst45;
    const double C10445 = C10405 * cnst133;
    const double C10489 = (C9524 - C10445) * cnst83;
    const double C10428 = C10403 * C9035;
    const double C9771 =
        -(((C9287 * C10406) * cnst2) + ((C9448 * C10430) * cnst1));
    const double C9507 = -(((C9060 * C10406) * cnst2) + (C10407 * C10436));
    const double cnst148 =
        (C10489 - (((C9507 * C10400) * cnst2) + ((C9771 * C10428) * cnst1))) *
        C10431;
    const double cnst156 =
        ((((yAB * C10480) * cnst2) + ((C10407 * C10481) * cnst1)) * C10441) *
        cnst10;
    const double C9523 = -cnst156;
    const double C9221 = -(((C9300 * C10406) * cnst2) + (C10407 * C10654));
    const double C10457 = (C9221 * C10401) * cnst45;
    const double C10444 = C10405 * C10457;
    const double C10488 = (C9523 - C10444) * cnst83;
    const double C9506 = -(((C9059 * C10406) * cnst2) + (C10407 * C10429));
    const double C8694 =
        C10488 - (((C9506 * C10400) * cnst2) + ((C9507 * C10428) * cnst1));
    const double cnst173 = -(((C8694 * C10408) * cnst2) + (cnst148 * cnst1));
    const double res1 = cnst0 * (cnst173 + (xAB * C8937));
    gy[9] += res1;
    gz[0] += res1;
    gx[3] += res1;
    const double C9104 =
        C10479 - (((C9507 * C10406) * cnst2) + ((C9771 * C10430) * cnst1));
    const double C8558 =
        C10478 - (((C9506 * C10406) * cnst2) + ((C9507 * C10430) * cnst1));
    const double cnst190 =
        -(((C8558 * C10408) * cnst2) + ((C9104 * C10431) * cnst1));
    const double res2 = cnst0 * (cnst190 + (yAB * C8937));
    gx[4] += res2;
    gz[1] += res2;
    gy[10] += res2;
    const double C9299 = (cnst46 * C10411) * cnst10;
    const double C10650 = (C9300 * q) * cnst50;
    const double cnst195 = ((C9299 * C10408) * cnst2) + (C10409 * C10650);
    const double cnst202 =
        ((((zAB * C10480) * cnst2) + ((C10409 * C10481) * cnst1)) * C10441) *
        cnst10;
    const double C9977 = -cnst202;
    const double C9253 = -(((C9300 * C10408) * cnst2) + (C10409 * C10654));
    const double C10459 = (C9253 * C10401) * cnst45;
    const double C10447 = C10405 * C10459;
    const double C10490 = (C9977 - C10447) * cnst83;
    const double C10037 = -(((C9524 * C10408) * cnst2) + (C10409 * C10445));
    const double C10036 = -(((C9523 * C10408) * cnst2) + (C10409 * C10444));
    const double C8882 =
        C10490 - (((C10036 * C10406) * cnst2) + ((C10037 * C10430) * cnst1));
    const double C8828 = cnst195 + C8882;
    const double cnst227 =
        ((((yAB * C10486) * cnst2) + ((C10407 * C10487) * cnst1)) * C10441) *
        cnst10;
    const double C9909 = -cnst227;
    const double cnst236 =
        ((((yAB * C10484) * cnst2) + ((C10407 * C10485) * cnst1)) * C10441) *
        cnst10;
    const double C9756 = -cnst236;
    const double cnst240 =
        (-(((C9756 * C10408) * cnst2) + ((C9909 * C10431) * cnst1))) * C10431;
    const double cnst246 =
        ((C10489 - (((C10037 * C10408) * cnst2) + (cnst240 * cnst1))) *
         C10430) *
        cnst1;
    const double C10661 = (C9300 - C10654) * cnst83;
    const double C10653 = C10409 * q;
    const double C9883 =
        -(((C9315 * C10408) * cnst2) + ((C9444 * C10653) * cnst50));
    const double C10433 =
        (C10661 - (((C9253 * C10408) * cnst2) + ((C9883 * C10653) * cnst50))) *
        C10401;
    const double C10455 = C10433 * cnst45;
    const double C10399 = ae * cnst2;
    const double C10425 = C10399 - 1;
    const double C10660 = (C9299 - C10650) * cnst83;
    const double C9252 = -cnst195;
    const double C8583 =
        C10660 - (((C9252 * C10408) * cnst2) + ((C9253 * C10653) * cnst50));
    const double C10454 = C10425 * C8583;
    const double C8750 =
        C10488 - (((C10036 * C10408) * cnst2) + ((C10037 * C10431) * cnst1));
    const double C8759 =
        ((C10454 - ((C8750 * C10406) * cnst2)) - C10455) - cnst246;
    gy[5] += cnst0 * (C8759 + (zAB * C8828));
    const double C8854 =
        C10490 - (((C9960 * C10400) * cnst2) + ((C9961 * C10428) * cnst1));
    const double C8642 = cnst195 + C8854;
    const double C8586 = ((C10454 - ((C8587 * C10400) * cnst2)) - C10455) -
                         ((C9164 * C10428) * cnst1);
    gx[11] += cnst0 * (C8586 + (zAB * C8642));
    const double cnst286 = ((C9299 * C10400) * cnst2) + (C10403 * C10650);
    const double C8963 = cnst286 + C8587;
    const double cnst291 = ((C9299 * C10406) * cnst2) + (C10407 * C10650);
    const double C9220 = -cnst291;
    const double cnst296 =
        ((C9220 * C10400) * cnst2) + ((C9221 * C10651) * cnst50);
    const double C8954 = cnst296 + cnst118;
    gz[10] += cnst0 * (C8954 + (yAB * C8963));
    const double C8988 = cnst291 + C8750;
    gz[3] += cnst0 * (C8954 + (xAB * C8988));
    const double C8615 = cnst291 + C8694;
    const double cnst303 =
        ((C9252 * C10406) * cnst2) + ((C9253 * C10652) * cnst50);
    const double C8632 = cnst303 + cnst173;
    gx[2] += cnst0 * (C8632 + (zAB * C8615));
    gx[10] += cnst0 * (C8632 + (yAB * C8642));
    const double C10432 =
        (C10661 - (((C9221 * C10406) * cnst2) + ((C9796 * C10652) * cnst50))) *
        C10401;
    const double C10453 = C10432 * cnst45;
    const double C8554 =
        C10660 - (((C9220 * C10406) * cnst2) + ((C9221 * C10652) * cnst50));
    const double C10452 = C10425 * C8554;
    const double C8557 = ((C10452 - ((C8558 * C10400) * cnst2)) - C10453) -
                         ((C9104 * C10428) * cnst1);
    gx[1] += cnst0 * (C8557 + (yAB * C8615));
    const double C8777 = cnst286 + C8558;
    const double cnst327 =
        ((C9252 * C10400) * cnst2) + ((C9253 * C10651) * cnst50);
    const double C8794 = cnst327 + cnst190;
    gy[2] += cnst0 * (C8794 + (zAB * C8777));
    gy[3] += cnst0 * (C8794 + (xAB * C8828));
    const double C8612 = -cnst296;
    const double C10469 = (C9444 * C10401) * cnst45;
    const double C10468 = C10425 * C9315;
    const double C9286 = ((C10468 - ((C9287 * C10400) * cnst2)) - C10469) -
                         ((C9448 * C10428) * cnst1);
    const double C10464 = C10399 * C10654;
    const double C10463 = C10425 * C9300;
    const double C9042 =
        ((C10463 - ((C9060 * C10400) * cnst2)) - C10464) - (C10403 * C10436);
    const double cnst348 =
        (((C10425 * C9055) - ((C9042 * C10400) * cnst2)) - cnst56) -
        ((C9286 * C10428) * cnst1);
    const double C9040 = cnst348 + C10479;
    const double cnst352 = (C9042 * C9035) * cnst1;
    const double C9054 = -cnst286;
    const double C10462 = C10399 * C10650;
    const double C10461 = C10425 * C9299;
    const double C9041 =
        ((C10461 - ((C9059 * C10400) * cnst2)) - C10462) - (C10403 * C10429);
    const double cnst364 =
        (((C10425 * C9054) - ((C9041 * C10400) * cnst2)) - cnst76) -
        (C10403 * cnst352);
    const double C8529 = cnst364 + C10478;
    const double C8538 =
        -(((C8529 * C10406) * cnst2) + ((C9040 * C10430) * cnst1));
    const double cnst368 = C8538 + C8612;
    gx[0] += cnst0 * (cnst368 + (xAB * C8615));
    const double cnst369 = 0.5 * cnst0;
    const double C4334 = cnst190 + (zAB * C8558);
    const double C8547 =
        -(((C8529 * C10408) * cnst2) + ((C9040 * C10431) * cnst1));
    const double C3368 = C8547 + (zAB * C8529);
    gx[14] += (cnst369 * C3368) - (cnst369 * C4334);
    const double C8639 = -cnst327;
    const double cnst380 = C8547 + C8639;
    gx[9] += cnst0 * (cnst380 + (xAB * C8642));
    const double C9801 = ((C10468 - ((C9756 * C10406) * cnst2)) - C10469) -
                         ((C9909 * C10430) * cnst1);
    const double C9583 =
        ((C10463 - ((C9524 * C10406) * cnst2)) - C10464) - (C10407 * C10445);
    const double cnst400 =
        (((C10425 * C9221) - ((C9583 * C10406) * cnst2)) - cnst133) -
        ((C9801 * C10430) * cnst1);
    const double C9567 = cnst400 + C10489;
    const double cnst404 = (C9583 * C9035) * cnst1;
    const double C9582 =
        ((C10461 - ((C9523 * C10406) * cnst2)) - C10462) - (C10407 * C10444);
    const double cnst415 =
        (((C10425 * C9220) - ((C9582 * C10406) * cnst2)) - C10457) -
        (C10407 * cnst404);
    const double C8722 = cnst415 + C10488;
    const double C8721 =
        -(((C8722 * C10400) * cnst2) + ((C9567 * C10428) * cnst1));
    const double cnst419 = C8721 + C8612;
    gy[1] += cnst0 * (cnst419 + (yAB * C8777));
    const double C3475 = cnst173 + (zAB * C8694);
    const double C8740 =
        -(((C8722 * C10408) * cnst2) + ((C9567 * C10431) * cnst1));
    const double C4441 = C8740 + (zAB * C8722);
    gy[14] += (cnst369 * C3475) - (cnst369 * C4441);
    const double C8665 = -cnst303;
    const double cnst430 = C8740 + C8665;
    gy[4] += cnst0 * (cnst430 + (yAB * C8828));
    const double cnst438 =
        ((((zAB * C10482) * cnst2) + ((C10409 * C10483) * cnst1)) * C10441) *
        cnst10;
    const double C9978 = -cnst438;
    const double C10475 = (C9883 * C10401) * cnst45;
    const double C10448 = C10405 * C10475;
    const double cnst445 =
        ((((zAB * C10486) * cnst2) + ((C10409 * C10487) * cnst1)) * C10441) *
        cnst10;
    const double cnst454 =
        ((((zAB * C10484) * cnst2) + ((C10409 * C10485) * cnst1)) * C10441) *
        cnst10;
    const double C10297 =
        ((C10468 - (((-cnst454) * C10408) * cnst2)) - C10469) -
        (((-cnst445) * C10431) * cnst1);
    const double C10096 =
        ((C10463 - ((C9978 * C10408) * cnst2)) - C10464) - (C10409 * C10448);
    const double cnst470 =
        (((C10425 * C9253) - ((C10096 * C10408) * cnst2)) - C10475) -
        ((C10297 * C10431) * cnst1);
    const double C10080 = cnst470 + ((C9978 - C10448) * cnst83);
    const double cnst474 = (C10096 * C9035) * cnst1;
    const double C10095 =
        ((C10461 - ((C9977 * C10408) * cnst2)) - C10462) - (C10409 * C10447);
    const double cnst485 =
        (((C10425 * C9252) - ((C10095 * C10408) * cnst2)) - C10459) -
        (C10409 * cnst474);
    const double C8910 = cnst485 + C10490;
    const double C8909 =
        -(((C8910 * C10400) * cnst2) + ((C10080 * C10428) * cnst1));
    const double cnst489 = C8909 + C8639;
    gz[11] += cnst0 * (cnst489 + (zAB * C8963));
    const double C8919 =
        -(((C8910 * C10406) * cnst2) + ((C10080 * C10430) * cnst1));
    const double cnst496 = C8919 + C8665;
    gz[5] += cnst0 * (cnst496 + (zAB * C8988));
    const double cnst498 = C8759 + C8583;
    gz[4] += cnst0 * ((cnst498 - C8554) + (yAB * C8988));
    const double C4548 = cnst498 + (zAB * C8882);
    const double cnst502 = C8586 + C8583;
    const double C3582 = cnst502 + (zAB * C8854);
    gz[14] += (cnst369 * C3582) - (cnst369 * C4548);
    const double C8525 =
        C10660 - (((C9054 * C10400) * cnst2) + ((C9055 * C10651) * cnst50));
    gz[9] += cnst0 * ((cnst502 - C8525) + (xAB * C8963));
    const double cnst511 = C8557 + C8554;
    gy[0] += cnst0 * ((cnst511 - C8525) + (xAB * C8777));
    gy[8] += ((-(0.5 * C3475)) - (0.5 * C4441)) +
             ((C8665 + cnst496) + (zAB * C8750));
    const double C3797 = C8721 + (xAB * C8722);
    const double C2831 = (C8612 + cnst368) + (xAB * C8694);
    gy[12] += (cnst369 * C2831) - (cnst369 * C3797);
    gx[8] += ((-(0.5 * C3368)) - (0.5 * C4334)) +
             ((C8639 + cnst489) + (zAB * C8587));
    const double C3904 = cnst190 + (xAB * C8882);
    const double C2938 = (C8639 + cnst380) + (xAB * C8854);
    gz[12] += (cnst369 * C2938) - (cnst369 * C3904);
    const double C3046 = C8538 + (yAB * C8529);
    const double C4012 = (C8612 + cnst419) + (yAB * C8558);
    gx[13] += (cnst369 * C3046) - (cnst369 * C4012);
    const double C3260 = cnst173 + (yAB * C8854);
    const double C4226 = (C8665 + cnst430) + (yAB * C8882);
    gz[13] += (cnst369 * C3260) - (cnst369 * C4226);
    const double cnst547 = ((C10454 - ((C8910 * C10408) * cnst2)) - C10455) -
                           ((C10080 * C10431) * cnst1);
    gz[8] +=
        ((-(0.5 * C3582)) - (0.5 * C4548)) +
        (((cnst547 + ((C10095 - cnst474) * cnst2)) + C8583) + (zAB * C8910));
    const double C3690 = cnst511 + (xAB * C8558);
    const double C10426 =
        (C10661 - (((C9055 * C10400) * cnst2) + ((C9282 * C10651) * cnst50))) *
        C10401;
    const double cnst569 =
        (((C10425 * C8525) - ((C8529 * C10400) * cnst2)) - (C10426 * cnst45)) -
        ((C9040 * C10428) * cnst1);
    const double C2725 =
        ((cnst569 + ((C9041 - cnst352) * cnst2)) + C8525) + (xAB * C8529);
    gx[12] += (cnst369 * C2725) - (cnst369 * C3690);
    gx[7] += ((-(0.5 * C3046)) - (0.5 * C4012)) + (cnst118 + (yAB * C8587));
    const double C3153 = cnst511 + (yAB * C8694);
    const double cnst588 = ((C10452 - ((C8722 * C10406) * cnst2)) - C10453) -
                           ((C9567 * C10430) * cnst1);
    const double C4119 =
        ((cnst588 + ((C9582 - cnst404) * cnst2)) + C8554) + (yAB * C8722);
    gy[13] += (cnst369 * C3153) - (cnst369 * C4119);
    gz[7] += ((-(0.5 * C3260)) - (0.5 * C4226)) + (C8919 + (yAB * C8910));
    gy[6] += ((-(0.5 * C2831)) - (0.5 * C3797)) + (cnst118 + (xAB * C8750));
    gz[6] += ((-(0.5 * C2938)) - (0.5 * C3904)) + (C8909 + (xAB * C8910));
    gy[7] += ((-(0.5 * C3153)) - (0.5 * C4119)) + (cnst498 + (yAB * C8750));
    gx[6] += ((-(0.5 * C2725)) - (0.5 * C3690)) + (cnst502 + (xAB * C8587));
}
