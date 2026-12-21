/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_22(double ae,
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
    const double C9055 = ae + be;
    const double C9058 = Pi / C9055;
    const double C9059 = std::sqrt(C9058);
    const double C9062 = std::pow(C9055, 2);
    const double C9061 = be * xAB;
    const double C9070 = C9059 * C9061;
    const double C9069 = ae * xAB;
    const double C9068 = 2. * C9055;
    const double C9067 = std::pow(C9061, 2);
    const double C9072 = C9059 / C9068;
    const double C9071 = C9059 * C9067;
    const double C9073 = C9071 / C9062;
    const double C9074 = C9073 + C9072;
    const double C9085 = ae * yAB;
    const double C9084 = be * yAB;
    const double C9087 = C9059 * C9084;
    const double C9086 = std::pow(C9084, 2);
    const double C9088 = C9059 * C9086;
    const double C9089 = C9088 / C9062;
    const double C9090 = C9089 + C9072;
    const double C9095 = ae * zAB;
    const double C9094 = be * zAB;
    const double C9097 = C9059 * C9094;
    const double C9096 = std::pow(C9094, 2);
    const double C9098 = C9059 * C9096;
    const double C9099 = C9098 / C9062;
    const double C9100 = C9099 + C9072;
    const double C9124 = C9095 * C9097;
    const double C9123 = -2. * C9097;
    const double C9122 = C9100 * C9095;
    const double C9121 = C9085 * C9087;
    const double C9120 = -2. * C9087;
    const double C9119 = C9090 * C9085;
    const double C9118 = C9059 * C9069;
    const double C9117 = ae * zAB;
    const double C9116 = ae * yAB;
    const double C9115 = be * zAB;
    const double C9114 = C9069 * C9070;
    const double C9113 = be * yAB;
    const double C9112 = 2. * C9062;
    const double C9111 = 2. * C9055;
    const double C9110 = be * xAB;
    const double C9109 = Pi / C9055;
    const double C9134 = C9124 / C9062;
    const double C9133 = C9123 / C9112;
    const double C9132 = C9122 / C9055;
    const double C9131 = C9121 / C9062;
    const double C9130 = C9120 / C9112;
    const double C9129 = C9119 / C9055;
    const double C9128 = C9118 / C9055;
    const double C9127 = C9114 / C9062;
    const double C9126 = C9059 / C9111;
    const double C9125 = std::sqrt(C9109);
    const double C9139 = C9072 - C9134;
    const double C9138 = C9132 + C9133;
    const double C9137 = C9072 - C9131;
    const double C9136 = C9129 + C9130;
    const double C9135 = C9072 - C9127;
    const double C8322 = -(C9125 * C9110) / C9055;
    const double C8324 =
        (C9059 * std::pow(C9110, 2)) / std::pow(C9055, 2) + C9126;
    const double C8325 =
        (((C9059 * std::pow(C9061, 2)) / C9062 + C9126) * ae * xAB) / C9055 +
        (-2. * C9059 * C9061) / C9112;
    const double C8328 = -(C9059 * C9113) / C9055;
    const double C8329 =
        (((C9074 * C9069) / C9055 + (-2. * C9070) / C9112) * C9069) / C9055 +
        (2 * C9135 + C9074) / C9068;
    const double C8330 = -(C9059 * C9115) / C9055;
    const double C8507 = (C9059 * std::pow(C9116, 2)) / C9062 + C9072;
    const double C8508 = (C9059 * C9116) / C9055;
    const double C8567 = (C9059 * std::pow(C9117, 2)) / C9062 + C9072;
    const double C8568 = (C9059 * C9117) / C9055;
    const double C8634 = (C9059 * std::pow(C9113, 2)) / C9062 + C9072;
    const double C8635 = (C9059 * std::pow(C9069, 2)) / C9062 + C9072;
    const double C8702 = (C9136 * C9085) / C9055 + (2 * C9137 + C9090) / C9068;
    const double C8801 = (C9059 * std::pow(C9115, 2)) / C9062 + C9072;
    const double C8835 = (C9138 * C9095) / C9055 + (2 * C9139 + C9100) / C9068;
    const double C8933 =
        (C9135 * C9069) / C9055 + (C9128 - C9070 / C9055) / C9068;
    const double C8963 = (C9137 * C9085) / C9055 +
                         ((C9059 * C9085) / C9055 - C9087 / C9055) / C9068;
    const double C9006 = (C9139 * C9095) / C9055 +
                         ((C9059 * C9095) / C9055 - C9097 / C9055) / C9068;
    const double C8343 = ae * C8330;
    const double C8342 = ae * C8328;
    const double C8341 = be * zAB;
    const double C8340 = be * yAB;
    const double C8339 = std::pow(ae, 2);
    const double C8338 = ae * C8325;
    const double C8337 = ae * C8324;
    const double C8336 = ae * xAB;
    const double C8335 = be * xAB;
    const double C8334 = be * C9125;
    const double C8333 = ae + be;
    const double C8332 = be * C8322;
    const double C8331 = ae * C8322;
    const double C8359 = 2 * C8343;
    const double C8358 = 2 * C8342;
    const double C8357 = std::pow(C8335, 2);
    const double C8356 = std::pow(C8333, 2);
    const double C8355 = C8335 / C8333;
    const double C8354 = C8341 / C8333;
    const double C8353 = Pi / C8333;
    const double C8352 = C8340 / C8333;
    const double C8351 = 2 * C8338;
    const double C8350 = 4. * C8331;
    const double C8349 = 2 * C8337;
    const double C8348 = C8331 * C8335;
    const double C8347 = 2 * C8334;
    const double C8346 = 2. * C8333;
    const double C8345 = 2 * C8332;
    const double C8344 = 2 * C8331;
    const double C8370 = 2. * C8356;
    const double C8369 = std::pow(C8355, 2);
    const double C8368 = std::pow(C8354, 2);
    const double C8367 = be * C8344;
    const double C8366 = std::sqrt(C8353);
    const double C8365 = 1 / C8346;
    const double C8364 = std::pow(C8352, 2);
    const double C8363 = C8350 / C8346;
    const double C8362 = 2 * C8348;
    const double C8361 = -C8347;
    const double C8360 = C8344 - C8345;
    const double C8380 = C8366 / C8346;
    const double C8379 = C8366 * C8357;
    const double C8378 = C8366 * C8335;
    const double C8377 = C8369 + C8365;
    const double C8376 = C8368 + C8365;
    const double C8375 = 4 * C8367;
    const double C8374 = C8364 + C8365;
    const double C8373 = C8362 / C8333;
    const double C8372 = C8361 / C8346;
    const double C8371 = C8360 / C8346;
    const double C8389 = C8336 * C8378;
    const double C8388 = -2. * C8378;
    const double C8387 = C8379 / C8356;
    const double C8386 = ae * C8378;
    const double C8385 = C8339 * C8377;
    const double C8384 = C8339 * C8376;
    const double C8383 = -C8375;
    const double C8382 = C8339 * C8374;
    const double C8381 = C8372 - C8373;
    const double C8402 = C8389 / C8356;
    const double C8401 = C8388 / C8370;
    const double C8400 = C8387 + C8380;
    const double C8399 = -2 * C8386;
    const double C8398 = 2 * C8385;
    const double C8397 = 2 * C8384;
    const double C8396 = be * C8381;
    const double C8395 = ae * C8381;
    const double C8394 = C8383 / C8346;
    const double C8393 = 2 * C8382;
    const double C8392 = C8381 * C8336;
    const double C8391 = 2 * C8381;
    const double C8390 = C8381 * C8335;
    const double C8415 = C8380 - C8402;
    const double C8414 = C8400 * C8336;
    const double C8413 = ae * C8400;
    const double C8412 = be * C8399;
    const double C8411 = ae - C8398;
    const double C8410 = ae - C8397;
    const double C8409 = 4 * C8396;
    const double C8408 = 2 * C8395;
    const double C8407 = C8395 * C8335;
    const double C8406 = ae - C8393;
    const double C8405 = C8392 / C8333;
    const double C8404 = C8391 + C8349;
    const double C8403 = C8390 / C8333;
    const double C8429 = 2 * C8415;
    const double C8428 = be * C8415;
    const double C8427 = C8414 / C8333;
    const double C8426 = 2 * C8413;
    const double C8425 = C8412 / C8356;
    const double C8424 = C8411 * C8366;
    const double C8423 = C8410 * C8366;
    const double C8422 = C8408 - C8409;
    const double C8421 = be * C8408;
    const double C8420 = 2 * C8407;
    const double C8419 = C8406 * C8366;
    const double C8418 = C8405 + C8363;
    const double C8417 = C8404 / C8346;
    const double C8416 = C8371 - C8403;
    const double C8440 = C8429 + C8400;
    const double C8439 = C8428 * ae;
    const double C8438 = C8427 + C8401;
    const double C8437 = C8426 - C8366;
    const double C8436 = C8424 * C8335;
    const double C8435 = C8424 / C8346;
    const double C8434 = C8422 / C8346;
    const double C8433 = 6 * C8421;
    const double C8432 = C8420 / C8333;
    const double C8431 = 2 * C8418;
    const double C8430 = C8416 * C8336;
    const double C8450 = C8440 / C8346;
    const double C8449 = C8438 * C8336;
    const double C8448 = 2 * C8439;
    const double C8447 = be * C8438;
    const double C8446 = C8437 * be;
    const double C8445 = C8436 / C8333;
    const double C8444 = -C8433;
    const double C8443 = C8394 - C8432;
    const double C8442 = C8431 + C8416;
    const double C8441 = C8430 / C8333;
    const double C8461 = C8449 / C8333;
    const double C8460 = C8448 / C8333;
    const double C8459 = C8447 * ae;
    const double C8458 = C8446 / C8333;
    const double C8457 = C8425 - C8445;
    const double C8456 = C8443 * C8335;
    const double C8455 = C8444 / C8346;
    const double C8454 = be * C8443;
    const double C8453 = ae * C8443;
    const double C8452 = C8442 + C8351;
    const double C8451 = C8441 + C8417;
    const double C8471 = C8461 + C8450;
    const double C8470 = C8457 * C8336;
    const double C8469 = 2 * C8459;
    const double C8468 = C8457 * C8335;
    const double C8467 = C8456 / C8333;
    const double C8466 = C8453 * C8335;
    const double C8465 = 6 * C8454;
    const double C8464 = 2 * C8453;
    const double C8463 = C8452 / C8346;
    const double C8462 = C8451 * C8336;
    const double C8478 = be * C8471;
    const double C8477 = C8470 / C8333;
    const double C8476 = C8468 / C8333;
    const double C8475 = C8434 - C8467;
    const double C8474 = 2 * C8466;
    const double C8473 = C8464 - C8465;
    const double C8472 = C8462 / C8333;
    const double C8484 = 2 * C8478;
    const double C8483 = C8477 + C8435;
    const double C8482 = C8435 - C8476;
    const double C8481 = C8474 / C8333;
    const double C8480 = C8473 / C8346;
    const double C8479 = C8472 + C8463;
    const double C8488 = C8484 - C8400;
    const double C8487 = C8483 + C8460;
    const double C8486 = C8482 + C8458;
    const double C8485 = C8455 - C8481;
    const double C8492 = C8488 * ae;
    const double C8491 = 2 * C8487;
    const double C8490 = C8486 * C8336;
    const double C8489 = C8485 * C8335;
    const double C8496 = C8492 / C8333;
    const double C8495 = C8491 + C8486;
    const double C8494 = C8490 + C8457;
    const double C8493 = C8489 / C8333;
    const double C8499 = C8495 / C8346;
    const double C8498 = C8494 + C8469;
    const double C8497 = C8480 - C8493;
    const double C8500 = C8336 * C8498;
    const double C8501 = C8500 / C8356;
    const double C8502 = C8501 + C8499;
    const double C8503 = C8502 + C8496;
    const double C8515 = C8342 * C8340;
    const double C8514 = be * C9059;
    const double C8513 = be * C8358;
    const double C8512 = ae * C8508;
    const double C8511 = ae * C9059;
    const double C8510 = C8419 / C8346;
    const double C8509 = ae * yAB;
    const double C8524 = 2 * C8515;
    const double C8523 = 2 * C8514;
    const double C8522 = 4 * C8513;
    const double C8521 = 2 * C8512;
    const double C8520 = 2. * C8511;
    const double C8519 = C8342 * C8509;
    const double C8518 = std::pow(C8509, 2);
    const double C8517 = C8366 * C8509;
    const double C8516 = C8419 * C8509;
    const double C8533 = C8524 / C8333;
    const double C8532 = -C8523;
    const double C8531 = -C8522;
    const double C8530 = C8358 + C8521;
    const double C8529 = C8520 / C8346;
    const double C8528 = 2 * C8519;
    const double C8527 = C8366 * C8518;
    const double C8526 = be * C8517;
    const double C8525 = C8516 / C8333;
    const double C8539 = C8532 / C8346;
    const double C8538 = C8531 / C8346;
    const double C8537 = C8530 / C8346;
    const double C8536 = C8528 / C8333;
    const double C8535 = C8527 / C8356;
    const double C8534 = 2 * C8526;
    const double C8543 = C8539 - C8533;
    const double C8542 = C8536 + C8529;
    const double C8541 = C8535 + C8380;
    const double C8540 = ae * C8534;
    const double C8547 = ae * C8543;
    const double C8546 = C8542 * C8509;
    const double C8545 = be * C8541;
    const double C8544 = C8540 / C8356;
    const double C8551 = C8547 * C8340;
    const double C8550 = C8546 / C8333;
    const double C8549 = 2 * C8545;
    const double C8548 = C8525 + C8544;
    const double C8555 = 2 * C8551;
    const double C8554 = C8550 + C8537;
    const double C8553 = C8549 - C8366;
    const double C8552 = C8548 * C8509;
    const double C8558 = C8555 / C8333;
    const double C8557 = C8553 * ae;
    const double C8556 = C8552 / C8333;
    const double C8561 = C8538 - C8558;
    const double C8560 = C8557 / C8333;
    const double C8559 = C8556 + C8510;
    const double C8563 = ae * C8561;
    const double C8562 = C8559 + C8560;
    const double C8575 = C8343 * C8341;
    const double C8574 = be * C9059;
    const double C8573 = be * C8359;
    const double C8572 = ae * C8568;
    const double C8571 = ae * C9059;
    const double C8570 = C8423 / C8346;
    const double C8569 = ae * zAB;
    const double C8584 = 2 * C8575;
    const double C8583 = 2 * C8574;
    const double C8582 = 4 * C8573;
    const double C8581 = 2 * C8572;
    const double C8580 = 2. * C8571;
    const double C8579 = C8343 * C8569;
    const double C8578 = std::pow(C8569, 2);
    const double C8577 = C8366 * C8569;
    const double C8576 = C8423 * C8569;
    const double C8593 = C8584 / C8333;
    const double C8592 = -C8583;
    const double C8591 = -C8582;
    const double C8590 = C8359 + C8581;
    const double C8589 = C8580 / C8346;
    const double C8588 = 2 * C8579;
    const double C8587 = C8366 * C8578;
    const double C8586 = be * C8577;
    const double C8585 = C8576 / C8333;
    const double C8599 = C8592 / C8346;
    const double C8598 = C8591 / C8346;
    const double C8597 = C8590 / C8346;
    const double C8596 = C8588 / C8333;
    const double C8595 = C8587 / C8356;
    const double C8594 = 2 * C8586;
    const double C8603 = C8599 - C8593;
    const double C8602 = C8596 + C8589;
    const double C8601 = C8595 + C8380;
    const double C8600 = ae * C8594;
    const double C8607 = ae * C8603;
    const double C8606 = C8602 * C8569;
    const double C8605 = be * C8601;
    const double C8604 = C8600 / C8356;
    const double C8611 = C8607 * C8341;
    const double C8610 = C8606 / C8333;
    const double C8609 = 2 * C8605;
    const double C8608 = C8585 + C8604;
    const double C8615 = 2 * C8611;
    const double C8614 = C8610 + C8597;
    const double C8613 = C8609 - C8366;
    const double C8612 = C8608 * C8569;
    const double C8618 = C8615 / C8333;
    const double C8617 = C8613 * ae;
    const double C8616 = C8612 / C8333;
    const double C8621 = C8598 - C8618;
    const double C8620 = C8617 / C8333;
    const double C8619 = C8616 + C8570;
    const double C8623 = ae * C8621;
    const double C8622 = C8619 + C8620;
    const double C8646 = C8543 * C8340;
    const double C8645 = be * C8328;
    const double C8644 = std::pow(C8336, 2);
    const double C8643 = C8366 * C8336;
    const double C8642 = C8424 * C8336;
    const double C8641 = std::pow(C8340, 2);
    const double C8640 = C8419 * C8340;
    const double C8639 = C8366 * C8340;
    const double C8638 = ae * C9128;
    const double C8637 = ae * C9125;
    const double C8636 = C8331 * C8336;
    const double C8657 = C8646 / C8333;
    const double C8656 = 2 * C8645;
    const double C8655 = C8366 * C8644;
    const double C8654 = be * C8643;
    const double C8653 = C8642 / C8333;
    const double C8652 = C8366 * C8641;
    const double C8651 = C8640 / C8333;
    const double C8650 = ae * C8639;
    const double C8649 = 2 * C8638;
    const double C8648 = 2. * C8637;
    const double C8647 = 2 * C8636;
    const double C8665 = C8358 - C8656;
    const double C8664 = C8655 / C8356;
    const double C8663 = 2 * C8654;
    const double C8662 = C8652 / C8356;
    const double C8661 = -2 * C8650;
    const double C8660 = C8344 + C8649;
    const double C8659 = C8648 / C8346;
    const double C8658 = C8647 / C8333;
    const double C8672 = C8665 / C8346;
    const double C8671 = C8664 + C8380;
    const double C8670 = ae * C8663;
    const double C8669 = C8662 + C8380;
    const double C8668 = be * C8661;
    const double C8667 = C8660 / C8346;
    const double C8666 = C8658 + C8659;
    const double C8678 = C8672 - C8657;
    const double C8677 = be * C8671;
    const double C8676 = C8670 / C8356;
    const double C8675 = ae * C8669;
    const double C8674 = C8668 / C8356;
    const double C8673 = C8666 * C8336;
    const double C8683 = 2 * C8677;
    const double C8682 = C8653 + C8676;
    const double C8681 = 2 * C8675;
    const double C8680 = C8674 - C8651;
    const double C8679 = C8673 / C8333;
    const double C8688 = C8683 - C8366;
    const double C8687 = C8682 * C8336;
    const double C8686 = C8681 - C8366;
    const double C8685 = C8680 * C8340;
    const double C8684 = C8679 + C8667;
    const double C8692 = C8688 * ae;
    const double C8691 = C8687 / C8333;
    const double C8690 = C8686 * be;
    const double C8689 = C8685 / C8333;
    const double C8696 = C8692 / C8333;
    const double C8695 = C8691 + C8435;
    const double C8694 = C8690 / C8333;
    const double C8693 = C8510 - C8689;
    const double C8698 = C8695 + C8696;
    const double C8697 = C8693 + C8694;
    const double C8720 = C8561 * C8340;
    const double C8719 = be * C8543;
    const double C8718 = C8563 * C8340;
    const double C8717 = 2 * C8547;
    const double C8716 = be * C8561;
    const double C8715 = 2 * C8563;
    const double C8714 = ae * C9136;
    const double C8713 = 4. * C8342;
    const double C8712 = C8543 * C8509;
    const double C8711 = ae * C8634;
    const double C8710 = 2 * C8543;
    const double C8709 = C8678 * C8509;
    const double C8708 = C8509 * C8639;
    const double C8707 = C8680 * C8509;
    const double C8706 = -2. * C8639;
    const double C8705 = C8669 * C8509;
    const double C8704 = C8697 * C8509;
    const double C8735 = C8720 / C8333;
    const double C8734 = 4 * C8719;
    const double C8733 = 2 * C8718;
    const double C8732 = be * C8717;
    const double C8731 = 6 * C8716;
    const double C8730 = 2 * C8714;
    const double C8729 = C8713 / C8346;
    const double C8728 = C8712 / C8333;
    const double C8727 = 2 * C8711;
    const double C8726 = C8709 / C8333;
    const double C8725 = C8708 / C8356;
    const double C8724 = C8707 / C8333;
    const double C8723 = C8706 / C8370;
    const double C8722 = C8705 / C8333;
    const double C8721 = C8704 + C8680;
    const double C8744 = C8717 - C8734;
    const double C8743 = C8733 / C8333;
    const double C8742 = 6 * C8732;
    const double C8741 = C8715 - C8731;
    const double C8740 = C8728 + C8729;
    const double C8739 = C8710 + C8727;
    const double C8738 = C8380 - C8725;
    const double C8737 = C8724 + C8510;
    const double C8736 = C8722 + C8723;
    const double C8753 = C8744 / C8346;
    const double C8752 = -C8742;
    const double C8751 = C8741 / C8346;
    const double C8750 = 2 * C8740;
    const double C8749 = C8739 / C8346;
    const double C8748 = 2 * C8738;
    const double C8747 = C8736 * C8509;
    const double C8746 = be * C8738;
    const double C8745 = be * C8736;
    const double C8761 = C8753 - C8735;
    const double C8760 = C8752 / C8346;
    const double C8759 = C8750 + C8678;
    const double C8758 = C8726 + C8749;
    const double C8757 = C8748 + C8669;
    const double C8756 = C8747 / C8333;
    const double C8755 = C8746 * ae;
    const double C8754 = C8745 * ae;
    const double C8767 = C8760 - C8743;
    const double C8766 = C8759 + C8730;
    const double C8765 = C8758 * C8509;
    const double C8764 = C8757 / C8346;
    const double C8763 = 2 * C8755;
    const double C8762 = 2 * C8754;
    const double C8773 = C8767 * C8340;
    const double C8772 = C8766 / C8346;
    const double C8771 = C8765 / C8333;
    const double C8770 = C8756 + C8764;
    const double C8769 = C8763 / C8333;
    const double C8768 = C8721 + C8762;
    const double C8778 = C8773 / C8333;
    const double C8777 = C8771 + C8772;
    const double C8776 = be * C8770;
    const double C8775 = C8737 + C8769;
    const double C8774 = C8509 * C8768;
    const double C8782 = C8751 - C8778;
    const double C8781 = 2 * C8776;
    const double C8780 = 2 * C8775;
    const double C8779 = C8774 / C8356;
    const double C8784 = C8781 - C8669;
    const double C8783 = C8780 + C8697;
    const double C8786 = C8784 * ae;
    const double C8785 = C8783 / C8346;
    const double C8788 = C8786 / C8333;
    const double C8787 = C8779 + C8785;
    const double C8789 = C8787 + C8788;
    const double C8806 = C8603 * C8341;
    const double C8805 = be * C8330;
    const double C8804 = std::pow(C8341, 2);
    const double C8803 = C8423 * C8341;
    const double C8802 = C8366 * C8341;
    const double C8811 = C8806 / C8333;
    const double C8810 = 2 * C8805;
    const double C8809 = C8366 * C8804;
    const double C8808 = C8803 / C8333;
    const double C8807 = ae * C8802;
    const double C8814 = C8359 - C8810;
    const double C8813 = C8809 / C8356;
    const double C8812 = -2 * C8807;
    const double C8817 = C8814 / C8346;
    const double C8816 = C8813 + C8380;
    const double C8815 = be * C8812;
    const double C8820 = C8817 - C8811;
    const double C8819 = ae * C8816;
    const double C8818 = C8815 / C8356;
    const double C8822 = 2 * C8819;
    const double C8821 = C8818 - C8808;
    const double C8824 = C8822 - C8366;
    const double C8823 = C8821 * C8341;
    const double C8826 = C8824 * be;
    const double C8825 = C8823 / C8333;
    const double C8828 = C8826 / C8333;
    const double C8827 = C8570 - C8825;
    const double C8829 = C8827 + C8828;
    const double C8853 = C8621 * C8341;
    const double C8852 = be * C8603;
    const double C8851 = C8623 * C8341;
    const double C8850 = 2 * C8607;
    const double C8849 = be * C8621;
    const double C8848 = 2 * C8623;
    const double C8847 = ae * C9138;
    const double C8846 = 4. * C8343;
    const double C8845 = C8603 * C8569;
    const double C8844 = ae * C8801;
    const double C8843 = 2 * C8603;
    const double C8842 = C8820 * C8569;
    const double C8841 = C8569 * C8802;
    const double C8840 = C8821 * C8569;
    const double C8839 = -2. * C8802;
    const double C8838 = C8816 * C8569;
    const double C8837 = C8829 * C8569;
    const double C8868 = C8853 / C8333;
    const double C8867 = 4 * C8852;
    const double C8866 = 2 * C8851;
    const double C8865 = be * C8850;
    const double C8864 = 6 * C8849;
    const double C8863 = 2 * C8847;
    const double C8862 = C8846 / C8346;
    const double C8861 = C8845 / C8333;
    const double C8860 = 2 * C8844;
    const double C8859 = C8842 / C8333;
    const double C8858 = C8841 / C8356;
    const double C8857 = C8840 / C8333;
    const double C8856 = C8839 / C8370;
    const double C8855 = C8838 / C8333;
    const double C8854 = C8837 + C8821;
    const double C8877 = C8850 - C8867;
    const double C8876 = C8866 / C8333;
    const double C8875 = 6 * C8865;
    const double C8874 = C8848 - C8864;
    const double C8873 = C8861 + C8862;
    const double C8872 = C8843 + C8860;
    const double C8871 = C8380 - C8858;
    const double C8870 = C8857 + C8570;
    const double C8869 = C8855 + C8856;
    const double C8886 = C8877 / C8346;
    const double C8885 = -C8875;
    const double C8884 = C8874 / C8346;
    const double C8883 = 2 * C8873;
    const double C8882 = C8872 / C8346;
    const double C8881 = 2 * C8871;
    const double C8880 = C8869 * C8569;
    const double C8879 = be * C8871;
    const double C8878 = be * C8869;
    const double C8894 = C8886 - C8868;
    const double C8893 = C8885 / C8346;
    const double C8892 = C8883 + C8820;
    const double C8891 = C8859 + C8882;
    const double C8890 = C8881 + C8816;
    const double C8889 = C8880 / C8333;
    const double C8888 = C8879 * ae;
    const double C8887 = C8878 * ae;
    const double C8900 = C8893 - C8876;
    const double C8899 = C8892 + C8863;
    const double C8898 = C8891 * C8569;
    const double C8897 = C8890 / C8346;
    const double C8896 = 2 * C8888;
    const double C8895 = 2 * C8887;
    const double C8906 = C8900 * C8341;
    const double C8905 = C8899 / C8346;
    const double C8904 = C8898 / C8333;
    const double C8903 = C8889 + C8897;
    const double C8902 = C8896 / C8333;
    const double C8901 = C8854 + C8895;
    const double C8911 = C8906 / C8333;
    const double C8910 = C8904 + C8905;
    const double C8909 = be * C8903;
    const double C8908 = C8870 + C8902;
    const double C8907 = C8569 * C8901;
    const double C8915 = C8884 - C8911;
    const double C8914 = 2 * C8909;
    const double C8913 = 2 * C8908;
    const double C8912 = C8907 / C8356;
    const double C8917 = C8914 - C8816;
    const double C8916 = C8913 + C8829;
    const double C8919 = C8917 * ae;
    const double C8918 = C8916 / C8346;
    const double C8921 = C8919 / C8333;
    const double C8920 = C8912 + C8918;
    const double C8922 = C8920 + C8921;
    const double C8941 = C8378 / C8333;
    const double C8940 = C8643 / C8333;
    const double C8939 = C8415 * C8336;
    const double C8938 = C8682 + C8457;
    const double C8937 = C8487 * C8336;
    const double C8936 = ae * C9135;
    const double C8935 = C8666 + C8381;
    const double C8934 = C8418 * C8336;
    const double C8947 = C8940 - C8941;
    const double C8946 = C8939 / C8333;
    const double C8945 = C8938 / C8346;
    const double C8944 = C8937 / C8333;
    const double C8943 = 2 * C8936;
    const double C8942 = C8934 / C8333;
    const double C8950 = C8947 / C8346;
    const double C8949 = C8944 + C8945;
    const double C8948 = C8935 + C8943;
    const double C8952 = C8946 + C8950;
    const double C8951 = C8948 / C8346;
    const double C8954 = be * C8952;
    const double C8953 = C8942 + C8951;
    const double C8955 = 2 * C8954;
    const double C8956 = C8955 + C8941;
    const double C8957 = C8956 * ae;
    const double C8958 = C8957 / C8333;
    const double C8959 = C8949 + C8958;
    const double C8972 = ae * C9137;
    const double C8971 = C8542 + C8543;
    const double C8970 = C8740 * C8509;
    const double C8969 = C8639 / C8333;
    const double C8968 = C8517 / C8333;
    const double C8967 = C8738 * C8509;
    const double C8966 = C8548 + C8680;
    const double C8965 = C8775 * C8509;
    const double C8978 = 2 * C8972;
    const double C8977 = C8970 / C8333;
    const double C8976 = C8968 - C8969;
    const double C8975 = C8967 / C8333;
    const double C8974 = C8966 / C8346;
    const double C8973 = C8965 / C8333;
    const double C8981 = C8971 + C8978;
    const double C8980 = C8976 / C8346;
    const double C8979 = C8973 + C8974;
    const double C8983 = C8981 / C8346;
    const double C8982 = C8975 + C8980;
    const double C8985 = C8977 + C8983;
    const double C8984 = be * C8982;
    const double C8986 = 2 * C8984;
    const double C8987 = C8986 + C8969;
    const double C8988 = C8987 * ae;
    const double C8989 = C8988 / C8333;
    const double C8990 = C8979 + C8989;
    const double C9015 = ae * C9139;
    const double C9014 = C8602 + C8603;
    const double C9013 = C8873 * C8569;
    const double C9012 = C8802 / C8333;
    const double C9011 = C8577 / C8333;
    const double C9010 = C8871 * C8569;
    const double C9009 = C8608 + C8821;
    const double C9008 = C8908 * C8569;
    const double C9021 = 2 * C9015;
    const double C9020 = C9013 / C8333;
    const double C9019 = C9011 - C9012;
    const double C9018 = C9010 / C8333;
    const double C9017 = C9009 / C8346;
    const double C9016 = C9008 / C8333;
    const double C9024 = C9014 + C9021;
    const double C9023 = C9019 / C8346;
    const double C9022 = C9016 + C9017;
    const double C9026 = C9024 / C8346;
    const double C9025 = C9018 + C9023;
    const double C9028 = C9020 + C9026;
    const double C9027 = be * C9025;
    const double C9029 = 2 * C9027;
    const double C9030 = C9029 + C9012;
    const double C9031 = C9030 * ae;
    const double C9032 = C9031 / C8333;
    const double C9033 = C9022 + C9032;
    const double C9186 = 6. * C8607;
    const double C9185 = C8621 * C8569;
    const double C9184 = C8876 - C8893;
    const double C9183 = 6. * C8547;
    const double C9182 = C8561 * C8509;
    const double C9181 = C8481 - C8455;
    const double C9180 = C8743 - C8760;
    const double C9179 = 6. * C8395;
    const double C9178 = C8443 * C8336;
    const double C9177 = 8. * C8623;
    const double C9176 = C8900 * C8569;
    const double C9175 = ae * C8894;
    const double C9174 = 2 * C8900;
    const double C9173 = C8915 * C8569;
    const double C9172 = C8911 - C8884;
    const double C9171 = 8. * C8563;
    const double C9170 = C8767 * C8509;
    const double C9169 = ae * C8761;
    const double C9168 = 2 * C8767;
    const double C9167 = C8782 * C8509;
    const double C9166 = -2 * C8453;
    const double C9165 = C8778 - C8751;
    const double C9164 = ae * C8344;
    const double C9163 = C8395 * C8336;
    const double C9162 = ae * C8408;
    const double C9161 = C8453 * C8336;
    const double C9160 = -2 * C8623;
    const double C9159 = ae * C8359;
    const double C9158 = C8607 * C8569;
    const double C9157 = ae * C8850;
    const double C9156 = C8623 * C8569;
    const double C9155 = ae * C8358;
    const double C9154 = C8547 * C8509;
    const double C9153 = ae * C8717;
    const double C9152 = C8563 * C8509;
    const double C9151 = C8493 - C8480;
    const double C9150 = C8539 - C8593;
    const double C9149 = -2 * C8563;
    const double C9148 = 8. * C8453;
    const double C9147 = C8485 * C8336;
    const double C9146 = ae * C8475;
    const double C9145 = 2 * C8485;
    const double C9144 = C8497 * C8336;
    const double C9217 = C9186 / C8346;
    const double C9216 = C9185 / C8333;
    const double C9215 = C9183 / C8346;
    const double C9214 = C9182 / C8333;
    const double C9213 = C9179 / C8346;
    const double C9212 = C9178 / C8333;
    const double C9211 = C9177 / C8346;
    const double C9210 = C9176 / C8333;
    const double C9209 = 6 * C9175;
    const double C9208 = C9173 / C8333;
    const double C9207 = C9171 / C8346;
    const double C9206 = C9170 / C8333;
    const double C9205 = 6 * C9169;
    const double C9204 = C9167 / C8333;
    const double C9203 = 4. * C9164;
    const double C9202 = 2 * C9163;
    const double C9201 = 6. * C9162;
    const double C9200 = 2 * C9161;
    const double C9199 = 4. * C9159;
    const double C9198 = 2 * C9158;
    const double C9197 = 6. * C9157;
    const double C9196 = 2 * C9156;
    const double C9195 = 4. * C9155;
    const double C9194 = 2 * C9154;
    const double C9193 = 6. * C9153;
    const double C9192 = 2 * C9152;
    const double C9191 = ae * C9150;
    const double C9190 = C9148 / C8346;
    const double C9189 = C9147 / C8333;
    const double C9188 = 6 * C9146;
    const double C9187 = C9144 / C8333;
    const double C9239 = C9216 + C9217;
    const double C9238 = C9214 + C9215;
    const double C9237 = C9212 + C9213;
    const double C9236 = C9210 + C9211;
    const double C9235 = C9174 + C9209;
    const double C9234 = C9206 + C9207;
    const double C9233 = C9168 + C9205;
    const double C9232 = C9203 / C8346;
    const double C9231 = C9202 / C8333;
    const double C9230 = C9201 / C8346;
    const double C9229 = C9200 / C8333;
    const double C9228 = C9199 / C8346;
    const double C9227 = C9198 / C8333;
    const double C9226 = C9197 / C8346;
    const double C9225 = C9196 / C8333;
    const double C9224 = C9195 / C8346;
    const double C9223 = C9194 / C8333;
    const double C9222 = C9193 / C8346;
    const double C9221 = C9192 / C8333;
    const double C9220 = C9191 * C8341;
    const double C9219 = C9189 + C9190;
    const double C9218 = C9145 + C9188;
    const double C9255 = ae * C9239;
    const double C9254 = C9236 * C8569;
    const double C9253 = ae * C9238;
    const double C9252 = C9234 * C8509;
    const double C9251 = ae * C9237;
    const double C9250 = C9219 * C8336;
    const double C9249 = C9235 / C8346;
    const double C9248 = C9233 / C8346;
    const double C9247 = C9231 + C9232;
    const double C9246 = C9229 + C9230;
    const double C9245 = C9227 + C9228;
    const double C9244 = C9225 + C9226;
    const double C9243 = C9223 + C9224;
    const double C9242 = C9221 + C9222;
    const double C9241 = 2 * C9220;
    const double C9240 = C9218 / C8346;
    const double C9274 = 6 * C9255;
    const double C9273 = C9244 + C8900;
    const double C9272 = C9254 / C8333;
    const double C9271 = 6 * C9253;
    const double C9270 = C9242 + C8767;
    const double C9269 = C9252 / C8333;
    const double C9268 = 6 * C9251;
    const double C9267 = C9246 + C8485;
    const double C9266 = C9250 / C8333;
    const double C9265 = C9208 + C9249;
    const double C9264 = C9204 + C9248;
    const double C9263 = ae * C9247;
    const double C9262 = C9246 * C8336;
    const double C9261 = ae * C9245;
    const double C9260 = C9244 * C8569;
    const double C9259 = ae * C9243;
    const double C9258 = C9242 * C8509;
    const double C9257 = C9241 / C8333;
    const double C9256 = C9187 + C9240;
    const double C9284 = C9273 + C9274;
    const double C9283 = C9270 + C9271;
    const double C9282 = C9267 + C9268;
    const double C9281 = 6 * C9263;
    const double C9280 = C9262 / C8333;
    const double C9279 = 6 * C9261;
    const double C9278 = C9260 / C8333;
    const double C9277 = 6 * C9259;
    const double C9276 = C9258 / C8333;
    const double C9275 = C8598 - C9257;
    const double C9291 = C9284 / C8346;
    const double C9290 = C9283 / C8346;
    const double C9289 = C9282 / C8346;
    const double C9288 = C8464 + C9281;
    const double C9287 = C8848 + C9279;
    const double C9286 = C8715 + C9277;
    const double C9285 = ae * C9275;
    const double C9298 = C9272 + C9291;
    const double C9297 = C9269 + C9290;
    const double C9296 = C9266 + C9289;
    const double C9295 = C9288 / C8346;
    const double C9294 = C9287 / C8346;
    const double C9293 = C9286 / C8346;
    const double C9292 = -2 * C9285;
    const double C9301 = C9280 + C9295;
    const double C9300 = C9278 + C9294;
    const double C9299 = C9276 + C9293;
    const double gx200200 = C8479 * C8419 * C9059 -
                            (((C9256 * C8336) / C8333 +
                              (2 * C9219 + C8497 +
                               6 * ae *
                                   ((C8475 * C8336) / C8333 +
                                    (2 * C8443 + 4 * ae * C8416) / C8346)) /
                                  C8346) *
                             std::pow(C9059, 2)) /
                                2.0 +
                            C8479 * C9059 * C8423;
    const double gx200020 = (C9059 * C8507 * C9151) / 2.0 +
                            C8416 * C8562 * C9059 + C8416 * C8507 * C8423;
    const double gx200002 = (C8567 * C9059 * C9151) / 2.0 +
                            C8416 * C8419 * C8567 + C8416 * C9059 * C8622;
    const double gx200110 = C8451 * C8548 * C9059 -
                            (C9059 * C8508 * C9256) / 2.0 +
                            C8451 * C8508 * C8423;
    const double gx200101 = C8451 * C8419 * C8568 -
                            (C8568 * C9059 * C9256) / 2.0 +
                            C8451 * C9059 * C8608;
    const double gx200011 = (C8568 * C8508 * C9151) / 2.0 +
                            C8416 * C8548 * C8568 + C8416 * C8508 * C8608;
    const double gx020200 = C8684 * C8697 * C9059 -
                            (C9059 * C8634 * C9301) / 2.0 +
                            C8684 * C8634 * C8423;
    const double gx020020 = (C9059 * C8702 * C9166) / 2.0 +
                            2 * C8331 * C8789 * C9059 +
                            2 * C8331 * C8702 * C8423;
    const double gx020002 = (C8567 * C8634 * C9166) / 2.0 +
                            2 * C8331 * C8697 * C8567 +
                            2 * C8331 * C8634 * C8622;
    const double gx020110 = (C9059 * C8666 * C8768) / C8333 -
                            (C9059 * C9136 * C9246) / 2.0 +
                            C8666 * C9136 * C8423;
    const double gx020101 = C8666 * C8697 * C8568 -
                            (C8568 * C8634 * C9246) / 2.0 +
                            C8666 * C8634 * C8608;
    const double gx020011 = (C8568 * C9136 * C9166) / 2.0 +
                            (C8568 * 2 * C8331 * C8768) / C8333 +
                            2 * C8331 * C9136 * C8608;
    const double gx002200 = C8684 * C8419 * C8801 -
                            (C8801 * C9059 * C9301) / 2.0 +
                            C8684 * C9059 * C8829;
    const double gx002020 = (C8801 * C8507 * C9166) / 2.0 +
                            2 * C8331 * C8562 * C8801 +
                            2 * C8331 * C8507 * C8829;
    const double gx002002 = (C8835 * C9059 * C9166) / 2.0 +
                            2 * C8331 * C8419 * C8835 +
                            2 * C8331 * C9059 * C8922;
    const double gx002110 = C8666 * C8548 * C8801 -
                            (C8801 * C8508 * C9246) / 2.0 +
                            C8666 * C8508 * C8829;
    const double gx002101 = C8666 * C8419 * C9138 -
                            (C9138 * C9059 * C9246) / 2.0 +
                            (C8666 * C9059 * C8901) / C8333;
    const double gx002011 = (C9138 * C8508 * C9166) / 2.0 +
                            2 * C8331 * C8548 * C9138 +
                            (2 * C8331 * C8508 * C8901) / C8333;
    const double gx110200 = C8953 * C8680 * C9059 -
                            (C9059 * C8328 * C9296) / 2.0 +
                            C8953 * C8328 * C8423;
    const double gx110020 = (C9059 * C8963 * C9181) / 2.0 +
                            C8381 * C8990 * C9059 + C8381 * C8963 * C8423;
    const double gx110002 = (C8567 * C8328 * C9181) / 2.0 +
                            C8381 * C8680 * C8567 + C8381 * C8328 * C8622;
    const double gx110110 = C8418 * C8775 * C9059 -
                            (C9059 * C9137 * C9219) / 2.0 +
                            C8418 * C9137 * C8423;
    const double gx110101 = C8418 * C8680 * C8568 -
                            (C8568 * C8328 * C9219) / 2.0 +
                            C8418 * C8328 * C8608;
    const double gx110011 = (C8568 * C9137 * C9181) / 2.0 +
                            C8381 * C8775 * C8568 + C8381 * C9137 * C8608;
    const double gx101200 = C8953 * C8419 * C8330 -
                            (C8330 * C9059 * C9296) / 2.0 +
                            C8953 * C9059 * C8821;
    const double gx101020 = (C8330 * C8507 * C9181) / 2.0 +
                            C8381 * C8562 * C8330 + C8381 * C8507 * C8821;
    const double gx101002 = (C9006 * C9059 * C9181) / 2.0 +
                            C8381 * C8419 * C9006 + C8381 * C9059 * C9033;
    const double gx101110 = C8418 * C8548 * C8330 -
                            (C8330 * C8508 * C9219) / 2.0 +
                            C8418 * C8508 * C8821;
    const double gx101101 = C8418 * C8419 * C9139 -
                            (C9139 * C9059 * C9219) / 2.0 +
                            C8418 * C9059 * C8908;
    const double gx101011 = (C9139 * C8508 * C9181) / 2.0 +
                            C8381 * C8548 * C9139 + C8381 * C8508 * C8908;
    const double gx011200 = C8684 * C8680 * C8330 -
                            (C8330 * C8328 * C9301) / 2.0 +
                            C8684 * C8328 * C8821;
    const double gx011020 = (C8330 * C8963 * C9166) / 2.0 +
                            2 * C8331 * C8990 * C8330 +
                            2 * C8331 * C8963 * C8821;
    const double gx011002 = (C9006 * C8328 * C9166) / 2.0 +
                            2 * C8331 * C8680 * C9006 +
                            2 * C8331 * C8328 * C9033;
    const double gx011110 = C8666 * C8775 * C8330 -
                            (C8330 * C9137 * C9246) / 2.0 +
                            C8666 * C9137 * C8821;
    const double gx011101 = C8666 * C8680 * C9139 -
                            (C9139 * C8328 * C9246) / 2.0 +
                            C8666 * C8328 * C8908;
    const double gx011011 = (C9139 * C9137 * C9166) / 2.0 +
                            2 * C8331 * C8775 * C9139 +
                            2 * C8331 * C9137 * C8908;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gx110110;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gx110011;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gx110002 -
              (std::sqrt(0.75) * gx110020 + std::sqrt(0.75) * gx110200));
    gx[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gx110101;
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gx110200 - std::sqrt(2.25) * gx110020);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gx011110;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gx011011;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gx011002 -
              (std::sqrt(0.75) * gx011020 + std::sqrt(0.75) * gx011200));
    gx[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gx011101;
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gx011200 - std::sqrt(2.25) * gx011020);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gx002110 -
              (std::sqrt(0.75) * gx020110 + std::sqrt(0.75) * gx200110));
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gx002011 -
              (std::sqrt(0.75) * gx020011 + std::sqrt(0.75) * gx200011));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (0.25 * gx200200 + 0.25 * gx200020 - 0.5 * gx200002 +
              0.25 * gx020200 + 0.25 * gx020020 - 0.5 * gx020002 -
              0.5 * gx002200 - 0.5 * gx002020 + gx002002);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx002101 -
              (std::sqrt(0.75) * gx020101 + std::sqrt(0.75) * gx200101));
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.1875) * gx200020 - std::sqrt(0.1875) * gx200200 -
              std::sqrt(0.1875) * gx020200 + std::sqrt(0.1875) * gx020020 +
              std::sqrt(0.75) * gx002200 - std::sqrt(0.75) * gx002020);
    gx[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gx101110;
    gx[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gx101011;
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gx101002 -
              (std::sqrt(0.75) * gx101020 + std::sqrt(0.75) * gx101200));
    gx[(Ai + 3) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gx101101;
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gx101200 - std::sqrt(2.25) * gx101020);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(2.25) * gx200110 - std::sqrt(2.25) * gx020110);
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(2.25) * gx200011 - std::sqrt(2.25) * gx020011);
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gx200002 -
              (std::sqrt(0.1875) * gx200020 + std::sqrt(0.1875) * gx200200) +
              std::sqrt(0.1875) * gx020200 + std::sqrt(0.1875) * gx020020 -
              std::sqrt(0.75) * gx020002);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(2.25) * gx200101 - std::sqrt(2.25) * gx020101);
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.5625) * gx200200 - std::sqrt(0.5625) * gx200020 -
              std::sqrt(0.5625) * gx020200 + std::sqrt(0.5625) * gx020020);
    const double gy200200 = C8503 * C8358 * C9059 +
                            (C9059 * C8329 * C9149) / 2.0 +
                            C8329 * C8358 * C8423;
    const double gy200020 = C8486 * C8554 * C9059 -
                            (C9059 * C8324 * C9299) / 2.0 +
                            C8324 * C8554 * C8423;
    const double gy200002 = C8486 * C8358 * C8567 +
                            (C8567 * C8324 * C9149) / 2.0 +
                            C8324 * C8358 * C8622;
    const double gy200110 = (C9059 * C8542 * C8498) / C8333 -
                            (C9059 * C8325 * C9242) / 2.0 +
                            C8325 * C8542 * C8423;
    const double gy200101 = (C8568 * 2 * C8342 * C8498) / C8333 +
                            (C8568 * C8325 * C9149) / 2.0 +
                            C8325 * C8358 * C8608;
    const double gy200011 = C8486 * C8542 * C8568 -
                            (C8568 * C8324 * C9242) / 2.0 +
                            C8324 * C8542 * C8608;
    const double gy020200 = C8698 * C8678 * C9059 +
                            (C9059 * C8635 * C9165) / 2.0 +
                            C8635 * C8678 * C8423;
    const double gy020020 = C8424 * C8777 * C9059 -
                            (C9059 * C9125 *
                             ((C9264 * C8509) / C8333 +
                              (2 * C9234 + C8782 +
                               6 * ae *
                                   ((C8761 * C8509) / C8333 +
                                    (2 * C8561 + 4 * ae * C8678) / C8346)) /
                                  C8346)) /
                                2.0 +
                            C9125 * C8777 * C8423;
    const double gy020002 = C8424 * C8678 * C8567 +
                            (C8567 * C9125 * C9165) / 2.0 +
                            C9125 * C8678 * C8622;
    const double gy020110 = C8682 * C8758 * C9059 -
                            (C9059 * C9128 * C9264) / 2.0 +
                            C9128 * C8758 * C8423;
    const double gy020101 = C8682 * C8678 * C8568 +
                            (C8568 * C9128 * C9165) / 2.0 +
                            C9128 * C8678 * C8608;
    const double gy020011 = C8424 * C8758 * C8568 -
                            (C8568 * C9125 * C9264) / 2.0 +
                            C9125 * C8758 * C8608;
    const double gy002200 = C8698 * C8358 * C8801 +
                            (C8801 * C8635 * C9149) / 2.0 +
                            C8635 * C8358 * C8829;
    const double gy002020 = C8424 * C8554 * C8801 -
                            (C8801 * C9125 * C9299) / 2.0 +
                            C9125 * C8554 * C8829;
    const double gy002002 = C8424 * C8358 * C8835 +
                            (C8835 * C9125 * C9149) / 2.0 +
                            C9125 * C8358 * C8922;
    const double gy002110 = C8682 * C8542 * C8801 -
                            (C8801 * C9128 * C9242) / 2.0 +
                            C9128 * C8542 * C8829;
    const double gy002101 = C8682 * C8358 * C9138 +
                            (C9138 * C9128 * C9149) / 2.0 +
                            (C9128 * C8358 * C8901) / C8333;
    const double gy002011 = C8424 * C8542 * C9138 -
                            (C9138 * C9125 * C9242) / 2.0 +
                            (C9125 * C8542 * C8901) / C8333;
    const double gy110200 = C8959 * C8543 * C9059 +
                            (C9059 * C8933 * C9180) / 2.0 +
                            C8933 * C8543 * C8423;
    const double gy110020 = C8457 * C8985 * C9059 -
                            (C9059 * C8322 * C9297) / 2.0 +
                            C8322 * C8985 * C8423;
    const double gy110002 = C8457 * C8543 * C8567 +
                            (C8567 * C8322 * C9180) / 2.0 +
                            C8322 * C8543 * C8622;
    const double gy110110 = C8487 * C8740 * C9059 -
                            (C9059 * C9135 * C9234) / 2.0 +
                            C9135 * C8740 * C8423;
    const double gy110101 = C8487 * C8543 * C8568 +
                            (C8568 * C9135 * C9180) / 2.0 +
                            C9135 * C8543 * C8608;
    const double gy110011 = C8457 * C8740 * C8568 -
                            (C8568 * C8322 * C9234) / 2.0 +
                            C8322 * C8740 * C8608;
    const double gy101200 = C8959 * C8358 * C8330 +
                            (C8330 * C8933 * C9149) / 2.0 +
                            C8933 * C8358 * C8821;
    const double gy101020 = C8457 * C8554 * C8330 -
                            (C8330 * C8322 * C9299) / 2.0 +
                            C8322 * C8554 * C8821;
    const double gy101002 = C8457 * C8358 * C9006 +
                            (C9006 * C8322 * C9149) / 2.0 +
                            C8322 * C8358 * C9033;
    const double gy101110 = C8487 * C8542 * C8330 -
                            (C8330 * C9135 * C9242) / 2.0 +
                            C9135 * C8542 * C8821;
    const double gy101101 = C8487 * C8358 * C9139 +
                            (C9139 * C9135 * C9149) / 2.0 +
                            C9135 * C8358 * C8908;
    const double gy101011 = C8457 * C8542 * C9139 -
                            (C9139 * C8322 * C9242) / 2.0 +
                            C8322 * C8542 * C8908;
    const double gy011200 = C8698 * C8543 * C8330 +
                            (C8330 * C8635 * C9180) / 2.0 +
                            C8635 * C8543 * C8821;
    const double gy011020 = C8424 * C8985 * C8330 -
                            (C8330 * C9125 * C9297) / 2.0 +
                            C9125 * C8985 * C8821;
    const double gy011002 = C8424 * C8543 * C9006 +
                            (C9006 * C9125 * C9180) / 2.0 +
                            C9125 * C8543 * C9033;
    const double gy011110 = C8682 * C8740 * C8330 -
                            (C8330 * C9128 * C9234) / 2.0 +
                            C9128 * C8740 * C8821;
    const double gy011101 = C8682 * C8543 * C9139 +
                            (C9139 * C9128 * C9180) / 2.0 +
                            C9128 * C8543 * C8908;
    const double gy011011 = C8424 * C8740 * C9139 -
                            (C9139 * C9125 * C9234) / 2.0 +
                            C9125 * C8740 * C8908;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gy110110;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gy110011;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gy110002 -
              (std::sqrt(0.75) * gy110020 + std::sqrt(0.75) * gy110200));
    gy[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gy110101;
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gy110200 - std::sqrt(2.25) * gy110020);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gy011110;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gy011011;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gy011002 -
              (std::sqrt(0.75) * gy011020 + std::sqrt(0.75) * gy011200));
    gy[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gy011101;
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gy011200 - std::sqrt(2.25) * gy011020);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gy002110 -
              (std::sqrt(0.75) * gy020110 + std::sqrt(0.75) * gy200110));
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gy002011 -
              (std::sqrt(0.75) * gy020011 + std::sqrt(0.75) * gy200011));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (0.25 * gy200200 + 0.25 * gy200020 - 0.5 * gy200002 +
              0.25 * gy020200 + 0.25 * gy020020 - 0.5 * gy020002 -
              0.5 * gy002200 - 0.5 * gy002020 + gy002002);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy002101 -
              (std::sqrt(0.75) * gy020101 + std::sqrt(0.75) * gy200101));
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.1875) * gy200020 - std::sqrt(0.1875) * gy200200 -
              std::sqrt(0.1875) * gy020200 + std::sqrt(0.1875) * gy020020 +
              std::sqrt(0.75) * gy002200 - std::sqrt(0.75) * gy002020);
    gy[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gy101110;
    gy[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gy101011;
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gy101002 -
              (std::sqrt(0.75) * gy101020 + std::sqrt(0.75) * gy101200));
    gy[(Ai + 3) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gy101101;
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gy101200 - std::sqrt(2.25) * gy101020);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(2.25) * gy200110 - std::sqrt(2.25) * gy020110);
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(2.25) * gy200011 - std::sqrt(2.25) * gy020011);
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gy200002 -
              (std::sqrt(0.1875) * gy200020 + std::sqrt(0.1875) * gy200200) +
              std::sqrt(0.1875) * gy020200 + std::sqrt(0.1875) * gy020020 -
              std::sqrt(0.75) * gy020002);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(2.25) * gy200101 - std::sqrt(2.25) * gy020101);
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.5625) * gy200200 - std::sqrt(0.5625) * gy200020 -
              std::sqrt(0.5625) * gy020200 + std::sqrt(0.5625) * gy020020);
    const double gz200200 = C8503 * C9059 * C8359 + C8329 * C8419 * C8359 +
                            (C8329 * C9059 * C9292) / 2.0;
    const double gz200020 = C8486 * C8507 * C8359 + C8324 * C8562 * C8359 +
                            (C8324 * C8507 * C9292) / 2.0;
    const double gz200002 = C8486 * C9059 * C8614 + C8324 * C8419 * C8614 -
                            (C8324 * C9059 * C9300) / 2.0;
    const double gz200110 = (2 * C8343 * C8508 * C8498) / C8333 +
                            C8325 * C8548 * C8359 +
                            (C8325 * C8508 * C9160) / 2.0;
    const double gz200101 = (C8602 * C9059 * C8498) / C8333 +
                            C8325 * C8419 * C8602 -
                            (C8325 * C9059 * C9244) / 2.0;
    const double gz200011 = C8486 * C8508 * C8602 + C8324 * C8548 * C8602 -
                            (C8324 * C8508 * C9244) / 2.0;
    const double gz020200 = C8698 * C8634 * C8359 + C8635 * C8697 * C8359 +
                            (C8635 * C8634 * C9160) / 2.0;
    const double gz020020 = C8424 * C8702 * C8359 + C9125 * C8789 * C8359 +
                            (C9125 * C8702 * C9160) / 2.0;
    const double gz020002 = C8424 * C8634 * C8614 + C9125 * C8697 * C8614 -
                            (C9125 * C8634 * C9300) / 2.0;
    const double gz020110 = C8682 * C9136 * C8359 +
                            (2 * C8343 * C9128 * C8768) / C8333 +
                            (C9128 * C9136 * C9160) / 2.0;
    const double gz020101 = C8682 * C8634 * C8602 + C9128 * C8697 * C8602 -
                            (C9128 * C8634 * C9244) / 2.0;
    const double gz020011 = C8424 * C9136 * C8602 +
                            (C8602 * C9125 * C8768) / C8333 -
                            (C9125 * C9136 * C9244) / 2.0;
    const double gz002200 = C8698 * C9059 * C8820 + C8635 * C8419 * C8820 +
                            (C8635 * C9059 * C9172) / 2.0;
    const double gz002020 = C8424 * C8507 * C8820 + C9125 * C8562 * C8820 +
                            (C9125 * C8507 * C9172) / 2.0;
    const double gz002002 = C8424 * C9059 * C8910 + C9125 * C8419 * C8910 -
                            (C9125 * C9059 *
                             ((C9265 * C8569) / C8333 +
                              (2 * C9236 + C8915 +
                               6 * ae *
                                   ((C8894 * C8569) / C8333 +
                                    (2 * C8621 + 4 * ae * C8820) / C8346)) /
                                  C8346)) /
                                2.0;
    const double gz002110 = C8682 * C8508 * C8820 + C9128 * C8548 * C8820 +
                            (C9128 * C8508 * C9172) / 2.0;
    const double gz002101 = C8682 * C9059 * C8891 + C9128 * C8419 * C8891 -
                            (C9128 * C9059 * C9265) / 2.0;
    const double gz002011 = C8424 * C8508 * C8891 + C9125 * C8548 * C8891 -
                            (C9125 * C8508 * C9265) / 2.0;
    const double gz110200 = C8959 * C8328 * C8359 + C8933 * C8680 * C8359 +
                            (C8933 * C8328 * C9160) / 2.0;
    const double gz110020 = C8457 * C8963 * C8359 + C8322 * C8990 * C8359 +
                            (C8322 * C8963 * C9160) / 2.0;
    const double gz110002 = C8457 * C8328 * C8614 + C8322 * C8680 * C8614 -
                            (C8322 * C8328 * C9300) / 2.0;
    const double gz110110 = C8487 * C9137 * C8359 + C9135 * C8775 * C8359 +
                            (C9135 * C9137 * C9160) / 2.0;
    const double gz110101 = C8487 * C8328 * C8602 + C9135 * C8680 * C8602 -
                            (C9135 * C8328 * C9244) / 2.0;
    const double gz110011 = C8457 * C9137 * C8602 + C8322 * C8775 * C8602 -
                            (C8322 * C9137 * C9244) / 2.0;
    const double gz101200 = C8959 * C9059 * C8603 + C8933 * C8419 * C8603 +
                            (C8933 * C9059 * C9184) / 2.0;
    const double gz101020 = C8457 * C8507 * C8603 + C8322 * C8562 * C8603 +
                            (C8322 * C8507 * C9184) / 2.0;
    const double gz101002 = C8457 * C9059 * C9028 + C8322 * C8419 * C9028 -
                            (C8322 * C9059 * C9298) / 2.0;
    const double gz101110 = C8487 * C8508 * C8603 + C9135 * C8548 * C8603 +
                            (C9135 * C8508 * C9184) / 2.0;
    const double gz101101 = C8487 * C9059 * C8873 + C9135 * C8419 * C8873 -
                            (C9135 * C9059 * C9236) / 2.0;
    const double gz101011 = C8457 * C8508 * C8873 + C8322 * C8548 * C8873 -
                            (C8322 * C8508 * C9236) / 2.0;
    const double gz011200 = C8698 * C8328 * C8603 + C8635 * C8680 * C8603 +
                            (C8635 * C8328 * C9184) / 2.0;
    const double gz011020 = C8424 * C8963 * C8603 + C9125 * C8990 * C8603 +
                            (C9125 * C8963 * C9184) / 2.0;
    const double gz011002 = C8424 * C8328 * C9028 + C9125 * C8680 * C9028 -
                            (C9125 * C8328 * C9298) / 2.0;
    const double gz011110 = C8682 * C9137 * C8603 + C9128 * C8775 * C8603 +
                            (C9128 * C9137 * C9184) / 2.0;
    const double gz011101 = C8682 * C8328 * C8873 + C9128 * C8680 * C8873 -
                            (C9128 * C8328 * C9236) / 2.0;
    const double gz011011 = C8424 * C9137 * C8873 + C9125 * C8775 * C8873 -
                            (C9125 * C9137 * C9236) / 2.0;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gz110110;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gz110011;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gz110002 -
              (std::sqrt(0.75) * gz110020 + std::sqrt(0.75) * gz110200));
    gz[(Ai + 0) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gz110101;
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gz110200 - std::sqrt(2.25) * gz110020);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gz011110;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gz011011;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gz011002 -
              (std::sqrt(0.75) * gz011020 + std::sqrt(0.75) * gz011200));
    gz[(Ai + 1) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gz011101;
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gz011200 - std::sqrt(2.25) * gz011020);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(3.0) * gz002110 -
              (std::sqrt(0.75) * gz020110 + std::sqrt(0.75) * gz200110));
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(3.0) * gz002011 -
              (std::sqrt(0.75) * gz020011 + std::sqrt(0.75) * gz200011));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (0.25 * gz200200 + 0.25 * gz200020 - 0.5 * gz200002 +
              0.25 * gz020200 + 0.25 * gz020020 - 0.5 * gz020002 -
              0.5 * gz002200 - 0.5 * gz002020 + gz002002);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz002101 -
              (std::sqrt(0.75) * gz020101 + std::sqrt(0.75) * gz200101));
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.1875) * gz200020 - std::sqrt(0.1875) * gz200200 -
              std::sqrt(0.1875) * gz020200 + std::sqrt(0.1875) * gz020020 +
              std::sqrt(0.75) * gz002200 - std::sqrt(0.75) * gz002020);
    gz[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(9.) * gz101110;
    gz[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(9.) * gz101011;
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(3.0) * gz101002 -
              (std::sqrt(0.75) * gz101020 + std::sqrt(0.75) * gz101200));
    gz[(Ai + 3) * matrix_size + Bi + 3] += cc * std::sqrt(9.) * gz101101;
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(2.25) * gz101200 - std::sqrt(2.25) * gz101020);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(2.25) * gz200110 - std::sqrt(2.25) * gz020110);
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(2.25) * gz200011 - std::sqrt(2.25) * gz020011);
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gz200002 -
              (std::sqrt(0.1875) * gz200020 + std::sqrt(0.1875) * gz200200) +
              std::sqrt(0.1875) * gz020200 + std::sqrt(0.1875) * gz020020 -
              std::sqrt(0.75) * gz020002);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(2.25) * gz200101 - std::sqrt(2.25) * gz020101);
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(0.5625) * gz200200 - std::sqrt(0.5625) * gz200020 -
              std::sqrt(0.5625) * gz020200 + std::sqrt(0.5625) * gz020020);
}
