/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_33(double ae,
                         double be,
                         double cc,
                         double xAB,
                         double yAB,
                         double zAB,
                         double* const gx,
                         double* const gy,
                         double* const gz,
                         std::size_t matrix_size,
                         std::size_t Ai,
                         std::size_t Bi)
{
    const double C33028 = ae + be;
    const double C33030 = Pi / C33028;
    const double C33031 = std::sqrt(C33030);
    const double C33034 = std::pow(C33028, 2);
    const double C33033 = be * xAB;
    const double C33037 = 2. * C33028;
    const double C33036 = std::pow(C33033, 2);
    const double C33039 = C33031 / C33037;
    const double C33038 = C33031 * C33036;
    const double C33040 = C33038 / C33034;
    const double C33041 = C33040 + C33039;
    const double C33047 = ae * xAB;
    const double C33046 = C33041 * C33033;
    const double C33045 = 2. * C33034;
    const double C33044 = C33031 * C33033;
    const double C33049 = C33046 / C33028;
    const double C33048 = -2. * C33044;
    const double C33050 = C33048 / C33045;
    const double C33051 = C33050 - C33049;
    const double C33058 = C33041 * C33047;
    const double C33057 = 3. * C33041;
    const double C33056 = C33051 * C33047;
    const double C33061 = C33058 / C33028;
    const double C33060 = C33057 / C33037;
    const double C33059 = C33056 / C33028;
    const double C33063 = C33061 + C33050;
    const double C33062 = C33059 + C33060;
    const double C33066 = ae * yAB;
    const double C33070 = ae * zAB;
    const double C33076 = be * yAB;
    const double C33081 = std::pow(C33076, 2);
    const double C33080 = C33031 * C33076;
    const double C33083 = C33031 * C33081;
    const double C33082 = -2. * C33080;
    const double C33085 = C33083 / C33034;
    const double C33084 = C33082 / C33045;
    const double C33086 = C33085 + C33039;
    const double C33089 = C33086 * C33066;
    const double C33088 = 3. * C33086;
    const double C33087 = C33086 * C33076;
    const double C33092 = C33089 / C33028;
    const double C33091 = C33088 / C33037;
    const double C33090 = C33087 / C33028;
    const double C33094 = C33092 + C33084;
    const double C33093 = C33084 - C33090;
    const double C33095 = C33093 * C33066;
    const double C33096 = C33095 / C33028;
    const double C33097 = C33096 + C33091;
    const double C33102 = be * zAB;
    const double C33106 = std::pow(C33102, 2);
    const double C33105 = C33031 * C33102;
    const double C33108 = C33031 * C33106;
    const double C33107 = -2. * C33105;
    const double C33110 = C33108 / C33034;
    const double C33109 = C33107 / C33045;
    const double C33111 = C33110 + C33039;
    const double C33114 = C33111 * C33070;
    const double C33113 = 3. * C33111;
    const double C33112 = C33111 * C33102;
    const double C33117 = C33114 / C33028;
    const double C33116 = C33113 / C33037;
    const double C33115 = C33112 / C33028;
    const double C33119 = C33117 + C33109;
    const double C33118 = C33109 - C33115;
    const double C33120 = C33118 * C33070;
    const double C33121 = C33120 / C33028;
    const double C33122 = C33121 + C33116;
    const double C33129 = C33047 * C33044;
    const double C33130 = C33129 / C33034;
    const double C33131 = C33039 - C33130;
    const double C33133 = C33066 * C33080;
    const double C33134 = C33133 / C33034;
    const double C33135 = C33039 - C33134;
    const double C33139 = C33070 * C33105;
    const double C33140 = C33139 / C33034;
    const double C33141 = C33039 - C33140;
    const double C33181 = 2 * C33141;
    const double C33180 = C33105 / C33028;
    const double C33179 = C33141 * C33070;
    const double C33178 = 2 * C33135;
    const double C33177 = C33080 / C33028;
    const double C33176 = C33135 * C33066;
    const double C33175 = C33044 / C33028;
    const double C33174 = C33131 * C33047;
    const double C33173 = 2 * C33131;
    const double C33172 = C33119 * C33070;
    const double C33171 = 3 * C33119;
    const double C33170 = C33122 * C33070;
    const double C33169 = std::pow(C33102, 2);
    const double C33168 = C33094 * C33066;
    const double C33167 = 3 * C33094;
    const double C33166 = C33097 * C33066;
    const double C33165 = std::pow(C33076, 2);
    const double C33164 = std::pow(C33047, 2);
    const double C33163 = C33031 * C33047;
    const double C33162 = C33031 * C33070;
    const double C33161 = std::pow(C33070, 2);
    const double C33160 = C33031 * C33066;
    const double C33159 = std::pow(C33066, 2);
    const double C33158 = C33047 * C33044;
    const double C33157 = C33063 * C33047;
    const double C33156 = 3. * C33041;
    const double C33155 = ae * xAB;
    const double C33154 = 2. * C33034;
    const double C33153 = C33031 * C33033;
    const double C33152 = 2. * C33028;
    const double C33151 = be * xAB;
    const double C33205 = C33181 + C33111;
    const double C33204 = C33178 + C33086;
    const double C33203 = C33179 / C33028;
    const double C33202 = C33176 / C33028;
    const double C33201 = C33174 / C33028;
    const double C33200 = C33172 / C33028;
    const double C33199 = C33171 + C33118;
    const double C33198 = C33170 / C33028;
    const double C33197 = C33031 * C33169;
    const double C33196 = C33168 / C33028;
    const double C33195 = C33167 + C33093;
    const double C33194 = C33166 / C33028;
    const double C33193 = C33031 * C33165;
    const double C33192 = C33031 * C33164;
    const double C33191 = C33163 / C33028;
    const double C33190 = C33162 / C33028;
    const double C33189 = C33031 * C33161;
    const double C33188 = C33160 / C33028;
    const double C33187 = C33031 * C33159;
    const double C33186 = C33158 / C33034;
    const double C33185 = C33157 / C33028;
    const double C33184 = C33156 / C33037;
    const double C33183 = -2. * C33153;
    const double C33182 = C33031 / C33152;
    const double C33219 = C33205 / C33037;
    const double C33218 = C33204 / C33037;
    const double C33217 = C33190 - C33180;
    const double C33216 = C33188 - C33177;
    const double C33215 = C33191 - C33175;
    const double C33214 = C33199 / C33037;
    const double C33213 = C33197 / C33034;
    const double C33212 = C33195 / C33037;
    const double C33211 = C33193 / C33034;
    const double C33210 = C33192 / C33034;
    const double C33209 = C33189 / C33034;
    const double C33208 = C33187 / C33034;
    const double C33207 = C33039 - C33186;
    const double C33206 = C33183 / C33154;
    const double C33232 = C33200 + C33219;
    const double C33231 = C33196 + C33218;
    const double C33230 = C33217 / C33037;
    const double C33229 = C33216 / C33037;
    const double C33228 = C33215 / C33037;
    const double C33227 = C33198 + C33214;
    const double C33226 = C33213 + C33039;
    const double C33225 = C33194 + C33212;
    const double C33224 = C33211 + C33039;
    const double C33223 = C33210 + C33039;
    const double C33222 = C33209 + C33039;
    const double C33221 = C33208 + C33039;
    const double C33220 = 2 * C33207;
    const double C33236 = C33203 + C33230;
    const double C33235 = C33202 + C33229;
    const double C33234 = C33201 + C33228;
    const double C33233 = C33220 + C33041;
    const double C33237 = C33233 / C33037;
    const double C33238 = C33185 + C33237;
    const double C31398 = std::sqrt(Pi / (ae + be));
    const double C31399 = -(std::sqrt(Pi / C33028) * C33151) / C33028;
    const double C31400 =
        (C33031 * std::pow(C33151, 2)) / std::pow(C33028, 2) + C33182;
    const double C31401 =
        C33206 -
        (((C33031 * std::pow(C33033, 2)) / C33034 + C33182) * C33033) / C33028;
    const double C31402 =
        ((C33206 - (C33041 * C33033) / C33028) * C33155) / C33028 + C33184;
    const double C31403 = (C33041 * C33155) / C33028 + C33206;
    const double C31404 =
        (((C33051 * C33047) / C33028 + C33184) * C33047) / C33028 +
        (3 * ((C33041 * C33047) / C33028 + C33050) + C33051) / C33037;
    const double C31407 = -(C33031 * be * yAB) / C33028;
    const double C31408 =
        (((C33062 * C33047) / C33028 + (3 * C33063 + C33051) / C33037) *
         C33047) /
            C33028 +
        (3 * C33238 + 2 * C33062) / C33037;
    const double C31409 = -(C33031 * be * zAB) / C33028;
    const double C31734 = (C33221 * C33066) / C33028 + (2. * C33160) / C33045;
    const double C31831 = (C33222 * C33070) / C33028 + (2. * C33162) / C33045;
    const double C31944 =
        (-2. * C33031 * C33076) / C33045 - (C33224 * C33076) / C33028;
    const double C31946 = (C33223 * C33047) / C33028 + (2. * C33163) / C33045;
    const double C32080 =
        (C33225 * C33066) / C33028 +
        (3 * (C33196 +
              (2 * (C33039 - (C33066 * C33080) / C33034) + C33086) / C33037) +
         2 * C33097) /
            C33037;
    const double C32304 =
        (-2. * C33031 * C33102) / C33045 - (C33226 * C33102) / C33028;
    const double C32371 =
        (C33227 * C33070) / C33028 +
        (3 * (C33200 +
              (2 * (C33039 - (C33070 * C33105) / C33034) + C33111) / C33037) +
         2 * C33122) /
            C33037;
    const double C32595 =
        ((C33185 + (C33173 + C33041) / C33037) * C33047) / C33028 +
        (2 * C33234 + 2 * C33063) / C33037;
    const double C32666 =
        (C33235 * C33066) / C33028 + (C33221 + C33178) / C33037;
    const double C32752 =
        (C33236 * C33070) / C33028 + (C33222 + C33181) / C33037;
    const double C32834 =
        (C33231 * C33066) / C33028 + (2 * C33235 + 2 * C33094) / C33037;
    const double C32887 =
        (C33234 * C33047) / C33028 + (C33223 + C33173) / C33037;
    const double C32937 =
        (C33232 * C33070) / C33028 + (2 * C33236 + 2 * C33119) / C33037;
    const double C31426 = ae * C31409;
    const double C31425 = ae * C31407;
    const double C31424 = be * zAB;
    const double C31423 = be * yAB;
    const double C31422 = std::pow(ae, 2);
    const double C31421 = ae * C31404;
    const double C31420 = ae * C31403;
    const double C31419 = ae * C31402;
    const double C31418 = ae * C31400;
    const double C31417 = ae * C31401;
    const double C31416 = ae * xAB;
    const double C31415 = be * C31399;
    const double C31414 = be * C31400;
    const double C31413 = be * xAB;
    const double C31412 = ae * C31399;
    const double C31411 = ae + be;
    const double C31410 = be * C31398;
    const double C31446 = 2 * C31426;
    const double C31445 = 2 * C31425;
    const double C31444 = std::pow(C31413, 2);
    const double C31443 = C31413 / C31411;
    const double C31442 = std::pow(C31411, 2);
    const double C31441 = C31424 / C31411;
    const double C31440 = Pi / C31411;
    const double C31439 = C31423 / C31411;
    const double C31438 = 2 * C31421;
    const double C31437 = 2 * C31420;
    const double C31436 = 4. * C31412;
    const double C31435 = 2 * C31419;
    const double C31434 = 2 * C31418;
    const double C31433 = 2 * C31417;
    const double C31432 = 2 * C31415;
    const double C31431 = 2 * C31412;
    const double C31430 = 2 * C31414;
    const double C31429 = C31412 * C31413;
    const double C31428 = 2. * C31411;
    const double C31427 = 2 * C31410;
    const double C31457 = 2. * C31442;
    const double C31456 = std::pow(C31443, 2);
    const double C31455 = std::pow(C31441, 2);
    const double C31454 = be * C31431;
    const double C31453 = std::sqrt(C31440);
    const double C31452 = 1 / C31428;
    const double C31451 = std::pow(C31439, 2);
    const double C31450 = C31436 / C31428;
    const double C31449 = C31431 - C31432;
    const double C31448 = 2 * C31429;
    const double C31447 = -C31427;
    const double C31467 = C31453 / C31428;
    const double C31466 = C31453 * C31444;
    const double C31465 = C31456 + C31452;
    const double C31464 = C31453 * C31413;
    const double C31463 = C31455 + C31452;
    const double C31462 = 4 * C31454;
    const double C31461 = C31451 + C31452;
    const double C31460 = C31449 / C31428;
    const double C31459 = C31448 / C31411;
    const double C31458 = C31447 / C31428;
    const double C31476 = C31416 * C31464;
    const double C31475 = -2. * C31464;
    const double C31474 = C31466 / C31442;
    const double C31473 = C31422 * C31465;
    const double C31472 = ae * C31464;
    const double C31471 = C31422 * C31463;
    const double C31470 = -C31462;
    const double C31469 = C31422 * C31461;
    const double C31468 = C31458 - C31459;
    const double C31490 = C31476 / C31442;
    const double C31489 = C31475 / C31411;
    const double C31488 = C31475 / C31457;
    const double C31487 = C31474 + C31467;
    const double C31486 = 2 * C31473;
    const double C31485 = -2 * C31472;
    const double C31484 = 2 * C31471;
    const double C31483 = be * C31468;
    const double C31482 = C31470 / C31428;
    const double C31481 = ae * C31468;
    const double C31480 = 2 * C31469;
    const double C31479 = C31468 * C31416;
    const double C31478 = C31468 * C31413;
    const double C31477 = 2 * C31468;
    const double C31506 = C31467 - C31490;
    const double C31505 = C31487 * C31416;
    const double C31504 = 3. * C31487;
    const double C31503 = C31487 * C31413;
    const double C31502 = ae * C31487;
    const double C31501 = ae - C31486;
    const double C31500 = be * C31485;
    const double C31499 = ae - C31484;
    const double C31498 = 4 * C31483;
    const double C31497 = C31481 * C31413;
    const double C31496 = 2 * C31481;
    const double C31495 = ae - C31480;
    const double C31494 = C31479 / C31411;
    const double C31493 = C31477 + C31434;
    const double C31492 = C31478 / C31411;
    const double C31491 = C31477 - C31430;
    const double C31523 = 2 * C31506;
    const double C31522 = be * C31506;
    const double C31521 = C31505 / C31411;
    const double C31520 = C31504 / C31428;
    const double C31519 = C31503 / C31411;
    const double C31518 = 2 * C31502;
    const double C31517 = C31501 * C31453;
    const double C31516 = C31500 / C31442;
    const double C31515 = C31499 * C31453;
    const double C31514 = C31496 - C31498;
    const double C31513 = 2 * C31497;
    const double C31512 = be * C31496;
    const double C31511 = C31495 * C31453;
    const double C31510 = C31494 + C31450;
    const double C31509 = C31493 / C31428;
    const double C31508 = C31460 - C31492;
    const double C31507 = C31491 / C31428;
    const double C31539 = C31523 + C31487;
    const double C31538 = C31522 * ae;
    const double C31537 = C31521 + C31488;
    const double C31536 = C31488 - C31519;
    const double C31535 = C31518 - C31453;
    const double C31534 = C31517 / C31428;
    const double C31533 = C31517 * C31413;
    const double C31532 = ae * C31508;
    const double C31531 = be * C31508;
    const double C31530 = C31514 / C31428;
    const double C31529 = C31513 / C31411;
    const double C31528 = 6 * C31512;
    const double C31527 = 2 * C31510;
    const double C31526 = C31508 * C31416;
    const double C31525 = 3 * C31508;
    const double C31524 = C31508 * C31413;
    const double C31556 = C31539 / C31428;
    const double C31555 = C31537 * C31416;
    const double C31554 = 2 * C31538;
    const double C31553 = 3 * C31537;
    const double C31552 = be * C31537;
    const double C31551 = C31536 * C31416;
    const double C31550 = ae * C31536;
    const double C31549 = C31535 * be;
    const double C31548 = C31533 / C31411;
    const double C31547 = 4 * C31532;
    const double C31546 = 4 * C31531;
    const double C31545 = C31482 - C31529;
    const double C31544 = -C31528;
    const double C31543 = C31527 + C31508;
    const double C31542 = C31526 / C31411;
    const double C31541 = C31525 + C31433;
    const double C31540 = C31524 / C31411;
    const double C31573 = C31555 / C31411;
    const double C31572 = C31554 / C31411;
    const double C31571 = C31553 + C31536;
    const double C31570 = C31552 * ae;
    const double C31569 = C31551 / C31411;
    const double C31568 = 2 * C31550;
    const double C31567 = C31549 / C31411;
    const double C31566 = C31516 - C31548;
    const double C31565 = 2 * C31545;
    const double C31564 = be * C31545;
    const double C31563 = C31545 * C31413;
    const double C31562 = ae * C31545;
    const double C31561 = C31544 / C31428;
    const double C31560 = C31543 + C31437;
    const double C31559 = C31542 + C31509;
    const double C31558 = C31541 / C31428;
    const double C31557 = C31507 - C31540;
    const double C31592 = C31573 + C31556;
    const double C31591 = C31566 * C31416;
    const double C31590 = C31571 / C31428;
    const double C31589 = 2 * C31570;
    const double C31588 = C31569 + C31520;
    const double C31587 = C31568 - C31489;
    const double C31586 = C31566 * C31413;
    const double C31585 = C31566 / C31411;
    const double C31584 = C31565 + C31547;
    const double C31583 = ae * C31557;
    const double C31582 = C31565 - C31546;
    const double C31581 = 6 * C31564;
    const double C31580 = 2 * C31562;
    const double C31579 = C31563 / C31411;
    const double C31578 = C31562 * C31413;
    const double C31577 = C31560 / C31428;
    const double C31576 = C31559 * C31416;
    const double C31575 = 3 * C31559;
    const double C31574 = C31557 * C31416;
    const double C31609 = 2 * C31588;
    const double C31608 = 3 * C31592;
    const double C31607 = be * C31592;
    const double C31606 = C31591 / C31411;
    const double C31605 = C31588 * C31416;
    const double C31604 = be * C31588;
    const double C31603 = C31587 * be;
    const double C31602 = C31586 / C31411;
    const double C31601 = C31584 / C31428;
    const double C31600 = 4 * C31583;
    const double C31599 = C31582 / C31428;
    const double C31598 = C31580 - C31581;
    const double C31597 = C31530 - C31579;
    const double C31596 = 2 * C31578;
    const double C31595 = C31576 / C31411;
    const double C31594 = C31575 + C31557;
    const double C31593 = C31574 / C31411;
    const double C31626 = C31608 + C31609;
    const double C31625 = 2 * C31607;
    const double C31624 = C31606 + C31534;
    const double C31623 = C31605 / C31411;
    const double C31622 = C31604 * ae;
    const double C31621 = C31603 / C31411;
    const double C31620 = C31534 - C31602;
    const double C31619 = C31597 * C31416;
    const double C31618 = 3 * C31597;
    const double C31617 = ae * C31597;
    const double C31616 = C31597 * C31413;
    const double C31615 = C31598 / C31428;
    const double C31614 = be * C31597;
    const double C31613 = C31596 / C31411;
    const double C31612 = C31595 + C31577;
    const double C31611 = C31594 + C31435;
    const double C31610 = C31593 + C31558;
    const double C31642 = C31626 / C31428;
    const double C31641 = C31625 - C31487;
    const double C31640 = C31624 + C31572;
    const double C31639 = C31623 + C31590;
    const double C31638 = 2 * C31622;
    const double C31637 = C31620 + C31567;
    const double C31636 = C31619 / C31411;
    const double C31635 = C31618 + C31600;
    const double C31634 = 6 * C31617;
    const double C31633 = C31616 / C31411;
    const double C31632 = 6 * C31614;
    const double C31631 = C31561 - C31613;
    const double C31630 = 2 * C31610;
    const double C31629 = 3 * C31612;
    const double C31628 = C31611 / C31428;
    const double C31627 = C31610 * C31416;
    const double C31657 = C31639 * C31416;
    const double C31656 = C31641 * ae;
    const double C31655 = 2 * C31640;
    const double C31654 = be * C31639;
    const double C31653 = C31637 * C31416;
    const double C31652 = C31638 / C31411;
    const double C31651 = 3 * C31637;
    const double C31650 = C31637 * C31413;
    const double C31649 = C31636 + C31601;
    const double C31648 = C31635 / C31428;
    const double C31647 = C31599 - C31633;
    const double C31646 = C31631 * C31413;
    const double C31645 = 2 * C31631;
    const double C31644 = C31629 + C31630;
    const double C31643 = C31627 / C31411;
    const double C31671 = C31657 / C31411;
    const double C31670 = C31656 / C31411;
    const double C31669 = C31655 + C31637;
    const double C31668 = 2 * C31654;
    const double C31667 = C31653 + C31566;
    const double C31666 = C31651 / C31428;
    const double C31665 = C31650 / C31411;
    const double C31664 = C31647 * C31416;
    const double C31663 = C31645 + C31634;
    const double C31662 = ae * C31647;
    const double C31661 = C31646 / C31411;
    const double C31660 = C31645 - C31632;
    const double C31659 = C31644 + C31438;
    const double C31658 = C31643 + C31628;
    const double C31683 = C31671 + C31642;
    const double C31682 = C31669 / C31428;
    const double C31681 = C31668 - C31536;
    const double C31680 = C31667 + C31589;
    const double C31679 = C31585 - C31665;
    const double C31678 = C31664 / C31411;
    const double C31677 = C31663 / C31428;
    const double C31676 = 6 * C31662;
    const double C31675 = C31615 - C31661;
    const double C31674 = C31660 / C31428;
    const double C31673 = C31659 / C31428;
    const double C31672 = C31658 * C31416;
    const double C31693 = be * C31683;
    const double C31692 = C31416 * C31680;
    const double C31691 = C31681 * ae;
    const double C31690 = 3 * C31680;
    const double C31689 = C31679 + C31621;
    const double C31688 = C31678 + C31648;
    const double C31687 = C31675 * C31416;
    const double C31686 = 3 * C31675;
    const double C31685 = C31675 * C31413;
    const double C31684 = C31672 / C31411;
    const double C31702 = 2 * C31693;
    const double C31701 = C31692 / C31442;
    const double C31700 = C31691 / C31411;
    const double C31699 = C31690 / C31411;
    const double C31698 = C31689 * C31416;
    const double C31697 = C31687 / C31411;
    const double C31696 = C31686 + C31676;
    const double C31695 = C31685 / C31411;
    const double C31694 = C31684 + C31673;
    const double C31709 = C31702 - C31609;
    const double C31708 = C31701 + C31682;
    const double C31707 = C31699 + C31689;
    const double C31706 = C31698 / C31411;
    const double C31705 = C31697 + C31677;
    const double C31704 = C31696 / C31428;
    const double C31703 = C31674 - C31695;
    const double C31714 = C31709 * ae;
    const double C31713 = C31708 + C31670;
    const double C31712 = C31707 / C31428;
    const double C31711 = C31706 + C31666;
    const double C31710 = C31703 * C31416;
    const double C31718 = C31714 / C31411;
    const double C31717 = 3 * C31713;
    const double C31716 = C31711 + C31652;
    const double C31715 = C31710 / C31411;
    const double C31721 = 2 * C31716;
    const double C31720 = C31716 * C31416;
    const double C31719 = C31715 + C31704;
    const double C31723 = C31717 + C31721;
    const double C31722 = C31720 / C31411;
    const double C31725 = C31723 / C31428;
    const double C31724 = C31722 + C31712;
    const double C31726 = C31724 + C31700;
    const double C31727 = C31726 * C31416;
    const double C31728 = C31727 / C31411;
    const double C31729 = C31728 + C31725;
    const double C31730 = C31729 + C31718;
    const double C31745 = ae * C31445;
    const double C31744 = C31425 * C31423;
    const double C31743 = be * C33031;
    const double C31742 = be * C31445;
    const double C31741 = ae * C33221;
    const double C31740 = ae * C33188;
    const double C31739 = ae * C33031;
    const double C31738 = C31511 / C31428;
    const double C31737 = ae * yAB;
    const double C31756 = 4. * C31745;
    const double C31755 = 2 * C31744;
    const double C31754 = 2 * C31743;
    const double C31753 = 4 * C31742;
    const double C31752 = 2 * C31741;
    const double C31751 = 2 * C31740;
    const double C31750 = 2. * C31739;
    const double C31749 = C31425 * C31737;
    const double C31748 = std::pow(C31737, 2);
    const double C31747 = C31453 * C31737;
    const double C31746 = C31511 * C31737;
    const double C31767 = C31756 / C31428;
    const double C31766 = C31755 / C31411;
    const double C31765 = -C31754;
    const double C31764 = -C31753;
    const double C31763 = C31445 + C31751;
    const double C31762 = C31750 / C31428;
    const double C31761 = 2 * C31749;
    const double C31760 = 2. * C31747;
    const double C31759 = C31453 * C31748;
    const double C31758 = be * C31747;
    const double C31757 = C31746 / C31411;
    const double C31775 = C31765 / C31428;
    const double C31774 = C31764 / C31428;
    const double C31773 = C31763 / C31428;
    const double C31772 = C31761 / C31411;
    const double C31771 = C31760 / C31411;
    const double C31770 = C31760 / C31457;
    const double C31769 = C31759 / C31442;
    const double C31768 = 2 * C31758;
    const double C31779 = C31775 - C31766;
    const double C31778 = C31772 + C31762;
    const double C31777 = C31769 + C31467;
    const double C31776 = ae * C31768;
    const double C31785 = ae * C31779;
    const double C31784 = 2 * C31778;
    const double C31783 = C31778 * C31737;
    const double C31782 = C31777 * C31737;
    const double C31781 = be * C31777;
    const double C31780 = C31776 / C31442;
    const double C31793 = C31785 * C31737;
    const double C31792 = 2 * C31785;
    const double C31791 = C31785 * C31423;
    const double C31790 = C31784 + C31752;
    const double C31789 = C31783 / C31411;
    const double C31788 = C31782 / C31411;
    const double C31787 = 2 * C31781;
    const double C31786 = C31757 + C31780;
    const double C31801 = 2 * C31793;
    const double C31800 = ae * C31792;
    const double C31799 = 2 * C31791;
    const double C31798 = C31790 / C31428;
    const double C31797 = C31789 + C31773;
    const double C31796 = C31788 + C31770;
    const double C31795 = C31787 - C31453;
    const double C31794 = C31786 * C31737;
    const double C31808 = C31801 / C31411;
    const double C31807 = 6. * C31800;
    const double C31806 = C31799 / C31411;
    const double C31805 = C31797 * C31737;
    const double C31804 = be * C31796;
    const double C31803 = C31795 * ae;
    const double C31802 = C31794 / C31411;
    const double C31815 = C31808 + C31767;
    const double C31814 = C31807 / C31428;
    const double C31813 = C31774 - C31806;
    const double C31812 = C31805 / C31411;
    const double C31811 = 2 * C31804;
    const double C31810 = C31803 / C31411;
    const double C31809 = C31802 + C31738;
    const double C31819 = ae * C31813;
    const double C31818 = C31812 + C31798;
    const double C31817 = C31811 - C31771;
    const double C31816 = C31809 + C31810;
    const double C31822 = C31819 * C31737;
    const double C31821 = C31817 * ae;
    const double C31820 = C31816 * C31737;
    const double C31824 = 2 * C31822;
    const double C31823 = C31820 + C31786;
    const double C31826 = C31824 / C31411;
    const double C31825 = C31823 + C31821;
    const double C31827 = C31826 + C31814;
    const double C31842 = ae * C31446;
    const double C31841 = C31426 * C31424;
    const double C31840 = be * C33031;
    const double C31839 = be * C31446;
    const double C31838 = ae * C33222;
    const double C31837 = ae * C33190;
    const double C31836 = ae * C33031;
    const double C31835 = C31515 / C31428;
    const double C31834 = ae * zAB;
    const double C31853 = 4. * C31842;
    const double C31852 = 2 * C31841;
    const double C31851 = 2 * C31840;
    const double C31850 = 4 * C31839;
    const double C31849 = 2 * C31838;
    const double C31848 = 2 * C31837;
    const double C31847 = 2. * C31836;
    const double C31846 = C31426 * C31834;
    const double C31845 = std::pow(C31834, 2);
    const double C31844 = C31453 * C31834;
    const double C31843 = C31515 * C31834;
    const double C31864 = C31853 / C31428;
    const double C31863 = C31852 / C31411;
    const double C31862 = -C31851;
    const double C31861 = -C31850;
    const double C31860 = C31446 + C31848;
    const double C31859 = C31847 / C31428;
    const double C31858 = 2 * C31846;
    const double C31857 = 2. * C31844;
    const double C31856 = C31453 * C31845;
    const double C31855 = be * C31844;
    const double C31854 = C31843 / C31411;
    const double C31872 = C31862 / C31428;
    const double C31871 = C31861 / C31428;
    const double C31870 = C31860 / C31428;
    const double C31869 = C31858 / C31411;
    const double C31868 = C31857 / C31411;
    const double C31867 = C31857 / C31457;
    const double C31866 = C31856 / C31442;
    const double C31865 = 2 * C31855;
    const double C31876 = C31872 - C31863;
    const double C31875 = C31869 + C31859;
    const double C31874 = C31866 + C31467;
    const double C31873 = ae * C31865;
    const double C31882 = ae * C31876;
    const double C31881 = 2 * C31875;
    const double C31880 = C31875 * C31834;
    const double C31879 = C31874 * C31834;
    const double C31878 = be * C31874;
    const double C31877 = C31873 / C31442;
    const double C31890 = C31882 * C31834;
    const double C31889 = 2 * C31882;
    const double C31888 = C31882 * C31424;
    const double C31887 = C31881 + C31849;
    const double C31886 = C31880 / C31411;
    const double C31885 = C31879 / C31411;
    const double C31884 = 2 * C31878;
    const double C31883 = C31854 + C31877;
    const double C31898 = 2 * C31890;
    const double C31897 = ae * C31889;
    const double C31896 = 2 * C31888;
    const double C31895 = C31887 / C31428;
    const double C31894 = C31886 + C31870;
    const double C31893 = C31885 + C31867;
    const double C31892 = C31884 - C31453;
    const double C31891 = C31883 * C31834;
    const double C31905 = C31898 / C31411;
    const double C31904 = 6. * C31897;
    const double C31903 = C31896 / C31411;
    const double C31902 = C31894 * C31834;
    const double C31901 = be * C31893;
    const double C31900 = C31892 * ae;
    const double C31899 = C31891 / C31411;
    const double C31912 = C31905 + C31864;
    const double C31911 = C31904 / C31428;
    const double C31910 = C31871 - C31903;
    const double C31909 = C31902 / C31411;
    const double C31908 = 2 * C31901;
    const double C31907 = C31900 / C31411;
    const double C31906 = C31899 + C31835;
    const double C31916 = ae * C31910;
    const double C31915 = C31909 + C31895;
    const double C31914 = C31908 - C31868;
    const double C31913 = C31906 + C31907;
    const double C31919 = C31916 * C31834;
    const double C31918 = C31914 * ae;
    const double C31917 = C31913 * C31834;
    const double C31921 = 2 * C31919;
    const double C31920 = C31917 + C31883;
    const double C31923 = C31921 / C31411;
    const double C31922 = C31920 + C31918;
    const double C31924 = C31923 + C31911;
    const double C31966 = C31819 * C31423;
    const double C31965 = be * C31792;
    const double C31964 = std::pow(C31416, 2);
    const double C31963 = C31453 * C31416;
    const double C31962 = C31517 * C31416;
    const double C31961 = C31779 * C31423;
    const double C31960 = be * C31407;
    const double C31959 = be * C33224;
    const double C31958 = 2 * C31779;
    const double C31957 = ae * C31431;
    const double C31956 = C31481 * C31416;
    const double C31955 = ae * C31496;
    const double C31954 = C31562 * C31416;
    const double C31953 = std::pow(C31423, 2);
    const double C31952 = C31511 * C31423;
    const double C31951 = C31453 * C31423;
    const double C31950 = ae * C33223;
    const double C31949 = ae * C33191;
    const double C31948 = ae * C31398;
    const double C31947 = C31412 * C31416;
    const double C31987 = 2 * C31966;
    const double C31986 = 6 * C31965;
    const double C31985 = 2. * C31963;
    const double C31984 = C31453 * C31964;
    const double C31983 = be * C31963;
    const double C31982 = C31962 / C31411;
    const double C31981 = C31961 / C31411;
    const double C31980 = 2 * C31960;
    const double C31979 = 2 * C31959;
    const double C31978 = 4. * C31957;
    const double C31977 = 2 * C31956;
    const double C31976 = 6. * C31955;
    const double C31975 = 2 * C31954;
    const double C31974 = -2. * C31951;
    const double C31973 = C31453 * C31953;
    const double C31972 = C31952 / C31411;
    const double C31971 = ae * C31951;
    const double C31970 = 2 * C31950;
    const double C31969 = 2 * C31949;
    const double C31968 = 2. * C31948;
    const double C31967 = 2 * C31947;
    const double C32006 = C31987 / C31411;
    const double C32005 = -C31986;
    const double C32004 = C31985 / C31411;
    const double C32003 = C31985 / C31457;
    const double C32002 = C31984 / C31442;
    const double C32001 = 2 * C31983;
    const double C32000 = C31445 - C31980;
    const double C31999 = C31958 - C31979;
    const double C31998 = C31978 / C31428;
    const double C31997 = C31977 / C31411;
    const double C31996 = C31976 / C31428;
    const double C31995 = C31975 / C31411;
    const double C31994 = C31974 / C31411;
    const double C31993 = C31974 / C31457;
    const double C31992 = C31973 / C31442;
    const double C31991 = -2 * C31971;
    const double C31990 = C31431 + C31969;
    const double C31989 = C31968 / C31428;
    const double C31988 = C31967 / C31411;
    const double C32017 = C32005 / C31428;
    const double C32016 = C32002 + C31467;
    const double C32015 = ae * C32001;
    const double C32014 = C32000 / C31428;
    const double C32013 = C31999 / C31428;
    const double C32012 = C31997 + C31998;
    const double C32011 = C31995 + C31996;
    const double C32010 = C31992 + C31467;
    const double C32009 = be * C31991;
    const double C32008 = C31990 / C31428;
    const double C32007 = C31988 + C31989;
    const double C32027 = C32017 - C32006;
    const double C32026 = C32016 * C31416;
    const double C32025 = be * C32016;
    const double C32024 = C32015 / C31442;
    const double C32023 = C32014 - C31981;
    const double C32022 = C32010 * C31423;
    const double C32021 = ae * C32010;
    const double C32020 = C32009 / C31442;
    const double C32019 = 2 * C32007;
    const double C32018 = C32007 * C31416;
    const double C32036 = C32026 / C31411;
    const double C32035 = 2 * C32025;
    const double C32034 = C31982 + C32024;
    const double C32033 = C32023 * C31423;
    const double C32032 = C32022 / C31411;
    const double C32031 = 2 * C32021;
    const double C32030 = C32020 - C31972;
    const double C32029 = C32019 + C31970;
    const double C32028 = C32018 / C31411;
    const double C32046 = C32036 + C32003;
    const double C32045 = C32035 - C31453;
    const double C32044 = C32034 * C31416;
    const double C32043 = C32033 / C31411;
    const double C32042 = C31993 - C32032;
    const double C32041 = C32031 - C31453;
    const double C32040 = C32030 * C31423;
    const double C32039 = C32030 / C31411;
    const double C32038 = C32029 / C31428;
    const double C32037 = C32028 + C32008;
    const double C32054 = be * C32046;
    const double C32053 = C32045 * ae;
    const double C32052 = C32044 / C31411;
    const double C32051 = C32013 - C32043;
    const double C32050 = ae * C32042;
    const double C32049 = C32041 * be;
    const double C32048 = C32040 / C31411;
    const double C32047 = C32037 * C31416;
    const double C32061 = 2 * C32054;
    const double C32060 = C32053 / C31411;
    const double C32059 = C32052 + C31534;
    const double C32058 = 2 * C32050;
    const double C32057 = C32049 / C31411;
    const double C32056 = C31738 - C32048;
    const double C32055 = C32047 / C31411;
    const double C32066 = C32061 - C32004;
    const double C32065 = C32059 + C32060;
    const double C32064 = C32058 - C31994;
    const double C32063 = C32056 + C32057;
    const double C32062 = C32055 + C32038;
    const double C32070 = C32066 * ae;
    const double C32069 = C32065 * C31416;
    const double C32068 = C32064 * be;
    const double C32067 = C32063 * C31423;
    const double C32073 = C32069 + C32034;
    const double C32072 = C32068 / C31411;
    const double C32071 = C32067 / C31411;
    const double C32075 = C32073 + C32070;
    const double C32074 = C32039 - C32071;
    const double C32076 = C32074 + C32072;
    const double C32111 = ae * C32023;
    const double C32110 = ae * C32051;
    const double C32109 = be * C32023;
    const double C32108 = 2 * C31813;
    const double C32107 = C32027 * C31423;
    const double C32106 = be * C31813;
    const double C32105 = 2 * C31819;
    const double C32104 = C31813 * C31423;
    const double C32103 = be * C31779;
    const double C32102 = 2 * C32027;
    const double C32101 = ae * C33225;
    const double C32100 = ae * C33094;
    const double C32099 = 4. * C31425;
    const double C32098 = C31779 * C31737;
    const double C32097 = ae * C33097;
    const double C32096 = ae * C33224;
    const double C32095 = C32023 * C31737;
    const double C32094 = ae * C31944;
    const double C32093 = 3 * C32023;
    const double C32092 = C32051 * C31737;
    const double C32091 = C31737 * C31951;
    const double C32090 = C32030 * C31737;
    const double C32089 = C32010 * C31737;
    const double C32088 = C32063 * C31737;
    const double C32087 = 3. * C32010;
    const double C32086 = C32042 * C31737;
    const double C32085 = 3 * C32063;
    const double C32084 = C32076 * C31737;
    const double C32135 = 4 * C32111;
    const double C32134 = 4 * C32110;
    const double C32133 = 4 * C32109;
    const double C32132 = C32107 / C31411;
    const double C32131 = 6 * C32106;
    const double C32130 = C32104 / C31411;
    const double C32129 = 4 * C32103;
    const double C32128 = 2 * C32101;
    const double C32127 = 2 * C32100;
    const double C32126 = C32099 / C31428;
    const double C32125 = C32098 / C31411;
    const double C32124 = 2 * C32097;
    const double C32123 = 2 * C32096;
    const double C32122 = C32095 / C31411;
    const double C32121 = 2 * C32094;
    const double C32120 = C32092 / C31411;
    const double C32119 = C32091 / C31442;
    const double C32118 = C32090 / C31411;
    const double C32117 = C32089 / C31411;
    const double C32116 = C32088 + C32030;
    const double C32115 = C32087 / C31428;
    const double C32114 = C32086 / C31411;
    const double C32113 = C32085 / C31428;
    const double C32112 = C32084 / C31411;
    const double C32147 = C32108 + C32135;
    const double C32146 = C32108 - C32133;
    const double C32145 = C32105 - C32131;
    const double C32144 = C31792 - C32129;
    const double C32143 = C32125 + C32126;
    const double C32142 = C31958 + C32123;
    const double C32141 = C32093 + C32121;
    const double C32140 = C31467 - C32119;
    const double C32139 = C32118 + C31738;
    const double C32138 = C32117 + C31993;
    const double C32137 = C32114 + C32115;
    const double C32136 = C32112 + C32113;
    const double C32162 = C32147 / C31428;
    const double C32161 = C32146 / C31428;
    const double C32160 = C32145 / C31428;
    const double C32159 = C32144 / C31428;
    const double C32158 = 2 * C32143;
    const double C32157 = C32142 / C31428;
    const double C32156 = C32141 / C31428;
    const double C32155 = 2 * C32137;
    const double C32154 = 2 * C32140;
    const double C32153 = C32138 * C31737;
    const double C32152 = be * C32140;
    const double C32151 = 3 * C32138;
    const double C32150 = C32137 * C31737;
    const double C32149 = be * C32138;
    const double C32148 = be * C32137;
    const double C32174 = C32160 - C32132;
    const double C32173 = C32159 - C32130;
    const double C32172 = C32158 + C32023;
    const double C32171 = C32122 + C32157;
    const double C32170 = C32120 + C32156;
    const double C32169 = C32154 + C32010;
    const double C32168 = C32153 / C31411;
    const double C32167 = C32152 * ae;
    const double C32166 = C32151 + C32042;
    const double C32165 = C32150 / C31411;
    const double C32164 = C32149 * ae;
    const double C32163 = C32148 * ae;
    const double C32192 = C32173 * C31737;
    const double C32191 = 3 * C32173;
    const double C32190 = ae * C32173;
    const double C32189 = C32174 * C31737;
    const double C32188 = C32173 * C31423;
    const double C32187 = 3 * C32174;
    const double C32186 = C32174 * C31423;
    const double C32185 = be * C32173;
    const double C32184 = 2 * C32170;
    const double C32183 = C32172 + C32127;
    const double C32182 = C32171 * C31737;
    const double C32181 = 3 * C32171;
    const double C32180 = C32170 * C31737;
    const double C32179 = C32169 / C31428;
    const double C32178 = 2 * C32167;
    const double C32177 = C32166 / C31428;
    const double C32176 = 2 * C32164;
    const double C32175 = 2 * C32163;
    const double C32208 = C32192 / C31411;
    const double C32207 = C32191 + C32134;
    const double C32206 = 6 * C32190;
    const double C32205 = C32189 / C31411;
    const double C32204 = C32188 / C31411;
    const double C32203 = C32186 / C31411;
    const double C32202 = 6 * C32185;
    const double C32201 = C32183 / C31428;
    const double C32200 = C32182 / C31411;
    const double C32199 = C32181 + C32051;
    const double C32198 = C32180 / C31411;
    const double C32197 = C32168 + C32179;
    const double C32196 = C32178 / C31411;
    const double C32195 = C32165 + C32177;
    const double C32194 = C32116 + C32176;
    const double C32193 = C32175 / C31411;
    const double C32223 = C32208 + C32162;
    const double C32222 = C32207 / C31428;
    const double C32221 = C32102 + C32206;
    const double C32220 = C32161 - C32204;
    const double C32219 = C32102 - C32202;
    const double C32218 = C32200 + C32201;
    const double C32217 = C32199 + C32124;
    const double C32216 = 3 * C32197;
    const double C32215 = C32195 * C31737;
    const double C32214 = be * C32197;
    const double C32213 = C32139 + C32196;
    const double C32212 = C31737 * C32194;
    const double C32211 = be * C32195;
    const double C32210 = 3 * C32194;
    const double C32209 = C32136 + C32193;
    const double C32238 = C32220 * C31737;
    const double C32237 = C32221 / C31428;
    const double C32236 = ae * C32220;
    const double C32235 = C32219 / C31428;
    const double C32234 = 3 * C32218;
    const double C32233 = C32217 / C31428;
    const double C32232 = C32216 + C32155;
    const double C32231 = C32215 / C31411;
    const double C32230 = 2 * C32209;
    const double C32229 = 2 * C32214;
    const double C32228 = 2 * C32213;
    const double C32227 = C32212 / C31442;
    const double C32226 = 2 * C32211;
    const double C32225 = C32210 / C31411;
    const double C32224 = C32209 * C31737;
    const double C32250 = C32238 / C31411;
    const double C32249 = C32205 + C32237;
    const double C32248 = 6 * C32236;
    const double C32247 = C32235 - C32203;
    const double C32246 = C32234 + C32184;
    const double C32245 = C32198 + C32233;
    const double C32244 = C32232 / C31428;
    const double C32243 = C32229 - C32010;
    const double C32242 = C32228 + C32063;
    const double C32241 = C32226 - C32042;
    const double C32240 = C32225 + C32076;
    const double C32239 = C32224 / C31411;
    const double C32260 = C32250 + C32222;
    const double C32259 = C32187 + C32248;
    const double C32258 = C32247 * C31737;
    const double C32257 = C32246 + C32128;
    const double C32256 = C32245 * C31737;
    const double C32255 = C32231 + C32244;
    const double C32254 = C32243 * ae;
    const double C32253 = C32242 / C31428;
    const double C32252 = C32241 * ae;
    const double C32251 = C32240 / C31428;
    const double C32269 = C32259 / C31428;
    const double C32268 = C32258 / C31411;
    const double C32267 = C32257 / C31428;
    const double C32266 = C32256 / C31411;
    const double C32265 = be * C32255;
    const double C32264 = C32254 / C31411;
    const double C32263 = C32227 + C32253;
    const double C32262 = C32252 / C31411;
    const double C32261 = C32239 + C32251;
    const double C32274 = C32268 + C32269;
    const double C32273 = C32266 + C32267;
    const double C32272 = 2 * C32265;
    const double C32271 = C32263 + C32264;
    const double C32270 = C32261 + C32262;
    const double C32277 = C32272 - C32155;
    const double C32276 = 3 * C32271;
    const double C32275 = C32270 * C31737;
    const double C32280 = C32277 * ae;
    const double C32279 = C32276 + C32230;
    const double C32278 = C32275 / C31411;
    const double C32282 = C32280 / C31411;
    const double C32281 = C32279 / C31428;
    const double C32283 = C32278 + C32281;
    const double C32284 = C32283 + C32282;
    const double C32314 = C31916 * C31424;
    const double C32313 = be * C31889;
    const double C32312 = C31876 * C31424;
    const double C32311 = be * C31409;
    const double C32310 = be * C33226;
    const double C32309 = 2 * C31876;
    const double C32308 = std::pow(C31424, 2);
    const double C32307 = C31515 * C31424;
    const double C32306 = C31453 * C31424;
    const double C32323 = 2 * C32314;
    const double C32322 = 6 * C32313;
    const double C32321 = C32312 / C31411;
    const double C32320 = 2 * C32311;
    const double C32319 = 2 * C32310;
    const double C32318 = -2. * C32306;
    const double C32317 = C31453 * C32308;
    const double C32316 = C32307 / C31411;
    const double C32315 = ae * C32306;
    const double C32331 = C32323 / C31411;
    const double C32330 = -C32322;
    const double C32329 = C31446 - C32320;
    const double C32328 = C32309 - C32319;
    const double C32327 = C32318 / C31411;
    const double C32326 = C32318 / C31457;
    const double C32325 = C32317 / C31442;
    const double C32324 = -2 * C32315;
    const double C32336 = C32330 / C31428;
    const double C32335 = C32329 / C31428;
    const double C32334 = C32328 / C31428;
    const double C32333 = C32325 + C31467;
    const double C32332 = be * C32324;
    const double C32341 = C32336 - C32331;
    const double C32340 = C32335 - C32321;
    const double C32339 = C32333 * C31424;
    const double C32338 = ae * C32333;
    const double C32337 = C32332 / C31442;
    const double C32345 = C32340 * C31424;
    const double C32344 = C32339 / C31411;
    const double C32343 = 2 * C32338;
    const double C32342 = C32337 - C32316;
    const double C32350 = C32345 / C31411;
    const double C32349 = C32326 - C32344;
    const double C32348 = C32343 - C31453;
    const double C32347 = C32342 * C31424;
    const double C32346 = C32342 / C31411;
    const double C32354 = C32334 - C32350;
    const double C32353 = ae * C32349;
    const double C32352 = C32348 * be;
    const double C32351 = C32347 / C31411;
    const double C32357 = 2 * C32353;
    const double C32356 = C32352 / C31411;
    const double C32355 = C31835 - C32351;
    const double C32359 = C32357 - C32327;
    const double C32358 = C32355 + C32356;
    const double C32361 = C32359 * be;
    const double C32360 = C32358 * C31424;
    const double C32363 = C32361 / C31411;
    const double C32362 = C32360 / C31411;
    const double C32364 = C32346 - C32362;
    const double C32365 = C32364 + C32363;
    const double C32402 = ae * C32340;
    const double C32401 = ae * C32354;
    const double C32400 = be * C32340;
    const double C32399 = 2 * C31910;
    const double C32398 = C32341 * C31424;
    const double C32397 = be * C31910;
    const double C32396 = 2 * C31916;
    const double C32395 = C31910 * C31424;
    const double C32394 = be * C31876;
    const double C32393 = 2 * C32341;
    const double C32392 = ae * C33227;
    const double C32391 = ae * C33119;
    const double C32390 = 4. * C31426;
    const double C32389 = C31876 * C31834;
    const double C32388 = ae * C33122;
    const double C32387 = ae * C33226;
    const double C32386 = C32340 * C31834;
    const double C32385 = ae * C32304;
    const double C32384 = 3 * C32340;
    const double C32383 = C32354 * C31834;
    const double C32382 = C31834 * C32306;
    const double C32381 = C32342 * C31834;
    const double C32380 = C32333 * C31834;
    const double C32379 = C32358 * C31834;
    const double C32378 = 3. * C32333;
    const double C32377 = C32349 * C31834;
    const double C32376 = 3 * C32358;
    const double C32375 = C32365 * C31834;
    const double C32426 = 4 * C32402;
    const double C32425 = 4 * C32401;
    const double C32424 = 4 * C32400;
    const double C32423 = C32398 / C31411;
    const double C32422 = 6 * C32397;
    const double C32421 = C32395 / C31411;
    const double C32420 = 4 * C32394;
    const double C32419 = 2 * C32392;
    const double C32418 = 2 * C32391;
    const double C32417 = C32390 / C31428;
    const double C32416 = C32389 / C31411;
    const double C32415 = 2 * C32388;
    const double C32414 = 2 * C32387;
    const double C32413 = C32386 / C31411;
    const double C32412 = 2 * C32385;
    const double C32411 = C32383 / C31411;
    const double C32410 = C32382 / C31442;
    const double C32409 = C32381 / C31411;
    const double C32408 = C32380 / C31411;
    const double C32407 = C32379 + C32342;
    const double C32406 = C32378 / C31428;
    const double C32405 = C32377 / C31411;
    const double C32404 = C32376 / C31428;
    const double C32403 = C32375 / C31411;
    const double C32438 = C32399 + C32426;
    const double C32437 = C32399 - C32424;
    const double C32436 = C32396 - C32422;
    const double C32435 = C31889 - C32420;
    const double C32434 = C32416 + C32417;
    const double C32433 = C32309 + C32414;
    const double C32432 = C32384 + C32412;
    const double C32431 = C31467 - C32410;
    const double C32430 = C32409 + C31835;
    const double C32429 = C32408 + C32326;
    const double C32428 = C32405 + C32406;
    const double C32427 = C32403 + C32404;
    const double C32453 = C32438 / C31428;
    const double C32452 = C32437 / C31428;
    const double C32451 = C32436 / C31428;
    const double C32450 = C32435 / C31428;
    const double C32449 = 2 * C32434;
    const double C32448 = C32433 / C31428;
    const double C32447 = C32432 / C31428;
    const double C32446 = 2 * C32428;
    const double C32445 = 2 * C32431;
    const double C32444 = C32429 * C31834;
    const double C32443 = be * C32431;
    const double C32442 = 3 * C32429;
    const double C32441 = C32428 * C31834;
    const double C32440 = be * C32429;
    const double C32439 = be * C32428;
    const double C32465 = C32451 - C32423;
    const double C32464 = C32450 - C32421;
    const double C32463 = C32449 + C32340;
    const double C32462 = C32413 + C32448;
    const double C32461 = C32411 + C32447;
    const double C32460 = C32445 + C32333;
    const double C32459 = C32444 / C31411;
    const double C32458 = C32443 * ae;
    const double C32457 = C32442 + C32349;
    const double C32456 = C32441 / C31411;
    const double C32455 = C32440 * ae;
    const double C32454 = C32439 * ae;
    const double C32483 = C32464 * C31834;
    const double C32482 = 3 * C32464;
    const double C32481 = ae * C32464;
    const double C32480 = C32465 * C31834;
    const double C32479 = C32464 * C31424;
    const double C32478 = 3 * C32465;
    const double C32477 = C32465 * C31424;
    const double C32476 = be * C32464;
    const double C32475 = 2 * C32461;
    const double C32474 = C32463 + C32418;
    const double C32473 = C32462 * C31834;
    const double C32472 = 3 * C32462;
    const double C32471 = C32461 * C31834;
    const double C32470 = C32460 / C31428;
    const double C32469 = 2 * C32458;
    const double C32468 = C32457 / C31428;
    const double C32467 = 2 * C32455;
    const double C32466 = 2 * C32454;
    const double C32499 = C32483 / C31411;
    const double C32498 = C32482 + C32425;
    const double C32497 = 6 * C32481;
    const double C32496 = C32480 / C31411;
    const double C32495 = C32479 / C31411;
    const double C32494 = C32477 / C31411;
    const double C32493 = 6 * C32476;
    const double C32492 = C32474 / C31428;
    const double C32491 = C32473 / C31411;
    const double C32490 = C32472 + C32354;
    const double C32489 = C32471 / C31411;
    const double C32488 = C32459 + C32470;
    const double C32487 = C32469 / C31411;
    const double C32486 = C32456 + C32468;
    const double C32485 = C32407 + C32467;
    const double C32484 = C32466 / C31411;
    const double C32514 = C32499 + C32453;
    const double C32513 = C32498 / C31428;
    const double C32512 = C32393 + C32497;
    const double C32511 = C32452 - C32495;
    const double C32510 = C32393 - C32493;
    const double C32509 = C32491 + C32492;
    const double C32508 = C32490 + C32415;
    const double C32507 = 3 * C32488;
    const double C32506 = C32486 * C31834;
    const double C32505 = be * C32488;
    const double C32504 = C32430 + C32487;
    const double C32503 = C31834 * C32485;
    const double C32502 = be * C32486;
    const double C32501 = 3 * C32485;
    const double C32500 = C32427 + C32484;
    const double C32529 = C32511 * C31834;
    const double C32528 = C32512 / C31428;
    const double C32527 = ae * C32511;
    const double C32526 = C32510 / C31428;
    const double C32525 = 3 * C32509;
    const double C32524 = C32508 / C31428;
    const double C32523 = C32507 + C32446;
    const double C32522 = C32506 / C31411;
    const double C32521 = 2 * C32500;
    const double C32520 = 2 * C32505;
    const double C32519 = 2 * C32504;
    const double C32518 = C32503 / C31442;
    const double C32517 = 2 * C32502;
    const double C32516 = C32501 / C31411;
    const double C32515 = C32500 * C31834;
    const double C32541 = C32529 / C31411;
    const double C32540 = C32496 + C32528;
    const double C32539 = 6 * C32527;
    const double C32538 = C32526 - C32494;
    const double C32537 = C32525 + C32475;
    const double C32536 = C32489 + C32524;
    const double C32535 = C32523 / C31428;
    const double C32534 = C32520 - C32333;
    const double C32533 = C32519 + C32358;
    const double C32532 = C32517 - C32349;
    const double C32531 = C32516 + C32365;
    const double C32530 = C32515 / C31411;
    const double C32551 = C32541 + C32513;
    const double C32550 = C32478 + C32539;
    const double C32549 = C32538 * C31834;
    const double C32548 = C32537 + C32419;
    const double C32547 = C32536 * C31834;
    const double C32546 = C32522 + C32535;
    const double C32545 = C32534 * ae;
    const double C32544 = C32533 / C31428;
    const double C32543 = C32532 * ae;
    const double C32542 = C32531 / C31428;
    const double C32560 = C32550 / C31428;
    const double C32559 = C32549 / C31411;
    const double C32558 = C32548 / C31428;
    const double C32557 = C32547 / C31411;
    const double C32556 = be * C32546;
    const double C32555 = C32545 / C31411;
    const double C32554 = C32518 + C32544;
    const double C32553 = C32543 / C31411;
    const double C32552 = C32530 + C32542;
    const double C32565 = C32559 + C32560;
    const double C32564 = C32557 + C32558;
    const double C32563 = 2 * C32556;
    const double C32562 = C32554 + C32555;
    const double C32561 = C32552 + C32553;
    const double C32568 = C32563 - C32446;
    const double C32567 = 3 * C32562;
    const double C32566 = C32561 * C31834;
    const double C32571 = C32568 * ae;
    const double C32570 = C32567 + C32521;
    const double C32569 = C32566 / C31411;
    const double C32573 = C32571 / C31411;
    const double C32572 = C32570 / C31428;
    const double C32574 = C32569 + C32572;
    const double C32575 = C32574 + C32573;
    const double C32614 = 2 * C31537;
    const double C32613 = C31592 * C31416;
    const double C32612 = 2 * C31680;
    const double C32611 = C31464 / C31411;
    const double C32610 = C31963 / C31411;
    const double C32609 = C31506 * C31416;
    const double C32608 = C32034 + C31566;
    const double C32607 = C31640 * C31416;
    const double C32606 = C31713 * C31416;
    const double C32605 = 6. * C31481;
    const double C32604 = C31545 * C31416;
    const double C32603 = 8. * C31562;
    const double C32602 = C31631 * C31416;
    const double C32601 = ae * C33238;
    const double C32600 = 2 * C31559;
    const double C32599 = ae * C33207;
    const double C32598 = C32007 + C31468;
    const double C32597 = C31510 * C31416;
    const double C32596 = C31612 * C31416;
    const double C32629 = C32613 / C31411;
    const double C32628 = C32612 / C31411;
    const double C32627 = C32610 - C32611;
    const double C32626 = C32609 / C31411;
    const double C32625 = C32608 / C31428;
    const double C32624 = C32607 / C31411;
    const double C32623 = C32606 / C31411;
    const double C32622 = C32605 / C31428;
    const double C32621 = C32604 / C31411;
    const double C32620 = C32603 / C31428;
    const double C32619 = C32602 / C31411;
    const double C32618 = 2 * C32601;
    const double C32617 = 2 * C32599;
    const double C32616 = C32597 / C31411;
    const double C32615 = C32596 / C31411;
    const double C32634 = C32627 / C31428;
    const double C32633 = C32624 + C32625;
    const double C32632 = C32621 + C32622;
    const double C32631 = C32619 + C32620;
    const double C32630 = C32598 + C32617;
    const double C32636 = C32626 + C32634;
    const double C32635 = C32630 / C31428;
    const double C32639 = 2 * C32636;
    const double C32638 = be * C32636;
    const double C32637 = C32616 + C32635;
    const double C32642 = C32639 + C32614;
    const double C32641 = 2 * C32638;
    const double C32640 = 2 * C32637;
    const double C32645 = C32642 / C31428;
    const double C32644 = C32641 + C32611;
    const double C32643 = C32640 + C32600;
    const double C32648 = C32629 + C32645;
    const double C32647 = C32644 * ae;
    const double C32646 = C32643 + C32618;
    const double C32651 = be * C32648;
    const double C32650 = C32647 / C31411;
    const double C32649 = C32646 / C31428;
    const double C32654 = 2 * C32651;
    const double C32653 = C32633 + C32650;
    const double C32652 = C32615 + C32649;
    const double C32656 = C32654 - C32614;
    const double C32655 = 2 * C32653;
    const double C32658 = C32656 * ae;
    const double C32657 = C32655 + C32628;
    const double C32660 = C32658 / C31411;
    const double C32659 = C32657 / C31428;
    const double C32661 = C32623 + C32659;
    const double C32662 = C32661 + C32660;
    const double C32684 = 6. * C31785;
    const double C32683 = C31813 * C31737;
    const double C32682 = 8. * C31819;
    const double C32681 = C32027 * C31737;
    const double C32680 = ae * C33235;
    const double C32679 = C31797 + C32158;
    const double C32678 = ae * C33135;
    const double C32677 = C31778 + C31779;
    const double C32676 = C32143 * C31737;
    const double C32675 = C31777 + C32154;
    const double C32674 = C31816 + C32228;
    const double C32673 = C31951 / C31411;
    const double C32672 = C31747 / C31411;
    const double C32671 = C32140 * C31737;
    const double C32670 = C31786 + C32030;
    const double C32669 = C32213 * C31737;
    const double C32697 = C32684 / C31428;
    const double C32696 = C32683 / C31411;
    const double C32695 = C32682 / C31428;
    const double C32694 = C32681 / C31411;
    const double C32693 = 2 * C32680;
    const double C32692 = 2 * C32678;
    const double C32691 = C32676 / C31411;
    const double C32690 = C32675 / C31428;
    const double C32689 = C32674 / C31428;
    const double C32688 = C32672 - C32673;
    const double C32687 = C32671 / C31411;
    const double C32686 = C32670 / C31428;
    const double C32685 = C32669 / C31411;
    const double C32703 = C32696 + C32697;
    const double C32702 = C32694 + C32695;
    const double C32701 = C32679 + C32693;
    const double C32700 = C32677 + C32692;
    const double C32699 = C32688 / C31428;
    const double C32698 = C32685 + C32686;
    const double C32706 = C32701 / C31428;
    const double C32705 = C32700 / C31428;
    const double C32704 = C32687 + C32699;
    const double C32709 = C32691 + C32705;
    const double C32708 = C32704 * C31737;
    const double C32707 = be * C32704;
    const double C32712 = C32709 * C31737;
    const double C32711 = C32708 / C31411;
    const double C32710 = 2 * C32707;
    const double C32715 = C32712 / C31411;
    const double C32714 = C32711 + C32690;
    const double C32713 = C32710 + C32673;
    const double C32718 = C32715 + C32706;
    const double C32717 = be * C32714;
    const double C32716 = C32713 * ae;
    const double C32720 = 2 * C32717;
    const double C32719 = C32716 / C31411;
    const double C32722 = C32720 - C32154;
    const double C32721 = C32698 + C32719;
    const double C32724 = C32722 * ae;
    const double C32723 = C32721 * C31737;
    const double C32726 = C32724 / C31411;
    const double C32725 = C32723 / C31411;
    const double C32727 = C32725 + C32689;
    const double C32728 = C32727 + C32726;
    const double C32770 = 6. * C31882;
    const double C32769 = C31910 * C31834;
    const double C32768 = 8. * C31916;
    const double C32767 = C32341 * C31834;
    const double C32766 = ae * C33236;
    const double C32765 = C31894 + C32449;
    const double C32764 = ae * C33141;
    const double C32763 = C31875 + C31876;
    const double C32762 = C32434 * C31834;
    const double C32761 = C31874 + C32445;
    const double C32760 = C31913 + C32519;
    const double C32759 = C32306 / C31411;
    const double C32758 = C31844 / C31411;
    const double C32757 = C32431 * C31834;
    const double C32756 = C31883 + C32342;
    const double C32755 = C32504 * C31834;
    const double C32783 = C32770 / C31428;
    const double C32782 = C32769 / C31411;
    const double C32781 = C32768 / C31428;
    const double C32780 = C32767 / C31411;
    const double C32779 = 2 * C32766;
    const double C32778 = 2 * C32764;
    const double C32777 = C32762 / C31411;
    const double C32776 = C32761 / C31428;
    const double C32775 = C32760 / C31428;
    const double C32774 = C32758 - C32759;
    const double C32773 = C32757 / C31411;
    const double C32772 = C32756 / C31428;
    const double C32771 = C32755 / C31411;
    const double C32789 = C32782 + C32783;
    const double C32788 = C32780 + C32781;
    const double C32787 = C32765 + C32779;
    const double C32786 = C32763 + C32778;
    const double C32785 = C32774 / C31428;
    const double C32784 = C32771 + C32772;
    const double C32792 = C32787 / C31428;
    const double C32791 = C32786 / C31428;
    const double C32790 = C32773 + C32785;
    const double C32795 = C32777 + C32791;
    const double C32794 = C32790 * C31834;
    const double C32793 = be * C32790;
    const double C32798 = C32795 * C31834;
    const double C32797 = C32794 / C31411;
    const double C32796 = 2 * C32793;
    const double C32801 = C32798 / C31411;
    const double C32800 = C32797 + C32776;
    const double C32799 = C32796 + C32759;
    const double C32804 = C32801 + C32792;
    const double C32803 = be * C32800;
    const double C32802 = C32799 * ae;
    const double C32806 = 2 * C32803;
    const double C32805 = C32802 / C31411;
    const double C32808 = C32806 - C32445;
    const double C32807 = C32784 + C32805;
    const double C32810 = C32808 * ae;
    const double C32809 = C32807 * C31834;
    const double C32812 = C32810 / C31411;
    const double C32811 = C32809 / C31411;
    const double C32813 = C32811 + C32775;
    const double C32814 = C32813 + C32812;
    const double C32845 = ae * C33231;
    const double C32844 = 2 * C32171;
    const double C32843 = 2 * C32709;
    const double C32842 = C32218 * C31737;
    const double C32841 = 2 * C32138;
    const double C32840 = 2 * C32704;
    const double C32839 = C32197 * C31737;
    const double C32838 = 2 * C32194;
    const double C32837 = 2 * C32721;
    const double C32836 = C32271 * C31737;
    const double C32852 = 2 * C32845;
    const double C32851 = C32843 + C32844;
    const double C32850 = C32842 / C31411;
    const double C32849 = C32840 + C32841;
    const double C32848 = C32839 / C31411;
    const double C32847 = C32838 / C31411;
    const double C32846 = C32836 / C31411;
    const double C32855 = C32851 + C32852;
    const double C32854 = C32849 / C31428;
    const double C32853 = C32837 + C32847;
    const double C32858 = C32855 / C31428;
    const double C32857 = C32848 + C32854;
    const double C32856 = C32853 / C31428;
    const double C32861 = C32850 + C32858;
    const double C32860 = be * C32857;
    const double C32859 = C32846 + C32856;
    const double C32862 = 2 * C32860;
    const double C32863 = C32862 - C32841;
    const double C32864 = C32863 * ae;
    const double C32865 = C32864 / C31411;
    const double C32866 = C32859 + C32865;
    const double C32894 = C32016 + C31523;
    const double C32893 = C32636 * C31416;
    const double C32892 = C32065 + C31655;
    const double C32891 = C32653 * C31416;
    const double C32890 = ae * C33234;
    const double C32889 = C32037 + C31527;
    const double C32888 = C32637 * C31416;
    const double C32900 = C32894 / C31428;
    const double C32899 = C32893 / C31411;
    const double C32898 = C32892 / C31428;
    const double C32897 = C32891 / C31411;
    const double C32896 = 2 * C32890;
    const double C32895 = C32888 / C31411;
    const double C32903 = C32899 + C32900;
    const double C32902 = C32897 + C32898;
    const double C32901 = C32889 + C32896;
    const double C32905 = be * C32903;
    const double C32904 = C32901 / C31428;
    const double C32907 = 2 * C32905;
    const double C32906 = C32895 + C32904;
    const double C32908 = C32907 - C31523;
    const double C32909 = C32908 * ae;
    const double C32910 = C32909 / C31411;
    const double C32911 = C32902 + C32910;
    const double C32948 = ae * C33232;
    const double C32947 = 2 * C32462;
    const double C32946 = 2 * C32795;
    const double C32945 = C32509 * C31834;
    const double C32944 = 2 * C32429;
    const double C32943 = 2 * C32790;
    const double C32942 = C32488 * C31834;
    const double C32941 = 2 * C32485;
    const double C32940 = 2 * C32807;
    const double C32939 = C32562 * C31834;
    const double C32955 = 2 * C32948;
    const double C32954 = C32946 + C32947;
    const double C32953 = C32945 / C31411;
    const double C32952 = C32943 + C32944;
    const double C32951 = C32942 / C31411;
    const double C32950 = C32941 / C31411;
    const double C32949 = C32939 / C31411;
    const double C32958 = C32954 + C32955;
    const double C32957 = C32952 / C31428;
    const double C32956 = C32940 + C32950;
    const double C32961 = C32958 / C31428;
    const double C32960 = C32951 + C32957;
    const double C32959 = C32956 / C31428;
    const double C32964 = C32953 + C32961;
    const double C32963 = be * C32960;
    const double C32962 = C32949 + C32959;
    const double C32965 = 2 * C32963;
    const double C32966 = C32965 - C32944;
    const double C32967 = C32966 * ae;
    const double C32968 = C32967 / C31411;
    const double C32969 = C32962 + C32968;
    const double C33318 = ae * C32462;
    const double C33317 = 2 * C32789;
    const double C33316 = C32514 * C31834;
    const double C33315 = 2 * C32540;
    const double C33314 = C32423 - C32451;
    const double C33313 = C31613 - C31561;
    const double C33312 = ae * C31510;
    const double C33311 = C32012 + C31545;
    const double C33310 = C32632 * C31416;
    const double C33309 = ae * C32171;
    const double C33308 = 2 * C32703;
    const double C33307 = C32223 * C31737;
    const double C33306 = 2 * C32249;
    const double C33305 = C32132 - C32160;
    const double C33304 = ae * C32434;
    const double C33303 = C31912 + C31910;
    const double C33302 = C32789 * C31834;
    const double C33301 = ae * C32789;
    const double C33300 = C31924 + C32341;
    const double C33299 = C32788 * C31834;
    const double C33298 = C32331 - C32336;
    const double C33297 = ae * C32143;
    const double C33296 = C31815 + C31813;
    const double C33295 = C32703 * C31737;
    const double C33294 = ae * C32703;
    const double C33293 = C31827 + C32027;
    const double C33292 = C32702 * C31737;
    const double C33291 = C31661 - C31615;
    const double C33290 = C32006 - C32017;
    const double C33289 = ae * C31559;
    const double C33288 = 2 * C32632;
    const double C33287 = C31649 * C31416;
    const double C33286 = 2 * C31705;
    const double C33285 = ae * C32632;
    const double C33284 = C32011 + C31631;
    const double C33283 = C32631 * C31416;
    const double C33282 = ae * C32514;
    const double C33281 = 2 * C32788;
    const double C33280 = C32540 * C31834;
    const double C33279 = ae * C32551;
    const double C33278 = 3 * C32540;
    const double C33277 = C32565 * C31834;
    const double C33276 = C32494 - C32526;
    const double C33275 = ae * C32223;
    const double C33274 = 2 * C32702;
    const double C33273 = C32249 * C31737;
    const double C33272 = ae * C32260;
    const double C33271 = 3 * C32249;
    const double C33270 = C32274 * C31737;
    const double C33269 = -2 * C31562;
    const double C33268 = C32203 - C32235;
    const double C33267 = ae * C32007;
    const double C33266 = C32012 * C31416;
    const double C33265 = 2 * C32011;
    const double C33264 = ae * C32012;
    const double C33263 = C32011 * C31416;
    const double C33262 = -2 * C31916;
    const double C33261 = ae * C31875;
    const double C33260 = C31912 * C31834;
    const double C33259 = 2 * C31924;
    const double C33258 = ae * C31912;
    const double C33257 = C31924 * C31834;
    const double C33256 = ae * C31778;
    const double C33255 = C31815 * C31737;
    const double C33254 = 2 * C31827;
    const double C33253 = ae * C31815;
    const double C33252 = C31827 * C31737;
    const double C33251 = C31695 - C31674;
    const double C33250 = C31775 - C31863;
    const double C33249 = -2 * C31819;
    const double C33248 = ae * C31649;
    const double C33247 = 2 * C32631;
    const double C33246 = C31705 * C31416;
    const double C33245 = ae * C31688;
    const double C33244 = 3 * C31705;
    const double C33243 = C31719 * C31416;
    const double C33370 = 4 * C33318;
    const double C33369 = C33317 + C32464;
    const double C33368 = C33316 / C31411;
    const double C33367 = 4 * C33312;
    const double C33366 = C33310 / C31411;
    const double C33365 = 4 * C33309;
    const double C33364 = C33308 + C32173;
    const double C33363 = C33307 / C31411;
    const double C33362 = 4 * C33304;
    const double C33361 = C33302 / C31411;
    const double C33360 = 6 * C33301;
    const double C33359 = C33299 / C31411;
    const double C33358 = 4 * C33297;
    const double C33357 = C33295 / C31411;
    const double C33356 = 6 * C33294;
    const double C33355 = C33292 / C31411;
    const double C33354 = 4 * C33289;
    const double C33353 = C33288 + C31597;
    const double C33352 = C33287 / C31411;
    const double C33351 = 6 * C33285;
    const double C33350 = C33283 / C31411;
    const double C33349 = 6 * C33282;
    const double C33348 = C33281 + C32465;
    const double C33347 = C33280 / C31411;
    const double C33346 = 6 * C33279;
    const double C33345 = C33278 + C32538;
    const double C33344 = C33277 / C31411;
    const double C33343 = 6 * C33275;
    const double C33342 = C33274 + C32174;
    const double C33341 = C33273 / C31411;
    const double C33340 = 6 * C33272;
    const double C33339 = C33271 + C32247;
    const double C33338 = C33270 / C31411;
    const double C33337 = 4 * C33267;
    const double C33336 = C33266 / C31411;
    const double C33335 = 6 * C33264;
    const double C33334 = C33263 / C31411;
    const double C33333 = 4 * C33261;
    const double C33332 = C33260 / C31411;
    const double C33331 = 6 * C33258;
    const double C33330 = C33257 / C31411;
    const double C33329 = 4 * C33256;
    const double C33328 = C33255 / C31411;
    const double C33327 = 6 * C33253;
    const double C33326 = C33252 / C31411;
    const double C33325 = ae * C33250;
    const double C33324 = 6 * C33248;
    const double C33323 = C33247 + C31675;
    const double C33322 = C33246 / C31411;
    const double C33321 = 6 * C33245;
    const double C33320 = C33244 + C31703;
    const double C33319 = C33243 / C31411;
    const double C33392 = C33369 + C33370;
    const double C33391 = C33311 + C33367;
    const double C33390 = C33364 + C33365;
    const double C33389 = C33303 + C33362;
    const double C33388 = C33300 + C33360;
    const double C33387 = C33296 + C33358;
    const double C33386 = C33293 + C33356;
    const double C33385 = C33353 + C33354;
    const double C33384 = C33284 + C33351;
    const double C33383 = C33348 + C33349;
    const double C33382 = C33345 + C33346;
    const double C33381 = C33342 + C33343;
    const double C33380 = C33339 + C33340;
    const double C33379 = C31496 + C33337;
    const double C33378 = C31580 + C33335;
    const double C33377 = C31889 + C33333;
    const double C33376 = C32396 + C33331;
    const double C33375 = C31792 + C33329;
    const double C33374 = C32105 + C33327;
    const double C33373 = C33325 * C31424;
    const double C33372 = C33323 + C33324;
    const double C33371 = C33320 + C33321;
    const double C33414 = C33392 / C31428;
    const double C33413 = C33391 / C31428;
    const double C33412 = C33390 / C31428;
    const double C33411 = C33389 / C31428;
    const double C33410 = C33388 / C31428;
    const double C33409 = C33387 / C31428;
    const double C33408 = C33386 / C31428;
    const double C33407 = C33385 / C31428;
    const double C33406 = C33384 / C31428;
    const double C33405 = C33383 / C31428;
    const double C33404 = C33382 / C31428;
    const double C33403 = C33381 / C31428;
    const double C33402 = C33380 / C31428;
    const double C33401 = C33379 / C31428;
    const double C33400 = C33378 / C31428;
    const double C33399 = C33377 / C31428;
    const double C33398 = C33376 / C31428;
    const double C33397 = C33375 / C31428;
    const double C33396 = C33374 / C31428;
    const double C33395 = 2 * C33373;
    const double C33394 = C33372 / C31428;
    const double C33393 = C33371 / C31428;
    const double C33436 = C33368 + C33414;
    const double C33435 = C33366 + C33413;
    const double C33434 = C33363 + C33412;
    const double C33433 = C33361 + C33411;
    const double C33432 = C33359 + C33410;
    const double C33431 = C33357 + C33409;
    const double C33430 = C33355 + C33408;
    const double C33429 = C33352 + C33407;
    const double C33428 = C33350 + C33406;
    const double C33427 = C33347 + C33405;
    const double C33426 = C33344 + C33404;
    const double C33425 = C33341 + C33403;
    const double C33424 = C33338 + C33402;
    const double C33423 = C33336 + C33401;
    const double C33422 = C33334 + C33400;
    const double C33421 = C33332 + C33399;
    const double C33420 = C33330 + C33398;
    const double C33419 = C33328 + C33397;
    const double C33418 = C33326 + C33396;
    const double C33417 = C33395 / C31411;
    const double C33416 = C33322 + C33394;
    const double C33415 = C33319 + C33393;
    const double C33461 = ae * C33436;
    const double C33460 = 2 * C33432;
    const double C33459 = C33427 * C31834;
    const double C33458 = ae * C33435;
    const double C33457 = C33422 + C33247;
    const double C33456 = C33428 * C31416;
    const double C33455 = ae * C33434;
    const double C33454 = 2 * C33430;
    const double C33453 = C33425 * C31737;
    const double C33452 = ae * C33433;
    const double C33451 = C33420 + C33281;
    const double C33450 = C33432 * C31834;
    const double C33449 = ae * C33431;
    const double C33448 = C33418 + C33274;
    const double C33447 = C33430 * C31737;
    const double C33446 = ae * C33429;
    const double C33445 = 2 * C33428;
    const double C33444 = C33416 * C31416;
    const double C33443 = ae * C33423;
    const double C33442 = C33422 * C31416;
    const double C33441 = ae * C33421;
    const double C33440 = C33420 * C31834;
    const double C33439 = ae * C33419;
    const double C33438 = C33418 * C31737;
    const double C33437 = C31871 - C33417;
    const double C33483 = 6 * C33461;
    const double C33482 = C33460 + C33315;
    const double C33481 = C33459 / C31411;
    const double C33480 = 6 * C33458;
    const double C33479 = C33456 / C31411;
    const double C33478 = 6 * C33455;
    const double C33477 = C33454 + C33306;
    const double C33476 = C33453 / C31411;
    const double C33475 = 6 * C33452;
    const double C33474 = C33450 / C31411;
    const double C33473 = 6 * C33449;
    const double C33472 = C33447 / C31411;
    const double C33471 = 6 * C33446;
    const double C33470 = C33445 + C33286;
    const double C33469 = C33444 / C31411;
    const double C33468 = 6 * C33443;
    const double C33467 = C33442 / C31411;
    const double C33466 = 6 * C33441;
    const double C33465 = C33440 / C31411;
    const double C33464 = 6 * C33439;
    const double C33463 = C33438 / C31411;
    const double C33462 = ae * C33437;
    const double C33493 = C33482 + C33483;
    const double C33492 = C33457 + C33480;
    const double C33491 = C33477 + C33478;
    const double C33490 = C33451 + C33475;
    const double C33489 = C33448 + C33473;
    const double C33488 = C33470 + C33471;
    const double C33487 = C33265 + C33468;
    const double C33486 = C33259 + C33466;
    const double C33485 = C33254 + C33464;
    const double C33484 = -2 * C33462;
    const double C33502 = C33493 / C31428;
    const double C33501 = C33492 / C31428;
    const double C33500 = C33491 / C31428;
    const double C33499 = C33490 / C31428;
    const double C33498 = C33489 / C31428;
    const double C33497 = C33488 / C31428;
    const double C33496 = C33487 / C31428;
    const double C33495 = C33486 / C31428;
    const double C33494 = C33485 / C31428;
    const double C33511 = C33481 + C33502;
    const double C33510 = C33479 + C33501;
    const double C33509 = C33476 + C33500;
    const double C33508 = C33474 + C33499;
    const double C33507 = C33472 + C33498;
    const double C33506 = C33469 + C33497;
    const double C33505 = C33467 + C33496;
    const double C33504 = C33465 + C33495;
    const double C33503 = C33463 + C33494;
    const double gx300300 =
        C31694 * C31511 * C33031 -
        (((C33415 * C31416) / C31411 +
          (3 * C33416 + 2 * C31719 +
           6 * ae *
               ((C31688 * C31416) / C31411 +
                (3 * C31649 + C31647 + 4 * ae * C31610) / C31428)) /
              C31428) *
         std::pow(C33031, 2)) /
            2.0 +
        C31694 * C33031 * C31515;
    const double gx300030 = (C33031 * C31734 * C33251) / 2.0 +
                            (C33031 * C31557 * C31825) / C31411 +
                            C31557 * C31734 * C31515;
    const double gx300003 = (C31831 * C33031 * C33251) / 2.0 +
                            C31557 * C31511 * C31831 +
                            (C31557 * C33031 * C31922) / C31411;
    const double gx300210 = C31658 * C31786 * C33031 -
                            (C33031 * C33188 * C33415) / 2.0 +
                            C31658 * C33188 * C31515;
    const double gx300201 = C31658 * C31511 * C33190 -
                            (C33190 * C33031 * C33415) / 2.0 +
                            C31658 * C33031 * C31883;
    const double gx300021 = (C33190 * C33221 * C33251) / 2.0 +
                            C31557 * C31816 * C33190 + C31557 * C33221 * C31883;
    const double gx300120 = C31610 * C31816 * C33031 -
                            (C33031 * C33221 * C31719) / 2.0 +
                            C31610 * C33221 * C31515;
    const double gx300102 = C31610 * C31511 * C33222 -
                            (C33222 * C33031 * C31719) / 2.0 +
                            C31610 * C33031 * C31913;
    const double gx300012 = (C33222 * C33188 * C33251) / 2.0 +
                            C31557 * C31786 * C33222 + C31557 * C33188 * C31913;
    const double gx300111 = C31610 * C31786 * C33190 -
                            (C33190 * C33188 * C31719) / 2.0 +
                            C31610 * C33188 * C31883;
    const double gx030300 = C32062 * C32076 * C33031 -
                            (C33031 * C31944 * C33505) / 2.0 +
                            C32062 * C31944 * C31515;
    const double gx030030 = (C33031 * C32080 * C33269) / 2.0 +
                            2 * C31412 * C32284 * C33031 +
                            2 * C31412 * C32080 * C31515;
    const double gx030003 = (C31831 * C31944 * C33269) / 2.0 +
                            2 * C31412 * C32076 * C31831 +
                            (2 * C31412 * C31944 * C31922) / C31411;
    const double gx030210 = C32037 * C32209 * C33031 -
                            (C33031 * C33097 * C33422) / 2.0 +
                            C32037 * C33097 * C31515;
    const double gx030201 = C32037 * C32076 * C33190 -
                            (C33190 * C31944 * C33422) / 2.0 +
                            C32037 * C31944 * C31883;
    const double gx030021 = (C33190 * C33225 * C33269) / 2.0 +
                            2 * C31412 * C32270 * C33190 +
                            2 * C31412 * C33225 * C31883;
    const double gx030120 = C32007 * C32270 * C33031 -
                            (C33031 * C33225 * C32011) / 2.0 +
                            C32007 * C33225 * C31515;
    const double gx030102 = C32007 * C32076 * C33222 -
                            (C33222 * C31944 * C32011) / 2.0 +
                            C32007 * C31944 * C31913;
    const double gx030012 = (C33222 * C33097 * C33269) / 2.0 +
                            2 * C31412 * C32209 * C33222 +
                            2 * C31412 * C33097 * C31913;
    const double gx030111 = C32007 * C32209 * C33190 -
                            (C33190 * C33097 * C32011) / 2.0 +
                            C32007 * C33097 * C31883;
    const double gx003300 = C32062 * C31511 * C32304 -
                            (C32304 * C33031 * C33505) / 2.0 +
                            C32062 * C33031 * C32365;
    const double gx003030 = (C32304 * C31734 * C33269) / 2.0 +
                            (C32304 * 2 * C31412 * C31825) / C31411 +
                            2 * C31412 * C31734 * C32365;
    const double gx003003 = (C32371 * C33031 * C33269) / 2.0 +
                            2 * C31412 * C31511 * C32371 +
                            2 * C31412 * C33031 * C32575;
    const double gx003210 = C32037 * C31786 * C32304 -
                            (C32304 * C33188 * C33422) / 2.0 +
                            C32037 * C33188 * C32365;
    const double gx003201 = C32037 * C31511 * C33122 -
                            (C33122 * C33031 * C33422) / 2.0 +
                            C32037 * C33031 * C32500;
    const double gx003021 = (C33122 * C33221 * C33269) / 2.0 +
                            2 * C31412 * C31816 * C33122 +
                            2 * C31412 * C33221 * C32500;
    const double gx003120 = C32007 * C31816 * C32304 -
                            (C32304 * C33221 * C32011) / 2.0 +
                            C32007 * C33221 * C32365;
    const double gx003102 = C32007 * C31511 * C33227 -
                            (C33227 * C33031 * C32011) / 2.0 +
                            C32007 * C33031 * C32561;
    const double gx003012 = (C33227 * C33188 * C33269) / 2.0 +
                            2 * C31412 * C31786 * C33227 +
                            2 * C31412 * C33188 * C32561;
    const double gx003111 = C32007 * C31786 * C33122 -
                            (C33122 * C33188 * C32011) / 2.0 +
                            C32007 * C33188 * C32500;
    const double gx210300 = C32652 * C32030 * C33031 -
                            (C33031 * C31407 * C33506) / 2.0 +
                            C32652 * C31407 * C31515;
    const double gx210030 = (C33031 * C32666 * C33291) / 2.0 +
                            C31508 * C32728 * C33031 + C31508 * C32666 * C31515;
    const double gx210003 = (C31831 * C31407 * C33291) / 2.0 +
                            C31508 * C32030 * C31831 +
                            (C31508 * C31407 * C31922) / C31411;
    const double gx210210 = C31612 * C32213 * C33031 -
                            (C33031 * C33135 * C33416) / 2.0 +
                            C31612 * C33135 * C31515;
    const double gx210201 = C31612 * C32030 * C33190 -
                            (C33190 * C31407 * C33416) / 2.0 +
                            C31612 * C31407 * C31883;
    const double gx210021 = (C33190 * C33235 * C33291) / 2.0 +
                            C31508 * C32721 * C33190 + C31508 * C33235 * C31883;
    const double gx210120 = C31559 * C32721 * C33031 -
                            (C33031 * C33235 * C31705) / 2.0 +
                            C31559 * C33235 * C31515;
    const double gx210102 = C31559 * C32030 * C33222 -
                            (C33222 * C31407 * C31705) / 2.0 +
                            C31559 * C31407 * C31913;
    const double gx210012 = (C33222 * C33135 * C33291) / 2.0 +
                            C31508 * C32213 * C33222 + C31508 * C33135 * C31913;
    const double gx210111 = C31559 * C32213 * C33190 -
                            (C33190 * C33135 * C31705) / 2.0 +
                            C31559 * C33135 * C31883;
    const double gx201300 = C32652 * C31511 * C31409 -
                            (C31409 * C33031 * C33506) / 2.0 +
                            C32652 * C33031 * C32342;
    const double gx201030 = (C31409 * C31734 * C33291) / 2.0 +
                            (C31409 * C31508 * C31825) / C31411 +
                            C31508 * C31734 * C32342;
    const double gx201003 = (C32752 * C33031 * C33291) / 2.0 +
                            C31508 * C31511 * C32752 + C31508 * C33031 * C32814;
    const double gx201210 = C31612 * C31786 * C31409 -
                            (C31409 * C33188 * C33416) / 2.0 +
                            C31612 * C33188 * C32342;
    const double gx201201 = C31612 * C31511 * C33141 -
                            (C33141 * C33031 * C33416) / 2.0 +
                            C31612 * C33031 * C32504;
    const double gx201021 = (C33141 * C33221 * C33291) / 2.0 +
                            C31508 * C31816 * C33141 + C31508 * C33221 * C32504;
    const double gx201120 = C31559 * C31816 * C31409 -
                            (C31409 * C33221 * C31705) / 2.0 +
                            C31559 * C33221 * C32342;
    const double gx201102 = C31559 * C31511 * C33236 -
                            (C33236 * C33031 * C31705) / 2.0 +
                            C31559 * C33031 * C32807;
    const double gx201012 = (C33236 * C33188 * C33291) / 2.0 +
                            C31508 * C31786 * C33236 + C31508 * C33188 * C32807;
    const double gx201111 = C31559 * C31786 * C33141 -
                            (C33141 * C33188 * C31705) / 2.0 +
                            C31559 * C33188 * C32504;
    const double gx021300 = C32062 * C32063 * C31409 -
                            (C31409 * C33224 * C33505) / 2.0 +
                            C32062 * C33224 * C32342;
    const double gx021030 = (C31409 * C32834 * C33269) / 2.0 +
                            2 * C31412 * C32866 * C31409 +
                            2 * C31412 * C32834 * C32342;
    const double gx021003 = (C32752 * C33224 * C33269) / 2.0 +
                            2 * C31412 * C32063 * C32752 +
                            2 * C31412 * C33224 * C32814;
    const double gx021210 = (C31409 * C32037 * C32194) / C31411 -
                            (C31409 * C33094 * C33422) / 2.0 +
                            C32037 * C33094 * C32342;
    const double gx021201 = C32037 * C32063 * C33141 -
                            (C33141 * C33224 * C33422) / 2.0 +
                            C32037 * C33224 * C32504;
    const double gx021021 = (C33141 * C33231 * C33269) / 2.0 +
                            2 * C31412 * C32271 * C33141 +
                            2 * C31412 * C33231 * C32504;
    const double gx021120 = C32007 * C32271 * C31409 -
                            (C31409 * C33231 * C32011) / 2.0 +
                            C32007 * C33231 * C32342;
    const double gx021102 = C32007 * C32063 * C33236 -
                            (C33236 * C33224 * C32011) / 2.0 +
                            C32007 * C33224 * C32807;
    const double gx021012 = (C33236 * C33094 * C33269) / 2.0 +
                            (C33236 * 2 * C31412 * C32194) / C31411 +
                            2 * C31412 * C33094 * C32807;
    const double gx021111 = (C33141 * C32007 * C32194) / C31411 -
                            (C33141 * C33094 * C32011) / 2.0 +
                            C32007 * C33094 * C32504;
    const double gx120300 = C32906 * C32063 * C33031 -
                            (C33031 * C33224 * C33510) / 2.0 +
                            C32906 * C33224 * C31515;
    const double gx120030 = (C33031 * C32834 * C33313) / 2.0 +
                            C31468 * C32866 * C33031 + C31468 * C32834 * C31515;
    const double gx120003 = (C31831 * C33224 * C33313) / 2.0 +
                            C31468 * C32063 * C31831 +
                            (C31468 * C33224 * C31922) / C31411;
    const double gx120210 = (C33031 * C32637 * C32194) / C31411 -
                            (C33031 * C33094 * C33428) / 2.0 +
                            C32637 * C33094 * C31515;
    const double gx120201 = C32637 * C32063 * C33190 -
                            (C33190 * C33224 * C33428) / 2.0 +
                            C32637 * C33224 * C31883;
    const double gx120021 = (C33190 * C33231 * C33313) / 2.0 +
                            C31468 * C32271 * C33190 + C31468 * C33231 * C31883;
    const double gx120120 = C31510 * C32271 * C33031 -
                            (C33031 * C33231 * C32631) / 2.0 +
                            C31510 * C33231 * C31515;
    const double gx120102 = C31510 * C32063 * C33222 -
                            (C33222 * C33224 * C32631) / 2.0 +
                            C31510 * C33224 * C31913;
    const double gx120012 = (C33222 * C33094 * C33313) / 2.0 +
                            (C33222 * C31468 * C32194) / C31411 +
                            C31468 * C33094 * C31913;
    const double gx120111 = (C33190 * C31510 * C32194) / C31411 -
                            (C33190 * C33094 * C32631) / 2.0 +
                            C31510 * C33094 * C31883;
    const double gx102300 = C32906 * C31511 * C33226 -
                            (C33226 * C33031 * C33510) / 2.0 +
                            C32906 * C33031 * C32358;
    const double gx102030 = (C33226 * C31734 * C33313) / 2.0 +
                            (C33226 * C31468 * C31825) / C31411 +
                            C31468 * C31734 * C32358;
    const double gx102003 = (C32937 * C33031 * C33313) / 2.0 +
                            C31468 * C31511 * C32937 + C31468 * C33031 * C32969;
    const double gx102210 = C32637 * C31786 * C33226 -
                            (C33226 * C33188 * C33428) / 2.0 +
                            C32637 * C33188 * C32358;
    const double gx102201 = C32637 * C31511 * C33119 -
                            (C33119 * C33031 * C33428) / 2.0 +
                            (C32637 * C33031 * C32485) / C31411;
    const double gx102021 = (C33119 * C33221 * C33313) / 2.0 +
                            C31468 * C31816 * C33119 +
                            (C31468 * C33221 * C32485) / C31411;
    const double gx102120 = C31510 * C31816 * C33226 -
                            (C33226 * C33221 * C32631) / 2.0 +
                            C31510 * C33221 * C32358;
    const double gx102102 = C31510 * C31511 * C33232 -
                            (C33232 * C33031 * C32631) / 2.0 +
                            C31510 * C33031 * C32562;
    const double gx102012 = (C33232 * C33188 * C33313) / 2.0 +
                            C31468 * C31786 * C33232 + C31468 * C33188 * C32562;
    const double gx102111 = C31510 * C31786 * C33119 -
                            (C33119 * C33188 * C32631) / 2.0 +
                            (C31510 * C33188 * C32485) / C31411;
    const double gx012300 = C32062 * C32030 * C33226 -
                            (C33226 * C31407 * C33505) / 2.0 +
                            C32062 * C31407 * C32358;
    const double gx012030 = (C33226 * C32666 * C33269) / 2.0 +
                            2 * C31412 * C32728 * C33226 +
                            2 * C31412 * C32666 * C32358;
    const double gx012003 = (C32937 * C31407 * C33269) / 2.0 +
                            2 * C31412 * C32030 * C32937 +
                            2 * C31412 * C31407 * C32969;
    const double gx012210 = C32037 * C32213 * C33226 -
                            (C33226 * C33135 * C33422) / 2.0 +
                            C32037 * C33135 * C32358;
    const double gx012201 = C32037 * C32030 * C33119 -
                            (C33119 * C31407 * C33422) / 2.0 +
                            (C32037 * C31407 * C32485) / C31411;
    const double gx012021 = (C33119 * C33235 * C33269) / 2.0 +
                            2 * C31412 * C32721 * C33119 +
                            (2 * C31412 * C33235 * C32485) / C31411;
    const double gx012120 = C32007 * C32721 * C33226 -
                            (C33226 * C33235 * C32011) / 2.0 +
                            C32007 * C33235 * C32358;
    const double gx012102 = C32007 * C32030 * C33232 -
                            (C33232 * C31407 * C32011) / 2.0 +
                            C32007 * C31407 * C32562;
    const double gx012012 = (C33232 * C33135 * C33269) / 2.0 +
                            2 * C31412 * C32213 * C33232 +
                            2 * C31412 * C33135 * C32562;
    const double gx012111 = C32007 * C32213 * C33119 -
                            (C33119 * C33135 * C32011) / 2.0 +
                            (C32007 * C33135 * C32485) / C31411;
    const double gx111300 = C32906 * C32030 * C31409 -
                            (C31409 * C31407 * C33510) / 2.0 +
                            C32906 * C31407 * C32342;
    const double gx111030 = (C31409 * C32666 * C33313) / 2.0 +
                            C31468 * C32728 * C31409 + C31468 * C32666 * C32342;
    const double gx111003 = (C32752 * C31407 * C33313) / 2.0 +
                            C31468 * C32030 * C32752 + C31468 * C31407 * C32814;
    const double gx111210 = C32637 * C32213 * C31409 -
                            (C31409 * C33135 * C33428) / 2.0 +
                            C32637 * C33135 * C32342;
    const double gx111201 = C32637 * C32030 * C33141 -
                            (C33141 * C31407 * C33428) / 2.0 +
                            C32637 * C31407 * C32504;
    const double gx111021 = (C33141 * C33235 * C33313) / 2.0 +
                            C31468 * C32721 * C33141 + C31468 * C33235 * C32504;
    const double gx111120 = C31510 * C32721 * C31409 -
                            (C31409 * C33235 * C32631) / 2.0 +
                            C31510 * C33235 * C32342;
    const double gx111102 = C31510 * C32030 * C33236 -
                            (C33236 * C31407 * C32631) / 2.0 +
                            C31510 * C31407 * C32807;
    const double gx111012 = (C33236 * C33135 * C33313) / 2.0 +
                            C31468 * C32213 * C33236 + C31468 * C33135 * C32807;
    const double gx111111 = C31510 * C32213 * C33141 -
                            (C33141 * C33135 * C32631) / 2.0 +
                            C31510 * C33135 * C32504;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(25. / 64.) * gx030030 - std::sqrt(225. / 64.) * gx030210 -
         std::sqrt(225. / 64.) * gx210030 + std::sqrt(2025. / 64.) * gx210210);
    gx[(Ai + 0) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(675. / 8.0) * gx210111 - std::sqrt(75. / 8.0) * gx030111);
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(15. / 64.) * gx030030 + std::sqrt(15. / 64.) * gx030210 -
         std::sqrt(30. / 8.0) * gx030012 - std::sqrt(135. / 64.) * gx210030 -
         std::sqrt(135. / 64.) * gx210210 + std::sqrt(270. / 8.0) * gx210012);
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(11.25 / 8.0) * gx030201 - std::sqrt(5.0 / 8.0) * gx030003 +
         std::sqrt(11.25 / 8.0) * gx030021 + std::sqrt(45. / 8.0) * gx210003 -
         std::sqrt(101.25 / 8.0) * gx210201 -
         std::sqrt(101.25 / 8.0) * gx210021);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(15. / 64.) * gx030300 + std::sqrt(15. / 64.) * gx030120 -
         std::sqrt(30. / 8.0) * gx030102 - std::sqrt(135. / 64.) * gx210300 -
         std::sqrt(135. / 64.) * gx210120 + std::sqrt(270. / 8.0) * gx210102);
    gx[(Ai + 0) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(75. / 32.) * gx030021 - std::sqrt(75. / 32.) * gx030201 +
         std::sqrt(675. / 32.) * gx210201 - std::sqrt(675. / 32.) * gx210021);
    gx[(Ai + 0) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(225. / 64.) * gx030120 - std::sqrt(25. / 64.) * gx030300 +
         std::sqrt(225. / 64.) * gx210300 - std::sqrt(2025. / 64.) * gx210120);
    gx[(Ai + 1) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(675. / 8.0) * gx111210 - std::sqrt(75. / 8.0) * gx111030);
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(225.) * gx111111;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(90.) * gx111012 - (std::sqrt(45. / 8.0) * gx111210 +
                                           std::sqrt(45. / 8.0) * gx111030));
    gx[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(15.0) * gx111003 - std::sqrt(33.75) * gx111201 -
              std::sqrt(33.75) * gx111021);
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(90.) * gx111102 - (std::sqrt(45. / 8.0) * gx111120 +
                                           std::sqrt(45. / 8.0) * gx111300));
    gx[(Ai + 1) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(225. / 4.) * gx111201 - std::sqrt(225. / 4.) * gx111021);
    gx[(Ai + 1) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(75. / 8.0) * gx111300 - std::sqrt(675. / 8.0) * gx111120);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15. / 64.) * gx030030 - std::sqrt(135. / 64.) * gx030210 +
         std::sqrt(15. / 64.) * gx210030 - std::sqrt(135. / 64.) * gx210210 -
         std::sqrt(30. / 8.0) * gx012030 + std::sqrt(270. / 8.0) * gx012210);
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gx012111 - (std::sqrt(45. / 8.0) * gx210111 +
                                           std::sqrt(45. / 8.0) * gx030111));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(9. / 64.) * gx030030 + std::sqrt(9. / 64.) * gx030210 -
              std::sqrt(18. / 8.0) * gx030012 + std::sqrt(9. / 64.) * gx210030 +
              std::sqrt(9. / 64.) * gx210210 - std::sqrt(18. / 8.0) * gx210012 -
              std::sqrt(18. / 8.0) * gx012030 -
              std::sqrt(18. / 8.0) * gx012210 + std::sqrt(36.) * gx012012);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(6.75 / 8.0) * gx030201 - std::sqrt(3.0 / 8.0) * gx030003 +
         std::sqrt(6.75 / 8.0) * gx030021 - std::sqrt(3.0 / 8.0) * gx210003 +
         std::sqrt(6.75 / 8.0) * gx210201 + std::sqrt(6.75 / 8.0) * gx210021 +
         std::sqrt(6.0) * gx012003 - std::sqrt(13.5) * gx012201 -
         std::sqrt(13.5) * gx012021);
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(9. / 64.) * gx030300 + std::sqrt(9. / 64.) * gx030120 -
              std::sqrt(18. / 8.0) * gx030102 + std::sqrt(9. / 64.) * gx210300 +
              std::sqrt(9. / 64.) * gx210120 - std::sqrt(18. / 8.0) * gx210102 -
              std::sqrt(18. / 8.0) * gx012300 -
              std::sqrt(18. / 8.0) * gx012120 + std::sqrt(36.) * gx012102);
    gx[(Ai + 2) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(45. / 32.) * gx030021 - std::sqrt(45. / 32.) * gx030201 -
         std::sqrt(45. / 32.) * gx210201 + std::sqrt(45. / 32.) * gx210021 +
         std::sqrt(90. / 4.) * gx012201 - std::sqrt(90. / 4.) * gx012021);
    gx[(Ai + 2) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(135. / 64.) * gx030120 - std::sqrt(15. / 64.) * gx030300 -
         std::sqrt(15. / 64.) * gx210300 + std::sqrt(135. / 64.) * gx210120 +
         std::sqrt(30. / 8.0) * gx012300 - std::sqrt(270. / 8.0) * gx012120);
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gx003210 - std::sqrt(5.0 / 8.0) * gx003030 +
         std::sqrt(11.25 / 8.0) * gx201030 -
         std::sqrt(101.25 / 8.0) * gx201210 +
         std::sqrt(11.25 / 8.0) * gx021030 -
         std::sqrt(101.25 / 8.0) * gx021210);
    gx[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gx003111 - std::sqrt(33.75) * gx201111 -
              std::sqrt(33.75) * gx021111);
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(6.0) * gx003012 -
         (std::sqrt(3.0 / 8.0) * gx003210 + std::sqrt(3.0 / 8.0) * gx003030) +
         std::sqrt(6.75 / 8.0) * gx201030 + std::sqrt(6.75 / 8.0) * gx201210 -
         std::sqrt(13.5) * gx201012 + std::sqrt(6.75 / 8.0) * gx021030 +
         std::sqrt(6.75 / 8.0) * gx021210 - std::sqrt(13.5) * gx021012);
    gx[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (gx003003 - 1.5 * gx003201 - 1.5 * gx003021 - 1.5 * gx201003 +
              2.25 * gx201201 + 2.25 * gx201021 - 1.5 * gx021003 +
              2.25 * gx021201 + 2.25 * gx021021);
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(6.0) * gx003102 -
         (std::sqrt(3.0 / 8.0) * gx003120 + std::sqrt(3.0 / 8.0) * gx003300) +
         std::sqrt(6.75 / 8.0) * gx201300 + std::sqrt(6.75 / 8.0) * gx201120 -
         std::sqrt(13.5) * gx201102 + std::sqrt(6.75 / 8.0) * gx021300 +
         std::sqrt(6.75 / 8.0) * gx021120 - std::sqrt(13.5) * gx021102);
    gx[(Ai + 3) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx003201 - std::sqrt(15.0 / 4.) * gx003021 -
         std::sqrt(33.75 / 4.) * gx201201 + std::sqrt(33.75 / 4.) * gx201021 -
         std::sqrt(33.75 / 4.) * gx021201 + std::sqrt(33.75 / 4.) * gx021021);
    gx[(Ai + 3) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx003300 - std::sqrt(45.0 / 8.0) * gx003120 -
         std::sqrt(11.25 / 8.0) * gx201300 +
         std::sqrt(101.25 / 8.0) * gx201120 -
         std::sqrt(11.25 / 8.0) * gx021300 +
         std::sqrt(101.25 / 8.0) * gx021120);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15. / 64.) * gx300030 - std::sqrt(135. / 64.) * gx300210 +
         std::sqrt(15. / 64.) * gx120030 - std::sqrt(135. / 64.) * gx120210 -
         std::sqrt(30. / 8.0) * gx102030 + std::sqrt(270. / 8.0) * gx102210);
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gx102111 - (std::sqrt(45. / 8.0) * gx120111 +
                                           std::sqrt(45. / 8.0) * gx300111));
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(9. / 64.) * gx300030 + std::sqrt(9. / 64.) * gx300210 -
              std::sqrt(18. / 8.0) * gx300012 + std::sqrt(9. / 64.) * gx120030 +
              std::sqrt(9. / 64.) * gx120210 - std::sqrt(18. / 8.0) * gx120012 -
              std::sqrt(18. / 8.0) * gx102030 -
              std::sqrt(18. / 8.0) * gx102210 + std::sqrt(36.) * gx102012);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(6.75 / 8.0) * gx300201 - std::sqrt(3.0 / 8.0) * gx300003 +
         std::sqrt(6.75 / 8.0) * gx300021 - std::sqrt(3.0 / 8.0) * gx120003 +
         std::sqrt(6.75 / 8.0) * gx120201 + std::sqrt(6.75 / 8.0) * gx120021 +
         std::sqrt(6.0) * gx102003 - std::sqrt(13.5) * gx102201 -
         std::sqrt(13.5) * gx102021);
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(9. / 64.) * gx300300 + std::sqrt(9. / 64.) * gx300120 -
              std::sqrt(18. / 8.0) * gx300102 + std::sqrt(9. / 64.) * gx120300 +
              std::sqrt(9. / 64.) * gx120120 - std::sqrt(18. / 8.0) * gx120102 -
              std::sqrt(18. / 8.0) * gx102300 -
              std::sqrt(18. / 8.0) * gx102120 + std::sqrt(36.) * gx102102);
    gx[(Ai + 4) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(45. / 32.) * gx300021 - std::sqrt(45. / 32.) * gx300201 -
         std::sqrt(45. / 32.) * gx120201 + std::sqrt(45. / 32.) * gx120021 +
         std::sqrt(90. / 4.) * gx102201 - std::sqrt(90. / 4.) * gx102021);
    gx[(Ai + 4) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(135. / 64.) * gx300120 - std::sqrt(15. / 64.) * gx300300 -
         std::sqrt(15. / 64.) * gx120300 + std::sqrt(135. / 64.) * gx120120 +
         std::sqrt(30. / 8.0) * gx102300 - std::sqrt(270. / 8.0) * gx102120);
    gx[(Ai + 5) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(675. / 32.) * gx201210 - std::sqrt(75. / 32.) * gx201030 +
         std::sqrt(75. / 32.) * gx021030 - std::sqrt(675. / 32.) * gx021210);
    gx[(Ai + 5) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(225. / 4.) * gx201111 - std::sqrt(225. / 4.) * gx021111);
    gx[(Ai + 5) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(90. / 4.) * gx201012 -
         (std::sqrt(45. / 32.) * gx201210 + std::sqrt(45. / 32.) * gx201030) +
         std::sqrt(45. / 32.) * gx021030 + std::sqrt(45. / 32.) * gx021210 -
         std::sqrt(90. / 4.) * gx021012);
    gx[(Ai + 5) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx201003 - std::sqrt(33.75 / 4.) * gx201201 -
         std::sqrt(33.75 / 4.) * gx201021 - std::sqrt(15.0 / 4.) * gx021003 +
         std::sqrt(33.75 / 4.) * gx021201 + std::sqrt(33.75 / 4.) * gx021021);
    gx[(Ai + 5) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(90. / 4.) * gx201102 -
         (std::sqrt(45. / 32.) * gx201120 + std::sqrt(45. / 32.) * gx201300) +
         std::sqrt(45. / 32.) * gx021300 + std::sqrt(45. / 32.) * gx021120 -
         std::sqrt(90. / 4.) * gx021102);
    gx[(Ai + 5) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(225. / 16.) * gx201201 - std::sqrt(225. / 16.) * gx201021 -
         std::sqrt(225. / 16.) * gx021201 + std::sqrt(225. / 16.) * gx021021);
    gx[(Ai + 5) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(75. / 32.) * gx201300 - std::sqrt(675. / 32.) * gx201120 -
         std::sqrt(75. / 32.) * gx021300 + std::sqrt(675. / 32.) * gx021120);
    gx[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(225. / 64.) * gx300210 - std::sqrt(25. / 64.) * gx300030 +
         std::sqrt(225. / 64.) * gx120030 - std::sqrt(2025. / 64.) * gx120210);
    gx[(Ai + 6) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(75. / 8.0) * gx300111 - std::sqrt(675. / 8.0) * gx120111);
    gx[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(30. / 8.0) * gx300012 -
         (std::sqrt(15. / 64.) * gx300210 + std::sqrt(15. / 64.) * gx300030) +
         std::sqrt(135. / 64.) * gx120030 + std::sqrt(135. / 64.) * gx120210 -
         std::sqrt(270. / 8.0) * gx120012);
    gx[(Ai + 6) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx300003 - std::sqrt(11.25 / 8.0) * gx300201 -
         std::sqrt(11.25 / 8.0) * gx300021 - std::sqrt(45.0 / 8.0) * gx120003 +
         std::sqrt(101.25 / 8.0) * gx120201 +
         std::sqrt(101.25 / 8.0) * gx120021);
    gx[(Ai + 6) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(30. / 8.0) * gx300102 -
         (std::sqrt(15. / 64.) * gx300120 + std::sqrt(15. / 64.) * gx300300) +
         std::sqrt(135. / 64.) * gx120300 + std::sqrt(135. / 64.) * gx120120 -
         std::sqrt(270. / 8.0) * gx120102);
    gx[(Ai + 6) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(75. / 32.) * gx300201 - std::sqrt(75. / 32.) * gx300021 -
         std::sqrt(675. / 32.) * gx120201 + std::sqrt(675. / 32.) * gx120021);
    gx[(Ai + 6) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(25. / 64.) * gx300300 - std::sqrt(225. / 64.) * gx300120 -
         std::sqrt(225. / 64.) * gx120300 + std::sqrt(2025. / 64.) * gx120120);
    const double gy300300 = C31730 * C31445 * C33031 +
                            (C33031 * C31408 * C33249) / 2.0 +
                            C31408 * C31445 * C31515;
    const double gy300030 = C31689 * C31818 * C33031 -
                            (C33031 * C31401 * C33503) / 2.0 +
                            C31401 * C31818 * C31515;
    const double gy300003 = C31689 * C31445 * C31831 +
                            (C31831 * C31401 * C33249) / 2.0 +
                            (C31401 * C31445 * C31922) / C31411;
    const double gy300210 = C31726 * C31778 * C33031 -
                            (C33031 * C31404 * C31827) / 2.0 +
                            C31404 * C31778 * C31515;
    const double gy300201 = C31726 * C31445 * C33190 +
                            (C33190 * C31404 * C33249) / 2.0 +
                            C31404 * C31445 * C31883;
    const double gy300021 = C31689 * C31797 * C33190 -
                            (C33190 * C31401 * C33418) / 2.0 +
                            C31401 * C31797 * C31883;
    const double gy300120 = C31716 * C31797 * C33031 -
                            (C33031 * C31402 * C33418) / 2.0 +
                            C31402 * C31797 * C31515;
    const double gy300102 = C31716 * C31445 * C33222 +
                            (C33222 * C31402 * C33249) / 2.0 +
                            C31402 * C31445 * C31913;
    const double gy300012 = C31689 * C31778 * C33222 -
                            (C33222 * C31401 * C31827) / 2.0 +
                            C31401 * C31778 * C31913;
    const double gy300111 = C31716 * C31778 * C33190 -
                            (C33190 * C31402 * C31827) / 2.0 +
                            C31402 * C31778 * C31883;
    const double gy030300 = (C33031 * C32051 * C32075) / C31411 +
                            (C33031 * C31946 * C33268) / 2.0 +
                            C31946 * C32051 * C31515;
    const double gy030030 =
        C31517 * C32273 * C33031 -
        (C33031 * C31398 *
         ((C33424 * C31737) / C31411 +
          (3 * C33425 + 2 * C32274 +
           6 * ae *
               ((C32260 * C31737) / C31411 +
                (3 * C32223 + C32220 + 4 * ae * C32170) / C31428)) /
              C31428)) /
            2.0 +
        C31398 * C32273 * C31515;
    const double gy030003 = C31517 * C32051 * C31831 +
                            (C31831 * C31398 * C33268) / 2.0 +
                            (C31398 * C32051 * C31922) / C31411;
    const double gy030210 = C32065 * C32170 * C33031 -
                            (C33031 * C33223 * C32274) / 2.0 +
                            C33223 * C32170 * C31515;
    const double gy030201 = C32065 * C32051 * C33190 +
                            (C33190 * C33223 * C33268) / 2.0 +
                            C33223 * C32051 * C31883;
    const double gy030021 = C31517 * C32245 * C33190 -
                            (C33190 * C31398 * C33424) / 2.0 +
                            C31398 * C32245 * C31883;
    const double gy030120 = C32034 * C32245 * C33031 -
                            (C33031 * C33191 * C33424) / 2.0 +
                            C33191 * C32245 * C31515;
    const double gy030102 = C32034 * C32051 * C33222 +
                            (C33222 * C33191 * C33268) / 2.0 +
                            C33191 * C32051 * C31913;
    const double gy030012 = C31517 * C32170 * C33222 -
                            (C33222 * C31398 * C32274) / 2.0 +
                            C31398 * C32170 * C31913;
    const double gy030111 = C32034 * C32170 * C33190 -
                            (C33190 * C33191 * C32274) / 2.0 +
                            C33191 * C32170 * C31883;
    const double gy003300 = (C32304 * 2 * C31425 * C32075) / C31411 +
                            (C32304 * C31946 * C33249) / 2.0 +
                            C31946 * C31445 * C32365;
    const double gy003030 = C31517 * C31818 * C32304 -
                            (C32304 * C31398 * C33503) / 2.0 +
                            C31398 * C31818 * C32365;
    const double gy003003 = C31517 * C31445 * C32371 +
                            (C32371 * C31398 * C33249) / 2.0 +
                            C31398 * C31445 * C32575;
    const double gy003210 = C32065 * C31778 * C32304 -
                            (C32304 * C33223 * C31827) / 2.0 +
                            C33223 * C31778 * C32365;
    const double gy003201 = C32065 * C31445 * C33122 +
                            (C33122 * C33223 * C33249) / 2.0 +
                            C33223 * C31445 * C32500;
    const double gy003021 = C31517 * C31797 * C33122 -
                            (C33122 * C31398 * C33418) / 2.0 +
                            C31398 * C31797 * C32500;
    const double gy003120 = C32034 * C31797 * C32304 -
                            (C32304 * C33191 * C33418) / 2.0 +
                            C33191 * C31797 * C32365;
    const double gy003102 = C32034 * C31445 * C33227 +
                            (C33227 * C33191 * C33249) / 2.0 +
                            C33191 * C31445 * C32561;
    const double gy003012 = C31517 * C31778 * C33227 -
                            (C33227 * C31398 * C31827) / 2.0 +
                            C31398 * C31778 * C32561;
    const double gy003111 = C32034 * C31778 * C33122 -
                            (C33122 * C33191 * C31827) / 2.0 +
                            C33191 * C31778 * C32500;
    const double gy210300 = C32662 * C31779 * C33031 +
                            (C33031 * C32595 * C33290) / 2.0 +
                            C32595 * C31779 * C31515;
    const double gy210030 = C31637 * C32718 * C33031 -
                            (C33031 * C31400 * C33507) / 2.0 +
                            C31400 * C32718 * C31515;
    const double gy210003 = C31637 * C31779 * C31831 +
                            (C31831 * C31400 * C33290) / 2.0 +
                            (C31400 * C31779 * C31922) / C31411;
    const double gy210210 = C31713 * C32143 * C33031 -
                            (C33031 * C33238 * C32702) / 2.0 +
                            C33238 * C32143 * C31515;
    const double gy210201 = C31713 * C31779 * C33190 +
                            (C33190 * C33238 * C33290) / 2.0 +
                            C33238 * C31779 * C31883;
    const double gy210021 = C31637 * C32709 * C33190 -
                            (C33190 * C31400 * C33430) / 2.0 +
                            C31400 * C32709 * C31883;
    const double gy210120 = (C33031 * C32709 * C31680) / C31411 -
                            (C33031 * C31403 * C33430) / 2.0 +
                            C31403 * C32709 * C31515;
    const double gy210102 = (C33222 * C31779 * C31680) / C31411 +
                            (C33222 * C31403 * C33290) / 2.0 +
                            C31403 * C31779 * C31913;
    const double gy210012 = C31637 * C32143 * C33222 -
                            (C33222 * C31400 * C32702) / 2.0 +
                            C31400 * C32143 * C31913;
    const double gy210111 = (C33190 * C32143 * C31680) / C31411 -
                            (C33190 * C31403 * C32702) / 2.0 +
                            C31403 * C32143 * C31883;
    const double gy201300 = C32662 * C31445 * C31409 +
                            (C31409 * C32595 * C33249) / 2.0 +
                            C32595 * C31445 * C32342;
    const double gy201030 = C31637 * C31818 * C31409 -
                            (C31409 * C31400 * C33503) / 2.0 +
                            C31400 * C31818 * C32342;
    const double gy201003 = C31637 * C31445 * C32752 +
                            (C32752 * C31400 * C33249) / 2.0 +
                            C31400 * C31445 * C32814;
    const double gy201210 = C31713 * C31778 * C31409 -
                            (C31409 * C33238 * C31827) / 2.0 +
                            C33238 * C31778 * C32342;
    const double gy201201 = C31713 * C31445 * C33141 +
                            (C33141 * C33238 * C33249) / 2.0 +
                            C33238 * C31445 * C32504;
    const double gy201021 = C31637 * C31797 * C33141 -
                            (C33141 * C31400 * C33418) / 2.0 +
                            C31400 * C31797 * C32504;
    const double gy201120 = (C31409 * C31797 * C31680) / C31411 -
                            (C31409 * C31403 * C33418) / 2.0 +
                            C31403 * C31797 * C32342;
    const double gy201102 = (C33236 * 2 * C31425 * C31680) / C31411 +
                            (C33236 * C31403 * C33249) / 2.0 +
                            C31403 * C31445 * C32807;
    const double gy201012 = C31637 * C31778 * C33236 -
                            (C33236 * C31400 * C31827) / 2.0 +
                            C31400 * C31778 * C32807;
    const double gy201111 = (C33141 * C31778 * C31680) / C31411 -
                            (C33141 * C31403 * C31827) / 2.0 +
                            C31403 * C31778 * C32504;
    const double gy021300 = (C31409 * C32023 * C32075) / C31411 +
                            (C31409 * C31946 * C33305) / 2.0 +
                            C31946 * C32023 * C32342;
    const double gy021030 = C31517 * C32861 * C31409 -
                            (C31409 * C31398 * C33509) / 2.0 +
                            C31398 * C32861 * C32342;
    const double gy021003 = C31517 * C32023 * C32752 +
                            (C32752 * C31398 * C33305) / 2.0 +
                            C31398 * C32023 * C32814;
    const double gy021210 = C32065 * C32171 * C31409 -
                            (C31409 * C33223 * C32249) / 2.0 +
                            C33223 * C32171 * C32342;
    const double gy021201 = C32065 * C32023 * C33141 +
                            (C33141 * C33223 * C33305) / 2.0 +
                            C33223 * C32023 * C32504;
    const double gy021021 = C31517 * C32218 * C33141 -
                            (C33141 * C31398 * C33425) / 2.0 +
                            C31398 * C32218 * C32504;
    const double gy021120 = C32034 * C32218 * C31409 -
                            (C31409 * C33191 * C33425) / 2.0 +
                            C33191 * C32218 * C32342;
    const double gy021102 = C32034 * C32023 * C33236 +
                            (C33236 * C33191 * C33305) / 2.0 +
                            C33191 * C32023 * C32807;
    const double gy021012 = C31517 * C32171 * C33236 -
                            (C33236 * C31398 * C32249) / 2.0 +
                            C31398 * C32171 * C32807;
    const double gy021111 = C32034 * C32171 * C33141 -
                            (C33141 * C33191 * C32249) / 2.0 +
                            C33191 * C32171 * C32504;
    const double gy120300 = C32911 * C32023 * C33031 +
                            (C33031 * C32887 * C33305) / 2.0 +
                            C32887 * C32023 * C31515;
    const double gy120030 = C31566 * C32861 * C33031 -
                            (C33031 * C31399 * C33509) / 2.0 +
                            C31399 * C32861 * C31515;
    const double gy120003 = C31566 * C32023 * C31831 +
                            (C31831 * C31399 * C33305) / 2.0 +
                            (C31399 * C32023 * C31922) / C31411;
    const double gy120210 = C32653 * C32171 * C33031 -
                            (C33031 * C33234 * C32249) / 2.0 +
                            C33234 * C32171 * C31515;
    const double gy120201 = C32653 * C32023 * C33190 +
                            (C33190 * C33234 * C33305) / 2.0 +
                            C33234 * C32023 * C31883;
    const double gy120021 = C31566 * C32218 * C33190 -
                            (C33190 * C31399 * C33425) / 2.0 +
                            C31399 * C32218 * C31883;
    const double gy120120 = C31640 * C32218 * C33031 -
                            (C33031 * C33207 * C33425) / 2.0 +
                            C33207 * C32218 * C31515;
    const double gy120102 = C31640 * C32023 * C33222 +
                            (C33222 * C33207 * C33305) / 2.0 +
                            C33207 * C32023 * C31913;
    const double gy120012 = C31566 * C32171 * C33222 -
                            (C33222 * C31399 * C32249) / 2.0 +
                            C31399 * C32171 * C31913;
    const double gy120111 = C31640 * C32171 * C33190 -
                            (C33190 * C33207 * C32249) / 2.0 +
                            C33207 * C32171 * C31883;
    const double gy102300 = C32911 * C31445 * C33226 +
                            (C33226 * C32887 * C33249) / 2.0 +
                            C32887 * C31445 * C32358;
    const double gy102030 = C31566 * C31818 * C33226 -
                            (C33226 * C31399 * C33503) / 2.0 +
                            C31399 * C31818 * C32358;
    const double gy102003 = C31566 * C31445 * C32937 +
                            (C32937 * C31399 * C33249) / 2.0 +
                            C31399 * C31445 * C32969;
    const double gy102210 = C32653 * C31778 * C33226 -
                            (C33226 * C33234 * C31827) / 2.0 +
                            C33234 * C31778 * C32358;
    const double gy102201 = C32653 * C31445 * C33119 +
                            (C33119 * C33234 * C33249) / 2.0 +
                            (C33234 * C31445 * C32485) / C31411;
    const double gy102021 = C31566 * C31797 * C33119 -
                            (C33119 * C31399 * C33418) / 2.0 +
                            (C31399 * C31797 * C32485) / C31411;
    const double gy102120 = C31640 * C31797 * C33226 -
                            (C33226 * C33207 * C33418) / 2.0 +
                            C33207 * C31797 * C32358;
    const double gy102102 = C31640 * C31445 * C33232 +
                            (C33232 * C33207 * C33249) / 2.0 +
                            C33207 * C31445 * C32562;
    const double gy102012 = C31566 * C31778 * C33232 -
                            (C33232 * C31399 * C31827) / 2.0 +
                            C31399 * C31778 * C32562;
    const double gy102111 = C31640 * C31778 * C33119 -
                            (C33119 * C33207 * C31827) / 2.0 +
                            (C33207 * C31778 * C32485) / C31411;
    const double gy012300 = (C33226 * C31779 * C32075) / C31411 +
                            (C33226 * C31946 * C33290) / 2.0 +
                            C31946 * C31779 * C32358;
    const double gy012030 = C31517 * C32718 * C33226 -
                            (C33226 * C31398 * C33507) / 2.0 +
                            C31398 * C32718 * C32358;
    const double gy012003 = C31517 * C31779 * C32937 +
                            (C32937 * C31398 * C33290) / 2.0 +
                            C31398 * C31779 * C32969;
    const double gy012210 = C32065 * C32143 * C33226 -
                            (C33226 * C33223 * C32702) / 2.0 +
                            C33223 * C32143 * C32358;
    const double gy012201 = C32065 * C31779 * C33119 +
                            (C33119 * C33223 * C33290) / 2.0 +
                            (C33223 * C31779 * C32485) / C31411;
    const double gy012021 = C31517 * C32709 * C33119 -
                            (C33119 * C31398 * C33430) / 2.0 +
                            (C31398 * C32709 * C32485) / C31411;
    const double gy012120 = C32034 * C32709 * C33226 -
                            (C33226 * C33191 * C33430) / 2.0 +
                            C33191 * C32709 * C32358;
    const double gy012102 = C32034 * C31779 * C33232 +
                            (C33232 * C33191 * C33290) / 2.0 +
                            C33191 * C31779 * C32562;
    const double gy012012 = C31517 * C32143 * C33232 -
                            (C33232 * C31398 * C32702) / 2.0 +
                            C31398 * C32143 * C32562;
    const double gy012111 = C32034 * C32143 * C33119 -
                            (C33119 * C33191 * C32702) / 2.0 +
                            (C33191 * C32143 * C32485) / C31411;
    const double gy111300 = C32911 * C31779 * C31409 +
                            (C31409 * C32887 * C33290) / 2.0 +
                            C32887 * C31779 * C32342;
    const double gy111030 = C31566 * C32718 * C31409 -
                            (C31409 * C31399 * C33507) / 2.0 +
                            C31399 * C32718 * C32342;
    const double gy111003 = C31566 * C31779 * C32752 +
                            (C32752 * C31399 * C33290) / 2.0 +
                            C31399 * C31779 * C32814;
    const double gy111210 = C32653 * C32143 * C31409 -
                            (C31409 * C33234 * C32702) / 2.0 +
                            C33234 * C32143 * C32342;
    const double gy111201 = C32653 * C31779 * C33141 +
                            (C33141 * C33234 * C33290) / 2.0 +
                            C33234 * C31779 * C32504;
    const double gy111021 = C31566 * C32709 * C33141 -
                            (C33141 * C31399 * C33430) / 2.0 +
                            C31399 * C32709 * C32504;
    const double gy111120 = C31640 * C32709 * C31409 -
                            (C31409 * C33207 * C33430) / 2.0 +
                            C33207 * C32709 * C32342;
    const double gy111102 = C31640 * C31779 * C33236 +
                            (C33236 * C33207 * C33290) / 2.0 +
                            C33207 * C31779 * C32807;
    const double gy111012 = C31566 * C32143 * C33236 -
                            (C33236 * C31399 * C32702) / 2.0 +
                            C31399 * C32143 * C32807;
    const double gy111111 = C31640 * C32143 * C33141 -
                            (C33141 * C33207 * C32702) / 2.0 +
                            C33207 * C32143 * C32504;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(25. / 64.) * gy030030 - std::sqrt(225. / 64.) * gy030210 -
         std::sqrt(225. / 64.) * gy210030 + std::sqrt(2025. / 64.) * gy210210);
    gy[(Ai + 0) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(675. / 8.0) * gy210111 - std::sqrt(75. / 8.0) * gy030111);
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(15. / 64.) * gy030030 + std::sqrt(15. / 64.) * gy030210 -
         std::sqrt(30. / 8.0) * gy030012 - std::sqrt(135. / 64.) * gy210030 -
         std::sqrt(135. / 64.) * gy210210 + std::sqrt(270. / 8.0) * gy210012);
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(11.25 / 8.0) * gy030201 - std::sqrt(5.0 / 8.0) * gy030003 +
         std::sqrt(11.25 / 8.0) * gy030021 + std::sqrt(45. / 8.0) * gy210003 -
         std::sqrt(101.25 / 8.0) * gy210201 -
         std::sqrt(101.25 / 8.0) * gy210021);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(15. / 64.) * gy030300 + std::sqrt(15. / 64.) * gy030120 -
         std::sqrt(30. / 8.0) * gy030102 - std::sqrt(135. / 64.) * gy210300 -
         std::sqrt(135. / 64.) * gy210120 + std::sqrt(270. / 8.0) * gy210102);
    gy[(Ai + 0) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(75. / 32.) * gy030021 - std::sqrt(75. / 32.) * gy030201 +
         std::sqrt(675. / 32.) * gy210201 - std::sqrt(675. / 32.) * gy210021);
    gy[(Ai + 0) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(225. / 64.) * gy030120 - std::sqrt(25. / 64.) * gy030300 +
         std::sqrt(225. / 64.) * gy210300 - std::sqrt(2025. / 64.) * gy210120);
    gy[(Ai + 1) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(675. / 8.0) * gy111210 - std::sqrt(75. / 8.0) * gy111030);
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(225.) * gy111111;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(90.) * gy111012 - (std::sqrt(45. / 8.0) * gy111210 +
                                           std::sqrt(45. / 8.0) * gy111030));
    gy[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(15.0) * gy111003 - std::sqrt(33.75) * gy111201 -
              std::sqrt(33.75) * gy111021);
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(90.) * gy111102 - (std::sqrt(45. / 8.0) * gy111120 +
                                           std::sqrt(45. / 8.0) * gy111300));
    gy[(Ai + 1) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(225. / 4.) * gy111201 - std::sqrt(225. / 4.) * gy111021);
    gy[(Ai + 1) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(75. / 8.0) * gy111300 - std::sqrt(675. / 8.0) * gy111120);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15. / 64.) * gy030030 - std::sqrt(135. / 64.) * gy030210 +
         std::sqrt(15. / 64.) * gy210030 - std::sqrt(135. / 64.) * gy210210 -
         std::sqrt(30. / 8.0) * gy012030 + std::sqrt(270. / 8.0) * gy012210);
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gy012111 - (std::sqrt(45. / 8.0) * gy210111 +
                                           std::sqrt(45. / 8.0) * gy030111));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(9. / 64.) * gy030030 + std::sqrt(9. / 64.) * gy030210 -
              std::sqrt(18. / 8.0) * gy030012 + std::sqrt(9. / 64.) * gy210030 +
              std::sqrt(9. / 64.) * gy210210 - std::sqrt(18. / 8.0) * gy210012 -
              std::sqrt(18. / 8.0) * gy012030 -
              std::sqrt(18. / 8.0) * gy012210 + std::sqrt(36.) * gy012012);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(6.75 / 8.0) * gy030201 - std::sqrt(3.0 / 8.0) * gy030003 +
         std::sqrt(6.75 / 8.0) * gy030021 - std::sqrt(3.0 / 8.0) * gy210003 +
         std::sqrt(6.75 / 8.0) * gy210201 + std::sqrt(6.75 / 8.0) * gy210021 +
         std::sqrt(6.0) * gy012003 - std::sqrt(13.5) * gy012201 -
         std::sqrt(13.5) * gy012021);
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(9. / 64.) * gy030300 + std::sqrt(9. / 64.) * gy030120 -
              std::sqrt(18. / 8.0) * gy030102 + std::sqrt(9. / 64.) * gy210300 +
              std::sqrt(9. / 64.) * gy210120 - std::sqrt(18. / 8.0) * gy210102 -
              std::sqrt(18. / 8.0) * gy012300 -
              std::sqrt(18. / 8.0) * gy012120 + std::sqrt(36.) * gy012102);
    gy[(Ai + 2) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(45. / 32.) * gy030021 - std::sqrt(45. / 32.) * gy030201 -
         std::sqrt(45. / 32.) * gy210201 + std::sqrt(45. / 32.) * gy210021 +
         std::sqrt(90. / 4.) * gy012201 - std::sqrt(90. / 4.) * gy012021);
    gy[(Ai + 2) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(135. / 64.) * gy030120 - std::sqrt(15. / 64.) * gy030300 -
         std::sqrt(15. / 64.) * gy210300 + std::sqrt(135. / 64.) * gy210120 +
         std::sqrt(30. / 8.0) * gy012300 - std::sqrt(270. / 8.0) * gy012120);
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gy003210 - std::sqrt(5.0 / 8.0) * gy003030 +
         std::sqrt(11.25 / 8.0) * gy201030 -
         std::sqrt(101.25 / 8.0) * gy201210 +
         std::sqrt(11.25 / 8.0) * gy021030 -
         std::sqrt(101.25 / 8.0) * gy021210);
    gy[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gy003111 - std::sqrt(33.75) * gy201111 -
              std::sqrt(33.75) * gy021111);
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(6.0) * gy003012 -
         (std::sqrt(3.0 / 8.0) * gy003210 + std::sqrt(3.0 / 8.0) * gy003030) +
         std::sqrt(6.75 / 8.0) * gy201030 + std::sqrt(6.75 / 8.0) * gy201210 -
         std::sqrt(13.5) * gy201012 + std::sqrt(6.75 / 8.0) * gy021030 +
         std::sqrt(6.75 / 8.0) * gy021210 - std::sqrt(13.5) * gy021012);
    gy[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (gy003003 - 1.5 * gy003201 - 1.5 * gy003021 - 1.5 * gy201003 +
              2.25 * gy201201 + 2.25 * gy201021 - 1.5 * gy021003 +
              2.25 * gy021201 + 2.25 * gy021021);
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(6.0) * gy003102 -
         (std::sqrt(3.0 / 8.0) * gy003120 + std::sqrt(3.0 / 8.0) * gy003300) +
         std::sqrt(6.75 / 8.0) * gy201300 + std::sqrt(6.75 / 8.0) * gy201120 -
         std::sqrt(13.5) * gy201102 + std::sqrt(6.75 / 8.0) * gy021300 +
         std::sqrt(6.75 / 8.0) * gy021120 - std::sqrt(13.5) * gy021102);
    gy[(Ai + 3) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy003201 - std::sqrt(15.0 / 4.) * gy003021 -
         std::sqrt(33.75 / 4.) * gy201201 + std::sqrt(33.75 / 4.) * gy201021 -
         std::sqrt(33.75 / 4.) * gy021201 + std::sqrt(33.75 / 4.) * gy021021);
    gy[(Ai + 3) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy003300 - std::sqrt(45.0 / 8.0) * gy003120 -
         std::sqrt(11.25 / 8.0) * gy201300 +
         std::sqrt(101.25 / 8.0) * gy201120 -
         std::sqrt(11.25 / 8.0) * gy021300 +
         std::sqrt(101.25 / 8.0) * gy021120);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15. / 64.) * gy300030 - std::sqrt(135. / 64.) * gy300210 +
         std::sqrt(15. / 64.) * gy120030 - std::sqrt(135. / 64.) * gy120210 -
         std::sqrt(30. / 8.0) * gy102030 + std::sqrt(270. / 8.0) * gy102210);
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gy102111 - (std::sqrt(45. / 8.0) * gy120111 +
                                           std::sqrt(45. / 8.0) * gy300111));
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(9. / 64.) * gy300030 + std::sqrt(9. / 64.) * gy300210 -
              std::sqrt(18. / 8.0) * gy300012 + std::sqrt(9. / 64.) * gy120030 +
              std::sqrt(9. / 64.) * gy120210 - std::sqrt(18. / 8.0) * gy120012 -
              std::sqrt(18. / 8.0) * gy102030 -
              std::sqrt(18. / 8.0) * gy102210 + std::sqrt(36.) * gy102012);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(6.75 / 8.0) * gy300201 - std::sqrt(3.0 / 8.0) * gy300003 +
         std::sqrt(6.75 / 8.0) * gy300021 - std::sqrt(3.0 / 8.0) * gy120003 +
         std::sqrt(6.75 / 8.0) * gy120201 + std::sqrt(6.75 / 8.0) * gy120021 +
         std::sqrt(6.0) * gy102003 - std::sqrt(13.5) * gy102201 -
         std::sqrt(13.5) * gy102021);
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(9. / 64.) * gy300300 + std::sqrt(9. / 64.) * gy300120 -
              std::sqrt(18. / 8.0) * gy300102 + std::sqrt(9. / 64.) * gy120300 +
              std::sqrt(9. / 64.) * gy120120 - std::sqrt(18. / 8.0) * gy120102 -
              std::sqrt(18. / 8.0) * gy102300 -
              std::sqrt(18. / 8.0) * gy102120 + std::sqrt(36.) * gy102102);
    gy[(Ai + 4) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(45. / 32.) * gy300021 - std::sqrt(45. / 32.) * gy300201 -
         std::sqrt(45. / 32.) * gy120201 + std::sqrt(45. / 32.) * gy120021 +
         std::sqrt(90. / 4.) * gy102201 - std::sqrt(90. / 4.) * gy102021);
    gy[(Ai + 4) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(135. / 64.) * gy300120 - std::sqrt(15. / 64.) * gy300300 -
         std::sqrt(15. / 64.) * gy120300 + std::sqrt(135. / 64.) * gy120120 +
         std::sqrt(30. / 8.0) * gy102300 - std::sqrt(270. / 8.0) * gy102120);
    gy[(Ai + 5) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(675. / 32.) * gy201210 - std::sqrt(75. / 32.) * gy201030 +
         std::sqrt(75. / 32.) * gy021030 - std::sqrt(675. / 32.) * gy021210);
    gy[(Ai + 5) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(225. / 4.) * gy201111 - std::sqrt(225. / 4.) * gy021111);
    gy[(Ai + 5) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(90. / 4.) * gy201012 -
         (std::sqrt(45. / 32.) * gy201210 + std::sqrt(45. / 32.) * gy201030) +
         std::sqrt(45. / 32.) * gy021030 + std::sqrt(45. / 32.) * gy021210 -
         std::sqrt(90. / 4.) * gy021012);
    gy[(Ai + 5) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy201003 - std::sqrt(33.75 / 4.) * gy201201 -
         std::sqrt(33.75 / 4.) * gy201021 - std::sqrt(15.0 / 4.) * gy021003 +
         std::sqrt(33.75 / 4.) * gy021201 + std::sqrt(33.75 / 4.) * gy021021);
    gy[(Ai + 5) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(90. / 4.) * gy201102 -
         (std::sqrt(45. / 32.) * gy201120 + std::sqrt(45. / 32.) * gy201300) +
         std::sqrt(45. / 32.) * gy021300 + std::sqrt(45. / 32.) * gy021120 -
         std::sqrt(90. / 4.) * gy021102);
    gy[(Ai + 5) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(225. / 16.) * gy201201 - std::sqrt(225. / 16.) * gy201021 -
         std::sqrt(225. / 16.) * gy021201 + std::sqrt(225. / 16.) * gy021021);
    gy[(Ai + 5) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(75. / 32.) * gy201300 - std::sqrt(675. / 32.) * gy201120 -
         std::sqrt(75. / 32.) * gy021300 + std::sqrt(675. / 32.) * gy021120);
    gy[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(225. / 64.) * gy300210 - std::sqrt(25. / 64.) * gy300030 +
         std::sqrt(225. / 64.) * gy120030 - std::sqrt(2025. / 64.) * gy120210);
    gy[(Ai + 6) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(75. / 8.0) * gy300111 - std::sqrt(675. / 8.0) * gy120111);
    gy[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(30. / 8.0) * gy300012 -
         (std::sqrt(15. / 64.) * gy300210 + std::sqrt(15. / 64.) * gy300030) +
         std::sqrt(135. / 64.) * gy120030 + std::sqrt(135. / 64.) * gy120210 -
         std::sqrt(270. / 8.0) * gy120012);
    gy[(Ai + 6) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy300003 - std::sqrt(11.25 / 8.0) * gy300201 -
         std::sqrt(11.25 / 8.0) * gy300021 - std::sqrt(45.0 / 8.0) * gy120003 +
         std::sqrt(101.25 / 8.0) * gy120201 +
         std::sqrt(101.25 / 8.0) * gy120021);
    gy[(Ai + 6) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(30. / 8.0) * gy300102 -
         (std::sqrt(15. / 64.) * gy300120 + std::sqrt(15. / 64.) * gy300300) +
         std::sqrt(135. / 64.) * gy120300 + std::sqrt(135. / 64.) * gy120120 -
         std::sqrt(270. / 8.0) * gy120102);
    gy[(Ai + 6) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(75. / 32.) * gy300201 - std::sqrt(75. / 32.) * gy300021 -
         std::sqrt(675. / 32.) * gy120201 + std::sqrt(675. / 32.) * gy120021);
    gy[(Ai + 6) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(25. / 64.) * gy300300 - std::sqrt(225. / 64.) * gy300120 -
         std::sqrt(225. / 64.) * gy120300 + std::sqrt(2025. / 64.) * gy120120);
    const double gz300300 = C31730 * C33031 * C31446 +
                            C31408 * C31511 * C31446 +
                            (C31408 * C33031 * C33484) / 2.0;
    const double gz300030 = C31689 * C31734 * C31446 +
                            (2 * C31426 * C31401 * C31825) / C31411 +
                            (C31401 * C31734 * C33484) / 2.0;
    const double gz300003 = C31689 * C33031 * C31915 +
                            C31401 * C31511 * C31915 -
                            (C31401 * C33031 * C33504) / 2.0;
    const double gz300210 = C31726 * C33188 * C31446 +
                            C31404 * C31786 * C31446 +
                            (C31404 * C33188 * C33262) / 2.0;
    const double gz300201 = C31726 * C33031 * C31875 +
                            C31404 * C31511 * C31875 -
                            (C31404 * C33031 * C31924) / 2.0;
    const double gz300021 = C31689 * C33221 * C31875 +
                            C31401 * C31816 * C31875 -
                            (C31401 * C33221 * C31924) / 2.0;
    const double gz300120 = C31716 * C33221 * C31446 +
                            C31402 * C31816 * C31446 +
                            (C31402 * C33221 * C33262) / 2.0;
    const double gz300102 = C31716 * C33031 * C31894 +
                            C31402 * C31511 * C31894 -
                            (C31402 * C33031 * C33420) / 2.0;
    const double gz300012 = C31689 * C33188 * C31894 +
                            C31401 * C31786 * C31894 -
                            (C31401 * C33188 * C33420) / 2.0;
    const double gz300111 = C31716 * C33188 * C31875 +
                            C31402 * C31786 * C31875 -
                            (C31402 * C33188 * C31924) / 2.0;
    const double gz030300 = (2 * C31426 * C31944 * C32075) / C31411 +
                            C31946 * C32076 * C31446 +
                            (C31946 * C31944 * C33262) / 2.0;
    const double gz030030 = C31517 * C32080 * C31446 +
                            C31398 * C32284 * C31446 +
                            (C31398 * C32080 * C33262) / 2.0;
    const double gz030003 = C31517 * C31944 * C31915 +
                            C31398 * C32076 * C31915 -
                            (C31398 * C31944 * C33504) / 2.0;
    const double gz030210 = C32065 * C33097 * C31446 +
                            C33223 * C32209 * C31446 +
                            (C33223 * C33097 * C33262) / 2.0;
    const double gz030201 = C32065 * C31944 * C31875 +
                            C33223 * C32076 * C31875 -
                            (C33223 * C31944 * C31924) / 2.0;
    const double gz030021 = C31517 * C33225 * C31875 +
                            C31398 * C32270 * C31875 -
                            (C31398 * C33225 * C31924) / 2.0;
    const double gz030120 = C32034 * C33225 * C31446 +
                            C33191 * C32270 * C31446 +
                            (C33191 * C33225 * C33262) / 2.0;
    const double gz030102 = C32034 * C31944 * C31894 +
                            C33191 * C32076 * C31894 -
                            (C33191 * C31944 * C33420) / 2.0;
    const double gz030012 = C31517 * C33097 * C31894 +
                            C31398 * C32209 * C31894 -
                            (C31398 * C33097 * C33420) / 2.0;
    const double gz030111 = C32034 * C33097 * C31875 +
                            C33191 * C32209 * C31875 -
                            (C33191 * C33097 * C31924) / 2.0;
    const double gz003300 = (C32354 * C33031 * C32075) / C31411 +
                            C31946 * C31511 * C32354 +
                            (C31946 * C33031 * C33276) / 2.0;
    const double gz003030 = C31517 * C31734 * C32354 +
                            (C32354 * C31398 * C31825) / C31411 +
                            (C31398 * C31734 * C33276) / 2.0;
    const double gz003003 =
        C31517 * C33031 * C32564 + C31398 * C31511 * C32564 -
        (C31398 * C33031 *
         ((C33426 * C31834) / C31411 +
          (3 * C33427 + 2 * C32565 +
           6 * ae *
               ((C32551 * C31834) / C31411 +
                (3 * C32514 + C32511 + 4 * ae * C32461) / C31428)) /
              C31428)) /
            2.0;
    const double gz003210 = C32065 * C33188 * C32354 +
                            C33223 * C31786 * C32354 +
                            (C33223 * C33188 * C33276) / 2.0;
    const double gz003201 = C32065 * C33031 * C32461 +
                            C33223 * C31511 * C32461 -
                            (C33223 * C33031 * C32565) / 2.0;
    const double gz003021 = C31517 * C33221 * C32461 +
                            C31398 * C31816 * C32461 -
                            (C31398 * C33221 * C32565) / 2.0;
    const double gz003120 = C32034 * C33221 * C32354 +
                            C33191 * C31816 * C32354 +
                            (C33191 * C33221 * C33276) / 2.0;
    const double gz003102 = C32034 * C33031 * C32536 +
                            C33191 * C31511 * C32536 -
                            (C33191 * C33031 * C33426) / 2.0;
    const double gz003012 = C31517 * C33188 * C32536 +
                            C31398 * C31786 * C32536 -
                            (C31398 * C33188 * C33426) / 2.0;
    const double gz003111 = C32034 * C33188 * C32461 +
                            C33191 * C31786 * C32461 -
                            (C33191 * C33188 * C32565) / 2.0;
    const double gz210300 = C32662 * C31407 * C31446 +
                            C32595 * C32030 * C31446 +
                            (C32595 * C31407 * C33262) / 2.0;
    const double gz210030 = C31637 * C32666 * C31446 +
                            C31400 * C32728 * C31446 +
                            (C31400 * C32666 * C33262) / 2.0;
    const double gz210003 = C31637 * C31407 * C31915 +
                            C31400 * C32030 * C31915 -
                            (C31400 * C31407 * C33504) / 2.0;
    const double gz210210 = C31713 * C33135 * C31446 +
                            C33238 * C32213 * C31446 +
                            (C33238 * C33135 * C33262) / 2.0;
    const double gz210201 = C31713 * C31407 * C31875 +
                            C33238 * C32030 * C31875 -
                            (C33238 * C31407 * C31924) / 2.0;
    const double gz210021 = C31637 * C33235 * C31875 +
                            C31400 * C32721 * C31875 -
                            (C31400 * C33235 * C31924) / 2.0;
    const double gz210120 = (2 * C31426 * C33235 * C31680) / C31411 +
                            C31403 * C32721 * C31446 +
                            (C31403 * C33235 * C33262) / 2.0;
    const double gz210102 = (C31894 * C31407 * C31680) / C31411 +
                            C31403 * C32030 * C31894 -
                            (C31403 * C31407 * C33420) / 2.0;
    const double gz210012 = C31637 * C33135 * C31894 +
                            C31400 * C32213 * C31894 -
                            (C31400 * C33135 * C33420) / 2.0;
    const double gz210111 = (C31875 * C33135 * C31680) / C31411 +
                            C31403 * C32213 * C31875 -
                            (C31403 * C33135 * C31924) / 2.0;
    const double gz201300 = C32662 * C33031 * C31876 +
                            C32595 * C31511 * C31876 +
                            (C32595 * C33031 * C33298) / 2.0;
    const double gz201030 = C31637 * C31734 * C31876 +
                            (C31876 * C31400 * C31825) / C31411 +
                            (C31400 * C31734 * C33298) / 2.0;
    const double gz201003 = C31637 * C33031 * C32804 +
                            C31400 * C31511 * C32804 -
                            (C31400 * C33031 * C33508) / 2.0;
    const double gz201210 = C31713 * C33188 * C31876 +
                            C33238 * C31786 * C31876 +
                            (C33238 * C33188 * C33298) / 2.0;
    const double gz201201 = C31713 * C33031 * C32434 +
                            C33238 * C31511 * C32434 -
                            (C33238 * C33031 * C32788) / 2.0;
    const double gz201021 = C31637 * C33221 * C32434 +
                            C31400 * C31816 * C32434 -
                            (C31400 * C33221 * C32788) / 2.0;
    const double gz201120 = (C31876 * C33221 * C31680) / C31411 +
                            C31403 * C31816 * C31876 +
                            (C31403 * C33221 * C33298) / 2.0;
    const double gz201102 = (C32795 * C33031 * C31680) / C31411 +
                            C31403 * C31511 * C32795 -
                            (C31403 * C33031 * C33432) / 2.0;
    const double gz201012 = C31637 * C33188 * C32795 +
                            C31400 * C31786 * C32795 -
                            (C31400 * C33188 * C33432) / 2.0;
    const double gz201111 = (C32434 * C33188 * C31680) / C31411 +
                            C31403 * C31786 * C32434 -
                            (C31403 * C33188 * C32788) / 2.0;
    const double gz021300 = (C31876 * C33224 * C32075) / C31411 +
                            C31946 * C32063 * C31876 +
                            (C31946 * C33224 * C33298) / 2.0;
    const double gz021030 = C31517 * C32834 * C31876 +
                            C31398 * C32866 * C31876 +
                            (C31398 * C32834 * C33298) / 2.0;
    const double gz021003 = C31517 * C33224 * C32804 +
                            C31398 * C32063 * C32804 -
                            (C31398 * C33224 * C33508) / 2.0;
    const double gz021210 = C32065 * C33094 * C31876 +
                            (C31876 * C33223 * C32194) / C31411 +
                            (C33223 * C33094 * C33298) / 2.0;
    const double gz021201 = C32065 * C33224 * C32434 +
                            C33223 * C32063 * C32434 -
                            (C33223 * C33224 * C32788) / 2.0;
    const double gz021021 = C31517 * C33231 * C32434 +
                            C31398 * C32271 * C32434 -
                            (C31398 * C33231 * C32788) / 2.0;
    const double gz021120 = C32034 * C33231 * C31876 +
                            C33191 * C32271 * C31876 +
                            (C33191 * C33231 * C33298) / 2.0;
    const double gz021102 = C32034 * C33224 * C32795 +
                            C33191 * C32063 * C32795 -
                            (C33191 * C33224 * C33432) / 2.0;
    const double gz021012 = C31517 * C33094 * C32795 +
                            (C32795 * C31398 * C32194) / C31411 -
                            (C31398 * C33094 * C33432) / 2.0;
    const double gz021111 = C32034 * C33094 * C32434 +
                            (C32434 * C33191 * C32194) / C31411 -
                            (C33191 * C33094 * C32788) / 2.0;
    const double gz120300 = C32911 * C33224 * C31446 +
                            C32887 * C32063 * C31446 +
                            (C32887 * C33224 * C33262) / 2.0;
    const double gz120030 = C31566 * C32834 * C31446 +
                            C31399 * C32866 * C31446 +
                            (C31399 * C32834 * C33262) / 2.0;
    const double gz120003 = C31566 * C33224 * C31915 +
                            C31399 * C32063 * C31915 -
                            (C31399 * C33224 * C33504) / 2.0;
    const double gz120210 = C32653 * C33094 * C31446 +
                            (2 * C31426 * C33234 * C32194) / C31411 +
                            (C33234 * C33094 * C33262) / 2.0;
    const double gz120201 = C32653 * C33224 * C31875 +
                            C33234 * C32063 * C31875 -
                            (C33234 * C33224 * C31924) / 2.0;
    const double gz120021 = C31566 * C33231 * C31875 +
                            C31399 * C32271 * C31875 -
                            (C31399 * C33231 * C31924) / 2.0;
    const double gz120120 = C31640 * C33231 * C31446 +
                            C33207 * C32271 * C31446 +
                            (C33207 * C33231 * C33262) / 2.0;
    const double gz120102 = C31640 * C33224 * C31894 +
                            C33207 * C32063 * C31894 -
                            (C33207 * C33224 * C33420) / 2.0;
    const double gz120012 = C31566 * C33094 * C31894 +
                            (C31894 * C31399 * C32194) / C31411 -
                            (C31399 * C33094 * C33420) / 2.0;
    const double gz120111 = C31640 * C33094 * C31875 +
                            (C31875 * C33207 * C32194) / C31411 -
                            (C33207 * C33094 * C31924) / 2.0;
    const double gz102300 = C32911 * C33031 * C32340 +
                            C32887 * C31511 * C32340 +
                            (C32887 * C33031 * C33314) / 2.0;
    const double gz102030 = C31566 * C31734 * C32340 +
                            (C32340 * C31399 * C31825) / C31411 +
                            (C31399 * C31734 * C33314) / 2.0;
    const double gz102003 = C31566 * C33031 * C32964 +
                            C31399 * C31511 * C32964 -
                            (C31399 * C33031 * C33511) / 2.0;
    const double gz102210 = C32653 * C33188 * C32340 +
                            C33234 * C31786 * C32340 +
                            (C33234 * C33188 * C33314) / 2.0;
    const double gz102201 = C32653 * C33031 * C32462 +
                            C33234 * C31511 * C32462 -
                            (C33234 * C33031 * C32540) / 2.0;
    const double gz102021 = C31566 * C33221 * C32462 +
                            C31399 * C31816 * C32462 -
                            (C31399 * C33221 * C32540) / 2.0;
    const double gz102120 = C31640 * C33221 * C32340 +
                            C33207 * C31816 * C32340 +
                            (C33207 * C33221 * C33314) / 2.0;
    const double gz102102 = C31640 * C33031 * C32509 +
                            C33207 * C31511 * C32509 -
                            (C33207 * C33031 * C33427) / 2.0;
    const double gz102012 = C31566 * C33188 * C32509 +
                            C31399 * C31786 * C32509 -
                            (C31399 * C33188 * C33427) / 2.0;
    const double gz102111 = C31640 * C33188 * C32462 +
                            C33207 * C31786 * C32462 -
                            (C33207 * C33188 * C32540) / 2.0;
    const double gz012300 = (C32340 * C31407 * C32075) / C31411 +
                            C31946 * C32030 * C32340 +
                            (C31946 * C31407 * C33314) / 2.0;
    const double gz012030 = C31517 * C32666 * C32340 +
                            C31398 * C32728 * C32340 +
                            (C31398 * C32666 * C33314) / 2.0;
    const double gz012003 = C31517 * C31407 * C32964 +
                            C31398 * C32030 * C32964 -
                            (C31398 * C31407 * C33511) / 2.0;
    const double gz012210 = C32065 * C33135 * C32340 +
                            C33223 * C32213 * C32340 +
                            (C33223 * C33135 * C33314) / 2.0;
    const double gz012201 = C32065 * C31407 * C32462 +
                            C33223 * C32030 * C32462 -
                            (C33223 * C31407 * C32540) / 2.0;
    const double gz012021 = C31517 * C33235 * C32462 +
                            C31398 * C32721 * C32462 -
                            (C31398 * C33235 * C32540) / 2.0;
    const double gz012120 = C32034 * C33235 * C32340 +
                            C33191 * C32721 * C32340 +
                            (C33191 * C33235 * C33314) / 2.0;
    const double gz012102 = C32034 * C31407 * C32509 +
                            C33191 * C32030 * C32509 -
                            (C33191 * C31407 * C33427) / 2.0;
    const double gz012012 = C31517 * C33135 * C32509 +
                            C31398 * C32213 * C32509 -
                            (C31398 * C33135 * C33427) / 2.0;
    const double gz012111 = C32034 * C33135 * C32462 +
                            C33191 * C32213 * C32462 -
                            (C33191 * C33135 * C32540) / 2.0;
    const double gz111300 = C32911 * C31407 * C31876 +
                            C32887 * C32030 * C31876 +
                            (C32887 * C31407 * C33298) / 2.0;
    const double gz111030 = C31566 * C32666 * C31876 +
                            C31399 * C32728 * C31876 +
                            (C31399 * C32666 * C33298) / 2.0;
    const double gz111003 = C31566 * C31407 * C32804 +
                            C31399 * C32030 * C32804 -
                            (C31399 * C31407 * C33508) / 2.0;
    const double gz111210 = C32653 * C33135 * C31876 +
                            C33234 * C32213 * C31876 +
                            (C33234 * C33135 * C33298) / 2.0;
    const double gz111201 = C32653 * C31407 * C32434 +
                            C33234 * C32030 * C32434 -
                            (C33234 * C31407 * C32788) / 2.0;
    const double gz111021 = C31566 * C33235 * C32434 +
                            C31399 * C32721 * C32434 -
                            (C31399 * C33235 * C32788) / 2.0;
    const double gz111120 = C31640 * C33235 * C31876 +
                            C33207 * C32721 * C31876 +
                            (C33207 * C33235 * C33298) / 2.0;
    const double gz111102 = C31640 * C31407 * C32795 +
                            C33207 * C32030 * C32795 -
                            (C33207 * C31407 * C33432) / 2.0;
    const double gz111012 = C31566 * C33135 * C32795 +
                            C31399 * C32213 * C32795 -
                            (C31399 * C33135 * C33432) / 2.0;
    const double gz111111 = C31640 * C33135 * C32434 +
                            C33207 * C32213 * C32434 -
                            (C33207 * C33135 * C32788) / 2.0;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(25. / 64.) * gz030030 - std::sqrt(225. / 64.) * gz030210 -
         std::sqrt(225. / 64.) * gz210030 + std::sqrt(2025. / 64.) * gz210210);
    gz[(Ai + 0) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(675. / 8.0) * gz210111 - std::sqrt(75. / 8.0) * gz030111);
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(15. / 64.) * gz030030 + std::sqrt(15. / 64.) * gz030210 -
         std::sqrt(30. / 8.0) * gz030012 - std::sqrt(135. / 64.) * gz210030 -
         std::sqrt(135. / 64.) * gz210210 + std::sqrt(270. / 8.0) * gz210012);
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(11.25 / 8.0) * gz030201 - std::sqrt(5.0 / 8.0) * gz030003 +
         std::sqrt(11.25 / 8.0) * gz030021 + std::sqrt(45. / 8.0) * gz210003 -
         std::sqrt(101.25 / 8.0) * gz210201 -
         std::sqrt(101.25 / 8.0) * gz210021);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(15. / 64.) * gz030300 + std::sqrt(15. / 64.) * gz030120 -
         std::sqrt(30. / 8.0) * gz030102 - std::sqrt(135. / 64.) * gz210300 -
         std::sqrt(135. / 64.) * gz210120 + std::sqrt(270. / 8.0) * gz210102);
    gz[(Ai + 0) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(75. / 32.) * gz030021 - std::sqrt(75. / 32.) * gz030201 +
         std::sqrt(675. / 32.) * gz210201 - std::sqrt(675. / 32.) * gz210021);
    gz[(Ai + 0) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(225. / 64.) * gz030120 - std::sqrt(25. / 64.) * gz030300 +
         std::sqrt(225. / 64.) * gz210300 - std::sqrt(2025. / 64.) * gz210120);
    gz[(Ai + 1) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(675. / 8.0) * gz111210 - std::sqrt(75. / 8.0) * gz111030);
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(225.) * gz111111;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(90.) * gz111012 - (std::sqrt(45. / 8.0) * gz111210 +
                                           std::sqrt(45. / 8.0) * gz111030));
    gz[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(15.0) * gz111003 - std::sqrt(33.75) * gz111201 -
              std::sqrt(33.75) * gz111021);
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(90.) * gz111102 - (std::sqrt(45. / 8.0) * gz111120 +
                                           std::sqrt(45. / 8.0) * gz111300));
    gz[(Ai + 1) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(225. / 4.) * gz111201 - std::sqrt(225. / 4.) * gz111021);
    gz[(Ai + 1) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(75. / 8.0) * gz111300 - std::sqrt(675. / 8.0) * gz111120);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15. / 64.) * gz030030 - std::sqrt(135. / 64.) * gz030210 +
         std::sqrt(15. / 64.) * gz210030 - std::sqrt(135. / 64.) * gz210210 -
         std::sqrt(30. / 8.0) * gz012030 + std::sqrt(270. / 8.0) * gz012210);
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gz012111 - (std::sqrt(45. / 8.0) * gz210111 +
                                           std::sqrt(45. / 8.0) * gz030111));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(9. / 64.) * gz030030 + std::sqrt(9. / 64.) * gz030210 -
              std::sqrt(18. / 8.0) * gz030012 + std::sqrt(9. / 64.) * gz210030 +
              std::sqrt(9. / 64.) * gz210210 - std::sqrt(18. / 8.0) * gz210012 -
              std::sqrt(18. / 8.0) * gz012030 -
              std::sqrt(18. / 8.0) * gz012210 + std::sqrt(36.) * gz012012);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(6.75 / 8.0) * gz030201 - std::sqrt(3.0 / 8.0) * gz030003 +
         std::sqrt(6.75 / 8.0) * gz030021 - std::sqrt(3.0 / 8.0) * gz210003 +
         std::sqrt(6.75 / 8.0) * gz210201 + std::sqrt(6.75 / 8.0) * gz210021 +
         std::sqrt(6.0) * gz012003 - std::sqrt(13.5) * gz012201 -
         std::sqrt(13.5) * gz012021);
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(9. / 64.) * gz030300 + std::sqrt(9. / 64.) * gz030120 -
              std::sqrt(18. / 8.0) * gz030102 + std::sqrt(9. / 64.) * gz210300 +
              std::sqrt(9. / 64.) * gz210120 - std::sqrt(18. / 8.0) * gz210102 -
              std::sqrt(18. / 8.0) * gz012300 -
              std::sqrt(18. / 8.0) * gz012120 + std::sqrt(36.) * gz012102);
    gz[(Ai + 2) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(45. / 32.) * gz030021 - std::sqrt(45. / 32.) * gz030201 -
         std::sqrt(45. / 32.) * gz210201 + std::sqrt(45. / 32.) * gz210021 +
         std::sqrt(90. / 4.) * gz012201 - std::sqrt(90. / 4.) * gz012021);
    gz[(Ai + 2) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(135. / 64.) * gz030120 - std::sqrt(15. / 64.) * gz030300 -
         std::sqrt(15. / 64.) * gz210300 + std::sqrt(135. / 64.) * gz210120 +
         std::sqrt(30. / 8.0) * gz012300 - std::sqrt(270. / 8.0) * gz012120);
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gz003210 - std::sqrt(5.0 / 8.0) * gz003030 +
         std::sqrt(11.25 / 8.0) * gz201030 -
         std::sqrt(101.25 / 8.0) * gz201210 +
         std::sqrt(11.25 / 8.0) * gz021030 -
         std::sqrt(101.25 / 8.0) * gz021210);
    gz[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gz003111 - std::sqrt(33.75) * gz201111 -
              std::sqrt(33.75) * gz021111);
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(6.0) * gz003012 -
         (std::sqrt(3.0 / 8.0) * gz003210 + std::sqrt(3.0 / 8.0) * gz003030) +
         std::sqrt(6.75 / 8.0) * gz201030 + std::sqrt(6.75 / 8.0) * gz201210 -
         std::sqrt(13.5) * gz201012 + std::sqrt(6.75 / 8.0) * gz021030 +
         std::sqrt(6.75 / 8.0) * gz021210 - std::sqrt(13.5) * gz021012);
    gz[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (gz003003 - 1.5 * gz003201 - 1.5 * gz003021 - 1.5 * gz201003 +
              2.25 * gz201201 + 2.25 * gz201021 - 1.5 * gz021003 +
              2.25 * gz021201 + 2.25 * gz021021);
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(6.0) * gz003102 -
         (std::sqrt(3.0 / 8.0) * gz003120 + std::sqrt(3.0 / 8.0) * gz003300) +
         std::sqrt(6.75 / 8.0) * gz201300 + std::sqrt(6.75 / 8.0) * gz201120 -
         std::sqrt(13.5) * gz201102 + std::sqrt(6.75 / 8.0) * gz021300 +
         std::sqrt(6.75 / 8.0) * gz021120 - std::sqrt(13.5) * gz021102);
    gz[(Ai + 3) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz003201 - std::sqrt(15.0 / 4.) * gz003021 -
         std::sqrt(33.75 / 4.) * gz201201 + std::sqrt(33.75 / 4.) * gz201021 -
         std::sqrt(33.75 / 4.) * gz021201 + std::sqrt(33.75 / 4.) * gz021021);
    gz[(Ai + 3) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz003300 - std::sqrt(45.0 / 8.0) * gz003120 -
         std::sqrt(11.25 / 8.0) * gz201300 +
         std::sqrt(101.25 / 8.0) * gz201120 -
         std::sqrt(11.25 / 8.0) * gz021300 +
         std::sqrt(101.25 / 8.0) * gz021120);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15. / 64.) * gz300030 - std::sqrt(135. / 64.) * gz300210 +
         std::sqrt(15. / 64.) * gz120030 - std::sqrt(135. / 64.) * gz120210 -
         std::sqrt(30. / 8.0) * gz102030 + std::sqrt(270. / 8.0) * gz102210);
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(90.) * gz102111 - (std::sqrt(45. / 8.0) * gz120111 +
                                           std::sqrt(45. / 8.0) * gz300111));
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(9. / 64.) * gz300030 + std::sqrt(9. / 64.) * gz300210 -
              std::sqrt(18. / 8.0) * gz300012 + std::sqrt(9. / 64.) * gz120030 +
              std::sqrt(9. / 64.) * gz120210 - std::sqrt(18. / 8.0) * gz120012 -
              std::sqrt(18. / 8.0) * gz102030 -
              std::sqrt(18. / 8.0) * gz102210 + std::sqrt(36.) * gz102012);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(6.75 / 8.0) * gz300201 - std::sqrt(3.0 / 8.0) * gz300003 +
         std::sqrt(6.75 / 8.0) * gz300021 - std::sqrt(3.0 / 8.0) * gz120003 +
         std::sqrt(6.75 / 8.0) * gz120201 + std::sqrt(6.75 / 8.0) * gz120021 +
         std::sqrt(6.0) * gz102003 - std::sqrt(13.5) * gz102201 -
         std::sqrt(13.5) * gz102021);
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(9. / 64.) * gz300300 + std::sqrt(9. / 64.) * gz300120 -
              std::sqrt(18. / 8.0) * gz300102 + std::sqrt(9. / 64.) * gz120300 +
              std::sqrt(9. / 64.) * gz120120 - std::sqrt(18. / 8.0) * gz120102 -
              std::sqrt(18. / 8.0) * gz102300 -
              std::sqrt(18. / 8.0) * gz102120 + std::sqrt(36.) * gz102102);
    gz[(Ai + 4) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(45. / 32.) * gz300021 - std::sqrt(45. / 32.) * gz300201 -
         std::sqrt(45. / 32.) * gz120201 + std::sqrt(45. / 32.) * gz120021 +
         std::sqrt(90. / 4.) * gz102201 - std::sqrt(90. / 4.) * gz102021);
    gz[(Ai + 4) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(135. / 64.) * gz300120 - std::sqrt(15. / 64.) * gz300300 -
         std::sqrt(15. / 64.) * gz120300 + std::sqrt(135. / 64.) * gz120120 +
         std::sqrt(30. / 8.0) * gz102300 - std::sqrt(270. / 8.0) * gz102120);
    gz[(Ai + 5) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(675. / 32.) * gz201210 - std::sqrt(75. / 32.) * gz201030 +
         std::sqrt(75. / 32.) * gz021030 - std::sqrt(675. / 32.) * gz021210);
    gz[(Ai + 5) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(225. / 4.) * gz201111 - std::sqrt(225. / 4.) * gz021111);
    gz[(Ai + 5) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(90. / 4.) * gz201012 -
         (std::sqrt(45. / 32.) * gz201210 + std::sqrt(45. / 32.) * gz201030) +
         std::sqrt(45. / 32.) * gz021030 + std::sqrt(45. / 32.) * gz021210 -
         std::sqrt(90. / 4.) * gz021012);
    gz[(Ai + 5) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz201003 - std::sqrt(33.75 / 4.) * gz201201 -
         std::sqrt(33.75 / 4.) * gz201021 - std::sqrt(15.0 / 4.) * gz021003 +
         std::sqrt(33.75 / 4.) * gz021201 + std::sqrt(33.75 / 4.) * gz021021);
    gz[(Ai + 5) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(90. / 4.) * gz201102 -
         (std::sqrt(45. / 32.) * gz201120 + std::sqrt(45. / 32.) * gz201300) +
         std::sqrt(45. / 32.) * gz021300 + std::sqrt(45. / 32.) * gz021120 -
         std::sqrt(90. / 4.) * gz021102);
    gz[(Ai + 5) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(225. / 16.) * gz201201 - std::sqrt(225. / 16.) * gz201021 -
         std::sqrt(225. / 16.) * gz021201 + std::sqrt(225. / 16.) * gz021021);
    gz[(Ai + 5) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(75. / 32.) * gz201300 - std::sqrt(675. / 32.) * gz201120 -
         std::sqrt(75. / 32.) * gz021300 + std::sqrt(675. / 32.) * gz021120);
    gz[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(225. / 64.) * gz300210 - std::sqrt(25. / 64.) * gz300030 +
         std::sqrt(225. / 64.) * gz120030 - std::sqrt(2025. / 64.) * gz120210);
    gz[(Ai + 6) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(75. / 8.0) * gz300111 - std::sqrt(675. / 8.0) * gz120111);
    gz[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(30. / 8.0) * gz300012 -
         (std::sqrt(15. / 64.) * gz300210 + std::sqrt(15. / 64.) * gz300030) +
         std::sqrt(135. / 64.) * gz120030 + std::sqrt(135. / 64.) * gz120210 -
         std::sqrt(270. / 8.0) * gz120012);
    gz[(Ai + 6) * matrix_size + Bi + 3] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz300003 - std::sqrt(11.25 / 8.0) * gz300201 -
         std::sqrt(11.25 / 8.0) * gz300021 - std::sqrt(45.0 / 8.0) * gz120003 +
         std::sqrt(101.25 / 8.0) * gz120201 +
         std::sqrt(101.25 / 8.0) * gz120021);
    gz[(Ai + 6) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(30. / 8.0) * gz300102 -
         (std::sqrt(15. / 64.) * gz300120 + std::sqrt(15. / 64.) * gz300300) +
         std::sqrt(135. / 64.) * gz120300 + std::sqrt(135. / 64.) * gz120120 -
         std::sqrt(270. / 8.0) * gz120102);
    gz[(Ai + 6) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(75. / 32.) * gz300201 - std::sqrt(75. / 32.) * gz300021 -
         std::sqrt(675. / 32.) * gz120201 + std::sqrt(675. / 32.) * gz120021);
    gz[(Ai + 6) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(25. / 64.) * gz300300 - std::sqrt(225. / 64.) * gz300120 -
         std::sqrt(225. / 64.) * gz120300 + std::sqrt(2025. / 64.) * gz120120);
}
